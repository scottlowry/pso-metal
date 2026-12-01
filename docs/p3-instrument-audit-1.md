# P3-INSTRUMENT-AUDIT-1 — broken-Paeth reader impact audit on owner-image pixel claims (zero-build, 2026-11-30)

HEAD `a0dded4` verified same-turn; `d0c957c` confirmed ancestor (one lane move since
intake: P3-SYNTH-EPI-1, disjoint). Trigger: `docs/p3-bb-anchor-1.md` :8-10 disclosed the
shared scratch reader `footage_scan.load_png_rgb` had a BROKEN Paeth predictor
(`2*prev[x]-c` instead of `a+b-c`) — any prior owner-PNG pixel census through an old
reader lineage is suspect. This doc: enumerate, exposure-classify (filter-byte census),
re-run load-bearing ones with the FIXED reader, verdict table, re-anchor flags.
ZERO builds; stdlib python; owner image paths NEVER printed (byte-level re-reads only,
images never committed); repo reads on tracked content.

## 1. Reader-lineage inventory (grep docs/ + scratch)

Scripts carrying an INLINE COPY of the broken predictor (all ran owner images):
`footage_scan.py` (pre-fix), `seq8_probe.py:23`, `seq8_ref.py:24`, `seq8_final.py:22`,
`seq8_refascii.py`, `side_by_side2.py`. Fixed-lineage: `seq8fix/probe.py:38`
(`pp = a+b-c`), `footage_scan.py` post-fix, `bb_anchor_scan*.py` (fixed-lane).
Docs self-describing 'stdlib PNG decode': `p2-seq8-1.md:4`, `p2-seq8fix-1.md:10`,
`p2-preview-1.md:15-16` (host-dump PNGs, not owner images), `p3-a3-pair-1.md:78`,
`p3-a3-scenes-1.md:62`, `p3-bb-anchor-1.md:7-10` (post-fix, out of scope).

## 2. Filter-byte census (exposure ground truth — decode never depended on claim)

Per-row filter histograms from IDAT (all owner images + host artifacts + pair renders):

| image (class only) | dims/rows | Paeth (f=4) rows | exposure |
|---|---|---|---|
| owner boot footage (CMPRBE witness) | 1054×570 RGBA | **264/570 = 46%** | EXPOSED input — confetti on nearly half of every frame |
| owner dashboard ref (SEQ8 §1/LEG A-C) | 1054×570 RGBA | **0/570** (all Sub) | UNEXPOSED — old/new decode BYTE-IDENTICAL |
| `signboard_pair.png` / `menutext_pair.png` / `a3_discriminators.png` (host pair renders) | 512/72/248 rows | **0** (generator writes filter-0) | UNEXPOSED |
| `/tmp/cla` composite artifacts (SEQ8 OURS, SEQ7 comb rows) | 480 rows | 46-51 | EXPOSED as input — but OURS-side claims superseded by seq8fix fixed-reader re-measure |
| `seq_sega_faded.png` | 480 | 0 (all filter-0) | UNEXPOSED |

Confounder check: on the footage, confetti corrupts COARSE classes too — broken decode
returns R-dominant 22570 (recorded: 0) and strict-black 14244 px (recorded: 19). Class
tallies do NOT survive a broken reader on a Paeth-heavy PNG.

## 3. Old-vs-new re-runs (fixed reader, same-turn)

### 3a. CMPRBE conviction tally — boot footage (docs/p2-seq-1.md:54-55,:107-108,:199;
gx_logo_clut.h:76,:175; gx_logo_driver.cpp:1546; L9-U1 footage anchor)

| stat (l9_hue semantics) | OLD reader | NEW (fixed) | recorded | match |
|---|---|---|---|---|
| B-dominant (b>r+32) | 44160 | **101037** | 101037 | EXACT |
| R-dominant (r>b+32) | 22570 | **0** | 0 | EXACT |
| strict-black (all<40, a=255) | 14244 (2.371%) | **19 (0.003%)** | 0.003% | EXACT |
| white (all≥240, a=255) | 80.29% | 80.55% | — | (see next row) |
| white (all≥200; all a=255) | — | **82.89%** | 82.8% | reproduces (recorded used min≥200) |

**Self-proving:** the broken reader cannot produce 101037/0 on this file (it yields
44160/22570), so the recorded conviction numbers were computed through a correct decode
despite the shared reader being broken. **CMPRBE conviction stands on re-run.**
NOTE: task-context citation "98,601 B / 0 R" matches NOTHING in repo or either re-run —
repo anchor number is **101,037** (grep: zero hits for 98601/98,601); parent context
transcription drift, no doc change needed. Doctrine independent of instrument anyway:
owner visual acceptance outranks (rc-retype §8).

### 3b. SEQ8 pale-fraction on clean reference — dashboard (docs/p2-seq8-1.md §1 :23-32,
gate legs :86-94)

Decode byte-identical old-vs-new (zero Paeth rows). Re-read confirms: y221 blue core
`(26,48,137)`×14 EXACT, y222 `(85,102,170)`, y223 `(153,166,214)`, y224 `(210,216,237)`,
y225-226 white core 37/38 of 46 sampled, y227 `(230,234,244)`, y230-231 blue — §1 table
and LEG B (ref 0.71 at y225) / LEG C (ref 14/14) computations UNTOUCHED by the bug.

