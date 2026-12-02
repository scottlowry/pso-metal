# P3-RC-T2-ARM-REFRESH-1 — live-HEAD re-verify of rc-arm (10ee3ac) §1–§2 and t2-arm (25ed29d) §1–§2 (pre-a3-fix)

Scope: R-c arm card (`docs/p3-rc-arm-1.md` @`10ee3ac`) and T2 arm card (`docs/p3-t2-arm-1.md` @`25ed29d`) — every verify-command and needle in §1–§2 re-run against live HEAD. Read-only; ZERO-BUILD; committed reads via `git show HEAD:` only; submodule `8369a016f` detached (ls-tree only, checkout never read); working tree never read as source. Write-step HEAD `98aa432`; commit-step HEAD `fa0d32f` (re-resolved same-turn at commit step) — **drift disclosure**: HEAD moved 98aa432 → 7b8cd6c → 2772a0e during the lane (docs-only sibling commits: SECTION9-FILL-TRACKER-1 7b8cd6c, RACE-ERRATA-2-APPEND 2772a0e — zero code delta), and the a3-fix seat is typing **in flight** in the shared working tree (`host/gx/dl/gx_logo_clut.h` + `host/gx/dl/gx_menu_driver.cpp` modified, `docs/p3-t9a-arm-1.md` staged — sibling's, never read or staged here). Every committed-read absolute re-verified IDENTICAL at 2772a0e (driver 42/41/1780, menu :57 RB_CANARY_MAX 7/453 L/CHECK 8/spawn 8/A88C5A36 0, 0.4964 0, oldpol 0, waiver 93f0e5fa, gitlink 8369a016f, trio grep 4 + rows byte-exact, A3FIX subject 0, RC-RESEAT subject 0). a3-fix E1 **LANDED mid-lane** at 3f453c7 (menu :57 RB_CANARY_MAX 7→8, spawn_canary 8→9, oldpol 0→4, menu wc 453→471, :454 wording '8 T cells', driver 42/41/1780 UNCHANGED); E2 (driver +7 comment insert at :919, 0.4964 needle, TI 0.2625/CANARY 0.6851 prints) is **IN FLIGHT / NOT LANDED** at commit-step HEAD — `0.4964` grep == 0, driver wc still 1780, driver CHECK still 42. **THIS DOC IS A PARTIAL COMMIT** (30-min cap): the pre-E1 §1–§2 absolutes were re-verified at 98aa432/2772a0e (below); the post-E1 snapshot was taken at 9b784d2 (pre-commit re-verify; commit-step HEAD is fa0d32f); rows NOT re-verified at commit-step HEAD are listed in §10 NOT-READY rows. Nothing in this doc authorizes dispatch.

## 1. rc-arm §1 (a3-fix landing verify — all rows are landing-time gates; live HEAD is pre-landing)

| # | command (as written) | live value @2772a0e (HEAD) | verdict |
|---|---|---|---|
| 1 | `git rev-parse --short HEAD` | `2772a0e` | informational |
| 2 | `git log -1 --format=%s \| grep -c 'A3FIX'` | **0** | WILL-CHANGE-ON-a3fix-LANDING — expect 1 at landing (E2 grammar, fe104dc §7); live 0 = unlanded → rc-arm §4 row 1 (R-c PARKED, queue posture 5913b8b §1 branch F) |
| 3 | `git log -1 --format=%B \| grep -cE '0\\.2625\\|0\\.6851'` | **0** | WILL-CHANGE-ON-a3fix-LANDING — expect 2 at landing (E2 receipt values TI 0.2625 / CANARY 0.6851, 4dp; C6 baseline) |
| 4 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` | `#define RB_CANARY_MAX 7` | WILL-CHANGE-ON-a3fix-LANDING — C1 (`RB_CANARY_MAX` 7→8, in-place :57 edit, same line count); expect 8 at landing; live 7 = E1 unlanded (11/12 = R-c-first order break → STOP) |
| 5 | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | **42** | STILL-HOLDS — C5 (comment-only +7 insert; CHECK count STAYS 42, absolutes §1/§2) |
| 6 | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -cE '^\\s*CHECK\\('` | **41** | STILL-HOLDS — call-site-anchored 41 (CA-A3-1); ≠42/41 → stop-5 |
| 7 | `git show HEAD:docs/p2-seq9-datum-1.md \| grep -cE 'c5dbc75d\\|d5ede9bb\\|0da56e92'` | **4** | STILL-HOLDS — ≥3 trio rows (absolutes §2 zero-pin-move promise; C8 docs-only) |
| 8 | `sed -n '161,163p'` trio rows | composite `c5dbc75d…`/18011 B · capture `d5ede9bb…`/29799 B · canvas `0da56e92…`/12082 B | STILL-HOLDS — byte-exact re-read live (sed output matches the card's expectation) |
| 9 | `git log -1 --format=%B \| grep -cE 'c5dbc75d\\|d5ede9bb\\|0da56e92'` | **0** | WILL-CHANGE-ON-a3fix-LANDING — expect ≥1 (zero-pin-move declaration in landing msg; trio STABLE through a3-fix per p3-a3-fix-1 §4 STAYS :194/:241); moved sha without declaration → §4 row 4 |

Deviation rule (E2 actual prints vs 0.2625/0.6851, >0.005 either leg): unverifiable pre-landing — no E2 print exists at live HEAD (see §2 row for 0.4964).

## 2. rc-arm §2 (prior state)

| # | row | live value @2772a0e (HEAD) | verdict |
|---|---|---|---|
| 1 | `git merge-base --is-ancestor f82e564 HEAD` | **YES** | STILL-HOLDS — REPIN-V11-SEAT landed; f82e564 ancestor-verified same-turn |
| 2 | `:57` reads `RB_CANARY_MAX 7`; `0.4964` grep == 0 | `:57` = 7; `grep -c '0.4964'` = **0** | STILL-HOLDS (pre-E1/pre-E2) — both absolutes confirmed; `0.4964` == 0 is the pre-E2 state, NOT a stale row. WILL-CHANGE-ON-a3fix-LANDING: C6/E2 → `0.4964` ≥1 post-E2 (rc-seat-brief P7 GO-branch) |
| 3 | `git status --porcelain \| grep -c '^ M'` == 0 | **0** at write-step HEAD 98aa432 (HEAD-committed state); **5 modified + 1 staged in the shared working tree at commit-step HEAD fa0d32f** — sibling in-flight a3-fix hunks (`gx_logo_clut.h`, `gx_menu_driver.cpp`, `docs/p2-seq9-datum-1.md`, `docs/p3-rc-prep-1.md`, `docs/p3-rd-tree-1.md` modified; `docs/p3-t9a-arm-1.md` staged) — never read, never staged here | STILL-HOLDS as a committed-state claim (f82e564 landed the 13); **drift caveat**: the 0-dirt baseline is a write-time/HEAD-relative claim, not a commit-step working-tree claim — at commit-step HEAD the shared tree carries the sibling a3-fix seat's in-flight hunks (do not read as source) |
| 4 | untracked = 5 `build/` dirs + live sibling in-flight `docs/p3-t9b-seat-brief-1.md` | 5 `build/` dirs (bringup, gxdl, gxwindow, input, vi_branch) + `scratch/` + 3 sibling docs in flight (`docs/p3-432-prescreen-1.md`, `docs/p3-canary-ladder-1.md`, `docs/p3-intake-gap-1.md`); `docs/p3-t9b-seat-brief-1.md` **committed** (2c22284) | STALE-NOW — the named in-flight sibling file is no longer in-flight; untracked-set composition drifted (see errata row E-1) |
| 5 | menu file `CHECK(` == 8 = menu legs 13/13 pre-R-c | **8** | STILL-HOLDS — 13 legs pre-R-c (meter = run.sh printf, file grep ≠ meter, ledger §0) |
| 6 | STALE-ROW FLAG: seat4/seat5-era "expect 13 M dirt" rows stale — expect 0 M post-f82e564; incl rc-seat-brief (6c4dbda) preamble "13 dirty v6 files … as found" | confirmed — see §4 | STILL-HOLDS (flag true; see §4 errata) |

## 3. t2-arm §1 (R-c landing verify — landing-time gates; live HEAD is pre-R-c)

| # | command (as written) | live value @2772a0e (HEAD) | verdict |
|---|---|---|---|
| 1 | `git rev-parse --short HEAD` | `2772a0e` | informational |
| 2 | `git log -1 --format=%s \| grep -c 'RC-RESEAT'` | **0** | WILL-CHANGE-ON-R-c-LANDING — expect 1 at R-c landing (P3-RC-RESEAT-1 grammar, 6c4dbda §7 skeleton); §4 row 1. Fallback `git log --oneline -30 \| grep -m1 -iE 'P3-RC-SEAT\\|R-C.*SEAT'` is **STALE-NOW** — the `-i 'R-C.*SEAT'` pattern matches any arm-card doc commit whose message contains "r-c" and "seat" anywhere (live: returns 877ce8e P3-T6A-ARM-1, NOT an R-c landing) → do NOT use the fallback at wake; use the subject-only grep (errata row E-3b) |
| 3 | `grep -cF '#define RB_CANARY_MAX 12'` | **0** | WILL-CHANGE-ON-R-c-LANDING — P6 content gate == 1 at landing; live 0 (a3-fix alone = 8 ⇒ R-c unlanded ⇒ §4 row 1) |
| 4 | `grep -c 'CHECK('` (menu) | **8** | WILL-CHANGE-ON-R-c-LANDING — expect 9 at landing (R-c adds the +1 chrome-page fnv CHECK; pre-R-c post-E1 = 8 per C2/C7 — no CHECK added by a3-fix); live 8 = 13/13 legs pre-R-c |
| 5 | `grep -cF 'A88C5A36'` (menu) | **0** | WILL-CHANGE-ON-R-c-LANDING — expect ≥1 at landing (P7 paste proxy; page-anchor CHECK absent pre-R-c); ==0 → §4 row 1 |
| 6 | driver `grep -c 'CHECK('` | **42** | STILL-HOLDS — driver UNMOVED by R-c (rc brief §5 Δ0 / MUST-NOT; C5 +7 comment lines, count STAYS 42) |
| 7 | driver `grep -cE '^\\s*CHECK\\('` | **41** | STILL-HOLDS — CA-A3-1 call-site-anchored; ≠42/41 → STOP |
| 8 | trio doc-row `sed -n '161,163p'` | composite `c5dbc75d…`/18011 B · capture `d5ede9bb…`/29799 B · canvas `0da56e92…`/12082 B | STILL-HOLDS — byte-exact re-read live |
| 9 | `git log -1 --format=%B \| grep -cE 'c5dbc75d\\|d5ede9bb\\|0da56e92'` | **0** | WILL-CHANGE-ON-R-c-LANDING — rc brief declares ZERO legitimate trio moves (§6 stop-8 MUST-NOT pins); any move must be explicitly named in the landing msg; moved sha without declaration → §4 row 3 |
| 10 | `cut -c1-8` waiver-header.sha256 | **93f0e5fa** | STILL-HOLDS — STABLE (full `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`); d4382fcd → v8-batch unlanded; any other → waiver law §6 STOP |

## 4. t2-arm §2 (prior state)

| # | row | live value @2772a0e (HEAD) | verdict |
|---|---|---|---|
| 1 | `git merge-base --is-ancestor f82e564 HEAD` | **YES** | STILL-HOLDS |
| 2 | a3-fix landing grep `git log --oneline \| grep -m1 -E 'P3-A3FIX-E[12]'` (fe104dc §7 grammar; rc-arm-1 §1 row-2 'A3FIX' subject grep suffices) | **returns `25ed29d`** (t2-arm's own commit body contains "P3-A3FIX-E1/E2") | STALE-NOW — false-positive landing signal: the grep matches the t2-arm doc commit's own message, NOT an a3-fix landing. Correct landing-time check = rc-arm §1 row-2 (subject-only, `git log -1 --format=%s \| grep -c 'A3FIX'`) → 0 = UNLANDED. Errata row E-2 |
| 3 | `:57` reads `RB_CANARY_MAX 7`, `A88C5A36` grep == 0 | `:57` = 7; `A88C5A36` == 0 | STILL-HOLDS — both absolutes confirmed; a3-fix + R-c UNLANDED |
| 4 | 0-dirt baseline `git status --porcelain \| grep -c '^ M'` == 0 | **0** at write-step HEAD 98aa432 (committed state); **5 modified + 1 staged at commit-step HEAD fa0d32f** — sibling in-flight a3-fix hunks (same set as rc-arm §2 row 3), never read/staged here | STILL-HOLDS as a committed-state claim; drift caveat at commit-step HEAD (working tree carries sibling hunks — do not read as source) |
| 5 | untracked `??` = 5 `build/` dirs + live sibling docs in flight | 5 `build/` dirs + `scratch/` + 3 sibling docs in flight (`docs/p3-432-prescreen-1.md`, `docs/p3-canary-ladder-1.md`, `docs/p3-intake-gap-1.md`) | STILL-HOLDS in shape (5 build dirs + sibling docs in flight); file-set composition drifted since write (t9b-seat-brief committed; t6a/t6b/t8 arm docs committed; the 3 docs above are the live in-flight set) — see errata E-1 |
| 6 | `git ls-tree HEAD external/pso-decomp` == `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | **identical** | STILL-HOLDS — gitlink unchanged, checkout untouched |
| 7 | double-dispatch anomaly row: R-c landed with zero A3FIX rows in history ⇒ STOP-escalate | not applicable — R-c unlanded (RC-RESEAT == 0) AND a3-fix unlanded (A3FIX subject == 0) | STILL-HOLDS (row correctly unexercised; no anomaly) |

## 5. Stale-row flag confirmation + expect-13-M / d4382fcd sweep (both cards)

**rc-arm §2 STALE-ROW FLAG — CONFIRMED TRUE.** Sweep of every expect-13-M row in the two cards' bodies:
- rc-arm line 26 (the flag itself) — current, TRUE. Live `git status --porcelain | grep -c '^ M'` == 0.
- rc-arm line 25 — "the 13 seat4-era dirty v6 files committed in `f82e564` (34 files changed)" — TRUE (f82e564 = REPIN-V11-SEAT, landed).
- rc-arm line 24 — "menu file `CHECK(` == 8 = menu legs 13/13 pre-R-c" — TRUE (13/13 = legs, not dirt; live 8).
- rc-arm line 30 (§3) — wake-pack R-c rows cite (`docs/p3-wake-pack-1.md` §"Seat 3 — R-c reseat" :137–144) — live file: Seat 3 section begins at line 137, key gate/arm-condition rows present at :139–144 — TRUE (cites line-anchored; re-grep needle-not-line).
- t2-arm line 24 — "0-dirt baseline … the 'expect 13 M' rows are stale" — TRUE at write-step HEAD 98aa432 (live 0 M; authoritative command per acaa1ca dirt-errata); at commit-step HEAD fa0d32f the shared working tree carries sibling a3-fix in-flight hunks (5 M + 1 A) — do not read as source |
- t2-arm line 11 — menu `CHECK(` == 9 post-R-c (8 pre-R-c) — TRUE (not a 13-M row; leg-count).
- t2-arm line 17 — waiver row `expect 93f0e5fa STABLE; d4382fcd => v8-batch unlanded` — TRUE and live-confirmed: `cut -c1-8` == `93f0e5fa`. The d4382fcd branch is a FAIL-branch row (not a stale row); no d4382fcd value survives as an expect row.
- t2-arm line 25 — gitlink — TRUE.
- rc-seat-brief 6c4dbda preamble (line 8): "working tree never read (13 dirty v6 files + live sibling v8/v9 dirt as found)" — **STALE as written** (13 dirties landed in f82e564); the live file carries the DIRT-STATE ERRATA appended at 935b38a: "rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0. Stale rows in this file: L8." — **the 935b38a errata explicitly names L8 as the stale row and re-reads it as 0-M** — the flag in rc-arm §2 is confirmed and the errata covers the exact preamble row the flag cites.
- t2-seat-brief 49c7d30 — no expect-13-M rows (grep found only the waiver P4 row line 33 and conditional C3 row line 95 — both FAIL-branch rows, both current).
- Wake-pack rows 3–4 (Seat 3 / Seat 4) — no expect-13-M rows (Seat 3 :141–144 and Seat 4 arm-condition rows re-verified, §6 below).
- **No expect-13-M row survives as an affirmative expectation in either card** — the only surviving occurrences are (a) the stale-row flags themselves, (b) FAIL-branch/stale-row citations (d4382fcd, 13 dirties), and (c) the 935b38a/acaa1ca errata re-reads.

**d4382fcd sweep — no live-expect row.** Surviving occurrences: t2-arm line 17 (FAIL-branch), t2-seat-brief P4 (FAIL-branch) + §8 C3 (conditional re-read), rc-seat-brief §6.3 (waiver law §3/§8 — 93f0e5fa only, else Scott OK). Live waiver == 93f0e5fa; d4382fcd appears only as a STOP-branch sentinel. **Errata row E-3:** rc-arm §1 row-4 cites `RB_CANARY_MAX 7` as the pre-E1 absolute — that is the CORRECT live value; no d4382fcd row in rc-arm.

## 6. Wake-pack rows 3–4 (Seat 3 — R-c reseat :137–144; Seat 4 — T2 FULL :173–~207)

- **Seat 3 arm condition** (`docs/p3-wake-pack-1.md` :141): "a3-fix E1+E2 landed: menu `:57` = `RB_CANARY_MAX 8`, `oldpol` ≥1, `0.4964` ≥1. STOP-branch (any fail) = stop-datum only." — **ALL THREE FAIL at live HEAD** (`:57` = 7; `oldpol` grep = 0; `0.4964` grep = 0) → STOP-branch → R-c stays parked; do NOT dispatch. Governing cite `6c4dbda` (ancestor YES), ruling `ca63288` CLEAR (ancestor YES).
- **Seat 3 key gate** (:143): "menu 14/14 post-landing; driver CHECK 42 MUST-NOT; spawn +4 after :397 post-E1 re-anchor (needle-not-line)" — driver 42 ✓ live; spawn +4 is post-E1 expectation (C2: +1 line, re-anchor by needle at seat).
- **Seat 4 arm condition** (:176): "R-c landed (`RB_CANARY_MAX 12` ==1, `A88C5A36` paste proxy ≥1) + synth pair present on disk (ABSENT ⇒ STOP, never fabricate)" — **R-c gate FAILS at live HEAD** (`RB_CANARY_MAX 12` grep = 0; `A88C5A36` grep = 0; `RC-RESEAT` subject grep = 0); synth pair **PRESENT** (`title_synth.gvm` 65606 B + `title_synth.slices.json` 607 B, existence only, no bytes printed) → chain halts at R-c; T2 stays PARKED. Governing cite `49c7d30` (ancestor YES, latest row for the path), t2-consolidate `acaa1ca` (ancestor YES, latest row for that path).

## 7. Authorities re-resolved at live HEAD (re-resolve-at-wake duty)

| authority | write-time sha (cards) | live latest row @2772a0e | verdict |
|---|---|---|---|
| rc-arm brief (rc-seat-brief) | 6c4dbda (preamble) | **935b38a** (DIRT-ERRATA stamp) | moved — 935b38a supersedes 6c4dbda preamble; both ancestors YES; card's §3 cite of 6c4dbda = stale pre-errata row, use 935b38a at wake |
| t2-arm brief (t2-seat-brief) | 49c7d30 | **49c7d30** (unchanged) | STILL-HOLDS |
| t2-arm consolidate | acaa1ca | **acaa1ca** (unchanged) | STILL-HOLDS |
| t2-arm §4 row 1 dispose target | 7280ea3 | **7280ea9** (rc-consolidate DIRT-ERRATA stamp) | STALE-NOW — 7280ea3 is NOT a valid object at live HEAD (`git cat-file` fatal); the card's cites-list "7280ea3 YES" and §4 row 1 both rotted |
| wake-pack Seat 3 / Seat 4 | :137–144 / :173–207 | :137 / :173 (unchanged) | STILL-HOLDS |

## 8. Errata rows (live values, not carried silently)

- **E-1** (rc-arm §2 + t2-arm §2 untracked-set composition): live untracked at 2772a0e = 5 `build/` dirs + `scratch/` + 3 sibling docs in flight (`docs/p3-432-prescreen-1.md`, `docs/p3-canary-ladder-1.md`, `docs/p3-intake-gap-1.md`); `docs/p3-t9b-seat-brief-1.md` is committed (2c22284); the t6a/t6b/t8 arm docs are committed; rc-arm's §2 untracked claim (t9b in-flight) is stale; t2-arm's "5 build/ dirs + live sibling docs in flight" holds in shape only.
- **E-2** (t2-arm §2 a3-fix landing grep): `git log --oneline | grep -m1 -E 'P3-A3FIX-E[12]'` returns **25ed29d** (the t2-arm commit's own message) — false-positive; the subject-only check (rc-arm §1 row-2) returns 0 = UNLANDED. Use rc-arm §1 row-2 as the landing-time gate.
- **E-3** (t2-arm cites + §4 row 1): `7280ea3` is not a valid object at live HEAD; live rc-consolidate latest = `7280ea9` (dirt-errata stamp). Update the cite at wake.
- **E-3b** (t2-arm §1 row-2 fallback pattern): `git log --oneline -30 | grep -m1 -iE 'P3-RC-SEAT|R-C.*SEAT'` returns `877ce8e` (P3-T6A-ARM-1, sibling arm-card commit) at live HEAD — the loose `-i 'R-C.*SEAT'` matches any message containing "r-c" and "seat" anywhere in the line, not an R-c landing. Use the subject-only grep `git log -1 --format=%s | grep -c 'RC-RESEAT'` (live 0 = unlanded). Same class as errata E-2.
- **E-4** (rc-arm §3 cite): §3 cites wake-pack R-c rows :137–144 and `6c4dbda` verbatim; at wake use 935b38a (errata supersedes preamble) and keep ca63288 CLEAR ruling.
- **E-5** (informational): rc-arm §1 row-2 and t2-arm §1 row-2 are landing-time gates — at live HEAD both correctly return 0 (both seats unlanded); the wake receipt must record this as the expected parked state, not a defect.

## 9. Verdict

Both cards are **armed and waiting, post-E1/pre-E2, with the a3-fix seat landing in flight**. **THIS DOC IS PARTIAL — see §10 NOT-READY rows.** Pre-E1 absolutes re-verified STILL-HOLDS at 98aa432/2772a0e: driver 42/41/1780 L, trio doc rows byte-exact (4 matches), waiver `93f0e5fa`, gitlink `8369a016f`, f82e564 ancestor YES. Post-E1 snapshot at 9b784d2 (pre-commit re-verify; commit-step HEAD is fa0d32f) (a3-fix E1 landed at 3f453c7): driver 42/41/1780 L UNCHANGED (C5 comment-only, not landed — 0.4964 == 0, wc 1780); menu `:57` = `RB_CANARY_MAX 8` (C1 landed), 471 L, `CHECK(` 8 (C2/C7, no CHECK added), `spawn_canary(` 9 (C2 landed), `oldpol` 4 (C3 landed), `:454` wording '8 T cells (3 gray stems + 5 white)' (C7 landed), `A88C5A36` 0 (R-c absent), trio rows byte-exact (4 matches), waiver `93f0e5fa`, gitlink `8369a016f`, 0 M dirt at 98aa432 (commit-step working tree carries sibling E2 work in flight — never read as source). **R-c (Seat 3) is PARKED on the E2 leg**: arm condition (:57==8 ✓, oldpol ≥1 ✓, 0.4964 ≥1 ✗) — STOP-branch per wake-pack row 3 / rc-seat-brief P7; do NOT dispatch. **T2 (Seat 4) is PARKED behind R-c**: RB_CANARY_MAX 12 == 0, A88C5A36 == 0, RC-RESEAT subject == 0. Synth pair present (path-class only, no bytes). The STALE-NOW rows (E-1..E-3b) are live-row/cite rotations. Do NOT dispatch either card at commit-step HEAD.

## 10. NOT-READY rows (PARTIAL commit — unverified at commit-step HEAD, do not dispatch)

- rc-arm §1 row-2 (`git log -1 --format=%s | grep -c 'A3FIX'`): verify pattern assumes landing-tip; at 9b784d2 (pre-commit re-verify; commit-step HEAD is fa0d32f) tip is 4aba82c (E1 landed at 3f453c7 mid-lane) so the row returns 0 — re-run at the true landing HEAD; E1 landing confirmed via `git log --oneline | grep -m1 -E 'P3-A3FIX-E1'` → 3f453c7 (not a §1 row-2 PASS).
- rc-arm §1 row-3 (E2 values 0.2625/0.6851 in landing msg): NOT-READY — E2 unlanded; no landing msg carries E2 values at commit-step HEAD.
- rc-arm §1 row-4 (:57): re-verified post-E1 at 9b784d2 (pre-commit re-verify; commit-step HEAD is fa0d32f) → `RB_CANARY_MAX 8` (C1 landed); NOT re-verified at commit-step HEAD 4aba82c (sibling doc commits only since 9b784d2 — expected unchanged).
- rc-arm §1 row-9 (trio-in-msg ≥1): NOT-READY — no a3-fix landing msg at tip carries trio shas at commit-step HEAD (E1 landing msg 3f453c7 declares no trio re-pin; trio zero-pin-move intact at 9b784d2 (pre-commit re-verify; commit-step HEAD is fa0d32f): grep 4, rows byte-exact).
- t2-arm §1 rows 2–5 (R-c landing gates): NOT-READY — R-c unlanded at commit-step HEAD; RC-RESEAT subject == 0, RB_CANARY_MAX 12 == 0, menu CHECK 8 (post-E1, pre-R-c), A88C5A36 == 0. These are R-c-landing gates, not a3-fix gates.
- t2-arm §1 row-9 (trio-in-msg): NOT-READY — R-c unlanded; no landing msg carries trio shas.
- rc-arm §2 row 2 (`0.4964` == 0): re-verified post-E1 at 9b784d2 (pre-commit re-verify; commit-step HEAD is fa0d32f) → 0 (E2 pending) — matches the a3-fix-in-flight state; the R-c arm condition (oldpol ≥1 ✓, 0.4964 ≥1 ✗) is **STILL-PARKED** on the E2 leg.
- t2-arm §2 landing grep + rc-arm §2 untracked-composition + wake-pack rows 3–4: re-verified pre-E1 at 98aa432/2772a0e (§2/§6 below); post-E1 untracked-set composition drifted (p3-t9a-arm-1.md staged→committed, t45-errata/intake-gap untracked) — see errata E-1; NOT re-verified at commit-step HEAD.
- 0-dirt baseline: **0 M at 98aa432** (committed state); at commit-step HEAD 4aba82c the working tree carries sibling E2 work in flight (`host/gx/dl/gx_logo_driver.cpp` modified — never read, never staged here) — the 0-dirt claim is write-step/HEAD-relative, NOT a commit-step working-tree claim.

Discipline: no -A, no amend, no push, no kanban, no builds; committed reads via `git show HEAD:` only; working tree never read as source (except existence-only `ls` of the synth pair for the Seat-4 arm condition, path-class only, no bytes printed); submodule gitlink `8369a016f` ls-tree same-turn, checkout untouched; disc paths never printed; local_assets path-class only; live sibling docs (p3-t6a/t6b/t8 arm docs, scratch/) stayed out, cited read-only; Scott Lowry identity. Claims==stat: docs/p3-rc-t2-arm-refresh-1.md (1 file)
