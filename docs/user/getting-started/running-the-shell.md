# Running Nythera Shell

!!! tip
    Use Wayland compositor autostart as the primary launch method.

## Compositor autostart

### Umbriel (primary)

Add `"nythera"` to the `autostart` array under `[general]` in `~/.config/umbriel/config.toml`, preserving any existing entries:

```toml
[general]
autostart = ["nythera"]
```

### Niri

Add the following line to `~/.config/niri/config.kdl`:

```kdl
spawn-at-startup "nythera"
```

### Hyprland

Append the launch call to your `hyprland.start` hook in `~/.config/hypr/hyprland.lua`:

```lua
hl.on("hyprland.start", function()
  hl.exec_cmd("nythera")
end)
```

If your compositor expects startup commands to return once the shell has initialised, start Nythera Shell in daemon mode:

```sh
nythera --daemon
```

Daemon mode returns after the shell has initialised. When enabled, the optional polkit authentication agent starts asynchronously after the interface is ready.

## Manual launch for debugging

To run Nythera Shell in the foreground for testing or debugging, execute:

```sh
nythera
```

## Logs

Nythera Shell writes its main log to `~/.local/state/nythera/shell/logs/nythera.log` by default. `NYTHERA_STATE_HOME` overrides the base state root, followed by `XDG_STATE_HOME`. When the current log reaches 1 MiB, the previous log is rotated to `nythera.log.1`.

## Starting, stopping, and restarting

- `nythera start` launches the shell through the same startup path as `nythera` (add `--daemon` to detach after startup). Starting another instance while Nythera Shell is already running reports an error.
- `nythera stop` gracefully stops the running shell.
- `nythera restart` stops and restarts the shell, preserving foreground or daemon mode and the single-instance lock.

Both `stop` and `restart` report an error if Nythera Shell is not running.
