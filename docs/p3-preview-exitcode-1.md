# P3-PREVIEW-EXITCODE-1 — preview.sh exit-code falseness errata (zero-build doc)

**Date:** 2026-12-01 (-0800). **Own-path:** exactly this one doc, added via explicit pathspec. **ZERO-BUILD:** no make/ninja/run.sh/preview/binary launched; no build/ writes; committed reads `git show HEAD:` / `git grep HEAD` only; working tree never read as source; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched (READ-ONLY detached); sibling in-flight R-c' trio (`M host/gx/dl/gx_menu_dl.h` / `M host/gx/dl/gx_menu_driver.cpp` / `M host/gx/preview/preview.sh`, uncommitted, +9 preview.sh lines per docs/p3-rc-reseat-datum-2.md §1) never read, staged, committed, or touched; sibling staged `docs/p3-bk-checkwrap-1.md` never swept; sibling docs cited read-only, never staged; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity.

**Headline disclosure:** write-step HEAD `41a13c1` (task-stated f8ee877 → re-resolved same-turn: 3 docs-only sibling commits landed since — 529efa3, 6f7378c, 41a13c1 — zero host/ diff, `git diff f8ee877..HEAD --stat` = 3 docs files only, preview.sh byte-identical across the band, 0-line diff). All preview.sh line cites below are at committed HEAD `41a13c1` (= f8ee877 byte-for-byte). `docs/p3-rcprime-card-1.md` is NOT present at HEAD (untracked/absent; find returned nothing) — **skip, marked; a sibling owns that path** (never read, never staged).

---

## §1 — The finding (verbatim, same-turn /tmp receipts)

The R-c' seat's own reseat datum (`docs/p3-rc-reseat-datum-2.md` §1, 18:59:37 run, `/tmp/rc_preview_menu2.log` + `driver-iter1.out`):

> `sh host/gx/preview/preview.sh menu 1` — … Rebuilt preview run, `driver-iter1.out` truth: `== gx_menu R-a+R-b+R-c: 17/19 PASS ==` (driver rc=4; preview.sh logs rc but counts 0 failures when the artifact exists — pre-existing design, T2+ wakes must grep `driver rc=` lines, not preview exit).

Reproduced verbatim from the on-disk artifacts, same-turn:

```
$ cat /tmp/rc_preview_menu2.log
preview[menu] iter 1: driver rc=4, dump hook fired -> /tmp/preview-menu-20261201-185936/menu_dump-iter1-185937.png
preview[menu] done: 1 iteration(s), 0 failure(s); artifacts: /tmp/preview-menu-20261201-185936/menu_dump-iter1-185937.png
```

`/tmp/preview-menu-20261201-185936/driver-iter1.out` tail (the same run):

```
  sample(52,312) got FFFFFFFF want 00778800 — ±0 MISMATCH
  …14 chrome G-cell rows, every one reads FFFFFFFF…
FAIL R-c ±0 readback: 24/24 exact — 13 chrome G cells … + 8 T cells … + 3 carried …
gx_menu: vtxdesc_cmds=3 dl_calls=3 clrpos_flushes=0 verts=100 tris=50 presented=1 verify_failures=1
FAIL R-c stats law (rc-prep §4 SETTLED / datum §4 frozen): … 0 verify failures
== gx_menu R-a+R-b+R-c: 17/19 PASS ==
```

**So:** `preview.sh menu 1` on a driver that exits rc=4 (17/19 PASS, 14 chrome ±0 MISMATCH rows) still printed `done: 1 iteration(s), 0 failure(s)` — and the script exited **0** (`[ "$FAILS" -eq 0 ] || exit 1`; FAILS excludes drc — see §2). Every `preview … rc=0` claim in the fleet's receipts is weaker than it reads: it proves the dump hook wrote a PNG, **not** that the subject passed.

