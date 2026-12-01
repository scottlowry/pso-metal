# P3-ERA-COLOR-CENSUS-1 — zero-build era-true color VALUES reachable without owner supply (card t-era-color-census, 2026-12-01)

Parallel to the first visible-milestone build (v8 + T2, ~1-2 seats away): every value below is
reachable at the pin today; the owner-facing artifact must bind ONLY these or mark the rest
supply-gated. Repo HEAD `31c7042` re-resolved same-turn (`git rev-parse`); submodule
`external/pso-decomp` detached @`8369a016f` same-turn (`git submodule status`), every era cite
`git show 8369a016f:<path>` object-level THIS turn. Host-code files NOT read this lane (seat lane
mid-flight owns them; 13 dirty v6 files untouched); asset reads = landed `local_assets` path-class,
stdlib python, bytes never committed. Settled datum honored: **menu chrome interior = CI8 9-slice ×
single white tint + animated alpha — no color word exists; texture-supply asks, not color swaps.**

## 0. LAW SPACE

Witness law (landed law post-Scott-ruling; a3-fix flips decoder code to it — `docs/p3-rgb5a3-witness-1.md`
§2 table, right column): BE-u16 entry, **bit15=1 → opaque RGB555** (5-bit bit-rep `(v<<3)|(v>>2)`),
**bit15=0 → RGBA444** α=`(v>>12)&7` → `(a<<5)|(a<<2)|(a>>1)`, RGB nibbles `<<4|`. Pre-ruling landed
code is INVERTED on the sign bit; nothing below decodes through it. Every u16→RGBA8 pair in §2/§3 is
**DECODE-CLAIM** until byte-cross-checked (byte class below is decode-independent; pixel anchors
against owner footage do NOT exist yet — supply A-3). ARGB8 wire values (`0xAARRGGBB` u32 color args)
are byte-order facts, not decodes: era swaps ARGB→RGBA at `ScreenPrimitiveDraw.cpp:161` /
`ScreenQuadDraw.cpp:118` @pin.

## 1. ERA-SOURCE COLOR CONSTANTS (decomp @8369a016f, file:line verbatim)

Title/menu/logo chain:
- `src/pso/ui/TLogo.cpp:69` — `set_copy_clear_color_argb(0, 0, 0)` → clear ARGB `0x00000000` (black field).
- `src/pso/ui/frontend/TAdSEGAlogo.cpp:67`, `TAdSoniclogo.cpp:30`, `TAdADXlogo.cpp:33` —
  `render_logo_with_default(…, tex_base, -1, -150.0f)`: color arg **−1 = white modulate** (swap law
  §0 → RGBA `0xFFFFFFFF`); all logo slices draw white-tinted, art is in CMPR texels.
- `src/pso/ui/TitleTextures.cpp:28,36` — `set_draw_texture_and_color(1, -1)`, `(2, -1)` — title
  overlay quads, same white modulate.
- `src/pso/ui/TTitleMenu.cpp:145-151` — ctor float color `(r,g,b)=(1,1,1)`, `a=0`; `:55` `color.a =
  wave/2.0f` (PRESS START sine), `:61` `a=1.0f`; `:93` `set_constant_material(&color)` → wire
  `(α·127.5)<<24 | 0xFFFFFF` — **white tint + animated alpha**, no RGB words.
- `src/pso/ui/frontend/TTitleBackground.cpp:37` — pulse tex `0xC`: `0xFF000000 | c<<16 | c<<8 | c`,
  `c = 255·(1−t)` (`:35`) → opaque white→black gray ramp, windowed `frame%300∈[150,170]`.
- `src/pso/ui/frontend/TTitleBackground.cpp:88-102` — pulse tex 11/12: `calc_pulse_flash_color(0,
  0x58, 0x73, frame, 300, 150, 165, 180)`; body `src/pso/render/render_util.cpp:185-202`: outside
  window returns `0xFF005873` (opaque (0,88,115)); inside ramps channels toward 0xFF by `t` —
  **only non-white RGB literal in the title chain**.
