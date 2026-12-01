# P3-T6-PRESHEET-1 — title state machine + input-pump reach, pre-authored zero-build: INPUT_OBJS link into gx_dl.mk (leg A) + TTitleMenu counted->live walk slice (leg B); 286-flip precondition explicit -> T6a/T6b split (2026-11-30)

Zero-build pre-sheet (card t6). Repo HEAD `64a7ba2` verified same-turn (`git rev-parse`;
HEAD = T4b presheet, fix-forward v6 lane live on `docs/p3-repin-426-3.md` — that file is
ABSENT on disk at authoring (ls same-turn), so v6 disjointness below is asserted at
file-class level with an intake-verify duty). Submodule `external/pso-decomp` READ-ONLY
detached `8369a016f` same-turn (`git submodule status`) — **every era cite below is
`git show 8369a016f:<path>` object-level THIS turn, pin `8369a016f`**; [old-pin] cites
from companion sheets marked where the pin moved the line. Companions read in full THIS
turn: p3-t5-census-1 (F1-F10, gap table, T6 row), p3-input-live-1 + p2-rd-input-1 (pump
design, flipper ranking, L1-L3 legs), p3-t3-presheet-1 (carrier/ctor shape T6 consumes),
p3-t4-presheet-1 (host seat files, SG gates), p3-landplan-1 (serialization, hunk map,
meter baseline). Rung-286 cites re-anchored same-turn from p2-hg3-rungprep-1 §1 +
p2-hg3-284prep-1 §3 (exact rows quoted in §2b). Host reads `git show HEAD:<path>` +
working `git grep` THIS turn: `gx_dl.mk` (full), `bringup.mk` input rows, `ladder7_seam.cpp`
:124-137, `hg3_trial_seam.cpp` :160-190, `hg3_trial_test.cpp` CHECK census, `pso_input.h`,
`input_state.cpp`, `gx_logo_driver.cpp` :85-95. Discipline: zero builds, zero launches, zero
disc reads; disc paths never printed; local_assets path-class only; own-path add exactly
docs/p3-t6-presheet-1.md; no -A, no amend, no push; no kanban; Scott Lowry identity.

## 1. ERA TTitleMenu STATE 0->1 ANATOMY @`8369a016f` (all reads object-level THIS turn)

3-state machine, `src/pso/ui/TTitleMenu.cpp` (tip-pin line numbers; [old-pin] t4 sheet was
1 line lower at `6b38b53837`):

| Element | Cite @pin | Fact |
|---|---|---|
| state machine | `:126-139` `run_task` | `switch(state)` :128: case 0 -> `update_title_prompt()` :130; case 1 -> `handle_cursor_input()` :133; case 2 -> break :136; `frame++` :138 EVERY state |
| START read (bank) | `:49` first clause | `test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], 8)` — PHYSICAL port 0 only |
| kbd read (twin) | `:49` second clause | `test_controller_flag_4c_color(&controller_input_state.keyboard, 4)` — same line, cis mirror (R-E 7-same-line pair; t4-listed `:48` [old-pin]) |
| flip actions | `:51-52` | `play_sound_effect(0x52D01,0,0,0)` :51, `state = 1` :52 — inside the `if`, BEFORE wave |
| wave | `:54-55` | `wave = 1.0f + sin_table_lookup((s32)(182.04445f*(f32)((frame%120)*3)))`; `color.a = wave/2.0f` — runs every state-0 frame regardless of press (press frame still waves: `:54` after the `if` closes :53) |
| confirm gate | `:41-43` | `is_title_choice_confirmed()` = `state==2` — F5 dispatch INERT on 0->1 (state 1 never enters `dispatch_title_choice` handler branch) |
| state-0 draw | `:91-96` | `model_render_flags |= 0x10`, `set_constant_material(&color)`, `bind_title_texture_list()`, `draw_with_camera(get_record(0xA),0xA,0x22,-1e+01f)` |
| state>=1 draw | `:97-118` | record 0xA NOT drawn (state-0-only branch); rows `0xB..0xE` loop :99-103; `bind_title_texture_list`+`set_additive_blend` :104-105; cursor triples `cursor+0xF/0x13/0x17` fixed frames :107-111; `set_default_alpha_blend` :117 |
| F4 nav (NOT T6 — T7) | `:58-80` | up/down `test_buttons_press_or_repeat_color(…,0x10/0x20,6,1)` ‖ cis-kbd twin :62/:69, wrap 0..3, snd `0x54100`; confirm mask 4 ‖ kbd 4 -> `state=2` + snd `0x40042309` :76-78; `color.a=1.0f` :61 |
| ctor | `:144-153` | 8 stores (`owner/cursor/state/color abgr/frame`) — T3 slices VERBATIM (T3 cites `:143-152` [old-pin], +1 at pin) |

