# P3-SWEEP-TICK-5 — easy-tier mechanical sweep (pso-metal)

Wave 20261202-H, lane H4. HARD CAP 25 min / 30 API calls. Zero-build, committed-reads only.
Band: commits from `41bb574` through CURRENT HEAD inclusive (18 commits; F1/F2/F5/F6/F8, N3/N4, integrator corrections, G1-G4 / BK / T6a-era traffic). NOTE: band re-resolved at commit-step — integrator commit `f9ed551` (P3-README-CHAIN-BUMP2) landed after the write-step audit head `60e42f4`; `f9ed551` audited below as row 18.
HEAD (write-step = `60e42f4`, commit-step = `f9ed5512fa7056155e1d9f108b3f6474023f11f8`).
Sweep source of truth pasted live this turn: `git log --reverse --format=%h%x20%s 41bb574..HEAD`, `git show --name-only --format='' <h>`, `git show --stat`, `git show -s --format=%s | grep Claims==stat`.
`host/` payload and the integrator's `build/`/`scratch/` working tree never read/staged/touched. Submodule gitlink `8369a016f` held. No `-A`/amend/push. Scott Lowry identity.

## Grammar model (commit-grammar template FAMILY=SWEEP-TICK N=5 kind=tick)

Three lints per commit, per brief line 21:
1. **Claims==stat / name**: parse the message `Claims==stat:` file-list, compare to `git show --name-only` — row is CLASS-MATCH or CLAIMS-NOT-STAT (name offender).
2. **Subject grammar**: subject must be `P3-[A-Z0-9-]+ ( … )` (P3- prefix, parenthetical note). Colon-form (`P3-…: …`) and non-`P3-` (freelance) subjects flagged.
3. **Meter canon spot-check** (pinned, re-measured on `git show HEAD:<blob>` same-turn): hg3 `68/67`, logo `47/41`, menu `9/8` naive/truth. Any row moved vs canon is named.

## Per-commit table

|| # | SHA | Subject | Claims==stat present | Claimed file(s) | Actual scope (`--name-only`) | Verdict |
|---|---|-----|---------|----------------------|-----------------|------------------------------|---------|
| 1 | `41bb574` | P3-METER-LEDGER-TICK-3 | YES (1 file) | `docs/p3-meter-ledger-tick-3.md` | `docs/p3-f7supply-tick-1.md` + `docs/p3-meter-ledger-tick-3.md` (2 files) | **CLAIMS-NOT-STAT** — claimed 1, actual 2 |
| 2 | `a747849` | P3-F7SUPPLY-TICK: | NO | (none) | (empty commit — 0 files) | DEVIATION — no Claims==stat; empty commit |
| 3 | `f4d2f9d` | P3-WAKEPACK-98-STAMP-1 | NO | (none) | `docs/p3-wakepack-98-stamp-1.md` | DEVIATION — no Claims==stat sentence |
| 4 | `5dbafd0` | P3-OWNER-PACK-REFRESH-1 | YES | `docs/p3-owner-pack-refresh-1.md` | `docs/p3-owner-pack-refresh-1.md` | MATCH |
| 5 | `38b4fc1` | P3-HG3-286-PREP-1 | YES | `docs/p3-hg3-286-prep-1.md` | `docs/p3-hg3-286-prep-1.md` | MATCH |
| 6 | `69c0000` | P3-README-WAIVER-FIX | YES | `README.md` | `README.md` | MATCH |
| 7 | `203f05b` | P3-BRANDKNOB-LAND-1 | YES | `host/gx/dl/gx_logo_driver.cpp` `host/gx/preview/preview.sh` `docs/p3-brandknob-land-1.md` | same 3 | MATCH (3/3, seat) |
| 8 | `2fb0156` | P3-README-CHAINROW-BK | YES | `README.md` | `README.md` | MATCH |
| 9 | `48af3e6` | Lane F8 dirt-shape tick-3 | `Claims==docs/` form | `docs/p3-dirt-shape-3.md` | `docs/p3-dirt-shape-3.md` | DEVIATION — subject freelance ("Lane F8…"); Claims line uses `Claims==docs/` not `Claims==stat:` (names match) |
| 10 | `be0fd0f` | P3-T6A-ARM-ERRATA-1 | YES | `docs/p3-t6a-arm-errata-1.md` | `docs/p3-t6a-arm-errata-1.md` | MATCH |
| 11 | `ce86e85` | P3-REPIN426-STAMP-1 | NO | (none) | `docs/p3-repin426-stamp-1.md` | DEVIATION — no Claims==stat sentence |
| 12 | `035f526` | P3-VERIFY-TICK-5: | YES | `docs/p3-verify-tick-5.md` | `docs/p3-verify-tick-5.md` | DEVIATION — subject colon-form (`P3-VERIFY-TICK-5: VERIFY-NOW…`) |
| 13 | `340b252` | P3-METER-LEDGER-TICK-4 | NO | (none) | `docs/p3-meter-ledger-tick-4.md` | DEVIATION — no Claims==stat sentence |
| 14 | `7749213` | P3-DIRT-HYGIENE-1 | YES | `.gitignore` | `.gitignore` | MATCH |
| 15 | `baa7656` | P3-T6A-LAND-1 | YES | `host/gx/dl/gx_dl.mk` `host/gx/dl/gx_logo_driver.cpp` `docs/p3-t6a-land-1.md` | same 3 | MATCH (3/3, seat) |
| 16 | `37884b7` | P3-ERRATA-FIX-5 | YES | `docs/p3-t6a-arm-errata-1.md` | `docs/p3-t6a-arm-errata-1.md` | MATCH |
| 17 | `60e42f4` | P3-HG3-2878-PREP-1 | YES | `docs/p3-hg3-2878-prep-1.md` | `docs/p3-hg3-2878-prep-1.md` | MATCH |
| 18 | `f9ed551` | P3-README-CHAIN-BUMP2 | YES | `README.md` | `README.md` (2/2 edit) | MATCH |

