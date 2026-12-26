#pragma once

#include "app/application_identity.h"

#include <cstdlib>
#include <filesystem>
#include <optional>
#include <string_view>

inline constexpr std::string_view kShellSystemConfigSubdir = "nythera/shell";
inline constexpr std::string_view kShellApplicationPathScope = "shell";

// Per-user cache directory matching FileUtils::applicationCacheDir(kShellApplicationPathScope),
// but rejecting relative environment values and returning std::nullopt instead of falling back
// to a shared /tmp directory.
[[nodiscard]] inline std::optional<std::filesystem::path> shellPerUserCacheDir() {
  const auto validAbs = [](const char* envName) -> std::optional<std::filesystem::path> {
    const char* value = std::getenv(envName);
    if (value == nullptr || value[0] == '\0') {
      return std::nullopt;
    }
    std::filesystem::path path(value);
    if (!path.is_absolute()) {
      return std::nullopt;
    }
    return path;
  };
  if (auto base = validAbs("NYTHERA_CACHE_HOME")) {
    return *base / "nythera" / kShellApplicationPathScope;
  }
  if (auto base = validAbs("XDG_CACHE_HOME")) {
    return *base / "nythera" / kShellApplicationPathScope;
  }
  if (auto home = validAbs("HOME")) {
    return *home / ".cache" / "nythera" / kShellApplicationPathScope;
  }
  return std::nullopt;
}

inline ApplicationRuntimeIdentity shellApplicationIdentity() {
  return {
      .id = "dev.nythera.Nythera",
      .name = "Nythera",
      .lockScope = "nythera",
      .privateAssetsDirectory = "assets",
      .privateAssetMarkers = {"emoji.json", "templates/builtin.toml", "translations/en.json"},
      .internalWindows =
          {{.appId = "dev.nythera.Nythera",
            .windowTitle = "Nythera Settings",
            .displayName = "Nythera",
            .iconAssetPath = "nythera-logo.svg"}},
      .requireIconFont = true,
  };
}
