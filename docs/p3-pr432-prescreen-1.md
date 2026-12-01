# P3-PR432-PRESCREEN-1 — deep pre-screen of upstream PR #432 against OUR anchor surface (ZERO-BUILD, read-only, no adoption)

Lane: standing upstream open-PR pre-screen class. PR #432 (Elias843) "Build the game code with -sym on and let the compiler generate the static initializers" — OPEN, mergeable_state clean, base `4792e06d5a` (== census candidate tip), head `908a104e50a75e5ff15307d2b176ebece8407d53`, 65 files, +1452/−1604. All pso-decomp reads object-level (`git diff 4792e06d5a..908a104e5`, `git grep` on shas, `gh api`); no checkout, no upstream write of any kind. Submodule untouched @ `8369a016f`. Baseline: `docs/p3-repin-431-1.md` census of band `8369a016f..4792e06d5a`.

## 1) Per-file table — 65 files × anchor-home mapping

Generators located at HEAD: `host/bringup/gen_ladder6_slices.py`, `gen_ladder7_runframe.py`, `gen_ladder8_walk.py`, `gen_ladder9_trial.py`, `host/gx/dl/gen_ladder6_logo.py`, `host/input/gen_input_pump.py`; consumption = their `F()` era-path tables only. Class codes: **A7/A8** = live generator era input; **A7-H/VANISH** = header/split of an A7 home; **CC** = change-class home (static-init machinery); **CFG** = upstream link metadata/tooling, not in our anchor surface; **NA** = non-anchor source (helper extraction / decl moves in enemy/item/map/network/npc/player/scene/boss/ui units); **WATCH/DOC**.

| File | ± | Anchor-home class |
|---|---|---|
| `config/GPOE8P/psov3/config.yml` | 19 | CFG — __sinit_*__Fv force_active removals, dtor_chain data removals, copy_*-> __as__ renames; no consumption |
| `config/GPOE8P/psov3/linked_units.txt` | 3 | CFG — 3 units delinked; upstream link surface only |
| `config/GPOE8P/psov3/splits.txt` | 20 | CFG — render_util/DarkFalz text/rodata spans merged |
| `config/GPOE8P/psov3/symbols.txt` | 96 | CC — 32 sinit/dtor lines: __sinit_X_cpp__Fv -> __sinit_X_cpp scope:local renames; 0 __sinit cites in host/ surface |
| `configure.py` | 9 | CFG — -sym flag wiring |
| `docs/architecture.md` | 6 | DOC |
| `.../boss/darkfalz/TBoss4DarkFalz_StatesHelpers.h` | 19 | NA |
| `include/pso/enemy/gibon/TObjEneBm5GibonU.h` | 14 | NA |
| `include/pso/enemy/panarms/TObjEnePanBARAHelpers.h` | 71 | NA |
| `include/pso/enemy/panarms/TObjEnePanarmsHelpers.h` | 46 | NA |
| `include/pso/enemy/wolf/TObjEneBm5Wolf.h` | 14 | NA |
| `include/pso/enemy/wolf/TObjEneBm5WolfHelpers.h` | 18 | NA |
| `include/pso/item/TItemHelpers.h` | 197 | NA |
| `include/pso/map/CsnGroundQuery.h` | 3 | NA |
| `include/pso/map/CsnQuery.h` | 3 | NA |
| `include/pso/map/CsnQueryHelpers.h` | 48 | NA |
| `include/pso/network/GuildCardRecord.h` | 7 | NA |
| `include/pso/network/GuildCardRecordHelpers.h` | 35 | NA |
| `include/pso/network/TLobby.h` | 7 | NA |
| `include/pso/network/TLobbyHelperDecls.h` | 26 | NA |
| `include/pso/network/TLobbyHelpers.h` | 283 | NA |
| `include/pso/network/TPlyJoinLobbyEntry.h` | 15 | NA |
| `include/pso/network/TradeItemEntry.h` | 5 | NA |
| `include/pso/network/protocol/packet_classes.h` | 7 | NA |
| `include/pso/network/protocol/subcmd_6x.h` | 5 | NA |
| `include/pso/npc/TNpcPlayerHelpers.h` | 233 | NA |
| `include/pso/object/base/TDrawableModel.h` | 2 | NA |
| `include/pso/player/PlayerCommands.h` | 5 | NA |
| `include/pso/player/TPlyCharData.h` | 9 | NA |
| `include/pso/player/TPlyDispConfig.h` | 2 | NA |
| `include/pso/player/TPlyGuildCardTag.h` | 18 | NA |
| `include/pso/render/RenderUtilHelpers.h` | 65 | WATCH — new render decl home; not yet in any F() table |
| `include/pso/render/render_util.h` | 4 | A7-H — decl-side of ladder7 home; -4 decls |
| `include/pso/system/CxxRuntime.h` | 22 | CC — static-init class home; 0 generator/brings consumed; __register_global_object/__construct_array/__destroy_arr decls deleted, __copy kept |
| `include/pso/system/data/FlagWord.h` | 7 | NA |
| `include/pso/system/scene/OfflineGameSceneHelpers.h` | 35 | NA |
| `include/pso/system/task/TMainTask.h` | 9 | CC — hand-written sinit extern block deleted; 0 header consumption by generators |
| `include/pso/system/task/TObject.h` | 5 | CC — comment-only; __ct__7TObjectFP7TObject/__dt__ externs KEPT (ladder3-style cites survive) |
| `src/pso/boss/darkfalz/TBoss4DarkFalz_States.cpp` | 5 | NA |
| `src/pso/enemy/gibon/TObjEneBm5GibonU.cpp` | 28 | NA |
| `src/pso/enemy/panarms/TObjEnePanBARA.cpp` | 122 | NA |
| `src/pso/enemy/panarms/TObjEnePanarms.cpp` | 91 | NA |
| `src/pso/enemy/wolf/TObjEneBm5Wolf.cpp` | 30 | NA |
| `src/pso/item/TItem.cpp` | 203 | NA |
| `src/pso/map/CsnQuery.cpp` | 53 | NA |
| `src/pso/network/GuildCardRecord.cpp` | 40 | NA |
| `src/pso/network/TLobby.cpp` | 345 | NA |
| `src/pso/network/TProtocol.cpp` | 19 | NA |
| `src/pso/network/TradeItemList.cpp` | 5 | NA |
| `src/pso/npc/TNpcPlayer.cpp` | 242 | NA |
| `src/pso/object/ambient/TObjCGrass.cpp` | 3 | NA |
| `src/pso/object/base/TObjMotion.cpp` | 4 | NA |
| `src/pso/object/lobby/LobbyGoGoBall.cpp` | 3 | NA |
| `src/pso/player/PlayerCharacterRecord.cpp` | 6 | NA |
| `src/pso/player/TObjPlayer.cpp` | 12 | NA |
| `src/pso/player/TPlyCharData.cpp` | 17 | NA |
| `src/pso/player/TPlyDispConfigSmth.cpp` | 2 | NA |
| `src/pso/render/RenderUtilData.cpp` | 9 | A7-VANISH — split deleted; 0 host cites |
| `src/pso/render/render_util.cpp` | 129 | A7 — gen_ladder7 `ru` (set_cull_none :39 slice); head merge absorbs render_util_head.cpp: restructuring at :1-25 and :455+ |
| `src/pso/render/render_util_head.cpp` | 78 | A7-VANISH — split deleted into render_util.cpp; 0 host cites (docs/p2-* only) |
| `src/pso/system/scene/OfflineGameScene.cpp` | 42 | NA |
| `src/pso/system/task/TObject.cpp` | 42 | A7+A8 — gen_ladder7 `tobj` (7 TMainTask slices, :283-290/:491-505/:505/:533/:575-594/:640-642) + gen_ladder8 dlc slice; all bodies byte-kept, -40-line head shift rots every cite |
| `src/pso/ui/hud/TMainCursor.cpp` | 2 | NA |
| `tools/link_units.py` | 42 | CFG — upstream tooling |
| `tools/mwcc_parts.py` | 90 | CFG — upstream tooling |

