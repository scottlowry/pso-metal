# P3-POSTLAND-ANCHOR-1 — expected post-landing anchor table for the imminent RC-RESEAT-1 commit

**Status: pre-landing, docs-only, ZERO-BUILD.** Built BEFORE the P3-RC-RESEAT-1 landing, so queued seats re-anchor from a table instead of dying on stale anchors. The mirror at `$TMPDIR/postland-mirror` (NOT in the repo) = current HEAD tree files for `host/gx/dl/` + `host/gx/preview/` + the `host/bringup/` relevant paths, with the 3 dirty trio files overlaid AS THEY STAND (`host/gx/dl/gx_menu_dl.h` / `host/gx/dl/gx_menu_driver.cpp` / `host/gx/preview/preview.sh`) — the trio content IS the landing payload; never staged/edited/reverted; their `M` state is untouched. Zero builds — no make/ninja/run.sh/preview/binary, no `build/` writes. Submodule gitlink `8369a016f…` untouched; in-flight sibling docs (p3-t2-wakeprep-1.md, p3-runbook-precheck-1.md, p3-title-naming-evidence-1.md, p3-dispatch-pack-2.md, p3-t5dblrun-reaudit-1.md, p3-wave5-audit-1.md) absent/untouched. Disc paths never printed; local_assets path-class only. Scott Lowry identity (Scott Lowry <Scott@ScottLowry.net>). No -A/amend/push/kanban/builds. **No stamps fired; nothing dispatched; this doc is the re-anchor reference for landing-day stamps.**

*Claims==stat: docs/p3-postland-anchor-1.md (1 file)*

---

## 0. Mirror provenance

- Source: `git show HEAD:<path>` (read-only, committed tree) for `host/gx/dl/**` (11 files), `host/gx/preview/**` (Makefile, .gitignore, preview.sh), `host/bringup/` relevant paths (`gen_ladder9_trial.py`, `hg3_trial_seam.cpp`, `hg3_trial_test.cpp`, `bringup.mk`, `include/ladder9_trial_prelude.h`, `include/ladder7_run_prelude.h`).
- Overlaid (byte-identical, read-only plain-file copies of the WORKING-TREE trio — the landing payload): `gx_menu_dl.h` (281→430 L, +149), `gx_menu_driver.cpp` (471→615 L, +144), `preview.sh` (333→342 L, +9 @:191-band).
- Mirror = HEAD tree + trio payload = the expected post-landing tree. Every needle re-grep'd in the mirror with `grep -n`; count==1 governs (or >=1 where the card expects a count).
- Landing delta classes: driver +138 lines through the main body (main `:398→:536`), +142 from the canary block onward (`spawn_canary(12)` `:557`, boot/supply `:559`), +144 through the green path (`return 0` `:470→:614`); preview.sh +9 at :194 (lines after the R-c supply block shift +9); gx_menu_dl.h +149 at :49-51 (defines) and :286-430 (lists).

## 1. Trio-file landing facts (post-landing, mirror-verified)

