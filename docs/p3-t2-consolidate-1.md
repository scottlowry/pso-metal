# P3-T2-CONSOLIDATE-1 — integrator wake checklist for the T2 landing (docs only, ZERO-BUILD, authored 2026-12-01 at HEAD `e460b59`)

Run verbatim the moment the T2 FULL seat (`docs/p3-t2-seat-brief-1.md`, `49c7d30`; wake-pack
Seat 4 row `2230ba3`, unchanged per ERRATA `e460b59`) reports. All commands are committed-tree
reads (`git show` / `git ls-tree` / `git cat-file` / `git grep HEAD`) — the working tree is never
read as source, never written here (except §5's push). Queue state at authoring: seat-4
(v7–v10b) still mid-flight — pre-v8 baseline confirmed same-turn (§9). Drift note: dispatch
context said HEAD `a54e79c`; sibling `e460b59` (docs-only wake-pack errata append, +8/-0, zero
code delta) landed mid-lane; every number below re-resolved at `e460b59`.

Governing stop grammar (`docs/p3-wake-pack-1.md` header, `2230ba3`, quoted): *"any precondition
mismatch ⇒ no typing, ONE stop-datum commit citing the failing grep verbatim, revert per
stop-1/stop-3 grammar — landing commit or stop-datum, no third outcome."* Commit law
(`docs/p3-race-errata-1.md`, `9b7a105`): explicit pathspec, Claims==stat, no staged leftovers.

## 1. Outcome branches

```bash
cd ~/Hermes/pso-metal
git rev-parse HEAD                                   # record L
git log --oneline -12 | grep -iE 'P3-T2-SEAT|T2.*SEAT'
```
Let **W** = seat HEAD the receipt's P0 line recorded (loop bound for §2).

- **COMMITTED** — latest T2 row is `P3-T2-SEAT-1`-class landing receipt naming the typed set
  (H1a/H1b §9.2 / H2 / H3a / H3b §9.1 / mk §9.6, §10 SHIFT applied, E1 + E2-synth legs) ⇒
  steps 2–7.
- **STOPPED** — latest T2 row is a **stop-datum** citing a failing §3 grep verbatim (brief §6:
  precondition fail P1–P19 / era-pin move = STOP / synth pair absent = STOP) ⇒ batch UNLANDED:
  do NOT push; verify tree reverted to pre-seat state (datum names it), go to §8 baseline
  intact, then stop. Era-pin moved at seat = escalate — bump is HELD for #432 land-or-die.
- **PARTIAL** (50-min cap) — receipt carries explicit NOT-seat-ready rows ⇒ audit only the
  committed subset in §2–§4, flag remainder for successor seat per t2 §9 retype-to-successor
  grammar (EV-3: T2 types ZERO `TUnk_804EE470` — T3's hunks own that retype; any `TUnk_804EE470`
  text in a T2 commit = STOP).

## 2. Claims==stat audit (every T2 commit since W), incl. race-check

```bash
for L in $(git log --format='%h' W..HEAD); do
  echo "== $L: files=$(git show --name-only --format= $L | grep -c .)";
  git log -1 --format=%B $L | grep -oE 'Claims==stat:.*';
done
```
T2 landing must stat exactly the 5 own-path files of brief §7 (`gen_ladder9_trial.py`,
`include/ladder9_trial_prelude.h`, `hg3_trial_seam.cpp`, `bringup.mk`,
`gen/ladder9_trial_glue.cpp`). Race precedent (`fe104dc`, `docs/p3-race-errata-1.md` `9b7a105`):
claims own-path but stat shows 2 files (sibling's pre-staged index swept) ⇒ content legitimate,
NO amend — stamp ERRATA line citing both lanes.

## 3. Meter + receipt spot-verify (expected values at T2 landing, ERRATA-5 row 4, `1420448`)

```bash
# 3a. hg3_trial — Δ0 across T2 (zero CHECK adds; file byte-identical incl. :118/:395 vectors):
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('                        # LABEL == 64
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'  # TRUTH == 63
# ≠64 on a typed-verbatim landing = collision detector fired (t23 §2) — STOP-census, not meter
# growth. Numbers stated explicitly: hg3 lands 63 truth / 64 label; next rung T3 expects
# 67/68 (+4 per ERRATA-4 §B/ERRATA-3) — T2's Δ0 keeps T3's card on-queue.
# 3b. g9_log 256-marker flip state AFTER T2 (T3-unlanded semantics per `9e69f49` P4 row):
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cF 'g9_log[256]'   # == 1 @:28 — UNFLIPPED by T2
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cF 'g9_log[512]'   # == 0
# 256→512 is T3's H6 legit move ONLY. 512 at T2 wake ⇒ T3 landed first ⇒ queue violation ⇒ STOP+escalate.
# 3c. menu 14/14 stable — printf meter in run.sh ONLY (ledger §0: file grep ≠ menu meter):
git show HEAD:host/bringup/run.sh | grep -c 'EXIT=0'                     # == 14 legs
# receipt shows menu 14/14 + run.sh rc=0 ×14; RB_CANARY_MAX stays 12 (T2 consumes ZERO canary ids):
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'               # shows `#define RB_CANARY_MAX 12`
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF 'A88C5A36'        # ≥ 1 (R-c paste intact)
# 3d. driver 42:
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('           # naive == 42
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('     # call-site == 41 (#define :393)
# 3e. GX_TITLE_SYNTHETIC receipt lines — cite seat receipt VERBATIM, all five legs present:
#   banner  `SYNTHETIC title supply — NOT era art`
#   `T2-S1 supply receipt: [SYNTHETIC]` (fnv1a64, path withheld — path-class names only)
#   `T2-S2 walk receipt: [SYNTHETIC]` with `count 1, bound-by-name 1/21 (expected 1)`
#   walk end == file end
#   G3 two-source fnv vs sidecar golden `0xFC1F1EB79CB71A66` (repo prime `0x100000001B3`),
#   RUNTIME-only compare (F6.1: never a compiled-in hash). Missing leg = not walkable = §6 cannot fire.
# 3f. Δ0 battery per ledger §2 row 4 constants + ERRATA-4 §E (landing-state-relative):
#   logo 13/13 · genuine 13/13 · frames 24/24 · exit 37/37 · settled 25/25 · link 8/8 ·
#   prs 16/16 · ladder7 62 · walk 26 · input 17 · HG2 270 · AV-1 10 — any move = collision STOP.
```

## 4. Pin trio + gitlink + waiver zero-move checks

```bash
git ls-tree HEAD -- external/pso-decomp    # 160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975
git submodule status                       # leading space (no drift), detached
git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256
# expect 93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0 (v8 landed it; d4382fcd
# at T2 wake = v8 NOT landed = queue violation STOP; any OTHER hash = waiver law: Scott's OK only)
# CMPR trio — compare seat receipt lines verbatim (docs/p3-a3-fix-1.md:194 UNMOVED):
#   composite c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb / 18011 B
#   capture   d5ede9bb… / 29799 B
#   canvas    0da56e92… / 12082 B
# also MUST-NOT: L9S2_* census macros · supply goldens sinbd 0x580CC3F5… / hyouji_a 0x7818A36A… /
#   font 0xBD4DD1C8… · hg3_trial_test.cpp byte-identical · RB_CANARY id space zero consumed.
# MAY moves (legit, NOT collisions): gen/ladder9_trial_glue.cpp regen manifest+fnv (AGENTS §2
#   fail-loud re-cert), `gen:` print count +1, seam TU hash, bringup.mk one prereq pair (§9.6).
# EV-4 first-lander flip (T2 owns the def):
git grep -c 'title_scene_instance' HEAD -- host/ | wc -l   # was 0 pre-T2 ⇒ now ≥ 1 file
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF '"tts"'   # was 0 pre-T2 ⇒ now == 1
```

## 5. Push + readback (COMMITTED branch only)

```bash
git push origin main
git ls-remote origin refs/heads/main       # == local `git rev-parse HEAD` (public==local)
```

## 6. FIRST VISIBLE-MILESTONE trigger — owner-facing artifact row

Fires iff T2 landed **and** §3e walk legs prove title chain walkable (S2 walk-end == file end,
bound 1/expected 1). Then NEXT integrator action = owner-facing artifact:

- **Element bindings (post-a3-fix WITNESS column, `docs/p3-era-color-bytework-1.md` §2, `0febdd9`):**
  owner artifact binds WITNESS values verbatim — menu-font[0] (255,255,255,0), [1] (255,255,255,109),
  [2] (255,255,255,182), [4..127] (0,0,0,0); menutext01_e[2] (0,0,0,182), [3] (187,187,187,255),
  [15] (0,0,0,255); hyouji_a[1] (0,119,136,0) SUPPLY-GATED; rows 4/6 pure-white (255,255,255,255)
  polarity-INVARIANT; row 9 menutext01_e[10] = (222,222,222,255) — census EF7B claim CONTRADICTED
  (raw-byte arbiter, fold `2a03046`), never print the census value.
- **Frames plan (`docs/p3-t5-presheet-1.md` §3, `9e937b8`+`de04cca`):** whole-element 640×480
  presents at f=0, 30, 60, 90, 119, 120 (wave anchors + wrap) — no crops, no alpha strips, no
  swatch grids; neutral prompts ("which element is visible where, and does its position change
  between these frames?"); owner word settles ONLY OQ-1 motion set + OQ-5 view_scale.
- **Supply honesty (`docs/p3-supply-ask-1.md` §SUPPLY-CURRENT, `78eacf8`):** staging still
  0/12 era names, no `Title_eng` — era-art acceptance remains STOPPED pending supply row 2;
  synthetic NEVER counts as era art. SYNTHETIC-marked caption per frame: geometry/motion
  era-law typed; PRESS START = synthetic silhouette stand-in; banner/tiles/rings/pulse =
  absent-on-synth.
- **Render command (preview.sh, OUTDIR outside repo — `:59-60` refuses in-repo paths):**
  `title-synth` subject is T4-gated (ABSENT at T2 landing, t5 §1) ⇒ at T2 wake render what
  EXISTS — settled-plate trio: `OUTDIR=/tmp/preview-title-<stamp> GX_FRAMES_SETTLED=1 sh host/gx/preview/preview.sh frames-genuine 1`
  (add `GX_DL_FILTER=linear GX_LOGO_OFF_X=0.3 GX_LOGO_OFF_Y=0.3` / `GX_DL_DEFLICKER=1` legs),
  confirm driver dump PASS/settled lines before sending; attach **MEDIA:**/preview path
  (by-name reference; files stay under `/tmp/preview-<subject>-<stamp>/`, never in repo);
  then push artifact docs per lane law, read back via ls-remote. Full N=121 `title-synth`
  capture fires at T5 per t5 §3.
- Any deviation from this row's cited plan ⇒ ERRATA-6 (§7), never silent absorption.

## 7. Ledger ERRATA-6 — stamp ONLY on deviation

Δ0 baseline = ERRATA-5 (`1420448`) row 4: hg3 63 truth / 64 label, menu 14/14, driver 42, all
§3f constants, trio+gitlink+waiver pinned. Zero deviation ⇒ NO ERRATA-6 row (expectations, not
receipts). On deviation ⇒ append ONE `## ERRATA-6` to `docs/p3-meter-ledger-1.md`: own-path
append-only commit, all cited shas `merge-base --is-ancestor` YES same-turn, ERRATA-5 format.

## 8. Failure branch — baseline intact check (STOPPED or audit RED)

```bash
git status --porcelain | grep -c '^ M'     # expect 13 (v6-baseline dirty, HALT memo intentional)
git status --porcelain | grep '^??'        # untracked build/** as found; never written
```
13-dirty set altered ⇒ STOP — sibling/seat damage, not this lane's to repair; escalate.

## 9. Same-turn verification @`e460b59` (pre-T2 baseline; all flips to §3/§4 expectations ride seat-4→a3-fix→R-c→T2 landings)

gitlink `8369a016f` ls-tree YES · run.sh EXIT=0 grep **14** · driver naive **42**/call-site **41**
(#define :393) · hg3 label **64**/truth **63** · menu file-grep 8 (meter 13/13 pre-R-c; printf law
§0) · `:57` `RB_CANARY_MAX 7` (pre-a3-fix) · waiver HEAD blob `d4382fcd` / worktree `93f0e5fa`
(pre-v8; move expected per `docs/HALT-20261130.md:11`) · `ControllerInputContext *pad` count 1
(v8 unlanded) · `g9_log[256]` == 1 @:28, `[512]` == 0 · dirty 13 · brief P9 SHIFT-ERRATA == 1 ·
P13 `"tts"` == 0 · P18 `title_scene_instance` host files == 0 · preview.sh subjects
`window|dl|menu|logo|logo-genuine|frames-genuine` (no title subject). Ancestor-verified same-turn:
`49c7d30` `3ab54b7` `9e69f49` `1420448` `78eacf8` `0febdd9` `2230ba3` `abb0be2` `9b7a105`
`e460b59` all YES.

---
Discipline: zero builds; submodule untouched @`8369a016f`; all counts via `git show HEAD:<path> |
grep` (committed reads); live sibling lane docs stayed out (cited read-only via git show); disc
paths never printed; local_assets path-class names only; own-path add exactly
docs/p3-t2-consolidate-1.md; no -A, no amend, no push (this doc), no kanban; Scott Lowry
identity. Claims==stat: docs/p3-t2-consolidate-1.md

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L152, L155, L163. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
