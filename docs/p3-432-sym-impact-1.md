# P3-432-SYM-IMPACT-1 — upstream PR #432 (-sym static-initializer regeneration) vs the held port pin 8369a016f (ZERO-BUILD, read-only)

**Lane:** pso-metal zero-build re-pin impact lane. Inherits the #432 row from `docs/p3-openset-prescreen-2.md` (landed 4826366) — no file-overlap re-screening; this doc increments it with the sym-impact specifics (which units gain compiler-generated sinits, what the touched set intersects, what the next re-pin recipe must add). Pin `8369a016f5f2ca900945c77e2c43a31989e13975` stays HELD. No pso-metal file edited except this doc. Submodule gitlink untouched. Identity: Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-432-sym-impact-1.md (1 file).

## 0. Rollup

- **Verdict: ANCHOR-THREAT.** Both anchor homes (`src/pso/system/task/TObject.cpp`, `src/pso/render/render_util.cpp`) are restructured by #432; the 26-file #432∩#433 anchor surface is 26/26 touched by the #432 diff; `-sym on` changes the object layout of every game-code TU (not just the 73 files in the diff). Pin stays HELD.
- **Pin `8369a016f`: HELD.** Do not bump. The re-pin recipe must be extended before any bump, and the two anchor slices (l7/l8/tobj, l7 ru) must be re-anchored after the bump, never before.

## 1. PR facts (same-turn, live)

- **headRefOid:** `600df0d16cae897c1eaee839504b10a25ce11324` (23 commits, +2,107/−2,433, 73 files) — matches the prescreen's current head; no further head movement since.
- **State:** OPEN · MERGEABLE · base `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` (== upstream tip) · CI `match-gate` PASS (run 46885000908, per prescreen).
- **Author:** Elias843 (same as prescreen).

## 2. What #432 does (from the diff + body, sampled, not bulk-dumped)

