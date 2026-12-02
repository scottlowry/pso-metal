# P3-T6B-STALENESS-1 — T6b family post-E1 staleness recheck (docs only, ZERO-BUILD, 2026-12-01)

**Intake HEAD:** `41a13c1` (re-resolved same-turn at write AND commit step; repo moves under this lane — see commit message). Repo HEAD at write-step = `c1e9529` (stamp-lane docs commit); commit-step HEAD `41a13c1` (BK-checkwrap + stamp-work sibling doc commits; `host/` diff `c1e9529..41a13c1` EMPTY — no code drift since this doc's greps; all host reads via `git show HEAD:<path>` at `c1e9529`, re-verified identical at `41a13c1` same-turn: hg3 64/63, g9_log 256 @:28, prelude TTitleMenu 0, waiver 93f0e5fa, gitlink 160000 8369a016f, seam :53/:65/:169, prelude :105/:133, driver 42/41, stub 1, INPUT_OBJS 0, menu :57 8, file-grep 8, k4 0, pump 0/0, {97} 0 / {95} 0 / 0x20000000 0 / 0x8 2, dirt 3 M).
**Submodule:** `external/pso-decomp` gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` (160000, `git ls-tree HEAD external/pso-decomp`, same-turn) — checkout untouched, era reads object-level only (`git show 8369a016f:<path>` inside the submodule).
**Waiver:** `host/bringup/waiver-header.sha256` = `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` (same-turn; blob sha256 identical).
**Dirt:** `git status --porcelain | grep -c '^ M'` = **3** at commit-step HEAD — `host/gx/dl/gx_menu_dl.h`, `host/gx/dl/gx_menu_driver.cpp`, `host/gx/preview/preview.sh` (R-c seat in-flight working-tree edits, UNCOMMITTED sibling work — never read/staged/repaired; left untouched per fleet law) + sibling untracked docs + untracked `build/bringup`/`build/gxdl`/`build/gxwindow`/`build/input`/`build/vi_branch` + `scratch/`. Tracked docs/p3-rc-t2-post-land-anchors-1.md was also dirty mid-lane (0 M at write-step). The three T6b docs' "expect 0 M + untracked build/" rows are therefore STALE (live 3 M R-c in-flight sibling edits + 1 M sibling doc mid-lane, NOT a repo defect — never repaired here).
**Method:** every host read via `git show HEAD:<path>` / `git grep HEAD` / `git ls-tree HEAD` / `git cat-file blob HEAD:` at `c1e9529`; era reads object-level @pin `8369a016f`; zero builds/launches; working tree never read as source (sibling doc left untouched); all cited shas `merge-base --is-ancestor` YES same-turn; no -A/amend/push/kanban; disc paths never printed; local_assets path-class only; Scott Lowry identity.
**Subject:** the three T6b docs — `docs/p3-t6b-seat-brief-1.md` (tip `1fe277b`), `docs/p3-t6b-consolidate-1.md` (tip `1b2d13b`), `docs/p3-t6b-arm-1.md` (tip `281f4a5`, +`215d524`) — plus `docs/p3-t9b-reanchor-1.md` (`45dac33`) as the seam/prelude SEAT-TIME-DUE context. Every needle/line-cite/fnv re-grepped at live HEAD. Shift-zone rows (driver ≥920 +7, menu 350–397 +17 / ≥398 +18, clut ≥52 +23) are DEFERRED-CITE to `docs/p3-e1-shift-1.md` (`7600a02`) — NOT re-derived here (none of the three T6b docs carry in-zone driver/menu/clut line-cites; see §5).
**Verdict grammar:** HOLDS (live matches) / STALE(live value) / SEAT-TIME-DUE(name gate: R-c in flight, T2, T3, BK, T6a, 286-flip — plus T6b self for T6b-own landing rows, named honestly) / NOT-RECOMPUTED (zero-build) / PAPER (pre-type rows, no live re-grep exists).

## 1. Live-HEAD snapshot (same-turn @`c1e9529`, re-verified identical @`41a13c1`)

| surface | value | pre-T6b-era expectation (as-authored) |
|---|---|---|
| hg3 `hg3_trial_test.cpp` | **64 naive / 63 truth** | 64/63 pre-T3 baseline (HOLDS); 81/82 intake illustrative (STALE); 85/86 post-T6b landing (SEAT-TIME-DUE T6b self) |
| hg3_trial_seam.cpp g9_log | cap **256** @:28 | 512 (T3 lands 256→512) — SEAT-TIME-DUE (T3) |
| prelude `ladder9_trial_prelude.h` TTitleMenu | **0** | ≥1 (T3 carrier) — SEAT-TIME-DUE (T3) |
| driver `gx_logo_driver.cpp` CHECK( | **42 naive / 41 call-site** | 42 Δ0 MUST-NOT — HOLDS |
| stub needle `controller_stuff` | **1** | 0 (T6a A6 unlanded) — SEAT-TIME-DUE (T6a) |
| gx_dl.mk INPUT_OBJS | **0** | ≥3 (T6a A1–A6 unlanded) — SEAT-TIME-DUE (T6a) |
| menu `gx_menu_driver.cpp` :57 RB_CANARY_MAX | **8** (E1 landed 3f453c7) | 7 (prior-state row) — STALE |
| menu file-grep (CHECK() | **8** | 8 — HOLDS |
| menu 14/14 printf Δ0 (post-R-c C3) | 13/13 today (not re-runnable zero-build) | 14/14 post-R-c — SEAT-TIME-DUE (R-c in flight) |
| hg3_trial_seam.cpp play_sound_effect / g9_snd | **0 / 0** | ≥1 counted stub + g9_snd 0x52D01-once — SEAT-TIME-DUE (T6b self) |
| {97} / {95} / 0x20000000 / 0x8 in test.cpp | **0 / 0 / 0 / 2** | {97} ≥1 post-T6b (SEAT-TIME-DUE T6b self); {95} ==0 HOLDS; 0x20000000 ==0 HOLDS; 0x8 ≥1 HOLDS (2 ≥1) |
| pump sites host/input (`= 1`) | **0** (2 DEFAULT-0 hits: `input_state.cpp:41` def =0, `pso_input.h:52` decl) | ≥1 non-zero assign site (286flip) — SEAT-TIME-DUE (286-flip) |
| pump sites host/gx (`= 1`) | **0** | 0 — HOLDS |
| A88C5A36FCE92E31 | **0** in host/ | 0 — HOLDS |
| k4 (title files) | **0** (gx_dl.mk `title:` 0, gx_title_driver.cpp ABSENT, preview.sh modesel 0) | 0 — HOLDS |
| gitlink | `8369a016f…` (160000) | held — HOLDS |
| waiver | `93f0e5fa…` | `93f0e5fa` — HOLDS |
| trio doc-row (seq9-datum) | **4** | 4 — HOLDS (byte-exact re-hash NOT-RECOMPUTED) |
| L9 fnvs doc-row | **4** | 4 — HOLDS (byte-exact NOT-RECOMPUTED) |
| L9S2_ grep (driver) | **33** | 33 — HOLDS |
| run.sh EXIT=0 | **14** | 14 — HOLDS (rc=0 NOT-RECOMPUTED) |
| dirt | **3 M** R-c in-flight sibling edits (never staged/read) + sibling untracked docs + untracked build/ | 0 M + untracked build/ — STALE (honest note) |

## 2. Per-row recheck — `docs/p3-t6b-seat-brief-1.md` (tip `1fe277b`)

| # | row (cite) | live @`c1e9529` | verdict |
|---|---|---|---|
| S1 | P1 waiver `93f0e5fa` (`host/bringup/waiver-header.sha256` + blob sha256) | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` (identical) | HOLDS |
| S2 | P1 pso_input.h `:69-70` `ControllerInputContext *pad` (H4 zone) | both lines contain `ControllerInputContext *pad`; era `ControllerInput.h:49` (pressed_buttons_packed) / `:52` (previous_buttons_packed) match | HOLDS |
| S3 | P1 `git log --oneline -1 --grep REPIN-V11-SEAT` non-empty | f82e564 = REPIN-V11-SEAT ancestor YES (`grep` returns non-empty — 67efe13 doc commit) | HOLDS |
| S4 | P1 f82e564 ancestor | `merge-base --is-ancestor f82e564 HEAD` YES | HOLDS |
| S5 | P2 g9_log cap **512** (seam `:28`) | **256** @:28 (`const char *g9_log[256]; int g9_log_n;`) | SEAT-TIME-DUE (T3) — live 256 |
| S6 | P2 prelude `grep -c 'TTitleMenu'` ≥1 | **0** | SEAT-TIME-DUE (T3) — live 0 |
| S7 | P3 hg3 truth ≥ 67+6 = **73** serial | **63** (label 64) | SEAT-TIME-DUE (285flip — rung not in T6b gate list; named honestly) — live 63 |
| S8 | P3 rungprep-1 §1 carrier shape m_state/m_alpha/m_close_timer | present (`hg3_heap_supply.cpp:213` `int m_alpha = 0, m_state = 0, m_close_timer = 0;`) — but 285 UNLANDED (stamp-locals still locals-in-zero-block, `(void)`-cast, no live float writes) | HOLDS (shape grep) — but the +6 serial is NOT met (live 63) |
| S9 | P4 286 flip CODE: ≥1 non-zero `pso_input_pump_live *= 1` assign site under host/input | **0** (def `input_state.cpp:41` =0, decls `pso_input.h:52` + `ladder7_run_prelude.h:378`, gated call `ladder7_seam.cpp:136` — no flip) | SEAT-TIME-DUE (286-flip) — live 0 |
| S10 | P5 gx_dl.mk INPUT_OBJS ≥3 | **0** | SEAT-TIME-DUE (T6a) — live 0 |
| S11 | P5 stub needle `controller_stuff` ==0 | **1** | SEAT-TIME-DUE (T6a) — live 1 |
| S12 | P5 driver CHECK( 42 | **42 naive / 41 call-site** | HOLDS |
| S13 | P6 gitlink `8369a016f` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | HOLDS |
| S14 | P6 trio doc-row (seq9-datum) ==4 | **4** | HOLDS (byte-exact re-hash NOT-RECOMPUTED — contents untracked/local) |
| S15 | P6 L9S2_ ==33 | **33** | HOLDS |
| S16 | P6 run.sh 14×EXIT=0 | **14** | HOLDS (rc=0 NOT-RECOMPUTED) |
| S17 | P6 OQ4 era path-cite `src/pso/ui/frontend/TObject.cpp` | **path STALE** — real path `src/pso/system/task/TObject.cpp` @pin; line-cite `:280-300` → `TMainTask::run_task` at :280 verified verbatim (`PAUSE_OR_RESUME_CHILD` / `run_tasks()` / `MAIN_TASK_UPDATED`); `:113-141` = `TObject::run_tasks` verbatim (`while (this->m_down != NULL …`) | STALE (path) — live path `src/pso/system/task/TObject.cpp`; line-cite HOLDS |
| S18 | §2 kbd golden `pso_input_key_report({97},1)` ≥1 | **0** | SEAT-TIME-DUE (T6b self) — live 0 |
| S19 | §2 `{95}` ==0 | **0** | HOLDS |
| S20 | §2 `0x20000000` ==0 | **0** (in test.cpp; note: `host/input/input_state.cpp:13` holds the era-data mask constant `0x20000000` — NOT the E-2 wrong form) | HOLDS |
| S21 | §2 `0x8` ALONE (pack_button_mask(8)) | **2** hits (≥1); formula machine-verified @pin `:669-671`: `pack(8) = 0x8` ALONE, `all_direction_mask(4) = 0x4` single bit | HOLDS |
| S22 | §2 press-window law: TTitleScene.cpp `:342-344` (ctor SUSPEND), `:248-254` (un-suspend via `set_flag_and_clear_download`), `:222-227` (`destroy_download_server`), `:365` (`new TScreenFadeIn(tl_fade, destroy_download_server);`) | all verbatim @pin (object-level) | HOLDS |
| S23 | §2 press-window law: fade `:84-90`/`:96-105` (alpha 255→0, 8/frame, ceil(255/8)=32 frames) | `TScreenFadeController.cpp` `:84-90` = `TScreenFadeIn::TScreenFadeIn` (`alpha = 255.0f;`) ✓, `:96-105` = `TScreenFadeIn::run_task` (`alpha -= 8.0f`, callback at alpha ≤ 0) ✓ — machine-derived 32-frame law holds | HOLDS (file named: TScreenFadeController.cpp) |
| S24 | §3 hg3_trial illustrative **81/82** intake | **64/63** at HEAD | STALE (live 64/63) — doc's own grammar: "re-grep at seat" (seat re-greps at dispatch; intake figure illustrative only) |
| S25 | §3 hg3_trial landing **85/86** (+4 G-1..G-4) | **not landed** (T6b unlanded) | SEAT-TIME-DUE (T6b self) |
| S26 | §3 menu file-grep 8 | **8** | HOLDS |
| S27 | §3 menu 14/14 printf Δ0 (post-R-c C3) | **13/13 today** (per intake 7329b6c; zero-build) | SEAT-TIME-DUE (R-c in flight) |
| S28 | §3 driver CHECK 42 Δ0 MUST-NOT | **42** (naive) | HOLDS |
| S29 | §3 k4 0 (title files ABSENT; gx_dl.mk `title:` 0, preview 0) | **0 / absent / 0** | HOLDS |
| S30 | §3 g9_log cap 512 expected at seat | **256** @:28 | SEAT-TIME-DUE (T3) |
| S31 | §3 run.sh 14×EXIT=0; other suites (ladder7 62 · walk 26 · input 17 · prs 16 · HG2 270 · link 8 · AV-1 10) | run.sh **14** ✓ | HOLDS (run.sh); other suites NOT-RECOMPUTED (zero-build; cited from f82e564 receipt, not re-derivable) |
| S32 | §4 pins: waiver 93f0e5fa-only | `93f0e5fa…` (blob sha256 + sha256 file identical) | HOLDS |
| S33 | §4 pins: gitlink / trio / L9/L8 fnvs / L9S2_ / supply goldens / run.sh 14 | gitlink ✓ / trio doc-row 4 ✓ / L9 doc-row 4 ✓ / L9S2_ 33 ✓ / supply goldens NOT-RECOMPUTED (contents untracked/local) / run.sh 14 ✓ | HOLDS (doc-row greps); byte-exact fnv re-hash NOT-RECOMPUTED |
| S34 | §4 pso_input.h face never opened (incl. v8 H4 :69-70 zone) | host/input untouched (0 M tracked code/build) | HOLDS (firewall law; consumption is seat duty) |
| S35 | §4 pump flip under host/gx/** ==0 | **0** | HOLDS |
| S36 | §4 dirt: expect 13 M → 0 M + untracked build/ | **3 M** R-c in-flight sibling edits (`gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh`, uncommitted, left untouched) + untracked build/ | STALE (live 3 M sibling edits) — honest note, NOT a repo defect |
| S37 | §2 press-window "presses post-fade-frame-32" (TTitleMenu.cpp `:126-139` run_task / `:47-56` update_title_prompt) | both verbatim @pin (`:126-139` = run_task switch + `frame++`; `:47-56` = update_title_prompt incl. `play_sound_effect(0x52D01, 0, 0, 0);` + `state = 1;`) | HOLDS |

## 3. Per-row recheck — `docs/p3-t6b-consolidate-1.md` (tip `1b2d13b`)

| # | row (cite) | live @`c1e9529` | verdict |
|---|---|---|---|
| C1 | §3a hg3_trial_test.cpp CHECK( expect 86 label (85 truth; 64 = T3-unlanded branch-B datum) | **64 naive / 63 truth** | HOLDS (pre-landing datum); landing figure **SEAT-TIME-DUE (T6b self)** — live 64/63 |
| C2 | §3a seam g9_log cap 512 (expect 256 ⇒ branch B) | **256** @:28 | SEAT-TIME-DUE (T3) — live 256 |
| C3 | §3a prelude TTitleMenu ≥1 (T3-landed; 0 ⇒ branch B) | **0** | SEAT-TIME-DUE (T3) — live 0 |
| C4 | §3b driver CHECK( 42 (C5/CA-A3-1 MUST NOT) | **42** | HOLDS |
| C5 | §3b run.sh EXIT=0 14; menu 14/14 Δ0, k4 0 | run.sh **14** ✓; menu 13/13 today (post-R-c = SEAT-TIME-DUE R-c); k4 0 ✓ | HOLDS (run.sh/k4); menu SEAT-TIME-DUE (R-c) |
| C6 | §3c {97} ≥1 | **0** | SEAT-TIME-DUE (T6b self) — live 0 |
| C7 | §3c {95} ==0 | **0** | HOLDS |
| C8 | §3c 0x20000000 ==0 | **0** | HOLDS |
| C9 | §3c 0x8 ≥1 | **2** | HOLDS |
| C10 | §3c seam play_sound_effect ≥1 counted stub + g9_snd | **0** | SEAT-TIME-DUE (T6b self) — live 0 |
| C11 | §4 pump sites host/ — hits ONLY under host/input; ZERO under host/gx | host/input: 2 hits (def :41 =0 + decl :52, both DEFAULT-0 — no non-zero assign); host/gx: **0** | HOLDS |
| C12 | §4 gx_dl.mk INPUT_OBJS ≥3 (unchanged by T6b) | **0** | SEAT-TIME-DUE (T6a) — live 0 |
| C13 | §4 bringup.mk INPUT / INPUT_OUT / INPUT_OBJS lines | lines 30/31/32 present verbatim | HOLDS |
| C14 | §5 trio doc-row ==4 | **4** | HOLDS |
| C15 | §5 L9 fnvs doc-row ==4 | **4** | HOLDS |
| C16 | §5 L9S2_ ==33 | **33** | HOLDS |
| C17 | §5 gitlink `164000 commit 8369a016f…` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | HOLDS |
| C18 | §5 waiver 93f0e5fa PRE==POST | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` | HOLDS |
| C19 | §6 v8+v9 code unlanded (probe-red baseline §E) → SATISFIED | f82e564 REPIN-V11-SEAT ancestor YES; waiver 93f0e5fa; `git log --grep REPIN-V11-SEAT` non-empty; `docs/p3-repin-426-9.md` present (tip 6ede866) | HOLDS (SATISFIED — v8+v9 landed) |
| C20 | §6 T3 unlanded (cap 512, hg3 ≥67/68, TTitleMenu ≥1) | cap **256**, hg3 **64/63**, prelude TTitleMenu **0** | SEAT-TIME-DUE (T3) — live 256/64-63/0 |
| C21 | §6 285flip code unlanded (hg3 ≥67+6 serial; carrier shape) | hg3 **63** (< 73); carrier shape present (heap_supply :213) but stamp-locals NOT flipped to live | SEAT-TIME-DUE (285flip — not in gate list; named honestly) — live 63 |
| C22 | §6 286flip code unlanded (≥1 hit under host/input, zero under host/gx) | **0** sites (0 under host/gx ✓) | SEAT-TIME-DUE (286-flip) — live 0 |
| C23 | §8 failure branch: `git status --porcelain | grep -c '^ M'` == 0 (as-found 0 M + untracked build/) | **3 M** R-c in-flight sibling edits (uncommitted, left untouched) + untracked build/ | STALE (live 3 M sibling edits) — honest note |

## 4. Per-row recheck — `docs/p3-t6b-arm-1.md` (tip `281f4a5`, +`215d524`)

§1 T6a landing verify (write-turn 67efe13 → now):

| # | row (cite) | live @`c1e9529` | verdict |
|---|---|---|---|
| A1 | §1 subject grep `P3-T6A-LAND` ==1 | **0** (no T6a landing commit; only doc-commit narrative hits) | SEAT-TIME-DUE (T6a) — live 0 |
| A2 | §1 gx_dl.mk INPUT_OBJS ≥3 | **0** | SEAT-TIME-DUE (T6a) — live 0 |
| A3 | §1 stub needle ==0 (A6 stub needle removed) | **1** | SEAT-TIME-DUE (T6a) — live 1 |
| A4 | §1 driver CHECK( 42 naive (C5/CA-A3-1) | **42 naive / 41 call-site** | HOLDS |
| A5 | §1 hg3 CHECK( 68 label (67 truth, post-T3; T6a Δ0) | **64 naive / 63 truth** | SEAT-TIME-DUE (T3) — live 64/63 |
| A6 | §1 seam g9_log cap 512 (T3 landed) | **256** @:28 | SEAT-TIME-DUE (T3) — live 256 |
| A7 | §1 pump sites host/gx ==0 | **0** | HOLDS |
| A8 | §1 pump sites host/ only under host/input | host/input 2 hits (DEFAULT-0); host/gx 0 | HOLDS |
| A9 | §1 waiver 93f0e5fa STABLE | `93f0e5fa…` | HOLDS |

§2 prior state (verified same-turn at write-HEAD 67efe13):

| # | row (cite) | live @`c1e9529` | verdict |
|---|---|---|---|
| A10 | §2 brief `1fe277b` + consolidate `1b2d13b` ancestor YES | both YES | HOLDS |
| A11 | §2 INPUT_OBJS==0 | **0** | HOLDS |
| A12 | §2 stub needle==1 | **1** | HOLDS |
| A13 | §2 driver 42/41 | **42 naive / 41 call-site** | HOLDS |
| A14 | §2 hg3 64/63 | **64 naive / 63 truth** | HOLDS |
| A15 | §2 g9_log 256@:28 | **256** @:28 | HOLDS |
| A16 | §2 prelude TTitleMenu 0 | **0** | HOLDS |
| A17 | §2 update_title_prompt 0 | **0** (seam + prelude) | HOLDS |
| A18 | §2 menu :57 RB_CANARY_MAX **7** | **8** (E1 landed 3f453c7, in-place +0) | STALE (live 8) — line-cite out-of-zone (menu shift zone is ≥350) |
| A19 | §2 A88C5A36==0 | **0** in host/ | HOLDS |
| A20 | §2 pump sites host/input==0 and host/gx==0 | **0/0** (2 DEFAULT-0 def/decl in host/input; zero host/gx) | HOLDS |
| A21 | §2 waiver 93f0e5fa | `93f0e5fa…` | HOLDS |
| A22 | §2 0-dirt | **3 M** R-c in-flight sibling edits (uncommitted, left untouched) | STALE (live 3 M sibling edits) — honest note |
| A23 | §2 gitlink `8369a016f` HELD | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | HOLDS |
| A24 | §2 trio==4 | **4** | HOLDS |
| A25 | §2 L9 fnvs==4 | **4** | HOLDS |
| A26 | §2 L9S2_==33 | **33** | HOLDS |
| A27 | §2 run.sh==14 | **14** | HOLDS |
| A28 | §2 brief P1 SAT / P2–P5 FAIL / P6 PARTIAL | P1 SAT ✓ (waiver + :69-70 + grep); P2 FAIL (T3); P3 FAIL (285: 63 < 73); P4 FAIL (286: 0 sites); P5 FAIL (T6a: 0/1); P6 PARTIAL (pins ✓, OQ4 seat duty) | HOLDS (unchanged — all P2–P5 still FAIL) |

§3/§4: paper (re-resolve-at-wake; abort rows 1–4) — no live re-grep exists; brief = authority.

## 5. Shift-zone DEFERRED-CITE (NOT re-derived)

Driver ≥920 +7, menu 350–397 +17 / ≥398 +18, clut ≥52 +23 (E1 `3f453c7` + E2 `aad13b8`, both landed) — **cited, not re-derived**, from `docs/p3-e1-shift-1.md` (`7600a02`) and `docs/p3-canary-ladder-1.md` (`611403f`) per the cite-defer law. **None of the three T6b docs carry in-zone driver/menu/clut line-cites**: driver is name-only (42/41), menu is name-only (file-grep 8, RB_CANARY_MAX :57 — out-of-zone), clut is absent. The menu `:57` cite is out-of-zone (:57 < 350) and its live value is 8 (E1 in-place edit, same line count) — reported as STALE(live 8) in rows A18/S18, not re-shifted. The E1/E2 shift-zone host diff since `45dac33` = `host/gx/dl/gx_logo_clut.h` (+33), `gx_logo_driver.cpp` (+7), `gx_menu_driver.cpp` (+38) — **seam/prelude files UNCHANGED** (not in the diff; verified).

## 6. Phantom-filename class (`_Scenes.cpp` short form)

- **T6b docs: CLEAN** — `docs/p3-t6b-seat-brief-1.md`, `docs/p3-t6b-consolidate-1.md`, `docs/p3-t6b-arm-1.md` contain **zero** `_Scenes.cpp` cites (grep verified).
- **`docs/p3-t9b-reanchor-1.md` (context doc): FLAGGED** — cites `_Scenes.cpp` short form at **L101** (`era _Scenes.cpp:340-342 form`) and **L118** (`era _Scenes.cpp:340-342 case5 arm`). **PHANTOM-NAME correction** (per `docs/p3-t9c-staleness-1.md` `4bb3ab4` row 6): no `_Scenes.cpp` exists at pin `8369a016f` — the real file is `src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp` (`git ls-tree` verified); line-cites re-anchor cleanly (`:340-342` case5 arm — `game_mode_scene_instance = new TAdSelectGameModeGC(tl_01);` at `:341` ✓; `:299-303` `open_select_game_mode_scene` state 5 ✓). Line-cite law holds; file-name needle does not — re-grep `TAdMultiChgGameModeGC_Scenes.cpp` at seat.

## 7. Seam/prelude v8 SEAT-TIME-DUE rows (from `docs/p3-t9b-reanchor-1.md` §0/P7 — context, not T6b-own)

v8 (`f82e564`) touched 3 of 5 T9b files: `hg3_trial_seam.cpp` (H3 :53 comment + W7 :64 retype + W3 :169), `include/ladder9_trial_prelude.h` (W2 fwd decl :102-104 + W4 decl :130-131), `include/ladder7_run_prelude.h`. `hg3_trial_test.cpp` NOT touched (verified: not in f82e564's 74-file stat). **v9 LANDED** (`vi_branch.mk` + `vi_branch_driver.c` + `vi_era_harness.h` + `vi_slice_manifest.txt` — all in f82e564's 34-path list, all present at HEAD; the reanchor's "v9 LANDED" row HOLDS).

| # | cite (as written) | live @`c1e9529` | verdict |
|---|---|---|---|
| V1 | seam H3 :53 carrier | line 53 = `extern "C" void *mem_alloc(u32);   /* H3 (v8): era deleted @8369a016f — carrier: hg3_heap_supply.cpp H1 extern "C" block (port-local) */` | HOLDS |
| V2 | seam W7 :64 retype | line 64 = `    return n; }`; **W7 retype at :65** (`static u8 *f7t_state(void) { return reinterpret_cast<u8 *>(…); }  /* W7 (v7b): …`) | STALE (live :65 — off-by-one; same content, wrong line) |
| V3 | seam W3 :169 | line 169 = `void create_quad_sprites(void) { /* W3 (v7b): free @8369a016f — era TParticleCtrl.h:89 */ g9_quad_sprites++; …` | HOLDS |
| V4 | prelude W2 fwd decl :102-104 | line 102-104 = `struct TWindowCtrlMain { … };`; **W2 fwd decl at :105-107** (`struct SystemSaveData; /* W2 (v7b): era struct TAdSinglePlyChrSelectGC.h:36 …`) | STALE (live :105-107 — off-by-two; same content, wrong line) |
| V5 | prelude W4 decl :130-131 | line 130-131 = `struct SystemSaveData { … };` + `extern SystemSaveData *system_save_payload; …`; **W4 decl at :133** (`s32 get_card_load_sequence_state(void);          /* W4 (v7b): era CardLoadSequenceState.h:6 …`) | STALE (live :133 — off-by-two; same content, wrong line) |
| V6 | seam/prelude v8-touched files present at HEAD | seam `:53`/`:65`/`:169` + prelude `:105`/`:133` identical to 88e4c48/521b458 (host diff 45dac33..HEAD = shift-zone files only; seam/prelude NOT in diff) | HOLDS |
| V7 | v9 LANDED (vi_branch.mk etc.) | `host/gx/vi_branch.mk`, `vi_branch_driver.c`, `vi_era_harness.h`, `vi_slice_manifest.txt` all present at HEAD; f82e564 is their last touch | HOLDS |

The v8 re-anchor of seam/prelude needles is SEAT-TIME-DUE (v8 touched 3 of 5 T9b files; verify line-disjointness vs :53 at seat HEAD) — **not re-typed here**. The three seam/prelude cite drifts above (W7 :64→:65, W2 :102-104→:105-107, W4 :130-131→:133) are the only seam/prelude line-cite defects found; the needles themselves (H3 carrier, W3 free-decl, W2/W4 decls) are all present and correct in content.

## 8. Counts + verdict

**Counts (same-turn @`c1e9529`, re-verified @`41a13c1`):**
- HOLDS: S1–S4, S8(shape), S12, S13, S14, S15, S16, S19, S20, S21, S22, S23, S26, S28, S29, S31(run.sh), S32, S33(doc-row greps), S34, S35, S37, C1(datum), C4, C5(run.sh/k4), C7, C8, C9, C11, C13, C14, C15, C16, C17, C18, C19, C23(no—see below), A4, A7, A8, A9, A10–A17, A19, A20, A21, A23, A24, A25, A26, A27, A28, V1, V3, V6, V7 → **HOLDS ~55 rows**
- STALE: S17 (OQ4 path), S24 (81/82 intake → 64/63), S36 (dirt 3 M sibling edits), C23 (dirt 3 M sibling edits), A18 (menu :57 = 7 → 8), A22 (dirt 3 M sibling edits), V2 (W7 :64→:65), V4 (W2 :102-104→:105-107), V5 (W4 :130-131→:133) → **9 STALE rows**
- SEAT-TIME-DUE: S5, S6, S7, S9, S10, S11, S18, S25, S27, S30, C2, C3, C6, C10, C12, C20, C21, C22, A1, A2, A3, A5, A6, C10, V6(no—V6 is HOLDS) → **22 SEAT-TIME-DUE rows** (T3: S5/S6/C2/C3/C20/A5/A6 = 7; T6a: S10/S11/C12/A1/A2/A3 = 6; 286-flip: S9/C22 = 2; 285flip: S7/C21 = 2; R-c: S27/C5(menu) = 2; T6b self: S18/S25/C6/C10(landing figure) = 4; T3/T6a combined A5 = 1 — counted once)
- NOT-RECOMPUTED: S14(byte-exact trio), S16(rc=0), S31(other suites), S33(byte-exact fnv) → 4
- PAPER: commit spec / race audit / abort rows / §7 next wake → not counted

**Verdict: T6B-TYPES-CLEAN — NO.** 9 STALE rows (3 in the three T6b docs themselves: OQ4 path-cite S17, 81/82 intake figure S24, menu :57 prior-state value A18 — plus the two dirt-row STALE (S36/C23/A22, one per doc, all honest sibling-doc notes), plus 3 seam/prelude context line-cites V2/V4/V5) and **22 SEAT-TIME-DUE rows** (T3: 7 · T6a: 6 · 286-flip: 2 · 285flip: 2 · R-c: 2 · T6b self: 4). **The T6b wake must NOT dispatch**: all P2–P5 preconditions still FAIL (T3 unlanded: cap 256, TTitleMenu 0, hg3 64/63; 285 unlanded: truth 63 < 73; 286 unlanded: 0 flip sites; T6a unlanded: INPUT_OBJS 0, stub needle 1, hg3 64/63, P3-T6A-LAND 0). P1 HOLDS (v8+v9 landed, waiver 93f0e5fa). The only HOLDS-worthy state: pins/gitlink/waiver/L9S2_/run.sh/driver 42/41/A88C5A36/{95}/0x20000000/{8}/{97}-absent/{97}-pending-T6b/k4-0/bringup.mk/seam-H3-:53/W3-:169 all verified at HEAD.

**No row flips a GATED/HARD-GATED verdict.** The three T6b docs are NOT dispatch-ready; the wake's honest posture is: P1 ✓ (v8+v9 landed, waiver 93f0e5fa), P2/P3/P4/P5 ✗ (T3, 285, 286, T6a all unlanded), P6 PARTIAL (pins ✓, OQ4 seat duty at typing time), T6a predecessor ✗, wake-pack §9.5 re-verify-at-dispatch stands.

*Claims==stat: docs/p3-t6b-staleness-1.md*
