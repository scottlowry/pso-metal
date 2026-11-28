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

**PM-HG3-OPENQ pass-2 (card `PM-HG3-OPENQ`, 2026-11-28):** all nine pass-1 **[O]**
rows were re-adjudicated from sources freshly opened this pass — era pin
`6b38b53837` re-read (no checkout; submodule verified clean at the pin same-turn),
host rows re-sampled at the current tip `757ffda` (every host line already cited
in this sheet re-sampled verbatim this pass: prelude :74-76/:100-102, seam
:137/:140/:142/:143, ladder7 :126/:135/:137, test :212/:237/:259, crt0 :42-43 —
all unchanged from `5f319d2`). Outcome: **9/9 closed** — every [O] row resolved
with C file:line + symbols-row cites, rewritten in place as **[O→RESOLVED]**;
the allocator gap is resolved to the era call-site census + supply spec in the new
**§9**. One pass-1-era hand-down is corrected: the R7SEAMS `queue_destruction`
"linked-list insert" characterization does NOT hold at the pin (§6). No build seat
question survives this sheet unclosed; the one named residual (§6: host task-tree
sweep for the real `delete`) is assigned to the pool lane with era law pinned.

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
- **Message-log surface** [O→RESOLVED]: the log ctor calls `load_chat_history()`
  (`TWindowMessageLog.cpp:314`, body :33-42) over the era zero-init .bss def
  `char *chat_log_lines[30]` (`TWindowMessageLog.cpp:31`; header decl
  `TWindowMessageLog.h:35`). **Real slice, (a)-grade**: the body is self-contained
  (loop `append_line(chat_log_lines[i])` on non-NULL :35-39 + `complete_reveal()`
  :40 + `clamp_scroll_offset()` :41 — all pinned by §1/§2 rows), **zero allocator
  calls, zero disc** (symbols `load_chat_history__17TWindowMessageLogFv =
  .text:0x8026A360; size:0x6C` — :17792). The entry-writer sits on the NET/chat
  supply path, not the leg: `chat_log_add_line` (`TWindowMessageLog.cpp:224-241`)
  pulls from `scroll_win_chat_log_heap->heap_alloc` — a second THeap minted by
  `init_chat_log_heap` (game-mode table row
  `TAdMultiChgGameModeGC_8023E7A8.cpp:120`; symbols :17815 `0x8026ACDC` / :17814
  `free_chat_log_lines 0x8026AC50`). Offline trial boot ⇒ all 30 slots NULL ⇒
  pinned observable = **zero append-fires + complete_reveal ×1 +
  clamp_scroll_offset ×1**. Host work: era-def twin `chat_log_lines[30]` (the
  host zero-def era-globals grammar is already committed, `ladder7_seam.cpp:26-33`).
  Pass-1 [O] real-slice-vs-counted — closed to slice.
