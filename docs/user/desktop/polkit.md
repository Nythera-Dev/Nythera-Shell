# Polkit Authentication Agent

Nythera Shell includes a built-in Polkit authentication agent (`src/shell/polkit/`) for privilege elevation prompts such as NetworkManager connections, system updates, or administrative tools.

## Enabling and configuring

Enable the agent in **Settings → Security** or in `~/.config/nythera/shell/config.toml`:

```toml
[shell]
polkit_agent          = true
polkit_colorize_icons = false
```

| Key | Default | Description |
| --- | --- | --- |
| `[shell].polkit_agent` | `false` | Start Nythera Shell's built-in polkit agent asynchronously after shell startup. |
| `[shell].polkit_colorize_icons` | `false` | Tint identified application icons in authentication prompts. |
| `[shell].password_mask_style` | — | Password masking style shared with the lock screen (**Settings → Security**). |
| `[shell.panel].polkit_placement` | `"floating"` | `floating` or `attached` (**Settings → Panels**). |
| `[shell.panel].polkit_position` | `"center"` | Panel position when floating (**Settings → Panels**). |

!!! warning
    Only one polkit authentication agent can be registered per desktop session. Leave `polkit_agent = false` if another desktop polkit agent is already running in your session.
