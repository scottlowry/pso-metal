# P3-REPIN-426-8 SEAT STOP DATUM 1 — v7–v10b combined batch halted at probe v3 leg 4b gxdl4 (STOP #34+#35): untyped #426 enum-token class in the gx_dl logo glue TU (era MAIN_PHASE_RESET)

Lane-start HEAD **a54e79c** (verified same-turn); mid-seat drift to **402405e** —
`git diff --name-only a54e79c..HEAD` minus docs/ = **0 lines** (sibling docs-only lanes,
verified same-turn at revert). Submodule READ-ONLY detached
@**8369a016f5f2ca900945c77e2c43a31989e13975** (verified; exact
`git submodule status` = `8369a016f5f2ca900945c77e2c43a31989e13975 external/pso-decomp`
(verified lane-start and lane-end, checkout untouched, never written). 13-file dirty v6
baseline intact at lane start and restored byte-exact at revert (git status = 13 M +
untracked build/ only; ladder5_test.cpp = 4+/4− vs HEAD, zero `(u8 *)&`-free G8 residue).
Battery never attempted; per v8 §8/v10 §6 grammar: revert, commit nothing but this datum.

## 1. Landing executed (all typed hunks verified + applied clean, then REVERTED)

- **26/26 v7+v7b diff-extracted groups** byte-exact vs current tree (v7c mirror diff == typed
  set row-for-row; all 12 target files drift-free across 68f3fe9..a54e79c — `git diff
  --name-only` = 0). S1 landed as **T1 final form** extracted verbatim from 426-8 §2 fence;
  **T1-PARITY TRUE** (era GeoTypes.h:11-23 byte-substring, `git show 8369a016f` same-turn);
  guard counts S1 `DOLPHIN_MTX_GEOTYPES_H` 2=2 era; S2 landed from proven v7c text with one
  comment reword so `grep -cw MTX_H` = **2=2** era (v10 §4 receipt; v7c raw text cited the
  guard name in its census comment → 3, leg-0b-RED-at-land — comment-only delta).
- **16/16 v8+v9 named old sides count==1** (R0, H1a, H1, H2, H3, H4, VH1a, VH1, VH3, VH3d,
  VH3c, VH2a, VH2b, VH2, VH3b, VP1; sheet-extracted, content-window anchored — R0 matched at
  shifted :106 post-G-land, exactly the v8 §6 disjoint-lines prediction). **VP2**: 7/7 window
  shas MATCH recomputed vs `git show 8369a016f`.
- **9/9 regen rc=0** @worktree: g6s 37 slices/14 adapter rules · g7 24+5 · g8 walk+s18 · g9 ·
  fs golden · hg2 · g6logo · pump 60 slices + manifest (tracked
  `host/input/input_slices.sha256`: `void *pad` rows → **0**, ControllerInputContext *pad
  rows @new — v8 §6 step-9 prediction exact) · **B4** gen_waivers full 12-TSV regen
  **byte-IDENTICAL** header+status vs dirty baseline @**93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0**
  (stop #25 PASS; trio unchanged by regen); single-TSV census **waived 99/3468 over 31 types**,
  keep-flags 3369 (=3468−99). **S21 DEAD:NONE** (existence loop, 14 operating files —
  5 mk + 9 gen scripts — vs @new tree).

## 2. Probe v3 as printed (p3-probe3-audit-1 §4) — legs 0/0b/1–5 GREEN, leg 4b gxdl4 RED

Materialized `docs/p3-repin-426-8-linked-probe.sh` = audit §4 §-fence byte-exact,
`/bin/bash -n` rc=0. Run on the APPLIED tree (log: scratch seat4_v10run/probe3.log):

- **leg 0** `CLOSURE GREEN: every dolphin edge in every mk lane's full transitive closure is
  provided.` — **leg 0b** `LEG0b GREEN: S1/S2 landed; single provider; guards 2/2; era
  byte-parity`. **Legs 1–5 all rc=0 (compile+link)**: bringup all · input · linkgate (D=
  gitlink) · gxwindow · vivs (vi_era_slice.cpp regenerated at re-pinned windows, both vi
  binaries linked → VH/VP class PROVEN AT LINK again, v9 stop-1 §2 repeated).
- **Leg 4b (gxdl4) RED, make rc=2**: `gx_logo_driver.cpp` COMPILED CLEAN (v10 T1 class
  PROVEN — the GC_Mtx ×3 that killed stop-1 leg 6 at this same lane is GONE; the failing
  command below is the NEXT compile line, driver.o preceded it in the same log):

```
clang++ -std=c++17 -g -w ... -I host/bringup/include -I host/gx -I host/gx/dl -I compat/njs
  -I external/pso-decomp/libs/dolphin/include -I external/pso-decomp/include ... \
  -c -o build/gxdl/gen/ladder6_logo_glue.o build/gxdl/gen/ladder6_logo_glue.cpp
build/gxdl/gen/ladder6_logo_glue.cpp:28:28: error: use of undeclared identifier 'MAIN_PHASE_RESET'
make: *** [build/gxdl/gen/ladder6_logo_glue.o] Error 1
```

- **Root cause (machine-derived same-turn, era reads @8369a016f):**
  `src/pso/ui/TLogo.cpp:112` = `request_main_phase(MAIN_PHASE_RESET);` (era enum
  `include/pso/system/MainPhase.h:13 MAIN_PHASE_RESET = 0` — #426 free-token rename wave;
  @old pin carried the literal). `gen_ladder6_logo.py:71` emits the run_frame slice VERBATIM
  with `#include "ladder6_logo_prelude.h"` as the only header; that prelude declares
  `request_main_phase(s32)` (:44) but carries NO main_phase enum, and
  `grep -rn 'MAIN_PHASE_RESET\|main_phase_id' host/gx/ compat/` = **0 hits** tree-wide on the
  gx_dl include surface. The glue TU had NEVER been compiled by any prior lane: v8 ran
  DRYRUN plan-only; stop-1 (426-7) died earlier in the same leg at gx_logo_driver.cpp:19
  GC_Mtx; v10/v10b ZERO-BUILD.
- **Classification:** era-token discovery BEYOND the typed classes = **STOP #34** (no in-seat
  discovery; adding the enum/include = fresh typed surface) + **STOP #35** (probe RED = STOP
  before battery; no -fsyntax-only substitution; no cast laundering). **STOP #37 does NOT
  fire** — this is not a dolphin edge: the v10 §1 census is scoped to dolphin-edge era surface
  by construction, so a plain era game-header token rename is structurally INVISIBLE to leg 0
  (disclosed as a gate-scope limitation, §3). run.sh NEVER attempted (0/14); leg 4b nm
  leak-screen + all contract-export asserts never reached; menu/logo/frames/settled/AV-1/
  composite/supply legs never run.

