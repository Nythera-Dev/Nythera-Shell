#include "capture/screen_recorder_options.h"
#include "capture/screen_recorder_service.h"
#include "cli/schema_msg.h"
#include "compositors/compositor_platform.h"
#include "config/config_service.h"
#include "config/schema/config_schema.h"
#include "config/schema/engine.h"
#include "core/deferred_call.h"
#include "core/process/process.h"
#include "core/toml.h"
#include "i18n/i18n.h"
#include "ipc/ipc_service.h"
#include "notification/notification_manager.h"
#include "render/render_context.h"
#include "security/secret_store.h"
#include "security/storage_key_provider.h"
#include "shell/bar/widget_gesture_defaults.h"
#include "shell/wayland/clipboard_service.h"
#include "test_check.h"
#include "wayland/wayland_connection.h"

#include <algorithm>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <fstream>
#include <string_view>
#include <thread>
#include <unistd.h>

namespace {
  using namespace capture::recorder;
  using namespace std::chrono_literals;
  namespace fs = std::filesystem;

  struct TestDirectory {
    fs::path path;
    ~TestDirectory() {
      std::error_code error;
      fs::remove_all(path, error);
    }
  };

  bool waitUntil(const std::function<bool()>& predicate, std::chrono::milliseconds timeout = 5s) {
    const auto deadline = std::chrono::steady_clock::now() + timeout;
    do {
      DeferredCall::drainWakeFd();
      for (auto& call : DeferredCall::takePending()) {
        call();
      }
      TimerManager::instance().tick();
      if (predicate()) {
        return true;
      }
      std::this_thread::sleep_for(10ms);
    } while (std::chrono::steady_clock::now() < deadline);
    return false;
  }

  std::string_view option(const std::vector<std::string>& args, std::string_view name);

  int runFake(std::string_view role, int argc, char** argv) {
    const char* rootValue = std::getenv("NYTHERA_RECORDER_TEST_ROOT");
    if (rootValue == nullptr) {
      return EXIT_FAILURE;
    }
    const fs::path root(rootValue);
    const auto pidFile = root / "backend.pid";
    if (role == "slurp") {
      std::ifstream selection(root / "selection");
      std::string geometry;
      if (!std::getline(selection, geometry)) {
        return EXIT_FAILURE;
      }
      std::println("{}", geometry);
      return EXIT_SUCCESS;
    }
    if (role == "pgrep") {
      std::ifstream file(pidFile);
      int pid = 0;
      if (!(file >> pid) || pid <= 0) {
        return EXIT_FAILURE;
      }
      std::println("{} gpu-screen-recorder", pid);
      return EXIT_SUCCESS;
    }

    std::string backendError;
    if (std::ifstream failure(root / "backend-error"); std::getline(failure, backendError)) {
      std::println(stderr, "{}", backendError);
      return EXIT_FAILURE;
    }

    sigset_t signals;
    sigemptyset(&signals);
    sigaddset(&signals, SIGINT);
    sigaddset(&signals, SIGUSR1);
    if (sigprocmask(SIG_BLOCK, &signals, nullptr) != 0) {
      return EXIT_FAILURE;
    }
    std::vector<std::string> args(argv + 1, argv + argc);
    const fs::path output(option(args, "-o"));
    const bool replay = !option(args, "-r").empty();
    std::ofstream(pidFile) << ::getpid() << '\n';
    std::ofstream(root / "geometry") << option(args, "-region");
    int signal = 0;
    do {
      const timespec timeout{8, 0};
      signal = sigtimedwait(&signals, nullptr, &timeout);
      if (replay && signal == SIGUSR1) {
        std::ofstream(output / "Replay_fixture.mp4") << "replay";
      }
    } while (signal == SIGUSR1);
    if (!replay && signal == SIGINT) {
      std::ofstream(output) << "recording";
    }
    std::error_code error;
    fs::remove(pidFile, error);
    return EXIT_SUCCESS;
  }

