#include "config/config_service.h"
#include "net/http_client.h"
#include "render/wallpaper_palette_decoder.h"
#include "theme/custom_palettes.h"
#include "theme/fixed_palette.h"
#include "theme/scheme.h"
#include "theme/shell_theme_service.h"

#include <string>
#include <utility>

namespace nythera::theme {

  ShellThemeService::ShellThemeService(ConfigService& config, HttpClient& httpClient)
      : ThemeService(config, httpClient.downloader(), decodeWallpaperPalette),
        m_shellConfig(config) {}

  void ShellThemeService::onWallpaperChange() { onConfigReload(); }

  void ShellThemeService::setActiveMode(ThemeMode mode) {
    const auto* favorite = m_shellConfig.wallpaperFavorite(m_shellConfig.getPaletteWallpaperPath());
    if (favorite != nullptr && favorite->themeMode.has_value()) {
      WallpaperFavorite preset = *favorite;
      preset.themeMode = mode;
      m_shellConfig.setWallpaperFavorite(preset.path, preset);
    } else {
      m_shellConfig.setThemeMode(mode);
    }
  }

  void ShellThemeService::toggleLightDark() {
    setActiveMode(isLightMode() ? ThemeMode::Dark : ThemeMode::Light);
  }

  void ShellThemeService::cycleMode() {
    ThemeMode next = ThemeMode::Dark;
    switch (configuredMode()) {
    case ThemeMode::Dark:
      next = ThemeMode::Light;
      break;
    case ThemeMode::Light:
      next = ThemeMode::Auto;
      break;
    case ThemeMode::Auto:
      next = ThemeMode::Dark;
      break;
    }
    setActiveMode(next);
  }

  bool ShellThemeService::saveWallpaperPaletteAsCustom(
      std::string* paletteNameOut,
      std::string* errorOut
  ) {
    auto fail = [errorOut](std::string message) {
      if (errorOut != nullptr) {
        *errorOut = std::move(message);
      }
      return false;
    };

    const auto& cfg = m_shellConfig.config().theme;
    if (cfg.source != PaletteSource::Wallpaper) {
      return fail("palette source is not wallpaper");
    }

    const std::string wallpaperPath = m_shellConfig.getPaletteWallpaperPath();
    auto generated = resolveWallpaperGenerated(cfg, wallpaperPath);
    if (!generated) {
      return fail("failed to generate palette from wallpaper");
    }

    if (cfg.terminalColors == TerminalColors::Standard) {
      applyStandardTerminalColors(*generated);
    }

    const std::string name = allocateCustomPaletteName(wallpaperPath, cfg.wallpaperScheme);
    if (name.empty()) {
      return fail("failed to allocate custom palette name");
    }

    if (!saveCustomPaletteFromGenerated(name, *generated, errorOut)) {
      return false;
    }

    if (!m_shellConfig.setThemeColorScheme(PaletteSource::Custom, name)) {
      return fail("failed to switch palette source to custom");
    }

    if (paletteNameOut != nullptr) {
      *paletteNameOut = name;
    }
    return true;
  }

} // namespace nythera::theme
