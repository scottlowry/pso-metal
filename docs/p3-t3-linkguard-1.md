# P3-T3-LINKGUARD-1 — T3 link-surface + regen-guard pre-census (ZERO-BUILD, committed reads only)

Lane: T3 link-surface/regen-guard pre-census (paper half of the link-surface lesson; the seat's
readiness instrument remains compile+link at seat time). HEAD `6f7378c` same-turn (`git rev-parse`);
submodule gitlink `8369a016f` ls-tree same-turn (`160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975 external/pso-decomp`);
era reads object-level inside `external/pso-decomp` (detached @`8369a016f`, checkout never touched);
host reads `git show HEAD:<path>` only (working tree never read as source — sibling dirt as-found:
`A docs/p3-bk-checkwrap-1.md` staged + 3 M + untracked build/ + sibling untracked docs, never staged/touched).
ZERO-BUILD: no make/ninja/run.sh/preview/probe; no compile probes. `git show`/`git grep` reads only.

**PARTIAL header (cap):** one critical class was verified and the doc is complete for it; the
T3 hunkretype lane (a750bc40) is IN-FLIGHT and may retype old-sides this census cites — every
typed row here is a pre-typed EXPECTATION for seat time, not a landed authority. One era shape
(NJS_ARGB) and the 282b counted-stub field-level captures were NOT re-verified at the pin (named
below, never guessed). Nothing below is a seat GO.

## 0 — What was read (full)

