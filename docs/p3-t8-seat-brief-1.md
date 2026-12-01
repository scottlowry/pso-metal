# P3-T8-SEAT-BRIEF-1 — paste-ready T8a/T8b/T8c fade+teardown/pmf/mints seat briefs (SEAT, bringup lane; pre-typed @HEAD `593580d` ZERO-BUILD 2026-12-01)

Purpose: ONE brief, three independently dispatchable legs — at wake run §1 for the target leg, type §3, commit §6. Authority: `docs/p3-t8-presheet-1.md` (9cd2b69; 32-tick golden `8,16,…,248,255` callback-once@32, teardown `qd:fade` BEFORE `flags|=4`, twin-trap guard, T8a/b/c split) + card `5f75f60` §2 T8 rows + checklist `0382da6` §3/§4. Role per leg: build seat holder — ONE commit or ONE stop-datum; 1 event each (T8c cap +1 pmf retry); intake greps govern.
Discipline: committed reads only `git show HEAD:`; working tree never read (13 dirty seat files as-found; live sibling docs p3-t6b-seat-brief-1.md + p3-t9a-seat-brief-1.md sibling-owned, stay out); submodule READ-ONLY detached `8369a016f`, era reads `git show 8369a016f:<path>` only; no builds until battery; disc paths never printed; local_assets path-class only; Scott Lowry identity.

