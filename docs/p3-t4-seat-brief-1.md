# P3-T4-SEAT-BRIEF-1 — paste-ready seat brief for T4-synth-subset (§8 row 8; pre-typed from HEAD `9b7a105`, ZERO-BUILD, 2026-12-01)

Purpose: row-8 seat dispatches verbatim when unlocked — zero typing by integrator at wake.
Queue per morning-pack §8 rows 7→8→9 (T6a → **T4-synth-subset (this brief)** → T5-capture →
owner eyeball row 10). Authority set per t45b §7 E1: t4 presheet + `bfa03cd` §2 +
**`docs/p3-t4-synth-presheet-2.md` (`718b545`, SEAT-READY YES; E4 fold `c797bc0`)** — ps2 is the
byte-hunk + adjudication authority; `bfa03cd` §2 supersedes for the synth subset per §8-ERRATA.
Reconcile card: `docs/p3-backhalf-reconcile-1.md` (`3370734`) truth table row T4 = SEAT-READY YES
on paper, blockers queue-only. T78 dep-graph (t78 §3): **zero T4/T5 edges** — T6b/T7/T8/T9a/T9b
are banked AFTER row 10 and neither gate nor are gated by this seat (t45b E2).
Discipline of this card: zero builds/launches/capture runs; committed reads `git show HEAD:<path>`
only; working tree never read (13 dirty v6/v8-baseline files + untracked `build/**` as found —
sibling doc lanes hold dirty files mid-fold, expected, not corruption; this seat restores only its
own paths and discloses foreign-dirty lines in its stop/landing datum); submodule gitlink
`8369a016f` untouched (verified `git ls-tree HEAD` same-turn); disc paths never printed;
local_assets path-class only; own-path exactly `docs/p3-t4-seat-brief-1.md`; no -A, no amend, no
push, no kanban; Scott Lowry identity.

## 1. Role line

**Build seat holder** (one build seat repo-wide; this seat runs make/test binaries — the brief
itself launched nothing). Events **3 typ / 4 cap** (§8 row 8). Outcomes: ONE disclosed commit
(code + landing receipt `docs/p3-t4-synth-1.md`) **or** a stop-datum commit — no third outcome.
Intake greps govern (ledger §0): every absolute below is paper until seat greps at seat HEAD.
**HARD CAP 45 min seat wall-clock → PARTIAL with explicit NOT-seat-ready rows at cap.**

## 2. Read list (exact paths; governing sections only)

| order | doc | what governs |
|---|---|---|
| 1 | `docs/p3-t4-synth-presheet-2.md` (`718b545`) + §6 E4 fold (`c797bc0`) | **§1 era-cite adjudication (SG-1 CLEARED @`8369a016f`, all tip ranges typed), §2 H-A..H-E byte-typed string-anchored hunks, §3 meter rows, §4 stops 1-12, §5 blockers B1-B4, §6 receipt-contents addendum (SG-3 golden)** — SOLE hunk authority |
| 2 | `docs/p3-t45b-intake-1.md` §2 card + §7 E1/E2 | intake-card grammar, numbered stops 1-8, zero-move promise |
| 3 | `docs/p3-t5-presheet-1.md` §1 flag table | doubles as this seat's LANDING CHECKLIST: every PREREQ-T4 row must flip PRESENT |
| 4 | `docs/p3-morning-pack-1.md` §8 row 8 + §8-ERRATA | row order, events, authority pointer (row 8 gains ps2) |
| 5 | `docs/p3-meter-ledger-1.md` ERRATA-4 §D/§E/§F | 67/68 queue-expected, landing-state-relative Δ0, waiver law |
| 6 | `docs/p3-synth-title-1.md` §1/§4/§5 | supply pair goldens, `GX_TITLE_*` contract, SYNTHETIC banner law |
| 7 | `docs/p3-t4-presheet-1.md` + `docs/p3-t4b-presheet-1.md` | structural law behind H-A/H-B (word-level builders, B1/B3, sin/cos mirror) |
| 8 | `docs/p3-race-errata-1.md` | **commit law: explicit pathspec commit, never bare commit after shared `git add`, never leave staged content at lane end** |