- **Font F-gate ordering**: glyph RENDER is out of scope (class (d) — R7SEAMS
  T7-S4; the font lane's F1-F4 landed per `docs/p2-fontq-2.md` /
  `docs/p2-fontq-3.md` — pass-1 said F4..F8 HELD, corrected at tip `757ffda` —
  F5..F8 HELD).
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
- [O→RESOLVED] **WindowTextEntry sizing** — measured this pass; the entries mint
  in exactly ONE place and the append path allocates nothing on the 284 store leg.
  Chain re-read at pin: `create_message_log_window` runs `set_message_window_size
  (size, 0x1E)` (`TWindowMessageLog.cpp:268` → body `TWindowMessage.cpp:297-303`,
  writes `message_window_layout_entries.rows = rows` :302) BEFORE the `new` :269;
  the base-ctor path `TWindowBase(descriptor, client, parent)`
  (`TWindowMessage.cpp:329` → `TWindowAddition::TWindowAddition` — body bound in
  a foreign TU, `TWindowArea.cpp:83-86` → `TWindowBase.cpp:845-848`) runs
  `init_window` :847 →
  `init_window_layout_entries(&entry_list, ((WindowDescriptor*)descriptor)->layout,
  client)` (`TWindowBase.cpp:279`; body `WindowLayoutEntries.cpp:81-132`, symbols
  `init_window_layout_entries__FP19WindowLayoutEntriesPCvl = .text:0x80257D44;
  size:0x30C` — :17312): `count = cols*rows = 1×0x1E = 30` :94, `items =
  mem_alloc(30*4)` = **0x78** :100, and the rows-loop RESETS `rec = desc->recs`
  every row :104 — with `message_window_layout_entries` = `.data:0x804D06F8;
  size:0x24` (:43771 = header + ONE 0x1C `TextLayoutRecord`,
  `WindowLayoutRecord.h:37-44`) it mints **30 identical `case 3` entries**: 30 ×
  `::operator new(0x2C)` + `__ct__15WindowTextEntryFP16TextLayoutRecordl`
  :126-128 (symbols `0x8025AF90; size:0xC0` — :17384; entry size 0x2C,
  `WindowTextEntry.h:36`). The entry ctor itself allocates NOTHING
  (`WindowTextEntry.cpp:234-249`: record-field copies; `text = rec->text` = NULL
  :248). The window ctor adds `lines = mem_alloc(0x1E × sizeof(TWindowMessageLine))`
  = `mem_alloc(0xF0)` (`TWindowMessage.cpp:340`; line record = 2×s32 = 8,
  `TWindowMessage.h:10-13`) and `new WindowScrollBar` = **0xC**
  (`TWindowMessageLog.cpp:311`; plain struct NOT under TObject —
  `WindowScrollBar.h:12-21`, so scalar `::operator new`; symbols
  `__ct__15WindowScrollBarFPC10NJS_POINT2 = .text:0x8026DA0C; size:0x38` — :17913).
  `append_message_window_line` writes through `get_array_entry(next_line)`
  (`TWindowMessage.cpp:191`; impl `entry_list.items[index]`,
  `TWindowSubStatusDisp.cpp:5`, symbols `0x80223B88; size:0x10` — :15941) and
  calls `set_text_entry_string(e, text, 0)` for the trial's flags=1 :214-218 —
  the pointer-store branch (`WindowTextEntry.cpp:157-158`); the `mem_alloc(num+1)`
  copy :151-153 fires ONLY under flag 0x20 (soft-keyboard writers).
  `scroll_up_line` (`TWindowMessage.cpp:30-43`) is pure float. Live demand per
  284 window: totals in §9. Pass-1 [O] "UNMEASURED, no size stated" — closed.
