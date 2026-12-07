# Screen Recorder Widget and IPC

The native `screen_recorder` bar widget (`src/shell/bar/widgets/screen_recorder_widget.cpp`) and `screen-recorder-*` IPC commands control Nythera Shell's built-in `ScreenRecorderService`.

![Nythera Shell Screen Recorder quick panel](../../../assets/images/nythera-shell-screen-recorder.png)

*Example screenshot captured in an isolated Nythera Shell session.*

For backend dependencies (`gpu-screen-recorder`, `slurp`, ScreenCast portal) and `[shell.screenshot.recorder]` settings, see [Screenshots and screen recording](../../desktop/screenshots.md#native-screen-recording-and-replay).

## Bar widget

Add `"screen_recorder"` to any bar lane (`start`, `center`, or `end`) in `~/.config/nythera/shell/config.toml` or via **Settings → Bar**:

```toml
[bar.main]
end = ["screen_recorder", "notifications", "control-center"]
```

| Interaction | Action |
| --- | --- |
| **Left click** | Start or stop recording |
| **Right click** | Open the Screen Recorder quick panel |
| **Control Centre shortcut** | Left click starts/stops capture; right click toggles the replay buffer |

While recording, the bar widget displays elapsed time and a pulsing recording dot. The quick panel exposes capture source, frame rate, audio source, cursor, and replay controls, plus a button that opens **Settings → Screenshot → Screen Recorder** directly.

To bind replay actions to bar gestures on the widget, edit its **Actions** in Settings and select a `screen-recorder-replay-*` command.

### Widget options (`[shell.screenshot.recorder]`)

| Key | Default | Description |
| --- | --- | --- |
| `hide_inactive` | `false` | Hide the bar widget when idle and not replaying. |
| `glyph_unavailable` | `"video-off"` | Icon shown when `gpu-screen-recorder` is unavailable. |
| `glyph_idle` | `"video"` | Icon shown when idle. |
| `glyph_pending` | `"video"` | Icon shown while starting capture. |
| `glyph_recording` | `"video"` | Icon shown while recording. |
| `glyph_replaying` | `"repeat"` | Icon shown while the replay buffer is active. |

## IPC commands

Because `ScreenRecorderService` runs inside the Shell session, all IPC commands work even when no `screen_recorder` bar widget is placed:

| Command | Effect |
| --- | --- |
| `nythera msg screen-recorder-start [source]` | Start recording |
| `nythera msg screen-recorder-stop` | Stop recording |
| `nythera msg screen-recorder-toggle [source]` | Toggle recording |
| `nythera msg screen-recorder-replay-start [source]` | Start the replay buffer |
| `nythera msg screen-recorder-replay-stop` | Stop the replay buffer |
| `nythera msg screen-recorder-replay-toggle [source]` | Toggle the replay buffer |
| `nythera msg screen-recorder-replay-save` | Save a replay |
| `nythera msg screen-recorder-save-replay` | Alias for `screen-recorder-replay-save` |

Optional `[source]` accepts `focused`, `portal`, or `region` to override the configured `video_source` for that call.
