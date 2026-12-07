# Window Inspector

The Window Inspector provides a live preview, metadata view, and direct window controls for the active window. Click the `active_window` bar widget to open it, and click the widget again to close it.

![Nythera Shell Window Inspector showing live preview and window controls](../../assets/images/nythera-shell-window-inspector.png)

*Example screenshot captured in an isolated Nythera Shell session.*

## Layout

Window Inspector uses the shell's attached panel styling and stays bound to the selected window while open:

- **Left column**: borderless live preview preserving the captured window's natural aspect ratio with rounded alpha clipping (no decorative backing card).
- **Right column**: application identity (resolved from desktop entries when available), window title, workspace, output, dimensions, a compact destination selector with **Move**, and technical metadata (window ID, process ID, exact position, and scrolling/tab/scratchpad/parent/region details) in smaller muted text beneath a divider. There is no Details toggle.
- **Footer**: full-width bar grouping **Focus**, **Minimise**, and **Close** on the left, and interactive state toggles (**Floating**, **Pinned**, **Fullscreen**, **Maximised**) on the right. Columns stack and footer groups wrap automatically at narrow widths.

## Live capture

- While open, the preview updates at up to 8 frames per second using a shared-memory capture buffer.
- **Pause** freezes the last captured frame; **Resume** restarts live capture; while paused, the **Refresh** icon captures a single updated frame.
- Capture stops automatically when the inspector closes, or when the window disappears or is minimised. Unsupported capture paths display an unavailable-preview state.

## Window actions and Force Quit

- **Focus**, **Close**, and eligible **Minimise** actions target the selected window.
- On Umbriel, additional controls toggle floating (when in a tiling layout), pinned, fullscreen, and maximised states, and move the window to a selected workspace or output. Unsupported actions are disabled.
- Focus-dependent controls recheck Umbriel's `focused-window` response before sending actions so another window is never silently targeted.
- **Force quit…** is a compact, confirmed secondary warning action in the right column targeting the selected window's exact identity.
