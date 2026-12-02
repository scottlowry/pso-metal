# P3-T3-SLICEPREDIFF-1 — T3 slice/keep()/needle pre-diff vs era pin 8369a016f (ZERO-BUILD)

**Write-step HEAD:** `2c6f58e` (re-resolved same-turn at write). Commit-step HEAD re-resolved same-turn at commit; drift = docs-only sibling commits. Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn (`160000 commit 8369a016f… external/pso-decomp`); checkout untouched (`git submodule status` = detached `8369a016f… (heads/master-7-g8369a016f)`); era reads object-level only (`git -C external/pso-decomp show 8369a016f:<path>` / `grep -cF` on the shown text) — never as source; host reads `git show HEAD:<path>` only. Working tree never read as source; 3 dirty trio files (`host/gx/dl/gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh`) NEVER read/staged/touched; staged sibling `docs/p3-intake-pack-1.md` NEVER staged/touched (left in index as found); in-flight sibling docs untouched. ZERO-BUILD — no make/ninja/run.sh/preview/binary; python stdlib + git only. Own-path: this doc only — explicit pathspec add + commit, never -A, never amend, never push, no kanban. Disc paths never printed; local_assets path-class names only. Scott Lowry identity (Scott Lowry <Scott@ScottLowry.net>). AI-assisted, human reviewer/submitter Scott Lowry.

**Task:** Pre-resolve T3's wake-time discovery load — T2's wake-verify + T3's seat must NOT discover dead ctor-body needles at seat time. For EVERY T3 slice/keep() line and needle the arm card (`docs/p3-t3-arm-1.md`, c84a08b) carries, diff against the ACTUAL pin-`8369a016f` body (`TTitleScene.cpp`, the TTitleLogo unit per the splits.txt lookup at pin — `pso/ui/TitleTextures.cpp`, owner of the `TTitleLogo` family — plus each owner file the slices cite). Row = needle/line · card state · pin-`8369a016f` state · verdict **SURVIVES** / **RETYPE-VERBATIM** (exact new text) / **STOP-D-BRANCH-FIRES** (T3's documented pin-flag path — NOT taken; the presheet E7 errata already ruled EV-3 = RETYPE-to-successor).

**Authority read (committed, same-turn):** arm card `docs/p3-t3-arm-1.md` (full) · `docs/p3-t3-presheet-1.md` (§1 H1–H10/T-a–T-d, §2.1 typed block, §7 E1–E8 errata) · `docs/p3-t3-hunkretype-1.md` (full) · `docs/p3-t3-linkguard-1.md` (full — flags FLAG-1..6) · `docs/p3-landplan-1.md` §1.2 (EV-2/EV-3/EV-4/EV-5 rows) · `docs/p3-filemap-1.md` (T2/T3 collision rows) · T2 seat brief `docs/p3-t2-seat-brief-1.md` §9.2 · T2 wakeprep `1bade09` (full, via `git show`) · era pin `8369a016f` object-level.

---

## 0 — Verdict summary (read first)

**T3-ARM-CURRENT** — every host-side needle the arm card carries is count==1 at HEAD `2c6f58e` (§1 table), and every era-side T3 slice/keep() line is either count==1 at pin `8369a016f` (§2 table) or carries a RETYPE-VERBATIM already typed in the presheet E1–E8 errata (§2, E2/E3/E4 rows). No row fires STOP-D-BRANCH-FIRES: at the pin, the ttex needle is dead, but the presheet's E7 errata (E2–E5) already ruled EV-3 = RETYPE to successor family — the pin-flag path is not an available option at this gitlink (the gitlink IS `8369a016f`). The arm card itself carries no ctor-body typed line — its own §1 re-checks are all host-side and all pass. The dead needles live in the presheet's pre-errata §2.1 block, already retyped by the errata; this pre-diff confirms the retyped set is exactly right (byte-verified count==1 at the pin, §2).

**Seat-time caveats (not fired here):** linkguard FLAG-1..6 (carrier `pad_28`/`pad_30`, g9_log flip atomicity, NJS_ARGB/ScreenProjection era-shape, M9_SRC dependency gap, hunkretype in-flight — hunkretype IS landed at `2ca99f7`, FLAG-6 cleared) and the EV-4/EV-5 drops — all named below, none applied.

