# P2-F8-G4-SPEC-1 — per-row landing specs, F8 screen group G4 (keyboard draws, 9 chain-API rows) — card t_f8g4spec

ZERO-BUILD intake sheet. No `make`, no test binary, no `host/**` write, no waiver touch. Submodule READ-ONLY, verified same-turn: `external/pso-decomp` @ `6b38b538372ce6d9bba71d318709940398ae89d3`, `git status --porcelain` empty (intake + final); every era read `git -C external/pso-decomp show 6b38b53837:<path>`; every host read `git show HEAD:<path>` — HEAD = `f348a04753e6c2cff502cdeba6430fac36b82832` (`git diff --name-only 79c8f27 HEAD` = **five docs files only**, so font_test.cpp/bringup.mk anchors re-verified at 79c8f27 hold verbatim at HEAD; all §2 lines re-opened same-turn anyway). `build/` untracked dirs excluded; disc path never printed; never pushed; board untouched; own-path add only.

Sources: docs/p2-f8-g34-settle-1.md §2+§2a (G4 census CORRECTED to 9 rows + per-row settle table), docs/p2-f8-g3-spec-1.md (format + method precedent), docs/p2-font-f7-1.md §2 (TLUT banks — bank 2 = `f128_keyeng.gvp`, TLanguage.cpp:105, the keyboard-glyph bank), AGENTS.md.

## 1. Census note (recorded per law)

G4 = **9 chain-API rows, not 7** (settle §2 correction, re-verified verbatim at pin this turn): `f8-1` missed `TWindowKeyBoardBase.cpp:814` (unscaled-branch adv leg in `layout_wrapped_glyphs`), and the `TWindowLayoutNumber.cpp` ":38" addendum was off-by-one — `:38` is the pure `map_char_to_font_code` line (excluded by §2 convention), the adv leg is **`:39`**. The 9: KBBase `:681` `:732` `:781` `:812` `:814` + KeyBoardSoft `:580` + LayoutNumber `:33` `:39` `:96`. Row 6 (KeyBoardSoft `:580`) is **BLOB-GATED** (§4 gated section) — 8 landable rows here.

## 2. Re-anchored host cites at HEAD `f348a04` (every row verified same-turn via `git show HEAD:<path>`)

| cite | line at HEAD | content |
|---|---|---|
| F3 adv twin | font_test.cpp **:133** | `static u32 get_font_char_advance(u16 c) {` (era def TNECFontEORFunction.cpp:236) |
| F3 map twin | **:143** | `static u16 map_char_to_font_code(u16 c) {` (era def :259) |
| F6 bind twin | **:1078** | `static u8 f6_bind_glyph(u16 glyph, HostQuad *pos, s32 color) {` (era :401-:410; epoch+journal grammar comment :888) |
| F6 extents twin | **:1066** | `static void f6_extents(u8 advance, HostQuad *q, int v_canary)` (era def signature at pin = **TNECFontEORFunction.cpp:104**; host comment :1014/:1065 records ":99-103" — doc-comment offset, disclosed) |
| F6 quad-depth stub | **:1072** | `draw_textured_quad_at_depth_h(const HostQuad *q, f32 depth)` (recorder stub) |
| F6 gauge twin | **:1041** | `f6_reset_gauge` (era :417) |
| F6 core draw walk | **:1086** | `f6_draw_string(...)`; wrapper twins **:1128** `draw_menu_text_h` / **:1131** `draw_menu_font_string_white_h` (G3 duty; **no G4 row consumes the wrappers** — keyboard rows call bind/advance directly) |
| G1 trio | **:1438/:1464/:1490** | `_substatus`/`calc_text_width`/`fullwidth` (G3 duty; no G4 row measures whole strings — digit rows use per-char twins) |
| F8.G1 section | **:1429** header; gates end **:1609** (`G1p`); canaries :1610-:1622; fn close **:1623**; `// ---- main ---` **:1624** | F8.G4 section appends at the :1623/:1624 seam |
| FONT_SRC / build | bringup.mk **:598** `FONT_SRC := …/TNECFontEORFunction.cpp`; font_test.o rule **:604-:606**, link **:611-:612** | font_test-only edit = **zero link-set change** |
| carrier absence | `git grep` HEAD -- host/ for `TWindowKeyBoardBase\|TWindowKeyBoardSoft\|TWindowLayoutNumber\|keyboard_key_colors\|WindowDrawContext\|transform_quad\|draw_polygon_2d\|small_font` | KeyBoardSoft hits = **supply globals only** (f7_language.cpp:361/:532/:547, font_test.cpp:1358/:1415, f7_seat.h:49); ALL of WindowDrawContext/transform_quad/draw_polygon_2d/small_font/calc_key_index/hit_test_relative/keyboard_key_colors = **zero host hits** — confirms settle gap 2: every G4 flip is a NEW row, no stub edits |

