# Nythera Shell

Nythera Shell is a native C++23 Wayland desktop shell forked from Noctalia and powered by NytheraLib. It provides configurable bars and floating islands, a launcher, Control Centre, notifications, lock screen, dock, desktop widgets, theming, IPC, and Luau plugin support.

Umbriel is the primary development and tested Wayland compositor; other Wayland compositors remain supported through the compositor platform layer where practical.

## Getting started

- [Installation](getting-started/installation.md) — build from source against NytheraLib, install locally, or migrate an existing legacy fork profile.
- [Setup Wizard](getting-started/setup-wizard.md) — initial wallpaper and theme setup on first launch.
- [Running Nythera Shell](getting-started/running-the-shell.md) — compositor autostart, daemon mode, logs, and lifecycle commands.
- [Uninstalling](getting-started/uninstall.md) — remove installed binaries, assets, and Shell-specific data.
- [FAQ](getting-started/faq.md) — answers to common setup, configuration, and troubleshooting questions.

## Configuration and compositors

- [How configuration works](configuration/index.md) — TOML layout, live reload, shared `theme.toml` inheritance, exports, and validation.
- [General settings](configuration/general.md), [Appearance](configuration/appearance.md), [Panels](configuration/panels.md), [Haze / Nebula background](configuration/haze.md), [Keybinds](configuration/keybinds.md), [Shell settings](configuration/shell.md).
- [Compositor settings](compositor-settings/umbriel.md) — Umbriel (primary), Niri, Hyprland, Sway/Scroll, Labwc, Mango, KDE Plasma, and systemd service setup.

## Desktop, bars, and panels

- [Bars, floating islands, and Screen Wrap](bar/index.md) and [Bar widgets](bar/widgets/index.md) (including [Screen Recorder](bar/widgets/screen-recorder.md)).
- [Control Centre](control-center/index.md) and [Shortcuts](control-center/shortcuts.md).
- [Launcher](launcher/index.md), [Dock](dock/index.md), [Lock screen](lockscreen/index.md).
- [Screenshots and screen recording](desktop/screenshots.md), [Workspace Map](desktop/workspace-map.md), [Window Inspector](desktop/window-inspector.md), [Hot Corners](desktop/hot-corners.md), [Polkit authentication agent](desktop/polkit.md), [OSD](desktop/osd.md), [Clipboard](desktop/clipboard.md), [Wallpaper & backdrop](desktop/wallpaper.md), [Desktop widgets](desktop/widgets.md).

## Theming, services, IPC, and plugins

- [Theming](theming/index.md), [Palette](theming/palette.md), [App theming](theming/app-theming.md), [Template reference](theming/templates.md).
- [Services](services/audio.md) — Audio, Battery, Bluetooth, Brightness, Calendar, Idle, Location, Night Light, Notifications, System Monitor, and Weather.
- [Hooks](automation/hooks.md) and [IPC commands](ipc/index.md).
- [Plugins](plugins/index.md) and [Plugin development](plugins/development/index.md) (including [Plugin API versions](plugins/development/plugin-api.md)).
