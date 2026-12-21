#include "capture/screen_recorder_service.h"

#include "app/shell_identity.h"
#include "cli/schema_msg.h"
#include "compositors/compositor_platform.h"
#include "config/application_paths.h"
#include "config/config_service.h"
#include "core/deferred_call.h"
#include "core/log.h"
#include "core/process/process.h"
#include "i18n/i18n.h"
#include "ipc/ipc_service.h"
#include "net/url_open.h"
#include "notification/notification_manager.h"
#include "shell/wayland/clipboard_service.h"
#include "time/time_format.h"
#include "util/file_utils.h"
#include "util/string_utils.h"

#include <algorithm>
#include <cerrno>
#include <charconv>
#include <csignal>
#include <cstdio>
#include <fcntl.h>
#include <format>
#include <fstream>
#include <glib.h>
#include <ranges>
#include <sstream>
#include <unistd.h>

namespace {
  using namespace std::chrono_literals;
  using capture::recorder::isRecording;
  using capture::recorder::isReplay;
  constexpr Logger kLog("screen-recorder");
  constexpr auto kProcessInterval = 2s;
  constexpr auto kFlatpakApp = "com.dec05eba.gpu_screen_recorder";

  // The start time (field 22) distinguishes a process from a later reuse of its PID.
  std::string processStartTime(int pid) {
    std::ifstream input(std::format("/proc/{}/stat", pid));
    std::string line;
    if (!std::getline(input, line)) {
      return {};
    }
    const auto end = line.rfind(") ");
    if (end == std::string::npos) {
      return {};
    }
    std::istringstream fields(line.substr(end + 2));
    std::string field;
    fields >> field;
    if (field == "Z" || field == "X") {
      return {};
    }
    for (int i = 0; i < 19; ++i) {
      if (!(fields >> field)) {
        return {};
      }
    }
    return field;
  }

  std::string notificationText(std::string_view key) {
    return i18n::tr(std::format("screen-recorder.notify.{}", key));
  }

  std::string_view recordingFailureKey(bool region, std::string_view log) {
    if (region && log.contains("Frame Dimension less than the minimum supported value")) {
      return "region-too-small";
    }
    return "recording-stopped-early";
  }
} // namespace

ScreenRecorderService::ScreenRecorderService(
    CompositorPlatform& platform,
    ConfigService& config,
    NotificationManager& notifications,
    ClipboardService& clipboard
)
    : m_platform(platform),
      m_config(config),
      m_notifications(notifications),
      m_clipboard(clipboard) {}

ScreenRecorderService::~ScreenRecorderService() { shutdown(); }

const ScreenRecorderConfig& ScreenRecorderService::settings() const {
  return m_config.config().shell.screenshot.recorder;
}

void ScreenRecorderService::initialize(
    WaylandConnection& wayland,
    RenderContext& renderContext,
    std::function<void()> onChange
) {
  m_indicator.initialize(wayland, renderContext);
  m_onChange = std::move(onChange);
  m_lifetime = std::make_shared<int>(0);
  m_logPath = std::filesystem::path(FileUtils::applicationStateDir(kShellApplicationPathScope))
      / "screen_recorder"
      / "gpu-screen-recorder.log";
  m_available = process::commandExists("gpu-screen-recorder")
      || (process::commandExists("flatpak") && process::flatpakAppInstalled(kFlatpakApp));
  kLog.info("gpu-screen-recorder {}", m_available ? "available" : "unavailable");
  pollProcesses();
  m_pollTimer.startRepeating(kProcessInterval, [this] { pollProcesses(); });
}

void ScreenRecorderService::shutdown() {
  if (!m_lifetime) {
    return;
  }
  m_lifetime.reset();
  m_pollTimer.stop();
  m_recordingSavedTimer.stop();
  m_replaySaveTimer.stop();
  if (m_pickerCancel) {
    m_pickerCancel->store(true);
  }
  if (m_state != State::Idle) {
    // Use the current set so a backend that just spawned during startup is included.
    const auto result = process::runSyncWithTimeout(processQuery(), 300ms);
    const auto recorders = findRecorders(result.out);
    for (const auto& recorder : recorders) {
      signalProcess(recorder, SIGINT, true);
    }
    if (recorders.empty() && m_launched) {
      signalProcess(*m_launched, SIGINT, true);
    }
  }
  m_indicator.setRegion(std::nullopt, 1.0);
}

void ScreenRecorderService::onConfigChanged() {
  m_indicator.setRegion(
      settings().regionIndicator ? m_region : std::nullopt,
      m_config.config().accessibility.uiScale
  );
  if (m_onChange) {
    m_onChange();
  }
}