1. **`-sym on` added to `cflags_pso`** (configure.py) — header-defined functions (inline or not, and the compiler-generated helpers they use) are emitted into extra `.text` sections after the file's own code and its `__sinit`. MusyX and middleware keep the flag dropped (`drop=("-sym",)`).
2. **Every hand-written `__sinit`/`.ctors` entry is now compiler-generated** — 11 units: TObject, TObjEneBm5GibonU, TObjEneBm5Wolf, CsnQuery (real `CsnContact`/`CsnHit`/`WallRayResult` constructors), GuildCardRecord, OfflineGameScene, TObjEnePanBARA, TObjEnePanarms, TItem, TNpcPlayer, TLobby. Helpers that sit after `__sinit` live in unit-private headers (`<Unit>Helpers.h`, `#error` unless included from their own `.cpp`).
3. **TU merges (4):** `DarkFalzAccessors.cpp` → `TBoss4DarkFalz_States.cpp`; `render_util_head.cpp` + `RenderUtilData.cpp` → `render_util.cpp`; `packet_classes.cpp` → `TProtocol.cpp`; `TObjEneBm5Wolf::get_spawn_position` moves out of `TObjCGrass.cpp` into its class.
4. **CxxRuntime.h** drops `DestructorChain`, `__register_global_object`, `__construct_array`, `__destroy_arr` (hand-written init support); `TMainTask.h`/`TObject.h` drop the hand-written `__ct__/__dt__` extern "C" shims used only by the hand-written static initializers.
5. **symbols.txt** (+12/−12): `__sinit_X_cpp__Fv` → `__sinit_X_cpp` (scope:local, `__Fv` suffix dropped); `init__13WallRayResultFv`/`init_and_return__6CsnHitFv`/`init_csn_contact__FP10CsnContact` → `__ct__13WallRayResultFv`/`__ct__6CsnHitFv`/`__ct__10CsnContactFv`; `copy_arrow_color_list__FP15TArrowColorListP15TArrowColorList` → `__ct__15TArrowColorListFRC15TArrowColorList`; `copy_arrow_color_entry__FP16TArrowColorEntryP16TArrowColorEntry` → `__ct__16TArrowColorEntryFRC16TArrowColorEntry`; `copy_choice_search_result_list__FP22ChoiceSearchResultListP22ChoiceSearchResultList` → `__ct__22ChoiceSearchResultListFRC22ChoiceSearchResultList`; `copy_choice_search_result__FP18ChoiceSearchResultP18ChoiceSearchResult` → `__ct__18ChoiceSearchResultFRC18ChoiceSearchResult`; `copy_ply_meet_user_extension__FP21TPlyMeetUserExtensionP21TPlyMeetUserExtension` → `__ct__21TPlyMeetUserExtensionFRC21TPlyMeetUserExtension`; `copy_choice_search_parameters__FP22TPlyChoiceSearchConfigPC22TPlyChoiceSearchConfig` → `__as__22TPlyChoiceSearchConfigFRC22TPlyChoiceSearchConfig`; `copy_member_record__6TLobbyFP18TPlyJoinLobbyEntryP18TPlyJoinLobbyEntry` → `__as__18TPlyJoinLobbyEntryFR18TPlyJoinLobbyEntry`; `copy_disp_config__FP14TPlyDispConfigP14TPlyDispConfig` → `__as__14TPlyDispConfigFRC14TPlyDispConfig`; `copy_disp_config_palette__FP18TPlyDispConfigSmthP18TPlyDispConfigSmth` → `__as__18TPlyDispConfigSmthFRC18TPlyDispConfigSmth`; `copy_gc_tag__FP6gc_tagP6gc_tag` → `__as__6gc_tagFRC6gc_tag`; `destroy_lobby_join_entries__FPvs` → `__arraydtor$24` (renumbered); `__sinit_packet_classes_cpp` → `__sinit_TProtocol_cpp`; dtor chains (`main_task_dtor_chain`, `end_of_render_root_dtor_chain`, `keyboard_task_object_dtor_chain`, `lobby_join_entries_dtor_chain`, `npc_player_char_data_dtor_chain`, `bm5_wolf_pack_member_list_dtor_chain`, `bm5_wolf_instance_list_dtor_chain`, `bm5_gibon_u_pack_member_list_dtor_chain`, `bm5_gibon_u_instance_list_dtor_chain`, `global_character_data_dtor_chain`) → anonymous `@N` scope:local symbols; `sqrt_double_zero/half/three` → `lbl_8043F298/2A0/2A8`; `__arraydtor$39` → `$35`, `$19` → `$17`; `last_selection$573`→`$578`, `init$574`→`$579`, `blank_entry$815`→`$820`, `init$816`→`$821`, `tblA$1004`→`$1009`, `init$1005`→`$1010`, `tblB$1007`→`$1012`, `init$1008`→`$1013`, `tbl$1038`→`$1043`, `init$1039`→`$1044`, `tbl$1230`→`$1235`, `init$1231`→`$1236`.
6. **config.yml** force_active: drops the hand-written sinit/dtor-chain names; renames the two `copy_*` rows above; drops `lobby_join_entries_dtor_chain`, `end_of_render_root_dtor_chain`, `main_task_dtor_chain`, `keyboard_task_object_dtor_chain`, `bm5_wolf_pack_member_list_dtor_chain`, `bm5_wolf_instance_list_dtor_chain`, `bm5_gibon_u_pack_member_list_dtor_chain`, `bm5_gibon_u_instance_list_dtor_chain`, `npc_player_char_data_dtor_chain`, `__sinit_TItem_cpp__Fv`, `__sinit_TLobby_cpp__Fv`, `__sinit_CsnQuery_cpp__Fv`, `__sinit_TObjEneBm5Wolf_cpp__Fv`, `__sinit_TObjEneBm5GibonU_cpp__Fv`, `destroy_lobby_join_entries__FPvs`, `copy_disp_config_palette__FP18TPlyDispConfigSmthP18TPlyDispConfigSmth` (→ `__as__18TPlyDispConfigSmthFRC18TPlyDispConfigSmth`), `copy_member_record__6TLobbyFP18TPlyJoinLobbyEntryP18TPlyJoinLobbyEntry` (→ `__as__18TPlyJoinLobbyEntryFR18TPlyJoinLobbyEntry`), `copy_arrow_color_entry__FP16TArrowColorEntryP16TArrowColorEntry` (→ `__ct__16TArrowColorEntryFRC16TArrowColorEntry`), `copy_choice_search_result__FP18ChoiceSearchResultP18ChoiceSearchResult` (→ `__ct__18ChoiceSearchResultFRC18ChoiceSearchResult`).
7. **linked_units.txt**: drops `DarkFalzAccessors.cpp`, `packet_classes.cpp`, `RenderUtilData.cpp`, `render_util_head.cpp` (4 units absorbed into their hosts).
8. **splits.txt**: render_util.cpp absorbs render_util_head + RenderUtilData (.text `0x801412D0`–`0x80142770`, .rodata `0x8043F278`–`0x8043F2C8`); TProtocol.cpp absorbs packet_classes (.text `0x801D9E50`–`0x801E0C30`, .ctors `0x80433F94`–`0x80433F98`, .bss `0x80511DE8`–`0x80511ED0`); TBoss4DarkFalz_States.cpp absorbs DarkFalzAccessors (.text `0x8004C1AC`–`0x8004D9A8`); TObjEneBm5Wolf.cpp .text end `0x800B8B00` → `0x800B8B08` (get_spawn_position moved in, +8 bytes).
9. **configure.py**: removes the `packet_classes.cpp` GC/1.3 special-case (packet_classes builds with GC/2.6 like the rest of the game) and the `render_util_head.cpp` special-case; adds `-sym on` to `cflags_pso`.
10. **tools/link_units.py + mwcc_parts.py**: handle multi-.text-section objects (-sym on) — combined section sizes, catalog-per-.text, debug relocations skipped.

