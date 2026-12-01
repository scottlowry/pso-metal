# P3-T9A-PRESHEET-1 — mode-select structural promotion: create_mode_scene case5 counted-mint → REAL TAdSelectGameModeGC ctor, 10-child registration VERBATIM where cheap / counted where supply-blocked, stacked [post-v7][after-T8] (2026-11-30)

Zero-build pre-sheet. Repo HEAD `3705c79` verified same-turn at intake; mid-lane the docs wave
moved HEAD to `a0dded4` (attract-census, anchor-audit-4, A3-VERDICT-STAMP-3, BB-anchor,
**synth-epi landed** — all doc-only, host code unmoved, `git log 3705c79..HEAD` machine-checked
same-turn; meter grep re-verified 64 at `a0dded4`). Submodule `external/pso-decomp` detached
@`8369a016f` same-turn (`git submodule status`; checkout + gitlink untouched) — **every era cite
below is `git show 8369a016f:<path>` object-level THIS turn**. Companions read in full THIS turn:
p3-t9-census-1 (T9a row, M1-M10 roster, §2 supply, §7 stops), p3-t8-presheet-1 (stacked-anchor
grammar + T8c counted mints T9a promotes), p3-t3-presheet-1 (VERBATIM-ctor precedent S16, silent
m_up carrier, witness-retarget + canary grammar), p3-rc-retype-1 §8 (V-bitrep law, a3-convicted
stamp), p3-landplan-1 (env ledger, EV-5 stacking), p3-synth-epi-1 **as landed at `a0dded4`**
(§1 per-child need table, §3 `create_draw_line_ctrl` NULL law, GX_EPI_* contract — supply names
from it + census §2). **DISCLOSURES:** (a) `docs/p3-repin-426-4.md` (v7 seat sheet) ABSENT at
intake and at `a0dded4` — v7 applies its set on the 13 dirty v6-baseline files; every hunk below
carries a **[post-v7] intake re-anchor**; old sides read from tracked HEAD via `git show`, never
from dirty files; v6's dirty list (13 files, `git status` this turn) has **zero file-overlap**
with this sheet's file set (§4 matrix). (b) T3/T6b/T7/T8 seats ALL unlanded at `a0dded4`
(`git log 0e89227..HEAD -- host/` empty) — [after-T8] quote-anchors describe the EXPECTED
post-landing text; absent/ambiguous ⇒ STOP that hunk, re-anchor from these quotes at seat HEAD
(T4b §2 grammar; never edit blind). (c) census cites scene ctor `:87-114`; at pin the signature
line is `:88` (`:87` blank) — sheet cites `:88-114`, disclosed. Discipline: zero builds, zero
launches, zero disc reads; disc paths never printed; local_assets path-class names only;
own-path add exactly docs/p3-t9a-presheet-1.md; no -A, no amend, no push; no kanban; Scott Lowry
identity. (d) COMMIT-STEP re-verify: HEAD moved again `a0dded4`→`4ba6276` (dayclose-integrity,
doc-only); meter grep re-run = 64, all §2 HEAD-count needles re-count ==1 at `4ba6276` — zero
code drift across the whole lane.

## 0. Scope + preconditions

**Target (census T9a row, 2 ev, law-free):** promote T8c's counted mint for case5 to the REAL
era mint `game_mode_scene_instance = new TAdSelectGameModeGC(tl_01);` (`_Scenes.cpp:340-342`
@pin) and land the scene ctor `TAdSelectGameModeGC.cpp:88-114` VERBATIM with all 10 mint legs
registered in era ctor order. Children ctors are pure stores at pin → **VERBATIM through M9**;
counted only where draw/supply blocks: `TAdDrawLineCtrl` ctor (`:167-174`, blob-fed) and every
child `run_task`/`render` (declared-counted, NO defs — link-error-by-design, T3 §6.1 grammar).
`render()` era-EMPTY (`:43`, `void TAdSelectGameModeGC::render() {  }`) lands VERBATIM.
run_task `:62-85` (back/guide-follow/confirm) and cursor run_task `:125-192` = **T9b**; draw
legs + synth pixels = **T9c**. 286-flip stays T9b's precondition — T9a never arms it.

Preconditions at intake: v7 seat committed (include-policy wave resolved — stop-2 datum class A
had `ladder9_trial_glue.o`, `hg3_trial_seam.o`, `hg3_trial_test.o` RED); T3 landed (S16 blocks +
m_up carrier); T6b+T7+T8 landed (stacked-after law; T8c's `p9_counted_scene_mint(5)` exists to
promote); paper of this sheet governs on conflict.

