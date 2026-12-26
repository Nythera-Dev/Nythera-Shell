#include "i18n/i18n_service.h"
#include "launcher/app_provider.h"
#include "system/desktop_entry.h"
#include "tests/test_check.h"
#include "tests/test_isolation.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <ranges>
#include <string>
#include <string_view>
#include <unistd.h>

namespace {

  const DesktopEntry& findEntry(std::string_view id) {
    const auto& entries = desktopEntries();
    const auto match = std::ranges::find(entries, id, &DesktopEntry::id);
    TEST_CHECK(match != entries.end());
    return *match;
  }

  const LauncherResult&
  findResult(const std::vector<LauncherResult>& results, std::string_view title) {
    const auto match = std::ranges::find(results, title, &LauncherResult::title);
    TEST_CHECK(match != results.end());
    return *match;
  }

} // namespace

int main(int argc, char* argv[]) {
  namespace fs = std::filesystem;

  TEST_CHECK(argc == 2);
  setenv("NYTHERA_ASSETS_DIR", argv[1], 1);
  unsetenv("LC_ALL");
  unsetenv("LC_MESSAGES");
  setenv("LANG", "zh_CN.UTF-8", 1);

  const nythera::test::ScopedTempDir fixture("nythera-desktop-entry-locale");
  const fs::path& root = fixture.path();
  const fs::path applications = root / "data/applications";
  fs::create_directories(applications);
  {
    std::ofstream entry(applications / "nythera-locale-probe.desktop");
    entry
        << "[Desktop Entry]\n"
        << "Type=Application\n"
        << "Name=Disk Locale Probe\n"
        << "Name[en@shaw]=𐑛𐑦𐑕𐑒 Locale Probe\n"
        << "Name[ru]=Диски Locale Probe\n"
        << "Name[pt_BR]=Discos Locale Probe\n"
        << "Name[zh]=磁盘 Locale Probe\n"
        << "Name[zh_CN]=软件\n"
        << "GenericName=Storage Utility\n"
        << "GenericName[ru]=Дисковая утилита\n"
        << "Keywords=disk;storage;\n"
        << "Keywords[ru]=диск;хранилище;\n"
        << "Exec=nythera-locale-probe\n";
  }
  {
    std::ofstream unrelatedTranslationEntry(
        applications / "nythera-unrelated-translation-probe.desktop"
    );
    unrelatedTranslationEntry
        << "[Desktop Entry]\n"
        << "Type=Application\n"
        << "Name=Disk Locale Probe Two\n"
        << "Name[de]=Quelle Explorer\n"
        << "Exec=nythera-unrelated-translation-probe\n";
  }
  {
    std::ofstream realMatchEntry(applications / "nythera-real-match-probe.desktop");
    realMatchEntry
        << "[Desktop Entry]\n"
        << "Type=Application\n"
        << "Name=Explorer Notes\n"
        << "Exec=nythera-real-match-probe\n";
  }
  {
    std::ofstream sharedAliasEntry(applications / "nythera-shared-alias-probe.desktop");
    sharedAliasEntry
        << "[Desktop Entry]\n"
        << "Type=Application\n"
        << "Name=Default Name\n"
        << "Name[en]=Shared Alias Name\n"
        << "Name[de]=Shared Alias Name\n"
        << "Name[fr]=Shared Alias Name\n"
        << "Name[ja]=Shared Alias Name\n"
        << "Exec=nythera-shared-alias-probe\n";
  }

  setenv("XDG_DATA_HOME", (root / "data").c_str(), 1);
  setenv("XDG_DATA_DIRS", (root / "empty").c_str(), 1);

  i18n::Service::instance().init();
  TEST_CHECK(i18n::Service::instance().language() == "zh-Hans");
  TEST_CHECK(i18n::Service::instance().requestedLanguage() == "zh-CN");
  setDesktopEntryLanguage(i18n::Service::instance().requestedLanguage());
  TEST_CHECK(findEntry("nythera-locale-probe").name == "软件");

  setDesktopEntryLanguage("en");
  TEST_CHECK(findEntry("nythera-locale-probe").name == "Disk Locale Probe");

  AppProvider provider(nullptr, nullptr);
  provider.initialize();
  const auto translatedSearch = provider.query("Диск");
  TEST_CHECK(
      findResult(translatedSearch, "Disk Locale Probe").id
      == (applications / "nythera-locale-probe.desktop")
  );
  TEST_CHECK(findResult(translatedSearch, "Disk Locale Probe").appIcon);

  const std::uint64_t englishVersion = desktopEntriesVersion();
  setDesktopEntryLanguage("ru");
  const DesktopEntry& russian = findEntry("nythera-locale-probe");
  TEST_CHECK(desktopEntriesVersion() > englishVersion);
  TEST_CHECK(russian.name == "Диски Locale Probe");
  TEST_CHECK(russian.genericName == "Дисковая утилита");
  TEST_CHECK(russian.keywords == "диск;хранилище;");

  setDesktopEntryLanguage("pt-BR");
  TEST_CHECK(findEntry("nythera-locale-probe").name == "Discos Locale Probe");

  setDesktopEntryLanguage("en");
  const auto explorerSearch = provider.query("explor");
  const double realMatchScore = findResult(explorerSearch, "Explorer Notes").score;
  const double unrelatedTranslationScore =
      findResult(explorerSearch, "Disk Locale Probe Two").score;
  TEST_CHECK(realMatchScore > unrelatedTranslationScore);
  TEST_CHECK(explorerSearch.front().title == "Explorer Notes");
  TEST_CHECK(unrelatedTranslationScore < 100.0);

  setDesktopEntryLanguage("pt-BR");
  const DesktopEntry& sharedAlias = findEntry("nythera-shared-alias-probe");
  TEST_CHECK(sharedAlias.name == "Default Name");
  TEST_CHECK(std::ranges::contains(sharedAlias.localizedNamesLower, "shared alias name"));
  TEST_CHECK(!std::ranges::contains(sharedAlias.otherLocalizedNamesLower, "shared alias name"));
  const auto sharedAliasSearch = provider.query("shared alias");
  TEST_CHECK(findResult(sharedAliasSearch, "Default Name").score >= 1'500.0);

  return 0;
}
