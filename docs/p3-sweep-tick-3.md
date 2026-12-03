# P3-SWEEP-TICK-3 (easy-tier mechanical sweep re-check of last 12 lane commits; claims==stat vs --stat per row)

HEAD at sweep start: b9d802eb96df9cc481447eb9ffa33f21c5051d5f
Scope: last 12 commits at HEAD, `git log -12 --format=%h%x20%s`, each verified with `git show --stat --format=%s <sha>` against the `Claims==stat` line in its own commit message. Single-file scope + add/del shape per row. No fixes applied.

| sha | commit subject | claimed file (Claims==stat) | actual file(s) via --stat | add/del | verdict |
|-----|----------------|-----------------------------|---------------------------|---------|---------|
| b9d802e | E7 dirt-shape tick: 12 rows, 6 payload + 5 build + scratch, 0 UNEXPECTED | (none — no Claims==stat line) | docs/p3-dirt-shape-1.md | +35 / 0 | DEVIATION: no Claims==stat line; actual scope single-file 1 file +35 |
| 8b41d0c | P3-SWEEP-TICK-2 | docs/p3-sweep-tick-2.md | docs/p3-sweep-tick-2.md | +24 / 0 | MATCH |
| e9260a9 | P3-VERIFY-TICK-2 | docs/p3-verify-tick-2.md | docs/p3-verify-tick-2.md | +12 / 0 | MATCH |
| 3447888 | P3-WAKECARDS-REFRESH-2 | docs/p3-wake-cards-45-1.md | docs/p3-wake-cards-45-1.md | +6 / 0 | MATCH |
| bface5f | P3-T2L-STAMP-7 sliceprediff | docs/p3-t3-sliceprediff-1.md | docs/p3-t3-sliceprediff-1.md | +5 / 0 | MATCH |
| 923c8c8 | P3-T2L-STAMP-8 t9c-arm | docs/p3-t9c-arm-1.md | docs/p3-t9c-arm-1.md | +5 / 0 | MATCH |
| 19e25d6 | P3-STATUS-REFRESH-2 | docs/STATUS.md | docs/STATUS.md | +6 / 0 | MATCH |
| e6ee12a | P3-T2L-STAMP-6 meter-ledger | docs/p3-meter-ledger-1.md | docs/p3-meter-ledger-1.md | +21 / 0 | MATCH |
| 0d319be | P3-T2L-STAMP-5 bkt6a-wakeprep | docs/p3-bkt6a-wakeprep-1.md | docs/p3-bkt6a-wakeprep-1.md | +16 / 0 | MATCH |
| 970bdd2 | P3-T2L-STAMP-4 t4synth-precheck | docs/p3-t4synth-precheck-1.md | docs/p3-t4synth-precheck-1.md | +26 / 0 | MATCH |
| 15c9b07 | P3-T2L-STAMP-3 t4synth-wakeprep | docs/p3-t4synth-wakeprep-1.md | docs/p3-t4synth-wakeprep-1.md | +21 / 0 | MATCH |
| a859047 | P3-T2L-STAMP-2 t3-wakeprep | docs/p3-t3-wakeprep-1.md | docs/p3-t3-wakeprep-1.md | +21 / 0 | MATCH |

## STALE / DEVIATION rows

- **DEVIATION — b9d802e (E7 dirt-shape tick):** commit subject carries no `Claims==stat` line, so there is nothing to match. Actual `--stat` scope is single-file `docs/p3-dirt-shape-1.md`, +35 insertions, 0 deletions. No multi-file finding. Flagged per NAME/REPORT law (never silently pass a row); not a P3 commit, convention gap only.

## Sweep summary

- 12 commits at HEAD swept. 11/11 P3 commits have a `Claims==stat` line that matches their actual single-file scope and add-only shape (+N/0).
- 1 deviation (b9d802e): missing `Claims==stat` line; actual scope still single-file, no multi-file scope breach.
- host/ working-tree payload files (6) never read/staged/touched (committed reads only); submodule gitlink 8369a016f untouched; no build; no -A/amend/push/kanban; disc paths never printed.

Claims==stat: docs/p3-sweep-tick-3.md (1 file).
