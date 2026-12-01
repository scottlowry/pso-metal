# P3-T7-PRESHEET-1 — title cursor nav + confirm + dispatch, pre-authored zero-build: handle_cursor_input + dispatch switch stacked-after-T6b, double-pump canary lands (T6's deferral), T8 handoff rows priced NONE (2026-11-30)

Zero-build pre-sheet (card t7). Repo HEAD `0e89227` verified same-turn (`git rev-parse`;
brief said `3894389+` — `3894389` = T6 presheet, confirmed ancestor THIS turn via `git log`;
`3cd6b07`/`0e89227` = a3-verdict stamps touching ONLY `README.md`+`docs/STATUS.md` — this sheet
cites neither file). v6 fix-forward BUILD SEAT live on `bringup.mk`/`link.mk`/prs-mirrors/waiver
files (`docs/p3-repin-426-3.md` scope) — **every cite below is in a file v6 does not touch**;
[post-v6] flag = NONE. Submodule `external/pso-decomp` READ-ONLY detached `8369a016f` same-turn
(`git submodule status`, re-verified post-reads; checkout + gitlink untouched) — **every era cite
below is `git show 8369a016f:<path>` object-level THIS turn**; mask arithmetic machine-derived
THIS turn (python, no hand-extension). Companions read in full THIS turn: p3-t6-presheet-1
(T6a/T6b split, injection targets, promotion shape T7 consumes), p3-t5-census-1 (F1-F10, T7/T8
rows), p3-landplan-1 (meter, serialization), p3-input-live-1 (HG3-284..290 grammar, L3 double-pump
canary T6 deferred to T7), p3-t4-presheet-1 (menu rows 0xB-0xE texid-0). Host reads `git show
HEAD:<path>` + working greps THIS turn: `gen_input_pump.py` slice roster, `input_state.cpp` :131-144,
`hg3_trial_test.cpp` fork precedent :461-463, `ladder9_trial_prelude.h` :99-100 (TTitleScene still
COUNTED shell => T6b unlanded; T7 stacks-after-T6b, all anchors [after-T6b]). Discipline: zero
builds, zero launches, zero disc reads; disc paths never printed; local_assets path-class only;
own-path add exactly docs/p3-t7-presheet-1.md; no -A, no amend, no push; no kanban; Scott Lowry
identity.

## 1. ERA NAV/CONFIRM ANATOMY @`8369a016f` (all object-level THIS turn)

### 1.1 `TTitleMenu::handle_cursor_input` `src/pso/ui/TTitleMenu.cpp:58-80` (state-1 body, `run_task` case 1 `:133`)

| Element | Cite @pin | Fact |
|---|---|---|
| input select | `:59-60` | `input = &controller_physical_port_bank.controllers[0]` — PHYSICAL port 0 only (t6 C-2 law carries) |
| alpha pin | `:61` | `color.a = 1.0f` EVERY state-1 frame (wave ends; `i:sin` notes stop at state 0 — `update_title_prompt` is state-0-only `:129-131`) |
| UP read | `:62` | `test_buttons_press_or_repeat_color(input, 0x10, 6, 1)` ‖ `test_buttons_press_or_repeat(&controller_input_state.keyboard, 0x10, 6, 1)` (cis-kbd twin, SAME LINE pair) |
| UP wrap | `:63-66` | `cursor-1`; `if (cursor < 0) cursor = 3` |
| UP snd | `:67` | `play_sound_effect(0x54100, 0, 0, 0)` |
| DOWN read | `:69` | twin pair, mask `0x20`, same `6, 1` |
| DOWN wrap | `:70-73` | `cursor+1`; `if (cursor >= 4) cursor = 0` |
| DOWN snd | `:74` | `play_sound_effect(0x54100, 0, 0, 0)` |
| CONFIRM read | `:76` | `test_pressed_buttons_packed(input, 4)` ‖ `test_controller_flag_4c_color(&keyboard, 4)` |
| CONFIRM edge | `:77-78` | `state = 2` + `play_sound_effect(0x40042309, 0, 0, 0)` |
| era order | `:62-79` | UP-if, DOWN-if, CONFIRM-if sequential — same-frame UP+DOWN+confirm moves cursor AND flips state (open-Q 3) |
| state-2 inertness | `:135-136` | `case 2: break` — no handler call; cursor frozen, snd count frozen (T7 nav-inert leg) |

