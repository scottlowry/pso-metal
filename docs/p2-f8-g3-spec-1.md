# P2-F8-G3-SPEC-1 — per-row landing specs, F8 screen group G3 (frontend wrapper draws, 19 rows) — card t_f8g3spec

ZERO-BUILD intake sheet. No `make`, no test binary, no `host/**` write, no waiver touch. Submodule READ-ONLY, verified same-turn: `external/pso-decomp` @ `6b38b538372ce6d9bba71d318709940398ae89d3`, `git status --porcelain` empty (intake + final); every era read `git -C external/pso-decomp show 6b38b53837:<path>`; every host read `git show HEAD:<path>` — HEAD = `78ba9560a7b8d14b2415194790c0c2ed91102cb9` (G1 landed; `git show --stat 78ba956` = **`host/bringup/font_test.cpp` ONLY, +203/−2**, so all non-font_test rungprep-2 anchors stay exact at HEAD). `build/` untracked dirs excluded; disc path never printed; never pushed; board untouched; own-path add only.

Sources: docs/p2-font-f8-1.md §4-G3 (row census), docs/p2-f8-g34-settle-1.md §1 (Q1 arity SETTLE — wired into the GuideButton row here), docs/p2-hg3-rungprep-2.md §1 (host line re-anchors), commit `78ba956` (G1 trio + F8.G1a-p gates now on host).

## 1. Census note (recorded per law)

