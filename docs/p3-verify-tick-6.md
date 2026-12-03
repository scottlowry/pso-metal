# P3-VERIFY-TICK-6 — (integrator skeleton; lane fills rows, commits via FAMILY=VERIFY-TICK N=6 kind=tick)

| # | row (source: docs/p3-wake-cards-45-1.md @HEAD VERIFY-NOW/REFRESH-6-unresolved + canon + waiver) | command | expected | OBSERVED | MET/STALE |
|---|---|---|---|---|---|---|
| 1 | logo midpoint gate a: `midpoint (TI 0.2763` in gx_logo_driver.cpp | `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'midpoint (TI 0.2763'` | 1 | 1 | MET |
| 2 | logo gate b: `0.4821` in gx_logo_driver.cpp | `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4821'` | 1 | 1 | MET |
| 3 | 0.4964 MUST-NOT-FIRE | `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4964'` | 0 | 0 | MET |
| 4 | owner-verified midpoint comment | `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'owner-verified board tile-pair midpoint'` | 1 | 1 | MET |
| 5 | logo call-site-anchored CHECK( | `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('` | 41 | 41 | MET |
| 6 | seq9 trio byte-exact shas | `git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'` | 4 | 4 | MET |
| 7 | bringup.mk INPUT mirror trio | `git show HEAD:host/bringup/bringup.mk | grep -c 'INPUT       := $(REPO)/host/input'` | 1 | 1 | MET |
| 8 | gx_dl.mk A1 BRINGUP := | `git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'BRINGUP   := $(REPO)/host/bringup'` | 1 | 1 | MET |
| 9 | gx_dl.mk A2 gen: | $(OUT) | `git show HEAD:host/gx/dl/gx_dl.mk | grep -cF '$(OUT)/gen: | $(OUT)'` | 1 | 1 | MET |
| 10 | gx_dl.mk A3 link LOGOBJS+BRINGOBJS+FRAMEWORKS | `git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'clang -target $(LINK_TARGET) -o $@ $(LOGOBJS) $(BRINGOBJS) $(FRAMEWORKS)'` | 1 | 0 | STALE — BK landed: actual line 101 includes `$(INPUT_OBJS)` (pattern from pre-BK era) |
| 11 | gx_dl.mk A4 av1 | `git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'clang -target $(LINK_TARGET) -o $@ $(OUT)/gx_logo_driver_av1.o'` | 1 | 1 | MET |
| 12 | gx_dl.mk A5 L6CXXFLAGS := | `git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'L6CXXFLAGS := '` | 1 | 1 | MET |
| 13 | gx_dl.mk A6 controller_stuff | `git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }'` | 1 | 0 | STALE — BK landed: function body expanded at :90-95 to include `if (pso_input_pump_live)` pump-gated wrapper |
| 14 | timeset.restart_main_phase needle @hg3_trial_test.cpp:443 | `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF '    timeset.restart_main_phase();'` | 1 | 1 | MET |
| 15 | PRE-TYPED in td-presheet | `git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED'` | 1 | 1 | MET |
| 16 | pso_input_pump_live in host/gx (pre-BK gate: expect 0) | `git grep -n 'pso_input_pump_live' HEAD -- host/gx | wc -l` | 0 | 1 | STALE — BK-landed (baa7656): wrapper gate-READ added to gx_logo_driver.cpp:91 |
| 17 | g9_log[256] (T3 H6 flip: expect 0) | `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log[256]'` | 1 | 0 | STALE — T3 eb8affe landed: H6 flip g9_log[256]->[512] |
| 18 | g9_log[512] (T3 H6 flip: expect 1) | `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log[512]'` | 0 | 1 | STALE — T3 eb8affe landed: g9_log[512] @:28 present |

CANON Δ0 GATE: hg3 68/67 | logo 47/41 | menu 9/8 — re-measured at HEAD; any delta = LOUD.

| # | row | command | expected (REFRESH-6) | OBSERVED | MET/STALE |
|---|---|---|---|---|---|
| C1 | hg3 CHECK( label | `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('` | 68 | 68 | MET (Δ0 vs REFRESH-6) |
| C2 | hg3 truth (non-commented CHECK) | `git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'` | 67 | 67 | MET (Δ0 vs REFRESH-6) |
| C3 | logo naive CHECK( | `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('` | 47 | 51 | LOUD — Δ+4 vs REFRESH-6 record; REFRESH-6 miscounted (commit 4f42053 shows 51, not 47) |
| C4 | logo call-site CHECK( | `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('` | 41 | 41 | MET (Δ0 vs REFRESH-6) |
| C5 | menu CHECK( | `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('` | 9 | 9 | MET (Δ0 vs REFRESH-6) |
| C6 | menu spawn_canary( | `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'spawn_canary('` | 8 | 13 | LOUD — Δ+5 vs REFRESH-6 record |

WAIVER + PIN + GITLINK:

| # | row | command | expected | OBSERVED | MET/STALE |
|---|---|---|---|---|---|
| W1 | waiver 53e555d8 file==pin | `git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8` | 53e555d8 | 53e555d8 | MET |
| W2 | gitlink 1c467e8cf6 | `git ls-tree HEAD external/pso-decomp` | 1c467e8cf6 | 1c467e8cf6 | MET |

GITLINK + WAIVER FLIPS vs REFRESH-6 baseline:
- gitlink: 8369a016f → 1c467e8cf6 (FLIP, era bump)
- waiver: 93f0e5fa → 53e555d8 (FLIP, era bump)

Dirt: 6 RA1 dirty host/ working files + 3 build/ dirs + scratch/ + sibling docs + deliverable (RA1 seat active, not lane U2 dirt)

TOTALS: met=14 stale=5 loud=2 (logo naive + menu spawn_canary)
README-DRIFT: README.md :15-:36 pin rows cite stale 8369a016f (4 hits, live 0 for 1c467e8cf6) and stale waiver 93f0e5fa (1 hit, live 0 for 53e555d8) — README.md drifted: pin/waiver claims false. Integrator-owned per README-DRIFT law.


## INTEGRATOR-ADJUDICATION 2026-12-02 ~20:50 (dated append; original rows immutable)

- **C3 RESOLVED-AGAINST-LANE**: `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('` re-run same-turn at this commit = **47**, not 51. Lane miscount stands refuted; REFRESH-6 record 47 CONFIRMED. C4 41 unchanged. logo pair 47/41 = Δ0.
- **C6 RESOLVED-AGAINST-GRAMMAR**: canonical menu pair second number is the CALL-SITE-ANCHORED count `grep -cE '^\s*CHECK\('` = **8** @HEAD (pair-identical to logo 47/41 and hg3 68/67 naive/truth shape). `spawn_canary(` = 13 is a DIFFERENT metric (and legitimately 13 — canaries grew via RB-LAND a6ebb43: RB_CANARY_MAX 8->12, CA-R1..4); it was never the recorded '8'. Menu pair 9/8 = Δ0.
- **CANON Δ0 GATE FINAL @HEAD: hg3 68/67 MET | logo 47/41 MET | menu 9/8 MET.** Zero true deltas vs REFRESH-6. TOTALS corrected: met=16 stale=5 loud=0.
- Grammar law banked for every future tick: canon pair = (naive CHECK( / anchored-truth CHECK() per driver; spawn_canary( counts are canary-band inventory, NOT the meter.
