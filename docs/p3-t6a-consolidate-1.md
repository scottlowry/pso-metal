# P3-T6A-CONSOLIDATE-1 — integrator wake checklist for the T6a pump-link landing (SEAT 7; docs only, ZERO-BUILD, authored 2026-12-01 @HEAD `a28f2e1`)

Run verbatim the moment seat 7 (queue row 7, `docs/p3-t6a-seat-brief-1.md` @`9d68c8e`, content pre-staged
via `fe104dc`) reports. All commands are committed-tree reads (`git show` / `git ls-tree` / `git cat-file` /
`git grep HEAD`); the working tree is never read as source, never written here (except §5's push). Leg A ONLY —
plumbing: pump made REACHABLE in gx_dl link scope, NOTHING flipped (flag default 0 = dead branch; census
stop-5 no-driver-side-pump stays law). Authoring-time baseline re-verified same-turn @`a28f2e1` (PRE-land:
hg3 label **64**, `g9_log[256]` seam :28, driver CHECK **42**, A6 stub needle
`void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }` count **1**, `gx_dl.mk` INPUT **0** / `title:` **0**,
pump_live refs under host/gx **0**, `L9S2_` **33**, waiver landed `d4382fcd…`, gitlink `8369a016f…`,
bringup.mk trio text present (7-line grep hit), run.sh `EXIT=0` **14**, dirty as found 13 M + 7 untracked;
mid-lane drift `a28f2e1`→`3818bf5` = sibling docs-only, zero code delta — all absolutes re-counted identical
at commit step; seat-4 batch STOPPED at datum `62ac249`, reverted — wake expectations stay queue-forward).
Stop grammar (`docs/p3-wake-pack-1.md` @`2230ba3`+`e460b59`): precondition mismatch ⇒ ONE stop-datum commit
citing the failing grep verbatim — landing or datum, no third outcome. Commit law (`9b7a105`): explicit
pathspec, Claims==stat.

## 1. Outcome branches

- **A COMMITTED-GREEN** — `P3-T6A-LAND-1` receipt, §3/§4 all Δ0 ⇒ steps 2–6, run §6 T6b arm check.
- **B STOPPED (stop-datum)** — seat row cites a failing §3 precondition grep of `9d68c8e` (P1–P14) ⇒ no push;
  §7 baseline intact; re-dispatch per brief FAIL branches.
- **C PARTIAL (40-min cap)** — own-path code + flagged unfinished grep rows (cmd + expected vs observed) +
  stop-datum line ⇒ no push; never type blind past cap.
- **D MOVED-PIN / pump-flip APPEARED** — any §4 pin move OR a `pso_input_pump_live` ASSIGNMENT site under
  host/gx at intake or landing ⇒ census stop-5 violation ⇒ STOP-census grammar, revert leg A (brief §6.1),
  NO PUSH, escalate — never re-pin.
- **E OUT-OF-ORDER** — 285/286 landed inside/before rows (P5 third branch) ⇒ re-baseline absolutes per
  intake stop-8, Δ0 law unaffected, receipt-documented only.
- **F Δ0-BREAKAGE** — hg3 moves off 67/68 (T6a adds ZERO CHECKs), driver ≠42, any byte-green vector drifts ⇒
  STOP receipt revert A6 + ERRATA-6 row (§7 only).

## 2. Claims==stat + race audit (every seat-7 commit since authoring HEAD)

```bash
for L in $(git log --format='%h' a28f2e1..HEAD); do
  echo "== $L: files=$(git show --name-only --format= $L | grep -c .)";
  git log -1 --format=%B $L | grep -oE 'Claims==stat:.*';
done
```
Own-path list = exactly `host/gx/dl/gx_dl.mk` · `host/gx/dl/gx_logo_driver.cpp` · `docs/p3-t6a-land-1.md`
(brief §7). Race-check precedent `fe104dc` (in `9b7a105`) — the very commit that swept THIS brief's staged
content into a sibling's 2-file stat: counts ≠ Claims ⇒ stamp ERRATA citing both lanes, content intact, amend
forbidden. Scope fence (brief §4.3): `gx_menu`:106/`gx_dl`:138 substrates UNlinked, `title:` target NOT
created, `ladder9_trial_glue.cpp` untouched (T6b's), `bringup.mk` mirror-ONLY read (zero hunks),
`vi_branch.mk` never opened, `host/input/**` ZERO edits.

## 3. Spot-verify (landing-state per `9d68c8e` §3/§5; intake greps govern)

```bash
# 3a. hg3 67/68 landing state (P5/P6: T3 landed at wake; T6a adds ZERO CHECKs — Δ0)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('      # expect 68 label (67 truth, ERRATA-3 +4; 64 = T3-unlanded STOP branch)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect cap 512 (256 ⇒ queue drift ⇒ STOP-datum)
# 3b. A1–A6 landed-diff re-check (STOP-3 DUTY, P10: sheets lie, diffs don't — resolve <v8-batch-start> at wake via git log)
git log --name-only <v8-batch-start>..HEAD -- host/gx/dl/gx_dl.mk host/gx/dl/gx_logo_driver.cpp
#   ⇒ ONLY the T6a landing commit (and its own receipt) may name these; any v7–v10 batch commit EDITING either ⇒ branch F/stop-3 re-anchor, disclose
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'BRINGUP   := $(REPO)/host/bringup'   # A1 anchor, count==1 pre+post
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF '$(OUT)/gen: | $(OUT)'                # A2 anchor, count==1
git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'INPUT_OBJS'                           # post-land ≥3 (A1 trio + A2 rule + A3/A4 links); 0 pre-land
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF 'void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }'   # 0 post-land (1 pre) — replaced by pump-gated wrapper
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'pso_input_pump_frame'       # expect 1, ONLY inside `if (pso_input_pump_live)` — kbd twin :91 stays NOTE-ONLY (one-pump law)
# 3c. mirror trio verbatim @bringup.mk (P11 — grep TEXT, line numbers :29-31/:414-415 STALE-BY-QUEUE; tabs are part of the needle)
git show HEAD:host/bringup/bringup.mk | grep -n 'INPUT       := \$(REPO)/host/input'
git show HEAD:host/bringup/bringup.mk | grep -n 'INPUT_OUT   := \$(BUILD_DIR)/input'
git show HEAD:host/bringup/bringup.mk | grep -n 'INPUT_OBJS'
git show HEAD:host/bringup/bringup.mk | grep -n 'no-print-directory -C'
#   landed gx_dl.mk trio lines must match bringup.mk text VERBATIM (stop-7: landed text governs, disclose)
# 3d. ZERO pump-flip sites under host/gx (P12 gate law; intake AND landing)
git grep -n 'pso_input_pump_live' HEAD -- host/gx                    # only hits = A6 wrapper gate-READ in gx_logo_driver.cpp (none pre-land)
git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/   # expect 0 in code — flip CODE = 286 seat ONLY; A6 = READ, never assign (trip = branch D). Repo-wide grep = 3 doc-quote hits (`docs/p3-286flip-1.md` :20/:189, `docs/p3-input-live-1.md` :139) — law is code-scoped.
# 3e. INPUT/title: zero-state (P13 pre → post: INPUT flips = the leg's point; title: NEVER)
git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'title:'                 # expect 0 post-land too (T4's E1 line — never pre-edited)
# 3f. Δ0 meters — cite receipt docs/p3-t6a-land-1.md rows verbatim vs brief §5:
#     driver CHECK 42 · menu 14/14 · logo fixture/genuine 13/13·13/13 · AV-1 10/10 · frames 24/24 · exit 37/37
#     settled 25/25 · link suite 8/8 (link SET grows, TARGETS don't) · ladder7 62 · walk 26 · input 17 · prs 16 · HG2 270
#     flag-0 proof grep: wrapper emits byte-identical l6_note vector (receipt MUST print it) · census §3 row 2 flips to LINKED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('        # expect 42 (A6 = no CHECK)
git show HEAD:host/bringup/run.sh | grep -c 'EXIT=0'                  # expect 14 (MUST-NOT move)
```

## 4. Pins (brief §5 last row — byte-exact, any move = branch D STOP-census)

```bash
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'   # trio 18011/29799/12082 B: expect 4; compare receipt verbatim
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE '40CAE59E|FC6DDD85|0D55D692|652A191B|1228EAD3'   # L9 fnvs: expect 4
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'L9S2_'                    # expect 33 (Δ0 — :495-507 region untouched)
git ls-tree HEAD -- external/pso-decomp                                          # expect 160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975
git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256
# expect 93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0 — PRE==POST across T6a (D8 verify-only;
# waiver moves ONLY as 93f0e5fa, any other hash needs Scott's explicit OK — ledger §F)
```
Supply goldens sinbd `0x580CC3F5…` / hyouji_a `0x7818A36A…` byte-exact per receipt.

## 5. Push + readback (branch A only)

```bash
git push origin main
git ls-remote origin refs/heads/main    # expect == local `git rev-parse HEAD` (public==local)
```

## 6. Next wake = T6b arm check (HOLD re-state; 85f0124 chain)

T6a lands LEG A only — `t6b-intake` (`7329b6c`) §7 verdict row, verbatim: *"**Verdict: HOLD.** … All blockers
are queue-line (v8+v9 seats, T3 seat, 285/286 seats), **none era-side**"*; `85f0124` (same flip-gated chain, T9b
row): *"**seat_ready: HOLD** — every blocker is a queue-line precondition, none era-side"*. Verify blocker rows
post-T6a landing at wake: (i) 3d pump-flip `=1` assignments still **0** under `host/` ⇒ 286-flip CODE seat unlanded —
T6a's A6 is gate-READ, consumed no blocker; (ii) `git log --oneline | grep -iE '286.*FLIP|FLIP.*286'` — no CODE
landing receipt; (iii) T6b's same-file overlaps (`hg3_trial_seam.cpp`, `ladder9_trial_glue/prelude`) settled per
v8 probe-green + regen rows. **One-line re-state: HOLD UNCHANGED** — T6a moves no T6b blocker; T6b stays gated on
286-flip CODE + queue-line seats (`7329b6c` §7 firewall, brief §6.5: leg-B typing anywhere else = scope-fence STOP).

## 7. Failure branch / ERRATA-6

Baseline intact (STOPPED/PARTIAL/audit RED): `git status --porcelain | grep -c '^ M'` — @`3818bf5` = 13 M (+7
untracked) post stop-datum revert, as-found; altered vs seat's own disclosure ⇒ STOP/escalate, never repair. ERRATA-6:
stamp ONE append-only `## ERRATA-6` section on `docs/p3-meter-ledger-1.md` (own-path, Claims==stat, shas
ancestor-verified same-turn) ONLY on §3/§4 deviation — zero deviation ⇒ no row (landing-state-relativity);
silent absorption forbidden. Downstream row: T4 (row 8) post-T6a re-grep duty consumes the receipt's A1–A6
landed line figures + flag-0 proof grep (reconcile B3 — verify present in receipt).

---
Discipline: zero builds (this doc); submodule untouched @`8369a016f`; committed reads only (`git show HEAD:`,
disc never read as source); live sibling `docs/p3-rc-consolidate-1.md` stayed out (cited read-only); own-path add
exactly `docs/p3-t6a-consolidate-1.md`; cited shas ancestor-YES same-turn at authoring (`9d68c8e` `fe104dc`
`731c463` `2230ba3` `9b7a105` `1420448` `69aa327` `7329b6c` `85f0124` `a28f2e1`); no -A, no amend, no push
(this doc), no kanban; Scott Lowry identity; disc paths never printed; local_assets path-class only.
Claims==stat: docs/p3-t6a-consolidate-1.md

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L11, L114. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
