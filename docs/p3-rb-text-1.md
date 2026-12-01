# P3-RB-TEXT-1 — R-b pre-fabrication: first REAL menu-font text line (era CI4 → landed F2/F5/F6 decode → glyph-quad string) (2026-11-28)

Zero-build authoring sheet (card t_rbspec). Repo tip `efd55be` (live same-turn; R-a fixup).
Submodule `external/pso-decomp` READ-ONLY @`6b38b53837`, all era reads via `git show`.
Host reads at HEAD `efd55be` (`git show efd55be:host/bringup/font_test.cpp` — every cited line
re-opened same-turn). Assets read machine-local from the gitignored `local_assets` class (path-class
only; bytes never committed; expected colors computed from the SAME bytes the driver will load,
same-turn — the §4 table is the witness). Companion: docs/p3-rachrome-1.md (R-a grammar laws —
all honored), docs/p3-first-window-1.md §3 R-b, docs/p2-oracle-1.md §2/§3 (CI laws),
docs/p2-font-f7-1.md §2 (TLUT banks).

**Pinned string: `"PSO EP"`** — 6 chars, 5 glyph quads + 1 space leg; era-true total advance
`11+11+13+9+11+11 = 66` (walk law, §2). Origin **(70,330)** — R-a's glyph-cell origin (54,314)
sits on the top cap (310–326); R-b moves the line fully inside the interior (x 66–274,
y 326–414). Quads span x∈[70,136], y∈[330,348]. All §2/§4 numbers use (70,330).

## 1. Data path — what already lands, what gx_menu binds differently vs R-a

All line numbers verified at HEAD `efd55be` this turn.

| leg | landed function | cite @HEAD | produces |
|---|---|---|---|
| advance | `get_font_char_advance` | font_test.cpp**:133** (era TNECFontEORFunction.cpp:236) | u32 px advance, table `host_menu_font_char_advance_table` :53 |
| code map | `map_char_to_font_code` | **:143** (era :259) | ASCII <0x9F passes through UNCHANGED (verified by port :147-148 branch) |
| CI4 addressing | `calc_ci4_tile_offset` | **:178** (era :300) | byte offset of texel PAIR (x&~1, y): `off = 32*(x>>3) + ((x>>1)&3) + 4*(y&7) + 1024*(y>>3)` (TI8×8, 32 B/tile — algebraic identity of the era mask/shift terms, verified vs :178 port same-turn) |
| CI4 pack | `pack_status_flags_ci4` | **:187** (era :293) | 1 glyph byte b → 2 page bytes: texels = 2-bit values at nibble fields |
| glyph→page | `upload_font_glyph` | **:196** (era :308) | 18 rows × 5 B slot fill into a 0x8000 CI4 page; F2-gated, composite pin `0xDC3190C86E3F115E` (:237) |
| slot grid | `f5_reset` law | **:833**-846 (`g->x=k*GOLDEN_CELL_STEP(20), g->y=j*20`, 12×12, 2 pages) | deterministic (slot index → x,y) |
| extents | `f6_extents` | **:1066** (era `set_glyph_quad_extents` :99-103; def-signature at :104 — G4-spec-disclosed comment offset) | x1=x0+adv, y1=y0+18, u1=u0+adv/256, v1=v0+0.0703125 |
| bind uv | `f6_bind_glyph` | **:1078-1083** (era :401) | u0=slotx/256, v0=sloty/256 (GOLDEN_UV_DIV=256) |
| walk | `f6_draw_string` | **:1086**, cursor `quad.x0 += w` **:1122**, space `+= 9` **:1105** (era :419-484) | per-glyph x cursor |
| TLUT supply | `f7_decode_font_data` | f7_language.cpp**:224** (era TLanguageFontPalette.cpp:12-32) | GVPL payload → raw bank + in-place-invert twin; payload = `gvp[0x10:+32]` (16×BE u16, f7-1 §1) |
| TLUT decode | `gxh_tlut_rgba8` / `gxh_rgb5a3_rgba8` | gx_logo_clut.h**:91/:51** | fmt-2 C16 → RGBA8, BE read (oracle §5 fix) |
| CI8 expand (shape precedent) | `gxh_pal8_clut_expand_ti8x4` | gx_logo_clut.h**:134** | per-texel TLUT lookup loop R-b's CI4 twin clones |
| bind | `gx_dl_set_texture(w,h,rgba8)` | gx_dl.h:69 | unchanged signature; `GX_DL_TEXN=256` unchanged |

