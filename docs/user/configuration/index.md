# How configuration works

Nythera Shell is configured through plain TOML files that you can edit by hand and that Settings edits for you. When several files define a key, merge precedence determines which value wins. Settings writes into those same files.

For most users, keep your configuration in `~/.config/nythera/`, and let Settings and your editor work on those same files.

## Directory layout

```text
~/.config/nythera/
├── shell/
│   └── config.toml
├── files/
│   ├── config.toml
│   └── theme.toml    # optional Files transparency override
└── shared/
    ├── theme.toml    # shared [theme] settings
    └── palettes/

~/.local/state/nythera/
├── shell/            # Shell runtime state (never configuration)
│   ├── state.toml    # last-used values, UI sizes, active wallpaper paths
│   └── ...           # clipboard, notification history, screen time, ...
└── files/
    └── state.toml    # Files window geometry and expanded sections
```

The roots honour `NYTHERA_CONFIG_HOME`, `XDG_CONFIG_HOME`, and `NYTHERA_STATE_HOME` / `XDG_STATE_HOME` (in that order) and fall back to `~/.config` and `~/.local/state`. `NYTHERA_*_HOME` uses the same parent-directory convention as XDG: `NYTHERA_CONFIG_HOME=/tmp/profile` reads `/tmp/profile/nythera/`. Use the Nythera-specific variables to run a separate profile without changing the environment inherited by applications launched from the shell.

- **`shared/theme.toml`** holds the shared `[theme]` settings, including the mode, palette source, and template configuration. Nythera Shell and Nythera Files both read it.
- **`shell/config.toml`** holds everything else. Nythera Shell reads every `*.toml` file directly inside `shell/` (sorted alphabetically) plus anything pulled in with `[include]`. A single `config.toml` is the simplest setup; split files work well for modular dotfiles.
- **Defaults** are built in. Settings writes sparse configuration. Hand-written files can explicitly declare a default or an empty collection when that value is intentional. Run `nythera config export full` to inspect the effective settings, including defaults.

```toml
# ~/.config/nythera/shared/theme.toml
[theme]
mode = "dark"
source = "custom"
custom_palette = "My-Palette"
```

```toml
# ~/.config/nythera/shell/config.toml
[bar.default]
position = "top"
```

## Settings and your files are the same thing

When you change a setting in Settings (or through IPC, the setup wizard, or any control that persists), Nythera Shell edits the TOML file directly and atomically:

- Existing keys are edited at their winning definition. New shared `[theme]` settings use `shared/theme.toml`, and the primary destination for other Shell settings is `shell/config.toml`.
- Edits preserve comments and formatting where the TOML document supports it. Unwritable files fail with an error.
- If the file is a symbolic link (for example managed by a dotfile tool), Nythera Shell writes through to the link target and keeps the link in place.
- A value that equals the built-in default is removed instead of being stored, so files stay sparse.
- If a save would not change the merged result—for example because another file defines the same key later—Nythera Shell refuses the edit and reports why instead of silently writing a value that has no effect.

If a value appears to be ignored, check the other `*.toml` files in `shell/` and anything they include for a later definition.

### Modified indicators and reset

Settings marks a setting **Modified** when its value differs from the **built-in default**. The **Modified** filter lists them.

- **Reset** on a setting removes its explicit definitions so the built-in default applies again.
- **Reset Page** does the same for every setting on the page, after confirmation.
- Bars, monitor overrides, widgets, and accounts defined in TOML can be managed from Settings. Deletion removes the entity's definitions from its contributing files.

Resets leave unrelated keys and runtime state (such as the active wallpaper) intact.

## Live reload

Nythera Shell watches `shared/theme.toml`, every `*.toml` in `shell/`, and every file they include. A save is applied about 150 ms after the file is written, so multi-step editor saves reload once. Removing, renaming, or re-linking a watched file also reloads.

- If a file has an error, Nythera Shell **keeps the last working configuration** and shows the file, line, column, and message on screen.
- When you fix the file and save again, the valid configuration reloads automatically.
- Changing a file on disk updates Settings live if the window is open, and does not clobber another field you are editing.

Nythera Shell also validates `~/.config/nythera/files/` (including its includes and `shared/theme.toml`) even when Nythera Files is closed, so syntax errors are surfaced as you save. While Shell is running, alerts appear as an OSD (or desktop notification if OSD is disabled); without Shell, Files sends a desktop notification—never both.

### System defaults

Distributions or system administrators can ship defaults under `$XDG_CONFIG_DIRS/nythera/` (default `/etc/xdg/nythera/`). These files use the same TOML format, honour `[include]`, and load before your user configuration. Anything you set in `~/.config/nythera/` or through Settings takes priority. `autoload = false` in your own config only limits which of your own files load; it does not skip system defaults.

## Including extra files

Automatic loading only sees `*.toml` files sitting directly in `shell/`. To pull in files from subdirectories, load a specific file, or control load order without renaming files, add an `[include]` table:

```toml
# ~/.config/nythera/shell/config.toml
[include]
files = [
  "widgets/",                  # a directory: every *.toml inside it (sorted, non-recursive)
  "bars/top.toml",             # a single file
  "~/.config/shared/base.toml", # ~, $VAR and ${VAR} are expanded
]

[bar.default]
position = "top"
```