Intersection with live anchor surface = exactly **2 consumed era inputs** (`TObject.cpp`, `render_util.cpp`, both gen_ladder7; `TObject.cpp` also gen_ladder8) + 2 vanished splits + header-side decls. No gen_ladder6_slices/-logo, -9, -input_pump, bringup prelude, or hg3-seam consumed file is touched. No queued sheet (426-4/426-5, l7p4-refix, rc-intake, t23/t45, brand-knob/-intake, a3fix, t6a) cites any of the 65 files (grep at HEAD: zero hits).

## 2) `-sym` / compiler-generated-static-init change class vs OUR link surface

What #432 moves/renames: (a) `__sinit_X_cpp__Fv` → `__sinit_X_cpp` (`scope:local`) — 11 renames in symbols.txt, 5 `__sinit_*__Fv` force_active entries deleted (TItem, TLobby, CsnQuery, TObjEneBm5Wolf, TObjEneBm5GibonU); (b) 11 hand-written dtor-chain data symbols deleted (`main_task_dtor_chain`, `end_of_render_root_dtor_chain`, `keyboard_task_object_dtor_chain`, wolf/gibon/npc/lobby variants); (c) `CxxRuntime.h` drops `__register_global_object`/`__construct_array`/`__destroy_arr` decls (keeps `__copy`); (d) `TMainTask.h` drops `__ct__9TMainTaskFv`/`__dt__9TMainTaskFv` extern-C block; (e) hand-written copy fns renamed to compiler `__as__` (TPlyDispConfigSmth, TPlyJoinLobbyEntry); (f) render_util split consolidation (linked_units −3).

