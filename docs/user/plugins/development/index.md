# Plugin Development

A plugin is a directory with a static `plugin.toml` manifest and one or more [Luau](https://luau.org) entry scripts. Each entry runs in its own isolated Luau VM, off the UI thread, with per-call time budgets - a slow or crashing script never stalls the shell. Plugins are trusted code: installing one is equivalent to running a user-owned script.

```
my-plugin/
  plugin.toml          # manifest: identity + entries + settings schema
  widget.luau          # an entry script
  translations/en.json # optional i18n bundle (flattened, dotted keys)
  data.txt             # any files your scripts read at runtime
```

Noctalia's [Example plugin](https://github.com/noctalia-dev/official-plugins/tree/main/example) is an upstream reference for widgets, services, shortcuts and shared state. See [Workflow & Publishing](workflow.md) for the Nythera commands and [Plugin API Versions](plugin-api.md) for the capabilities available in your build.

## Development reference

| Page                                                            | Use it for                                                                        |
| --------------------------------------------------------------- | --------------------------------------------------------------------------------- |
| [Manifest & Settings](manifest.md)   | `plugin.toml`, entry declarations, and typed settings schemas                     |
| [Entry Scripts](entries.md)          | Luau lifecycle functions and APIs for widgets, shortcuts, and launcher providers  |
| [Declarative UI](declarative-ui.md)  | `desktopWidget.*`, `panel.*`, `layer.*`, and the shared `ui.*` control vocabulary |
| [Runtime API](runtime-api.md)        | `nythera.*` host capabilities and shared plugin state                             |
| [Plugin API Versions](plugin-api.md) | Compatibility levels and the capabilities introduced by each version              |
| [Workflow & Publishing](workflow.md) | Local development, IPC testing, source repos, and catalogue metadata                |

## Minimal widget

```toml
id         = "me/hello"
name       = "Hello"
version    = "1.0.0"
plugin_api = 3
author     = "me"

[[widget]]
id    = "hello"
entry = "widget.luau"
```

```lua
function update()
  nythera.setUpdateInterval(1000)
  barWidget.setGlyph("puzzle")
  barWidget.setText("Hello")
end

function onClick()
  nythera.notify("Hello", "you clicked me")
end
```
