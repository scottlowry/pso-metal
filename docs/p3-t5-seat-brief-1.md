# P3-T5-SEAT-BRIEF-1 — paste-ready seat brief for T5-capture N=121 (§8 row 9; pre-typed from HEAD `9b7a105`, ZERO-BUILD, 2026-12-01)

Purpose: row-9 seat dispatches verbatim once PREREQ-T4 lands — zero typing by integrator at wake.
Queue per morning-pack §8 rows 8→9→10: **T5-capture (this brief)** after T4-synth-subset, owner
eyeball = row 10 (0 events, "post-queue" = post-rows 1–9 per t45b §7 E2 — T6b/T7/T8/T9a/T9b are
banked after row 10, neither gate this rung nor are gated by it; t78 §3 dep-graph: zero T4/T5
edges). Cards: presheet `9e752df` (PREREQ-T4) + E3 fold `de04cca` + t45b Card 2; reconcile truth
table `3370734`: T5 = **PREREQ — NOT SEAT-READY; fully pre-typed once T4 lands**.
Discipline of this card: zero builds/launches/capture runs (all commands below RUN AT SEAT ONLY);
committed reads `git show HEAD:<path>` only; working tree never read (13+ dirty v8-baseline files +
untracked `build/**` as found — sibling lanes hold dirty files mid-fold, expected; this seat
restores only its own paths); submodule gitlink `8369a016f` untouched (verified `git ls-tree HEAD`
same-turn); disc paths never printed; local_assets path-class only; own-path exactly
`docs/p3-t5-seat-brief-1.md`; no -A, no amend, no push, no kanban; Scott Lowry identity.

## 1. Role line

**Build seat holder** — capture runs are seat events (make/test binaries + launches). Events
**1–2 typ / 2 cap** (§8 row 9). Zero new files outside the title files T4 owns; MAY grow the title
suite +1–2 CHECK legs (blink ±0 + planted wrong-texid canary) **inside T4's own files**. Outcomes:
ONE disclosed commit (suite legs + landing receipt `docs/p3-t5-capture-1.md` pinning terminal k4)
**or** stop-datum. **HARD CAP 35 min seat wall-clock → PARTIAL with explicit NOT-seat-ready rows.**

## 2. Read list (exact paths; governing sections only)

| order | doc | what governs |
|---|---|---|
| 1 | `docs/p3-t5-presheet-1.md` (`9e752df`) + §7 E3 fold (`de04cca`) | **§1 runner commands + per-flag table (= PREREQ-T4 flip checklist), §2 N=121 leg table + fnv gate design, §3 owner-eyeball plan, §4 meter rows, §5 stops 1-9, §6 verdict** — SOLE protocol authority |
| 2 | `docs/p3-t45b-intake-1.md` §3 card + stops + §7 E2 | intake grammar, N=121 cite block, exit-row meaning |
| 3 | `docs/p3-t4-synth-presheet-2.md` §6 E4 fold (`c797bc0`) | the TWO-SIDED receipt promise this seat consumes: k4 11/12 + SG-3 wire-stream golden |
| 4 | `docs/p3-morning-pack-1.md` §8 rows 9-10 + §8-ERRATA | order, events, row-10 wording |
| 5 | `docs/p3-meter-ledger-1.md` ERRATA-4 §D/§E | 67/68 queue-expected, landing-state-relative Δ0 |
| 6 | `docs/p3-synth-title-1.md` §1/§4/§5 | `title_synth.gvm` golden `0xFC1F1EB79CB71A66`, double-run precedent, GX_TITLE_* contract |
| 7 | `docs/p3-race-errata-1.md` | commit law (explicit pathspec; index never left dirty) |

## 3. PREREQ list — verification commands FIRST at seat HEAD (working tree never read)

Live @`9b7a105` this turn: every Q1–Q4 row FAILS ⇒ **⚠CONDITIONAL — this brief dispatches only
after T4-synth-subset lands**; Q rows carry GO/STOP branches.