void ScreenRecorderService::onOutputChange() { m_indicator.onOutputChange(); }

std::chrono::steady_clock::duration ScreenRecorderService::recordingElapsed() const noexcept {
  return m_state == State::Recording ? std::chrono::steady_clock::now() - m_recordingStarted
                                     : std::chrono::steady_clock::duration::zero();
}

void ScreenRecorderService::setState(State state) {
  if (state == m_state) {
    return;
  }
  if (state == State::Recording) {
    m_recordingStarted = std::chrono::steady_clock::now();
  }
  m_state = state;
  ++m_generation;
  if (state == State::Idle) {
    m_region.reset();
    m_geometry.clear();
    m_launched.reset();
  }
  kLog.debug("capture state: {}", static_cast<int>(m_state));
  onConfigChanged();
}

void ScreenRecorderService::registerIpc(IpcService& ipc) {
  namespace msg = nythera::cli::msg;
  const auto bind =
      [this, &ipc](const nythera::cli::Command& spec, Command command, bool hasSource = false) {
        ipc.bind(spec, [this, command, hasSource](const std::string& args) -> std::string {
          execute(command, hasSource ? std::string_view(args) : std::string_view{});
          return "ok\n";
        });
      };
  bind(msg::screenRecorderStart, Command::Start, true);
  bind(msg::screenRecorderStop, Command::Stop);
  bind(msg::screenRecorderToggle, Command::Toggle, true);
  bind(msg::screenRecorderReplayStart, Command::ReplayStart, true);
  bind(msg::screenRecorderReplayStop, Command::ReplayStop);
  bind(msg::screenRecorderReplayToggle, Command::ReplayToggle, true);
  bind(msg::screenRecorderReplaySave, Command::ReplaySave);
  bind(msg::screenRecorderSaveReplay, Command::ReplaySave);
}

void ScreenRecorderService::execute(Command command, std::string_view source) {
  switch (command) {
  case Command::Toggle:
    if (isRecording(m_state)) {
      stop(false);
      return;
    }
    if (isReplay(m_state)) {
      stop(true);
      return;
    }
    break;
  case Command::ReplayToggle:
    if (isReplay(m_state)) {
      stop(true);
      return;
    }
    break;
  case Command::Stop:
    stop(false);
    return;
  case Command::ReplayStop:
    stop(true);
    return;
  case Command::ReplaySave:
    saveReplay();
    return;
  default:
    break;
  }

  const bool replay = command == Command::ReplayStart || command == Command::ReplayToggle;
  if (!m_available
      || m_state != State::Idle
      || m_pickerCancel
      || (replay && !settings().replayEnabled)) {
    return;
  }

  const auto selected = capture::recorder::sourceFor(settings(), source);
  std::string target(enumToKey(kRecorderVideoSourceOptions, selected));
  if (selected == RecorderVideoSource::Focused) {
    const auto* output = m_platform.findOutputByWl(m_platform.preferredInteractiveOutput());
    if (output == nullptr || output->connectorName.empty()) {
      notifyError(replay, "no-monitor");
      return;
    }
    target = output->connectorName;
  }
  start(replay, selected, std::move(target));
}

void ScreenRecorderService::start(bool replay, RecorderVideoSource source, std::string target) {
  if (source != RecorderVideoSource::Region) {
    launch(replay, std::move(target));
    return;
  }
  if (!process::commandExists("slurp")) {
    notifyError(replay, "region-picker-missing");
    return;
  }

  m_pickerCancel = std::make_shared<std::atomic<bool>>(false);
  const std::weak_ptr<int> lifetime = m_lifetime;
  const bool queued = process::runAsync(
      {"slurp", "-f", "%wx%h+%x+%y"},
      process::RunCallbacks{
          .onExit =
              [this, lifetime, replay, target = std::move(target)](process::RunResult result) {
                DeferredCall::callLater(
                    [this, lifetime, replay, target, result = std::move(result)] {
                      if (lifetime.expired()) {
                        return;
                      }
                      m_pickerCancel.reset();
                      if (m_state != State::Idle
                          || !result
                          || (replay && !settings().replayEnabled)) {
                        return;
                      }
                      const auto geometry = StringUtils::trim(result.out);
                      m_region = capture::recorder::parseRegion(geometry);
                      if (m_region) {
                        m_geometry = geometry;
                        launch(replay, target);
                      }
                    }
                );
              }
      },
      process::RunOptions{.maxOutputBytes = 1024, .cancel = m_pickerCancel}
  );
  if (!queued) {
    m_pickerCancel.reset();
  }
}

