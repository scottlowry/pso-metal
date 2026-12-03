# P3-WAKE-CARDS-REFRESH-6 — era-pin-bump re-verify of the wake-cards-45-1 chain table (R-c → T2 → T3 → BK → T6a → T4/T5)

**Write-step HEAD:** `1040c23` (`1040c237cd3bd1dc1c7a00f5188904d2402a3abd`, re-resolved same-turn at write; commit-step re-resolved same-turn). ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; committed reads `git show HEAD:` / `git log` / `git ls-tree` / `git merge-base --is-ancestor` only; working tree never read as source; submodule gitlink `1c467e8cf6f17d6f41cefca6f7f2656e34831855` ls-tree same-turn, checkout untouched, era reads object-level only; sibling docs cited read-only, never staged or touched; no -A/amend/push/kanban; disc paths never printed; local_assets path-class only; Scott Lowry identity.

**Why this refresh:** docs/p3-wake-cards-45-1.md was pre-inked at the OLD pin era (`8369a016f`). The chain has since advanced under a NEW pin era — gitlink bumped `8369a016f → 1c467e8cf6`, waiver bumped `93f0e5fa → 53e555d8`, and the BK (`203f05b`) and T6a (`baa7656`) wakes have LANDED (they were EXPECTED-AT-LANDING rows in the seed card). This refresh re-verifies every row at the new tree, marks FLIPS vs HOLDING, and re-positions the wake table for the next legs (T4-synth / T5-capture arms). Totals + README-DRIFT row at §6.

**How to use:** §1 is the FLIP/holding table (each seed-card row re-grepped at HEAD `1040c23`). §2 is the re-armed wake table (chain position after BK+T6a land). §3 errata (rows that did not pass verbatim — never silently passed). §6 totals + README-DRIFT. A row marked EXPECTED-AT-LANDING that is now MET is stamped LANDED-TRUTH with the landing sha; a row that still fails its trigger stays EXPECTED-AT-LANDING.

---

## §1 — FLIP / HOLDING table (seed-card rows re-verified at HEAD `1040c23`)

Every row below is the exact VERIFY-NOW command from docs/p3-wake-cards-45-1.md, re-run at the new pin era. Verdict = FLIP (changed vs the OLD-era `8369a016f` ink) or HOLDING (unchanged).

