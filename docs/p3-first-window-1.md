# P3-FIRST-WINDOW-1 — cheapest end-to-end path to a visible game window (2026-11-28)

Zero-build spec lane. Intake tip `bc302b6f3883590cf7d111c1c66724f4006d97db`; submodule
`external/pso-decomp` READ-ONLY detached @`6b38b53837` (verified clean same-turn; all era
cites below re-read at pin this turn). No builds, no launches, no disc reads, no new files
except this doc. Goal: **menu-frame chrome + one line of real menu-font text, presented
through Metal, human-eyeballable** — with every rung gated by an existing dump-hook artifact.

## 1. Inventory — what already exists host-side, end-to-end

### 1.1 Drawable + present path (real window, today)
- `host/gx/dl/gx_dl_metal.m` — NSWindow (:108) + CAMetalLayer (:112–120) + `nextDrawable`
  (:206) + real vertex/fragment pipeline compiled from embedded source (:30+), RGBA8 texture
  + sampler (:188–207), `gxh_dl_open/close/draw/flush/present` (protos `gx_dl.h:79–109`;
  present call site `gx_logo_driver.cpp:388`; anchors re-pinned per p3-anchor-audit-2). **This is the "logo drawable path" — an on-screen
  window that has already presented real decoded art.**
- `host/gx/gx_metal.m` + `host/gx/gx_window_driver.c` (P2-W) — the VI-era twin: black/white
  clear-frame replay through `GXSetCopyClear`/`GXCopyDisp` (driver header cites
  SystemBootInit.cpp:231-246); built binary `build/gxwindow/bin/gx_window` is preview.sh's
  `window` subject with live on-screen capture.
- Dump-hook grammar (no new machinery needed): `GX_DL_DEBUG=1` → `gxh_dl_dump("/tmp/*_dump.ppm")`
  (`gx_logo_driver.cpp:1635-1637`, `gx_dl_driver.c:176-178`) → `host/gx/preview/preview.sh`
  subjects `dl|logo|logo-genuine|frames-genuine` → `tools/ppm2png.py` → PNG outside repo;
  `window`/`frames-genuine` add TCC-preflighted `screencapture -l<id>` via
  `build/gxpreview/bin/winlist`. Pixel-verify: `gxh_dl_verify` / `gxh_dl_sample` (`gx_dl.h:87,98`).

### 1.2 Display-list replay (210/210)
- `host/gx/dl/gx_dl.c` (323 lines) — BE32 FIFO-lite ring, CP 0x40 CALL_DL, GP **QUADS /
  TRIANGLES / TRI_STRIP / TRI_FAN** (:190-205), VTXFMT slicing per GXSetVtxDesc/GXSetVtxAttrFmt,
  attrs **POS3F32 / CLR1U32 / TEX0 2F32 under fmt4** — file header notes the wire shape was
  pinned from a *window* consumer: `TWindowSubStatusDisp_803DEE6C.cpp` draw_textured_quad_at_depth.
  Fixed 1-stage tex×color0 = `ScreenPrimitiveDraw.cpp:124` recipe (deviations :15-22: no XF,
  CP-0x40 ptr payload u64, PASSCLR/MODULATE reduced). Certified run_dl 210/210 (STATUS/§ of
  p3-aurora-fit-1:58).

### 1.3 Font supply (F6/F7/F8 landed, host-side)
- `host/bringup/f7_language.cpp` — TLanguage::load_fonts / decode_font_data / load_palette_tlut
  era-verbatim (F7a-f LIVE, f8-g2-spec confirms).
- `host/bringup/font_test.cpp` — **F2** CI4 glyph decode vs S18all04.fon, fnv-pinned anchors
  (:193-260, `upload_font_glyph` :196); **F5** cache machine (find_cached_glyph/upload_glyph_if_needed);
  **F6** `draw_menu_font_string` :419-484 era-verbatim walk + `set_glyph_quad_extents` :99 +
  parse_text_control_codes :71-92 → **quad-stream fnv gate** (:1012-1136); **F8.G1** calc_text_width
  trio landed (commit 78ba956). **The GPU legs inside F6 are recorder stubs** (header :1085-1095:
  begin/end_screen_draw, set_texture_list, set_default_alpha_blend, draw_textured_quad_at_depth =
  zero-GPU capture) — the quad *math* is gated; the *emission* is the missing link, not the decode.

### 1.4 Window tree 284 (live handles, no methods)
- `host/bringup/hg3_heap_supply.cpp` — TAdScrollWinGC ctor LIVE handle stamp; TWindowCtrlMain
  obj_heap root-chain stamp: 8 roots minted, viewport[0] live via get_client_window_root
  (TWindowCtrlMain.cpp:670→:663-668), 285 zero-state floats pinned era-zero (p2-hg3-284-1.md
  S-row table). hg3_trial 60/60 green at HEAD. **Tree structure lives; window draw METHODS are
  counted twins — the 284 Held list defers TWindowBase/method promotion to 285/286+ seats.**

