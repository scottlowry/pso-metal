# P2-HG3-284PREP — era-evidence sheet for the HG3-284..290 trial-input-live legs

Lane PM-HG3-284PREP, 2026-11-28 (card `PM-HG3-284PREP`). ZERO-BUILD evidence
sheet: no `host/**` or `build/**` writes, waiver pin never touched, submodule
READ-ONLY, no checkout inside it, board untouched, never pushed.

Era world: `external/pso-decomp` @ `6b38b538372ce6d9bba71d318709940398ae89d3`
(submodule status verified same-turn). All `src/pso/...` / `include/pso/...`
cites are relative to that pin and were **opened this turn** — no memory cites.
All symbol rows cite `config/GPOE8P/psov3/symbols.txt` line numbers (the full
60,077-row CW-mangled map; the top-level `config/GPOE8P/symbols.txt` covers only
`0x8000C000..0x800470E0` and does NOT reach any rung-7 unit — banked as a
method fact, CONFIRMED by range scan this turn). There are **zero `.s` files at
the pin** (find count 0) — so every "two-source" proof here is
**symbols-row + C-consumer**, the alternative half of the card's rule.

Host statuses are same-turn greps of the COMMITTED tree (`main` @ `5f319d2`,
tracked-clean under host/ + docs/; untracked `build/**` only).

Legend: **[C]** = CONFIRMED (both sources opened this turn, cites inline) ·
**[O]** = OPEN question for the build seat. Nothing in this sheet is invented;
anything the pin does not show is marked [O].

---

## 0. Leg → seam map (R7SEAMS §1/§3 cross-walk, re-verified at pin)

| leg | seam | one-line content |
|---|---|---|
| HG3-284 | T7-S1 (+T7-S4 boundary, T7-S9 rides) | `TAdScrollWinGC` ctor window-build STORE proof |
| HG3-285 | T7-S2 | scroll kinematics (pending/easing/clamp) |
| HG3-286 | T7-S3 | cstick_y sign-split + alpha ramp + close timer |
| HG3-287 | T7-S5 | agreement state machine 0→1→2→{3,4,5} |
| HG3-288 | T7-S5 rider | `TAdSelectCurGC::run_task` cursor nav slice |
| HG3-289 | T7-S7 | close → 4.5-tick self-destruct ordering |
| HG3-290 | T7-S6 | 0x17→8 two-store end-to-end walk |

---

## 1. HG3-284 — window build (`TAdScrollWinGC` ctor)

**Era symbol at pin + two sources** [C]:
- ctor `TAdScrollWinGC::TAdScrollWinGC(TObject*, s32, const char*)` —
  C `src/pso/ui/frontend/TAdScrollWinGC.cpp:27-61`; symbols row
  `__ct__14TAdScrollWinGCFP7TObjectlPCc = .text:0x80327710` (symbols.txt:22587).
- ctor body facts, each re-read this turn: pos `{44,131}` :28 · size
  `{552,220}` :29 · `scroll_win_texture_handle = get_player_tex_texture_list()`
  :33 · `create_message_log_window(pos, size, 0)` :41 · 10×
  `append_line(get_localized_text_entry(0x1A, base+i), 1)` :45-47 · reveal/
  position/reset trio :54-56 · marker UVs :57-60.
- `get_scroll_delay_for_mode` home `TAdScrollWinGC.cpp:112-130`; trial mode 1 →
  `r = 0xA` :123 (entries `0xA..0x13`) [C]; symbols
  `get_scroll_delay_for_mode__14TAdScrollWinGCFv = .text:0x8032745C` (:22582).
- `create_message_log_window` home `src/pso/ui/window/TWindowMessageLog.cpp:267-270`
  (`set_message_window_size(size, 0x1E)` :268 + `new TWindowMessageLog` :269);
  symbols `create_message_log_window__FPC10NJS_POINT2PCfl = .text:0x8026A9D8`
  (:17809) [C].
- `TWindowMessageLog` ctor :303-315 — base `TWindowMessage(position, 0x1E,
  client)` :303, `set_message_log_window(this)` :307, `scroll_bar = new
  WindowScrollBar(&extent)` :311, `load_chat_history()` :314; symbols
  `__ct__17TWindowMessageLogFPC10NJS_POINT2l = .text:0x8026ABA8` (:17813) [C].
