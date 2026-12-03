# P3-T4SYNTH-RECHECK-1 — T4-synth machine-claim re-tick @ HEAD `8767f66` (zero-build, docs only)

**Re-tick lane (E10, easy).** Re-ran every machine-claim row from the two T4-synth docs against
CURRENT HEAD committed blobs. Zero-build — committed reads only (`git show HEAD:` / `git grep HEAD`
/ `git ls-tree HEAD` / `git log --grep` / `git log -1 -S`); working tree never read as source; the
six host/bringup T3-seat payload files (`gen_ladder9_trial.py` / `hg3_trial_seam.cpp` /
`hg3_trial_test.cpp` / `ladder7_run_prelude.h` / `ladder9_trial_prelude.h` / `ladder7_seam.cpp`)
read via `git show HEAD:` only, never staged/touched; submodule gitlink
`8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched; disc paths never
printed; local_assets path-class only; no -A/amend/push/kanban/builds; Scott Lowry identity.

**Write-step HEAD:** `8767f665687362047f73426d8aab72b26484aaf2` (re-resolved same-turn).
**Commit-step HEAD:** re-resolved same-turn at commit (printed below).

## 0. Headline

Both prior docs were written at a T3-UNLANDED tip (`f261291` precheck @ `73e3e83` write; `9c517b6`
wakeprep @ `d3145e7` write). Since then the chain advanced: **T2 seat `305c9e4` (P3-T2-SEAT-1)** and
**T3 seat `eb8affe` (P3-T3-SEAT-1)** both LANDED, plus **R-c reseat `b21b669` (P3-RC-RESEAT-2)**.
Eight machine-claim rows flipped between the docs' write-tips and current HEAD; all eight are
attributed to a real commit (see DEVIATION rows). Title surface (gx_title_dl.h / gx_title_driver.cpp)
remains ABSENT, k4 == 0, gitlink and waiver hold — T4-synth stays PARKED behind T6a.

## 1. Machine-claim re-tick table (then-value per doc → now-value @ `8767f66`)

| # | Doc row (claim) | Command | Then (precheck `f261291` / wakeprep `9c517b6`) | Now @`8767f66` | Verdict |
|---|---|---|---|---|---|
| 1 | RB_CANARY_MAX @:57 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n 57p` | precheck `8` / wakeprep `12` | `#define RB_CANARY_MAX 12` | **CHANGED** (b21b669) |
| 2 | gx_menu_driver `CHECK(` naive | `grep -c 'CHECK('` | precheck `8` / wakeprep `9` | `9` | **CHANGED** (b21b669) |
| 3 | gx_logo_driver `CHECK(` naive | `git show .../gx_logo_driver.cpp \| grep -c 'CHECK('` | wakeprep `42` | `42` | HOLDS |
| 4 | gx_logo_driver `CHECK(` call-site | `grep -cE '^[[:space:]]*CHECK\('` | wakeprep `41` | `41` | HOLDS |
| 5 | gx_logo_driver `wc -l` | `wc -l` | wakeprep `1787` | `1787` | HOLDS |
| 6 | gx_logo_driver `controller_stuff` stub | `grep -cF 'void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }'` | wakeprep exp `0` (AT-LANDING) | `1` | HOLDS (stub retired, as expected) |
| 7 | `GX_TITLE_SYNTHETIC` line count | `git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/` | precheck `0` / wakeprep `2` | `2` (hg3_trial_seam.cpp) | **CHANGED** (305c9e4) |
| 8 | `GX_TITLE_GVM` line count | `git grep -c 'GX_TITLE_GVM' HEAD -- host/` | wakeprep `6` | `6` | HOLDS |
| 9 | `GX_TITLE_SLICES` line count | `git grep -c 'GX_TITLE_SLICES' HEAD -- host/` | precheck `0` / wakeprep `0` | `0` | HOLDS |
| 10 | `GX_TITLE_EXIT` line count | `git grep -c 'GX_TITLE_EXIT' HEAD -- host/` | precheck `0` / wakeprep `0` | `0` | HOLDS |
| 11 | `git grep GX_TITLE_` total lines | `git grep -c 'GX_TITLE_' HEAD -- host/` | precheck `0` / wakeprep `8` | `8` (1 file: hg3_trial_seam.cpp) | **CHANGED** (305c9e4) |
| 12 | `gx_title_dl.h` ls-tree presence | `git ls-tree HEAD host/gx/dl/ | grep -c title` | precheck `0` | `0` | HOLDS |
| 13 | `gx_title_driver.cpp` ls-tree presence | `git ls-tree HEAD host/gx/dl/ | grep -c gx_title_driver` | precheck `0` | `0` | HOLDS |
| 14 | `gxh_dl_draw_plate` anchor | `git show HEAD:host/gx/dl/gx_dl.h | grep -n 'gxh_dl_draw_plate'` | wakeprep `:107` (card `:96-102` stale) | `:107` | HOLDS |
| 15 | `gx_dl.mk` menu link `:33` | `grep -cF 'menu: $(BIN)/gx_menu'` | `1` | `1` | HOLDS |
| 16 | `gx_dl.mk` link row `:104` | `grep -cF '$(BIN)/gx_menu: $(OUT)/gx_menu_driver.o'` | `1` | `1` | HOLDS |
| 17 | `gx_dl.mk` `INPUT_OBJS` | `grep -cF 'INPUT_OBJS'` | `0` | `0` | HOLDS |
| 18 | `gx_dl.mk` `title:` | `grep -cF 'title:'` | `0` | `0` | HOLDS |
| 19 | `preview.sh` `GX_LOGO_BRAND` | `grep -cF 'GX_LOGO_BRAND'` | `0` | `0` | HOLDS |
| 20 | `preview.sh` `title:` | `grep -cF 'title:'` | `0` | `0` | HOLDS |
| 21 | `preview.sh` `title` word | `grep -c 'title'` | `0` | `0` | HOLDS |
| 22 | `preview.sh` alternation count | `grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine'` | `3` | `3` | HOLDS |
| 23 | `preview.sh` `case` `:54` | `sed -n 54p` | count==1 | count==1 | HOLDS |
| 24 | `preview.sh` `wc -l` | `wc -l` | wakeprep `342` | `342` | HOLDS |
| 25 | `preview.sh` `exit 3` | `grep -cF 'exit 3'` | wakeprep `9` | `9` | HOLDS |
| 26 | `gx_menu_driver.cpp` `wc -l` | `wc -l` | wakeprep `616` | `616` | HOLDS |
| 27 | `spawn_canary(` lines | `grep -c 'spawn_canary('` | wakeprep `13` | `13` | HOLDS |
| 28 | `spawn_canary(` calls | `grep -oE 'spawn_canary\([0-9]' | wc -l` | wakeprep `12` | `12` | HOLDS |
| 29 | `A88C5A36FCE92E31` | `grep -c 'A88C5A36FCE92E31'` | wakeprep `2` | `2` | HOLDS |
| 30 | waiver `cut -c1-8` | `git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8` | `93f0e5fa` | `93f0e5fa` | HOLDS |
| 31 | gitlink `external/pso-decomp` | `git ls-tree HEAD external/pso-decomp` | `8369a016f…` | `8369a016f5f2ca900945c77e2c43a31989e13975` | HOLDS |
| 32 | hg3 truth / label | `grep 'CHECK(' | grep -vc '^[[:space:]]*#'` / `grep -c 'CHECK('` | precheck `63/64` / wakeprep AT-LANDING `67/68` | `67` / `68` | **CHANGED** (eb8affe) |
| 33 | `g9_log` cap | `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -oE 'g9_log\[[0-9]+\]'` | precheck `256` / wakeprep AT-LANDING `512` | `g9_log[512]` | **CHANGED** (eb8affe) |
| 34 | `^P3-T2-SEAT-1` anchored | `git log --all --grep='^P3-T2-SEAT-1' --oneline | wc -l` | wakeprep `0` | `1` | **CHANGED** (305c9e4) |
| 35 | `^P3-T3-SEAT-1` anchored | `git log --all --grep='^P3-T3-SEAT-1' --oneline | wc -l` | wakeprep `0` | `1` | **CHANGED** (eb8affe) |
| 36 | `Title_eng` local_assets | `git ls-tree HEAD host/bringup/local_assets | grep -c Title_eng` | `0` | `0` | HOLDS |
| 37 | k4 title surface (absent) | ls-tree title == 0; mk `title:` == 0; preview.sh title == 0; `GX_TITLE_SYNTHETIC` present-only-as-loader | `0` | `0` (title files still absent) | HOLDS |