## 3. Preconditions — verify FIRST at seat HEAD, in order (all `git show HEAD:`; working tree never read)

Live state @`9b7a105` this turn in the PASS column: every unlanded row is **⚠CONDITIONAL — false
at write-turn**; this brief dispatches only when P1–P4 flip GO.

| # | check | exact command | GO | FAIL branch (live @`9b7a105`) |
|---|---|---|---|---|
| P1 ⚠COND | v8 batch landed (B1, stop-2): H4 retype | `git show HEAD:host/input/include/pso_input.h \| sed -n '69,70p'` | both lines `ControllerInputContext *pad` | `void *pad` → v8 unlanded → **seat does not start** (LIVE: void* ⇒ FAIL) |
| P2 ⚠COND | v9 landed + probe GREEN (B1): the v9 STOP datum `807c1c5` (probe leg 6 gxdl4 RED, GC_Mtx class) must be superseded by a landed v10 batch | `git show HEAD:host/gx/vi_branch.mk \| grep -n 'DECOMP_SHA :='` ; `git log --oneline -10 \| grep -iE 'REPIN-426-8\|v10'` | `DECOMP_SHA := 8369a016f` line present AND v10 landing commit with probe-green receipt | line absent / only STOP datum → baseline red-at-link (ledger §E) → **seat does not start** (LIVE: absent ⇒ FAIL) |
| P3 ⚠COND | waiver header landed-state (grep, never own — C6/§F) | `git show HEAD:host/bringup/waiver-header.sha256` | `93f0e5fa…` (post-v8 one-disclosed-commit) | `d4382fcd…` = pre-v8 → pairs with P1/P2 STOP (LIVE: d4382fcd ⇒ FAIL); any OTHER sha ⇒ STOP+escalate |
| P4 ⚠COND | T2+T3 seats landed per §8 order rows 4-5 (stop-1 / B2) | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` ; `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep 'CHECK(' \| grep -vc '^\s*#'` | g9_log cap **512** (T3's flip) AND hg3 truth **67** (label 68) | cap 256 / truth 63 = T3-unlanded marker ⇒ **seat does not start** (LIVE: 256 / 63 ⇒ FAIL). Any other pair ⇒ queue drift ⇒ STOP-with-datum |
| P5 | R-c/menu state upstream (row 3) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -n 'define RB_CANARY_MAX'` | `12` (R-c landed) | `7`/`8` ⇒ rows 2-3 unlanded ⇒ STOP (LIVE: 7 ⇒ FAIL) |
| P6 ⚠COND | preview.sh first-lander zone (stop-5 / B3): brand-knob row 6 and T6a row 7 precede | `git show HEAD:host/gx/preview/preview.sh \| sed -n '54p'` | whatever alternation is LIVE (6-8 subjects — needle quote governs, never line number) | `title-synth` already present ⇒ T4 already landed → stop, escalate (LIVE: original six subjects ⇒ brand-knob NOT first-lander yet; at seat splice titles into the live alternation) |
| P7 ⚠COND | T6a state for H-C needles (ps2 §2(c): same file, different zone) | `git show HEAD:host/gx/dl/gx_dl.mk \| grep -n 'menu:'` | menu row(s) present post-T6a link-row move ⇒ re-grep H-C needles against landed text | zero hits ⇒ unexpected ⇒ STOP-re-anchor (LIVE: `:33 menu:` + `:104` link row intact ⇒ T6a unlanded) |
| P8 | era-pin HELD (stop-4 discharged; MUST-NOT) | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | any other sha ⇒ pin bump by another lane (row B, #432-held) ⇒ STOP, never chase (LIVE: holds ✓) |
| P9 | SG-1 era re-extract at seat (ps2 B4 duty — type, don't trust paper) | `git show 8369a016f:src/pso/ui/frontend/TTitleScene.cpp \| sed -n '56,78p;102,149p;152,199p;203,205p'` vs ps2 §1.1 tip ranges | payloads match ps2 §1.1 table byte-for-byte (tables VERBATIM; lobby_record_table NORM-IDENTICAL w/ `&title_texture_list` spell-out) | any §1.1 range ≠ table ⇒ STOP that slice, pin-flag receipt (stop-11) |
| P10 | k4 zero at intake | `git ls-tree HEAD host/gx/dl/ \| grep -c title` ; `git show HEAD:host/gx/dl/gx_dl.mk \| grep -c 'title:'` ; `git show HEAD:host/gx/preview/preview.sh \| grep -c title` | `0` / `0` / `0` (LIVE: all 0 ✓) | nonzero ⇒ T4 already landed → stop, escalate |
| P11 | synth supply pair staged (never fabricate) | `ls host/bringup/local_assets \| grep -c title_synth` (path-class listing only) | 2 (`title_synth.gvm` + `.slices.json`; fnv pre-gate `0xFC1F1EB79CB71A66`, 65606 B) | absent ⇒ STOP — supply §5 ask, never generate at seat (LIVE: 2 ✓) |
| P12 | era-art gate state | `ls host/bringup/local_assets \| grep -ci Title_eng` | 0 = expected (synth-subset ONLY, stop-9; `title-genuine` = exit-3) | nonzero ⇒ real bytes landed ⇒ STOP: this brief covers synth subset only; full-T4 = separate re-typed lane (LIVE: 0 ✓) |
| P13 | driver/menu/frames baseline (stop-6 anchors) | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | driver naive 42 (LIVE: 42 ✓); menu 14/14 printf + frames 24/24·37/37·25/25 = run.sh receipts, Δ0 | ≠42 ⇒ witness-stack break ⇒ STOP-with-datum to ledger |
| P14 | needle inventory before typing | ps2 §2 H-A..H-E old-side needles each `grep -cF` == 1 at seat HEAD (re-verified count==1 this turn @`9b7a105` for H-C `menu: $(BIN)/gx_menu` :33 + link row :104, H-D `:54` case + `:6`/`:55` usage sites — note :55 carries echo-quoting, grep each site's own line) | all count==1 | any ≠1 ⇒ re-anchor by needle quote; unresolvable ⇒ STOP (no -w/-i/-E slack — a broadened hit is not a hit) |

**CONDITIONAL summary:** at write-turn every queue blocker (B1 v8/v9 probe-green, B2 T2/T3,
B3 first-lander state, P5 R-c) is CONFIRMED-UNSATISFIED — dispatch this brief only at a seat HEAD
where P1–P7 flip GO. B4 (k4 11-vs-12) is not a blocker — it is pinned by THIS seat's receipt.

## 4. Hunk pointers (paste-not-retype; full bodies live in ps2 §2 — cite, don't duplicate)

1. **H-A NEW `host/gx/dl/gx_title_dl.h`** — old side: file ABSENT (P10; re-run at seat). Payload =
   promoted tables re-extracted at seat per P9/ps2 §1.1 tip ranges (adopt tip spell-outs);
   + SG-2 concrete LIST-B (`0xAARRGGBB`, tint alpha per wave); + B2/B3 rotated-quad builders
   (builder+memcmp only, NO ring emission); + sin/cos mirror (gjSystem.c:233-245 formula, not libm).
2. **H-B NEW `host/gx/dl/gx_title_driver.cpp`** — old side: ABSENT (same). Frame composition over
   `gxh_dl_draw_plate` (`gx_dl.h:96-102`); `GX_TITLE_*` env law (`GX_TITLE_SYNTHETIC=1` REQUIRED,
   banner `SYNTHETIC title supply — NOT era art`; `GX_TITLE_SLICES` stays UNSET; `bound ==
   min(21, count)`; title-genuine = exit-3 loud-UNAVAILABLE while census 0/12); ring/pulse/blend/
   banner emissions GATED — non-0xA texids unbound ⇒ fail loud; ZERO new C in `gx_dl.c`/
   `gx_dl_metal.m`; B1 opaque-deviation CPU-composite additive (t4 §5).
3. **H-C `host/gx/dl/gx_dl.mk`** — needles: `menu: $(BIN)/gx_menu` (:33) + `$(BIN)/gx_menu:
   $(OUT)/gx_menu_driver.o … \\` link row (:104) — clone `:33` grammar for `title:` row +
   `$(BIN)/gx_title` block, same link-object family, **no `INPUT_OBJS`** (T5 stop-5). Re-grep
   post-T6a (P7).
4. **H-D `host/gx/preview/preview.sh`** — needles: `:54` case alternation + usage strings `:6`
   (comment) and `:55` (echo, quoted variant — each site rewritten per its own live line);
   append `title-synth|title-genuine` to whatever alternation is live (brand-knob first-lander
   law, stop-5). `:59-60` OUTDIR law UNEDITED.
5. **H-E SG-R1/R2/R3/R5 + HOLD-a3×3** — ride H-A/H-B as builder+memcmp legs; HOLD-a3 land as
   loud-SKIP CHECKs (denominators identical, brand-knob §2 H5 grammar); SG-R4/B4/B5 emission =
   genuine-only, OUT (stop-8).
6. **Re-grep-at-seat duty is MANDATORY** (v9-lands-code-before-this-seat heads-up): every old side
   is unique needle TEXT, never a line number; count==1 at seat HEAD before any paste.

## 5. Meters (ps2 §3 rows; landing-state-relative per ERRATA-4 §E; intake greps govern)

| meter | intake @seat HEAD | landing | note |
|---|---|---|---|
| **k4 title suite** | **0** (re-verify P10) | **11** (SG-1/2/3/5 + SG-R1/2/3/5 + HOLD-a3×3) **or 12** (+SG-4-partial) — **PINNED at THIS landing receipt** (B4/OQ-1); truth=printf, label=naive grep (+1 per CHECK-macro decl) | T5 carries +1–2 ⇒ terminal 12–14 pinned at T5 receipt |
| **SG-3 wire-stream golden** | — | receipt MUST print beside k4 figure: `fnv1a64` (repo prime `0x100000001B3`) of concatenated color0 byte stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120 — **sole baseline the T5 §2 gate greps** (ps2 §6 E4; wire-stream figure, never an era-pixel claim) | |
| g9_log marker | 512 expected post-T3 (P4) | Δ0 (T4 never touches bringup) | 256 at write-turn = T3-unlanded marker; flip belongs to T3 |
| hg3_trial | truth 67 / label 68 queue-expected | **Δ0** — T4 adds ZERO hg3 CHECKs | 63/64 live at write-turn (pre-T3); ≠67/68 at seat ⇒ re-anchor, deltas hold |
| menu | 14/14 printf | Δ0 | file-grep 8 is NOT the meter (ledger §0) |
| driver | naive 42 | Δ0 MUST-NOT | brand-knob law |
| frames suite | 24/24 · exit 37/37 · settled 25/25 | Δ0 UNMOVED | drift = stop-6 |
| pins | gitlink `8369a016f`; waiver BOTH `d4382fcd`@pre-v8/`93f0e5fa`@post-v8 (grep, never either-move); trio `c5dbc75d…`/18011B · `d5ede9bb…`/29799B · `0da56e92…`/12082B; L9 fnvs; supply goldens; `L9S2_*`; run.sh 14×EXIT=0 | any move = collision STOP | zero-move promise = free collision detector |

## 6. Stops (t45b §2 1-8 VERBATIM + ps2 §4 9-12; any ⇒ STOP, receipt, never paper over)

1. T2/T3 unlanded (P4) ⇒ seat does not start. 2. v8 unlanded / probe not green (P1/P2) ⇒ does not
start — baseline links NO without v8. 3. Post-v8 re-grep governs — every figure re-run at seat HEAD
before typing. 4. SG-1 era re-anchor — **DISCHARGED on paper by ps2 §1**; seat still re-extracts
same-turn (P9). 5. preview.sh `:54-55` first-lander needle law (P6). 6. `Title_eng` absent ⇒ pixel
legs fail-loud SKIP. 7. Any §5 pin move ⇒ STOP, disclose, revert, never re-pin blind; waiver move
needs Scott's explicit OK. 8. Ring leg out of scope (SG-R4, B4/B5, tex-bind seq — genuine-only).
9. **Era-art gate STOP: synth NEVER substitutes owner pixels**; no placeholder in an
owner-judgment frame; synthetic silhouette only. 10. `GX_TITLE_SYNTHETIC` receipts law: synth
archive accepted ONLY with `GX_TITLE_SYNTHETIC=1` + `bound == min(21, count)`; receipt MUST print
`SYNTHETIC title supply — NOT era art`; `GX_TITLE_SLICES` UNSET; synth never counts genuine;
missing banner = STOP. 11. Era re-extraction drift vs ps2 §1.1 table ⇒ STOP that slice, pin-flag.
12. t4 §6 stops 1-7 stay fireable (stop-6 suite drift, stop-7 wire-shape surprise).
Plus standing: `title-genuine` stays **exit-3 loud-UNAVAILABLE until Title_eng lands** — proving
exit-3 is its only legal tonight behavior; no -w/-i/-E needle broadening; no era-pin bump (row B,
#432-held).

## 7. Commit spec (race-errata law `9b7a105` binding)

- **Own-path list (exactly):** `host/gx/dl/gx_title_dl.h` · `host/gx/dl/gx_title_driver.cpp` ·
  `host/gx/dl/gx_dl.mk` · `host/gx/preview/preview.sh` · `docs/p3-t4-synth-1.md` (landing receipt:
  k4 grep figure 11/12 + SG-3 golden set + intake greps verbatim per ledger §0). `git add` per-path
  only — **no -A**.
- **Explicit pathspec commit:** `git commit -m MSG -- <the five own paths>` — never bare commit
  after shared `git add`; **never leave staged-but-uncommitted content in the index at lane end**
  (`docs/p3-race-errata-1.md`).
- **Claims==stat:** message file list == `git show --stat` file list, exactly (1-line per file).
- **Message skeleton:** `P3-T4-SYNTH-1 (build seat, §8 row 8, 3ev/cap4, HEAD <sha> verified
  same-turn at write AND commit step; submodule gitlink 8369a016f ls-tree same-turn, checkout
  untouched): <what typed: H-A..H-E per ps2 §2, needles re-grepped count==1 at seat HEAD>;
  receipt: k4 <11|12> pinned + SG-3 golden (color0-stream fnv f=0..120 + anchor emission fnvs
  f=0/30/60/90/119/120); battery Δ0 per §5; stops honored per §6; disc paths never printed;
  no -A/amend/push/kanban; index left clean; Scott Lowry identity. Claims==stat: <own-path list>`
- **Forbidden:** push, amend (drift disclosed append-style in next own-path commit), kanban,
  touching sibling-owned docs (`p3-repin-426-8.md`, `p3-closure-verify-1.md`,
  `p3-t3-seat-brief-1.md` stay out), reading the dirty working tree as source.

## 8. HARD CAP

**45 min seat wall-clock.** At cap: commit PARTIAL — own-path code already typed plus explicit
NOT-seat-ready rows (grep command + expected vs observed), stop-datum citing the blocker; never
push, never exceed 4 events, never type blind past cap.

*Claims==stat: docs/p3-t4-seat-brief-1.md (1 file)*

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L12. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
