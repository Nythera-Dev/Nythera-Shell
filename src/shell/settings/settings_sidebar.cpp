#include "shell/settings/settings_sidebar.h"

#include "i18n/i18n.h"
#include "shell/settings/settings_content_common.h"
#include "shell/settings/settings_registry.h"
#include "ui/builders.h"
#include "ui/controls/button.h"
#include "ui/controls/flex.h"
#include "ui/controls/input.h"
#include "ui/controls/scroll_view.h"
#include "ui/style.h"
#include "ui/views/sidebar_pane.h"
#include "util/string_utils.h"

#include <algorithm>
#include <cctype>
#include <format>
#include <functional>
#include <string_view>
#include <utility>
#include <vector>

namespace settings {
  namespace {

    std::string normalizedConfigId(std::string_view text) { return StringUtils::trim(text); }

    bool isValidConfigId(std::string_view text) {
      const auto trimmed = StringUtils::trim(text);
      if (trimmed.empty()) {
        return false;
      }
      return std::ranges::all_of(trimmed, [](unsigned char c) {
        return std::isalnum(c) != 0 || c == '_' || c == '-';
      });
    }

    bool barNameExists(const std::vector<std::string>& barNames, std::string_view name) {
      return std::ranges::contains(barNames, name);
    }

    std::string nextAvailableBarName(const std::vector<std::string>& barNames) {
      for (std::size_t i = 1;; ++i) {
        const std::string candidate = i == 1 ? "bar" : std::format("bar_{}", i);
        if (!barNameExists(barNames, candidate)) {
          return candidate;
        }
      }
    }

    std::unique_ptr<Button>
    makeCreateButton(std::string text, float scale, std::function<void()> onClick) {
      return ui::button({
          .text = std::move(text),
          .fontSize = Style::fontSizeCaption * scale,
          .variant = ButtonVariant::Default,
          .minHeight = Style::controlHeightSm * scale,
          .paddingV = Style::spaceXs * scale,
          .paddingH = Style::spaceSm * scale,
          .styleRadius = Style::radiusSm,
          .styleRadiusScale = scale,
          .onClick = std::move(onClick),
      });
    }

    std::unique_ptr<Button> makeCreateCancelButton(float scale, std::function<void()> onClick) {
      return ui::button({
          .glyph = "close",
          .glyphSize = Style::fontSizeCaption * scale,
          .variant = ButtonVariant::Ghost,
          .minWidth = Style::controlHeightSm * scale,
          .minHeight = Style::controlHeightSm * scale,
          .padding = Style::spaceXs * scale,
          .styleRadius = Style::radiusSm,
          .styleRadiusScale = scale,
          .onClick = std::move(onClick),
          .configure = &Button::useForegroundHover,
      });
    }

  } // namespace

