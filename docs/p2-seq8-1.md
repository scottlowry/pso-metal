# P2-SEQ8 — SEGA composite pale-comb root cause (zero-build, byte-level)

Lane SEQ8, 2026-11-28. ZERO builds/launches; python stdlib + PIL-free PNG
decode (reused `load_png_rgb`) + byte-level re-decode of
`host/bringup/local_assets/logo_e.gvm` (payload at record `off+0x10`, per
`logo_e.slices.json`; path-class local_assets only, disc never touched, bytes
never committed). DECOMP READ-ONLY @6b38b53837 (TitleBackground.cpp:18-59
quad geometry read). Artifacts: ours `/tmp/cla/seq_sega_composite.png`
(640×480, 18419 B), owner ref dashboard screenshot + owner boot footage
(both 1054×570, RGBA). All numbers same-turn, scratch scripts
`seq8_probe/decode/raw/refascii/final/artascii/transp.py` (outside repo).

## 1 — Feature extraction (numbers)

OURS (x=188..451, y=199..275), per-row (pale g,b>=100 / blue) counts:
comb rows 210/211=192/72, 223/224=173/67+166/70, 236/237=144/79+145/79,
249/250=143/71+146/72, 262/263=135/70+126/71 vs interleaved baseline
pale 173–160, blue 69–75. Exact-value census on comb rows (8 rows):
(255,255,255) 699, (8,28,123) 271, (246,255,255) 141 — pale rows carry
white + (W·2+B)/3 CMPR blends. Blue stroke core = (8,28,123) = RGB565
g6=7 correct 6-bit scale.

OWNER REF (wordmark band y195..398 x212..835; mark scale ≈ 2.77× texel —
band 36px ↔ 13 texel rows): per-row census x250..340 step2 across one
white band: y221 (26,48,137)×14 blue core, y222 (85,102,170) AA, y223
(153,166,214) AA, y224 (210,216,237) AA, y225-226 (255,255,255) white
core ×32, y227 (230,234,244) AA, y228-229 AA, y230-231 blue. ⇒ era truth
HAS a horizontal white inline band at the SAME period-13 texture pitch,
but it is ~1 texel-row white core with 4–5 rows of 1-pixel-per-step
grayscale-to-blue AA, and ALL rows between bands are SOLID blue.
OWNER FOOTAGE: same bands, analog-blurred (white core rows persist,
no pale oscillation).

⇒ Our defect vs owner truth = (i) inter-band rows NOT solid blue
(white/salt-noise smear, §3), (ii) 2 hard pale rows instead of 1 white +
AA, (iii) jagged outer edges (hard 2-px steps where ref has 3–4 px AA —
zero-AA digital path, SEQ-3 model gap).

## 2 — Hypothesis tests

(a) ROW/TI ORDER: independent re-decode of e01..e04, 6 laws (landed rm
sub-blocks+2x shift; column-major; Morton; bit-order 2(3-x); LE endpoints;
plain 4x4 raster). Comb bars survive EVERY glyph-preserving law (landed
11/17/22/25 comb-value px at y=210..251 vs baseline; cm/mz/flipbits same;
LE/raster destroy glyph → refuted as laws). Raw block bytes are decisive:
block(x=224,y=208-211)@off 27520 = `ffff 0950 55 55 00 00` → c0=white,
index rows 210/211 = idx0(white) BAKED; block 28560 (220-223) row 223 =
idx1(222,222,255); pair 223/224 STRADDLES the 4-row block boundary and
the bar set slides mod-4 {2,3,3,0,0,1,1,2} → NO intra-tile/intra-block
permutation can generate it. Comb also crosses tile row y=256 (separate
e02/e04 payloads) at fixed screen phase. REFUTED as stripe source —
the white bars are genuine logo_e texel artwork, matching ref's inline
bands in position AND pitch.
(b) GEOMETRY: L9-C2 composite is integer 1:1 texel→pixel
(gx_logo_driver.cpp:1109-1130 direct `seq_raster[sy*640+sx]` writes; no
sampler in L9-S1 path) — period-13 duplication scaling impossible; ref's
2.77× window scale independently reproduces pitch 36=13·2.77. REFUTED
for comb; HOLDS for jaggedness only (host has zero AA, era output is
analog/AA-scaled).
(c) BIT-PLANE: CMPR/DXT1 carries interleaved 2-bit indices in
row-indexed bytes, not planar bitplanes; no plane-assembly reading
converts bars to inline (bars are endpoint-level idx0/1, §2a). REFUTED.

