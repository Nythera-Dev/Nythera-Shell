#include "capture/screen_recorder_options.h"

#include "core/log.h"
#include "util/file_utils.h"
#include "util/string_utils.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <format>
#include <ranges>

namespace capture::recorder {
  namespace {
    constexpr Logger kLog("screen-recorder");

    bool takeNumber(std::string_view& text, int& value) {
      const auto result = std::from_chars(text.data(), text.data() + text.size(), value);
      if (result.ec != std::errc{}) {
        return false;
      }
      text.remove_prefix(static_cast<std::size_t>(result.ptr - text.data()));
      return true;
    }

    bool takeSeparator(std::string_view& text, char separator) {
      if (!text.starts_with(separator)) {
        return false;
      }
      text.remove_prefix(1);
      return true;
    }

    void appendAudio(std::vector<std::string>& args, const ScreenRecorderConfig& config) {
      std::vector<std::string> sources;
      switch (config.audioSource) {
      case RecorderAudioSource::None:
        return;
      case RecorderAudioSource::Both:
        sources.emplace_back("default_output|default_input");
        break;
      case RecorderAudioSource::Custom:
        for (const auto part :
             std::string_view(config.customAudioSources) | std::views::split(',')) {
          if (!part.empty()) {
            sources.push_back(StringUtils::trim(std::string_view(part)));
          }
        }
        break;
      default:
        sources.emplace_back(enumToKey(kRecorderAudioSourceOptions, config.audioSource));
        break;
      }
      if (sources.empty()) {
        return;
      }
      args.insert(
          args.end(),
          {"-ac", std::string(enumToKey(kRecorderAudioCodecOptions, config.audioCodec))}
      );
      if (config.audioBitrate > 0) {
        args.insert(args.end(), {"-ab", std::to_string(config.audioBitrate)});
      }
      for (auto& source : sources) {
        args.insert(args.end(), {"-a", std::move(source)});
      }
    }
  } // namespace

  std::string elapsedLabel(std::chrono::seconds elapsed, bool vertical) {
    const auto total = std::max(elapsed.count(), std::chrono::seconds::rep{0});
    const auto hours = total / 3600;
    const auto minutes = (total / 60) % 60;
    const auto seconds = total % 60;
    const char separator = vertical ? '\n' : ':';
    if (hours != 0) {
      return std::format("{:02}{}{:02}{}{:02}", hours, separator, minutes, separator, seconds);
    }
    return std::format("{:02}{}{:02}", minutes, separator, seconds);
  }

  bool replayToggleEnabled(State state, bool available, bool replayEnabled) noexcept {
    return available && (isReplay(state) || (state == State::Idle && replayEnabled));
  }

  RecorderVideoSource sourceFor(const ScreenRecorderConfig& config, std::string_view override) {
    return enumFromKey(kRecorderVideoSourceOptions, override).value_or(config.videoSource);
  }

  std::optional<LogicalRect> parseRegion(std::string_view text) {
    LogicalRect rect;
    if (text.empty()
        || text.front() < '0'
        || text.front() > '9'
        || !takeNumber(text, rect.width)
        || !takeSeparator(text, 'x')
        || !takeNumber(text, rect.height)
        || !takeSeparator(text, '+')
        || !takeNumber(text, rect.x)
        || !takeSeparator(text, '+')
        || !takeNumber(text, rect.y)
        || !text.empty()
        || rect.width <= 0
        || rect.height <= 0) {
      return std::nullopt;
    }
    return rect;
  }

  std::optional<LogicalRect>
  indicatorHole(LogicalRect selection, LogicalRect output, double uiScale) {
    const auto edges = [uiScale](int origin, int size, int outputOrigin, int extent) {
      const auto localStart = static_cast<std::int64_t>(origin) - outputOrigin;
      const auto lo = std::clamp<std::int64_t>(localStart, 0, extent);
      const auto hi = std::clamp<std::int64_t>(localStart + size, 0, extent);
      if (lo >= hi) {
        return std::pair{0, 0};
      }
      return std::pair{
          static_cast<int>(std::floor(static_cast<double>(lo) / uiScale)),
          static_cast<int>(std::ceil(static_cast<double>(hi) / uiScale)),
      };
    };
    const auto [left, right] = edges(selection.x, selection.width, output.x, output.width);
    const auto [top, bottom] = edges(selection.y, selection.height, output.y, output.height);
    if (left == right || top == bottom) {
      return std::nullopt;
    }
    return LogicalRect{left, top, right - left, bottom - top};
  }

