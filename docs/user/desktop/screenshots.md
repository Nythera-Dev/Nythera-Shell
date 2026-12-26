# Screenshots and Screen Recording

`[shell.screenshot]` defines the output policy shared by screenshot capture and the annotation editor, while `[shell.screenshot.recorder]` configures the native screen recorder and replay buffer.

```toml
# Save screenshots as WebP and open the annotation editor first
[shell.screenshot]
format   = "webp"
annotate = true
```

**Settings → Screenshot** organises screenshot settings into **Capture**, **Annotation**, and **Output**, alongside the **Screen Recorder** section.

## Saving and copying screenshots

| Key                  | Default | Description                                                                                         |
| -------------------- | ------- | --------------------------------------------------------------------------------------------------- |
| `save_to_file`       | `true`  | Write captures to `directory`.                                                                      |
| `directory`          | `""`    | Output folder. Empty uses `XDG_PICTURES_DIR` (or `user-dirs.dirs`), then `~/Pictures`. Accepts `~`. |
| `filename_pattern`   | `""`    | `strftime` pattern without extension. Empty uses `screenshot_%Y%m%d_%H%M%S`.                        |
| `append_mode_suffix` | `true`  | Append `-region`, `-annotated`, `-window`, or `-desktop` to the file name.                          |
| `format`             | `"png"` | Saved file format: `png`, `jpeg`, `webp`, or `jxl`.                                                 |
| `quality`            | `90`    | Quality (`1`–`100`) for `jpeg`, `webp`, and `jxl` (`100` is lossless for WebP/JXL).                 |
| `copy_to_clipboard`  | `true`  | Also copy the PNG image to the clipboard (requires clipboard history enabled).                      |
| `pipe_to_command`    | `false` | Pipe the PNG image to `pipe_command` on stdin.                                                      |
| `pipe_command`       | `""`    | Command run via `/bin/sh -lc` (for example `swappy -f -` or `satty -f -`).                          |

- At least one of `save_to_file`, `copy_to_clipboard`, or `pipe_to_command` must be enabled unless capturing into the annotation editor.
- `format` affects only the saved file; clipboard and piped outputs always receive PNG.
- While `pipe_command` runs, `NYTHERA_SCREENSHOT_PATH` holds the generated file path (for example `satty -f - -o "$NYTHERA_SCREENSHOT_PATH"`).

## Region selection

| Key                      | Default  | Description                                                                                                                                                                        |
| ------------------------ | -------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `freeze_screen`          | `true`   | Freeze the desktop before region selection.                                                                                                                                        |
| `confirm_region`         | `false`  | Confirm region captures with `Enter` or `Space`.                                                                                                                                   |
| `remember_last_region`   | `false`  | Pre-select the last region, including after a cancel.                                                                                                                              |
| `region_modifier`        | `"none"` | Modifier held to move (`left-drag`) or resize (`right-drag`) a region: `none`, `super`, `ctrl`, `alt`, `shift`, or `space`.                                                        |
| `region_border_width`    | `2.0`    | Border width around the selection.                                                                                                                                                 |
| `region_dim_opacity`     | `0.65`   | Opacity of the dimmed area outside the region (`0.0`–`1.0`).                                                                                                                       |
| `show_region_hint`       | `true`   | Show the keybind hint overlay.                                                                                                                                                     |
| `show_region_dimensions` | `true`   | Show a size tooltip while moving or resizing.                                                                                                                                      |
| `show_cursor`            | `false`  | Initial **Include Mouse Pointer** state.                                                                                                                                           |
| `use_native_capture`     | `true`   | Use the compositor's native screen-capture protocol (such as Umbriel's `umbriel_screen_capture_manager_v1`) when available; falls back to screencopy when disabled or unavailable. |

## Annotation editor

| Key                          | Default | Description                                                                         |
| ---------------------------- | ------- | ----------------------------------------------------------------------------------- |
| `annotate`                   | `false` | Open every capture in the annotation editor before saving or copying.               |
| `skip_annotate_on_copy_save` | `false` | With `annotate = true`, copy/save keybinds in the region overlay bypass the editor. |

