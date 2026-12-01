# P2-SEQ9-DATUM-1 — SEGA comb root-cause probe (integrator, 2026-11-29)

Status: owner **REJECTED** the HEAD render (frames-genuine e01 frame): "just the S, and
still has the glitchy lines." Gates were green at the same HEAD (`04fc1a1`: exit regime
37/37, logo 24/24, run.sh 575, run_window rc=0 — integrator re-run same day). Per the
render-QA law, owner reject + gate pass = suspect the gate, its metric, and its evidence
chain. This doc persists the integrator's zero-build forensic probe. Consumer: card
**t_seq9fix** (SEQ9, BUILD SEAT).

## 1. Measurements (stdlib-only, no PIL, no repo decoders)

Census metric (used identically on every image below): per-row fraction of
`min(r,g,b) >= 200` across the blue-letter bbox (`b > r+40`, `70 < b < 250`, `g < b`);
flag rows at `>= 0.5`.

| image | size | letters bbox | flagged pale rows | structure |
|---|---|---|---|---|
| OWNER REFERENCE (machine-local PNG, sha256 `b7e84aa5d777237eae3bcdbd5ff86be9207d32eefedeebce3093953b70bc2c98`, working copy `/tmp/cla_audit_owner_ref.png`) | 1054×570 | 626×208 | {190-193, 224-227, 259-262, 365-367} | clusters spaced 34/35/106 px; **no 13-periodic structure** |
| OUR HEAD RENDER (`/tmp/cla_audit_ours_head.png` = preview frames-genuine dump 2026-11-29 08:01) | 640×480 | 66×54 @ (380,312) | {322,323, 335,336, 362} | 2-row pairs at **exactly 13 px period** — the compiled comb law |

Neutral vision zoom of the reference letterforms: thin **contour-following pinstripes**
(curved through S/G, horizontal through the E bars, diagonal down the A), smooth edges —
designed organic features, not repeating horizontal bands.

## 2. Raw-texel probe (fresh from-spec DXT1-law decoder, no repo code)

Input: `local_assets/logo_e.gvm`, record `sega_logo_e01` @ offset 164912, 256×256,
CMPR, 32,768 texel bytes after the 16-byte GVRT header (`47565254 0880…`). 18-variant
grid: endpoint endian {BE,LE} × index bit order {u32le, u32be, bytemsb} × 8×8-tile
sub-block order {linear, TL,BL,TR,BR, TL,TR,BL,BR}.

- **REPO LAW REPRODUCED**: `ep=BE, idx=u32le, blk=TL,TR,BL,BR` → letters bbox
  x[188,254] y[200,254]; pale rows {210:0.69, 211:0.73, 223:0.61, 224:0.63, 236:0.34,
  237:0.43, 247:0.33, 248:0.34, 249:0.42, 250:0.61}. Matches the pinned artifact
  coordinates (comb zone x0=188, rows 210/211/223/224) **exactly**. This is
  `gxh_cmpr_expand_ti8x8`'s law (host/gx/dl/gx_logo_clut.h:178-224).
- **SPEC ORDER** (YAGCD CMPR / dolphin TextureDecoder: tile sub-blocks TL,BL,TR,BR):
  bbox x[184,254]; pale rows collapse to singles {211, 224} — the pair-doubling goes
  away; but moderate-white rows spread wider (mottled profile) and 13-spaced singles
  persist.
- All other variants: strictly worse (linear block orders destroy the glyph; LE
  endpoints shift the bbox and widen pale bands).
- `sega_logo_e04` @263264 decodes to a top strip only under both key laws — the settled
  wordmark is assembled from multiple slices; assembly layout is an era-read open item.

Machine-local probe renders (never committed): `/tmp/cla_audit_e01_repo_S_x4.png`
(sha256 `bb59c61c…3ac36e`-family, see shasum log), `/tmp/cla_audit_e01_spec_S_x4.png`.

## 3. Refuted chain (documented for the errata pass)

