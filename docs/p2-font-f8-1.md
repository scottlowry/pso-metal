# P2-FONT-F8-1 — F8 consumer-surface map: fontq §1.4 census re-verified at era pin + pso-metal tip; per-consumer F8 wiring rows; screen groups cheapest-first (t_F8INTAKE)

INTAKE for the F8/F9 seat visits — a map, not an implementation. Zero builds (seat FONT-D; host/bringup/* untouched). Submodule READ-ONLY, verified same-turn: `external/pso-decomp` @ `6b38b538372ce6d9bba71d318709940398ae89d3` before and after — **identical to the pin fontq §1 was written against**, so "era pin vs pso-metal tip" is one and the same blob set for the era side; every era read was `git show 6b38b53837:<path>` (paths ls-tree-verified at the pin first, guessed-paths law — all 19 consumer files resolve uniquely: 14× `src/pso/ui/{window,frontend}/`, `src/pso/object/TObjTombstone.cpp`, `src/pso/object/warp/TObjAreaWarpEndingJung.cpp`, `src/pso/object/ending/TObjOnlineEndingMain.cpp`, `src/pso/render/TDLGraph.cpp`, `src/pso/ui/window/WindowTextEntry.cpp`). Host side = committed `HEAD` (tip `190533e`) only; the FONT-D working-tree dirt (`host/bringup/*` modified + untracked `f7_language.cpp`/`include/f7_seat.h`) was EXCLUDED from every sweep, never read as state.

## 1. Re-verify verdict — every census-cited line (24 citation sites / 30 line refs)

ALL hit EXACTLY at the pin; zero era drift. `grep`-verified line contents:

| census cite | pin hit (exact text at line) |
|---|---|
| TWindowKeyBoardBase.cpp:781 / :812 | `adv = bind_menu_font_glyph(map_char_to_font_code(ch), &q, -1);` / `adv = bind_menu_font_glyph(code, &q, -1);` |
| TWindowKeyBoardSoft.cpp:580 | `width = bind_menu_font_glyph(code, &q, color);` |
| TWindowLayoutNumber.cpp:96 | `r = bind_menu_font_glyph(...map_char_to_font_code)(d + 0x30), &pos, this->color);` |
| TWindowSubStatusDisp_8024FBA8.cpp:166 | `bind_menu_font_glyph(glyph, &q, col);` (inside `draw_window_text` body starting :86; siblings :33 = `draw_small_font_string_clipped` def, :86 = `draw_window_text` def — both hit as function-definition lines) |
| TAdDialingGC.cpp:152/:156/:258 | `draw_menu_font_string_white(...)` ×3 (connection-message screen) |
| TAdDialingMessageWindow.cpp:35 | `draw_menu_font_string_white(message, 23.0f, 356.0f);` |
| TAdEnterBaseGC.cpp:361 | `draw_menu_font_string_white(buf, password_field_text_pos[0], ...);` |
| TAdTimeSetGC.cpp:1059–1078 | :1059/:1078 `draw_menu_font_string_white(s|buf, -(0.5f*(f32)calc_text_width(...)...` — range endpoints hit; interior adds :1067/:1072 width, :1075 draw (all inside cited range) |
| TAdGuideButtonGC.cpp:26 | `draw_menu_font_string_white(text, 22.0f + quads[0].x0, 1.0f + quads[0].y0, 22.0f);` |
| TAdAgreementBaseGC.cpp:43 | `pos[i].x = 320.0f - (f32)(calc_text_width(get_localized_text_entry(0x1B, i)) >> 1);` |
| TAdEnterSerialAccessGC.cpp:118 | `f32 x = 320.0f - (f32)(calc_text_width(get_localized_text_entry(0x17, 4)) >> 1);` |
| TAdEp3Exist.cpp:43 | `calc_text_width(get_localized_text_entry(0x2C, 0xA))` centering |
| TAdSubPlyItemGC.cpp:38/:53 | `... - (f32)calc_text_width((char *)format_level_text(levels[i]));` ×2 |
| TAdTitleGC.cpp:108 | `pos[0] = (f32)((6.2e+02f) - (f32)calc_text_width((char *)text));` |
| TObjTombstone.cpp:521/:525 | `draw_menu_font_string(name, c1|c2, 1, p.x..., p.y..., 0.5f);` |
| TDLGraph.cpp:242–251 | :242/:251 `draw_menu_text(...)` endpoints hit (range covers 8 of the 9 draws) |
| TObjAreaWarpEndingJung.cpp:1099–1109 | :1099/:1109 `draw_menu_text(...)` endpoints hit |
| TObjOnlineEndingMain.cpp:311 | `draw_menu_text_scaled(pos.x, pos.y, 0.1f, name, -1);` |
| WindowTextEntry.cpp:172–200 | :172 `void WindowTextEntry::render(WindowDrawContext *context) {` def hit; :200 `fully_shown = draw_window_text(...)` hit |

**Host-side drift (noted, NOT silently corrected):** fontq §3 cites `ladder9_trial_prelude.h:74` (TAdScrollWinGC) and `:116` (TLanguage::set_language). At tip these sit at **:75–:77** — and the :75 row's CONTENT has itself changed: HG3-284 flipped TAdScrollWinGC from counted shell to **LIVE handle stamp** ("method twins (285-289) stay counted"). `TLanguage` is at **:118**. All other §3 rows verified exact at tip: `hg3_walk_seam.cpp:101–102`, `hg3_trial_seam.cpp:79`, `gen_ladder8_walk.py:250–251`, `link.mk:15`, `font_test.cpp` F1–F6 surface, `bringup.mk:535–541` (M9_SRC) / `:591` (FONT_SRC).

## 2. Census corrections found by re-verify (both NOT line-drift: coverage + supply-leg mislabel)

- **C2.1 Coverage.** §1.4 cited representatives; the FULL consumer call-site census at the pin is **67 rows across 19 files** (enumerated §4; counting convention: rows that TOUCH the chain API — `draw_menu_*` / `bind_menu_font_glyph` / `calc_*_width` / `get_font_char_advance` / `draw_window_text` / `draw_small_font_string_clipped` — pure `map_char_to_font_code` helper assignments EXCLUDED: TWindowKeyBoardBase.cpp:810, TWindowKeyBoardSoft.cpp:575, TWindowLayoutNumber.cpp:38, 8024FBA8.cpp:147). Addenda beyond cites: TWindowKeyBoardBase `:681/:732` (advance-width legs); TWindowLayoutNumber `:33/:38`; TAdEnterBaseGC `:156/:309/:360`; TAdAgreementBaseGC **:45** (`draw_menu_text_scaled` — census labeled the file "width-only"; at the pin it is width AND draw); TAdEnterSerialAccessGC `:446/:447/:477/:487`; TAdEp3Exist `:44`; TAdSubPlyItemGC `:79/:81/:84/:86`; TObjTombstone `:495/:516`; TDLGraph `:237` + `:243/:245/:246/:247/:249/:250/:252` (`:244/:248` are NOT draws); Jung `:1095` + interior (`:1107/:1108` not draws); OnlineEnding `:308`; WindowTextEntry `:112` (measure leg).
- **C2.2 Supply mislabel (material to F8 sequencing).** fontq §1.5 states the "`draw_window_text`/`draw_small_font_string_clipped` scroll chain" is the TLanguage alphabet like TFontSmallTask. At the pin: `draw_small_font_string_clipped` (:33) IS small-font (`get_small_font_glyph_id/:get_small_font_glyph_width` + `build_small_font_glyph_quad` at :61–:68 — F7 supply), but **`draw_window_text` (:86) is the MENU-FONT path** — its body runs `map_char_to_font_code` :147, `get_font_char_advance` :148, `bind_menu_font_glyph` :166, clip/transform via `text_draw_clip_context`, `draw_textured_quad_at_depth`. Likewise `WindowTextEntry::render` (:172–:200) is **dual-supply**: `flags&4` → :198 small-font (F7-gated), else → :200 `draw_window_text` (F6-served). The §1.5 "same for draw_window_text" claim needs correction in fontq when a doc-touch seat lands it; recorded here per law.
- **C2.3 Intake risk (era-internal).** `TAdGuideButtonGC.cpp:11` externs `draw_menu_font_string_white(const char*, f32, f32, f32)` (4 args) and :26 calls it with `22.0f` extra, while the def at TNECFontEORFunction.cpp:506 is 3-arg. Per-TU decomp extern quirk — F8 G3 must settle the 4th-arg semantics (likely a height/clip param the decomp dropped) before wiring that row; do not guess-map it to the pinned 3-arg twin.

## 3. F-leg supply state at tip (what serves what when F8 flips a consumer)

| chain leg | era home | host state @190533e |
|---|---|---|
| map/advance (F3) | TNECFontEORFunction :259/:236 | LANDED — `font_test.cpp:140`/`:130` verbatim statics |
| bind/extents/draw_string/wrappers (F6) | :401/:104/:419/:490/:494/:506 | LANDED — F6 walk + wrapper twins `font_test.cpp:1124` (`draw_menu_text_h`)/`:1127` (`..._white_h`), stream fnvs `:907–:911` pinned |
| **widths `calc_text_width` :147 / `TWindowSubStatusDisp::calc_text_width` :112 / `calc_fullwidth_text_width` :198** | same TU | **NOT on host — zero hits in `font_test.cpp`/`run.sh`.** F8 first-landing duty (group G1) |
| `draw_window_text`/`draw_small_font_string_clipped` + `text_draw_*` state (`text_draw_clip_context`/`_depth`/`_right_limit_x`/`text_clip_enabled_flag`, 8024FBA8.cpp:12–:20) + `WindowDrawContext` methods | 8024FBA8.cpp | NOT compiled; F6 body-served / F7 small-font-served; the clip state is F8 wiring |
| localized strings | TLobby_80132ED0.cpp:22–:24 | LANDED twin — `hg3_heap_supply.cpp:133` `p9_get_localized_text_entry` (already ridden by the :234–:236 append_line pointer-store law) |
| keyboards (d) pair `TLobby::update_keyboard_menu`/`free_keyboard_soft_resources` | TLobby_80132ED0.cpp:25–:28 | F7 IN FLIGHT — counted rows `hg3_walk_seam.cpp:101–:102`, `hg3_trial_seam.cpp:79`, `gen_ladder8_walk.py:250–:251` |
| TLanguage palette/atlas supply (F7) | TLanguage.cpp / TLanguageFontPalette.cpp | F7 in flight — `ladder9_trial_prelude.h:118` `TLanguage::set_language` still COUNTED; `link.mk:15` still projects `TLanguageFontPalette` OUT |

## 4. Per-consumer F8 wiring rows (screen-grouped, cheapest group first; each group ≈ 1 build event at its seat visit)

Columns: file:line @pin | era call | F-leg currently serving | host-side row that flips when F8 wires it. "NEW row" = no host presence exists today (verified: zero `git grep` hits at HEAD for those consumer names) — the flip is a gate leg added, not a stub edited.

### G1 — Width-only frontend+world rows (cheapest: pure function, zero screen state, zero quads)
| row | era call | serving leg | host flip |
|---|---|---|---|
| TAdAgreementBaseGC.cpp:43 | calc_text_width | widths NOT landed | NEW: land era :112/:147/:198 trio on the font_test surface (F8 pre-row, serves G2–G5 too) + width gate vs `p9_get_localized_text_entry(0x1B,i)` (hg3_heap_supply.cpp:133) |
| TAdEnterSerialAccessGC.cpp:118 | calc_text_width | none | NEW gate row, id (0x17,4) — already-hosted payload |
| TAdEp3Exist.cpp:43 | calc_text_width | none | NEW gate row, id (0x2C,0xA) |
| TAdSubPlyItemGC.cpp:38 / :53 | calc_text_width(format_level_text) | none | NEW gate row; `format_level_text` twin must land with it |
| TAdTitleGC.cpp:108 | calc_text_width | none | NEW gate row (title-screen string, no TTitleScene needed — width is pure) |
| TObjTombstone.cpp:495 / :516 | calc_text_width / TWindowSubStatusDisp::calc_text_width | none | NEW gate rows — BOTH symbol variants exercised (era :147 vs :112 differ in mb/sjis handling → the trio's delta IS the gate) |
| TDLGraph.cpp:237, TObjAreaWarpEndingJung.cpp:1095, TObjOnlineEndingMain.cpp:308, TAdEnterBaseGC.cpp:156/:360, TAdTimeSetGC.cpp:1067/:1072, WindowTextEntry.cpp:112 (advance-measure; map/adv landed) | widths | partial (adv F3) | NEW gate rows folded into the trio landing |
Smallest first slice: calc_text_width trio verbatim + pinned widths for the 3 localized ids above + `"*"` (EnterBase:360) — one font_test leg, no new carriers.

### G2 — Scroll-ride screen (carrier already LIVE — highest existing host investment)
| row | era call | serving leg | host flip |
|---|---|---|---|
| WindowTextEntry.cpp:200 | draw_window_text (menu-font body, §C2.2) | F6 | hg3_heap_supply.cpp WindowTextEntry carrier (`:184–:185`, members incl. `text` per `:234–:236` store law) gains the render leg + `text_draw_*` state block; gate in hg3_trial_test.cpp (extend the 284/§9 census gates at `:237/:240`) |
| WindowTextEntry.cpp:198 | draw_small_font_string_clipped | **F7** | DEFER to the F7/F9 seat — small-font supply absent; only the `flags&4`-false branch is F8 |
| TAdAgreementBaseGC.cpp:45 | draw_menu_text_scaled | F6 | prelude `TAdAgreementBaseGC` ctor shell `ladder9_trial_prelude.h:79–:80` + seam `hg3_trial_seam.cpp:141` (x:agree-base-ctor) flip when the base state machine (pos[] init) lands |
| scroll surface | — | — | prelude `:75–:77` TAdScrollWinGC already LIVE (284); method twins (285–289) absorb the render |
Smallest slice: ride `WindowTextEntry::render` non-small branch over the already-minted 30-entry scroll window (append_line pointer-store payload, group/id (0x1A,0xA+i)) — quad-stream equality vs the F6 pinned wrapper streams, clip-off first, clip-on second leg.

### G3 — Frontend wrapper-draw rows (F6 wrapper stream-equality already pins the semantics)
| row | era call | serving leg | host flip |
|---|---|---|---|
| TAdTimeSetGC.cpp:1059/:1075/:1078 (+range :1067/:1072) | _white + widths | F6(+G1) | CHEAPEST in group: era TU already compiled verbatim (`bringup.mk:538` M9_SRC) — new `slice_fn("times", ...)` in gen_ladder9_trial.py (grammar at `:279–:290`) instead of a twin |
| TAdDialingGC.cpp:152/:156/:258 | _white ×3 | F6 | NEW rows; fixed strings via `get_connection_message_text` twin |
| TAdDialingMessageWindow.cpp:35 | _white | F6 | NEW row |
| TAdEnterBaseGC.cpp:309/:361 | _scaled/:_white | F6 | NEW rows (password screen: `password_field_text_pos`/`status_line_position` statics land with them) |
| TAdGuideButtonGC.cpp:26 | _white 4-arg | F6+risk | NEW row — BLOCKED on §C2.3 arity settle |
| TAdAgreementBaseGC.cpp:45 (draw), TAdEnterSerialAccessGC.cpp:446/:447/:477/:487, TAdEp3Exist.cpp:44, TAdSubPlyItemGC.cpp:79/:81/:84/:86 | _scaled | F6 | NEW rows; subply pair rides G1's level_pos widths |
Smallest slice: TAdDialingGC 3-row connect screen (3 constants, one window) OR the timeset slice leg (TU already in the compile) — pick per seat; both ≈ 1 build event.

### G4 — Keyboards (direct bind loops; gated on F7 (d) pair + TLanguage supply)
| row | era call | serving leg | host flip |
|---|---|---|---|
| TWindowKeyBoardBase.cpp:781/:812 (+:681/:732 adv) | bind_menu_font_glyph per key | F6 (bind served; wiring absent) | NEW keyboard-window carrier + row flips counted→live; sequence AFTER F7 lands `hg3_walk_seam.cpp:101–:102`, `hg3_trial_seam.cpp:79`, `gen_ladder8_walk.py:250–:251` (d→real update/release pair) |
| TWindowKeyBoardSoft.cpp:580 (+ :575 map) | bind | F6 | same carrier family |
| TWindowLayoutNumber.cpp:96 (+:33/:38) | bind + adv | F6 | NEW digit-layout row |
Smallest slice: ONE key-row of the soft keyboard through the landed F6 bind with color −1 (Base twin rows), after the (d) pair is real — no full keyboard state machine needed for the wiring proof.

### G5 — World/in-world draw passes (need object-frame bracket + depth/clip context; no host presence)
| row | era call | serving leg | host flip |
|---|---|---|---|
| TObjTombstone.cpp:521/:525 (+:495/:516) | draw_menu_font_string 6-arg direct, scale 0.5 | F6 | NEW: world-pos gate row (p+o offsets) — bypasses wrappers, exercises :419 with explicit color/scale |
| TDLGraph.cpp:242–:252 (9 draws + :237) | draw_menu_text ×9 (8-way shadow stack + white core :252) | F6 | NEW: representative shadow-stack ride — all 9 same string, so stream = 9× the pinned wrapper stream |
| TObjAreaWarpEndingJung.cpp:1099–:1109 (9 draws + :1095) | draw_menu_text ×9 | F6 | NEW: same grammar, ending-screen colors |
| TObjOnlineEndingMain.cpp:311 (+:308) | draw_menu_text_scaled @0.1 | F6 | NEW: first sub-0.5 scale ride (scale ≠ 0.5 wrapper default — exercises :490 pass-through) |
Smallest slice: TDLGraph shadow stack on a pinned string — pure `reset_gauge`/`end_render_forward` bracket + 9 wrapper calls, no object lifecycle.

Group cost order: **G1 → G2 → G3 → G4 → G5** (G4 hard-blocked behind F7 in flight; G1/G2 unblocked today; G3 unblocked except the GuideButton arity row).

## 5. Laws receipt

Era reads: `git show`/grep on working blob at `6b38b53837` (clean detached pre and post — submodule never written). Host reads: `git grep`/`git show HEAD` only; FONT-D working dirt excluded from every sweep and never cited. All 19 paths ls-tree-verified at the pin before citing; all host rows line-numbered from committed HEAD @190533e. Consumer totals: 67 call-site rows mapped (G1 16, G2 4 incl. the 8024FBA8 :166 chain-surface row, G3 19, G4 7, G5 21), 24/24 census cites hit, 3 corrections recorded (§2). ZERO builds, ZERO launches; `host/bringup/*` not touched; board untouched; never pushed; own-path add only. Claims==stat: this file alone.
