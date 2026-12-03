# P3-TITLESUPPLY-TICK-1 — title-supply census tick (ZERO-BUILD, 2026-12-02, E11)

Lane E11 tick over the two landed title docs. Re-verified every quoted count/anchor at current HEAD
against committed blobs only (`git show HEAD:path`, `git grep -cF HEAD -- <path>`, `git ls-tree HEAD
<path>`). Working tree never read as source except the read-only `host/bringup/local_assets/` listing
(path-class names only; asset bytes never committed). Submodule `external/pso-decomp` gitlink
`8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched. Disc paths never
printed. No -A/amend/push/builds.

Write-step HEAD: `8767f665687362047f73426d8aab72b26484aaf2` (P3-GITLINK-ROWS-1)
Commit-step HEAD: (re-resolved below)

## 0. Source reads (this turn, committed blobs)
- `docs/p3-title-supply-1.md` — read in full @HEAD.
- `docs/p3-title-queue-census-1.md` — read in full @HEAD.
- Both still present @HEAD (`git ls-tree --name-only HEAD docs/` lists both).

## 1. VERIFY TABLE (claim / command / THEN @5f11d3a / NOW @8767f66 / verdict)

| Claim (from census) | Command | THEN @5f11d3a | NOW @8767f66 | Verdict |
|---|---|---|---|---|
| Repo tip | `git rev-parse HEAD` | `5f11d3a` (commit-step) / `30bb230` (write) | `8767f66` (P3-GITLINK-ROWS-1) | CHANGED — docs-sibling drift since census; integrator band |
| gitlink `external/pso-decomp` held | `git ls-tree HEAD external/pso-decomp` | `8369a016f…` HELD | `8369a016f5f2ca900945c77e2c43a31989e13975` | HOLDS |
| waiver `waiver-header.sha256` | `git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8` | `93f0e5fa…` | `93f0e5fa` | HOLDS |
| title surface ABSENT: `g9_t2_` in host/ | `git grep -cF g9_t2_ HEAD -- host/` | 0 | 0 (repo-wide 0) | HOLDS |
| title surface ABSENT: `title_scene_instance` in host/ | `git grep -cF title_scene_instance HEAD -- host/` | 0 | 0 (repo-wide 0) | HOLDS |
| title surface ABSENT: `GX_TITLE_*` in host/ | `git grep -cF GX_TITLE_ HEAD -- host/` | 0 | 0 (repo-wide 0) | HOLDS |
| T2/T3 seat markers absent | `git grep -cF P3-T2-SEAT-1 / P3-T3-SEAT-1 HEAD -- host/` | 0 | 0 / 0 | HOLDS |
| hg3 `CHECK(` label 64 / truth 63 | `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF CHECK(` | 64 label / 63 truth (`grep -vc '^[[:space:]]*#'`=63) | 68 `CHECK(`; 606 non-comment lines of 615 total | CHANGED — hg3_trial_test.cpp grew (~68 L → 615 L); +4 CHECK |
| `g9_log[256]` == 1 @`:28` | `git show HEAD:host/bringup/hg3_trial_test.cpp | sed -n '28p'` | `g9_log[256]` present @:28 | :28 now `#define CHECK(...)`; `g9_log[256]` literal = 0; no `g9_log[N]` literal | STALE — anchor moved off :28; array-size literal form changed |
| `RB_CANARY_MAX` @`gx_menu_driver.cpp:57` == 8 | `git show HEAD:host/bringup/gx_menu_driver.cpp | sed -n '57p'` | 8 (a3-fix-only; R-c expects 12) | FILE ABSENT — `host/bringup/gx_menu_driver.cpp` not in HEAD, not in working tree | STALE — R-c trio file no longer present at HEAD/WT |
| `preview.sh` :54 alternation (6 subjects, no title-*) | `git show HEAD:preview.sh | sed -n '54p'` | `window|dl|menu|logo|logo-genuine|frames-genuine` | FILE ABSENT — root `preview.sh` not in HEAD, not in working tree | STALE — R-c trio file gone; committed `host/gx/preview/preview.sh` still tracked |
| `gx/dl` title count / `title:` in gx_dl.mk / title in preview.sh | `git ls-tree --name-only HEAD host/gx/dl/ | grep -c title` + greps | 0 / 0 / 0 | 0 / 0 / 0 | HOLDS |
| local_assets: `Title_eng.prs` / `Title_eng.gvm` present | `git ls-tree -r --name-only HEAD host/bringup/local_assets/ | grep -i title_eng` + WT listing | 0 (0/12) | 0 committed; 0 in working tree | HOLDS — A1 still OPEN/ABSENT |
| local_assets: `title_synth.gvm` + `title_synth.slices.json` present | WT listing `host/bringup/local_assets/` (path-class) | 2 present | 2 present (path-class; 0 committed — local_assets gitignored) | HOLDS — synth pair path-class intact |

## 2. TOTALS
- HOLDS (MATCH) n = 9: gitlink held, waiver, g9_t2_, title_scene_instance, GX_TITLE_, T2/T3 seat markers, gx/dl title trio, Title_eng 0/absent, title_synth pair.
- CHANGED n = 2: HEAD drift (5f11d3a → 8767f66); hg3_trial_test.cpp grew (CHECK 64 → 68).
- STALE n = 3: `g9_log[256]` anchor moved off `:28` (no g9_log[N] literal now); `host/bringup/gx_menu_driver.cpp` absent (RB_CANARY_MAX read no longer resolvable); root `preview.sh` absent (:54 alternation no longer resolvable).
- Grand total rows = 14. MATCH 9 / DEVIATION 5 (2 CHANGED + 3 STALE).

## 3. VERDICT
Title-supply census status HOLDS at `8767f66`: title surface still ABSENT (`g9_t2_`/`title_scene_instance`/`GX_TITLE_` = 0 repo-wide), T2/T3 seat markers absent, local_assets `Title_eng` still 0/absent (A1 OPEN), synth pair path-class intact. Four secondary anchors are STALE/CHANGED and must be re-read by the integrator (not re-derived here): hg3_trial_test.cpp grew (CHECK 64→68, ~68 L→615 L), `g9_log[256]` anchor moved off `:28`, and the R-c seat trio (`host/bringup/gx_menu_driver.cpp`, root `preview.sh`) — which the census read as "3 M" uncommitted — no longer exist at HEAD or in the working tree. No title asset landed; nothing seat-ready; no GO fabricated.

*Claims==stat: docs/p3-titlesupply-tick-1.md (1 file). identity Scott Lowry <Scott@ScottLowry.net>. Discipline: zero builds; committed-blob reads only; local_assets path-class only, bytes never committed; submodule gitlink 8369a016f held; own-path add exactly one file; no -A/amend/push.*
