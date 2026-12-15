#pragma once

#include "ui/app_icon_colorization.h"

struct ShellConfig;

struct ShellAppIconColorizationSettings {
  bool enabled = false;
  std::optional<ColorSpec> color;

  bool operator==(const ShellAppIconColorizationSettings&) const = default;
};

[[nodiscard]] ShellAppIconColorizationSettings
shellAppIconColorizationSettings(const ShellConfig& shell) noexcept;
[[nodiscard]] std::optional<ColorSpec>
effectiveShellAppIconColorizationTint(const ShellConfig& shell) noexcept;
[[nodiscard]] std::optional<ColorSpec>
effectiveShellAppIconColorizationTint(const ShellConfig& shell, bool enabled) noexcept;