Primitive law @pin `src/pso/system/ControllerInput.cpp`: `test_pressed_buttons_packed`
:680-682 = `pressed_with_sticks & pack_button_mask`, `pack_button_mask` :669-671 =
`(mask & 0xFF0FFFFF) | ((mask << 0x16) & 0x3C000000)` — mask 8 -> bits `0x8|0x20000000`;
`test_controller_flag_4c_color` :676-678 = `pressed_with_sticks & all_direction_mask`
(:660-663). Consumers test DERIVED words only (p2-rd-input §1.4) — injection MUST ride the
raw PadSlot/PADStatus layer through the pump.

Injection targets (era tables re-read @pin THIS turn): `pad_button_map_table[12]`
`src/pso/render/ChunkMaterialState.cpp:202-206` — row `{0x1000, 0x8}`: **START = PADStatus
bit 0x1000 -> game mask 8**; keyboard twin: `keyboard_poll_key_codes[6] = {94,93,92,95,97,76}`
x `TKeyBoardControl_key_bit_table[6] = {16,32,64,128,4,2}` (p2-rd-input §1.2) -> **kbd mask 4
= raw key code 95**. Landed host face (`host/input/include/pso_input.h` @HEAD):
`pso_input_pad_press` :80, `pso_input_key_report` :83, `pso_input_pump_frame` :84,
`pso_input_pump_live` :52.

