---
name: nythera-shell-upstream
description: Review or integrate a frozen Noctalia upstream update for Nythera Shell, preserving Umbriel compatibility and Shell, Lib and Files ownership.
---

# Integrate Noctalia upstream

1. Read the [integration guide](../../../docs/UPSTREAM-INTEGRATION.md), [customisation register](../../../docs/NYTHERA-CUSTOMISATIONS.md) and relevant accepted decisions. Check the last accepted upstream target against history, freeze the new target and carry forward deferred work.
2. For research, review and report the scope without editing. For authorised integration, use an isolated integration branch or worktree from `dev`. Map upstream changes to actual Nythera callers, ownership and runtime contracts, including files untouched by upstream.
3. Reconcile intended behaviour with the new code, then account for each material change as incorporated, adapted, excluded, deferred or blocked. Use the owning repo checks, including Lib and Files coordination where affected. A clean merge and successful build leave visual and manual acceptance with the maintainer.
4. Record the baseline, target, ancestry, dispositions and actual checks. Scheduled monitoring by itself provides evidence. Integration and publication require their own authorisation.