| Fact | Pre-landing (HEAD) | Post-landing (mirror) | Note |
|---|---|---|---|
| `gx_menu_dl.h` lines | 281 | **430** | +149 |
| `gx_menu_driver.cpp` lines | 471 | **615** | +144 |
| `preview.sh` lines | 333 | **342** | +9 |
| `RB_CANARY_MAX` @`:57` | `8` | **`12`** | position UNCHANGED (:57), content flip — R-c landed; bkt6a §1a `sed -n '57p'` expects 12 ✓ |
| driver naive `CHECK(` count | 8 | **9** | +1 (R-c rgba page-fnv CHECK) |
| driver call-site `^\s*CHECK(` count | 7 | **8** | +1 |
| driver `spawn_canary` count | 9 (1 sig + 8 calls, ids 1–8) | **13 (1 sig + 12 calls, ids 1–12)** | +4 calls |
| menu CHECK file-grep (naive) | 8 | **9** | roster 1..12 |
| `A88C5A36FCE92E31` occurrences | 0 | **2** | `:77` define + `:590` CHECK (bkt6a §1a `>=1` ✓) |
| gx_menu_dl.h `#endif /* GX_MENU_DL_H */` | `:281` | **`:430`** | +149 (EV-7 tail anchor MOVED — T4 must NOT extend this file; new header/binary only) |
| gx_menu_dl.h `GX_MENU_LISTC_WORDS`/`GX_MENU_LISTD_WORDS` | absent | **`:51`/`:52`** | new (392u / 104u) |
| gx_menu_dl.h `gx_rc_list_c`/`gx_rc_list_d` | absent | **`:299`/`:401`** | new (R-c arrays) |
| gx_menu_driver.cpp main entry | `:398` (`:398-401`) | **`:536` (`:536-538`)** | SHIFT +138 |
| gx_menu_driver.cpp canary insert point (post-block, pre-boot) | after `:415` | **after `:557`** (`spawn_canary(12)`) | SHIFT +142 |
| gx_menu_driver.cpp boot/supply (`pso_bringup_install` in main) | `:417` | **`:559`** | SHIFT +142 |
| gx_menu_driver.cpp memcmps (R-a) | `:435`/`:437` | **`:577`/`:579`** | SHIFT +142 |
| gx_menu_driver.cpp memcmps (R-b) | `:444` | **`:586`** | SHIFT +142 |
| gx_menu_driver.cpp page-fnv CHECK (ci4) | `:446-447` | **`:588-589`** | SHIFT +142 |
| gx_menu_driver.cpp page-fnv CHECK (rgba, NEW) | absent | **`:590-591`** | NEW R-c |
| gx_menu_driver.cpp ±0 readback CHECK | `:454` | **`:598`** | SHIFT +144 |
| gx_menu_driver.cpp stats CHECK | `:461-464` | **`:605-608`** | SHIFT +144 |
| gx_menu_driver.cpp final `return 0` | `:470` | **`:614`** | SHIFT +144 |
| preview.sh `export GX_MENU_FON` | `:193` | **`:193`** | UNCHANGED (R-c supply block lands at `:194-202`) |
| preview.sh `PREF_OK=0` (menu subject) | `:194` | **`:203`** | SHIFT +9 |
| preview.sh usage comment `:6` / case `:54` / usage echo `:55` / OUTDIR zone `:59-60` | unchanged | **`:6`/`:54`/`:55`/`:59-60`** | UNCHANGED (all before the R-c hunk) |

## 2. Needle re-grep table (mirror-verified, count==1 unless noted)

### 2a. docs/p3-t3-arm-1.md — 15-needle block (host/bringup/ + mk; ALL UNAFFECTED — files untouched)

| # | Needle | File | Pre-cite | Mirror line | Status |
|---|---|---|---|---|---|
| 1 | `"chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),` | gen_ladder9_trial.py | :61 | **:61** | UNAFFECTED |
| 2 | `# ---------------- HG3-275 S8: run_load_callback_table (forward walker) -------` (E-1 16-dash) | gen_ladder9_trial.py | :122 | **:122** | UNAFFECTED |
| 3 | `struct TTitleScene : TObject {` | ladder9_trial_prelude.h | :99 | **:99** | UNAFFECTED |
| 4 | `TTitleScene(TObject *parent);` | ladder9_trial_prelude.h | :100 | **:100** | UNAFFECTED |
| 5 | `extern int g9_title_ctor, g9_title_parent_is_tl_01, g9_timeset_ctor, g9_timeset_parent_is_tl_01;` | ladder9_trial_prelude.h | :167 | **:167** | UNAFFECTED |
| 6 | `u32 m_flags; TObject *m_prev, *m_down, *m_next;` | ladder7_run_prelude.h | :196 | **:196** | UNAFFECTED |
| 7 | `               *tl_clipout, *tl_fade, *tl_fadeafter;` | ladder7_run_prelude.h | :266 | **:266** | UNAFFECTED |
| 8 | `int g9_tail_calls[6];` | hg3_trial_seam.cpp | :44 | **:44** | UNAFFECTED |
| 9 | `TTitleScene::TTitleScene(TObject *parent) { g9_title_ctor++;` | hg3_trial_seam.cpp | :182 | **:182** | UNAFFECTED |
| 10 | `void TAdMultiChgGameModeGC::apply_bgm_col_ctrl(const char *name) { (void)name; g9_bgm_calls++; g9_note("x:bgm"); }` | hg3_trial_seam.cpp | :185 | **:185** | UNAFFECTED |
| 11 | `s32 TLanguage::set_language(s8 lang) { g9_tail_calls[0]++;` | hg3_trial_seam.cpp | :186 | **:186** | UNAFFECTED |
| 12 | `CHECK(title1 == 1` | hg3_trial_test.cpp | :220 | **:220** | UNAFFECTED |
| 13 | `g9_title_ctor == ti_e + 1` | hg3_trial_test.cpp | :416 | **:416** | UNAFFECTED |
| 14 | `g9_title_ctor == ti_f && game_mode_scene_instance == &timeset` | hg3_trial_test.cpp | :437 | **:437** | UNAFFECTED |
| 15 | `$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o` | bringup.mk | :588 | **:588** | UNAFFECTED |

