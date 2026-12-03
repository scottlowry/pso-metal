# P3-METER-TICK-2 — four-file meter census (easy tier, lane E3)

ZERO-BUILD docs lane. Meter census at committed HEAD only, every count via
`git show HEAD:<path> | grep` (working tree never read — `host/bringup/hg3_trial_test.cpp`
is QUARANTINED integrator T3 payload, read via `git show HEAD:` only). No fixes, no
working-tree reads, no builds, no upstream writes. Submodule `external/pso-decomp`
gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree verified same-turn, checkout
never read as source.

Intake HEAD `152d4dfd999ba50c3fdd9e044ec01db16f0801aa` (re-resolved same-turn; drifted from
the brief's `8b41d0c` because a sibling lane committed — census re-run against the live HEAD,
per NAME LAW). Ledger source: `docs/p3-meter-ledger-1.md` (`git show HEAD:`).

Measurement law (ledger §0): naive = `grep -c "CHECK("` (includes the `#define` decl line);
call-site-anchored = `grep "CHECK(" | grep -v '^[[:space:]]*#'` = truth meter.

## 0. Meter census table (committed HEAD `152d4df`)

| file | naive `CHECK(` | call-site `CHECK(` | RB_CANARY_MAX row (sed -n) | spawn_canary lines | spawn_canary calls |
|---|---|---|---|---|---|
| `host/gx/dl/gx_logo_driver.cpp` | 42 | 41 | none | 0 | 0 |
| `host/gx/dl/gx_menu_driver.cpp` | 9 | 8 | `57:#define RB_CANARY_MAX 12` | 13 | 12 |
| `host/bringup/hg3_walk_test.cpp` | 27 | 26 | none | 0 | 0 |
| `host/bringup/hg3_trial_test.cpp` | 64 | 63 | none | 0 | 0 |

Notes:
- `gx_menu_driver.cpp` RB_CANARY_MAX holds `12` @:57; spawn_canary = 12 call-sites in `main()`
  + 1 definition line = 13 lines (ledger's "13 lines / 12 calls" grammar).
- `gx_logo_driver.cpp`, `hg3_walk_test.cpp`, `hg3_trial_test.cpp` carry no RB_CANARY_MAX.
- `hg3_trial_test.cpp` census taken from `git show HEAD:` blob only (quarantined working file
  never opened).

## 1. Ledger reconciliation — each row STALE or HOLDS

Compared against `docs/p3-meter-ledger-1.md` ERRATA-7 §8 "Intake grep truth" and §9
per-seat governing values. Ledger §8 recorded a **pre-R-c snapshot** for the menu; the R-c
trio has since landed (ledger P3-L2-STAMP-5: RB_CANARY_MAX 12, CHECK 9, spawn 13/12,
A88C5A36≥1). Rows marked STALE-BY-LANDING are the superseded pre-landing snapshot, not an error.

| ledger row (source) | ledger §8 live value | live @152d4df | verdict |
|---|---|---|---|
| driver `gx_logo_driver.cpp` naive / call-site (§8 + §9 TRUTH) | 42 / 41 | 42 / 41 | HOLDS |
| `gx_menu_driver.cpp:57` RB_CANARY_MAX §8 "8 live (target 12)" | 8 | 12 @:57 | STALE-BY-LANDING (§8 live); post-R-c 12 HOLDS |
| `gx_menu_driver.cpp` CHECK file-grep §8 "8 (target 9)" | 8 | 9 | STALE-BY-LANDING (§8 live); 9 HOLDS |
| `gx_menu_driver.cpp` spawn_canary §8 "9 lines / 8 calls" | 9 / 8 | 13 / 12 | STALE-BY-LANDING (§8 live); 13/12 HOLDS |
| `gx_menu_driver.cpp` A88C5A36FCE92E31 §8 "0 (target ≥1)" | 0 | 2 | STALE-BY-LANDING (§8 live); ≥1 HOLDS |
| `hg3_walk_test.cpp` walk meter (§2/§9 const "26") | 26 | 26 (naive 27) | HOLDS |
| `hg3_trial_test.cpp` hg3 label 64 / truth 63 (§8 + ERRATA-6) | 64 / 63 | 64 / 63 | HOLDS |

## 2. Verdict

**CENSUS HOLDS** against the ledger's governing TRUTH rows for all four files. The only STALE
rows are the ERRATA-7 §8 pre-R-c menu snapshot (RB_CANARY_MAX 8 → 12, CHECK 8 → 9, spawn 9/8 →
13/12, A88C5A36 0 → 2) — superseded by the landed R-c trio (STALE-BY-LANDING). driver 42/41,
walk 26, and hg3 64/63 all HOLDS unchanged. No deviations in the four-file census.

Discipline: zero builds; committed reads only (`git show HEAD:`); `hg3_trial_test.cpp`
working tree never read/staged; submodule gitlink `8369a016f` ls-tree same-turn, checkout
untouched; own-path append-only exactly `docs/p3-meter-tick-2.md`; no -A/amend/push;
Scott Lowry identity; disc paths never printed.

Claims==stat: docs/p3-meter-tick-2.md (1 file).
