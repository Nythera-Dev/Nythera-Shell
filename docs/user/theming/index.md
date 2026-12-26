# Theme

Put shared theme settings under `[theme]` in `~/.config/nythera/shared/theme.toml`. Shell and Files both read this file. Wallpaper-derived colours use Shell's active wallpaper. See [App Theming](app-theming.md) for `[theme.templates]` and Files settings for the existing Files transparency override.

```toml
[theme]
mode              = "dark"        # dark | light | auto
shell_mode        = "follow"      # follow | dark | light | auto
source            = "builtin"     # builtin | wallpaper | community | custom
builtin           = "Nythera"    # bundled palette name
community_palette = "Oxocarbon"   # community palette name when source = "community"
custom_palette    = "MyPalette"   # file name (without .json) when source = "custom"
wallpaper_scheme  = "m3-content"  # generator used when source = "wallpaper"
pure_black_dark   = false         # replace dark-mode backgrounds with pure black
terminal_colors   = "palette"     # palette | standard, ANSI colors when source = "wallpaper"
sync_color_scheme = true          # sync the GNOME color-scheme preference with mode
```

In the example, `"MyPalette"` is a placeholder for a custom palette name. The built-in default for `custom_palette` is an empty string. Palette changes apply live through Settings and manual edits. Wallpaper-derived themes re-resolve when the default wallpaper changes. When the active wallpaper has a remembered per-wallpaper theme (see [Wallpaper → Favorites](../desktop/wallpaper.md#favorites)), it overrides these global defaults until you switch wallpapers or choose **Use global** in Settings. See [Palette](palette.md) for colour roles, custom palette files, and terminal colours.

---

## `mode`

`dark` or `light` selects the palette variant directly. `auto` switches between them using the shared sunrise/sunset schedule in [`[location]`](../services/location.md) (same rules as [Night Light](../services/night-light.md)): sunrise and sunset computed from your coordinates, or your own `sunset` / `sunrise` times when [`custom_schedule = true`](../services/location.md#custom-schedule). Night light does not need to be enabled for theme auto to follow the schedule. When the schedule cannot be resolved, `auto` uses the light (day) palette until a valid schedule is available.

This is the mode your apps run in: it selects the palette variant written by [templates](templates.md), the GNOME `color-scheme` preference (when [`sync_color_scheme`](#sync_color_scheme) is on), and the mode reported to [`theme_mode_changed`](../automation/hooks.md) hooks. `theme-mode-toggle`, `theme-mode-set`, the control centre shortcut, and the theme mode bar widget all act on this key.

## `shell_mode`

Nythera's own mode: bars, panels, the launcher, wallpaper directory selection, and the greeter appearance.

| Value            | Description                                                           |
| ---------------- | --------------------------------------------------------------------- |
| `follow`         | Track `mode`, so Nythera and your apps switch together (default).     |
| `dark` / `light` | Pin Nythera to that variant while `mode` keeps driving apps.          |
| `auto`           | Switch Nythera on the `[location]` schedule, independently of `mode`. |

Pinning it gives combinations such as a permanently dark bar with light apps, or a dark bar while apps follow the day/night schedule. Templates and the GNOME `color-scheme` preference never follow `shell_mode`; a `shell_mode`-only change repaints Nythera without rewriting a single template.

## `pure_black_dark`

When `true`, replaces dark-mode background roles with pure black while preserving the palette's foreground and accent colours. It has no effect in light mode. Accessibility `high_contrast` also forces this behaviour for dark themes.

## `terminal_colors`

Chooses how wallpaper-generated themes fill the 16 ANSI colours that [terminal templates](app-theming.md) write. Built-in, community, and custom palettes keep their own terminal colours.

| Value      | Description                                                                                                                                                                         |
| ---------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `palette`  | Take ANSI colours from the scheme's accent roles, so the terminal matches the wallpaper (default). "Red" or "green" may not look red or green, which can make diffs harder to read. |
| `standard` | Keep the standard red, green, yellow, blue, magenta, and cyan hues, nudged slightly toward the primary colour, so diffs, warnings, and errors stay recognizable.                    |

In both styles, bright colours are lighter than normal ones in dark mode and darker in light mode, no two ANSI colours resolve to the same value, and every coloured slot keeps at least 4.5:1 contrast against the terminal background. `nythera theme --terminal-colors standard` previews the standard style from the command line.

## `sync_color_scheme`

When `true` (default), Nythera writes `org.gnome.desktop.interface color-scheme` (`prefer-dark` or `prefer-light`, through `gsettings` or `dconf`) whenever templates are applied for `mode`. Browsers, Electron, Qt, and GTK apps read this preference through the desktop portal to pick their dark or light look, so it works without any template enabled. Set it to `false` to manage the preference yourself, for example to keep light apps under a dark `mode`.

### Related IPC

For theme mode and palette commands, see [Media & UI → Theme](../ipc/media-and-ui.md#theme).

---

## `source`

| Value       | Description                                                                             |
| ----------- | --------------------------------------------------------------------------------------- |
| `builtin`   | Use one of the palettes compiled into the binary.                                       |
| `wallpaper` | Generate a palette from the current default wallpaper each time it changes.             |
| `community` | Fetch a palette by name from `https://api.noctalia.dev/palette/<name>`.                 |
| `custom`    | Load a palette JSON file from the Nythera config directory's `shared/palettes/` folder. |

---

## `builtin`

Names which bundled palette to load when `source = "builtin"`. Unknown names fall back to `nythera`.

Available palettes: `Ayu`, `Catppuccin`, `Dracula`, `Eldritch`, `Gruvbox`, `Kanagawa`, `nythera`, `nythera`, `Nord`, `Rosé Pine`, `Tokyo-Night`

The default `nythera` palette carries the appearance formerly known as Scarlet Protocol. `nythera` is also available as a selectable built-in palette (pairing midnight-blue surfaces with soft yellow, periwinkle, and mint accents in dark mode, and soft lavender-gray surfaces in light mode), and is not Nythera's default.

---

## `community_palette`

Names a palette served by `https://api.noctalia.dev/palette/<name>`. The shell downloads the palette on first use and stores it in `~/.local/state/nythera/shared/community-palettes/` (honoring `NYTHERA_STATE_HOME`, then `XDG_STATE_HOME`).

The Settings GUI lists palette names from the cached `https://api.noctalia.dev/palettes` catalogue when that catalogue is available.

The catalogue is refreshed on every launch and config reload. Each catalogue entry carries an `md5` of its palette JSON; when the cached palette's checksum no longer matches the catalogue, the shell re-downloads it and cross-fades to the updated colours. This means edits you publish to the online catalogue reach clients automatically - no manual cache clearing. A cached palette whose catalogue entry omits an `md5` is treated as up to date and kept. If the catalogue cannot be fetched, the cached palette is used as-is, so community palettes still work offline.

While the initial download is in flight - or if it fails - the shell falls back to `Nythera` built-in and cross-fades once the download arrives.

---

## `custom_palette`

Names a palette file in the Nythera config directory's `shared/palettes/` folder (honoring `NYTHERA_CONFIG_HOME`, then `XDG_CONFIG_HOME`). The value is the file name without the `.json` extension - for example, `custom_palette = "MyPalette"` loads `~/.config/nythera/shared/palettes/MyPalette.json` with the default config location.

The Settings GUI lists palette files found in the directory when `source = "custom"` is selected. If the file is missing or invalid, the shell falls back to the `Nythera` built-in palette.

See [Palette](palette.md) for the custom palette JSON format.

---

## `wallpaper_scheme`

Picks the generator when `source = "wallpaper"`:

| Value            | Description                                             |
| ---------------- | ------------------------------------------------------- |
| `m3-tonal-spot`  | M3 default - balanced tones anchored on the seed colour |
| `m3-content`     | M3 for content-forward UIs - higher chroma              |
| `m3-fruit-salad` | M3 with playful cross-hue accents                       |
| `m3-rainbow`     | M3 spanning the full wheel for multi-accent layouts     |
| `m3-monochrome`  | M3 collapsed to a single hue                            |
| `vibrant`        | Custom - saturated and high-contrast                    |
| `faithful`       | Custom - stays close to the source image                |
| `soft`           | Custom - source-faithful with gentler saturation        |
| `dysfunctional`  | Custom - deliberately off-kilter                        |
| `muted`          | Custom - low-saturation                                 |

## Where next?

- [Palette](palette.md) covers colour roles, custom palette files, and terminal colours.
- [App Theming](app-theming.md) covers applying Nythera colours to app config files.
- [Template Reference](templates.md) covers template syntax, tokens, filters, hooks, and CLI rendering.
- [FAQ: external wallpaper apps](../getting-started/faq.md#how-do-i-use-nythera-colours-with-an-external-wallpaper-app) covers wallpaper-driven colours when another tool displays the wallpaper.
