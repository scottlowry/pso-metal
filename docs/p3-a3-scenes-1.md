# P3-A3-SCENES-1 — recognizable whole-element RGB5A3 pair renders: signboard plate + "PSO EP" menu text (zero-build, 2026-11-30)

Owner says swatch grids aren't helpful — this lane renders two REAL scenes whole-element,
each under both laws, side-by-side, upscaled for the eye. Decides NOTHING itself; witness
§6 keeps gate law LANDED until Scott rules. HEAD `2c4c260` verified same-turn; every
host cite re-opened at HEAD this turn (`git show HEAD:host/gx/dl/gx_logo_clut.h` :51-64
landed decoder verbatim; `host/gx/dl/gx_menu_driver.cpp` :98-135 CI4 page twins + :213-232
want tables; `host/gx/dl/gx_menu_dl.h` :227-240 `gxh_ci4_expand_ti8x8`). Submodule
`external/pso-decomp` detached @`8369a016f`, era reads object-level only, checkout untouched.
Laws: LEFT = landed `gxh_rgb5a3_rgba8` polarity (bit15=1→RGBA444 floor); RIGHT = V-bitrep
witness polarity (a3-fix §1 PINNED ext-consensus: bit15=1→RGB555 opaque, bitrep scaling).

## 1. MEDIA (machine-local /tmp, never committed)

- `/tmp/a3_scenes/signboard_pair.png` — 1040×512: the signboard plate (256² CI8 TI8x4
  surface from `local_assets/sinbd.gvr` × real GVP bank `local_assets/hyouji_a.gvp`
  fmt-2 payload @0x10), composited source-over the 8-px checker (holes read as holes),
  nearest ×2, landed left | witness right, 16-px gutter bg(48,48,48).
- `/tmp/a3_scenes/menutext_pair.png` — 544×72: the driver R-b "PSO EP" text block exactly
  as composed (CI4 TI8x8 page built from `local_assets/S18all04.fon` slots P/S/O/E at
  (0/20/40/60,0) × `local_assets/b256_menutext01_e.GVP` bank, C_INK white modulate =
  identity, 66×18 quad span with the 9-px space leg as bare checker), same checker
  composite, nearest ×4 (chosen over ×2 for the 18-px-tall line; lossless), landed left
  | witness right. Caption strip NOT baked — legend is this doc: **left = landed,
  right = witness-law**.

Generator = scratch `a3_scenes_gen.py` (stdlib, ppm2png grammar: ct2/filter-0/no-tIME);
two-source asserts fired before render: golden fnvs `sinbd 580CC3F5451A3EDC` / `hyouji_a
7818A36ACF96C1EB` / `font BD4DD1C8E5D4569E` / `fon 9FC7883109C94D02` ✓; full-bank law fnvs
reproduce witness §4 (landed `5430FC251C0E5F40`, V-bitrep `40A37C89BD9DC619`) ✓; pair §2
C8/C9 texel asserts ((82,2)→2, (29,7)→3) ✓; all 11 driver g_want + g_ca7_want cells
reproduced by the port ✓ — disclosed: rb-text §4 row-5 quote is stale (T2/T4/T5 = idx0
WHITE), driver table is authority (its own :208-211 comment).

## 2. What each image shows (one sentence) + expected visual deltas (machine-computed)

**Signboard:** "the full 256² signboard plate as textured on our screens today (left) vs
the same bytes under the emulator-hardware law (right)." 254 of 255 used bank entries
decode differently; 64,306 of 65,536 px change: opaque→hole **29,362** (incl. `0x0078`
blue wall: 29,128 px solid blue → pure checker bleed-through), hole→opaque **10,284**
(`0x8000` row: 6,444 px checker → solid black), opaque↔semi **23,387**, magenta-class
(R-dominant pinks/purples) **8,610 → 0** (e.g. `0x6011`: 2,871 px (197,0,139) → near-black
teal (0,17,17,α219); olive `0xCEF7`: 1,650 px olive-α145 → pale teal α255); only
1,230 px (mostly white `0xFFFF`) unchanged. Left half = today's recognizable board;
right half = flat gray/near-black ghost with checker bleeding through the blue wall.

**Menu text:** "the 'PSO EP' line as first drawn by R-b (left) vs under the witness law
(right)." 1,026 text px + 162 space-leg px (space identical): cream stems **201 → 0**
(all become flat gray 187,187,187), red AA **87 → 0** (all → near-black α182), solid
black **81 → 0** (all → holes showing checker), white bg **657 unchanged**. Discriminator
per pair §3: ANY red in the text = landed-only; gray-letters-with-black-holes = witness-only.

## 3. Owner instruction (one line)

Left half is what our screens showed today; right half is the emulator-hardware law —
match either to real PSO on your TV.

## 4. Determinism receipts (2 runs, `cmp` byte-identical)

- `signboard_pair.png` 52,488 B fnv1a64 `62D708439EF7AA12` (run1 == run2, cmp ✓)
- `menutext_pair.png` 1,366 B fnv1a64 `361D510632B195A8` (run1 == run2, cmp ✓)
- Readback QA via `footage_scan.load_png_rgb`: texel(82,2) L=(197,0,139) R=(18,33,33)
  composited; texel(29,7) L=(218,228,150) α-composited olive R=(156,189,189); menu
  (1,5) L-cream/R-gray, (19,2) L-black/R-checker-hole, (25,2) L-red/R-dark ✓.

Discipline: zero builds/tests/launches; stdlib python on untouched `local_assets` bytes,
path-class names only, bytes never committed, disc paths never printed; no repo write
except this doc; no build/ touch; no -A, no amend, no push, no kanban; own-path add
exactly this file.
*Claims==stat: docs/p3-a3-scenes-1.md*
