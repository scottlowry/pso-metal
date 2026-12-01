# P3-PINBUMP-1 — diff-ready re-pin recipe `8369a016f → 4792e06d5a` (class-parameterized; ZERO-BUILD, object-level + scratch dry-runs only)

**Zero-pin-move promise: this sheet edits NO tracked file except itself. Submodule gitlink + checkout untouched @`8369a016f`; 13 dirty v6 baseline files untouched; no build, no run.sh, no test binary.** Method = `git show`/`git ls-tree` object reads + `git archive` scratch trees + generator invocations writing ONLY to scratch (all six gens take output paths via argv — verified from source; no other writes). Disc paths never printed; local_assets path-class only.

## 0. Target facts (same-turn)

- Upstream remote HEAD == `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`; **PR #432 OPEN, unmerged at authoring** → target = `4792e06d5a`. Parameter: `TARGET` = then-current tip at seat; §5 lists the rows that re-anchor iff `TARGET != 4792e06d5a` (i.e. #432 lands first — then fold-in is cite-shift only, zero extra generators, per p3-pr432-prescreen-1 §3).
- Dry-run matrix run THIS lane on `git archive` scratch trees (out→scratch only): control pin **6/6 PASS**; at tip pre-patch: `gen_ladder6_slices` PASS, `gen_ladder8_walk` PASS, `gen_ladder7_runframe`/`gen_ladder9_trial`/`gen_ladder6_logo`/`gen_input_pump` FAIL (first-dead-guard each). Post-§1-typed: 5/6 PASS; pump stops at Class-R (see §4 stop-1). Teeth law held: patched l9/pump FAIL vs pin tree (rc=1) ✓.
- **Census-431 corrections (disclosed, machine-verified this turn via `git ls-tree` both ends):** gen_ladder9_trial moved inputs = **5/8, not 6/8** (`TAdTrialAgreementGC.cpp` blob `c63bd37d5` IDENTICAL pin→tip); moved-input total = **34, not 35**. Distinct queued-sheet moved blobs = **14** (16 doc-rows; census "15" double-counted a row).

## 1. Generator guard rewrites (typed, paste-ready; old-sides count==1 vs HEAD copies THIS turn; re-assert at seat per stop-#24 grammar)

`gen_ladder6_slices.py` / `gen_ladder8_walk.py`: **NO guard edits** (green at tip as-is). Their SRC/F short-key labels (`dd5e0` etc.) are historical, not validated; runtime `source-sha` prints are informational.

gen_ladder7_runframe.py:
```
:153 -                "GXSetViewport((0.0f), (0.0f), (6.4e+02f), (4.8e+02f), (0.0f), (1.0f));",
:153 +                "GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);",
```
gen_ladder9_trial.py (4 rewrites; l9 then GREEN at tip):
```
:107 -    'char pso_system_card_filename[0x20] = "PSO_SYSTEM";',
:107 +    'char pso_system_card_filename[32] = "PSO_SYSTEM";',
:132 -     ["TAdMultiChgGameModeGC::sync_mode_state();", "multi_chg_game_mode_state = 0x17;", "game_mode_scene_change_state = 1;"]),
:132 +     ["TAdMultiChgGameModeGC::sync_mode_state();", "multi_chg_game_mode_state = 23;", "game_mode_scene_change_state = 1;"]),
:152 -                "scene_light_state.direction.y = -1.0f * sin_table_lookup(0x1555);",
:153 -                "c = cos_table_lookup(0x1555);",
:152 +                "scene_light_state.direction.y = -1.0f * sin_table_lookup(ANGLE_DEGREES(30));",
:153 +                "c = cos_table_lookup(ANGLE_DEGREES(30));",
```
gen_ladder6_logo.py:
```
:57 -                    ["case 0x4C505647:", "move_data(palette->data, chunk->data, word - 8);",
:57 +                    ["case FOURCC_LE('G', 'V', 'P', 'L'):", "move_data(palette->data, chunk->data, word - 8);",
```
gen_input_pump.py — **Class-L hunks only** (4 rewrites; then pump reaches §4 stop-1):
```
:93  add(CMS, cms, "void clamp_pad_axes(PADStatus *pad) {", ["0x59"])                     → ["89"]
:95  [..., ["pad_slot_state_buffer[0x5A]", "PADRead(pad_status);"])                       → ["pad_slot_state_buffer[90]", …]
:148 add(KBS, kbs, "void KeyboardKeyState::reset_inactive_keys() {", ["p->timer = 0x23;"]) → ["p->timer = 35;"]
:152 add(KBS, kbs, "void KeyboardKeyState::clear_key_state() {", ["repeat[i].timer = 0x23;"]) → ["repeat[i].timer = 35;"]
```

