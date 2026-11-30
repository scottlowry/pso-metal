# P3-TITLE-CENSUS-1 — era logo-exit → title-screen chain, host gaps, supply, priced rungs (2026-11-30)

Zero-build census (card t_titlecensus). Repo tip at intake: `817c268` (git log same-turn; task
brief's "3c068e8" is `3c086e8`, one commit back — both predate this doc, no conflict). Submodule
`external/pso-decomp` READ-ONLY detached @`6b38b53837` (gitlink untouched; every era cite below is
`git show 6b38b53837:<path>` object-level THIS turn). Tip `8369a016f` locally fetchable THIS turn:
re-pin v4 band moves/renames flagged inline with **[tip]** (era-symbol names existing at only one
pin are always marked which pin). Companion sheets read in full THIS turn: AGENTS.md,
p3-first-window-1 (M1-M6/B1 gaps + R-a..R-d), p3-rc-prep-1 (R-c hunk map), p3-rbcd-plan-1 (serial
landing law), p3-supply-gap-1 (12-file staging ask), p3-input-live-1 + p2-rd-input-1 (pump live).
Discipline: zero builds, zero launches, zero disc reads; own-path add exactly one doc; no -A,
no amend, no push; disc paths never printed, local_assets path-class names only.

## 1. ERA CHAIN MAP — logo exit → title on screen @`6b38b53837`

The title is **NOT its own main-phase hop from boot**. The era boots: logo (phase 1) → **trial
agreement phase 10** → within phase 10 the mode-scene machine walks trial(23) → time-set(8) →
title(0). `TTitleScene` is the title-screen scene class; the "PRESS START" prompt is its
`TTitleMenu` child drawing sprite records — no font text on the title look.

Dispatcher legs (all cites @pin):

| # | Era leg | Cite | What it is |
|---|---|---|---|
| L1 | `TLogo::run_task` state 7 → `request_main_phase(0xA)` | `src/pso/ui/TLogo.cpp:194` **[tip: `request_main_phase(MAIN_PHASE_TRIAL_AGREEMENT)` at `TLogo.cpp:194` @8369a016f]** | the ONLY boot-time exit request from logo |
| L2 | `request_main_phase` = `next=phase; result=1` | `src/pso/ui/keyboard/SystemBootInit.cpp:219-222` | sets transition; loop consumes at `:377-392` (`main` `:365`, `main_phase_table` `:340`) |
| L3 | `TLogo::exit_logo_scene` | `src/pso/ui/TLogo.cpp:117-121` | teardown only (delete layer children, reverse callback table, render_tick) — carries NO phase logic |
| L4 | Phase-10 row = `{ TAdMultiChgGameModeGC::init_trial_agreement_phase, run_game_mode_select_frame, TLobby::release_scene_resources }` | `SystemBootInit.cpp:351` **[tip: exit renamed free `release_scene_resources`, `SystemBootInit.cpp:354` @8369a016f]** | title appears while `cur==10` |
| L5 | `init_trial_agreement_phase` = `init_game_mode_select_scene` + `open_trial_agreement_scene` + `render_tick` | `src/pso/ui/frontend/TAdMultiChgGameModeGC_8023E7A8.cpp:541` | scene-init body `:448-492`; runs `game_mode_select_scene_callbacks` (23 rows `:105-129`) then `lobby_scene_release_callback_table` (7 rows `:132-140`) — **`initialize_lobby_title_scene` loads title art HERE (`:133`), before any title scene exists** |
| L6 | `run_game_mode_select_frame` scene machine (state 1 destroy → state 2 `create_mode_scene`) | `TAdMultiChgGameModeGC_8023E7A8.cpp:494-530`, pump pair `:511-512` | per-frame update for phase 10 |
| L7 | Trial agree: `TAdTrialAgreementGC::on_agree` → `open_time_set_scene` (mode 8, change_state 1) | `src/pso/ui/frontend/TAdTrialAgreementGC.cpp:40`; `TAdMultiChgGameModeGC_8023E7A8.cpp:283-287` | decline = `request_main_phase(0)` (`TAdTrialAgreementGC.cpp:39`) → main loop exits → `shutdown_and_reset_system` (`SystemBootInit.cpp:394`) |
| L8 | Time-set confirm: `TAdTimeSetGC::apply_settings` — **`state == NULL` → `change_state(1)` EARLY-RETURN**; non-NULL tail = set_language/gains/init_sound_mode/unload+load lobby callbacks/`open_title_scene` | `src/pso/ui/frontend/TAdTimeSetGC.cpp:885-899` | **THE gate to title**: `get_global_state` returns the SystemSaveData payload (`TAdSinglePlyChrSelectGC::get_global_state` decl `include/pso/ui/frontend/TAdSinglePlyChrSelectGC.h:74`, `system_save_payload` extern `:255`; def slice host-cited `src/pso/ui/frontend/TAdSinglePlyChrSelectGC_8001ED80.cpp:5-7`; host witness: payload NULL until boot-init/memcard) |
| L9 | `open_title_scene` = sync + mode 0 + change_state 1 | `TAdMultiChgGameModeGC_8023E7A8.cpp:313-317` | store-level, no phase hop |
| L10 | `create_mode_scene` case 0 → `new TTitleScene(tl_01)` | `TAdMultiChgGameModeGC_8023E7A8.cpp:336-338` | mint |

`TTitleScene` anatomy (draw vs logic-only):

- **Logic**: `run_task` `src/pso/ui/frontend/TTitleScene.cpp:289-317` — card-slot probe re-check
  (`TAdMultiChgGameModeGC::open_time_set_scene()` fallback `:298`), attract tick/timeout
  (`:301-315`, timeout `0x4B0` NTSC `:348-352`; attract exit idle = request_main_phase(3) movie `:314`),
  `dispatch_title_choice` `:277-286`.
- **Ctor** `:336-382`: sets fallback phase 1 (`:343`), mints `TTitleBackground` (`:353`),
  `TTitleMenu` (`:354`), `TUnk_804EE470` overlay (`:355`, class-at-pin; **[tip]** split/renamed —
  `include/pso/ui/TTitleLogo.h` exists @8369a016f, name moved, do not assert this symbol at tip),
  BGM `title.adx` (`:360`), 640×480 view override + scissor (`:361-373`), 3 particle controllers
  (`:374-379`), `TScreenFadeIn` (`:380`), `TItemReverseTechCtrl::create` (`:381`).
- **Draw side** (what lands pixels):
  - `TTitleScene::render()` is EMPTY — `TTitleScene.cpp:287`. Drawing lives in the children:
  - `TTitleBackground::render` `src/pso/ui/frontend/TTitleBackground.cpp:126-137`:
    `render_logo_with_default(list, 0xD, -1, -150)` + pulse quad (`:25-50`, tex `0xC`, additive) +
    `draw_title_background_layer(list, 3, -1, -130)` + `draw_title_rings` (`:73-123`, tex 11/12,
    rotated quads via `draw_rotated_quad`, additive). Tile helper `draw_title_background_quads` =
    8-textured-quad loop `src/pso/ui/frontend/TitleBackground.cpp:18-52` (same wire shape as the
    landed logo settled-plate: begin_screen_draw/set_texture_list/set_draw_texture_and_color/
    draw_textured_quad_at_depth).
  - `TTitleMenu::render` `src/pso/ui/TTitleMenu.cpp:81-123`: state 0 = PRESS-START sprite record
    `0xA` with sine-wave alpha (`update_title_prompt` `:46-55`, `wave = 1+sin(182.04445*(frame%120*3))`,
    `color.a` modulation via `set_constant_material` `:92`); state 1/2 = menu records `0xB..0xE` +
    cursor triples `:97-115`. Input: start = `test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], 8)`
    ‖ keyboard mask 4 (`:48`); cursor `:61/:68` (0x10/0x20 press-or-repeat), select mask 4 (`:75`).
  - Sprite draw primitive: `TLobby::draw_with_camera` `src/pso/unk/TLobby_801E2F94.cpp:49-53` **[tip:
    free `draw_with_camera`, `src/pso/render/ScreenSpriteDraw.cpp:48` @8369a016f]** →
    `draw_screen_sprite` `src/pso/unk/TLobby_80228154.cpp:32-107` **[tip: moved to
    `src/pso/map/FloorTransition.cpp:31` @8369a016f]** — quad math + flags (1 rotate, 2 tint,
    4/8 uv flip, 0x20 additive) then ONE `draw_textured_quad_at_depth` (`:105`).
  - `TUnk_804EE470::render` `src/pso/ui/TitleTextures.cpp:22-45`: two big textured quads (tex 1,2 =
    `f256_psotitle`/`f256_psotitle02`) at depth 0.1 — the PSOT banner.
  - Sprite tables (pure data, copy verbatim): `title_texture_entries[21]` `TTitleScene.cpp:57-79`,
    `title_sprite_frames[46]` `:109-156`, `lobby_record_table[46]` `:161-208`,
    `title_texture_filename_table` = `{"Title","Title_eng",×4}` `:213-215`.
  - Art supply: `initialize_lobby_title_scene` `:393-402` → `load_streamed_prs_texture("Title_eng",
    &title_texture_list)` `:398` → `%s.prs` route `src/pso/player/TObjPlayer_8023E480.cpp:37-48` (`sprintf("%s.prs")`
    `:40` → `load_disc_file` `:41` → `prs_decompress_buffer` `:47` → `load_gvm_texture_archive`
    `:48` — streamed GVM archive, same family as `logo_e`).
- **Alternate title entry (NOT boot)**: phase 2 `init_title_phase` `SystemBootInit.cpp:343` **[tip:
  `:346`]** = same `open_title_scene` body `TAdMultiChgGameModeGC_8023E7A8.cpp:546`; only boot-time
  requester at pin is `request_main_phase(2)` from `src/pso/ui/frontend/EndingSequence.cpp:98`.
  Census lane for "tonight" must ride L1-L10, not the phase-2 shortcut.

## 2. HOST GAP TABLE @HEAD `817c268`

| Era leg | Host state | Host cite / note |
|---|---|---|
| L1-L3 logo exit + `request_main_phase(0xA)` | **LANDED** | `host/bringup/gen_ladder7_runframe.py:108-109` (real slice), `bringup.mk:195/:199` (needles incl. `request_main_phase(0xA)`); walk `cur 1->0xA` through REAL dispatcher = `host/bringup/hg3_walk_test.cpp:3-4,:75-76` (BRINGUP4) |
| L4-L5 phase-10 init + callback tables | **LANDED (counted loaders)** | `host/bringup/gen_ladder9_trial.py` (S11 roster, `:118` `ld:lobby.init_title_scene`/`ld:tex.*` note legs), `host/bringup/hg3_trial_seam.cpp` (14 `ld:` counted stubs); dispatcher table copy `gen_ladder8_walk.py:188-285` |
| L6 scene machine (destroy→create) | **LANDED** | `gen_ladder9_trial.py:182-188`, `hg3_trial_test.cpp:327,331` |
| L7 agree → mode 8 | **LANDED (store level)** | `gen_ladder9_trial.py:132-136` (`open_trial_agreement_scene`/`open_time_set_scene`/`open_title_scene` verbatim), `hg3_trial_test.cpp:163-166` |
| L8 apply_settings tail | **PARTIAL — THE BLOCKER** | slice verbatim `gen_ladder9_trial.py:280-291`; O1 rest = NULL-payload early-return, title era-unreachable: `hg3_trial_test.cpp:343-352`; branch-load-bearing canary already exists `:353-367` (non-NULL payload flips tail, restored next statement) |
| L10 `create_mode_scene` case 0 → TTitleScene | **LANDED as COUNTED SHELL** | `hg3_trial_seam.cpp:182` (`g9_title_ctor++` only), `include/ladder9_trial_prelude.h:99-100` "COUNTED shell — S16/HG3-282 owns the real ctor"; arm test `hg3_trial_test.cpp:218-221` |
| TTitleScene real ctor (children, view override, particles, fade, TItemReverseTechCtrl) | **MISSING** | zero host refs to `TTitleBackground`/`TUnk_804EE470`/`TItemReverseTechCtrl`/`create_particle_controller` (grep same-turn) |
| `initialize_lobby_title_scene` real (Title_eng.prs load + texlist bind) | **MISSING** | counted `ld:` stub only; `load_streamed_prs_texture` zero host defs (grep same-turn); logo precedent = env-fed supply `host/gx/dl/gx_logo_driver.cpp:656,:701-708` (`GX_LOGO_GVR`/`GX_FRAMES_GVM` fail-closed grammar) |
| `draw_screen_sprite` / `draw_with_camera` | **MISSING (body)** | symbol appears only as comment/consumer name in `host/bringup/gen_ladder6_slices.py`/`ladder6_test.cpp`; no promoted body repo-wide (grep same-turn) |
| `TitleBackground.cpp` 8-quad helper + rings/pulse (`draw_rotated_quad`) | **MISSING as era slice**; wire-shape precedent LANDED | logo settled-plate 8-quad native composition `host/gx/dl/gx_logo_driver.cpp` (R-d2, commit `2281750`); `draw_rotated_quad` zero host hits |
| `TTitleMenu` prompt/menu render + start/cursor input | **MISSING** | input pump itself LIVE (HG3-286 flip, `docs/p3-input-live-1.md` §1-2; seam `host/bringup/ladder7_seam.cpp:135-136`), TTitleMenu consumer legs never promoted |
| `title_texture_entries/sprite_frames/lobby_record_table` data | **MISSING** | pure verbatim tables, no host copy yet |
| Present/gate grammar | **LANDED** | `host/gx/preview/preview.sh` `menu`/`frames-genuine` subjects; CMPR+CI8/CI4 decode landed (`3d1bf05`, `2281750`); nearest regime accepted (`3c086e8`) |
| 0xA→title phase walk status | **Unlanded by era law**: no phase walk exists — title is a *scene-store walk inside phase 10* gated solely on L8 payload; phase-2 row exists in host table copy but is ending-only era-path | — |

No rung in this census needs a scene class with ZERO host presence worse than stated:
`TTitleScene` has a counted shell; `TTitleMenu`/`TTitleBackground`/`TUnk_804EE470` have zero —
priced as rungs T3/T4 below, no optimism tax.

## 3. SUPPLY INVENTORY for the title look

| Asset | Needed for | In 12-file staging ask? | Route/state |
|---|---|---|---|
| `Title_eng.prs` (decompressed-staged as `Title_eng.gvm`, 21 textures `f256_ad`, `f256_psotitle`, `f256_psotitle02`, `f256_titlealpha01..08`, `f512_mahoujin`, `f512_mahoujin_b`, `s256_1st_title01..08`; names `TTitleScene.cpp:57-79,:213-215`) | ALL title pixels (banner, rings, pulse, PRESS START, menu sprites) | **NO — NEW ask** | same PRS→GVM family as row 16 `logo_e.prs` (p3-supply-gap §0); stage decompressed like `logo_e.gvm`; data.json silent (658 rows are .rel/.pr2/.pr3 only, p3-supply-gap §0) |
| `f512_midashi_eng.prs` (title banner for mode-select screens, `src/pso/ui/frontend/TAdTitleGC.cpp:21,:40-43`) | NOT needed for TTitleScene itself (TAdTitleGC belongs to TAdMultiChgGameModeGC scene case 11 `:361`) | NO — deferred, do NOT stage tonight | optional; only if we ever walk case 11 |
| `f256_ad_pic_2.prs`, `f256_backtext.prs`, `f128_ray.prs`, `f512_multiplay.prs` | phase-10 INIT loaders (`TAdBackGC.cpp:90`, `TAdBackTxtGC.cpp:86`, `TAdRayGC.cpp:160`) | NO — **not required**: host walk counts these loader stubs; title pixels come only from `Title_eng` | new ask ONLY when those scenes get draw rungs |
| `title.adx` (BGM, `TTitleScene.cpp:360`) | audio | out of scope (audio lane) | counted stub sufficient |
| Font `S18all04.fon` + `b256_menutext01_e.gvp` | **NOT needed for title look** — PRESS START/menu are sprites, no font text on TTitleScene | already PRESENT (p3-supply-gap rows 13-14); R-b landed (`04fc1a1`) | n/a |
| SystemSaveData payload (not a disc asset) | L8 tail arm | host witness `system_save_payload` NULL (hg3_trial_test.cpp:150); memcard lane `docs/p2-memcard-1.md` proves no-card boot = time-set rest | stand-in mint, T1 |

**Net: exactly ONE new staging item — `Title_eng.prs`** (add to the staging pass; ABSENT today,
0/12 arrivals unchanged since p3-supply-gap-1 — rc-prep §3 re-verified that census, this turn adds
nothing new to local_assets). Fallback stand-in if staging misses tonight: synthetic GVM via
`host/bringup/fake_disc/gen_gvr_fixture.py` grammar (generator-reproducible per AGENTS §2), clearly
flagged non-era pixels.

## 4. RUNG LIST (serial seat order tonight; ≤3 build events each; gates anchored on era law or
owner image — NEVER on our own decode)

