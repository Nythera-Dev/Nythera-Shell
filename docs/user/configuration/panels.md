# Panels

Panels are the launcher, clipboard, Control Centre, wallpaper picker, session menu, polkit prompt, workspace map, and screen recorder quick panel. Their look and placement live under `[shell.panel]` in **Settings → Panels** (with Screen Recorder placement under **Settings → Screenshot → Screen Recorder** and Nebula haze controls under **Settings → Haze**).

```toml
# Glass panels, Control Centre floating at the centre
[shell.panel]
transparency_mode        = "glass"
control_center_placement = "floating"
control_center_position  = "center"
```

## Look

| Key | Default | Description |
| --- | --- | --- |
| `transparency_mode` | `"solid"` | `solid` keeps panels and cards opaque; `soft` makes them lightly translucent; `glass` makes them visibly translucent while keeping card text readable. |
| `borders` | `true` | Outline floating panels. Attached panels stay borderless on the bar edge. Cards inside use `[shell].card_borders`. |
| `border_color` | `"outline_variant"` | Outline colour: a theme role (`outline_variant`, `primary`) or hex (`#RRGGBB`, `#RRGGBBAA`). Alpha is multiplied by panel opacity. |
| `border_width` | `1.0` | Outline width in logical pixels (`0` to `20`). Ignored when `borders = false`. |
| `shadow` | `true` | Drop shadow on attached and floating panels, styled by `[shell.shadow]`. |
| `list_item_background` | `false` | Filled rounded background behind launcher results and clipboard history rows. Hover and selection colours are unchanged. |
| `wallpaper_show_names` | `true` | Caption wallpaper picker thumbnails with file names (`false` fits more thumbnails). |
| `snapshot_blur` | `true` | Blur captured background snapshots behind panels when enabled (**Settings → Panels → Effects**). |
| `snapshot_blur_strength` | `12.0` | Strength of the panel snapshot blur effect (**Settings → Panels → Effects**). |

**Settings → Panels → Effects** holds `list_item_background` and snapshot blur controls; **Settings → Panels → Wallpaper** holds `wallpaper_show_names`.

## Nebula haze background

Optional per-surface nebula haze is configured under **Settings → Haze** (`haze_enabled`, `haze_mode`, and `haze_surfaces.<id>`). See [Haze / Nebula background](haze.md) for details and per-surface toggles.

## Placement

```toml
# Placement defaults
[shell]
# panel_anchor_bar = "main"   # omit = per-source

[shell.panel]
floating_layer  = "overlay"
floating_offset = 8
```

| Key | Default | Description |
| --- | --- | --- |
| `floating_layer` | `"overlay"` | Layer for floating panels (`overlay` stays above fullscreen; use `top` if input-method popups appear below). |
| `floating_offset` | `8` | Gap in pixels between a floating panel and the bar edge, or the screen edge when pinned. Attached panels ignore it. |
| `[shell].panel_anchor_bar` | unset | Bar every panel attaches to, however it was opened. When unset, uses the opening widget's bar or the first enabled bar on the output. |

**Settings → Panels → General** holds the floating layer and anchor bar. Plugin panels have their own **Layer** setting under **Settings → Plugins**.

| Panel | Placement key | Position key | Open near click key |
| --- | --- | --- | --- |
| Launcher | `launcher_placement` (`floating`) | `launcher_position` (`center`) | `open_near_click_launcher` |
| Clipboard | `clipboard_placement` (`floating`) | `clipboard_position` (`center`) | `open_near_click_clipboard` |
| Control Centre | `control_center_placement` (`attached`) | `control_center_position` (`auto`) | `open_near_click_control_center` |
| Wallpaper | `wallpaper_placement` (`attached`) | `wallpaper_position` (`auto`) | `open_near_click_wallpaper` |
| Workspace Map | `workspace_map_placement` (`attached`) | `workspace_map_position` (`auto`) | `open_near_click_workspace_map` |
| Session | `session_placement` (`attached`) | `session_position` (`auto`) | `open_near_click_session` |
| Screen Recorder | `screen_recorder_placement` (`floating`) | — | — |
| Polkit | `polkit_placement` (`floating`) | `polkit_position` (`center`) | — |

Each panel with placement controls exposes **Position** and **Open Near Clicked Widget** settings:

- **Placement** is `attached` (anchored to the bar's inward edge) or `floating` (detached). `center` is a position, not a placement.
- **Position** uses the notification and OSD vocabulary (`auto`, `center`, `top_left`, …). For floating panels, `auto` stays bar-relative and other values pin the panel. For attached panels, only positions along the bar's edge apply; others keep it centred.
- **Open near click** (all default `false`) opens a panel next to the clicked bar widget. Opens without a click still use the configured position. Ignored for floating panels pinned to a position other than `auto`.
- An unknown `panel_anchor_bar` is an error. A bar disabled on the current output logs a warning and opens the panel unattached. Renaming or deleting the bar in Settings updates the key.
- When several bars share an edge, panels open outside the bar stack unless `panel_anchor_bar` attaches them to one bar.
