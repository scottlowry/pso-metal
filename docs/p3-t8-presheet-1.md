# P3-T8-PRESHEET-1 — fade + teardown + pmf-dispatch + scene-swap typed, stacked-after-T7: 32-frame alpha+=8 golden, callback-exactly-once law, flags|=4 order, counted mints case5/6; T8a/T8b/T8c split (2026-11-30)

Zero-build pre-sheet (card t8). Repo HEAD `461ac48` verified same-turn (`git rev-parse`);
submodule `external/pso-decomp` reports detached pin `8369a016f` same-turn (`git submodule
status`; checkout + gitlink untouched) — **every era cite below is `git show 8369a016f:<path>`
object-level THIS turn, pin `8369a016f`**. Companion reads in full THIS turn: p3-t5-census-1
(F5-F10, §2 note vector, T8 row 3ev), p3-t4-presheet-1 (builder grammar, HOLD list, SG law),
p3-t4b-presheet-1 (stacked [after-X] quote-anchor grammar), p3-t6-presheet-1 (T6a/T6b split,
286 gate, meter law `grep -c CHECK − 1`), p3-landplan-1 (env ledger, hunk map, serialization),
p3-a3-fix-1 (V-bitrep tables §2, file list §1/§2c — owner convicted landed polarity
2026-11-30, STATUS/README stamps `65d4431`). **DISCLOSURE: `docs/p3-t7-presheet-1.md` was
ABSENT on disk AND at HEAD at authoring (ls + `git log --all` same-turn) — T7 paper lane in
flight; disjointness asserted at file-class level with intake-verify duty (T6 sheet's own
absent-sheet precedent), T7's path never touched by this lane.** Host reads `git show HEAD:` +
working greps THIS turn: `gen_ladder9_trial.py` (SRC dict, S11/S12/S13 landed slices, L9-1
canary law), `bringup.mk:17/:139-158` (v6 LIVE seat zone — FADE_SRC + prs_fade_glue recipe),
`hg3_trial_seam.cpp` (g9_* counters :28-46), `hg3_trial_test.cpp` CHECK grep = 64 → meter
**63/63**. Discipline: zero builds, zero launches, zero disc reads; disc paths never printed;
local_assets path-class names only; own-path add exactly docs/p3-t8-presheet-1.md; no -A, no
amend, no push; no kanban; Scott Lowry identity.

## 1. ERA ANATOMY @`8369a016f` — fade ticker / teardown / pmf dispatch / swap machine

### 1.1 F6-F8 fade + teardown (all file:line at pin, read this turn)

| Element | Cite @pin | Fact |
|---|---|---|
| fade mint | `src/pso/ui/frontend/TTitleScene.cpp:44-50` | `start_offline_seq()`: `if (!(transition_flags & 2)) { new TScreenFadeOut(tl_fade, queue_destruction_and_cleanup); transition_flags \|= 2; } return transition_flags & 4;` — first call mints + returns 0; **`flags&4` is the ONLY true gate** |
| fade ctor | `src/pso/system/TScreenFadeController.cpp:60-66` | `TScreenFadeOut(parent,cb) : TScreenFade(tl_fade)`: `callback=cb; alpha=0.0f; color.r=g=b=0` — **first arg DEAD** (`include/pso/system/TScreenFadeOut.h:9` comment: "parent is not used: the fade always lives under tl_fade"); size 0x28 LAYOUT_ASSERT |
| fade ticker | `TScreenFadeController.cpp:70-81` | `run_task`: `alpha += 8.0f; if (alpha >= 255.0f) { alpha = 255.0f; if (callback) callback(this); suspend_update(); }` — clamp, callback, suspend, in THAT order |
| callback-once law | same + `:78-79` | double-guard: (a) `suspend_update()` = `m_flags \|= 0x0004` (`include/pso/system/task/TObject.h:31/:124`) so `run_tasks` skips forever; (b) clamp pins `alpha` so even a resumed node re-trips `>=255` exactly once more — era relies on (a). `SUSPEND_UPDATE ⊂ DISALLOW_UPDATE 0x000F` (`TObject.h:33`) — suspended+queued node is DELETED at walk position (`src/pso/system/task/TObject.cpp:118-119`): fade self-destructs on the walk AFTER its callback |
| render leg | `TScreenFadeController.cpp:29-58` | `color.a = (s32)alpha` :41; black 640×480 quad `fade_color`; draw gated `if (0.0f != (f32)color.a) draw_polygon_2d(&q,4,0x16,-1e+01f)` :54-56; blend pair `(0,8)+(1,6)` :35-36 — walk-side: COUNTED note only, zero pixels on the walk (T6b law) |
| ticker home (phase-10) | `src/pso/system/task/TObject.cpp:280-287` + `src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp:512` | `TMainTask::run_task` = UPDATING-flag wrap around `run_tasks()`; `tl_fade` is a task layer under main_task (`include/pso/system/task/TMainTask.h:65`); fade render via `render_clipout_and_fade` `TObject.cpp:301-302` (`allow_rendering(); render_nodes()`). `MallocLoadFilePrc.cpp:1392-1406` `tl_fade->run_tasks()` is the LOAD-PHASE variant — NOT the title ticker (mis-slice risk, §3 canary C-3) |
| teardown cb | `TTitleScene.cpp:215-220` | `queue_destruction_and_cleanup(fade)`: `fade->queue_destruction()` FIRST (self-destroy), then `hide_title_layers_and_release(title_scene_instance)` guarded NULL |
| teardown body | `TTitleScene.cpp:229-246` | EXACT order: `transition_flags \|= 4` :230 → `title_layer->disallow_rendering()` :231-233 → `transition_controller->disallow_rendering()` :234-236 → `overlay_layer->disallow_rendering()` :237-239 → loop `i!=3`: `transition_children[i]->queue_destruction(); = NULL` :240-245 (each NULL-guarded) |
| 32-tick golden | law above | alpha after tick k = `8k` for k=1..31; tick 32: `256 → clamp 255, cb ×1, suspend`. Render byte series `8,16,…,248,255` (`(s32)` truncation is exact — integers). Walk d=mint frame, first tick d+1, cb on d+32, fade object deleted walk d+33 |

