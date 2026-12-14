#pragma once

#include "capture/screen_recorder_indicator.h"
#include "capture/screen_recorder_options.h"
#include "core/timer_manager.h"

#include <atomic>
#include <chrono>
#include <filesystem>
#include <functional>
#include <memory>

class ClipboardService;
class CompositorPlatform;
class ConfigService;
class IpcService;
class NotificationManager;

class ScreenRecorderService {
public:
  using State = capture::recorder::State;
  using Command = capture::recorder::Command;

  ScreenRecorderService(
      CompositorPlatform& platform,
      ConfigService& config,
      NotificationManager& notifications,
      ClipboardService& clipboard
  );
  ~ScreenRecorderService();

  void initialize(
      WaylandConnection& wayland,
      RenderContext& renderContext,
      std::function<void()> onChange
  );
  void shutdown();
  void registerIpc(IpcService& ipc);
  void onOutputChange();
  void onConfigChanged();
  void execute(Command command, std::string_view source = {});

  std::chrono::steady_clock::duration recordingElapsed() const noexcept;
  State state() const noexcept { return m_state; }
  bool available() const noexcept { return m_available; }
  const ScreenRecorderConfig& settings() const;

private:
  struct RecorderProcess {
    int pid;
    std::string startTime;
    bool replay;
  };
  struct ReplaySave {
    std::filesystem::path directory;
    std::filesystem::path destination;
    std::chrono::system_clock::time_point modifiedSince;
    unsigned attemptsLeft;
  };

  void start(bool replay, RecorderVideoSource source, std::string target);
  void launch(bool replay, std::string target);
  void stop(bool replay);
  void saveReplay();
  void pollReplayFiles();
  void pollProcesses();
  void applyProcesses(std::string_view matches);
  void setState(State state);
  void notify(std::string_view key);
  void notifyError(bool replay, std::string_view key);
  void recordingEnded(bool unexpected);
  bool portalCancelled() const;
  std::string logTail() const;

  static std::vector<RecorderProcess> findRecorders(std::string_view matches);
  static std::vector<std::string> processQuery();
  static bool alive(const RecorderProcess& process);
  static void signalProcess(const RecorderProcess& process, int signal, bool forceAfterDelay);

  CompositorPlatform& m_platform;
  ConfigService& m_config;
  NotificationManager& m_notifications;
  ClipboardService& m_clipboard;
  capture::ScreenRecorderIndicator m_indicator;
  std::function<void()> m_onChange;
  Timer m_pollTimer;
  Timer m_recordingSavedTimer;
  Timer m_replaySaveTimer;
  std::shared_ptr<int> m_lifetime;
  std::shared_ptr<std::atomic<bool>> m_pickerCancel;
  std::vector<RecorderProcess> m_processes;
  std::vector<RecorderProcess> m_stopping;
  std::optional<RecorderProcess> m_launched;
  std::vector<ReplaySave> m_replaySaves;
  State m_state = State::Idle;
  bool m_available = false;
  bool m_processCheckPending = false;
  std::uint64_t m_generation = 0;
  std::chrono::steady_clock::time_point m_pendingSince;
  std::chrono::steady_clock::time_point m_recordingStarted;
  std::string m_geometry;
  std::optional<LogicalRect> m_region;
  std::filesystem::path m_outputPath;
  std::filesystem::path m_logPath;
};
