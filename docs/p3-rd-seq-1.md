# P3-RD-SEQ-1 — R-D live-input integration sequencing: dependency graph, safe seat order, collision rows, C0 placement, intake cards, gaps (2026-11-30)

Lane p3-rd-seq, ZERO-BUILD: no make/test/preview, no `host/**` writes, waiver pin never
touched, submodule READ-ONLY (`git show 8369a016f:<path>`, checkout+gitlink untouched), no
kanban, Scott Lowry identity, no -A/amend/push, disc paths never printed (path-class only),
13 dirty v6 files never read. Intake same-turn: pso-metal HEAD `b9a0e00`
(`git rev-parse --short`); submodule `external/pso-decomp` @ `8369a016f` (`git submodule
status` prefix-clean). Live lanes at dispatch: v7b, 286flip, v9-contingency, swapin — all
disjoint paths. **Salvage check: NO partial of this file exists** (`ls` docs/ +
scratch dir same-turn; `git ls-files` empty on path) — sheet authored fresh, nothing
restarted. Sheets read in full this turn: p2-rd-input-1, p3-input-live-1, p3-285flip-1,
p3-t6-presheet-1 (§7 incl.), p3-t5-census-1, p3-meter-ledger-1, p3-landplan-1.
**Check requested:** `docs/p3-286flip-1.md` is NOT landed (`git ls-files docs/ | grep
286flip` = 0 this turn) — sibling live lane owns it; every 286 row below cites its
predecessors, never invents its content.

Live-state verification this turn (`git show HEAD:` only, working tree never authority):
p2-rd-input steps 0-2 LANDED — `host/input/**` tracked (8 files incl. `input_state.cpp`,
`input_test.cpp`, `run_input.sh`); `vi_branch_driver.c` carries "BRINGUP7 step-2 (R-D
retirement)" header, `test_previous_buttons_packed` forwards to
`pso_era_test_previous_buttons_packed`; `vi_era_harness.h:48` = `#include "pso_input.h"`
(0x190 paraphrase dead). Step-3 seam gate landed (`ladder7_seam.cpp:136`
`if (pso_input_pump_live) pso_input_pump_frame();`) with **ZERO flip sites repo-wide**
(same-turn grep: decl `pso_input.h:52`, def `input_state.cpp:41`, seam read `:136`,
comments only). Step 4 (consumption) = this doc's queue. `gx_dl.mk` INPUT refs = 0 (T6a
unlanded). hg3_trial meter @HEAD: naive `grep -c "CHECK("` = **64** ⇒ truth **63/63**
(ledger §0 law).

## 1. Dependency graph (per-edge cite; every edge lands on a sheet line, none inferred)

| # | Edge | Why (cite) |
|---|---|---|
| E1 | 285 → 286 | rungprep-1 §1 GATE ":107 — 286 waits on 285's carrier" (verbatim in t6 §2b); 285flip :15-16 "Legs gating on 285's carrier: 286 ONLY"; batch ledger rungprep-2 :97 "285+286=2" |
| E2 | 286 → T6b | input-live §5 "the flipper prices INSIDE 286's single event, not as a new rung"; t6 §2b "285+286 are separate bringup seat events that MUST land before T6b starts"; t5 stop-2 "286 pump flip unlanded ⇒ T6/T7 interactive legs do not start" |
| E3 | 286 → T7 | input-live §3 "Without the flip all four reads see a zero bank → nav dead" (TAdSelectCurGC :140-146 cis reads); t5 §4 T7 row "pump law-free" once flipped; ledger row 13 intake = post-T6b |
| E4 | 286 → T9b | t9-census §4:121 T9b blocker "286 pump flip MUST land (t5 stop-2; law-free once flipped)"; t9a :38-39 "286-flip stays T9b's precondition — T9a never arms it" |
| E5 | T3 → T6b | t6 §2b "T6b … gated on flip-landed + T3-landed" (T3 carriers/ctor + add_parent chain law t3 §0) |
| E6 | v6 → T6a (window only) | t6 §2a "[post-v6] RE-ANCHOR FLAG: v6 fix-forward touches bringup.mk (context) — mirror SOURCE line numbers may move"; stop-3: v6 file list naming `gx_dl.mk`/`gx_logo_driver.cpp` ⇒ STOP-hunk |
| E7 | T6a ⟂ everything-input | t6 §2a "Plumbing-only … it flips NOTHING"; §7.4 "T6a (leg A) UNAFFECTED — link/plumbing only" — T6a legal in ANY idle post-v6 window, T6b does not depend on it (bringup already links INPUT_OBJS, t5 §3 row 3) |
| E8 | walk order T6b → T7 → T8 → T9a → T9b | t5 §4 order law; ledger §2 rows 12-15 (intake = prev landing); t9a :142 "T9b inserts its own block after" |
| E9 | v7b → all typed needles | 285flip §5 "[post-v7] re-anchor on all needles at intake"; t9a :142 hg3_trial_test.cpp ".o was RED" at v7 — wave-2 units must go green first (ledger row 1) |
| E10 | R-d STATIC ⟂ input | input-live §3 quoting rd-tree-1 §1:76 verbatim: "None flips a window DRAW leg… R-d must not wait on, nor steal, 285-289"; interactive title nav on the tree = T6b/T7 legs (same §3, four era reads cited) |
| E11 | 287/288/289 post-286 | p2-rd-input §3.4 step 4 (287 B-disagree press+pair, 288 cursor repeat via port 0); 285flip §4 "289 still needs 286 AND 287 — rungprep-1 §5"; batch "287+288=3 / 289=1" rungprep-2 :97 |
| E12 | T9c ⟂ input | t9-census §4:122 T9c blockers = a3-fix seat + 8 supply files + footage — zero pump edge (draw legs; GX_EPI_* driver-side, synth-epi §5) |

