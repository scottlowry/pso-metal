# P3-REPIN-430-1 — v8-band delta census + typed recipe: 8369a016f → da80bba99 (#430 naming wave), chains AFTER v7

Numbered extension per versioning law. Covers **8369a016f..da80bba99 ONLY**; fires after the v7
seat-residue batch (p3-repin-426-4 lane) lands green at 8369a016f. HEAD at authoring: 2d844a9
(same-turn; v7 sheet NOT yet on disk — lineage consumed instead: v4/v5/v6 docs + both seat-stop
datums + seat-datum-1, all in full). Submodule detached clean @8369a016f, checkout+gitlink
untouched; object/archive reads only. Method = v4 regime: HEAD generator copies + `git archive`
scratch trees; fail-loud dry-runs BEFORE any tracked edit. ZERO-BUILD; disc paths never printed;
local_assets path-class only.

## 0. Band facts (same-turn: fetch + ls-remote + object reads)

- da80bba99 "Name constants and write literals by what they mean" (#430, Elias843) = tip, ONE
  commit past pin. **1255 files (M1250/A5/D0/R0), +17645/−16599** — task-card upstream-fact said
  "100 files": REFUTED, disclosed (name-status + shortstat this turn).
- Added headers: `include/pso/item/Meseta.h`, `math/IntLimits.h`, `object/base/EntityId.h`,
  `system/ArrayCount.h`, `system/FourCC.h`. Character = hex→decimal literal rewrites,
  `FOURCC_LE('G','V','P','L')`-style macro naming, `ANGLE_DEGREES(30)` angle naming, float
  de-parenthesizing (`(6.4e+02f)`→`640.0f`), line insertions shifting fixed-line anchors.
- config/GPOE8P/psov3/symbols.txt: 21 rename pairs (42 lines); config.yml: **0** changed lines
  this band. Machine list orig→new of all 21: get_flag_b4__9TObjEneDDFv→test_motion_held;
  send_6x7c_reset__10TChallengeFv→send_6x7c_request_all_records; is_flag_b0_4__10TObjPlayerFv→
  test_motion_blending; is_lobby_floor_15__15TFontSmallLobbyFv→is_current_area_lobby;
  check_stat_flag_41c/check_flag_at_41c/set_flag_41c_bit1/clamp_stat_41c→mark_{meseta,exp,level,
  stat}_clamped; check_flag_04000000→check_flag_400000; run_if_flag_10→follow_target_if_motion_held;
  apply_damage_and_reset→clear_override_speed_and_velocity; reset_and_flag→clear_velocity_and_
  override_speed; set_field_d4_and_flag_200→set_override_blend_speed; set_bit1_at_40→clear_ready_flag;
  update_ready→set_ready_flag; check_flag_at_40→clear_donated; set_flag_40_bit5→set_donated;
  check_flag_24576→test_action_6000; test_flag_16→test_action_10; is_state_1f__14TBoss6PlotFalz→
  is_in_olga_flow_area; camera_offset_index_table__12TBoss8Dragon→part_stat_param_ids.
  All mangling-level; **fleet grep of the 21 old names over host/ + build/gen_waivers.py + data/ +
  all ten paper docs = 0 hits** — symbols.txt renames do NOT touch our anchor surface.
- Needle-file census: 48 era-path literals in gen_*.py+bringup.mk+link.mk → **33 changed** in band;
  all 5 hg2-census TUs among them. 25 host `#include "pso/…"` era edges: 0 dead at pin, **0 dead at
  tip** (no H-I class regression). 6 prelude-header era-path cites: 0 changed.

## 1. Generator impact rows (dry-run 9 vs tree_da80bba99; control 9/9 PASS vs tree_8369a016f)

Initial tip verdict: g9/g7/g6logo/fs/pump/hg2 FAIL, g8/g6s/waivers PASS. After §2 typed set:
**9/9 PASS** (receipts scratch v8/out_tip2). Teeth planted: all 6 patched gens FAIL vs tree_pin ✓.
- gen_ladder8_walk / gen_ladder6_slices: UNMOVED at tip — checked, no action (ER_ROWS 22/22,
  MAIN_PHASE stores, census-62, resolve_texlist sig all survive #430).
- gen_waivers (B4): **header+status byte-identical pin→tip** (diff -r empty; ACTIVE waived 2924
  types 1549) — v8 seat needs NO waiver re-pin; stop-#23/#25 numbers carry.
- mk shell glue (v6 §2 battery, guard bodies vs tip from CURRENT dirty mk = post-v6/v7 state,
  disclose): bringup 9 recipes — 8 GREEN incl prs_glue F1, fade anchors 308/320/330, move_data
  sig :8, TLogo both F5 needles present; **1 RED: ladder4_gvr `case 0x58494247:` dead** (→F7-9
  below). link.mk 4 recipes needles byte-checked at tip: all ALIVE.

## 2. Typed bump recipe (paste-ready; old sides asserted count==1 in HEAD copies THIS turn)

Apply post-v7-landed HEAD; re-assert old-sides at seat (stop #24 grammar).

gen_ladder9_trial.py:
```
:107 -    'char pso_system_card_filename[0x20] = "PSO_SYSTEM";',
:107 +    'char pso_system_card_filename[32] = "PSO_SYSTEM";',
:132 -     ["TAdMultiChgGameModeGC::sync_mode_state();", "multi_chg_game_mode_state = 0x17;", …
:132 +     ["TAdMultiChgGameModeGC::sync_mode_state();", "multi_chg_game_mode_state = 23;", …
:152 -                "scene_light_state.direction.y = -1.0f * sin_table_lookup(0x1555);",
:153 -                "c = cos_table_lookup(0x1555);",
:152 +                "scene_light_state.direction.y = -1.0f * sin_table_lookup(ANGLE_DEGREES(30));",
:153 +                "c = cos_table_lookup(ANGLE_DEGREES(30));",
```
gen_ladder7_runframe.py:
```
:153 -                "GXSetViewport((0.0f), (0.0f), (6.4e+02f), (4.8e+02f), (0.0f), (1.0f));",
:153 +                "GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);",
```
gen_ladder6_logo.py:
```
:57 -                    ["case 0x4C505647:", "move_data(palette->data, chunk->data, word - 8);",
:57 +                    ["case FOURCC_LE('G', 'V', 'P', 'L'):", "move_data(palette->data, chunk->data, word - 8);",
```
gen_font_statics.py (11 present-assert patterns; 0x2EF/0xDCF28/0x2000/0x8000 etc. survive):
```
:35 -        r"set_render_rect\(NULL, 0x208, 0x100, 0x100\)",
:35 +        r"set_render_rect\(NULL, 0x208, 256, 256\)",
:36 +/etc — clear_words…0x40→64 | g->epoch = 0xF0→240 | init_and_load_tlut 0x80→128 |
DCFlushRange…0x80→128 | g\[0x80\]\.code→g\[128\] | return &g\[0x80\]→&g\[128\] |
menu_font_glyph_table\[0x100\]→\[256\] | i<0x1F→31 | j<0x100→256 | …\[0x11F\]→\[287\]
(exact 11 old/new regexes machine-listed scratch v8/round4.py; each fires count==1)
```
gen_input_pump.py:
```
:93 -add(CMS, cms, "void clamp_pad_axes(PADStatus *pad) {", ["0x59"])
:93 +add(CMS, cms, "void clamp_pad_axes(PADStatus *pad) {", ["89"])
   (p->timer = 0x23; → 35; ; repeat[i].timer = 0x23; → 35; — same hex→dec retype, ×2 needles)
```
gen_hg2_static_tree.py (line-anchor shifts + one literal form; census stays 81/81 + rider):
```
:35 -"src/pso/ui/frontend/TAdMcSelectCursorGC.cpp", 20, 1,   :35 +"…", 21, 1,
:37 -"src/pso/ui/frontend/TAdMcSelectMcGC.cpp", 14, 1,        :37 +"…", 15, 1,
:41 -re.compile(r'^static char texlist_null_name\[0x20\];$')  :41 +…\[32\];$
```
F7-9 bringup.mk :256 (ladder4 gvr; tip MatrixStack.cpp:173 = `case FOURCC_LE('G', 'B', 'I', 'X'): {`):
```
:256 -	 grep -qF 'case 0x58494247:' $@.body && grep -qF 'swap_gvrt_word(&len);' $@.body && \
:256 +	 grep -qF "case FOURCC_LE('G', 'B', 'I', 'X'):" $@.body && grep -qF 'swap_gvrt_word(&len);' $@.body && \
```

**Macro-supply seams (S25/S26 class, compile-visible, v6-F3 grammar):** emitted VERBATIM bodies now
reference `ANGLE_DEGREES` (g9 mfcg init slice) and `FOURCC_LE` (g6logo GVPL slice; mk gvr glue body).
Both era headers are pure-macro, zero-include, guard-safe: `include/pso/math/AngleUnits.h`
(`#define ANGLE_DEGREES(d) ((d) * 0x10000 / 360)`), `include/pso/system/FourCC.h`. Seat: add to
ladder9_trial_prelude.h + the g6logo consumer prelude + ladder4_gvr_prelude.h as
`#include "pso/math/AngleUnits.h"` / `#include "pso/system/FourCC.h"`; if g6l.c (C leg) needs it,
same include is C-safe. ANGLE_DEGREES(30)==0x1555 and FOURCC_LE('G','B','I','X')==0x58494247 are
value-preserved by the macro definitions above — regen fail-loud would catch renumbering.

## 3. Paper-sheet impact rows (per-doc, machine-counted)

| doc | era paths cited | in #430-changed set | exact line-cites inside changed files |
|---|---|---|---|
| T2 | 11 | 3 | **0** |
| T3 | 19 | 7 | **0** |
| T4 | 40 | 9 | **0** |
| T4b | 14 | 3 | **0** |
| T6 | 12 | 6 | **0** |
| T7 | 5 | 3 | **0** |
| T8 | 18 | 6 | **0** |
| T9a | 2 | 1 | **0** |
| brand-knob | 0 | 0 | 0 |
| a3-fix | 0 (byte/hash cites; tables re-derived from local_assets per audit4) | 0 | 0 |

No tonight-typed sheet carries a `path:line` cite into a #430-changed file → zero per-sheet cite
re-anchoring; file-level cites all name files that still exist (MISSING sweep: only pre-existing
`include/pso/unk/text_803DA798.h`, dead since #426, already remapped by landed v2 §5/v4 §2f).
v7-landed guards/regens: F1 prs guard, F2 link mirror, F3 AT_ADDRESS-weak, F4 link parse, F5
logo needles — ALL re-verified alive at tip §1 (only §2's one mk needle F7-9 dies). a3-fix §2 bank
fnvs ride local_assets bytes, pin-independent — UNMOVED by law.

## 4. Seat-ready + events

**SEAT-READY: YES, conditional** — (a) v7 batch green at 8369a016f first, (b) seat re-asserts every
§2 old side count==1 on post-v7 HEAD, (c) dry-run §7 before tracked edits. Events: **target 1**
(one make cycle: apply §2 + S25/S26 includes + regen 9 + full v6 §5 battery; zero waiver re-pin —
§1 B4 byte-identity). Cap 2: +1 for the macro-include seam compile class (v6-F3 precedent).

## 5. Stop-conditions (carry v4 #17–22, v5 #23–24, v6 #25–29 verbatim; new)

**30.** dry-run 9 generators vs `git archive` tree_da80bba99 BEFORE tracked edits — any FAIL whose
guard message is NOT one of §2's typed needles = NEW drift class: STOP, datum, no blind guard edits.
**31.** body drift fail-loud anywhere (slice must_contains, census shape, mk guard) at seat while
tree matches §1's tip receipts = recipe drift: STOP, disclose, re-type from same-turn tip bytes.
**32.** B4 regen at seat ≠ byte-identical to committed header (v6 §4 sha) — the band is
waiver-neutral per §1; any movement = re-census before pinning.
**33.** S25/S26 include fails to compile its consumer under prelude regime — STOP that seam,
read error (v6 stop-#27 grammar; scope = exactly ladder9/g6logo/ladder4_gvr consumers).

## 6. Open questions

1. v7 sheet (p3-repin-426-4.md) not landed at authoring — my §1 mk sweep ran the CURRENT dirty
   tree (v6 applied + v7 in flight); v7's hunks to bringup.mk gvr zone would need needle
   re-count at seat. Disjoint-by-claim otherwise.
2. Cosmetic class (§2h carry): "pin 6b38b53837" strings, hg2 emitted-header comment still quotes
   `texlist_null_name[0x20]` (text only, blob unaffected). Fold or errata.
3. Task-card "100 files" vs measured 1255 — integrator to correct the fleet fact sheet.
4. EntityId/Meseta/IntLimits/ArrayCount headers adopt era-wide literals (1255-file wave) — any
   FUTURE needle pinning such a literal dies same-pattern; §2's 17 hunks are tonight's full
   exposure, re-screen on next band.

ZERO-BUILD; fetch+object/archive reads only on external/pso-decomp; checkout+gitlink untouched
@8369a016f; disc paths never printed; local_assets path-class only; own-path add exactly
docs/p3-repin-430-1.md; no -A, no amend, no push, no kanban; Scott Lowry identity.
Claims==stat: docs/p3-repin-430-1.md