## 3. Intersection with our anchor surface and linked units at pin

### 3a. Anchor surface (26-file #432∩#433 overlap set)

All **26/26** overlap files appear in #432's 73-file diff (verified same-turn via `gh pr diff 432 --name-only` ∩ the 26-file set). The anchor-cited source homes are both in the set and both restructured:

| anchor file | #432 change |
|---|---|
| `src/pso/system/task/TObject.cpp` | hand-written `__sinit_TObject_cpp` + 3 `DestructorChain` globals removed; compiler-generated `__sinit_TObject_cpp` (scope:local); CxxRuntime.h shims dropped |
| `src/pso/render/render_util.cpp` | TU merged with render_util_head.cpp + RenderUtilData.cpp (`#define RENDER_UTIL_CPP`, RenderUtilHelpers.h); sqrt_double_* constants become `lbl_8043F298/2A0/2A8` (scope:local) |

The other 24 overlap files are also touched (all 26): `config.yml`, `linked_units.txt`, `splits.txt`, `symbols.txt`, `configure.py`, `docs/architecture.md`, `include/pso/network/TLobby.h`, `tools/link_units.py`, `TBoss4DarkFalz_States.cpp`, `TObjEneBm5GibonU.cpp`, `TObjEnePanBARA.cpp`, `TObjEnePanarms.cpp`, `TObjEneBm5Wolf.cpp`, `TItem.cpp`, `CsnQuery.cpp`, `GuildCardRecord.cpp`, `TLobby.cpp`, `TNpcPlayer.cpp`, `TObjCGrass.cpp`, `TObjMotion.cpp`, `LobbyGoGoBall.cpp`, `TObjPlayer.cpp`, `TMainCursor.cpp`, `OfflineGameScene.cpp`.

### 3b. Linked units we consume at pin (22 hard-linked era TUs + generator inputs)