- [O→RESOLVED] **Host allocator surface**: `mem_alloc` / era scalar `operator new`
  still have **zero definitions under `host/**`** (re-grepped at tip `757ffda`;
  F4's `mem_alloc_h` is a test-local calloc twin, `font_test.cpp:385-391`, not an
  era binding) — but the regime is NOT missing: era `memory.cpp` (home of
  xmalloc/xfree/sys_alloc/`init_system_heap_and_global_allocator`,
  `memory.cpp:26-62`) already compiles **VERBATIM from the read-only tree**
  (`bringup.mk:18` `MEMORY_SRC := $(DECOMP_ROOT)/src/pso/system/memory.cpp`,
  rule :117) and `osalloc_era.c` is a 1:1 era OSAlloc port (`osalloc_era.c:5-19`)
  ALREADY LINKED into `hg3_trial_test` (`bringup.mk:558`); the `hg3` rule just
  doesn't link `$(OUT)/memory.o` yet (`ladder_test` does, `bringup.mk:170`).
  The decision closes to **era-shape defs, not ladder6 promotion**: W-POOL
  (crt0.c:42-43) is a 0x4000 *tag-space shape anchor* with no node allocator
  (`hg1_windows.h:63-65` = anchor-table struct; :16-17 names it obj_heap-SHAPE),
  while the era `obj_heap` is `xmalloc(0x7a000)` (`THeap.cpp:80-84`). The full
  call-site census and the exact thin-supply spec (S1-S4) are **§9**. Pass-1 [O]
  "promote-or-new" — closed to new-thin-wraps + existing-port link.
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
lands → **ordering dependency 284 ⇒ 285** [C (dependency); O→RESOLVED (exact host
field layout): pin the carrier to the era offsets — `scroll_offset[2]` = **0x68**
(DIRECT assert, `TWindowAddition.h:19/:24`), `target_scroll_y` = **0x84**,
`pending_scroll` = **0x94** (DERIVED from field order under the size asserts
`TWindowMessage.h:42` ⇒ 0x90 and `TWindowMessageLog.h:20-21/:33` ⇒ 0x98;
`lines` @0x7C/`next_line_y` @0x80 sit ahead of target_scroll_y in
`TWindowMessage.h:28-35`) — derived offsets are canary targets for the build
seat, direct asserts are hard (prelude :74-76 carrier today has NO members)].
**Counted rows it flips**: none directly — 285 rides the 284 flip list. If 285
lands verbatim-slice it consumes the same `g9_*` witnesses, no new counter.
**Supply**: none disc-side. [O→RESOLVED] `update_fade_offset`
(`TWindowMessageLog.cpp:92-104`, symbols :17796 `0x8026A52C`) is **pinned
UNTOUCHED** for 285 — provably not-called on the host seat, two grounds: (1) its
only era caller is the WINDOW's own `run_task` :296 (this pass's grep: def :92,
call :296, decl `TWindowMessageLog.h:16` — nothing else), and that run_task runs
only from the client-root task-tree sweep (the ctor chain attaches the window to
`get_client_window_root(client)`, `TWindowBase.cpp:846` →
`TWindowCtrlMain.cpp:670`), which bringup keeps COUNTED (`TWindowCtrlMain` shell,
`ladder9_trial_prelude.h:100-102`); `TAdScrollWinGC::run_task`
(`TAdScrollWinGC.cpp:75-103`) never calls `m_window->run_task()` — it touches only
the scroll-float methods. (2) Even if pumped, its float writes are guarded by
`height_change != 0` :99, which needs the `update_fade` tween to move
`frame_size[1]` (`TWindowBase.h:33`; symbols `update_fade__11TWindowBaseFv =
.text:0x80246258` :16780) — a TWindowBase-family method this sheet never claimed. Test posture: assert
zero-fire, no carrier growth for fade state. Pass-1 [O] untouched-vs-sliced —
closed to untouched.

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
**Supply**: [O→RESOLVED] the `cstick_y` raw→bank-copy law is **era-verbatim on
the host seat already**: `pso_input_pump_frame` runs
`read_pads → bind_controller_devices → controller_stuff →
update_keyboard_input_frame` in era order (`host/input/input_state.cpp:139-144`)
and `controller_stuff`/`read_pads` are LINKED ERA SLICES (slice list
`gen_input_pump.py:24-28` names ControllerInput.cpp functions;
`input_slices.sha256` pins the era file's sha `f84360c2af…` at the pin). The
law the 286 test asserts, cited at pin: bank-1 pass `pad =
controller_physical_port_bank.controllers` (`ControllerInput.cpp:302`), slot
copy gated by `source_status[i] == 1` :308, **`cstick_y = -slot->substickY`**
:322-323 — the sign flip is the ERA's (PADStatus-native `substickY` is inverted;
the injector stores the raw `(s8)cy` and defers, `input_state.cpp:121-122`),
deadzone `(-31, 31] → pad->cstick_y = 0` :336-338 — measured on the FLIPPED
value, so it is asymmetric in raw-PADStatus terms. So `pso_input_pad_axes
(0,0,0,cx,cy)` + one pump lands `controllers[0].cstick_y = -cy` unless
`cy ∈ [-31, +30]` (raw), which lands 0. The test drives
`pso_input_pad_axes(0,0,0,d,d)` per BRINGUP7 §HOLD and asserts the sign-split
THROUGH the pump (direct bank pokes are now CLOSED as a posture: the same era
slice runs seat-side, so a direct poke would test nothing the pump doesn't).
Symbols `controller_stuff__Fv = .text:0x801A5F1C; size:0x5F4` (:11509),
`bind_controller_devices__Fv = .text:0x801A6510` (:11510). Pass-1 [O]
raw→bank law — closed.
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
`close()` the state2 fires :83) [C]. **Rider [O→RESOLVED]**: `TAdBackGC` +
`TAdBackTxtGC` (base ctor mints `TAdAgreementBaseGC.cpp:123-124`) close to
**(a)-grade verbatim slices** — the ctors are pure field stores with NO inner
allocation: `m_name / m_depth = -400.0f / render_direct = 1`
(`TAdBackGC.cpp:76-80`; symbols :19020) and `m_name / frame = -1 / m_depth =
0.0025641026f / render_direct = 1` (`TAdBackTxtGC.cpp:65-70`; symbols :19059);
run_tasks are empty / a frame-tick to 0xE (`TAdBackGC.cpp:73` /
`TAdBackTxtGC.cpp:53-59`); carrier sizes 0x24 / 0x28 (`TAdBackGC.h:24`,
`TAdBackTxtGC.h:26`). Their `new` rides `TObject::operator new → obj_heap`
(`TObject.cpp:221-223`) — the SAME §9 seam, no extra supply. Roster rows 4/5
grade the TEXTURE register/release functions (c)
(`docs/p2-bringup5-roster-1.md:39-40` = `register_texture_f256_ad_pic_2`
`TAdBackGC.cpp:90`, `TAdSinglePlyChrSelectGC::free_global` :84, and the
TAdBackTxtGC twins :80/:86) — those are render-side and NOT what 287 mints; the
render bodies (`TAdBackGC.cpp:53+`, `TAdBackTxtGC.cpp:34-51`) stay (d) with the
font/draw lane. Pass-1 [O] counted-vs-sliced — closed to sliced, cited.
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
**Disc supply**: none — and the pass-1 (d) label was misapplied:
`update_texture_rectangles` (`TAdSelectCurGC.cpp:40-74`, symbols
`update_texture_rectangles__14TAdSelectCurGCFl = .text:0x802AEAA4; size:0x104`
:19708) writes BAKED UV float constants into the member `quads[48]` (@0xBC,
48 × 0x20, `TAdSelectCurGC.h:43/:56-57`) keyed by `confirmation_result()` —
zero allocator, zero disc, `frame` arg unused in the body; only its OUTPUT is
consumed by the (d)-grade `draw_quads` path. [O→RESOLVED] 288 **slices it
verbatim** — it fires pre-gate every frame (:127, so the slice must run before
the :128 gate like the era) — with the switch-gap canary: `confirmation_result ∉
{0,1}` ⇒ no quad-table write (the switch has NO default, :44-72). Pass-1 [O]
count-vs-slice — closed to slice.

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
**[O→RESOLVED with correction] real teardown**: the pin shows era
`queue_destruction` is a **flag store, not a linked-list insert** —
`m_flags |= QUEUE_DESTRUCTION` (bit 0x0001, `TObject.h:29`; inline def
`TObject.h:124`, out-of-line twin `TAdADXlogo.cpp:69`; symbols
`queue_destruction__7TObjectFv = .text:0x80019A50; size:0x10` :733). The R7SEAMS
T7-S7 phrase "no linked-list slot like era `:F430` semantics" therefore does NOT
hold at the pin — there is no era list-insert to wait for. Consumption is the
task-tree sweep `TObject::run_tasks` (`TObject.cpp:116-140`:
`QUEUE_DESTRUCTION && !DISALLOW_DESTRUCTION → delete node` :122-123;
`CHILD_QUEUE_DESTRUCTION → delete_children + run_task` :125-128; symbols
`run_tasks__7TObjectFv = .text:0x8022A8DC; size:0xF8` :16160). Consequences for
289: the ceiling RAISES from fire-count to **(a)-grade FLAG-STORE slice** — the
carrier grows `m_flags` and `queue_destruction` sets 0x0001 visibly (the counted
def `hg3_trial_seam.cpp:140` becomes store+counter), keeping the two-4.5-timer
order + NULL-out proofs; the real `delete` still needs the client-root tree pump
(TWindowCtrlMain stays counted, §2) — **named residual, assigned to the pool lane:
host task-tree sweep with `DISALLOW_DESTRUCTION` respect**, not an era-semantics
question. The W-POOL free path is fully era-mapped now (no longer an [O] void):
`TObject::operator delete → obj_heap->heap_free` (`TObject.cpp:225-227`,
`heap_free__5THeapFPv = .text:0x8014106C` :8514), `mem_free → xfree →
global_allocator->release` (`TOBoss4Rock.cpp:8-11` twin def; `memory.cpp:45-47`,
symbols `mem_free = .text:0x80147A80` :8738), the TWindowMessage dtor
`mem_free(lines)` (`TWindowMessage.cpp:326-328`) and the log dtor
`delete scroll_bar` (`TWindowMessageLog.cpp:299-302`) all land on the §9 supply —
the dtor CHAIN executes only under the pool-lane sweep. `clear_chat_log`
(dtor call `TAdScrollWinGC.cpp:67-73`, symbols :17789) rides the chat-heap
release (`TWindowMessageLog.cpp:160-173`, `scroll_win_chat_log_heap->heap_free`
+ `move_words`).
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

