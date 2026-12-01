# P3-CLOSURE-RECHECK-1 — v10 closure re-check (resume/salvage), both passes vs combined typed set

HEAD **9d9901e**, submodule @**8369a016f** (read-only; ls-tree + git show byte-arbiter used
this turn). ZERO-BUILD: python-stdlib sweeps in scratch outside repo; no make/compile/test
ever invoked. Disc paths never printed.

## 0. VERDICT (lead)

**CONFIRM** — per p3-closure-verify-1.md RE-CHECK DUTY: the v10 sheet
(docs/p3-repin-426-8.md, @3305902 incl §-errata) DOES type providers for both convicted
edge classes — G1 (`dolphin/mtx.h` via SoundRequests.h:5) = S2, G2
(`dolphin/mtx/GeoTypes.h` via ChunkMaterialState.h:4→NinjaTypes.h:7) = S1 (+T1 GC_Mtx
extension for v10's own gx_dl gap). Verdict form: **CONFIRM-with-convictions-on-prior-sheets**
(prior sheets' G1/G2 absence stands as recorded; v10 cures it). No fourth gap class on either
pass; no NEW unresolved edge introduced by the typed shims.

**GO for seat-4.** The duty's blocking clause (no bringup-rung≥5 / input / vi legs before
providers exist) is discharged: 0 MISS rows post-land on both independent mechanics.

## 1. Method + mirror fidelity (verified, not trusted)

Salvaged partials from the interrupted lane were re-verified before reuse; sweep2 was
completed (its sample-only print masked discrimination — rerun with full-report dump, both
roots correct; first salvage run had used one ROOT for both modes → identical files, voided).

- `mirror` = HEAD + combined typed set v7(426-4 S/G)+v7b(426-5 W)+v8(426-6 H/R0)+v9(426-7
  VH)+v10/v10b(426-8 §-errata: input/vi `-I$(REPO)/compat/njs` rows, T1 GC_Mtx extension,
  S3 prelude retirement), python-applied. `preland` = same minus v10 delta.
- Differential audit: exactly 5 deltas (S2 `dolphin/mtx.h` + S1 `dolphin/mtx/GeoTypes.h`
  files NEW; ladder7_run_prelude.h S3 local-`struct Vec`→`#include` swap; input.mk:25 and
  vi_branch.mk:48 compat `-I` insert). Matches sheet §8 claims row-for-row.
- S1 decl block `typedef struct Vec … Quaternion;` **byte-identical** to `git show
  8369a016f:libs/dolphin/include/dolphin/mtx/GeoTypes.h` (arbiter re-run this turn);
  guard `DOLPHIN_MTX_GEOTYPES_H` 2=2; S2 mirrors era mtx.h shape (MTX_H, types.h,
  `<dolphin/mtx/GeoTypes.h>`).

## 2. Per-lane table (sweep1 = BFS first-match + force-include closure; sweep2 = independent
era-typedef-vocab + parent-chain trace, closure-aware)

| lane | G1 `dolphin/mtx.h` | G2 `dolphin/mtx/GeoTypes.h` | sweep1 pre→post | sweep2 family-gaps pre→post |
|---|---|---|---|---|
| bringup | S2 SHIM (7 TUs: ladder7_seam/test, hg3_walk_seam/test, hg3_trial_seam/test, hg3_heap_supply) | S1 SHIM (same 7 + prelude edge) | 8 MISS → 0 | guard×10/Vec×1 → 0 |
| input | n/a | S1 SHIM via compat-njs `NinjaTypes.h:33` (input_state, input_test) | 2 MISS → 0 | 2 → 0 |
| vi_branch | n/a | S1 SHIM (vi_branch_driver.c, input_state.cpp) | 2 MISS → 0 | 2 → 0 |
| gx_dl | S2 SHIM (same 7) | S1 SHIM + **GC_Mtx/T1** (7 + gx_logo_driver) | 8 MISS → 0 | guard×10/Vec×1 → 0 |
| link | none | none (clean) | 0 MISS | 0 |
| gx_window | none (vacuous) | none | 0 MISS | 0 |
| **total** | resolved | resolved | **20 MISS → 0 MISS** (35→49 rows, all SHIM-resolved) | **123→123 gap-keys identical; mtx-family 26 TUs → 0** |

Residual sweep2 gaps (uintptr_t/offsetof/OSTicksToMilliseconds/GX_TRUE/GX_FALSE/OSAlloc …)
are the closure-verify-1 §3 adjudicated false-positive baseline (host stdint/objc-provider,
not era-dolphin surface) — unchanged by v10, hence teeth-with-no-new-damage.

## 3. Guard rows (collision audit per lane -I order)

| guard | holders reachable | winner per lane | collision? |
|---|---|---|---|
| `DOLPHIN_MTX_GEOTYPES_H` | S1 shim + era header (era only on gx_dl `NJS6` classes: `-I$(BRINGUP)/include` precedes `-I$(DECOMP_ROOT)/libs/dolphin/include`, gx_dl.mk:42-43) | S1 everywhere; era suppressed by own identical guard; era unreachable on bringup (D4 drops `-I libs/dolphin`), input/vi (no era dolphin path; S5 allow-list rows input.mk:25-26/vi_branch.mk:48 put compat first) | NO — single provider, guard-locked |
| `MTX_H` | S2 shim + era mtx.h (NJS6 tail only) | S2 | NO |
| compat-njs `NinjaTypes.h` shadow vs era | both same-guard; compat position-1 via S5 rows | shadow (intended P2-AR posture); its `:32 "types.h"` → port types.h (host/input/include has none) | NO |
| force-include pair (`compat/pso_metal_compat.h`+waiver) | zero Vec/GC_Mtx/Mtx34/guard tokens (sheet §8(4), grep re-spot) | shim body live | NO |

## 4. New edges introduced by typed shims

`ladder7_run_prelude.h→dolphin/mtx/GeoTypes.h` (S3 swap), `mtx.h→{types.h, <dolphin/mtx/GeoTypes.h>}`,
`GeoTypes.h→types.h`, compat-njs `NinjaTypes.h:33→<dolphin/mtx/GeoTypes.h>` — all resolve to
shims in every lane that pulls them (sweep1 post: 44 SHIM rows, 0 UNRESOLVED; sweep2 key-set
identical pre/post ⇒ no new gap rows). +14 rows pre→post = resolved composition, not new damage.

## 5. Seat-4 disposition

**GO.** Typed-set closure complete at @land mirror; bringup-rung≥5, input, vi_branch, gx_dl
legs unblocked per duty clause. No conditions, no convictions on v10 itself.

Same-turn self-verification: sweep1/sweep2 JSONs + mirror differential recomputed this turn
from salvaged scratch; era byte-arbiter re-run @8369a016f; sheet §1 rows 34/35/38/41 + §8(3)-(5)
cross-cited; HEAD/submodule state re-read. Claims==stat below.
