# P3-T9-CENSUS-1 — episode/mode-select frontier: TAdSelectGameModeGC era anatomy @pin, supply delta beyond 13, host gap table, T9a-c pricing, footage ask, honest event total (2026-11-30)

Zero-build census (card t9census1). Repo HEAD `0e89227` same-turn (`git rev-parse`; re-verified at
commit step), submodule `external/pso-decomp` detached @`8369a016f` same-turn (`git submodule
status`). **Every era cite below is `git show 8369a016f:<path>` object-level THIS turn**; old-pin
`6b38b53837` path-presence reads marked **[old-pin]**, moves marked **[post-v5]**. Companions read
in full THIS turn: p3-t5-census-1 (F9/F10 + T9 row), p3-supply-ask-1 (13-ask table, receipt
grammar, repo fnv prime), p3-title-supply-1 (streamed-PRS load grammar S1-S6, GX_TITLE_*);
p3-t8-presheet-1 **NOT landed** at intake (`ls docs/` same-turn) — F5-F10 from t5-census govern.
Discipline: zero builds, zero launches, zero disc reads; disc paths never printed; local_assets
path-class names only; own-path add exactly this one file; no -A, no amend, no push; no kanban;
Scott Lowry identity.

## 0. NAMING HONESTY FIRST

`TAdSelectGameModeGC` (mode-5 scene, census F10 cursor-1 route) presents **two button rows**
(entries at y=198, y=250; confirm mode 0 → single-player char select state 6, mode 1 → multi-player
state 7 — `TAdSelectGameModeGC.cpp:74-83`, `TAdMultiChgGameModeGC_Scenes.cpp:287-297`). The
story/episode picker is a DIFFERENT scene: `TAdStorySelectGC`, mode-4 store, reached from
`TAdSinglePlyChrSelectGC.cpp:104` / `TLevelSelect.cpp:69`, not from this screen. Census F10's label
"episode/mode select" is kept, but the owner footage ask (§5) must settle which screen the
milestone name means. Cites below: this screen.

## 1. ERA ANATOMY AT PIN — ctor / draw / inputs chain

**Class**: `include/pso/ui/frontend/TAdSelectGameModeGC.h` — size 0x24, members `cursor` @0x1C
(`TAdSelectCurGC*`), `guide` @0x20 (`TAdGuideTxtGC*`); statics `name` `:33` (cpp),
`cached_mode_value` `:38`, `get_mode_data()` returns `cached_mode_value`
(`OpeningMovie.cpp:175`). **[post-v5]**: **[old-pin]** had a split twin
`TAdSelectGameModeGC_802C4748.cpp/h`; at `8369a016f` the tree holds ONLY the merged
`src/pso/ui/frontend/TAdSelectGameModeGC.cpp` (115 lines) + one header — file merge, all old
`_802C4748` cites dead. `render()` is EMPTY (`:43`) — all drawing rides the minted children.

**Mint roster (ctor `:87-114`), in ctor order = `TObject::render_nodes` draw order** (t5 F1 pump
`TAdMultiChgGameModeGC_Scenes.cpp:492,:509-510,:527` unchanged at tip):

