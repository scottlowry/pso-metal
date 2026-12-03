# P3-GITLINK-ROWS-2 — 1c467e8cf6 (era-pin flip re-measure of R4)

**Lane:** R4-L2 (easy) — pso-metal gitlink-rows era-flip errata, wave 20261202. HARD CAP 25 min / 30 calls, ZERO-BUILD, read-only. FAMILY=GITLINK-ROWS N=2.

**Trigger:** R4 (`docs/p3-gitlink-rows-1.md`) measured 188 rows @ OLD pin `8369a016f5f2ca900945c77e2c43a31989e13975` (58 STALE / 130 HOLDS). Era bumped to `1c467e8cf6f17d6f41cefca6f7f2656e34831855` (commit `1040c23`, PARTIAL substrate). Re-measure the 58 STALE rows + SPOT 10 HOLDS at the new tree.

**Method (errata freshness law, re-grep every row, full paths @ HEAD):**
- gitlink: `git ls-tree HEAD external/pso-decomp` → `160000 commit 1c467e8cf6f17d6f41cefca6f7f2656e34831855` (was `8369a016f`). **The flip is at the gitlink pointer.**
- `git grep -E '8369a016f' HEAD -- docs/ host/ '*.mk' scripts/'` → **1346 occurrences STILL @ HEAD** (0 of the 58 rows had their pin text rewritten).
- `git grep -E '1c467e8cf6' HEAD` → **2** in `docs/p3-eb-land-1.md` (integrator land note) + **10** in `docs/p3-wake-cards-refresh-6.md` (sibling lane already re-anchored @ new era).
- Each row re-read via `git show HEAD:<file> | sed -n '<line>p'`; line numbers stable (ERA bump did not touch these docs).

**HEADs observed:** write-step `1040c237cd3bd1dc1c7a00f5188904d2402a3abd` · commit-step `88859c221aa9af3b2441121cbea257fd6f99cb85` (sibling `P3-SREF4-FIX` landed mid-session; gitlink + all measured lines stable across both). Commit `fb880ea`, FILES-CHANGED = `docs/p3-gitlink-rows-2.md` only.

**Flip rule:** FLIPPED = row asserts the *current* gitlink/era pin = `8369a016f` as a present-tense state claim (pin moved → claim false). FURTHER-STALE = row cites `8369a016f` as a *live era anchor* (file:line @pin, `git show 8369a016f:<path>`, pin-body ranges, object-level "EXACT at pin") — anchor moved to `1c467e8cf6`; re-verification blocked (submodule read-only, never checked out). HOLDS = row cites `8369a016f` as a *historical* fact (past band, past verification record, git ancestry, pin-drift table, same-turn discipline boilerplate) — unaffected by the pin move.


## PART A — the 58 STALE rows re-measured

