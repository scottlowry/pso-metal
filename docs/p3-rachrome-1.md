# P3-RACHROME-1 — R-a pre-fabrication: era window-chrome draw path → landed replay's DL bytes (2026-11-28)

Zero-build authoring sheet (card t_rachrome). Repo tip `efb920680cf850e4d1de8a03652e25afab3306bc`
(live at commit turn; intake was `bc302b6f38…` — tree moved under the lane);
submodule `external/pso-decomp` READ-ONLY, all era cites below read via `git show 6b38b53837:<path>`
object-level at pin THIS turn (checkout never touched). Purpose: R-a's build lane TYPES these
sequences, not discovers them. Companion: docs/p3-first-window-1.md (rung plan), docs/p2-oracle-1.md.

## 1. The real era chrome draw path (grep-verified at pin)

Chain for a PSO menu-window frame, top down. Grep basis: `GXBegin|GXPosition|GXColor|GXTexCoord|
GXEndDisplayList|GXCallDisplayList` + the wrapper names over `src/pso/ui/window/*.cpp` and
`src/pso/render/*` — the ONLY direct `GXBegin` sites in window TUs are the two in
TWindowSubStatusDisp_803DEE6C.cpp (:49, :73); every other window call site reaches GX through
the render TUs below.

### 1a. Interior fill — solid color, CLR0-only wire
- `src/pso/ui/window/TWindowCtrlMain.cpp:490-517` `draw_viewport_fill`: builds a 4-vertex
  NJS_POINT2COL quad (0,0)(640,0)(640,480)(0,480), `poly.tex = NULL` (:502), single color word
  from `get_window_control_state(vp)->fill_color` (:496, zero-alpha early-out :497-499), then
  `TWindowCtrlMain.cpp:516: draw_polygon_2d(&poly, 4, 0x16, -10.0f);`
- `src/pso/unk/TLobby_801E2F94.cpp:246-291` `draw_polygon_2d` — flags 0x16 = bit1 (2) fan path
  (:254 else-branch, :267 `load_screen_space_matrix`), bit2 (4) blend (`:275-278`
  setup_blended_color_draw), bit4 (16) swap/linestrip marker — no meaning inside
  `draw_polygon_2d` itself; consumed by `draw_color_lines` (`:170-174`) and
  `ColorLineList::draw_strip_swap_color` (`:221-245`, which pre-rotates colors
  `(x<<8)|(x>>24)` around the `draw_polygon_2d` call). `draw_viewport_fill` passes fill_color
  straight to `:285 gx_write_u32(*(u32 *)cols)`. Fan head:
  `TLobby_801E2F94.cpp:280: GXBegin(GX_TRIANGLEFAN, GX_VTXFMT4, count);`
  `TLobby_801E2F94.cpp:284: gx_write_f32x3(pts->x * depth, pts->y * depth, depth);` (depth = −10)
- Color-only vertex format: `src/pso/render/ScreenPrimitiveDraw.cpp:72-81`
  `setup_color_vertex_format`: `GXClearVtxDesc` + GXSetVtxDesc(POS/CLR0, DIRECT) + VTXFMT4
  POS-XYZ-F32 / CLR0-RGBA8 — **no TEX0**. TEV = PASSCLR: `ScreenPrimitiveDraw.cpp:79` →
  `:111-115` `set_tev_passclr` (TEXMAP_NULL, GX_PASSCLR).
- Twin witness (same wire, strips): `ScreenPrimitiveDraw.cpp:156-163`
  `GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT4, count)` + `:159 GXPosition3f32(x*inv_w, y*inv_w, inv_w)`
  + `:161 GXColor1u32(((color & 0xFFFFFF) << 8) | ((color & 0xFF000000) >> 24))`.

### 1b. Frame border — textured chrome bands, TEX0 fmt4 wire
- `src/pso/ui/window/TWindowCtrlMain.cpp:590-626` (inside `draw_menu_backdrop_gradients`):
  `:590 begin_screen_draw(1)` → `:591 set_texture_list(hud_texlist)` →
  `:593 set_draw_texture_and_color(11, a | 0xFFFFFF)` → 16-px band quads
  `:604/:615/:625 draw_textured_quad_at_depth(&q.x0, 0.1f)` → `:626 end_screen_draw()`.
  Band UV constants (:600-603, :621-624): u∈[0.00390625, 0.13671875] = texels 1..35 of a
  256-px CI8 bank (× `window_dd_texel_scale = 0.00390625f` = 1/256,
  `src/pso/ui/window/TWindowDD.cpp:11`; `window_dd_cap_width = 16.0f` `TWindowDD.cpp:12`).