| # | Mint | Cite | Draw legs @steady-state | Supply (its PRS file) |
|---|---|---|---|---|
| M1 | `new TAdBackGC(this)` | `TAdSelectGameModeGC.cpp:93`; ctor `TAdBackGC.cpp:76-80` (depth -400, render_direct=1) | 1 black full-screen `draw_polygon_2d` (`:28-50`) + `draw_title_background_layer` = 8 table quads (`TitleBackground.cpp:21-32,:36-45,:47-49`) tex 0..7 | `f256_ad_pic_2.prs` (`TAdBackGC.cpp:90`; texnames `f256_adpic01..04`,`f128_adpic05..08` `:14-23`) |
| M2 | `new TAdBackTxtGC(this)` | `:94`; ctor `TAdBackTxtGC.cpp:65-70` | 1 additive full-screen quad, texture `frame/3` cycling 0..4 over 15 frames (`:17-32,:34-51,:53-59`) — perpetual anim, blend (0,8)/(1,0xA) | `f256_backtext.prs` (`:86`; texnames 01..05 `:73-77`) |
| M3 | `new TAdRayGC(this)` | `:95`; ctor `TAdRayGC.cpp:92-96` | entry effect ONLY: ≤4 quads/frame, tex `frames` left / `frames+0x14` right (`:17-42,:44-64`); self-destructs `frames>0x1F` `queue_destruction` `:82-85` | `f128_ray.prs` (`:159`; 40 texnames left01..20/right01..20 `:98-140`) |
| M4 | `new TAdTitleGC(this, 4)` | `:96`; ctor `TAdTitleGC.cpp:55-72` (v-band = 40·title/512; + `create_draw_line_ctrl(this, 8, 0)`) | banner: 8 slide-in quads 10 frames (`:91,:93-101,:133-142`, tex idx `layer>0xB`=0 for title 4, depth `-1/(113-i)`) + 1 `draw_menu_text` (block **0x13**, entry 4, `:127`) | `f512_midashi_eng.prs` (`:37-43`; texnames `f512_midashi_eng` + `f512_midashi_eng_b` `:20-23`) |
| M5 | `new TAdTitleTexGC(this)` | `:97`; ctor `TAdTitleTexGC.cpp:64-82` | 2 quads (20×20 at rest 348/432, y 421) + 2 `draw_menu_text` (block **0x28** entries 0/1 `:114-119,:137-140`); alpha 51 +0xC/frame clamp 0xFF, t²/400 slide (`:86-112`) | `f256_player_tex_eng.prs` (`:40-55`; texname `f256_player_tex_eng` `:23-27`) |
| M6/7 | `new TAdSelectTxtGC(this, &txt.t[0..1], 6/7)` | `:99-101`; layout consts `:34-35` (pos (-1,208,197)/(-1,178,249)); ctor `TAdSelectTxtGC.cpp:114-117` | each spawns 8 `TAdSelectTxtSubGC` at 1/3 frames over 24 (`:94-99`); each sub = 1 additive 32×28-cell quad, uv grid /256, row=value (6/7), col=index, pop scale 2.0→1.0 in 5 f (`TAdSelectTxtSubGC.cpp:18-26,:30-47,:53-76`) | `f256_selectgamen_a_eng.prs` (`TAdSelectTxtGC.cpp:125-135`; texnames `f256_selectgamen_a_eng`/`_b_eng` `:19-28`; sub tex `row>8` ⇒ 0 here) |
| M8 | `cursor = new TAdSelectCurGC(this, &rects, &size)` + 2 `append_entry` | `:102-108`; rects `{185,198}/{155,250}` `:36`, size `{302,28}` `:35`; ctor `TAdSelectCurGC.cpp:195-213` (depth 0.5555556) | 3 quads/entry (mid + 2 caps, 16 px caps `:89-90,:92-109`), alpha 0xFF selected else decay 25/f (`:165-171`), uv band v 0.875..0.9453125, two states (idle/confirmed) `:41-75`; additive (1,10) `:39` | `f256_ad_eng.prs` (`:222-232`; 1-tex lists `:115-118`) |
| M9 | `guide = new TAdGuideTxtGC(this)` + `set_line(0/1, text(0x15, 0/1))` | `:110-112`; ctor `TAdGuideTxtGC.cpp:55-64` (+ `create_draw_line_ctrl(this, 9, 0)`) | 2 `draw_menu_text`, x=(640−w)/2 centered, y=370+20i, alpha +25/f clamp (`:10-19,:34-46`) | none — font lane (landed `.fon`s) |
| M10 | `create_draw_line_ctrl(this, 0xA, 0.0f)` | `:113`; `TAdDrawLineCtrl.cpp:160-165` | line-primitive children from group 0xA of a relocated-file blob; ctrl runs own child_root (`:180-186`) | **`AdDrawLineTask.prs`** (`:16`) via `load_draw_line_task_resource` = `new RelocatedFile(path, 0x4800)` `:144-150` — DATA asset, not a GVM texture archive |

**Scene-level supply hooks (already counted on host — §3)**: `game_mode_select_scene_callbacks[23]`
`_Scenes.cpp:103-127` incl. rows 107-109 (`f256_ad_pic_2`/`f256_backtext`/`f128_ray`) and :126
(`load_draw_line_task_resource`); `lobby_scene_release_callback_table[7]` `:130-138` incl. :132-135
(`f512_midashi_eng`/`f256_player_tex_eng`/`f256_selectgamen_a_eng`/`f256_ad_eng` loads). Screen mint
itself: `create_mode_scene` case 5 `_Scenes.cpp:340-341` (`new TAdSelectGameModeGC(tl_01)`), store
`open_select_game_mode_scene` state=5 `:299-303`. `setup_views` `:46-58`: mode 1 (offline 2P) →
`set_split_screen_views(TAdMultiPlyChrSelectGC::count_selected_slots())`; else `enable_camera`.
`on_local_player_created` `:41` → `sync_char_select_state()` (net play, out of scope).

