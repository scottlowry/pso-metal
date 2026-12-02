# P3-RD-TREE-1 — R-d pre-fab: the window TREE drives chrome+text emission (2026-11-28)

Zero-build authoring sheet (card t_rdspec). Repo tip `3b568bb` (live same-turn — tree moved
under the lane twice; all host cites re-opened at THIS tip). Submodule `external/pso-decomp`
READ-ONLY @`6b38b53837`; every era cite read via `git show 6b38b53837:<path>` object-level
THIS turn (checkout never touched). Companions read in full: p3-first-window-1 (R-d def),
p3-rachrome-1 (R-a grammar), p3-rb-text-1 (R-b), p3-rc-slice-1 (R-c, landed as spec at
`3b568bb`), p2-hg3-284-1 + p2-hg3-rungprep-2 (284 carriers, re-anchored lines), AGENTS.md.

Status honesty: R-a LANDED (`0bf36bd`); R-b and R-c are SPEC sheets only — their builders
(`gx_menu_build_list_b_str`, LIST-C/LIST-D tables + real-supply loader) do NOT yet exist in
`host/gx/dl/gx_menu_dl.h` (grep same-turn: zero LIST-C/LIST-D hits; file 158 lines = R-a only).
R-d therefore lands AFTER both (order in §4).

## 1. Era call chain: TWindowCtrlMain/TWindowDD update→draw (per-hop cites verbatim @pin)

Update leg (task tree):
- `src/pso/system/task/TObject.cpp:116` `TObject::run_tasks()` — walks `m_down` children,
  fires `node->run_task()` (sweep grammar :116-140; the :124 QUEUE_DESTRUCTION flag law).
- `src/pso/ui/window/TWindowCtrlMain.cpp:479` `TWindowCtrlMain::run_task()` →
  `((TWindowDD *)this)->update_com_card()` → `src/pso/ui/window/TWindowBase.cpp:836`
  `void TWindowDD::update_com_card() { update_window_scanline(); }` → `TWindowBase.cpp:766`
  `update_window_scanline(void)`.
- `TWindowCtrlMain.cpp:775-779` `TWindowCtrlSub::run_task()`: `resolve_chat_balloon_overlaps()`
  :776, `TWindowCtrlMain::update_fade_alphas()` :777 (fade def :680),
  `TWindowCtrlMain::window_task_root->run_tasks()` :778 — THE recursive tree drive.

Draw leg (render tree):
- `TObject.cpp:146-153` `TObject::render_nodes()` — `child->render()` :149 + recursion :150
  per child, gated by DISALLOW_RENDER.
- `TWindowCtrlMain.cpp:481-489` `TWindowCtrlMain::render()`: `begin_effect_render` :483,
  `get_main_window_root()->render_nodes()` :485, `end_effect_render` :487.
- `TWindowCtrlMain.cpp:751-765` `TWindowCtrlScreen::render()` — the ORDERED scene recipe R-d
  reproduces: `TWindowCtrlMain::instance->render_nodes()` :757 → `draw_viewport_fill(vp)` :758
  (def :490-517; head `TLobby_801E2F94.cpp:280/284-285`, `draw_polygon_2d(&poly,4,0x16,-10.0f)`
  :516) → `draw_menu_backdrop_gradients(vp)` :760 (def :521-626: `begin_screen_draw(1)` :590,
  `set_draw_texture_and_color(11,…)` :593, `draw_textured_quad_at_depth(&q.x0, 0.1f)`
  :604/:615/:625, `end_screen_draw()` :626; emission head
  `TWindowSubStatusDisp_803DEE6C.cpp:43-63`, `GXBegin((GXPrimitive)0x80,4,4)` :49) →
  `get_viewport_window_root(vp)->render_nodes()` :762 (root getter :663-668;
  `get_client_window_root` :670 — the 284i LIVE carrier).
