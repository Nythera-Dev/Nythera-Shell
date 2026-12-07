# Uninstalling

## Remove installed files

If you installed Nythera Shell from source using `just`, run the matching uninstall target from your checkout:

```sh
just uninstall debug
```

Or for a release install:

```sh
just uninstall release
```

If you installed manually into a user prefix such as `~/.local`, remove the installed binary and shared Shell data:

```sh
rm -f ~/.local/bin/nythera
rm -rf ~/.local/share/nythera/shell
```

## Clean up configuration, state, and cache

Nythera Shell stores its configuration, runtime state, and cache under the scoped `shell/` subdirectories:

```sh
rm -rf ~/.config/nythera/shell
rm -rf ~/.local/state/nythera/shell
rm -rf ~/.cache/nythera/shell
rm -rf ~/.local/share/nythera/shell
```

!!! warning
    If you also use **Nythera Files**, do **not** delete `~/.config/nythera/shared/`, `~/.local/state/nythera/shared/`, or the `files/` subdirectories. Both applications read the shared theme and palette directories.

If you no longer use Nythera Files either and want to remove all Nythera user data, remove the top-level directories:

```sh
rm -rf ~/.config/nythera
rm -rf ~/.local/state/nythera
rm -rf ~/.cache/nythera
rm -rf ~/.local/share/nythera
```

## Generated application templates

If you enabled any application theming templates under `[theme.templates]`, remove any generated theme files or imports from those target applications manually if desired.
