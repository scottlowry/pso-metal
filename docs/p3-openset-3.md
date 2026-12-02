# P3-OPENSEET-3 — open-set scan + dark-window digest vs pin-bound anchors (ZERO-BUILD, read-only, no adoption)

**ZERO-BUILD:** no make/ninja/run.sh/binary; read-only `gh` (list/view/api only — no comment/close/create/merge); era checkout READ-ONLY (no checkout/merge/move/push; refs not fetched; object reads only); pso-metal tracked edits: this doc only. Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` untouched; sibling docs untouched; host/ (T3 seat live) untouched. Identity: Scott Lowry (Scott@ScottLowry.net). Claims==stat: docs/p3-openset-3.md (1 file).

## 0. Rollup

- **Open set (live, this turn): 1 PR** — #433 (Elias843, middleware re-org). #432 is now **MERGED** (squash `cd35f36fff`); #431 is MERGED (`18f1dbc1`).
- **Upstream tip did NOT move since last screen:** `git ls-remote origin master` in the era checkout = `cd35f36fff` (cut -c1-10), identical to the #432 squash merge and to the held-pin reference. **No band diff needed** — nothing past `cd35f36fff` exists upstream.
- Era checkout `4c1fbbdf21` is an ancestor of `cd35f36fff` (verified via `git merge-base --is-ancestor`). Era local `master` is `4c1fbbdf21` (stale, unchanged, not fetched).
- #433 head `a033e672b6` is UNCHANGED since the prescreen/precode re-binds (7821aaa2→a033e672 force-push already consumed). Base `4792e06d5a` is still 1 commit behind tip (`cd35f36fff` is its child).
- **Verdict: BUMP-HOLDS-STILL.** Do NOT bump now. Single bump at seat-clear to then-current tip, firing condition unchanged (gitlink move to `cd35f36fff`-or-later), carried as explicit seat-time GATE.

## 1. PR rows (3 newest by number: #433 / #432 / #431)

| # | Author | Title-verb | State | Mergeable | Changed-files grep for anchors (TObject.cpp\|render_util\|TTitleScene\|TextureLoad\|prs.cpp) |
|---|--------|-----------|-------|-----------|----------------------------------------------------------------------------------|
| 433 | Elias843 | "Move each middleware library into its own folder under middleware/ and build it with its own flags" (re-home/re-org) | **OPEN** (unchanged since last screen) | **CONFLICTING / DIRTY** (mergeStateStatus DIRTY) — flip vs MERGEABLE at prescreen-2 head a033e672 | **Y-PARTIAL** — only `include/pso/player/PrsTextureLoad.h` (header, 1+/1−); NO cpp anchor files: no TObject.cpp, no render_util*, no TTitleScene*, no TextureLoad.cpp, no prs.cpp. Header-only touch adjacent to the PrsTextureLoad anchor family; .cpp pins (PrsTextureLoad.cpp:46, prs.cpp:83/:91, TTitleScene.cpp:377-386) unaffected by this PR's file set |
| 432 | Elias843 | "Build the game code with -sym on and let the compiler generate the static initializers" (build-flag) | **MERGED** (squash cd35f36fff, 2026-12-02T19:40:26Z) — flip OPEN→MERGED vs prescreen-2 | N/A (merged) | **Y** — `src/pso/system/task/TObject.cpp`, `src/pso/render/render_util.cpp`, `src/pso/render/render_util_head.cpp`, `include/pso/render/render_util.h` |
| 431 | zeroz41 | "Cleanup again" (cleanup pass) | MERGED (18f1dbc1, 2026-12-01T05:13:33Z) | N/A (merged) | **Y-PARTIAL** — only `include/pso/player/PrsTextureLoad.h` (header); no cpp anchor files |

**New PRs since #433:** NONE. #433 is the highest number in the live list (top of `gh pr list --state all --limit 30`); no #434+ exists.

**Status flips on #433:** OPEN→OPEN (unchanged); MERGEABLE→CONFLICTING/DIRTY (the one live flip vs the prescreen-2 row, which carried MERGEABLE at head a033e672 — note 6be7983 recorded CONFLICTING earlier, so this is a re-affirmation of the conflict posture, not a new event); base `4792e06d5a` remains 1 behind tip (`cd35f36fff`); headRefOid `a033e672b6` unchanged. #432 OPEN→MERGED (expected — squash cd35f36fff). #431 remains MERGED.

## 2. Era checkout / upstream-tip digest

- `git ls-remote origin master` → `cd35f36fff` — **identical to the held-pin reference and to the #432 squash merge**. Upstream tip did NOT move since last screen.
- `git merge-base --is-ancestor 4c1fbbdf21 cd35f36fff` → **YES** (era checkout is ancestor of tip; no refs fetched, no checkout/merge/move).
- `git log --oneline -1 cd35f36fff` → `cd35f36fff Build the game code with -sym on … (#432)`.
- `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` (#433 base) is ancestor of tip; tip is its 1-commit child. #433 base is 1 behind tip.
- **Band diff `cd35f36fff..<tip>`: NOT RUN — tip == cd35f36fff, empty band.** Nothing past the held-pin reference exists upstream; the 6be7983 census (TObject.cpp 651→611 lines, render_util.cpp 511→525, set_cull_none :38→:103) remains the live authority for the merged delta.
- **Anchor overlap vs OUR pin-bound cites (PrsTextureLoad.cpp:46, prs.cpp:83/:91, TTitleScene.cpp:377-386):** at tip cd35f36fff, all three SURVIVE per 6be7983/9de948a (PrsTextureLoad.cpp:46 + prs.cpp:83/:91 + TitleTextures.cpp:51-53 + SystemBootInit.cpp:123 + TTitleLogo.h:12 + TTitleScene.h:31/:33 no-action rows; TTitleScene pin body :377-385→:378-386 +1). **No new delta this screen** — the SURVIVE rows are unchanged. #433's only anchor-adjacent touch is the `include/pso/player/PrsTextureLoad.h` header (not the .cpp pin), so no cpp-anchor re-verification is triggered by this scan.

## 3. Pin-bump posture

**BUMP-HOLDS-STILL** — bump-with-433-wait remains optimal; NOT superseded.

- 6be7983 (P3-432-DELTA-1): recommendation = bump-with-433-wait; do NOT bump now; single bump at seat-clear to then-current tip; firing condition gitlink move to cd35f36fff-or-later; any gitlink move = STOP-census.
- 9de948a (P3-SHIFT-STAMP-1): 2 DEAD literal needles (T3-era create_particle_controller 0x1E3→483, attract_timeout 0x4B0→1200) + splits.txt:8031→8018 (-13) + +1-line shifts (TTitleScene pin body :377-385→:378-386) + SURVIVE no-action rows (PrsTextureLoad.cpp:46, prs.cpp:83/:91, TTitleScene.cpp:377-386, TitleTextures.cpp:51-53, SystemBootInit.cpp:123, TTitleLogo.h:12, TTitleScene.h:31/:33) + item-7 guard re-verification carried as explicit seat-time GATE (37/53 #430, 15/53 #431 — never green this lane).
- This scan confirms the premise: tip == cd35f36fff (unchanged), #433 still OPEN/CONFLICTING/DIRTY, base 1 behind tip, head unchanged. The bump recipe's firing condition (gitlink move to cd35f36fff-or-later) is now satisfiable at seat-clear, but the seat-clear gate (wait for #433 to die/rebase) remains the operative constraint — do NOT bump now.
- #432's merge does NOT lift the wait: #432 is already the pin reference (cd35f36fff); #433's middleware re-home would re-home the era paths the pinbump machinery cites, so the same HOLD-STILL premise (6be7983) and the same shift-stamp rows (9de948a) carry forward unchanged.

## 4. Verdict line

**BUMP-HOLDS-STILL** — pin `8369a016f` stays HELD. Do NOT bump. Single bump at seat-clear to then-current tip (firing condition: gitlink move to cd35f36fff-or-later); item-7 guard re-verification carried as explicit seat-time GATE; no new commits since cd35f36fff; #433 OPEN/CONFLICTING/DIRTY, base 4792e06d5a 1 behind tip, head a033e672b6 unchanged; cpp anchors (PrsTextureLoad.cpp:46, prs.cpp:83/:91, TTitleScene.cpp:377-386) SURVIVE at tip per 6be7983/9de948a.

## 5. Errata rows

1. **#433 conflict status is re-affirmation, not a new event** — 6be7983 recorded CONFLICTING earlier; prescreen-2 recorded MERGEABLE at a033e672 (stale/inherited); current gh output = CONFLICTING/DIRTY. The flip is MERGEABLE→CONFLICTING vs the prescreen-2 row only.
2. **#432 merged** — OPEN→MERGED vs prescreen-2. Squash commit cd35f36fff == upstream tip. Anchor-overlap Y confirmed by live changed-files grep (TObject.cpp + render_util.cpp/head.cpp + render_util.h).
3. **#431 merged** — unchanged state; anchor-adjacent header-only touch (PrsTextureLoad.h).
4. **#433 header-only anchor-adjacent touch is PARTIAL Y, not full** — the cpp pins are unaffected; the header is adjacent to the PrsTextureLoad family but is not one of the three pin-bound cpp cites.
5. **No new PRs since #433** — the live list tops out at #433.
6. **Band diff skipped** — tip == cd35f36fff; band is empty. 6be7983 remains the live authority for the merged delta (TObject.cpp 651→611, render_util.cpp 511→525).
7. **No full re-census of #433's 1,130 files this turn** — only the changed-files anchor grep was run (task scope). The 60/94 anchor-surface touch count from the prescreen-2 row is NOT re-derived at a033e672 and is NOT carried as live authority; only the 5-anchor grep is reported live.
