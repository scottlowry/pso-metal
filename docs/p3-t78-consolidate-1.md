# P3-T78-CONSOLIDATE-1 — integrator wake checklists for the T7 then T8a/T8b/T8c landings (docs only, ZERO-BUILD, authored 2026-12-01 @HEAD `c1cfd28`)

Run verbatim the moment a `P3-T7-LAND-1` / `P3-T8A-LAND-1` / `P3-T8B-LAND-1` / `P3-T8C-LAND-1`
receipt reports. Queue position per intake `5f75f60` §3 dep-graph: `v8 → 285flip → 286flip → T6b →
T7 → T8a → T8b → T8c → T9a`; NO wake-pack (`2230ba3`+`6e4163c`) §8 rows for T7/T8x (ERRATA-4 §D
absolutes-shift grammar, reconcile `3370734` R1); **T6a (row 7) is NOT a T7 prereq** — gx_dl link,
walk rides bringup lane (t78 §3, t7 stop-1). All commands committed-tree reads (`git show`/
`git ls-tree`/`git cat-file`/`git grep HEAD`); working tree never read as source. Authoring baseline
re-verified same-turn @`c1cfd28` (PRE-land: hg3 truth **63**/label **64**, g9_log **256** seam :28,
driver **42**, prelude `TTitleMenu` **0**, run.sh **14**, waiver landed `d4382fcd…`, gitlink
`8369a016f…`, pump flip-assign sites **0**, gen fade/nav markers (`handle_cursor_input|
update_title_prompt|TScreenFadeController|"fade"`) **0**, seam snd/fade counters **0**,
`p9_fail_loud_mode_scene` gen rows **4**, `0x54100|0x40042309` gen **0**, k4 ABSENT, 13 M as-found).
Stop grammar + commit law `9b7a105`; pattern `docs/p3-t6b-consolidate-1.md` (`6c16996`).

## 1. Outcome branches (all four landings; stops = t78 `5f75f60` §5 union of t7/t8 §5)

- **A COMMITTED-GREEN** — receipt + §3/§4 pass ⇒ steps 6–7; arm next chain leg per §6.
- **B STOPPED (stop-datum)** — failing dep-graph row (§3 table; stop-1 T6b unlanded ⇒ T7 and all
  T8x do not start, stacked-after law) ⇒ no push; ONE stop-datum commit quoting the failing grep.
- **C PARTIAL** — every leg typ 1/cap 2 (T8c cap +1 re-anchor retry, t78 §2) ⇒ unfinished rows
  flagged (cmd + expected vs observed), no push.
- **D MOVED-PIN / TWIN-TRAP / FLIP-IN-GX** — any §5 pin move (waiver beyond `93f0e5fa` = Scott OK
  only, ERRATA-4 §F); OR a fade twin (`step_fade_opacity_increase/decrease`, global
  `screen_fade_controller`, `init_fadeout_state`, `TScreenFadeController` class :25/:211-245) found
  referenced/sliced by any title-path host leg (t8 stop-8 twin-trap; guard = signature-line anchor
  on `TScreenFadeOut::run_task`, K-3 canary; `MallocLoadFilePrc.cpp:1392-1406` load-phase variant
  mis-slice = stop-9) ⇒ STOP, re-datum; OR pump-flip/dispatch site appears under `host/gx/**`
  (stop-11) ⇒ revert, escalate; OR pmf switch-substitution without era comment + disclosure
  (stop-7).
- **E METER MISMATCH** — intake greps govern (ledger §0): `70 + n286` / `88 + n286` forms in
  `5f75f60` §2 are superseded by E5 fold serial (T7 land **95**, T8a/b/c terminal **103 truth/104
  label** @2026-12-01 card `f693125` §1 meter hg3, corroborated `85f0124` §3) — absolutes
  illustrative, deltas (+10/+3/+3/+2) authoritative, receipt states grep figure; never re-arbitrate
  on paper.
- **F Δ0-BREAKAGE** — driver ≠42, menu printf ≠14/14 (file-grep 8 NOT the meter), run.sh ≠14,
  g9_log cap ≠512, byte-green suites drift (ladder7 62/62, hg3_walk 26/26, hg3_input 17/17, logo/
  frames/AV-1/prs/link, frames 24/24 · 37/37 · settled 25/25), k4 moved vs T4/T5 receipt pins,
  suspension-regime mismatch (stop-5: goldens press post-fade-in-frame-32 either regime — ctor
  suspend `TTitleScene.cpp:342-344` → un-suspend ONLY via `TScreenFadeIn` callback @frame 32,
  `TScreenFadeController.cpp:96-105`; pre-w33 presses inert) ⇒ STOP receipt, revert, ERRATA-6 (§7).

## 2. Claims==stat + race audit (every commit since authoring HEAD)

