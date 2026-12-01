# P3-CHROME-COLORS-1 — era color truth for menu-window chrome (zero-build, 2026-11-28)

Evidence sheet so R-b/R-c bind **era words**, not R-a's synthetic gate placeholders
(p3-rachrome-1 §3). Submodule `external/pso-decomp` READ-ONLY, every cite below read via
`git show 6b38b53837:<path>` object-level THIS turn (checkout untouched). All wire words
in §4 computed this turn with `((c&0xFFFFFF)<<8)|(c>>24)` — the era emit rotation, verified
verbatim at `src/pso/render/ScreenPrimitiveDraw.cpp:161` (`GXColor1u32(((color & 0xFFFFFF)
<< 8) | ((color & 0xFF000000) >> 24))`) and `src/pso/ui/window/TWindowSubStatusDisp_803DEE6C.cpp:123`.

**Word conventions (both live in era code — do not conflate):**
- *Era ARGB32* (`A<<24|R<<16|G<<8|B`): every color constant/literal in ui code, passed to
  `set_draw_texture_and_color` / `draw_window_text` / `draw_menu_font_string`. Rotated to
  wire at emission.
- *Wire RGBA32* (`R<<24|G<<16|B<<8|A`): what CLR1U32 records carry; what our decoder reads
  raw as `0xAARRGGBB`-numeric (p3-rachrome-1 §2).
- **Exception:** `draw_viewport_fill`'s `fill_color` is written **raw** at
  `src/pso/unk/TLobby_801E2F94.cpp:285` (`gx_write_u32(*(u32 *)cols)`, no rotation — contrast
  `draw_strip_swap_color` `:221-245` which pre-rotates for this same raw path). So
  `fill_color` is stored ALREADY wire-order (death tint packs R=255 in the MSB:
  `TScreenFadeController.cpp:114` `color[0]=255`, packed `color[0]<<24|…` per unpack law
  `:142-146`, max alpha 128 at `:123-124` → wire `0xFF000080` = red A=128).

## 1. The interior: TEXTURE, not flat color; the "dark semi-transparent blue" is texel art

Per-window frame + interior (the visible box) is drawn entirely as **textured CI8 quads**
tinted by ONE constant color word per window; no flat interior fill exists in the window
draw methods:

- `src/pso/ui/window/TWindowBase.cpp:696-748` `draw_window_frame`: `:702` `begin_screen_draw(1)`
  → `:703` `set_texture_list(hud_texlist)` → `:704` `set_draw_texture_and_color(1, context->color)`
  → 3 strip groups (`:721/:728/:743` via `draw_window_frame_strips` `:645-692`) = 9-slice
  frame from **texel box 0..96 × 0..96** of slot 1 (u/v ∈ {0, w/256, 0.125, 0.25, 0.375} —
  32-px corner/edge tiles). One color word for ALL bands.
- `src/pso/ui/window/TWindowMenuMainMenu.cpp:340-423` `draw_frame` (in-game main menu):
  `:350-352` `begin_screen_draw(1)` + `hud_texlist` + `set_draw_texture_and_color(11, frame->color)`
  — full-width horizontal slices: header corner u∈[230,248] v∈[0,28] (`:358-361`), top strip
  v∈[80,103] (`:371-373`), tiled body v∈[103,119] step-16 (`:404-406`), bottom v∈[135,174]
  (`:417-419`). **The window interior IS the body slice of slot-11 art** — flat-color interior
  is our R-a substitute, not era.
- `context->color` origin: `WindowDrawContext.cpp:172` `this->color = -1;` / `:272`
  `color = 0xFFFFFFFF;` (default opaque white); fade-in law `:75`
  `color = (static_cast<u32>(255.0f * fade) << 24) | 0x00FFFFFF;` — same law in
  `TWindowMenuMainMenu.cpp:434` `r->color = ((s32)(255.0f * get_transition_progress()) << 24) | 0xFF0000 | 0xFFFF;`.