**Pinned era-sha manifest:** only tracked sha256-pinned manifest = `host/input/input_slices.sha256` (4 ERA lines + per-slice shas; header line stale "pin 6b38b53837", generator writes "tip 8369a016f" — bump rewrites wholesale via generator, never by hand). New ERA content-sha256 prefixes at `4792e06d5a` (seat: full lines from generator run): ControllerInput.cpp `8960cbf531464ef8…`, ChunkMaterialState.cpp `76236fb1ef86aa3e…`, KeyboardKeyState.cpp `339a971777bf41a2…`, TObjChara.cpp `4ccedf10e157173f…`. Bump also refreshes gen_input_pump.py:221 header string `tip 8369a016f` → `tip <TARGET-short>`. `waiver-header.sha256` / `vi_slice_manifest.txt` are host-owned — UNMOVED class.

**Blob-sha pin→tip table (computed now; class = role):**

| era path | pin | tip | roles |
|---|---|---|---|
| src/pso/system/ControllerInput.cpp | 8e9250612 | f667017a5 | pump+l7 input |
| src/pso/render/ChunkMaterialState.cpp | da2562d05 | 3bfb62517 | pump+l6s |
| src/pso/ui/keyboard/KeyboardKeyState.cpp | 741792050 | 69f672a4e | pump |
| src/pso/object/base/TObjChara.cpp | 409128c91 | c8dce387a | pump math homes |
| src/pso/render/TextureLoad.cpp | df9603faa | 8845d0385 | l6s dd5e0 |
| src/pso/system/MatrixStack.cpp | 4a8909c57 | 4afcd0b84 | l6s d96a8 |
| src/pso/render/psoLoadTexture.cpp | 5d612da8e | bfb81a9c1 | l6s plt |
| src/pso/player/PrsTextureLoad.cpp | 9d154abf0 | 91b60e88a | l6s top |
| src/pso/render/GinjaModelQueue.cpp | 65df4d99b | c96de5605 | l6s gmq |
| src/pso/render/GinjaTextureHeader.cpp | 2d3c1cb0b | 3cc861296 | l6s+logo gth |
| src/pso/ui/keyboard/SystemBootInit.cpp | 6ec920b64 | 992eea124 | logo+l7+l8 |
| src/pso/ui/TLogo.cpp | a90e8bb2d | eab22590a | logo+l7+l8 |
| src/pso/render/gjSystem.c | c42d2ef54 | 775296505 | logo+l7 |
| src/pso/render/ScreenSpriteDraw.cpp | 95fb13e07 | 7067bc34a | l7 rt |
| src/pso/effect/particle/EffectRender.cpp | 72f75b907 | 72f75b907 | l7 er **UNMOVED** |
| src/pso/render/render_util.cpp | fca16f09c | c622f6464 | l7 ru |
| src/pso/audio/SoundRequests.cpp | 4208f6b26 | bf4cd4069 | l7 |
| src/pso/system/AsyncFileRead.cpp | c1ef6a03b | a1e947c1d | l7 |
| src/pso/system/MallocLoadFilePrc.cpp | 6276bf746 | 137c314dc | l7 |
| src/pso/system/TGStream.cpp | a358e8905 | 9beffc4c8 | l7 |
| src/pso/system/task/TObject.cpp | 570e3af7a | 35c47564a | l7+tobj+l8 dlc |
| src/pso/render/SceneFog.cpp | 975ec3425 | 975ec3425 | l7 **UNMOVED** |
| src/pso/ui/font/TFontSmallTask.cpp | 688394238 | 0247b9c90 | l8+l9 |
| src/pso/ui/frontend/TAdMultiChgGameModeGC.cpp | 4657656be | 6bd7f4460 | l9 |
| src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp | 7e6764d91 | 0177e101d | l9 (+1 line 545→546) |
| src/pso/ui/frontend/TAdTimeSetGC.cpp | d688f927c | e3531bfe7 | l9 (full-file retype class) |
| src/pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.cpp | 0b06aaa68 | e65e25d72 | l9 |
| UNMOVED l9/l6s: TAdTrialAgreementGC.cpp c63bd37d5, CardLoadSequenceState.cpp f41fd8e42, TAdSinglePlyChrSelectGC_GlobalState.cpp a239e8a92, TextureState.cpp 3f8b90f42, GinjaTextureTable.cpp 53685e58b, TextureNameExtension.cpp 420609d27, TObjSinBoard.cpp bbf9e7f03 |

## 2. Queued-sheet cite refix rows (16 doc-rows / 14 distinct blobs; new line numbers resolved at `4792e06d5a` THIS turn; blob-both-ends text compare)