**Phase map (what "live" means per phase):** trial-now = 285 carrier floats + 286 seam pump
arm inside hg3_trial; title-live = T6b F2 flip + T7 F4 nav on the walk; epi-live = T9b nav
on the T9a-minted `TAdSelectGameModeGC`; logo/menu = **never live-pumped** (posture §2).

## 2. Safe seat sequence — what goes live when, integrated meter trajectory, env posture

Serialization: one seat = true serialization (landplan §1.1 law); concurrency paper-only.
Order honors landplan §1.1 (`v6/v7b → T2 → T3 → [a3] R-c → [bytes] T4 → T5`) with the
input chain interleaved per E1-E11; T6a floats into any idle post-v6 window (E7).

| Step | Seat event | Goes LIVE (and what stays dead) | hg3 truth landing (label) | logo/menu/title/epi posture — env-gated / fail-closed |
|---|---|---|---|---|
| S0 | v7b (+ v6 close-out) | nothing input-side; wave-2 6 units green (ledger row 1) | 63 Δ0 (64) | unchanged; v6 waiver-pin era = `93f0e5fa` ruling (C6) — seats grep landed header at intake |
| S1 | T2, T3 (existing queue rows 4-5) | title carriers/ctor (T3); zero pump | 63 → **66 (67)** (landplan §5; g9_log 256→512) | T2 rows: `GX_TITLE_GVM` unset = zero output era-absent branch; oversize `n>0x100000`→rc=2; synth w/o `GX_TITLE_SYNTHETIC=1` → refuse rc=2 (landplan §2 FIX 3/5/7/8) |
| S2 | **285 carrier flip** (sheet LANDED 199639f — dispatchable now) | scroll floats REAL at @0x68/0x84/0x94 on the 284 handle; `pso_input_pump_live` **STAYS 0** (285flip §5 verbatim duty), trio[0]/[1] stay counted, animation unlanded | **72 (73)** = 66 + 6 (285flip §3 "+6 CHECKs, grep 70"; baseline at seat governs — see §5 reconciliation) | pump not touched ⇒ logo/VI byte-green trivially; census 33/9 mint pin unpolluted (H2 mints nothing) |
| S3 | **286 flipper** (sheet PENDING, sibling lane) | **FIRST seam-gated pump live**: arm inside hg3_trial_test.cpp; cstick/deadzone goldens; run_task slice + `m_state/m_alpha/m_close_timer` carrier growth (input-live §5; prelude :75-77) | **72 + n286** — n286 UNPINNED until 286 receipt (ledger §6.1; its grep figure becomes T6b intake per C1) | arm is bringup-scope only; `pso_input_pump_live` must have ZERO flip sites under `host/gx/**` at intake AND landing (t6 §2a gate; violation = stop-5 revert) |
| S4 | 287 / 288 (batch=3), 289 (=1) | pad/click/keyboard injection through the live pump: 287 B-disagree pair, 288 cis-repeat port 0, 289 close→self-destruct (rd-input §3.4 step 4; 289 needs 286 AND 287) | +n287/n288/n289 (pinned by rungprep-1 typed sheets at seat) | each press leg cites `is_split_screen` witness extern (default 0, pinned per receipt — rd-input risk row, never ambient) |
| S5 | **T6a** (any idle post-v6 window; floats parallel to S2-S4) | NOTHING behavioral: `$(INPUT_OBJS)` linked into gx_dl scope, driver :90 counted stub → flag-gated wrapper (byte-identical l6 vector at flag 0) | 72+n286 Δ0 | **logo posture:** pump reachable but permanently dead in gx (E7; t5 stop-5 "driver-side pump … STOP"); receipt carries flag-0 proof grep (t6 §4 MOVE) |
| S6 | [bytes] T4, T5 | title pixels on driver side; zero input (wave is `frame`-driven, t5 §3 verdict) | Δ0; title suite k4 TBC (ledger §6.2) | title-genuine fail-closed: no bytes ⇒ owner gate STOP, synth = SG-5 shape only, never owner artifact (t5 §1/stop-1) |
| S7 | **T6b** (gated S3+S1 by E2/E5) | title state machine live: F2 START flip via injected press on the walk (G-1..G-4, corrected G-3 `{97}` per t6 §7.2); presses post-w33 (7.3 suspend law); `run_tasks` REAL descends title children — existing title-walk vectors retarget (disclosed, t6 §4 MOVE) | **76 + n286 (77 + n286)** = +4 (t6 §3) | C-1 leg restores flag to 0 for one leg — proves flip load-bearing (t6 §2b); bank zeros read = C0(a) era disconnected values |
| S8 | **T7** | F4 cursor nav + confirm on walk (+10 legs incl. double-pump L3 canary, input-live §4); t6 G-3 correction rides same edit (ledger card T7) | **86 + n286 (87 + n286)** | title env namespace closed: no new vars outside GX_TITLE_* (landplan §4 STOP law) |
| S9 | T8a/b/c, T9a (pass-through) | fade/teardown/swap notes; episode-select structural mint | **88+n286 → 99+n286 (label +1)** (+8/+5, ledger rows 14-15) | T8 pmf witness disclose-or-desugar (t5 §4 row); T9a never arms pump (E4) |
| S10 | **T9b epi-nav** | episode/mode-select nav live: delay-6/period-1 + wrap-2, `wait_directions_released` gate, confirm mask 4, back mask 2; **nav reads cis `controllers[0]`, back reads PHYSICAL bank — R-E spread re-appears** (t9-census §3:112) | **99 + n286 + n9b** — n9b unpinned by any sheet (§6 gap 3) | epi genuine pixels = GX_EPI_* driver-side only (synth-epi §5); T9b itself zero-pixel, walk-lane only |