- `TWindowMessage` ctor `src/pso/ui/window/TWindowMessage.cpp:329-345+`:
  `lines = mem_alloc(rows * sizeof(*lines))` **:340**, per-line flags/timer zero
  :342-345; symbols `__ct__14TWindowMessageFPC10NJS_POINT2Ull =
  .text:0x80269EFC` (:17783) [C].
- text resolver `get_localized_text_entry` home `src/pso/unk/TLobby_80132ED0.cpp:22-24`
  = `text_language_group_table[group][id]`; symbols `get_localized_text_entry =
  .text:0x80132F2C` (:7991) [C].
- tex-list getter home `src/pso/ui/frontend/TAdMultiPlyChrSelectGC_802C6F88.cpp:25`;
  symbols `get_player_tex_texture_list__Fv = .text:0x802C6FA8` (:20320) [C].
- `complete_reveal` home `src/pso/unk/text_802693B4.cpp:26-43`; symbols
  `complete_reveal__14TWindowMessageFv = .text:0x80269454` (:17764) [C].
- `update_scroll_position` `TWindowMessageLog.cpp:72-89` + symbols
  `update_scroll_position__17TWindowMessageLogFv = .text:0x8026A494` (:17795);
  `reset_scroll` :124-128 + `reset_scroll__17TWindowMessageLogFv =
  .text:0x8026A5F8` (:17798) [C].
- `append_line` one-liner `TWindowMessage.cpp:270` → `append_message_window_line`
  body :183+ (symbols `append_message_window_line = .text:0x80269A0C`, :17771) [C].

**Handle / window types**: `TWindowMessageLog *m_window` (ctor :35 NULL → :41);
`NJS_TEXLIST *scroll_win_texture_handle` global — C def `TAdScrollWinGC.cpp:22`
[symbols `scroll_win_texture_handle = .sbss:0x805D6C68` (:50486)] [C];
`WindowScrollBar *scroll_bar` (0xC, `include/pso/ui/window/WindowScrollBar.h:25`
LAYOUT_ASSERT). Object headers: `TWindowMessage` 0x90 (`TWindowMessage.h:42`
assert), `TWindowMessageLog` 0x98 (`TWindowMessageLog.h:33` assert) [C].

**Stamp site in host substrate**: the generated slice TU
`build/bringup/gen/ladder9_trial_glue.cpp` from `host/bringup/gen_ladder9_trial.py`
(prepend `host/bringup/include/ladder9_trial_prelude.h`) — same grammar as
HG3-275..281; host globals for the W-POOL regime `host/bringup/crt0.c:42-43`
(verbatim, committed state):

```
    { PSO_W_POOL,  0x80034000u, 0x80038000u, 0x00034000u,
      "runtime object/state pools (THeap obj_heap regime; ladder6 L6_POOL)" },
```

**Counted rows it flips** (verbatim from committed state) [C]:
- `host/bringup/include/ladder9_trial_prelude.h:74-76`:
  `struct TAdScrollWinGC {                          /* window chain = (c)/(d) font lane — NOT built (card S13); shell ctor counts */`
  `/    TAdScrollWinGC(class TAdTrialAgreementGC *owner, s32 a, s32 b);`
- `host/bringup/hg3_trial_seam.cpp:142`:
  `TAdScrollWinGC::TAdScrollWinGC(TAdTrialAgreementGC *owner, s32 a, s32 b) { (void)owner; g9_scroll_ctor++; g9_scroll_args[0] = a; g9_scroll_args[1] = b; g9_note("x:scroll-shell"); }  /* window chain NOT built (card S13) */`
- `host/bringup/include/ladder9_trial_prelude.h:100-102`:
  `struct TWindowCtrlMain {                          /* S10 window-ctrl member — COUNTED shell (window lane, roster row 19 family) */`
  `/    TWindowCtrlMain();`
  + def `host/bringup/hg3_trial_seam.cpp:137`:
  `TWindowCtrlMain::TWindowCtrlMain() { g9_winmain_ctor++; g9_note("i:winmain"); }`
- test-side expectations to update: `hg3_trial_test.cpp:212-213` (HG3.279c
  "scroll_window shell ctor args (1,0) — the window chain itself NOT built").

**Supply dependencies**:
- **Message-log surface**: the log ctor calls `load_chat_history()`
  (`TWindowMessageLog.cpp:314`, body :33) and `chat_log_lines[30]` exists in the
  header (`TWindowMessageLog.h:35`) [C — surface identified]. Host twin: none
  (grep of `host/**` this turn: no `chat_log`) → the leg must host-copy or count
  that path; HOW (real slice vs counted) is [O].
