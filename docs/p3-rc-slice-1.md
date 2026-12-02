# P3-RC-SLICE-1 — R-c pre-fab: real CI8 9-slice chrome supply, era-true tint (zero-build, 2026-11-28)

Card t_rcslice. Submodule `external/pso-decomp` READ-ONLY @`6b38b53837`; every era cite below
read via `git show 6b38b53837:<path>` object-level THIS turn (checkout untouched). Local-asset
sizes/fnvs computed THIS turn — no asset bytes committed. Basis docs: p3-chrome-colors-1 (era
chrome = CI8 9-slice, one white tint + animated alpha), p3-rachrome-1 (LIST/word grammar,
§3d bind law), p3-first-window-1 (R-c def), p2-oracle-1 (CI8 supply law + hyouji golden).
Purpose: replace R-a's flat synthetic bands with TEX0-on era-geometry 9-slice quads riding a
REAL local CI8 page + REAL local CI8 TLUT, era-true tint word, no BP/alpha decode required.

## 1a. Local asset census (THIS turn; path-class names only)

| asset (path-class) | size | fnv1a64 | status |
|---|---|---|---|
| `hyouji_a.gvp` | 0x210 | `7818A36ACF96C1EB` | **== p2-oracle-1 §3 golden** ✓; GVPX chunk @0: `GVPL` len 0x208, fmt BE-u16=**2 (RGB5A3)** @+8, entry_count 0x100 @+C, 256×BE-u16 payload @0x10 |
| `sinbd.gvr` | 0x10010 | `580CC3F5451A3EDC` | **== golden** ✓; GVRT len 0x10008, desc fmt BE-u32 0x0A09 (low byte 9 = C8/CI8; bits 0x200/0x800 attr), w=h=BE-u16 0x0100, payload 0x10000 B @0x10 |
| `TextureEnglish.gvm` | 0x1a920 | — | 5 GVRT, all fmt 0xa08 = **C4** (CI4 font pages, 256²/128²/64²) — no CI8 page |
| `logo_e.gvm` | 0x78530 | — | 24 GVRT, all fmt 0xE = CMPR — no CI8 page |

**Honest gap (must be disclosed, not papered):** frame slot 1 = texlist entry 1
`f256_hyouji_b` (`WindowHeading.cpp:20-21`, list len 13 `:35`), TLUT = bank `0x41` =
`f256_hyouji_b.gvp` (`TWindowBase.cpp:874` loads `hud_palette_texture_filename`=
"f256_hyouji_b.gvp" to 0x41; `:888` `set_context_texture_palette_bank(1, 0x41)`). Interior
slot 11 = entry 11 `b256_mainmenu`, bank `0x44` (`:876`, `:893`). **Neither the `f256_hyouji`
texture archive (`:884` `load_disc_prs_texture(f256_hyouji_texture_file, …)` — disc-side PRS)
nor `f256_hyouji_b.gvp`/`b256_mainmenu.gvp` is in local_assets.** `hyouji_a.gvp` IS local but
is the **slot-0 (bank 0x40) palette** (`:873`, `:887`), not the frame's bank. The task premise
"9-slice texels reachable from already-local assets" therefore resolves to: **all supply
MACHINERY + geometry + tint + one real CI8 TLUT + one real CI8 256² page are local and
era-byte-true; chrome pixel art is a named stand-in** (swap-in contract in §1d).

