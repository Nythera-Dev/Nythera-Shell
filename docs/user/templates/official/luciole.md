# Luciole

The built-in Luciole template applies Nythera's palette to the Luciole file manager, including backgrounds, text, accents, hover states, and error colours.

## Setup

Enable **Luciole** under **Settings → Templates**, or add `"luciole"` to your existing `builtin_ids` list:

```toml
[theme.templates]
enable_builtin_templates = true
builtin_ids = ["luciole"]
```

Nythera writes the rendered palette to `~/.config/luciole/colors.toml`, honoring `$XDG_CONFIG_HOME`. Luciole loads this file automatically and updates open windows whenever it changes. No include, reload command, or restart is needed.

The generated file holds Nythera's current palette, which follows [`[theme].mode`](../../theming/index.md#mode), plus its dark and light variants. Luciole uses the current palette unless **Settings → Appearance → Colour Scheme** picks Dark or Light. Disabling the template removes `colors.toml`, restoring Luciole's built-in palette. Luciole's settings and saved state are preserved.

If you previously declared a user template for Luciole, remove that declaration before enabling the built-in template so only one template writes `colors.toml`.
