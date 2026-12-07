# Frequently Asked Questions

## General

### What compositors and distributions are supported?

Nythera Shell is a personal fork developed and primarily tested on **Umbriel** on **Arch Linux**. Other Wayland compositors supported through the compositor platform layer (including Niri, Hyprland, Sway, Scroll, Labwc, Mango, and KDE Plasma) remain supported where practical, though not every compositor or distribution combination is actively tested.

### Does Nythera Shell support touchscreen scrolling?

Not yet. Touch drag scrolling in scrollable lists and panels is not implemented.

### How do I start Nythera Shell automatically?

Nythera Shell does not manage session autostart from Settings. Use your compositor's autostart mechanism instead:

- **Umbriel (primary)**: add `"nythera"` to `autostart` under `[general]` in `~/.config/umbriel/config.toml`.
- **Niri**: add `spawn-at-startup "nythera"` to `~/.config/niri/config.kdl`.
- **Hyprland**: call `hl.exec_cmd("nythera")` inside your `hyprland.start` hook in `~/.config/hypr/hyprland.lua`.
- **Sway / Scroll**: add `exec nythera` to `~/.config/sway/config` (or equivalent).
- **Labwc**: add `nythera` to `~/.config/labwc/autostart`.
- **Mango**: add `exec_once=nythera` to `~/.config/mango/config.conf`.
- **KDE Plasma**: add `nythera` under **System Settings → Autostart**.

If your compositor expects startup commands to return once the shell has initialised, use `nythera --daemon`. See [Running Nythera Shell](running-the-shell.md) for details.

## Configuration

### Where should I put my config, and why is my setting ignored?

If you only use Settings, you normally do not need to edit config files by hand. Settings writes changes to the winning TOML definition, or to `~/.config/nythera/shell/config.toml` (and `~/.config/nythera/shared/theme.toml` for `[theme]` settings).

If you write config by hand, place `*.toml` files in `~/.config/nythera/shell/`. Nythera Shell reads every `*.toml` file directly in that directory, sorted alphabetically, and merges them. If a setting appears ignored, check other `*.toml` files in `shell/` and any `[include]` files for a later definition.

See [How configuration works](../configuration/index.md) for the full load order and export options.

### How does Nythera Shell resolve application icons?

Nythera Shell resolves application icons through GTK's icon-theme support. The dock, taskbar, launcher, and other shell surfaces use the active GTK icon theme; changing an icon theme only in a Qt control centre does not affect Nythera Shell's application icons.

Configure and apply the icon theme through your system's GTK settings (for example with `nwg-look`). Icon themes that declare `FollowsColorScheme=true` in their `index.theme` (such as Breeze, Tela, or Colloid) tint their recolourable parts with Nythera's palette colours. Other themes keep their own colours.

### Why do two copies of the same widget share settings?

Widget settings are attached to the widget name used in the bar list. If you place the same name twice, both entries share the same configuration.

In Settings, open the **Add widget** selector and enable **Named Widget** before choosing the widget type, creating one named widget for each copy you want to configure separately. Middle-click a widget to open the Settings page for that exact instance.

In text config, give each copy its own name and set `type` to the widget type:

```toml
[bar.default]
end = ["sysmon-left", "sysmon-right"]

[widget.sysmon-left]
type = "sysmon"

[widget.sysmon-right]
type = "sysmon"
```

### How do I choose Monday or Sunday as the first day of the week?

There is no Nythera-specific toggle or TOML key for this. Nythera Shell follows your system locale, so set the first day of the week through `LC_TIME`.

### How can I make the UI bigger or smaller?

Start with compositor output scaling for HiDPI monitors so all Wayland clients scale consistently.

For Nythera-specific sizing in Settings:

- **Appearance → Accessibility → UI Scale** (`[accessibility].ui_scale`) — non-bar shell UI such as panels, launcher, clipboard, and settings.
- **Appearance → Accessibility → Font Scale** (`[accessibility].font_scale`) — all shell text, including bars.
- **Bar → Layout → Content scale** (`[bar.<name>].scale`) and **Bar → Widgets → Font Scale** (`[bar.<name>].font_scale`) — bar content and text.
- Middle-click a bar widget to open widget-specific size settings (`[widget.<name>].scale`) where available.

### How do I turn off blur behind a transparent bar?

On Niri, making a bar transparent only changes Nythera surface opacity. When `ext-background-effects` support is active, Nythera Shell still publishes blur regions for its layer surfaces, so the compositor can continue blurring behind the bar.

The default xray blur samples the wallpaper, which can leave faint wallpaper-coloured pixels around rounded corners. Configure `xray false` in Niri's layer rule to blur the actual content behind the shell, or `blur false` to disable the effect.

### How do I tweak the seam between the bar and attached panels?

Attached panels (such as the Control Centre) sit flush against the bar, so the seam can show a faint cut, hairline gap, or doubled edge depending on your compositor and display scaling—especially on highly transparent bars. Raising `background_opacity` towards `1.0` removes it; otherwise three settings control the seam:

- **`panel_overlap`** (**Bar → Layout → Advanced**): logical pixels an attached panel is pulled into the bar (default `1`). Try `0` if you see a faint line, or a larger value if a gap appears; negative values push the panel away. Can be overridden per monitor under `[bar.<name>.monitor.*]`.
- **`contact_shadow`** (**Bar → Effects**): draws a dark gradient where an attached panel meets the bar for a lifted look. Applies the next time a panel opens.
- **Compositor blur**: the bar and attached panel are separate Wayland surfaces blurred independently, so large blur offsets can reveal the split. Lowering compositor blur size/passes often helps more than tuning `panel_overlap`.

