# P2-F8-G34-SETTLE-1 — C2.3 GuideButton arity SETTLED + F7-(d) keyboard pair SETTLED; G4 per-row landing specs (card t_g34settle)

Zero-build evidence lane per docs/p2-font-f8-1.md §2 C2.3 and §4-G4. Submodule READ-ONLY, verified same-turn: `external/pso-decomp` detached clean @`6b38b53837` before and after (every era read `git -C external/pso-decomp show 6b38b53837:<path>`; every host read `git show HEAD:<path>` — HEAD = `014be17`, chain tip `d45497e` run.sh rc=0 GREEN 575 PASS per PM-METERS receipt). `build/` untracked dirs excluded from every sweep. ZERO builds, ZERO launches, `host/bringup/*` untouched, board untouched, never pushed.

## 1. Q1 (C2.3) — SETTLED: the 3-arg def is the real callee; wiring exposes `extern "C" void(const char*, f32, f32)`

**Symbols row @pin** — `config/GPOE8P/psov3/symbols.txt:8683`:
`draw_menu_font_string_white = .text:0x80145778; // type:function size:0x2C`
Tree-wide grep of both symbol files at pin: **exactly one** `draw_menu_font_string_white` row, no overload, no 4-arg variant, no second address. (`config/GPOE8P/symbols.txt` = 1713 lines, boot-region only — zero menu-font rows; psov3 is the census file.) Adjacent rows pinning the chain: `:8680 draw_menu_font_string = .text:0x8014556C; size:0x1C0` (the 6-arg callee of the wrapper), `:22877 draw_label__16TAdGuideButtonGCFiPCc = .text:0x8032D514; size:0x3C` (the caller home).

**Canonical header decl** — `include/pso/ui/window/TWindowSubStatusDisp_80144B14.h:11`, inside the `extern "C" {` block at `:9–:14`:
`void draw_menu_font_string_white(const char *text, f32 x, f32 y);` — 3 args, void return. This is the era-project's declared truth for the symbol; the def `src/pso/ui/font/TNECFontEORFunction.cpp:506–:508` matches it verbatim (`draw_menu_font_string(text, -1, (u32)(0), x, y, 0.5f);`).

**The 4-arg extern is a per-TU decomp artifact.** `src/pso/ui/frontend/TAdGuideButtonGC.cpp:11` externs `s32 draw_menu_font_string_white(const char *, f32, f32, f32)` — wrong return type AND ghost arg. The era file itself says so at `:10`: *"The label call passes the label size as a fourth float, which the white-text helper ignores."* Corroboration: (a) every other call site at pin passes exactly 3 args (`TAdDialingGC.cpp:152/:156/:258`, `TAdDialingMessageWindow.cpp:35`, `TAdEnterBaseGC.cpp:361`, `TAdTimeSetGC.cpp:1059/:1075/:1078` — grep-verified full list); (b) size math — 0x2C = 11 SH4 instructions is exactly an arg-setup thunk to 0x8014556C (stage color=-1, flags=0, scale=0.5f, move x/y, tail-branch, rts) with no instruction budget to consume a fourth float. (b) is corroborating, not disassembly-proof — the single-symbol + header + def triple settles it alone.

**Settle row for the wiring:** G3's `TAdGuideButtonGC.cpp:26` row is UNBLOCKED. Host must expose the landed 3-arg twin (`font_test.cpp:1127` `draw_menu_font_string_white_h(const char*, f32, f32)` @HEAD, verbatim era-shape via `f6_draw_string(text, -1, 0, x, y, 0.5f, …)`) and wire the GuideButton call with `(text, 22.0f+quads[0].x0, 1.0f+quads[0].y0)` — **drop the 4th float `22.0f` at the call site**, comment citing era `:10`. No new symbol lands; no 4-arg signature enters the map; the `s32` return is discarded (era call discards too — statement position, value unread).

## 2. Q2 — SETTLED: the (d) pair is REAL and live at HEAD; G4's hard-block is LIFTED; remaining gaps are supply-scope + carrier, per-row specs below