| sheet | cite | tip resolution |
|---|---|---|
| 426-4 | ChunkMaterialState.h:4 (dolphin edge) | **line SAME** (blob moved) |
| 426-4 | NinjaTypes.h:7 | line SAME; :180-181 LAYOUT_ASSERTs → **:182-183** |
| 426-4 | ChunkMaterialState.cpp:149/154 (GC_Mtx/PSMTX, outside slices) | → **:150/155** |
| 426-4 | TextureLoad.cpp:126 | → **:127** (text also at :168 — seat disambiguate by slice ctx) |
| 426-4 | gjSystem.c:256 (Mtx34) | → **:257** |
| 426-4 | MatrixStack.cpp:190/205/222 | → **:192/207/224** |
| 426-4 | SystemBootInit.cpp:104, :288 | **both lines SAME** |
| 426-5 | TParticleCtrl.h :48-49/:59/:86/:87/:89 | **all SAME lines** |
| 426-5 | TAdSinglePlyChrSelectGC.h :36/:73 | **both SAME** |
| 426-5 | CameraCapture.cpp:385 (src/pso/render/) | → **:386** (text survives) |
| 426-5 | TAdMultiChgGameModeGC_Scenes.cpp cites | file +1 (545→546); each ≥insertion point **+1** — re-grep at seat |
| t23 | TTitleScene.cpp body :376-383 | start `initialize_lobby_title_scene` → **:378** (+2); re-open full body at seat |
| t45 | TTitleScene.cpp :57-215 range | tip-shifted; re-resolve range at seat (same file) |
| brand-knob | TAdSoniclogo.cpp:30 | **:30 UNMOVED** (hunk @@ -37 +37, cite text byte-identical) |
| brand-knob | TitleBackground.cpp | **`#include "pso/system/ArrayCount.h"` inserted at :7** (53→54 lines) → every tile-table cite ≥7 = **+1**; census-431 §3 stop-8 conditional now UNCONDITIONAL |
| l7p4-refix / rc-intake / brandknob-intake | 0 direct era cites | transitively stale via gitlink — re-verify at seat, no edits |

## 3. Landing order + event estimate

**1 event (cap 2)** — one merged batch at seat-clear per morning-pack §8 row B (`c7a16ba` target): (a) §4 dry-run duty green on scratch; (b) gitlink bump `8369a016f → TARGET`; (c) §1 typed generator hunks + §2 sheet refix rows in the same commit; (d) pump manifest regen via generator; (e) full run.sh once, all suite meters Δ0 except regen/glue fnv MOVE (g6s/l8 waiver class UNMOVED per 430-1 §1). Order law: pin bump rides seat-clear AFTER v8 batch releases tree (13 dirty v6 files landed or carried — never concurrent).

## 4. Stop conditions (fail-loud = system working; never edit blind)

1. **STOP-1 (pump Class-R):** `controller_stuff` **renamed** to `update_controller_input` at tip AND body retyped beyond lexical (`4`→`ARRAY_COUNT(state->source_status)`, `10430.38043493439`→`RADIANS_TO_ANGLE`, de-parenthesize; 148→148 lines). Slice-body drift beyond path/sha = **STOP; next batch = re-basing pairs**, NOT this bump. Host cite surface to re-base: `host/input/include/pso_input.h:63` (`pso_era_controller_stuff`), `host/input/input_state.cpp:142`, `host/bringup/include/ladder7_run_prelude.h:368/:379`, `host/bringup/ladder7_seam.cpp:50/:127/:135`, `host/gx/dl/gx_logo_driver.cpp:62`, `host/gx/dl/ladder6_logo_prelude.h:77`. (Diagnostic: renaming sig in scratch makes pump green — but that bake-off is the NEXT batch's typed decision, not a blind edit.)
2. **Silent body drift in passing guards (l6s 80 diff lines, l8a 2 diff lines between pin-output and tip-output of UNPATCHED generators):** enumerate both outputs at seat; **any non-lexical line (rename/move/structural) = STOP**; lexical literal rewrites only = accept + fnv re-pin (430-1 precedent).
3. Any §1 old-side fails count==1 at seat → halt batch, do not paraphrase.
4. `TARGET` moved (see §5) → its rows re-anchor, batch absorbs, still 1 event; second intermediate tip appears → HOLD again, never bounce through intermediate tips.

## 5. Seat-only items (cannot resolve pre-seat)

- `TARGET` re-check: if #432 merged by seat, ALSO re-anchor: TObject.cpp 7× l7 slice cites (**−40 head shift**, bodies byte-kept), l8 dlc slice, render_util.cpp `set_cull_none :39` (survives signature-anchored; splits render_util_head/RenderUtilData vanish, 0 host cites), + re-verify CxxRuntime/__sinit surface = 0 consumed. Pump Class-R row grows to real name `update_controller_input`.
- Generator dry-run duty **at seat, before ANY tracked edit** (merge-event SOP law): `git archive <TARGET> | tar -x -C $SCRATCH/tree` then run all six gens with out-paths under `$SCRATCH/out/` exactly as §0; require 5/6 green + pump at §4 stop-1 (or 6/6 if re-basing batch already landed). Pin-control 6/6 must pass first (tree sanity).
- §2 seat re-greps: GMS_Scenes per-line, TTitleScene full ranges, TextureLoad.cpp:127-vs-168 disambiguation, TitleBackground tile-table rows.
- 13 dirty v6 files + waiver meters: untouched by this lane; seat battery owns them.

Stamp: authored at HEAD 2bc5e06, submodule detached @8369a016f untouched, all reads object-level or scratch; ZERO-BUILD; no -A, no amend, no push; Scott Lowry identity. Claims==stat: docs/p3-pinbump-1.md, 1 file.
