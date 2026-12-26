# Integrating Noctalia upstream into Nythera

Use this procedure for deliberate upstream updates. **Integration success means retaining Nythera's intended behaviour while adopting compatible upstream improvements, not retaining every old implementation.** Git's lack of text conflicts does not prove compatibility.

See [NYTHERA-CUSTOMISATIONS.md](NYTHERA-CUSTOMISATIONS.md), [../ARCHITECTURE.md](../ARCHITECTURE.md), [../REBRAND.md](../REBRAND.md) and [../CONTRIBUTING.md](../CONTRIBUTING.md). Read only relevant sections after initial orientation.

## Ground rules

- Work from a clean, accounted-for repository state. Never reset, discard, overwrite or stash another person's work without explicit approval.
- Never merge directly into `main` or replace the active development checkout during evaluation. Use a temporary `integration/noctalia-<version-or-date>` branch from `dev`; use a separate worktree when this protects the running build.
- Do not trigger shell restart, install packages, edit live configuration or use force-push without explicit permission.
- Do not assume an `upstream` Git remote exists locally; inspect `git remote -v`. Expected official source: `https://github.com/noctalia-dev/noctalia.git`. Establish/confirm the correct tracking branch before fetching or integrating.
- Keep external service identities, plugin compatibility, license/attribution and Nythera-owned rebranding boundaries from `REBRAND.md`.
- Use the last accepted upstream target as the comparison baseline. Track merged ancestry separately from changes adopted, intentionally excluded or deferred. Record partial imports and preserve the reasons for exclusions.

## Phase 1 — Read-only discovery

1. Record local branch, status, remotes and relevant upstream refs. Confirm the last accepted target against the integration record and current Git ancestry. Check the merge base against the freshly fetched official upstream ref and investigate disagreements before continuing.
2. Freeze the chosen upstream target SHA as `NEW`. Set `OLD` to the verified accepted comparison baseline and carry forward deferred items. Collect bounded summaries first: `git log --oneline OLD..NEW`, `git diff --stat OLD NEW`, and `git diff --name-status OLD NEW`. Expand only as needed.
3. Classify changes by subsystem and risk: ordinary additions/fixes; feature overlap; renamed/deleted symbols; API, event, state, config, compositor, rendering and surface lifecycle changes.
4. Map changed upstream interfaces to **Nythera callers, overrides and dependent files**, including locally customised files unchanged upstream. Use the customisation register and inspect relevant source to avoid semantic conflicts that Git cannot detect.
5. Present a short integration scope: target, baseline confidence, impacted behaviour, known risks, intended merge method, and any unresolved design decisions.

## Phase 2 — Controlled integration

1. Create a branch/worktree isolated from `dev`. Preserve the starting commit.
2. Where the repositories share suitable history, prefer a normal merge from the selected upstream ref so Git retains ancestry. If a full merge is unsuitable, explain the reason and selectively migrate interdependent changes together. Do not mechanically cherry-pick dependent refactors one commit at a time.
3. For each impacted subsystem, choose explicitly:
   - **Compatible** — accept upstream behaviour.
   - **Custom overlap** — integrate upstream and restore Nythera's behavioural contract.
   - **Architecture replacement** — port Nythera features onto the new upstream service/interface; retire obsolete implementations.
   - **Intentional exclusion** — retain Nythera's design with documented rationale and associated upstream changes.
   - **Uncertain/blocked** — investigate or report as unresolved, never silently skip.
4. Examine upstream deletions, config migrations, renamed contracts and indirect callers, even when Git reports a clean merge.
5. Keep changes scoped. Do not rename genuine upstream endpoints or Umbriel-owned interfaces merely because they contain `noctalia`.

## Phase 3 — Verify and record

