# P2-SEQ8FIX — SEQ8 render-fix build lane: comb-pin replaced, 78% claim refuted (card t_seq8fix)

Lane SEQ8 build seat, 2026-11-28. DECOMP READ-ONLY @6b38b53837 untouched;
local_assets read-only (path-class only); disc never touched; python stdlib
only (no PIL); 2 build events; never pushed; claims==stat below.

## 1 — Direct measurement (scratch `seq8fix/{probe,laws,legs,scan,refpanel}.py`)

Artifact `/tmp/cla/seq_sega_composite.png`, sha256 `03993efc214d8881...`,
18419 B — byte-identical to SEQ8's own anchor. Independent stdlib PNG decode
(zlib + all 5 filters) + full CMPR/TI8x8 law port of `gx_logo_clut.h`
(BE u16 endpoints, RGB565, c0>c1 /3-interp, GC idx3 opaque black, tile
32B*(tx/8 + w/8*ty/8), sub-blocks rm bx+2by, texel (x,y) = bits 2x of
byte 4+y): **0 mismatches / 307200 px, whole frame**. SEQ8's window
x188..255 y199..254: comb 0/544, non-comb 0/3264 — the §3 claim
"2444/3136 (78%) non-comb mismatch" does not exist in the file §4 pins.

Witness autopsy: `(247,0,255)` and `(155,156,87)` occur ZERO times in the
composite (520 distinct colors, top8 = white field + (8,28,123)-family +
documented /3 blends). Both occur exactly 4x each in
`/tmp/cla/comb_side_by_side.png` (720x540 lane montage, 18:31) as ONE
2x4-lossy mosquito blob at x=168..169, y=138..141 inside a white field.
SEQ8 §3 sampled its "corruption witnesses" from the montage, at coordinates
mismapped onto our frame ((224,224) actually = (246,255,255), the legitimate
(W+2B)/3 comb blend already in SEQ7 §1's value list). §1's own OURS numbers
also do not reproduce ((255,255,255) 699 vs actual 572; (8,28,123) 271 vs
actual 630; row-216 solidity 19/68 vs actual blue-class 58/68, exact-blue
53/68). §2a re-verified TRUE: block@27520 = `ff ff 09 50 55 55 00 00`,
bars baked — comb era-true, kept.

## 2 — Verdict (task item 1)

**No law bug exists between `gxh_cmpr_expand_ti8x8` and the seq_raster/s1_rgb
staging.** Compositing (gx_logo_driver.cpp L9-C2 scatter loop, now :1124-1160)
and s1_rgb staging (:1271-1277) are byte-exact against the independent
decode: seq_raster == expand == PNG == python, all ±0. The real defect that
DID live there: the SEQ7 L9-S2 comb-pin was **circular** — ref_s2 built via
the same `gxh_cmpr_expand_ti8x8` (:1287 old) and the ±0 leg gated only
`l9_comb_row(y)` rows — a gate that cannot fail on any law bug (AGENTS §1
decoration). SEQ8 §3's fix prescription ("gate must compare every glyph-band
row to the reference decode") thus has no in-product target; the
owner-anchored-gate half of its instruction is what ships below. Remaining
real deltas vs owner ref = §1's (ii) 2 hard pale rows (BAKED artwork,
constraint says keep) and (iii) zero-AA jaggies (disclosed SEQ-3 deviation).

## 3 — L9-S2 replacement (task item 2)

Comb-pin ±0 and pale-MIN-120 legs DELETED (`l9_comb_stats`, `l9_pale_px`,
`L9S2_PALE_*`). `l9_comb_row` KEPT (L9-S3 uses it). New owner-reference-
anchored smoothness gate over x=188..451, y=199..275, thresholds re-derived
same-turn from docs/p2-seq8-1.md §1 owner ref/footage feature tables, never
from our pixels:
- LEG A oscillation <= 2 pale (min200-frac>=0.40) rows that are not
  white-core (pure-white-frac >= 0.50) per cycle window yc±6, yc=210+13k:
  ours 2/2/2/1/2 (ref analogue: y222,227 AA only).