## 1. ERA ANATOMY @`8369a016f` — ctor / registration (all rows read object-level THIS turn)

Layout data (VERBATIM defs): `name` `:33`; `select_game_mode_text_layout` `:34`
(`{{{-1,208.0f,197.0f},{-1,178.0f,249.0f}}}`); `select_game_mode_button_size` `:35` `{302.0f,28.0f}`;
`select_game_mode_button_rect` `:36` `{{185.0f,198.0f},{155.0f,250.0f}}`; `cached_mode_value` `:38`;
`get_mode_data()` returns `cached_mode_value` (`OpeningMovie.cpp:175` REAL one-liner).
Header `include/pso/ui/frontend/TAdSelectGameModeGC.h`: size 0x24, `cursor` @0x1C, `guide` @0x20;
structs `SelectGameModeButtonRects{NJS_POINT2 x[2];}` `:33`, `SelectGameModeTextLayouts{TAdSelectTxtLayout t[2];}` `:35`.

Ctor `:88-114` registration sequence (era line order = `TObject::render_nodes` draw order,
census row 34; promote-10 gate §3 G-1):

| Era line | Mint leg | Child ctor @pin | Disposition | Notes |
|---|---|---|---|---|
| :89-92 | `m_name=name; cached_mode_value=0; cursor=0; guide=0;` | — | REAL stores | `TObject(parent)` base silent (T3 H3 carrier; §2 H5 seq-hook rides) |
| :93 | M1 `new TAdBackGC(this)` | `TAdBackGC.cpp:76-80` (m_depth=-400.0f, render_direct=1; header members `:20-21`) | **VERBATIM** | tex `f256_ad_pic_2` only on roster/draw legs (synth-epi §1 M1 — T9c) |
| :94 | M2 `new TAdBackTxtGC(this)` | `TAdBackTxtGC.cpp:65-70` (frame=-1, m_depth=0.0025641026f, render_direct=1) | **VERBATIM** | |
| :95 | M3 `new TAdRayGC(this)` | `TAdRayGC.cpp:92-96` (state=0, frames=-1) | **VERBATIM** | self-destruct law `:82-85` rides run_task = T9c |
| :96 | M4 `new TAdTitleGC(this, 4)` | `TAdTitleGC.cpp:55-72` (8× v-band rect loop `:65-70`, off=(title>11)?-12:0; `create_draw_line_ctrl(this,8,0)` `:71`) | **VERBATIM** | dl-ctrl call returns NULL under era-absent data (§3 NULL law) |
| :97 | M5 `new TAdTitleTexGC(this)` | `TAdTitleTexGC.cpp:64-82` (alpha=51, frames=-1, rects[0..1] uv literals, rest_pos[0..2]=(205|348|432,421)) | **VERBATIM** | census open-Q4 (3rd rect unused here): carrier declares full [3] arrays |
| :99-101 | M6/7 `new TAdSelectTxtGC(this,&txt.t[0..1],6/7)` ×2 | `TAdSelectTxtGC.cpp:114-117` + `init_slot_entries` `:102-112` (pure stores over entries[8]; `TAdSelectTxtLayout{text_id;f32 position[2];}` header `:11-14`) | **VERBATIM** | sub-spawn is run_task `:94-99` ⇒ T9c; `TAdSelectTxtSubGC` ctor `:53-76` stays DECLARED-counted, no def |
| :102-108 | M8 `cursor = new TAdSelectCurGC(this,&b,&a)` + `append_entry` ×2 | `TAdSelectCurGC.cpp:195-213` (10 stores + `set_draw_depth(0.5555556f)` `:209` + 16× alpha-zero loop; `set_draw_depth` def `:234`; `append_entry` `:92-109` quad build from `cursor_end_cap_width=16.0f`/`_caps_width=32.0f` `:89-90`; header LAYOUTs `:50-59`: quads[48] @0xBC, entry_positions @0x1C) | **VERBATIM** | `copy_vec2(void*,void*)` decl `include/pso/system/vector.h:12`, def `src/pso/boss/darkfalz/TBoss4Type1.cpp:1017-1022` (2×f32 copy, deferred-TU family) — host twin REAL, disclosed |
| :110-112 | M9 `guide = new TAdGuideTxtGC(this)` + `set_line(0/1, get_localized_text_entry(0x15,0/1))` | `TAdGuideTxtGC.cpp:55-64` (2× text/previous_text="" + alpha=0 loop; `create_draw_line_ctrl(this,9,0)` `:63`); `set_line` `:21-27` REAL (compare-then-store) | **VERBATIM** | text payload = interned entry-id twin (D-F7-3, stop-7): host `get_localized_text_entry` def rides `hg3_heap_supply.cpp:133 p9_get_localized_text_entry` "g%02X:%02X" grammar — entry-ids counted, strings never fabricated |
| :113 | M10 `create_draw_line_ctrl(this,0xA,0.0f)` | `TAdDrawLineCtrl.cpp:160-165` — **returns NULL when `draw_line_task_data==NULL`** (`:161-164`; data def `:21`, path literal `:16`) | `create_draw_line_ctrl` **VERBATIM**; `TAdDrawLineCtrl` ctor `:167-174` **COUNTED** stub (`x:dl-ctrl` note; blob-fed `start_lines_for_key`/`set_depth_all_nodes` = supply class) | on the bringup walk the roster load slot (`_Scenes.cpp:126`, gms row 22, already counted `g9_ld[22]`) sets NO data ⇒ NULL ⇒ M10 mints nothing: era-honest supply-absent posture (synth-epi §3 verdict line); `AdDrawLineTask.prs` never routed through any GVM walk (census stop-2) |

