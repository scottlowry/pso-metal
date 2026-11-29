# P3-REPIN-426-1 — typed re-pin batch v4: 6b38b53837 → e8a9f67dd (full band; extends v3)

Typed recipe for bumping the pso-metal submodule pin 6b38b53837 → e8a9f67dd (tip, includes
#424/#425/#426). Extends docs/p3-repin-425-2.md (v3), which itself carries docs/p3-repin-425-1.md
(v2/typed base) and docs/p3-repin-424-1.md. v3 was typed for target e8000a1d9 (#425) and never
landed; #426 merged mid-queue. This doc is the sole authority for the e8a9f67dd target: it carries
v3 §1–§2 VERBATIM except the amendments typed in §2 below, all machine-validated at the new band.
Card t_deltacensus. ZERO-BUILD: no make, no run.sh, no binary launches; submodule checkout stays
detached clean @6b38b53837, gitlink untouched; era reads object-level only; disc image paths never
printed; local_assets never touched.

Method (stronger than v3's read-side): every generator was DRY-RUN against `git archive`-extracted
scratch trees of 6b38b53837 / e8000a1d9 / e8a9f67dd (and 758a381f0 for the annex) — no worktree was
flipped. Baseline: all 9 HEAD generators PASS at tree_pin (rc=0). With v3 §1 + v2 §4.1–4.5/§5 edits
applied to scratch copies, 8/9 pass at tree_tip; the failures + fixes are exactly §2 below. Every
typed hunk's old side was asserted byte-exact-once against HEAD 01fe997; every new side byte-exact
at e8a9f67dd. Census canary: gen_ladder9's 62-distinct-callee guard re-fires PASS at tip.

## 0. Band facts

- 6b38b53837..e8a9f67dd = 12 commits (#412–#426; #420/#421 absent from master log).
- #426 leg (e8000a1d9..e8a9f67dd) = 236 files, M234 + A2 (include/pso/map/Episode.h,
  include/pso/system/MainPhase.h), D=0, R=0, +891/−803. Character = magic-number → named-enum
  substitution (MAIN_PHASE_*, EPISODE_*, AREA_*, FLOOR_COUNT) + symbols.txt/config.yml relabels.
- config/GPOE8P/psov3/symbols.txt: 78 changed lines; config.yml: 10 (watch-list renames, e.g.
  boss_warp_area_id_table→episode2_floor_area_ids). pso-metal consumers: ZERO (git grep clean).
- Host cites of v3 §2 S1–S22: all re-verified at HEAD 01fe997 (§4). Era cites: §3 table.

## 1. Carry-forward register (v3/v2 items machine-validated byte-valid at e8a9f67dd)

v3 §1a–1h apply unchanged: GMS_ROSTER/LOBBY_ROSTER (era tables @TAdMultiChgGameModeGC_Scenes.cpp
:103 rows :104-126 / :130 rows :131-137), ER_ROWS 13 rows (era block sig @SystemBootInit.cpp:343,
rows :344-365, NULL sentinels :344/:361/:364 — all hit), LOGO_ROSTER @TLogo.cpp:40 + 5 LOGO_BACK
keys, call_funcs_reverse sig @TFontSmallTask.cpp:251, gen7 anchors (:345/:346/:349 walk rows
:392/:393), noop/must_contains block, GX_CITE key retype, plr @CardLoadSequenceState.cpp:5,
chs2 sig @TAdSinglePlyChrSelectGC_GlobalState.cpp:5. v2 §4.1–4.5/§5 apply unchanged (inputs
untouched by #426: TextureLoad/TextureState/EffectRender/ScreenSpriteDraw/SoundRequests/
MemoryMove/FileExtension/TObjBase/TObjSinBoard/Ginja*/psoLoadTexture — blob-equal 425→tip).
STAY-QUALIFIED assertions re-hold at tip: TLobby::clear_callback_and_reset_keyboard(); ×3,
TParticleCtrl::init_heap(0x100000); ×1, TAdSinglePlyChrSelectGC::run_save_load_sequence(); ×1.
lbl_805D6279 / lbl_805D3584 are GONE tree-wide at tip (S1/S2 renames safe).
425-1 §2 ERA sha rows: 3/4 byte-identical at tip; TObjChara.cpp row re-bases (single-line fix):
```
-ERA 2821c8581cdf994eaee078b7290f0bb9145e3583eb6190c00f9af68c72ff73a0  src/pso/object/base/TObjChara.cpp
+ERA 2a9b59ca0091ece5428802861b4cbf6b6cd58184a69974e560e7e352190531c5  src/pso/object/base/TObjChara.cpp
```

## 2. NEW typed hunks (apply after v3 §1 / v2 §4; all old sides verified at HEAD 01fe997)

### 2a. D-426-1 — gen_ladder8_walk.py :136-137 (reset_main_phase_state, NEW class: enum-in-must_contains)
#426 renamed the 4 stores of reset_main_phase_state @SystemBootInit.cpp:227-230 (`= 1` →
`= MAIN_PHASE_LOGO`). Slice body emits verbatim; must_contains must re-base:
```
:136 -               ["main_phase_state.cur = 1;", "main_phase_state.queued_main_phase = 1;",
:136 +               ["main_phase_state.cur = MAIN_PHASE_LOGO;", "main_phase_state.queued_main_phase = MAIN_PHASE_LOGO;",
:137 -                "main_phase_state.fallback = 1;", "main_phase_state.prev = 1;"]), "sbi")
:137 +                "main_phase_state.fallback = MAIN_PHASE_LOGO;", "main_phase_state.prev = MAIN_PHASE_LOGO;"]), "sbi")
```
No other must_contains in the band's ER/sbi slices reference changed literals (dry-run proof).

### 2b. S23 — MAIN_PHASE_* supply (host seam, pairs with 2a)
ladder7_run_prelude.h :48-64 include graph never pulls MainPhase.h (prelude :136 cites era
MainPhaseTable.h only as a comment). Emitted bodies (S18 TU, dispatcher) now reference the enum.
Era MainPhase.h = pure `enum main_phase_id { MAIN_PHASE_LOGO = 1, … }`, zero includes, no extern
"C" — safe under the prelude's include regime. Insert after prelude :64 (`pso/network/client_id.h`):
```
+#include "pso/system/MainPhase.h"         /* #426: MAIN_PHASE_* enum — emitted S18/dispatcher bodies */
```
(MAIN_PHASE_LOGO==1 is proven by 2a's guard firing or passing; if era ever renumbers, regen fails loud.)

### 2c. gen_input_pump.py :114/:117 — 425-1 §4.7 FALSE claim (in-band sig retype, NOT #426)
425-1 §4.7 said gen_input_pump "ZERO drift pin→tip". FALSE: ControllerInput.cpp changed in-band
(#424 family). Dry-run at e8000a1d9 AND e8a9f67dd fails identically until:
```
:114 -add(CIS, cis, "s32 test_pressed_buttons_packed(void *pad, s32 mask) {", ["pressed_with_sticks & pack_button_mask"])
:114 +add(CIS, cis, "s32 test_pressed_buttons_packed(ControllerInputContext *pad, s32 mask) {", ["pressed_with_sticks & pack_button_mask"])
:117 -add(CIS, cis, "s32 test_previous_buttons_packed(void *pad, s32 mask) {", ["held_with_sticks & pack_button_mask"])
:117 +add(CIS, cis, "s32 test_previous_buttons_packed(ControllerInputContext *pad, s32 mask) {", ["held_with_sticks & pack_button_mask"])
```
Tip bodies de-cast (`return (pad->pressed_with_sticks & pack_button_mask(pad, mask)) != 0;`) —
traced lines survive as substrings; pump then PASSES at tip (60 slices).

### 2d. S24 — bringup.mk :250/:252 ladder4_gvr_glue needles (dead-at-tip; found by mk needle sweep)
find_gvrt_texture_chunk moved home (text_803D96A8→src/pso/system/MatrixStack.cpp:159) with sig
+arg renames. Two functional recipe needles (all other 24 mk grep/awk needles sweep ALIVE at tip):
```
:250 -awk '/^u32 \*find_gvrt_texture_chunk\(TLobby \*lobby, u32 \*out_id, u32 \*data\) \{/{f=1} …
:250 +awk '/^u32 \*find_gvrt_texture_chunk\(GvrTextureDesc \*desc, u32 \*out_id, u32 \*data\) \{/{f=1} …
:252 -grep -qF 'move_data(lobby, p + 2, 8);'
:252 +grep -qF 'move_data(desc, p + 2, 8);'
```
`case 0x58494247:` + `swap_gvrt_word(&len);` guards (:253-254) hold verbatim. Optional cosmetic:
ladder4_gvr_prelude.h :2/:30 stale `text_803D96A8.cpp:160-186` cite + now-dead `struct TLobby;`
stub (slice no longer mentions TLobby) — comment-only, same hunk optional.

### 2e. D-426-2 — v3 S21 directory mistypes (2 of 11; caught by tip existence loop)
```
-  TObjPlayer_8023E480→player/PrsTextureLoad.cpp        (S21 text OK — keep)
-  text_803D96A8→render/MatrixStack.cpp                 WRONG → src/pso/system/MatrixStack.cpp
-  TAdSinglePlyChrSelectGC_803DA038→render/TextureNameExtension.cpp
                                        WRONG → src/pso/ui/frontend/TextureNameExtension.cpp
```
Applies to v3 S21's var table AND the gen_ladder6_slices.py SRC dict (keys d96a8/aps). Full typed
mk var-block replacements (old→new, one-for-one):
```
:19   LOBBY_SRC  …/src/pso/unk/TLobby_803DE778.cpp            → …/src/pso/system/MemoryMove.cpp
:246  GVR_SRC    …/src/pso/unk/text_803D96A8.cpp              → …/src/pso/system/MatrixStack.cpp
:354  L6_DEPS    …/src/pso/unk/text_803DD5E0.cpp              → …/src/pso/render/TextureLoad.cpp
:355  L6_DEPS    …/src/pso/unk/text_803DA798.cpp              → …/src/pso/render/TextureState.cpp
:356  L6_DEPS    …/src/pso/unk/text_803D96A8.cpp              → …/src/pso/system/MatrixStack.cpp
:360  L6_DEPS    …_803DA038.cpp                               → …/src/pso/ui/frontend/TextureNameExtension.cpp
:361  L6_DEPS    …/src/pso/player/TObjPlayer_8023E480.cpp     → …/src/pso/player/PrsTextureLoad.cpp
:402  L7RF_SRC   …/src/pso/unk/TLobby_800F8AA8.cpp            → …/src/pso/system/MallocLoadFilePrc.cpp
:509  dep        …/include/pso/unk/text_803DAFA8.h            → …/include/pso/render/GinjaTextureHeader.h (v2 §5 typed)
:541  M9_SRC     …_8023E7A8.cpp                               → …_Scenes.cpp
:545  M9_SRC     …_80076BBC.cpp                               → …/CardLoadSequenceState.cpp
:546  M9_SRC     …_801FBF54.cpp                               → …_CardSequence.cpp
:547  M9_SRC     …_8001ED80.cpp                               → …_GlobalState.cpp
```
S20 move_data guard regime holds: sig unique ×1 @MemoryMove.cpp:8; :124-127 recipe verbatim.

### 2f. H-I1…H-I6 — host era-#include edges dead at tip (v3/v2 MISSED CLASS, #424-family)
Sweep of every `#include "pso/…"` in tracked host sources vs tip: 41 edges alive, 7 dead
(text_803DAFA8.h edge already typed v2 §5). Successors verified to carry the needed decls:
```
H-I1 host/bringup/include/ladder7_run_prelude.h:62  pso/system/Adxf.h  → pso/audio/Adxf.h
       (ADXF_Open/ReadNw/GetStat all @audio/Adxf.h — verified)
H-I2 host/input/include/pso_input.h:15  pso/ui/keyboard/TKeyBoardControl_803DE9C4.h
       → pso/render/ChunkMaterialState.h      (full `struct PadSlot {` @:21; :14 fwd-decl only)
H-I3 host/input/include/pso_input.h:17  pso/system/ControllerInputTypes.h
       → pso/system/ControllerInput.h         (ControllerHoldFrameBlock @:61)
H-I4 host/bringup/include/ladder6_tex_prelude.h:47  pso/unk/text_803DA798.h → pso/render/TextureState.h
H-I5 host/bringup/include/ladder6_tex_prelude.h:48  pso/unk/text_803DD5E0.h → pso/render/TextureLoad.h
H-I6 host/bringup/include/ladder6_tex_prelude.h:49  pso/player/TObjPlayer_8023E480.h → pso/player/PrsTextureLoad.h
     host/bringup/ladder4_test.cpp:40 + host/bringup/ladder5_test.cpp:22  same H-I4 target
```
(#426 touched 3 host-included headers — TBoss4DarkFalz.h/TSetEvtDestroy.h (tools/layout_probe
only), FloorPopulation.h (compat/njs shadow) — content moves are enum-labels; no consumer
decls dropped. Deep transitive era graph stays seat-compile-exposed.)

### 2g. chs2 return body — TYPED, resolves v2 stop #3
Tip `_GlobalState.cpp:5-7` = `SystemSaveData *TAdSinglePlyChrSelectGC::get_global_state() {` /
`    return system_save_payload;`. gen_ladder9_trial.py:
```
:278 -               ["return (u8 *)system_save_payload;"]), "chs2")
:278 +               ["return system_save_payload;"]), "chs2")
```

### 2h. Cosmetic era-rows comments (fold into same hunks; optional)
v3 §1a/:294 `era rows :106-128`→`:104-126`; §1b/:319 `:133-139`→`:131-137`; §1f/:196 comment
`(:346)`→`(:349)`; gen8 docstring "main :365-395"→":368-…"; gen9 :191 "@:66"→"_CardSequence.cpp:210"
(card_load_sequence_state def); "pin 6b38b53837" strings in gen/gen-header/manifest emits.

### 2i. GX_CITE + LOGO_BACK comment cites — host-side rotation (seat-time, needle-anchored)
v3's gx_logo_driver.cpp line cites are STALE at HEAD 01fe997 (post-R-b/SEQ8 drift — v3 warned).
Current anchors: register_texture_logo_e → :240,1059; free_held_object → :1069;
load_sonic_logo_texture → :238; free_sonic_logo_texture → :235. File is OWNED by in-flight card
t_seq9fix (sa-0) — re-anchor by needle at seat time after it lands; values only ever land in
generated COMMENTS (no guard). S19 rows (:49/:54/:55/:98) still byte-present at HEAD but ride the
same warning.

## 3. Era cite table @e8a9f67dd (dry-run receipts; replaces v3's e8000a1d9 numbers)

SystemBootInit.cpp: run_tasks :103 (body :104 clear_shadow_pass_request();), run_end_of_render_tasks
:116, helpers :160/:164/:168/:172/:176, request_queued :217, request_main_phase :222,
reset_main_phase_state :227, main :368, ER sig :343 (rows :344-365), walk rows :392/:393,
anchors :345/:346/:349. TLogo.cpp: roster :40, run_frame :94, exit :117. TFontSmallTask.cpp:
call_funcs_reverse :251, run_load_callback_table :263 (15 lines — v2 §4.4 loop body re-verified).
_Scenes.cpp: GMS :103/LOBBY :130, open_* :212/:281/:311, create_mode_scene :316 (BGM set
0/8/9/18/19/21/22/23/27 + 29-case scene switch EXCEPT 2, 25 loud arms — all re-fire), unload/load
riders :425/:428, init_game_mode_select_scene :446, run frame :492, qualified asserts :461/:468/
:472/:473/:517, noop :518, init_trial_agreement_phase :539, sync_mode_state :545. mcc :31/:32.
trial :38/:39/:41/:51/:54/:83. times apply_settings :873, restart :889. CardLoadSequenceState.cpp:5.
_GlobalState.cpp:5. MallocLoadFilePrc.cpp: wait_ready_loop :963, is_ready :1345. ScreenSpriteDraw.cpp:
debug_text_render_enabled :107, render_tick :487. SoundRequests.cpp: expiry :36, update_sound_request_slots
:339, &p->position :348. EffectRender.cpp :10/:12 (free one-liners). ControllerInput.cpp poll :257.
AsyncFileRead.cpp :200. TGStream.cpp async_file_read_stub :205. TObject.cpp :171/:280/:502/:506/:572/
:637/:641. SceneFog :26/:30, render_util set_cull_none :38 (v2 comment said :39 — off-by-one),
gjSystem :52/:59. MemoryMove.cpp:8. TCharSaveSequence.cpp:78. FileExtension.h:7. TObjBase.h:60.
Cite-rot flags vs v3 text: S5 "_Scenes.cpp:458/:465/:470" → **:461/:468/:472** (text claims hold).

## 4. Host-cite cross-check verdict (task step 3)

All v3 §2 needles S1–S18, S20–S22 re-verified byte-present at their cited HEAD 01fe997 lines
(31-point programmatic check: 31/31 OK; S13/:161 confirmed = clear_callback_and_reset_keyboard
UNCHANGEDef row as v3 typed). Era-side: 27-anchor check → 26 anchor exactly, 1 line-group rotated
by +3 (:461/:468/:472). Generator old-sides: every §1 hunk applies count==1. Verdict: **v3 machinery
VALID at the new band** with §2 amendments only.

## 5. B4 waiver census @e8a9f67dd (gen_waivers dry-run, HEAD TSV)

Sites scanned 3333 (pin) → **3463** (tip); waived 100 → **99**; keep-flags 3233 → **3364**; waived
types 31 → 31. Flag-name churn: 46 lost / 176 gained. Waived regression = exactly ONE:
`TCheckMemoryCard_unk_48_offset` (site removed; successors CheckMemoryCardState_size /
CheckMemoryCardState_run_offset already carry value 1 at tip — auto-waived, no new verdict text
needed). The 46 lost names (TSV re-key surface for seat): BmlArchiveEntry_{size,texture_size_offset,
unpacked_size_offset}; BmlArchiveHeader_{compression_offset,entries_offset};
BmlMotionLoadRequestSize; BmlTextureLoadRequestSize; CaneScaleTable_size;
ChallengeEnemyPlacementSize; ChallengeEnemyRoomOffset; ChallengeEnemyWaveOffset; ChrSelectSerialSeeds_size;
Induction_80219EE8_var_r31_size_check; ParticleSetData_{ints,params}_offset; PlayerHair{,Flags,Selector}Offset;
QuestDownloadScratch{Ids,Words}Size; QuestDownloadTextNodeDataOffset; Recoil{Angle,Phase,Spin,Visible}Offset;
RecoilWeaponExtent; SavedSymbolChatPresetsEntriesOffset; SharedMemory{CheckPair,TrialFlag}Offset;
ShinowaBattle{Attack,Base,Resistance}Offset; SyncItemHeaderSize; TBoss4DarkFalzSetEntry_size;
TBoss4ZakoSetData_{position,size}; TBoss8DragonLeaderPartSetEntry_size; TCheckMemoryCard_unk_48_offset;
TLobbyFloorItemEntry{DataOffset,Size}; TObjContainerBase_size; TSceneSora_frame_offset;
TUnk_804DCB64_size; TUnk_804E48D8_size; TUnk_804EE470_size; TradeProposalSize.
Note: current committed header (d4382fcd… = sha of build/waivers/pso_assert_waivers.h @HEAD,
STATE 2946/1549) does NOT reproduce from HEAD gen_waivers+TSV even AT THE PIN (100/31) — B4 seat
step regenerates from tip worktree per v3 §3.4; the pin-vs-regen mismatch predates this band
(integrator eyes only, D8 verify-only regime unaffected).

## 6. Batch order (extends v3 §3; single pre-build commit)

1. Pre-detach, one pso-metal commit (own-path adds; no build): 1a v3 §1a–1h + v2 §4.1–4.5/§5
   (typed base, carried in full) → 1b §2e dir fixes LAST within generator block → 1c §2a+2b+2c+2g
   (generator enum/pump/chs2) → 1d §2d (mk S24) + v3 S20/S21 mk vars per §2e table → 1e §2f include
   edges (H-I1..6) → 1f v3 §2 S1–S18/S20–S21 → 1g S19 gx rows LAST, only after t_seq9fix lands
   (needle-anchored; split commit tolerated — same as v3 1d).
2. Detach: `git -C external/pso-decomp checkout e8a9f67dd` (seat-only op) + `git add external/pso-decomp`
   + pin commit. No other submodule writes.
3. Regen: 9 generators (gen_ladder6_logo, gen_ladder6_slices, gen_ladder7/8/9, gen_font_statics,
   gen_input_pump, gen_hg2_static_tree) — ALL 9 DRY-RUN PASS at tree_tip under step-1 state
   (hg2 census 81/81 + rider already re-fires PASS at tip; v3's seat-only "hg2 81/81" item CLOSED).
   Run v3 S21 existence loop over every `src/pso/`+`include/pso/` literal in bringup.mk + gen_*.py.
4. B4: gen_waivers on tip worktree → §5 numbers as receipt → header re-pin + d4382fcd→new-sha
   re-approval + TSV re-key for 46 lost names (seat/integrator).
5. Gates (only build events; target ≤1 + 1 fix iteration): `bash host/bringup/run.sh` rc=0 AND
   exactly **14** `EXIT=0` echo lines (re-counted at HEAD: 14) AND `bash host/gx/run_window.sh`
   rc=0 AND first-window composite sha == c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb
   (t_decodfix re-pin per docs/p2-seq9-datum-1.md §7; was 03993efc…/18419 B — decode-law fix, not supply drift;
   byte-equal or STOP.

## 7. Stop-conditions v4 (v3 #9–#16 carry verbatim; #15 re-verified at tip — qualified asserts hold)

17. any §2 hunk old-side needle absent/duplicated at apply time (post-t_seq9fix drift) — HOLD that
    file's rows, land rest, re-anchor; never renumber blind.
18. any H-I successor header fails to compile its consumer (decl not carried) — STOP that edge,
    read tip header, re-type; do NOT restore a stubbed path.
19. B4 waived-set regression ≠ exactly the one typed TCheckMemoryCard rename, or a DENY_FORMAT_ROOTS
    type appears among the 176 gained — STOP seat B4, re-datum.
20. gen_ladder6 h2g/g2h stamps can't re-author against the `const void *` chunk surface (v2 stop #2
    CARRIES — §4.1 needles typed, stamp bodies remain seat compile).
21. S23 enum supply: any emitted MAIN_PHASE_* name absent from era MainPhase.h at regen — stop
    (means #426+ renumbered; fail-loud by 2a's must_contains).
22. Any of the 9 dry-run PASS receipts in §3 fails to reproduce against the seat's post-commit
    worktree — STOP before any build event; recipe drift, not tree drift, until proven otherwise.

## 8. Annex — PR #427 post-merge truth @758a381f0 (MERGED 2026-11-29T17:47:17Z; verified object-level, no checkout)

243 files (M240/A1/D1/R1: MainMenuScene.h DELETED, MainMenuScene.cpp→CharCreateScene.cpp).
Typed-426 generators dry-run at tree_427: gen6s/fs/6logo/hg2 PASS; g9/g8/g7/ip fail. Per family:
- ladder8 ER_ROWS: 2/22 rows hit — row5 `update_main_menu_scene/exit_main_menu_scene` →
  `init_char_create_scene`/`exit_char_create_scene`; row12 `TEnding::set_flag_and_advance` →
  `TEnding::start_secret_ending_scene`. **CONFIRMED-AT-TIP**.
- ladder8 dispatcher: `while (main_phase_state.cur != 0)` → `!= MAIN_PHASE_RESET` (must_contains +
  L8-2 old AND new sides). **CONFIRMED-AT-TIP**.
- ladder9: frame body + times restart must_contains `request_main_phase(0);` →
  `request_main_phase(MAIN_PHASE_RESET);` (×2). **CONFIRMED-AT-TIP**.
- ladder7 anchor :196 (title/file-select rows): row5 line hits (same rename). **CONFIRMED-AT-TIP**.
- input pump traced line `is_split_screen() != 0` → `is_split_screen_active()`
  (SplitScreenQuery.h:7). **CONFIRMED-AT-TIP**.
- ladder9 handle tables (GMS/LOBBY rosters): byte-stable at 758a381f0. **CONFIRMED-AT-TIP**.
- ladder7/8 TLogo era reads (roster :40, exit :117, run_frame :94) + call_funcs_reverse/is_ready/
  wait_ready_loop/noop: **CONFIRMED-AT-TIP UNCHANGED**.
- rungprelude externs (SoundRequests/ScreenSpriteDraw surfaces): untouched by #427.
  **CONFIRMED-AT-TIP NO DRIFT**.
- stop #15 STAY-qualified asserts (clear_callback_and_reset_keyboard ×3, init_heap,
  run_save_load_sequence): still qualified at 758a381f0. **CONFIRMED-AT-TIP**.
- MainMenuScene.h deletion: zero host consumers (git grep). **CONFIRMED-AT-TIP harmless**.
MAIN_PHASE_RESET rides S23's include — no new seam edit. Net follow-up size ≈ 9 hunks + 2 ER rows.

## 9. Open questions (separated; no action implied)

1. FOLLOW-UP BAND: #427 merged mid-card — next delta census is e8a9f67dd..758a381f0; §8 seeds it
   (all rows already merge-truth). Recommend the bump batch go 6b38b53837→758a381f0 directly,
   layering §8's 9 hunks on this doc, only if the owner accepts skipping the e8a9f67dd gate event
   (otherwise this doc's target stands as typed).
2. t_seq9fix (sa-0) owns gx_logo_driver.cpp + CMPR twins: §2i numbers anchor at 01fe997; re-anchor
   after it lands (or the batch's S19 split commit absorbs them).
3. Committed waiver header (2946/1549) doesn't reproduce from HEAD tooling even at pin (§5 note) —
   integrator to confirm which gen_waivers era/approval produced d4382fcd before B4 re-pin.
4. Cosmetic pin-string rewrites (§2h): fold into batch or defer to errata pass?
5. ladder4_gvr_prelude dead `struct TLobby;` stub: delete now (zero-risk) or errata later?
6. Composite-sha gate (step 5) re-derivable only at seat; carried on trust from v3 — flag if
   t_seq9fix changes gx draw path before the batch.

HONEST COVERAGE: everything machine-derived this card — 9 generator dry-runs × 4 trees, 31-point
host-needle check, 27-point era-anchor check, 24-needle mk sweep, include-graph sweep (51 edges),
blob-diff classification of all 236 (#426) + 243 (#427) files, waiver corpus diff. NOT settleable
zero-build: build-event gates (steps 5), deep transitive era include graph under host -I, h2g/g2h
stamp compile (v2 #2), composite sha re-derivation.