- **Font F-gate ordering**: glyph RENDER is out of scope (class (d) — R7SEAMS
  T7-S4; the font lane's F1-F3 landed per `docs/p2-fontq-2.md`, F4..F8 HELD).
  HG3-284 may prove text STORES only; the draw chain
  (`WindowTextEntry::render` → `draw_small_font_string_clipped` symbols :17166 /
  `draw_window_text` :17167) stays (d) [C].
- **TWindowCtrl* residual (live-handle stamp)**: `TWindowCtrlMain::reset_all`
  (`ui/window/TWindowCtrlMain.cpp:376-391`: `load_hud_palette_textures()` :378 +
  DrawContext clear/create :379-380 + 6 viewport inits :388-390) and ctor
  :424-448 (`new TObject` roots :429/:432/:437, `TWindowCtrlScreen(tl_window)`
  :440, `TWindowCtrlSub(tl_01)` :443, `TWindowCtrlClipOut(tl_clipout)` :446);
  symbols `reset_windows__15TWindowCtrlMainFv = .text:0x8024D838` (:17090),
  `free_all_windows__15TWindowCtrlMainFv = .text:0x8024D690` (:17088) [C].
  `set_message_log_window` `ui/window/TWindowCtrl_8026AD44.cpp:19-23` /
  `get_field44` :6-11 (symbols :17818 `0x8026AD78` / :17816 `0x8026AD44`) [C].
  Per `docs/p2-bringup7-input-1.md` §W-POOL, row-2 take for the banked
  components = **0x1E0 of the 0x4000 span (2.93%)** [C — re-derived there from
  the same asserts re-opened here]; the residual that only 284 can stamp LIVE is
  the entry/text-store side of `append_line` (see next bullet).
- [O] **WindowTextEntry sizing**: `append_message_window_line`
  (`TWindowMessage.cpp:183-212`) writes through `get_array_entry(next_line)` and
  `scroll_up_line` — this turn's read does NOT show a per-line `new`/`mem_alloc`
  inside append (entries reach the window via the `message_window_settings`
  base-ctor path `TWindowMessage.cpp:329`). The bringup7 doc calls this residual
  "WindowTextEntry allocations made by append_line"; the exact allocation site +
  size contribution is UNMEASURED at the pin so far → the build seat must
  measure (walk `TWindowAddition`/entry-array ctor path) before claiming the
  live-handle stamp formula. Zero invention: no size is stated here.
- [O] **Host allocator surface**: `mem_alloc` / era `operator new` have **zero
  definitions under `host/`** (same-turn grep of `host/**` for `mem_alloc` and
  `operator new` — empty). The W-POOL anchor + `pso_handle_window_bind` regime
  exists (crt0.c:39-68, hg1_windows.h:70-71), but the real window chain needs a
  host `mem_alloc`/`new` binding INTO row-2 before any handle can be stamped —
  decide: promote the ladder6 pool allocator or a new era-shape def (roster
  `docs/p2-bringup5-roster-1.md` grades govern).
- Disc supply: none for the store-level leg itself. Text group 0x1A content is
  era-source data (`text_language_group_table`), host-copied per W-STATIC-TREE
  law; glyph assets ride the font lane (path-class: **root-level menu-font
  `.fon` asset**, never a disc path — supply belongs to F-gate legs, not 284).

---

## 2. HG3-285 — scroll kinematics

**Era symbols + two sources** (all six re-opened at pin this turn) [C]:

| law | era C | symbols row |
|---|---|---|
| `advance_scroll(f32)` `{pending_scroll += v;}` | `TWindowMessageLog.cpp:130` | `advance_scroll__17TWindowMessageLogFf = .text:0x8026A60C` (:17799) |
| `add_pending_scroll(f32)` SAME body, opposite direction (comment :132) | `:133` | `add_pending_scroll__17TWindowMessageLogFf = .text:0x8026A61C` (:17800) |
| `update_scroll_animation` apply→zero→clamp | `:107-117` | `update_scroll_animation__17TWindowMessageLogFv = .text:0x8026A5A0` (:17797) |
| `clamp_scroll_offset` range `frame_size[1]-20` | `:64-71` | `clamp_scroll_offset__17TWindowMessageLogFv = .text:0x8026A434` (:17794) |
| `WindowScrollBar::clamp_offset` (zero-floor + room-cap, returns 1 on clamp) | `WindowScrollBar.cpp:16-28` | `clamp_offset__15WindowScrollBarCFPfPC10NJS_POINT2 = .text:0x8026D740` (:17909) |
| `TWindowMessage::update_scroll` easing `step = max(15.0f, 0.15f*distance)` | `TWindowMessage.cpp:132-147` | `update_scroll__14TWindowMessageFv = .text:0x802698C4` (:17769) |
| `reset_scroll` (3 zeroes) | `TWindowMessageLog.cpp:124-128` | `reset_scroll__17TWindowMessageLogFv = .text:0x8026A5F8` (:17798) |
| `run_task` tick law (animation then update_scroll order) | `TWindowMessageLog.cpp:286-298` | `run_task__17TWindowMessageLogFv = .text:0x8026AA98` (:17811) |

**Handle / window types**: pure float state — `pending_scroll`,
`target_scroll_y`, `scroll_offset[1]` on the `TWindowMessageLog*` + the 0xC
`WindowScrollBar*` (`extent` offset 0 / `frame` offset 8, asserts
`WindowScrollBar.h:26-27`) [C].

**Stamp site**: same glue TU as 284; the slice is (a)-grade float math ONCE the
3-float state + scrollbar extent are host-side — which only the 284 window chain
lands → **ordering dependency 284 ⇒ 285** [C (dependency), O (exact host field
layout — the L7-1 carrier must grow to hold the three floats; prelude :74-76
carrier has NO members today)].
**Counted rows it flips**: none directly — 285 rides the 284 flip list. If 285
lands verbatim-slice it consumes the same `g9_*` witnesses, no new counter.
**Supply**: none disc-side. [O] `update_fade_offset` (`TWindowMessageLog.cpp:92-104`,
symbols :17796 `0x8026A52C`) also touches the 3 floats from the FADE side —
R7SEAMS did not put it in any 284..290 leg; decide whether the 285 test pins it
as untouched or slices it.

---

## 3. HG3-286 — analog scroll input law (`run_task` sign-split)

**Era symbol + two sources** [C]: `TAdScrollWinGC::run_task` — C
`src/pso/ui/frontend/TAdScrollWinGC.cpp:75-103` re-read: state1 close-timer
`++m_close_timer > 4.5f → queue_destruction; return` :80-84 · alpha ramp
`m_alpha += 0xC` clamp `0xFF` :87-88 · marker rect `531,353→603,373` :89-92 ·
`d = controller_physical_port_bank.controllers[0].cstick_y` :93 · `d<0`
`add_pending_scroll(0.3f*(d+0x19))` :94-99 (guard `m_window != NULL` :96) ·
`d>0` `advance_scroll(0.3f*(d-0x19))` :100-102 · `d==0` falls through both
(dead) — symbols `run_task__14TAdScrollWinGCFv = .text:0x80327544;
size:0x154` (:22585).
Field: `s16 cstick_y` — `include/pso/system/ControllerInputState.h:26` inside
`ControllerInputContext` (:7-37), `controllers[4]` at :44, layout asserts
`.size 0x50` :48, `keyboard` offset 0x160 :51, `ControllerInputState` size 0x1B0
:53 [C].

**Handle / window types**: reads the bank global only; stamps `m_window`
NULL-guard behavior (both :96 and :100 guard — the window handle must be live
for any scroll effect, so 286 has an IMPLICIT dependency on 284's handle or on
an injected stand-in) [C].
**Stamp site**: host injector is LIVE at the input seat —
`host/input/include/pso_input.h:81`
`void  pso_input_pad_axes(s32 port0_3, s16 sx, s16 sy, s16 cx, s16 cy); /* raw PADStatus units */`
and the pump gate :52
`extern int pso_input_pump_live;           /* step-3 seam-wrapper gate, DEFAULT 0 (byte-green)     */`
[C]. The first flipper of `pso_input_pump_live` is exactly this leg
(`docs/p2-bringup7-input-1.md` §HOLD: "first flipper = HG3-286 probe";
`host/bringup/ladder7_seam.cpp:126` comment "only HG3-286+ probes flip it").
**Counted row it flips** (verbatim, `host/bringup/ladder7_seam.cpp:137`):
`void update_keyboard_input_frame(void) { l7_note(LC7_KBD_FRAME); g_kbd_calls++; }`
— stays a counter, but is now REACHED via the seat pump when the flag flips; the
`controller_stuff` def `ladder7_seam.cpp:135`
`void controller_stuff(void) { l7_note(LC7_CTRL_STUFF); g_ctrl_calls++;`
is the seam that fires `pso_input_pump_frame()` (BRINGUP7 step-3, already in
committed state).
**Supply**: [O] `cstick_y` raw→bank-copy path: `pso_input_pad_axes` writes the
seat's shadow (`pso_input_injected[4]`, `docs/p2-bringup7-input-1.md` landed
step 1) — the exact per-frame order that lands `cstick_y` into
`controller_physical_port_bank.controllers[0]` at the 0x1A context offset the
era pump uses is the seat's read_pads→bind law; 286's test must drive
`pso_input_pad_axes(0,0,0,d,d)` per the BRINGUP7 §HOLD note and assert the
sign-split, not poke the bank field directly.
**Disc supply**: none.

