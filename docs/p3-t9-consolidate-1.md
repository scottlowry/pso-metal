# P3-T9-CONSOLIDATE-1 — integrator wake checklists for the T9a then T9b landings (docs only, ZERO-BUILD, authored 2026-12-01 @HEAD `6ede866`)

Run verbatim the moment a `P3-T9A-LAND-1` / `P3-T9B-LAND-1` receipt reports. Queue position: NO
wake-pack (`2230ba3`+`6e4163c`) §8 row for either — chain per t78 `5f75f60` §3 dep-graph
`v8 → 285flip → 286flip → T6b → T7 → T8a → T8b → T8c → T9a → T9b`, T9a self-banked after row 9/10
(intake `f693125` §7, ERRATA-4 §D absolutes-shift grammar), T9b sits immediately after T9a
(`85f0124` §5 queue row). All commands committed-tree reads (`git show`/`git ls-tree`/`git cat-file`/
`git grep HEAD`); working tree never read as source. Authoring baseline re-verified same-turn @`6ede866`
(PRE-land: hg3 truth **63**/label **64**, `g9_log[256]` seam :28, driver **42**, prelude `TTitleMenu`
**0**, run.sh `EXIT=0` **14**, waiver landed `d4382fcd…`, gitlink `8369a016f…`, pump flip-assign sites **0**,
`p9_counted_scene_mint(5)` in gen **0**, probe tuple needle **1**, `0x54100|0x40042309` in gen **0**,
k4: `gx_title_driver.cpp` ABSENT, 13 M as-found; v11 sheet `6ede866` landed = seat-5 TBD now filled).
Stop grammar + commit law `9b7a105`; pattern `docs/p3-t6b-consolidate-1.md` (`6c16996`).

## 1. Outcome branches (both landings; T9a card `f693125`+`457a1a7` §3 stops, T9b `85f0124` §5 stops)

- **A COMMITTED-GREEN** — receipt + §3/§4 all pass ⇒ steps 6–7, run §6 next-wake arm rows.
- **B STOPPED (stop-datum)** — seat cites a failing chain precondition (t9a stop-1: v7/v8/T3/285/286/
  T6b/T7/T8 unlanded; t9b stop-1: `pso_input_pump_live` flip-assign sites ==0 at seat HEAD) ⇒ no push;
  ONE stop-datum commit quoting the failing grep verbatim; §8 baseline intact.
- **C PARTIAL (cap)** — T9a typ 2/cap 3 (+1 re-anchor retry, t9a presheet §5); T9b typ 1/cap 2 (`85f0124`
  §5) ⇒ unfinished rows flagged (cmd + expected vs observed), no push.
- **D MOVED-PIN / FORBIDDEN-FORM** — any §5 pin move (waiver move beyond `93f0e5fa` = Scott's explicit OK
  only, ERRATA-4 §F); OR T9a: any color/pixel value typed, `draw_line_task_data` armed, `AdDrawLineTask.prs`
  routed through a GVM/GVRT walk (t9a stop-5/6; census stop-2/RelocatedFile class), OR synth-epi pair files
  absent at walk time ⇒ **STOP-not-fabricate** (§3a row; regeneration ONLY via doc-fenced synth-epi §4 script
  into `host/bringup/local_assets/` path-class, fourfold NOT-era labeling); OR T9b: nav/back source-collapse
  (nav = cis `controllers[0]`, back/confirm = `controller_physical_port_bank`, stop-3), OR 286 flip armed
  in T9b (sole flipper = 286 seat); OR naming-wall cites in landed diff: `TAdStorySelectGC` /
  `TAdSelectGameModeGC_802C4748` (t9a stop-9; t9b stop-6) ⇒ STOP-census grammar, revert leg, NO PUSH,
  escalate — never re-pin, never retype-blind.
- **E METER MISMATCH** — intake greps govern (ledger §0; ERRATA-4 §D: deltas authoritative, absolutes
  illustrative, receipt states grep figure). Report deltas, re-anchor seat-side, never re-arbitrate on paper.
- **F Δ0-BREAKAGE** — driver ≠42 (C5), menu printf ≠14/14 (R-c law; file-grep 8 NOT the meter), run.sh ≠14,
  g9_log cap ≠512, frames 24/24 · exit 37/37 · settled 25/25 drift, k4 moved vs T4/T5 receipt pins,
  HG3 block-id collision (285-289 planned rows, 286 = pump-flip rung, never reuse) ⇒ STOP receipt, revert,
  ERRATA-6 row (§7 only).

## 2. Claims==stat + race audit (every commit since authoring HEAD)

