# Setup Wizard

The Setup Wizard opens on first launch when `~/.local/state/nythera/shell/.setup-complete` does not yet exist, helping you choose an initial wallpaper and theme before entering the desktop.

## What it configures

- **Wallpaper**: browse and select an initial wallpaper image.
- **Mode**: switch between dark and light theme modes.
- **Palette source**: choose either a built-in palette or wallpaper-derived colour generation with a selected scheme.

Selections made in the Setup Wizard write directly to `~/.config/nythera/shared/theme.toml` and `~/.local/state/nythera/shell/state.toml` using the same atomic configuration writer as Settings.

Clicking **Get Started** records `~/.local/state/nythera/shell/.setup-complete` so the wizard does not open automatically on subsequent launches.
