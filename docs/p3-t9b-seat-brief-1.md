# P3-T9B-SEAT-BRIEF-1 — paste-ready seat brief for the T9b seat (mode-select inputs-on-walk; pre-typed from HEAD `593580d`, ZERO-BUILD, 2026-12-01)

Purpose: T9b dispatches verbatim when its blockers flip — zero typing by integrator at wake.
Authority: card `docs/p3-t9b-intake-1.md` (`85f0124`, HOLD-ungated) — its §2/§5 blocker rows are
transcribed below as preconditions-as-commands; census `docs/p3-t9-census-1.md` §4 T9b row + §1
input chain; serial-continuity + pin command sets CITED (not duplicated) from
`docs/p3-t9-consolidate-1.md` (`334e77e`) §4/§5; k4 continuity figures from
`docs/p3-t45-consolidate-1.md` (`3818bf5`) §1–§2. Queue position: NO wake-pack (`2230ba3`+
`6e4163c`) §8 row — banked post-§8 card per morning-pack §8 banking row ("T9b (`85f0124`
HOLD-ungated) … consume via reconcile truth table (`3370734`)"), chain per t78 `5f75f60` §3
dep-graph `v8 → 285flip → 286flip → T6b → T7 → T8a → T8b → T8c → T9a → T9b`; T9b sits
immediately after T9a (card §5 queue row). Discipline of this card: zero builds/launches;
committed reads `git show HEAD:<path>` only; working tree never read as source (32 M sibling
seat-5 batch files as-found at authoring — expected mid-fold, never read, never repaired);
submodule READ-ONLY detached @`8369a016f`, era reads object-level `git show 8369a016f:<path>`;
disc paths never printed; local_assets path-class only; own-path add exactly
`docs/p3-t9b-seat-brief-1.md`; no -A, no amend, no push, no kanban; Scott Lowry identity.

## 1. Role line

**Build seat holder.** ONE commit (code + landing receipt) **or** a stop-datum commit — no third
outcome. Events: **1 typ / cap 2** (census T9b row prices 1; +1 cap = [post-v8] re-anchor retry,
card §5). Full run.sh battery at landing; intake greps govern (ledger §0; ERRATA-4 §D: deltas
authoritative, absolutes illustrative, receipt states grep figure) — this card's absolutes are
paper until seat greps at seat HEAD. Live sibling owns `docs/p3-t9a-seat-brief-1.md` — read-only
cite for the T9a landing shape once landed; NOT a dependency of this brief.

## 2. Read list (exact paths; governing sections only)

| order | doc (landing sha) | what governs |
|---|---|---|
| 1 | `docs/p3-t9b-intake-1.md` (`85f0124` + §6 E7 fold) | **SOLE T9b authority** — §1 exact scope (census + t9a-presheet §5 split VERBATIM quotes), §2 ungating verdict + pump greps, §3 meter card, §4 pins, §5 stops 1–9 + collision row + queue position, §6 E7 code-gate re-stamp. |
| 2 | `docs/p3-t9-census-1.md` | §4 T9b row (scope/events/blocker), §1 input chain lines + note vector, §2 supply delta (8 asks — T9c's, never T9b's), §7 stops 2/4/5/7. |
| 3 | `docs/p3-t9a-presheet-1.md` (`7940732`) §5 | T9b/T9a split line VERBATIM; 286 pump-flip = T9b's precondition; nav-cis/back-bank never-collapse. |
| 4 | `docs/p3-t9-consolidate-1.md` (`334e77e`) | §4 blocker re-verify table (serial continuity hg3 81/82→85/86→95→103/104→108/109 + k4 cite-only commands — CITE, do not duplicate), §5 pins zero-move command set, §6 arm-T9b verdict grammar, branches A–F landing outcomes, §2 scope fence. |
| 5 | `docs/p3-t45-consolidate-1.md` (`3818bf5`) §1/§2 | k4 receipt-pin continuity check source (T4 figure 11/12, T5 terminal 12–14 envelope) — §5 below. |
| 6 | `docs/p3-t9a-intake-1.md` (`f693125`+`457a1a7`) | predecessor landing shape: T9a land = intake +5 (G-1/G-2/G-3 + SM-C1/C2, H9 retarget +0), case5 arm, `p9_counted_scene_mint(5)` promoted 0. |
| 7 | `docs/p3-supply-ask-1.md` §SUPPLY-CURRENT row A-4 (`78eacf8`) | the T9c +8 delta list + `AdDrawLineTask.prs` RelocatedFile class — stop-4 supply gate (verbatim in §6 below). |
| 8 | `docs/p3-meter-ledger-1.md` §2 + ERRATA-1/2/3/4 | hg3 trajectory arbiter (row-11 collision cited, NOT re-arbitrated — card §2); C1 CLOSED n286=8; §F waiver law; §4 legit-move table (glue fnv). |
| 9 | `docs/p3-t6b-consolidate-1.md` (`6c16996`) §3c | corrected typed forms carried to T9b: `{97}`≥1 / `{95}`==0 / `0x20000000`==0 (t6 §7.1 E-1/E-3/E-2). |