  std::string_view option(const std::vector<std::string>& args, std::string_view name) {
    const auto match = std::ranges::find(args, name);
    return match != args.end() && std::next(match) != args.end()
        ? std::string_view(*std::next(match))
        : "";
  }

  void checkArguments() {
    const ScreenRecorderConfig defaults;
    const auto recording =
        recordingArguments(defaults, false, "portal", "", "/videos/with spaces.mp4");
    TEST_CHECK(
        recording
        == std::vector<std::string>({
            "-w",    "portal",  "-fm",
            "vfr",   "-f",      "60",
            "-k",    "h264",    "-ac",
            "opus",  "-a",      "default_output",
            "-bm",   "qp",      "-ffmpeg-video-opts",
            "qp=25", "-cursor", "yes",
            "-cr",   "limited", "-v",
            "no",    "-o",      "/videos/with spaces.mp4",
        })
    );
    TEST_CHECK(sourceFor(defaults, "") == RecorderVideoSource::Portal);
    TEST_CHECK(sourceFor(defaults, "unknown") == RecorderVideoSource::Portal);
    TEST_CHECK(sourceFor(defaults, "focused") == RecorderVideoSource::Focused);
    TEST_CHECK(sourceFor(defaults, "region") == RecorderVideoSource::Region);

    auto config = defaults;
    config.videoCodec = RecorderVideoCodec::Av1;
    config.replayDuration = 55;
    config.replayStorage = RecorderReplayStorage::Disk;
    config.audioSource = RecorderAudioSource::Both;
    config.audioBitrate = 128;
    config.showCursor = false;
    config.resolution = "1280x720";
    config.restorePortal = true;
    const auto replay = recordingArguments(config, true, "region", "400x300+-20+120", "/videos");
    TEST_CHECK(replay.has_value());
    TEST_CHECK(option(*replay, "-region") == "400x300+-20+120");
    TEST_CHECK(option(*replay, "-c") == "mp4");
    TEST_CHECK(option(*replay, "-r") == "55");
    TEST_CHECK(option(*replay, "-replay-storage") == "disk");
    TEST_CHECK(option(*replay, "-ffmpeg-video-opts") == "qp=100");
    TEST_CHECK(option(*replay, "-a") == "default_output|default_input");
    TEST_CHECK(option(*replay, "-ab") == "128");
    TEST_CHECK(option(*replay, "-cursor") == "no");
    TEST_CHECK(option(*replay, "-s") == "1280x720");
    TEST_CHECK(option(*replay, "-restore-portal-session") == "yes");

    config.videoEncoder = RecorderVideoEncoder::Cpu;
    config.audioSource = RecorderAudioSource::Custom;
    config.customAudioSources = " default_input, microphone with spaces ,";
    const auto cpu = recordingArguments(config, false, "DP-1", "", "/video.mp4");
    TEST_CHECK(cpu.has_value());
    TEST_CHECK(option(*cpu, "-encoder") == "cpu");
    TEST_CHECK(option(*cpu, "-k") == "h264");
    TEST_CHECK(option(*cpu, "-w") == "DP-1");
    TEST_CHECK(option(*cpu, "-ffmpeg-video-opts") == "qp=25");
    TEST_CHECK(std::ranges::count(*cpu, "-a") == 2);
    TEST_CHECK(std::ranges::find(*cpu, "microphone with spaces") != cpu->end());

    config.videoBitrateMode = RecorderVideoBitrateMode::Vbr;
    config.videoQuality = RecorderVideoQuality::Ultra;
    const auto vbr = recordingArguments(config, false, "portal", "", "/video.mp4");
    TEST_CHECK(vbr.has_value());
    TEST_CHECK(option(*vbr, "-q") == "ultra");
    TEST_CHECK(option(*vbr, "-ffmpeg-video-opts").empty());

    config.videoBitrateMode = RecorderVideoBitrateMode::Cbr;
    config.videoBitrate = "20.5";
    TEST_CHECK(!recordingArguments(config, false, "DP-1", "", "/video.mp4"));
    config.videoBitrate = " 20000 ";
    config.audioSource = RecorderAudioSource::None;
    const auto cbr = recordingArguments(config, false, "DP-1", "", "/video.mp4");
    TEST_CHECK(cbr.has_value());
    TEST_CHECK(option(*cbr, "-q") == "20000");
    TEST_CHECK(option(*cbr, "-a").empty());
  }

