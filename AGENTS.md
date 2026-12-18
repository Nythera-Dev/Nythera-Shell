# Nythera Shell Agent Instructions

## Shared Nythera rules

Before editing, check `git status --short` and inspect the owning code and relevant decisions. Keep changes within scope. Use the [project index](../nythera-knowledge-base/shell/README.md) for architecture and decisions. Read the applicable [engineering standards](../nythera-knowledge-base/shared/engineering.md) and [development workflow](../nythera-knowledge-base/shared/development-workflow.md) in the sibling checkout, or use the [Nythera Knowledge Base](https://github.com/Nythera-Dev/NytheraKnowledgeBase). If a shared runbook is unavailable, the safeguards here still apply. Obtain the runbook before executing a shared procedure that needs it.

- Use `dev` for development. Protect uncommitted work and keep application `main` untouched. Host changes, live configuration or state changes, privileged or shared-prefix installs, launches or restarts, commits, pushes and releases require explicit authorisation. Keep implementation validation off `testing` and AUR.
- Use the existing `build-debug/` (`debugoptimized`) and incremental `just build`. Reserve clean, rebuild, ASan, release builds and full lint or test runs for work that warrants them. Use focused tests and finish with `git diff --check` and a review of the actual diff. After implementation acceptance and before committing, run `just validate-changes`, review its in-place fixes and resolve remaining diagnostics. Use the shared validation skill when available.
- When adding, changing or retiring tests, follow the shared testing standard in `../nythera-knowledge-base/shared/testing.md`. Identify the regression at risk, inspect existing coverage and verify the selected tests actually exercise it. Reuse sufficient coverage and keep assertions tied to established behaviour.
- Use disposable fixtures for filesystem and service tests. Before constructing services or filesystem helpers, isolate `HOME`, `NYTHERA_{CONFIG,STATE,DATA}_HOME` and `XDG_{CONFIG,STATE,DATA,CACHE}_HOME`, set `GIO_USE_VFS=local` and disable or privately isolate `DBUS_SESSION_BUS_ADDRESS`. Keep tests off live data and the live session bus. Stop and report any isolation gap or unintended user-data change. Clean up temporary artefacts by exact owned path, including after failures.
- Preserve compatibility with running applications and helpers during coordinated changes. Agree a safe transition before making an incompatible runtime change. Visual and manual acceptance is maintainer-only.
- Maintain owning user documentation when the feature or change is complete and accepted and affects user-facing behaviour. Only the explicit **Publish NytheraDocs** instruction authorises the separate docs-site procedure.
- When a correction recurs or exposes a consequential gap, propose an evidence-based change to the owning instruction, Knowledge Base document or skill. Obtain explicit approval before editing it for that lesson. See [maintainer feedback](../nythera-knowledge-base/shared/collaboration.md#maintainer-feedback).

## Nythera Shell context and invariants

- **Nythera** is a C++23 native Wayland shell fork, built with **Meson/Ninja** and orchestrated by `just`—not the original Noctalia or a QML project.

- Development primarily targets **Umbriel**. Preserve other compositor integrations unless explicitly changing them; route compositor-specific behaviour through `CompositorPlatform` and its backend.

- Preserve upstream functionality and approved Nythera design decisions: floating islands, dynamic bars, screen wrapping, configurable styling, and dark sci-fi/fantasy aesthetics. Do not reinterpret approved behaviour or introduce unrelated redesigns.

- Distinguish Nythera-owned identifiers from Umbriel-owned integration contracts before renaming or modifying them.

- **Asset ownership:** `nythera-shell` owns Shell-specific artwork, branding, templates, and Shell-specific translations in `assets/`, while shared Nythera fonts, Tabler glyph metadata, and shared library translations are owned and resolved by **NytheraLib**.

- **Visual acceptance:** Leave desktop previews and visual acceptance to the maintainer. Report the normal Dev build and applicable automated tests without claiming visual verification. Use `nythera restart` only when necessary and explicitly authorised, after a successful build and applicable tests. Never restart during a locked session or after a failed build/test. Follow the Shell restart safety rule below.

- **Shell restart safety (NoNewPrivs):** Before any authorised live Nythera Shell restart, including coordinated downstream restarts, check `NoNewPrivs` in `/proc/<pid>/status` for the actual launching process/environment. Never launch or restart live Shell from an environment with `NoNewPrivs: 1`; this restriction is inherited and cannot be cleared by exec or disown. If the launch environment is restricted or cannot be verified, leave the restart to the maintainer from an unrestricted terminal or use an explicitly authorised, verified unrestricted launch mechanism. After restarting, verify `NoNewPrivs: 0` in `/proc/<nythera-pid>/status` for the actual running Shell before declaring deployment successful or asking the maintainer to test locking. Keep PAM and authentication permissions intact.

## Architectural guardrails

Follow the mandatory [shared architectural guardrails](../nythera-knowledge-base/shared/engineering.md#architectural-guardrails) for new features and extensions to existing features. Use the [Shell architecture](ARCHITECTURE.md) for Shell-specific boundaries alongside the compositor integration and ownership rules above.

Follow the [shared UI consolidation plan](../nythera-knowledge-base/shared/ui-consolidation.md) for complete component ownership, reference consumers, intrinsic behaviour and per-stage documentation. Use [surface inheritance and shared control APIs](../nythera-knowledge-base/shared/ui-controls.md#scene-binding-and-motion) without application-local animation setup. Shell adoption is approved. Preserve the [specialised interfaces and scripting behaviour](../nythera-knowledge-base/shell/ui-consolidation.md) before switching process-wide defaults.

## Shell development

- Shell links the installed NytheraLib via `pkg-config` and stays independent of Nythera Files. The `justfile` can find the user-local Lib prefix when the system or explicit search path does not resolve it. Read the [Lib rebuild rules](../nythera-lib/README.md#coordinated-development-and-rebuild-discipline-0x) before coordinated work.
- Follow [the shared validation matrix](../nythera-knowledge-base/shared/development-workflow.md#choose-validation-by-change-type). Shell Markdown structure or syntax changes use the repository remark formatter or `just format-docs-check`, which may install pinned local npm dependencies. Palette role or alpha changes use `just role-alpha-check`. Translation key changes use `python3 tools/i18n-check.py` and normally edit only the English catalogue. CI changes use `actionlint` when available.
- Read [ARCHITECTURE.md](ARCHITECTURE.md) for architecture or refactoring, [REBRAND.md](REBRAND.md) for naming or API changes, and [SCOPE.md](SCOPE.md) for feature scope. Use [BUILDING.md](BUILDING.md) and [CONTRIBUTING.md](CONTRIBUTING.md) as relevant. Verify [Nythera customisations](docs/NYTHERA-CUSTOMISATIONS.md) against current code.
- Shell owns `docs/user/`, `docs/assets/` and `docs/plugin-api.json`. Update the owning technical document when a documented behaviour or architectural contract changes.
- For Noctalia integration, use a temporary integration branch or worktree and follow [the upstream guide](docs/UPSTREAM-INTEGRATION.md) from the last accepted baseline. Reconcile behaviour and indirect Nythera dependencies, account for material changes and carry forward exclusions and deferrals. Keep Umbriel compatibility and Shell/Lib ownership. Scheduled collection does not authorise integration.
- Shell has separate development CI. Keep it out of Lib and Files release validation, coordination and AUR publishing until the maintainer approves its first AUR release.