### 1.5 Chrome texture supply
- CI8/TI8×4 + CLUT path LIVE in `host/gx/dl/gx_logo_clut.h` (`gxh_pal8_clut_expand_ti8x4`,
  RGB5A3/555 TLUT, BE reads — p2-oracle-1 §5 fix landed, 13/13 PASS, owner-eyeballed signboard).
  Menu-relevant CI8 records exist in the manifest class: `mainmenu`/`hyouji_*` 0x10000 @256² fmt 9
  (p2-oracle-1 §2 table) — chrome art rides the SAME supply leg the logo already uses.

## 2. Minimal missing links (each sized; S ≈ ≤1 build event, M ≈ 1–2, L ≈ 3+)

| # | Link | What it is | Avoidable? | Size |
|---|---|---|---|---|
| M1 | Chrome display-list author | Build BE32 words (GXBegin QUADS + POS3F32/CLR1U32/TEX0 + CALL_DL) for fill+frame quads, shape-cited to `ScreenPrimitiveDraw.cpp` recipes; replay already executes them | — | S |
| M2 | Chrome texture wiring | Second `gxh_dl_set_texture` slot fed by existing TI8x4/CLUT expand (mainmenu-class GVR via L6/L7 supply) | — | S |
| M3 | Glyph atlas upload | F5-page CPU bytes (CI4, F2 decode) → TLUT colorize (F7 GVPL) → RGBA8 → `gxh_dl_set_texture` | — | S–M |
| M4 | Font quad emitter | Replace F6 recorder stubs with FIFO writers into the gx_dl ring (per-glyph quad at F6-computed extents) | — | S–M |
| M5 | Live-tree drive | Feed M1 geometry from 284 carriers (viewport[0] root, scroll-win handle) instead of literals | — | M |
| M6 | On-screen present rung | New `gx_menu` binary on the gxdl seat → `window`-subject grammar (winlist+screencapture) as double gate with dump-hook | — | S |
| B1 | **BP/blend decode** (alpha) | gap §2 row "BP regs: none". Menu chrome is semi-transparent in-game; R-a..R-d render chrome OPAQUE (era's own `apply_opaque_blend_mode`, ScreenPrimitiveDraw.cpp:107). Honest deviation, visible-milestone-legal | **AVOIDABLE** | (deferred L) |
| T1 | **TEV stages 2–8, konst, swap** | Game's own screen-prim path uses stage-1 MODULATE / PASSCLR only (set_tev_stage_mode :119-141 case 1/2; stage-2 = COLOR1 add — used by `draw_strip_swap_color` gradients, M1 skips gradients first) | **AVOIDABLE** (R-a..R-d) | deferred |
| X1 | **XF/projection folding** | existing deviation: load_screen_space_matrix ⇒ NDC affine (gx_dl.c:19-20); menu depth −10/0.1 bakes to layer order | **AVOIDABLE** | never-for-this |
| Z1 | **Z-buffer** | draw order replaces depth (era layer depths above) | **AVOIDABLE** | rejected §4 |
| G1 | **LINES/LINE_STRIP GP** | `draw_color_lines` separators (TWindowCtrlMain.cpp:637,642). R-a omits separator lines; thin-QUADS substitution only as disclosed deviation | **AVOIDABLE** | S when wanted |
| V1 | NRM/TEX1-7 attrs | not on screen-prim wire | **AVOIDABLE** | — |
| F1 | Fog | not on this path | **AVOIDABLE** | — |
| C1 | CI tables beyond C8/CI4 | chrome+font are C8/CI4 exactly | **AVOIDABLE** | — |
| R2 | VTXFMT beyond fmt4-set | era text/quad wire uses the recorded fmt subset (gx_dl.h header cite) | **AVOIDABLE** | — |

Bottom line: **every gap-table row except B1/T1-G1 is provably avoidable at menu-chrome
fidelity, and B1/T1 are avoidable by visible deviation disclosure** (opaque chrome, no
gradient strips). Nothing in R-a..R-d requires BP, TEV-stage, XF, texgen, indirect, fog,
or new GP-type decode.

## 3. Rung plan (each gate = existing dump-hook PNG artifact; each canary = planted-bad that MUST trip)

- **R-a — chrome on screen.** `gx_menu` driver (gx_dl.mk seat) authors M1+M2: 640×480 backdrop
  quad + frame quads, opaque, chrome CI8 texture via existing expand. Gate: `GX_DL_DEBUG` →
  `/tmp/menu_dump.ppm` → preview-grammar PNG; `gxh_dl_verify` on frame-border texels ±0.
  Canary: plant flat (non-TI8x4) expand — the L7-P4 coherence leg MUST trip (oracle §5 grammar).
  Est. **3 build events** (candidate, gate-fix, green).
- **R-b — glyph atlas live.** M3: upload one 128×128 font page; draw one pinned string via
  M4 emitter. Gate: PNG shows legible glyphs AND F6 quad-stream fnv of the emitted walk ==
  pinned stream anchor (same numbers, CPU-stream vs GPU-emit two-source).
  Canary: plant wrong v-span (18/128 precedent, font_test.cpp:26 F6 header) — stream fnv MUST trip.
  Est. **3 events**.
- **R-c — real wire, era layer order.** Replace thin-quad substitutes with LINES/LINE_STRIP
  GP types authored as G1 (separators), keep chrome; scene geometry reads 284 live carriers
  (M5) — census witness rows ride hg3_trial. Gate: PNG + `hg3_trial` rc=0 green + L7-P1-style
  texel-map ±0 on frame. Canary: plant era-zero float override in carrier read → census gate
  MUST fail-loud (284g zero-law grammar). Est. **2 events**.
- **R-d — menu window with text, human-eyeballable.** Full composite: chrome + separators +
  pinned menu line on the real NSWindow; gate = BOTH legs of the `window`/`frames-genuine`
  grammar (TCC-preflighted `screencapture -l` window-id PNG + permission-free dump-hook PNG,
  byte-diffed against each other via ppm2png — presented == backbuffer). Canary: plant a
  black-field present — U1-style white/ink-field floor gate MUST reject (L9-U2/U3 precedent).
  Est. **2 events**.

Totals: **R-a = 3 build events; R-a..R-d = 10** (matches 284-seat budget norms: 2–3 events/seat,
canary-shown-before-green mandatory every rung).

## 4. Explicit rejection list (first-pass "will NOT build" + why)

Per NWiiRecomp "milestones that bite" (p3-prior-art-1 row 7b: projection-matrix folding,
viewport transforms, Z-buffer depth testing) and aurora-fit §4 (adoption harmful; spec-only):
1. **Full 8-stage TEV / combiner decode** — game's own menu path emits stage-1 MODULATE only
   (ScreenPrimitiveDraw.cpp set_tev_stage_mode case-1/2); building the general combiner to draw
   a frame rectangle is the classic bite. Transcribe-from-aurora stays backlog, not this lane.
2. **Z-buffer + depth compare** — replace by fixed era draw order at baked depths (−10 / 0.1,
   TWindowCtrlMain.cpp cites below); no GXSetZMode decode.
3. **XF vertex-projection folding / viewport math** — already-deviated screen-space NDC path
   (gx_dl.c:19-20); folding matrices now buys zero visible pixels.
4. **BP full register decode** (aurora regs.cpp 1221-line class) — opaque blend constant only.
5. **TexGen/indirect/konst/swap/fog decode rows** — off the screen-prim wire entirely.
6. **CMPR/CI-table generalization** — chrome is C8, font CI4; oracle law already lands both.
7. **Era window METHOD chain promotion** (TWindowBase draw bodies, 285/286 scroll kinematics) —
   R-c rides live 284 carriers + host-authored DL; method promotion is its own seat's job.
8. **Aurora/musyx adoption** — WGSL/Dawn backend + GXTexObj TARGET_PC layout lie (§1 of
   aurora-fit): reference-only, unchanged verdict.

## 5. Era cites (window draw calls, all re-read at pin this turn)

| Evidence | Path:line @6b38b53837 |
|---|---|
| viewport fill = solid quad | `src/pso/ui/window/TWindowCtrlMain.cpp:490-516` `draw_viewport_fill` → `draw_polygon_2d(&poly, 4, 0x16, -10.0f)` |
| backdrop gradients (deferred, T1) | `TWindowCtrlMain.cpp:521-588` `draw_menu_backdrop_gradients` → `draw_strip_swap_color(4, 22, -10.0f)` |
| chrome textured quads | `TWindowCtrlMain.cpp:590` `begin_screen_draw(1)`; `:593` `set_draw_texture_and_color(11, a\|0xFFFFFF)`; `:604/:615/:625` `draw_textured_quad_at_depth(&q.x0, 0.1f)`; `:626` `end_screen_draw()` |
| separator lines (G1 leg) | `TWindowCtrlMain.cpp:637/:642` `draw_color_lines(&line, 2, 4, -10.0f)` |
| one text line | `src/pso/ui/window/HeadingEntry.cpp:111-112` `set_text_draw_params(..., -1.0f/(0.0598f+depth), 100000.0f)` + `draw_window_text(...)`; font walk `src/pso/ui/font/TNECFontEORFunction.cpp:419` `draw_menu_font_string`, extents `:104/:99`, widths `:112/:147/:198` |
| TEV recipe consumed | `src/pso/render/ScreenPrimitiveDraw.cpp:119-141` `set_tev_stage_mode` case-1 = TEXCOORD0/TEXMAP0/COLOR0A0 MODULATE (`:124`); `:107` `apply_opaque_blend_mode` |
| wire shape authority | `src/pso/ui/window/TWindowSubStatusDisp_803DEE6C.cpp` (POS3F32/CLR1U32/TEX0 fmt4 — cited in `host/gx/dl/gx_dl.c:9-12`) |
| text-carrying window consumer already census'd | `src/pso/ui/window/WindowTextEntry.cpp:112/:198/:200` (p2-f8-g2-spec-1 rows) |

Discipline: zero builds, zero launches, submodule untouched (pin verified pre+post), disc paths
never printed (path-class names only), own-path add only, never pushed, board untouched.
*Claims==stat: this file only.*