**TWIN-TRAP (typed, do not confuse):** the SAME unit hosts a SECOND alpha±8 law —
`TScreenFadeController` class `step_fade_opacity_increase/decrease` `:211-220/:236-245` +
global `screen_fade_controller` `:25` + `init_fadeout_state` `:223-232` (mode-word machine,
`callback()` no-arg). The TITLE chain never touches it; only `TScreenFadeOut` (this §1.1) is
in scope. Slice guards must pin `TScreenFadeOut::run_task`'s signature line, not `step_*`.

### 1.2 F9 dispatch + pmf table + mode store (verbatim rows)

| Row | Cite @pin | Content |
|---|---|---|
| guard | `TTitleScene.cpp:262-271` | `dispatch_title_choice`: `if (transition_controller->is_title_choice_confirmed())` (`src/pso/ui/TTitleMenu.cpp:41-43` = `state==2`) → `set_fallback_main_phase(MAIN_PHASE_TITLE)` :264 → `if (start_offline_seq() != 0)` :265 → `title_choice_stub(this)` :266 (empty fn `:257`) → `TitleStateHandler handler = state_handler_pmf_table[get_transition_cursor(this)]` :267 → `(this->*handler)()` :268 |
| pmf table | `TTitleScene.cpp:90-98` | `typedef void (TTitleScene::*TitleStateHandler)()` :90; `[4] = { &enter_chg_game_mode, &enter_game_mode_change, &request_change_game_mode, &open_keyboard }` — indexed BY cursor; comment :92 "each handler stores its own index" |
| cursor | `src/pso/ui/TitleTextures.cpp:68-70` + `TTitleMenu.cpp:45` | `get_transition_cursor = scene->transition_controller->get_cursor()` = `cursor` |
| handler 0 | `TTitleScene.cpp:261` | `lobby_game_mode_state = 0; TAdMultiChgGameModeGC::open_ex_net_confirm_scene();` → `_Scenes.cpp:217-221` `sync_mode_state(); multi_chg_game_mode_state = 0x15; game_mode_scene_change_state = 1;` |
| handler 1 | `:260` | `state = 1; open_select_game_mode_scene()` → `_Scenes.cpp:299-303` mode `5` |
| handler 2 | `:259` | `state = 2; open_dialing_select_scene()` → `_Scenes.cpp:182-186` mode `3` |
| handler 3 | `:258` | `state = 3; request_main_phase(MAIN_PHASE_MODEM_CHECK)` — **only phase hop, no scene-store leg** |
| sync law | `_Scenes.cpp:545` | `sync_mode_state() { chg_game_mode_state_synced = multi_chg_game_mode_state; }` — one-behind copy BEFORE the store (LANDED host-side: gen S11 `sync_mode_state` + opens for trial/time-set/title `gen_ladder9_trial.py:129-139`) |

