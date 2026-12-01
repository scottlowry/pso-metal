# P3-PROBE3-AUDIT-1 — probe v3 coverage audit vs v10b's typed input/vi GeoTypes shims (3305902)

HEAD **9d9901e** (re-resolved same-turn; v10b sheet @3305902 verified ancestor). Submodule
READ-ONLY detached @**8369a016f5f2ca900945c77e2c43a31989e13975**; era reads via `git -C
external/pso-decomp show` only. ZERO-BUILD: this lane ran `bash -n` on authored script text +
shell-semantics stubs in scratch OUTSIDE repo; NO compile, NO make, NO test, NO run. Code
files read via `git show HEAD:path`. 13 dirty v6 files untouched. Disc paths never printed.
Question: does probe v3 as printed (docs/p3-repin-426-8.md §3, v10b-corrected) cover the
newly-typed v10b set — S1@host/bringup/include/dolphin/mtx/GeoTypes.h (T1 final form, GC_Mtx
ext), S2@host/bringup/include/dolphin/mtx.h, and the input/vi GeoTypes resolution (§8(3)
S1-sole-provider ruling)?

## 1. Probe v3 as printed — leg list + asserts (verbatim extract)

v10b §3 (verbatim): "Seat materializes `docs/p3-repin-426-8-linked-probe.sh` = v9 §4 text
VERBATIM plus:"

```bash
# leg 0 (NEW, before any make): closure gate — parse-only, ZERO-BUILD.
bash docs/p3-repin-426-8-closure.sh   # rc!=0 = uncensused dolphin edge = STOP #37
# leg 6 (per stop-1 §3: per-mk-line legs for every gx_dl TU, real -I order):
run gxdl-logo   -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_logo"
run gxdl-logoav -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_logo_av1"
run gxdl-menu   -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_menu"
run gxdl-drv    -f host/gx/dl/gx_dl.mk all
```

v9 §4 body VERBATIM (extracted from `git show HEAD:docs/p3-repin-426-7.md` §4 code block;
diff-verified byte-identical to scratch copy same-turn — VERBATIM-MATCH):

```bash
#!/usr/bin/env bash
# P3-REPIN-426-7 v9 linked probe (replaces 426-6 §5): compile+link ALL lane binaries, run NONE.
# Erratum fixes: (1) bash-3.2 safe array expansion; (2) export asserts re-derived per link set.
set -euo pipefail
cd "${PROBE_REPO:-$(git -C "$(dirname "$0")" rev-parse --show-toplevel)}"
REPO=$PWD; M=(); [ "${DRYRUN:-0}" = 1 ] && M=(-n --always-make)
run(){ local t="$1"; shift; echo "PROBE: $t"; make ${M[@]+"${M[@]}"} "$@"; }
run bringup  -C host/bringup -f bringup.mk all
run input    -C host/input   -f input.mk all
run linkgate -C host/link    -f link.mk all "D=$REPO/external/pso-decomp"
run gxwindow -C host/gx      -f gx_window.mk all
run vivs     -C host/gx      -f vi_branch.mk all
run gxdl4    -f host/gx/dl/gx_dl.mk all "$REPO/build/gxdl/bin/gx_logo" \
             "$REPO/build/gxdl/bin/gx_logo_av1" "$REPO/build/gxdl/bin/gx_menu"
[ "${DRYRUN:-0}" = 1 ] && { echo "PROBE DRYRUN rc=0 (targets planned, none built)"; exit 0; }
B=$REPO/build; LEAK=0
for x in "$B"/bringup/bin/* "$B"/input/bin/* "$B"/gxdl/bin/* "$B"/gxwindow/bin/* \
         "$B"/vi_branch/bin/* "$REPO"/host/link/out/pso_first_link; do
  [ -f "$x" ] || continue
  nm -u "$x" | grep -E 'pso_era_|mem_alloc|mem_free|is_palette_texture_format|ControllerInputContext|xmalloc|xfree|sys_alloc' \
    && { echo "LEAK: $x"; LEAK=1; } || true
done
[ "$LEAK" = 0 ] || { echo "PROBE RED: undefined game symbols at link"; exit 1; }
for x in "$B"/bringup/bin/hg3_walk_test "$B"/bringup/bin/hg3_trial_test; do
  nm "$x" | grep -q ' T _mem_alloc$'; nm "$x" | grep -q ' T _mem_free$'; done
nm "$B/input/bin/input_test" | grep -q ' T __Z35pso_era_test_pressed_buttons_packedP22ControllerInputContexti'
# R0 export: ONLY binaries whose link set carries gen/ladder6_tex_consumer.o
# (bringup.mk:383 ladder6_test; gx_dl.mk:79 BRINGOBJS -> gx_logo + gx_logo_av1).
# ladder7_test link set (bringup.mk:426-431) does NOT carry it — assert dropped (erratum #2).
for x in "$B/bringup/bin/ladder6_test" "$B/gxdl/bin/gx_logo" "$B/gxdl/bin/gx_logo_av1"; do
  nm "$x" | grep -q ' T __Z25is_palette_texture_formati'; done
# VH class exports (both vi binaries): driver forwarder def + glue era def (INPUT_OBJS link).
for x in "$B/vi_branch/bin/vi_branch" "$B/vi_branch/bin/vi_branch_flagdtv"; do
  nm "$x" | grep -q ' T __Z28test_previous_buttons_packedP22ControllerInputContexti'
  nm "$x" | grep -q ' T __Z36pso_era_test_previous_buttons_packedP22ControllerInputContexti'; done
echo "PROBE GREEN: lane binaries linked; H1/H2/H3 C-name exports, H4+VH mangled defs, R0 s32 def all present; zero leaks"
```