Of the 53 linked-input units (per p3-band-delta-2 §3), only **2 appear by file name** in #432's diff: `src/pso/system/task/TObject.cpp` and `src/pso/render/render_util.cpp` (the two anchor homes). But **`-sym on` rebuilds every game-code TU**: all 53 era objects re-link with extra `.text` sections after their own code and `__sinit`, and every hand-written-sinit unit gains a compiler-generated `__sinit`. The era objects our port links at pin 8369a016f are built with the old flags; a re-pin at the new head changes every object's section layout.

Pinned linked_units.txt verified same-turn (`git show 8369a016f:config/GPOE8P/psov3/linked_units.txt`): all 22 hard-linked era TUs are present (memory, MemoryMove, MiddlewareInterruptLock, DiscDirectory, StringCharTable, THeap, prs, TScreenFadeController, ControllerInput, AsyncFileRead, TGStream, MallocLoadFilePrc, MatrixStack, TObject, render_util, ChunkMaterialState, TextureLoad, SystemBootInit, TLogo, TFontSmallTask, TAdSinglePlyChrSelectGC_CardSequence, TAdMultiChgGameModeGC_Scenes). None of the 20 non-anchor era TUs appear in the #432 diff — their impact is the `-sym on` flag change, not a file edit.

### 3c. Consumed symbols.txt rows (12 rows from p3-band-delta-2 §2)

None of the 12 doc-cited consumed rows is touched by #432's symbols.txt diff (verified same-turn: no hunk touches `__start`, `get_global_state__23TAdSinglePlyChrSelectGCFv`, `end_render_forward__Fv`, `draw_menu_font_string__FPCclUlfff`, `draw_menu_text_scaled__FfffPCcUl`, `draw_menu_text__FffPCcUl`, `draw_menu_font_string_white`, `get_global_state__22TAdMultiPlyChrSelectGCFv`, `get_global_state__16TAdChrSelBSlotGCFv`, `run_task__14TAdScrollWinGCFv`, `__ct__14TAdScrollWinGCFP7TObjectlPCc`, `controller_input_state`). `controller_input_state` stays `.bss:0x8050E208` (address unchanged; line shifts only, +326 → :46690, per band-delta-2). No consumed row's name, address, size, or type changes.

### 3d. Symbol-name impact on our anchor checks

The anchor-cited TObject.cpp rows (`__sinit_TObject_cpp__Fv` → `__sinit_TObject_cpp` scope:local; `main_task_dtor_chain` → `@7` scope:local; `end_of_render_root_dtor_chain` → `@8` scope:local; `keyboard_task_object_dtor_chain` → `@9` scope:local; `sqrt_double_zero/half/three` → `lbl_8043F298/2A0/2A8`) — all 5 renamed. Our anchor recipes cite these names at pin; they must be re-mapped at re-pin. The `allow_rendering_shadows__7TObjectFv` / `set_render_deferred__7TObjectFv` / `clear_render_deferred__7TObjectFv` rows are unchanged.

## 4. Verdict

**ANCHOR-THREAT.**

- Anchor homes: both restructured (TObject loses hand-written sinit + 3 dtor chains; render_util absorbs 2 TUs and 3 constants).
- Anchor surface: 26/26 files touched.
- Linked units: 2 of 53 by file name; all 53 by flag change.
- Anchor slices: l7/l8/tobj (TObject.cpp :280/:506/:572/:641 per band-delta-2) and l7 ru (render_util.cpp :38 set_cull_none → :37) both stale at the new head.
- Consumed symbols: 12/12 clean (names/addresses unchanged) — the one clean axis.

Not HARMLESS-AT-REPIN (anchor surface is 100% touched) and not RE-PIN-WAVE-EXTENDED (the anchor slices themselves break, not just the wave count).

## 5. What the next re-pin recipe must add

