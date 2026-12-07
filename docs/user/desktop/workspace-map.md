# Workspace Map

The Workspace Map provides a monitor-aware schematic and live-preview overview of workspaces and windows on an output. Right-click the `workspaces` bar widget to open it; left-click workspace switching on the widget remains unchanged.

![Nythera Shell Workspace Map showing live window previews](../../assets/images/nythera-shell-workspace-map.png)

*Example screenshot captured in an isolated Nythera Shell session.*

## Interactions

- **Focus window**: click any window rectangle to focus that exact window.
- **Close window**: click a window's top-right close cross to request closing that window without focusing it.
- **Pan**: click and drag any blank area or window tile in either direction to pan; dragging does not activate a window or close control.
- **Dismiss**: press `Escape`, click outside the compact panel, or click the close button.
- **Expand to native window**: click the outward-arrows **Expand** icon to open the same map in a normal desktop window managed by the compositor (drag the header to move, corner grip to resize).

## Live window previews

Workspace Map reuses [Window Inspector](window-inspector.md) capture for low-rate live window previews:

- Snapshots fill each window rectangle at its original aspect ratio, with app identification and close controls overlaid.
- An initial serial sweep fills visible tiles (up to 320×200 pixels each), then updates share one capture slot at up to 4 captures per second across the map within an 8 MiB per-map cache budget.
- Use the **Pause / Play** button to stop or resume live updates (pausing still captures visible tiles that do not yet have a snapshot).
- Capturing pauses automatically while dragging and when the compositor reports the window suspended, and cancels when the map closes.
- Compositors without window-geometry reporting display an empty state.

## Work-area boundaries and layout

On Umbriel, workspace boundaries use the compositor's usable work area (excluding reserved bars while keeping tiling gaps visible). Other compositors fall back to the full output when work-area metadata is unavailable. Scrolling columns beyond the boundary remain visible, and wholly off-screen windows are dimmed. The focused window is highlighted with an accent fill and border.

## Placement and saved size

By default, Workspace Map opens as an attached panel following its bar's layer and attached styling:

| Key | Default | Description |
| --- | --- | --- |
| `[shell.panel].workspace_map_placement` | `"attached"` | `attached` or `floating` (**Settings → Panels → Effects**). |
| `[shell.panel].workspace_map_position` | `"auto"` | Panel alignment position (**Settings → Panels → Effects**). |
| `[shell.panel].open_near_click_workspace_map` | `false` | Open near the clicked `workspaces` widget. |

Compact panel dimensions are saved per output connector in `~/.local/state/nythera/shell/state.toml` under `[workspace_map]`; expanded window dimensions are saved separately under `[workspace_map_expanded]`. Drag the corner grip to resize the panel and reveal more or less of the fixed-scale map.