**EV-4 dedup (§4 below):** T2 owns the `title_scene_instance` def (landplan EV-4 + filemap §collision-summary + T2 seat brief §9.2 + t23 §3); T3 drops its own def row. T2 wakeprep `1bade09` does NOT carry the def row itself (0 hits for `title_scene_instance` / `EV-4` / `def` in the doc) — the ownership is inherited, not re-stated, by the wakeprep; fixprep is ABSENT (0 subject-grep hits across all refs).

---

## 1 — Host-side needle rows (arm card §1 re-checks, every row)

All rows verified live at HEAD `2c6f58e`, committed reads (`git show HEAD:`), needle-not-line:

| # | Arm-card needle | Live state @`2c6f58e` | Verdict |
|---|---|---|---|
| 1 | gen `chs2` line `    "chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),` | count==1 @`:61` | SURVIVES |
| 2 | gen S8 comment `# ---------------- HG3-275 S8: run_load_callback_table (forward walker) -------` | count==1 @`:122` | SURVIVES |
| 3 | prelude H4 `struct TTitleScene : TObject {` | count==1 @`:99` | SURVIVES |
| 4 | prelude H4 `TTitleScene(TObject *parent);` | count==1 @`:100` | SURVIVES |
| 5 | prelude H5 `extern int g9_title_ctor, g9_title_parent_is_tl_01, g9_timeset_ctor, g9_timeset_parent_is_tl_01;` | count==1 @`:167` | SURVIVES |
| 6 | run_prelude H3 `u32 m_flags; TObject *m_prev, *m_down, *m_next;` | count==1 @`:196` | SURVIVES |
| 7 | run_prelude E5(b) `               *tl_clipout, *tl_fade, *tl_fadeafter;` | count==1 @`:266` | SURVIVES |
| 8 | seam `int g9_tail_calls[6];` (EV-5 anchor) | count==1 @`:44` | SURVIVES — EV-5: only insert position shifts; T3 stacks below T2's `g9_t2_` block |
| 9 | seam `TTitleScene::TTitleScene(TObject *parent) { g9_title_ctor++;` (H8 delete) | count==1 @`:182` | SURVIVES |
| 10 | seam `void TAdMultiChgGameModeGC::apply_bgm_col_ctrl(const char *name) { (void)name; g9_bgm_calls++; g9_note("x:bgm"); }` (H10) | count==1 @`:185` | SURVIVES |
| 11 | seam `s32 TLanguage::set_language(s8 lang) { g9_tail_calls[0]++;` (H9 anchor) | count==1 @`:186` | SURVIVES |
| 12 | test `CHECK(title1 == 1` (T-a) | count==1 @`:220` | SURVIVES |
| 13 | test `g9_title_ctor == ti_e + 1` (T-b) | count==1 @`:416` | SURVIVES |
| 14 | test `g9_title_ctor == ti_f && game_mode_scene_instance == &timeset` (T-c) | count==1 @`:437` | SURVIVES |
| 15 | test `    timeset.restart_main_phase();` (T-d needle) | count==1 @`:443` | SURVIVES |
| 16 | mk `$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o` | count==1 @`:588` | SURVIVES |
| 17 | seam `g9_log[256]` (T3-unlanded marker) | count==1 @`:28`; `g9_log[512]` == 0; guard `if (g9_log_n < 256)` @`:29` | SURVIVES — flip is seat-time (H6); flip surface = seam :28/:29 + prelude :173 + test :35/:54/:128 (FLAG-2 — see §6) |
| 18 | hg3 `CHECK(` == 64 / truth == 63 | 64 / 63 (`#define` at `:28`) | SURVIVES (intake; landing = seat-time) |
| 19 | waiver `93f0e5fa` (`cut -c1-8`) | `93f0e5fa` | SURVIVES |
| 20 | gitlink `8369a016f` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | SURVIVES |
| 21 | T-d PRE-TYPED marker | `grep -c 'PRE-TYPED'` == 1 | SURVIVES |
| 22 | T2 intake rows (tts == 0 / g9_t2_ == 0 / title_scene_instance == 0 / anchored `^P3-T2-SEAT` == 0) | all 0 (T2 UNLANDED — EV-4 link gap live) | SURVIVES — SEAT-TIME-DUE (T2 gate; arm card §2a/§4 row 1 governs) |

