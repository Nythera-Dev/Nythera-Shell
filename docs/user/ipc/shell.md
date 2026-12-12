# Shell

These commands control shell state, logging, settings windows, the window switcher, and session actions.

## General

| Action               | Command                                                     | Description                                                                                                                                                                                                                                                    |
| -------------------- | ----------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Print status         | <IpcCommand command="status" />                             | Print basic shell state as JSON.                                                                                                                                                                                                                               |
| Show log level       | <IpcCommand command="log-level-status" />                   | Print the current console log level.                                                                                                                                                                                                                           |
| Set log level        | <IpcCommand command="log-level-set debug" />                | Set the console log level for the running session. Use `debug`, `info`, `warn`, or `error`.                                                                                                                                                                    |
| Reload config        | <IpcCommand command="config-reload" />                      | Reload the merged Nythera config stack immediately.                                                                                                                                                                                                            |
| Get config           | <IpcCommand command="config-get <path>" />                  | Print the effective value at a config path, including built-in defaults (e.g. `config-get shell.font_family`). Unknown paths return an error.                                                                                                                  |
| Set config           | <IpcCommand command="config-set <path> <value>" />          | Validate a TOML value and save it to the owning Shell or theme TOML, then reload. Quote strings (e.g. `config-set shell.font_family "'Noto Sans'"`). A key segment with `/` or `.` takes TOML quotes: `config-set 'plugin_settings."author/plugin".key' true`. |
| Open settings        | <IpcCommand command="settings-open [context]" />            | Open or focus the graphical settings window, optionally at a specific section (e.g. `bar`).                                                                                                                                                                    |
| Open plugin settings | <IpcCommand command="settings-open-plugin <author/plugin>" /> | Open the settings window at an installed plugin's settings. The plugin must be enabled and expose settings.                                                                                                                                                    |
| Close settings       | <IpcCommand command="settings-close" />                     | Close the graphical settings window.                                                                                                                                                                                                                           |
| Toggle settings      | <IpcCommand command="settings-toggle [context]" />          | Open or close the graphical settings window, optionally at a specific section.                                                                                                                                                                                 |

Set `NYTHERA_LOG_LEVEL` to `debug`, `info`, `warn`, or `error` before startup to choose the initial console log level. The default is `info`; the file log remains unfiltered.

## Window Switcher

Open the Alt+Tab-style overlay from a compositor shortcut, a terminal or a script.

| Action | Command | Description |
| --- | --- | --- |
| Open | <IpcCommand command="window-switcher" /> | Open on the preferred monitor and select the next window. |
| Open from a held-modifier shortcut | <IpcCommand command="window-switcher hold" /> | Switch when the shortcut modifier is released. A quick tap activates the previous window and closes the overlay. |
| Open in reverse | <IpcCommand command="window-switcher reverse" /> | Select one step backwards. Combine with `hold` for a reverse shortcut. |
| Open with a fixed scope | <IpcCommand command="window-switcher current" /> | Limit the list to the workspace visible on the switcher's monitor. |
| Close | <IpcCommand command="window-switcher close" /> | Close the overlay without switching windows. `hide` is an alias. |

### Hyprland keybinds

Add these bindings to `hyprland.lua`:

```lua
hl.bind("ALT + Tab", hl.dsp.exec_cmd("nythera msg window-switcher hold"))
hl.bind("ALT + SHIFT + Tab", hl.dsp.exec_cmd("nythera msg window-switcher hold reverse"))
```

### Window scope

| Argument | Windows listed |
| --- | --- |
| `all` | Every window across all monitors and workspaces. |
| `output` | All workspaces on the monitor showing the switcher. |
| `workspace` | The visible workspace on each monitor. |
| `current` | The visible workspace on the monitor showing the switcher. |

Combine one action, one scope and `reverse` in any order, for example `nythera msg window-switcher hold current`. The scope applies until the overlay closes or the next invocation. Omit the scope to use `show_all_outputs` and `current_workspace_only` from `[shell.window_switcher]`. On Hyprland, a visible special workspace takes precedence over the regular workspace it covers.

### Controls and previews

- **Tab**, **Shift+Tab**, the arrow keys and scrolling move the selection. Scroll down or right for the next window, or up or left for the previous one.
- Release the shortcut modifier, press **Enter** or click a card to switch. Press **Escape** to cancel. When opened from a terminal without `hold`, use the overlay controls to confirm or cancel.
- Use the close button on a hovered card to close that window. The list updates as windows open, close or change title, and a title change keeps the same window selected.

The [Window switcher settings](../desktop/window-switcher.md#window-switcher) cover the `carousel`, `compact`, `grid` and `icons` layouts, ordering, captions, counters and icons. The `icons` layout keeps the entire window list in stationary tiles and moves the selection frame between them.

Preview layouts use static window snapshots when the compositor supports foreign-toplevel image capture. Nythera captures the selected window first. While a preview is pending, the icon stays in its corner. A window whose preview is unavailable uses a centred application icon. The overlay's reveal and card animations follow `[shell.animation]`, and the selected card's shadow follows `[shell.shadow]`.

## Session

| Action           | Command                                           | Description                                                                                     |
| ---------------- | ------------------------------------------------- | ----------------------------------------------------------------------------------------------- |
| Lock session     | <IpcCommand command="session lock" />             | Lock the current session. `loginctl lock-session` uses the same path when Nythera is running.   |
| Suspend system   | <IpcCommand command="session suspend" />          | Suspend without locking first.                                                                  |
| Lock and suspend | <IpcCommand command="session lock-and-suspend" /> | Suspend once the session is locked. If the lock screen is disabled, suspend immediately.                                         |
| Log out          | <IpcCommand command="session logout" />           | End the graphical session through UWSM when active, otherwise compositor-native when available. |
| Reboot           | <IpcCommand command="session reboot" />           | Reboot the system.                                                                              |
| Reboot to UEFI   | <IpcCommand command="session reboot-uefi" />      | Reboot into the UEFI firmware setup (requires systemd and a UEFI boot).                         |
| Shut down        | <IpcCommand command="session shutdown" />         | Shut down the system.                                                                           |
