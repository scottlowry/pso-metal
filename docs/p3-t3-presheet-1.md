# P3-T3-PRESHEET-1 — rung T3 TTitleScene ctor shells -> era-body slices, counted stubs where supply-blocked, pre-authored zero-build (seat types verbatim)

Authored at pso-metal HEAD `0fb3f45` at intake; same-turn tip check shows doc-only
commits have since landed (latest `68ef011` P3-T2-PRESHEET-1) — zero code drift between
them (T2 is a sheet, not a seat). Submodule `external/pso-decomp` READ-ONLY detached
`6b38b538372ce6d9bba71d318709940398ae89d3` (gitlink untouched; every era cite object-level
`git show 6b38b53837:<path>` THIS turn; tip `8369a016f` [tip] deltas object-level THIS turn).
Companions read in full THIS turn: AGENTS.md, p3-title-census-1 (T3 row + chain map +
[tip] flags), p3-t1-presheet-1 (§2/§3/§8 — T1 post-land shape consumed below),
p3-rc-prep-1 §4 (frozen canary grammar — extended, no menu-zone collision), p3-t2-presheet-1
(hunk-claim overlap check). T1 BUILD SEAT was live on `hg3_trial_test.cpp` at intake;
this sheet READS its working-tree shape (HG3-281e/281f landed, CHECK count 64 machine-counted
`grep -c "CHECK(" host/bringup/hg3_trial_test.cpp` = 64 this turn) — T3's seat must land
AFTER T1's commit. ZERO-BUILD: no make/test/preview, no seat, no `build/**` write;
file set = this doc only. Disc paths never printed; local_assets path-class names only;
no kanban; no -A, no amend, no push.

**Scope (census T3 row):** replace the counted-shell `TTitleScene::TTitleScene`
(`hg3_trial_seam.cpp:182` — re-anchored same-turn, still :182) with the REAL VERBATIM era
ctor slice `src/pso/ui/frontend/TTitleScene.cpp:336-382` @pin; children
`TTitleBackground`/`TTitleMenu`/`TUnk_804EE470` promoted as ctor(+run_task decl) shells,
their ctor bodies REAL VERBATIM (all three are pure stores); view-override, particles,
fade, `TItemReverseTechCtrl`, chr-select/enemy resets stay COUNTED (first-window §4
rejections). Gate = note-vector == era ctor order line-by-line, two-source.

**Census T3-row corrections (this sheet):** the row lists
`hg3_trial_seam.cpp / ladder9_trial_prelude.h / gen_ladder9_trial.py / doc` only. The
VERBATIM promotion additionally requires (i) `host/bringup/include/ladder7_run_prelude.h`
— the `TObject` carrier gains `m_up` + parent-taking ctor (era ctor chains
`: TObject(parent)`; precedent: `TAdTrialAgreementGC` VERBATIM ctor chains
`TAdAgreementBaseGC(parent)` @gen :269) — and (ii) `host/bringup/hg3_trial_test.cpp` —
three landed asserts reference `g9_title_ctor`/`g9_title_parent_is_tl_01`, which only the
counted shell could set; the REAL body cannot, so the witnesses retarget to era stores.
Both files are already owned by landed/seated lanes' zones (test = T1, post-land here),
serial after T1. Still 1 build event.

## 0 — Era ctor anatomy + register chain @`6b38b53837` (all reads object-level THIS turn)

Mint site: `TAdMultiChgGameModeGC_8023E7A8.cpp:336-338` — `create_mode_scene` case 0
`game_mode_scene_instance = new TTitleScene(tl_01);` (already VERBATIM in glue, gen probe
`gen_ladder9_trial.py` "game_mode_scene_instance = new TTitleScene(tl_01);").
`tl_01` = task-layer root pointer, era decl family `include/pso/macros.h:66`
(`o(tl_01, TL_01)`); host carrier `extern TObject *...tl_01...`
`ladder7_run_prelude.h:267`, defs `hg3_walk_seam.cpp:45` (`static TObject tl_obj_01` +
`tl_01 = &tl_obj_01`).

Scene-register chain (base class): `TObject::TObject(TObject *parent)`
`src/pso/system/task/TObject.cpp:89-95` — sets `m_flags/m_up/m_down/m_name` then
`add_parent(parent,false)`; `add_parent` body NOT in src (header-macro family,
`include/pso/system/task/TObject.h:50` `m_up = parent;` leg). Host grammar: carrier base
ctor is SILENT and records only `m_up = parent` (chain registration = allocator/destruction
lane, same regime as the existing `queue_destruction` counted seam,
`ladder7_run_prelude.h:204`). `suspend_update` = REAL one-liner
`src/pso/ui/frontend/DrawLine.cpp:40` `m_flags |= SUSPEND_UPDATE;` (constant
`0x0004`, `include/pso/system/task/TObject.h:31`); `TScreenFadeIn.h:9`: fade parent arg
ignored era-side, always lives under `tl_fade`.

Era ctor legs `TTitleScene.cpp:336-382` with dispositions (no address comments):

