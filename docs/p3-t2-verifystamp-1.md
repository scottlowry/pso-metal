# P3-T2-VERIFYSTAMP-1 — T2 arm freshness stamp (ZERO-BUILD)

**Write-step HEAD:** `30bb230` (re-resolved same-turn at write; commit-step re-resolved same-turn). Branch `main`. ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; committed reads `git show HEAD:` / `git ls-tree` / `git status --porcelain` (read-only, never staged) only; working tree never read as source; the 3 sibling-owned trio files (`host/gx/dl/gx_menu_dl.h` / `gx_menu_driver.cpp` / `host/gx/preview/preview.sh`) are NEVER read, never staged, never touched — verify rows use `git show HEAD:path`; submodule gitlink `8369a016f…` ls-tree same-turn, checkout untouched; sibling docs cited read-only, never staged or touched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity.

**Scope:** the paste-ready T2 GOAL line (`docs/p3-wake-cards-45-1.md` §1b) and its VERIFY-NOW block (§1a, 21 rows) re-run as exact commands at live HEAD. Meter truth cited from `docs/p3-meter-ledger-1.md` ERRATA-7 (commit `112a2f2`) — not re-derived. Ledger T2 row (governing): hg3 **63 (label 64) Δ0** TRUTH · menu **19/19** post-R-c' (STALE-BY-LANDING — the wake card's 14/14-era rows are ERRATA) · title suite **0** · zero-pin-move promise · vectors :118/:395 byte-identical · waiver **93f0e5fa** · gitlink **8369a016f…** · trio-capture STABLE · FIX rows 3/5/7/8/9 before E1 · hg3 64/63 UNMOVED.

**Intake-snapshot drift (disclosed, not chased):** the task intake snapshot showed 6 modified code files (3 engine `gx_dl.c`/`gx_dl.h`/`gx_dl_metal.m` + trio). At write-step HEAD the engine files are COMMITTED (`2082ffb` P3-RD-MULTIBIND-1) — live dirty set is the 3 trio files only. The engine landing landed as a PARTIAL STOP-DATUM: `2082ffb` message carries 17/19 PASS / verify_failures=1 / 7 MISMATCH rows ("Do NOT dispatch R-c' against this commit"); `0d27f31` P3-MULTIBIND-STOP-1 records the same (menu 17/19, 7 MISMATCH, sheet-dispute, not a regression); `30bb230` P3-REPIN-STATUS-1 (engine re-pin status card — HOLD at 8369a016f). R-c' is NOT seated; T2 is NOT dispatchable at HEAD.

---

## §1 — Row table (§1a VERIFY-NOW block re-run at HEAD `30bb230`)

