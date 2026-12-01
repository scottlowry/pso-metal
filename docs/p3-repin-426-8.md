# P3-REPIN-426-8 — v10 sheet: CLOSURE CENSUS of the dolphin-include class across ALL mk lanes + T1 shim extension + probe v3 (numbered extension; v7–v9 typed sets STAND)

HEAD **819fd2f** (verified same-turn); authority = docs/p3-repin-426-7-seat-stop-1.md (stop-1:
GC_Mtx ×3 unknown at gx_logo_driver.cpp:19 → ladder6_tex_prelude.h:45 → era
RenderSbssGlobals.h:10-12, third reactive dolphin-edge stop). Submodule READ-ONLY detached
@**8369a016f5f2ca900945c77e2c43a31989e13975** (verified same-turn; era reads via git show /
`git archive` into scratch OUTSIDE repo, checkout untouched). 13 dirty v6 baseline files read
only, never staged. Sibling-owned docs (backhalf-reconcile-1, rc-seat-brief-1, the six folding
dirty docs) untouched. ZERO-BUILD: `make -n --always-make` plan capture + header parse ONLY;
no compile, no link, no test, no run.sh. Disc paths never printed.

## 1. CLOSURE CENSUS (census-claim correction to v7 §1, per stop-1 §3 mandate)