## Special rows — deviations

- `41bb574` P3-METER-LEDGER-TICK-3 — **CLAIMS-NOT-STAT (name offender)**. `Claims==stat:` names only `docs/p3-meter-ledger-tick-3.md` (1 file); `git show --name-only 41bb574` adds TWO files: `docs/p3-f7supply-tick-1.md` (+70/0) and `docs/p3-meter-ledger-tick-3.md` (+73/0). The message itself explains the f7supply tick was "swept into sibling 41bb574 by index-lock race" — the Claims line simply under-lists the absorbed file.
- `a747849` P3-F7SUPPLY-TICK: — no `Claims==stat` sentence; `git show --stat a747849` is an EMPTY commit (0 files). Deliverable `docs/p3-f7supply-tick-1.md` was already landed in sibling `41bb574`. Subject is colon-form, not `P3-… ( … )`.
- `f4d2f9d` P3-WAKEPACK-98-STAMP-1 — no `Claims==stat` sentence (message names the file in prose but omits the literal `Claims==stat:` form). Otherwise single-file add-only.
- `ce86e85` P3-REPIN426-STAMP-1 — no `Claims==stat` sentence (body ends `): docs/p3-repin426-stamp-1.md`). Otherwise single-file add-only.
- `340b252` P3-METER-LEDGER-TICK-4 — no `Claims==stat` sentence (body ends `...no -A/amend/push; Scott Lowry identity).`). Otherwise single-file add-only.
- `48af3e6` Lane F8 dirt-shape tick-3 — freelance subject (`Lane F8…`, no `P3-` prefix); Claims line reads `Claims==docs/p3-dirt-shape-3.md` (non-standard `Claims==docs/` form, not `Claims==stat:`). Names match 1/1, so the only defect is grammar.
- `035f526` P3-VERIFY-TICK-5: — subject colon-form (`P3-VERIFY-TICK-5: VERIFY-NOW…`), not `P3-… ( … )`. Claims==stat present and names match 1/1; defect is subject grammar.

## Meter canon spot-check (re-measured on `git show HEAD:<blob>` this turn)

| Meter | Pinned canon | Measured @HEAD (`git show HEAD:`) | Verdict |
|-------|--------------|-----------------------------------|---------|
| hg3 | 68 / 67 | `host/bringup/hg3_trial_test.cpp`: token `CHECK(` = 68, naive-line `^\s*CHECK\(` = 67 | OK / UNMOVED |
| logo | 47 / 41 | `host/gx/dl/gx_logo_driver.cpp`: token `CHECK(` = 47, naive-line `^\s*CHECK\(` = 41 | OK / UNMOVED |
| menu | 9 / 8 | `host/gx/dl/gx_menu_driver.cpp`: token `CHECK(` = 9, naive-line `^\s*CHECK\(` = 8 | OK / UNMOVED |

No canon row moved vs pinned — all three hold at HEAD.

## README-DRIFT

README.md was edited in-window by three integrator commits (`69c0000`, `2fb0156`, `f9ed551`). `f9ed551` is itself the in-place README reconciliation (T6a row landed `baa7656` + era-pin bump flip-condition-MET/seat-IN-FLIGHT). This brief is a commit-grammar sweep, not a `docs/STATUS.md`-claim touch, so no README fix is owed by this lane. README-DRIFT: NONE (no claim in this lane's scope found false).

## Totals

**18 commits audited / CLAIMS-NOT-STAT (name) 1 / missing-Claims==stat-sentence 4 / subject-grammar-fail 3 / canon OK (0 MOVED).**

- CLAIMS-NOT-STAT (name offender): `41bb574`.
- Missing literal `Claims==stat` sentence: `a747849`, `f4d2f9d`, `ce86e85`, `340b252`.
- Subject-grammar FAIL (colon-form or freelance): `a747849`, `48af3e6`, `035f526`.
- MATCH (class + grammar + names): `5dbafd0`, `38b4fc1`, `69c0000`, `203f05b`, `2fb0156`, `be0fd0f`, `7749213`, `baa7656`, `37884b7`, `60e42f4`, `f9ed551`.