---

## 4. HG3-287 — agreement state machine

**Era symbol + two sources** [C]: `TAdAgreementBaseGC::update_state` — C
`src/pso/ui/frontend/TAdAgreementBaseGC.cpp:56-106` re-read (state0
`create_agreement_callback` :60-63; state1 confirmation/selection/B-law
:64-80 — B-button OR `test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], 2)` OR
`test_controller_flag_4c_color(&controller_input_state.keyboard, 2)` :76;
state2 `close()` callback + `on_closing()` + `frames>4.5f` latch :81-92;
state3/4/5 fires :93-101; `prev!=state` frames-reset :103-105) — symbols
`update_state__18TAdAgreementBaseGCFv = .text:0x80329830; size:0x1EC` (:22718).
- callback home `:52-54` → `TAdEnterSerialAccessGC::create_callback`
  `src/pso/ui/frontend/TAdEnterSerialAccessGC_802ACF04.cpp:7-9` (`new
  TWindowCallBack(pos, size, cb)`), pos/size `{85,384}`/`{470,60}`
  `TAdAgreementBaseGC.cpp:26-27`; symbols
  `create_callback__22TAdEnterSerialAccessGCFPvPvPFPvPv_v = .text:0x802ACF04` (:19656) [C].
- ctor law `:115-130`: `new TAdBackGC` :123, `new TAdBackTxtGC` :124, cursor on
  `tl_clipout` :125 with 2 × `append_entry` :126-127 (rect table :23
  `{89,394}/{89,414}`), `set_wait_directions_released` :128, **`set_selection_index(1)`
  :129 = DEFAULT DECLINE**; symbols `__ct__9TAdBackGCFP7TObject =
  .text:0x8029A8C0` (:19020), `__ct__12TAdBackTxtGCFP7TObject = .text:0x8029BBF0`
  (:19059), `set_selection_index__14TAdSelectCurGCFl = .text:0x80300098` (:21636) [C].
