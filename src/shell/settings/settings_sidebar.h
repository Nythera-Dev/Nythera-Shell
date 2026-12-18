#pragma once

#include "ui/settings/settings_frame.h"

#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

struct Config;
struct ScrollViewState;
class Flex;

namespace settings {
  enum class SettingsSection : std::uint8_t;

  struct SettingsSidebarContext {
    const Config& config;
    const std::vector<SettingsSection>& sections;
    const std::vector<std::string>& availableBars;
    float scale = 1.0F;
    bool globalSearchActive = false;

    ScrollViewState& contentScrollState;
    std::string& selectedSection;
    std::string& selectedSubsection;
    std::string& selectedBarName;
    std::string& selectedMonitorOverride;
    std::string& creatingBarName;
    std::unordered_map<std::string, bool>& expandedSidebarGroups;

    std::function<void()> clearTransientState;
    std::function<void()> clearTemporaryReveal;
    std::function<void()> clearSearchQuery;
    std::function<void()> requestRebuild;
    std::function<void(std::string)> createBar;
    // Opens the "new monitor override" dialog for the given bar. The create flow lives in a modal
    // (wide enough for the output picker) instead of the narrow sidebar.
    std::function<void(std::string)> openMonitorOverrideCreate;
    std::function<void()> openDockMonitorOverrideCreate;
  };

  [[nodiscard]] std::vector<ui::SettingsSidebarGroup>
  buildSettingsSidebarGroups(SettingsSidebarContext ctx);

  void populateSettingsSidebarFooter(Flex& footer, const SettingsSidebarContext& ctx);

} // namespace settings
