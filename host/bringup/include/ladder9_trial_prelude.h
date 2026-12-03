/* P2-HG3 rung-6 "arrival at the trial screen" — BRINGUP-5 prelude (HG3-275..281).
 *
 * Prepended (via include) to the GENERATED slice TU host/bringup/gen_ladder9_trial.py
 * -> build/bringup/gen/ladder9_trial_glue.cpp. Carries every external the verbatim
 * bodies touch that the rung-5/6 prelude does not already declare, in the L7-1
 * minimal-carrier grammar: class shapes reduced to the members the sliced bodies
 * actually touch, each with its era header cite (verified same-turn at the pin
 * 6b38b53837 — docs/p2-bringup5-roster-1.md grades govern every counted slot).
 *
 * Host status legend per the roster: REAL = verbatim era body in the glue TU;
 * COUNTED = records, never fakes era behavior (hg3_trial_seam.cpp); LOUD = LB-3
 * fail-loud canary; gx-landed = cited, counter-backed bringup-side (L8-5 regime).
 */
#ifndef LADDER9_TRIAL_PRELUDE_H
#define LADDER9_TRIAL_PRELUDE_H

#include "ladder7_run_prelude.h"

/* ---- callback-table carrier (era include/pso/map/FloorResourceCallbacks.h:6-9
 * verbatim shape {load, unload} = 2 function pointers). Host stride 16B keeps the
 * L8-4 parity law EXACT: run_load_callback_table (LoadFrameEntry {fn,id}) reads
 * offset 0 (LOAD half fires forward); TLobby::call_funcs_reverse (LobbyFrameEntry
 * {id,fn}) reads offset 8 (RELEASE half fires back-to-front); n = sizeof/16 = the
 * era row counts 23/7 both walkers, both sides. ---- */
struct FloorResourceCallbacks { void (*load)(void); void (*unload)(void); };
extern FloorResourceCallbacks game_mode_select_scene_callbacks[23];      /* GENERATED, row-count census canary */
extern FloorResourceCallbacks lobby_scene_release_callback_table[7];     /* GENERATED */
/* ---- S8 walker + S15 tail riders (defs: REAL verbatim slices in the glue TU): ---- */
s32 run_load_callback_table(void *table, u32 size);
void unload_lobby_scene_resources(void);
void load_lobby_scene_resources(void);
/* ---- S9/S10/S12 unit-level legs (REAL verbatim slices in the glue TU): ---- */
void init_game_mode_select_scene(void);
void run_game_mode_select_frame(void);
/* ---- the four era scene stores (VERBATIM data lines in the glue TU; test reads/writes them) ---- */
extern s32 multi_chg_game_mode_state;
extern int chg_game_mode_state_synced;
extern s32 game_mode_scene_change_state;
extern TObject *game_mode_scene_instance;

/* ---- light carrier (init_game_mode_select_scene touches ONLY .direction.x/y/z;
 * era TObjLight_80133568.h:56-61: TObjLightSceneLightState : LightEntry, the
 * direction Vec is the era member read; default_scene_light_config passes by
 * address ONLY). Angle lookup decls: include/pso/math/AngleLookup.h:18-19. ---- */
struct LightEntry { Vec direction; };
extern LightEntry default_scene_light_config, scene_light_state;
void init_menu_scene_lights(LightEntry *cfg, s32 n);       /* COUNTED (lights lane, roster (c)) */
f32 sin_table_lookup(s32 angle);                            /* COUNTED; args asserted (0x1555/0x9000) */
f32 cos_table_lookup(s32 angle);

/* ---- S10 prelude externs (all COUNTED shells, defs hg3_trial_seam.cpp): ---- */
void set_screen_size(f32 width, f32 height);                /* render/GinjaView.cpp:69 */
void set_copy_clear_color_argb(u32 argb, s32 a, s32 b);     /* effect/particle/EffectRender.cpp:14 */
void reset_controller_input_state(void);                    /* system/ControllerInput.h:18 */
void clear_resource_load_tasks(void);                       /* TLobby_800F8AA8.cpp:1328 */
void apply_phase_keyboard_mode(void);                       /* TLobby_800F8AA8.cpp:834 */
s32 is_area_transfer_pending(void);                         /* TLobby_800F8AA8.h:37 — era-zero host default (rung-5 pending==0 guard precedent) */
void load_floor_sound_bank(s32 floor);                      /* audio/SoundPlayback.h:22 — L9-2: LB-3 audio-dark by DEFAULT; the golden walk arms a counted witness; canary runs un-armed */
void play_area_music(char *name);                           /* audio lane (apply_bgm_col_ctrl tail; not sliced — never selected in-span) */

