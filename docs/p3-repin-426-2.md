# P3-REPIN-426-2 — typed re-pin batch v5: 6b38b53837 → 8369a016f (tip; sole authority for THIS landing)

Numbered extension of docs/p3-repin-426-1.md (v4, stays on disk). v5 is the **sole authority** for
landing the submodule pin 6b38b53837 → **8369a016f** (tip = e8a9f67dd + #427 + #428 + #429). It
carries v4 in full (v3 §1–2, v2 §4/§5, annex §8 included) plus the 4 tip-derived hunks of
docs/p3-repin-426-seat-datum-1.md §3, re-verified same-turn against `git show 8369a016f:<file>`
bytes, plus the B4 re-census the datum §5 deferred. Method: zero-build, zero-seat — scratch copies
of HEAD generators + `git archive` trees only; submodule checkout untouched detached clean
@6b38b53837, gitlink untouched; disc paths never printed; local_assets never touched.
HEAD at authoring: df1627e (generators byte-unchanged 8b9f29e..df1627e — diff is docs-only).

## 0. Tip facts (same-turn: submodule fetch + ls-remote + object reads)

- `git ls-remote origin master` = **8369a016f5f2ca900945c77e2c43a31989e13975** "Spell out sizes,
  types and declarations the source left implicit (#429)". Chain past recipe target: e8a9f67dd →
  758a381f0 (#427) → f88a484e4 (#428) → 8369a016f (#429). Datum §1 CONFIRMED.
- 758a381f0..8369a016f = **958 files, +8820/−8721** (`git diff --shortstat`) — CONFIRMED vs datum.

## 1. The 4 datum §3 hunks, typed (paste-ready generator edits)

Old sides asserted byte-exact-once at HEAD df1627e (V5-4's old side is byte-exact on the
ANNEX-APPLIED copy — annex §8 fires first per v4 §6 step 1c ordering).

V5-1 = datum 3a — gen_ladder9_trial.py:126, fst must_contains, #428 predicate strip
@src/pso/ui/font/TFontSmallTask.cpp:266 (tip byte-read this turn: `if (is_area_transfer_pending()) {`):
```
:126 -                "if (is_area_transfer_pending() != 0) {",
:126 +                "if (is_area_transfer_pending()) {",
```
V5-2 = datum 3b — gen_ladder9_trial.py:258, trial on_decline slice_line (×3rd site; annex counted
×2; tip @src/pso/ui/frontend/TAdTrialAgreementGC.cpp:38 verified this turn):
```
:258 -     *slice_line("trial", "void TAdTrialAgreementGC::on_decline() { request_main_phase((saddr)((void*)0)); }"), "trial")
:258 +     *slice_line("trial", "void TAdTrialAgreementGC::on_decline() { request_main_phase(MAIN_PHASE_RESET); }"), "trial")
```
V5-3 = datum 3c — gen_ladder6_slices.py:193, MANIFEST resolve_texlist_entry sig, #429 spell-out
@src/pso/system/MatrixStack.cpp:205 (tip sig verified; its ×3 EDITS stamp lines `table =
texlist->textures;` / `entry->texture = slot;` / `entry->texture = state;` all present in tip body —
re-confirmed this turn, so the 3 d96a8/resolve EDITS need NO retypes):
```
:193 -     "s32 resolve_texlist_entry(s32 *texlist_arg, u32 idx, s32 *out_surface, u32 *out_tlut) {"),
:193 +     "s32 resolve_texlist_entry(NJS_TEXLIST *texlist, u32 idx, s32 *out_surface, u32 *out_tlut) {"),
```
V5-4 = datum 3d — gen_input_pump.py:126 traced line. Annex typed `is_split_screen_active()`
@758a381f0; at tip ControllerInput.cpp:456 = `if (is_split_screen()) {` (bare; two symbols
coexist — is_split_screen_active() still lives elsewhere, e.g. TShopWindowBase.cpp:22):
```
:126 -add(CIS, cis, "void bind_controller_devices(void) {", ["*slot->conn & 1", "is_split_screen_active()", "controller_default_pad_state;"])
:126 +add(CIS, cis, "void bind_controller_devices(void) {", ["*slot->conn & 1", "is_split_screen()", "controller_default_pad_state;"])
```
(At raw HEAD df1627e the fragment reads `"is_split_screen() != 0"`; V5-4 old side = post-annex form.)

## 2. FULL dry-run proof @ tree_8369a016f — 9/9 PASS

Complete typed set = v3 §1a–1h + v2 §4.1–4.5/§5 + v4 §2a–2h + annex §8 + §1 above:
**96 edit rules → 103 literal replacements** (8× release-strip ER_ROWS rows + 2-step chains
expand the count), every old side byte-matched its anchor EXACTLY once in HEAD df1627e generator
copies (applier asserted; zero misses). Scratch generators run against `git archive` tree 8369a016f:

| # | generator | rc | receipt |
|---|---|---|---|
| 1 | gen_ladder9_trial | 0 | 23 slices + 2 tables; census-62 guard holds; create_mode_scene 4 verbatim + 25 loud arms |
| 2 | gen_ladder8_walk | 0 | ER_ROWS **22/22** byte-validated @era :343 (incl. annex row5/row12); LOGO 18-ptr; reset MAIN_PHASE_LOGO ×4 |
| 3 | gen_ladder7_runframe | 0 | 24 slices + 5 anchors (row5 anchor = init_char_create_scene form) |
| 4 | gen_ladder6_slices | 0 | 37 slices, 16 adapter rules (d96a8/init LB-7 = []; datum-c sig retype fires) |
| 5 | gen_ladder6_logo | 0 | request_main_phase :222, TLogo::run_frame :94, Ginja legs — verbatim |
| 6 | gen_font_statics | 0 | 43 geometry present-asserts; era sha 9276e4e20748f36e…; 4 regex rewrites fire |
| 7 | gen_input_pump | 0 | 60 slices; V5-4 chain PASS |
| 8 | gen_hg2_static_tree | 0 | **HG2-CENSUS 81/81 + rider matched at tree_tip** |
| 9 | gen_waivers (B4) | 0 | §3 numbers below |

Existence loop (v3 S21 regime, post-§2e mapping): every `src/pso/…`+`include/pso/…` literal in
bringup.mk, host/link/link.mk and the 7 edited generators resolves alive in tree_8369a016f — sole
pre-mapping dead = bringup.mk:509 `include/pso/unk/text_803DAFA8.h`, fixed by the already-typed
v2 §5/§2e row. No 10th guard fired. **No new drift class beyond datum §3.**

## 3. B4 re-census @8369a016f (datum §5 item, now measured)

gen_waivers @HEAD TSV vs tree_tip: sites 3463 (e8a9f67dd) → **3468** (+5), waived **99/31 types
UNCHANGED** (byte-identical waived-set vs e8a9f67dd run this turn), keep-flags 3369.
Gained flag-names (all KEEP): ArmorPmtRecord_size, ItemToolPmt_size, MagPmtRecord_size,
UnitPmtEntry_size, WeaponParams_size. Stop #19 legs: waived regression = none new vs v4 §5;
DENY_FORMAT_ROOTS among gained = ∅ → **#19 re-measured PASS**.
H-I class re-screen (the #428/#429 dead-edge question): all 36 tracked-host `#include "pso/…"`
edges vs tree_tip = 27 alive, **9 dead = exactly v4 §2f H-I1..6 (7 rows incl. ladder4/5_test) +
v2 §5 text_803DAFA8.h** — ZERO new dead edges introduced by #428/#429. All 8 successor headers +
MainPhase.h + MemoryMove.cpp exist at tip (independent re-check this turn; datum §4 confirmed).

## 4. Landing order — UNCHANGED vs v4 §6

Same 1a→1g order with target e8a9f67dd→8369a016f; V5-1/V5-2 fold into step 1c (generator
enum/pump/chs2 block), V5-3 into 1b (after §2e SRC d96a8 remap), V5-4 into 1c after the annex
pump line. Detach, regen, B4, gates (≤1 + 1 fix iteration; 14 EXIT=0 lines; composite sha
c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb byte-equal) all as v4 §6.
Still seat-only: §2d mk 26-NEEDLE body sweep re-verification at tip (v4 typed at e8a9f67dd;
existence loop here covers paths only), era-include compile exposure, S19 post-t_seq9fix
re-anchor (§2i), h2g/g2h stamp compile (stop #20 carries).

## 5. Stop-conditions v5

v4 #17–#22 carry VERBATIM (target sha reads 8369a016f; #22's §3 receipts = this doc's table).
New: **23.** B4 at seat: waived set ≠ 99/31 or any §3 gained name arrives waivable/DENY — STOP B4,
re-datum (this doc's §2 numbers were machine-derived on HEAD TSV; TSV re-key changes = integrator).
**24.** any V5 hunk old side absent/duplicated at seat apply (tip moved again past 8369a016f) —
STOP, re-datum; never edit guards blind.

## 6. EXACT-count coverage proof (datum consumption)

- §3 items a,b,c,d (4/4) → typed V5-1,V5-2,V5-3,V5-4 — orig→typed 1:1, each fired in §2 dry-run.
- §4 successor sweep (14 fact-rows: 6 H-I successors + MainPhase.h + S23 include + PadSlot ×1 +
  ControllerHoldFrameBlock ×1 + ADXF_Open ×2 + move_data ×1 + find_gvrt −1-line + MAIN_PHASE
  enum + SystemBootInit table + dispatcher + reset ×4) → consumed as premises, re-verified this
  turn (existence loop + g6s/g7/g8 PASS; −1-line cite = needle-text unaffected).
- §5 deferred items → B4 re-census: consumed, §3; §2d 26-needle sweep + compile exposure +
  composite sha: remain seat (disclosed §4).
- §1/§2 premise rows (tip facts, 7/8 table, 96-set) → re-derived independently (§0, §2).
- §6 recommendation → this doc IS the addendum. **Nothing unconsumed.**

## 7. Verdict

**SEAT-READY: YES.** 9/9 dry-run PASS at tree_8369a016f under the complete typed set; B4 re-census
PASS with zero new dead era-include edges; no 10th guard; landing order unchanged. Batch lands on
tip-at-execution per merge-event SOP — if origin/master moves past 8369a016f before seat, stop #24
governs (re-datum, no blind renumber).

ZERO-BUILD; submodule read-only (fetch + object/archive reads only, gitlink untouched); disc paths
never printed; local_assets never touched; own-path add exactly one doc; no -A, no amend, no push,
no kanban.
Claims==stat: docs/p3-repin-426-2.md