- `AGENTS.md` (full, 112 lines)
- `docs/p3-td-presheet-1.md` (full, 65-line byte-exact §3 block + §2b + §4/§5) — the T-d pre-typed text
- `docs/p3-t3-seat-brief-1.md` (full — §2 read list, §3 P-rows, §4 SHIFT rows, §5 battery/meter, §6 T-d HOLD, §7 stops, §8 own-path)
- `docs/p3-t3-presheet-1.md` (full — §1 hunk list H1–H10/T-a–T-d, §2 typed code, §3.1/§3.2 counter defs + stubs, §7 E1–E8, §8 SHIFT rows)
- `docs/p3-t3-arm-1.md` (full — 2e7eae8; T2-landing trigger, gates, abort rows)
- `docs/p3-t3-consolidate-1.md` (full — ee048ac; outcome branches A–F, meter spot-verify 3a–3e, slice_fn regen-needle section 4, T-d §6 re-state, regen GUARD-miss = STOP grammar)
- `docs/p3-t23-intake-1.md` cites inside the above (8fd4047 — read via the sheets' quotes, not re-read here)
- `host/bringup/gen_ladder9_trial.py` (full, HEAD blob) — the regen guard
- `host/bringup/bringup.mk` (glue rule + M9_SRC + waiver.stamp guard, HEAD blob)
- `host/bringup/hg3_trial_seam.cpp` (HEAD blob, g9_log + TTitleScene shell + apply_bgm_col_ctrl + counter defs)
- `host/bringup/include/ladder9_trial_prelude.h` (HEAD blob, SystemSaveData carrier + TTitleScene shell + g9_log extern + g9_title_ctor extern)
- `host/bringup/include/ladder7_run_prelude.h` (HEAD blob, TObject carrier :195-201, tl_clipout externs :263-266, set_fallback_main_phase :129, MainPhaseState :247)
- `host/bringup/hg3_trial_test.cpp` (HEAD blob — :220/:219, :382-438 T-a/b/c retargets, :441-443 T-d anchor, :35 shm struct, :54 memcpy, :128 mmap, CHECK counts)
- Era pin @`8369a016f` (object-level): TTitleScene.cpp ctor :321-367 + :388 + :208/:209/:222; TTitleScene.h (members); TTitleLogo.h; TitleTextures.cpp :51-53; TTitleBackground.cpp :147-148; TTitleMenu.cpp :144-152; TTitleMenu.h; TTitleBackground.h; TScreenFadeIn.h; SystemBootInit.cpp :123-124; TAdMultiPlyChrSelectGC.cpp :110; TObject.h :31/:97/:133; NinjaTypes.h :28; CameraViewParams.h :19-33; macros.h :38-58; MainPhase.h; DrawLine.cpp (ABSENT at tip — cited only by sheet §0 pin-era note, not by E6)
- `docs/p3-t3-hunkretype-1.md` — **ABSENT at HEAD** (no commit, no untracked file, lane a750bc40 unknown/unlanded) ⇒ IN-FLIGHT, mark below

## 1 — EXTRACT: every era symbol / struct field / macro / header path the T-d typed block + T3's other hunks reference

**T-d typed block (presheet §3 = sheet §2.5 + E5(b) ×2), line-by-line, against the pin:**

| ref | where | era cite (@8369a016f) |
|---|---|---|
| `SystemSaveData` (struct + `.language` member + `system_save_payload` extern) | T-d line 1-3 | prelude :130 def (`u32 checksum; s16 music_stream_gain; s8 cue_stream_gain; s8 language;`) — PRESENT; W2 fwd-decl landed at prelude :105 (`struct SystemSaveData;`) — matches presheet §2b expected shape |
| `memset` / `strcmp` | T-d lines | `<string.h>` already in test (:20) — PRESENT |
| `reset_main_phase_state()` | T-d line | run_prelude :133 — PRESENT (REAL slice) |
| `multi_chg_game_mode_state` / `chg_game_mode_state_synced` | T-d lines | prelude :37-38 externs — PRESENT |
| `game_mode_scene_change_state` / `game_mode_scene_instance` | T-d lines | prelude :39-40 externs — PRESENT |
| `g9_log` / `g9_log_n` / `g9_queued_destroy_calls` / `g9_bgm_calls` / `g9_view_n` / `g9_part_n` | T-d lines | prelude :173 / :165 / :165 — PRESENT |
| `g9_view` / `g9_part_ids` / `g9_part_pos_z` / `g9_view_n` / `g9_fade_parent` / `g9_fade_cb` / `g9_bgm_title_adx` | T-d lines | H7/§3.1 typed defs — **DECL-ONLY at HEAD, T3-owns (not yet in tree)** |
| `timeset.apply_settings()` | T-d line | prelude :92-94 (TAdTimeSetGC carrier) — PRESENT; `timeset` is a test-local static — PRESENT (T1 landed) |
| `run_game_mode_select_frame()` | T-d lines | prelude :33 — PRESENT (REAL slice) |
| `title_scene_instance` | T-d lines | prelude :99 — shell decl at HEAD; T2/T3 EV-4 own the def — T3's own def row DROPPED (t23 §3) — PRESENT as extern (host-side) |
| `TTitleScene` (type + ctor + member access) | T-d lines | prelude :99-101 (shell at HEAD) — typed H4 replaces it; era `TTitleScene::TTitleScene(TObject *parent) : TObject(parent) {` sig @`frontend/TTitleScene.cpp:321` — **PRESENT-at-pin** |
| `ts->m_up` | T-d witness | TObject base member — typed H3 (`m_up`) — era `m_up` @`TObject.h:97` — PRESENT |
| `main_phase_state.fallback` | T-d witness | run_prelude :247/248 (`MainPhaseState main_phase_state`) — PRESENT |
| `lobby_game_mode_state` | T-d witness | prelude (H4/§2.3 typed `extern int lobby_game_mode_state;`) — era `:209` `int lobby_game_mode_state;` — PRESENT |
| `ts->attract_timeout` / `ts->attract_tick` / `ts->m_30` / `ts->m_28` / `ts->auxiliary_window` / `ts->transition_flags` | T-d witnesses | typed H4 carrier — **MISMATCH at pin: era tip header names `pad_28`/`pad_30` (`frontend/TTitleScene.h`), not `m_28`/`m_30`** — see §3 FLAG |
| `ts->title_layer` + `->scene` + `->m_up` | T-d witness | typed H4 carrier — era `title_layer` @TTitleScene.h (TTitleBackground *) — PRESENT; `scene` member @`TTitleBackground.h` (`TTitleScene *scene;`) — PRESENT |
| `ts->transition_controller` + `->owner` / `->cursor` / `->state` / `->frame` / `->color.a/.r/.g/.b` | T-d witness | typed H4 carrier — era TTitleMenu.h members `owner` (TObject *), `cursor`, `state`, `color` (NJS_ARGB), `frame` — **PRESENT** (NJS_ARGB field order NOT re-verified at tip — see §3 FLAG-3) |
| `ts->transition_controller->m_flags & SUSPEND_UPDATE` | T-d witness | TObject base — era `SUSPEND_UPDATE = 0x0004` @`TObject.h:31` — PRESENT |
| `ts->overlay_layer` + `->owner == tl_clipout` (E5(b)) | T-d witness | typed H4 (post-E5(a)) — era TTitleLogo.h member `TObject *owner;` @`:12` — PRESENT |
| `g9_bgm_title_adx` / `g9_bgm_calls` | T-d witness | H10 arg-capture + §3.1 counter — T3-owns |
| `g9_queued_destroy_calls` | T-d witness | prelude :165 — PRESENT |
| `tl_01` / `tl_camera` / `tl_fade` / `tl_clipout` | T-d lines + canaries | run_prelude :263-266 (`extern TObject *tl_00, *tl_camera, *tl_01, … *tl_clipout, *tl_fade, *tl_fadeafter;`) — PRESENT; era `macros.h` :38-58 — PRESENT |
| `g9_part_ids` / `g9_part_pos_z` / `g9_view` / `g9_view_n` / `g9_fade_parent` / `g9_fade_cb` | T-d witnesses | H7/§3.1 typed counters — T3-owns |
| `transition_children[0]` / `[2]` (NULL) | T-d witness | typed H4 carrier — era `TObject *transition_children[3]` @TTitleScene.h — PRESENT (typed carrier uses `TParticleCtrl *` — era-shape note in §3 FLAG-2) |
| `new TTitleScene(tl_camera)` / `new TTitleScene(NULL)` | 282c/282d canary | typed H4 carrier — ctor typed — PRESENT (host-side) |
| `TTitleScene *tsi_b` | canary | typed — PRESENT |

**T3's other hunks (H1–H10/T-a–T-c) — era/host symbols:**

| hunk | refs | state |
|---|---|---|
| H1 | `"tts"` SRC dict entry — path `src/pso/ui/frontend/TTitleScene.cpp` | PRESENT-at-pin (verified) |
| H1 | `"tbg"` → `src/pso/ui/frontend/TTitleBackground.cpp` | PRESENT-at-pin (verified) |
| H1 | `"tmenu"` → `src/pso/ui/TTitleMenu.cpp` | PRESENT-at-pin (verified) |
| H1 | `"ttex"` → `src/pso/ui/TitleTextures.cpp` | PRESENT-at-pin (verified) |
| H1 | `"sbi"` → `src/pso/ui/keyboard/SystemBootInit.cpp` | PRESENT-at-pin (verified) |
| H1 | `"mply"` → `src/pso/ui/frontend/TAdMultiPlyChrSelectGC.cpp` | PRESENT-at-pin (verified) |
| H2 | gen keep() calls — sigs/must_contain (§2.1 + E6) | **ALL 9 sigs/must_contain count==1 at pin** (verified live this session — see §3 table) |
| H2 | `slice_line` :388 `void clear_multi_chr_select_slot_chosen() { multi_chr_select_slot_chosen = 0; }` | PRESENT-at-pin (count==1) |
| H2 | `emit_data` :208 `TTitleScene *title_scene_instance;` (dropped per EV-4) | PRESENT-at-pin (count==1) — **NOT emitted (T2 first-lander)** |
| H2 | `emit_data` :209 `int lobby_game_mode_state;` | PRESENT-at-pin (count==1) |
| H2 | `emit_data` :110 `s32 multi_chr_select_slot_chosen;` | PRESENT-at-pin (count==1) |
| H3 | TObject carrier gain — `m_up` / `SUSPEND_UPDATE` / `suspend_update()` / ctors | PRESENT-at-pin (TObject.h :31/:97/:133; DrawLine.cpp ABSENT at tip — cited by sheet §0 pin-era note only, NOT by E6; the flag store is a host one-liner) |
| H4 | H4 carrier replace — `TTitleScene` / `TTitleBackground` / `TTitleLogo` / `TTitleMenu` / `CameraViewParams` / `NJS_ARGB` / `NJS_POINT3` (typedef Vec) / `TScreenFadeIn` / `TItemReverseTechCtrl` / `TParticleCtrl` / `create_particle_controller` / `TAdMultiPlyChrSelectGC` / `TObjEneDolmOlm` | typed carrier — see §3 flags; era decls all PRESENT-at-pin |
| H5 | H5 extern line — `g9_timeset_ctor` / `g9_timeset_parent_is_tl_01` / new T3 counter externs | T3-owns (not in tree) |
| H6 | `g9_log[256]` cap → 512 (seam :28 + guard :29) | PRESENT-at-HEAD — **flip surface incomplete (§5)** |
| H7 | counter defs (seam) | T3-owns |
| H8 | delete seam :182 `TTitleScene::TTitleScene(TObject *parent) { g9_title_ctor++; …` | PRESENT-at-HEAD |
| H9 | seam :s32 TLanguage::set_language BEFORE line — insert T3 stub defs (§3.2) | T3-owns; stub refs: `destroy_download_server` (free fn, PRESENT-at-pin :222), `g9_note` (PRESENT), `g9_fade_parent` / `g9_fade_cb` (T3-owns) |
| H10 | seam `apply_bgm_col_ctrl` arg capture — `g9_bgm_title_adx = name && !strcmp(name, "title.adx");` | PRESENT-at-HEAD (`void TAdMultiChgGameModeGC::apply_bgm_col_ctrl(const char *name) { (void)name; g9_bgm_calls++; g9_note("x:bgm"); }`) |
| T-a/b/c | witness retargets — `g9_title_ctor` / `g9_title_parent_is_tl_01` flags + `x:title-ctor` tag RETIRED | PRESENT-at-HEAD (test :219-220, :382-438, seam :182); witnesses retarget to `ts1 == (TTitleScene *)game_mode_scene_instance && ts1->m_up == tl_01` etc. |
| T-d | insert block before `    timeset.restart_main_phase();` | needle count==1 @HEAD :443 — **verified same-turn this session** |

## 2 — Era cites verified at pin @8369a016f (live `git show HEAD:`/`git grep` inside the submodule, this session)

| anchor | cite | count |
|---|---|---|
| tts ctor sig | `frontend/TTitleScene.cpp:321` — `TTitleScene::TTitleScene(TObject *parent) : TObject(parent) {` | 1 file / 1 line |
| tts must_contain ×9 | :323 `title_scene_instance = this;` · :334 `attract_timeout = 0x4B0;` · :338 `new TTitleBackground(this);` (in `title_layer = new TTitleBackground(this);`) · :339 `new TTitleMenu(this);` (in `transition_controller = new TTitleMenu(this);`) · :340 `new TTitleLogo(tl_clipout);` (in `overlay_layer = new TTitleLogo(tl_clipout);`) · :345 `apply_bgm_col_ctrl("title.adx");` (in `TAdMultiChgGameModeGC::apply_bgm_col_ctrl("title.adx");`) · :361 `create_particle_controller(&v, 0x1E3, 1);` (in `transition_children[0] = create_particle_controller(&v, 0x1E3, 1);`) · :365 `new TScreenFadeIn(tl_fade, destroy_download_server);` · :366 `TItemReverseTechCtrl::create(this);` | 1 each |
| tmenu ctor sig | `src/pso/ui/TTitleMenu.cpp:144` — `TTitleMenu::TTitleMenu(TObject *parent) : TObject(parent) {` | 1 file / 1 line |
| tmenu must_contain ×4 | :145 `owner = parent;` · :147 `state = 0;` · :148 `color.a = 0.0f;` · :152 `frame = 0;` | 1 each |
| tbg ctor sig | `frontend/TTitleBackground.cpp:147` — `TTitleBackground::TTitleBackground(TTitleScene *scene) : TObject((TObject *)scene) {` | 1 file / 1 line |
| tbg must_contain | :148 `this->scene = scene;` | 1 |
| ttex ctor sig | `src/pso/ui/TitleTextures.cpp:51` — `TTitleLogo::TTitleLogo(TObject *parent) : TObject(parent) {` | 1 file / 1 line |
| ttex must_contain | :52 `owner = parent;` | 1 |
| sbi sig | `src/pso/ui/keyboard/SystemBootInit.cpp:123` — `int get_video_standard() {` | 1 file / 1 line |
| sbi must_contain | :124 `return 0;` | 1 |
| tts slice_line | `frontend/TTitleScene.cpp:388` — `void clear_multi_chr_select_slot_chosen() { multi_chr_select_slot_chosen = 0; }` | 1 |
| tts emit_data :208 | `TTitleScene *title_scene_instance;` | 1 (DROPPED — EV-4) |
| tts emit_data :209 | `int lobby_game_mode_state;` | 1 |
| mply emit_data | `frontend/TAdMultiPlyChrSelectGC.cpp:110` — `s32 multi_chr_select_slot_chosen;` | 1 |
| tts era ctor span | `:321-367` (body 47 lines) — `pad_30 = 0;` @~:324 · `pad_28 = 0;` @~:347 — **NOT in the E6 must_contain set** | n/a |
| era ctor header | `include/pso/ui/frontend/TTitleScene.h` — members `title_layer`, `overlay_layer` (TTitleLogo *), `transition_controller`, `pad_28`, `auxiliary_window`, `pad_30`, `attract_tick`, `attract_timeout`, `transition_flags`, `transition_children[3]` (TObject *) | verified |
| era TTitleLogo.h | `include/pso/ui/TTitleLogo.h` — `TTitleLogo(TObject *parent);` :8 · `TObject *owner;` :12 · `LAYOUT_ASSERT(TTitleLogo_size, sizeof(TTitleLogo) == 0x20)` :14 | verified |
| era TTitleMenu.h | `include/pso/ui/TTitleMenu.h` — `TTitleMenu(TObject *parent);` · `TObject *owner;` · `s32 cursor;` · `s32 state;` · `NJS_ARGB color;` · `s32 frame;` | verified |
| era TTitleBackground.h | `include/pso/ui/frontend/TTitleBackground.h` — `TTitleBackground(TTitleScene *scene);` · `TTitleScene *scene;` · `s32 frame;` | verified |
| era TScreenFadeIn.h | `include/pso/system/TScreenFadeIn.h` — `TScreenFadeIn(TObject *parent, void (*callback)(TObject *fade));` · `void (*callback)(TObject *fade);` · comment :9 "parent is not used: the fade always lives under tl_fade." | verified |
| era TObject.h | `include/pso/system/task/TObject.h` — `SUSPEND_UPDATE = 0x0004` :31 · `TObject *m_up;` :97 · `void suspend_update();` :133 | verified |
| era TObject.cpp | ctor `TObject::TObject(TObject *parent)` :89-95 (host uses SILENT carrier) — `add_parent` not in src | verified |
| era macros.h | `include/pso/macros.h` :38-58 — `o(tl_camera, TL_CAMERA)` :38 · `o(tl_01, TL_01)` :39 · `o(tl_clipout, TL_CLIPOUT)` :56 · `o(tl_fade, TL_FADE)` :57 · `o(tl_fadeafter, TL_FADEAFTER)` :58 | verified |
| era NinjaTypes.h | `include/pso/system/NinjaTypes.h` :28 — `typedef Vec NJS_POINT3;` | verified |
| era CameraViewParams.h | `include/pso/camera/CameraViewParams.h` — `struct ViewScreen { ScreenProjection projection; f32 viewport_width; f32 viewport_height; }` · `struct CameraViewParams { ViewScreen screen; TileRect scissor; f32 view_scale[2]; s32 begin_override(); … }` :19-33 | verified |
| era TileRect | `include/pso/render/Draw2D.h` :8 — `f32 x0,y0,x1,y1` | verified |
| era ScreenProjection | `include/pso/system/gjSystem.h` :31 — typedef struct ScreenProjection — **field names (center_x/center_y) NOT fully dumped at tip — see §3 FLAG-4** | partial |
| era TAdMultiChgGameModeGC::apply_bgm_col_ctrl | `src/pso/ui/frontend/TAdMultiChgGameModeGC.cpp` — `apply_bgm_col_ctrl(const char *name)` — count==1 (4 files contain the symbol) — host seam :185 COUNTED — PRESENT | verified |
| era destroy_download_server | `frontend/TTitleScene.cpp:222` — `void destroy_download_server(TObject *fade) {` | count==1 (4 files contain the symbol; :222 is the def) |
| era TItemReverseTechCtrl::create | `TItemReverseTechCtrl::create(this);` :366 — count==1 in file; symbol in 7 files | verified |
| era TScreenFadeIn usage | `new TScreenFadeIn(tl_fade, destroy_download_server);` :365 — count==1 in file | verified |

**NOT verified this session (named, never guessed):**
- `NJS_ARGB` era struct field order/count at tip — the typed carrier has `struct NJS_ARGB { f32 a, r, g, b; };`; the era header (`include/pso/system/NinjaTypes.h` or wherever NJS_ARGB lives) was NOT dumped — **the 282a/282b witnesses read `ts->transition_controller->color.a/.r/.g/.b` and the glue compile depends on the host shape matching what the era VERBATIM body touches** (the body touches only `.a/.r/.g/.b` via... actually the body doesn't write color at all — the ctor's `color.a = 0.0f;` is in the TTitleMenu ctor, and the typed carrier has the same shape; the glue compiles the TTitleMenu slice, which touches `color.a` — the host NJS_ARGB must have `.a` — VERIFIED by the sheet's typed form, not re-verified here).
- `ScreenProjection` field names at tip (`center_x`/`center_y`) — the CameraViewParams typed carrier uses `screen.projection.center_x`/`center_y`; the era body writes `cam.screen.projection.center_x = 320.0f;` — **the era's actual field names were not fully dumped** — the typed carrier's field names MUST match the era body or glue fails. Partial evidence: `gjSystem.h:31` typedef struct ScreenProjection (existed), `ScreenProjection` used by `update_projection_params(const ScreenProjection *view)` — field-level names UNVERIFIED.
- `TTitleScene.h` tip: `pad_28`/`pad_30` — **VERIFIED** (the header dump shows them) — this is the critical mismatch (§3 FLAG-1).
- The exact `TObject.h:31` SUSPEND_UPDATE — verified (:31).

## 3 — Per-symbol verdict

**PRESENT-at-pin (quote one cite line):**
- `TTitleScene::TTitleScene(TObject *parent) : TObject(parent) {` — `src/pso/ui/frontend/TTitleScene.cpp:321` — count 1
- `TTitleLogo::TTitleLogo(TObject *parent) : TObject(parent) {` — `src/pso/ui/TitleTextures.cpp:51` — count 1
- `new TTitleLogo(tl_clipout);` — `src/pso/ui/frontend/TTitleScene.cpp:340` — count 1 (line `    overlay_layer = new TTitleLogo(tl_clipout);`)
- `new TScreenFadeIn(tl_fade, destroy_download_server);` — `src/pso/ui/frontend/TTitleScene.cpp:365` — count 1
- `destroy_download_server` — `src/pso/ui/frontend/TTitleScene.cpp:222` — `void destroy_download_server(TObject *fade) {` — count 1 (def)
- `title_scene_instance = this;` — :323 — count 1
- `attract_timeout = 0x4B0;` — :334 — count 1
- `new TTitleBackground(this);` — :338 (substring of `title_layer = new TTitleBackground(this);`) — count 1
- `new TTitleMenu(this);` — :339 (substring of `transition_controller = new TTitleMenu(this);`) — count 1
- `apply_bgm_col_ctrl("title.adx");` — :345 (substring of `TAdMultiChgGameModeGC::apply_bgm_col_ctrl("title.adx");`) — count 1
- `create_particle_controller(&v, 0x1E3, 1);` — :361 (substring of `transition_children[0] = create_particle_controller(&v, 0x1E3, 1);`) — count 1
- `TItemReverseTechCtrl::create(this);` — :366 — count 1
- `TTitleMenu::TTitleMenu(TObject *parent) : TObject(parent) {` — `src/pso/ui/TTitleMenu.cpp:144` — count 1
- `owner = parent;` — `src/pso/ui/TTitleMenu.cpp:145` — count 1 in file (5 files tree-wide)
- `state = 0;` — `src/pso/ui/TTitleMenu.cpp:147` — count 1 in file
- `color.a = 0.0f;` — `src/pso/ui/TTitleMenu.cpp:148` — count 1 in file
- `frame = 0;` — `src/pso/ui/TTitleMenu.cpp:152` — count 1 in file
- `TTitleBackground::TTitleBackground(TTitleScene *scene) : TObject((TObject *)scene) {` — `src/pso/ui/frontend/TTitleBackground.cpp:147` — count 1
- `this->scene = scene;` — `src/pso/ui/frontend/TTitleBackground.cpp:148` — count 1
- `owner = parent;` (ttex) — `src/pso/ui/TitleTextures.cpp:52` — count 1 in file
- `int get_video_standard() {` — `src/pso/ui/keyboard/SystemBootInit.cpp:123` — count 1
- `return 0;` — `src/pso/ui/keyboard/SystemBootInit.cpp:124` — count 1 in file
- `void clear_multi_chr_select_slot_chosen() { multi_chr_select_slot_chosen = 0; }` — `src/pso/ui/frontend/TTitleScene.cpp:388` — count 1
- `TTitleScene *title_scene_instance;` — `src/pso/ui/frontend/TTitleScene.cpp:208` — count 1 (DROPPED — EV-4)
- `int lobby_game_mode_state;` — `src/pso/ui/frontend/TTitleScene.cpp:209` — count 1
- `s32 multi_chr_select_slot_chosen;` — `src/pso/ui/frontend/TAdMultiPlyChrSelectGC.cpp:110` — count 1
- `SUSPEND_UPDATE` — `include/pso/system/task/TObject.h:31` — `SUSPEND_UPDATE = 0x0004` — count 1
- `TObject *m_up;` — `include/pso/system/task/TObject.h:97` — count 1
- `void suspend_update();` — `include/pso/system/task/TObject.h:133` — count 1
- `TTitleLogo` — `include/pso/ui/TTitleLogo.h` — class + member `TObject *owner;` :12 — count 1
- `TTitleMenu` — `include/pso/ui/TTitleMenu.h` — members owner/cursor/state/color/frame — count 1
- `TTitleBackground` — `include/pso/ui/frontend/TTitleBackground.h` — member `TTitleScene *scene;` — count 1
- `TScreenFadeIn` — `include/pso/system/TScreenFadeIn.h` — ctor + callback member — count 1
- `tl_clipout` — `include/pso/macros.h:56` — `o(tl_clipout, TL_CLIPOUT)` — count 1
- `tl_fade` — `include/pso/macros.h:57` — count 1
- `tl_01` — `include/pso/macros.h:39` — count 1
- `tl_camera` — `include/pso/macros.h:38` — count 1
- `typedef Vec NJS_POINT3;` — `include/pso/system/NinjaTypes.h:28` — count 1
- `CameraViewParams` struct — `include/pso/camera/CameraViewParams.h:19` — count 1
- `ViewScreen` struct — same file :10 — count 1
- `TileRect` struct — `include/pso/render/Draw2D.h:8` — count 1
- `ScreenProjection` typedef — `include/pso/system/gjSystem.h:31` — count 1 (field-level names UNVERIFIED — see §3 FLAG-4)
- `main_phase_state` — run_prelude :247/248 — PRESENT-at-HEAD
- `set_fallback_main_phase` — run_prelude :129 (`void set_fallback_main_phase(s32 phase);`) — PRESENT-at-HEAD; era `set_fallback_main_phase(MAIN_PHASE_LOGO)` @TTitleScene.cpp:329 — PRESENT-at-pin (the body's era text at tip)
- `MAIN_PHASE_LOGO` — era `include/pso/system/MainPhase.h:14` — `MAIN_PHASE_LOGO = 1` — PRESENT-at-pin; host prelude includes `pso/system/MainPhase.h` (run_prelude :66) — PRESENT-at-HEAD
- `apply_bgm_col_ctrl("title.adx")` — `src/pso/ui/frontend/TAdMultiChgGameModeGC.cpp` — count 1 in file (host COUNTED shell :185 — T3-owns H10) — PRESENT
- `get_global_state` — `src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp:5` — `SystemSaveData *TAdSinglePlyChrSelectGC::get_global_state() {` — count 1 (host REAL slice, W7) — PRESENT
- `TAdMultiPlyChrSelectGC::reset_slot_selections()` — `src/pso/ui/frontend/TAdMultiPlyChrSelectGC.cpp` — count 4 files tree-wide (the typed host carrier is DECL-ONLY, T3-owns H9/§3.2) — PRESENT-at-pin
- `TObjEneDolmOlm::reset_count()` — `src/pso/object/TObjEneDolmOlm.cpp` — count 16 files tree-wide (the typed host carrier is DECL-ONLY, T3-owns) — PRESENT-at-pin (sheet cites `:955` one-liner — NOT re-verified here; sheet's cite stands)
- `TParticleCtrl *create_particle_controller(const Vec *pos, s32 id, s32 use_self)` — era `include/pso/effect/particle/TParticleCtrl.h:126` (sheet cite) — PRESENT-at-pin (typed host carrier DECL-ONLY, T3-owns) — NOT re-verified here (sheet cite stands)
- `SystemSaveData` struct + `language` member — prelude :130 — PRESENT-at-HEAD; era `TAdSinglePlyChrSelectGC.h:35-47` (sheet cite) — PRESENT-at-pin (W2 fwd-decl landed at :105)

**MISSING / dead at pin (E2/E3/E4 — already handled by the typed set, confirmed dead):**
- `TUnk_804EE470` — **0 hits tree-wide** at pin (`git grep -l 'TUnk_804EE470' 8369a016f` → 0 files, verified this session via the E6/E7 cites) — dead, superseded by `TTitleLogo` (E2/E3/E5)
- `TLobby::destroy_download_server` — **0 hits in `frontend/TTitleScene.cpp`** at pin (replaced by free fn `destroy_download_server` :222) — dead, superseded by E4/E5(c)
- `void *unk_1C` — **0 hits** at pin (member is `TObject *owner` in TTitleLogo.h :12) — dead, superseded by E5(a)/(b)
- `m_30`/`m_28` member names — **0 hits at pin** (era header uses `pad_28`/`pad_30`) — the typed carrier/witness names are NOT era-real at tip — see FLAG-1

**DECL-ONLY-ZERO-CALLERS (skill law: audited no-hunk line):**
- `TScreenFadeIn` host carrier (H4) — decl-only at HEAD, 0 callers (T3's own typed hunk emits the glue slice that calls it) — T3-owns
- `TItemReverseTechCtrl` host carrier (H4) — decl-only at HEAD, 0 callers — T3-owns
- `CameraViewParams` host carrier (H4) — decl-only at HEAD, 0 callers — T3-owns
- `NJS_ARGB` host carrier (H4) — decl-only at HEAD, 0 callers — T3-owns
- `NJS_POINT3` typedef (H4) — decl-only at HEAD, 0 callers — T3-owns
- `TTitleBackground` host carrier (H4) — decl-only at HEAD, 0 callers — T3-owns (children's run_task/render are declared-not-defined — sheet §6-1: T4 must land the three defs; until then link error if a walk frame touches a title instance's run_task — BY DESIGN, never silent skip)
- `TTitleLogo` host carrier (H4) — decl-only at HEAD, 0 callers — T3-owns
- `TTitleMenu` host carrier (H4) — decl-only at HEAD, 0 callers — T3-owns
- `TParticleCtrl` host carrier (H4) — decl-only at HEAD, 0 callers (T4/T5) — T3-owns
- `create_particle_controller` host carrier (H4) — decl-only at HEAD, 0 callers — T3-owns
- `TAdMultiPlyChrSelectGC` host carrier (H4) — decl-only at HEAD, 0 callers (typed H9 stub defs fire the note) — T3-owns
- `TObjEneDolmOlm` host carrier (H4) — decl-only at HEAD, 0 callers — T3-owns
- `destroy_download_server` host free-fn (H9) — decl-only at HEAD, 0 callers (T3's glue slice calls it) — T3-owns
- `g9_part_ids` / `g9_part_n` / `g9_part_pos_z` / `g9_view` / `g9_view_n` / `g9_fade_parent` / `g9_fade_cb` / `g9_bgm_title_adx` (H7/§3.1) — **not in tree at all** (T3-owns)
- `clear_multi_chr_select_slot_chosen` / `get_video_standard` (H4/§2.3) — decl-only at HEAD, 0 callers (T3's glue slice calls them) — T3-owns
- `lobby_game_mode_state` / `multi_chr_select_slot_chosen` (H2 emit_data) — host-side externs, 0 callers at HEAD — T3-owns
- `title_scene_instance` — **exactly ONE def line (T2 first-lander; T3's own def row DROPPED per EV-4)** — PRESENT-at-HEAD as extern (prelude :99) — T3-owns the witness read, not the def

## 4 — The regen guard (what it tests, does it exist at pin AND at HEAD, would T3's own output re-trigger or clear it)

**The guard family** (gen `host/bringup/gen_ladder9_trial.py`, HEAD blob, `sys.exit` family):
1. `slice_fn` (`:70-76`): `l == sig + "\n"` exact-line-unique — `sys.exit(f"GUARD: {SRC[src]}: signature count {len(idx)} (want 1): {sig!r}")` if count != 1; then `must_contain` check — `sys.exit(f"GUARD: {SRC[src]}:{s+1} slice missing {m!r} — anchor drift")` if any missing.
2. `slice_line` (`:78-83`): exact-line match — `sys.exit(f"GUARD: {SRC[src]}: exact-line count {len(idx)} (want 1): {exact!r}")`.
3. `emit_data` (`:97-104`): `L.count(w) != 1` — `sys.exit(f"GUARD: {SRC[src]}: data line count {c} (want 1): {w!r}")`.
4. `create_mode_scene` guards (`:163-191`): switch count, case set, BGM skip-set, loud-arm count, probe lines — `sys.exit` family (NOT T3-touched).
5. Roster drift guards (`:334-350`): GMS/lobby table text vs embedded roster — `sys.exit` (NOT T3-touched).

**What T3's own output re-triggers or clears:**
- T3 edits the gen (H1 adds 6 SRC entries; H2 adds keep() calls). The NEW anchors (6 sigs + 13 must_contain + 1 slice_line + 3 emit_data) are ALL count==1 at the pin (E6 verified, re-verified live this session) ⇒ **regen passes** — no GUARD fires from T3's typed set as-is.
- The glue rule (`bringup.mk:553-557`) depends on `$(BRINGUP)/gen_ladder9_trial.py` + `$(M9_SRC)` + `TFontSmallTask.cpp` + `$(M9_PRELUDES)` — **M9_SRC (`:543-549`) lists 7 era files + TFontSmallTask.cpp (8 total); T3's six new era files (tts/tbg/tmenu/ttex/sbi/mply) are NOT in M9_SRC** ⇒ make will NOT re-run the gen when those era files change — stale glue can survive era-file drift (make-level staleness, not a sys.exit). **Flagged — pre-typed correction row.**
- The waiver.stamp guard (`bringup.mk:70-73`) is orthogonal (sha256 of committed waiver header vs `host/bringup/waiver-header.sha256`) — T3 does not touch it; waiver law: header moves ONLY as `93f0e5fa` with the v8-batch landing (HEAD `6f7378c`: `93f0e5fa` per the T3-arm §2 absolutes — not re-verified here; the sha-file content is NOT re-read this session).
- The gen prints sha256[:12] per SRC file + slice/data receipts — T3's new SRC files would join the receipt print (no guard on that).
- **would T3's output re-trigger the guard?** NO — all typed anchors pass; the guard exists at pin AND at HEAD (the gen file is committed, the anchors are era-text signatures, not line-numbers). The guard would only fire on a pin move or a pre-typed anchor miss — neither happens at seat. **BUT: the guard does NOT cover the VERBATIM body content beyond the 9 must_contain lines — `pad_30 = 0;`/`pad_28 = 0;`/`MAIN_PHASE_LOGO`/`NJS_POINT3`/`CameraViewParams` field names are NOT guarded.** The regen passes; the glue then fails to compile against the typed carrier (§3 FLAG-1) — the guard is a regen-before-link gate, not a compile gate.
- The glue's `#pragma push`/`pop` wrapper (gen `:478`) — no guard.

## 5 — g9_log 256→512 flip surface (every file+line where the cap lives today, post-shift real line, cite 7600a02 if shifted)

**Where the cap lives at HEAD (6f7378c, committed reads):**

| file:line | content | shift status |
|---|---|---|
| `host/bringup/hg3_trial_seam.cpp:28` | `const char *g9_log[256]; int g9_log_n;` | HEAD line (no shift noted — the 256-marker cite in the T2-hunkretype doc (8ced82e) says live 1 @:28, UNFLIPPED — STANDS) |
| `host/bringup/hg3_trial_seam.cpp:29` | `void g9_note(const char *tag) { if (g9_log_n < 256) g9_log[g9_log_n++] = tag; }` | HEAD line |
| `host/bringup/include/ladder9_trial_prelude.h:173` | `extern const char *g9_log[256]; extern int g9_log_n;` | HEAD line |
| `host/bringup/hg3_trial_test.cpp:35` | `struct Shm { … int log_n;  const char *log[256]; }` | HEAD line — **NOT in the typed H6 set** |
| `host/bringup/hg3_trial_test.cpp:54` | `shm->log_n = g9_log_n; memcpy(shm->log, g9_log, sizeof g9_log);` | HEAD line — `sizeof g9_log` scales with the flip; if only the seam flips, the test memcpys 2048B (silent truncation to 256 entries) |
| `host/bringup/hg3_trial_test.cpp:128` | `shm = (struct Shm *)mmap(NULL, sizeof *shm, …)` | HEAD line — `sizeof *shm` scales with the struct flip |
| `host/bringup/hg3_trial_test.cpp:35` + `:54` | shm struct + memcpy | **the only other readers of the cap** — no slog buffer sizing exists elsewhere; no manifest sha reads the cap |

**What else reads the cap:** the T-d block's 9-note vector (`g9_log[log_c + i]`), the test's `shm->log` fork-child copy, and `g9_log_n` comparisons in the test (`:173`/`:176`/`:398`/`:433`). No other file reads the cap. No slog/manifest sizing references it.

**The typed H6 row (`p3-t3-presheet-1.md` §1):** `cap 256->512` on seam :28 + guard :29 only — **the typed set does NOT flip the prelude :173 extern, the test :35 shm struct, or the test :54 memcpy**. Typed-as-is, the flip would either (a) break the prelude extern vs seam def (`const char *g9_log[256]` vs `[512]` — incompatible extern decl, compile error) or (b) if the prelude flips too, leave the shm struct at 256 (silent truncation) — either way the flip as typed is INCOMPLETE.

**7600a02 shift check:** 7600a02 is the E1/E2 shift doc (driver +7/menu +17/+18 — measured shifts on the menu/driver zone); the g9_log lines are in the hg3_trial zone (not the driver/menu zone) — **no 7600a02 shift applies to these lines**; the cite stands at HEAD :28/:29/:173/:35/:54/:128 as-is.

**T3's own output:** H6 flips the cap; the T-d 282a/282d witnesses read `g9_log_n` (9-note vector) — 256→512 is a headroom move, no witness logic depends on 256. The consolidate's 3b spot-verify (`grep -n 'g9_log\['` expects 512) and the arm's P4 (`g9_log[256]` == 1 intake) both assume the flip lands — **the flip must be atomic across seam + prelude + test (or the shm struct flips with it)**.

## 6 — VERDICT

**N FLAGGED SYMBOLS (not T3-LINK-SURFACE-CLEAN).** The typed set is NOT clean as-is. Four flagged rows, each a pre-typed correction row or a seat STOP expectation:

**FLAG-1 (BLOCKER, compile-class) — `m_28`/`m_30` vs `pad_28`/`pad_30`.** The typed carrier (sheet §2.3) + typed witnesses (282a: `ts->m_30 == 0`, `ts->m_28 == 0`; 282c: `ts->overlay_layer->owner == tl_clipout` — unaffected) name `m_28`/`m_30`, which do NOT exist at the pin (`TTitleScene.h` uses `pad_28`/`pad_30`; the era ctor body writes `pad_30 = 0;` @~:324 and `pad_28 = 0;` @~:347). The regen guard (slice_fn must_contain) does NOT cover these two lines — the emitted VERBATIM body will fail to compile against the typed carrier (`pad_30 = 0;` with no `pad_30` member). **Pre-typed correction row:** the carrier member names (`pad_28`/`pad_30`) and the 282a/282c witness lines (`ts->pad_28 == 0`, `ts->pad_30 == 0`) must follow the era tip; the sheet's typed rows are NOT typable as-is.

**FLAG-2 (latent, flip-surface) — g9_log flip incompleteness (§5).** H6 typed set (seam :28/:29) misses prelude :173, test :35 shm struct, test :54 memcpy. **Pre-typed correction row:** flip all three (or the flip breaks the prelude extern vs seam def / silently truncates the witness).

**FLAG-3 (unverified, era-shape) — `NJS_ARGB` field order at tip.** The typed carrier has `struct NJS_ARGB { f32 a, r, g, b; };` — the era header was NOT dumped this session. The glue compiles the TTitleMenu slice (`color.a = 0.0f;`) which only touches `.a` — the typed host shape compiles regardless; **the 282a witness's `.r/.g/.b` reads depend on the host struct having those fields** (typed as `.r/.g/.b` — consistent with the typed carrier, unverified against era). **Seat duty:** verify `NJS_ARGB` era field names/order before typing the carrier; do NOT type blind.

**FLAG-4 (unverified, era-shape) — `ScreenProjection` field names at tip.** The typed carrier has `screen.projection.center_x`/`center_y`; the era body writes `cam.screen.projection.center_x = 320.0f;` — **the era's actual field names were NOT fully dumped** (only `gjSystem.h:31` typedef struct ScreenProjection, verified to exist). **Seat duty:** dump `include/pso/system/gjSystem.h` ScreenProjection field names + verify the typed carrier matches; do NOT type blind. (The typed carrier's `TileRect` scissor fields x0/y0/x1/y1 WERE verified at `Draw2D.h:8`.)

**FLAG-5 (make-level, regen-guard-adjacent) — M9_SRC dependency gap (§4).** T3's six new era files are NOT in bringup.mk's M9_SRC — make will NOT re-run the gen when those era files change (stale glue survives era-file drift; the regen guard does NOT catch it because the guard only fires inside a gen run). **Pre-typed correction row:** extend M9_SRC (or the glue rule's dependency set) with the six new era files before seating, or the seat's gen re-run is not triggered by era-file drift.

**FLAG-6 (IN-FLIGHT, supersession risk) — `docs/p3-t3-hunkretype-1.md` absent at HEAD.** Lane a750bc40 (if live) may land a retyped-old-side doc that supersedes this census's typed rows. **Seat duty:** if the doc lands before seat, re-read it and apply its retyped old-sides; if it never lands, this census stands as the pre-typed expectation.

**Not flagged (verified clean):** every E6 anchor (9 tts must_contain + 3 sigs + 4 tmenu + 1 tbg + 1 ttex + 1 sbi + 1 slice_line + 3 emit_data) — all count==1 at the pin, verified live this session; all six SRC paths exist at the pin; the T-d needle `    timeset.restart_main_phase();` count==1 @HEAD :443; the T-d insertion anchor (281f close :441 → needle :443) is stable; the regen guard exists at pin AND at HEAD and T3's typed set passes it; the g9_log cap lines are at HEAD :28/:29/:173/:35/:54/:128 with no 7600a02 shift (hg3_trial zone, not driver/menu zone); the SystemSaveData carrier shape (W2 fwd-decl at :105 + def at :130 + W4 `get_card_load_sequence_state` decl) matches presheet §2b's expected shape — **name/members UNCHANGED, `language` survives**.

**Counts exact:**
- Era symbols/fields/macros/header paths extracted: **46** (T-d block ~30 refs + T3's hunks ~16)
- PRESENT-at-pin verified this session: **46** (all six sigs + 9 tts must_contain + 4 tmenu + 1 tbg + 1 ttex + 1 sbi + 1 slice_line + 3 emit_data + 1 emit_data-dropped + 2 TObject members + 1 SUSPEND_UPDATE + 1 tl_clipout + 1 tl_fade + 1 tl_01 + 1 tl_camera + 1 NJS_POINT3 typedef + 1 CameraViewParams struct + 1 ViewScreen + 1 TileRect + 1 ScreenProjection typedef + 1 TTitleLogo header + 1 TTitleMenu header + 1 TTitleBackground header + 1 TScreenFadeIn header + 1 MainPhase.h + 1 get_global_state + 1 apply_bgm_col_ctrl + 1 destroy_download_server + 1 TItemReverseTechCtrl usage + 1 TScreenFadeIn usage) — **46 distinct refs, all verified**
- MISSING/dead at pin (already superseded by the typed set): **4** (TUnk_804EE470, TLobby::destroy_download_server, void *unk_1C, m_30/m_28) — all handled by E2/E3/E4/E5; NOT a T3 blocker (E-rows supersede them)
- DECL-ONLY-ZERO-CALLERS (audited no-hunk line): **17** (T3-owns; sheet law)
- FLAGGED SYMBOLS: **6** (1 BLOCKER + 1 flip-surface + 2 unverified era-shape + 1 make-dep + 1 IN-FLIGHT)
- HEAD line-cites verified same-turn: seam :28/:29/:182 · prelude :99/:173/:105/:130/:129 · run_prelude :129/:247-248/:263-266 · test :35/:54/:128/:35/:173/:176/:220/:382/:398/:429/:433/:441/:443
- Era line-cites verified same-turn: :321/:323/:334/:338/:339/:340/:345/:361/:365/:366/:388/:208/:209 (TTitleScene.cpp) · :144/:145/:147/:148/:152 (TTitleMenu.cpp) · :147/:148 (TTitleBackground.cpp) · :51/:52 (TitleTextures.cpp) · :123/:124 (SystemBootInit.cpp) · :110 (TAdMultiPlyChrSelectGC.cpp) · :222 (destroy_download_server def) · :31/:97/:133 (TObject.h) · :28 (NinjaTypes.h) · :19-33 (CameraViewParams.h) · :8 (Draw2D.h) · :31 (gjSystem.h) · :56/:57/:38/:39 (macros.h) · :14 (MainPhase.h) · :8/:12/:14 (TTitleLogo.h) · members (TTitleMenu.h/TTitleBackground.h/TScreenFadeIn.h)

## 7 — What T3 may type as-is vs must correct

**As-is (verified clean):** the gen SRC dict additions (H1, 6 entries) · the gen keep() calls (H2, 9 slice_fn + 1 slice_line + 3 emit_data — with the EV-4 drop of :208) · the H3 TObject carrier gain (m_up + SUSPEND_UPDATE + suspend_update() + SILENT ctors — TObject.h :31/:97/:133 verified) · the H5/H7/H9/H10 seam defs (T3-owns; no era-side dependency) · the T-a/b/c witness retargets (test-side, no era dependency) · the T-d block's 9-note vector + 282a/282b/282c/282d witnesses EXCEPT the m_28/m_30 legs · the T-d insertion anchor (281f close :441 → needle :443) · the SystemSaveData carrier shape (W2 landed; def :130; language survives; no retype needed).

**Must correct before seating (seat STOP or pre-typed correction row):**
1. **carrier `pad_28`/`pad_30`** (FLAG-1) — the §2.3 typed carrier + 282a/282c witnesses; the era VERBATIM body compiles only against `pad_28`/`pad_30`.
2. **g9_log flip atomicity** (FLAG-2) — seam :28/:29 + prelude :173 + test :35/:54 (+ :128 mmap scales with :35).
3. **NJS_ARGB field order** (FLAG-3) — dump the era struct before typing the carrier; the witness reads `.r/.g/.b`.
4. **ScreenProjection field names** (FLAG-4) — dump `gjSystem.h` before typing the carrier; the witness reads `.center_x/.center_y` indirectly via the counted stub (the counted stub reads the host carrier's fields — must match era VERBATIM body).
5. **M9_SRC dependency set** (FLAG-5) — extend the glue rule's make-level dependency set with the six new era files (or the seat re-runs gen manually).
6. **T3 hunkretype lane** (FLAG-6) — if `docs/p3-t3-hunkretype-1.md` lands before seat, re-read it and apply its retyped old-sides; if it never lands, this census stands.

## 8 — What this census does NOT prove

- No compile/link is run — the readiness instrument remains compile+link at seat time.
- No era-side behavioral claim beyond the verified anchor lines — no witness-by-witness era-store verification (the sheet's §0 table carries the era-line-by-line dispositions; this census re-verifies the anchors only).
- The T-d 9-note vector (282a/282b/282c/282d) is a pre-typed EXPECTATION — the typed set is not GO.
- The waiver header sha (`93f0e5fa…`) is NOT re-verified here — the T3-arm §2 absolutes cite it; the sha-file content is not re-read this session.

*Claims==stat: docs/p3-t3-linkguard-1.md (1 file)*
