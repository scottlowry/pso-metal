# P3-VERIFY-TICK-3 — easy-tier mechanical verify tick (anchored grep battery, VERIFY-NOW rows only)

**Write-step HEAD:** `40584e1` (re-resolved same-turn at write; commit-step re-resolved same-turn). ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; every VERIFY-NOW command re-run against `git show HEAD:<path>` / `git grep HEAD` / `git log` / `git ls-tree` / `git status` (committed content + repo state only). The six host/bringup T3-payload files (gen_ladder9_trial.py, hg3_trial_seam.cpp, hg3_trial_test.cpp, ladder7_run_prelude.h, ladder9_trial_prelude.h, ladder7_seam.cpp) were NEVER read/staged/touched as working tree — their committed content read via `git show HEAD:` only. Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` held (ls-tree same-turn); no -A/amend/push/kanban; disc paths never printed; Scott Lowry identity.

**Source:** VERIFY-NOW rows extracted from `git show HEAD:docs/p3-wake-cards-45-1.md` verify blocks §1a (R-c), §2a (T2), §3a (T3), §4a (BK). Each such row re-run at current committed HEAD; OBSERVED vs EXPECTED recorded; verdict HOLDS (match) or STALE (drift) per row. Broken row = datum, not fixed.

**Mid-tick drift (root cause of all STALE rows):** `P3-T3-SEAT-1` LANDED at `eb8affe` mid-tick — committed the T3 seat payload (was dirty host/bringup payload). hg3_trial_test.cpp 64/63 → **68/67**; g9_log 256 → **512** (seam :28 `const char *g9_log[512]`). The wake card was pre-inked for the T3-*unlanded* state, so §1a/§2a T3-unlanded rows drifted STALE; §3a/§4a T3-*landed* rows now match live (expected progression, not corruption).

## VERIFY-NOW battery — OBSERVED vs EXPECTED per row

### §1a — R-c verify block (pre-inked for T3 *unlanded*)

| # | command (abbrev) | EXPECTED | OBSERVED | verdict |
|---|---|---|---|---|
| 1a-1 | `gx_logo_driver.cpp \| grep -c 'midpoint (TI 0.2763'` | 1 | 1 | HOLDS |
| 1a-2 | `gx_logo_driver.cpp \| grep -c '0.4821'` | 1 | 1 | HOLDS |
| 1a-3 | `git log -1 --format=%B aad13b8 \| grep -oE '0\.2625\|0\.6851' \| sort \| uniq -c` | 2 / 2 | 2 / 2 | HOLDS |
| 1a-4 | `gx_logo_driver.cpp \| grep -c 'owner-verified board tile-pair midpoint'` | 1 | 1 | HOLDS |
| 1a-5 | `gx_logo_driver.cpp \| grep -c '0.4964'` | 0 | 0 | HOLDS |
| 1a-6 | `docs/p3-rc-prep-1.md \| grep -c 'A88C5A36FCE92E31'` | ≥1 | 1 | HOLDS |
| 1a-7 | `gx_logo_driver.cpp \| grep -c 'CHECK('` (naive) | 42 | 42 | HOLDS |
| 1a-8 | `gx_logo_driver.cpp \| grep -cE '^\s*CHECK\('` (call-site) | 41 | 41 | HOLDS |
| 1a-9 | `hg3_trial_test.cpp \| grep -c 'CHECK('` (label) | 64 | **68** | **STALE** |
| 1a-10 | `hg3_trial_test.cpp \| grep 'CHECK(' \| grep -vc '^[[:space:]]*#'` (truth) | 63 | **67** | **STALE** |
| 1a-11 | `docs/p2-seq9-datum-1.md \| sed -n '161,163p'` (trio byte-exact) | c5dbc75d/d5ede9bb/0da56e92 byte-exact | same trio (1 each) byte-exact | HOLDS |
| 1a-12 | `waiver-header.sha256 \| cut -c1-8` | 93f0e5fa | 93f0e5fa | HOLDS |
| 1a-13 | `git ls-tree HEAD external/pso-decomp` | 8369a016f… | 8369a016f5f2ca900945c77e2c43a31989e13975 | HOLDS |
| 1a-14 | `git status --porcelain \| grep -c '^ M'` | 0 | 0 | HOLDS |
| 1a-15 | `git status --porcelain \| grep '^??'` (shape) | 5 build/ + scratch/ (+sibling docs) | 6 (5 build/ + scratch/) | HOLDS (shape; NOTE untracked 8→6, card's own S9 ghost-dirt note) |

### §2a — T2 verify block (pre-inked for T3 *unlanded*)

| # | command (abbrev) | EXPECTED | OBSERVED | verdict |
|---|---|---|---|---|
| 2a-1 | `hg3_trial_seam.cpp \| grep -c 'g9_log\[256\]'` | 1 | **0** | **STALE** |
| 2a-2 | `hg3_trial_test.cpp \| grep -c 'CHECK('` (label) | 64 | **68** | **STALE** |
| 2a-3 | `hg3_trial_test.cpp \| grep 'CHECK(' \| grep -vc '^[[:space:]]*#'` (truth) | 63 | **67** | **STALE** |
| 2a-4 | `waiver-header.sha256 \| cut -c1-8` | 93f0e5fa | 93f0e5fa | HOLDS |
| 2a-5 | `git ls-tree HEAD external/pso-decomp` | 8369a016f… | 8369a016f5f2ca900945c77e2c43a31989e13975 | HOLDS |
| 2a-6 | `docs/p3-td-presheet-1.md \| grep -c 'PRE-TYPED'` | 1 | 1 | HOLDS |
| 2a-7 | `hg3_trial_test.cpp \| grep -cF '    timeset.restart_main_phase();'` | 1 | 1 | HOLDS |

### §3a — T3 verify block (pre-inked for T3 *landed*)

| # | command (abbrev) | EXPECTED | OBSERVED | verdict |
|---|---|---|---|---|
| 3a-1 | `gx_logo_driver.cpp \| grep -c 'midpoint (TI 0.2763'` | 1 | 1 | HOLDS |
| 3a-2 | `gx_logo_driver.cpp \| grep -c '0.4821'` | 1 | 1 | HOLDS |
| 3a-3 | `gx_logo_driver.cpp \| grep -c 'owner-verified board tile-pair midpoint'` | 1 | 1 | HOLDS |
| 3a-4 | `gx_logo_driver.cpp \| grep -c '0.4964'` | 0 | 0 | HOLDS |
| 3a-5 | `gx_logo_driver.cpp \| grep -c 'CHECK('` | 42 | 42 | HOLDS |
| 3a-6 | `gx_logo_driver.cpp \| grep -cF 'int k = 8 + seq_tiles[i][4];'` | 3 | 3 | HOLDS |
| 3a-7 | `preview.sh \| grep -c 'GX_LOGO_BRAND'` | 0 | 0 | HOLDS |
| 3a-8 | `preview.sh \| sed -n '54,55p'` | alternation window\|dl\|menu\|logo\|logo-genuine\|frames-genuine (no title-*) | PASS (needle-quote) | HOLDS |
| 3a-9 | `docs/p2-seq9-datum-1.md \| grep -cE 'c5dbc75d\|d5ede9bb\|0da56e92'` | 4 | 4 | HOLDS |
| 3a-10 | `waiver-header.sha256 \| cut -c1-8` | 93f0e5fa | 93f0e5fa | HOLDS |
| 3a-11 | `git ls-tree HEAD external/pso-decomp` | 8369a016f… | 8369a016f5f2ca900945c77e2c43a31989e13975 | HOLDS |
| 3a-12 | `git status --porcelain \| grep -c '^ M'` | 0 | 0 | HOLDS |

### §4a — BK verify block

| # | command (abbrev) | EXPECTED | OBSERVED | verdict |
|---|---|---|---|---|
| 4a-1 | `gx_logo_driver.cpp \| grep -c 'CHECK('` | 42 | 42 | HOLDS |
| 4a-2 | `gx_logo_driver.cpp \| grep -cE '^\s*CHECK\('` | 41 | 41 | HOLDS |
| 4a-3 | `git grep -c 'pso_input_pump_live' HEAD -- host/gx` | 0 | 0 | HOLDS |
| 4a-4 | `git log --name-only f82e564..HEAD -- …/gx_dl.mk …/gx_logo_driver.cpp` | no v7–v10 batch edit (DRIFT: live names gx_logo_driver.cpp via aad13b8 comment-only) | live names gx_logo_driver.cpp via aad13b8 (comment-only); no v7–v10 batch edit | HOLDS (with note) |
| 4a-5 | `bringup.mk \| grep -cF 'INPUT       := $(REPO)/host/input'` | 1 | 1 | HOLDS |
| 4a-6 | `git status --porcelain \| grep -c '^ M'` | 0 | 0 | HOLDS |
| 4a-7 | `waiver-header.sha256 \| cut -c1-8` | 93f0e5fa | 93f0e5fa | HOLDS |
| 4a-8 | `git ls-tree HEAD external/pso-decomp` | 8369a016f… | 8369a016f5f2ca900945c77e2c43a31989e13975 | HOLDS |
| 4a-9 | `gx_dl.mk \| grep -cF 'BRINGUP   := $(REPO)/host/bringup'` | 1 | 1 | HOLDS |
| 4a-10 | `gx_dl.mk \| grep -cF '$(OUT)/gen: | $(OUT)'` | 1 | 1 | HOLDS |
| 4a-11 | `gx_dl.mk \| grep -cF 'clang -target $(LINK_TARGET) -o $@ $(LOGOBJS) $(BRINGOBJS) $(FRAMEWORKS)'` | 1 | 1 | HOLDS |
| 4a-12 | `gx_dl.mk \| grep -cF 'clang -target $(LINK_TARGET) -o $@ $(OUT)/gx_logo_driver_av1.o'` | 1 | 1 | HOLDS |
| 4a-13 | `gx_dl.mk \| grep -cF 'L6CXXFLAGS :='` | 1 | 1 | HOLDS |
| 4a-14 | `gx_logo_driver.cpp \| grep -cF 'void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }'` | 1 | 1 | HOLDS |

## STALE / DEVIATION rows (5)

| row | section | EXPECTED | OBSERVED | cause |
|---|---|---|---|---|
| 1a-9 | §1a | 64 label | 68 | P3-T3-SEAT-1 @ eb8affe landed hg3 payload (64→68) |
| 1a-10 | §1a | 63 truth | 67 | same T3 +4 CHECKs (63→67) |
| 2a-1 | §2a | 1 (g9_log[256]) | 0 | T3 flipped g9_log 256→512 at seam :28 |
| 2a-2 | §2a | 64 label | 68 | same T3 payload |
| 2a-3 | §2a | 63 truth | 67 | same T3 payload |

All 5 STALE trace to one event: `P3-T3-SEAT-1` (`eb8affe`) committed the T3 seat payload mid-tick. The wake card was pre-inked for the T3-*unlanded* meter (64/63, g9_log 256); T3 has since landed, so those pre-T3 expectations drifted. §3a/§4a (T3-*landed* expectations: 68/67) now match live — this is expected chain progression, not corruption. No row silently passed; no fix applied.

## Verdict

| | |
|---|---|
| **verdict** | **HOLDS (43/48) — 5 STALE (T3-payload mid-tick landing, expected progression)** |
| deliverable | `docs/p3-verify-tick-3.md` |
| write-step HEAD | `40584e1` |
| STALE rows | 1a-9, 1a-10, 2a-1, 2a-2, 2a-3 (all = T3 payload @ eb8affe) |
| HOLDS rows | 43 (all §3a, all §4a, and §1a/§2a non-hg3 rows) |

*Claims==stat: docs/p3-verify-tick-3.md (1 file)*
