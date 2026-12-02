# P3-CANARY-LADDER-1 — canary-ladder cross-sheet truth table (pre-a3fix → post-BK)

Zero-build; committed reads via `git show HEAD:` only; working tree never read as source;
submodule `external/pso-decomp` gitlink held @`8369a016f5f2ca900945c77e2c43a31989e13975`
(read-only, never staged, never checked out).

**DRIFT DISCLOSURE (the headline fact of this lane):** a3-fix **E1 LANDED mid-lane**.
Write-step HEAD was `281f4a5` (pre-E1). Commit-step HEAD is `3f453c7`
(P3-A3FIX-E1, Claims==stat 5 files: `docs/p2-seq9-datum-1.md`, `docs/p3-rc-prep-1.md`,
`docs/p3-rd-tree-1.md`, `host/gx/dl/gx_logo_clut.h`, `host/gx/dl/gx_menu_driver.cpp`).
The PRE-a3fix column below is therefore a **write-step baseline (now stale)**, and the
POST-a3fix-E1 column is **live-verified at commit-step HEAD** (PROVEN). E2 (driver comment
insert at :919, +7 lines) is NOT landed at commit-step: driver is still 1780 lines,
42 naive / 41 call-site, md5 `c91647d2…` — the E1/E2 distinction is disclosed in §4.

**Problem.** The `RB_CANARY_MAX` ladder (7 → 8 at E1 → 12 at R-c) plus the menu leg-count
law (13/13 pre, 14/14 post-R-c, leg-count STAYS through a3-fix; file-grep count ≠ run.sh
meter) is spread across a3fix brief/absolutes, rc-arm, t2-arm, bk-arm, and the meter-ledger
— independent sheets naming the same ladder prove nothing until the semantics are
reconciled row-by-row. This doc emits ONE merged truth table.

## 1. Read-set and tip shas (ancestor-verified YES same-turn at write HEAD `281f4a5`)

| doc | role | tip commit |
|---|---|---|
| docs/p3-a3fix-seat-brief-1.md | SEAT-2 authority (E1/E2 hunks, §4 battery, §5 pins) | 499ece6 (dirt-errata over fe104dc/c620ec4) |
| docs/p3-a3fix-absolutes-1.md | post-a3-fix intake-absolutes snapshot | 3150a1e |
| docs/p3-rc-arm-1.md | R-c arm card (fires at a3-fix landing) | 10ee3ac |
| docs/p3-t2-arm-1.md | T2 arm card (fires at R-c landing) | 25ed29d |
| docs/p3-bk-arm-1.md | BK arm card (fires at T3 landing) | 8d96e57 (race-disclosure commit; card content landed 521b458 — see DISPUTE-2) |
| docs/p3-meter-ledger-1.md | combined meter ledger (ERRATA-6 tip) | 00d449e |
| docs/p3-wake-pack-1.md | §9 rows 2/3/6 (a3-fix / R-c / brand-knob) | cc9a0ce (§9.6 T2-arm addendum) |

Cross-cites where the read-set points (all ancestor-YES same-turn): rc-seat-brief 935b38a,
rb-integration §3/§4/§5, rc-intake §2 final map, meter-ledger §0/§2/§4/§5/ERRATA-4/ERRATA-6,
wake-pack §9.2 rows 2/3/6 + §9.3/§9.6. Waiver value `93f0e5fa…` is a waiver-LAW value,
never ancestor-claimed. Disc paths never printed; local_assets path-class only.

## 2. Live-HEAD verification (commit-step `3f453c7` — PROVEN, same-turn)

