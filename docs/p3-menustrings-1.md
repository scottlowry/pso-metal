# P3-MENUSTRINGS-1 — era-TRUE first-menu strings for R-b/R-d acceptance (zero-build census, 2026-11-28)

Card t_menustrings. Submodule `external/pso-decomp` READ-ONLY @`6b38b53837`, every era cite via
`git show 6b38b53837:<path>` object-level THIS turn (checkout untouched). Host cites at HEAD
`efbce76` (live this turn; moved from `efd55be` mid-session by sibling lane — all host line numbers
below re-opened at `efbce76`). Companion: p3-rb-text-1 (LIST-B law, 'PSO EP' worked example),
p3-rd-tree-1 §acceptance (child word_page (50,310)-(162,406), `"PSO EP"` at (70,330) — rd-tree-1:119-120),
p3-chrome-colors-1, p3-supply-gap-1 (TextEnglish.pr2 blob). Disc paths never printed.

## 1. Label table: literals vs text-resource indices @pin

**Verdict: the episode-select heading labels ("Episode I"/"Challenge" class) carry NO code literal at
pin** — they are runtime text-resource indices. The era-TRUE *literal* first-menu strings live in the
word-page + window-entry label tables below.

- Heading path (index only, content on disc): `src/pso/ui/frontend/TAdTitleGC.cpp:88`
  `calc_text_pos(text_pos, get_localized_text_entry(0x13, title));` and `:129`
  `draw_title_text(..., get_localized_text_entry(0x13, title));` — group **0x13**, id = title idx
  (instantiated 0x00–0x10: TLevelSelect.cpp:89 `new TAdTitleGC(this, 2)`, TAdEnterPasswordGC.cpp:194
  `0xC`, TAdEnterSerialAccessGC.cpp:128/:149 `0xA/0xB`, TAdMcSelectGC.cpp:86 `0xD`,
  TAdMultiChgGameModeGC.cpp:88 `0xF`, TAdMultiConfirmGC.cpp:44 `0x10`, TAdDialingGC.cpp:387 `5`,
  TAdMultiPlyChrSelectGC.cpp:239/:244 `0/8`). Table resolution: `src/pso/system/TLanguage.cpp:121-136`
  `load_text_resources` → `:140` `text_language_group_table = (char ***)text_resource[1];` — payload =
  TextEnglish .pr2/.pr3 blob (supply-gap-1), **absent from repo**; R-d cannot type these until that
  blob lands. Same for `TAdTitleTexGC.cpp:117` group **0x28** ids 0/1 (status line) and
  `TLevelSelect.cpp:57/:109/:110` group **0xD**.
- Title-screen 4-choice labels are **textures, not font text**: `TAdSelectTxtGC.cpp:16-22`
  `f256_selectgamen_a[_eng]` / `TAdTitleGC.cpp:40` `f512_midashi[_eng]` — out of LIST-B scope.
- **Era-true literal menu strings (the seedable set):**
  - `src/pso/ui/window/TWindowDD_803430BC.cpp:349` `word_page_select_label = "SELECT";` and `:354`
    `word_page_next_label = "NEXT";` (label slots built :364-:377; globals decl
    `include/pso/ui/window/TWindowDD.h:245-248`) — **the first-menu page labels of the very window
    R-d's child word_page models**.
  - `src/pso/ui/window/TWindowUserSort.cpp:24/:26/:28/:30` `"Name" "Ship" "Block" "Team"` (layout rows).
  - `src/pso/ui/window/TWindowHelpItem.cpp:87/:90/:93/:96/:100` `"DEF" "POW" "DEX" "MIND" "Level Up!"`;
    `TWindowStatus.cpp:38/:39/:43` `"Lv" "HP" "TP"`; `TWindowSoundBalance.cpp:29/:30` `"BGM" "SE"`;
    `TWindowChallengeResult.cpp:43` `"Team Name : ", "Clear Time : ", "Death : "`.
- **Encoding as stored:** plain single-byte char literals — ASCII-identical over 0x20–0x7E, which
  passes the landed code map unchanged (`font_test.cpp:147` `if (c < 0x9F) {}` fall-through); SJIS
  2-byte forms occur only in keyboard/Japanese rows (`TWindowKeyBoardSoft.cpp:569-581` `\x94\xBC…`)
  and `\t`-control escapes (`TWindowTimer.cpp:86` `"\tC8"`) — **none** appear in the seedable strings
  above. So: era strings here are ASCII bytes as stored; no SJIS leg needed for them.

## 2. Draw order / position law

- Visible list struct: `WindowLayoutEntries.cpp:81` `init_window_layout_entries` dispatch; **case 3**
  = `WindowTextEntry` from `TextLayoutRecord`, :125-132 (`rec += 0x1C/4`). Era `.data`-row tables at
  pin (the "row ids" = record slots): `window_user_sort_layout_entries` `TWindowUserSort.cpp:21-32`
  (`{9,1,{...}}` — rows 0/2/4/6 = the four labels, y = 0/20/40/60, scale 0.5, color 0xFFFFFFFF,
  flags 0x40); `TWindowStatus.cpp:38-43`; `TWindowHelpItem.cpp:87-100`; `TWindowSoundBalance.cpp:29-30`.