Walk mechanism @pin: `run_game_mode_select_frame` `src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp:492-528`
— pump pair `:509-510` fires BEFORE `main_task.run_task()` `:512`, `render_tick` `:527`;
`TMainTask::run_task` def `src/pso/system/task/TObject.cpp:280` (UPDATING-flag law — body
NOT yet read seat-side: intake duty §5-OQ4); `TObject::run_tasks` `:113-141` — descends
`m_down`/`m_next` chain, honors `SUSPEND_UPDATE` continue `:128-130` (T3's ctor REAL-leg),
`PAUSE_UPDATE` `:132`; child registration = `add_parent` header macro
`include/pso/system/task/TObject.h:48-68` (circular `m_prev`/`m_next` + `parent->m_down`
store) — **the leg T3's SILENT base ctor deliberately skipped** ("chain registration =
allocator/destruction lane, NOT faked", t3 §0). Today's host twin `run_tasks` is a counted
capture (`ladder7_seam.cpp:148-155`), so nothing descends into a title instance until T6b.

3rd/4th source spread (gap-table consumer set): `TTitleScene.cpp:287` @pin —
`hardware_keyboard_state.has_any_key_pressed() || any_pad_input_active()` inside the
attract window `:286-291`; `pso_input_pump_frame` covers all four by construction
(`input_state.cpp:137-144`: read_pads -> bind -> controller_stuff -> update_keyboard_input_frame,
era order).

**Note vector (era order, one press frame f, state 0 -> 1):** `rt:scene.run -> rt:bg.run(f++) ->
rt:menu.run -> [snd:0x52D01(counted note), st:0->1] -> i:sin(arg f)`; draw side same frame:
0xA-emit note REPLACED by `sd:sprite(0xB..0xE) x4, ld:texlist-bind, m:add-blend,
sd:cursor(0xF,0x13,0x17 triples), m:alpha-blend`. Matches census §2 vector prefix
`snd:0x52D01, st:0->1`. Idle frames emit only `i:sin` + run notes; the wave arg rides the
landed `sin_table_lookup` seam (`hg3_trial_seam.cpp:166`, `g9_sin_arg` capture — zero new C).

## 2. TWO TYPED LEGS (split by the 286 precondition)

### 2a. LEG A — INPUT_OBJS link into `host/gx/dl/gx_dl.mk` (T6a; ungated, lands any post-v6 window)

Gap closed (census §3): "`gx_dl.mk` links no INPUT_OBJS while bringup does". Plumbing-only:
this leg makes the pump REACHABLE in gx_dl link scope; it flips NOTHING (flag default 0 =
dead branch; census stop-5 — no driver-side pump — stays law). p2-rd-input §3.3 design law:
"bringup `bringup.mk` and gx `vi_branch.mk`/`gx_dl.mk` add `$(INPUT_OBJS)` to their link
lines and `-Ihost/input/include`" — this is that step, gx/dl side.

Mirror source (read-only quotes @HEAD this turn): `bringup.mk:29-31`
(`INPUT := $(REPO)/host/input` / `INPUT_OUT := $(BUILD_DIR)/input` / `INPUT_OBJS :=
$(INPUT_OUT)/input_state.o $(INPUT_OUT)/gen/input_pump_glue.o`), `bringup.mk:414-415`
(sub-make rule `$(INPUT_OBJS): @$(MAKE) --no-print-directory -C $(INPUT) -f input.mk $@`),
link-line inclusion `bringup.mk:427,:522,:582`. **`[post-v6]` RE-ANCHOR FLAG: v6 fix-forward
touches `bringup.mk` (context) — mirror SOURCE line numbers may move; the quoted text is the
anchor (grep the trio verbatim at intake). `gx_dl.mk` vs `bringup.mk` = different files —
disjoint BY CONSTRUCTION; intake duty = read v6's committed file list (absent on disk
THIS turn) and STOP-hunk if it names `gx_dl.mk` or `gx_logo_driver.cpp`.**

Hunks (old-side needles `grep -cF`==1 at HEAD `64a7ba2` THIS turn; file = `host/gx/dl/gx_dl.mk`):

| # | needle (old side) | count | action |
|---|---|---|---|
| A1 | `BRINGUP   := $(REPO)/host/bringup` (:9) | 1 | append after: INPUT/INPUT_OUT/INPUT_OBJS trio VERBATIM from post-v6 `bringup.mk` (mirror text above) |
| A2 | `$(OUT)/gen: \| $(OUT)` (:52) | 1 | insert before: `$(INPUT_OBJS):` sub-make rule (bringup.mk:414-415 grammar verbatim, tabs preserved) |
| A3 | `\tclang -target $(LINK_TARGET) -o $@ $(LOGOBJS) $(BRINGOBJS) $(FRAMEWORKS)` (:84) | 1 | -> `... $(BRINGOBJS) $(INPUT_OBJS) $(FRAMEWORKS)` |
| A4 | `\tclang -target $(LINK_TARGET) -o $@ $(OUT)/gx_logo_driver_av1.o` (:89, recipe first line) | 1 | append `$(INPUT_OBJS)` before `$(FRAMEWORKS)` on the continuation (:90) |
| A5 | `L6CXXFLAGS := -std=c++17 -g $(COMMON) -I$(BRINGUP) -I$(BRINGUP)/include -I$(GXDIR) -I$(DLDIR) \` (:42) | 1 | add `-I$(REPO)/host/input/include` into the flag line (post-A1; compiles driver include) |
| A6 | `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }` (`gx_logo_driver.cpp:90`) | 1 | -> pump-gated wrapper `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); if (pso_input_pump_live) pso_input_pump_frame(); }` (mirror `ladder7_seam.cpp:135-136` grammar; kbd :91 stays NOTE-ONLY — one-pump law); add `#include "pso_input.h"` in driver include block |

