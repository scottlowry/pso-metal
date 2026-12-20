# canvas_mirrors — genuine-title two-source instruments

The title battery's canvas goldens are `fnv1a64` literals in
`host/gx/dl/gx_title_driver.cpp`; the two-source law says each one must be
reproducible by an INDEPENDENT implementation, not just re-read by the same C
code. These are that second implementation.

## What is here, and what is actually proven

| mirror | face | golden | status (measured 2026-12-20) |
|---|---|---|---|
| `py_canvas_mirror4.py` | attract f=120 | `GT_CANVAS_FNV_F120` `0x07C57A8C4EDE6F88` | **LIVE, byte-exact** — 0 mismatches / 1,228,800 B vs the same-run C dump (this turn, see receipt below) |
| — | menu state-1 | `GT_CANVAS_MENU_FNV_F120` `0x41B6E6D43A624954` | **NO SURVIVING MIRROR** (see gap) |
| — | scripted timeline 40:8,100:4 | `0xB87CB58095DF5292` | **NO SURVIVING MIRROR** (see gap) |

Fan-synced revisions of mirror5 (menu) / mirror6 (scripted) were used at
landing (`3b51539`, 2026-12-05 19:50) but lived in a lane scratch dir
(`…/cache/scratch/t4seat/`) and are gone. The archived copies
(`…/fleet/cards-20261205/MIRROR-ARCHIVE/py_canvas_mirror5.py`,
`…mirror6.py`) PREDATE the CARD-2 fan: run against today's C face they print
the retired pre-fan goldens `0x43F7AE1E2EA11CAF` / `0x4188B88C72D2A2EB` with
76,925 / 27,506 byte mismatches. Consequence, stated plainly: **the menu and
scripted goldens are currently single-source** — `SG-M2` and `SG-T7` compare
the C canvas against a literal, with no independent second implementation left
to disagree with it. Re-deriving those two mirrors is a fleet lane, not a
comment fix.

## Run mirror4 (needs the gitignored genuine supply)

```sh
cd ~/Hermes/pso-metal
R=$PWD; make -C host/gx/dl -f gx_dl.mk title
env -i PATH="$PATH" HOME="$HOME" \
  PSO_F7_DIR="$R/host/bringup/local_assets" \
  GX_TITLE_GVM="$R/host/bringup/local_assets/Title_eng.gvm" \
  GX_TITLE_EFFECT="$R/host/bringup/local_assets/effect_nt.gvm" \
  GX_TITLE_DUMPBUF=1 build/gxdl/bin/gx_title | tail -2
python3 tools/canvas_mirrors/py_canvas_mirror4.py 120
cmp -s /tmp/py_canvas.raw /tmp/title_canvas.raw && echo "0-MISMATCH (1,228,800 B)"
```

`GX_TITLE_DUMPBUF` must run WITHOUT `GX_TITLE_MENU_SCRIPT`: the dump is the
restored attract tail, and a script changes the main-loop face (`SG-4`/`SG-P`
then read the scripted frame instead).

The mirror reads the gitignored genuine pair plus the driver's own decoded fan
slots (`/tmp/gfx_5.raw`, `/tmp/gfx_43.raw`, exported under `GX_TITLE_DUMPBUF`).
Repo root resolves from the file location or `PSO_METAL_ROOT`. No asset bytes,
no disc path, ever lands in the repo — this directory holds only the model code
(measured 2026-12-20: `AA=127 fnv=07C57A8C4EDE6F88`, sizes 1,228,800/1,228,800,
`mismatches=0`).

## Rules

- A golden literal may not move unless a mirror (or a named new instrument)
  reproduces the new face byte-for-byte in the same session, and the receipt is
  quoted in the landing commit.
- Mirror output is a verdict, not a suggestion: 0-mismatch or the golden stays.
- If a mirror and the C face disagree, localize with per-layer slab dumps
  before touching either side — the mirror has been the guilty party before.