What OUR link surface actually cites (grep `host/` at HEAD): `__sinit` **0**, `dtor_chain` **0**, `__register_global_object`/`__construct_array`/`__destroy_arr` **0**, `CxxRuntime` **0**, `__ct__9TMainTaskFv` **0**; surviving externs `__ct__7TObjectFP7TObject`/`__dt__7TObjectFv` are KEPT by #432 (ladder3_test-style `__ct__` era-text cites unaffected); `render_pass = 1` era-init (ladder7_seam.cpp:81 → TObject.cpp:25) survives verbatim, line cite shifts; the five `extern "C" void *mem_alloc(u32)` cites (hg3_walk_seam:62, hg3_trial_seam:53, hg3_heap_supply:45, f7_language:83, font_test:1232) — **`mem_alloc` is absent tree-wide at 8369a016f, 4792e06d5a AND 908a104e5** (git grep: zero homes at all three), i.e. the seat-STOP-3 allocator breakage is pre-existing band/pin debt owned by the v8 successor, NOT introduced or fixed by #432. Net symbol-surface delta to us: **zero renamed/deleted linker names consumed**.

Body-vs-cite: #432's TObject.cpp hunks live entirely in old lines 1–87 (net −40); every sliced TMainTask method body (:283-290, :491-505, :505, :533, :575-594, :640-642) is byte-identical, cite lines shift −40. render_util.cpp restructures :1-25 and :455+ around the head merge; the `set_cull_none` single-line slice survives signature-anchored. Generator slices are signature-anchored (`slice_fn`/`slice_line`) with exact-line guards + fnv manifests re-pinned wholesale on any bump — #432 adds 2 inputs to that wave, no body retypes.

## 3) Verdict rows — NEXT pin target

Baseline (census 431): bump to `4792e06d5a` alone costs a full re-anchor wave: 6/6 generators' era inputs move (35 moved-input re-verifies: input_pump 4/4, l6_slices 6/10, l6_logo 4/4, l7 11/13, l8 4/4, l9 6/8), 6 manifests wholesale re-pin, 15 distinct queued-sheet blob cites retype (incl. TitleBackground +1 line-shift), 1 full run.sh seat event.

| Option | Files our sheets/generators must re-cite | Seat events | Notes |
|---|---|---|---|
| Bump-to-`4792e06d5a` now (post-seat), #432 merges hours–days later | Wave 1 = census baseline (35 inputs + 15 blobs + 6 manifests); Wave 2 on #432 land = +2 A7 inputs re-verify (TObject.cpp −40-line shift hits 7 ladder7 + 1 ladder8 slice cites; render_util restructure), 6 manifests re-pin AGAIN, every fnv/line cite baked in wave 1 for those blobs stale AGAIN | 2× full run.sh | SOP "never bounce through intermediate tips" violated by construction: base == tip means #432 lands ON our new pin; CI velocity says same-day |
| Wait for #432 land-or-die, bump ONCE to then-current tip | Single wave = census baseline (same 35 inputs + 15 blobs + 6 manifests); #432's delta folds in at zero extra generator count (TObject/render_util already band-moved — one version re-verified instead of two); +65-file band growth only if other PRs merge meanwhile (README/LICENSE-class churn is cheap) | 1× full run.sh | Cost of waiting ≈ hours, not days: #430 merged 01:21Z, #431 05:13Z, #432 filed 13:48Z same day; Elias843 has 73 merged PRs, #426/427/428/430 all same-day |

If #432 **dies** instead: bump straight to `4792e06d5a` — census 431 §5 verdict row already covers that world; this pre-screen shows its re-anchor cost is the baseline, minus nothing we'd have paid twice.

## 4) Risk note — conflict with zeroz41's cleanup trajectory

LOW conflict; #432 IS the trajectory. Evidence (comments only, read via gh api; nothing posted): sole PR comment = CI bot — **Build + DOL SHA-1 ✅, no regressions ✅, linked units still link ✅, symbols.txt follows source ✅**, matched/complete bytes+functions Δ0, linked units 1786→1783, 21 renamed functions, **0 regressions**, repo debt 2,886→2,798 (−88) with hand-written static initializers **11→0** — exactly zeroz41's stated debt classes (#424 "cleanup specific debt items", #429/#430/#431 same-day merges). Zero human review comments, zero change requests, mergeable_state clean, base == current tip. Divergence watch: the one class zeroz41 could stall on is build-flag-wide churn (configure.py `-sym` wiring touches every unit's compile), but his own #419 ("Make the sources link in the host port") and #424 are the same structural class. Risk of #432 rebase-drift: nil while nothing merges on top; if a new band opens before #432 lands, this doc's rows promote to merge-truth per SOP 7.

## Verdict

**WAIT-FOR-#432, then bump ONCE** (to the post-#432 tip; to `4792e06d5a` if #432 dies) after the v7+v7b seat batch releases the tree, full run.sh, single re-anchor wave. #432 costs our anchor surface 2 files of cite-shift and zero consumed symbol renames; bumping now buys a guaranteed duplicate wave. HOLD stands, now with quantification. No pso-metal file touched except this doc; no upstream write. Claims==stat: docs/p3-pr432-prescreen-1.md, 1 file.