# P3-T5-DBL-RUN-CARD-1 — T5 determinism double-run command card (wake-pack §9.2 row 9 gate; ZERO-BUILD; 2026-12-01)

Purpose: pre-typed, seat-executable card for the T5-capture double-run gate. It **SPECIFIES** the exact
two-run command sequence, the receipt grep lines, the fail-loud assertions and the N=121 frame-count
assertion — it performs **no** build, launch or capture run. The seat RUNS it, only once the Q1/Q2/Q4
preconditions flip at a live HEAD. Zero-build: committed reads (`git show HEAD:<path>` /
`git ls-tree` / `git log --oneline` / `git rev-parse`) only, except the one permitted working-tree read
of `host/gx/preview/preview.sh` (frames/exit sections — dispatch-authorized). Working tree never read as
source. Submodule gitlink `8369a016f` untouched (`git ls-tree HEAD -- external/pso-decomp` same-turn).
Disc paths never printed; `local_assets` path-class only. Identity: Scott Lowry.

Governing chain (all read IN FULL this turn): T5 brief `docs/p3-t5-seat-brief-1.md` @ `73a430e`
(over `9e937b8`) — §4 LEG 1 + §4 gates (determinism double-run FIRST) + §5 stops 1/3/8 + §8 commit spec;
consolidate `docs/p3-t45-consolidate-1.md` @ `3818bf5` — §2 T5 spot-verify + §3 owner-eyeball trigger;
postland `docs/p3-t45-postland-1.md` @ `23b251a` — double-run leg NOT-RECHECKED-AT-RECHECK (seat-only);
errata `docs/p3-t45-errata-1.md` @ `c253a39` — **LANDED** (adopt-and-correct of the postland conviction; E-17 row 9 gate residuals: double-run seat-only NOT YET; its §6 second-sweep CONFIRM duty is owned by the `9859fa51` lane — this card does NOT duplicate it);
eyeball-pack `docs/p3-eyeball-pack-1.md` @ `521b458` (landing, swept by the BK lane — disclosed `8d96e57`,
race-errata-2; tracker `7b8cd6c` §6) — §5 two-independent-images rule + §1 frame set B;
wake-pack `docs/p3-wake-pack-1.md` @ HEAD — Seat 9 key gate + §9.2 row 9 gate text;
presheet `docs/p3-t5-presheet-1.md` @ `9e752df` + E3 fold `de04cca` — §1 LEG 1/LEG 2 commands + §2 gate
design (determinism pair first, per-frame PNG fnv set);
synth-title `docs/p3-synth-title-1.md` @ `c317ce5` — §4 double-run precedent (two independent runs into
separate dirs ⇒ byte-identical);
T5 arm card `docs/p3-t5-arm-1.md` @ `08a9ab2` — dispatch shape;
race-errata-2 `docs/p3-race-errata-2.md` @ `afa5fff` — commit law (explicit pathspec, own-path).

**Read-only discipline:** the build seat owns unstaged `host/gx/dl/gx_logo_driver.cpp` — never touched,
never staged. Sibling-staged/untracked docs (`docs/p3-e1-shift-1.md`, `docs/p3-anchor-audit-5.md`,
`docs/p3-t9b-arm-1.md`, untracked `build/**` + `scratch/`) stay out, cited read-only.

**Intake HEAD re-resolved same-turn at write: `3ca51a344af6af0a620bc7a488276436b304d7c6`.**

---

## 1. What this card is — and is not

- **IS** a seat-executable command card: every command below is verbatim-paste-ready at the seat.
- **IS NOT** a dispatch. Row 9 is **BLOCKED-ON**: Q1/Q2/Q4 FAIL at live HEAD `3ca51a3` (T4 unlanded; T3
  unlanded). Zero rows may be flipped to GO by fiat; the double-run itself is **SEAT-TIME-DUE**
  (zero-build law — no capture run at this recheck).
- **IS NOT** an owner-eyeball artifact set. The double-run gate is the **first** gate of the T5 capture;
  the six-frame eyeball set (f=0/30/60/90/119/120) is a downstream row (post-gates) and stays out of
  this card's scope beyond the frame-count assertion.

---

## 2. Preconditions — fail-loud, in order (any fail ⇒ STOP, receipt, never paper over)

### 2.1 Waiver-check precondition (t5 brief §3 Q3 / §5 stop-4; waiver law 93f0e5fa-only)