**Binds that change vs R-a** (R-a driver :49-70 synthetic bank + CI8 'T' page):
1. TLUT carrier: R-a = 256-entry **fmt-3 RGBA8** synthetic bank; R-b = **16-entry fmt-2 RGB5A3**
   C16 bank = raw payload of `local_assets/b256_menutext01_e.GVP` (48 B, fnv
   `0xBD4DD1C8E5D4569E` — f7_pins font_test.cpp:1271). Entry values computed this turn:
   idx0 `0xFFFF`→(255,255,255) WHITE, idx1 `0x0000`→(0,0,0), idx2 `0x5000`→(164,0,0),
   idx3 `0x7BBB`→(246,238,222). Only indices 0..3 occur (2-bit pack law).
2. Page: R-a CI8 TI8×4 synthetic; R-b **CI4 TI8×8** (32 B/tile) built by the upload twins above
   from `local_assets/S18all04.fon` (650880 B, fnv `0x9FC7883109C94D02` — :220-221), 18×20-px
   glyph slots. **Coherence law (R-a '§2 last bind wins') PRESERVED and now era-true**: page
   texel(0,0) = 'P' slot bg = idx0 = WHITE, so LIST-A's uv=(0,0) legs still decode product =
   color0 exactly. No 1×1 white bind needed anymore — delete it (or keep as RB-CA-2 canary).
3. Color word C_INK: `0xFFFFFFFF` unchanged (era `draw_menu_font_string_white` passes color −1).
4. ZB: R-b text rides era `draw_textured_quad_at_depth(q, 0.5f)` → **z = −1/0.5 = −2.0f =
   `0xC0000000`** (TWindowSubStatusDisp.cpp:45, sheet R-a §1b) — NOT R-a chrome's −10.0f.

## 2. LIST-B generalization — per-glyph word emission from the advance law

Measure host fn: `f8_calc_text_width` font_test.cpp**:1464** (era TNECFontEORFunction.cpp:147;
substatus variant :1438, fullwidth :1490). For ASCII `w('P')=11 w('S')=11 w('O')=13 w('E')=11`,
space = +9 no quad (walk :1105); total = 66 (== `f8_calc_text_width("PSO EP")` port this turn).

Emission law per drawn glyph i (all six-word vertices, POS→CLR→TEX, R-a §3b corner order
(x0,y0)(x0,y1)(x1,y1)(x1,y0)): `x1 = x0 + adv`, `y1 = y0 + 18`, `u0 = slotx/256`,
`u1 = u0 + adv/256`, `v0 = sloty/256`, `v1 = v0 + 0.0703125`. One QUADS vertex descriptor carries
the whole string: `cmd = (0x80|4)<<24 | (4N)<<8` = **`0x84001400`** for N=5 (20 verts; nverts is
16-bit — strings ≤ 16384/4 glyphs ride one list; louder cap = split at 256 verts for 16-bit-safe
padding math, R-b pins 5).

Placeholder builder (lands in `gx_menu_dl.h`):
```c
typedef struct { f32 x0; u8 adv; u16 slotx; u16 sloty; } GxMenuGlyph;   /* caller walks: x0 cursor
   += adv; space leg = cursor += 9, no entry */
static inline u32 gx_menu_build_list_b_str(u32 *d, f32 gy, u32 ZB, u32 CI,
                                           const GxMenuGlyph *g, u32 n) /* returns word count incl.
   terminator; caller pads to 32B multiple. Emits 0x84<<(24)|(4n)<<8 then per g[i] the six-word
   POS->CLR->TEX quad with u/v from §2 law. Reuses gx_menu_f32w/GX_MENU_W conventions (R-a header
   :26-38: f32 words bswapped, color words RAW, cmd raw). Never emits a 0x98-family cmd. */
```

