# P3-A3FIX-ARM-1 — pre-inked a3-fix arm card: run verbatim the moment seat-4 lands (ZERO-BUILD; trigger only — brief is authority)

GOAL (paste-ready): `Execute docs/p3-a3fix-seat-brief-1.md (fe104dc) VERBATIM at landing HEAD — brief = authority, this card = trigger only. SEAT 2, 1ev/cap3, HARD CAP 45 min, PARTIAL-at-cap with stop-datum.`

## 1. Seat-4 landing verify (tip = landing; all six must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                    # landing HEAD <L> — record in wake receipt
git log -1 --format=%s | grep -c 'REPON-V10-SEAT'                      # expect 1; 0 => NOT landed => branch F (5913b8b §1)
git log -1 --format=%B | grep -cE 'Claims==stat:.*'                    # expect >=1 AND file-count == `git show --stat --format= HEAD | tail -1` (fe104dc race precedent: stamp ERRATA, never amend)
git log -1 --format=%B | grep -c 'run.sh rc=0'                         # expect 1; 0 => commit msg lacks landing receipt leg => STOP-DATUM, not landing
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8            # expect 93f0e5fa (full 93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0); d4382fcd => unlanded
git submodule status | grep -c '^ 8369a016f5f2ca900945c77e2c43a31989e13975'  # expect 1 (gitlink-synced, detached @8369a016f); +/-/U => STOP
```

## 2. a3-fix card absolutes re-verified at post-landing HEAD (batch disjoint from a3-fix surface => all unchanged)

```bash
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('         # expect 42 naive (CA-A3-1; call-site-anchored `^\s*CHECK\(` == 41) — !=42 => stop-5, never type around
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'             # expect `#define RB_CANARY_MAX 7` pre-fix; 8 => E1 mis-dispatch STOP; 11/12 => R-c-first order break STOP
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('         # expect 8 = menu 13/13 legs (meter = run.sh printf 13/13; file grep != meter, §0 law)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | sed -n '919p;920p' | grep -cE 'must land >=0.5\.|Gate can fail both ways'  # expect 2 (E2 insert anchor :919 + :920)
```

## 3. Abort routing (any §1/§2 mismatch => do NOT dispatch)

- Mismatch => route per `docs/p3-a3fix-consolidate-1.md` (`5913b8b`) §1 branches B–F; stop numbering + MUST/MAY pin law per `docs/p3-a3fix-intake-1.md` (`dd560ff`) §4 stops 1–11 + stop-12 (v10 moved CMPR trio at landing => escalate, never retype/absorb).
- All pass => paste §0 GOAL line, dispatch seat; then R-c arm per `5913b8b` §4 (menu `:57`=8, oldpol ≥1, `0.4964` ≥1).

Cites ancestor-of-HEAD `402405e` verified same-turn: `fe104dc` `5913b8b` `dd560ff` `2230ba3` `c620ec4` `9b7a105` YES; `93f0e5fa` = waiver-LAW value (C6), never ancestor-claimed. Write-time §1/§2 absolutes re-verified @`402405e`: 42/41/1780L, `:57` RB_CANARY_MAX 7, menu 8-grep/453L, :919+:920 needles ==1, run.sh EXIT=0 ×14, oldpol 0, waiver d4382fcd (pre-land), gitlink 8369a016f detached-sync, latest REPIN rows = stop-datum `807c1c5`/sheet `3305902` (unlanded). no -A, no amend, no push, no kanban; Scott Lowry identity; committed reads via `git show HEAD:` only; working tree never read as source; submodule untouched; live sibling docs stayed out; no builds. Claims==stat: docs/p3-a3fix-arm-1.md (1 file)
Drift disclosure (own-path append-only per c620ec4 precedent, no amend): write-step HEAD was 402405e; HEAD moved mid-lane to 62ac249 = P3-REPIN-426-8 SEAT STOP DATUM 1 (docs-only, zero code delta) before commit step. All §1/§2 absolutes re-verified identical at 62ac249: driver 42, menu :57 RB_CANARY_MAX 7, menu 8-grep, :919+:920 needles ==2, run.sh 14, submodule detached-sync 8369a016f; seat-4 UNLANDED as of 9f67daf — arm card armed and waiting, latest REPIN row = stop-datum class => §1 row-2 grep returns 0 => branch F.

## 4. ARM-2 — post-v11 re-arm (2026-12-01; supersedes §1 row-2 and stale branch-F posture)

- Landing grep (replaces §1 row-2 — its `REPON-V10-SEAT` is a typo AND pre-v11): `git log -1 --format=%s | grep -cE 'REPIN-V1(0|1)-SEAT'` — expect 1; 0 => unlanded => branch F.
- v11 sheet cite TBD-verify: `docs/p3-repin-426-9.md` ABSENT as of 3818bf5; at wake fill sha via `git log --oneline -1 -- docs/p3-repin-426-9.md` — still absent => seat-5 unlanded => branch F.
- Probe extension: seat-4 probe stopped at leg 4b (stop-datum `62ac249`); seat-5 probe adds leg 4c/all-gxdl-glue — leg definitions per `docs/p3-repin-426-9.md` (sibling-owned, never edit) once landed.
- Stop-data chain expectation: `git merge-base --is-ancestor 62ac249 HEAD` YES AND `git log --oneline 62ac249..HEAD | grep -cE 'REPIN-V1(0|1)-SEAT'` == 1 (exactly one green REPIN commit atop datum); ≥2 => double-dispatch => STOP-escalate.
- New abort row: seat-5 ALSO stops at a class not covered by `dd560ff` §4 stops 1–11/stop-12 nor `5913b8b` branches B–F => do NOT dispatch a3-fix; queue stays v-series (v12+ lands first; re-arm this card at that landing).
- Same-turn re-verify @3818bf5 (2026-12-01): `9f67daf` `62ac249` ancestor-of-HEAD YES; `93f0e5fa` = waiver-LAW value, never ancestor-claimed; own-path append only, no code files read or touched, no builds, no -A/amend/push, Scott Lowry identity.
