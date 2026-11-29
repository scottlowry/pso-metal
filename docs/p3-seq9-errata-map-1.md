# P3-SEQ9-ERRATA-MAP-1 — decode-side comb errata map (card t_seq9errata, zero-build)

Lane audit, 2026-11-29. HEAD 6b60620 (re-read same-turn). Authority: docs/p2-seq9-datum-1.md —
owner LIVE-REJECTED the render; comb (2-row pairs, period 13) is **decode-side** (present in
raw slice decode under repo law ep=BE, idx=u32le, tile sub-order TL,TR,BL,BR; spec order
TL,BL,TR,BR collapses the pair-doubling; owner reference shows NO 13-periodic structure —
clusters 34/35/106 px, contour pinstripes). Every claim/gate/threshold/receipt/comment that
asserts comb-is-era-truth is enumerated with disposition: DELETE / INVERT / RE-ANCHOR /
SURVIVES. Completeness beats brevity — a missed era-truth claim surviving into the fixed
render is the failure mode. Consumed by SEQ9's receipt-errata pass (t_seq9fix).

Note on law status: the datum names the sub-order swap "leading suspect, not verdict" — RE-ANCHOR
means "re-derive from owner reference / post-fix artifacts", not "the spec order is confirmed".

## 1 — host/gx/dl/gx_logo_driver.cpp + gx_logo_clut.h (gate legs, printf texts, law comments)

| # | location | claim | disposition | reason |
|---|---|---|---|---|
| 1 | cpp:483-492 | L9-S2 header: gate owner-anchored, "era-true native bands" (489-490) | INVERT | "era-true native" bands are the decode bug's own rows; ref has no 13-cycle |
| 2 | cpp:493-502 | L9S2_OSC_MAX=2 per 13-cycle, INLINE_MIN=0.40, WCORE comment "era-true max 144/264 = 0.545" | INVERT | thresholds admit ~2 pale rows/cycle = pin the bug (datum §3: SEQ8 tolerances pin the bug) |
| 3 | cpp:503 | `l9_comb_row`: y>=210 && (y-210)%13<=1 as fixed comb law | DELETE | hardcodes the decode-side bug's period/phase into the gate |
| 4 | cpp:517-529 | `l9_smooth_stats` cycle windows yc=210+13k | INVERT | metric grid assumes 13-px cycle exists in era truth; it doesn't |
| 5 | cpp:1248 | L9-G1 CHECK text "owner artifact moved to the era-true native frame (L9-S1)" | RE-ANCHOR | canvas instrument claim stands; "era-true native frame" label false until decode fixed |
| 6 | cpp:1252 | L9-S1 header "era-true entry composite" | INVERT | artifact carries the decode-side comb; not era-true |
| 7 | cpp:1272-1277 | "measured generator of the owner-visible tile-grid seam glitch is the PRESENT stage"; SEQ5 hot lines on dup boundaries | RE-ANCHOR | dup attribution stands for the grid-seam class, but SEQ5 hot rows 263/275 overlap comb rows — attribution must be re-derived from the owner ref |
| 8 | cpp:1301-1303 | printf: "footage analog 0.000/0.390; 0.000 = noise-floor value, not flatness-free" | SURVIVES | column-axis noise-floor fact about analog footage; law-independent |
| 9 | cpp:1304-1307 | L9-S1 CHECK thresholds + "the tile-grid seam glitch is present-stage, not decode, not geometry" | INVERT | blanket "not decode" refuted for the comb class; receipts move post-law-fix |
| 10 | cpp:1309-1329 | L9-S2 block comment: ref "2 AA rows" per cycle, era-true native k2/k3, smear-canary spec | INVERT | ref band table (docs/p2-seq8-1.md §1) is the misread the datum refutes |
| 11 | cpp:1352-1372 | planted-stripe fork canary (11 clean rows forced pale, legs A+C trip, exit 9) | SURVIVES | anti-smear teeth test valid independent of comb; row set re-derived post-fix |
| 12 | cpp:1375 | L9-S2 receipt printf (osc/inline/solidity/white-core values) | RE-ANCHOR | leg values re-measured on fixed decode |
| 13 | cpp:1379-1380 | CHECK "thresholds re-derived same-turn from the owner ref/footage band tables, never from our decode" | INVERT | band tables were read through the bug (pitch-36 = 13×2.77 misidentification); re-derive from datum §1 census |
| 14 | cpp:1382 | white-core witness CHECK "era-true NATIVE max 144/264 = 0.545 on baked bar rows 210/211" | INVERT | "baked bar rows" = decode artifact rows; era ref has white-core clusters at other pitches |
| 15 | cpp:1385-1393 | L9-S3 comment "the comb must collapse to gloss (delta <= 140)" | DELETE | capture model exists to legitimize the bug as gloss; datum trap class 1 |
| 16 | cpp:1394-1421 | L9-S3 code: 2-row box average + ±1 noise model, comb-row scan via l9_comb_row | DELETE | models away a decode bug that era footage never contained |
| 17 | cpp:1426-1429 | L9-S3 printf + CHECK "present the capture model, not the raw frame, for eyeball verdicts" | DELETE | this directive hid the bug from owner eyeballs; owner judged the raw frame |
| 18 | cpp:1038-1039 | L8-P4 printf hardcodes "0.1058 / 0.8321" | RE-ANCHOR | e01 coherence moves if the tile sub-order law moves |
| 19 | clut.h:160 | "tile (rm = bx + 2*by, the surviving ordering probe)" | INVERT | "surviving" asserts the sub-order pick as era-truth; it is the leading suspect |
| 20 | clut.h:172-173 | "glyph structure already correct under both readings … which is why every self-consistent gate passed for days" | INVERT | the exoneration IS the circularity datum trap class 3 indicts |
| 21 | clut.h:175-176 | coherence anchors 0.1058/0.1738 "(layout-only, law-independent)" | RE-ANCHOR | layout-only = endpoint-law-invariant; NOT sub-order-invariant — a layout law change moves them |