1. Run an incremental `just build` and directly affected tests. Broaden testing for shared primitives or cross-cutting changes; avoid full suites for isolated changes without justification.
2. Where available and authorised, check real shell behaviour for affected layouts, scaling, plugins, input and animations. Compilation alone does not verify appearance or functionality; record untested visual/compositor cases honestly.
3. Review the changed-file list and `git diff --check`, compare affected behaviour with the register, and ensure every material upstream change is integrated, adapted, excluded or explicitly deferred.
4. Write a concise integration report in the PR body or `docs/upstream-integrations/<target>.md` (only when useful) containing:
   - Previous upstream comparison baseline SHA, target upstream SHA and any previously deferred items.
   - Integration branch and method (merge or selective migration).
   - Affected subsystems and Nythera contract adaptations.
   - Included, intentionally excluded, blocked and deferred items, with upstream references.
   - Build/test/manual checks actually performed and remaining uncertainty.
   - Whether the target was **merged and accounted for**, **partially imported**, or **not integrated**. A full Git merge can still have documented Nythera-specific exclusions; it does not guarantee every upstream feature is enabled.
5. After maintainer review and publication authorisation, merge the integration into `dev` through the normal review workflow. Leave application `main` untouched.

## Baseline tracking

- **Original fork divergence:** `03b9e9a0649c90485c16a6dc2a67db7105cf4d72`.

- **First controlled integration:** Shell merge `586c8dd2a` records upstream target `2ddbb8b640534d74821305731b39848ed922d26f`.

- **Latest accepted baseline:** `16e4fbe501dfc93813905a981a6b9e8724870577`, recorded by Shell merge `dab7b684c`. The shared glyph-picker fix is in NytheraLib commit `95577684857c34d7395673490ef0e7459a648606`. The 11 December evidence run used this baseline.

