# P3-T45-POST-LAND-RECHECK-1 — the pointer doc the T4/T5 arm cards name (docs only, ZERO-BUILD, 2026-12-01)

**This IS the post-land recheck pointer the t4/t5 arm cards name.** It is the file both cards' EXPLICIT pointer line names by exact path — `docs/p3-t45-post-land-recheck-1.md` — the file the errata (`c253a39`, E-9) declared ABSENT at its write-step and the sweep (`b34052a`, E-9) confirmed ABSENT at `4a4efc3`. It exists now. It is NOT itself a substitute for the dispatch decision: it is the pointer that, once present and self-named, extinguishes the false "pointer doc ABSENT" abort — while the dispatch gate it carries (verdict READY-AT-LANDING) remains honestly NOT met at this HEAD. **No GO is fabricated.**

**Alias line (pointer name → the three-document chain):** the pointer name `docs/p3-t45-post-land-recheck-1.md` resolves to this three-document chain, in order of authority:

1. **CONVICTION** — `docs/p3-t45-postland-1.md` @ `23b251a` (post-landing recheck; per-row CONFIRMED/SHIFT/BROKEN at HEAD `684405a`);
2. **CORRECTION** — `docs/p3-t45-errata-1.md` @ `c253a39` (adopt-and-correct; 14 FAIL + 2 SHIFT rows re-typed at HEAD `7ceddd4`);
3. **CONFIRMATION-WITH-AMENDMENTS** — `docs/p3-t45-sweep2-1.md` @ `b34052a` (second-sweep CONFIRM of the errata; 3 REFUTED rows + 1 MOVED-BY-E1E2 class; verdict T45-ERRATA-REFUTED-AT).

