#pragma once

#include "theme/theme_service.h"

class ConfigService;
class HttpClient;
class IpcService;

namespace nythera::theme {

  class ShellThemeService final : public ThemeService {
  public:
    ShellThemeService(ConfigService& config, HttpClient& httpClient);

    void toggleLightDark();
    void cycleMode();
    void onWallpaperChange();
    void registerIpc(IpcService& ipc);
    [[nodiscard]] bool
    saveWallpaperPaletteAsCustom(std::string* paletteNameOut, std::string* errorOut = nullptr);

  private:
    void setActiveMode(ThemeMode mode);
    ConfigService& m_shellConfig;
  };

} // namespace nythera::theme