## 3. Preconditions — verify FIRST at seat HEAD, in order (all committed reads; working tree never read)

Blocker rows from card §2/§5 as exact commands. **Green-state = predecessor's landing flips it**;
authoring state (HEAD `593580d`) marked. Any FAIL ⇒ §4 CONDITIONAL branch, never type past it.

| # | blocker (flipping predecessor) | exact command | PASS | state @`593580d` |
|---|---|---|---|---|
| P1 | 286 pump-flip **CODE** landed (**286 CODE seat** — sole flipper, 286flip sheet `056129a`; card stop-1) | `git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/` | ≥1 hit ONLY under `host/input` (zero under `host/gx` = stop-11 class; t9-consolidate §4 row-1) | **0 sites ⇒ CODE-GATED ⇒ seat does NOT start** |
| P2 | T9a landed, walk armed on structure (**T9a seat** `P3-T9A-LAND-1`; card stop-2 stacked-after) | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -cF 'new TAdSelectGameModeGC(tl_01);'` | ==1 (t9-consolidate §3b/§4 row-2) + HG3.290 block present in test | 0 ⇒ T9a unlanded |
| P3 | T9a chain marker (**same T9a landing**) | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -c 'p9_counted_scene_mint(5)'` | expect 0 post-T9a (promoted; 6/21/3 legs stay counted); **1 ⇒ branch B chain marker** | 0 |
| P4 | T6b landed — serial continuity (**T6b seat**; cite-only, command lives in t9-consolidate §4 row-3 — do not duplicate) | run t9-consolidate (`334e77e`) §4 row-3 hg3 truth grep | truth ≥ T6b land 85 (intake 81/82→land 85/86, `7329b6c`+`6c16996` §3a); full serial 95 (T7) /103/104 (T8) /108/109 (T9a) illustrative — receipt grep figure binds | 63 truth/64 label (pre-T3 ⇒ whole serial unlanded) |
| P5 | k4 serial continuity (**T4 seat `P3-T4-SYNTH-1` + T5 seat `P3-T5-CAPTURE-1`**) | §5 block below (source `3818bf5` §1–§2) | k4 at T5 terminal receipt pin ∈ 12–14 envelope; T7/T8/T9a/T9b move k4 ZERO | `gx_title_driver.cpp` ABSENT ⇒ T4/T5 unlanded |
| P6 | 285/286 papers landed (already GREEN; **flipped at** `229ec69`/`056129a`, COMMIT-MAP rows 1–2) | `git merge-base --is-ancestor 229ec69 HEAD && git merge-base --is-ancestor 056129a HEAD` | both YES; n286=8 pinned, ledger C1 CLOSED | YES/YES |
| P7 | v8+v9 batch landed — [post-v8] re-anchor duty on ALL needles (**seat-5 merged v7→v11 batch**; card §5 collision row) | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -c 'W3\|H3'` region reads; seam counter appends line-disjoint vs `:53`; `hg3_trial_test.cpp` NOT in v8 surface (ERRATA-4 §A) ⇒ Δ0 safe | v8 landed ⇒ re-anchor; v9 vi-harness = zero overlap with T9b files | seat-5 running (32 M as-found) |
| P8 | waiver header landed state (law in §7 verbatim) | `git cat-file blob HEAD:build/waivers/pso_assert_waivers.h \| shasum -a 256` | post-v8 = `93f0e5fa…`; `d4382fcd…` = pre-v8 (C6/FLAG — pairs with P7) | `d4382fcd…` (pre-v8) |
| P9 | driver 42 MUST-NOT | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | 42 | 42 |
| P10 | hg3 intake re-grep at seat HEAD (intake-greps-govern; card §3) | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` | label = truth+1; landing = **intake + nT9b (label +1)**, nT9b pinned at THIS receipt (C1/n286 grammar) | 64 label (pre-T3 baseline) |
| P11 | submodule pin | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | matches |
| P12 | needle inventory before typing (audit-3 law; card stop-8) | every typed-old-side re-grepped via `git show HEAD:` — count==1 at cited line; corrected forms `{97}`≥1 / `{95}`==0 / `0x20000000`==0 (`6c16996` §3c) | all count==1 | seat-time |
| P13 | HG3 block-id collision scan (card stop-7) | intake scan vs landed T6b/T7/T8/T9a block ids (285–289 planned rows; 286 = pump-flip rung, never reuse) | no collision | seat-time |

