# STATUS — pso-metal (2026-12-04)

Public snapshot of the title-screen bring-up. Every number cites its landed
ledger commit; values marked **RECEIPT** come from a landed commit message —
not re-derivable from a file grep. Zero builds: this sheet is a paper record,
not a build log.

## What renders today

- **Logo** — genuine plate owner-verified; logo preview 13/13 PASS and
  logo-genuine 13/13 PASS (RECEIPT, `b21b669`); driver 42 naive / 41
  call-site CHECK lines, 1787 lines.
- **Frames** — frames-genuine 24/24 PASS (RECEIPT, `b21b669`).
- **Menu chrome + font text** — **19/19 PASS** (RECEIPT, `b21b669`):
  R-a+R-b+R-c chrome (9-slice LIST-C/D) + interior overdraw (geometry proven
  era-true) + two-source chrome-page fingerprint matches the pin
  (`A88C5A36…`) + font-text legs; verify_failures=0, CA-R1..4 canary legs
  firing; RB_CANARY_MAX 12 @:57, 9 CHECK lines, 13 spawn lines / 12 canary
  calls, driver 616 lines.
- **Input** — hg3_input 17/17 with live teeth (wrong state cannot pass);
  `run.sh` rc=0, 14 distinct legs (RECEIPT, `b21b669`).

## Chain status (supersedes prior "In flight" section — STATUS-REFRESH-5 + certify tick era, 2026-12-03; chain rows re-normed 2026-12-04)

- **T2 seat** — **LANDED `305c9e4`** (P3-T2-SEAT-1: era-verbatim `initialize_lobby_title_scene`
  supply, §9.1 loader + walk-line size-word seat-finding corrected, BRINGUP GREEN 15,
  hg3_trial 63/63, synth receipts two-source). The old "not yet landed" line was WRONG-stale.