Scope law: `gx_menu` (:106) / `gx_dl` (:138) substrate binaries stay UNlinked (pure BE32
word tables, zero era input symbols — adding objects they never reference = dead weight).
The future `title:` target is T4's E1 line (t4 §2 NEW CODE 3): T4 seat adds `$(INPUT_OBJS)`
to its own rule (grammar clone of A3) — T6a does NOT pre-edit a line that doesn't exist
(no collision, whoever lands first owns their own file state). R-c zone disjoint: rc-prep §1
verified ZERO `gx_dl.mk` hunks; R-c owns `gx_menu_driver.cpp`, never `gx_logo_driver.cpp`
(landplan §1 row: logo driver = READ-ONLY precedent for R-c/T2, EDITED here only at :90-91 —
L9S2_* pin rows `:495-507` untouched, t4b §5 zero-pin promise intact).

Gate: `pso_input_pump_live` has ZERO flip sites under `host/gx/**` at intake AND at landing
(census re-grep = trip witness: any flip site appearing in gx lane = stop-5 violation,
revert). Logo/av1/menu/dl suites byte-green UNMOVED (flag 0 => A6 wrapper emits identical
`l6_note` vector; A1-A5 change link sets only).

### 2b. LEG B — TTitleMenu counted->live walk slice (T6b; GATED)

**EXPLICIT INTAKE PRECONDITION (the "286 flip"):** the F2 flip needs
`pso_input_pump_live != 0` on the walk — zero flip sites exist at HEAD (grep THIS turn:
only decl `pso_input.h:52` + seam gate `ladder7_seam.cpp:136` + def `input_state.cpp:41`).
The flip is NOT T6's to type: per `p3-input-live-1` §5 "the flipper prices INSIDE 286's
single event, not as a new rung" (test-edit only: `hg3_trial_test.cpp` arm + L1/L2/L3 legs,
`ladder7_seam.cpp`/`host/input/**`/`bringup.mk` UNTOUCHED), and per `p2-hg3-rungprep-1` §1
verbatim at :66-69 — "286 is the first flipper of `pso_input_pump_live`... the seat's own
comment `ladder7_seam.cpp:126` says 'only HG3-286+ probes flip it'" — with its gate row :107
"**GATE: 286 waits on 285's carrier**" (285 queued; 284 LANDED — `hg3_trial_seam.cpp:172/:176`
"HG3-284 flip" text verified this turn; `hg3_heap_supply.cpp:201` stamp-trio still locals =>
285 carrier NOT live at HEAD, verified same-turn). `p2-hg3-284prep-1:298-300` verbatim: "The
first flipper of `pso_input_pump_live` is exactly this leg". **=> 285+286 are separate bringup
seat events that MUST land before T6b starts. T6 SPLITS: T6a = leg A (ungated, law-free,
1 event, any idle window post-v6); T6b = this leg (gated on flip-landed + T3-landed).**
Rung ledger stays honest: T6b prices no flip event of its own; census §4 "T6: 2 events,
blocker: 286 flip MUST land first" reads as T6a(1)+T6b(1) with the flip prepaid in 286.

