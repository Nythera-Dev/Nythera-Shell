#include "shell/control_center/tabs/audio_tab.h"
#include "system/desktop_entry.h"
#include "tests/test_check.h"

#include <vector>

namespace {

  void testDesktopEntryMatchingPrefersExactNameAndAppSuffixOverVendorPrefix() {
    // Entries are sorted alphabetically by name, matching DesktopEntry cache order.
    DesktopEntry helper;
    helper.id = "dev.nythera.helper";
    helper.name = "Helper";
    helper.icon = "dev.nythera.helper";

    DesktopEntry nythera;
    nythera.id = "dev.nythera.Nythera";
    nythera.name = "Nythera";
    nythera.icon = "nythera";

    DesktopEntry nautilus;
    nautilus.id = "org.gnome.Nautilus";
    nautilus.name = "Files";
    nautilus.icon = "org.gnome.Nautilus";

    DesktopEntry gnomeTerminal;
    gnomeTerminal.id = "org.gnome.Terminal";
    gnomeTerminal.name = "Terminal";
    gnomeTerminal.icon = "org.gnome.Terminal";

    DesktopEntry workProfile;
    workProfile.id = "work-profile";
    workProfile.name = "AAA Work Profile";
    workProfile.icon = "librewolf";

    DesktopEntry librewolf;
    librewolf.id = "librewolf";
    librewolf.name = "LibreWolf";
    librewolf.icon = "librewolf";

    const std::vector<DesktopEntry> entries{
        workProfile,
        nautilus,
        helper,
        librewolf,
        nythera,
        gnomeTerminal,
    };

    // Exact name / reverse-DNS app suffix ("Nythera") beats vendor-prefix match
    // ("dev.nythera.helper").
    const DesktopEntry* matchedNythera = AudioTab::matchDesktopEntryByTerm("Nythera", entries);
    TEST_CHECK(matchedNythera != nullptr && matchedNythera->id == "dev.nythera.Nythera");

    // Exact reverse-DNS app suffix ("nautilus") matches even when Name is "Files".
    const DesktopEntry* matchedNautilus = AudioTab::matchDesktopEntryByTerm("nautilus", entries);
    TEST_CHECK(matchedNautilus != nullptr && matchedNautilus->id == "org.gnome.Nautilus");

    // Exact id ("librewolf") still beats an earlier entry sharing Icon=librewolf.
    const DesktopEntry* matchedLibrewolf = AudioTab::matchDesktopEntryByTerm("librewolf", entries);
    TEST_CHECK(matchedLibrewolf != nullptr && matchedLibrewolf->id == "librewolf");

    // Blank and unmatched terms return nullptr.
    TEST_CHECK(AudioTab::matchDesktopEntryByTerm("", entries) == nullptr);
    TEST_CHECK(AudioTab::matchDesktopEntryByTerm("   ", entries) == nullptr);
    TEST_CHECK(AudioTab::matchDesktopEntryByTerm("no-such-app", entries) == nullptr);
  }

} // namespace

int main() {
  testDesktopEntryMatchingPrefersExactNameAndAppSuffixOverVendorPrefix();
  return 0;
}
