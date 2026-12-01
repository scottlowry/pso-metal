# P3-T5-PRESHEET-1 — T5-capture seat pre-typed: runner commands with same-turn flag verification, N=121 leg table, owner-eyeball plan, meter rows, stops (2026-12-01)

Zero-build pre-sheet (card t5-presheet). Repo HEAD `9bb3ee6` verified same-turn (`git log -1`);
submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` same-turn (`git ls-tree HEAD
external/pso-decomp`; checkout never read). Every flag row in §1 is `git show HEAD:<path>` grep
THIS turn — no cite carried from a prior session. Sheets consumed IN FULL this turn:
p3-t5-census-1 (acceptance definition §1/§5), p3-t45-intake-1 §4 (capture protocol, N=121),
p3-t45b-intake-1 (Card 2 — T5 intake grammar, meter rows, exit row), p3-morning-pack-1 §8
(row order 8→9→10), p3-synth-title-1 §1/§5, p3-title-supply-1 §5 (GX_TITLE_* namespace law),
AGENTS.md §1–§5, p3-a3-scenes-1 (render-QA whole-element law), p3-meter-ledger-1 §5/§0,
p3-anchor-audit-4 (fnv prime line erratum). Salvage: no `docs/p3-t5-presheet-1.md` existed
(untracked-absent; path-scoped `log --all` empty) — authored from zero.

**ZONE EXCLUSION honored:** `preview.sh` title hunks + `gx_logo_driver.cpp` + gx window
title-emit hunks are OWNED by the concurrent T4-synth sheet (morning-pack row 8). This lane
types **ZERO hunks** in that zone — every missing flag is marked PREREQ-T4 and deferred, never
proposed as an edit. §1 verifies this turn that the entire title-runner surface is absent at
HEAD, i.e. 100% PREREQ-T4, and that the non-title shell laws the seat relies on (OUTDIR refusal,
exit-3 channel, `GX_FRAMES_EXIT` inheritance grammar) are ALREADY LANDED — so no minimal
addition outside the T4 zone is needed or typed.

Discipline: zero builds, zero launches, zero capture runs, zero disc reads; disc paths never
printed; local_assets path-class names only; own-path add exactly this one file; no -A, no amend,
no push, no kanban; Scott Lowry identity; sibling-lane files (docs/p3-repin-426-7.md, STATUS
surface, docs/p3-t4-synth-presheet-2.md) untouched; 13+ dirty v8-baseline files never read or
touched (all host reads `git show HEAD:`).

## 1. CAPTURE-RUNNER SURFACE — commands + per-flag verification @HEAD `9bb3ee6` (this turn)

Commands the seat runs (RUN AT SEAT ONLY — zero launches this lane; grammar per t45 §4 + t45b §3):

```sh
# LEG 1 — SYNTH blink leg (the only tonight-legal capture; PNG marked SYNTHETIC, NEVER owner artifact)
GX_TITLE_EXIT=121 sh host/gx/preview/preview.sh title-synth 1
#   subject (PREREQ-T4, absent @HEAD) must export GX_TITLE_SYNTHETIC=1 +
#   host/bringup/local_assets/title_synth.gvm (path-class; supply §5);
#   GX_TITLE_SLICES intentionally UNSET (synth-title §5: sidecar never feeds
#   title_eng.slices.json expectations);
#   OUTDIR default /tmp/preview-title-synth-<stamp> (:59 LANDED); in-repo OUTDIR exit-2 (:60 LANDED);
#   expected exit 0, driver receipt prints `SYNTHETIC title supply — NOT era art`.

# LEG 2 — GENUINE availability probe (expected exit-3 loud-UNAVAILABLE until Title_eng bytes land;
#   proving exit-3 is the seat's ONLY legitimate genuine run tonight):
OUTDIR=/tmp/preview-title-genuine-$(date +%Y%m%d-%H%M%S) GX_TITLE_EXIT=121 \
  GX_TITLE_GVM=host/bringup/local_assets/Title_eng.gvm \
  GX_TITLE_SLICES=host/bringup/local_assets/title_eng.slices.json \
  sh host/gx/preview/preview.sh title-genuine 1
