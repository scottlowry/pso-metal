# P3-FORK-HYGIENE-1 — pso-decomp fork hygiene census (read-only, ZERO writes/commits/pushes to any repo or GitHub)

Lane: merge-event SOP step 6 — fork-branch prune-candidate inventory. Repos: nested upstream checkout `/Users/scott/Hermes/pso-decomp/pso-decomp` (origin = zeroz41/pso-decomp, fork = scottlowry mirror).

Scope: READ-ONLY. No branch delete, no push, no merge, no comment/review, no checkout-state changes, no config writes. Allowed primitives only: `git ls-remote`, `git log/show/merge-base/merge-base --is-ancestor/diff` (object-level), `gh pr list/view` (read-only). No disc image paths printed.

Evidence commands run (all read-only):
- `git ls-remote --heads https://github.com/scottlowry/pso-decomp.git`
- `git ls-remote https://github.com/scottlowry/pso-decomp.git` (full ref listing, informational)
- `gh pr list --repo scottlowry/pso-decomp --state all --limit 50 --json number,state,headRefName,headRefOid,title`
- `gh pr list --repo scottlowry/pso-decomp --state open --json ...` (empty)
- `gh pr view <N> --repo scottlowry/pso-decomp --json number,state,mergedAt,baseRefName,baseRefOid,headRefName,headRefOid`
- `gh pr list --repo scottlowry/pso-decomp --state all --head master --json ...` (empty)
- local object-level checks in the nested checkout: `git merge-base --is-ancestor <sha> origin/master`, `git log origin/master..<sha> --oneline`, `git diff --stat origin/master...<sha>`, `git merge-base origin/master <sha>`

## 1) Fork branch inventory (refs/heads on fork URL)

| branch | tip | PR | status | verification |
|--------|-----|----|--------|--------------|
| master | `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` | none (`gh pr list --head master` → []) | no PR; NOT CLOSED/MERGED | VERIFIED-ON-MASTER — fork tip is byte-identical to `origin/master` tip (same sha); not a prune candidate |

Open PRs on the fork: **none** (`gh pr list --state open` → []). Open-PR heads: none → no KEEP-OPEN rows.

## 2) CLOSED-or-MERGED branch / PR inventory (fork-side PRs)

All 7 fork-side PRs are `CLOSED` (never merged — `mergedAt` null), base `master`. Their head branches are **already deleted** from the fork: `refs/heads` shows only `master`; only `refs/pull/N/head` remain (`d5cfea6…`, `fdc1d667…`, `47e9fde…`, `bea81aa…`, `7c909c4…`, `6797d94…`, `22a069d…`). Each head sha is present in the local object store, so the tip-vs-upstream-master check ran via `git merge-base --is-ancestor <sha> origin/master`.

| PR | headRefName (branch, already deleted) | head sha | state | tip ancestor of origin/master? | verification | merge-base vs origin/master |
|----|----------------------------------------|----------|-------|------------------------------|--------------|-----------------------------|
| #1 | w12-snapshot-readbe32 | `d5cfea6087b86e24edc511cf63378b7dd2d4d4f3` | CLOSED | NO | DIVERGED | `5312217d82fe2bb61c5f4c95a0d94fc973c4ba2b` |
| #2 | w12-padread-floor | `fdc1d667b8b9b58317361c03fd04efdbda8dda18` | CLOSED | NO | DIVERGED | `5312217d82fe2bb61c5f4c95a0d94fc973c4ba2b` |
| #3 | w12-gifoie-transplant | `47e9fde4deed7e217b9cbbae63b25fd8f539d387` | CLOSED | NO | DIVERGED | `5312217d82fe2bb61c5f4c95a0d94fc973c4ba2b` |
| #4 | w12-nettcp-d0c8 | `bea81aa886d9c4e58293bc8c0bf843409603bd48` | CLOSED | NO | DIVERGED | `5312217d82fe2bb61c5f4c95a0d94fc973c4ba2b` |
| #5 | w12-ba38-ladder | `7c909c4c7679d3d49abc9a51ac9caf3a185f8e14` | CLOSED | NO | DIVERGED | `5312217d82fe2bb61c5f4c95a0d94fc973c4ba2b` |
| #6 | w12-attackcol-ct | `6797d9461735ee7cf56fb0490cb0fc393f9dc615` | CLOSED | NO | DIVERGED | `c1d7a52a896daad2357cdc387f46e40e30059c1c` |
| #7 | w12-6bd8-transplant | `22a069d7abf414160f85ae94467e1ed4d3f801b8` | CLOSED | NO | DIVERGED | `c1d7a52a896daad2357cdc387f46e40e30059c1c` |