**Input chain (run_task `:62-83` + cursor `TAdSelectCurGC.cpp:125-192`)**:
- Back: `test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], 2)` ‖
  `test_controller_flag_4c_color(&controller_input_state.keyboard, 2)` `:69` → snd **0x52F16** `:70`
  → `open_time_set_scene()` state 8 `:71` (BACK routes UP to time-set, not title).
- Guide follow: `cached_mode_value != cursor->selection_index()` → `guide->set_line(1,
  get_localized_text_entry(0x15, selection_index()+1))` `:65-68`.
- Nav (cursor): `test_buttons_press_or_repeat_color(&controller_input_state.controllers[0],
  0x10/0x20, 6, 1)` ‖ kbd twin `test_buttons_press_or_repeat(...keyboard, 0x10/0x20, 6, 1)`
  `:141-150` — delay 6 period 1, SAME landed law as T4/T7 (t5 F4); snd 0x54100; wrap 0..`entry_count-1`
  (=2) `:152-157`; gate: `wait_directions_released` requires `test_previous_buttons_remapped`
  0x10‖0x20 both clear `:130-139` — NEW law vs title menu.
- Confirm: `test_pressed_buttons_packed(bank, 4)` ‖ `test_controller_flag_4c_color(kbd, 4)` `:158-160`
  → snd **0x52D01** (same ID as title START) → `confirmation=1`; parent acts on
  `cursor->confirmation_result()==1` `:74-83` → single (6) / multi (7) char-select store.
- `pending_command` switch 0..4 (confirmation set/clear, nav lock) `:172-191` — external drivers
  exist (multi-ple slot flow), inert on our walk.
Note vector (enter→nav→confirm): `scene:create(case5), [ray anim ≤32f], snd:0x54100 ×k, guide:line1(
0x15,i+1), snd:0x52D01, confirm:1, mode:store(6/7), scene:destroy/create` — two-source vs T8 vector.

## 2. SUPPLY DELTA BEYOND THE 13 (machine-listed @pin, dedup vs supply-ask §1)

Greps THIS turn: each name vs supply-ask rows 1-13 + deferred tail (supply §3 tail, census T9 row).

**NEW asks (4 files, zero overlap with the 13 or its deferred list):**

| # | file (stage lowercase) | Consumer | Note |
|---|---|---|---|
| N1 | `f256_player_tex_eng.prs` | `TAdTitleTexGC.cpp:50` | 1-tex archive (`f256_player_tex_eng` `:23-27`); JP twin `f256_player_tex` NOT asked (EN build) |
| N2 | `f256_selectgamen_a_eng.prs` | `TAdSelectTxtGC.cpp:127` | archive carries `f256_selectgamen_a_eng` + `_b_eng` (`:19-23`); button labels BAKED in pixels (no font leg for rows) |
| N3 | `f256_ad_eng.prs` | `TAdSelectCurGC.cpp:224` | 1-tex; distinct loose file from `f256_ad` (title-archive entry 0, title-supply §2) |
| N4 | `AdDrawLineTask.prs` | `TAdDrawLineCtrl.cpp:16,:144-150` | **class change**: `RelocatedFile` blob (0x4800), NOT GVM/GVRT — verify_supply.py must print "no container magic" style receipt (size+fnv only); groups 8/9/0xA used by M4/M9/M10 |

**DEFERRED asks PROMOTED to required-for-T9-genuine (4):** `f512_midashi_eng.prs` (M4; archive also
carries `f512_midashi_eng_b` `TAdTitleGC.cpp:20`), `f256_ad_pic_2.prs` (M1, texnames adpic01..08),
`f256_backtext.prs` (M2), `f128_ray.prs` (M3, 40 tex). `f512_multiplay.prs` stays deferred
(roster row `_Scenes.cpp:112` — multi-play chr-select screen, below this frontier).
**Re-prioritized existing rows:** 11-12 `TextEnglish.pr2/.pr3` now gate guide/banner STRINGS
(blocks 0x13/0x15/0x28) — still zero pixel progress, but T9c's 5 `draw_menu_text` legs count
entry-ids only until the pair + decode seat exist (D-F7-3 law unchanged).

