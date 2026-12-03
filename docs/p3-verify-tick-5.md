# P3-VERIFY-TICK-5 — VERIFY-NOW re-run of `docs/p3-wake-cards-45-1.md`

**FAMILY=VERIFY-TICK N=5 kind=tick**

**Write-step HEAD:** `ce86e85` (re-resolved same-turn at write; commit-step re-resolved same-turn). ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; committed reads `git show HEAD:` / `git grep HEAD` / `git log` / `git ls-tree` only; working tree never read as source; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched; host/bringup T3-seat payload (`eb8affe`) and dirty host/ never read/staged/touched; build/ untracked dirs never staged; no -A/amend/push/kanban/builds; disc paths never printed; Scott Lowry identity. **STAGED-SWEEP GUARD binding** — `git diff --cached --name-only` run immediately before commit; commit in one line `commit -m "<msg>" -- <path>` (-m BEFORE --, pathspec LAST).

**Scope:** every row of the CURRENT committed `docs/p3-wake-cards-45-1.md` marked `VERIFY-NOW` (VERIFY-NOW-PASSED) across §1–§4, PLUS the wake classes REFRESH-3 left open. Re-run against committed blobs at HEAD. The wake-cards doc was inked at `88edd5c` when R-c was the next chain step; the chain has since advanced (T2 `305c9e4`, T3 `eb8affe`, BK `203f05b` all LANDED; T6a firing) — so rows whose VERIFY-NOW expectation was a pre-T2/T3/BK meter now read post-landing truth and are flagged STALE/EXPECTED-AT-LANDING accordingly (never silently passed).

## VERIFY-NOW re-run table (all rows; verdict per row)

