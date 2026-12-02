# P3-BAND-CENSUS-1 — next-band upstream delta census during a held pin (`8369a016f → 4792e06d5a`); the zero-build census half of the merge-event SOP

**Zero-pin-move promise: this doc edits NO tracked file except itself. Submodule gitlink stays `8369a016f`; checkout untouched; no build, no run.sh, no test binary.** Method = object-level reads in the nested upstream checkout (`git rev-list`/`git diff`/`git show`/`git ls-tree`/`git merge-base`) + read-only `gh pr view`/`gh pr list` against `zeroz41/pso-decomp`. Reads only; no push, no checkout-switch, no fetch beyond the one single `git fetch origin` this lane (note below). Disc paths never printed; local_assets path-class only. Identity: Scott Lowry.

Baseline census for the same band = `docs/p3-repin-431-1.md` (band census + per-generator guard table + queued-sheet blob moves + PR #432 prescreen + HOLD verdict). Fresh same-turn PR #432 pre-screen also landed at HEAD: `docs/p3-432-prescreen-1.md` (f2d979d) — its INTERSECTS/DISJOINT rows and annex collision rows (TObject.cpp cites in ladder7-play23/rung4/t8-presheet/ladder7-runframe/p3-repin-424 all SHIFT; TObject.h/TMainTask.h cites unaffected) are the pre-merge anchor-impact map; this doc is the pre-bump inventory + per-file delta-vs-impact census, and they agree on the 2-source-home overlap. This doc adds: exact merge-base/commit census, per-PR who/what/true file counts, delta-vs-impact INTERSECTS/DISJOINT rows for every changed era file vs our anchor surface, the pre-authored guard-table + generator-sha inventory for a bump-to-tip-today, and the #432-head-on-what-base note for the bump-once decision.

## 0. Target facts (same-turn, live)

- pso-metal HEAD at write step: **`7ceddd42ce4781af8ebdec9bc1368a921389d639`** (re-resolved same-turn; `98aa432d91c6ace05ab925ee7a37346233dc0922` is ancestor YES).
- Submodule gitlink (`git ls-tree HEAD -- external/pso-decomp`): **`160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975`** — unchanged since intake; `git submodule status` = `8369a016f5f2ca900945c77e2c43a31989e13975 external/pso-decomp (heads/master-7-g8369a016f)`.
- Nested checkout `/Users/scott/Hermes/pso-decomp/pso-decomp` — remotes verified same-turn: `origin https://github.com/zeroz41/pso-decomp (fetch/push)`, `fork https://github.com/scottlowry/pso-decomp.git (fetch/push)` (plus local f7/f8 path-class remotes). HEAD there is `4c1fbbdf212fedb39a16b82e43a02e4e2ef90d26` (own state; not the submodule, never checked out/switched). **One `git fetch origin` performed this turn** (permitted single fetch; object store only; no checkout-switch, no push, no merge).
- Upstream tip (origin/master after the fetch, `git rev-parse origin/master`): **`4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`** — identical to the census target in `docs/p3-repin-431-1.md` and `docs/p3-pr432-track-1.md` §0.
- PR #432 (Elias843): **OPEN**, head `908a104e50a75e5ff15307d2b176ebece8407d53` (local object present, `git rev-parse` ✓), base `master` @ `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` (`baseRefOid == tip`, `merge-base 908a104e5 4792e06d5a` = `4792e06d5a` — PR is based on the tip, not on the pin), 65 files, +1452/−1604, 20 commits listed (`gh pr view 432 --json state,headRefName,baseRefName,headRefOid,baseRefOid,additions,deletions,changedFiles,commits`), title "Build the game code with -sym on and let the compiler generate the static initializers", CI green (bot comment only; 0 review comments, 0 reviews).
- Pin HELD pending #432 land-or-die; bump-once rule afterwards (`docs/p3-pr432-track-1.md` §3: (a) merged → bump to then-tip; (b) closed unmerged → bump `4792e06d5a` exactly; (c) new merged PRs → fold into same bump).

## 1. Merge-base + commit census (band `8369a016f..4792e06d5a`)

```
$ git merge-base 8369a016f5f2ca900945c77e2c43a31989e13975 4792e06d5a2878e41f5b0eb36f13f3dbf20128c5
8369a016f5f2ca900945c77e2c43a31989e13975

$ git rev-list --count 8369a016f5f2ca900945c77e2c43a31989e13975..4792e06d5a2878e41f5b0eb36f13f3dbf20128c5
5

$ git log --oneline 8369a016f5f2ca900945c77e2c43a31989e13975..4792e06d5a2878e41f5b0eb36f13f3dbf20128c5
4792e06d5 Update LICENSE
6b6be080c Update README.md
d44ffc834 Update README.md
18f1dbc14 Cleanup again (#431)
da80bba99 Name constants and write literals by what they mean (#430)
```

Merge-base = the pin itself: the band is **linear, no merge commits** (all five are squash-style commits carrying `(#N)` in the subject, authors verified via `git log -1`). Pin is ancestor of tip (`git merge-base --is-ancestor` YES) and pin is ancestor of #432 head (YES).

Full-band stat: `git diff --stat` → **1329 files changed, +20672 / −19211**; `git diff -M --name-status` → **1323 M + 6 A, zero renames, zero deletes**. New files: `include/pso/item/Meseta.h`, `include/pso/math/IntLimits.h`, `include/pso/object/base/EntityId.h`, `include/pso/system/ArrayCount.h`, `include/pso/system/FourCC.h`, `tools/sym_sync.py`. 1319 of the 1329 are era files (`src/` or `include/`); 10 are non-era (`CONTRIBUTING.md`, `LICENSE`, `README.md`, `config/GPOE8P/psov3/config.yml`, `config/GPOE8P/psov3/symbols.txt`, `tools/check_pr.py`, `tools/ci_comment.py`, `tools/misowned.py`, `tools/source_quality.py`, `tools/sym_sync.py`).

## 2. Per-merged-PR census (who / what / true file count)

Both merged PRs are squash-merge commits (no merge-commit object); counts are commit diffstats, not truncated file lists.

| PR | Commit | Author | Subject | Files | +/− | Class split |
|---|---|---|---|---|---|---|
| #430 | `da80bba993ea4310a200a796701d2472bdc3d7ed` (Tue Dec 1 01:21:25 2026 +0000) | Elias <Elias843@users.noreply.github.com> | "Name constants and write literals by what they mean (#430)" | **1255** | +17,645 / −16,599 | 1034 `src/pso/` + 220 `include/pso/` + 1 `config/GPOE8P/` |
| #431 | `18f1dbc14de098b7a7010528a2cece3a08da8fb8` (Tue Dec 1 00:13:33 2026 -0500) | zeroz <166859298+zeroz41@users.noreply.github.com> | "Cleanup again (#431)" | **321** | +3,085 / −2,671 | 227 `src/pso/` + 75 `include/pso/` + 11 `src/musyx/` + 2 `config/GPOE8P/` + 5 `tools/` + 1 `CONTRIBUTING.md` |

Overlap `#430 ∩ #431` = **249 files** (`comm -12` on the per-commit name lists); union = **1327**; non-PR files (README.md via `d44ffc834`/`6b6be080c`, LICENSE via `4792e06d5`) = 2 beyond the union → 1327 + 2 = **1329** ✓.

Non-PR commits in band (no era files): `d44ffc834` README.md (+1 line), `6b6be080c` README.md (±1), `4792e06d5` LICENSE (±1, removes repo link from license).

Character of the band: **#430 = repo-wide literal→named-constant retype** (rename functions/tables, `ARRAY_COUNT` bounds, `sizeof` copies, `ANGLE_DEGREES`/`RADIANS_TO_ANGLE`, `FOURCC_LE`/`FOURCC`, decimal case labels/quantity literals, `IntLimits.h`/`EntityId.h`/`Meseta.h`/`ArrayCount.h`/`FourCC.h` new headers); **#431 = tooling + symbol/config cleanup** (loop-bounds decimal, `symbols.txt`/`config.yml` re-derivation, `source_quality.py` 813-line extension, `sym_sync.py` new, `check_pr.py`/`ci_comment.py`/`misowned.py`). No structural moves — no deletes, no renames, no new `src/` dirs.

**Erratum vs `docs/p3-repin-431-1.md`:** its §1 lists `18f1dbc14 Cleanup again (#431 merge)` as 321 files — consistent (commit diffstat, not a merge diffstat). Its §3 says "Total distinct queued-sheet cited upstream blobs moved: **15**"; `docs/p3-pinbump-1.md` §0 corrects to **14 distinct blobs (16 doc-rows; census '15' double-counted a row)** — carried as 14 with this errata row (both docs committed at HEAD; the correction is machine-verified via `git ls-tree` both ends per pinbump-1's own disclosure).

## 3. Delta-vs-impact — anchor surface (our landed name set) vs every changed era file

### 3.1 Anchor-file set (33 files) — source = the anchor docs + pinbump guard tables

Extracted from `docs/p3-anchor-audit-1.md`, `p3-anchor-audit-2.md`, `p3-anchor-audit-3.md`, `p3-anchor-audit-4.md` (era cites) and `docs/p3-pinbump-1.md` (guard-table blob-sha table §1 + §2 refix rows + §5 seat-only items). 33 files:

`include/pso/math/AngleUnits.h` · `include/pso/system/ArrayCount.h` · `src/pso/audio/SoundRequests.cpp` · `src/pso/boss/barbaray/Boss7CommonResource.cpp` · `src/pso/boss/derolle/Boss2CommonResource.cpp` · `src/pso/effect/particle/EffectRender.cpp` · `src/pso/object/base/TObjChara.cpp` · `src/pso/player/PrsTextureLoad.cpp` · `src/pso/render/ChunkMaterialState.cpp` · `src/pso/render/GinjaModelQueue.cpp` · `src/pso/render/GinjaTextureHeader.cpp` · `src/pso/render/SceneFog.cpp` · `src/pso/render/ScreenSpriteDraw.cpp` · `src/pso/render/TextureLoad.cpp` · `src/pso/render/gjSystem.c` · `src/pso/render/psoLoadTexture.cpp` · `src/pso/render/render_util.cpp` · `src/pso/system/AsyncFileRead.cpp` · `src/pso/system/ControllerInput.cpp` · `src/pso/system/MallocLoadFilePrc.cpp` · `src/pso/system/MatrixStack.cpp` · `src/pso/system/TGStream.cpp` · `src/pso/system/task/TObject.cpp` · `src/pso/ui/TLogo.cpp` · `src/pso/ui/font/TFontSmallTask.cpp` · `src/pso/ui/frontend/TAdMultiChgGameModeGC.cpp` · `src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp` · `src/pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.cpp` · `src/pso/ui/frontend/TAdTimeSetGC.cpp` · `src/pso/ui/keyboard/KeyboardKeyState.cpp` · `src/pso/ui/keyboard/SystemBootInit.cpp` · `src/pso/ui/window/TWindowCtrl.cpp` · `src/pso/ui/window/TWindowSubStatusDisp.cpp`

### 3.2 INTERSECTS / DISJOINT rows (per changed era file, evidence pasted from live `git diff -U0` this turn)

**Anchor-set changed files (31 of 33) — INTERSECTS:**

| era file | changed lines | Guard-critical hits (diff evidence) |
|---|---|---|
| `include/pso/math/AngleUnits.h` | 14 | `+#define ANGLE_DEGREES(degrees) ((degrees) * 0x10000 / 360)` (NEW); `-#define RADIANS_TO_ANGLE 10430.38043493439` → `(32768.0 / 3.141592f)` |
| `include/pso/system/ArrayCount.h` | 7 | NEW FILE: `+#define ARRAY_COUNT(arr) ((int)(sizeof(arr) / sizeof((arr)[0])))` (adds `(int)` cast) |
| `src/pso/audio/SoundRequests.cpp` | 35 | `ARRAY_COUNT` (4): `+for (i = 0; i < ARRAY_COUNT(sound_pitch_requests); i++)`; `timer >= 148` (was `0x94`) |
| `src/pso/boss/barbaray/Boss7CommonResource.cpp` | 4 | `ARRAY_COUNT` (2): TU-local `#define ARRAY_COUNT(arr) (sizeof(arr) / sizeof((arr)[0]))` REMOVED; `+#include "pso/system/ArrayCount.h"` |
| `src/pso/boss/derolle/Boss2CommonResource.cpp` | 4 | `ARRAY_COUNT` (2): same TU-local-copy removal + include |
| `src/pso/object/base/TObjChara.cpp` | 620 | `ANGLE_DEGREES` (4): `+rotate_matrix_y(0, ANGLE_DEGREES(180));`; `ARRAY_COUNT` (6): `+for (i = 0; i < ARRAY_COUNT(this->groups); i++)` |
| `src/pso/player/PrsTextureLoad.cpp` | 5 | no macro hits; content retype: `memset(temporary_texture_entries, 0, TEMPORARY_TEXTURE_COUNT * sizeof(NJS_TEXNAME))` (was `0x1800`); `xmalloc(TEMPORARY_TEXTURE_COUNT * 28)` |
| `src/pso/render/ChunkMaterialState.cpp` | 41 | `ARRAY_COUNT` (1): `+for (i = 0; i < ARRAY_COUNT(pad_status); i++)`; `move_data` (2): `+move_data(matrix_stack_base, identity_matrix, sizeof(identity_matrix));`; `pad_slot_state_buffer` (6): `0x1E/0x3C/0x5A` → `30/60/90`; `pad_status` (1) |
| `src/pso/render/GinjaModelQueue.cpp` | 5 | `ARRAY_COUNT` (2): `+if (++model_draw_queue_state.count == ARRAY_COUNT(model_draw_queue_texture_matrices))`; `+draw_queued_models(ARRAY_COUNT(...))` |
| `src/pso/render/GinjaTextureHeader.cpp` | 3 | `FOURCC_LE` (1): `-case 0x4C505647:` → `+case FOURCC_LE('G', 'V', 'P', 'L'):` (logo guard-critical) |
| `src/pso/render/ScreenSpriteDraw.cpp` | 63 | `GXSetViewport` (2): `-GXSetViewport((0.0f), (0.0f), (6.4e+02f), (4.8e+02f), (0.0f), (1.0f));` → `+GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);` (l7 rt guard-critical); `move_data` (8): `+move_data(&tag, p, sizeof(tag));` |
| `src/pso/render/TextureLoad.cpp` | 93 | `FOURCC_LE` (10): `+case FOURCC_LE('C', 'O', 'M', 'M'):` …; `move_data` (8) |
| `src/pso/render/gjSystem.c` | 9 | `ARRAY_COUNT` (1): `+for (i = 0; i < ARRAY_COUNT(render_contexts); i++)` |
| `src/pso/render/psoLoadTexture.cpp` | 18 | no macro hits; content retype: `char path[64]` (was `0x40`), `sizeof(path)`, `/ 0x800` (was `/ 2048`), `32` (was `0x20`) |
| `src/pso/render/render_util.cpp` | 23 | `RADIANS_TO_ANGLE` (7): `+return RADIANS_TO_ANGLE * atan2_float(...)`; `newton_sqrtf` (6): `-(s32)(RAD_TO_ANGLE * atan2_float(dir->y, newton_sqrtf(...)))` (l7 ru) |
| `src/pso/system/AsyncFileRead.cpp` | 1 | no macro hits; `% 2048` → `% 0x800` (l7) |
| `src/pso/system/ControllerInput.cpp` | 114 | `ARRAY_COUNT` (19); `RADIANS_TO_ANGLE` (6): `-(s32)(10430.38043493439 * atan2_float(...))` → `+(s32)(RADIANS_TO_ANGLE * atan2_float(...))`; `controller_stuff` → `update_controller_input` (1): `-void controller_stuff(void) {` → `+void update_controller_input(void) {`; `controller_input_state` (5), `controller_physical_port_bank` (1), `controller_device_id_table` (2), `input_button_mask_table` (2), `keyboard_poll_key_codes` (2), `pad_recalibration_counters` (1), `pad_recalibration_hold_frames` (3), `hold_frames` (2) (pump input file + Class-R rename) |
| `src/pso/system/MallocLoadFilePrc.cpp` | 60 | `ANGLE_DEGREES` (5): `+set_perspective_projection_from_fov(ANGLE_DEGREES(75), 1.1333334f, 1.0f, 21000.0f);`; `ARRAY_COUNT` (2): `+for (i = 0; i < ARRAY_COUNT(lobby_checked_read_ptr_table); i++)`; `controller_stuff`→`update_controller_input` (4) (l7) |
| `src/pso/system/MatrixStack.cpp` | 20 | `FOURCC_LE` (3): `+case FOURCC_LE('G', 'V', 'R', 'T'):`; `move_data` (4) |
| `src/pso/system/TGStream.cpp` | 33 | `ARRAY_COUNT` (1): `+if (current_floor_area_type < ARRAY_COUNT(ultimate_area_gsl_filename_table))`; `move_data` (2) |
| `src/pso/system/task/TObject.cpp` | 4 | no macro hits; `new THeap(0x7a000, 16)` → `new THeap(0x7a000, 0x10)` (2 lines) (l7+l8 dlc) |
| `src/pso/ui/TLogo.cpp` | 4 | `controller_stuff`→`update_controller_input` (1) (logo+l7+l8) |
| `src/pso/ui/font/TFontSmallTask.cpp` | 30 | no macro hits; `TFontSmallTask` (6) (l8+l9) |
| `src/pso/ui/frontend/TAdMultiChgGameModeGC.cpp` | 6 | no macro hits; decimal retype: `0x21`→`33`, `0xF`→`15`, `0xC/0xD/0xE`→`12/13/14` (l9) |
| `src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp` | 39 | `ANGLE_DEGREES` (2): `+scene_light_state.direction.y = -1.0f * sin_table_lookup(ANGLE_DEGREES(30));`; `sin_table_lookup` (2), `cos_table_lookup` (2), `scene_light_state` (2), `multi_chg_game_mode_state` (30): `0x17`→`23` … `0x1C`→`28`, `controller_stuff`→`update_controller_input` (1) (l9) |
| `src/pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.cpp` | 224 | `ARRAY_COUNT` (19); `controller_stuff`→`update_controller_input` (5); `pso_system_card_filename` (2): `-char pso_system_card_filename[0x20] = "PSO_SYSTEM";` → `+char pso_system_card_filename[32] = "PSO_SYSTEM";` (l9) |
| `src/pso/ui/frontend/TAdTimeSetGC.cpp` | 130 | `TWindowSubStatusDisp` (4): `-entry_text = TWindowSubStatusDisp::get_message_10(0x5B);` (l9; full-file retype class) |
| `src/pso/ui/keyboard/KeyboardKeyState.cpp` | 31 | `ARRAY_COUNT` (11): `+for (i = 0; i < ARRAY_COUNT(pressed); i++)`; `p->timer = 0x23;` → `p->timer = 35;` (3 sites) (pump input file) |
| `src/pso/ui/keyboard/SystemBootInit.cpp` | 5 | no macro hits; `0x2E4` rewrites (logo+l7+l8) |
| `src/pso/ui/window/TWindowCtrl.cpp` | 80 | `ARRAY_COUNT` (19): `+for (i = 0; i < ARRAY_COUNT(simple_status); i++)`; `TWindowCtrl` (19); `TWindowSubStatusDisp` (4) (anchor-audit) |
| `src/pso/ui/window/TWindowSubStatusDisp.cpp` | 158 | `TWindowSubStatusDisp` (52) (anchor-audit; path merged from `_803DEE6C`/`_8024FBA8` at the e8000a1d9 era) |

**Unmoved (2 of 33) — DISJOINT:**
- `src/pso/effect/particle/EffectRender.cpp` — byte-identical pin→tip (matches `docs/p3-pinbump-1.md` §1 UNMOVED row)
- `src/pso/render/SceneFog.cpp` — byte-identical pin→tip (matches §1 UNMOVED row)

Plus the 7 pinbump-1 guard-table UNMOVED files (all confirmed byte-identical pin→tip this turn): `src/pso/ui/frontend/TAdTrialAgreementGC.cpp`, `src/pso/ui/frontend/CardLoadSequenceState.cpp`, `src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp`, `src/pso/render/TextureState.cpp`, `src/pso/render/GinjaTextureTable.cpp`, `src/pso/render/TextureNameExtension.cpp`, `src/pso/object/base/TObjSinBoard.cpp`.

**Non-anchor changed era files (1288):** 543 carry tree-wide macro renames (`ARRAY_COUNT`/`ANGLE_DEGREES`/`RADIANS_TO_ANGLE`/`FOURCC_LE`/`ArrayCount.h`/`AngleUnits.h` in changed lines) but are not in the 33-file anchor set (pure #430-class retype; not anchor surface); 745 have zero anchor-name hits (pure literal/cleanup rewrites — decimal labels, `sizeof` copies, `% 2048`→`% 0x800`, `char path[64]`, `THeap(…, 0x10)`, etc.). **Zero** of the 1288 touch any guard-table file, guard symbol, or doc-cited era anchor.

**Tree-wide macro-rename class (context):** 563/1319 changed era files carry a tree-wide macro-rename hit; 20 of those 563 are anchor-set files (all above); 543 are non-anchor. This class is already absorbed by `docs/p3-pinbump-1.md` §1's typed generator rewrites — it is NOT a per-file re-anchor duty.

**Anchor-surface symbols whose changed lines match the pinbump-1 guard-table rows exactly:** `GXSetViewport` (ScreenSpriteDraw, l7), `FOURCC_LE('G','V','P','L')` (GinjaTextureHeader, logo), `pso_system_card_filename[32]` (TAdSinglePlyChrSelectGC_CardSequence, l9), `multi_chg_game_mode_state = 23` (TAdMultiChgGameModeGC_Scenes, l9), `ANGLE_DEGREES(30)` (TAdMultiChgGameModeGC_Scenes, l9), `p->timer = 35` (KeyboardKeyState, pump), `pad_slot_state_buffer[90]` / `89` (ChunkMaterialState, pump), `controller_stuff`→`update_controller_input` (ControllerInput, TLogo, MallocLoadFilePrc, TAdMultiChgGameModeGC_Scenes, TAdSinglePlyChrSelectGC_CardSequence).

## 4. Verdict block — bump straight to `4792e06d5a` TODAY (no #432): what would fire

**No bump should fire today.** The pin is held pending #432 land-or-die; §4 below is the pre-authored inventory for the moment the trigger fires (b) — #432 closed unmerged, TARGET == `4792e06d5a` exactly — so the seat lane can verify against a pre-authored list rather than re-deriving it. Bump rides seat-clear AFTER v8 batch releases the tree (pinbump-1 §3 order law); never concurrent.

### 4.1 Guard-table rows that would fire (re-verified at live HEAD `7ceddd42…`, line numbers from committed `docs/p3-pinbump-1.md` §1)

| Generator | Guard-table row | Typed rewrite | Old-side count |
|---|---|---|---|
| `host/bringup/gen_ladder6_slices.py` | NONE (green at tip as-is; 6/10 era inputs moved: TextureLoad.cpp, MatrixStack.cpp, psoLoadTexture.cpp, PrsTextureLoad.cpp, GinjaModelQueue.cpp, GinjaTextureHeader.cpp) | — | — |
| `host/bringup/gen_ladder7_runframe.py` | :153 | `"GXSetViewport((0.0f), (0.0f), (6.4e+02f), (4.8e+02f), (0.0f), (1.0f));"` → `"GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);"` | count==1 ✓ |
| `host/bringup/gen_ladder8_walk.py` | NONE (green at tip as-is; 4/4 era inputs moved: SystemBootInit, TLogo, TFontSmallTask, TObject) | — | — |
| `host/bringup/gen_ladder9_trial.py` | :107 | `'char pso_system_card_filename[0x20] = "PSO_SYSTEM";'` → `'char pso_system_card_filename[32] = "PSO_SYSTEM";'` | count==1 ✓ |
| | :132 | `["TAdMultiChgGameModeGC::sync_mode_state();", "multi_chg_game_mode_state = 0x17;", "game_mode_scene_change_state = 1;"]` → `["...", "multi_chg_game_mode_state = 23;", "game_mode_scene_change_state = 1;"]` | count==1 ✓ |
| | :152 | `"scene_light_state.direction.y = -1.0f * sin_table_lookup(0x1555);"` → `"scene_light_state.direction.y = -1.0f * sin_table_lookup(ANGLE_DEGREES(30));"` | count==1 ✓ |
| | :153 | `"c = cos_table_lookup(0x1555);"` → `"c = cos_table_lookup(ANGLE_DEGREES(30));"` | count==1 ✓ |
| `host/gx/dl/gen_ladder6_logo.py` | :57 | `["case 0x4C505647:", "move_data(palette->data, chunk->data, word - 8);", …]` → `["case FOURCC_LE('G', 'V', 'P', 'L'):", …]` | count==1 ✓ |
| `host/input/gen_input_pump.py` | :93 | `add(CMS, cms, "void clamp_pad_axes(PADStatus *pad) {", ["0x59"])` → `["89"]` | count==1 ✓ |
| | :95 | `["pad_slot_state_buffer[0x5A]", "PADRead(pad_status);"]` → `["pad_slot_state_buffer[90]", …]` | count==1 ✓ |
| | :148 | `add(KBS, kbs, "void KeyboardKeyState::reset_inactive_keys() {", ["p->timer = 0x23;"])` → `["p->timer = 35;"]` | count==1 ✓ |
| | :152 | `add(KBS, kbs, "void KeyboardKeyState::clear_key_state() {", ["repeat[i].timer = 0x23;"])` → `["repeat[i].timer = 35;"]` | count==1 ✓ |
| `host/input/gen_input_pump.py` (Class-R, from `docs/p3-pinbump-classr-1.md` §1) | :28 | `"controller_stuff"` → `"update_controller_input"` (FREE_RENAME list) | count==1 ✓ |
| | :127 | `add(CIS, cis, "void controller_stuff(void) {", …)` → `add(CIS, cis, "void update_controller_input(void) {", …)` | count==1 ✓ |
| | :190a | `+ #include "pso/system/ArrayCount.h"` and `+ #include "pso/math/AngleUnits.h"` (after `#include <math.h>` in the emitted hdr block) | — |
| | :221 | header string `"tip 8369a016f"` → `"tip 4792e06d5a"` | count==1 ✓ |
| Host cite hunks (Class-R, from `docs/p3-pinbump-classr-1.md` §1) | `host/input/include/pso_input.h:63` | `void pso_era_controller_stuff(void);` → `void pso_era_update_controller_input(void);` | count==1 ✓ |
| | `host/input/input_state.cpp:142` | `pso_era_controller_stuff();` → `pso_era_update_controller_input();` | count==1 ✓ |

### 4.2 Generator / manifest shas that would fire at tip (verified same-turn via `git show <tip>:<path> | sha256sum`)

| era file | pin sha256[:16] | tip sha256[:16] |
|---|---|---|
| `src/pso/system/ControllerInput.cpp` | `e2877b1a8102f5eb` | **`8960cbf531464ef8`** ✓ matches pinbump-1 §1 prefix |
| `src/pso/render/ChunkMaterialState.cpp` | `66b2376c2a829ab7` | **`76236fb1ef86aa3e`** ✓ matches |
| `src/pso/ui/keyboard/KeyboardKeyState.cpp` | `787bc564a7c143e8` | **`339a971777bf41a2`** ✓ matches |
| `src/pso/object/base/TObjChara.cpp` | `ddcbe1aa7ef9ab93` | **`4ccedf10e157173f`** ✓ matches |

These are the `ERA` lines the generator rewrites wholesale into `host/input/input_slices.sha256` (never hand-edited); the manifest header line (`# P3-REPIN input slice manifest — tip 8369a016f …`) is rewritten by `gen_input_pump.py:221` to the then-TARGET short. `waiver-header.sha256` / `vi_slice_manifest.txt` are host-owned — UNMOVED class (pinbump-1 §1).

### 4.3 What does NOT fire at tip-today (no #432)

- **TObject.cpp 7× l7 slice cites (−40 head shift)** — seat-only per pinbump-1 §5, and only under post-#432 TARGET; at plain `4792e06d5a` TObject.cpp is 2-line literal change, **651 lines at pin AND at tip** (`wc -l` both) — zero shift.
- **render_util.cpp `set_cull_none :39`** — pinbump-1 §5 said `:39`; live `git show 4792e06d5a:src/pso/render/render_util.cpp | grep -n set_cull_none` prints **line 37** (`void set_cull_none() { GXSetCullMode(GX_CULL_NONE); }`) — errata row, see §5. `render_util_head.cpp` is byte-identical pin→tip (blob `6b0e23aadafffbcac18ec66410b058c55562645c` both); splits vanish only under #432 (§5).
- **CxxRuntime/__sinit surface** — `include/pso/system/CxxRuntime.h` is a single file both ends (`git ls-tree` both shas: `79497cd1e278851819cc6a5c616a883d02ae9919` at tip); 0 host cites (pinbump-1 §5).

### 4.4 Seat-only items (flagged, cannot resolve pre-seat)

- **TARGET re-check** at seat (`gh api repos/zeroz41/pso-decomp/git/ref/heads/master` + `gh pr view 432 --json state,headRefOid,mergeable`) — never guess.
- **Generator dry-run duty at seat before any tracked edit** (pinbump-1 §5): `git archive <TARGET> | tar -x -C $SCRATCH/tree`, run all six gens with out-paths under `$SCRATCH/out/`; pin-control 6/6 must pass first; tip = 5/6 green + pump at §4 stop-1 (Class-R), or 6/6 with the Class-R combined patch (pinbump-classr-1 §5).
- **§2 seat re-greps**: GMS_Scenes per-line, TTitleScene full ranges, TextureLoad.cpp:127-vs-168 disambiguation, TitleBackground tile-table rows.
- **Pump Class-R STOP-1** (`docs/p3-pinbump-1.md` §4.1): `controller_stuff` renamed → `update_controller_input` at tip, body retyped beyond lexical (`4`→`ARRAY_COUNT(state->source_status)`, `10430.38043493439`→`RADIANS_TO_ANGLE`, de-paren ×4) — the rename + typed pairs are authored in `docs/p3-pinbump-classr-1.md`; re-extraction at seat, 27th changed slice = STOP.
- **13 dirty v6 files + waiver meters** — untouched by this lane; seat battery owns them.
- **`docs/p3-pinbump-classr-1.md` not landed** — the Class-R re-basing pairs doc is pre-authored, not landed; the bump rides the same merged batch (§3 landing order, atomic with pinbump-1 §3).

### 4.5 Bump-once decision (post-#432)

PR #432 head `908a104e50` is based on **`4792e06d5a` exactly** (baseRefOid == tip; merge-base == tip). It touches **2 anchor source-homes**: `src/pso/render/render_util.cpp` (l7 ru; tip blob `c622f6464`, head blob differs) and `src/pso/system/task/TObject.cpp` (l7+tobj+l8 dlc; tip blob `35c47564a`, head blob differs — TObject.cpp 651→611 lines, −40 head shift), plus the decl-side headers (`include/pso/render/render_util.h` — ladder7 home decl-side, −4 decls; `include/pso/system/task/TObject.h` — CC, externs kept) and the `render_util_head.cpp`/`RenderUtilData.cpp` split-vanish. Neither source-home is a pump input (zero overlap with the pump input set — verified: none of ControllerInput.cpp/ChunkMaterialState.cpp/KeyboardKeyState.cpp/TObjChara.cpp/ArrayCount.h/AngleUnits.h/ControllerInputState.h/KeyboardKeyState.h/ControllerInput.h/ChunkMaterialState.h appear in `git diff --name-only 4792e06d5a..908a104e5`).

Bump-once rule: **wait for #432 to land-or-die.** If #432 merges → TARGET = post-#432 master tip at bump time; bump **once** straight to that tip (not pin→tip→post-432 incrementally); re-anchor the 2 overlap blobs + the ERA sha256 manifest lines (re-derive via generator, never hand-edit); everything else in §4.1 stays authored-as-is vs 4792e06d5a (fold-in is cite-shift only, per pinbump-1 §0). If #432 closes unmerged → TARGET == `4792e06d5a` exactly; §4.1/§4.2 apply as-authored. If new PRs merge after #432 → fold into the same bump (target = then-tip; re-verify pin→TARGET, never pin→4792e06d5a→…).

## 5. #432-head-on-what-base (for the bump-once decision)

- **Head:** `908a104e50a75e5ff15307d2b176ebece8407d53` — `git rev-parse` ✓ (object present locally).
- **Base:** `master` @ `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` — `gh pr view 432 --json baseRefName,baseRefOid` → `baseRefName: master, baseRefOid: 4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`; `git merge-base 908a104e5 4792e06d5a` = `4792e06d5a` (PR is based on the tip, not on the pin).
- **State:** OPEN, MERGEABLE, CLEAN, no review/comment from maintainer (zeroz41); CI bot comment only. headRefOid unchanged since TRACK-1/2/3 (`docs/p3-pr432-track-1.md` §TRACK-3: ~8h40m OPEN, zero head movement).
- **#432 is NOT in the census band** (band = pin→tip; #432 head is a branch off tip). Its 65-file diff vs tip: 2 anchor source-homes (render_util.cpp l7-ru, TObject.cpp l7+tobj+l8-dlc) + decl-side headers (render_util.h A7-H, TObject.h CC) + render_util_head.cpp (split-vanish) + headers/tooling/`-sym` wiring/static-init removal ×11 + extern-"C" −13; zero overlap with the pump input set; zero overlap with the l9/l8/logo/l6s input sets (verified: `git diff --name-only 4792e06d5a..908a104e5 | grep -E 'ControllerInput|ChunkMaterialState|KeyboardKeyState|TObjChara|ArrayCount|AngleUnits|TFontSmallTask|SystemBootInit|TLogo|gjSystem|ScreenSpriteDraw|render_util|TObject|EffectRender|SceneFog'` → `include/pso/render/render_util.h`, `include/pso/system/task/TObject.h`, `src/pso/render/render_util.cpp`, `src/pso/render/render_util_head.cpp`, `src/pso/system/task/TObject.cpp`).
- **Pin is ancestor of #432 head** (`git merge-base --is-ancestor 8369a016f 908a104e5` → YES) — bumping to a post-#432 tip is a single linear band pin→post-432 tip.

## 6. Errata rows (emitted, not carried silently)

1. `docs/p3-repin-431-1.md` §3 "Total distinct queued-sheet cited upstream blobs moved: **15**" → **14 distinct blobs (16 doc-rows; census '15' double-counted a row)** per `docs/p3-pinbump-1.md` §0 (machine-verified via `git ls-tree` both ends, per pinbump-1's own disclosure). Carried as 14.
2. `docs/p3-pinbump-1.md` §5 "render_util.cpp `set_cull_none :39`" → live `4792e06d5a` line is **:37** (`git show 4792e06d5a:src/pso/render/render_util.cpp | grep -n set_cull_none` → `37:void set_cull_none() { GXSetCullMode(GX_CULL_NONE); }`). The seat must re-resolve the line at then-tip regardless.
3. `docs/p3-pinbump-1.md` §5 "TObject.cpp 7× l7 slice cites (−40 head shift, bodies byte-kept)" — seat-only, post-#432-only; at plain `4792e06d5a` TObject.cpp is 651 lines both ends (zero shift). Not a tip-today re-anchor row.

## 7. Discipline + stamp

ZERO-BUILD: no make/ninja/run.sh/preview/binary; python stdlib + object-level git reads + read-only gh only. No tracked file edited except this doc. No `-A`, no amend, no push. Submodule checkout untouched (never checked out/switched in the nested checkout; object reads + one fetch only). No kanban/session-status writes. Disc paths never printed; local_assets path-class only. Identity: Scott Lowry (Scott@ScottLowry.net). Claims==stat: docs/p3-band-census-1.md, 1 file.
