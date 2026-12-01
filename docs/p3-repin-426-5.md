# P3-REPIN-426-5 — v7b sheet: wave-2 retypes W1–W7 on top of v7 (SOLE AUTHORITY wave-2; completes v7's typed set to 22/22 probes)

Numbered extension (recipe-versioning law) of docs/p3-repin-426-4.md (v7 — remains SOLE
AUTHORITY for classes A/B S1–S5, G1–G8; this sheet adds wave-2 only and MERGES with it into
ONE seat batch). HEAD **092b24b** (verified same-turn), submodule detached @**8369a016f**
(verified same-turn). Working tree carries the same 13 DIRTY v6 proven-fix files (git status
15 lines = 13 M + 2 untracked build dirs; re-verified intact at lane end, untouched by this
lane) — read as **baseline**; all typed hunks (v7 S/G + v7b W) stack on top; seat lands
EVERYTHING as one combined batch. **@new** = 8369a016f. ZERO-BUILD: no make/test binaries;
method = scratch mirror + `git archive` era tree + generator dry-runs + `-fsyntax-only`
probes + `make -n` plan checks. Disc paths never printed; local_assets path-class only.

## 0. VERDICT (lead)

**SEAT-READY: YES.** Wave-2 fully typed (W1–W7 below), proven in scratch mirror
`v7c` = dirty baseline + v7 typed set + W1–W7: **22/22 probe units GREEN**, **5/5 generator
dry-runs rc=0** vs byte-verified archive tree, **make -n 5/5 rc=0**, old-side byte-exact
count==1 asserts **27/27** vs current dirty HEAD (python group-check + W7 assert). v7's
fail-loud NOT-seat-ready flag is CLEARED; v7's classes A/B stand unchanged (no v7 hunk
edited by this sheet).

**SALVAGE LEDGER (3 interrupted lanes, verified not restarted blind):**
- deleg_62e2b401 (18:22–18:59): built mirror `v7b`/`v7btree`; enumerated wave-2 sites;
  drafted W hunks. `v7btree` **re-verified this lane = byte-identical to `git archive
  8369a016f`** (diff -rq clean) — usable era tree.
- deleg_2ac3035f (18:59–19:08): re-ran battery on stale v7b (14/22; pre-wave-2 mirror) —
  no deliverable; its RED rows are subsumed below.
- deleg_4a8caea3 (19:08–19:26): assembled `v7c` = v7 set + W1–W6 via `w_apply.py`
  (count==1 asserts passed then AND now); 4/5 gen dry-run rc=0 (gen8 argv slip); its repo
  scratch edits were reverted same-lane — baseline re-verified intact here.
