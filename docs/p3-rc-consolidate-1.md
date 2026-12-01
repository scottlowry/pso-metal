# P3-RC-CONSOLIDATE-1 — integrator checklist for the R-c landing wake (SEAT 3, after a3-fix; ZERO-BUILD, pre-typed 2026-12-01)

Governing: `docs/p3-rc-seat-brief-1.md` (`6c4dbda`) §3/§5/§6/§7 · `docs/p3-rc-retype-1.md` §8 (SOLE R-c authority, `596a5d0`) · `docs/p3-rc-intake-1.md` (`022845b`) §1/§2/§3 · `docs/p3-a3-fix-1.md` (`4666f92`) §2c/§7 · `docs/p3-a3fix-intake-1.md` (`dd560ff`) §2 · `docs/p3-wake-pack-1.md` (`2230ba3` + ERRATA sibling `e460b59` — its own text: "R-c/T2/T3/BK/T6a/T4/T5 NO CHANGE") Seat 4 row · commit law `9b7a105` · meter law ledger §0 + ERRATA-4 §C/§D + ERRATA-5 (`1420448`).
Cites verified same-turn: `git merge-base --is-ancestor <sha> HEAD` = YES for `6c4dbda dd560ff 2230ba3 e460b59 9b7a105 1420448 49c7d30 596a5d0 022845b 4666f92 ca63288 fe104dc c620ec4 2897ed4 9d9901e 3ab54b7 5721795 5913b8b a54e79c 807c1c5`. `93f0e5fa` is the waiver-LAW header value (brief §6 stop-3), NOT a repo object — never ancestor-claim it.
Pre-seat baseline re-resolved same-turn at HEAD `e460b59` (e460b59 = wake-pack docs append-only, zero code delta): driver CHECK **42** / **1780** L / md5 **c91647d2a435c2e7e5f7f9d2dcfefd07** · menu `:57` `#define RB_CANARY_MAX 7` · menu **453** L · `spawn_canary(` grep **8** · `A88C5A36FCE92E31` **0** · `oldpol` **0** · `0.4964` **0** · hg3 **64** · run.sh `EXIT=0` **14** · trio grep **4** · L9 fnv grep **4** · gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` · waiver landed blob `d4382fcd0659357f…` · 13 dirty v6 files. **Pre-typed while seat-4/a3-fix still in flight:** at the actual R-c wake these intake values must read post-a3-fix state (P1–P3 landed, `:57`=8, `oldpol`≥1, `0.4964`≥1, waiver `93f0e5fa…`) per hard order rc-retype §8.5 — a3-fix BEFORE R-c, R-c lands final 12. Ledger §2 row 3 / §5 card "11→12" is the stale figure: ERRATA-4 §C governs (7→8 by a3-fix, **8→12** by R-c).

## 1. Outcome branches (read the seat receipt at live HEAD, route exactly one)

| # | Wake condition | Action |
|---|---|---|
| A | `P3-RC-RESEAT-1` landing receipt (brief §7 skeleton) green: menu **14/14** printf, `RB_CANARY_MAX 12`, §3 zero-pin all hold, §4 witness-law consistent, all other legs Δ0 | §6 push + ls-remote → §5 T2 wake |
| B | Seat emitted a STOP-DATUM commit (P4–P7 STOP-branch: a3-fix not landed ⇒ §8.5 hard order) | NO PUSH; process per wake-pack header stop grammar (stop-datum cites failing grep verbatim); re-wake a3-fix lane, not R-c |
| C | PARTIAL at 25-min cap (brief §8: own-path code typed + flagged grep rows) | NO PUSH; re-dispatch seat to finish battery legs or land datum; cap-2 event budget governs |
| D | Any §3 pin moved WITHOUT sheet declaration in the landing receipt | **STOP-census, NOT push** (brief stop-8; census grammar §3 note below) |
| E | Order break: `RB_CANARY_MAX 11` or `12` without E1 state (`:57`≠8 at intake, id 8 ≠ CA-A3-2 ⇒ brief stop-7), or `A88C5A36FCE92E31` already ≥1 at seat intake (P8 FAIL ⇒ R-c landed FIRST by a rogue lane) | NO PUSH; escalate to Scott — generation conflict, never reuse a slot |
| F | Δ0 breakage outside the menu leg: driver ≠42, hg3 ≠64, any logo/frames/link/§2-constant move, alpha MISMATCH got α=255 vs want α<255 (stop-6), dead-value bleed ≠ §8.1/§2c paste (stop-5), edits outside own-path fence (stop-10) | NO PUSH; STOP-with-datum to ledger; ERRATA-6 (§7) before anything rides forward |

## 2. Claims==stat audit (every seat-3 commit since wake HEAD), incl. race-check

```bash
cd ~/Hermes/pso-metal
git rev-parse HEAD                                              # landing HEAD <L>; record
git log --oneline | grep -m1 -iE 'P3-RC-RESEAT'                 # A-gate: landing receipt present
for c in $(git log --format='%h' <WAKE-HEAD>..HEAD); do
  echo "== $c: files=$(git show --name-only --format= $c | grep -c .)";
  git log -1 --format=%B $c | grep -oE 'Claims==stat:.*';