## 2 — docs/p2-seq-1.md

| # | location | claim | disposition | reason |
|---|---|---|---|---|
| 22 | :85-92 | L9-C2 slice fnvs e01-e04 + screen fnv 0xC341FA1EAB5965D4 (runtime-self) | RE-ANCHOR | CPU composite of decoded texels — moves with decode law |
| 23 | :95-96 | L9-G1 canvas/readback pair 0x9A2308AB72EEC0E1; PNG 12487 B | RE-ANCHOR | canvas built from same expand; regenerates at SEQ9 |
| 24 | :97-123 | L9-U1 footage-anchored field+chroma gate + L9-U2/U3 endpoint canaries | SURVIVES | white field + chroma are sub-order-insensitive (index bits, endpoints unchanged) |
| 25 | :124-134 | L9-H1 grid fnv 0x0D55D6924D0E3F74, L9-F1 t=16 fnv, faded PNG | RE-ANCHOR | H1/F1 sample decoded pixels (terminal black overlay fnv itself law-invariant) |
| 26 | :164, :232 | exit suite counts 32→33 | RE-ANCHOR | leg deletions/re-derivations move counts (datum item 5: count may move — disclose) |
| 27 | :219-231 | was→now receipt census table (fnvs, 94.43% white, presented tallies) | RE-ANCHOR | decoded-CMPR receipts move again with sub-order fix |
| 28 | :268-271 | SEQ6 suspect (C): "BE-word index reading — SEPARATELY SCORED, REJECTED for landing" | INVERT | rejected on the wrong-axis metric (4px-grid seam ratio); datum reopens block/index ORDER as leading suspect |
| 29 | :277-281 | L9-S1 receipts "native artifact 0.049/0.376 PASS; canvas-dup canary 0.598/1.000 REJECTED" | RE-ANCHOR | native numbers re-measured on fixed decode |
| 30 | :289-300 | PM-DOCFIX correction (run_window covers FIXTURE+AV-1 only; genuine via env exports) | SURVIVES | procedural reproduction fact, law-independent |
| 31 | :302-307 | receipts: 03993efc214d8881 / 18419 B; "Every cmp/fnv receipt UNCHANGED (screen 0xC341FA1EAB5965D4, canvas pair 0x9A2308AB72EEC0E1…)" | RE-ANCHOR | all listed pins are decode products; SEQ9 regenerates (datum item 4) |
| 32 | :140-153 | DEVIATIONS SEQ-1/2/3 (tick, CPU blend, 256-canvas instrument) | SURVIVES | disclosed host-model deviations, unaffected by comb root cause |
| 33 | :36-62 | §1 correction + CMPRBE re-anchor (white field 94.33/94.43%, blue wordmark, R 0) | SURVIVES | endpoint-law story stands per datum (comb is sub-order, a third axis) |

## 3 — docs/p2-seq7-1.md