```bash
for L in $(git log --format='%h' c1cfd28..HEAD); do
  echo "== $L: files=$(git show --name-only --format= $L | grep -c .)";
  git log -1 --format=%B $L | grep -oE 'Claims==stat:.*';
done
git show --name-only --format= <T78-landing-sha>   # own-path fence
```
Race-check precedent `fe104dc` (in `9b7a105`) — counts ≠ Claims ⇒ ERRATA stamp citing both lanes,
content intact, amend forbidden. Scope fence (t78 §2/§4): MAY = 4 bringup-lane files ONLY
(`gen_ladder9_trial.py`, `include/ladder9_trial_prelude.h`, `hg3_trial_seam.cpp`,
`hg3_trial_test.cpp`) + glue fnv MOVE (regen-drift vs v8 step-9 = sequence-only, re-grep own fnv);
MUST-NOT = `host/input/**`, a3-fix files, `L9S2_*`, c5dbc75d trio, gitlink, `run.sh`/`preview.sh`/
`gx_dl.mk`, mk rows, waiver set (grep-not-own), `bringup.mk` prs_fade_glue zone READ-only (v6/v8
seat: same era file `TScreenFadeController.cpp`, line-disjoint :308/:320 vs T8 :60-81),
S11/S12/S13 landed bodies append/extend only, v8 seam needles (`hg3_trial_seam.cpp` W7/W3 + H3@:53;
prelude W2@:105/W4@:129 — line-disjoint, re-anchor at seat HEAD, t78 §6).

## 3. Dep-graph row re-verify (t78 §3; rows GREEN before the leg starts; failing row ⇒ branch B)

| dep row | wake re-verify command | expected GREEN |
|---|---|---|
| v8 landed (baseline links; ERRATA-4 §E) | `git log --oneline -1 --grep 'REPIN-V11-SEAT'` + `git log --oneline -1 -- docs/p3-repin-426-9.md` + receipt run.sh 14/14 | green REPIN-V11-SEAT commit atop sheet `6ede866`; waiver `93f0e5fa` PRE==POST thereafter |
| T3 landed (carriers + cap) | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1`; `git show HEAD:host/bringup/include/ladder9_trial_prelude.h \| grep -c 'TTitleMenu'` | cap 512; `TTitleMenu` ≥1 (cursor/state members ride T3 carrier, t7 L2) |
| 285flip + 286flip CODE landed | `git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/` | ≥1 under `host/input` ONLY; hg3 +n286=8 in serial (papers `229ec69`/`056129a` ancestors re-check same-turn) |
| T6b landed | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -c 'update_title_prompt'` | ≥1 + T6b landed stub/counter blocks present (t7 L1/L2 quote-needles count==1) |
| T6a NOT prereq | — (no command) | row 7 link plumbing only; its landing arms nothing here (t78 §3) |
| leg-to-leg chain | T8a: T7 landed (`grep -c 'handle_cursor_input'` gen ≥1); T8b: T8a's A-2 flags (`start_offline_seq` REAL, `new TScreenFadeOut(tl_fade, queue_destruction_and_cleanup);` ==1); T8c: T8b mode-store legs | stacked-after law; every needle `grep -cF`==1 at seat HEAD else STOP leg, re-anchor (t7 L4 grammar) |

## 4. Typed-form spot-checks (landed text MUST match corrected forms; struck = branch D/F)

```bash
# T7 — nav/confirm dispatch (t7 §1-§3):
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF 'play_sound_effect(0x54100'    # ≥1 (UP+DOWN snd; must_contain guard L1)
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF 'play_sound_effect(0x40042309' # ≥1 (confirm edge snd, TTitleMenu.cpp:77-78)
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'cursor = 3'                     # ≥1 UP wrap; era DOWN wrap form '>= 4' present (C-3 planted '> 4' canary)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF 'pso_input_key_report({97},1)'    # ≥1 — t6 §7.1 E-1/E-3 corrected payload (t7 §1.3 correction duty, folded in same test edit)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF '{95}'                             # expect 0 (mask-4-UNREACHABLE dead payload)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c '0x20000000'                        # expect 0 (E-2 hand-extension slip)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'exit(9)'                           # ≥1 — L3 double-pump canary forked-child grammar (T6 deferral landed)
# T8a — fade ticker + teardown (t8 §1.1/§2 A-*):
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cE 'this->alpha \+= 8\.0f;|this->alpha = 255\.0f;|suspend_update\(\);'   # ≥3 must_contain trio present
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cE 'step_fade_opacity_(increase|decrease)|init_fadeout_state|screen_fade_controller'   # expect 0 — TWIN-TRAP guard (§1D): slices pin TScreenFadeOut::run_task signature line only
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'TScreenFadeOut::run_task'        # ≥1 signature anchor
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cE 'g9_fade_cb|g9_fade_alpha'         # ≥2 counters (A-3)
#   receipt rows to pin: G-1 32-tick golden bytes 8,16,…,248,255 + tick notes exactly 32 + g9_fade_cb==1 +
#   flags&2 from mint / &4==0 through w31; G-2 walk-40 cb==1 no-ticks-after-suspend + one walk:fade-deleted;
#   G-3 teardown vector: qd:fade BEFORE f|=4, three dis:* between f|=4 and children loop, children ≤3 each +NULL.
# T8b — dispatch→pmf→mode store (t8 §1.2/§2 B-*):
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cE 'enter_chg_game_mode|enter_game_mode_change|request_change_game_mode|open_keyboard'   # ≥4 handlers (pmf order 0..3; or desugar fallback ONLY w/ era comment + disclosure — stop-7)
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'MAIN_PHASE_MODEM_CHECK'          # ≥1 (post-v5 enum intake, B-2)
# T8c — counted mints (t8 §1.3/§2 C-*):
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'p9_counted_scene_mint'           # ≥4 arms 5/6/21/3 (T9a intake marker: (5) present here)
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'p9_fail_loud_mode_scene'         # roster note 26→22 loud arms (receipt grep figure; era line retained as trailing comment, L9-1 discipline)
# meters all legs: hg3 +10/+3/+3/+2 from chain landed baseline (seat+meter+date: t78 §2 2026-12-01, receipt
# grep figure binds); driver 42 / menu 14/14 / run.sh 14 / k4 receipt-pin Δ0 per §1F.
```