**Pins legitimately MOVING across S0-S10** (ledger §4 single table governs; R-D delta):
glue regen fnv (T2/T3/T6b/T8/T9a when gens edit — 285/286/T9b edit no gen); g9_log 512 (T3);
menu 13→14 (R-c, parallel a3 window); RB_CANARY_MAX 11→12 (R-c); `gx_dl.mk` link rows +
driver :90 wrapper (T6a); title-walk note vectors retarget (T6b, disclosed); hg3 meter rows;
waiver-pin cite = intake grep (C6). **UNMOVED or STOP:** c5dbc75d/d5ede9bb/0da56e92 trio,
L9 fnv family, supply goldens, run.sh 14×EXIT=0, ladder7 62 · walk 26 · **input 17** (hg3_input
runs pump directly, `input_test.cpp:18` bypasses seam gate — unaffected by S3 arm,
285flip §3), gitlink `8369a016f` (only v7b/v8 seats move it).

## 3. Collision rows (ownership timeline per contended file)

| File | Timeline (owner → owner) | Collision law + cite |
|---|---|---|
| `hg3_trial_test.cpp` | 285 (H6 insert after HG3.284g block + H7 fork section) → 286 (arm + L1/L2/L3 + canary — its ONLY file, input-live §5) → 287/288/289 (rungprobe legs) → T6b (G/C legs) → T7 (+10 append) → T8 (H8 tail + H9 retarget) → T9a (tail) → T9b (block after, t9a :142) | append-only blocks; meter = grep−1; intake re-grep governs every step (ledger §0); v7b RED .o precondition E9; T8c G-8 case5 retarget is the ONLY expectation edit (t9a :142) |
| `hg3_heap_supply.cpp` | 285 (H2 insert after `p9_handle_f32` tail, H3 trio[2] one-for-one replace, H4 comment-only swap at :208) → 286 (stamp-locals → members growth, run_task wiring) | H3 replaces exactly the line 285flip §2 needles (`g9_stamp_trio[2]++;` count==1 @sheet-time, re-count at seat); 286 grows `:201` stamp-locals 285 left alone BY DESIGN (285flip §0 "that growth is 286's row"); comments at :201/:208/:245-247 carry OLD-pin numbers — seats take 285flip §1 pin-drift table figures (stale-citation class rungprep-2 §2.5) |
| `host/gx/dl/gx_dl.mk` | T6a (A1-A5) ∩ T4 (`title:` target, new rule) ∩ T9c (modesel target) — order-FREE | "T6a does NOT pre-edit a line that doesn't exist (no collision, whoever lands first owns their own file state)" (t6 §2a); every A-row needle is `grep -cF`==1 text-anchored, re-count at intake post-v6 (stop-3); R-c has ZERO hunks here (rc-prep §1 via t6 :113); T4 seat adds `$(INPUT_OBJS)` to own rule as A3-grammar clone (t6 §2a scope law; open-Q 5 verify first-lander) |
| `ladder7_seam.cpp` / `host/input/**` | NO lane in this sequence edits them | gate landed; "286 stays its own build event … seam … UNTOUCHED" (285flip §5, input-live §5); any hunk needing them = 285flip stop-3; stub-shadowing double-def resolved by step-3 wrappers (rd-input risk row) |
| `include/ladder9_trial_prelude.h` | 285 H1 (after `struct TWindowMessageLog;`) → 286 growth decls → T6b comment-drop (`void run_task();` from COUNTED externs, t6 §2b) → T9b run_task decls | t9a :139 matrix: serial appends, disjoint lines; T2/T3 needles land earlier in same file (landplan §1 row) — intake re-count |