```toml
[bar.default]
panel_overlap  = 0
contact_shadow = true
```

### How can I get Nythera Shell to display in my language?

Nythera Shell follows your system locale by default. To override it in Settings, use **Appearance → Interface → Language**, or set `[shell].lang` in TOML:

```toml
[shell]
lang = "fr"
```

Untranslated strings fall back to English. Language values accept BCP-47 tags (`pt-BR`, `zh-Hans`) or POSIX locale names (`pt_BR.UTF-8`).

### How do I use Nythera colours with an external wallpaper app?

If another tool (such as `waypaper`, `swww`, or `hyprpaper`) draws your wallpaper, disable Nythera's wallpaper rendering and pass the image path for colour extraction:

1. Turn off **Wallpaper → General → Enabled** (`[wallpaper].enabled = false`).
2. Set **Appearance → Theme → Palette source** to **Wallpaper** (`[theme].source = "wallpaper"`).
3. Notify Nythera Shell whenever the external tool changes the wallpaper:

```sh
nythera msg wallpaper-set ~/Pictures/Wallpapers/new-wallpaper.png
```

## Troubleshooting

### Why aren't my keybinds working?

1. Ensure Nythera Shell is running (`nythera msg status`).
2. Use `nythera msg ...` IPC commands.
3. Verify your compositor bind syntax and test the command in a terminal first.

Nythera Settings does not create compositor keybinds; keybinds belong in your compositor's configuration.

### Why don't I hear notification or volume sounds?

Nythera Shell plays sounds as a PipeWire stream with `media.role=Notification`. WirePlumber stores a separate volume, mute state, and target sink for Notification-role streams (the "System Sounds" slider in `pavucontrol`). Plain `pw-play` uses the `Music` role, so it working does not rule out Notification routing issues.

1. Compare both roles:

   ```sh
   f=/usr/share/sounds/freedesktop/stereo/audio-volume-change.oga
   pw-play "$f"
   pw-play --media-role=Notification "$f"
   ```

2. Check WirePlumber's saved stream properties (`~/.local/state/wireplumber/stream-properties`) for `media.role:Notification` with `"mute":true`, near-zero volume, or a wrong `"target"`.
3. Keep `pw-top` open and run `nythera msg volume-up 5`—a `nythera-sound` node should appear on your output device.
4. Run Nythera Shell with `NYTHERA_LOG_LEVEL=debug` to inspect stream state transitions and node IDs (`wpctl inspect <id>`).

### Why is my battery widget missing?

Battery status comes from UPower. Ensure UPower is installed and running. The battery widget defaults to the system battery; middle-click the widget and select **Device** (or set `device` in TOML) to show a peripheral or secondary battery.

### Why won't an app appear in the launcher or dock?

Nythera Shell discovers applications from `.desktop` files in standard application directories (`/usr/share/applications/`, `~/.local/share/applications/`, `$HOME/.nix-profile/share/applications/`, `/etc/profiles/per-user/$USER/share/applications/`). For dock pins, match the desktop entry ID, `StartupWMClass`, display name, or full `.desktop` path.

### Why are weather or Night Light not working?

Both use **Settings → Location** (`[location]`). Enable **Auto locate** (`auto_locate = true`) or set an **Address** (`address = "..."`).

- **Weather**: also enable **Location → Weather** (`[weather].enabled = true`).
- **Night Light**: also enable **Location → Night Light** and ensure your compositor supports `wlr-gamma-control`.

### Why can't I unlock my lock screen?

Nythera Shell authenticates through PAM using the `login` service (`/etc/pam.d/login`). Ensure `/etc/pam.d/login` is valid and includes any custom PAM modules (such as fingerprint or security keys) you expect.

### Does the lock screen engage before suspend?

Yes, by default when the lock screen is enabled. Nythera Shell holds a logind sleep delay inhibitor and locks on `PrepareForSleep` before suspend or hibernate proceeds (including lid-close). Set `[lockscreen].lock_before_suspend = false` in **Settings → Lock Screen** (or TOML) to disable this. Explicit **Lock and Suspend** actions still lock first.

### Why can't NetworkManager communicate with `wpa_supplicant`?

On systems where `NetworkManager` fails to talk to `wpa_supplicant` over D-Bus, ensure D-Bus policy allows the `wheel` group to communicate with `fi.w1.wpa_supplicant1` (`/etc/dbus-1/system.d/wpa_supplicant.conf`) and that `wpa_supplicant` is started with `-u` (for example in runit's `/etc/sv/wpa_supplicant/conf`), then reload D-Bus (`sudo pkill -HUP dbus-daemon`) and restart `wpa_supplicant`.

### Why does connecting to Wi-Fi hang or fail as not authorised?

Some distributions require polkit authorisation before NetworkManager adds or activates a connection.

- **Option 1 (recommended)**: Enable Nythera Shell's built-in polkit agent by setting `[shell].polkit_agent = true` (**Settings → Security**), unless another polkit agent is already running in your session.
- **Option 2**: Add a polkit rule under `/etc/polkit-1/rules.d/` authorising `org.freedesktop.NetworkManager.*` actions for your trusted admin group (such as `wheel` or `netdev`).

### Why can't I connect to my VPN in NetworkManager?

NetworkManager defaults to storing VPN secrets "for this user only", which requires a running Secret Service (such as GNOME Keyring or KWallet). Without one, either run a Secret Service or open `nm-connection-editor`, go to **VPN → Authentication → Password**, and choose **Store the password for all users** or **Ask for this password every time**.