- Text hop: `HeadingEntry.cpp:116-119` `draw()` → `draw_heading_text` :105 →
  `set_text_draw_params(context,0,1,-1.0f/(0.0598f+depth),100000.0f)` :111 (def
  `TWindowSubStatusDisp_8024FBA8.cpp:184`) + `draw_window_text(&pos.x,…)` :112 (def :86):
  `reset_gauge(0)` :117 → `begin_screen_draw(1)` (`TNECFontEORFunction.cpp:418`), per-char
  `map_char_to_font_code` :147 / `get_font_char_advance` :148 / `set_glyph_quad_extents` :160 /
  `bind_menu_font_glyph` :166 / `transform_quad` :174 / `draw_textured_quad_at_depth(&q.x0,
  text_draw_depth)` :175, `end_render_forward()` :180 → `end_screen_draw()`
  (`TNECFontEORFunction.cpp:417`).

Host seams ALREADY firing these (current lines at HEAD `3b568bb`):
- `host/bringup/ladder7_seam.cpp:148-160` `TObject::run_tasks()` — COUNTED walk stand-in:
  roots MAIN/KBD/EOR :150-154, `l7_note(LC7_WALK_MAIN+…)` :154, **`l7_walk_hook` fire :159**
  (HG3-271: hg3_walk_test installs it; NULL elsewhere = byte-green).
- L7-P10 row: `TParticleCtrl::begin/end_effect_render` are REAL verbatim slices
  (EffectRender.cpp:10; witness `rt2:begin_effect_render` roster `ladder7_seam.cpp:57`;
  probe `ladder7_test.cpp:285-288` reads back `scene_fog_enable_flag`).