## 2. HUNKS — [post-v7][after-T8] needle-anchored (counts = `grep -cF` at HEAD `a0dded4` THIS
turn; `0@HEAD` rows are [after-T3/T8] landed-text quote anchors — expected-absent now, count==1
required at seat HEAD; STOP-2 governs either way)

Files: `host/bringup/gen_ladder9_trial.py` E, `host/bringup/include/ladder9_trial_prelude.h` E,
`host/bringup/include/ladder7_run_prelude.h` E (one-line carrier hook), `host/bringup/hg3_trial_seam.cpp` E,
`host/bringup/hg3_trial_test.cpp` E. No other file.

| # | file | needle (old side, tracked HEAD) | count | action |
|---|---|---|---|---|
| H1 | gen | `    "chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),` | 1 | append SRC entries after the post-T8 SRC-dict tail ([post-v7][after-T8] re-anchor; expected T8 line `"fade":  F("src/pso/system/TScreenFadeController.cpp"),`): `smode/back/btxt/ray/atit/attx/atxt/acur/agui/adlc` = the 11 era files of §1 |
| H2 | gen | `# ---------------- HG3-275 S8: run_load_callback_table (forward walker) -------` | 1 | INSERT S18 block directly above (last-stacker position, T8-onward order): data defs (`:33-38` lines VERBATIM incl. both const structs), `slice_fn` for scene ctor (sig `TAdSelectGameModeGC::TAdSelectGameModeGC(TObject *parent) : TObject(parent) {`, must_contain = all 10 mint-call lines ⇒ GT trip codes §3), each child ctor slice (§1 cites, signature-anchored), `init_slot_entries`/`append_entry`/`set_line`/`set_draw_depth`/`create_draw_line_ctrl`/`get_mode_data`/`render` REAL slices, `draw_line_task_data` data def `:21`, era-arm VERBATIM line for case5 (H3) |
| H3 | gen | `p9_counted_scene_mint(5);` (T8c C-1 typed text — absent ⇒ STOP-4) | 1 | case5 arm → VERBATIM `game_mode_scene_instance = new TAdSelectGameModeGC(tl_01);` + add that exact line to the `for probe in (...)` era-line guard tuple (probe tuple needle `"game_mode_scene_instance = new TAdTrialAgreementGC(tl_01);",` count 1); loud-arm guard arithmetic UNCHANGED (case5 was already non-loud post-T8c; T9a Δ0 on `n_loud`) |
| H4 | prelude | T3 §2.3 landed tail `TParticleCtrl *create_particle_controller(const Vec *pos, s32 id, s32 use_self);` ([after-T3] quote; HEAD has the pre-T3 shell block instead — precondition gate, stop-1) | 1 | append S18 carrier block: `struct TAdSelectGameModeGC : TObject` (REAL ctor decl, `cursor`/`guide` members, era header cites), child carriers per §1 header cites (members the VERBATIM ctors touch + full arrays where era declares), `TAdSelectTxtLayout/TAdSelectTxtEntry/SelectGameModeButtonRects/SelectGameModeTextLayouts/SelectCursorQuad` structs, fwd `TAdSelectTxtSubGC`/`TAdDrawLineCtrl` (counted, no defs), `void *draw_line_task_data;` extern, `get_localized_text_entry` decl, `extern TObject *g9_reg_seq[256]; extern int g9_reg_n;` + §3 counters externs |
| H5 | ladder7 prelude | T3 §2.2 landed ctor line `TObject(TObject *parent) : m_up(parent) {}` ([after-T3] quote) | 1 | registration-seq hook: `TObject(TObject *parent) : m_up(parent) { if (g9_reg_n < 256) g9_reg_seq[g9_reg_n++] = this; }` — behavior-quiet, NO note (vector-quiet, T2 §3 law), def of the two arrays in seam H6; suite-safe fallback = census T9a pricing (children counted-stub shells) if any byte-green suite drifts (stop-5) |
| H6 | seam | `int g9_tail_calls[6];` | 1 | counters below the post-T8 block (EV-5 stacking): `TObject *g9_reg_seq[256]; int g9_reg_n;` + `int g9_smode_ctor, g9_dl_ctrl_fires;` |
| H7 | seam | `s32 TLanguage::set_language(s8 lang)` | 1 | stack after T3's S16 counted defs: `TAdDrawLineCtrl::TAdDrawLineCtrl(TObject*,DrawLineGroup*,f32)` COUNTED (`g9_dl_ctrl_fires++; g9_note("x:dl-ctrl");`), `copy_vec2` REAL twin, `get_localized_text_entry` REAL-on-interned-twin def (or retarget if T7 landed a plain-name def — intake grep, EV-T7) |
| H8 | test | [after-T8] file tail (T8c G-8 CHECK block close; intake anchor = last block before EOF) | 1 | append HG3.290/S18 golden + canary block (§3; intake number-collision check — 285-289 referenced as planned rows, 286 = pump-flip rung, never reuse) |
| H9 | test | [after-T8] T8c G-8 leg text containing `g9_scene_mint[5/6/21/3]` | 1 | retarget case5 leg: counted-mint witness → REAL-ctor witness (`g9_smode_ctor` + `title_scene`-style era stores, T3 §2.4 grammar); legs for 6/21/3 unmoved; disclosed receipt move |

