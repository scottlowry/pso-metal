# P2-SEQ7 intake — white-hairline forensics on the owner-rejected artifact (zero-build)

Lane SEQ7 diagnostic intake, 2026-11-28. pso-metal @008f1ea tip; artifact
producer = SEQ6 @40db306 (L9-S1 leg) running at tip d45497e. DECOMP pin
6b38b53837 untouched (no era reads needed beyond SEQ6 doc cites). ZERO builds,
ZERO launches, ZERO code changes; python + reads only. Owner footage paths
never printed; only repo-cited footage statistics (0.000 / 0.390) referenced.

## 1 — Pixel forensics (stdlib+PIL over the two PNGs + independent GVM decode)

Owner artifact `/tmp/cla/seq_sega_composite.png` (640×480, 18419 B):
wordmark bbox x=188..451 y=199..275 ("Presented by" line y=176..198),
stroke blue = (8,28,123), field = (255,255,255) 94.4% (L9-U1 holds).

The hairlines are **horizontal, 2-row pairs, period exactly 13**:
comb rows y = 210/211, 223/224, 236/237, 249/250, 262/263, (+275 bottom edge)
= 210 + 13k, k=0..5. Pale-pixel counts per row across x=188..451: 186–190
on comb rows vs 60–80 baseline; they slice every glyph of S-E-G-A and the ®.
Comb pixel values are exactly the CMPR opaque-mode interpolations of
white(30,63,31)/(31,63,31)↔blue(1,7,15): (2W+B)/3 = (166,180,211) and
(W+2B)/3-style (230,246,255)/(246,255,255) — 565-exact, not float AA.
**No seam lies ON a tile boundary**: x=255|256, x=384, y=255|256 probed
continuous (e.g. row 230 crosses x=256 with zero discontinuity; comb rows
249/250 and 262/263 straddle y=256 with no phase change). Comb rows mod 8 =
{2,7,4,1,6} — deliberately NOT block-aligned (see §3).
OUTSIDE the mark: zero intermediate-brightness pixels — comb rows in the
field are pure (255,255,255); the comb is confined to the glyph silhouette,
invisible on white.

Vertical direction (the L9-S1 axis): strict-white vertical seams are absent
(single 4-px stub x=203 y=224..227; x=232/236/240, 255/259, 319/323, 392..401
"pale runs" are stroke-edge AA and letter gaps, all matching raw texels).
No 4px-grid vertical seams survive SEQ6.

## 2 — Instrument vs presented

Canvas instrument `/tmp/cla/seq_sega_composite_canvas.png` (12487 B, L9-G1):
5676/307200 cells differ from ours, ALL inside the mark — that IS the
disclosed SEQ-3 decimation deviation (256² canvas at margin-safe cell px,
dup 2.5×/1.875× upscaled), not a resolution contradiction. **The comb is
PRESENT IN BOTH** (canvas pale counts 183/163/144/127/175 on the same rows,
±1 row shift from decimation phase). Loud statement: L9-G1 "±0" measured
canvas-upload ↔ GPU-readback equality (65536/65536) — that claim stands
untouched; what SEQ6's prose got wrong is the *narrative* that killing
present-stage duplication killed the visible hairlines. The owner-visible
lines never came from present at all.

## 3 — Producer source (SEQ6 era, git show 40db306)

Owner artifact path: driver L9-S1 builds `s1_rgb` byte-staged RGB from the
L9-C2 CPU composite `seq_raster` and dumps via `gxh_dl_dump_png_rgb`
(NSBitmapImageRep CPU seam) — **no GPU, no sampler, no screencapture** in
this file (gx_logo_driver.cpp:1217). L9-G1's PNG goes through
`gxh_dl_dump_png` on the GPU canvas (line 1170). Mosaic law: 8 tiles,
integer vertices, uv (0,0)-(1,1), -150 depth cancels (SEQ6 suspect A);
ladder8/ladder9 generators carry no logo mosaic (font/walk only) — seam
coords grep hits only in the L9-S1 comment block.
**Decisive cross-check**: python re-implementation of the CMPR TI8 decode
from `logo_e.gvm` slice payloads (e01..e04, GVRT offsets from
logo_e.slices.json) reproduces ours **0 mismatches / 19712 mark pixels**,
comb included, and the comb exists in the raw texel rows at identical
coordinates. Hardware replication expansion vs the landed `*255/31` law
differs on 1411/65536 e01 pixels by ≤2 — comb present under BOTH laws.
Phase argument: any decode/block-order/halfword law bug produces lines at
block period (4/8) with FIXED mod-8 phase; the observed comb slides through
mod-8 {2,7,4,1,6} → impossible as decode artifact. It is **authored artwork
content**: the striped (gloss-combed) SEGA wordmark baked into logo_e.

## 4 — Candidate enumeration + discriminating measurements