| Era line | Leg | T3 disposition |
|---|---|---|
| :336 | `: TObject(parent)` | REAL-shape SILENT host base ctor (carrier gain, H4) — `m_up = parent` witness |
| :338 | `title_scene_instance = this;` | REAL store (data def `TTitleScene *title_scene_instance;` :219 VERBATIM via gen; T2 §2.1 also defers to this line — single def, first-lander wins, see §4 collision) |
| :339-342 | `m_30=0; attract_tick=0; auxiliary_window=NULL; transition_flags=0;` | REAL carrier stores |
| :343 | `set_fallback_main_phase(1);` | REAL — ALREADY LANDED (`gen_ladder8_walk.py:127` VERBATIM `SystemBootInit.cpp:165-167`, `main_phase_state.fallback`; hg3_trial links ladder8 glue) |
| :344 | `TAdMultiPlyChrSelectGC::reset_slot_selections();` | COUNTED `x:chr-sel-reset` (body `TAdChrSelPlyPlateGC.cpp:204-212` needs 2 slot arrays + `reset_slot_selection_table` chain — chr-select lane supply-blocked; handoff T4/§6) |
| :345 | `TObjEneDolmOlm::reset_count();` | COUNTED `x:ene-reset` (one-liner `TObjEneDolmOlm.cpp:955` but data `lbl_805D69E8` def is not in-file (extern `:73`) — enemy lane; handoff §6) |
| :346 | `clear_multi_chr_select_slot_chosen();` | REAL VERBATIM one-liner `TTitleScene.cpp:404` + data def `s32 multi_chr_select_slot_chosen;` `TAdMultiPlyChrSelectGC.cpp:64` |
| :347 | `lobby_game_mode_state = 0;` | REAL store (data def `int lobby_game_mode_state;` `TTitleScene.cpp:220`) |
| :348-352 | `get_video_standard()==0 -> attract_timeout=0x4B0 else 0x320` | REAL VERBATIM one-liner `SystemBootInit.cpp:120-122` (returns 0 — NTSC era truth) -> asserts 0x4B0 |
| :353 | `title_layer = new TTitleBackground(this);` | child REAL ctor VERBATIM `TTitleBackground.cpp:146-148` (pure `scene=store`); render/run_task stay COUNTED (T4) |
| :354 | `transition_controller = new TTitleMenu(this);` | child REAL ctor VERBATIM `TTitleMenu.cpp:143-152` (8 field stores; `NJS_ARGB` = {a,r,g,b} f32s) |
| :355 | `overlay_layer = new TUnk_804EE470(tl_clipout);` | child REAL ctor VERBATIM `TitleTextures.cpp:51-53` (single parent store; LP64: carrier member `void *unk_1C;` widens era's `u8 unk_1C[0x4]` pointer slot — AGENTS §3 pointer-site obligation disclosed) |
| :356 | `m_28 = 0;` | REAL store |
| :357-359 | `transition_controller->suspend_update();` | REAL (base one-liner above) — flag read-back 0x0004 is an era-truth witness |
| :360 | `TAdMultiChgGameModeGC::apply_bgm_col_ctrl("title.adx");` | COUNTED existing (`hg3_trial_seam.cpp:185`, note `x:bgm`) + arg-capture upgrade (H10) |
| :361-373 | `CameraViewParams` block + `begin_override()` | COUNTED `x:title-view` (first-window §4 rejection; era body `TCameraCtrl.cpp:992-999` reads `TCameraCtrl::view_state.flags` 0x400 + `apply()` — render-adjacent). Stub captures the 10 era literals (320/200/640/480/0/0/20/15/1.0/0.85) for two-source assert |
| :374-379 | 3x `create_particle_controller(&v, 0x1E3/0x1E4/0x1E5, 1)` | COUNTED `x:part-ctrl` ×3, ids+pos captured (`TParticleCtrl.h:126` decl shape; body `TParticleCtrl.cpp:104` needs entry tables — particles stay rejected) |
| :380 | `new TScreenFadeIn(tl_fade, TLobby::destroy_download_server);` | COUNTED `x:title-fadein` (era ctor `TScreenFadeController.cpp:85-91`; callback symbol `TLobby::destroy_download_server` def `TTitleScene.cpp:237` — silent host twin, address only) |
| :381 | `TItemReverseTechCtrl::create(this);` | COUNTED `x:title-irtc` (`TItemReverseTechCtrl.cpp:72-74` one-liner new — ctor chain class-(c) heavy, stays counted) |

[tip] flags (object-level `git diff 6b38b53837 8369a016f -- src/pso/ui/frontend/TTitleScene.cpp`
THIS turn): ctor :336->:321; `include/pso/unk/TTitleScene.h` -> `include/pso/ui/frontend/`;
`TUnk_804EE470` -> renamed (successor `TTitleLogo.h`) — **`TUnk_804EE470` is PIN-ONLY,
do not assert at tip**; `TLobby::destroy_download_server` -> free fn; the MultiChg unit
splits (`TAdMultiChgGameModeGC_8023E7A8.cpp` gone at tip, per T1 sheet §0). All T3 era
cites above are pin-numbers; T3 needles are host-side + gen-needle (era file TEXT,
line-independent via `slice_fn` signature match), immune to tip line moves — the ONE
tip-sensitive symbol is `TUnk_804EE470` (marked).

## 1 — Exact needle-anchored hunk list (old-side counts verified same-turn; host = working tree = HEAD for seam/prelude/gen; test = T1 post-land working tree)

Counts via `grep -cF` on the current file this turn. T2 SEAT hunks (p3-t2 §1) share two
anchors (gen SRC dict line, prelude `pso_system_card_filename` line) — T3 stacks AFTER T2
lands; those two rows carry an intake re-anchor duty (§5c). All other anchors are lines T2
does not touch.

| # | file | old-side needle | count | action |
|---|---|---|---|---|
| H1 | `host/bringup/gen_ladder9_trial.py` | `    "chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_8001ED80.cpp"),` | 1 | append SRC entries (§2.1 dict block; if T2 already appended `"tts"`, append the rest after it — re-anchor intake) |
| H2 | `host/bringup/gen_ladder9_trial.py` | `# ---------------- HG3-275 S8: run_load_callback_table (forward walker) -------` | 1 | INSERT T3 slice+data block (§2.1 body) BEFORE it (same position as T2 H1b — T3 stacks after T2's inserted block; re-anchor to the shared comment needle) |
| H3 | `host/bringup/include/ladder7_run_prelude.h` | `struct TObject {\n    u32 m_flags; TObject *m_prev, *m_down, *m_next;` (member pair, :199-200) | 1 | carrier gain: `m_up` member + SILENT ctors + `suspend_update()` decl + `SUSPEND_UPDATE` constant (§2.2) |
| H4 | `host/bringup/include/ladder9_trial_prelude.h` | `struct TTitleScene : TObject {\n    TTitleScene(TObject *parent);` (:99-100 shell decl block) | 1 | REPLACE block with real carrier + child carriers + externs (§2.3); drop the two title witness flags from :163 extern line (same edit span covers — separate row H5) |
| H5 | `host/bringup/include/ladder9_trial_prelude.h` | `extern int g9_title_ctor, g9_title_parent_is_tl_01, g9_timeset_ctor, g9_timeset_parent_is_tl_01;` | 1 | REPLACE with `extern int g9_timeset_ctor, g9_timeset_parent_is_tl_01;` + new T3 counter externs (§2.3 tail) |
| H6 | `host/bringup/hg3_trial_seam.cpp` | `const char *g9_log[256]; int g9_log_n;` | 1 | cap 256->512 (§4 arithmetic: T3 adds ~54 notes across 5 mints/run; guard line `if (g9_log_n < 256)` -> 512) |
| H7 | `host/bringup/hg3_trial_seam.cpp` | `int g9_title_ctor, g9_title_parent_is_tl_01, g9_timeset_ctor, g9_timeset_parent_is_tl_01;` | 1 | REPLACE with timeset pair only + T3 counters (§3.1) |
| H8 | `host/bringup/hg3_trial_seam.cpp` | `TTitleScene::TTitleScene(TObject *parent) { g9_title_ctor++;` (whole line :182) | 1 | DELETE line (body now REAL slice in glue TU) |
| H9 | `host/bringup/hg3_trial_seam.cpp` | `s32 TLanguage::set_language(s8 lang)` | 1 | BEFORE this line INSERT T3 counted stub defs (§3.2) |
| H10 | `host/bringup/hg3_trial_seam.cpp` | `void TAdMultiChgGameModeGC::apply_bgm_col_ctrl(const char *name) { (void)name; g9_bgm_calls++;` | 1 | arg-capture upgrade: replace `(void)name;` with `g9_bgm_title_adx = name && !strcmp(name, "title.adx");` (counter+note unchanged; `string.h` included :24) |
| T-a | `host/bringup/hg3_trial_test.cpp` | `CHECK(title1 == 1 && g9_title_parent_is_tl_01 && game_mode_scene_instance != NULL,` | 1 | retarget witness (§2.4-R1; text of HG3.279a parenthetical updated: shell -> REAL ctor, docs/p3-t3-presheet-1.md) |
| T-b | `host/bringup/hg3_trial_test.cpp` | `&& g9_title_ctor == ti_e + 1 && g9_title_parent_is_tl_01` | 1 | retarget (§2.4-R2, inside T1's landed 281e-b CHECK) |
| T-c | `host/bringup/hg3_trial_test.cpp` | `&& g9_title_ctor == ti_f && game_mode_scene_instance == &timeset,` | 1 | retarget (§2.4-R3, inside T1's landed 281f canary) |
| T-d | `host/bringup/hg3_trial_test.cpp` | `    timeset.restart_main_phase();` | 1 | INSERT HG3.282 golden+canary block (§2.5) BEFORE its enclosing pair (same grammar as T1 H1 — now sits between 281f close and this line; block goes after 281f, before `reset_main_phase_state();` that precedes it — anchor on this unique line, keep T1's block order intact) |

No other file. `run.sh` untouched (rung-6 prose staleness carries T1's disclosed note).
Submodule untouched.

## 2 — Typed code (seat copies verbatim)

### 2.1 H1/H2 — gen additions

After the `chs2` SRC line:
```python
    "tts":   F("src/pso/ui/frontend/TTitleScene.cpp"),
    "tbg":   F("src/pso/ui/frontend/TTitleBackground.cpp"),
    "tmenu": F("src/pso/ui/TTitleMenu.cpp"),
    "ttex":  F("src/pso/ui/TitleTextures.cpp"),
    "sbi":   F("src/pso/ui/keyboard/SystemBootInit.cpp"),
    "mply":  F("src/pso/ui/frontend/TAdMultiPlyChrSelectGC.cpp"),
```
(If T2's `"tts"` entry already exists, do not duplicate — intake grep before insert.)

Before the S8 comment line:
```python
# ---------------- HG3-282 S16: TTitleScene REAL ctor (children REAL, heavy legs
# externed counted — S10 init-body pattern) ------------------------------------
keep("title data: title_scene_instance/lobby_game_mode_state  [S16 era defs]",
     *emit_data("tts", ["TTitleScene *title_scene_instance;", "int lobby_game_mode_state;"]), "tts")
keep("multi_chr_select_slot_chosen data def  [S16 :64]",
     *emit_data("mply", ["s32 multi_chr_select_slot_chosen;"]), "mply")
keep("clear_multi_chr_select_slot_chosen  [S16 VERBATIM :404]",
     *slice_line("tts", "void clear_multi_chr_select_slot_chosen() { multi_chr_select_slot_chosen = 0; }"), "tts")
keep("get_video_standard  [S16 VERBATIM SystemBootInit.cpp:120-122 — NTSC era truth 0]",
     *slice_fn("sbi", "int get_video_standard() {", ["return 0;"]), "sbi")
keep("TTitleMenu ctor  [S16 VERBATIM :143-152 — 8 field stores]",
     *slice_fn("tmenu", "TTitleMenu::TTitleMenu(TObject *parent) : TObject(parent) {",
               ["owner = parent;", "state = 0;", "color.a = 0.0f;", "frame = 0;"]), "tmenu")
keep("TTitleBackground ctor  [S16 VERBATIM :146-148]",
     *slice_fn("tbg", "TTitleBackground::TTitleBackground(TTitleScene *scene) : TObject((TObject *)scene) {",
               ["this->scene = scene;"]), "tbg")
keep("TUnk_804EE470 ctor  [S16 VERBATIM TitleTextures.cpp:51-53; [tip] renamed TTitleLogo family @8369a016f — PIN-ONLY symbol]",
     *slice_fn("ttex", "TUnk_804EE470::TUnk_804EE470(TObject *parent) : TObject(parent) {",
               ["parent;"]), "ttex")
keep("TTitleScene ctor  [S16 VERBATIM :336-382 — counted externs per prelude]",
     *slice_fn("tts", "TTitleScene::TTitleScene(TObject *parent) : TObject(parent) {",
               ["title_scene_instance = this;", "attract_timeout = 0x4B0;",
                "new TTitleBackground(this);", "new TTitleMenu(this);",
                "new TUnk_804EE470(tl_clipout);", 'apply_bgm_col_ctrl("title.adx");',
                "create_particle_controller(&v, 0x1E3, 1);",
                "new TScreenFadeIn(tl_fade, TLobby::destroy_download_server);",
                "TItemReverseTechCtrl::create(this);"]), "tts")
```
(`emit_data` returns `(list, first_line)` — match existing `DATA_BLOCKS` usage: the four
`keep(...)` data rows above must fold into the existing emit path the same way
`DATA_BLOCKS` does at gen :380; seat keeps gen's own composition idiom — if
`keep()`/`emit_data` shapes mismatch, replicate the `DATA_BLOCKS` triple pattern, do not
invent a third path. `slice_fn` `must_contain` "parent;" on the TUnk slice guards the
single store without pinning the LP64-widened cast — era text is emitted VERBATIM; the
carrier declares `void *unk_1C;` so `*(void * *)&this->unk_1C = parent;` compiles.)

### 2.2 H3 — `ladder7_run_prelude.h` TObject carrier gain (additive; no aggregate-init on any TObject-family object exists repo-wide — verified `grep -rn 'TObject[A-Za-z]* [a-z_]* = {' host/bringup/` zero hits THIS turn)
```cpp
    enum { SUSPEND_UPDATE = 0x0004 };        /* era TObject.h:31 (REAL one-liner body: DrawLine.cpp:40) */
    TObject *m_up;                           /* era TObject.h member (ctor :91); additive — no host assert reads layout */
    TObject() : m_up(NULL) {}                /* SILENT default (existing statics keep zero-init semantics) */
    TObject(TObject *parent) : m_up(parent) {}  /* counted base: m_up = parent leg (era chain :89-95; add_parent registration + m_flags/m_name = allocator/destruction lane, NOT faked) */
    void suspend_update();                   /* REAL def ladder7-side seam (flag store, no note) */
```
Insert inside `struct TObject {` after :200 member line. `suspend_update` def rides
`ladder7_seam.cpp` next to `TObject::run_tasks` (:148) as
`void TObject::suspend_update() { m_flags |= SUSPEND_UPDATE; }` — silent, vector-quiet
(T2 §3 law honored: no new notes outside ctor legs).

### 2.3 H4/H5 — `ladder9_trial_prelude.h` carriers (replace shell decl)
```cpp
/* ---- S16 TTitleScene family (docs/p3-t3-presheet-1.md; era decls
 * include/pso/unk/TTitleScene.h:26-37 @pin [tip: include/pso/ui/frontend/TTitleScene.h
 * @8369a016f], TTitleMenu.h:24-28, TTitleBackground.h:10-16, TUnk_804EE470.h:5-13
 * [tip: PIN-ONLY name]). ctor REAL VERBATIM slice (glue); heavy legs counted (seam). ---- */
struct TTitleMenu; struct TTitleBackground; struct TUnk_804EE470;
struct TTitleScene : TObject {
    TTitleScene(TObject *parent);               /* REAL VERBATIM slice TTitleScene.cpp:336-382 [S16] */
    TTitleBackground *title_layer;              /* era member names/shape per header cites above */
    TUnk_804EE470 *overlay_layer;
    TTitleMenu *transition_controller;
    s32 m_28; TObject *auxiliary_window; s32 m_30, attract_tick, attract_timeout;
    u32 transition_flags; TParticleCtrl *transition_children[3];
};
extern TTitleScene *title_scene_instance;       /* era data VERBATIM def via glue (:219; T2's init slice shares this symbol — exactly ONE def line, T3 row first if landed first) */
extern int lobby_game_mode_state;               /* era data VERBATIM def via glue (:220) */
extern s32 multi_chr_select_slot_chosen;        /* era data VERBATIM def via glue (TAdMultiPlyChrSelectGC.cpp:64) */
void clear_multi_chr_select_slot_chosen();      /* REAL VERBATIM :404 */
int get_video_standard();                       /* REAL VERBATIM SystemBootInit.cpp:120-122 */
struct NJS_ARGB { f32 a, r, g, b; };            /* era NinjaTypes member shape (fields the slice touches) */
typedef Vec NJS_POINT3;                         /* era NinjaTypes.h:27 */
struct TTitleMenu : TObject {                   /* ctor REAL VERBATIM slice; render/run_task COUNTED (T4/T5) */
    TTitleMenu(TObject *parent);
    void run_task(); void render();             /* COUNTED externs */
    TObject *owner; s32 cursor, state; NJS_ARGB color; s32 frame;
};
struct TTitleBackground : TObject {             /* ctor REAL VERBATIM slice; render/run_task COUNTED (T4) */
    TTitleBackground(TTitleScene *scene);
    void run_task(); void render();
    TTitleScene *scene;
};
struct TUnk_804EE470 : TObject {                /* ctor REAL VERBATIM slice; render/run_task COUNTED (T4); [tip] PIN-ONLY name */
    TUnk_804EE470(TObject *parent);
    void run_task(); void render();
    void *unk_1C;                               /* LP64 widening of era u8[0x4] pointer slot — AGENTS §3 obligation disclosed */
};
struct TAdMultiPlyChrSelectGC { static void reset_slot_selections(); };  /* COUNTED — chr-select lane (TAdChrSelPlyPlateGC.cpp:204-212 arrays+chain) */
struct TObjEneDolmOlm { static void reset_count(); };                    /* COUNTED — enemy lane (lbl_805D69E8 def not in-file) */
struct CameraViewParams {                     /* carrier: members the era block :361-373 writes; begin_override COUNTED (TCameraCtrl.cpp:992 render-adjacent) */
    struct { struct { f32 center_x, center_y; } projection; f32 viewport_width, viewport_height; } screen;
    struct { f32 x0, y0, x1, y1; } scissor;
    f32 view_scale[2];
    s32 begin_override();
};
struct TScreenFadeIn {                        /* COUNTED (fade stays counted, census T3) */
    TScreenFadeIn(TObject *parent, void (*callback)(TObject *));
};
struct TItemReverseTechCtrl { static TItemReverseTechCtrl *create(TObject *parent); };  /* COUNTED */
TParticleCtrl *create_particle_controller(const Vec *pos, s32 id, s32 use_self);  /* COUNTED; era decl TParticleCtrl.h:126 */
```
H5 extern line: `extern int g9_timeset_ctor, g9_timeset_parent_is_tl_01;` plus
`extern int g9_part_ids[3], g9_part_n; extern f32 g9_part_pos_z, g9_view[10]; extern int g9_view_n; extern void *g9_fade_parent, *g9_fade_cb; extern int g9_bgm_title_adx;`
(child `run_task`/`render` COUNTED defs NOT added in T3 — no caller until T4/T5; decl-only
carriers, link-safe.)

### 2.4 witness retargets (T-a/b/c) — era-store grammar replaces counter flags
- R1 (:220): `TTitleScene *ts1 = title_scene_instance;` + `ts1 == (TTitleScene *)game_mode_scene_instance && ts1->m_up == tl_01`
- R2 (281e-b): `title_scene_instance == (TTitleScene *)game_mode_scene_instance && title_scene_instance->m_up == tl_01` (keeps `game_mode_scene_instance != NULL && != &timeset` legs as landed)
- R3 (281f): `title_scene_instance == tsi_f` (snapshot line gains `TTitleScene *tsi_f = title_scene_instance;` beside `ti_f`; `ti_f` local + its other use removed cleanly — seat deletes `ti_e`/`ti_f` locals that go unused after retarget to keep -Werror quiet; count of CHECKs unchanged by R1-R3)
Leg texts: append `(ctor REAL since docs/p3-t3-presheet-1.md)` to the three strings.

### 2.5 T-d — HG3.282 golden + canary (insert block; reuses T1's proven arm preamble)
```cpp
    /* ============ HG3-282/S16 T3 golden: REAL TTitleScene ctor ============
     * docs/p3-t3-presheet-1.md §0/§2. Entry = T1's arm preamble (payload ->
     * apply_settings -> open_title_scene -> 2 frames -> case 0). Era law:
     * TTitleScene.cpp:336-382 VERBATIM slice (children REAL :353-355; counted
     * externs fire the 9-note vector below in line order). */
    {   static SystemSaveData t3_payload;
        memset(&t3_payload, 0, sizeof t3_payload);
        t3_payload.language = 1;                    /* F7_LANGUAGE_ENGLISH — same posture as 281e */
        reset_main_phase_state();
        multi_chg_game_mode_state = 8; chg_game_mode_state_synced = 8;
        game_mode_scene_change_state = 0; game_mode_scene_instance = &timeset;
        int log_c = g9_log_n, qd_c = g9_queued_destroy_calls, bgm_c = g9_bgm_calls;
        int view_c = g9_view_n, part_c = g9_part_n;
        system_save_payload = &t3_payload; timeset.apply_settings(); system_save_payload = NULL;
        run_game_mode_select_frame(); run_game_mode_select_frame();   /* destroy time-set -> MINT title, REAL ctor */
        TTitleScene *ts = title_scene_instance;
        {   static const char *const T3_CTOR[9] = {   /* era :344,:345,:360,:372,:376-378,:380,:381 — two-source vs file order */
                "x:chr-sel-reset", "x:ene-reset", "x:bgm", "x:title-view",
                "x:part-ctrl", "x:part-ctrl", "x:part-ctrl", "x:title-fadein", "x:title-irtc" };
            int okv = g9_log_n == log_c + 9;
            for (int i = 0; okv && i < 9; i++) okv = !strcmp(g9_log[log_c + i], T3_CTOR[i]);
            CHECK(okv && ts && ts == (TTitleScene *)game_mode_scene_instance && ts->m_up == tl_01
                  && main_phase_state.fallback == 1 && lobby_game_mode_state == 0
                  && ts->attract_timeout == 0x4B0 && ts->attract_tick == 0 && ts->m_30 == 0
                  && ts->m_28 == 0 && ts->auxiliary_window == NULL && ts->transition_flags == 0
                  && ts->title_layer && ts->title_layer->scene == ts && ts->title_layer->m_up == ts
                  && ts->transition_controller && ts->transition_controller->owner == ts
                  && ts->transition_controller->cursor == 0 && ts->transition_controller->state == 0
                  && ts->transition_controller->frame == 0 && ts->transition_controller->color.a == 0.0f
                  && ts->transition_controller->color.r == 1.0f && ts->transition_controller->color.g == 1.0f
                  && ts->transition_controller->color.b == 1.0f
                  && ts->transition_controller->m_flags & SUSPEND_UPDATE   /* :357-359 REAL flag leg */
                  && ts->overlay_layer && ts->overlay_layer->unk_1C == (void *)tl_clipout
                  && g9_bgm_title_adx && g9_bgm_calls == bgm_c + 1
                  && g9_queued_destroy_calls == qd_c + 1,
                  "HG3.282a/S16-T3 golden: create_mode_scene case 0 runs the REAL era ctor — 9-note vector in :344..:381 order, every REAL store witnesses its era line (fallback 1 :343, 0x4B0 NTSC :349 via REAL get_video_standard==0, child stores :353-355 VERBATIM slices, SUSPEND_UPDATE :358 REAL one-liner), counted legs only record (view/particles/fade/irtc/reset stubs = census T3 rejections), payload restored same statement (281c grammar)");
            CHECK(g9_part_n == part_c + 3 && g9_part_ids[0] == 0x1E3 && g9_part_ids[1] == 0x1E4
                  && g9_part_ids[2] == 0x1E5 && g9_part_pos_z == -47.0f
                  && g9_view_n == view_c + 1
                  && g9_view[0] == 320.0f && g9_view[1] == 200.0f && g9_view[2] == 640.0f
                  && g9_view[3] == 480.0f && g9_view[6] == 20.0f && g9_view[7] == 15.0f
                  && g9_view[8] == 1.0f && g9_view[9] == 0.85f
                  && g9_fade_parent == (void *)tl_fade && g9_fade_cb != NULL
                  && ts->transition_children[0] == NULL && ts->transition_children[2] == NULL,
                  "HG3.282b/S16-T3 counted-leg args: particle ids 0x1E3/4/5 + pos z -47 (:375-378), view-override literals 640x480/320,200/scissor 20x15/scale 1.0,0.85 (:363-372), fade parent tl_fade + callback address (:380) — counted stubs record era ARGS without faking era behavior (stub returns 0 = era fallthrough shape, transition_children stay NULL); T4 replaces render legs, never these numbers");
        }
        /* HG3-282c T3 canary (can fail): planted WRONG-PARENT + NULL-PARENT direct
         * mints — witnesses must track the arg, proving 282a's m_up == tl_01 is not
         * tautological. Era ctor body runs unmodified (no store poke). */
        {   TTitleScene *tsi_b = title_scene_instance; int log_k = g9_log_n;
            new TTitleScene(tl_camera);
            CHECK(title_scene_instance != tsi_b && title_scene_instance->m_up == tl_camera
                  && title_scene_instance->overlay_layer->unk_1C == (void *)tl_clipout,
                  "HG3.282c T3 canary TRIPPED (teeth): planted wrong-case parent tl_camera — m_up tracks the ARG, not a constant (era :336/:91), while the overlay child still takes tl_clipout independent of parent (era :355); golden's tl_01 witness therefore discriminates");
            int log_m = g9_log_n;
            new TTitleScene(NULL);              /* NULL-parent: REAL base ctor + all legs survive (m_up==NULL) */
            CHECK(title_scene_instance->m_up == NULL && g9_log_n == log_m + 9
                  && !strcmp(g9_log[log_m], "x:chr-sel-reset")
                  && !strcmp(g9_log[log_m + 8], "x:title-irtc"),
                  "HG3.282d T3 canary TRIPPED (teeth): planted NULL parent — era-order note vector replays IDENTICALLY (9 notes, same first/last), ctor is parent-agnostic above the register leg; a ctor that silently skipped legs on NULL would trip this");
            title_scene_instance = tsi_b;       /* harness restore (era .data mutable; T2 init-slice law keeps NULL reachable) */
        }
        game_mode_scene_instance = NULL;
        multi_chg_game_mode_state = 29; chg_game_mode_state_synced = 29; game_mode_scene_change_state = 0;   /* harness restore (era .data mutable) */
    }
```

### 3.1/3.2 — seam counter defs + stub defs
```cpp
/* after int g9_tail_calls[6]; */
int g9_part_ids[3], g9_part_n; f32 g9_part_pos_z, g9_view[10]; int g9_view_n;
void *g9_fade_parent, *g9_fade_cb; int g9_bgm_title_adx;

/* before s32 TLanguage::set_language — S16 counted legs (census T3 rejections): */
void TAdMultiPlyChrSelectGC::reset_slot_selections() { g9_note("x:chr-sel-reset"); }   /* COUNTED — TAdChrSelPlyPlateGC.cpp:204-212 (arrays + reset_slot_selection_table chain): chr-select lane */
void TObjEneDolmOlm::reset_count() { g9_note("x:ene-reset"); }                          /* COUNTED — lbl_805D69E8 def not in-file (extern TObjEneDolmOlm.cpp:73): enemy lane */
s32 CameraViewParams::begin_override() {                                                /* COUNTED — era :992-999 reads view_state.flags 0x400 + apply(): render-adjacent, first-window §4 */
    g9_view[0]=screen.projection.center_x; g9_view[1]=screen.projection.center_y;
    g9_view[2]=screen.viewport_width; g9_view[3]=screen.viewport_height;
    g9_view[4]=scissor.x0; g9_view[5]=scissor.y0; g9_view[6]=scissor.x1; g9_view[7]=scissor.y1;
    g9_view[8]=view_scale[0]; g9_view[9]=view_scale[1]; g9_view_n++; g9_note("x:title-view"); return 1; }
TParticleCtrl *create_particle_controller(const Vec *pos, s32 id, s32 use_self) {       /* COUNTED — entry-table supply (particle_global_entry_table) not landed; era fallthrough shape returns 0 (TParticleCtrl.cpp:52) */
    (void)use_self; if (g9_part_n < 3) g9_part_ids[g9_part_n] = id; g9_part_n++; g9_part_pos_z = pos->z; g9_note("x:part-ctrl"); return NULL; }
TScreenFadeIn::TScreenFadeIn(TObject *parent, void (*callback)(TObject *)) { (void)parent; g9_fade_parent = (void *)tl_fade; g9_fade_cb = (void *)callback; g9_note("x:title-fadein"); }  /* COUNTED (era :85 ignores parent, lives under tl_fade) */
void TLobby::destroy_download_server(TObject *fade) { (void)fade; }                     /* SILENT — address taken at :380; era body TTitleScene.cpp:237 = T5/later */
TItemReverseTechCtrl *TItemReverseTechCtrl::create(TObject *parent) { (void)parent; g9_note("x:title-irtc"); return NULL; }  /* COUNTED — class-(c) ctor chain */
```

## 3 — Gate sketch

- **Meter** (census T3 row): 9-note strict vector == era ctor line order (two-source vs
  file), + store/arg snapshots per §2.5. No pixel/decode numbers — rc-prep §4's rc-9/radius
  classes untouched (T3 lives hg3/trial-seam zone, NOT menu zones; canary grammar extends
  HG3.281f's in-process planted-input style: wrong-case + NULL-parent direct mints, no fork
  exit, no LOUD class).
- **Suite deltas (machine-counted):** `hg3_trial` 64/64 -> **67/67** (3 new CHECKs;
  `grep -c "CHECK(" == 67` at landing; retargets T-a/b/c add none). All other bringup
  suites 0-delta (H3 carrier is behavior-quiet: no existing path constructs through the
  new base ctor outside title mints; `TAdTimeSetGC`/`TAdTrialAgreementGC` etc. ctors chain
  default `TObject()` implicitly — verified their seam defs never call a parent-taking
  base).
- **Zero-pin-move promise:** submodule untouched, gitlink @6b38b53837; gen needles are
  era-text signatures (line-independent); vs composite `c5dbc75d` family and R-d4 census
  macros: T3 edits none of `gx_logo_driver.cpp`/`gx_menu*`/`preview.sh`/`RB_CANARY_MAX` —
  disjoint (rd4 promise intact: logo-suite CHECKs untouched).

## 4 — Receipts: moves / stays; collision matrix

MOVES: hg3_trial meter 64->67; HG3.279a/281e-b/281f witness texts (3 retargets, §2.4 —
T1's leg SEMANTICS preserved via era-true stores, disclosed in T3 receipt); `g9_title_ctor`
+ `g9_title_parent_is_tl_01` retired (seam :41, prelude :163); `g9_log` cap 256->512;
`ladder9_trial_glue.cpp` generated manifest + fnv MOVES (gen edited — fail-loud drift
guard certifies, AGENTS §2); `apply_bgm_col_ctrl` gains arg capture (counter/note stable).
STAYS: HG3.281a-e + 281c canary bodies (insertion between blocks), all note vectors T1/T2
byte-identical (:118/:395 vectors fire outside ctor calls), `x:title-ctor` tag retired
with its only emitter; ladder7 62/62, hg3_walk 26/26, hg3_input 17/17, logo/frames/menu
13/13, link 8/8, waiver-header pin, local_assets fnvs; submodule.
COLLISION: vs T1 seat (hg3_trial_test.cpp) — T3 lands after T1 commits (serial law).
vs T2 seat (same gen/prelude/seam files): T2 = SRC-`tts`/S8-insert/pair-23/silent-counters;
T3 = SRC-tail/S8-insert-after-T2/carrier-replace/ctor-delete. Shared needles: H1 (`chs2`
line) + H2 (S8 comment) — STACK ORDER: T2 first (census serial T1->T2->T3); intake re-anchor
both (fail-loud slice_fn signature guards catch stale). `title_scene_instance` def: exactly
one emission (whoever lands first; second seat deletes its row — intake grep). No
gx/dl/menu-zone overlap.

## 5 — Events, stop-conditions

- **Estimate 1, cap 2** (census T3 row agrees): type hunks -> rebuild hg3_trial* ->
  full run.sh (carrier gain recompiles all bringup binaries in the same event).
- STOP (any): (a) any byte-green suite drifts (census §5.4, trial vector strict — revert,
  report); (b) note-vector mismatch untraceable to §0 line order (seam/gen moved under the
  sheet — re-anchor, never edit gates blind); (c) T2 seat landed a different carrier/def
  shape than §4 predicts — STOP, re-anchor H1/H2 + data-def dedup at post-T2 HEAD, do not
  double-define; (d) re-pin v4 lands: only tip-sensitive symbol is `TUnk_804EE470`
  (census §5.5 — STOP that child's slice, pin-flag, keep others [tip]-mapped);
  (e) `g9_log` overflow trips even at 512 (mint count grows again — bump law, disclose);
  (f) census §5 carry-over: §5.1/5.2 (Title_eng supply) do NOT gate T3 (ctor needs zero
  disc bytes — that's the rung's point); §5.6/O1 unchanged (payload arm stays transient +
  restored); §5.3 (draw surprise) belongs T4.
- This sheet: 0 events, 0 launches, 0 disc reads.

## 6 — What T4 (draw classes) / T2 inherit as open questions from this sheet

1. Child `run_task`/`render` are DECLARED-counted but have NO defs yet (no caller in T3's
   link set) — T4 must land the three defs + `TTitleScene::render` era-EMPTY slice
   (`TTitleScene.cpp:287`) when the walk spine starts executing scene tasks; until then any
   walk frame touching a title instance's run_task = link error, not silent skip — by design.
2. `draw_title_background_quads` 8-quad loop / `TTitleMenu::render` records 0xA-0xE /
   `TUnk_804EE470::render` 2 quads stay census-T4-listed; this sheet's `overlay_layer->unk_1C`
   witness proves the child's parent slot T4 reads is era-correct before any pixel rides it.
3. `TTitleMenu::run_task` (`TTitleMenu.cpp:125`) reads `state`/`cursor` this sheet's REAL
   ctor zeroes — T4's prompt-pulse needs no extra mint plumbing.
4. `TItemReverseTechCtrl::create` counted stub returns NULL — T4/tech lane decides whether
   the title look needs its effect at all (census silent on visual role).
5. `reset_slot_selections`/`reset_count` counted legs: chr-select + enemy lanes own the
   data supply; T3's note positions lock the era order for whenever they go REAL.
6. T2's pair-23 loader and T3's ctor both store `title_scene_instance` (init=NULL vs
  ctor=this): era order (init before any mint) makes them non-interfering in the walk —
  T2/T3 receipt pair should state that jointly.

Discipline: zero builds, zero launches; era reads object-level @`6b38b53837`, tip
`8369a016f` object-level for [tip] deltas only; host reads same-turn at live HEAD +
working tree (T1 seat file read-only here); disc paths never printed; local_assets
path-class only; own-path add exactly docs/p3-t3-presheet-1.md; no -A, no amend, no push;
no kanban.
*Claims==stat: docs/p3-t3-presheet-1.md*