- **Selective partial imports (baseline unchanged):** The following individual Noctalia upstream change sets from the 2026-12-25 Stage 2 monitoring report (`4990542c2812b4edc6da6148cc95446eeb444096`) and the related cache-helper consolidation were selectively adapted on `dev` without advancing the overall upstream baseline:
  - **08** (`1ccc641158e5`): Refresh analogue desktop clock hand and hub colours on `paletteChanged()`.
  - **09** (`1c560d1e325d`): Resolve the current effective wallpaper path for the output inside the first configure callback instead of capturing an earlier path in `Wallpaper::createInstance`.
  - **10** (`184d2a156e1c`): Guard `Bar::reload()` against null `m_config`.
  - **12** (`63988d77e713`): Exclude reserved blocks from Shell disk usage percentage calculations (`df` semantics).
  - **14** (`8c11839ba377`): Fall back to `scrollmsg` for `m_msgCommand` and fall through when compositor logout dispatch fails in `requestSessionExit()`, preserving Sway/i3 precedence.
  - **16** (`4c0efff165a5`): Retry keyboard LED sysfs discovery on a 5 s monotonic interval when no LEDs are cached.
  - **19** (`6025fe656ae5`): Move location transport cache into `FileUtils::applicationCacheDir(kShellApplicationPathScope, true) / "location"`.
  - **26** (`eb26a8620ca4`, NytheraLib): Mirror `Segmented` outer-corner radii for RTL layouts and refresh on layout-direction changes while preserving Nythera selection styling and keyboard behaviour.
  - **27** (`e72ec4ffa8ca`): Remove invalid `"ui.background" = "none"` from `assets/templates/helix/helix.toml`.
  - **28** (`2be6fa3ff3ad`): Use exactly representable dyadic float literals in `tests/config_schema_roundtrip_test.cpp` (plugin file-cache test already isolated `HOME`).
  - **32** (`3de8094d7c4f`): Clip graphic `BatteryWidget` fill to the body shape via `m_fillClip`, square inner terminal nub corners, and light the nub at 100% charge.
  - **38** (`bfa487e69ada`): Format calendar reminder lead times through `formatDuration` (`calendar-reminder-in-duration` in `assets/translations/en.json`), keeping due-now wording and scheduling intact.
  - **39** (`eaef23adfb2a`): Size `control_center::makeRowActionButton` to a square `Style::controlHeightSm * scale` slot and centre Bluetooth scanning and connecting spinners within matching fixed-size slots.
  - **40** (`40243c90be04`): Propagate `output.configuredScaleNumerator` through `BrightnessDisplay::scaleNumerator` so `MonitorTab` reports accurate scale on rotated outputs.
  - **54** (`a7117a5f4906`): Move MPRIS artwork, weather transport/state caches, and notification icon caches to per-user cache dirs (rejecting relative env values with no `/tmp` fallback). Follow-up consolidated `shellPerUserCacheDir()` into NytheraLib's `FileUtils::cacheDir(bool requireAbsolute)`, `applicationCacheDir(scope, bool requireAbsolute)`, and `sharedCacheDir(bool requireAbsolute)`, and updated Shell callers (`weather_service`, `mpris_art`, `notifications_tab`, `notification_toast`, `location_service`) and `shell_cache_dir_test` to use the shared resolver.
  - **58** (`193d8644a0b0`): Fall back to `CompositorPlatform::closeToplevelInfo` with exact window identity when closing switcher windows without a wlr handle.
  - **60** (`262048187914`): Track monotonic `BarInstance::instanceId` values so `m_workspacePeekHideTimer` skips destroyed or recreated bar instances and stop peek timers in `Bar::closeAllInstances()`.
  - **69** (`54fe4b43c1df`, NytheraLib): Remove cross-dispatch 100 ms `FileWatcher` drop so consecutive changes across separate dispatches fire while keeping per-dispatch coalescing and safe unwatch inside callbacks.
  - **74** (`a20b4c797e3c`): Add missing btop `followed_bg`, `followed_fg`, `proc_follow_bg`, `proc_pause_bg`, `proc_banner_bg`, and `proc_banner_fg` theme entries using existing palette roles.
  - **75** (`2ceac56ddfa5`, `71d8fa4c04d8`): Guard `ScreenshotRegionOverlay` against re-entrant presses during deferred selection completion and stale completions across surface recreation (`RegionSelectionDragState` with generation token), and unify `ScreenshotService` entry/freeze/IPC busy guards (`scheduleFreezeCapture()`, `captureBusy()`, `screenshotIpcBusyError()`).
  - **76** (`991d07a53522`, NytheraLib): Unset full-buffer `wp_viewport` source rectangles in `Surface::applyViewportSource` and pass `commit = false` from `TooltipManager::syncAnchor`.
  - **77** (`5f21f1c7e4a0`): Always pass font-derived row height to `m_listGrid->setCellHeight(...)` in `ClipboardPanel::doLayout`.
  - **83** (`1de664eb09ee`): Prioritise exact ID, exact name, and exact reverse-DNS app suffix before token fallback in `AudioTab::matchDesktopEntryByTerm`.
  - **87** (`e349be694ce7`): Avoid touching an existing `kitty.conf` in `assets/templates/kitty/apply.sh` (adapted test to `themes/nythera.conf`).
  - **89** (`d6293993094f`, NytheraLib + Shell): Distinguish inaccessible symlink lookup failures (`!status_known`) from dangling links in `config_merge.cpp` and record `firstError` so the last good config is preserved; added regression tests in Lib and Shell.
  - **90** (`55820981800a`): Unescape and enforce executable regular-file `TryExec` checks in `src/system/desktop_entry.cpp`.
  - **92** (`1087960d61e1`): Propagate `PowerSupply` through `UPowerState`, `batteryStatePlugged`, `batteryGlyphName`, `BatteryHookState`, `BatteryWidget`, `BatteryWarningMonitor`, and `PowerTab` so `FullyCharged` on non-system peripherals reports unknown plugged state.
  - **97** (`98966b3fbdb0`): Recover omitted CalDAV `calendar-data` in batched `calendar-multiget` requests, distinguishing unresolved omissions from empty/deleted resources and failing refreshes to preserve cached events.

