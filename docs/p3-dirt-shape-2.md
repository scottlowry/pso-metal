# p3-dirt-shape-2 — current METAL working-tree shape (tick 2)

Lane E15 (easy) dirt-shape tick-2. `git status --porcelain` run at METAL NOW.
No dirty file contents read; no fixes applied; zero build.

## HEAD observed (write-step)
`8767f66d...` (short `8767f66`)

## Baseline (docs/p3-dirt-shape-1.md, via git show HEAD:)
- payload-class (six host/ files, modified): 6
- build/scratch-class (build/ dirs + scratch/): 6
- UNEXPECTED: 0
- total rows: 12

## Post-T3 expectation
P3-T3-SEAT-1 (eb8affe) LANDED and committed the six host/ payload files
(host/bringup/gen_ladder9_trial.py, host/bringup/hg3_trial_seam.cpp,
host/bringup/hg3_trial_test.cpp, host/bringup/include/ladder7_run_prelude.h,
host/bringup/include/ladder9_trial_prelude.h, host/bringup/ladder7_seam.cpp).
Their absence from the M-lines here is EXPECTED, not a deviation.

## Shape counts
- payload-class (six host/ files, modified): 0 (absent — committed by T3, EXPECTED)
- build/scratch-class (build/ dirs + scratch/): 6
- UNEXPECTED: 0
- total rows: 6

## Row classification
| row | class |
|---|---|
| ?? build/bringup/ | build |
| ?? build/gxdl/ | build |
| ?? build/gxwindow/ | build |
| ?? build/input/ | build |
| ?? build/vi_branch/ | build |
| ?? scratch/ | scratch |

## Notes
- No NEW modified tracked file appears beyond siblings' in-flight docs. No host/
  M-row, no docs/ index entry present — no SIBLING-INFLIGHT traffic observed.
- Every row is build/scratch-class (untracked build/ dirs + scratch/). No
  UNEXPECTED rows.

## Verdict
All 6 rows are build/scratch-class. The six payload host/ files are gone from
the M-lines exactly as expected after P3-T3-SEAT-1 committed them. No UNEXPECTED
rows; no NEW modified tracked file; no siblings' in-flight docs in the index.

Claims==docs/p3-dirt-shape-2.md
