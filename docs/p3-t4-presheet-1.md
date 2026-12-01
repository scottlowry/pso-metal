# P3-T4-PRESHEET-1 — title DRAW rung pre-author: per-frame chain anatomy, seat plan, HOLD list, gate sketch (2026-11-30)

Zero-build pre-sheet (card T4). Repo HEAD `1f9856f` same-turn (`git rev-parse`); submodule
`external/pso-decomp` READ-ONLY detached @`6b38b53837` same-turn (`git submodule status`) — v5
(`docs/p3-repin-426-2.md`) is SEAT-READY but NOT landed as of this read. All era cites
`git show 6b38b53837:<path>` object-level THIS turn; tip `8369a016f` twin files read object-level
for the **[post-repin]** deltas in §1.5 only — submodule checkout + gitlink untouched. Companions
read in full THIS turn: AGENTS.md, p3-title-census-1 (rung T4 row + [tip] flags), p3-title-supply-1
(record 0xA geometry, GX_TITLE_* namespace), p3-rd-tree-1 (§1-§2 draw grammar), p3-repin-426-2;
host reads: `host/gx/dl/gx_dl.h`, `gx_menu_dl.h` (full), `gx_dl_metal.m`, `gx_dl.mk`,
`gx_logo_driver.cpp` (plate/SEQ-2 region), `host/gx/preview/preview.sh`, `hg3_trial_seam.cpp`.
Zone disjointness: `docs/p3-t2-presheet-1.md`, `docs/p3-t3-presheet-1.md`,
`docs/p3-a3-impact-1.md` ABSENT at read time (ls same-turn — sibling lanes in flight); this sheet
authors NO supply leg (T2), NO ctor-body seat (T3), NO RGB5A3 law verdict (a3 census lane) — it
references their HOLD dependencies only. Discipline: zero builds, zero launches, zero disc reads;
disc paths never printed; local_assets path-class names only; own-path add exactly this one file;
no -A, no amend, no push; no kanban.

## 1. ERA PER-FRAME DRAW CHAIN once `TTitleScene` is minted @`6b38b53837`

`TTitleScene::render()` is EMPTY (`src/pso/ui/frontend/TTitleScene.cpp:287`); pixels come from the
three ctor children (`TTitleScene.cpp:353-355`: `TTitleBackground`, `TTitleMenu`,
`TUnk_804EE470(tl_clipout)`), driven per frame by the `TObject` render walk
(`TObject::render_nodes` `src/pso/system/task/TObject.cpp:146-153`) in ctor order. All three gate
on `TMainTask::get_render_pass() != 0` (`src/pso/ui/frontend/DrawLine.cpp:42` returns `render_pass`).

### 1.1 Update leg (state feeding the draw)
- `TTitleScene::run_task` `TTitleScene.cpp:289-317` (card probe, attract tick `:301-315`, timeout
  `0x4B0` NTSC `:348-352` region, `dispatch_title_choice`).
- `TTitleMenu::run_task` `src/pso/ui/TTitleMenu.cpp:125-138` → state 0 = `update_title_prompt`
  `:46-55`: start-key flip `:48-52` (`test_pressed_buttons_packed(...,8)` ‖ keyboard mask 4 →
  `play_sound_effect(0x52D01)`, `state=1`); **alpha wave `:53-54`**:
  `wave = 1.0f + sin_table_lookup((s32)(182.04445f * (f32)((frame % 120) * 3)));  color.a = wave / 2.0f;`
  `frame++` `:137`. `sin_table_lookup` = 65536-entry quarter-pair table, 1 unit = 1/65536 turn
  (`include/pso/math/AngleLookup.h:7-19`; def `src/pso/math/SinCosTable.cpp:16` asm; table built
  `src/pso/render/gjSystem.c:233-245`: `angle = (3.14159203f * (f32)j) / 65536.0f`, `j = 2i`).
  Since `182.04445f ≈ 65536/360`, the argument advances 3°/frame → **exactly one sine period per
  120 frames** (2 s at 60 Hz). Census §1 dropped the `/2.0f` — era truth: `alpha = (1+sin)/2 ∈ [0,1]`
  (correction, two-source vs file).