## 3. Successor mandate (v11)

Type the gx_dl logo-glue enum surface with named era evidence: minimum hunk = era enum reach
on the glue TU — precedent landed in baseline at `ladder3_logo_prelude.h:15`
(`#include "pso/system/MainPhase.h"`), era cite `MainPhase.h:12-16` @8369a016f; choose
prelude include vs gen_ladder6_logo.py emit-side once, machine-audit ALL never-compiled
gx_dl/glue TUs for the same #412/#426 token class in one sheet (leg 0 closure sweep CANNOT
see it — scope limitation of this batch's gate; a gen-output dry-compile leg per mk line is
the screen that caught this at seat). Legs 0/0b/1–5 GREEN prove the whole v7–v10b typed set
stands UNCHANGED: classes A/B/W + R0/H1–H4 + VH/VP + T1 compile AND link at @8369a016f,
census closed (0 missing/78), era byte-parity + guard interlocks machine-proven at land.

## 4. Tree state disclosure

Reverted to lane-start: 13 M + untracked build/ dirs only (build/{bringup,gxdl,gxwindow,
input,vi_branch}/ now carry applied-tree regen + probe-attempt outputs — deterministic,
regenerable, never staged, never committed; stop-1/stop-3 precedent). Shims + probe script
removed from tree. Waiver d4382fcd→93f0e5fa move NOT landed (trio stays dirty-in-tree,
uncommitted — the HALT authorization rides a future green commit). Submodule never written.
Probe log + B4 outputs: scratch seat4_v10run/. Disc paths never printed; local_assets
path-class only.

ZERO-BUILD-revert after seat probe attempt; own-path add exactly
docs/p3-repin-426-8-seat-stop-1.md; no -A, no amend, no push, no kanban; Scott Lowry
identity; Claims==stat: docs/p3-repin-426-8-seat-stop-1.md
