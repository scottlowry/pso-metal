# P3-T7-SEAT-BRIEF-1 — paste-ready T7 title-nav/confirm/dispatch seat brief (SEAT, bringup lane; pre-typed @HEAD `593580d` ZERO-BUILD 2026-12-01)

Purpose: dispatch verbatim at wake — run §1, branch §2, type §4, commit §6; zero integrator typing. Authority: `docs/p3-t7-presheet-1.md` (7e72fc8; typed anatomy: delay-6/period-1 repeat walk, cursor wrap 0..3, snd `0x54100` nav / `0x40042309` confirm) + card `5f75f60` §2 T7 row + checklist `0382da6` §3 dep-graph rows — all IN FULL before typing.
Role: build seat holder — ONE commit (code + receipt) OR ONE stop-datum; 1 event / cap 2 (t7 §5); intake greps govern (ledger §0). Discipline: committed reads only `git show HEAD:<path>`; working tree never read (13 dirty seat files as-found; live sibling docs p3-t6b-seat-brief-1.md + p3-t9a-seat-brief-1.md sibling-owned, stay out); submodule READ-ONLY detached `8369a016f`, era reads `git show 8369a016f:<path>` only; no builds until battery; disc paths never printed; local_assets path-class only; Scott Lowry identity.
Authoring baseline @593580d (all FAIL today ⇒ §2-B until chain lands): T6b `update_title_prompt` 0, prelude `TTitleMenu` 0, g9_log cap 256, hg3 63/64, pump flips 0, waiver `d4382fcd` pre-v8, gen `handle_cursor_input` 0.

## 1. Preconditions — exact commands at seat HEAD, in order
| # | check | command | GREEN |
|---|---|---|---|
| P1 | v8 batch landed (baseline links; ERRATA-4 §E) | `git log --oneline -1 --grep 'REPIN-V11-SEAT'` (subject match, not doc-quote) + `git cat-file blob HEAD:build/waivers/pso_assert_waivers.h \| shasum -a 256` | green REPIN-V11-SEAT commit atop sheet 6ede866; waiver `93f0e5fa` (card §4 verbatim: "lands ONLY per HALT memo in v8's one disclosed commit; @HEAD datum `d4382fcd…` (grep-not-own); **any other hash move needs Scott's explicit OK**") |
| P2 | T3 landed — carrier + cap | `git show HEAD:host/bringup/include/ladder9_trial_prelude.h \| grep -c 'TTitleMenu'`; `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` | `TTitleMenu` ≥1 (cursor/state members ride T3 carrier, t7 L2) + cap 512 |
| P3 | 285+286 flip CODE landed | `git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/`; `git merge-base --is-ancestor 229ec69 HEAD && git merge-base --is-ancestor 056129a HEAD` | ≥1 under `host/input` ONLY; both papers ancestors; n286=8; T7 never arms a flip (stop-6) |
| P4 | T6b landed (hard prereq; T6a NOT — row 7 = gx_dl link, walk rides bringup lane) | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -c 'update_title_prompt'` | ≥1 + T6b landed stub/counter blocks present |
| P5 | Reachability law (t7 §1.4 fade-ctor row): ctor `TTitleScene.cpp:342-344` SUSPENDS menu; un-suspends ONLY via `set_flag_and_clear_download` `:248-254` fired by `TScreenFadeIn` callback minted at ctor `:365`; fade-in law `TScreenFadeController.cpp:96-105` alpha 255 −8/frame ≤0 @frame 32 → callback once | read t7 §1.4 at seat; confirm T6b drive honors suspend | menu frozen walk frames ~1–32 ⇒ ALL T7 goldens press ≥w33; T6b drive-through-suspend ⇒ era-truth conflict ⇒ STOP+pin-flag (stop-5) |
| P6 | Corrected kbd forms (t7 §1.3 duty; card §5 stop-2) | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -cF "'{95}'"` | today 0; seat test edit uses `pso_input_key_report({97},1)` (bit 0x4 ↔ code 97) + mask-0x8-ALONE `pack_button_mask(8)`; `{95}`==0 (mask-4-UNREACHABLE), `0x20000000`==0 (E-2 hand-extension slip) |
| P7 | Needle inventory — **typed-form-blind = STOP** | every t7 §2 [after-T6b] quote-needle `grep -cF`==1 at seat HEAD | any count 0/>1 ⇒ STOP that leg, re-anchor vs landed text, receipt pin-flag; never type blind (t7 L4) |

## 2. CONDITIONAL branches vs predecessors
- P1 fail (waiver `d4382fcd` / no landing commit) ⇒ v8 unlanded, baseline red-at-link ⇒ branch B stop-datum, no typing. P2 fail ⇒ T3 unlanded/out-of-order (carrier+cap missing) ⇒ STOP-datum. P3 fail ⇒ stop-6; hits under `host/gx/**` ⇒ stop-11 revert+escalate. P4 fail ⇒ stop-1: T7 does not start (stacked-after law; paper stays authority).
- P6: if T6b landed as-written without fold-§7, `{95}` present ⇒ apply `{95}→{97}` correction in the SAME test edit, quote-anchored, disclosed in receipt (t6 §7.1 E-1/E-3; card stop-2).
- P5: whichever suspension regime T6b landed, goldens shift post-w33 either way — type press windows ≥w33; regime mismatch ⇒ STOP, pin-flag receipt.
- Green P1–P7 ⇒ type §4; any mid-window sibling landing below shared-zone files ⇒ re-run P7 inventory at commit step (line-disjoint zones: v8 seam W7/W3+H3@:53, prelude W2@:105/W4@:129 — re-anchor at seat HEAD, card §6).

