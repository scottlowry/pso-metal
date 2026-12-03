# P3-T4SYNTH-RECHECK-2 — T4-synth precheck/wakeprep machine-claim re-tick @ HEAD `45dc950` (zero-build, committed reads only)

**Re-resolved HEAD same-turn:** `45dc950` (write-step and commit-step). Branch `main`.
ZERO-BUILD — committed reads only (`git show HEAD:` / `git ls-tree HEAD` / `git grep HEAD` / `git log -S` / `git rev-list --grep`); working tree never read as source; the six RA1 host/ leg working files never read/staged/touched; never build; submodule gitlink ls-tree same-turn, checkout NEVER touched; no `-A`/`-a`/amend/push/kanban; disc paths never printed; Scott Lowry identity.

**Context:** the tree moved past T3 / T6a / BK / era-bump (#433+#434 MERGED) since precheck `f261291` and wakeprep `9c517b6`. Every pin-anchored row in the two source docs that depended on T2/T3/BK/T6a being UNLANDED has flipped. Re-run below at committed HEAD `45dc950`.

Positive controls (known-present token grepped before absent-greps): `RB_CANARY_MAX` in `gx_menu_driver.cpp` == 2 hits; `CHECK(` in `gx_menu_driver.cpp` == 9; `spawn_canary` == 13; waiver blob present == 1; `GX_TITLE_` == 8; `GX_LOGO_BRAND` in preview.sh == 5.

| # | doc row (precheck-1 / wakeprep-1 @HEAD) | command | then | now | HOLDS/CHANGED | moved-commit |
|---|---|---|---|---|---|---|
| 1 | waiver first8 (precheck §1 P1 / wakeprep §1 waiver) | `git show HEAD:host/bringup/waiver-header.sha256 \| cut -c1-8` | `93f0e5fa` | `53e555d8` | **CHANGED** | `1040c23` P3-ERA-BUMP-PARTIAL-1 |
| 2 | gitlink external/pso-decomp (precheck §1 / wakeprep §1) | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | `1c467e8cf6f17d6f41cefca6f7f2656e34831855` | **CHANGED** | `1040c23` P3-ERA-BUMP-PARTIAL-1 |
| 3 | git grep GX_TITLE_ total (precheck §2b H-B, wakeprep stamp corrected) | `git grep -c 'GX_TITLE_' HEAD -- host/` | 0 | 8 (hg3_trial_seam.cpp) | **CHANGED** | `305c9e4` P3-T2-SEAT-1 |
| 4 | GX_TITLE_SYNTHETIC line count (precheck §1 B4) | `git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/` | 0 | 2 | **CHANGED** | `305c9e4` P3-T2-SEAT-1 |
| 5 | GX_LOGO_BRAND in preview.sh (precheck §1 P4 / wakeprep §1 P4) | `git show HEAD:host/gx/preview/preview.sh \| grep -cF 'GX_LOGO_BRAND'` | 0 | 5 | **CHANGED** | `203f05b` P3-BRANDKNOB-LAND-1 |
| 6 | INPUT_OBJS in gx_dl.mk (precheck §2b H-C) | `git show HEAD:host/gx/dl/gx_dl.mk \| grep -cF 'INPUT_OBJS'` | 0 | 4 | **CHANGED** | `baa7656` P3-T6A-LAND-1 |
| 7 | preview.sh wc -l (wakeprep §2 meters / §3 VERIFY-NOW) | `git show HEAD:host/gx/preview/preview.sh \| wc -l` | 342 | 347 | **CHANGED** | `203f05b` P3-BRANDKNOB-LAND-1 |
| 8 | hg3 truth/label (precheck §1 P2 / §3 / wakeprep §2c) | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep 'CHECK(' \| grep -vc '^[[:space:]]*#'` (truth) / `grep -c 'CHECK('` (label) | truth 63 / label 64 | truth 67 / label 68 | **CHANGED** | `eb8affe` P3-T3-SEAT-1 |
| 9 | g9_log cap @:28 (precheck §1 P2 / wakeprep §1 P2) | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` | `g9_log[256]` (cap 256) | `g9_log[512]` (cap 512) | **CHANGED** | `eb8affe` P3-T3-SEAT-1 |
| 10 | ^P3-T2-SEAT-1 anchored (wakeprep §1 P2 / §3) | `git log --all --grep='^P3-T2-SEAT-1' --oneline \| wc -l` | 0 | 1 | **CHANGED** | `305c9e4` P3-T2-SEAT-1 |
| 11 | ^P3-T3-SEAT-1 anchored (wakeprep §1 P2 / §3) | `git log --all --grep='^P3-T3-SEAT-1' --oneline \| wc -l` | 0 | 1 | **CHANGED** | `eb8affe` P3-T3-SEAT-1 |
| 12 | ^P3-BRANDKNOB-LAND-1 anchored (wakeprep §1 P4 / §2 gate) | `git log --all --grep='^P3-BRANDKNOB-LAND-1' --oneline \| wc -l` | 0 | 1 | **CHANGED** | `203f05b` P3-BRANDKNOB-LAND-1 |
| 13 | ^P3-T6A-LAND-1 anchored (wakeprep §1 P4 / §2 gate) | `git log --all --grep='^P3-T6A-LAND-1' --oneline \| wc -l` | 0 | 1 | **CHANGED** | `baa7656` P3-T6A-LAND-1 |
| 14 | tts / g9_t2_ / title_scene_instance (precheck §1 P2 / wakeprep §3) | `git grep -l 'tts'\|'g9_t2_'\|'title_scene_instance' HEAD -- host/` | 0 | tts≥1, g9_t2_ 3 files, title_scene_instance 3 files | **CHANGED** | `305c9e4` P3-T2-SEAT-1 |
| 15 | gx_logo_driver.cpp naive CHECK( (precheck §3 "driver 42") | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | 42 | 47 | **CHANGED** | `203f05b` P3-BRANDKNOB-LAND-1 |
| 16 | gx_logo_driver.cpp wc -l (wakeprep §5 prior: 1787) | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| wc -l` | 1787 | 1807 | **CHANGED** | `203f05b` P3-BRANDKNOB-LAND-1 |
| 17 | pso_input_pump_live in host/gx (wakeprep §3 VERIFY-NOW P12 law, expect 0) | `git grep -c 'pso_input_pump_live' HEAD -- host/gx` | 0 | 1 (gate-READ @gx_logo_driver.cpp:91; zero '= 1' assignments host/) | **CHANGED/SHIFT** (P12 assignment law HOLDS) | `baa7656` P3-T6A-LAND-1 |
| 18 | ls-tree host/gx/dl title entries (precheck §1 B4 / wakeprep §4 stop-13) | `git ls-tree HEAD host/gx/dl/ \| grep -c title` | 0 | 0 | **HOLDS** | — |
| 19 | gx_title_dl.h absent (precheck §2b H-A) | `git ls-tree HEAD host/gx/dl/ \| grep -c gx_title_dl.h` | absent | absent | **HOLDS** | — |
| 20 | gx_title_driver.cpp absent (precheck §2b H-B) | `git ls-tree HEAD host/gx/dl/ \| grep -c gx_title_driver.cpp` | absent | absent | **HOLDS** | — |
| 21 | GX_TITLE_SLICES absent (precheck §1 B4) | `git grep -c 'GX_TITLE_SLICES' HEAD -- host/` | 0 | 0 | **HOLDS** | — |
| 22 | GX_TITLE_EXIT absent (precheck §1 B4) | `git grep -c 'GX_TITLE_EXIT' HEAD -- host/` | 0 | 0 | **HOLDS** | — |
| 23 | gx_dl.mk `title:` count (precheck §1 P4 / wakeprep §4) | `git show HEAD:host/gx/dl/gx_dl.mk \| grep -cF 'title:'` | 0 | 0 | **HOLDS** | — |
| 24 | preview.sh title count (precheck §1 P4 / wakeprep §4) | `git show HEAD:host/gx/preview/preview.sh \| grep -c title` | 0 | 0 | **HOLDS** | — |
| 25 | Title_eng in local_assets (precheck §1 era-gate / wakeprep §4 abort-4) | `git ls-tree HEAD -r host/bringup/local_assets \| grep -c Title_eng` | 0 | 0 | **HOLDS** | — |
| 26 | RB_CANARY_MAX @:57 (precheck §1 P3=8 / wakeprep §1 P3=12) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` | 8 (precheck) / 12 (wakeprep) | 12 | **HOLDS** (matches wakeprep; precheck 8 stale) | `b21b669` P3-RC-RESEAT-2 |
| 27 | CHECK( gx_menu_driver.cpp (precheck §3=8 / wakeprep §1 P3=9) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'CHECK('` | 8 (precheck) / 9 (wakeprep) | 9 | **HOLDS** (matches wakeprep) | `b21b669` P3-RC-RESEAT-2 |
| 28 | spawn_canary lines / calls (wakeprep §2 meters) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'spawn_canary('` / `grep -oE 'spawn_canary\([0-9]' \| wc -l` | 13 / 12 | 13 / 12 | **HOLDS** | — |
| 29 | A88C5A36FCE92E31 chrome-page CHECK (wakeprep §2 meters) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'A88C5A36FCE92E31'` | 2 | 2 | **HOLDS** | — |
| 30 | gx_menu_driver.cpp wc -l (wakeprep §2: 616) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| wc -l` | 616 | 616 | **HOLDS** | — |
| 31 | exit 3 grammar in preview.sh (wakeprep §2: 9) | `git show HEAD:host/gx/preview/preview.sh \| grep -cF 'exit 3'` | 9 | 9 | **HOLDS** | — |
| 32 | gxh_dl_draw_plate anchor @gx_dl.h (precheck §2b H-B SHIFT→:107) | `git show HEAD:host/gx/dl/gx_dl.h \| grep -n 'gxh_dl_draw_plate'` | 107 | 107 | **HOLDS** | — |
| 33 | gx_dl.mk :33 `menu: $(BIN)/gx_menu` (precheck §2b H-C) | `git show HEAD:host/gx/dl/gx_dl.mk \| grep -cF 'menu: $(BIN)/gx_menu'` | 1 | 1 | **HOLDS** | — |
| 34 | gx_dl.mk :104 link row (precheck §2b H-C) | `git show HEAD:host/gx/dl/gx_dl.mk \| grep -cF '$(BIN)/gx_menu: $(OUT)/gx_menu_driver.o'` | 1 | 1 | **HOLDS** | — |
| 35 | :54 alternation 6 subjects (precheck §2b H-D / wakeprep §1 P4) | `git show HEAD:host/gx/preview/preview.sh \| sed -n '54p'` | 6 subjects | 6 subjects (`window|dl|menu|logo|logo-genuine|frames-genuine`) | **HOLDS** | — |
| 36 | gx_logo_driver.cpp call-site CHECK( (wakeprep §2: 41 UNMOVED) | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -cE '^[[:space:]]*CHECK\('` | 41 | 41 | **HOLDS** | — |
| 37 | frames 24/24·37/37·25/25 (precheck §3; runtime receipt, zero-build) | subject grep `git show HEAD:host/gx/preview/preview.sh \| grep -c 'frames-genuine'` | subject present | subject present (:54 case, rc=0 per landed receipts) | **HOLDS** (subject intact; exact counts = runtime receipts, not re-run as build) | — |
| 38 | B4 k4 / title surface still absent → k4 == 0 (precheck §1 B4) | `git ls-tree HEAD host/gx/dl/ \| grep -c title` + mk `title:` + preview title + `GX_TITLE_SYNTHETIC` | 0 | 0 (title surface absent; GX_TITLE_SYNTHETIC 2 = T2 loader, not T4) | **HOLDS** | — |

TOTALS: holds=22 changed=17 (16 hard flips + 1 SHIFT that preserves the underlying P12 assignment law)

**Net:** the dispatch gate that precheck/wakeprep left UNSATISFIED is now structurally different — T2 (`305c9e4`), T3 (`eb8affe`), BK (`203f05b`), T6a (`baa7656`) all LANDED, the era pin bumped to `1c467e8cf6` (`1040c23`), waiver retyped `93f0e5fa`→`53e555d8` (`1040c23`). What stays HOLDS: title surface still ABSENT (T4-synth not dispatched — `ls-tree` title 0, mk `title:` 0, preview title 0, GX_TITLE_SYNTHETIC 2 = T2 loader only), era-art gate 0 (`Title_eng` absent), gitlink-frozen read model intact (link now points at the bumped tip), menu-driver R-c' meters (RB_CANARY_MAX 12 / CHECK 9 / spawn 13-12 / A88C5A36 2 / 616 L), driver call-site 41, alternation 6 subjects, exit-3 grammar. P4/BK/T6a plumbing landed; T4-synth is now gated on the T6a/era bump completion + k4 receipt, not on the T2/T3/BK legs the two docs were parked behind.

README-DRIFT: **DRIFTED** — README.md :15/:36/:101 cite era pin `8369a016f` (live gitlink `1c467e8cf6`); README.md :78 cites waiver `93f0e5faa9713…` (live first8 `53e555d8`). Both claims are now false at committed HEAD. README is integrator-owned — NOT edited; integrator reconciles in place.

---

**Discipline (same-turn, NAME-LAW):** committed reads only; six RA1 host/ leg working files never read/staged/touched; never build; submodule gitlink ls-tree same-turn, checkout never touched; no `-A`/`-a`/amend/push/kanban; disc paths never printed; local_assets path-class only; Scott Lowry identity. Claims==stat: docs/p3-t4synth-recheck-2.md (1 file).