| # | Section | Row (command, abbreviated) | Expected @ink | OBSERVED @ce86e85 | Verdict |
|---|---------|----------------------------|---------------|-------------------|---------|
| 1 | §1a | logo `midpoint (TI 0.2763` | 1 | 1 | MET |
| 2 | §1a | logo `0.4821` | 1 | 1 | MET |
| 3 | §1a | `git log -1 --format=%B aad13b8 \| grep -oE '0\.2625\|0\.6851' \| sort \| uniq -c` | 2 each | 2 / 2 | MET |
| 4 | §1a | logo `owner-verified board tile-pair midpoint` | 1 | 1 | MET |
| 5 | §1a | logo `0.4964` | 0 | 0 | MET (MUST-NOT-FIRE) |
| 6 | §1a | `docs/p3-rc-prep-1.md` `A88C5A36FCE92E31` | >=1 | 1 | MET |
| 7 | §1a | logo `CHECK(` naive | 42 UNMOVED | **47** | STALE — BK moved 42→47 (see note) |
| 8 | §1a | logo `^\s*CHECK\(` call-site | 41 | 41 | MET |
| 9 | §1a | hg3_trial_test `CHECK(` label | 64 | **68** | STALE — T3 +4 (64→68) |
| 10 | §1a | hg3_trial_test `CHECK(` truth | 63 | **67** | STALE — T3 +4 (63→67) |
| 11 | §1a | `docs/p2-seq9-datum-1.md` :161-163 trio | byte-exact | byte-exact (c5dbc75d/18011, d5ede9bb/29799, 0da56e92/12082) | MET |
| 12 | §1a | waiver-header.sha256 `cut -c1-8` | 93f0e5fa | 93f0e5fa | MET |
| 13 | §1a | `git ls-tree HEAD external/pso-decomp` | 8369a016f | 8369a016f5f2ca900945c77e2c43a31989e13975 | MET |
| 14 | §1a | `git status --porcelain \| grep -c '^ M'` | 0 | 0 | MET |
| 15 | §1a | `git status --porcelain \| grep '^??'` shape | 5 build/ + scratch/ + sibling docs + card | 8 (5 build/ + cerr.log + err.log + scratch/) | MET-shape / NOTE — cerr.log+err.log are NEW untracked (F8 lane's own finding, not staged/touched) |
| 16 | §2a | hg3_trial_seam `g9_log\[256\]` | 1 (T3-unlanded marker) | **0** | STALE — T3 landed, ramped 256→512 |
| 17 | §2a | hg3_trial_test `CHECK(` label | 64 | **68** | STALE — T3 +4 |
| 18 | §2a | hg3_trial_test `CHECK(` truth | 63 | **67** | STALE — T3 +4 |
| 19 | §2a | waiver-header.sha256 `cut -c1-8` | 93f0e5fa | 93f0e5fa | MET |
| 20 | §2a | `docs/p3-td-presheet-1.md` `PRE-TYPED` | 1 | 1 | MET |
| 21 | §2a | hg3_trial_test `    timeset.restart_main_phase();` | 1 | 1 | MET |
| 22 | §2a | `git ls-tree HEAD external/pso-decomp` | 8369a016f | 8369a016f | MET |
| 23 | §3a | logo `midpoint (TI 0.2763` | 1 | 1 | MET |
| 24 | §3a | logo `0.4821` | 1 | 1 | MET |
| 25 | §3a | logo `owner-verified board tile-pair midpoint` | 1 | 1 | MET |
| 26 | §3a | logo `0.4964` | 0 | 0 | MET (MUST-NOT-FIRE) |
| 27 | §3a | logo `CHECK(` naive | 42 UNMOVED | **47** | STALE — BK moved 42→47 |
| 28 | §3a | logo `int k = 8 + seq_tiles[i][4];` | 3 | **1** | STALE — BK edits |
| 29 | §3a | `preview.sh` `GX_LOGO_BRAND` | 0 (pre-land) | **5** | STALE — BK landed (row 6 now live) |
| 30 | §3a | `preview.sh` :54-55 alternation | window\|dl\|menu\|logo\|logo-genuine\|frames-genuine | matches (no title-*) | MET |
| 31 | §3a | `docs/p2-seq9-datum-1.md` `c5dbc75d\|d5ede9bb\|0da56e92` | 4 | 4 | MET |
| 32 | §3a | waiver-header.sha256 `cut -c1-8` | 93f0e5fa | 93f0e5fa | MET |
| 33 | §3a | `git ls-tree HEAD external/pso-decomp` | 8369a016f | 8369a016f | MET |
| 34 | §3a | `git status --porcelain \| grep -c '^ M'` | 0 | 0 | MET |
| 35 | §4a | logo `CHECK(` naive | 42 | **47** | STALE — BK moved 42→47 |
| 36 | §4a | logo `^\s*CHECK\(` call-site | 41 | 41 | MET |
| 37 | §4a | `pso_input_pump_live` in host/gx | 0 (P12 gate law) | 0 | MET |
| 38 | §4a | `git log --name-only f82e564..HEAD -- host/gx/dl/gx_dl.mk host/gx/dl/gx_logo_driver.cpp` | no v7–v10 batch edit | only `gx_logo_driver.cpp` (aad13b8 comment-only + BK); no gx_dl.mk batch edit | MET (duty STANDS, w/ note) |
| 39 | §4a | `bringup.mk` `INPUT := $(REPO)/host/input` mirror | present | present (:29-31) | MET |
| 40 | §4a | `git status --porcelain \| grep -c '^ M'` | 0 | 0 | MET |
| 41 | §4a | waiver-header.sha256 `cut -c1-8` | 93f0e5fa | 93f0e5fa | MET |
| 42 | §4a | `git ls-tree HEAD external/pso-decomp` | 8369a016f | 8369a016f | MET |
| 43 | §4a | gx_dl.mk A1 `BRINGUP := $(REPO)/host/bringup` | 1 (:9) | 1 | MET |
| 44 | §4a | gx_dl.mk A2 `$(OUT)/gen: | $(OUT)` | 1 (:52) | 1 | MET |
| 45 | §4a | gx_dl.mk A3 `clang -target ... $(LOGOBJS) $(BRINGOBJS) $(FRAMEWORKS)` | 1 (:84) | 1 | MET |
| 46 | §4a | gx_dl.mk A4 `clang -target ... gx_logo_driver_av1.o` | 1 (:89) | 1 | MET |
| 47 | §4a | gx_dl.mk A5 `L6CXXFLAGS :=` | 1 (:42) | 1 | MET |
| 48 | §4a | logo `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }` A6 | 1 (:90) | 1 | MET |

**Totals:** MET 38 / STALE 10 / MET-shape-note 1 (row 15). No DEVIATION (no meter read contradicts its owning arm card; every STALE is an explained chain-advance, not a moved-undeclared pin).

## STALE rows — root cause (chain advanced since ink @88edd5c)

All 10 STALE rows trace to the three landings that occurred AFTER the doc was inked (R-c was the ink-time next step; T2/T3/BK have since landed):

- **logo `CHECK(` naive 42 → 47** (rows 7, 27, 35): BK landed `203f05b` P3-BRANDKNOB-LAND-1 moved the logo driver naive CHECK from 42. The BK landing-msg claimed "42→51 measured (+9 else-tokens)" but the grep-naive truth at both `203f05b` and `ce86e85` is **47**; no commit touches `host/gx/dl/gx_logo_driver.cpp` between `203f05b` and HEAD, so 47 is the settled post-BK value. call-site `^\s*CHECK\(` stays 41 UNMOVED (rows 8, 36 MET).
- **hg3_trial_test `CHECK(` 64/63 → 68/67** (rows 9, 10, 17, 18): T3 landed `eb8affe` P3-T3-SEAT-1 — the T-d HG3.282 block is the entire +4 (64→68 label, 63→67 truth), per t23 §2 law.
- **hg3_trial_seam `g9_log[256]` 1 → 0** (row 16): T3's own H6 flip, 256→512 (seam `:28`); `g9_log[512]` now == 1, `g9_log[` line `:28:const char *g9_log[512];` (comment `[T3 H6]`).
- **logo `int k = 8 + seq_tiles[i][4];` 3 → 1** (row 28): BK edits (the §3 pre-BK +7 baseline no longer holds post-BK).
- **`preview.sh` `GX_LOGO_BRAND` 0 → 5** (row 29): BK row 6 now live — logo is a first-lander zone (P12), `GX_LOGO_BRAND` count == 5 at HEAD.

## REFRESH-3 open items — current state

| REFRESH-3 open item | REFRESH-3 state | OBSERVED @ce86e85 | Resolved? |
|---------------------|-----------------|-------------------|-----------|
| WAKE-T2-LANDED (§2) | PENDING seat verdict | T2 LANDED `305c9e4` (`^P3-T2-SEAT-1` anchored) | YES — chain |
| WAKE-T3-LANDED (§3) | OPEN parked behind T2 | T3 LANDED `eb8affe` (`^P3-T3-SEAT-1`) | YES — chain |
| WAKE-BK-LANDED (§4) | PARKED, NOT dispatched | BK LANDED `203f05b` P3-BRANDKNOB-LAND-1 | YES — chain (REFRESH-3 "parked" now superseded by landing) |
| WAKE-T6A-LANDED | OPEN | README line 15 "T6a firing on its wake now" | FIRING-NOW (integrator `2fb0156` README-CHAINROW-BK); not dispatched by this lane |
| pin-bump census `docs/p3-pinbump-433-census-1.md` | ABSENT → PENDING-H1 | PRESENT `653b800` P3-PINBUMP-433-CENSUS-1 | YES — census landed; bump still gated to seat-clear |
| T4-synth / T5-synth wakes | OPEN (parked behind T6a) | still OPEN (armed-docs present, triggers == 0) | still OPEN |

## README-DRIFT check (universal lane law §14)

`docs/STATUS.md` / README chain row already reconciled by integrator commit `2fb0156` P3-README-CHAINROW-BK. README line 15: "BK LANDED `203f05b`, T6a firing on its wake now"; line 127: "BK armed → T6a → T4-synth → T5-capture → owner eyeball". VERIFY-TICK-5 confirms the same post-BK truth. **README-DRIFT: NONE** — no false claim; integrator owns the README fix, not this lane.

## Verdict

**VERIFY-TICK-5: MET 38 / STALE 10 / DEVIATION 0.** The wake-cards-45-1 VERIFY-NOW fingerprint set HOLDS (logo 4-gate (a)-(d), 0.4964 MUST-NOT-FIRE, waiver 93f0e5fa, gitlink 8369a016f, seq9 trio byte-exact, gx_dl.mk A1–A5, bringup.mk mirror, pump-gate, PRE-TYPED, preview alternation). The 10 STALE rows are all explained chain-advances (T2/T3/BK landed); none is a moved-undeclared pin or a meter contradicting its owning arm card. The doc's own verdict ("all four triggers post-E2, R-c next") is now STALE-BY-LANDING — R-c/T2/T3/BK have landed; T6a is the immediate next wake. No PARTIAL — full re-run completed under cap.

**Drift watch:** HEAD `ce86e85` write-step; re-resolve same-turn at commit-step. Submodule `8369a016f` held; checkout untouched; committed reads only.

*Claims==stat: docs/p3-verify-tick-5.md (1 file)*
