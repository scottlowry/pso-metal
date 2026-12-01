# P2-F8-G5-SPEC-1 — per-row landing specs, F8 screen group G5 (world/in-world draw passes, 21 rows) — card t_f8g5spec

ZERO-BUILD intake sheet. No `make`, no test binary, no `host/**` write, no waiver touch. Submodule READ-ONLY: gitlink at HEAD = pin `6b38b538372ce6d9bba71d318709940398ae89d3`; checkout verified same-turn detached clean (`git status --porcelain` empty, intake AND final), observed at descendant `107f6233c9da` at intake (pin proven ancestor-of-checkout via `merge-base --is-ancestor`) and BACK at pin at final check — sibling seats flip this checkout mid-task; NOT written by this seat either way — every era read is object-level `git -C external/pso-decomp show 6b38b53837:<path>`, so checkout drift touches zero cites. Host reads `git show HEAD:<path>` — HEAD = `6ba40f49109a4775d5acb0f410d77f1978c25396`; `git diff --name-only 79c8f27 HEAD -- host/` = **empty** (f348a04/6ba40f4 are docs-only), so every g3-spec §2 anchor stays exact. `build/` untracked dirs excluded; disc path never printed; never pushed; board untouched; own-path add only.

Sources: docs/p2-font-f8-1.md §4-G5 + §5 census, docs/p2-f8-g3-spec-1.md (format + scaled-twin first-landing), docs/p2-f8-g34-settle-1.md (arity/settle grammar), docs/p3-first-window-1.md §2-§4 (rung scope), 79c8f27 (G1 trio + R7-R11 gates on host).

## 1. Census re-verify — 21 CONFIRMED, three corrections flagged per law

Pin grep (`draw_menu_*` chain-API rows, §2 C2.1 counting convention = static call-site rows): **TDLGraph.cpp 9** (:242/:243/:245/:246/:247/:249/:250/:251/:252; :244/:248 are `right=`/`bottom=` assignments, not draws) + **TObjAreaWarpEndingJung.cpp 9** (:1099-:1106/:1109; :1107/:1108 color/bracket lines) + **TObjTombstone.cpp 2** (:521/:525) + **TObjOnlineEndingMain.cpp 1** (:311) = **21**, matching f8-1 §5. Width rows :237/:495/:516/:1095/:308 live in G1's 16 — already LANDED at 79c8f27 as gates G1i/G1g/G1h/G1j/G1k (font_test.cpp :1573-:1582 / :1563-:1572). No G5 count correction. Flagged:

- **C5.1 Bracket misattribution.** f8-1 §4-G5 "smallest slice: TDLGraph shadow stack … pure `reset_gauge`/`end_render_forward` bracket + 9 wrapper calls" — the bracket is **inside the walk**: era `TNECFontEORFunction.cpp:438` `TWindowSubStatusDisp::reset_gauge((0));` / `:487` `TWindowSubStatusDisp::end_render_forward();`, and the host F6 twin already lands them as recorder stubs (`font_test.cpp:1041-1043` `f6_reset_gauge` = era :417-418 twin; `:1125` `end_screen_draw_h`; era def :417 `end_render_forward() { end_screen_draw(); }`). All four G5 consumer files: **0** references to `reset_gauge`/`end_render_forward` (grep-counted at pin). No caller-side bracket duty exists for the 18 wrapper rows.
- **C5.2 Jung "same grammar" understated.** f8-1's G5 row says "same grammar, ending-screen colors". Shadow-stack order is indeed identical to TDLGraph (verified draw-by-draw: (−2,−2)(0,−2)(+2,−2)(−2,0)(+2,0)(−2,+2)(0,+2)(+2,+2)+core(0,0)), but the core :1109 sits **inside** `TParticleCtrl::begin_effect_render()` :1108 / `end_effect_render()` :1110 — the only caller-side bracket in G5 — colors are alpha-nibble `color = (u8)alpha << 24` :1098 (shadows) / `| 0xFFFFFF` :1107 (core), and the fn is `#pragma opt_common_subs off`-wrapped (:1082/:1112).
- **C5.3 Tombstone static vs dynamic.** :521 fires 8× per non-empty label ×6 labels (era loop :519, offsets from `tombstone_name_label_offset_table[8]` def :76-78) = up to 48 outline draws + 6 cores per frame; :525 once per label. Census counts static call-site rows (consistent G1-G4 convention); the gate streams model the full 8-way table order — which is **clockwise** `(0,-2)(2,-2)(2,0)(2,2)(0,2)(-2,2)(-2,0)(-2,-2)` (:77), a different order than TDLGraph/Jung → distinct composite fnv, free discriminator.
- Inherited: f8-1 §5 "G4 7" → 9 (settle-1 §2 census correction; group total 67→69). G5's 21 unaffected.

