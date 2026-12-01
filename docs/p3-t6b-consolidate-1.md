# P3-T6B-CONSOLIDATE-1 — integrator wake checklist for the T6b pump state-machine landing (LEG B; docs only, ZERO-BUILD, authored 2026-12-01 @HEAD `1cb9743`)

Run verbatim the moment a `P3-T6B-LAND-1` receipt reports. Queue position: NOT in wake-pack (`2230ba3`
+ERRATA rows + SEAT-5 row `6e4163c`) §8/Seat rows 1–9 — **wake-pack has NO T6b row** (reconcile
`3370734` row "T6b … no §8 row" + R1 queue-completeness gap, §8-banked sub-table rows 11+ recommended);
position per morning-pack §1 row 11 + §7.2 rows 10.5/10.6 and ledger §2 row 12 = **after 286flip, before
T7→T8→T9a→T9b** (intake `7329b6c` §6). All commands committed-tree reads (`git show`/`git ls-tree`/
`git cat-file`/`git grep HEAD`); working tree never read as source. Authoring baseline re-verified
same-turn @`1cb9743` (PRE-land: hg3 label **64**/truth 63, `g9_log[256]` seam :28, driver **42**, prelude
`TTitleMenu` **0**, run.sh `EXIT=0` **14**, `docs/p3-repin-426-9.md` ABSENT (seat-5 unlanded), waiver landed
`d4382fcd…`, gitlink `8369a016f…`); wake expectations stay queue-forward per intake §3 grammar. Stop
grammar + commit law `9b7a105` as in `docs/p3-t6a-consolidate-1.md` (`4d1be61`).

## 1. Outcome branches

- **A COMMITTED-GREEN** — `P3-T6B-LAND-1` receipt, §3–§5 all pass ⇒ steps 6–7, run §7 next-wake arms.
- **B STOPPED (stop-datum)** — seat cites a failing intake `7329b6c` §4 precondition grep (stops 1–3) ⇒
  no push; ONE stop-datum commit quoting the failing grep verbatim; §8 baseline intact.
- **C PARTIAL (cap 2 events)** — intake §7 events row: typ 1 / cap 2 (+1 only vector-retarget fix
  iteration, presheet §5); unfinished rows flagged (cmd + expected vs observed) ⇒ no push.
- **D MOVED-PIN / SLIP-FORM / FLIP-IN-GX** — any §5 pin move, OR landed golden typed in a struck form
  ({95} payload or `0x8|0x20000000` word — §3c), OR pump-flip ASSIGNMENT appears under `host/gx/**`
  (intake stop-12 / census stop-5) ⇒ STOP-census grammar, revert leg B, NO PUSH, escalate — never re-pin,
  never retype-blind.
- **E OUT-OF-ORDER / METER MISMATCH** — hg3 intake ≠ 81 truth/82 label (or 285 carrier shape ≠
  rungprep-1 §1 `m_state`/`m_alpha`/`m_close_timer`) ⇒ intake greps govern (ledger §0 law, stop-7):
  report deltas, re-anchor flip leg seat-side (stop-8), never re-arbitrate absolutes on paper.
- **F Δ0-BREAKAGE** — driver ≠42, menu printf ≠14/14, run.sh ≠14, g9_log cap ≠512, capture witness trip
  (`g_walk_root`/`g_walk_cnt`/`LC7_RT13`, `ladder7_seam.cpp:148-155`, stop-11) ⇒ STOP receipt, revert,
  ERRATA-6 row (§8 only).

## 2. Claims==stat + race audit (every commit since authoring HEAD)

```bash
for L in $(git log --format='%h' 1cb9743..HEAD); do
  echo "== $L: files=$(git show --name-only --format= $L | grep -c .)";
  git log -1 --format=%B $L | grep -oE 'Claims==stat:.*';
done
git show --name-only --format= <T6b-landing-sha>   # own-path fence
```
Race-check precedent `fe104dc` (in `9b7a105`) — counts ≠ Claims ⇒ stamp ERRATA citing both lanes, content
intact, amend forbidden. Scope fence (intake §3 MUST-NOT): `host/input/**` ZERO edits (`pso_input.h` face
consumed read-only incl. v8 H4 :69-70 zone); `bringup.mk`/vgens/run.sh/preview.sh UNEDITED; pump flip
never under `host/gx/**`; `ladder9_trial_glue.cpp` fnv moves ONLY iff gen edited (free move = collision
detector, stop-14); MAY surface = `gen_ladder9_trial.py` (slices + must_contain `"state = 1;"` +
`"play_sound_effect(0x52D01"`), `ladder9_trial_prelude.h` (COUNTED externs-comment drop only),
`hg3_trial_seam.cpp` (append `play_sound_effect` + scene/render counted stubs + `g9_snd`),
`hg3_trial_test.cpp` (G-1..G-4 + C-1..C-3 + disclosed HG3.281e/282a retargets), `gx_dl.mk` iff link face
demands.