| command | result @`3f453c7` |
|---|---|
| `git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'` | `#define RB_CANARY_MAX 8` (bands 1-5 R-a, 6-7 R-b, 8 CA-A3-2) |
| `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('` | **8** (naive: `#define` line 46 + 7 call-sites :392/:435/:437/:444/:446/:454/:461) |
| `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cE '^\s*CHECK\('` | **7** (call-site-anchored) |
| `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'spawn_canary('` | **9** (1 def + 8 call-sites ids 1–8) |
| `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cE 'spawn_canary\([0-9]'` | **8** (ids 1–8; :404–:415, id 8 = `CA-A3-2 REJECTED`, rc 9) |
| `git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l` | **471** (453 + 18: case-8 block + 1 spawn line; exact delta was untyped in briefs — measured here) |
| `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36'` | **0** (R-c unlanded — chrome-page CHECK absent = menu 13-era) |
| `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -n 'case 8'` | **1** at :350; case-8 body contains NO `CHECK(` (confirmed :350–:368) |
| `:454` CHECK wording | `R-b ±0 readback: 11/11 exact — 8 T cells (3 gray stems + 5 white) on REAL CI4/RGB5A3 decode + 3 R-a carried (cap white, interior black, clear)` |
| `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('` | **42** (naive) |
| `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('` | **41** (call-site-anchored) |
| `git show HEAD:host/gx/dl/gx_logo_driver.cpp | wc -l` | **1780** (pre-E2 — E2 NOT landed) |
| `git show HEAD:host/gx/dl/gx_logo_driver.cpp | md5` | `c91647d2a435c2e7e5f7f9d2dcfefd07` (pre-E2; E2 comment insert NOT landed) |
| `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4964'` | **0** (E2 unlanded — TI 0.2625 / CANARY 0.6851 still pending) |
| `git show HEAD:host/bringup/waiver-header.sha256` | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` |
| `git ls-tree HEAD external/pso-decomp` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` |
| `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('` | **64** label / **63** truth (T3 unlanded) |
| `git show HEAD:host/gx/preview/preview.sh | grep -c 'GX_LOGO_BRAND'` | **0** (BK unlanded) |