/* ---- scene carriers (L7-1 grammar; members = exactly what the sliced bodies
 * touch; era cites per docs/p2-bringup5-roster-1.md) ---- */
struct TAdMultiChgGameModeGC {
    static void init_trial_agreement_phase();   /* REAL slice S9 :541 */
    static void open_trial_agreement_scene();   /* REAL slices S11 :214/:283/:313 */
    static void open_time_set_scene();
    static void open_title_scene();
    static void sync_mode_state();              /* REAL slice :547 (one-behind law) */
    static void create_mode_scene();            /* REAL slice S13 (L9-1 loud arms) */
    static void load_scene_resources();         /* REAL era-empty slice (a)(a) pair — the self-contained init witness */
    static void free_scene_resources();
    static void apply_bgm_col_ctrl(const char *name);  /* COUNTED :194-198 (audio-dark; skip-set law asserts it never fires for {0,8,23}) */
};
struct TWindowMessageLog;                            /* HG3-284: live-handle carrier (obj_heap 0x98 stamp block, TWindowMessageLog.h:33 era assert) */
struct TAdScrollWinGC {                          /* HG3-284: window-build STORE proof — counted shell flipped to LIVE handle stamp (era ctor :27-61 store law over the §9 census mints); method twins (285-289) stay counted, witnesses hg3_heap_supply.cpp */
    TAdScrollWinGC(class TAdTrialAgreementGC *owner, s32 a, s32 b);
    TWindowMessageLog *m_window;                 /* era member TAdScrollWinGC.h:28 — NULL at :35, stamped once at :41 (write-once gate) */
};
struct TAdAgreementBaseGC : TObject {            /* era header :9 (base state machine = next rung; only the ctor init-list rides here) */
    TAdAgreementBaseGC(TObject *parent);
};
struct TAdTrialAgreementGC : TAdAgreementBaseGC {
    static const char *name;                     /* REAL data slice :52 (m_name pin) */
    TAdTrialAgreementGC(TObject *parent);        /* REAL ctor slice :84-93 */
    void on_agree();                             /* REAL one-liner :40 (mode-8 store proof) */
    void on_decline();                           /* REAL one-liner :39 (request_main_phase(0) honest quit) */
    s32 check_card_file();                       /* REAL slice :55-74 (probe chain rides counted era-zero externs) */
    void wait_for_load();                        /* REAL slice :42-49 (unreachable w/o card — assert 0) */
    TAdScrollWinGC *scroll_window;
};
struct TAdTimeSetGC : TObject {
    TAdTimeSetGC(TObject *parent);               /* COUNTED shell ((c) time-set screen chain, O1: rests at NULL branch) */
    void apply_settings();                       /* REAL slice :885-899 — NULL-branch leg ONLY (owner default O1, docs/p2-memcard-1.md §3) */
    void restart_main_phase();                   /* REAL slice :901-903 */
    void change_state(s32 new_state);            /* COUNTED (state-table leg = TAdTimeSetGC machine, next rung); arg captured (O1: ==1 exactly) */
    void load_scene_resources();                 /* GMS row 8 pair — COUNTED (era body EMPTY at pin, roster §2) */
    void free_scene_resources();
};
/* ---- S16 TTitleScene family (docs/p3-t3-presheet-1.md §2.3 + §7 E5; era decls
 * include/pso/ui/frontend/TTitleScene.h:28-40 @8369a016f, TTitleMenu.h:22-28,
 * TTitleBackground.h:10-16, TTitleLogo.h:8/:12 [successor of PIN-ONLY TUnk_804EE470]).
 * ctor REAL VERBATIM slice (glue); heavy legs counted (seam). SEAT CORRECTION disclosed:
 * member names follow era header pad_28/pad_30 + TObject *transition_children[3]
 * (sheet carrier's m_28/m_30/TParticleCtrl* were paraphrase; era text wins). ---- */