1. **`-sym on` rebuild** — every game-code unit rebuilds with extra `.text` sections after its own code and `__sinit`; the era objects our port links at pin are stale-by-flag.
2. **Symbol-name remap** — `__sinit_X_cpp__Fv` → `__sinit_X_cpp` (scope:local); dtor chains → anonymous `@N` scope:local; `__arraydtor$NN` renumbering ($39→$35, $19→$17, $573→$578, $1004→$1009, etc.); `sqrt_double_zero/half/three` → `lbl_8043F298/2A0/2A8`; `__sinit_packet_classes_cpp` → `__sinit_TProtocol_cpp`; `init__13WallRayResultFv`/`init_and_return__6CsnHitFv`/`init_csn_contact__FP10CsnContact` → `__ct__13WallRayResultFv`/`__ct__6CsnHitFv`/`__ct__10CsnContactFv`; `copy_*` names → `__ct__/__as__` compiler-generated names.
3. **linked_units.txt** — drop DarkFalzAccessors.cpp, packet_classes.cpp, RenderUtilData.cpp, render_util_head.cpp (absorbed into TBoss4DarkFalz_States.cpp, TProtocol.cpp, render_util.cpp).
4. **splits.txt** — re-derive render_util.cpp (absorbs render_util_head + RenderUtilData; .text 0x801412D0–0x80142770), TProtocol.cpp (absorbs packet_classes; .text 0x801D9E50–0x801E0C30), TBoss4DarkFalz_States.cpp (absorbs DarkFalzAccessors; .text 0x8004C1AC–0x8004D9A8), TObjEneBm5Wolf.cpp (.text end 0x800B8B08).
5. **config.yml force_active** — drop the hand-written sinit/dtor-chain names; add the compiler-generated `__ct__/__as__` rows.
6. **Anchor re-anchor** — l7/l8/tobj slice (TObject.cpp :280/:506/:572/:641) and l7 ru slice (render_util.cpp :38) re-derive at the new head; the 4 anchor sig anchors count=1 at identical lines do NOT hold (TObject loses its hand-written sinit block; render_util absorbs 2 TUs).
7. **Guard re-verification** — the band-delta-2 §3 guard rows (37/53 #430, 15/53 #431) must be re-verified at the post-#432 head; the -sym rebuild changes every object's layout.
8. **Do NOT bump now** — the pin stays HELD at 8369a016f; bump is gated on v7/v8 seat batch green at the pin + #432/#433 land-or-die + full run.sh at the post-merge tip.

## 6. Errata rows

1. The prescreen's "Ancestry of the pin vs the new head is NOT verified locally" is still in force — the new #432 head object is absent from the local object store; fetching refs would move refs in the checkout (out of bounds). GitHub `mergeable=MERGEABLE` is the only signal.
2. The band-delta-2 §3 53-unit table cites units by old-path names (`system/memory.cpp` etc.); the #432 diff changes only 2 of those by file name. The other 51's impact is the `-sym on` flag, not a file edit — do not double-count.
3. The 12 consumed rows are verified clean by name/address, not by content — the -sym rebuild may shift their line numbers in symbols.txt (band-delta-2 already records `controller_input_state` line :46364→:46690).
4. The `TObjEneBm5Wolf::get_spawn_position` move (out of TObjCGrass.cpp into its class) means the 26-file anchor surface member TObjCGrass.cpp is touched even though it gained no compiler-generated sinit — its .text shrinks by the +8-byte wolf move (splits.txt: TObjEneBm5Wolf.cpp end 0x800B8B00→0x800B8B08; TObjCGrass.cpp start 0x800B8B00→0x800B8B08).

## 7. Discipline + stamp

ZERO-BUILD: no make/ninja/run.sh/preview/binary; python stdlib + object-level git reads + gh (read-only) only. No tracked file edited except this doc. No `-A`, no amend, no push, no kanban, no PR merge/comment/review. Submodule checkout + gitlink untouched. Disc paths never printed. Identity: Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-432-sym-impact-1.md (1 file).