`title_scene_instance` host refs == 0 (EV-4 link gap live); 3 dirty trio M live (never staged); no T3 markers (`g9_part_ids` / `x:chr-sel-reset` / `HG3.282`) in seam.

---

## 2 — Era-side slice/keep() rows (T3's gen block, every typed line, byte-verified at pin `8369a016f`)

Era text read via `git -C external/pso-decomp show 8369a016f:<path>`; counts via exact-line match (emit_data) or substring-in-body (slice_fn) / exact-line match (slice_line), matching the gen's guard semantics (`gen_ladder9_trial.py:70-76`, `:78-83`, `:97-104`). The TTitleLogo unit is `pso/ui/TitleTextures.cpp` per the splits.txt lookup at pin (`config/GPOE8P/psov3/splits.txt:8031`, owns `TTitleLogo` — `TTitleScene.cpp` includes `pso/ui/TTitleLogo.h`; `TTitleScene.cpp` ctor cites `new TTitleLogo(tl_clipout)` :340).

### 2a — H2 keep() rows (§2.1 typed block)

| # | keep() row | Card state (presheet pre-errata) | Pin-`8369a016f` state | Verdict |
|---|---|---|---|---|
| 2a.1 | emit_data tts — `TTitleScene *title_scene_instance;` | typed (§2.1) | count==1 exact-line @`:208` | **RETYPE-VERBATIM** — EV-4 drop: T2 owns the def (see §4); T3 keeps only `int lobby_game_mode_state;` in this row |
| 2a.2 | emit_data tts — `int lobby_game_mode_state;` | typed (§2.1) | count==1 exact-line @`:209` (`extern int lobby_game_mode_state;` :38 does NOT collide — exact-line match) | SURVIVES |
| 2a.3 | emit_data mply — `s32 multi_chr_select_slot_chosen;` | typed (§2.1) | count==1 exact-line @`frontend/TAdMultiPlyChrSelectGC.cpp:110` | SURVIVES |
| 2a.4 | slice_line tts — `void clear_multi_chr_select_slot_chosen() { multi_chr_select_slot_chosen = 0; }` | typed (§2.1) | count==1 exact-line @`:388` | SURVIVES |
| 2a.5 | slice_fn sbi — sig `int get_video_standard() {` + must_contain `return 0;` | typed (§2.1) | sig count==1 @`SystemBootInit.cpp:123`; body :123-125 (`return 0;` in body, count==1 in file) | SURVIVES |
| 2a.6 | slice_fn tmenu — sig `TTitleMenu::TTitleMenu(TObject *parent) : TObject(parent) {` + must_contain `owner = parent;` / `state = 0;` / `color.a = 0.0f;` / `frame = 0;` | typed (§2.1) | sig count==1 @`TTitleMenu.cpp:144`; all 4 must_contain count==1 in body (:145/:147/:148/:152) | SURVIVES |
| 2a.7 | slice_fn tbg — sig `TTitleBackground::TTitleBackground(TTitleScene *scene) : TObject((TObject *)scene) {` + must_contain `this->scene = scene;` | typed (§2.1) | sig count==1 @`TTitleBackground.cpp:147`; must_contain count==1 @`:148` | SURVIVES |
| 2a.8 | slice_fn ttex — sig `TUnk_804EE470::TUnk_804EE470(TObject *parent) : TObject(parent) {` + must_contain `parent;` | **typed pre-errata — DEAD** (E1) | sig count==0 tree-wide (`TUnk_804EE470` = 0 hits at pin); 0 in TitleTextures.cpp, 0 in TTitleScene.cpp | **RETYPE-VERBATIM** — E2: sig `TTitleLogo::TTitleLogo(TObject *parent) : TObject(parent) {` (count==1 @`TitleTextures.cpp:51`), must_contain `owner = parent;` (count==1 @`:52`); body :51-53 |
| 2a.9 | slice_fn tts ctor — sig `TTitleScene::TTitleScene(TObject *parent) : TObject(parent) {` + must_contain list | typed pre-errata | sig count==1 @`TTitleScene.cpp:321`; body :321-367 (inner `{` blocks carry leading spaces — first exact `}` is :367) | SURVIVES (sig) |
| 2a.9a | tts must_contain `title_scene_instance = this;` | typed (§2.1) | count==1 in body @`:323` | SURVIVES |
| 2a.9b | tts must_contain `attract_timeout = 0x4B0;` | typed (§2.1) | count==1 in body @`:334` | SURVIVES |
| 2a.9c | tts must_contain `new TTitleBackground(this);` | typed (§2.1) | count==1 in body @`:338` (substring of `title_layer = new TTitleBackground(this);`) | SURVIVES |
| 2a.9d | tts must_contain `new TTitleMenu(this);` | typed (§2.1) | count==1 in body @`:339` (substring of `transition_controller = new TTitleMenu(this);`) | SURVIVES |
| 2a.9e | tts must_contain `new TUnk_804EE470(tl_clipout);` | **typed pre-errata — DEAD** (E3) | count==0 at pin (0 in file, 0 tree-wide) | **RETYPE-VERBATIM** — E3: `new TTitleLogo(tl_clipout);` (count==1 in file @`:340`; substring of `overlay_layer = new TTitleLogo(tl_clipout);`) |
| 2a.9f | tts must_contain `apply_bgm_col_ctrl("title.adx");` | typed (§2.1) | count==1 in body @`:345` (substring of `TAdMultiChgGameModeGC::apply_bgm_col_ctrl("title.adx");`) | SURVIVES |
| 2a.9g | tts must_contain `create_particle_controller(&v, 0x1E3, 1);` | typed (§2.1) | count==1 in body @`:361` (substring of `transition_children[0] = create_particle_controller(&v, 0x1E3, 1);`) | SURVIVES |
| 2a.9h | tts must_contain `new TScreenFadeIn(tl_fade, TLobby::destroy_download_server);` | **typed pre-errata — DEAD** (E4) | count==0 at pin (`TLobby::destroy_download_server` 0 hits in TTitleScene.cpp) | **RETYPE-VERBATIM** — E4: `new TScreenFadeIn(tl_fade, destroy_download_server);` (count==1 in file @`:365`; free fn, def `:222` `void destroy_download_server(TObject *fade) {`, count==1) |
| 2a.9i | tts must_contain `TItemReverseTechCtrl::create(this);` | typed (§2.1) | count==1 in body @`:366` | SURVIVES |