- Emission head: `src/pso/ui/window/TWindowSubStatusDisp_803DEE6C.cpp:43-63`
  `draw_textured_quad_at_depth(f32 *q, f32 depth)`: `z = -1.0f / depth` (:45 → −10 for
  depth 0.1), coords pre-multiplied by z (:46-49), then
  `:49 GXBegin((GXPrimitive)0x80, (GXVtxFmt)4, 4);` and per-vertex order — 4 corners
  (x0,y0)(x0,y1)(x1,y1)(x1,y0), each `FIFO_POSITION3F32` (macro :38) then `FIFO_COLOR1U32`
  (macro :39) then `FIFO_TEXCOORD2F32` (macro :40). Wire = POS3F32, CLR1U32, TEX0 2F32.
- Texel→uv law for authored chrome: `src/pso/ui/window/TWindowDD.cpp:98-131`
  `fill_window_point_table`: `left_u = window_dd_texel_scale * x` etc.
- Same path in the DD scrollbar: `src/pso/ui/window/TWindowDD_WS_ScrollBar.cpp:128-178`
  (`set_texture_list(hud_texlist)` :129, `begin_screen_draw(1)` :130,
  `set_draw_texture_and_color(0, -1)` :131, five `draw_textured_quad_at_depth(quad, z)`
  :139/:145/:153/:159/:177, `end_screen_draw()` :178) + strip-quad head
  `draw_window_vertices` `TLobby_801E2F94.cpp:151` → `src/pso/render/TexturedVertexDraw.cpp:13-33`
  (`:23 GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT4, count)`, `:26 GXPosition3f32`, `:28 GXColor1u32`
  with the same `(c&0xFFFFFF)<<8` byte-rotate, `:29 GXTexCoord2f32`).
- Texture binding: `src/pso/render/ScreenPrimitiveDraw.cpp:36-70` `load_context_texture_obj` —
  CI branch `:62-64`: `flags & 0x8000` → `GXInitTexObjCI(..., (GXCITexFmt)header->format, ...,
  context->tlut_name)` then `:69 GXLoadTexObj(&obj, GX_TEXMAP0)`. fmt 9 = C8/CI8
  (p2-oracle-1 §2 verdict; `mainmenu`/`hyouji_*` 0x10000 @256²).
- Vertex format textured: `ScreenPrimitiveDraw.cpp:83-94` `setup_textured_vertex_format`
  — POS+CLR0+TEX0 all DIRECT, VTXFMT4 F32/RGBA8/F32, `set_tev_stage_mode(1)` = stage-0
  TEXCOORD0/TEXMAP0/COLOR0A0 + GX_MODULATE (`:119-126`).
- Constant color origin: `TWindowSubStatusDisp_803DEE6C.cpp:121-124`
  `set_draw_texture_and_color`: `constant_material_color = ((color & 0xFFFFFF) << 8) | (color >> 0x18)`;
  white = `set_draw_texture_and_color(…, -1)` → 0xFFFFFFFF (matches TWindowDD.cpp:75).

### 1c. Separator lines — G1 leg (NOT replayable; excluded from R-a)
- `src/pso/ui/window/TWindowCtrlMain.cpp:637/:642 draw_color_lines(&line, 2, 4, -10.0f)` →
  `TLobby_801E2F94.cpp:161-182`: `GXSetLineWidth` (:169),
  `GXBegin(GX_LINES|GX_LINESTRIP, GX_VTXFMT4, count)` (:171/:173 — SDK values LINES=0xA8,
  LINESTRIP=0xB0, `libs/dolphin/include/dolphin/gx/GXEnum.h:78-86` at pin),
  `gx_write_f32x3(scale*x, scale*y, scale)` + `gx_write_u32((c<<8)|(c>>24))` (:177/:179).
  Host replay has no 0xA8/0xB0 case → `gx_dl.c:208-210` exit(3). Keep thin-QUADS substitute
  (p3-first-window-1 G1) or defer to R-c.

