# P3-T5-CENSUS-1 — title present rung typed, START-press FURTHER chain @tip pin, input-pump gap table, T6+ pricing, honest acceptance definition (2026-11-30)

Zero-build census (card t5census1). Repo HEAD `c694b46` same-turn (`git log`; brief's `2ffdbbd`
verified ancestor THIS turn). Submodule `external/pso-decomp` reports pin `8369a016f` same-turn
(`git submodule status` — REPIN-426-2 detached; v5 typing seat live). **Every era cite below is
`git show 8369a016f:<path>` object-level THIS turn, pin `8369a016f`**; old-pin `6b38b53837` cites
are marked **[old-pin]** and flagged where the recipe moved them **[post-v5]**. Companions read in
full THIS turn: AGENTS.md, p3-title-census-1 (T5 row), p3-t4-presheet-1 (PRESS START LIST-B,
SG-1..5, structural gates), p3-title-supply-1 (GX_TITLE_* grammar, title-synth/title-genuine,
fallback), p3-input-live-1 + p2-rd-input-1 + p3-rd-tree-1 (pump state), p3-a3-impact-1 §2 +
p3-landplan-1 (a3 flip-vs-law-free sets). Host reads `git show HEAD:<path>`/`git grep HEAD` +
working `host/gx/dl/gx_dl.mk`/`preview.sh` THIS turn. Discipline: zero builds, zero launches, zero
disc reads; disc paths never printed; local_assets path-class names only; own-path add exactly
this one file; no -A, no amend, no push; no kanban; Scott Lowry identity.

## 1. T5 TYPED PRESENT-RUNG — preview subjects, settled-presentation semantics, artifact spec

**Subjects (supply §5 grammar, typed):** `preview.sh title-synth` → `build/gxdl/bin/gx_title` with
`GX_TITLE_SYNTHETIC=1` + fake_disc `title_synth.gvm`, PNG marked SYNTHETIC; `preview.sh
title-genuine` → `GX_TITLE_GVM=<path-class>` (+`GX_TITLE_SLICES` when sidecar derived), exit-3
loud-UNAVAILABLE when absent (frames-genuine grammar, `preview.sh:54-55` case line + usage line +
`OUTDIR` law `:59-60` — OUTDIR must live OUTSIDE the repo, proof frames never committable).
Landplan EV-3 note: preview.sh dispatch family (`:6` usage, `:54` case, `:55` usage-repeat) is the
T4/T5 shared-hunk zone — title block stays SEPARATE (census open-Q 5: separate driver binary
`gx_title`, shared subject grammar; grep same-turn: preview.sh has ZERO title subjects today).
`GX_TITLE_EXIT=<n>` frames the blink leg (rides `GX_FRAMES_EXIT` inheritance, no forced export).

**Settled-presentation semantics — era title vs landed logo plate (what the era presents per-frame
@`8369a016f`):**
- Logo "settled plate" (accepted regime `8b9f29e`): ONE composed plate per frame, no animation
  state, no input consumption — present is idempotent.
- Title is STATEFUL: every frame `run_game_mode_select_frame` fires `controller_stuff` +
  `update_keyboard_input_frame` (`TAdMultiChgGameModeGC_Scenes.cpp:509-510`) + `render_tick`
  (`:527` → `present_frame` at vsync, `gjSystem.c:59-61` [old-pin region]); children update +
  draw in ctor order via `TObject::render_nodes`: `TTitleBackground::run_task` `frame++`
  (`TTitleBackground.cpp:139-141`), `TTitleMenu::run_task` `frame++` + state machine
  (`TTitleMenu.cpp:126-139`), per-frame draw vector = 22-23 GXBegins (t4-presheet §1.6), where
  pixel content depends on `frame%120` (wave), `frame%300∈[150,170]` (pulse), `frame<<16/900`
  (ring angle). So T5 "present" = **plate re-emitted per frame with the SG-3 color0 byte stream
  riding the wire** — a static single-frame capture is NOT the era's title; the accepted artifact
  is a multi-frame capture (N≥121 frames ⇒ full sine period; `GX_TITLE_EXIT` frames).