**CONDITIONAL summary:** **GO branch** = P1≥1 + P2==1 + P3==0 + P4/P5 at or above their receipt
pins + P7–P12 green ⇒ type §4 scope as authored. **STOP-branch A (T9a unlanded — current
authoring state):** P2==0 ⇒ seat does NOT type; emit ONE stop-datum commit quoting the failing
greps verbatim (P1/P2/P3), §8 baseline intact, no push (t9-consolidate branch B). **STOP-branch
B (pump code still 0):** P1 fail ⇒ T9b does not start — sole flipper = 286 CODE seat; never
driver-side pump (census stop-5). **PARTIAL-T9a branch:** T9a landed but receipt flags
NOT-seat-ready rows ⇒ re-anchor affected needles from census/t9a-presheet quotes at seat HEAD
(carries card stop-8 grammar). Stacked-after (card stop-2): T8/T9a or their line (T6b/T7, T2/T3,
v7b/v8) unlanded ⇒ same stop-datum route.

## 4. Scope pointers (paste-not-retype; card §1 quotes are verbatim law)

Census §4 T9b row VERBATIM: inputs on walk — nav delay-6/period-1 + wrap-2,
`wait_directions_released` gate golden, confirm mask 4, back mask 2 → state-8 store; note vector
§1 — file `hg3_trial_test.cpp` E, 1 event. Three legs (era re-grepped @pin by card, seat
re-anchors at seat HEAD):
- Scene `TAdSelectGameModeGC::run_task()` `:62-85`: back `test_pressed_buttons_packed(bank, 2)` ‖
  kbd twin → snd `0x52F16` → `open_time_set_scene()` state-8 store via the ALREADY-REAL S11/HG3.277
  host face (`gen_ladder9_trial.py:133`, `hg3_trial_test.cpp:159`, prelude `:66`) — **route, no
  retype**; guide-follow (`cached_mode_value != cursor->selection_index()` → `set_line(1,
  get_localized_text_entry(0x15, i+1))`); confirm-result → mode store 6/7.
- Cursor `TAdSelectCurGC::run_task()` `:125-192`: nav `test_buttons_press_or_repeat`
  `0x10`/`0x20` delay-6 period-1 on `controller_input_state.controllers[0]` ‖ kbd twin; wrap
  0..`entry_count-1` (=2); gate `wait_directions_released` via `test_previous_buttons_remapped`
  (NEW law vs title menu — golden-checked); confirm mask-4 → snd `0x52D01` + `confirmation=1`;
  `pending_command` switch 0..4 inert-on-walk, countable never-fired.
- Note vector: `scene:create(case5), [ray anim ≤32f], snd:0x54100 ×k, guide:line1(0x15,i+1),
  snd:0x52D01, confirm:1, mode:store(6/7), scene:destroy/create` — two-source vs T8 vector.