Supply pair for R-c now: `sinbd.gvr` payload (real CI8 indices) × `hyouji_a.gvp` decoded bank
(real RGB5A3 CI8 TLUT) through the landed `gxh_pal8_clut_expand_ti8x4(lut, 2, idx, rgba, 256,
256)` — same loader grammar the logo driver's genuine V5-S2 run already uses (fopen env path,
bytes never committed). Decode anchors THIS turn (python port of the C law, stdlib only):
RGB5A3 law per `gx_logo_clut.h` (`gxh_rgb5a3_rgba8`: bit15=1 → RGB555 opaque `(v<<3)|(v>>2)`;
bit15=0 → RGBA444 `(v<<4)|v`, α=`(a<<5)|(a<<2)|(a>>1)`; BE-u16 carrier) — V-bitrep, landed 3f453c7;
anchors recomputed in rc-retype §8.1 (bank `40A37C89BD9DC619` / box `8A580ADF570EF35B` / page `A88C5A36FCE92E31`); pal[0]=(255,255,255,255), pal[255]=(0,0,0,255), 187 opaque / 69 alpha<255, 245 distinct.
Bank RGBA8 fnv `40A37C89BD9DC619`; decoded texel-box 0..96×0..96 rgba fnv `8A580ADF570EF35B`;
full 256² decoded page rgba fnv `A88C5A36FCE92E31`.

## 1b. Era 9-slice law, verbatim (TWindowBase.cpp:645-748)

`draw_window_frame` `:702-704`: `begin_screen_draw(1)` → `set_texture_list(hud_texlist)` →
`set_draw_texture_and_color(1, context->color)`; `n = (s32)frame_size[1]; n += (4-(n&3))&3;`
`:705-706`; `h = min(0.5f*n, 32.0f)` `:707-714`. Groups: top `q.v = [0, h/256]` `:715-721`,
bottom `q.v = [(96-h)/256, 0.375]` `:722-728`, middle rows `q.v0 = 0.125` step-32 loop
`:729-746` (tail row: `dy = rem*scale`, `q.v1 = (32+rem)/256` `:737-741`). Each group via
`draw_window_frame_strips` `:645-692`: `w = min(0.5f*frame_size[0], 32.0f)` `:651-655`; left
cap `x=[X, X+w]`, `u=[0, w/256]` `:656-662`; right cap `u=[(96-w)/256, 0.375]` `:663-669`;
center loop `x0 = 32+X`, `u=[0.125, 0.25]`, 32-px steps, tail `u1=(32+rem)/256` `:670-690`.

**Slice map of texel box 0..96 × 0..96 (u,v in texels):**

| texel rect | role | drawn by |
|---|---|---|
| [0,w]×[0,h] / [96-w,96]×[0,h] | TL / TR corner | top group caps `:656-669` |
| [0,w]×[96-h,96] / [96-w,96]×[96-h,96] | BL / BR corner | bottom group caps |
| [32,64]×[0,h] / ×[96-h,96] | top / bottom edge | center-loop tiles, 32-px repeat |
| [0,w]×[32,64] / [96-w,96]×[32,64] | left / right edge | middle-row caps |
| [32,64]×[32,64] | center tile | middle-row center loop (fills between edges) |

**Stretch law:** caps and full tiles are 1:1 texel↔px (w px spans w texels); the frame grows
by TILING the [32,64] edge/center band, never by stretching it; only the tail tile compresses
(`rem` px ↔ `rem/256` uv, still 1:1 at the leading edge). At `fh ≡ 0 (mod 32)` the era emits a
final **degenerate zero-height row** (`rem=0` still enters the loop, `:735-746`) — authored
faithfully below (zero-area, two zero-area tris).

Interior (slot 11) law `TWindowMenuMainMenu.cpp:340-423`: `set_draw_texture_and_color(11,
frame->color)` `:352`; header corner `u[230,248] v[0,28]` 18×28 px `:354-363`; top strip
`u[0,116] v[80,103]` full-w×23 `:366-373`; body loop `u[0,116] v[103,103+step]`, step 16 (4
when h<16), while h≥4 `:388-407`; bottom `u[0,116] v[135,174]` full-w×39 `:408-419`. Body band
**stretches horizontally** (116 texels over w px) — the one true non-1:1 slice.

## 1c. Word tables (TEX0-on, 6 w/v, POS→CLR→TEX, VTXFMT4 — rachrome §2/§3b grammar)

