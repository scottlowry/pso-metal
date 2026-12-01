# P3-RC-ARM-1 — pre-inked R-c arm card: run verbatim the moment a3-fix lands (window ~13:55–14:30; ZERO-BUILD; trigger only — brief is authority)

GOAL (paste-ready): `Execute docs/p3-rc-seat-brief-1.md (6c4dbda) VERBATIM at landing HEAD — brief = authority, this card = trigger only. SEAT 3, 1ev/cap2, HARD CAP 25 min, PARTIAL-at-cap with stop-datum.`

## 1. a3-fix landing verify (tip = landing; all rows must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # landing HEAD <L> — record in wake receipt
git log -1 --format=%s | grep -c 'A3FIX'                                  # expect 1 (P3-A3FIX-E2 grammar, fe104dc §7); 0 => unlanded => §4 row 1
git log -1 --format=%B | grep -cE '0\.2625|0\.6851'                       # expect 2 (E2 receipt values TI 0.2625 / CANARY 0.6851, 4dp); absent from msg => same-value grep in landing receipt doc rows
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'                # expect `#define RB_CANARY_MAX 8`; 7 => E1 unlanded; 11/12 => R-c-first order break => STOP
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('            # expect 42 naive (CA-A3-1)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('      # expect 41 call-site-anchored; !=42/41 => stop-5, never type around
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'  # expect >=3 (trio rows, p2-seq9-datum-1 §7)
git show HEAD:docs/p2-seq9-datum-1.md | sed -n '161,163p'                 # trio byte-exact: composite c5dbc75d…/18011 B · capture d5ede9bb…/29799 B · canvas 0da56e92…/12082 B
git log -1 --format=%B | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'            # expect >=1: zero-pin-move declaration — trio STABLE through a3-fix per p3-a3-fix-1.md §4 STAYS (:194/:241); moved sha without declaration => §4 row 4
```

Deviation rule: compare E2 actual prints vs 0.2625/0.6851 — deviation >0.005 on EITHER leg => §4 row 2, no dispatch.

## 2. Prior state (verified same-turn at write-HEAD `4067bca`)

- `git merge-base --is-ancestor f82e564 HEAD` YES — REPIN-V11-SEAT landed, public at 4067bca (seat-5 green independently confirmed: run.sh 15× EXIT=0; driver 42/41 re-grepped same-turn; trio doc rows byte-exact re-read same-turn).
- Write-time absolutes: `:57` reads `RB_CANARY_MAX 7` and `0.4964` grep == 0 => a3-fix UNLANDED at 4067bca — card armed and waiting; menu file `CHECK(` == 8 = menu legs 13/13 pre-R-c (meter = run.sh printf, file grep != meter, §0 law).
- `git status --porcelain | grep -c '^ M'` == 0 — the 13 seat4-era dirty v6 files committed in `f82e564` (34 files changed); untracked = 5 `build/` dirs + live sibling in-flight `docs/p3-t9b-seat-brief-1.md` (stayed out, never touched).
- STALE-ROW FLAG: seat4/seat5-era checklists' "expect 13 M dirt" rows are stale by one event — expect 0 M post-`f82e564`; incl `docs/p3-rc-seat-brief-1.md` (6c4dbda) preamble "13 dirty v6 files … as found" — do not chase ghost dirt at dispatch.

## 3. Dispatch (all §1 pass => paste GOAL verbatim; brief = authority)

- R-c scope per wake-pack R-c rows (`docs/p3-wake-pack-1.md` §"Seat 3 — R-c reseat" :137–144): reseat chrome anchor tables — RC-L7P4 ids 9–12, `RB_CANARY_MAX` 8→12, menu 13→14 (A88C5A36 chrome-page CHECK); arm condition = §1 rows all pass. ca63288 CLEAR ruling: type as authored.

## 4. Abort rows (any mismatch => do NOT dispatch)

1. a3-fix stopped/unlanded (§1 row-2 == 0) => R-c stays PARKED; queue posture per `5913b8b` §1 branch F; re-arm this card at that landing.
2. E2 deviation >0.005 on either leg => NO DISPATCH: NO PUSH + escalate per `5913b8b` §1 branch B (fallback l7p4-refix §4 pre-typed, ONE follow-on commit) — never dispatch R-c atop a deviated baseline.
3. Menu leg count at intake must read 13/13 pre-R-c: `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'` == 0 (==1 => R-c already landed => stop, escalate); `grep -c 'spawn_canary('` == 9 post-E1 (==8 => STOP-branch; wake-pack P8).
4. Trio sha moved without declaration => stop-12: escalate to Scott, never retype/absorb (`dd560ff` §4).

Cites ancestor-of-write-HEAD `4067bca` verified same-turn: `fe104dc` `5913b8b` `dd560ff` `6c4dbda` `f82e564` `9f67daf` `4917411` YES; `93f0e5fa` = waiver-LAW value, never ancestor-claimed. Discipline: no -A, no amend, no push, no kanban, no builds; Scott Lowry identity; committed reads via `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` detached-sync verified same-turn, checkout untouched; disc paths never printed; local_assets path-class only; live sibling docs stayed out. Claims==stat: docs/p3-rc-arm-1.md (1 file)
Drift disclosure (own-path append, no amend): write-step HEAD 4067bca moved mid-lane to 2c22284 = P3-T9B-SEAT-BRIEF-1 (docs-only, zero code delta); all §1/§2 absolutes re-verified identical at 2c22284 (42/`:57` RB_CANARY_MAX 7/0.4964==0/gitlink 8369a016f detached-sync) and all ancestor cites re-YES at commit-step HEAD — a3-fix still unlanded, card armed and waiting.
