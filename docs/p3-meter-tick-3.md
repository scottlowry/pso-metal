# P3-METER-TICK-3 — four-file meter census, POST-T3 world (easy tier, lane E9)

ZERO-BUILD docs lane. Meter census re-run at current HEAD where **T3 has LANDED**
(`eb8affe` = P3-T3-SEAT-1). Every count via `git show HEAD:<path> | grep`
(working tree never read as source — `host/bringup/hg3_trial_test.cpp` is T3 payload,
read via `git show HEAD:` only). Same four-file census shape as
`docs/p3-meter-tick-2.md` (method read via `git show HEAD:` for precedent). No fixes, no
working-tree reads, no builds, no upstream writes. Submodule `external/pso-decomp` gitlink
`8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree verified same-turn, checkout never read
as source.

HEAD resolved same-turn at write and commit (`git rev-parse HEAD`); the tree drifts under
concurrent sibling commits — census re-run against the live HEAD per NAME LAW. Ledger source:
`docs/p3-meter-ledger-1.md` (`git show HEAD:`).

Measurement law (ledger §0 / tick-2): naive = `grep -c "CHECK("` (includes the `#define`
decl line); call-site-anchored = `grep "CHECK(" | grep -v '^[[:space:]]*#'` = truth meter;
spawn_canary lines = `grep -c 'spawn_canary('` (1 definition + call-sites), spawn_canary
calls = call-sites only (definition excluded).

## 0. Anchored T3 landing (cited for every hg3 flip)

```
eb8affe P3-T3-SEAT-1 — ... hg3 meter 64/63 -> 68/67 (T-d = the entire +4, t23 section 2 law);
    g9_log ramp 256->512 ... Claims==stat: host/bringup/hg3_trial_test.cpp, ... (6 files).
```

`git log --oneline -1 --grep='^P3-T3-SEAT-1 '` → `eb8affe`;
`git merge-base --is-ancestor eb8affe HEAD` → YES (T3 is in history at every read this turn).

## 1. Four-file meter census table (committed HEAD `aec9ca1`)

| file | naive `CHECK(` | call-site `CHECK(` | RB_CANARY_MAX row (sed -n) | spawn_canary lines | spawn_canary calls |
|---|---|---|---|---|---|
| `host/gx/dl/gx_logo_driver.cpp` | 42 | 41 | none | 0 | 0 |
| `host/gx/dl/gx_menu_driver.cpp` | 9 | 8 | `57:#define RB_CANARY_MAX 12` | 13 | 12 |
| `host/bringup/hg3_walk_test.cpp` | 27 | 26 | none | 0 | 0 |
| `host/bringup/hg3_trial_test.cpp` | 68 | 67 | none | 0 | 0 |

Notes:
- `hg3_trial_test.cpp` census taken from `git show HEAD:` blob only (T3 payload, working
  file never opened). Its naive 68 / call-site 67 = label 68 / truth 67, the T3 +4.
