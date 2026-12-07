# Plugin API Versions

Every plugin declares the oldest API level it requires with `plugin_api` in `plugin.toml`. API levels are cumulative: use the oldest level that includes every capability your plugin needs to keep it compatible with as many Nythera versions as possible.

| Level | Nythera Version | Feature | Introduced |
| --- | --- | --- | --- |
| 3 | v5.0.0-beta.3 | `api-declaration` | Mandatory `plugin_api` compatibility declaration, replacing `min_nythera`. |
| 4 | v5.0.0-beta.4 | `http-stream` | `nythera.httpStream()` for streaming HTTP responses. |
| 5 | v5.0.0-beta.4 | `drag-and-drop` | `ui.dragSource()` and `ui.dropZone()` for declarative panel drag and drop. |
| 6 | v5.0.0-beta.4 | `string-map-setting` | The `string_map` plugin setting type. |
| 7 | v5.0.0-beta.4 | `allow-insecure-tls` | The `allow_insecure_tls` HTTP request option. |
| 8 | v5.0.0-beta.4 | `dismiss-on-outside-click` | The `dismiss_on_outside_click` panel entry option. |
| 9 | v5.0.0-beta.5 | `ui-callback-closures` | Luau closures directly in UI tree callback props. |
| 10 | v5.0.0-beta.5 | `keyboard-focus` | The `keyboard_focus` panel entry option. |
| 11 | v5.0.0-beta.5 | `persistent-panel` | The `persistent` panel entry option. |
| 12 | v5.0.0-beta.5 | `system-stats` | `nythera.systemStats()`, `nythera.cpuCores()`, and `nythera.nowMs()`. |
| 13 | v5.0.0-beta.5 | `panel-capture-keys` | The `capture_keys` panel entry option and the `onKey` callback. |
| 14 | v5.0.0-beta.5 | `widget-gesture-actions` | The `[widget.actions]` entry table, declaring bar gesture defaults. |
| 15 | v5.0.0-beta.6 | `open-settings` | `nythera.openSettings()`, opening the settings window at the plugin's own settings. |
| 16 | v5.0.0-beta.6 | `extended-system-stats` | Per-interface network rates, sample timestamps, and disk mount/stat APIs. |
| 17 | v5.0.0-beta.7 | `service-lifecycle` | Service entries start when the plugin is enabled instead of only at launch, and `onExit(signal, reason)` reports `reload`, `disable`, `uninstall`, or `shutdown`. |
| 18 | v5.0.0-beta.7 | `panel-frame-tick` | `panel.setNeedsFrameTick(bool)`, delivering `onFrameTick(deltaMs)` to an open panel. |
| 19 | v5.0.0-beta.7 | `format-time-timezone` | Timezone support on `nythera.formatTime`, `nythera.isValidTimezone(name)`, and `nythera.timeFormat()` / `nythera.dateFormat()` mirroring `[shell].time_format` / `date_format`. |
| 20 | v5.0.0-beta.7 | `sound` | `nythera.sound.load()` and `nythera.sound.play()` for plugin audio. |
| 21 | v5.0.0-beta.8 | `plugin-ui-props` | The `ui.markdown` node, `submitOnEnter` on `ui.input`, and `stickToBottom` / `onScroll` / `scrollToBottomRev` on `ui.scroll`. |
| 22 | v5.0.0-beta.8 | `module-require` | `require("./path.luau")` loads relative `.luau` modules with entry-local caches and hot reload for loaded modules. |
| 23 | v5.0.0-beta.8 | `async-file-read` | `nythera.readFileAsync(path, callback)` for bounded filesystem reads outside plugin VM workers. |
| 24 | v5.0.0-beta.9 | `direct-argv` | Argument-array form of `nythera.runAsync()` for direct process execution without shell parsing. |
| 25 | v5.0.0-beta.9 | `wallpaper-mask` | `nythera.wallpaperPath(connector)` and `nythera.setWallpaperMask(connector, mask)` for source-aligned desktop-widget occlusion masks. |
| 26 | v5.0.0-beta.9 | `get-setting` | `nythera.getSetting(path)` for reading any effective shell config value by TOML dotted path. |
| 27 | v5.0.0-beta.9 | `input-frame-visibility` | `frameVisible` on `ui.input` for hiding the native input background and border. |
| 28 | v5.0.0-beta.9 | `panel-context-menu` | `panel.openContextMenu(request)` for native context menus in regular and persistent plugin panels. |
| 29 | v5.0.1 | `graph-pointer-tracking` | `onPointerMove` and `onPointerLeave` callbacks on `ui.graph` nodes. |
| 30 | v5.0.1 | `panel-layer` | The `layer` panel entry option for choosing the layer-shell layer of a floating plugin panel. |
| 31 | v5.2.0 | `get-color` | `nythera.getColor(role)` for reading colors from the active theme palette. |
| 32 | v5.2.0 | `container-tooltip` | The `tooltip` prop on `ui.box`, `ui.row`, `ui.column`, and `ui.image`, shown on hover. |
| 33 | v5.3.0 | `scroll-reveal-key` | The `revealKey` prop on `ui.scroll` for scrolling a keyed child into view. |
| 34 | v5.3.0 | `widget-hover-highlight` | The `hover_highlight` widget entry option for opting out of the bar's whole-widget hover highlight. |
| 35 | v5.4.0 | `idle-watch` | `nythera.idle.watch` and `nythera.idle.unwatch` for compositor idle notifications, available to every entry kind. |
| 36 | v5.4.0 | `layer-entry` | `[[layer]]` entries for plugin-owned layer-shell surfaces, with `layer.*` and `nythera.layer.show`, `hide`, and `configure`. |
| 37 | v5.4.0 | `calendar-events` | `nythera.calendarEvents()` for reading the shell's synced calendar events. |
| 38 | v5.4.0 | `bar-drag-and-drop` | `ui.dragSource()` and `ui.dropZone()` in bar widgets (`barWidget.render`), not only panels; `dragSource.grabCursor` and `dragSource.onClick` for a source that wraps a whole clickable item; `expandOnDrag` grows a zone along its thin axis. |
| 39 | v5.4.0 | `osd` | `nythera.osd.show(icon, value, opts)` for showing the shell OSD from plugins. |
| 40 | v5.4.0 | `pixel-stream` | `ui.pixelStream` for showing frames from a companion process over a shared-memory socket protocol, with pointer, scroll, and keyboard callbacks. |
| 41 | v5.4.0 | `color-picker` | `ui.colorPicker` for an inline color picker with optional alpha, hex-only or hidden inputs, swatches, and `onChange` / `onChangeEnd` callbacks. |
| 42 | v5.4.0 | `panel-content-height` | `height = "content"` and `max_height` on `[[panel]]` entries: the panel follows the height of its rendered tree. |
| 43 | v5.4.0 | `container-color-roles` | Container color roles (`primary_container`, `surface_container`, `surface_container_high`, `outline_variant`, `scrim`, ...). `surface_variant` and `outline` are retired as role names; use `surface_container` and `outline_variant`. |
| 44 | Unreleased (rolling) | `palette-format-2` | Palette JSON format 2: a top-level `"version": 2` and keys named after the color roles they set (`on_primary`, `surface_container`, terminal `selection_fg`). Plugins that write palette files in format 2 need this level; earlier shells only read format 1 (`mOnPrimary`, `mSurfaceVariant`, `selectionFg`). |
| 45 | Unreleased (rolling) | `umbriel-action` | `nythera.umbriel.action` for sending typed actions straight to the Umbriel IPC socket, without spawning `umbriel msg`. |
| 46 | Unreleased (rolling) | `gpu-monitoring` | `nythera.setGpuMonitoring(bool)` explicitly acquires or releases GPU sampling. `systemStats()` no longer enables GPU probes implicitly. |
| 47 | Unreleased (rolling) | `secret-setting` | `secret = true` on a string, `string_list`, or `string_map` setting marks it as a credential that `nythera config export --credentials omit\|blank` leaves out. |
| 48 | Unreleased (rolling) | `sleep-callbacks` | `onSuspend()` and `onResume()` on `[[service]]` entries, called when the system goes to sleep and wakes up. |
| 49 | Unreleased (rolling) | `panel-layer-follow` | `layer = "follow"` on a `[[panel]]` entry, which makes the floating panel use the shell's `shell.panel.floating_layer`. |
| 50 | Unreleased (rolling) | `pixel-stream-fit` | The `fit` prop (`contain`/`cover`/`stretch`) on `ui.pixelStream`, with pointer positions mapped through the chosen fit. |
| 51 | Unreleased (rolling) | `media-player` | `nythera.mediaPlayer()` for reading the active MPRIS player, `ui.fillLabel` for progressive text fills, the `shadow` prop on `ui.label`, and `desktopWidget.setVisible`. |
| 52 | Unreleased (rolling) | `declarative-compositing` | `translateX`, `translateY`, `scale`, `scaleX`, `scaleY`, and `rotation` props on every declarative `ui.*` node (paint-only transforms), plus `clip` on the Flex-backed containers (`ui.column`, `ui.row`, `ui.dragSource`, `ui.dropZone`) for clipped viewports and composited motion. |
| 53 | Unreleased (rolling) | `nightlight` | `nythera.nightlight` for reading and changing the shell's night-light state, plus `nythera.nightlight.watch` for state changes without polling. |
| 54 | Unreleased (rolling) | `compositor-subscribe` | `nythera.compositor.name`, `nythera.compositor.subscribe`, and `nythera.compositor.unsubscribe` for reading the session compositor's event stream (Umbriel, niri, Hyprland) over a connection the shell opens per subscription, without spawning a process. |
| 55 | Unreleased (rolling) | `ring` | `ui.ring`, a natively drawn circular progress gauge with `progress`, `fill`, `track`, and `thickness` props. |
| 56 | Unreleased (rolling) | `notification-actions` | Action buttons on `nythera.notify` and `nythera.notifyError` through an options table (`actions`, `onAction`, `context`), plus `nythera.openPath` and `nythera.revealPath` for opening a file or showing it selected in the file manager. |
| 57 | Unreleased (rolling) | `panel-capture-keys-repeat` | Held-key repeat notifications for captured panel keys through `onKey(chord, pressed, repeated)`, with a synthetic release when the panel closes or loses keyboard focus; earlier plugin API levels keep the filtered press/release pair. |
| 58 | Unreleased (rolling) | `nightlight-temperature` | `nythera.nightlight.setTemperature` for a runtime temperature override, plus the `temperatureOverride` field of the night-light snapshot. |
| 59 | Unreleased (rolling) | `output-pixel-size` | `pixelWidth`, `pixelHeight`, and `scaleFactor` fields on `nythera.outputs()` tables: the output's displayed size in pixels and its effective, possibly fractional, scale. |
| 60 | Unreleased (rolling) | `ui-segmented` | `ui.segmented`, an exclusive button group (segmented control) for mutually exclusive options, with `options` (strings or `{ label, value?, glyph?, tooltip? }` tables), `selectedIndex`, `enabled`, and `onChange` props (which reports the selected option's value). |

Nythera currently supports plugin API levels 3–60. A plugin version declaring a level outside that range cannot run.

Raising a plugin's level therefore drops it from every Nythera below it. A source repo can keep those users covered by publishing older revisions in its catalogue: Nythera then installs the newest revision of the plugin its own API range allows, labels it in the store as an older version, and moves the user up to the newest one once they upgrade Nythera. See [keeping older Nythera versions supported](workflow.md#keeping-older-nythera-versions-supported).