| # | location | claim | disposition | reason |
|---|---|---|---|---|
| 34 | :11-28 | §1 comb observation: rows 210+13k, pale counts, 565-exact /3 blend values | SURVIVES | pixel facts about our artifact; datum reproduces them exactly |
| 35 | :37-46 | §2 comb present in canvas AND native; "owner-visible lines never came from present" | SURVIVES | true — they came from decode, shared by both artifacts |
| 36 | :58-63 | §3 "decisive cross-check": python CMPR re-decode reproduces ours 0/19712, comb in raw texels | SURVIVES | byte fact datum confirms — but it is CIRCULAR evidence (same law both sides), not era-truth evidence |
| 37 | :64-67 | §3 phase argument "comb slides mod-8 → impossible as decode artifact; authored artwork content baked into logo_e" | INVERT | datum 18-variant grid refutes: sub-order TL,TR,BL,BR vs TL,BL,TR,BR produces exactly this slide |
| 38 | :78 | §4 row 6 "BE-word/index reading … REFUTED" | INVERT | same phase argument; index/block-ORDER family reopened by datum |
| 39 | :79 | §4 row 7 "striped wordmark artwork … CONFIRMED" | INVERT | artwork verdict refuted — comb is decode-side |
| 40 | :81-86 | "why era footage shows no hairlines: NTSC turns 2-row combs into gloss" | INVERT | owner ref (digital screenshot, 1054×570) shows no 13-period bands at all — nothing to gloss away |
| 41 | :90-92 | §5 L9-S1 metric blind to horizontal comb by axis | SURVIVES | metric property, law-independent |
| 42 | :95-98 | "era 0.000 = noise floor; ours+±1noise → 0.000" | SURVIVES | measurement fact about the column axis |
| 43 | :100-101 | "0.000 target unreachable by ANY faithful artifact — tightening fails era truth" | INVERT | era truth has no comb; the fix is the law, not band loosening |
| 44 | :105-110 | §6 conclusion "hairlines are genuine texel content, correctly presented bit-exactly; CMPR law exonerated" | INVERT | core SEQ7 thesis — refuted; CMPR law (sub-order) is the suspect |
| 45 | :113-115 | §6 item 1 "L9-S1 keep as-is; grid-frac [0.24, 0.54]" | RE-ANCHOR | keep the leg, re-measure receipts + bands from fixed decode + owner ref |
| 46 | :116-121 | §6 item 2 L9-S2 comb-pin "asserts era truth" | DELETE | circular ±0 pin on bug rows (already deleted by SEQ8FIX; its era-truth framing dies here) |
| 47 | :122-126 | §6 item 3 capture-model artifact for eyeball verdicts | DELETE | bug-glossing instrument (L9-S3) |
| 48 | :127-132 | §6 item 4 "raw digital frame is era-true BY CONSTRUCTION via L9-C2 ±0 + L9-S2 pin" | INVERT | construction is circular; by-construction era-truth was never admissible |
| 49 | :145-147 | SEQ8FIX errata "§4 row 7 CONFIRMED and 0/19712 cross-check STAND … §3 comb-as-artwork stands" | INVERT | the errata's STAND rulings on 7/37/44 re-inverted by datum (cross-check fact stands as circular only) |

## 4 — docs/p2-seq8-1.md