| # | row (wake-cards §1a) | exact command (verbatim) | expected | live output | verdict |
|---|---|---|---|---|---|
| 1 | HEAD-record (informational) | `git rev-parse --short HEAD` | — (record) | `30bb230` | PASS (informational) |
| 2 | E2 landing grep | `git rev-list -1 --grep='^P3-A3FIX-E2' HEAD` | `aad13b8…` | `aad13b8cff57d6aed6ef0019f79d9d229f07d56c` | PASS |
| 3 | R-c landing subject | `git log -1 --format=%s \| grep -c '^P3-RC-RESEAT'` | 1 (at R-c landing) | `0` | EXPECTED-AT-LANDING — live 0 (R-c' NOT landed; see §3) |
| 4 | gate a | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'midpoint (TI 0.2763'` | 1 | `1` | PASS |
| 5 | gate b | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c '0.4821'` | 1 | `1` | PASS |
| 6 | gate c | `git log -1 --format=%B aad13b8 \| grep -oE '0\.2625|0\.6851' \| sort \| uniq -c` | 2 each | `2 0.2625` / `2 0.6851` | PASS |
| 7 | gate d | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'owner-verified board tile-pair midpoint'` | 1 | `1` | PASS |
| 8 | gate e (0.4964) | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c '0.4964'` | 0 | `0` | PASS (SUPERSEDED ≥1 gate — MUST-NOT-FIRE) |
| 9 | RB_CANARY_MAX @:57 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` | `RB_CANARY_MAX 12` | `#define RB_CANARY_MAX 8 …` | EXPECTED-AT-LANDING — live 8 (a3-fix-only; ledger ERRATA-7: post-R-c' = 12, STALE-BY-LANDING) |
| 10 | menu CHECK( | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'CHECK('` | 9 | `8` | EXPECTED-AT-LANDING — live 8 (ledger: post-R-c' = 9, STALE-BY-LANDING; 14/14-era rows ERRATA) |
| 11 | spawn_canary( | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'spawn_canary('` | 13 lines / 12 calls | `9` | EXPECTED-AT-LANDING — live 9 (ledger: post-R-c' = 13 lines / 12 calls, STALE-BY-LANDING) |
| 12 | A88C5A36FCE92E31 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'A88C5A36FCE92E31'` | ≥1 | `0` | EXPECTED-AT-LANDING — live 0 (ledger: post-R-c' ≥1, STALE-BY-LANDING) |
| 13 | rc-prep A88C5A36 | `git show HEAD:docs/p3-rc-prep-1.md \| grep -c 'A88C5A36FCE92E31'` | ≥1 | `1` | PASS |
| 14 | driver CHECK( | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | 42 | `42` | PASS |
| 15 | driver call-site | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -cE '^\\s*CHECK\\('` | 41 | `41` | PASS |
| 16 | hg3 CHECK( | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` | 64 | `64` | PASS (Δ0 — T2 adds zero CHECKs) |
| 17 | hg3 call-site | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep 'CHECK(' \| grep -vc '^[[:space:]]*#'` | 63 | `63` | PASS |
| 18 | trio :161-163 | `git show HEAD:docs/p2-seq9-datum-1.md \| sed -n '161,163p'` | composite `c5dbc75d…`/18011 B · capture `d5ede9bb…`/29799 B · canvas `0da56e92…`/12082 B | byte-exact (grep `c5dbc75d|d5ede9bb|0da56e92` == 4) | PASS |
| 19 | waiver | `git show HEAD:host/bringup/waiver-header.sha256 \| cut -c1-8` | `93f0e5fa` | `93f0e5fa` | PASS |
| 20 | gitlink | `git ls-tree HEAD external/pso-decomp` | `8369a016f…` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | PASS |
| 21 | dirt M count | `git status --porcelain \| grep -c '^ M'` | 0 | `3` | **STALE** — corrected below |
| 22 | dirt untracked shape | `git status --porcelain \| grep '^??'` | 5 build/ dirs + scratch/ + live sibling docs (shape) | 6 lines: 5 build/ dirs (`build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/`) + `scratch/` — no sibling docs, no this card | **STALE** — corrected below |

**Per-row totals:** PASS 16 (incl. informational row 1) · EXPECTED-AT-LANDING 5 (rows 3, 9, 10, 11, 12 — all gated on R-c' landing; live values are pre-landing by design, never fabricated) · STALE 2 (rows 21, 22 — corrected below).

**STALE row corrections (never staged; read-only):**

- Row 21 (M count): `git status --porcelain | grep -c '^ M'` → expect **3** — exactly the sibling trio `host/gx/dl/gx_menu_dl.h` / `host/gx/dl/gx_menu_driver.cpp` / `host/gx/preview/preview.sh` (live build seat, sibling-owned, NEVER staged, never read as source). Zero of the 13 v6-era files; the engine files are committed at `2082ffb`. At wake time this must re-resolve to 0 M + 6 untracked (5 build/ dirs + scratch/) once the trio lands.
- Row 22 (untracked shape): `git status --porcelain | grep '^??'` → expect **6 lines**: `build/bringup/` · `build/gxdl/` · `build/gxwindow/` · `build/input/` · `build/vi_branch/` · `scratch/`. No sibling docs, no this-card (this card is untracked at write-step only; committed at the commit step — shape re-resolves at wake).
- Dirt-errata authoritative command (acaa1ca) stands for the post-landing state: `git status --porcelain | grep -c '^ M'` == 0 — do not re-type the row as "3" at the seat; re-verify the trio's landing.

## §2 — §1b GOAL line vs live HEAD (freshness)

The §1b paste-ready GOAL line (verbatim):

`Execute docs/p3-t2-seat-brief-1.md (49c7d30) VERBATIM at landing HEAD — brief = authority, t2-hunkretype doc (8ced82e) SUPERSEDES t2-arm card (25ed29d), refresh (4464d77) historical; SEAT 4 T2 FULL, E1+E2 typ2/cap4, HARD CAP 50 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t2-consolidate-1.md (acaa1ca); mkfix-card 58816c2 absorbed INTO T2's event per its CARD-READY-FOR verdict — ONE-FOR-ONE bringup.mk comment lines 65-66 (stale "99" → "2924", "+ keep-flags" → "+ 1549 RUNTIME-WAIVE types + keep-flags") inside the same battery run, NEVER standalone, with run.sh rc=0 same-run.`

Freshness findings:

1. **Trigger blocked.** R-c' (RD-MULTIBIND-1) landed as `2082ffb` with the trio UNCOMMITTED and a partial stop-datum (`0d27f31`: menu 17/19 PASS, 7 ±0 MISMATCH rows, verify_failures=1, CA-R3 rc 9/9/9/2 — sheet-dispute, not a regression; "Do NOT dispatch R-c' against this commit"). The rcprime §1 gate rows — `19/19 PASS` + `verify_failures=0` + `run.sh rc=0` (same run) — are NOT met. `^P3-RC-RESEAT` grep == 0; RB_CANARY_MAX == 8 (not 12); menu CHECK( == 8 (not 9); spawn == 9 (not 13/12); A88C5A36FCE92E31 == 0 (not ≥1). The GOAL's landing premise is unsatisfied at HEAD.
2. **Dirt rows stale** (§1 rows 21–22): expect 0 M / shape "5 build dirs + scratch/ + sibling docs" → live 3 M (trio) / 6 untracked (5 build dirs + scratch/, no sibling docs). Corrected above; the wake must not STOP-branch on these as pre-landing failures — the wake is gated on the clean R-c' landing, not on 0 M while the trio is in flight.
3. **mkfix-card shorthand lossy**: the GOAL's shorthand `"+ keep-flags" → "+ 1549 RUNTIME-WAIVE types + keep-flags"` drops the card's exact line-66 wording. The card (`58816c2` §3) is authoritative: line 65 `(99` → `(2924`; line 66 `# ILP32-targeted LAYOUT_ASSERT waivers + keep-flags) is force-included` → `# ILP32-targeted LAYOUT_ASSERT waivers over 1549 RUNTIME-WAIVE types + keep-flags) is force-included`. At HEAD, lines 65-66 are still the stale wording (`(99` / `waivers + keep-flags) is force-included`) — the fix is still pending and still applies (lines 65-66, one-for-one, same line count).
4. **Brief/consolidate shas re-resolve at wake**: brief `49c7d30` + consolidate `acaa1ca` (t2-arm §3 re-resolve-at-wake duty) — not re-verified by this stamp beyond existence; re-run `git log --oneline -1 -- docs/p3-t2-seat-brief-1.md` and `... -- docs/p3-t2-consolidate-1.md` at the wake. `8ced82e` (t2-hunkretype, supersedes `25ed29d`) still valid; `4464d77` historical.
5. **Ledger-anchored meter truth (cited, not re-derived)**: hg3 64/63 Δ0 · menu 19/19 post-R-c' (STALE-BY-LANDING, not 14/14 — ERRATA) · title suite 0 · hg3 68/67 post-T3 (STALE-BY-LANDING, not 66/67 — ERRATA-7 §2/§3) · RB_CANARY_MAX 12 post-R-c' (STALE-BY-LANDING) · waiver 93f0e5fa · gitlink 8369a016f · trio-capture STABLE.

## §3 — Verdict

**T2-ARM-NEEDS-RETYPE** — the §1b GOAL line is NOT dispatchable at HEAD `30bb230` (trigger blocked by the R-c' partial stop-datum; two §1a dirt rows stale; mkfix-card shorthand lossy). Do NOT paste the current GOAL line. T2 stays PARKED behind R-c' clean landing. Re-issue only at a clean landing carrying the rcprime §1 gate rows.

**Corrected GOAL line (paste-ready, re-issued — do NOT paste before the gate rows are met):**

`Execute docs/p3-t2-seat-brief-1.md (49c7d30) VERBATIM at R-c' landing HEAD — brief = authority; t2-hunkretype doc (8ced82e) SUPERSEDES t2-arm card (25ed29d), refresh (4464d77) historical; SEAT 4 T2 FULL, E1+E2 typ2/cap4, HARD CAP 50 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t2-consolidate-1.md (acaa1ca); mkfix-card 58816c2 absorbed INTO T2's event per its CARD-READY-FOR verdict — ONE-FOR-ONE bringup.mk comment lines 65-66 per the card's exact substitutions (line 65 `(99` → `(2924`; line 66 `# ILP32-targeted LAYOUT_ASSERT waivers + keep-flags) is force-included` → `# ILP32-targeted LAYOUT_ASSERT waivers over 1549 RUNTIME-WAIVE types + keep-flags) is force-included`) inside the same battery run, NEVER standalone, with run.sh rc=0 same-run. DISPATCH-GATE: R-c' landing message MUST carry 19/19 PASS (menu preview, == gx_menu R-a+R-b+R-c: 19/19 PASS ==) + verify_failures=0 (stats line) + run.sh rc=0 (same run) — the 2082ffb partial stop-datum (0d27f31: 17/19, verify_failures=1, 7 MISMATCH) does NOT satisfy it; if absent, T2 stays PARKED, do NOT dispatch. Dirt expectation at wake: 0 M + 6 untracked (5 build/ dirs + scratch/) once the trio lands; at intake (trio in flight): 3 M (sibling trio, never staged) + 6 untracked.`

**Abort rows (from t2-arm §4, re-affirmed):** R-c' stopped/unlanded → T2 PARKED, chain halts at R-c'; a3-fix E2 deviation >0.005 → escalate first (5913b8b §1 branch B); moved undeclared pin (trio/gitlink/waiver/L9 fnvs/supply goldens) → STOP-census per dd560ff §2 / §4 stop-12.

*Claims==stat: docs/p3-t2-verifystamp-1.md (1 file)*