- Draw-pass order (t4 §1.6, re-confirmed at tip): bg 8 opaque quads (tex 13..20) → pulse quad
  (tex 12, windowed) → 8 blend quads (tex 3..10) → 5 additive ring quads (tex 11/12) → menu
  record 0xA (state 0) → overlay `TTitleLogo` 2 quads (tex 1/2) **[post-v5]** `TUnk_804EE470` →
  ctor site now `new TTitleLogo(tl_clipout)` `TTitleScene.cpp:340`, `include/pso/ui/TTitleLogo.h`
  exists at tip — never assert `TUnk_804EE470` at this pin.

**Owner-eyeball artifact spec (capture-model rule, stated plainly):** the acceptance artifact is a
`title-genuine` preview.sh capture (window-id screencapture + dump-hook byte-diff double gate,
R-d/T5-row precedent). Per-element synth-vs-era honesty at first landing:

| Element | Geometry/motion | Pixel values |
|---|---|---|
| PRESS START (rec 0xA) | era-law typed (t4 §1.4 concrete LIST-B; wave = SG-3 era formula) | **synthetic silhouette** until `Title_eng` bytes land (supply §4 pattern) — synth NEVER counts as owner artifact (only SG-5 shape gate) |
| banner/tiles/rings/pulse | era-law typed (t4 §1.2/§1.5) | era pixels ONLY via `title-genuine` (texids 1..13..20 unbound on synth — fail-loud, supply §4) |
| menu rows 0xB..0xE | era-law typed (t4 §1.4) | pixels + text-baked question (census open-Q 2) HOLD |

No synthetic-color placeholder may stand in an owner-judgment frame: if bytes are absent, the
T5 owner gate is STOPPED (census stop-1), not substituted.

## 2. FURTHER CHAIN — what happens on START press at title @`8369a016f`

TTitleMenu is a 3-state machine; there is NO main-phase hop on press — the swap rides the phase-10
scene-store machine (`game_mode_scene_change_state`), except cursor-3 (keyboard) which IS a phase
hop. F-legs with cites:

| # | Leg | Cite @pin | Fact / note |
|---|---|---|---|
| F1 | frame pump | `TAdMultiChgGameModeGC_Scenes.cpp:492,:509-510,:527` | `run_game_mode_select_frame`: pump pair + `render_tick`; **file split [post-v5]**: census [old-pin] `TAdMultiChgGameModeGC_8023E7A8.cpp:494-530` → `TAdMultiChgGameModeGC.cpp` + `_Scenes.cpp` at tip |
| F2 | START read | `TTitleMenu.cpp:47-54` | `test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], 8)` ‖ `test_controller_flag_4c_color(&controller_input_state.keyboard, 4)` → `play_sound_effect(0x52D01)` `:51`, `state=1` `:52`; wave keeps updating in state 0 only |
| F3 | menu appears | `TTitleMenu.cpp:82-124` | state≥1: record 0xA NOT drawn (state-0 branch); rows `0xB..0xE` loop + cursor triples (`cursor+0xF/0x13/0x17`, fixed frames) + `set_additive_blend`/`set_default_alpha_blend` pair; PRESS START visually REPLACES with 4 menu rows + cursor — same background still rendering |
| F4 | cursor nav | `TTitleMenu.cpp:58-79` | up/down `test_buttons_press_or_repeat_color(…, 0x10/0x20, 6, 1)` ‖ cis-keyboard twin, wrap 0..3, sound `0x54100`; confirm mask 4 (pad) ‖ keyboard mask 4 → `state=2` + sound `0x40042309` |
| F5 | scene dispatch | `TTitleScene.cpp:274-302` → `:262-271` | `run_task` calls `dispatch_title_choice` while `attract_tick < attract_timeout`; guard = `transition_controller->is_title_choice_confirmed()` (`TTitleMenu.cpp:41-43`: `state==2`); `set_fallback_main_phase(MAIN_PHASE_TITLE)` `:264` |
| F6 | fade mint | `TTitleScene.cpp:44-50` | `start_offline_seq()`: first call mints `new TScreenFadeOut(tl_fade, queue_destruction_and_cleanup)` + `flags|=2`; returns `flags&4` = 0 until fade completes |
| F7 | fade run | `TScreenFadeController.cpp:60-81` | ctor `:60`; `run_task` `:72-81`: `alpha += 8.0f`/frame, at ≥255 → callback once + `suspend_update` — **32-frame fade-to-black**; render pass = black poly `draw_polygon_2d(&q,4,0x16,-1e+01f)` `:55` |
| F8 | teardown | `TTitleScene.cpp:215-220, :228-243` | callback `queue_destruction_and_cleanup` → `hide_title_layers_and_release`: `flags|=4`, `disallow_rendering()` on title/menu/overlay, `queue_destruction` × `transition_children[3]` |
| F9 | handler hop | `TTitleScene.cpp:267` + table `:93-98` + `TitleTextures.cpp:68-70` | `get_transition_cursor` = menu cursor; `state_handler_pmf_table[cursor]`: 0→`enter_chg_game_mode` (`:261`)→`open_ex_net_confirm_scene` mode `0x15` (`_Scenes.cpp:217-221`); 1→`enter_game_mode_change` (`:260`)→`open_select_game_mode_scene` mode 5 (`:299-303`); 2→`request_change_game_mode` (`:259`)→`open_dialing_select_scene` mode 3 (`:182-186`); 3→`open_keyboard` (`:258`)→`request_main_phase(MAIN_PHASE_MODEM_CHECK)` — the ONLY phase hop in the chain |
| F10 | scene swap | `_Scenes.cpp:492-507` (state machine) + `:316+` (mints) | `change_state=1` → next frame `queue_destruction()` on old scene `:498` → state 2 → `create_mode_scene`: case 21 `TAdExNetConfirmGC` `:391`, case 5 `TAdSelectGameModeGC` `:342`, case 3 `TAdDialingSelectGC` `:417`; **episode/mode select = cursor 1 → `TAdSelectGameModeGC`; char select = case 6 `TAdSinglePlyChrSelectGC`** (one hop past mode select); era default cursor 0 lands `TAdExNetConfirmGC` |

