#include "config/config_service.h"
#include "config/config_types.h"
#include "tests/test_check.h"
#include "tests/test_isolation.h"

#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>

namespace {

  class TestRoot {
  public:
    explicit TestRoot(std::string_view name) : env({.prefix = name, .setXdgDirs = true}) {}
    std::filesystem::path base(std::string_view name) const { return env.work() / name; }
    std::filesystem::path userDir() const { return env.config() / "nythera" / "shell"; }
    nythera::test::ScopedTestEnv env;
  };

  void writeFile(const std::filesystem::path& path, const std::string_view content) {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream out(path, std::ios::trunc);
    TEST_CHECK(out << content);
  }

  void writeWallpaper(const std::filesystem::path& path, const std::string_view wallpaper) {
    writeFile(
        path,
        std::string("[wallpaper.default]\npath = \"") + std::string(wallpaper) + "\"\n"
    );
  }

  void checkSystemLayerKeepsBuiltinDefaults() {
    const TestRoot root("nythera-system-layer-defaults");
    const nythera::test::ScopedEnvVar dirs("XDG_CONFIG_DIRS", root.base("vendor").string());
    writeWallpaper(
        root.base("vendor") / "nythera" / "shell" / "10-vendor.toml",
        "/usr/share/backgrounds/vendor.png"
    );

    const ConfigService config;
    TEST_CHECK(config.getWallpaperPath("DP-1") == "/usr/share/backgrounds/vendor.png");
    TEST_CHECK(!config.config().bars.empty());
    TEST_CHECK(!config.config().idle.behaviors.empty());
    TEST_CHECK(!config.config().shell.session.actions.empty());
  }

  void checkFirstSystemBaseIsMostImportant() {
    const TestRoot root("nythera-system-layer-order");
    const nythera::test::ScopedEnvVar dirs(
        "XDG_CONFIG_DIRS",
        root.base("admin").string() + ":" + root.base("vendor").string()
    );
    writeWallpaper(root.base("admin") / "nythera" / "shell" / "config.toml", "/admin.png");
    writeWallpaper(root.base("vendor") / "nythera" / "shell" / "config.toml", "/vendor.png");

    const ConfigService config;
    TEST_CHECK(config.getWallpaperPath("DP-1") == "/admin.png");
  }

  void checkRepeatedSystemBaseKeepsFirstPosition() {
    const TestRoot root("nythera-system-layer-repeat");
    const std::string admin = root.base("admin").string();
    const nythera::test::ScopedEnvVar dirs(
        "XDG_CONFIG_DIRS",
        admin + ":" + root.base("vendor").string() + ":" + admin + "/"
    );
    writeWallpaper(root.base("admin") / "nythera" / "shell" / "config.toml", "/admin.png");
    writeWallpaper(root.base("vendor") / "nythera" / "shell" / "config.toml", "/vendor.png");

    const ConfigService config;
    TEST_CHECK(config.getWallpaperPath("DP-1") == "/admin.png");
  }

  void checkUserAndSettingsOutrankSystem() {
    const TestRoot root("nythera-system-layer-precedence");
    const nythera::test::ScopedEnvVar dirs("XDG_CONFIG_DIRS", root.base("vendor").string());
    writeWallpaper(root.base("vendor") / "nythera" / "shell" / "config.toml", "/vendor.png");
    writeWallpaper(root.userDir() / "config.toml", "/user.png");

    ConfigService config;
    TEST_CHECK(config.getWallpaperPath("DP-1") == "/user.png");
    config.setWallpaperPath(std::nullopt, "/picked.png");
    config.forceReload();
    TEST_CHECK(config.getWallpaperPath("DP-1") == "/picked.png");
  }

  void checkUserAutoloadOptOutKeepsSystemLayer() {
    const TestRoot root("nythera-system-layer-autoload");
    const nythera::test::ScopedEnvVar dirs("XDG_CONFIG_DIRS", root.base("vendor").string());
    writeFile(
        root.base("vendor") / "nythera" / "shell" / "config.toml",
        "[theme]\nmode = \"light\"\n"
    );
    writeFile(root.userDir() / "config.toml", "[include]\nautoload = false\n");
    writeWallpaper(root.userDir() / "other.toml", "/skipped.png");

    const ConfigService config;
    TEST_CHECK(config.config().theme.mode == ThemeMode::Light);
    TEST_CHECK(config.getWallpaperPath("DP-1") != "/skipped.png");
  }

  void checkUserDirListedAsSystemBaseKeepsUserPrecedence() {
    const TestRoot root("nythera-system-layer-user-dir");
    const nythera::test::ScopedEnvVar dirs(
        "XDG_CONFIG_DIRS",
        root.base("vendor").string() + ":" + root.env.config().string()
    );
    writeWallpaper(root.base("vendor") / "nythera" / "shell" / "config.toml", "/vendor.png");
    writeWallpaper(root.userDir() / "config.toml", "/user.png");

    const ConfigService config;
    TEST_CHECK(config.getWallpaperPath("DP-1") == "/user.png");
  }

  void checkConfigSymlinkLookupFailure() {
    const TestRoot root("nythera-config-symlink");
    const nythera::test::ScopedEnvVar dirs("XDG_CONFIG_DIRS", root.base("vendor").string());
    const auto target = root.base("dots") / "wallpaper.toml";
    const auto link = root.userDir() / "extra.toml";
    writeWallpaper(target, "/original.png");
    std::filesystem::create_directories(root.userDir());
    std::filesystem::create_symlink(target, link);

    ConfigService config;
    TEST_CHECK(config.getWallpaperPath("DP-1") == "/original.png");

    // A loop makes status fail even when the test runs as root.
    std::filesystem::remove(target);
    std::filesystem::create_symlink(target.filename(), target);
    config.forceReload();
    TEST_CHECK(config.getWallpaperPath("DP-1") == "/original.png");

    writeWallpaper(root.userDir() / "config.toml", "/other.png");
    config.forceReload();
    TEST_CHECK(config.getWallpaperPath("DP-1") == "/original.png");
    TEST_CHECK(config.buildSupportReport().contains("config.toml"));

    std::filesystem::remove(target);
    config.forceReload();
    TEST_CHECK(config.getWallpaperPath("DP-1") == "/other.png");

    writeWallpaper(target, "/restored.png");
    config.forceReload();
    TEST_CHECK(config.getWallpaperPath("DP-1") == "/restored.png");
  }

} // namespace

int main(const int argc, char** argv) {
  TEST_CHECK(argc == 2);
  return nythera::test::runTest([&] {
    const nythera::test::ScopedEnvVar assets("NYTHERA_ASSETS_DIR", argv[1]);
    checkSystemLayerKeepsBuiltinDefaults();
    checkFirstSystemBaseIsMostImportant();
    checkRepeatedSystemBaseKeepsFirstPosition();
    checkUserAndSettingsOutrankSystem();
    checkConfigSymlinkLookupFailure();
    checkUserAutoloadOptOutKeepsSystemLayer();
    checkUserDirListedAsSystemBaseKeepsUserPrecedence();
  });
}
