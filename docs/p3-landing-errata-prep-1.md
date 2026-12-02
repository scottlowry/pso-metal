# P3-LANDING-ERRATA-PREP-1 — pre-typed landing-errata prep (zero-build, docs-only)

Authored at HEAD `9f662b1` (re-resolved same-turn at write; commit-step re-resolved same-turn at commit).
**Mid-lane disclosure:** engine commit **P3-RD-MULTIBIND-1 (`2082ffb`) LANDED mid-lane** — `host/gx/dl/gx_dl.c` / `gx_dl.h` / `gx_dl_metal.m` are no longer dirty (committed); the **trio** (`host/gx/dl/gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh`) is **still-M** (exactly 3 paths, ` M`); **P3-RC-RESEAT-1 NOT landed**. Engine commit message carries **NO 19/19 / verify_failures=0 gate rows** (honest: menu 17/19, 7 MISMATCH rows, verify_failures=1, CA-R3 NOT a true-teeth witness) — see `docs/p3-multibind-stop-1.md` @ `0d27f31`: sheet-dispute, R-c' NOT seated. Every "NOT landed" / "trigger absent" / "5 M" / "3 dirty" literal in the six named docs is therefore **STALE-BY-LANDING** (engine landed) and partially **STALE-BY-STOP** (menu not green). This doc is the prep layer; **no appends to sibling docs** — stamp blocks are pre-typed below and must be appended verbatim only after the relevant landing, one pathspec commit per file.

ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; committed reads `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` ls-tree same-turn, checkout untouched; sibling docs cited read-only, never staged; no -A/amend/push/kanban; Scott Lowry identity.

## §1 — Trio + engine files: what each landing invalidates

| File | Lane | Invalidated literals |
|---|---|---|
| `host/gx/dl/gx_dl.c` · `gx_dl.h` · `gx_dl_metal.m` (engine) | RD-MULTIBIND-1 | "engine clean" / "6 sibling-owned M" / "engine in-flight" / pre-landing engine-state counts (blast §4.6/§6, multibind-stop-1, meter-ledger :274/:276) |
| `host/gx/dl/gx_menu_dl.h` · `gx_menu_driver.cpp` · `host/gx/preview/preview.sh` (trio) | R-c' / P3-RC-RESEAT-1 | "trio still-M" / "3 trio paths" / "R-c payload" / "R-c unlanded" / "trigger absent" / RB_CANARY_MAX 8 / CHECK 8 / spawn 9/8 / A88C5A36 == 0 / menu 13/13 / 17/19 / 14/14 / 5 M / 3 dirty |

## §2 — Literal record: file + line numbers (HEAD `9f662b1`, git show HEAD:docs/...)

### 2.1 Six named docs

**docs/p3-rcprime-card-1.md** (HEAD `f8ee877`-era):
- `:3` "Trigger status at write-step HEAD: **NOT landed**" (`f8ee877`); `:16` "live f8ee877"; `:75` drift watch `f8ee877`.
- `:18` trio still-M "live 3 paths" (VERIFY-NOW-PASSED — still true; engine no longer in status).
- `:26` EXPECTED-AT-LANDING row: `git log -1 --format=%B <RD-MULTIBIND-1 sha> | grep -E '19/19 PASS|verify_failures=0|run.sh rc=0'` — **now verifiable and FAILED** (see §4).
- `:37` baseline-context rows: "RB_CANARY_MAX 8 @:57 · CHECK file-grep 8 · spawn 9 lines/8 calls · A88C5A36FCE92E31 == 0 · menu preview pre-fix 17/19 PASS + verify_failures=1".
- `:45` GOAL line: receipt meters "RB_CANARY_MAX 12 @:57 · CHECK file-grep 9 · spawn 13 lines/12 calls · menu preview 19/19 ..." (EXPECTED-AT-LANDING — do NOT quote as live).
- `:63` T2-handoff "No T2 dispatch is authorized at this HEAD — the trigger has not landed".
- `:70` VERIFY-NOW rows "live at HEAD `f8ee877`"; `:72` baseline rows; `:75` drift watch.