## 4. C0 era-canary placement per step (C0 = rd-input §4 "un-injected frame reads era-idle", the FAIL-LOUD gate for every later leg)

- **S0-S1:** C0 lives in hg3_input 17/17 as landed — `input_test.cpp:31-67` (C0a values,
  C0b all-14-mask era answers incl. HG-287 default-decline rider, C0c teeth) + `run_input.sh`
  section header; verified this turn. It also now runs through the VI real-primitive path
  (step-2 landed: era `pso_era_test_previous_buttons_packed` answers, stub dead).
- **S2 (285):** C0 N/A (no pump); duty instead = HG3.284g zero-state row MUST pass
  unchanged through real three-store reset (285flip §3 goldens) — the no-pump analogue.
- **S3 (286):** C0 re-expressed seam-gated — the fixed-seed 6-frame era-idle equivalence
  leg (rd-input step 3 "(with the flag ON) … reproduce the era-idle reads of §4 C0") rides
  as **286's FIRST leg** (input-live §2 rank 1: "only INSIDE 286, as its first leg");
  L1 witness counts + L2/L3 follow it.
- **S4 (287/288/289):** each leg arms → re-asserts era-idle/default-decline BEFORE
  pressing (287's rider pre-proven at seat-1 in C0; re-assert on live handle).
- **S5 (T6a):** C0 does NOT run in gx scope — flag never arms there; fail-closed proof =
  flag-0 grep in receipt (t6 §4 MOVE). See gap 1.
- **S6-S8 (T4/T5/T6b/T7):** T6b C-1 (flag restored 0 → `state` stays 0, no snd note,
  "bank zeros = era disconnected-branch values") IS C0(a) restated per-leg (t6 §2b);
  C-2 wrong-port / C-3 held-not-pressed ride the edge laws C2 formalized; T7 inherits
  (rd-input §4 header: C0 is "the FAIL-LOUD gate for every later leg").
- **S9-S10 (T9a/T9b):** T9b nav reads cis, back reads bank — C0(b) covers BOTH sides
  ("R-E both sides", input_test.cpp:45); the leg must prove era-idle on both stores before
  its first injected nav (t9-census §3:112 spread row).

## 5. Intake cards (3-line, ledger §5 format; truth=printf, label=grep; intake grep governs)

- **285 seat**: @intake re-grep (expected 66/67 post-T3; v7b may move) → land +6 (72/73); ALL era rows re-anchored at intake pin per 285flip §1 drift table. MUST NOT: ladder7_seam.cpp, host/input/**, v6 dirty 13, census 33/9 mints, gitlink. MAY: heap_supply H2/H3/H4, prelude H1, hg3_trial_test H6/H7, meter row.
- **286 seat** (sheet pending): @intake = 285 landing grep (+6 figure); land 72+n286 — RECEIPT MUST PIN n286 (becomes T6b intake, ledger C1). MUST NOT: zero flip sites under host/gx/**, ladder7 byte-green vectors (62/26/17), gen files. MAY: hg3_trial_test.cpp arm+L1-L3 (C0-6frame first leg), run_task slice, stamp-local→member growth, prelude growth decls.
- **287/288/289 seat**: @intake 72+n286; batch 287+288=3 ev, 289=1 (rungprep-2 :97), 289 needs 286 AND 287. MUST NOT: ambient `is_split_screen` (pinned extern every receipt), write cis.keyboard before a scene-create store (reset-reseed trap rd-input §4). MAY: injection legs through live pump, pair-gate canaries per R-E.
- **T6a seat**: @intake 72+n286 Δ0; v6 committed list names NO `gx_dl.mk`/`gx_logo_driver.cpp` (stop-3) else re-anchor. MUST NOT: any flag flip in gx scope (zero-flip-site grep both ends), L9S2_* rows :495-507, gx_menu/gx_dl substrates linked. MAY: A1-A5 + A6 wrapper (byte-ident l6 proof), driver include block.
- **T6b seat**: @intake re-grep 72+n286 (NOT ledger's 70+n286 — §6 gap 2) → land +4 (76+n286/77+n286); press windows post-w33 (t6 §7.3). MUST NOT: arm the flag itself (rides 286), driver 42, c5dbc75d trio. MAY: gen_ladder9_trial.py + seam stubs + test legs G/C, glue fnv, title-walk vector retargets (disclosed).
- **T7 seat**: @intake 76+n286 → land +10 (86+n286/87+n286); t6 G-3 {95}→{97} correction rides same edit. MUST NOT: run.sh/preview.sh/gx_dl.mk, host/input/**, a3 files. MAY: hg3_trial_test append-only, double-pump L3 canary section.
- **T9b seat**: @intake 99+n286 (post-T9a, [post-v7] re-anchor ALL); land 99+n286+n9b, receipt pins n9b. MUST NOT: nav-on-bank posture (nav reads cis, back reads bank — t9-census stop-5), driver-side pump. MAY: test block after T9a's, counted note stubs, repeat-law goldens through landed slices.

## 6. Gaps no sheet covers (flagged, not invented)

1. **Pump during the LOGO phase — permanent counted-stub waiver: UNCLOSED.** Era pumps
   every logo frame (`TLogo.cpp:100-101`, input-live §1; 46 call sites tree-wide,
   p2-rd-input §1.3). Host gx side: T6a makes the pump REACHABLE, flag stays dead there
   forever (t6 §2a gate; t5 stop-5). Posture is cited, but NO sheet ever states whether
   logo-phase era-truth pump is waived permanently or deferred to a named rung — and no
   C0-class era-idle gate ever runs in gx link scope. **Unknown — owner call.**
2. **Ledger row 11/12 absolute drift:** meter-ledger (authored @dd0cf23, pre-285flip-sheet)
   folds 285 as "Δ0 (no new gate)" — true for the GATE, false for the METER: 285flip §3
   types +6 CHECKs. Deltas reconcile cleanly (+3/+6/+n286/+4/+10/+8/+5); ledger absolutes
   from row 11 up shift +6 (my table §2 carries the corrected series per ledger §0's own
   intake-greps-govern law). Flag for ledger restamp, not edit (own-path law).
3. **n286 AND n9b unpinned** — 286 sheet unlanded (sibling live), T9b CHECK delta pinned by
   no sheet (t9-census prices 1 event, zero meter claim; ledger §2 terminal row stops at
   T9a). Terminal R-D figure = `99 + n286 + n9b`, unknowable on paper.
4. **HG3-290 has no owner in any live queue** — rd-input §4 risk row: "HG3-290's 0x17→8 hop
   crosses `:456`'s reset — pin the injection AFTER the store in that leg's body", but
   rungprep-2 :97 ledger ends at 289 and no sheet prices a 290 seat event.
5. **k4 (title-suite denominator)** unpinned (ledger §6.2) — T6b/T7 land beside it,
   unaffected; T9b receipt must not assume a value.
6. **T6a-vs-T4 `title:` link-face race** (t6 open-Q 5) has a stated ownership law but no
   sheet greps first-lander state at dispatch — intake duty added to T6a card above.

Discipline: zero builds, zero launches, zero disc reads; submodule object-reads only
@`8369a016f`, checkout+gitlink untouched; host reads `git show HEAD:` only (meter grep 64
this turn); 13 dirty v6 files never read; untracked `build/**` excluded; disc paths never
printed; local_assets path-class only; own-path add exactly docs/p3-rd-seq-1.md; no -A, no
amend, no push; no kanban; Scott Lowry identity.
Claims==stat: docs/p3-rd-seq-1.md
