# P3-T5-WAKEPREP-1 — T5 wake-fire prep (ZERO-BUILD)

**Write-step HEAD:** `95d44b9` (re-resolved same-turn at write; commit-step re-resolved same-turn at commit). Branch `main`. ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; committed reads only (`git show HEAD:` / `git ls-tree` / `git log` / `git status --porcelain`); working tree never read as source (read-only filename listing + fnv of `host/bringup/local_assets/`, never hashed for verdicts beyond path-class/fnv); submodule gitlink `8369a016f…` ls-tree same-turn, checkout untouched; in-flight sibling docs cited read-only, never staged or touched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity. Claims==stat: docs/p3-t5-wakeprep-1.md (1 file).

**Scope:** bake the T5 rung's wake-level dispatch so the back half is fully typed — T5 is the only rung without a wakeprep (T2/T3/BK/T6a/T4-synth wake-preps exist; T5 did not at write-step). Trigger = T4-synth landed; this doc records the trigger state at write-step and bakes a paste-ready SYNTH-LINE-ONLY dispatch paragraph + VERIFY-NOW block + conditional rows + caps. Precedent: `docs/p3-t4synth-precheck-1.md` (`5e3e2fe`) — the T4-synth wake-prep analog, cited for format because the T3/T4synth wakeprep docs are in-flight/absent at HEAD (no `^P3-T3-WAKEPREP-1` / `^P3-T4SYNTH-WAKEPREP-1` subject exists; `git log --all -- <paths>` empty). T5-side authority = `docs/p3-t5-seat-brief-1.md` (`73a430e`) + `docs/p3-t5-arm-1.md` (`08a9ab2`, stamped `95d44b9`) + `docs/p3-t5-dblrun-card-1.md` (via reaudit `3aab964..2c6f58e`) + `docs/p3-t45-consolidate-1.md` (`3818bf5`) + `docs/p3-t45-post-land-recheck-1.md` (`593bc64`).

**CRITICAL DISCLOSURE (read first):** at write-step the T4-synth rung is UNLANDED (anchored `^P3-T4-SYNTH-1 ` == 0; receipt `docs/p3-t4-synth-1.md` absent; title surface 0s — all live-verified this turn), the pointer doc `593bc64` reads **POINTER-ACTIVE, T4/T5 SEAT-READY: NO** (gate not met), and the BYTES gate (Title_eng) is OPEN with 0/12 supply census. **T5 is PARKED at write-step. Do NOT dispatch T5 at HEAD.** This doc is paper-only: it bakes the dispatch so the back half is fully typed, and records the exact upgrade path once the gates flip.

---

## §1 — T5 dispatch-readiness table (live @ HEAD `95d44b9`, re-verified this turn)