T6b seat (census row files + this sheet): promote `TTitleMenu::run_task` (`:126-139`) +
`update_title_prompt` (`:47-56`) as VERBATIM gen slices (`gen_ladder9_trial.py`,
`slice_fn` signature-match grammar, must_contain guards `"state = 1;"` +
`"play_sound_effect(0x52D01"` — fail-loud drift guards per AGENTS §2); promote the
`add_parent` child-chain stores (`TObject.h:48-68` macro law) into the T3 host base ctor
(silent stores only — same regime, no notes); `TObject::run_tasks` (`TObject.cpp:113-141`)
lands as REAL VERBATIM slice in place of the counted capture twin (capture legs stay beside
it, note vectors unchanged for non-title walks); `TTitleScene::run_task` (`:274-302`),
`TTitleBackground::run_task` (`:139-141` REAL one-liner `frame++`), `TTitleMenu::render` +
`TTitleBackground::render` + `TTitleLogo`-successor render = COUNTED note stubs in
`hg3_trial_seam.cpp` (draw geometry typed driver-side by T4 — walk side emits notes only,
zero pixels); `play_sound_effect(s32,s32,s32,s32)` = new counted stub capturing the id into
`g9_snd[g9_snd_n++]` (audio lane out of scope, census §3 row 7 "stays counted").
`handle_cursor_input` stays UNSLICED (T7 owns F4 nav). Carrier: T3 §2.3 `TTitleMenu`
struct already declares `run_task`/`render` — T6b changes which defs link (glue slice vs
seam stub), prelude EDIT = drop `void run_task();` from COUNTED externs comment only.

Test legs (`hg3_trial_test.cpp`; arm = 286's landed flip — T6b NEVER arms; uses T1's
proven payload-arm preamble + `run_game_mode_select_frame()` walk):
- **G-1 idle law:** mint title (HG3.282a path), walk 5 idle frames -> `state==0`,
  `frame==5`, `g9_sin_arg` vector == `(s32)(182.04445f*3*(f%120))` per f (SG-3 formula,
  era-table mirror NOT libm — t4 §4 law), wave runs every frame including press frames.