**Totals: HOLDS 29 / CHANGED 8.**

## 2. DEVIATION / GAP rows (every CHANGED row, attributed to the commit that moved it)

| # | Row | Then → Now | Commit that moved it | Type |
|---|---|---|---|---|
| 1 | RB_CANARY_MAX 8 → 12 | b21b669 P3-RC-RESEAT-2 (`-S'RB_CANARY_MAX 12'`) | expected seat delta |
| 2 | gx_menu `CHECK(` 8 → 9 | b21b669 P3-RC-RESEAT-2 (`-S'CHECK('`) | expected seat delta |
| 7 | `GX_TITLE_SYNTHETIC` 0 → 2 | 305c9e4 P3-T2-SEAT-1 (`-S'GX_TITLE_SYNTHETIC' -- hg3_trial_seam.cpp`) | T2 loader landed |
| 11 | `git grep GX_TITLE_` 0 → 8 | 305c9e4 P3-T2-SEAT-1 (same loader, 1 file) | T2 loader landed |
| 32 | hg3 truth/label 63/64 → 67/68 | eb8affe P3-T3-SEAT-1 (`-S'CHECK(' -- hg3_trial_test.cpp`) | T3 +4 (t23 §2 law) |
| 33 | g9_log 256 → 512 | eb8affe P3-T3-SEAT-1 (`-S'g9_log\[512\]'`) | T3 cap bump |
| 34 | `^P3-T2-SEAT-1` 0 → 1 | 305c9e4 P3-T2-SEAT-1 | T2 seat landed |
| 35 | `^P3-T3-SEAT-1` 0 → 1 | eb8affe P3-T3-SEAT-1 | T3 seat landed |

