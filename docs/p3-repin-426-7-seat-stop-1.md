# P3-REPIN-426-7 SEAT STOP DATUM 1 — v9 combined batch halted at linked probe leg 6 (STOP #34+#35): untyped GC_Mtx class on the gx_dl logo lane (third executing dolphin edge)

Lane-start HEAD **c875abe** (verified same-turn); mid-seat drift to **ca63288** — `git diff
--name-only c875abe..HEAD` minus docs/ = **empty** (sibling doc lanes only, verified same-turn).
Submodule READ-ONLY detached @**8369a016f5f2ca900945c77e2c43a31989e13975** (verified lane-start
and lane-end, checkout untouched, never written). 13-file dirty v6 baseline intact at lane start
(sha256 capture) and restored byte-verified at revert (`shasum -c` 13/13 OK). Battery never
attempted; per v8 §8/v7b §6 grammar: revert, commit nothing but this datum.

## 1. Landing executed (all typed hunks verified + applied clean, then REVERTED)

- **26/26 v7+v7b diff-extracted groups** byte-exact count==1 vs current tree (seat426 applier vs
  proven v7c mirror; W7 inline included); all 14 typed files + 2 shims landed.
- **16/16 v8+v9 named old sides count==1** (R0, H1a, H1, H2, H3, H4, VH1a, VH1, VH3, VH3d, VH3c,
  VH2a, VH2b, VH2, VH3b, VP1; sheet-extracted text, content-window anchored — R0 matched at
  shifted :106 post-G-land, exactly the v8 §6 "disjoint lines, re-count post-land" prediction).
  **VP2** whole-file replace gated by same-turn era re-verification: **7/7 window shas MATCH**
  `git show 8369a016f` recomputed.