**First-landing duty (G4):** zero *symbol* twins missing — unlike G3, all 8 landable rows ride landed F3/F6 twins. First-landings are **carriers + 3 pass-through stubs**, all as static era-shaped locals in the same TU (settle §2a "mirroring the F6 walk pattern"): `WindowDrawContext` local fixture (era header: sizeof **0x4C**, `inner_h@0x1C`, `color@0x34`, `depth@0x38`, `clip_y1@0x48` asserts — WindowDrawContext.h:56-:60; fields x/y/inner_x/inner_y/inner_w/open_tick :31-:42), `TexturedQuad` = host `HostQuad` already exists; `transform_quad` (era WindowDrawContext.cpp:44) and `clip_and_transform_quad` (:136 = clip_textured_quad :103 then transform :140) as **clip-off pass-through twins** (f8-1 §3 row 4 uncompiled — clip-off first per G2 spec); `draw_polygon_2d` recorder stub (era def `TLobby_801E2F94.cpp:246`) for rows 1/2 corner-stream; keyboard measure fixture (`candidate_buffer` 3-byte record grammar: `n=p[1]; p+=3`, era :671-:674) and `TWindowLayoutNumber` local (era sizeof **0x24** assert, header :23; fields `depth/color/value` header :11-:13 + rect x/y from `TWindowLayoutRect`).

## 3. Method (per G3 precedent)

All 9 rows land as an **F8.G4 section in `font_test.cpp`** (rule :604, zero link-set change): replay each era call through the landed F3/F6 twins with era-exact args, static era-shaped carriers and locally-pinned payloads, asserting stream-fnv + cursor/x/y evolution against era-derived pins. No seam/prelude/gen touches, no `hg3_trial_test` rows (carrier flips only — none needed: replay gates bypass enclosing screen functions and window lifecycle brackets, G3 §5 precedent; `reset_gauge(0)` :75 / `end_render_forward` :120 / `begin_render` brackets NOT consumed). TLUT bank 2 (`f128_keyeng.gvp`, F7 §2 row 5) is the glyph source in the real game but **no G4 glyph line touches banks** — bind/advance twins read the landed F3 statics; the (d) pair gates window lifecycle, not per-key binding (settle §2a).

## 4. Per-row landing specs (cheapest-first legs; verbatim era cites @`6b38b53837`)

### Leg A — LayoutNumber digit triple (rows 1–3; 1 build event; **recommended G4 slice zero**: pure numeric, zero blob, zero window state beyond pos/color — settle §2a)