T-d verify cite `timeset.restart_main_phase();` @`:443` also count==1 UNAFFECTED.

### 2b. docs/p3-bkt6a-arm-1.md — BK int-k + T6a A1–A6 + P11 trio (ALL UNAFFECTED — untouched files)

| # | Needle | File | Pre-cite | Mirror line | Status |
|---|---|---|---|---|---|
| 1 | `int k = 8 + seq_tiles[i][4];` (H2) | gx_logo_driver.cpp | :1194 | **:1194** | UNAFFECTED |
| 2 | `int k = 8 + seq_tiles[i][4];` (H3) | gx_logo_driver.cpp | :1227 | **:1227** | UNAFFECTED |
| 3 | `int k = 8 + seq_tiles[i][4];` (S2-internal, never-edit) | gx_logo_driver.cpp | :1429 | **:1429** | UNAFFECTED |
| 4 | `BRINGUP   := $(REPO)/host/bringup` (A1) | gx_dl.mk | :9 | **:9** | UNAFFECTED |
| 5 | `$(OUT)/gen: | $(OUT)` (A2) | gx_dl.mk | :52 | **:52** | UNAFFECTED |
| 6 | `clang -target $(LINK_TARGET) -o $@ $(LOGOBJS) $(BRINGOBJS) $(FRAMEWORKS)` (A3) | gx_dl.mk | :84 | **:84** | UNAFFECTED |
| 7 | `clang -target $(LINK_TARGET) -o $@ $(OUT)/gx_logo_driver_av1.o` (A4) | gx_dl.mk | :89 | **:89** | UNAFFECTED |
| 8 | `L6CXXFLAGS :=` (A5) | gx_dl.mk | :42 | **:42** | UNAFFECTED |
| 9 | `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }` (A6) | gx_logo_driver.cpp | :90 | **:90** | UNAFFECTED |
| 10 | `INPUT       := $(REPO)/host/input` (P11) | bringup.mk | :30 | **:30** | UNAFFECTED |
| 11 | `INPUT_OUT   := $(BUILD_DIR)/input` (P11) | bringup.mk | :31 | **:31** | UNAFFECTED |
| 12 | `INPUT_OBJS  := $(INPUT_OUT)/input_state.o $(INPUT_OUT)/gen/input_pump_glue.o` (P11) | bringup.mk | :32 | **:32** | UNAFFECTED |
| 13 | `@$(MAKE) --no-print-directory -C $(INPUT) -f input.mk $@` (P11 sub-make rule) | bringup.mk | :418 | **:418** | UNAFFECTED |

BK §1a rows: `sed -n '57p'` on gx_menu_driver.cpp → `:57` reads `#define RB_CANARY_MAX 12` ✓ (post-R-c expected value, content flip 8→12); `grep -c 'A88C5A36FCE92E31'` → **2** (≥1 ✓); `grep -c 'CHECK('` on gx_logo_driver.cpp → **42 naive / 41 call-site UNMOVED** (stop-7 witness-stack ✓); `grep -c 'GX_LOGO_BRAND'` preview.sh → **0** (BK-UNLANDED marker ✓); `sed -n '54,55p'` first-lander alternation → **:54/:55** intact ✓; `docs/p2-seq9-datum-1.md` trio rows `:161-163` (c5dbc75d/18011B · d5ede9bb/29799B · 0da56e92/12082B) — docs file untouched by landing, grep 4, UNAFFECTED (read via `git show HEAD:` for the record).

### 2c. docs/p3-t4-arm-1.md + docs/p3-t4synth-arm-1.md — preview.sh dispatch / whitelist / alternation + gx_dl.mk link-row (UNAFFECTED, all pre-band)

