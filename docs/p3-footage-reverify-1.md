# P3-FOOTAGE-REVERIFY-1 — independent fixed-reader re-verification of owner-footage pixel numbers (zero-build, 2026-11-30)

HEAD `cb2e3de` verified same-turn at write step (drift noted: lane observed
`cd069cb→2d844a9→cb2e3de` during work — instrument-audit + morning-pack landed mid-lane;
`git show` used for ALL repo cites, worktree DIRTY v6 files untouched). ZERO builds;
python stdlib only; decode = FIXED shared reader (Paeth `pp=a+b-c`, per
`docs/p3-instrument-audit-1.md` grammar; my own re-implementation, cross-checked
against the scratch fixed copy). Every number below re-measured same-turn on both
readers (fixed + broken `pp=2*prev[x]-c`) for provenance attribution. Owner images:
machine-local, sha256 prefixes only, paths never printed. Predicates = the committed
L9-U1 law verbatim (`git show HEAD:host/gx/dl/gx_logo_driver.cpp` :413-424): visible
a≠0 · white r,g,b≥240∧a=255 · strict-black r,g,b<40∧a=255 · rdom r>b+32 else-if bdom
b>r+32; caps `RDOM_CAP=16, BDOM_MIN=150` (:1565).

## 1 — CMPRBE conviction tally re-run (owner boot-frame, 1054×570 RGBA, 264/570 Paeth rows = EXPOSED input)

| quantity | committed (p2-seq-1 §5 / p2-oracle §6) | FIXED reader (this lane) | BROKEN reader | verdict |
|---|---|---|---|---|
| B-dominant (margin 32) | **101037** | **101037** | 44160 | EXACT reproduction |
| R-dominant (margin 32) | **0** | **0** | 22570 | EXACT reproduction |
| strict-black | 0.003% (19 px) | 19 px = 0.003% | 14244 = 2.371% | EXACT |
| white field | 82.8% | 497973 = **82.89%** (min≥200 class, truncated print) | 499704 = 83.18% | reproduces under min≥200 law; ≥240 law gives 80.55% (fixed) — cite the class, not just the pct |
| B-dominant (margin 40, seq9 census law b>r+40) | — (not repo-side) | **98600** / R 0 | 42075 / R 21209 | see note |

**Note on the task-context "98,601":** no repo doc carries it (instrument-audit
:55 flagged it as transcription drift, zero grep hits). This lane identifies a
law-level source: margin-40 (the p2-seq9-datum blue-letter law) measures
**98,600 B-dominant / 0 R-dominant** on the fixed decode — a ±1 rounding/glyph
of that number. Either way both margins give ZERO R-dominant: **the BE conviction
direction and magnitude are reader-invariant and independently confirmed.** The
broken reader CANNOT have produced any committed number here (44160/22570 vs
101037/0) — conviction numbers predate/skip the buggy path (self-proving, same
conclusion as instrument-audit reached independently).

Clean reference frame (owner ref dashboard, 1054×570, **0 Paeth rows**): fixed ==
broken byte-for-byte on all tallies (101037/0/19/80.55%≥240/82.89%≥200) —
UNEXPOSED, all ref-anchored gate legs (SEQ8 LEG A/B/C ref sides 32/45=0.71, 14/14,
y222/y227 pale rows) safe. BB screenshot 2026-11-30 (800×647 RGB, exposed): fixed
15783 R / 281788 B vs broken 149164 R / 133797 B — confirms bb-anchor's stated
re-derivation on the corrected decode (its §1 class counts are fixed-reader).

## 2 — L9-U1 caps R≤16 / B≥150: do they still bracket the fixed-reader truth?

Truth numbers, all fixed reader:

| side | white | R-dom | B-dom | vs caps |
|---|---|---|---|---|
| owner footage (anchor provenance, margin-32) | 82.89% (min≥200) | **0** | **101037** | R: 0 ≤ 16 ✓ (cap set AT the truth 0, slack 16); B: ≫ 150 ✓ |
| decode reference (native composite PNG 18419 B, whole 640×480) | **289775/307200 = 94.33%** | **0** | **15003** | EXACT reproduction of committed L9-U1 reference tallies; 94.33 ≥ 90 ✓; caps ✓ |
| presented canvas (256² cell-center sample of accepted composite PNG 12487 B) | **61885/65536 = 94.43%** | **0** | **3177** | EXACT reproduction of committed presented-side triple; caps ✓ |
| presented full-frame (same PNG, all 640×480 incl. margins) | 94.36% | 0 | 15088 | within delta-3 leg ✓ |

**PASS/BRACKET verdict: caps hold unchanged.** R≤16 brackets 0/0/0 with 16-unit
slack (footage truth ZERO, both margins); B≥150 brackets 3177/15003/101037 with
21×+ slack at the tightest side. No threshold needs a move. Note the caps were
never footage-pixel-derived anyway — the footage pins R=0 (law-level), 16 is
bug-rejection headroom (U3 trips at 2895/2888); U3/U2 canary numbers are
in-gate C++ readback (reader-independent, not zero-build re-verifiable).