**docs/p3-wake-cards-45-1.md** (HEAD `88edd5c`-era):
- `:3` HEAD `88edd5c`; `:178` "49 rows ... live HEAD 88edd5c"; `:180` drift watch.
- `:22` "`^P3-RC-RESEAT` EXPECTED-AT-LANDING — live 0" (still 0).
- `:28-31` R-c gates: RB_CANARY_MAX 12 / CHECK 9 / spawn 13/12 / A88C5A36 ≥1 — all "live 8/8/9-8/0" EXPECTED-AT-LANDING.
- `:40-41` dirt-errata "`^ M` == 0 — live 0 — VERIFY-NOW-PASSED" — **STALE** (live 3 M: the trio); `:115` and `:143` same pattern ("live 0 — VERIFY-NOW-PASSED").
- `:29` CHECK file-grep 9 "8 = 13/13 legs pre-R-c + 1 chrome-page CHECK = 14/14 legs" — 14/14 family ERRATA (post-R-c truth 19/19).
- `:107` A88C5A36 "expect 1 (chrome-page CHECK = menu 14 era)" — 14/14 era ERRATA.
- `:118` gate rows "menu 14/14 post-R-c" — ERRATA (post-R-c truth 19/19).
- `:138-139` hg3 68 / g9_log 512 EXPECTED-AT-LANDING (live 64/256 — T3 unlanded, still valid).
- `:154` "2 STALE (authoring-time 13-M baseline rows — stale by dirt-errata)".
- `:158` GOAL line "menu 14/14 unchanged" — ERRATA.

**docs/p3-t3-arm-1.md** (HEAD `4826366`-era):
- `:3` HEAD `4826366`; `:5` supersedes `2e7eae8`.
- `:11` Errata E-3 "live at write = **5 M sibling-owned seat-lane payload** (gx_dl.c/gx_dl.h/gx_menu_dl.h/gx_menu_driver.cpp/preview.sh — R-c reseat in-flight...)" — **STALE** (engine landed; trio = 3 M).
- `:13` Errata E-4 "verified LIVE at `4826366`".
- `:26` g9_log[256] == 1 T3-unlanded marker (still true).
- `:56` "menu :57 RB_CANARY_MAX 8 pre-R-c" — **STALE-BY-LANDING** (post-R-c truth 12; engine landed but trio not committed → committed truth 8; do not quote 12 as live).
- `:103` "menu `:57` reads `RB_CANARY_MAX 8` (post-E1 `3f453c7`; R-c unlanded → 12 pending; NEVER a T3 edit)" — **STALE-BY-LANDING**.
- `:105` "live = 5 M sibling-owned seat-lane payload" — **STALE**.
- `:107` needles "ALL count==1 at write-HEAD `4826366`".
- `:112` "T3 PARKED until T2 lands"; `:114` "3 sibling-owned ... now **5 M** live" — **STALE**.