done
```

Own-path expectation (brief §7, exactly 4): `host/gx/dl/gx_menu_driver.cpp` · `host/gx/dl/gx_menu_dl.h` · `host/gx/preview/preview.sh` · `docs/p3-rc-reseat-1.md`. Any file outside ⇒ stop-10 scope fence ⇒ branch F. Race-check precedent (`fe104dc`, `docs/p3-race-errata-1.md` `9b7a105`): stat shows files Claims doesn't list = shared-index sweep — both may be legitimate; stamp ERRATA line citing both lanes; amend forbidden.

## 3. Spot-verify — commands copied from `6c4dbda` §3 rows + §5 battery table (run at live landing HEAD same-turn)

```bash
# 3a. MENU 14/14 — FIRST LANDING OF THE +1 (meter truth = run.sh printf on the seat receipt,
#     §0 law: file grep != menu meter). Receipt must print menu 14/14; greps are proxies:
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF 'A88C5A36FCE92E31'   # expect 1 (two-source
#   chrome-page fnv CHECK = the +1; >=2 or 0 => branch F/E)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF '#define RB_CANARY_MAX 12'  # expect 1 (GO-4)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'spawn_canary('       # expect 13 (9 post-E1 +4)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF 'got[32]'            # >=1 (@:195/:196 flip from got[16])
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF 'tris==50'           # 1 (stats rewrite row:
#   vtxdesc==3 && dl_calls==3 && tris==50 && verts==100 && frames 1 — rewrite, NOT a new leg)
git show HEAD:host/gx/dl/gx_menu_dl.h | grep -cE 'LISTC 392u|LISTD 104u'    # expect 2 (:47 macro band)
#   bogus-id leg: receipt printf 13 => rc=2 (data-driven via :350-352 default; was 8=>rc=2)
# 3b. driver 42 (MUST-NOT, P9/§5):
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('  # expect 42 — R-c has ZERO hunks in this file
git show HEAD:host/gx/dl/gx_logo_driver.cpp | wc -l             # 1787 post-E2 (1780 +7 comment); ≠1787 => re-anchor cites
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('  # expect 64 label (63 truth) — Δ0
# 3c. logo/frames/link + §2-constants Δ0 rows (read off the seat receipt printf legs; any
#     non-menu move = collision STOP per §5 table): fixture 13/13 · genuine 13/13 · era regime
#     13/13 · frames 24/24 · exit 37/37 · settled 25/25 · L7-P4 green (post-E2 band, ledger C8) ·
#     run.sh rc=0 EXIT=0 x14 MUST-NOT · link 8 · prs 16 · ladder7 62 · walk 26 · input 17 ·
#     HG2 270 · AV-1 10 · ladder6 18
git show HEAD:host/bringup/run.sh | grep -c 'EXIT=0'            # expect 14
# 3d. Zero-pin collision checks (brief stop-8 MUST-NOT; moved sha without declaration = branch D):
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'   # expect >=3 (4 @HEAD)
git show HEAD:docs/p2-seq9-datum-1.md | sed -n '161,163p'       # trio verbatim: composite
#   c5dbc75d…/18011 B · capture d5ede9bb…/29799 B · canvas 0da56e92…/12082 B — compare seat-receipt lines
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE '40CAE59E|FC6DDD85|0D55D692|652A191B|1228EAD3'  # L9 fnvs: 4
#   + supply goldens sinbd 580CC3F5… / hyouji_a 7818A36A… / font BD4DD1C8… · tile-index fnvs incl 07D11B37ABDE67B6
git ls-tree HEAD external/pso-decomp                             # expect 8369a016f5f2ca900945c77e2c43a31989e13975
git submodule status                                             # leading space (no drift)
git show HEAD:host/bringup/waiver-header.sha256 | head -c 16     # expect 93f0e5fa — STABLE: R-c
#   does not move it (stop-3: waiver moves ONLY as 93f0e5fa; any other hash = Scott explicit OK)
git show <L> --stat | grep -E 'host/|docs/'                      # surface == §2 own-path 4 only
```

Branch-D census grammar: moved pin undeclared ⇒ zero-build census card byte-adjudicating each value against datum §7 + supply goldens; public frozen at last-good until resolved. Declared moves allowed ONLY from §8.1 paste rows / intake §2 MAY (anchor retypes, `got[32]`, 24-cell roster, canaries 9–12, stats rewrite, preview ONE hunk `:185-193` — cite-shift post-E1/E2, needle-not-line).

## 4. V-bitrep witness-law landed check (law cited, not restated)

Post-a3-fix polarity of `gxh_rgb5a3_rgba8` must be CONSISTENT IN R-c's outputs — witness rows: `dd560ff` §2 (MUST-NOT le5a3 old-polarity bodies pinned; MAY decode-anchor bank `40A37C89BD9DC619` / box `8A580ADF570EF35B` / page `A88C5A36FCE92E31`, `0xA40000FF`→`0x000000B6`, `0x000000FF`→`0x00000000`) + `6c4dbda` §4.1 (§8.1 V-bitrep tables pasted verbatim from a3-fix §2; C1 carry cell PACK `0x00778800`; teeth CA-R1 (0,17,17)≠(0,238,255), CA-R2 (0,51,51)≠(156,189,189)) + §2 read-list row 11 (ERRATA-4 §C final-12 grammar).

```bash
git show HEAD:host/gx/dl/gx_logo_clut.h | sed -n '249,250p'      # oldpol bodies intact post-E1 (read-only
#   consumer for R-c — clut gets ZERO R-c hunks; bare gxh_rgb5a3_rgba8( here => E1 broken upstream)
git grep -c rgb5a3_rgba8_oldpol HEAD -- host/ || echo 0          # >=3 at a3-fix landing => unchanged at R-c landing
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF '0x00778800'  # >=1 (C1 carry paste present) — any §1
#   typed-new ≠ §8.1/§2c paste = dead-value bleed stop-5 => halt, no recompute, branch F
```

## 5. Next wake — T2 FULL — `docs/p3-wake-pack-1.md` (`2230ba3`, ERRATA sibling `e460b59` leaves this row NO CHANGE) Seat 4, verbatim:

> - **Goal:** T2 seat — EV-4 `title_scene_instance` def-add + synth title receipts (GX_TITLE_SYNTHETIC banner legs, fnv two-source `0xFC1F1EB79CB71A66` repo-prime).
> - **Governing:** `docs/p3-t2-seat-brief-1.md` (`49c7d30`) over `docs/p3-t2-presheet-1.md` §9+§10 (SOLE T2 authority).
> - **Arm condition:** R-c landed (`RB_CANARY_MAX 12` ==1, A88C5A36 paste proxy ≥1) + synth pair present on disk (ABSENT ⇒ STOP, never fabricate).
> - **Hard cap:** 50 min seat wall-clock → PARTIAL with NOT-seat-ready rows; typ 2 / cap 4 (t2 §9.7 supersedes §8 row-4 2/3).
> - **Key gate:** banner/S1/S2/bound-1/walk-end receipt legs + two-source fnv; g9_log[256]==1 T3-unlanded marker; NEW stop: era-pin move at seat = STOP.

Dispatch on branch A = `docs/p3-t2-seat-brief-1.md` (`49c7d30`) verbatim, one-build-seat-at-a-time law (wake-pack header); arm greps above §3a already produce `RB_CANARY_MAX 12`==1 and `A88C5A36`≥1.

## 6. Push + ls-remote (branch A ONLY — after §2 audit, §3 all-hold, §4 consistent, §7 settled)

```bash
cd ~/Hermes/pso-metal
git log --oneline -3                                             # landing receipt atop wake HEAD, Claims==stat
git status --porcelain -- host/ | grep -v '^??'                  # ONLY the known 13-file v6 dirty set; no new dirt
git push origin main
git ls-remote origin refs/heads/main                             # MUST equal `git rev-parse HEAD` — public==local
```

## 7. ERRATA-6 rule — append ONLY on Δ0 deviation

`docs/p3-meter-ledger-1.md` latest errata = ERRATA-5 (`1420448`). R-c's DECLARED deltas (§5 table + ERRATA-4 §C): menu 13→14, `RB_CANARY_MAX` 8→12, spawn +4, got[32]/24-cell roster, stats rewrite, bogus-id leg data-driven 13, preview ONE hunk. Anything ELSE deviates from the Δ0 rows in §3 ⇒ append ONE `## ERRATA-6` section to `docs/p3-meter-ledger-1.md` (own-path, append-only, ERRATA-5 format, cited shas ancestor-verified same-turn, Claims==stat). All Δ0 clean ⇒ NO ERRATA-6 row — silent absorption forbidden; also fold stale "11→12" (ledger §2 row 3 / §5 card) into that same append if a row is stamped.

## 8. Failure branch — baseline intact check (STOPPED / PARTIAL / audit RED)

```bash
git status --porcelain | grep -c '^ M'                           # expect 13 (v6-baseline set, HALT memo)
git status --porcelain | grep '^??'                              # untracked build/** as found; never written
```
13-dirty altered ⇒ STOP — sibling/seat damage, escalate; never repair from this lane.

Discipline (this lane): zero builds; committed reads via `git show HEAD:` only; working tree never read as source; submodule untouched @`8369a016f`; live sibling docs (`p3-wake-pack-1` — ERRATA already landed as `e460b59`, `p3-seat4-consolidate-1`, `p3-a3fix-consolidate-1`, `p3-probe3-audit-1`, `p3-closure-recheck-1`) stayed out (cited read-only); own-path add exactly 1 file; no -A, no amend, no push, no kanban; Scott Lowry identity; disc paths never printed; local_assets path-class only.
*Claims==stat: docs/p3-rc-consolidate-1.md*

**1b drift disclosure (append-only, own-path):** content commit `a875759` message claimed HEAD `e460b59` at commit step; HEAD had moved mid-lane to `c4024e3` (sibling docs-only P3-T2-CONSOLIDATE-1, single-file docs diff, zero code delta). Re-verified at `a875759` same-turn: driver CHECK 42 / md5 c91647d2a435c2e7e5f7f9d2dcfefd07 / 1780 L, menu `:57` RB_CANARY_MAX 7, waiver landed blob d4382fcd, gitlink 8369a016f — every expectation in this doc stands unchanged; no push, no amend; Scott Lowry identity.

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L5, L98, L113. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