- SEQ7 "comb is era-truth" (`97f4a70` intake, `b7d0cec` build) rested on three
  documented trap classes at once: (1) a primed footage-scan vision read, (2) a lossy
  montage derivative (`comb_side_by_side.png` — SEQ8 itself discredited its witness
  values as montage mosquito noise), (3) the L9-S2 comb-pin's circularity (same decoder
  on both sides — cannot fail on a decode-law bug).
- SEQ8 (`8e76e3e`) deleted the circular comb-pin but kept "bars baked" (block@27520)
  and authorized ~2 pale rows/cycle (LEG A/B tolerances, L9-S1 bands kept). The owner
  reference + live rejection show that tolerance pins the bug.
- Conclusion: the comb is **decode-side** (present in the raw slice decode; no draw or
  assembly step needed to explain it). The exact law delta is NOT yet proven — the
  sub-order swap is the leading suspect, not the verdict.

## 4. SEQ9 scope (card t_seq9fix, BUILD SEAT, cap 3 build events)

1. Era draw-law read at the pin (TLogo render legs: slice roles, draw scale, GX filter
   mode, settled-plate assembly) — may arrive via the parallel zero-build sheet
   `docs/p3-seq9-era-draw-1.md` (card t_seq9eradr).
2. Decode-law bisection to a law whose assembled output matches the owner reference
   structure (contour stripes yes, 13-period bands no). Fix `gxh_cmpr_expand_ti8x8`
   and every python mirror twin (cross-checked same-turn — R-b mirror-bug precedent).
3. Gates re-derived FROM the reference image (never from our pixels); comb-pin stays
   dead; L9-S1 disposition per findings.
4. Artifacts regenerate; disclosed hash moves (03993efc family expected).
5. Full gates: run.sh rc=0; exit regime (count may move — disclosed); run_window.sh.
6. Settled assembled frame rendered for owner eyeball (preview gap: today only e01 is
   presented by any subject).

Stop-condition: no law variant reproduces the reference structure → STOP + datum; never
force a gate onto a bug. Final fidelity verdict belongs to the owner's eyeball, not the
gates.

## 5. CORRECTION (2026-11-29, post-SEQ9) — decode-side premise REFUTED

Card t_seq9fix returned STOP (commit nothing; 1 build event, cap 3 honored). Outcome:

- **The comb is NOT decode-side.** 40+ decode-law variants (endpoint BE/LE × index-bit
  × sub-order rm/cm/morton/rev × tile-walks × oracle-coherence exact port) produce the
  bands under every law that keeps glyph + coherence (lane bisection; integrator
  spot-verified the load-bearing witness below, not the full sweep).
- **Integrator-verified witness**: raw e01 bytes at block@27520 =
  `ff ff 09 50 55 55 00 00` (ep0=white, idx word `55550000` = two literal white texel
  rows then two blue rows in one sub-block); field tiles encode white as
  ep0=black/ep1=white/all-idx1. The bands are authored era content — gloss/combed
  wordmark stripes baked in the GVM texel data. No decode law can remove them.
- **§1 scale-space correction**: the census measured ref band spacing in screenshot
  pixels (clusters 189-193/224-227/259-262/365-367, spacings 34.5/35/105.5/33 px —
  reproduced by integrator). At the ref's own texel scale (~2.6-2.8 px/texel per SEQ8
  §1's ratio) those spacings ≈ 13-texel rows = our comb pitch; the bbox-derived scale
  (2.15) reads them as ~16. The ref scale is UNRESOLVED here — immaterial to the
  decode question, because the bands are in the bytes regardless.
- **The two owner complaints decompose**: "just the S" = presentation gap (preview
  ends on e01 alone; the settled 4-slice plate is the real artifact, regenerated
  byte-identical this run — 03993efc family unmoved); "glitchy lines" = draw-side
  (port nearest 1:1 renders the baked bands as hard pure-white double rows with zero
  AA; era GX MAG/MIN LINEAR @ CLAMP + ~2px fractional offset renders them soft with
  AA shoulders — per docs/p3-seq9-era-draw-1.md §3).
- **Dispositions**: L9-S1 bands kept (era-true); L9-S2 comb-pin stays dead; L9-S3
  capture model (`/tmp/cla/seq_sega_composite_capture.png`) is the review-grade
  eyeball artifact. Errata re-disposition landed as 5676016 (74 rows re-disposed:
  DELETE 2 / INVERT 0 / RE-ANCHOR 25 / SURVIVES 47).