| # | Row | Command | Live @ `95d44b9` | Verdict |
|---|---|---|---|---|
| R1 | Trigger: T4-synth landed | `git log --format=%s \| grep -cE '^P3-T4-SYNTH-1 '` | **0** (anchored) | **FALSE — T4 UNLANDED** |
| R2 | T4 receipt present | `git show HEAD:docs/p3-t4-synth-1.md` | fatal (`path … does not exist`) | **FALSE — receipt absent** |
| R3 | Title surface (Q1) | `git ls-tree HEAD host/gx/dl/ \| grep -c title` | 0 (13 entries, no title) | **FALSE — Q1 shape 0** |
| R4 | preview.sh title subjects | `git show HEAD:host/gx/preview/preview.sh \| grep -c 'title-synth\|title-genuine'` | 0 (six-subject case `:54`) | **FALSE** |
| R5 | gx_dl.mk `title:` target | `git show HEAD:host/gx/dl/gx_dl.mk \| grep -c 'title:'` | 0 | **FALSE** |
| R6 | gx_title_driver.cpp present | `git show HEAD:host/gx/dl/gx_title_driver.cpp \| grep -c 'GX_TITLE_'` | fatal (file absent) | **FALSE** |
| R7 | BYTES gate — Title_eng | `ls host/bringup/local_assets \| grep -ci Title_eng` | **0** (0/12 census unchanged) | **OPEN — owner blocker (A1 row, consol-2)** |
| R8 | Synth pair present (Q5) | `ls host/bringup/local_assets \| grep -c title_synth` + fnv1a64 | **2** (`title_synth.gvm` 65606 B, fnv `0xFC1F1EB79CB71A66`; `title_synth.slices.json` 607 B, fnv `0xEB23B61F7CBA5376`) | **PASS — expected (synth silhouette only)** |
| R9 | EXPLICIT pointer | `git log --oneline -1 -- docs/p3-t45-post-land-recheck-1.md` | **593bc64** — POINTER-ACTIVE, **T4/T5 SEAT-READY: NO** | **NOT MET — dispatch blocked** |
| R10 | Waiver law | `git show HEAD:host/bringup/waiver-header.sha256 \| cut -c1-8` | `93f0e5fa` | **PASS — STANDS** |
| R11 | Gitlink | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | **PASS — held** |
| R12 | Dirt state | `git status --porcelain \| grep -c '^ M'` | **0** (trio LANDED via b21b669) | **PASS** |
| R13 | Untracked shape | `git status --porcelain \| grep '^??'` | 5 build/ dirs + `scratch/` (sibling docs all committed) | **Shape only — do not chase ghost dirt** |
| R14 | Driver meters | gx_logo_driver.cpp naive CHECK / call-site | **42 / 41** (UNMOVED) | **PASS — Δ0** |
| R15 | hg3 truth / label | `hg3_trial_test.cpp` CHECK( count / grep -vc '#' | **64 / 63** | **T3 UNLANDED — queue-expected post-T3 = 68/67** |
| R16 | g9_log cap | `hg3_trial_seam.cpp` `g9_log[256]` @`:28` | **256 @:28** | **T3 UNLANDED — queue-expected post-T3 = 512** |
| R17 | RB_CANARY_MAX @`:57` | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` | **`#define RB_CANARY_MAX 12`** | **LANDED (b21b669) — post-R-c' truth** |
| R18 | menu driver lines | `wc -l` HEAD | **616** (+178/−17 vs 471) | **LANDED (b21b669)** |
| R19 | preview.sh lines | `wc -l` HEAD | **342** | **LANDED (b21b669)** |
| R20 | Menu preview | b21b669 message | **19/19** (+ run.sh rc=0) | **LANDED — post-R-c' truth** |

**Legs synth-possible vs bytes-required (per dblrun reaudit rows `3aab964..2c6f58e`):**

| Leg | Scope | Status @ `95d44b9` |
|---|---|---|
| **LEG 1 — SYNTH blink leg** (N=121, `GX_TITLE_EXIT=121`, title-synth subject) | Synth-only; the one tonight-legal capture; byte-free (record-0xA silhouette); still **T4-gated** (Q1/Q2) | **SYNTH-POSSIBLE — T4-gated** (not dispatchable until T4 lands) |
| **LEG 2 — GENUINE availability probe** (`title-genuine`, `GX_TITLE_EXIT=121`, era names) | Expected exit-3 loud-UNAVAILABLE while Title_eng absent (census 0/12/13); ANY other exit = STOP; only legitimate genuine run tonight | **BYTES-REQUIRED — exit-3 expected** (title-genuine absent pre-T4 anyway; bytes gate A1 open) |
| **LEG 3 — genuine N-variants** (`GX_TITLE_EXIT=171` / `=901`, pulse/ring) | NOT tonight; owner-supply gated; never synth-substituted | **BYTES-REQUIRED — NOT tonight** |
| Dblrun double-run + wire-stream gate | seat-time; function of T4's emitter bytes; no expected values typed | **SEAT-TIME-DUE — gated on T4 landing** |
| Eyeball set f=0/30/60/90/119/120 | post-LEG-1; SYNTHETIC-marked honesty captions; MEDIA attach; owner word settles OQ-1/OQ-5 only | **SEAT-TIME-DUE — post-LEG-1, synth-only** |

**Dispatch gate:** NOT met at `95d44b9` (R1–R6 all FALSE, R7 OPEN, R9 NOT MET). T5 stays **PARKED**.

---

## §2 — Paste-ready T5 dispatch GOAL paragraph (SYNTH-LINE ONLY — LEG 1; LEG 2/3 stay byte-gated)

**Do NOT paste before the dispatch gate (§1 R1/R2/R9 + §3 VERIFY-NOW block) is met.** Paste-ready form (dispatch-gate inline):

> Execute docs/p3-t5-seat-brief-1.md (73a430e — re-resolve at wake via `git log --oneline -1 -- docs/p3-t5-seat-brief-1.md`; wake value governs) VERBATIM at T4-landing HEAD — brief = authority, this doc = trigger only. SEAT 9 T5-capture N=121, 1–2 typ/2 cap, HARD CAP 35 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t45-consolidate-1.md (3818bf5 — §2 T5 section + §3 shared owner-eyeball trigger, frames 0/30/60/90/119/120 whole-element 640×480 renders via preview.sh title-synth, OUTDIR outside repo, SYNTHETIC-marked honesty captions, MEDIA: attach, neutral prompts; owner word settles OQ-1/OQ-5 only).
>
> **SYNTH-LINE ONLY.** Dispatch LEG 1 ONLY (`GX_TITLE_EXIT=121 sh host/gx/preview/preview.sh title-synth 1` — N=121 full `frame%120` period + wrap f=120≡f=0; blink ±0 leg + planted wrong-texid canary, permanent-vs-trip-only per t45 OQ-1; terminal k4 = T4 receipt figure (11 or 12, from the receipt, never paper) + 1–2 = 12–14 envelope per ps2 §3). LEG 2 (`title-genuine` exit-3 probe) and LEG 3 (N=171/N=901 genuine) **STAY BYTE-GATED** — do NOT dispatch them; they remain gated on Title_eng supply (A1 row, open at write-step).
>
> **FAIL-CLOSED law (verbatim):** genuine/menu suite legs run ONLY through host/gx/preview/preview.sh subjects, which export the gitignored local_assets env (GX_MENU_FON etc.); direct binary launches fail CLOSED by design — a missing-asset failure is NOT a code regression, rerun via the subject, never stop the seat on it.
>
> **Post-R-c' meters (baked at wake — re-verify, never retype):** RB_CANARY_MAX **12** @`:57` (b21b669, LANDED) · menu driver `gx_menu_driver.cpp` **616 L** (b21b669, LANDED) · logo driver `gx_logo_driver.cpp` **1787 L**, naive CHECK **42** / call-site **41** UNMOVED (Δ0) · menu preview **19/19** (b21b669, LANDED) · preview.sh **342 L** (b21b669, LANDED) · hg3 **63 truth / 64 label** (T3 UNLANDED — queue-expected post-T3 68/67) · g9_log **256 @:28** (T3 UNLANDED — queue-expected 512) · waiver **93f0e5fa** · gitlink **8369a016f** · dirt **0 M** (trio LANDED) · untracked shape **5 build/ dirs + scratch/** (sibling docs committed) · supply pair **2/2** (`title_synth.gvm` fnv `0xFC1F1EB79CB71A66`, 65606 B) · Title_eng **0/12 — OPEN**.
>
> **DISPATCH-GATE (inline, do NOT paste before met):** (1) `git log --format=%s | grep -cE '^P3-T4-SYNTH-1 '` ≥ 1 · (2) receipt `docs/p3-t4-synth-1.md` present with k4 = 11 or 12 (grep figure) + SG-3 wire-stream golden present (fnv1a64 color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120) · (3) title surface ≥ 1 (ls-tree title ≥ 1 / preview.sh `title-synth|title-genuine` ≥ 1 / mk `title:` ≥ 1 / gx_title_driver.cpp `GX_TITLE_` ≥ 1) · (4) pointer doc `docs/p3-t45-post-land-recheck-1.md` verdict = READY-AT-LANDING (or errata folded) · (5) Q5 supply pre-launch gate PASS (pair 2/2 + fnv) · (6) Q6 era-art gate 0/12 (synth-only — NOT a blocker for LEG 1) · (7) OUTDIR laws present (`never committable` + `subject unavailable`). If ANY gate row is absent/unmet, T5 stays PARKED — do NOT dispatch; wait for the T4 lane or route to the m3u lane.

**Note:** the arm card's GOAL paragraph (`docs/p3-t5-arm-1.md` §1) dispatches the full T5 brief VERBATIM at landing HEAD. This wakeprep's §2 GOAL narrows that to the synth-line only (LEG 1) — LEG 2/3 stay byte-gated — because the bytes gate is OPEN at write-step. The full dispatch (LEG 1 + LEG 2) is the **bytes-arrive upgrade path** (§4 row B), not the write-step form.

---

## §3 — VERIFY-NOW block (anchored predecessor greps; all rows exact commands, verdict labels per row)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                             # <L> — record in wake receipt
# anchored subject gate (tip-position; T4 landing commit must be the tip):
git log --format=%s | grep -cE '^P3-T4-SYNTH-1 '                                 # expect >=1 at T4 landing; LIVE 0 — EXPECTED-AT-LANDING (anchored law — the unanchored `grep -i 'P3-T4-SYNTH-1'` prints 4 false hits from unrelated commit bodies; do NOT use it)
# T4 receipt gate (receipt = k4 + SG-3 golden; absent => STOP-escalate to T4 lane, never invent):
git show HEAD:docs/p3-t4-synth-1.md | grep -E 'k4|SG-3|golden'                   # expect receipt present; LIVE fatal — EXPECTED-AT-LANDING
# title surface gate (Q1):
git ls-tree HEAD host/gx/dl/ | grep -c title                                    # expect >=1; LIVE 0 — EXPECTED-AT-LANDING
git show HEAD:host/gx/preview/preview.sh | grep -c 'title-synth\|title-genuine'  # expect >=1; LIVE 0 — EXPECTED-AT-LANDING
git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'title:'                            # expect >=1; LIVE 0 — EXPECTED-AT-LANDING
git show HEAD:host/gx/dl/gx_title_driver.cpp | grep -c 'GX_TITLE_'               # expect >=1; LIVE fatal — EXPECTED-AT-LANDING
# pointer gate (verdict READY-AT-LANDING required before dispatch):
git log --oneline -1 -- docs/p3-t45-post-land-recheck-1.md                      # expect 593bc64 (or newer); LIVE 593bc64 — VERIFY-NOW-PASSED (pointer doc LANDED)
git show HEAD:docs/p3-t45-post-land-recheck-1.md | grep -E 'SEAT-READY|POINTER-ACTIVE'   # expect POINTER-ACTIVE + SEAT-READY: NO at write-step — NOT MET (do NOT dispatch)
# bytes gate (A1 — owner blocker):
ls host/bringup/local_assets | grep -ci Title_eng                                # expect 0 (synth-only) or >0 (bytes arrived — upgrade path §4 row B); LIVE 0 — EXPECTED-AT-LANDING for LEG 2
# supply pre-launch gate (Q5 — pair + fnv; PASS regardless of T4 landing):
ls host/bringup/local_assets | grep -c title_synth                              # expect 2; LIVE 2 — VERIFY-NOW-PASSED
# authority chain (re-resolve at wake; wake value governs):
git log --oneline -1 -- docs/p3-t5-seat-brief-1.md                              # expect 73a430e (or newer); LIVE 73a430e — VERIFY-NOW-PASSED
git log --oneline -1 -- docs/p3-t45-consolidate-1.md                            # expect 3818bf5 (or newer); LIVE 3818bf5 — VERIFY-NOW-PASSED
# post-R-c' meter proofs (live-verified at 95d44b9):
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'                      # expect #define RB_CANARY_MAX 12 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l                            # expect 616 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('                  # expect 42 UNMOVED — VERIFY-NOW-PASSED
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^\s*#'   # expect 63 truth — T3 UNLANDED (expect 67 at post-T3) — EXPECTED-AT-LANDING
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect g9_log[256] @:28 — T3 UNLANDED (expect cap 512) — EXPECTED-AT-LANDING
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                     # expect 93f0e5fa — VERIFY-NOW-PASSED
git ls-tree HEAD external/pso-decomp                                           # expect 8369a016f… — VERIFY-NOW-PASSED
git status --porcelain | grep -c '^ M'                                          # expect 0 (trio LANDED) — LIVE 0 — VERIFY-NOW-PASSED
git status --porcelain | grep '^??'                                            # expect 5 build/ dirs + scratch/ (shape only) — LIVE 6 lines — VERIFY-NOW-PASSED
```

**Landing-message gate (T5 receipt, authoritative on subject drift):** the `P3-T5-CAPTURE-1` commit message MUST carry verbatim — (1) `terminal k4 <12|13|14> pinned` (+1–2 legs: blink ±0 + wrong-texid canary) · (2) `double-run byte-identical` (fnv pair) · (3) `wire-stream fnv == T4 receipt golden <figure>` · (4) `LEG2 title-genuine exit-3 proven` (or LEG 2 NOT dispatched — bytes-gated — disclosed) · (5) `battery Δ0 per §7` · (6) `eyeball set f=0/30/60/90/119/120 staged per §6`. If absent, do NOT trust the landing — re-grep the commit's own files, do NOT dispatch T5 against an unproven message.

**Live reality at HEAD (`95d44b9`):** T4 unlanded; receipt absent; title surface 0s; pointer gate NOT met; bytes gate OPEN; T5 stays PARKED. **Do NOT dispatch T5.**

---

## §4 — Conditional rows

**A. T4-synth LANDED** (anchored `^P3-T4-SYNTH-1 ` == 1 at tip + receipt `docs/p3-t4-synth-1.md` present with k4 11/12 + SG-3 golden + title surface ≥ 1 + pointer READY-AT-LANDING) → dispatch T5 **SYNTH-LINE ONLY** per §2 GOAL paragraph; consolidation per docs/p3-t45-consolidate-1.md (`3818bf5`) §2 T5 section + §3 shared owner-eyeball trigger. LEG 2/3 stay byte-gated (§2 note).

**B. Bytes arrive** (Title_eng.prs / .gvm present in local_assets — `ls host/bringup/local_assets | grep -ci Title_eng` > 0) → **upgrade path**: bytes gate (A1) closes; LEG 2 `title-genuine` flips from exit-3 probe to **genuine capture** (N=121 full-look; era-art acceptance unblocks); T5 dispatch becomes full (LEG 1 + LEG 2); owner-eyeball era-art acceptance unblocks; the synth-line-only form is superseded by the full-look dispatch per the seat brief VERBATIM (the arm card's full dispatch is the bytes-arrive form). Bytes arrival also closes the A1 row (consol-2) and unblocks owner-eyeball era-art acceptance (supply-ask row 13).

**C. T4 NOT landed** (any §3 row 1–3 FAIL, or receipt absent/missing k4/SG-3 golden) → T5 PARKED; chain halts at T4; do NOT dispatch; wait for the T4 lane (m3u lane producing the pointer doc + T4 receipt); re-check at wake. Golden absent ⇒ STOP-escalate to T4 lane, NEVER invent baseline numbers.

**D. Pointer gate unmet** (doc present but verdict ≠ READY-AT-LANDING) → do NOT dispatch; wait or route to the m3u lane. The cards' own text: "if the verdict is missing/unready at wake, do NOT dispatch — wait or route to the m3u lane."

**E. Bytes gate OPEN but T4 landed** (§1 R7 OPEN, R1–R3 PASS) → dispatch synth-line only (§2); LEG 2/3 remain byte-gated; do NOT dispatch LEG 2; disclose in wake receipt that LEG 2 is gated on Title_eng supply.

**F. Bytes gate OPEN + T4 not landed** (the write-step state) → T5 fully PARKED; no GO flips; this doc is the back-half bake only.

---

## §5 — Caps / minute-gates

From `docs/p3-t5-seat-brief-1.md` §1 (`73a430e`):
- **Events:** typical **1–2** / **cap 2** (§8 row 9). One commit: landing receipt `docs/p3-t5-capture-1.md` (terminal k4 + double-run fnv pair + wire-stream-vs-T4-golden verdict + LEG 2 exit-3 proof line) **or** stop-datum.
- **HARD CAP 35 min seat wall-clock** → commit PARTIAL with explicit NOT-seat-ready rows (command + expected vs observed); never push, never exceed 2 events, never launch past cap without a receipt line.
- **Wake-card law:** 30-min HARD CAP per wake-card (wake-cards-45-1 provenance) — the wake itself stays inside 30 min; the seat brief's 35-min cap governs the seat event, not the wake.
- **Zero capture bytes, zero PNGs committed** (§5 stop-1); captures stay under `/tmp` OUTDIR path-class, never in repo.

---

## §6 — Verdict

**T5-WAKEPREP-READY-SYNTH-ONLY.**

The back half is fully typed: §1 dispatch-readiness table (R1–R20, all live-verified at `95d44b9`), §2 paste-ready SYNTH-LINE-ONLY dispatch GOAL paragraph (LEG 1 only; LEG 2/3 stay byte-gated; FAIL-CLOSED law verbatim; post-R-c' meters baked), §3 VERIFY-NOW block (anchored predecessor greps + landing-message gate), §4 conditional rows (A: T4 landed → synth-line dispatch; B: bytes arrive → full-look upgrade; C: T4 not landed → PARKED; D: pointer unmet → wait/route; E: bytes open + T4 landed → synth-only; F: write-step state → PARKED), §5 caps/minute-gates. **At write-step the dispatch gate is NOT met (R1–R6 FALSE, R7 OPEN, R9 NOT MET) — T5 is PARKED; this doc records the exact upgrade path.** No GO flips; no dispatch; no LEG 2/3; no Title_eng fabrication.

**Discipline:** zero builds, zero launches, zero capture runs; committed reads only (`git show HEAD:` / `git ls-tree` / `git log` / `git status --porcelain`); working tree never read as source (read-only `local_assets/` listing + fnv); submodule gitlink `8369a016f` untouched, checkout never touched; in-flight sibling docs (`p3-432-delta-1.md`, `p3-t4b-reaudit-1.md`, `p3-t3-wakeprep-1.md`, `p3-t4synth-wakeprep-1.md`, `p3-l2-runbook-1.md`, `p3-t2-wakeprep-1.md`) cited read-only, never staged or touched; own-path add exactly `docs/p3-t5-wakeprep-1.md`; no -A/amend/push/kanban; disc paths never printed; local_assets path-class only; Scott Lowry identity. Claims==stat: docs/p3-t5-wakeprep-1.md (1 file).
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t5-wakeprep-1.md:18 needle "0 (six-subject case `:54`)" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
