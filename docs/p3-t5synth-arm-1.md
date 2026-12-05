# p3-t5synth-arm-1 — T5-SYNTH dedicated arm card (T5 umbrella sub-rung)

**Provenance.** Fleet lane D-H12-b Card A (fleet/cards-20261204/D-H12-b-t5-arms.md, sealed 2026-12-04) + independent sweep D-H15-b (VERDICT: T5-ARMS CONFIRMED-FOR-LANDING; errata E1-E5 folded here, E6-E10 disclosed in the fold ledger below) + landing-pack pre-stage re-anchor by D-H19-b at metal wake `49e553be796652e962554663fae59e06d564ca54` (wave 2026-12-05-A; T4 UNLANDED at wake; build seat H18-s in flight). Line numbers are ERA DATA — needle quotes govern. Wake re-resolve law: `git log --oneline -1 -- <path>` governs over every baked sha.

**Role (A0).** Build seat holder, queue row 9 SYNTH leg — ONE build seat repo-wide; this card launched nothing. Events **1–2 typ / 2 cap**. Outcomes: ONE disclosed commit (code + landing receipt) **or** a stop-datum — no third outcome. Scope: the LEG 1 synth drive + N=121 blink capture, synth env contract, SYNTHETIC banner law, canary legs, terminal-k4 feed. Capture-harness extension + genuine legs + receipt spec = Card B's scope (docs/p3-t5capture-arm-1.md); one seat event, two cards, one receipt (`docs/p3-t5-capture-1.md`).

**Relationship to landed cards.** `docs/p3-t5-arm-1.md` (tip `95d44b9`, base `08a9ab2`) stays the UMBRELLA wake trigger; this card is the DEDICATED T5-SYNTH sub-rung (E14-b NO-ARM gap fill) — it partitions the umbrella's LEG rows, re-anchors its stale cites, and adds ZERO new protocol. Protocol authority on conflict: `docs/p3-t5-seat-brief-1.md` (tip `73a430e`) + `docs/p3-t5-presheet-1.md` (tip `de04cca`) + `docs/p3-t5-dblrun-card-1.md` (`6d10938`). Shape template: `docs/p3-t4synth-arm-1.md` (tip `afba832`).

## A1 · Dispatch-only-when gate (pred = T4-SYNTH landed; ALL rows must pass at seat HEAD)

**COMMIT-STRING LAW (canonical; D-H16-b §7).** The T4 landing subject **begins exactly `P3-T4SYNTH-SEAT-1`**. Variance trap disclosed (D-H12-b F1): the T4 seat-brief's own message skeleton types `P3-T4-SYNTH-1` (seat brief :133 era) — unanchored grep gets false hits (measured at wake 49e553be: unanchored `P3-T4-SYNTH-1` = 7; anchored `^P3-T4SYNTH-SEAT-1` = 0; anchored `^P3-T4-SYNTH-1` = 0). **Anchored law mandatory — never use unanchored grep for the landing signal.** History-grep form (NOT tip-only — wakeprep :104: a doc commit may follow the seat): `git log --grep='^P3-T4SYNTH-SEAT-1' --oneline` → expect exactly 1 line post-landing.

