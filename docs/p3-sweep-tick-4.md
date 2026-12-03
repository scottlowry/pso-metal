# P3-SWEEP-TICK-4 — easy-tier mechanical sweep (pso-metal)

Wave 20261202, lane S2. HARD CAP 25 min / 30 API calls. Zero-build, committed-reads only.
Swept the LAST 8 commits at HEAD. HEAD (write-step + commit-step) = `e91ee90830ae18feb286da5c485c3c6862fbed3c`.
Sweep source of truth pasted live this turn: `git log -8 --format=%h%x20%s`, `git show --name-only`, `git show --numstat`, `git log -1 --format=%B | grep -i Claims==stat`.
`host/` payload and the integrator's `build/`/`scratch/` working tree never read/staged/touched. Submodule gitlink `8369a016f` held. No `-A`/amend/push. Scott Lowry identity.

## Per-commit table

| # | SHA | Subject | Claims==stat present | Claimed file(s) | Actual scope (`--name-only`) | add/del (`--numstat`) | Verdict |
|---|-----|---------|----------------------|-----------------|------------------------------|-----------------------|---------|
| 1 | `3ed78eb` | P3-R3-STATUS-REFRESH-3 | YES | `docs/STATUS.md` | `docs/STATUS.md` | +6 / −0 (single-file add-only) | MATCH |
| 2 | `fd76e85` | P3-VERIFY-TICK-3 | **NO** | (none in message) | `docs/p3-verify-tick-3.md` | +101 / −0 (single-file add-only) | DEVIATION — missing literal Claims==stat sentence |
| 3 | `bfd5d8d` | P3-WAKECARDS-REFRESH-3 | **NO** | (none in message) | `docs/p3-wake-cards-45-1.md` | +10 / −0 (single-file add-only) | DEVIATION — missing literal Claims==stat sentence |
| 4 | `9c958ee` | P3-SEQ6-ERRATUM-1 | YES | `docs/p3-seq6-erratum-1.md` | `docs/p3-seq6-erratum-1.md` | +102 / −0 (single-file add-only) | MATCH |
| 5 | `40584e1` | P3-T9C-STALENESS-2 | YES | `docs/p3-t9c-staleness-2.md` | `docs/p3-t9c-staleness-2.md` | +72 / −0 (single-file add-only) | MATCH |
| 6 | `eb8affe` | P3-T3-SEAT-1 | YES | 6 `host/bringup/` paths (see below) | same 6 paths (see below) | mixed add/del (see below) | MATCH (6/6 names exact) |
| 7 | `677d21f` | P3-METER-TICK-2 | YES | `docs/p3-meter-tick-2.md` | `docs/p3-meter-tick-2.md` | +62 / −0 (single-file add-only) | MATCH |
| 8 | `152d4df` | P3-SWEEP-TICK-3 | YES | `docs/p3-sweep-tick-3.md` | `docs/p3-sweep-tick-3.md` | +31 / −0 (single-file add-only) | MATCH |

## Special row — P3-T3-SEAT-1 (`eb8affe`), 6-file `host/` seat commit

Seat-commit scope law differs by design: multi-file is a MATCH when the six claimed names match the six actual names exactly.

Claimed in `Claims==stat:` line:
`host/bringup/gen_ladder9_trial.py`, `host/bringup/hg3_trial_seam.cpp`, `host/bringup/hg3_trial_test.cpp`, `host/bringup/include/ladder7_run_prelude.h`, `host/bringup/include/ladder9_trial_prelude.h`, `host/bringup/ladder7_seam.cpp`

Actual scope (`git show --name-only eb8affe`) — exact 6/6 match:
| Path | add | del |
|------|-----|-----|
| `host/bringup/gen_ladder9_trial.py` | 34 | 1 |
| `host/bringup/hg3_trial_seam.cpp` | 21 | 5 |
| `host/bringup/hg3_trial_test.cpp` | 74 | 8 |
| `host/bringup/include/ladder7_run_prelude.h` | 9 | 1 |
| `host/bringup/include/ladder9_trial_prelude.h` | 52 | 3 |
| `host/bringup/ladder7_seam.cpp` | 1 | 0 |

Verdict: MATCH — all six claimed names present, no extra/missing paths; mixed add/del shape is correct for a seat commit that edits existing files.

## Totals

**MATCH 6 / DEVIATION 2** (both deviations = missing the literal `Claims==stat` sentence, per commit-grammar template; both are otherwise single-file add-only docs commits).

DEVIATION rows:
- `fd76e85` P3-VERIFY-TICK-3 — no `Claims==stat` sentence in message.
- `bfd5d8d` P3-WAKECARDS-REFRESH-3 — no `Claims==stat` sentence in message (message names the file but omits the literal `Claims==stat:` form).