**Note vector (one full press→confirm→swap):** `snd:0x52D01, st:0→1, [snd:0x54100 ×k,]
snd:0x40042309, st:1→2, fade:mint(flags|=2), fade:alpha+=8 ×32, cb:queue_destruction_and_cleanup,
flags|=4, disallow_render×3, children:destroy≤3, mode:store(0x15/5/3/3-phase), scene:destroy,
scene:create(case)` — two-source against promoted slices when T6+ lands.
Re-pin flags **[post-v5]** beyond t4 §1.5: `TAdMultiChgGameModeGC_8023E7A8.cpp` SPLIT into
`TAdMultiChgGameModeGC.cpp`/`_Scenes.cpp` (all F1/F6-F10 store cites moved);
`TUnk_804EE470`→`TTitleLogo`; `SystemBootInit.cpp` phase rows now `:346-350` enum-named
(`MAIN_PHASE_*`); `TTitleScene.cpp` internal lines shifted vs [old-pin] (dispatch `277-286`→
`262-271`, run_task `289-317`→`274-302`, ctor `336-382`→`321+`, tables `:56-79`/`:102+` region —
t4 SG-1 byte-identity gate must re-anchor to these tip ranges).

## 3. GAP TABLE for the FURTHER chain (host @HEAD `c694b46`) + input-pump coverage

| Leg | Host state | Evidence (same-turn greps) |
|---|---|---|
| F1 pump frame | LANDED (counted seams) | `ladder7_seam.cpp:135-137` ctrl/kbd seam; hg3_trial walk fires wrapper (test `:374` cites frame wrapper + case 0) |
| F2-F4 TTitleMenu machine | **MISSING entirely** | `git grep TTitleMenu HEAD -- host` = ZERO; state machine + menu render unpromoted |
| F5 dispatch | MISSING | zero `dispatch_title_choice` host hits |
| F6-F8 fade-out + teardown | MISSING | zero `TScreenFadeOut` host hits (`TScreenFadeIn` counted in T3 ctor plan only) |
| F9 handler table | MISSING | zero `state_handler` host hits; `open_ex_net_confirm/select_game_mode/dialing_select` zero host hits (store-level VERBATIM exists ONLY for trial/time-set/title opens, census L7 row) |
| F10 next-screen classes | MISSING | zero host hits for `TAdExNetConfirmGC`/`TAdSelectGameModeGC`/`TAdDialingSelectGC`; `play_sound_effect` zero host hits |
| `snd:*` note legs | counted-stub material | no host def; T6 keeps counted (audio lane out of scope) |