### 3c. SEQ8 OWNER-FOOTAGE row claim (docs/p2-seq8-1.md:31-32: "white core rows persist,
no pale oscillation") — EXPOSED lineage (seq8_probe/final broken inline reader)

Re-run same band x250..340 step2, y219-233: **NEW**: white cores ONLY y225=37, y226=38;
y219-223 solid blue (0 white/0 pale); y227=0/42 (AA) — claim holds exactly. **OLD**:
every row reads 19-24 "white" — uniform confetti, no band structure. Recorded claim
matches fixed decode only → **self-proving, CONFIRMED-STILL-TRUE**.

### 3d. SEQ6 footage seam stats 0.000/0.390 (docs/p2-seq-1.md:279-281; driver :435;
re-quoted p2-seq7-1.md:7,85; p2-seq9-datum-1.md:168; L9-S1 band 0.390±0.15)

Producing script lost; lineage unestablished. Best-effort l9_seam_profile port on
footage (NN resample 640×480): grid-frac NEW 0.373 vs OLD 0.402 — BOTH inside the
0.24-0.54 gate band; zero-frac leg already de-weighted by SEQ7 §5 ("not a seamlessness
datum"). Port doesn't reproduce recorded 0.000 under either reader → methodology differs
from SEQ6's, so this is a provenance note, not a refutation. Direction unchanged, no
gate move.

### 3e. a3-pair / a3-scenes readbacks (docs/p3-a3-pair-1.md:78; p3-a3-scenes-1.md:62-64)

Pair renders are filter-0 (generator writes `\x00`+raw), so `footage_scan.load_png_rgb`
grammar never touched Paeth on them. On-disk bytes still equal the doc receipts:
signboard 52,488 B fnv `62D708439EF7AA12` ✓, menutext 1,366 B fnv `361D510632B195A8` ✓
(p3-a3-scenes-1.md:60-61), discriminators 3,890 B = p3-a3-pair-1.md:70 ✓.

## 4. Verdict table

| claim (cite) | input | verdict | consequence |
|---|---|---|---|
| CMPRBE conviction 101037 B/0 R, 82.8% white, 0.003% black (p2-seq-1.md:54-55,:107-108,:199; clut.h:76,:175) | footage PNG, 46% Paeth | **CONFIRMED-STILL-TRUE (self-proving)** | conviction stands on re-run; broken reader CANNOT have produced it |
| SEQ8 §1 OWNER REF census + LEG A/B/C thresholds (p2-seq8-1.md:23-32,:86-94) | dashboard PNG, 0% Paeth | **UNEXPOSED** | none; gate numerics intact |
| SEQ8 footage band claim (p2-seq8-1.md:31-32) | footage, broken-reader lineage script | **CONFIRMED-STILL-TRUE (self-proving)** | claim matches fixed decode only |
| SEQ6 footage seam 0.000/0.390 (p2-seq-1.md:279-281; driver :435) | footage, script lost | **RESTATE (minor)** | provenance unestablished; band survives BOTH readers (Δ 0.03 vs ±0.15); zero-frac leg already voided by SEQ7 §5 — no re-anchor needed |
| SEQ7 comb measurements (p2-seq7-1.md) | raw texel decode + host artifact, owner images only re-quoted (:7) | **UNEXPOSED / superseded** | OURS-side re-measured by seq8fix with FIXED reader (p2-seq8-1.md errata §3) |
| a3-pair 30/30 block centers (p3-a3-pair-1.md:78) | host pair render, filter-0 | **UNEXPOSED** | receipts still byte-exact on disk |
| a3-scenes texel readbacks (p3-a3-scenes-1.md:62-64) | host pair render, filter-0 | **UNEXPOSED** | receipts still byte-exact on disk |
| R-b capture checks (p3-a3-impact-1.md:92; p3-rb-text-1.md — zero owner-pixel scans) | host artifact + owner VISUAL | **UNEXPOSED** | cream-capture corrosion (bb-anchor §4) stands on its own external-shot basis, post-fix |
| Oracle-board stats: python-board 0.2764/0.7164, byte-exact 0/196608 (p2-oracle-1.md:154,:160-162) | raw gvm decode buffers, no PNG | **UNEXPOSED** | byte-level compare, reader never involved |
| BB anchor set (p3-bb-anchor-1.md) | BB screenshot | **OUT OF SCOPE** | the fix's own lane; re-derived post-fix |

## 5. Re-anchor flags

**ZERO.** No gate, receipt, or card is anchored on a REFUTED number: every footage-PNG
anchor reproduces exactly on the fixed reader, every dashboard/receipt input was
Paeth-free, and the one provenance-unknown stat (SEQ6 seam band) holds under both
readers. No re-anchor cards required; loud flag not triggered.

Residual hygiene (no action taken): the broken inline copies still sit in
`seq8_probe/ref/final/refascii/side_by_side2` scratch scripts — any FUTURE reuse of
those files for owner-image scans must be routed through fixed `load_png_rgb` first.

Discipline: zero builds/launches; stdlib python on owner image bytes (paths never
printed, images never committed); no repo write except this doc; no -A, no amend, no
push, no kanban; own-path add exactly this file.
*Claims==stat: docs/p3-instrument-audit-1.md*