Leg inventory: **leg 0** closure gate (parse-only); **legs 1–5** lane makes (bringup, input,
linkgate w/ `D=` override, gx_window, vi_branch); **leg 4b** gxdl4 (all + 3 logo/menu targets);
**leg 6** per-TU gx_dl lines; DRYRUN short-circuit; post-build nm asserts: leak scan (8-token
regex, all 6 bin dirs + pso_first_link), H1/H2 `mem_alloc`/`mem_free` defs (hg3 binaries), H4
input mangled export, R0 `is_palette_texture_format` (exactly the 3 link sets carrying
gen/ladder6_tex_consumer.o), VH pair on both vi binaries.

## 2. Coverage diff vs combined v10b typed set

| # | lane | TU(s) | typed row / gap | consuming leg(s) | covered by v3-as-printed? |
|---|---|---|---|---|---|
| 1 | gx_dl | gx_logo_driver.cpp, gx_logo_driver.cpp -DGX_LOGO_AV1 | G1: GC_Mtx/Mtx34 via RenderSbssGlobals.h:10-12 (SHIM 15/ERA 2 rows; logo lines bind bringup/include first) | leg 0 (post-land re-sweep 0-missing/78) + legs 4b/6 (compile+link) | **YES** |
| 2 | bringup | 11 mtx.h-edge TUs (via SoundRequests.h:5) | cv-G1 → S2 (v10b §8(5)) | leg 0 + leg 1 | **YES** |
| 3 | input | input_state.cpp, input_test.cpp, gen/input_pump_glue.cpp | cv-G2/§8(3): GeoTypes → S1 via `-I$(BRINGUP)/include` position-2 (NO era -I on lane) | leg 0 (input.mk plan capture, 4 lines) + leg 2 | **YES** (resolution); see rows 6–7 |
| 4 | vi_branch | vi_era_slice.cpp, vi_branch_driver.c (-x c++), both binaries (4 command lines / 2 TU names — bookkeeping) | §8(3) same S1 path | leg 0 (vi_branch.mk plan, 5 lines) + leg 5 | **YES** (resolution); see rows 6–7 |
| 5 | link / gx_window | OS* trio era-bound / zero dolphin edges | §1 rows 43–45, v10b §8(5) agree | leg 0 (+leg 3 vacuous) | **YES** |
| 6 | S1 file content | decl block era-verbatim incl. alias set VecPtr/Point3d/Point3dPtr/MtxP/PSQuaternion | v10 §2 / v10b §8(4) typed law | **NONE**: closure.sh `TYPEDEF_` regex (line 69: `typedef\s+[^;{}]*?…;`) cannot cross the struct body's braces — blind to multi-name typedef aliases; zero census consumers today ⇒ alias drop = leg-0 GREEN + compile GREEN | **NO** → addendum leg 0b byte-parity |
| 7 | S1/S2 stop-31 interlock | guard occupancy counts | v10 §2 stop-31 (2=2 vs era both files) | **NONE**: no leg greps guard counts | **NO** → leg 0b |
| 8 | §8(3) DECLINE | no twin `*dolphin/mtx/GeoTypes.h` under host/ (e.g. declined host/input/include placement) | v10b §8(3) single-provider law | **NONE**: a content-divergent twin at position-1 shadows S1 on input/vi, provides Vec-family tokens, compiles GREEN; leg 0 overlay models only the two S1/S2 landing paths | **NO** → leg 0b |
| 9 | MTX_PS interlock | S2 `#define MTX_PS` | era grep @pin: MTX_PS appears ONLY in era libs/dolphin/include/dolphin/mtx.h itself — zero external `#ifdef MTX_PS` consumers on any lane | N/A | **vacuous — no gate needed** |

