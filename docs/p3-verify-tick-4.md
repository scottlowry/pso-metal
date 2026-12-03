# P3-VERIFY-TICK-4 — §2 verify block re-run at post-T3 HEAD (R2, easy tier)

**Write-step HEAD:** `40584e19dab4177e8627cbb6912cdf77d5704b4f` (short `40584e1`) — the chain has advanced past T2/T3; current HEAD is `P3-T9C-STALENESS-2`. T3 seat LANDED as ancestor `eb8affe6d4f2f5db0f2394ad9ef60cb45bf10ea8` (`P3-T3-SEAT-1`), confirmed via `git merge-base --is-ancestor eb8affe HEAD` → YES.
**Commit-step HEAD:** `cc8db46` (commit `cc8db46a…` that adds this file; re-resolved same-turn).
ZERO-BUILD — committed reads only (`git show HEAD:`, `git grep HEAD`, `git ls-tree`, `git log`); host/ payload never staged/touched; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched; own-path explicit pathspec; no `-A`/amend/push/kanban; disc paths never printed; Scott Lowry identity.

**Scope:** FULL §2 verify block of `docs/p3-wake-cards-45-1.md` (the T2-wake block) re-run against committed HEAD NOW that T3 has landed. Rows previously marked `EXPECTED-AT-LANDING` are the point — they are now checkable. §2 source block read via `git show HEAD:docs/p3-wake-cards-45-1.md` (read-only).

## Table (row · command · expected · OBSERVED · verdict)

| Row | Command | Expected (from §2) | OBSERVED | Verdict |
|---|---|---|---|---|
| 0 (HEAD) | `git rev-parse --short HEAD` | `<L>` record | `40584e1` | INFO — chain advanced to T9C |
| T3-confirm | `git log -1 --format=%s | grep -c 'P3-T3-SEAT-1'` + `git merge-base --is-ancestor eb8affe HEAD` | T3 landed subject present | `0` at HEAD (T9C); `eb8affe` ancestor → YES | MET — T3 LANDED at `eb8affe` |
| 2 | `git log -1 --format=%s | grep -c 'P3-T2-SEAT'` | `1` (EXPECTED-AT-LANDING) | `0` | MET-in-history — T2 landed (16 subjects in history); trigger advanced past T2 |
| 3 | `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c '"tts"'` | `1` (EXPECTED-AT-LANDING) | `8` | MET |
| 4 | `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_t2_'` | `>=1` (EXPECTED-AT-LANDING) | `13` | MET |
| 5 | `git grep -c 'title_scene_instance' HEAD -- host/ | wc -l` | `>=1` (EXPECTED-AT-LANDING) | `3` | MET |
| 6 | `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log\[256\]'` | `1` (T3-unlanded marker) | `0` | EVOLVED — 256 marker gone (T3 landed) |
| 6b | `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log\[512\]'` | (T3 flip) | `1` | MET — g9_log is **512, NOT 256** |
| 7 | `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('` | `64` label (T2 Δ0) | `68` | EVOLVED — 64→68 (T3 +4 label) |
| 8 | `git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'` | `63` truth | `67` | EVOLVED — 63→67 (T3 +4 truth) |
| 9 | `git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8` | `93f0e5fa` | `93f0e5fa` | MET |
| 10 | `git ls-tree HEAD external/pso-decomp` | `8369a016f…` | `8369a016f5f2ca900945c77e2c43a31989e13975` | MET |
| 11 | `git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED'` | `1` | `1` | MET |
| 12 | `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF '    timeset.restart_main_phase();'` | `1` | `1` | MET |

## GAP analysis
**NONE.** Every §2 row resolves. The four `EXPECTED-AT-LANDING` rows (tts, g9_t2_, title_scene_instance, T2 trigger) are all MET now that T3 landed; the three evolved rows (g9_log 256→512; hg3 64/63→68/67) reflect T3's correct +4 payload — hg3 68 label / 67 truth split (label grep vs comment-excluded grep) — with no queue violation (T2 landed at `305c9e4`, then T3 at `eb8affe`, in chain order); waiver `93f0e5fa` and gitlink `8369a016f` hold. Row 2's live `git log -1` value is `0` only because HEAD advanced to `P3-T9C-STALENESS-2` — T2 itself is confirmed in history (16 `P3-T2-SEAT` subjects), so it is not a GAP.

## Counts
- §2 block re-run: 11 rows + T3-confirm + 6b — all MET / EVOLVED; **0 GAP**.
- Previously EXPECTED-AT-LANDING now MET: tts=8, g9_t2_=13, title_scene_instance=3 files, T2 trigger (history).
- Post-T3 evolved: g9_log 256→512; hg3 64/63 → 68/67.

Claims==stat: docs/p3-verify-tick-4.md (1 file)
