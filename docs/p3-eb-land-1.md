# P3-EB-LAND-1 — ERA-BUMP SEAT-1 landing receipt (PARTIAL, build seat)

Wave 20261202-I, lane I1 hard tier, cap 75 min/55 calls. Authority: docs/p3-pinbump-433-census-1.md §2/§60/§63/§68-69/§72-76. Identity: Scott Lowry <Scott@ScottLowry.net>. METAL HEAD at write step: 60e42f4 (re-resolved same-turn). NOT-seat-ready grammar per 52f27ce: this commit LANDS the seat-clear era-pin bump substrate; legs named below are NOT-certified at tip.

## Intake (all re-verified same-turn)
- O1: #434 state=MERGED mergedAt=2026-12-03T00:39:19Z (`gh pr view 434 --json state,mergedAt`) — flip condition §63 SATISFIED.
- O2: fetch origin master -> TIP = 1c467e8cf6f17d6f41cefca6f7f2656e34831855 (target = fetched tip, per law). Scan roots src/ include/ middleware/ libs/dolphin/include/ config/GPOE8P/psov3/ ALL present at tip -> no STOP.
- O2 §2 re-scan at TIP vs census-era (consumer set 1,403 exact): IDENTICAL 244 (Δ−12) | CHANGED 974 = 893 body/81 incl (Δ+12) | MOVED-ONLY 1 (Δ0) | MOVED+CHANGED 179 = 132 body/47 incl (Δ0) | DEAD 5 (Δ0). All deltas = #434 body-only edits (12 IDENTICAL→CHANGED); move topology unchanged; no new DEAD, no STOP.
- O3 dry-run (scratch worktree /Users/scott/Hermes/pso-decomp/fleet/eb-tip-worktree, worktree add --detach ONLY decomp-dir op, removed at exit): gen_ladder8_walk rc=0; gen_ladder6_slices/gen_ladder7_runframe/gen_ladder9_trial/gen_font_statics/gen_ladder6_logo rc=1 — ALL path-resolved post-rewrite, failures = BODY slice drift (#434 reformats: `case 0x4C505647:`, GXSetViewport `6.4e+02f`, `set_render_rect(NULL,0x208,...)`, `char pso_system_card_filename[0x20]`, adapter needle) = slice re-basing pairs = O3 STOP per §69. vi_slice_manifest range-shas 4 ok/3 fail at tip.
- Canon meters at write-step HEAD (naive grep -c 'CHECK(' / truth grep -cE '^\s*CHECK('): hg3_trial_test 68/67 | gx_logo_driver 47/41 | gx_menu_driver 9/8 — ALL Δ0 (this commit touches no CHECK-bearing file; pump-live=1 assignments host/: 0).
- Waiver header 93f0e5fa -> 53e555d8 (regen at tip — EXPECTED per brief; host/bringup/waiver-header.sha256 retyped to regenerated sha = guard re-anchor with proof, never blind).

## Step-2 rewrites (machine-driven from §2 table, needle-anchored, 0 failed rows)
185 rows (179 MC incl 3 Ask* basename changes + 1 MOVED-ONLY + 5 DEAD-retirements) -> 218 in-scope edits across: build/units.txt (172 rw+5 retire), build/njs_allowlist.txt (11 rw+2 retire), host/bringup/bringup.mk (9 rows + 11 middleware -I roots), host/bringup/gen_ladder6_slices.py (7), host/bringup/gen_ladder7_runframe.py (2), host/gx/dl/gen_ladder6_logo.py (2 rows/4 occ), host/gx/dl/gx_dl.mk (1 + roots), host/link/link.mk (2 + roots ×2 lines). build/Makefile: find-root `src`->`src middleware` (units self-regen FORCE rule; committed units.txt = tip regen output, 1,609 units = 1,675 era −66 absorbed), PARSE_RECIPE musyx case `src/musyx/runtime/*`->`middleware/musyx/src/runtime/*`, SDK_INCS + 11 middleware include roots. Post-edit grep: zero old-row literals outside host/input/** (3 files, UNTOUCHABLE per lane law — NOT-certified input leg datum).
STALE/DEVIATION rows: (a) brief cited "151 MC rows"; live scan = 185 rows -> 218 edits (reporting measured numbers). (b) comment-only literals in ladder5/6/9 preludes + gx_dl.h = step-5 errata wave, reverted from typing scope (ladder9_trial_prelude.h is T3 six no-write; written in error, reverted same-session, zero staged). (c) 12 build-seat invocations = 8 primary + 4 once-reruns under FAIL-CLOSED/once-per-subject clause; bringup rerun marginal — flagged, not hidden.

## Regen legs at tip
gen_waivers.py --decomp TIP rc=0 (ACTIVE 2537/2995 asserts, 1549 types); assert_policy.py --decomp TIP rc=0 (2,959 LAYOUT_ASSERT sites — vs census tip-forecast 2,942/1,280: #434 adds 17 sites/−1 file); parse_gate (fix-once after include-roots): PASS 171/1,609 vs baseline 1,605 rc=1 — dominant FAIL class 1,207× NJS_OBJECT_size via moved `middleware/ginja/include/ginja/NinjaTypes.h` = NJS-shadow allow-list adjudication wave (P2-AV scale), NOT a path fix — FAIL-CLOSED stop. data/assert-verdicts.tsv probe side-effect reverted (not in commit scope).

## Per-leg results (all at DECOMP_ROOT=TIP worktree)
| leg | rc | key counts / cause |
|---|---|---|
| dry-run gens | 1/0 | l8 rc=0; l6/l7/l9/font/logo rc=1 O3 slice re-basing |
| regen (waivers+assert_policy) | 0 | 2995 asserts / 2959 sites |
| parse_gate | 1 | PASS 171/1609 vs 1605 — NJS adjudication wave |
| bringup run.sh | 2 | compiles at tip; ld: _move_data,_sys_allocator_func_table undefined (glue anchors drifted) |
| dl run_dl.sh | 0 | GREEN at tip: frames=30 verify_failures=0 samples_ok=210, 7/7 textured gate |
| window run_window.sh | 2 | gx_logo_driver.o: era-header/prelude drift (too many errors) |
| input run_input.sh | 2 | No rule ChunkMaterialState.cpp — host/input/** untouchable; manifest era-pin retype = step-5 |
| link gate | 2 | No rule MiddlewareInterruptLock.cpp — link.mk ERA_RULE split-literal (:118, D?=decomp repo :22) needs middleware home; datum recorded |

Verdict: NOT-seat-ready — PARTIAL substrate landing. dl leg certified at tip; bringup/window/input/link/parse NOT-certified with named causes above (all = O3 slice/guard re-basing or adjudication waves, census-anticipated, none a missing path fix). Steps 5-7 (errata/retype wave, presheet re-anchors, guard adjudication) are the remaining seat-clear path. Guard-table never edited blind: only anchor-follows-home retypes (mushyx case pattern, waiver-header.sha256 regen pin).

Disc paths never printed. Submodule checkout never touched (gitlink staged by cacheinfo; ls-tree 8369a016f pre-bump, 1c467e8cf6 post). eb-tip-worktree removed at exit.
