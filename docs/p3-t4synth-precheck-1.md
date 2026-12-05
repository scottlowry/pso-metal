# P3-T4SYNTH-PRECHECK-1 — T4-synth paper pre-check @ HEAD `f261291` (zero-build, docs only)

Zero-build paper lane. Repo tip at write: `f261291` (re-resolved same-turn); HEAD moved since the
card's write-step `73e3e83` — drift = docs-only sibling commits + the engine landing `2082ffb`
(P3-RD-MULTIBIND-1, ancestor YES, 3 files gx_dl.c/.h/_metal.m) + `0d27f31` stop-datum. Committed
reads only (`git show HEAD:` / `git grep HEAD` / `git ls-tree HEAD`); working tree never read as
source; the 3 dirty trio files (`gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh` — R-c seat
lane payload, uncommitted) never read/staged/touched; engine trio (`gx_dl.c` / `gx_dl.h` /
`gx_dl_metal.m`) committed by `2082ffb`, never touched; untracked sibling docs left alone; submodule
gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched; disc
paths never printed; local_assets path-class names only (fnv/bytes never printed beyond the
path-class figures); no -A/amend/push/kanban/builds; Scott Lowry identity. Claims==stat:
docs/p3-t4synth-precheck-1.md (1 file).

Purpose: walk every P-gate row in `docs/p3-t4synth-arm-1.md` §4 and every synth-side cite in
`docs/p3-t4-synth-presheet-2.md` against CURRENT HEAD; mark each row STANDS / SHIFT / BROKEN /
SATISFIED-SINCE; emit updated P-gate state so the card at `69857c5` needs only a stamp, never a
retype.

## 1. P-gate rows — t4synth-arm §4 (all re-grepped at HEAD `f261291`)