- `TTitleBackground::run_task` `src/pso/ui/frontend/TTitleBackground.cpp:139-141` — `frame++` only.

### 1.2 Background leg — `TTitleBackground::render` `TTitleBackground.cpp:126-137`
Order: `begin_effect_render` → `restore_full_screen_view` → four passes → restore/end:
1. `render_logo_with_default(get_title_texture_list(), 0xD, -1, -150.0f)` `:130` =
   `draw_title_background_quads` (`src/pso/ui/frontend/TitleBackground.cpp:18-41`, def `:59-60`):
   `begin_screen_draw(0)` (OPAQUE mode), 8 quads over `title_background_tiles[8]`
   (`TitleBackground.cpp:43-52`, `{x,y,w,h,tex}`) at `texid = 13 + tile.tex` → textures
   13..20 = `s256_1st_title01..08`; per-quad `set_draw_texture_and_color(texid, -1)`
   (`TTitleScene.cpp:58-79` names) + `draw_textured_quad_at_depth(q, -1.0f/depth)`
   (`TitleBackground.cpp:31-37`) — uv always `(0,0)-(1,1)`.
2. `draw_title_background_pulse(this, -140.0f, frame)` `:131`, def `TTitleBackground.cpp:25-50`:
   fires ONLY when `frame % 300 ∈ [150,170]` (`:29-30`); `set_additive_blend` `:33`; tex `0xC`
   (`f512_mahoujin_b`) with grayscale fade `c = (s32)(255*(1-t))`, `t=(n-150)/20` `:35-36`;
   uv `(0.57421875,0)-(0.82421875,0.25)` `:41-44`; quad grows centered `(320,200)`,
   half-size `0.5·128·4.2t` `:37-40`; `depth -140` → z-word `-140.0f`.
3. `draw_title_background_layer(get_title_texture_list(), 3, -1, -130)` `:132` = same 8-quad loop
   (`TitleBackground.cpp:54-56`, `begin_screen_draw(1)` blended mode) at `texid = 3 + tile.tex`
   → textures 3..10 = `f256_titlealpha01..08`; z-word `-130.0f`.
4. `draw_title_rings(this, -120.0f, frame)` `:133`, def `:73-123`: angle `:79-85`
   (`lobby_global_flags&2 ? frame<<16/450 : (u32)frame<<16/900`, `&1` negates); color
   `calc_pulse_flash_color(0,0x58,0x73,frame,300,150,165,180)` (`:88`; def
   `src/pso/render/render_util.cpp:186-202`: trapezoid `(0,88,115)→(255,255,255)→base` per 300-frame
   period); `set_additive_blend` `:91`; **5 rotated quads** — tex 11 `f512_mahoujin` uv `0..0.83984375²`
   radius 430, tex 12 uv `0..0.34765625²` radius 178, 3 orbitals uv `(0.349609375,0)+0.203125²`
   radius 104 at offsets `{(-137,-79),(137,-79),(0,156)}` around center `(320,220)` (`:16-17`)
   — corners computed CPU-side by `rotate_title_background_quad` `:55-70` +
   `draw_rotated_quad` (`src/pso/ui/window/TWindowSubStatusDisp_803DEE6C.cpp:67-118`:
   `GXBegin(0x80, fmt4, 4)` + POS/CLR/TEX FIFO words — **same wire as
   `draw_textured_quad_at_depth`, no LINES GP, no vertex-transform beyond CPU math** → census
   stop-3 resolves NONE for rings).

