# P3-REPIN-425-2 — typed re-pin batch v3: 6b38b53837 → e8000a1d9 (covers ALL 6 datum classes)

Extends docs/p3-repin-425-1.md (typed base — carries in full unless superseded here) into a
complete typed batch for the six untyped drift classes of docs/p3-repin-stop2-datum.md.
Method: every roster/sig/body line machine-derived from `git show e8000a1d9:<path>` (object
reads only; submodule checkout untouched detached clean @6b38b53837); every host line read
at repo HEAD (70f568a at task issue; verified byte-identical 70f568a..47b5082 for ALL cited
host lines — R-b's two landed commits touch docs only). Zero builds, zero launches, disc
paths never printed. Card t_repinv3.

Datum-count corrections (machine diff, this turn): ER_ROWS drift = **13 rows** (datum said 10
— the 10 are pure `TLobby::`/`TKeyBoardControl::` qual-strips; rows 3/8/18 carry renames too:
row3 init_movie_phase, row8 update_ending_sequence+exit_ending_sequence, row18
run_single_player_char_select_frame). LOGO_ROSTER drift = **5 names** (datum said 6; ptrs
4,5,7,9,11). GMS = 7 pairs / 11 names. LOBBY = 2 pairs / 3 names. 62-callee census canary
(gen_ladder9 :348) **survives**: new distinct = 60 + 2 = 62, verified.

## 1. GENERATOR ROSTER BLOCKS (paste-ready; old → new, generator line @HEAD)

### 1a. gen_ladder9_trial.py GMS_ROSTER :297,298,299,303,307,314,316 (era table @tip _Scenes.cpp:103)
```
-    ("TLobby::update_keyboard_menu", "TLobby::free_keyboard_soft_resources"),
+    ("update_keyboard_menu", "free_keyboard_soft_resources"),
-    ("register_texture_f256_ad_pic_2", "TAdSinglePlyChrSelectGC::free_global"),
+    ("register_texture_f256_ad_pic_2", "free_global"),
-    ("register_texture_f256_backtext", "TAdSinglePlyChrSelectGC::free_singleton_805D65C0"),
+    ("register_texture_f256_backtext", "free_texture_f256_backtext"),
-    ("register_texture_f512_multiplay", "TAdGameStartSubGC::destroy_instance"),
+    ("register_texture_f512_multiplay", "release_texture_f512_multiplay"),
-    ("register_texture_logo_e", "TLogo::free_held_object"),
+    ("register_texture_logo_e", "free_held_object"),
-    ("TLobby::set_ending_callback", "TLobby::free_ending_callback"),
+    ("set_ending_callback", "free_ending_callback"),
-    ("alloc_quest_download_buffer", "TLobby::free_chr_select_singleton"),
+    ("alloc_quest_download_buffer", "free_chr_select_singleton"),
```
Header comment `:294` era-rows cite → `era rows @tip :104-126`. GX_CITE key :357
`"TLogo::free_held_object"` → `"free_held_object"` (else the pair-12 gx cite silently drops).

### 1b. gen_ladder9_trial.py LOBBY_ROSTER :320,326 (era table @tip _Scenes.cpp:130)
```
-    ("initialize_lobby_title_scene", "TLobby::destroy_global_object"),
+    ("initialize_lobby_title_scene", "destroy_global_object"),
-    ("TLobby::update_menu_cursor_selection", "TLobby::free_global_object"),
+    ("update_menu_cursor_selection", "free_global_object"),
```
`:319` comment → `era rows @tip :131-137`.

### 1c. gen_ladder8_walk.py ER_ROWS (13 rows; era block @tip SystemBootInit.cpp:343, rows :344-365)
```
:166 -    { TAdMultiChgGameModeGC::init_title_phase, run_game_mode_select_frame, TLobby::release_scene_resources },
:166 +    { TAdMultiChgGameModeGC::init_title_phase, run_game_mode_select_frame, release_scene_resources },
:167 -    { TKeyBoardControl::update_menu_scene, update_movie_phase, exit_movie_phase },
:167 +    { init_movie_phase, update_movie_phase, exit_movie_phase },
:168 -    { TAdMultiChgGameModeGC::init_dialing_select_phase, run_game_mode_select_frame, TLobby::release_scene_resources },
:168 +    { TAdMultiChgGameModeGC::init_dialing_select_phase, run_game_mode_select_frame, release_scene_resources },
:169 -    { TKeyBoardControl::update_main_menu_scene, run_main_frame, exit_main_menu_scene },
:169 +    { update_main_menu_scene, run_main_frame, exit_main_menu_scene },
:170 -    { TAdMultiChgGameModeGC::init_story_select_phase, run_game_mode_select_frame, TLobby::release_scene_resources },
:170 +    { TAdMultiChgGameModeGC::init_story_select_phase, run_game_mode_select_frame, release_scene_resources },
:171 -    { TAdMultiChgGameModeGC::init_multi_save_phase, run_game_mode_select_frame, TLobby::release_scene_resources },
:171 +    { TAdMultiChgGameModeGC::init_multi_save_phase, run_game_mode_select_frame, release_scene_resources },
:172 -    { start_ending_sequence, TKeyBoardControl::run_main_frame, TAdEndText::cleanup },
:172 +    { start_ending_sequence, update_ending_sequence, exit_ending_sequence },
```
NULL sentinels stay at rows 0/17/20 (tip :344/:361/:364, verified) → `slots()` special-case
indices gen8 :209 unchanged. Remaining 6 rows:
```
:173 -    { TAdMultiChgGameModeGC::init_time_set_phase, run_game_mode_select_frame, TLobby::release_scene_resources },
:173 +    { TAdMultiChgGameModeGC::init_time_set_phase, run_game_mode_select_frame, release_scene_resources },
:174 -    { TAdMultiChgGameModeGC::init_trial_agreement_phase, run_game_mode_select_frame, TLobby::release_scene_resources },
:174 +    { TAdMultiChgGameModeGC::init_trial_agreement_phase, run_game_mode_select_frame, release_scene_resources },
:175 -    { TAdMultiChgGameModeGC::init_enter_password_phase, run_game_mode_select_frame, TLobby::release_scene_resources },
:175 +    { TAdMultiChgGameModeGC::init_enter_password_phase, run_game_mode_select_frame, release_scene_resources },
:177 -    { TAdMultiChgGameModeGC::init_level_select_phase, run_game_mode_select_frame, TLobby::release_scene_resources },
:177 +    { TAdMultiChgGameModeGC::init_level_select_phase, run_game_mode_select_frame, release_scene_resources },
:178 -    { init_offline_game_scene, dispatch_offline_main_frame, TLobby::teardown_scene },
:178 +    { init_offline_game_scene, dispatch_offline_main_frame, teardown_scene },
:182 -    { init_single_player_char_select_scene, TAdSinglePlyChrSelectGC::run_frame, release_single_ply_chr_select_scene },
:182 +    { init_single_player_char_select_scene, run_single_player_char_select_frame, release_single_ply_chr_select_scene },
```

### 1d. gen_ladder8_walk.py LOGO_ROSTER :221-224 (era table @tip TLogo.cpp:40) + LOGO_BACK keys
```
:221 -    "TLobby::update_keyboard_menu", "TLobby::free_keyboard_soft_resources",
:221 +    "update_keyboard_menu", "free_keyboard_soft_resources",
:222 -    "register_texture_f256_ad_pic_2", "TAdSinglePlyChrSelectGC::free_global",
:222 +    "register_texture_f256_ad_pic_2", "free_global",
:223 -    "register_texture_f256_backtext", "TAdSinglePlyChrSelectGC::free_singleton_805D65C0",
:223 +    "register_texture_f256_backtext", "free_texture_f256_backtext",
:224 -    "register_texture_logo_e", "TLogo::free_held_object",
:224 +    "register_texture_logo_e", "free_held_object",
```
LOGO_BACK dict keys (stale keys = KeyError at emit, fail-loud — must re-base): :250
`"TLobby::update_keyboard_menu"` → `"update_keyboard_menu"`; :251 `"TLobby::free_keyboard_soft_resources"`
→ `"free_keyboard_soft_resources"`; :253 `"TAdSinglePlyChrSelectGC::free_global"` → `"free_global"`;
:255 `"TAdSinglePlyChrSelectGC::free_singleton_805D65C0"` → `"free_texture_f256_backtext"`; :257
`"TLogo::free_held_object"` → `"free_held_object"`. Slot VALUE names (p8_lobby_free_keyboard_soft etc.)
stay — host-side only.

### 1e. gen_ladder8_walk.py call_funcs_reverse slice :140-141 + exit must_contains :150 (UNTYPED addition this turn)
```
:141 -     *slice_fn("fst", "void TLobby::call_funcs_reverse(void *table, unsigned int size) {",
:141 +     *slice_fn("fst", "void call_funcs_reverse(void *table, unsigned int size) {",
:150 -                "TLobby::call_funcs_reverse(logo_load_callback_table, sizeof(logo_load_callback_table));",
:150 +                "call_funcs_reverse(logo_load_callback_table, sizeof(logo_load_callback_table));",
```
Tip body @TFontSmallTask.cpp:251 re-verified byte-identical except the sig (6 member must_contains
at :142-144 hold verbatim). :140 keep-name `"TLobby::call_funcs_reverse"` → `"call_funcs_reverse"` (cosmetic, same hunk).

### 1f. gen_ladder7_runframe.py anchor_lines :194,:196 (era rows @tip :346/:349)
```
:194 -anchor_line("sbi", "    { TAdMultiChgGameModeGC::init_title_phase, run_game_mode_select_frame, TLobby::release_scene_resources },",
:194 +anchor_line("sbi", "    { TAdMultiChgGameModeGC::init_title_phase, run_game_mode_select_frame, release_scene_resources },",
:196 -anchor_line("sbi", "    { TKeyBoardControl::update_main_menu_scene, run_main_frame, exit_main_menu_scene },",
:196 +anchor_line("sbi", "    { update_main_menu_scene, run_main_frame, exit_main_menu_scene },",
```
Note :196 comment `file-select row (spec §4 :346)` → `(:349)`. Logo row :192 + walk lines :198/:200 hold verbatim at tip (verified).

### 1g. ladder9 noop + must_contains pairs (datum item 5) + §4.4-typed lines carried for one-hunk application
```
:186 -                "TAdSinglePlyChrSelectGC::noop();",
:186 +                "noop();",
:187 -                "if (TAdPlayerLoadGC::get_instance() == 0) {",
:187 +                "if (get_card_load_sequence_state() == 0) {",
:147 -                "TLobby::reset_keyboard_state();", "apply_phase_keyboard_mode();",
:147 +                "reset_keyboard_state();", "apply_phase_keyboard_mode();",
:156 -                "TParticleCtrl::create_quad_sprites();",
:156 +                "create_quad_sprites();",
:174 -               ["TLobby::call_funcs_reverse(lobby_scene_release_callback_table, sizeof(lobby_scene_release_callback_table));"]), "mfcg")
:174 +               ["call_funcs_reverse(lobby_scene_release_callback_table, sizeof(lobby_scene_release_callback_table));"]), "mfcg")
:193 -     *slice_fn("plr", "s32 TAdPlayerLoadGC::get_instance() {",
:193 +     *slice_fn("plr", "s32 get_card_load_sequence_state() {",
:277 -     *slice_fn("chs2", "u8 *TAdSinglePlyChrSelectGC::get_global_state() {",
:277 +     *slice_fn("chs2", "SystemSaveData *TAdSinglePlyChrSelectGC::get_global_state() {",
```
Tip facts: run_game_mode_select_frame @ _Scenes.cpp:492, bare noop @:518, `TAdSinglePlyChrSelectGC::run_save_load_sequence();` :517 STAYS qualified (no edit);
`TLobby::clear_callback_and_reset_keyboard();` and `TParticleCtrl::init_heap(0x100000);` STAY qualified (:458/:473) — must_contains :149-150 unchanged;
plr def @tip src/pso/ui/frontend/CardLoadSequenceState.cpp:5 (3 lines, `return card_load_sequence_state;` holds);
chs2 def @tip TAdSinglePlyChrSelectGC_GlobalState.cpp:5 (path per §4.4; `return (u8 *)system_save_payload;` must_contains :278 = seat read, stop #3 carries).
SRC path re-points (424-1 §1 typed): :55 mfcg → `.../TAdMultiChgGameModeGC_Scenes.cpp`, :59 plr → `.../CardLoadSequenceState.cpp`, :60 chs → `..._CardSequence.cpp`, :61 chs2 → `..._GlobalState.cpp`.

### 1h. gen_ladder7_runframe.py lobby/rt/sbi sigs (typed bodies, carried here so §1 is the complete generator diff set)
- :34 SRC lobby → `src/pso/system/MallocLoadFilePrc.cpp`; :37 SRC rt → `src/pso/render/ScreenSpriteDraw.cpp`
- :101 sig → `"s32 is_ready() {"` (tip :1345; 4 must_contains: :102 `"wait_ready_loop();"`, other three hold — body re-verified this turn)
- :115 tlogo must_contains → `"is_ready()"`
- :158 sig → `"void run_tasks() {"` (tip SystemBootInit.cpp:103 — **untyped in 425-1, found this turn**); :159 → `"clear_shadow_pass_request();"`
- :148/:154/:155 → `"run_tasks();"`, `"begin_effect_render();"`, `"end_effect_render();"`; :151 → `"render_debug_text(debug_text_render_enabled);"` (tip render_tick body @ScreenSpriteDraw.cpp:487 re-verified: `TCameraCtrl::restore_full_screen_view();` stays qualified)
- :166/:168 er slice_line → `void begin_effect_render() { disable_scene_fog(); apply_scene_fog(); }` / `void end_effect_render() { enable_scene_fog(); apply_scene_fog(); }` (§4.2 one-liners)
- gen_ladder6_logo.py :43 must_contains → `"is_ready()"` (gx side)

## 2. HOST-SEAM EDIT TABLE (file:line @HEAD — all lines verified identical 70f568a..47b5082)

| # | file:line | old (needle) | new |
|---|---|---|---|
| S1 | ladder7_run_prelude.h:77 | `extern s8 lbl_805D6279;` | `extern s8 sound_request_expiry_suspended;  /* def-site SoundRequests.cpp:36; NO era-header decl — prelude-local extern, C++ linkage (era src-def sits outside any extern "C" block; host def ladder7_seam.cpp same TU set, linkage self-consistent) */` |
| S2 | ladder7_run_prelude.h:303 | `extern s32 lbl_805D3584;` | `extern s32 debug_text_render_enabled;  /* def-site ScreenSpriteDraw.cpp:107 = 1 (.data INIT; inside era extern "C" block — host side is prelude extern + seam def, both C++, glue reads it in the same TU set: linkage consistent, era linkage irrelevant to host) */` |
| S3 | ladder7_run_prelude.h:93 | `struct TObjPlayer { static void clear_shadow_pass_request(); };` | `struct TObjPlayer { Vec position; };  /* complete-type need: snd slice SoundRequests.cpp:348 &p->position (era member TObjBase.h:60 Vec position;) */` + new free decls `void clear_shadow_pass_request();  void run_tasks();  /* tip bare calls: SystemBootInit.cpp:103 body :104, ScreenSpriteDraw.cpp:489 */` — and :329 `struct TKeyBoardControl { static void run_tasks(); };` DELETED (replaced by the free decl) |
| S4 | ladder7_run_prelude.h:123 | `struct TQuestVmDownLoadServer { static s32 is_ready(); };` | `s32 is_ready(void);` |
| S5 | ladder7_run_prelude.h:143-153 | `struct TLobby { … }` carrier | → `struct TLobby { static void clear_callback_and_reset_keyboard(); };  /* ONLY member still era-qualified at tip (_Scenes.cpp:458/:465/:470) */` + free `void wait_ready_loop(void);  void call_funcs_reverse(void *table, unsigned int size);  void reset_keyboard_state(void);  void invoke_callback(void);  void noop(void);  /* era empty def TCharSaveSequence.cpp:78 */` — `init_sound_mode` DROPPED from carrier: era free decl `int init_sound_mode();` @tip SoundRequests.h:36, already visible via prelude :63 include |
| S6 | ladder7_seam.cpp:19 | `s8  lbl_805D6279;` | `s8  sound_request_expiry_suspended;` |
| S7 | ladder7_seam.cpp:101 | `s32 lbl_805D3584 = 1;` | `s32 debug_text_render_enabled = 1;` (INIT 1 is asserted by P11 — do NOT drop the `= 1`) |
| S8 | ladder7_seam.cpp:230 | `void TLobby::wait_ready_loop() { l7_note(LC7_READY); g_ready_pump_calls++; }` | `void wait_ready_loop() { l7_note(LC7_READY); g_ready_pump_calls++; }` |
| S9 | ladder7_test.cpp:175,:178,:181,:183 | `TQuestVmDownLoadServer::is_ready()` ×4 | `is_ready()` ×4 (comments :52/:122 lbl_/TLobby_800F8AA8 cites = cosmetic, same hunk optional) |
| S10 | hg3_trial_seam.cpp:160 | `void TLobby::reset_keyboard_state() {` | `void reset_keyboard_state() {` |
| S11 | hg3_trial_seam.cpp:162 | `void TLobby::invoke_callback() {` | `void invoke_callback() {` |
| S12 | hg3_trial_seam.cpp:163 | `int TLobby::init_sound_mode() {` | `int init_sound_mode() {` (matches era SoundRequests.h:36 decl) |
| S13 | hg3_trial_seam.cpp (:161) | `void TLobby::clear_callback_and_reset_keyboard()` | UNCHANGED (still member at tip) — plus new def `void noop() { g9_noop_calls++; }` beside the TAdSinglePlyChrSelectGC stub block (exact insert line = seat anchor by needle `void TAdSinglePlyChrSelectGC::noop`) |
| S14 | ladder9_trial_prelude.h:107 | `static void noop();` | DELETED from carrier (free decl now in S5; :106 run_save_load_sequence STAYS member — still qualified at tip) |
| S15 | ladder6_tex_prelude.h:57-59 | `struct TQuestVmDownLoadServer { static void *alloc(u32 size); static s32 is_ready(); };` | `void *alloc(u32 size);  s32 is_ready();` (LB-1 comment cites site text `alloc(size)` @tip TObjSinBoard.cpp) |
| S16 | ladder6_tex_prelude.h:70-73 | `struct TLobby { static void debug_print(const char *fmt, ...); static void run_frame(); };` | `void run_frame(void);  void file_debug_printf(const char *format, ...);  /* era decl FileExtension.h:7 — not on the D4 include graph, declared locally */` |
| S17 | ladder6_test.cpp:66 | `void *TQuestVmDownLoadServer::alloc(u32 size) {` | `void *alloc(u32 size) {` |
| S18 | ladder6_test.cpp:73-74 | `void TLobby::debug_print(const char *, ...) { g_debug_prints++; }` / `void TLobby::run_frame() { g_lobby_rframe_calls++; }` | `void file_debug_printf(const char *, ...) { g_debug_prints++; }` / `void run_frame() { g_lobby_rframe_calls++; }` |
| S19 | **gx_logo_driver.cpp:49,:54,:55,:98 — APPLY AFTER R-B LANDS; anchor by needle-text, not line number** (R-b owns host/gx concurrently; line numbers already drifted once by SEQ8 exposure per p3-anchor-audit-2) | `void *TQuestVmDownLoadServer::alloc(u32 size) {` / `void TLobby::debug_print(const char *, ...) { g_debug_prints++; }` / `void TLobby::run_frame() { g_lobby_rframe_calls++; }` / `s32 TQuestVmDownLoadServer::is_ready() { l6_note(LC_READY); return 0; }` | free forms matching S17/S18 + `s32 is_ready() { l6_note(LC_READY); return 0; }` (trap-guard semantics unchanged: returns 0). gx ladder6_logo_prelude.h carriers get the same free decls (needle `struct TQuestVmDownLoadServer`/`struct TLobby`) |
| S20 | bringup.mk:19 | `LOBBY_SRC := $(DECOMP_ROOT)/src/pso/unk/TLobby_803DE778.cpp` | `…/src/pso/system/MemoryMove.cpp` (move_data @tip MemoryMove.cpp:8, sig byte-identical → :124-127 guard survives verbatim) |
| S21 | bringup.mk SRC-path vars | 11 dead paths (this turn's existence scan at tip): TObjPlayer_8023E480→player/PrsTextureLoad.cpp, text_803D96A8→render/MatrixStack.cpp, text_803DA798→render/TextureState.cpp, text_803DD5E0→render/TextureLoad.cpp, TAdMultiChgGameModeGC_8023E7A8→…_Scenes.cpp, TAdPlayerLoadGC_80076BBC→CardLoadSequenceState.cpp, TAdSinglePlyChrSelectGC_8001ED80→…_GlobalState.cpp, _801FBF54→…_CardSequence.cpp, _803DA038→render/TextureNameExtension.cpp, TLobby_800F8AA8→DEAD (move refs to MallocLoadFilePrc.cpp), plus generator SRC dicts per 1g/1h | one-for-one `s|old|new|` per var; post-edit gate: every `src/pso/…` literal in bringup.mk + the 6 gen_*.py must exist at tip (loop check in §3 step 3) |
| S22 | hg3_walk_seam.cpp:110, f7_language.cpp:136/138, ladder3_quest_prelude.h:35 | comment cites only (`era TLobby::release_scene_resources`, `era TLobby::debug_print channel`, `TQuestVmDownLoadServer::alloc leg`) | comment rot — optional, zero functional edit |

Linkage decision stated once (datum's decl-vs-def check): **era headers carry NO decls for
debug_text_render_enabled / sound_request_expiry_suspended** (tip `git grep include/*` = ∅;
src-defs ScreenSpriteDraw.cpp:107 / SoundRequests.cpp:36). Form chosen: prelude-local
`extern <type> <name>;` WITHOUT `extern "C"` — the host never compiles the era .cpp; the only
def+ref pair is prelude-decl → seam-def → glue-ref inside one C++ TU set, so C++ linkage is
self-consistent and era-side C linkage of the def is irrelevant to host link. (The one era decl
that DOES exist — `int init_sound_mode();` @SoundRequests.h:36 — is already included at prelude
:63; the seam def must match it exactly, int return, no extern "C".)

## 3. BATCH ORDER (single pre-build commit → detach → regen → gates)

1. **Pre-detach (everything in §1+§2 in ONE pso-metal commit, own-path adds; no build):**
   1a §1a–1h generator roster/sig/must_contains/path blocks; 1b §2 S1–S18, S20–S21 (bringup-side);
   1c 425-1 §4.1–§5 edits + §2 ERA sha lines + §1 prs guard (typed base);
   1d **S19 gx rows LAST within the commit and ONLY after R-b lands** (needle-anchored; if R-b
   is still out at seat time, land S19 as a follow-up commit — batch order tolerates the split,
   gates below run once, after all edits).
2. **Detach:** `git -C external/pso-decomp checkout e8000a1d9` (seat-only allowed op; then
   `git add external/pso-decomp` + pin commit). No other submodule writes ever.
3. **Regen (post-detach, generators on worktree):** all 6 gen_*.py bringup + gen_ladder6_logo.py
   + gen_font_statics + gen_input_pump + gen_hg2_static_tree; run the S21 existence loop (every
   era path literal resolves). ANY GUARD ABORT = stop condition (§4 #1). Zero hand-edit of outputs.
4. **B4 waivers (post-detach):** gen_waivers.py on-disk tip regen → d4382fcd re-approval →
   waiver-header.sha256 re-pin → parse-gate TSV verdicts re-run for changed/added assert names
   (424-1 §2b). **Position: AFTER regen, BEFORE any build event** — D8 regime: waiver.stamp is
   VERIFY-only (bringup.mk:62-68, sha compared, zero regen); all `| waiver.stamp` order-only
   prereqs resolve once the header + pin are current.
5. **Gates (the only build events, target ≤1 + 1 fix iteration per 425-1 §8):**
   `bash host/bringup/run.sh` rc=0 AND exactly **14 `EXIT=0` lines** (current HEAD count,
   re-verified this turn) AND `bash host/gx/run_window.sh` rc=0 AND first-window composite sha
   == **c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb** (t_decodfix
   re-pin, docs/p2-seq9-datum-1.md §7 — was 03993efc…/18419 B, moved by the authorized
   CMPR bit-order decode fix, NOT by supply drift; 18011 B) —
   **MUST stay byte-equal, else STOP** (composite drift = pixel/era-truth regression, never
   re-pin the sha to unblock).

## 4. STOP-CONDITIONS v3 (superset of 425-1's 8, which carry verbatim; #2/#3 apply unchanged)

9. any §1 roster/anchor line fails to byte-match the tip text at regen (two-source guard fires) — stop that generator, no hand-edit of generated output;
10. any §2 needle (S19 especially) missing or duplicated at apply time because of concurrent R-b edits — HOLD that file's rows, land the rest, re-anchor; never renumber blind;
11. run.sh exit regime ≠ 14 `EXIT=0` lines without a cited upstream improvement (suite-count drift = silent binary loss);
12. free-name collisions in a TU set after S3/S5/S15/S16 dissolution (`alloc`/`noop`/`run_tasks`/`is_ready` shadow a stdlib/era-header decl the TU includes) — resolve by carrier-local rename disclosed in receipt, not by keeping dead class stubs;
13. bringup.mk / generator existence loop (step 3) finds any era path still dead at tip;
14. move_data sig count ≠ 1 at MemoryMove.cpp:8 (S20 guard);
15. TLobby::clear_callback_and_reset_keyboard or TParticleCtrl::init_heap found bare at regen (they are asserted STAY-qualified this turn — a flip means datum under-scoped again: STOP and re-datum);
16. composite sha ≠ c5dbc75d (step 5; t_decodfix re-pin, datum §7).

## 5. HONEST COVERAGE

Re-derived machine-side this turn (roster/sig/body lines, all from `git show e8000a1d9`):
gen_ladder9_trial.py (GMS/LOBBY tables :103/:130, run_game_mode_select_frame body, GX_CITE,
census canary count 60+2=62), gen_ladder8_walk.py (ER_ROWS 22-row block @:343, LOGO_ROSTER
@TLogo.cpp:40, LOGO_BACK key set, call_funcs_reverse sig @:251), gen_ladder7_runframe.py
(anchor set @:343-365, run_tasks sig @:103, is_ready/wait_ready_loop @MallocLoadFilePrc.cpp:1345/:963,
render_tick body @ScreenSpriteDraw.cpp:487, plr @CardLoadSequenceState.cpp:5, chs2 def
@TAdSinglePlyChrSelectGC_GlobalState.cpp:5), host: ladder7_run_prelude.h, ladder7_seam.cpp,
ladder7_test.cpp, hg3_trial_seam.cpp:160-163, hg3_walk_seam.cpp:110, ladder6_tex_prelude.h,
ladder6_test.cpp:66-74, ladder9_trial_prelude.h:105-115, gx_logo_driver.cpp:49-98,
gen_ladder6_logo.py:43, bringup.mk era-path census + waiver/D8 regime, run.sh EXIT count.

NOT settleable zero-build → seat-event items (each already typed elsewhere): h2g/g2h stamp
re-authoring on the `const void *` chunk surface (425-1 stop #2, seat compile); chs2 tip
return-body read (425-1 stop #3); hg2 81/81 census regen (425-1 §4.8); prs_glue option-A link
proof (425-1 §8); B4 gen_waivers regen + d4382fcd re-approval (seat, step 4 above);
f7_language.cpp era-chain internals (host-authored, cites only — S22); ladder3/4/5 prelude
stubs beyond the comment-level TLobby mentions checked here.