### 1d. GXEndDisplayList: zero uses in src/
- Grep `GXEndDisplayList` over `src/` at pin: **no hits**. Era list entry/exit =
  `GXCallDisplayList` wire (`GXDisplayList.c:74`, cmd 0x40 — already replayed, `gx_dl.c:224-236`)
  and `end_screen_draw`→`end_primitive_draw` = **empty body** (`ScreenPrimitiveDraw.cpp:32-34`);
  `gx_dl_end` is the era-true no-op (`gx_dl.c:118`, GXVert.h:151). Nothing to author.

### 1e. Coordinate law (X1 deviation, must be disclosed in R-a's header comment)
`load_screen_space_matrix` `src/pso/render/ScreenSpaceMatrix.cpp:13-27` folds
`(x·z, y·z, z)` vertices back to screen space via XF (m[0][2]/m[1][2] center terms, w = −z).
Host replay runs XF-free (`gx_dl.c:19-20`), so **authored DL words carry FINAL screen coords**
while z stays era-baked (−10.0f) as an inert 3rd word. This is the pre-existing deviation, not
a new one.

## 2. Replay grammar contract (what `gx_dl.c` accepts, verbatim behavior)

- Command word: `(type|vtxfmt)<<24 | nverts<<8`, BE32 (`gx_dl.c:100-103` ≙
  `GXGeometry.c:54-55 GX_WRITE_U8(vtxfmt | type); GX_WRITE_U16(nverts);`).
- Accepted vertex descriptors: prim byte & ~7 ∈ {0x80 QUADS, 0x90 TRIANGLES, 0x98 TRI_STRIP,
  0xA0 TRI_FAN} (`gx_dl.h:28-35`; SDK enum `GXEnum.h:78-86` gives QUADS=0x80/TRIANGLES=0x90/
  STRIP=0x98/FAN=0xA0 — host bytes are era-true for fan/quad). fmt4 slice = 6 words/vertex
  when TEX0 enabled (`gx_dl.c:122-131,166-188`), 4 words/vertex when disabled (clr-only or
  no-clr layouts).