Concrete worked example: frame rect (50,310)-(162,406) → fw=112, n=roundup4(96)=96, w=32,
h=32; interior at same origin, w=112, inner_h=96 (body step-4 row because h−90=6 <16).
`ZB=0xC1200000` (−10.0f, DD-style `context->depth=0.1` → `z=-1.0f/depth` `:650`),
tint word 0xFFFFFFFF (§2). Host entry convention: `GX_MENU_W()` on f32 words, color words
raw, cmd raw (`gx_menu_dl.h:30-38`). Commands: one QUADS vdesc per list (era emits one
GXBegin/quad — consolidated per rachrome §3a precedent, nverts = 4·quads; never 0x98).

LIST-C — 9-slice chrome, 16 quads = 64 verts, 385 words, pad→392:
```
0x84004000,
0x42480000,0x439B0000,0xC1200000,0xFFFFFFFF,0x00000000,0x00000000, 0x42480000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x00000000,0x3E000000,
0x42A40000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E000000, 0x42A40000,0x439B0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x00000000,
0x43020000,0x439B0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x00000000, 0x43020000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3E000000,
0x43220000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3EC00000,0x3E000000, 0x43220000,0x439B0000,0xC1200000,0xFFFFFFFF,0x3EC00000,0x00000000,
0x42A40000,0x439B0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x00000000, 0x42A40000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E000000,
0x42E40000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3E000000, 0x42E40000,0x439B0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x00000000,
0x42E40000,0x439B0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x00000000, 0x42E40000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E000000,
0x43020000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3E400000,0x3E000000, 0x43020000,0x439B0000,0xC1200000,0xFFFFFFFF,0x3E400000,0x00000000,
0x42480000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x00000000,0x3E800000, 0x42480000,0x43CB0000,0xC1200000,0xFFFFFFFF,0x00000000,0x3EC00000,
0x42A40000,0x43CB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3EC00000, 0x42A40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E800000,
0x43020000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3E800000, 0x43020000,0x43CB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3EC00000,
0x43220000,0x43CB0000,0xC1200000,0xFFFFFFFF,0x3EC00000,0x3EC00000, 0x43220000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3EC00000,0x3E800000,
0x42A40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E800000, 0x42A40000,0x43CB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3EC00000,
0x42E40000,0x43CB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3EC00000, 0x42E40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3E800000,
0x42E40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E800000, 0x42E40000,0x43CB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3EC00000,
0x43020000,0x43CB0000,0xC1200000,0xFFFFFFFF,0x3E400000,0x3EC00000, 0x43020000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E400000,0x3E800000,
0x42480000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x00000000,0x3E000000, 0x42480000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x00000000,0x3E800000,
0x42A40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E800000, 0x42A40000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E000000,
0x43020000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3E000000, 0x43020000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3E800000,
0x43220000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3EC00000,0x3E800000, 0x43220000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3EC00000,0x3E000000,
0x42A40000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E000000, 0x42A40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E800000,
0x42E40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3E800000, 0x42E40000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3E000000,
0x42E40000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E000000, 0x42E40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E800000,
0x43020000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E400000,0x3E800000, 0x43020000,0x43AB0000,0xC1200000,0xFFFFFFFF,0x3E400000,0x3E000000,
0x42480000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x00000000,0x3E000000, 0x42480000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x00000000,0x3E000000,
0x42A40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E000000, 0x42A40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E000000,
0x43020000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3E000000, 0x43020000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3E000000,
0x43220000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3EC00000,0x3E000000, 0x43220000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3EC00000,0x3E000000,
0x42A40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E000000, 0x42A40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E000000,
0x42E40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3E000000, 0x42E40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E800000,0x3E000000,
0x42E40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E000000, 0x42E40000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E000000,0x3E000000,
0x43020000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E400000,0x3E000000, 0x43020000,0x43BB0000,0xC1200000,0xFFFFFFFF,0x3E400000,0x3E000000,
```
(quad order = era emission: top group TL-cap, TR-cap, tile, tail → bottom group same →
middle row 1 L-cap, R-cap, tile, tail → **degenerate row 2** (v1=v0=0.125, y=374, last 4
quads) — exactly what `:735-746` emits at fh=96. uv hexes: 0.125=0x3E000000, 0.1875=
0x3E400000, 0.25=0x3E800000, 0.375=0x3EC00000. Builder law: caps u=[0,w/256]/[(96-w)/256,96/256],
tiles u=[32/256,(32+min(rem,32))/256], v bands per group; generalize fw/fh from §1b law.)

