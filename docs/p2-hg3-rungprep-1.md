# P2-HG3-RUNGPREP — pre-pinned landing maps for HG3-286 / 287 / 288 / 289

Lane PM-HG3-RUNGPREP, 2026-11-28 (card `PM-HG3-RUNGPREP`). ZERO-BUILD sheet:
no `host/**` or `build/**` writes, waiver pin never touched, submodule
READ-ONLY (`git show`/`git grep` at pin, no checkout), board untouched, never
pushed. HG3-285 rides the live seat queue after F7 and is NOT mapped here
except as a gating edge; this sheet pre-pins 286+.

Intake (same-turn): pso-metal `main` @ `9599b35a51498fd481f6377205e293431d481480`
(284 final `5d3aa89` + F7SPEC `9599b35` on top of the 284 chain `91191f2`);
submodule `external/pso-decomp` @ `6b38b538372ce6d9bba71d318709940398ae89d3`,
`git submodule status` prefix-clean (final-verified before this commit).
Working tree carries FONT-D's uncommitted seat dirt under `host/bringup/` —
**every host row below is quoted from `git show HEAD:<path>` (committed tip),
never from the dirt tree.** Every era `file:line` below was opened THIS turn
via `git show <pin>:<path>` — no memory cites; symbols rows are
`config/GPOE8P/psov3/symbols.txt` line numbers.

Legend: **[C]** = CONFIRMED (both sources opened this turn, cites inline) ·
**[O]** = OPEN for the build seat. Host line numbers are AT TIP `9599b35` and
replace the prep-sheet's `757ffda`-era numbers (§0 drift table).

Path correction vs prep shorthand (discovered this turn): the era `TObject`
pair lives at `include/pso/system/task/TObject.h` /
`src/pso/system/task/TObject.cpp` (prep §6 cited `TObject.h:29` without the
`task/` segment; content matches — rows re-opened at the full path).

## 0. Prep-cite → tip drift table

