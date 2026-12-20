# P3-REPRO-1 / P3-BATTERY-FACE-1 — owner-facing claims reconciled to the measured face (2026-12-20)

Integrator band, three commits: **battery face + fan-supply law** (code),
**reproducibility** (build/tools/paths + the landed mirror), **this ledger
re-ink**. Every number below was produced by a command in the same session; the
tree's previous public claims that could not be reproduced are corrected here
rather than defended. Era submodule untouched (`1c467e8cf6`, porcelain clean,
`git submodule status` verified); zero commits anywhere in `pso-decomp`.

## 1. The title battery had two unguarded dependencies (both real)

**Defect A — synth leg red since the fan landed.** `SG-P` (particle-fan band
acceptance) reads `g_canvas`, which only the **genuine** CPU compositor fills.
It ran unconditionally from `3b51539` (2026-12-05 19:50) onward, so the synth
face measured `12/13 … rc=1` while only the genuine face was ever cited. The
last honest synth claim (`12/12`, `376038b`) predates `SG-P` — the regression
was never caught because the synth face stopped being re-run.

**Defect B — genuine face silently required the fan supply.** `GX_TITLE_EFFECT`
was treated as optional (`load_effect_walk()` returned 0 when unset → no fan
drawn), yet the REV2 goldens and `SG-P`/`SG-M2`/`SG-T7`/`SG-T8B` all pin the
**with-fan** face. A direct run without it died `16/21` naming nothing; and
`preview.sh title-genuine` never exported it, so the owner preview showed a
fan-less title while the driver exited 1 and preview reported success (the
row 76367cf disclosed as `GX_TITLE_EFFECT preview gap … I-20`).

**Landed:** `SG-P` keeps its real gate on genuine and becomes a **loud-SKIPPED**
leg on synth (`HOLD-a3` grammar, never a silent drop — k4 census stays 13); the
genuine path **refuses rc=2** when `GX_TITLE_EFFECT` is unset; `preview.sh
title-genuine` exports it and fails **closed exit 3** when `effect_nt.gvm` is
not staged.

| face | before | after (measured this turn) |
|---|---|---|
| genuine + fan supply | 21/21 rc=0 (needed an env nobody documented) | **21/21 rc=0**, goldens `0x07C57A8C4EDE6F88` / `0x41B6E6D43A624954` / `0xB87CB58095DF5292` |
| genuine, fan supply unset | 16/21 **rc=1**, 5 unnamed FAILs | **rc=2** + `genuine face requires GX_TITLE_EFFECT … refuse` |
| synth | 12/13 **rc=1** (since 2026-12-05) | **13/13 rc=0**, `SG-P … SKIPPED (synth path)` ×1 |
| `preview.sh title-genuine 1` | driver rc=1, preview reported OK | **preview rc=0, driver rc=0, 21/21** |
| `preview.sh title-synth 1` | driver rc=1 | **preview rc=0, driver rc=0, 13/13** |

## 2. Two-source mirrors: one survives, two don't (honest demotion)

`SG-M2`/`SG-T7` cite "python mirror … 0-mismatch byte compare". The mirror
scripts were never in the repo — they lived in a lane scratch dir, with a
partial copy under `fleet/…/MIRROR-ARCHIVE/`. Running that archive today against
the current C dumps:

| mirror | archived face | current golden | verdict |
|---|---|---|---|
| `py_canvas_mirror4.py` (attract, fan REV2) | `0x07C57A8C4EDE6F88` | `0x07C57A8C4EDE6F88` | **reproduces exactly — 0 mismatches / 1,228,800 B** (measured twice: from the archive, and from its new home `tools/canvas_mirrors/`) |
| `py_canvas_mirror5.py` (menu) | `0x43F7AE1E2EA11CAF`, 76,925 byte mismatches | `0x41B6E6D43A624954` | **PREDATES THE FAN — invalid as today's witness** |
| `py_canvas_mirror6.py` (scripted) | `0x4188B88C72D2A2EB`, 27,506 byte mismatches | `0xB87CB58095DF5292` | **PREDATES THE FAN — invalid as today's witness** |

So: the attract golden is genuinely two-source; **the menu and scripted goldens
are single-source right now** (C vs a literal, with no surviving independent
implementation). That sentence replaces any claim that all three are mirrored.
`py_canvas_mirror4.py` lands in `tools/canvas_mirrors/` (repo-relative root,
`PSO_METAL_ROOT` override, reads the gitignored supply + `/tmp` driver dumps;
zero asset bytes), with `README.md` carrying the run recipe, the survivor table
above, and the rule that a golden literal may not move unless a mirror
reproduces the new face byte-for-byte in the same session. **Fan-synced
`mirror5`/`mirror6` re-derivation is a fleet lane, not a doc fix** — until it
lands, `SG-M2`/`SG-T7` are equality-to-literal gates, and they should be
described that way.

## 3. Reproducibility rows