void ScreenRecorderService::launch(bool replay, std::string target) {
  setState(replay ? State::ReplayPending : State::Pending);
  m_pendingSince = std::chrono::steady_clock::now();

  if (target == "portal" && !process::commandLineMatchesAll({"xdg-desktop-portal "})) {
    setState(State::Idle);
    notifyError(replay, "portal-not-running");
    return;
  }

  const auto& config = settings();
  const auto directory = capture::recorder::recordingDirectory(config);
  const auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
  if (!replay) {
    m_outputPath = directory
        / std::filesystem::path(formatLocalUnixTime(now, config.filenamePattern) + ".mp4")
              .relative_path();
  }
  const auto args = capture::recorder::recordingArguments(
      config,
      replay,
      target,
      m_geometry,
      replay ? directory : m_outputPath
  );
  if (!args) {
    setState(State::Idle);
    return;
  }

  // Shell arguments only provide redirection. User settings are always separate argv elements.
  std::vector<std::string> command{
      "/bin/sh",
      "-c",
      R"(log=$1; shift; exec "$@" >>"$log" 2>&1)",
      "nythera-screen-recorder",
      m_logPath.string(),
  };
  if (process::commandExists("gpu-screen-recorder")) {
    command.emplace_back("gpu-screen-recorder");
  } else if (process::commandExists("flatpak") && process::flatpakAppInstalled(kFlatpakApp)) {
    command.insert(command.end(), {"flatpak", "run", "--command=gpu-screen-recorder", kFlatpakApp});
  } else {
    setState(State::Idle);
    notifyError(replay, "launch-failed");
    return;
  }
  command.insert(command.end(), args->begin(), args->end());
  std::error_code error;
  std::filesystem::create_directories(m_logPath.parent_path(), error);
  std::ofstream log(m_logPath);
  if (!log
      || !(
          log << std::format(
              "=== gpu-screen-recorder {} {} ===\n",
              replay ? "replay" : "recording",
              now
          )
      )) {
    setState(State::Idle);
    notifyError(replay, "launch-failed");
    return;
  }
  log.close();

  const auto pid = process::launchDetachedTracked(command);
  if (!pid) {
    setState(State::Idle);
    notifyError(replay, "launch-failed");
    return;
  }
  m_launched = RecorderProcess{*pid, processStartTime(*pid), replay};
  kLog.info("started {} on {} (PID {})", replay ? "replay buffer" : "recording", target, *pid);
}

std::vector<std::string> ScreenRecorderService::processQuery() {
  return {
      "pgrep",
      "-a",
      "-f",
      "-u",
      std::to_string(::geteuid()),
      "--",
      "^([^ ]*/)?(gpu-screen-recorder|com[.]dec05eba[.]gpu_screen_recorder)( |$)",
  };
}

std::vector<ScreenRecorderService::RecorderProcess>
ScreenRecorderService::findRecorders(std::string_view matches) {
  std::vector<RecorderProcess> found;
  for (const auto part : matches | std::views::split('\n')) {
    const auto line = std::string_view(part);
    int pid = 0;
    if (line.empty()
        || std::from_chars(line.data(), line.data() + line.size(), pid).ec != std::errc{}
        || pid <= 0) {
      continue;
    }
    // pgrep identifies the executable, while NUL-separated argv distinguishes flags from paths.
    std::ifstream input(std::format("/proc/{}/cmdline", pid), std::ios::binary);
    bool replay = false;
    bool recording = false;
    std::string arg;
    std::getline(input, arg, '\0');
    const auto name = std::filesystem::path(arg).filename();
    if (name != "gpu-screen-recorder" && name != kFlatpakApp) {
      continue;
    }
    while (std::getline(input, arg, '\0')) {
      replay |= arg == "-r";
      recording |= arg == "-w" || arg == "-o";
      std::getline(input, arg, '\0');
    }
    auto startTime = processStartTime(pid);
    if ((replay || recording) && !startTime.empty()) {
      found.push_back({pid, std::move(startTime), replay});
    }
  }
  return found;
}

bool ScreenRecorderService::alive(const RecorderProcess& process) {
  return !process.startTime.empty() && processStartTime(process.pid) == process.startTime;
}

void ScreenRecorderService::signalProcess(
    const RecorderProcess& process,
    int signal,
    bool forceAfterDelay
) {
  if (!alive(process) || ::kill(process.pid, signal) != 0 || !forceAfterDelay) {
    return;
  }
  // The delayed fallback must survive Shell exit and target only the original process.
  (void)process::runAsync({
      "/bin/sh",
      "-c",
      R"(sleep 3 || exit 0
        IFS= read -r stat <"/proc/$1/stat" || exit 0
        pid=$1 expected=$2
        set -- ${stat##*) }
        shift 19
        [ "$1" = "$expected" ] && kill -s KILL "$pid" 2>/dev/null)",
      "nythera-screen-recorder-stop",
      std::to_string(process.pid),
      process.startTime,
  });
}