LIST-D — interior slot-11 slices, 4 quads = 16 verts, 97 words, pad→104:
```
0x84001000,
0x42480000,0x439B0000,0xC1200000,0xFFFFFFFF,0x3F660000,0x00000000, 0x42480000,0x43A90000,0xC1200000,0xFFFFFFFF,0x3F660000,0x3DE00000,
0x42880000,0x43A90000,0xC1200000,0xFFFFFFFF,0x3F780000,0x3DE00000, 0x42880000,0x439B0000,0xC1200000,0xFFFFFFFF,0x3F780000,0x00000000,
0x42480000,0x43A90000,0xC1200000,0xFFFFFFFF,0x00000000,0x3EA00000, 0x42480000,0x43B48000,0xC1200000,0xFFFFFFFF,0x00000000,0x3ECE0000,
0x43220000,0x43B48000,0xC1200000,0xFFFFFFFF,0x3EE80000,0x3ECE0000, 0x43220000,0x43A90000,0xC1200000,0xFFFFFFFF,0x3EE80000,0x3EA00000,
0x42480000,0x43B48000,0xC1200000,0xFFFFFFFF,0x00000000,0x3ECE0000, 0x42480000,0x43B68000,0xC1200000,0xFFFFFFFF,0x00000000,0x3ED60000,
0x43220000,0x43B68000,0xC1200000,0xFFFFFFFF,0x3EE80000,0x3ED60000, 0x43220000,0x43B48000,0xC1200000,0xFFFFFFFF,0x3EE80000,0x3ECE0000,
0x42480000,0x43B68000,0xC1200000,0xFFFFFFFF,0x00000000,0x3F070000, 0x42480000,0x43CA0000,0xC1200000,0xFFFFFFFF,0x00000000,0x3F2E0000,
0x43220000,0x43CA0000,0xC1200000,0xFFFFFFFF,0x3EE80000,0x3F2E0000, 0x43220000,0x43B68000,0xC1200000,0xFFFFFFFF,0x3EE80000,0x3F070000,
```
(= header corner u[230,248]/256=0x3F660000/0x3F780000, v[0,28]; top strip v[80,103]/256=
0x3EA00000/0x3ECE0000; body step-4 row v[103,107]=0x3ECE0000/0x3ED60000; bottom v[135,174]=
0x3F070000/0x3F2E0000; u[0,116]=0x3EE80000. split-screen branch `:379-387` (u-flip, v[132,174],
42 px) deferred to the live-carrier leg — single-screen authored here.)

**Swap-in contract when `f256_hyouji` + `f256_hyouji_b.gvp` land:** word tables are
BYTE-IDENTICAL (uv law is slot-agnostic 256²); only the bind inputs change — chrome LIST-C ←
page `f256_hyouji_b` × bank `f256_hyouji_b.gvp`, LIST-D ← `b256_mainmenu` × `b256_mainmenu.gvp`
(bank 0x44). Gate cell expectations recompute from the new decode; §5 tile-index fnvs re-pin.

## 2. Tint law + first-static-frame alpha substitute