- `build/Makefile`: `parse` and `parse-lp64` shared `$(BUILD_DIR)/parse`, so
  `parse-lp64` `rm -rf`'d the gated arm64_32 artifacts and its `summary.txt` —
  measuring one battery destroyed the other's evidence. `PARSE_DIR` is now
  tag-scoped (`build/parse`, `build/parse-lp64`); `TAG` defaults to `parse`, so
  `make parse`, `list-fail` and `tools/parse_gate.py` are unchanged. Both
  summaries now coexist (measured: arm64_32 `1363` and lp64 `280` side by side).
- `host/link/link.mk`: era root defaulted to the machine-local
  `$(HOME)/Hermes/pso-decomp/pso-decomp` and ignored `DECOMP_ROOT` — the one
  lane contradicting README:107. Now defaults to `external/pso-decomp` (the
  pin), with `DECOMP_ROOT`/`D=` still overriding.
- Same class: `host/bringup/gen_hg2_static_tree.py`, `host/gx/vi_slice_gen.py`
  defaults now resolve to the submodule. Measured honestly at the pin
  (`DECOMP_SHA=1c467e8cf`, `vi_slice_gen.py` → `build/parse`-style dry run): **4 of 7 manifest
  ranges verify** (all four `TLogo.cpp` rows, `sha256` OK) and the leg then **FATALs** on the
  first `TAdVIConfigGC.cpp` row — `src/pso/ui/frontend/TAdVIConfigGC.cpp:88-88 sha256
  01ba4719… != manifest c7db818d…`. That is the known stale bind E439/R19-3 recorded ("the
  sole behavioral stale bind is the vi lane, INERT for the default suite, restamp owed at a vi
  opt-in run") — reproduced here, **not** fixed by this band: re-pinning the three
  `TAdVIConfigGC.cpp` ranges is a vi opt-in decision, and the guard doing its job loudly is
  the system working. `gen_hg2_static_tree.py` with no env at all: `HG2-CENSUS: 81/81 sites +
  rider matched at …/external/pso-decomp`, rc=0.
- **New defect found and fixed while verifying:** `make -f host/link/link.mk
  run` after `clean` died (`comm: obj/syswhitelist.txt: No such file or
  directory`) because `run` never depended on the whitelist target — the
  documented clean-slate path only worked behind `all`/`gate`. Prereq added;
  `clean` → `run` measured **rc=0, 8/8 receipts**.
- Left alone deliberately: `compat/collision/receipts/*.txt` and the docs rows
  quoting `/Users/scott/...`. Those are point-in-time measurement receipts —
  rewriting them would falsify the record.
- **Landmine met during verification (recorded, unreformed).** `tools/assert_policy.py`
  re-emits its census straight into the **tracked** `data/assert-verdicts.tsv` — the waiver
  machine's authority corpus, which `gen_waivers.py` consumes (1,770 of its sources) and whose
  output is sha-pinned by `host/bringup/waiver-header.sha256` into three build verify-stamps.
  Running the tool with no arguments today rewrote 1,214/1,334 lines of that file (row set
  848 → 420, evidence line numbers shifted) before it was reverted with
  `git checkout -- data/assert-verdicts.tsv`; the tree, the waiver header
  (`b98aea33…`, re-checked == the tracked pin) and the submodule (porcelain 0, `1c467e8cf6`)
  are unchanged. Two facts fall out: (a) the committed corpus is a **pre-pin face** and a
  casual census run silently drifts it, exactly the "sha bump on the wrong era of corpus"
  failure AGENTS §2 warns about, with no gate in between; (b) this is why the era-root default
  change had to be paired with a real run. **Owed (fleet lane, medium):** make the census write
  a candidate file and diff-or-refuse, so overwriting the tracked corpus requires an explicit
  flag; until then `assert_policy.py` is not a read-only probe and must not be run casually by
  a lane.

## 4. Parse meters, re-measured today (the README rows were stale in both directions)

| leg | README claim | measured 2026-12-20 @pin `1c467e8cf6` |
|---|---|---|
| arm64_32 legacy anchor | 1,102 / 1,609 | **1,363 / 1,609** (FAIL=246, two consecutive runs) |
| `tools/parse_gate.py` floor | 1,605 (pre-v5, 1,680-unit era) — printed `FAIL … 242` on every tree since the pin moved | **re-stamped to 1,363**; gate rc=0 at the measured face, teeth re-proven (`PSO_PARSE_BASELINE=1364` → rc=1) |
| true-LP64 official | 1,167 / 1,680 (69.5%) | **280 / 1,609** (FAIL=1,329) — the pre-bump headline is dead at this pin |
| full-stack stance | 1,258 / 1,680 | not re-measurable as a number at this pin; dominated by the same NJS-shadow class below |

LP64 failure anatomy (today, `build/parse-lp64/err`): `unknown type name
'Angle3'` 1,981 sites / 538 files; `array size is negative` 1,254 sites, of
which `'NJS_OBJECT_size' …` 696 sites / **662 files**; plus the implicit-int /
expected-identifier mass (5,133 each) behind those. That is the
**P2-AV-scale NJS-shadow adjudication wave** named as a FAIL-CLOSED stop in
`docs/p3-eb-land-1.md` — never run. So the honest public sentence is: the
arm64_32 anchor is green at 1,363 and gated; the adopted-shape LP64 battery
collapsed at the pin and needs that adjudication before any percentage is
quoted again. "96% of the game's files compile-parse" (README:22) is therefore
**retracted to the measured face** pending that wave.

## 5. Missing receipts for the last two code landings

`76367cf` (Rung-1 title confirm teardown) and `1536f9c` (BRANCH-C trial G4
positional bind) were code-only commits with no `docs/` receipt and no STATUS
row; `docs/p3-*` stopped at 2026-12-05 and REFRESH-19 predates both. This doc is
that receipt, backed by a same-session re-measure rather than a reconstruction:

- `hg3_trial_test` supply-live (`GX_TITLE_GVM` = genuine `Title_eng.gvm`,
  `env -i`, pinned root): **rc=0**, `hg3_trial: 67/67`, `T2-S2 … bound-by-name
  21/21 (expected 21), walk end 0xF0480 == file end`, `T2-S1` archive
  `984,192 B fnv1a64 0xE95FA89B756C5D79` (path withheld, bytes never committed).
- `gx_title` genuine (with the fan supply): **rc=0 21/21** incl. `SG-T8A`/`SG-T8B`
  (the Rung-1 legs) with all three goldens byte-identical.
- `run.sh`: rc=0, 15 `EXIT=0`, `BRINGUP GREEN`; waiver header regen byte-identical
  to `host/bringup/waiver-header.sha256` (`b98aea33…5a91`), meter 2,558/1,553.
- `run_dl.sh` rc=0 (`frames=30 … verify_failures=0 samples_ok=210`);
  `run_window.sh` rc=0 (`gx_logo 13/13`, `gx_logo_av1 10/10`); `run_input.sh`
  rc=0 (17/17); `link.mk clean`→`run` rc=0 (8 receipts); `fake_disc`
  regeneration byte-identical (`sinbd_tex.gvr` 1,052 B fnv `93b9be4e18606d07`,
  `gsl_tab2.dat` 192 B fnv `8041c06854655464`) with porcelain still clean.

## 6. Upstream posture as measured today

`git ls-remote https://github.com/zeroz41/pso-decomp.git refs/heads/master` →
**`5a79d15c4b`**; `gh api compare 1c467e8cf6...master` → **ahead 18, behind 0**;
`gh pr list --state open` → **zero open PRs**. The band past the README's face
is `#449`(`2f33337e71`, 896 files) · `b6f6b933f5` (77 classes) · `#451`
(`f6105a0e16`) · `#453` (`dc5a778372`) · `5a79d15c4b` (placement params / member
conversion). The standing rule was *one bump at the next seat-clear, never onto
a tip an open mergeable PR sits on* — with zero open PRs, the hold expired: the
bump is armed and is now the fleet's head of queue (census → bump seat →
battery), not a doc edit.