- `hud_texlist` identity: `TWindowBase.cpp:159` (definition), `:885` `hud_texlist = &f256_hyouji_texlist;`
  — chrome art rides the **f256_hyouji** CI8 GVR class (p2-oracle-1 §2: `hyouji_*`/`mainmenu`
  0x10000 @256² fmt 9). Texture supply law: `ScreenPrimitiveDraw.cpp:62-64` `GXInitTexObjCI(…,
  (GXCITexFmt)header->format, …, context->tlut_name)` → `:69` `GXLoadTexObj(…, GX_TEXMAP0)`.
- Backdrop dim (screen darkening around menus): `TWindowCtrlMain.cpp:521-643`
  `draw_menu_backdrop_gradients`: 4 black gradient strips `colors[0..3] = 0xFF000000` era ARGB
  (`:544-547`, via `draw_strip_swap_color` pre-rotation → wire `0x000000FF`; transparent end
  `colors[2]=colors[3]=0` `:568-569`) + slot-11 band quads `:590-626` tinted `a | 0xFFFFFF`
  (`:592-593`, `a = (s32)(255.0f * alpha) << 24`), alpha ramp law `update_fade_alphas`
  `:680-698` (±0.09/frame, clamp [0,1]).

**Alpha/blend law (verbatim, era draw sites):**
- `ScreenPrimitiveDraw.cpp:21-24` `setup_blended_textured_draw` → `apply_blended_blend_mode`
  `:109` `void apply_blended_blend_mode() { apply_cached_blend_mode(1); }`.
- `src/pso/render/ModelDrawContext.cpp:173-182`:
  `:178` `GXSetBlendMode(GX_BM_BLEND, (GXBlendFactor)src, (GXBlendFactor)dst, GX_LO_CLEAR);`
  (enable) / `:180` `GXSetBlendMode(GX_BM_NONE, …)` (opaque). src/dst decoded from cache bits
  `:175-176` (`(v & 0xE0000000) >> 29`, `(v & 0x1C000000) >> 26`).
- Cache defaults: `ModelDrawContext.cpp:152` `context->blend_mode = 0x949004C0;` → src=4, dst=5
  = `GX_BL_SRCALPHA`/`GX_BL_INVSRCALPHA`; `src/pso/render/render_util.cpp:286`
  `void set_default_alpha_blend() { set_color_blending_mode(0, 8); set_color_blending_mode(1, 6); }`
  → via `gx_blend_mode_table {255,255,6,2,7,3,5,3,4,2,1,0}` (`ModelDrawContext.cpp:184`) sets the
  same SRCALPHA/INVSRCALPHA pair. So blended chrome = **dst = src·srcA + dst·(1−srcA)** with
  srcA = TEV output alpha = texel_a × color0_a (stage-1 MODULATE, `ScreenPrimitiveDraw.cpp:124-125`).
- **`GXSetAlphaCompare`: ZERO era calls on any chrome/screen-prim path.** Grep at pin: only
  `src/pso/render/ChunkModelDraw.cpp:466` (3D models) + SDK init
  `libs/dolphin/src/gx/GXInit.c:321` `GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);`
  — always-pass. No alpha discard anywhere in menu chrome.
- Opaque branches on the same wire: `begin_screen_draw(0)` / flags without bit2 →
  `apply_opaque_blend_mode` (`ScreenPrimitiveDraw.cpp:107`) → `GX_BM_NONE` (`ModelDrawContext.cpp:180`).

**Answering the task questions:** the 4 bands (TWindowBase frame) / 5 slices (main menu) share
**ONE color word** (era `context->color`/`frame->color`, white RGB with animated alpha); any
per-band color variation comes from the **texture art** (slot 1 / slot 11 of f256_hyouji CI8),
not from per-band words. Interior = texture slice (flat only for the optional full-screen
`fill_color` overlay, default OFF: `TWindowCtrlMain.cpp:802` `fill_color = 0;`, early-out `:497-499`).

