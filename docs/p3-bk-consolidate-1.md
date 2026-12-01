# P3-BK-CONSOLIDATE-1 — integrator wake checklist for the brand-knob landing (SEAT 6; docs only, ZERO-BUILD, authored 2026-12-01 @HEAD `a28f2e1`)

Run verbatim the moment seat 6 (queue row 6, `docs/p3-bk-seat-brief-1.md` @`731c463`) reports.
All commands are committed-tree reads (`git show` / `git ls-tree` / `git cat-file` / `git grep HEAD`)
— the working tree is never read as source and never written by this checklist (except §5's push).
Authoring-time baseline re-verified same-turn @`a28f2e1` (PRE-land rows 1–5 unlanded: driver CHECK
**42**, menu file-grep CHECK **8**, `:57` = `#define RB_CANARY_MAX 7`, hg3 label **64**, `g9_log[256]`
seam :28, `preview.sh` `GX_LOGO_BRAND` **0**, `int k = 8 + seq_tiles[i][4];` **3**, waiver landed blob
`d4382fcd…`, gitlink `8369a016f…`, run.sh `EXIT=0` **14**, RB_CANARY home = `gx_menu_driver.cpp` sole,
pump-flip refs host/gx **0**; dirty set as found 13 M + 7 untracked (re-verified at commit step `3818bf5`:
mid-lane drift `a28f2e1`→`3818bf5` = sibling docs-only commits, zero code delta — every absolute above
re-counted identical; seat-4 batch STOPPED at datum `62ac249`, lane reverted — rows 1–5 unlanded, this
checklist stays queue-forward).
Stop grammar (`docs/p3-wake-pack-1.md` @`2230ba3`+`e460b59`): precondition mismatch ⇒ no typing, ONE
stop-datum commit citing the failing grep verbatim — landing commit or stop-datum, no third outcome.
Commit law (`docs/p3-race-errata-1.md` @`9b7a105`): explicit pathspec, Claims==stat, never leave staged content.

## 1. Outcome branches

- **A COMMITTED-GREEN** — latest `P3-BRANDKNOB-LAND-1` receipt commit, §3/§4 all Δ0 ⇒ steps 2–6, arm T6a (§6).
- **B STOPPED (stop-datum)** — latest seat row is a datum citing a failing §3 grep of `731c463`
  (P1–P13) ⇒ batch unlanded, do NOT push; verify §8 baseline intact; re-dispatch row 6 per brief §3 FAIL branches.
- **C PARTIAL (40-min cap)** — own-path code typed + unfinished grep rows flagged (grep cmd + expected vs
  observed) + stop-datum line ⇒ treat as STOPPED for push law; no blind typing past cap.
- **D MOVED-PIN** — any §4 pin (trio/L9 fnvs/supply goldens/gitlink) moved by the landing ⇒ STOP-census
  grammar (brief §6.3: disclose, revert, no re-pin, never retype), NO PUSH, wake-pack stop-12 escalate.
- **E ID-SPACE COLLISION** — P10 fails post-land (`RB_CANARY` hit in `gx_logo_driver.cpp`/other; logo SKIPs
  assign ZERO canary ids) ⇒ STOP, escalate (brief §3 P10).
- **F Δ0-BREAKAGE** — driver CHECK ≠42 (stop-7), menu 14/14 broken, fixture/genuine/frames/exit/settled
  denominators moved ⇒ STOP-with-datum to ledger + ERRATA-6 row (§7) — a comment-only diff class may not move meters.

## 2. Claims==stat + race audit (every seat-6 commit since authoring HEAD)

```bash
for L in $(git log --format='%h' a28f2e1..HEAD); do
  echo "== $L: files=$(git show --name-only --format= $L | grep -c .)";
  git log -1 --format=%B $L | grep -oE 'Claims==stat:.*';
done
```
Own-path list = exactly `host/gx/dl/gx_logo_driver.cpp` · `host/gx/preview/preview.sh` ·
`docs/p3-brandknob-land-1.md` (brief §7). Race precedent `fe104dc` (recorded in `9b7a105`): bare-commit sweep
of a sibling's pre-staged index content ⇒ file-count ≠ Claims line ⇒ stamp ERRATA line citing both lanes;
content intact ⇒ no rewrite, amend forbidden. Scope fence (brief §6.7): hunks outside {driver H1–H7 mapped,
preview.sh §3} ⇒ STOP, re-plan.

## 3. Spot-verify (landing-state expectations from `731c463` §3/§5; intake greps govern — ledger §0 law)

```bash
# 3a. driver CHECK == 42 UNMOVED (stop-7; comment-only E2 diff cannot move; naive label CA-A3-1)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('        # expect 42
# 3b. H2/H3 substitutions landed, :1422 S2-internal needle copy NEVER edited
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF 'int k = 8 + seq_tiles[i][4];'   # expect 1 post-land (3 pre-land)
# 3c. battery — cite landing receipt docs/p3-brandknob-land-1.md rows verbatim vs brief §5 table:
#     fixture/genuine 13/13 · 13/13 | frames 24/24 | exit 37/37, non-sega modes 37/37 + 7 SKIPPED lines
#     settled 25/25 ALL brands (sega/st/adx) | menu 14/14 | hg3 Δ0 (67 truth/68 label post-T3) | run.sh rc=0 + 14×EXIT=0
git show HEAD:host/bringup/run.sh | grep -c 'EXIT=0'                  # expect 14 (MUST-NOT move)
# 3d. RB_CANARY ids no collision — gx_menu_driver.cpp SOLE home (P10; logo SKIPs assign zero ids)
git grep -l 'RB_CANARY' HEAD -- 'host/gx'                             # expect sole hit host/gx/dl/gx_menu_driver.cpp
# 3e. GX_LOGO_BRAND three-brand smoke rows (landed text + seat-side shell runs — preview.sh is zero-build):
git show HEAD:host/gx/preview/preview.sh | grep -c 'GX_LOGO_BRAND'    # expect ≥1 (0 pre-land @a28f2e1)
GX_LOGO_BRAND=sega sh host/gx/preview/preview.sh frames-genuine 1     # expect 37/37, 0 SKIPPED (byte-identical default)
GX_LOGO_BRAND=st   sh host/gx/preview/preview.sh frames-genuine 1     # expect 37/37 + 7 loud SKIPPED lines
GX_LOGO_BRAND=adx  sh host/gx/preview/preview.sh frames-genuine 1     # expect 37/37 + 7 loud SKIPPED lines
GX_LOGO_BRAND=bogus sh host/gx/preview/preview.sh frames-genuine 1; echo rc=$?
#   expect rc=2 + stderr `preview: GX_LOGO_BRAND must be sega|st|adx (got bogus)` (sheet §3 fail-closed, exit-2 grammar :40)
#   Settled 25/25-per-brand captures ride GX_FRAMES_SETTLED=1 recipe (sheet §7 = OWNER loop — seat lane must NOT
#   run the §7 capture recipe; st/adx fnvs 0xD3018C25BA766BD6 / 0x00AA24B290CB3926 are capture-confirmation, NOT gates).
```

## 4. Pins zero-move (brief §5/§6 — any move = branch D STOP, never retype)

```bash
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'   # trio rows: expect 4; sizes 18011/29799/12082 B — compare receipt verbatim
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE '40CAE59E|FC6DDD85|0D55D692|652A191B|1228EAD3'   # L9 fnvs C2/G1-pair/H1/F1: expect 4
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'L9S2_'                    # expect 33 (Δ0)
git ls-tree HEAD -- external/pso-decomp                                          # expect 160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975
git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256
# expect 93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0 — STABLE across BK (v8 landed;
# BK edits no waiver file, PRE==POST; any OTHER hash = waiver-law breach ⇒ STOP, only Scott OKs a move — ledger §F)
```
Supply goldens sinbd `0x580CC3F5…` / hyouji_a `0x7818A36A…` byte-exact per receipt (brief §5 row "all §6 pins").

## 5. Push + readback (branch A only)

```bash
git push origin main
git ls-remote origin refs/heads/main    # expect == local `git rev-parse HEAD` (public==local)
```

## 6. Next wake = T6a — `docs/p3-wake-pack-1.md` (`2230ba3`) Seat 7 row, verbatim:

> - **Goal:** pump-link LEG A — `gx_dl.mk` link rows A1–A5 + driver :90 stub A6; T6b is a SEPARATE gated rung, NOT this seat.
> - **Governing:** `docs/p3-t6a-seat-brief-1.md` (`fe104dc` pre-staged content + `9d68c8e` disclosure) over t6 presheet §2a + intake `69aa327` (+§ERRATA-R2).
> - **Arm condition:** rows 1–6 landed — v10 probe green (P3), a3-fix+R-c (P4), T3 hg3 68 label + g9_log 512 (P5/P6), brand-knob `GX_LOGO_BRAND` ≥1 (P8).
> - **Hard cap:** 40 min seat wall-clock → PARTIAL; 1 event typ / cap 2.
> - **Key gate:** Δ0 on hg3 (adds ZERO CHECKs); P12 pump-flip sites under host/gx == 0 at intake; P10 stop-3 duty — verify vs ACTUAL landed diff (sheets lie, diffs don't); P11 mirror trio text-verbatim (line numbers STALE-BY-QUEUE).

Wake led by `docs/p3-t6a-consolidate-1.md` (this lane, sibling doc).

## 7. Ledger ERRATA-6 — stamp ONLY on deviation

Δ0 baseline = brief §5 table + ERRATA-5 (`1420448`): driver **42**, menu file-grep law, hg3 label grammar.
Zero deviation at §3 ⇒ NO ERRATA-6 row (landing-state-relativity: expectations, not receipts). On deviation ⇒
ONE append-only `## ERRATA-6` section to `docs/p3-meter-ledger-1.md`, own-path commit, cited shas
ancestor-verified same-turn, Claims==stat, ERRATA-5 format — silent absorption forbidden.

## 8. Failure branch — baseline intact (STOPPED/PARTIAL/audit RED)

```bash
git status --porcelain | grep -c '^ M'    # @3818bf5 = 13 M (+7 untracked) post stop-datum revert — as-found
git status --porcelain | grep '^??'       # untracked build/** etc. as found; never written, never repaired
```
Dirty set altered vs the seat's own disclosure ⇒ STOP — sibling/seat damage, not this lane's to repair; escalate.

---
Discipline: zero builds (this doc); submodule untouched @`8369a016f`; all counts via `git show HEAD:<path>|grep`
(committed reads; disc never read as source); live sibling `docs/p3-rc-consolidate-1.md` stayed out (cited
read-only); own-path add exactly `docs/p3-bk-consolidate-1.md`; cited shas ancestor-YES same-turn at authoring
(`731c463` `2230ba3` `9b7a105` `fe104dc` `1420448` `69aa327` `2897ed4` `f3fc36a` `5825c2b` `a28f2e1`);
no -A, no amend, no push (this doc), no kanban; Scott Lowry identity; disc paths never printed;
local_assets path-class only. Claims==stat: docs/p3-bk-consolidate-1.md

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L10, L110 (L113 failure-branch recompute). Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
