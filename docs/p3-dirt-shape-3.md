# p3-dirt-shape-3 — current METAL working-tree shape (tick 3)

Lane F8 (easy) dirt-shape tick-3. `git status --porcelain` run at METAL NOW.
No dirty file contents read; no fixes applied; zero build.

## HEAD observed (write-step)
`203f05b24db76a143900a07a18650453bfbd232e` (short `203f05b`)

## Baseline (docs/p3-dirt-shape-2.md, via git show HEAD:)
- payload-class (six host/ files, modified): 0 (absent — committed by T3, EXPECTED)
- build/scratch-class (build/ dirs + scratch/): 6
- UNEXPECTED: 0
- total rows: 6

## Post-T3 expectation
P3-T3-SEAT-1 (eb8affe) still holds the six host/ payload files committed; their
absence from the M-lines is EXPECTED. The BK SEAT lane may legitimately edit
host/gx/ files (host/gx/dl/gx_logo_driver.cpp, gx_menu_driver.cpp, preview.sh)
and host/bringup files WHILE RUNNING — such M-rows would be SEAT-INFLIGHT, not
a deviation. Sibling staged 'A' docs would be SIBLING-INFLIGHT.

## Shape counts
- payload-class (six host/ files, modified): 0 (absent — committed by T3, EXPECTED)
- build/scratch-class (build/ dirs + scratch/): 6
- SEAT-INFLIGHT (host/gx/ + host/bringup M-rows): 0
- SIBLING-INFLIGHT (staged 'A' docs): 0
- UNEXPECTED: 2 (cerr.log, err.log — new untracked error logs, not in baseline shape)
- total rows: 8

## Row classification
| row | class |
|---|---|
| ?? build/bringup/ | build |
| ?? build/gxdl/ | build |
| ?? build/gxwindow/ | build |
| ?? build/input/ | build |
| ?? build/vi_branch/ | build |
| ?? scratch/ | scratch |
| ?? cerr.log | UNEXPECTED |
| ?? err.log | UNEXPECTED |

## Notes
- Two NEW untracked error-log files (cerr.log, err.log) appeared since tick-2's
  6-row baseline. They are neither build/ dirs, scratch/, the six host/ payload
  files, a BK SEAT-inflight host/gx/ or host/bringup M-row, nor a sibling staged
  docs entry — so per lane law they are UNEXPECTED. Their contents were not read.
- No M-row on any host/gx/ or host/bringup file: no SEAT-INFLIGHT traffic seen.
- No staged 'A' docs in the index: no SIBLING-INFLIGHT traffic seen.
- No host/ payload M-row (the six files remain committed-clean, as expected).

## Verdict
8 rows: 6 build/scratch-class + 2 UNEXPECTED (cerr.log, err.log). The six payload
host/ files stay absent exactly as expected after P3-T3-SEAT-1. No SEAT-INFLIGHT
host/gx/ or host/bringup M-row and no SIBLING-INFLIGHT staged docs. The two new
error-log files are the only drift from tick-2's baseline and are flagged
UNEXPECTED, not silently passed.

Claims==docs/p3-dirt-shape-3.md