- This lane: re-verified ALL era decl cites + ALL old sides same-turn; **discovered+typed
  W7** (7th ripple site beyond v7's named list, from running the battery on v7c); fixed
  probe-harness NJS6 flag omission (see §3 note); completed battery, gens, make -n.

## 1. Wave-2 retypes W1–W7 — named-evidence, era decl cites @8369a016f

Pointer-in-u32 law honored: every hunk is free↔member qualification or pointer↔pointer
byte-view; **no u32 truncating wrap added anywhere, no -w broadening** (probe flag sets
mirror landed mk lines: bringup.mk:51 COMMON carries -w for C++ lanes, vi set stays
-Wall -Wextra, NJS6 set mirrors bringup.mk:356). Old sides byte-exact count==1 vs dirty
HEAD (group-check receipt §4). Era paths: `include/pso/effect/particle/TParticleCtrl.h`
(TPC), `src/pso/effect/particle/EffectRender.cpp` (EFF),
`include/pso/ui/frontend/TAdSinglePlyChrSelectGC.h` (CHR),
`include/pso/ui/frontend/CardLoadSequenceState.h` (CLS),
`src/pso/ui/frontend/CardLoadSequenceState.cpp` (CLSc),
`include/pso/render/CameraCapture.h` / `src/pso/render/CameraCapture.cpp` (CC),
`src/pso/ui/keyboard/SystemBootInit.cpp` (SBI),
`src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp` (SCN).

| # | v7 §4 RED unit(s) | site (repo @092b24b) | era evidence @new | fix |
|---|---|---|---|---|
| W1 | P4 (+P6 quad) | ladder7_run_prelude.h:324-329 | TPC:86 `void begin_effect_render();` /:87 `void end_effect_render();` /:89 `void create_quad_sprites();` FREE; defs EFF:10/:12 verbatim; init_heap STAYS member TPC:45; bare callers SCN:486 | static-member decls retired → namespace-scope free decls |
| W2 | P6/P7c/P8a/P8b | ladder9_trial_prelude.h:105 | CHR:36 `struct SystemSaveData {` (era move/rename @new; port carrier def already at prelude:127+) | fwd-decl `struct SystemSaveData;` before TAdSinglePlyChrSelectGC |
| W3 | P6/P7c | hg3_trial_seam.cpp:169 | TPC:89 free | `void TParticleCtrl::create_quad_sprites(void)` → `void create_quad_sprites(void)` |
| W4 | P6 | ladder9_trial_prelude.h:129 | CLS:6 `s32 get_card_load_sequence_state(void);`; REAL def CLSc:5-7 sliced verbatim into glue (v7c glue:258; bare caller SCN:519) | accessor decl added after card_load_sequence_state extern |
| W5 | P9a | ladder7_seam.cpp:184 | CC.h:74 `void clear_shadow_pass_request();` FREE; def CC.cpp:385; bare caller SBI:104 (run_tasks first stmt) | out-of-line def `TObjPlayer::clear_shadow_pass_request` → free |
| W6 | P9b callers | ladder7_test.cpp:285/:288 | TPC:86/:87 free | drop `TParticleCtrl::` qualification (2 one-liners) |
| W7 | P7c (NEW ripple, W2-exposed) | hg3_trial_seam.cpp:65 | CHR:73 `static SystemSaveData *get_global_state();`; F7Seat contract f7_seat.h:17 `u8 *(*state)(void)` | `reinterpret_cast<u8 *>(…)` byte-view at port boundary — pointer→pointer, no copy/truncation, layout untouched |

Paste-ready hunks (old side = current repo byte-exact; proven in v7c):

```
W1 host/bringup/include/ladder7_run_prelude.h:324-329
324- struct TParticleCtrl { static void begin_effect_render(); static void end_effect_render();
325-                        /* HG3-276 (BRINGUP-5): init_heap/create_quad_sprites counted
326-                         * (allocator/particle-heap seam class (c); era decls
327-                         * TParticleCtrl.h:48-49/:59, called verbatim from S10) */
328-                        static void init_heap(u32 size);
329-                        static void create_quad_sprites(); };
324+ struct TParticleCtrl { static void init_heap(u32 size); };
325+ /* W1 (v7b): begin/end_effect_render + create_quad_sprites moved to
326+  * namespace scope @8369a016f — era TParticleCtrl.h:86/:87/:89 free decls,
327+  * defs EffectRender.cpp:10/:12 verbatim; init_heap stays a static member
328+  * (era :45). Static-member decls retired with the move. */
329+ void begin_effect_render();
330+ void end_effect_render();
331+ void create_quad_sprites();

W2 host/bringup/include/ladder9_trial_prelude.h:105 (insert BEFORE)
105+ struct SystemSaveData; /* W2 (v7b): era struct TAdSinglePlyChrSelectGC.h:36 — fwd decl
106+                         * so the get_global_state return type below parses before the
107+                         * carrier def (:127+); @8369a016f move/rename class. */

W4 host/bringup/include/ladder9_trial_prelude.h:129 (append AFTER the extern line, verbatim old)
130+ s32 get_card_load_sequence_state(void);          /* W4 (v7b): era CardLoadSequenceState.h:6 — free accessor decl;
131+                                                  * REAL def sliced verbatim into the glue (CardLoadSequenceState.cpp:5-7) */

W3 host/bringup/hg3_trial_seam.cpp:169
169- void TParticleCtrl::create_quad_sprites(void) { g9_quad_sprites++; g9_init_leg_calls[8]++; g9_note("i:quad"); }
169+ void create_quad_sprites(void) { /* W3 (v7b): free @8369a016f — era TParticleCtrl.h:89 */ g9_quad_sprites++; g9_init_leg_calls[8]++; g9_note("i:quad"); }

W7 host/bringup/hg3_trial_seam.cpp:65
65- static u8 *f7t_state(void) { return TAdSinglePlyChrSelectGC::get_global_state(); }  /* REAL accessor (HG3.281a, generated glue) */
65+ static u8 *f7t_state(void) { return reinterpret_cast<u8 *>(TAdSinglePlyChrSelectGC::get_global_state()); }  /* W7 (v7b): era decl TAdSinglePlyChrSelectGC.h:73 returns SystemSaveData * @8369a016f; F7Seat.state is the port u8 * byte-view contract (f7_seat.h:17) — pointer->pointer byte-view cast at the port boundary, no copy, no truncation, layout untouched. */

W5 host/bringup/ladder7_seam.cpp:184
184- void TObjPlayer::clear_shadow_pass_request() {
184+ void clear_shadow_pass_request() { /* W5 (v7b): free @8369a016f — era CameraCapture.h:74/.cpp:385, bare caller SystemBootInit.cpp:104 */

W6 host/bringup/ladder7_test.cpp:285 + :288
285-     TParticleCtrl::begin_effect_render();
285+     begin_effect_render(); /* W6 (v7b): free @8369a016f — era TParticleCtrl.h:86 */
288-     TParticleCtrl::end_effect_render();
288+     end_effect_render();
```

Teeth note: pre-W1 probe P4 stays RED (undeclared free calls in generated glue); pre-W7 P7c
stays RED — hunks are load-bearing, gate can fail.

## 2. Integration rows — ONE combined v7+v7b seat batch

Seat types this sheet TOGETHER with v7 (never v7 alone): both touch the same 3 files
(ladder7_run_prelude.h S3@52-54 + W1@324; ladder9_trial_prelude.h W2+W4; hg3_trial_seam.cpp
W3+W7). Landing order within the batch (all independent of the 13 dirty baseline files, which
land untouched in the same batch): (1) NEW shims S1 `host/bringup/include/dolphin/mtx/GeoTypes.h` +
S2 `host/bringup/include/dolphin/mtx.h`; (2) S3+W1 ladder7_run_prelude.h; (3) G1–G4
ladder6_tex_prelude.h + G5–G7 gen_ladder6_slices.py + G8 ladder5_tex_prelude.h/ladder5_seam.cpp/
ladder5_test.cpp; (4) W2+W4 ladder9_trial_prelude.h; (5) W7 then W3 hg3_trial_seam.cpp;
(6) W5 ladder7_seam.cpp; (7) W6 ladder7_test.cpp; (8) S5 input.mk:25-26 + vi_branch.mk:48
allow-list rows (v7 §1); (9) REGEN 5 generators (glue ×5 + pump manifest input_slices.sha256 —
v7 open-q (iii): regen rides the input leg, commit at seat). Batch file surface: 2 new + 10
modified port files + 6 regenerated artifacts, stacked on the 13 dirty baseline files = one
commit per v6 rule; events target 1, cap 3.

## 3. Probe battery — 22 units, old->new

| unit | TU | v7 §4 (old) | v7b (new) |
|---|---|---|---|
| P1 | ladder7_run_prelude TU | GREEN | GREEN |
| P2 | pso_input TU | GREEN | GREEN |
| P3 | ladder6_tex_consumer (gen) | GREEN† | GREEN† |
| P4 | ladder7_runframe_glue (gen) | **RED** | **GREEN** (W1) |
| P5a/P5b | ladder8 walk/s18 (gen) | GREEN | GREEN |
| P6 | ladder9_trial_glue (gen) | **RED** | **GREEN** (W1–W4; glue :243/:258 call+def verified) |
| P7a/P7b | hg3_walk seam/test | GREEN | GREEN |
| P7c | hg3_trial seam | **RED** | **GREEN** (W2+W3+W7) |
| P8a/P8b | hg3 heap_supply/trial_test | **RED** | **GREEN** (W2) |
| P9a | ladder7_seam.cpp | **RED** | **GREEN** (W5) |
| P9b | ladder7_test.cpp | GREEN | GREEN (W6 cosmetic) |
| P10a/P10b | input_state / input_pump_glue | GREEN | GREEN |
| P11 | ladder6_test.cpp | GREEN† | GREEN† |
| P12a/P12b | ladder5 seam/test | GREEN | GREEN |
| P13 | f7_language | GREEN | GREEN |
| P14 | THeap (era) | GREEN | GREEN |
| P15 | vi_era_harness TU (-Wall -Wextra) | GREEN | GREEN |

**22/22 GREEN** (machine count, `v7c_battery_result.txt`). † HARNESS ERRATUM (disclosed,
2 counts): v7 §4 claims "17/22" but machine-enumerates 16 GREEN units; and P3/P11 need the
**NJS6 flag set** (bringup.mk:356 `-I compat/njs` FIRST + `-I $(DECOMP_ROOT)/libs/dolphin/include`)
— the salvage `v7b_probe.sh` BF set omitted it and scored those two RED; the faithful-set
re-run here is GREEN. v7 receipts stand; probe harnesses must mirror per-TU mk flags.
Parse-green ≠ runtime-correct (AGENTS §3): runtime confidence earned by §5 meter at seat.

## 4. Dry-run receipts (all same-turn; mirror v7c, era tree = git archive @8369a016f, byte-diff-verified vs `v7btree`, outside repo)

| check | result |
|---|---|
| old-side asserts | **27/27 groups count==1** vs current dirty HEAD (26 diff-extracted groups across 12 typed files + W7 inline assert; python applier, repo files READ-only) |
| real generator runs vs archive tree | gen_ladder6 / gen_ladder7 / gen_ladder8 / gen_ladder9 / gen_input_pump = **5/5 rc=0**, edit receipts re-printed (g6: 37 slices + 14 adapter rules incl NJS_HANDLE/g2h/h2g EDIT lines), pump = 60 slices + manifest |
| `make -n` plan (mirror w/ v7c S5 mk lines) | bringup.mk / link.mk / input.mk / vi_branch.mk / gx_dl.mk = **5/5 rc=0** |
| battery | **22/22 GREEN** (§3) |

## 5. Battery meter restated (v7 §5 — carried VERBATIM, no v7b legs added; seat runs this)

9/9 regen rc=0 · B4 waived 99/3468 over 31 types keep-flags 3369 / full regen 2924/3468
@**93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0** (baseline) · S21
DEAD:NONE · run.sh rc=0 + **exactly 14 EXIT=0** · boot_spine · prs **16/16** · ladders
**13/26/27/28** / ladder6 **18/18** / ladder7 **18/18**(→62/62 rung7 band) · ladder7 **62/62** ·
HG1 **29/29** · HG2 **270/270** · hg3_walk **26/26** · hg3_trial **63/63** · hg3_input **17/17** ·
font F1-F8 GREEN · link **8/8** · run_window.sh rc=0 · run_dl.sh rc=0 · menu **13/13** ·
logo fixture/genuine **13/13** · frames **24/24** + exit **37/37** · settled 25/25+25/25 ·
AV-1 10/10 · driver CHECKs 42 · composite **c5dbc75d…/18011 B** + capture d5ede9bb/29799 B +
canvas 0da56e92/12082 B · supply goldens MATCH. Already-green-so-far (v6 seat receipts,
baseline untouched): boot_spine, prs 16/16, 13/26/27/28, hg1 29/29, hg2 270/270, font. Any
deviation = stop #22/#26 grammar. v7b note: W6 touches ladder7_test call sites — expect
ladder7 18/18 + 62/62 counts UNCHANGED (qualification only, CHECK bodies untouched).

## 6. Seat-ready / events / stops / open questions

**SEAT-READY: YES** — §0/§3/§4. Events: target 1, cap 3 (v6 rule). Stops (carried, v6 #26
grammar; extended to W): **30.** any S/G/**W** old side absent/duplicated at apply. **31.**
shim guard collision — `grep -c DOLPHIN_MTX_GEOTYPES_H` must stay era-identical; ladder6 NJS6
lines must keep resolving ERA GeoTypes (era -I first). **32.** any waiver flag flipped to
waive NJS_OBJECT asserts instead of shadow regime (FORMAT-KEEP deny-root). **33.** wave-2
"fixed" by `-w` broadening or new `-I libs/dolphin` (banned) — W7's cast is pointer↔pointer
at a named port boundary, NOT a launder; any further cast request = STOP. Open questions
carried from v7 §6: (ii) `unload_sinbd`-adjacent hg3 seam CHECK counts after wave-2 — battery
will tell; (iii) input_slices.sha256 regen rides input leg (manifest regenerated green in
probe — commit at seat). New none.

ZERO-BUILD; submodule read-only (checkout untouched @8369a016f); repo working tree untouched
(this lane: reads only; git status 15 lines unchanged lane-start/lane-end); all edits in
scratch mirror `v7c`; docs/p3-rc-retype-1.md sibling lane untouched; own-path add exactly
docs/p3-repin-426-5.md; no -A, no amend, no push, no kanban; Scott Lowry identity; disc paths
never printed.
Claims==stat: docs/p3-repin-426-5.md