| # | Needle | File | Pre-cite | Mirror line | Status |
|---|---|---|---|---|---|
| 1 | `grep -c 'GX_LOGO_BRAND'` (BK-UNLANDED marker) | preview.sh | 0 | **0** | UNAFFECTED |
| 2 | `case "$SUBJECT" in window|dl|menu|logo|logo-genuine|frames-genuine) ;; *)` (H-D needle, count==1) | preview.sh | :54 | **:54** | UNAFFECTED |
| 3 | `# usage: preview.sh <window|dl|menu|logo|logo-genuine|frames-genuine> [iterations=3]` (count==1) | preview.sh | :6 | **:6** | UNAFFECTED |
| 4 | `usage: preview.sh <window|dl|menu|logo|logo-genuine|frames-genuine> [iterations=3]` (count==2) | preview.sh | :6 + :55 | **:6 + :55** | UNAFFECTED |
| 5 | `grep -c title` (T4-absent marker) | preview.sh | 0 | **0** | UNAFFECTED |
| 6 | `grep -c 'title:'` (T4-absent marker) | gx_dl.mk | 0 | **0** | UNAFFECTED |
| 7 | `grep -c 'title'` / ls-tree title | (tree-level) | 0 | **0** | UNAFFECTED |
| 8 | `menu: $(BIN)/gx_menu` (H-C needle, count==1) | gx_dl.mk | :33 | **:33** | UNAFFECTED |
| 9 | `$(BIN)/gx_menu: $(OUT)/gx_menu_driver.o` (H-C link row, count==1) | gx_dl.mk | :104 | **:104** | UNAFFECTED |
| 10 | preview.sh `:59-60` OUTDIR zone (EV-6) | preview.sh | :59-60 | **:59-60** | UNAFFECTED |

T4-synth §3 EV-7 note: `gx_menu_dl.h` tail-anchor moved `:281→:430` (SHIFT) — T4 must NOT extend `gx_menu_dl.h` (new header `gx_title_dl.h` + new binary only); the shift is inert for the new-header path. EV-6 preview.sh collision law: R-c's +9 hunk @:194-202 lands AFTER the dispatch/whitelist zone (`:54-55`) — no overlap; T4 must re-grep `:54` and the usage needle at seat HEAD regardless (needle-not-line).

