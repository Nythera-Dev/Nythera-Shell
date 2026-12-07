# Hot Corners

Hot Corners trigger Nythera Shell actions or custom commands when the pointer enters a screen corner.

## Configuration

Hot Corners are disabled by default and configured under `[hot_corners]` in `~/.config/nythera/shell/config.toml`:

```toml
[hot_corners]
enabled  = true
delay_ms = 150

[hot_corners.top_left]
action = "launcher"

[hot_corners.bottom_right]
action  = "command"
command = "nythera msg panel-toggle control-center"
```

| Key | Default | Description |
| --- | --- | --- |
| `enabled` | `false` | Enable or disable hot-corner triggers across outputs. |
| `delay_ms` | `0` | Hold time in milliseconds before the action fires (`0` triggers immediately on pointer entry). |

Each corner table (`[hot_corners.top_left]`, `[hot_corners.top_right]`, `[hot_corners.bottom_left]`, `[hot_corners.bottom_right]`) accepts:

| Key | Default | Description |
| --- | --- | --- |
| `action` | `"none"` | `none`, `launcher`, `window-switcher`, `control-center`, or `command`. |
| `command` | `""` | Shell command executed when `action = "command"`. |
