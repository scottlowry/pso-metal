# P2-F8-G2-SPEC-1 — per-row landing specs, F8 screen group G2 (scroll-ride, 4 rows)

Card `t_f8g2spec`, 2026-11-28. ZERO-BUILD intake sheet: no `make`, no test binary,
no `host/**` writes, no waiver pin, submodule READ-ONLY (`git show` at pin, no
checkout), board untouched, never pushed, own-path add only.

Intake (same-turn): pso-metal HEAD `da6433223f4aef1f5eb0d916ee76d8bd92ab4a6e` —
HEAD advanced during this task (`fb5522a` → `da64332`); re-checked same-turn:
`git diff --name-only d45497e HEAD -- host/` = **empty**, so every host line below
(rungprep-2-anchored at `d45497e`) is simultaneously exact at HEAD `da64332`.
Submodule `external/pso-decomp` @ `6b38b538372ce6d9bba71d318709940398ae89d3`,
`git status --porcelain` empty (intake AND final, detached clean). All host lines
re-opened via `git show HEAD:<path>` same-turn; all era lines via
`git show 6b38b53837:<path>` (paths ls-tree-verified at pin: `src/pso/ui/window/WindowTextEntry.cpp`,
`src/pso/ui/frontend/TAdAgreementBaseGC.cpp`, `src/pso/ui/window/TWindowSubStatusDisp_8024FBA8.cpp`,
`src/pso/ui/frontend/TAdScrollWinGC.cpp` — all resolve uniquely).

