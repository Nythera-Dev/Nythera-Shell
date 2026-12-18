// Every setting must be found by its own translated title, typed in lower or upper case,
// in every supported language (issue #4982: case-insensitive search only handled ASCII).

#include "config/config_types.h"
#include "i18n/i18n_service.h"
#include "shell/settings/settings_registry.h"
#include "test_isolation.h"
#include "ui/settings/settings_disclosure.h"
#include "ui/settings/settings_navigation.h"

#include <cstdio>
#include <cstdlib>
#include <glib.h>
#include <print>
#include <string>
#include <string_view>

namespace {

  std::string changeCase(std::string_view text, bool upper) {
    const auto length = static_cast<gssize>(text.size());
    gchar* changed =
        upper ? g_utf8_strup(text.data(), length) : g_utf8_strdown(text.data(), length);
    std::string out(changed);
    g_free(changed);
    return out;
  }

} // namespace

int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::println(stderr, "settings_search_test: expected assets directory");
    return 1;
  }
  const nythera::test::ScopedEnvVar assets("NYTHERA_ASSETS_DIR", argv[1]);

  const Config config{};
  int totalFailures = 0;
  for (const auto& language : i18n::kSupportedLanguages) {
    i18n::Service::instance().init(language.code);
    TEST_CHECK(i18n::Service::instance().language() == language.code);
    const auto registry = settings::buildSettingsRegistry(config, nullptr);
    TEST_CHECK(!registry.empty());
    int failures = 0;
    for (const auto& entry : registry) {
      if (entry.title.empty()) {
        continue;
      }
      for (const bool upper : {false, true}) {
        const std::string query = changeCase(entry.title, upper);
        if (!settings::matchesSettingQuery(entry, query) && ++failures <= 3) {
          std::println(
              stderr,
              "settings_search_test: {}: '{}' not found by '{}'",
              language.code,
              entry.title,
              query
          );
        }
      }
    }
    if (failures > 3) {
      std::println(
          stderr,
          "settings_search_test: {}: {} failures in total",
          language.code,
          failures
      );
    }
    totalFailures += failures;
  }
  TEST_CHECK(totalFailures == 0);

  // Verify 6 collapsible sidebar groups and 30 categories.
  const auto groups = settings::settingsSidebarGroups();
  TEST_CHECK(groups.size() == 6);
  const auto descriptors = settings::settingsSectionDescriptors();
  TEST_CHECK(descriptors.size() == 30);
  for (const auto& group : groups) {
    int count = 0;
    for (const auto& desc : descriptors) {
      if (desc.sidebarGroup == group) {
        ++count;
      }
    }
    TEST_CHECK(count > 0);
  }
  TEST_CHECK(
      settings::settingsSectionSidebarGroup(settings::SettingsSection::Keybinds)
      == settings::SettingsSidebarGroupId::Advanced
  );
  TEST_CHECK(
      settings::settingsSectionSidebarGroup(settings::SettingsSection::Hooks)
      == settings::SettingsSidebarGroupId::Advanced
  );
  TEST_CHECK(
      settings::settingsSectionSidebarGroup(settings::SettingsSection::Compositor)
      == settings::SettingsSidebarGroupId::Advanced
  );
  TEST_CHECK(
      settings::settingsSectionSidebarGroup(settings::SettingsSection::Plugins)
      == settings::SettingsSidebarGroupId::Advanced
  );

  // Verify unified Compositor under both Niri and Umbriel RegistryEnvironment.
  {
    settings::RegistryEnvironment niriEnv;
    niriEnv.niriBackdropSupported = true;
    niriEnv.niriOverviewTypeToLaunchSupported = true;
    TEST_CHECK(settings::effectiveCompositorName(niriEnv) == "Niri");
    const auto niriSubs =
        settings::settingsSubsectionsFor(settings::SettingsSection::Compositor, niriEnv);
    TEST_CHECK(niriSubs.size() == 2);
    TEST_CHECK(niriSubs[0].id == "overview");
    TEST_CHECK(niriSubs[1].id == "backdrop");
    const auto niriReg = settings::buildSettingsRegistry(config, nullptr, nullptr, niriEnv);
    bool sawNiriOverview = false;
    bool sawNiriBackdrop = false;
    for (const auto& entry : niriReg) {
      if (entry.section == settings::SettingsSection::Compositor) {
        if (entry.subsection == "overview") {
          sawNiriOverview = true;
        }
        if (entry.subsection == "backdrop") {
          sawNiriBackdrop = true;
        }
      }
    }
    TEST_CHECK(sawNiriOverview && sawNiriBackdrop);
  }
  {
    settings::RegistryEnvironment umbrielEnv;
    umbrielEnv.umbrielOverviewTypeToLaunchSupported = true;
    TEST_CHECK(settings::effectiveCompositorName(umbrielEnv) == "Umbriel");
    const auto umbrielSubs =
        settings::settingsSubsectionsFor(settings::SettingsSection::Compositor, umbrielEnv);
    TEST_CHECK(umbrielSubs.size() == 2);
    TEST_CHECK(umbrielSubs[0].id == "audio");
    TEST_CHECK(umbrielSubs[1].id == "overview");
    const auto umbrielReg = settings::buildSettingsRegistry(config, nullptr, nullptr, umbrielEnv);
    bool sawUmbrielAudio = false;
    bool sawUmbrielOverview = false;
    for (const auto& entry : umbrielReg) {
      if (entry.section == settings::SettingsSection::Compositor) {
        if (entry.subsection == "audio") {
          sawUmbrielAudio = true;
        }
        if (entry.subsection == "overview") {
          sawUmbrielOverview = true;
        }
      }
    }
    TEST_CHECK(sawUmbrielAudio && sawUmbrielOverview);
  }

  // Verify every registry entry maps to a declared subsection of its category.
  {
    const settings::RegistryEnvironment defaultEnv;
    const auto reg = settings::buildSettingsRegistry(config, nullptr, nullptr, defaultEnv);
    TEST_CHECK(!reg.empty());
    for (const auto& entry : reg) {
      const auto subs = settings::settingsSubsectionsFor(entry.section, defaultEnv);
      if (subs.empty()) {
        continue;
      }
      bool foundSub = false;
      for (const auto& sub : subs) {
        if (sub.id == entry.subsection) {
          foundSub = true;
          break;
        }
      }
      TEST_CHECK(foundSub);
    }
  }

  // Verify legacy context routing aliases.
  TEST_CHECK(
      settings::resolveLegacySettingsContext("screenshot/screen-recorder")
      == std::pair<std::string, std::string>{"screenshot", "recording"}
  );
  TEST_CHECK(
      settings::resolveLegacySettingsContext("shell")
      == std::pair<std::string, std::string>{"general", "settings-behaviour"}
  );
  TEST_CHECK(
      settings::resolveLegacySettingsContext("security")
      == std::pair<std::string, std::string>{"privacy", ""}
  );
  TEST_CHECK(
      settings::resolveLegacySettingsContext("haze")
      == std::pair<std::string, std::string>{"appearance", "nebula-haze"}
  );
  TEST_CHECK(
      settings::resolveLegacySettingsContext("niri")
      == std::pair<std::string, std::string>{"compositor", ""}
  );
  TEST_CHECK(
      settings::resolveLegacySettingsContext("umbriel")
      == std::pair<std::string, std::string>{"compositor", ""}
  );
  TEST_CHECK(
      settings::resolveLegacySettingsContext("bar")
      == std::pair<std::string, std::string>{"bar", ""}
  );
  TEST_CHECK(
      settings::resolveLegacySettingsContext("plugins")
      == std::pair<std::string, std::string>{"plugins", ""}
  );

  // Verify SettingsNavigationController temporary Advanced reveal without mutating saved flag.
  {
    ui::SettingsNavigationController nav;
    ui::SettingsDisclosureState disclosure(ui::SettingsDisclosureState::Mode::DefaultFirstOrAll);
    nav.setSavedShowAdvanced(false);
    TEST_CHECK(!nav.effectiveShowAdvanced());
    TEST_CHECK(!nav.temporaryAdvancedReveal());

    const ui::SettingsDestination advDest{
        .categoryId = "general",
        .sectionId = "settings-behaviour",
        .groupId = "general",
        .settingKey = "settings_window_translucent",
        .requiresAdvanced = true,
    };
    nav.navigateTo(advDest, &disclosure);
    disclosure.setExpanded("general:settings-behaviour", "general", true);

    TEST_CHECK(!nav.savedShowAdvanced());
    TEST_CHECK(nav.temporaryAdvancedReveal());
    TEST_CHECK(nav.effectiveShowAdvanced());
    TEST_CHECK(nav.activeCategoryId() == "general");
    TEST_CHECK(nav.activeSectionId() == "settings-behaviour");
    TEST_CHECK(disclosure.isExpanded("general:settings-behaviour", "general"));

    TEST_CHECK(nav.clearTemporaryReveal());
    TEST_CHECK(!nav.temporaryAdvancedReveal());
    TEST_CHECK(!nav.effectiveShowAdvanced());
    TEST_CHECK(!nav.savedShowAdvanced());
  }
}