**Input-pump coverage of the title scene (does the GX_* pump reach the title consumer?):**
- The title consumer set reads FOUR sources: bank (`TTitleMenu.cpp:48,:59`), cis-keyboard
  (`:48,:61,:66,:76` twins), `hardware_keyboard_state` direct + `any_pad_input_active()`
  (`TTitleScene.cpp:287`) — the R-E four-way spread (p2-rd-input §1.4). `pso_input_pump_frame`
  feeds all four by construction (one pump, era order — p2-rd-input §3.3; coverage of
  `hardware_keyboard_state` via `pso_input_key_report`). **Plumbing is a3-LAW-FREE**: the a3 flip
  set (32/34 rc-retype slots, 8 hard C wants, 9 rd-tree-1 §3 inherited values, L7-P4, T4/T5 COLOR
  wants — a3-impact §2, landplan dependency map) touches pixel gates, no pump leg.
- BUT it does not reach title anywhere today: (1) `pso_input_pump_live` has ZERO flip sites in any
  test at HEAD (grep: only decl `ladder7_run_prelude.h:378` + seam read `:136`) — HG3-286 flip
  unlanded, so even bringup walks pump nothing; (2) **gx/dl binaries link no `INPUT_OBJS`**
  (`gx_dl.mk` zero input refs; `gx_logo_driver.cpp:90` keeps its own counted `controller_stuff`
  note-stub) — the T4/T5 `gx_title` driver has NO input face at all; (3) bringup binaries DO link
  `INPUT_OBJS` (`bringup.mk:427,:522,:582`) — the walk seat is where press legs belong.
  Verdict: T4/T5 present rung needs no input (wave is `frame`-driven); F2+ interactive legs are
  bringup-lane work gated on 286's flip, never on a driver-side pump.
