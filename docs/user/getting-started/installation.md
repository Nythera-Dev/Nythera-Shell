# Installation

Nythera Shell (currently `0.1.1`) is a source-built project. Shell AUR publication remains disabled. Packages published for Noctalia do not install Nythera Shell.

## Prerequisites

Nythera Shell links dynamically against **NytheraLib's shared modules** through the `nythera-core`, `nythera-config`, `nythera-filesystem`, `nythera-network`, `nythera-imaging`, `nythera-theme`, `nythera-gui`, `nythera-widgets`, and `nythera-filedialogs` pkg-config modules, each at version `>=0.7.0`. Build and install NytheraLib first into `/usr/local` or the local development prefix `~/.local/opt/nythera-lib`.

See [BUILDING.md](https://github.com/Nythera-Dev/Nythera/blob/dev/BUILDING.md) in the Nythera Shell repository for the full dependency list.

## Build from source

Clone the `dev` branch and build with `just`:

```sh
git clone --branch dev https://github.com/Nythera-Dev/Nythera.git nythera-shell
cd nythera-shell
just build
```

The default `debug` build configures `debugoptimized` and produces `build-debug/nythera`. To build a release binary (`build-release/nythera`), run `just build release`.

## Install and run

```sh
just install debug
nythera --daemon
nythera msg status
```

`just install debug` (or `just install release`) installs the `nythera` executable, `share/nythera/assets`, desktop entries (`dev.nythera.Nythera*.desktop`), icons, and Bash/Fish/Zsh completions under the configured prefix (default `/usr/local`, which must be writable). See [PACKAGING.md](https://github.com/Nythera-Dev/Nythera/blob/dev/PACKAGING.md) for staged installs and the complete asset layout.

Application configuration and runtime data use the scoped XDG directories under `nythera/shell/` and `nythera/shared/` (see [How configuration works](../configuration/index.md)); no Noctalia installation is required.

## Migrating an existing fork profile

If you are migrating from an earlier legacy fork profile, stop the old shell while the session is unlocked and run:

```sh
nythera config migrate-legacy --include-keyring
```

This copies the isolated profile without modifying the original files or overwriting existing Nythera files. Packaged Noctalia profiles are not imported automatically. See [REBRAND.md](https://github.com/Nythera-Dev/Nythera/blob/dev/REBRAND.md) for explicit `--source-*` flags, keyring handling, and external integration contracts.
