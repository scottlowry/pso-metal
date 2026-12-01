# P3-T6B-INTAKE-1 — T6b seat intake card (meter-ledger §5 format; completes T6x card coverage — T6a card `69aa327` was half 1)

Zero-build intake lane (card t6b-intake). Repo HEAD `31c7042b` verified same-turn at write
(`git rev-parse`); submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` same-turn
(`git ls-tree HEAD external/pso-decomp`; checkout never read, READ-ONLY detached). Method
disclosure: every host/code read via `git show HEAD:<path>` — working tree NEVER read (seat
lane owns ALL dirty code/build files; sibling doc lanes own
`docs/p3-t2-presheet-1.md`/`docs/p3-t3-presheet-1.md` — untouched here). Era reads object-level
`git show 8369a016f:<path>` inside `external/pso-decomp` THIS turn. Sheets consumed IN FULL this
turn: `p3-t6-presheet-1.md` incl §7 errata (sole T6b blueprint), `p3-t6a-intake-1.md` (format
precedent + its stop-3 re-check-vs-landed-diff duty carried to §5-3 below),
`p3-meter-ledger-1.md` §0/§2/§4/§5 + ERRATA-1/2/3/4, `p3-morning-pack-1.md` §1 row 11 + §7.2
rows 10.5/10.6/11/12 + §8 final queue, `p3-t45b-intake-1.md` (pump_live/waiver/v8-gate grammar
rows), `p3-repin-426-6.md` §6 (live batch surface). Discipline: zero builds, zero launches, zero
disc reads; disc paths never printed; local_assets path-class only; own-path add exactly this
one file; no -A, no amend, no push; no kanban; Scott Lowry identity.

## 1. SCOPE (t6 §7-corrected definition — state-machine leg, NOT T6a's pump-link)

T6b = LEG B: promote `TTitleMenu::run_task` (`TTitleMenu.cpp:126-139`) + `update_title_prompt`
(`:47-56`) as VERBATIM gen slices in `gen_ladder9_trial.py`, promote the `add_parent`
child-chain stores (`TObject.h:48-68`) into T3's host base ctor, land `TObject::run_tasks`
(`TObject.cpp:113-141`) as REAL slice replacing the counted capture twin, scene/render legs as
COUNTED stubs + new `play_sound_effect` counted stub (`g9_snd`) in `hg3_trial_seam.cpp`, goldens
G-1..G-4 + canaries C-1..C-3 in `hg3_trial_test.cpp` — typed per §7 corrections: kbd golden
payload `{97}` (E-1/E-3), packed read word `0x8` ALONE (E-2), presses post-fade-frame-32 (7.3).
Blueprint quote (§2b): "T6a = leg A (ungated, law-free, 1 event, any idle window post-v6); T6b =
this leg (gated on flip-landed + T3-landed)". T6a's INPUT_OBJS link (`gx_dl.mk`, driver :90
wrapper) is NOT T6b scope — landed card `69aa327` owns it. §7.4 re-affirm honored: "T6b
CORRECTED-AND-READY — §2b typing stands verbatim except E-1..E-3 applied at intake ... + 7.3
press-window law added to the test preamble."

## 2. PRECONDITION VERDICT ROWS (machine-checked THIS turn @HEAD `31c7042b`)

| precondition | check | verdict |
|---|---|---|
| 285flip paper landed | `git merge-base --is-ancestor 229ec69 HEAD` | **YES** (ancestor @31c7042) |
| 286flip paper landed | `git merge-base --is-ancestor 056129a HEAD` | **YES** (ancestor; n286=8 pinned, C1 CLOSED per ERRATA-2) |
| 285/286 **code** landed | hg3 meter @HEAD = truth 63 / label 64 (pre-285 baseline); `pso_input_pump_live` flip-assign sites (regex `=[^=]`) = **0** — only def `input_state.cpp:41` (=0), decls `pso_input.h:52` + `ladder7_run_prelude.h:378`, gated call `ladder7_seam.cpp:136` | **NO — PAPER-UNGATED / CODE-GATED** (flip seats are future bringup events; T6b "MUST land before T6b starts" = seat code, not sheet) |
| T3 landed | carrier grep: ZERO `TTitleMenu` in `ladder9_trial_prelude.h` @HEAD; `g9_log` cap **256** (`hg3_trial_seam.cpp:28-29` — T3-unlanded marker; T3 bumps 256→512); hg3 63 = pre-T3 | **NO** |
| T6b depends on T3? | YES — blueprint verbatim §2b: "T6 SPLITS: ... T6b = this leg (gated on flip-landed + T3-landed)" + carrier row: "Carrier: T3 §2.3 `TTitleMenu` struct already declares `run_task`/`render` — T6b changes which defs link (glue slice vs seam stub)" | dependency CONFIRMED, unmet at HEAD |
| v8 batch landed | `426-6` seat STOPPED at linked-probe leg 5 (`9c2bf21` datum); v9 retype sheet landed as paper `c875abe`; HEAD code lacks v8 hunks ⇒ baseline red-at-link (ERRATA-4 §E) | **NO** |
| OQ4 path-read duty | `TMainTask::run_task` body @pin `TObject.cpp:280` UPDATING-flag law still UNREAD in any landed receipt | **OPEN — seat duty** (§5-13) |

## 3. PASTE-READY INTAKE CARD (§5 grammar; every figure `git show HEAD:… | grep` THIS turn @`31c7042b`)

```
T6b @intake: re-grep ALL figures at seat HEAD after v8+v9, T3, 285, 286 seats have LANDED CODE —
  @HEAD now hg3 truth 63 / label 64 (pre-chain baseline, verified this turn); queue-expected
  intake = 63 + T3(+4) + 285(+6) + 286(+n286=8) = truth 81 / label 82 (ILLUSTRATIVE per
  ERRATA-2/-3 — deltas authoritative, intake greps govern, receipt states grep figure);
  land +4 CHECKs (G-1..G-4; G-2/G-3 may share arms) ⇒ expected truth 85 / label 86 (illustrative).
  menu file-grep 8 @HEAD — NOT the meter: meter = run.sh printf 13/13 today, 14/14 expected at
  this seat (post-R-c, C3), Δ0. driver naive grep 42 @HEAD — MUST NOT move (C5/CA-A3-1).
  k4 = 0 (gx_title_dl.h/gx_title_driver.cpp ABSENT, gx_dl.mk `title:` 0, preview.sh title 0 —
  all verified @HEAD; Δ0 — T6b opens no title driver). g9_log cap 512 expected at seat (T3
  lands 256→512; @HEAD still 256 = T3-unlanded marker); T6b adds <=12 notes/frame, no overflow
  at walk lengths used. waiver @HEAD sha256 d4382fcd0659… (verified) — post-v8 seats grep
  93f0e5fa, never either-move by a T6b lane.
