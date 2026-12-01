# P3-CLOSURE-VERIFY-1 — independent second transitive-closure sweep (v2 mechanics)

HEAD **49c7d30** (re-resolved same-turn; submodule clean @**8369a016f** — filesystem reads ≡
`git show 8369a016f:path`, `git -C external/pso-decomp status` empty + rev-parse match, both
checked this turn). ZERO-BUILD lane: python-stdlib BFS in scratch outside repo; no make/ninja/
compile ever invoked. Disc paths never printed. **v10 sheet (docs/p3-repin-426-8.md) NOT
committed at lane time** → verdict is against the CURRENT HEAD shim surface only.

## 0. VERDICT (lead)

**CONVICT.** The class-closure claim is NOT complete at @HEAD: two unresolvable
`<dolphin/...>`-family edge classes reach executing TUs in THREE lanes (bringup, input,
vi_branch) — 16 compile-invoked TUs total — and neither has a provider anywhere in the
lane's -I order at HEAD. Seat-4 dies at file-not-found on first leg that touches them.
Non-dolphin missing-type sweep: CLEAN (zero real gaps; `uintptr_t`/`BOOL`/`uint` hits are
host-`<stdint.h>`/objc-runtime providers, `GXTexObj` hit was comment/string-literal-only —
all adjudicated false-positive, §3).

Mechanics DIFFER from v10 by construction: per-compile-command-class BFS over first-match
resolution (stop-31 rule as a resolver, not a grep), generated-TU include sets read from the
GENERATORS' emit templates (mk `printf` blocks + `gen_*.py`), SDK typedef vocabulary built
from `libs/dolphin/include/dolphin/**` and matched against closure-local definitions — not
against header-name lists.

## 1. Convictions (lane | TU | unresolvable edge | provider-status)

**G1 — bringup lane, `dolphin/mtx.h` NEW at @new-pin.** Era byte evidence:
`include/pso/audio/SoundRequests.h` @6b38b5383 has TWO includes (`types.h` only);
@8369a016f:5 adds `#include "dolphin/mtx.h"` (PR #429 "spell out … declarations the source
left implicit"). In every `br_cxx` command class (-I host/bringup/include, era include/, era
src/) NO provider exists for `dolphin/mtx.h`: host/bringup/include/dolphin/ holds only
`os/OSAlloc.h`. Chain: `ladder7_run_prelude.h -> pso/audio/SoundRequests.h -> dolphin/mtx.h`
(MISSING).

| lane | TU (compile cmd) | unresolvable edge | provider-status |
|---|---|---|---|
| bringup | gen/ladder7_runframe_glue.cpp (br_cxx) | `dolphin/mtx.h` via SoundRequests.h via ladder7_run_prelude.h | MISSING |
| bringup | ladder7_seam.cpp, ladder7_test.cpp (br_cxx) | same | MISSING |
| bringup | gen/ladder8_walk_glue.cpp, gen/ladder8_s18_glue.cpp (br_cxx) | same | MISSING |
| bringup | hg3_walk_seam.cpp, hg3_walk_test.cpp (br_cxx) | same | MISSING |
| bringup | gen/ladder9_trial_glue.cpp, hg3_trial_seam.cpp, hg3_trial_test.cpp, hg3_heap_supply.cpp (br_cxx, via ladder9_trial_prelude.h:→ladder7_run_prelude.h) | same | MISSING |

