# Control Centre

The Control Centre is Nythera Shell's unified quick-settings and status panel. Open it from the `control-center` bar widget, a [Hot Corner](../desktop/hot-corners.md), or IPC:

![Nythera Shell Control Centre](../../assets/images/nythera-shell-control-center.png)

*Example screenshot captured in an isolated Nythera Shell session.*

```sh
# Toggle the Control Centre
nythera msg panel-toggle control-center

# Open on a specific tab
nythera msg panel-open control-center audio
```

## Sidebar and look

Configure Control Centre placement (`control_center_placement`, default `"attached"`) and look under **Settings → Panels** (see [Panels](../configuration/panels.md)), and sidebar options under **Settings → Control Centre**:

- **Sidebar modes**: expanded (icons + labels), compact (icon-only), or hidden.
- **`[control_center].show_avatar_border`** (default `true`): draw the accent ring around your user avatar on the Home tab.

## Implemented tabs

The Control Centre implements 12 tabs (`src/shell/control_center/tabs/`):

1. **Home** — user profile header, quick status overview, configurable [Control Centre shortcuts](shortcuts.md) (including built-in actions such as Screen Recorder and plugin shortcuts), and quick links to Settings and session controls.
2. **Media** — active MPRIS media player controls (play/pause, previous/next, seek, artwork) and optional audio visualiser.
3. **Audio** — master output/input volume sliders, overdrive toggle (`[audio].enable_overdrive` up to 150%), device selection, and per-application PipeWire mixer streams.
4. **Weather** — current conditions and forecast from `[weather]` and `[location]` (requires `[weather].enabled = true`).
5. **Calendar** — interactive month grid with optional ISO 8601 week numbers (`[control_center.calendar].show_week_numbers`) and upcoming calendar events (`show_events_card`).
6. **Notifications** — recent notification history, per-app grouping, Do Not Disturb toggle, and action buttons.
7. **Network** — Wi-Fi scanning and connection management (including Enterprise 802.1X), Ethernet, VPN connections, cellular/modem status, and external IP display.
8. **Bluetooth** — adapter power toggle, device discovery, pairing, trust, and connect/disconnect controls.
9. **Monitor** — per-output display brightness sliders using sysfs backlight or `ddcutil` (`[brightness]`).
10. **System** — live CPU, memory, swap, disk, GPU, and network throughput telemetry.
11. **Screen Time** — application usage tracking and daily screen-time summaries stored under `~/.local/state/nythera/shell/usage/`.
12. **Power** — battery and UPower device status plus system power-profile selection (`power-profiles-daemon` / `tuned`).