| # | gate row | exact command | expected at dispatch | live @wake 49e553be | status |
|---|---|---|---|---|---|
| G1 | anchored landing subject (**re-keyed to the canonical string**) | `git log --format=%s \| grep -cE '^P3-T4SYNTH-SEAT-1 '` | ≥1 | 0 | **SEAT-MEASURE** (T4 unlanded; H18-s in flight). If the seat lands on the brief-sk variant string this row reads 0 — integrator rules; G2+G3 are subject-independent proof (F1 law) |
| G2 | T4 receipt + k4 + SG-3 golden | `git show HEAD:docs/p3-t4-synth-1.md \| grep -E 'k4\|SG-3\|golden'` | receipt present; **k4 = 11 or 12** (figure from receipt, never paper); SG-3 golden = fnv1a64 color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120 | fatal ABSENT | **SEAT-MEASURE** — golden absent ⇒ STOP-escalate to T4 lane, NEVER invent baseline |
| G3 | title surface (four rows) | `git ls-tree HEAD host/gx/dl/ \| grep -c title` ≥2 · `git show HEAD:host/gx/dl/gx_dl.mk \| grep -c 'title:'` ≥1 · `git show HEAD:host/gx/preview/preview.sh \| grep -c 'title-synth\|title-genuine'` ≥1 · `git show HEAD:host/gx/dl/gx_title_driver.cpp \| grep -c 'GX_TITLE_'` ≥1 | all ≥1/≥2 | 0/0/0/ABSENT | **SEAT-MEASURE** (absence scoped to the TITLE SURFACE, never the repo-wide env grep — G3b) |
| G3b | **GX_TITLE_SYNTHETIC precondition — ==2, NOT ==0** (re-keyed; D-H12-b F2 / D-H16-b F6 false-abort trap) | `git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/` | **== 2** (both hits `host/bringup/hg3_trial_seam.cpp:202-203` — the T3-era fail-CLOSED synth-refuse contract, NOT a T4 landing signal) | 2 (`hg3_trial_seam.cpp:2`) | MET as the stable baseline — a repo-wide `== 0` assertion is FALSE and must never be used as the pre-T4 absence signal |
| G4 | pointer verdict | `git show HEAD:docs/p3-t45-post-land-recheck-1.md \| grep -E 'SEAT-READY\|READY-AT-LANDING'` | READY-AT-LANDING (or errata folded into the landing receipt) | :20 POINTER-ACTIVE / SEAT-READY: NO | **NOT MET** |
| G5 | supply Q5 | `ls host/bringup/local_assets \| grep -c title_synth` == 2 AND plain-loop fnv of title_synth.gvm == `0xFC1F1EB79CB71A66` (65606 B) | PASS | **PASS — re-derived hash-only at wake** (2 files · 65606 B · 0xfc1f1eb79cb71a66) | MET |
| G6 | era-art Q6 | `ls host/bringup/local_assets \| grep -ci Title_eng` | == 0 (synth-only grammar) | **1 — BROKEN at wake**: `Title_eng.prs` staged (294,586 B; fnv1a64 `0xf2bafd5abfa9500a` re-derived hash-only — matches the world-fact receipt); decoded pair `Title_eng.gvm` + `title_eng.slices.json` ABSENT from local_assets | **BROKEN — A7-2 STOP fires at this face unless the integrator adjudicates**; wakeprep §4 row B upgrade path ("bytes arrive → full-look dispatch supersedes the synth-line-only form") is ARMED. SEAT-MEASURE at dispatch HEAD. Re-anchor: `ls host/bringup/local_assets \| grep -i title_eng` (name class only; bytes never printed) |
| G7 | shared laws | `git show HEAD:host/gx/preview/preview.sh \| grep -n -e 'never committable' -e 'subject unavailable'` | both present | :62 / :40 | MET |

Any of G1–G4 unmet ⇒ **T5-SYNTH stays PARKED**; chain halts at T4; wait for the T4 lane, re-check at wake. G6 nonzero ⇒ adjudication row (A7-2) — never silent proceed, never synth-substitute.

## A1b · Chain state at wake 49e553be (E3 fold: ALL anchored patterns typed explicitly — the card's own F1 anchored law; unanchored shorthands are never typed)

| row | anchored command | live @wake |
|---|---|---|
| T2 landed | `git log --format=%s 49e553be \| grep -cE '^P3-T2-SEAT-1 '` | 1 |
| T3 landed | `git log --format=%s 49e553be \| grep -cE '^P3-T3-SEAT-1 '` | 1 (unanchored `^P3-T3` = 13 false hits — anchored law mandatory) |
| BK landed | `git log --format=%s 49e553be \| grep -cE '^P3-BRANDKNOB'` | 2 |
| T6a landed | `git log --format=%s 49e553be \| grep -cE '^P3-T6A'` | 8 |
| T5-CAPTURE receipt | `git log --format=%s 49e553be \| grep -cE '^P3-T5-CAPTURE-1 '` | 0 (expected pre-seat) |

## A2 · Needle anchors (re-derived @wake 49e553be; needle quotes reproduce, line numbers are era data only)