**Method (machine, this turn).** Per lane, capture every real compile line via
`make -n --always-make` (6 mk invocations; gx_dl invoked with `all logo logo-av1 menu` so the
logo/menu TUs enter — `all` alone misses them, a probe-blindness class of its own). Parse each
line's `-I` order + `-include` set (per-line, not per-file: bringup NJS6 lines bind ERA
GeoTypes, gx_dl L6CXXFLAGS lines bind the shim — v7b §3 flag-mirror erratum now measured).
BFS the full transitive closure (era blobs @8369a016f + repo/port/compat files + v7-typed S1/S2
virtual overlay), collect every `dolphin/*` edge, compute each edge's ERA surface
(typedef/struct-tag/#define names, transitively over era-dolphin includes), intersect with
comment-stripped tokens of every resolved file in the TU, diff vs names declared by the
RESOLVED tree (existing shims + port types.h + compat force-includes). Script:
docs/p3-repin-426-8-closure.sh (probe v3 leg 0; also the offline sweep).

**Coverage: 6/6 mk lanes** (host/bringup/bringup.mk, host/input/input.mk, host/link/link.mk,
host/gx/gx_window.mk, host/gx/vi_branch.mk, host/gx/dl/gx_dl.mk), 125 distinct compile lines
(bringup 44 · gx_dl 51 · link 15 · gx_window 6 · input 4 · vi_branch 5), 78 (lane,TU,edge)
census rows, 43 TUs carry ≥1 dolphin edge. **Dedup honesty:** gx_dl plan contains the bringup
sub-make lines (same flags; rows mirror bringup) — counted, disclosed, not a new class.

| lane | edge (dolphin surface) | resolution kind | TUs | required symbols (era surface ∩ TU) | provided v7-state? |
|---|---|---|---|---|---|
| bringup | dolphin/mtx/GeoTypes.h | SHIM 13 / ERA 2 | 15 | Vec (NinjaTypes.h:28 NJS_POINT3; ladder7_run_prelude.h:94 `struct TObjPlayer { Vec position; }`) | YES |
| bringup | dolphin/mtx.h | SHIM | 11 | Vec (via SoundRequests.h:5; **zero PSMTX*/C_MTX*/MTXDegToRad consumer tokens lane-wide**) | YES |
| bringup | dolphin/pad.h | SHIM (pre-existing) | 2 | PADStatus | YES |
| bringup | dolphin/os/OSAlloc.h | SHIM (pre-existing) | 1 | OSAllocFromHeap family (memory.cpp:53/65/72; NO bare `OSAlloc` macro use — era :26 macro unreferenced; the only OSAlloc token was the include-path itself) | YES |
| gx_dl | dolphin/mtx/GeoTypes.h | SHIM 15 / ERA 2 | 17 | Vec + **GC_Mtx ×2 TUs** — era RenderSbssGlobals.h:5 edge, :10-12 `extern GC_Mtx *` ×3 (logo line: host/bringup/include precedes libs/dolphin/include) | **NO — GAP G1** |
| gx_dl | dolphin/mtx.h | SHIM | 11 | Vec | YES |
| gx_dl | dolphin/pad.h, dolphin/os/OSAlloc.h | SHIM | 2, 1 | PADStatus; OSAllocFromHeap | YES |
| input | dolphin/pad.h / mtx/GeoTypes.h | SHIM | 3 / 3 | PADStatus; Vec (ChunkMaterialState→NinjaTypes) | YES |
| vi_branch | dolphin/pad.h / mtx/GeoTypes.h | SHIM | 4 / 4 | PADStatus; Vec | YES |
| link | dolphin/os/OSAlloc.h | SHIM | 1 | OSAllocFromHeap | YES |
| link | dolphin/os/OSInterrupt.h / OSContext.h / OSException.h | **ERA** (link lane -I libs/dolphin/include first) | 3 | full era header resolves — shim never fires | YES |
| gx_window | — | — | 0 | **zero dolphin edges** (6 TUs parsed, empty closure) | YES (vacuous) |

**GAP G1 — the ONLY gap class the full sweep finds: `GC_Mtx` (+ its typedef base `Mtx34`),
gx_dl logo lines.** Re-running the sweep with T1 below: **0 missing / 78 rows** (machine,
same-turn; also confirms NO fourth class: no PSMTX/GX/Quat/Mtx44/MtxP/PSQuaternion consumer
requires anywhere, and no unresolved MISS edge on any lane). v7 §1's "ONLY those two dolphin
edges exist in the whole executing graph" is **superseded**: the graph has **five** edge
headers (GeoTypes, mtx, pad, OSAlloc, + link-lane era-bound OS* trio) and one shim-surface gap
(G1).

## 2. T1 — S1 shim extension (typed, era-verbatim; sole gap hunk)

S1/S2 do NOT exist in the current tree (asserted same-turn: `ls host/bringup/include/dolphin/mtx`
rc=1; **count==0** vs current tree). Seat step (1) lands **T1 final form as S1** (supersedes
v7 §1 S1 text byte-region; S2 lands unchanged from v7 §1).

```c
/* pso-metal port-side D4 facade (v7 S1 + v10 T1): era
 * libs/dolphin/include/dolphin/mtx/GeoTypes.h math types, executing-TU class.
 * Surface = era file decls IN FULL (census docs/p3-repin-426-8.md §1: gap G1 =
 * GC_Mtx on gx_dl logo lines). Pattern: pin_dolphin_types guard occupancy;
 * field-order-verbatim law. Layout 3xf32 / [3][4] = era. */
#ifndef DOLPHIN_MTX_GEOTYPES_H
#define DOLPHIN_MTX_GEOTYPES_H
#include "types.h"  /* PORT types.h (f32 rebind), never the era SDK types */
#ifdef __cplusplus
extern "C" {
#endif
/* era-verbatim @8369a016f libs/dolphin/include/dolphin/mtx/GeoTypes.h:11-23 */
typedef struct Vec {
	f32 x, y, z;
} Vec, *VecPtr, Point3d, *Point3dPtr;

typedef f32 Mtx34[3][4];
typedef f32 Mtx23[2][3];
typedef f32 Mtx33[3][3];
typedef f32 Mtx44[4][4];
typedef f32 (*MtxP)[4];
typedef f32 PSQuaternion[4];
typedef Mtx34 GC_Mtx;

typedef struct Quaternion {
    f32 x, y, z, w;
} Quaternion;
#ifdef __cplusplus
}
#endif
#endif
```

New-side vs v7-S1 = exactly the era :14-23 block appended (tab/spaces era-identical: Vec body
tab-indented, Quaternion body 4-space — copied from `git show 8369a016f:libs/dolphin/include/
dolphin/mtx/GeoTypes.h`). **Stop-31 compliance:** guard-name occupancy `DOLPHIN_MTX_GEOTYPES_H`
appears 2× in T1 (ifndef+define) = 2× in era file (grep -c, same-turn); S2 `MTX_H` 2× = era 2×;
no new guard; era -I-first lines unchanged (NJS6 + link lines still bind ERA files — shim
never fires there, interlock order-independent by shared guard names).

No other typed extension required: pad.h/OSAlloc.h pre-existing shims cover their census
requirements (Table §1); link-lane OS* trio resolves to era directly.

## 3. Probe v3 = v9 §4 linked probe + leg 0 (all-lane parse gate) + explicit gx_dl per-TU legs

Seat materializes `docs/p3-repin-426-8-linked-probe.sh` = v9 §4 text VERBATIM plus:

```bash
# leg 0 (NEW, before any make): closure gate — parse-only, ZERO-BUILD.
bash docs/p3-repin-426-8-closure.sh   # rc!=0 = uncensused dolphin edge = STOP #37
# leg 6 (per stop-1 §3: per-mk-line legs for every gx_dl TU, real -I order):
run gxdl-logo   -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_logo"
run gxdl-logoav -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_logo_av1"
run gxdl-menu   -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_menu"
run gxdl-drv    -f host/gx/dl/gx_dl.mk all
```

Leg 0 semantics: re-derives plans via `make -n`, re-runs the §1 sweep against the APPLIED tree
(shim overlay read from the landing files themselves), exits 1 on ANY missing symbol — so a
header edge outside this sheet's table fails BEFORE make, at the gate. `bash -n` rc=0
(same-turn). Offline dry-logic run @pre-land tree: RED (teeth — G1 missing without T1);
with T1 state: GREEN 0/78 (§1, same-turn).

## 4. Receipts (same-turn, python raw-count, repo READ-only)

| assert | result |
|---|---|
| S1/S2 paths vs current tree | **count==0** (absent; T1 is a new-file land, v7 §1 authority) |
| era guard counts | DOLPHIN_MTX_GEOTYPES_H 2=2, MTX_H 2=2 (era vs T1/S2) |
| census sweep v7-state | 78 rows, missing = **{GC_Mtx} ×2 rows, 1 class** |
| census sweep v10-state (T1 overlay) | 78 rows, **missing = 0** |
| closure.sh | `bash -n` rc=0; gate run from repo root: RED pre-land (expected teeth), parse legs all 6 lanes rc=0 |
| lanes censused | 6/6 mk files (all `*.mk` under host/ enumerated: bringup, input, link, gx_window, vi_branch, gx_dl) |

## 5. Integration + verdict

Seat order UNCHANGED (v8 §6), single delta: step (1) lands **T1 final form** as
host/bringup/include/dolphin/mtx/GeoTypes.h (v7 §1 S1 text superseded by §2 above; S2 as v7).
Everything else (S3–S5, G, W, R0/H, VH/VP, regen, linked probe) rides v7–v9 as printed; legs
1–5 GREEN at stop-1 §2 prove those classes stand.

**SEAT-READY: PARTIAL.** Breadth complete (6/6 lanes, all 125 compile lines, 78 rows, single
gap class typed, gate dry-logic GREEN), but (a) probe v3 has not been executed against an
applied mirror this turn (ZERO-BUILD + cap), (b) an independent parallel closure-verify lane is
re-checking this class — its datum rides the seat batch. Full battery meter carried VERBATIM
from v8 §7 + leg-0 gate line.

## 6. Stops

Carried v7b §6 **30–33**, v8 §8 **34–36** (extended: "typed classes" now = v7–v9 set + T1),
**NEW 37.** any `dolphin/*` include edge, or any era-surface symbol requirement, found at seat
that is NOT a row of §1's census table (same lane+edge+required-set) = class NOT closed →
STOP with datum, revert per stop-1/stop-3 grammar. Leg-0 gate RED = stop #37 by construction.

## 7. Honesty / open

(i) Required-set = era-surface names appearing as comment-stripped tokens anywhere in the
resolved TU (upper bound on consumer use; per-header attribution not printed — the GC_Mtx row
matches stop-1's error exactly: RenderSbssGlobals.h:10-12, ×2 logo TUs incl. -DGX_LOGO_AV1).
(ii) `.m`/objc + system-header edges out of scope (no SDK include found in gx_dl_metal.m
closure; D4 regime intends host libc for string.h-class names — sweep confirms no dolphin/
directive on those lines). (iii) link.mk leg measured with `D=$REPO/external/pso-decomp`
override (v8 §5 disclosure). (iv) era-read-only: git show/archive; submodule checkout never
written. (v) 13 dirty files untouched; build/ never written this lane (plans in scratch).

ZERO-BUILD; own-path add exactly docs/p3-repin-426-8.md + docs/p3-repin-426-8-closure.sh
(Claims==stat: 2 files); no -A, no amend, no push, no kanban; Scott Lowry identity.