**docs/p3-t4synth-arm-1.md** (HEAD `73e3e83`-era):
- `:3` HEAD `73e3e83`; `:62` "live @`73e3e83`"; `:65` "73e3e83 — record in wake receipt"; `:115` "write-HEAD `73e3e83`"; `:120` "ancestor-of-write-HEAD `73e3e83`".
- `:53` "The three dirty code files (gx_menu_dl.h, gx_menu_driver.cpp, preview.sh) are the R-c seat lane payload" — **STALE** (engine landed; trio still-M; the 3-file count is now correct for the trio but the "dirty" framing was pre-landing).
- `:60` dispatch condition "R-c landed — RB_CANARY_MAX 12" — **STALE-BY-STOP** (R-c' NOT dispatched per stop-datum).
- `:71` "`57:#define RB_CANARY_MAX 8` — R-c-UNLANDED marker (expect 12 post-R-c)" — committed truth 8; EXPECTED-AT-LANDING 12.
- `:87` "`grep -c '^ M' # 3 (gx_menu_dl.h, gx_menu_driver.cpp, preview.sh — R-c lane payload)`" — **STALE framing** (live: 3 M trio only, engine landed).
- `:117` "HEAD `73e3e83`; ... R-c landed — RB_CANARY_MAX 12" / "menu RB_CANARY_MAX 8 (a3-fix-only)" — **STALE-BY-LANDING**.
- `:120` "3 dirty code files = R-c seat lane payload" — **STALE**.

**docs/p3-meter-ledger-1.md** (intake HEAD `73e3e83`):
- `:274` intake HEAD `73e3e83` + "live sibling trio `M host/gx/dl/gx_menu_dl.h` / `M host/gx/dl/gx_menu_driver.cpp` / `M host/gx/preview/preview.sh` = R-c' seat payload" — HEAD stale; trio still-M ✓.
- `:276` "all at `73e3e83`"; `:288` "machine-verified at `73e3e83`".
- `:296` "menu preview HEAD: **13/13** (pre-R-c); post-R-c' target **19/19**" — 13/13 historical; 19/19 EXPECTED-AT-LANDING (not met at engine landing — 17/19 per stop-datum).
- `:306-307` RB_CANARY_MAX 12 @:57 / CHECK 9 — STALE-BY-LANDING (live 8; trio uncommitted → not live).
- `:310-311` "13/13/14/14/17/19 all ERRATA" ✓ (still governs).
- `:321` T3 hg3 68/67 STALE-BY-LANDING (live 64/63 — T3 unlanded, still valid).
- `:325` T6a "menu **14/14 unchanged** — ERRATA" ✓.
- `:327` T4-synth "RB_CANARY_MAX **7** (t4 arm :22) — ERRATA (live 8; post-R-c' 12)" ✓.
- `:344-346` R-c-prime 3-line intake card — **STALE-BY-LANDING**: trigger landed (2082ffb); gates NOT met (17/19, verify_failures=1); "trigger not landed; gates 19/19 PASS · verify_failures=0 · run.sh rc=0" — now contradicted by the actual landing text.
- `:337` menu 19/19 post-R-c' — EXPECTED-AT-LANDING, not met.
- `:215` "Baseline re-verified @`9e937b8`" — historical.
- `:270` "canary 7 ⇒ pre-a3-fix AND pre-R-c" — historical.

**docs/p3-landplan-1.md** (authored `f3fc36a`, wave moved):
- `:212-217` baseline gate meter (hg3 63/63, menu 13/13, driver 42, run.sh 14×EXIT=0, composite c5dbc75d…) — pre-R-c-era baseline.
- `:224` R-c row "menu **14** (+1 two-source chrome-page fnv CHECK ...)" — **STALE-BY-LANDING** (post-R-c truth 19/19 per ledger adjudication §10 row 1).
- `:225` T4 row "menu 14" — ERRATA.
- `:222` T2 row "menu 13" — ERRATA at intake.
- `:225` T4 row "title suite est 10-20" — ERRATA (intake §3: T4→5).
- `:223` T3 row "66 (label 67; 3 new CHECKs)" — ERRATA (TD-FOLD-2: 68/67, 4 CHECKs).
- `:258-260` EV-7 RESOLVED by T4 sheet — still stands.
- `:71` v5 residue — historical.

### 2.2 Other docs naming the trio or engine files (compact)

- **docs/p3-multibind-blast-1.md** — `:4` HEAD `f8ee877`; `:113` "13/13 PASS == HEAD → 19/19 post-R-c'"; `:267` "HEAD: 13/13 PASS ... post-R-c': 19/19 PASS + verify_failures=0"; `:269` RB_CANARY_MAX 12; `:329-330` "evidence: all §1–§6 cites are `git show HEAD:` reads at f8ee877". — **STALE-BY-LANDING** (engine landed; HEAD moved).
- **docs/p3-rc-reseat-datum-2.md** — `:6-8` "the R-c typed trio is ALIVE UNCOMMITTED in the working tree at HEAD `006053b`" — **STALE** (trio still-M; engine landed; HEAD moved); `:65-66` "R-c' reseating (phase B / P3-RC-RESEAT-1) NOT dispatched".
- **docs/p3-multibind-stop-1.md** — `:1` "engine landed; menu sheet-dispute; R-c' NOT seated" — **current truth**; `:10` "menu is 17/19 with 7 MISMATCH rows"; `:65` "R-c' reseat (phase B / P3-RC-RESEAT-1) NOT dispatched". — **current truth**; keep as the canonical post-landing record.
- **docs/p3-preview-exitcode-1.md** — `:3` "sibling in-flight R-c' trio ... uncommitted" — **STALE framing** (trio still-M; engine landed); `:124` "preview.sh is the in-flight R-c' payload path" — **STALE framing**; `:146` "f8ee877 (P3-RC-RESEAT-DATUM-2, HEAD before this write) — 17/19 driver rc=4 run — the errata subject".
- **docs/p3-t78-readjudicate-1.md** — `:18` "R-c NOT landed at live HEAD" — **STALE** (engine landed; R-c' NOT seated); `:20` "t6b-staleness NOT landed"; `:45-46` "menu printf 14/14 → **13/13** (proxy; R-c unlanded)" — **STALE-BY-LANDING** (post-R-c truth 19/19; trio uncommitted → 13/13 committed); `:221` "M host/gx/dl/gx_menu_dl.h (+149, uncommitted)" — trio still-M ✓.
- **docs/p3-anchor-audit-5b.md** — `:17` "menu `A88C5A36` | **0** | CONFIRMED (R-c unlanded)" — **STALE framing** (engine landed; A88C5A36 still 0 — committed gx_menu_driver.cpp); `:47` "t2-arm §1 rows 2–5 R-c-landing gates all UNMET (RC-RESEAT=0, 12=0, CHECK=8, A88C5A36=0)" — **current truth** (gates unmet).
- **docs/p3-filemap-tail-1.md** — `:13` "RB_CANARY_MAX **8** @:57; ... no A88C5A36 / 0.4964 (R-c unlanded)" — **STALE framing** (engine landed; committed truth 8); `:198` "T4 P4/P5 (T3 unlanded cap 256/truth 63; R-c unlanded RB_CANARY_MAX 8) remain FAIL" — **STALE framing**; `:235` "T4/T5/T2 remain unlanded (queue-blocked ... R-c 12-canary ...)" — **current truth**.
- **docs/p3-supply-ask-consol-2.md** — `:5` "6 sibling-owned M files (gx_dl.c / gx_dl.h / gx_dl_metal.m / gx_menu_dl.h / gx_menu_driver.cpp / preview.sh — the live build seat's R-c payload)" — **STALE** (engine landed; trio = 3 M).
- **docs/p3-rd-tree-1.md** — `:176` "Sheet authored against specs, not landed code, for R-b/R-c (both still spec-only at ...)" — historical.
- **docs/p3-t4-presheet-1.md** — `:5` "is SEAT-READY but NOT landed as of this read" — **current truth** (T4 unlanded).

## §3 — Conditional 3-line stamp blocks (ready to append verbatim post-landing)

Each block is **conditional** — append only after the trigger named in the condition fires; do not append on trigger absence. `STAMP-<file>` is a one-line marker line naming the commit that appended it.

### 3.1 docs/p3-rcprime-card-1.md
```
STAMP-RCPRIME-CARD-1 (post-landing): engine landed as 2082ffb (P3-RD-MULTIBIND-1) — the "NOT landed" trigger rows :3/:16/:26/:75 and the "no commit — EXPECTED-AT-LANDING" rows are SUPERSEDED by the actual landing text (menu 17/19, 7 MISMATCH, verify_failures=1, CA-R3 not a true-teeth witness; see docs/p3-multibind-stop-1.md).
Corrected check command: git log -1 --format=%h --grep '^P3-RD-MULTIBIND-1' && git log -1 --format=%B 2082ffb | grep -E '19/19 PASS|verify_failures=0|run.sh rc=0' — expect the 3 gate rows MISSING (honest 17/19, verify_failures=1, "run.sh: rc=0" colon form).
Authoritative re-check one-liner: RC-RESEAT-1 is NOT seated — do NOT dispatch R-c' against 2082ffb; the gates are not met; re-arm at RC-RESEAT-1 landing (or owner-escalate the sheet-dispute).
```

### 3.2 docs/p3-wake-cards-45-1.md
```
STAMP-WAKE-CARDS-45-1 (post-landing): R-c trigger landed as 2082ffb (engine) — the R-c wake card :22/:28-31 "EXPECTED-AT-LANDING" rows are verifiable-but-FAILED; dirt-errata rows :40/:41/:115/:143 "live 0 — VERIFY-NOW-PASSED" are STALE (live 3 M trio).
Corrected check command: git status --porcelain -- host/ | grep -c '^ M' (expect 3 trio paths); git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p' (expect RB_CANARY_MAX 8 — committed; 12 is EXPECTED-AT-LANDING for RC-RESEAT-1).
Authoritative re-check one-liner: R-c' NOT seated (17/19, 7 MISMATCH, sheet-dispute) — T2 wake stays PARKED; the wake-cards' "menu 14/14 post-R-c" rows :118/:158 are ERRATA (post-R-c truth 19/19; ledger §10 row 1).
```

### 3.3 docs/p3-t3-arm-1.md
```
STAMP-T3-ARM-1 (post-landing): engine landed (2082ffb) — the "5 M sibling-owned seat-lane payload" literals :11/:105/:114 are STALE (trio = 3 M; engine committed).
Corrected check command: git status --porcelain -- host/ | grep -c '^ M' (expect 3 trio paths; engine committed at 2082ffb).
Authoritative re-check one-liner: T3 stays PARKED (T2 unlanded); menu :57 RB_CANARY_MAX 8 committed truth (12 is EXPECTED-AT-LANDING for RC-RESEAT-1, not live); hg3 64/63 Δ0; g9_log[256] == 1 marker still live.
```

### 3.4 docs/p3-t4synth-arm-1.md
```
STAMP-T4SYNTH-ARM-1 (post-landing): engine landed (2082ffb) — "3 dirty code files" / "R-c unlanded" framing :53/:87/:117/:120 is STALE (trio = 3 M; engine committed).
Corrected check command: git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -n 'define RB_CANARY_MAX' (expect 57:#define RB_CANARY_MAX 8 — committed; 12 = EXPECTED-AT-LANDING).
Authoritative re-check one-liner: R-c' NOT seated (17/19 sheet-dispute) — T4-synth stays PARKED behind T6a; dispatch condition "R-c landed — RB_CANARY_MAX 12" is NOT satisfied.
```

### 3.5 docs/p3-meter-ledger-1.md
```
STAMP-METER-LEDGER-1 (post-landing): intake HEAD 73e3e83 + "trigger not landed" / "6 sibling-owned M" framing :274/:276/:344-346 is STALE (engine landed at 2082ffb; HEAD moved to 9f662b1).
Corrected check command: git status --porcelain -- host/ | grep -c '^ M' (expect 3 trio paths); git log -1 --format=%h --grep '^P3-RD-MULTIBIND-1' (expect 2082ffb).
Authoritative re-check one-liner: R-c-prime 3-line card :344-346 is SUPERSEDED by the actual landing text (menu 17/19, 7 MISMATCH, verify_failures=1, CA-R3 not true-teeth — docs/p3-multibind-stop-1.md); menu 19/19 / RB_CANARY_MAX 12 / CHECK 9 / spawn 13/12 / A88C5A36 ≥1 are EXPECTED-AT-LANDING for RC-RESEAT-1, never quote as live.
```

### 3.6 docs/p3-landplan-1.md
```
STAMP-LANDPLAN-1 (post-landing): baseline gate meter :212-217 (menu 13/13) and R-c row :224 (menu 14) and T4 row :225 (menu 14) are STALE-BY-LANDING; per ledger §10 row 1 the post-R-c truth is 19/19.
Corrected check command: git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p' (expect RB_CANARY_MAX 8 committed; 12 = EXPECTED-AT-LANDING).
Authoritative re-check one-liner: R-c row :224 and T4 row :225 "menu 14" are ERRATA — post-R-c truth 19/19 (13+4 spawns+1 CHECK); ledger §9/§10 governs.
```

### 3.7 Compact stamps for other docs naming the trio/engine files

**docs/p3-multibind-blast-1.md** (`:4` HEAD f8ee877; `:113`/`:267`/`:269` 13/13 → 19/19; `:329-330` f8ee877 evidence):
```
STAMP-MULTIBIND-BLAST-1 (post-landing): HEAD f8ee877 is historical; engine landed at 2082ffb (menu 17/19, 7 MISMATCH — docs/p3-multibind-stop-1.md).
Corrected check command: git log -1 --format=%h --grep '^P3-RD-MULTIBIND-1' (expect 2082ffb).
Authoritative re-check one-liner: engine battery gx_dl 30/15/120/60/30/verify_failures=0 = PASS delta-zero (quoted in 2082ffb); menu 19/19 is EXPECTED-AT-LANDING for RC-RESEAT-1, not live.
```
**docs/p3-rc-reseat-datum-2.md** (`:6-8` ALIVE UNCOMMITTED trio @006053b):
```
STAMP-RC-RESEAT-DATUM-2 (post-landing): trio still-M (3 paths) at HEAD 9f662b1; engine landed at 2082ffb (menu 17/19).
Corrected check command: git status --porcelain -- host/ (expect EXACTLY the 3 trio paths, all ' M').
Authoritative re-check one-liner: typed trio KEEP UNCOMMITTED (R-c' payload; re-derivable via rc-slice §1c/§1d + prep §1 + datum-1 §4); RC-RESEAT-1 not seated.
```
**docs/p3-multibind-stop-1.md** (`:1`/`:10`/`:65`):
```
STAMP-MULTIBIND-STOP-1 (post-landing): CURRENT TRUTH — engine landed at 2082ffb; menu 17/19, 7 MISMATCH rows, sheet-dispute; R-c' NOT seated.
Corrected check command: git log -1 --format=%s 0d27f31 (expect P3-MULTIBIND-STOP-1).
Authoritative re-check one-liner: this is the canonical post-landing record; do not re-type against it; escalate the sheet-dispute (no want-retype at the seat).
```
**docs/p3-preview-exitcode-1.md** (`:3`/`:124`/`:146`):
```
STAMP-PREVIEW-EXITCODE-1 (post-landing): preview.sh in-flight R-c' payload — trio still-M at HEAD 9f662b1; engine landed at 2082ffb.
Corrected check command: git status --porcelain -- host/gx/preview/preview.sh (expect ' M').
Authoritative re-check one-liner: preview.sh is the R-c' payload path — never touched, never staged; the errata subject (17/19, rc=4) is the same shape the engine landing exposed.
```
**docs/p3-t78-readjudicate-1.md** (`:18`/`:45-46`/`:221`):
```
STAMP-T78-READJUDICATE-1 (post-landing): R-c NOT landed — R-c' NOT seated (17/19 sheet-dispute); engine landed at 2082ffb.
Corrected check command: git status --porcelain -- host/gx/dl/gx_menu_dl.h (expect ' M').
Authoritative re-check one-liner: menu 13/13 committed truth (file-grep 8 naive / 7 call-site); post-R-c truth 19/19; T8a/T8b/T8c stay parked behind T7.
```
**docs/p3-anchor-audit-5b.md** (`:17`/`:47`):
```
STAMP-ANCHOR-AUDIT-5b (post-landing): R-c gates UNMET — RC-RESEAT=0, 12=0, CHECK=8, A88C5A36=0 — STILL TRUE at HEAD 9f662b1 (engine landed, trio uncommitted).
Corrected check command: git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31' (expect 0 — committed).
Authoritative re-check one-liner: R-c-landing gates UNMET; do not advance the chain on the engine landing alone.
```
**docs/p3-filemap-tail-1.md** (`:13`/`:198`/`:235`):
```
STAMP-FILEMAP-TAIL-1 (post-landing): R-c rows stale framing (engine landed at 2082ffb; trio uncommitted).
Corrected check command: git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p' (expect RB_CANARY_MAX 8 committed).
Authoritative re-check one-liner: R-c unlanded/R-c' NOT seated — T4/T5/T2 remain parked; ledger §9/§10 governs.
```
**docs/p3-supply-ask-consol-2.md** (`:5`):
```
STAMP-SUPPLY-ASK-CONSOL-2 (post-landing): "6 sibling-owned M files" STALE — engine landed at 2082ffb; trio = 3 M at HEAD 9f662b1.
Corrected check command: git status --porcelain -- host/ | grep -c '^ M' (expect 3 trio paths).
Authoritative re-check one-liner: consol-2's 6-M intake list is superseded; do not quote 6 as live.
```
**docs/p3-rd-tree-1.md** (`:176`): historical — R-b/R-c spec-only at authoring; no stamp needed.
**docs/p3-t4-presheet-1.md** (`:5`): SEAT-READY but NOT landed — still true; no stamp needed.

## §4 — Exact landing-verification greps (subjects + meter receipt lines)

Expected subjects (both):
- `P3-RD-MULTIBIND-1` — engine (landed: `2082ffb`, verified `git log -1 --format=%h --grep '^P3-RD-MULTIBIND-1'`).
- `P3-RC-RESEAT-1` — the trio (NOT landed: `git log -1 --format=%h --grep '^P3-RC-RESEAT-1'` → EMPTY).

Exact verification block (run at landing HEAD — post RC-RESEAT-1):
```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                              # <L>
git log -1 --format=%h --grep '^P3-RD-MULTIBIND-1'                               # expect 2082ffb (LANDED)
git log -1 --format=%h --grep '^P3-RC-RESEAT-1'                                  # expect non-empty (RC-RESEAT-1 — the trigger); live EMPTY — EXPECTED-AT-LANDING
git log -1 --format=%s | grep -c '^P3-RC-RESEAT'                                 # expect 1 at RC-RESEAT-1 landing (anchored, t2-hunkretype M2); live 0
git status --porcelain -- host/                                                 # expect EXACTLY the 3 trio paths, all ' M' pre-landing / empty post-landing
git log -1 --format=%B 2082ffb | grep -E '19/19 PASS|verify_failures=0|run.sh rc=0'   # expect the 3 gate rows MISSING from the engine message (honest 17/19, verify_failures=1, "run.sh: rc=0" colon form)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'                       # expect RB_CANARY_MAX 12 at RC-RESEAT-1 landing (live 8 committed)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('                   # expect 9 (live 8)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'spawn_canary('            # expect 13 lines / 12 calls (live 9 / 8)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'         # expect >=1 (live 0)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('                   # expect 42 UNMOVED (live 42)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('                 # expect 64 UNMOVED (live 64)
git ls-tree HEAD external/pso-decomp                                            # expect 8369a016f…
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                     # expect 93f0e5fa
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'     # expect 4 (trio-capture pins)
```

Meter receipt lines (quoted via `git show HEAD:docs/...` — never from memory):
- **rcprime §1 :31-33** (gate rows, quote-verbatim at landing; the RD-MULTIBIND-1 message MUST carry): "1. `19/19 PASS` (menu preview, post-fix truth — `== gx_menu R-a+R-b+R-c: 19/19 PASS ==`); 2. `verify_failures=0` (stats line, post-fix); 3. `run.sh rc=0` (`host/bringup/run.sh`, same-run)."
- **rcprime §2 :45** (R-c' receipt message meters — all live at landing): "RB_CANARY_MAX 12 @:57 · CHECK file-grep 9 (8 pre-R-c + 1 chrome-page fnv CHECK = 19/19 legs) · spawn 13 lines/12 calls (1 sig + 12 calls; ids 1–12, ids 9–12 = CA-R1..4) · menu preview 19/19 (13+4 spawns+1 CHECK — wake-cards' '14/14' = pre-R-c E2-world preview count; errata cite datum §3 item 3) · driver 42/41 UNMOVED (42 naive / 41 call-site) · hg3 64/63 UNMOVED (64 label / 63 truth) · trio-capture STABLE declaration (composite c5dbc75d…/18011 B · capture d5ede9bb…/29799 B · canvas 0da56e92…/12082 B — untouched) · waiver 93f0e5fa (v8-batch only) · gitlink 8369a016f (MUST-NOT move)".
- **meter-ledger §11 :344-346** (R-c-prime 3-line intake card, quoted verbatim): "**R-c-prime (R-c' / RD-MULTIBIND-1)** — trigger not landed; gates: `19/19 PASS` · `verify_failures=0` · `run.sh rc=0` (rcprime §1). Line 2: `RB_CANARY_MAX 12 @:57` · `CHECK file-grep 9` · `spawn 13 lines/12 calls` · `A88C5A36FCE92E31 ≥1` · stats `dl_calls=3 verts=100 tris=50 vtxdesc=3 verify_failures=0`. Line 3: driver 42/41 UNMOVED · hg3 64/63 UNMOVED · trio-capture pins STABLE · waiver 93f0e5fa · gitlink 8369a016f. Live baseline (8/8/9/0/17-19) is stale — never quote as truth."
- **multibind-blast §6 :267** (post-R-c' expected greps, quoted verbatim): "HEAD: \"== gx_menu R-a+R-b: 13/13 PASS ==\", \"vtxdesc_cmds=3 dl_calls=2 clrpos_flushes=0 verts=40 tris=20 presented=1 verify_failures=0\", post-R-c': \"19/19 PASS\" + \"vtxdesc_cmds=3 dl_calls=3 verts=100 tris=50 presented=1 verify_failures=0\" (driver rc=0)".
- **Actual engine landing text** (2082ffb, quoted verbatim): "menu: 17/19 PASS (13 builders/fnv + 4 canary spawns + 1 ±0 readback + 1 stats law; 7 MISMATCH rows, verify_failures=1) — NOT 19/19; see docs/p3-multibind-stop-1.md (sheet-dispute, not a regression)" / "RB_CANARY_MAX 12" / "gx_dl: 30 frames, 15 dl_calls, verts=120 tris=60, presented=30, verify_failures=0 — PASS (delta-zero)" / "run.sh: rc=0, 15 EXIT=0 greps (hg3_input double-echoes; 14 distinct legs), BRINGUP GREEN" / "Honesty rows (NOT the gate rows): 19/19 PASS NOT met; verify_failures=0 NOT met; 0 MISMATCH rows NOT met; CA-R3 true-teeth witness NOT verified. Do NOT dispatch R-c' against this commit."

## §5 — POST-LANDING RUNBOOK (order of stamp commits; one pathspec commit per file)

Precondition: RC-RESEAT-1 lands (or owner-escalates the sheet-dispute). **Do not append on trigger absence.** One `git add -- <file> && git commit -m '<receipt message>' -- <file>` per file — explicit pathspec, never -A, never amend, never push.

1. docs/p3-rcprime-card-1.md — STAMP-RCPRIME-CARD-1 (§3.1)
2. docs/p3-wake-cards-45-1.md — STAMP-WAKE-CARDS-45-1 (§3.2)
3. docs/p3-t3-arm-1.md — STAMP-T3-ARM-1 (§3.3)
4. docs/p3-t4synth-arm-1.md — STAMP-T4SYNTH-ARM-1 (§3.4)
5. docs/p3-meter-ledger-1.md — STAMP-METER-LEDGER-1 (§3.5)
6. docs/p3-landplan-1.md — STAMP-LANDPLAN-1 (§3.6)
7. docs/p3-multibind-blast-1.md — STAMP-MULTIBIND-BLAST-1 (§3.7)
8. docs/p3-rc-reseat-datum-2.md — STAMP-RC-RESEAT-DATUM-2 (§3.7)
9. docs/p3-multibind-stop-1.md — STAMP-MULTIBIND-STOP-1 (§3.7)
10. docs/p3-preview-exitcode-1.md — STAMP-PREVIEW-EXITCODE-1 (§3.7)
11. docs/p3-t78-readjudicate-1.md — STAMP-T78-READJUDICATE-1 (§3.7)
12. docs/p3-anchor-audit-5b.md — STAMP-ANCHOR-AUDIT-5b (§3.7)
13. docs/p3-filemap-tail-1.md — STAMP-FILEMAP-TAIL-1 (§3.7)
14. docs/p3-supply-ask-consol-2.md — STAMP-SUPPLY-ASK-CONSOL-2 (§3.7)

(docs/p3-rd-tree-1.md and docs/p3-t4-presheet-1.md need no stamp — historical/current-truth.)

Receipt-message grammar per stamp commit: `P3-LANDING-ERRATA-STAMP-1 (docs only, own-path explicit pathspec, ZERO-BUILD; HEAD <write-sha> re-resolved same-turn; sibling trio NEVER read/staged/touched; submodule 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity): <file> — <stamp summary>. Claims==stat: <file> (1 file)`.

## §6 — Verdict

**PREP-READY — NO APPENDS.** All literals recorded (§2), stamps pre-typed (§3), verification greps exact (§4), runbook ordered (§5). **Do NOT dispatch R-c' against 2082ffb** — the engine landed with the gates NOT met (menu 17/19, 7 MISMATCH rows, verify_failures=1, CA-R3 not a true-teeth witness; see docs/p3-multibind-stop-1.md). The six named docs are stale-by-landing; the stamp commits are the only legal way to correct them, one file per commit, after the trigger fires. No build, no push, no kanban, no appends to sibling docs.

*Claims==stat: docs/p3-landing-errata-prep-1.md (1 file)*

## §7 — AMEND-FOLD (2026-12-02) — RUNBOOK-AMEND-1/2 folded from precheck f721b02

Source: `docs/p3-runbook-precheck-1.md` @ `f721b02` (RUNBOOK-AMEND-1/2 + §5 per-row verdicts). Append-only fold; landed text untouched. Fired-stamp shas re-verified same-turn as ancestors of HEAD `2c6f58e` (git merge-base --is-ancestor).

### Corrected §4 grep #6 pattern (verbatim, RUNBOOK-AMEND-1 — replaces the dead gate-row pattern)
```bash
git log -1 --format=%B 2082ffb | grep -E '19/19 PASS|verify_failures=0|run\.sh:? ?rc=0' | grep -vE 'NOT met|Honesty rows|gx_dl:'
```
(The old pattern `19/19 PASS|verify_failures=0|run.sh rc=0` false-matches the honesty row "19/19 PASS NOT met; verify_failures=0 NOT met" and the gx_dl receipt line "verify_failures=0 — PASS (delta-zero)", and never matches the engine's colon-form `run.sh: rc=0`.)

### Corrected expectation line (RUNBOOK-AMEND-2)
"expect run.sh rc=0 present (colon form); expect 19/19 PASS and menu-stats verify_failures=0 MISSING (honest 17/19, verify_failures=1)" — at 2082ffb expect exactly ONE matching line (the run.sh row, colon form); rows 1/2 MISSING. At RC-RESEAT-1 landing (healthy doc): expect all 3 rows (19/19 PASS on the menu line, verify_failures=0 on the menu stats line, run.sh rc=0 colon or space form).

### Per-row collapse pointers (stamps already fired — skip or collapse to one-line pointer; do NOT re-append §3.3/§3.4/§3.5/§3.7)
- Row 3 (docs/p3-t3-arm-1.md, §3.3): fired **P3-ERRATA-STAMP-3 = cda1128** — collapse to one-line pointer; no re-append.
- Row 4 (docs/p3-t4synth-arm-1.md, §3.4): fired **P3-ERRATA-STAMP-7 = 064b0e7** + **P3-T4SYNTH-STAMP-1 = b692adf** — collapse to one-line pointer; no re-append.
- Row 5 (docs/p3-meter-ledger-1.md, §3.5): fired **P3-ERRATA-STAMP-5 = 95b7364** — collapse to one-line pointer; no re-append.
- Row 14 (docs/p3-supply-ask-consol-2.md, §3.7): fired **P3-ERRATA-STAMP-4 = 87ff5d5** — collapse to one-line pointer; no re-append.

Landing-day typing consumes this doc directly: apply the corrected grep #6 pattern + expectation above; rows 3/4/5/14 are already stamped (pointers only); rows 1/2/6–13 unchanged per precheck §5.
