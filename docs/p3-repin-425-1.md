# P3-REPIN-425-1 — full-band re-pin pre-author v2: era pin 6b38b53837 → e8000a1d9 (BODY-DRIFT class)

Scope reframe per integrator STOP datum (t_repinrun): the 107f6233c landing is DEAD;
re-pin jumps the FULL band in one batch; blocker class is body drift, not paths.
Method: all tip facts via object-level `git show e8000a1d9:<path>` / `git diff` /
`git grep` (e8000a1d9 fetched into the submodule object store from the local clone,
fetch-only — submodule checkout untouched, detached clean @6b38b53837); zero builds,
zero launches, disc paths never printed. Card t_repin425.

## 0. Band facts (task-context corrections)

- 6b38b53837..e8000a1d9 = **11 commits**, `git diff --name-status -M` = 2957 rows
  (A126 D324 M2178 R329) — vs 424-1 §0's 10/2954 for the 107f6233c band.
- #425 (e8000a1d9, parent = 107f6233c, single commit) = **19 files, +60/−67 — NOT 81**
  (task-context said 81; diff is authoritative; its commit-message bullets are stale/
  stacked, describing #412–#424 work already landed). All 19 are M; **zero D/R in #425**.
- #425 ∩ 44 era inputs = **1** (TNECFontEORFunction.cpp) + config/GPOE8P/psov3/symbols.txt.
- #425 ∩ every repin-batch B5 new home = **∅** (14 paths checked against name-status).

## 1. Era-input guard status at e8000a1d9 (delta on 424-1 §1; unlisted rows carry verbatim)

| input | #425 | status at e8000a1d9 |
|---|---|---|
| TNECFontEORFunction.cpp | M (2 lines) | :407 `void set_gauge_param(s32 gauge_param) {`→`void set_gauge_param(void *gauge) {`; :412 reset_gauge body de-cast (`begin_screen_draw(1); set_gauge_param(p); set_draw_texture_and_color(0, -1)`). 1:1 replaces, zero line shift. All 6 load anchors (:112/:147/:198 + :413/:484/:500 = pin :419/:490/:506 pMoved −6) **byte-identical** to the 107f6233c state (equality loop ×6 SAME). palette[10]+advance[191] arrays byte-identical pin→tip; `quad.x0 += 9.0f;` count 2==2. **4 gen_font_statics present-asserts dead in-band** — §4.5. |
| GinjaModelQueue.cpp / GinjaTextureTable.cpp | – | 424 census UNTOUCHED **holds full band** (name-status empty). Dry-run's "census false" flag lands on the Ginja *header* surface instead: GinjaTextureHeader.h M (GvplChunk :18/GvplPalette :29), GinjaTexture.h M, GinjaTextureAlloc.{h,cpp} A. |
| prs.cpp / prs.h | – | literal count 0, `prs_output_window` 1, **AT_ADDRESS(0x80001800) count == 1** — repin-batch §1 guards hold. |
| MatrixStack.cpp | – | :159 `find_gvrt_texture_chunk(GvrTextureDesc *desc, u32 *out_id, u32 *data)` holds; **C-b drift pattern RECURS at its caller** — §4.1. |
| 4 ERA slice files | – | byte-identical to 107f6233c — §2, §4.7. |
| symbols.txt | M (4 rows) | §6 relabels. |

## 2. input_slices.sha256 ERA rows — FINAL (recomputed `git show e8000a1d9:<path> | shasum -a 256`)

All 4 ERA files untouched by #425 → repin-batch §2 NEW lines valid verbatim; only the
header comment names e8000a1d9:
```
# P3-REPIN input slice manifest — tip e8000a1d9 (era shas + slice shas)
ERA fcca3ab27c90e061e39e86129981fb2d6309d75ed8f91ec23f879940606bfdd7  src/pso/system/ControllerInput.cpp
ERA 66b2376c2a829ab7351967873c25e35c21b76d61ce662181738e4708fa241e1c  src/pso/render/ChunkMaterialState.cpp
ERA 476201d020b388f7b47f3468646784d7e6d1c058419c83cd16f9f3f423c81d69  src/pso/ui/keyboard/KeyboardKeyState.cpp
ERA 2821c8581cdf994eaee078b7290f0bb9145e3583eb6190c00f9af68c72ff73a0  src/pso/object/base/TObjChara.cpp
```
`build/input/gen/input_slices.sha256` stays untracked generator output.

## 3. Waiver-corpus sensitivity (C-e raw method, both numbers honest)

- Full band 6b38b53837→e8000a1d9: sorted site-text diff = **245** `<`/`>` lines;
  unique-name set diff = **222** lines. (C-e reported 244/222 at 107f6233c; sorted-diff
  is non-additive — 107→425 leg = 0, yet full band = 245 not 244.)
- #425 leg: site-text **0**, name-set **0**, per-file count diff **0**. #425 edits three
  headers that *contain* LAYOUT_ASSERT sites (TAdEnterBaseGC.h ×1, HelpItemStatCompareRow.h
  ×1, TWindowSubStatusDisp.h ×6) — the macro lines themselves are byte-stable.
- d4382fcd waiver header still moves band-wide → seat B4 (gen_waivers on-disk tip
  worktree + sha re-pin + parse gate) unchanged from repin-batch §4.

## 4. SLICE BODY RE-BASING (primary) — old→new pairs, all read from `git show` both pins

### 4.1 gen_ladder6_slices.py — 37 manifest slices: 28 EXACT · 3 BODY-DRIFT · 6 SIG-RETYPE; EDITS 16 rules: 6 old-lines dead
Sig retypes (generator anchor string → tip def line):
- `copy_texture_data_and_flush(void *buf, saddr src, u32 size)` → `void copy_texture_data_and_flush(void *buf, const void *src, u32 size) {` @TextureState.cpp:49; body `move_data(buf, (const void *)src, size);` → `move_data(buf, src, size);`
- `copy_texture_pixel_range(GinjaTextureHeader *header, s32 src, …)` → `(…, const void *src, s32 offsetRaw, s32 lengthRaw)` @:54; `copy_texture_pixels(…, s32 src)` → `(…, const void *src)` @:79; `reload_texture_slot_pixels(s32 slot, s32 src)` → `(s32 slot, const void *src)` @:165
- `init_texture_from_gvr_desc(InitTextureFromGvrDescA *, InitTextureFromGvrDescB *)` → `s32 init_texture_from_gvr_desc(GinjaTextureState *texture, GvrTextureDesc *desc) {` @MatrixStack.cpp:191; body :192 `init_texture_header_and_alloc(texture->p + 4, desc->b, desc->c, desc->a)` → `init_texture_header_and_alloc(&texture->surface->header, desc->width, desc->height, desc->format)` — **LB-7 widening edit retires** (A/B pun de-anonymized; delete `EDITS["d96a8/init_texture_from_gvr_desc"]`).
- `is_palette_texture_format(u8 format)` → `s32 is_palette_texture_format(s32 format) {` @TextureNameExtension.cpp:26
Body drift (class):
- load_texture_from_memory @TextureLoad.cpp: `u32 chunk;`→`const void *chunk;`; `(uaddr)find_gvrt_texture_chunk((TLobby *)&desc,`→`find_gvrt_texture_chunk(&desc,` ×2; `(uaddr)input->data`→`input->data` — cast-removal; **3 dd5e0/load_texture_from_memory EDITS dead**; the h2g/g2+g2h stamps must re-author against the `const void *` surface (seat compile; stop #2).
- psoLoadTexture: `TLobby::debug_print("psoLoadTexture:%s load error.", texlist->textures->filename);`→`file_debug_printf("psoLoadTexture:%s load error.", texlist->textures->filename);`; `TLobby::run_frame();`→`run_frame();` — **plt EDIT rule dead** (old text itself moved).
- load_sin_board_image @TObjSinBoard.cpp: `void *buffer = TQuestVmDownLoadServer::alloc(size);`→`alloc(size);` — qualification-strip; tsb h2g edit line still present.
- Alive EDITS 10/16: gtt/set_texture_name, dd5e0/load_texture_entry switch, da798/set_texlist_texture, d96a8/resolve_texlist_entry ×3, da798/set_texture_num, dd5e0 LB-9 anchor, tsb h2g.
- Dry-run claim "10/15 adapter edits dead" does NOT reproduce: measured **6/16 dead** (both numbers stated).

### 4.2 gen_ladder7_runframe.py
- snd update_sound_request_slots @SoundRequests.cpp pin:340→tip:339 (cast-removal ×3 + name-rename): `uaddr p;`→`TObjPlayer *p;`; `p = (uaddr)get_player_by_client_id((local_client_id));`→`p = get_player_by_client_id(local_client_id);`; `if (p != 0U)`→`if (p != NULL)`; `VecCopy((Vec *)sound_listener_position, (const Vec *)(p + 0x38));`→`VecCopy((Vec *)sound_listener_position, &p->position);`; `lbl_805D6279`→`sound_request_expiry_suspended`.
- lobby slice → `void wait_ready_loop() {` **free @MallocLoadFilePrc.cpp:963** (TU dissolved); its 4 member-call must_contains land bare — LB-2 seam re-back.
- **C-d CLOSED**: `s32 is_ready() {` **free @MallocLoadFilePrc.cpp:1345** (verified; successors of TQuestVmDownLoadServer.cpp:587/1060/1114 call it bare).
- tlogo TLogo::run_frame @:94: `if (TQuestVmDownLoadServer::is_ready() != 0) {`→`if (is_ready() != 0) {`.
- rt render_tick @ScreenSpriteDraw.cpp pin:491→tip:487 (qual-strip ×3 + rename): `TKeyBoardControl::run_tasks();`→`run_tasks();`; `TParticleCtrl::begin_effect_render();`→`begin_effect_render();`; `render_debug_text(lbl_805D3584);`→`render_debug_text(debug_text_render_enabled);`; `TParticleCtrl::end_effect_render();`→`end_effect_render();`.
- sbi TKeyBoardControl::run_tasks (pin :100; tip call @:104): `TObjPlayer::clear_shadow_pass_request();`→`clear_shadow_pass_request();`.
- er slice_line ×2 dead → tip one-liners: `void begin_effect_render() { disable_scene_fog(); apply_scene_fog(); }` @EffectRender.cpp:10; `void end_effect_render() { enable_scene_fog(); apply_scene_fog(); }` @:12.
- sbi request_main_phase: sig alive pin:219→tip:222, body identical (pMoved +3). ctrl/afr/tobj×3/sf×2/gj×2 EXACT; tgs/ru LINE-OK.

### 4.3 gen_ladder8_walk.py — sbi×8 EXACT (pMoved +3); tlogo exit: `TLobby::call_funcs_reverse(logo_load_callback_table, …)`→`call_funcs_reverse(…)`; fst = §4.4 same re-base.

### 4.4 gen_ladder9_trial.py
- fst run_load_callback_table @TFontSmallTask.cpp:263 (loop restructure, body-equivalent): `static_cast<LoadFrameEntry *>(table)->fn` uses → `LoadFrameEntry *entry = static_cast<LoadFrameEntry *>(table);` + `entry->…` walk (8→9 lines).
- mfcg ×3 @TAdMultiChgGameModeGC_Scenes.cpp (qual-strip): `TLobby::reset_keyboard_state();`/`TLobby::invoke_callback();`/`TParticleCtrl::create_quad_sprites();`/`TLobby::call_funcs_reverse(…)` → bare; `if (TAdPlayerLoadGC::get_instance() == 0) {`→`if (get_card_load_sequence_state() == 0) {`; `TQuestVmDownLoadServer::is_ready()`→`is_ready()`.
- plr: generator sig `s32 TAdPlayerLoadGC::get_instance() {` **dead at tip** → `get_card_load_sequence_state` @CardLoadSequenceState.cpp:5 — repin-batch §5.3 "same shape, path-only" is **false**: sig-string rewrite required.
- chs2: `u8 *TAdSinglePlyChrSelectGC::get_global_state() {` dead → `SystemSaveData *TAdSinglePlyChrSelectGC::get_global_state() {` @_GlobalState.cpp:5 (§5.3 retype confirmed at e8000a1d9); must_contain `return (u8 *)system_save_payload;` dead — tip return text = seat read (stop #3).
- times apply_settings pin:885→tip:873: `SystemSaveData *state = (SystemSaveData *)TAdSinglePlyChrSelectGC::get_global_state();`→ de-cast; `TLobby::init_sound_mode();`→`init_sound_mode();`; restart EXACT (:901→:889); trial×3 EXACT; mcc LINE-OK.

### 4.5 gen_font_statics.py — 4 present-assert rewrites (values unchanged; static inline `clear_words` helper @tip:516):
- `clear_words_80145804(*(menu_font_glyph_pixel_buffers + m), 0x2000)` → `clear_words(menu_font_glyph_pixel_buffers[m], 0x2000);` (:540)
- `menu_font_palette = (s16 *)mem_alloc(0x100)` → `menu_font_palette = new s16[128];` (:542)
- `clear_words_80145804((u32 *)menu_font_palette, 0x40)` → `clear_words((u32 *)menu_font_palette, 0x40);` (:543)
- `g = (MenuGlyphEntry *)mem_alloc(0xB40)` → `g = new MenuGlyphEntry[288];` (:552)
GOLDEN_PULSE_NOINST comment cites `TWindowCtrl_80145A28.cpp:5-8` — TU **deleted in-band** (comment-only rot; errata row).

### 4.6 gen_ladder6_logo.py — 6 slices: 5 EXACT (SystemBootInit request_main_phase, gjSystem, gth swap_u32_bytes/load_gvpl_palette/init_and_load_tlut byte-stable despite the TU's M status) + TLogo::run_frame = §4.2 pair.

### 4.7 gen_input_pump.py — **ZERO drift**: CIS/CMS/KBS/MTH(=TObjChara.cpp) all byte-identical pin→tip; every sig + hand-traced guard survives; ~61 SLICE rows re-emit unchanged at regen.

### 4.8 gen_hg2_static_tree.py — inputs untouched by #425 (107-state carries); 81/81 census = seat regen item.

## 5. Recipe-miss fixes (functional; missed by the 107-era spec)

- `include/pso/unk/text_803DAFA8.h` **DELETED, no rename target**. GvplChunk→`include/pso/render/GinjaTextureHeader.h:18`, GvplPalette→:29 (verified). Edit `f7_language.cpp:70` → `#include "pso/render/GinjaTextureHeader.h"`; `bringup.mk:509` dep → same path.
- link.mk era TUs located: `unk/text_803DEE48` → **src/pso/system/DiscDirectory.cpp** (R084; `s32 DVDChangeDir(const char *dir);` :4, call :9); `unk/text_803D9FF0` → **src/pso/system/StringCharTable.cpp** (R088; header R050 → `include/pso/system/StringCharTable.h`). Edits: link.mk:106 foreach, :119-120 object names, :12-13/:79 comments. `include/pso/unk/text_803DEE48.h` deleted (0 DVDChangeDir refs at pin; consumer grep = seat pre-build step).

## 6. Cite-rot (21-anchor list + B5 set) at e8000a1d9

All 424-1 §2c verdicts **carry unchanged** — every non-TNEC anchor file is untouched by
#425; B5's 14 new homes untouched. Deltas:
- symbols.txt: cumulative **16/133 relabeled** (12 @107 + 4 #425; address+size bytes
  identical): 0x801454E0 `set_gauge_param__Fl`→`__FPv`; 0x801D9514
  `get_class_technique_cap`→`__FScs`; 0x8025A2E8 `set_help_text__22HelpItemStatCompareRowFUl`→`FPCc`;
  0x8032AACC `draw_masked_password_field__Fl`→`__FP17WindowDrawContext`. Repo-wide grep: no
  pso-metal cite of the 4 addresses; name cites only in docs/p2-njs-adopt-1.md.
- p2-njs-adopt-1.md errata rows: :450 cites TAdEnterBaseGC.cpp@319 — tip call now
  :304 `draw_masked_password_field(draw_context);` (de-cast); :477 TWindowActionPalette.cpp:158
  and :503 TWindowSubCustomEquip.cpp:273 — `set_help_text((saddr)…)` call sites **gone from
  those files at tip** (moved in-band) — dead cites, seat re-anchor or mark.

## 7. TLobby/dissolved-TU follow-ons

#425 deletions/renames = ∅; no B5 new home touched; repin-batch §5 rows valid at
e8000a1d9 **except** plr (sig rewrite, §4.4). C-d closed (§4.2).

## 8. VERDICT — single-batch re-pin: typed-ready

Every body-drift class here is mechanical (qual-strip / cast-removal / name-rename /
retype / loop-restructure); no seam redesign. **0 additional authoring lanes** — this
doc + repin-batch-1 constitute the pre-author; all §4/§5 edits ship as ONE pre-build
commit; target **≤1 build event** on top of the e8000a1d9 landing (guard batch +
regen + canaries; was 2 under repin-batch §8 — pump/font/9-ladder unknowns collapsed
by §2/§4). Seat-only residuals: B4 gen_waivers re-gen + d4382fcd re-approval, hg2
81/81 census, chs2 tip return-body read, prs_glue option-A link proof.

STOP conditions (any ⇒ HOLD extends @6b38b53837; repin-batch §8 list carries unless superseded):
1. any §4 pair fails to apply verbatim to the tip tree at seat — stop that generator, no hand-edit;
2. ladder6 h2g/g2h stamps can't re-author against the `const void *` chunk surface without behavior change;
3. chs2 tip return body not a bare-`system_save_payload`-shape successor (retype unprovable);
4. gen_waivers at tip waives a DENY_FORMAT_ROOTS/FORMAT-KEEP type or needs an unreviewed TSV verdict;
5. hg2 81/81 / logo 18-name / prs golden canary fails without a cited upstream improvement;
6. prs_glue link collides under option A (no silent shim switch);
7. DiscDirectory/StringCharTable era-TU link trips on deleted text_803DEE48.h consumers;
8. any step needs a submodule checkout other than read-only-at-pin + object reads.