Relative paths resolve against the directory of the including file. **The including file wins**: included files are merged first as a base, and the including file's own settings layer on top. Includes can nest, and cycles are detected and skipped. When Settings edits a value defined in an included file, that included file is updated with its comments preserved.

### Switching profiles

By default, every `*.toml` in `shell/` loads alongside your includes. To load only a chosen entry file and its includes, set `autoload = false`:

```toml
# ~/.config/nythera/shell/config.toml
[include]
autoload = false
files = ["profiles/work.toml"]
```

`autoload` only applies to files loaded directly from the config folder; it is ignored in included files.

## Precedence order

1. Built-in defaults
2. `shared/theme.toml` (the shared `[theme]` base)
3. System-level defaults in `$XDG_CONFIG_DIRS/nythera/`
4. `*.toml` files in `shell/` — for each file, its `[include]` targets first, then the file's own settings on top
5. GUI-managed overrides in the resolved state directory (`~/.local/state/nythera/shell/`)

Later layers win.

## Theme inheritance with Nythera Files

`shared/theme.toml` is the single place the theme is chosen, read by both Nythera Shell and Nythera Files. Custom palettes live in `~/.config/nythera/shared/palettes/`, and downloaded community palettes live in `~/.local/state/nythera/shared/community-palettes/`.

## Runtime state

State covers values Nythera Shell remembers that are not user settings: active wallpaper paths, window sizes, last-used values, and history. It lives in `~/.local/state/nythera/shell/`, keeping runtime churn out of version-controlled config directories.

- Active wallpaper paths (`[wallpaper]` `default`, `last`, and per-monitor `[wallpaper.monitors]`) live in `shell/state.toml`, while wallpaper preferences remain in `shell/config.toml`.
- Shell stores recently used items in `history/`, notification history and assets in `notifications/`, screen time and usage counts in `usage/`, and logs in `logs/`.
- Shell caches use `~/.cache/nythera/shell/`. Shared user config schemas live in `~/.local/share/nythera/shared/config-schemas/`. Cache and data roots honour `NYTHERA_CACHE_HOME` and `NYTHERA_DATA_HOME` before their XDG equivalents.

## Legacy layout and automatic migrations

While no Shell TOML exists in `~/.config/nythera/shell/`, Nythera Shell falls back to reading legacy flat profiles (`~/.config/nythera/` + `~/.local/state/nythera/settings.toml`).

When a release changes the shape of a setting, Nythera Shell normalises old values on load and keeps a migration warning visible until you update the source TOML. Run `nythera config validate` to list every affected key, its source location, and its canonical replacement.

## File locations

| What | Where | Purpose |
| --- | --- | --- |
| Shared theme | `~/.config/nythera/shared/theme.toml` | `[theme]`, read by Shell and Files |
| Shell config | `~/.config/nythera/shell/config.toml` | All other Shell settings |
| Shell runtime state | `~/.local/state/nythera/shell/` | `state.toml`, clipboard, history, notifications, logs |
| Calendar credentials | Desktop Secret Service or CalDAV password file | CalDAV passwords and Google refresh tokens |
| Encrypted storage key | Desktop Secret Service or explicit key file | Master key for encrypted clipboard and calendar data |
| Calendar event cache | `$XDG_CACHE_HOME/nythera/shell/calendar/events.enc` | Encrypted last-known-good events |
| Custom palettes | `~/.config/nythera/shared/palettes/` | User colour palette files |
| Local plugins | `~/.local/share/nythera/shell/plugins/` | Manually installed plugins |
| Plugin source repos | `~/.local/state/nythera/shell/plugins/sources/` | Re-fetchable git source caches |
| Exported plugin files | `~/.local/state/nythera/shell/plugins/materialized/` | Runtime files exported from git sources |
| Community palettes | `~/.local/state/nythera/shared/community-palettes/` | Downloaded palette catalogue |
| Community templates | `~/.local/state/nythera/shell/community-templates/` | Downloaded template catalogue |

## Exporting config

Export the merged user config or full effective config (including defaults) to stdout:

```sh
nythera config export > nythera-config.toml
nythera config export full > nythera-full-config.toml
```

To strip or blank recognised credentials before sharing dotfiles:

```sh
nythera config export --credentials omit > nythera-config.toml
```

`--credentials` accepts `keep` (default), `omit`, or `blank`. It covers calendar `server_url` values, git plugin source `location` URLs, and plugin settings marked `secret`, though Nythera Shell cannot detect credentials embedded in arbitrary hook or command strings. The Settings actions menu also provides **Export Config...** with **Merged User Config**, **Full Effective Config**, and the same **Credentials** options.

## Validating your configuration

```sh
nythera config validate
```

With no arguments, `validate` checks the merged configuration (`shared/theme.toml`, `shell/*.toml`, and their includes). Pass a directory or single file to check just that target:

```sh
nythera config validate ./my-config-dir
nythera config validate ./config.toml
```

- **Errors** (TOML syntax errors, invalid colours, missing `[include]` targets, invalid cross-field combinations) exit with status `1`.
- **Warnings** (unknown keys, deprecated/migrated keys, clamped ranges, wrong types) print advisory diagnostics with file, line, and column, and exit with status `0`.