## 2. Menu-font / 'Presented by'-adjacent text colors (draw_menu_font path)

Path: `draw_menu_font_string(s, color, …)` `src/pso/ui/font/TNECFontEORFunction.cpp:419-488`
→ `bind_menu_font_glyph` `:401-411` → `:407` `set_draw_texture_and_color(entry->page, color)`
→ CLR1U32 words = rotate(color) (`TWindowSubStatusDisp_803DEE6C.cpp:123`). `draw_window_text`
`src/pso/ui/window/TWindowSubStatusDisp_8024FBA8.cpp:86-182` feeds the same `bind_menu_font_glyph`
(`:166`). `TWindowCtrlMain::render` pre-arms blend: `:482` `set_default_alpha_blend()`.

Inline color words — `parse_text_control_codes` (`TNECFontEORFunction.cpp:76-100`): `\tC0`..`\tC9`
→ `text_control_color_palette` (`:31-34`, era comment "ARGB"): `0xFF000000, 0xFF0000FF,
0xFF00FF00, 0xFF00FFFF, 0xFFFF0000, 0xFFFF00FF, 0xFFFFFF00, 0xFFFFFFFF, 0xFFFF8080, 0xFF8080FF`;
`\tCG` → `TWindowCtrl::get_pulse_color()` (`src/pso/ui/window/TWindowCtrl_80145A28.cpp:5-10`,
fallback `return -0x1600;` = `0xFFFFE9F0`; live value is a per-frame animated field).

Default/caller words: `draw_menu_font_string_white` → `draw_menu_font_string(text, -1, …)`
(`:507`); frontend strings (`TAdAgreementBaseGC.cpp:45`, `TAdEnterBaseGC.cpp:309`,
`TAdEnterSerialAccessGC.cpp:446-447` — the 'Presented by'-adjacent agreement/serial screens)
all pass `-1` = `0xFFFFFFFF`; TDLGraph label: shadow `0xFF000000` × 8 offsets + top `0xFFFFFFFF`
(`src/pso/render/TDLGraph.cpp:242-252`). Heading tabs: white/gray/black per state
(`HeadingEntry.cpp:79/:81/:86`), tab chrome = slot 1 × `context->color` (`:29`). Main-menu
row labels: white `0xFFFFFF` / disabled `0x686868` + fade alpha (`TWindowMenuMainMenu.cpp:50-59`),
selected-kind tints `0xFFFF6121` / `0xFF51EAFF` (`:63/:67`) with TLUT bank swap `:62/:66/:84`
(`set_context_texture_palette_bank(2, 0x4B|0x4C)` → `GinjaTextureHeader.cpp:30-32`).

**Not RGB565:** glyph TLUT is **RGB5A3** — `init_and_load_tlut(0, 2, 0x80, menu_font_palette)`
(`TNECFontEORFunction.cpp:57`; format arg 2 = `GX_TL_RGB5A3` per `libs/dolphin/include/dolphin/gx/GXEnum.h:783-785`
IA8=0/RGB565=1/RGB5A3=2; 0x80 bytes = 64 entries). Code-literal entries
`TNECFontEORFunction.cpp:554-557`: `menu_font_palette[0..3] = 0xFFF, 0x3FFF, 0x5FFF, 0x7FFF`
(opaque RGB555 half: a cyan→white R-ramp rgb(25,255,255)→(255,255,255), computed this turn);
rest zero = RGB555 black until `.fon`/`.gvp` upload rewrites them (`S18all04.fon` `:541`;
GVPL palettes format carried from chunk header `GinjaTextureHeader.cpp:48`; inversion law for
translucent copy `TLanguageFontPalette.cpp:19-28`). **'Presented by' itself is NOT drawn text
anywhere in src** (grep `Presented` → zero hits): title art quads
`src/pso/ui/TitleTextures.cpp:22-45` bind title GVR slots 1/2 tinted `-1` (white) — the letters
are baked texels (disc-side, out of reach this lane).

