# Bars, Floating Islands, and Screen Wrap

Nythera Shell supports traditional full-width bars, floating island bars, dynamic bars, and Screen Wrap geometry with joined concave chamfered corners. Bars are configured under `[bar.<name>]` in `~/.config/nythera/shell/config.toml` or under **Settings → Bar**.

Each bar has three widget lanes—`start`, `center`, and `end`—and can be placed at the `top`, `bottom`, `left`, or `right` edge of a screen.

```toml
# Top bar with widgets in three lanes
[bar.main]
position = "top"
start    = ["launcher", "workspaces", "active_window"]
center   = ["clock"]
end      = ["screen_recorder", "notifications", "volume", "brightness", "control-center", "session"]
```

## Surface modes (`surface_mode`)

Choose how each bar renders its background using `surface_mode`:

- **`"full"`** — a single continuous bar surface across the screen edge (or inset by `margin_ends`).
- **`"islands"`** — separated floating islands for each populated widget lane (`start`, `center`, `end`).
- **`"dynamic"`** — dynamic island surface mode for contextual bar behaviour.

### Traditional full-width bar

Set `surface_mode = "full"`, `margin_ends = 0`, `margin_edge = 0`, and `radius = 0` for a classic edge-to-edge bar:

![Nythera Shell traditional full-width bar](../../assets/images/nythera-shell-bar-traditional.png)

*Example screenshot captured in an isolated Nythera Shell session.*

### Floating islands

Set `surface_mode = "islands"` with `margin_edge` (for example `8`) to separate the `start`, `center`, and `end` widget groups into independent floating islands:

![Nythera Shell floating islands bar](../../assets/images/nythera-shell-bar-islands.png)

*Example screenshot captured in an isolated Nythera Shell session.*

## Screen Wrap and joined corners

When `[shell.screen_wrap]` is enabled alongside bars on adjacent edges (such as `[bar.top]` and `[bar.left]`), Nythera Shell joins the meeting corner seamlessly, renders the Nythera corner emblem at the top-left join, and applies concave chamfered transitions to wrapping island edges while keeping bars and islands clear of [nebula haze](../configuration/haze.md).

![Nythera Shell Screen Wrap with joined top and left bars](../../assets/images/nythera-shell-bar-screen-wrap.png)

*Example screenshot captured in an isolated Nythera Shell session.*

Close-up of the top-left Screen Wrap join and concave chamfer geometry:

![Close-up of Nythera Shell top-left Screen Wrap join](../../assets/images/nythera-shell-bar-screen-wrap-closeup.png)

*Example screenshot captured in an isolated Nythera Shell session.*

```toml
[shell.screen_wrap]
enabled           = true
wallpaper_backing = true
bar_chamfer       = true
```

| Key | Description |
| --- | --- |
| `enabled` | Enable Screen Wrap geometry across adjacent bars. |
| `wallpaper_backing` | Extend wallpaper-matched backing behind the wrapped perimeter. |
| `bar_chamfer` | Apply concave chamfered transitions on wrapping island edges. |
| `chamfer_upper` | Upper chamfer radius (`0`–`100`). |
| `chamfer_lower` | Lower chamfer radius (`0`–`100`). |
| `width` | Wrap rail width (`1`–`32`). |
| `clearance` | Window clearance margin around the wrapped perimeter. |
| `radius` | Wrap corner radius (`0`–`100`). |
| `joined_corner_gap` | Gap at joined corners. |
| `free_corner_gap` | Gap at free corners. |
| `join_distance` | Threshold distance for joining adjacent bar edges. |

## Bar geometry

| Key | Default | Description |
| --- | --- | --- |
| `position` | `"top"` | Screen edge: `top`, `bottom`, `left`, or `right`. |
| `surface_mode` | `"full"` | Surface layout: `full`, `islands`, or `dynamic`. |
| `thickness` | `34` | Bar height (horizontal) or width (vertical) in logical pixels. |
| `radius` | `12` | Corner radius in logical pixels. |
| `margin_ends` | `180` | Inset from both ends of the screen edge. |
| `margin_edge` | `10` | Gap from the screen edge in logical pixels. |
| `padding` | `14` | Inner padding along the bar's main axis. |
| `widget_spacing` | `6` | Spacing between widgets in each lane. |
| `scale` | `1.0` | Content scale multiplier for bar widgets. |
| `font_scale` | `1.0` | Text-only scale multiplier across bar widgets. |

## Placement, layering, and auto-hide

| Key | Default | Description |
| --- | --- | --- |
| `layer` | `"top"` | Wayland layer: `top`, `overlay`, or `auto` (`auto` uses `overlay` while attached panels are open or closing). |
| `reserve_space` | `true` | Reserve exclusive Wayland layer-shell margin so windows do not overlap the bar. |
| `auto_hide` | `false` | Hide the bar automatically when the pointer leaves. |
| `auto_hide_delay_ms` | `0` | Delay before hiding in `auto_hide` mode (`0` to `600000` ms). |
| `smart_auto_hide` | `false` | Show when the active workspace is empty; hide when it contains windows. |
| `auto_hide_reserve_space` | `false` | Reserve space only while an auto-hidden bar is visible. |
| `show_on_workspace_switch` | `true` | Briefly reveal an auto-hidden bar when switching workspaces. |

## Look, capsules, and panel seams

Enable `capsule = true` to wrap widgets in individual capsule pills inside the bar:

![Nythera Shell floating bar with outlined widget capsules](../../assets/images/nythera-shell-bar-capsule.png)

*Example screenshot captured in an isolated Nythera Shell session.*

| Key | Default | Description |
| --- | --- | --- |
| `background_opacity` | `1.0` | Bar background opacity (`0.0` to `1.0`). |
| `compositor_blur` | `true` | Publish compositor blur region behind the bar. |
| `shadow` | `true` | Drop shadow behind the bar. |
| `panel_overlap` | `1` | Logical pixels an attached panel pulls into the bar to hide seams. |
| `contact_shadow` | `false` | Draw a dark gradient where an attached panel meets the bar. |
| `capsule` | `false` | Wrap widgets in individual capsule pills. |
| `capsule_fill` | `"surface_container"` | Capsule background colour role or hex value. |
| `capsule_radius` | automatic | Capsule corner radius (`0.0` for square; omit for automatic pill radius). |
| `capsule_opacity` | `1.0` | Capsule background opacity. |
| `capsule_border` | unset | Optional border colour role or hex value on widget capsules. |
| `capsule_border_width` | `1.0` | Capsule border thickness (`0`–`8` px). |

For panel look and placement defaults, see [Panels](../configuration/panels.md).

## Dead zones

Empty space on the bar outside the `start`, `center`, and `end` widget lanes is a **dead zone**.

```toml
# Bind gestures on the empty bar margin
[bar.main.dead_zone.actions]
left        = "panel-toggle launcher"
right       = "panel-toggle control-center"
middle      = "none"
scroll_up   = "none"
scroll_down = "none"

# Or let dead-zone clicks pass through to windows below (disables dead-zone actions)
[bar.main.dead_zone]
click_through = true
```

## Per-monitor overrides

Override any bar setting for a specific output under `[bar.<name>.monitor.<id>]`; only the fields you list are overridden:

```toml
[bar.main.monitor.dp1]
match           = "DP-1"
thickness       = 44
compositor_blur = false

[bar.main.monitor.dp1.dead_zone.actions]
left = "panel-toggle launcher"
```

For built-in widgets such as [Screen Recorder](widgets/screen-recorder.md), see the widget configuration pages.
