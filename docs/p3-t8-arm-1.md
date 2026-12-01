# P3-T8-ARM-1 — pre-inked T8 arm card: run verbatim the moment T7 lands (window post-T7; ZERO-BUILD; trigger only — brief is authority)

GOAL (paste-ready): `Execute docs/p3-t8-seat-brief-1.md (4067bca) VERBATIM at landing HEAD — brief = authority, this card = trigger only. SEAT T8a/T8b/T8c (3 legs), 3ev/cap4, HARD CAP 25 min per leg, PARTIAL-at-cap with stop-datum; T8c cap +1 for the pmf host-shape retry (B-1 witness/desugar fallback); post-landing consolidation per docs/p3-t78-consolidate-1.md (83c2d61).`

Posture: FIRES-AFTER-PACK-ROWS, NOT-NOW — pre-inked trigger only; do NOT dispatch at write-HEAD (T2/T3/T6b/T7 all unlanded); re-arm only at the T7 landing.

## 1. T7 landing verify (tip = landing; all rows must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # landing HEAD <L> — record in wake receipt
git log -1 --format=%s | grep -c 'P3-T7-LAND-1'                            # expect 1 (P3-T7-LAND-1 grammar, e5adf7e §6 commit spec); 0 => fallback `git log --oneline | grep -m1 -E 'P3-T7-LAND-1'`; both 0 => §4 row 1
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'handle_cursor_input'    # expect >=1 (T7 L1; authoritative content gate if subject drifts)
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'update_title_prompt'    # expect >=1 (T6b landed; t8 brief §1 P1–P4; stacked-after law)
git show HEAD:host/bringup/include/ladder9_trial_prelude.h | grep -c 'TTitleMenu'  # expect >=1 (T3 carrier; t78 §3)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1        # expect cap 512 (T3 landed)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('           # expect >=74 naive (64 + 10 T7; truth 73; receipt grep figure governs — E5 fold serial 95 truth illustrative, never re-arbitrate on paper)
git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/ | wc -l   # expect >=1 under host/input ONLY; zero under host/gx (stop-11)
git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256 | cut -c1-8   # expect 93f0e5fa STABLE (PRE==POST, waiver law §6; any other => STOP)
git ls-tree HEAD -- external/pso-decomp                                   # expect 160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975
git status --porcelain | grep -c '^ M'                                    # expect 0 (authoritative dirt command, 5916d96 dirt-errata; stale 'expect 13 M' rows re-read as 0 + untracked build/)
git log --oneline -1 -- docs/p3-t7-land-1.md                               # T7 receipt landed with the T7 commit (e5adf7e §6 own-path list)
```

Deviation rule: compare the T7 landing receipt's hg3 grep figure vs the §1 actual `CHECK(` count — deviation >1 => §4 row 2, no dispatch.

## 2. Prior state / absolutes (verified same-turn at write-HEAD `a280bcd`)

- `git merge-base --is-ancestor f82e564 HEAD` YES — REPIN-V11-SEAT landed; waiver `93f0e5fa…` in tree (`93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`); `git status --porcelain | grep -c '^ M'` == 0 — 13 seat4-era dirties committed in f82e564 (34 files); untracked = 5 `build/` dirs + `scratch/` (never read as source).
- T7 UNLANDED at write-HEAD: subject grep `git log -1 --format=%s | grep -c 'P3-T7-LAND-1'` == 0; `handle_cursor_input` == 0; `update_title_prompt` == 0; `TTitleMenu` == 0; `g9_log[256]` @:28 (cap 256); hg3 `CHECK(` == 64 naive (63 truth / 64 label, T3 unlanded); pump-flip sites == 0 (285/286 unlanded).
- T8 legs UNLANDED at write-HEAD: `p9_counted_scene_mint` == 0; `g9_fade_cb|g9_fade_alpha` == 0; `enter_chg_game_mode|enter_game_mode_change|request_change_game_mode|open_keyboard` == 0; `TScreenFadeOut` == 0; `TScreenFadeOut::run_task` == 0; `p9_fail_loud_mode_scene` == 4 (roster lines present, arms untyped); twin-trap zero-grep == 0 (GOOD — no `step_fade_opacity_(increase|decrease)|init_fadeout_state|screen_fade_controller` slice); `g9_bgm_never_selected` == 1 (S11 leg landed); `sync_mode_state` == 6 (S11); `change_state` == 6 (S12 landed).
- F10 SWAP-TO-CASE-5-MINT ROW — LANDED-ON-PAPER ONLY (honest row; t9 census 378d524 §3 line 111): presheet `docs/p3-t8-presheet-1.md` landed (9cd2b69, ancestor YES) — T8a/T8b/T8c typed legs are paper-only; ZERO code landed at write-HEAD (counted-mint == 0, pmf handlers == 0, fade counters == 0). The case-5 mint leg (T8c, F10 swap `_Scenes.cpp:316-422` case 5 `:340-342`) is NOT dispatchable on paper.
- T7/T8 shared checklist `docs/p3-t78-consolidate-1.md` @ `83c2d61` (T78 consolidate; filename verified via `git ls-tree HEAD docs/` — brief 4067bca cites `0382da6` §3/§4 as its authoring-time checklist).
- `git ls-tree HEAD external/pso-decomp` == `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` — gitlink unchanged, checkout untouched.
- STALE-ROW FLAG: t8-brief preamble "13 dirty seat files as-found" (line 4; stale row L4 per 5916d96 dirt-errata) and authoring-time checklist `0382da6` (superseded by `83c2d61` at intake) — re-read as 0 M + untracked build/ + `83c2d61`.

## 3. Dispatch (all §1 pass => paste GOAL verbatim; brief = authority)

- Authorities with write-time shas (`git log --oneline -1 -- <path>` @`a280bcd`): goal = `docs/p3-t8-seat-brief-1.md` **4067bca** (+dirt-errata **5916d96**); landing checklist = `docs/p3-t78-consolidate-1.md` **83c2d61**. RE-RESOLVE-AT-WAKE: re-run `git log --oneline -1 -- docs/p3-t8-seat-brief-1.md` and `git log --oneline -1 -- docs/p3-t78-consolidate-1.md`; if either sha moved, use wake value (sheets may gain errata between ink and wake).
- Trigger = T7 landing per chain order (t78 §3 leg-to-leg chain: T8a : T7 landed; T8b : T8a's A-2 flags — `start_offline_seq` REAL + `new TScreenFadeOut(tl_fade, queue_destruction_and_cleanup);` ==1; T8c : T8b's mode-store legs). NO wake-pack §8 row — T8 is BANKED (no pack row; serial cite-only per 334e77e §4; wake-pack §9.3).
- FIRES-AFTER-PACK-ROWS, NOT-NOW: this card is pre-inked; re-arm only at the T7 landing (chain order: T3 → T6b → T7 → T8a → T8b → T8c).

## 4. Abort rows (any mismatch => do NOT dispatch)

1. T7 stopped/unlanded (§1 rows fail) ⇒ T8 stays PARKED; chain halts at T7; re-arm this card at the T7 landing (t8 stop-1: T6b/T7 unlanded ⇒ T8 does not start).
2. T7 receipt hg3 grep figure vs §1 actual `CHECK(` count deviates >1, or receipt absent ⇒ §4 row 2: escalate, never seat atop a deviated baseline (5913b8b §1 branch B routing; rc-arm precedent).
3. F10 swap to case-5 mint (T8c) dispatched on paper ⇒ STOP-not-fabricate: T8c requires T8a+T8b receipts green + counted-mint evidence (`p9_counted_scene_mint` ≥4 arms 5/6/21/3; `p9_fail_loud_mode_scene` roster note 26→22); never dispatch T8c from the presheet alone (t9 census line 111 honest row).
4. Twin-trap / pmf silent substitution / pin move ⇒ STOP, re-datum §1.1 / escalate to Scott, never retype/absorb (t78 §1 branch D; dd560ff stop-12 class): twin-trap zero-grep must stay 0 at seat HEAD; pmf 4-handler REAL table only (desugar ONLY with era comment + disclosure, stop-7); pins unchanged (gitlink `8369a016f`, trio `c5dbc75d…`/18011 B + `d5ede9bb…`/29799 B + `0da56e92…`/12082 B, `L9S2_*` 33, waiver `93f0e5fa`, S11/S12/S13 bodies append-only).
5. PARTIAL at cap (25 min/leg) ⇒ commit typed legs + flagged rows (cmd + expected vs observed); next leg arms only on prior leg's receipt green (t8 brief §5/§6; T8c cap +1 only for pmf witness/desugar retry).

Cites ancestor-of-write-HEAD `a280bcd` verified same-turn: `f82e564` `e5adf7e` `e13b9ca` `684405a` `378d524` `9cd2b69` `4067bca` `5916d96` `83c2d61` `334e77e` `10ee3ac` `25ed29d` YES; `93f0e5fa` = waiver-LAW value, never ancestor-claimed. Discipline: no -A, no amend, no push, no kanban, no builds; Scott Lowry identity; committed reads via `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` verified same-turn, checkout untouched; disc paths never printed; local_assets path-class only; live sibling docs (p3-t3-arm-1.md 2e7eae8, p3-supply-preflight-1.md a280bcd) stayed out, cited read-only. Claims==stat: docs/p3-t8-arm-1.md (1 file)

Drift disclosure (own-path, no amend): write-step HEAD `a280bcd` moved mid-lane to commit-step HEAD `98aa432` = WAIVER-STAMP-5 (docs/p3-t2-presheet-1.md only, zero code delta) — all §1/§2 absolutes re-verified identical at `98aa432` (handle_cursor_input 0, update_title_prompt 0, TTitleMenu 0, g9_log[256] @:28, hg3 64/63, pump-flips 0, counted-mint 0, twin-trap 0, fail-loud 4, gitlink 8369a016f, 0 M, waiver 93f0e5fa, arm-1 ABSENT) and all ancestor cites re-YES at commit-step HEAD — T7/T8 remain unlanded, card armed and waiting. Live untracked sibling arm cards p3-t6a-arm-1.md + p3-t6b-arm-1.md appeared mid-lane (live siblings, stayed out, never touched).