- **9/9 regen rc=0** @worktree: g6s 37 slices/14 adapter rules · g7 24+5 · g8 walk+s18 · g9 23 ·
  fs golden · hg2 · g6logo · pump 60 slices + manifest (build copy AND tracked
  host/input/input_slices.sha256: **16 @old `void *pad` rows replaced by
  `ControllerInputContext *pad`, 0 void* rows remaining** — v8 §6 step-9 prediction exact).
  **B4**: gen_waivers full regen (12-TSV) → `pso_assert_waivers.h` + `waiver-status.txt`
  **byte-IDENTICAL** to dirty baseline @sha **93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0**
  (stop #25 PASS; trio unchanged); full census ACTIVE waived 2924/3468 over 1549 types; single-TSV
  census **99/3468 over 31 types, keep-flags 3369 (=3468−99)** VERBATIM. **S21 DEAD:NONE**
  (14 operating files vs @new tree).

## 2. Probe v2: legs 1–5 GREEN, leg 6 gxdl4 RED (the stop trigger)

Materialized `docs/p3-repin-426-7-linked-probe.sh` = v9 §4 sheet text byte-exact (diff-clean vs
the dry-run-proven scratch copy; `bash -n` rc=0). Run on the APPLIED tree:

- **Legs 1–5 all rc=0 (compile+link)**: bringup 13 · input 1 · linkgate (D=gitlink) · gxwindow 1 ·
  **vivs** — leg 5 now GREEN: vi_era_slice.cpp regenerated from the @new checkout at the re-pinned
  windows, both `vi_branch`/`vi_branch_flagdtv` linked → **v9 VH1/VH2/VH3/VH3b + VP1/VP2 class
  PROVEN AT LINK** (stop-1's blocker cleared exactly as typed).
- **Leg 6 (gxdl4) RED, make rc=2** after `bin/gx_dl` linked: `gx_logo_driver.cpp:19` →
  `ladder6_tex_prelude.h:45` → era `include/pso/render/RenderSbssGlobals.h:10-12` —
  **`unknown type name 'GC_Mtx'` ×3**.
- **Root cause (machine-derived same-turn, era reads @8369a016f):**
  `RenderSbssGlobals.h:5 #include <dolphin/mtx/GeoTypes.h>` = a **THIRD executing dolphin edge**,
  absent from v7 §1's 13-header closure ("ONLY those two dolphin edges exist in the whole
  executing graph" — true only for the bringup/input/vi lanes; no prior sheet ever compiled a
  gx_dl-lane TU: v8 ran DRYRUN plan-only, stop-1 died at leg 5, v9 never built). On the gx_dl.mk
  logo line `-I host/bringup/include` precedes `-I libs/dolphin/include`, so the S2/S1 shims
  occupy `MTX_H` + `DOLPHIN_MTX_GEOTYPES_H` and the era header never resolves; S1 shim body
  carries **Vec only** (v7 §1 symbol census), while era `GeoTypes.h:14 typedef f32 Mtx34[3][4];`
  + `:20 typedef Mtx34 GC_Mtx;` back the extern decls. v7 §4's 22-unit battery had NO gx_dl-lane
  TU (P3/P11 used the bringup NJS6 set where era -I comes FIRST — v7b §3 flag-mirror erratum
  class recurring at seat).
- **Classification:** deleted/hidden-symbol + shim-surface discovery BEYOND the typed classes =
  **STOP #34** (no in-seat discovery; extending S1 mid-seat = new typed surface, refused) and
  **STOP #35** (probe RED = STOP before battery; no -fsyntax-only substitution; no casts — #36).
  run.sh NEVER attempted (0/14); gxdl4 nm leak-screen + contract-export asserts never reached
  (set -e died at leg 6); menu/logo/frames/settled/AV-1/composite/supply legs never run.

## 3. Successor mandate (v10)

Type the gx_dl-lane shim surface with named era evidence, disclosed as a census-claim correction
to v7 §1 (closure must cover **every** executing TU × **every** mk -I order, not bringup/vi/
input only): minimum class = `Mtx34`+`GC_Mtx` (era GeoTypes.h:14/:20 verbatim) in shim S1 — then
re-run the FULL closure walk (python header walk per lane incl. `ChunkMaterialState.h`,
`GinjaModelQueue.h`, `GinjaMaterialState.h` chains) and machine-enumerate every symbol the
gx_dl/menu/logo/frames TUs need beyond `Vec`; if the walk returns any symbol class beyond
Mtx34/GC_Mtx, type ALL of it in one sheet (cap-permitting) — another leg-by-leg discovery at
seat is a third stop. Probe MUST add per-mk-line compile legs for every gx_dl TU (gx_logo_driver,
gx_logo_av1, gx_menu_driver, gx_dl_driver/metal) mirroring each line's real -I order BEFORE the
seat. v7–v9 typed set STANDS UNCHANGED: legs 1–5 GREEN proves classes A/B/W + R0/H1–H4 + VH/VP
all compile AND link at @8369a016f.

## 4. Tree state disclosure

Reverted to lane-start: 13 M + untracked build/ only (git status at lane end = 13 M +
build/{bringup,gxdl,gxwindow,input,vi_branch}/ — NEW build/vi_branch/ dir from the leg-5 link,
plus applied-tree regen in the older dirs; deterministic, regenerable, never staged, never
committed — stop-1/stop-3 precedent). ladder5_test.cpp restored by count==1 reverse-patch of
exactly the 5 G8 new-sides (sha match verified). Shims + probe script removed. Waiver
d4382fcd→93f0e5fa move NOT landed (trio stays dirty-in-tree, uncommitted — the HALT-memo
authorization rides a future green commit). Submodule never written. Probe log + old-side
captures: scratch seat426_v9run/. Disc paths never printed; local_assets path-class only.

ZERO-BUILD-revert after seat probe attempt; own-path add exactly docs/p3-repin-426-7-seat-stop-1.md;
no -A, no amend, no push, no kanban; Scott Lowry identity; Claims==stat:
docs/p3-repin-426-7-seat-stop-1.md
