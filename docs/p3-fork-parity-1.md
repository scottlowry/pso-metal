# P3-FORK-PARITY-1 — three-way parity of the pso-decomp git estate (ZERO-BUILD, read-only, no adoption)

Lane: standing three-way parity check of the pso-decomp estate (fork mirror vs upstream vs our pin).
Prior lane of this card CLAIMED a commit `4792e06d…` — that is the upstream pso-decomp TIP sha, a field
misuse (claims must list our own files only); the doc never existed (verified: `ls docs/p3-fork-parity-1.md`
→ No such file or directory; `git log --all -- docs/p3-fork-parity-1.md` → empty). Re-dispatch clean.

Intake HEAD re-resolved same-turn at write: `9b784d206820e358f52fe8d960080dbd2b455bb7` (pso-metal).
Commit-step HEAD re-resolved same-turn at commit: recorded in the commit message.

Submodule `external/pso-decomp` READ-ONLY detached @`8369a016f5f2ca900945c77e2c43a31989e13975` — never
checkout, never fetch into it, never write; era reads object-level only. Nested checkout
`/Users/scott/Hermes/pso-decomp/pso-decomp` used for `ls-remote`/`rev-list`/`cat-file` only (checkout
state is transient — sibling lanes flip it; object reads are immune). Disc paths never printed.

## 0. Facts (same-turn, verbatim)

### (A) Nested checkout — remotes, branch/HEAD, fork vs upstream parity

`git remote -v` (nested checkout):

```
elias  https://github.com/Elias843/pso-decomp.git (fetch)
elias  https://github.com/Elias843/pso-decomp.git (push)
f7     /Users/scott/Hermes/pso-decomp/pso-decomp-f7 (fetch)
f7     /Users/scott/Hermes/pso-decomp/pso-decomp-f7 (push)
f8     /Users/scott/Hermes/pso-decomp/pso-decomp-f8 (fetch)
f8     /Users/scott/Hermes/pso-decomp/pso-decomp-f8 (push)
fork   https://github.com/scottlowry/pso-decomp.git (fetch)
fork   https://github.com/scottlowry/pso-decomp.git (push)
origin https://github.com/zeroz41/pso-decomp (fetch)
origin https://github.com/zeroz41/pso-decomp (push)
scott  https://github.com/scottlowry/pso-decomp.git (fetch)
scott  https://github.com/scottlowry/pso-decomp.git (push)
```

- origin = upstream `zeroz41/pso-decomp` ✓ VERIFIED (fetch+push).
- fork = `scottlowry/pso-decomp` ✓ VERIFIED (mirror); `scott` is a duplicate of the same mirror
  (`scottlowry/pso-decomp`) — not a second distinct mirror.
