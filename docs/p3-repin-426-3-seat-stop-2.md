# P3-REPIN-426-3 SEAT STOP DATUM 2 — UNTRACKED; batch halted at build event 4 (cap 3), tree left uncommitted

STATE (all same-turn): HEAD 1273d4b unchanged, submodule detached @8369a016f unchanged, NO commit made,
nothing pushed. Working tree carries the applied v6 hunks + fix-forward iterations (file list below).

## Typed set APPLIED and PROVEN at seat (build-event receipts, real runs)
- F1/F2 (prs_glue D3 retype, both mk mirrors): guards pass @pin (prs.cpp:49 count==1, prs.h AT_ADDRESS-line
  count==1, raw 0x80001800 in prs.h = 2 as sheet form-fact says); generated prs_glue.cpp roundtrip diff clean.
  teeth re-asserted: both new needles count 0 @6b38b53837 -> guards fail loud vs old pin.
- F3 (host types.h AT_ADDRESS -> weak): PROVEN — boot_spine links+runs (prs_glue.o+prs_support.o weak merge,
  no duplicate symbol), prs_golden_test **16/16 PASS=16** (substrate CHECK unchanged, law holds).
- F4 (link.mk :119-120 backslash defect, real file = 2 backslashes/line not 4): `make -n -f host/link/link.mk
  all` rc=0 @seat (was "missing separator" everywhere at 1273d4b). link.mk full leg NOT executed (blocked:
  prs_glue.o leg compiles era prs.cpp under UC flag set -> era dolphin include class below; D= also points at
  sibling 4c1fbbdf by default — seat ran link text-guard sweep only via make -n).
- F5 (l3-logo must_contains retype) + disclosed compile-support transitives (sheet §7 "seat-compile-exposed
  transitives" class): harness `s32 is_answered();` decl (def rides slice VERBATIM @TLogo.cpp:58),
  prelude `#include "pso/system/MainPhase.h"` (era enum, =10 value-preserved).
  Receipt: ladder3_test **26/26 rc=0**.
- Waiver regen: B4 single-TSV census **waived 99/3468 over 31 types, keep-flags 3369** (byte-match v5 §3);
  full regen ACTIVE **2924/3468 over 1549 types**, header sha256
  **93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0** — reproduces stop-datum-1 target
  byte-exactly (stop #25 PASS, no hand-pin). waiver-header.sha256 pin updated to that sha.
- Executed green so far: boot_spine rc=0, prs 16/16, ladder 13/13, ladder3 26/26, ladder4 27/27,
  ladder5 28/28, hg1 29/29, hg2 270/270, font F1-F8 GREEN rc=0 (proper env). 9/14 EXIT band members proven;
  ladder6+ / hg3 / input / menu / frames / composite / run_window / run_dl: UNREACHED.

## Deviations from sheet (disclosed, all machine-evidenced)
1. F2 roundtrip line SYMMETRIZED, not kept verbatim: sheet's "stays verbatim" old :60 seds
   pso_prs_window_base->0x80001800 which CANNOT byte-match source @new (simulation: diff FAILS; symmetric
   `window = pso_prs_window_base;`->`window = prs_output_window;` pair: diff OK — matches F1's pattern and
   the D3 law d4382fcd comment text "reverse-sed roundtrip diff -q byte-identical").
2. F5 required 2 support lines (harness member decl + MainPhase.h include) — sheet typed must_contains only.
3. Quest prelude/harness/test retyped `qst_label_address(void*)` -> `qst_label_address(int)` (era @new
   decl :955 `u8 *qst_label_address(int label);` + slice direct call @:2283; DA-2 body semantics kept,
   u16-mask law kept). Receipt: 26/26 includes quest A1 CHECK.
4. ladder4/5 tests + ladder4_gvr_prelude: TLobby -> GvrTextureDesc rename sweep (era param type named
   @new; mangling-level link fix). Receipts: 27/27, 28/28 rc=0.

## STOP CLASS (beyond cap, untyped, needs a successor sheet — NOT swept here)
A. **dolphin include edges @new** (ROOT: era @new headers now include dolphin: SoundRequests.h:5
   `#include "dolphin/mtx.h"`, NinjaTypes.h:7 `#include <dolphin/mtx/GeoTypes.h>`, ChunkMaterialState.h:4
   via chain). D4's executing-TU premise ("no unit in this scope includes them") is DEAD at the pin.
   10 units RED: ladder6_tex_consumer.o(see B too), ladder7_runframe_glue.o, ladder8_walk_glue.o,
   ladder8_s18_glue.o, ladder9_trial_glue.o, hg3_walk_seam.o, hg3_walk_test.o, hg3_heap_supply.o,
   hg3_trial_seam.o, hg3_trial_test.o, input_pump_glue.o (via ChunkMaterialState.h).
   Fix needs a ruling: re-admit -I libs/dolphin/include paths per-TU (violates D4 rationale / GX HW types),
   forward-decl shim, or compat-side neutralize — include-edge LAW territory (AGENTS §3 compat ordering).
B. **ladder6 consumer signature/shape drift** @new: prelude:78 TLobby unknown; resolve_texlist_entry +
   init_texture_header_and_alloc call-shape mismatch; :83 u32->const void* assign (pointer-in-u32 law —
   NJS territory, needs named evidence, not -w laundering); init_texture_from_gvr_desc REDEFINITION
   (slice range now overlaps prelude seam? generator anchor drift). 4+2 compile errors.
Totals from `make -k` sweep: 19 error lines, 10 failed targets (log: scratch makek.log).

## Files modified (uncommitted; no kanban, no push)
host/bringup/bringup.mk; host/link/link.mk; host/bringup/include/types.h;
host/bringup/include/ladder3_harness.h; host/bringup/include/ladder3_logo_prelude.h;
host/bringup/include/ladder3_quest_prelude.h; host/bringup/include/ladder4_gvr_prelude.h;
host/bringup/ladder3_test.cpp; host/bringup/ladder4_test.cpp; host/bringup/ladder5_test.cpp;
build/waivers/pso_assert_waivers.h; build/waivers/waiver-status.txt; host/bringup/waiver-header.sha256.
(NOTE: docs/p3-rc-retype-1.md also dirty in tree — SIBLING lane, untouched by me, must NOT be staged here.)
input_slices.sha256 regen: NOT done (input leg blocked by class A).

VERDICT: v6 typed set F1-F5 + waiver regen VALID and proven through rung 5 + hg1/hg2/font; batch halted on
two NEW untyped drift classes (era dolphin-include wave; ladder6 consumer retype) that the sheet's
guard-body-only sweep could not see. Successor: re-derive D4 include policy at @8369a016f + ladder6 seam
retype, then remaining battery. Zero disc paths printed; local_assets path-class only.