ONE color word for all bands: `set_draw_texture_and_color(1, context->color)` `:704` /
`(11, frame->color)` `TWindowMenuMainMenu.cpp:352`; era ARGB `α<<24|0xFFFFFF`
(`WindowDrawContext.cpp:75`, `TWindowMenuMainMenu.cpp:434`), wire = rotate(·) = same white
RGB at any α. **Alpha init/state chain (all read THIS turn):** `open_singleton` sets
`open_tick=0; color=-1` (`WindowDrawContext.cpp:171-172`); `set_open_tick` overwrites color
ONLY for negative tick (`WindowDrawContext.cpp:65-75`); ctor `open_tick=0`
(`TWindowBase.cpp:280`) unless card-window scale ≤0 → `open_tick=0x01000000` saturated
(`:288-289`); `get_normalized_progress` returns 1.0 for flag `0x2000` or tick≥7.5
(`:79-90`). **First static frame, instant-open path (0x2000): tick=0 passes un-offset
(`:203-205`), `set_open_tick(0)` leaves `color=-1` → tint = 0xFFFFFFFF, α=255 era-true.**
For a fade-in window frame 1 is literally α=17 (`(s32)(0−7.5f)=−7` → fade=0.5/7.5 →
`0x11FFFFFF`) and the main menu frame 1 is literally α=0 (invisible, progress=0/7.5) —
inexpressible without BP decode (p3-chrome-colors-1 §4.2), so **the substitute is the
steady-state fully-open word `C_CAP = C_FILL = C_INK = 0xFFFFFFFF`** (opaque, α byte 255).
Blend posture: replay stays `tex×color0` opaque — era blended chrome is
`GX_BM_BLEND src=4 dst=5 LO_CLEAR` (`ModelDrawContext.cpp:173-182`, cache `0x949004C0`),
no `GXSetAlphaCompare` on this path at all; texel α values are recorded in §5 for the BP-lane
but not composited now.

## 3. Last-bind coherence (rachrome §3d law — which order survives)

`gxh_dl_draw` consumes ONE bind per batch: the LAST `gx_dl_set_texture` before a
`gx_dl_call_display_list` applies to that whole batch. Surviving R-c drive:
```
gx_dl_boot();
gx_dl_set_texture(256, 256, g_rgba);                     /* REAL sinbd×hyouji_a expand   */
gx_dl_set_vtx_desc(GX_DL_VA_TEX0, GX_DL_DIRECT);         /* 6 w/v slice                  */
gx_dl_call_display_list(gx_rc_list_c, sizeof gx_rc_list_c);   /* chrome 9-slice          */
gx_dl_call_display_list(gx_rc_list_d, sizeof gx_rc_list_d);   /* interior, SAME bind     */
gx_dl_set_texture(256, 256, g_font_rgba);                /* R-b glyph rebind = new batch */
gx_dl_call_display_list(gx_menu_list_b, sizeof gx_menu_list_b);
gx_dl_flush(); gx_dl_present();
```
The 1×1 white PASSCLR bind + TEX0-off flip are DROPPED for chrome (LIST-A's flat fan/bands
are replaced by LIST-C+LIST-D). Kill-order proof for the gate: moving the CI8 bind AFTER the
LIST-C call, or merging a white bind between the two chrome lists, must trip §5 (CA-R3).

## 4. New-C verdict

**Zero new C.** Chrome legs are pure data (§1c tables) + existing functions:
`gx_dl_set_texture`, `gx_dl_set_vtx_desc`, `gx_dl_call_display_list`,
`gxh_pal8_clut_expand_ti8x4` (`gx_logo_clut.h:127+`), existing verify/sample/stats. Edits
only: `gx_menu_driver.cpp` `build_ci8_fixture` supply block ← real-file load (fopen env
grammar identical to logo driver V5-S2) + header parse (fail-loud on GVPL fmt≠2 or GVRT
fmt-low-byte≠9 or dims≠256²); new static tables in `gx_menu_dl.h`; drive reorder per §3.
If the seat prefers isolation: cap ONE named function `gx_menu_supply_real(void)` — not
required.

## 5. ±0 gate — 13 named cells (expected RGB decoded THIS turn from actual local bytes)

Cell = screen px center; texel via TI8x4 law; expected = texel RGB × tint RGB (255/255,
§2) — RGB ±0; texel α shown for the future BP leg, NOT composited now.