- **Reconciled `Maintainer input: NONE` batch (52 sets, baseline unchanged):**
  - **Implemented (Shell):**
    - **02**: Shrink dock input region to non-hovered dock geometry (`pointerInside` tracking with immediate `wl_surface_commit`).
    - **11**: Refresh Hyprland monitors on `moveworkspacev2` and before clearing urgent state on monitor focus change.
    - **15**: Guard `PanelManager::closePanel()` motion with `MotionService::instance().enabled()` and update `panel.h` comment.
    - **29**: Selectively merged 387 non-English translation entries present in `assets/translations/en.json` across 11 files (skipped Lib keys, unported/removed keys, ambiguous hunks, and `Noctalia`-branded additions).
    - **33**: Unified built-in and community template cards into `TemplateTile` (`settings_content.cpp`, `template_store_content.{h,cpp}`, `meson.build`) adapted to Nythera theme/role-alpha conventions.
    - **34**: Updated Hyprland Workspace Rules doc link.
    - **36**: Removed avatar shadow helpers on `HomeTab` and switched to 4-stop horizontal `ImageScrim`.
    - **37 (Shell)**: Relaxed `PanelManager` focus grab when `LayerShellKeyboard::OnDemand`.
    - **41**: Removed dead focus/key handler from `ScreenshotRegionOverlay`.
    - **42**: Added `WorkspaceWindow::tabIndex` / `WorkspaceWindowAssignment::tabIndex` propagation from Umbriel and tie-breaking in taskbar and window switcher.
    - **44**: Added output-name filtering to `KwinActiveWindow` wired via `CompositorPlatform`.
    - **46**: Added `while-playing` media title scroll mode (`media_widget.{h,cpp}`, definition, `en.json`, docs).
    - **47 (docs)**: Documented empty-body POST behaviour in `docs/user/plugins/development/runtime-api.md`.
    - **49**: Added Qalculate 5.10.0 `init_randstate()` guard in `math_provider.cpp` and test coverage.
    - **50**: Published focused output connector from main thread into `ScriptApiContext`, used `beginCallback()` for host-originated plugin callbacks, and propagated `focusedOutputName` in IPC dispatch.
    - **51**: Adapted custom-command launch wrapping (`wrapCommand`) in `desktop_entry_launch.{h,cpp}` using local `tokenize()` and `StringUtils::shellQuote` (left `terminal_launch.cpp` untouched).
    - **53**: Documented `nythera.runAsync(cmdOrArgv, cb, timeoutMs)` in `runtime-api.md`.
    - **56**: Added rate-limited `FingerprintAuthenticator::retryOnActivity()` for thermal disconnects on lock screen input/wake, docs, and integration tests.
    - **64 (Shell)**: Owned `const std::string lang` copy in `plugin_i18n.cpp`.
    - **73**: Changed `Workspace::index` to `std::optional<std::uint32_t>` and updated backends, services, widgets, docs, and tests.
    - **82 (Shell)**: Buffer-pixel snapping via `snapToBufferPixel`/`floorToBufferPixel`/`ceilToBufferPixel` in `bar.cpp` and `osd_overlay.cpp`.
    - **84**: Added `warp-taskbar` `UnknownMethod` fallback (`activateWarpWindow`) in `TrayService` and updated tray docs.
    - **85**: Off-main-loop screenshot delivery worker (`DeliveryProgress` adapted to `copiedToClipboard`/`clipboardError` + `notifySaved(*savedPath)`) and concurrent `CaptureBatch` preserving `captureBusy()`/`ipcBusyError()`.
    - **86**: Added `TextInputClient` IME support to `AnnotationOverlay` and optional UTF-8 byte-offset caret measurement in `annotation_raster.{h,cpp}`.
    - **91**: Added `CompositorPlatform::outputPowerStates()` and lock-screen powered-off readiness tracking + docs.
    - **93**: Added `takeReplyFd()` ownership helper in `pam_helper_main.cpp`.
    - **94 (Shell)**: Deferred tray activation-token forwarding (`ProvideXdgActivationToken` before `Activate`/`Event("clicked")`) across `compositor_platform`, `tray_service` (preserving Set 84 `activateWarpWindow` fallback), `tray_menu`, `tray_widget`, `application_services`, and `tests/tray_activation_token_integration_test.cpp`.
    - **96**: Tracked `communityCacheStates` in `TemplateApplyService` and unified `outstanding` download counter in `CommunityTemplateService`.
    - **98**: Guarded `m_backdrop.onThemeChanged()` during transitions unless overview is open; removed redundant `requestFrame()`.
    - **99**: Added route-change debounced `auto_locate` refresh in `LocationService` (preserving `FileUtils::applicationCacheDir` and `ScopedTestEnv`), using `HttpRequest::freshConnection`.
  - **Implemented in NytheraLib (installed into `/home/kangy/.local/opt/nythera-lib-clang`; rebuilt and verified across Shell, Files, and Resonance):**
    - **03**: `TextSelectionLayout`, `SelectableLabel`, `ui::selectableLabel`, and `selectable_label_test`.
    - **37 (Lib)**: `MotionService::resumed()` and `Spinner` resume listener.
    - **47 (Lib)**: `applyMethodAndBody()` ensuring zero-length POST bodies in `HttpClient` + `http_client_test`.
    - **61**: Removed bufferless `wl_surface_commit` from `TextInputService`.
    - **62**: Cancellation-safe `AnimationManager::tick()` and `Surface` queues (preserving `AnimationManager` tick deduplication).
    - **63**: Generation-guarded `ContextMenuPopup` and unified `PopupSurface::initializePopup`.
    - **64 (Lib)**: Mutex-protected `i18n::Service::language()` returning `std::string`.
    - **65**: `AsyncTextureCache` reload serial & persistent `ReadySubscription` and `Image` reload updates.
    - **66**: `ThumbnailService` `sourceStillCurrent` guards and requeue on `PrivateWebP` cache-hit/encode paths.
    - **67**: Separate touch coordinates and compose cancel handling in `WaylandSeat`, `InputDispatcher`, `Input`, and `key_chord`.
    - **68**: Dual-width `VirtualListView` height cache, press cancel on recycle/unbind, and `setOnClick` activation (preserving `VirtualListInputAdapter`).
    - **70**: Removed stale `m_lastToplevelWidth`/`m_lastToplevelHeight` overrides in `ToplevelSurface`.
    - **78**: Deferred `SharedTextureCache` eviction of resident shared-context textures until `dispatch()`.
    - **80**: `PangoCaretMap` linear caret/edge lookup and `splitLongWords` in `CairoTextRenderer` + tests.
    - **82 (Lib)**: `render_math.h` (`floorToBufferPixel`/`ceilToBufferPixel`) and buffer-pixel snapping in `Flex` and `Separator` (preserving max-clamped growth redistribution).
    - **94 (Lib)**: Two-argument `WaylandConnection::requestActivationToken(wl_surface*, std::uint32_t serial)`.
  - **Already present (5):**
    - **06**: Mango docs intentionally keep `layer_shadows=1`.
    - **20**: Umbriel output transfer and plugin example already present.
    - **21**: `Select` / `SelectDropdownPopup` / `SelectPopupContext` `inputSerial` already present in `nythera-lib`.
    - **25**: Umbriel switcher `follows_focus` already present.
    - **31**: `ToplevelSurface` suspended state already present.
  - **Not applicable / skipped (6):**
    - **01**: Upstream merge commits.
    - **07**: Upstream copyright update; `000019` protocol absent.
    - **13**: Nix-only packaging changes.
    - **30**: Upstream version / openSUSE Leap 16.1 changes.
    - **71**: Comments-only upstream toolkit cleanup.
    - **72**: Discord → GitHub link changes.