| leg | flips counted rows at | two-source status | supply dependency | OPEN disposition (pass-2) |
|---|---|---|---|---|
| 284 | prelude :74-76/:100-102 + seam :137/:142 | symbols+C ✓ | §9 supply spec (era-port link + 4 thin defs + verbatim THeap) | CLOSED: entry sizing measured (§1); allocator §9; chat-log slice (§1) |
| 285 | (rides 284) | symbols+C ✓ | 284 lands the float state first | CLOSED: carrier offsets pinned (§2); `update_fade_offset` pinned not-called (§2) |
| 286 | ladder7_seam :135/:137 reached via pump flip | symbols+C ✓ | input seat LIVE (0x1B0 era layout) | CLOSED: raw→bank law = linked era slice, flip+deadzone cited (§3) |
| 287 | prelude :54 (+ carrier :77-79 growth) | symbols+C ✓ | R-E both-source canaries | CLOSED: TAdBackGC/TAdBackTxtGC = (a)-grade slices (§4); ride §9 obj_heap |
| 288 | carrier growth; `play_sound_effect` roster | symbols+C✓ | bank-vs-cis asymmetry (RE-VERIFIED) | CLOSED: `update_texture_rectangles` = verbatim slice + switch-gap canary (§5) |
| 289 | seam :140 witness order | symbols+C ✓ | §9 free-path (era-mapped) | CLOSED w/ correction: flag-store era law pinned; real delete = POOL-LANE task-tree sweep (named residual, §6) |
| 290 | test-file only | symbols+C ✓ | none new | none was open; unaffected |