- T4's counted stubs that must promote for the F-chain: `g9_title_ctor` shell
  (`hg3_trial_seam.cpp:182`) → real ctor (T3 sheet); menu/scene-consumer legs new; `ld:lobby.*`
  counted loaders stay counted (title pixels don't need them); `i:sin` seam (`hg3_trial_seam.cpp:166`)
  already carries the blink arg — no new stub for the wave leg (t4 §1.6).

## 4. RUNG PRICING T6+ (ordered for tomorrow; ≤3 events each; law-free vs blocked marked)

| Rung | Target | Files | Events | Blockers |
|---|---|---|---|---|
| **T6** | PRESS state machine on the walk: TTitleMenu ctor+run_task+render(state 0/1) promoted; F2 flip via injected press (bank mask 8) inside hg3_trial walk; wave continues; menu rows emit (geometry typed, pixels synth-flagged) | `hg3_trial_seam.cpp` E, `ladder9_trial_prelude.h` E, `gen_ladder9_trial.py` E, `hg3_trial_test.cpp` E | 2 | 286 pump flip MUST land first (law-free, 1 event, test-edit only per input-live §5); rows' texels need `Title_eng` for genuine (synth leg still proves state notes) |
| **T7** | Nav + confirm on walk: F4 repeat-law cursor (delay 6 period 1 via landed `test_buttons_press_or_repeat` slice), `state=2`, F5 dispatch note vector; canary: double-pump pressed-edge-loss trip (input-live §4 L3 grammar) | `hg3_trial_test.cpp` E | 1 | none new (all primitives landed slices; pump law-free) |
| **T8** | Fade + teardown + swap: F6-F8 (32-frame `alpha+=8` golden, callback-once law, `flags\|=4`), F9 store calls, F10 scene destroy/create; note vector == §2 vector | `gen_ladder9_trial.py` E (VERBATIM `TScreenFadeOut::run_task` + `TTitleScene` tail slices), `hg3_trial_seam.cpp` E | 3 | title-table tip re-anchor [post-v5] (§2 flags); `state_handler_pmf_table` pmf call needs host-shape witness (disclose or desugar — seat call) |
| **T9** | Next VISIBLE screen (episode/mode select `TAdSelectGameModeGC`, cursor-1 route; char select one hop past): survey-then-draw rung | new census first; `host/gx/dl/**` | 3+ | NEW supply asks (`f512_midashi_eng` deferred, census §3) + owner footage of that screen; a3 pixel-law pending if CLUT routes |

Order law (landplan serialization): T4 → T5 (tonight, HOLD-list respected) → T6 → T7 → T8 → T9;
T6-T8 are bringup-seat files, T9 re-enters gx/dl seat — no collision with R-c/R-d zones.

## 5. HONEST "TITLE SCREEN" ACCEPTANCE DEFINITION (owner milestone)

Accepted "title screen" = **on real NSWindow via `title-genuine`: full era composition with the
PRESS START sine wave ANIMATING** — banner + tiles + menu sprite present, alpha breathing
`frame%120` (period 2 s @60 Hz). Static shell = NOT accepted (a frozen frame is a logo-plate, not
a title). Motion budget, decided from era law (all three animate; priced by cheapness on the
landed replay):

| Motion | Era law | Cost on our seat | Same-evening verdict |
|---|---|---|---|
| PRESS START wave | `alpha=(1+sin(182.04445·3(f%120)))/2`, color0 byte (t4 §1.1, SG-3) | ZERO extra code — already in T4's E1-E3 emission (byte stream per frame) | **IN T4+T5** |
| background pulse | `frame%300∈[150,170]`, 1 quad tex 12, gray fade, uv window typed (t4 §1.2 pass 2) | 1 gated quad call, same builder, 0 new wire shapes | **IN T4** (adds ≤1 SG vector; keeps 3-event budget) |
| rings 5 quads | angle `frame<<16/900`, 5 rotated additive quads, CPU corner math (t4 §1.2 pass 4; census stop-3 resolved NONE) | new `draw_rotated_quad` mirror builder — wire-cheap but code + gate volume of a 4th event | **T4b** — do NOT spend E4 without a named trip (t4 §6 law); ring omission DISCLOSED in T4 receipt, T4b lands it |

So the tonight-accepted definition: era-pixel title with banner/tiles/menu PSOT plate, PRESS START
wave animating, pulse flashing in its 20-frame window; rings disclosed-absent until T4b. If
`Title_eng` bytes are absent at seat time, T5 owner gate STOPs (no synth artifact).

## 6. STOP-CONDITIONS + OPEN QUESTIONS

Stops (additions; census §5 + t4 §6 govern otherwise):
1. `title-genuine` with no bytes ⇒ T5 owner-eyeball STOP (synth silhouette is SG-5 only — capture
   model rule, §1). Never a placeholder-owner artifact.
2. 286 pump flip unlanded ⇒ T6/T7 interactive legs do not start; T4/T5 still legal (no input).
3. A3 discriminator convicts ⇒ only §3 COLOR wants retype (8 hard C + 9 rd-tree rows + T4/T5
   color wants); pump/F-chain legs UNAFFECTED (law-free set, landplan map) — no stop there.
4. [post-v5] tip re-anchor: any §2 cite re-derived at intake must match `git show 8369a016f`
   bytes; a drifted range without a mapped twin ⇒ STOP that slice only, pin-flag receipt.
5. Driver-side pump temptation: if the seat tries to link `INPUT_OBJS` into `gx_title` to fake
   interactivity in preview — STOP (input lives in the walk lane; §3 verdict).

Open questions:
1. Ring/pulse split: this doc puts pulse IN T4's 3-event budget, rings in T4b — seat may reclaim
   E4 only on a named plate-regime trip (t4 §6). Owner confirms motion set = wave+pulse is enough
   for "title screen" tonight.
2. T8 default route: era cursor 0 → `TAdExNetConfirmGC`; owner-visual milestone is episode select
   (cursor 1). Pick acceptance route at T8 intake (this doc recommends cursor-1 for the visible
   milestone, cursor-0 kept as note-vector golden).
3. `play_sound_effect` — stays counted (zero host def, audio lane) — confirm counted-note legs
   satisfy F2-F4 witnesses.
4. `model_render_flags |= 0x10` (state-0 render) — counted note, material lane (t4 open-Q 4).
5. `view_scale[1]=0.85` (t4 open-Q 5) — T5 eyeball must settle 1:1 vs scaled; never silently fixed.
6. Menu row text baked in `s256_1st_title*` vs runtime (census open-Q 2) — bytes-time.

Discipline: zero builds, zero launches; era reads object-level @`8369a016f` (pin reported
same-turn by submodule; checkout + gitlink untouched), [old-pin] reads only via cited prior docs;
host reads at HEAD `c694b46`; disc paths never printed, local_assets path-class names only, bytes
never committed; no kanban; own-path add exactly one doc; no -A, no amend, no push.
*Claims==stat: docs/p3-t5-census-1.md*