## 3. Spot-verify (landing-state per intake `7329b6c` §3; deltas authoritative, intake greps govern)

```bash
# 3a. hg3 landing state — post-T6a+T3 chain: intake 81 truth/82 label (63+T3 4+285 6+286 n286=8),
#     T6b land +4 (G-1..G-4; G-2/G-3 may share arms) ⇒ truth 85 / label 86 (illustrative per ERRATA-2/-3)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('        # expect 86 label (85 truth; 64 = T3-unlanded branch-B datum)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # truth count
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect cap 512 (256 ⇒ queue violation)
git show HEAD:host/bringup/include/ladder9_trial_prelude.h | grep -c 'TTitleMenu'   # ≥1 carrier decls (T3-landed; 0 ⇒ branch B)
# 3b. driver 42 UNMOVED + menu meter (printf law — file-grep 8 NOT the meter)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('          # expect 42 (C5/CA-A3-1 MUST NOT)
git show HEAD:host/bringup/run.sh | grep -c 'EXIT=0'                    # expect 14; receipt must show menu 14/14 Δ0, k4 0 (no title driver opens)
# 3c. TYPED-FORM CHECKS — the two slips that killed earlier drafts (t6 §7 errata `b591551`-family E-1/E-3, E-2);
#     landed text MUST match corrected forms; any struck form = branch D.
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF 'pso_input_key_report({97},1)'   # ≥1 — E-1/E-3 corrected G-3 payload (bit 0x4 ↔ code 97, ControllerInput.cpp:33-34)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF '{95}'                          # expect 0 — 95↔0x80 mask-4-UNREACHABLE dead payload (stop-4)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c '0x20000000'                     # expect 0 — E-2 hand-extension slip form (stop-5)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF '0x8'                           # ≥1 — pack_button_mask(8)=0x8 ALONE (pad path, `:669-671` machine-verified); all_direction_mask(4)=0x4 single bit
#     7.3 press-window law: receipt MUST state goldens press post-fade-in-frame-32 (ceil(255/8); ctor
#     suspend :342-344 → TScreenFadeIn callback :365 un-suspends :248-254); pre-w33 presses = inert = stop-6.
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'play_sound_effect'   # ≥1 counted stub + g9_snd; G-3 saw 0x52D01 exactly once (R-E law)
```

## 4. Zero-pump-flip-outside-285/286 + mirror trio state

```bash
git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/    # hits ONLY under host/input (286 seat code); ZERO under host/gx (stop-12 trip = branch D)
git grep -n 'pso_input_pump_live' HEAD -- host/gx            # gate-READs only (T6a A6 wrapper + any leg-B reads); no assignments
# mirror trio: T6b must leave the T6a-landed mirror state byte-consistent (bringup.mk text VERBATIM, tabs included)
git show HEAD:host/bringup/bringup.mk | grep -n 'INPUT       := \$(REPO)/host/input'
git show HEAD:host/bringup/bringup.mk | grep -n 'INPUT_OUT   := \$(BUILD_DIR)/input'
git show HEAD:host/bringup/bringup.mk | grep -n 'INPUT_OBJS'
git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'INPUT_OBJS'     # ≥3 and unchanged by T6b unless link face demanded a row (intake §3 MAY; disclose diff)
```

## 5. Pins (zero-move; any move = branch D)

```bash
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'   # trio 18011/29799/12082 B: expect 4
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE '40CAE59E|FC6DDD85|0D55D692|652A191B|1228EAD3'   # L9 fnvs: expect 4
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'L9S2_'                    # expect 33 (Δ0)
git ls-tree HEAD -- external/pso-decomp   # expect 160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975
git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256
# expect 93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0 — PRE==POST across T6b (landed
# with v8's one disclosed commit; ANY other move = Scott's explicit OK, ERRATA-4 §F)
```
Supply goldens sinbd `0x580CC3F5…` / hyouji_a `0x7818A36A…` byte-exact per receipt.

## 6. T6b BLOCKER RE-STATE (intake `7329b6c` §7 HOLD rows; satisfied-by-then-landed rungs)

At wake, re-verify each HOLD row; T6b un-arms only when all four stand GREEN:

| intake §7 blocker row | satisfying rung | wake re-verify command |
|---|---|---|
| v8+v9 code unlanded (probe-red baseline §E) | seat-5 merged v7→v11 landing (`6e4163c` row) | `git log --oneline -1 --grep 'REPIN-V11-SEAT'` non-empty + `git log --oneline -1 -- docs/p3-repin-426-9.md` fills TBD + probe-green/run.sh 14/14 in receipt msg |
| T3 unlanded (carrier absent, g9_log 256) | wake-pack Seat 5 T3 row (`abb0be2`+`9e69f49`) | §3a rows: cap 512, hg3 ≥67/68, `TTitleMenu` ≥1 |
| 285flip code unlanded | flip seat between rows 9 and 11 (morning-pack §7.2 10.5) | hg3 intake arithmetic +6 reached; carrier shape per rungprep-1 §1 (stop-8 branch E) |
| 286flip code unlanded (zero flip-assign sites) | flip seat §7.2 10.6 | §4 first grep ≥1 hit under `host/input`, hg3 +n286=8 (paper `056129a`/`229ec69` ancestors re-check same-turn) |

**Residual blockers named at wake:** any row still RED ⇒ branch B (stops 1/2/3: "does not start") — T6b
consumes no rung by itself; T6a (row 7) landing moves NONE of these rows (leg A = link plumbing; t78 §3:
chain `285→286→T6b→T7`, T6a not on it). Law-free leg (landplan stop-3); OQ4 `TMainTask::run_task`
(`TObject.cpp:280`) path-read = seat duty at typing time (stop-13).

## 7. Next wake = T7/T8 + T9b arm check

- **T7/T8 (`5f75f60`)**: T6b landing satisfies T7's hard prereq (t78 §3 dep-graph: `285→286→T6b→T7→T8a→
  T8b→T8c`); arm condition as of now = HOLD, banked after §8 row 10, no §8 row (ERRATA-4 §D grammar).
  On GREEN branch A, arm T7: `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('` == 85/86
  state + T7 card delta +10 intake; §7.3 window carries to T7 goldens (post-w33 either regime).
- **T9b (`85f0124`)**: `seat_ready: HOLD — every blocker is a queue-line precondition, none era-side`
  (verbatim); T6b landing discharges one link on its chain (post-T9a successor); re-verify `85f0124`
  ancestor + row-11 collision note at that wake; NEVER synthesize T9c +8 asks into T9b.
- **Pointer note (wake-pack gap):** wake-pack §8/8-ERRATA lacks T6b/T7/T8/T9a/T9b rows — recorded as
  reconcile `3370734` R1 (recommend appended §8-banked sub-table rows 11+); this checklist + intake §6
  govern T6b queue position until the fold lands.

## 8. Push / ERRATA-6 / failure branch

```bash
git push origin main                     # branch A ONLY
git ls-remote origin refs/heads/main     # expect == local `git rev-parse HEAD` (public==local)
git status --porcelain | grep -c '^ M'   # failure branch: expect 13 M as-found (+untracked build dirs); altered vs seat's disclosure ⇒ STOP/escalate, never repair
```
ERRATA-6: stamp ONE append-only `## ERRATA-6` section on `docs/p3-meter-ledger-1.md` (own-path,
Claims==stat, shas ancestor-verified same-turn) ONLY on §3–§5 deviation — zero deviation ⇒ no row;
silent absorption forbidden. Downstream: post-landing, T7/T8/T9a/T9b intake absolutes shift by T6b's +4
(deltas authoritative; post-v8 re-grep duty already disclosed as seat duty, intake §3).

---
Discipline: zero builds (this doc); submodule untouched @`8369a016f`; committed reads only (`git show HEAD:`);
live sibling `docs/p3-repin-426-9.md`/`docs/p3-td-presheet-1.md`/`docs/p3-instrument-audit-3.md` stayed out
(cited read-only); own-path add exactly `docs/p3-t6b-consolidate-1.md`; cited shas ancestor-YES same-turn at
authoring (`7329b6c` `4d1be61` `2230ba3` `6e4163c` `1cb9743` `85f0124` `5f75f60` `3370734` `69aa327` `f693125`
`229ec69` `056129a` `e460b59` `1420448` `b591551` `9b7a105` `dd560ff` `abb0be2` `9e69f49`); `93f0e5fa`
disclosed as waiver-LAW value (landed state; @`1cb9743` still `d4382fcd` pre-v8); no -A, no amend, no push
(this doc), no kanban; Scott Lowry identity; disc paths never printed; local_assets path-class only.
Claims==stat: docs/p3-t6b-consolidate-1.md

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L133. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