Per-branch shape (from `git log origin/master..<sha>` + `git diff --stat origin/master...<sha>`):
- #1 — 1 commit (`d5cfea6087`), `src/pso/ui/window/TWindowSnapShot_802A5B2C.cpp` (+24/−2)
- #2 — 2 commits (`fdc1d667b8`, `5c472104fa`), `src/pso/network/PppPap.c` (+33/−1)
- #3 — 1 commit (`47e9fde4de`, long gate-exact transplant message), `src/pso/technique/TTecGiFoie.cpp` (+70/−42)
- #4 — 1 commit (`bea81aa886`), `src/pso/network/NetTcp.c` (+2/−3)
- #5 — 2 commits (`7c909c4c76`, `07912a8bd0`), `src/pso/network/NetDns.c` (+11/−11)
- #6 — 4 commits (`6797d94617`, `b5ca5acf8b`, `a757fbffc4`, `546aa5dbdf`), `src/pso/weapon/TItemAttackCol.cpp` (+13/−10)
- #7 — 1 commit (`22a069d7ab`), `src/pso/network/TLobby_804050DC.c` (+179/−99)

No head touches a file identical to upstream master in a way that would make the tip an ancestor: each is fork-only, closed, never merged, and non-ancestor of `origin/master`. None is VERIFIED-ON-MASTER. None is NOT-VERIFIED (objects present, check ran and returned a definitive answer).

## 3) SOP step 6 prune candidates (CLOSED/MERGED + tip ancestor of upstream master)

**None.** The only `refs/heads` branch on the fork is `master` (no PR; not a candidate). The 7 closed-PR head branches are already deleted from the fork (`refs/heads` shows only master; only `refs/pull/N/head` remains) and are all DIVERGED — not ancestors of upstream master, so they are NOT prune candidates under step 6.

## 4) PENDING-SCOTT-APPROVAL delete list (names only — NOT deleted; awaiting Scott's explicit approval)

**Empty.** No branch passes the step-6 gate (CLOSED/MERGED + VERIFIED-ON-MASTER). Do NOT prune:
- `master` — fork main branch, not a candidate.
- `w12-snapshot-readbe32` (PR #1, CLOSED, DIVERGED) — fork-only work, never upstreamed.
- `w12-padread-floor` (PR #2, CLOSED, DIVERGED) — fork-only work, never upstreamed.
- `w12-gifoie-transplant` (PR #3, CLOSED, DIVERGED) — fork-only work, never upstreamed.
- `w12-nettcp-d0c8` (PR #4, CLOSED, DIVERGED) — fork-only work, never upstreamed.
- `w12-ba38-ladder` (PR #5, CLOSED, DIVERGED) — fork-only work, never upstreamed.
- `w12-attackcol-ct` (PR #6, CLOSED, DIVERGED) — fork-only work, never upstreamed.
- `w12-6bd8-transplant` (PR #7, CLOSED, DIVERGED) — fork-only work, never upstreamed.

Note for Scott: the 7 closed-PR head branches are already absent from `refs/heads` (only `refs/pull/*/head` refs remain). If Scott wants those PR refs / heads fully reaped, that is a separate, explicitly-approved action — not performed here.

## 5) Hygiene / constraints

- No commits/pushes/deletes/merges/comments/reviews anywhere; no checkout-state changes; no config writes; no `-A` adds; no amend.
- pso-metal working tree untouched (dirty trio `host/gx/dl/gx_menu_dl.h`, `host/gx/dl/gx_menu_driver.cpp`, `host/gx/preview/preview.sh` left as-is, never staged/touched; untracked sibling docs left alone).
- No kanban. No disc paths printed.

---

*Claims==stat: docs/p3-fork-hygiene-1.md (1 file) — P3-SQ-FIRE-0 (2026-12-02): CITE-ROT fix — audit row `43b4e86` (wave5 audit §1, CITE-ROT: claims line absent at commit). Append-only trailer stamp; landed text never rewritten.*
