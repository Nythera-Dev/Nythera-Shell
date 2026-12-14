#include "scripting/luau_host.h"
#include "scripting/script_api_context.h"
#include "system/desktop_entry.h"
#include "tests/test_check.h"
#include "tests/test_isolation.h"

#include <algorithm>
#include <filesystem>
#include <format>
#include <fstream>
#include <string>
#include <string_view>

namespace fs = std::filesystem;

namespace {

  void writeDesktopEntry(
      const fs::path& dir,
      std::string_view id,
      std::string_view name,
      std::string_view icon,
      std::string_view wmClass
  ) {
    std::ofstream(dir / (std::string(id) + ".desktop"))
        << "[Desktop Entry]\n"
        << "Type=Application\n"
        << "Name="
        << name
        << "\n"
        << "Exec="
        << id
        << "\n"
        << "Icon="
        << icon
        << "\n"
        << "StartupWMClass="
        << wmClass
        << "\n";
  }

} // namespace

int main() {
  return nythera::test::runTest([] {
    const nythera::test::ScopedTestEnv env({.prefix = "nythera-app-icon-path", .setXdgDirs = true});
    const auto& data = env.data();
    const fs::path applications = data / "applications";
    const fs::path pixmaps = data / "pixmaps";
    fs::create_directories(applications);
    fs::create_directories(pixmaps);

    // Shaped like com.microsoft.VSCode / com.microsoft.VSCodeInsiders (issue #5250), with made-up
    // names because the scan always appends /usr/share and host entries or themed icons must not
    // interfere.
    writeDesktopEntry(
        applications,
        "org.example.NoctaliaSample",
        "Noctalia Sample",
        "noctaliasample",
        "org.example.NoctaliaSample"
    );
    writeDesktopEntry(
        applications,
        "org.example.NoctaliaSampleInsiders",
        "Noctalia Sample - Insiders",
        "noctaliasample-insiders",
        "org.example.NoctaliaSampleInsiders"
    );
    writeDesktopEntry(
        applications,
        "org.example.noctaliawrapped",
        "Wrapped Sample",
        "org.example.noctaliawrapped",
        ""
    );
    for (const char* icon :
         {"noctaliasample.png", "noctaliasample-insiders.png", "org.example.noctaliawrapped.png"}) {
      std::ofstream(pixmaps / icon) << "png";
    }

    // Populates the snapshot the binding reads.
    const auto& entries = desktopEntries();
    for (const auto* id :
         {"org.example.NoctaliaSample",
          "org.example.NoctaliaSampleInsiders",
          "org.example.noctaliawrapped"}) {
      TEST_CHECK(std::ranges::find(entries, id, &DesktopEntry::id) != entries.end());
    }

    scripting::ScriptApiContext api;
    LuauHost host(api, "test/plugin:service");
    const std::string px = pixmaps.string() + "/";
    TEST_CHECK(host.exec(
        "=app-icon-path",
        std::format(
            R"(
    local px = "{}"
    -- Raw icon name: must not be token-matched to org.example.NoctaliaSample.
    assert(nythera.appIconPath("noctaliasample-insiders") == px .. "noctaliasample-insiders.png")
    -- Absolute paths are returned as-is when they exist, nil otherwise.
    assert(nythera.appIconPath(px .. "noctaliasample-insiders.png") == px .. "noctaliasample-insiders.png")
    assert(nythera.appIconPath(px .. "missing-noctaliasample.png") == nil)
    -- Exact desktop-entry ids and raw names keep working.
    assert(nythera.appIconPath("org.example.NoctaliaSampleInsiders") == px .. "noctaliasample-insiders.png")
    assert(nythera.appIconPath("noctaliasample") == px .. "noctaliasample.png")
    -- Window app ids still reach the taskbar heuristics (#4571).
    assert(nythera.appIconPath(".noctaliawrapped-gui-wrapped") == px .. "org.example.noctaliawrapped.png")
    -- No bare "noctalia" token: an installed dev.noctalia.Noctalia entry would token-match it.
    assert(nythera.appIconPath("noctaliamissing-app") == nil)
  )",
            px
        )
    ));
  });
}
