# p3-dirt-shape-1 — current METAL working-tree shape

Lane E7 (easy) dirt-shape tick. `git status --porcelain` run at METAL HEAD.
No dirty file contents read; no fixes applied; zero build.

## HEAD observed (write-step)
`8b41d0cd1cbd7368bdbe5c1a72f54ddc4805cb98`

## Shape counts
- payload-class (six host/ files, modified): 6
- build/scratch-class (build/ dirs + scratch/): 6
- UNEXPECTED: 0
- total rows: 12

## Row classification
| row | class |
|---|---|
| M host/bringup/gen_ladder9_trial.py | payload |
| M host/bringup/hg3_trial_seam.cpp | payload |
| M host/bringup/hg3_trial_test.cpp | payload |
| M host/bringup/include/ladder7_run_prelude.h | payload |
| M host/bringup/include/ladder9_trial_prelude.h | payload |
| M host/bringup/ladder7_seam.cpp | payload |
| ?? build/bringup/ | build |
| ?? build/gxdl/ | build |
| ?? build/gxwindow/ | build |
| ?? build/input/ | build |
| ?? build/vi_branch/ | build |
| ?? scratch/ | scratch |

## Verdict
No row is neither payload-class nor build/scratch-class. Shape matches the
historical wake-cards note (6 payload + 5 build + scratch); no UNEXPECTED rows.

Claims==docs/p3-dirt-shape-1.md
