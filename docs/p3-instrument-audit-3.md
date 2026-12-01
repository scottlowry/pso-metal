# P3-INSTRUMENT-AUDIT-3 — instrument audit re-run on the three new instruments (probe v3 §4, closure sweep, token-visibility v11)

HEAD **b6bc58c** re-resolved same-turn at write (lane intake 1cb9743; drift = sibling docs-only
commits incl. **v11 landing 6ede866** — `git diff --name-only 1cb9743..HEAD` minus docs/ = 0).
Submodule READ-ONLY detached @**8369a016f**; era reads via `git -C external/pso-decomp show` only.
ZERO-BUILD: `bash -n`, git-show text greps, python-stdlib resolution sims in scratch OUTSIDE repo;
no make/compile/run ever invoked. Code files read via `git show HEAD:path` only. Disc paths never
printed. Verdict summary: **1 SOUND / 2 SOUND / 3 SOUND — 0 toothless legs, 0 dead needles.**

## 1. Probe v3 text (docs/p3-probe3-audit-1.md §4, a54e79c) — SOUND

- `bash -n` on the §4 paste-ready fence (lines 124–179, extracted via git show): **rc=0** @bash
  3.2.57 same-turn. `bash -n` on docs/p3-repin-426-8-closure.sh: **rc=0**.
- Reference existence @HEAD: leg-0 target closure.sh PRESENT; all 6 mk files PRESENT; binary
  targets anchor-verified @HEAD: bringup.mk:383 `all: $(BIN)/ladder6_test` + hg3_walk_test:528 +
  hg3_trial_test:577 · input.mk:78 input_test · vi_branch.mk:52 both vi bins · gx_dl.mk:31-33
  logo/logo-av1/menu → $(BIN)/gx_logo{,_av1}/gx_menu · gx_dl.mk:79 BRINGOBJS carries
  gen/ladder6_tex_consumer.o · ladder7 link set :423-428 carries NOT (erratum #2 drop justified).
- **Landing-only legs (correct teeth — must be and ARE red pre-land):** leg 0 (S1/S2 files ABS @HEAD
  verified `git cat-file -e`; input.mk:25-27 / vi_branch.mk:46-49 -I sets carry NO era
  libs/dolphin/include → G1/G2 rows MISS → CLOSURE RED; independent conviction record =
  closure-verify-1 CONVICT 16 TUs), leg 0b, legs 1–6 + all nm asserts (build/ outputs untracked).
  **RUN-TODAY TEETH PROOF (leg 0b):** fence lines 132–145 executed from scratch relative-path cwd at
  HEAD → `LEG0b RED: landing file absent: host/bringup/include/dolphin/mtx/GeoTypes.h` rc=1.
- **Dead-needle audit (every assert vs typed content):** era-parity python (line 141) run TODAY
  against the 426-8 §2 T1 fence text → **parity rc=0**; `grep -cw DOLPHIN_MTX_GEOTYPES_H` on typed
  T1 = **2** ✓; era GeoTypes.h guard = 2, era mtx.h `MTX_H` = 2 ✓. nm needles byte-match typed
  signatures: `' T _mem_alloc$'`/'_mem_free$' ↔ 426-6:103 `extern "C" void *mem_alloc(u32)` (C
  name ✓); `' T __Z35pso_era_test_pressed_buttons_packedP22ControllerInputContexti'` ↔ H4 typed
  (426-6:147, s32→i, P22 ✓); `' T __Z28test_previous_buttons_packedP22ControllerInputContexti'` ↔
  VH1 (426-7:103); R0 `' T __Z25is_palette_texture_formati'` ↔ 426-6 §3. TWIN counter uses the
  guarded `{ grep -v -x || true; }` form (§4 trap avoided) ✓; `${M[@]+"${M[@]}"}` bash-3.2 form ✓.
- CAVEAT-1 (not a tooth): S2's final reworded body exists only in sheet prose (426-4 §S2 description
  + 426-8 §4 claim `MTX_H 2×=2×`) + seat-4 applied-mirror (reverted); MTX_H=2 satisfiable by
  construction (ifndef+define), attested at land by stop-8 §1. Wake re-grep at land covers it.

## 2. Closure sweep (c2aa2eb docs + d97ccb5 scripts; closure.sh @HEAD) — SOUND

Spot-check 4 era include edges (≥3 required), re-derived by `git show` HEAD/era-pin, NOT trusted:

| edge (table claim) | re-derived @8369a016f / @HEAD | match |
|---|---|---|
| G1 `SoundRequests.h:5` → `dolphin/mtx.h` (bringup 7-TU table row; closure-verify conviction) | era include/pso/audio/SoundRequests.h:5 = `#include "dolphin/mtx.h"` ✓; provider @HEAD = none (S2 ABS) | **YES** |
| G2 `ChunkMaterialState.h:4` → `NinjaTypes.h:7` → `<dolphin/mtx/GeoTypes.h>` | era :4 = pso/system/NinjaTypes.h; era NinjaTypes.h:7 = `#include <dolphin/mtx/GeoTypes.h>` ✓ | **YES** |
| compat-njs `NinjaTypes.h:33` → `<dolphin/mtx/GeoTypes.h>`, compat-first (probe3 §3) | HEAD compat/njs/pso/system/NinjaTypes.h:33 exact ✓; host/input/include = dolphin/pad.h only, NO mtx/ ✓ | **YES** |
| T1: `RenderSbssGlobals.h:10-12` `extern GC_Mtx *` ×3 (426-8 §1 row) | era :10-12 = 3 GC_Mtx externs ✓; gx_dl.mk:41-43 NJS6 puts bringup/include before era libs/dolphin/include ✓ | **YES** |

Mechanics: plan capture is `make -n` only (line 21) — parse-only by design; not run this lane
(zero-build), recipe grep `clang(\+\+)? .* -c ` matches observed recipe form (clang++ -target …).
CAVEAT-2 (disclosed, not new): gate scope = dolphin-edge include closure only; era game-header
token renames (#426 class) structurally invisible — self-disclosed stop-8 §2/§3; screened by
v11 leg-4c compile + 14-TU gen vocabulary audit (instrument 3), not silently.

## 3. Token-visibility sweep (v11 class; stop-8 §3 mandate; 426-9 LANDED @6ede866 this lane) — SOUND

- **Teeth (UNRESOLVED reproduces at HEAD+typed-set-minus-v11):** gen_ladder6_logo.py @HEAD emits
  exactly ONE header `#include "ladder6_logo_prelude.h"` (:71) + verbatim TLogo::run_frame slice
  (docstring :8 range 94-115 ⊇ :112 `request_main_phase(MAIN_PHASE_RESET);` — era cite re-derived
  ✓); ladder6_logo_prelude.h @HEAD includes ONLY types.h/stddef.h/ladder6_tex_prelude.h (:25-27),
  declares `request_main_phase(s32)` (:44) + `struct MainPhaseState` (:40) but NO enum; v7–v10b
  typed set adds zero providers on that surface (426-4:114 **S4 NO-EDIT** ladder6_logo_prelude.h;
  VH3c enum lands host/gx/vi_era_harness.h — vi lane, different token; F2 retype = dirty-baseline
  ladder3_logo_prelude.h, not in glue closure). → MAIN_PHASE_RESET **UNRESOLVED** reproduced
  statically; matches stop-8 §2 real-compile error (glue.cpp:28:28). Tree-wide HEAD hits exist ONLY
  in bringup gen-script literals (gen_ladder8_walk/gen_ladder9_trial), not gx_dl surface — stop-8
  `host/gx/ compat/` = 0-hits claim consistent.
- **Fix-proof (RESOLVED with v11 hunk):** M1 old-side anchor `#include "ladder6_tex_prelude.h"`
  count==1 @HEAD ✓; applied to scratch mirror, quoted-include sim resolves
  `pso/system/MainPhase.h` → external/pso-decomp/include/pso/system/MainPhase.h via era include -I
  (present in L6CXXFLAGS gx_dl.mk:43) ✓; header self-contained (35 lines, **0 #includes**, pure
  enum; MAIN_PHASE_RESET=0 @:13 re-derived) ✓ — mandate compliance: mechanism chosen ONCE
  (prelude-include, precedent ladder3_logo_prelude.h:15 + ladder7_run_prelude.h:65 as sheet cites),
  all 14 gen TUs machine-audited per mandate.
- Probe v4 (docs/p3-repin-426-9-probe.sh): `bash -n` **rc=0**; line-diff vs §4 fence = ONLY the
  5-line leg-4c insertion (29a30,34) → VERBATIM-MATCH claim TRUE re-verified; leg-4c object targets
  exist @HEAD (gx_dl.mk:60/:63 ladder6_logo_glue.o / ladder6_gx_glue.o; LOGOBJS :80) — not dead
  tooth.

## 4. Verdicts

| instrument | verdict | findings |
|---|---|---|
| 1 probe v3 §4 (a54e79c) | **SOUND** — bash -n 0; landing-only legs enumerated; leg-0b RED-at-HEAD run today; all needles byte-match typed content | 0 (caveat-1 provenance note) |
| 2 closure sweep | **SOUND** — bash -n 0; 4/4 spot-checked edges re-derive to table claims | 0 (caveat-2 = disclosed scope limit) |
| 3 token-visibility v11 | **SOUND** — teeth reproduced + fix-proof derived (v11 landed mid-lane; NOT-YET-AUDITABLE branch overtaken, full audit executed) | 0 |

Tools fit to gate seat-5 as-printed. Same-turn ancestor cites: a54e79c c2aa2eb d97ccb5 62ac249
6ede866 YES @b6bc58c. No -A, no amend, no push, no kanban, no builds; Scott Lowry identity;
Claims==stat: docs/p3-instrument-audit-3.md (1 file).