- `src/pso/system/TScreenFadeController.cpp:63-65,87-89` — fade-in/out `r=g=b=0`, `a` ±8/tick →
  opaque black overlay (`draw_polygon_2d(…, 0x16, -1e+01f)` `:55`); `:108-113` `TDeathTintFade`
  `r=255,g=0,b=0` α≤128 (in-game twin, NOT title path — cataloged, out of milestone).

Menu-font palette (the one explicit RGB5A3 ladder in source):
- `src/pso/ui/font/TNECFontEORFunction.cpp:542-545` — `menu_font_palette = new s16[128]`,
  zero-cleared `:543`, then `[0]=0x0FFF [1]=0x3FFF [2]=0x5FFF [3]=0x7FFF`; loaded as TLUT0 fmt 2
  (RGB5A3), 128 entries, `:57` `init_and_load_tlut(0, 2, 0x80, …)`. Decode-claims: (255,255,255,0),
  (255,255,255,109), (255,255,255,182), (255,255,255,255); entries 4-127 = `0x0000` →
  (0,0,0,0). CI4 glyphs (`pack_ci4_texels` `:292`) index this bank; `draw_menu_font_string_white`
  `:502` passes color −1 (white modulate again).
- `src/pso/ui/font/TNECFontEORFunction.cpp:491` — `draw_menu_text(…, u32 color)`: callers pass
  ARGB8 `(α<<24)|0xFFFFFF` (white tint family below).

Episode/mode-select chain (`TAdSelectGameModeGC` roster, t9-census M1-M10):
- `src/pso/ui/frontend/TAdBackGC.cpp:39-48` — full-screen backdrop `fan.colors[0..3] = 0xFF`
  (u32 `0x000000FF`, single low byte; t9-census M1 presents it black) + blend (0,8)/(1,0xA) `:62-66`.
- `src/pso/ui/frontend/TAdSelectCurGC.cpp:31` — cursor quads `(entry_alpha[i]<<24)|0xFFFFFF`;
  `:171` selected α=0xFF, `:165-171` decay 25/f — white tint, pixel art from `f256_ad_eng` (A-4).
- `src/pso/ui/frontend/TAdTitleGC.cpp:124` — `draw_title_layer(title, 0x1FFFFFFF)` (A=0x1F,
  RGB=FFF: white α31 banner slide); `:127` text `(alpha<<24)|0xFFFFFF`.
- `src/pso/ui/frontend/TAdTitleTexGC.cpp:116-117` — `(alpha<<24)|0xFFFFFF` ×2.
- `src/pso/ui/frontend/TAdGuideTxtGC.cpp:14` — `(alpha[i]<<24)|0xFFFFFF`.
- `src/pso/ui/frontend/TAdSelectTxtSubGC.cpp:21,59` — `m_color = entry->text_id`: color VALUES
  ride the texture archive (`f256_selectgamen_a_eng`, A-4) — zero source literals.
- `src/pso/ui/frontend/TAdRayGC.cpp:17,26,36` — color = passed arg, no local literal; blend (0,8)/(1,0xA) `:47-48`.
- `src/pso/ui/frontend/TAdDrawLineCtrl.cpp:65-70` — line colors lerped from blob records (N4
  `AdDrawLineTask.prs`, A-4) — data-driven, no literals.

Adjacent-but-cataloged (past milestone, found by same sweep):
`TAdChrMoveEffectGC.cpp:20` `chr_move_effect_color_table[2]={0x257668FF, 0x257630FF}` (opaque
(37,118,104) teal / (37,118,48) green — char-select one hop past); `TAdChrSel*GC` white-tint
family `:19/:193/:809/:828/:127`; `TAdFadeGC.cpp:42-52` `0x0FFFFFFF`/`0xFFFFFFFF`; `TAdEndText.cpp:147-153`
`0xFFFFFF` + white-tint ramps; `TAdGameStart*GC` (back/shadow/shine/sub) `(α<<0x18)|0xFFFFFF`;
lobby/quest-load `TAdLoadQuestPrtGC.cpp:12` six-table `0xFF77FF3F 0xFF333377 0xFFB31A77 0xFFB31A1A
0xFFFF4D1A 0xFFB34D00`, `TAdLoadQuestCellGC.cpp:94-104` `0xFF001A36`, `TAdLoadQuestLineGC.cpp:36-45,112-113`
`0x777777FF`; `ScreenSpriteDraw.cpp:95-97` vertex `0xFF000000`.