Bounds: cursor ∈ {0,1,2,3} only, wrap BOTH directions; four rows = records 0xB-0xE texid-0 single
texture (t4 §1.4). `get_cursor` `:45`, `is_title_choice_confirmed` `:41-43` (`state == 2`).

### 1.2 Repeat law — delay-6/period-1 unfolded (all landed host slices, verified roster @HEAD this turn)

Defs @pin `src/pso/system/ControllerInput.cpp`: `test_buttons_press_or_repeat_color` `:695-698` =
`input_press_or_repeat(pad, all_direction_mask(buttons), delay, period)`; `test_buttons_press_or_repeat`
`:705-708` = same via `pack_button_mask`; `input_press_or_repeat` `:729-740`: `pressed_with_sticks &
mask` → 1 (edge frame), else loop 14 `input_button_mask_table[i]` (`:16-19`): `elapsed =
hold_frames[i] - (delay+1)`; `elapsed >= 0 && elapsed % period == 0` → 1. `update_button_hold_counter`
`:633-641` (held → ++ else 0); `update_button_hold_counters` `:643-658` (mask 0x10→`hold_frames[0]`
:644, 0x20→`[1]` :645; stick bits `[4]/[5]/[8]/[9]`); pad counters refreshed in `controller_stuff`
(def `:277`, call `:400`), kbd counters in `update_keyboard_input_frame` (def `:267`, call `:272` +
`poll_key_state` `:271`). Machine-derived mask words @pin (`all_direction_mask` `:660-663`,
`pack_button_mask` `:669-671`, `test_pressed_buttons_packed` `:680-682`,
`test_controller_flag_4c_color` `:676-678`): UP pad-read `0x04100010` {button 0x10, main-stick up
`0x100000` `:622`, cstick up `0x04000000` `:607`}; DOWN `0x08200020`; kbd-UP `0x04000010`; kbd-DOWN
`0x08000020`; confirm reads = single bit `0x4` (both packed and 4c forms — `<<22` lands outside
`0x3C000000` at mask 4). **Delay-6/period-1 walk, DOWN held from walk frame w1: move at w1 (edge),
SILENT w2..w6 (hold 2..6), then EVERY frame w7+ → cursor 1,1,1,1,1,1,2,3,0,1,2 @ w1..w11;
`0x54100` fires on every move (edge or repeat).** Stick-navigation is era-live (mask words above) —
open-Q 1.

### 1.3 Injection targets @pin (pad: `ChunkMaterialState.cpp:202-206`; kbd: `ControllerInput.cpp:33-34`)

