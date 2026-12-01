# P3-REPIN-426-4 — v7 sheet: D4 include-policy ruling + ladder6 shape-drift retypes (SOLE AUTHORITY for remaining battery restoration; declares v5/v6 residue done-or-carried)

Numbered extension (recipe-versioning law) of docs/p3-repin-426-3.md (v6). HEAD **4b0f284**
(verified same-turn), submodule detached @**8369a016f** (verified same-turn). Working tree
carries the 13 DIRTY v6 proven-fix files (git status: build/waivers/pso_assert_waivers.h,
build/waivers/waiver-status.txt, host/bringup/bringup.mk, host/bringup/include/
{ladder3_harness.h,ladder3_logo_prelude.h,ladder3_quest_prelude.h,ladder4_gvr_prelude.h,types.h},
host/bringup/{ladder3_test.cpp,ladder4_test.cpp,ladder5_test.cpp,waiver-header.sha256},
host/link/link.mk) — read as **v7 BASELINE**; typed hunks below stack on top of the dirty state;
the v7 seat lands everything as one batch. **@new** = 8369a016f. ZERO-BUILD: no make/test
binaries; method = scratch mirror + `git archive` era tree + generator dry-runs +
`clang -fsyntax-only` probes (p2-d4facade-1 precedent) + `make -n` plan checks. Disc paths
never printed; local_assets path-class only.

## 0. VERDICT (lead)

**HEAD-DRIFT DISCLOSED (same-turn):** authored against 4b0f284 (verified at lane start);
mid-turn 63c9ca6 (P3-MORNING-PACK-1 addendum, docs-only touch) landed — 13-file dirty
baseline re-verified intact same-turn, no code overlap; v7 hunks still stack clean.

**NOT SEAT-READY.** Class A (dolphin include edges) and class B (ladder6 shape drift) are
typed, applied-in-scratch, and proven green (17/22 probe units including ALL of ladder6,
the full class-A fatal chain, input lane, vi/menu lane). Behind them the probe exposed a
**wave-2 drift class** (7 distinct error sites across 6 failing units, machine-enumerated §4): era
free-function→member renames + a type rename + one seam member drift. Same discovery-wave
shape that halted v6. Seat needs wave-2 retypes (small, named below) before the battery.

## 1. D4 INCLUDE-POLICY RULING (class A @8369a016f)

**Executing-TU premise re-verified.** D4 (docs/p2-bringup-1.md §4): executing TUs drop
`-I include/clib` + both `-I libs/dolphin/include*`; nothing executing includes dolphin.h.
That premise is DEAD at @new: era wave added include edges —
`include/pso/audio/SoundRequests.h:5  #include "dolphin/mtx.h"`,
`include/pso/system/NinjaTypes.h:7 #include <dolphin/mtx/GeoTypes.h>`,
`include/pso/render/ChunkMaterialState.h:4` (chain→NinjaTypes).

**Consumer map (from the real makek.log, same-turn re-read):** every one of the 13 fatal
errors roots at exactly TWO host edges: `ladder7_run_prelude.h:63` → SoundRequests.h
(11 units: ladder6 excluded, ladder7×3, ladder8×2, ladder9, hg3×5… see §4 table) and
`host/input/include/pso_input.h:15` → ChunkMaterialState.h → NinjaTypes.h (2 units:
input_state.o, input_pump_glue.o). menu/frames/run_window lanes join via
`host/gx/vi_branch.mk:48 -I$(INPUT)/include` (pso_input.h via vi_era_harness.h) —
**beyond v6's count**: v6 "10 units" is a floor; the sweep log shows 15 failed .o targets.