## 3. GATES

- **Era-order registration (G-1):** `g9_reg_seq` slice after one case5 mint == exactly 9 entries,
  order M1..M9 by `m_name` (`TAdBackGC,TAdBackTxtGC,TAdRayGC,TAdTitleGC,TAdTitleTexGC,
  TAdSelectTxtGC,TAdSelectTxtGC,TAdSelectCurGC,TAdGuideTxtGC` = era lines :93-:110); M10 call site
  registers NOTHING (NULL law `:161-164`); scene itself +1 at :341 mint (parent tl_01). Two-source
  vs §1 rows.
- **G-2 era-store golden:** `m_up==tl_01`; M1 depth -400.0f + render_direct=1; M2 depth
  0.0025641026f; M3 state=0/frames=-1; M4 rects[8] v-band 0.3125..0.390625 (title 4, off=0) all
  u0=0/u1=1; M5 alpha=51, rects/rest_pos literals; M6/7 entries: value 6/7, index 0..7, position
  == layout row, text_id==row value (era `:109` quirk preserved — field is text_id), lines NULL;
  M8 entry_count==2, quads[0/16/32] literals `{185,198}/{155,250}`+size, entry_alpha all 0,
  draw_depth==0.5555556f, cursor_size {302,28}; M9 text[0..1]==interned 0x15:0/1 pointers,
  previous_text=="" before ctor's set_line fired first-time (alpha 0); `cached_mode_value==0`.
- **G-3 layout const byte-identity:** emitted `:34-36` lines == `git show 8369a016f` bytes (tolerance-zero
  f32 equality on 14 literals; census T9a row law).