## 3 — VERDICT

Single law bug is NOT the decode: **the landed artifact is not a faithful
render of the landed decode.** Re-measured ours-vs-clean-python-decode over
the mark (x188..255, y199..254): comb rows match ±0 (row 210: 0/68
mismatch) but NON-comb glyph rows mismatch 2444/3136 (78%) — inter-band
rows are white-filled + dark salt noise (`(247,0,255)`, `(155,156,87)` at
(224,224/225) — values NO CMPR law emits from these bytes) where the texels
say solid (8,28,123). SEQ7's "0/19712" is refuted by direct count: its
comparison was circular/self-matching (and L9-S2's ±0 leg checks ONLY
`l9_comb_row(y)` rows, gx_logo_driver.cpp:505-517 — the 78% corruption sits
entirely in the unchecked rows). Root cause lives between `gxh_cmpr_expand_
ti8x8` output and `seq_raster`/s1_rgb staging (driver-side, build-seat
localization owed); prime suspect family is row→index-byte mapping in the
L9-C2 loop / expand `blk[4+y]` (gx_logo_clut.h:198) plus a white/salt fill
of non-comb rows. One-line fix shape (pending build-seat confirm): the
gate/pin must compare EVERY glyph-band row to the reference decode, not
comb rows only.

SEQ8 gate replacement — kill L9-S2 comb-pin (it pins the owner-rejected
frame). L9-S2 becomes OWNER-REFERENCE-ANCHORED smoothness gate, thresholds
COMPUTED from the two owner images (this §), never from our decode:
- LEG A intra-glyph pale-row oscillation: over ref-scaled mark, count of
  pale (min ch>=200 but not white-core) rows per 13-row cycle <= 2
  (ref: y222,227 only; ours: 11 corrupt rows/cycle → trips).
- LEG B inline presence: >=1 pure-white-core row ((255,255,255) fraction
  >= 0.55 across band; ref measured 32/45=0.71 at y225) per period 13±1.
- LEG C inter-band solidity: blue rows (8,28,123)-class fraction >= 0.90
  of glyph columns on non-inline rows (ref 14/14; ours row 216 19/68=0.28).
- PLANTED CANARY: force any inter-band glyph row to (246,255,255) in a
  forked child → LEG A/C must trip non-zero before the green pin.

## 4 — Receipts/anchors that move at fix time

composite PNG sha 03993efc + 18419 B (bytes change), L9-S2 comb-pin rows/
pale-MIN 120 (deleted), L9-S3 capture-model artifact + its 100.4<=140 delta
(legitimized only after fix), L9-C2 runtime-self screen fnv + per-slice
texel fnvs, L8-P3 readback fnvs 0x3C8B9A9DAF0B5757/0x93806A8DC2506C86 and
L8-P4 coherence 0.1058/0.1738 IF the expand fix lands (decode law itself
stands — bars are artwork). docs/p2-seq7-1.md §3-4 prose superseded by this
file.

Zero repo writes except this doc; submodule clean READ-ONLY; local_assets
read-only; disc paths never printed; never pushed; claims==stat: exactly
this file.

## ERRATA (P2-SEQ8FIX build lane, card t_seq8fix — append-only)

