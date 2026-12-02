# P3-MULTIBIND BLAST MATRIX — RD-MULTIBIND paper checklist

Date 2026-12-01. Lane: RD-MULTIBIND (shared-replay engine change, docs/p3-rc-reseat-datum-2.md §4).
HEAD: `f8ee877` (P3-RC-RESEAT-DATUM-2). Zero-build — committed reads only (`git show HEAD:<path>`);
working tree NEVER read (live sibling trio `M gx_menu_dl.h` / `M gx_menu_driver.cpp` / `M preview.sh`
is the R-c' payload and is off-limits). Submodule `external/pso-decomp` READ-ONLY @`8369a016f`
(gitlink untouched, no reads needed for this doc — all engine reads are host-side).

Scope: every binary/test that rides the gx_dl engine, the bind/present semantics that must stay
byte-identical, and the machine-checkable battery the seat (and its verifier) cannot skip.

---

## 1. The change surface (datum §2/§4)

`host/gx/dl/gx_dl.c` + `host/gx/dl/gx_dl_metal.m` (+ `gx_dl.h` if signatures move). Nothing else.

Today (HEAD):
- `gx_dl_metal.m:27` — `static id<MTLTexture> g_tex;` — ONE global; `gxh_dl_set_texture` (~:221)
  replaces it per call; `gxh_dl_draw` (~:241) reads it once and draws ONE batch
  (`gxh_dl_draw:257` `[enc setFragmentTexture:g_tex atIndex:0]`).
- `gx_dl.c:275` — `gx_dl_flush()` decodes the FIFO into ONE merged vertex stream `g_vc`.
- `gx_dl.c:315` — `gx_dl_present()` = ONE `gxh_dl_draw(g_vc, g_vcn, ...)` for the whole frame.
- `gx_dl.c:98` — `gx_dl_fifo_reset()` = `g_fifo_n = 0; g_vcn = 0;` (driver-called, FIFO path only).
- `gx_dl.c:98-99` — **NO per-present reset of `g_vc`/`g_vcn`/`g_st`/`g_tex` exists.** Stats are
  cumulative per process (`g_st` never cleared); `frames_presented` increments only on rc==0
  (`gx_dl.c:317`).
- `gx_dl_call_display_list` (`gx_dl.c:267`) decodes **immediately at call time**
  (`g_st.dl_calls++; run_words(...)`) — NOT at flush time. `gx_dl_flush` decodes the FIFO at
  flush time. Both feed the same merged `g_vc`.

Target law (datum §4, pre-typed): per-batch bind capture — a segment table per display-list
call `{vstart, nverts, texgen}` where `texgen` = bind generation at call time; `gx_dl_metal.m`
texture store becomes an array keyed by generation (or per-segment replaceRegion);
`gxh_dl_draw` loops segments in order; FIRST segment keeps `MTLLoadActionClear`, later segments
MUST use `LoadActionLoad` (else pass N wipes pass N−1 — the classic trap). Single-bind subjects
degenerate to exactly one segment ⇒ byte-identical behavior today.

Stats law must not move (datum §4): `dl_calls==3`, `verts==100`, `tris==50`, `frames_presented==1`
per present (menu post-R-c'); `vtxdesc==3`; `clrpos_flushes==0`.

## 2. Engine read at HEAD (committed reads, verbatim anchors)

| file:line | fact |
|---|---|
| `gx_dl.c:98` | `gx_dl_fifo_reset()`: `g_fifo_n = 0; g_vcn = 0;` — the ONLY per-frame batch reset (driver-called) |
| `gx_dl.c:74-75` | `g_vc`/`g_vcn` statics; `MAX_TRIS 4096` / `MAX_VERTS 2048` (`gx_dl.c:73-74`) |
| `gx_dl.c:98` | `g_vcn` reset here only — **never** in `gx_dl_present` (grep-verified) |
| `gx_dl.c:267-272` | `gx_dl_call_display_list`: alignment checks, `dl_calls++`, `run_words(list, nbytes/4, 1, 0)` — immediate decode |
| `gx_dl.c:274-275` | `gx_dl_flush`: `run_words(g_fifo, g_fifo_n, 0, 0)` — decode-only; present() draws |
| `gx_dl.c:282-284` | `gx_dl_set_texture` → `gxh_dl_set_texture` (single global replace) |
| `gx_dl.c:308-317` | `gx_dl_present`: GX_DL_DEBUG vertex dump (if `frames_presented==0`), ONE `gxh_dl_draw`, `frames_presented++` on rc==0 |
| `gx_dl.c:98-99` + `:315` | `frames_presented` counts presents, not passes; no per-pass counting exists |
| `gx_dl_metal.m:27` | `static id<MTLTexture> g_tex;` — one global, no array, no per-segment store |
| `gx_dl_metal.m:241-282` | `gxh_dl_draw`: one pass descriptor, `LoadActionClear`, `setFragmentTexture:g_tex`, ONE drawPrimitives call, `[d present]`, `g_last_cb/g_last_drawable` set, rc 0 |
| `gx_dl_metal.m:285-358` | `gxh_dl_draw_plate`: **the existing N-bind pattern** — 8 (texture, triangle-run) pairs under ONE pass descriptor, `LoadActionClear` once, per-slice `replaceRegion` + `setFragmentTexture:` + drawPrimitives (`:349-355`), ONE present. **This is the seat's template.** |
| `gx_dl_metal.m:389-411` | `gxh_dl_sample`: reads `g_last_drawable.texture` AFTER the draw; returns 0 ok, 6 no-frame; `[g_last_cb waitUntilCompleted]` |
| `gx_dl_metal.m:355-387` | `gxh_dl_verify`: same post-draw readback, ±2/255 tolerance |
| `gx_dl_metal.m:446-504` | `gxh_dl_dump`: PPM dump of the LAST drawable (post-present), GX_DL_DEFLICKER=1 optional 7-tap |
| `gx_dl.h:63-65` | `gx_dl_call_display_list` / `gx_dl_flush` — one-call-per-list, one-flush-per-frame |
| `gx_dl.h:99-104` | `gxh_dl_draw_plate` — 8-bind one-present template (R-d2) |

## 3. Consumers (git grep at HEAD — full census)

`git grep -n 'gx_dl_set_texture\|gx_dl_call_display_list\|gx_dl_flush\|gx_dl_present\|gxh_dl_draw\|gxh_dl_sample' HEAD -- host/ compat/ src/`:

| file | lines | class |
|---|---|---|
| `host/gx/dl/gx_dl.c` | 5 | engine (the surface being changed) |
| `host/gx/dl/gx_dl.h` | 10 | engine headers (prototypes + stats struct) |
| `host/gx/dl/gx_dl_metal.m` | 4 | engine backend |
| `host/gx/dl/gx_dl_driver.c` | 6 | subject binary: `gx_dl` (P2-Z gate, 30 frames) |
| `host/gx/dl/gx_menu_driver.cpp` | 13 | subject binary: `gx_menu` (R-a+R-b, HEAD stats vtxdesc==3/dl_calls==2/tris==20/verts==40/frames==1) |
| `host/gx/dl/gx_logo_driver.cpp` | 18 | subject binary: `gx_logo` (V5 era CLUT + L8 frames + L9 seq/composite + settled plate) |

**No other file in `host/`, `compat/`, `src/` references any of these.** Explicit non-consumers (grep-verified 0 hits for `gx_dl`/`gxh_dl`): `host/bringup/hg3_walk_test.cpp`, `hg3_trial_test.cpp`, `hg3_heap_supply.cpp`, `font_test.cpp`, `hg1_test.cpp`, `hg2_test.cpp`, `ladder6_test.cpp`, `host/gx/gx_window_driver.c`, `host/gx/gx_metal.m`, `host/input/*`, `host/gx/vi_branch_driver.c`, `host/gx/run_window.sh`, `host/gx/run_vi.sh`, `host/input/run_input.sh`, `host/bringup/run.sh`.

**Link-graph (gx_dl.mk at HEAD):** `gx_dl` ← `gx_dl_driver.o + gx_dl.o + gx_dl_metal.o`;
`gx_menu` ← `gx_menu_driver.o + gx_dl.o + gx_dl_metal.o` (+ crt0/osinit/osalloc_era);
`gx_logo` ← `gx_logo_driver.o + gen/ladder6_logo_glue.o + gen/ladder6_gx_glue.o + gx_dl.o + gx_dl_metal.o` (+ bringup fragment);
`gx_logo_av1` ← `gx_logo_driver_av1.o` + same (AV-1 stand-in palette, `-DGX_LOGO_AV1`).
`gx_menu` links NO ladder6/bringup objects (pure BE32 word tables). hg3/font/input/window/vi
subjects link none of these.

## 4. Per-subject blast matrix

### 4.1 gx_dl (driver `gx_dl_driver.c`) — preview subject `dl`; no run.sh leg
- **Bind sequence today:** 1 `gx_dl_set_texture` (4×4 RGBA8, line 93, once per process). Per frame:
  PATH A (even frames): FIFO capture → `gx_dl_flush` → `gx_dl_present` → `gxh_dl_verify`;
  PATH B (odd frames): FIFO CP 0x40 call → flush → present → verify. **1 present per frame, 30 frames.**
- **Must stay byte-identical:** vertex stream order (POS3F32→CLR1U32→TEX2F32 slice order in
  `run_stream`), NDC transform (`push_scratch_vert`), clear color `{0,0,0,0}` (tex16 diagnostic
  uses {3,7,11}), 7-point ±0 verify gate, dump hook timing (`gxh_dl_dump` at frame 0 only, inside
  `if (f == 0 && GX_DL_DEBUG)`), `frames_presented == 30` (`run_dl.sh`-grade: driver returns 5 if
  `frames_presented != FRAMES`).
- **Regression check:** `preview.sh dl` (driver rc=0, `== TEX16`/`gx_dl f%02d` lines, `presented=30`)
  or direct `./build/gxdl/bin/gx_dl` — expect `gx_dl: PASS — first TEXTURED geometry`.
- **Segment model:** degenerates to ONE segment (whole FIFO/CP batch) per frame.

### 4.2 gx_menu (driver `gx_menu_driver.cpp`) — preview subject `menu`; no run.sh leg
- **Bind sequence today (HEAD):** 1 `gx_dl_set_texture` (256×256 CI4 font page, line 180, once).
  Drive: `gx_dl_set_vtx_desc(TEX0, 0)` → `gx_dl_call_display_list(gx_menu_list_a, …)` (LIST-A chrome:
  2 vdescs — fan 0xA4000400 + quad 0x84001000) → `gx_dl_set_vtx_desc(TEX0, DIRECT)` →
  `gx_dl_call_display_list(str, 512)` (LIST-B-STR: 5 quads) → `gx_dl_flush` → `gx_dl_present`.
  **1 bind, 2 display-list calls, 1 flush, 1 present, 1 frame.**
- **TARGET regime (R-c' trio, uncommitted — read as datum only, NEVER as working tree):** 2 bind
  generations (chrome CI8 → font), 3 display-list calls (LIST-C + LIST-D + LIST-B-STR), 1 present.
  Stats move `dl_calls==2→3`, `tris==20→50`, `verts==40→100` (datum §4).
- **Must stay byte-identical:** vertex stream order (LIST-A/B word tables — untouched), NDC,
  clear color `{3,7,11,255}`, Z (`GX_MENU_RB_ZB`/`C1200000` = −10.0f per rc-slice §1c; HEAD
  `gx_menu_list_a`/`b` use `0xC1200000`), ±0 11-cell gate (HEAD) / 24-cell roster (post-R-c'),
  `gxh_dl_sample` AFTER draw (gate samples the FINAL composite — see §5(a)), `frames_presented==1`.
- **Regression check:** `preview.sh menu` (driver rc=0 + `== gx_menu R-a+R-b: 13/13 PASS=` HEAD →
  19/19 post-R-c'; stats line) — preview exit rc NOT the gate (driver-iter outputs are, per datum §1).
- **Segment model (target):** 3 segments / 2 bind generations per frame — THE multi-bind subject.
  Chrome segments (LIST-C, LIST-D) first, text segment (LIST-B-STR) last.

### 4.3 gx_logo (driver `gx_logo_driver.cpp`) — preview subjects `logo` / `logo-genuine` / `frames-genuine`
- **Bind sequence today (HEAD):**
  - **Fixture regime (L7):** 1 `gx_dl_set_texture` (line 835, `g_tex_w×g_tex_h`) per process,
    1 `render_tick()` → 1 present (`g_frames==1`). Stats: `frames_presented==1`.
  - **V5 genuine regime (L8 frames, `GX_FRAMES_GVM`+`GX_FRAMES_SLICES`):** 2 `gx_dl_set_texture`
    (lines 1077-ish, slots 0 and 8), 2 `render_tick()` → 2 presents.
  - **L9 seq-capture + composite legs (`GX_FRAMES_EXIT`):** G1 leg = 1 set_texture (line 1302,
    seq_texb) + 1 render_tick; U2/U3 canary legs = 1 set_texture + 1 present each (via
    `l9_alt_law_present`, lines 594-598); 2 restore legs = 1 set_texture + 1 render_tick each
    (lines 1611/1634); L9-H1 hold loop = **0 set_texture, 61 render_ticks** (texture stays bound
    from G1 — 61 presents); L9-F1 fade loop = 1 set_texture (line 1686) + 1 render_tick per tick
    (32 ticks, 32 presents). **1 present per tick, 1 set_texture per tick (or 0 in hold loop) — never >1.**
  - **Settled plate (`GX_FRAMES_SETTLED`):** 0 `gx_dl_set_texture` — `compose_settled_plate`
    (line 654) calls `gxh_dl_draw_plate` directly with 8 inline textures: **0 binds via the gx_dl
    path, 1 present, 0 `frames_presented` increments** (bypasses `gx_dl_present` entirely —
    the FRM-3 deviation, SETTLE-1).
- **Must stay byte-identical:** vertex stream order (render_tick's `GX_DL_QUADS` 4-vert recipe,
  `px{0,0,1,1}/py{0,1,1,0}/uv{00,01,11,10}`), NDC, clear color black (`render_tick` line 387:
  `{0,0,0,0}`), TEXN/TEXW/TEXH env-peek (main :660-677), L8-S2/L9-C2/L9-G1/L9-H1/L9-F1 ±0 gates,
  dump hook timing (`gxh_dl_dump("/tmp/logo_dump.ppm")` at END of main, line 1780 — after ALL legs,
  after the settled plate if it rides; NOT per frame), `frames_presented` cumulative (L7 leg
  asserts `g_frames == 1` at L7-R3 — the GX_FRAMES_EXIT/SETTLED regimes ADD presents beyond the
  L7 assert, so `frames_presented` is cumulative-per-process and must NOT be reset by the seat).
- **Regression check:** `preview.sh logo` (fixture), `preview.sh logo-genuine` (V5),
  `preview.sh frames-genuine` (L8+L9) — driver rc=0 + `== P2-BA logo: N/N PASS=` + dump hook fired.
  Direct: `GX_DL_DEBUG=1 ./build/gxdl/bin/gx_logo` (fixture) / + `GX_LOGO_GVR`/`GX_LOGO_GVP`
  (genuine) / + `GX_FRAMES_GVM`/`GX_FRAMES_SLICES` (frames-genuine).
- **Segment model:** degenerates to ONE segment per `render_tick` (FIFO path). The settled-plate
  leg is NOT a gx_dl segment — it's `gxh_dl_draw_plate` (the seat's template, already N-bind).

### 4.4 gx_logo_av1 (AV-1 stand-in palette, `-DGX_LOGO_AV1`)
- Same as 4.3, fixture regime, synthetic palette (AV-1) — build target `logo-av1`,
  run via `run_window.sh` (line 39). No preview subject of its own.
- **Regression check:** `run_window.sh` leg 3 (`gx_logo_av1`, rc=0).

### 4.5 Input / window subjects — NO engine linkage
| subject | link | regression check |
|---|---|---|
| `gx_window` (`host/gx/gx_window_driver.c`) | `gx_metal.m` only — NOT gx_dl | `run_window.sh` leg 1 (30 frames, rc=0) |
| `gx_vi` / `vi_branch` | `gx_vi.c` — NOT gx_dl | `run_vi.sh` (if green) |
| `hg3_input` (`host/input/run_input.sh`) | input.mk only — NOT gx_dl | `run.sh` leg 13 (`hg3_input: EXIT=0 (17/17…)`) |
| `hg3_walk_test` | NOT gx_dl | `run.sh` leg 11 |
| `hg3_trial_test` | NOT gx_dl | `run.sh` leg 12 |
| `font_test` | NOT gx_dl (F6 render = CPU quad-stream fnv gate, no GPU replay) | `run.sh` leg 14 |
| `hg1_test` / `hg2_test` | NOT gx_dl | `run.sh` legs 9/10 |
| ladder1–7, prs_golden, boot_spine | NOT gx_dl | `run.sh` legs 1–8 |

**Verdict:** the engine-riding set is exactly **4 binaries** (gx_dl, gx_menu, gx_logo, gx_logo_av1);
everything else in run.sh/run_window.sh/run_vi.sh is Δ0 (no engine linkage — MUST NOT move).

### 4.6 run.sh's EXIT=0 legs — engine touches NONE of them
`grep -c 'EXIT=0' host/bringup/run.sh` = **14** (not 15; the 15th echo line is `BRINGUP GREEN` with no EXIT=0).
Legs: boot_spine · prs_golden_test · ladder_test · ladder3_test · ladder4_test · ladder5_test ·
ladder6_test · ladder7_test · hg1_test · hg2_test · hg3_walk_test · hg3_trial_test · hg3_input · font_test.
None link gx_dl (§3). They are the Δ0 no-move class: `sh host/bringup/run.sh` must stay rc=0 with
14 EXIT=0 greps — any non-menu move is a collision STOP.

### 4.7 run_window.sh legs (gx_window + logo + logo-av1)
| leg | binary | engine |
|---|---|---|
| 1 | gx_window | no |
| 2 | gx_logo (fixture) | YES — 4.3 |
| 3 | gx_logo_av1 | YES — 4.4 |

## 5. Special rows

### (a) gxh_dl_sample reads the drawable AFTER draw — multi-pass composite order
- `gxh_dl_sample` (gx_dl_metal.m:389) reads `g_last_drawable.texture` after `[g_last_cb waitUntilCompleted]`.
  In the multi-pass design there is ONE drawable per present (one pass descriptor); the final
  drawable holds the composited result of ALL segments. Sampled cells see whatever the LAST
  segment that covers them painted. **There is no per-pass sample seam — sampling is end-of-present.**
- Menu gate (R-c' target): chrome segments (LIST-C, LIST-D) paint the 9-slice chrome in rect
  (50..162, 310..406); the text segment (LIST-B-STR) paints glyph quads in the text band
  (x 70..131, y 330..335) — **inside the chrome rect**. Required order (rc-slice §3):
  ```
  gx_dl_boot();
  gx_dl_set_texture(chrome CI8 page);                    /* gen 0 */
  gx_dl_set_vtx_desc(TEX0, DIRECT);
  gx_dl_call_display_list(LIST-C);                      /* chrome 9-slice */
  gx_dl_call_display_list(LIST-D);                      /* interior */
  gx_dl_set_texture(font CI4 page);                     /* gen 1 */
  gx_dl_call_display_list(LIST-B-STR);                  /* glyphs */
  gx_dl_flush(); gx_dl_present();
  ```
  Text MUST paint last — the chrome cells (G-C1..C13 at (66,326),(146,326),(66,390),(146,390),
  (98,326),(98,390),(66,358),(146,358),(98,358),(122,326),(106,363),(59,324),(106,387)) all sit
  OUTSIDE the text band (y 330..335 / x 70..131), so the later text pass does NOT overwrite them;
  the text cells (T1..T8 at (71,335),(70,335),(80,330),(81,335),(92,334),(96,334),(115,334),(126,335))
  sit INSIDE the chrome rect and must read glyph texels — the text pass must win there.
  **Draw order is load-bearing; do not merge the passes, do not reorder, do not draw text first.**
- Existing subjects: all single-bind → one segment → byte-identical by construction.
- The seat must NOT make the chrome pass `LoadActionLoad`-into-nothing — chrome is the FIRST
  segment (`LoadActionClear` + clear color); text is the later segment (`LoadActionLoad`).

### (b) frames_presented with N draw passes
- `frames_presented` must still increment **exactly once per `gx_dl_present`** (rc==0). The seat
  must NOT count passes or segments as presents. `gx_dl_present` remains the only presenter;
  `gxh_dl_draw_plate` (settled plate) continues to bypass it (0 increments, FRM-3/SETTLE-1).
- Stats law (datum §4): menu `frames_presented==1`; logo fixture `==1`; L8 `==3` cumulative
  (1 L7 + 2 L8) — do NOT reset `g_st`; the stats law is per-process cumulative.

### (c) GX_DL_DEBUG dump after all passes
- `gx_dl_present` (gx_dl.c:309) prints the merged vertex batch (`g_vc`/`g_vcn`) when
  `GX_DL_DEBUG` && `frames_presented==0` — i.e., once per process, on the FIRST present,
  BEFORE the draw. The merged batch is the union of all segments — keep it.
- `gxh_dl_dump` (menu: after `drive()`; logo: end of main; dl: frame 0) reads `g_last_drawable`
  — must be the final drawable of the final present. With one pass descriptor per present this
  holds automatically; the seat must ensure `g_last_drawable` is set ONCE per present (not per
  segment).
- The dl subject's dump is frame 0 of 30 (not the final frame) — do not "fix" this; it's the
  existing dump-hook timing and must stay.
- Logo dump is gated on `failures == 0` (end of main) — must stay.

### (d) the ring / per-frame reset — the seat must ADD or WARN
- Today there is **no ring**: one global `g_tex`, one merged `g_vc`/`g_vcn`, cumulative `g_st`.
  `g_vcn` resets ONLY in `gx_dl_fifo_reset()` (gx_dl.c:98), which the **menu driver never calls**
  (HEAD menu = one frame per process by convention; grep-verified). `g_vc` contents are never
  cleared (only `g_vcn=0` makes them unread). `frames_presented`/`g_st` are never reset.
- The seat's 8-slot ring (generation-keyed texture store, per datum §4) must:
  - **Bound generations per frame** (menu: 2; logo: 1; frames-genuine L8: 1; L9: 1 per tick) —
    8 slots is generous; anything beyond 8/frame is a fail-loud, not a wrap.
  - **Reset the segment table at the end of `gx_dl_present`** (the frame boundary the seat adds),
    NOT in `gx_dl_fifo_reset` (menu never calls it) and NOT before the draw (would clear
    segments before use). The seat must snapshot segments + generation state at the top of
    `gx_dl_present`, draw, then reset the table + ring for the next frame.
  - **Do NOT reset `g_st`** (stats cumulative — laws read them), **do NOT reset `g_vcn`/`g_vc`**
    in present (debug dump reads them), **do NOT reset `frames_presented`** (law).
  - The texture store keyed by generation must survive across frames (the L9 hold loop re-presents
    61 times with the G1 bind — textures from frame N must remain valid in frame N+1, or the
    ring must be re-bound each frame — the seat must document which).
- **Warn:** if the seat instead puts the reset in `gx_dl_fifo_reset`, the menu subject (which
  never calls it) silently inherits stale segments across frames — a multi-frame menu run would
  double-draw. Prefer the `gx_dl_present`-boundary reset.

## 6. Machine-checkable battery for the seat (exact commands)

All commands from repo root `/Users/scott/Hermes/pso-metal`. The seat builds; this doc changes nothing.

```bash
# 1. BUILD (engine + 3 subjects)
make -f host/gx/dl/gx_dl.mk all menu logo logo-av1

# 2. gx_dl (PATH A/B, 30 frames) — expected greps:
GX_DL_DEBUG=1 ./build/gxdl/bin/gx_dl
#   "gx_dl f%02d: " lines x30 (PASS/FAIL), "frames=30 vtxdesc_cmds=30 dl_calls=15 verts=120 tris=60 presented=30 verify_failures=0",
#   "gx_dl: PASS — first TEXTURED geometry"

# 3. gx_menu (R-a+R-b HEAD; R-c' post-change) — expected greps:
GX_DL_DEBUG=1 ./build/gxdl/bin/gx_menu
#   HEAD: "== gx_menu R-a+R-b: 13/13 PASS ==", "vtxdesc_cmds=3 dl_calls=2 clrpos_flushes=0 verts=40 tris=20 presented=1 verify_failures=0",
#   post-R-c': "19/19 PASS" + "vtxdesc_cmds=3 dl_calls=3 verts=100 tris=50 presented=1 verify_failures=0" (driver rc=0)
#   24-cell roster post-R-c' (got[32]); CA-R1..4 ids 9–12, RB_CANARY_MAX 12

# 4. gx_logo fixture — expected greps:
GX_DL_DEBUG=1 ./build/gxdl/bin/gx_logo
#   "== P2-BA logo: 13/13 PASS ==" (fixture regime)

# 5. gx_logo AV-1 — expected greps:
./build/gxdl/bin/gx_logo_av1
#   "== P2-BA logo: 13/13 PASS ==" (AV-1 stand-in regime)

# 6. Preview subjects (NOT the gate — driver-iter outputs are; see datum §1):
sh host/gx/preview/preview.sh dl 1
sh host/gx/preview/preview.sh menu 1
sh host/gx/preview/preview.sh logo 1
sh host/gx/preview/preview.sh logo-genuine 1
sh host/gx/preview/preview.sh frames-genuine 1
#   expected: "driver rc=0, dump hook fired" per iter; preview.log shows rc;
#   frames-genuine: dump leg "driver rc=0, dump hook fired" (window leg may be MARKED SKIPPED headless)
#   NOTE: preview.sh exits 1 only when an artifact is MISSING — a driver rc=4 with a valid dump
#   still exits 0. Grep the driver-iter line, never the preview exit.

# 7. run.sh — the Δ0 no-move class (14 legs, none engine-touching):
sh host/bringup/run.sh
#   expect rc=0, 14x "EXIT=0" (boot_spine..font_test), "BRINGUP GREEN"

# 8. run_window.sh — window leg + the two logo legs (engine):
sh host/gx/run_window.sh
#   expect gx_window rc=0, gx_logo rc=0, gx_logo_av1 rc=0
```

Expected regression per subject (name):
- gx_dl → `preview.sh dl` / direct binary — `gx_dl: PASS`
- gx_menu → `preview.sh menu` / direct binary — `== gx_menu … PASS ==` + stats law
- gx_logo fixture → `preview.sh logo` / direct binary — `== P2-BA logo: 13/13 PASS ==`
- gx_logo genuine → `preview.sh logo-genuine` (fixture regime must stay 13/13 Δ0)
- gx_logo frames-genuine → `preview.sh frames-genuine` (dump leg; L8-S2/L9 legs green)
- gx_logo_av1 → `run_window.sh` leg 3 — `== P2-BA logo: 13/13 PASS ==`
- run.sh → `sh host/bringup/run.sh` — rc=0, 14 EXIT=0 greps
- run_window.sh → leg 1 gx_window rc=0 (not engine; Δ0)

Canary legs the seat must NOT break (menu, forked, ids 1–8 at HEAD):
1 CA-1 stream-past-end · 2 CA-2 unsupported prim · 3 CA-3 misaligned DL · 4 CH-1 reorder ·
5 CH-2 0x98 swallow · 6 RB-CA-6 advance-order · 7 RB-CA-7 slot-source · 8 CA-A3-2 oldpol.
Post-R-c': ids 9–12 CA-R1..4 (bind-order flip CA-R3 = the multi-bind coherence tooth).

## 7. VERDICT

EXPECTED-REGRESSION-SURFACE = **4 engine-riding subjects / 7 engine-touching legs**:

- 4 subjects: gx_dl · gx_menu · gx_logo (fixture/genuine/frames-genuine regimes) · gx_logo_av1
- 7 engine-touching legs: `preview.sh dl` · `preview.sh menu` · `preview.sh logo` ·
  `preview.sh logo-genuine` · `preview.sh frames-genuine` · `run_window.sh` leg 2 (logo) ·
  `run_window.sh` leg 3 (logo-av1)
- 0 engine-touching legs in run.sh (14 legs, all Δ0) · 0 engine-touching legs in input/window/vi/hg3/font
- 1 engine-touching build-target-only subject: gx_logo_av1 (no preview subject; run_window.sh leg 3)

Everything else (window, vi, input, hg1/hg2/hg3, font_test, ladders, prs, boot_spine, run.sh)
is the Δ0 no-move class: no gx_dl/gxh_dl linkage (§3), MUST NOT move — any non-menu move is a
collision STOP.

*Claims==stat: docs/p3-multibind-blast-1.md (1 file). Evidence: all §1–§6 cites are `git show HEAD:`
reads at f8ee877 this turn; counts re-verified by grep (14 EXIT=0, 4 binaries, 7 legs).*

---
**P3-L2-STAMP-7 (2026-12-02) — multibind-blast-1 landing-errata stamp (append-only, zero-build, own-path explicit pathspec; trio committed b21b669, 0 M; submodule 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Stale lines :4 (HEAD f8ee877) / :113 ("13/13 PASS -> 19/19 post-R-c'" — now landed) / :267 (HEAD 13/13 PASS quote — superseded) / :269 (RB_CANARY_MAX 12 — now live) / :329-330 (f8ee877 evidence — historical).
Corrected: engine landed `2082ffb` (honest 17/19, sheet-dispute); RC-RESEAT-2 `b21b669` LANDED — 19/19 + run.sh rc=0, trio committed, 0 M; RB_CANARY_MAX 12 live; driver 616L; preview.sh 342L.
Re-check: `git log -1 --format=%h --grep '^P3-RC-RESEAT-2'` -> b21b669; `git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'` -> RB_CANARY_MAX 12.
