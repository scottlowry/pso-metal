# P3-T5-DBLRUN-REAUDIT-1 — re-audit of the T5 determinism double-run card vs current HEAD (zero-build; own-path; 2026-12-02)

Re-audit of `docs/p3-t5-dblrun-card-1.md` (P3-T5-DBL-RUN-CARD-1, intake HEAD `3ca51a3`, commit-step `b34052ae`)
against live HEAD `b692adf` (P3-T4SYNTH-STAMP-1, 2026-12-02). Engine commit `2082ffb` (P3-RD-MULTIBIND-1) landed
after card authoring; R-c' reseat is RUNNING (3 dirty trio files off-limits — HEAD copies only, never staged/touched).

Discipline: zero builds, zero launches, zero capture runs, zero preview invocations; committed reads only
(`git show HEAD:` / `git grep HEAD` / `git ls-tree` / `git log` / `git status --porcelain`); the 3 dirty trio
files (`host/gx/dl/gx_menu_dl.h`, `host/gx/dl/gx_menu_driver.cpp`, `host/gx/preview/preview.sh`) NEVER read from the
working tree, never staged, never touched; in-flight untracked sibling docs untouched (p3-t2-wakeprep-1.md,
p3-runbook-precheck-1.md (absent), p3-title-naming-evidence-1.md, p3-dispatch-pack-2.md); submodule gitlink
`8369a016f` ls-tree same-turn, checkout untouched; disc paths never printed; local_assets path-class only; no -A/amend/push/kanban/builds; explicit-pathspec add; Scott Lowry identity.

---

## 1. Trigger predicate — T4 landed? (card §1/§5 STOP row 3; arm card §1)

Card §7 NOT-seat-ready rows: Q1 (T4 unlanded) — re-verified at HEAD `b692adf`:

| Check (card §7 / arm card §1) | Live @ HEAD | Verdict |
|---|---|---|
| T4-SYNTH-1 subject (anchored `^P3-T4-SYNTH-1 `) | 0 | **FAIL** — T4 unlanded |
| `docs/p3-t4-synth-1.md` receipt (k4/SG-3 golden) | absent (`fatal: path … does not exist`) | **FAIL** — receipt absent |
| `git ls-tree HEAD host/gx/dl/` title files | 0 (13 entries, no title) | **FAIL** — Q1 shape 0 |
| `preview.sh` title-synth/title-genuine hits | 0 (six-subject case `:54`, no title) | **FAIL** |
| `gx_dl.mk` `title:` target | 0 (`.PHONY :29`, `:31 logo`/`:32 logo-av1`/`:33 menu`) | **FAIL** |
| `gx_title_driver.cpp` | absent (`fatal: path … does not exist`) | **FAIL** |

**Trigger: T4 NOT landed — still false. Dblrun rides post-T4.** Card §1 verdict (BLOCKED-ON dispatch; Q1/Q2/Q4
FAIL) stands. Card §5 STOP row 3 (Q1/Q2 not flipped ⇒ seat does not start) is still binding.

**Note (receipt-grep false positive):** card §4's literal line `git log --oneline | grep -i 'P3-T4-SYNTH-1'`
prints **4** at HEAD — but all 4 are unrelated commits whose message bodies mention `p3-t4-synth-1`
(filemap-tail / post-land-recheck / t9-post-land-anchors / t4bytes-reaudit era). The honest check is the anchored
subject grep (`^P3-T4-SYNTH-1 `) → **0**, matching the arm card §1 row 2 law. The card's literal grep inherits the
brief's own literal grep (docs/p3-t5-seat-brief-1.md §3 Q2) — flag, do not retype.

---

## 2. Per-cite walk (card §6 cite ledger + §2/§3/§4/§5/§7 rows)