struct TTitleMenu; struct TTitleBackground; struct TTitleLogo;
struct TTitleScene : TObject {
    TTitleScene(TObject *parent);               /* REAL VERBATIM slice TTitleScene.cpp:321-367 [S16] */
    TTitleBackground *title_layer;              /* era member names/shape per header cites above */
    TTitleLogo *overlay_layer;
    TTitleMenu *transition_controller;
    s32 pad_28; TObject *auxiliary_window; s32 pad_30, attract_tick, attract_timeout;
    u32 transition_flags; TObject *transition_children[3];
};
extern TTitleScene *title_scene_instance;       /* def LANDED by T2 (EV-4 first-lander; t2 §9.2); T3 extern only */
extern int lobby_game_mode_state;               /* era data VERBATIM def via glue (:209) */
extern s32 multi_chr_select_slot_chosen;        /* era data VERBATIM def via glue (TAdMultiPlyChrSelectGC.cpp:110 [tip]) */
void clear_multi_chr_select_slot_chosen();      /* REAL VERBATIM :404 */
int get_video_standard();                       /* REAL VERBATIM SystemBootInit.cpp:120-122 */
struct NJS_ARGB { f32 a, r, g, b; };            /* era NinjaTypes member shape (fields the slice touches) */
typedef Vec NJS_POINT3;                         /* era NinjaTypes.h:27 */
struct TTitleMenu : TObject {                   /* ctor REAL VERBATIM slice; render/run_task COUNTED (T4/T5) */
    TTitleMenu(TObject *parent);
    void run_task(); void render();             /* COUNTED externs */
    TObject *owner; s32 cursor, state; NJS_ARGB color; s32 frame;
};
struct TTitleBackground : TObject {             /* ctor REAL VERBATIM slice; render/run_task COUNTED (T4) */
    TTitleBackground(TTitleScene *scene);
    void run_task(); void render();
    TTitleScene *scene;
};
struct TTitleLogo : TObject {                   /* ctor REAL VERBATIM slice (TitleTextures.cpp:51-53); render/run_task COUNTED (T4); [tip] successor of PIN-ONLY TUnk_804EE470 — E5(a): era-real TObject *owner member, no cast-punned slot */
    TTitleLogo(TObject *parent);
    void run_task(); void render();
    TObject *owner;
};
struct TAdMultiPlyChrSelectGC { static void reset_slot_selections(); };  /* COUNTED — chr-select lane (TAdChrSelPlyPlateGC.cpp:204-212 arrays+chain) */
struct TObjEneDolmOlm { static void reset_count(); };                    /* COUNTED — enemy lane (lbl_805D69E8 def not in-file) */
struct CameraViewParams {                     /* carrier: members the era block :361-373 writes; begin_override COUNTED (TCameraCtrl.cpp:992 render-adjacent) */
    struct { struct { f32 center_x, center_y; } projection; f32 viewport_width, viewport_height; } screen;
    struct { f32 x0, y0, x1, y1; } scissor;
    f32 view_scale[2];
    s32 begin_override();
};
struct TScreenFadeIn {                        /* COUNTED (fade stays counted, census T3) */
    TScreenFadeIn(TObject *parent, void (*callback)(TObject *));
};
struct TItemReverseTechCtrl { static TItemReverseTechCtrl *create(TObject *parent); };  /* COUNTED */
TParticleCtrl *create_particle_controller(const Vec *pos, s32 id, s32 use_self);  /* COUNTED; era decl TParticleCtrl.h:126 */
void destroy_download_server(TObject *fade);  /* E5(c) free-fn form @tip (era :222 def; address taken at ctor :380 [tip :365 leg]); SILENT stub seam */
struct TWindowCtrlMain {                          /* HG3-284 flipped (was COUNTED shell): ctor mints the era root chain (TWindowCtrlMain.cpp:429/:432/:437 law, obj_heap regime TObject.cpp:221-223) — controllers :440-446 stay (c) COUNTED (p9_winctrl_stamp) */
    TWindowCtrlMain();
};
struct SystemSaveData; /* W2 (v7b): era struct TAdSinglePlyChrSelectGC.h:36 — fwd decl
                        * so the get_global_state return type below parses before the
                        * carrier def (:127+); @8369a016f move/rename class. */
