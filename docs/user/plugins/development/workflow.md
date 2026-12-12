# Workflow & Publishing

## Local development

Put the plugin directory, with its `plugin.toml` and Luau entry files, under `~/.local/share/nythera/shell/plugins/`. If you set `XDG_DATA_HOME`, use `$XDG_DATA_HOME/nythera/shell/plugins/`. See [File locations](../../configuration/index.md#file-locations) for Nythera-specific directory overrides.

To edit plugins in a local checkout, add the checkout as a `path` source. The source root contains one subdirectory per plugin. For `me/hello`, put the manifest at `hello/plugin.toml` inside that root. Nythera scans the subdirectories for manifests when the root has no `catalog.toml`.

```sh
nythera msg plugins source add my-dev path ~/dev/my-plugins
```

Enable the plugin in **Settings → Plugins** or run `nythera msg plugins enable me/hello`. For a bar widget, add an instance with the bar's Add-widget picker. Changes to loaded Luau files hot-reload. After editing the manifest, run `nythera msg config-reload` to rescan it.

When the same manifest ID exists in several locations, the Shell registry loads the highest-precedence compatible copy. The local data directory takes precedence over configured sources, and later configured sources take precedence over earlier ones. Use the original manifest ID when testing a local override of an upstream plugin.

Noctalia's [Example plugin](https://github.com/noctalia-dev/official-plugins/tree/main/example) demonstrates several entry types. Nythera exposes the `nythera` Luau global and translates the upstream `noctalia` identifier when loading scripts and modules. Upstream manifest IDs such as `noctalia/example` stay the same. Check the [Nythera API levels](plugin-api.md) before using an upstream capability.

## Testing entries

Use `nythera msg plugin` to send an event to a live entry with an `onIpc(event, payload)` handler. These examples assume your plugin defines the named entries and handles the events shown.

```sh
# Send an event to a bar widget on the focused output.
nythera msg plugin me/hello:hello focused greet "hi there"

# Send an event to a background service.
nythera msg plugin me/hello:ticker all refresh

# Open or close a panel by its full entry ID.
nythera msg panel-toggle me/hello:panel
```

Use `focused`, an output connector such as `DP-1`, or `all` for entries with an output. Add `:<bar-name>` to select a particular bar, for example `DP-1:top`. Services and open panel entries use `all`. See [Plugin IPC](../../ipc/plugins.md) for command syntax.

## Publishing

To share a Nythera plugin, publish it in a Git source repository. The plugin directory must match the part of the manifest ID after the slash, so `me/hello` lives at `hello/`. Add a `catalog.toml` at the repository root so Nythera can list plugins and resolve compatibility before exporting their files.

```toml
[[plugin]]
id           = "me/hello"
name         = "Hello"
version      = "1.0.0"
author       = "me"
license      = "MIT"
icon         = "puzzle"
description  = "A friendly greeter."
plugin_api   = 3
tags         = ["demo"]
```

Catalogue entries require a valid `author/plugin` ID, a name, a `MAJOR.MINOR.PATCH` version and a positive integer `plugin_api`. Keep the ID, version and API level consistent with `plugin.toml`.

Users can add the Git source and enable the plugin from **Settings → Plugins**, or use the CLI:

```sh
nythera msg plugins source add my-repo git https://github.com/me/my-plugins
nythera msg plugins enable me/hello
```

Nythera exports the plugin's files when it enables the plugin. To fetch newer revisions, use `nythera msg plugins update my-repo`. Use a local directory or `path` source for editable development files.

### Keeping older Nythera versions supported

When a Git source's current plugin revision requires a higher API level than a user's shell accepts, the source can offer a compatible revision with a `[[plugin.release]]` entry:

```toml
[[plugin]]
id         = "me/hello"
name       = "Hello"
version    = "2.0.0"
plugin_api = 48

[[plugin.release]]
plugin_api = 47
version    = "1.4.0"
rev        = "5082ed5f85e795513b8485e4cedc66d5a2c816ff"
```

Nythera uses the current revision if it is compatible. Otherwise it chooses the valid release row with the highest supported API level, exports the specified commit and marks the older version in the store. Each release row needs a lower `plugin_api` than the current revision, a matching `MAJOR.MINOR.PATCH` version and the full 40-character commit SHA. This fallback applies to Git sources.

## Sharing your plugin

The built-in **official** and **community** sources point to Noctalia's upstream repositories. For a plugin you also intend to support on Noctalia, follow the [Noctalia community repository's submission rules](https://github.com/noctalia-dev/community-plugins#readme) and test on both shells. Nythera users can add your own Git source directly.

The Plugin Store can display a plugin's `thumbnail.webp` and render its `README.md` on the detail page. Keep README images inside the plugin directory and reference them with relative paths such as `screenshots/panel.webp`.