void ScreenRecorderService::stop(bool replay) {
  if (replay ? !isReplay(m_state) : !isRecording(m_state)) {
    return;
  }
  const auto result = process::runSyncWithTimeout(processQuery(), 300ms);
  auto recorders = findRecorders(result.out);
  if (recorders.empty()) {
    recorders = m_processes;
  }
  if (recorders.empty() && m_launched) {
    recorders.push_back(*m_launched);
  }
  for (const auto& recorder : recorders) {
    if (!replay || recorder.replay) {
      signalProcess(recorder, SIGINT, true);
      m_stopping.push_back(recorder);
    }
  }
  if (m_state == State::Recording) {
    recordingEnded(false);
  }
  setState(State::Idle);
  if (replay) {
    notify("replay-stopped");
  }
}

void ScreenRecorderService::saveReplay() {
  if (m_state != State::Replaying) {
    return;
  }
  const auto result = process::runSyncWithTimeout(processQuery(), 300ms);
  for (const auto& recorder : findRecorders(result.out)) {
    if (recorder.replay) {
      signalProcess(recorder, SIGUSR1, false);
    }
  }
  const auto& config = settings();
  if (!config.replayFilenamePattern.empty()) {
    const auto now = std::chrono::system_clock::now();
    const auto directory = capture::recorder::recordingDirectory(config);
    const auto filename = formatLocalUnixTime(
        std::chrono::system_clock::to_time_t(now),
        config.replayFilenamePattern
    );
    const auto path = directory / std::filesystem::path(filename + ".mp4").relative_path();
    m_replaySaves.push_back(
        {directory, path, std::chrono::floor<std::chrono::seconds>(now) - 1s, 51}
    );
    if (!m_replaySaveTimer.active()) {
      m_replaySaveTimer.startRepeating(200ms, [this] { pollReplayFiles(); });
    }
  }
  notify("replay-saved");
}

void ScreenRecorderService::pollReplayFiles() {
  std::erase_if(m_replaySaves, [](ReplaySave& save) {
    std::filesystem::path newest;
    auto latest = std::chrono::file_clock::from_sys(save.modifiedSince);
    std::error_code error;
    std::filesystem::directory_iterator entry(save.directory, error);
    const std::filesystem::directory_iterator end;
    for (; !error && entry != end; entry.increment(error)) {
      const auto filename = entry->path().filename().string();
      if (filename.starts_with("Replay_") && filename.ends_with(".mp4")) {
        const auto modified = entry->last_write_time(error);
        if (!error && modified > latest) {
          newest = entry->path();
          latest = modified;
        }
      }
    }
    // Match mv -n, including when two saves race for the same formatted name.
    if (!newest.empty()
        && (::renameat2(
                AT_FDCWD,
                newest.c_str(),
                AT_FDCWD,
                save.destination.c_str(),
                RENAME_NOREPLACE
            ) == 0
            || errno == EEXIST)) {
      return true;
    }
    return --save.attemptsLeft == 0;
  });
  if (m_replaySaves.empty()) {
    m_replaySaveTimer.stop();
  }
}

void ScreenRecorderService::pollProcesses() {
  if (m_processCheckPending) {
    return;
  }
  const std::weak_ptr<int> lifetime = m_lifetime;
  const auto generation = m_generation;
  m_processCheckPending = process::runAsync(
      processQuery(),
      process::RunCallbacks{
          .onExit =
              [this, lifetime, generation](process::RunResult result) {
                DeferredCall::callLater([this, lifetime, generation, result = std::move(result)] {
                  if (lifetime.expired()) {
                    return;
                  }
                  m_processCheckPending = false;
                  if (generation == m_generation) {
                    applyProcesses(result.out);
                  }
                });
              }
      },
      process::RunOptions{.timeout = 500ms, .maxOutputBytes = 64 * 1024}
  );
}

