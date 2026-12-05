# p3-t5capture-arm-1 — T5-CAPTURE dedicated arm card (frames capture extension — two stages)

**Provenance.** Fleet lane D-H12-b Card B (fleet/cards-20261204/D-H12-b-t5-arms.md, sealed 2026-12-04) + independent sweep D-H15-b (CONFIRMED-FOR-LANDING; errata E1-E5 folded here per the sweep's fold list, E6-E10 disclosed) + landing-pack pre-stage re-anchor by D-H19-b at metal wake `49e553be796652e962554663fae59e06d564ca54` (wave 2026-12-05-A; T4 UNLANDED at wake; build seat H18-s in flight). Line numbers are ERA DATA — needle quotes govern. Wake re-resolve law: `git log --oneline -1 -- <path>` governs over every baked sha.

**Role (B0).** Capture-extension rung, queue row 9. **Stage 1 (synth-line extension)** fires inside the SAME seat event as Card A (docs/p3-t5synth-arm-1.md): determinism double-run, wire-stream gate, LEG 2 exit-3 probe, landing receipt + commit spec. **Stage 2 (genuine capture extension)** is a FUTURE seat event, BYTE-GATED on Title_eng (see the B1 wake-face state): LEG 2 flips probe→genuine capture, LEG 3 N-variants unblock, era-art owner acceptance unblocks. Never parallel with Card A; never synth-substituted.

## B1 · Dispatch gates

**Stage 1** = Card A's gate G1–G7 verbatim (same pred, same rows — including the G1 canonical-string re-key `^P3-T4SYNTH-SEAT-1 `, the G3b `GX_TITLE_SYNTHETIC == 2` precondition, and the G6 wake-face BROKEN/adjudication row) + read-IN-FULL duty: `docs/p3-t5-dblrun-card-1.md` (tip `6d10938`, ancestor-verified) — the exact two-run command sequence, receipt grep lines, fail-loud assertions and N=121 frame-count assertion (the card SPECIFIES; the seat RUNS).

**Stage 2** = bytes gate flip: `ls host/bringup/local_assets | grep -ci Title_eng` **> 0**.
**Wake-face state (49e553be) — BROKEN vs the card-era "0 ⇒ PARKED":** the row measures **1** — `Title_eng.prs` staged (294,586 B; fnv1a64 `0xf2bafd5abfa9500a` re-derived hash-only, matches the world-fact receipt), while the decoded pair the LEG 2 command contract consumes (`Title_eng.gvm` + `title_eng.slices.json`) is **ABSENT** from local_assets. Consequences, disclosed not papered over:
- the file-presence gate is FLIPPED at the wake face (stage 2 no longer byte-PARKED on a zero count);
- stage 2 is still **NOT dispatchable** until the integrator adjudicates: (a) whether .prs-only staging satisfies the A1 byte dependence, or (b) the decoded pair must be staged first (wakeprep §4 row B upgrade path: "bytes arrive → full-look dispatch supersedes the synth-line-only form");
- the LEG 2 exit-3 expectation ("Title_eng absent, census 0/12/13") is **stale at this face** — the seam classifies era-named basenames as genuine (`hg3_trial_seam.cpp:200` needle `strncmp(bn, "Title_eng.", 10)`), so the genuine subject's behavior against .prs-only staging is SEAT-MEASURE, never paper-derived; the exit-3-proven receipt element (B6.4) keeps its "or NOT dispatched — bytes-gated/adjudication-state — disclosed" branch.
- Stage 2 NEVER dispatches on synth supply; synth NEVER counts genuine in any gate receipt.

Upgrade path = wakeprep §4 row B (armed at this face). Re-anchor command: `ls /Users/scott/Hermes/pso-metal/host/bringup/local_assets | grep -i title_eng` (name class only; bytes never printed).

## B2 · Needle anchors (re-derived @wake 49e553be)

| needle / authority | command | live @wake |
|---|---|---|
| `proof frames are never committable` (OUTDIR hard stop) | `git show HEAD:host/gx/preview/preview.sh \| grep -nF '<quote>'` | :62 + exit 2 |
| `3 subject unavailable (genuine subjects' local_assets)` (exit-3 channel) | same | :40 |
| **E2 fold — FULL-string inheritance needle:** `GX_FRAMES_EXIT=$GX_FRAMES_EXIT in caller env — rides to the driver by inheritance` | `… \| grep -cF '<full-string quote>'` | **count==1 @:153**; comment twin :28 (block :27-28); GX_FRAMES_SETTLED twin :156; frames-genuine comment twin :287 |
| synth contract: `GX_TITLE_GVM` + `GX_TITLE_SYNTHETIC=1` required, `GX_TITLE_SLICES` intentionally UNSET | receipt-class from c317ce5 (`docs/p3-synth-title-1.md` §5); re-derive at seat via `git show HEAD:docs/p3-synth-title-1.md \| grep -n 'SLICES'` if the doc moved | :170 verbatim @wake ("GX_TITLE_SLICES: UNSET — intentionally"); receipt-class (hash only, bytes never printed) |
| owner-trigger frame set **f=0, 30, 60, 90, 119, 120**, whole-element 640×480 | `git show HEAD:docs/p3-t45-consolidate-1.md \| grep -n 'f=0, 30, 60, 90, 119, 120'` | §3 (:96 @wake) |
| era-color row 9: menutext01_e[10] = **(222,222,222,255)**; census EF7B claim CONTRADICTED — never print the census value | consolidate §3 WITNESS column (raw-byte arbiter, fold 2a03046) | :109 verbatim @wake; seat re-reads §3 at wake |
| commit message skeleton `P3-T5-CAPTURE-1 (build seat, §8 row 9, 1-2ev/cap2, HEAD <sha> …` | `git show HEAD:docs/p3-t5-seat-brief-1.md \| grep -n 'P3-T5-CAPTURE-1'` | :138 verbatim @wake (§8) |
| captures-never-in-repo rows | `git ls-files \| grep -ciE '\.png$\|\.ppm$\|capture'` / `git status --porcelain \| grep -cE '^\?\? .*(\.png\|\.ppm)'` | **0 / 0** (holds at wake; tracked-dirty 0 M / 6 ?? = 5 build/ dirs + scratch/) |

## B3 · Double-run + wire-stream gate protocol (stage 1; RUN AT SEAT ONLY)

1. **Determinism double-run FIRST**: run LEG 1 twice into two distinct `/tmp` OUTDIRs; outputs byte-identical across runs (synth-title §4 precedent; dblrun card 6d10938 = exact sequence). Any nondeterminism = capture-harness defect ⇒ STOP.
2. **Per-frame PNG gate**: `fnv1a64(png bytes)` over the 121 files — repo prime `0x100000001B3`, offset `0xCBF29CE484222325`, **plain-loop form** (E9 fold: the list-comprehension `exec()` form prints the INITIAL hash under py3; the typed constants ARE the standard FNV-1a-64 constants — the row is self-verifying against the landed goldens; tool validation against landed goldens FIRST, supply `verify_supply.py` precedent).
3. **Wire-stream gate**: fnv of the concatenated color0 byte stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120, verified against the **T4 receipt golden grepped same-turn** (Card A G2). **No expected values are typed on paper** — they are functions of T4's emitter bytes; inventing them violates AGENTS §1/§5.
4. **Input-archive pre-gate**: staged `title_synth.gvm` fnv == `0xFC1F1EB79CB71A66` (65606 B) or the capture input drifted ⇒ STOP before launching (re-verified PASS @wake 49e553be, hash-only).
5. Cross-run stability ≠ era truth: fnv gates prove determinism + wire-identity ONLY; era-pixel honesty comes exclusively from `title-genuine` after the Title_eng dependence is satisfied (B1 wake-face adjudication).

## B4 · LEG 2 probe + LEG 3 variants

- **LEG 2 (stage 1, synth-line seat event):** `title-genuine` with era-name env (`GX_TITLE_GVM=…/Title_eng.gvm`, `GX_TITLE_SLICES=…/title_eng.slices.json`, `GX_TITLE_EXIT=121`, OUTDIR outside repo) ⇒ **expected exit 3 loud-UNAVAILABLE while the genuine supply is absent/unparseable** (census 0/12/13 at the card era). **Wake-face correction (49e553be):** `Title_eng.prs` IS staged (decoded pair absent) — the exit-3 expectation is SEAT-MEASURE at this face, never paper-derived; ANY other exit = STOP and the receipt element 4 discloses the adjudication state. Proving exit-3 was the ONLY legitimate genuine run while the byte dependence was OPEN; at the wake face the adjudication row (B1) governs whether LEG 2 runs at all.
- **LEG 3 (stage 2 ONLY):** `GX_TITLE_EXIT=171` (pulse window `frame%300∈[150,170]`) / `=901` (one ring revolution θ(900)≡0) — owner-supply gated; never synth-substituted; presheet :52 verbatim @wake.
- Commands verbatim: presheet de04cca §1 (run at seat only).

## B5 · Owner-eyeball artifact set (row 10, 0 events; render-QA law)

- Frames **f=0, 30, 60, 90, 119, 120** — five wave anchors + wrap; each a **whole composed 640×480 title-present render** via `preview.sh title-synth`; no crops, no alpha strips, no index swatches (owner: "squares aren't helpful").
- Files stay under `/tmp/preview-title-synth-<stamp>/` path-class, never in repo; attach via **MEDIA:** by-name reference.
- **Honesty caption per frame**: geometry/motion era-law typed; PRESS START pixels = synthetic silhouette (checkerboard stand-in, NOT art); banner/tiles/rings/pulse = absent-on-synth (fail-loud binds), NOT era pixels; no synthetic-color placeholder may stand in an owner-judgment frame.
- **Neutral prompts only**: "which element is visible where, and does its position change between these frames?" / "read the alpha ramp you observe at the four mid frames" — never "is this beautiful", never "this should look like PSO".
- Owner's word settles ONLY OQ-1 (motion set = wave+pulse?) and OQ-5 (view_scale 1:1 vs 0.85 — never silently fixed). Era-art acceptance: **was STOPPED pending Title_eng bytes; at the wake face the .prs is staged — acceptance unblocks only per the B1 adjudication + owner-eyeball settle, never on synth supply** (supply ask row 13).

## B6 · Landing receipt + commit spec (stage 1)

- **Own-path list (exactly)**: title-suite growth inside `host/gx/dl/gx_title_driver.cpp` (+ `gx_title_dl.h` iff canary decl) · receipt `docs/p3-t5-capture-1.md`. **Zero capture bytes, zero PNGs committed.** `git add` per-path only — no -A; explicit pathspec commit `git commit -m MSG -- <own paths>`; never leave staged-but-uncommitted content at lane end (race-errata law); Claims==stat exactly.
- **Receipt must carry (wakeprep §3 landing-message gate — :103 verbatim @wake; if ANY element absent, do NOT trust the landing; re-grep the commit's own files)**:
  1. `terminal k4 <12|13|14> pinned` (+1–2 legs: blink ±0 + wrong-texid canary)
  2. `double-run byte-identical` (fnv pair)
  3. `wire-stream fnv == T4 receipt golden <figure>`
  4. `LEG2 title-genuine exit-3 proven` (or `LEG 2 NOT dispatched — bytes-gated/adjudication-state — disclosed`)
  5. `battery Δ0 per §7`
  6. `eyeball set f=0/30/60/90/119/120 staged per §6`
- Message skeleton: seat brief 73a430e §8 (:138 verbatim @wake) — HEAD verified same-turn at write AND commit step; gitlink ls-tree same-turn; disc paths never printed; index left clean.

## B7 · Expected meter deltas + Δ0 rows

Same Δ0 set as Card A A4 (one seat event; T5-CAPTURE adds ZERO new files to any suite outside the title files T4 owns — intake==landing by construction; all A4 wake-face values verified identical at 49e553be). The terminal-k4 pin is Card A's canary duty feeding B6 element 1. In-repo-capture rows verified 0/0 at wake. Frames suite = SEAT-MEASURE (F7).

## B8 · STOP grammar (stage-specific; Card A A7 also binds)

1. Stage-1 gate (G1–G7) unmet ⇒ PARKED.
2. Any capture inside the repo ⇒ HARD STOP (exit-2 law; B2 rows; never commit proof frames).
3. Double-run nondeterminism ⇒ harness defect, STOP.
4. Wire-stream golden absent from the T4 receipt ⇒ STOP-escalate to T4 lane; NEVER invent baseline.
5. LEG 2 exit ≠ 3 while the genuine supply is absent/unparseable ⇒ STOP; at the wake-face adjudication state (B1), LEG 2 runs ONLY per the integrator's ruling — any exit other than the adjudicated expectation ⇒ STOP.
6. Stage 2 with the byte dependence unresolved ⇒ does not start; genuine legs never dispatched on synth supply; synth never counts genuine in any gate receipt.
7. Any pin/meter move ⇒ collision STOP, disclose, revert.
8. Receipt message missing any of the six elements ⇒ landing untrusted, re-grep, never dispatch against an unproven message.
9. view_scale OQ-5 silently fixed ⇒ STOP.
10. Era-color row 9: never print the census EF7B value; raw-byte arbiter (2a03046) governs.

## B9 · Caps proposal

- **Stage 1**: shares Card A's seat event — **35 min HARD CAP**, 1–2 typ / 2 cap, PARTIAL-at-cap with NOT-seat-ready rows; zero capture bytes committed.
- **Stage 2 (genuine extension, future seat)**: proposed **HARD CAP 45 min, 2–3 typ / 4 cap** — PROPOSAL grounded in the T4 seat precedent (t4synth-arm §4: "3 typ / 4 cap … HARD CAP 45 min"); integrator adjudicates against wake-cards law; PARTIAL-at-cap grammar identical; owner-eyeball row 10 stays 0 events. **Wake-face note: stage-2 dispatch is gated on the B1 byte-adjudication row (.prs staged; decoded pair absent) — the cap proposal stands unchanged.**

## B10 · Verification rows

All B2 anchors carry exact read-only commands in-row and were re-derived at wake 49e553be this pre-stage lane; the stage-2 bytes row is BROKEN-at-wake with the adjudication requirement named (BROKEN-1); dblrun-card read-duty names the sha (`6d10938`, ancestor-verified at wake). Nothing fabricated.

## Fold ledger (D-H15-b errata disposition — Card B scope)

| errata | disposition in this card |
|---|---|
| E1 | FOLDED via Card A A7 stop-10 (binds this card's seat event; clause cite corrected to p3-t4synth-arm-1.md §4 needle + dispatch-pack-2 family) |
| E2 | FOLDED — B2 inheritance row types the FULL-string needle, `grep -cF` ==1 @:153; :28/:156/:287 twins disclosed |
| E3 | FOLDED via Card A A1b (all anchored patterns explicit) |
| E4 | FOLDED via Card A A5 (row 3 law); B6 element 1 keeps the 12–14 receipt-relative envelope |
| E5 | FOLDED via Card A A3 (L5 disclosed-absent line) |
| E6/E7/E8/E9/E10 | DISCLOSED — E9 folded into B3.2 (plain-loop form + self-verifying-constants note); the rest bind via Card A's ledger |