- trial overrides `TAdTrialAgreementGC.cpp:39-41` (on_agree→`open_time_set_scene`,
  on_decline→`request_main_phase((saddr)((void*)0))`, on_closing→scroll_window
  close+NULL); symbols `on_decline__19TAdTrialAgreementGCFv = .text:0x80335674`
  (:23070), `on_agree__19TAdTrialAgreementGCFv = .text:0x80335698` (:23071),
  `on_closing__19TAdTrialAgreementGCFv = .text:0x803356B8` (:23072);
  `request_main_phase__Fl = .text:0x8000F9CC` (:495) [C].
- button primitives: `test_pressed_buttons_packed`
  `system/ControllerInput.cpp:681-684` (reads `pressed_with_sticks` &
  `pack_button_mask` — packer :670-672), `test_controller_flag_4c_color`
  :677-679 (reads `controller_input_state` ctx `pressed_with_sticks` &
  `all_direction_mask`); symbols :11526 `0x801A6DA0`, :11525 `0x801A6D60`,
  packer :11523 `0x801A6D10`, mask :11521 `0x801A6CEC` [C].

**Handle / window types**: `callback_window` is a **`TWindowCallBack*`**
(`create_callback` returns `new TWindowCallBack`, `TAdEnterSerialAccessGC_802ACF04.cpp:7-8`;
`close__11TWindowBaseFv = .text:0x80244A14` symbols :16757 — the `close()` the
state2 fires :83) [C]. **Rider [O]**: `TAdBackGC` + `TAdBackTxtGC` are minted by
the base ctor :123-124 but are in NO rung-7 seam row; the 287 slice must count
them or land their (a)-grade ctors — R7SEAMS did not decide.
**Stamp site**: `TAdTrialAgreementGC::run_task` = `update_state()`
(`TAdTrialAgreementGC.cpp:76-78` [C]) reaches the glue TU where HG3-280 landed
the STORE-LEVEL fires — test rows `hg3_trial_test.cpp:236-245` (quoted below in
§7) become INPUT-DRIVEN.
**Counted rows it flips** (verbatim, `host/bringup/include/ladder9_trial_prelude.h:54`):
`void reset_controller_input_state(void);                    /* system/ControllerInput.h:18 */`
(COUNTED slot, prelude :54 def-line; seam def in `hg3_trial_seam.cpp`) [C].
**Supply**: R-E two-source law (verified this turn at :76 + :158-159 below):
pad path = the BANK, keyboard path = `controller_input_state.keyboard` — the
287 canaries must press BOTH or pin which source the test drives
(`docs/p2-rung7-seams-1.md` R-E). Pump flip is 286's; 287 consumes it.
**Disc supply**: none.