Receipts (this turn, raw counts): T1-PARITY-TRUE (era GeoTypes.h lines 11-23 byte-substring of
sheet §2 T1 text); era guard counts DOLPHIN_MTX_GEOTYPES_H 2, MTX_H 2; T1 file count 2.

## 3. Guard-name collision per lane (-I first-match order)

Port-tree occupancy of `DOLPHIN_MTX_GEOTYPES_H` (git grep HEAD, excluding docs/external):
`ladder7_run_prelude.h:53`, `ladder6_logo_prelude.h:32,34` — both are `#ifndef` **checks**
(guard never defined there) wrapping fallback `struct Vec { f32 x, y, z; };`
(ladder7:54, ladder6:35). Definitional occupancy = era files + S1/S2 (shared-name interlock).

| lane | first-match reality @land | collision analysis |
|---|---|---|
| bringup (44 lines) | NJS6 ×6: era -I first → era GeoTypes/mtx bind, guard defined, shim body skipped; executing lines: S2→S1 bind, era unreachable (D4 drop) | Shared guards (2=2, stop-31) make interlock order-independent: whichever binds, the other's body is guard-skipped; no double-def path. Fallback blocks: prelude lines include era chain first (SoundRequests.h:5 edge fires before/at prelude fallback point); empirical clear = v9 stop-1 §2 legs 1–5 GREEN on the applied mirror, same fallback shapes, and leg 0 post-land sweep GREEN across all 78 rows. |
| input (4) / vi_branch (5) | `-I host/input/include` (pad.h only, NO mtx/) → `-I host/bringup/include` → S1/S2; NO `-I libs/dolphin/include`, NO compat/njs (v10b §8(2) flag lines) | Era GeoTypes/mtx unreachable → S1/S2 are sole definers; position-1 dir has no mtx/ subtree so S1 is unshadowed **as typed** — a twin placement (row 8) would collide by precedence, not by guard (same guard name would then mask S1 silently). No fallback prelude in these lanes' TU set (prelude includers: bringup/gx_dl files only; `#include` grep of input_state.cpp/vi_era_slice.cpp for prelude = 0). S1's `#include "types.h"` → PORT host/bringup/include/types.h (§8(4)). |
| gx_dl (51) | logo lines: host/bringup/include BEFORE libs/dolphin/include → S1(T1 w/ GC_Mtx) wins; other lines per §1 rows 39–40 | Same shared-guard interlock; era RenderSbssGlobals.h:5 edge resolves to S1 → GC_Mtx provided (G1 closed). |
| link (15) | `-I libs/dolphin/include` first → OS* trio + any dolphin edge binds ERA | Shim never fires (v10 §2: "era -I-first lines unchanged"); no collision surface. |
| gx_window (6) | zero dolphin edges | Vacuous. |

compat/pso_metal_compat.h force-include: ZERO Vec/GC_Mtx/Mtx34/guard tokens (v10b §8(4)) →
no redefinition vs shim body on any lane.

## 4. Corrected paste-ready probe v3 — bash-3.2-safe addendum (leg 0b)