- **Open follow-ups**: draw-side spec (card t_drawgap, docs/p3-seq9-drawgap-1.md) and
  the owner's eyeball verdict — accept era-true bands as presented (capture model /
  settled plate), or green-light LINEAR-sampling work (R-d). Fidelity verdict is the
  owner's, not the gates'.

## 6. CORRECTION TO THE CORRECTION (2026-11-29, card t_decodfix, BUILD SEAT) — decode defect REAL: row-byte bit order

The §5 headline "the comb is NOT decode-side" was over-scoped. The bisection proved it
for the **band class** and refuted nothing for the **edge class**, because every metric
that adjudicated it is blind to the actual defect:

- **Defect (fixed this event)**: `gxh_cmpr_block_rgba8` read each 4x4 row byte's texel
  indices LSB-first (`(blk[4+y] >> 2x) & 3`); GameCube hardware reads MSB-first —
  texel column `sc` takes bits `(6-2*sc)..(7-2*sc)`. External, NON-CIRCULAR witness:
  dolphin-emu `TextureDecoder_Common.cpp` `TexDecoder_DecodeTexel` CMPR case —
  `int rs = 6 - (ss << 1); colorSel = (colorSel >> rs) & 3;`. The bug mirrored every
  4-texel group horizontally. Fix = that bit-order line (truth decoder + both planted
  canaries, which ride the SAME addressing legs by design — their documented
  "structure identical to the fixed law" property required it); NOTHING else in
  decode law: block placement row-major TL,TR,BL,BR (dolphin `blkOff=(blkT<<1)+blkS`
  CONFIRMS the landed order — §2's "SPEC ORDER … TL,BL,TR,BR" citation was INVERTED),
  endpoints BE RGB565, index word u32 LE — all unchanged.
- **§5 narrowed**: "the bands are authored era content — no decode law can remove
  them" **STANDS**: the witness block@27520 index rows `55 55 00 00` are
  bit-pattern-invariant under column reversal (all-0x55/all-0x00 rows mirror to
  themselves); L9-S2 band legs measured IDENTICAL pre/post (osc 2/2, inline 0.44,
  solidity 1.00, white-core 0.55). "**No decode defect**" is **REFUTED for edges**:
  §2's 18-variant grid DID include a bytemsb index reading, and §5's 40+ variant
  bisection rejected the whole class because both censuses scored BAND ROWS
  (mirror-invariant) and aggregate tallies (a within-row permutation cannot move
  them). Positional column statistics can, and they move hard: letter-region
  edge-energy (mean |Δblue| over the blue bbox, horizontally adjacent pixel pairs)
  16.107 → 8.820 at 1:1, 6.435 → 3.666 at 2.425× bilinear (owner ref = 3.66,
  drawgap §0); slice-boundary |dL|>8 rows 73 → 12; oracle coherence e01
  0.1058 → 0.0804, e02 0.1738 → 0.1599 (I4-TI canaries 0.8321/0.8332 law-independent).
- **Oracle cross-check (byte-level, the non-circular leg)**: the integrator's
  independent stdlib two-law rasters — fixed-law GPU nearest settled plate raw RGB
  plane == `/tmp/rd_law_msb.png` raw (sha256 `978cc766552868d6…`) **BYTE-EXACT**;
  pre-fix plate == `rd_law_lsb` (`b138e2a55af89ff6…`). Decoded-plate content, not PNG
  bytes; presentation (offset/filter regimes) excluded per brief.
- **L9-U1 aggregate UNMOVED** (94.33% white / 62 black / R-dom 0 / B-dom 15003)
  — proof by construction that every hue aggregate is permutation-invariant; that
  is exactly why the CMPRBE-era gate family could not see this bug.

## 7. PIN RECEIPTS (t_decodfix; all re-measured same-turn on the fixed decode, run.sh rc=0)

MOVED (old → new):

| pin | old | new |
|---|---|---|
| composite `/tmp/cla/seq_sega_composite.png` sha256 (03993efc family) | `03993efc214d8881440a26d11213538b802091101d0d3b1f89f1b145d2aab658` / 18419 B | `c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb` / 18011 B |
| capture model `/tmp/cla/seq_sega_composite_capture.png` | `8d946d65…` / 30830 B | `d5ede9bbaf5342d19979c9f83d805bff24317dd7e2f70dc959bc3e9916a043f4` / 29799 B |
| canvas `/tmp/cla/seq_sega_composite_canvas.png` | `6271fe58…` / 12487 B | `0da56e92f701cb3352a3d6736b43651512af0632f31ead06a8d1e766a6f3ff1d` / 12082 B |
| L9-C2 screen fnv (runtime-self) | `0xC341FA1EAB5965D4` | `0x40CAE59E0D47FF9C` |
| L9-G1 readback/canvas pair (runtime-self) | `0x9A2308AB72EEC0E1` | `0xFC6DDD859FC8C462` |
| L8-P3 readback fnvs (posture: no compiled-in expected hash) | `0x3C8B9A9DAF0B5757` / `0x93806A8DC2506C86` | `0x9361A12592C3EAFF` / `0x519212BF0EC01446` |
| L8-P4 coherence e01 / e02 (python port of driver metric) | 0.1058 / 0.1738 | 0.0804 / 0.1599 |
| L9-S1 zf / gf | 0.049 / 0.376 | 0.046 / 0.398 (gf now ≈ footage analog 0.390) |
| L9-F1 t=16 fnv (t=32 `0x1228EAD37DDA2325` UNMOVED — terminal black) | `0xDEAA6EF337B65A8A` | `0x652A191B8E00D2A7` |

UNMOVED (verified by re-hash / green legs same-turn, NOT by narrative): supply-side
raw-file goldens `sinbd.gvr` fnv `580CC3F5451A3EDC` (sha1 `874ec337…`) and
`hyouji_a.gvp` fnv `7818A36ACF96C1EB` (sha1 `428b4d90…`) — the fix touches no decode
INPUT bytes; L9-H1 scene-static fnv `0x0D55D6924D0E3F74`; faded PNG 4181 B; L9-U1
decode-reference tallies (permutation-invariant, §6); L9-S2 all four legs + planted
stripe canary TRIPS; L9-S3 delta 100.4 ≤ 140 + post-model zero-frac EXACTLY 0.000;
U2 black-field canary REJECTED (0.29% white / R-dom 2857), U3 old-law canary REJECTED
(R:B 8.29) — both canaries still trip only their planted endpoint wrongness; RB/menu
legs 13/13 PASS (CI4/CI8 chrome path, zero CMPR callsites — grep-enumerated); AV-1
stand-in 10/10; fixture 13/13; run_dl rc=0; genuine 13/13; frames 24/24; frames+exit
37/37; chrome-decoded fnv `924D6BE10A84FFE4` = future R-c CI8 gate value, not CMPR.
Forward-looking recipe shas re-pinned in docs/p3-repin-425-2.md (step 5, stop #16)
and docs/p3-repin-426-1.md (step 5); living-doc citations errata-appended (tail,
append-only) in docs/p2-seq-1.md, docs/p2-seq8fix-1.md, docs/p2-oracle-1.md,
docs/p2-frames-1.md. No pin left un-re-pinnable (zero fail-loud).

## 8. Drawgap §3 band-character legs G1–G6 — re-measured on the FIXED decode (t_decodfix)

Measurement spaces stated per leg; instruments = the settled-plate pair renders
(OUTDIR /tmp/tdf_pair2, mirrors /tmp/tdf_seq9_pair_{nearest,linear,linear_deflicker}.png)
+ the frames+exit driver run (/tmp/tdf_frames_exit/driver-iter1.out).

| leg | threshold (drawgap §3, owner-ref-derived) | FIXED measurement | verdict |
|---|---|---|---|
| G1 pitch-13 presence | ≥3 flagged clusters (≥0.5 pale) inside rows 177–275 at pitch 13±1 | nearest 1:1, blue bbox x[188,445]: clusters {177-181,183-198,210-211,223-224,237,263-264}, start-gaps 6/27/**13/14**/26 — gloss RETAINED (era-true, mirror-invariant) | PASS |
| G2 band character | core ≥ med+0.30; ≥1 flank/side pale ≥ core−0.35; shoulder white ≤ 0.50×core | @2.62× ref-scale on LINEAR render: 4 clusters, cores 1.00/0.68/0.56/0.60 vs med 0.203 (ref 0.2105) — core leg 4/4; shoulder-white ratio 0.00/0.29/0.33 pass, cluster@264 0.95; flank-pale leg misses on the two single-texel-row bands (flanks peak 0.24 vs need ≥0.33) — IDENTICAL behavior pre-fix (lanes' landed render measures cores 0.66/0.55/0.58, same miss set): decode-INVARIANT, placeholder-offset artifact (Q2), R-d4 calibration scope | MEASURED — leg decode-invariant, no threshold touched |
| G3 ramp softness | ≥ 0.90 (ref 0.9305) | fixed LINEAR render, strongest-cluster ±2 window: **1.000**; landed linear also 1.000 (per-column intermediate-luma over ink rows); fixed NEAREST 1.000 in this window family (row-pair bands blend-count trivially — the R-d4 canary form needs the ±0.5-texel window, Q2) | PASS |
| G4 capture-model collapse | delta ≤ 140 AND post-model zero-frac == 0.000 | driver L9-S3: delta **100.4**, zero-frac **0.000 EXACTLY**, capture PNG d5ede9bb…/29799 B | PASS |
| G5 plate geometry | quadrants inked, boundary edge sums 0, x=512 zero-ink, e08 clip | boundary terminations at x=256 = **0**; \\|dL\\|>8 rows at x=255→256 **73 → 12** (the mirror bug's artifact class removed); field edge sum 21 (unchanged); ink@x=512 = 0; 480-clip structural (L9-C1 PASS, R-d2 viewport); crossing-ink rows (my metric, non-≥240 class) 48 → 66 — disclosed re-anchor of the 45-row SEQ6-era figure | PASS (numbers re-anchored) |
| G6 field/chroma | white ≥ 0.90, R-dom ≤ 16, B-dom ≥ 150 | fixed nearest plate: white 0.9433, R-dom **0**, B-dom **14747**; driver L9-U1 decode ref 94.33%/0/15003 | PASS |
| canaries | wrong-law must fail-loud | I4-TI 0.8321 ≥0.5 FAILS coherence ✓; U2 black-field REJECTED ✓; U3 old-law REJECTED ✓; planted stripe TRIPS A+C ✓ | PASS |

No gate threshold was invented, moved, or re-anchored by this event: every landed
CHECK passed unchanged on the fixed decode (37/37, 24/24, 13/13, 10/10, rc=0
everywhere), and G2's ref-scale misses are decode-invariant placeholder-offset
artifacts reserved to R-d4 (drawgap §6: gates ride after owner eyeball).

## ERRATA (2026-11-30, instrument) — append-only tail

SEQ8 census restamp (broken-Paeth attribution, docs/p3-footage-reverify-1.md
§5 + docs/p3-instrument-audit-1.md §1–2) landed in docs/p2-seq8-1.md §ERRATA
(2026-11-30, instrument). Machine check of this doc's SEQ8 inheritance: zero
rows restate the broken-reader census numbers (grep `699`/`271`/`141`/
`19/68`/`0.28`/`78%`/`11 corrupt` → 0 numeric hits at HEAD). Restating
inheritance rows are all ref-side/already-discredited: :53 (SEQ8 witness
values discredited — montage), :56–58 (LEG A/B tolerance authorization —
ref-side legs UNEXPOSED, 0 Paeth rows per audit §2; ours-side numerics
restamped in p2-seq8-1), :97 (SEQ8 §1 scale ratio ~2.6–2.8 px/texel —
owner-ref side). Rows already carrying their own errata from `17ef3e4`:
§6–§8 (+94 lines: correction-to-correction, pin receipts, G1–G6 re-measures;
§7 :183–185 tail-errata disclosure). No numeric edits needed or made.