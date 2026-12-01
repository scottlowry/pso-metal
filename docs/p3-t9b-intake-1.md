# P3-T9B-INTAKE-1 — mode-select inputs-on-walk seat intake card (ledger §5 3-line format): exact scope vs T9a, 285/286 ungating verdict, meter rows grepped @HEAD, pins, stops, collision row (2026-12-01)

Zero-build intake card (completes the T9x card set: census `p3-t9-census-1` + presheet
`p3-t9a-presheet-1` + this seat card). Repo HEAD `718b545` verified same-turn (`git log`);
submodule `external/pso-decomp` READ-ONLY detached @`8369a016f5f2ca900945c77e2c43a31989e13975`
(`git submodule status` + `git ls-tree HEAD external/pso-decomp` same-turn, checkout+gitlink
untouched); era reads object-level `git -C external/pso-decomp show 8369a016f:<path>` THIS turn;
host counts `git show HEAD:<path> | grep` same-turn. Brief shas `199639f`/`a8496e7` are
PRE-REWRITE — mapped via `docs/COMMIT-MAP-20261201-rewrite.txt` to `229ec69440056f1faf3d111d462b2b90af8f5aeb`
(285flip) / `056129ae08db30d99787aa4c62a6cbdcd348956c` (286flip), both re-resolved as ancestors
below. Companions read in full THIS turn: p3-t9-census-1, p3-t9a-presheet-1, p3-t23-intake-1 §2,
p3-meter-ledger-1 §2/§5 + ERRATA-1/2/3/4, p3-morning-pack-1 §7.2/§8, p3-supply-ask-1
§SUPPLY-CURRENT row A-4, p3-repin-426-6 §6. Live sibling lanes own `docs/p3-repin-426-7.md`,
`docs/p3-post-v8-anchor-precheck-1.md`, `docs/p3-t9a-intake-1.md` — this lane never touches those
paths; the card cites their duties only. 13 dirty v6 baseline files untouched, never read.
Discipline: zero builds, zero launches, zero disc reads; disc paths never printed; local_assets
path-class names only; own-path add exactly this one file; no -A, no amend, no push; no kanban;
Scott Lowry identity.

## 1. EXACT T9b scope — census rows quoted verbatim

Census `p3-t9-census-1` §4, T9b row (VERBATIM):

> | **T9b** | inputs on walk: nav delay-6/period-1 + wrap-2, `wait_directions_released` gate golden, confirm mask 4, back mask 2 → state-8 store; note vector §1 | `hg3_trial_test.cpp` E | 1 | 286 pump flip MUST land (t5 stop-2; law-free once flipped) |

T9a-presheet `p3-t9a-presheet-1` §5 split line (VERBATIM):