Row roster = `docs/p2-font-f8-1.md` §4 G2 × §5 law ("G2 4 incl. the 8024FBA8 :166
chain-surface row"): rows = WindowTextEntry.cpp:200, WindowTextEntry.cpp:198,
TAdAgreementBaseGC.cpp:45, TWindowSubStatusDisp_8024FBA8.cpp:166.

## 0. f8-1 host cites re-anchored at HEAD (rungprep-2 numbers, verified same-turn)

| f8-1 write (tip `9599b35`) | at HEAD `da64332` | proof |
|---|---|---|
| test census gates `:237/:240` | **`:245` / `:248`** | seam/test uniform shift +8 (rungprep-2 §1); `:245` = "HG3.284d/§9 census exact", `:248` = "HG3.284e ctor store law" — verbatim hits |
| seam `:141` (x:agree-base-ctor, 287's flip row) | **`:176`** | `TAdAgreementBaseGC::TAdAgreementBaseGC(TObject *parent) { (void)parent; g9_note("x:agree-base-ctor"); }` verbatim |
| seam `:142` (scroll LIVE stamp) | **`:177`** | `... m_window = p9_scroll_window_stamp(&m_window, a, ...); g9_note("x:scroll-mint");` verbatim |
| seam `:140` (289's row) | **`:175`** | `void TObject::queue_destruction() { g9_queued_destroy_calls++; ... }` — stale in-source cross-refs at test `:279`/heap_supply `:261` flagged by rungprep-2 §2.5; use `:175` |
| prelude `:75–:77`, `:79–:80`, `:118` | `:75–:77`, `:79–:81`, `:118` | [=] — but `:118` CONTENT changed: `TLanguage::set_language` stub→REAL at `d45497e` (rungprep-2 §2.4) |
| heap_supply `:184–:185`, `:234–:236` | same | [=] file not in the `9599b35→d45497e` changed list |

**New drift disclosed (not covered by rungprep-2, which re-anchors seam/test only):**
`font_test.cpp` shifted ~+4 at `d45497e` (F7 insertions). f8-1 §3 cites → HEAD:
wrapper twins `:1124/:1127` → **`:1128/:1131`** (`draw_menu_text_h` / `draw_menu_font_string_white_h`,
both under comment `:1127` "wrappers :486-497 + :506"); stream fnv pins `:907–:911` →
**`:910–:913`** (`F5_JOURNAL_PIN :910`, `F6_STREAM_ASCII 0x53C48C3D1EF2A2F7ull :911`);
F3 map/adv `:130/:140` → **`:133`** (`get_font_char_advance` def) **`/:142`**
(`map_char_to_font_code` comment); bind twin → **`:1078`** (`f6_bind_glyph`).
FONT_SRC line = `bringup.mk:598` (`FONT_SRC := $(DECOMP_ROOT)/src/pso/ui/font/TNECFontEORFunction.cpp`).
`link.mk:15` still projects `system/TLanguageFontPalette` OUT — exact at HEAD.

## 1. Carrier state after HG3-284 (LIVE vs counted), all cited at HEAD

| carrier | state | host row (verified) |
|---|---|---|
| `TAdScrollWinGC` ctor | **LIVE** handle stamp (counted→LIVE via 284) | prelude `:75–:77` ("counted shell flipped to LIVE handle stamp (era ctor :27-61 store law… method twins (285-289) stay counted)"), seam `:177`, stamp body `hg3_heap_supply.cpp:198–:215` |
| scroll-window 0x98 obj_heap block | LIVE, era-zero floats pinned | `hg3_heap_supply.cpp:208` (`memset(h, 0, 0x98)` — "285 float state era-zero … ride the block"; HG3.284g) |
| 30 × `HgsTextEntry` WindowTextEntry carrier | LIVE mint + payload | `hg3_heap_supply.cpp:184–:186` (member set, era assert 0x2C), `:215` rows-loop, `:233–:237` store law |
| `append_line` pointer-store law | LIVE, LOUD-enforced | `hg3_heap_supply.cpp:236` (`e->text = (char *)t;` per era `WindowTextEntry.cpp:157-158`), `:243` (`hgs_loud("append path allocated …")` if the store allocs) |
| `(d)` trio `complete_reveal`/`update_scroll_position`/`reset_scroll` | **COUNTED** witnesses | `hg3_heap_supply.cpp:245–:247` (`g9_stamp_trio[1]++ /* 285-law twin COUNTED, not faked */`) |
| `TAdAgreementBaseGC` | **COUNTED** ctor shell only | prelude `:79–:81`, seam `:176` |
| `p9_get_localized_text_entry` supply | LIVE witness | `hg3_heap_supply.cpp:133–:136` (group/id intern + witness) |
| `draw_window_text` / `draw_small_font_string_clipped` / `text_draw_*` state / `calc_text_width` trio / `draw_menu_text_scaled` | **ZERO host presence** | `git grep` at HEAD over `host/`: `small_font` 0, `text_draw` 0, `draw_window_text` 0, `calc_text_width` 0, `draw_menu_text_scaled` 0 hits — every flip below is NEW-row landing, never a stub edit |
| canary plant mechanism | shipped precedent | `g9_canary_plant_null` (heap_supply `:205` reads it; 284j NULL-handle LB-3 trip per `docs/p2-hg3-284-1.md` S3 row) |

## 2. Per-row landing specs

Era side of the store law (row 1/4 payload basis), verbatim at pin:
`TAdScrollWinGC.cpp:46` `m_window->TWindowMessage::append_line(get_localized_text_entry(0x1A, base + i), 1);` ·
`WindowTextEntry.cpp:157-158` `} else { entry->text = (char *)str;` ·
`TAdScrollWinGC.cpp:54-56` `m_window->complete_reveal(); / update_scroll_position(); / reset_scroll();` (the counted trio).

### Row 1 — `WindowTextEntry.cpp:200` (menu-font draw branch)
- **Era cite @pin (verbatim):** `:172` `void WindowTextEntry::render(WindowDrawContext *context) {` · `:196` `set_text_draw_params(context, (!(flags & 0x100)), (flags & 0x80), scale, clip);` · `:197` `if (flags & 4) {` · `:200` `fully_shown = draw_window_text((f32 *)&pt, text, color, ((flags >> 9) & 1), len);`
- **Carrier state:** rides the LIVE `TAdScrollWinGC`/`HgsTextEntry` chain (§1) — payload = 10× `(0x1A, 0xA+i)` pointer-store entries (`hg3_heap_supply.cpp:233–:237`), block era-zero at `:208`.
- **Flip candidate (NEW rows, zero link-set change):** `font_test.cpp` F8 section (FONT_SRC grammar `bringup.mk:598`; g34-settle wiring pattern) lands the `draw_window_text` twin (era `8024FBA8.cpp:86` body, legs `:147/:148/:149/:165/:166`) + the `text_draw_*` state block (era `8024FBA8.cpp:12–:15`) + `set_text_draw_params` twin (era `:196` call law); gate in `hg3_trial_test.cpp` extending the 284/§9 census gates at HEAD `:245`/`:248`. Ride payload via `hg3_heap_supply.cpp:233–:237` witness entries.
- **Ordering gate: 284 SUFFICIENT — no 285 float state needed.** The static clip-off ride reads the era-zero floats 284g already pins (`hg3_heap_supply.cpp:208`); the counted trio (`:245–:247`) supplies no float the draw consumes; the clip-on leg consumes F8's OWN `text_draw_*` wiring (`8024FBA8.cpp:12–:15`), not scroll kinematics. rungprep-2 §2 ledger "UNCHANGED — no new edge" carries no F8-row↔285 edge; 285's HELD scope (`docs/p2-hg3-284-1.md` Held: "scroll kinematics… carrier floats already pinned era-zero by 284g") confirms.
- **Canary C1 (must trip):** plant one corrupted payload byte — flip a char in one interned `p9_get_localized_text_entry` string to an mb-lead code (heap_supply `:134` static `buf`, plant-flag-gated like `g9_canary_plant_null`) → recomputed quad-stream fnv ≠ the pinned F6 stream family (`font_test.cpp:911–:913` grammar) → LB-3 `exit(9)` LOUD. Precedent: F6 wrong-v-span canary TRIPS=1 (`docs/p2-hg3-284-1.md` FINAL row).

### Row 2 — `WindowTextEntry.cpp:198` (small-font branch)
- **Era cite @pin (verbatim):** `:198` `fully_shown = draw_small_font_string_clipped((f32 *)&pt, text, color, len);` — serving def `8024FBA8.cpp:33` `s32 draw_small_font_string_clipped(f32 *pos, const char *s, u32 color, f32 width) {`, body legs `:61–:68` (`get_small_font_glyph_id` / `get_small_font_glyph_width` / `build_small_font_glyph_quad`).
- **Carrier state:** same LIVE entries, but ZERO host presence for the small-font render twin (grep §1). F7 SUPPLY landed since f8-1 was written: prelude `:118` `TLanguage::set_language` REAL, `f7_supply_window()` at `hg3_trial_test.cpp:143`, F7a-f legs LIVE (tip `014be17` meters).
- **Flip candidate: NONE at the F8 seat.** DEFERRED to the F7/F9 seat per f8-1 §4 G2; reason UPDATED — f8-1's "small-font supply absent" is now false (supply exists at HEAD); the surviving blocker is the **render twin** (`:33` body + its quad builder) not landed anywhere on host. Only the `flags&4`-false branch (row 1) is F8.
- **Ordering gate: neither 284 nor 285** — gated on F9-seat twin landing; rungprep-2 §2 ledger adds no edge either way ("UNCHANGED — no new edge"). 0 G2 build events.
- **Canary C2 (must trip, lands with the twin):** plant `flags |= 4` on one ride entry → dispatch MUST take the small-font branch in a forked child with no atlas supply → `exit(9)` LOUD (F7f forked-branch grammar, `hg3_trial_test.cpp:462–:470`, named reusable precedent by rungprep-2 §2.6). Silent return = canary fails = gate is decoration.

### Row 3 — `TAdAgreementBaseGC.cpp:45` (scaled wrapper draw)
- **Era cite @pin (verbatim):** `:38` `void TAdAgreementBaseGC::draw_agreement_text(void *window, void *frame_context) {` · `:43` `pos[i].x = 320.0f - (f32) (calc_text_width((char *)(get_localized_text_entry(0x1B, i))) >> 1);` · `:45` `draw_menu_text_scaled(pos[i].x, pos[i].y, 0.8f, get_localized_text_entry(0x1B, i), -1);` (f8-1 C2.1: file is width AND draw).
- **Carrier state:** COUNTED only — prelude `:79–:81` ctor-init-list shell, seam `:176` counted note (`x:agree-base-ctor`). 284 mints nothing for this class.
- **Flip candidate:** seam `hg3_trial_seam.cpp:176` counted→LIVE (the 287 row: ctor stamps `pos[]` init per base state machine) + NEW `draw_menu_text_scaled` twin in `font_test.cpp` F8 section (wrapper family landed at `:1128/:1131`; scaled leg is new) + NEW `calc_text_width` trio (era `:112/:147/:198`, zero host hits — **G1 pre-row dependency**, f8-1 §4 G1 row 1).
- **Ordering gate: needs NEITHER 284-sufficiency NOR 285 floats — gated on 287.** seam `:176` IS "287's flip" (rungprep-2 §1 row `:141 → :176`); rungprep-2 §2 ledger prices that batch `287+288 = 3` events, "UNCHANGED" — row 3's draw leg rides inside that price, no standalone G2 event. G1 trio lands first (same ledger, G1's own ~1-event price).
- **Canary C3 (must trip):** plant `0x1A` where era reads `0x1B` (row-3 group id) in the entry-2 draw → `(group,id)` witness mismatch at the pinned store-witness grammar (`hg3_heap_supply.cpp:133–:136`; gate shape test `:246–:248`) AND x-center ≠ pinned → LB-3 `exit(9)`. Dead while seam `:176` still notes-only — gate row must be added IN the 287 candidate.

### Row 4 — `8024FBA8.cpp:166` (chain-surface bind inside `draw_window_text`)
- **Era cite @pin (verbatim):** `:86` `s32 draw_window_text(f32 *pos, const char *s, s32 color, s32 mode, f32 width) {` · `:147` `glyph = map_char_to_font_code(code);` · `:148` `adv = get_font_char_advance(glyph);` · `:149` `if (x + (f32)(u8)adv > text_draw_right_limit_x) {` · `:165` `if (text_clip_enabled_flag == 0 || text_draw_clip_context->is_point_in_bounds(&q) != 0) {` · `:166` `bind_menu_font_glyph(glyph, &q, col);`
- **Carrier state:** the ride surface — F6 twins for `map`/`adv`/`bind` LANDED (`font_test.cpp:133`, `:142`, `:1078`); the host chain that feeds them is the LIVE scroll-window payload (§1). Scroll METHOD render absorption stays counted: "method twins (285-289) absorb the render" (prelude `:75` comment, seam `:177`; witnesses `hg3_heap_supply.cpp:245–:247`).
- **Flip candidate:** lands with row 1's twin (same candidate) — this row IS the `:165/:166` clip-gated bind leg of that body; gate extends `hg3_trial_test.cpp` census gates at HEAD `:245/:248` with a bind-stamp-count witness (F5 journal machine, `font_test.cpp:1078` `f6_bind_glyph`).
- **Ordering gate: 284 SUFFICIENT.** The bind consumes glyph/quad/color only; wrap (`:149`) and clip (`:165`) read F8-landed `text_draw_*` globals, not 285 scroll floats; rungprep-2 §2 "no new edge" — animated scroll-offset variation over 285 floats is a 285-seat EXTENSION of this row, not its prerequisite.
- **Canary C4 (must trip, distinct law from C1):** clip-on leg only — plant `text_draw_right_limit_x = 0.0f` → era `:149` wrap law forces `y += 20.0f` reset on EVERY glyph → y-stream diverges from the pinned single-line stream → LB-3 `exit(9)`. Proves the wrap leg, not just payload fidelity.

## 3. Build-event estimate (G2, once the seat frees)

- **Rows 1 + 4: 1 build event** — one candidate (twin + `text_draw_*` block + HG3.F8 gates + C1/C4 canaries), f8-1 group price ("each group ≈ 1 build event at its seat visit").
- **Row 2: 0 events at F8** — deferred (render twin absent; F9 seat duty).
- **Row 3: 0 additional events** — rides inside 287's ledgered price (`287+288=3`, rungprep-2 §2 "UNCHANGED"); G1 trio dependency priced at G1.
- **G2 total = 1 build event**, row 3's leg shipping with whatever candidate visits 287. No re-price of rungprep-2's floor (4) / est (5–6) — unchanged by this spec.

## 4. Method / honesty

Era reads: `git show 6b38b53837:<path>` only; submodule never checked out/written; final same-turn `git status --porcelain` empty, `rev-parse` = pin. Host reads: `git show HEAD:<path>` only (HEAD `da64332`, host/** byte-identical to `d45497e` — empty `git diff --name-only d45497e HEAD -- host/` same-turn); untracked `build/**` dirt excluded, never read as state. Every host line cited above was needle-hit in the same-turn slice output. Two disclosures beyond task ask: (1) f8-1 G2 table's test/seam numbers were rungprep-1-era — re-anchored in §0; (2) `font_test.cpp` cites in f8-1 §3 are ~+4 stale at HEAD — re-anchored in §0 (rungprep-2 covers seam/test only). Zero builds, zero launches, `gen_waivers`/`make`/gx never run; disc path never printed; no other file edited; board untouched; nothing pushed; claims==stat: exactly this docs file.