### 1.3 Menu leg — `TTitleMenu::render` `TTitleMenu.cpp:81-123` (state 0 = PRESS START)
`begin_effect_render` + `restore_full_screen_view` `:86-87`; save `model_render_flags` `:88` +
`copy_argb(&saved, &model_material_color)` `:89`. State 0 `:90-95`: `model_render_flags |= 0x10`
`:91`; `set_constant_material(&color)` `:92` (clamps a,r,g,b to [-1,1],
`src/pso/render/ChunkMaterialState.cpp:191-196`); `bind_title_texture_list` `:93`
(`src/pso/ui/TitleTextures.cpp:64-66` → `set_texlist(&title_texture_list)`);
`TLobby::draw_with_camera(TLobby::get_record(0xA), 0xA, 0x22, -1e+01f)` `:94`.
State 1/2 `:97-116`: loop `i=0xB..0xE` `draw_record_with_camera(i,i)` (`:35-37`, flags `0x20`);
`bind_title_texture_list` + `set_additive_blend` `:103-104`; cursor triples `:106-115` —
state 1: records `cursor+0xF/0x13/0x17` with FIXED frames `0xF/0x13/0x17`; state 2:
`cursor+0x1B/0x1F/0x23`; `set_default_alpha_blend` `:116`. Restore pair `:118-121`.

### 1.4 Sprite-record walk — `draw_screen_sprite` `src/pso/unk/TLobby_80228154.cpp:32-107`
`TLobby::draw_with_camera` = view-restore sandwich (`src/pso/unk/TLobby_801E2F94.cpp:49-53`).
Body: NULL guards `:35-40`; `set_texture_list(sprite->tlist)` `:41`; **frame cell
`NJS_TEXANIM *frame = &sprite->tanim[frame_index]` `:42`** (all records point
`title_sprite_frames` BASE; frame index = draw-time arg, supply §2); extents
`left=-cx, top=-cy, right=left+sx, bottom=top+cy` ×= `sprite->sx/sy`, + `sprite->p` `:43-54`;
uv = `u1|v1|u2|v2 / 256.0f` clamp ≤1 `:55-70`; `color.packed = 0xFFFFFFFF` `:71`; flags:
1 = rotate by `sprite->ang` via matrix stack `:72-87` (record 0xA: `ang 0`, unused),
**2 = tint: `color.channels.{b,g,r,a} = 255.0f * model_material_color.{b,g,r,a}` `:88-93`**
(union `{u8 a,r,g,b}` `include/pso/unk/TLobby_80228154.h:21-24` → packed = 0xAARRGGBB),
4/8 = uv flips `:94-101` (unused by title records; verbatim flag-8 quirk `quad.u0 = quad.v1`);
`depth = -1.0f/depth` `:102`; `begin_screen_draw(0x20 == (flags & 0x20))` `:103` —
**the 0x20 bit selects `setup_blended_textured_draw` vs opaque** (`:21-28`,
`src/pso/render/ScreenPrimitiveDraw.cpp:22/:27`); `set_draw_texture_and_color(frame->texid,
color.packed)` `:104` (binds tex + ARGB→RGBA-rotating `constant_material_color`,
`TWindowSubStatusDisp_803DEE6C.cpp:121-125`); ONE `draw_textured_quad_at_depth(&quad.x0, depth)`
`:105` (def `:42-65`: `z = -1.0f/depth`, `GXBegin((GXPrimitive)0x80,(GXVtxFmt)4,4)` + 4×
POS3F32/CLR1U32/TEX2F32, color from `constant_material_color`); `end_screen_draw` `:106`.

**Record 0xA fully typed (supply §2 geometry, re-verified byte-from-tables THIS turn):**
`lobby_record_table[10]` = pos `(193, 338)` s `(1,1)` (`TTitleScene.cpp:171`); cell
`title_sprite_frames[10]` = `{256, 32, 0, 0, 0, 0, 255, 31, 0, 0}` (`:119`) → screen quad
`(193,338)-(449,370)`, uv `(0,0)-(255/256, 31/256)`, texid 0 = `f256_ad` (`:58`), flags `0x22`,
depth `-10` → wire z `-10.0f = 0xC1200000`.

