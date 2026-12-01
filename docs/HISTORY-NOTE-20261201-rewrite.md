# History rewrite note — 2026-12-01

**What:** `main` was rewritten metadata-only (git-filter-repo) to normalize author/committer
emails of three placeholder-identity commits to `Scott Lowry <Scott@ScottLowry.net>`:

| old tip/commit | author email (before) | why |
|---|---|---|
| 8f26e5f PM-FONT-F8MAP | hermes@nousresearch.com | email verified on unrelated GitHub account `Rafa-Ross` (id 279471146) → appeared as repo contributor |
| caaf780 P2-AI corpus hygiene | pso-metal-lane-ai@localhost | latent same-risk |
| a8496e7 P3-286FLIP-1 | scott.lowry@pso-decomp.local | latent same-risk (was shown ANON) |

**Why rewrite (not .mailmap):** GitHub's contributors graph matches author email to accounts and
IGNORES `.mailmap`. Proven: mailmap already covered all three emails; the ghost persisted.
Trees are byte-identical pre/post (tip tree `ad7f658899aeb5fad5538c6aacced7880fd35a5d`),
commits/content untouched — only identity metadata.

**Anchor tips:** old HEAD `392f033` (HALT-MEMO) → new `eee2bcf`; remap commit `54b974f`;
full 378-entry old→new table in `COMMIT-MAP-20261201-rewrite.txt` (same dir).

**Citations:** 785 SHA references in 135 tracked files remapped by `P3-SHA-REMAP-1`
(7-hex unique-prefix law; ambiguous prefixes left untouched — verify via commit-map if you
hit a stale cite outside this repo).

**Lane rule going forward:** commit with `user.email Scott@ScottLowry.net` only; placeholder
identity emails contaminate the public contributor graph permanently (mailmap cannot fix it).

**Post-rewrite verification (same day):** server-side main = 379 commits, all authored Scott@ScottLowry.net (gh api commits --paginate). Insights contributors-data recompute confirmed clean (scottlowry only). Repo-sidebar/REST /contributors cache lags independently — no user-side purge exists; clears on GitHub async TTL.
