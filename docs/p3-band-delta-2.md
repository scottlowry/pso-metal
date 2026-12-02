# P3-BAND-DELTA-2 — next-band delta census: what upstream pso-decomp master carries past the held pin 8369a016f (ZERO-BUILD, read-only, increments p3-433-census-1)

**Lane:** pso-metal zero-build re-pin census lane, band-delta annex. Submodule gitlink stays `8369a016f5f2ca900945c77e2c43a31989e13975`; checkout + gitlink untouched; object-level reads only in the nested upstream checkout (`git fetch origin` + `git log`/`git diff`/`git show` — all read-only, no merge, no branch, no push, no build). Inherited authority: `docs/p3-433-census-1.md` (HOLD-STILL-STRONGER, 26-file overlap = the anchor surface — **not re-derived, incremented**). No pso-metal file edited except this doc. Identity: Scott Lowry <Scott@ScottLowry.net>.

## 0. Band facts (same-turn, live)

- origin/master tip: **`4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`** (stationary since intake; `git fetch origin` no-op).
- Band `8369a016f..origin/master` = **5 commits**: `da80bba99` (#430, 1255 files), `18f1dbc14d` (#431, 321 files), `d44ffc834` (README.md), `6b6be080c` (README.md), `4792e06d5` (LICENSE).
- Net band: **1329 files, +20,672 / −19,211** — 1323 M + 6 A, zero renames, zero deletes (`git diff -M --name-status`).
- New headers: `include/pso/item/Meseta.h`, `include/pso/math/IntLimits.h`, `include/pso/object/base/EntityId.h`, `include/pso/system/ArrayCount.h`, `include/pso/system/FourCC.h`. New tool: `tools/sym_sync.py`.
- `linked_units.txt`, `splits.txt`: **0 changed lines** (byte-identical pin→tip).

## 1. Movers-on-anchor table (26-file overlap set, `comm -12` on #432 vs #433 diffs)

The 26 overlap files (from the 433 census §3, re-derived same-turn via `git diff --name-only 4792e06d5a..908a104e50a75e5ff15307d2b176ebece8407d53` ∩ `4792e06d5a..b2fea7a5b777f3151a38cd6bf65f53481d49f244`). "Movers" = the 2 substantive band commits; README/LICENSE commits touch 0 overlap files.

| overlap file | #430 (da80bba99) | #431 (18f1dbc14d) |
|---|---|---|
| config/GPOE8P/psov3/config.yml | no | **M** (force_active re-derivation, −908/+16) |
| config/GPOE8P/psov3/symbols.txt | **M** (21 rename pairs, 42 lines) | **M** (re-derivation, +780/−454) |
| include/pso/network/TLobby.h | **M** | **M** |
| src/pso/boss/darkfalz/TBoss4DarkFalz_States.cpp | **M** | **M** |
| src/pso/enemy/gibon/TObjEneBm5GibonU.cpp | **M** | **M** |
| src/pso/enemy/panarms/TObjEnePanBARA.cpp | **M** | **M** |
| src/pso/enemy/panarms/TObjEnePanarms.cpp | **M** | **M** |
| src/pso/enemy/wolf/TObjEneBm5Wolf.cpp | **M** | **M** |
| src/pso/item/TItem.cpp | **M** | **M** |
| src/pso/map/CsnQuery.cpp | **M** | no |
| src/pso/network/GuildCardRecord.cpp | **M** | **M** |
| src/pso/network/TLobby.cpp | **M** | **M** |
| src/pso/npc/TNpcPlayer.cpp | **M** | no |
| src/pso/object/ambient/TObjCGrass.cpp | **M** | no |
| src/pso/object/lobby/LobbyGoGoBall.cpp | **M** | no |
| src/pso/player/TObjPlayer.cpp | **M** | **M** |
| src/pso/render/render_util.cpp | **M** | no |
| src/pso/system/scene/OfflineGameScene.cpp | **M** | **M** |
| src/pso/system/task/TObject.cpp | **M** | no |
| src/pso/ui/hud/TMainCursor.cpp | **M** | **M** |
| config/GPOE8P/psov3/linked_units.txt | no | no |
| config/GPOE8P/psov3/splits.txt | no | no |
| configure.py | no | no |
| docs/architecture.md | no | no |
| src/pso/object/base/TObjMotion.cpp | no | no |
| tools/link_units.py | no | no |

**20 of 26 overlap files touched by the band; 6 untouched** (linked_units.txt, splits.txt, configure.py, docs/architecture.md, TObjMotion.cpp, tools/link_units.py). The two anchor-cited source homes are both #430-touched and neither is #431-touched: **TObject.cpp** (2-line literal retype, `new THeap(0x7a000, 16)` → `0x10`, 0 net line shift, all 4 sig anchors count=1 at identical lines :280/:506/:572/:641) and **render_util.cpp** (−1 net line: `#define RAD_TO_ANGLE` removed, `#include "pso/math/AngleUnits.h"` added; `RAD_TO_ANGLE`→`RADIANS_TO_ANGLE`; `0x800`→`NJD_FST_UA`; `set_cull_none` :38→:37, GXSetCullMode sig count=1). Note the two anchor homes are also 2 of the 5 #432∩#433 merge-conflict files (TObject.cpp is a hard conflict; render_util.cpp auto-merges).

## 2. symbols.txt rows we consume — per-mover check

Docs cite rows as same-turn authority (`boot-spine.md`, `p2-rd-input-1.md`, `p2-f8-g3-spec-1.md`, `p2-f8-g5-spec-1.md`, `p2-hg3-rungprep-1/2.md`, `p2-hg3-284prep-1.md`, `p3-286flip-1.md`, `p3-285flip-1.md`, `p3-anchor-audit-2.md`, `p2-memcard-1.md`, `p2-an4-triage.md`, `p2-f8-g34-settle-1.md`). Verified same-turn at pin vs tip:

| row (pin) | symbol | pin | tip | changed? |
|---|---|---|---|---|
| :2 | `__start` | `.init:0x8000C040` size 0x138 | identical | no |
| :918 | `get_global_state__23TAdSinglePlyChrSelectGCFv` | `.text:0x8001ED80` size 0x8 | identical | no |
| :8678 | `end_render_forward__Fv` | `.text:0x80145508` size 0x20 | identical | no |
| :8680 | `draw_menu_font_string__FPCclUlfff` | `.text:0x8014556C` size 0x1C0 | identical | no |
| :8681 | `draw_menu_text_scaled__FfffPCcUl` | `.text:0x8014572C` size 0x24 | identical | no |
| :8682 | `draw_menu_text__FffPCcUl` | `.text:0x80145750` size 0x28 | identical | no |
| :8683 | `draw_menu_font_string_white` | `.text:0x80145778` size 0x2C | identical | no |
| :20883 | `get_global_state__22TAdMultiPlyChrSelectGCFv` | `.text:0x802E0100` size 0x8 | identical | no |
| :22048 | `get_global_state__16TAdChrSelBSlotGCFv` | `.text:0x803100EC` size 0x8 | identical | no |
| :22585 | `run_task__14TAdScrollWinGCFv` | `.text:0x80327544` size 0x154 | identical | no |
| :22587 | `__ct__14TAdScrollWinGCFP7TObjectlPCc` | `.text:0x80327710` size 0x134 | identical | no |
| :46364 (pin) | `controller_input_state` | `.bss:0x8050E208` size 0x1B0 | **content identical**, **line :46690** (+326) | line-shift only |

#430's 21 rename pairs (`get_flag_b4__9TObjEneDDFv`→`test_motion_held`, `send_6x7c_reset__10TChallengeFv`→`send_6x7c_request_all_records`, `is_flag_b0_4__10TObjPlayerFv`→`test_motion_blending`, `is_lobby_floor_15__15TFontSmallLobbyFv`→`is_current_area_lobby`, `check_stat_flag_41c`→`mark_meseta_clamped`, `check_flag_at_41c`→`mark_exp_clamped`, `set_flag_41c_bit1`→`mark_level_clamped`, `clamp_stat_41c`→`mark_stat_clamped`, `check_flag_04000000`→`check_flag_400000`, `run_if_flag_10`→`follow_target_if_motion_held`, `apply_damage_and_reset`→`clear_override_speed_and_velocity`, `reset_and_flag`→`clear_velocity_and_override_speed`, `set_field_d4_and_flag_200`→`set_override_blend_speed`, `set_bit1_at_40`→`clear_ready_flag`, `update_ready`→`set_ready_flag`, `check_flag_at_40`→`clear_donated`, `set_flag_40_bit5`→`set_donated`, `check_flag_24576`→`test_action_6000`, `test_flag_16`→`test_action_10`, `is_state_1f__14TBoss6PlotFalz`→`is_in_olga_flow_area`, `camera_offset_index_table__12TBoss8Dragon`→`part_stat_param_ids`) — **none of our consumed symbols** (verified against the doc-cited names). #431's symbols.txt re-derivation (+780/−454) shifts line numbers only; no consumed row's name/address/size/type changes.

**Errata note (pre-existing):** `p2-rd-input-1.md` cites `controller_input_state` at `symbols.txt:46358` — that line is `gogo_ball_team_scores` even at the pin (correct row: pin :46364, tip :46690). Not a band regression; carried here, not re-written.

## 3. Units our port links — per-mover check

link.mk/bringup.mk era TUs (link.mk ERA_RULE ×3 + memory.o + move_data_glue + prs_glue + prs_fade_glue; bringup.mk MEMORY_SRC/LOBBY_SRC/GVR_SRC/GINTH_SRC/L6_DEPS; generator `F()`/`SRC` inputs — 53 distinct era paths). Per-mover touch:

| unit (link.mk / bringup.mk cite) | #430 | #431 |
|---|---|---|
| `system/memory.cpp` (MEMORY_SRC, link.mk:95) | no | no |
| `system/MemoryMove.cpp` (LOBBY_SRC, move_data_glue) | no | no |
| `system/MiddlewareInterruptLock.cpp` (ERA_RULE) | no | no |
| `system/DiscDirectory.cpp` (ERA_RULE) | no | no |
| `system/StringCharTable.cpp` (ERA_RULE) | no | no |
| `system/THeap.cpp` (THEAP_SRC) | no | no |
| `system/prs.cpp` (prs_glue) | **M** | no |
| `system/TScreenFadeController.cpp` (prs_fade_glue) | **M** | no |
| `system/ControllerInput.cpp` (pump CIS + l7 ctrl) | **M** | **M** |
| `system/AsyncFileRead.cpp` (l7 afr) | **M** | no |
| `system/TGStream.cpp` (l7 tgs) | **M** | **M** |
| `system/MallocLoadFilePrc.cpp` (l7 lobby) | **M** | **M** |
| `system/MatrixStack.cpp` (GVR_SRC) | **M** | **M** |
| `system/task/TObject.cpp` (l7/l8/tobj anchor) | **M** | no |
| `render/render_util.cpp` (l7 ru anchor) | **M** | no |
| `render/ChunkMaterialState.cpp` (CMS_SRC) | **M** | **M** |
| `render/TextureLoad.cpp` (L6_DEPS) | **M** | **M** |
| `ui/keyboard/SystemBootInit.cpp` (l7/l8/logo) | **M** | no |
| `ui/TLogo.cpp` (l7/l8/logo) | **M** | **M** |
| `ui/font/TFontSmallTask.cpp` (l8/l9) | **M** | **M** |
| `ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.cpp` (l9 chs) | **M** | **M** |
| `ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp` (l9 mfcg) | **M** | **M** |

**37/53 linked-input units touched by #430; 15/53 by #431.** The 7 link.mk/bringup.mk-hard-linked era TUs (memory, MemoryMove, MiddlewareInterruptLock, DiscDirectory, StringCharTable, THeap, TObject/render_util anchor homes): 5 are clean (memory, MemoryMove, MiddlewareInterruptLock, DiscDirectory, StringCharTable, THeap); prs.cpp and TScreenFadeController.cpp move via #430 only; the 2 anchor homes move via #430 only.

## 4. Verdict rows

- **HOLD — do NOT re-pin to 4792e06d5a now.** Inherited from p3-433-census-1 (HOLD-STILL-STRONGER) and p3-repin-431-1 (HOLD); this band-delta confirms it rather than superseding it. Driving rows:
  1. **Anchor surface drift** — both anchor homes (TObject.cpp, render_util.cpp) are touched by #430 (literal retypes + −1 net line on render_util.cpp, `set_cull_none` :38→:37); the l7/l8/tobj slice anchors still count=1 but every line-cite and queued sheet is stale-by-gitlink.
  2. **37/53 linked-input units move in-band** (#430) — every one of the six generators has partial-to-total input drift (p3-repin-431-1 §2); guard re-verification cannot be certified zero-build.
  3. **15 distinct queued-sheet cited blobs moved** (p3-repin-431-1 §3: 426-4 7, 426-5 5, t23/t45 TTitleScene, brand-knob 2 incl. TitleBackground +1 line-shift at :7) — sheets as written bake stale fnv/line cites.
  4. **#432 and #433 both OPEN, base == tip, 5 content conflicts** (TObject.cpp among them) — the bump target changes the moment either merges; TObject.cpp is the anchor-critical conflict file.
  5. **symbols.txt line-number drift** (+326 lines for `controller_input_state`; consumed rows' content unchanged but line cites in docs are stale at tip) — any bump must re-resolve line-cited rows at seat.
  - GO_REPIN-SAFE-SET is NOT warranted: the band does not isolate a safe subset; it is maximal-width content churn across the anchor surface.
- **Pin stays HELD @8369a016f.** Bump is gated on: v7/v8 seat batch green at 8369a016f first → #432/#433 land-or-die → bump ONCE to the post-merge tip with full run.sh, never concurrent with the seat lane.
- **No local impact**: nothing moves locally; pso-metal builds against the held pin; every band-introduced change lives upstream (`libs/` re-home is #433, not the band).

## 5. Errata rows (emitted, not carried silently)

1. `p2-rd-input-1.md` cites `controller_input_state` at `symbols.txt:46358` — stale even at the pin (correct: :46364 pin / :46690 tip). Not a band regression.
2. `render_util.cpp` pinbump-1 errata row ":39→:37" — current fact at the band tip: :38 (pin) → :37 (tip), −1 net line; re-grep at seat.
3. `p3-repin-431-1.md` §2 already documents the full-band per-generator input-move table (4/4, 6/10, 4/4, 11/13, 4/4, 6/8) — this doc increments it with the anchor-surface focus; do not double-count.
4. The 26-file overlap set was re-derived same-turn via `comm -12` on the #432 and #433 diffs (26 files; 20 touched by the band, 6 untouched — linked_units.txt, splits.txt, configure.py, docs/architecture.md, TObjMotion.cpp, tools/link_units.py). The census doc's own conflict-file list is consistent: of the 5 conflict files, TObject.cpp, render_util.cpp are anchor homes; CsnQuery.cpp and TObjEneBm5Wolf.cpp are #430-touched; config.yml is #431-touched; docs/architecture.md is untouched by the band.

## 6. Discipline + stamp

ZERO-BUILD: no make/ninja/run.sh/preview/binary; python stdlib + object-level git reads only; no gh writes. No tracked file edited except this doc. No `-A`, no amend, no push, no kanban. Submodule checkout + gitlink untouched (never checked out/switched in the nested checkout; one object-store fetch this lane). Disc paths never printed; local_assets path-class only. Identity: Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-band-delta-2.md (1 file).
