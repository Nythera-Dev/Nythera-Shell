# control-center

Opens the control centre panel on click.

| Setting                 | Type   | Default     | Description                                                                                       |
| ----------------------- | ------ | ----------- | ------------------------------------------------------------------------------------------------- |
| `glyph`                 | string | `"nythera"` | Bar glyph name: Nythera alias, Tabler icon name, or `U+` / `0x` codepoint                         |
| `custom_image`          | string | `""`        | Path to a custom image displayed instead of the glyph. Leave empty to use the glyph               |
| `custom_image_colorize` | bool   | `false`     | When `true`, tint the custom image with the widget **Colour** setting (same as the glyph fallback) |

```toml
[widget.control-center]
custom_image = "/path/to/image.png"
custom_image_colorize = true
```