```bash
for L in $(git log --format='%h' 6ede866..HEAD); do
  echo "== $L: files=$(git show --name-only --format= $L | grep -c .)";
  git log -1 --format=%B $L | grep -oE 'Claims==stat:.*';
done
git show --name-only --format= <T9-landing-sha>   # own-path fence
```
Race-check precedent `fe104dc` (in `9b7a105`) — counts ≠ Claims ⇒ ERRATA stamp citing both lanes, content
intact, amend forbidden. Scope fences: T9a MAY-surface = exactly 5 files (`gen_ladder9_trial.py`,
`include/ladder9_trial_prelude.h`, `include/ladder7_run_prelude.h`, `hg3_trial_seam.cpp`,
`hg3_trial_test.cpp`; `f693125` §2); T9b = `hg3_trial_test.cpp` own block after T9a's + prelude `run_task`
decls + seam counter appends + glue regen fnv iff gen SRC extends (`85f0124` §3 MAY); BOTH: zero edits
`host/input/**`, `host/gx/**`, mk rows, run.sh/preview.sh, waiver set; `ladder9_trial_glue.cpp` fnv MOVE
is the legitimate collision detector (fail-loud drift guard re-cert, disclosed).

## 3. T9a spot-verify (landing-state per `f693125` §1–§3 + presheet `7940732` §2–§3)

```bash
# 3a. structural-walk receipts on the synth-epi pair (path-class dir only, contents never read here):
ls host/bringup/local_assets/epi_*.gvm 2>/dev/null | wc -l            # expect 7 (7 epi_*.gvm)
ls host/bringup/local_assets/*.slices.json 2>/dev/null | wc -l        # expect 7 (sidecars)
ls host/bringup/local_assets/epi_addrawlinetask_synth.prs 2>/dev/null | wc -l   # expect 1
# ANY of the 15 absent at seat time ⇒ branch D STOP-not-fabricate (t9a stop-4): NO substitute bytes in-seat;
# regen ONLY via synth-epi §4 script; receipt must state walk consumed pair + G-1 count-9 roster (era ctor
# order M1..M9 by m_name; M10 registers NOTHING under NULL law).
# 3b. typed-form checks (corrected forms ONLY; struck = branch D):
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF 'game_mode_scene_instance = new TAdSelectGameModeGC(tl_01);'   # ==1 landed case5 arm (era _Scenes.cpp:340-342 form)
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'p9_counted_scene_mint(5)'      # expect 0 post-T9a (promoted; 6/21/3 legs stay counted — if 1, branch B: chain marker)
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cE 'TAdStorySelectGC|802C4748'    # expect 0 (naming wall, stop-9)
git show HEAD:host/bringup/include/ladder7_run_prelude.h | grep -c 'g9_reg_seq\[g9_reg_n++\] = this'   # ==1 H5 seq-hook (T3 ctor-line form extended, not replaced)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_reg_seq'                       # ≥1 (def side of H6 counters)
# 3c. meters (seat+meter+date stamps: intake 63/64 all-seats grep @718b545/`6ede866` 2026-12-01 f693125 §1;
#     T9a land = intake +5 — G-1/G-2/G-3 + SM-C1/SM-C2, H9 retarget adds ZERO):
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('                            # label = truth+1; receipt states grep figure (illustrative serial: T6b land 85/86 @2026-12-01 t6b card 7329b6c; T7 95; T8 terminal 103/104; T9a 108/109 — f693125 §1 + E5 fold, CITE ONLY)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('                              # expect 42 UNMOVED
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1                # expect cap 512
git show HEAD:host/bringup/run.sh | grep -c 'EXIT=0'                                        # expect 14
```
Receipt MUST also state: menu 14/14 printf Δ0, frames 24/24 · 37/37 · settled 25/25, loud-arm roster Δ0
(case5 already non-loud post-T8c; 21 stays 21), H9 witness-retarget disclosed (counted-mint → REAL-ctor,
T3 precedent), G-3 layout const byte-identity `git show 8369a016f` bytes tolerance-zero.

## 4. T9b blocker rows re-verify at post-T9a/T6b state (`85f0124` §2 HOLD + §6 E7; cite-only, verify given)

| blocker row (intake §2/§5) | wake re-verify command | expected GREEN state |
|---|---|---|
| 286 pump-flip CODE landed | `git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/` | ≥1 hit ONLY under `host/input` (zero under `host/gx` = stop-11 class) |
| T9a landed (walk armed on structure) | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -cF 'new TAdSelectGameModeGC(tl_01);'` | ==1 (§3b); HG3.290 block present in test |
| T6b landed (serial continuity, cite-only) | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep 'CHECK(' \| grep -vc '^[[:space:]]*#'` | hg3 truth ≥ T6b land 85 (intake 81/82 → land 85/86, t6b card `7329b6c`+`6c16996` §3a, meter hg3, seat T6b, 2026-12-01); full serial to T9a land 108/109 = illustrative (ERRATA-4 §D/E5) — receipt grep figure binds |
| k4 serial continuity (cite-only) | `git show HEAD:host/gx/dl/gx_title_driver.cpp \| grep -c 'CHECK('` | k4 at T4 receipt pin 11/12 → T5 terminal 12-14 (`3818bf5` t45 rows; meter k4, seats T4/T5, 2026-12-01); T7/T8/T9a/T9b move k4 ZERO — any k4 drift = branch F |
| T8→T9a line landed (285/286 papers) | `git merge-base --is-ancestor 229ec69 HEAD && git merge-base --is-ancestor 056129a HEAD` | both YES (n286=8 pinned, C1 CLOSED) |