| cell | screen px | texel (u,v) | idx | expected RGB | texel α |
|---|---|---|---|---|---|
| G-C1 TL-corner | (66,326) | (16,16) | 2 | (0,17,17) | 219 |
| G-C2 TR-corner | (146,326) | (80,16) | 45 | (0,238,255) | 219 |
| G-C3 BL-corner | (66,390) | (16,80) | 3 | (156,189,189) | 255 |
| G-C4 BR-corner | (146,390) | (80,80) | 1 | (0,119,136) | 0 |
| G-C5 top-edge | (98,326) | (48,16) | 8 | (0,51,51) | 182 |
| G-C6 bottom-edge | (98,390) | (48,80) | 2 | (0,17,17) | 219 |
| G-C7 left-edge | (66,358) | (16,48) | 3 | (156,189,189) | 255 |
| G-C8 right-edge | (146,358) | (80,48) | 1 | (0,119,136) | 0 |
| G-C9 mid-band | (98,358) | (48,48) | 1 | (0,119,136) | 0 |
| G-C10 top-tail | (122,326) | (40,16) | 8 | (0,51,51) | 182 |
| G-D11 body | (106,363) | (58,105) | 1 | (0,119,136) | 0 |
| G-D12 header | (59,324) | (239,14) | 1 | (0,119,136) | 0 |
| G-D13 interior-bottom | (106,387) | (58,157) | 1 | (0,119,136) | 0 |

Tile-index fnv anchors (stand-in page; re-pin on swap-in): TL `A16ED63C86178DDE`
TE `34A61C780FA98CC3` TR `546C3474D8D7F70F` LE `5D41BBED2A00B403` CC `EE246B49B5CA872B`
RE `23AFBFD95BD757F4` BL `C9CE16E6A380FB27` BE `41E8086958AFC524` BR `51A829F3EC70C9BF`;
96×96 box `07D11B37ABDE67B6`.
Stats law: dl_calls≥3, vtxdesc_cmds flips TEX0 off→on once, clrpos_flushes==0,
tris_emitted = 2·(16+4+4) = 48 chrome/interior tris (4 degenerate zero-area included) + glyph
leg's prior count.

**Canaries (planted-bad MUST trip ±0 before green):**
- CA-R1 swap TL↔TR texel boxes (LIST-C quads 1/2 u-words exchanged): G-C1 reads (0,238,255),
  G-C2 reads (0,17,17) → both trip. Corner-swap detection leg.
- CA-R2 swap top-edge tile box with left-edge (C↔E band v-spans): G-C5 vs G-C7 mismatch → trips.
- CA-R3 bind-order flip (drive §3 with CI8 `set_texture` AFTER LIST-C): chrome cells render
  the 1×1/white residue → trip. Coherence leg (rachrome §3d witness).
- CA-R4 supply parse: feed `sinbd.gvr` payload with `TextureEnglish.gvm` first GVRT (C4,
  fmt≠9 low byte) → fail-loud exit, never a silent flat raster.

## 6. File list / build events / dump hook

1. `host/gx/dl/gx_menu_dl.h` — EDIT: append §1c LIST-C/LIST-D concrete arrays + builder law comment
2. `host/gx/dl/gx_menu_driver.cpp` — EDIT: real-file supply block, drive reorder §3, 13-cell ±0 gate, CA-R1..4 env branch
3. `docs/p3-rc-slice-1.md` — this sheet

Build events ≤3: (1) candidate + canaries, (2) gate fix, (3) green + preview capture.
Dump hook: `make -f host/gx/dl/gx_dl.mk menu && GX_DL_DEBUG=1 ./build/gxdl/bin/gx_menu &&
python3 host/gx/preview/tools/ppm2png.py /tmp/menu_dump.ppm /tmp/menu_dump.png`
(grammar: `sh host/gx/preview/preview.sh menu 1`; canaries: `GX_MENU_CANARY=n` rc=3/env trip).

Discipline: zero builds (object-level reads + stdlib python only), submodule untouched
@6b38b53837, disc paths never printed (path-class only), no asset bytes committed, own-path
add, never pushed, board untouched (card t_rcslice).
*Claims==stat: this file only.*