| # | check | exact command | GO | FAIL branch (live) |
|---|---|---|---|---|
| Q1 ⚠COND | T4-synth-subset landed (t5 §6 item 1 / §5 stop-2): **every §1 PREREQ-T4 row flipped PRESENT** | `git ls-tree HEAD host/gx/dl/ \| grep -c title` ; `git show HEAD:host/gx/preview/preview.sh \| grep -c 'title-synth\|title-genuine'` ; `git show HEAD:host/gx/dl/gx_dl.mk \| grep -c 'title:'` ; `git show HEAD:host/gx/dl/gx_title_driver.cpp \| grep -c 'GX_TITLE_'` | all ≥1 (binary sources + subjects + target + getenv present) | ANY 0 ⇒ seat does not start (LIVE: 0/0/0, file absent ⇒ FAIL) |
| Q2 ⚠COND | T4 landing receipt figures (t5 §5 stop-5: k4 from receipt, never from paper) | `git log --oneline \| grep -i 'P3-T4-SYNTH-1'` then `git show HEAD:docs/p3-t4-synth-1.md \| grep -E 'k4\|SG-3\|golden'` | receipt present with **k4 = 11 or 12** (grep figure) AND **SG-3 wire-stream golden: fnv1a64 color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120** (ps2 §6 E4 makes both mandatory) | k4 figure absent ⇒ STOP; **golden absent ⇒ STOP — receipt broke the E4 two-sided promise, escalate to T4 lane, NEVER invent baseline numbers here** (LIVE: no receipt ⇒ FAIL) |
| Q3 ⚠COND | v8+v9 landed, probe green (stop-4; t45b Card 2 via Card 1 stop-2) | `git show HEAD:host/bringup/waiver-header.sha256` | `93f0e5fa…` present-tense check (v8 one-disclosed-commit state) | `d4382fcd…` ⇒ v8 unlanded ⇒ does not start (LIVE: d4382fcd ⇒ FAIL; v9 probe leg 6 RED datum `807c1c5` supersession required, same as T4 brief P2) |
| Q4 | T2/T3 landed (row order; meter preconditions) | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` ; `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep 'CHECK(' \| grep -vc '^\s*#'` | cap 512 AND truth 67 (label 68) | 256/63 ⇒ rows 4-5 unlanded ⇒ STOP (LIVE: 256/63 ⇒ FAIL) |
| Q5 | supply pre-launch gate (stop-8) | `ls host/bringup/local_assets \| grep -c title_synth` + repo-prime fnv1a64 (prime `0x100000001B3`, offset `0xCBF29CE484222325` — NOT std FNV-1a) of `title_synth.gvm` | pair present AND fnv == `0xFC1F1EB79CB71A66` (65606 B) | fnv mismatch ⇒ capture input drifted ⇒ **STOP before launching** (LIVE: pair present, 2/2) |
| Q6 | era-art gate state | `ls host/bringup/local_assets \| grep -ci Title_eng` | 0 = expected (synth-only tonight) | nonzero ⇒ STOP — re-plan with real bytes, this brief is synth-subset grammar (LIVE: 0 ✓) |
| Q7 | landed shared laws this seat relies on (verified LANDED @`9bb3ee6`, t5 §1; re-grep) | `git show HEAD:host/gx/preview/preview.sh \| grep -n 'never committable'` ; `grep -n 'subject unavailable'` on same | OUTDIR refusal `:60`-era + exit-3 channel `:40`-era both present | absent ⇒ runner changed under us ⇒ re-anchor line cites, STOP if law gone (LIVE: present ✓) |
| Q8 | meter baseline re-grep (intake greps govern) | driver `grep -c 'CHECK('` on `gx_logo_driver.cpp` | 42 (LIVE ✓); menu 14/14 printf, frames 24/24·37/37·25/25, k4 intake == Q2 receipt figure | any drift ⇒ stop-5/stop-6 discipline, STOP-with-datum |

**CONDITIONAL summary:** Q1/Q2 flip together at the T4 landing commit; until then this seat is
PREREQ-blocked on paper AND in fact. Once flipped, the seat is fully pre-typed: §4 commands
verbatim, §5 leg table as acceptance checklist, §6 frame set for the eyeball, §7 deltas — no
discovery owed at seat time.

## 4. N=121 capture protocol (cite t5-presheet §1 + t45b §3 — run at seat ONLY, verbatim)

- **LEG 1 (only tonight-legal capture):**
  `GX_TITLE_EXIT=121 sh host/gx/preview/preview.sh title-synth 1` — subject exports
  `GX_TITLE_SYNTHETIC=1` + `host/bringup/local_assets/title_synth.gvm` (path-class);
  `GX_TITLE_SLICES` intentionally UNSET (synth-title §5); OUTDIR default
  `/tmp/preview-title-synth-<stamp>`; expected exit 0, driver receipt prints
  `SYNTHETIC title supply — NOT era art`. N=121 = full `frame%120` sine period + wrap frame
  (t5-census §1: a static single-frame capture is NOT the era's title); wave anchors
  **f=0→127, 30→255, 60→127, 90→0, 119→120**, wrap f=120≡f=0 = period proof.
- **LEG 2 (genuine availability probe):** `title-genuine` with `GX_TITLE_GVM`/`GX_TITLE_SLICES`
  pointed at era names ⇒ **expected exit 3 loud-UNAVAILABLE** (Title_eng absent, census 0/12/13);
  proving exit-3 is the seat's ONLY legitimate genuine run tonight — ANY other exit = STOP.
  `title-genuine` therefore stays **exit-3 until Title_eng lands**; synth NEVER substitutes its
  pixels or its claim in any receipt.
- **LEG 3 (NOT tonight):** genuine N=171 (pulse window `frame%300∈[150,170]`) / N=901 (one ring
  revolution) — owner-supply gated, never synth-substituted.
- **Acceptance legs:** t5 §2 L1-L6 (L4 pulse ABSENCE in N=121 is correct, not a miss; L3: on synth
  only texid 0 `f256_ad` bound ⇒ non-0xA draws fail loud at bind; L6 checkerboard silhouette band,
  shape only).
- **Gates (t5 §2):** determinism double-run FIRST (run LEG 1 twice, byte-identical across runs;
  any nondeterminism = harness defect, STOP); per-frame PNG fnv set; **wire-stream gate: fnv of
  concatenated color0 byte stream f=0..120 + per-anchor emission-list fnv verified against the
  T4 receipt golden grepped at Q2 — same-turn grep, never from paper** (no expected values are
  typed here; they are functions of T4's emitter bytes — inventing them violates AGENTS.md §1/§5);
  fnv gates prove determinism + wire-identity ONLY, never era truth.

## 5. Stops (t5 §5 1-9 + t45b Card 2; any ⇒ STOP, receipt, never paper over)

1. **OUTDIR-OUTSIDE-REPO (hard stop):** captures NEVER written into the repo; preview.sh `:59-60`
   refuses in-repo OUTDIR **exit-2** ("proof frames are never committable" — landed, byte-verified
   `9bb3ee6`, re-grepped Q7); a PNG appearing under the checkout anyway = violation, never commit
   proof frames; artifacts stay under `/tmp` OUTDIR path-class.
2. `title-genuine` with no bytes ⇒ owner-eyeball STOP; tonight's eyeball artifact = SYNTHETIC-marked
   N=121 capture only. Synth never counts genuine in any gate receipt.
3. PREREQ-T4 HOLD (Q1) / T4 receipt missing SG-3 golden (Q2) ⇒ does not start / escalate.
4. v8 unlanded / probe not green (Q3) ⇒ does not start. 5. Post-v8/post-T4 re-grep duty — every
   figure re-run at seat HEAD before typing; k4 intake from T4's receipt.
6. Driver-side pump temptation (linking `INPUT_OBJS` into `gx_title` to fake interactivity) ⇒ STOP
   — present rung needs no input, wave is frame-driven.
7. Any pin move (gitlink `8369a016f`; CMPR trio `c5dbc75d…`/18011B · `d5ede9bb…`/29799B ·
   `0da56e92…`/12082B; L9 fnvs; supply goldens; driver 42; hg3/menu/logo/frames meters) ⇒ collision
   STOP, disclose, revert, never re-pin blind.
8. Capture nondeterminism (double-run) or input-archive fnv ≠ `0xFC1F1EB79CB71A66` (Q5) ⇒ STOP
   before launching the eyeball set.
9. view_scale 0.85 (OQ-5) silently fixed ⇒ STOP — owner-eyeball settlement, not a seat edit.
**Waiver law row (t45b §4 / ledger §F):** waiver header moves ONLY as `93f0e5fa` (v8-batch
landing, ruled); **any hash move beyond `93f0e5fa` needs Scott's explicit OK** — seat greps landed
header sha at intake (Q3), never re-pins by hand.

## 6. Owner-eyeball artifact plan (§8 row 10, 0 events; render-QA law — t5 §3)

| artifact | content | caption law |
|---|---|---|
| Frames **f=0, 30, 60, 90, 119, 120** forwarded to owner via MEDIA: by-name reference (files stay under `/tmp/preview-title-synth-<stamp>/`, never in repo) | each = **whole composed 640×480 title-present render** — the five wave anchors + wrap frame; no crops, no alpha strips, no index swatches (owner: "squares aren't helpful") | per-frame honesty caption: geometry/motion era-law typed; PRESS START = synthetic silhouette (checkerboard stand-in, NOT art); banner/tiles/rings/pulse = absent-on-synth (fail-loud binds), NOT era pixels; no synthetic-color placeholder in an owner-judgment frame |
| Vision prompts (neutral, never primed) | "which element is visible where, and does its position change between these frames?" / "read the alpha ramp you observe at the four mid frames" | never "is this beautiful", never "this should look like PSO" |

Owner's word settles ONLY: shape/wave/motion-set (OQ-1) + view_scale 1:1 vs 0.85 (OQ-5). Era-art
acceptance remains **STOPPED pending `Title_eng` bytes** (supply ask row 13 stands); footage-gate
map keeps H-4/H-5 blocked. Row 10 = post-§8-rows 1–9 only (E2).

## 7. Meters (t5 §4 rows; Δ0 by construction — intake greps govern)

| meter | intake | landing | note |
|---|---|---|---|
| k4 title suite | = T4 receipt figure (**11 or 12**, Q2 — intake grep of title files, never this card) | **+1–2** (blink ±0 CHECK + planted wrong-texid canary, permanent-vs-trip-only per t45 OQ-1) ⇒ **TERMINAL k4 pinned at THIS seat's landing receipt** (12–14 envelope per ps2 §3) | |
| hg3_trial | truth 67 / label 68 queue-expected | **Δ0** (T5 adds zero hg3 CHECKs) | |
| menu / driver / frames | 14/14 printf · 42 naive · 24/24·37/37·25/25 | Δ0 / 42 MUST-NOT / **UNMOVED** (any drift = stop-6 collision) | |
| pins | per §5 row 7 + waiver law | any move = collision STOP | zero-move promise = free collision detector |

## 8. Commit spec (race-errata law `9b7a105` binding)

- **Own-path list (exactly):** title-suite growth inside `host/gx/dl/gx_title_driver.cpp` (+
  `host/gx/dl/gx_title_dl.h` iff canary needs a decl) · landing receipt `docs/p3-t5-capture-1.md`
  (terminal k4 grep figure + double-run fnv pair + wire-stream-vs-T4-golden verdict + LEG 2 exit-3
  proof line). **Zero capture bytes, zero PNGs committed** (§5 stop-1). `git add` per-path only —
  **no -A**.
- **Explicit pathspec commit:** `git commit -m MSG -- <own paths>` — never bare commit after shared
  `git add`; **never leave staged-but-uncommitted content in the index at lane end**
  (`docs/p3-race-errata-1.md`).
- **Claims==stat:** message file list == `git show --stat` file list, exactly.
- **Message skeleton:** `P3-T5-CAPTURE-1 (build seat, §8 row 9, 1-2ev/cap2, HEAD <sha> verified
  same-turn at write AND commit step; submodule gitlink 8369a016f ls-tree same-turn, checkout
  untouched): LEG1 N=121 title-synth capture OUTDIR=/tmp (zero repo writes); determinism
  double-run byte-ident; wire-stream fnv == T4 receipt golden <figure>; LEG2 title-genuine exit-3
  proven; receipt: terminal k4 <12|13|14> pinned (+<1|2> legs: blink ±0 + wrong-texid canary);
  battery Δ0 per §7; stops honored per §5; eyeball set f=0/30/60/90/119/120 staged per §6; disc
  paths never printed; no -A/amend/push/kanban; index left clean; Scott Lowry identity.
  Claims==stat: <own-path list>`
- **Forbidden:** push, amend (drift disclosed append-style), kanban, sibling-owned docs
  (`p3-repin-426-8.md`, `p3-closure-verify-1.md`, `p3-t3-seat-brief-1.md` stay out), reading the
  dirty working tree as source.

## 9. HARD CAP

**35 min seat wall-clock.** At cap: commit PARTIAL — legs already run/re-grepped committed with
explicit NOT-seat-ready rows (command + expected vs observed), stop-datum citing the blocker;
never push, never exceed 2 events, never launch past cap without a receipt line.

*Claims==stat: docs/p3-t5-seat-brief-1.md (1 file)*

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L10. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