- `gx_menu_driver.cpp` RB_CANARY_MAX holds `12` @:57; spawn_canary = 12 call-sites in
  `main()` + 1 definition line = 13 lines (ledger's "13 lines / 12 calls" grammar). The
  naive `grep -c 'spawn_canary('` = 13 includes the `static int spawn_canary` definition;
  the call-site count excludes it → 12, matching tick-2.
- `gx_logo_driver.cpp`, `hg3_walk_test.cpp`, `hg3_trial_test.cpp` carry no RB_CANARY_MAX.

## 2. Reconciliation — tick-2 value vs CURRENT value

Reconciled against `docs/p3-meter-tick-2.md` rows and `docs/p3-meter-ledger-1.md` §8/§9.
Flip column: **HOLDS** = unchanged (no flip) · **EXPLAINED** = moved by T3 landing
(`eb8affe`, cited above) · **STALE-NEEDS-ATTENTION** = value conflicts with a live grep and
needs a follow-up adjudication.

| file | row | tick-2 value | CURRENT @aec9ca1 | flip |
|---|---|---|---|---|
| `gx_logo_driver.cpp` | naive CHECK | 42 | 42 | HOLDS (driver 42 = TRUTH, ledger §9 / ERRATA-6) |
| `gx_logo_driver.cpp` | call-site CHECK | 41 | 41 | HOLDS |
| `gx_logo_driver.cpp` | RB_CANARY_MAX | none | none | HOLDS |
| `gx_logo_driver.cpp` | spawn_canary lines / calls | 0 / 0 | 0 / 0 | HOLDS |
| `gx_menu_driver.cpp` | naive CHECK | 9 | 9 | HOLDS (post-R-c' 9 = ledger §8 target) |
| `gx_menu_driver.cpp` | call-site CHECK | 8 | 8 | HOLDS |
| `gx_menu_driver.cpp` | RB_CANARY_MAX @:57 | 12 | 12 | HOLDS (post-R-c' GO-4 target 12 = TRUTH) |
| `gx_menu_driver.cpp` | spawn_canary lines | 13 | 13 | HOLDS |
| `gx_menu_driver.cpp` | spawn_canary calls | 12 | 12 | HOLDS (definition excluded; matches tick-2) |
| `gx_menu_driver.cpp` | A88C5A36FCE92E31 (chrome-page CHECK) | 2 | 2 | HOLDS (≥1 target = TRUTH) |
| `hg3_walk_test.cpp` | naive CHECK | 27 | 27 | HOLDS (walk meter const 26 truth / 27 label) |
| `hg3_walk_test.cpp` | call-site CHECK | 26 | 26 | HOLDS |
| `hg3_walk_test.cpp` | RB_CANARY_MAX | none | none | HOLDS |
| `hg3_walk_test.cpp` | spawn_canary lines / calls | 0 / 0 | 0 / 0 | HOLDS |
| `hg3_trial_test.cpp` | hg3 label (naive CHECK) | 64 | **68** | **EXPLAINED** — T3 landing `eb8affe` (+4 = T-d block, t23 §2 law) |
| `hg3_trial_test.cpp` | hg3 truth (call-site CHECK) | 63 | **67** | **EXPLAINED** — T3 landing `eb8affe` (+4) |
| `hg3_trial_test.cpp` | RB_CANARY_MAX | none | none | HOLDS |
| `hg3_trial_test.cpp` | spawn_canary lines / calls | 0 / 0 | 0 / 0 | HOLDS |

Drift band this turn `8767f66..aec9ca1` = three DOCS-only sibling commits
(P3-FORK-PARITY-3, P3-PUBLIC-STATUS-4, p3-dirt-shape-2 / E15);
`git diff --stat 8767f66..aec9ca1 -- host/` = EMPTY ⇒ the four census files were not touched
by drift, so tick-2 values remain comparable. hg3_trial_test.cpp was modified ONLY by
`eb8affe` between tick-2 HEAD (`152d4df`) and now:
`git log --oneline 152d4df..eb8affe -- host/bringup/hg3_trial_test.cpp` shows `eb8affe`;
`git log --oneline eb8affe..HEAD -- host/bringup/hg3_trial_test.cpp` = EMPTY (no post-T3 edits).

## 3. Ledger reconciliation

- Ledger §9 **T3** row: hg3 **68 label / 67 truth** was recorded `STALE-BY-LANDING`
  (live was 64/63 at ledger-write `73e3e83`). CURRENT HEAD confirms 68/67 ⇒ the
  EXPECTED-AT-LANDING is now **MET** (T3 `eb8affe` landed).
- Ledger §8 post-R-c' targets (RB_CANARY_MAX 12, CHECK 9, spawn 13/12, A88C5A36≥1) all
  MATCH the current live grep for `gx_menu_driver.cpp` — no STALE-NEEDS-ATTENTION.
- `hg3_trial_seam.cpp` g9_log cap `256 → 512` (T3 H6) — not one of the four census files,
  noted for completeness; live @HEAD = `g9_log[512]`, consistent with T3 landing.
- No STALE-NEEDS-ATTENTION rows: every census value resolves to a TRUTH or an EXPLAINED
  (T3) row.

## 4. Verdict

**CENSUS HOLDS at post-T3 HEAD.** Three of four files are byte-identical to tick-2
(driver 42/41, menu 9/8 + RB_CANARY_MAX 12 + spawn 13/12 + A88C5A36 2, walk 27/26). The sole
flip is `hg3_trial_test.cpp` label 64→68 / truth 63→67, fully explained by T3 landing
`eb8affe` (P3-T3-SEAT-1), the entire +4 from the T-d HG3.282 block per t23 §2 law — and the
ledger's EXPECTED-AT-LANDING 68/67 is now MET. Zero deviations, zero STALE-NEEDS-ATTENTION.

Discipline: zero builds; committed reads only (`git show HEAD:`); `hg3_trial_test.cpp`
working tree never read/staged; submodule gitlink `8369a016f` ls-tree same-turn, checkout
untouched; own-path append-only exactly `docs/p3-meter-tick-3.md`; no -A/amend/push;
Scott Lowry identity; disc paths never printed.

Claims==stat: docs/p3-meter-tick-3.md (1 file).