| Rung | Target | Files | Events | Gate sketch (anchor) | Pre-authorable? |
|---|---|---|---|---|---|
| **T1** | Title MINTS through real chain: transient non-NULL SystemSaveData stand-in (HG3.281c canary grammar promoted to a golden leg) → apply_settings tail → open_title_scene → change_state machine → `create_mode_scene` case 0 → shell ctor count | `host/bringup/hg3_trial_test.cpp` EDIT only | 1 | era-order note vector matches `TAdTimeSetGC.cpp:885-899` tail sequence + `TAdMultiChgGameModeGC_8023E7A8.cpp:313-317,:336-338` (VERBATIM slices already in tree — meter = notes/counters, two-source vs era file order) | YES — leg text derivable zero-build from landed slice + canary precedent |
| **T2** | `initialize_lobby_title_scene` REAL supply leg: promote `TTitleScene.cpp:393-402` slice + texlist data tables; feed GVM bytes via fail-closed env on the trial/gx supply grammar (`GX_LOGO_GVR` precedent `gx_logo_driver.cpp:701-708`); parse GVRT directory (count/names/fmt) | `host/bringup/gen_ladder9_trial.py` or new gen slice + `ladder9_trial_prelude.h` E, `hg3_trial_seam.cpp` E, doc | 2 | era-law: 21-name texlist byte-identical vs `git show` of `TTitleScene.cpp:57-79`; archive header parse vs `psoLoadTexture.cpp` GVMH law (p2-oracle); fail-loud on absent env (rc=2 grammar) | PARTIAL — discovery event needed: GVRT fmt codes + palette entries inside real `Title_eng.gvm` (unknown: CI8+TLUT vs CMPR vs C16 — decode laws for all three landed, routing needs the bytes) |
| **T3** | TTitleScene ctor real (children counted first: TTitleBackground/TTitleMenu/TUnk_804EE470 promoted as ctor+run_task shells; view-override + fade + particles stay counted per first-window §4 rejections) | `hg3_trial_seam.cpp` E, `ladder9_trial_prelude.h` E, `gen_ladder9_trial.py` E, doc | 1-2 | note-vector == era ctor order `TTitleScene.cpp:336-382` line-by-line (store-level, two-source) | YES — slice anchors fixed at pin; ctor order is era law |
| **T4** | Title DRAW: promote `TitleBackground.cpp:18-52` (8-quad tile law — R-d2 plate machinery shape), `draw_screen_sprite` quad math (`TLobby_80228154.cpp:32-107`, VERBATIM slices via gen), `TTitleMenu::render` records 0xA/0xB-0xE + alpha-wave law (`TTitleMenu.cpp:46-55,:81-123`), `TUnk_804EE470::render` 2 quads; replay rides landed gx_dl QUADS/POS3F32/CLR1U32/TEX0 wire (p3-first-window §1.2); **additive blend (0x20 flag + pulse/rings) stays OPAQUE, disclosed deviation** (B1 precedent, first-window §2) — alpha rides color0 word, no BP decode | `host/gx/dl/` new title driver seat (gx_dl.mk seat, mirror `gx_menu` grammar) + dl.h tables E | 3 | owner-image: `preview.sh` PNG of dump-hook `/tmp/title_dump.ppm` vs footage screenshot of PSO EP1 US title (owner-supplied image, same class as logo acceptance `3c086e8`); era-law: per-quad vertex words byte-derived from promoted tables (builder==concrete two-source, rb/rbcd-plan §3 law) | NO — needs seat (build events) but all table data pre-types from pin |
| **T5** | On-screen present + eyeball: title on real NSWindow via `frames-genuine` grammar (window-id screencapture + dump-hook byte-diff double gate, R-d precedent) + blink animation leg (frame%120 sine alpha) | `preview.sh` E (one hunk, menu-style block), title driver E | 1-2 | owner eyeball verdict on settled plate (accepted regime = nearest, `3c086e8`); canary: plant wrong texid bind — named ±0 cells MUST trip | NO — seat |

