# P3-ATTRACT-CENSUS-1 — title→attract OPENING_MOVIE twin: trigger law, what plays, supply/gap delta vs 13+8, post-T8 pricing, skip law, pursue/defer call (2026-11-30)

Zero-build census (card attractcensus1). Repo HEAD `2c2dca8` at intake, moved mid-lane to
`db4789a` (v6 seat STOP datum) then `3705c79` (sibling paper lanes) — all same-turn `git
rev-parse`; submodule `external/pso-decomp` detached @`8369a016f` same-turn, checkout+gitlink
untouched. **Every era cite below is `git show 8369a016f:<path>` object-level THIS turn**; line
numbers re-anchored at THIS pin (docs citing `TTitleScene.cpp:289` are [old-pin]; at `8369a016f`
the unit lives at `src/pso/ui/frontend/TTitleScene.cpp`). Host claims are working-tree greps this
turn. Companions read in full or relevant sections THIS turn: p3-t8-presheet-1 (open-Q 2 = this
twin; §1.1 note row), p3-t9-census-1 (§2 dedup method + 8-row delta), p3-supply-ask-1 (13-table +
§3 non-ask tail), p3-t7-presheet-1 (L2 run_task scope), p2-rung7-seams-1 (T7-S11 canary design).
Discipline: zero builds, zero launches, zero disc reads; disc paths never printed; local_assets
path-class names only; own-path add exactly this one file; no -A, no amend, no push; no kanban;
Scott Lowry identity.

## 1. TRIGGER LAW — owner is `TTitleScene::run_task`, era-verbatim @pin

`src/pso/ui/frontend/TTitleScene.cpp:274-302` — per-frame, owner = title scene task, NOT pmf,
NOT TTitleMenu:

| leg | cite | law |
|---|---|---|
| tick | `:301` | `attract_tick++` every frame |
| reset | `:286-289` | while `attract_tick < attract_timeout`: `hardware_keyboard_state.has_any_key_pressed()` ‖ `any_pad_input_active()` ⇒ `attract_tick = 0` (home `src/pso/system/ControllerInput.cpp:44-53` @pin: any of 4 `controller_input_state.sources[i]` slots pressed≠0, trig≥10, |stick|≥10) |
| timeout-eq | `:292-294` | `attract_timeout == attract_tick` EXACTLY once: `transition_controller->suspend_update()` + `start_music_crossfade(0x1E)` (audio-dark) |
| past-timeout | `:296-299` | `attract_timeout < attract_tick && start_offline_seq() != 0` ⇒ `set_fallback_main_phase(MAIN_PHASE_TITLE); set_opening_movie_purpose(0); request_main_phase(MAIN_PHASE_OPENING_MOVIE)` |
| gate | `:44-50` | `start_offline_seq` mints `TScreenFadeOut(tl_fade, queue_destruction_and_cleanup)` once (`flags\|=2`), returns `transition_flags & 4` — fires only after fade-out teardown sets flag 4 (T8 §1.1 law; same ticker as title-choice path, twin disclosed there) |
| value | ctor `:333-337` | `get_video_standard()==0 → attract_timeout=0x4B0` (NTSC, 1200 f ≈ 20 s) `else 0x320` — T3 carrier typed |

Enum at pin: `include/pso/system/MainPhase.h:16` `MAIN_PHASE_OPENING_MOVIE = 3`; phase-3 row
`{ init_movie_phase, update_movie_phase, exit_movie_phase }` in `main_phase_table`
(`src/pso/ui/keyboard/SystemBootInit.cpp`, table body read @pin this turn).

## 2. WHAT PLAYS — real Sofdec video + ADX streams, not qvm/PRS

`src/pso/ui/frontend/OpeningMovie.cpp` @pin:
- `init_movie_phase` :130-152: purpose 0 ⇒ `set_queued_main_phase(MAIN_PHASE_LOGO)`,
  `set_fallback_main_phase(MAIN_PHASE_TIME_SET)`, `movie_finished_flag=0`, `new TOpeningMovie`.
- `TOpeningMovie::TOpeningMovie` :165-172: `new TMovie(tl_00,
  opening_movie_path_table[current_language + opening_movie_selector*5], set_movie_finished_flag,
  1, 1, 0)` then **`opening_movie_selector = 1 - selector`** — consecutive attract plays
  ALTERNATE movies. Path table :50-53: selector 0 row = `psogc_j.sfd`×5, selector 1 row =
  `psogc_j2.sfd`×5 — same two files for every language index (GPOE8P plays both JP-named files).
- Tech (`src/pso/system/movie/TMovie.cpp` @pin): `MovieState` ctor :37-52 → `init_sfd_player`
  :85-120 — MW Sofdec player (`mwPlyCreateSofdec_hook`, `file_type=2` for opening, max_bps
  6,000,000, 640×480, frame_pool 3, work cap 0x420000); audio = **ADX stream**: purpose 0 &&
  selector==1 ⇒ `CUBE_OPENING.adx`, else `OPENING.ADX` (:48-52). End ⇒ `movie_finished_flag=1` ⇒
  `update_movie_phase` (OpeningMovie.cpp:105-127) `request_queued_main_phase()` → LOGO → title:
  loop is title→fade→movie→LOGO→title.
- Side datum: `file_integrity_table` (OpeningMovie.cpp:34-40) size-checks both .sfd at boot
  (`verify_game_file_integrity` :55+, called in SystemBootInit init) — sizes pinned below.
- `TAdTrialModemChkGC` precedent does NOT apply; no PRS slideshow on this path.

