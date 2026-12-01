# P3-SEAT4-CONSOLIDATE-1 — integrator wake checklist for the seat-4 landing (docs only, ZERO-BUILD, authored 2026-12-01)

Run verbatim the moment seat-4 (v7–v10b combined batch) reports. All commands are committed-tree
reads (`git show` / `git ls-tree` / `git cat-file`) — the working tree is never read as source and
never written by this checklist (except step 5's push). Resumed lane: prior transcript run
(deleg_8fecce61) verified all sources at HEAD `2a03046` and died before committing; every number
below is re-verified same-turn at HEAD `9d9901e` (post-landings `3305902` v10b + `9d9901e` README;
doc shas unchanged by both — README-only + docs-only drift).

Governing stop grammar (`docs/p3-wake-pack-1.md` header, `2230ba3`), quoted: *"any precondition
mismatch ⇒ no typing, ONE stop-datum commit citing the failing grep verbatim, revert per
stop-1/stop-3 grammar — landing commit or stop-datum, no third outcome."* Commit law
(`docs/p3-race-errata-1.md`, `9b7a105`): explicit pathspec, never leave staged content,
Claims==stat.

---

## 1. Branch: COMMITTED vs STOPPED

```bash
cd ~/Hermes/pso-metal
git rev-parse HEAD                                  # record L = latest landing/datum state
git log --oneline | grep -i REPIN | head -3
```

- **COMMITTED** — latest `REPIN` row is the batch **landing receipt** (a `P3-REPIN-426-*` commit
  naming the v7–v10 applied set, like `1190de7`-class wording) ⇒ continue steps 2–7.
- **STOPPED** — latest `REPIN` row is still a **STOP DATUM** row (write-time state: `807c1c5`
  "P3-REPIN-426-7 SEAT STOP DATUM 1 … halted at linked probe leg 6 = STOP #34+#35", datum
  `docs/p3-repin-426-7-seat-stop-1.md`) ⇒ batch UNLANDED: do **not** dispatch a3-fix, do **not**
  push; expected datum path per v10 §6 grammar (quoted): *"STOP with datum, revert per
  stop-1/stop-3 grammar. Leg-0 gate RED = stop #37 by construction."* — i.e. a new
  `docs/p3-repin-426-<N>-seat-stop-<M>.md` own-path commit citing the failing grep verbatim +
  tree revert to pre-seat state; then re-dispatch seat-4 per `docs/p3-repin-426-8.md` §8 (v10b,
  `3305902`, SEAT-READY YES). Go to step 8 (baseline intact), then stop.

## 2. Claims==stat audit (every seat-4 commit since wake HEAD), incl. race-check

```bash
for L in $(git log --format='%h' 9d9901e..HEAD); do
  echo "== $L: files=$(git show --name-only --format= $L | grep -c .)";
  git log -1 --format=%B $L | grep -oE 'Claims==stat:.*';
done
```

Race-check precedent (`fe104dc`, recorded in `docs/p3-race-errata-1.md`): claims own-path add,
stat shows **2** files (sibling's pre-staged index content swept by a bare `git commit`). Any
mismatch file-count vs Claims line ⇒ index race: both files may still be legitimate and disclosed
(fe104dc outcome: content intact, no rewrite — amend forbidden) ⇒ stamp ERRATA line citing both
lanes; do not amend.

## 3. Meter spot-verify (all baselines re-counted same-turn at `9d9901e`; deltas expected only
from the landing commit itself)

```bash
# 3a. run.sh — source: exactly 14 `EXIT=0` echo lines; receipt must show rc=0 + 14 in output
git show HEAD:host/bringup/run.sh | grep -c 'EXIT=0'          # expect 14 (pre-land @9d9901e = 14)
grep -c 'run.sh rc=0' <seat-4 receipt> ; grep -oE 'EXIT=0' <seat-4 receipt> | wc -l   # receipt leg
# 3b. driver — naive file grep == 42 (ERRATA-5 Δ0); call-site-anchored excludes the
#     `#define CHECK(` line at gx_logo_driver.cpp:393 ⇒ 41
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('        # expect 42
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('  # expect 41 (defines excl)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('      # expect 64 (label; truth 63)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('        # expect 8 (menu meter = 13/13 printf law)
# 3c. CMPR trio — UNMOVED pins (docs/p3-a3-fix-1.md:194); compare seat receipt lines verbatim:
#   composite c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb / 18011 B
#   capture   d5ede9bb… / 29799 B
#   canvas    0da56e92… / 12082 B
#   trio moved at seat-4 landing = wake-pack Seat-2 stop-12 ⇒ STOP-and-escalate, never retype.
# 3d. waiver header — landed tree must read 93f0e5fa (pre-land @9d9901e HEAD blob = d4382fcd…,
#     dirty worktree = 93f0e5fa…; the d4382fcd→93f0e5fa move at landing is EXPECTED — HALT
#     authorization: docs/HALT-20261130.md:11 "one disclosed commit with waiver 93f0e5fa")
git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256
#   expect 93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0 post-land
# 3e. probe v3 result line — cite seat receipt's linked-probe line VERBATIM in the consolidation
#     note. DUTY ROW (placeholder): docs/p3-probe3-audit-1.md (live sibling lane, ABSENT at
#     authoring) owns probe v3 adjudication — when tracked, read it and fold its verdict;
#     leg-0 gate `bash docs/p3-repin-426-8-closure.sh` rc!=0 = uncensused dolphin edge = STOP #37.
```

## 4. Submodule pin

```bash
git ls-tree HEAD -- external/pso-decomp
# expect 160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975 (re-verified same-turn @9d9901e)
git submodule status                                  # expect leading space (no drift), detached
```
Bump is NOT part of seat-4 — pin-bump GO trigger = `docs/p3-pr432-track-1.md` track only.

## 5. Push + readback (COMMITTED branch only)

```bash
git push origin main
git ls-remote origin refs/heads/main       # expect == local `git rev-parse HEAD` (public==local)
```

## 6. Next wake = a3-fix — `docs/p3-wake-pack-1.md` (`2230ba3`) Seat 2 row, verbatim:

> - **Goal:** flip `gxh_rgb5a3_rgba8` to V-bitrep gate truth + menu E1 pack values + `RB_CANARY_MAX` 7→8 (CA-A3-2 id 8) + E2 deviation canaries.
> - **Governing:** `docs/p3-a3fix-seat-brief-1.md` (`fe104dc`/`c620ec4`) over `docs/p3-a3-fix-1.md` + intake.
> - **Arm condition:** seat-1 batch LANDING receipt present (`git log | grep -i REPIN` latest = landing, NOT `807c1c5`-style STOP datum) and a3-fix surface disjoint from batch diff.
> - **Hard cap:** 45 min seat wall-clock → PARTIAL with stop datum; 1 event typ / cap 3.
> - **Key gate:** E2 deviation legs — TI 0.2625 / CANARY 0.6851 (4dp, >0.005 ⇒ stop-1 fallback leg), STOP-3 leg `c_flat<0.500 | c_ti>=0.500` (floor 0.500 = owner tile-pair midpoint 0.4964, STABLE/NO-FIRE); NEW stop-12: v10 batch moving CMPR trio ⇒ STOP-escalate, never retype.

## 7. Ledger ERRATA-6 — stamp ONLY on deviation

Δ0 baseline = ERRATA-5 §A (`1420448`, landed text re-read at `docs/p3-meter-ledger-1.md`:208+):
"hg3 grep **64** (truth 63), driver **42**, `gx_menu_driver.cpp` file-grep **8**" + §3 constants.
All match pre-land @`9d9901e` (re-counted above). If step 3 shows **zero** deviation ⇒ no ERRATA-6
row (landing-state-relativity: expectations, not receipts). On deviation ⇒ append ONE
`## ERRATA-6` section to `docs/p3-meter-ledger-1.md`: own-path commit, append-only, cited shas
ancestor-verified same-turn, Claims==stat — ERRATA-5 format.

## 8. Failure branch — baseline intact check (STOPPED or audit RED)

```bash
git status --porcelain | grep -c '^ M'     # expect 13 (re-verified same-turn @9d9901e)
git status --porcelain | grep '^ M'        # eyeball: same v6-baseline 13-file set (HALT memo:
                                           # "13 dirty v6-baseline files INTENTIONAL")
git status --porcelain | grep '^??'        # expect untracked build/** as found; never written
```
13-dirty set altered ⇒ STOP — that's sibling/seat damage, not this lane's to repair; escalate.

---
Discipline: zero builds; submodule untouched @`8369a016f`; all counts via `git show HEAD:<path> |
grep` (committed reads; disc never read as source); live sibling docs `p3-closure-recheck-1` /
`p3-probe3-audit-1` / README stayed out (cited read-only); own-path add exactly
docs/p3-seat4-consolidate-1.md; no -A, no amend, no push (this doc), no kanban; Scott Lowry
identity; disc paths never printed; Claims==stat: docs/p3-seat4-consolidate-1.md

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L119, L122. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