v9 §4 erratum #1 law honored throughout (`${M[@]+"${M[@]}"}` safe expansion under `set -u`;
`"${DRYRUN:-0}"` defaulted tests; no other array expansions). **New finding this audit (bash
3.2.57 + pipefail class):** a naive twin counter `… | grep -v -x "$G" | wc -l` inside `$(…)`
assignment aborts SILENTLY when grep selects nothing (rc=1 → pipefail → assignment rc=1 →
`set -e` exit before any echo) — the LEG0b green path kills the probe with no message. Stub
receipt (scratch, outside repo): naive form rc=1 no output; guarded form
`{ grep -v -x "$G" || true; }` rc=0 TWIN=0 @bash 3.2.57. Leg 0b sits after leg 0, before
legs 1–6; parse-only, ZERO-BUILD. Seat materializes `docs/p3-repin-426-8-linked-probe.sh` as:

```bash
#!/usr/bin/env bash
# P3-REPIN-426-7 v9 linked probe (replaces 426-6 §5): compile+link ALL lane binaries, run NONE.
# Erratum fixes: (1) bash-3.2 safe array expansion; (2) export asserts re-derived per link set.
set -euo pipefail
cd "${PROBE_REPO:-$(git -C "$(dirname "$0")" rev-parse --show-toplevel)}"
REPO=$PWD; M=(); [ "${DRYRUN:-0}" = 1 ] && M=(-n --always-make)
run(){ local t="$1"; shift; echo "PROBE: $t"; make ${M[@]+"${M[@]}"} "$@"; }
bash docs/p3-repin-426-8-closure.sh || { echo "LEG0 RED: uncensused dolphin edge -> STOP #37"; exit 1; }
# leg 0b (p3-probe3-audit-1 addendum; after leg 0, before legs 1-6; parse-only, ZERO-BUILD):
G="host/bringup/include/dolphin/mtx/GeoTypes.h"; M2="host/bringup/include/dolphin/mtx.h"
for f in "$G" "$M2"; do
  [ -f "$f" ] || { echo "LEG0b RED: landing file absent: $f"; exit 1; }
done
TWIN=$(find host -name GeoTypes.h -path '*dolphin/mtx/*' | { grep -v -x "$G" || true; } | wc -l | tr -d ' ')
[ "$TWIN" = 0 ] || { echo "LEG0b RED: twin GeoTypes shim present (v10b 8(3) DECLINE violated)"; exit 1; }
[ "$(grep -cw DOLPHIN_MTX_GEOTYPES_H "$G")" = 2 ] || { echo "LEG0b RED: S1 guard count != 2 (stop-31)"; exit 1; }
[ "$(grep -cw MTX_H "$M2")" = 2 ] || { echo "LEG0b RED: S2 guard count != 2 (stop-31)"; exit 1; }
if ! python3 -c 'import subprocess,sys; era="".join(subprocess.run(["git","-C","external/pso-decomp","show","8369a016f:libs/dolphin/include/dolphin/mtx/GeoTypes.h"],capture_output=True,text=True,check=True).stdout.splitlines(True)[10:23]); sys.exit(0 if era in open(sys.argv[1]).read() else 1)' "$G"; then
  echo "LEG0b RED: S1 decl block != era GeoTypes.h:11-23 byte-verbatim (closure.sh TYPEDEF_ regex is blind to multi-name typedef aliases VecPtr/Point3d/Point3dPtr/MtxP; byte-parity is the alias-set interlock)"
  exit 1
fi
echo "LEG0b GREEN: S1/S2 landed; single provider; guards 2/2; era byte-parity"
run bringup  -C host/bringup -f bringup.mk all
run input    -C host/input   -f input.mk all
run linkgate -C host/link    -f link.mk all "D=$REPO/external/pso-decomp"
run gxwindow -C host/gx      -f gx_window.mk all
run vivs     -C host/gx      -f vi_branch.mk all
run gxdl4    -f host/gx/dl/gx_dl.mk all "$REPO/build/gxdl/bin/gx_logo" \
             "$REPO/build/gxdl/bin/gx_logo_av1" "$REPO/build/gxdl/bin/gx_menu"
# leg 6 (per stop-1 §3: per-mk-line legs for every gx_dl TU, real -I order):
run gxdl-logo   -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_logo"
run gxdl-logoav -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_logo_av1"
run gxdl-menu   -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_menu"
run gxdl-drv    -f host/gx/dl/gx_dl.mk all
[ "${DRYRUN:-0}" = 1 ] && { echo "PROBE DRYRUN rc=0 (targets planned, none built)"; exit 0; }
B=$REPO/build; LEAK=0
for x in "$B"/bringup/bin/* "$B"/input/bin/* "$B"/gxdl/bin/* "$B"/gxwindow/bin/* \
         "$B"/vi_branch/bin/* "$REPO"/host/link/out/pso_first_link; do
  [ -f "$x" ] || continue
  nm -u "$x" | grep -E 'pso_era_|mem_alloc|mem_free|is_palette_texture_format|ControllerInputContext|xmalloc|xfree|sys_alloc' \
    && { echo "LEAK: $x"; LEAK=1; } || true
done
[ "$LEAK" = 0 ] || { echo "PROBE RED: undefined game symbols at link"; exit 1; }
for x in "$B"/bringup/bin/hg3_walk_test "$B"/bringup/bin/hg3_trial_test; do
  nm "$x" | grep -q ' T _mem_alloc$'; nm "$x" | grep -q ' T _mem_free$'; done
nm "$B/input/bin/input_test" | grep -q ' T __Z35pso_era_test_pressed_buttons_packedP22ControllerInputContexti'
# R0 export: ONLY binaries whose link set carries gen/ladder6_tex_consumer.o
# (bringup.mk:383 ladder6_test; gx_dl.mk:79 BRINGOBJS -> gx_logo + gx_logo_av1).
# ladder7_test link set (bringup.mk:426-431) does NOT carry it — assert dropped (erratum #2).
for x in "$B/bringup/bin/ladder6_test" "$B/gxdl/bin/gx_logo" "$B/gxdl/bin/gx_logo_av1"; do
  nm "$x" | grep -q ' T __Z25is_palette_texture_formati'; done
# VH class exports (both vi binaries): driver forwarder def + glue era def (INPUT_OBJS link).
for x in "$B/vi_branch/bin/vi_branch" "$B/vi_branch/bin/vi_branch_flagdtv"; do
  nm "$x" | grep -q ' T __Z28test_previous_buttons_packedP22ControllerInputContexti'
  nm "$x" | grep -q ' T __Z36pso_era_test_previous_buttons_packedP22ControllerInputContexti'; done
echo "PROBE GREEN: lane binaries linked; H1/H2/H3 C-name exports, H4+VH mangled defs, R0 s32 def all present; zero leaks"
```