### 1.3 F10 swap machine + mints (frame latency typed)

`run_game_mode_select_frame` `_Scenes.cpp:492-528` (LANDED VERBATIM host-side as HG3-278 S12,
`gen_ladder9_trial.py:180-189`): `case 1:` → `game_mode_scene_instance->queue_destruction();
= NULL` :497-499 → `change_state = 2` :501; `case 2:` → `change_state = 0` :504 →
`create_mode_scene()` :505. **Handler frame d → destroy d+1 → create d+2 = two-frame swap
latency, era law, gated.** `create_mode_scene` `_Scenes.cpp:316-422` (landed S13 with L9-1
arm-substitution): BGM switch `:318-332` cases `{0,8,9,18,19,21,22,23,27}` skip, default →
`apply_bgm_col_ctrl("advr.adx")` :330 (counted, L9-2 audio-dark regime — **modes 5/6/3 DO hit
the default arm**); scene switch mints: case 21 `new TAdExNetConfirmGC(tl_01)` :389-391,
case 5 `new TAdSelectGameModeGC(tl_01)` :340-342, case 6 `new TAdSinglePlyChrSelectGC(tl_01)`
:343-345, case 3 `new TAdDialingSelectGC()` :416-417 (NO-ARG — the only argless mint; typed).
Host today: these arms are `p9_fail_loud_mode_scene(N)` loud canaries (`gen_ladder9_trial.py:215-229`,
KEEP={0,8,23,29}); T8c retypes them as COUNTED MINTS (bodies stay T9).

**Note vector (one full confirm→swap, era order — extends census §2 vector, two-source vs the
rows above):** `st:1→2, snd:0x40042309(counted) | d: dsp:guard, fsm:title, fade:mint(f\|=2) |
d+1..d+31: fade:tick(8k) | d+32: fade:tick(256→255), cb:qdac, qd:fade, f\|=4, dis:title_layer,
dis:transition_controller, dis:overlay_layer, qd+NULL:child×≤3 | d+33: walk:fade-deleted |
dsp frame: stub, pmf[cursor], lgms:store(N), sync, mode:store(M), change:1 | d+1: scene:destroy,
change=2 | d+2: change=0, bgm:advr(counted, mode∈{5,6,3}), scene:mint(case)=counted`.
Attract-side twin: `run_task :296-300` calls `start_offline_seq()` too (timeout→OPENING_MOVIE)
— same ticker, note-only, out of T8 scope (disclosed).

## 2. TYPED LEGS — stacked-after-T7 (all anchors [after-T7] quote-anchors; absent/ambiguous ⇒ STOP that hunk, re-anchor from these quotes at seat HEAD, T4b §2 grammar; never edit blind)

Preconditions at intake: T6b landed (chain-reg + `update_title_prompt` slice + counted stubs)
AND T7 landed (F4 nav + `state=2` + dispatch note vector + double-pump canary) AND 286 flip
landed (inherited transitive gate, census stop-2) AND v6 build seat committed (its files are
hunk-disjoint — §3). Baseline meter: intake grep governs (T6b 70 + T7 block; THIS turn
working tree = 63/63, T6b/T7 unlanded on disk).

### T8a — fade ticker + teardown (F6-F8). Files: `gen_ladder9_trial.py` E, `hg3_trial_seam.cpp` E, `hg3_trial_test.cpp` E, `include/ladder9_trial_prelude.h` E

- **A-1** gen: new SRC key `"fade": F("src/pso/system/TScreenFadeController.cpp")`; VERBATIM
  `slice_fn` of `TScreenFadeOut::TScreenFadeOut` (`:60`) + `run_task` (`:70-81`), must_contain
  guards `["this->alpha += 8.0f;", "this->alpha = 255.0f;", "suspend_update();"]` — signature-
  line anchored to EXCLUDE the `step_fade_*` twins (§1.1 twin-trap); base `TScreenFade(tl_fade)`
  ctor + `render()` land as counted stubs in seam (`fd:render(counted)` note, `draw_polygon_2d`
  never on walk). Stack below T6b's `update_title_prompt` block.