  void checkIndicatorAndControls() {
    const auto region = parseRegion("800x300+-500+11");
    TEST_CHECK(region.has_value());
    TEST_CHECK(region->x == -500);
    TEST_CHECK(region->y == 11);
    TEST_CHECK(!parseRegion("800x300+-500+11\n"));
    TEST_CHECK(!parseRegion("800x0+0+0"));
    TEST_CHECK(!parseRegion("999999999999x3+0+0"));

    const auto left = indicatorHole(*region, {-800, 0, 800, 600}, 1.25);
    TEST_CHECK(left.has_value());
    TEST_CHECK(left->x == 240);
    TEST_CHECK(left->y == 8);
    TEST_CHECK(left->width == 400);
    TEST_CHECK(left->height == 241);
    const auto right = indicatorHole(*region, {0, 0, 1600, 900}, 1.25);
    TEST_CHECK(right.has_value());
    TEST_CHECK(right->x == 0);
    TEST_CHECK(right->width == 240);
    TEST_CHECK(!indicatorHole(*region, {1600, 0, 1600, 900}, 1.25));

    TEST_CHECK(elapsedLabel(0s, false) == "00:00");
    TEST_CHECK(elapsedLabel(65s, false) == "01:05");
    TEST_CHECK(elapsedLabel(3665s, true) == "01\n01\n05");
    TEST_CHECK(elapsedLabel(3659s, false) == "01:00:59");

    using namespace nythera::bar;
    const auto reserved = reservedGesturesForType("screen_recorder");
    TEST_CHECK(reserved.contains(Gesture::Right));
    TEST_CHECK(!reserved.contains(Gesture::Left));
    TEST_CHECK(!reserved.contains(Gesture::Middle));
    TEST_CHECK(
        defaultActionsForType("screen_recorder", nullptr).at("middle") == "settings-open-widget"
    );
    TEST_CHECK(replayToggleEnabled(State::Idle, true, true));
    TEST_CHECK(!replayToggleEnabled(State::Idle, true, false));
    TEST_CHECK(!replayToggleEnabled(State::Pending, true, true));
    TEST_CHECK(!replayToggleEnabled(State::Recording, true, true));
    TEST_CHECK(replayToggleEnabled(State::ReplayPending, true, false));
    TEST_CHECK(replayToggleEnabled(State::Replaying, true, false));
    TEST_CHECK(!replayToggleEnabled(State::Replaying, false, true));
  }