| # | Cite | Proof class | Live @ HEAD | Verdict |
|---|---|---|---|---|
| 1 | T5 brief `73a430e` (§4/§5/§8) | PAPER-PROVEN (ancestor YES) | 73a430e ancestor YES; doc present; §4 N=121 protocol / §5 stops / §8 commit spec confirmed | OK |
| 2 | Consolidate `3818bf5` (§2/§3) | PAPER-PROVEN (ancestor YES) | 3818bf5 ancestor YES; doc present; §2 T5 spot-verify + §3 shared owner-eyeball trigger confirmed | OK |
| 3 | Postland `23b251a` (double-run NOT-RECHECKED; OUTDIR CONFIRMED) | PAPER-PROVEN (ancestor YES) | 23b251a ancestor YES; doc present; double-run NOT-RECHECKED + OUTDIR CONFIRMED confirmed | OK |
| 4 | Errata `c253a39` (LANDED; E-17 row 9; double-run seat-only NOT YET; §6 second-sweep duty owned by `9859fa51` lane) | PAPER-PROVEN (ancestor YES) | c253a39 ancestor YES; E-17 row 9 "determinism double-run FIRST — seat-only, NOT-RECHECKED / wire-stream gate — NOT YET / OUTDIR hard stop ✓ / waiver ✓ — **NO — NOT seat-ready**" confirmed; §6 second-sweep CONFIRM UN-DONE confirmed; `9859fa51` = lane id, not a repo sha | OK (lane-id cite disclosed) |
| 5 | Eyeball-pack `521b458` (§1/§5; landed via BK-lane sweep, disclosed `8d96e57`; tracker `7b8cd6c` §6) | PAPER-PROVEN (ancestor YES) | 521b458 ancestor YES; doc present; §5 "Two-independent-images rule" (:101-110) + §1 frame-set B confirmed; 8d96e57 disclosure + 7b8cd6c tracker confirmed | OK |
| 6 | Wake-pack Seat 9 / §9.2 row 9 gate text (HEAD) | PAPER-PROVEN | Seat 9 = T5-capture N=121 @ `docs/p3-t5-seat-brief-1.md` @ `73a430e`; §9.2 row 9 gate text ("determinism double-run FIRST; wire-stream gate greps Q2 receipt same-turn; OUTDIR-outside-repo hard stop; waiver `93f0e5fa`-only") confirmed at HEAD | OK |
| 7 | Presheet `9e752df` + E3 fold `de04cca` (§1/§2) | PAPER-PROVEN (ancestor YES) | 9e752df + de04cca ancestor YES; doc present; §2 wire-stream gate assumes T4's receipt pins the SG-3 golden (E3 fold confirmed: gap closed by ps2 §6 E4) | OK |
| 8 | Synth-title `c317ce5` (§4 double-run precedent; §1 receipt table) | PAPER-PROVEN (ancestor YES) | c317ce5 ancestor YES; §4 double-run precedent (:159-160, two independent runs → byte-identical .gvm, both fnv `0xFC1F1EB79CB71A66`) + §1 receipt table confirmed | OK |
| 9 | T5 arm card `08a9ab2` (dispatch shape; abort row 1) | PAPER-PROVEN (ancestor YES) | 08a9ab2 ancestor YES; doc present; §1 T4-landing verify + §3 dispatch + §4 abort row 1 (T4 unlanded ⇒ park) confirmed | OK |
| 10 | Race-errata-2 `afa5fff` (521b458 sweep adjudication) | PAPER-PROVEN (ancestor YES) | afa5fff ancestor YES; doc present; Incident 1 (521b458 bk-arm sweep of eyeball-pack + t7-arm, lane-disclosed 8d96e57) confirmed | OK |
| 11 | Waiver `93f0e5fa…` full sha | PAPER-PROVEN (live tree) | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` — exact match | OK |
| 12 | OUTDIR refusal `:60` exit-2 + exit-3 channel `:40` | PAPER-PROVEN (live tree) | `:60` == `case "$OUTDIR" in "$R"/*) echo "preview: OUTDIR must live OUTSIDE the repo ($R): proof frames are never committable" >&2; exit 2;; esac` — byte-exact; `:40` exit-3 comment line present; `:59` OUTDIR default `/tmp/preview-$SUBJECT-<stamp>` present | OK |
| 13 | Gitlink `8369a016f` | PAPER-PROVEN (`git ls-tree HEAD`) | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975 external/pso-decomp` — exact | OK |
| 14 | Supply pair = 2 + fnv `0xFC1F1EB79CB71A66` (65606 B) + Title_eng 0 | PAPER-PROVEN (re-computed this turn) | pair 2 (`title_synth.gvm` + `title_synth.slices.json`); `title_synth.gvm` 65606 B fnv `0xFC1F1EB79CB71A66` re-computed (repo prime `0x100000001B3`, offset `0xCBF29CE484222325`); zero Title_eng in local_assets | OK |
| 15 | Driver CHECK 42 / RB_CANARY_MAX 8 / hg3 label 64 truth 63 / g9_log cap 256 | PAPER-PROVEN (re-grepped this turn) | driver `CHECK(` count == **42**; `RB_CANARY_MAX 8` @ `:57` (gx_menu_driver.cpp — pre-R-c baseline); hg3 naive `CHECK(` count == **64** (label), truth == **63** (1 `#define` decl line excluded); `g9_log[256]` @ `hg3_trial_seam.cpp:28` | OK — but see STALE-PENDING-RESEAT below |
| 16 | T4 landing receipt (k4 11/12 + SG-3 golden) | SEAT-TIME-DUE | receipt absent; k4 intake 0; SG-3 golden absent | **STALE-PENDING-RESEAT** (not FAIL — still SEAT-TIME-DUE) |
| 17 | Title subjects title-synth/title-genuine, gx_title binary, title: target, GX_TITLE_* getenv | SEAT-TIME-DUE | all absent (0/0/0/fatal) | **STALE-PENDING-RESEAT** (Q1 FAIL stands) |
| 18 | T5 landing receipt (terminal k4 = T4 figure + 1-2, 12-14 envelope) | SEAT-TIME-DUE | docs/p3-t5-capture-1.md absent (`fatal: path … does not exist`) | **STALE-PENDING-RESEAT** |
| 19 | Double-run execution + per-frame PNG naming + fnv pair | SEAT-TIME-DUE | subject ABSENT; zero-build law; seat-time-due | STALE-PENDING-RESEAT (unchanged) |
| 20 | N=121 frame-count assertion execution | SEAT-TIME-DUE | same | STALE-PENDING-RESEAT (unchanged) |
| 21 | Wire-stream golden fnv (color0-stream + per-anchor emission-list) | SEAT-TIME-DUE | function of T4's emitter bytes; no expected values typed | STALE-PENDING-RESEAT (unchanged) |
| 22 | T3/R-c landing (g9_log 512 / truth 67 / RB_CANARY_MAX 12 / menu 14-14) | SEAT-TIME-DUE (queue-blocked) | g9_log 256 (live) / truth 63 (live) / RB_CANARY_MAX 8 (live) / menu 13 (pre-R-c baseline; card's "14-14" is pre-R-c-era figure — see ERRATA note) | **STALE-PENDING-RESEAT** — ledger post-R-c' expected: menu 19/19, hg3 68/67, RB_CANARY_MAX 12 @:57, g9_log 512 |
| 23 | Pointer doc `docs/p3-t45-post-land-recheck-1.md` ABSENT | NOT-seat-ready row | **STALE-BY-LANDING**: doc LANDED @ `593bc64` — verdict POINTER-ACTIVE, T4/T5 SEAT-READY: NO (dispatch gate NOT satisfied); T5 NOT-READY (gated on T4 landing + Title_eng supply + double-run seat leg) | **STALE** (card's "ABSENT" claim superseded by presence; gate still not met) |
| 24 | Eyeball-pack rows / postland double-run NOT-RECHECKED | seat-only | postland 23b251a double-run NOT-RECHECKED confirmed; card §7 row stands | OK |

---

## 3. Gate legs (card §2/§3)

**GX_FRAMES_* env names** (the grammar twin the card's `GX_TITLE_EXIT` assignment rides):

| Env | preview.sh @HEAD | driver @HEAD | Verdict |
|---|---|---|---|
| `GX_FRAMES_EXIT` | `:27` comment + `:150-151` log line | `:1183` `getenv("GX_FRAMES_EXIT")` + `:1184` printf | OK — grammar twin LANDED; **presheet's `gx_logo_driver.cpp:1176-1177` getenv cite is STALE (+7 lines → `:1183`)** |
| `GX_FRAMES_SETTLED` | `:29` comment + `:153-154` log line | `:1763` `getenv("GX_FRAMES_SETTLED")` (R-d2 settled plate) | OK — settled-plate recipe LANDED |
| `GX_FRAMES_GVM`/`GX_FRAMES_SLICES` | `:148-149` exports | `:996-997` getenv | OK |
| `GX_FRAMES_EXIT` inheritance grammar | `:150-151` | `:1183` | OK (card §3 "GX_TITLE_EXIT rides by inheritance" — grammar twin verified; title-side getenv ABSENT → PREREQ-T4) |

**Settled-plate recipe** (R-d2; gxh_dl_draw_plate): preview.sh `:153-154` log + gx_logo_driver.cpp `:1763-1780`
+ `gx_dl.h` decl. **Engine commit `2082ffb` check:** `gxh_dl_draw_plate` signature **STANDS** — unchanged
(`int gxh_dl_draw_plate(unsigned ndraws, const float *vc, const unsigned *nv, const unsigned *ws,
const unsigned *hs, const unsigned char *const *rgba8, double r, double g, double b, double a)`, decl at
`:107-110` — **H-B class anchor SHIFT :96-102 → :107-110**, symbol+signature STANDS, per T4-synth reaudit
precedent). The engine commit changed `gxh_dl_draw` (now takes `segs, nsegs`, `:90-91`) — **no dblrun card cite
reaches into gx_dl.c/.h/gx_dl_metal.m** (verified: no cite names these files; gx_dl.mk cite is `title:`-target only).

**OUTDIR path-class + no preview run:** card §3 pins `/tmp/preview-title-synth-runA` / `-runB` (path-class
`/tmp/preview-title-synth-*`, outside repo, never the same dir); card never invokes preview.sh — commands are
spec-only, seat-time-due. Card §2.2 OUTDIR-outside-repo assertion + §3.4 N=121 assertion both OUTDIR-path-class only.
**Never run preview** — satisfied by inspection (zero-build law).

**Card §1 discipline line STALE:** "the build seat owns unstaged `host/gx/dl/gx_logo_driver.cpp` — never touched"
— live dirt at HEAD is the R-c trio (`gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh`, 3 M sibling-owned);
`gx_logo_driver.cpp` is NOT dirty. Card's dirt-state discipline text is pre-R-c-era.

---

## 4. Ledger T5 rows vs HEAD (docs/p3-meter-ledger-1.md §8 row 10 + §9 T5)

| Row (ledger) | Intake expectation | Live @ HEAD | Verdict |
|---|---|---|---|
| k4 title suite | = T4 receipt figure (11 or 12, OQ-1; figure from receipt) → T5 +1-2 | 0 (title files absent) | STALE-PENDING-RESEAT (receipt absent) |
| SG-3 golden | fnv1a64 color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120 (t5 arm :11) | absent (receipt absent) | STALE-PENDING-RESEAT |
| title suite | 14 or 15 (intake §3 :91 — proposed machine count; T4 → 5, T4b → 13, T5 → 14 or 15) | 0 | TRUTH (proposed) — do not conflate with card's 12-14 envelope (receipt-pin +1-2; different figure class, terminal pinned at T5 receipt) |
| title +1-2 | landplan :226 (consistent) | 0 | TRUTH (consistent) |
| title surface | absent (intake §1 :32-33) | 0 (ls-tree 0 / preview.sh 0 / mk title: 0 / file absent) | TRUTH |
| hg3 | 66 truth / 67 label (queue-expected post-T3); card §7 "67/68" | 63 truth / 64 label | STALE-PENDING-RESEAT (post-T3 68/67) |
| g9_log | 256→512 (H6) | 256 @:28 | STALE-PENDING-RESEAT (post-T3 512) |
| RB_CANARY_MAX | 8 @:57 (live) → 12 post-R-c' | 8 @:57 | STALE-PENDING-RESEAT (post-R-c' 12) |
| menu | 19/19 post-R-c' (ledger §9 ERRATA row: 14/14 is pre-R-c era — ERRATA) | 13/13 pre-R-c baseline (legs) | STALE-PENDING-RESEAT — **card §7's "menu 14-14" is ERRATA-class** (ledger §12 ERRATA family); post-R-c' expected 19/19 |
| driver | 42 / 41 Δ0 UNMOVED | 42 (naive CHECK count) / 41 (TRUTH) | TRUTH — UNMOVED |
| trio-capture pins c5dbc75d/18011 B · d5ede9bb/29799 B · 0da56e92/12082 B | zero-move | pins held (not machine-re-derived this lane) | TRUTH — zero-move promise |

---

## 5. Verdict

**NEEDS-STAMP** (not CURRENT).

Cites: all 10 doc-shas ancestor-verified YES (21/21); live-tree rows (waiver, gitlink, preview.sh :60/:40/:59,
pair 2 + fnv, Title_eng 0, driver 42, RB_CANARY_MAX 8, hg3 64/63, g9_log 256) re-verified identical at HEAD.
Trigger false; Q1/Q2/Q4 gates all FAIL; card NOT dispatched; no row flipped to GO.

**Stale/shift rows (stamp-worthy, never retype):**
1. §7 pointer-doc row — STALE-BY-LANDING (doc 593bc64 LANDED; POINTER-ACTIVE but T4/T5 SEAT-READY: NO — gate still not satisfied).
2. Presheet §1 grammar-twin cite `gx_logo_driver.cpp:1176-1177` getenv — STALE (+7 → `:1183`); grammar itself STANDS.
3. §7 T3/R-c row "menu 14-14" — ERRATA-class per ledger (post-R-c' truth 19/19); card's figure is pre-R-c era.
4. §1 discipline line "unstaged gx_logo_driver.cpp" — stale dirt-state (live dirty trio = gx_menu_dl.h/gx_menu_driver.cpp/preview.sh).
5. Card §4 literal receipt grep false-positive (unanchored 4 hits vs anchored 0) — inherited from brief; honest check is anchored.

**Not stale (cites all OK):** T5 brief / consolidate / postland / errata / eyeball-pack / wake-pack / presheet E3 fold /
synth-title / arm card / race-errata-2 / waivers / gitlink / OUTDIR + exit-3 / pair + fnv / Title_eng 0 / driver 42 /
RB_CANARY_MAX 8 / hg3 64-63 / g9_log 256 / N=121 protocol constants / six-anchor frame set / eyeball-pack §5 two-independent-images rule / synth-title §4 double-run precedent.

---

## 6. Queued append-only stamp lines (NOT fired — successor lane)

```
P3-T5-DBLRUN-REAUDIT-1 stamp (append-only, zero-build, HEAD b692adf):
(1) §7 pointer-doc row 1: "ABSENT" → "LANDED 593bc64 — POINTER-ACTIVE, T4/T5 SEAT-READY: NO"; gate still not met.
(2) §7 T3/R-c row: "menu 14-14" → "19/19 post-R-c' (ERRATA-class at write-step)"; hg3 64/63→68/67 post-T3; g9_log 256→512 post-T3; RB_CANARY_MAX 8→12 post-R-c'.
(3) Presheet §1 grammar-twin cite: gx_logo_driver.cpp:1176-1177 → :1183 (GX_FRAMES_EXIT getenv); grammar STANDS.
(4) §4 receipt grep: literal line false-positive (4 unanchored hits); honest check anchored ^P3-T4-SYNTH-1 → 0.
(5) §1 discipline line: dirt-state stale — live dirty trio gx_menu_dl.h/gx_menu_driver.cpp/preview.sh (R-c payload); gx_logo_driver.cpp NOT dirty.
(6) Trigger: T4 NOT landed — Q1/Q2/Q4 still FAIL; dblrun rides post-T4; STOP row 3 binding; no GO flips.
```

*Claims==stat: docs/p3-t5dblrun-reaudit-1.md (1 file)*

---

## 7. UNWALKED / DEFERRED rows (honesty close-out, append-only)

Rows NOT machine-walked this turn — marked UNWALKED, never inferred from a passing cite:

1. **Trio-capture pins** `c5dbc75d…/18011 B · d5ede9bb…/29799 B · 0da56e92…/12082 B` + screen/canvas fnvs
   (`0x40CAE59E0D47FF9C` / `0xFC6DDD859FC8C462`) — zero-move promise only; NOT re-derived this turn
   (era/object-level, not machine-checkable from this lane). Carried as pins, not as verified values.
2. **Presheet §2 per-leg era rows** (L1–L6 acceptance legs vs era pin `8369a016f`) — NOT re-derived;
   the card cites only the N=121 protocol constants + six-anchor frame set (f=0→127/30→255/60→127/90→0/119→120
   + wrap f=120≡f=0), which STAND.
3. **Eyeball-pack §1 frame-set B body** — only the §1 frame-set header + §5 two-independent-images rule
   verified; the per-frame invocation body (§1/§3) NOT re-derived.
4. **H-B class engine shift** — reused, not re-derived: `5e3e2fe` (P3-T4SYNTH-PRECHECK-1) already proved
   H-B anchor SHIFT `:96-102 → :107-110` (gxh_dl_draw_plate, engine landed 2082ffb, symbol+signature STANDS).
   Consistent with this turn's HEAD grep (decl at `:107`, gx_dl.h); not re-derived here.

Everything else in §1–§6 (trigger rows 1–6, cite-ledger rows 1–24, gate legs, ledger T5 rows) IS walked and
verified above. Verdict unchanged: **NEEDS-STAMP**. Card NOT edited; no GO flips; no dispatch.

*Claims==stat: docs/p3-t5dblrun-reaudit-1.md (1 file)*

---

## 8. Race disclosure (append-only; honesty close-out)

Commit `7b8f2cc` (P3-T5DBLRUN-REAUDIT-1-APPEND) swept a sibling-owned, in-flight untracked doc
`docs/p3-postland-anchor-1.md` (149 lines) into its stat — the sibling lane staged that file in the shared index
between this lane's `git add` and `git commit` (race-errata-2 class, same pattern as `521b458`/`8d96e57`). My
pathspec add was exactly `docs/p3-t5dblrun-reaudit-1.md`; the sweep was not performed by this lane. No rewrite/amend
(raced commits are not rewritten per race-errata-2). The sibling's content is legitimate and stands as landed; this
lane neither edited nor removed it. The in-flight sibling docs `p3-t2-wakeprep-1.md`, `p3-runbook-precheck-1.md`,
`p3-title-naming-evidence-1.md`, `p3-dispatch-pack-2.md` remained untouched. Claims==stat law: this file's own
pathspec was clean; the sibling file's presence is a race, not a claim.
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t5dblrun-reaudit-1.md:25 needle "0 (six-subject case `:54`, no title)" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
