# P3-REPIN-426-SEAT-DATUM-1 — v4 batch STOP at seat: tip moved past recipe band (#428/#429 untyped drift)

Card: re-pin batch v4 seat (build seat, sole builder). Status: **STOP — zero commits, zero build
events (0/4 used), working tree untouched, submodule stays detached clean @6b38b53837.** Consumer:
integrator (re-type v5 addendum or authorize the 4 tip-derived hunks below). Recipe authority:
docs/p3-repin-426-1.md (v4) + annex §8; method followed exactly: dry-run BEFORE touching tracked
files, `git archive` scratch trees only.

## 1. Tip-at-execution (same-turn, submodule fetch + ls-remote)

- origin/master tip = **8369a016f** "Spell out sizes, types and declarations the source left
  implicit (#429)". Beyond recipe target e8a9f67dd by THREE merges: #427 (758a381f0, annex-typed),
  #428 f88a484e4 "Test predicates as conditions instead of against zero", #429 8369a016f.
- 758a381f0..8369a016f = 958 files, +8820/−8721 (object-level diffstat). Character: predicate-form
  flips (`x != 0` → `x`, `x == 0` → `!x`) + explicit type/decl spell-outs + TU relocations.

## 2. Dry-run receipt @ tree_8369a016f (full typed edit set: v3 §1a–1h + v2 §4.1–4.5/§5 + v4 §2a–2h + annex §8; 96 typed replacements, 92 applied +4 regex-form in gen_font_statics — every typed old side byte-matched HEAD 3c086e8 exactly once)

| generator | rc @8369a016f | verdict |
|---|---|---|
| gen_ladder7_runframe | 0 | PASS (24 slices + 5 anchors) |
| gen_ladder8_walk | 0 | PASS — ER_ROWS 22/22 byte-match incl. annex row5/row12; MAIN_PHASE_LOGO stores; L8-2 `!= MAIN_PHASE_RESET` |
| gen_ladder9_trial | 0 | PASS (23 slices; census canary 62 re-fires) + 2 UNtyped fixes needed (d-a/d-b below) |
| gen_ladder6_slices | 1 → 0 | FAIL: untyped sig retype (d-c) |
| gen_ladder6_logo | 0 | PASS |
| gen_font_statics | 0 | PASS |
| gen_input_pump | 1 → 0 | FAIL: annex §8 typed line WRONG at current tip (d-d) |
| gen_hg2_static_tree | 0 | PASS — census 81/81 + rider re-fires |

All four probe-fails below were fixed from same-turn byte-reads of tree_8369a016f (NOT blind), then
9/9 dry-run PASS. Per card clause + integrator heads-up ("fail-loud guards = STOP with datum"),
the batch halts at seat rather than shipping untyped guard edits; typed hunks themselves all
reproduced at their e8a9f67dd claims (drift is #428/#429 + one annex under-scope, not recipe rot).

## 3. Untyped delta list (4 hunks; byte-exact tip sides; ready for v5 addendum or seat authorization)

a. gen_ladder9_trial.py fst must_contains — #428 predicate strip @TFontSmallTask.cpp:266:
   `'"if (is_area_transfer_pending() != 0) {'` → `'"if (is_area_transfer_pending()) {'`
b. gen_ladder9_trial.py trial on_decline slice_line — annex counted `request_main_phase(0)` flips
   as ×2; ACTUAL ×3 (this site uses the `(saddr)` pun form at e8a9f67dd):
   `"void TAdTrialAgreementGC::on_decline() { request_main_phase((saddr)((void*)0)); }"` →
   `"void TAdTrialAgreementGC::on_decline() { request_main_phase(MAIN_PHASE_RESET); }"` (@:38)
c. gen_ladder6_slices.py MANIFEST resolve_texlist_entry — #429 sig spell-out (v2 §4.1 listed it
   ALIVE at e8a9f67dd; home @src/pso/system/MatrixStack.cpp:205 at tip):
   `"s32 resolve_texlist_entry(s32 *texlist_arg, u32 idx, s32 *out_surface, u32 *out_tlut) {"` →
   `"s32 resolve_texlist_entry(NJS_TEXLIST *texlist, u32 idx, s32 *out_surface, u32 *out_tlut) {"`
   (its ×3 EDITS stamp lines `table = texlist->textures;` / `entry->texture = slot;` /
   `entry->texture = state;` all still present in tip body — verified.)
d. gen_input_pump.py :126 traced line — annex typed `is_split_screen() != 0` →
   `is_split_screen_active()` @758a381f0; at 8369a016f ControllerInput.cpp:456 = `if
   (is_split_screen()) {` (bare form; `is_split_screen_active()` still lives elsewhere, e.g.
   TShopWindowBase.cpp:22 — two symbols coexist). Typed side must become: `"is_split_screen()"`.

## 4. Successor/supply sweep at tree_8369a016f (all PASS — no further drift class found)

- All H-I1..6 successor headers + S23 MainPhase.h + §2e new homes exist; PadSlot `struct PadSlot {`
  ×1 @ChunkMaterialState.h:21; ControllerHoldFrameBlock ×1 @ControllerInput.h; ADXF_Open ×2
  @audio/Adxf.h; move_data sig unique ×1 @MemoryMove.cpp:8 (S20 holds);
  find_gvrt_texture_chunk(GvrTextureDesc *desc,…) @system/MatrixStack.cpp:158 (recipe cite :159 =
  −1 line, needle-text unaffected); MAIN_PHASE_RESET=0 / MAIN_PHASE_LOGO=1 @MainPhase.h:13-14.
- SystemBootInit.cpp@tip:343-365 table = v3 §1c + annex rows byte-exact; dispatcher `while
  (main_phase_state.cur != MAIN_PHASE_RESET)` :373; reset_main_phase_state = MAIN_PHASE_LOGO ×4.

## 5. NOT reached (moot under STOP; re-verify at v5 seat)

- B4 gen_waivers at 8369a016f: §5 census (3463 sites/99 waived/176 gained) was typed for
  e8a9f67dd — #429 spell-outs likely move LAYOUT_ASSERT site text; stop #19 must be re-measured.
- §2d mk 26-needle sweep, era-include edge compile exposure, composite-sha gate
  (c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb, stop #16): zero build events.
- Host seam edits (S1–S24 + H-I1..6 + chs2 + D-426-1): typed old sides verified only via generator
  scratch copies; host files untouched at seat time of this datum.

## 6. Recommendation

v5 addendum = this doc's 4 hunks on the v4 doc, plus B4 re-census at 8369a016f; everything else
re-fires PASS at current tip as measured above. Batch lands on tip-at-execution per merge-event
SOP (never bounce intermediate tips): current origin/master ls-remote at seat time governs.

ZERO-BUILD datum; disc image paths never printed; local_assets never touched; submodule read-only
object/archive reads only; own-path doc only; no -A, no amend, no push, no kanban.
Claims==stat: docs/p3-repin-426-seat-datum-1.md