| # | file:line | then @8369a016f | NOW @1c467e8cf6 | class |
|---|------|------|------|------|
| 6 | docs/p3-285flip-1.md:83 | pin-drift table "6b38b53837→8369a016f" | unchanged (historical drift table) | HOLDS |
| 7 | docs/p3-285flip-1.md:99 | TWindowMessageLog.cpp:122-131 @8369a016f | anchor→1c467e8cf6; re-verify blocked | FURTHER-STALE |
| 14 | docs/p3-286flip-1.md:74 | pin-drift "6b38b53837→8369a016f" | unchanged | HOLDS |
| 17 | docs/p3-286flip-1.md:139 | era ctor :25-59 store law @8369a016f | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 18 | docs/p3-286flip-1.md:149 | era TAdScrollWinGC.cpp:73-101 @8369a016f | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 23 | docs/p3-432-delta-1.md:3 | "Pin 8369a016f... stays HELD" | gitlink moved → 1c467e8cf6 | FLIPPED |
| 24 | docs/p3-432-delta-1.md:11 | git log 8369a016f..cd35f36fff = 6 commits | unchanged (historical delta) | HOLDS |
| 25 | docs/p3-432-delta-1.md:15 | Band 8369a016f..cd35f36fff = 6 commits | unchanged | HOLDS |
| 26 | docs/p3-432-delta-1.md:19 | table header "pin 8369a016f | Δ vs pin" | unchanged | HOLDS |
| 28 | docs/p3-432-delta-1.md:58 | PrsTextureLoad.cpp:46 @8369a016f SURVIVES | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 29 | docs/p3-432-delta-1.md:59 | prs.cpp:83/:91 @8369a016f SURVIVES | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 30 | docs/p3-432-delta-1.md:60 | TTitleScene.cpp pin body :377-385 @8369a016f | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 31 | docs/p3-432-delta-1.md:68 | "PIN-BOUND @6b38b53837, NOT 8369a016f cites" | unchanged (pin-BOUND to 6b38b53837) | HOLDS |
| 33 | docs/p3-432-delta-1.md:82 | "NO row fires now: pin stays HELD; bump defers" | bump FIRED (gitlink moved) | FLIPPED |
| 34 | docs/p3-432-delta-1.md:83 | verification via git show 8369a016f:<path> | unchanged (historical method record) | HOLDS |
| 35 | docs/p3-432-delta-1.md:87 | pin 8369a016f @:361 → successor cd35f36fff @:362 | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 36 | docs/p3-432-delta-1.md:91 | pin 8369a016f @:334 → successor cd35f36fff @:335 | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 37 | docs/p3-432-delta-1.md:97 | pin 8369a016f → successor cd35f36fff | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 38 | docs/p3-432-delta-1.md:133 | pin 8369a016f → tip cd35f36fff | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 46 | docs/p3-432-sym-impact-1.md:46 | git show 8369a016f:linked_units.txt (22 TUs) | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 50 | docs/p3-433-census-1.md:18 | "Pin 8369a016f ancestor of both heads" | unchanged (git ancestry) | HOLDS |
| 53 | docs/p3-433-census-1.md:270 | "builds against HELD pin 8369a016f, gitlink untouched" | gitlink moved → 1c467e8cf6 | FLIPPED |
| 72 | docs/p3-title-naming-evidence-1.md:30 | git grep -nw 8369a016f -e F31 → GBAJoyBoot.c:267 | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 73 | docs/p3-title-naming-evidence-1.md:31 | git show 8369a016f:symbols.txt grep __vt__ | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 74 | docs/p3-title-naming-evidence-1.md:32 | git show 8369a016f:GBAJoyBoot.c | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 75 | docs/p3-title-naming-evidence-1.md:37 | git grep -nw 8369a016f -e __GBAX01 | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 76 | docs/p3-title-naming-evidence-1.md:40 | git show 8369a016f:__gba.h | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 77 | docs/p3-title-naming-evidence-1.md:44 | git grep -nw 8369a016f -e F33 | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 78 | docs/p3-title-naming-evidence-1.md:49 | git grep -nw 8369a016f -e F35 | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 79 | docs/p3-title-naming-evidence-1.md:54 | git grep -nw 8369a016f -e F37 | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 80 | docs/p3-title-naming-evidence-1.md:63 | git show 8369a016f:symbols.txt __vt__ | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 81 | docs/p3-title-naming-evidence-1.md:64 | git show 8369a016f:GBAJoyBoot.c | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 82 | docs/p3-title-naming-evidence-1.md:65 | git show 8369a016f:__gba.h | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 91 | docs/p3-upstream-prescreen-1.md:28 | "#430 v8 band 8369a016f→da80bba99" | unchanged (historical band) | HOLDS |
| 92 | docs/p3-upstream-prescreen-1.md:42 | "v8 bump 8369a016f→da80bba99 (#430)" | unchanged | HOLDS |
| 102 | docs/p3-wake-cards-45-1.md:189 | stamp "submodule 8369a016f untouched" | unchanged (same-turn stamp record) | HOLDS |
| 103 | docs/p3-wake-cards-45-1.md:213 | stamp "Gitlink 8369a016f HELD ls-tree" | unchanged (same-turn stamp record) | HOLDS |
| 112 | docs/p3-wake-cards-8-13.md:84 | "all EXACT at pin 8369a016f (object-level)" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 114 | docs/p3-wake-cards-8-13.md:108 | EXPECTED-AT-LANDING gitlink 8369a016f | expected pin moved → 1c467e8cf6 | FLIPPED |
| 117 | docs/p3-wake-cards-8-13.md:150 | "SG-1 CONFIRMED object-level at pin 8369a016f" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 118 | docs/p3-wake-cards-8-13.md:168 | "does NOT exist at pin 8369a016f; real file is…" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 132 | docs/p3-wake-pack-1.md:335 | git show 8369a016f:TTitleScene.cpp ranges | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 156 | host/bringup/gen_ladder6_slices.py:86 | "S4 h2g retired @8369a016f" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 159 | host/bringup/gen_ladder9_trial.py:191 | "TitleTextures.cpp:51-53 @8369a016f" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 163 | host/bringup/hg3_trial_seam.cpp:76 | "era decl … @8369a016f" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 164 | host/bringup/hg3_trial_seam.cpp:263 | "free @8369a016f — era TParticleCtrl.h:89" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 166 | host/bringup/include/dolphin/mtx.h:2 | "era SoundRequests.h:5 @8369a016f" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 167 | host/bringup/include/dolphin/mtx/GeoTypes.h:12 | "era-verbatim @8369a016f GeoTypes.h:11-23" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 171 | host/bringup/include/ladder7_run_prelude.h:336 | "era TParticleCtrl.h:86/:87/:89 @8369a016f" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 172 | host/bringup/include/ladder9_trial_prelude.h:100 | "TTitleScene.h:28-40 @8369a016f" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 174 | host/bringup/include/ladder9_trial_prelude.h:193 | "era NinjaTypes.h @8369a016f:14-17" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 175 | host/bringup/ladder7_seam.cpp:185 | "free @8369a016f — era CameraCapture.h:74" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 176 | host/bringup/ladder7_test.cpp:285 | "free @8369a016f — era TParticleCtrl.h:86" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 177 | host/gx/dl/ladder6_logo_prelude.h:28 | "era MainPhase.h:12-16 @8369a016f" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 180 | host/gx/vi_branch_driver.c:42 | "era @8369a016f ControllerInput.h:52" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 182 | host/gx/vi_era_harness.h:49 | "era @8369a016f ControllerInput.h:52" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 186 | host/input/include/pso_input.h:69 | "era @8369a016f ControllerInput.h:49" | anchor→1c467e8cf6; blocked | FURTHER-STALE |
| 187 | host/input/input.mk:25 | "era @8369a016f ChunkMaterialState.h:4" | anchor→1c467e8cf6; blocked | FURTHER-STALE |