Receipts: `bash -n` rc=0 under GNU bash 3.2.57(1)-release (arm64-apple-darwin26), same-turn;
v9 §4 body embedded VERBATIM (diff-verified); v10b §3 additions embedded VERBATIM (sheet §3
block + leg 6 placement per §3's own wording).

## 5. Verdict for seat-4's gate

**As printed (v10b §3): INSUFFICIENT** — coverage of every v10b-typed gap ROW's *resolution +
symbolization* is complete (rows 1–5: leg 0 re-sweep + per-lane compile/link legs; input/vi
GeoTypes edges ARE exercised by legs 0/2/5 because closure.sh reads the overlay from the
landing files themselves and captures input.mk/vi_branch.mk plans per-line), but three
typed-law invariants introduced/re-typed by v10b pass GREEN silently: S1 era-verbatim content
incl. alias set (closure.sh TYPEDEF_ brace-blindness), stop-31 guard counts, §8(3)
single-provider twin absence — plus the twin-counter silent-abort trap if any leg-0b variant
is hand-copied naive.

**With §4 leg-0b addendum: SUFFICIENT.** Seat-4 runs the §4 text as-is; leg-0b RED/stop-#37
grammar unchanged; no mk, prelude, shim, or waiver file touched by this audit; stop list
carries v7b §6 30–33 + v8 §8 34–36 + v10 §6 37 (no new stop — addendum gates existing typed
laws, stop-31/§8(3), not a new class).

ZERO-BUILD; own-path add exactly docs/p3-probe3-audit-1.md (Claims==stat: 1 file); no -A, no
amend, no push, no kanban; Scott Lowry identity; disc paths never printed; submodule untouched.