T9b landing rows: nT9b UNPINNED — pinned at THIS landing receipt (C1/n286 grammar; label = truth+1).
Typed-form checks: `pso_input_key_report({97},1)` ≥1 / `{95}` ==0 / `0x20000000` ==0 (corrected t6 §7.1
E-1/E-3/E-2 forms, carried via `6c16996` §3c); nav `0x10/0x20` delay-6/period-1 + wrap `entry_count-1` (=2),
`wait_directions_released` gate via `test_previous_buttons_remapped`; confirm mask-4 → snd `0x52D01` +
`confirmation=1`; back mask-2 → state-8 store via landed `open_time_set_scene` (route, no retype);
guide strings entry-ids only, zero pixel/color values (stop-4/5); T9a legs append-only, never re-armed.

## 5. Pins (zero-move; any move = branch D)

```bash
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'   # trio 18011/29799/12082 B: expect 4
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE '40CAE59E|FC6DDD85|0D55D692|652A191B|1228EAD3'   # L9 fnvs: expect 4
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'L9S2_'                    # expect 33 (Δ0)
git ls-tree HEAD -- external/pso-decomp   # expect 160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975
git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256
# expect 93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0 — PRE==POST across T9a/T9b
# (landed with v8's one disclosed commit; ANY other move = Scott's explicit OK, ERRATA-4 §F; @6ede866
# still d4382fcd — post-v8 seats grep 93f0e5fa)
```
Supply goldens sinbd `0x580CC3F5…` / hyouji_a `0x7818A36A…` / font `0xBD4DD1C8…` + synth-epi artifact fnvs
(15 staged files, synth-epi §2 table) byte-exact per receipt.

## 6. Next wake + push / ERRATA-6 / failure branch

- **T9a green ⇒ arm T9b**: re-verify `85f0124` ancestor, run §4 blocker table; verdict grammar verbatim
  "seat_ready: HOLD — every blocker is a queue-line precondition, none era-side"; T9b arms only when the
  §4 rows all stand GREEN; NEVER synthesize T9c +8 supply asks into T9b (stop-4).
- **T9b green ⇒ T9c gate note**: remains gated — 8 supply arrivals (N1–N4 + 4 promotions, census §2),
  footage ask settles naming wall (census §5), a3-fix landed (stop-6/census stop-6); G-1 count-9→12
  retarget is T9c's, pre-authorized (t9a open-Q5). No wake without those.
- **Row-B pointer**: pin bump rides morning-pack §8 row B only (`0e04f03` #432 land-or-die; `2a1b37d`
  tip value) — unchanged by these landings.

```bash
git push origin main                     # branch A ONLY
git ls-remote origin refs/heads/main     # expect == local `git rev-parse HEAD` (public==local)
git status --porcelain | grep -c '^ M'   # failure branch: expect 13 M as-found; altered vs seat's disclosure ⇒ STOP/escalate, never repair
```
ERRATA-6: stamp ONE append-only `## ERRATA-6` section on `docs/p3-meter-ledger-1.md` (own-path,
Claims==stat, shas ancestor-verified same-turn) ONLY on §3–§5 deviation — zero deviation ⇒ no row;
silent absorption forbidden. Downstream absolutes shift by T9a +5 / T9b +nT9b (deltas authoritative).

---
Discipline: zero builds (this doc); submodule untouched @`8369a016f`; committed reads only (`git show HEAD:`);
live sibling `docs/p3-repin-426-9.md`/`docs/p3-td-presheet-1.md`/`docs/p3-instrument-audit-3.md` stayed out
(cited read-only); own-path add exactly `docs/p3-t9-consolidate-1.md`; cited shas ancestor-YES same-turn at
authoring (`f693125` `457a1a7` `85f0124` `5f75f60` `3818bf5` `7940732` `6c16996` `7329b6c` `229ec69`
`056129a` `0e04f03` `fe104dc` `9b7a105` `2230ba3` `3370734` `b591551` `2a1b37d` `6ede866`); `93f0e5fa`
disclosed as waiver-LAW value (landed state; @`6ede866` still `d4382fcd` pre-v8); no -A, no amend, no push
(this doc), no kanban; Scott Lowry identity; disc paths never printed; local_assets path-class only.
Claims==stat: docs/p3-t9-consolidate-1.md

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L12, L129. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
