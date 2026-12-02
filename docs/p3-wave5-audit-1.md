# P3-WAVE5-AUDIT-1 — wave-5 consolidation audit (zero-build, read-only + 1 own-path doc)

Snapshot HEAD (audit write-time): `d0b7fd5` (P3-RACE-ERRATA-3). Scope: every lane commit in `f261291..HEAD` (inclusive-to-tip), 28 commits. Committed reads only (`git show` / `git grep` / `git ls-tree` / `git status --porcelain` / `gh pr view 433` READ-ONLY). Working tree never read as source; 3 dirty trio files (`gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh` — live R-c' seat-lane payload) NEVER read/staged/touched; in-flight sibling docs (`docs/p3-t2-wakeprep-1.md`, `docs/p3-runbook-precheck-1.md`, `docs/p3-title-naming-evidence-1.md`, `docs/p3-dispatch-pack-2.md`, `docs/p3-t5dblrun-reaudit-1.md` — whichever existed) NEVER staged/touched. Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, untouched. No -A/amend/push/kanban/builds. Identity Scott Lowry <Scott@ScottLowry.net>. No gh mutations. No stamps fired.

Live state at snapshot HEAD `d0b7fd5` (git status --porcelain, same-turn): 3 ` M` trio; untracked = 5 `build/` dirs (`build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/`) + `scratch/` = 6 lines; staged set EMPTY. Gitlink `8369a016f…` ✓. Committed driver: RB_CANARY_MAX 8 @`:57`; hg3 truth 63 / label 64; g9_log 256 @`:28`; preview alternation 6-subject needle count==1; title surface absent.

## 1. Per-commit claims==stat table

| Commit | Claims line | Stat | Verdict |
|---|---|---|---|
| 43b4e86 | **none** (message has no Claims==stat) | docs/p3-fork-hygiene-1.md +71 (1 file) | CITE-ROT — claims line absent; stat matches stated doc |
| 303cb7e | docs/STATUS.md (1 file) | docs/STATUS.md +5 | OK |
| 99b5295 | docs/STATUS.md (1 file) | docs/STATUS.md +5 | OK |
| 5e3e2fe | docs/p3-t4synth-precheck-1.md (1 file) | docs/p3-t4synth-precheck-1.md +158 | OK |
| 6b8dd6b | README.md (1 file) | README.md +5 | OK |
| ad02b80 | README.md (1 file) | README.md +5 | OK |
| cda1128 | docs/p3-t3-arm-1.md (1 file) | docs/p3-intake-pack-1.md +138 **+** docs/p3-t3-arm-1.md +5 | **SWEPT** — claims 1 file; stat 2 files (intake-pack-1.md swept in by shared-index race; disclosed in race-errata-2) |
| 4ac2e7f | docs/p3-intake-pack-1.md (1 file) | docs/p3-title-debt-census-1.md +105 (1 file) | **SWEPT** — claims intake-pack-1.md; stat is the sibling census file (race-errata-2 disclosure: title-debt-census-1 = owner-commit-or-4ac2e7f) |
| c3ed698 | docs/p3-oldpol-reaudit-1.md (1 file) | docs/p3-oldpol-reaudit-1.md +103 | OK |
| aef5e5e | docs/p3-rc2-retype-1.md (1 file) | docs/p3-rc2-retype-1.md +129 | OK |
| d8d730f | docs/p3-intake-pack-1.md (1 file) | docs/p3-intake-pack-1.md +6 | OK (authoritative intake-pack-1 landing per race-errata-2) |
| f05bdb0 | docs/p3-oldpol-switch-1.md (1 file) | docs/p3-oldpol-switch-1.md +17 | OK |
| 87ff5d5 | docs/p3-supply-ask-consol-2.md (1 file) | docs/p3-supply-ask-consol-2.md +5 | OK |
| 95b7364 | docs/p3-meter-ledger-1.md (1 file) | docs/p3-meter-ledger-1.md +5 | OK |
| 064b0e7 | docs/p3-t4synth-arm-1.md (1 file) | docs/p3-t4synth-arm-1.md +5 | OK |
| 59066c4 | docs/p3-owner-pack-1.md (1 file) | docs/p3-owner-pack-1.md +43 | OK |
| 886f2cf | docs/p3-race-errata-1.md (1 file) | docs/p3-race-errata-1.md +9 | OK |
| 0801757 | docs/p3-mergeday-precode-1.md (1 file) | docs/p3-mergeday-precode-1.md +127 | OK |
| 29d4c16 | docs/p3-t4bytes-reaudit-1.md (1 file) | docs/p3-t4bytes-reaudit-1.md +110 | OK |
| 854a225 | docs/p3-bkt6a-reaudit-1.md (1 file) | docs/p3-bkt6a-reaudit-1.md +100 | OK (identity: "Scott at ScottLowry.net" — non-canonical author email) |
| b692adf | docs/p3-t4synth-arm-1.md (1 file) | docs/p3-t4synth-arm-1.md +10 | OK |
| 5d6801c | docs/p3-t4-arm-1.md (1 file) | docs/p3-t4-arm-1.md +11 | OK |
| e7c9431 | docs/p3-bkt6a-arm-1.md (1 file) | docs/p3-bkt6a-arm-1.md +2 | OK |
| 597e6cf | docs/p3-openset-prescreen-2.md (1 file) | docs/p3-openset-prescreen-2.md +20 | OK |
| 579217b | "Explicit pathspec over this doc only" (claims 1 doc = rc-reseat-stop-1.md) | docs/p3-dispatch-pack-2.md +98 **+** docs/p3-rc-reseat-stop-1.md +69 | **SWEPT** — bare-commit swept sibling in-flight docs/p3-dispatch-pack-2.md; pathspec claim false (disclosed by race-errata-3, d0b7fd5) |
| fc6dd13 | docs/p3-dispatch-pack-2.md (1 file) | docs/p3-dispatch-pack-2.md +16 **+** docs/p3-title-naming-evidence-1.md +77 | **SWEPT** — claims 1 file; stat 2 files (sibling in-flight docs/p3-title-naming-evidence-1.md swept in); **NOT disclosed** by race-errata-3 (d0b7fd5 discloses only the 579217b sweep) |
| 1bade09 | docs/p3-t2-wakeprep-1.md (1 file) | docs/p3-t2-wakeprep-1.md +146 | OK |
| d0b7fd5 | docs/p3-race-errata-1.md (1 file) | docs/p3-race-errata-1.md +7 | OK |

Tally: 28 commits — 22 OK · 4 SWEPT (cda1128, 4ac2e7f, 579217b, fc6dd13) · 1 CITE-ROT (43b4e86, claims line absent) · 1 noted (854a225 identity, not a claims/stat mismatch).

**Sweeps are disclosed on record for cda1128 / 4ac2e7f (race-errata-2, 886f2cf) and 579217b (race-errata-3, d0b7fd5); the fc6dd13 sweep of docs/p3-title-naming-evidence-1.md is NOT disclosed by race-errata-3 — flagged here, never re-screened.** No commits amended (no-amend law honored); trio never swept by any commit in range.

## 2. Consistency pairs at HEAD `d0b7fd5`

### Pair 1 — t4-arm-1 stamped state vs t4bytes-reaudit verdicts
- Stamp (5d6801c, fired at b692adf): Row 1 dirt BROKEN (3 M; wake must expect 3 M + untracked build/×5 + scratch/); Row 2 RB_CANARY_MAX 7→8 @:57; Row 3 pointer gate POINTER-ACTIVE / SEAT-READY: NO; Row 4 T2/T3 unlanded — abort row 1 FIRES.
- Reaudit verdicts (29d4c16, queued stamp lines NOT fired): §2 dirt BROKEN (same); §2 RB_CANARY_MAX SHIFT 7→8; §3 pointer gate BROKEN (same); §1/§2 abort row 1 FIRES (same). **3 of 4 rows consistent; Row 1's untracked expectation differs in one clause:** the fired stamp carries "3 M + untracked build/×5 + scratch/" (6 lines) while the reaudit's queued line carries "3 M + untracked build/+scratch/ (+ sibling untracked doc)" (7 lines). At HEAD `d0b7fd5` the 6-line shape is correct again (the in-flight doc `docs/p3-t2-wakeprep-1.md` was committed by 1bade09). The fired stamp is NOT stale at HEAD; the reaudit's queued "+ sibling doc" clause is. **Drift to queue, not to fire (SQ1).**
- Card stays PARKED in both. T2/T3 still unlanded (subjects 0; g9_log 256 @:28; hg3 truth 63/label 64) at snapshot. Repo tip unchanged since: committed driver still RB_CANARY_MAX 8 @:57; alternation 6-subject needle count==1; title surface absent.

### Pair 2 — t4synth-arm-1 stamp vs precheck 5e3e2fe rows
- Stamp (b692adf, re-verified at 29d4c16): (1) H-B anchor SHIFT :96-102 → :107-110 (gxh_dl_draw_plate); (2) §5 fnv py3 bug (golden 0xfc1f1eb79cb71a66 STANDS); (3) §8 ??-shape stale (card "+ sibling docs" tail; live at 29d4c16 = 5 build/ + scratch/ + 1 in-flight sibling doc docs/p3-bkt6a-reaudit-1.md); (4) verdict needs only a stamp; P1 SATISFIED-SINCE; dispatch gate NOT met; paper SEAT-READY, PARKED.
- Precheck (5e3e2fe, at f261291): H-B SHIFT :96-102 → :107-110 (same); fnv py3 bug (same); §8 "??" shape: "5 build/ dirs + scratch/ only (no sibling docs untracked)" — **the opposite of the stamp's at-29d4c16 shape** (precheck was at f261291 where no sibling doc was untracked; the stamp at 29d4c16 found one). P1 SATISFIED-SINCE (same); P2/P3/P4/B4 unchanged UNSATISFIED (same); paper SEAT-READY, dispatch NOT met (same).
- **H-B and fnv rows: fully consistent. The ??-shape rows disagree in composition because the in-flight sibling doc appeared/landed between the two write-step heads — each is true at its own write-step.** At snapshot HEAD `d0b7fd5` the live shape is 6 lines (5 build/ + scratch/), no sibling docs untracked — the precheck's shape claim is true again; the arm-card §8 landed text ("+ live sibling docs") is stale. Docs still asserting the stale "+ sibling docs" shape: p3-t4synth-arm-1.md §8 line 88 (VERIFY-NOW intake block) + line 117 (prior-state); p3-dispatch-pack-2.md baseline (bkt6a-reaudit-1.md in-flight — stale); p3-wake-cards-45-1.md line 41 ("live 8"); p3-anchor-audit-5.md drift note (iv) ("3 sibling untracked docs"); p3-t2-verifystamp-1.md row 22 (self-corrected in-doc, marked STALE); p3-t2-wakeprep-1.md row 22 + baseline (bkt6a-reaudit-1.md in-flight — stale; its drift disclosure "3 M trio + 6 untracked" is true at snapshot). **The precheck's §3/§4 "no sibling docs untracked" shape holds at snapshot; SQ2/SQ3.**

### Pair 3 — mergeday-precode 0801757 #433 sha binding (a033e672) vs live watcher head
- Doc (0801757, line 7/18/86/102/127): #433 head `a033e672b6beb6f70c91265a62bf5edf447989ef` (force-pushed mid-session; 7821aaa2 rows SUPERSEDED; CI NOT YET REPORTED). #432 `600df0d16cae897c1eaee839504b10a25ce11324` unchanged.
- Live `gh pr view 433 --json headRefOid,state,mergeable` at snapshot: headRefOid = **a033e672b6beb6f70c91265a62bf5edf447989ef** — **UNCHANGED** (OPEN, MERGEABLE, updated 2026-12-02T17:41:57Z, CI unreported). No drift; no re-screen. openset-prescreen-2.md (597e6cf) carries the same a033e672 binding — consistent.

## 3. Stamp-queue list (fire nothing — successor stamps)

- **SQ1** — docs/p3-t4bytes-reaudit-1.md §4 queued stamp line 1 ("+ sibling untracked doc" clause) — refresh to snapshot shape: 3 M + untracked (5 build/ dirs + scratch/ = 6 lines; no sibling docs untracked at HEAD `d0b7fd5`). The fired t4-arm-1 stamp (5d6801c) already carries the 6-line shape — consistent, no re-stamp needed for the card itself.
- **SQ2** — docs/p3-t4synth-arm-1.md §8 landed text (line 88 VERIFY-NOW block + line 117 prior-state): "+ live sibling docs" / "+ sibling docs" tail stale → successor stamp: live ?? = 5 build/ dirs + scratch/ (6 lines; no sibling docs untracked at HEAD `d0b7fd5`). Landed text never rewritten; append-only.
- **SQ3** — docs/p3-t4synth-precheck-1.md §3/§4 ("?? = 5 build/ dirs + scratch/ (no sibling docs)"): holds at snapshot — no stamp; note the earlier 29d4c16 flip and that the precheck's own §4 "stale" verdict was correct at its write-step.
- **SQ4** — docs/p3-morning-runbook-1.md lines 18/53/233 ("0 tracked dirt · 5 build/ dirs + scratch/ untracked"): stale at snapshot (3 M trio live) → successor stamp: 3 M trio + 6 untracked lines (5 build/ + scratch/); NO M/A/D claim is false.
- **SQ5** — docs/p3-dispatch-pack-2.md baseline (fc6dd13): "Untracked: 5 build/ dirs + scratch/ + docs/p3-bkt6a-reaudit-1.md (in-flight)" — stale (bkt6a-reaudit committed at 854a225; no sibling doc untracked) → successor stamp: 6 lines (5 build/ + scratch/).
- **SQ6** — docs/p3-wake-cards-45-1.md line 41 ("live 8 — 5 build/ + scratch/ + sibling docs + this card"): stale composition → successor stamp: 6 lines, no sibling docs untracked.
- **SQ7** — docs/p3-anchor-audit-5.md drift note (iv) ("5 build/ dirs + scratch/ + 3 sibling untracked docs"): stale composition → successor stamp: 6 lines.
- **SQ8** — docs/p3-t2-wakeprep-1.md row 22 + baseline (1bade09): "7 lines … docs/p3-bkt6a-reaudit-1.md" stale at snapshot (bkt6a-reaudit committed; wakeprep itself committed) — its drift disclosure "3 M trio + 6 untracked" is true at snapshot; no re-stamp fired.
- **SQ9** — docs/p3-t2-verifystamp-1.md row 22: stale and self-corrected in-doc ("STALE — corrected below") — no action; note.
- **SQ10** — docs/p3-bkt6a-arm-1.md skip note (e7c9431): "live ?? == 6 == card expectation" — true at snapshot; no action; note.

No stamps were fired by this lane. Nothing was edited in any of the above files.

## 4. Notes / disclosures

- Identity: two commits use non-canonical author email ("Scott at ScottLowry.net" — 43b4e86, 854a225); all others use "Scott Lowry <Scott@ScottLowry.net>". Historical, not rewritten.
- Gitlink `8369a016f…` unchanged at HEAD `d0b7fd5`; trio never read/staged/touched by this lane; staged set EMPTY at write-time.
- #433 head UNCHANGED (a033e672); #432 unchanged (600df0d1); #433 CI unreported; both OPEN/MERGEABLE — HOLD premise STANDS; pin stays HELD.
- The fc6dd13 sweep of docs/p3-title-naming-evidence-1.md is **undisclosed** (race-errata-3 discloses only the 579217b/dispatch-pack-2 sweep); flagged, never re-screened, not rewritten.
- Repo is live; this audit pins snapshot HEAD `d0b7fd5`. Commits landing after the snapshot are outside scope.

*Claims==stat: docs/p3-wave5-audit-1.md (1 file). Discipline: zero builds, no -A/amend/push/kanban, explicit-pathspec commit, own-path only; disc paths never printed; submodule gitlink held; sibling docs read-only, never staged; identity Scott Lowry <Scott@ScottLowry.net>.*