  std::filesystem::path recordingDirectory(const ScreenRecorderConfig& config) {
    return FileUtils::expandUserPath(
        config.directory.empty() ? "~/Videos/Recordings" : config.directory
    );
  }

  std::optional<std::vector<std::string>> recordingArguments(
      const ScreenRecorderConfig& config,
      bool replay,
      std::string_view source,
      std::string_view geometry,
      const std::filesystem::path& output
  ) {
    std::vector<std::string> args{"-w", std::string(source)};
    if (source == "region") {
      args.insert(args.end(), {"-region", std::string(geometry)});
    }
    if (replay) {
      args.insert(args.end(), {"-c", "mp4"});
    }

    const bool cpu = config.videoEncoder == RecorderVideoEncoder::Cpu;
    const auto codec = cpu ? RecorderVideoCodec::H264 : config.videoCodec;
    if (cpu && config.videoCodec != RecorderVideoCodec::H264) {
      kLog.info("CPU encoder forces H.264");
    }
    args.insert(
        args.end(),
        {
            "-fm",
            std::string(enumToKey(kRecorderFrameRateModeOptions, config.frameRateMode)),
            "-f",
            std::to_string(config.frameRate),
            "-k",
            std::string(enumToKey(kRecorderVideoCodecOptions, codec)),
        }
    );
    if (cpu) {
      args.insert(args.end(), {"-encoder", "cpu"});
    }
    appendAudio(args, config);

    switch (config.videoBitrateMode) {
    case RecorderVideoBitrateMode::Qp: {
      int scale = 1;
      if (codec == RecorderVideoCodec::Vp8) {
        scale = 2;
      } else if (codec == RecorderVideoCodec::Av1 || codec == RecorderVideoCodec::Vp9) {
        scale = 4;
      }
      args.insert(
          args.end(),
          {"-bm", "qp", "-ffmpeg-video-opts", std::format("qp={}", config.videoQp * scale)}
      );
      break;
    }
    case RecorderVideoBitrateMode::Vbr:
      args.insert(
          args.end(),
          {"-bm",
           "vbr",
           "-q",
           std::string(enumToKey(kRecorderVideoQualityOptions, config.videoQuality))}
      );
      break;
    case RecorderVideoBitrateMode::Cbr: {
      const std::string bitrate = StringUtils::trim(config.videoBitrate);
      double parsed = 0.0;
      const auto result = std::from_chars(bitrate.data(), bitrate.data() + bitrate.size(), parsed);
      if (result.ec != std::errc{}
          || result.ptr != bitrate.data() + bitrate.size()
          || !std::isfinite(parsed)
          || parsed <= 0.0
          || parsed != std::floor(parsed)) {
        kLog.warn("invalid video bitrate: {}", config.videoBitrate);
        return std::nullopt;
      }
      args.insert(args.end(), {"-bm", "cbr", "-q", std::format("{:.0f}", parsed)});
      break;
    }
    }

    args.insert(
        args.end(),
        {
            "-cursor",
            config.showCursor ? "yes" : "no",
            "-cr",
            std::string(enumToKey(kRecorderColorRangeOptions, config.colorRange)),
        }
    );
    if (config.resolution != "original") {
      args.insert(args.end(), {"-s", config.resolution});
    }
    if (replay) {
      args.insert(
          args.end(),
          {
              "-r",
              std::to_string(config.replayDuration),
              "-replay-storage",
              std::string(enumToKey(kRecorderReplayStorageOptions, config.replayStorage)),
          }
      );
    }
    if (!config.postSaveScript.empty()) {
      const auto script = FileUtils::expandUserPath(config.postSaveScript);
      std::error_code error;
      if (std::filesystem::exists(script, error)) {
        args.insert(args.end(), {"-sc", script.string()});
      } else {
        kLog.warn("post-save script not found: {}", script.string());
      }
    }
    if (config.restorePortal) {
      args.insert(args.end(), {"-restore-portal-session", "yes"});
    }
    args.insert(args.end(), {"-v", "no", "-o", output.string()});
    return args;
  }
} // namespace capture::recorder