| # | row @pin | era call-site (verbatim) | serving twins | host flip (font_test F8.G4a–c) |
|---|---|---|---|---|
| 1 | TWindowLayoutNumber.cpp:33 (`calc_size` :18, `n<=0` branch) | `this->width = (u8)get_font_char_advance(map_char_to_font_code(0x30));` | F3 :133/:143 | G4a: pinned value set {0,-1}; width pin = (u8) of twin return for '0'; flags&4 mode-0-free branch :21-:29 (no glyph calls, `width=10.0f`/digit) rides same fixture free |
| 2 | TWindowLayoutNumber.cpp:39 (`while (n > 0)` loop :37-:41) | `u16 glyph = ((u16 (*)(s32))map_char_to_font_code)((u16)(n % 10) + 0x30);` / `this->width += (u8)get_font_char_advance(glyph);` | F3 :133/:143 | G4b: Σ per-digit over pinned values {123, 10000, 9}; era dialect note: cast-to-fn-ptr call shape, same symbol as twin |
| 3 | TWindowLayoutNumber.cpp:96 (`render` :45 mode-0 case, `do/while (n/=10)` :84-:116) | `r = bind_menu_font_glyph(((u8 (*)(u16)) map_char_to_font_code)(d + 0x30), &pos, this->color);` then `pos.y0=y; x-=r; pos.x0=x; set_glyph_quad_extents(r,&pos);` (:97-:100), `clip_and_transform_quad` :111, `draw_textured_quad_at_depth(&pos.x0, scale)` :113 | F3 :143 + F6 :1078/:1066 + clip-off pass-through (first-landing §2) | G4c: digit leg only — stream-fnv of (r, x) per digit, right-to-left (`x = inner_x + w` :69 decrement `x -= r` :98), pinned `this->color` fixture; scale `-1/(0.299*this->depth + context->depth)` :71 rides pin; **mode-1 branch :103-:109 (small_font trio, zero host hits) NOT in census — mode-0 case only** |

**Leg A canary (gate-can-fail, swap-style per G1 precedent):** plant `f6_bind_glyph` into the G4b measure-only pin (era :39 calls advance, which writes no quad and stamps no journal; bind walks era :401-:410 epoch+journal per comment :888) — journal/quad stream appears where pin expects none → **MUST trip regardless of digit-width collisions** (teeth = side-effect delta, not width delta; menu digits could be monospaced, trio-swap-style width canary would risk inert).

### Leg B — `layout_wrapped_glyphs` branch pair (rows 4–5; 1 build event; ONE function leg, no layout blob — settle row 4/5)

