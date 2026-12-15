#include "cli/shell_completions.h"

#include "cli/completions.h"
#include "cli/parse.h"
#include "cli/schema_root.h"

#include <print>
#include <span>
#include <string_view>

namespace nythera::cli {
  namespace {
    constexpr std::string_view kBashPluginProviders = R"NYTHERA(_nythera_plugins_enabled() {
  local words="$(nythera msg plugins list 2>/dev/null | awk '$4 == "enabled" {print $1}')"
  COMPREPLY=( $(compgen -W "$words" -- "$cur") )
}

_nythera_plugins_disabled() {
  local words="$(nythera msg plugins list 2>/dev/null | awk '$4 == "disabled" {print $1}')"
  COMPREPLY=( $(compgen -W "$words" -- "$cur") )
}

_nythera_plugin_prefix() {
  local words="$(nythera msg plugins list 2>/dev/null | awk '$4 == "enabled" {print $1":"}')"
  compopt -o nospace 2>/dev/null
  COMPREPLY=( $(compgen -W "$words" -- "$cur") )
}

)NYTHERA";

    constexpr std::string_view kZshPluginProviders = R"NYTHERA(_nythera_plugins_enabled() {
  local -a plugins
  plugins=(${(f)"$(nythera msg plugins list 2>/dev/null | awk '$4 == "enabled" {print $1}')"})
  if [[ ${#plugins[@]} -gt 0 ]]; then
    _values 'enabled plugin' $plugins
  else
    _message 'no enabled plugins found'
  fi
}

_nythera_plugins_disabled() {
  local -a plugins
  plugins=(${(f)"$(nythera msg plugins list 2>/dev/null | awk '$4 == "disabled" {print $1}')"})
  if [[ ${#plugins[@]} -gt 0 ]]; then
    _values 'disabled plugin' $plugins
  else
    _message 'no disabled plugins found'
  fi
}

_nythera_plugin_prefix() {
  local -a plugins
  plugins=(${(f)"$(nythera msg plugins list 2>/dev/null | awk '$4 == "enabled" {print $1":"}')"})
  if [[ ${#plugins[@]} -gt 0 ]]; then
    compadd -S '' -a plugins
  else
    _message 'no enabled plugins found'
  fi
}

)NYTHERA";

    constexpr std::string_view kFishPluginProviders = R"NYTHERA(function __nythera_plugins_enabled
    nythera msg plugins list 2>/dev/null | awk '$4 == "enabled" {print $1}'
end

function __nythera_plugins_disabled
    nythera msg plugins list 2>/dev/null | awk '$4 == "disabled" {print $1}'
end

function __nythera_plugin_prefix
    nythera msg plugins list 2>/dev/null | awk '$4 == "enabled" {print $1":"}'
end

)NYTHERA";
  } // namespace

  int runCompletionsCli(int argc, char* argv[]) {
    auto parsed = parseOrReport(
        kCompletionsCmd,
        "nythera completions",
        std::span<char* const>{argv + 2, static_cast<std::size_t>(argc - 2)}
    );
    if (!parsed) {
      return 1;
    }
    if (parsed->helpRequested) {
      return 0;
    }

    const std::string_view shell = parsed->positionals.front();
    if (shell == "bash") {
      std::print("{}", generateBash(kRootCmd, kBashPluginProviders));
    } else if (shell == "zsh") {
      std::print("{}", generateZsh(kRootCmd, kZshPluginProviders));
    } else {
      std::print("{}", generateFish(kRootCmd, kFishPluginProviders));
    }
    return 0;
  }

} // namespace nythera::cli