## 3. SUPPLY + HOST GAP DELTA

**Supply (machine-deduped THIS turn vs supply-ask §1 rows 1-13 + §3 non-ask tail + T9 §2 8-row
delta; grep of `sfd|adx|opening` into both docs: zero hits except deferred `title.adx` — distinct
file):** 4 NEW owner asks, 0 overlap → books 13 + 4 (T9-new) + 4 (this) = 21 unique files.

| file | size | source |
|---|---|---|
| `psogc_j.sfd` | 0x35FC7D8 (integrity table row 2) | movie A |
| `psogc_j2.sfd` | 0x512229E (integrity table row 3) | movie B (alternating) |
| `CUBE_OPENING.adx` | unknown (not in integrity table) | audio leg 1 |
| `OPENING.ADX` | unknown | audio leg 2 |

**Host gap (greps this turn; `attract|TMovie|opening_movie|OPENING_MOVIE|mwPly|Sofdec|
check_skip_input|TScreenFadeOut|verify_game_file_integrity` over host/ = zero defs):**
- Phase-3 row today = `p8_fail_loud_main_phase`×3 (`gen_ladder8_walk.py` BACK map :201-206 has
  no movie entries → LOUD default) — attract expiry on host **fail-louds by design** once T7
  lands; correct canary, not a bug.
- No host `TOpeningMovie`/`TMovie`/Sofdec: the MW player is proprietary middleware, ZERO era
  source exists (`mwPly*_hook` externs) — a decoder frontier like the GX long pole, NOT
  supply-solvable. Walk-level needs only a counted-stub unit that raises `movie_finished_flag`.
- `TTitleScene::run_task` itself: T7 L2 already types the FULL `:274-302` slice VERBATIM
  (attract legs included) with `start_offline_seq` counted stub; T8a promotes fade to REAL. So
  the whole tick→suspend→request(3) machine is **already priced inside T7+T8** — nothing here
  re-opens T7/T8 hunks (T8's out-of-scope note is discharged by this census).
- `set_opening_movie_purpose` + `start_music_crossfade(0x1E)` ride the counted-extern regime
  (T7/T8 grammar); `poll_reset_request`/`controller_stuff` in `update_movie_phase` are landed
  input-regime symbols.

## 4. PRICE + SKIP LAW

**Events to "attract loop runs structurally" after T8:** target **1** (cap 2) — one lane,
call it T10: replace phase-3 loud row with witness arms (init: purpose switch, queued LOGO,
selector flip; update: finished-flag ⇒ request_queued; exit: layer-children teardown note),
counted `TMovie` mint stub, `check_skip_input` purpose-0 law, plus goldens: inject `attract_tick`
(pump law: tick reaches 0x4B0 with NO input; resets on injected pad — T7-S11 canary design from
p2-rung7-seams-1 stands), suspend fires at `==timeout` EXACTLY once, request(3) gated on fade
flag 4, movie stub → LOGO queued. Meter +2..+4 legs, ladder9 grammar. NO pixels — movie frame
display stays behind the Sofdec frontier + 4 supply files; disclose standin = black quad
(`stop_if_advanced`/`draw_screen_quad(-1,...)` era behavior TMovie.cpp:54-58, arguably era-true
pre-first-frame anyway).
**SKIP-attract is era-legal, twice:** (a) on title during countdown — any pad/key resets tick,
stays on title (`:286-289`), fully walk-safe; (b) DURING the movie — `TMovie::check_skip_input()`
purpose 0 (`TMovie.cpp:237-268` @pin): 11 pad masks incl. `8` = START (T6 pad law) + keyboard
bits ⇒ `set_queued_main_phase(MAIN_PHASE_TIME_SET)`; natural end ⇒ queued LOGO. **Era asymmetry:
skipping attract lands on TIME SET (phase 9), not title** — "press START → back to title" is
FALSE era law; do not build that. Host: phase-9 row is also loud today; skip golden should
assert the QUEUE value, not the landing scene.

## 5. RECOMMENDATION — defer-with-datum (this doc IS the datum)

- Seat queue head is v7 (re-pin battery + D4 include-policy ruling per `db4789a` stop datum);
  attract structure is already inside T7/T8 typed scope, and T10 stacks behind them — pursuing
  it tonight competes with nothing and gains nothing until T7/T8 land.
- Supply: fold the 4 rows into the next owner ask sitting (same session as T9's footage ask;
  sizes already pinned for both .sfd).
- The Sofdec decoder is a long-pole frontier — deserves its own plan lane when the walk
  milestone needs visible frames, not a midnight bolt-on.
- **Verdict: tomorrow+ (after T8c lands); re-open only if owner demo asks for "screen moves
  after 20 s idle" before then.**

## 6. STOP-CONDITIONS / OPEN Q (inherited-clean)

1. T7 landing drops the `:286-301` attract legs from the run_task slice ⇒ T10 re-anchor, stop.
2. Any title-path host leg found referencing a fade twin ≠ T8's ⇒ T8 stop-7 twin-trap applies.
3. `start_music_crossfade(0x1E)` audio-dark extern: if audio lane defines a DIFFERENT law for
   crossfade slot 0x1E, T10 consumes it, no re-typing here.
4. Q (unresolved, T9-adjacent): does LOGO re-entry replay SEGA logo fully or shortened after
   attract? — `TLogo::init_logo_scene` unread this turn; rides T10 golden authoring.
*Claims==stat: docs/p3-attract-census-1.md*