| # | Candidate | Measurement | Verdict |
|---|---|---|---|
| 1 | Half-texel span inset at NN sampling, quad edges | artifact = CPU dump, pixel-exact vs independent texel decode (0/19712); no sampler in path | REFUTED |
| 2 | Viewport 640 vs 512 mosaic centering rounding | rows/cols at x=255|256, x=384, y=255|256 continuous | REFUTED |
| 3 | Dump-hook ppm/png stride off-by-one | comb rows land exactly at raw-decode rows; a stride slip misaligns ALL geometry | REFUTED |
| 4 | Alpha-blend edge with background | RGB565 law ⇒ alpha 255 by law; host has no GPU blend; field 94.4% white | REFUTED |
| 5 | Decode law rounding (replicate vs ×255/31) | ≤2 LSB on 2.2% of texels, comb identical under both | REFUTED for visibility |
| 6 | BE-word/index reading (SEQ5 suspect C, re-scored) | comb mod-8 phase slides {2,7,4,1,6}; block-period artifact impossible | REFUTED |
| 7 | Texel content: striped wordmark artwork in e01..e04 | present in raw GVM bytes; 565-exact /3 interpolations; confined to glyph silhouette; survives canvas AND field-average models | **CONFIRMED** |

Why the era footage shows no hairlines while containing identical texels:
NTSC boot output is 480i analog; the owner capture chain's bandwidth/
deinterlace softness turns 2-row pale-on-blue combs into gloss. Digital
PNG renders them at full contrast. Supporting receipts: footage grid-frac
0.390 ≈ ours 0.376 (same ink-edge energy structure), and ours under ±1
noise collapses to footage zero-frac EXACTLY (see §5).

## 5 — Gate audit: why L9-S1 passed, and what 0.000 actually means

L9-S1 zero-frac measures COLUMN flatness (horizontal edge energy per ink
column, glyph-row-restricted). A horizontal comb adds no horizontal edge
energy → **the metric is blind to this defect class by axis**. Verified by
python port: ours 0.0491/0.3763, canvas-dup 0.5993/0.7942 — reproduces the
SEQ6 receipts exactly.
"era zero-frac = 0.000" is NOT a seamlessness datum: on any bit-exact
digital render, solid-stroke interior columns have E[x]==0 (ours 4.9%),
while analog video noise makes exact-zero impossible (footage 0.000).
Measured proof: ours + uniform ±1 noise → zero-frac 0.000. The ≤0.10 band
was not "too loose" for its own axis; the axis was the wrong one, and the
0.000 target is unreachable by ANY faithful artifact — tightening it fails
era truth.

## 6 — Conclusion + SEQ7 build-lane instructions

Single most-probable cause: **the hairlines are genuine texel content of
logo_e sega_logo_e01..e04 (striped wordmark artwork), correctly presented
bit-exactly by the SEQ6 native path; the owner rejected a faithful render
because the era footage only shows the comb as gloss.** The present/raster
path, dump seam, tile table, and CMPR law are all exonerated with
measurements above.

Build-lane changes (SEQ7), NO raster/geometry/decode changes:
1. L9-S1 keep as-is (canary still rejects canvas-dup at 0.599): pass
   zero-frac ≤ 0.10, grid-frac [0.24, 0.54]; restate the footage row as
   "0.000 = noise-floor value, not flatness-free".
2. New L9-S2 COMB-PIN leg (asserts era truth, catches any future drift):
   the artifact's comb-row set inside x=188..451 must equal the raw-decode
   rows {y : (y−210) mod 13 ∈ {0,1}} ∩ [199,275], pixel ±0 vs L9-C2
   reference (i.e. fold §3's python check into the gate); PASS requires
   mismatch == 0 AND pale-count ≥ 120 on every listed row (canvas canary:
   ±1 row shift trips).
3. New owner-review artifact: `seq_sega_composite_capture.png` = 2-row box
   average + deterministic ±1 noise of the native frame (footage model);
   assert comb rows on it measure pale-vs-blue delta ≤ 140 (measured 206 vs
   8 → Δ 126) and zero-frac after model == 0.000 exactly. Present this —
   not the raw digital frame — for human eyeball verdicts.
4. Corrected gate numbers for this defect class: era zero-frac target
   REPLACED by noise-collapse equality (artifact±1noise flat-frac ==
   footage flat-frac, both 0.000); comb contrast leg: raw digital frame is
   era-true BY CONSTRUCTION via L9-C2 ±0 + L9-S2 pin — the only admissible
   "seam" pixels are those the texels dictate. No band tightening on the
   column axis.
Files this lane wrote: docs/p2-seq7-1.md ONLY. Claims==stat: exactly this
one file; zero builds; zero launches; submodule READ-ONLY @6b38b53837;
footage paths never printed; local_assets read-only (gvm/slices.json bytes,
never committed); never pushed; board untouched.

## ERRATA (P2-SEQ8FIX, card t_seq8fix, 2026-11-28 — append-only)

§6 item 2 (L9-S2 comb-pin) SUPERSEDED — landed then REPLACED by the
owner-reference-anchored smoothness gate (oscillation<=2/cycle, inline
pale-core frac>=0.40 native-res re-derivation of the doc's ref-scale 0.55,
inter-band solidity>=0.90 of reference-blue columns; planted-stripe canary
exit 9). The pin's ±0 leg was CIRCULAR (reference built through the same
gxh_cmpr_expand_ti8x8) and gated only comb rows. §4 row 7 "CONFIRMED" and
the 0/19712 cross-check STAND (re-verified 0/307200 whole-frame this lane —
independent stdlib decode); §3 comb-as-artwork stands. docs/p2-seq8fix-1.md
is the authority for the gate and for the refutation of p2-seq8-1.md §3's
78%-corruption claim (montage mosquito noise, not artifact pixels).