struct TAdSinglePlyChrSelectGC {
    static void run_save_load_sequence();        /* S12 :519 — COUNTED (memcard save/load chain, boot-spine §4 skipped) */
    static SystemSaveData *get_global_state();   /* tip _GlobalState.cpp:5 — REAL slice (returns system_save_payload — MEMSCAN §1; return type follows v3 §1g sig retype) */
};
struct TAdPlayerLoadGC {
    static int load_state;                        /* era data def, verbatim line :95 of the GMS unit */
    static s32 get_instance();                    /* REAL slice TAdPlayerLoadGC_80076BBC.cpp:5-7 — R-C gate (era default VERIFIED = 0: card_load_sequence_state is an un-init'd .bss s32 at _801FBF54.cpp:66) */
    static s32 probe_card_slot(saddr chan);       /* COUNTED — returns 0: no memcard on the host (boot-spine §4 'S11 memcard deliberately skipped'); era-true no-card shape per docs/p2-memcard-1.md §2 */
    static s32 probe_and_check_card(saddr chan);  /* COUNTED — unreachable when probe==0; call-count asserted 0 (canary-can-fail) */
    static s32 check_memcard_status(s32 chan);    /* COUNTED — unreachable, assert 0 */
    static s32 find_card_file(saddr chan, const char *name);  /* COUNTED — unreachable, assert 0 */
};
struct TLanguage { static s32 set_language(s8 language); };  /* P2-FONT-F7 flip (f7-1 §3 row 4): stub -> REAL — def hg3_trial_seam.cpp rides f7_tl_set_language (TLanguage.cpp:170-190 verbatim chain on the f7_language.cpp era globals; same-language early-return idempotence live; fires ONLY on a non-NULL payload — O1 boot stance unchanged) */
s32 poll_memcard_result(s32 chan);                            /* TAdPlayerLoadGC_801E0C30.cpp:501 — COUNTED, unreachable, assert 0 */
void update_music_stream_gain(s32 user);                      /* audio/SoundRequests.h:12 — S15 tail COUNTED */
void set_cue_stream_user_gain(s32 gain);                      /* SoundRequests.h:6 — S15 tail COUNTED */
extern s32 quest_download_in_progress_now_unused;             /* marker (unused): ROSTER row-22 carrier already host-side; keeps this header honest about not re-declaring it */

/* ---- SystemSaveData carrier for the apply_settings cast (MEMSCAN §1: era
 * decl TAdSinglePlyChrSelectGC.h:35-47, sizeof 0x11C asserted there; ONLY the
 * three consumed fields carry names here — the era graph stays off (D4); the
 * full-layout assert copy rides the supply-decision leg, NOT O1). ---- */
struct SystemSaveData { u32 checksum; s16 music_stream_gain; s8 cue_stream_gain; s8 language; };
extern SystemSaveData *system_save_payload;      /* era data def VERBATIM (_801FBF54.cpp:63) — NULL ⇔ boot-init not run (MEMSCAN §1); O1 never supplies */
extern s32 card_load_sequence_state;             /* era data def VERBATIM (:66) — R-C era default 0, verified at pin */
s32 get_card_load_sequence_state(void);          /* W4 (v7b): era CardLoadSequenceState.h:6 — free accessor decl;
                                                 * REAL def sliced verbatim into the glue (CardLoadSequenceState.cpp:5-7) */
extern char pso_system_card_filename[0x20];      /* era data def VERBATIM (:85) */
/* ---- T2 title supply carriers (docs/p3-t2-presheet-1.md §2.2). Era defs VERBATIM via gen
 * glue from TTitleScene.cpp: title_texture_entries[21] :57-79, title_texture_list :81,
 * lobby_load_callback_table[4] :90-95, title_texture_filename_table :213-215,
 * lobby_title_texture_list :221. [tip] :56/:203 + TAdMultiChgGameModeGC_Scenes.cpp:131 +
 * PrsTextureLoad.cpp:37. ---- */
#include "f7_seat.h"                               /* F7Language/f7_current_language (D-F7-2 carrier set; guard-safe in seam TU which includes it too) */
/* T2 LP64 carriers (F7 D-F7-2 precedent; NO era include: hg3 TUs parse era NinjaTypes.h
 * LAYOUT_ASSERTs red under the port types.h rebind — assert-policy §4):
 * era GinjaMaterialState.h:48 NJS_TEXNAME (LP64: filename stays char*) +
 * era NinjaTypes.h @8369a016f:14-17 NJS_TEXLIST, field names/order era-true. */
