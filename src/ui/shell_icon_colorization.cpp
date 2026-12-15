#include "ui/shell_icon_colorization.h"

#include "config/config_types.h"

namespace {
  [[nodiscard]] ColorSpec defaultAppIconColorizationTint() noexcept {
    return colorSpecFromRole(
        isResolvedLightTheme() ? ColorRole::OnSurface : ColorRole::OnSurfaceVariant
    );
  }

} // namespace

ShellAppIconColorizationSettings
shellAppIconColorizationSettings(const ShellConfig& shell) noexcept {
  return ShellAppIconColorizationSettings{
      .enabled = shell.appIconColorize,
      .color = shell.appIconColor
  };
}

std::optional<ColorSpec> effectiveShellAppIconColorizationTint(const ShellConfig& shell) noexcept {
  return effectiveShellAppIconColorizationTint(shell, shell.appIconColorize);
}

std::optional<ColorSpec>
effectiveShellAppIconColorizationTint(const ShellConfig& shell, bool enabled) noexcept {
  if (!enabled) {
    return std::nullopt;
  }
  if (shell.appIconColor.has_value()) {
    return shell.appIconColor;
  }
  return defaultAppIconColorizationTint();
}