> **T9b = inputs on walk (nav delay-6/period-1 + wrap-2, `wait_directions_released` gate, confirm mask-4, back mask-2 → state-8 store; the 286 pump-flip remains T9b's precondition, census T9b row/stop-5: nav reads cis `controllers[0]`, back/confirm read physical bank — never collapse);**

**What T9b adds over T9a's structural walk.** T9a lands ctor-time registration ONLY — "zero
walk-tick of children — child run_task/render have NO defs, link error by design"
(t9a-presheet §5). T9b arms the WALK TICK on that structure:

- Scene `TAdSelectGameModeGC::run_task()` era `:62-85` (census `:62-83` body span; opening line
  `void TAdSelectGameModeGC::run_task() {` at `:62` and closer `:85` re-grepped object-level
  @`8369a016f` THIS turn, and header `:14/:18` family unchanged since census) — three legs:
  back `test_pressed_buttons_packed(bank, 2)` ‖ kbd twin → snd `0x52F16` → `open_time_set_scene()`
  state-8 store (host face ALREADY landed REAL at S11/HG3.277: `gen_ladder9_trial.py:133`,
  `hg3_trial_test.cpp:159`, prelude `:66` — grepped this turn; T9b routes through it, no retype);
  guide-follow (`cached_mode_value != cursor->selection_index()` → `set_line(1,
  get_localized_text_entry(0x15, i+1))`); confirm-result branch → mode store 6/7.
- Cursor `TAdSelectCurGC::run_task()` era `:125-192` (opening/closing lines re-grepped @pin this
  turn): nav `test_buttons_press_or_repeat` 0x10/0x20 delay-6 period-1 on
  `controller_input_state.controllers[0]` + kbd twin, wrap 0..`entry_count-1` (=2),
  `wait_directions_released` gate via `test_previous_buttons_remapped` (NEW law vs title menu,
  census §1) — golden-checked; confirm mask-4 → snd `0x52D01` + `confirmation=1`;
  `pending_command` switch 0..4 inert-on-walk, countable never-fired (census open-Q3).
- §1 note vector: `scene:create(case5), [ray anim ≤32f], snd:0x54100 ×k, guide:line1(0x15,i+1),
  snd:0x52D01, confirm:1, mode:store(6/7), scene:destroy/create` — two-source vs T8 vector.

**Not in T9b scope:** no new state machine beyond the era `run_task` bodies + cursor
`pending_command` inert arms; the "two button rows" (y=198/y=250) are the mode-5 screen's
`TAdSelectTxtGC` M6/7 rows already minted by T9a — T9b walks their INPUTS only; draw/pixels are
T9c; the story/episode picker `TAdStorySelectGC` (mode 4) is a DIFFERENT scene — census §0 naming
honesty: "Census F10's label 'episode/mode select' is kept, but the owner footage ask (§5) must
settle which screen the milestone name means." No `TAdStorySelectGC` code/naming enters T9b legs
(stop-7).

## 2. Ungating verdict

- **285flip**: brief sha `199639f` → post-rewrite `229ec69` (COMMIT-MAP row-1);
  `git merge-base --is-ancestor 229ec69 HEAD` = **ANCESTOR-YES** at `718b545` THIS turn.
- **286flip**: brief sha `a8496e7` → post-rewrite `056129a` (COMMIT-MAP row-2);
  `git merge-base --is-ancestor 056129a HEAD` = **ANCESTOR-YES** THIS turn. n286 **pinned = 8**
  (286flip §3, goldens 286a-f + canaries 286g/h), ledger **C1 CLOSED** (ERRATA-2).
- **pump_live state @HEAD (grepped this turn):** def `int pso_input_pump_live = 0;`
  (`host/input/input_state.cpp:41`); externs `host/input/include/pso_input.h:52`,
  `host/bringup/include/ladder7_run_prelude.h:378`; single gated call
  `host/bringup/ladder7_seam.cpp:136`; flip-assignment (`= 1`) sites repo-wide = **0**.
  ⇒ The 286 flip SHEET landed; the flip CODE has not.
- **Row 11 note:** morning-pack §7.2 row 11 records the T6b "intake 66→70 (+4)" route colliding
  with row 10.5's 63→70 (same collision class inherits T9b's intake baseline). Per that row's own
  ruling and the ledger's governing law, **meter-ledger §2 trajectory + intake-greps-govern
  governs; cited here, NOT re-arbitrated** — the ERRATA-1/2/3/4 fold is the arbiter record.
- **Verdict: PAPER-UNGATED / CODE-STILL-GATED.** T9b's named gate ("285/286 flip seats") resolved
  as landed sheets — the seat is now typeable with zero discovery and its meter baseline is
  closed-form (n286=8). Execution precondition "286 pump flip MUST land" still owes its CODE seat
  (pump_live==0 above), plus the T8→T9a line under it. **seat_ready: HOLD** — every blocker is a
  queue-line precondition, none era-side; nothing in §1 needs re-derivation before the seat runs.

## 3. Meter intake + landing (ledger §5 card; truth=printf, label=grep)

Actual greps THIS turn @HEAD `718b545`: `hg3_trial_test.cpp` naive `grep -c "CHECK("` = **64**,
call-site truth = **63** (the one `#define` at `:28` excluded — audit-3 label law). Baseline is
still PRE-T3 (none of the §2 trajectory rows below landed).

3-line paste card:

- **T9b**: [post-v8][after-286-flip-code][after-T9a] @intake re-grep hg3 (landing-state 63/64
  @`718b545`; full-queue intake = T9a landing absolute, illustrative **truth 108 (label 109)** —
  ERRATA-2 T9a 107 + ERRATA-3 T3-+4-not-3 fold; ERRATA-4 §D: absolutes illustrative, deltas
  authoritative, intake grep governs) → land **intake + nT9b (label +1)**, nT9b UNPINNED by any
  sheet — **pinned at THIS landing receipt** (C1/n286 grammar: walk legs + gate golden + canaries;
  seat types the count, receipt states the grep figure). Other meters Δ0: menu 14/14 (R-c, C3),
  driver 42 (C5), frames 24/24·37/37·25/25, k4 stays at T4/T5 receipt pins. MUST NOT: c5dbc75d
  trio, gitlink@8369a016f, L9S2_*, a3-fix files, host/input/**, run.sh/preview.sh/gx_dl.mk,
  T9a's G-1..G-3/SM-C1/C2 legs (append-only). MAY: `hg3_trial_test.cpp` own block after T9a's
  (t9a §4 matrix row), prelude `run_task` decls + seam counter appends (same rows), `ladder9_trial_glue.cpp`
  regen manifest+fnv IF gen SRC extends for walk defs (fail-loud re-cert, ledger §4 legit-move
  table), seat-time [post-v8] needle re-anchors.

**Post-v8 re-grep duty disclosed:** baseline is RED-AT-LINK without v8 (ERRATA-4 §E — every Δ0
above reads landing-state-relative); the intake grep figure, not this card's arithmetic, binds.

## 4. Pins — MUST NOT MOVE / MAY MOVE

MUST NOT MOVE (collision STOP on any):
- submodule gitlink `8369a016f` (`git ls-tree HEAD` re-verified this turn; only the §8 row-B
  pin-bump batch moves it, HELD until #432 land-or-die per `0e04f03`).
- CMPR trio: composite `c5dbc75d…`/**18011 B** · capture `d5ede9bb…`/**29799 B** · canvas
  `0da56e92…`/**12082 B** (ledger §2 constants; zero gx/dl writes in T9b's file set).
- Waiver law: landing `93f0e5fa` ONLY, else Scott's explicit OK for any hash move beyond it
  (supply-ask §SUPPLY-CURRENT row B-7, ERRATA-4 §F). Datum for the seat: committed header @HEAD
  = `d4382fcd…` (C6/FLAG: pre-seat HEAD governs `d4382fcd`, post-v8 seats grep `93f0e5fa`);
  never edit the waiver set in a T9b seat.

MAY MOVE rows: hg3 meter absolute (additive by definition — intake + nT9b at this receipt);
glue regen manifest+fnv (only if gen touched — census prices `hg3_trial_test.cpp` alone, but
walk defs may need gen SRC rows; t9a §4 keeps gen append-only for T9x); L9S2_* NEVER; witness/
note-vector rows below T9b's block stay byte-identical (t9a "T9b inserts its own block after").

## 5. Stops, collision row, queue position

Stops (numbered; any ⇒ STOP that leg, receipt, never paper over):
1. `pso_input_pump_live` flip-assignment sites == 0 at seat HEAD ⇒ T9b does not start (sole
   flipper = 286 seat, 286flip sheet; never driver-side pump — census stop-5).
2. T8/T9a (or their line: T6b/T7, T2/T3, v7b/v8) unlanded at seat ⇒ stacked-after law (t9a
   stop-1 grammar).
3. Source-collapse forbidden: nav on `controller_input_state.controllers[0]`, back/confirm on
   `controller_physical_port_bank` — collapsing the two sources = wrong law (census stop-5).
4. Supply-gated legs NEVER synthesized into T9b: the T9c +8 delta (supply-ask §SUPPLY-CURRENT
   row A-4: NEW `f256_player_tex_eng.prs`/`f256_selectgamen_a_eng.prs`/`f256_ad_eng.prs`/
   `AdDrawLineTask.prs` + promoted `f512_midashi_eng.prs`/`f256_ad_pic_2.prs`/`f256_backtext.prs`/
   `f128_ray.prs`) gates GENUINE PIXELS = T9c only; `AdDrawLineTask.prs` is the `RelocatedFile`
   class (0x4800 blob; size+fnv receipt, NEVER routed through any GVM/GVRT walker — census
   stop-2/N4). T9b types zero pixel/color values.
5. Guide strings entry-ids only, never fabricated (D-F7-3; census stop-7); colors under a3 HOLD
   (V-bitrep `a3-convicted` stamp only, t9a §3).
6. Any `TAdStorySelectGC` code/naming ⇒ STOP (mode-4≠mode-5, census §0); any
   `TAdSelectGameModeGC_802C4748.*` cite ⇒ stale [post-v5], STOP (census stop-4).
7. HG3 block-id collision at seat: intake scan vs landed T6b/T7/T8/T9a block ids (t9a open-Q1;
   286 rows are flip legs, never reuse).
8. Needle absent/ambiguous vs post-v8 bytes ⇒ STOP that hunk, re-anchor from census/t9a quotes
   at seat HEAD (never edit gates blind).
9. Any §4 pin moves, or a byte-green suite drifts ⇒ revert that leg, report.

Collision row vs live v8+v9 surface (repin-426-6 §6 batch file surface: v7b 2 new + 10 modified +
6 regenerated + 13 dirty baseline, PLUS modified `hg3_heap_supply.cpp`, `hg3_walk_seam.cpp`,
`pso_input.h` (+ `hg3_trial_seam.cpp`, `ladder6_tex_prelude.h` already listed), 5 gen REGENs, new
linked-probe script): T9b overlaps **only** `hg3_trial_seam.cpp` same-file (counter appends vs
W3/H3 `:53` — line-disjoint, serial after v8 lands; [post-v8] re-anchor on all needles) and the
gen REGEN drift (glue fnv move, §4). `hg3_trial_test.cpp` is NOT in the v8 surface — ERRATA-4 §A
proves all v8 H/R0 files carry 0 `CHECK(` tokens and name no test-TU edit ⇒ Δ0 safe. v9
(vi-harness retype mandate: `vi_era_harness`/`vi_branch_driver`, host/gx) = **zero overlap** with
T9b's host/bringup hg3-zone files. Live lanes' `p3-repin-426-7` / `p3-post-v8-anchor-precheck-1` /
`p3-t9a-intake-1` own their paths; T9b's seat re-anchors against their LANDED text at seat time.

Queue position vs §8: §8 FINAL QUEUE rows 1–10 + B do NOT list the flip seats or T6b/T7/T8/T9a
(ERRATA-4 §D records the flip-route-earlier rule in exactly this card's grammar: "if routed
before, absolutes shift, deltas hold, receipt states grep figure"). T9b sits on the §2-trajectory
line immediately after row 15 (T9a) — §1-queue row 14's successor, downstream of rows 10.5/10.6
(285/286 flip seats) and after §8 rows 1–9; intake greps govern every step. Events: 1 typ / cap 2
(census T9b row: 1 event; +1 cap = [post-v8] re-anchor retry).

Discipline: zero builds, zero launches, zero disc reads; era reads object-level @`8369a016f`
(submodule checkout+gitlink untouched); host reads `git show HEAD:<path>`, dirty 13 never read;
disc paths never printed; local_assets path-class names only; own-path add exactly
docs/p3-t9b-intake-1.md; no -A, no amend, no push; no kanban; Scott Lowry identity.
*Claims==stat: docs/p3-t9b-intake-1.md*

## 6. ERRATA — P3-BACKHALF-RECONCILE-1 fold (append-only; verdict needles re-verified count==1 @HEAD `31c7042` this turn)

- **E7 (§2 code-gate re-verification stamp):** at `31c7042` — `pso_input_pump_live = 0`
  (`input_state.cpp:41`), repo-wide `= 1` flip-assign sites **0**, hg3 truth still 63/label 64 ⇒
  **PAPER-UNGATED / CODE-STILL-GATED + seat_ready HOLD UNCHANGED**; blockers remain
  queue-line-only (286-flip CODE seat + T8→T9a line under it; T6b card unlanded upstream of both).
  108/109 full-queue intake corroborates t9a §1 (fold E6). §7.2 row-11 meter-collision citation
  stands as written — cite-not-re-arbitrated law unchanged; morning-pack §7.2 row pointers are
  superseded by §8 governance (RECOMMENDED-R2 on t6a; no t9b text change).
Claims==stat (this fold): docs/p3-t9b-intake-1.md (append-only, zero builds, gitlink untouched @`8369a016f`).
