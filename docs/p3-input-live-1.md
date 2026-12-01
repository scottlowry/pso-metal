# P3-INPUT-LIVE-1 — pre-fab: what flips `pso_input_pump_live` 0→era-true (2026-11-28)

Zero-build authoring sheet (card t_inputlive) so a future seat lane TYPES the input-live
step without discovery. Repo tip `2441386` (live same-turn); every host cite re-opened via
`git show HEAD:<path>` THIS turn; every era cite via `git show 6b38b53837:<path>` object-level
THIS turn — submodule `external/pso-decomp` @ `6b38b538372ce6d9bba71d318709940398ae89d3`
READ-ONLY, checkout never touched. Companions read in full: `docs/p2-hg3-rungprep-2.md`,
`docs/p3-rd-tree-1.md`, `docs/p2-bringup7-input-1.md`, `docs/p3-chrome-colors-1.md`,
`docs/p2-f8-g4-spec-1.md`, `AGENTS.md`, `host/input/input_state.cpp` + `host/input/include/pso_input.h`.
Scope: title-screen nav (menu up/down/select) ONLY — NOT rumble, NOT GBA link.

## 1. Era per-frame pump chain @pin vs our landed seams

Era call chain, per-hop verbatim (all opened this turn):

- `src/pso/ui/keyboard/SystemBootInit.cpp:365` `main(void)` → `init_game_systems()` :369
  (def :249) → phase loop :370-393 driving `main_phase_table` (def :340); title/attract phase =
  `{ TLogo::init_logo_scene, TLogo::run_frame, TLogo::exit_logo_scene }` :342.
- `src/pso/ui/TLogo.cpp:94-115` `TLogo::run_frame()`: `controller_stuff()` :100,
  `update_keyboard_input_frame()` :101, `main_task.run_task()` :103, `render_tick()` :114.
- `src/pso/unk/TLobby_801E2F94.cpp:491-505` `render_tick()` → `present_frame()` :503.
- `src/pso/render/gjSystem.c:59-61` `present_frame()` → `present_frame_and_wait_vsync()`
  (def :63) → `frame_update_callback()` :79 (NULL-guarded :78; var def :31; setter
  `set_frame_update_callback` :208-209).
- Callback IS the pump: `SystemBootInit.cpp:92-98` `poll_input_devices_frame()` =
  `read_pads()` :93 + `hardware_keyboard_state.disable_disconnected_ports()` :94 +
  `flush_input()` :95 + `update_pad_rumble()` :96 + `TLobby::reset_state_byte()` :97;
  registered at `SystemBootInit.cpp:287` (inside `init_game_systems`, def :249).
- `read_pads()` def `src/pso/render/ChunkMaterialState.cpp:43`: `memmove(prev_pad_status,
  pad_status,…)` :53 → `PADRead(pad_status)` :54 → per-port diff/edge + slot writes :55-77
  (`out->stickY = -scale_axis_value(pad->stickY)` :71, substick raw :72-73).
- Second era `read_pads()` caller: `TLobby_801E2F94.cpp:516` (disk-error wait loop
  `open_afs_file_wait_input` :507-523) — OFF the frame path; not a per-frame driver.
- Consumer law (bank fold): `src/pso/system/ControllerInput.cpp:278` `controller_stuff()` →
  `bind_controller_devices()` :295 (only under `controller_polling_enabled` :294) → two-bank
  loop :296-305 (`:302` `pad = controller_physical_port_bank.controllers;`) → slot→context
  copy :309-323 (`:322` `cstick_y = -slot->substickY;` ERA sign flip) → asymmetric deadzone
  :324-339 (zero-branch `(-31.0f) < x && x <= 31.0f` MEASURED on the flipped `cstick_y` :336)
  → magnitude :340-345. `update_keyboard_input_frame()` def :268-275 (process_key_reports +
  `keyboard.poll_key_state` under `is_split_screen()==0`).