§3 REFUTED by direct measurement (docs/p2-seq8fix-1.md): the pinned artifact
(sha 03993efc, 18419 B) reproduces an independent stdlib CMPR decode with 0
mismatches / 307200 px WHOLE-FRAME — no white/salt smear exists. The witness
values (247,0,255)/(155,156,87) occur ONLY in comb_side_by_side.png as one
2x4 lossy-montage blob (x168..169, y138..141), not in any composite. §1's
OURS row census also does not reproduce. §2 + §1 OWNER-REF tables + the §3
gate-replacement prescription STAND and LANDED (L9-S2 now owner-anchored
smoothness gate + planted-stripe canary; LEG B's literal 0.55 is ref-scale —
native era-true max 0.545, gate uses 0.40 inline / 0.50 white-core witness,
re-derivation disclosed). §4 re-anchor outcome: NO receipts moved — composite
sha, canvas/capture, L9-C2/L8-P3/L8-P4 fnvs all byte-identical (gate-only;
expand path untouched).

## ERRATA (2026-11-30, instrument) — append-only, line refs = current HEAD

Root cause of the standing "does not reproduce" flags (p2-seq8fix-1 §1;
p3-seq9-errata-map-1 rows #50/#57) is now PINNED: this doc's OURS/§3 numbers
were produced through the BROKEN Paeth predictor (`2*prev[x]-c` vs `a+b-c`)
in the shared scratch PNG reader (inline copies `seq8_probe/ref/final/
refascii` — docs/p3-instrument-audit-1.md §1); the 18419 B native composite
carries 46–51 Paeth rows of 480 = EXPOSED input (audit §2). Proven-by-
reproduction on the broken reader (docs/p3-footage-reverify-1.md §5:94–97).
Old → fixed (fixed reader):

- §1 :19–20 exact-value census (8 comb rows): (255,255,255) **699 → 572**;
  (8,28,123) **271 → 630**; (246,255,255) **141 → 110** (reverify §5:95,101;
  seq8fix §1 "actual 572/630/58" now has its provenance).
- §1 :16–18 per-row comb census (192/72, 173/67+166/70, 144/79+145/79,
  143/71+146/72, 135/70+126/71) + interleaved baseline pale 173–160/blue
  69–75: broken-reader artifact per reverify §5:101; fixed per-row counts
  were NOT re-measured by either authority — treat these as untrusted
  pending a fixed-reader re-run (no invented numbers here).
- §3 :69/:74 "2444/3136 (78%) non-comb mismatch / white/salt smear":
  reproduces EXACTLY on the broken reader (reverify §5; context §3);
  already REFUTED by seq8fix (independent stdlib decode 0 mismatches /
  307200 whole-frame; witnesses = montage mosquito noise) — attribution
  note only, verdict unchanged.
- §3 LEG A :88 "ours: 11 corrupt rows/cycle → trips": ours-side violation
  numeric is broken-reader. §3 LEG C :92 "ours row 216 19/68=0.28": fixed
  **58/68** blue-class (exact-blue 53/68 per seq8fix §1) — 19/68 =
  broken-class (reverify §5:95–96).
- Owner-REF-side legs UNEXPOSED — dashboard ref PNG has **0 Paeth rows**
  (audit §2:29), byte-identical decode old-vs-new (audit §3b): §1 OWNER REF
  table, LEG A ref ≤2 (y222,227), LEG B ref 32/45=0.71, LEG C ref 14/14 —
  gate prescription STANDS (LEG B already re-pinned 0.40/0.50 owner-side by
  seq8fix). :31–32 OWNER FOOTAGE band claim CONFIRMED-STILL-TRUE
  (matches fixed decode only — self-proving, audit §3c).
- U2/U3 canary numerics (p2-seq-1 :59,106,118–121,211: 2895/351 · 2888) are
  in-gate C++ readback, PNG-reader-INDEPENDENT — no action (reverify
  §2:57–58, §5:107). Caps RDOM_CAP=16/BDOM_MIN=150 still bracket fixed truth
  (reverify §2) — no re-anchor owed.
- Artifact note: the 18419 B (03993efc-family) composite above was later
  regenerated post-decodfix (c5dbc75d… / 18011 B — p2-seq9-datum-1 §7), so
  the fixed-reader numbers here pertain to the pre-bit-order-fix artifact.

No history deleted (append-only). Zero builds; owner image bytes not read;
disc/footage paths never printed; Scott Lowry identity.