Order forced by evidence: **284 → 285 → 286** (handle must be live for :96/:100
guards and for the 3-float state); 287/288 independent of 284 after the seat;
289 needs 284 (m_window) + 287 (state2); 290 rides existing REAL slices.

## 9. Host `mem_alloc`/`new` supply gap — era call-site census + supply spec (PM-HG3-OPENQ deliverable)

**Era chain, fully mapped (every link opened this pass at `6b38b53837`):**
two regimes, both terminating in the era OS heap —
- `mem_alloc` / `operator new[]`: decls `extern "C" mem_alloc` + inline
  `operator new[] → mem_alloc` (`include/pso/system/memory.h:7/:12`); defs
  `mem_alloc(bytes) = xmalloc(bytes)` and NULL-guarded `mem_free = xfree`
  (`src/pso/boss/darkfalz/TOBoss4Rock.cpp:13/:8-11` — note: the era binds these
  in a BOSS TU); symbols `mem_alloc = .text:0x80147AA8; size:0x20` (:8739),
  `mem_free = .text:0x80147A80` (:8738).
- `xmalloc = global_allocator->allocate` (`memory.cpp:34-36`); the table is
  installed by `init_system_heap_and_global_allocator` = `OSCreateHeap(start,
  start+size)` + `global_allocator = &sys_allocator_func_table`
  (`memory.cpp:26-29`, table :12); `sys_alloc = OSAllocFromHeap(sys_heap_handle,
  size)` (`memory.cpp:52-54`); symbols `xmalloc__FUl = .text:0x803DE838`
  (:26763), `sys_alloc__FUl = .text:0x803DE8BC` (:26766),
  `sys_allocator_func_table = .rodata:0x8047E428` (:40403).
- scalar `::operator new / ::operator delete = xmalloc / xfree`
  (`src/pso/quest/TQuestListVM_8007EAF8.cpp:38/:34-36` — bound in a QUEST-VM TU);
  symbols `__nw__FUl = .text:0x8007EB94` (:3293), `__dl__FPv = .text:0x8007EB74`
  (:3292) — same 0x8007Exxx home block as the defining file name.