**Concrete PRESS START LIST-B (sheet BE32 notation; builder==concrete two-source per rb/rbcd §3;
`GX_MENU_W` on f32 words, color/cmd raw — `host/gx/dl/gx_menu_dl.h:31-39` law; corner/uv order per
`gx_menu_build_list_b` `:93-109`, identical to `draw_textured_quad_at_depth` walk):**
```
0x84000400,
W(0x43410000),W(0x43A90000),W(0xC1200000),0xAARRGGBB, W(0x00000000),W(0x00000000),  /* (193,338) uv(0,0)      */
W(0x43410000),W(0x43B90000),W(0xC1200000),0xAARRGGBB, W(0x00000000),W(0x3DF80000),  /* (193,370) uv(0,31/256) */
W(0x43E08000),W(0x43B90000),W(0xC1200000),0xAARRGGBB, W(0x3F7F0000),W(0x3DF80000),  /* (449,370) uv(255/256,·)*/
W(0x43E08000),W(0x43A90000),W(0xC1200000),0xAARRGGBB, W(0x3F7F0000),W(0x00000000),  /* (449,338)              */
0 (term) + 7 zero pad = 32 words (GX_MENU_LISTB_WORDS regime)
```
`AA` = tint alpha byte. **Alpha note vector** (mirror of `gjSystem.c:233-245` formula +
`TTitleMenu.cpp:53-54` + tint truncation `(s32)(255.0f*a)`, machine-derived THIS turn, f=frame):
`f=0→127, f=30→255, f=60→127, f=90→0, f=119→120` — one full period per 120 frames, args
`(s32)(182.04445f*3*(f%120)) = {0, 16384, 32768, 49152, 64989}`. Boundary ulps stay seat-side
machine enumeration (never hand-extended).

**Menu records typed from tables (state 1/2 leg):** records/frames `0xB..0xE` = pos
`(193, 300/332/364/396)` size `256×32`, uv v-bands `32..63, 64..95, 96..127, 128..159`,
**texid 0 for all** (single texture `f256_ad` serves PRESS START + all menu text rows —
`title_sprite_frames[11..14]` `:120-123`); cursor legs records `15-18` (frame 15, `16×18` uv
`(0,224)-(15,241)`), `19-22` (frame 19, sx=14 stretch → 224-px bar, uv `(16,224)-(31,241)`),
`23-26` (frame 23, uv `(32,224)-(47,241)`); state-2 triples `27-38` same shape (`:132-143` rows).
Color0 for `0x20`-flag records = `0xFFFFFFFF` raw (no tint branch).

### 1.5 Overlay leg + [post-repin] tip deltas
`TUnk_804EE470::render` `src/pso/ui/TitleTextures.cpp:22-45`: ONE `begin_screen_draw(1)` pass,
two quads tex 1/2 (`f256_psotitle`, `f256_psotitle02`) `(64,61)-(320,317)` and
`(320,61)-(576,317)`, uv `(0,0)-(1,1)`, color `-1`, depth `0.1` → z-word `-10.0f`
(`draw_textured_quad_at_depth` re-inverts). PSOT banner, drawn LAST (ctor order).