MUST NOT: gitlink 8369a016f (bump = morning-pack §8 row B only); trio c5dbc75d/18011B +
  d5ede9bb/29799B + 0da56e92/12082B; L9/L8 fnvs; supply goldens; L9S2_* rows; run.sh 14×EXIT=0;
  host/input/** ZERO edits (API + slices + pso_input.h as landed — presheet §3 zero-pin promise;
  pso_input.h face is CONSUMED read-only, never opened, incl. v8 H4's :69-70 retype zone);
  bringup.mk/vgens/run.sh/preview.sh UNEDITED; pump flip under host/gx/** (census stop-5 law);
  waiver law: 93f0e5fa-only (lands with v8's one disclosed commit), ANY other move needs
  Scott's explicit OK (ERRATA-4 §F).
MAY: gen_ladder9_trial.py slice adds + must_contain guards ("state = 1;" + "play_sound_effect(0x52D01");
  ladder9_trial_glue regen manifest + fnv MOVES (legit — gen edited, fail-loud drift guard
  re-certifies, ledger §4); ladder9_trial_prelude.h — drop `void run_task();` from COUNTED
  externs comment only; hg3_trial_seam.cpp — append play_sound_effect + scene/render counted
  stubs + g9_snd counter (existing note vectors outside title mints byte-identical);
  hg3_trial_test.cpp — G-1..G-4 + C-1..C-3 legs + T7-grammar title-walk note-vector retargets
  of HG3.281e-b/282a expectations (quote-anchored, disclosed in receipt, semantics unchanged);
  gx_dl.mk rows iff link face demands (ledger §5 T6b card MAY list).
```

Post-v8+v9 re-grep disclosed as **seat duty** (t45b stop-2/3-class law + ERRATA-4 §E
landing-state-relative): every §3 absolute above was authored pre-v8 at `31c7042b`; the seat
re-runs ALL greps at post-v8/post-v9/probe-green HEAD before typing a single hunk.

## 4. NUMBERED STOPS (any → STOP that leg, receipt, never paper over)

1. 286 flip unlanded at intake (zero non-zero `pso_input_pump_live` assign sites in landed code,
   or hg3 intake still pre-285 arithmetic) → **T6b does not start** (presheet §2b gate + stop-1;
   census stop-2).
2. T3 unlanded at intake (g9_log cap still 256 / no `TTitleMenu` carrier decls in prelude) →
   does not start (§2b "gated on flip-landed + T3-landed", quoted §2).
3. v8+v9 batch unlanded or §5 linked-probe (426-6) not green at seat HEAD → does not start
   (baseline links NO without v8, §E). Carry t6a-card stop-3 duty: re-check vs the ACTUAL landed
   v8+v9 diff, not the sheets — "sheets lie, diffs don't".
4. **kbd golden typed as `pso_input_key_report({95},1)` → STOP.** §7.1 E-1 re-verified @pin this
   turn: `TKeyBoardControl_key_bit_table[6]={16,32,64,128,4,2}` index-aligned ×
   `keyboard_poll_key_codes[6]={94,93,92,95,97,76}` (`ControllerInput.cpp:33-34`) — bit `0x4`
   pairs with **97**; 95 ↔ `0x80` UNREACHABLE by the `:49` mask-4 twin. Corrected payload:
   `{97}` (§7.2).
5. **`pack_button_mask(8)` typed as `0x8|0x20000000` → STOP.** §7.1 E-2 re-verified @pin formula
   `:669-671` + machine check this turn: `pack(8) = 0x8` ALONE; `all_direction_mask(4) = 0x4`
   single bit (§7.2, python-verified). G-2/C-1/C-2/C-3 UNAFFECTED by E-1/E-2.
6. **Any golden pressing before post-fade-frame-32 → STOP.** §7.3 reachability law, era reads
   re-verified @pin this turn: `TTitleScene` ctor SUSPENDS menu (`TTitleScene.cpp:342-344`),
   un-suspend ONLY via `set_flag_and_clear_download` `:248-254` fired by `destroy_download_server`
   `:222-227` = `TScreenFadeIn` callback minted `:365`; fade `alpha=255.0f` ctor
   (`TScreenFadeController.cpp:84-90`) `-8.0f`/frame `<=0` → callback ONCE + self-suspend
   (`:96-105`) ⇒ frame 32 = `ceil(255/8)`. Ignoring triggers T7 stop-5 pin-flag escalation.
7. Intake naive hg3 grep ≠ §3 queue expectation → intake grep governs (ledger §0 law); report
   deltas, never re-arbitrate absolutes on paper.
8. 285 carrier landed with shape other than rungprep-1 §1 prediction (`m_state`/`m_alpha`/
   `m_close_timer`) → re-anchor flip leg seat-side; T6b unaffected (no scroll contact)
   (presheet stop-2).
9. Any ladder7/hg3_walk byte-green vector drifts from chain-reg promotion → revert chain leg
   ENTIRELY (fallback store-poke drive CLOSED) (presheet stop-4).
10. Title-walk retarget ambiguity (existing expectations untraceable to §1 note vector) → STOP,
    re-anchor vs landed text at intake HEAD (presheet stop-5).
11. `run_tasks` REAL slice trips any capture witness (`g_walk_root`/`g_walk_cnt`/`LC7_RT13`,
    `ladder7_seam.cpp:148-155`) → STOP, keep counted capture beside slice (presheet stop-7;
    `render_tick` PLAY-3 precedent).
12. Pump-flip site appears under `host/gx/**` at intake or landing → census stop-5 violation,
    revert (presheet stop-6).
13. `TMainTask::run_task` body @`TObject.cpp:280` (UPDATING-flag law) still unread when walk
    entry is typed → STOP; read path first (presheet OQ4); if `main_task_flags` arms needed,
    that is a typed prelude leg inside T6b's event, disclosed.
14. Any §3 MUST-NOT pin moves (incl. waiver beyond its landing-state sha, or glue fnv move
    WITHOUT gen edit — free collision detector) → STOP, disclose, revert; waiver move past
    `93f0e5fa` requires Scott's explicit OK (ERRATA-4 §F / supply §B law).

## 5. COLLISION ZONE vs LIVE v8+v9 BATCH SURFACE (426-6 §6 + 426-7; honest overlap named)

v8 batch surface (426-6 §6 landed text): v7b's 2 new + 10 modified + 6 regenerated + 13 dirty
baseline, PLUS `hg3_heap_supply.cpp`, `hg3_walk_seam.cpp`, `pso_input.h`, and (already listed)
**`hg3_trial_seam.cpp`** + `ladder6_tex_prelude.h` + ladder5/6/7/9 prelude headers +
`gen_ladder6_slices.py` + mk rows + dolphin shims + probe script. v9 surface (426-7):
`host/gx/vi_era_harness.h`, `vi_branch_driver.c`, `vi_branch.mk:25`, `vi_slice_manifest.txt`,
probe v2 — vi-harness class.

| shared with T6b surface? | verdict |
|---|---|
| **`hg3_trial_seam.cpp`** — v8 W3+H3 (:53 decl byte-kept comment-only retype; file has **0** `CHECK(` @HEAD, re-verified this turn) vs T6b APPENDS play_sound_effect + scene/render counted stubs + `g9_snd` | **OVERLAP — same file, disjoint regions, queue-ordered** (v8 = §8 row 1, lands first; T6b rides post-v8 state). Intake re-anchor by needle quote, not line number. |
| **`ladder9_trial_prelude.h`** — in v8 batch (ladder5/6/7/9 preludes) vs T6b drops `void run_task();` from COUNTED externs comment | **OVERLAP — same file, disjoint lines, queue-ordered**; EV-5 stack-below + intake re-anchor govern (T9a §6 grammar carried). |
| `pso_input.h` — v8 H4 :69-70 retype zone | disjoint by law: T6b NEVER opens `host/input/**` (read-only face consumption of :52/:80/:83/:84); zero-edit promise §3. |
| `hg3_trial_test.cpp` | v8 Δ0 there (t45b §5 row); 286's arm lands there BEFORE T6b — sequential, not concurrent. |
| vi_* files, `gen_ladder6_slices.py`, heap/walk seams, dolphin shims, 13 dirty v6 files | disjoint — T6b opens none. |
| `gx_dl.mk` | T6a-adjacent (A1–A5 landed-later); v9's `vi_branch.mk:48` allow-list row = different file; T6b touches `gx_dl.mk` only iff link face demands (§3 MAY). |

**Verdict: HOLD.** Not file-disjoint from the live v8+v9 batch — two honest same-file overlaps
(`hg3_trial_seam.cpp`, `ladder9_trial_prelude.h`), both queue-ordered (v8 first, probe green,
regen settled) before T6b may open either. All blockers are queue-line (v8+v9 seats, T3 seat,
285/286 seats), **none era-side**: §7 corrections re-verified object-level @`8369a016f` this
turn, pin unchanged, checkout+gitlink untouched.

## 6. QUEUE POSITION vs §8 ROWS

NOT in §8 final-queue rows 1–10 or B (ERRATA-4 §D: 285/286 flips "are NOT in morning-pack §8
rows 1–10"). Position per §1 row 11 (predecessor: 285flip insertion point §1 :44 "lands as a
bringup seat slot HERE, before T6b"; §7.2 rows 10.5/10.6 place 285 then 286 immediately before
row 11 T6b) and ledger §2 row 12 (between 285flip row 11 and T7 row 13): **after 286flip, before
T7 → T8 → T9a → T9b** (T9b card `85f0124` confirms T6b precedes it on the chain; T9a `f693125`
§7 banks its own gate chain "T6b/T7/T8+285/286" with no §8 row). Practical tonight's line: rides
behind §8 rows 1–9 (v8 batch → a3-fix → R-c → T2 → T3 → brand-knob → T6a → T4-synth → T5) plus
the 285/286 flip seats wherever routed; deltas-authoritative absolutes-illustrative grammar
governs at intake.

## 7. VERDICT

**HOLD** — paper-complete and era-correct (all §7 corrections machine-re-verified @pin this
turn; blueprint typing stands), but the seat cannot start at `31c7042b`: v8+v9 code unlanded
(probe-red-baseline §E), T3 code unlanded (carrier absent, g9_log 256), 285/286 flip code
unlanded (zero flip-assign sites, hg3 truth still 63). Un-arms when those four seats land green
in §6 order. Events 1 typ / 2 cap (presheet §5: +1 only for vector-retarget fix iteration).
Law-free leg (landplan stop-3).

Discipline: zero builds, zero launches, zero disc reads; disc paths never printed; local_assets
path-class only; submodule checkout + gitlink untouched @`8369a016f`; all sibling-owned docs +
13 dirty v6-baseline files untouched; no -A, no amend, no push; no kanban; Scott Lowry identity.
Drift disclosure: lane start `26de6f1` → write-step `31c7042b` (doc-only sibling lanes; code
delta re-verified empty at commit step — hg3/g9_log/waiver/pump greps unchanged between them).
*Claims==stat: docs/p3-t6b-intake-1.md*
