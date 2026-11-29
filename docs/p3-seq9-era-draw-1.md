# P3-SEQ9-ERA-DRAW-1 — era logo draw law at the pin (card t_seq9eradr, ZERO-BUILD)

Era pin: submodule object `6b38b53837` (READ-ONLY; every era citation below was
re-opened same-turn via `git -C external/pso-decomp show 6b38b53837:<path>`,
object-level, immune to checkout flips). Consumed by card **t_seq9fix** (SEQ9,
BUILD SEAT) for the settled-frame render; answers the open item left by
`docs/p2-seq9-datum-1.md` ("settled plate = multi-slice assembly, era-read open
item"). Port-side citations re-opened at HEAD same-turn; prior partial cites
reused from `docs/p2-frames-spec-1.md` (F5 table) were re-read this turn.

## 1 — Slice roles: spatial tiles, not frames

`texture_logo_e_texnames[24]` (`src/pso/ui/frontend/TAdSEGAlogo.cpp:22-47`) +
descriptor `:48`, handle global `:52`. Three brand blocks share ONE descriptor
(one `load_streamed_prs_texture("logo_e", ...)` fills all 24,
`TAdSEGAlogo.cpp:103-106`): `gc_adx01..08` = indices 0..7 (`:23-30`),
`sega_logo_e01..e08` = indices 8..15 (`:31-38`), `st_logo01..08` = indices
16..23 (`:39-46`). Three-way handle identity by era construction:
`logo_texture_e_handle` = `sonic_logo_object` (`TAdSoniclogo.cpp:60`) =
`TAdADXlogo::texture` (`TAdADXlogo.cpp:65-67`), both re-handled from
`get_logo_texture_e_handle()` (`TAdADXlogo.cpp:71`).

The `01..08` numbers are GVRT stream order (dir attr 0..23), **not a temporal
sequence**: each brand's `render()` unconditionally draws ALL EIGHT of its
slices every frame via the same 8-quad mosaic table, selecting the brand by
`tex_base` alone:

| TLogo state | object | render leg | tex_base | slices | hold ledger |
|---|---|---|---|---|---|
| 4 (`TLogo.cpp:167-175`) | `TAdSEGAlogo` | `TAdSEGAlogo.cpp:66-68` `render_logo_with_default(logo_texture_e_handle, 8, -1, -150.0f)` | 8 | sega_logo_e01..e08 | fade-in 32 → 61 (`++m_wait_frames > 60.0f`, `:69-82` at `:74`) → fade-out 32 |
| 5 (`TLogo.cpp:176-184`) | `TAdSoniclogo` | `TAdSoniclogo.cpp:29-31` (…, 16, …) | 16 | st_logo01..08 | 32 → 61 (`> 0x3c`, `:32-45` at `:37`) → 32 |
| 6 (`TLogo.cpp:185-192`) | `TAdADXlogo` | `TAdADXlogo.cpp:32-34` (…, 0, …) | 0 | gc_adx01..08 | 32 → 61 (`> 60.0f`, `:36-49` at `:41`) → 32 |

Scene chain: state 0 spawns SEGA first (directly or after `TAdVIConfigGC`,
`TLogo.cpp:136-157`); done-flags hand off: `is_sega_logo_done`
(`TLogo.cpp:60`, set by `TAdSEGAlogo.cpp:56-59`), `TLogo::request_exit`
(`TLogo.cpp:108-111`, called `TAdSoniclogo.cpp:39`), `TAdADXlogo::done`
(`TAdADXlogo.cpp:22-25`, consumed `TLogo.cpp:64/186`); state 7 exits to
`request_main_phase(0xA)` (`TLogo.cpp:193-195`). Boot order = SEGA → Sonic
Team → ADX. The fade legs are the ONLY per-frame animation: `TScreenFadeIn`
alpha 255 −8/tick (32 ticks, `src/pso/system/TScreenFadeController.cpp:85-91,
97-106`), `TScreenFadeOut` 0 +8/tick (`:61-67,73-82`), both parented to
`tl_fade` regardless of arg (`:61/:85`; layers `TMainTask.h:48` tl_00 logos,
`:65` tl_fade); overlay = full 640×480 color quad, depth −10, skipped at
alpha 0 (`TScreenFadeController.cpp:30-59`). Era tick = retrace-gated present
(`src/pso/render/gjSystem.c:34/71/108-116`). Color arg −1 → white modulate
(byte-swapped `0xFFFFFFFF`, `src/pso/ui/window/TWindowSubStatusDisp_803DEE6C.cpp:123`
via `TitleBackground.cpp:29`), 1-stage `GX_MODULATE` + opaque blend
(`src/pso/render/ScreenPrimitiveDraw.cpp:22-25,83-94,119-126`;
`begin_screen_draw(0)` = `TWindowSubStatusDisp_803DEE6C.cpp:21-28`).

## 2 — Draw geometry: fixed pixel rects, everything 1:1, nothing scaled

`render_logo_with_default` (`src/pso/ui/frontend/TitleBackground.cpp:58-60`) =
`draw_title_background_quads(..., mode 0, ...)`: loop `i=0..7`
(`TitleBackground.cpp:28-39`) over the static table `title_background_tiles[8]`
(`:43-52`, verbatim, offsets static 0.0f `:19-22`):

| i | {x,y,w,h,tex} | brand slice k=tex | screen rect (px) |
|---|---|---|---|
| 0 | {0x200,0x180,0x80,0x80,7} | e08 | (512,384)-(640,512) |
| 1 | {0x200,0x100,0x80,0x80,6} | e07 | (512,256)-(640,384) |
| 2 | {0x200,0x80,0x80,0x80,5} | e06 | (512,128)-(640,256) |
| 3 | {0x200,0x0,0x80,0x80,4} | e05 | (512,0)-(640,128) |
| 4 | {0x0,0x100,0x100,0x100,1} | e02 | (0,256)-(256,512) |
| 5 | {0x0,0x0,0x100,0x100,0} | e01 | (0,0)-(256,256) |
| 6 | {0x100,0x100,0x100,0x100,3} | e04 | (256,256)-(512,512) |
| 7 | {0x100,0x0,0x100,0x100,2} | e03 | (256,0)-(512,256) |

Each quad carries UVs exactly (0,0)-(1,1) (`TitleBackground.cpp:34-37`), and
`draw_textured_quad_at_depth` (`TWindowSubStatusDisp_803DEE6C.cpp:42-62`) sends
vertices `q[0..3]·z` at `z = −1/depth`; with `depth = −150.0f` the double
inversion (`TitleBackground.cpp:38`) lands at z=−150, and the screen-space
matrix (`src/pso/render/ScreenSpaceMatrix.cpp:13-27`) × the perspective divide
(`src/pso/render/GinjaPerspective.cpp:38-41`, `inv_screen_scale`) cancel:
**tile coords ARE framebuffer pixels** — port-proven integer 1:1 up to a ~2px
global constant offset (`host/gx/dl/gx_logo_driver.cpp:1255-1263`, L9-S1(A)).

Slice dims (re-verified against `docs/p2-frames-spec-1.md` F5 rows :276-283):
`sega_logo_e01..e04` = 256², `e05..e08` = 128², all fmt word `0x0000000E`
(= `GX_TF_CMPR`, `libs/dolphin/include/dolphin/gx/GXEnum.h:151`; table
`frames-spec:297`). Rect size == texel size on every tile ⇒ **every slice
draws 1:1; the era scales NO logo slice at any phase**. Logical grid 640×512;
the 480-row field clips 32 rows of the e08 tile strip (port cover receipt
`gx_logo_driver.cpp:1120-1140`, L9-C1). Tiles disjoint ⇒ order-insensitive
geometry (same receipt `:1123-1127`).

## 3 — GX filter mode: LINEAR/LINEAR + CLAMP/CLAMP — LOUD vs the port's nearest draw

Per quad: `set_draw_texture_and_color` → `load_list_texture(idx, 0, 0, 0)`
(`TWindowSubStatusDisp_803DEE6C.cpp:121-124`). `load_list_texture`
(`src/pso/render/GinjaDrawUtil.cpp:107-126`) rebuilds a `GXTexObj`
(`:22`, a zero-cleared global) every call:
- **Wraps**: literal args `0,0` at `:122` → `GXTexWrapMode` at this pin is
  `GX_CLAMP=0, GX_REPEAT=1, GX_MIRROR=2`
  (`libs/dolphin/include/dolphin/gx/GXEnum.h:182-187`) ⇒ **S=CLAMP, T=CLAMP**.
- **Format**: `(GXTexFmt)surface->header.format` = 0xE = `GX_TF_CMPR`
  (`GinjaDrawUtil.cpp:122-123`; enum `GXEnum.h:151`) — the GX hardware CMPR
  fetch, no CPU unpack in the era.
- **Filters**: the logo chain contains **no `GXInitTexObjLOD` call at all** —
  the only one in the whole pin is the debug font (`src/pso/render/DebugFont.cpp:147`).
  What `GXInitTexObj` bakes by default (SDK source at this pin,
  `libs/dolphin/src/gx/GXTexture.c`): `memset(t,0,0x20)` (`:181`),
  magFilter bit-4 field set to 1 (`:184`) — and that field means
  `(mag_filt == GX_LINEAR)?1:0` (`:283`) ⇒ **MAG = GX_LINEAR**; non-mipmap
  min bits 5-7 = `0x80>>5` = 4 (`:203`), and the min-field encoder maps
  `GX2HWFiltConv[GX_LINEAR] = 4` (`:51`, `:285`) ⇒ **MIN = GX_LINEAR**.
  (Mipmap-TRUE variant would be `GX_LIN_MIP_LIN`, `:191` — linear family
  either way.) `GXInitTexObjCI` funnels through `GXInitTexObj` (`:262`) ⇒ the
  CI/direct branch at `GinjaDrawUtil.cpp:117` cannot change the conclusion.

**🔊 CONTRADICTION (render-faithfulness):** the era logo textures are never
NEAREST-filtered — GX samples CMPR with **bilinear min+mag, clamp/clamp** —
while the port's current draw path samples CPU-expanded RGBA8 at integer cell
centers (nearest-equivalent; L8-P1 `gx_logo_driver.cpp:995-1010`) or, in the
superseded SEQ-3 canvas regime, stretches a 256² texture over the full
640×480 quad (`:1224-1226`, 2.5×/1.875× upscale — a scale the era never
applies). At exact integer 1:1 texel-center alignment bilinear ≡ nearest, so
this cannot cause the 13-px comb (decode-side per `p2-seq9-datum-1.md` §3),
BUT with the era's ~2px fractional global offset the console's bilinear blend
is what produces the owner reference's "smooth edges / neutral zoom"
(`p2-seq9-datum-1.md`:21-23). A faithful SEQ9 render should sample CMPR
LINEAR@CLAMP at native 1:1 rects; nearest-blit is defensible only as a pinned
deviation.

## 4 — SETTLED plate composition (answers the datum open item)

The settled SEGA wordmark = **one frame of TLogo state 4 during the 61-tick
hold (fade alpha 0)**: ALL EIGHT sega slices composited in a single pass on
the §2 table — no animation, no per-frame slice progression. Assembly law:
- **Wordmark body = 4 slices**: e01 (0,0) + e03 (256,0) + e02 (0,256) + e04
  (256,256) tile a 512×512 block at 1:1, integer offsets, UV full-extent.
  Ink crosses x=256 on 45 rows, edge sums 0 at every slice boundary,
  ink band rows 177..275 (`gx_logo_driver.cpp:1266-1271`, L9-S1(B), landed
  decode law). `sega_logo_e04` "decoding as a fragment" (`datum:43-44`) is
  exactly right: e04 is the bottom-right QUADRANT of the wordmark block.
- **Right column = 4 blank pad strips**: e05..e07 share one content hash
  (`0x5B73ADEAFF301D0C`) with `gc_adx07`/`st_logo05..07`, e08 shares
  `0xC8D2B06B7CF1BB0C` with `gc_adx08`/`st_logo08` (F5 :274-291, re-read this
  turn) — identical padding across all three brand plates; zero ink there
  ("x=512 total 0", `gx_logo_driver.cpp:1269`).
- Clear color black (`TLogo::init_logo_scene` → `set_copy_clear_color_argb(0,
  0, 0)`, `src/pso/ui/TLogo.cpp:69`); visible art field is white with the blue
  mark (L9-U1 footage-anchored: white field ≈94.7%, ZERO R-dominant px,
  `gx_logo_driver.cpp:1439-1444`).

So: **multi-slice assembly, four scaled-nothing 256² slices at fixed offsets
(0,0)/(256,0)/(0,256)/(256,256), plus four blank 128² strips filling
512..640**; single scaled slice is WRONG (the rejected HEAD render presented
e01 alone — "just the S").

## 5 — Preview-gap spec (for t_seq9fix BUILD SEAT; nothing built here)

Today's gap: subject `frames-genuine` (`host/gx/preview/preview.sh:19-28,
129-171`) ends each iteration on the single-slice `sega_logo_e01` present
(preview.sh:22; driver slots {0,8}, `gx_logo_driver.cpp:991`), and with
caller env `GX_FRAMES_EXIT` inherited (:148-150) the final present is the
L9-F1 TERMINAL ALL-BLACK faded frame (`gx_logo_driver.cpp:1586-1597`). No
subject ever presents the settled plate; the only native full-plate artifact
is the CPU-drawn machine-local `/tmp/cla/seq_sega_composite.png` (:1288) —
not a GPU present — and L9-S3 says eyeball verdicts go to the capture-model
`/tmp/cla/seq_sega_composite_capture.png` (:1423, 2-row box-average + ±1
noise = footage analog; the raw digital frame's comb is expected to collapse
to gloss there, delta ≤140, zero-frac exactly 0.000).

Spec: extend `frames-genuine` with a caller env **`GX_FRAMES_SETTLED=1`**
(inherit-by-environment grammar identical to `GX_FRAMES_EXIT`,
preview.sh:148-150; keep the fail-closed local_assets posture — supplies =
the `GX_LOGO_GVR`/`GX_LOGO_GVP` + `GX_FRAMES_GVM`/`GX_FRAMES_SLICES` files in
the `host/bringup/local_assets/` path class, names per preview.sh:117-118,
135-136). Driver, when set, must make its LAST `render_tick` a **native-
resolution GPU present of the §4 settled plate** — 8 quads (or equivalent) at
the §2 rects, white modulate, fade alpha 0, CMPR texture objects under
LINEAR@CLAMP (§3), no canvas-duplication stretch (SEQ-3 forbidden), no
CPU-only PNG substitution. Expected artifact: the dump-hook backbuffer
`/tmp/logo_dump.ppm` → **`$OUTDIR/logo_dump-iter<i>-<stamp>.png`**, OUTDIR
default `/tmp/preview-frames-genuine-<stamp>` (preview.sh:57,212,270);
optional window-id capture `frames-iter<i>-window-<stamp>.png` (preview.sh:284)
when TCC preflight passes. Owner eyeball criteria: full blue-on-white SEGA
wordmark across all four quadrants, no seam discontinuity at x=256/512 or
y=256, smooth (bilinear) edges, blank 128-px right column, bottom 32 rows of
the e08 strip clipped at the 480 field.

## 6 — Open questions (separate from findings)

1. **header.flags provenance**: `GinjaSurfaceState::header.flags` (bits
   0x8000 CI-branch, 0x80000000 mipmap) comes from `init_texture_header_and_alloc`,
   body NOT decompiled at this pin (`frames-spec` F4:220-224) — branch and
   mipmap are unproven from era source; the LINEAR conclusion is robust across
   all four combinations (GXTexture.c:184/189-191/203, :262).
2. **Tile-rect y-orientation** (y=0 top vs bottom): the era gives numbers only;
   y-down + 480-clip adopted from the port's ±0 native-composite receipts
   (`gx_logo_driver.cpp:1131-1178`). No era footage witness yet pins it
   independently; re-confirm at the settled preview.
3. **Decode-law delta (13-px comb)** stays SEQ9-fix scope; this sheet confirms
   the draw law cannot explain it (§2/§3).
4. Whether the owner expects the **~2px fractional offset + bilinear seam
   blend** reproduced, or accepts integer nearest at 1:1 (§3 LOUD) — owner
   eyeball call on the settled preview.
5. Whether e05..e08 pads are "unused frames" or intentional fill: F5 dup-hash
   structure + zero ink support intentional padding; no era comment exists.
6. `present_interval` value feeding `set_present_interval` (gjSystem.c:34) at
   logo boot: 30-Hz era tick assumed from `gx_logo_driver.cpp:1544`'s citation,
   not re-derived from boot config at this pin.

## Deviations introduced

None — zero builds, zero launches, one doc (own-path add). Era submodule read
object-level only at 6b38b53837; disc-image path never printed; local_assets
referenced by path class + tracked-name only; reused cites (frames-spec F5,
datum §1/§3, L9 receipts) all re-opened same-turn before restating.

## ERRATA (t_decodfix build seat, 2026-11-29 — append-only)

1. **Hardware-order citation INVERTED** (claim inherited from
   `docs/p2-seq9-datum-1.md` §2 "SPEC ORDER (YAGCD CMPR / dolphin
   TextureDecoder: tile sub-blocks TL,BL,TR,BR)"): dolphin-emu
   `TextureDecoder_Common.cpp` `TexDecoder_DecodeTexel` CMPR places sub-blocks
   `blkOff = (blkT<<1) + blkS` = **row-major TL,TR,BL,BR** — the port's landed
   placement order was always CORRECT; what the port had wrong was the
   row-byte **index bit order** (LSB-first read vs MSB-first hardware law,
   fixed this event — datum §6). Any sheet row citing "TL,BL,TR,BR as the
   dolphin/spec order" is void.
2. §3's "this cannot cause the 13-px comb (decode-side per datum §3)" — the
   draw-law conclusion stands (nearest-vs-LINEAR explains the HARDNESS of the
   rows, not their existence); "decode-side" now resolves per datum §6: bands
   = era-authored (unmoved), edge columns = bit-order defect (fixed). §6 Q3's
   "decode-law delta" open item is CLOSED for the bit-order class.