- **Actually pending**: era-bump decision **A/B for owner** (`fleet/cards-20261203/H3-bump-dossier.md`;
  band pushed 2026-12-03 f9ed551→53e6c2c; upstream since advanced to `f76e1a061b` — see
  Upstream posture); **T4-synth precheck re-tick CLOSED READY** (2026-12-04: every splice
  anchor reproduces at 92b3b0a by NEEDLE quote; stamp line-cites void — live: elif :119,
  dispatch :226-233, loop case :333-336, R-c hunk :189-214 byte-identical; exit-2 grammar now
  **4** (BK BRAND guard @:57), seam cites :174/:202-203, waiver live `b98aea33`, k4 pin =
  landing-receipt duty); F8.G2-G5 **LANDED** 2026-12-03 (`d664b3e`..`d6be905`, 6 commits, font_test.cpp-only band; G2 R2->F9, R3 seam->287, G4 R6 blob-decision open; integrator confirm: font_test rc=0 F1-F8 GREEN 16 canaries TRIP, canon Δ0 by construction); ship-queue NP1/C1 per-PR words (drafts
  `fleet/pr-bodies-20261203/`, collision-audit CLEAN M6; offsets re-derived @`f76e1a061b`
  2026-12-04 after #440 reformat voided all prior line numbers).
- **Chain beyond T2** — T3 `eb8affe`, BK `203f05b`, T6a `baa7656` ALL LANDED (the old
  "parked behind T2" framing is retired); remaining rungs T4-synth (**READY — seat armed
  2026-12-04**) → T5-synth/T5-capture (wake-prep/arm cards
  `1bade09`, `8bbe068`, `ca78ba8`, `e17e498`, `6865867` remain the dispatch table;
  2026-12-04 gap flag: neither T5 sub-rung has a dedicated arm card — generic
  `p3-t5-arm-1.md` names neither).
- **Synth title pair** landed (`c317ce5`): a synthetic title GVM + slices
  JSON (gitignored local assets — silhouette/structural legs only, never
  era art).

## Era-asset gate

Title_eng.prs / Title_eng.gvm (full-look title; T4/T5 genuine capture) and
the R-c chrome trio (f256_hyouji.prs / f256_hyouji_b.gvp /
b256_mainmenu.gvp — authenticity-only, non-blocking) are **owner-supplied
bytes** required for era-true pixels. Title_eng is the top blocker. Synth
legs stay legal; genuine-pixel acceptance stays gated on this supply.
Title_eng.prs/.gvm remain CONSUMABLE as-is (loader decodes PRS streams —
REFRESH-2 law): file drop only, zero host code pending.

## Upstream posture

- Decomp pin **bumped to `1c467e8cf6`** (gitlink==checkout, verified same-turn
  2026-12-02; substrate `1040c23` + re-anchor SEAT-A/B `0bb7df8`/`db9171c` + **SEAT-C
  `29c5588` (P3-ERA-REANCHOR-4) LANDED — 7-suite certified lane + integrator re-run
  2026-12-03; input deny-root KEEP-class = upstream label move, W-10**). Upstream **#432 `cd35f36fff` / #433 `bf132c6a09` / #434
  `1c467e8cf6` / **#435 `89176df688` all MERGED upstream**. The single seat-clear bump fired per the land-or-die
  ruling; #435 IS a further upstream move at seat-clear — **bump decision OPEN for owner**
  (options A/B priced: `fleet/cards-20261203/H3-bump-dossier.md`; standing rec: this wave push band, then SEAT-D).
  2026-12-04 update: **#436..#440 also MERGED**; origin/master == fork == `f76e1a061b`
  (ls-remote read-back); **ZERO open upstream PRs** (verified by census) — no land-or-die
  band-hold remains against a SEAT-D bump.
- Waiver **`b98aea33`** current (re-stamped-with-proof by re-anchor seat-B `db9171c`: prior
  pin `53e555d8` scanned on the stale 8369a016f checkout; regen at tip==checkout is era
  truth; meter 2,558/1,553) — any other hash requires explicit owner OK.

## Method

Era code is decompiled byte-exact and re-linked against the pinned decomp
tree; host code supplies seams only. Every rung ships **±0 fingerprint
gates** and planted canaries (fail-loud, no laundering); the suite stays
green (`run.sh` rc=0) or the lane stops — no partial landings. The fleet is
AI-assisted; every gate row cites its ledger commit.

## Not yet

T4-synth/T5-synth/T5-capture (chain-gated; T4 seat in flight); full-look title and
genuine capture (Title_eng-gated); owner eyeball (post-queue review);
pin bump (SEAT-D decision owner-open, band unheld); T9c mode-select (post-chain,
definition-pending, owner-supply gated).

---
## STATUS-REFRESH-2 (2026-12-02, easy-tier mechanical stamp; verified at HEAD e6ee12a)
- P3-T2-SEAT-1 LANDED 305c9e4: title supply leg in tree (era-verbatim initialize_lobby_title_scene slice + GVM/PRS loader, synthetic receipts two-source green). Independent audit: T2-CLAIMS-VERIFIED (92546f0).
- T3 (title ladder wiring) typed-in-payload, mid-verification — not yet landed; rows above saying 'T2 in flight' are stale-by-landing.
- Era-asset gate narrowed: Title_eng.prs/.gvm now CONSUMABLE as-is (loader decodes PRS streams) — file drop only, zero host code pending.

## STATUS-REFRESH-3 (2026-12-02, easy-tier mechanical stamp; verified at HEAD 40584e19)
- **T3 seat LANDED** — `eb8affe` (P3-T3-SEAT-1): title-ladder wiring real-supply in tree; hg3 meter **68/67** (64/63 -> +4 = T-d, t23 section 2 law); g9_log 256->512; run.sh battery 15/15 legs EXIT=0, 0 FAIL. `^P3-T3-SEAT-1 == 0` (T3 is tip).
- **Chain position -- BK wake next**: BK (brand-knob) armed behind T3, **NOT dispatched** (`^P3-BRANDKNOB-LAND-1 == 0`); wake-prep landed (`docs/p3-bkt6a-wakeprep-1.md`, `51c812f`); T6a/T4-synth/T5-synth still PARKED behind BK.
- **Predecessors all landed** (anchored greps): a3-fix E1+E2 `3f453c7`/`aad13b8`; R-c reseat `b21b669` (menu 19/19, trio 0 M); T2 seat `305c9e4` (initialize_lobby_title_scene loader).
- **Title surface still 0** (re-grep live @HEAD `40584e19`): `GX_TITLE_SYNTHETIC` 2 lines / `GX_TITLE_GVM` 6 lines (loader grammar only, `hg3_trial_seam.cpp`); `gx_title_driver.cpp`/`gx_title_dl.h` absent (ls-tree 0); `k4` 0. No real title scene -- synth legs only; full-look still Title_eng-gated.

## STATUS-REFRESH-6 (2026-12-04, integrator; facts from wave 2026-12-04 A/B lane deliverables — fleet/ is git-excluded, so receipts are named by deliverable, not commit)
- Upstream `#436..#440` MERGED; tip `f76e1a061b` (#440 lint runner + clang-format CI, 2,293 files reformatted → ALL historical line-number cites in every sheet are void unless re-measured at the new tip). Fork mirror == tip. ZERO open upstream PRs (D-H8 pre-screen): the SEAT-D bump is purely an owner decision now.
- KEYSTONE (D-H1, integrator-verified): `#435..#440` changed ZERO match outcomes — delta 27,572→27,572, new-exact 0, regressions 0; 123 functions re-homed at SAME addresses; −8 units = `#435` folds. Era world intact at the band edge.
- Trio canonical faces (E1, grammar-named law: raw lines vs entries): era-pin `1c467e8cf6` = splits 10,641 / linked_units 1,784 raw = 1,782 entries / symbols 60,409 → tip `f76e1a061b` = 10,615 / 1,776 raw = 1,774 entries / 60,407. Symbols face delta (E11): 17 era-only / 15 tip-only / 60,392 common.
- NP1/C1 offset re-derivation COMPLETE at `f76e1a061b` (D-H2: 67 rows re-measured, H13/M1 line numbers superseded).
- PARKS METERING RECLASSED (A1 double-check): "live sub-100 park score" claims are STALE — 0 of 27,572 function rows have fuzzy<100 in BOTH banked f9-tip reports; park branch-name score tokens (97.73, 99.63, …) are historical naming, not meters (the meter is fuzzy==100, tools/progress_map.py:98). Park-ladder true-price adjudication in flight (D-H6).
- T4-synth precheck re-tick CLOSED **READY** (D-H9): every splice anchor reproduces at 92b3b0a by needle quote; six seat deltas embedded in the seat brief. T5-synth/T5-capture arm-card GAP flagged (E14): no dedicated arm cards exist.
- Fleet posture: 17-lane tiered paper fleet (Ornith easy / Qwen4:high medium+hard / ThinkingCap:xhigh double-check on m3u+m5u) live since 20:49 PST; last CODE landing remains F8.G2-G5 (`d6be905`); this REFRESH is a doc-only commit.