---

## 5. HG3-288 — cursor nav slice (`TAdSelectCurGC::run_task`)

**Era symbol + two sources** [C]: C `src/pso/ui/frontend/TAdSelectCurGC.cpp:124-191`
re-read — gate :128 (`navigation_locked==0 && confirmation==0 && entry_count!=0`);
directions-released gate :129-138 via
`test_previous_buttons_remapped(&controller_input_state.controllers[0], 0x10/0x20)`
:131-132; up/down :140-149 =
`test_buttons_press_or_repeat_color(&controller_input_state.controllers[0], 0x10/0x20, 6, 1)`
OR keyboard mirror `test_buttons_press_or_repeat(&controller_input_state.keyboard, …)`
:141/:146 with `play_sound_effect(0x54100,…)` :142/:147; wrap :151-156;
confirm mask-4 :157-162 reads the **BANK**
(`test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], 4)` :158)
OR keyboard :159, `confirmation = 1` :161; alpha decay −25 clamp :164-170;
pending_command table :171-190 — symbols
`run_task__14TAdSelectCurGCFv = .text:0x802AED98; size:0x2F0` (:19711),
`test_previous_buttons_remapped__FP22ControllerInputContextl = .text:0x801A6E20`
(:11528), `test_buttons_press_or_repeat_color__FP22ControllerInputContextlll =
.text:0x801A6EA0` (:11530), `test_buttons_press_or_repeat__FP22ControllerInputContextlll
= .text:0x801A6F38` (:11532) [C]. C consumers of the primitives re-opened:
`system/ControllerInput.cpp:690-692` (remapped = `held_with_sticks &
cstick_direction_mask`, mask home :666-668) and :698-701 (repeat = `input_press_or_repeat`,
symbols :11534 `0x801A6FF8`) [C].
**Handle / window types**: none — pure `TAdSelectCurGC` state (cursor mints on
`tl_clipout` parent, ctor :125 of the base). `confirmation_result`/`selection_index`
accessors symbols `0x801334D4`/`0x801334DC` (:7999-8000) [C].
**Stamp site**: glue TU; class (b) — verbatim slice + INJECTED
`pressed_with_sticks`/`held_with_sticks` bits via the seat.
**Counted rows it flips**: `host/bringup/hg3_trial_seam.cpp` has NO cursor
counter today (grep: cursor absent from bringup prelude/seam — CONFIRMED this
turn); the flip is the prelude carrier :77-79 `TAdAgreementBaseGC : TObject`
shell growing the `cursor`/`state`/`next_state`/`frames`/`callback_window`
members the 287/288 slices touch (L7-1 grammar) — counted externs to name:
`play_sound_effect` ×3 sites (:142/:147/:160) [C — R7SEAMS T7-S5 counted them;
the roster grades govern].
**Supply**: same R-E law as 287 — nav reads `controller_input_state` (NOT the
bank), confirm reads the bank: a bank-only injection drives 287's B-read and
288's confirm but silently misses up/down (this asymmetry is RE-VERIFIED this
turn from :131/:140/:145 vs :158 — pin it in the canary). `pso_input_pad_press`
(`pso_input.h:80` [C verbatim]: `void  pso_input_pad_press(s32 port0_3, u16 pad_bits);    /* PADStatus-native button word     */`)
plus `pso_input_key_report` (:83) are the two-source API pair.
**Disc supply**: none (texture-rect visuals `update_texture_rectangles` :127 is
(d)-grade asset ride — [O] whether 288 counts it; it fires BEFORE the gate at
:127 every frame).