Delta count: **8 new/promoted texture asks** (N1-N4 + 4 promotions), none duplicating rows 1-13.
All N1-N4 + 4 promotions ride the SAME streamed-PRS load grammar as title-supply §1 S1-S3
(`load_streamed_prs_texture` → `%s.prs` → loose disc → PRS → GVMH parse) — no new decode law, EXCEPT
N4 (data-class, §above). Sizes unknown → each arrival is a fmt-discovery event (title-supply §2
law; out-of-{0x09,0xa08,0x0E} ⇒ census stop-2 ride-along).

## 3. HOST GAP TABLE (@HEAD `0e89227`, `git grep` same-turn)

| Leg | Host state | Evidence |
|---|---|---|
| M1-M10 consumer classes | **MISSING** — zero files, zero defs | `git grep -l "TAdSelectGameMode\|TAdBackGC\|TAdBackTxt\|TAdTitleTex\|TAdSelectTxt\|TAdSelectCur\|TAdGuideTxt\|TAdDrawLine\|AdDrawLineTask" HEAD -- host` = 0 hits for all (only `font_test.cpp:1560` comment cites `TAdTitleGC.cpp:108` math; `TAdRay`/`TAdTitleGC` "hits" = that comment + roster names, no code) |
| Scene-level load/free walk (23+7 rosters) | LANDED counted | `gen_ladder9_trial.py:293-330` GMS_ROSTER/LOBBY_ROSTER VERBATIM vs `_Scenes.cpp:103-138`; counted `ld:tex.*` stubs `hg3_trial_seam.cpp:115-117`+ (ad_pic_2/backtext/ray/player_tex) |
| Supply bytes (N1-N4 + 4 promos) | ABSENT | local_assets inventory (supply-ask §6 method) — none of the 8 present |
| T8 F10 swap to case-5 mint | LANDED-ON-PAPER ONLY | t8 presheet not landed at intake; t5 §4 T8 row prices it |
| T9b inputs (nav/confirm/back) | primitives landed, reach MISSING | `test_buttons_press_or_repeat` slice (t6 §1 law `ControllerInput.cpp:660-682`); pump reach gated on 286 flip (t5 §3: zero `pso_input_pump_live` flip sites at HEAD); new law `test_previous_buttons_remapped` gate + mask-2 back + cis-`controllers[0]` (NOT physical bank) for nav — nav reads `controller_input_state`, back reads `controller_physical_port_bank` (spread re-appears here) |
| `snd:0x52F16` | new id, stays counted | zero host `play_sound_effect` def (t5 §3 row) |
| Guide text entries 0x13/0x15/0x28 | counted | no host decode seat (f7_language D-F7-3); rows 11-12 unlanded |

## 4. RUNG PRICING T9a/T9b/T9c (≤3 events each; law-free vs blocked marked)

| Rung | Target | Files | Events | Blockers |
|---|---|---|---|---|
| **T9a** | structure: `TAdSelectGameModeGC` ctor VERBATIM (10 mints, layout consts `:34-36` golden-checked byte-identity vs `git show 8369a016f`), child ctors counted-stub shells, note `scene:create(case5)` off T8's F10 vector | `gen_ladder9_trial.py` E, `hg3_trial_seam.cpp` E | 2 | T8 landed (route) — else standalone direct-mint variant; law-free |
| **T9b** | inputs on walk: nav delay-6/period-1 + wrap-2, `wait_directions_released` gate golden, confirm mask 4, back mask 2 → state-8 store; note vector §1 | `hg3_trial_test.cpp` E | 1 | 286 pump flip MUST land (t5 stop-2; law-free once flipped) |
| **T9c** | draw: steady-state vector ≈41 textured quads (M1 8+poly, M2 1, M4 8, M5 2, M6/7 16, M8 6) + 5 `draw_menu_text` + line-prims, entry anims typed (ray 32-f, backtext 15-f cycle, slides); synth silhouette + `preview.sh modesel-*` subject (frames-genuine grammar, exit-3 loud) | new `host/gx/dl/**` modesel driver leg (census open-Q 5 separate-binary law), `gx_dl.mk` E, `preview.sh` E | 3 | a3-fix seat (CLUT/palette colors convicted @stamp); 8 supply files gate GENUINE pixels only (synth leg legal without — synth-never-owner-art law); footage §5 for ±0 anchor |

