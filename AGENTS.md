# Nythera Shell Agent Instructions

Repository-specific guidance supplementing global agent instructions. Follow global rules alongside this document; do not treat this file as replacing them.

See the [Nythera Knowledge Base](https://github.com/Nythera-Dev/NytheraKnowledgeBase) for shared decisions and context. This file remains authoritative for this repository’s agent workflow.

## Engineering philosophy

Keep Nythera lightweight, responsive, reliable and maintainable. Prefer proven approaches and practical fallbacks to unnecessary complexity. Judge safeguards against realistic risks and their costs to performance, compatibility, usability and maintenance; benchmark potentially expensive ones. Respect accepted risks and do not expand agreed safeguards without approval.

## Common development rules

### Workflow, scope and tool efficiency

- **Orient and inspect:** Check `git status --short` before edits. Identify the owning subsystem with `rg --files`, focused `rg -n` searches, and bounded `sed -n` reads. Exclude `third_party/`, build trees, generated output, caches, and unrelated large assets unless relevant.
- **Implement coherently:** Keep related edits together. Avoid touching unrelated code, speculative abstractions, unnecessary refactoring, or mass reformatting. For research-only requests, inspect and explain without editing.
- **Preserve behaviour and invariants:** Preserve dark sci-fi/fantasy aesthetics, configurable styling, Umbriel compatibility, and approved architectural decisions. Surface conflicts with documented technical invariants rather than silently bypassing them.
- **Tool efficiency:** Prefer repository source over external browsing; prefer direct Git, `rg`/`sed`, and focused patches over heavy scripts (use Python or shell only for structured processing or reproducible diagnostics). Keep compiler/test output in local logs and inspect excerpts rather than dumping full logs. Await completion without repeated polling; check exit codes. Do not use subagents for routine work; delegate only independent bounded work where coordination costs are justified. Reuse existing visual captures for unchanged visual states.

### Build, formatting and validation safeguards

- Use the existing `build-debug/` directory (`debugoptimized` default) and incremental `just build` (which configures if necessary; do not run `just configure` before every build).

- Do not run `just rebuild`, `just clean`, ASan, release builds, full `just lint`, or full `just test` by default.

- After an implementation has been accepted and before committing, run `just validate-changes`. It applies available Clang fixes to the changed C/C++ files and affected translation units, runs ShellCheck on changed shell scripts, and checks diff hygiene. Resolve any remaining diagnostics before committing and stage the resulting fixes. Use the existing development build metadata for C/C++ checks and continue to run implementation-appropriate targeted builds and tests.

- For docs, use the repository remark formatter or `just format-docs-check` when Markdown structure or syntax changes; note that the docs recipe may install its pinned local npm dependencies.

- Before a targeted Meson test, use `meson test -C build-debug --list` once if the exact test name is unknown, then run `meson test -C build-debug <test-name> --print-errorlogs`. Add a focused isolated regression test when protecting a deterministic contract not already covered; do not invent arbitrary tests merely to tick a box.

- **Review before finishing:** Run `git diff --check`, review the changed-file list and focused diff, check affected architectural invariants, and report actual checks run, scope, and unresolved items. Never cite unverified claims or inferred test passes.

- **Runtime compatibility during coordinated changes:** Before changing shared assets, resource layouts, public library interfaces or other files consumed at runtime, account for currently running applications and any subprocesses/helpers they may launch. Preserve compatibility with the active runtime until the coordinated build, installation and authorised restart are complete. If compatibility cannot be maintained, stop before the incompatible change and agree a safe transition and recovery plan with the maintainer. Validate affected runtime paths, including security-critical helpers where relevant, before removing temporary compatibility measures. Never weaken authentication or other safety checks to conceal a deployment mismatch.

- **Shell restart safety (NoNewPrivs):** Before any authorised live Nythera Shell restart, including coordinated downstream restarts, check `NoNewPrivs` in `/proc/<pid>/status` for the actual launching process/environment. Never launch or restart live Shell from an environment with `NoNewPrivs: 1`; this restriction is inherited and cannot be cleared by exec or disown. If the launch environment is restricted or cannot be verified, leave the restart to the maintainer from an unrestricted terminal or use an explicitly authorised, verified unrestricted launch mechanism. After restarting, verify `NoNewPrivs: 0` in `/proc/<nythera-pid>/status` for the actual running Shell before declaring deployment successful or asking the maintainer to test locking. On 26 November 2026, an agent-launched Shell with `NoNewPrivs: 1` failed lock-screen PAM authentication with “Authentication service cannot access authentication info”; restarting from the maintainer's unrestricted terminal restored `NoNewPrivs: 0` and successful lock/unlock. Do not change PAM or authentication permissions to work around this deployment problem.

### Authorisation and Git safety

- Do not modify live shell configuration (`~/.config/nythera`, `~/.local/state/nythera`), install host packages, modify global system configuration, restart running applications/services (`nythera restart`), commit, or push without explicit authorisation.
- Protect uncommitted work: do not reset, overwrite, stash, rebase, force-push, or merge into `main` without explicit approval and an accounted-for state.
- Use `dev` for ordinary development; create a temporary task branch or worktree only for substantial or risky changes.
- When authorised to commit or push "your changes", identify and stage the complete relevant session change set across implementation, tests, assets, and docs (never blindly staging the entire working tree; ask if ownership is uncertain). Verify the remote branch after pushing and report what was committed, what was pushed, and any relevant uncommitted files.

#### Publishing `dev`

- GitHub (`github`) is the canonical development remote. GitGud (`gitgud`) is the publishing mirror. Keep one push destination per remote.
- For issue-backed work, after acceptance and publication authorisation, open and merge a pull request targeting `dev` that references the associated issue so the issue links to the fixing code. For bug fixes, briefly record the root cause and relevant source files in the pull request.
- For work without an associated issue, when authorised to publish, run commands individually rather than chaining them:
  1. Commit the approved changes to `dev`.
  2. Run `git push github dev`.
  3. Run `git push gitgud dev`.
  4. Verify both remote `dev` branches match local `dev`.
- If a push fails, investigate the failure before retrying. Preserve history and use the same commit on both remotes; never force-push without explicit authorisation.
- Use Conventional Commits for development changes: `fix` produces a patch increment, `feat` a minor increment, breaking changes a minor increment while pre-1.0, and documentation-only changes no increment. Release Please manages independent version checkpoints through PRs targeting `dev`; do not manually bump versions for routine releases.

#### CI/CD and release authorisation

- Follow the shared [release process in the Nythera Knowledge Base](https://github.com/Nythera-Dev/NytheraKnowledgeBase/blob/main/subsystems/release.md). `dev` is the ordinary development branch. Pushing to `dev` does not automatically run heavyweight GitHub builds; Release Please still maintains version PRs there. AUR publication targets `testing`. Leave application `main` untouched.
- A maintainer's explicit instruction to release one or more projects authorises the release. Normal development publication and manual acceptance are separate.
- After authorisation and once the entry point is deployed, dispatch `orchestrate-release.yml` on NytheraLib's `dev` using `gh workflow run orchestrate-release.yml -R Nythera-Dev/NytheraLib --ref dev -f projects=files`. Supply the authorised project keys as a comma-separated subset of `lib` and `files`. Shell is outside the AUR release process until the maintainer separately approves its first AUR release. Follow the resulting run through publication.
- The workflow validates and promotes only explicitly authorised Lib/Files projects. It resolves their dependencies, merges applicable Release Please PRs, validates exact revisions and promotes them to `testing`; dependent Files promotion waits for confirmed Lib publication. Shell does not participate in Lib/Files validation, coordination, publication or release eligibility until separately approved for its first AUR release.
- **Rollout status.** Orchestration is implemented in the workflow source. Deployment, default-branch registration, credentials and verification through a separately authorised release are tracked in the release guide.
- Implementation validation must leave `testing` and AUR untouched. Report local checks, hosted CI and actual release verification separately.

### Baseline test isolation and data safety

- All tests involving filesystem mutations or user/system services must operate exclusively on isolated, disposable fixtures—never touching live user config, home directory contents, or the live session bus.
- Any test constructing `ConfigService` or Shell service objects must isolate `HOME`, `NYTHERA_{CONFIG,STATE,DATA}_HOME`, `XDG_{CONFIG,STATE,DATA,CACHE}_HOME`, set `GIO_USE_VFS=local`, and disable or privately isolate `DBUS_SESSION_BUS_ADDRESS` before instantiation; never fall back silently to the live session bus.
- Create fixture roots exclusively (`mkdtemp` or exclusive `create_directory`) and clean up by exact owned path only—never via prefix or wildcard sweeps.
- **Mandatory temporary artefact cleanup:** Before finishing any task, remove all temporary build trees, worktrees, test fixtures, profiling artefacts, logs, screenshots and disposable environments created solely for that task, including those from failed or interrupted attempts. Track exact owned paths as they are created. Retain only explicitly requested artefacts or those necessary for review, diagnostics or rollback; report retained paths and reasons, and any cleanup failures. Never remove pre-existing files, user data, active build/install directories or unrelated work. Verify cleanup before reporting completion.
- Drain asynchronous workers and helper sessions cleanly before teardown; avoid `std::exit()` or unguarded paths that skip fixture disposal. Immediately stop and report any unintended user-data modification or isolation gap.

---

## Nythera Shell context and invariants

- **Nythera** is a C++23 native Wayland shell fork, built with **Meson/Ninja** and orchestrated by `just`—not the original Noctalia or a QML project.
- Development primarily targets **Umbriel**. Preserve other compositor integrations unless explicitly changing them; route compositor-specific behaviour through `CompositorPlatform` and its backend.
- Preserve upstream functionality and approved Nythera design decisions: floating islands, dynamic bars, screen wrapping, configurable styling, and dark sci-fi/fantasy aesthetics. Do not reinterpret approved behaviour or introduce unrelated redesigns.
- Distinguish Nythera-owned identifiers from Umbriel-owned integration contracts before renaming or modifying them.
- **Asset ownership:** `nythera-shell` owns Shell-specific artwork, branding, templates, and Shell-specific translations in `assets/`, while shared Nythera fonts, Tabler glyph metadata, and shared library translations are owned and resolved by **NytheraLib**.
- **Visual and manual acceptance is maintainer-only.** Do not open a separate desktop preview for acceptance. Report the normal Dev build and applicable automated tests without claiming visual verification. Use `nythera restart` only when necessary and explicitly authorised, after a successful build and applicable tests. Never restart during a locked session or after a failed build/test. Follow the Shell restart safety rule above.

## Cross-repository dependencies (NytheraLib)

- `nythera-shell` dynamically links `nythera-lib` (`>=0.1.0, <0.2.0`) via `pkg-config` and remains independent of `nythera-files`.
- `justfile` automatically discovers `$HOME/.local/opt/nythera-lib/lib/pkgconfig` when `nythera-lib` is not already resolvable via system `pkg-config` or an explicit `PKG_CONFIG_PATH`.
- Follow the coordinated `0.1.x` rebuild discipline in `../nythera-lib/README.md`: build and install `nythera-lib` before building/testing `nythera-shell` against library changes; rebuild `nythera-shell` when `nythera-lib` public headers, inline/template code, or ABI-affecting build options change; restart running `nythera` (only when authorised) to load reinstalled `.cpp`-only library updates.

## Choose validation by change type

| Change                                                                                    | Default validation                                                                                                                                           |
| ----------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| Documentation or comments only                                                            | `git diff --check`; run `just format-docs-check` when Markdown structure or syntax changes. No C++ build/tests.                                              |
| Pure UI styling, spacing, geometry or animations                                          | Incremental `just build` if C++ changed. Leave visual acceptance to the maintainer. Do not run the entire test suite or fabricate mock visual tests.         |
| Normal C++ behaviour changes                                                              | Incremental `just build`; run only directly related Meson tests using `meson test -C build-debug <test-name> --print-errorlogs`.                             |
| Configuration, persistence, parsing, security or nontrivial state transitions             | Incremental build and directly relevant tests; add a focused regression test when it protects a deterministic, meaningful contract not already covered.      |
| Public headers, shared UI primitives, event loop, rendering backend or broad architecture | Incremental build plus a reasoned selection of affected tests; expand to full suite only when impact cannot be bounded.                                      |
| Translation key additions or renames                                                      | `python3 tools/i18n-check.py` plus change-relevant checks. Edit the English catalogue only unless explicitly tasked otherwise.                               |
| Palette role/alpha changes                                                                | `just role-alpha-check` plus relevant checks.                                                                                                                |
| CI/workflow changes                                                                       | Validate workflow syntax and triggers with `actionlint` when available; run any focused tests for retained scripts. No C++ build unless build logic changes. |

## Working with project documentation

- `ARCHITECTURE.md`: UI lifecycle, rendering, services, surfaces, and other implementation invariants; required for architectural/refactoring work.
- `CONTRIBUTING.md` and `BUILDING.md`: coding conventions, build/test guidance, and contributor process as relevant.
- `SCOPE.md`: distinguish approved scope, experiments, and future plans.
- `REBRAND.md`: Nythera-owned identity, external Noctalia contracts, plugin translations, and migration; required for naming/API changes.
- `docs/NYTHERA-CUSTOMISATIONS.md`: documented Nythera behaviours, development status, and compatibility risks. Check actual code before treating an item as implemented.
- `docs/UPSTREAM-INTEGRATION.md`: required procedure for integrating changes from Noctalia upstream. Do not use the standard narrow-change budget to justify skipping cross-subsystem compatibility checks for a broad update.
- When changing a documented behaviour or architectural contract, update its owning document without duplicating rules across files.

### User-facing documentation ownership

- `nythera-shell` owns its user-facing documentation in `docs/user/`, screenshots and supporting assets in `docs/assets/`, and plugin API metadata in `docs/plugin-api.json`.
- `nythera-files` and `nythera-lib` own their respective `docs/user/` and `docs/assets/`.
- [NytheraDocs](https://github.com/Nythera-Dev/NytheraDocs) synchronises and publishes this content as a unified Astro Starlight website at `https://nythera.kangy.uk`. [NytheraKnowledgeBase](https://github.com/Nythera-Dev/NytheraKnowledgeBase) retains architectural decisions, rationale and development workflows.

### User-facing writing

- Write for technically capable Linux users without assuming they are software developers.
- Explain what features do, how to use them, and any relevant limitations.
- Keep explanations clear, concise, and practical, with enough technical depth to be useful.
- Avoid unnecessary implementation details, excessive hand-holding, and explanations of basic Linux concepts.

### Automatic documentation maintenance

- Incremental commits and pushes during active development do not trigger documentation updates.
- When a feature is complete and accepted, or when an accepted change or bug fix alters existing documented behaviour, update the relevant user documentation in `docs/user/` (and `docs/assets/` or `docs/plugin-api.json` where applicable) to describe the finished behaviour, verified against application source.
- Do not document incomplete features as available, and do not use user documentation to record development progress, temporary implementation states or ongoing work.
- If a completed change does not affect user-facing documentation, no documentation update is necessary.
- Documentation maintenance is triggered by completion and acceptance, **not** by individual commits or pushes. Preserve existing Git authorisation requirements.

### Explicit publishing command: Publish NytheraDocs

When the maintainer gives the instruction **Publish NytheraDocs**:

1. Use the existing NytheraDocs synchronisation tooling (`tools/sync-docs.sh`) to synchronise Shell, Files and Lib documentation, assets, `_nav.yml` manifests and Shell plugin API metadata from their owning repositories into `NytheraDocs`.
2. Preserve unrelated changes in all repositories.
3. Run `/mnt/Vegito/containers/nytheradocs-starlight/sync-from-nytheradocs.sh --host kangylabs` to validate links, convert content, build the static Astro Starlight + Pagefind bundle and redeploy `nytheradocs-starlight` (`https://nythera.kangy.uk`).
4. Commit and push the resulting NytheraDocs changes to `main`.
5. Report what was synchronised, validation results and any outstanding issues.

This instruction explicitly authorises the documentation publishing operation only. It does not authorise application releases, AUR publication, application code changes or unrelated commits. Do not automatically publish NytheraDocs following ordinary development commits or pushes.

## Upstream integration

- Create a temporary task/integration branch (or separate worktree when warranted) for substantial or risky changes, especially upstream integrations.
- Treat upstream integration as a **semantic migration**, not just Git conflict resolution: evaluate changed APIs and indirect Nythera dependencies, including custom files absent from the upstream diff.
- Preserve Nythera's **intended behaviour**, not necessarily old code. Where upstream replaces an architecture, migrate customisation to the new interface instead of blindly retaining obsolete mechanisms.
- For the first Noctalia update, start from the verified shared-ancestor SHA in `docs/UPSTREAM-INTEGRATION.md` and verify it against freshly fetched history; no upstream merge has occurred since the fork. For later updates, track the last upstream target merged/imported and carry forward exclusions or deferred items. Never infer completeness from ahead/behind counts, a clean merge, or selective imports.
- Account for each relevant upstream change as incorporated, adapted, deliberately excluded, deferred, or blocked, with rationale. A clean Git merge and successful build alone do not prove compatibility.
- Follow `docs/UPSTREAM-INTEGRATION.md`, check impacted entries in `docs/NYTHERA-CUSTOMISATIONS.md`, and record actual validation plus unresolved work before declaring completion.
- Ordinary pushes and pull requests targeting `dev` do not automatically run heavyweight GitHub CI. Release Please still tracks Conventional Commits on `dev`. Hosted build/validation runs only through an explicit workflow invocation or the authorised release/testing paths; report the actual checks performed rather than inferring validation from a push.
