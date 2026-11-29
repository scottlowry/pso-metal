# P3-REPIN-STOP2-DATUM (t_repinrun2, 2026-11-28 20:45) — input for recipe v3

Re-pin 6b38b53837 -> e8000a1d9 STOPPED pre-edit (zero tracked changes, zero build events, tree clean, submodule @6b38b53837 detached clean). Target pin e8000a1d9df94dfcf8803bed825ea14410babe9c present in store. Typed recipe (docs/p3-repin-425-1.md) verified verbatim where typed — all slice-body pairs, C-d closure (is_ready() free @MallocLoadFilePrc.cpp:1345, wait_ready_loop @:963), font replacements @:540/:542/:543/:552, §5 fixes, §2 ERA shas.

UNPREDICTED drift (untyped; same mechanical class — qual-strip/rename/roster-rebase; NO seam redesign):

1. gen_ladder9 GMS_ROSTER: 7 tip names moved — bare update_keyboard_menu, free_global; renames free_texture_f256_backtext <- TAdSinglePlyChrSelectGC::free_singleton_805D65C0, release_texture_f512_multiplay <- TAdGameStartSubGC::destroy_instance, free_held_object, set_ending_callback/free_ending_callback, free_chr_select_singleton. LOBBY_ROSTER: 3 bare renames (destroy_global_object, update_menu_cursor_selection, free_global_object).
2. gen_ladder8 ER_ROWS main_phase_table: 10 rows drift @tip :344-365 — incl NON-qual-strip renames: row3 TKeyBoardControl::update_menu_scene -> init_movie_phase; row8 TKeyBoardControl::run_main_frame -> update_ending_sequence + TAdEndText::cleanup -> exit_ending_sequence; row18 TAdSinglePlyChrSelectGC::run_frame -> run_single_player_char_select_frame.
3. gen_ladder8 LOGO_ROSTER (TLogo.cpp table @tip :40-48): 6 names drift (same rename family); LOGO_BACK/GX_CITE keys need re-base.
4. gen_ladder7 anchor_lines: title row (:346) + file-select row (:349) drifted (release_scene_resources, bare update_main_menu_scene).
5. ladder9 noop(): TAdSinglePlyChrSelectGC::noop(); -> bare noop(); @_Scenes.cpp:518 must_contains pair untyped.
6. Host seam surface (authoring, not text-pairs): debug_text_render_enabled + sound_request_expiry_suspended have NO era-header decls (src-defs only: ScreenSpriteDraw.cpp:107, SoundRequests.cpp:36) -> prelude externs lbl_805D3584/lbl_805D6279 (ladder7_run_prelude.h:77/:303) must rename; ladder7_seam.cpp:19/:101/:230 (TLobby::wait_ready_loop def), ladder7_test.cpp:175-183 (TQuestVmDownLoadServer::is_ready() x4), gx_logo_driver.cpp:54/:98, ladder6/7/9 preludes' dissolved-TLobby class stubs, snd slice new complete-type need (TObjPlayer::position).

Recommendation: v3 = extend 425-1 §4 with (a) machine-derived roster blocks (regenerate from git show e8000a1d9 — deterministic), (b) host-seam rewrites as explicit edit table. Composite-sha-03993efc STOP condition carries forward.