---

## 6. HG3-289 — close → 4.5-tick destroy timing

**Era symbols + two sources** [C]:
- `TAdTrialAgreementGC::on_closing` `TAdTrialAgreementGC.cpp:41` →
  `scroll_window->close_window(); scroll_window = NULL;` [C, §4 rows].
- `TAdScrollWinGC::close_window` C `TAdScrollWinGC.cpp:105` (`m_window->close()`
  then NULL); `close` :107-110 (`close_window(); m_state = 1;`); symbols
  `close_window__14TAdScrollWinGCFv = .text:0x80327504` (:22584),
  `close__14TAdScrollWinGCFv = .text:0x803274D0` (:22583) [C].
- self-destruct: `run_task` state1 `++m_close_timer > 4.5f →
  queue_destruction()` `:80-84`; agreement state2 4.5-tick latch
  `TAdAgreementBaseGC.cpp:87-91` — TWO independent 4.5 timers, same constant,
  DIFFERENT objects (source law re-verified this turn) [C].
- dtor: `~TAdAgreementBaseGC` `:109-112` queues callback_window + cursor;
  `~TAdScrollWinGC` `TAdScrollWinGC.cpp:67-73` queues+NULLs `m_window` and calls
  `clear_chat_log()` (symbols `clear_chat_log__Fv = .text:0x8026A14C` :17789) [C];
  symbols `__dt__18TAdAgreementBaseGCFv = .text:0x80329A1C` (:22719),
  `__dt__14TAdScrollWinGCFv = .text:0x80327698` (:22586).
- scene destroy: `run_game_mode_select_frame` case1 `:498-504`
  `queue_destruction(); game_mode_scene_instance = NULL;` [C].
