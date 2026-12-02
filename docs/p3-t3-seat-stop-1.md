# P3-T3-SEAT-STOP-1 — integrator seat halted mid-T3 by Scott's stop order (2026-12-02 13:33 PST)

Disposition card for the ONLY dirty tree state. Nothing here is unexplained:
two Inkling T3/T2 seat attempts black-holed; integrator took the T3 seat per stall law
and was mid-typing when the stop order arrived. Hunks typed are authority-verbatim,
NOT battery-verified. Tree left dirty AS PAYLOAD (trio-dirty precedent 579217b).

## State at stop (git status --porcelain -- host/ = these 6 files, M)
- host/bringup/gen_ladder9_trial.py — H1 dict (+tbg/tmenu/ttex/sbi/mply; tts already from T2),
  DATA_BLOCKS +2 (lobby_game_mode_state :209, multi_chr_select_slot_chosen :110; title_scene_instance
  row DROPPED per EV-4), H2 keep-block (6 keeps, E2/E3/E4 retyped needles) inserted after T2 block.
- host/bringup/include/ladder7_run_prelude.h — H3 TObject gain: SUSPEND_UPDATE, m_up, silent ctors,
  suspend_update decl.
- host/bringup/ladder7_seam.cpp — suspend_update REAL def before run_tasks.
- host/bringup/include/ladder9_trial_prelude.h — H4 full S16 carrier block (era-header-faithful
  pad_28/pad_30 + TObject *transition_children[3] — SEAT CORRECTION vs sheet paraphrase m_28/m_30,
  disclosed in block comment), H5 extern swap, H6 extern 512.
- host/bringup/hg3_trial_seam.cpp — H6 cap flip (def+guard), H7 counter def, §3.1 T3 counters
  (EV-5 stacked below g9_t2_), H8 shell-ctor delete, H9 §3.2 stub defs (7 legs + free-fn
  destroy_download_server per E5(c)), H10 bgm arg-capture.
- host/bringup/hg3_trial_test.cpp — H6 shm struct 512, R1/R2/R3 era-store retargets
  (ti_e/ti_f locals retired; texts appended).

## NOT done (resume = finish these, then battery, then land)
1. T-d HG3.282 block INSERT (the entire +4: 282a/282b golden, 282c/282d canaries) — type
   docs/p3-t3-presheet-1.md §2.5 VERBATIM with: E5(b) swaps overlay_layer->unk_1C -> ->owner
   (282a leg + 282c leg); sheet witness names m_30/m_28 -> era pad_30/pad_28 (carrier correction
   above); insert BEFORE `timeset.restart_main_phase();` (test :443 base; re-grep, T1's block
   order intact; td-presheet PRE-TYPED gate == 1 verified this seat).
2. Battery: make -C host/bringup -f bringup.mk all; run.sh (expect rc=0, 15 EXIT=0, hg3 63->67
   truth / 64->68 label = +4 EXACTLY per t23 §2 ERRATA-3/4; anything != 68 label = collision
   STOP); preview subjects menu 1 + logo + logo-genuine + frames-genuine delta-zero (19/19+13/13
   law); E2-synth receipts re-run (GX_TITLE_GVM+GX_TITLE_SYNTHETIC+PSO_F7_DIR — the T2 grammar).
3. ONE commit P3-T3-SEAT-1 per brief §8 spec (own-path list exactly: the 5 files above + test +
   docs/p3-t3-seat-1.md receipt; NO -A; message skeleton in brief §8).

## Intake greps already passed this seat (do not re-verify at resume unless HEAD moved code)
All E6 era needles count==1 @8369a016f (submodule verified same-turn incl TTitleScene ctor sig,
TTitleLogo family, free destroy_download_server, slice_line :404, mply :110, tmenu :144, tbg :147,
sbi :123); T-d PRE-TYPED marker == 1; hg3 intake 64/63; g9_log 256 @:28 pre-flip; gitlink 8369a016f;
waiver 93f0e5fa; MAIN_PHASE_LOGO via era MainPhase.h include (ladder7 :66); tl_* externs survive
(needle-not-line).

## Stop-order state (same turn)
- Fleet: no NEW dispatches; running lanes finish undisturbed; their commits (T2L-stamps, openset-3,
  stall-datum, pack3-refresh, supply-status-3, subj-precheck, seat-audit) land and are absorbed as-is.
- pr-watch.py daemon: KILLED (pgrep 0). roster-keep8 cron: PAUSED (job 0bf1100a187a).
  rafa-ross-graph-monitor: already paused.
- Public pso-metal main: at 305c9e4 (T2 seat) + e242ee6 errata; this datum commit lands on top and
  is the last integrator write of the window.
- T3 seat lane sa-0-76ded0ec was stop-requested at 13:24 (its partial result arrives post-stop;
  absorb, never act).
- Chain position: T2 LANDED 305c9e4; T3 = this partial payload (dirty, resumable); BK/T6a/T4-synth/
  T5-synth PARKED with wake-prep docs landed (51c812f, e17e498, 6865867, 8bbe068); pin-bump
  bump-with-433-wait stands (6be7983 + 9de948a).

*Claims==stat: docs/p3-t3-seat-stop-1.md (1 file). Zero builds. identity Scott Lowry <Scott@ScottLowry.net>.*