All six §2.1 SRC dict paths verified present at `8369a016f` (`src/pso/ui/frontend/TTitleScene.cpp`, `src/pso/ui/frontend/TTitleBackground.cpp`, `src/pso/ui/TTitleMenu.cpp`, `src/pso/ui/TitleTextures.cpp`, `src/pso/ui/keyboard/SystemBootInit.cpp`, `src/pso/ui/frontend/TAdMultiPlyChrSelectGC.cpp`) — same-turn `git show` rc=0.

### 2b — H1 (SRC dict appends)

| # | Line | Card state | Pin state | Verdict |
|---|---|---|---|---|
| 2b.1 | H1 append `"tts"` entry | typed (§2.1) | — T2 owns `"tts"` (T2 H1a; EV-4/first-lander; intake grep before insert — T3 does NOT re-add `"tts"`) | RETYPE-VERBATIM — T3 appends only the 5 remaining entries (`tbg`/`tmenu`/`ttex`/`sbi`/`mply`); `"tts"` already owned by T2 |
| 2b.2 | H1 remaining 5 entries | typed (§2.1) | all 5 paths exist at pin | SURVIVES (T3 appends after T2's `"tts"` entry — re-anchor at intake) |

### 2c — dead pin-era needles (must NOT carry to the seat)

| # | Needle | State at pin | Verdict |
|---|---|---|---|
| 2c.1 | `TUnk_804EE470` (tree-wide) | **0 hits** — renamed to `TTitleLogo` (E2) | RETYPE-VERBATIM (E2, above) |
| 2c.2 | `new TUnk_804EE470(tl_clipout);` | **0 hits** | RETYPE-VERBATIM (E3, above) |
| 2c.3 | `TLobby::destroy_download_server` | **0 hits** — replaced by free fn `destroy_download_server` | RETYPE-VERBATIM (E4, above) |
| 2c.4 | `void *unk_1C` / `unk_1C` slot | **0 hits** — member is `TObject *owner` (`TTitleLogo.h:12`) | RETYPE-VERBATIM — E5(a)/(b): carrier member `TObject *owner;` + witness `ts->overlay_layer->owner == tl_clipout` |
| 2c.5 | `m_30`/`m_28` member names | **0 hits** — era header uses `pad_28`/`pad_30` (`TTitleScene.h`: `s32 pad_28;` `s32 pad_30;`; ctor writes `pad_30 = 0;` @`:324`, `pad_28 = 0;` @`:341`) | RETYPE-VERBATIM — carrier/witness names follow era tip (linkguard FLAG-1; presheet E5(a)/(b) carry the same class) |

### 2d — era shape confirmations (not typed by T3, noted for the seat)

| # | Era shape | State at pin | Verdict |
|---|---|---|---|
| 2d.1 | `TTitleScene` carrier shape | members `title_layer` (TTitleBackground*), `overlay_layer` (TTitleLogo*), `transition_controller` (TTitleMenu*), `pad_28` (s32), `auxiliary_window` (TObject*), `pad_30` (s32), `attract_tick` (s32), `attract_timeout` (s32), `transition_flags` (u32), `transition_children[3]` (TObject*) — `frontend/TTitleScene.h` | SURVIVES — carrier names `m_28`/`m_30` DEAD (2c.5) |
| 2d.2 | `TTitleLogo.h` | `TTitleLogo(TObject *parent);` :8 · `TObject *owner;` :12 · `LAYOUT_ASSERT(TTitleLogo_size, sizeof(TTitleLogo) == 0x20)` :14 | SURVIVES |
| 2d.3 | `TTitleMenu.h` | members `owner` (TObject*), `cursor` (s32), `state` (s32), `color` (NJS_ARGB), `frame` (s32) — `TTitleMenu.cpp` ctor stores verified | SURVIVES (NJS_ARGB field order UNVERIFIED — FLAG-3) |
| 2d.4 | `TTitleBackground.h` | `TTitleBackground(TTitleScene *scene);` · `TTitleScene *scene;` · `s32 frame;` | SURVIVES |
| 2d.5 | `TScreenFadeIn.h` | `TScreenFadeIn(TObject *parent, void (*callback)(TObject *fade));` · `void (*callback)(TObject *fade);` — callback member, no parent use | SURVIVES (carrier takes plain `void (*)(TObject *)` — E5(c): free-fn `destroy_download_server`) |
| 2d.6 | `TObject.h` | `SUSPEND_UPDATE = 0x0004` :31 · `TObject *m_up;` :97 · `void suspend_update();` :133 | SURVIVES (H3) |
| 2d.7 | `TTitleScene.cpp` ctor span | `:321-367` (47 lines, body) — inner `{` blocks carry leading spaces; first exact `}` is :367 | SURVIVES |
| 2d.8 | `apply_bgm_col_ctrl` owner file | `src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp:192` — `void TAdMultiChgGameModeGC::apply_bgm_col_ctrl(const char *name) {` — count==1 in file (the must_contain `apply_bgm_col_ctrl("title.adx");` at tts :345 is host-count==1; era def file is `_Scenes.cpp`, not `TAdMultiChgGameModeGC.cpp`) | SURVIVES |
| 2d.9 | `destroy_download_server` free fn | `frontend/TTitleScene.cpp:222` — `void destroy_download_server(TObject *fade) {` — count==1 | SURVIVES (E4/E5(c)) |

---

## 3 — EV-2 / EV-3 verdicts (the arm card's two era-pin rows)

**EV-2 (body rewrites vs verbatim slices):** every ctor-body must_contain line is byte-verified count==1 at the pin (§2a) — 7 unchanged lines SURVIVE, 2 dead lines RETYPE-VERBATIM (E3/E4). No other ctor-body line is dead at the pin. **EV-2 fully pre-resolved** — no seat-time discovery remains.

**EV-3 (TUnk_804EE470 → TTitleLogo):** the ttex needle is dead at the pin (0 hits). The arm card's stop-(d) branch offers pin-flag OR retype-to-successor. The presheet's E7 errata already ruled **RETYPE to successor family** (pin-flag is not available — the gitlink IS `8369a016f`), and this pre-diff confirms the E2/E3/E4 retyped set is exactly right (all counts==1 at the pin). **STOP-D-BRANCH-FIRES: NO.** The retype rows (2a.8, 2a.9e, 2a.9h) are RETYPE-VERBATIM, already typed in the presheet — the seat applies them verbatim, never re-derives.

**All other T3 needles are line-independent** — every other era-side needle is a count==1 exact-line/substring anchor (§2a), and every host-side needle is a host file anchor (§1); line moves in era files do not break them (guards are needle-not-line, matching the gen's `l == sig + "\n"` / `L.count(w)` semantics).

---

## 4 — EV-4 dedup (title_scene_instance single-def law)

**Ownership (per landplan §1.2 + filemap §collision-summary + T2 seat brief §9.2 + t23 §3):** T2 owns the `title_scene_instance` def — T2 intake adds `keep(*emit_data("tts", ["TTitleScene *title_scene_instance;"]))` (first-lander). T3 drops its own def row at intake. **T3 keeps** `int lobby_game_mode_state;` and `s32 multi_chr_select_slot_chosen;` (T3-original rows).

**T2 wakeprep `1bade09`:** `git show 1bade09:docs/p3-t2-wakeprep-1.md` — **0 hits** for `title_scene_instance` / `EV-4` / `def` / `first-lander`. The wakeprep does NOT re-state the def row itself; ownership is inherited from landplan EV-4 / filemap / T2 brief §9.2 / t23 §3. Honest read: the wakeprep doc does not own the def row in its own text — the EV-4 law is owned by the chain (landplan + filemap + T2 brief), and the arm card §2a + EV-4 row already bind T3 to drop the row.

**fixprep (in flight):** subject grep across all refs — `git log --all --oneline | grep -i fixprep` → 0 fixprep commits (the single hit, `81a98bb`'s own message, LISTS `p3-t2-fixprep-1.md` as an in-flight untracked sibling doc). On disk: `docs/p3-t2-fixprep-1.md` — **ABSENT** (0 hits). **ABSENT.** No fixprep sha exists; do not cite one. (The in-flight doc name appears in a sibling commit message only; it is not present on disk and is not read/touched by this lane.)

**T3's own def row (§2.1 emit_data tts, `TTitleScene *title_scene_instance;`):** **DROPPED** at T3 intake. Exact new text for the keep row (post-drop):
```python
keep("title data: lobby_game_mode_state  [S16 era def]",
     *emit_data("tts", ["int lobby_game_mode_state;"]), "tts")
```
(`int lobby_game_mode_state;` exact-line count==1 @`:209` — verified.)

---

## 5 — EV-5 (seam counter-insert anchor shared)

Seam `int g9_tail_calls[6];` anchor count==1 @`:44` — **SURVIVES**. Only insert position shifts: T3's H7/H9/H10 block stacks BELOW T2's `g9_t2_*` counters (EV-5; t23 §3; arm card §2a). No re-type needed beyond position.

---

## 6 — Seat-time flags (linkguard FLAG-1..6 — named, never fired here)

| # | Flag | Status |
|---|---|---|
| FLAG-1 | carrier `m_28`/`m_30` → era-real `pad_28`/`pad_30` (`TTitleScene.h`); 282a/282c witnesses + carrier follow | **RETYPE-VERBATIM at seat** — 2c.5; do NOT type `m_28`/`m_30` |
| FLAG-2 | g9_log 256→512 flip atomicity (seam :28/:29 + prelude :173 + test :35 shm struct + :54 memcpy + :128 mmap scales with :35) | **RETYPE-VERBATIM at seat** — flip all three surfaces, or the prelude extern vs seam def break (`const char *g9_log[256]` vs `[512]`) / silent truncation |
| FLAG-3 | NJS_ARGB field order — dump era struct before typing the carrier | UNVERIFIED — seat duty (not re-verified this session) |
| FLAG-4 | ScreenProjection field names — dump `gjSystem.h` before typing the carrier | UNVERIFIED — seat duty |
| FLAG-5 | M9_SRC dependency gap — extend `bringup.mk` M9_SRC/glue-rule deps with the six new era files before seating | **SEAT-TIME-DUE** — make will not re-run the gen when those era files change |
| FLAG-6 | hunkretype in-flight risk | **CLEARED** — `docs/p3-t3-hunkretype-1.md` LANDED at `2ca99f7` (supersedes the presheet; apply its re-typed old-sides, never re-derive) |

---

## 7 — Verdict

**T3-ARM-CURRENT.**

Every needle the arm card carries verifies count==1 at HEAD `2c6f58e` (§1); every era-side T3 slice/keep() line verifies count==1 at the pin `8369a016f` (§2) or carries a RETYPE-VERBATIM already typed in the presheet E1–E8 errata (§2a.8, 2a.9e, 2a.9h, 2c.4, 2c.5). EV-2 is fully pre-resolved (no seat-time discovery of dead ctor-body lines). EV-3: ttex needle dead → RETYPE-to-successor (not pin-flag); STOP-D-BRANCH-FIRES: NO. EV-4: T3 drops its own def row (T2 owns the def). EV-5: T3 stacks below T2's `g9_t2_` counters; anchor SURVIVES.

**Queued stamp lines (fired by the seat, NOT by this lane — fire nothing into the card):**

1. `keep("TTitleLogo ctor  [S16 VERBATIM TitleTextures.cpp:51-53 @8369a016f — successor of PIN-ONLY TUnk_804EE470]", *slice_fn("ttex", "TTitleLogo::TTitleLogo(TObject *parent) : TObject(parent) {", ["owner = parent;"]), "ttex")` — E2 (presheet §7)
2. tts ctor must_contain slot: `new TTitleLogo(tl_clipout);` (was `new TUnk_804EE470(tl_clipout);`) — E3
3. tts ctor must_contain slot: `new TScreenFadeIn(tl_fade, destroy_download_server);` (was `new TScreenFadeIn(tl_fade, TLobby::destroy_download_server);`) — E4
4. EV-4 drop: tts emit_data row keeps only `int lobby_game_mode_state;` (drop `TTitleScene *title_scene_instance;`)
5. EV-5: T3 block stacks BELOW T2's `g9_t2_` counters (seam `:44` anchor; insert position shifts only)
6. FLAG-1 at seat: carrier members + 282a/282c witnesses → `pad_28`/`pad_30` (era tip)
7. FLAG-2 at seat: flip g9_log 256→512 atomically across seam :28/:29 + prelude :173 + test :35/:54 (+ :128)
8. FLAG-5 at seat: extend bringup.mk M9_SRC/glue-rule deps with the six new era files (tts/tbg/tmenu/ttex/sbi/mply)

None of the above is applied by this lane. The arm card is current; no stamp is fired into it.

---

*Claims==stat: docs/p3-t3-sliceprediff-1.md (1 file). Submodule gitlink `8369a016f…` held; era repo ZERO writes; 3 dirty trio files + staged sibling `docs/p3-intake-pack-1.md` NEVER read/staged/touched (left as found); in-flight sibling docs untouched; no -A/amend/push/kanban/builds; Scott Lowry identity.*
---
## P3-T2L-STAMP-7 (2026-12-02, fired from deleg_a52b569a REMAINING-DOCS list; verified at HEAD e6ee12a)
1. §1 header note / line 48 'T2 intake rows all 0' — SUPERSEDED: T2 LANDED 305c9e4 (^P3-T2-SEAT-1 == 1); tts 4 lines; title_scene_instance def 1 in gen. Re-check: git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF '"tts"'.
2. line 50 'EV-4 link gap live' — CLOSED: def emitted by T2 (gen:462); T3 drops its own def row per wakeprep 8bbe068 §2. Re-check: git grep -c "TTitleScene *title_scene_instance;" HEAD -- host/bringup/gen_ladder9_trial.py.
3. EV-4 def-drop row stays governing at T3 resume (never double-define).
