# P3-BKT6A-REAUDIT-1 — BK/T6a card re-audit at post-engine HEAD

**Write-step HEAD:** `aef5e5e` (re-resolved same-turn at write and at commit — errata-stamp lane active; docs/ shared surface append-only). ZERO-BUILD — no make/ninja/run.sh/preview/binary, no `build/` writes; committed reads `git show HEAD:` / `git grep HEAD` / `git ls-tree HEAD` only; working tree never read as source; 3 dirty trio files (gx_menu_dl.h / gx_menu_driver.cpp / preview.sh — R-c' seat-lane payload) NEVER read/staged/touched; in-flight sibling docs (p3-rc2-retype-1.md, p3-mergeday-precode-1.md, p3-title-debt-census-1.md, p3-oldpol-reaudit-1.md, p3-t4synth-precheck-1.md, p3-intake-pack-1.md) NEVER read/staged/touched; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched; no -A/amend/push/kanban/builds; disc paths never printed; Scott Lowry identity. Claims==stat: docs/p3-bkt6a-reaudit-1.md (1 file).

**Scope:** walk every cite in `docs/p3-bkt6a-arm-1.md` §1 (BK card) and §2 (T6a card) against current HEAD via `git show HEAD:<path>`; per-card verdict CURRENT or NEEDS-STAMP; stamp lines QUEUED only (card untouched — stamping is a successor action).

**Context re-resolution (honest, not assumed):** the card landed `ca78ba8` at write-step HEAD `30bb230`. Across `30bb230..aef5e5e`: `git diff -- host/` = **EMPTY** (15 docs-only commits, 1687 insertions, all docs/). Engine commit `2082ffb` (P3-RD-MULTIBIND-1) is an **ancestor of `30bb230`** — it landed BEFORE the card was authored, and the card cites **zero** engine files (gx_dl.c/.h/gx_dl_metal.m) — no H-B-style anchor SHIFT exists for BK/T6a (that row belongs to the T4-synth precheck). Trigger commits since the card: `0e6de6f` title-queue census (this task's source), `f261291` wave-errata, `43b4e86` fork-hygiene, `5e3e2fe` T4-synth precheck, `4ac2e7f` intake-pack, `aef5e5e` rc2-retype — all docs-only.

## §0. Verification grid — §1 BK card

| # | Cite (card §1) | Expected at HEAD | Live @aef5e5e | Verdict |
|---|---|---|---|---|
| 1 | int k anchors `:1194`/`:1227`/`:1429` (`int k = 8 + seq_tiles[i][4];` count==1 each) | 3 hits, exact lines | 1194 / 1227 / 1429 — exact | OK |
| 2 | Fingerprint (a): `midpoint (TI 0.2763` count==1 (gate a) | 1 | 1 (line 921) | OK |
| 3 | Fingerprint (b): `0.4821` count==1 (gate b) | 1 | 1 (line 924) | OK |
| 4 | Fingerprint (c): E2 msg `aad13b8` grep -oE `0.2625|0.6851` == 2 each | 2 / 2 | 2 / 2 | OK |
| 5 | Fingerprint (d): `owner-verified board tile-pair midpoint` count==1 (gate d) | 1 | 1 (line 921) | OK |
| 6 | `0.4964` count==0 (MUST-NOT-FIRE) | 0 | 0 | OK |
| 7 | RB_CANARY_MAX @`gx_menu_driver.cpp:57` | 8 (R-c unlanded); wake-expect 12 | 8 @:57 | OK (EXPECTED-AT-LANDING) |
| 8 | A88C5A36FCE92E31 @menu_driver | 0 (R-c unlanded); wake-expect ≥1 | 0 | OK (EXPECTED-AT-LANDING) |
| 9 | Preview alternation `:54`-`:55` (`window|dl|menu|logo|logo-genuine|frames-genuine`, no title-*) | first-lander | `case "$SUBJECT" in window|dl|menu|logo|logo-genuine|frames-genuine) ;; *)` @:54 | OK |
| 10 | Trio doc rows `docs/p2-seq9-datum-1.md` :161-163 grep -cE `c5dbc75d|d5ede9bb|0da56e92` | 4 | 4 | OK |
| 11 | Driver CHECK `gx_logo_driver.cpp` (naive / call-site-anchored) | 42 / 41 | 42 / 41 | OK |
| 12 | `GX_LOGO_BRAND` @preview.sh (pre-land) | 0 | 0 | OK |
| 13 | waiver `93f0e5fa` (only-else-STOP) | 93f0e5fa | 93f0e5fa | OK |
| 14 | gitlink `8369a016f…` | 8369a016f | 8369a016f (160000) | OK |
| 15 | hg3 label/truth | 64 / 63 (T3 unlanded); wake-expect 68/67 | 64 / 63 (`#define CHECK(` @:28) | OK (EXPECTED-AT-LANDING) |
| 16 | g9_log cap | 256 @seam:28; wake-expect 512 | 256 @:28 (`g9_log[256]`==1, `g9_log[512]`==0) | OK (EXPECTED-AT-LANDING) |
| 17 | mk :588 needle (E-2 re-typed) | count==1 | 1 (`ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o`) | OK |
| 18 | chs2 gen needle @gen_ladder9_trial.py:61 | count==1 (full line) | 1 (`"chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),`) | OK |
| 19 | S8 16-dash needle @gen_ladder9_trial.py:122 (E-1 re-typed) | count==1 | 1 (`# ---------------- HG3-275 S8: run_load_callback_table (forward walker) -------`) | OK |
| 20 | hg3 seam :44/:182/:185/:186 needles (T3-owns, BK prior-state context) | present, count==1 | :44 `int g9_tail_calls[6];` / :182 `TTitleScene::TTitleScene(...)` / :185 `TAdMultiChgGameModeGC::apply_bgm_col_ctrl(...)` / :186 `TLanguage::set_language(...)` — all 4 present | OK |
| 21 | PRE-TYPED == 1 (td-presheet, the ONE seat verify command) | 1 | 1 (`docs/p3-td-presheet-1.md` grep -c 'PRE-TYPED') | OK |
| 22 | `git log -E '^P3-T3-SEAT-1 '` anchored subject grep | 0 (T3 unlanded) | EMPTY (exit 1) | OK (EXPECTED-AT-LANDING) |
| 23 | menu CHECK( @menu_driver | 8 (R-c unlanded); wake-expect 9 | 8 | OK (EXPECTED-AT-LANDING) |
| 24 | spawn_canary @menu_driver | 9 (R-c unlanded); wake-expect 13/12 calls | 9 | OK (EXPECTED-AT-LANDING) |
| 25 | dirt M count | 3 M sibling-owned | 3 M (gx_menu_dl.h / gx_menu_driver.cpp / preview.sh) | OK |
| 26 | dirt untracked shape | "6 ??" (5 build dirs + scratch/) | **7 ??** (5 build dirs + scratch/ + `docs/p3-mergeday-precode-1.md`, in-flight sibling, untouchable) | **STALE** |
| 27 | driver lines | 1787 (E2 comment-only insert :919, 1780→1787) | 1787 (:919 comment block present) | OK |
| 28 | menu driver lines | 471 | 471 | OK |

**Note (row 20):** card §1f says "hg3 seam `:44`/`:182`/`:185`/`:186` needles (T3-owns, T2-unlanded so count==1 verified live)". At HEAD: :44 = `int g9_tail_calls[6];` (T3's EV-5 anchor, not the T2 needle), :182 = `TTitleScene::TTitleScene(...)` (d) S16 shell, :185 = `TAdMultiChgGameModeGC::apply_bgm_col_ctrl(...)` (c), :186 = `TLanguage::set_language(...)` (d) — all four present and non-empty, needle-not-line governs. T3-owned, not BK-owned; BK card only cites them as prior-state context.

## §2. Verification grid — §2 T6a card

| # | Cite (card §2) | Expected at HEAD | Live @aef5e5e | Verdict |
|---|---|---|---|---|
| 1 | A1 `BRINGUP   := $(REPO)/host/bringup` @gx_dl.mk:9 | count==1 | 1 @:9 | OK |
| 2 | A5 `L6CXXFLAGS :=` @:42 | count==1 | 1 @:42 | OK |
| 3 | A2 `$(OUT)/gen: | $(OUT)` @:52 | count==1 | 1 @:52 | OK |
| 4 | A3 `clang -target $(LINK_TARGET) -o $@ $(LOGOBJS) $(BRINGOBJS) $(FRAMEWORKS)` @:84 | count==1 | 1 @:84 | OK |
| 5 | A4 `clang -target $(LINK_TARGET) -o $@ $(OUT)/gx_logo_driver_av1.o` @:89 | count==1 | 1 @:89 | OK |
| 6 | A6 `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }` @gx_logo_driver.cpp:90 | count==1 | 1 @:90 | OK |
| 7 | P11 trio text `INPUT       := $(REPO)/host/input` / `INPUT_OUT   :=` / `INPUT_OBJS  :=` @bringup.mk:30-32 | verbatim, count==1 | :30/:31/:32 verbatim | OK |
| 8 | P11 sub-make rule @bringup.mk:418 (`@$(MAKE) --no-print-directory -C $(INPUT) -f input.mk $@`) | count==1 | 1 @:418 (rule header :417) | OK |
| 9 | P11 substrates `$(BIN)/gx_menu:` / `$(BIN)/gx_dl:` @gx_dl.mk:104/:136 | count==1 each | 1 @:104 / 1 @:136 | OK |
| 10 | P12 `git grep -n 'pso_input_pump_live' HEAD -- host/gx` | 0 | 0 (exit 1) | OK |
| 11 | P10 drift note: `git log --name-only f82e564..HEAD -- gx_dl.mk gx_logo_driver.cpp` | gx_dl.mk EMPTY; gx_logo_driver.cpp via aad13b8 (E2, comment-only) | gx_dl.mk EMPTY; gx_logo_driver.cpp via aad13b8 only | OK |
| 12 | `GX_LOGO_BRAND` @preview.sh (BK unlanded) | 0 | 0 | OK |
| 13 | `git log -1 --format=%s | grep -c 'P3-BRANDKNOB-LAND-1'` | 0 (BK unlanded) | 0 | OK |
| 14 | driver naive/call-site CHECK | 42 / 41 (BK MUST-NOT move) | 42 / 41 | OK |
| 15 | hg3 label/truth (T3 landed at wake) | 64/63 live; wake-expect 68/67 | 64 / 63 | OK (EXPECTED-AT-LANDING) |
| 16 | g9_log cap (T3's flip) | 256 live; wake-expect 512 | 256 @seam:28 | OK (EXPECTED-AT-LANDING) |
| 17 | waiver `93f0e5fa` | 93f0e5fa | 93f0e5fa | OK |
| 18 | gitlink `8369a016f` | 8369a016f | 8369a016f | OK |
| 19 | trio doc grep | 4 | 4 | OK |
| 20 | dirt M count | 3 M sibling-owned | 3 M | OK |
| 21 | dirt untracked shape | "6 ??" | **7 ??** (same sibling-doc drift as §1 row 26) | **STALE** |
| 22 | `title:` target never created / gx_dl.mk unlinked substrates | 0 / gx_menu/gx_dl substrates present | `title:` == 0 (grep); substrates :104/:136 present | OK |

## §3. VERIFY-NOW expected values vs intake truth at HEAD

| Expected (intake, pre-R-c baseline) | Live @aef5e5e | Match |
|---|---|---|
| hg3 64/63 (label/truth) | 64 / 63 (`CHECK(` == 64; truth 63; `#define CHECK(` @:28) | ✓ |
| g9_log 256 (T3 unlanded) | 256 (`g9_log[256]` == 1 @seam:28; `g9_log[512]` == 0) | ✓ |
| menu CHECK 8 | 8 | ✓ |
| spawn_canary 9 | 9 | ✓ |
| driver 471L | 471 (`gx_menu_driver.cpp` wc -l) | ✓ |
| (bonus) logo driver 1787L | 1787 (`gx_logo_driver.cpp` wc -l) | ✓ |

All five intake-baseline values still match at HEAD. Wake-time post-R-c/post-T3 values (hg3 68/67, g9_log 512, RB_CANARY_MAX 12, menu CHECK 9, spawn 13/12 calls, A88C5A36 ≥1) are EXPECTED-AT-LANDING — triggers (T3 for BK; BK for T6a) unlanded; not stale, not to be fired now.

## §4. Per-card verdict + queued stamps

**§1 BK card (`docs/p3-bkt6a-arm-1.md` §1): NEEDS-STAMP** — one row stale (dirt untracked shape: card's "6 ??" → live 7 ??, sibling doc `docs/p3-mergeday-precode-1.md` appeared; 3 M sibling-owned unchanged). Every §1 cite resolves OK (int k ×3 exact lines; fingerprint (a)-(d) PASS; 0.4964 == 0; RB_CANARY_MAX 8 @:57; A88C5A36 == 0; preview alternation :54-55; trio grep 4; waiver 93f0e5fa; gitlink 8369a016f; GX_LOGO_BRAND == 0; driver 42/41; menu CHECK 8; spawn 9; hg3 64/63; g9_log 256; mk :588 == 1; PRE-TYPED == 1; T3 grep EMPTY). Cites CURRENT. Trigger (T3 landing) unlanded — BK stays PARKED.

**§2 T6a card (`docs/p3-bkt6a-arm-1.md` §2): NEEDS-STAMP** — same one row stale (dirt untracked shape, 6 ?? → 7 ??). Every §2 cite resolves OK (A1-A6 needles count==1 at exact lines; P11 trio text :30-32/:418 verbatim; P12 pump == 0; P10 drift note gx_logo_driver.cpp via aad13b8 / gx_dl.mk EMPTY; substrates :104/:136). Cites CURRENT. Trigger (BK landing) unlanded — T6a stays PARKED.

**Stamps QUEUED (append-only, for the successor lane — NOT applied by this lane; never edit the card):**

Append to `docs/p3-bkt6a-arm-1.md` (both sections, one block at the bottom, append-only):

```
- ERRATA-REAUDIT-1 (aef5e5e): dirt shape — "6 ?? (5 build dirs + scratch/)" STALE → live 7 ?? (5 build dirs + scratch/ + docs/p3-mergeday-precode-1.md, in-flight sibling, untouchable); 3 M sibling-owned (gx_menu_dl.h/gx_menu_driver.cpp/preview.sh) unchanged. §1 cites re-verified OK at aef5e5e (int k :1194/:1227/:1429 ×3; fingerprint (a)-(d) PASS; 0.4964 == 0; RB_CANARY_MAX 8 @:57; A88C5A36 == 0; preview alternation :54-55; trio grep 4; waiver 93f0e5fa; gitlink 8369a016f; GX_LOGO_BRAND == 0; driver 42/41; menu CHECK 8; spawn 9; hg3 64/63; g9_log 256; mk :588 == 1; PRE-TYPED == 1; T3 grep EMPTY). §2 cites re-verified OK (A1-A6 count==1 @:9/:52/:84/:89/:42/:90; P11 trio text :30-32/:418 verbatim; P12 pump == 0; P10 drift note gx_logo_driver.cpp via aad13b8 / gx_dl.mk EMPTY; substrates :104/:136). Both cards: triggers UNLANDED — BK PARKED until T3 lands; T6a PARKED until BK lands. Neither is stop-grade.
```

**Do NOT:** fire the queued stamp from this lane; edit the card; dispatch BK/T6a; stage/touch the trio; touch in-flight sibling docs. Stamping is a successor action after T3 lands (re-arm, re-grep at typing HEAD, needle-not-line).

*Claims==stat: docs/p3-bkt6a-reaudit-1.md (1 file). No -A/amend/push/kanban/builds; Scott Lowry identity; trio never read/staged/touched; sibling docs read-only; submodule gitlink 8369a016f held; no disc paths.*
