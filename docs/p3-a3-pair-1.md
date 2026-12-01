# P3-A3-PAIR-1 — 3-law RGB5A3 discriminator pair-render: legend + determinism receipts (zero-build, 2026-11-30)

**⚠ APPLY ONLY ON OWNER CONVICTION OF LANDED RGB5A3 POLARITY** — this doc executes the
preview leg of `docs/p3-a3-fix-1.md` §6 ONLY; gate law stays LANDED (witness §6) until
Scott rules. It decides NOTHING by itself; ambiguous ⇒ no seat (a3-fix §7 stop-2).

HEAD `c3fede8` verified same-turn (v5 wave mid-drift: this lane observed
`4a9d919→3a7768c→c3fede8` start→commit; this doc carries NO line cites into repo files —
all numerics come from a3-fix §2 / witness §4 tables + `local_assets` path-class bytes,
so wave drift cannot stale it). Submodule `external/pso-decomp` detached @`8369a016f`
object-level (mid-v5), checkout untouched. OUTDIR `/tmp/a3_pair` machine-local, never
committed; no repo write except this doc.

## 1. Artifact

`/tmp/a3_pair/a3_discriminators.png` — 872×248 RGB8 PNG, stdlib-only (zlib+struct,
filter-0 scanlines, no tIME; grammar per `host/gx/preview/tools/ppm2png.py`). 30 blocks
= 3 law-rows × 10 cell-columns, each 72×72, composited source-over an 8-px checkerboard
(128/192 greys) with integer `(c·a + bg·(255−a) + 127)//255` — so α=0 reads as pure
checker ("hole"), α=255 as solid. Canvas bg (48,48,48); 8-px gutters inside groups,
24-px between groups A|B|C|D. NO baked text: identification is positional, per §2.

**Row order (fixed):** TOP row = landed polarity · MIDDLE row = V-floor
(ext-order+floor) · BOTTOM row = V-bitrep (ext-order+bit-replication, a3-fix PINNED).
**Columns (fixed, left→right):** C1–C4 group A (menu font bank), C5–C7 group B
(`hyouji_a` signboard bank G-cells), C8–C9 group C (signboard-frame pixel predictions),
C10 group D (control). Block centers: x = 52,132,212,292,388,468,548,644,724,820;
y = 52 (landed) / 132 (V-floor) / 212 (V-bitrep).

## 2. Legend table (expected RGBA per law — a3-fix §2a/§2b/§2c, witness §4)

Values decoded from REAL bank entries read this turn out of untouched `local_assets`
bytes (path-class: `hyouji_a.gvp` payload @0x10 BE-u16 ×256;
`b256_menutext01_e.GVP` fmt-2 16 entries @0x10); every entry asserted vs table first.

| col | element | src val | landed (top) | V-floor (mid) | V-bitrep (bottom) | what moves |
|---|---|---|---|---|---|---|
| C1 | T1/T7/T8 + CA-7 idx3 | font[3] `0x7BBB` | (246,238,222,255) cream | (187,187,187,255) | (187,187,187,255) | cream vs `0xBBBBBB` gray |
| C2 | CA-7 idx1 black | font[1] `0x0000` | (0,0,0,255) solid black | (0,0,0,0) hole | (0,0,0,0) hole | opaque vs transparent |
| C3 | CA-7 idx2 red | font[2] `0x5000` | (164,0,0,255) red | (0,0,0,182) dark | (0,0,0,182) dark | red-in-text vs near-black |
| C4 | pal[255] row | bank[255] `0x8000` | (0,0,0,0) hole | (0,0,0,255) black | (0,0,0,255) black | hole vs black |
| C5 | G-C1/G-C6 | bank[2] `0x6011` | (197,0,139,255) magenta | (0,17,17,218) near-black | (0,17,17,219) near-black | magenta vs teal-black |
| C6 | G-C3/G-C7 | bank[3] `0xCEF7` | (238,255,119,145) olive | (156,189,189,255) pale teal | (156,189,189,255) pale teal | olive vs pale blue |
| C7 | G-C4/C8/C9/D11–13 | bank[1] `0x0078` | (0,24,197,255) blue | (0,119,136,0) hole | (0,119,136,0) hole | opaque vs transparent |
| C8 | frame px ≈(274,114) | bank[tix(82,2)=2] `0x6011` | = C5 | = C5 | = C5 | signboard wall prediction |
| C9 | frame px ≈(221,119) | bank[tix(29,7)=3] `0xCEF7` | = C6 | = C6 | = C6 | signboard wall prediction |
| C10 | pal[0] control | bank[0] `0xFFFF` | (255,255,255,255) | same | same | UNCHANGED all laws (white-balance ref) |

