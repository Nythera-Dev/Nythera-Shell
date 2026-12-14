#pragma once

#include "capture/screencopy_capture.h"
#include "config/config_types.h"

#include <chrono>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace capture::recorder {

  enum class State { Idle, Pending, Recording, ReplayPending, Replaying };
  enum class Command { Start, Stop, Toggle, ReplayStart, ReplayStop, ReplayToggle, ReplaySave };

  constexpr bool isRecording(State state) {
    return state == State::Pending || state == State::Recording;
  }
  constexpr bool isReplay(State state) {
    return state == State::ReplayPending || state == State::Replaying;
  }

  std::string elapsedLabel(std::chrono::seconds elapsed, bool vertical);
  bool replayToggleEnabled(State state, bool available, bool replayEnabled) noexcept;
  RecorderVideoSource sourceFor(const ScreenRecorderConfig& config, std::string_view override);
  std::optional<LogicalRect> parseRegion(std::string_view text);
  std::optional<LogicalRect>
  indicatorHole(LogicalRect selection, LogicalRect output, double uiScale);

  std::filesystem::path recordingDirectory(const ScreenRecorderConfig& config);
  std::optional<std::vector<std::string>> recordingArguments(
      const ScreenRecorderConfig& config,
      bool replay,
      std::string_view source,
      std::string_view geometry,
      const std::filesystem::path& output
  );

} // namespace capture::recorder