| needle (quote) | command | live @wake |
|---|---|---|
| `# usage: preview.sh <window\|dl\|menu\|logo\|logo-genuine\|frames-genuine> [iterations=3]` | `git show HEAD:host/gx/preview/preview.sh \| grep -cF '<quote>'` | 1 (comment form; 2 without the `# ` prefix — both sites :6+:55) |
| `case "$SUBJECT" in window\|dl\|menu\|logo\|logo-genuine\|frames-genuine) ;; *)` | same `grep -cF` | 1 (:54 — T4 splices title-* into the LIVE alternation; first-lander law: T5 re-anchors by needle, never by line) |
| `proof frames are never committable` | `… \| grep -nF '<quote>'` | :62 + exit 2 (OUTDIR law UNEDITED) |
| `3 subject unavailable (genuine subjects' local_assets)` | `… \| grep -nF '<quote>'` | :40 (exit-3 channel) |
| **E2 fold — FULL-string inheritance needle:** `GX_FRAMES_EXIT=$GX_FRAMES_EXIT in caller env — rides to the driver by inheritance` | `… \| grep -cF '<full-string quote>'` | **count==1 @:153**; comment twin :28 (block :27-28); GX_FRAMES_SETTLED twin :156; frames-genuine comment twin :287 (E6 fold: cited sites are the load-bearing ones). Grammar twin: GX_TITLE_EXIT rides the same inheritance grammar — no forced export |
| `const char *env = getenv("GX_TITLE_GVM");` | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -nF '<quote>'` | :174 (303 L file) |
| `non-era-named supply and GX_TITLE_SYNTHETIC unset — refuse` | `… \| grep -nF '<quote>'` | :203 (:202-203 fail-CLOSED exit 2 — T3-era contract, NOT a T4 signal; G3b) |
| `menu: $(BIN)/gx_menu` + `$(BIN)/gx_menu: $(OUT)/gx_menu_driver.o` | `git show HEAD:host/gx/dl/gx_dl.mk \| grep -cF '<quote>'` | count==1 each @wake — T4's `title:` row clones the live menu-row grammar; re-grep count==1 each post-T4 |

## A3 · LEG 1 protocol (RUN AT SEAT ONLY — verbatim from seat brief 73a430e §4 / presheet de04cca §1; presheet :34 verbatim re-confirmed @wake)

```sh
GX_TITLE_EXIT=121 sh host/gx/preview/preview.sh title-synth 1
```

- Subject exports `GX_TITLE_SYNTHETIC=1` + `host/bringup/local_assets/title_synth.gvm` (path-class); `GX_TITLE_SLICES` intentionally **UNSET** (synth-title §5; doc :170 verbatim @wake: "GX_TITLE_SLICES: UNSET — intentionally").
- OUTDIR default `/tmp/preview-title-synth-<stamp>`; in-repo OUTDIR ⇒ exit-2 (law :62). Expected exit 0; driver receipt prints `SYNTHETIC title supply — NOT era art`.
- N=121 = full `frame%120` sine period + wrap frame (a static single-frame capture is NOT the era's title — t5-census §1; :40 verbatim re-confirmed @wake).
- Wave anchors: **f=0→127, 30→255, 60→127, 90→0, 119→120**; wrap f=120≡f=0 = period proof.
- Acceptance legs (presheet §2): L1 wire alpha stream (synth-legal); L2 state-0-only (rec 0xA every frame, NO input injected — driver has no input face); L3 draw-vector 22–23 GXBegin/frame (synth: only texid 0 `f256_ad` bound ⇒ non-0xA draws **fail loud at bind**, never silently skipped); L4 pulse `frame%300∈[150,170]` ABSENCE in N=121 is **correct, not a miss** (genuine N=171 variant proves it — Card B stage 2); **L5 rings: disclosed-absent until T4b (presheet §2; t5-census §5)** [E5 fold; presheet :90 verbatim @wake: "| L5 | rings | none | disclosed-absent until T4b (t5-census §5); θ=frame<<16/900 never asserted from a synth frame | T4b |"]; L6 synthetic silhouette = 16-px CI8 checkerboard band, shape only.

## A4 · Expected meter deltas + Δ0 rows (intake greps govern; every figure re-run at seat HEAD before typing)

| meter | intake (at T4 landing HEAD) | T5-SYNTH landing | Δ | reproduce command |
|---|---|---|---|---|
| k4 title suite | = T4 receipt figure (**11 or 12**) | **+1–2** ⇒ terminal k4 **12–14** pinned at T5 receipt | +1–2 | intake grep of title files at seat HEAD (never this card, never paper) |
| hg3_trial | 68 label / 67 truth (**verified @wake**) | same | **Δ0** | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` → 68; truth → 67 |
| g9_log cap | 512 @:28 (**verified @wake**) | same | **Δ0** | `…hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` |
| menu CHECK | 9 naive / 8 anchored; RB_CANARY_MAX 12 @:57; driver 616 L (**verified @wake**) | same | **Δ0** | same pair on `gx_menu_driver.cpp` |
| logo driver | 47 naive / 41 anchored / 1807 L (**verified @wake**) | same | **Δ0 — MUST-NOT move** | same pair on `gx_logo_driver.cpp` |
| frames suite | 24/24 · 37/37 · 25/25 | **UNMOVED** (any drift = stop-6 collision) | **Δ0** | **SEAT-MEASURE** — run.sh suite outputs, no source twin (F7) |
| pins | gitlink `1c467e8cf6` · waiver `b98aea33` (**verified @wake**; E8 fold: cite the needle values, never a STATUS line number — the pin-bump row's line cite is era data) | same | **Δ0 pins — any move = collision STOP** | `git ls-tree HEAD external/pso-decomp` + `git show HEAD:host/bringup/waiver-header.sha256 \| cut -c1-8` |

**E9 fold (fnv form):** use the repo **plain-loop** fnv1a64 form with THESE constants (prime `0x100000001B3`, offset `0xCBF29CE484222325`); the list-comprehension `exec()` one-liner prints the INITIAL hash under py3 (t4synth STAMP-1 row 2 bug). The typed constants ARE the standard FNV-1a-64 constants — the operative row is self-verifying against the landed golden `0xFC1F1EB79CB71A66`; the inherited "NOT std FNV-1a" lore parenthetical does not affect the gate.
**E10 fold (lineage note, integrator):** the fleet meter-ledger carries a T4b-inclusive lineage (`T4b → 13; T5 → 14 or 15`); the 12–14 envelope typed here is the T4-receipt-relative synth-subset grammar (ps2 §3 / consolidate §2 F-branch / filemap-tail :80). Both are true under different predicates; the seat pins from the ACTUAL T4 receipt figure, so the receipt-relative envelope is correct for this rung.

## A5 · Canary duties

- **blink ±0 CHECK** + **planted wrong-texid canary** (permanent-vs-trip-only per OQ-1), inside T4's OWN files (`host/gx/dl/gx_title_driver.cpp`, + `gx_title_dl.h` iff a decl is needed) — zero new suite files outside the title files.
- Terminal k4 = T4 receipt figure + 1–2 (envelope **12–14** per ps2 §3); pinned at THIS seat's landing receipt; do NOT pin k4=13 as the synth-subset figure — **E4 fold: T4B-STAMP-1 ROW 3 law** (`docs/p3-t4b-presheet-1.md` :231 era, verified @wake: "k4 machine count (5 legs incl. SG-R4 = 13 post-genuine-landing total)"): 13 is the post-genuine total. (Row 1 is the T4b trigger predicate — the value was always right; the pinpoint was wrong, now corrected.)

## A6 · Landing-receipt duties (k4/SG-3 chain)

- Receipt file spec is Card B's (B6); the SYNTH-side duties it must carry: terminal k4 figure; banner line `SYNTHETIC title supply — NOT era art`; wire-stream verdict vs T4 golden (B3). SG-3 golden is CONSUMED from the T4 receipt (G2) — same-turn grep at seat, never re-derived, never invented.

## A7 · STOP grammar (any ⇒ STOP, receipt, never paper over)

1. G1–G4 unmet ⇒ PARKED, chain halts at T4; SG-3 golden absent ⇒ STOP-escalate to T4 lane, NEVER invent baseline numbers.
2. Era-art gate nonzero (Title_eng present) ⇒ STOP — re-plan with real bytes; this card is synth-subset grammar (full-T4 = separate re-typed lane). **Wake-face state (49e553be): G6 measures 1 (Title_eng.prs staged) — this row FIRES at the wake face; dispatch requires the integrator's adjudication (synth-only vs wakeprep §4 row B full-look upgrade; .prs-only staging vs decoded pair).**
3. Dispatching LEG 2/3 or `title-genuine` ⇒ OUT OF SCOPE (byte-gated, Card B stage 2); synth NEVER substitutes era art in any owner-judgment frame or receipt claim.
4. Any capture written inside the repo ⇒ STOP (OUTDIR exit-2 law; proof frames never committable).
5. Driver-side pump temptation (linking `INPUT_OBJS` into `gx_title` to fake interactivity) ⇒ STOP — the wave is frame-driven; input legs are walk-lane work.
6. Any pin/meter move (A4 rows) ⇒ collision STOP, disclose, revert, never re-pin blind.
7. Supply fnv drift (≠ `0xFC1F1EB79CB71A66`) ⇒ STOP before launching (input-archive drift).
8. view_scale 0.85 (OQ-5) silently fixed ⇒ STOP — owner-eyeball settlement, not a seat edit.
9. Title surface nonzero WITHOUT the T4 receipt at gate evaluation ⇒ STOP-escalate, never double-dispatch.
10. **E1 fold — FAIL-CLOSED clause (verbatim):** genuine/menu suite legs run ONLY through `host/gx/preview/preview.sh` subjects, which export the gitignored local_assets env (GX_MENU_FON etc.); direct binary launches fail CLOSED by design — a missing-asset failure is NOT a code regression, rerun via the subject, never stop the seat on it. **Cite (corrected):** family law at `docs/p3-t4synth-arm-1.md` §4 (Dispatch GOAL, :58 at 474c1ef era — re-anchor by needle `CLOSED by design`, verified present @wake) + `docs/p3-dispatch-pack-2.md` family. The clause is ABSENT from `p3-t5-seat-brief-1.md` (whole-file `grep -c 'CLOSED by design'` → 0 @wake); the original "seat brief §4" attribution was wrong. Clause text unchanged (verbatim law).

## A8 · Caps proposal

- Seat wall-clock **HARD CAP 35 min** (seat brief 73a430e §1/§9) → at cap: commit PARTIAL with explicit NOT-seat-ready rows (command + expected vs observed); never push, never exceed 2 events, never launch past cap without a receipt line.
- Events **1–2 typ / 2 cap**; wake itself stays inside the 30-min wake-card law; zero capture bytes / zero PNGs committed.

## A9 · Verification rows

All A1/A2/A4 anchors carry their exact read-only command in-row and were re-derived at wake 49e553be this pre-stage lane; G1–G4 are SEAT-MEASURE (T4-pending) with the seat's commands named; G5/G7 MET at wake; **G6 BROKEN at wake with the adjudication row named (BROKEN-1)**. Nothing fabricated; no baseline numbers invented.

## Fold ledger (D-H15-b errata disposition)

| errata | disposition in this card |
|---|---|
| E1 (FAIL-CLOSED cite) | FOLDED — A7 stop-10 now cites p3-t4synth-arm-1.md §4 (needle `CLOSED by design`) + dispatch-pack-2 family; seat-brief attribution removed |
| E2 (inheritance needle) | FOLDED — A2 types the FULL-string needle, `grep -cF` ==1 @:153; :28/:156/:287 twins disclosed |
| E3 (anchored S4 forms) | FOLDED — A1b types all four anchored patterns explicitly; unanchored shorthand never typed |
| E4 (T4B-STAMP row 3) | FOLDED — A5 re-pinpoints the 13-post-genuine figure to row 3 (t4b-presheet :231 era) |
| E5 (presheet L5) | FOLDED — A3 acceptance legs carry the L5 disclosed-absent line (presheet :90 verbatim @wake) |
| E6 (:287 twin) | DISCLOSED — A2 inheritance row names the :287 comment twin; cited sites are the load-bearing ones |
| E7 (era labels) | DISCLOSED — authority table column reads "tip / era sha"; era rows carry last-touch (titlesupply-tick `8767f66` era / last-touch `f6800d5`; queue-census `5f11d3a` era / last-touch `0e6de6f` — both re-resolved UNCHANGED @wake) |
| E8 (STATUS line cite) | DISCLOSED — A4 pins row cites needle values, never a STATUS line number |
| E9 (fnv lore) | DISCLOSED — A4 carries the softened plain-loop-form note |
| E10 (ledger lineage) | DISCLOSED — A4 carries the integrator fold note |