## 3. Bindable-slot color table (era ARGB → wire RGBA32, all computed this turn)

α in tint words = `255·fade` (animate). "Bind" column = our slot names from
`host/gx/dl/gx_menu_dl.h` (GX_MENU_C_FILL/C_CAP/C_INK) and R-c adds.

| Slot | Era ARGB word | Wire RGBA32 | Meaning / cite |
|---|---|---|---|
| C_CAP (4 bands, all) | `α<<24 \| 0xFFFFFF` | `0xFFFFFF00\|α` → opaque `0xFFFFFFFF` | `WindowDrawContext.cpp:75/:272`, `TWindowBase.cpp:704`; R-a's white tint word IS era-true (art missing) |
| C_FILL (interior) | — (no era word; texture) | interim `0xFF282828` (era-adjacent gray) | slot-11 body slice `TWindowMenuMainMenu.cpp:404-406`; scanline-era literal `0x282828` `TWindowBase.cpp:585-587` |
| Backdrop band tint | `α<<24 \| 0xFFFFFF` | `0xFFFFFFFF` @α=255 | `TWindowCtrlMain.cpp:592-593` |
| Backdrop dim strips | `0xFF000000`→`0x00000000` | `0x000000FF`→`0x00000000` | `TWindowCtrlMain.cpp:544-547/:568-569` via swap `TLobby_801E2F94.cpp:229-234` |
| Separator lines (G1/R-c) | `α<<24 \| 0x00EDFF` | `0x00EDFF00\|α` → `0x00EDFFFF` | `TWindowCtrlMain.cpp:632` `lcolors[1] = lcolors[0] = a \| 0xEDFF;` |
| Scanline sweep peak | `0xA0282828` (α=2·160·…) | `0x282828A0` | `TWindowBase.cpp:387-392/:593`; theme-gated `:378-382/:616-620` |
| Death-tint viewport fill | raw wire-order `0xFF000000\|α` | (no rotation!) max `0xFF000080` | `TScreenFadeController.cpp:114/:123-132`, raw path `TLobby_801E2F94.cpp:285` |
| C_INK (glyph color0) | `0xFFFFFFFF` | `0xFFFFFFFF` | `TNECFontEORFunction.cpp:507` (`-1`) |
| Text `\tC0`..`\tC9` | palette §2 | `0x000000FF 0x0000FFFF 0x00FF00FF 0x00FFFFFF 0xFF0000FF 0xFF00FFFF 0xFFFF00FF 0xFFFFFFFF 0xFF8080FF 0x8080FFFF` | `TNECFontEORFunction.cpp:31-34` |
| `\tCG` pulse | live field / fallback `0xFFFFE9F0` | `0xFFE9F0FF` | `TWindowCtrl_80145A28.cpp:5-10` |
| Heading disabled | `0xFF909090` | `0x909090FF` | `HeadingEntry.cpp:81` |
| Heading active/inactive | `0xFFFFFFFF`/`0xFF000000` | `0xFFFFFFFF`/`0x000000FF` | `HeadingEntry.cpp:79/:86` |
| Menu label gray (disabled) | `0xFF686868` | `0x686868FF` | `TWindowMenuMainMenu.cpp:52/:59` |
| Menu select orange | `0xFFFF6121` | `0xFF6121FF` | `TWindowMenuMainMenu.cpp:63` |
| Menu select cyan | `0xFF51EAFF` | `0x51EAFFFF` | `TWindowMenuMainMenu.cpp:67` |
| Selection bar tint | `-1` | `0xFFFFFFFF` | `TWindowBase.cpp:316` `set_draw_texture_and_color(2, -1)` |
| Scrollbar tint | `-1` | `0xFFFFFFFF` | `TWindowDD_WS_ScrollBar.cpp:131` |
| WS layout entry color | `window_dd_color_white/black` | `0xFFFFFFFF` / `0x000000FF` | `TWindowDD.cpp:75-76`, users `TWindowDD_WS_Word.cpp:33/:462/:468`, `TWindowDD_WS_String.cpp:88/:114` |