Chrome wiring (values NOT in source): `src/pso/ui/window/TWindowBase.cpp:867-874` + `:899-900` load
TLUT banks 0x40/0x41/0x42/0x44-0x47/1/0x4A/0x43 from `f256_hyouji_a.gvp`, `f256_hyouji_b.gvp`,
`b256_mainmenu.gvp` etc. by filename; `TBGMulti.cpp:182` adds `f128_gr.gvp` bank 0x4D (name NOT in
any supply sheet — flag for row-4-10 extension). Source carries wiring only; era values live in
owner .gvp files (A-1).

## 2. LANDED RAW-ASSET BYTE ROWS (local_assets path-class; fnv1a64 @repo prime 0x100000001B3)

All six GVPL banks re-hashed THIS turn: **ALL MATCH supply-ask §3 goldens** (b256_menutext01_e
`BD4DD1C8E5D4569E`, f256_alphabet `FD64FE8173D72E60`, f256_symbolsetumei_eng `5849AF58ED09690C`,
f128_keyeng `BC9F63CC364D1D96`, f064_wordmojitex_eng `7A502F0A7A9AA3A4`, hyouji_a
`7818A36ACF96C1EB`) — bytes intact, fmt=2 RGB5A3, BE-u16 entries @0x10. Hex entry rows (TRUE data);
decode-claims are ANNEXED, not truth. Byte class = count of bit15-set entries (RGB555-arm).

| bank (16-entry font-class unless noted) | raw BE-u16 rows | b15-set | distinct |
|---|---|---|---|
| `b256_menutext01_e.GVP` | FFFF 0000 5000 7BBB 3000 6777 1000 2000 0000 6444 EF7B 6111 7999 5777 3333 8000 | 3 | 15 |
| `f256_alphabet.gvp` | FFFF 0999 5FFF EF7B 4FFF 6BBB 1FFF DEF7 5000 5FFF 2FFF 1FFF 3000 B9CE 3777 8000 | 5 | 14 |
| `f256_symbolsetumei_eng.GVP` | FFFF 0FFF 7FFF 5FFF 3FFF 1FFF 3FFF 4FFF 1FFF 2FFF 5FFF 4FFF 0FFF 6FFF 2FFF 8000 | 2 | 10 |
| `f128_keyeng.GVP` | FFFF 0FFF 3FFF 7FFF 5FFF 6FFF 1FFF 6FFF 5FFF 1FFF 2FFF 4FFF 0FFF 4FFF 9000 8000 | 3 | 11 |
| `f064_wordmojitex_eng.GVP` | FFFF 0EEE 4FFF 5FFF 1FFF 2FFF 3FFF 4FFF 4000 5DDD 3FFF 4CCC 7DDD 0999 1AAA 8000 | 2 | 14 |
| `hyouji_a.gvp` (256-entry, fmt=2) first 16: | FFFF 0078 6011 CEF7 6022 5033 6033 EF7B 5033 83BF C7E8 80C6 6055 5000 CE73 6023 | 177/256 | 245/256 |

Sample decode-claims under witness law (from rows above; full table machine-generated in scratch
this turn, reproducible via §0 law): menutext[0] FFFF→(255,255,255,255); [2] 5000→(0,0,0,182);
[3] 7BBB→(187,187,187,255); [10] EF7B→(222,247,247,255); [15] 8000→(0,0,0,255) opaque-black arm;
hyouji_a[1] 0078→(0,119,136,0) — matches witness-1 §4 probe row under the post-ruling column
(independent witness-sheet cross-check, first byte-class corroboration). `hyouji_a` distinct-245 /
b15-177 matches witness-1 §4 exactly. **hyouji_a is real-era-WRONG-BANK for chrome (supply-ask
row 1 stand-in note): it is bank 0x40 `f256_hyouji_a`, while chrome interior wants 0x41/0x44 —
A-1.**