- Counted rows on the same chain: `controller_stuff`/`update_keyboard_input_frame`
  `ladder7_seam.cpp:135-137` (286's flip rows), 8 counted pixel sub-passes incl. `ui` home
  `:460` — comment `ladder7_seam.cpp:161-165`.
- hg3_trial: `hg3_trial_seam.cpp:172` `TWindowCtrlMain::TWindowCtrlMain` LIVE root-chain
  stamp (284 flip); `:177` `TAdScrollWinGC` ctor live-handle stamp;
  `hg3_heap_supply.cpp:123` `p9_live_handle_gate` (write-once + live gate, exit(9) grammar
  HG3.284j), `:208` zero-block, `:244-247` counted trio (`:246` = update_scroll_position twin),
  `:248-249` marker UVs verbatim.
- hg3_walk: `hg3_walk_seam.cpp` carries NO window-draw leg (grep same-turn: zero run_task/
  render/draw hits; `:122` keyboard-menu body empty) — walk fires only the stand-in above.

Pre-pinned 285-289 flip rows (rungprep-1 §1-§4, re-anchored by rungprep-2 §1; seam +35,
stable at HEAD — files unchanged since `cffc6f0`): **285** unmapped (rides seat queue; batch
target `hg3_heap_supply.cpp:208` zero-block→real floats, `:246`); **286**
`ladder7_seam.cpp:135-137` pump flip + prelude `:75-77` carrier growth; **287** prelude `:54`,
seam `:154` reset def, seam `:176` agree-base ctor, prelude `:79-81`, test `:296-305`;
**288** new `TAdSelectCurGC` carrier + `update_texture_rectangles` slice; **289** seam `:175`
`queue_destruction`. **None flips a window DRAW leg** — TWindowBase/TWindowCtrlMain method
promotion is HELD (p2-hg3-284-1 Held). R-d must not wait on, nor steal, 285-289.

## 2. Capture bridge — verdict

Rachrome §1d holds (re-grepped at pin this turn): **ZERO `GXEndDisplayList` in `src/`**;
`end_screen_draw`→`end_primitive_draw` empty body (`ScreenPrimitiveDraw.cpp:32-34`);
`gx_dl_end` era-true no-op (`gx_dl.c:118`). Era GX calls are 4 explicit emission heads
(`draw_polygon_2d` GXBegin `TLobby_801E2F94.cpp:280` + writers :284-285;
`draw_textured_quad_at_depth` GXBegin `TWindowSubStatusDisp_803DEE6C.cpp:49` + FIFO macros
:38-40; `TexturedVertexDraw.cpp:23-29`; `draw_color_lines` :171-179) writing BE32 words in
exactly the `gx_dl.c` wire format (cmd word `gx_dl.c:100-103` ≙ `GXGeometry.c:54-55`; fmt4
slices 6w/4w per vertex :122-131,166-188).

**A named, sized GFifo write-capture shim ALREADY EXISTS — no new shim is needed:**
`gx_dl.h:51-61` API (`gx_dl_fifo_reset`/`gx_dl_begin`/`gx_dl_fifo_pos3f32`/
`gx_dl_fifo_clr1u32`/`gx_dl_fifo_tex2f32`/`gx_dl_fifo_call_display_list`/`gx_dl_flush`),
implemented `gx_dl.c:94-119` on a `FIFO_WORDS 0x10000` (256 KiB BE32) ring (`gx_dl.c:38`)
with LOUD `exit(3)` overflow (`gx_dl.c:95-96`); live users `gx_dl_driver.c:64-70`,
`gx_logo_driver.cpp:375-380`.

**VERDICT: the 284-law tree calls the SAME builders R-a/b/c use, directly.** R-d's drive is a
per-node dispatch loop (each carrier node → `gx_menu_build_list_a`/`gx_menu_dl.h:48`-family,
R-c's 9-slice LIST-C/LIST-D builders, R-b's `gx_menu_build_list_b_str` with node-carried
rect/color/depth), NOT one captured batch — because `gxh_dl_draw` uses the LAST bind for the
whole batch (R-a coherence law, landed `0bf36bd`; R-c §3 surviving order): chrome lists share
the CI8 bind, the font string rebinds its own batch. A single GFifo batch over a multi-texture
tree would violate last-bind; capture stays the CP-0x40 parity frame only (rachrome §4).
Era-verbatim GX capture rejected: window method bodies span lobby/NJS TUs (MENUXXFLAGS regime
has no NJS-shadowed era headers, `0bf36bd`), promotion is rejected (p3-first-window §4.7), and
the LINES GP R-c needs isn't in `gx_dl.c:189-211` pre-R-c.

Seam lines to flip at HEAD (build lane; all gx/dl seat, ZERO bringup-seat flips):
1. `host/gx/dl/gx_menu_driver.cpp` main drive (293-line file today, R-a §3d body) →
   tree-walk dispatch loop + live-handle gate before any GX call.
2. `host/gx/dl/gx_menu_dl.h` :48/:87 builders (post-R-b/R-C: + LIST-C/LIST-D builders,
   + `gx_menu_build_list_b_str`) → add `GxMenuWinNode` carrier + `gx_menu_draw_window(node)`;
   R-a's concrete LIST-A tables demote to canary fixtures (RD-CA-3).
3. `gx_dl.mk` `menu` target / `preview.sh` `menu` subject: UNCHANGED (landed R-a).

## 3. Minimal visible acceptance — 2 stacked era windows

Parent = viewport window (era root: `draw_viewport_fill` full `(0,0)-(640,480)` poly,
`TWindowCtrlMain.cpp:490-517`; 9-slice chrome per R-c §1b law, `CAP=w=h=32` at this size).
Child = word_page window `(50,310)-(162,406)` — EXACTLY R-c §1c's worked rect (so all R-c
word tables/cells carry byte-identically) — chrome + `"PSO EP"` text at (70,330) (R-b origin,
inside the child interior). Draw order = era `:757-762` sequence; no Z-buffer (Z1: order IS the
stack — now load-bearing, disclosed). 1:1 cap/tile law makes texel targets rect-independent,
so expected colors reuse the SAME asset math as rb-text §4 / rc-slice §5 (sinbd×hyouji_a
decode anchors `40A37C89BD9DC619`/`8A580ADF570EF35B`; PACK=0xRRGGBBAA):

- **D-P parent chrome (NEW cells, ±0):** (16,16)→(0,17,17) TL; (624,16)→(0,238,255) TR;
  (16,464)→(156,189,189) BL; (624,464)→(0,119,136) BR; (320,16)→(0,51,51) top tile;
  (320,464)→(0,17,17) bottom tile.
- **Child: 13 G-cells carried** (rc-slice §5, byte-identical words) + **8 T-cells carried**
  (rb-text §4, machine-counted at a3-fix seat: 3 gray stems 0xBBBBBBFF / 5 white holes 0xFFFFFFFF) = 27 ±0 cells total.
- **Stacking witness:** (16,16) was CLEAR (3,7,11) in every R-a/R-b frame → parent exists;
  child G-C1 (66,326) sits over parent interior → child after parent. R-b C3/clear cell dies
  (full-screen parent); R-b C1 (52,312) moves (2,2)=unknown-texel → replaced by G-C1 set.