**Symbol census — exact, not vibes.** Era-header surface: SoundRequests.h:21-22 uses `Vec`
(const Vec*, Vec fields); NinjaTypes.h uses `Vec` once (:28 `typedef Vec NJS_POINT3;`, and
NJS_SPRITE/NJS_CAMERA hold NJS_POINT3 by value → complete type needed); ChunkMaterialState.h
uses no dolphin type. Transitive era closure of every executing prelude = 13 headers
(python walk @8369a016f) — ONLY those two dolphin edges exist in the whole executing graph.
Dolphin *function* references in compiled slice bodies: grep of all five generated TUs
(ladder6/7/8×2/9) + pump for `PSMTX|PSVEC|MTXDegToRad|Mtx34|GC_Mtx|PSQuaternion|Quaternion|
Point3d|MtxP` = **0 hits**. Era hits exist (SystemBootInit.cpp:288 Mtx34, gjSystem.c:256
Mtx34, ChunkMaterialState.cpp:149/154 GC_Mtx/PSMTXIdentity) — all **outside every compiled
slice range** (ladder8 legs :157-176/:214-229/:340-363/:365-395; pump legs are function-unit
slices :30/:43/:87/:108+). ⇒ Symbols actually used by executing TUs: **`Vec`, nothing else.**

**Ruling = landed precedent class:** NOT re-admitting `-I libs/dolphin/include` (violates
D4 rationale: dolphin/types.h uintptr_t redef, string.h shadow — the pin_dolphin_types
header itself proves the hazard). NOT exclude-edge (era headers are read-only inputs).
The repo's settled pattern for era SDK edges on executing TUs is **the guard-occupied
minimal shim header under an existing -I path**: `host/bringup/include/dolphin/os/OSAlloc.h`
(D4 shadow, cited p2-d4facade-1 §1a), `host/input/include/dolphin/pad.h` (P2-RD-input
"PADStatus-only shim … matching SDK field order, NEVER redefining game structs"
docs/p2-rd-input-1.md :233), `compat/collision/pin_dolphin_types.h` (era-guard occupancy =
resolution-order-independent), and prelude-local externs (docs/p3-repin-425-2.md S1).
Two new shim files + one prelude retype; ladder6's NJS6 lines keep binding ERA GeoTypes
(-I order puts libs/dolphin/include ahead of host/bringup/include there — shim never fires
on that line, era/shim share the era guard names, interlock is order-independent either way).