**Era-order fact the flipper must honor:** `read_pads` fires at END-of-frame (inside
`present_frame_and_wait_vsync`, after that frame's `controller_stuff` at `TLogo.cpp:100`),
so each frame's `controller_stuff` consumes slots written by the PREVIOUS read. Steady state =
exactly 1 `read_pads`/frame either way.

Landed host seams at HEAD `2441386` (all re-opened this turn):

- `host/bringup/ladder7_seam.cpp:135-136` — THE gate, already in tree:
  `void controller_stuff(void) { l7_note(LC7_CTRL_STUFF); g_ctrl_calls++;` /
  `    if (pso_input_pump_live) pso_input_pump_frame(); }` ; kbd seam :137 keeps
  note+counter only; seat comment :126 "only HG3-286+ probes flip it".
- `host/input/input_state.cpp:139-144` `pso_input_pump_frame()` = `pso_era_read_pads` →
  `pso_era_bind_controller_devices` → `pso_era_controller_stuff` →
  `pso_era_update_keyboard_input_frame` (era order, `pso_input.h:84` comment verbatim).
  Flag def `input_state.cpp:41` `int pso_input_pump_live = 0;` — DECL `pso_input.h:52`.
- `ControllerInput.cpp:302-338` bank law slice ALREADY LANDED verbatim via
  `host/input/gen_input_pump.py` (FREE_RENAME :24 `controller_stuff`, `bind_controller_devices`;
  CMS read_pads slice :96; manifest `host/input/input_slices.sha256`). No era-body work needed.
- Injection face LIVE (BRINGUP7 `12f48b7`): `pso_input_injected[4]` is THE PADRead source
  (`input_state.cpp:53-73`); shim counters `pso_shim_pad_read_calls` :66/:70.

**Disclosed phase deviation (already shipped, restated):** the seat pump hoists `read_pads`
BEFORE `controller_stuff` inside the ctrl seam (one pump/frame contract, `p2-rd-input-1` §3.3),
vs era read-at-vsync-after-stuff. One-frame phase shift only; the edge-loss law (below) holds.

## 2. Flipper candidates, ranked

`pso_input_pump_live` has NO era counterpart (host witness, `input_state.cpp:41`), so NO era
TU can "set" it era-true; era-truth of the flip = (a) when armed, every pump leg runs
era-verbatim slices, and (b) the arm condition mirrors an era state. Ranking:

1. **HG3-286 probe arm (RECOMMENDED, pre-pinned).** Test lane sets the flag in its own body
   around the cstick/deadzone golden legs; pump fires through the landed seam gate at
   `ladder7_seam.cpp:136`. Zero new host files, zero era-code contact, byte-green everywhere
   else. Cites: `docs/p2-hg3-rungprep-1.md` §1 "286 is the first flipper of
   `pso_input_pump_live`"; `docs/p2-bringup7-input-1.md` §HOLD "first flipper = HG3-286
   probe"; `docs/p2-hg3-284prep-1.md:298` "The first flipper of `pso_input_pump_live` is
   exactly this leg". **Can a smaller pre-leg carry the flip first? Yes, but only INSIDE 286,
   as its first leg:** the 6-frame era-idle equivalence leg specced at `docs/p2-rd-input-1.md`
   step 3 ("with the flag ON, a fixed-seed 6-frame walk must reproduce the era-idle reads of
   §4 C0") + the counted witness of §4 below. A smaller flipper CANNOT ride hg3_input today:
   `input_test.cpp:18` `pump_n()` calls `pso_input_pump_frame()` DIRECTLY, bypassing the seam
   gate — a seam-gated flip needs a walk that reaches `controller_stuff` (ladder7/hg3_trial).
   So: no separate pre-rung; 286 stays the first seam-gated flipper.
2. **Derived-from-era-state flipper (structural, HOLD).** Land `frame_update_callback`
   (`gjSystem.c:31`) + `set_frame_update_callback` (`gjSystem.c:208-209`) +
   `poll_input_devices_frame` (`SystemBootInit.cpp:92-98`) as slices, and gate the pump on
   `frame_update_callback != NULL` instead of the raw flag — the flag becomes a mirror of the
   era registration (`SystemBootInit.cpp:287`). REJECTED FOR NOW: `poll_input_devices_frame`
   drags `update_pad_rumble` :96 (OUT of scope) + `TLobby::reset_state_byte` :97 +
   `flush_input` (`src/pso/audio/AdxUiBridge.cpp:8`), forcing paraphrase = host-shim
   disclosure. Revisit when rumble/GBA scope opens.
3. **Scene-loop slice that flips the flag (REJECTED).** Writing the host flag from inside an
   era body (e.g. a `TLogo::run_frame` slice) edits promoted slice code = disclosure + trips
   the `gen_input_pump.py` fail-loud drift guards; era code never touches host witnesses.
4. **Unconditional flip in `pso_input_init` or a driver main (REJECTED).** Kills rung-5/6
   byte-green (`input_state.cpp:41` comment; `p2-rd-input-1` step 3: "29-event vector…
   read byte-identical" with flag OFF); models no era condition.

## 3. Dependency map — what each consumer needs from the flipper

Per the `docs/p2-hg3-rungprep-2.md` gating ledger (§2 items 1-4, lines :69-87; batching table
UNCHANGED, :96-97: "285+286=2 / 287+288=3 / 289=1, floor 4, est 5-6"):

- **HG3-286 cstick/deadzone leg** — the flipper itself + golden legs: `pso_input_pad_axes(0,0,0,d,d)`
  at raw `d=+31` and `d=-32`; post-pump assert `bank.controllers[0].cstick_y == -d` (sign flip
  `ControllerInput.cpp:322`) with the asymmetry measured (raw `+31` survives as `-31`; raw `-31`
  → 0 — zero-branch `:336` fires on `-31 < cstick_y <= 31`, i.e. `cstick_y ∈ [-31,+30]` → 0,
  rungprep-1 §1 arithmetic). rungprep-2 §2.2: no new gate — `pso_input_pump_live` has ZERO
  hits beyond 286's rows; 286 stays sole flipper.
- **HG3-285 scroll float** — needs NO flip directly (its law is float writes into
  `pending_scroll @0x94`, `TWindowMessageLog.cpp:130/:133` per rungprep-1 §1 GATE row), but its
  VISIBILITY rides 286: `TAdScrollWinGC.cpp:93` `d =
  controller_physical_port_bank.controllers[0].cstick_y;` (re-verified this turn; :96/:100
  `m_window != NULL` guards satisfied by 284 handle). rungprep-2 §2.1: 285 carrier has NO new
  gate (`f7_supply_window` rides sys-heap, `hg3_heap_supply.cpp:208` zero-block byte-identical);
  285+286 batch = 2 events (rungprep-2 :96-97).
- **R-d window-tree cursor/nav** — the STATIC acceptance (two stacked windows, 27 cells,
  `docs/p3-rd-tree-1.md` §3) needs ZERO input; "None flips a window DRAW leg… R-d must not
  wait on, nor steal, 285-289" (rd-tree-1 §1, verbatim :76). INTERACTIVE title-screen nav on
  the tree needs the flip + the era nav reads (all re-verified this turn @pin):
  cursor up/down = `src/pso/ui/frontend/TAdSelectCurGC.cpp:140-146`
  (`test_buttons_press_or_repeat_color(&controller_input_state.controllers[0], 0x10/0x20, 6, 1)`
  + `test_buttons_press_or_repeat(&controller_input_state.keyboard, …)` pair — reads CIS,
  fed by pump bank-0 leg) + repeat-free gate :131-132; select = `:158-159`
  (`test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], 4)` + keyboard
  mask-4 pair); decline/B = `src/pso/ui/frontend/TAdAgreementBaseGC.cpp:76`
  (`test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], 2)` +
  `test_controller_flag_4c_color(&controller_input_state.keyboard, 2)`). Without the flip all
  four reads see a zero bank → nav dead.
- **G4 keyboard input rows** — need NOTHING from the flipper: all 9 rows land as
  `font_test.cpp` F8.G4 replay legs through landed F3/F6 twins with pinned payloads,
  "No seam/prelude/gen touches" (`docs/p2-f8-g4-spec-1.md` §3); no G4 row reads
  `controller_input_state`/bank or the pump.

## 4. Test design (seat lane types these legs verbatim)

- **L1 counted witness (1 read_pads/frame).** Arm `pso_input_pump_live=1`; walk N=6 frames
  through the seam; assert `pso_shim_pad_read_calls == N` (counter `input_state.cpp:66`,
  written ONLY by the PADRead shim :70; era `read_pads` calls PADRead exactly once —
  `ChunkMaterialState.cpp:54`), `g_ctrl_calls == N` (`ladder7_seam.cpp:135`),
  `g_kbd_calls == N` (`:137`), and the l7 note vector keeps CTRL→KBD adjacency per frame
  (kbd seam stays note-only, BRINGUP7 one-pump law, `ladder7_seam.cpp:128-133` comment).
- **L2 injected-state oracle.** API face (all `host/input/include/pso_input.h` @HEAD):
  `pso_input_pad_press` :80 (PADStatus-native word), `pso_input_pad_axes` :81 (raw PADStatus
  units), `pso_input_key_report` :83. Asserts land on era-layout offsets —
  `include/pso/system/ControllerInputState.h` @pin LAYOUT_ASSERTs :48/:50/:51/:52/:53:
  `ControllerInputContext` size `0x50`, `stick_angle @0x1C`, `hold_frames @0x2C`,
  `controllers @0x20`, `keyboard @0x160`, `ControllerInputState` size `0x1B0`; field order
  :15-36 gives `buttons @0x00`, `pressed_buttons @0x08`, `stick_x @0x14`, `stick_y @0x16`,
  `cstick_x @0x18`, `cstick_y @0x1A`. Oracle pairs (inject → 1 pump → read): press→
  `bank.controllers[0].pressed_buttons` via mask `input_button_mask_table` (`input_state.cpp:11-14`,
  e.g. mask 2/4 bits for select/B per §3 reads); axes→ `cstick_y == -cy` unless dead; keyboard
  report→ `cis.keyboard` `poll_key_state` path (`ControllerInput.cpp:271-273`). Direct bank
  pokes CLOSED as posture (rungprep-1 §1 "the same era slice runs seat-side, a poke tests
  nothing").
- **L3 canary — planted double-pump MUST trip (bug class from RDPREP law).** Mechanism:
  `read_pads` `memmove(prev←cur)` `ChunkMaterialState.cpp:53` then `diff = old->button ^
  buttons` :63, `pressed = map_pad_buttons(cur & diff)` :68 — a SECOND pump inside one frame
  sees `old == cur` → `diff == 0` → `pressed == 0`: the exact pressed-edge-loss class retired
  by `12f48b7` (BRINGUP7 step 1; `input_state.cpp:53-60` comment). Leg: inject fresh press,
  fire `pso_input_pump_frame()` TWICE in one frame, assert `pressed_buttons == 0` in the bank
  (trip witness = bug reproduced) vs L2 golden `pressed_buttons != 0` after ONE pump — teeth
  are the side-effect delta, not a value collision. Trip-loud grammar per shipped F7f
  forked-Loud precedent (`hg3_trial_test.cpp:462-470` fork + exit(9), rungprep-2 §2.6): the
  canary runs as a forked child whose SURVIVAL (golden assertion holds under double-pump) is
  the failure; parent exits 9.
- **Byte-green invariant (every leg):** with flag 0 the ladder7 62/62, hg3_walk 26/26,
  hg3_trial 41/41, hg3_input 17/17 vectors stay identical (BRINGUP7 step-3 evidence,
  `p2-bringup7-input-1.md` table row 3).

## 5. Build-event estimate + file list

- This sheet: this file only, 0 events (zero builds, zero launches).
- Flipper step (286 first leg L1-L3 + golden cstick legs): **1 build event** — test-edit only.
  Files: `host/bringup/hg3_trial_test.cpp` EDIT (arm + legs + canary section; grammar precedent
  §4 L3), `host/bringup/ladder7_seam.cpp` UNTOUCHED (gate landed at :135-136), `host/input/**`
  UNTOUCHED (API + slices live), `bringup.mk` UNTOUCHED (`$(INPUT_OBJS)` already linked into
  ladder7/hg3_walk/hg3_trial per BRINGUP7 step 3).
- Rung ledger unchanged: 285+286=2 / 287+288=3 / 289=1, floor 4, est 5-6 (rungprep-2 :96-97);
  the flipper prices INSIDE 286's single event, not as a new rung.
- R-d interactive nav leg (post-R-d static): +1 event on top of rd-tree-1's ≤4, gated on
  287's cursor rows (dependency §3), never on a separate flip.

Discipline: zero builds; submodule untouched (object-level reads @`6b38b53837`, pin verified
same-turn at intake, checkout never run); host reads `git show HEAD:<path>` only (working tree
never authority; untracked `build/**` excluded); disc paths never printed (path-class only);
own-path add, no -A/amend/push; board untouched (card t_inputlive).
*Claims==stat: exactly this file.*