`f8-1` §4's last G3 table row cross-lists `TAdAgreementBaseGC.cpp:45`, but §5's 67-row census assigns it to G2 ("G2 4 incl. the 8024FBA8 :166 chain-surface row"). The 19 G3 rows are therefore exactly the **draw-call rows**: TimeSet 3 + DialingGC 3 + DialingMessageWindow 1 + EnterBase 2 + GuideButton 1 + EnterSerialAccess 4 + Ep3Exist 1 + SubPly 4 = 19 (TimeSet :1067/:1072 widths live in G1's 16; counted here by their draws :1059/:1075/:1078). `AgreementBase:45` appears below as a GATED cross-list row, not one of the 19.

## 2. Re-anchored host cites at HEAD `78ba956` (every row verified same-turn via `git show HEAD:<path>`)

| cite | docs/p2-font-f8-1 (9599b35) / settle (d45497e) | **at HEAD 78ba956** |
|---|---|---|
| F3 adv twin | font_test.cpp:130 | **:133** `static u32 get_font_char_advance(u16 c) {` |
| F3 map twin | font_test.cpp:140 | **:143** `static u16 map_char_to_font_code(u16 c) {` |
| F6 core draw walk | — | **:1086** `static void f6_draw_string(const char *s, s32 color, u32 flags, f32 x, f32 y, f32 scale,` |
| F6 wrapper `draw_menu_text_h` | :1124 | **:1128** |
| F6 wrapper `draw_menu_font_string_white_h` | :1127 | **:1131** |
| G1 trio (FIRST-LANDED by 78ba956) | — | **:1438** `_substatus` (era :112) / **:1464** `f8_calc_text_width` (era :147) / **:1490** `f8_calc_fullwidth_text_width` (era :198) |
| G1 gate section | — | **:1429** `---- F8.G1 ----`, gates :1538–**1609** (`F8.G1p` last); G3 appends after |
| p9 payload-shape precedent | hg3_heap_supply.cpp:133 | **:133** exact (`const char *p9_get_localized_text_entry(s32 group, s32 id) {`); font_test.cpp:1517 records the local-twin pattern ("g%02X:%02X") |
| M9_SRC / TimeSet era TU | :538 | bringup.mk **:541** `M9_SRC := …`, **:544** `…/TAdTimeSetGC.cpp \` (era TU compiled verbatim, walk side) |
| FONT_SRC / font_test build | :591 | bringup.mk **:598** `FONT_SRC := …`; **font_test.o rule :604–:606**, link **:611–:612** — a font_test-only edit = zero link-set change |
| rungprep-2 rows (seam :154/:172/:175/:176/:177, test :229/:245/:259/:279/:296-305/:321, prelude :75-77/:79-81) | d45497e | unchanged at HEAD (78ba956 touched only font_test.cpp) |

**First-landing duty found (zero hits at HEAD):** `draw_menu_text_scaled` — `git grep draw_menu_text_scaled HEAD -- host/` = **0**. Era def `TNECFontEORFunction.cpp:490-492` (verbatim at pin: `void draw_menu_text_scaled(f32 x, f32 y, f32 scale, const char *text, u32 color) { draw_menu_font_string(text, color, 0, x, y, scale); }`). All 10 G3 `_scaled` rows ride this one 3-line twin. Also zero host hits: `get_connection_message_text`, `getDateStamp`, `text_cursor` — none required by the replay-gate method below (§4).

## 3. Method (per G1 precedent, per settle doc)

All 19 rows land as an **F8.G3 section in `font_test.cpp`** (build rule :604, zero link-set change): replay each era call through the landed wrapper twins with era-exact args and locally-pinned payloads (p9-shape twin precedent), asserting quad-stream fnv + computed x/y against era-derived pins. No new carriers, no seam/prelude/gen touches, no `hg3_trial_test` rows (those exist only for carrier flips — none in G3). The G1 trio (:1438/:1464/:1490) serves every row that measures before drawing: **verified per row** in the table (TimeSet :1059/:1078 measure inline; Ep3Exist :44 rides its G1c-pinned width; EnterBase :361 rides G1m `'*'`=11; Serial :487 rides :118 width→static; SubPly :79-:86 draws ride positions computed at era :38/:53 = G1d/e pins).

## 4. Per-row landing specs (cheapest-first legs; verbatim era cites @`6b38b53837`)

### Leg A — white-replay rows (9 rows; 1 build event; all twins already landed)

| # | row @pin | era call-site (verbatim) | serving twins | host flip (font_test F8.G3a–i) |
|---|---|---|---|---|
| 1 | TAdTimeSetGC.cpp:1059 | `draw_menu_font_string_white(s, -(0.5f * (f32)calc_text_width(s) - p.x), p.y);` | white_h :1131 + trio :1464 (G1n pin w=194) | G3a: id (0x1C,0xC) p9-shape payload; x/y from era :1042 `time_set_calendar_pos` (era :103 static, lands local); stream-fnv vs pinned |
| 2 | TAdTimeSetGC.cpp:1075 | `draw_menu_font_string_white(s, p.x + w, p.y);` | white_h :1131; w from G1n (:1067 JAPANESE branch, trio :1464) / G1o (:1072 default branch, fullwidth :1490) | G3b: BOTH branches gated — the trio-delta (194 vs 203) IS the branch discriminator |
| 3 | TAdTimeSetGC.cpp:1078 | `draw_menu_font_string_white(buf, -(0.5f * (f32)calc_text_width(buf) - p.x), p.y);` (`buf` = `"%02d:%02d:%02d"` clock, era :1077) | white_h + trio :1464 | G3c: fixed clock string, no external payload |
| 4 | TAdDialingGC.cpp:152 | `draw_menu_font_string_white(c, 23.0f, 351.0f);` | white_h :1131 | G3d: `c` = `sprintf(get_connection_message_text(1), b)`; era home `TLobby.cpp:2940-2942` body = `text_language_group_table[12][id]` — SAME table as p9 twin ⇒ payload = p9-shape group 0xC, id 1; lands local, NO new symbol |
| 5 | TAdDialingGC.cpp:156 | `draw_menu_font_string_white((const char *)get_connection_message_text(0), 23.0f, 331.0f);` | white_h | G3e: p9-shape (0xC, 0) |
| 6 | TAdDialingGC.cpp:258 | `draw_menu_font_string_white((const char *)get_connection_message_text(id), 23.0f, 331.0f);` (`update_dialing_display(int id)`) | white_h | G3f: pinned id set (era call sites use 8/:159, 0x10/:252) |
| 7 | TAdDialingMessageWindow.cpp:35 | `draw_menu_font_string_white(message, 23.0f, 356.0f);` (in `render()` :31, `flags&1` + `message!=NULL` gate :32/:34) | white_h | G3g: fixed local `message` payload; NULL-branch = skip (era :34 guard) |
| 8 | TAdGuideButtonGC.cpp:26 | `draw_menu_font_string_white(text, 22.0f + quads[0].x0, 1.0f + quads[0].y0, 22.0f);` | white_h :1131 (3-arg) | G3h — **Q1 SETTLE (settle-1 §1)**: real callee = single symbol `draw_menu_font_string_white` @0x80145778 size 0x2C (psov3/symbols.txt:8683); 4-arg extern at era `:11` is per-TU artifact (era comment `:10`: helper IGNORES 4th float). **Drop the 4th `22.0f` at the call site**; comment cites era :10. `quads[0]` = local era-shaped fixture (no carrier exists). s32 return discarded (era statement position). No new symbol, no 4-arg signature |
| 9 | TAdEnterBaseGC.cpp:361 | `draw_menu_font_string_white(buf, password_field_text_pos[0], password_field_text_pos[1]);` | white_h | G3i: `buf` = `'*'`×len (era :356-:359 loop); `password_field_text_pos[2] = {87.0f, 230.0f}` era `:84` static lands local; per-char width = G1m pin 11 |

**Leg A canary (gate-can-fail, one per leg, shown tripping before green at the seat visit):** plant `f8_calc_fullwidth_text_width` into the G3a :1059 pin where era :1059 says `calc_text_width` — fullwidth vs plain differ on the pinned payload (G1o 203 vs G1n 194) so x shifts from −97.0 → −101.5 and the stream/x pin MUST trip. (G1 shipped precedent: trio-swap + mask-swap both shown TRIPS=1.) GuideButton sub-canary: plant the ghost 4th arg back into the G3h x-offset (`22.0f+22.0f+q.x0`) → MUST trip — this is the settle's own gate-can-fail proof.

### Leg B — `draw_menu_text_scaled` first-landing + fixed-payload scaled rows (4 rows + twin; 1 build event)

| # | row @pin | era call-site (verbatim) | serving twins | host flip (font_test F8.G3j–m) |
|---|---|---|---|---|
| — | TNECFontEORFunction.cpp:490 | (def, §2 above) | **FIRST LANDING** — zero host hits | G3j: 3-line era-verbatim static twin `f6_draw_menu_text_scaled_h(x,y,scale,text,color)` → `f6_draw_string(text,(s32)color,0,x,y,scale,0,0)` — mirrors landed white_h :1131 pattern vs era :506 |
| 10 | TAdEnterSerialAccessGC.cpp:446 | `draw_menu_text_scaled(281.0f, 230.0f, 0.8f, "-", -1);` | scaled twin (G3j) | G3k: fixed string, zero state |
| 11 | TAdEnterSerialAccessGC.cpp:447 | `draw_menu_text_scaled(340.0f, 230.0f, 0.8f, "-", -1);` | scaled twin | G3l: second x → discrimates per-call x plumbing |
| 12 | TAdEp3Exist.cpp:44 | `draw_menu_text_scaled(x, 394.0f, 0.8f, get_localized_text_entry(0x2C, 0xA), -1);` (`x` = G1c-pinned 286.0 from :43) | scaled twin + trio :1464 (G1c) | G3m: payload id already pinned at G1c |
| 13 | TAdEnterBaseGC.cpp:309 | `draw_menu_text_scaled(password_screen_status_line_position[0].x, password_screen_status_line_position[0].y, 0.8f, get_localized_text_entry(0x17, 4), -1);` | scaled twin; payload id pinned at G1b | G3n: static `password_screen_status_line_position[1] = {0.0f, 0.0f}` era `:95` lands local (gate also pins the written {x,y} variant) |

**Leg B canary:** plant the wrapper default `0.5f` for scale at the G3k pin (era passes 0.8f) — scaled stream ≠ 0.5f stream, MUST trip. (Covers the sub-0.5/`≠0.5` pass-through concern f8-1 §5-G5 noted for :490.)

### Leg C — payload-loop scaled rows (5 rows; 1 build event)

| # | row @pin | era call-site (verbatim) | serving twins | host flip (font_test F8.G3o–s) |
|---|---|---|---|---|
| 14 | TAdEnterSerialAccessGC.cpp:477 | `draw_menu_text_scaled(row[i], 230.0f, 0.8f, buf, -1);` (loop :474-:478; `serial_char_row_x_table[2][13]` era :450-:453; `buf` = `"%c"`) | scaled twin | G3o: replay both rows (field 0: 10 chars, field 1: 12) — table lands local, stream = Σ per-char pins |
| 15 | TAdSubPlyItemGC.cpp:79 | `draw_menu_text_scaled(1.0f + pos[i].x, name_pos[i].y, 0.39f, names[i], (alpha[i] << 24) | 0x111111);` | scaled twin | G3p: shadow/main PAIR with :81 — same name, Δx=1.0f, scale 0.39 vs 0.4, color nibble swap; era default name/alpha fixture |
| 16 | TAdSubPlyItemGC.cpp:81 | `draw_menu_text_scaled(pos[i].x, pos[i].y, 0.4f, names[i], (alpha[i] << 24) | 0xFFFFFF);` | scaled twin | (with #15) |
| 17 | TAdSubPlyItemGC.cpp:84 | `draw_menu_text_scaled(1.0f + level_pos[i].x, level_pos[i].y, 0.39f, (const char *)format_level_text(levels[i]), (alpha[i] << 24) | 0x111111);` | scaled twin + `format_level_text` twin (LANDED with G1d/e — era :66-:70, `LV%d`) | G3q: level_pos from G1d/e pins (LV42=48/LV7=36); pair with #18 |
| 18 | TAdSubPlyItemGC.cpp:86 | `draw_menu_text_scaled(level_pos[i].x, level_pos[i].y, 0.4f, (const char *)format_level_text(levels[i]), (alpha[i] << 24) | 0xFFFFFF);` | scaled twin | (with #17) |

**Leg C canary:** plant the shadow/main pair swap at G3p (0.39+0x111111 drawn at the :81 pin) — per-row streams mismatch, MUST trip.

### Gated cross-list (NOT in the 19; rides 287's visit)

| row | status |
|---|---|
| TAdAgreementBaseGC.cpp:45 era verbatim: `draw_menu_text_scaled(pos[i].x, pos[i].y, 0.8f, get_localized_text_entry(0x1B, i), -1);` (pos from :43/:44 = G1a pins) — f8-1 §4 lists it in the G3 table row but §5 counts it in G2 | **GATED**: draw needs the base state machine (`pos[]` init) → prelude `ladder9_trial_prelude.h:79-81` carrier + seam `hg3_trial_seam.cpp:176` (`x:agree-base-ctor`) flip at the 287 seat visit (rungprep-1/2 batching: 287+288 = 3 events). Width leg already pinned (G1a, w=67/x=287.0) |
| Soft-keyboard blob decision (settle-1 §2 gap-1) | **no G3 row touches it** — blob gates only G4 row 6 (TWindowKeyBoardSoft.cpp:580) |
| `WindowDrawContext`/`text_draw_*` state (f8-1 §3 row 4, uncompiled) | **not required by any G3 row** — replay gates bypass enclosing screen functions (`render_entry_window` :307, `draw_screen` :485, `T_ATS_DrawCalendar::render` :1049); full-screen lifecycle legs stay G2/G5 duty |

### Optional TimeSet gen slice (defer; NOT counted in the estimate)

f8-1 §4-G3's alternative: era TU compiled verbatim (bringup.mk :541/:544) so `slice_fn("times", …)` in `gen_ladder9_trial.py` (grammar verified at HEAD :279-:290, already carries `TAdTimeSetGC::apply_settings`) could compile `T_ATS_DrawCalendar::render` (:1049-:1079) whole. Blocked on trial-seat externs absent today: `getDateStamp` (home `TLobby.cpp`; zero host hits), `current_language` (exists only in f7_language/font_test statics). A NEW build target, not a font_test-only edit → +1 event, cheaper proof unchanged. Leg A's replay gates make it unnecessary for wiring proof; record as F9 candidate.

## 5. Sequencing + build-event estimate

Order: **Leg A (1) → Leg B (1) → Leg C (1)** = 18 landable rows in **3 build events**, all font_test.cpp-only (rule :604, zero link-set change), each event = compile + run + canary-shown-tripping-then-green (G1 in-run precedent). TimeSet first within Leg A (era TU already compiled, widths pre-pinned — cheapest row set in group). Gated: AgreementBase:45 (287 visit), blob decision (G4-only). No G3 row waits on G2 carriers or F7.

## 6. Laws receipt

Era reads: `git show` at `6b38b53837` only, submodule clean detached pre/post, never written; all 8 consumer paths ls-tree-verified at pin. Host reads: `git show HEAD:<path>` / `git grep … HEAD -- host/` only; every §2 line re-opened same-turn at `78ba956`; working tree never read as authority. Zero builds, zero launches, `host/bringup/*` untouched, `build/` untracked dirt excluded. Claims==stat: exactly this file.