| # | location | claim | disposition | reason |
|---|---|---|---|---|
| 50 | :15-21 | §1 OURS census (699/271/141 exact-value counts) | DELETE | does not reproduce (seq8fix §1: actual 572/630/58) — pre-existing deletion |
| 51 | :23-30 | §1 OWNER REF "era truth HAS horizontal white inline band at SAME period-13 texel pitch, ~1 white core + AA" | INVERT | datum census on same ref: clusters 34/35/106 px, NO 13-periodic structure |
| 52 | :34-37 | §1 defect (ii) "2 hard pale rows instead of 1 white + AA" | INVERT | "1 white per cycle" baseline is itself the misread ref |
| 53 | :46-48 | §2a raw bytes block@27520 = ffff 0950 55 55 00 00, c0=white | SURVIVES | byte-level fact, re-verified by seq8fix; decode-law neutral |
| 54 | :49-53 | §2a "bar set slides mod-4 → NO intra-tile/intra-block permutation can generate; REFUTED as stripe source — white bars genuine texel artwork, matching ref's inline bands" | INVERT | datum's exact counterexample: sub-order permutation generates the pairs |
| 55 | :54-59 | §2b "period-13 duplication scaling impossible; ref 2.77× reproduces pitch 36=13·2.77" | INVERT | pitch-36 read matched ref's 34/35 px cluster spacing, not a 13-cycle |
| 56 | :60-62 | §2c bit-plane reading REFUTED | SURVIVES | orthogonal format fact |
| 57 | :66-81 | §3 verdict "artifact not faithful render of decode; 78% non-comb corruption; root cause between expand and seq_raster" | DELETE | refuted by seq8fix (montage mosquito witnesses); its refutation stands under datum too |
| 58 | :83-88 | gate LEG A oscillation <=2 pale rows/13-cycle (ref y222,227) | INVERT | ~2 pale rows/cycle tolerance pins the bug |
| 59 | :89-90 | gate LEG B inline >=1 white-core row per period 13±1 (ref 0.71 at y225) | INVERT | asserts an era inline band at the bug's pitch |
| 60 | :91-92 | gate LEG C inter-band solidity >=0.90 of reference-blue columns | RE-ANCHOR | anti-smear axis valid; column set re-derived from datum ref census |
| 61 | :93-94 | planted-stripe canary (inter-band row forced (246,255,255) trips A/C) | SURVIVES | teeth test for the smear class |
| 62 | :98-99 | §4 "composite PNG sha 03993efc + 18419 B (bytes change)" | RE-ANCHOR | bytes DO change at SEQ9 (seq8fix's "moot" ruling now reversed by datum) |
| 63 | :99-100 | §4 "L9-S3 capture-model artifact + 100.4<=140 delta (legitimized only after fix)" | DELETE | legitimation target gone — capture model dies with the comb-as-artwork thesis |
| 64 | :100-102 | §4 "L9-C2 screen fnv + per-slice texel fnvs, L8-P3 readback fnvs 0x3C8B9A9DAF0B5757/0x93806A8DC2506C86 and L8-P4 0.1058/0.1738 IF the expand fix lands" | RE-ANCHOR | expand fix IS landing; every listed pin moves |
| 65 | :102-103 | §4 parenthetical "(decode law itself stands — bars are artwork)" | INVERT | the inverse of the datum conclusion |
| 66 | :112-116 | SEQ8FIX errata: 0/307200 whole-frame reproduction, witnesses only in comb_side_by_side.png | SURVIVES | artifact==own-decode stands (as circularity, datum trap class 2 confirmed) |
| 67 | :117-118 | errata "§2 + §1 OWNER-REF tables + the §3 gate-replacement prescription STAND and LANDED" | INVERT | ref tables + gate prescription were read through the bug; datum live-rejects |
| 68 | :119-120 | errata "native era-true max 0.545, gate uses 0.40 inline / 0.50 white-core witness" | INVERT | "era-true max" measured on bug rows |
| 69 | :121-123 | errata §4 outcome "NO receipts moved — composite sha, canvas/capture, L9-C2/L8-P3/L8-P4 fnvs all byte-identical (expand path untouched)" | RE-ANCHOR | expand path now changes; every listed pin re-pins |

## 5 — docs/p2-seq8fix-1.md

| # | location | claim | disposition | reason |
|---|---|---|---|---|
| 70 | :9-16 | artifact 03993efc reproduces stdlib CMPR port 0/307200 whole frame | SURVIVES | byte fact; the port IS the suspect law (circular, datum trap class 3) |
| 71 | :18-26 | witness autopsy: (247,0,255)/(155,156,87) only in the lossy montage | SURVIVES | datum trap class 2 confirms |
| 72 | :28-29 | "§2a re-verified TRUE: block@27520 … bars baked — comb era-true, kept" | INVERT | bytes true, reading false: pair-doubling vanishes under spec order; "kept" must die |
| 73 | :33-39 | §2 no law bug BETWEEN expand and seq_raster; comb-pin circularity diagnosis | SURVIVES | datum agrees (bug is INSIDE expand's law; pin was circular) |
| 74 | :43-44 | "(ii) 2 hard pale rows (BAKED artwork, constraint says keep)" | INVERT | constraint refuted by datum |
| 75 | :48-49 | "l9_comb_row KEPT (L9-S3 uses it)" | DELETE | bug-period predicate kept only to feed the deleted capture model |
| 76 | :53-56 | LEG A osc<=2 pale rows/cycle window yc±6, ours 2/2/2/1/2 | INVERT | passing values measured on bug rows; ref analogue y222,227 misread |
| 77 | :57-60 | LEG B inline >=0.40, "era-true NATIVE pure-white max = 0.545 (row 210)" | INVERT | asserts white core per cycle at bug rows |
| 78 | :61-63 | LEG C solidity >=0.90 of reference-blue columns, ours 1.00 | RE-ANCHOR | smear-leg valid; ref column set re-derived |
| 79 | :64 | white-core witness >=0.50 (ours 0.545) | INVERT | witnesses the bug's white bars as era-truth |
| 80 | :65-70 | planted-stripe canary exit-9 teeth proof | SURVIVES | instrument remains admissible for the smear class |
| 81 | :74-83 | §4 "composite sha 03993efc… UNCHANGED … capture 8d946d65, canvas 6271fe58 … L9-C2/L8-P3/L8-P4 ALL UNCHANGED … docs/p2-seq-1.md:303 still exact, no edit required" | RE-ANCHOR | every pin regenerates at SEQ9; the "no edit required" ruling is void |
| 82 | :87-93 | §5 gates 37 PASS/0 FAIL rc=0 green at the rejected render | RE-ANCHOR | counts+receipts move; green-on-bug disclosed per datum item 5 |

## 6 — README.md + docs/STATUS.md status lines

| # | location | claim | disposition | reason |
|---|---|---|---|---|
| 83 | README.md:15 | "SEGA-logo tile-grid seam glitch killed at the present stage (era-true native entry composite + footage-calibrated L9-S1 gate) — owner-eyeball acceptance pending" | RE-ANCHOR | era-true label false; acceptance not pending — REJECTED (datum §3) |
| 84 | README.md:70 | logo row: "post-fix gate presents R 0 / B 3177 on a 94.43% white field … exit suite 32/32→33/33; every decoded-CMPR receipt re-anchored" | RE-ANCHOR | endpoint story stands; decoded-CMPR numbers move again; counts stale (34 then 37) |
| 85 | README.md:72 | suites row "frames+exit 34/34 (+L9-S1 seam gate)" | RE-ANCHOR | leg set changes at SEQ9; count moves (datum: 37/37 at 04fc1a1, may move again) |
| 86 | README.md:126-127 | roadmap "SEGA-logo tile-grid seam glitch killed at the present stage … owner-eyeball acceptance pending" | RE-ANCHOR | same as #83 |
| 87 | docs/STATUS.md:40 | rung-6 "genuine plate owner-verified rendering" | INVERT | owner rejected the logo render at datum date; CI8 signboard verification (#33) does not cover the CMPR logo frame |

## 7 — artifact pin family (cross-file occurrences)

| # | location | claim | disposition | reason |
|---|---|---|---|---|
| 88 | docs/p2-frames-1.md:52-57 | texel anchors "python prototype of this EXACT law reproduced oracle coherence values — sega_e01 0.1058, sega_e02 0.1738" | RE-ANCHOR | same prototype law = suspect sub-order; anchors re-measure post-fix |
| 89 | docs/p2-frames-1.md:99, 150-152 | L8-P3 readback fnvs 0x3C8B9A9DAF0B5757 / 0x93806A8DC2506C86, L8-P4 0.1058 (CMPRBE re-anchor table) | RE-ANCHOR | drawn readback = decode product; moves with law fix |
| 90 | docs/p2-oracle-1.md:89, 92 | "CMPR TI8×8, 4×DXT1 row-major sub-blocks … layout pick STANDS" | INVERT | the layout/sub-order pick is exactly the leading suspect; STANDS → SUSPECT |
| 91 | docs/p2-oracle-1.md:191-192 | re-measured coherence table 0.1058 / 0.1738 | RE-ANCHOR | layout-law products |
| 92 | docs/p3-repin-425-2.md:209, 222 | gate stop: composite sha "MUST stay byte-equal, else STOP … composite drift = pixel/era-truth regression, never re-pin" | INVERT | SEQ9 EXPECTS 03993efc-family drift (datum item 4); drift-as-era-truth regression law inverted |
| 93 | docs/p3-repin-stop2-datum.md:14 | "Composite-sha-03993efc STOP condition carries forward" | INVERT | same stop-law now points the wrong way |

## 8 — Counts (machine-checked against table rows above)

- DELETE: 10 (#3, 15, 16, 17, 46, 47, 50, 57, 63, 75)
- INVERT: 37 (#1, 2, 4, 6, 9, 10, 13, 14, 19, 20, 28, 37, 38, 39, 40, 43, 44, 48, 49, 51, 52, 54, 55, 58, 59, 65, 67, 68, 72, 74, 76, 77, 79, 87, 90, 92, 93)
- RE-ANCHOR: 27 (#5, 7, 12, 18, 21, 22, 23, 25, 26, 27, 29, 31, 45, 60, 62, 64, 69, 78, 81, 82, 83, 84, 85, 86, 88, 89, 91)
- SURVIVES: 19 (#8, 11, 24, 30, 32, 33, 34, 35, 36, 41, 42, 53, 56, 61, 66, 70, 71, 73, 80)

Total items: 93. DECOMP pin untouched; zero builds; zero launches; all locations re-read at
HEAD 6b60620 same-turn; local_assets/disc never touched; own-path add only; never pushed.
Claims==stat: exactly this file.