## 3. Meter (seat+meter+date stamp: card 5f75f60 §2, 2026-12-01)
- hg3_trial: card row "land **+10 ⇒ 80 + n286 (label 81 + n286)**" — E5 fold §8 GOVERNS that form: T7 landing illustrative serial **95** truth (f693125 §1, corroborated 85f0124 §3); deltas authoritative, absolutes illustrative — receipt states grep figure; never re-arbitrate on paper. +10 = T7-1..8 + C-1 + C-2 (C-3 rides T7-2 arm; arms may share). MUST-NOT Δ0: driver 42, menu printf 14/14 (file-grep 8 NOT the meter), run.sh 14, g9_log 512, ladder7 62/62, hg3_walk 26/26, hg3_input 17/17, logo/menu/frames/AV-1/prs/link.

## 4. Typed anatomy (type from t7 §2 — no discovery; anchors = quote-needles vs T6b landed text)
- L1 gen `gen_ladder9_trial.py`: VERBATIM `void TTitleMenu::handle_cursor_input() {` slice, must_contain `cursor = cursor - 1;` + `play_sound_effect(0x54100` + `state = 2;` + `play_sound_effect(0x40042309` (fail-loud drift guard).
- L2 gen+prelude+seam: F5 dispatch counted→REAL (`TTitleScene::run_task` `:274-302`, `dispatch_title_choice` `:262-271`, `is_title_choice_confirmed`, `get_cursor`); `start_offline_seq` stays counted stub (`fade:stub`, return `transition_flags&4`); keep `probe_card_slot(0) != 0` arm; prelude edit = drop promoted decls from COUNTED externs comment only.
- L3 test: double-pump canary — fresh press + TWO `pso_input_pump_frame()` in one frame ⇒ bank `pressed_buttons == 0`; forked child whose survival is the failure, parent `exit(9)` (hg3_trial_test.cpp:461-463 grammar); golden sibling ONE pump ⇒ ≠0.
- Tests T7-1..8 per t7 §2 (UP/DOWN edge+wrap bounds 0..3; T7-3 delay-6 walk `1,1,1,1,1,1,2,3,0,1` @w1..w10, w2..w6 silent, `0x54100` count 5; T7-4 confirm state 2 + `0x40042309` once + nav-inert; T7-5 dispatch vector t7 §1.5, handler-pmf notes ZERO; T7-6/7 kbd twins {97}/{94}; T7-8 freeze law). Canaries C-1 double-pump, C-2 planted delay-5 repeat-first-at-w6 MUST mismatch, C-3 planted wrap `> 4` vs era `>= 4`.

## 5. Stops (union t7 §5 + card §5; any ⇒ STOP that leg, receipt, never paper over)
1. stop-4: `probe_card_slot(0)` returns 0 in armed walk ⇒ time-set branch preempts dispatch (era `:276-285`) — fix supply arm, never paper the era branch.
2. stop-7/11: any pump-flip/dispatch site under `host/gx/**` ⇒ census violation, revert. Any byte-green suite drift or §4-pin move (gitlink `8369a016f`, CMPR trio `c5dbc75d…`/18011 B + `d5ede9bb…`/29799 B + `0da56e92…`/12082 B, `L9S2_*` 33, supply goldens, a3 files, `host/input/**`, `run.sh`/`preview.sh`/`gx_dl.mk`, S11/S12/S13 bodies append-only) ⇒ revert that leg, report.
3. Typed-form-blind = STOP (P7); broadened greps (`-w`/`-i`/`-E` slack) are not hits — verbatim needles only.
4. PARTIAL at cap: commit own-path code typed so far + unfinished grep rows flagged (cmd + expected vs observed); T8x do NOT arm off a PARTIAL T7 unless receipt shows every §3/§4 T7 row green.

## 6. Commit spec
Own paths exactly: `host/bringup/gen_ladder9_trial.py` · `host/bringup/include/ladder9_trial_prelude.h` · `host/bringup/hg3_trial_seam.cpp` · `host/bringup/hg3_trial_test.cpp` · receipt `docs/p3-t7-land-1.md`; `git add -- <paths>` then `git commit -m 'P3-T7-LAND-1 (…HEAD <sha> verified same-turn; submodule 8369a016f ls-tree same-turn; typed t7 §2 L1-L3+tests; meter +10 grep figure; stops §5 honored; no -A/amend/push/kanban/builds; Scott Lowry identity; disc paths never printed. Claims==stat: <own-path list>)' -- <paths>`; Claims==stat == `git show --stat` exactly; glue fnv MOVE disclosed.

## 7. HARD CAP
**25 min seat wall-clock.** At cap ⇒ commit PARTIAL per §5.4, never push/amend, never exceed event cap.

*Claims==stat: docs/p3-t7-seat-brief-1.md*

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L4. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