struct NJS_TEXNAME { char *filename; u32 attr; union { u32 texaddr; u32 texture; u32 global_index; }; };
struct NJS_TEXLIST { NJS_TEXNAME *textures; u32 nbTexture; };
struct TitleTextureFilenameTable { const char *archive[5]; }; /* era TitleSceneTables.h — seat re-anchored exact def */
extern NJS_TEXNAME title_texture_entries[21];
extern NJS_TEXLIST title_texture_list;
extern const TitleTextureFilenameTable title_texture_filename_table;
extern NJS_TEXLIST *lobby_title_texture_list;
struct LobbyLoadCallback { void (*load)(void); void (*release)(void); };  /* era decl :86-89 (struct read at seat) */
extern LobbyLoadCallback lobby_load_callback_table[4];
void initialize_lobby_title_scene(void);        /* REAL slice [T2] — era :393-402 */
s32 load_streamed_prs_texture(const char *name, NJS_TEXLIST *texlist);  /* host def seam; era route TObjPlayer_8023E480.cpp:37-52 [tip] PrsTextureLoad.cpp:37 */
/* language index carrier: era current_language (include/pso/ui/Language.h:12); host maps to
 * f7_current_language (f7_language.cpp:360, .bss era-zero JAPANESE; ENGLISH armed by F7 golden
 * leg :556) — §6 Q1 accepted: CI default picks "Title" (era :42-44 absent branch). */
#define current_language (f7_current_language)
/* T2 counted-stub riders (§3.2 silent-rider law; seam defs bump g9_t2_inner[1]/[6]/[7]): */
void update_menu_cursor(void);                  /* tip bare-call form (EV-2 retype; f7_lobby_update_menu_cursor is the F7 REAL impl) */
void set_current_floor_area(s32);               /* era TLobby_800F8AA8 route; host counted stub */
/* era lobby_load_callback_table[4] inner carriers (silent; row 2 = era EMPTY pair, TitleTextures.cpp:55-56): */
void load_title_menu_resources(void);      void free_title_menu_resources(void);
void clear_lobby_global_flags(void);       void free_lobby_global_flags(void);
void load_title_texture_resources(void);   void free_title_texture_resources(void);
void load_title_background_resources(void);void free_title_background_resources(void);

/* ---- generated-table slot counters (defs hg3_trial_seam.cpp; pair indices
 * 0..22 = game_mode_select_scene_callbacks rows, 23..29 = lobby table rows;
 * the GMS row-11 pair carries NO slot — its table entry references the REAL
 * era-empty slices defined in the glue TU) ---- */
#define P9_DECL_SLOT(i) void p9_slot_ld_##i(void); void p9_slot_rl_##i(void);
P9_DECL_SLOT(0)  P9_DECL_SLOT(1)  P9_DECL_SLOT(2)  P9_DECL_SLOT(3)  P9_DECL_SLOT(4)
P9_DECL_SLOT(5)  P9_DECL_SLOT(6)  P9_DECL_SLOT(7)  P9_DECL_SLOT(8)  P9_DECL_SLOT(9)
/* (10 = REAL pair — no counters) */
P9_DECL_SLOT(11) P9_DECL_SLOT(12) P9_DECL_SLOT(13) P9_DECL_SLOT(14) P9_DECL_SLOT(15)
P9_DECL_SLOT(16) P9_DECL_SLOT(17) P9_DECL_SLOT(18) P9_DECL_SLOT(19) P9_DECL_SLOT(20)
P9_DECL_SLOT(21) P9_DECL_SLOT(22) P9_DECL_SLOT(23) P9_DECL_SLOT(24) P9_DECL_SLOT(25)
P9_DECL_SLOT(26) P9_DECL_SLOT(27) P9_DECL_SLOT(28) P9_DECL_SLOT(29)

/* ---- canary (L9-1): create_mode_scene arm for a mode whose scene class has
 * NOT landed. LB-3 loud, records + flushes (forked-canary regime). ---- */
void p9_fail_loud_mode_scene(s32 mode);