Never collapse sources: nav = cis `controllers[0]`, back/confirm = `controller_physical_port_bank`
(card stop-3 / census stop-5). Not in scope: no new state machine; T9a's minted M6/7 rows walked
by INPUTS only; draw/pixels = T9c; `TAdStorySelectGC` (mode 4) and any
`TAdSelectGameModeGC_802C4748.*` cite = STOP (card stop-6, naming wall).

## 5. k4 receipt-pin continuity check (source `3818bf5` §1–§2 — figures from RECEIPTS, never paper)

```bash
git show HEAD:docs/p3-t4-synth-1.md | grep -E 'k4|SG-3|golden'   # T4 figure: k4 = 11 or 12 (receipt-pinned at its landing; intake was 0)
git show HEAD:docs/p3-t5-capture-1.md | grep -E 'N=121|anchor|wrap|double-run|golden|k4'  # T5 terminal k4 = T4 figure + 1–2, pinned at T5 receipt
git show HEAD:host/gx/dl/gx_title_driver.cpp | grep -c 'CHECK('  # must EQUAL T5 terminal receipt figure (envelope 12–14); T4/T5 unlanded at authoring ⇒ file ABSENT
```
Law: k4 pinned at T4/T5 receipts (`3818bf5` t45 §1 row-1/§2 branch F: k4 ≠ T4-receipt figure +
1–2 envelope = branch F); T7/T8/T9a/T9b move k4 **ZERO** — any k4 drift = branch F (t9-consolidate
§4 row-4 cite-only; STOP receipt, revert, ERRATA-6 row, never paper over).

## 6. Supply-gate stop (card stop-4 + t9-consolidate §6 — T9c asks NEVER synthesized into T9b)

VERBATIM from card §5 stop-4: supply-gated legs NEVER synthesized into T9b: the T9c +8 delta
(supply-ask §SUPPLY-CURRENT row A-4, `78eacf8`: NEW `f256_player_tex_eng.prs`/
`f256_selectgamen_a_eng.prs`/`f256_ad_eng.prs`/`AdDrawLineTask.prs` + promoted
`f512_midashi_eng.prs`/`f256_ad_pic_2.prs`/`f256_backtext.prs`/`f128_ray.prs`) gates GENUINE
PIXELS = T9c only; `AdDrawLineTask.prs` is the `RelocatedFile` class (0x4800 blob; size+fnv
receipt, NEVER routed through any GVM/GVRT walker — census stop-2/N4). **T9b types zero
pixel/color values.** +8 delta rows stay owner-gated until arrival receipts; G-1 count-9→12
retarget + footage naming-wall settle + a3-fix are T9c's gate set (t9-consolidate §6) — no wake
without those. Guide strings entry-ids only, never fabricated (card stop-5; D-F7-3; census
stop-7); colors under a3 HOLD, `a3-convicted` stamp only.

## 7. Pins / waiver law — VERBATIM from card §4

