#include "app/shell_identity.h"
#include "config/application_paths.h"
#include "tests/test_isolation.h"

#include <cstdlib>
#include <filesystem>

namespace {

  void unsetCacheEnv() {
    unsetenv("NYTHERA_CACHE_HOME");
    unsetenv("XDG_CACHE_HOME");
    unsetenv("HOME");
  }

} // namespace

int main() {
  return nythera::test::runTest([] {
    const nythera::test::ScopedTestEnv env({.prefix = "nythera-shell-cache-dir"});
    const std::filesystem::path customNythera = env.root() / "nythera-cache";
    const std::filesystem::path customXdg = env.root() / "xdg-cache";
    const std::filesystem::path customHome = env.root() / "home";

    unsetCacheEnv();
    TEST_CHECK(FileUtils::applicationCacheDir(kShellApplicationPathScope, true).empty());

    setenv("HOME", "relative/home", 1);
    setenv("XDG_CACHE_HOME", "relative/xdg", 1);
    setenv("NYTHERA_CACHE_HOME", "relative/nythera", 1);
    TEST_CHECK(FileUtils::applicationCacheDir(kShellApplicationPathScope, true).empty());

    unsetCacheEnv();
    setenv("HOME", customHome.c_str(), 1);
    TEST_CHECK(
        FileUtils::applicationCacheDir(kShellApplicationPathScope, true)
        == customHome / ".cache" / "nythera" / "shell"
    );

    setenv("XDG_CACHE_HOME", "relative/xdg", 1);
    TEST_CHECK(
        FileUtils::applicationCacheDir(kShellApplicationPathScope, true)
        == customHome / ".cache" / "nythera" / "shell"
    );

    setenv("XDG_CACHE_HOME", customXdg.c_str(), 1);
    TEST_CHECK(
        FileUtils::applicationCacheDir(kShellApplicationPathScope, true)
        == customXdg / "nythera" / "shell"
    );

    setenv("NYTHERA_CACHE_HOME", "relative/nythera", 1);
    TEST_CHECK(
        FileUtils::applicationCacheDir(kShellApplicationPathScope, true)
        == customXdg / "nythera" / "shell"
    );

    setenv("NYTHERA_CACHE_HOME", customNythera.c_str(), 1);
    TEST_CHECK(
        FileUtils::applicationCacheDir(kShellApplicationPathScope, true)
        == customNythera / "nythera" / "shell"
    );
  });
}