| prep §-cite | prep line (tip `757ffda`) | same row at tip `9599b35` |
|---|---|---|
| prelude `TAdScrollWinGC` carrier | :74-76 | :75-77 (284 grew `m_window` at :77; the counted-shell comment is gone — flipped) |
| prelude `TAdAgreementBaseGC` carrier | :77-79 | :79-81 (unchanged text, shifted +2) |
| prelude `TWindowCtrlMain` carrier | :100-102 | :102-104 (284 flipped; row twins counted) |
| prelude `extern int g9_queued_destroy_calls…` | :159 | :161 |
| seam `TWindowCtrlMain::TWindowCtrlMain` | :137 | :137 (flipped to stamp form, text changed) |
| seam `TObject::queue_destruction` | :140 | :140 (UNCHANGED — still the counted def; HG3-289's row) |
| seam `TAdScrollWinGC::TAdScrollWinGC` | :142 | :142 (flipped to stamp form, text changed) |
| test HG3.279c scroll-shell expectation | :212-213 | :221 (updated by 284: "the ctor now STAMPS the live window surface") |
| test HG3.280a/b store fires | :236-245 | :288-297 |
| test HG3.278a queue-destruction expectation | :259-261 | :313 |
| ladder7_seam ctrl/kbd seams | :135/:137 | :135-137 (unchanged; step-3 pump flip already committed inside :135-136) |

---

## 1. HG3-286 — analog scroll input law (`TAdScrollWinGC::run_task`)

**Era anchor @pin [C]:** `src/pso/ui/frontend/TAdScrollWinGC.cpp:75-103`
(re-opened this turn, whole body): state1 close-timer :80-84
`if (++m_close_timer > 4.5f) { queue_destruction(); return; }` · alpha ramp :87-88
`m_alpha += 0xC;` clamp `0xFF` · marker rect :89-92 · **`d =
controller_physical_port_bank.controllers[0].cstick_y;` :93** · :94-99
`d<0` → `d += 0x19` then `if (m_window != NULL) m_window->add_pending_scroll(0.3f * d);` ·
:100-102 `if (d > 0 && m_window != NULL) m_window->advance_scroll(0.3f * (d - 0x19));` ·
`d==0` falls through both (dead). Symbols `run_task__14TAdScrollWinGCFv =
.text:0x80327544; size:0x154` (symbols.txt:22585). Carrier members:
`u32 m_alpha` / `TWindowMessageLog *m_window` / `s32 m_state` / `s32
m_close_timer` — `include/pso/ui/frontend/TAdScrollWinGC.h:27/:28/:31/:32`,
LAYOUT_ASSERT size `0x54` :36 [C].

**Counted host rows it flips (verbatim at tip [C]):**
- `host/bringup/ladder7_seam.cpp:135-137`:
  `void controller_stuff(void) { l7_note(LC7_CTRL_STUFF); g_ctrl_calls++;`
  `    if (pso_input_pump_live) pso_input_pump_frame(); }`
  `void update_keyboard_input_frame(void) { l7_note(LC7_KBD_FRAME); g_kbd_calls++; }`
  — these stay counters but become REACHED: 286 is the first flipper of
  `pso_input_pump_live` (`host/input/include/pso_input.h:52` verbatim
  `extern int pso_input_pump_live;           /* step-3 seam-wrapper gate, DEFAULT 0 (byte-green)     */`;
  the seat's own comment `ladder7_seam.cpp:126` says "only HG3-286+ probes flip it").
- `host/bringup/include/ladder9_trial_prelude.h:75-77` carrier — the
  `TAdScrollWinGC` struct grows `m_state` / `m_alpha` / `m_close_timer`
  (today only `m_window` :77 exists; the stamp holds them as locals,
  `hg3_heap_supply.cpp:201` verbatim
  `    int m_alpha = 0, m_state = 0, m_close_timer = 0; (void)m_alpha; (void)m_state; (void)m_close_timer;  /* :34/:38/:39 zero stores; :36 m_mode = mode / :37 pad_48 = 0 ride the block */`)
  and declares the `run_task` twin. Confirmed this turn: `run_task` has ZERO
  hits in the prelude at tip (`git show HEAD:...prelude.h | grep -n run_task`
  empty) — the leg introduces the slice, L7-1 grammar (members = exactly what
  the sliced body touches).
- The two scroll-effect calls land on the 285-law twins:
  `host/bringup/hg3_heap_supply.cpp:246` verbatim
  `    g9_stamp_trio[1]++;                                              /* :55 update_scroll_position — 285-law twin COUNTED, not faked */`
  — 286 asserts THROUGH the real `add_pending_scroll`/`advance_scroll` writes
  (285's slice), not a counted twin (twins-never-faked law, `hg3_trial_seam.cpp:142` comment).

**Canary to trip (card assignment: raw-vs-bank R-E asymmetry) [C]:** the bank law
is era-verbatim and ALREADY LINKED seat-side:
`src/pso/system/ControllerInput.cpp:302` `pad = controller_physical_port_bank.controllers;`
· :308 `if (state->source_status[i] == 1)` · :322-323 `cstick_y = -slot->substickY; pad->cstick_y = cstick_y;`
(ERA sign flip — the injector stores raw and defers, `host/input/input_state.cpp:121-122`) ·
deadzone measured on the FLIPPED value: :336-338
`if ((-31.0f) < cstick_y && cstick_y <= 31.0f) { cstick_y = 0.0f; pad->cstick_y = 0; }`.
Consequence (arithmetic this turn): `pso_input_pad_axes(0,0,0,cx,cy)`
(`pso_input.h:81` verbatim `void  pso_input_pad_axes(s32 port0_3, s16 sx, s16 sy, s16 cx, s16 cy); /* raw PADStatus units */`)
+ one pump lands `controllers[0].cstick_y = -cy` **unless `cy ∈ [-31, +30]` raw
→ 0** — asymmetric in raw units: raw `+31` survives as `-31`, raw `-31` lands `0`.
Trip conditions: (i) a planted assertion `cstick_y == +cy` (raw sign, no era flip);
(ii) a planted SYMMETRIC deadzone expectation (`|cy| ≤ 31 → 0`). Golden legs drive
`pso_input_pad_axes(0,0,0,d,d)` at `d=+31` and `d=-32` per BRINGUP7 §HOLD and
assert the sign-split THROUGH the pump; direct bank pokes are CLOSED as a posture
(prepend §3 — the same era slice runs seat-side, a poke tests nothing).

**Supply prereqs [C]:** 284 DONE (live `m_window` :77 satisfies the :96/:100
guards); input seat LIVE (BRINGUP7 step-3 `08b0c15`); W-POOL row is shape-anchor
only (`host/bringup/crt0.c:42-43` verbatim
`    { PSO_W_POOL,  0x80034000u, 0x80038000u, 0x00034000u,`
`      "runtime object/state pools (THeap obj_heap regime; ladder6 L6_POOL)" },`).
**GATE: 286 waits on 285's carrier** — the sign-split visibility is float writes
into `pending_scroll @0x94` (one-liners `TWindowMessageLog.cpp:130/:133`, prep §2)
on the live handle; offsets two-source-CONFIRMED (prep §10). Disc supply: none.

**1-build-event estimate: 1.** All supply landed; the flip is one slice
(~30 lines), one carrier growth, one flag arm, two pump-driven legs + one
planted-sign canary. If batched with 285 (same carrier visit,
`hg3_heap_supply.cpp:208` zero-block → real floats), 285+286 = 2 events
(284's one-red-fix-cycle precedent priced into the second).

---

## 2. HG3-287 — agreement state machine (`TAdAgreementBaseGC::update_state`)

**Era anchor @pin [C]:** `src/pso/ui/frontend/TAdAgreementBaseGC.cpp:56-106`
(re-opened whole): state0 `callback_window = create_agreement_callback(); state = 1`
:61-62 · state1 :64-80 — cursor branch :65-75 + **B-law :76 verbatim**
`        } else if ((test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], 2) != 0) || (test_controller_flag_4c_color(&controller_input_state.keyboard, 2) != 0)) {`
(state 2, `next_state = 5`) · state2 :81-92 — `callback_window->close()` + NULL :82-85,
`on_closing()` :86, 4.5 latch :87-91 `if ((f32) count > 4.5f) { state = next_state; }` ·
state3/4/5 fires :93-101 · `prev_state != state → frames = 0` :103-105.
Symbols `update_state__18TAdAgreementBaseGCFv = .text:0x80329830; size:0x1EC`
(:22718). Ctor law :115-130 (re-opened): `new TAdBackGC(this)` :123,
`new TAdBackTxtGC(this)` :124, `cursor = new TAdSelectCurGC(tl_clipout, …)` :125,
2× `append_entry` :126-127, `set_wait_directions_released()` :128,
**`cursor->set_selection_index(1)` :129 = DEFAULT DECLINE**. Carrier fields with
offset comments `include/pso/ui/frontend/TAdAgreementBaseGC.h:19-24`
(`state` 0x1C, `prev_state` 0x20, `next_state` 0x24, `frames` 0x28,
`callback_window` 0x2C, `cursor` 0x30), size assert 0x38 :29 [C].
Riders [C]: `TAdBackGC::TAdBackGC` `src/pso/ui/frontend/TAdBackGC.cpp:76-80`
(m_name/m_depth -400.0f/render_direct=1 — pure stores, symbols :19020 `0x8029A8C0`);
`TAdBackTxtGC::TAdBackTxtGC` `src/pso/ui/frontend/TAdBackTxtGC.cpp:65-70`
(m_name/frame=-1/m_depth 0.0025641026f/render_direct=1, symbols :19059 `0x8029BBF0`);
`set_selection_index` symbols :21636 `0x80300098; size:0x8`; trial overrides
`src/pso/ui/frontend/TAdTrialAgreementGC.cpp:39-41` re-quoted this turn (on_decline
:39 / on_agree :40 / on_closing :41, symbols :23070-23072); wrapper
`TAdTrialAgreementGC.cpp:76-78` verbatim `void TAdTrialAgreementGC::run_task() {
update_state(); }`; button primitives symbols :11526 `test_pressed_buttons_packed
0x801A6DA0` / :11525 `test_controller_flag_4c_color 0x801A6D60`.

**Counted host rows it flips (verbatim at tip [C]):**
- `host/bringup/include/ladder9_trial_prelude.h:54`:
  `void reset_controller_input_state(void);                    /* system/ControllerInput.h:18 */`
  (decl; def flips too — `host/bringup/hg3_trial_seam.cpp:119`
  `void reset_controller_input_state(void) { g9_init_leg_calls[2]++; g9_note("i:reset-ctrl"); }`;
  the verbatim era sampler is already exported: `host/input/include/pso_input.h:66`
  `void  pso_era_reset_controller_input_state(void);` [C]).
- `host/bringup/hg3_trial_seam.cpp:141`:
  `TAdAgreementBaseGC::TAdAgreementBaseGC(TObject *parent) { (void)parent; g9_note("x:agree-base-ctor"); }`
  → grows into the era ctor store law :115-130 (the two (a)-grade back slices +
  the cursor mint + the :129 default-decline store).
- `host/bringup/include/ladder9_trial_prelude.h:79-81` carrier:
  `struct TAdAgreementBaseGC : TObject {            /* era header :9 (base state machine = next rung; only the ctor init-list rides here) */`
  `    TAdAgreementBaseGC(TObject *parent);`
  `};`
  → grows `state/prev_state/next_state/frames/callback_window/cursor` (0x1C-0x30,
  header cites above) + `update_state()`/`run_task()` decls (grep this turn:
  zero hits for `update_state|cursor|state` members in the prelude at tip).
- Test expectations that become INPUT-DRIVEN (flip list, not deletions):
  `host/bringup/hg3_trial_test.cpp:289-297` — the HG3-280 store fires, verbatim
  opener :289 `    multi_chg_game_mode_state = 0x17; chg_game_mode_state_synced = 29; game_mode_scene_change_state = 0;  /* the arrival state (trial screen live) */`
  then `trial->on_agree();` :290 / `trial->on_decline();` :295 — 287 replaces the
  direct calls with pump-driven state transitions through `run_task → update_state`.

**Canary to trip (card assignment: counted-vs-sliced TAdBack pair) [C]:** prep §4
closed the riders to **(a)-grade verbatim slices** (both ctors re-opened this turn
— pure field stores, zero inner allocation). The canary plants the COUNTED shell
for `TAdBackGC`/`TAdBackTxtGC` and must FAIL the census gate: the era :123-124
pair mints two obj_heap nodes (payloads 0x24/0x28 → `0x30` node bytes each by the
§9 rounding law `THeap.cpp:55-57`), so with the shell planted the §9-census
counter (HG3.284d grammar, `hg3_trial_test.cpp:237`) sees 8+1 obj_heap nodes
instead of 10, and the store witnesses `m_depth == -400.0f` (:78) / `frame == -1`
(:67 TAdBackTxtGC.cpp) never appear.

**Supply prereqs [C]:** 284 heap supply S1-S4 DONE (the pair rides
`TObject::operator new → obj_heap->heap_alloc`,
`src/pso/system/task/TObject.cpp:221-223` verbatim this turn); R-E two-source law
— the state machine reads BOTH `controller_physical_port_bank` (:76 first half)
and `controller_input_state.keyboard` (:76 second half): canaries must drive both
or pin which source (`pso_input_pad_press` `pso_input.h:80` / `pso_input_key_report`
:83). Pump flip is 286's; **287 consumes it but does NOT gate on 285** (no scroll
float touched). The cursor mint :125 needs `TAdSelectCurGC` — 287 may shell-mint it
counted (class-(b) grammar) with the 288 slice landing the bodies; [O] seat's call
whether 287 carries the cursor ctor `TAdSelectCurGC::TAdSelectCurGC` (not opened at
pin this turn — prep never claimed its body). Disc supply: none.

**1-build-event estimate: 2** (ctor census + machine slice + two-source legs in
one candidate; one fix cycle priced per the 284 precedent; green run.sh in the
same event costs nothing extra — the seat owns it).

---

## 3. HG3-288 — cursor nav slice (`TAdSelectCurGC::run_task`)

**Era anchor @pin [C]:** `src/pso/ui/frontend/TAdSelectCurGC.cpp:124-191` —
gate lines re-opened this turn: :127 `update_texture_rectangles(frame++);`
(FIRES PRE-GATE EVERY FRAME) · :128 `if (navigation_locked == 0 && confirmation == 0 && (s32)entry_count != 0)` ·
:131 `if (test_previous_buttons_remapped(&controller_input_state.controllers[0], 0x10) == 0 &&`
(directions-released gate :129-138; up/down :140-149 with keyboard mirror :141/:146
in the same shape, `play_sound_effect(0x54100,…)` :142/:147; wrap :151-156;
**confirm mask-4 reads the BANK** :158 `test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], 4)`
OR keyboard :159, `confirmation = 1` :161; alpha decay −25 clamp :164-170;
pending_command table :171-190 — the :140-190 window is prep §5 pass-2 verbatim,
re-verified at :128/:131 this turn). Symbols `run_task__14TAdSelectCurGCFv =
.text:0x802AED98; size:0x2F0` (:19711).
`update_texture_rectangles` `:40-74` re-opened whole this turn — loop :42,
**`switch (confirmation_result())` :43 with exactly `case 0:` :44-57 and
`case 1:` :58-71 and NO `default:` arm (switch closes :72)** — baked UV
constants into `quads[i]`, `(quads+16)[i]`, `(quads+32)[i]`; zero allocator,
zero disc, `frame` arg unused in body. Symbols
`update_texture_rectangles__14TAdSelectCurGCFl = .text:0x802AEAA4; size:0x104`
(:19708). Carrier asserts `include/pso/ui/frontend/TAdSelectCurGC.h` (opened this
turn): `quads[48]` :43 with `offsetof(quads)==0xBC` :57, `sizeof(SelectCursorQuad)==0x20`
:56, size 0x708 :50, `confirmation==0xAC` :59. Primitives: symbols :11528
`test_previous_buttons_remapped 0x801A6E20`, :11530
`test_buttons_press_or_repeat_color 0x801A6EA0` (+ :11532 repeat, :11534
`input_press_or_repeat` per prep §5 pass-2 opens).

**Counted host rows it flips (verbatim at tip [C]):** per prep §5 the seam has
NO cursor counter — RE-CONFIRMED this turn at tip: `git grep -n
"play_sound_effect" HEAD -- host/` returns ZERO and the prelude grep for
`cursor|TAdSelectCur|run_task` returns ZERO. So the flip rows are:
- `host/bringup/include/ladder9_trial_prelude.h:79-81` (the same carrier block
  287 grows — `cursor` member must exist before 288 slices; shared flip, see §2)
  PLUS a new `TAdSelectCurGC` carrier struct (L7-1 grammar; members exactly the
  sliced bodies touch: `entry_count`/`confirmation`/`navigation_locked`/
  `wait_directions_released`/`selected_index`/`quads` — header cites above) and
  the counted externs it names: `play_sound_effect` ×3 sites (:142/:147/:160) —
  roster grades govern; NEW decl + counted def, nothing existing to flip.
- The slice introduces `update_texture_rectangles` + `run_task` as verbatim
  bodies; `confirmation_result()/selection_index()` accessors (symbols
  `0x801334D4`/`0x801334DC`, :7999-8000 per prep §5 pass-2) land as REAL
  one-liners or the machine can't read its own state.

**Canary to trip (card assignment: no-default posture) [C]:** the switch at :43
has NO default arm (verified whole :40-74 this turn) ⇒ for
`confirmation_result() ∉ {0,1}` the leg asserts **zero quad-table writes**: seed
`quads[]` with a sentinel, plant `confirmation = 2` (or -1), run one `run_task`
tick, and the pre/post memcmp of `quads[48]` MUST be equal — the canary is a
planted `default:` arm writing the case-0 table, which flips the equality and
dies LOUD. This is the posture proof the sheet claims: absence of the default
arm is asserted as behavior, not comment.

**Supply prereqs [C]:** no mint beyond the 284 heap supply (cursor rides
`obj_heap` via the :125 parent `tl_clipout` — the winctrl root the 284i stamp
minted, `hg3_trial_test.cpp:251` HG3.284i row). Input law asymmetry pin: nav
reads `controller_input_state.controllers[0]` (:131 re-opened this turn) while
confirm reads the **BANK** (:158, prep §5 RE-VERIFIED) — a bank-only injection
drives 287's B-read and 288's confirm but SILENTLY MISSES up/down; both-source
arms (`pso_input_pad_press` :80 / `pso_input_key_report` :83, `pso_input.h`).
**Gates on: nothing beyond the seat + 287's carrier growth** (independent of
285 floats; independent of 284's window chain after the carrier).

**1-build-event estimate: 1** — but ONLY batched with 287 (shared carrier flip at
prelude :79-81; landing it standalone re-pays the prelude/seam edit + full-run
gate = 2 events there). 287+288 as ONE seat visit: **3 events total**.

---

## 4. HG3-289 — close → 4.5-tick self-destruct ordering

**Era anchor @pin [C] (all re-opened this turn):**
- TWO independent 4.5 timers: scroll-window state1
  `TAdScrollWinGC.cpp:80-84` (`++m_close_timer > 4.5f → queue_destruction(); return`)
  vs agreement state2 latch `TAdAgreementBaseGC.cpp:87-91` (`(f32)++frames > 4.5f
  → state = next_state`) — same constant, different objects, different clocks.
- Close path: `TAdTrialAgreementGC.cpp:41` `on_closing` →
  `scroll_window->close_window(); scroll_window = NULL;`;
  `TAdScrollWinGC.cpp:105` verbatim
  `void TAdScrollWinGC::close_window() { if (m_window != NULL) { m_window->close(); m_window = NULL; } }`;
  `:107-110 close() { close_window(); m_state = 1; }`; symbols :22584
  `close_window 0x80327504` / :22583 `close 0x803274D0`; `m_window->close()` binds
  `close__11TWindowBaseFv = .text:0x80244A14` (symbols :16757, prep §4).
- Teardown queueing: `~TAdAgreementBaseGC` `TAdAgreementBaseGC.cpp:109-112` verbatim
  (`callback_window` queue+NULL :110, `cursor` queue+NULL :111; symbols :22719
  `__dt__18TAdAgreementBaseGCFv = .text:0x80329A1C; size:0x8C`);
  `~TAdScrollWinGC` `TAdScrollWinGC.cpp:67-73` verbatim this turn (m_window
  queue+NULL :69-70 + `clear_chat_log()` :72, symbols :22586, `clear_chat_log`
  :17789).
- **Flag-store law (the §6 correction):** `queue_destruction` is
  `m_flags |= QUEUE_DESTRUCTION` —
  `include/pso/system/task/TObject.h:124` verbatim
  `    void queue_destruction()          { m_flags |= QUEUE_DESTRUCTION; }`
  with `QUEUE_DESTRUCTION = 0x0001` :29; symbols :733
  `queue_destruction__7TObjectFv = .text:0x80019A50; size:0x10`; out-of-line twin
  `TAdADXlogo.cpp:69` (prep §6). Consumption is the sweep
  `src/pso/system/task/TObject.cpp:116-140` re-opened this turn — :122-123
  `if (node->m_flags & QUEUE_DESTRUCTION && (node->m_flags &= ~QUEUE_DESTRUCTION, !(node->m_flags & DISALLOW_DESTRUCTION))) { delete node; }`
  (symbols :16160 `run_tasks 0x8022A8DC; size:0xF8`);
  free legs `TObject::operator delete → obj_heap->heap_free`
  `TObject.cpp:225-227` verbatim (`heap_free__5THeapFPv` symbols :8514).
  [O→observation, this turn] the sweep consumes the QUEUE bit on the
  `DISALLOW_UPDATE` branch (:121-122) — the build seat must mirror the branch
  shape it asserts on; the 284l gate (`hg3_heap_supply.cpp:263`
  `int p9_teardown_flag_store_law(TObject *o, int impl) {`) encodes what 284
  accepted, reuse it, don't re-fight the era decomp.

**Counted host rows it flips (verbatim at tip [C]):**
- THE row: `host/bringup/hg3_trial_seam.cpp:140`:
  `void TObject::queue_destruction() { g9_queued_destroy_calls++; g9_note("x:queue-destroy"); }`
  → store+counter: set `m_flags |= 0x0001` observably (carrier grows the flag
  member — `TObject` host carrier currently keeps `m_flags` per the 284 chain;
  the seat asserts the bit visibly, prep §6 "the carrier grows `m_flags`").
- `host/bringup/include/ladder9_trial_prelude.h:161`:
  `extern int g9_queued_destroy_calls, g9_runsls_calls, g9_noop_calls;`
  (counter stays; witness ORDER rides `g9_note` tags).
- `host/bringup/ladder3_test.cpp:157`:
  `void TObject::queue_destruction() { g_queue_destruction_calls++; }`
  — **stays counted** (ladder3 scope); cited because it is the OTHER
  queue_destruction counter and a rename/collision trap for the seat
  (per the brief's "counter only" claim for this row).
- Test expectation `host/bringup/hg3_trial_test.cpp:313` (HG3.278a):
  `          "HG3.278a/S12 change-state 1: REAL wrapper destroys the live instance (queue_destruction counted deferral — allocator walk is the pool lane's) and lands on state 2");`
  — 289 upgrades the deferral wording to the ordered flag-store proof (the two
  4.5 timers' interleaving visible through `g9_note("x:queue-destroy")` order).

**Canary to trip (card assignment: flag-store QUEUE-bit consumability — planted
list-insert MUST FAIL) [C]:** 284 already proved the gate host-side and SHIPPED
the trip: `hg3_trial_test.cpp:271` (HG3.284l) verbatim tail
`the PLANTED R7SEAMS ':F430 list-insert' impl sets no QUEUE bit and FAILS — the refuted law stays refuted (prep §6 correction); seam :140 (HG3-289's row) untouched`;
gate def + disclosure comment `hg3_heap_supply.cpp:254-262` ("a planted
list-insert MUST fail this gate"). 289's job: re-run the SAME two-impl probe
against its OWN flipped :140 — era flag-store passes sweep-consumability
(bit visible before/after `p9_teardown_flag_store_law(o, 0) == 1`), the planted
`:F430` list-insert FAILS (`impl 1`, `hg3_heap_supply.cpp:257-260`); the R7SEAMS
"no linked-list slot like era `:F430` semantics" characterization does NOT hold
at the pin — there is no era list-insert to wait for (prep §6 correction).

**Supply prereqs + gating [C]:** 284 DONE (m_window live, heap free-path
era-mapped); **286 gates it** — the state1 timer lives INSIDE `run_task`
:80-84, which 286 introduces (m_state/m_close_timer carrier members); **287
gates it** — the state2 latch :87-91 + `on_closing()` call :86 + dtor queue
fires :110-111 are the ordering half. 285's carrier is NOT needed (the close
path touches no scroll floats — `close_window` writes only `m_window`, :105;
`~TAdScrollWinGC` only queue+NULL+clear_chat_log, :67-73). The REAL `delete`
needs the client-root task-tree sweep — **named residual, assigned to the pool
lane** (prep §6: "host task-tree sweep with `DISALLOW_DESTRUCTION` respect");
289 lands ORDER + NULL-out proofs with the counted deferral intact, so the pool
lane does NOT gate this leg. Disc supply: none.

**1-build-event estimate: 1** (flip is one seam line + carrier flag member +
order-test legs + reuse of the shipped `p9_teardown_flag_store_law` gate; no new
mint, no new slice — but it CANNOT dispatch before 286 AND 287 are green).

---

## 5. Gating ledger + seat-visit batching (the integrator's view)

Gating edges (hard, evidence-forced — supersedes nothing in prep §8, adds the
289 timer edge this turn localized to :80-84):

```
284 (LANDS) ─┬─→ 285 (queued, seat) ──→ 286 ──┐
             │                                 ├─→ 289
             ├─→ 287 (+cursor shell) ──────────┤
             │          └─→ 288 (carrier+slice)┘   (288 also rides 287's :79-81 growth)
             └─→ (284l gate shipped = 289 canary half pre-proved)
```

- **Legs gating on 285's carrier: 286 ONLY** (§1 supply). 287/288/289 touch no
  scroll float state (289's close/dtor paths verified against :105/:67-73/:110-111
  above).
- 287↔288 share the carrier flip (prelude :79-81 + the cursor member): batch one
  prelude/seam visit; 287 shell-mints the cursor if 288's ctor spec is not yet
  open ([O] §2).
- 289 needs BOTH prior greens (286 timer carrier + 287 state2 latch).

1-build-event estimates (seat-visit budget, 284 precedent = 2 events spent,
1 of them a self-inflicted assertion-arithmetic fix):

| visit | legs | events | notes |
|---|---|---|---|
| A | 285+286 | **2** | shared carrier hg3_heap_supply.cpp:208 memset → real floats + run_task slice; 286 alone (if 285 lands separately first): **1** |
| B | 287+288 | **3** | ctor census + machine + cursor slice + play_sound_effect externs + two-source canaries; +1 fix cycle is priced in, not extra |
| C | 289 | **1** | order proofs + canary re-run against shipped gate |
| **total 286+287+288+289 (285 batched)** | | **5–6** | 4 events floor if every candidate lands green first try |

Open items named (all others CLOSED with cites above): [O] `TAdSelectCurGC` ctor
body (287 cursor mint) not opened at pin — no prep claim to reuse; [O] sweep
branch shape for the flag-store assertion (§4 observation); [O] `m_flags` host
carrier location at the `TObject` prelude def (seat owns where the bit lands
visibly; the 284 chain already compiles era `TObject.h`-shaped carriers via
hg3_heap_supply.cpp).

## 6. Method / honesty

Era reads: `git show 6b38b538372ce6d9bba71d318709940398ae89d3:<path>` only —
submodule never checked out, never written; intake + final same-turn
`git submodule status` clean at the pin. Every era line cited in this sheet was
displayed THIS TURN with its line number EXCEPT rows explicitly attributed to
"prep §5/§6 pass-2" re-opens (button-primitive consumers, accessors, THeap cell
law) — those keep prep's same-pin confirmation and are marked as such inline.
Host rows: `git show 9599b35:<path> | grep -n` — FONT-D's working-tree dirt
(`host/bringup/*` modified + `f7_language.cpp`/`f7_seat.h` untracked at intake)
was NEVER read as authority and NEVER touched; zero builds, zero make, zero
run.sh; `gen_waivers`/`make parse`/gx targets never run; waiver header untouched;
no disc path printed anywhere (font assets named by path-class only); two
zero-hit greps used as evidence (prelude carrier census; `git grep
play_sound_effect HEAD -- host/`). Symbols rows verified by line number from
`config/GPOE8P/psov3/symbols.txt` at the pin. Claims==stat: this docs file only.
