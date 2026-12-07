# Haze / Nebula Background

Nythera Shell provides an optional dark crimson and charcoal atmospheric nebula haze background behind panels, plugin surfaces, and desktop widgets. Foreground controls and text keep their own fills so legibility is preserved.

![Nythera Shell Nebula Haze settings and visible crimson haze background](../../assets/images/nythera-shell-haze.png)

*Example screenshot captured in an isolated Nythera Shell session.*

Bars and floating islands always remain clear of haze, including in joined screen-wrap contours.

## Configuration

Settings for the nebula haze live under `[shell.panel]` in **Settings → Haze**:

| Key | Default | Description |
| --- | --- | --- |
| `haze_enabled` | `true` | Enable or disable the nebula haze background across supported surfaces. |
| `haze_mode` | `"animated"` | Choose `"animated"` for subtle slow motion or `"static"` for a fixed atmospheric backdrop. |
| `haze_surfaces.<id>` | `true` (per surface) | Toggle haze independently for individual native panels, plugin panels, plugin layers, and desktop widgets. |

```toml
[shell.panel]
haze_enabled = true
haze_mode    = "animated"

[shell.panel.haze_surfaces]
settings = true
launcher = false
```

When `haze_enabled` is `false`, `haze_mode` and per-surface toggles are hidden in **Settings → Haze**.
