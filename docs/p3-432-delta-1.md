# P3-432-DELTA-1 — #432 merge delta truth vs the held pin 8369a016f (ZERO-BUILD, read-only)

**Lane:** pso-metal zero-build re-pin census lane. #432 MERGED 2026-12-02T19:40Z as `cd35f36fff0d4e6a878351dfb5e087e32fbefc64` (squash-merge, single parent `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`); upstream tip `cd35f36fff`; fork FF-synced, read back. #433 still OPEN (head `a033e672b6beb6f70c91265a62bf5edf447989ef`, base `4792e06d5a` — CONFLICTING vs new tip; 5 file-level conflict rows inherited from p3-mergeday-precode-1, NOT re-screened). ANCHOR-THREAT verdict `9f662b1` inherited — no re-screening. Pin `8369a016f5f2ca900945c77e2c43a31989e13975` stays HELD. Zero builds; era checkout read-only; submodule gitlink untouched. Identity: Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-432-delta-1.md (1 file).

## 1. Merged-truth table

| fact | screened (prescreen 9f662b1) | ACTUAL merged body (this turn) |
|---|---|---|
| tip sha | 600df0d1… (PR head) | **cd35f36fff** (squash-merge commit; PR head 600df0d16cae897c1eaee839504b10a25ce11324; mergedAt 2026-12-02T19:40:26Z; mergeCommit cd35f36fff) |
| merge delta | `git diff --stat 4792e06d5a..600df0d1…` — 73 files | **73 files, +2,107/−2,433** — `git diff --stat 4792e06d5a..cd35f36fff` verified this turn (73 files, 2107 insertions(+), 2433 deletions(-)) |
| commits in delta | 23 commits (PR branch) | **1 commit** — squash-merge (`git log 4792e06d5a..cd35f36fff` = 1). The "23 commits" was the pre-merge PR-branch count; the merged body is one squash commit. `git log 8369a016f..cd35f36fff` = **6 commits** (da80bba99 #430, 18f1dbc14d #431, d44ffc834 README, 6b6be080c README, 4792e06d5 LICENSE, cd35f36fff #432) |
| #433 state | OPEN, MERGEABLE | OPEN (gh pr view 433: state OPEN, head a033e672, mergeCommit null) — base 4792e06d5a now 1 commit behind tip; CONFLICTING per FACTS |
| 5 conflict rows | unverified at new head | inherited unverified (5 files exist at tip; line-level merge-tree re-run impossible this lane) |

Band 8369a016f..cd35f36fff = **6 commits** (above). Merge delta (4792e06d5a..cd35f36fff) = **1 commit, 73 files, +2,107/−2,433**.

## 2. Anchor-home movers (TObject.cpp / render_util.cpp) — actual line deltas

| anchor home | pin 8369a016f | 4792e06d5a | cd35f36fff (tip) | Δ vs pin |
|---|---|---|---|---|
| `src/pso/system/task/TObject.cpp` | 651 lines; sig anchors :280/:506/:572/:641 | 651 lines; :280/:506/:572/:641 | **611 lines; :240/:466/:532/:601 (−40 each)** | −40 net lines |
| `src/pso/render/render_util.cpp` | 511 lines; `set_cull_none` :38 | 510 lines; `:37` | **525 lines; `set_cull_none` :103** | +15 net lines (TU merge absorbs render_util_head.cpp 78 lines + RenderUtilData.cpp 9 lines) |

- TObject.cpp merged body: hand-written `__sinit_TObject_cpp` + 3 DestructorChain globals + `__register_global_object`/`__ct__/__dt__` shims removed; compiler-generated `__sinit_TObject_cpp` (scope:local); CxxRuntime.h shims dropped. 4 sig anchors count=1 at shifted lines (:240/:466/:532/:601).
- render_util.cpp merged body: TU merged with render_util_head.cpp + RenderUtilData.cpp (`#define RENDER_UTIL_CPP`, RenderUtilHelpers.h); `sqrt_double_*` constants → `lbl_8043F298/2A0/2A8` (scope:local).

## 3. 8-item re-pin recipe (9f662b1 §5) vs merged reality — all 8 items CONFIRMED; one caveat

1. `-sym on` rebuild — CONFIRMED (configure.py:327 `"-sym on"` in `cflags_pso`; musyx/middleware keep `drop=("-sym",)`).
2. Symbol-name remap — CONFIRMED (merged symbols.txt): `__sinit_TObject_cpp__Fv`→`__sinit_TObject_cpp` (scope:local, .text:0x8022ABFC, size 0x7C); dtor chains → `@7/@8/@9` (scope:local, .data 0x80486AA0/AAC/AB8, size 0xC); `sqrt_double_zero/half/three`→`lbl_8043F298/2A0/2A8` (scope:local, .rodata 0x8043F298/2A0/2A8, size 0x8); `__sinit_packet_classes_cpp`→`__sinit_TProtocol_cpp` (.text:0x801E0C08, size 0x28, scope:local).
3. linked_units.txt drops 4 absorbed TUs — CONFIRMED (grep: 0 hits for DarkFalzAccessors.cpp/packet_classes.cpp/RenderUtilData.cpp/render_util_head.cpp at tip).
4. splits.txt re-derive — CONFIRMED (render_util.cpp .text 0x801412D0–0x80142770 ✓, .rodata 0x8043F278–0x8043F2C8 ✓; TProtocol.cpp .text 0x801D9E50–0x801E0C30 ✓, .ctors 0x80433F94–0x80433F98 ✓, .bss 0x80511DE8–0x80511ED0 ✓; TBoss4DarkFalz_States.cpp .text 0x8004C1AC–0x8004D9A8 ✓; TObjEneBm5Wolf.cpp .text end 0x800B8B08 ✓).
5. config.yml force_active — CONFIRMED (0 hits for hand-written sinit/dtor-chain names at tip; `__ct__/__as__` rows present, e.g. `__ct__15TBoss6CrushPtclFP7TObjectP3Vec`).
6. Anchor re-anchor — CONFIRMED with shift: l7/l8/tobj slice anchors :280/:506/:572/:641 → :240/:466/:532/:601 (−40); l7 ru `set_cull_none` :37 → :103 (TU merge absorbs head). The recipe's "4 sig anchors count=1 at identical lines do NOT hold" is exactly what merged reality shows.
7. Guard re-verification — recipe duty, matches: band-delta-2 §3 guard rows (37/53 #430, 15/53 #431) must be re-verified at the post-#432 head; the -sym rebuild changes every object's layout — NOT certifiable zero-build this lane. REMAINING (seat-time).
8. Do NOT bump now — CONFIRMED (build seat BUSY on P3-RC-RESEAT-2; trio state at commit: `git status --porcelain -- host/` = EMPTY this turn — trio no longer M-dirty; seat-clear is the gate regardless; bump defers to seat-clear straight to then-current tip, NOT to 4792e06d5a then cd35f36fff).

**One mismatch to note:** the prescreen's "23 commits" is a PR-branch count, not the merged body — the merged body is 1 squash commit. Everything else matches.

## 4. SPLIT-A-landed branch status

#432 landed; #433 still OPEN (base 4792e06d5a, now CONFLICTING vs cd35f36fff). Per SPLIT-A (#432 landed, #433 dies/pends): TARGET = master tip fetched AT SEAT TIME (contains #432 only; #433's re-home rows do NOT fire). #433's 17 path-dead rows are SUPERSEDED and do NOT fire until #433 lands.

**Recommendation: bump-with-433-wait** — do NOT bump now; do NOT bump to cd35f36fff as a fixed target. Rationale:
- Band-delta HOLD drivers still in force (anchor surface 100% touched; 37/53 linked-input units moved; 15 distinct queued-sheet cited blobs moved; symbols.txt line-number drift; TObject.cpp is anchor-critical and conflict-bearing).
- #433 is OPEN/CONFLICTING vs new tip; if #433 rebases+merges first, the tip extends the band again — bumping at cd35f36fff now would bounce the bump (4792e06d5a-era recipe against cd35f36fff, then re-bump). The SOP law: single bump at seat-clear straight to then-current tip, never concurrent with the seat lane.
- Maintainer intent on #433 (prescreen doc only, no comment re-read): precode §1.2 Case A — TARGET = then-current master tip (never fixed sha); #433's 17 path-dead rows do NOT fire unless #433 lands. The mergeday precode says the bump recipe fetches the tip at seat time.
- Gate: v7/v8 seat batch green at 8369a016f + R-c' reseat lands (trio committed) + both PRs terminal state, THEN one bump to then-current tip.

**Do NOT bump-now.** If #433 dies (closed unmerged) and seat-clear arrives, bump once to then-current tip (= cd35f36fff if nothing else lands). If #433 lands first, the tip extends — bump once at then-current tip, never bounce intermediate tips.

## 5. Queued sheet-shift check (arms the post-bump errata wave)

Per-doc verdict at cd35f36fff (all verified object-level this turn):

| doc | era cite(s) | verdict at cd35f36fff |
|---|---|---|
| docs/p3-t2-fixprep-1.md | `8369a016f:src/pso/player/PrsTextureLoad.cpp:46` | SURVIVES — line unchanged (`buf = alloc(0x100000);`) |
| docs/p3-t2-fixprep-1.md | `8369a016f` prs.cpp:83/:91 (`return -1;` / `return size;`) | SURVIVES — lines unchanged |
| docs/p3-t2-fixprep-1.md | `8369a016f:src/pso/ui/frontend/TTitleScene.cpp` pin body :377-385 | STALE +1 line (tip :378-386); 6b38b53837 era-era cites (TObjPlayer_8023E480.cpp:46, TTitleScene.cpp:393-402) are pin-bound, not #432-affected |
| docs/p3-t3-sliceprediff-1.md | era slices/keep() rows — TTitleScene.cpp :208/:209/:321/:323/:334/:338/:339/:340/:345/:361/:365/:366/:388 | STALE +1 line (tip :209/:210/:322/:324/:335/:339/:340/:341/:346/:362/:366/:367/:389) |
| docs/p3-t3-sliceprediff-1.md | `create_particle_controller(&v, 0x1E3, 1)` :361 | **DEAD** — tip literal is decimal `483` (pin :361 → tip :362) |
| docs/p3-t3-sliceprediff-1.md | `attract_timeout = 0x4B0;` :334 | **DEAD** — tip literal is decimal `1200` (pin :334 → tip :335) |
| docs/p3-t3-sliceprediff-1.md | `splits.txt:8031` (TTitleLogo unit lookup) | STALE — tip :8018 (−13) |
| docs/p3-t3-sliceprediff-1.md | TitleTextures.cpp:51-53; SystemBootInit.cpp:123 | SURVIVES (lines unchanged; TitleTextures.cpp:51-53 byte-identical) |
| docs/p3-t3-sliceprediff-1.md | TAdMultiPlyChrSelectGC.cpp:110; TTitleMenu.cpp:144; TTitleBackground.cpp:147; TAdMultiChgGameModeGC_Scenes.cpp:192 | STALE +1 line (tip :111/:145/:148/:193) |
| docs/p3-t3-sliceprediff-1.md | TTitleLogo.h:12 (`TObject *owner;`); TTitleScene.h pad_28/pad_30 :31/:33 | SURVIVES (unchanged) |
| docs/p3-rd-tree-1.md | era cites (TObject.cpp:116/:146-153, TWindowCtrlMain.cpp:479/:775-779, TWindowBase.cpp:836/:766/:490-517, …) | PIN-BOUND @6b38b53837 — pre-existing stale-by-pin (not 8369a016f cites); #432 does NOT worsen the class; TObject.cpp anchor-home shift −40 at tip |
| docs/p3-supply-ask-1.md / supply-gap-1.md / title-supply-1.md | era cites @6b38b53837 (TTitleScene.cpp:57-79/:109-156/:161-208/:393-402, TObjPlayer_8023E480.cpp:37-52/:46, TTitleMenu.cpp:46-55/:94, text_803DD5E0.cpp:394-463, TLobby_80228154.cpp:32-107, TitleTextures.cpp:62, TGStream.cpp:347-365, TScreenFadeController.cpp:309-319, prs.cpp:35) | PIN-BOUND @6b38b53837 — pre-existing stale-by-pin; #432 does NOT touch these files; TTitleScene.cpp :57-79 shifts +1 by the band (not #432) |
| docs/p3-supply-ask-consol-1.md / -2.md | TObjPlayer_8023E480.cpp:46 (era-era, old path) | PIN-BOUND @6b38b53837 — pre-existing stale-by-pin; #432 does NOT touch this file |
| docs/p3-supply-ask-consol-1.md / -2.md | TWindowBase.cpp:874-882 | STALE (content) — lines unchanged (919 lines both) but literals retyped (0x4A→74, 0x43→67, 0x40→64, 0x41→65) — not a line shift |

## 6. Discipline + stamp

ZERO-BUILD: no make/ninja/run.sh/preview/binary; python stdlib + object-level git reads + gh (read-only) only. No tracked file edited except this doc. No `-A`, no amend, no push, no kanban. Submodule checkout + gitlink untouched (ls-tree verified same-turn: `160000 commit 8369a016f…`). Disc paths never printed; local_assets path-class only. Identity: Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-432-delta-1.md (1 file).

**Dirt disclosure (write-step HEAD `95d44b90`):** staged `docs/p3-t4b-reaudit-1.md` (sibling, in-flight, NOT touched by this lane); `host/` trio paths show CLEAN (`git status --porcelain -- host/` = empty this turn — trio not dirty at write; the R-c' seat may still be in flight); untracked `build/` ×5 + `scratch/` left alone; nothing staged by this lane. Sibling staged doc left in index as found — explicit-pathspec add of this doc only.

## 7. P3-SHIFT-STAMP-1 — dated sheet-shift stamp block (ZERO-BUILD, read-only, pre-type; fires at bump-landing)

**Stamp date:** 2026-12-02
**Firing condition (EVERY row below):** on gitlink move to `cd35f36fff`-or-later — i.e. at the bump-with-433-wait seat-clear, when the gitlink moves to then-current tip. NO row fires now: pin `8369a016f` stays HELD; bump defers to seat-clear (single bump, never intermediate tips). Current-pin form = valid today; post-bump successor = post-#432 value.
**Verification:** every row verified object-level this turn via `git -C /Users/scott/Hermes/pso-decomp/pso-decomp show 8369a016f:<path>` vs `cd35f36fff:<path>` (READ-ONLY; no checkout/merge/move; disc paths never printed). Inherited from §5 sheet-shift table — not re-derived.

### 7.1 DEAD literal needles — T3-era (TTitleScene.cpp)

| # | era cite (current-pin form) | pin `8369a016f` @ :361 | post-bump successor `cd35f36fff` @ :362 | verified |
|---|---|---|---|---|
| 1 | `create_particle_controller(&v, 0x1E3, 1)` — `    transition_children[0] = create_particle_controller(&v, 0x1E3, 1);` | `    transition_children[0] = create_particle_controller(&v, 0x1E3, 1);` (count==1) | `    transition_children[0] = create_particle_controller(&v, 483, 1);` (literal retyped 0x1E3→483; line :362) | object-level both shas this turn |

| # | era cite (current-pin form) | pin `8369a016f` @ :334 | post-bump successor `cd35f36fff` @ :335 | verified |
|---|---|---|---|---|
| 2 | `attract_timeout = 0x4B0;` — `        attract_timeout = 0x4B0;` | `        attract_timeout = 0x4B0;` (count==1) | `        attract_timeout = 1200;` (literal retyped 0x4B0→1200; line :335) | object-level both shas this turn |

### 7.2 splits.txt line shift — TTitleLogo unit lookup (config/GPOE8P/psov3/splits.txt)

| era cite (current-pin form) | pin `8369a016f` | post-bump successor `cd35f36fff` | verified |
|---|---|---|---|
| `pso/ui/TitleTextures.cpp:` unit header line (TTitleLogo family owner; TTitleScene.cpp includes pso/ui/TTitleLogo.h) | **:8031** (`pso/ui/TitleTextures.cpp:`) | **:8018** (`pso/ui/TitleTextures.cpp:` — −13; same line text) | object-level both shas this turn |

### 7.3 +1-line line shifts — T3-era (content byte-identical at tip; only the line number moves)

TTitleScene.cpp pin body `:377-385` → tip `:378-386` (`void initialize_lobby_title_scene(void) {` … `set_current_floor_area(0);`) — verified byte-identical content.
TTitleScene.cpp slice/keep rows (pin → tip):
- :208 → :209 (`TTitleScene *title_scene_instance;`)
- :209 → :210 (`int lobby_game_mode_state;`)
- :321 → :322 (`TTitleScene::TTitleScene(TObject *parent) : TObject(parent) {`)
- :323 → :324 (`    title_scene_instance = this;`)
- :334 → :335 — **DEAD needle #2, see §7.1** (content NOT byte-identical: `0x4B0`→`1200`)
- :338 → :339 (`    title_layer = new TTitleBackground(this);`)
- :339 → :340 (`    transition_controller = new TTitleMenu(this);`)
- :340 → :341 (`    overlay_layer = new TTitleLogo(tl_clipout);`)
- :345 → :346 (`    TAdMultiChgGameModeGC::apply_bgm_col_ctrl("title.adx");`)
- :361 → :362 — **DEAD needle #1, see §7.1** (content NOT byte-identical: `0x1E3`→`483`)
- :365 → :366 (`    new TScreenFadeIn(tl_fade, destroy_download_server);`)
- :366 → :367 (`    TItemReverseTechCtrl::create(this);`)
- :388 → :389 (`void clear_multi_chr_select_slot_chosen() { multi_chr_select_slot_chosen = 0; }`)

TTitleMenu.cpp:
- :144 → :145 (`TTitleMenu::TTitleMenu(TObject *parent) : TObject(parent) {`)

TTitleBackground.cpp:
- :147 → :148 (`TTitleBackground::TTitleBackground(TTitleScene *scene) : TObject((TObject *)scene) {`)

TAdMultiPlyChrSelectGC.cpp:
- :110 → :111 (`s32 multi_chr_select_slot_chosen;`)

TAdMultiChgGameModeGC_Scenes.cpp:
- :192 → :193 (`void TAdMultiChgGameModeGC::apply_bgm_col_ctrl(const char *name) {`)

### 7.4 SURVIVE — no-action rows (carried as explicit no-action; do NOT retype)

| era cite (current-pin form) | pin `8369a016f` | tip `cd35f36fff` | verdict |
|---|---|---|---|
| `src/pso/player/PrsTextureLoad.cpp:46` — `    buf = alloc(0x100000);` | :46 (count==1) | :46 (count==1, byte-identical) | SURVIVES — no action |
| `src/pso/system/prs.cpp:83` — `        return -1;` | :83 (count==1) | :83 (count==1, byte-identical) | SURVIVES — no action |
| `src/pso/system/prs.cpp:91` — `    return size;` | :91 (count==1) | :91 (count==1, byte-identical) | SURVIVES — no action |
| `src/pso/ui/TitleTextures.cpp:51-53` (TTitleLogo ctor, body) | :51-53 | :51-53 (byte-identical) | SURVIVES — no action |
| `src/pso/ui/keyboard/SystemBootInit.cpp:123` — `int get_video_standard() {` | :123 (count==1) | :123 (count==1, byte-identical) | SURVIVES — no action |
| `include/pso/ui/TTitleLogo.h:12` — `    TObject *owner;` | :12 (count==1) | :12 (count==1, byte-identical) | SURVIVES — no action |
| `include/pso/ui/frontend/TTitleScene.h:31/:33` — `    s32 pad_28;` / `    s32 pad_30;` | :31/:33 | :31/:33 (byte-identical) | SURVIVES — no action |

### 7.5 GATE — item-7 guard re-verification (UNVERIFIED, seat-time; explicit GATE, never green this lane)

| # | item | current-pin form | post-bump requirement | verdict |
|---|---|---|---|---|
| G1 | item-7 guard re-verification (band-delta-2 §3 guard rows: 37/53 #430, 15/53 #431) — the `-sym on` rebuild changes every object's layout; NOT certifiable zero-build this lane | band-delta-2 §3 guard rows @ `8369a016f` | **Re-verify at the post-#432 head (`cd35f36fff`-or-later) at seat-clear** — 37/53 (#430) and 15/53 (#431) guard rows must hold; any drift → retype, stop-5 law | **UNVERIFIED — seat-time GATE. Do NOT treat as green; do NOT bump past it.** |

**Stamp discipline:** single-file (this doc); no other doc edited — sibling docs (`p3-t3-sliceprediff-1.md`, `p3-t2-fixprep-1.md`, `p3-rd-tree-1.md`, supply docs) get their stamps at bump-landing per seat-time law, never now. No -A/amend/push/kanban. Claims==stat: docs/p3-432-delta-1.md (1 file).