- `obj_heap` regime: `TObject::operator new/delete → obj_heap->heap_alloc/
  heap_free` (`TObject.cpp:221-227`); THeap node allocator (`THeap.cpp:48-74`,
  `heap_alloc__5THeapFUl = .text:0x80141140` :8516; coalescing free :10-35,
  `heap_free__5THeapFPv = .text:0x8014106C` :8514); spawn law
  `TMainTask::init_main_task`: `obj_heap = new THeap(0x7a000, 16)`,
  `alt_heap = new THeap(0x17000, 16)` (`TObject.cpp:249-251`;
  `init_main_task__9TMainTaskFv = .text:0x8022A174` :16143) — and the THeap pool
  itself is `xmalloc(size)` (`THeap.cpp:80-84`), object via
  `THeap::operator new → xmalloc` (:106-107, dtor/del :76-78/:102-104).
  **Every chain bottoms in xmalloc.**

**Census — mints reached by ONE HG3-284 window build** (trial: rows = 0x1E from
`create_message_log_window` `TWindowMessageLog.cpp:268`, cols = 1 from
`message_window_layout_entries` `TWindowMessage.cpp:260-263`):

| call site | mints | chain | regime | payload | ×n | symbols |
|---|---|---|---|---|---|---|
| `TWindowMessageLog.cpp:269` | `new TWindowMessageLog` | TObject::new → heap_alloc | obj_heap | 0x98 | 1 | :17813 (§1) |
| `TWindowMessage.cpp:340` | `lines[30]` | mem_alloc → xmalloc | sys heap | 0xF0 | 1 | :8739 |
| `WindowLayoutEntries.cpp:100` | `items[30]` ptrs | mem_alloc → xmalloc | sys heap | 0x78 | 1 | :17312 |
| `WindowLayoutEntries.cpp:126` | WindowTextEntry | `::operator new(0x2C)` → xmalloc | sys heap | 0x2C | **30** (0x528) | :3293/:17384 |
| `TWindowMessageLog.cpp:311` | WindowScrollBar | `::operator new` → xmalloc | sys heap | 0xC | 1 | :3293/:17913 |