- **G-2 pad flip golden:** `pso_input_pad_press(0, 0x1000)` + 1 walk frame (pump fires
  armed) -> `state==1`, `g9_snd` saw `0x52D01` exactly once, `color.a` still wave (not
  1.0f — `color.a=1.0f` is F4's, state-1-only), 0xA-emit note GONE from draw vector,
  rows+cursor notes emitted.
- **G-3 kbd twin golden:** fresh mint + `pso_input_key_report({95},1)` + 1 frame ->
  `state==1` (R-E law: press legs must prove BOTH gate sources, p2-rd-input §3.4 step 4).
- **G-4 pump-order witness:** press frame note vector == §1 vector, CTRL->KBD adjacency
  held, `pso_shim_pad_read_calls` delta == frames walked (L1 grammar, input-live §4).

Canaries (planted-dead-consumer trips — each CAN fail, teeth = side-effect delta):
- **C-1 flag-off dead bank:** same `pad_press(0,0x1000)` with `pso_input_pump_live` RESTORED
  to 0 for one leg -> `state` stays 0, no snd note (proves the flip is load-bearing, not the
  poke; bank zeros = era disconnected-branch values).
- **C-2 wrong-port:** `pad_press(1,0x1000)` armed -> no flip (title reads `bank.controllers[0]`
  :49 — physical port 0 only).
- **C-3 held-not-pressed:** press held across 3 armed frames -> `0x52D01` count stays 1
  (edge law `pressed = map_pad_buttons(cur & diff)`, `ChunkMaterialState.cpp:66`; a
  level-triggered machine re-fires = trip).
- Double-pump pressed-edge-loss canary (input-live §4 L3) stays with T7 per census row —
  NOT duplicated here.

Direct bank pokes CLOSED as posture (rungprep-1 §1: "the same era slice runs seat-side, a
poke tests nothing").

## 3. GATE SKETCH

- **Era-order law:** pump pair fires at `:509-510` BEFORE the task walk at `:512` (pin-verified
  above) — with the seat's disclosed hoist deviation (input-live §1), the press consumed on
  frame f was read on frame f's own `controller_stuff` seam; steady state exactly one
  `read_pads`/frame. Transition note vector == census §2 prefix, two-source vs file order.
- **Suite deltas (machine-counted):** meter = `grep -c "CHECK(" - 1` (audit-3 erratum,
  landplan §0.2; current hg3_trial = 64-1 = **63/63** THIS turn). T6a: hg3_trial 0-delta;
  logo fixture 13/13 + logo-genuine 13/13 + AV-1 10/10 + menu 13/13 + frames 24/24 +
  link 8/8 UNMOVED (link set grows, targets don't). T6b at intake baseline 66/66 (post-T3,
  landplan §5 row): **+4 CHECKs -> 70/70** (label 71); G-2/G-3 may share CHECK arms —
  landing seat re-counts, receipt states grep figure. `g9_log` stays 512-cap (T3 bump;
  T6b adds <=12 notes/frame, no overflow at walk lengths used).
- **Zero-pin promise:** submodule checkout + gitlink untouched @`8369a016f`; every §1 cite
  object-level this turn; `host/input/**` ZERO edits both legs (API + slices + `pso_input.h`
  stay as landed); waiver-header sha PRE==POST (D8 verify-only); composite `c5dbc75d` family
  + L9S2_* rows untouched; `bringup.mk`/gens/run.sh/preview.sh UNEDITED (A2/A5 ride
  `gx_dl.mk` only; T6b rides census T6-row file set).
- **Law-free both legs:** pump/F-chain legs are in the a3-impact §2/landplan §3 LAW-FREE set
  (landplan stop-3: "pump/F-chain legs UNAFFECTED") — no color want, no pixel gate.

## 4. RECEIPTS: MOVE / STAY

MOVE (on landing): hg3_trial meter 66->70; `gx_dl.mk` link rows (INPUT_OBJS refs — census
§3 row 2 flips to LINKED); `gx_logo_driver.cpp` :90 stub->wrapper (l6 vector byte-identical,
receipt states flag-0 proof grep); `ladder9_trial_glue.cpp` regen manifest + fnv MOVES
(gen edited — fail-loud drift guard certifies); `hg3_trial_seam.cpp` gains
`play_sound_effect` + scene/render counted stubs (existing note vectors outside title
mints byte-identical); **title-walk note vectors of EXISTING tests retarget** (chain-reg
promotion makes T1/T3 post-mint walk frames descend into title children: HG3.281e-b/282a
frame-walk expectations gain `rt:*` notes — quote-anchored retargets, disclosed in T6b
receipt, semantics unchanged). STAYS: all non-title vectors; ladder7 62/62, hg3_walk 26/26,
hg3_input 17/17 (no title mints there — chain walk quiet); 286's armed-world vectors (flip
leg itself untouched — T6b rides, never re-arms); F4/F5+ legs (T7/T8 own); ring/t4b builders
(zero mk/preview delta per t4b receipt); R-c/preview zones; submodule; every sheet's
zero-pin promises inherited.

## 5. EVENTS / STOPS / OPEN QUESTIONS

Events: **target 2, cap 3.** T6a = 1 (mk + driver wrapper; rebuild gxdl set, logo/menu/dl
suites green). T6b = 1 typical (gen + prelude + seam + test in one event), +1 cap for
vector-retarget fix iteration (the only known churn source). Split option is DEFAULT:
T6a lands any idle post-v6 window; T6b queues behind the rung ledger.

Stops (any -> STOP that leg, receipt, never paper over):
1. 286 flip unlanded at intake -> T6b does not start (census stop-2); T6a still legal.
2. 285 carrier lands with shape other than rungprep-1 §1 prediction (`m_state`/`m_alpha`/
   `m_close_timer` members) -> re-anchor flip leg seat-side; T6b unaffected (no scroll contact).
3. v6 committed file list names `gx_dl.mk` or `gx_logo_driver.cpp` -> STOP-hunk A1-A6,
   re-anchor at post-v6 HEAD (else disjointness holds).
4. Any ladder7/hg3_walk byte-green vector drifts from chain-reg promotion -> revert chain
   leg entirely (fallback to store-poke drive CLOSED — posture law), report.
5. Title-walk retarget ambiguity (existing test expectations untraceable to §1 vector) ->
   STOP, re-anchor vs landed text at intake HEAD.
6. A pump-flip site appears under `host/gx/**` -> stop-5 violation, revert leg A.
7. `run_tasks` REAL slice trips any of its three capture witnesses (`g_walk_root`/
   `g_walk_cnt`/`LC7_RT13` leg-13 note, `ladder7_seam.cpp:148-155`) -> STOP, keep counted
   capture beside slice (same regime as `render_tick` PLAY-3 retirement precedent :139-141).

Open questions:
1. T6b walk-side state-1 draw: note-twin only (this sheet's call) or does the seat also
   replay LIST-B rows on the walk? Recommend notes — pixels are T4 driver's job, census
   "menu rows emit (geometry typed, pixels synth-flagged)" satisfied by T4+T5 plate.
2. `play_sound_effect` counted ids (`0x52D01`/`0x54100`/`0x40042309`) as sole F2-F4 audio
   witnesses — census open-Q 3 restated, owner confirm.
3. Kbd-twin golden G-3 rides T6b (typed here) or slides to T7 with the rest of the
   cis-kbd/nav pair? Cheap enough to keep.
4. `TMainTask::run_task` body @pin `TObject.cpp:280` — UPDATING-flag gating law UNREAD
   (path read duty at intake: the walk entry from `run_game_mode_select_frame:512` must
   reach `run_tasks` era-truthfully; if flag gating needs `main_task_flags` arms, that is
   a typed prelude leg inside T6b's event, disclosed).
5. T4's `title:` rule pre-includes `$(INPUT_OBJS)` (t4 sheet silent on its mk link face) —
   if yes, T6a's scope stays logo/av1 only as typed; verify at whichever of T4/T6a lands first.

## 7. ERRATA — T7-caught slips folded, two-source re-verified @`8369a016f` THIS turn (t6 sole authority again)

p3-t7-presheet-1 §1.3/§1.4 caught two t6 slips + one reachability law. This §7 SUPERSEDES
conflicting text above; §1/§2 stand as written otherwise. Every row re-verified by direct
object-level `git show 8369a016f:` read THIS turn (era lines byte-checked before restating —
two-source law, t7 body NOT trusted as sole cite) + machine-derived arithmetic (python, no
hand-extension). Repo HEAD `344b4c4` verified same-turn; submodule detached `8369a016f`,
checkout + gitlink untouched.

**(7.1) Slip rows — orig -> corrected:**

| # | Locus (this sheet) | Orig (slip) | Corrected (era truth @pin, verified THIS turn) |
|---|---|---|---|
| E-1 | §1 injection-targets ¶ | "kbd mask 4 = raw key code 95" | bit `0x4` pairs with **code 97** — `ControllerInput.cpp:33-34` index-aligned `TKeyBoardControl_key_bit_table[6]={16,32,64,128,4,2}` × `keyboard_poll_key_codes[6]={94,93,92,95,97,76}` (97 at index 4 ↔ bit 4). Code **95 ↔ 0x80** — UNREACHABLE by the `:49` mask-4 kbd twin. |
| E-2 | §1 primitive-law ¶ | "mask 8 -> bits `0x8\|0x20000000`" | `pack_button_mask(8)` = **`0x8` alone** — `:669-671` `(8 & 0xFF0FFFFF) \| ((8 << 0x16) & 0x3C000000)`: `8 << 0x16` = `0x02000000` (bit 25) dies under `0x3C000000` (bits 26-29); machine-checked `pack(8) == 0x8`. Formula cite was right; the hand-extension was wrong. |
| E-3 | §2b G-3 payload (downstream of E-1) | `pso_input_key_report({95},1)` | `{95}` sets `0x80` -> never fires the mask-4 read -> golden as written was a planted-dead leg. Corrected payload in 7.2. |

**(7.2) Corrected G-3 golden + mask wording (T6b seat typing; replaces §2b G-3 verbatim):**
- **G-3 (corrected):** fresh mint + `pso_input_key_report({97},1)` + 1 frame, pressed in the
  post-w32 window (7.3 law) -> `state==1`, `g9_snd` saw `0x52D01` exactly once (R-E law
  unchanged: press legs prove BOTH gate sources, p2-rd-input §3.4 step 4).
- Mask wording for seat typing: PAD path — PADStatus `0x1000` -> `pad_button_map_table` row
  (`ChunkMaterialState.cpp:202-206`) -> game mask 8 -> packed read word `0x8` (E-2, not
  `0x8|0x20000000`). KBD path — key 97 -> `key_bit_table` bit `0x4` -> `accumulate_key_bits`
  -> `pressed_with_sticks & all_direction_mask(4)`, and `all_direction_mask(4)` = `0x4`
  single bit (`:660-663`, `<<0x10`/`<<0x16` legs land outside `0xF00000`/`0x3C000000` at
  mask 4 — machine-checked THIS turn). G-2 pad golden + C-1/C-2/C-3 canaries UNAFFECTED.

**(7.3) Reachability law (new pin fact; T6b goldens inherit):** `TTitleScene` ctor SUSPENDS
the menu — `src/pso/ui/frontend/TTitleScene.cpp:342-344` `transition_controller->suspend_update()`;
un-suspends ONLY via `set_flag_and_clear_download` `:248-254` (`clear_update_suspension`),
fired by `destroy_download_server` `:222-227` = the `TScreenFadeIn` callback minted at ctor
`:365`; fade-in law `TScreenFadeController.cpp:84-90` (`alpha = 255.0f` at ctor) + `:96-105`
(`-8.0f`/frame, `<= 0` -> callback ONCE + self-suspend) => callback at frame 32
(`ceil(255/8)` machine-derived). On a fresh mint `run_tasks` honors `SUSPEND_UPDATE` continue
(§1 walk mechanism), so presses before ~w33 are INERT. **T6b goldens MUST press
post-fade-in-frame-32.** Cross-ref T7 stop-5: whichever regime T6b lands for
drive-through-suspension governs; a T6b seat that ignores the ctor suspend triggers T7's
stop-5 pin-flag escalation — T7 goldens shift to the post-w33 window either way.

**(7.4) Seat-ready re-affirm:** T6a (leg A) UNAFFECTED — link/plumbing only, zero kbd-pairing
or mask-word typing. T6b CORRECTED-AND-READY — §2b typing stands verbatim except E-1..E-3
applied at intake (the `{95}->{97}` edit is T7 §1.3's declared correction duty; folded here
so T6b seats from THIS sheet alone) + 7.3 press-window law added to the test preamble.

**(7.5) Wave drift (noted at commit step):** T7 sheet authored at HEAD `0e89227`; this errata
appended with HEAD moving `344b4c4` -> `db4789a` INTRA-TURN (intervening commits = T8 presheet +
v6 seat STOP-2 record, docs-only additions; no rb-text drift in the correction set — t6/t7
sheets, `host/input/**` and every cited era file untouched by them; v6 stop-2 leaves bringup-lane
files dirty in the working tree but names none of this sheet's cites; era pin unchanged at
`8369a016f`, every §7 cite re-read object-level THIS turn rather restated from t7 text).
Meter delta: +0 CHECKs (errata section, no test legs typed here).

Discipline: zero builds, zero launches, zero disc reads; era reads object-level @`8369a016f`
(pin reported same-turn by submodule status, checkout + gitlink untouched), [old-pin] cites
only where marked; host reads `git show HEAD:` at `64a7ba2` + working greps, untracked
`build/**` never read; disc paths never printed; local_assets path-class only; own-path add
exactly docs/p3-t6-presheet-1.md; no -A, no amend, no push; no kanban; Scott Lowry identity.
*Claims==stat: docs/p3-t6-presheet-1.md*