Texel index rows (byte class, NOT colors): `sinbd.gvr` GVRT fmt word 0x0a09 (low byte 0x09=CI8)
256×256, payload@0x20 row `01 01 01 01 01 01 01 01 01 01 01 01 01 01 01 01` → all texels index
palette entry 1 (which entry-1? — the paired bank here is the WRONG hyouji_a; supply-ask row 1);
`TextureEnglish.gvm` GVRT[0] fmt 0xa08 (CI4) 256×256 row `11 11 11 11 11 11 11 11 11 11 11 11 1b
44 44 44` → glyph index nibbles. CI4/CI8 index bytes carry NO color until a bank binds: font banks
above are those binders for alphabet/symbolsetumei/keyeng/wordmojitex/menutext pages; **title/modesel
pages' banks are absent (A-2/A-4)**.
Logo CMPR endpoints (RGB565 class, witness law N/A): landed receipt `docs/p3-seq9-errata-map-1.md`
#53 SURVIVES — block@27520 `ff ff 09 50 55 55 00 00` → endpoint words 0xFFFF/0x0950, c0=white
(byte fact); blue wordmark values live in per-block endpoint pairs — decode-side receipts, no
independent pixel anchor until A-3.

## 3. VALUE TABLE

| value | source class | element | supply-still-needed? | space (px/texel scale) |
|---|---|---|---|---|
| RGB5A3 0x0FFF→(255,255,255,0) | era-source | menu-font palette [0] (DECODE-CLAIM) | no | texel (CI4 index bank) |
| RGB5A3 0x3FFF→(255,255,255,109) | era-source | menu-font [1] (DECODE-CLAIM) | no | texel |
| RGB5A3 0x5FFF→(255,255,255,182) | era-source | menu-font [2] (DECODE-CLAIM) | no | texel |
| RGB5A3 0x7FFF→(255,255,255,255) | era-source | menu-font [3] (DECODE-CLAIM) | no | texel |
| RGB5A3 0x0000→(0,0,0,0) | era-source | menu-font [4..127] (DECODE-CLAIM) | no | texel |
| 0xFFFFFFFF (arg −1 swap) | era-source | logo slices, title overlay tex 1/2 | no | px, 1.0 px/texel (era-draw §2) |
| (α<<24)\|0xFFFFFF family | era-source | PRESS-START wave, cursor, guide, banner text, status, chr-sel | no (α runtime) | px, tint leg 1.0; font legs 0.5f scale arg open |
| ARGB 0xFF005873 base | era-source | title pulse tex 11/12 off-window | no | px quad, UV band 0.574-0.824 (texel scale needs A-2 dims) |
| 0xFF005873→0xFFFFFF ramp | era-source | pulse tex 11/12 window frames 150-180/300 | no | px |
| ARGB 0xFFcccccc, c=255(1−t) | era-source | pulse tex 0xC white→black quad | no | px, 128·4.2·t expansion |
| ARGB 0x00000000 clear | era-source | logo/title clear color | no | px (framebuffer) |
| black α0→255 step 8 | era-source | screen fade overlay (TScreenFadeIn/Out) | no | px, full 640×480 |
| 0x000000FF ×4 (byte fact) | era-source | mode-select backdrop quad (presents black per t9 M1) | no | px |
| ARGB 0x1FFFFFFF | era-source | mode-select banner layer α=31 white | no | px |
| RGB5A3 16-entry rows ×5 banks | raw-asset (era bytes landed) | menu/alphabet/key/symbol/wordmoji text palettes | no | texel (CI4 binders) |
| RGB5A3 256-entry bank (hyouji_a) | raw-asset (wrong-bank) | chrome frame 0x40 only; interior 0x41/0x44 ABSENT | YES (A-1) | texel (CI8 binders) |
| CMPR endpoints 0xFFFF/0x0950 | raw-asset (logo_e landed) | SEGA logo block@27520 c0=white class | no | texel, 1.0 px/texel |
| CI8 index byte 0x01 row | raw-asset (sinbd) | signboard texels → needs right bank | YES (A-1) | texel |
| CI4 index nibble rows | raw-asset (TextureEnglish) | font glyph indices, colorless without banks | no (banks landed) | texel; 0.5f scale arg |
| (0,119,136,0) hyouji_a[1] | decode-claim (witness-1 §4 corroboration) | chrome frame entry 1 | partial (A-1 for interior) | texel |
| 0x257668FF / 0x257630FF | era-source (past frontier) | chr-move effect (char-select, one hop past) | no | px |
| 0xFF77FF3F…0xFFB34D00 ×6, 0xFF001A36, 0x777777FF | era-source (past frontier) | quest-load/lobby colors | no | px |