- `elias` = `Elias843/pso-decomp` (upstream PR author's fork); `f7`/`f8` = local mirrors.
- Current checkout state: branch `master`, HEAD `4c1fbbdf212fedb39a16b82e43a02e4e2ef90d26`
  (`git branch --show-current` → `master`; `git rev-parse HEAD` → `4c1fbbdf…`).
  This is the CHECKOUT, not the estate — sibling lanes flip it; do not treat as authoritative.
- `git ls-remote origin master` → `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`
- `git ls-remote fork master` → `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`
- `git ls-remote scott master` → `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`
- Local refs agree: `origin/master` = `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`,
  `fork/master` = `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`.
- Parity (both directions, exact):
  - `git rev-list --count origin/master..fork/master` → **0** (fork ahead)
  - `git rev-list --count fork/master..origin/master` → **0** (fork behind)
  - `git merge-base origin/master fork/master` → `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`
- Checkout-state sanity (non-authoritative): `git rev-list --count 4c1fbbdf…..4792e06d…` → **11**
  (checkout is 11 commits behind the live tip; checkout is an ancestor of the pin, see below).

### (B) Upstream tip now vs our submodule pin

Upstream PR #432 (read-only, `gh pr view 432 --repo zeroz41/pso-decomp`):

```
state=OPEN  mergeable=MERGEABLE  baseRefName=master  baseRefOid=4792e06d5a2878e41f5b0eb36f13f3dbf20128c5
headRefName=sym-on-build  headRefOid=908a104e50a75e5ff15307d2b176ebece8407d53
createdAt=2026-12-01T13:48:50Z  commits=20  changedFiles=65  additions=1452  deletions=1604
author=Elias843  title="Build the game code with -sym on and let the compiler generate the static initializers"
```

`git ls-remote origin master` → `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` (live tip; matches PR base).

Our pin (pso-metal, `git ls-tree HEAD external/pso-decomp`, same-turn):

```
160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975  external/pso-decomp
```

Pin vs tip (object-level, nested checkout):
- `git merge-base --is-ancestor 8369a016f… 4792e06d…` → **YES** (pin is an ancestor of the live tip;
  FF-possible).
- `git rev-list --count 8369a016f…..4792e06d…` → **5** commits behind.
- PR head `908a104e50a75e5ff15307d2b176ebece8407d53` exists locally (`git cat-file -t` → `commit`).
- `git merge-base 8369a016f… 908a104e…` → `8369a016f…` (pin is the merge-base of the PR head — the PR
  builds directly on the tip, which builds directly on the pin).
- `git rev-list --count 8369a016f…..908a104e…` → **25** commits (5 pin→tip + 20 tip→PR-head).
- Checkout HEAD `4c1fbbdf…` is an ancestor of the pin (`git merge-base --is-ancestor 4c1fbbdf… 8369a016f…` → YES);
  11 commits from checkout to tip (5 pin→tip + 6 checkout→pin).

pso-metal HEAD: `9b784d206820e358f52fe8d960080dbd2b455bb7`; `git status --short --branch` →
`## main...origin/main [ahead 2]`, plus staged sibling content (`docs/p3-t9a-arm-1.md` modified;
several untracked sibling docs) — never touched by this lane.

## 1) Verdict rows

### Row 1 — Fork mirror vs upstream (FF-parity)

| Measure | Value |
|---|---|
| fork/master | `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` (live ls-remote) |
| origin/master | `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` (live ls-remote) |
| ahead (fork) | **0** |
| behind (fork) | **0** |
| merge-base | `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` |

**Verdict: FF-PUSH-REQUIRED — 0 behind 0 ahead; nothing to push now.** The mirror is current;
this row is NOTED but **no push is performed** — pushes to the fork are an integrator/Scott
action. (Do not read this as permission to push.)

### Row 2 — Submodule pin vs upstream tip

| Measure | Value |
|---|---|
| pin | `8369a016f5f2ca900945c77e2c43a31989e13975` (gitlink @ HEAD) |
| upstream tip | `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` |
| pin ancestor of tip | YES (FF-possible) |
| pin..tip | **5** commits BEHIND |

**Verdict: BEHIND-BY-5** (pin is 5 commits behind the live tip; FF-possible — no incident).
Pin bump is the p3-pinbump-1.md program's job, not this sheet's. Do NOT bump the pin here.

### Row 3 — PR #432 state

| Measure | Value |
|---|---|
| state | OPEN |
| mergeable | MERGEABLE |
| base | `master` @ `4792e06d5a…` (== live tip, stationary) |
| head | `sym-on-build` @ `908a104e50a75e5ff15307d2b176ebece8407d53` |
| commits | 20 |
| files | 65 (+1452/−1604) |
| author | Elias843 |
| created | 2026-12-01T13:48:50Z |

**Verdict: OPEN/MERGEABLE, not landed.** If #432 lands, the new upstream master will be the merge
of `908a104e` into `4792e06d` — the pin is 25 commits behind that (5 pin→tip + 20 PR), the fork is
1 commit behind origin/master (the merge commit), and the fork needs an FF push (integrator/Scott).

### Row 4 — AHEAD check (incident class)

| Check | Result |
|---|---|
| fork ahead of origin | **0** — no incident |
| origin ahead of fork | 0 — mirror current |
| fork ahead of pin | n/a (pin is a gitlink, not a branch) |

**Verdict: no AHEAD incident.**

## 2) Precise next wake commands should #432 land

Run in the nested checkout (object-level reads only; never checkout, never fetch):

```bash
# 1. PR state (same-turn, re-resolve)
gh pr view 432 --repo zeroz41/pso-decomp --json state,mergeable,headRefOid

# 2. Live upstream tip (read-only)
git ls-remote origin master

# 3. Pin gap after #432 lands (replace <new-tip>)
git rev-list --count 8369a016f5f2ca900945c77e2c43a31989e13975..<new-tip>

# 4. Submodule gitlink must remain the OLD pin until the bump program lands
cd /Users/scott/Hermes/pso-metal && git ls-tree HEAD external/pso-decomp
```

Then the pinbump program (docs/p3-pinbump-1.md §1/§2 re-anchor):
- re-resolve `8369a016f…` → new tip (5 pin→tip commits, plus whatever #432 landed),
- re-anchor 35 inputs + 15 blobs + 6 manifests, with **2 additional re-verifies** on the two
  INTERSECTS files (`render_util.cpp`, `TObject.cpp`),
- 6 manifests re-pin AGAIN (fnv moves), cite-shift re-verification on the HELD-pin sheets
  (see docs/p3-432-prescreen-1.md §4 annex rows),
- if #432 closes unmerged instead: bump to `4792e06d5a` exactly (p3-pinbump-1.md applies as-authored,
  zero re-anchor) — do NOT bump onto the PR head.

Fork side after #432 lands (integrator/Scott only, NOT this lane):
```bash
# fork is 1 commit behind origin/master (the merge commit) — FF push required, never auto-pushed
git ls-remote fork master   # expect 4792e06d… (stale)
git rev-list --count fork/master..origin/master   # expect 1
```

## 3) Known caveats

- Local refs (`origin/master`, `fork/master`) were verified EQUAL to live `ls-remote` output
  this turn — no staleness observed. If a future run sees a divergence, re-resolve before
  reporting; do not cite local refs alone.
- Checkout state of the nested checkout (branch master @ `4c1fbbdf…`) is transient and was
  NOT relied on; all parity claims are object-level.
- pso-metal intake HEAD (`9b784d206820e358f52fe8d960080dbd2b455bb7`) was re-resolved at write;
  commit-step HEAD is recorded in the commit message.
- No push, no fetch, no checkout, no submodule write, no pin bump, no generator run, no build.

*Claims==stat: docs/p3-fork-parity-1.md (1 file)*
