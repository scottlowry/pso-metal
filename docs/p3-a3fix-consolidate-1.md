# P3-A3FIX-CONSOLIDATE-1 — integrator checklist for the a3-fix landing wake (SEAT 2, follows seat-4; ZERO-BUILD, 2026-12-01)

Governing: `docs/p3-a3fix-seat-brief-1.md` (`fe104dc` — brief 190 lines at that commit; +2-line drift-disclosure append `c620ec4`) §1/§4/§5/§6/§7 · `docs/p3-a3-fix-1.md` §5 (CA-A3-1/2/3) · `docs/p3-l7p4-refix-1.md` §3/§4 · `docs/p3-wake-pack-1.md` (`2230ba3`) Seat 3 row · `docs/p3-brandknob-intake-1.md` (`2897ed4`) stop-8 · commit law `9b7a105`.
Cites verified same-turn: `git merge-base --is-ancestor <sha> HEAD` = YES for `fe104dc c620ec4 2897ed4 2230ba3 9b7a105 1420448 6c4dbda 49c7d30 807c1c5`. `93f0e5fa` is a doc-text waiver-LAW name (brief §1(8)/§5), NOT a repo object — never ancestor-claim it.
Pre-seat baseline re-resolved same-turn at HEAD `9d9901e`: driver CHECK **42** / **1780** L / md5 **c91647d2a435c2e7e5f7f9d2dcfefd07** · menu `:57` `#define RB_CANARY_MAX 7` · menu **453** L · `spawn_canary(` file-grep **8** · `oldpol` **0** hits · driver `0.4964` **0** hits / `threshold 0.500` **2** · trio grep **4** · L9 fnv grep **4** · gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` · waiver landed blob `d4382fcd0659357f…` · latest REPIN log line `3305902` (sheet adoption, NOT a landing receipt) ⇒ batch/seat-4 landing state re-read live at §1 wake.

## 1. Outcome branches (read the seat receipt at live HEAD, route exactly one)

| # | Wake condition | Action |
|---|---|---|
| A | E1+E2 landed green; §2 all pass; §3 zero-pin all hold; all battery legs Δ0 | §6 push + ls-remote → §4 R-c wake + §5 brand-knob duty |
| B | E2 prints deviate >0.005 on EITHER leg from TI 0.2625 / CANARY 0.6851 (brief §4, stop-1) | **NO PUSH** + escalate datum; fallback = l7p4-refix §4 pre-typed, same E2 event, ONE follow-on commit; unexplained after fallback ⇒ escalate |
| C | `c_flat < 0.500` OR `c_ti >= 0.500` ⇒ STOP-3 FIRED (brief §4/§6-2) | **NO PUSH**; escalate; floor 0.500 = owner tile-pair midpoint 0.4964 kept — **never silently re-tune** |
| D | Any §3 pin moved without sheet declaration in the landing receipt | **STOP-census, NOT push** (§3 grammar; brief stop-12: do NOT retype pins, do NOT absorb) |
| E | Batch/seat landed any a3-fix-surface path out of order (stop-8) or v10 moved CMPR trio at landing (stop-12) | **NO PUSH**; escalate to Scott — zero-pin-move promise broken upstream |
| F | Seat stop-datum commit, or PARTIAL at 45-min cap (brief §0) | Process per stop grammar: stop-datum citing failing grep verbatim; re-wake after correction |

## 2. Spot-verify — commands copied from seat-brief §1/§3/§4 (run at live landing HEAD same-turn; paste actuals into wake receipt)

```bash
cd ~/Hermes/pso-metal
git rev-parse --short HEAD                                        # landing HEAD <L>; record
git log --oneline | grep -i REPIN | head -3                       # latest = batch/battery LANDING receipt; STOP DATUM (e.g. 807c1c5) or sheet-only row (3305902) => seat not landed
# driver naive CHECK meter (CA-A3-1, 2897ed4 card §1; brief §1(2)/§4)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('    # expect 42 — naive label, MUST read 42 whether E2 landed or not (comment-only diff); !=42 => stop-5 witness-stack break => STOP-with-datum to ledger, never type around
git show HEAD:host/gx/dl/gx_logo_driver.cpp | wc -l               # expect 1787 post-E2 (1780 + 7 comment lines); 1780 => E2 unlanded
git show HEAD:host/gx/dl/gx_logo_driver.cpp | md5                 # post-E1/E2 differs from pre-E1 c91647d2… — record actual as drift witness only
# RB_CANARY_MAX 7→8 check + menu leg-count (brief §1(3); ledger ERRATA-4 §C: id 8 = CA-A3-2)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'        # post-E1 expect `#define RB_CANARY_MAX 8`; 7 => E1 unlanded; 11/12 => R-c landed FIRST => a3-fix §7-5 order break => STOP
git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l               # 453 pre-E1; record actual post-E1 (R-c spawn +4-after-:397 cite re-anchor, needle-not-line)
#   menu **13/13 leg-count STAYS** (CA-A3-1 declares §4 STAYS "logo suite leg counts"; only leg-12 values move, 12 legs byte-identical class). Menu meter = run.sh printf 13/13 — §0 law: file grep != menu meter.
# E2 L7-P4 deviation legs (brief §4; l7p4-refix §3 XC row): expect **TI 0.2625 / CANARY 0.6851** 4dp under committed V-bitrep
#   read the two 4dp prints off the E2 battery receipt leg; |deviation| > 0.005 on EITHER leg => branch B: NO PUSH + escalate datum.
git show <L> --stat | grep -E 'gx_logo|gx_menu|docs/'             # E1/E2 own-path surfaces (brief §7 lists) — anything else => stop-9 scope fence => branch F
# le5a3 oldpol pin (brief §1(4)/§3 E1 third hunk: both CMPR endpoint calls retargeted oldpol; keeps L9-U2 R-dom 2857 / L9-U3 R:B 8.29 byte-identical)
git show HEAD:host/gx/dl/gx_logo_clut.h | sed -n '249,250p'       # post-E1 expect `gxh_rgb5a3_rgba8_oldpol(c0/c1, pal[..])`; bare `gxh_rgb5a3_rgba8(` => E1 incomplete
git grep -c rgb5a3_rgba8_oldpol HEAD -- host/ || echo 0           # 0 pre-E1 (brief §1(5)); post-E1 expect >=3 (fn def + 2 callsites); wake-pack R-c arm floor is >=1
git show HEAD:host/gx/dl/gx_logo_clut.h | sed -n '193,194p'       # gxh_rgb565_rgba8 pair UNTOUCHED (CMPR rgb565-only)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF '0.4964'   # 0 pre-E1 => >=1 post-E2 (E2 comment-block fingerprint; also an R-c arm gate, §4)
# battery full-set expectations (brief §4, ALL Δ0): run.sh EXIT=0 x14 · hg3 63 truth/64 label · driver naive CHECK 42->42 · menu 13/13 · canary roster 1..8 rc 3,3,3,9,9,9,9 + 9 at id 8, bogus 9 => rc=2 · fixture 13/13 · genuine 13/13 · era regime 13/13 · frames 24/24 · exit 37/37 · settled 25/25 · AV-1 10/10 · prs 16/16 · ladder 62/62 · walk 26/26 · input 17/17
```

## 3. Zero-pin-move collision checks (brief §5 MUST-NOT-MOVE; any moved sha WITHOUT sheet declaration = STOP-census, NOT push)

```bash
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'    # expect >=3 (4 @9d9901e; §7 landed rows)
git show HEAD:docs/p2-seq9-datum-1.md | sed -n '161,163p'                        # trio rows verbatim: composite c5dbc75d…/18011 B · capture d5ede9bb…/29799 B · canvas 0da56e92…/12082 B
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE '40CAE59E|FC6DDD85|0D55D692|652A191B|1228EAD3'   # L9 fnvs C2/G1-pair/H1/F1 x2: expect 4 (@9d9901e); + L8-P3/4 rows
git ls-tree HEAD external/pso-decomp                                             # expect 8369a016f5f2ca900945c77e2c43a31989e13975; any other = era-pin move by another lane (wake-pack P12) => STOP
git show HEAD:host/bringup/waiver-header.sha256 | head -c 24                     # expect d4382fcd0659357f… — governing law 93f0e5fa-era (C6); move NEITHER direction this seat
```

Census grammar (branch D/E): pin moved but landing sheet does not declare it ⇒ open a zero-build census card byte-adjudicating each moved value against datum §7 + supply goldens (sinbd `0x580CC3F5451A3EDC` · hyouji_a `0x7818A36ACF96C1EB` · font `0xBD4DD1C8E5D4569E`); public stays frozen at last-good until census resolves. Declared moves allowed ONLY from brief §5 MAY list (decode anchors + 32/34 retypes, PACK flips, le5a3 canary bodies oldpol-pinned, RB_CANARY_MAX 7→8, brand-knob cite line-shifts, doc retype rows); any other move needs Scott OK first.

## 4. Next wake — R-c arm row, cited verbatim from `docs/p3-wake-pack-1.md` (`2230ba3`) Seat 3:

> - **Arm condition:** a3-fix E1+E2 landed: menu `:57` = `RB_CANARY_MAX 8`, `oldpol` ≥1, `0.4964` ≥1. STOP-branch (any fail) = stop-datum only.

Dispatch on branch A = `docs/p3-rc-seat-brief-1.md` (`6c4dbda`) verbatim, one-build-seat-at-a-time law (wake-pack header); order law rc-retype §8.5: a3-fix BEFORE R-c, R-c lands final 12.

## 5. Brand-knob stop-8 duty line (card `2897ed4` §4, verbatim: "8. a3-fix landed ⇒ re-grep all cites below :919 before paste (strings unique; cite-shift only).")

E2 inserts the l7p4-refix §3 comment-only 7-line block after `gx_logo_driver.cpp:919` ⇒ every doc line-cite below :919 (brand-knob H2–H7 needles et al.) shifts **+7**; needle strings stay unique ⇒ re-grep line numbers at typing HEAD before paste; cite-updates are NOT pin moves (intake §2 MAY row). T6a P13 carries the same :919 re-grep duty (wake-pack row 7 key gate).

## 6. Push + ls-remote (branch A ONLY — after §2 all-pass, §3 all-hold, §7 settled)

```bash
cd ~/Hermes/pso-metal
git log --oneline -3                                               # E1 then E2 receipts atop landing HEAD, Claims==stat each
git status --porcelain -- host/ | grep -v '^??'                    # expect ONLY the known 13-file v6 dirty set; no new dirt
git push origin main
git ls-remote origin refs/heads/main                               # MUST equal `git rev-parse HEAD` — public==local restored; mismatch => revert public to prior known-good, escalate
```

## 7. ERRATA-6 rule — append ONLY on Δ0 deviation

`docs/p3-meter-ledger-1.md` latest errata = ERRATA-5 (`1420448`). Append an **ERRATA-6** row ONLY IF the E2 battery run printed Δ≠0 on any §4 STAYS leg count (full Δ0 list in §2 above; CA-A3-1 declares they NEVER move). All legs Δ0 ⇒ NO ERRATA-6 row — silent absorption forbidden. Any deviation ⇒ branch B/D handling (NO PUSH) and ERRATA-6 datum before anything else rides forward.

Drift disclosure (own-path append-only touch `5721795`→this commit, per `c620ec4` precedent, no amend): HEAD moved mid-lane `9d9901e`→`3ab54b7` (sibling docs-only lane P3-SEAT4-CONSOLIDATE-1, `docs/p3-seat4-consolidate-1.md` only) between content-commit write-step and commit-step; all baseline greps re-verified identical at commit-step parent — driver 42/1780/md5 unchanged, menu `:57` = `RB_CANARY_MAX 7`, gitlink `8369a016f`; zero code delta.
Discipline (this lane): zero builds; committed reads via `git show HEAD:` only; working tree never read as source; own-path add exactly 1 file; no -A/amend/push; no kanban; Scott Lowry identity; submodule untouched @`8369a016f`; disc paths never printed; live sibling docs (p3-seat4-consolidate-1 / p3-closure-recheck-1 / p3-probe3-audit-1 / p3-repin-426-8) stayed out.
*Claims==stat: docs/p3-a3fix-consolidate-1.md*