**No unexplained GAP.** Every CHANGED row traces to a real landed commit (`b21b669` R-c reseat,
`305c9e4` T2 seat, `eb8affe` T3 seat). The precheck `f261291` values for rows 1/2/7/11/32/33/34/35
were STALE at its write-tip (pre-T2/pre-T3); the wakeprep `9c517b6` values already anticipated T2
(row 34) but pre-dated T3 (rows 32/33/35). No re-run disagreed with the committed blob.

## 3. Net state @ HEAD `8767f66`

- **Dispatch gate (P2 + P4 + B4 + era-art): still NOT met.** T3 now LANDED (P2 T3-half MET) but P4
  (BK/T6a) and B4 (k4 pinned at landing receipt) remain open; `GX_TITLE_SYNTHETIC` 2 lines is the
  T2 loader, not a T4 title surface — `gx_title_dl.h` / `gx_title_driver.cpp` ls-tree 0, k4 0.
- **T4-synth stays PARKED behind T6a.** No dispatch against HEAD. Card `69857c5` needs only a stamp
  for the new T3/T2 reality; no retype of the dispatch GOAL / §4 gate / §5 rows.
- **HOLDS hold:** title-absence law, k4==0, gitlink `8369a016f`, waiver `93f0e5fa`, mk link rows
  `:33`/`:104`, alternation 6-subject, driver 42/41, logo 1787 L, R-c meters (RB_CANARY 12, spawn
  13/12, A88C5A36 2, menu 616 L, preview 342 L, exit-3 9), H-B anchor `:107`.

---

**P3-T4SYNTH-RECHECK-1 (2026-12-02) — re-tick, own-path explicit pathspec; zero-build committed reads
only — host/bringup T3-seat payload files read via git show HEAD: only, never staged/touched;
submodule gitlink 8369a016f untouched (ls-tree same-turn); no -A/amend/push/kanban/builds; disc
paths never printed; local_assets path-class only; Scott Lowry identity.** Re-tick of
docs/p3-t4synth-precheck-1.md (`f261291`) and docs/p3-t4synth-wakeprep-1.md (`9c517b6`) at current
HEAD `8767f66`. T2 seat `305c9e4` + T3 seat `eb8affe` landed since both docs; 8 machine-claim rows
CHANGED, all attributed (b21b669 / 305c9e4 / eb8affe); 29 HOLDS; 0 unexplained GAP. Title surface
still absent, k4 0, gitlink + waiver hold. Claims==stat: docs/p3-t4synth-recheck-1.md (1 file).