## 5. Pins (zero-move; any move = branch D)

```bash
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'   # trio 18011/29799/12082 B: expect 4
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE '40CAE59E|FC6DDD85|0D55D692|652A191B|1228EAD3'   # L9 fnvs: expect 4
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'L9S2_'                    # expect 33 (Δ0)
git ls-tree HEAD -- external/pso-decomp   # expect 160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975
git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256
# expect 93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0 — PRE==POST across T7/T8x
# (v8's one disclosed commit; any other move = Scott's explicit OK, ERRATA-4 §F; @c1cfd28 still d4382fcd)
```
Supply goldens sinbd `0x580CC3F5…` / hyouji_a `0x7818A36A…` byte-exact per receipt; color wants typed ZERO
on all four legs (walk-side notes only; fade CLR word-level law-free, tl_fade texel gates HOLD-a3).

## 6. Next wake rows + push / ERRATA-6 / failure branch

- **T7 green ⇒ arm T8a**; **T8a ⇒ T8b**; **T8b ⇒ T8c** — each on its §3 chain row + intake re-grep
  (t78 §2 cards verbatim). **T8c green ⇒ arm T9a** check: `f693125`+`457a1a7` card; synth-walkable with
  NO owner supply (§7.4); landing marker `p9_counted_scene_mint(5)` count==1 REQUIRED; full T9a/T9b wake
  rows pre-typed in `docs/p3-t9-consolidate-1.md`.
- **T5/owner-eyeball pointer**: morning-pack §8 row 10 owner-eyeball + title-plate lane run on the
  SHARED owner-artifact trigger pre-typed in `docs/p3-t45-consolidate-1.md` (`3818bf5`) — frames
  0/30/60/90/119/120 whole-element 640×480 renders via preview.sh, OUTDIR outside repo, owner word
  settles OQ-1/OQ-5 only; T7/T8x never gate on it and add no pixel legs.
- **Row-B pointer**: pin bump = §8 row B only (#432 land-or-die `0e04f03`; tip value `2a1b37d`).

```bash
git push origin main                     # branch A ONLY
git ls-remote origin refs/heads/main     # expect == local `git rev-parse HEAD` (public==local)
git status --porcelain | grep -c '^ M'   # failure branch: expect 13 M as-found; altered vs seat's disclosure ⇒ STOP/escalate, never repair
```
ERRATA-6: stamp ONE append-only `## ERRATA-6` section on `docs/p3-meter-ledger-1.md` (own-path,
Claims==stat, shas ancestor-verified same-turn) ONLY on §3–§5 deviation — zero deviation ⇒ no row;
silent absorption forbidden. Downstream absolutes shift by T7 +10 / T8 +8 (deltas authoritative;
post-v8 re-grep duty already disclosed as seat duty, `5f75f60` §1).

---
Discipline: zero builds (this doc); submodule untouched @`8369a016f`; committed reads only (`git show HEAD:`);
live sibling `docs/p3-repin-426-9.md`/`docs/p3-td-presheet-1.md`/`docs/p3-instrument-audit-3.md` stayed out
(cited read-only); own-path add exactly `docs/p3-t78-consolidate-1.md`; cited shas ancestor-YES same-turn at
authoring (`5f75f60` `f693125` `457a1a7` `85f0124` `7940732` `6c16996` `3818bf5` `6ede866` `c1cfd28`
`229ec69` `056129a` `0e04f03` `2a1b37d` `fe104dc` `9b7a105` `2230ba3` `3370734` `4d1be61` `7329b6c`
`b591551`); `93f0e5fa` disclosed as waiver-LAW value (landed state; @`c1cfd28` still `d4382fcd` pre-v8);
no -A, no amend, no push (this doc), no kanban; Scott Lowry identity; disc paths never printed;
local_assets path-class only.
Claims==stat: docs/p3-t78-consolidate-1.md

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L13, L131. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