**Concrete `"PSO EP"`** — origin (70,330); cursor walk 70→81(P,11)→92(S,11)→105(O,13)→+9=114→
125(E,11)→136(P,11). Slots pg0 row0: P=(0,0) S=(20,0) O=(40,0) E=(60,0). All f32 words computed
same-turn (`struct.pack('>f')`): 70=0x428C0000 81=0x42A20000 92=0x42B80000 105=0x42D20000
114=0x42E40000 125=0x42FA0000 136=0x43080000 330=0x43A50000 348=0x43AE0000;
u/v: 0=0x00000000 11/256=0x3D300000 20/256=0x3DA00000 31/256=0x3DF80000 40/256=0x3E200000
53/256=0x3E540000 60/256=0x3E700000 71/256=0x3E8E0000 18/256=0x3D900000. Sheet BE32 notation
(host array wraps f32 words in `GX_MENU_W`, colors raw — R-a §3c convention):
```
0x84001400,
0x428C0000,0x43A50000,0xC0000000,0xFFFFFFFF,0x00000000,0x00000000,   # P (70,330) uv(0,0)
0x428C0000,0x43AE0000,0xC0000000,0xFFFFFFFF,0x00000000,0x3D900000,   # P (70,348) uv(0,18)
0x42A20000,0x43AE0000,0xC0000000,0xFFFFFFFF,0x3D300000,0x3D900000,   # P (81,348) uv(11,18)
0x42A20000,0x43A50000,0xC0000000,0xFFFFFFFF,0x3D300000,0x00000000,   # P (81,330) uv(11,0)
0x42A20000,0x43A50000,0xC0000000,0xFFFFFFFF,0x3DA00000,0x00000000,   # S (81,330) uv(20,0)
0x42A20000,0x43AE0000,0xC0000000,0xFFFFFFFF,0x3DA00000,0x3D900000,   # S (81,348) uv(20,18)
0x42B80000,0x43AE0000,0xC0000000,0xFFFFFFFF,0x3DF80000,0x3D900000,   # S (92,348) uv(31,18)
0x42B80000,0x43A50000,0xC0000000,0xFFFFFFFF,0x3DF80000,0x00000000,   # S (92,330) uv(31,0)
0x42B80000,0x43A50000,0xC0000000,0xFFFFFFFF,0x3E200000,0x00000000,   # O (92,330) uv(40,0)
0x42B80000,0x43AE0000,0xC0000000,0xFFFFFFFF,0x3E200000,0x3D900000,   # O (92,348) uv(40,18)
0x42D20000,0x43AE0000,0xC0000000,0xFFFFFFFF,0x3E540000,0x3D900000,   # O (105,348) uv(53,18)
0x42D20000,0x43A50000,0xC0000000,0xFFFFFFFF,0x3E540000,0x00000000,   # O (105,330) uv(53,0)
0x42E40000,0x43A50000,0xC0000000,0xFFFFFFFF,0x3E700000,0x00000000,   # E (114,330) uv(60,0)
0x42E40000,0x43AE0000,0xC0000000,0xFFFFFFFF,0x3E700000,0x3D900000,   # E (114,348) uv(60,18)
0x42FA0000,0x43AE0000,0xC0000000,0xFFFFFFFF,0x3E8E0000,0x3D900000,   # E (125,348) uv(71,18)
0x42FA0000,0x43A50000,0xC0000000,0xFFFFFFFF,0x3E8E0000,0x00000000,   # E (125,330) uv(71,0)
0x42FA0000,0x43A50000,0xC0000000,0xFFFFFFFF,0x00000000,0x00000000,   # P (125,330) uv(0,0)
0x42FA0000,0x43AE0000,0xC0000000,0xFFFFFFFF,0x00000000,0x3D900000,   # P (125,348) uv(0,18)
0x43080000,0x43AE0000,0xC0000000,0xFFFFFFFF,0x3D300000,0x3D900000,   # P (136,348) uv(11,18)
0x43080000,0x43A50000,0xC0000000,0xFFFFFFFF,0x3D300000,0x00000000,   # P (136,330) uv(11,0)
0x00000000 /* terminator */  + pad ×6  → 128 words = 512 B (32B multiple; 121 content + 1 term)
```
Two-source law (R-a precedent): builder(g, params) == this concrete array, memcmp byte-for-byte.

## 3. Texture atlas wiring + zero-new-C verdict

**Assets (path-class only):** `local_assets/S18all04.fon` (glyph source bytes; slot c at
`+0x5A*(c−0x20)`, 18×5 B — upload twin :202 law) and `local_assets/b256_menutext01_e.GVP`
(CI4 TLUT payload @+0x10, 16 BE u16 C16, fmt 2). Sizes/fnvs pinned above from the landed F0/F7
receipt lines (font_test.cpp:220-221, :1271).

**Loader leg:** no new machinery — clone the landed fail-closed supply grammar:
font_test.cpp:1626-1635 (`argv[1]`/`FONT_FON` env, fail-closed no-fallback) and the seat
read helper :1248-1254. R-b driver: env `GX_MENU_FON` + `GX_MENU_GVP`, ~10-line fopen loader in
`gx_menu_driver.cpp`, loud rc=2 if absent (preview.sh preflight leg already gates subject assets).

