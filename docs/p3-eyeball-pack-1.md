# P3-EYEBALL-PACK-1 — post-T5 owner-eyeball handoff contract: the title chain terminates in Scott's eyeball on f=0/30/60/90/119/120 (docs only, ZERO-BUILD, 2026-12-01)

Purpose: the title chain (morning-pack §8 row 10 / wake-pack row 9 → chain end) terminates in Scott's eyeball. This contract makes the post-T5 handoff **one command deep** — not a discovery session. It re-types, from committed docs read IN FULL this turn, the exact invocation pattern, the frame set, the bytework §2 WITNESS bindings per frame, the SYNTHETIC caption law, the vision-QA rules, and a paste-ready owner read-in sentence. Sibling lanes land doc commits mid-lane; every cited sha was `merge-base --is-ancestor` YES same-turn at the live HEAD recorded below; every cite is marked **PAPER-PROVEN** (verified against the committed tree at that HEAD this turn) or **SEAT-TIME-DUE** (only verifiable at seat time — receipts/subjects ABSENT at live HEAD).

Read IN FULL this turn (committed reads only, `git show HEAD:<path>` / `git ls-tree`; working tree never read as source):
- `docs/p3-t5-seat-brief-1.md` @ `73a430e` (PAPER-PROVEN — git show at HEAD) — §6 owner-eyeball artifact plan, §4 N=121 protocol, §5 stops, §8 commit law
- `docs/p3-era-color-bytework-1.md` @ `0febdd9` (PAPER-PROVEN) — §2 dual-law adjudication table (WITNESS column), §4 supply-gated flags + A-3 caveat line, §5 summary table (first-artifact binding)
- `docs/p3-wake-pack-1.md` @ `cc9a0ce` (PAPER-PROVEN) — §9.2 rows 8–9 (T4-synth-subset / T5-capture N=121) + §9.6 chain-end errata (T2 arm card `25ed29d` landed; ERRATA-6 landed `00d449e`)
- `docs/p2-seq9-datum-1.md` @ `991c27f` content (remap `54b974f`) (PAPER-PROVEN) — §7 PIN RECEIPTS CMPR trio rows (composite/capture/canvas shas)
- `docs/p3-t45-consolidate-1.md` @ `3818bf5` (PAPER-PROVEN) — §3 OWNER-ARTIFACT trigger (frame set, OUTDIR invocation, bytework bindings, caption law, neutral prompts), §2 T5 spot-verify
- `docs/p3-synth-title-1.md` @ `c317ce5` (PAPER-PROVEN) — §1 receipt table (golden `0xFC1F1EB79CB71A66`, 65606 B), §4 generator, §5 GX_TITLE_* contract (GX_TITLE_SYNTHETIC=1 REQUIRED; GX_TITLE_SLICES UNSET), §6 honest limits
- `docs/p3-t5-presheet-1.md` @ `9e752df` + E3 fold `de04cca` (PAPER-PROVEN) — §3 owner-eyeball plan (whole-element renders, neutral prompts, honesty captions, settles OQ-1/OQ-5 only), §2 gate design
- `docs/p3-t4-synth-presheet-2.md` @ `718b545` + E4 fold `c797bc0` (PAPER-PROVEN) — §6 E4 two-sided promise: T4 receipt MUST print k4 11/12 + SG-3 wire-stream golden (fnv color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120)
- `docs/p3-morning-pack-1.md` §8 rows 8/9/10 (PAPER-PROVEN) — row 8 = T4-synth-subset (3/4 ev, 45 min), row 9 = T5 capture (1–2 ev, 35 min), row 10 = owner eyeball (0 events, post-queue = post-rows 1–9)
- `docs/p3-t45b-intake-1.md` §3/§7 (PAPER-PROVEN) — owner-eyeball exit row: post-queue, 0 events; synth settles shape/wave/motion-set (OQ-1) + view_scale (OQ-5) only
- `host/gx/preview/preview.sh` at live HEAD (PAPER-PROVEN) — subject alternation `window|dl|menu|logo|logo-genuine|frames-genuine`; **0** `title-synth`/`title-genuine` matches (Q1 FAIL); OUTDIR refusal `:59-60` (in-repo OUTDIR → exit-2, "proof frames are never committable"); exit-3 subject-unavailable channel `:40`-era
- `docs/p3-supply-preflight-1.md` @ `a280bcd` (PAPER-PROVEN — committed at live HEAD) — re-hashed same-turn: `title_synth.gvm` 65606 B fnv `0xFC1F1EB79CB71A66` MATCH + `title_synth.slices.json` 607 B fnv `0xEB23B61F7CBA5376` MATCH; Title_eng.prs/.gvm + title_eng.slices.json — 7 ABSENT rows, FAIL-CLOSED-RISK, expected exit-3 tonight
- `host/bringup/waiver-header.sha256` at live HEAD (PAPER-PROVEN) — `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` (v8 landed; waiver law 93f0e5fa-only)