Typed-fix suggestion (era-side cited): mirror the **IN0-3 precedent** (host/input/include/
pso_input.h:19–27 — disclosed reader-shell deviation instead of pulling dolphin/mtx/*): add
a counted `dolphin/mtx.h` shim under host/bringup/include/ providing only what
SoundRequests.h references, OR replace the era-header include in ladder7_run_prelude.h with
its own decl shell (same pattern as the existing counted shells there).

**G2 — input + vi_branch lanes, `dolphin/mtx/GeoTypes.h` (pre-existing at BOTH pins — v7-class
trap, never drifted away).** Era byte evidence: `include/pso/render/ChunkMaterialState.h:4`
→ `pso/system/NinjaTypes.h:7` `<dolphin/mtx/GeoTypes.h>` (OLD :6, NEW :7 — line shifted by
ByteOrder.h, edge stands @both pins). compat/njs SHADOWS NinjaTypes.h but the NJS-allow-list
law (docs/p2-njs-repin-1.md §6, AR §5) forbids `-Icompat/njs` on input/vi lanes → era header
wins first-match → MISSING.

| lane | TU | unresolvable edge | provider-status |
|---|---|---|---|
| input | input_state.cpp, input_test.cpp (in_cxx, via pso_input.h:13 ChunkMaterialState.h) | `dolphin/mtx/GeoTypes.h` via era NinjaTypes.h | MISSING |
| input | gen/input_pump_glue.cpp (in_cxx, via pso_input.h) | same | MISSING |
| vi_branch | vi_era_slice.cpp (vi_cxx, via vi_era_harness.h→pso_input.h) | same | MISSING |
| vi_branch | vi_branch_driver.c -x c++ (vi_cxx) | same | MISSING |

Typed-fix suggestion: extend host/input/include/dolphin/ with a `mtx/GeoTypes.h` shim
(same PADStatus-only law as dolphin/pad.h:1–40, field order byte-copied from era SDK
dolphin/mtx/GeoTypes.h @8369a016f, reachable ONLY via -Ihost/input/include); alternative =
IN0-3-style counted shell in pso_input.h for ChunkMaterialState.h's PadSlot face.

**Clean lanes:** link (era SDK on -I via UC full set + CB shim OSAlloc.h — era-first-match,
provider-status era-first-match, NOTE: link.mk `D` = sibling checkout, pin-independent),
gxwindow (zero dolphin edges), gxdl (l6/menu/substrate all resolve: era SDK via NJS6, or no
dolphin edge; `gen/ladder6_gx_glue.c` under gxd_cglue carries NO dolphin edge — prelude-clean).

## 2. Non-gap disclosures (audited, no hunk)

- `font_statics_golden.h` (font_test.cpp): generated at build into `$(GEN)`, recipe carries
  `-I$(GEN)` — resolvable at compile time.
- `sys/mman.h`, `sys/stat.h`, `sys/wait.h`, `fcntl.h`, `cstdio`, `cstddef`, `vector`: host
  SDK/stdlib, bind via clang default paths (D5 hosted regime) — not lane-`-I` obligations.
- bringup `dolphin/os/OSAlloc.h` from era memory.cpp: SHIM-PROVIDES (host/bringup/include).
- input `dolphin/pad.h`: SHIM-PROVIDES (host/input/include, PADStatus-only).
- br_njs6 / gxd_l6cxx `dolphin/mtx/GeoTypes.h` from compat/njs + RenderSbssGlobals.h:
  ERA-FIRST-MATCH via `-I$(DECOMP_ROOT)/libs/dolphin/include` — intentional allow-list, not a gap.

## 3. Type-gap pass (step 5), adjudication

SDK-only typedef vocabulary (era dolphin headers) × closure-local `typedef/struct/enum`
definitions, string-literals+comments stripped: only hits were `uintptr_t` (host <stdint.h>
via types.h:16 — PROVIDED), `BOOL`/`uint` in gx_dl_metal.m (objc runtime — PROVIDED), and
`GXTexObj` string-occurrences in gx_logo_driver.cpp:608/1753/1769 (comment + CHECK message —
NON-SITE, verified by literal-stripped re-scan). Zero non-dolphin missing-type gaps.

## 4. Method + re-check duty

Script pair: `sweep.py` (BFS + first-match + force-include closure) / `sweep2.py` (parent-
chain trace + closure-aware type defs), scratch outside repo, stdlib-only, runtime <2 s.
**RE-CHECK DUTY: when docs/p3-repin-426-8.md lands, re-run both passes against the sheet's
typed set — G1+G2 must appear there (16 TUs / 2 edge classes) or v10 is convicted on this
datum independently.** If v10 adds providers for G1/G2, verdict flips to CONFIRM-with-
convictions-on-prior-sheets; absence of either class = seat-4 must NOT run bringup-rung≥5,
input, or vi legs before its own lane's leg completes.
