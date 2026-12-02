# P3-MKFIX-CARD-1 — bringup.mk stale-count comment pre-typed fix card (docs only, ZERO-BUILD, pre-type — DO NOT APPLY from this lane)

**NEVER apply this fix without `run.sh` rc=0 in the same run** — `host/bringup/bringup.mk` is a
build file (comment-only ⇒ zero compile impact, but seat law demands the battery anyway at that
seat's existing event). This card PRE-TYPES the fix for the owning seat; it does not apply it.

Trigger: `docs/p3-waiver-audit-1.md` §3 flag (landed `930b86c`, ancestor-of-HEAD YES same-turn):
`host/bringup/bringup.mk:65-66` comment says "99 ILP32-targeted LAYOUT_ASSERT waivers + keep-flags"
while disk truth is `waived=2924 types=1549` (`git show HEAD:build/waivers/waiver-status.txt`).
The audit flagged it as **flag-for-the-stamp-lane-awareness, NOT a (b) row** — the fix belongs at a
seat event, not a paper lane (code-adjacent file). Hence: pre-type, do not apply.

## 1. Current lines (committed read, `git show HEAD:host/bringup/bringup.mk` @ `3ca51a3`)

Lines 63–68 (the comment block), stale wording on :65-66:

```
63:# Waiver discipline (P2-Y adjustment, deviation D8): build/** is integrator-
64:# owned with a staged waiver-stitch pending — gen_waivers.py must NOT run
65:# from this lane. The committed build/waivers/pso_assert_waivers.h (99
66:# ILP32-targeted LAYOUT_ASSERT waivers + keep-flags) is force-included
67:# AS-IS via COMMON -include; this stamp now only VERIFIED-gates it
68:# (fail-closed if the committed header changed from the integrator-approved sha).
```

## 2. Stale → truth

| claim | old (committed) | truth (disk, same-turn) |
|---|---|---|
| waived LAYOUT_ASSERT count | `99` | **2924** (`build/waivers/waiver-status.txt`: `ACTIVE waived=2924 types=1549`; generated header STATE line: `2924 waived LAYOUT_ASSERT(s) over 1549 RUNTIME-WAIVE type(s), 544 keep-flags`) |
| RUNTIME-WAIVE types | not stated | **1549** |
| keep-flags | unstated | 544 (header STATE line — optional figure, see §4) |

- Era phrase `ILP32-targeted` and `+ keep-flags` are era-accurate (not flagged by the audit; the
  waivers are the era ILP32-targeted LAYOUT_ASSERTs and the header does carry keep-flags). Do not
  "fix" them away.
- Do NOT edit the generated header or re-pin anything — `build/waivers/pso_assert_waivers.h` is
  GENERATED (`build/gen_waivers.py`), `host/bringup/waiver-header.sha256` (the law) and the
  header sha MUST NOT move (`93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`,
  re-verified same-turn). This card touches the hand-written comment ONLY.

## 3. Proposed ONE-FOR-ONE comment substitutions (lines 65–66 only, same line count, zero net drift)

| line | old (verbatim) | new (verbatim) |
|---|---|---|
| 65 | `# from this lane. The committed build/waivers/pso_assert_waivers.h (99` | `# from this lane. The committed build/waivers/pso_assert_waivers.h (2924` |
| 66 | `# ILP32-targeted LAYOUT_ASSERT waivers + keep-flags) is force-included` | `# ILP32-targeted LAYOUT_ASSERT waivers over 1549 RUNTIME-WAIVE types + keep-flags) is force-included` |

After-application the comment reads:

```
# from this lane. The committed build/waivers/pso_assert_waivers.h (2924
# ILP32-targeted LAYOUT_ASSERT waivers over 1549 RUNTIME-WAIVE types + keep-flags) is force-included
```

- One-for-one: 2 lines → 2 lines, net drift 0 (no line added/removed; every line below :66
  survives unshifted).
- Optional refinement (not required for the flag to clear): append the header's exact keep-flag
  count to line 66, e.g. `... + 544 keep-flags over 1549 RUNTIME-WAIVE types) is force-included`.
  Do NOT reorder the era phrase — keep `ILP32-targeted`.
- Do NOT edit the header itself or the waiver pin. The stale "99" exists in the code comment only;
  the other "99" hits in the tree (docs/HISTORY-NOTE-20261126.md:4, docs/p2-bringup-2.md:83,
  docs/p2-lp64-tranche1.md:76, docs/p2-stitch-dryrun.md:29, docs/p3-anchor-audit-2.md:134,
  docs/p3-waiver-audit-1.md:146/:172) are historical era-of-cite rows — leave untouched (class (a)).

## 4. Verification greps (run AFTER application, same run, at the seat's HEAD — not from this lane)

```
git show HEAD:host/bringup/bringup.mk | grep -cF "2924 ILP32-targeted LAYOUT_ASSERT waivers over 1549 RUNTIME-WAIVE types"   # == 1
git show HEAD:host/bringup/bringup.mk | grep -cF "ILP32-targeted LAYOUT_ASSERT waivers + keep-flags"                            # == 0 (stale wording gone)
git show HEAD:host/bringup/bringup.mk | grep -cF "(99"                                                                         # == 0
git show HEAD:host/bringup/bringup.mk | wc -l                                                                                   # == pre-apply wc -l (zero net drift)
git show HEAD:build/waivers/waiver-status.txt | grep -cF "waived=2924"                                                          # == 1
git show HEAD:build/waivers/waiver-status.txt | grep -cF "types=1549"                                                           # == 1
git show HEAD:host/bringup/bringup.mk | grep -cF "waiver-header.sha256"                                                          # == 1 (pin reference intact)
```

Plus the law checks, same run:
- `git show HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256` == `git show HEAD:host/bringup/waiver-header.sha256` ==
  `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` (header MUST NOT move — any move = STOP, escalate; the pin is
  integrator-owned).
- `run.sh` rc=0 same-run (mandatory — build file, never apply without it).

## 5. Which seat should absorb it

- **T2 (Seat 4, wake-pack row 4)** — first in queue order with a `bringup.mk` touch: t2 seat-brief
  §9.6 brings ONE prereq pair `$(GEN)/prs_glue.o $(OUT)/prs_support.o` + mk needle `:585→:588`
  (post-v8/post-batch, needle-not-line law). CURRENTLY PARKED behind R-c per
  `docs/p3-rc-t2-post-land-anchors-1.md` §10 (R-c: `A88C5A36FCE92E31` count == 0 at HEAD `3ca51a3` —
  verify at seat). If R-c lands first, T2 is the natural absorber (its §9.6 edit and this comment fix
  are both `bringup.mk` touches at one seat — no extra seat event spent).
- **T3 (Seat 5, wake-pack row 5)** — the task-suggested absorber; t3 seat-brief §3 mk needle
  `:585→:588` (post-batch, needle-not-line), regen GUARD-miss = STOP-never-retype-blind, T-d sub-leg
  HOLD. Also viable (and the one the wake-pack row-5 key gate covers: `g9_log[256]`/hg3 64 intake,
  landing 512/68).
- **Standalone comment-only hotfix while build lanes run — NOT permitted by fleet law; not the precedent.**
  Every prior comment-only diff landed at a seat with `run.sh` rc=0 same-run: a3-fix E2 (comment-only
  +7 lines at `gx_logo_driver.cpp:919`, landed `aad13b8` as `P3-A3FIX-E2 (SEAT 2, a3-fix, 1ev/cap3)`
  with run.sh rc=0 same-run, TI 0.2625/CANARY 0.6851, driver CHECK stays 42) and a3-fix E1
  (`3f453c7`, seat 2, rc=0). AGENTS.md §4: "The tree must end green. … `bash host/bringup/run.sh` &&
  `bash host/gx/run_window.sh`". The closest precedent for a no-seat comment-only fix — the driver
  `:435` comment-only transcription drift (`docs/p3-footage-reverify-1.md`:90, "pre-existing
  transcription drift, comment-only, **no seat**") — was explicitly flagged NOT edited and NOT landed;
  no standalone comment-only commit exists in this repo's history. And the waiver audit itself
  (`930b86c`) flags this exact line as "flag for the stamp lane's awareness, not a (b) row" — i.e.
  it is a seat-owned row, not a paper-lane row. **Do NOT land this as a seat-free standalone commit.**

**Verdict: CARD-READY-FOR (T2 or T3 seat event; NOT standalone).**

## 6. Discipline

- Docs-only, ZERO-BUILD: no make/ninja/run.sh/preview/binary, no build/ writes; committed reads only
  (`git show HEAD:` / `git grep HEAD`). Submodule `external/pso-decomp` READ-ONLY @`8369a016f…`,
  never checked out, untouched.
- Own-path add exactly `docs/p3-mkfix-card-1.md`; no -A, no amend, no push, no kanban, no session
  writes; working tree never read as source; disc paths never printed; local_assets path-class only;
  Scott Lowry identity.
- HEAD re-resolved same-turn at write step and commit step (recorded in the commit message).
- Claims==stat: docs/p3-mkfix-card-1.md (1 file).