- **Stats law:** `dl_calls==5` (C+D per window + string), `clrpos_flushes==0`,
  `tris_emitted==90` (2×(16+4) quads×2 + 5 quads×2; NOTE rc-slice's own formula `2·(16+4+4)=48`
  disagrees with its table's 20 quads — R-c build lane must settle it; R-d pins builder-derived
  counts, two-source vs concrete arrays), `frames_presented==1`, `verify_failures==0`.
- **Canaries (MUST trip before green):**
  - **RD-CA-0 (mandated): dead handle LOUD-blocks** — plant a child node whose handle is
    unstamped/NULL (clone of `hg3_heap_supply.cpp:123` write-once+live gate grammar, exit(9)
    per HG3.284j): walker aborts BEFORE any GX call; stats `dl_calls==0` on trip.
  - RD-CA-1 order swap (child before parent): G-C1/D-P cells flip ±0.
  - RD-CA-2 static-table regression plant (hardcoded single LIST-A, no dispatch):
    `dl_calls!=5` + D-P cells trip — proves the tree, not a table, drives emission.
  - Carried: CA-1/2/3, CH-1/2 (rachrome §5), RB-CA-6/7, CA-R1..4 (rc-slice §5).

## 4. Build lane

Order: **R-a (landed) → R-b build → R-c build → R-d build.** R-d hard-depends on R-b's
string builder + CI4 page/bank and R-c's 9-slice builders + real-supply loader; without them
`gx_menu_draw_window` has nothing to call (only R-a's flat builders exist today).
Files: `host/gx/dl/gx_menu_dl.h` EDIT (~+45 lines: carrier + dispatch + node-carried params),
`host/gx/dl/gx_menu_driver.cpp` EDIT (~+60: mint/walk + gate + drive reorder + 27 cells +
RD-CA branches), `data/gx_menu_tree_law.tsv` NEW (two-source witness rows: node rects/colors/
depths == hg3_stamp_* law values + era constants `TWindowDD.cpp:33-36/:75-76`, `:11-12`),
`docs/p3-rd-tree-1.md`. Est **≤4 build events** (candidate, gate fix, canary-shows, green+
capture) — one above R-a/b/c's 3 because the first candidate links a multi-window batch law.
Dump hook unchanged grammar: `make -f host/gx/dl/gx_dl.mk menu && GX_DL_DEBUG=1
./build/gxdl/bin/gx_menu && python3 host/gx/preview/tools/ppm2png.py /tmp/menu_dump.ppm …`.

## 5. Disclosures

- **Zero-new-C:** R-d adds ZERO C to `gx_dl.c`/`gx_dl_metal.m`, CONDITIONAL on R-c landing its
  own zero-new-C verdict (chrome lists + existing replay suffice; no LINES GP needed by §3
  acceptance — separators stay R-c's G1 leg). Driver-side host C/C++ ≤ ~105 lines, additive.
- **Format-keep:** untouched — DL words are BE32 by decoder contract; no wire/save types.
  LP64 pointer-width deviation on carrier mirrors inherits heap_supply's disclosed V1 law.
- **RD-D1 mirror-tree:** the "alive" tree is a host-side carrier tree obeying 284 store/
  live-handle law (write-once gate clone), dispatching per-node through the era ORDER of
  :757-762; era method BODIES stay unpromoted (p3-first-window §4.7 respected). This is
  drive-by-structure, not drive-by-era-code — stated plainly.
- **RD-D2** full-screen parent leaves no clear pixel (R-a/R-b C3 retire); **RD-D3** Z1
  draw-order-as-depth now load-bearing for stacking; X1/B1 carried unchanged; **RD-D4** parent
  interior (LIST-D at 640×480) stretch-row cells not pinned (texel math asset-dependent at
  new row positions) — parent interior is witnessed transitively via child-over-parent cells.
- Sheet authored against specs, not landed code, for R-b/R-c (both still spec-only at
  `3b568bb`); §3 stats re-pin at R-d lane intake.

Discipline: zero builds, zero launches, submodule untouched (object-level reads @`6b38b53837`,
pin+clean verified same-turn pre+post), disc paths never printed (path-class only), own-path
add only, no -A/amend/push, board untouched (card t_rdspec).
*Claims==stat: this file only.*