void ScreenRecorderService::applyProcesses(std::string_view matches) {
  std::erase_if(m_stopping, [](const auto& stopped) { return !alive(stopped); });
  m_processes = findRecorders(matches);
  std::erase_if(m_processes, [this](const auto& process) {
    return std::ranges::any_of(m_stopping, [&process](const auto& stopped) {
      return stopped.pid == process.pid;
    });
  });
  const bool replays = std::ranges::any_of(m_processes, &RecorderProcess::replay);
  auto detected = replays ? State::Replaying : m_processes.empty() ? State::Idle : State::Recording;
  if (detected == State::Idle && m_launched && alive(*m_launched)) {
    detected = m_launched->replay ? State::Replaying : State::Recording;
  }
  if (!m_processes.empty() && !m_available) {
    m_available = true;
    onConfigChanged();
  }
  switch (m_state) {
  case State::Idle:
    if (detected != State::Idle) {
      m_outputPath.clear();
      kLog.info("adopted externally started gpu-screen-recorder");
      setState(detected);
    }
    break;
  case State::Pending:
  case State::ReplayPending: {
    if (std::chrono::steady_clock::now() - m_pendingSince < kProcessInterval) {
      return;
    }
    const bool replay = m_state == State::ReplayPending;
    if (detected == (replay ? State::Replaying : State::Recording)) {
      setState(detected);
      if (replay) {
        notify("replay-active");
      }
    } else {
      const bool region = m_region.has_value();
      setState(State::Idle);
      if (portalCancelled()) {
        kLog.info("portal selection cancelled");
      } else {
        const auto log = logTail();
        kLog.warn("capture failed to start: {}", log);
        notifyError(replay, recordingFailureKey(region, log));
      }
    }
    break;
  }
  case State::Recording:
    if (detected != State::Recording) {
      recordingEnded(true);
      setState(State::Idle);
    }
    break;
  case State::Replaying:
    if (detected != State::Replaying) {
      setState(State::Idle);
      kLog.debug("replay buffer stopped: {}", logTail());
      notify("replay-stopped");
    }
    break;
  }
}

void ScreenRecorderService::notify(std::string_view key) {
  m_notifications.addOrReplace({
      .appName = "Nythera",
      .summary = notificationText(key),
      .origin = NotificationOrigin::Internal,
  });
}

void ScreenRecorderService::notifyError(bool replay, std::string_view key) {
  m_notifications.addOrReplace({
      .appName = "Nythera",
      .summary = notificationText(replay ? "replay-failed" : "recording-failed"),
      .body = notificationText(key),
      .urgency = Urgency::Critical,
      .origin = NotificationOrigin::Internal,
  });
}

void ScreenRecorderService::recordingEnded(bool unexpected) {
  auto path = std::exchange(m_outputPath, {});
  if (path.empty()) {
    return;
  }
  const bool reportFailure = unexpected && !portalCancelled();
  const bool region = m_region.has_value();
  auto log = reportFailure ? logTail() : std::string{};
  m_recordingSavedTimer.start(
      500ms,
      [this, path = std::move(path), reportFailure, region, log = std::move(log)] {
        std::error_code error;
        const auto size = std::filesystem::file_size(path, error);
        if (error || size == 0) {
          if (reportFailure) {
            kLog.warn("recording ended without an output file: {}", log);
            notifyError(false, recordingFailureKey(region, log));
          }
          return;
        }
        kLog.info("recording saved: {}", path.string());
        m_notifications.addOrReplace({
            .appName = "Nythera",
            .summary = notificationText("recording-saved"),
            .body = path.string(),
            .origin = NotificationOrigin::Internal,
            .actions =
                {"open",
                 notificationText("action-open"),
                 "reveal",
                 notificationText("action-show-in-folder")},
            .actionHandler = [path](const std::string& action, const std::string& token) {
              if (action == "open") {
                (void)net::openFile(path, token);
              } else if (action == "reveal") {
                (void)net::revealFile(path, token);
              }
            },
        });
        if (settings().copyToClipboard) {
          const auto absolutePath = std::filesystem::absolute(path, error);
          if (!error) {
            g_autofree char* uri = g_filename_to_uri(absolutePath.c_str(), nullptr, nullptr);
            if (uri != nullptr) {
              m_clipboard.copyText(uri, "text/uri-list");
            }
          }
        }
      }
  );
}

bool ScreenRecorderService::portalCancelled() const {
  std::ifstream log(m_logPath);
  std::string line;
  while (std::getline(log, line)) {
    if (line.contains("canceled by the user") || line.contains("cancelled by the user")) {
      return true;
    }
  }
  return false;
}

std::string ScreenRecorderService::logTail() const {
  std::ifstream log(m_logPath, std::ios::binary | std::ios::ate);
  const auto size = log.tellg();
  if (size <= 0) {
    return {};
  }
  const auto length = std::min<std::streamoff>(size, 1500);
  std::string tail(static_cast<std::size_t>(length), '\0');
  log.seekg(-length, std::ios::end);
  log.read(tail.data(), length);
  tail.resize(static_cast<std::size_t>(log.gcount()));
  return tail;
}
