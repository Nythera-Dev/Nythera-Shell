# active_window

Shows the active window icon and title for the current output. Set `colorize_icons = true` (or enable global `[shell.app_icon_colorize]`) to tint its icon with `[shell].app_icon_color` (see [Shell → App icon colourisation](../../configuration/shell.md#app-icon-colourisation)).

| Setting            | Type   | Default           | Description                                                                                                                                          |
| ------------------ | ------ | ----------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------- |
| `colorize_icons`   | bool   | `false`           | Tint the application icon with the shared `shell.app_icon_color`                                                                                     |
| `min_length`       | number | `80`              | Minimum widget length in pixels                                                                                                                      |
| `max_length`       | number | `260`             | Maximum widget length in pixels                                                                                                                      |
| `icon_size`        | number | `16`              | Icon size in pixels                                                                                                                                  |
| `title_scroll`     | string | `"none"`          | Title scrolling mode: `"none"`, `"always"`, or `"on_hover"`                                                                                          |
| `display`          | string | `"icon_and_text"` | Content mode: `"icon_and_text"`, `"icon_only"`, or `"text_only"`. Vertical titles rotate 90° anticlockwise when enabled.                             |
| `vertical_title`   | bool   | `true`            | Show the rotated focused-window title on vertical bars; turn off for the original icon-only vertical presentation. Respects `display = "icon_only"`. |
| `show_empty_label` | bool   | `false`           | When enabled, show "No active window" instead of hiding the widget when no window is focused                                                         |
| `empty_label`      | string | `""`              | Custom text shown instead of "No active window"; only used when `show_empty_label` is enabled                                                        |

```toml
[widget.active_window]
colorize_icons = false
min_length = 80
max_length = 260
icon_size = 16
title_scroll = "on_hover"
display = "icon_and_text"
show_empty_label = true
vertical_title = true
empty_label = "Nothing focused"
```

Title changes crossfade while the widget smoothly resizes along the bar, in both horizontal and vertical layouts. Font size stays fixed. Existing minimum/maximum length and title scrolling controls still apply; animations follow global motion preferences. In the widget settings, use **Show Vertical Title** to hide or show the rotated text.

The centre island follows the widget’s animated size directly, so its background and title grow and shrink together. Resizing and title crossfades use the same smooth easing and 300 ms base duration, scaled by the existing global animation speed.

Click the `active_window` widget to open the [Window Inspector](../../desktop/window-inspector.md) (live preview at up to 8 fps, window metadata, Umbriel state/workspace controls, and confirmed Force Quit); click it again to close the inspector.
