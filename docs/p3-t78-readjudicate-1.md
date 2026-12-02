# P3-T78-READJUDICATE-1 — T78 broken/shift rows → chain-rung map (docs only, ZERO-BUILD, authored 2026-12-01)

Purpose: the 105-row post-landing inventory (`docs/p3-t78-postland-1.md` at `67efe13`) was measured
PRE-a3-fix at HEAD `521b458` (0 code deltas, 5 docs-only commits since). Since then: a3-fix LANDED
(E1 `3f453c7` + E2 `aad13b8`), T9c-staleness (`4bb3ab4`) convicted the phantom filename `_Scenes.cpp`
(real: `TAdMultiChgGameModeGC_Scenes.cpp` at pin), R-c is landing this moment, and sibling docs landed
(T7/T8/T9a/T6b/T9b arm cards all present at live HEAD). This map is the **T7/T8 wake's consumption key**:
it re-checks **15 rows** (the consolidate §4 typed-form spot-checks) instead of 105.

Discipline: committed reads only (`git show HEAD:` / `git ls-tree` / `git cat-file` / `git grep HEAD` /
era reads object-level via `git -C external/pso-decomp show 8369a016f:<path>` — checkout untouched,
gitlink `8369a016f` never moved); working tree never read as source; sibling docs cited read-only,
never staged; no builds; disc paths never printed; local_assets path-class only; Scott Lowry identity.
Write-step HEAD re-resolved same-turn; commit-step HEAD re-resolved same-turn at commit.

## Verdict up front — T78-MAP-COMPLETE

**43 rows mapped** (38 BROKEN + 5 SHIFT), per-gate sums in §1; **0 UNMAPPED**. R-c NOT landed at live
HEAD (no `P3-RC-RESEAT` landing commit — only `P3-RC-PLAYBOOK-1` docs doc `006053b`). T6b-staleness
(`docs/p3-t6b-staleness-1.md`) NOT landed at live HEAD — IN-FLIGHT, cross-check deferred (§5).

**10 of the 15 consumption-key rows are BROKEN at live HEAD** (all the typed-form spot-checks that are
landed-text needles; the 5 CONFIRMED ones are expect-0/baseline rows). R-c gate (menu 14/14) is 2 rows;
T3 gate (carrier/cap) is 5 rows; 285/286-flip gate is 2; T6b-own gate is 2; T7-own gate is 11;
T8a-own gate is 7; T8b-own gate is 4; T8c-own gate is 5; never-local gate is 5. **T2 / BK / T6a /
supply-footage flip ZERO of the 43 rows** — they are not T7/T8 gates (T2 = gen glue, BK = brand-knob
preview.sh, T6a = gx_dl link, supply-footage = owner footage; none of the T7/T8 needles flip at those
rungs; the named rungs R-c/T3/T6b-own/T7-own/T8a-own/T8b-own/T8c-own/never-local carry the map).

## §1. Per-gate map — the 43 rows

