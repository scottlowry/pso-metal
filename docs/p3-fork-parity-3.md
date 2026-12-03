# P3-FORK-PARITY-3 — era-pin 8369a016f → DECOMP HEAD fork-parity census (ZERO-BUILD, read-only)

**Lane:** pso-metal zero-build fork-parity lane, wave 20261202-18 (medium tier). Board card t_4d710355 — integrator closes; this doc is evidence only.
**Scope:** object-level read-only vs `/Users/scott/Hermes/pso-decomp/pso-decomp` (DECOMP READ-ONLY: no checkout/switch/branch/stash/write; git object reads only). METAL build seat untouched; six `host/` quarantine files never read/written; submodule gitlink `8369a016f…` untouched. Temp files in `/tmp` only. Zero builds. No push, no upstream writes.
**Identity:** Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-fork-parity-3.md (1 file).

## 0. Headline verdict

**STALE-DOC NOTE:** `docs/p3-432-delta-1.md` was written at `cd35f36fff` (#432 tip). DECOMP HEAD is now **bf132c6a09** (#433 landed since). Era pin `8369a016f` is **7 commits behind HEAD** (not 5). All 19 era-file rows below verified this turn at era `8369a016f…` vs HEAD `bf132c6a09…`. **Zero comments-only rows** — every differing file is code/config; the only DOL-invariant-classifiable rows are the 2 byte-identical headers. #433 also renamed/moved several doc-named files into `middleware/` (see OPEN rows §5).

## 1. Band: 8369a016f → DECOMP HEAD

| fact | value |
|---|---|
| DECOMP HEAD | `bf132c6a09149d6fbaabc2c9dc53148a8f3e0bfe` |
| era pin | `8369a016f5f2ca900945c77e2c43a31989e13975` ("Spell out sizes, types and declarations the source left implicit (#429)") |
| `git rev-list --count 8369a016f…..HEAD` | **7** (first-parent count also 7) |
| first-parent subjects (era..HEAD, newest first) | `bf132c6a09` Move each middleware library into its own folder under middleware/ and build it with its own flags (#433) — `cd35f36fff` Build the game code with -sym on and let the compiler generate the static initializers (#432) — `4792e06d5a` Update LICENSE — `6b6be080c2` Update README.md — `d44ffc834c` Update README.md — `18f1dbc14d` Cleanup again (#431) — `da80bba993` Name constants and write literals by what they mean (#430) |

Note: `p3-432-delta-1.md` §1 recorded the band as `8369a016f..cd35f36fff` = 6 commits at #432 tip. #433 adds the 7th commit (`bf132c6a09`), which also renames middleware sources into `middleware/<folder>/` — every linked_units.txt row below is post-#433.

## 2. Byte-delta table (era `8369a016f` → HEAD `bf132c6a09`)

Sizes measured this turn via `git show 8369a016f:<path>` vs `git show HEAD:<path>` (temp files in /tmp, `cmp` byte-delta, line counts via `wc -l`). Bytes are blob byte counts; ΔB = HEAD − era. Hunks = `git diff 8369a016f..HEAD -- <path>` hunk count (`^@@`); +/− = added/removed diff lines.

| # | era-file | era B / lines | HEAD B / lines | ΔB | hunks | +/− | DOL-invariant-classifiable | class |
|---|---|---|---|---|---|---|---|---|
| 1 | `src/pso/system/task/TObject.cpp` | 17375 / 651 | 15551 / 611 | −1824 | 3 | +6/−46 | **NO** | code |
| 2 | `src/pso/render/render_util.cpp` | 16242 / 511 | 15906 / 525 | −336 | 5 | +91/−77 | **NO** | code |
| 3 | `src/pso/player/PrsTextureLoad.cpp` | 3438 / 121 | 3578 / 121 | +140 | 3 | +9/−9 | **NO** | code |
| 4 | `src/pso/system/prs.cpp` | 2860 / 130 | 2858 / 130 | −2 | 1 | +1/−1 | **NO** | code |
| 5 | `src/pso/ui/TitleTextures.cpp` | 1889 / 70 | 1877 / 70 | −12 | 2 | +3/−3 | **NO** | code |
| 6 | `src/pso/ui/keyboard/SystemBootInit.cpp` | 13244 / 398 | 13209 / 398 | −35 | 6 | +11/−11 | **NO** | code |
| 7 | `src/pso/ui/frontend/TTitleScene.cpp` | 16340 / 388 | 16422 / 389 | +82 | 6 | +9/−8 | **NO** | code |
| 8 | `include/pso/ui/TTitleLogo.h` | 364 / 16 | 364 / 16 | 0 | 0 | +0/−0 | **YES** — byte-identical | identical |
| 9 | `include/pso/ui/frontend/TTitleScene.h` | 2157 / 62 | 2157 / 62 | 0 | 0 | +0/−0 | **YES** — byte-identical | identical |
| 10 | `config/GPOE8P/psov3/splits.txt` | 383477 / 10654 | 381064 / 10641 | −2413 | 31 | +207/−220 | **NO** | code (address/unit drift) |
| 11 | `src/pso/ui/TTitleMenu.cpp` | 5069 / 156 | 5051 / 157 | −18 | 4 | +15/−14 | **NO** | code |
| 12 | `src/pso/ui/frontend/TTitleBackground.cpp` | 4911 / 158 | 4946 / 159 | +35 | 4 | +6/−5 | **NO** | code |
| 13 | `src/pso/ui/frontend/TAdMultiPlyChrSelectGC.cpp` | 69411 / 1901 | 69209 / 1902 | −202 | 68 | +155/−154 | **NO** | code |
| 14 | `src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp` | 20321 / 545 | 20336 / 546 | +15 | 8 | +23/−22 | **NO** | code |
| 15 | `config/GPOE8P/psov3/linked_units.txt` | 61431 / 1788 | 59251 / 1784 | −2180 | 22 | +197/−201 | **NO** | code (folder moves, absorbed TUs) |
| 16 | `configure.py` | 158102 / 2143 | 160019 / 2182 | +1917 | 9 | +133/−94 | **NO** | code |
| 17 | `src/pso/network/TProtocol.cpp` | 65306 / 2272 | 55719 / 1885 | −9587 | 26 | +57/−444 | **NO** | code |
| 18 | `src/pso/boss/darkfalz/TBoss4DarkFalz_States.cpp` | 17603 / 517 | 17713 / 519 | +110 | 22 | +39/−37 | **NO** | code |
| 19 | `src/pso/enemy/wolf/TObjEneBm5Wolf.cpp` | 66010 / 1978 | 65075 / 1953 | −935 | 68 | +131/−156 | **NO** | code |

## 3. Content-inspection notes (per-file delta classification)

All hunks read in this session. "CODE" = hunks change executable/build semantics; "identical" = zero delta. No file is comments-only.

- **TObject.cpp** (hunks 3): comment-block rewritten (4→1 line); hand-written `__sinit_TObject_cpp` + `DestructorChain main_task_dtor_chain`/`end_of_render_root_dtor_chain`/`keyboard_task_object_dtor_chain` globals + `__register_global_object`/`__ct__`/`__dt__` shims + `#pragma suppress_init_code`/`#pragma no_static_dtors` + `#define TOBJECT_OUT_OF_LINE_HELPERS` + `#ifdef __MWERKS__` initializer block all removed; `pso/render/ChunkMaterialState.h`→`<ginja/ChunkMaterialState.h>`; `pso/render/ProjectedStripDraw.h`/`GinjaTextureMatrices.h`→`<ginja/…>`; `16`→`0x10` retype (`new THeap(0x7a000, 16)` → `0x10`). Code.
- **render_util.cpp** (hunks 5): TU merged with `render_util_head.cpp` + `RenderUtilData.cpp` (`#define RENDER_UTIL_CPP`; TU head now contains `calc_triangle_normal`, `calc_gx_tile_index`, `init_tev_swap`, `set_tev_swap_mode`, `set_tev_swap_channels`, tev tables, `#include "pso/render/RenderUtilHelpers.h"`); `RAD_TO_ANGLE`→`RADIANS_TO_ANGLE` (`AngleUnits.h`); `0x800`→`NJD_FST_UA` (3 sites); removal of hand-written out-of-line `sqrt_double` + `set_global_draw_flag_bits`/`restore_model_render_flags`/`restore_model_material_color`/`restore_chunk_polygon_masks`/`save_chunk_polygon_masks`/`save_model_material_color`/`save_model_render_flags`; header comment rewritten. Code.
- **PrsTextureLoad.cpp** (hunks 3): include moves `pso/render/GvmTextureArchive.h`→`<ginja/GvmTextureArchive.h>`, `Adxf.h`→`<cri/adx/Adxf.h>`, `TextureState.h`→`<ginja/TextureState.h>`, `TextureLoad.h`→`<ginja/TextureLoad.h>`; `0x1800`→`TEMPORARY_TEXTURE_COUNT * sizeof(NJS_TEXNAME)` (2 sites); `0x3800`→`TEMPORARY_TEXTURE_COUNT * 28`. Code.
- **prs.cpp** (hunks 1): `0x100`→`256` (`off = prs_read_src_byte() - 256;`). Code.
- **TitleTextures.cpp** (hunks 2): `pso/ui/window/ScreenQuadDraw.h`→`<ginja/ScreenQuadDraw.h>`; `3.2e+02f`→`320.0f` (2 sites). Code.
- **SystemBootInit.cpp** (hunks 6): include moves (`AdxUiBridge.h`→`<cri/adx/AdxUiBridge.h>`, `gjSystem.h`/`MatrixVector.h`/`DebugFont.h`/`ChunkMaterialState.h`/`ChunkModelDraw.h`→`<ginja/…>`); `0x2E4`→`740`; `0x600`→`1536`; `0x20`→`32`; `0x80`→`128`; `0x800`→`2048`; `0xC`→`12`. Code.
- **TTitleScene.cpp** (hunks 6): +`#include "ArrayCount.h"`; `i != 3`→`ARRAY_COUNT(transition_children)` (2 sites); `0x1E`→`30`; `0x4B0`→`1200`; `0x320`→`800`; `0x1E3`/`0x1E4`/`0x1E5`→`483`/`484`/`485`. Code.
- **TTitleLogo.h / TTitleScene.h** (hunks 0): byte-identical. DOL-invariant.
- **splits.txt** (hunks 31): `TBoss4DarkFalz_States.cpp` `.text` end `0x8004D8C8`→`0x8004D9A8`; `TObjEneBm5Wolf.cpp` `.text` end `0x800B8B00`→`0x800B8B08`; `TObjCGrass.cpp` `.text` start `0x800B8B00`→`0x800B8B08`; absorbed TUs `DarkFalzAccessors.cpp`, `render_util_head.cpp`, `RenderUtilData.cpp`, `packet_classes.cpp` dropped; `render_util.cpp` now spans `0x801412D0–0x80142770` (.text) / `0x8043F278–0x8043F2C8` (.rodata); `TProtocol.cpp` `.text` end `0x801DFF38`→`0x801E0C30` + `.ctors` `0x80433F94–0x80433F98` + `.bss` `0x80511DE8–0x80511ED0`; middleware folder moves (`runtime/…`, `adx/…`, `gcrna/…`, `ask/…`, `avetcp/…`, `keyboard/…`, `mcfs/…`, `ntinf/…`, `ntutl/…`). Code (address/unit drift — build-config, not source).
- **TTitleMenu.cpp** (hunks 4): include moves + `+#include "AngleUnits.h"`; `(-1e+01f)`→`-10.0f`; `182.04445f`→`DEGREES_TO_ANGLE`; `0xA`→`10`; `0xB`→`11`; `0xF`→`15`; `0xF`/`0x13`/`0x17`→`15`/`19`/`23`; `0x1B`/`0x1F`/`0x23`→`27`/`31`/`35`. Code.
- **TTitleBackground.cpp** (hunks 4): include moves + `+#include "ArrayCount.h"`; `0xC`→`12`; `i < 3`→`ARRAY_COUNT(ring_offsets)`; `0xD`→`13`. Code.
- **TAdMultiPlyChrSelectGC.cpp** (hunks 68): `+#include "ArrayCount.h"`; `0x80`→`128`; `0x1D`→`29`; `0x1F`→`31`; `0xC`→`12`; `0x19`→`25`; `0xB`→`11`; `0xA`→`10`; `0xE`→`14`; `0xF`→`15`; `0x1B`→`27`; `0x1A`→`26`; `0x1C`→`28`; `0x15`→`21`; `0x16`→`22`; `0x14`→`20`; `0x18`→`24`; `0x12`→`18`; `0x13`→`19`; `0x11`→`17`; `0x17`→`23`; `0x1D`→`29`; `0x20`→`32`; `0x26`→`38`; `0x21`→`33`; `0x1F`→`31`; `0x1E`→`30`; `0x23`→`35`; `0x22`→`34`; `0x25`→`37`; `0x24`→`36`; `0x1C`→`28`. Code (hex→decimal literal retype across the file).
- **TAdMultiChgGameModeGC_Scenes.cpp** (hunks 8): include moves + `+#include "AngleUnits.h"`; `0x1A`→`26`; `0x19`→`25`; `0x18`→`24`; `0x17`→`23`; `0x15`→`21`; `0x14`→`20`; `0x11`→`17`; `0x10`→`16`; `0xF`→`15`; `0xE`→`14`; `0xD`→`13`; `0xC`→`12`; `0xB`→`11`; `0xA`→`10`; `0x80`→`128`; `0x1555`→`ANGLE_DEGREES(30)`; `controller_stuff()`→`update_controller_input()`; `0x1C`→`28`. Code.
- **linked_units.txt** (hunks 22): middleware folder moves — `musyx/runtime/*`→`runtime/*`; `pso/audio/AdxEncoder.cpp`→`adx/AdxEncoder.cpp`; `pso/audio/GcrnaError.cpp`→`gcrna/GcrnaError.cpp`; `pso/audio/GcrnaStream.cpp`→`gcrna/GcrnaStream.cpp`; `pso/effect/particle/ParticleStrip.cpp`→`ParticleStrip.c`; `pso/render/ProjectedColorDraw.cpp`→`ProjectedColorDraw.c`; `pso/network/NetDispatcher.c`→`NetDispatcher.c`; `pso/enemy/berura/ChunkModelNodeCallback.cpp`→`ChunkModelNodeCallback.c`; `pso/math/MatrixTransforms.cpp`→`MatrixTransforms.c`; `pso/math/MatrixVector.cpp`→`MatrixVector.c`; `pso/system/save/McFsGc.cpp`→`McFsGc.cpp`; `pso/quest/QuestDownloadAramFile.cpp`→`AskAramFile.cpp`; `pso/boss/darkfalz/DarkFalzAccessors.cpp` dropped (absorbed into TBoss4DarkFalz_States.cpp). Code (folder moves + absorbed TUs).
- **configure.py** (hunks 9): +`MIDDLEWARE_FOLDERS = ("musyx", "cri", "ginja", "ask", "keyboard", "mcfs", "ntinf", "avetcp", "eth", "modem", "ntutl")`; +`-i middleware/<folder>/include` in `cflags_pso`; +`"-sym on"` in `cflags_pso` (#432); dropped `packet_classes.cpp` and `render_util_head.cpp` from `GAME_EXCEPTIONS`. Code.
- **TProtocol.cpp** (hunks 26): +`#define TPROTOCOL_CPP`; packet_classes.cpp bodies absorbed (`#include "pso/network/TProtocolPacketHelpers.h"`, `#include "pso/network/TProtocolHelpers.h"`, `#include "ArrayCount.h"`); `i < 8`→`ARRAY_COUNT(pkt.values)`; `char message[0x80]`→`char message[128]`. Code.
- **TBoss4DarkFalz_States.cpp** (hunks 22): +`#define TBOSS4DARKFALZ_STATES_CPP`; `pso/system/MatrixStack.h`→`<ginja/MatrixStack.h>`; `+#include "ArrayCount.h"`; `0x1BC`→`444`; `0xA`→`10`. Code.
- **TObjEneBm5Wolf.cpp** (hunks 68): +`#define TOBJENEBM5WOLF_CPP`; `pso/enemy/berura/ChunkModelNodeCallback.h`→`<ginja/ChunkModelNodeCallback.h>`; `pso/render/ChunkModelDraw.h`→`<ginja/ChunkModelDraw.h>`; `pso/math/MatrixReflect.h`/`MatrixTransforms.h`/`AngleLookup.h`→`<ginja/…>`; `pso/math/AngleUnits.h`→`"AngleUnits.h"`; `pso/render/DebugFont.h`→`<ginja/DebugFont.h>`; `pso/system/MatrixStack.h`→`<ginja/MatrixStack.h>`; `+#include "pso/enemy/wolf/TObjEneBm5WolfHelpers.h"`. Code.

## 4. OPEN rows (not decided this lane)

| row | why |
|---|---|
| `symbols.txt` | doc names it as a bare filename; TWO matches in DECOMP (`config/GPOE8P/symbols.txt`, `config/GPOE8P/psov3/symbols.txt`) — ambiguous, not included. Not byte-diffed. |
| `config.yml` | doc names it as a bare filename; TWO matches (`config/GPOE8P/config.yml`, `config/GPOE8P/psov3/config.yml`) — ambiguous, not included. |
| `make/ninja/run.s` | doc token is `make/ninja/run.sh` (build machinery, not an era source file); excluded. |
| `render_util_head.cpp` / `RenderUtilData.cpp` / `packet_classes.cpp` / `DarkFalzAccessors.cpp` | path-dead at HEAD (absorbed into `render_util.cpp` / `TProtocol.cpp` / `TBoss4DarkFalz_States.cpp`); era=yes, head=NO — listed in §5. |
| `TWindowCtrlMain.cpp`, `TWindowBase.cpp`, `text_803DD5E0.cpp`, `TLobby_80228154.cpp`, `TGStream.cpp`, `TScreenFadeController.cpp`, `TObjPlayer_8023E480.cpp`, `CxxRuntime.h` | doc-named bare filenames; all are 6b38b53837-era cites explicitly marked PIN-BOUND in p3-432-delta-1.md §5 (pre-existing stale-by-pin, not 8369a016f cites) — excluded from the 8369a016f→HEAD table. Not byte-diffed. |

## 5. Path-dead at HEAD (era=yes, head=NO) — #432/#433 absorbed/moved

| era path | HEAD fate |
|---|---|
| `src/pso/boss/darkfalz/DarkFalzAccessors.cpp` | absorbed into `src/pso/boss/darkfalz/TBoss4DarkFalz_States.cpp` (#432) |
| `src/pso/network/protocol/packet_classes.cpp` | absorbed into `src/pso/network/TProtocol.cpp` (#432) |
| `src/pso/render/render_util_head.cpp` | absorbed into `src/pso/render/render_util.cpp` (#432) |
| `src/pso/render/RenderUtilData.cpp` | absorbed into `src/pso/render/render_util.cpp` (#432) |
| `src/pso/network/NetDispatcher.c` | moved → `middleware/avetcp/src/NetDispatcher.c` (#433) |
| `src/pso/math/MatrixTransforms.cpp` | moved → `middleware/ginja/src/MatrixTransforms.c` (#433) |
| `src/pso/math/MatrixVector.cpp` | moved → `middleware/ginja/src/MatrixVector.c` (#433) |
| `src/pso/system/save/McFsGc.cpp` | moved → `middleware/mcfs/src/McFsGc.cpp` (#433) |
| `src/pso/quest/QuestDownloadAramFile.cpp` | moved → `middleware/ask/src/AskAramFile.cpp` (#433) |
| `src/pso/enemy/berura/ChunkModelNodeCallback.cpp` | moved → `middleware/ginja/src/ChunkModelNodeCallback.c` (#433) |
| `src/pso/render/ProjectedColorDraw.cpp` | moved → `middleware/ginja/src/ProjectedColorDraw.c` (#433) |
| `src/pso/effect/particle/ParticleStrip.cpp` | moved → `middleware/ginja/src/ParticleStrip.c` (#433) |
| `include/pso/render/RenderUtilHelpers.h` | NEW at HEAD (not era) — absorbed-TU helper header; era=NO. |

## 6. Discipline + stamp

ZERO-BUILD: no make/ninja/run.sh/preview/binary; python stdlib + object-level git reads + `cmp`/`diff` only. No tracked file edited except this doc. No `-A`, no amend, no push, no kanban, no upstream writes. Submodule gitlink untouched (`ls-tree` verified: `160000 commit 8369a016f…`). Disc paths never printed. Identity: Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-fork-parity-3.md (1 file).

**Dirt disclosure:** at write-step, METAL worktree shows six `host/` quarantine files modified (never touched by this lane) + untracked `build/`/`scratch/` left alone; `docs/p3-seq6-erratum-1.md` staged by a sibling lane (left in index as found); nothing staged by this lane. Sibling staged doc left in index — explicit-pathspec add of this doc only.
