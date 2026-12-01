# P3-REPIN-426-6 SEAT STOP DATUM 1 — v8 combined batch halted at the linked probe (STOP #34+#35): untyped vi_branch H4 call-site class discovered mid-seat

Lane-start HEAD **ef9e6d8** (verified same-turn); HEAD moved mid-seat to 01508f3/02ac575/5719f15
(sibling doc lanes; `git diff --name-only ef9e6d8..02ac575` minus docs/ = **empty**, verified — no
code drift under the seat). Submodule READ-ONLY detached @**8369a016f5f2ca900945c77e2c43a31989e13975**
(verified same-turn at lane start and lane end, checkout untouched). 13-file dirty v6 baseline intact:
12 hashed files byte-verified vs lane-start sha256 captures at revert; `docs/p3-supply-ask-1.md` dirty
at lane start landed via a sibling commit mid-seat (untouched by this lane); `host/bringup/ladder5_test.cpp`
restored by count==1 reverse-patch of exactly the 5 G8 new-sides — diff vs HEAD = the 4 v6 baseline pairs,
4+/4−, zero `(u8 *)&` residue. Battery never attempted; per v8 §8 grammar: revert, commit nothing but
this datum.

## 1. Landing executed (all typed hunks verified + applied clean, then REVERTED)

- Old-side re-verification vs CURRENT tree same-turn: **26/26 v7+v7b diff-extracted groups** (seat426
  applier, fail-loud) **byte-exact count==1** + **6/6 v8 sides** (R0, H1, H1a, H2, H3, H4; python
  raw-count; R0/H3 re-counted ==1 again post-land inside the ladder6_tex_prelude.h / hg3_trial_seam.cpp
  typed content — disjoint regions confirmed). v8 §6 order followed exactly: S1/S2 → S3+W1 → G1–G4+R0+
  G5–G7+G8 → W2+W4 → W7+H3+W3 → H1a+H1 → H2 → W5 → W6 → S5+H4 → regen.
- Stop-31 guard: shim occupies era guard pair structurally era-identical (`#ifndef`+`#define`
  DOLPHIN_MTX_GEOTYPES_H 2==2; raw grep 3 vs 2 = the sheet's own S1 paste text cites the guard name in
  a comment — stop-3 §1 precedent, no guard edit).