**This is not a new defect** — it is the pre-existing design named in the datum ("logs rc but counts 0 failures when the artifact exists — pre-existing design"). This doc is the errata + pre-typed fix card for it.

---

## §2 — Row-by-row: every subject leg where `drc` is logged but excluded from the failure tally

All line numbers at committed HEAD `41a13c1` (= f8ee877 byte-identical). Quoted verbatim from `git show HEAD:host/gx/preview/preview.sh`.

### Leg A — iter_window (window subject; dispatch :320 `window) iter_window $i`)

| line | quoted text | role |
|---|---|---|
| :247-248 | `set +e; wait $pid; drc=$?; set -e` / `log "iter $i: gx_window exit $drc"` | drc captured + logged |
| :249 | `ARTIFACTS="$ARTIFACTS $png"; FAILS=$((FAILS+rc))` | tally counts **rc** (screencapture/window-artifact rc) only; **drc never counted** |

`rc` is the artifact leg (screencapture rc=1 on miss, loud-zero at :245); `drc` (gx_window's own exit code) is logged and dropped. Window leg marked-skip grammar (:245-246, loud-zero → +1) is preserved and unaffected by the fix.

### Leg B — iter_dump (dl, logo, logo-genuine; dispatch :322 `*) iter_dump $i`)

| line | quoted text | role |
|---|---|---|
| :255 | `set +e; "$DRIVER" >>"$OUTDIR/driver-iter$i.out" 2>&1; drc=$?; set -e` | drc captured |
| :257 | `python3 "$PPM2PNG" … \|\| { log "iter $i: ppm2png FAILED"; FAILS=$((FAILS+1)); return; }` | tally +1 on ppm2png failure |
| :258 | `log "iter $i: driver rc=$drc, dump hook fired -> $png"` | drc logged |
| :259 | `ARTIFACTS="$ARTIFACTS $png"` | **no failure tally at all in the success branch** — drc never counted |
| :261-262 | `log "iter $i: driver rc=$drc, DUMP HOOK DID NOT FIRE ($DUMP absent) — no artifact (loud zero)"` / `FAILS=$((FAILS+1))` | tally +1 only when dump absent (loud zero); drc never counted |

### Leg C — iter_frames (frames-genuine + menu; dispatch :321 `frames-genuine|menu) iter_frames $i`)

| line | quoted text | role |
|---|---|---|
| :297 / :300 | `set +e; wait $pid; drc=$?; set -e` (window-leg branch) / `set +e; "$DRIVER" >>…; drc=$?; set -e` (marked-skip branch) | drc captured in both branches |
| :299-300 | `log "iter $i: window leg MARKED SKIPPED (preflight unavailable — see setup; dump-hook leg unaffected)"` + driver run | window-leg marked-skip grammar — leg is **not** a failure (docs/p2-frames-1.md §5); wrc stays 0 |
| :303 | `python3 … \|\| { log "iter $i: ppm2png FAILED"; FAILS=$((FAILS+1)); return; }` | tally +1 on ppm2png failure |
| :304 | `log "iter $i: driver rc=$drc, dump hook fired -> $png"` | drc logged |
| :305 | `ARTIFACTS="$ARTIFACTS $png"` | **no failure tally at all in the success branch** — drc never counted |
| :307-308 | `log "iter $i: driver rc=$drc, DUMP HOOK DID NOT FIRE …"` / `FAILS=$((FAILS+1))` | tally +1 only when dump absent; drc never counted |
| :310 | `FAILS=$((FAILS+wrc))` | tally counts **wrc** (window-leg screencapture rc) only; **drc never counted** |

### Leg D — final done + exit path (all subjects)

| line | quoted text | role |
|---|---|---|
| :331 | `log "done: $i iteration(s), $FAILS failure(s); artifacts:$ARTIFACTS"` | prints FAILS |
| :332 | `[ "$FAILS" -eq 0 ] \|\| exit 1` | exit 1 iff FAILS>0 — FAILS is drc-blind (legs A/B/C) |
| :333 | `exit 0` | exit 0 on any green-artifact run, regardless of drc |

**Counts:** 3 subject-leg bodies + 1 final-exit path; **all 6 subjects affected** (window, dl, logo, logo-genuine, frames-genuine, menu). The menu subject rides iter_frames (not iter_dump) — the errata's exact subject.

---

## §3 — Proposed ONE-LINE-HUNK fix (pre-typed, seat-applied — NOT landed by this lane)

**Rule:** count a nonzero driver rc into the subject's failure tally, **preserving** the marked-skip grammar for local_assets-absent exit-3 (setup, lines 116-147/183-193 — before the loop, untouched; exit 3 remains "conditional skip, not failure" per fail-CLOSED law) **and** the window-leg marked-skip in iter_frames (PREF_OK=0 branch, :299-300 — wrc stays 0, never counted). The fix only touches the per-iter tally line; the exit-3 and window-leg-marked-skip branches are untouched.

Three one-line-for-one-line replacements (line-count neutral; byte growth ~40-50 B per line unavoidable for the code change — see the comment-stamp alternative below).

### Hunk 1 — iter_dump success branch (anchor :259)

```diff
-    ARTIFACTS="$ARTIFACTS $png"
+    ARTIFACTS="$ARTIFACTS $png"; [ "$drc" -ne 0 ] && FAILS=$((FAILS+1))
```

### Hunk 2 — iter_frames success branch (anchor :305)

```diff
-    ARTIFACTS="$ARTIFACTS $png"
+    ARTIFACTS="$ARTIFACTS $png"; [ "$drc" -ne 0 ] && FAILS=$((FAILS+1))
```

### Hunk 3 — iter_window (anchor :249)

```diff
-  ARTIFACTS="$ARTIFACTS $png"; FAILS=$((FAILS+rc))
+  ARTIFACTS="$ARTIFACTS $png"; FAILS=$((FAILS+rc)); [ "$drc" -ne 0 ] && FAILS=$((FAILS+1))
```

No other line changes. The dump-absent branch (:261-262 / :307-308) already counts +1 loud-zero; the ppm2png-failure branch already counts +1; the exit-3 and window-leg marked-skip grammar are untouched. After application, preview exits 1 whenever any iteration's drc != 0 (or artifact leg fails) — matching the driver's own rc.

**Byte-count-neutral alternative (harness-comment stamp, NOT ship code — pre-typed for the seat, never landed by this lane):** a comment line at each tally site naming the gap and the exact code line the seat should apply, e.g. in iter_dump before :258:

```sh
# P3-PREVIEW-EXITCODE-1 stamp (pre-typed, zero-drift comment): drc logged above but never counted into FAILS
# (:262 counts dump-absence only) — preview exit rc is NOT the subject's gate. Seat duty: apply the :259
# one-line hunk ([ "$drc" -ne 0 ] && FAILS=$((FAILS+1))) — preserves exit-3 conditional-skip and window-leg marked-skip.
```

This lane **never lands ship code**: preview.sh is the in-flight R-c' payload path (M, +9 lines, uncommitted) — never touched, never read, never staged. The fix rides the next preview.sh-touching seat event (see §5), with `run.sh` rc=0 same-run (mkfix precedent).

**Verification greps (post-application, at the seat's HEAD — NOT from this lane):**

```
git show HEAD:host/gx/preview/preview.sh | grep -cF '[ "$drc" -ne 0 ] && FAILS=$((FAILS+1))'   # == 3 (hunks 1-3)
git show HEAD:host/gx/preview/preview.sh | grep -cF 'exit 3'                                   # == 3 (exit-3 grammar preserved)
git show HEAD:host/gx/preview/preview.sh | grep -cF 'window leg MARKED SKIPPED'                  # == 1 (marked-skip grammar preserved)
git show HEAD:host/gx/preview/preview.sh | wc -l                                                 # == 333 (line-count neutral)
```

---

## §4 — Which landing commits' claims need re-witnessing

Any `preview … rc=0` claim whose underlying `driver-iter*.out` shows nonzero drc. Receipts in commit messages, enumerated honestly with what is checkable at HEAD today (same-turn, on-disk `/tmp` artifacts — 2026-12-01, all still present):

| receipt | claim (verbatim from commit msg / doc) | underlying driver-iter*.out | verdict |
|---|---|---|---|
| `aad13b8` (P3-A3FIX-E2) | `logo-genuine preview rc=0 13/13 PASS` | `/tmp/preview-logo-genuine-20261201-162339/driver-iter1.out`: `== P2-BA logo: 13/13 PASS ==`, TI 0.2625 / CANARY 0.6851, **driver rc=0** | **CONFIRMED at driver level** (rc=0); preview rc=0 is *consistent* but weaker than the driver truth — the re-witness duty is to grep `driver rc=` lines, not preview exit |
| `aad13b8` (P3-A3FIX-E2) | `menu preview rc=0 14/14 PASS` | `/tmp/preview-menu-20261201-161417/driver-iter1.out`: `== gx_menu R-a+R-b: 14/14 PASS ==`, stats vtxdesc=3 dl_calls=2 tris=20 verts=40 verify_failures=0, **driver rc=0** | **CONFIRMED at driver level** (rc=0); artifact timestamp 16:14 precedes the 16:32 E2 landing — receipt values match E2's claimed actuals exactly; do NOT attribute the artifact to the landing commit without noting the timestamp gap |
| `b34052a` (P3-T45-SWEEP2-1) / `b4f8aed` (wake-cards) / `310d00d` (filemap-tail) / docs/p3-e1-shift-1.md:10 / docs/p3-wakepack-97-stamp-1.md:42-43 / docs/p3-sync-draft-1.md:11,234 / docs/p3-t45-sweep2-1.md:7,34,101,120,131 / docs/p3-t45-post-land-recheck-1.md:14 / docs/p3-morning-runbook-1.md:55 | `menu preview rc=0 14/14 PASS` (post-E2) | `/tmp/preview-menu-20261201-185435/driver-iter1.out`: `== gx_menu R-a+R-b: 14/14 PASS ==`, **driver rc=0** (18:54) | **CONFIRMED at driver level** (rc=0) |
| `f8ee877` (P3-RC-RESEAT-DATUM-2, HEAD before this write) | `17/19 driver rc=4 run` — the errata subject | `/tmp/preview-menu-20261201-185936/driver-iter1.out`: `== gx_menu R-a+R-b+R-c: 17/19 PASS ==`, stats verify_failures=1, **driver rc=4** | **NOT CONFIRMED — the one provable nonzero-drc receipt at HEAD.** Preview printed `done: 1 iteration(s), 0 failure(s)` and exited 0. NOT a landed commit (R-c' payload uncommitted), but the exact shape the errata describes |
| `a6ebb43` (P3-RB-LAND) | `preview.sh menu 1 rc=0` (13/13 pre-R-c) | no 13/13 menu artifact on disk | **NOT-VERIFIABLE-AT-HEAD** — re-witness duty: grep `driver rc=` in the seat's driver-iter*.out, not preview exit |
| `c33f51d` | `logo-genuine … driver rc=0, PNG out` | no logo-genuine rc=0 artifact with that exact wording on disk | **NOT-VERIFIABLE-AT-HEAD** — same duty |
| `8b9f29e` / `17a6e7e` / `bf5785c` (frames-genuine, 25/25 PASS) | `preview.sh frames-genuine 1 rc=0` | no frames-genuine artifact on disk | **NOT-VERIFIABLE-AT-HEAD** — same duty |
| `a095085` (PM-FRAMES) | dry-runs only (zero launches, zero captures) | no receipt claim | N/A — no preview-rc claim to re-witness |

**Honesty notes:**
- The 16:14 / 16:23 artifacts are timestamped *before* the 16:32 E2 landing; the 18:54 artifact is after. The 16:23 logo-genuine run matches E2's receipt values exactly (TI 0.2625 / CANARY 0.6851) — likely the E2-era run; do NOT claim the artifact *is* the landing receipt.
- No landing commit's receipt shows a nonzero driver rc at HEAD — the only nonzero-drc receipt (18:59, rc=4) is the R-c' payload run, which is uncommitted in-flight work, not a landed commit. But the *class* is proven: any future receipt citing `preview … rc=0` is only as strong as its `driver-iter*.out`.
- The fleet's 6 doc files citing `preview rc=0` (docs/p3-morning-runbook-1.md:55, docs/p3-e1-shift-1.md:10, docs/p3-t45-sweep2-1.md:7,34,101,120,131, docs/p3-wakepack-97-stamp-1.md:42-43, docs/p3-sync-draft-1.md:11,234, docs/p3-t45-post-land-recheck-1.md:14) are all **post-E2 "menu 14/14"** cites — driver-level CONFIRMED via the 18:54 artifact (rc=0).

**Re-witness rows (honest):** (1) every `menu preview rc=0 14/14 PASS` cite → verify `grep -E 'driver rc=' $OUTDIR/driver-iter1.out` == `driver rc=0` at the seat; (2) the 18:59 rc=4 run → preview exit 0 is falsified as a gate; the true gate is the banner line (17/19 ≠ 19/19) + driver rc=4; (3) NOT-VERIFIABLE-AT-HEAD rows (a6ebb43, c33f51d, 8b9f29e/17a6e7e/bf5785c) → re-witness at next seat event, never from this doc's evidence.

---

## §5 — Seat-event: which battery ride carries this hunk

The hunk is a preview.sh-adjacent harness-comment stamp + one-line code change; per the mkfix precedent (`docs/p3-mkfix-card-1.md`, landed `58816c2`, one-for-one comment-in-same-run pattern) it **never lands standalone** — it rides a seat's battery event with `run.sh` rc=0 same-run.

- **T2 (Seat 4, wake-pack row 4)** is the mkfix absorber (bringup.mk :65-66) — it does NOT touch preview.sh (T2 touches bringup.mk §9.6 prereq pair). T2 is **not** the honest absorber for this hunk.
- **BK (Seat 6, wake-pack row 6)** is the honest absorber — brand-knob owns preview.sh (H5 preview.sh inheritance log beside :153-155, and the wake-pack row-6 gate list includes menu 14/14 post-R-c). The tally sites (:252-333) are disjoint from the brand-knob hunk (:54-55/:153-155). T4 (synth-capture) also owns preview.sh (H-D :54/:6/:55, same-line :54-55 collision with BK — T4 needle-re-anchor law) — a T4 seat event is also viable.
- **Recommendation: BK's battery ride** (the seat that already touches preview.sh and whose gates include menu 14/14). If R-c' lands first and T2 is the absorber, T2's event is the fallback — but T2 does not touch preview.sh, so the stamp would ride in an event that doesn't edit the file.

**Absorption law (mkfix pattern, verbatim-shaped):** ONE-FOR-ONE (hunks 1-3, one line → one line each) inside the same battery run, never standalone, with `run.sh` rc=0 same-run. NEVER apply the hunk without that same-run battery.

---

## §6 — STOP guardrail for R-c' / multibind receipts meanwhile

**Guardrail (CONFIRMED — the rcprime card's phrasing is the right shape; the rcprime card itself is untracked/absent at HEAD — skip, marked, sibling owns that path):**

> do not accept preview exit rc as the gate — gate = driver-iter1.out 19/19 lines

**Refinement (correct, not contradicted):** the gate is the driver-iter*.out's **final banner line** (e.g. `== gx_menu R-a+R-b+R-c: 19/19 PASS ==`) **AND the driver's own exit code (rc=0)** — not preview exit and not mere artifact presence. The 18:59 receipt proves the banner alone catches the failure (17/19 ≠ 19/19) — the banner is the right primary gate, with `driver rc=` as the secondary. The datum's own phrasing ("T2+ wakes must grep `driver rc=` lines, not preview exit", rc-reseat-datum-2 §3 item 3) is the same guardrail in different words — **confirmed, not corrected.**

This guardrail applies to: R-c' (17/19, rc=4), RD-MULTIBIND (the host engine fix that must land 19/19 + driver rc=0), and every multibind receipt in the fleet.

---

## §7 — Counts + verdict

- **Subject-leg bodies where drc is logged but excluded from the failure tally:** 3 (iter_window :248-249, iter_dump :255-262, iter_frames :297-310) + 1 final-exit path (:331-333). **All 6 subjects affected** (window, dl, logo, logo-genuine, frames-genuine, menu).
- **Lines citing `preview rc=0` across the fleet's receipts:** 12 (6 doc files: morning-runbook-1:55, e1-shift-1:10, t45-sweep2-1:7,34,101,120,131, wakepack-97-stamp-1:42-43, sync-draft-1:11,234, t45-post-land-recheck-1:14) + commit-message receipts (aad13b8 E2: logo-genuine + menu; b34052a: menu; a6ebb43: menu; c33f51d: logo-genuine; 8b9f29e/17a6e7e/bf5785c: frames-genuine; f8ee877: the errata subject itself).
- **On-disk receipts checkable at HEAD:** 4 (2 menu rc=0 14/14 PASS at 16:14 + 18:54, 1 logo-genuine rc=0 13/13 PASS at 16:23, 1 menu rc=4 17/19 PASS at 18:59 — the errata subject).
- **Provable nonzero-drc receipt at HEAD:** 1 (18:59, rc=4) — uncommitted R-c' payload, not a landed commit.
- **NOT-VERIFIABLE-AT-HEAD receipts:** 4 (a6ebb43, c33f51d, 8b9f29e/17a6e7e/bf5785c, a095085 — no preview-rc claim).

**Verdict: PREVIEW-EXITCODE-ERRATA-READY.** The errata is documented, the fix is pre-typed (one-line-hunk per leg, byte-count-neutral alternative included), the re-witness rows are enumerated honestly, and the guardrail is confirmed. **No ship code lands from this lane** — preview.sh is the in-flight R-c' payload path; the hunk rides the next preview.sh-touching seat event (BK preferred), with run.sh rc=0 same-run.

*Claims==stat: docs/p3-preview-exitcode-1.md (1 file).*

---
**P3-L2-STAMP-10 (2026-12-02) — preview-exitcode-1 landing-errata stamp (append-only, zero-build, own-path explicit pathspec; trio committed b21b669, 0 M; submodule 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Stale lines :3 ("sibling in-flight R-c' trio ... uncommitted") / :124 ("preview.sh is the in-flight R-c' payload path (M, +9 lines, uncommitted)") / :146 (17/19 rc=4 run — historical errata subject).
Corrected: trio COMMITTED via P3-RC-RESEAT-2 `b21b669` (preview.sh 342L, chrome-supply hunk +9, 0 M); the 17/19 driver-rc=4 errata subject was the engine-landing shape — superseded by 19/19 + run.sh rc=0 at b21b669. preview.sh is no longer a live payload path.
Re-check: `git show HEAD:host/gx/preview/preview.sh | wc -l` -> 342; `git status --porcelain -- host/` -> empty.
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-preview-exitcode-1.md:83 needle "(window, dl, logo, logo-genuine, frames-genuine," SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-preview-exitcode-1.md:187 needle "all 6 subjects affected" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