**Verdict: ZERO new C in `gx_dl.c`/`gx_dl_metal.m`** (R-a pattern holds: decode replay + tex bind
+ sample already cover the whole leg). New code is host-only, capped:
1. `gx_menu_dl.h` EDIT: `gxh_ci4_expand_ti8x8(lut, fmt, page, rgba8, 256, 256)` — static inline,
   ~14 lines, per-texel byte fetch `page[32*((x>>3)+32*(y>>3)) + 4*(y&7) + ((x>>1)&3)]`,
   nibble select `x&1 ? b&0xF : b>>4` (hardware CI4 left=high law, disclosed RB-D1), lookup via
   landed `gxh_tlut_rgba8` — exact shape-twin of the landed `gxh_pal8_clut_expand_ti8x4` (:134).
   Plus `GxMenuGlyph` + `gx_menu_build_list_b_str` (~18 lines, §2).
2. `gx_menu_driver.cpp` EDIT: verbatim-era-twin statics `calc_ci4_tile_offset`/`pack_status_flags_ci4`/
   `upload_font_glyph` (port of :178/:187/:196, defaults stripped — ~25 lines, NO canary params;
   the F2 anchors stay owned by font_test — two-source: driver page fnv vs pinned composite law),
   asset loader (§3, ~10 lines), drive/sample/canary rewiring (§4). **Total new C/C++ ≤ 80 lines,
   zero new files, zero new C in the replay.**

Deviations disclosed: RB-D1 nibble order (left texel = high nibble; standard GC CI4 — the F2 pack
law writes nibble fields only, order pinned by legibility gate §4/§5, wrong order trips T1/T2/T5);
RB-D2 raw bank law (0x4B-era raw payload, invert twin 0x4C NOT used — language→bank map
J→0x48/G→0x4B/E→0x49… is f7-1 §2 row 10, a live-tree R-c/R-d concern); RB-D3 pinned sequential
slot placement (P/S/O/E at pg0 (0,0)/(20,0)/(40,0)/(60,0), f5_reset grid law) instead of F5 hash
way-placement — same byte law, deterministic for authoring; RB-D4 opaque, no BP (unchanged B1).

## 4. Gates

**±0 samples — 11 cells, expected colors computed THIS TURN from the real asset bytes** (page
texels × C16 RGB5A3 × C_INK 0xFFFFFFFF modulate, alpha passthrough):
PACK(r,g,b,a) = 0xRRGGBBAA. White=0xFFFFFFFF, cream=0xF6EEDEFF, red=0xA40000FF, interior=0x000000FF,
clear=0x03070BFF.

| # | pixel | cell | texel idx | want |
|---|---|---|---|---|
| T1 | (71,335) | P stem tx1 ty5 | idx3 | 0xF6EEDEFF |
| T2 | (70,335) | P left-AA tx0 ty5 | idx2 | 0xA40000FF |
| T3 | (80,330) | P bg tx10 ty0 | idx0 | 0xFFFFFFFF |
| T4 | (81,335) | S stem tx0 ty5 | idx3 | 0xF6EEDEFF |
| T5 | (92,334) | O left stroke tx0 ty4 | idx3 | 0xF6EEDEFF |
| T6 | (96,334) | O hole tx4 ty4 | idx0 | 0xFFFFFFFF |
| T7 | (115,334) | E stem tx1 ty4 | idx3 | 0xF6EEDEFF |
| T8 | (126,335) | P2 stem tx1 ty5 | idx3 | 0xF6EEDEFF |
| C1 | (52,312) | top cap (R-a carried) | — | 0xFFFFFFFF |
| C2 | (170,370) | interior (R-a carried) | — | 0x000000FF |
| C3 | (10,10) | clear (R-a carried) | — | 0x03070BFF |
(Texel idx from the same-turn port: rows 5 = `2300000003000000` (P), `3200000002000000` (S),
`31030000330000` (O r4), `2300000000000000` (E r4) — idx0/1/2/3 = `0xFFFF/0x0000/0x5000/0x7BBB`.)

**Stats law (green run):** `vtxdesc_cmds==3` (LIST-A fan + LIST-A bands + string LIST-B),
`dl_calls==2`, `clrpos_flushes==0` (no 0x98), `tris_emitted==20` (fan 2 + bands 8 + 5 quads × 2),
`verts_decoded==40`, `frames_presented==1`, `verify_failures==0`. Plus R-a's two-source builder
gate extended: `build_list_b_str(params) == concrete §2 array` memcmp, and **page fnv gate**:
driver-built CI4 page over the 4 slots == F2 composite law (two-source CPU-side, §3 cap-2).