| Row | Card expectation @73e3e83 | Live @f261291 | Verdict |
|---|---|---|---|
| P1 v8/v9 probe GREEN (linked-probe / battery v4) | v8 STOPPED at 426-6 datum — pending | LANDED `f82e564` (REPIN-V11-SEAT): GATE probe v4 GREEN — CLOSURE 78 rows missing=0, LEG0b GREEN, all lane legs rc=0, hg3_trial 63/63, menu 13/13, logo 13/13, driver CHECKs 42, supply goldens MATCH | **SATISFIED-SINCE** (card-time pending → landed Dec 1; not re-verified as a runtime, committed record only) |
| waiver `host/bringup/waiver-header.sha256` | `93f0e5fa` (v8 landed; `d4382fcd` => STOP) | `93f0e5fa` | **STANDS** (v8 landed 93f0e5fa; unchanged since card) |
| P2 T2+T3 landed — hg3 truth/label 67/68, g9_log cap 512 | T3-UNLANDED (63/64, 256) | hg3 truth `63` / label `64` (`grep -vc` = 63); `g9_log[256]` @`:28` (`g9_log[256]` == 1); zero `P3-T2-SEAT-1` / `P3-T3-SEAT-1` subjects; `tts` / `g9_t2_` / `title_scene_instance` == 0 | **UNSATISFIED — unchanged** (T3 seat UNLANDED) |
| P3 R-c landed — RB_CANARY_MAX 12 | R-c-UNLANDED (8, a3-fix-only) | `gx_menu_driver.cpp:57` `#define RB_CANARY_MAX 8`; engine landed `2082ffb` (3 files, ancestor YES); stop-datum `0d27f31` LANDED (menu 17/19, 7 MISMATCH rows — sheet-dispute, NOT regression); trio (`gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh`) UNCOMMITTED (3 M live) | **UNSATISFIED — unchanged** (engine landed, seat NOT landed; R-c' NOT seated; do NOT dispatch R-c' against `2082ffb`) |
| P4 BK/T6a landed — preview.sh first-lander state + gx_dl.mk link rows moved | BK-UNLANDED (`GX_LOGO_BRAND` == 0); T6a-UNLANDED (`title:` == 0) | `GX_LOGO_BRAND` == 0 (`preview.sh` grep == 0); `title:` == 0 in mk; `title:` == 0 in preview.sh; alternation still original 6 subjects (`:54`, needles count==1/1/2); mk link rows unmoved (`:33` `menu: $(BIN)/gx_menu`, `:104` `$(BIN)/gx_menu: $(OUT)/gx_menu_driver.o …`) | **UNSATISFIED — unchanged** |
| B4 k4 pinned (11 or 12 at THIS landing receipt) | not pinned (card-time duty) | title surface absent (`ls-tree` title == 0; mk `title:` == 0; preview.sh title == 0; `GX_TITLE_SYNTHETIC` == 0; `GX_TITLE_EXIT`/`GX_TITLE_SLICES` == 0; k4 == 0) | **UNSATISFIED — unchanged** (pinned by the seat's landing receipt, not this card; duty stands) |
| Era-art gate — `Title_eng` absent (synth-only) | 0 Title_eng | `ls host/bringup/local_assets` Title_eng == 0 (synth pair PRESENT, 2 files) | **STANDS** (gate held, unchanged) |
| Gitlink `external/pso-decomp` | `8369a016f…` MUST-NOT move | `8369a016f5f2ca900945c77e2c43a31989e13975` (ls-tree same-turn) | **STANDS** |

Card-time P1–P5 verdicts (card §5 "Expected live state at write-turn"): P1 v8/v9 → **flipped SATISFIED-SINCE** (f82e564); waiver → **STANDS**; P2 T2+T3 → **UNSATISFIED, unchanged**; P3 R-c → **UNSATISFIED, unchanged** (engine landed, seat NOT); P4 BK/T6a → **UNSATISFIED, unchanged**; era-art gate → **STANDS**; B4 → **UNSATISFIED, unchanged**. Net: the dispatch gate (P1–P4 + BK/T6a + B4) is still **NOT met** — T4-synth stays PARKED behind T6a. Only P1 flipped since card-time.

## 2. synth-side cites — p3-t4-synth-presheet-2.md §1–§5 (all re-verified at HEAD `f261291`)

### 2a. §1 era-cite adjudication (gitlink FROZEN @`8369a016f`)

| Cite | Card-time verdict | Live @f261291 | Verdict |
|---|---|---|---|
| `include/pso/math/AngleLookup.h` (:6-19) == blob | STABLE | gitlink held; era reads object-level only, unchanged | **STANDS** (gitlink frozen; not re-read) |
| `src/pso/math/SinCosTable.cpp` (:16) == blob | STABLE | same | **STANDS** (gitlink frozen) |
| `src/pso/render/gjSystem.c` (:233-245) == blob | STABLE | same | **STANDS** (gitlink frozen) |
| `src/pso/render/ScreenPrimitiveDraw.cpp` (:22/:27) == blob | STABLE | same | **STANDS** (gitlink frozen) |
| `src/pso/ui/frontend/TTitleScene.cpp` (:57-215 SG-1 …) | MOVED, re-anchored (§1.1) | same tip `a60f8a7fe` (gitlink frozen); tip ranges :56-78 / :102-149 / :152-199 / :203-205 | **STANDS** (§1.1 typed tip ranges still valid at frozen pin) |
| `src/pso/ui/TTitleMenu.cpp` (:35-37…:137) | MOVED +1 | same | **STANDS** (§1.2 typed tip ranges) |
| `src/pso/ui/frontend/TTitleBackground.cpp` (:16-17…:152) | STABLE-LINE, sig retype | same | **STANDS** (§1.3) |
| `src/pso/ui/frontend/TitleBackground.cpp` (:18-41, :43-52, :54-60) | MOVED −7 | same | **STANDS** (§1.4) |
| `src/pso/ui/TitleTextures.cpp` (:22-45, :64-66) | STABLE-LINE | same | **STANDS** |
| `src/pso/render/ChunkMaterialState.cpp` (:191-196) | MOVED→:190-195 | same | **STANDS** |
| `src/pso/render/render_util.cpp` (:186-202, :286, :289) | MOVED→:185-201 / :277 / :280 | same | **STANDS** |
| `src/pso/system/task/TObject.cpp` (:146-153) | MOVED→:143-150 | same | **STANDS** |
| `src/pso/ui/frontend/DrawLine.cpp` (:42) | DELETED | same | **STANDS** (gate law survives; prose only) |
| `src/pso/unk/TLobby_80228154.cpp` + `TLobby_801E2F94.cpp` + `include/pso/unk/TLobby_80228154.h` | DELETED, successors verified | same | **STANDS** (successor-line cites unchanged) |
| `src/pso/ui/window/TWindowSubStatusDisp_803DEE6C.cpp` (:67-118, :121-125) | DELETED, successors verified | same | **STANDS** |
| `include/pso/unk/text_803DA798.h` + `src/pso/unk/text_803DD5E0.cpp` | DELETED — H-1 HOLD-prose only | same | **STANDS** (bytes-gated, not synth-subset) |

Era side CLEARED at card-time; nothing has drifted since (gitlink frozen @`8369a016f`, verified
same-turn). §1 remains valid.

### 2b. §2 byte-typed hunks — needles re-grepped at HEAD `f261291`

| Needle | Card-time | Live @f261291 | Verdict |
|---|---|---|---|
| H-A NEW `host/gx/dl/gx_title_dl.h` (old side: file ABSENT) | verified | `git ls-tree HEAD host/gx/dl/` == 0 title entries; no `gx_title_dl.h` in HEAD | **STANDS** (absent; re-run count==1 at seat) |
| H-B NEW `host/gx/dl/gx_title_driver.cpp` (old side: file ABSENT) | verified | absent; no title files anywhere in HEAD (`git grep GX_TITLE_*` == 0; `ls-tree` title == 0) | **STANDS** (absent; zero zone collision at HEAD) |
| H-B frame-composition cite `gxh_dl_draw_plate` (`gx_dl.h:96-102`) | card cites :96-102 | symbol at `gx_dl.h:107-110` (`int gxh_dl_draw_plate(unsigned ndraws, const float *vc, const unsigned *nv, …)`); :96-102 spans flush/dump/dump_png | **SHIFT** — new anchor `gx_dl.h:107-110` (engine landed `2082ffb`; card's `:96-102` stale). Symbol + signature STANDS; line cite re-typed |
| H-C `gx_dl.mk` needle 1 `menu: $(BIN)/gx_menu` (`:33`) | count==1 | `:33` count==1 | **STANDS** |
| H-C `gx_dl.mk` needle 2 `$(BIN)/gx_menu: $(OUT)/gx_menu_driver.o …` (`:104`) | count==1 | `:104` count==1 | **STANDS** |
| H-C no `INPUT_OBJS` (T5 stop-5) | verified | `git show HEAD:host/gx/dl/gx_dl.mk \| grep -cF 'INPUT_OBJS'` == 0 | **STANDS** |
| H-D `:54` `case "$SUBJECT" in window|dl|menu|logo|logo-genuine|frames-genuine) ;; *)` | count==1 | `:54` count==1 | **STANDS** at HEAD — but **SHIFT-pending**: the R-c' preview hunk is UNCOMMITTED (trio M); seat MUST re-anchor by needle quote, never line number (collision law, t45 §1) |
| H-D `:6` `# usage: preview.sh <window|dl|menu|logo|logo-genuine|frames-genuine> [iterations=3]` | count==1 | `:6` count==1 | **STANDS** at HEAD — same SHIFT-pending caveat (trio M) |
| H-D `:55` echo usage line (two sites, rewritten identically) | count==2 (:6 + :55) | `:6` + `:55` both present, count==2 | **STANDS** at HEAD — same SHIFT-pending caveat |
| H-D `:59-60` OUTDIR law UNEDITED | verified | `:59` `OUTDIR=${OUTDIR:-/tmp/preview-$SUBJECT-$(date +%Y%m%d-%H%M%S)}` + `:60` `case "$OUTDIR" in "$R"/*) …` present, md5-family stable | **STANDS** |
| H-E T4b-subset gates (SG-R1/R2/R3/R5 + HOLD-a3) | ride H-A/H-B | no separate file hunks; needles = H-A/H-B shapes (all STANDS) | **STANDS** |

### 2c. §3 meter expectations

| Row | Card-time | Live @f261291 | Verdict |
|---|---|---|---|
| hg3 truth 67 / label 68 (ERRATA-3 +4) | live 63/64 (T3 unlanded) | truth 63 / label 64 | **UNSATISFIED — unchanged** (T3 seat UNLANDED) |
| menu CHECK( count | live 13/13 post-E1 | `gx_menu_driver.cpp` CHECK( == 8 (naive grep) | **UNSATISFIED — unchanged** (T3/BK unlanded; seat greps govern; label 9 pending E2 grammar) |
| driver naive 42 | 42 | 42 | **STANDS** (`gx_logo_driver.cpp` CHECK( count == 42) |
| frames 24/24·37/37·25/25 | Δ0 at intake | Δ0 (no frames-genuine landing) | **STANDS** (unchanged) |
| k4 == 0 | 0 (title absent) | 0 | **STANDS** (k4 == 0; title files absent — re-verify at seat) |

### 2d. §4 stops 1–12

| Stop | Card-time | Live @f261291 | Verdict |
|---|---|---|---|
| stop-1 (T2/T3-unlanded seat order) | live | T2/T3 unlanded — stop-1 LIVE | **UNSATISFIED — unchanged** |
| stop-2 (v8/v9 probe not green) | live | v8/v9 landed f82e564, probe v4 GREEN (committed record) | **SATISFIED-SINCE** |
| stop-3 (post-v8 re-grep governs) | live | n/a — seat-time duty | **STANDS** (duty unchanged) |
| stop-4 (SG-1 era re-anchor) | DISCHARGED | same (gitlink frozen) | **STANDS** (§1 CLEARED) |
| stop-5 (preview.sh brand-knob first-lander) | live | BK unlanded; trio M pending — needle law stands | **UNSATISFIED — unchanged** (duty stands) |
| stop-6 (Title_eng absent ⇒ pixel legs fail-loud SKIP) | live | Title_eng == 0 — stop-6 LIVE | **STANDS** (gate held) |
| stop-7 (§4 pin move ⇒ STOP+revert) | live | gitlink held; waiver 93f0e5fa; trio pins c5dbc75d/18011B · d5ede9bb/29799B · 0da56e92/12082B unchanged (never read); L9 fnvs unchanged | **STANDS** |
| stop-8 (ring emission out of scope) | live | same | **STANDS** |
| stop-9 (era-art gate STOP) | live | Title_eng == 0 — synth-only | **STANDS** |
| stop-10 (GX_TITLE_SYNTHETIC receipts law) | live | GX_TITLE_SYNTHETIC == 0; receipts law unchanged | **STANDS** |
| stop-11 (era re-extraction drift at seat) | live | seat-time duty | **STANDS** |
| stop-12 (t4 §6 stops 1–7) | live | same | **STANDS** |

### 2e. §5 SEAT-READY verdict (card-time) vs live

Card verdict: **SEAT-READY: YES — at current pin `8369a016f`** (era-side CLEARED; dispatch gate
still unmet). Live @f261291: the era side remains CLEARED (gitlink frozen, §1 rows STANDS,
§2 needles count==1/0 as typed). The dispatch gate (P1–P4 + BK/T6a + B4) remains **NOT met** —
P2/P3/P4/B4 unchanged UNSATISFIED. The paper side is therefore still **SEAT-READY (paper) —
NOT seatable (dispatch)**: the card at 69857c5 needs only a stamp, never a retype.

Named blockers B1–B4: **B1 SATISFIED-SINCE** (v8/v9 landed f82e564, probe v4 GREEN, battery GREEN);
**B2 UNSATISFIED** (T2/T3 seats — hg3 63/64, g9_log 256, 0 T3 markers); **B3 UNSATISFIED**
(brand-knob first-lander state pending — BK unlanded, trio uncommitted); **B4 UNSATISFIED**
(k4 11/12 pinned by the seat's landing receipt, not this card — duty stands).

### 2f. §6 E4 (landing-receipt contents addendum)

SG-3 wire-stream golden (fnv1a64 of concatenated color0 byte stream f=0..120 + per-anchor-frame
emission-list fnvs f=0/30/60/90/119/120) — landing-receipt duty, unchanged; not a paper blocker.

## 3. Card-vs-live drift summary

- **Flipped since card-time (69857c5):** P1 v8/v9 probe GREEN (f82e564 — v8 STOPPED → landed);
  waiver 93f0e5fa (STANDS, was pending at card-time). 0 of P2–P4 rows flipped.
- **Changed since card-time, still open:** engine landed `2082ffb` (gx_dl.c/.h/_metal.m committed)
  → H-B `gxh_dl_draw_plate` anchor SHIFT (`:96-102` → `:107-110`); engine landed ⇒ R-c' engine
  side done but seat NOT landed (menu 17/19, 7 MISMATCH rows, trio UNCOMMITTED — stop-datum
  0d27f31); R-c' trio preview.sh hunk UNCOMMITTED (trio M — alternation rows SHIFT-pending at
  seat).
- **Unchanged:** gitlink 8369a016f; waiver 93f0e5fa; hg3 63/64; g9_log 256@:28; RB_CANARY_MAX 8;
  GX_LOGO_BRAND 0; alternation 6-subject; mk link rows :33/:104; title surface absent; local_assets
  0 Title_eng / 2 title_synth (65606 B + 607 B, fnv 0xFC1F1EB79CB71A66 / 0xEB23B61F7CBA5376);
  driver 42; 3 M trio (never read); `??` = 5 build/ dirs + scratch/ (no sibling docs — census
  5f11d3a said 5 build/ + scratch/ + sibling docs).

## 4. Literal-command errata (not re-typed in this lane)

- Arm card §5's fnv one-liner (`[exec('h^=b;h=(h*0x100000001B3)%(2**64)') for b in …]`) prints the
  INITIAL hash (0xcbf29ce484222325) under Python 3 (exec inside a list comprehension does not
  bind `h` in the outer scope). The expected golden `0xfc1f1eb79cb71a66` is CORRECT — it matches
  via a plain loop (verified same-turn). The card's expected value STANDS; the literal command is
  broken on py3 — seat should re-type the fnv command or use the plain-loop form.
- Presheet-2 §2 H-B cite `gx_dl.h:96-102` for `gxh_dl_draw_plate` — stale post-engine-landing;
  new anchor `gx_dl.h:107-110` (symbol + signature unchanged; engine landed 2082ffb).
- Card §8 prior-state line "?? = 5 build/ dirs + scratch/ + sibling docs" — stale; live `??` is
  5 build/ dirs + scratch/ only (no sibling docs untracked).

## 5. Verdict

**Paper side: SEAT-READY (paper) — dispatch NOT met.** The era side of the link-surface T4 HOLD
remains CLEARED (gitlink frozen @`8369a016f`; §1 rows STANDS; §2 needles count==1/0 as typed;
§2 H-B anchor re-typed). The dispatch gate is NOT met: P2 (T2+T3) / P3 (R-c) / P4 (BK/T6a) / B4 (k4
11-12 pinned) all remain UNSATISFIED and unchanged; only P1 (v8/v9 probe GREEN) flipped
SATISFIED-SINCE. Card at 69857c5 needs only a stamp: (a) P1 SATISFIED-SINCE @f82e564; (b) H-B
anchor SHIFT :96-102 → :107-110; (c) §8 "??" shape stale (5 build dirs + scratch/); (d) §5 fnv
literal-command py3 bug noted — expected golden STANDS. NO retype of the dispatch GOAL paragraph,
§4 gate, or §5/§6 rows. T4-synth stays PARKED behind T6a; do NOT dispatch against HEAD `f261291`.

---

**P3-T2L-STAMP-4 (2026-12-02) — T2-landing errata stamp (append-only, zero-build, own-path explicit pathspec; committed reads only — host/ working tree never read/staged/touched, T3 seat stopped-as-payload per 1057347; submodule gitlink 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Re-verified at HEAD `d3145e7` (305c9e4 P3-T2-SEAT-1 in history). No landed text rewritten.

1. **P2 row — stale.**
   stale: §1 P2 row "zero `P3-T2-SEAT-1` / `P3-T3-SEAT-1` subjects; `tts` / `g9_t2_` / `title_scene_instance` == 0 | UNSATISFIED — unchanged (T3 seat UNLANDED)"
   corrected: T2 LANDED at 305c9e4 — `^P3-T2-SEAT-1` == 1; tts ≥ 1 (4 lines); g9_t2_ ≥ 1 (14 lines: seam 12 + prelude 2); title_scene_instance ≥ 1 (1 file, 4 lines); T3 still UNLANDED (hg3 63/64; g9_log 256; `^P3-T3-SEAT-1` == 0 — seat STOPPED per 1057347). P2's T2 half MET; T3 half unmet.
   re-check: `git rev-list -1 --grep='^P3-T2-SEAT-1' HEAD` → 305c9e4b8fdf…; `git grep -c 'title_scene_instance' HEAD -- host/ | wc -l` → 1.

2. **B4 row — stale.**
   stale: §1 B4 row "title surface absent (ls-tree title == 0; mk `title:` == 0; preview.sh title == 0; `GX_TITLE_SYNTHETIC` == 0; `GX_TITLE_EXIT`/`GX_TITLE_SLICES` == 0; k4 == 0) | UNSATISFIED — unchanged"
   corrected: `GX_TITLE_SYNTHETIC` == 2 lines (landed loader); `GX_TITLE_GVM` == 6 lines; `GX_TITLE_SLICES` == 0 / `GX_TITLE_EXIT` == 0 (still absent — T4/T5 env law not landed); ls-tree title == 0 / mk `title:` == 0 / preview.sh title == 0 / k4 == 0 STILL true.
   re-check: `git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/` → 2; `git grep -c 'GX_TITLE_SLICES' HEAD -- host/` → 0.

3. **stop-10 + H-B rows — stale.**
   stale: §1 stop-10 row "GX_TITLE_SYNTHETIC == 0; receipts law unchanged | STANDS" + §2b H-B row "absent; no title files anywhere in HEAD (`git grep GX_TITLE_*` == 0; ls-tree title == 0) | STANDS"
   corrected: `git grep -c 'GX_TITLE_' HEAD -- host/` → 8 lines (1 file: hg3_trial_seam.cpp — T2's landed loader); ls-tree title == 0 stands (gx_title_dl.h/gx_title_driver.cpp absent — T4-absent claim unchanged).
   re-check: `git grep -c 'GX_TITLE_' HEAD -- host/` → 8; `git ls-tree HEAD host/gx/dl/ | grep -c title` → 0.

4. **2e B2 row — stale.**
   stale: §2e "B2 UNSATISFIED (T2/T3 seats — hg3 63/64, g9_log 256, 0 T3 markers)"
   corrected: T2 landed; T3 unlanded (hg3 63 truth/64 label; g9_log 256; 0 T3 markers — `g9_part_ids`/`x:chr-sel-reset`/`HG3.282` == 0). B2's T2 half MET; T3 half unmet.
   re-check: `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_part_ids\\|x:chr-sel-reset\\|HG3.282'` → 0.

Claims==stat: docs/p3-t4synth-precheck-1.md (1 file).
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t4synth-precheck-1.md:28 needle "alternation still original 6 subjects (`:54`, needles count==1/1/2)" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t4synth-precheck-1.md:132 needle "alternation 6-subject; mk link rows :33/:104" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