  std::vector<ui::SettingsSidebarGroup> buildSettingsSidebarGroups(SettingsSidebarContext ctx) {
    const Config& cfg = ctx.config;
    const float scale = ctx.scale;
    std::vector<std::string> existingBarNames = ctx.availableBars;

    auto* scroll = &ctx.contentScrollState;
    auto* selectedSection = &ctx.selectedSection;
    auto* selectedSubsection = &ctx.selectedSubsection;
    auto* selectedBarName = &ctx.selectedBarName;
    auto* selectedMonitorOverride = &ctx.selectedMonitorOverride;
    auto* creatingBarName = &ctx.creatingBarName;
    auto* expandedSidebarGroups = &ctx.expandedSidebarGroups;

    const auto clearTransientState = std::move(ctx.clearTransientState);
    const auto clearTemporaryReveal = std::move(ctx.clearTemporaryReveal);
    const auto clearSearchQuery = std::move(ctx.clearSearchQuery);
    const auto requestRebuild = std::move(ctx.requestRebuild);
    const auto createBar = std::move(ctx.createBar);
    const auto openMonitorOverrideCreate = std::move(ctx.openMonitorOverrideCreate);
    const auto openDockMonitorOverrideCreate = std::move(ctx.openDockMonitorOverrideCreate);
    const bool searchActive = ctx.globalSearchActive;
    const bool showActiveTab = !searchActive;

    std::vector<ui::SettingsSidebarGroup> groups;

    for (const SettingsSidebarGroupId groupId : settingsSidebarGroups()) {
      std::vector<SettingsSection> groupSections;
      for (const auto& section : ctx.sections) {
        if (settingsSectionSidebarGroup(section) == groupId) {
          groupSections.push_back(section);
        }
      }
      if (groupSections.empty()) {
        continue;
      }

      const std::string groupKey(settingsSidebarGroupId(groupId));
      const bool groupExpanded =
          expandedSidebarGroups->contains(groupKey) ? (*expandedSidebarGroups)[groupKey] : true;

      ui::SettingsSidebarGroup group{
          .id = groupKey,
          .title = i18n::tr(settingsSidebarGroupLabelKey(groupId)),
          .expanded = groupExpanded,
          .onToggle =
              [expandedSidebarGroups, groupKey, requestRebuild](bool expanded) {
                (*expandedSidebarGroups)[groupKey] = expanded;
                requestRebuild();
              },
      };

      for (const auto& section : groupSections) {
        const std::string sectionId(settingsSectionId(section));
        const bool isBarParent = section == SettingsSection::Bar;
        const bool isDockParent = section == SettingsSection::Dock;
        const bool selected = showActiveTab
            && sectionId == *selectedSection
            && (!isDockParent || selectedMonitorOverride->empty())
            && (!isBarParent || (ctx.availableBars.empty() && selectedMonitorOverride->empty()));

        group.items.push_back(
            ui::SettingsSidebarItem{
                .id = sectionId,
                .label = i18n::tr(settingsSectionLabelKey(section)),
                .glyph = std::string(sectionGlyph(section)),
                .tabFocusKey = "settings.sidebar." + sectionId,
                .selected = selected,
                .indented = false,
                .onSelect =
                    [selectedSection,
                     selectedSubsection,
                     selectedBarName,
                     scroll,
                     sectionId,
                     isBarParent,
                     existingBarNames,
                     searchActive,
                     clearTransientState,
                     clearTemporaryReveal,
                     clearSearchQuery,
                     requestRebuild,
                     selectedMonitorOverride] {
                      if (searchActive
                          || *selectedSection != sectionId
                          || !selectedMonitorOverride->empty()) {
                        scroll->offset = 0.0F;
                      }
                      if (*selectedSection != sectionId) {
                        selectedSubsection->clear();
                      }
                      *selectedSection = sectionId;
                      if (isBarParent && selectedBarName->empty() && !existingBarNames.empty()) {
                        *selectedBarName = existingBarNames.front();
                      }
                      selectedMonitorOverride->clear();
                      if (clearTemporaryReveal) {
                        clearTemporaryReveal();
                      }
                      clearSearchQuery();
                      clearTransientState();
                      requestRebuild();
                    },
            }
        );

        if (section == SettingsSection::Dock) {
          for (const auto& override : cfg.dock.monitorOverrides) {
            const bool overrideSelected = showActiveTab
                && *selectedSection == "dock"
                && *selectedMonitorOverride == override.tableName;
            const std::string tableName = override.tableName;
            const std::string label = override.match;
            group.items.push_back(
                ui::SettingsSidebarItem{
                    .id = "dock.monitor." + tableName,
                    .label = i18n::tr("settings.entities.monitor-override.label", "name", label),
                    .glyph = "device-desktop",
                    .tabFocusKey = "settings.sidebar.dock.monitor." + tableName,
                    .selected = overrideSelected,
                    .indented = true,
                    .onSelect =
                        [selectedSection,
                         selectedSubsection,
                         selectedMonitorOverride,
                         scroll,
                         tableName,
                         searchActive,
                         clearTransientState,
                         clearTemporaryReveal,
                         clearSearchQuery,
                         requestRebuild] {
                          if (searchActive
                              || *selectedSection != "dock"
                              || *selectedMonitorOverride != tableName) {
                            scroll->offset = 0.0F;
                          }
                          if (*selectedSection != "dock") {
                            selectedSubsection->clear();
                          }
                          *selectedSection = "dock";
                          *selectedMonitorOverride = tableName;
                          if (clearTemporaryReveal) {
                            clearTemporaryReveal();
                          }
                          clearSearchQuery();
                          clearTransientState();
                          requestRebuild();
                        },
                }
            );
          }
          if (*selectedSection == "dock") {
            group.items.push_back(
                ui::SettingsSidebarItem{
                    .id = "dock.monitor.new",
                    .label = i18n::tr("settings.entities.monitor-override.new"),
                    .glyph = "add",
                    .tabFocusKey = "settings.sidebar.dock.monitor.new",
                    .indented = true,
                    .muted = true,
                    .onSelect =
                        [openDockMonitorOverrideCreate, clearTransientState] {
                          clearTransientState();
                          if (openDockMonitorOverrideCreate) {
                            openDockMonitorOverrideCreate();
                          }
                        },
                }
            );
          }
        }

        if (section == SettingsSection::Bar) {
          for (const auto& barName : ctx.availableBars) {
            const bool barSelected = showActiveTab
                && *selectedSection == "bar"
                && *selectedBarName == barName
                && selectedMonitorOverride->empty();
            group.items.push_back(
                ui::SettingsSidebarItem{
                    .id = "bar." + barName,
                    .label = i18n::tr("settings.entities.bar.label", "name", barName),
                    .glyph = std::string(sectionGlyph(SettingsSection::Bar)),
                    .tabFocusKey = "settings.sidebar.bar." + barName,
                    .selected = barSelected,
                    .indented = true,
                    .onSelect =
                        [selectedSection,
                         selectedSubsection,
                         selectedBarName,
                         selectedMonitorOverride,
                         scroll,
                         barName,
                         searchActive,
                         clearTransientState,
                         clearTemporaryReveal,
                         clearSearchQuery,
                         requestRebuild] {
                          if (searchActive
                              || *selectedSection != "bar"
                              || *selectedBarName != barName
                              || !selectedMonitorOverride->empty()) {
                            scroll->offset = 0.0F;
                          }
                          if (*selectedSection != "bar") {
                            selectedSubsection->clear();
                          }
                          *selectedSection = "bar";
                          *selectedBarName = barName;
                          selectedMonitorOverride->clear();
                          if (clearTemporaryReveal) {
                            clearTemporaryReveal();
                          }
                          clearSearchQuery();
                          clearTransientState();
                          requestRebuild();
                        },
                }
            );

            const auto* bar = settings::findBar(cfg, barName);
            if (bar == nullptr) {
              continue;
            }

            for (const auto& ovr : bar->monitorOverrides) {
              const bool ovrSelected = showActiveTab
                  && *selectedSection == "bar"
                  && *selectedBarName == barName
                  && *selectedMonitorOverride == ovr.match;
              auto match = ovr.match;
              group.items.push_back(
                  ui::SettingsSidebarItem{
                      .id = "bar." + barName + ".monitor." + ovr.match,
                      .label =
                          i18n::tr("settings.entities.monitor-override.label", "name", ovr.match),
                      .glyph = "device-desktop",
                      .tabFocusKey = "settings.sidebar.bar." + barName + ".monitor." + ovr.match,
                      .selected = ovrSelected,
                      .indented = true,
                      .onSelect =
                          [selectedSection,
                           selectedSubsection,
                           selectedBarName,
                           selectedMonitorOverride,
                           scroll,
                           barName,
                           match,
                           searchActive,
                           clearTransientState,
                           clearTemporaryReveal,
                           clearSearchQuery,
                           requestRebuild] {
                            if (searchActive
                                || *selectedSection != "bar"
                                || *selectedBarName != barName
                                || *selectedMonitorOverride != match) {
                              scroll->offset = 0.0F;
                            }
                            if (*selectedSection != "bar") {
                              selectedSubsection->clear();
                            }
                            *selectedSection = "bar";
                            *selectedBarName = barName;
                            *selectedMonitorOverride = match;
                            if (clearTemporaryReveal) {
                              clearTemporaryReveal();
                            }
                            clearSearchQuery();
                            clearTransientState();
                            requestRebuild();
                          },
                  }
              );
            }

            if (*selectedSection == "bar" && *selectedBarName == barName) {
              group.items.push_back(
                  ui::SettingsSidebarItem{
                      .id = "bar." + barName + ".monitor.new",
                      .label = i18n::tr("settings.entities.monitor-override.new"),
                      .glyph = "add",
                      .tabFocusKey = "settings.sidebar.bar." + barName + ".monitor.new",
                      .indented = true,
                      .muted = true,
                      .onSelect =
                          [openMonitorOverrideCreate, barName, clearTransientState] {
                            clearTransientState();
                            if (openMonitorOverrideCreate) {
                              openMonitorOverrideCreate(barName);
                            }
                          },
                  }
              );
            }
          }

          const std::string nextBarName = nextAvailableBarName(existingBarNames);
          ui::SettingsSidebarItem newBarItem{
              .id = "bar.new",
              .label = i18n::tr("settings.entities.bar.new"),
              .glyph = "add",
              .tabFocusKey = "settings.sidebar.bar.new",
              .indented = true,
              .muted = true,
              .onSelect =
                  [creatingBarName, nextBarName, clearTransientState, requestRebuild] {
                    clearTransientState();
                    *creatingBarName = nextBarName;
                    requestRebuild();
                  },
          };
          if (!creatingBarName->empty()) {
            newBarItem.afterItem =
                [scale, existingBarNames, creatingBarName, createBar, requestRebuild](Flex& parent) {
                  auto createPanel = ui::column({
                      .align = FlexAlign::Stretch,
                      .gap = Style::spaceXs * scale,
                      .configure =
                          [scale](Flex& panel) { panel.setPadding(0.0F, Style::spaceXs * scale); },
                  });

                  Input* inputPtr = nullptr;
                  auto input = ui::input({
                      .out = &inputPtr,
                      .value = *creatingBarName,
                      .placeholder = i18n::tr("settings.entities.bar.id-placeholder"),
                      .fontSize = Style::fontSizeCaption * scale,
                      .controlHeight = Style::controlHeightSm * scale,
                      .horizontalPadding = Style::spaceXs * scale,
                      .width = 120.0F * scale,
                      .height = Style::controlHeightSm * scale,
                  });

                  auto doCreate =
                      [existingBarNames, createBar, inputPtr](const std::string& rawName) {
                        const std::string name = normalizedConfigId(rawName);
                        if (!isValidConfigId(name) || barNameExists(existingBarNames, name)) {
                          inputPtr->setInvalid(true);
                          return;
                        }
                        inputPtr->setInvalid(false);
                        createBar(name);
                      };

                  inputPtr->setOnChange([creatingBarName, inputPtr](const std::string& value) {
                    *creatingBarName = value;
                    inputPtr->setInvalid(false);
                  });
                  inputPtr->setOnSubmit(
                      [doCreate](const std::string& text) mutable { doCreate(text); }
                  );

                  createPanel->addChild(std::move(input));
                  createPanel->addChild(
                      ui::row(
                          {
                              .align = FlexAlign::Center,
                              .gap = Style::spaceXs * scale,
                          },
                          makeCreateButton(
                              i18n::tr("settings.entities.bar.create"),
                              scale,
                              [doCreate, inputPtr] mutable { doCreate(inputPtr->value()); }
                          ),
                          makeCreateCancelButton(scale, [creatingBarName, requestRebuild] {
                            creatingBarName->clear();
                            requestRebuild();
                          })
                      )
                  );
                  parent.addChild(std::move(createPanel));
                };
          }
          group.items.push_back(std::move(newBarItem));
        }
      }

      groups.push_back(std::move(group));
    }

    return groups;
  }

} // namespace settings