## 2. Re-anchored host cites at HEAD `6ba40f4` (all verified same-turn via `git show HEAD:<path>`)

| cite | value |
|---|---|
| F6 walk twin | font_test.cpp **:1086** `static void f6_draw_string(const char *s, s32 color, u32 flags, f32 x, f32 y, f32 scale,` (+ `v_canary`,`law_check` params); internal bracket :1094/:1125; `flags &= 1` :1095 (era :439) — newline mode x+=9 :1102 vs wrap y+=20 :1103 |
| wrapper twins | **:1128** `draw_menu_text_h` (era :494-496) / **:1131** `draw_menu_font_string_white_h` (era :506-508) |
| G1 trio | **:1438** `_substatus` (era :112) / **:1464** `f8_calc_text_width` (era :147) / **:1490** fullwidth (era :198); section header :1429, `leg_f8_g1()` :1534, gates :1537-:1609, in-run canary block :1610-:1615, main dispatch :1658, file end :1676 — F8.G5 appends after |
| G5-relevant width pins | G1g :1563-:1568 (Tombstone labels {SCOTT,AI,"",PSO,X,12345678} max w=96 half=48.0), G1h :1569-:1572 (`:112`-twin `SCOTT`=63), G1i :1573-:1576 (`" 42%"` w=48), G1j :1577-:1579 (`"AREA WARP"` w=109 half=54), G1k :1580-:1582 (`"ONLINE"` w=67) |
| stream pins / recorder stubs | `F6_STREAM_ASCII 0x53C48C3D1EF2A2F7ull` :911; `set_default_alpha_blend_h` :1033, `end_screen_draw_h` :1035, `f6_extents` :1066, `draw_textured_quad_at_depth_h` :1072, `f6_bind_glyph` :1078 |
| effect-render precedent (Leg B) | `gen_ladder7_runframe.py:165-166` (verbatim era `EffectRender.cpp:10` slice: `{ disable_scene_fog(); apply_scene_fog(); }`), `include/ladder7_run_prelude.h:330` (`TParticleCtrl` statics), witness names `ladder7_seam.cpp:57` (`rt2:begin_effect_render`), proof precedent `ladder7_test.cpp:285-287` (L7-P10a) |
| build grammar | bringup.mk **:598** `FONT_SRC := …TNECFontEORFunction.cpp`, font_test.o rule **:604-606**, link **:611-612** — font_test-only edit = zero link-set change |
| era symbols @pin | psov3/symbols.txt :8680 `draw_menu_font_string` 0x8014556C size 0x1C0, :8681 `_scaled` 0x8014572C 0x24, :8682 `draw_menu_text` 0x80145750 0x28, :8678 `end_render_forward` 0x80145508 |