**Canary plan** (forked children, stderr capture, shown TRIPPING before green — R-a grammar):
- **RB-CA-6 wrong-advance-order plant (task-mandated):** build string list with S/O advances
  swapped (11↔13) via env branch — cursor shifts O +2 px, E/P +4 → T5 reads O hole (0xFFFFFFFF),
  T7 reads white bg, T8 shifts: ≥3 of T5/T7/T8 trip ±0, rc=9 on trip, rc=4 if inert (gate-no-teeth).
- **RB-CA-7 slot-source plant:** swap S/O slot sources (same advances) → T4/T5/T6 texels wrong,
  trips ±0 (catches wrong-texel-source, orthogonal to RB-CA-6).
- Carried: CA-1/2/3 (rc=3 loud grammar), CH-1 (same-arity reorder ±0 trip), CH-2
  (`clrpos_flushes==0` stat trip). RB-CA-2 alternative plant: bind R-a 1×1 white → all text cells
  white, T1 trips (proves texel-source sensitivity of the string leg).

## 5. Build lane

Files touched (own-path add/edit; nothing else): `host/gx/dl/gx_menu_dl.h` (EDIT: GxMenuGlyph +
`gx_menu_build_list_b_str` + `gxh_ci4_expand_ti8x8` + concrete §2 array + slot/advance constants),
`host/gx/dl/gx_menu_driver.cpp` (EDIT: asset loader + CI4 page/bank build, drive swap, 11 samples,
RB-CA-6/7 branches, stats law 20-tris), `docs/p3-rb-text-1.md` (this sheet). `gx_dl.mk` `menu`
target + `preview.sh` `menu` subject UNCHANGED (landed R-a).
Build events ≤3: (1) candidate `make -f host/gx/dl/gx_dl.mk menu` + canaries, (2) gate fix,
(3) green + capture. Dump hook:
```
make -f host/gx/dl/gx_dl.mk menu && GX_MENU_FON=…local_assets/S18all04.fon \
  GX_MENU_GVP=…local_assets/b256_menutext01_e.GVP GX_DL_DEBUG=1 ./build/gxdl/bin/gx_menu \
  && python3 host/gx/preview/tools/ppm2png.py /tmp/menu_dump.ppm /tmp/menu_dump.png
# grammar: sh host/gx/preview/preview.sh menu 1 ; canaries: GX_MENU_CANARY=6 ./build/gxdl/bin/gx_menu; echo rc=$?
```
Regression duty at seat: `host/bringup/run.sh` full green + `GX_MENU_CANARY=1..7` trips +
R-a's 3 carried stats unchanged; frames-genuine leg unregressed (driver untouched).

Discipline: zero builds this lane, zero launches, submodule untouched (object-level reads only at
`6b38b53837`), disc paths never printed (local_assets path-class only, bytes machine-local, never
committed), own-path add only, no -A/amend/push, board untouched (card t_rbspec).
*Claims==stat: this file only.*

## ERRATA (2026-11-30) — append-only (audit-4 §2 stamp-(b); morning-pack §5 overnight item)

- **§4 row-5 byte quote STALE (:161-162).** The quoted row-5 bytes and the idx2/idx3 wants they derive
  for T2/T4/T5 are not seat datum: per the rc-seat-datum proof chain T2/T4/T5 = **idx0 WHITE** — cite
  rc-retype §8.2 "g_want T2–T6 idx0 white UNCHANGED (a3-fix §2c)" and a3-fix §2c "`g_want` T2-T6 idx0
  `PACK(255,255,255,255)` UNCHANGED"; the row-5 stale quote was disclosed in a3-scenes and echoed in
  rc-retype §8 (audit-4 :111-112). No recompute here.
- **CONVICTED-POLARITY STAMP.** This sheet's RGB5A3-derived values — §1 :40-42 bank decode (idx2
  `0x5000`→(164,0,0), idx3 `0x7BBB`→(246,238,222)) and the §4 :143-162 wants built from it (cream
  `0xF6EEDEFF`, red `0xA40000FF`) — ran the now-CONVICTED landed polarity (owner conviction 2026-11-30,
  "ones on the right" + bitrep scaling). Gate authority: **docs/p3-rc-retype-1.md §8 (ACCEPTED, 7d8e25d)**
  + **docs/p3-a3-fix-1.md §2c V-bitrep table** (`0x5000`→(0,0,0,182), `0x7BBB`→(187,187,187,255);
  `0xF6EEDEFF`→`0xBBBBBBFF`, `0xA40000FF`→`0x000000B6`).
- History kept: §1/§4 tables retained verbatim as landed-era record, not seat input (rc-retype §8 idiom).