Submodule `external/pso-decomp` gitlink `8369a016f…975` held — `git ls-tree` same-turn, checkout untouched, era reads never performed by this contract. Repo-committed reads only; disc paths never printed; local_assets path-class only. Own-path add exactly one file; no -A, no amend, no push, no kanban, no builds; Scott Lowry identity.

---

## 1. Frame sets and invocation pattern (the one command deep)

Two frame sets, same six frames, same OUTDIR path-class — differ ONLY in capture completeness:

**Frame set A — T4 wake render-what-exists** (fires at T4 landing; t45 §3 trigger: "at T4 wake render what EXISTS"):
```
OUTDIR=/tmp/preview-title-synth-<stamp> sh host/gx/preview/preview.sh title-synth 1
```
- Subject `title-synth` (T4-gated — **ABSENT at live HEAD**: preview.sh subject alternation has zero `title-synth` matches at HEAD `2e7eae8`; the subject does not exist until T4 lands) — **SEAT-TIME-DUE**
- `GX_TITLE_SYNTHETIC=1` (REQUIRED — subject exports it; absent ⇒ synthetic path refuses, no silent fallback) — **SEAT-TIME-DUE** (subject-side export law, synth-title §5, PAPER-PROVEN as law)
- `GX_TITLE_GVM=<path-class: host/bringup/local_assets/title_synth.gvm>` (subject exports it) — **SEAT-TIME-DUE**
- `GX_TITLE_SLICES` — **intentionally UNSET** (never feeds title_eng.slices.json; synth never substitutes genuine expectations) — PAPER-PROVEN as law (synth-title §5)
- `GX_TITLE_EXIT` — not forced here (T4 wake renders what exists; the full N=121 is a T5 gate, not a T4 expectation)
- `OUTDIR=/tmp/preview-title-synth-<stamp>` — outside repo, path-class only; never a disc path; preview.sh `:59-60` refuses in-repo OUTDIR **exit-2** — PAPER-PROVEN law, **SEAT-TIME-DUE** on the new subject (the refusal is subject-independent: it lives at the top of the script)
- Expected exit 0 with driver receipt `SYNTHETIC title supply — NOT era art` — **SEAT-TIME-DUE** (receipt print is T4/T5 subject-side behavior, synth-title §4b)

