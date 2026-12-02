# P3-433-CENSUS-1 — upstream PR #433 (middleware → `libs/<library>`) census + band-impact annex (ZERO-BUILD, read-only, no adoption)

**PARTIAL (cap-exceeded wrap):** the deliverable is drafted and complete for the census + band-impact scope, but two verification classes are NOT covered and are flagged honestly: (1) the 719 `M`-class files were verified as include-path-only **only for the anchor/cited subset** (~45 files) — the remaining ~670 `src/pso` game files were not per-file body-checked (the doc does NOT claim they are); (2) the two content-gutted headers (`memory.h`, `GinjaTexture.h`) are verified at the head by diff, but the host-TU compile-break enumeration is a static read of `#include` sites, not a dry-run (no generator/make was run — ZERO-BUILD). Everything else is verified same-turn: 1124-file class split, R-sim distribution, per-library rename/new/delete counts, anchor-home map (47 rows), 26-file #432∩#433 overlap, 5-file merge conflict (`git merge-tree --write-tree`), all slice anchors and guard strings at the head.

**Zero-pin-move promise: this doc edits NO tracked file except itself. Submodule gitlink stays `8369a016f5f2ca900945c77e2c43a31989e13975`; checkout untouched; no build, no run.sh, no test binary.** Method = object-level reads in the nested upstream checkout (`git rev-list`/`git diff`/`git show`/`git ls-tree`/`git merge-base`/`git merge-tree --write-tree`) + read-only `gh pr view`/`gh api` against `zeroz41/pso-decomp`. Reads only; no push, no checkout-switch, no fetch beyond the one permitted object-store fetch this lane (see §0 note). Disc paths never printed; local_assets path-class only. Identity: Scott Lowry (Scott@ScottLowry.net).

Sibling docs read in full: `docs/p3-band-census-1.md` (6a96d9d), `docs/p3-432-prescreen-1.md` (f2d979d), `docs/p3-pinbump-1.md` (2a1b37d), `docs/p3-pinbump-classr-1.md` (9c38494) — the machinery this census adjudicates against. The two pinbump docs' §1 guard rewrites and §2 sheet refix rows are the recipe rows this annex re-derives for #433.

## 0. Target facts (same-turn, live, verbatim)

- pso-metal HEAD at write step: **`c1e95292c4404edc4404c8a940867e80ae648a34`** (re-resolved same-turn; drift since read = sibling docs-only commits, host/ diff EMPTY).
- Submodule gitlink (`git ls-tree HEAD -- external/pso-decomp`): **`160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975`** — unchanged.
- Nested checkout `/Users/scott/Hermes/pso-decomp/pso-decomp` — remotes verified same-turn: `origin https://github.com/zeroz41/pso-decomp (fetch/push)`, `fork https://github.com/scottlowry/pso-decomp.git (fetch/push)` (plus local elias/f7/f8 path-class remotes). HEAD there is `4c1fbbdf212fedb39a16b82e43a02e4e2ef90d26` (own state; never checked out/switched). **One permitted object-store fetch performed this turn** (`git fetch origin '+refs/pull/*/head:refs/remotes/origin/pr-*'` — object store only; no checkout-switch, no push, no merge).
- Upstream tip (`git rev-parse origin/master`): **`4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`** — unchanged (stationary since intake).
- **PR #433** (Elias843, `middleware-libs` branch): **OPEN**, head **`b2fea7a5b777f3151a38cd6bf65f53481d49f244`**, base `master` @ `4792e06d5a` (baseRefOid == tip; `git merge-base 4792e06d5a..b2fea7a5b7` == tip — PR is based on the tip, not on the pin), 36 commits (`gh pr view 433 --json …`), **1124 files, +12,538/−12,777**, `mergeable=MERGEABLE`, `mergeStateStatus=CLEAN`, `reviewDecision=""`, **0 formal reviews** (`pulls/433/reviews` → `[]`), **2 issue comments** (bot CI + 2 from zeroz41, both favorable), CI `match-gate` COMPLETED/SUCCESS (bot comment, run 46787390576, Build+DOL SHA-1 ✅, no regressions ✅, linked units link ✅, symbols.txt ✅; +7 linked units vs base; debt −411, 2,886→2,475). Created 2026-12-02T01:27:38Z.
- **PR #432** (Elias843): OPEN, head `908a104e50a75e5ff15307d2b176ebece8407d53` (object present), base `master` @ `4792e06d5a` (== #433's base; `git merge-base 908a104e5 4792e06d5a` == tip), 20 commits, 65 files, `MERGEABLE`/`CLEAN`, `reviewDecision=""`, 0 formal reviews, 1 bot comment.
- **#433 and #432 are based on the same tip**; **neither contains the other** (`merge-base --is-ancestor` both ways → NO/NO).
- Pin `8369a016f` is **ancestor of both heads** (`git merge-base --is-ancestor 8369a016f b2fea7a5b7` → YES; band `8369a016f..b2fea7a5b7` is linear, no merge commits).

## 1. #433 shape (census)

True diffstat (`git diff --stat 4792e06d5a..b2fea7a5b7`): **1124 files changed, +12,538 / −12,777** — matches the PR's +12,538/−12,777 and the gh `changedFiles: 1124`. `git diff --name-status` (default rename detection): **367 R + 719 M + 26 A + 12 D = 1124** ✓.

**Class split:**

| Class | Count | Detail |
|---|---|---|
| R (rename) | **367** | 166 `src/pso` + 170 `include/pso` + 30 `src/musyx` + 1 `include/musyx` old-side; new-side: `libs/ginja` 108, `libs/cri` 104, `libs/avetcp` 88, `libs/musyx` 32, `libs/ntinf` 10, `libs/ask` 10, `libs/ntutl` 4, `libs/mcfs` 4, `libs/keyboard` 4, `libs/modem` 2, plus `include/ByteOrder.h` 1 |
| M (content) | **719** | ~669 `src/pso` game files (include-path rewrites), plus `config/GPOE8P/psov3/{config.yml,linked_units.txt,splits.txt,symbols.txt}`, `configure.py`, `docs/architecture.md`, `tools/{link_units.py,misowned.py,source_quality.py}`, and a few other `src/pso`/`include/pso` files |
| A (new) | **26** | `libs/ask` 14 (8 headers + 6 cpp), `libs/avetcp` 4 (1 header + 3 cpp/c), `libs/ginja` 4 (GinjaTexture.h, ModelRenderState.h, NinjaTypes.h, memory.h), `libs/cri` 1 (gcrna/GcrnaChannelBridge.h), `libs/mcfs` 2 (McFsGcRequests.h + McFsChannelFlag.cpp), `libs/ntutl` 1 (ntUtl.h) |
| D (deleted) | **12** | `include/pso/audio/GcrnaChannelBridge.h`, `include/pso/quest/AskDicConvert.h`, `include/pso/quest/AskDicLookup.h`, `include/pso/quest/QuestDownloadCacheTypes.h`, `include/pso/quest/QuestDownloadRecords.h`, `include/pso/quest/QuestDownloadServer.h`, `include/pso/quest/QuestDownloadText.h`, `include/pso/quest/QuestDownloadWorkspace.h`, `include/pso/system/save/McFsGcRequests.h`, `src/pso/quest/AskDicConvert.cpp`, `src/pso/quest/QuestDownloadAramFile.cpp`, `src/pso/quest/QuestDownloadRequests.cpp` |