`pad_button_map_table[12]` rows consumed (PADStatus bit → game mask): **UP `{0x8,0x10}`, DOWN
`{0x4,0x20}`, CONFIRM `{0x100,4}`** (START `{0x1000,0x8}` = t6's). `pso_input_pad_press(0, PADStatus
word)` (`pso_input.h:80`, PADStatus-native, `map_pad_buttons` era-verbatim `input_state.cpp:112-114`).
Keyboard pairing index-aligned in `poll_key_state` `:562-580` (`buttons |= key_bit_table[i]` for
`keyboard_poll_key_codes[i]`) + `accumulate_key_bits` `:584-591` (pending reports →
`pressed_with_sticks`; level → `held_with_sticks` `:577-578`): **94↔0x10 (kbd UP), 93↔0x20 (kbd
DOWN), 97↔0x4 (kbd START+CONFIRM twin), 95↔0x80, 92↔0x40, 76↔0x2.**
**[post-T6b] CORRECTION DUTY (era truth @pin, machine-checked this turn): t6 §1 pairs "kbd mask 4 =
raw key code 95" and states pack(8) = `0x8|0x20000000` — both slips. Bit 0x4 pairs with code 97
(index 4 of both tables); code 95 ↔ bit 0x80, UNREACHABLE by the mask-4 reads; pack(8) = 0x8 alone.
t6's G-2 pad golden unaffected; its G-3 payload `{95}` never fires the START kbd twin. T7 intake
re-anchors G-3 to `{97}` (quote-anchored test edit, disclosed in T7 receipt; t6 sheet not edited).**

### 1.4 F5 dispatch read @pin (`TTitleScene.cpp`)

`run_task` `:274-302`: `set_default_camera` `:275`; card-slot branch `:276-285` (probe fail →
`open_time_set_scene` + return — arms must keep `probe_card_slot(0) != 0`, stop-4);
`attract_tick < attract_timeout` `:286` (NTSC `0x4B0` `:333-337`) → attract-reset reads
`hardware_keyboard_state.has_any_key_pressed() || any_pad_input_active()` `:287` → `dispatch_title_choice()`
`:290`; timeout legs `:292-300`; `attract_tick++` `:301`. `dispatch_title_choice` `:262-271`:
guard `is_title_choice_confirmed()` `:263`; then `set_fallback_main_phase(MAIN_PHASE_TITLE)` `:264`;
then `start_offline_seq() != 0` `:265` gates `title_choice_stub` + `state_handler_pmf_table[
get_transition_cursor(this)]` call `:266-268`. `start_offline_seq` `:44-50` mints
`TScreenFadeOut(tl_fade, queue_destruction_and_cleanup)` + `flags|=2` on first call, returns
`flags&4`; `get_transition_cursor` = `transition_controller->get_cursor()` (`TitleTextures.cpp:68-70`);
pmf table `:93-98`; handlers `:258-261` (mode stores `lobby_game_mode_state` 3/2/1/0).

**Walk-order + reachability law (new pin fact T7 inherits): ctor `:342-344` SUSPENDS the menu
(`transition_controller->suspend_update()`); it un-suspends ONLY via `set_flag_and_clear_download`
`:248-254`, fired by `destroy_download_server` `:222-227` = the `TScreenFadeIn` callback minted at
ctor `:365` — fade-in law `TScreenFadeController.cpp:96-105`: alpha 255 −8/frame, ≤0 at frame 32 →
callback once + suspend. So on a fresh mint the menu updates NOTHING for walk frames ~1-32; presses
before ~w33 are inert (run_tasks `SUSPEND_UPDATE` continue, t6 §1). T7 goldens press AFTER that
boundary; whichever regime T6b lands for drive-through-suspension governs (stop-5).**

### 1.5 Note vectors (era order; state/cursor asserted via T3-carrier members, silent stores)

- Move frame w: `rt:scene.run [dsp:guard(0)] -> rt:bg.run(f++) -> rt:menu.run -> [snd:0x54100(counted, g9_snd), cur:±1(member)]`; no `i:sin` (state ≥1).
- Confirm frame wc: same prefix, menu emits `[st:1→2, snd:0x40042309]`; dispatch on wc STILL guard(0) — scene.run precedes menu.run (t6 vector order), so guard sees state 1.
- Dispatch frame wc+1: `rt:scene.run [dsp:guard(1), i:fb-phase(TITLE), fade:stub→0] -> ... -> rt:menu.run [case 2: break]`. Handler never fires in T7 (`start_offline_seq` stays counted stub returning `transition_flags&4`=0 — mint/`flags|=2` is T8's leg; open-Q 4). Snd census for a w1..w11 DOWN-hold + wc confirm = `0x54100`×6 + `0x40042309`×1, exactly (T6b `g9_snd` stub grammar).

## 2. TYPED LEGS, STACKED-AFTER-T6b (all anchors = quote-needles against T6b's landed text; absent/ambiguous at intake ⇒ STOP that leg, re-anchor vs landed HEAD — t4b §2 grammar)

| # | Leg | Seat | [after-T6b] anchor (quote needle) | Action |
|---|---|---|---|---|
| L1 | cursor-counter slice | `gen_ladder9_trial.py` | T6b's `update_title_prompt` slice block (`slice_fn` signature-match grammar) | append VERBATIM slice `void TTitleMenu::handle_cursor_input() {` (`TTitleMenu.cpp:58`); must_contain guards `"cursor = cursor - 1;"` + `"play_sound_effect(0x54100"` + `"state = 2;"` + `"play_sound_effect(0x40042309"` (fail-loud drift, AGENTS §2) |
| L2 | dispatch switch | `gen_ladder9_trial.py` + `ladder9_trial_prelude.h` + `hg3_trial_seam.cpp` | T6b's `TTitleScene::run_task` counted-stub def in seam; prelude `:99` `TTitleScene : TObject` shell block | flip scene legs counted→REAL: `TTitleScene::run_task` `:274-302` + `dispatch_title_choice` `:262-271` + `is_title_choice_confirmed` `:41-43` + `get_cursor` `:45` VERBATIM slices; keep counted stubs beside: `start_offline_seq` (note `fade:stub`, return `transition_flags&4`), `set_fallback_main_phase`/`set_default_camera`/`open_time_set_scene` notes, `probe_card_slot(0)` non-zero arm; `TTitleMenu` member/method decls (`handle_cursor_input`, `cursor`) ride T3 carrier — prelude EDIT = drop promoted decls from COUNTED externs comment only (t6 §2b grammar) |
| L3 | double-pump canary (T6's deferral, census row + t6 §2b) | `hg3_trial_test.cpp` | T6b's C-3 canary block (`held-not-pressed` leg) | input-live §4 L3 verbatim: inject fresh press, fire `pso_input_pump_frame()` TWICE in one frame, assert bank `pressed_buttons == 0` (edge-loss class: `read_pads` memmove `ChunkMaterialState.cpp:53`, `diff=old^buttons` `:63`, `pressed=map_pad_buttons(cur&diff)` `:68` — second pump sees old==cur → diff 0); golden sibling = ONE pump ⇒ `pressed != 0`; forked child whose SURVIVAL is the failure, parent `exit(9)` (F7f precedent; `fork()/waitpid` grammar live at `hg3_trial_test.cpp:461-463` verified this turn) |
| L4 | intake re-anchor stop | (all) | — | every needle above `grep -cF`==1 at post-T6b HEAD; ANY count 0 or >1 ⇒ STOP that leg, re-anchor vs landed text, receipt pin-flag; t6 G-3 `{95}→{97}` correction (§1.3) applied in the same test edit |

Test legs (`hg3_trial_test.cpp`, T1/T6b preamble reuse, walk = `run_game_mode_select_frame`):
- **T7-1 UP edge + wrap:** state-1 world, `pad_press(0,0x8)` 1 frame ⇒ cursor 0→3, `0x54100` +1.
- **T7-2 DOWN edge + wrap:** from cursor 3 single edges ⇒ 3→0; bounds stay 0..3.
- **T7-3 delay-6/period-1 golden:** DOWN held from w1, 10 frames: moves at w1 (edge) + w7,w8,w9,w10 (first repeat at hold_frames=7, period 1) ⇒ cursor `1,1,1,1,1,1,2,3,0,1` @w1..w10, w2..w6 silent; `0x54100` count 5; `pso_shim_pad_read_calls` delta == frames (L1 witness, input-live §4).
- **T7-4 confirm edge:** `pad_press(0,0x100)` ⇒ state 2, `0x40042309` once, `color.a==1.0f`; nav-inert after: 3 more DOWN frames ⇒ cursor + snd frozen.
- **T7-5 dispatch vector:** wc+1 notes == §1.5 (guard(1)→fb-phase→fade:stub(0)); handler-pmf notes ZERO (inert until T8); dispatch on wc itself guard(0) (order witness).
- **T7-6 kbd-twin confirm:** fresh world, `pso_input_key_report({97},1)` at state 1 ⇒ state 2 (§1.3 pairing).
- **T7-7 kbd-twin nav UP:** `key_report({94},1)` ⇒ cursor 0→3 + `0x54100` (edge; repeat-cadence assert only if open-Q 2 resolves level-backed at intake).
- **T7-8 freeze law:** state 0 and state 2 frames emit NO `0x54100` (reads live in `handle_cursor_input` only).

## 3. GATES

- **Era-order machine-derived (states+cursor at named frames):** fade-in frames w1..w32 menu suspended (§1.4 — `state==0, frame==0` frozen); w33+ menu live; press-leg tables above derived by python from `:62-79`+repeat law THIS turn, seat re-derives, never hand-extends. Note vectors two-source vs promoted slices at landing.
- **Canaries (each CAN fail; teeth = side-effect delta):** C-1 double-pump (L3, trip=death); C-2 planted-off-by-one delay: expectation vector planted with repeat-first-at-w6 (delay-5 reading) MUST mismatch landed cursor at w6 — CHECK asserts the WENT-SILENT frame stayed still (a delay law that cannot fail is decoration, t4 SG-3 grammar); C-3 planted wrap `> 4` vs era `>= 4`: single-edge DOWN from cursor 3 must land 0 (off-by-one would park 4) — trips on any bounds regression.
- **Meter delta (machine-counted):** meter = `grep -c "CHECK(" - 1` (audit-3 erratum; HEAD `0e89227` grep = 64 ⇒ 63/63 this turn). T6b intake baseline 66 ⇒ 70 (t6 §3). T7 types **+10 CHECKs (T7-1..8 + C-1 + C-2; C-3 rides T7-2 arm) ⇒ 80/80 (label 81)**; arms may share — landing seat re-counts, receipt states grep figure. `g9_snd` cap/g9_log 512: ≤6 notes/confirm-walk, no overflow.
- **Zero-pin promise:** submodule checkout + gitlink untouched @`8369a016f`; `host/input/**` ZERO edits (all repeat-law slices landed — roster verified `gen_input_pump.py:107-131`); no `bringup.mk`/`link.mk`/prs-mirror/waiver contact ([post-v6] disjoint by construction, v6 file-list check = intake duty); `gx_dl.mk`/`gx_logo_driver.cpp`/`preview.sh`/gens-outside-ladder9 UNEDITED; L9S2_* rows + composite `c5dbc75d` family untouched; a3-conviction legs: T7 is in the law-free pump/F-chain set (landplan §3, census stop-3) — a3 verdict `3cd6b07` does NOT gate T7.
- **Suite deltas:** logo/menu/dl/frames suites byte-green UNMOVED (T7 touches bringup files only); ladder7 62/62, hg3_walk 26/26, hg3_input 17/17 UNMOVED (no title mints there, t6 §4); title-walk vectors of T6b tests retarget only where L2 flips counted→REAL (quote-anchored, disclosed).

## 4. F5→F10 BOUNDARY — T8 HANDOFF ROWS (cite + shape only, priced NONE here)

| # | Item T8 inherits | Cite @pin (verified this turn) | Handoff fact |
|---|---|---|---|
| H-1 | fade-out mint | `TTitleScene.cpp:44-50` | first `start_offline_seq()` call: `new TScreenFadeOut(tl_fade, queue_destruction_and_cleanup)` + `transition_flags\|=2`; return `flags&4` — T7's stub becomes REAL |
| H-2 | fade run (32-frame) | `src/pso/system/TScreenFadeController.cpp:60-66` ctor (`alpha=0`), `:72-81` run_task | `alpha += 8.0f`/frame, `>=255` ⇒ clamp, callback ONCE, `suspend_update` — census F7 line correct; path now `src/pso/system/` (census omitted dir) |
| H-3 | teardown | `TTitleScene.cpp:215-220` + `:229-246` | `queue_destruction_and_cleanup`: fade queue_destruction + `hide_title_layers_and_release`: `flags\|=4` `:230`, `disallow_rendering()` ×3 `:231-239`, `transition_children[3]` queue_destruction `:240-245` |
| H-4 | pmf-table cursor→mode store | `TTitleScene.cpp:93-98`, `:258-261`; `TitleTextures.cpp:68-70`; `_Scenes.cpp:217-221` (mode `0x15`), `:299-303` (mode 5), `:182-186` (mode 3) | cursor 0→`enter_chg_game_mode`, 1→`enter_game_mode_change`, 2→`request_change_game_mode`, 3→`open_keyboard` (ONLY phase hop, `MAIN_PHASE_MODEM_CHECK` `:258`); each stores `lobby_game_mode_state` then `multi_chg_game_mode_state` + `game_mode_scene_change_state=1`; pmf call needs host-shape witness (census T8 row owns) |
| H-5 | scene-swap machine + mints | `_Scenes.cpp:493-507`, `create_mode_scene :316+`: case 21 `TAdExNetConfirmGC` `:389-391`, case 5 `TAdSelectGameModeGC` `:340-342`, case 6 `TAdSinglePlyChrSelectGC` `:343-345`, case 3 `TAdDialingSelectGC` `:416-418` | `change_state=1` ⇒ next frame old scene queue_destruction `:497-500` ⇒ state 2 ⇒ create `:505`; era default cursor 0 ⇒ ExNetConfirm; T8 acceptance route = census open-Q 2 (owner call, unchanged) |

T7 asserts NONE of the above beyond `fade:stub(0)` — handler never reached (§1.5).

## 5. EVENTS / STOPS / OPEN QUESTIONS

Events: **target 1, cap 2** (census row: 1; cap for L2 vector-retarget fix iteration). Files:
`gen_ladder9_trial.py`, `ladder9_trial_prelude.h`, `hg3_trial_seam.cpp`, `hg3_trial_test.cpp` —
census T7 row listed test-only; this sheet EXCEEDS it (dispatch switch + nav promotion need gen/
prelude/seam edits, same regime as T6b) — disclosed, still 1 event.

Stops (any ⇒ STOP that leg, receipt, never paper over):
1. T6b unlanded at intake ⇒ T7 does not start (order law census §4: T6→T7; T6a's gx_dl link is NOT a T7 prereq — walk rides bringup lane).
2. Any §2 quote-needle absent/ambiguous at post-T6b HEAD ⇒ STOP that leg, re-anchor vs landed text (t6-G-3 `{95}→{97}` correction lands in the same edit, disclosed).
3. v6 committed file list names a §2 file ⇒ STOP, re-anchor at post-v6 HEAD (declared scope = bringup.mk/link.mk/prs-mirrors/waivers; verify same-turn).
4. `probe_card_slot(0)` returns 0 in the armed walk ⇒ time-set branch preempts dispatch (era `:276-285`) — STOP, fix supply arm, never paper the era branch.
5. Suspension regime mismatch: T6b lands menu drive WITHOUT honoring ctor suspend-until-fade-in (§1.4) ⇒ era-truth conflict — STOP, pin-flag receipt, T7 goldens shift to post-w33 press window either way.
6. Any byte-green suite drifts (ladder7/hg3_walk/hg3_input/logo/menu/frames) ⇒ revert, report.
7. A pump-flip site appears under `host/gx/**` ⇒ census stop-5 violation, revert (T7 never touches gx lane).

Open questions:
1. Stick-nav golden (`pad_axes` up/down → cursor move via `0x100000/0x200000` + cstick bits, §1.2): cheap add but pushes leg count past 10 CHECKs; recommend defer (era fact typed here, gate optional at seat call).
2. Kbd repeat cadence on host: `poll_key_state` level source = `KeyboardKeyState::is_key_pressed` bitmap (`gen_input_pump.py:143`) vs `pso_input_key_report` one-shot semantics — intake read of landed `process_key_reports` decides whether T7-7 asserts multi-frame kbd repeat or edge-only.
3. Same-frame UP+CONFIRM: era order moves cursor THEN flips state (`:62-79` sequential) — golden typed in T7-4 or skipped? Recommend typed as one extra arm inside T7-4.
4. `fade:stub` note spelling (`fade:stub(0)`) is this sheet's choice; T8 owner may retarget the label at its intake (quote-anchored).
5. Census open-Q 2 (T8 acceptance route cursor-0 vs 1) unaffected by T7 — T7 stops before handler; carried for continuity.

Discipline: zero builds, zero launches, zero disc reads; era reads object-level @`8369a016f` (pin
reported same-turn by submodule status, checkout + gitlink untouched), [old-pin]/[post-T6b]/
[post-v6] flags applied where marked; host reads `git show HEAD:` at `0e89227` + working greps,
untracked `build/**` never read; disc paths never printed; local_assets path-class only; own-path
add exactly docs/p3-t7-presheet-1.md; no -A, no amend, no push; no kanban; Scott Lowry identity.
*Claims==stat: docs/p3-t7-presheet-1.md*