**Frame set B — T5 post-capture full N=121** (the handoff set):
```
GX_TITLE_EXIT=121 OUTDIR=/tmp/preview-title-synth-<stamp> sh host/gx/preview/preview.sh title-synth 1
```
- `GX_TITLE_EXIT=121` — full `frame%120` sine period + wrap frame (N=121 = 0..120; wave anchors f=0→127, 30→255, 60→127, 90→0, 119→120; wrap f=120≡f=0 = period proof) — PAPER-PROVEN as protocol (t5 brief §4 LEG 1 / t5-presheet §1), **SEAT-TIME-DUE** on the subject
- Everything else identical to set A
- **Acceptance legs** (t5 §2 L1–L6): L1 wave alpha stream color0 bytes f=0..120, L3 texid-0-only bind, L4 pulse ABSENCE correct, L6 checkerboard silhouette band (shape only) — **SEAT-TIME-DUE** (legs live in T4's driver)

**Leg 2 (genuine availability probe — NEVER a render)**: `GX_TITLE_GVM=<path-class: host/bringup/local_assets/Title_eng.gvm> GX_TITLE_SLICES=<path-class: host/bringup/local_assets/title_eng.slices.json> sh host/gx/preview/preview.sh title-genuine 1` (era names, path-class only) ⇒ expected **exit 3** loud-UNAVAILABLE (Title_eng absent, supply census 0/12) — the only legitimate genuine run tonight; any other exit = STOP. **SEAT-TIME-DUE** (subject ABSENT at live HEAD; preview.sh today would exit-2 usage).

**Frame set C — T5 wake re-verify** (no new run; the one command the handoff needs):
```
git show HEAD:docs/p3-t5-capture-1.md | grep -E 'N=121|anchor|wrap|double-run|golden|k4'
```
— expected: determinism DOUBLE-RUN FIRST stated; wire-stream gate grepped vs the T4 receipt golden same-turn; L4 pulse absence correct; terminal k4 = T4 figure + 1–2, pinned at this receipt — **SEAT-TIME-DUE** (receipt `docs/p3-t5-capture-1.md` ABSENT at live HEAD).

## 2. Which frames

**f=0, 30, 60, 90, 119, 120** — five wave anchors + wrap:
| frame | wave anchor |
|---|---|
| f=0 | 127 (period start) |
| f=30 | 255 (sine peak) |
| f=60 | 127 (mid) |
| f=90 | 0 (trough) |
| f=119 | 120 (pre-wrap) |
| f=120 | ≡ f=0 (period proof) |

Each frame = a **whole composed 640×480 title-present render** — no crops, no alpha strips, no index swatches (owner: "squares aren't helpful"; a3-scenes-1:3 law). Files stay under `/tmp/preview-title-synth-<stamp>/` (never in repo; never committed — proof frames never committable). No captures land in the repo, ever: `git ls-files | grep -ciE '\.png$|\.ppm$|capture'` == 0; `git status --porcelain | grep -cE '^\?\? .*(\.png|\.ppm)'` == 0 — PAPER-PROVEN as checklist (t45 §2), **SEAT-TIME-DUE** at handoff.

## 3. WITNESS binding per frame (bytework §2, post-a3-fix, bitrep)

Each frame carries — in its caption/receipt line — the bytework §2 WITNESS column **verbatim** (the first owner-facing artifact binds to this per bytework §5), plus the A-3 caveat line verbatim. The six frames are one N=121 capture's anchor frames (same bytes, same color law); the WITNESS binding is **capture-wide**, not frame-specific — each frame's caption re-types it.

| element | WITNESS (post-a3-fix emits) | binding class |
|---|---|---|
| menu-font palette [0] | (255,255,255,0) | BYTE-CONFIRMED·witness-law (blob :544) |
| menu-font palette [1] | (255,255,255,109) | BYTE-CONFIRMED·witness-law (blob :545) |
| menu-font palette [2] | (255,255,255,182) | BYTE-CONFIRMED·witness-law (blob :546) |
| menu-font palette [3] | (255,255,255,255) | BYTE-CONFIRMED **INVARIANT** (blob :547; both laws) |
| menu-font palette [4..127] | (0,0,0,0) | BYTE-CONFIRMED·witness-law (blob :543) |
| menutext01_e[0] | (255,255,255,255) | BYTE-CONFIRMED (golden @0x10; [0] invariant) |
| menutext01_e[2] | (0,0,0,182) | BYTE-CONFIRMED (golden @0x14) |
| menutext01_e[3] | (187,187,187,255) | BYTE-CONFIRMED (golden @0x16) |
| menutext01_e[10] | **(222,222,222,255)** | CONTRADICTED→corrected·witness-law (golden @0x24) — census EF7B claim (222,247,247,255) VOID, never print |
| menutext01_e[15] | (0,0,0,255) opaque black | BYTE-CONFIRMED·witness-law (golden @0x2E) |
| hyouji_a bank entry [1] | (0,119,136,0) | BYTE-CONFIRMED as bank-0x40 byte · **SUPPLY-GATED (A-1) → OUT of chrome expectation** |

**A-3 footage-anchor caveat line (verbatim, mandatory on the first owner-facing artifact):**
> §2 confirmations rest on raw bytes + external witness consensus + Scott-ruling (witness law = repo law), NOT on hardware pixel anchors.

Binding rule per frame (f=0, 30, 60, 90, 119, 120 — all six, same law): the caption states the WITNESS binding above, cites the frame, and carries the caveat line. The synth frames themselves show **no era pixels** — banner/tiles/rings/pulse are absent-on-synth (fail-loud binds); the WITNESS line binds the honesty caption's color-law statement, NOT the rendered pixels. Row 9 (menutext01_e[10]) is the only value that must be corrected: the census annex value is VOID; the corrected value is the only printable one.

## 4. SYNTHETIC caption law (verbatim re-type)

Per frame, per t45 §3 / t5 §3 / t5-presheet §3 / morning-pack row 10 — re-typed, never paraphrased:

> geometry/motion era-law typed; PRESS START pixels = synthetic silhouette (checkerboard stand-in, NOT art); banner/tiles/rings/pulse = absent-on-synth (fail-loud binds), NOT era pixels; no synthetic-color placeholder in an owner-judgment frame; synth never counts as era art / never substitutes owner pixels (stop-9).

Plus the fourfold labeling law (synth-title §3, PAPER-PROVEN): filename carries `synth` (never the era name `Title_eng`); sidecar `note` field; doc receipt; in-GVRT 0x00 padding pattern — no other suffix convention exists.

## 5. Vision-QA rules (any vision QA, on either rival view)

**Two-independent-images rule (binding):**
1. Determinism double-run FIRST (LEG 1 twice, byte-identical across runs — two independent images); any nondeterminism = harness defect, STOP before the eyeball set (t5 brief §5 stop-8).
2. Any vision QA runs against **two independent images** — never one image twice, never a single-image read presented as a verdict. The seq9/seq8 precedent (primed single-image read + lossy montage derivative = the known-bad class) is the standing warning.
3. Neutral prompts, never primed: describe where to look, never lead toward a verdict.

**Neutral-prompt rule (binding):**
- Canonical prompts: "which element is visible where, and does its position change between these frames?" / "read the alpha ramp you observe at the four mid frames".
- Never "is this beautiful", never "this should look like PSO", never "this doesn't look like PSO".
- **Defect words are forbidden in prompts** — the prompt must never contain: `glitchy`, `broken`, `wrong`, `bad`, `ugly`, `defect`, `not era`, `not like`, `should look like`, `doesn't look like`. Prompts describe position/geometry/motion, not verdicts.

## 6. Paste-ready owner read-in sentence (one command deep)

Paste to the owner at handoff, verbatim:

> Rival view A (this handoff): the SYNTHETIC N=121 capture — six whole-composed 640×480 frames (f=0/30/60/90/119/120, wave anchors 0→127 / 30→255 / 60→127 / 90→0 / 119→120 + wrap 120≡0), byte-identical across the double-run, each showing the same title-present render: PRESS START is a checkerboard silhouette stand-in (NOT art), banner/tiles/rings/pulse are absent-on-synth (fail-loud), nothing else is drawn. Rival view B (the genuine capture): `title-genuine` / `Title_eng` — **absent at live HEAD** (supply census 0/12; the leg is exit-3 loud-UNAVAILABLE, not a render — nothing to show). Your word settles OQ-1 (wave+pulse = tonight's motion set?) and OQ-5 (view_scale 1:1 vs 0.85, never silently fixed) only; era-art acceptance stays STOPPED pending `Title_eng` bytes (supply ask row 13).

## 7. Cite ledger — proof class at live HEAD (write-step HEAD `2e7eae8`; commit-step HEAD re-resolved same-turn, drift disclosed at commit)

| cite | proof class |
|---|---|
| `docs/p3-t5-seat-brief-1.md` @ `73a430e` (§4/§5/§6/§8) | PAPER-PROVEN (git show HEAD; ancestor YES) |
| `docs/p3-era-color-bytework-1.md` @ `0febdd9` (§2/§4/§5) | PAPER-PROVEN (git show HEAD; ancestor YES) |
| `docs/p3-wake-pack-1.md` @ `cc9a0ce` (§9.2 rows 8–9; §9.6 chain end) | PAPER-PROVEN (git show HEAD; ancestor YES) |
| `docs/p2-seq9-datum-1.md` @ `991c27f` (§7 trio rows; remap `54b974f`) | PAPER-PROVEN (git show HEAD; ancestor YES) |
| `docs/p3-t45-consolidate-1.md` @ `3818bf5` (§2/§3) | PAPER-PROVEN (git show HEAD; ancestor YES) |
| `docs/p3-synth-title-1.md` @ `c317ce5` (§1/§4/§5/§6) | PAPER-PROVEN (git show HEAD; ancestor YES) |
| `docs/p3-t5-presheet-1.md` @ `9e752df` + `de04cca` (§2/§3) | PAPER-PROVEN (git show HEAD; ancestor YES) |
| `docs/p3-t4-synth-presheet-2.md` @ `718b545` + `c797bc0` (§6 E4) | PAPER-PROVEN (git show HEAD; ancestor YES) |
| `docs/p3-morning-pack-1.md` §8 rows 8/9/10 | PAPER-PROVEN (git show HEAD) |
| `docs/p3-t45b-intake-1.md` §3/§7 | PAPER-PROVEN (git show HEAD) |
| `host/gx/preview/preview.sh` — subject alternation, OUTDIR refusal, exit-3 channel | PAPER-PROVEN (git show HEAD; **0** `title-synth`/`title-genuine` matches → subject ABSENT) |
| `host/bringup/waiver-header.sha256` = `93f0e5fa…` | PAPER-PROVEN (git show HEAD) |
| title-synth subject + `gx_title` binary + `gx_dl.mk title:` target | **SEAT-TIME-DUE** (Q1 FAIL at live HEAD; T4-gated) |
| T4 landing receipt (k4 11/12 + SG-3 wire-stream golden) | **SEAT-TIME-DUE** (`docs/p3-t4-synth-1.md` ABSENT at live HEAD) |
| T5 landing receipt (terminal k4 = T4 + 1–2; N=121 receipt) | **SEAT-TIME-DUE** (`docs/p3-t5-capture-1.md` ABSENT at live HEAD) |
| Synth pair fnv `0xFC1F1EB79CB71A66` / 65606 B (Q5) — re-hashed same-turn in `docs/p3-supply-preflight-1.md` @ `a280bcd` (PAPER-PROVEN); live re-verify at seat = SEAT-TIME-DUE | PAPER-PROVEN (committed @ a280bcd) + SEAT-TIME-DUE (seat re-greps, never from paper) |
| Title_eng 0 (Q6) — `Title_eng.prs/.gvm` + `title_eng.slices.json` ABSENT per supply-preflight @ `a280bcd` (PAPER-PROVEN); live re-verify at seat = SEAT-TIME-DUE | PAPER-PROVEN + SEAT-TIME-DUE |
| CMPR trio shas `c5dbc75d…`/18011 B · `d5ede9bb…`/29799 B · `0da56e92…`/12082 B | PAPER-PROVEN as cites (seq9-datum §7); live re-verify at seat = SEAT-TIME-DUE |
| Waiver `93f0e5fa`-only law | PAPER-PROVEN (live tree); any move beyond = Scott's explicit OK |
| Submodule gitlink `8369a016f…` | PAPER-PROVEN (git ls-tree same-turn; checkout untouched) |
| Owner word (OQ-1/OQ-5) | **SEAT-TIME-DUE** (owner's eyeball, 0 events) |

## 8. Stops (binding; any ⇒ STOP, receipt, never paper over)

1. OUTDIR-OUTSIDE-REPO (hard stop): captures NEVER written into the repo; preview.sh `:59-60` refuses in-repo OUTDIR **exit-2**; a PNG appearing under the checkout = violation, never commit proof frames.
2. `title-genuine` with no bytes ⇒ owner-eyeball STOP; tonight's eyeball artifact = SYNTHETIC-marked N=121 capture only; synth never counts genuine in any gate receipt.
3. PREREQ-T4 HOLD (Q1) / T4 receipt missing SG-3 golden (Q2) ⇒ does not start / escalate.
4. v8 unlanded / probe not green (Q3) ⇒ does not start (live: waiver `93f0e5fa…` present ✓).
5. Post-v8/post-T4 re-grep duty — every figure re-run at seat HEAD before typing; k4 intake from T4's receipt.
6. Driver-side pump temptation ⇒ STOP — present rung needs no input, wave is frame-driven.
7. Any pin move (gitlink `8369a016f`; CMPR trio `c5dbc75d…`/18011 B · `d5ede9bb…`/29799 B · `0da56e92…`/12082 B; L9 fnvs; supply goldens; driver 42; hg3/menu/logo/frames meters) ⇒ collision STOP, disclose, revert, never re-pin blind.
8. Capture nondeterminism (double-run) or input-archive fnv ≠ `0xFC1F1EB79CB71A66` (Q5) ⇒ STOP before launching the eyeball set.
9. view_scale 0.85 (OQ-5) silently fixed ⇒ STOP — owner-eyeball settlement, not a seat edit.
**Waiver law (t45b §4 / ledger §F):** waiver header moves ONLY as `93f0e5fa…` (v8-batch landing, ruled); any hash move beyond `93f0e5fa…` needs Scott's explicit OK.

## 9. Honest limits

- This contract is a paper handoff. No build, no launch, no capture, no decoder run performed by this lane; every subject-side law is a paper cite, marked SEAT-TIME-DUE where it cannot be verified against the committed tree.
- The WITNESS bindings in §3 bind the honesty caption's color-law statement. The synth frames themselves show **no era pixels** — banner/tiles/rings/pulse are absent-on-synth; the six frames are silhouettes. Era-art acceptance remains STOPPED pending `Title_eng` bytes (supply ask row 13 stands).
- Row 9 (menutext01_e[10]) is the only corrected value: the census annex EF7B value (222,247,247,255) is VOID; only (222,222,222,255) is printable. hyouji_a[1] (0,119,136,0) is BYTE-CONFIRMED as bank-0x40 byte but SUPPLY-GATED for chrome (A-1 trio) — never print it as a chrome-frame expectation.
- Any deviation from this contract's cited plan ⇒ ERRATA-6, never silent absorption. Sibling lanes may land doc commits mid-lane; re-resolve HEAD at write and commit step and disclose drift.

*Claims==stat: docs/p3-eyeball-pack-1.md (1 file)*
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-eyeball-pack-1.md:16 needle "subject alternation `window|dl|menu|logo|logo-genuine|frames-genuine`" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-eyeball-pack-1.md:133 needle "subject alternation … 0 `title-synth`/`title-genuine` matches → subject ABSENT (adapted needle; JSON cited_text confirms assertion at :133)" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