**(d) pair era bodies** (`src/pso/unk/TLobby_80132ED0.cpp`; map §3's ":25–:28" is compressed — free half `:25–:28`, update half `:30–:34`):
- `free_keyboard_soft_resources` = `TLanguage::free_alphabet_textures()` + `TLanguage::free_text_resources()`
- `update_keyboard_menu` = `TLobby::update_menu_cursor()` + `TLanguage::load_text_resources(current_language)` + `TLanguage::load_fonts(current_language)`

**What the pair consumes** (`src/pso/system/TLanguage.cpp` @pin): `load_fonts` (:64–:119) mints the six TLUT banks — 0x48 f256_alphabet, 0x49 symbolsetumei, **bank 2 = f128_keyeng.gvp (the keyboard-glyph bank)**, 3 wordmojitex, 0x4B/0x4C menutext01 — plus `LoadPvmFileTls(TextureXxx_gvm)` atlas, `TWindowSubStatusDisp::begin_render`, 5× `set_context_texture_palette_bank`. `load_text_resources` (:121–:141) sets `TWindowKeyBoardSoft__language_text_resources = text_resource[0]` (:139) — the **SoftKeyboardLayout blob** the soft-keyboard TUs read at `TWindowKeyBoardSoft.cpp:151/:234/:553/:673/:779` — and `text_language_group_table` (:140, backing `get_localized_text_entry` :22–:24). Free halves release (:47–:55, :57–:62).

**F7 supply state at HEAD — landed, gate-proven:** pair bodies era-verbatim in `host/bringup/f7_language.cpp:564–:567` (`f7_lobby_free_keyboard_soft_resources`) / `:568–:572` (`f7_lobby_update_keyboard_menu`), all five callees present (`:372/:530/:536/:386/:552`); seam flips real: `hg3_walk_seam.cpp:122–:123` (release half REAL, load half never dispatches in walk — LOAD_HALVES law), `hg3_trial_seam.cpp:113–:114` (BOTH halves REAL at trial seat), `gen_ladder8_walk.py:250–:251` markers. Tip chain GREEN: `d45497e` run.sh rc=0, hg3_trial 60/60 with F7a-f legs live (PM-METERS `014be17` re-measure: 575 PASS). **G4's stated blocker ("sequence AFTER F7 lands … d→real update/release pair") is discharged.**

**Two disclosed gaps that remain (neither is the pair itself):**
1. **Blob authenticity:** `f7_tl_load_text_resources` (`f7_language.cpp:536–:548`) supplies `f7_TWindowKeyBoardSoft__language_text_resources` from the **O3 fabricated text-pair** (D-F7-3 disclosure; asserted `==1` at `font_test.cpp:1355`, zeroed by free at `:1412`), and non-English branches are loud-only (D-F7-4, `:396/:399/:539`). G4's soft-keyboard rows ride a synthetic layout blob — key-table content pins are an F8 duty (generator-repro fixture per AGENTS.md §2 fake-disc law, or pin the fabricated table).
2. **Carrier absence:** `git grep -l TWindowKeyBoardBase|TWindowKeyBoardSoft|TWindowLayoutNumber HEAD -- host/` hits only `f7_language.cpp`/`font_test.cpp`/`f7_seat.h`, and those reference the SUPPLY globals, not window carriers — **no keyboard-window carrier exists on host**; `WindowDrawContext` + `text_draw_*` state still uncompiled (f8-1 §3 row 4). G4 flips are NEW rows, not stub edits.

**Census correction (recorded per law):** G4 chain-API rows at pin = **9, not 7** (f8-1 §4/§5). Missed: `TWindowKeyBoardBase.cpp:814` (unscaled-branch adv leg); and `TWindowLayoutNumber.cpp` ":38" addendum is off-by-one — `:38` is the pure `map_char_to_font_code` helper line (excluded by §2 convention), the adv leg is `:39`.

### 2a. G4 per-row landing specs (era cite + host flip candidate; all supply = landed F3 map/adv + F6 bind/extents — zero TLanguage-bank consumption in the glyph lines themselves; the pair gates window lifecycle, not per-key binding)

| # | row @pin | era call (context) | serving leg | host flip candidate |
|---|---|---|---|---|
| 1 | TWindowKeyBoardBase.cpp:681 | adv = get_font_char_advance(map(ch)) — wrapped-string measure loop, SJIS lead-byte combine | F3 (font_test.cpp:130/:140 twins) | NEW keyboard-measure carrier (era shapes: cursor NJS_POINT2, WindowDrawContext inner_x/inner_w/depth) + adv gate leg in font_test F8 section |
| 2 | TWindowKeyBoardBase.cpp:732 | adv — same grammar, box-cursor variant | F3 | same carrier, second row |
| 3 | TWindowKeyBoardBase.cpp:781 | adv = bind_menu_font_glyph(map(ch), &q, -1) — draw leg: depth = -1/(0.0897+ctx->depth), set_glyph_quad_extents, ctx->transform_quad, draw_textured_quad_at_depth | F6 (bind :401 landed) | NEW quad-stream leg: replay pinned key string through landed F6 bind on the keyboard carrier; stream-fnv vs pinned per-key sequence; needs `transform_quad` twin (text_draw clip state = f8-1 §3 row 4, clip-off first) |
| 4 | TWindowKeyBoardBase.cpp:812 | bind_menu_font_glyph(code, &q, -1) — layout_wrapped_glyphs scaled≠0 branch | F6 | rows 4+5 land together as ONE function leg (`layout_wrapped_glyphs` carrier); no layout blob needed |
| 5 | TWindowKeyBoardBase.cpp:814 | get_font_char_advance(code) — same fn, scaled==0 branch | F3 | (with #4) |
| 6 | TWindowKeyBoardSoft.cpp:580 | width = bind_menu_font_glyph(code, &q, color) — key-grid draw loop (`:553` reads SoftKeyboardLayout; code map :575; cursor color 0xFF000000 else 0xFF999999; hit_test_relative gate; begin_render/end_render_forward + render_forward bracket) | F6 | NEW soft-keyboard-grid leg — **gated on gap-1 blob decision**; smallest-slice variant: fixed synthetic layout, color −1 path per f8-1 §4 |
| 7 | TWindowLayoutNumber.cpp:33 | adv(map(0x30)) — n≤0 single-digit width | F3 | digit-layout triple #7/#8/#9 = **recommended G4 slice zero**: pure numeric, zero blob dependency, zero window state beyond pos/color |
| 8 | TWindowLayoutNumber.cpp:39 | adv(glyph) in n%10 digit loop | F3 | with #7 |
| 9 | TWindowLayoutNumber.cpp:96 | bind(map(d+0x30), &pos, this->color) — render mode-0 leg + set_glyph_quad_extents | F6 | with #7/#8; one gate: digit stream for pinned `this->color` |

Host flip mechanics (candidate, for the build seat): all nine as an F8 section in `font_test.cpp` (FONT_SRC already carries it — `bringup.mk:591`; zero link-set change) with the gate legs appended to `hg3_trial_test.cpp` under the HG3.F8 tag; keyboard/number carriers as static era-shaped structs in the same TU, mirroring the F6 walk pattern. f8-1 §4's "cheapest slice: ONE key-row of the soft keyboard … after the (d) pair is real" stands, but the LayoutNumber triple (#7–:9) is now cheaper still — it doesn't touch the fabricated blob at all.

**Sequencing verdict:** G3 unblocked except nothing (arity row now cleared); G4 **no longer HARD-BLOCKED** — rows 1–5, 7–9 landable today on landed F3/F6 supply; row 6 additionally needs the blob-authenticity decision (pin-fabricated vs mint fixture). f8-1 §3/§4 rows "(d) kbd pair F7 in flight" and "G4 HARD-BLOCKED behind F7 (d) pair" → supersede to LANDED/partially-open on the next doc-touch seat.

## 3. Laws receipt

Era reads: `git show`/`grep` at `6b38b53837` (working blob; submodule never written, clean detached pre and post — re-checked at close). Host reads: `git show HEAD:<path>` / `git grep HEAD` only. Zero builds, zero launches; no `host/bringup/*` edit; no disc/ISO path read or printed; `build/` untracked dirt excluded. Own-path add only; never amended; never pushed; board untouched (card t_g34settle). Claims==stat: exactly this file.
