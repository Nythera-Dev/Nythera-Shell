#include "config/config_service.h"
#include "ipc/ipc_service.h"
#include "scripting/plugin_source_paths.h"
#include "shell/config/config_validation_hooks.h"
#include "tests/test_check.h"
#include "tests/test_isolation.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <string_view>
#include <variant>

namespace {

  void writeFile(const std::filesystem::path& path, std::string_view content) {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream out(path, std::ios::trunc);
    TEST_CHECK(out << content);
  }

  std::string readFile(const std::filesystem::path& path) {
    std::ifstream in(path);
    TEST_CHECK(in);
    std::stringstream buffer;
    buffer << in.rdbuf();
    return buffer.str();
  }

} // namespace

int main() {
  return nythera::test::runTest([] {
    const nythera::test::ScopedTestEnv env(
        {.prefix = "nythera-config-set-ipc", .setXdgDirs = true}
    );
    const auto configPath = env.config() / "nythera" / "shell" / "config.toml";
    writeFile(configPath, "[plugins]\nenabled = [\"me/demo\"]\n");
    writeFile(
        scripting::plugin_paths::localSourceRoot() / "demo" / "plugin.toml",
        "id = \"me/demo\"\n"
        "name = \"Demo\"\n"
        "version = \"1.0.0\"\n"
        "plugin_api = 3\n"
        "[[setting]]\n"
        "key = \"enabled\"\n"
        "type = \"bool\"\n"
        "label_key = \"settings.enabled.label\"\n"
        "default = false\n"
        "[[setting]]\n"
        "key = \"label\"\n"
        "type = \"string\"\n"
        "label_key = \"settings.label.label\"\n"
        "default = \"\"\n"
        "[[widget]]\n"
        "id = \"main\"\n"
        "entry = \"main.luau\"\n"
    );
    ConfigService config{
        nythera::config::shell::validator(),
        nythera::config::shell::overrideEffectivenessChecker()
    };
    IpcService ipc;
    config.registerIpc(ipc);

    // A bare dotted path keeps working.
    TEST_CHECK(ipc.execute("config-set shell.font_family 'Noto Sans'") == "ok\n");
    TEST_CHECK(config.config().shell.fontFamily == "Noto Sans");

    // Quoted key segments and multi-word values must survive both persistence and reload.
    TEST_CHECK(ipc.execute(R"(config-set plugin_settings."me/demo".enabled true)") == "ok\n");
    TEST_CHECK(
        ipc.execute(R"(config-set   plugin_settings.'me/demo'.label   "two words")") == "ok\n"
    );
    const auto saved = readFile(configPath);
    const auto table = toml::parse(saved);
    const auto plugin = table["plugin_settings"]["me/demo"];
    TEST_CHECK(plugin["enabled"].value<bool>() == true);
    TEST_CHECK(plugin["label"].value<std::string>() == "two words");
    config.forceReload();
    const auto& settings = config.config().plugins.pluginSettings.at("me/demo");
    TEST_CHECK(std::get<bool>(settings.at("enabled")));
    TEST_CHECK(std::get<std::string>(settings.at("label")) == "two words");

    // Validation still applies to the plugin's declared settings.
    TEST_CHECK(
        ipc.execute(R"(config-set plugin_settings."me/demo".enabled 'yes')").starts_with("error: ")
    );

    // A missing value or an unterminated quote is rejected, not guessed at.
    TEST_CHECK(
        ipc.execute("config-set shell.font_family").starts_with("error: expected arguments")
    );
    TEST_CHECK(ipc.execute(R"(config-set plugin_settings."me/demo.enabled true)")
                   .starts_with("error: expected arguments"));
    TEST_CHECK(readFile(configPath) == saved);
  });
}