In the editor, **Enter** or **Done** applies the configured output policy, **Copy** and **Save** apply their own action once and close the editor, **Ctrl+R** captures a new region, **Ctrl+W** captures the previously focused window, and **Backdrop** wraps the capture on a padded gradient backdrop. You can also open an image from disk with `nythera msg annotate <path>`.

Saved screenshot notifications include an inline preview thumbnail along with **Open**, **Show in Folder**, **Annotate**, and **Delete** (moves the saved file to the Wastebin without altering the clipboard).

## Native screen recording and replay

Nythera Shell owns `ScreenRecorderService`, so IPC commands and Control Centre shortcuts work even without a bar widget placed.

### Dependencies

Install `gpu-screen-recorder` on `PATH` or the `com.dec05eba.gpu_screen_recorder` Flatpak. Portal capture uses the desktop session's ScreenCast portal, and region mode requires `slurp`.

### Configuration (`[shell.screenshot.recorder]`)

Open **Settings → Screenshot → Screen Recorder** to configure recording and replay:

| Key                       | Default                     | Description                                                     |
| ------------------------- | --------------------------- | --------------------------------------------------------------- |
| `video_source`            | `"portal"`                  | Capture source: `portal`, `focused`, or `region`.               |
| `region_indicator`        | `true`                      | Show a click-through border around an active region recording.  |
| `directory`               | `"~/Videos/Recordings"`     | Output directory for recordings and replays.                    |
| `filename_pattern`        | `"recording_%Y%m%d_%H%M%S"` | `strftime` filename pattern for recordings.                     |
| `frame_rate`              | `60`                        | Target frame rate.                                              |
| `frame_rate_mode`         | `"vfr"`                     | `vfr` (variable) or `cfr` (constant).                           |
| `video_codec`             | `"h264"`                    | `h264`, `hevc`, `av1`, `vp8`, or `vp9`.                         |
| `video_encoder`           | `"gpu"`                     | `gpu` or `cpu`.                                                 |
| `video_bitrate_mode`      | `"qp"`                      | `qp`, `vbr`, or `cbr`.                                          |
| `video_qp`                | `25`                        | Quantisation parameter when `video_bitrate_mode = "qp"`.        |
| `video_quality`           | `"very_high"`               | `medium`, `high`, `very_high`, or `ultra`.                      |
| `resolution`              | `"original"`                | Output resolution (`"original"` or explicit size).              |
| `audio_source`            | `"default_output"`          | `default_output`, `default_input`, `both`, `custom`, or `none`. |
| `audio_codec`             | `"opus"`                    | `opus`, `aac`, or `flac`.                                       |
| `show_cursor`             | `true`                      | Include the mouse pointer in recordings.                        |
| `color_range`             | `"limited"`                 | `limited` or `full`.                                            |
| `copy_to_clipboard`       | `false`                     | Copy the saved file URI to the clipboard.                       |
| `post_save_script`        | `""`                        | Optional script executed after saving a recording or replay.    |
| `replay_enabled`          | `false`                     | Enable replay buffer controls.                                  |
| `replay_duration`         | `30`                        | Replay buffer length in seconds.                                |
| `replay_filename_pattern` | `"replay_%Y%m%d_%H%M%S"`    | `strftime` filename pattern for saved replays.                  |
| `replay_storage`          | `"ram"`                     | Replay buffer storage: `ram` or `disk`.                         |
| `restore_portal`          | `false`                     | Attempt to restore the previous ScreenCast portal session.      |

The Screen Recorder quick panel uses `[shell.panel].screen_recorder_placement` (`"floating"` by default, or `"attached"`), configured in **Settings → Screenshot → Screen Recorder**. A saved recording notification offers **Open** and **Show in Folder**.

For the `screen_recorder` bar widget, Control Centre shortcut actions, and `nythera msg screen-recorder-*` IPC commands, see [Screen Recorder widget and IPC](../bar/widgets/screen-recorder.md).