**[post-repin] @`8369a016f` (read object-level THIS turn):** `src/pso/unk/TLobby_80228154.cpp` +
`TLobby_801E2F94.cpp` DELETED at tip; `draw_screen_sprite` → `src/pso/map/FloorTransition.cpp:31`
(free fn; body retyped: `union TLobbySpriteColor` → `NJS_COLOR`, `reinterpret_cast` dropped —
#429 spell-out, semantics identical), `TLobby::draw_with_camera` → free `draw_with_camera`
`src/pso/render/ScreenSpriteDraw.cpp:48` (identical sandwich). T2/T4 slice needles MUST
re-anchor at tip if v5 lands mid-seat (census stop-5; v5 §2 dry-run shows the title tables in
`TTitleScene.cpp` UNTOUCHED — byte-identity gate unaffected). No recipe in
`docs/p3-repin-426-2.md` renames/retypes the TITLE DRAW symbols beyond these two moves; no
`docs/p3-anchor-audit-3.md` exists at authoring (ls same-turn).

### 1.6 Note-vector form for gates (era call order, T1/T3 grammar style)
Per-frame draw-pass vector (state 0): `rt:bg.render, q×8[tex 20,19,18,17,14,13,16,15] (opaque),
q×[12] iff pulse-window, q×8[tex 10,9,8,7,4,3,6,5] (blend), q×5[tex 11,12,12,12,12] (additive),
rt:menu.render, m:flags0x10, m:const-mat, ld:texlist-bind, sd:sprite(0xA,0xA,0x22), rt:overlay,
q×2[tex 1,2]` → GXBegin count/frame = 23 (state 0, pulse active) / 22 (idle) — era-law stat,
two-source vs promoted tables. `hg3_trial_seam.cpp:166` ALREADY notes `i:sin` with
`g9_sin_arg` observed — the blink ARG vector rides that landed seam, no new stub.

## 2. HOST SEAT PLAN — landed reuse vs new code

**REUSE (landed, cited THIS turn):**
- LIST-B quad builder family `host/gx/dl/gx_menu_dl.h:93-109` (`gx_menu_build_list_b`) — exact
  shape-twin of `draw_screen_sprite`→`draw_textured_quad_at_depth` emission: QUADS fmt4,
  POS→CLR→TEX, corner order `(x0,y0)(x0,y1)(x1,y1)(x1,y0)`, uv texel/256 law. PRESS START = one
  call: `(193, 338, 256, 32, 0, 0, 255/256, 31/256, color0, 0xC1200000)`. Builder grammar EXTENDS
  (new sprite-quad walk over promoted tables), does NOT collide with `gx_menu_dl.h` — R-c/R-d
  live-zone file stays UNEDITED.
- Wire replay: QUADS/POS3F32/CLR1U32/TEX0 `gx_dl.h:51-65` + decoder law `gx_menu_dl.h:5-17`
  (fan+quad descriptors only, clrpos_flushes==0, 32-B pad, first-zero return).
- **R-d2 plate machinery** `gxh_dl_draw_plate` `host/gx/dl/gx_dl.h:96-102` (def
  `gx_dl_metal.m:273+`): per-slice (texture, triangle-run) binds, per-slice CLAMP, ONE pass,
  ONE present — precedent `gx_logo_driver.cpp:627-654` `compose_settled_plate`. Title frame =
  ~21-24 slices/binds, same regime.
- TEXW/TEXH bind + sampler regime `gx_dl_set_texture` `gx_dl.h:69` / `GX_DL_FILTER`
  `gx_dl_metal.m:130-138` (default nearest keeps ±0 readback gates legal).
- Supply-hook grammar `GX_TITLE_GVM/SLICES/SYNTHETIC/EXIT` — namespace + fail-closed law already
  typed in supply sheet §5 (rides `GX_LOGO_*`/`GX_FRAMES_*` precedent, `gx_logo_driver.cpp:656,
  :701-708, :987-1002`).
- Color0 alpha: fragment `tex.sample(...) * in.col` (`gx_dl_metal.m:64-97`) — per-vertex
  RGBA IS a multiplicand, so the wave byte rides the wire; visible effect without blend =
  brightness/CPU-composite (see §5).

**NEW CODE (seat, ≤3 events):** (1) `host/gx/dl/gx_title_dl.h` — promoted verbatim tables
(`title_texture_entries[21]`, `title_sprite_frames[46]`, `lobby_record_table[46]` rows used,
`title_background_tiles[8]`) + sprite-walk builder (mirror `:43-105` incl. tint-pack +
`0x20`→blend-select flags law) + rotated-quad builder (mirror `TTitleBackground.cpp:55-70` +
`TWindowSubStatusDisp_803DEE6C.cpp:67-118`); (2) `host/gx/dl/gx_title_driver.cpp` — frame
composition over `gxh_dl_draw_plate`, blink frames via `GX_TITLE_EXIT`, SEQ-2-style CPU
additive model (below); (3) `gx_dl.mk` `title:` target (grammar `:33` `menu:` row) +
`preview.sh` `title-synth`/`title-genuine` subjects (exit-3 loud-UNAVAILABLE grammar, SEPARATE
block — census open-Q 5 recommendation: separate driver binary, shared subject grammar;
preview.sh currently has ZERO title hits, grep same-turn).

**BLEND COVERAGE CHECK (asked first): NONE.** Machine-grepped THIS turn: `blend|Blend|BLEND|
srcFactor|dstFactor` in `gx_dl.h`/`gx_dl.c`/`gx_menu_dl.h` = 1 hit, a CLAMP-law comment
(`gx_dl.h:98`); in `gx_dl_metal.m` = 1 hit (`:278`, same CLAMP law). No GP/blend register API
exists on the replay; pipeline has no blend stage — disclosed precedent
`gx_logo_driver.cpp:1170-1172` (SEQ-2: "the host pipeline has no blend stage; the (0,8)/(1,6)
pair == `set_default_alpha_blend`, `render_util.cpp:286`, black src => out = dst*(255-a)").
Era additive = `set_additive_blend()` = `set_color_blending_mode(0,8)+(1,10)`
(`render_util.cpp:289`; callers `TTitleMenu.cpp:104/:116`, `TTitleBackground.cpp:33/:48/:91/:122`,
`draw_screen_sprite` `0x20`→`begin_screen_draw(1)`→`setup_blended_textured_draw`).
**Verdict: tint+additive PRESS START needs NEW host code ONLY if a real blend stage is desired —
which is B1 territory and OUT of T4.** T4 lands it as disclosed opaque deviation (§5), alpha
wave riding the color0 byte + CPU-composite model.

## 3. EXPLICIT HOLD LIST (cannot type until unheld)

| # | Held part | Held on | Why it cannot type now |
|---|---|---|---|
| H-1 | PRESS START/menu pixel VALUES (any ±0 color cell on sprite texels) | (a)+(b) | Format law is archive-side, never in title source: `title_texture_entries` = `{name,0,0}` with NO format field (supply §2); format lives in GVRT desc `{u32 format; u16 w; u16 h}` (`include/pso/unk/text_803DA798.h:11-15`) + GVMH dir (flags-driven, `src/pso/unk/text_803DD5E0.cpp:302-361`). Observed landed set {CI8 0x09, CI4 0xa08, CMPR 0x0E}; `f256_ad`'s actual fmt unknown. **RGB5A3 touchpoint determination (honest): the title DRAW chain touches NO RGB5A3 bank by any cited byte — but if the real archive carries CI8/CI4 with an in-archive TLUT of fmt 2, `f256_ad` texels route through `gxh_tlut_rgba8` RGB5A3 polarity law AND carry per-texel alpha (3-bit) that composes with the color0 wave; `tlut_name=-1` default (supply S6) says palette-skipped unless archive supplies — pin code silent (census open-Q 3). So: conditional yes, unresolvable without bytes; the a3-impact census (in flight, disjoint lane) owns the law verdict — this sheet consumes it, never pre-empts.** Until then: geometry/blend-law/word-type legs stay typed (they are format-AGNOSTIC at word level); decode routing + pixel gates HOLD. |
| H-2 | Per-slice dims/formats for ALL 21 title textures (banner/rings/pulse/tiles) | (b) real `Title_eng.prs`/`.gvm` bytes | Supply §3: coverage 0/12, exactly 1 new ask; sizes come from GVRT desc bytes only. Ring uv windows `0.83984375 = 430/512` etc. imply 512² tiles (`f512_mahoujin*`) but that is inference, not bytes — no dim typed here. |
| H-3 | T4 seat BUILD (driver compiles + links + preview) | (c) T2/T3 land | T4 rides T2's promoted supply leg (`initialize_lobby_title_scene` real + texlist bind) and T3's ctor child mints (render_nodes needs the 3 children as real objects). T2/T3 presheets not yet on disk (ls same-turn). Census rung T4 "NO — needs seat" stands. |
| H-4 | state-2 (confirmed) menu appearance gate | (b)+(§7-Q2) | Whether `s256_1st_title*` sprites vs runtime text feed row 0x1B-0x26 records — resolvable from bytes/pixels only (census open-Q 2). Geometry typed (§1.4), pixels HOLD. |
| H-5 | Post-PRESS-START look gate | owner image | No owner title footage exists (§4). |

## 4. GATE SKETCH

**Owner-image anchors for the post-PRESS-START look: NONE EXIST** (no owner title footage in any
landed doc or local_assets path-class; this sheet asserts absence, machine-checked preview.sh
subject list + supply §6 inventory THIS turn). **Honest ask: owner joins PSO EP1 US title footage
to the `Title_eng.prs` supply-ask (supply §3, one staging item) — same acceptance class as logo
`8b9f29e` "nearest regime".** Until then, STRUCTURAL GATES ONLY, all anchored era-law or
builder==concrete (rb/rbcd §3 law, two-source), zero self-anchoring:

- **SG-1 geometry byte-identity:** promoted tables == `git show 6b38b53837:src/pso/ui/frontend/
  TTitleScene.cpp:57-215` rows + `TitleBackground.cpp:43-52` (compile-time, supply-independent).
- **SG-2 PRESS START quad:** builder(193,338,256,32, uv 0..255×0..31, z=0xC1200000) == §1.4
  concrete array, memcmp (the typed words above ARE the two-source witness).
- **SG-3 alpha-wave note vector:** color0 byte stream over 121 emitted frames ==
  `(s32)(255.0f * ((1.0f + sin_mirror((s32)(182.04445f*3*(f%120))))/2.0f))` — mirror built by
  re-running `gjSystem.c:233-245` table formula, NOT libm-direct (era table is the truth);
  anchors 127/255/127/0 at f=0/30/60/90. Period law 120 frames from `182.04445 ≈ 65536/360`.
  Canary: planted `frame % 60` (double-speed) MUST trip — a gate that cannot fail is decoration.
- **SG-4 walk stats:** GXBegin/vertex-descriptor counts per §1.6 vector (22/23 state-0),
  `clrpos_flushes == 0`, texid-bind sequences match tile tables (order-sensitive for
  overlapping passes, order-free for disjoint tiles — logo L9-C1 precedent).
- **SG-5 (synthetic, blink leg only):** `title_synth.gvm` silhouette (`f256_ad` v=0..31 band,
  supply §4) — PNG-marked SYNTHETIC, never counts as genuine, gates SG-2/SG-3 shapes on pixels.
- NO ±0 era-pixel cell gate exists pre-bytes and none is claimed; owner-image gate joins when
  footage + `Title_eng.prs` land (then: dump-hook PNG vs footage, nearest regime).

## 5. B1-PRECEDENT OPAQUE-DEVIATION POLICY (extends, per first-window §2 B1 text)

Statement: **T4 renders PRESS START, menu, pulse, rings, and banner OPAQUE on the replay plate.**
The era's additive law (`0x20` → `begin_screen_draw(1)`/`setup_blended_textured_draw`,
`set_additive_blend` = `(0,8)+(1,10)` `render_util.cpp:289`) is a BP-register fact, NOT a wire
fact: every listed draw is a plain fmt4 QUADS emission the landed decoder already replays.
Per B1 (`docs/p3-first-window-1.md` §2: "BP regs: none… render chrome OPAQUE… Honest deviation,
visible-milestone-legal") and SEQ-2 (`gx_logo_driver.cpp:1168-1173`, CPU-composited fade), the
alpha wave rides the color0 byte (wire-true, SG-3) and additive compositing is modeled CPU-side
over the composed plate ONLY where dst is our own plate raster; no BP decode, no blend stage, no
new C in `gx_dl.c`/`gx_dl_metal.m`. Consequence disclosed: on non-black background the era's
additive brightening is approximated, not exact — visible-milestone-legal, superseded the moment
B1 lands. This is a POLICY statement for the title seat, not the a3 law question (separate lane).

## 6. EVENTS + STOP-CONDITIONS

Events (target 3, cap 4): **E1** seat candidate (driver + tables + builders + mk target +
preview subjects, one build event); **E2** structural-gate fix iteration (SG vectors/canary teeth);
**E3** green receipt (suite unmoved + title-synth PNG artifact + SG-1..5 pass). **E4** held ONLY
for plate-regime surprise (per-slice sampler or pad-multiple fix on first link) — spending E4
without a named trip is a violation. Genuine-supply receipt (`title-genuine` subject) NOT in
event budget: blocked by H-2/H-3, lands with T2 bytes as its own seat later.

STOP-CONDITIONS (any ⇒ STOP, receipt, never paper over):
1. T2/T3 unlanded at seat intake → T4 does not start (H-3); pre-sheet stays authority as-is.
2. `Title_eng.prs` absent AND synthetic can't bind `f256_ad` entry-0 law (supply §4) → STOP at
   SG-1/SG-2 parse-level only, no pixel leg (census stop-1 honored).
3. GVRT fmt outside landed decode set at bytes time → census stop-2 governs; this sheet's
   geometry legs survive as typed, pixel gates die.
4. v5 re-pin lands mid-seat and a §1/[post-repin] needle is absent at tip without mapped twin →
   STOP that slice only, pin-flag receipt (census stop-5 / v5 stop #24 grammar).
5. RGB5A3 owner discriminator convicts landed law (witness sheet `2b1f969` escalation) while
   `f256_ad` proves fmt-2-CLUT → pixel gates STOP (decode-law rung + re-anchor cascade upstream);
   SG-1..4 stay valid (format-agnostic).
6. Any byte-green suite drifts (hg3_trial 63/63, run.sh, run_window.sh, menu 13/13, frames 24/24)
   → revert, report.
7. Seat discovers `draw_rotated_quad` mirror needs a wire shape §1.2 didn't predict (it shouldn't
   — body read THIS turn) → STOP, re-datum; no invented descriptors (fan/quad-only law
   `gx_menu_dl.h:6-8`).

## 7. OPEN QUESTIONS

1. **Owner title footage** (the §4 ask) — sole anchor for post-PRESS-START look + for the SEQ-2
   style alpha eyeball on real art.
2. Does the v5 seat land the `NJS_COLOR`/free-fn retypes (§1.5) before T4 slices, or does T4 slice
   at pin and re-anchor after? Census law says lane-intake re-anchor — integrator's seat order call.
3. `lobby_global_flags` bits (&1 reverse, &2 fast rings angle): `TLobby::set_global_flags` callers
   never fire on the title boot path after `clear_lobby_global_flags` (`TTitleBackground.cpp`
   callback-table row) — rings angle law assumed `/900` slow-forward; confirm at T2 callback land.
4. `model_render_flags |= 0x10` (`TTitleMenu.cpp:91`) semantics — opaque era state word with no
   wire effect on our replay; stays counted-note, not typed (needs TCameraCtrl/material lane).
5. T3's view override (`TTitleScene.cpp:361-373`: center (320,200), 640×480, scissor (0,0)-(20,15),
   **`view_scale[1] = 0.85f`**): does 0.85 y-scale rescale title rasters vs the R-a 1:1 X1 law?
   Typed coords assume 1:1 (R-a/R-b precedent, owner-accepted regime); eyeball gate must settle
   this — flagged so T5 never "fixes" it silently.
6. Whether PRESS START's real `f256_ad` texels carry alpha in CLUT (RGB5A3 3-bit) — pure
   bytes-time question, H-1; composes multiplicatively with the wave byte either way (law typed).

Discipline: zero builds, zero launches; era reads object-level @`6b38b53837`, tip reads
object-level deltas only, submodule checkout + gitlink untouched (verified same-turn pre+post of
reads); host cites at HEAD `1f9856f`; disc paths never printed, local_assets path-class names
only, asset bytes never committed; no kanban/board files; own-path add exactly one doc; no -A,
no amend, no push.
*Claims==stat: docs/p3-t4-presheet-1.md*