Glyph palette (TLUT, RGB5A3 16-bit, NOT wire words): `0xFFF→rgb(25,255,255)`, `0x3FFF→(123,255,255)`,
`0x5FFF→(189,255,255)`, `0x7FFF→(255,255,255)`; effective ink = palette ⊗ color0 (MODULATE
`ScreenPrimitiveDraw.cpp:124-125`) — under a synthetic all-white bank, ink == color0.

## 4. What CANNOT be era-true yet + named honest interim

1. **Chrome art pixels** (f256_hyouji CI8 texels + GVPL RGB5A3 palette = the actual blue/
   bevel colors of bands and interior): need disc-byte texture supply + TLUT replay
   (M2/L7 leg exists for CI8 — but the chrome GVR has not been re-decoded through the oracle
   leg; no disc paths touched this lane). Path-class: `hyouji_*`/`mainmenu` 0x10000@256² CI8.
2. **Any alpha compositing** (the semi-transparency itself): replay has **no BP decode**
   (`p3-first-window-1` B1: "BP regs: none"; blend lives in BP registers, not the DL stream)
   and `gx_dl_metal.m` runs a fixed last-bind, tex×color0 shader (`:78`) — the era blend pair
   `GX_BM_BLEND/SRCALPHA/INVSRCALPHA` cannot be expressed. Last-bind law: `gxh_dl_draw` uses
   ONE bind per batch (p3-rachrome-1 §3d coherence note).
3. **Interim (named, all OPAQUE α=255):** C_CAP = `0xFFFFFFFF` (era-true word; appearance
   wrong until (1)); C_FILL = `0xFF282828` (era-adjacent scanline gray — era has NO flat
   interior word); C_INK = `0xFFFFFFFF` (era-true); R-c separators = `0x00EDFFFF` (era-true);
   text palette per §3 (era-true); R-a's current black interior `0xFF000000` and green test
   ink `0xFF00FF00` (wire `0x00FF00FF`) are synthetic gate values — REPLACE with the §3 words
   at R-b/R-c bind time; green ink stays legal only inside canaries.

Discipline: zero builds (reads + one python table calc), submodule untouched (object-level
reads only at `6b38b53837`), no disc paths (path-class names only), own-path add, never
pushed, board untouched (card t_chromecolors).
*Claims==stat: this file only.*

## ERRATA (2026-11-30) — append-only (audit-4 §2 erratum :145-147; morning-pack §5 overnight item)

- **`0xFFF` R-component: 25 → 24.** :109 and :143 `rgb(25,255,255)` — "25" fails ALL three laws;
  correct value **24** (audit-4 :145-146: 3×255/31 = 24.67 u8-trunc; bitrep 24|0=24). Cited, not
  recomputed here.
- **CONVICTED-POLARITY STAMP — a3-consuming rows only: :108-109, :143-144, :149.** The
  `menu_font_palette[0..3]` decode ("opaque RGB555 half" reading), the glyph-palette decode tuple, and
  the §4.1 "actual blue/bevel" GVPL RGB5A3 prose all ran the now-CONVICTED landed polarity (owner
  conviction 2026-11-30; :149 ride-class per audit-4 :146-147). Gate authority:
  **docs/p3-rc-retype-1.md §8 (ACCEPTED, 7d8e25d)** + **docs/p3-a3-fix-1.md §2c V-bitrep table**.
  Non-a3 rows (era ARGB→wire words §3, blend/alpha laws) unaffected — no stamp.
- History kept: original rows retained verbatim as landed-era record, not seat input (rc-retype §8 idiom).
