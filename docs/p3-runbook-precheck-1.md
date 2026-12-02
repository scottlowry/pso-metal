# P3-RUNBOOK-PRECHECK-1 — 14-order stamp runbook pre-verification (zero-build, docs only)

Prep doc: `docs/p3-landing-errata-prep-1.md` @ `3c45cf9` (§3 stamp blocks / §4 verification greps / §5 runbook).
Pre-verification HEAD: `886f2cf` (re-resolved same-turn). ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; committed reads via `git show HEAD:` / `git ls-tree HEAD` / `git log --format=%s` / `git status --porcelain` only; 3 dirty trio files (gx_menu_dl.h / gx_menu_driver.cpp / preview.sh — R-c' payload) NEVER read/staged/touched; untracked sibling doc `docs/p3-mergeday-precode-1.md` + staged sibling doc `docs/p3-t4bytes-reaudit-1.md` NEVER staged/touched; submodule gitlink `8369a016f` untouched; no -A/amend/push/kanban; Scott Lowry identity.

**Trigger check (anchored subject grep):** `git log -1 --format=%h --grep '^P3-RC-RESEAT-1'` → EMPTY; `git log -1 --format=%s | grep -c '^P3-RC-RESEAT'` → 0 (HEAD subject `P3-RACE-ERRATA-2`). **P3-RC-RESEAT-1 NOT landed** — the runbook does NOT fire now. Engine `P3-RD-MULTIBIND-1` → `2082ffb` (LANDED, `git log -1 --format=%h --grep '^P3-RD-MULTIBIND-1'`). Runbook precondition (RC-RESEAT-1 or owner-escalated sheet-dispute) is NOT met — this doc is prep only, zero appends fired.

## §1 — §4 verification-block grep sweep (live at 886f2cf)

| # | §4 command | Live output | Expected at landing | Verdict |
|---|---|---|---|---|
| 1 | `git rev-parse --short HEAD` | `886f2cf` | `<L>` (informational) | OK |
| 2 | `git log -1 --format=%h --grep '^P3-RD-MULTIBIND-1'` | `2082ffb` | `2082ffb` (LANDED) | OK |
| 3 | `git log -1 --format=%h --grep '^P3-RC-RESEAT-1'` | EMPTY | non-empty (RC-RESEAT-1 — the trigger) | OK (trigger absent — expected pre-landing) |
| 4 | `git log -1 --format=%s \| grep -c '^P3-RC-RESEAT'` | `0` | `1` at landing | OK (live 0 — expected pre-landing) |
| 5 | `git status --porcelain -- host/` | 3 trio paths, all ` M` | exactly 3 trio paths pre-landing / empty post-landing | OK |
| 6 | `git log -1 --format=%B 2082ffb \| grep -E '19/19 PASS\|verify_failures=0\|run.sh rc=0'` | 2 lines: gx_dl receipt + honesty row | gate rows MISSING (prep expectation) — **DEAD PATTERN** | **AMEND** |
| 7 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` | `#define RB_CANARY_MAX 8` (line 57) | RB_CANARY_MAX 12 at RC-RESEAT-1 landing | OK (pattern works; live 8 committed) |
| 8 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'CHECK('` | `8` | `9` at landing | OK (pattern works) |
| 9 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'spawn_canary('` | `9` (1 sig + 8 calls) | `13` lines / 12 calls at landing | OK (pattern works; 9 lines = 1 sig + 8 calls) |
| 10 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'A88C5A36FCE92E31'` | `0` | `>=1` at landing | OK (pattern works) |
| 11 | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | `42` | `42` UNMOVED | OK |
| 12 | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` | `64` | `64` UNMOVED | OK |
| 13 | `git ls-tree HEAD external/pso-decomp` | `160000 commit 8369a016f…` | `8369a016f…` | OK |
| 14 | `git show HEAD:host/bringup/waiver-header.sha256 \| cut -c1-8` | `93f0e5fa` | `93f0e5fa` | OK |
| 15 | `git show HEAD:docs/p2-seq9-datum-1.md \| grep -cE 'c5dbc75d\|d5ede9bb\|0da56e92'` | `4` | `4` (trio-capture pins) | OK |

Meter-receipt-line quotes in §4 verified against actual landed text (`git show HEAD:`): rcprime §1 :31-33 (gate rows) ✓; rcprime §2 :45 (R-c' receipt meters) ✓; meter-ledger §11 :344-346 (R-c-prime 3-line intake card) ✓; multibind-blast §6 :267 (post-R-c' expected greps) ✓; engine landing text 2082ffb verbatim (menu 17/19 / RB_CANARY_MAX 12 / gx_dl delta-zero / run.sh rc=0 colon form / honesty rows) ✓.

**§4 dead-pattern detail (grep #6):** the pattern `19/19 PASS|verify_failures=0|run.sh rc=0` (a) false-matches the honesty row "19/19 PASS NOT met; verify_failures=0 NOT met" (substring match — negation unreadable), (b) false-matches the gx_dl receipt line "verify_failures=0 — PASS (delta-zero)" (gx_dl binary verify, NOT the menu stats line), (c) never matches the actual engine run.sh row because the engine uses the colon form "run.sh: rc=0" (pattern has a space). Result: 2 lines returned, not empty — the prep's "expect the 3 gate rows MISSING" expectation is unverifiable as written AND wrong on row 3: the engine message genuinely carries `run.sh: rc=0` (colon form). Corrected pattern in RUNBOOK-AMEND-1 below.

## §2 — RUNBOOK-AMEND rows (numbered; append-only to this doc; never edit the prep doc)

**RUNBOOK-AMEND-1** — §4 verification block item 6 + §3.1 "Corrected check command" (same pattern): replace
```bash
git log -1 --format=%B 2082ffb | grep -E '19/19 PASS|verify_failures=0|run.sh rc=0'
```
with
```bash
git log -1 --format=%B 2082ffb | grep -E '19/19 PASS|verify_failures=0|run\.sh:? ?rc=0' | grep -vE 'NOT met|Honesty rows|gx_dl:'
```
Corrected expectation (honest): at 2082ffb expect exactly ONE matching line — the run.sh row (`run.sh: rc=0`, colon form); rows 1 (19/19 PASS) and 2 (menu stats verify_failures=0) MISSING (menu 17/19, verify_failures=1 — honest, sheet-dispute @ 0d27f31). At RC-RESEAT-1 landing (healthy doc): expect all 3 rows (19/19 PASS on the menu line, verify_failures=0 on the menu stats line, run.sh rc=0 colon or space form).

**RUNBOOK-AMEND-2** — §4 block item 6 expectation text: "expect the 3 gate rows MISSING from the engine message" is WRONG on row 3 — run.sh rc=0 IS present (colon form). Correct the expectation to: "expect run.sh rc=0 present (colon form); expect 19/19 PASS and menu-stats verify_failures=0 MISSING (honest 17/19, verify_failures=1)". (The engine message's honesty rows still govern — no gate row may be quoted as live; do NOT dispatch R-c' against 2082ffb.)

## §3 — §3 stamp-block stale-line-number re-count (all 14 runbook rows)

Doc-bottom deltas since prep authoring (append-only; cited lines all above the appends, so all line cites hold):

| Doc | 3c45cf9 → 886f2cf | Delta | Cited lines verified |
|---|---|---|---|
| docs/p3-t3-arm-1.md | 114 → 119 | +5 (cda1128 3-line block) | :3/:5/:11/:13/:26/:56/:103/:105/:107/:112/:114 ✓ |
| docs/p3-t4synth-arm-1.md | 120 → 135 | +15 (064b0e7 3-line + b692adf 10-line block) | :3/:53/:60/:62/:65/:71/:87/:115/:117/:120 ✓ |
| docs/p3-meter-ledger-1.md | 374 → 379 | +5 (95b7364 3-line block) | :215/:270/:274/:276/:288/:296/:306/:307/:310/:311/:321/:325/:327/:337/:344/:345/:346 ✓ |
| docs/p3-supply-ask-consol-2.md | 120 → 125 | +5 (87ff5d5 3-line block) | :5 ✓ |
| docs/p3-rcprime-card-1.md | 77 → 77 | 0 | :3/:16/:18/:26/:37/:45/:63/:70/:72/:75 ✓ |
| docs/p3-wake-cards-45-1.md | 182 → 182 | 0 | :3/:22/:28/:29/:30/:31/:40/:41/:107/:115/:118/:138/:139/:143/:154/:158/:178/:180 ✓ |
| docs/p3-landplan-1.md | 279 → 279 | 0 | :71/:212/:213/:214/:215/:216/:217/:222/:223/:224/:225/:258/:259/:260 ✓ |
| docs/p3-multibind-blast-1.md | 330 → 330 | 0 | :4/:113/:267/:269/:329/:330 ✓ |
| docs/p3-rc-reseat-datum-2.md | 101 → 101 | 0 | :6/:7/:8/:65/:66 ✓ |
| docs/p3-multibind-stop-1.md | 75 → 75 | 0 | :1/:10/:65 ✓ |
| docs/p3-preview-exitcode-1.md | 195 → 195 | 0 | :3/:124/:146 ✓ |
| docs/p3-t78-readjudicate-1.md | 239 → 239 | 0 | :18/:20/:45/:46/:221 ✓ |
| docs/p3-anchor-audit-5b.md | 120 → 120 | 0 | :17/:47 ✓ |
| docs/p3-filemap-tail-1.md | 238 → 238 | 0 | :13/:198/:235 ✓ |

Note: the 7 errata stamps fired since 3c45cf9 (303cb7e/99b5295 STATUS.md ×2, 6b8dd6b/ad02b80 README.md ×2, cda1128/87ff5d5/95b7364/064b0e7 — the 4 runbook-target docs) plus b692adf (P3-T4SYNTH-STAMP-1, 10-line append on t4synth-arm-1.md). STATUS.md/README.md are not runbook targets. Cited lines in the four grown docs all sit above the appended blocks (re-counted same-turn) — line cites hold.

## §4 — Runbook order vs predecessor triggers (§5, 14 rows)

Precondition: RC-RESEAT-1 lands (or owner-escalates the sheet-dispute). NOT met now (§1) — runbook does not fire. All 14 rows are post-RC-RESEAT-1 append-only corrections to 14 distinct files (no file collision, no hard internal dependency).
- Row 3 (t3-arm stamp) must follow RC-RESEAT-1: row 3 fires post-landing ✓ (precondition covers all rows).
- BK/T6a cards follow T2/T3: BK/T6a cards are NOT in the runbook (no stamp for them; wake-cards-45-1 row 2 carries BK/T6a content but its stamp is R-c-trigger/dirt-row correction, not a BK/T6a dispatch) — nothing to re-order ✓.
- Internal order legal: row 6 (landplan) cites ledger §9/§10 (row 5) — row 6 > row 5 ✓; row 2 (wake-cards) cites ledger §10 row 1 (doc exists at HEAD, append-only later — citation is to the doc, not the stamp) ✓; row 3/4/5/14 target docs that already carry append-only errata blocks — double-append is legal append-only but redundant (see per-row verdicts).

## §5 — Per-runbook-row verdicts

| Row | Doc | §3 stamp | Verdict | Why (one line) |
|---|---|---|---|---|
| 1 | docs/p3-rcprime-card-1.md | §3.1 | **AMEND** | cited lines hold (:3/:16/:26/:75/:18/:37/:45/:63/:70/:72 ✓); §3.1 "Corrected check command" uses the dead gate-row pattern — apply RUNBOOK-AMEND-1 + RUNBOOK-AMEND-2; doc unchanged (77L) |
| 2 | docs/p3-wake-cards-45-1.md | §3.2 | **OK** | :22/:28-31/:29/:40-41/:115/:143/:107/:118/:138-139/:154/:158/:3/:178/:180 all match current text (182L); `grep -c '^ M'` + `sed -n '57p'` both work (live 3 / RB_CANARY_MAX 8) |
| 3 | docs/p3-t3-arm-1.md | §3.3 | **AMEND** | :3/:5/:11/:13/:26/:56/:103/:105/:107/:112/:114 hold (119L, bottom +5 via cda1128); §3.3 stamp duplicates the fired P3-ERRATA-STAMP-3 (cda1128) — skip or collapse to a one-line pointer; `grep -c '^ M'` works (live 3) |
| 4 | docs/p3-t4synth-arm-1.md | §3.4 | **AMEND** | :3/:53/:60/:62/:65/:71/:87/:115/:117/:120 hold (135L, bottom +15 via 064b0e7 + b692adf); §3.4 stamp duplicates fired P3-ERRATA-STAMP-7 (064b0e7) + P3-T4SYNTH-STAMP-1 (b692adf) — skip or collapse to a one-line pointer; `grep -n 'define RB_CANARY_MAX'` works (live 57:#define RB_CANARY_MAX 8) |
| 5 | docs/p3-meter-ledger-1.md | §3.5 | **AMEND** | :215/:270/:274/:276/:288/:296/:306-307/:310-311/:321/:325/:327/:337/:344-346 hold (379L, bottom +5 via 95b7364); §3.5 stamp duplicates fired P3-ERRATA-STAMP-5 (95b7364) — skip or collapse to a one-line pointer; `grep -c '^ M'` + `--grep '^P3-RD-MULTIBIND-1'` both work (live 3 / 2082ffb) |
| 6 | docs/p3-landplan-1.md | §3.6 | **OK** | :71/:212-217/:222-225/:258-260 all match current text (279L); `sed -n '57p'` works (live RB_CANARY_MAX 8) |
| 7 | docs/p3-multibind-blast-1.md | §3.7 | **OK** | :4/:113/:267/:269/:329-330 match current text (330L); `--grep '^P3-RD-MULTIBIND-1'` works (live 2082ffb) |
| 8 | docs/p3-rc-reseat-datum-2.md | §3.7 | **OK** | :6-8/:65-66 match current text (101L); `git status --porcelain -- host/` works (live exactly 3 trio paths) |
| 9 | docs/p3-multibind-stop-1.md | §3.7 | **OK** | :1/:10/:65 match current text (75L); `git log -1 --format=%s 0d27f31` works (P3-MULTIBIND-STOP-1) |
| 10 | docs/p3-preview-exitcode-1.md | §3.7 | **OK** | :3/:124/:146 match current text (195L); `git status --porcelain -- host/gx/preview/preview.sh` works (live ` M`) |
| 11 | docs/p3-t78-readjudicate-1.md | §3.7 | **OK** | :18/:20/:45-46/:221 match current text (239L); `git status --porcelain -- host/gx/dl/gx_menu_dl.h` works (live ` M`) |
| 12 | docs/p3-anchor-audit-5b.md | §3.7 | **OK** | :17/:47 match current text (120L); `grep -c 'A88C5A36FCE92E31'` works (live 0) |
| 13 | docs/p3-filemap-tail-1.md | §3.7 | **OK** | :13/:198/:235 match current text (238L); `sed -n '57p'` works (live RB_CANARY_MAX 8) |
| 14 | docs/p3-supply-ask-consol-2.md | §3.7 | **AMEND** | :5 matches current text (125L, bottom +5 via 87ff5d5); §3.7 stamp duplicates fired P3-ERRATA-STAMP-4 (87ff5d5) — skip or collapse to a one-line pointer; `grep -c '^ M'` works (live 3) |

## §6 — Verdict

**NEEDS-TYPING.** The runbook is NOT yet pure-typing at landing day: §4 verification block item 6 (and §3.1's "Corrected check command") carries a dead gate-row grep that cannot distinguish real gate rows from negations or the gx_dl receipt line, and the prep's expectation ("3 gate rows MISSING") is wrong on row 3 (run.sh rc=0 IS present, colon form). Apply RUNBOOK-AMEND-1 + RUNBOOK-AMEND-2 before the runbook fires; rows 1/3/4/5/14 additionally carry double-append redundancy (skip or collapse to one-line pointers — per-row verdicts above). Once the amends are applied and RC-RESEAT-1 lands, the runbook is READY-FOR-LANDING. No appends fired here; RC-RESEAT-1 not landed; no R-c' dispatch against 2082ffb (menu 17/19, 7 MISMATCH rows, verify_failures=1, sheet-dispute @ 0d27f31 — see docs/p3-multibind-stop-1.md).

*Claims==stat: docs/p3-runbook-precheck-1.md (1 file)*