- **Collision hazard (disclose, don't trip):** cmd 0x98 is intercepted as CLRPOS/flush-primer
  (`gx_dl.c:237-241`) BEFORE the vertex-descriptor switch — an era TRIANGLESTRIP (0x98|4)
  vertex descriptor is **silently swallowed** as a flush. R-a authoring law: never emit a 0x98
  vertex descriptor; fan (0xA4) and quad (0x84) only. R-a gate asserts
  `gx_dl_stats()->clrpos_flushes == 0`.
- Static lists: 32B-aligned pointer + nbytes (asserts `gx_dl.c:228-232,268-269`); terminator
  word 0x00000000 ends a list (`gx_dl.c:223`); CP-call form `0x40<<24, ptr_hi, ptr_lo, nbytes`
  (`gx_dl.c:111-117`).
- vdesc state is GLOBAL (`gx_dl.c:42-48,80-85`): `gx_dl_set_vtx_desc(GX_DL_VA_TEX0, 0)` / back
  to `GX_DL_DIRECT` between lists = pure drive, changes slice arity for subsequent decode.
- TEV key is hardwired `tex × color0` (`gx_dl.c:21-22`, `gx_dl_metal.m:78`
  `tex.sample(smp, in.uv) * in.col`). Era PASSCLR (color-only legs) has **no selector**; R-a
  substitutes: TEX0-off vertex (decoder supplies uv=(0,0), `gx_dl.c:177`) + bind slot to a
  host-synthetic 1×1 WHITE RGBA8 → product = color0 exactly. Synthetic fixture, no disc bytes.
- Color word convention: numeric BE32 `0xAARRGGBB` (R MSB) — decoder `gx_dl.c:150-153` matches
  era byte-rotate `(c&0xFFFFFF)<<8 | c>>24` (`TWindowSubStatusDisp…:123`,
  `TexturedVertexDraw.cpp:28`). f32 words = `bswap32(IEEE754 bits)`.
- Loud rejects available (all `exit(3)`, run_dl.sh code-3 grammar):
  "vtxdesc stream past end of list" (`gx_dl.c:250-252`), "vtxdesc stream overrun"
  (`gx_dl.c:169-172`), "unsupported prim 0x…" (`gx_dl.c:208-210`), "unhandled CP/GP cmd 0x…"
  (`gx_dl.c:261-262`), "DL size not 32B aligned" (`gx_dl.c:232`).

## 3. Translated DL byte sequences

Parameter symbols: `X0,Y0,X1,Y1` = window rect (screen px, y-down); `CAP` = border cap px;
`ZB` = era-baked z word; `C_FILL`, `C_CAP` = BE RGBA words; glyph: `gx,gy,gw,gh` +
`s0,t0,s1,t1` uv. Helper `F(v)` = BE32 IEEE754 of f32 v.

### 3a. LIST-A — interior fill + solid frame rect (CLR0-only leg, TEX0 disabled)
Interior = era fan shape (draw_viewport_fill), 4 verts × 4 words:
```
0xA4000400                      # GXBegin(TRIANGLEFAN, fmt4, 4)
F(X0+CAP) F(Y0+CAP) ZB C_FILL   # v0 (x0,y0)
F(X1-CAP) F(Y0+CAP) ZB C_FILL   # v1
F(X1-CAP) F(Y1-CAP) ZB C_FILL   # v2
F(X0+CAP) F(Y1-CAP) ZB C_FILL   # v3
```
Border = one QUADS vertex descriptor, 4 bands × 4 verts × 4 words, band corner order
(x0,y0)(x0,y1)(x1,y1)(x1,y0) per TWindowSubStatusDisp:49-62:
```
0x84001000                              # GXBegin(QUADS, fmt4, 16)
F(X0)   F(Y0)   ZB C_CAP                # top band    (X0,Y0)-(X1,Y0+CAP)
F(X0)   F(Y0+CAP) ZB C_CAP
F(X1)   F(Y0+CAP) ZB C_CAP
F(X1)   F(Y0)   ZB C_CAP
F(X0)   F(Y1-CAP) ZB C_CAP              # bottom band (X0,Y1-CAP)-(X1,Y1)
F(X0)   F(Y1)   ZB C_CAP
F(X1)   F(Y1)   ZB C_CAP
F(X1)   F(Y1-CAP) ZB C_CAP
F(X0)   F(Y0+CAP) ZB C_CAP              # left band   (X0,Y0+CAP)-(X0+CAP,Y1-CAP)
F(X0)   F(Y1-CAP) ZB C_CAP
F(X0+CAP) F(Y1-CAP) ZB C_CAP
F(X0+CAP) F(Y0+CAP) ZB C_CAP
F(X1-CAP) F(Y0+CAP) ZB C_CAP            # right band  (X1-CAP,Y0+CAP)-(X1,Y1-CAP)
F(X1-CAP) F(Y1-CAP) ZB C_CAP
F(X1)   F(Y1-CAP) ZB C_CAP
F(X1)   F(Y0+CAP) ZB C_CAP
0x00000000                              # terminator (pad list to 32B multiple)
```

### 3b. LIST-B — one glyph quad (TEX0 fmt4 leg, CI8 bank bound)
6 words/vertex, order POS→CLR→TEX (TWindowSubStatusDisp:50-62):
```
0x84000400                              # GXBegin(QUADS, fmt4, 4)
F(gx)     F(gy)     ZB C_INK F(s0) F(t0)
F(gx)     F(gy+gh)  ZB C_INK F(s0) F(t1)
F(gx+gw)  F(gy+gh)  ZB C_INK F(s1) F(t1)
F(gx+gw)  F(gy)     ZB C_INK F(s1) F(t0)
0x00000000
```
uv law = texel/256 (`window_dd_texel_scale` TWindowDD.cpp:11; era text passes q[4..7] directly).

### 3c. Fully-concrete worked example — word-select page, 640×480 era 4:3
Geometry from era constants: rect `word_page_x=50, word_page_y=310, w=240, h=120`
(TWindowDD.cpp:33-36), `CAP=16` (:12), `ZB=0xC1200000` (−10.0f), C_FILL=0xFF000000 /
C_CAP=0xFFFFFFFF (TWindowDD.cpp:75-76), C_INK=0xFFFFFFFF. Glyph cell 12×18 (18-px v-span
precedent font_test.cpp:24) at (54,314), uv box (8,8)→(20,26) of a 256² CI8 font page.
f32 hex (computed this turn, `struct.pack('>f')`): 50=0x42480000 54=0x42580000 66=0x42840000
274=0x43890000 290=0x43910000 310=0x439B0000 314=0x439D0000 326=0x43A30000 332=0x43A60000
414=0x43CF0000 430=0x43D70000 8/256=0x3D000000 20/256=0x3DA00000 26/256=0x3DD00000.

LIST-A (32B-aligned: 88 words = 352 B incl. padding terminators):
```
0xA4000400,
0x42840000,0x43A30000,0xC1200000,0xFF000000,   # interior v0 (66,326)
0x43890000,0x43A30000,0xC1200000,0xFF000000,   # v1 (274,326)
0x43890000,0x43CF0000,0xC1200000,0xFF000000,   # v2 (274,414)
0x42840000,0x43CF0000,0xC1200000,0xFF000000,   # v3 (66,414)
0x84001000,
0x42480000,0x439B0000,0xC1200000,0xFFFFFFFF,   # top    (50,310)
0x42480000,0x43A30000,0xC1200000,0xFFFFFFFF,
0x43910000,0x43A30000,0xC1200000,0xFFFFFFFF,
0x43910000,0x439B0000,0xC1200000,0xFFFFFFFF,
0x42480000,0x43CF0000,0xC1200000,0xFFFFFFFF,   # bottom (50,414)
0x42480000,0x43D70000,0xC1200000,0xFFFFFFFF,
0x43910000,0x43D70000,0xC1200000,0xFFFFFFFF,
0x43910000,0x43CF0000,0xC1200000,0xFFFFFFFF,
0x42480000,0x43A30000,0xC1200000,0xFFFFFFFF,   # left   (50,326)
0x42480000,0x43CF0000,0xC1200000,0xFFFFFFFF,
0x42840000,0x43CF0000,0xC1200000,0xFFFFFFFF,
0x42840000,0x43A30000,0xC1200000,0xFFFFFFFF,
0x43890000,0x43A30000,0xC1200000,0xFFFFFFFF,   # right  (274,326)
0x43890000,0x43CF0000,0xC1200000,0xFFFFFFFF,
0x43910000,0x43CF0000,0xC1200000,0xFFFFFFFF,
0x43910000,0x43A30000,0xC1200000,0xFFFFFFFF,
0x00000000 /* pad ×7 */
```
LIST-B (32 words = 128 B):
```
0x84000400,
0x42580000,0x439D0000,0xC1200000,0xFFFFFFFF,0x3D000000,0x3D000000,  # (54,314) uv(8,8)
0x42580000,0x43A60000,0xC1200000,0xFFFFFFFF,0x3D000000,0x3DD00000,  # (54,332) uv(8,26)
0x42840000,0x43A60000,0xC1200000,0xFFFFFFFF,0x3DA00000,0x3DD00000,  # (66,332) uv(20,26)
0x42840000,0x439D0000,0xC1200000,0xFFFFFFFF,0x3DA00000,0x3D000000,  # (66,314) uv(20,8)
0x00000000 /* pad ×7 */
```

### 3d. Drive sequence (R-a `gx_menu` main; every call already exists)
```
gx_dl_boot();                                             # vdesc/attr-fmt defaults gx_dl.c:296-303
gx_dl_set_texture(1, 1, white_rgba8);                     # PASSCLR substitute (host-synthetic)
gx_dl_set_vtx_desc(GX_DL_VA_TEX0, 0);                     # LIST-A slice = 4 words/vertex
gx_dl_call_display_list(list_a, sizeof list_a);           # or FIFO CP-0x40 capture (parity frame)
gx_dl_set_texture(256, 256, ci8_page_rgba8);              # gxh_pal8_clut_expand_ti8x4 + GVPL TLUT
gx_dl_set_vtx_desc(GX_DL_VA_TEX0, GX_DL_DIRECT);          # LIST-B slice = 6 words/vertex
gx_dl_call_display_list(list_b, sizeof list_b);
gx_dl_flush(); gx_dl_present();
/* gate: gxh_dl_verify: (52,312)->white cap, (170,370)->black interior, (10,10)->clear, ±0
   stats law: vtxdesc_cmds==3, dl_calls==2, clrpos_flushes==0, tris_emitted==12 (fan 2 + 4 quads 8 + glyph 2) */
```
CI8 supply for the glyph leg: existing oracle law — TI 8×4 addressing + C16 TLUT
(p2-oracle-1 §3 PICK-1; `gxh_pal8_clut_expand_ti8x4`, `host/gx/dl/gx_logo_clut.h`), palette
bank bound exactly like the logo leg (M2 = slot rebind, no new C).

## 4. Capability delta: new replay capability vs pure data

| Piece | Needs new C in replay? | Mechanism |
|---|---|---|
| (1) solid frame rect, CLR0-only | **NO — data** | 4w/v entries + existing `gx_dl_set_vtx_desc` flip + 1×1 white tex bind |
| (2) interior fill | **NO — data** | fan vertex descriptor 0xA4 (already switched `gx_dl.c:205`) |
| (3) glyph quad TEX0 + CI8 bank | **NO — data** | 6w/v entries + existing `gx_dl_set_texture` + existing TI8x4/CLUT expand |
| CP-0x40 parity frame | NO — data | existing capture `gx_dl_fifo_call_display_list` |
| **Target met: R-a frame = zero new C in gx_dl.c/gx_dl_metal.m; one byte table + one driver.** | | |
| PASSCLR TEV selector | (deferred; substitute above) | — |
| LINES/LINESTRIP GP (G1, R-c) | YES later | `gx_dl.c:189-211` has no 0xA8/0xB0 case |
| TRIANGLESTRIP replay | YES later | 0x98 vertex descriptors swallowed by CLRPOS branch |
| BP blend (B1), TEV stage-2 (T1) | deferred per p3-first-window-1 §2 | — |

## 5. Canary plan (planted-bad MUST LOUD-reject; all rc=3 under run_dl.sh code grammar)

| # | Planted entry | Exact existing reject |
|---|---|---|
| CA-1 | LIST-B vertex with CLR/TEX record order swapped AND list sized exactly (no pad): decoder consumes 6w/v under wrong record → final vertex reads past end | stderr `gx_dl: vtxdesc stream past end of list (fmt=4 n=4)` exit(3) (`gx_dl.c:250-252`) |
| CA-2 | separator entry authored as era `draw_color_lines` shape: vertex descriptor `0xAC000400` (LINES 0xA8\|fmt4) | stderr `gx_dl: unsupported prim 0xa8 (slice covers QUADS/TRIANGLES/STRIP/FAN)` exit(3) (`gx_dl.c:208-210`) |
| CA-3 | CP call word with `nbytes=0x1C` | stderr `gx_dl: DL size not 32B aligned` exit(3) (`gx_dl.c:232`) |
| CH-1 | (disclosed silent hazard — NOT a grammar canary) same-arity reorder [POS][TEX][CLR] under 6w/v parses cleanly | caught by `gxh_dl_verify` ±0 texel gate (wrong pixel ≠ wrong grammar); R-a must show this trip too |
| CH-2 | (disclosed silent hazard) 0x98 vertex descriptor swallowed as flush | grammar never sees it; `clrpos_flushes==0` stat assertion trips instead |

Canary run order (p3-first-window-1 §3): show each trip BEFORE green; CA-1/2/3 each cost one
env-branch on the existing `gx_menu` binary (`GX_MENU_CANARY=1|2|3`), no rebuild.

## 6. R-a build lane — file list, budget, dump hook

Files touched (own-path add; nothing else):
1. `host/gx/dl/gx_menu_dl.h` — NEW: §3a/§3b placeholder tables + §3c concrete arrays (BE32 words)
2. `host/gx/dl/gx_menu_driver.cpp` — NEW: §3d drive + verify gate + stats law + canary env branch + `GX_DL_DEBUG` dump
3. `host/gx/dl/gx_dl.mk` — EDIT: `menu: $(BIN)/gx_menu` target + link rule (clone `logo` rule, no ladder6 objs — pure host table)
4. `host/gx/preview/preview.sh` — EDIT: `menu` subject (binary `build/gxdl/bin/gx_menu`, dump `/tmp/menu_dump.ppm`)
5. `docs/p3-rachrome-1.md` — this sheet (lands with the lane or before it)

Build events: **≤3** — (1) candidate `make -f host/gx/dl/gx_dl.mk menu` + canaries,
(2) gate fix if texel verify trips, (3) green + preview capture. Matches p3-first-window-1 §3 R-a.

Dump-hook command line (artifact capture, PNG outside repo):
```
make -f host/gx/dl/gx_dl.mk menu && GX_DL_DEBUG=1 ./build/gxdl/bin/gx_menu \
  && python3 host/gx/preview/tools/ppm2png.py /tmp/menu_dump.ppm /tmp/menu_dump.png
# grammar path: sh host/gx/preview/preview.sh menu 1   (OUTDIR default /tmp/preview-menu-<stamp>)
# canaries:     GX_MENU_CANARY=1 ./build/gxdl/bin/gx_menu; echo rc=$?   # rc must be 3, stderr CA-1 line
```

Discipline: zero builds this lane, submodule untouched (object-level reads only at
`6b38b53837`), no disc paths, own-path add, never pushed, board untouched.
*Claims==stat: this file only.*