Total ≤ 9-10 events, all serial, disjoint-ish: T1/T3 touch bringup seam files, T4/T5 touch
`host/gx/dl/**` + preview.sh — no collision with the in-flight R-c/R-d4 gx_menu surface (rc-prep §1
zones untouched by these files except preview.sh, which rides a SEPARATE block from `:180-188`).
Re-pin v4 hazard: T2/T4 era slices anchored at pin names — lane intake must re-anchor needles at
tip if v4 lands mid-night (names at tip marked **[tip]** above: `release_scene_resources`,
`draw_with_camera`→`ScreenSpriteDraw.cpp`, `draw_screen_sprite`→`FloorTransition.cpp`,
MAIN_PHASE_* enums; per p3-repin-426-1 annex #427 all TLogo reads survive).

## 5. STOP-CONDITIONS + OPEN QUESTIONS

Stop conditions (any ⇒ STOP, receipt, never paper over):
1. `Title_eng.prs` absent from staging AND synthetic fixture cannot carry 21-name texlist → T2
   lands parse-only, T4 STOPS (owner eyeball of fake pixels is not a milestone).
2. Real `Title_eng.gvm` GVRT fmt outside landed decode set {CI4,CI8/CMPR} → STOP, census, ask.
3. `draw_rotated_quad`/rings need a GP or vertex-transform the replay lacks (LINES-class surprise)
   → rings OMIT (disclosed), PRESS-START leg continues.
4. Any byte-green suite (hg3_walk/ladder7/hg3_trial/menu 13/13/frames) drifts on T1-T3 → revert,
   report; the trial vector is strict (hg3_trial_seam comment law).
5. Re-pin v4 lands and a needle we slice is missing at tip without a **[tip]**-mapped twin → STOP
   that slice only, pin-flag in receipt; never assert a one-pin name unmarked.
6. If Scott rejects the transient-payload stand-in for T1 (O1 = "no card shim" doctrine,
   hg3_trial_test.cpp:349), title tonight requires the memcard/SystemSaveData lane first — escalate.

Open questions:
1. Does the phase-10 trail want trial-agreement INTERACTIVITY (scroll window 285/286+ legs) before
   confirm, or is T1's store-level arm (canary-promoted golden) accepted as the walk witness?
   (Precedent: HG3.281c is store-level, "not a walk" — lane/owner decides.)
2. `TTitleMenu` state-2 menu records 0xB-0xE: text baked in `s256_1st_title*` sprites vs additional
   runtime text — resolvable only from `Title_eng.gvm` pixels; if text, G4 rows feed in.
3. Palette source for title GVRTs (in-archive CLUT vs separate `.gvp`) — pin code is silent
   (`load_title_texture_resources` empty, `src/pso/ui/TitleTextures.cpp:55-56`); T2 discovery event.
4. Attract-mode auto-advance to movie phase (`TTitleScene.cpp:307-315`) — out of tonight's scope;
   confirm the attract_timeout counter stays counted.
5. Whether T4 rides the existing `gx_menu` seat (shared `menu` subject, H3 law) or a NEW
   `title` preview subject (H3's conflict warning applies to shared lines :6/:52/:210/:316) —
   seat's call at intake, this census recommends a separate driver binary, shared subject grammar.

Discipline: zero builds, zero launches; era reads object-level @`6b38b53837`, tip `8369a016f`
read-only object-level for delta verification only, submodule checkout + gitlink untouched;
host reads `git show HEAD:<path>`/`git grep HEAD`; disc paths never printed, local_assets
path-class names only, bytes never committed; no kanban/board files; own-path add exactly one doc;
no -A, no amend, no push.
*Claims==stat: docs/p3-title-census-1.md*