  void checkSessionLifecycle() {
    char fixture[] = "/tmp/nythera-screen-recorder-test.XXXXXX";
    TEST_CHECK(::mkdtemp(fixture) != nullptr);
    TestDirectory testDirectory{fixture};
    const auto& root = testDirectory.path;
    for (const char* variable : {
             "HOME",
             "NYTHERA_CONFIG_HOME",
             "NYTHERA_STATE_HOME",
             "NYTHERA_DATA_HOME",
             "XDG_CONFIG_HOME",
             "XDG_STATE_HOME",
             "XDG_DATA_HOME",
             "XDG_CACHE_HOME",
         }) {
      TEST_CHECK(::setenv(variable, (root / variable).c_str(), 1) == 0);
    }
    TEST_CHECK(::setenv("GIO_USE_VFS", "local", 1) == 0);
    TEST_CHECK(::setenv("DBUS_SESSION_BUS_ADDRESS", "unix:path=/dev/null", 1) == 0);
    TEST_CHECK(::setenv("NYTHERA_RECORDER_TEST_ROOT", root.c_str(), 1) == 0);

    const auto bin = root / "bin";
    const auto videos = root / "videos";
    fs::create_directory(bin);
    fs::create_directory(videos);
    const auto self = fs::read_symlink("/proc/self/exe");
    for (const char* name : {"gpu-screen-recorder", "pgrep", "slurp"}) {
      fs::create_symlink(self, bin / name);
    }
    fs::create_symlink("/usr/bin/sleep", bin / "sleep");
    TEST_CHECK(::setenv("PATH", bin.c_str(), 1) == 0);

    ConfigService config;
    const auto override = [&](std::string key, ConfigOverrideValue value) {
      TEST_CHECK(
          config.setOverride({"shell", "screenshot", "recorder", std::move(key)}, std::move(value))
      );
    };
    override("directory", videos.string());
    override("filename_pattern", std::string("recording"));
    override("replay_filename_pattern", std::string("saved-replay"));
    override("replay_enabled", true);
    override("region_indicator", false);
    WaylandConnection wayland;
    CompositorPlatform platform(wayland);
    RenderContext render;
    NotificationManager notifications;
    security::SecretStore secretStore;
    security::StorageKeyProvider storageKey(secretStore);
    ClipboardService clipboard(storageKey);
    ScreenRecorderService recorder(platform, config, notifications, clipboard);
    recorder.initialize(wayland, render, [] {});
    IpcService ipc;
    recorder.registerIpc(ipc);
    TEST_CHECK(recorder.available());

    // An absent selection models slurp cancellation. Only the fixture backend can run.
    TEST_CHECK(ipc.execute("screen-recorder-start region") == "ok\n");
    TEST_CHECK(recorder.state() == State::Idle);
    TEST_CHECK(!fs::exists(root / "backend.pid"));
    waitUntil([] { return false; }, 150ms);

    std::ofstream(root / "selection") << "114x51+100+100";
    const auto checkStartupFailure = [&](std::string_view error, std::string_view key) {
      std::ofstream(root / "backend-error") << error;
      TEST_CHECK(ipc.execute("screen-recorder-start region") == "ok\n");
      TEST_CHECK(waitUntil([&] {
        return recorder.state() == State::Idle
            && !notifications.all().empty()
            && notifications.all().back().body == i18n::tr(key);
      }));
    };
    checkStartupFailure(
        "[h264_nvenc] InitializeEncoder failed: invalid param (8): "
        "Frame Dimension less than the minimum supported value.",
        "screen-recorder.notify.region-too-small"
    );
    checkStartupFailure(
        "gsr error: Could not open video codec: Invalid argument",
        "screen-recorder.notify.recording-stopped-early"
    );
    fs::remove(root / "backend-error");

    std::ofstream(root / "selection") << "400x300+-20+120";
    TEST_CHECK(ipc.execute("screen-recorder-toggle region") == "ok\n");
    TEST_CHECK(waitUntil([&] { return recorder.state() == State::Recording; }));
    std::string geometry;
    std::ifstream(root / "geometry") >> geometry;
    TEST_CHECK(geometry == "400x300+-20+120");
    TEST_CHECK(recorder.recordingElapsed() > 0ms);
    TEST_CHECK(ipc.execute("screen-recorder-stop") == "ok\n");
    TEST_CHECK(recorder.state() == State::Idle);
    TEST_CHECK(recorder.recordingElapsed() == 0ms);
    TEST_CHECK(waitUntil([&] {
      return !notifications.all().empty()
          && notifications.all().back().body == (videos / "recording.mp4").string();
    }));
    TEST_CHECK(fs::file_size(videos / "recording.mp4") > 0);

    TEST_CHECK(ipc.execute("screen-recorder-replay-toggle region") == "ok\n");
    TEST_CHECK(waitUntil([&] { return recorder.state() == State::Replaying; }));
    TEST_CHECK(ipc.execute("screen-recorder-save-replay") == "ok\n");
    TEST_CHECK(waitUntil([&] { return fs::exists(videos / "saved-replay.mp4"); }));
    TEST_CHECK(recorder.state() == State::Replaying);
    TEST_CHECK(ipc.execute("screen-recorder-replay-save") == "ok\n");
    TEST_CHECK(waitUntil([&] { return fs::exists(videos / "Replay_fixture.mp4"); }));
    waitUntil([] { return false; }, 300ms);
    TEST_CHECK(fs::exists(videos / "Replay_fixture.mp4"));
    TEST_CHECK(ipc.execute("screen-recorder-replay-stop") == "ok\n");
    TEST_CHECK(waitUntil([&] { return !fs::exists(root / "backend.pid"); }));

    const auto externalOutput = videos / "external.mp4";
    TEST_CHECK(
        process::launchDetachedTracked(
            {"gpu-screen-recorder", "-w", "DP-1", "-o", externalOutput.c_str()}
        )
            .has_value()
    );
    TEST_CHECK(waitUntil([&] { return recorder.state() == State::Recording; }));
    recorder.shutdown();
    TEST_CHECK(waitUntil([&] { return !fs::exists(root / "backend.pid"); }));
    TEST_CHECK(fs::file_size(externalOutput) > 0);
    // The detached stop fallback outlives the service. Let it finish before removing the fixture.
    waitUntil([] { return false; }, 3100ms);
  }