Totals: obj_heap consumption `0xA0` node bytes
(`(sizeof(heap_node)-1)+align+0x98`, rounded — `THeap.cpp:55-57`); sys-heap
payload `0x69C` across **33 allocations** = `0xD40` of OSAlloc cells under the
port's 32B-header + round-32B rule (`osalloc_era.c:5-19`: `0x120 + 0xA0 +
30×0x60 + 0x40`). **Append-path mints: ZERO** for this leg (flags=1 store path,
§1 sizing bullet). 287's rider adds two obj_heap nodes (0x24/0x28 payloads →
`0x30` each by the same law). Per-process once (not per-window): THeap spawn
cells `0x7a020` + `0x40` (obj heap 0x7a000, `THeap.cpp:80-84`) and `0x17020` +
`0x40` (alt heap, `TObject.cpp:251`).

**Which existing host seam serves it:** the OSAlloc regime is ALREADY inside
`hg3_trial_test` — `osinit.c:25-43` runs the era-shaped boot (OSInitAlloc @
arena+0x400000, `OSCreateHeap(+0x518000)` — span `0x518000` ≫ all census
demands) on the `osalloc_era.c` 1:1 port (`bringup.mk:558` links it), and the
port's cell law is era-golden-verified H1-H7 (`ladder_test.cpp:127-175`, xmalloc
addr 0x803DE838 quoted at :31 — == symbols row). The era-verbatim compile
grammar for `memory.cpp` is likewise already committed (`bringup.mk:18` + rule
:117; linked by `ladder_test` :170). **Nothing has to be invented** — the gap is
four mechanical links/defs, spec'd next; landing belongs to the build seat (this
sheet is zero-build).

**Exact supply spec (S1-S4, no code here):**
- **S1** add `$(OUT)/memory.o` to the `hg3_trial_test` rule (`bringup.mk:558-564`)
  — supplies xmalloc/xfree/sys_alloc/free_to_sys_heap/
  init_system_heap_and_global_allocator/global_allocator verbatim from era.
- **S2** one host seam TU with the FOUR era-shape thin defs re-expressed
  verbatim, because the era binds them in un-compilable foreign TUs:
  `extern "C" mem_alloc/mem_free` bodies per `TOBoss4Rock.cpp:8-13` and scalar
  `::operator new/::operator delete` bodies per
  `TQuestListVM_8007EAF8.cpp:34-38` (`new[]` comes free via `memory.h:12` once
  mem_alloc exists). Roster grammar classifies these as **(c)** — "crosses an
  allocator seam" (`docs/p2-bringup5-roster-1.md:11-13`).
- **S3** the THeap twin: compile era `THeap.cpp` verbatim under the S1 grammar
  (its externs are xmalloc/xfree/memset only — same dependency class as
  memory.cpp) and host the `obj_heap/alt_heap` defs (`THeap.cpp:7-8`), spawned
  per the `init_main_task` law (`TObject.cpp:249-251`) into xmalloc-backed pools
  — era truth: the pools are NOT fixed-address, so the W-POOL anchor
  (crt0.c:42-43, 0x4000) is only the tag-space SHAPE window
  (`hg1_windows.h:16-17` "obj_heap regime SHAPE") and cannot itself hold the
  era-sized 0x7a000 heap; do not conflate. `ladder7_seam.cpp:32` already
  zero-defs `THeap *game_heap` era-style.
- **S4** seat boot order: call `init_system_heap_and_global_allocator` over the
  chosen sys-heap carve (era `SystemBootInit.cpp:275` call-site; committed
  precedent `ladder3_test.cpp:228`) BEFORE minting, so every handle the 284
  stamp mints lives in an era pool and enters the W-POOL/
  `pso_handle_window_bind` regime (`hg1_windows.h:70-71`) legally.

Answer to pass-1's either/or: **a new era-shape binding (S2) sitting on the
EXISTING OSAlloc port + era memory.cpp link (S1/S4), plus the verbatim THeap
(S3) for the TObject-side chain** — promoting ladder6's L6_POOL statics would
NOT match era (era obj_heap is xmalloc-sourced, dynamically spawned).

## Method / honesty

Every era file:line and symbols.txt row above was opened THIS turn from the
submodule at `6b38b53837` (grep/awk with line numbers, batched); every host row
is verbatim from the committed tree `main`@`5f319d2`. Zero builds, zero repo
writes outside this file; no disc path printed (font asset named by path-class
only); submodule never checked out or modified; waiver header untouched; never
pushed; board untouched. [O] entries are questions, not claims.

PASS-2 addendum (PM-HG3-OPENQ): the pass-2 cites (headers `memory.h`,
`TWindowAddition.h`, `TWindowBase.h`, `TWindowMessage.h`, `TWindowMessageLog.h`,
`WindowScrollBar.h`, `WindowTextEntry.h`, `TAdSelectCurGC.h`, `TAdBackGC.h`,
`TAdBackTxtGC.h`, `WindowLayoutRecord.h`, `TObject.h`; sources `memory.cpp`,
`THeap.cpp`, `TObject.cpp`, `TWindowBase.cpp`, `TWindowAddition.cpp`,
`WindowLayoutEntries.cpp`, `WindowTextEntry.cpp`, `TWindowSubStatusDisp.cpp`,
`TOBoss4Rock.cpp`, `TQuestListVM_8007EAF8.cpp`, `TAdADXlogo.cpp`,
`TAdBackGC.cpp`, `TAdBackTxtGC.cpp`, `ControllerInput.cpp` pump body,
`TWindowCtrlMain.cpp`, `TAdSelectCurGC.cpp`, `TAdScrollWinGC.cpp`
pump-absence read; host `osalloc_era.c`, `osinit.c`, `bringup.mk`,
`host/input/input_state.cpp`, `gen_input_pump.py`, `input_slices.sha256`,
`ladder3_test.cpp`, `ladder_test.cpp`, `font_test.cpp`) were ALL opened this
pass at the same pin / current tip — no memory cites; the submodule was read
in place (clean at `6b38b538372ce6d9bba71d318709940398ae89d3` verified
same-turn, no checkout), host greps target the committed tree only (the 5
dirty/untracked lanes seen in `git status` were NOT read as authority and NOT
touched); arithmetic in §9 computed this turn (payloads 0x98/0xF0/0x78/30×0x2C/
0xC; cells 0x120+0xA0+30×0x60+0x40 = 0xD40, 33 allocs). Pass-1 [O] rows are now
**[O→RESOLVED]** with their closure cites inline; the §6 correction of the
R7SEAMS list-insert characterization is evidence, not taste. Claims==stat:
this docs file only.

---

## 10. PM-SPEC-MICROS addendum (2026-11-28, card `PM-SPEC-MICROS`) — §2 285 carrier offsets two-source-CONFIRMED

Appended, append-only: no existing line of this sheet was reflowed or
reworded above; §2 line numbers cited by the build seat are unchanged. This
section closes the §2 "DERIVED (canary-flagged)" label on `target_scroll_y =
0x84` / `pending_scroll = 0x94` with two independent sources freshly opened
this turn at pin `6b38b538372ce6d9bba71d318709940398ae89d3` (submodule
READ-ONLY, clean detached, no checkout; all reads `git show`/`git grep`).
VERDICT: **CONFIRMED — no correction; the 285 seat leg is NOT blocked.**

**Source 1 — layout walk under the direct size/offset asserts (single chain,
4-byte members only, no padding possible):** `TWindowAddition : TWindowBase`
size 0x70 with `content_scale@0x60`/`scroll_offset@0x68` DIRECT asserts
(TWindowAddition.h:22-24) → `TWindowMessage : public TWindowAddition`
members in declaration order TWindowMessage.h:28-35: `oldest_line` 0x70,
`reveal_line` 0x74, `line_display_ticks` 0x78, `lines` 0x7C, `next_line_y`
0x80, **`target_scroll_y` 0x84**, `next_line` 0x88, `line_count` 0x8C, size
assert 0x90 (:42) → `TWindowMessageLog : TWindowMessage` members
`scroll_bar` 0x90, **`pending_scroll` 0x94** (TWindowMessageLog.h:20-21),
size assert 0x98 (:33). Every member s32/f32/ptr (4 B) ⇒ the walk is forced,
not assumed.

**Source 2 — scroll-math call-sites on `TWindowMessageLog*`-based objects,
co-touching the DIRECT-asserted base field `scroll_offset[1]`@0x68 with the
two derived fields in the same statements (this is what anchors the derived
offsets to the SAME frame the asserts pin):**
`update_scroll_animation` — `pending = this->pending_scroll;` then
`this->target_scroll_y = this->target_scroll_y + pending;` and
`this->scroll_offset[1] = this->scroll_offset[1] + this->pending_scroll;`
`this->pending_scroll *= 0.0f;` (TWindowMessageLog.cpp:110-114);
`clamp_scroll_offset` — `this->target_scroll_y = (f32) this->scroll_offset[1]`
on clamp (:69, with `scroll_bar->clamp_offset(scroll_offset, …)` :68 = the
0x68 field's address escaping); `update_fade_offset` — both fields written off
`frame_size[1]` (:100-101); `reset_scroll` — all three zeroed (:125-127);
`advance_scroll`/`add_pending_scroll` — `pending_scroll += v` (:130/:133);
ctor ordering — `scroll_bar = new WindowScrollBar(…)` :311 then
`this->pending_scroll = 0.0f` :313 (adjacency 0x90/0x94 written back-to-back);
base-class writers on the same object: `scroll_up_line` writes
`this->target_scroll_y`, `this->scroll_offset[1]`, `next_line_y` one delta
(TWindowMessage.cpp:37-39), `update_scroll` eases `scroll_offset[1]` toward
`target_scroll_y` (:136-146), `append_line` stamps `self->target_scroll_y`
against `next_line_y`/`scroll_offset[1]`/`frame_size[1]` (:248-253), ctor
zero :338; cross-TU consumers: `TWindowMessagePage::is_message_window_ready`
compares `scroll_offset[1] != target_scroll_y` (text_802693B4.cpp:14) and
`complete_reveal` assigns `scroll_offset[1] = target_scroll_y` (:31 —
TWindowMessagePage rides the same TWindowMessage prefix); input riders stamp
`pending_scroll` only through the method legs (TAdScrollWinGC.cpp:97
`add_pending_scroll`, TWindowSubLog.cpp:44 `add_pending_scroll(-6.0f)`).
No call-site anywhere contradicts 0x84/0x94 (pin census `git grep
target_scroll_y|pending_scroll` @ pin = **26 lines**, wc -l counted this
turn, all rows opened this turn;
zero-hits control on the same grep family: every hit shown above).

Carriers re-verified this turn: `GvrTextureDesc`/scroll symbols unchanged
from §2's table; `scroll_offset[2] = 0x68` remains DIRECT (TWindowAddition.h:
24). The §2 canary-flag remains correct in form (offsets still ship no `.s`
at pin), but the pair is now two-sourced; the build seat may code 0x84/0x94
as CONFIRMED. Claims==stat: this appended section only (no existing line
modified).