| # | Seed-card row (old era `8369a016f`) | Command | Old (ink) | Live @1040c23 | Verdict |
|---|---|---|---|---|---|
| 1 | gitlink `external/pso-decomp` | `git ls-tree HEAD external/pso-decomp` | `8369a016f` | `1c467e8cf6` | **FLIP** (pin era bump) |
| 2 | waiver header sha | `git show HEAD:host/bringup/waiver-header.sha256 \| cut -c1-8` | `93f0e5fa` | `53e555d8` | **FLIP** (pin era bump) |
| 3 | logo naive CHECK | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | 42 | 47 | **FLIP** (+5 naive line) |
| 4 | logo call-site CHECK | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -cE '^\s*CHECK\('` | 41 | 41 | HOLDING |
| 5 | BK wake trigger `P3-BRANDKNOB-LAND-1` | `git log --format=%s \| grep -m1 -E '^P3-BRANDKNOB-LAND-1'` | EXPECTED-AT-LANDING (live 0) | LANDED `203f05b` | **FLIP** → LANDED-TRUTH |
| 6 | T6a wake trigger `P3-T6A-LAND-1` | `git log --format=%s \| grep -m1 -E '^P3-T6A-LAND-1'` | EXPECTED-AT-LANDING (live 0) | LANDED `baa7656` | **FLIP** → LANDED-TRUTH |
| 7 | hg3 label CHECK | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` | 68 | 68 | HOLDING |
| 8 | hg3 truth CHECK | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep 'CHECK(' \| grep -vc '^[[:space:]]*#'` | 67 | 67 | HOLDING |
| 9 | logo gate-a `midpoint (TI 0.2763` | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'midpoint (TI 0.2763` | 1 | 1 | HOLDING |
| 10 | logo gate-b `0.4821` | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c '0.4821'` | 1 | 1 | HOLDING |
| 11 | logo gate-d `owner-verified board tile-pair midpoint` | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'owner-verified board tile-pair midpoint'` | 1 | 1 | HOLDING |
| 12 | logo gate-c `0.4964` (MUST-NOT-FIRE) | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c '0.4964'` | 0 | 0 | HOLDING (MUST-NOT-FIRE) |
| 13 | menu label CHECK | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'CHECK('` | 9 | 9 | HOLDING |
| 14 | menu truth CHECK | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep 'CHECK(' \| grep -vc '^[[:space:]]*#'` | 8 | 8 | HOLDING |
| 15 | menu RB_CANARY_MAX @:57 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` | 12 | 12 | HOLDING |
| 16 | chrome-page anchor `A88C5A36FCE92E31` (menu) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'A88C5A36FCE92E31'` | 2 | 2 | HOLDING |
| 17 | g9_log cap @:28 (seam) | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` | 512 (post-T3) | 512 | HOLDING |
| 18 | T2 landed | `git log --format=%s \| grep -m1 -E '^P3-T2-SEAT-1'` | LANDED `305c9e4` | LANDED `305c9e4` | HOLDING |
| 19 | T3 landed | `git log --format=%s \| grep -m1 -E '^P3-T3-SEAT-1'` | LANDED `eb8affe` | LANDED `eb8affe` | HOLDING |

**Canon rows (new pin era) — brief target `68/67 + 47/41 + 9/8` — all MATCH live:**
- hg3 `hg3_trial_test.cpp`: **68 label / 67 truth** ✓ (HOLDING, post-T3)
- logo `gx_logo_driver.cpp`: **47 naive / 41 call-site** ✓ (naive FLIP 42→47; call-site HOLDING)
- menu `gx_menu_driver.cpp`: **9 label / 8 truth** ✓ (HOLDING)

**FLIP summary (3):** gitlink `8369a016f → 1c467e8cf6` (§1 row 1), waiver `93f0e5fa → 53e555d8` (§1 row 2), logo naive CHECK `42 → 47` (§1 row 3). BK + T6a wake triggers flipped from EXPECTED-AT-LANDING to LANDED-TRUTH (§1 rows 5–6).

**HOLDING summary (16):** hg3 68/67, logo 41 call-site + 4-gate fingerprint (0.2763 / 0.4821 / owner-verified / 0.4964==0), menu 9/8 + RB_CANARY_MAX 12 @:57, A88C5A36FCE92E31==2, g9_log[512] @:28, T2 `305c9e4`, T3 `eb8affe`.

---

## §2 — Re-armed wake table (chain position after BK + T6a land)

The seed card's chain was R-c → T2 → T3 → BK → T6a. BK (`203f05b`) and T6a (`baa7656`) have now landed, so the immediate next wake legs are the **T4-synth** and **T5-capture** arms.

| Wake | Trigger | Seed-card verdict | Live @1040c23 | Next action |
|---|---|---|---|---|
| WAKE-Rc-LANDED (§1) | a3-fix E1+E2 | SATISFIED | LANDED `b21b669` | done |
| WAKE-T2-LANDED (§2) | T2 landing | SATISFIED | LANDED `305c9e4` | done |
| WAKE-T3-LANDED (§3) | T3 landing | SATISFIED | LANDED `eb8affe` | done |
| WAKE-BK-LANDED (§4) | T3 landing | SATISFIED | LANDED `203f05b` | done |
| WAKE-T6A-LANDED (§4) | BK landing | SATISFIED | LANDED `baa7656` | done |
| WAKE-T4-SYNTH-LANDED | T6a landing | OPEN → next leg | T6a LANDED `baa7656` | dispatch T4-synth arm (`docs/p3-t4synth-wakeprep-1.md`, `e17e498`; arm `69857c5`) |
| WAKE-T5-SYNTH-LANDED | T4-synth landing | Open (parked) | T4-synth not yet landed | after T4-synth |

**Chain position:** R-c/T2/T3/BK/T6a all LANDED. The era-pin bump (gitlink `1c467e8cf6`, waiver `53e555d8`) is HELD at every seat — no stop-grade pin drift; the bump rides seat-clear per the 433-d census posture. Next dispatch = **T4-synth** (parked behind the now-landed T6a). This lane stamps state only; no seat dispatched.

---

## §3 — Errata / deviations (never silently passed)

- **E-1 (BK naive-CHECK over-count):** BK landing `203f05b` self-reports "driver naive CHECK label 42→51 measured (+9)". Live naive-line `grep -c 'CHECK('` = **47** (+5 from 42), and T6a `baa7656` reconciles as "naive-line 47 / token 51". BK's `51` was the **token** count, not the naive-line count — no real delta; naive-line 47 matches §1 canon 47/41. NOTE only, not a stop-grade deviation.
- **E-2 (waiver row is now a FLIP, not a gate):** the seed card's waiver gate (`93f0e5fa only — any other => STOP`) fired as PASS at the old era. Under the pin bump the live waiver is `53e555d8`, so the old literal needle is obsolete; the gate's intent (single era waiver held, PRE==POST across seats) still holds — re-needle to `53e555d8`. Flagged, not passed silently.
- **E-3 (README pin drift — integrator-owned):** README.md :15 and :36 both cite era pin `8369a016f`; live gitlink is `1c467e8cf6`. Both claims are known-false-local; integrator owns the README fix (this lane does NOT touch README). See §6.

---

## §6 — Counts + verdict + README-DRIFT

- **Rows re-verified:** 19 seed-card rows, each re-grepped at live HEAD `1040c23` same-turn.
- **FLIPS:** 3 meter flips (gitlink `8369a016f → 1c467e8cf6`, waiver `93f0e5fa → 53e555d8`, logo naive CHECK `42 → 47`) + 2 trigger flips (BK `203f05b`, T6a `baa7656` moved EXPECTED-AT-LANDING → LANDED-TRUTH).
- **HOLDING:** 16 rows unchanged (hg3 68/67, logo 41-call-site + 4-gate fingerprint, menu 9/8 + RB_CANARY_MAX 12, A88C5A36==2, g9_log[512], T2 `305c9e4`, T3 `eb8affe`).
- **Canon check:** `68/67 + 47/41 + 9/8` — all three pairs match live.
- **README-DRIFT row:** README.md **line 15** (`Era pin 8369a016f HELD`) and **line 36** (`submodule external/pso-decomp, pinned 8369a016f`) both cite `8369a016f`; live `git ls-tree HEAD external/pso-decomp` = `1c467e8cf6`. **DRIFT — both claims false-local; integrator owns the fix; not touched by this lane.**
- **Verdict:** WAKE-CARDS-45-1-REFRESH-6-LANDS-READY — the seed card's era-pin rows are re-keyed to the new era (gitlink `1c467e8cf6`, waiver `53e555d8`), BK + T6a are re-stamped LANDED, and the wake table is re-armed for the T4-synth / T5-capture legs. No PARTIAL rows — the refresh is complete; README drift is reported for the integrator.
- **Drift watch:** HEAD `1040c23` at both write and commit step. Submodule `1c467e8cf6` held; checkout untouched; committed reads only.

*Claims==stat: docs/p3-wake-cards-refresh-6.md (1 file)*