- **Canaries + trip codes:** **GT-SM01..10** — gen-side: H2 must_contain list = the 10 mint-call
  lines; a planted-missing-child (slice variant dropping one line) fails loud at gen with the line
  quoted (build-time teeth, no fake). Runtime, T3-282c/d in-process grammar: **SM-C1
  (HG3.290c) planted-extra-registration** — set `draw_line_task_data` to a planted non-NULL
  sentinel, direct-mint scene ⇒ exactly 3 extra `x:dl-ctrl` notes + 12 registrations MUST trip
  G-1's count-9 (proves the count and the NULL law are load-bearing); restore NULL + harness
  snapshot/restore (T3 282c restore grammar). **SM-C2 (HG3.290d) planted-wrong-parent** —
  `new TAdSelectGameModeGC(tl_camera)`: scene `m_up==tl_camera` while M1..M9 registrations still
  chain `m_up==scene` (witness: seq-slice length 9) — golden's `tl_01` witness discriminates.
- **Meter delta (machine-counted):** current `grep -c "CHECK("` at HEAD `a0dded4` = **64 → 63/63**
  (audit-3 −1 law, re-grepped THIS turn). T9a **+5** (G-1/G-2/G-3 + SM-C1/SM-C2; H9 retarget adds
  none) — from the post-T8 **landed** baseline; intake re-grep governs; this sheet does NOT number
  against unlanded T6b/T7/T8 (T8 §3 grammar).
- **Color wants typed: ZERO.** Future T9c ARGB composites (cursor `(entry_alpha[i]<<24)|0xFFFFFF`
  `TAdSelectCurGC.cpp:31`; guide `TAdGuideTxtGC.cpp:14`) are HOLD-a3 rows: any want = V-bitrep
  values with `a3-convicted` stamp ONLY (rc-retype §8.1 + a3-fix §2 tables; BB-anchor `a0dded4`
  corroborates idx0-white, no polarity discriminator), never landed values.
- **Zero-pin promise (machine-grepped THIS turn):** submodule checkout + gitlink @`8369a016f`;
  `c5dbc75d…`/18011 B composite + `d5ede9bb…` capture + `0da56e92…` canvas UNMOVED (zero gx/dl
  writes); `L9S2_*` macros + 33 sites never opened; a3-fix file list (`gx_logo_clut.h`,
  `gx_menu_driver.cpp`, `gx_menu_dl.h`) disjoint BY FILE; v6 dirty 13 zero overlap (§4);
  `bringup.mk`/`link.mk`/waivers/`run.sh`/`preview.sh`/`gx_dl.mk`/`host/input/**` UNEDITED;
  `AdDrawLineTask.prs` bytes never read on this lane (data-class ask rides supply lane; census
  stop-2 honored); synth-epi artifacts (gitignored path-class) untouched.

## 4. COLLISION MATRIX + RECEIPTS