T4-arm §2 stale-value rows to re-pin at landing-day stamp: `driver 42` (logo, UNMOVED ✓) · `RB_CANARY_MAX 7` → **12 @:57** (content flip) · `menu CHECK file-grep == 8` → **9** · `spawn_canary == 9` → **13** · `A88C5A36 == 0` → **>=1 (2)** · menu legs `13/13` → **19/19-era (R-c' re-anchor — sheet-dispute @ 0d27f31; do NOT claim 19/19 as green)** · dirt `0 M` → **3 M trio** (the payload being landed).

### 2d. docs/p3-oldpol-switch-1.md — stamped cites (trio-file region: SHIFT; logo/clut.h: UNAFFECTED)

| # | Needle | File | Pre-cite (HEAD) | Mirror line | Status |
|---|---|---|---|---|---|
| 1 | main entry old-side `int main(void) { / const char *can = getenv("GX_MENU_CANARY"); / if (can) return canary_main(atoi(can));` | gx_menu_driver.cpp | :398-401 | **:536-538** | SHIFT +138 |
| 2 | env-read insert point — AFTER canary block (`spawn_canary` calls) | gx_menu_driver.cpp | after :415 | **after :557** (`spawn_canary(12, 2, "CA-R4 REJECTED")`) | SHIFT +142 |
| 3 | env-read insert point — BEFORE boot/supply block | gx_menu_driver.cpp | :417 (`pso_bringup_install`) | **:559** (`pso_bringup_install`) | SHIFT +142 |
| 4 | memcmps region (R-a built_a/built_b) | gx_menu_driver.cpp | :435-437 (region :426-447) | **:577-579** (region :576-591) | SHIFT +142 |
| 5 | memcmps region (R-b built_bs) | gx_menu_driver.cpp | :444-445 | **:586-587** | SHIFT +142 |
| 6 | page-fnv CHECK (ci4) | gx_menu_driver.cpp | :446-447 | **:588-589** | SHIFT +142 |
| 7 | page-fnv CHECK (rgba, NEW R-c) | gx_menu_driver.cpp | absent | **:590-591** | NEW |
| 8 | ±0 readback CHECK | gx_menu_driver.cpp | :454 | **:598** | SHIFT +144 |
| 9 | stats CHECK | gx_menu_driver.cpp | :461-464 | **:605-608** | SHIFT +144 |
| 10 | dump-hook guard `if (failures == 0 && getenv("GX_DL_DEBUG"))` | gx_logo_driver.cpp | :1780 | **:1780** | UNAFFECTED |
| 11 | clut.h fmt==2 branch (old-side :135-140) + `gxh_tlut_rgba8` anchor `:112-113` | gx_logo_clut.h | :112-140 | **:112-140** | UNAFFECTED |
| 12 | canary direct oldpol calls | gx_logo_clut.h | :272-273 | **:272-273** | UNAFFECTED |
| 13 | logo env-read cite (first render-path `.fmt` use) | gx_logo_driver.cpp | :806/:813 | **:813** (count==3: :813/:828/:934) | UNAFFECTED |
| 14 | logo dump-hook final return `:1786` | gx_logo_driver.cpp | :1786 | **:1786** | UNAFFECTED |

oldpol-switch §2.5 R-c-zone note: the switch's menu env-read site (:416-420 pre-R-c) is ADJACENT to R-c's spawn zone (:415 pre-R-c) — post-landing adjacency is :557/:559 (post-canary, pre-boot). Land the switch AFTER R-c (row 3 < row 4), re-grep at seat HEAD, never line-number cites. **The switch must NOT be re-typed against the old :415/:417 anchors** — use this table.

## 3. Per-sheet verdict rows (landing-day stamps cite THIS table)

| Sheet | Verdict at post-landing mirror | Notes |
|---|---|---|
| docs/p3-t3-arm-1.md | **READY-AT-LANDING** (15 needles count==1, all UNAFFECTED) | driver CHECK 42 (logo) UNMOVED; menu RB_CANARY_MAX 12 @:57; dirt 3 M → 0 M at landing (trio committed) |
| docs/p3-bkt6a-arm-1.md | **READY-AT-LANDING** (BK int-k + A1–A6 + P11 all UNAFFECTED; §1a driver row :57 reads 12 ✓; A88C5A36 ≥1 ✓; 42/41 UNMOVED ✓; GX_LOGO_BRAND 0 ✓) | §1a `:54-55` alternation intact; trio doc rows :161-163 UNAFFECTED |
| docs/p3-t4-arm-1.md | **READY-AT-LANDING (stale rows re-pin)** | Row 2 RB_CANARY_MAX @:57 → 12 (content); dirt 0-M claim STALE → 3 M payload (this commit); Row 3 pointer-gate row unchanged; T2/T3 PARKED rows unchanged |
| docs/p3-t4synth-arm-1.md | **READY-AT-LANDING (needle-not-line governs)** | preview.sh `:54`/`:6`/`:55`/`:59-60` intact; `menu: $(BIN)/gx_menu` :33 + link row :104 intact; EV-7 tail-anchor moved :281→:430 (inert — new header path); `title`/`title:` == 0 markers intact |
| docs/p3-oldpol-switch-1.md | **RE-ANCHOR REQUIRED** (trio-file cites all moved) | §2.3 env-read site → :536-538 main / :557-559 insert window / :577-591 memcmps / :588-591 fnv / :598 ±0 / :605-608 stats / :614 return; clut.h + logo driver cites UNAFFECTED; never re-type against old :415/:417/:454/:461-464 anchors |

## 4. Discipline record

- Zero builds — no make/ninja/run.sh/preview/binary, no `build/` writes.
- Trio files read-only plain-file reads (the landing payload, never staged/edited/reverted); their `M` state survives untouched. `git status --porcelain` still shows 3 M at commit step.
- Mirror is in scratch (`$TMPDIR/postland-mirror`), NOT in the repo; nothing from the mirror is ever staged.
- No in-flight sibling docs touched (none present at this HEAD); no -A/amend/push/kanban; submodule gitlink `8369a016f…` untouched (ls-tree not re-read by this lane; landing-day receipts must re-verify).
- No stamps fired, no dispatches; this doc is the re-anchor reference only. Landing-day stamps should cite this table + re-grep at the landing HEAD.
- No kanban. Disc paths never printed. Identity Scott Lowry <Scott@ScottLowry.net>.

*Claims==stat: docs/p3-postland-anchor-1.md (1 file)*
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-postland-anchor-1.md:88 needle "first-lander alternation →" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