## PART B — SPOT 10 HOLDS rows re-measured

| # | file:line | then @8369a016f | NOW @1c467e8cf6 | class |
|---|------|------|------|------|
| H1 | docs/HALT-20261130.md:4 | "Submodule detached @8369a016f" (frozen @b591551) | unchanged (historical snapshot) | HOLDS |
| H2 | docs/STATUS.md:46 | "Decomp pin held at 8369a016f (gitlink, verified)" | gitlink moved → 1c467e8cf6 | FLIPPED |
| H3 | docs/p3-432-delta-1.md:1 | title "vs the held pin 8369a016f" | unchanged (doc title) | HOLDS |
| H4 | docs/p3-432-prescreen-1.md:7 | method "gitlink untouched @8369a016f5f2…" | unchanged (same-turn discipline) | HOLDS |
| H5 | docs/p3-433-census-1.md:5 | method "gitlink stays 8369a016f5f2…" | unchanged (same-turn discipline) | HOLDS |
| H6 | docs/p3-waiver-audit-1.md:11 | method "Submodule READ-ONLY @8369a016f" | unchanged (same-turn discipline) | HOLDS |
| H7 | docs/p3-wake-pack-1.md:13 | stamp "gitlink HELD @8369a016f same-turn" | unchanged (same-turn stamp) | HOLDS |
| H8 | docs/p3-wakepack-97-stamp-1.md:9 | stamp "gitlink 8369a016f HELD ls-tree same-turn" | unchanged (same-turn stamp) | HOLDS |
| H9 | docs/p3-wave5-audit-1.md:3 | audit scope "gitlink ls-tree same-turn @d0b7fd5" | unchanged (past-HEAD scope) | HOLDS |
| H10 | host/bringup/hg3_heap_supply.cpp:6 | "@new 8369a016f: pair DELETED tree-wide" | anchor→1c467e8cf6; blocked | FURTHER-STALE |


## TOTALS
- **STALE re-measured (58):** FLIPPED 4 · HOLDS 12 · FURTHER-STALE 42 = 58
- **HOLDS spot (10):** FLIPPED 1 · HOLDS 8 · FURTHER-STALE 1 = 10
- **Combined (68):** FLIPPED 5 · HOLDS 20 · FURTHER-STALE 43 = 68
- **Finding:** the flip is wholesale at the gitlink (`8369a016f`→`1c467e8cf6`, ls-tree @HEAD). None of the 58 rows had their in-text pin rewritten (1346 `8369a016f` cites remain @ HEAD); the 4 present-tense current-state rows + STATUS.md:46 now assert a pin that no longer exists, and the 43 live-era-anchor rows need re-verification at `1c467e8cf6` (blocked — submodule read-only, never checked out). Sibling `docs/p3-wake-cards-refresh-6.md` already re-anchored 10 cites to `1c467e8cf6`.

## README-DRIFT (owner law 2026-12-02 #14)
- **README.md DRIFTED.** Lines 15, 101, 127 still read "era pin `8369a016f` HELD … single era-pin bump … IN FLIGHT"; gitlink is now `1c467e8cf6` → the "HELD / IN FLIGHT" claim is false (bump fired in `1040c23`).
- **docs/STATUS.md:46** (row H2) carries the same stale "held at 8369a016f" claim.
- Integrator lands the README/STATUS fix; this lane does not edit README or STATUS.md (brief does not name them).

Claims==stat: docs/p3-gitlink-rows-2.md (1 file).