- **9/9 regen rc=0** @worktree: g6s 37 slices/14 adapter rules · g7 24+5 · g8 walk+s18 · g9 23 slices ·
  fs golden · hg2 · g6logo · pump 60 slices + manifest · **B4** gen_waivers full regen **2924/3468**
  byte-IDENTICAL to committed `build/waivers/pso_assert_waivers.h` @sha **93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0**
  (stop #25 PASS; trio unchanged by regen); single-TSV census **waived 99/3468 over 31 types, keep-flags
  3369** VERBATIM; **S21 DEAD:NONE** (existence loop over the 14 operating files vs @new tree).
- Pump manifest @tip replaced the `input_slices.sha256` :29/:32 `void *pad` @old drift lines with
  `ControllerInputContext *pad` exactly as v8 §6 step-9 predicted (32-line diff, era shas @8369a016f).

## 2. Probe: instrument facts + RED row (the stop trigger)

Materialized verbatim as `docs/p3-repin-426-6-linked-probe.sh`, then run on the APPLIED tree.
**Lane erratum #1 (instrument bug, fixed in-lane, semantics unchanged):** `make "${M[@]}"` with empty M
under `set -u` aborts on bash 3.2 (macOS default shell) — "M[@]: unbound variable"; safe expansion
`${M[@]+"${M[@]}"}` lands in the committed successor's copy of this script. NOTE: the v8 authoring lane
ran **DRYRUN only** (§4 plan check) — the probe never actually linked anything before this seat.

- Legs 1–4 **GREEN on the applied tree** (compile+link): bringup all 13 · input 1 · linkgate (link.mk
  w/ D=gitlink) · gxwindow 1. Fresh same-lane binaries (mtime-verified) carry the contract exports:
  `hg3_walk_test`/`hg3_trial_test` ` T _mem_alloc`+` T _mem_free` (H1/H2/H3 class proven at link);
  `input_test` ` T __Z35pso_era_test_pressed_buttons_packedP22ControllerInputContexti` (H4 proven);
  `ladder6_test` ` T __Z25is_palette_texture_formati` (R0 s32 proven).
- Leg 5 (vi_branch) **RED, make rc=2**: `host/gx/vi_branch_driver.c:43` — the port wrapper
  `s32 test_previous_buttons_packed(void *pad, s32 mask)` (:41, harness decl
  `host/gx/vi_era_harness.h:49` same `void *` shape) forwards its own `void *pad` into
  `pso_era_test_previous_buttons_packed`, which H4 just tightened to `ControllerInputContext *` →
  "no matching function". Driver-internal call sites of the wrapper: none outside comments (:16/:31)
  — the wrapper is harness-supply, era-idle path (A3 evidence comment).
- **Classification:** H4-class call-site discovery OUTSIDE v8 §2's audited list ("Call sites
  input_test.cpp:42/51/52/61/62/66") and outside v8 §6's batch file surface (vi_branch_driver.c /
  vi_era_harness.h appear in NO typed hunk, v7/v7b/v8 alike) → **STOP #34** (no in-seat discovery) and
  **STOP #35** (probe RED = STOP before battery; no -fsyntax-only substitution, no cast laundering —
  adding a cast at :43 would be exactly stop #36). run.sh NEVER attempted (0/14); gxdl4 leg + all nm
  leak-screen asserts never reached.
- **Instrument erratum #2 (for the successor, same-turn receipt):** §5's assert list expects
  `ladder7_test` to carry ` T __Z25is_palette_texture_formati` — the fresh applied-tree build shows the
  symbol ENTIRELY ABSENT from `bin/ladder7_test` (R0-def TU not in its link set; bringup.mk:426-431).
  The probe as written would fail that assert even with leg 5 fixed. §4's own nm evidence cites
  `ladder6_tex_consumer.o`, never ladder7_test — the §5 list row contradicts §4. Successor must
  re-derive every export assert against each target's actual link set.

## 3. Successor mandate (v9 addendum)

Type the vi_branch harness class with named era evidence: @new `ControllerInput.h:52` declares
`test_previous_buttons_packed(ControllerInputContext *, s32)` — retype `vi_era_harness.h:49` decl +
`vi_branch_driver.c:41` wrapper param in one hunk pair (driver passes no real pad: check the wrapper's
constituent callers at retype time; menu/frames/run_dl legs share vi_branch.mk). Fold probe errata
#1+#2 into the v9 §5 paste text. Everything else in the v7+v7b+v8 typed set STANDS UNCHANGED — classes
A/B/W + H1/H2/H3 + R0 compile AND link clean at 16 binaries; H4+manifest proven on input_test. One
file-surface row added = one more `make -n` leg + probe re-derivation, not a retype wave.

## 4. Tree state disclosure

Reverted to lane-start: 13 M + untracked build/ dirs only (git status at lane end = 13 M +
build/{bringup,gxdl,gxwindow,input}/). UNTRACKED build/ now carries applied-tree regen + probe-attempt
outputs (deterministic, regenerable, never staged, never committed — stop-3 §4 precedent). Shims +
probe script removed from tree. Submodule never written. Battery logs + old-side captures:
scratch seat426_v8/. Disc paths never printed; local_assets path-class only.

ZERO-BUILD-revert after seat probe attempt; own-path add exactly docs/p3-repin-426-6-seat-stop-1.md;
no -A, no amend, no push, no kanban; Scott Lowry identity. Claims==stat: docs/p3-repin-426-6-seat-stop-1.md