**Handle / window types**: `TWindowMessageLog*` (m_window NULL-out :68-71/:105),
`TWindowCallBack*` (state2 close :82-85 — §4).
**Stamp site**: seam def `host/bringup/hg3_trial_seam.cpp:140` (verbatim):
`void TObject::queue_destruction() { g9_queued_destroy_calls++; g9_note("x:queue-destroy"); }`
— the FIRST leg that needs the ORDER between the two counted 4.5 timers and the
NULL-out visible through `g9_note` witness tags.
**Counted rows it flips** (verbatim, committed state):
- `host/bringup/ladder3_test.cpp:157`:
  `void TObject::queue_destruction() { g_queue_destruction_calls++; }` (ladder3
  scope — stays; cited because it is the other queue_destruction counter and the
  brief's "counter only" claim [C])
- `host/bringup/include/ladder9_trial_prelude.h:159`:
  `extern int g9_queued_destroy_calls, g9_runsls_calls, g9_noop_calls;`
- test expectation `hg3_trial_test.cpp:259-261` (HG3.278a: "queue_destruction
  counted deferral — allocator walk is the pool lane's").
**[O] real teardown**: `queue_destruction` remains a counter in bringup (R7SEAMS
T7-S7: no linked-list slot like era `:F430` semantics). 289's honest ceiling per
that seam row is FIRE-COUNT + NULL-OUT order proof; the era list-insert is a
pool-lane prerequisite, not a 289 sub-leg. The W-POOL free path (`mem_free` at
`TWindowMessage.cpp:327`, era dtor of TWindowMessageLog `delete scroll_bar`
`TWindowMessageLog.cpp:300`) inherits the same [O] allocator gap as §1.
**Disc supply**: none.

---

## 7. HG3-290 — 0x17→8 first two-store end-to-end walk

**Era symbols + two sources** [C] (all re-opened at `src/pso/ui/frontend/TAdMultiChgGameModeGC_8023E7A8.cpp` this turn):
- `sync_mode_state()` = `chg_game_mode_state_synced = multi_chg_game_mode_state`
  :547 (one-behind law); symbols `sync_mode_state__21TAdMultiChgGameModeGCFv =
  .text:0x8023F654; size:0xC` (:16606).
- `open_time_set_scene()` :283-287 (sync + `multi_chg_game_mode_state = 8` +
  `game_mode_scene_change_state = 1`); symbols
  `open_time_set_scene__21TAdMultiChgGameModeGCFv = .text:0x8023EC14` (:16585).
- `create_mode_scene` :318+ cases 23 `new TAdTrialAgreementGC(tl_01)` :397-398,
  8 `(TObject *)new TAdTimeSetGC(tl_01)` :351-352, 0 `new TTitleScene(tl_01)`
  :336-337; symbols `create_mode_scene__21TAdMultiChgGameModeGCFv =
  .text:0x8023ED34; size:0x42C` (:16591).
- destroy/create walk `run_game_mode_select_frame` :494-530 case1 :498-504 →
  case2 :505-508; symbols `run_game_mode_select_frame__Fv = .text:0x8023F3F8
  size:0xEC` (:16596).
- BGM skip gate inside `create_mode_scene` :320-334 (in-span modes {0,8,23} all
  on the skip list → `apply_bgm_col_ctrl` must stay 0-fire across the walk) [C].
**Handle / window types**: none new — the scene instance handle
`game_mode_scene_instance` (TObject*) transitions live→NULL→live.
**Stamp site**: glue already carries S11/S12/S13 REAL slices
(`docs/p2-bringup5-roster-1.md` lineage; prelude :66-69 declares
`open_time_set_scene`/`open_title_scene`/`create_mode_scene` [C]); 290 is a **test-file leg**: it
connects HG3-280's store fire to HG3-278's walk in ONE run —
`host/bringup/hg3_trial_test.cpp:237-241` (verbatim opening line):
`multi_chg_game_mode_state = 0x17; chg_game_mode_state_synced = 29; game_mode_scene_change_state = 0;  /* the arrival state (trial screen live) */`
then two `run_game_mode_select_frame()` calls mint `TAdTimeSetGC` (counted
shell `hg3_trial_seam.cpp:143` verbatim:
`TAdTimeSetGC::TAdTimeSetGC(TObject *parent) { g9_timeset_ctor++; g9_timeset_parent_is_tl_01 = (parent == tl_01); g9_note("x:timeset-ctor"); }`).
**Counted rows it flips**: none — the shells stay counted (title is HG3-291,
per prelude :98 verbatim: `TTitleScene(TObject *parent);                /* COUNTED shell — (d) S16 asset+input heavy (HG3-282 stretch; O1 never reaches it) */`).
**Supply**: [C] `TAdTimeSetGC::apply_settings` NULL-branch is the 8→0 REST
point, already landed (HG3-281, `hg3_trial_test.cpp:283+` section); 290 stops at
arrival at 8. R-G posture stands: host keeps `probe_card_slot(0)==0` so the
`wait_for_load` busy loop (`TAdTrialAgreementGC.cpp:42-49`, double-called at
:64/:68 [C]) is never entered.
**Disc supply**: none in-span (BGM skip list proven [C]).

---

## 8. Cross-leg ledger (for the build seat)

| leg | flips counted rows at | two-source status | supply dependency | top OPEN items |
|---|---|---|---|---|
| 284 | prelude :74-76/:100-102 + seam :137/:142 | symbols+C ✓ | host `mem_alloc`/`new` def MISSING; message-log surface; font F-gate boundary | WindowTextEntry alloc-site sizing; allocator promotion choice |
| 285 | (rides 284) | symbols+C ✓ | 284 lands the float state first | carrier layout; `update_fade_offset` posture |
| 286 | ladder7_seam :135/:137 reached via pump flip | symbols+C ✓ | input seat LIVE (0x1B0 era layout) | raw→bank copy law for cstick_y |
| 287 | prelude :54 (+ carrier :77-79 growth) | symbols+C ✓ | R-E both-source canaries | TAdBackGC/TAdBackTxtGC counted-vs-sliced |
| 288 | carrier growth; `play_sound_effect` roster | symbols+C✓ | bank-vs-cis asymmetry (RE-VERIFIED) | `update_texture_rectangles` posture |
| 289 | seam :140 witness order | symbols+C ✓ | allocator free-path gap (shared w/ 284) | real queue_destruction list = pool lane, not 289 |
| 290 | test-file only | symbols+C ✓ | none new | — |

Order forced by evidence: **284 → 285 → 286** (handle must be live for :96/:100
guards and for the 3-float state); 287/288 independent of 284 after the seat;
289 needs 284 (m_window) + 287 (state2); 290 rides existing REAL slices.

## Method / honesty

Every era file:line and symbols.txt row above was opened THIS turn from the
submodule at `6b38b53837` (grep/awk with line numbers, batched); every host row
is verbatim from the committed tree `main`@`5f319d2`. Zero builds, zero repo
writes outside this file; no disc path printed (font asset named by path-class
only); submodule never checked out or modified; waiver header untouched; never
pushed; board untouched. [O] entries are questions, not claims.
