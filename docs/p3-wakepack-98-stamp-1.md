# P3-WAKEPACK-98-STAMP-1 — §9 chain dispatch table arm-card tracker stamp-98 (docs only, ZERO-BUILD)

**Re-measured @write-step HEAD `41bb57401039403dfaaeb1f912745d5336810a18`** (re-resolved same-turn; chain moved since the §9.2 table was authored @`b14dbad` and the prior seal @`281f4a5` — the last seal's "9 FILLED / 2 via-sweep / 2 MISSING" was NOT cited, every row re-grepped live). Commit-step HEAD re-resolved below. ZERO-BUILD; committed reads via `git show HEAD:` / `git grep HEAD:` / `git log --grep` only; working tree never read as source; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` HELD (`git ls-tree HEAD -- external/pso-decomp` → `160000 commit 8369a016f…975`, same-turn); explicit pathspec add/commit, no -A/-a/amend, no push, no kanban, no builds; disc paths never printed; Scott Lowry identity.

## Scope

`docs/p3-wake-pack-1.md` §9 (+errata §9.1–§9.6) is the chain dispatch table with arm-card rows. The 13 rows = pack rows 2–9 (a3-fix, R-c, T2, T3, brand-knob, T6a, T4-synth-subset, T5-capture) + banked post-§8 rows (T6b, T7, T8, T9a, T9b). For every row: anchored subject grep at HEAD for its landing or arming state, verdict `LANDED-<sha>` / `ARMED-DOC-PRESENT` / `MISSING`, one line each. `LANDED-<sha>` = seat CODE signature present @HEAD (cite the landing commit); `ARMED-DOC-PRESENT` = arm-card doc committed @HEAD but seat CODE not yet landed (pre-inked, trigger not fired); `MISSING` = neither code nor arm-card doc present.

## Per-row re-measurement (@HEAD `41bb574`)

| row | seat | anchored subject @HEAD | verdict |
|---|---|---|---|
| 2 | a3-fix | `^P3-A3FIX-E1`=`3f453c7`, `^P3-A3FIX-E2`=`aad13b8`; menu `:57 RB_CANARY_MAX 8` (E1) now `12`; logo `0.2625`/`0.6851` present | **LANDED-3f453c7 / aad13b8** |
| 3 | R-c | `^P3-RC-RESEAT`=`b21b669`; menu `:57 RB_CANARY_MAX 12`; `A88C5A36FCE92E31`==2; menu 19/19 | **LANDED-b21b669** |
| 4 | T2 | `^P3-T2-SEAT-1`=`305c9e4`; `title_scene_instance` in 3 host files; tts + `g9_t2_` present | **LANDED-305c9e4** |
| 5 | T3 | `^P3-T3-SEAT-1`=`eb8affe` (integrator seat); hg3 `CHECK(`==68; `g9_log[512]` | **LANDED-eb8affe** |
| 6 | brand-knob | `GX_LOGO_BRAND`==0 in preview.sh; `^P3-BRANDKNOB-LAND-1` absent from log; card `docs/p3-bk-arm-1.md` @`8d96e57` (disclosure; sweep `521b458` incident) | **ARMED-DOC-PRESENT** (code not landed) |
| 7 | T6a | `^P3-T6A-LAND-1` absent from log; pump sites host/gx==0; card `docs/p3-t6a-arm-1.md` @`877ce8e` | **ARMED-DOC-PRESENT** (code not landed) |
| 8 | T4-synth-subset | title surface absent; `k4`==0; `GX_TITLE_SYNTHETIC` only in hg3 seam (T2/T3), not a T4 synth title; card `docs/p3-t4-arm-1.md` @`5d6801c` (+ t4synth stamp `afba832`) | **ARMED-DOC-PRESENT** (code not landed) |
| 9 | T5-capture N=121 | `k4`==0; title surface absent; card `docs/p3-t5-arm-1.md` @`95d44b9` | **ARMED-DOC-PRESENT** (code not landed) |
| — | T6b (banked) | trigger T6a unlanded; card `docs/p3-t6b-arm-1.md` @`281f4a5` (disclosure; sweep `215d524` incident) | **ARMED-DOC-PRESENT** |
| — | T7 (banked) | trigger T6b unlanded; card `docs/p3-t7-arm-1.md` @`521b458` (swept — not its own commit, incident) | **ARMED-DOC-PRESENT** |
| — | T8 (banked) | trigger T7 unlanded; card `docs/p3-t8-arm-1.md` @`215d524` (swept — not its own commit, incident) | **ARMED-DOC-PRESENT** |
| — | T9a (banked) | trigger T8 unlanded; card `docs/p3-t9a-arm-1.md` @`7ceddd4` (re-land after `f499357` sweep-removal) | **ARMED-DOC-PRESENT** |
| — | T9b (banked) | trigger T9a unlanded; card `docs/p3-t9b-arm-1.md` @`bba9fee` (BLOCKED-ON-reanchor-CONFIRM, serial cite-only per `334e77e` §4) | **ARMED-DOC-PRESENT** |

## Totals

**LANDED 4 / ARMED-DOC-PRESENT 9 / MISSING 0** (13 rows).

## Deviation vs last seal (re-measure, not cite)

- Prior seal @`281f4a5` read **9 FILLED / 2 via-sweep / 2 MISSING**. At `41bb574`: **MISSING dropped 2 → 0** — `docs/p3-t9a-arm-1.md` landed @`7ceddd4` and `docs/p3-t9b-arm-1.md` landed @`bba9fee` since the prior seal (both were NOT-AT-HEAD / STILL-MISSING then).
- **4 rows now `LANDED-<sha>`** (seat CODE in tree): R-c `b21b669`, T2 `305c9e4`, T3 `eb8affe` landed since the prior seal; a3-fix `3f453c7`/`aad13b8` already landed. The prior seal framed these as doc-FILLED; this stamp distinguishes code-landing from armed-doc.
- T7/T8 remain **via-sweep** incidents (`521b458` swept t7-arm into bk-arm; `215d524` swept t8-arm into t6b-arm) — disclosed, no amend; still `ARMED-DOC-PRESENT`.
- No error/deviating row: chain advanced along the a3-fix → R-c → T2 → T3 → BK → T6a → T4-synth → T5 order exactly as §9 armed them. BK, T6a, T4-synth, T5, and the 5 banked rows stay parked (trigger not fired) with arm-cards pre-inked.

## README-DRIFT

**NONE** — `README.md` status face reconciled in place (@HEAD `41bb574`): R-c chrome seat LANDED `b21b669`, T2 seat `305c9e4`, T3 seat `eb8affe` (hg3 68/67, g9_log 512, run.sh 15/15), chain "BK armed → T6a → T4-synth → T5-capture → owner eyeball" (BK not dispatched). Every claim this stamp re-measured matches the reconciled README/STATUS.md face; no false claim to repair.

## Provenance

- Write-step HEAD re-resolved same-turn: `41bb57401039403dfaaeb1f912745d5336810a18`.
- All 13 arm-card paths committed @HEAD verified via `git log -1 --format=%h -- <path>`; landed-seat shas via `git log --oneline -1 --grep="^<SUBJECT>" HEAD`; code-landing markers via `git show HEAD:` / `git grep HEAD:`; working tree never read as source.
- No build/make/run.sh/preview/binary; no submodule writes; no working-tree edits; no -A/amend/push/kanban; disc paths never printed; local_assets path-class only.

**Claims==stat: docs/p3-wakepack-98-stamp-1.md (1 file).**