  void checkConfigAndIpc() {
    using namespace nythera::config::schema;
    const auto table = toml::parse(R"(
[screenshot]
show_cursor = false
directory = "/pictures"
[screenshot.recorder]
video_source = "region"
show_cursor = true
directory = "/video"
frame_rate = 300
replay_duration = 1
custom_audio_sources = "device one, device two"
restore_portal = true
)");
    ShellConfig config;
    Diagnostics diagnostics;
    readInto(table, config, shellSchema(), "shell", diagnostics);
    TEST_CHECK(!config.screenshot.showCursor);
    TEST_CHECK(config.screenshot.directory == "/pictures");
    const auto& recorder = config.screenshot.recorder;
    TEST_CHECK(recorder.showCursor);
    TEST_CHECK(recorder.directory == "/video");
    TEST_CHECK(recorder.videoSource == RecorderVideoSource::Region);
    TEST_CHECK(recorder.frameRate == 240);
    TEST_CHECK(recorder.replayDuration == 5);
    TEST_CHECK(recorder.restorePortal);
    ShellConfig roundtrip;
    const auto exported = writeTable(config, shellSchema());
    readInto(exported, roundtrip, shellSchema(), "shell", diagnostics);
    TEST_CHECK(roundtrip.screenshot == config.screenshot);
    const auto* recorderTable = exported["screenshot"]["recorder"].as_table();
    TEST_CHECK(recorderTable != nullptr);
    TEST_CHECK(recorderTable->size() == 32);
    TEST_CHECK(isKnownConfigPath({"shell", "screenshot", "recorder", "replay_storage"}));

    namespace cli = nythera::cli;
    for (const char* name :
         {"start",
          "stop",
          "toggle",
          "replay-start",
          "replay-stop",
          "replay-toggle",
          "replay-save",
          "save-replay"}) {
      TEST_CHECK(cli::findMsgCommand(std::string("screen-recorder-") + name) != nullptr);
    }
    TEST_CHECK(cli::msg::screenRecorderReplayToggle.positionals.size() == 1);
    TEST_CHECK(cli::msg::screenRecorderReplayStop.positionals.empty());
  }
} // namespace

int main(int argc, char** argv) {
  const auto role = fs::path(argv[0]).filename().string();
  if (role == "gpu-screen-recorder" || role == "slurp" || role == "pgrep") {
    return runFake(role, argc, argv);
  }
  return nythera::test::runTest([] {
    checkArguments();
    checkIndicatorAndControls();
    checkConfigAndIpc();
    checkSessionLifecycle();
  });
}