Per-file rows (this lane's 5 host files + doc vs live lanes):

| file | v6 dirty 13 | v7 (unknown set) | T3 | T7/T6b | T8 | T9b/T9c | synth-epi |
|---|---|---|---|---|---|---|---|
| `gen_ladder9_trial.py` | NONE | [post-v7] re-anchor all needles (include wave touched ladder9 glue TU) | H2 shares S8-comment needle; H1 shares chs2 line — serial after T3, intake re-count | NONE | H3 needle IS T8c output — serial after T8c | T9c may extend SRC for draw slices (append-only) | NONE (its files = gx/dl + local_assets) |
| `ladder9_trial_prelude.h` | NONE | [post-v7] re-anchor | H4 appends after T3 §2.3 tail | NONE | rides T8's decl adds (disjoint lines) | T9b adds run_task decls | NONE |
| `ladder7_run_prelude.h` | NONE (dirty has types.h, NOT this) | [post-v7] re-anchor (class A touched ladder7 TUs) | H5 extends T3's ctor line — serial after T3 | NONE | NONE | T9b/T9c silent | NONE |
| `hg3_trial_seam.cpp` | NONE | [post-v7] re-anchor (its .o was RED) | H6/H7 shared needles `g9_tail_calls[6]`/:44 + `set_language` — EV-5 stack-below | NONE | H6 below T8a A-3 block | T9b counters append | NONE |
| `hg3_trial_test.cpp` | NONE | [post-v7] re-anchor (its .o was RED) | append-only vs T3 282 | append-only vs T7 legs | H8 tail + H9 retarget (ONLY expectation edit) | T9b inserts its own block after | NONE |
| `include/types.h` | **v6 F3 dirty** — read-only dep (AT_ADDRESS weak, proven 16/16), NEVER edited here | — | — | — | — | — | — |
| `docs/p3-t9a-presheet-1.md` | own path | disjoint: v7 owns `p3-repin-426-4.md` path; synth-epi/BB/attract/audit-4 paths never touched | | | | | | |

**MOVES on landing:** hg3_trial meter +5 (grep figure, §3); `ladder9_trial_glue.cpp` regen
manifest + fnv MOVES (gen edited — fail-loud drift guard certifies); T8c G-8 case5 leg retargeted
(H9, disclosed per T3 witness-retarget precedent); L9-1 loud-arm roster note: Δ0 (21 loud post-T8c
stays 21). **STAYS:** all landplan §5 suite figures except hg3_trial; T8 fade legs G-1..G-7; T7/T6b
vectors (never re-arm); 286 armed-world vectors; S11/S12/S13 landed bodies (probe tuple extends,
never rewrites); every inherited zero-pin promise; synth-epi artifact fnvs; pins trio; L9S2_*.

## 5. EVENTS / SPLIT / STOPS / OPEN QUESTIONS

**Events: 2 typ / 3 cap** (census T9a row; cap +1 = [post-v7] or [after-T8] re-anchor retry).
**Split line:** T9a = this structural rung (ctor-time registration only, zero walk-tick of
children — child run_task/render have NO defs, link error by design); **T9b = inputs on walk
(nav delay-6/period-1 + wrap-2, `wait_directions_released` gate, confirm mask-4, back mask-2 →
state-8 store; the 286 pump-flip remains T9b's precondition, census T9b row/stop-5: nav reads cis
`controllers[0]`, back/confirm read physical bank — never collapse);** T9c = draw/supply legs per
census §4 + synth-epi (GX_EPI_* hooks, driver-side, separate binary).

Stops (any ⇒ STOP that leg, receipt, never paper over):
1. T3/T6b/T7/T8 or v7 unlanded at intake ⇒ T9a does not start (stacked-after law).
2. Any needle absent/ambiguous ⇒ STOP that hunk, re-anchor from §2 quotes at seat HEAD; drifted
   range without mapped twin ⇒ pin-flag receipt.
3. v7 lands new hunks inside the 5 files beyond include-policy (e.g. rewrites S13 machinery) ⇒
   re-derive §2 + §4 matrix before typing.
4. `p9_counted_scene_mint(5)` absent (T8c variant seat-desugared) ⇒ STOP H3/H9, re-anchor case5
   arm from era line `game_mode_scene_instance = new TAdSelectGameModeGC(tl_01);` at post-T8 HEAD.
5. H5 seq-hook drifts any byte-green suite ⇒ revert hook, fall back to census pricing (children
   counted-stub shells with `x:*` note vector + T3-style 9/10-note golden); disclose variant.
6. Any color/pixel value typed, or `AdDrawLineTask.prs` routed through a GVM/GVRT walk ⇒ STOP
   (a3 HOLD; census stop-2).
7. A cite to `TAdSelectGameModeGC_802C4748.*` or any `TAdStorySelectGC` code/naming in T9a legs ⇒
   STOP (stale [post-v5], census stop-4; mode-4≠mode-5, census §0 naming honesty — owner footage
   ask still open).
8. Any byte-green suite drifts or a §3 pin moves ⇒ revert that leg, report.

Open questions:
1. HG3.290 numbering: intake collision scan vs landed T6b/T7/T8 block IDs (docs carry none).
2. `get_localized_text_entry` plain-name def may already land with T7's guide/text legs — intake
   grep decides H7 add-vs-reuse (EV-T7).
3. Does T8c mint 21/3 too (its C-1 minimum 5/6)? T9a touches case5 only; T8c's other arms stay.
4. M5 third rect (census open-Q4) — carriers declare full [3]; no assert on the unused rect.
5. synth-epi's N4 blob gives T9c **ctrl objects with zero line prims** — when the T9c seat arms
   `draw_line_task_data`, G-1's count-9 golden retargets to 12 there (that retarget is T9c's,
   pre-authorized by this row).

Discipline: zero builds, zero launches, zero disc reads; era reads object-level @`8369a016f`
(pin reported same-turn, checkout + gitlink untouched); host reads `git show HEAD:` at HEAD +
working greps, dirty v6 files never read as old-side, untracked `build/**` never read; disc paths
never printed; local_assets path-class names only; own-path add exactly docs/p3-t9a-presheet-1.md;
no -A, no amend, no push; no kanban; Scott Lowry identity.
*Claims==stat: docs/p3-t9a-presheet-1.md*