## 5. FOOTAGE ASK JOINS (supply-ask §1b class, zero extraction cost)

ONE capture: mode-5 screen at rest (both buttons + banner + guide lines visible) + one mid-entry
frame (ray sweep). What it settles: (a) MILESTONE NAME — this screen vs `TAdStorySelectGC`
(mode 4) — §0; (b) banner text band — title idx 4 reads tex 0 `f512_midashi_eng` v-band
0.3125..0.390625 (`TAdTitleGC.cpp:67-69,:137`) — pixel-anchor only footage can confirm; (c)
button-label bake (N2 rows 6/7) vs any overlaid text; (d) back-color regime + blend order anchors
for T9c gates (same law as t4-presheet H-5 title ask). Rides tonight's §1b ask table as row 3;
no new staging dir, nothing committed.

## 6. HONEST TOTAL TO "EPISODE SELECT ON SCREEN" (from HEAD `0e89227`, tonight's queue lands)

Assumed tonight: a3-fix seat, 286 flip (inside 286's event), T6a/T6b, T7, T8. Remaining events:
T9a 2 + T9b 1 + T9c 3 = **6 new seat events**, i.e. ~7 with T8 re-anchor slack, cap-to-cap on
landplan serialization. Structural on-screen walk (synth-flagged silhouettes, counted text/snd):
reachable in ONE seat session after T8 lands — earliest tomorrow. Owner-visible GENUINE episode
select: +8 supply arrivals (§2) + footage (§5) + fmt-discovery event per new archive — supply-sitting
gated, not event-gated. No path to genuine pixels from tonight's bytes alone: title-lane assets
(`Title_eng`, hyouji set) do NOT serve this screen.

## 7. STOP-CONDITIONS + OPEN QUESTIONS

Stops (additive; t5 §6 + census §5 govern otherwise):
1. Naming: no owner artifact labelled "episode select" before §5 footage settles §0.
2. N4 class error: `AdDrawLineTask.prs` routed through any GVM/GVRT walk = STOP (RelocatedFile data
   blob; receipt size+fnv only, verify_supply "no container magic" branch).
3. fmt outside {0x09, 0xa08, 0x0E} on any of the 8 → census stop-2 (STOP, census, ask).
4. [post-v5] merge: any cite to `TAdSelectGameModeGC_802C4748.*` = stale; re-derive vs `8369a016f`.
5. Driver-side pump or nav-on-bank: T9b reads cis `controllers[0]` for nav but physical bank for
   back/confirm — collapsing the two sources = wrong law (t5 §3 four-way spread).
6. a3-fix unlanded ⇒ T9c genuine-color legs HOLD; synth/geometry legs legal.
7. Guide strings never fabricated: entry-ids counted until TextEnglish pair + decode seat (D-F7-3).

Open questions:
1. Does the milestone want `TAdStorySelectGC` (episode picker, one hop further: chr-select →
   story-select) instead? If yes, T9c draw legs re-anchor to that scene; this census's supply
   delta partly still applies (M1-M4 are shared `TAd*GC` classes — verify at that census).
2. `f256_selectgamen_b_eng` tex row: any screen state uses sub-tex 1 (`row>8`)? Inert here —
   parked for multi-confirm frontier.
3. `pending_command`/nav-lock drivers from multi-player flow — inert on offline walk; confirm
   countable as never-fired.
4. M5 rest_pos[0] (205,421) rect built but `render_status_pair` draws rects[0],[1] only — third
   rect unused here or elsewhere? (bytes-time question, no ask.)
5. `apply_bgm_col_ctrl("advr.adx")` on mode 5 (creatures `create_mode_scene` `_Scenes.cpp:330`) —
   audio lane stays counted; owner confirm no footage-audio expectation.

Discipline: zero builds, zero launches; era reads object-level @`8369a016f` (submodule untouched);
host reads at HEAD `0e89227`; disc paths never printed, local_assets path-class names only, bytes
never committed; no kanban; own-path add exactly one doc; no -A, no amend, no push.
*Claims==stat: docs/p3-t9-census-1.md*