**Zero host hits (verified `git grep … HEAD -- host/`):** `draw_menu_text_scaled` = **0** (G3 spec is a plan, not code — twin still FIRST-LANDING; shared with G3 Leg B row 1's G3j), `text_draw` = 0, `TObjWarpString` = 0. `TDLGraph`/`TObjTombstone`/`AreaWarpEndingJung`/`OnlineEndingMain` hit ONLY as G1 gate comments (:1563-:1582) — no carriers. **Clip-state finding: none of the 21 rows consumes `text_draw_*` clip state** — the walk body (era :419-487, host :1086-1126) contains zero clip references; clip consumption is `draw_window_text`-only (f8-1 C2.2, G2 lane). G5 rows consume per-call walk bracket + (Jung only) the effect-render bracket.

## 3. Method (per G3 precedent)

All 21 rows land as an **F8.G5 section in `font_test.cpp`**: replay each era call through the landed twins with era-exact args on local era-shaped fixtures, asserting per-draw quad-stream fnv + composite 9-call stream (order-included) + depth-arg witnesses. Replay gates bypass enclosing screen functions (`TDLGraph::render` :72-81, `TObjTombstone::draw_name_labels` :480, `TObjWarpString::render` :1085, `TObjOnlineEnding::render` :282) exactly as G3 bypassed screen fns — outer frame context (`set_default_alpha_blend` :73, `TCameraCtrl::restore_full_screen_view/saved_view` :74/:78, world push/pop matrices :290-295/:313-319, `project_to_screen` :492) is **argument provenance, not consumed state**, and is disclosed as such.

## 4. Per-row landing specs (cheapest-first legs; verbatim era cites @`6b38b53837`)

### Leg A — TDLGraph shadow stack, grammar rep (9 rows; 1 build event; zero new twins)

Def :236 `void TDLGraph::draw_outlined_string_right_aligned(s32 x, s32 y, char *str) {` — **s32** params; caller :218-:233 (`m_flags & 2` gate :222, clamp :225-:229, `sprintf(buf, "%3d%%", percent)` :230), invoked `draw_percent_text(615.0f, 418.0f)` :77. Fixture: str `" 42%"` (w=48, G1i), left=567.0 (x=615), top=418, right=569 (:244), bottom=420 (:248).

| # | row | era call (verbatim) | serving twin | host flip (F8.G5a–i) |
|---|---|---|---|---|
| 1 | TDLGraph.cpp:242 | `draw_menu_text(left - 2.0f, top - 2.0f, str, 0xFF000000);` | `draw_menu_text_h` :1128 | G5a: per-draw stream fnv = pinned wrapper stream translated (−2,−2); color 0xFF000000 |
| 2-8 | :243/:245/:246/:247/:249/:250/:251 | same call, offsets (0,−2),(+2,−2),(−2,0),(+2,0),(−2,+2),(0,+2),(+2,+2) — `right`/`bottom` locals :244/:248 | same | G5b–h: same stream at 7 offsets; composite 9-call fnv pins ORDER (C5.3 grammar) |
| 9 | :252 | `draw_menu_text(left, top, str, 0xFFFFFFFF);` | same | G5i: white core (0,0) — stream == :243's pin, color nibble differs |

**Leg A canary:** plant the shadow/core pair swap — draw #2 (:243 `(left, top-2, 0xFF000000)`) at the G5i pin and the core at the G5b pin → color+y mismatch inside the composite → MUST trip (G3 Leg C pair-swap precedent; TDLGraph = the shadow-stack grammar rep per f8-1).

### Leg B — Jung warp-string stack (9 rows; 1 build event; one 2-line first-landing)

Def :1085 `void TObjWarpString::render() {`; preamble verbatim: :1094 `pos.packed = get_screen_position(client_id);` (table home :1114-:1115, local era-shaped fixture), :1095 `width = calc_text_width(text) >> 1;` (G1j), :1096 `pos.xy.x -= (f32)width;`, :1098 `color = (u8)alpha << 24;` — fixture text `"AREA WARP"`, alpha pinned.

| # | row | era call (verbatim) | serving twin | host flip (F8.G5j–s) |
|---|---|---|---|---|
| — | (bracket) :1108/:1110 | `TParticleCtrl::begin_effect_render();` / `end_effect_render();` | **FIRST LANDING** (local counted twin; era body via ladder7 slice `EffectRender.cpp:10`, §2) | G5j: begin/end counted stub pair + witness counter, L7-P10a grammar |
| 1-8 | :1099-:1106 | `draw_menu_text(pos.xy.x - 2.0f, yt = y - 2.0f, text, color);` … 8-way (same order as Leg A; inline `yt/xr/yb` assigns :1099/:1101/:1104) | `draw_menu_text_h` :1128 | G5k–r: 8 streams at alpha-only color `(u8)alpha<<24` — RGB nibble = 0x000000, distinguishes from Leg A black |
| 9 | :1109 | `draw_menu_text(pos.xy.x, y, text, color);` (color = `((u8)alpha << 24) \| 0xFFFFFF`, :1107) | same | G5s: core stream at (0,0), bracket witness sequence = shadows-then-begin-then-core-then-end |

**Leg B canary:** plant the core draw BEFORE `begin_effect_render` (swap :1108 bracket with :1109 draw) → bracket-witness sequence gate MUST trip — this row's whole bracket-context point (C5.2); stream fnv alone would not see it.

### Leg C — direct 6-arg + pass-through rows (3 rows + scaled twin; 1 build event)

| # | row | era call (verbatim) | serving twin | host flip (F8.G5t–w) |
|---|---|---|---|---|
| — | TNECFontEORFunction.cpp:490-492 | (def) `void draw_menu_text_scaled(f32 x, f32 y, f32 scale, const char *text, u32 color) { draw_menu_font_string(text, color, 0, x, y, scale); }` | **FIRST LANDING** — zero host hits; SAME twin as g3-spec Leg B G3j: one 3-line `f6_draw_menu_text_scaled_h` serves both groups (whichever seat visits first lands it; second rides free) | G5t |
| 1 | TObjTombstone.cpp:521 | `draw_menu_font_string(name, c1, 1, p.x + o.x, p.y + o.y, 0.5f);` (outline loop :519-:522, `tombstone_name_label_offset_table` :76-78; `c1 = (u32)(alpha * a) << 24` :509) | `f6_draw_string` :1086 **direct — flags=1** (only G5 rows using it; wrappers pass 0, era :491/:495/:507) | G5u: replay 8-way clockwise table order (C5.3) on G1g fixture labels + `strlen!=0` guard :515 |
| 2 | TObjTombstone.cpp:525 | `draw_menu_font_string(name, c2, 1, p.x, p.y, 0.5f);` (`c2 = ((u32)(alpha * b) << 24) \| 0xFFFFFF` :510) | same | G5v: core per label, `p.x` from era :516 = G1h :112-twin leg; screen.y+=25 :527 |
| 3 | TObjOnlineEndingMain.cpp:311 | `draw_menu_text_scaled(pos.x, pos.y, 0.1f, name, -1);` (`pos` = quad_vertices[i] with `pos.x -= width >> 1` :309-:310; y ∈ {63,343}+offset :300-:303; name `"ONLINE"` = G1k) | scaled twin (G5t) | G5w: **first sub-0.5 scale ride** — depth arg 0.1f pinned at `draw_textured_quad_at_depth_h` witness (era :483 passes scale); f8-1 §4's :490 pass-through concern closed |

**Leg C canary:** plant `flags=0` at the G5u pin (era :521 says 1) on a `"AB\nC"`-containing fixture label — era :452-:460: flags=1 advances x+=9 (single-line), flags=0 wraps y+=20 → stream MUST trip (same pin string the G1 trio canary :1612-:1615 already proved discloses :147-vs-:112).

## 5. Sequencing, build events, first-window relation

**Leg A (1) → Leg B (1) → Leg C (1) = 21 landable rows, 3 build events**, all font_test.cpp-only (rule :604-:606), each event = compile + run + canary-shown-tripping-then-green (G1 in-run precedent :1610-:1615). G5 has **zero blockers**: no carriers, no F7 supply, no `WindowDrawContext`/`text_draw_*` state (§2 finding: no G5 row consumes clip state), no arity risk (Tombstone's 6-arg direct call matches the landed :419 twin signature exactly).

**Post-first-window marking (vs docs/p3-first-window-1.md R-a..R-d):** all 21 rows are world/HUD-context rows — every one is **post-R-d for its visible-emission leg** (R-a..R-d scope = menu chrome + one pinned menu line via the HeadingEntry/`draw_window_text` G2 family; p3 §4-7 excludes world/scene method chains, §2 M5 live-tree drive is menu-side only). Visible-leg prerequisites named per family: TDLGraph HUD needs M4 emitter + runframe drive (no camera projection — args are screen-space constants :77); Tombstone needs `project_to_screen` (:492, camera pose upstream) + object lifecycle; Jung needs client roster + particle ctrl; OnlineEnding needs player entries + scene model. **None of the 21 gates or is gated by R-a..R-d**; the CPU replay gates above land at any F8 seat visit independent of the window lane. Ordering vs G3: Leg C's scaled twin is shared with G3j (dedupe note above); otherwise G5 is order-free relative to G1-G4 lanes.

## 6. Laws receipt

Era reads: `git show 6b38b53837:<path>` object-level only (4 consumer paths + TNECFontEORFunction + symbols.txt; ls-tree-verified at pin); submodule never written, detached clean pre/post (checkout state incl. mid-task flip disclosed §header; reads object-level). Host reads: `git show HEAD:<path>` / `git grep … HEAD -- host/` only; every §2 line re-opened same-turn at `6ba40f4`; `git diff 79c8f27 HEAD -- host/` empty proven same-turn; working dirt (`build/` untracked, FONT lane) excluded. 21/21 rows cited verbatim at pin; 3 corrections recorded (§1 C5.1-3) + 1 inherited. Zero builds, zero launches, `host/bringup/*` untouched, disc path never printed, never pushed, board untouched (card t_f8g5spec), own-path add only. Claims==stat: exactly this file.