- LEG B inline presence: max per-cycle pale-core frac >= 0.40 — DOC LITERAL
  0.55 is ref-scale (2.77x): era-true NATIVE pure-white max = 144/264 =
  0.545 (row 210), and doc §1's own OURS census fails 0.55 at k2 (144/264);
  0.40 = below min band frac 0.439 (k3 row 250) with 0.13 separation to the
  max non-band frac 0.269. Disclosed re-derivation, not force-fit.
- LEG C inter-band solidity >= 0.90 blue-class of the REFERENCE-blue columns
  on every band row (judged by reference so a smear cannot reclassify
  itself out of the leg): ours 1.00.
- White-core witness CHECK: max pure-white frac >= 0.50 (ours 0.545).
PLANTED CANARY (old bug class = pale fill of clean inter-band rows): forked
child forces the 11 non-inline rows of cycle k=1 to (246,255,255); SAME
instruments: osc=13 (A trips), solidity=0.00 (C trips) -> child exit 9.
**Canary shown TRIPPING before the green legs passed** (first run's green
leg FAILED loudly on a white_px mask tautology — the instrument caught the
lane's own bug, disclosed).

## 4 — Re-anchors (task item 3)

composite sha 03993efc214d8881440a26d11213538b802091101d0d3b1f89f1b145d2aab658
UNCHANGED (gate-only edit; SEQ8 §4's "bytes change" prediction MOOT).
capture 8d946d65..., canvas 6271fe58... unchanged. L9-C2 screen fnv
0xC341FA1EAB5965D4, readback/canvas pair 0x9A2308AB72EEC0E1, L8-P3 fnvs
0x3C8B9A9DAF0B5757 / 0x93806A8DC2506C86, L8-P4 0.1058/0.1738 — ALL UNCHANGED
(expand path untouched — checked, not forced). L9-S3 delta leg 100.4 <= 140
UNCHANGED, now anchored by a non-circular gate. Living docs citing these
numbers: docs/p2-seq-1.md:303 (03993efc, screen/canvas fnvs) — still exact,
no edit required. Receipt docs p2-seq7-1.md / p2-seq8-1.md: errata-appended
this commit (never in-place).

## 5 — Gates (task item 4)

`make -f host/gx/dl/gx_dl.mk logo` (2 build events: candidate + white_px
mask fix). Exit regime GX_FRAMES_EXIT=1 full combo: **rc=0, 37 PASS / 0 FAIL**
(leg count unchanged: 2 CHECKs replaced 2 CHECKs). `bash host/bringup/run.sh`
rc=0 BRINGUP GREEN. `bash host/gx/run_window.sh` rc=0 GX WINDOW GREEN +
AV-1 GREEN. Fresh `/tmp/cla/seq_sega_composite.png`, `_capture.png`,
`_canvas.png` regenerated this run for owner eyeball (bytes identical to
pre-lane — the point of the re-verification).

Submodule READ-ONLY detached @6b38b53837 (zero era reads needed); disc paths
never printed; local_assets path-class only, bytes never committed; own-path
add only, no -A, no amend, never pushed; board untouched (card t_seq8fix).
Claims==stat: exactly 4 files — host/gx/dl/gx_logo_driver.cpp (edit),
docs/p2-seq8fix-1.md (new), docs/p2-seq7-1.md (errata append),
docs/p2-seq8-1.md (errata append).

## ERRATA (t_decodfix build seat, 2026-11-29 — append-only)

CMPR row-byte bit-order defect FIXED in host/gx/dl/gx_logo_clut.h (LSB-first ->
MSB-first texel columns, dolphin TextureDecoder_Common.cpp law; docs/p2-seq9-datum-1.md
§6). Every DECODE-product pin in this file regenerates; new values per
docs/p2-seq9-datum-1.md §7 (composite c5dbc75d.../18011 B, capture d5ede9bb.../29799 B,
canvas 0da56e92.../12082 B, screen fnv 0x40CAE59E0D47FF9C, canvas pair 0xFC6DDD859FC8C462,
L8-P3 0x9361A12592C3EAFF/0x519212BF0EC01446, L8-P4 0.0804/0.1599, S1 zf/gf 0.046/0.398).
Supply-side raw goldens (sinbd/hyouji_a fnvs, slice fnvs) UNMOVED — re-hashed same-turn.
