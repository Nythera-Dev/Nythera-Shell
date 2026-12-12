# Official plugins

These ship from the default **official** source ([`github.com/noctalia-dev/official-plugins`](https://github.com/noctalia-dev/official-plugins)). Each is installed and enabled like any other plugin - see [Using Plugins](index.md). Once enabled, an entry can be driven over IPC:

```sh
nythera msg plugin <author/plugin:entry> <target> <event> [payload]
```

`<target>` selects which live instances receive the event:

- **`focused`** - the entry on the focused output (bar widgets)
- **`<connector>`** or **`<connector>:<bar-name>`** - a specific output / bar
- **`all`** - every instance; **also how you address a `[[service]]`**, since a service is a singleton with no output

---

## Example
<PluginMeta icon="puzzle" id="noctalia/example" />

A reference plugin that exercises every entry kind: a bar **widget**, a headless **service** (ticks once a second and publishes to the plugin's state channel), a control-centre **shortcut**, a **launcher provider** behind the `/ex` prefix, and a **panel** of interactive controls (toggle, slider, text input, select). The panel defaults to **floating** at **centre**; change placement under **Settings → Plugins**. Good starting point for reading real code.

| Command                                                                                             | Effect                                               |
| --------------------------------------------------------------------------------------------------- | ---------------------------------------------------- |
| <IpcCommand command="plugin noctalia/example:hello focused set &#x22;New label&#x22;" />             | set the widget's text                                |
| <IpcCommand command="plugin noctalia/example:hello focused fetch &#x22;https://example.com&#x22;" /> | async HTTP GET; notifies with the status + body size |
| <IpcCommand command="panel-toggle noctalia/example:panel" />                                         | open / close the example panel                       |

---

## Screen Recorder
Screen Recorder is built into Nythera. See [Screen recording and replay](../desktop/screenshots.md#native-screen-recording-and-replay) for settings, controls and commands.

---

## Translator
<PluginMeta icon="language" id="noctalia/translator" />

Translate text straight from the launcher via Google Translate. A **launcher provider** behind the `/tr` prefix - type `/tr <lang> <text>` (e.g. `/tr es hello world`) and press **Enter** on a result to copy the translation. If the first word isn't a language, the whole query is translated to the **default target language** (a plugin setting, default `en`). Language can be a code (`fr`) or a name (`french`, `français`).

---

## Timer
<PluginMeta icon="clock" id="noctalia/timer" />

A countdown timer **desktop widget** with start/pause and reset buttons and a progress bar. Add it from the desktop-widgets editor (it appears in the type picker once the plugin is enabled). Also the reference implementation for the declarative `ui.*` desktop-widget API - see [Declarative UI](development/declarative-ui.md#desktopwidget-declarative-desktop-widget-ui).

Settings: countdown duration, accent colour, and progress-bar visibility.

---

## Bongo Cat
<PluginMeta icon="cat" id="noctalia/bongocat" />

A bar cat that taps along to input events (via `evtest`) or to the audio spectrum. Single bar **widget**.

For input reactivity, set `input_devices` to one or more evdev paths or glob patterns. Prefer stable symlinks such as `/dev/input/by-id/*-event-*` or `/dev/input/by-path/*-event-*`; `/dev/input/eventN` paths can change after kernel or device updates.

| Command                                                             | Effect         |
| ------------------------------------------------------------------- | -------------- |
| <IpcCommand command="plugin noctalia/bongocat:cat focused pause" />  | freeze the cat |
| <IpcCommand command="plugin noctalia/bongocat:cat focused resume" /> | resume tapping |
| <IpcCommand command="plugin noctalia/bongocat:cat focused toggle" /> | pause/resume   |

---

## Wallhaven
<PluginMeta icon="photo" id="noctalia/wallhaven" />

Browse [Wallhaven](https://wallhaven.cc), download a wallpaper into your configured wallpaper directory, and apply it to all monitors. A **panel** browser (`browser`) with tag search, category/purity/sort filters, and a thumbnail grid, plus a bar **widget** (`wallhaven`) that toggles the panel. The browser panel defaults to **attached** at the bar; placement is configurable under **Settings → Plugins** (floating + screen position, open-near-click, etc.).

Requires network access (`[shell].offline_mode` must be off). NSFW results require a Wallhaven API key (plugin setting).

| Command                                                         | Effect                              |
| --------------------------------------------------------------- | ----------------------------------- |
| <IpcCommand command="panel-toggle noctalia/wallhaven:browser" /> | open or close the Wallhaven browser |

---

## Wallpaper Depth
<PluginMeta icon="layers-subtract" id="noctalia/wallpaper_depth" />

Place desktop widgets behind foreground scenery in a static wallpaper. A headless **service** runs [Depth Anything V2 Small](https://github.com/DepthAnything/Depth-Anything-V2) locally, caches one normalized depth map per wallpaper, and generates source-aligned grayscale masks for every output. Threshold or feather changes reuse the cached depth map; wallpaper changes clear the old mask before new inference starts.

Requires [`plugin_api >= 25`](development/plugin-api.md) (wallpaper-mask).

The first setup is explicit: open the **manager panel** and choose **Install model**. This creates a private Python 3.13 environment and downloads the 99 MB Apache-2.0 [ONNX model](https://huggingface.co/onnx-community/depth-anything-v2-small) from Hugging Face. Setup requires `python3`, `uv`, network access, and `[shell].offline_mode = false`. Wallpapers stay local. The panel reports setup, generation, cache, and per-output state; threshold, feather, and automatic generation are plugin settings.

| Command                                                                         | Effect                                   |
| ------------------------------------------------------------------------------- | ---------------------------------------- |
| <IpcCommand command="panel-toggle noctalia/wallpaper_depth:manager" />           | open or close the manager panel          |
| <IpcCommand command="plugin noctalia/wallpaper_depth:service all setup" />       | install and verify the runtime and model |
| <IpcCommand command="plugin noctalia/wallpaper_depth:service all generate" />    | regenerate every connected output mask   |
| <IpcCommand command="plugin noctalia/wallpaper_depth:service all clear-cache" /> | clear cached depth maps and masks        |

---

## Video Wallpaper
<PluginMeta icon="movie" id="noctalia/mpvpaper" />

Animated and video wallpapers via [mpvpaper](https://github.com/GhostNaN/mpvpaper). A headless **service** supervises one `mpvpaper` instance per output; a **panel** (`picker`) browses your video directory as a thumbnail grid and applies a video per output (or to all); a bar **widget** (`mpvpaper`) toggles the panel. When a video is assigned to an output, Nythera drops its own wallpaper surface there so the video shows through - the bar and dock still draw above it. Assignments persist across restarts.

Requires the external `mpvpaper` command (which pulls in `mpv`; `mpv` also renders the picker thumbnails). Works on `wlr-layer-shell` compositors (Niri, Hyprland, Sway, Mango). Supported files: `mp4`, `webm`, `mkv`, `mov`, `gif`.

| Command                                                       | Effect                         |
| ------------------------------------------------------------- | ------------------------------ |
| <IpcCommand command="panel-toggle noctalia/mpvpaper:picker" /> | open or close the video picker |

---

## World Clock
<PluginMeta icon="world" id="noctalia/world_clock" />

Track multiple IANA timezones in an attached **panel**. A headless **service** owns the zone list and publishes live times; a bar **widget** (`bar`) shows a world glyph and opens the panel on click. Zones persist under the plugin data directory across updates.

On first run the list is seeded with `UTC`, `America/New_York`, `Europe/Berlin`, and `Asia/Tokyo`. Add further zones by IANA name (for example `Europe/London`); remove with the trash control (confirm with the check). Drag the grip on a row to reorder.

Requires plugin API 19 (`formatTime` timezone support, `timeFormat()` / `isValidTimezone()`). Times use `[shell].time_format`.

| Command                                                                                             | Effect                              |
| --------------------------------------------------------------------------------------------------- | ----------------------------------- |
| <IpcCommand command="panel-toggle noctalia/world_clock:panel" />                                     | open or close the world-clock panel |
| <IpcCommand command="plugin noctalia/world_clock:service all add &#x22;America/Los_Angeles&#x22;" /> | add a timezone                      |
| <IpcCommand command="plugin noctalia/world_clock:service all remove &#x22;UTC&#x22;" />              | remove a timezone                   |
| <IpcCommand command="plugin noctalia/world_clock:service all list" />                                | notify with the configured zones    |
| <IpcCommand command="plugin noctalia/world_clock:service all clear" />                               | remove every timezone               |