**S1 — NEW FILE `host/bringup/include/dolphin/mtx/GeoTypes.h`** (paste-ready, as proven in
scratch):
```
/* pso-metal port-side D4 facade (v7 S1): era
 * libs/dolphin/include/dolphin/mtx/GeoTypes.h math types, executing-TU class.
 * Fronts the ONE type the executing closure uses (census docs/p3-repin-426-4.md §1:
 * Vec). Pattern: host/bringup/include/dolphin/os/OSAlloc.h + dolphin/pad.h
 * field-order-verbatim law (NEVER a type paraphrase). Occupies the ERA guard
 * name (pin_dolphin_types precedent) so era-vs-shim interlock is resolution-
 * order-independent: ladder7_run_prelude.h / host/gx/dl/ladder6_logo_prelude.h
 * #ifndef-DOLPHIN_MTX_GEOTYPES_H interlocks depend on it. Layout 3xf32 = era. */
#ifndef DOLPHIN_MTX_GEOTYPES_H
#define DOLPHIN_MTX_GEOTYPES_H
#include "types.h"  /* PORT types.h (f32 rebind), never the era SDK types */
#ifdef __cplusplus
extern "C" {
#endif
/* era-verbatim @8369a016f libs/dolphin/include/dolphin/mtx/GeoTypes.h:11-13 */
typedef struct Vec {
	f32 x, y, z;
} Vec, *VecPtr, Point3d, *Point3dPtr;
#ifdef __cplusplus
}
#endif
#endif
```
**S2 — NEW FILE `host/bringup/include/dolphin/mtx.h`**: era guard `MTX_H` occupied; body =
`#include "types.h"` + `#include <dolphin/mtx/GeoTypes.h>` + a census comment (zero
PSMTX/PSVEC/MTXDegToRad/MTX_PS references in executing scope; NOTE: write it as
`PSMTX/PSVEC` — a literal `PSMTX*/` inside a block comment closes the comment early;
caught and fixed at dry-run).
**S3 — host/bringup/include/ladder7_run_prelude.h:52-55** (old side byte-verified count==1
vs dirty HEAD):
```
:52- #ifndef DOLPHIN_MTX_GEOTYPES_H
:53- struct Vec { f32 x, y, z; };
:54- #endif
:52+ /* S3 (v7): local struct Vec retired — the D4 shim host/bringup/include/
:53+  * dolphin/mtx/GeoTypes.h (S1) supplies the era-verbatim Vec typedef and
:54+  * occupies the era guard, so the SoundRequests.h:5 edge below composes. */
:55+ #include "dolphin/mtx/GeoTypes.h"
```
(Without S3 the shim's `typedef struct Vec {…}` redefines the tag the block defines first —
proven: pre-S3 probe P1 RED with redefinition chain, post-S3 GREEN.)
**S4 — NO edit to host/gx/dl/ladder6_logo_prelude.h:34-36**: its Vec block sits AFTER
line 27's ladder6_tex_prelude include, which reaches GeoTypes (era at NJS6 lines, shim
elsewhere) → era guard already occupies → block self-skips. Cited, no action.
**S5 — per-TU compat/njs allow-list rows** (exposed by the shim: era NinjaTypes.h:180-181
LAYOUT_ASSERTs NJS_OBJECT_size/child_offset carry waiver flag **0 = KEEP** (build/waivers/
pso_assert_waivers.h:1040-1041) — era structs CANNOT parse LP64; the compat/njs shadow
(u32 slots, era-true offsets) is the only KEEP-honest regime. Input + vi lanes are all-C++
(AGENTS §3 allows per-TU list; never on a `.c` TU — input.mk/vi_branch.mk lines are clang++
only, vi_branch_driver.c compiled -x c++, documented at vi_branch.mk:41):
```
host/input/input.mk :25-26   CXXFLAGS := -std=c++17 -g $(COMMON) -I$(REPO)/compat/njs \
                                        -I$(INPUT)/include -I$(BRINGUP)/include \
host/gx/vi_branch.mk :48     -I$(REPO)/compat/njs -I$(INPUT)/include -I$(BRINGUP)/include -I$(GXDIR) \
```
Receipts: P2 pso_input.h GREEN, P10a/P10b input GREEN, P15 vi_era_harness GREEN
(-Wall -Wextra faithful shape, no -w laundering).

## 2. Ladder6 shape-drift retypes (class B) — machine-derived, named-evidence

Each site: STOP-2 error → era @new decl at pin → typed fix. NO -w laundering; the pointer-in-u32
law is honored by RETAINING every real slot crossing (g2h/h2g only where a u32 handle actually
crosses) and RETIRING wraps that @new turned into pointer↔pointer copies (harmful at LP64:
`(u32)(uintptr_t)` truncates a host pointer).

| # | error (makek.log) | era @new evidence | fix |
|---|---|---|---|
| G1 | prelude:78 unknown `TLobby` | `MatrixStack.h:37 u32 *find_gvrt_texture_chunk(GvrTextureDesc *desc, u32 *out_id, u32 *data)` | prelude decl retype TLobby→GvrTextureDesc (v6 dev-4 rename-sweep precedent) + comment cite |
| G2 | consumer:70 no matching `resolve_texlist_entry` | `MatrixStack.h:32 s32 resolve_texlist_entry(NJS_TEXLIST *texlist, u32 idx, s32 *out_surface, u32 *out_tlut)` | prelude:79 `s32 *texlist`→`NJS_TEXLIST *texlist`; decl now == sliced def (MatrixStack.cpp:205) |
| G3 | consumer:387 no matching `init_texture_header_and_alloc` | `GinjaTextureAlloc.h:10 s32 init_texture_header_and_alloc(GinjaTextureHeader *header, u32 width, u32 height, u32 format)` | prelude:83 decl retype (u8*,s32,s32,s32)→(GinjaTextureHeader*,u32,u32,u32) |
| G4 | consumer:386 redefinition `init_texture_from_gvr_desc` | `MatrixStack.cpp:190` defines on REAL types (de-anonymized — same finding gen_ladder6_slices.py:145 logged at tip); `MatrixStack.h:50` decl | delete prelude LB-8 block (A/B pun structs + inline forwarder — the inline was the 2nd definition); add plain decl verbatim @MatrixStack.h:50; KEEP `Ent_803D9E38`/`ResolveTexlistEntryTable` (still referenced by @new body MatrixStack.cpp:222) |
| G5 | consumer:83 u32→const void* | `GinjaTextureInput.h:9 void *data;` + `TextureLoad.cpp:126 const void *chunk;` — pointer-to-pointer, NO handle crossing | gen adapter #5 (`chunk = pso_njs_h2g(input->data)`) RETIRED → verbatim `chunk = input->data;` |
| G6 | (poisoned subexpr, latent) consumer:73/:76 h2g wrap returns u32 into const void* chunk | same era cites | gen adapter #1/#2/#3 new-sides: drop outer `pso_njs_h2g(` + its `)`, KEEP g2h+`NJS_HANDLE` on `list->textures` slot reads (AR §5: filename slot IS u32) |
| G7 | (latent corruption, no compile error) pump/copy g2h wrap | `TextureState.h:21 copy_texture_data_and_flush(void *buf, const void *src, u32 size)` | gen adapter `da798/copy_texture_data_and_flush` RETIRED — `move_data(buf, pso_njs_g2h((u32)(uintptr_t)src), …)` truncates LP64 host pointers; verbatim era copy correct |
| G8 | link-consistency cascade of G3 | era GinjaTextureHeader.h:40 `init_ginja_texture_header(GinjaTextureHeader*, u32, u32, u32)` | `ladder5_tex_prelude.h:80` decl + `ladder5_seam.cpp:34` def retyped (drop `(GinjaTextureHeader *)p` cast + `(u32)`/`(s32)` casts) + `ladder5_test.cpp` 5 call sites `(u8 *)&X`→`&X` (all X are `GinjaTextureHeader` @:121/170/203/236/242) — v6 dev-4 sweep precedent |

Receipts: P3 ladder6_tex_consumer GREEN (patched gen, 4 real adapter-edit lines re-printed),
P11 ladder6_test GREEN, P12a/P12b ladder5 seam+test GREEN (regression: the G8 sweep keeps
ladder5 28/28-leg compilable), f7_language + THeap regressions GREEN.

## 3. Carry-forward — ALREADY IN BASELINE, DO NOT RETYPE

F2 link.mk roundtrip line **symmetrized** (`window = pso_prs_window_base;`→`window =
prs_output_window;` pair) + the 4 v6 dirty-proven transitive retypes: harness `s32
is_answered();` decl, logo prelude `#include "pso/system/MainPhase.h"`, quest
`qst_label_address(int)`, ladder4/5 + gvr prelude TLobby→GvrTextureDesc sweep. All present
in the 13 dirty files; v7 hunks stack on top; seat lands ONE batch. Waiver trio
(pso_assert_waivers.h @93f0e5fa…, waiver-status.txt, waiver-header.sha256) also baseline.

## 4. Dry-run receipts table (all same-turn; scratch mirror v7 = dirty files + typed set; era tree = git archive @8369a016f outside repo)

| check | result |
|---|---|
| typed old-side asserts | byte-exact count==1 ×all (python applier vs dirty files; 2 corrections found: ladder6 comment indent, my own mtx.h comment `*/` bug) |
| **real generator runs vs archive tree** | gen_ladder6 (patched) / gen_ladder7 / gen_ladder8 / gen_ladder9 / gen_input_pump = **5/5 rc=0**, edit receipts re-printed, pump = 60 slices + manifest |
| `make -n` plan | repo dirty: bringup.mk / link.mk / input.mk / vi_branch.mk / gx_dl.mk **5/5 rc=0**; mirror: 3/3 rc=0 |
| `-fsyntax-only` probes (faithful flag order per mk line) | **GREEN 17/22**: P1 ladder7_run_prelude, P2 pso_input, P3 ladder6_tex_consumer, P5a/P5b ladder8 walk+s18, P7a/P7b hg3_walk_seam/test, P9b ladder7_test, P10a/P10b input_state+pump, P11 ladder6_test, P12a/P12b ladder5 seam+test, P13 f7_language, P14 THeap, P15 vi_era_harness (-Wall -Wextra shape) |
| **RED (wave-2, untyped)** | P4 ladder7_runframe_glue: `begin_effect_render`/`end_effect_render` undeclared (did-you-mean `TParticleCtrl::…` — #412 free→member class, slices at EffectRender.cpp:10/:12 now members); P6 ladder9_trial_glue: prelude:107 unknown type `SystemSaveData` (era type rename/move at pin) + `create_quad_sprites`→`TParticleCtrl::create_quad_sprites` + `get_card_load_sequence_state` undeclared + :457 non-static member call; P7c/P8a/P8b = same prelude:107 SystemSaveData via ladder9_trial_prelude.h; P9a ladder7_seam.cpp:184 `clear_shadow_pass_request` out-of-line def ≠ TObjPlayer decl |
| teeth | pre-S3 probe P1 RED (Vec redefinition chain) — shim+prelude must land together; gate can fail |

**Fail-loud documented ⇒ NOT seat-ready** (task §4 rule). Wave-2 is ~7 errors / 6 sites, all
named with era evidence locatable by the same method as G1-G4 (MatrixStack-style decl cites +
#412 member-sweep precedent); a v8 successor sheet should retype: ladder7_run_prelude
effect-render decls → TParticleCtrl static-method form @new EffectRender.h, ladder9_trial_
prelude:107 SystemSaveData era header cite @new, CardLoadSequenceState accessor shape, TObjPlayer
clear_shadow_pass_request decl @new.

## 5. Full battery meter restated (v6 §5; post class A+B, gated on wave-2)

9/9 regen rc=0 · B4 waived 99/3468 over 31 types keep-flags 3369 / full regen 2924/3468
@**93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0** (baseline) · S21
DEAD:NONE · run.sh rc=0 + **exactly 14 EXIT=0** · boot_spine · prs **16/16** · ladders
**13/26/27/28** / ladder6 **18/18** / ladder7 **18/18**(→62/62 rung7 band) · ladder7 **62/62** ·
HG1 **29/29** · HG2 **270/270** · hg3_walk **26/26** · hg3_trial **63/63** · hg3_input **17/17** ·
font F1-F8 GREEN · link **8/8** · run_window.sh rc=0 · run_dl.sh rc=0 · menu **13/13** ·
logo fixture/genuine **13/13** · frames **24/24** + exit **37/37** · settled 25/25+25/25 ·
AV-1 10/10 · driver CHECKs 42 · composite **c5dbc75d…/18011 B** + capture d5ede9bb/29799 B +
canvas 0da56e92/12082 B · supply goldens MATCH. Already-green-so-far (v6 receipts, baseline
untouched): boot_spine, prs 16/16, 13/26/27/28, hg1 29/29, hg2 270/270, font. Any deviation =
stop #22/#26 grammar.

## 6. Seat-ready / events / stops / open questions

**SEAT-READY: NO** — §4 RED rows. Typed set here is complete+proven for classes A, B and the
S5 input/vi allow-list; wave-2 (P4/P6/P7c/P8a/P8b/P9a, 6 sites) must be retyped onto this
sheet (v8 addendum or Scott's sign-off to wave-2 retypes in-batch at seat — they are
same-class named-evidence fixes, cap-permitting). Events: target 1, cap 3 (v6 rule).
Stops: **30.** any S/G old side absent/duplicated at apply (v6 #26 grammar). **31.** shim
guard collision — `grep -c DOLPHIN_MTX_GEOTYPES_H` must stay era-identical; ladder6 NJS6
lines must keep resolving ERA GeoTypes (era -I first). **32.** any waiver flag flipped to
waive NJS_OBJECT asserts instead of shadow regime (FORMAT-KEEP deny-root). **33.** wave-2
fixed by `-w` broadening or new `-I libs/dolphin` (banned). Open q's: (i) v6 datum said
"10 units RED"; sweep log says 15 failed .o targets + menu/run_window/run_dl lanes also
gated via pso_input.h — restated §1; (ii) whether `unload_sinbd`-adjacent hg3 seam CHECK
counts shift after wave-2 (battery will tell); (iii) input_slices.sha256 regen rides the
input leg (manifest regenerates green in probe run — committed regen at seat).

ZERO-BUILD; submodule read-only (checkout untouched @8369a016f); all scratch under
cache/scratch, repo build/ NOT written this lane; docs/p3-rc-retype-1.md sibling lane
untouched; own-path add exactly docs/p3-repin-426-4.md; no -A, no amend, no push, no kanban.
Claims==stat: docs/p3-repin-426-4.md