## 3 — "94.43%" white-field claim: broken-reader artifact? NO — exact fixed-reader reproduction

The accepted NEAREST settled-plate owner-eyeball basis cites white 61885/65536 =
94.43%, R 0, B 3177 (p2-seq-1 :57,103,225,230). Re-measured independently:
cell-center sampling of the accepted 12487 B composite PNG under the FIXED reader
gives **exactly 61885 white / 0 R / 3177 B** on 65536 canvas cells. Under the
BROKEN reader the same sample reads 64628 (98.61%) / R 191 / B 273 — grossly off,
so the committed number cannot have come from the buggy path. **No quantitative
regression: the owner-eyeball acceptance basis stands pixel-for-pixel.**
(94.43% canvas vs 94.36% full-frame is pure geometry — margins included — not a
reader effect; seq-1 :225's "12487 B (94.43% white)" reads correctly as the
canvas fraction.)

## 4 — VERDICT BLOCK

| # | number | old (committed) | new (fixed reader) | direction changed? | gate threshold move? |
|---|---|---|---|---|---|
| 1 | footage B-dom/R-dom margin-32 | 101037 / 0 | 101037 / 0 | NO | NO |
| 2 | footage B-dom margin-40 (task "98,601") | not repo-side | 98600 / 0 | NO | NO |
| 3 | footage white / strict-black | 82.8% / 0.003% | 82.89% / 0.003% (19 px) | NO | NO |
| 4 | ref white/R/B | 94.33% / 0 / 15003 | identical | NO | NO |
| 5 | presented white/R/B (94.43% claim) | 94.43% / 0 / 3177 | identical (canvas sample) | NO | NO |
| 6 | caps RDOM_CAP=16 / BDOM_MIN=150 | footage-anchored | still bracket truth with slack | NO | **NO — no RE-ANCHOR card** |

**NO gate threshold in the repo is pinned by a broken-reader number.** No
seat-visible RE-ANCHOR card is owed by this lane to a3-fix/brand-knob queues;
brand-knob's L9-S1/S2/S3 skip rows (footage/ref-anchored numerics) stay valid:
seam 0.390±0.15 band survives both readers (footage re-measure fixed 0.000/0.389
vs broken 0.000/0.394; canvas-dup canary fixed 0.5993/0.7942 EXACT vs seq7 port
0.599/0.794; native fixed 0.049/0.376 EXACT vs seq-1 :279 0.049/0.376 — driver
comment :435's 0.373 is pre-existing transcription drift, comment-only, no seat).

## 5 — Rows citing broken-reader-produced numbers (RESTAMP LIST — flagged, NOT edited)

Proven-by-reproduction: p2-seq8-1 §1 OURS census matches the BROKEN reader EXACTLY
(699/271/141 = broken; fixed = 572/630/110) and row-216 solidity 19/68 = broken-class
(fixed = 58/68). Root cause of the long-standing "does not reproduce" errata is NOW
ATTRIBUTED: broken Paeth on the 50-Paeth-row native PNG, not measurement error.

| doc:row | content | action needed |
|---|---|---|
| p2-seq8-1.md :13-20 | §1 OURS per-row comb census (192/72, 173/67+166/70, …) + exact-value 699/271/141 | restamp on next touch: broken-reader artifact (fixed: 572/630/110; row-216 class 58/68 not 19/68) — seq8fix §1 "actual 572/630/58" now has its provenance |
| p2-seq8-1.md :34-37 | LEG A "ours: 11 corrupt rows/cycle → trips"; LEG C "ours 19/68=0.28" | ours-side violation numerics are broken-reader; ref-side legs (14/14, 32/45=0.71, y222/y227) UNEXPOSED — gate prescription stands (seq8fix already re-pinned LEG B 0.40/0.50 owner-side) |
| p2-seq8-1.md :44-52 | §3 mismatch 2444/3136 (78%) "white/salt smear" | same root cause; already REFUTED by seq8fix — add attribution note only |
| p3-seq9-errata-map-1.md :50 | row 28 §1 OURS census DELETE | stands; now attributed to broken Paeth |
| p2-seq-1.md :279 + driver :435 | native seam 0.049/0.376 vs comment 0.0373 | RESTATE minor (transcription, both readers agree) — matches instrument-audit §3d |
| p2-seq-1.md :54-56,107-108,198-199 · :57,103,225,230 · p2-oracle §6 · gx_logo_clut.h :73-76,:173-175 · errata-map :56,:127 | footage 101037/0/82.8/0.003% and 94.33/94.43 triples | **NO restamp — independently CONFIRMED on fixed reader this lane** (whites: cite class-law min≥200 for 82.8%) |
| p2-seq-1.md :59,106,118-121,211 | U3 canary 2895/351 · U2 2888 | in-gate C++ readback, PNG-reader-independent; unverifiable zero-build but NOT broken-reader exposed — no action |

Zero repo writes except this doc; worktree untouched (dirty v6 files never read);
submodule untouched; disc/footage paths never printed; no -A/amend/push; no kanban;
Scott Lowry identity. Claims==stat: docs/p3-footage-reverify-1.md