```bash
W=$(git show HEAD:host/bringup/waiver-header.sha256 | tr -d '[:space:]')
[ "$W" = "93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0" ] \
  || { echo "waiver-check FAIL: $W (expected 93f0e5fa… full sha) — any hash move beyond 93f0e5fa needs Scott's explicit OK; STOP-escalate-Scott" >&2; exit 1; }
echo "waiver-check: PASS (93f0e5fa… present-tense, v8 landed)"
```

Live at HEAD `3ca51a3`: `git show HEAD:host/bringup/waiver-header.sha256` ==
`93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` — **PAPER-PROVEN**. `d4382fcd…` is
superseded by the v11 batch (`f82e564`); a live `d4382fcd` ⇒ v8 unlanded ⇒ does not start.

### 2.2 OUTDIR-outside-repo assertion (t5 brief §5 stop-1 / §5 stop-3; consolidate §2)

Assert **before** the run, fail-loud, and re-assert **after** the run. `preview.sh` already refuses an
in-repo OUTDIR with exit-2 at `:60` ("proof frames are never committable") — the card asserts the same
law independently so a silent pass cannot ride on the runner's own exit code:

```bash
R=$(git rev-parse --show-toplevel)
OUTDIR=/tmp/preview-title-synth-runA   # pinned stamp — see §3
case "$OUTDIR" in
  "$R"/*) echo "OUTDIR-outside-repo FAIL: $OUTDIR resolves inside the repo ($R) — refusing to run" >&2; exit 2;;
esac
echo "OUTDIR-outside-repo: PASS ($OUTDIR)"
# post-run, same fail-loud grammar:
git ls-files | grep -ciE '\.png$|\.ppm$|capture'    # expect 0 — captures NEVER in repo
git status --porcelain | grep -cE '^\?\? .*(\.png|\.ppm)'   # expect 0 new image files
```

Live at HEAD `3ca51a3`: `preview.sh` `:60` ==
`case "$OUTDIR" in "$R"/*) echo "preview: OUTDIR must live OUTSIDE the repo ($R): proof frames are never committable" >&2; exit 2;; esac` — **PAPER-PROVEN** (`git show HEAD:`, re-grepped this turn). `:40` exit-3 subject-unavailable channel present ("3 subject unavailable (genuine subjects' local_assets)") — **PAPER-PROVEN**. Both live at HEAD `3ca51a3`.

### 2.3 Brief-carried pre-launch rows (Q5 / Q6 — context for the seat; not waived here)

```bash
ls host/bringup/local_assets | grep -c title_synth                     # expect 2 (gvm + slices.json)
ls host/bringup/local_assets | grep -ci Title_eng                      # expect 0 — synth-only tonight
# fnv1a64 (repo prime 0x100000001B3, offset 0xCBF29CE484222325 — NOT std FNV-1a) of title_synth.gvm
# expect 0xFC1F1EB79CB71A66 (65606 B)
```

Live at HEAD `3ca51a3`: pair = 2; fnv re-computed this turn == `0xFC1F1EB79CB71A66` (65606 B);
Title_eng = 0 — **PAPER-PROVEN** (re-computed, not copied from a doc). fnv mismatch ⇒ STOP before launching.

---

## 3. The TWO-RUN command sequence (determinism pass — run at seat ONLY)

