# Launcher

The Nythera Launcher provides application search, recent/pinned views, categories, and built-in or plugin providers. It displays the Nythera logo, Nythera Display wordmark, and palette-aware header accent.

![Nythera Shell Launcher](../../assets/images/nythera-shell-launcher.png)

*Example screenshot captured in an isolated Nythera Shell session.*

Toggle the launcher from a bar `launcher` widget, a [Hot Corner](../desktop/hot-corners.md), or IPC (`nythera msg panel-toggle launcher`).

## Layout and appearance

Settings live under `[shell.launcher]` in **Settings → Launcher**:

| Key                         | Default    | Description                                                                                                                                                                                      |
| --------------------------- | ---------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| `layout`                    | `"full"`   | `full` (navigation tabs, header, and views), `simple` (compact 560×500 search + optional category chips), or `startmenu` (category sidebar, list/grid views, and profile/settings/power footer). |
| `width`                     | `760`      | Panel width in pixels (`560`–`1200`) in `full` layout.                                                                                                                                           |
| `search_position`           | `"top"`    | Place the toolbar at `top` or `bottom` in `full` layout.                                                                                                                                         |
| `default_view`              | `"recent"` | Initial view in `full` layout: `recent`, `pinned`, `all`, or `categories`.                                                                                                                       |
| `categories`                | `true`     | Show the category chip row under search in `simple` layout.                                                                                                                                      |
| `category_icons_only`       | `false`    | Hide category labels and keep names in tooltips.                                                                                                                                                 |
| `show_navigation_labels`    | `true`     | Show text labels for `Recent`, `Pinned`, `All`, `Categories`, and `Providers` tabs.                                                                                                              |
| `show_settings_button`      | `true`     | Show the Settings shortcut beside search.                                                                                                                                                        |
| `show_session_button`       | `true`     | Show the session-actions shortcut beside search.                                                                                                                                                 |
| `show_icons`                | `true`     | Show application icons in results.                                                                                                                                                               |
| `show_app_origin_indicator` | `true`     | Show package origin indicators on application results.                                                                                                                                           |
| `compact`                   | `false`    | Use smaller icons and tighter result rows.                                                                                                                                                       |
| `app_grid`                  | `false`    | Display grid-capable providers and provider overview as icon grids.                                                                                                                              |
| `colorize_icons`            | `false`    | Tint application icons with `[shell].app_icon_color`.                                                                                                                                            |
| `ignore_mouse`              | `false`    | Ignore mouse hover and clicks inside the launcher.                                                                                                                                               |

For panel transparency, borders, and `floating`/`attached` placement (`launcher_placement`, `launcher_position`), see [Panels](../configuration/panels.md).

## Usage tracking and pinning

- `track_usage = true` records launch history for the **Recent** view.
- `sort_by_usage = true` boosts frequently launched items in search results.
- `pinned = [...]` lists desktop entry IDs shown in the **Pinned** view (for example `["firefox", "kitty"]`).

## Providers

Built-in providers are triggered by `provider_prefix` (default `"/"`) followed by the provider's trigger word, or automatically in unprefixed search when `global = true`:

| Provider   | Config section                          | Default `prefix` | `global` default | Purpose                                                                        |
| ---------- | --------------------------------------- | ---------------- | ---------------- | ------------------------------------------------------------------------------ |
| Calculator | `[shell.launcher.providers.calculator]` | `"calc"`         | `true`           | Evaluate expressions and currency conversions (`fetch_exchange_rates = true`). |
| Emoji      | `[shell.launcher.providers.emoji]`      | `"emo"`          | `false`          | Search and copy/paste emoji (`auto_paste` controls paste behaviour).           |
| Session    | `[shell.launcher.providers.session]`    | `"session"`      | `false`          | Trigger lock, logout, suspend, reboot, or power-off actions.                   |
| Wallpaper  | `[shell.launcher.providers.wallpaper]`  | `"wall"`         | `false`          | Browse and apply wallpapers.                                                   |
| Windows    | `[shell.launcher.providers.windows]`    | `"win"`          | `false`          | Search and focus open windows.                                                 |

Plugin launcher providers and custom dmenu-style providers can also be configured under `[shell.launcher.providers.<id>]`.