**Consumption rule (binding):** sweep2 (`b34052a`) WINS conflicts over the errata (`c253a39`). The errata's rows apply ONLY with sweep2's corrections applied:
- RB_CANARY_MAX is **8** @`:57` (NOT 7 — stale pre-E1 value);
- dirt-state is **0 M** at HEAD (NOT 1 M — the sibling in-flight E2 hunk landed at `aad13b8`);
- **E2 LANDED** at `aad13b8` (menu preview rc=0 **14/14 PASS** post-E2, incl new id-8 CA-A3-2 canary rc=9 REJECTED; driver 1780→1787 lines, comment-only, TI 0.2625 / CANARY 0.6851; errata's "E2 still UNLANDED" disclosure is stale);
- **menu preview 14/14** met post-E2 — while the **run.sh menu SUITE legs stay 13/13 until R-c lands** (leg-count law per `docs/p3-canary-ladder-1.md` @ `611403f`; file-grep count ≠ run.sh meter; R-c's 14/14 target = roster 1..12 + A88C5A36 chrome-page CHECK);
- R-c **still UNLANDED** (A88C5A36 0 · 0.4964 0 · roster 1..8 · RB_CANARY_MAX 8 ≠ 12).

The conviction's (`23b251a`) rows that sweep2 did not refute remain CONFIRMED-GO; every FAIL row remains blocked (T2/T3/R-c/T4 unlanded). No row is flipped to GO by fiat.

**Verdict (honest, this HEAD):** **POINTER-ACTIVE — T4/T5 SEAT-READY: NO (gates named).** This file is present and self-named; the false ABSENT abort is extinguished. The dispatch gate — pointer verdict READY-AT-LANDING — is NOT satisfied: neither T4 nor T5 may dispatch at this HEAD. Do NOT read this doc as authorization.

Method: committed reads `git show HEAD:` / `git ls-tree` / `git grep` / `git log --oneline` only; working tree never read as source; era reads object-level at pin `8369a016f` (submodule checkout untouched, never checked out); local_assets path-class listing + fnv pre-gate computation only (never contents as source); no builds, no launches, no capture runs, no writes outside this doc. Identity: Scott Lowry.

**Write-step HEAD re-resolved same-turn at write: `264f14a` (`git rev-parse HEAD`).** Drift since write: 7 docs-only sibling commits landed (`8ced82e` T2-HUNKRETYPE-1 → `4bb3ab4` T9C-STALENESS-1 → `282a817` FILEMAP-1 → `1cc22a8` BK-T6A-HUNKRETYPE-1 → `6d10938` WAVE-ADOPT-1 → `88edd5c` WAVE-ADOPT-2 → `b4f8aed` WAKE-CARDS-45-1 — host/ diff EMPTY, zero code delta); commit-step HEAD re-resolved same-turn at commit: **`b4f8aed`** — every absolute below re-verified identical at `b4f8aed` (hg3 truth 63/label 64 · cap 256 @:28 · RB_CANARY_MAX 8 @:57 · driver 42/1787 · menu 471 lines · subjects 0 · dirt 0 M · waiver `93f0e5fa…` · gitlink held · title surface 0s). Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched. All cited shas `merge-base --is-ancestor` YES same-turn: `23b251a` `c253a39` `b34052a` `611403f` `aad13b8` `3f453c7` `b8ff685` `08a9ab2` — 8/8 YES. `93f0e5fa…` disclosed as waiver-LAW value, never ancestor-claimed. No -A, no amend, no push, no kanban, no builds; disc paths never printed; local_assets path-class only; sibling untracked docs stayed out (only `build/**` + `scratch/` remain untracked at commit step; my own target file untracked-before-commit), cited read-only.

## 1. The cards' exact pointer needle text (verbatim — quoted so a wake's grep of THIS file satisfies it)

T4 arm card `docs/p3-t4-arm-1.md` @ `b8ff685`, §3 EXPLICIT pointer (verbatim):

> - **EXPLICIT pointer:** `docs/p3-t45-post-land-recheck-1.md` verdict must be **READY-AT-LANDING** (or its errata folded into the landing receipt) **BEFORE dispatch** — the m3u lane is producing that doc now; if the verdict is missing/unready at wake, do NOT dispatch — wait or route to the m3u lane.

T5 arm card `docs/p3-t5-arm-1.md` @ `08a9ab2`, §3 EXPLICIT pointer (verbatim):

> - **EXPLICIT pointer:** `docs/p3-t45-post-land-recheck-1.md` verdict must be **READY-AT-LANDING** (or its errata folded) before dispatch — m3u lane producing now; T5 cannot legitimately dispatch against a broken T4 receipt (T4-side gate applies to T5).

The errata's E-9 phrasing of the condition (verbatim, `docs/p3-t45-errata-1.md` @ `c253a39`):

> both arm cards require the m3u lane's `docs/p3-t45-post-land-recheck-1.md` verdict READY-AT-LANDING (or its errata folded into the landing receipt) **BEFORE dispatch**.

**Needle resolution (honest):** a wake greps this filename inside this file and finds it — the ABSENT condition is extinguished by presence + self-naming. The **READY-AT-LANDING verdict itself is NOT met** (see §3/§4 gates): this doc's verdict line reads POINTER-ACTIVE with SEAT-READY: NO. A wake that requires the READY-AT-LANDING verdict to dispatch must therefore NOT dispatch T4 or T5 at this HEAD; the cards' own text says "if the verdict is missing/unready at wake, do NOT dispatch — wait or route to the m3u lane." This is the correct outcome — not a defect — and it is the same verdict the cards' abort rows encode.

## 2. Current seat-readiness verdict per card (VERIFY-NOW rows — exact grep + live value at HEAD `b4f8aed`, this turn)

### 2.1 T4 — `docs/p3-t4-arm-1.md` @ `b8ff685` — **NOT-READY**

Gates (in order; any unmet gate ⇒ T4 stays PARKED):

| # | gate | exact grep | expected at landing | live HEAD `b4f8aed` | verdict |
|---|---|---|---|---|---|
| T4-G1 | R-c landed (12-canary) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -n 'define RB_CANARY_MAX'` | `12` @`:57` | **`8` @`:57`** (post-E1 `3f453c7`; roster 1..8; menu naive 8 / call-site 7; A88C5A36 0; 0.4964 0; menu wc 471) | **NOT MET** |
| T4-G2 | T2 landed | `git log --format=%s \| grep -m1 -E '^P3-T2-SEAT-1 '` | ≥1 | **0 hits** | **NOT MET** |
| T4-G3 | T3 landed — cap | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\\[' \| head -1` | `512` (T3's flip) | **`256` @`:28`** (`const char *g9_log[256]; int g9_log_n;`) | **NOT MET** |
| T4-G4 | T3 landed — hg3 truth | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep 'CHECK(' \| grep -vc '^\\s*#'` | truth **67** (label **68**) | **truth 63** (label 64) | **NOT MET** |
| T4-G5 | Title-surface absent-precondition (T4 supplies, P10) | `git ls-tree HEAD host/gx/dl/ \| grep -c title` / `git show HEAD:host/gx/dl/gx_dl.mk \| grep -c 'title:'` / `git show HEAD:host/gx/preview/preview.sh \| grep -c 'title'` / `git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/` / `git show HEAD:host/gx/dl/gx_title_driver.cpp` | all **0** / file ABSENT (pre-T4 state) | **0** / **0** / **0** / **0 hits** / **file ABSENT** (git grep `GX_TITLE_` → 0 hits) | **CONFIRMED (precondition held)** — T4 not yet landed, as expected |
| T4-G6 | Supply pair (abort row 2) | `ls host/bringup/local_assets \| grep -c title_synth` | **2** (`title_synth.gvm` + `.slices.json`) | **2** | **MET** |
| T4-G6b | Supply fnv (abort row 2) | fnv1a64 repo prime `0x100000001B3` / offset `0xCBF29CE484222325` of `title_synth.gvm` | `0xFC1F1EB79CB71A66` (65606 B) | **`0xFC1F1EB79CB71A66`** (65606 B) | **MET** |
| T4-G7 | SG-1 era re-extract (abort row 3) | object-level at pin `8369a016f`, ps2 §1.1 tip ranges | payloads byte-for-byte | 5/5 ranges CONFIRMED (one line-cite SHIFT `[10]` tip `:112`→`:113`, +1) | **MET (needle-not-line)** |
| T4-G8 | Title_eng (shared supply gate — T5 card abort row 2; synth-only stop-9) | `ls host/bringup/local_assets \| grep -ci Title_eng` | **0** | **0** | **MET** |

T4 **NOT-READY**: gated on R-c landing 12-canary (RB_CANARY_MAX 12 @`:57`, roster 1..12, A88C5A36 chrome-page CHECK) **and** T2 (`P3-T2-SEAT-1`) **and** T3 (`P3-T3-SEAT-1`, cap 512 @`:28`, truth 67/label 68). Abort row 1 (T2/T3 unlanded) FIRES. Pointer-doc ABSENT abort: **EXTINGUISHED** by this file's presence + self-naming. Dispatch NOT authorized — do NOT dispatch T4 at this HEAD.

### 2.2 T5 — `docs/p3-t5-arm-1.md` @ `08a9ab2` — **NOT-READY**

Gates:

| # | gate | exact grep | expected at landing | live HEAD `b4f8aed` | verdict |
|---|---|---|---|---|---|
| T5-G1 | T4 landed — subject | `git log --format=%s \| grep -m1 -E '^P3-T4-SYNTH-1 '` | ≥1 | **0 hits** | **NOT MET** |
| T5-G2 | T4 receipt — k4 | `git show HEAD:docs/p3-t4-synth-1.md \| grep -E 'k4'` | k4 = **11 or 12** (B4/OQ-1; figure from receipt, never paper) | **file ABSENT** (`fatal: path 'docs/p3-t4-synth-1.md' does not exist in 'HEAD'`); k4 intake = 0 | **NOT MET** |
| T5-G3 | T4 receipt — SG-3 golden | `git show HEAD:docs/p3-t4-synth-1.md \| grep -E 'SG-3\|golden'` | fnv1a64 color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120 present | **file ABSENT** | **NOT MET** |
| T5-G4 | Title surface (Q1 shape) | `git ls-tree HEAD host/gx/dl/ \| grep -c title` / `git show HEAD:host/gx/dl/gx_dl.mk \| grep -c 'title:'` / `git show HEAD:host/gx/preview/preview.sh \| grep -c 'title-synth\|title-genuine'` / `git show HEAD:host/gx/dl/gx_title_driver.cpp \| grep -c 'GX_TITLE_'` | each **≥1** (`gx_title_dl.h` + `gx_title_driver.cpp` ≥2 files) | **0 / 0 / 0 / file ABSENT** (git grep `GX_TITLE_` → 0 hits) | **NOT MET** |
| T5-G5 | Title_eng supply gate (abort row 2, stop-9) | `ls host/bringup/local_assets \| grep -ci Title_eng` | **0** (synth-subset ONLY, synthetic-marked) | **0** | **MET** (held) |
| T5-G6 | Supply pair + fnv (abort row 3) | `ls host/bringup/local_assets \| grep -c title_synth` + fnv | **2** + `0xFC1F1EB79CB71A66` (65606 B) | **2** + `0xFC1F1EB79CB71A66` | **MET** |
| T5-G7 | Double-run seat leg (§3/§7) | seat-only capture run — zero-build forbids at this HEAD | LEG 1 twice, byte-identical; nondeterminism ⇒ STOP | **NOT-RECHECKED** (seat-only) | **NOT MET (named NO)** |
| T5-G8 | Wake-pack row 9 gate text (double-run + wire-stream + OUTDIR + waiver) | OUTDIR hard stop `:60` exit-2 + exit-3 `:40` + waiver `93f0e5fa…`-only + double-run/wire-stream | see postland §4/§7 | `:60` present ✓ / `:40` present ✓ / waiver `93f0e5fa…` ✓ / double-run NOT YET / wire-stream NOT YET (receipt absent) | **NOT MET** |

T5 **NOT-READY**: gated on T4 landing (subject + receipt + title surface) **and** Title_eng supply gate (held — 0) **and** the double-run seat leg (seat-only, named NO). Abort row 1 (T4 unlanded) FIRES. Pointer-doc ABSENT abort: **EXTINGUISHED** by this file's presence + self-naming. Dispatch NOT authorized — do NOT dispatch T5 at this HEAD.

## 3. EXPECTED-AT-LANDING rows (from the cards — re-grep-at-wake; not met now)

T4 arm card `b8ff685` §1 verify rows (expected at landing HEAD `<L>`):
- `git rev-parse --short HEAD` — record in wake receipt (`<L>`);
- `P3-T2-SEAT-1` subject: ≥1 (`git log --format=%s | grep -m1 -E '^P3-T2-SEAT-1 '`);
- `P3-T3-SEAT-1` subject: ≥1 (`git log --format=%s | grep -m1 -E '^P3-T3-SEAT-1 '`);
- `:28` `g9_log[512]` (T3's flip; 256 ⇒ T3-unlanded ⇒ abort row 1);
- hg3 truth **67** (label **68**; 63/64 ⇒ T3-unlanded ⇒ abort row 1);
- `ls-tree HEAD host/gx/dl/ | grep -c title` **0** — gx_title_driver.cpp/gx_title_dl.h ABSENT (T4 supplies, P10);
- `gx_dl.mk | grep -c 'title:'` **0**;
- `preview.sh | grep -c title` **0**;
- `git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/` **0 hits** (any nonzero ⇒ T4 already landed ⇒ abort row 1b).

T5 arm card `08a9ab2` §1 verify rows (expected at landing HEAD `<L>`):
- `git rev-parse --short HEAD` — record in wake receipt;
- `P3-T4-SYNTH-1` subject: ≥1 (`git log --format=%s | grep -m1 -E '^P3-T4-SYNTH-1 '`);
- receipt k4: `docs/p3-t4-synth-1.md` grep `k4` — expect k4 = **11 or 12** (B4/OQ-1); absent ⇒ abort row 1;
- SG-3 wire-stream golden: `grep -E 'SG-3|golden'` — expect fnv1a64 color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120 present; absent ⇒ abort row 1;
- `ls-tree HEAD host/gx/dl/ | grep -c title` **≥2** (`gx_title_dl.h` + `gx_title_driver.cpp`);
- `preview.sh | grep -c 'title-synth|title-genuine'` **≥1**;
- `gx_dl.mk | grep -c 'title:'` **≥1**;
- `gx_title_driver.cpp | grep -c 'GX_TITLE_'` **≥1**.

## 4. Counts

- **Docs read:** 5 (T4 arm `b8ff685`, T5 arm `08a9ab2`, conviction `23b251a`, correction `c253a39`, confirmation `b34052a`) + `docs/p3-canary-ladder-1.md` @ `611403f` (read-only, cited for the menu 13/13-vs-14/14 law) — 6 read-sources; no collisions with this target file.
- **VERIFY-NOW rows:** T4 9 (G1–G8 incl. supply fnv G6b + SG-1 G7 + Title_eng G8) · T5 8 (G1–G8) — 17 rows, all re-grepped at HEAD `b4f8aed` this turn.
- **EXPECTED-AT-LANDING rows:** T4 9 · T5 8 — 17 rows, quoted from the cards verbatim.
- **Gates MET:** T4 — G5 (precondition-held), G6, G6b, G7, G8 = 5 of 9 (G1 R-c, G2 T2, G3 T3-cap, G4 T3-truth NOT MET) · T5 — G5, G6 = 2 of 8 (G1, G2, G3, G4, G7, G8 NOT MET).
- **Gates NOT MET:** T4 — R-c 12-canary, T2, T3 (cap + truth) = 4 named (G1/G2/G3/G4) · T5 — T4 landing (subject + receipt + SG-3 golden + title surface), double-run seat leg, wire-stream/wake-pack row 9 gate = 6 named (G1/G2/G3/G4/G7/G8).
- **Consumption corrections applied (sweep2 wins):** 3 REFUTED rows (RB_CANARY_MAX 8 not 7 · dirt 0 M not 1 M · E2 LANDED `aad13b8` not UNLANDED) + 1 MOVED-BY-E1E2 class (menu preview 14/14 post-E2; run.sh menu suite legs stay 13/13 until R-c per `611403f`) — 4 named; R-c still unlanded.
- **Pointer-doc ABSENT abort rows extinguished:** T4 arm §3 EXPLICIT pointer + T5 arm §3 EXPLICIT pointer — 2 of 2, by this file's presence + self-naming (honest: dispatch gate NOT READY-AT-LANDING; SEAT-READY: NO).
- **Zero-BUILD honored:** no make/ninja/run.sh/preview/binary run; no build/ writes.

*Claims==stat: docs/p3-t45-post-land-recheck-1.md (1 file)*