## 7. What is era-executed and what is our model (README wording correction)

The README headline said the title screen's "real era code … executes natively
… in the original call order". True for the SEGA-logo chain (`TLogo::run_frame`,
`begin_gx_frame`, CLUT/GVPL legs are generated verbatim slices) and for the
scene **construction** path (`initialize_lobby_title_scene`, the
`TTitleScene`/`TTitleMenu`/`TTitleBackground` ctors, the PRS/GVM decoders, the
input pump). **False for the title frame the owner sees**: `gx_title` links no
era title slice — the attract compositor (layer order, src-alpha blend,
additive rings, pulse, `record10`), the menu state machine, the fade overlay and
the particle fan are host-side models with era-cited values and hand-promoted
era tables, locked by canvas goldens. The fan additionally carries `CAL`
constants fitted to owner stills, so `SG-P` is a fit gate, not an era-law gate.
Known model divergences, restated here so they stop living only in code
comments: the pad model reads `.buttons` (not `held_with_sticks` /
`pressed_with_sticks`), so analog-stick cursor repeats don't exist; hold
counters freeze during the fade-in suspend, so a key held across resume reads as
a fresh edge (`SG-T1` encodes that behaviour); the plate path is CPU-composited
and presented as one draw, so `dl_calls=0 vtxdesc=0` in the title stats line;
`gx_dl`'s vertex batch (`g_vcn`) is never reset at present, and `gx_menu_driver`
never calls `gx_dl_fifo_reset` — safe for today's 1–2-frame drivers, an
`exit(3)` overflow in any long-running loop.

Promoting `TTitleMenu::run_task` / `TTitleBackground::render` to real slices
(the logo path is the precedent) is the strategy call in front of the owner, not
a lane task.
