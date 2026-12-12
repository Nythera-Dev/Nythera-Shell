# Plugin API Versions

Set `plugin_api` in `plugin.toml` to the lowest API level that includes all the capabilities your plugin uses. Nythera Shell retains [Noctalia's API level numbering](https://docs.noctalia.dev/noctalia/plugins/development/plugin-api/) for compatibility. Each shell has its own version numbers.

## Nythera Shell compatibility

| Nythera Shell source | Accepted `plugin_api` levels |
| --- | --- |
| `v0.1.0` tag | 3–47 |
| Current `dev` branch | 3–60 |

The running shell rejects plugin manifests outside its accepted range. Levels 48–60 pass the manifest check on `dev`. An accepted level does not guarantee that every upstream capability works in Nythera. Known runtime differences are listed below.

## API level history

The Noctalia column gives the first upstream version with each capability. The Nythera column gives the first Nythera Shell tag whose implementation accepts that level. **Development** means the level passes the manifest check on `dev` and has no Nythera Shell tag yet. The capability descriptions use Nythera's Luau API names.

| Level | First Noctalia version | First Nythera Shell tag | Feature | Capability |
| --- | --- | --- | --- | --- |
| 3 | v5.0.0-beta.3 | v0.1.0 | `api-declaration` | The manifest requires a `plugin_api` compatibility declaration. |
| 4 | v5.0.0-beta.4 | v0.1.0 | `http-stream` | `nythera.httpStream()` for streaming HTTP responses. |
| 5 | v5.0.0-beta.4 | v0.1.0 | `drag-and-drop` | `ui.dragSource()` and `ui.dropZone()` for declarative panel drag and drop. |
| 6 | v5.0.0-beta.4 | v0.1.0 | `string-map-setting` | The `string_map` plugin setting type. |
| 7 | v5.0.0-beta.4 | v0.1.0 | `allow-insecure-tls` | The `allow_insecure_tls` HTTP request option. |
| 8 | v5.0.0-beta.4 | v0.1.0 | `dismiss-on-outside-click` | The `dismiss_on_outside_click` panel entry option. |
| 9 | v5.0.0-beta.5 | v0.1.0 | `ui-callback-closures` | Luau closures directly in UI tree callback props. |
| 10 | v5.0.0-beta.5 | v0.1.0 | `keyboard-focus` | The `keyboard_focus` panel entry option. |
| 11 | v5.0.0-beta.5 | v0.1.0 | `persistent-panel` | The `persistent` panel entry option. |
| 12 | v5.0.0-beta.5 | v0.1.0 | `system-stats` | `nythera.systemStats()`, `nythera.cpuCores()`, and `nythera.nowMs()`. |
| 13 | v5.0.0-beta.5 | v0.1.0 | `panel-capture-keys` | The `capture_keys` panel entry option and the `onKey` callback. |
| 14 | v5.0.0-beta.5 | v0.1.0 | `widget-gesture-actions` | The `[widget.actions]` entry table, declaring bar gesture defaults. |
| 15 | v5.0.0-beta.6 | v0.1.0 | `open-settings` | `nythera.openSettings()`, opening the settings window at the plugin's own settings. |
| 16 | v5.0.0-beta.6 | v0.1.0 | `extended-system-stats` | Per-interface network rates, sample timestamps, and disk mount/stat APIs. |
| 17 | v5.0.0-beta.7 | v0.1.0 | `service-lifecycle` | Service entries start when the plugin is enabled instead of only at launch, and `onExit(signal, reason)` reports `reload`, `disable`, `uninstall`, or `shutdown`. |
| 18 | v5.0.0-beta.7 | v0.1.0 | `panel-frame-tick` | `panel.setNeedsFrameTick(bool)`, delivering `onFrameTick(deltaMs)` to an open panel. |
| 19 | v5.0.0-beta.7 | v0.1.0 | `format-time-timezone` | Timezone support on `nythera.formatTime`, `nythera.isValidTimezone(name)`, and `nythera.timeFormat()` / `nythera.dateFormat()` mirroring `[shell].time_format` / `date_format`. |
| 20 | v5.0.0-beta.7 | v0.1.0 | `sound` | `nythera.sound.load()` and `nythera.sound.play()` for plugin audio. |
| 21 | v5.0.0-beta.8 | v0.1.0 | `plugin-ui-props` | The `ui.markdown` node, `submitOnEnter` on `ui.input`, and `stickToBottom` / `onScroll` / `scrollToBottomRev` on `ui.scroll`. |
| 22 | v5.0.0-beta.8 | v0.1.0 | `module-require` | `require("./path.luau")` loads relative `.luau` modules with entry-local caches and hot reload for loaded modules. |
| 23 | v5.0.0-beta.8 | v0.1.0 | `async-file-read` | `nythera.readFileAsync(path, callback)` for bounded filesystem reads outside plugin VM workers. |
| 24 | v5.0.0-beta.9 | v0.1.0 | `direct-argv` | Argument-array form of `nythera.runAsync()` for direct process execution without shell parsing. |
| 25 | v5.0.0-beta.9 | v0.1.0 | `wallpaper-mask` | `nythera.wallpaperPath(connector)` and `nythera.setWallpaperMask(connector, mask)` for source-aligned desktop-widget occlusion masks. |
| 26 | v5.0.0-beta.9 | v0.1.0 | `get-setting` | `nythera.getSetting(path)` for reading any effective shell config value by TOML dotted path. |
| 27 | v5.0.0-beta.9 | v0.1.0 | `input-frame-visibility` | `frameVisible` on `ui.input` for hiding the native input background and border. |
| 28 | v5.0.0-beta.9 | v0.1.0 | `panel-context-menu` | `panel.openContextMenu(request)` for native context menus in regular and persistent plugin panels. |
| 29 | v5.0.1 | v0.1.0 | `graph-pointer-tracking` | `onPointerMove` and `onPointerLeave` callbacks on `ui.graph` nodes. |
| 30 | v5.0.1 | v0.1.0 | `panel-layer` | The `layer` panel entry option for choosing the layer-shell layer of a floating plugin panel. |
| 31 | v5.2.0 | v0.1.0 | `get-color` | `nythera.getColor(role)` for reading colors from the active theme palette. |
| 32 | v5.2.0 | v0.1.0 | `container-tooltip` | The `tooltip` prop on `ui.box`, `ui.row`, `ui.column`, and `ui.image`, shown on hover. |
| 33 | v5.3.0 | v0.1.0 | `scroll-reveal-key` | The `revealKey` prop on `ui.scroll` for scrolling a keyed child into view. |
| 34 | v5.3.0 | v0.1.0 | `widget-hover-highlight` | The `hover_highlight` widget entry option for opting out of the bar's whole-widget hover highlight. |
| 35 | v5.4.0 | v0.1.0 | `idle-watch` | `nythera.idle.watch` and `nythera.idle.unwatch` for compositor idle notifications, available to every entry kind. |
| 36 | v5.4.0 | v0.1.0 | `layer-entry` | `[[layer]]` entries for plugin-owned layer-shell surfaces, with `layer.*` and `nythera.layer.show`, `hide`, and `configure`. |
| 37 | v5.4.0 | v0.1.0 | `calendar-events` | `nythera.calendarEvents()` for reading the shell's synced calendar events. |
| 38 | v5.4.0 | v0.1.0 | `bar-drag-and-drop` | `ui.dragSource()` and `ui.dropZone()` in bar widgets (`barWidget.render`), not only panels; `dragSource.grabCursor` and `dragSource.onClick` for a source that wraps a whole clickable item; `expandOnDrag` grows a zone along its thin axis. |
| 39 | v5.4.0 | v0.1.0 | `osd` | `nythera.osd.show(icon, value, opts)` for showing the shell OSD from plugins. |
| 40 | v5.4.0 | v0.1.0 | `pixel-stream` | `ui.pixelStream` for showing frames from a companion process over a shared-memory socket protocol, with pointer, scroll, and keyboard callbacks. |
| 41 | v5.4.0 | v0.1.0 | `color-picker` | `ui.colorPicker` for an inline color picker with optional alpha, hex-only or hidden inputs, swatches, and `onChange` / `onChangeEnd` callbacks. |
| 42 | v5.4.0 | v0.1.0 | `panel-content-height` | `height = "content"` and `max_height` on `[[panel]]` entries: the panel follows the height of its rendered tree. |
| 43 | v5.4.0 | v0.1.0 | `container-color-roles` | Container color roles (`primary_container`, `surface_container`, `surface_container_high`, `outline_variant`, `scrim`, ...). `surface_variant` and `outline` are retired as role names; use `surface_container` and `outline_variant`. |
| 44 | v5.5.0 | v0.1.0 | `palette-format-2` | Palette JSON format 2: a top-level `"version": 2` and keys named after the color roles they set (`on_primary`, `surface_container`, terminal `selection_fg`). Plugins that write palette files in format 2 need this level; earlier shells only read format 1 (`mOnPrimary`, `mSurfaceVariant`, `selectionFg`). |
| 45 | v5.5.0 | v0.1.0 | `umbriel-action` | `nythera.umbriel.action` for sending typed actions straight to the Umbriel IPC socket, without spawning `umbriel msg`. |
| 46 | v5.5.0 | v0.1.0 | `gpu-monitoring` | `nythera.setGpuMonitoring(bool)` explicitly acquires or releases GPU sampling. `systemStats()` no longer enables GPU probes implicitly. |
| 47 | v5.5.0 | v0.1.0 | `secret-setting` | `secret = true` on a string, `string_list`, or `string_map` setting marks it as a credential that `nythera config export --credentials omit\|blank` leaves out. |
| 48 | v5.5.0 | Development | `sleep-callbacks` | `onSuspend()` and `onResume()` on `[[service]]` entries, called when the system goes to sleep and wakes up. |
| 49 | v5.5.0 | Development | `panel-layer-follow` | `layer = "follow"` on a `[[panel]]` entry, which makes the floating panel use the shell's `shell.panel.floating_layer`. |
| 50 | v5.5.0 | Development | `pixel-stream-fit` | The `fit` prop (`contain`/`cover`/`stretch`) on `ui.pixelStream`, with pointer positions mapped through the chosen fit. |
| 51 | v5.5.0 | Development | `media-player` | `nythera.mediaPlayer()` for reading the active MPRIS player, `ui.fillLabel` for progressive text fills, the `shadow` prop on `ui.label`, and `desktopWidget.setVisible`. **Nythera:** `nythera.mediaPlayer()` returns `nil` because Nythera does not supply a player snapshot. |
| 52 | v5.5.0 | Development | `declarative-compositing` | `translateX`, `translateY`, `scale`, `scaleX`, `scaleY`, and `rotation` props on every declarative `ui.*` node (paint-only transforms), plus `clip` on the Flex-backed containers (`ui.column`, `ui.row`, `ui.dragSource`, `ui.dropZone`) for clipped viewports and composited motion. |
| 53 | v5.5.0 | Development | `nightlight` | `nythera.nightlight` for reading and changing the shell's night-light state, plus `nythera.nightlight.watch` for state changes without polling. **Nythera:** Nythera returns the default night-light state and its plugin controls have no effect. Watches receive the initial default snapshot. |
| 54 | v5.6.0 | Development | `compositor-subscribe` | `nythera.compositor.name`, `nythera.compositor.subscribe`, and `nythera.compositor.unsubscribe` for reading the session compositor's event stream (Umbriel, niri, Hyprland) over a connection the shell opens per subscription, without spawning a process. **Nythera:** `nythera.compositor.name()` works in Nythera. The event subscription bindings do not deliver events. |
| 55 | v5.6.0 | Development | `ring` | `ui.ring`, a natively drawn circular progress gauge with `progress`, `fill`, `track`, and `thickness` props. |
| 56 | v5.6.0 | Development | `notification-actions` | Action buttons on `nythera.notify` and `nythera.notifyError` through an options table (`actions`, `onAction`, `context`), plus `nythera.openPath` and `nythera.revealPath` for opening a file or showing it selected in the file manager. |
| 57 | v5.7.0 | Development | `panel-capture-keys-repeat` | Held-key repeat notifications for captured panel keys through `onKey(chord, pressed, repeated)`, with a synthetic release when the panel closes or loses keyboard focus; earlier plugin API levels keep the filtered press/release pair. |
| 58 | v5.7.0 | Development | `nightlight-temperature` | `nythera.nightlight.setTemperature` for a runtime temperature override, plus the `temperatureOverride` field of the night-light snapshot. **Nythera:** The temperature override binding has no effect in Nythera, and the snapshot field stays at `-1`. |
| 59 | v5.7.0 | Development | `output-pixel-size` | `pixelWidth`, `pixelHeight`, and `scaleFactor` fields on `nythera.outputs()` tables: the output's displayed size in pixels and its effective, possibly fractional, scale. **Nythera:** Nythera returns the defaults `0`, `0` and `1.0` for these fields. |
| 60 | v5.7.0 | Development | `ui-segmented` | `ui.segmented`, an exclusive button group (segmented control) for mutually exclusive options, with `options` (strings or `{ label, value?, glyph?, tooltip? }` tables), `selectedIndex`, `enabled`, and `onChange` props (which reports the selected option's value). |

For Git sources, a catalogue can offer an older plugin revision to shells that cannot use the current revision. See [keeping older Nythera versions supported](workflow.md#keeping-older-nythera-versions-supported).