## 1. Leg split, dispatch order, per-leg preconditions (commands at seat HEAD; FAIL ⇒ stop-datum, no typing)
Presheet §5 VERBATIM: "Split options (each independently seatable in order): **T8a** = 1 ev (fade+teardown, G-1..3 + K-1..3)… **T8b** = 1 ev (dispatch/store/phase-hop, G-4..6) — needs only A-2's flags; **T8c** = 1 ev (counted mints + latency, G-7..8), cap +1". Order is serial via card §3: T8a's armed mint rides T7's confirmed state; T8b's gate rides T8a's REAL `start_offline_seq` (`flags&4` only true gate); T8c's swap rides T8b's mode-store legs — a/b/c share no direct edge beyond this chain.
| leg | command | GREEN |
|---|---|---|
| all | v8+T3+285/286+T6b+T7 rows of docs/p3-t7-seat-brief-1.md §1 P1–P4 still green (`update_title_prompt` ≥1) | stacked-after law (t8 stop-1: T6b/T7 unlanded ⇒ T8 does not start) |
| T8a | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -c 'handle_cursor_input'` | ≥1 (T7 landed; g9_log 512 rides — T8a adds ≤45 notes ONCE/swap, fits 512) |
| T8b | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -cF 'new TScreenFadeOut(tl_fade, queue_destruction_and_cleanup);'` | ==1 (T8a A-2 landed) |
| T8c | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -cE 'enter_chg_game_mode\|enter_game_mode_change\|request_change_game_mode\|open_keyboard'` | ≥4 (T8b legs landed) |
| all | typed-form-blind = STOP: every [after-T7] quote-needle `grep -cF`==1, else STOP that hunk, re-anchor from t8 §2 quotes at seat HEAD (stop-2) | all count==1 |

## 2. Meter (seat+meter+date stamp: card 5f75f60 §2, 2026-12-01; E5 fold §8 GOVERNS `70+n286`/`88+n286` forms)
- Deltas authoritative: T8a **+3** (G-1..3), T8b **+3** (G-4..6), T8c **+2** (G-7..8) ⇒ terminal E5 illustrative serial **103 truth / 104 label** (n286=8 folded; f693125 §1, corroborated 85f0124 §3); receipt states grep figure, never re-arbitrate on paper. MUST-NOT Δ0: driver 42, menu printf 14/14, run.sh 14, ladder7 62/62, walk 26/26, input 17/17, logo/frames/AV-1/prs/link; color wants typed ZERO (walk-side notes only).

## 3. Typed-form checks (t8 §1/§2; consolidate §4 block — landed text MUST match; struck ⇒ branch D)
- T8a: alpha-trio ≥3 in gen (`this->alpha += 8.0f;` + `this->alpha = 255.0f;` + `suspend_update();` must_contain guards); `TScreenFadeOut::run_task` signature anchor ≥1; twin zero-grep ==0 (`step_fade_opacity_(increase|decrease)|init_fadeout_state|screen_fade_controller` never sliced); seam `g9_fade_cb|g9_fade_alpha` ≥2 counters (A-3).
- G-1: 32 ticks bytes `8,16,…,248,255`, tick notes exactly 32, `g9_fade_cb==1` exactly, `flags&2` from mint frame, `&4==0` through w31; G-2: walk-40 cb==1, no ticks after suspend, one `walk:fade-deleted` (`TObject.cpp:118-119` delete-at-walk law); G-3 teardown vector EXACT order: `qd:fade` BEFORE `f|=4`, three `dis:*` (title_layer→transition_controller→overlay_layer) between `f|=4` and children loop, children ==non-NULL count ≤3, each followed by NULL store. K-1 planted double-callback / K-2 planted clamp-drop have independent teeth; K-3 covers twin mis-slice.
- T8b: pmf 4-handler order cursor 0..3 (`enter_chg_game_mode`/`enter_game_mode_change`/`request_change_game_mode`/`open_keyboard`) as REAL table or desugar ONLY with era comment + disclosure (stop-7 — silent switch-substitution = trip); `MAIN_PHASE_MODEM_CHECK` ≥1 (B-2 intake: absent post-v5 ⇒ typed prelude add); G-4 stores `(0,0x15,1)/(1,5,1)/(2,3,1)` sync-before-store; G-5 cursor-3 phase-hop only; G-6 dispatch-inert (`flags&4==0` ⇒ zero mode:store).
- T8c: `p9_counted_scene_mint` ≥4 arms 5/6/21/3, loud roster `p9_fail_loud_mode_scene` 26→22 (receipt grep figure, era line kept as trailing comment); G-7 two-frame swap latency (d store / d+1 qd+NULL change 1→2 / d+2 change 0 + mint note, no same-frame create); BGM `advr.adx` default-arm delta==1 on modes 5/6/3, ==0 on 21; `g9_bgm_never_selected` retarget disclosed; T9a marker `p9_counted_scene_mint(5)` present.

## 4. Stops
1. **TWIN-TRAP (same-unit hazard, t8 §1.1 + card stop-8):** `TScreenFadeController.cpp` hosts a SECOND alpha±8 law — `step_fade_opacity_increase/decrease` `:211-220/:236-245` + global `screen_fade_controller` `:25` + `init_fadeout_state` `:223-232` (no-arg callback); the title chain NEVER touches it; slice guards MUST pin `TScreenFadeOut::run_task`'s signature line, never `step_*`; twin found referenced/sliced by any title-path host leg ⇒ STOP, re-datum §1.1.
2. `MallocLoadFilePrc.cpp:1392-1406` `tl_fade->run_tasks()` = LOAD-PHASE variant, NOT the title ticker — mis-slice ⇒ stop-9.
3. Pin rows verbatim (card §4): gitlink `8369a016f` (bump = morning-pack §8 row B only, `4792e06d5a` per 2a1b37d, HELD until #432 land-or-die per 0e04f03); CMPR trio `c5dbc75d…`/18011 B + `d5ede9bb…`/29799 B + `0da56e92…`/12082 B; waiver `93f0e5fa` only in v8's one disclosed commit, @HEAD datum `d4382fcd…` grep-not-own, any other hash move needs Scott's explicit OK (ERRATA-4 §F); `L9S2_*` 33 sites; supply goldens; `bringup.mk` prs_fade_glue zone READ-ONLY precedent (v6/v8 :308/:320 vs T8 :60-81 line-disjoint); S11/S12/S13 bodies append/extend only; 286 flip never armed here; pump-flip/dispatch under `host/gx/**` ⇒ revert (stop-11); any byte-green suite drift ⇒ revert that leg.
4. PARTIAL at cap ⇒ commit typed legs + flagged rows (cmd + expected vs observed); next leg arms only on prior leg's receipt green.

## 5. Commit spec (per leg)
Own paths exactly: `host/bringup/gen_ladder9_trial.py` · `host/bringup/hg3_trial_seam.cpp` · `host/bringup/hg3_trial_test.cpp` (T8a adds `host/bringup/include/ladder9_trial_prelude.h`) · receipt `docs/p3-t8a-land-1.md`/`-t8b-`/`-t8c-`; `git add -- <paths>` then `git commit -m 'P3-T8A-LAND-1 (…HEAD <sha> same-turn; submodule 8369a016f ls-tree same-turn; typed t8 §2 A-*; meter +3 grep figure; stops §4 honored; no -A/amend/push/kanban/builds; Scott Lowry identity; disc paths never printed. Claims==stat: <own-path list>)' -- <paths>` (subjects B/C likewise); Claims==stat == `git show --stat`; glue fnv MOVE (gen edited — fail-loud certifies); v8 collision zones re-anchor at seat HEAD (card §6).

## 6. HARD CAP
**25 min seat wall-clock per leg.** At cap ⇒ commit PARTIAL per §4.4; never push/amend; T8c cap +1 only for pmf witness/desugar retry.

*Claims==stat: docs/p3-t8-seat-brief-1.md*

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L4. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