## 3. Owner discriminator instructions (judge against your own footage/screen)

One glance question: **does the console match the TOP row (landed) or the BOTTOM TWO
rows (ext polarity)?** Cheapest looks, per impact §3:

1. **Signboard wall** (logo/title phase, accepted 1:1 quad 256²@(192,112)): sample the
   frame pixels near screen (274,114) → magenta = landed, near-black teal = ext; and
   (221,119) → yellow-green = landed, pale teal = ext. Screen coords assume our canvas
   scale — judge the CHROMA FAMILY at the matching wall texel, not the exact pixel.
2. **"PSO EP" menu text**: stem px ≈(71,335) cream = landed, flat gray = ext;
   O AA px ≈(95,332) RED anywhere in the text = landed-only; all-gray + black = ext-only.
3. **Hole cells** (C2/C4/C7 rows 2–3): where ext predicts transparency, does the
   console show background bleeding through (ext) or solid black/blue (landed)?
4. **V-floor vs V-bitrep is NOT adjudicable from footage** — only delta is α 218↔219
   (sub-1, impact §5-Q1). Both ext rows convict landed polarity identically; XC is the
   a3-fix pinned variant if ext wins.
5. Ambiguous ⇒ no seat; this doc shelves, landed keeps the gate (a3-fix §7 stop-2).

## 4. Determinism + grounding receipts (this turn)

- Renders (2 runs, `cmp` byte-identical): run1 3890 B fnv1a64 `3C21B337887691F2`;
  run2 (`a3_discriminators.png`) 3890 B fnv1a64 `3C21B337887691F2` — MATCH.
- Stand-in goldens: `sinbd.gvr` 0x10010 fnv `580CC3F5451A3EDC` ✓ · `hyouji_a.gvp` 0x210
  fnv `7818A36ACF96C1EB` ✓ · font 48 B fnv `BD4DD1C8E5D4569E` ✓ (all == rc-retype §1).
- Mirror validation (witness §4 reproduced on real bytes, all 256 entries): bank fnv
  landed `5430FC251C0E5F40` / V-floor `C9EA0308B3E522F4` / V-bitrep `40A37C89BD9DC619` ✓.
- Entry asserts: bank[0/1/2/3/255] = `0xFFFF/0x0078/0x6011/0xCEF7/0x8000` ✓; font
  [0/1/2/3/15] = `0xFFFF/0x0000/0x5000/0x7BBB/0x8000` ✓; ti8x4 texel (82,2)→idx2,
  (29,7)→idx3 on real `sinbd` payload ✓.
- Readback QA: `load_png_rgb` (footage_scan grammar) — 30/30 block centers equal the
  table-composited values ✓; vision QA confirmed grid legibility.
- Generator lives OUTSIDE repo (scratch `a3_pair_gen.py`); re-run any time, same bytes.

Discipline: zero builds/tests/launches; stdlib python on untouched `local_assets` bytes,
path-class names only, bytes never committed, disc paths never printed; no repo write
except this doc; no build/ touch; submodule object-level @`8369a016f` (mid-v5 pin); no
-A, no amend, no push, no kanban; own-path add exactly this file.
*Claims==stat: docs/p3-a3-pair-1.md*
