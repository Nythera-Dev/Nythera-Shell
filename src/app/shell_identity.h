#pragma once

#include "app/application_identity.h"

#include <string_view>

inline constexpr std::string_view kShellSystemConfigSubdir = "nythera/shell";
inline constexpr std::string_view kShellApplicationPathScope = "shell";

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
