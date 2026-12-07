# bluetooth

Shows the Bluetooth adapter state and connected device. Left-click opens the Bluetooth tab in the control centre. Right-click toggles adapter power.

| Setting                         | Type   | Default    | Description                                                                                                                                                       |
| ------------------------------- | ------ | ---------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `show_label`                    | bool   | `false`    | Show the connected device name next to the icon                                                                                                                   |
| `glyph_position`                | string | `"before"` | Place the icon `"before"` or `"after"` the device name. See [Peek](index.md#peek)                                                                   |
| `peek`                          | bool   | `false`    | Show only the icon and reveal the device name on hover. See [Peek](index.md#peek)                                                                   |
| `peek_delay_ms`                 | int    | `100`      | Hover time before the device name reveals, from `0` to `2000` ms                                                                                                  |
| `hide_when_adapter_off`         | bool   | `false`    | Hide the widget when the adapter is powered off. While hidden, the widget's right-click power toggle is unavailable; re-enable Bluetooth from the control centre. |
| `hide_when_no_connected_device` | bool   | `false`    | Hide the widget when no Bluetooth device is connected.                                                                                                            |

```toml
[widget.bluetooth]
show_label = true
```