| # | row @pin | era call-site (verbatim) | serving twins | host flip (F8.G4d) |
|---|---|---|---|---|
| 4 | TWindowKeyBoardBase.cpp:812 (`layout_wrapped_glyphs` :800, `scaled != 0`) | `adv = bind_menu_font_glyph(code, &q, -1);` (`code = map_char_to_font_code(ch)` :810) | F6 :1078 + F3 :143 | G4d: replay BOTH branches through one carrier (`box`/`cursor` local fixtures): wrap rule `cursor->x + adv > inner_x + inner_w → x=inner_x, y+=20.0f` :816-:818; space skip :820-:821; depth `-1/(0.0897+box->depth)` :807 → draw stub :1072 pass; quad leg :823-:828 (extents+transform+draw) scaled-only |
| 5 | TWindowKeyBoardBase.cpp:814 (same fn, `else`) | `adv = get_font_char_advance(code);` | F3 :133 | (with #4 — same stream minus quad stamps; pin the two branch streams separately: same input, scaled=1 vs scaled=0) |

**Leg B canary:** branch-grammar swap — plant `bind_menu_font_glyph` (:812 grammar) into the `scaled==0` :814 pin → quad/journal stream appears in the measure-only pin, **MUST trip** (same side-effect teeth as Leg A; also pins that scaled=0 draws NOTHING per era :823 guard).

### Leg C — keyboard measure/draw carriers (rows 1–3 of settle table = KBBase `:681`/`:732`/`:781`; 1 build event; needs first-landing stubs `draw_polygon_2d` + `transform_quad` + candidate-buffer fixture)

| # | row @pin | era call-site (verbatim) | serving twins | host flip (F8.G4e–g) |
|---|---|---|---|---|
| 6 | TWindowKeyBoardBase.cpp:681 (`draw_text_glyphs` :650) | `adv = get_font_char_advance(map_char_to_font_code(ch));` — SJIS lead-byte combine :676-:680 (`(ch&0xE0)==0x80\|\|0xE0 → ch<<8 \| *p++`), 3-byte record walk, color `keyboard_key_colors[ci]` (era static :37 `{0x00000000,0xC03040C0,0x1030A0C0}` lands local), depth `0.0598f+context->depth` :665, corner stream `pos[4]` from q :697-:705 → `draw_polygon_2d` stub | F3 :133/:143 + new stubs | G4e: pinned candidate payload (incl. one SJIS pair); assert cursor-x/wrap-y + corner fnv |
| 7 | TWindowKeyBoardBase.cpp:732 (`draw_composition_background` :712) | `adv = get_font_char_advance(map_char_to_font_code(ch));` — plain `u16*` text read (NO SJIS combine, `ch = *text++` :731), fixed `keyboard_key_colors[2]` :726, depth `0.0598f+box->depth` :721 | F3 | G4f: same carrier, second row — the SJIS-grammar delta vs #6 IS the discriminator |
| 8 | TWindowKeyBoardBase.cpp:781 (`draw_wrapped_text` :758) | `adv = bind_menu_font_glyph(map_char_to_font_code(ch), &q, -1);` — same SJIS walk, scale `-1/(0.0897+context->depth)` :770, draw leg :789-:794 (extents/transform/draw stub) | F6 :1078 + F3 | G4g: quad-stream leg — replay pinned key string, stream-fnv vs per-key sequence; clip-off, `transform_quad` pass-through (era WindowDrawContext.cpp:44 def cited) |

**Leg C canary:** plant row-7's single-byte read (`*text++`, :731) into the :681 SJIS pin — 2 bytes collapse to 1 glyph, glyph count and cursor-x sum change on the pinned payload → **MUST trip by count delta, not width delta** (G1 mask-swap family, font_test.cpp:1617-:1621 in-run precedent).

### Gated (NOT in the 8; rides the blob decision)

| row | status |
|---|---|
| 9 = TWindowKeyBoardSoft.cpp:580 (`draw_key_labels` :536): `width = bind_menu_font_glyph(code, &q, color);` — 7×16 grid loop, layout read `layout = (SoftKeyboardLayout *)TWindowKeyBoardSoft__language_text_resources` :553, code map :575, cursor color `key == cursor ? 0xFF000000 : 0xFF999999` :577, x-centering `0.5f*(18-width)` :581, `hit_test_relative` gate :583, brackets :557/:590 | **BLOB-GATED — open decision in one line: pin the O3-fabricated text-pair blob as layout source vs mint a generator-reproducible `SoftKeyboardLayout` fixture (AGENTS §2 fake-disc law) — pending, first-window/aurora-fit lanes running.** Gate shape pre-drafted: fixed synthetic layout + hit-true pin, F6 :1078 leg, +1 build event when decided; NOT counted below |

## 5. Sequencing + build-event estimate

Order: **Leg A (1) → Leg B (1) → Leg C (1)** = 8 landable rows in **3 build events**, all font_test.cpp-only (rule :604-:606, zero link-set change), each event = compile + run + canary-shown-tripping-then-green (G1 in-run precedent, font_test.cpp:1610-:1622 shipped). Digit triple first per corrected census (avoids the blob AND the wrapped-text carriers entirely). Row 6 = +1 event gated on the blob decision → G4 total = 3 events now / 4 with row 6. No G4 row waits on G2/G3, F7 lifecycle, or TLUT banks.

## 6. Laws receipt

Era reads: `git show` at `6b38b53837` only, submodule clean detached pre/post, never written; all 3 consumer paths ls-tree-verified at pin (note: `TWindowLayoutNumber.cpp` lives at `src/pso/ui/window/`, not `unk/` — header is at `include/pso/unk/`). Host reads: `git show HEAD:<path>` / `git grep … HEAD -- host/` only; every §2 line re-opened same-turn at `f348a04`; working tree never read as authority. Zero builds, zero launches, `host/bringup/*` untouched, `build/` untracked dirt excluded. Claims==stat: exactly this file.