Gates: **R-c** (menu printf 14/14; R-c landed = menu 13→14) · **T3** (hg3 carrier + cap 512; T3 landed =
label 68/truth 67, g9_log 512, prelude TTitleMenu ≥1) · **285/286-flip** (pump flip CODE; input-live seat
— not in the task's named rung set, named honestly) · **T6b-own** (update_title_prompt ≥1) · **T7-own**
(T7 seat: handle_cursor_input, L1/L2, typed-form needles, test {97}) · **T8a-own** (T8a seat: alpha trio,
run_task, seam counters) · **T8b-own** (T8b seat: 4-handler, MAIN_PHASE_MODEM_CHECK) · **T8c-own**
(T8c seat: counted mints, T9a marker) · **never-local** (waiver/dirt/arm-cards/ERRATA-6/bringup.mk —
landed already or line-drift; no rung flips them). `◎15` = row is one of the 15 consumption-key
typed-form spot-check rows (§4). Live values re-grepped at write-step HEAD `006053b` (same-turn, §6).

### R-c gate (2 rows)

| # | source | expected | live HEAD | verdict | ◎15 |
|---|---|---|---|---|---|
| 8 | §1 T7 meter | menu printf 14/14 | **13/13** (proxy; file-grep 8 naive / 7 call-site; R-c unlanded) | BROKEN | |
| 37 | §1F menu ≠14/14 | 14/14 | **13/13** (R-c unlanded) | BROKEN | |

### T3 gate (5 rows)

| # | source | expected | live HEAD | verdict | ◎15 |
|---|---|---|---|---|---|
| 1 | §1 T7 P2 prelude | TTitleMenu ≥1 | **0** | BROKEN | |
| 2 | §1 T7 P2 seam | g9_log cap 512 | **256** (seam :28; prelude :173) | BROKEN | |
| 9 | §1 T7 meter | g9_log cap 512 | **256** (seam :28) | BROKEN | |
| 23 | §3 T78 §3 T3 landed | cap 512 + TTitleMenu ≥1 | cap **256**; prelude **0** | BROKEN | |
| 38 | §1F g9_log cap ≠512 | 512 | **256** (seam :28) | BROKEN | |

### 285/286-flip gate (2 rows)

| # | source | expected | live HEAD | verdict | ◎15 |
|---|---|---|---|---|---|
| 3 | §1 T7 P3 | ≥1 under host/input ONLY; papers 229ec69/056129a ancestors | **0 hits**; papers ancestors YES | BROKEN | |
| 24 | §3 T78 §3 285/286 flip CODE | ≥1 under host/input ONLY | **0** sites | BROKEN | |

### T6b-own gate (2 rows)

| # | source | expected | live HEAD | verdict | ◎15 |
|---|---|---|---|---|---|
| 4 | §1 T7 P4 | update_title_prompt ≥1 | **0** | BROKEN | |
| 25 | §3 T78 §3 T6b landed | ≥1 + T6b landed stub/counter blocks | **0** | BROKEN | |

### T7-own gate (11 rows)

| # | source | expected | live HEAD | verdict | ◎15 |
|---|---|---|---|---|---|
| 5 | §1 T7 P6 test | pso_input_key_report({97},1) ≥1 | **0** | BROKEN | ◎15 |
| 6 | §1 T7 P7 typed-form-blind | every needle count==1 | all **0** | BROKEN | |
| 7 | §1 T7 meter | hg3 truth 63→80+n286 (post-T7) | **63 truth / 64 label** (grep -c CHECK( = 64) | BROKEN | |
| 10 | §1 T7 L1/L2 gen needles | ≥1 each | all **0** | BROKEN | |
| 11 | §2 T8 stacked-after law | all green | P2/P3/P4 FAIL | BROKEN | |
| 12 | §2 T8a gen handle_cursor_input | ≥1 | **0** | BROKEN | |
| 15 | §2 T8 typed-blind | every [after-T7] quote-needle ==1 | all **0** | BROKEN | |
| 27 | §3 T78 §4 0x54100 gen | ≥1 | **0** | BROKEN | ◎15 |
| 28 | §3 T78 §4 0x40042309 gen | ≥1 | **0** | BROKEN | ◎15 |
| 29 | §3 T78 §4 cursor = 3 gen | ≥1 | **0** | BROKEN | ◎15 |
| 30 | §3 T78 §4 {97} test | ≥1 | **0** | BROKEN | ◎15 |

### T8a-own gate (7 rows)

| # | source | expected | live HEAD | verdict | ◎15 |
|---|---|---|---|---|---|
| 13 | §2 T8b gen new TScreenFadeOut(tl_fade, queue_destruction_and_cleanup); | ==1 | **0** | BROKEN | |
| 16 | §2 T8a gen alpha trio | ≥3 | **0** | BROKEN | ◎15 |
| 17 | §2 T8a gen TScreenFadeOut::run_task | ≥1 | **0** | BROKEN | ◎15 |
| 18 | §2 T8a seam g9_fade_cb|g9_fade_alpha | ≥2 | **0** | BROKEN | ◎15 |
| 31 | §3 T78 §4 T8a alpha trio | ≥3 | **0** | BROKEN | ◎15 |
| 32 | §3 T78 §4 T8a run_task | ≥1 | **0** | BROKEN | ◎15 |
| 33 | §3 T78 §4 T8a seam | ≥2 | **0** | BROKEN | ◎15 |

### T8b-own gate (4 rows)

| # | source | expected | live HEAD | verdict | ◎15 |
|---|---|---|---|---|---|
| 14 | §2 T8c gen enter_chg_game_mode|enter_game_mode_change|request_change_game_mode|open_keyboard | ≥4 | **0** | BROKEN | |
| 19 | §2 T8b pmf order + MAIN_PHASE_MODEM_CHECK | B-2 intake | **0** | BROKEN | |
| 34 | §3 T78 §4 T8b 4-handler gen | ≥4 | **0** | BROKEN | ◎15 |
| 35 | §3 T78 §4 T8b MAIN_PHASE_MODEM_CHECK | ≥1 | **0** | BROKEN | ◎15 |

### T8c-own gate (5 rows)

| # | source | expected | live HEAD | verdict | ◎15 |
|---|---|---|---|---|---|
| 20 | §2 T8c p9_counted_scene_mint | ≥4 arms 5/6/21/3 | **0** | BROKEN | |
| 21 | §2 T8c T9a marker p9_counted_scene_mint(5) | present | **0** | BROKEN | |
| 22 | §2 T8 meter T8a+3/T8b+3/T8c+2; terminal 103/104 | deltas authoritative | NOT landed — hg3 still 63/64 | BROKEN | |
| 26 | §3 T78 §3 leg-to-leg chain (T8a→T8b→T8c) | needle count==1 | all **0** | BROKEN | |
| 36 | §3 T78 §4 T8c p9_counted_scene_mint | ≥4 | **0** | BROKEN | ◎15 |

### never-local gate (5 rows — SHIFT)

| # | source | expected | live HEAD | verdict | ◎15 |
|---|---|---|---|---|---|
| 39 | §3 T78 waiver | landed d4382fcd→93f0e5fa | **93f0e5fa…** (v8 landed; errata-applied) | SHIFT→CONFIRMED | |
| 40 | §3 T78 dirt | 13 M → 0 M | **0 M** + 5 named untracked build dirs + scratch/ (6th, flagged) | SHIFT→CONFIRMED | |
| 41 | §4 wake-pack arm cards | T7 arm card landed since write-turn | **all 5 landed** (T7/T8/T9a/T6b/T9b present at live HEAD) | SHIFT→RETYPE | |
| 42 | §4 wake-pack §9.3 ERRATA-6 stale row | ERRATA-6 landed 00d449e | **STALE→CONFIRMED** (0 M; 00d449e ancestor YES) | SHIFT→CONFIRMED | |
| 43 | §2 T8 bringup.mk :308/:320 vs :60-81 | line-disjoint | **NOT exact** — :308/:320 = ladder5 tex guard block; prs_glue guard block = :80-90; T8 zone :60-81 spans mkdir block (:61) + prs_glue rule start (:80) — adjacent, not line-disjoint | SHIFT (re-anchor at seat HEAD) | |

### Per-gate sums (exact)

| gate | rows | BROKEN | SHIFT |
|---|---|---|---|
| R-c | 2 | 2 | 0 |
| T3 | 5 | 5 | 0 |
| 285/286-flip | 2 | 2 | 0 |
| T6b-own | 2 | 2 | 0 |
| T7-own | 11 | 11 | 0 |
| T8a-own | 7 | 7 | 0 |
| T8b-own | 4 | 4 | 0 |
| T8c-own | 5 | 5 | 0 |
| never-local | 5 | 0 | 5 |
| **TOTAL** | **43** | **38** | **5** |

T2 / BK / T6a / supply-footage / T9a: **0 rows** each — they are not T7/T8 gates. T9a is the wake's
NEXT chain leg (T8c green ⇒ arm T9a), not a flip rung for these rows.

## §2. RETYPE rows (a3-fix flipped; live values, same-turn)

| # | source | pre-a3fix cite | live HEAD (006053b) | flip rung |
|---|---|---|---|---|
| R1 | §4 wake-pack §9.3 | `RB_CANARY_MAX | still 7 @b14dbad (gx_menu_driver.cpp :57) — a3-fix NOT landed` | **`#define RB_CANARY_MAX 8` @:57** (post-E1 `3f453c7`; bands 1-5 R-a, 6-7 R-b, 8 CA-A3-2) | a3-fix E1 (landed) |
| R2 | §4 wake-pack §9.3 | `arm cards: T7 present; T8/T9a/T6b/T9b ABSENT` | **all 5 present** (`git ls-tree` HEAD: `docs/p3-t7-arm-1.md`, `docs/p3-t8-arm-1.md`, `docs/p3-t9a-arm-1.md`, `docs/p3-t6b-arm-1.md`, `docs/p3-t9b-arm-1.md` all `100644`) | sibling doc landings (not a3-fix) |

No other row in the 43 was flipped by a3-fix: menu leg-count stays 13/13 (values only), menu file-grep
CHECK stays 8 naive / 7 call-site, driver stays 42/41 (E2 = comment insert, +7 lines → 1787), hg3 stays
64/63, g9_log stays 256, spawn_canary 9/8 (ids 1-8), A88C5A36 stays 0.

## §3. PHANTOM-NAME correction row (_Scenes.cpp → TAdMultiChgGameModeGC_Scenes.cpp)

Postland doc §2 T8 era row (F10 swap machine) and §5 open-item cite `_Scenes.cpp :299-303/:340-341/:492-507`.
`_Scenes.cpp` does not exist at pin `8369a016f` (convicted by T9c-staleness `4bb3ab4` row 6). Real path:
`src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp`. Line-cites re-verified same-turn at pin:

- `:299-303` `open_select_game_mode_scene()` — `multi_chg_game_mode_state = 5` @:301 ✓ (state 5)
- `:340-341` `case 5:` → `game_mode_scene_instance = new TAdSelectGameModeGC(tl_01);` ✓
- `:492-507` `run_game_mode_select_frame()` — case 1 `queue_destruction()` @:498, state 2 →
  `TAdMultiChgGameModeGC::create_mode_scene()` @:504 ✓ (F10 swap machine; queue_destruction :498;
  state 2 → create_mode_scene)

Correction (1-for-1): every T78-family cite of `_Scenes.cpp` reads `src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp`
at pin `8369a016f`. No other postland-doc row cites `_Scenes.cpp` (checked §1–§5; only §2 T8 F10 era row
and §5 open-item).

## §4. The 15-row consumption key (typed-form spot-checks)

The wake re-checks these 15 rows instead of 105. All 15 are consolidate `docs/p3-t78-consolidate-1.md` §4
typed-form spot-check commands; 10 BROKEN at live HEAD, 5 CONFIRMED:

| # | needle | cmd form | live HEAD | verdict | flip rung |
|---|---|---|---|---|---|
| 1 | T7 0x54100 gen | `grep -cF 'play_sound_effect(0x54100'` | **0** | BROKEN | T7-own |
| 2 | T7 0x40042309 gen | `grep -cF 'play_sound_effect(0x40042309'` | **0** | BROKEN | T7-own |
| 3 | T7 cursor = 3 gen | `grep -c 'cursor = 3'` | **0** | BROKEN | T7-own |
| 4 | T7 {97} test | `grep -cF 'pso_input_key_report({97},1)'` | **0** | BROKEN | T7-own |
| 5 | T7 {95} test | `grep -cF '{95}'` | **0** (expect 0) | CONFIRMED | — |
| 6 | T7 0x20000000 test | `grep -c '0x20000000'` | **0** (expect 0) | CONFIRMED | — |
| 7 | T7 exit(9) test | `grep -c 'exit(9)'` | **5** (≥1) | CONFIRMED | — |
| 8 | T8a alpha trio gen | `grep -cE 'this->alpha \\+= 8\\.0f;|this->alpha = 255\\.0f;|suspend_update\\(\\);'` | **0** (≥3) | BROKEN | T8a-own |
| 9 | T8a twin zero-grep | `grep -cE 'step_fade_opacity_(increase|decrease)|init_fadeout_state|screen_fade_controller'` | **0** (expect 0) | CONFIRMED | — |
| 10 | T8a run_task gen | `grep -c 'TScreenFadeOut::run_task'` | **0** (≥1) | BROKEN | T8a-own |
| 11 | T8a seam g9_fade | `grep -cE 'g9_fade_cb|g9_fade_alpha'` | **0** (≥2) | BROKEN | T8a-own |
| 12 | T8b 4-handler gen | `grep -cE 'enter_chg_game_mode|enter_game_mode_change|request_change_game_mode|open_keyboard'` | **0** (≥4) | BROKEN | T8b-own |
| 13 | T8b MAIN_PHASE_MODEM_CHECK gen | `grep -c 'MAIN_PHASE_MODEM_CHECK'` | **0** (≥1) | BROKEN | T8b-own |
| 14 | T8c mint gen | `grep -c 'p9_counted_scene_mint'` | **0** (≥4) | BROKEN | T8c-own |
| 15 | T8c roster gen | `grep -c 'p9_fail_loud_mode_scene'` | **4** (baseline; 26→22 NOT landed) | CONFIRMED (baseline) | — |

Note: rows 4 and 11 each have a sibling postland row (§1 T7 P6 {97} and §3 T78 §4 {97}; §2 T8a seam and
§3 T78 §4 seam) — the map counts them once per source-doc row (38 BROKEN across 105 postland rows);
the 15-row key is the distinct typed-form spot-check set, so the key sum is 15, not 38.

## §5. Cross-check: docs/p3-t6b-staleness-1.md

**IN-FLIGHT — not present at live HEAD** (`git ls-tree HEAD docs/p3-t6b-staleness-1.md` → empty; sibling-owned
box, may be landing). No row here derives T6b-own gate values from that doc; all T6b-own rows re-grepped
live (P4 update_title_prompt = 0; §3 T6b landed = 0). Sibling `docs/p3-t9c-staleness-1.md` (`4bb3ab4`)
IS landed and is cited for the phantom-name correction (§3). Sibling `docs/p3-bkt6a-hunkretype-1.md`
(`1cc22a8`) and `docs/p3-wake-cards-45-1.md` (`b4f8aed`) are cited for rung-order/collision context.

## §6. Counts + provenance

- Needle rows re-grepped: **105** (postland inventory, pre-a3fix) — 38 BROKEN + 5 SHIFT = **43 mapped**
  per §1 gate table (per-gate sums exact; 0 UNMAPPED).
- CONFIRMED rows (54) and N/A row (1, T6a NOT prereq) and OTHER rows (7) unchanged; not re-mapped here.
- RETYPE rows: 2 (R1 RB_CANARY_MAX 7→8; R2 arm cards all-present).
- PHANTOM-NAME correction rows: 1 (_Scenes.cpp → TAdMultiChgGameModeGC_Scenes.cpp).
- 15-row consumption key: 10 BROKEN + 5 CONFIRMED = 15 (distinct typed-form spot-check set).
- Live HEAD re-resolved same-turn at write-step: `006053b9cb842a8db142d5b2376417b5c9008012`.
  Commit-step re-resolved same-turn at commit (`fa53becf…` at commit-step; docs-only sibling drift
  since write — zero host/ code delta; values re-verified identical same-turn at commit-step).
- **Mid-lane sibling drift (disclosed, never staged):** at commit-step a sibling lane has an in-flight
  working-tree edit `M host/gx/dl/gx_menu_dl.h` (+149, uncommitted) — never staged, never read as source;
  the `dirt == 0 M` line below is the write-step state (0 M), NOT the commit-step state. The T7/T8 dirt
  gate re-checks at seat HEAD per the wake law, not here.
- **Mid-lane sibling drift (disclosed, never staged):** at commit-step untracked sibling docs exist
  (`docs/p3-bk-checkwrap-1.md`, `docs/p3-wake-cards-8-13.md`) — never staged, never read as source.
- Live re-grep battery (same-turn): prelude TTitleMenu **0**; seam g9_log **256** @:28 (guard `< 256` @:29);
  pump flips **0** (git grep host/); gen update_title_prompt **0**; gen handle_cursor_input **0**;
  gen new TScreenFadeOut **0**; gen alpha trio **0**; gen twin zero **0**; gen TScreenFadeOut::run_task
  **0**; gen MAIN_PHASE_MODEM_CHECK **0**; gen p9_counted_scene_mint **0**; gen p9_fail_loud_mode_scene
  **4**; gen enter_chg_game_mode cluster **0**; gen play_sound_effect(0x54100) **0**;
  gen play_sound_effect(0x40042309) **0**; gen cursor = 3 **0**; test {97} **0**; test {95} **0**;
  test 0x20000000 **0**; test exit(9) **5**; seam g9_fade_cb|g9_fade_alpha **0**; hg3 CHECK label **64**
  (truth 63 per label−1 law); menu RB_CANARY_MAX **8 @:57** (post-E1); menu naive CHECK **8** / call-site
  **7**; spawn_canary **9** (ids 1-8); A88C5A36 **0**; menu wc -l **471**; driver CHECK **42** / call-site
  **41**; driver wc -l **1787** (post-E2); run.sh EXIT=0 **14**; gitlink **8369a016f5f2ca900945c77e2c43a31989e13975**;
  waiver **93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0**; dirt **0 M** + 5 named untracked
  build dirs + scratch/ (6th, flagged); bringup.mk :308/:320 = ladder5 tex guard block (NOT prs_glue).

*Claims==stat: docs/p3-t78-readjudicate-1.md*

---
**P3-L2-STAMP-11 (2026-12-02) — t78-readjudicate-1 landing-errata stamp (append-only, zero-build, own-path explicit pathspec; trio committed b21b669, 0 M; submodule 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Stale lines :18 ("R-c NOT landed at live HEAD") / :45-46 (menu printf 13/13 proxy — now 19/19) / :221 ("M host/gx/dl/gx_menu_dl.h (+149, uncommitted)").
Corrected: R-c' reseat LANDED — P3-RC-RESEAT-2 `b21b669` (19/19 + run.sh rc=0; trio committed; 0 M; menu 19/19 LANDED-TRUTH; RB_CANARY_MAX 12 @:57; CHECK 9; spawn 13/12; A88C5A36 >=1 (2); driver 616L; preview.sh 342L).
Re-check: `git log -1 --format=%h --grep '^P3-RC-RESEAT-2'` -> b21b669.