- Label y-coords: from each record's `{x,y}` pair, offset by window interior at render:
  `WindowTextEntry.cpp:181-182` `pt.x = context->inner_x + x; pt.y = context->inner_y + y;`,
  scale law `:183`, draw leg `:200` `draw_window_text(...)` (flags&4 → `:198`
  `draw_small_font_string_clipped`).
- SELECT/NEXT are NOT layout rows — direct `TWindowDD_WS_String::create` calls
  (`TWindowDD_803430BC.cpp:369/:376`) with screen-space anchors
  `TWindowDD.cpp:47-52`: `word_page_label_x=50, _y=290, _width=168; next_word_page_label_x=370,
  _y=290, _width=166` (animation: x slides from hidden pos, `:367/:374`).

## 3. Landed host mechanism serving each (cites @HEAD `efbce76`)

| leg | host fn | cite |
|---|---|---|
| LIST-B builder | `gx_menu_build_list_b` (R-a single-rect; generalized `GxMenuGlyph` twin = p3-rb-text-1 §2 spec, **not yet landed** — zero hits `git grep GxMenuGlyph HEAD -- host/`) | `host/gx/dl/gx_menu_dl.h:87`; driver use `gx_menu_driver.cpp:263` |
| G1 width trio | `f8_calc_text_width_substatus` / `f8_calc_text_width` / `f8_calc_fullwidth_text_width` | `font_test.cpp:1438/:1464/:1490` |
| F6 walk | `f6_draw_string`, cursor `quad.x0 += w` `:1122`, space `+= GOLDEN_X_ADV(9)` `:1105` | `font_test.cpp:1086` |
| advance | `get_font_char_advance` (era TNECFontEORFunction.cpp:236) | `font_test.cpp:133`, table `host_menu_font_char_advance_table` :54-79 (191 entries, base 0x21) |
| code map | `map_char_to_font_code` | `font_test.cpp:143` |

## 4. Word-table seed (advance law mirrored in python THIS turn; two-source check: `PSO EP`
reproduces rb-text-1's 66 exactly — 11/11/13/(sp9)/11/11; table extracted from HEAD source, not retyped)

Format per glyph: `char adv x0 x1` (cursor law: x0(next)=x1; space = +9 no quad).

- **SELECT** w=70, era origin (50,290): S 11 50→61 · E 11 61→72 · L 11 72→83 · E 11 83→94 ·
  C 13 94→107 · T 13 107→120 · f32BE x0/x1: 42480000/42740000 42740000/42900000 42900000/42A60000
  42A60000/42BC0000 42BC0000/42D60000 42D60000/42F00000
- **NEXT** w=48, era origin (370,290): N 12 370→382 · E 11 382→393 · X 12 393→405 · T 13 405→418 ·
  f32BE: 43B90000/43BF0000 43BF0000/43C48000 43C48000/43CA8000 43CA8000/43D10000
- **Name** w=50, layout origin (0,0)+inner (TWindowUserSort.cpp:24): N 12 0→12 · a 12 12→24 ·
  m 14 24→38 · e 12 38→50 · f32BE: 00000000/41400000 41400000/41C00000 41C00000/42180000
  42180000/42480000
- **Team** w=51, layout origin (0,60)+inner (TWindowUserSort.cpp:30): T 13 0→13 · e 12 13→25 ·
  a 12 25→37 · m 14 37→51 · f32BE: 00000000/41500000 41500000/41C80000 41C80000/42140000
  42140000/424C0000

R-d swap: replace the `"PSO EP"` (70,330) placeholder (rd-tree-1:120) with any row above; y stays
330 for word_page interior, or take the era y (290 for SELECT/NEXT, layout-record y for rows).

## 5. Coverage audit (CI4 page / advance-table domain)

Landed coverage set = **codes 0x20 (space→9) ∪ 0x21–0xDF (table[191])**, `font_test.cpp:134-140`;
higher → constant 0x12; SJIS/2-byte only through `map_char_to_font_code` branches (:144+) whose page
slots are NOT uploaded (page currently carries the 4 R-b slots only). **All four seed strings
(⊂ {A–Z,a–z}) are fully inside coverage — zero F7/F8 legs needed for the seed.** Flagged for later
swap-ins: `"Team Name : "` etc. are covered (':' 0x3A, space) but any 0x13-group heading from the
blob may carry `\t`-control or ≥0xE0 codes — those trip `bind_menu_font_glyph` zero-entry LOUD and
need F7/F8 legs first; can't be pre-screened until TextEnglish.pr2 lands (supply-gap-1).

Discipline: zero builds, zero launches; submodule object-level reads only, checkout untouched;
host reads `git show HEAD:<path>`; disc paths never printed; no asset bytes; own-path add only, no
-A/amend/push, board untouched. Claims==stat: exactly 1 file.