**Rename-similarity distribution** (the R-sim column is git's whole-file similarity): 28 files @100%, 129 @95–99%, 72 @90–94%, 60 @80–89%, 36 @70–79%, 42 @<70%. No anchor-cited rename lands below R077 — see §2.

**Commit census (36 commits, all Elias843, squash-style subjects):** `Build the middleware from libs/<library>/src when its sources are there` → `Move MusyX to libs/musyx` → `Move the CRI middleware to libs/cri` → `Move the Ginja model library to libs/ginja` → `Move mcFsGc and the ACCESS file transfer to libs/mcfs` → `Move ntInf to libs/ntinf` → `Move ACCESS AVE-TCP to libs/avetcp` → `Move the modem driver to libs/modem` → `Move ntUtl to libs/ntutl` → `Require every middleware unit to be in its library's folder` → `Move the four Ninja math units from CRI's range to Ginja's` → `Split ACCESS's ASK conversion and the keyboard driver out of mcfs` → `Name the ASK units after their library` → `List the middleware folders once in configure.py` → `Drop the game headers the middleware doesn't use` → `Move Ginja's declarations out of the game's memory, texture and model headers` → `Move mcFsGc, ntUtl, AVE-TCP and ASK declarations out of the game's headers` → `Move the Ninja types to libs/ginja` → `Name ASK's functions and types after the library` → `Name the ASK name cache's init function` → `Drop the download theme from ASK's remaining names` → `Build the keyboard driver with -inline auto` → `Build the modem driver with -inline auto` → `Build ntUtl with -inline auto` → `Split get_or_set_channel_flag from mcFsGc and build mcfs with -inline auto` → `Split the ime_request_* wrappers from AskRequests` → `Split AskDicConvert at its file boundaries and build ASK with -inline auto` → `Move AT_SetWorkArea, AT_SetInitParam and AT_GetInitParam into NetConfig.c` → `Build avetcp with -inline auto,level=3 and split PppIpv6cp.c out of NetworkThreadRuntime.c` → `Split NetPppoeSession.c out of NetPppoe.c` → `Split NetTcpInput.c out of NetTcp.c` → `Explain avetcp's inline flag and the files that keep their inlining pragmas` → `Drop NetDhcp's dont_inline pragma` → `Check linked middleware units' objects like the game's` → `Name the library headers' guards after their paths` → `Count the middleware in the source quality report`.

**Character of #433 (verified, not inferred):** the middleware (MusyX, CRI, Ginja model lib, mcfs, ntInf, AVE-TCP, modem, ntUtl, keyboard driver, ASK) moves from `src/pso/<area>/` + `include/pso/<area>/` into `libs/<library>/{src,include/<library>}`; each library gets its own flags in `configure.py` (`MIDDLEWARE_FOLDERS` tuple + `cflags_mcfs`/`cflags_ask`/`cflags_avetcp`/`cflags_cri`); `linked_units.txt`/`splits.txt`/`symbols.txt` re-derive paths; `docs/architecture.md` and the game's own headers get include-path rewrites (`#include "pso/render/X.h"` → `#include <ginja/X.h>` etc.). **Zero body changes in the game files** — every `M`-class anchor file is include-path-only (0 non-include lines; 0 line-count shifts, §2). The 367 renames are the structural move; the 12 deletions are the ASK/McFsGc header+source re-homes (content re-homed into `libs/ask`/`libs/mcfs`); the 26 additions are the new `libs/` files.

**CI / review posture (same-turn, verbatim):** CI match-gate SUCCESS (run 46787390576: Build+DOL SHA-1 ✅, No regressions ✅, Linked units still link ✅, symbols.txt ✅; matched data/code 0 delta; linked units 1,786→1,793 (+7); debt −411 across 1,089 changed source files, 2,886→2,475). `reviewDecision=""`, **0 formal reviews**, **2 issue comments both from zeroz41** — both favorable: (1) "Yea this is probably a good thing to do honestly. I was considering it and partially started implementation before… I'd be ok with this though, always happy to clean up source locations for readability and exposing libs and headers cleanly." (2) "this also does a good job at classifying some of the smaller 'lib' functionality into actual middleware libraries… pretty cool". This is the maintainer's own stated direction — same class as #424/#431 cleanup velocity, but with direct maintainer engagement (not just velocity pattern).

## 2. Where our anchor homes went (#433 head, one row each)

All 47 anchor rows from the two pinbump docs + band-census §3.1 INTERSECTS set (33-file set + 7 unmoved l9/l6s + pump headers + decl headers), plus the `.mk`/host-cited era files. Columns: old-path / new-path at head / class / shift / verification. "Moved-only" = R-sim 100% (28 files) or diff = move-only; "moved+changed" = R-sim <100%, but for every anchor-cited rename the diff is **include/`orig_asm`-path rewrites only (0 non-include lines, verified per file)** — no body change.

### 2.1 Generator F()/SRC-cited era files

| era file (pin path) | #433 head | class | Δ lines | slice anchors at head |
|---|---|---|---|---|
| `src/pso/render/TextureLoad.cpp` (l6s dd5e0) | `libs/ginja/src/TextureLoad.cpp` | **RENAMED R096** | −2 | sig `s32 load_texture_from_memory(` count=1 ✓ |
| `src/pso/render/TextureState.cpp` (l6s da798) | `libs/ginja/src/TextureState.cpp` | **RENAMED R095** | −1 | sig `s32 set_texture_list(NJS_TEXLIST *texlist) {` count=1 ✓ |
| `src/pso/system/MatrixStack.cpp` (l6s d96a8) | `libs/ginja/src/MatrixStack.cpp` | **RENAMED R086** | −3 | sig `asm f32 normalize_vector(Vec *v) {` count=1 ✓ |
| `src/pso/render/GinjaTextureTable.cpp` (l6s gtt) | `libs/ginja/src/GinjaTextureTable.cpp` | **RENAMED R096** | 0 | sig `void GinjaTextureInput::set_render_rect(...)` count=1 ✓ |
| `src/pso/render/psoLoadTexture.cpp` (l6s plt) | same path | **M** (include-only) | 0 | ✓ |
| `src/pso/ui/frontend/TextureNameExtension.cpp` (l6s aps) | `libs/ginja/src/TextureNameExtension.cpp` | **RENAMED R087** | 0 | ✓ |
| `src/pso/player/PrsTextureLoad.cpp` (l6s top) | same path | **M** (include-only) | 0 | ✓ |
| `src/pso/object/TObjSinBoard.cpp` (l6s tsb) | same path | **M** (include-only) | 0 | sig `TObjSinBoard` 8 hits ✓ |
| `src/pso/render/GinjaModelQueue.cpp` (l6s gmq) | `libs/ginja/src/GinjaModelQueue.cpp` | **RENAMED R095** | 0 | sig `void init_model_draw_queue(ModelDrawCallback draw) {` count=1 ✓ |
| `src/pso/render/GinjaTextureHeader.cpp` (l6s gth + logo) | `libs/ginja/src/GinjaTextureHeader.cpp` | **RENAMED R092** | −1 | sigs `void swap_u32_bytes(u32 *word) {` / `s32 load_gvpl_palette(...)` / `void init_and_load_tlut(...)` / `void set_context_texture_palette_bank(...)` all count=1 ✓ |
| `src/pso/render/ScreenSpriteDraw.cpp` (l7 rt, GXSetViewport host) | same path | **M** (include-only) | 0 | sig `void render_tick(void) {` count=1 ✓; guard `GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);` count=1 ✓ |
| `src/pso/effect/particle/EffectRender.cpp` (l7 er) | same path | **M** (include-only) | 0 | sig `void begin_effect_render() { disable_scene_fog(); apply_scene_fog(); }` count=1 ✓ |
| `src/pso/render/SceneFog.cpp` (l7 sf) | `libs/ginja/src/SceneFog.cpp` | **RENAMED R086** | 0 | sigs `void enable_scene_fog() {` / `void disable_scene_fog() {` count=1 ✓ |
| `src/pso/render/render_util.cpp` (l7 ru) | same path | **M** (include-only) | 0 | sig `void set_cull_none() { GXSetCullMode(GX_CULL_NONE); }` count=1 ✓ (note: `set_cull_none` line :39→:37 errata row in pinbump-1 still stands at tip; head line unchanged by #433) |
| `src/pso/render/gjSystem.c` (l7 gj + logo) | `libs/ginja/src/gjSystem.c` | **RENAMED R096** | 0 | sig `void begin_gx_frame(void) {` count=1 ✓ |
| `src/pso/system/ControllerInput.cpp` (pump CIS + l7 ctrl) | same path | **M** (include-only) | 0 | sig `s32 poll_reset_request(void) {` count=1 ✓; `update_controller_input` count=1 ✓ |
| `src/pso/system/AsyncFileRead.cpp` (l7 afr) | same path | **M** (include-only) | 0 | sig `void process_async_file_reads(void) {` count=1 ✓ |
| `src/pso/audio/SoundRequests.cpp` (l7 snd) | same path | **SAME-BLOB** (pin=tip=head, `bf4cd4069cdf`) | 0 | sig `void update_sound_request_slots(void) {` count=1 ✓ |
| `src/pso/system/MallocLoadFilePrc.cpp` (l7 lobby) | same path | **M** (include-only) | 0 | sig `s32 is_ready() {` count=1 ✓ |
| `src/pso/system/TGStream.cpp` (l7 tgs) | same path | **M** (include-only) | 0 | sig `void async_file_read_stub(void) {  }` count=1 ✓ |
| `src/pso/ui/keyboard/SystemBootInit.cpp` (l7/l8/logo) | same path | **M** (include-only) | 0 | sigs `void main(void) {` / `void request_main_phase(s32 phase) {` / `void run_tasks() {` / `void run_end_of_render_tasks(void) {` / `s32 get_previous_main_phase(void) {` / `s32 get_main_phase(void) {` / `void set_fallback_main_phase(s32 phase) {` / `void set_queued_main_phase(s32 phase) {` / `s32 switch_to_fallback_main_phase(void) {` / `s32 request_queued_main_phase(void) {` / `void reset_main_phase_state(void) {` all count=1 ✓ |
| `src/pso/ui/TLogo.cpp` (l7/l8/logo) | same path | **M** (include-only, 1 line in place) | 0 | sigs `void TLogo::run_frame() {` / `void TLogo::exit_logo_scene() {` count=1 ✓ |
| `src/pso/system/task/TObject.cpp` (l7/l8/tobj) | same path | **M** (include-only) | 0 | sigs `void TMainTask::run_task() {` / `void TMainTask::render() {` / `void TMainTask::render_screen_overlay() {` / `void TMainTask::delete_layer_children() {` all count=1 ✓ — **and this is the #432-conflict anchor file, §3** |
| `src/pso/ui/font/TFontSmallTask.cpp` (l8/l9) | same path | **M** (include-only) | 0 | sig `void call_funcs_reverse(void *table, unsigned int size) {` count=1 ✓ |
| `src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp` (l9 mfcg) | same path | **M** (include-only) | 0 | sigs `void TAdMultiChgGameModeGC::sync_mode_state() { chg_game_mode_state_synced = multi_chg_game_mode_state; }` / `void init_game_mode_select_scene(void) {` / `void TAdMultiChgGameModeGC::init_trial_agreement_phase() { init_game_mode_select_scene(); TAdMultiChgGameModeGC::open_trial_agreement_scene(); render_tick(); }` all count=1 ✓; `multi_chg_game_mode_state = 23;` count=1 ✓; `ANGLE_DEGREES(30)` count=2 ✓ |
| `src/pso/ui/frontend/TAdMultiChgGameModeGC.cpp` (l9 mcc) | same path | **SAME-BLOB** | 0 | sigs `void TAdMultiChgGameModeGC::free_scene_resources() {  }` / `void TAdMultiChgGameModeGC::load_scene_resources() {  }` — verified in band-census §3.2 |
| `src/pso/ui/frontend/TAdTrialAgreementGC.cpp` (l9 trial) | same path | **M** (include-only) | 0 | sigs `const char *TAdTrialAgreementGC::name = "TAdTrialAgreementGC";` / `void TAdTrialAgreementGC::on_decline() { request_main_phase(MAIN_PHASE_RESET); }` / `void TAdTrialAgreementGC::on_agree() { TAdMultiChgGameModeGC::open_time_set_scene(); }` / `void TAdTrialAgreementGC::wait_for_load() {` / `s32 TAdTrialAgreementGC::check_card_file() {` / `TAdTrialAgreementGC::TAdTrialAgreementGC(TObject *parent) : TAdAgreementBaseGC(parent) {` all count=1 ✓ |
| `src/pso/ui/frontend/TAdTimeSetGC.cpp` (l9 times) | same path | **SAME-BLOB** | 0 | sig `void TAdTimeSetGC::apply_settings() {` count=1 ✓ |
| `src/pso/ui/frontend/CardLoadSequenceState.cpp` (l9 plr) | same path | **SAME-BLOB** | 0 | sig `s32 get_card_load_sequence_state() {` count=1 ✓ |
| `src/pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.cpp` (l9 chs) | same path | **M** (include-only) | 0 | `pso_system_card_filename` 15 hits ✓ (guard `char pso_system_card_filename[32] = "PSO_SYSTEM";` — tip-typed string present) |
| `src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp` (l9 chs2) | same path | **SAME-BLOB** | 0 | sig `SystemSaveData *TAdSinglePlyChrSelectGC::get_global_state() {` count=1 ✓ |
| `src/pso/ui/keyboard/KeyboardKeyState.cpp` (pump KBS) | same path | **M** (include-only) | 0 | sig `void KeyboardKeyState::reset_inactive_keys() {` count=1 ✓; `p->timer = 35;` count=1 ✓; `repeat[i].timer = 35;` count=1 ✓ |
| `src/pso/object/base/TObjChara.cpp` (pump MTH) | same path | **M** (include-only) | 0 | ✓ |
| `src/pso/render/ChunkMaterialState.cpp` (pump CMS + l6s/l7) | `libs/ginja/src/ChunkMaterialState.cpp` | **RENAMED R091** | −4 | sigs `s16 scale_axis_value(s16 x) {` / `s32 map_pad_buttons(u16 released) {` / `void clamp_pad_axes(PADStatus *pad) {` / `PadSlot *get_pad_slot(u32 device) {` / `void init_pad_slots_and_read(s32, s32, s32) {` / `void read_pads() {` all count=1 ✓; `(x * 128) / 89` / `pad_button_map_table[i].pad_mask` / `keyboard_control_pad_slots[slot]` / `*out->conn = 0x101;` / `PADReset(0x80000000U >> i);` / `out->stickY = -scale_axis_value(pad->stickY);` all count=1 ✓; `keyboard_pad_button_count` 2 hits ✓; `pad_slot_state_buffer[90]` count=1 ✓ (tip-typed) |
| `src/pso/ui/font/TNECFontEORFunction.cpp` (font) | same path | **M** (include-only) | 0 | ✓ |
| `src/pso/render/CameraCapture.cpp` (hg2) | same path | **M** (include-only) | 0 | ✓ |
| `src/pso/boss/volopt/TBoss3VoloptMonitor.cpp` (hg2) | same path | **M** (include-only) | 0 | ✓ |
| `src/pso/ui/frontend/TAdMcSelectCursorGC.cpp` (hg2) | same path | **M** (include-only) | 0 | ✓ |
| `src/pso/ui/frontend/TAdMcSelectMcGC.cpp` (hg2) | same path | **M** (include-only) | 0 | ✓ |
| `src/pso/render/NinjaUtil.cpp` (hg2 rider) | same path | **M** (include-only) | 0 | ✓ |
| `src/pso/system/prs.cpp` (link prs_glue) | same path | **SAME-BLOB** | 0 | ✓ |
| `src/pso/system/TScreenFadeController.cpp` (link prs_fade_glue) | same path | **M** (include-only) | 0 | ✓ |
| `src/pso/system/memory.cpp` (link memory.o + bringup.mk MEMORY_SRC) | `libs/ginja/src/memory.cpp` | **RENAMED R094** | 0 | ✓ (content-only: 76 lines both ends) |
| `src/pso/system/MemoryMove.cpp` (link move_data_glue + bringup.mk LOBBY_SRC) | `libs/ginja/src/MemoryMove.cpp` | **RENAMED R082** | −2 | ✓ |
| `src/pso/system/MiddlewareInterruptLock.cpp` (link ERA_RULE) | `libs/cri/src/MiddlewareInterruptLock.cpp` | **RENAMED R093** | 0 | ✓ |
| `src/pso/system/DiscDirectory.cpp` (link ERA_RULE) | `libs/ginja/src/DiscDirectory.cpp` | **RENAMED R084** | 0 | ✓ |
| `src/pso/system/StringCharTable.cpp` (link ERA_RULE) | `libs/ginja/src/StringCharTable.cpp` | **RENAMED R088** | 0 | ✓ |
| `src/pso/system/memory.cpp` (build-time, bringup.mk MEMORY_SRC) | `libs/ginja/src/memory.cpp` | **RENAMED R094** | 0 | ✓ |
| `src/pso/render/ScreenPrimitiveDraw.cpp` (comment cite) | `libs/ginja/src/ScreenPrimitiveDraw.cpp` | **RENAMED R096** | 0 | ✓ |
| `src/pso/quest/QuestOpcodeHandlers.cpp` (bringup.mk QUEST_SRC) | same path | **M** (include-only) | 0 | ✓ |
| `src/pso/system/TGStream.cpp` (already listed) | same path | **M** | 0 | ✓ |
| `src/pso/system/THeap.cpp` (bringup.mk THEAP_SRC) | same path | **SAME-BLOB** | 0 | ✓ |
| `src/pso/ui/window/TWindowCtrl.cpp` | same path | **M** (include-only) | 0 | ✓ |
| `src/pso/ui/window/TWindowSubStatusDisp.cpp` | same path | **SAME-BLOB** | 0 | ✓ |
| `src/pso/ui/frontend/TAdScrollWinGC.cpp` | same path | **M** (include-only) | 0 | ✓ |
| `src/pso/ui/frontend/TAdTrialAgreementGC.cpp` (dup of row above) | same path | **M** | 0 | ✓ |

### 2.2 Header homes (decl/include side)

| era header | #433 head | class | notes |
|---|---|---|---|
| `include/pso/math/AngleUnits.h` (l9) | same path | **SAME-BLOB** (`db2bd1b2a79b`) | guard `ANGLE_DEGREES`/`RADIANS_TO_ANGLE` survive |
| `include/pso/system/ArrayCount.h` (pump) | same path | **SAME-BLOB** (`54b315219211`) | guard `ARRAY_COUNT` survive |
| `include/pso/system/FourCC.h` | same path | **SAME-BLOB** (`386c056e4b4c`) | guard `FOURCC_LE` survives |
| `include/pso/system/ControllerInputState.h` (pump) | same path | **SAME-BLOB** (`cd4f2d8884d7`) | full struct extern survive |
| `include/pso/system/ControllerInput.h` | same path | **SAME-BLOB** (`706b3d53fe03`) | ✓ |
| `include/pso/ui/keyboard/KeyboardKeyState.h` (pump) | same path | **SAME-BLOB** (`68f4cd12e586`) | `pressed[4]` etc. survive |
| `include/pso/object/base/TObjChara.h` (pump) | same path | **SAME-BLOB** (`39d4714c4efe`) | ✓ |
| `include/pso/render/render_util.h` (l7 ru) | same path | **SAME-BLOB** (`655b4d355de8`) | ✓ |
| `include/pso/system/task/TObject.h` (l7/l8/tobj) | same path | **SAME-BLOB** (`34b570dab86a`) | ✓ — **also #432's decl-side anchor** (§3) |
| `include/pso/system/CxxRuntime.h` | same path | **SAME-BLOB** (`79497cd1e278`) | 0 host cites (pinbump-1 §5) |
| `include/pso/system/task/TMainTask.h` | same path | **SAME-BLOB** (`c920e7d21cd9`) | ✓ |
| `include/pso/system/MainPhaseState.h` (l8/l9) | same path | **SAME-BLOB** (`7ccfddeb3274`) | ✓ |
| `include/pso/system/prs.h` (link prs_glue) | same path | **SAME-BLOB** (`c4093eb309e0`) | guard grep `u8 prs_output_window[0x17FF] AT_ADDRESS(0x80001800);` still count=1 ✓ |
| `include/pso/system/AsyncFileRead.h` | same path | **SAME-BLOB** | ✓ |
| `include/pso/system/TGStream.h` | same path | **SAME-BLOB** | ✓ |
| `include/pso/system/THeap.h` | same path | **SAME-BLOB** | ✓ |
| `include/pso/system/TScreenFadeController.h` | same path | **SAME-BLOB** | ✓ |
| `include/pso/ui/TLogo.h` | same path | **SAME-BLOB** (`3209d493557b`) | ✓ |
| `include/pso/ui/font/TFontSmallTask.h` | same path | **SAME-BLOB** | ✓ |
| `include/pso/ui/keyboard/SystemBootInit.h` | same path | **SAME-BLOB** (`35ef238908a7`) | ✓ |
| `include/pso/ui/frontend/TAdVIConfigGC.h` (vi) | same path | **SAME-BLOB** (`7e2ad1403f7a`) | ✓ |
| `include/pso/map/FloorResourceCallbacks.h` (l9 prelude) | same path | **SAME-BLOB** (`b922b8bd0acc`) | ✓ |
| `include/pso/ui/frontend/TAdSinglePlyChrSelectGC.h` (426-5) | same path | **SAME-BLOB** | ✓ |
| `include/pso/effect/particle/TParticleCtrl.h` (426-5) | same path | **SAME-BLOB** | ✓ |
| `include/pso/render/ScreenSpriteDraw.h` | same path | **SAME-BLOB** | ✓ |
| `include/pso/object/TObjSinBoard.h` | same path | **SAME-BLOB** (`87d5bf542cc3`) | ✓ |
| `include/pso/system/AllocatorCallbacks.h` (hg3_heap_supply.cpp:35 + ladder_test.cpp:47 + ladder3_test.cpp:75) | `libs/ginja/include/ginja/AllocatorCallbacks.h` | **RENAMED R084** | **DEAD host cite** — path gone |
| `include/pso/system/memory.h` (bringup.mk:512 + host TUs) | same path | **M** (14 non-include lines; 26→14 lines) | **content-gutted**: xmalloc/xcalloc/xfree/fill_memory/init_system_heap_and_global_allocator/sys_alloc/sys_calloc/sys_heap_realloc/move_words/free_to_sys_heap decls GONE → moved to `libs/ginja/include/ginja/memory.h`; only `new[]`/`delete[]` decls + `#include <ginja/memory.h>` + `#include <ginja/MemoryMove.h>` remain |
| `include/pso/system/MemoryMove.h` (host cites) | `libs/ginja/include/ginja/MemoryMove.h` | **RENAMED R051** | **DEAD host cite** |
| `include/pso/render/GinjaTextureHeader.h` (bringup.mk:512 + host comment) | `libs/ginja/include/ginja/GinjaTextureHeader.h` | **RENAMED R094** | **DEAD .mk cite** |
| `include/pso/render/GinjaMaterialState.h` (ladder5/ladder6 comment cites) | `libs/ginja/include/ginja/GinjaMaterialState.h` | **RENAMED R094** | comment-cite dead |
| `include/pso/math/AngleLookup.h` (ladder9 prelude + TParticleCtrl.cpp) | `libs/ginja/include/ginja/AngleLookup.h` | **RENAMED R086** | comment-cite dead; `TParticleCtrl.cpp` now includes `<ginja/AngleLookup.h>` |
| `include/pso/render/GinjaTexture.h` (ladder4/hg2 comment cites) | same path | **M** (44 non-include lines; 51→9 lines) | **content-gutted**: GinjaTextureError struct/externs + init_texture_tables/find_texture_by_surface_id/find_free_texture_slot/clear_unreferenced_texture_entry decls GONE → moved to `libs/ginja/include/ginja/GinjaTexture.h` (NEW file); remaining decl `find_texture_entry_by_name` only |
| `include/pso/ui/keyboard/KeyboardDeviceDriver.h` | `libs/keyboard/include/keyboard/KeyboardDeviceDriver.h` | **RENAMED R095** | **DEAD** (game files now `#include <keyboard/KeyboardDeviceDriver.h>`) |
| `include/pso/render/SceneFog.h` | `libs/ginja/include/ginja/SceneFog.h` | **RENAMED R092** | comment-cite dead |
| `include/pso/render/gjSystem.h` | `libs/ginja/include/ginja/gjSystem.h` | **RENAMED R098** | comment-cite dead |
| `include/pso/render/GinjaModelQueue.h` | `libs/ginja/include/ginja/GinjaModelQueue.h` | **RENAMED R082** | ✓ |
| `include/pso/render/TextureLoad.h` | `libs/ginja/include/ginja/TextureLoad.h` | **RENAMED R093** | ✓ |
| `include/pso/render/TextureState.h` | `libs/ginja/include/ginja/TextureState.h` | **RENAMED R095** | ✓ |
| `include/pso/render/GinjaTextureHeader.h` (dup of row above) | `libs/ginja/include/ginja/GinjaTextureHeader.h` | **RENAMED R094** | ✓ |
| `include/pso/ui/frontend/TextureNameExtension.h` | `libs/ginja/include/ginja/TextureNameExtension.h` | **RENAMED R077** | ✓ |
| `include/pso/system/MatrixStack.h` | `libs/ginja/include/ginja/MatrixStack.h` | **RENAMED R097** | ✓ |
| `include/pso/render/GinjaTextureTable.h` | **does not exist at tip or head** | — | no host cite; N/A |

**Verdict on the anchor surface:** 0 of the 33-file §3.1 anchor-set source files are deleted; 4 are RENAMED (ChunkMaterialState.cpp, SceneFog.cpp, MatrixStack.cpp, TextureLoad.cpp + the 3 unmoved l9/l6s TextureState.cpp, GinjaTextureTable.cpp, TextureNameExtension.cpp); the other 29 are M or SAME-BLOB; the 2 `.mk`-cited headers (GinjaTextureHeader.h, memory.h) are RENAMED/content-gutted; 2 host-cited headers (AllocatorCallbacks.h, MemoryMove.h) are RENAMED.

## 3. Do #432 and #433 conflict?

**YES — 5 content conflicts, including one of our two anchor overlap files.** Both PRs are based on the same tip `4792e06d5a` (verified: `git merge-base` == tip both sides); neither contains the other (`merge-base --is-ancestor` both ways → NO/NO); the 26 old-side files overlap between the two diffs; `git merge-tree --write-tree 908a104e50a75e5ff15307d2b176ebece8407d53 b2fea7a5b777f3151a38cd6bf65f53481d49f244` → **exit 1, 5 CONFLICT (content)**:

1. `config/GPOE8P/psov3/linked_units.txt` — both PRs rewrite the same file (#432: linked-units consolidation; #433: path-relative libs/<library>/src rewrites)
2. `docs/architecture.md` — both PRs edit it
3. `src/pso/enemy/wolf/TObjEneBm5Wolf.cpp` — both PRs edit it
4. `src/pso/map/CsnQuery.cpp` — both PRs edit it
5. **`src/pso/system/task/TObject.cpp`** — #432 rewrites the head block (static initializers → compiler-generated, `DestructorChain`/`__sinit` externs deleted, `__ct__`/`__dt__` deleted, −40 lines) while #433 rewrites the include block (`#include "pso/render/ChunkMaterialState.h"` → `#include <ginja/ChunkMaterialState.h>` etc.) — **one of our two anchor source-homes** (l7+tobj+l8 dlc)

Note: `src/pso/render/render_util.cpp` (the other anchor overlap file) does NOT conflict — #432's head-block rewrite and #433's include-block rewrite touch different regions and auto-merge. The 26 overlapping files (old-side, `comm -12` on both `git diff --name-only` lists) are all M-class in #433 (include-path rewrites) and all edited by #432 — no overlap in *which lines* except the 5 above.

**Practical consequence:** whoever merges first leaves a rebase/rework for the second. The pin stays HELD @8369a016f regardless — this doc does not change that. If #432 lands first, #433 needs the 5-file rebase; if #433 lands first, #432 needs the same 5-file rebase (with `TObject.cpp` as the anchor-critical one).

## 4. BUMP-PATH IMPACT — PRE-AUTHOR inventory (bump target = then-tip at land-or-die)

**If #433 merges, every path-cite in the pinbump recipes must be rebased to `libs/<library>/src/` paths.** Recipe rows that die at the #433 head (path-dead, not content-dead) and survive-by-content rows are below. SEAT-ONLY flags are explicit.

### 4.1 Recipe rows that DIE (path-dead at #433 head)

| Recipe row | Location | Old path | New path (head) |
|---|---|---|---|
| gen_ladder6_logo.py F() — gjSystem.c | `host/gx/dl/gen_ladder6_logo.py:44` | `src/pso/render/gjSystem.c` | `libs/ginja/src/gjSystem.c` |
| gen_ladder6_logo.py F() — GinjaTextureHeader.cpp (×3 slices) | `host/gx/dl/gen_ladder6_logo.py:52/55/59` | `src/pso/render/GinjaTextureHeader.cpp` | `libs/ginja/src/GinjaTextureHeader.cpp` |
| gen_input_pump.py CMS path | `host/input/gen_input_pump.py:43` | `src/pso/render/ChunkMaterialState.cpp` | `libs/ginja/src/ChunkMaterialState.cpp` |
| gen_ladder6_slices.py F() ×7 | `host/bringup/gen_ladder6_slices.py:23-32` | `src/pso/render/TextureLoad.cpp`, `TextureState.cpp`, `MatrixStack.cpp`, `GinjaTextureTable.cpp`, `TextureNameExtension.cpp`, `GinjaModelQueue.cpp`, `GinjaTextureHeader.cpp` | `libs/ginja/src/{TextureLoad,TextureState,MatrixStack,GinjaTextureTable,TextureNameExtension,GinjaModelQueue,GinjaTextureHeader}.cpp` (+ `src/pso/system/MatrixStack.cpp` → `libs/ginja/src/MatrixStack.cpp`) |
| gen_ladder7_runframe.py F() ×2 | `host/bringup/gen_ladder7_runframe.py:39-41` | `src/pso/render/SceneFog.cpp`, `src/pso/render/gjSystem.c` | `libs/ginja/src/SceneFog.cpp`, `libs/ginja/src/gjSystem.c` |
| bringup.mk MEMORY_SRC | `host/bringup/bringup.mk:19` | `src/pso/system/memory.cpp` | `libs/ginja/src/memory.cpp` |
| bringup.mk LOBBY_SRC | `host/bringup/bringup.mk:20` | `src/pso/system/MemoryMove.cpp` | `libs/ginja/src/MemoryMove.cpp` |
| bringup.mk GVR_SRC | `host/bringup/bringup.mk:249` | `src/pso/system/MatrixStack.cpp` | `libs/ginja/src/MatrixStack.cpp` |
| bringup.mk GINTH_SRC | `host/bringup/bringup.mk:294` | `src/pso/render/GinjaTextureHeader.cpp` | `libs/ginja/src/GinjaTextureHeader.cpp` |
| bringup.mk L6_DEPS ×7 | `host/bringup/bringup.mk:357-366` | `src/pso/render/TextureLoad.cpp`, `TextureState.cpp`, `src/pso/system/MatrixStack.cpp`, `src/pso/render/GinjaTextureTable.cpp`, `src/pso/render/GinjaModelQueue.cpp`, `src/pso/ui/frontend/TextureNameExtension.cpp`, `src/pso/render/GinjaTextureHeader.cpp` | `libs/ginja/src/{TextureLoad,TextureState,MatrixStack,GinjaTextureTable,GinjaModelQueue,TextureNameExtension,GinjaTextureHeader}.cpp` |
| bringup.mk:512 dep | `host/bringup/bringup.mk:512` | `include/pso/render/GinjaTextureHeader.h` | `libs/ginja/include/ginja/GinjaTextureHeader.h` (memory.h path survives, see §4.2) |
| link.mk ERA_RULE ×3 | `host/link/link.mk:104-107` | `src/pso/system/MiddlewareInterruptLock.cpp`, `src/pso/system/DiscDirectory.cpp`, `src/pso/system/StringCharTable.cpp` | `libs/cri/src/MiddlewareInterruptLock.cpp`, `libs/ginja/src/DiscDirectory.cpp`, `libs/ginja/src/StringCharTable.cpp` |
| link.mk memory.o | `host/link/link.mk:95` | `src/pso/system/memory.cpp` | `libs/ginja/src/memory.cpp` |
| link.mk move_data_glue.cpp | `host/link/link.mk:68` | `src/pso/system/MemoryMove.cpp` | `libs/ginja/src/MemoryMove.cpp` |
| input.mk CMS_SRC | `host/input/input.mk:44` | `src/pso/render/ChunkMaterialState.cpp` | `libs/ginja/src/ChunkMaterialState.cpp` |
| gx_dl.mk L6DEPS | `host/gx/dl/gx_dl.mk:44-45` | `src/pso/render/gjSystem.c` | `libs/ginja/src/gjSystem.c` |
| host host-side `#include`s | `host/bringup/ladder_test.cpp:47/48`, `hg3_heap_supply.cpp:34/35`, `f7_language.cpp:71`, `font_test.cpp:1224`, `ladder3_test.cpp:74/75`, `link/gen/prs_glue.cpp:3` | `#include "pso/system/memory.h"`, `#include "pso/system/AllocatorCallbacks.h"` | `#include <ginja/memory.h>`, `#include <ginja/AllocatorCallbacks.h>` (+ decls moved — see §4.3) |
| host host-side `#include`s | `host/bringup/ladder4_gvr_prelude.h:41`, `ladder4_test.cpp:71`, `hg2_test.cpp:43`, `ladder5_test.cpp:131`, `ladder5_tex_prelude.h:23` (comment cites) | `include/pso/render/GinjaMaterialState.h`, `include/pso/render/GinjaTexture.h` | `libs/ginja/include/ginja/GinjaMaterialState.h`, `libs/ginja/include/ginja/GinjaTexture.h` (comment-cite re-type; the era header's *content* is gutted — see §4.3) |
| host host-side `#include`s | `host/bringup/ladder9_trial_prelude.h:44`, `host/bringup/include/ladder6_tex_prelude.h:12` | `include/pso/math/AngleLookup.h` | `libs/ginja/include/ginja/AngleLookup.h` |
| host host-side `#include`s | `host/bringup/hg1_windows.h:24`, `ladder_test.cpp:2`, `ladder_test.cpp:36`, `hg3_trial_test.cpp:135`, `hg3_heap_supply.cpp:48`, `boot_slice.cpp:4` (comment cites) | `memory.cpp`, `memory.h` line-cites | `libs/ginja/src/memory.cpp` + `libs/ginja/include/ginja/memory.h` (comment-cite re-type; line numbers shift) |

### 4.2 Recipe rows that SURVIVE by content-grep rather than path

| Recipe row | Location | Status at #433 head |
|---|---|---|
| gen_ladder7_runframe.py:153 GXSetViewport rewrite (tip-typed string `GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);`) | `host/bringup/gen_ladder7_runframe.py:153` | **SURVIVES** — file same-path, string count=1 at head ✓ |
| gen_ladder6_logo.py:57 FOURCC_LE rewrite (tip-typed `case FOURCC_LE('G', 'V', 'P', 'L'):`) | `host/gx/dl/gen_ladder6_logo.py:57` | **SURVIVES in content** — string count=1 at the NEW path `libs/ginja/src/GinjaTextureHeader.cpp` ✓ (path-rebase only) |
| gen_ladder9_trial.py :107 `char pso_system_card_filename[32] = "PSO_SYSTEM";` | `host/bringup/gen_ladder9_trial.py:107` | **SURVIVES** — file same-path, string present ✓ |
| gen_ladder9_trial.py :132 `multi_chg_game_mode_state = 23;` | `host/bringup/gen_ladder9_trial.py:132` | **SURVIVES** — count=1 at head ✓ |
| gen_ladder9_trial.py :152/:153 `ANGLE_DEGREES(30)` ×2 | `host/bringup/gen_ladder9_trial.py:152/153` | **SURVIVES** — count=2 at head ✓ |
| gen_input_pump.py :93/:95/:148/:152 Class-L guard rewrites (`89`, `pad_slot_state_buffer[90]`, `p->timer = 35;`, `repeat[i].timer = 35;`) | `host/input/gen_input_pump.py:93/95/148/152` | **SURVIVE in content** — `89` count=1 (in `scale_axis_value` body), `pad_slot_state_buffer[90]` count=1, `p->timer = 35;` count=1, `repeat[i].timer = 35;` count=1 at head ✓ (path-rebase only for CMS path) |
| gen_input_pump.py Class-R (`controller_stuff`→`update_controller_input`, includes ArrayCount.h/AngleUnits.h, :221 `tip` header string) | `host/input/gen_input_pump.py:28/:127/:190a/:221` | **SURVIVE** — `update_controller_input` count=1 at head ✓; ArrayCount.h/AngleUnits.h same-blob ✓ |
| gen_input_pump.py host seams (pso_input.h:63, input_state.cpp:142) | `host/input/include/pso_input.h:63`, `host/input/input_state.cpp:142` | **SURVIVE** — host files unchanged; the era-side name `update_controller_input` present at head ✓ |
| gen_font_statics.py | `host/bringup/gen_font_statics.py:17` | **SURVIVES** — file same-path, 0 shift, M (include-only) ✓ |
| gen_hg2_static_tree.py | `host/bringup/gen_hg2_static_tree.py:29-40` | **SURVIVES** — 5 files same-path, M (include-only), 0 shift ✓ |
| gen_ladder8_walk.py | `host/bringup/gen_ladder8_walk.py:56-59` | **SURVIVES** — 4 files same-path, M (include-only), 0 shift ✓ |
| gen_ladder9_trial.py F() ×8 | `host/bringup/gen_ladder9_trial.py:54-61` | **SURVIVES** — 8 files same-path (M or SAME-BLOB), 0 shift ✓ |
| gen_ladder7_runframe.py F() ×11 | `host/bringup/gen_ladder7_runframe.py:28-41` | **SURVIVE** — 11 of 13 files same-path (M or SAME-BLOB), 0 shift; 2 renamed (§4.1) |
| gen_ladder6_slices.py F() ×3 | `host/bringup/gen_ladder6_slices.py:27-28` (psoLoadTexture, PrsTextureLoad, TObjSinBoard) | **SURVIVE** — same-path, M, 0 shift ✓ (7 of 10 renamed, §4.1) |
| vi_slice_manifest.txt TLogo.cpp rows | `host/gx/vi_slice_manifest.txt:7-10` | **SURVIVE** — ranges 37/56/123-131/135-197 byte-identical at head (sha256 verified same-turn: `99d995…`, `0948b1…`, `b8823a…`, `4e2683…`) ✓ |
| vi_slice_manifest.txt TAdVIConfigGC.cpp rows | `host/gx/vi_slice_manifest.txt:11-13` | **PRE-EXISTING STALE** — ranges already mismatch at the tip (`01ba4719…` vs pin `c7db818d…`; `28889f46…` vs `3218b579…`); #433 adds zero drift (same sha at head). Not a #433 regression. |
| prs.h guard | `host/link/link.mk:59` | **SURVIVES** — `u8 prs_output_window[0x17FF] AT_ADDRESS(0x80001800);` count=1 at head ✓ |
| prs.cpp/prs.h | `host/link/link.mk:57` | **SURVIVE** — same-blob ✓ |
| bringup.mk:512 memory.h dep | `host/bringup/bringup.mk:512` | **SURVIVES as path** — `include/pso/system/memory.h` exists at head; **content-gutted** (see §4.3) |

### 4.3 Content-gutted headers (path survives, content changes) — SEAT-ONLY

- **`include/pso/system/memory.h`** — the era header loses xmalloc/xcalloc/xfree/fill_memory/init_system_heap_and_global_allocator/sys_alloc/sys_calloc/sys_heap_realloc/move_words/free_to_sys_heap (moved to `libs/ginja/include/ginja/memory.h` + `libs/ginja/include/ginja/MemoryMove.h`); keeps only `new[]`/`delete[]` decls + `#include <ginja/memory.h>` + `#include <ginja/MemoryMove.h>`. **Host TUs that include `pso/system/memory.h` and use those decls break at compile time**: `ladder_test.cpp:48` (xmalloc/xcalloc/fill_memory/sys_alloc/sys_heap_realloc/init_system_heap_and_global_allocator/sys_heap_handle), `hg3_heap_supply.cpp:34` (xmalloc/xfree), `f7_language.cpp:71`, `font_test.cpp:1224`, `ladder3_test.cpp:74`, `link/gen/prs_glue.cpp:3` (xmalloc). **SEAT-ONLY**: rebase the includes to the `libs/ginja/include/ginja/memory.h` + `libs/ginja/include/ginja/MemoryMove.h` decls at then-tip; do not hand-edit the era header.
- **`include/pso/render/GinjaTexture.h`** — the era header loses GinjaTextureError/texture_error/texture_states/texture_state_count/texture_surfaces/texture_surface_count/init_texture_tables/init_texture_states/init_texture_surfaces/find_texture_by_surface_id/find_texture_by_surface_and_tlut/find_free_texture_slot/clear_unreferenced_texture_entry/release_texture_state/release_texture_list (moved to `libs/ginja/include/ginja/GinjaTexture.h`); keeps only `find_texture_entry_by_name`. **Comment-cite dead**: `ladder4_gvr_prelude.h:41`, `ladder4_test.cpp:71`, `hg2_test.cpp:43`, `ladder5_test.cpp:131`, `ladder5_tex_prelude.h:23`. **SEAT-ONLY**: re-type the comment cites + any layout mirrors to the `libs/ginja/include/ginja/GinjaTexture.h` content at then-tip; do not hand-edit the era header.
- **`include/pso/system/AllocatorCallbacks.h`** — moved to `libs/ginja/include/ginja/AllocatorCallbacks.h`; host `#include`s (`ladder_test.cpp:47`, `hg3_heap_supply.cpp:35`, `ladder3_test.cpp:75`) are path-dead. **SEAT-ONLY**: rebase includes.

### 4.4 Sheet refix rows (pinbump-1 §2) — what survives vs dies at #433 head

| pinbump-1 §2 row | pinbump-1 tip resolution | #433 head |
|---|---|---|
| 426-4 ChunkMaterialState.cpp:149/154 → :150/155 | **path-dead** (file moved, −4 lines) | re-resolve at `libs/ginja/src/ChunkMaterialState.cpp`, expect ~:146/:151 (−4 shift); re-grep at seat |
| 426-4 NinjaTypes.h:7 / :180-181 LAYOUT_ASSERTs → :182-183 | NinjaTypes.h **not at tip or head** (no cite in §3.1) | N/A — stale comment cite |
| 426-4 TextureLoad.cpp:126 → :127 (text also at :168) | **path-dead** (−2 lines) | re-resolve at `libs/ginja/src/TextureLoad.cpp`, expect ~:125 (−2 shift); seat disambiguate by slice ctx |
| 426-4 gjSystem.c:256 → :257 | **path-dead** (0 shift) | re-resolve at `libs/ginja/src/gjSystem.c`, ~:257 |
| 426-4 MatrixStack.cpp:190/205/222 → :192/207/224 | **path-dead** (−3 lines) | re-resolve at `libs/ginja/src/MatrixStack.cpp`, expect ~:189/204/221 (−3 shift) |
| 426-4 SystemBootInit.cpp:104, :288 — SAME lines | **SURVIVES** — same-path, 0 shift | :104/:288 ✓ |
| 426-5 TParticleCtrl.h:48-49/:59/:86/:87/:89 — all SAME lines | **SURVIVES** — same-blob | :48-49/:59/:86/:87/:89 ✓ |
| 426-5 TAdSinglePlyChrSelectGC.h:36/:73 — SAME | **SURVIVES** — same-blob | ✓ |
| 426-5 CameraCapture.cpp:385 → :386 | **SURVIVES** — same-path, 0 shift | :386 ✓ |
| 426-5 TAdMultiChgGameModeGC_Scenes.cpp cites — file +1 (545→546) | **SURVIVES** — same-path, 0 shift, body identical | +1 ✓ |
| t23 TTitleScene.cpp body :376-383 → :378 (+2) | **SURVIVES** — same-path, 389 lines both ends | :378 ✓ (re-grep at seat) |
| t45 TTitleScene.cpp :57-215 range | **SURVIVES** — same file, 389 lines both ends | re-resolve range at seat |
| brand-knob TAdSoniclogo.cpp:30 — UNMOVED | **SURVIVES** — same-blob | :30 ✓ |
| brand-knob TitleBackground.cpp :7 `#include "pso/system/ArrayCount.h"` inserted, every tile-table cite ≥7 = +1 | **SURVIVES** — same-path, 0 shift (include-only diff, 1-for-1) | +1 ✓ |
| l7p4-refix / rc-intake / brandknob-intake — 0 direct era cites | transitively stale via gitlink — re-verify at seat, no edits | unchanged |

### 4.5 What does NOT fire at #433 head (zero-drift rows)

- **TObject.cpp 7× l7 slice cites** — the file is M-class (include-only, 0 shift); all four sig anchors count=1 at head; the §2 refix rows (line cites) survive; **but the file is the #432-conflict anchor (§3)** — the re-anchor under #432 is a separate, pre-existing duty (pinbump-1 §5), not a #433 duty.
- **render_util.cpp `set_cull_none`** — sig count=1 at head; the pinbump-1 errata row (`:39`→`:37`) stands at the tip; #433 adds zero drift (file same-path, 0 shift).
- **CxxRuntime/__sinit surface** — `include/pso/system/CxxRuntime.h` same-blob at head (`79497cd1e278`); 0 host cites (pinbump-1 §5).
- **Pump Class-R STOP-1** — `update_controller_input` count=1 at head; the host cite hunks (pso_input.h:63, input_state.cpp:142) unchanged; the 27th-slice / body-drift law unchanged.
- **13 dirty v6 files + waiver meters** — untouched by this lane; seat battery owns them.

### 4.6 SEAT-ONLY items (flagged, cannot resolve pre-seat)

- **TARGET re-check at seat** (`gh api repos/zeroz41/pso-decomp/git/ref/heads/master` + `gh pr view 432 --json state,headRefOid,mergeable` + `gh pr view 433 --json state,headRefOid,mergeable`) — never guess.
- **Generator dry-run duty at seat before any tracked edit** (pinbump-1 §5): `git archive <TARGET> | tar -x -C $SCRATCH/tree`, run all six gens with out-paths under `$SCRATCH/out/`; pin-control 6/6 must pass first; tip = 5/6 green + pump at §4 stop-1 (Class-R), or 6/6 with the Class-R combined patch (pinbump-classr-1 §5). At #433 head, the renamed-file paths must be rebased FIRST (§4.1) or the dry-run fails loud at path-resolution (not at content).
- **§4.1 path-rebase** — 17 recipe rows + host-side `#include` rebases (§4.1) are authored-as-inventory here, NOT applied; the seat must land them as the pinbump batch's first hunk (atomic with the bump).
- **§2 seat re-greps**: GMS_Scenes per-line, TTitleScene full ranges, TextureLoad.cpp:127-vs-168 disambiguation, TitleBackground tile-table rows — unchanged by #433 (bodies byte-identical), still seat-time.
- **TAdVIConfigGC.cpp vi-slice manifest rows** — pre-existing stale (§4.2), not a #433 regression; the seat decides whether to re-pin the manifest (host-owned, UNMOVED class per pinbump-1).

## 5. Verdict rows

- **HOLD-STILL-STRONGER — YES.** #433 is a mass-move class that re-homes the era paths our pinbump machinery cites (17 path-dead recipe rows + 2 content-gutted headers + host-side `#include` rebases). If #433 lands, the bump-to-then-tip is a larger, more delicate batch than the pre-authored pinbump-1 recipe: the recipe rows must be re-authored (paths), the two content-gutted headers must be rebased (decls moved), and the two PRs conflict on 5 files (TObject.cpp among them). Bumping straight to `4792e06d5a` today (the pinbump-1 §4 pre-author) is still correct **only if #432 AND #433 both die**; the moment either merges, the bump target changes to a post-merge tip that does not exist yet, and the pre-authored inventory in pinbump-1 §1/§2 is partially stale (§4.1 rows die at path-resolution).
- **NEW-BAND-PLAN — NO separate band plan, but a re-author duty.** The pinbump-1 §1/§2 recipe is authored-as-is vs `4792e06d5a` (the pre-merge tip) and is still valid for the 5/6-green-pump-at-stop-1 outcome if BOTH PRs die. If #433 merges, the seat must re-author §4.1 rows (paths) + §4.3 rows (content-gutted headers) before any tracked edit — this is a **re-author pass, not a second generator wave** (no generator gains/loses an input; the same 6 generators run, against rebased paths).
- **#432 vs #433 merge order — undetermined by this lane.** #433 is larger and more disruptive (1124 files, 5 conflict files) but is the maintainer's own stated direction (2 favorable comments from zeroz41, 0 formal reviews, CI green, MERGEABLE/CLEAN, created today). #432 is smaller (65 files), is the pinbump-1 §3 trajectory, and conflicts with #433 on 5 files including TObject.cpp. The order is the maintainer's call, not this lane's; the pin stays HELD @8369a016f either way (§0).
- **Local impact — honest answer: NOTHING moves locally.** pso-metal builds against the HELD pin `8369a016f` (gitlink + checkout untouched, `git status` clean). Every #433-introduced path/content break lives in the *upstream* tree (`libs/` re-home, gutted headers) — none of it touches a tracked file in this repo. The host-side `#include`/`.mk`/generator path cites in this repo are **stale relative to a post-#433 tip but are still correct at the HELD pin** (they cite `src/pso/...` paths that exist at 8369a016f). No build, no test binary, no run.sh is run in this lane; nothing local is affected until Scott authorizes a bump — and any bump must ride the pinbump-1 §3 order law (seat-clear after v8 batch releases the tree, never concurrent). This is NOT reassurance: the pre-authored inventory in §4 is the honest accounting of what dies the moment the target moves off `4792e06d5a`.

## 6. Errata rows (emitted, not carried silently)

1. **`docs/p3-band-census-1.md` §3.1 anchor-file set** lists `src/pso/render/TextureNameExtension.cpp` and `src/pso/render/TextureState.cpp` etc. — the anchor-file paths in the pinbump docs' §3.1 are `src/pso/ui/frontend/TextureNameExtension.cpp` and `src/pso/render/TextureState.cpp` (the pinbump-1 §1 table's `src/pso/render/TextureNameExtension.cpp` line is wrong — the file lives at `src/pso/ui/frontend/TextureNameExtension.cpp`; confirmed via `git ls-tree 8369a016f`). Carried here as a note, not a re-write of the sibling doc.
2. **`docs/p3-pinbump-1.md` §2 refix row "426-4 ChunkMaterialState.cpp:149/154 → :150/155"** — at the #433 head the file moved to `libs/ginja/src/ChunkMaterialState.cpp` and shifted −4 lines (expect ~:146/:151); the §2 row is pre-merge-only. Not a tip-today row.
3. **`docs/p3-pinbump-1.md` §2 refix row "426-4 TextureLoad.cpp:126 → :127 (text also at :168 — seat disambiguate by slice ctx)"** — at the #433 head the file moved to `libs/ginja/src/TextureLoad.cpp` and shifted −2 lines (expect ~:125); seat disambiguate unchanged.
4. **vi_slice_manifest.txt TAdVIConfigGC.cpp rows** — pre-existing stale at the tip (pin `c7db818d…` vs tip `01ba4719…`); #433 adds zero drift (head sha == tip sha). Not a #433 regression; not re-pinned by this lane.
5. **#433's own CI table** reports "Linked units 1,786 → 1,793 (+7)" — this is the upstream's own metric, not a pso-metal meter; not re-derived here.

## 7. Discipline + stamp

ZERO-BUILD: no make/ninja/run.sh/preview/binary; python stdlib + object-level git reads + read-only gh only. No tracked file edited except this doc. No `-A`, no amend, no push. Submodule checkout untouched (never checked out/switched in the nested checkout; object reads + one object-store fetch only). No kanban/session-status writes. Disc paths never printed; local_assets path-class only. Identity: Scott Lowry (Scott@ScottLowry.net). Claims==stat: docs/p3-433-census-1.md, 1 file.