- **Reconciled maintainer-approved batch (20 sets, baseline unchanged):**
  - **Implemented (16):**
    - **17** (Shell): Skip redundant template hooks when generated outputs are unchanged; preserve forced reapply, first enable/re-enable, and hooks with no output files.
    - **18** (NytheraLib): Opt-in Super chord recording/parsing in `key_chord`; default restriction preserved in Shell, Files, and Resonance.
    - **22** (NytheraLib + Shell): Keyboard-vs-pointer modality and independent selection/focus/hover state across shared controls and Shell consumers (taskbar, clipboard, control centre, launcher, session, plugins, settings, switcher, wallpaper).
    - **23** (Shell): Optional Umbriel per-window icons (`umbriel-toplevel-icon-v1.xml`, `[shell].app_icon_source`, default `"desktop"`) across Dock, Taskbar, and Window Switcher, preserving custom icon overrides.
    - **24** (NytheraLib + Shell docs): Use `tertiary_container`/`on_tertiary_container` for wallpaper-generated hover colours; fixed palettes and unrelated hover styling preserved.
    - **35** (NytheraLib + Shell): Black shadow role, `scrim` for dimmed backdrops and Umbriel overview tint, and desktop-widget text shadows (omitted on painted widget backgrounds).
    - **43** (NytheraLib + Shell): Declarative plugin capabilities — creation-only `selectAll` for inputs, optional image tint, and glyph/image node content for buttons and segmented controls (plugin API 61/62/63).
    - **48** (Shell): Favourites as bookmarks, separate **Remember theme** per-wallpaper preset, active wallpaper overrides global defaults, and Settings **Edit** / **Use global** notice (`themeConfig()` returns `m_activeTheme`, no Lib changes required).
    - **52** (Shell): Screenshot notification inline preview thumbnail with **Annotate** and **Delete** (moves saved file to Wastebin without touching clipboard), retaining **Open** and **Show in Folder** and Nythera notification styling.
    - **55** (Shell): Optional PipeWire grouping of playback streams belonging to one attributable application onto a dedicated virtual audio sink; ordinary stream controls preserved when disabled or ambiguous.
    - **59** (Shell): Optional `startmenu` launcher layout (category sidebar, list/grid views, profile/settings/power footer), retaining `full` as default.
    - **79** (NytheraLib + Shell): Adopted upstream custom Material colour engine (`src/theme/material/`) with the corrected `std::abs(double)` implementation from comparison C (5,880/5,880 exact parity vs previous vendored MCU with `std::abs(double)` fix; see `../upstream-monitoring/comparisons/set79-material/`). Removed vendored `third_party/material_color_utilities/` and adapted Shell's `template_engine.cpp`, preserving existing theme roles, hover/shadow decisions, and matugen seed extraction.
    - **81** (NytheraLib + Shell): Multilingual launcher alias ranking preferring active/default/English fallback locale over unrelated-language aliases, preserving existing fuzzy matcher.
    - **88** (NytheraLib): Adopted upstream device-pixel shape coverage antialiasing (`sdf_coverage_glsl.h`, `snapSpanToBufferPixels`, `isUnitAxisAligned`, viewport-aware `rect_program`, `image_program`, `spinner_program`, and `ring_program`), preserving Nythera's `u_haze` (`nebula_glsl.h`), `alignImageDrawToBufferPixels`, and accepted control styling. Comparison gallery retained at `../upstream-monitoring/comparisons/set88-coverage/`.
    - **95** (Shell): Optional final Umbriel native screen-capture protocol (`umbriel-screen-capture-v1.xml`, `[shell.screenshot].use_native_capture`), falling back to screencopy when disabled or unavailable without retrying a rejected grab.
    - **100** (Shell): Optional `welcome` (Welcome Back) widget for desktop and lockscreen, not added automatically to existing configurations.
  - **Excluded (4):**
    - **04**: Retained Nythera CI configuration.
    - **05**: Retained Nythera commit authorship policy.
    - **45**: Retained Nythera default notification layer.
    - **57**: Retained Nythera development warning policy.

After each accepted integration, record the upstream target, ancestry, method and dispositions. Future reviews must carry deferred items forward even when the target is already an ancestor. Scheduled evidence collection does not advance the accepted baseline.

## Completion criteria

An integration is not complete merely because Git merged cleanly or the binary builds. Relevant upstream changes must be accounted for; Nythera behaviour must be preserved or deliberately changed with approval; and unresolved compatibility work must be visible as blocked/deferred rather than marked done.