#   Title_eng.* ABSENT (supply census 0/12/13 stands; local_assets listing this turn: no Title_eng)
#   ⇒ exit 3 + loud UNAVAILABLE (channel preview.sh:40 LANDED). ANY other exit = STOP.

# LEG 3 — genuine N-variants (NOT tonight, owner-supply gated, never synth-substituted):
#   GX_TITLE_EXIT=171 (pulse window frame%300∈[150,170]) / =901 (one ring revolution θ(900)≡0).
```

Per-flag verification (every row `git show HEAD:<path> | grep -n` THIS turn; verdict governs,
seat re-greps at seat HEAD per intake-greps-govern law):

| Flag / surface | Live @HEAD `9bb3ee6` | Status | Owner |
|---|---|---|---|
| preview.sh subject `title-synth` | ABSENT — `:54` case lists only `window\|dl\|menu\|logo\|logo-genuine\|frames-genuine`; `:6`/`:55` usage same six | **PREREQ-T4 — DEFER (no hunk typed)** | T4-synth zone |
| preview.sh subject `title-genuine` | ABSENT (same `:54`/`:55` needles) | **PREREQ-T4 — DEFER** | T4-synth zone |
| `GX_TITLE_SYNTHETIC` | ABSENT — zero hits in preview.sh; zero `git grep GX_TITLE HEAD -- host` | **PREREQ-T4 — DEFER** (driver-side read, T4-owned) | T4-synth zone |
| `GX_TITLE_EXIT=<n>` | ABSENT (zero host hits); rides inheritance per supply §5 — no forced export needed | **PREREQ-T4 — DEFER**; grammar twin VERIFIED LANDED: `GX_FRAMES_EXIT` inheritance preview.sh `:27`, `:150-151` log + `gx_logo_driver.cpp:1176-1177` getenv | T4-synth zone |
| `GX_TITLE_GVM` / `GX_TITLE_SLICES` | ABSENT (zero host hits); role law supply §5 table (magic sniff, 0x100000 cap, rc=2 fail-loud) | **PREREQ-T4 — DEFER** | T4-synth zone |
| `build/gxdl/bin/gx_title` binary | ABSENT — `host/gx/dl/gx_title_driver.cpp` + `gx_title_dl.h` not in `git ls-tree HEAD host/gx/dl` (13 entries listed, no title files) | **PREREQ-T4 — DEFER** | T4-synth zone |
| `gx_dl.mk` `title:` target | ABSENT — `.PHONY :29` + `:31 logo`/`:32 logo-av1`/`:33 menu` verified; zero `title:` | **PREREQ-T4 — DEFER** (`:33` menu-row grammar = the template T4 uses) | T4-synth zone |
| OUTDIR-outside-repo refusal | **LANDED, byte-verified `:59-60`**: default `/tmp/preview-$SUBJECT-<stamp>`; `"$R"/*` OUTDIR ⇒ exit-2 "proof frames are never committable" | VERIFIED — seat needs NO edit | shared, landed |
| exit-3 subject-unavailable channel | **LANDED `:40`** ("3 subject unavailable (genuine subjects' local_assets)") | VERIFIED — seat needs NO edit | shared, landed |
| window-id screencapture double gate | **LANDED** (`:108-111`, `:289` frames-iter pattern; TCC preflight `:104-111`) — title capture reuses per subject block (T4-owned) | VERIFIED | shared + T4 |

**Typed additions outside T4 zone: ZERO.** Every unlanded runner piece lives in a T4-owned file
or hunk; the two laws the T5 seat depends on that are NOT title-specific are already on disk.
This table is therefore also the T4-synth landing checklist: seat start = every PREREQ-T4 row
flips to present at seat HEAD.

## 2. N=121 LEG EXPECTATIONS + per-frame gate design

N=121 = full `frame%120` sine period + wrap frame (t5-census §1: "a static single-frame capture
is NOT the era's title"; acceptance is motion, §5: wave animating, `alpha=(1+sin(182.04445·
3(f%120)))/2` color0 byte, t4 §1.1/SG-3). State-transition rows the capture MUST evidence
(era semantics @`8369a016f`; T5 present rung only — F2–F10 press/confirm/fade/swap legs are
T6–T8 bringup-lane work, never on this seat's surface):

| # | Leg | Frames | What each capture shows | Gate |
|---|---|---|---|---|
| L1 | wave alpha stream | f=0..120 | color0 byte per frame; anchors **f=0→127, 30→255, 60→127, 90→0, 119→120** (t45b §3) + wrap f=120≡f=0 (121st frame == 1st ⇒ period proof) | wire-level, texel-independent — synth-legal (t45 §2 SG-3) |
| L2 | state-0-only | all | PRESS START record 0xA drawn every frame (menu state machine `TTitleMenu.cpp:126-139` at state 0; no press injected — driver has NO input face, T5 §3 verdict; pump temptation = stop-5) | emission stats |
| L3 | draw-vector count | all | 22-23 GXBegins per frame per t4 §1.6 order (bg 8 → pulse → blend 8 → rings 5 → rec 0xA → overlay 2); on synth only texid 0 `f256_ad` bound ⇒ non-0xA draws **fail loud at bind**, never silently skipped | SG-4 synth-side stats |
| L4 | pulse window | none tonight | `frame%300∈[150,170]` unreachable in 0..120 — its ABSENCE in the N=121 capture is correct, not a miss; genuine N=171 variant (LEG 3) proves it | genuine-gated |
| L5 | rings | none | disclosed-absent until T4b (t5-census §5); θ=`frame<<16/900` never asserted from a synth frame | T4b |
| L6 | synthetic silhouette | all | PRESS START band = 16-px CI8 checkerboard {0x00,0xFF} rows y=0..31 (synth-title §2), i.e. shape only — "NOT era art" receipt line printed | driver receipt |

Per-frame gate design (fnv; **verify tools with landed goldens first**):

- Hash law: repo `fnv1a64` prime `0x100000001B3`, offset `0xCBF29CE484222325` — **NOT std FNV-1a**
  (std fails every golden). Caveat: docs cite `gen_gvr_fixture.py:44` but the prime is at **:47**
  (`:44` = `def fnv1a64` line; anchor-audit-4 `:48` erratum; re-verified `git show
  HEAD:host/bringup/fake_disc/gen_gvr_fixture.py | sed -n '42,49p'` this turn). Landed host
  impls agree: `gx_menu_driver.cpp:73`, `ladder4_supply.c:41`, `font_test.cpp:215,:1262`.
- Tool validation (already earned, reuse don't rebuild): supply-ask §3 `verify_supply.py`
  re-hashed all 10 landed goldens ALL MATCH; landed title goldens to gate the INPUT archive:
  `title_synth.gvm` 65606 B fnv `0xFC1F1EB79CB71A66`, sidecar 607 B `0xEB23B61F7CBA5376`,
  GVRT chunk `0x6BF718ECA9BD93F4` (synth-title §1). Seat pre-gate: staged `title_synth.gvm`
  fnv must equal `0xFC1F1EB79CB71A66` or the capture input drifted — STOP before launching.
- Per-frame PNG gate: `fnv1a64(png bytes)` over the 121 files; **determinism pair first** —
  run LEG 1 twice, byte-identical outputs across runs (synth-title §4 double-run precedent) is
  the zero-invention gate; any nondeterminism = capture-harness defect, STOP.
- Wire-stream gate: fnv of the concatenated color0 byte stream f=0..120, and per-anchor-frame
  emission-list fnv. **No expected values are typed here** — they are functions of T4's emitter
  bytes, which don't exist yet; the T4-synth-subset LANDING RECEIPT pins the SG-3 stream golden
  and this seat verifies against that receipt figure, same-turn grep, never from this sheet.
  (Inventing frame hashes now would violate AGENTS.md §1/§5.)
- Cross-run stability ≠ era truth: fnv gates prove determinism + wire-identity only; era-pixel
  honesty comes exclusively from `title-genuine` after `Title_eng` lands (t45 §2 row 1).

## 3. OWNER-EYEBALL ARTIFACT PLAN (morning-pack §8 row 10; render-QA law)

Laws: recognizable **whole-element** renders — owner says swatch grids aren't helpful
(p3-a3-scenes-1:3); neutral vision prompts (describe where to look, never lead toward a
verdict); OUTDIR outside repo, proof frames never committable (preview.sh `:60`); synth never
counts as owner artifact (t5-census §1 capture-model rule).

- Artifact: the LEG 1 N=121 `title-synth` capture (SYNTHETIC-marked), viewed per t45b §3 exit
  row. Frames forwarded to **MEDIA:/preview** (by-name reference; files stay under
  `/tmp/preview-title-synth-<stamp>/`, never in repo): **f=0, 30, 60, 90, 119, 120** — the five
  wave anchors + wrap frame, each a whole composed 640×480 title present, no crops, no alpha
  strips, no index swatches.
- Honesty caption per frame (t45 §4 table, re-typed): geometry/motion era-law typed; PRESS
  START pixels = synthetic silhouette (checkerboard stand-in, NOT art); banner/tiles/rings/pulse
  = absent-on-synth (fail-loud binds), NOT era pixels. No synthetic-color placeholder may stand
  in an owner-judgment frame.
- Neutral prompts: "which element is visible where, and does its position change between these
  frames?" / "read the alpha ramp you observe at the four mid frames" — never "is this beautiful"
  and never "this should look like PSO".
- Owner's word settles ONLY: shape/wave/motion-set (OQ-1: wave+pulse = tonight's motion set?)
  and view_scale 1:1 vs 0.85 (OQ-5 — never silently fixed). Era-art acceptance remains STOPPED
  pending `Title_eng` bytes (supply ask row 13 stands); footage-gate map t45 §5 keeps H-4/H-5
  blocked regardless.

## 4. METER ROWS (t45b Card 2 grammar; post-v8+post-T4 re-grep at seat HEAD is a seat duty — intake greps govern, every figure below is queue-expected, not authoritative)

| Meter | intake expectation | landing | basis |
|---|---|---|---|
| k4 title suite | = T4-synth-subset LANDING RECEIPT figure (**11 or 12** — OQ-1 t45b §6; intake grep of new title files, NOT this card) | **+1–2** (blink ±0 CHECK + planted wrong-texid canary, permanent-vs-trip-only) ⇒ **terminal k4 pinned at THIS seat's landing receipt** | t45b §3 |
| hg3_trial | truth **67** / label **68** (63+T3's 4, ERRATA-3 `b591551`; grep law: `grep "CHECK(" \| grep -vc '^\s*#'` truth, naive label — the one decl line is the `#define`) | **Δ0** (T5 adds zero hg3 CHECKs) | t45b §1/§3 |
| menu | **14/14** printf (R-c +1) | Δ0 | t45b §1 |
| driver (`gx_logo_driver.cpp` naive grep) | **42** | Δ0 (brand-knob law "42 stays 42") | t45b §1 |
| frames suite | **24/24 · exit 37/37 · settled 25/25** | **UNMOVED** — any drift = stop-6 collision (ledger §5) | t45b §1 |
| pins | waiver `93f0e5fa` (post-v8; `d4382fcd` only if v8 unlanded — then seat doesn't start), gitlink `8369a016f`, c5dbc75d/18011B + d5ede9bb/29799B + 0da56e92/12082B trio, L9 fnvs, supply goldens | **any move = collision STOP** (zero-move promise both cards) | t45b §4 |

T5-capture adds ZERO new files to any suite outside the title files T4 owns; every row's Δ0 is
intake==landing by construction.

## 5. STOP CONDITIONS (numbered; any ⇒ STOP, receipt, never paper over)

1. **Era-art gate STOP:** `Title_eng.prs/.gvm` real bytes absent (census 0/12/13 stands; verified
   no Title_eng in local_assets listing this turn) ⇒ owner-eyeball is SYNTHETIC-shape only;
   `title-genuine` LEG 2 must exit 3 — **synth NEVER substitutes** for era art in any
   owner-judgment frame or pixel claim (t5-census §6 stop-1 / t45b Card 2 stop-3).
2. **PREREQ-T4 HOLD:** T4-synth-subset unlanded at seat HEAD (any §1 PREREQ-T4 row still ABSENT:
   no `gx_title` binary, no title subjects in preview.sh `:54`, no `title:` target, no
   `GX_TITLE_*` getenv) ⇒ this seat does not start (morning-pack row order 8→9).
3. **Any capture written inside the repo ⇒ STOP** — preview.sh `:60` refuses in-repo OUTDIR
   exit-2 (landed proof this turn); a PNG appearing under the checkout anyway = violation,
   never commit proof frames.
4. v8 batch unlanded / linked-probe (426-6) not green at seat HEAD ⇒ does not start (t45b
   Card 2 stop via Card 1 stop-2; waiver sha `93f0e5fa` present-tense check).
5. Post-v8/post-T4 re-grep duty: §4 absolutes stale-by-queue; every figure re-run at seat HEAD
   before typing anything; k4 intake from T4's receipt, not this sheet (t45b Card 2 stop-4).
6. Driver-side pump temptation (link `INPUT_OBJS` into `gx_title` to fake interactivity in
   preview) ⇒ STOP (t5-census §6 stop-5; present rung needs no input — wave is frame-driven).
7. Any §4 pin move ⇒ collision STOP, disclose, revert, never re-pin blind.
8. Capture nondeterminism across the double-run gate (§2) or fnv input-archive mismatch vs
   `0xFC1F1EB79CB71A66` ⇒ harness/supply drift, STOP before launching the eyeball set.
9. view_scale 0.85 (OQ-5) silently fixed ⇒ STOP — it is an owner-eyeball settlement, not a seat edit.

## 6. SEAT-READY VERDICT

**PREREQ — NOT SEAT-READY at `9bb3ee6`.** Named prerequisites, all machine-verified absent/present
this turn:

1. **PREREQ-T4 (T4-synth-subset landing):** the ENTIRE runner surface of §1 — `title-synth` /
   `title-genuine` subjects, `GX_TITLE_SYNTHETIC` / `GX_TITLE_EXIT` / `GX_TITLE_GVM` /
   `GX_TITLE_SLICES`, `gx_title` binary (`gx_title_driver.cpp` + `gx_title_dl.h`), `gx_dl.mk`
   `title:` target — all in the T4-owned zone, all ABSENT @HEAD. Plus T4's landing receipt
   supplying the k4 intake figure (11/12) and the SG-3 wire-stream golden.
2. **v8 batch landing** (hg3 67/68 queue-expected, waiver `93f0e5fa`, linked-probe green) — seat
   precondition per t45b both cards.
3. Queue order (morning-pack §8): rows 1–8 land before row 9; owner eyeball = row 10, zero events.

Once (1)+(2) land, the seat is fully pre-typed: §1 commands verbatim, §2 leg table as the
acceptance checklist, §3 frame set for the eyeball, §4 meter deltas (all Δ0 except k4 +1–2),
§5 stops. No discovery owed at seat time.

Discipline: zero builds, zero launches, zero capture runs; era reads object-level none this lane
(all facts via landed docs + `git show HEAD:<path>` + this-turn local_assets path-class listing,
disc never read); disc paths never printed; local_assets path-class names only; no hunk typed in
the T4-owned zone; sibling-lane files untouched; submodule checkout + gitlink @`8369a016f`
untouched; own-path add exactly this one file; no -A, no amend, no push; no kanban; Scott Lowry
identity.
*Claims==stat: docs/p3-t5-presheet-1.md*

## 7. ERRATA — P3-BACKHALF-RECONCILE-1 fold (append-only; needles re-verified count==1 @HEAD `31c7042` this turn)

- **E3 (§2/§6 PREREQ-T4 diff vs p3-t4-synth-presheet-2 `718b545`):** k4 intake figure — **no
  conflict**: this sheet's "**11 or 12**" ≡ ps2 §3 "land k4 = 11 … or 12 — PINNED at landing
  receipt" ≡ ps2 B4; terminal 12–14 matches ps2 §3 verbatim. Real gap found: this sheet's §2
  wire-stream gate assumes T4's landing receipt pins the **SG-3 golden** — ps2 never promised it;
  closed by ps2 §6 fold (receipt MUST print SG-3 color0-stream fnv f=0..120 + per-anchor
  emission-list fnvs). §6 item 1 stands once read against ps2 §5 (T4 SEAT-READY YES on paper;
  blockers queue-only). No T5-side figure changes; row order 8→9 unchanged.
Claims==stat (this fold): docs/p3-t5-presheet-1.md (append-only, zero builds, gitlink untouched @`8369a016f`).