/* ---- seam state the HG3-275..281 test reads (defs hg3_trial_seam.cpp) ---- */
extern int g9_slot_calls[64];                    /* per generated-table slot: 0..22 GMS, 23..29 lobby (load side mirrored at +0, release g9_rl) */
extern int g9_ld[30], g9_rl[30];                 /* g9_ld[i] = load-half fires, g9_rl[i] = release-half fires (i: 0..22 GMS, 23..29 lobby; era callee names baked into the g9_note tags at the defs) */
extern int g9_fires;                             /* loud p9_fail_loud_mode_scene launches */
extern int g9_audio_loud_fires;                  /* load_floor_sound_bank LB-3 launches (un-armed) */
extern int g9_audio_arm;                         /* 0 = LB-3 default (era-honest), 1 = counted golden-walk arm (L9-2, test-set) */
extern int g9_init_leg_calls[10];                /* order legs: 0 set_screen_size .. 9 floor_sound_bank (see seam defs) */
extern int g9_cam_ctor, g9_cam_parent_is_tl_camera, g9_cam_mode;
extern int g9_quad_sprites, g9_winmain_ctor, g9_particle_heap;
extern int g9_sin_arg, g9_cos_arg, g9_light_n;
extern int g9_bgm_calls, g9_bgm_never_selected;  /* apply_bgm_col_ctrl fires (must stay 0 across in-span creates) */
extern int g9_queued_destroy_calls, g9_runsls_calls, g9_noop_calls;
extern int g9_probe_slot, g9_probe_and_check, g9_check_status, g9_find_file, g9_poll_memcard;
extern int g9_timeset_ctor, g9_timeset_parent_is_tl_01;   /* T3: title pair RETIRED — witnesses retarget to era stores (§2.4) */
extern int g9_part_ids[3], g9_part_n; extern f32 g9_part_pos_z, g9_view[10]; extern int g9_view_n; extern void *g9_fade_parent, *g9_fade_cb; extern int g9_bgm_title_adx;
extern int g9_scroll_ctor, g9_scroll_args[2];
extern int g9_change_state_calls, g9_change_state_last;
extern int g9_tail_calls[6];                     /* set_language, gain, cue_gain, init_sound_mode, unload, load (S15 non-NULL tail) */
extern int g9_area_pending;                      /* is_area_transfer_pending backing (era-zero 0; S10 abort-branch canary arms 1) */
void g9_note(const char *tag);                   /* separate witness log (g9_log/g9_log_n; the g8/LC7 vectors stay untouched) */
extern const char *g9_log[512]; extern int g9_log_n;   /* [T3 H6] cap flip w/ seam :28 */
extern const void *g9_loud_mode;                 /* mode value at the last loud arm (test-set naming optional) */

/* ---- HG3-284 heap supply S1-S4 + handle stamp (defs hg3_heap_supply.cpp;
 * spec docs/p2-hg3-284prep-1.md §9 + §1; prep §1 flip list rows) ---- */
int  p9_heap_supply_boot(void);                  /* S4+S3: allocator install BEFORE any mint (SystemBootInit.cpp:275 call shape, ladder3_test.cpp:228 precedent; init_main_task obj_heap/alt_heap spawn TObject.cpp:250-251) */
void p9_winctrl_stamp(void);                     /* TWindowCtrlMain ctor root-chain stamp (flip of seam :137) */
TWindowMessageLog *p9_scroll_window_stamp(TWindowMessageLog **slot, s32 mode, const char *text);  /* the 284 handle stamp (flip of seam :142) */
void p9_live_handle_gate(int slot_was_null, void *h);   /* write-once + live-handle gate — LB-3 loud (canary (a)) */
int  p9_teardown_flag_store_law(TObject *o, int impl);  /* §6 flag-store law gate; impl 1 = planted list-insert MUST fail (canary (c)) */
int  p9_chain_probe(void **a, void **b);         /* xmalloc->global_allocator->sys_alloc->OSAllocFromHeap chain leg */
int  p9_handle_in_obj_pool(void *p);             /* W-POOL obj_heap span membership (era pool regime, §9 S3) */
f32  p9_handle_f32(int off);                     /* guest-offset float read off the live 0x98 handle block (0x68/0x6C direct, 0x84/0x94 derived, prep §2) */
int  p9_entry_count_live(void);                  /* # of the 30 entry mints non-NULL */
extern int g9_stamp_sys_mints, g9_stamp_objheap_mints, g9_stamp_loud_fires, g9_canary_plant_null;
extern int g9_stamp_alloc_bytes, g9_stamp_append_lines, g9_stamp_chat_appends;
extern int g9_stamp_trio[3], g9_stamp_reveal_fires, g9_stamp_clamp_fires;
extern int g9_stamp_texlist_get_calls, g9_stamp_delay_base, g9_stamp_text_group, g9_stamp_text_id0;
extern int g9_winctrl_task_root_mint, g9_winctrl_instance_mint, g9_winctrl_viewport_mints, g9_winctrl_ctrl_mints;
extern void *g9_stamp_handle_block, *g9_stamp_items, *g9_stamp_lines, *g9_stamp_scrollbar;
extern void *g9_stamp_entry_handles[30];
extern void *g9_winctrl_task_root, *g9_winctrl_instance, *g9_winctrl_viewport_roots[6];
extern f32 g9_stamp_marker_uv[4];
extern char *chat_log_lines[30];                 /* era data def TWindowMessageLog.cpp:31 */
extern void *scroll_win_texture_handle;          /* era data def TAdScrollWinGC.cpp:22 (.sbss) */

#endif /* LADDER9_TRIAL_PRELUDE_H */
