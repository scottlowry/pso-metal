# P3-REPIN-426-5 SEAT STOP DATUM 3 — combined v7+v7b batch halted at battery (link-time wave-3 class, untyped)

HEAD **2897ed4** (verified same-turn), submodule READ-ONLY detached @**8369a016f5f2ca900945c77e2c43a31989e13975**
(verified same-turn, checkout untouched), 13-file dirty v6 baseline intact (git status 13 M + untracked
build dirs only, lane-start == lane-end). STOP #30 did NOT fire; this stop fires on the battery-deviation
grammar (v6 #22/#26 carry): typed set applied clean, regen/B4/S21 green, but run.sh cannot reach its
14×EXIT=0 band at this pin with typed authority alone. Per v7b §6: commit nothing but this datum.

## 1. Landing executed (all typed hunks verified, then REVERTED — tree left at lane-start state)

- Old-side re-verification vs CURRENT working tree: **26/26 diff-extracted groups byte-exact count==1**
  (python applier; = sheet 27/27 = 26 groups + W7 inline-assert whose old side verified count==1 separately).
  All 14 typed files + 2 new shims (S1/S2) landed; landing order followed (S1/S2 → S3+W1 → G1–G8 →
  W2+W4 → W7+W3 → W5 → W6 → S5 → regen).
- Stop-31 guard: shim occupies era guard pair verbatim — `#ifndef`+`#define` DOLPHIN_MTX_GEOTYPES_H = era
  structure identical; MTX_H likewise. Raw `grep -c` reads 3 on both shims vs 2 on era because the SHEET'S
  OWN paste-ready S1 text cites `#ifndef-DOLPHIN_MTX_GEOTYPES_H` inside the header comment; no guard edit made.
- **9/9 regen rc=0** @worktree: g6s 37 slices/14 adapter rules, g7 24+5, g8 walk+s18, g9 23 slices,
  fs golden, hg2 81/81, g6logo, pump 60 slices + manifest; B4: gen_waivers full regen **2924/3468**,
  header sha256 **93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0** reproduced
  byte-exactly (stop #25 PASS; trio + waiver-status.txt + waiver-header.sha256 unchanged by regen —
  verified byte-identical vs lane-start mirror copies); single-TSV census **waived 99/3468 over 31
  types, keep-flags 3369** VERBATIM; **S21 DEAD:NONE** (existence loop over 14 operating files,
  src/pso+include/pso literals, vs @new tree).

## 2. Battery status at halt (same-run partial; make died before any EXIT line)

- ALL compile legs GREEN incl. every typed unit: ladder6/7/8/9 glue, hg3 seams/tests, input lane,
  f7_language, THeap — wave-2 + classes A/B stand (probe suite's 22/22 reproduces in real build).
- BUILD EVENT 2 (disclosed in-batch fix, same-class named-evidence per v7 §6 wave-2 grammar): first
  link failure = `is_palette_texture_format(unsigned char)` undefined ×2 from ladder6_tex_consumer.o.
  Era @new renamed the def param u8→s32 (TextureNameExtension.cpp:26 `s32 is_palette_texture_format(s32
  format)`, header :7 s32(s32) — @old u8-def/int-decl MWCC drift GONE). LB-6 law = "C++ decl matching the
  definition" → retype ladder6_tex_prelude.h:111 u8→s32. After: **ladder6_test 18/18 PASS=*** rc=0**,
  **ladder7_test 62/62 PASS=*** rc=0** (rung-7 band holds — v7b §5 UNCHANGED-counts note confirmed).
- BUILD EVENT 3 = STOP TRIGGER (link-time class, NOT restypeable in-batch):
  `"_mem_alloc", referenced from: f7w_alloc(unsigned int) in hg3_walk_seam.o` (+`f7t_alloc(...) in
  hg3_trial_seam.o` at hg3_trial_test link; `make .../bin/hg3_walk_test` and `.../bin/hg3_trial_test`
  both rc=2, ld Undefined symbols). ROOT CAUSE machine-derived @new: era DELETED the allocator entry
  points — `include/pso/system/memory.h` @6b38b53837 carried `extern "C" { void *mem_alloc(u32); void
  mem_free(void*); }` + inline operator new[]; @8369a016f memory.h has NO mem_alloc/mem_free, and
  `grep -rn mem_alloc include/ src/` = **ZERO HITS tree-wide** — plus body-home cite
  `src/pso/boss/darkfalz/TOBoss4Rock.cpp` NO LONGER EXISTS. Port contract pair hg3_walk_seam.cpp:62
  (`extern "C" void *mem_alloc(u32)` ref, comment cites memory.h:6 + "hg3_heap_supply.o exports
  _mem_alloc") × hg3_heap_supply.cpp:45 (def inherits C linkage from era header at @old; compiles as
  C++ mangled at @new) is BOTH outside v7 classes A/B and outside v7b W1–W7; neither file appears in
  any typed hunk. -fsyntax-only probes structurally cannot see this class (linkage, not syntax).
- SECOND untyped link class, input leg: `make -f input.mk all` rc≠0 — `"pso_era_test_pressed_buttons_packed(void*,
  int)" Undefined symbols` (C++-mangled) (input_test.cpp harness ref vs pump rename-at-emit regime). Also untyped.
- NEVER REACHED: run.sh EXIT band (0/14 — make died at event 3), link 8/8 gate, run_window.sh, run_dl.sh,
  menu/logo/frames/settled, composite c5dbc75d trio, supply goldens. No gx-lane attempt made (cap).

## 3. Successor mandate (v8 addendum)

Retype at minimum: (i) mem_alloc/mem_free C-linkage contract — choose regime on named era evidence
(sys_alloc family / xmalloc direct at @new memory.h; or host-local `extern "C"` block at the def site,
disclosed as port-side linkage carrier now that era decls are gone) for hg3_heap_supply.cpp +
hg3_walk_seam.cpp:62 + every f7*_alloc caller; (ii) pso_era_test_pressed_buttons_packed harness
contract in host/input (gen_input_pump rename-at-emit vs input_test decl); then (iii) RE-AUDIT EVERY
remaining link pair at @new (link.mk gate, gx lanes) BEFORE the next seat — parse probes are exhausted
as a seat-readiness instrument; the successor sheet must include a LINKED-binary sweep, not -fsyntax-only.
The v7+v7b typed set itself needs NO change (all hunks verified clean, classes A/B/W all stand; only
the prelude:111 event-2 retype + these two link classes remain untyped).

## 4. Tree state disclosure

Repo reverted to lane-start: 13 dirty baseline files intact (byte-verified stable through B4 regen),
typed edits + shims removed (ladder5_test.cpp restored by count==1 reverse-patch of exactly the 5 G8
new-sides; delta vs HEAD = v6 baseline only, zero init_texture lines remain). UNTRACKED build/
(build/bringup/, build/input/) now carry typed-set regen outputs from the battery attempt (deterministic,
regenerable; never staged, never committed). Submodule untouched. Disc paths never printed;
local_assets path-class only. Battery logs: scratch seat426_gen/.

ZERO-BUILD-revert after seat battery attempt; own-path add exactly docs/p3-repin-426-5-seat-stop-3.md;
no -A, no amend, no push, no kanban; Scott Lowry identity. Claims==stat: docs/p3-repin-426-5-seat-stop-3.md