- **A-2** gen: VERBATIM `TTitleScene` tail slices: `start_offline_seq` (`:44-50`, guard
  `"new TScreenFadeOut(tl_fade, queue_destruction_and_cleanup);"`), `queue_destruction_and_cleanup`
  (`:215-220`), `hide_title_layers_and_release` (`:229-246`, guards `"transition_flags |= 4;"` +
  all three `disallow_rendering()` lines + loop). Source `"tts"` — if T3 left the TTitleScene
  src-key named differently at landed HEAD, adopt it (intake grep, EV-5 stacking grammar).
- **A-3** seam: `int g9_fade_cb; float g9_fade_alpha[64];` counters + `g9_note("fade:tick")`
  ride; insert [after-T7] below T6b's g9_* counter block (needle: `int g9_tail_calls[6];` +
  T6b-added counters). `g9_log` cap: T6b's 512 bump assumed (t6 §3); T8a adds ≤45 notes ONCE
  per swap — fits 512 at all walk lengths typed below.
- **A-4** test legs: **G-1 golden 32 ticks** — armed mint (via T7's confirmed state), walk 32:
  `g9_fade_alpha[k]==8k` k<32, `[32]==255`, tick notes exactly 32, `g9_fade_cb==1` exactly,
  `transition_flags&2` set from mint frame, `&4==0` through frame 31; **G-2 callback-exactly-
  once** — walk 40 total: cb==1, no ticks after suspend, fade object deleted by walk law
  (`TObject.cpp:118-119`, one `walk:fade-deleted` note, no ticker after); **G-3 teardown order**
  — note vector exactly == §1.1 order (`qd:fade` BEFORE `f|=4`; three `dis:*` between `f|=4`
  and children loop; children count == minted `transition_children` non-NULL count ≤3, each
  followed by NULL store).

### T8b — dispatch → pmf → mode store (F9). Files: `gen_ladder9_trial.py` E, `hg3_trial_seam.cpp` E, `hg3_trial_test.cpp` E

- **B-1** gen VERBATIM: `title_choice_stub` (`:257`), 4 handlers (`:258-261`), `dispatch_title_choice`
  (`:262-271`), typedef+`state_handler_pmf_table` (`:90-98`) as REAL pmf table (host-shape
  witness: same C++ syntax compiles at `clang -target` — seat proves; fallback desugar-to-switch
  with era-comment + disclosed deviation, census T8-row "disclose or desugar" seat call, never
  both), `get_transition_cursor` (`TitleTextures.cpp:68-70`) + `TTitleMenu::get_cursor`
  (`:45`) one-liners.
- **B-2** gen VERBATIM: `open_ex_net_confirm_scene` / `open_select_game_mode_scene` /
  `open_dialing_select_scene` (`_Scenes.cpp:217-221/:299-303/:182-186`) — same 3-store shape as
  landed S11 opens (stack below them, needle-count guards verbatim like `:130-136`).
  `set_fallback_main_phase`/`request_main_phase` = landed REAL (rung-5); `MAIN_PHASE_MODEM_CHECK`
  enum name at pin (`TTitleScene.cpp:258`) — intake check host enum has it post-v5
  (`SystemBootInit.cpp:346-350` enum rows, census [post-v5] flag); absent ⇒ typed prelude add.
- **B-3** test legs: **G-4 store golden** per cursor: `(lgms, mode, change) ==
  (0,0x15,1)/(1,5,1)/(2,3,1)` + `chg_game_mode_state_synced` one-behind (old value copied
  BEFORE store — sync-first, S11 law); **G-5 cursor-3 phase hop**: `request_main_phase` fired,
  NO mode store, NO change_state (only phase hop in chain); **G-6 dispatch-inert law**:
  `state==2` but `flags&4==0` ⇒ handler not called (fade window frames 0..31: zero
  `mode:store`); pmf table row identity CHECK (4 member-fn order, compile-time).

### T8c — counted mints case5/6 minimum (F10 arms; full scene bodies = T9). Files: `gen_ladder9_trial.py` E, `hg3_trial_seam.cpp` E, `hg3_trial_test.cpp` E

- **C-1** gen: extend S13 `KEEP` semantics — arms 5/6 (minimum) + 21/3 (note-vector golden
  needs cursor-0 default route, census F10) swap from `p9_fail_loud_mode_scene(N)` to
  `p9_counted_scene_mint(N)` stub: `game_mode_scene_instance = counted-mint; g9_scene_mint[N]++;
  g9_note("scene:mint(counted:N)")`, era line retained as trailing comment (L9-1 data-guard
  discipline unchanged); loud canary survives for ALL OTHERS (26 arms stay `p9_fail_loud`).
  BGM switch stays VERBATIM (already landed) — modes 5/6/3 trip the `advr.adx` default arm:
  counted, assert `g9_bgm_calls` delta==1 on those routes, 0 on 21 (`g9_bgm_never_selected`
  leg retargets, disclosed).
- **C-2** test legs: **G-7 swap latency**: frame d store, d+1 exactly one `qd:scene`+NULL +
  change 1→2, d+2 change→0 + mint note — no same-frame create, no create before destroy;
  **G-8 counted mint**: `g9_scene_mint[5/6/21/3]` each ==1 per route, `p9_fail_loud` count 0
  on typed modes, loud on an untyped probe (e.g. mode 0x1A → `g9_loud_mode` trips, canary of
  canary).

## 3. GATES

- **Era-order notes:** every G-leg vector above is order-sensitive (teardown trio, two-frame
  swap, sync-before-store, clamp-cb-suspend); two-source vs §1 pin rows (landplan §0.2 errata
  absorbed; [post-v5] shifts re-anchored THIS turn — F6-F10 cites above ARE the tip rows).
- **Callback-exactly-once counters:** `g9_fade_cb` (==1 golden) + tick counter; canary
  **K-1 planted double-callback** (seat-local variant: drop `suspend_update();` line via test
  arm or mirror) ⇒ cb ≥2 MUST trip G-1/G-2; canary **K-2 planted alpha overshoot** (drop the
  `alpha = 255.0f;` clamp line) ⇒ `g9_fade_alpha[32]==256` MUST trip G-1 (independent teeth:
  K-1 only moves cb count, K-2 only moves bytes — each trips exactly one gate family);
  **K-3 twin-trap** (mis-slice `step_fade_opacity_increase` instead of `TScreenFadeOut::run_task`)
  ⇒ no `suspend_update`, cb loop + no tick notes ⇒ G-1 trips (guard: signature-line anchor).
- **Meter delta (machine-counted, audit-3 erratum `grep -c "CHECK(" − 1`):** current working
  tree **63/63** (grep 64 THIS turn). T8a +3, T8b +3, T8c +2 → from the post-T7 landed
  baseline (intake re-greps; landing receipt states the grep figure, T6b grammar — this sheet
  does NOT number against an unlanded T7).
- **Color wants typed: ZERO** (walk-side notes only; fade CLR is the integer ARGB→RGBA rotate
  `0xFF000000→0x000000FF`, word-level law-free per T4b §1.4 grammar). Conditional a3 touch:
  any future `tl_fade` texel ±0 gate under a fmt-2 TLUT route = **HOLD-a3 loud-SKIP row**
  (brand-knob H5 grammar); on unhold, values come ONLY from `docs/p3-a3-fix-1.md` §2
  V-BITREP tables with `a3-convicted` stamp — never landed values (owner conviction
  2026-11-30, README/STATUS `65d4431`).
- **Zero-pin promise (disjoint, machine-grepped THIS turn):** submodule checkout + gitlink
  @`8369a016f`; seat file set = 4 bringup-lane files ONLY — disjoint from a3-fix file list
  (`host/gx/dl/gx_logo_clut.h`, `host/gx/dl/gx_menu_driver.cpp`, `gx_menu_dl.h` — §1/§2c) BY
  FILE; from v6 seat files (`bringup.mk:144-158` prs_fade_glue recipe — READ-only precedent:
  same era file `TScreenFadeController.cpp`, DIFFERENT consumers: v6 slices prs wrappers
  :308/:320, T8 slices :60-81 — line-disjoint slices, guard-signature-anchored), link.mk,
  prs, waivers; `c5dbc75d…/18011 B` composite + capture `d5ede9bb…` + canvas `0da56e92…`
  UNMOVED (no gx/dl writes); `L9S2_*` census macros + 33 sites (`gx_logo_driver.cpp:495-507`)
  never opened; `docs/p3-t7-presheet-1.md` never touched; `host/input/**` zero edits; run.sh/
  preview.sh/gx_dl.mk UNEDITED.

## 4. RECEIPTS — MOVE / STAY

MOVE on landing: hg3_trial meter +3/+3/+2 (grep figure, §3); `ladder9_trial_glue.cpp` regen
manifest + fnv MOVES (gen edited — fail-loud drift guard certifies); L9-1 canary roster note
(26→22 loud arms after T8c); `g9_bgm_never_selected` leg retarget (T8c disclosed); any
title-walk vectors T6b/T7 retarget law already covers — T8 vectors are NEW legs, no existing
expectation edits except T6b's disclosed title-walk retarget family (append-only). STAY: all
non-title vectors; ladder7 62/62, hg3_walk 26/26, hg3_input 17/17; logo fixture/genuine 13/13,
menu 13/13 (R-c re-anchor pending), frames 24/24 + 37/37, AV-1 10/10, prs 16/16, link 8/8;
composite/capture/canvas pin trio; L9S2_*; waiver header; S11/S12/S13 landed slice bodies
(append/extend only — BGM switch, KEEP-set shape, change-state machine byte-identical); 286
armed-world vectors; T4/T4b/T5 plate lane (zero pixels here); T7's landed confirm/nav vectors
(rides, never re-arms); every inherited zero-pin promise.

## 5. EVENTS / STOPS / OPEN QUESTIONS

**Events: target 3, cap 4** (census T8 row). Split options (each independently seatable in
order): **T8a** = 1 ev (fade+teardown, G-1..3 + K-1..3) — the 32-frame golden is the whole
point; **T8b** = 1 ev (dispatch/store/phase-hop, G-4..6) — needs only A-2's flags; **T8c** =
1 ev (counted mints + latency, G-7..8), cap +1 for the pmf host-shape retry (B-1 witness or
desugar fallback). Any single-leg intake may fold two if needles land byte-clean (disclose).

Stops (any ⇒ STOP that leg, receipt, never paper over):
1. T6b or T7 unlanded at intake ⇒ T8 does not start (stacked-after law; paper stays authority).
2. Any [after-T7] needle absent/ambiguous ⇒ STOP that hunk, re-anchor from §2 quotes at seat
   HEAD (T4b stop-2 grammar); drifted range without mapped twin ⇒ pin-flag receipt (census stop-4).
3. v6 seat lands NEW hunks inside `gen_ladder9_trial.py` slice machinery (its typed scope was
   prs_glue/l3-logo recipes only) ⇒ re-verify §3 line-disjointness at post-v6 HEAD before A-1.
4. pmf table fails to compile in the host-shape witness ⇒ desugar fallback ONLY with era
   comment + receipt disclosure; silent switch-substitution = trip.
5. `286 flip` unlanded ⇒ same as T6b stop (census stop-2); T8 never arms the flip itself.
6. Any byte-green suite drifts or a §3 pin moves ⇒ revert that leg, report.
7. Fade twin (`screen_fade_controller`/`step_fade_*`) found referenced by any title-path host
   leg ⇒ STOP, re-datum §1.1 (era says NO — verified this turn; a yes changes the anatomy).

Open questions (incl. T9 inheritance):
1. **Acceptance route** (census open-Q 2, unchanged): era default cursor 0 → case21
   `TAdExNetConfirmGC`; owner-visual milestone = episode select cursor 1 → case5
   `TAdSelectGameModeGC`. T8c mints BOTH counted; T9 survey targets cursor-1 body first,
   char select (case 6, reached by TAdSelectGameModeGC's own store — NOT the title table) one
   hop past.
2. **T9 inherits:** counted mints for cases 5/6/21/3 → full ctor bodies (survey-then-draw,
   census §4 T9 row: new supply `f512_midashi_eng` + owner footage + possible a3 pixel-law on
   CLUT routes); the fade-IN twin on new-scene entry (era `TScreenFadeIn` usage at mint —
   unread, T9 survey item); attract-timeout OPENING_MOVIE consumer of the same ticker (§1.1
   note, untyped here).
3. Does T8c keep or retire the `p9_fail_loud_mode_scene` teeth for typed modes' PRE-swap
   calls? Recommend: retire per-arm, keep one probe leg (G-8) — seat call.
4. `title_choice_stub` — land as VERBATIM empty fn (B-1) or count? Recommend verbatim (free,
   keeps dispatch slice byte-true).
5. Prelude externs for `g9_fade_*`/`g9_scene_mint` ride T6b's block or new sub-block? Intake
   shape call; either way `ladder9_trial_prelude.h` counts stay law.

Discipline: zero builds, zero launches, zero disc reads; era reads object-level @`8369a016f`
(pin reported same-turn, checkout + gitlink untouched); host reads `git show HEAD:` at
`461ac48` + working greps, untracked `build/**` never read; disc paths never printed;
local_assets path-class names only; own-path add exactly docs/p3-t8-presheet-1.md; no -A, no
amend, no push; no kanban; Scott Lowry identity.
*Claims==stat: docs/p3-t8-presheet-1.md*