> MUST NOT MOVE (collision STOP on any):
> - submodule gitlink `8369a016f` (`git ls-tree HEAD` re-verified this turn; only the §8 row-B
>   pin-bump batch moves it, HELD until #432 land-or-die per `0e04f03`).
> - CMPR trio: composite `c5dbc75d…`/**18011 B** · capture `d5ede9bb…`/**29799 B** · canvas
>   `0da56e92…`/**12082 B** (ledger §2 constants; zero gx/dl writes in T9b's file set).
> - Waiver law: landing `93f0e5fa` ONLY, else Scott's explicit OK for any hash move beyond it
>   (supply-ask §SUPPLY-CURRENT row B-7, ERRATA-4 §F). Datum for the seat: committed header @HEAD
>   = `d4382fcd…` (C6/FLAG: pre-seat HEAD governs `d4382fcd`, post-v8 seats grep `93f0e5fa`);
>   never edit the waiver set in a T9b seat.

MAY MOVE rows (card §4): hg3 meter absolute (additive by definition — intake + nT9b at this
receipt); glue regen manifest+fnv (only if gen SRC extends for walk defs — fail-loud re-cert,
ledger §4 legit-move table, disclosed collision detector); `L9S2_*` NEVER; witness/note-vector
rows below T9b's block byte-identical (t9a "T9b inserts its own block after"). Full command set
(trio/L9 fnvs/L9S2_/gitlink/waiver greps) lives in t9-consolidate §5 — run verbatim, any move =
branch D. Zero-move MUST-NOTs also: supply goldens sinbd `0x580CC3F5…`/hyouji_a `0x7818A36A…`/
font `0xBD4DD1C8…` + synth-epi artifact fnvs byte-exact per receipt.

## 8. Battery / meter expectations (post-T9b delta rows; truth=run.sh printf, label=grep)

| meter | intake (seat re-grep governs) | landing | delta |
|---|---|---|---|
| hg3_trial | truth T/label T+1 (serial: T6b 85/86 → T7 95 → T8 103/104 → T9a 108/109 illustrative, cite §3 P4) | intake + nT9b | +nT9b, label +1; nT9b UNPINNED by any sheet — pinned at THIS landing receipt (walk legs + gate golden + canaries; seat types, receipt states grep figure) |
| menu suite | 14/14 printf (file-grep 8 NOT the meter) | 14/14 | Δ0 (R-c law) |
| driver CHECK | 42 | 42 | Δ0 MUST-NOT |
| run.sh | rc=0, 14×`EXIT=0` | same | Δ0 MUST-NOT |
| g9_log cap | 512 (landing-state) | 512 | Δ0 |
| frames | 24/24 · exit 37/37 · settled 25/25 | Δ0 | MUST-NOT |
| k4 | T5 terminal receipt pin (12–14 envelope, §5) | same | ZERO move |
| RB_CANARY_MAX | 12 (R-c final) | 12 | Δ0 |

T9a's G-1..G-3/SM-C1/C2 legs append-only, never re-armed. Post-v8 caveat (card §3): baseline is
RED-AT-LINK without v8 (ERRATA-4 §E) — every Δ0 above reads landing-state-relative.

## 9. Stops (card §5 grammar; any ⇒ STOP that leg, receipt, never paper over)

1. `pso_input_pump_live` flip-assign sites == 0 at seat HEAD ⇒ T9b does not start (sole flipper
   = 286 seat; never driver-side pump).
2. T8/T9a (or their line: T6b/T7, T2/T3, v7b/v8) unlanded at seat ⇒ stacked-after law (t9a
   stop-1 grammar).
3. Source-collapse forbidden (nav cis / back-confirm bank; census stop-5).
4. Supply-gated legs NEVER synthesized (full text §6).
5. Guide strings entry-ids only, never fabricated; colors under a3 HOLD.
6. Any `TAdStorySelectGC` code/naming ⇒ STOP; any `TAdSelectGameModeGC_802C4748.*` cite ⇒ stale
   [post-v5], STOP.
7. HG3 block-id collision at seat (P13).
8. Needle absent/ambiguous vs post-v8 bytes ⇒ STOP that hunk, re-anchor from census/t9a quotes
   at seat HEAD (never edit gates blind).
9. Any §7 pin move, or a byte-green suite drifts ⇒ revert that leg, report.

## 10. Commit spec

- **Own-path list (exactly):** `host/bringup/hg3_trial_test.cpp` (own block after T9a's,
  append-only) · `host/bringup/include/ladder9_trial_prelude.h` + `include/ladder7_run_prelude.h`
  (`run_task` decls) · `host/bringup/hg3_trial_seam.cpp` (counter appends, line-disjoint vs W3/H3
  `:53`) · `host/bringup/gen_ladder9_trial.py` + `ladder9_trial_glue.cpp` **iff** gen SRC extends
  for walk defs (append-only, fail-loud re-cert) · landing-receipt doc `docs/p3-t9b-land-1.md`
  (seat writes; states grep figures per intake-greps-govern). `git add` per-path only — **no -A**.
- **Claims==stat:** message file list == `git show --stat` file list, exactly.
- **Message skeleton:** `P3-T9B-LAND-1 (build seat, 1 event/cap 2, ZERO-BUILD until battery; HEAD
  <sha> verified same-turn at write AND commit step; submodule gitlink 8369a016f ls-tree
  same-turn, checkout untouched): <what typed: scene run_task :62-85 back-mask2→0x52F16→
  open_time_set_scene route + guide-follow + confirm 6/7; cursor run_task :125-192 nav
  0x10/0x20 delay-6/period-1 wrap-2 + wait_directions_released golden + confirm mask-4 0x52D01;
  note vector; nT9b count pinned at receipt>; battery: hg3 intake+nT9b (grep figure), all else Δ0
  per §8; stops honored per §9; disc paths never printed; no -A/amend/push/kanban; Scott Lowry
  identity. Claims==stat: <own-path list>`
- **Forbidden:** push, amend, kanban, touching sibling-owned docs (`p3-t9a-seat-brief-1`,
  `p3-t9-consolidate-1`, `p3-t78-consolidate-1`, `p3-repin-426-*` stay out), reading the dirty
  working tree as source; edits outside §10 list ⇒ card stop-9/branch D.

## 11. HARD CAP

**HARD CAP 45 min seat wall-clock.** At cap: commit PARTIAL — own-path code already typed plus
this brief's unfinished precondition rows explicitly flagged (command + expected vs observed),
stop-datum line citing the blocker; never push, never exceed 2 events, never type blind past cap
(t9-consolidate branch C: T9b typ 1/cap 2).

---
Discipline: zero builds (this doc); submodule untouched @`8369a016f`; committed reads only. All
cited shas `merge-base --is-ancestor` YES same-turn at authoring @`593580d` (`85f0124` `334e77e`
`3818bf5` `78eacf8` `7940732` `6c16996` `f693125` `457a1a7` `5f75f60` `229ec69` `056129a`
`7329b6c` `0e04f03` `2230ba3` `6e4163c` `3370734` `9b7a105` `fe104dc`); `93f0e5fa`/`d4382fcd`
disclosed as waiver-LAW/content values, not repo objects; T9a seat brief NOT landed at authoring
(sibling lane owns it — cited by path only, not waited on). No -A, no amend, no push, no kanban,
no builds; Scott Lowry identity; disc paths never printed; local_assets path-class only.
## 12. DRIFT DISCLOSURE + PARTIAL (commit-step HEAD `88e4c48`)

Write-step HEAD `593580d`; commit-step HEAD re-resolved same-turn `88e4c48` — drift 7 commits incl.
**f82e564 REPIN-V11-SEAT CODE landing** (34 non-docs paths) and 76ec006 T9a brief + 5c9f4db/e5adf7e/
4067bca sibling seat briefs. Two authoring-state rows now SUPERSEDED-BY-DRIFT (P-rows are
dispatch-time re-verify commands under intake-greps-govern; content unaffected): P8 waiver datum @
commit-step HEAD = `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` (v8 landed,
post-v8 state; pre-v8 `d4382fcd` row is stale) and P7 = v8 batch LANDED ⇒ [post-v8] needle
re-anchor is now SEAT-TIME DUE, not pending; vi_branch.mk ABSENT ⇒ v9 leg unlanded, P7 v9-overlap
row = PARTIAL (unverified at cap; verify at seat). T9a brief landed mid-lane (76ec006) — §2 order-6
row now readable read-only at seat; footer "NOT landed" claim reads as of `593580d` only. All cited
shas (incl. `f82e564` `76ec006` `fd16fac`) `merge-base --is-ancestor` YES same-turn @`fd16fac`;
gitlink `8369a016f` ls-tree same-turn, checkout untouched; pump flip-assign 0, case5 arm 0, hg3
label 64, driver 42 re-verified identical @`88e4c48`. HARD CAP hit ⇒ commit PARTIAL with rows
above flagged; no -A, no amend, no push, no kanban, no builds; Scott Lowry identity; disc paths
never printed. Claims==stat: docs/p3-t9b-seat-brief-1.md