## 4. SUPPLY GAP — values obtainable ONLY from the four asks (SUPPLY-CURRENT A-1..A-4)

- **A-1 chrome trio** (`f256_hyouji.prs`, `f256_hyouji_b.gvp`, `b256_mainmenu.gvp`): ALL menu-chrome
  interior era values. Interior = CI8 9-slice × white tint + α (settled datum: zero color words to
  find — the ENTIRE chrome look is texel-supply-gated). Also chrome-frame bank 0x41 (landed
  hyouji_a=0x40 is wrong bank). Nothing reachable tonight beyond the 256 frame-bank entries in §2.
- **A-2 `Title_eng.prs`**: every title-screen texel value — PSOT banner ink, ring art, pulse UV
  band content, PRESS-START sprite, menu rows 0xB-0xE. Source gives ONLY tints/ramps (§1); the
  blue-wordmark-class pixel values are all A-2-gated (plus banks for title CI pages — none landed).
- **A-3 footage grabs** (title/post-PRESS-START, mode-select at rest): the ONLY path from
  DECODE-CLAIM to era-anchored: ±0 anchors for §1/§2 decodes + RGB5A3-arm discriminators; also
  settles TAdBackGC `0xFF` byte-order question (§1). Zero pixel anchors exist today.
- **A-4 mode-select set (8 files)**: every episode/mode-select texel value — `f256_selectgamen_a_eng`
  bakes the button-row colors (source has `m_color = entry->text_id`, §1), `f256_ad_eng` cursor art,
  `f512_midashi_eng` banner ink, `f256_ad_pic_2`/`f256_backtext`/`f128_ray` art, and
  `AdDrawLineTask.prs` line colors (lerped from blob records). Synth gvm/gvp pairs present on disk
  are SYNTHETIC — zero era values reach the screen without these.

## 5. UNCENSUS'D (cap-declared, honest remainder)

Full `src/pso/ui/window/**` CI-clut sweep beyond palette-wiring rows (≈100 window units, HUD-slot
paths); `f128_gr.gvp` (bank 0x4D) consumer census beyond `TBGMulti.cpp:182`; TAdEndText/TAdFadeGC
runtime alpha tables' element binding; TextureEnglish remaining 4 GVRT chunks' fmt rows (first
chunk probed). None are on the milestone path except via §4 legs.

## Discipline

Zero builds, zero launches, zero gens; stdlib python only (no PIL), fnv1a64 repo prime
`0x100000001B3`; asset bytes read-only, never committed; disc paths never printed, local_assets
path-class names only; submodule read-only @`8369a016f` (untouched, gitlink unmodified); seat-lane
code/build files never read (zero host-file reads this lane, HEAD or dirty); sibling docs
(t45b/t5-presheet/t9a/t9b/t78/backhalf) untouched; own-path add exactly one file; no -A, no amend,
no push, no kanban; Scott Lowry identity. Claims==stat: docs/p3-era-color-census-1.md

§ERRATA-1 (integrator fold 2026-12-01, from docs/p3-era-color-bytework-1.md §3, arbiter = raw byte
dump @0x24 code 0xEF7B): row [10] EF7B claim (222,247,247,255) CONTRADICTED — fields (27,27,27)
give witness-law (222,222,222,255) light gray; the claim's (222,247,247) requires code 0xDEFE,
never dumped. 10 rows BYTE-CONFIRMED, zero STILL-DECODE-CLAIM. Use bytework §2 table for any
element binding. Append-only; prior text stands struck by this row.
*Claims==stat: docs/p3-era-color-census-1.md (append-only)*