N=121 = full `frame%120` sine period + wrap frame (t5-census §1: a static single-frame capture is NOT
the era's title). Wave anchors: **f=0→127, 30→255, 60→127, 90→0, 119→120**; wrap **f=120≡f=0** = period proof.
`GX_TITLE_SLICES` intentionally UNSET (synth-title §5). OUTDIR pinned (no date-stamp in the path) so the
two runs differ only where they must.

```bash
# --- Run A ---
GX_TITLE_EXIT=121 OUTDIR=/tmp/preview-title-synth-runA \
  sh host/gx/preview/preview.sh title-synth 1          # expected exit 0
# driver receipt MUST print: SYNTHETIC title supply — NOT era art   (synth-title §4b / §5)

# --- Run B (identical except the pinned OUTDIR) ---
GX_TITLE_EXIT=121 OUTDIR=/tmp/preview-title-synth-runB \
  sh host/gx/preview/preview.sh title-synth 1          # expected exit 0
```

Both runs use the **same OUTDIR path-class** (`/tmp/preview-title-synth-*`, outside the repo) with
distinct stamps — never the same directory (the second run would overwrite the first, destroying the
A/B pair; synth-title §4 precedent: "two independent runs into separate dirs produced byte-identical
.gvm"). The subject exports `GX_TITLE_SYNTHETIC=1` + `host/bringup/local_assets/title_synth.gvm`
(path-class); `GX_TITLE_EXIT=121` rides by inheritance (no forced export beyond the env assignment).

### 3.1 Byte-compare (both directions — same relative filenames, runA vs runB)

```bash
cd /tmp/preview-title-synth-runA && for f in *.png; do
  cmp "$f" "/tmp/preview-title-synth-runB/$f" || echo "NONDETERMINISM: $f"
done
```

### 3.2 fnv pair (the double-run receipt figure — brief §8)

```bash
# fnv1a64 (repo prime 0x100000001B3, offset 0xCBF29CE484222325 — NOT std FNV-1a)
# over the concatenated per-frame PNG stream f=0..120, one fnv per run:
#   runA fnv == runB fnv   (byte-identical requirement)
#   print both, verbatim, in the receipt
```

### 3.3 Allowed-variance list (from the brief — honest, not invented)

The brief (t5 brief §4 gates; presheet §2; synth-title §4) permits **zero byte variance in captured
payloads**: "run LEG 1 twice, byte-identical across runs; any nondeterminism = harness defect, STOP."
The ONLY legitimate variance between the two runs:

1. **The stamped OUTDIR path itself** (`runA` vs `runB` — or `<stamp>` if the seat leaves the default
   stamp). The brief pins the default `/tmp/preview-title-synth-<stamp>` (`:59` LANDED); the card pins
   the two stamps explicitly to remove even the date-stamp variance.
2. **Timestamps inside `preview.log` / `driver-iter*.out` / any receipt line** — the runner's own
   date/time echoes. These are log-side, not captured-payload bytes.

Everything else — **every captured PNG frame** — must be byte-identical. The brief defines **no
numeric variance budget**; do not invent one. Any byte difference beyond (1)+(2) ⇒ nondeterminism ⇒
harness defect ⇒ STOP before the eyeball set (t5 brief §5 stop-8).

### 3.4 N=121 frame-count assertion (fail-loud)

```bash
n=$(find /tmp/preview-title-synth-runA -name '*.png' | wc -l | tr -d ' ')   # frame files = T4-subject-side naming (SEAT-TIME-DUE)
[ "$n" -eq 121 ] || { echo "N=121 ASSERTION FAIL: $n frames in runA (expected 121 = f=0..f120, full frame%120 period + wrap)" >&2; exit 1; }
# anchor-frame presence (the eyeball set, §6): f=0, 30, 60, 90, 119, 120 must all be present
for f in 0 30 60 90 119 120; do
  [ -n "$(find /tmp/preview-title-synth-runA -name "*$f*" -name '*.png' | head -1)" ] || { echo "anchor frame f=$f missing" >&2; exit 1; }
done
echo "N=121 assertion: PASS (121 frames, anchors 0/30/60/90/119/120 present)"
```

The exact per-frame PNG filenames are **SEAT-TIME-DUE** (T4-subject-side); the count (121) and the
anchor set (0/30/60/90/119/120) are **PAPER-PROVEN** protocol constants (t5 brief §4; eyeball-pack §1/§2).
`GX_TITLE_EXIT=121` is the frame-count contract; a run that emits != 121 frames is not N=121.

---

## 4. Receipt grep lines the double-run must print (verbatim — Q2 wire-stream gate)

Print at the seat, in the receipt, same-turn (never from paper):

```bash
# Q2 subject anchor (t5 brief §3 Q2; t45 arm §1 row 1):
git log --oneline | grep -i 'P3-T4-SYNTH-1'                 # expect >=1
# Q2 receipt figures (verbatim): k4 = 11 or 12 AND SG-3 wire-stream golden
git show HEAD:docs/p3-t4-synth-1.md | grep -E 'k4\|SG-3\|golden'
#   expect: k4 = 11 or 12 (B4/OQ-1; figure from the RECEIPT, never from paper)
#   expect: SG-3 wire-stream golden — fnv1a64 color0-stream f=0..120 + per-anchor emission-list
#           fnvs f=0/30/60/90/119/120 (ps2 §6 E4 makes both mandatory)
#   golden ABSENT => STOP-escalate to T4 lane; NEVER invent baseline numbers here
```

Then the double-run's own receipt block:

```bash
echo "runA fnv == runB fnv: <true|false> (double-run byte-ident pair)"
echo "wire-stream gate vs T4 receipt golden (same-turn): <match|MISMATCH> — color0-stream fnv + per-anchor fnvs f=0/30/60/90/119/120"
echo "N=121 assertion: PASS — 121 frames, anchors 0/30/60/90/119/120 present"
echo "OUTDIR-outside-repo: PASS — /tmp/preview-title-synth-runA, /tmp/preview-title-synth-runB (outside repo)"
echo "waiver-check: PASS — 93f0e5fa… present-tense"
```

At the T5 landing receipt (brief §8 / consolidate §2), the seat prints:

```bash
git show HEAD:docs/p3-t5-capture-1.md | grep -E 'N=121|anchor|wrap|double-run|golden|k4'
#   expect: determinism DOUBLE-RUN FIRST stated; wire-stream gate grepped vs T4 receipt SAME-TURN;
#           L4 pulse ABSENCE in N=121 correct not a miss; terminal k4 = T4 figure + 1-2, pinned here
git show HEAD:docs/p3-t5-capture-1.md | grep -c 'exit-3\|exit 3'
#   expect: LEG 2 title-genuine exit-3 proof line (the only legitimate genuine run tonight)
```

---

## 5. STOP conditions (t5 brief §5 — binding; any ⇒ STOP, receipt, never paper over)

1. OUTDIR-outside-repo violated (§2.2) ⇒ STOP (exit-2; never commit proof frames).
2. Waiver sha ≠ `93f0e5fa` ⇒ STOP-escalate-Scott (§2.1).
3. Q1/Q2 not flipped (T4 unlanded) ⇒ seat does not start. Q2 golden absent ⇒ STOP-escalate to T4 lane.
4. fnv input-archive ≠ `0xFC1F1EB79CB71A66` (Q5) ⇒ STOP before launching.
5. Capture nondeterminism (double-run) ⇒ harness defect ⇒ STOP (§3.3).
6. Frame count ≠ 121 (§3.4) ⇒ not N=121 ⇒ STOP.
7. Title_eng ≠ 0 (Q6) ⇒ STOP — synth-subset is the only tonight-legal shape.
8. Any pin move (gitlink `8369a016f`; CMPR trio `c5dbc75d…`/18011 B · `d5ede9bb…`/29799 B ·
   `0da56e92…`/12082 B; L9 fnvs; supply goldens; driver 42; hg3/menu/logo/frames meters) ⇒ collision STOP.

---

## 6. Cite ledger — proof class at live HEAD `3ca51a3` (write-step; re-resolved at commit step)

| cite | proof class |
|---|---|
| T5 brief `73a430e` (§4/§5/§8) | PAPER-PROVEN (`git show HEAD:`, ancestor YES) |
| Consolidate `3818bf5` (§2/§3) | PAPER-PROVEN (`git show HEAD:`, ancestor YES) |
| Postland `23b251a` (double-run NOT-RECHECKED; OUTDIR CONFIRMED) | PAPER-PROVEN (`git show HEAD:`, ancestor YES) |
| Errata `c253a39` (LANDED; E-17 row 9; double-run seat-only NOT YET; §6 second-sweep duty owned by `9859fa51`) | PAPER-PROVEN (`git show HEAD:`, ancestor YES) |
| Eyeball-pack `521b458` (§1/§5; landed via BK-lane sweep, disclosed `8d96e57`; tracker `7b8cd6c` §6) | PAPER-PROVEN (`git show HEAD:`, ancestor YES) |
| Wake-pack Seat 9 / §9.2 row 9 gate text (HEAD) | PAPER-PROVEN (`git show HEAD:`) |
| Presheet `9e752df` + E3 fold `de04cca` (§1/§2) | PAPER-PROVEN (`git show HEAD:`, ancestor YES) |
| Synth-title `c317ce5` (§4 double-run precedent; §1 receipt table) | PAPER-PROVEN (`git show HEAD:`, ancestor YES) |
| T5 arm card `08a9ab2` (dispatch shape; abort row 1) | PAPER-PROVEN (`git show HEAD:`, ancestor YES) |
| Race-errata-2 `afa5fff` (521b458 sweep adjudication) | PAPER-PROVEN (`git show HEAD:`, ancestor YES) |
| Waiver `93f0e5fa…` (full sha) | PAPER-PROVEN (live tree; re-grepped this turn) |
| OUTDIR refusal `:60` exit-2 + exit-3 channel `:40` | PAPER-PROVEN (live tree; re-grepped this turn) |
| Gitlink `8369a016f` | PAPER-PROVEN (`git ls-tree HEAD` same-turn) |
| Supply pair = 2 + fnv `0xFC1F1EB79CB71A66` (65606 B) + Title_eng 0 | PAPER-PROVEN (re-computed this turn, not copied from a doc) |
| Driver CHECK 42 / RB_CANARY_MAX 8 / hg3 label 64 truth 63 / g9_log cap 256 | PAPER-PROVEN (re-grepped this turn — consistent-with-queue-state, NOT GO for dispatch) |
| T4 landing receipt (k4 11/12 + SG-3 golden) | **SEAT-TIME-DUE** (absent at live HEAD; k4 intake 0) |
| Title subjects `title-synth`/`title-genuine`, `gx_title` binary, `title:` target, `GX_TITLE_*` getenv | **SEAT-TIME-DUE** (absent at live HEAD; Q1 FAIL) |
| T5 landing receipt (terminal k4 = T4 figure + 1-2, 12-14 envelope) | **SEAT-TIME-DUE** (absent; k4 intake 0) |
| Double-run execution + per-frame PNG naming + fnv pair | **SEAT-TIME-DUE** (zero-build; subject ABSENT) |
| N=121 frame-count assertion execution | **SEAT-TIME-DUE** (zero-build; subject ABSENT) |
| Wire-stream golden fnv (color0-stream + per-anchor emission-list) | **SEAT-TIME-DUE** (function of T4 emitter bytes; no expected values typed here) |
| T3/R-c landing (g9_log 512 / truth 67 / RB_CANARY_MAX 12 / menu 14-14) | **SEAT-TIME-DUE** (queue-blocked; not this card's scope) |

---

## 7. Exact counts + verdict

**Read in full this turn (committed reads, no sibling content touched):** 13 sources
(AGENTS.md; T5 brief `73a430e` 159L; consolidate `3818bf5`; postland `23b251a`; errata `c253a39`;
eyeball-pack `521b458`; wake-pack row 9; presheet `9e752df`+`de04cca`; synth-title `c317ce5`;
T5 arm `08a9ab2`; race-errata-2 `afa5fff`; preview.sh (one permitted working-tree read); live-HEAD
greps).

**Ancestors verified same-turn (all YES):** 21 — `73a430e` `9e937b8` `3818bf5` `23b251a` `c253a39`
`7b8cd6c` `521b458` `08a9ab2` `b8ff685` `f82e564` `765c2b6` `9e752df` `de04cca` `718b545` `c797bc0`
`2d1398b` `9bb3ee6` `2230ba3` `9b7a105` `fe104dc` `afa5fff`. `93f0e5fa` = waiver-LAW value, disclosed, never
ancestor-claimed.

**PAPER-PROVEN at live HEAD (write-step `3ca51a3`, commit-step re-resolved same-turn — all values
re-grepped identical at the commit-step HEAD `b34052ae`):** waiver `93f0e5fa…` (full sha); gitlink
`8369a016f`; preview.sh `:60` exit-2 + `:40` exit-3; pair 2 + fnv `0xFC1F1EB79CB71A66` (65606 B);
Title_eng 0; driver 42; eyeball-pack/tracker/consolidate/postland/errata cites; N=121 protocol
constants (f=0→127/30→255/60→127/90→0/119→120 + wrap f=120≡f=0; 121 frames; six anchor frames).

**SEAT-TIME-DUE (named NO, not paper):** double-run execution; N=121 assertion execution;
per-frame PNG naming; fnv pair; wire-stream golden fnv; terminal k4 12-14; title subjects/binary/
target/getenv; T4 receipt (k4 11/12 + SG-3 golden); T5 receipt.

**NOT-seat-ready at live HEAD (write-step `3ca51a3`, commit-step `b34052ae` — all values re-grepped
identical) (adopted FAIL rows — reason named):** Q1 (T4 unlanded —
ls-tree title 0 / preview.sh title 0 / gx_dl.mk `title:` 0 / gx_title_driver.cpp absent);
Q2 (receipt absent — k4 0, SG-3 golden absent); Q4 (T3 unlanded — cap 256 @:28 / truth 63 / label 64);
T3/R-c rows (hg3 67/68 + g9_log 512 + RB_CANARY_MAX 12 + menu 14/14 — queue-blocked);
pointer doc `docs/p3-t45-post-land-recheck-1.md` ABSENT (arm-card gate NOT satisfied);
eyeball-pack rows/postland double-run NOT-RECHECKED — seat-only.

**VERDICT: BLOCKED-ON (dispatch) — T4-synth-subset landing (Q1/Q2) + T3 (Q4).**
The card itself is **CARD-READY** as a paper-complete, zero-build, pre-typed spec: every command is
verbatim-paste-ready, every cite is re-verified at live HEAD, the allowed-variance list is stated
honestly (zero byte variance in captured payloads; path-stamp + log timestamps only), and no row is
flipped to GO by fiat. No seat may run this card until Q1/Q2/Q4 flip at a live HEAD. The second-sweep
CONFIRM (errata `c253a39` §6) is **owned by the `9859fa51` lane — this card does not duplicate or
re-perform it**; its recorded verdict is the dispatch gate, not this card.

### PARTIAL — CARD-INCOMPLETE rows (named; do NOT read the card as dispatched)

- Double-run execution itself — SEAT-TIME-DUE (zero-build; subject ABSENT at live HEAD).
- N=121 frame-count assertion execution (121 frames + anchor presence) — SEAT-TIME-DUE.
- Per-frame PNG naming + the runA/runB fnv pair — SEAT-TIME-DUE (subject-side naming).
- Wire-stream golden fnv (color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120) —
  SEAT-TIME-DUE; function of T4's emitter bytes; no expected values typed here.
- Terminal k4 12–14 pin — SEAT-TIME-DUE (T5 receipt absent at live HEAD).
- Q1/Q2/Q4 gates — FAIL at live HEAD (T4 unlanded; T3 unlanded); card NOT dispatched.
- Second-sweep CONFIRM — NOT performed by this card (owned by `9859fa51` lane).
- Pointer doc `docs/p3-t45-post-land-recheck-1.md` — ABSENT; arm-card gate NOT satisfied.

---

## 8. Commit law (race-errata-2 law — binding)

- Own-path add exactly `docs/p3-t5-dblrun-card-1.md`; explicit-pathspec commit; never bare-commit;
  never `-A`; never amend; never push; never kanban; no builds; index left clean of MY content at
  lane end (sibling staged content — e.g. `docs/p3-e1-shift-1.md` — is never touched or swept).
- **Claims==stat:** message file list == `git show --stat` file list exactly (1 file).
- Message skeleton: `P3-T5-DBL-RUN-CARD-1 PARTIAL (docs only, own-path add via explicit pathspec, ZERO-BUILD;
  intake HEAD <write-step sha> re-resolved same-turn; commit-step HEAD re-resolved same-turn; submodule
  gitlink 8369a016f ls-tree same-turn, checkout untouched; committed reads via git show HEAD: only; working
  tree never read as source except the one permitted preview.sh working-tree read; disc paths never
  printed; local_assets path-class only; all cited shas ancestor-verified YES same-turn; 93f0e5fa disclosed
  as waiver-LAW value, never ancestor-claimed; no -A/amend/push/kanban/builds; Scott Lowry identity):
  docs/p3-t5-dblrun-card-1.md — T5 determinism double-run command card (wake-pack row 9 gate): exact
  TWO-RUN sequence (determinism pass, same /tmp/preview-title-synth-* path-class, byte-compare,
  allowed-variance list = path-stamp + log timestamps only, zero byte variance in captured payloads),
  Q2 wire-stream receipt greps verbatim (k4 11/12 + SG-3 golden), fail-loud OUTDIR-outside-repo assertion
  (preview.sh :60 exit-2 backstop + independent assert), waiver-check precondition (93f0e5fa full sha else
  STOP-escalate-Scott), N=121 frame-count assertion (121 frames, anchors 0/30/60/90/119/120); PAPER-PROVEN
  vs SEAT-TIME-DUE ledger; verdict BLOCKED-ON dispatch (Q1/Q2/Q4 fail) / CARD-READY as pre-typed spec;
  PARTIAL — CARD-INCOMPLETE rows named (double-run execution, N=121 assertion, fnv pair, wire-stream
  golden, terminal k4, Q1/Q2/Q4, second-sweep CONFIRM owned by 9859fa51 lane, pointer doc ABSENT).
  Claims==stat: docs/p3-t5-dblrun-card-1.md (1 file)`

*Claims==stat: docs/p3-t5-dblrun-card-1.md (1 file)*