Write-step baseline (STALE — pre-E1, measured @`281f4a5`): RB_CANARY_MAX **7** @:57 ·
menu naive CHECK **8** / call-site **7** · spawn_canary **8** (1 def + 7 calls, ids 1–7) ·
menu wc -l **453** · driver **42**/**41**, 1780 lines, md5 `c91647d2…` · 0.4964 **0** ·
A88C5A36 **0** · hg3 **64/63** · g9_log cap **256** · waiver `93f0e5fa…` · gitlink `8369a016f` ·
:436 CHECK wording "8 T cells on REAL CI4/RGB5A3 decode (stems cream idx3, bg/hole/AA-white
idx0)".

**Law (ledger §0, reaffirmed by every sheet): file-grep count ≠ run.sh meter.** Menu meter
is run.sh printf 13/13 pre-R-c (NOT runnable zero-build — §0 law proxy = file-grep 8 +
canary row, per ERRATA-6); naive grep includes the `#define CHECK(` decl line ⇒ label =
call-site + 1.

## 3. Truth table — rungs × counters

Columns: **pre-a3fix** (write-step `281f4a5`, STALE) · **post-a3fix E1** (commit-step
`3f453c7`, LIVE) · **post-R-c** · **post-T2** · **post-T3** · **post-BK**.
PROVEN = live-HEAD-verified this turn (pre-E1 column = write-step measurement, now stale;
post-E1 column = commit-step PROVEN); DERIVED = brief/sheet expectation (never a receipt —
the chain beyond E1 has NOT landed at write).

| counter | pre-a3fix (stale) | post-a3fix E1 (live) | post-R-c | post-T2 | post-T3 | post-BK |
|---|---|---|---|---|---|---|
| RB_CANARY_MAX | 7 (write-step PROVEN @281f4a5) | **8** (PROVEN @3f453c7, :57) | **12** (DERIVED) | 12 (DERIVED) | 12 (DERIVED) | 12 (DERIVED) |
| spawn_canary count (def+calls / digit-arg call-sites) | 8 / 7 (write-step PROVEN) | **9 / 8** (PROVEN @3f453c7) | **13 / 12** (DERIVED) | 13 / 12 | 13 / 12 | 13 / 12 |
| menu file-grep CHECK (naive) | 8 (write-step PROVEN) | **8** (PROVEN @3f453c7) | **9** (DERIVED) | 9 (DERIVED) | 9 (DERIVED) | 9 (DERIVED) |
| menu file-grep CHECK (call-site-anchored) | 7 (write-step PROVEN) | **7** (PROVEN @3f453c7) | **8** (DERIVED) | 8 (DERIVED) | 8 (DERIVED) | 8 (DERIVED) |
| menu run.sh meter legs | 13/13 (DERIVED — §0 law; not runnable zero-build) | **13/13** (DERIVED — leg-count STAYS through a3-fix; :454 wording confirms leg-12 values moved only) | **14/14** (DERIVED) | 14/14 (DERIVED) | 14/14 (DERIVED) | 14/14 (DERIVED) |
| driver naive CHECK | 42 (write-step PROVEN) | **42** (PROVEN @3f453c7 — E2 pending; md5 unchanged `c91647d2…`) | 42 (DERIVED) | 42 (DERIVED) | 42 (DERIVED) | 42 (DERIVED) |
| driver call-site CHECK | 41 (write-step PROVEN) | **41** (PROVEN @3f453c7) | 41 (DERIVED) | 41 (DERIVED) | 41 (DERIVED) | 41 (DERIVED) |
| standalone roster ids | 1..7 (write-step PROVEN; rc 3,3,3,9,9,9,9) | **1..8** (PROVEN @3f453c7; rc 3,3,3,9,9,9,9,**9** @ id 8) | **1..12** (DERIVED; rc 3,3,3,9,9,9,9,9,**9,9,9,2** @ ids 9–12) | 1..12 (DERIVED) | 1..12 (DERIVED) | 1..12 (DERIVED) |

Bogus id (one above max) → rc=2 at every rung: pre: 8 → rc=2; post-E1: 9 → rc=2 (data-driven
default :367–:369 @`3f453c7`); post-R-c: 13 → rc=2 (rc-intake §2, rb-integration §5).

## 4. Per-rung notes

- **pre-a3fix** (stale write-step baseline): all rows write-step-PROVEN except menu run.sh
  legs (DERIVED — §0 law proxy). Menu wc -l 453; driver 1780/`c91647d2…`; A88C5A36==0;
  0.4964==0; GX_LOGO_BRAND==0; hg3 64/63; g9_log 256.
- **post-a3fix E1** (live @`3f453c7`): 7→8 in-place at :57 (same line count); case 8
  (CA-A3-2, REJECTED per U3 grammar, oldpol T1 tooth 0x7BBB → REJECTED rc 9, no CHECK(
  inside) inserted before :350 default; ONE spawn line `spawn_canary(8, 9, "CA-A3-2 REJECTED")`
  after :397 (now :415); :436 CHECK wording → "8 T cells (3 gray stems + 5 white)" (now
  :454); menu lines below :350 shift +18 (453→471 — measured, exact delta untyped in
  briefs); menu file-grep CHECK stays 8 naive / 7 call-site (no new CHECK in E1's hunk
  list); menu leg-count STAYS 13/13 (only leg-12 values move); driver UNTOUCHED at E1
  (E2 pending: comment-only insert at :919, +7 lines → 1787, md5 changes, not a pin);
  roster gains id 8 (rc 9); bogus 9 → rc=2. Cite: brief §3/§4, absolutes §1 C1/C2/C5/C7,
  rb-integration §4/§5, ERRATA-4 §C, rc-arm §4 row 3, wake-pack row 2, E1 diff `3f453c7`.
- **post-R-c**: RB_CANARY_MAX 8→12; canaries case 9–12 (ids 9–12 = CA-R1..4, rc 9,9,9,2;
  CA-R4 rc=2 + rc-4 teeth-guard) inserted before :350 default; spawn +4 after :397
  (post-E1 re-anchor, needle-not-line — :415-era block); menu 13/13→14/14 (+1 two-source
  chrome-page fnv CHECK, A88C5A36FCE92E31); 24-cell roster @got[32] (13 G + 8 T + 3 C; ±0
  readback leg moves from 11/11); driver UNMOVED (42/41 — E2's +7 shift still applies to
  any driver cite below :919); menu file-grep CHECK 8→9 naive / 7→8 call-site. Cite:
  rc-seat-brief §5/§8.1 (935b38a), rc-intake §2 final map (ids 9–12), rc-arm §4 row 3,
  t2-arm §1 (CHECK==9 = 14/14), wake-pack row 3, ledger §2 row 3 / §4 table.
- **post-T2**: T2 consumes ZERO canary ids (t2-arm §3, t2-brief §5 pin law); menu/driver
  counters IDENTICAL to post-R-c; T2 moves gen glue bytes+fnv + gen: print count only.
  Cite: t2-arm §1/§3, wake-pack row 4.
- **post-T3**: T3 = hg3 (hg3_trial_test.cpp +4 CHECKs → label 68 / truth 67; g9_log cap
  256→512); menu/driver/roster counters IDENTICAL to post-R-c (T3 MUST NOT touch
  gx_logo_driver/gx_menu — rd4 promise intact, ledger §5 T3 card). Cite: ledger §2 row 5 /
  §5 T3 card, bk-arm §1 rows 2–3 (g9_log 512, hg3 truth 67/label 68).
- **post-BK**: BK = brand-knob; gate rows fixture/genuine 13/13 + frames 24/24 + exit
  37/37 (7 SKIPPED non-sega) + settled 25/25; driver CHECK 42 UNMOVED (stop-7); menu
  14/14; hg3 68/67. BK consumes no canary ids; menu/driver/roster counters IDENTICAL to
  post-T3. Cite: bk-arm §1 (8d96e57) + §2/§3/§4, wake-pack row 6.

## 5. DISPUTE rows (intake-greps-govern adjudication)

**DISPUTE-1 — RB_CANARY_MAX delta: "11→12" vs "7→8 then 12".**
Sheets: meter-ledger §1 rc-retype row ("RB_CANARY_MAX 11→12") + §4 table ("RB_CANARY_MAX
11→12 | R-c (GO-4)") + §5 R-c card ("RB_CANARY_MAX 11→12") vs ERRATA-4 §C (2026-12-01:
"value @HEAD 7; a3-fix E1 lands 7→8 (id 8 = CA-A3-2); R-c lands final 12") + rb-integration
§4 ("at E1 the roster is still 1..7, so CA-A3-2 takes id 8; R-c's planned CA-R1..4 (ids
8–11) shift to ids 9–12; R-c lands the final RB_CANARY_MAX 12") + rc-seat-brief §5 ("8
(post-E1) → 12").
Adjudication: intake-greps-govern — live HEAD :57 = 8 @`3f453c7` (PROVEN) governs PRE-R-c
and POST-E1; the governing briefs govern POST-R-c. The "11→12" rows are retained-but-stale
(superseded per ERRATA-4 §C; same class as the menu 13→14 row which is unchanged by
ERRATA-4). Never paste "11→12" as a current value.

**DISPUTE-2 — wake-pack row 6 arm-card cell is stale.**
wake-pack §9.2 row 6 says `docs/p3-bk-arm-1.md` — "TBD-verify (git log --oneline -1 --
docs/p3-bk-arm-1.md; ABSENT at write-turn)". Live: `git log -1 --format=%h --
docs/p3-bk-arm-1.md` = **8d96e57** (tip; the card content landed in 521b458, a bare-commit
race that swept sibling pre-staged `docs/p3-eyeball-pack-1.md` + `docs/p3-t7-arm-1.md`
into its stat — Claims≠stat, disclosed at 8d96e57; content intact). Same class as wake-pack
§9.2 row 4's TBD-verify, superseded by §9.6 (T2 landed 25ed29d).
Adjudication: intake-greps-govern — live tip 8d96e57 governs; wake-pack's row-6 cell is
stale by one event, do not dispatch past it.

**DISPUTE-3 — menu :436/:454 T-cell wording: "3 gray stems + 5 white" vs "3×cream + red + 4×white, 4 of 8 move".**
Sheets: a3-fix brief §3 E1 hunk (":436 CHECK wording → '8 T cells (3 gray stems + 5 white)'")
+ rb-integration §5 flag ("a3-fix §2c's rd-tree sub-count '3×cream + red + 4×white, 4 of 8
move' does not reconcile with HEAD driver tables (T cells = 3 cream + 5 white; trio =
cream+black+red) — E1's rd-tree §3 retype should machine-count against the driver at
seat") vs the LANDING E1 diff (`3f453c7`): :454 now reads "8 T cells (3 gray stems + 5
white)" and the 3 stems are the T1/T7/T8 cells (idx3 → 0xBBBBBBFF / 187,187,187).
Adjudication: intake-greps-govern — wording-only, no meter effect; the landed wording is
the authority; do not re-litigate the rd-tree §3 sub-count from either sheet without
machine-counting against the driver.

**DISPUTE-4 — menu file-grep count vs meter legs (by construction, not a defect).**
file-grep CHECK = 8 naive / 7 call-site (9/8 post-R-c) vs run.sh printf 13/13 (14/14
post-R-c) — these differ by design (ledger §0 law; ERRATA-6 proxy = file-grep 8 + canary
row). Never substitute file-grep for the meter; never let a file-grep count move without
a meter consequence, and vice versa. E1 changed NEITHER (both stayed 8/7 and 13/13).

**DISPUTE-5 — wake-pack row 2 gate ("RB_CANARY_MAX 7→8") is now satisfied by landing `3f453c7`.**
The a3-fix seat landed E1 during this lane (write-step `281f4a5` → commit-step `3f453c7`).
Row 2's gate and rc-arm §1's verify commands (subject grep A3FIX == 1; :57 == 8; driver
42/41; spawn_canary == 9) would all pass now — the rc-arm card is armed-and-ready, and the
"E2 pending" state (driver 1780, md5 unchanged, 0.4964 == 0) is the live precondition for
R-c. Not a disagreement — a state update the stale wake-pack cell cannot express; flagged
so no wake treats row 2 as unlanded.

## 6. What this table does NOT prove

- Post-rung values are expectations, not receipts — R-c/T2/T3/BK have NOT landed. Re-run
  §2 at each rung's landing HEAD before dispatching the next seat (needle-not-line law;
  driver cites below :919 shift +7 at E2; menu cites below :350 shift +18 at E1).
- The E2 (driver comment insert) is UNLANDED at commit-step; driver md5 `c91647d2…` and
  42/41 hold but will change (md5 only — counts stay).
- Menu wc -l post-E1 = 471 (measured); the exact case-8 block line count (18) is
  seat-measured, not typed by the briefs.
- Menu legs are run.sh printf (13/13), never a file-grep number — §0 law.

## 7. Discipline / provenance

Zero-build; submodule gitlink `8369a016f` held, checkout untouched; working tree never
read as source; committed reads via `git show HEAD:`; disc paths never printed;
local_assets path-class only; live sibling docs (incl. untracked arm cards) stayed out,
cited read-only; all cited shas ancestor-verified YES same-turn at write HEAD `281f4a5`
and commit-step HEAD `3f453c7`; no -A/amend/push/kanban/builds; Scott Lowry identity;
own-path add exactly docs/p3-canary-ladder-1.md.

*Claims==stat: docs/p3-canary-ladder-1.md*
