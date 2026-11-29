# P3-SUPPLY-GAP-1 — zero-build disc-asset supply checklist for the next visible rungs (2026-11-28)

Card t_supplygap. Purpose: the definitive staging list so Scott can drop REAL disc assets into
gitignored `host/bringup/local_assets/` in ONE pass without any agent touching the disc image.
Submodule `external/pso-decomp` READ-ONLY @`6b38b53837`, every era cite read via
`git show 6b38b53837:<path>` object-level THIS turn (checkout untouched). Local files
re-hashed THIS turn (fnv1a64) — bytes never committed, disc paths never printed.
Companion law sources: p3-rc-slice-1 §1a/§1d (swap-in contract), p3-rb-text-1 §1/§3,
p3-chrome-colors-1 §3/§4, p2-oracle-1 §2/§3/§5, p2-logo-e-supply-1 §S3, p2-fontq-5 intake,
p2-f8-g34-settle-1 §pair, p2-f8-g4-spec-1 (row 6 gate), p2-tex-supply.

## 0. data.json reality (field-level, must state before any table)

The task premise "official size+sha1 from data.json" resolves HONESTLY: at pin the file lives at
`config/GPOE8P/data.json` (`config/GPOE8P/psov3/` carries NO data.json — only config.yml,
splits.txt, symbols.txt, linked_units.txt, build.sha1). Its scope is `runtime_data_dependencies`:
**658 rows = 648 `.rel` + 5 `.pr2` + 5 `.pr3` and NOTHING ELSE** — zero `.gvp/.gvr/.gvm/.fon/.prs`
rows exist. Therefore for every texture/font asset below, data.json is SILENT; the authority for
"official" size/hash is the landed golden-receipt set (p2-oracle-1, p2-logo-e-supply-1, fontq-5
intake, rc-slice §1a, font_test.cpp pins), each re-verified same-turn. The only assets with real
data.json rows are the Text* pairs (§1 row 12).

Resolution grammar for extraction routes (era, cited): `TGStream::TGStream` is **gsl-first, then
loose disc** — `find_gsl_entry` against the opened `gsl_*.gsl` TOC, else `get_disc_file_size` +
`ADXF_Open` (TGStream.cpp:347-365; `gsl_adxf_handle = ADXF_Open(name…)` + 6-sector TOC read
:243-249; `load_area_gsl` opens the per-area `gsl_*.gsl` :103-118; `open_gsl_archive` host
witness font_test.cpp:664-667). All chrome/font `.gvp/.gvr/.gvm/.prs` consumers below hit the
LOOSE branch — none of these names has a gsl TOC home at pin. `title.cfg` appears ZERO times in
era `src/**` at pin (grep) — it is a host fake-disc resolver name only (font_test.cpp:664); the
"family" that matters for staging is: loose GVPL `.gvp`, loose `.gvm`/`.gvr`, PRS streams
`%s.prs` (`sprintf(texture_prs_disc_filename_buffer, "%s.prs", name)`
TObjPlayer_8023E480.cpp:37-54 streamed / :54-72 disc, decompressed → `load_gvm_texture_archive`),
and encrypted text pairs `%s.pr2`/`%s.pr3` (TLobby_800F8AA8.cpp:1268-1280
`load_text_resource_pair` → `load_encrypted_text_archive`).

## 1. Asset checklist (name as on-disc | lane/rung + exact purpose | official size+sha source |
##    local_assets state | extraction route)

| # | era filename | lane/rung + purpose | official size/sha (source, same-turn verified) | local_assets | extraction route (archive family + cite) |
|---|---|---|---|---|---|
| 1 | `f256_hyouji.prs` | **R-c swap-in** (frame slot 1 `f256_hyouji_b` texels, LIST-C), **first-menu authenticity** (interior slot 11 `b256_mainmenu` texels, LIST-D); whole HUD chrome art set (13 slots) | NO data.json row; era loads it unconditionally: `load_hud_palette_textures` → `load_disc_prs_texture(f256_hyouji_texture_file, &f256_hyouji_texlist)` TWindowBase.cpp:884, name `"f256_hyouji"` :915; texname table WindowHeading.cpp:19-33 (slot1 `f256_hyouji_b` :21, slot11 `b256_mainmenu` :31), list len 13 :35 | **ABSENT** | loose PRS → GVM archive: `%s.prs` TObjPlayer_8023E480.cpp:59 + `ADXF_Open`/`read_disc_file` :60-64 → `prs_decompress_buffer` → `load_gvm_texture_archive` :67 (slack: stage the DECOMPRESSED GVM like logo_e.gvm — host supply block accepts either per rc-slice §4) |
| 2 | `f256_hyouji_b.gvp` | **R-c swap-in**: chrome frame TLUT = bank `0x41` (rc-slice §1a honest gap) | NO data.json row; load cite TWindowBase.cpp:874 (`hud_palette_texture_filename` = `"f256_hyouji_b.gvp"` :906) + `set_context_texture_palette_bank(1, 0x41)` :888 | **ABSENT** | loose GVPL: `load_palette_tlut` → `load_gvpl_palette_file` TLanguageFontPalette.cpp:34-38 → `load_disc_file` text_801A5778.cpp:9-14 → TGStream loose branch §0 |
| 3 | `b256_mainmenu.gvp` | **R-c LIST-D / first-menu**: interior slot-11 TLUT = bank `0x44` | NO data.json row; TWindowBase.cpp:876 + `:893` (`bank(0xB, 0x44)`), name `"b256_mainmenu.gvp"` :908 | **ABSENT** | same GVPL route as row 2 |
| 4 | `f256_hyouji_a.gvp` | bank `0x40` (slot-0 palette; NOT the frame bank) | golden: 0x210 B fnv `7818A36ACF96C1EB` == p2-oracle-1 §3 == rc-slice §1a; **re-hashed THIS turn: MATCH** | **PRESENT** (exact, 528 B) | loose GVPL (TWindowBase.cpp:873/:905) — no action |
| 5 | `f256_hyouji_c.gvp` | R-d window tree: bank `0x42` (slot 2 palette) | NO data.json row; TWindowBase.cpp:875/:907 | **ABSENT** | loose GVPL |
| 6 | `f256_actionpallet_a.gvp` / `_b.gvp` / `_c.gvp` | R-d tree: banks `0x45/0x46/0x47` | NO data.json row; TWindowBase.cpp:877-879/:909-911 | **ABSENT** ×3 | loose GVPL |
| 7 | `r256_symparts.gvp` | R-d tree: bank `1` (symbol parts) | NO data.json row; TWindowBase.cpp:880/:912 | **ABSENT** | loose GVPL |
| 8 | `f256_duelcount.gvp` | R-d tree: bank `0x4A` | NO data.json row; TWindowBase.cpp:881/:913 | **ABSENT** | loose GVPL |
| 9 | `f256_carsol.gvp` | R-d tree: bank `0x43` (slot 12, window_ui theme) | NO data.json row; TWindowBase.cpp:882/:914 | **ABSENT** | loose GVPL |
| 10 | `sinbd.gvr` | current chrome CI8 PAGE stand-in (real era bytes, wrong bank by design) | golden: 0x10010 B fnv `580CC3F5451A3EDC` == p2-oracle-1 §3 == rc-slice §1a; **re-hashed THIS turn: MATCH**. Provenance note: era sinbd image rides a **memcard-save payload** (TObjSinBoard.cpp:86-93 `load_player_slot`→`load_sin_board_image(hdr.data,hdr.size)`) / quest op `qst_op_call_image_data` QuestOpcodeHandlers.cpp:2278-2285 — NOT a loose disc file; staging pass must not hunt the disc for it | **PRESENT** (exact) | n/a — already staged; keep as LIST-A/canary page after swap-in |
| 11 | `TextureEnglish.gvm` | **R-d completeness**: localized-alphabet atlas (`LoadPvmFileTls(TextureEnglish_gvm)` TLanguage.cpp:108, name :163; header law psoLoadTexture.cpp:174-184) consumed by TFontSmallHelp.cpp:35 / TWindowHelpItem.cpp:64/:119 — needed only when R-d's tree grows help/word-icon windows; main text line rides rows 13-14 instead | NO data.json row; golden 108832 B fnv `6A29CC5D67ED5493` (fontq-5 intake; **re-hashed THIS turn: MATCH**). **Completeness parsed THIS turn from the local bytes:** GVMH flags `0x000F` count `5`, 5×GVRT all fmt `0xa08` (C4) — exactly the era-verified F7 shape (fontq-5 "count=5/flags=0xF… first directory name `b256_alphabet`"; rc-slice "5x fmt 0xa08 C4, no CI8 page"). **Verdict: COMPLETE for every landed + planned R-d consumer — no extra TextureEnglish asset needed** | **PRESENT** (complete) | loose GVM archive (already decompressed form) |
| 12 | `TextEnglish.pr2` + `TextEnglish.pr3` | **G4 row-6 decision input** (p2-f8-g4-spec-1: row 6 = TWindowKeyBoardSoft.cpp:580 BLOB-GATED): real `SoftKeyboardLayout` blob carrier — `load_text_resource_pair` TLobby_800F8AA8.cpp:1268-1280 (`%s.pr2` :1275, `%s.pr3` :1277) → `TLanguage::load_text_resources` sets `TWindowKeyBoardSoft__language_text_resources = text_resource[0]` TLanguage.cpp:139 | **data.json rows EXIST @pin (the ONLY checklist assets with them):** `files/TextEnglish.pr2` size **45408** sha1 `90159606e25c4a486f84d189f854ea163b40756e`; `files/TextEnglish.pr3` size **109** sha1 `f26ede40afdd5fa2ee4a78be6c52db4797d78723` | **ABSENT** (both) | encrypted loose pair via `load_encrypted_text_archive` (TLobby_800F8AA8.cpp:1276/:1277); stage RAW disc bytes — era XOR/PRS decode chain is deliberately NOT the host seat (f7_language.cpp:470 D-F7-3) |
| 13 | `S18all04.fon` | R-b/R-d text glyph source (18×20 slots, CI4 page upload law) | NO data.json row; official-by-receipt: 650880 B fnv `9FC7883109C94D02` (font_test.cpp:220-221, rb-text §1); load cite era TNECFontEORFunction.cpp:541 (`load_disc_file("S18all04.fon")`, verified @pin this turn; host mirror font_test.cpp:577) | **PRESENT** (650880 B, fnv re-hashed THIS turn: MATCH) | loose `.fon` via `load_disc_file` (dtk extraction line: p2-fontq-1 §intake) — no action |
| 14 | `b256_menutext01_e.gvp` | R-b/R-d CI4 text TLUT banks `0x4B`/`0x4C` (+invert twin law TLanguageFontPalette.cpp:12-32) | NO data.json row; golden 48 B fnv `BD4DD1C8E5D4569E` (font_test.cpp:1271, rb-text §1 #1) | **PRESENT** — **name-case drift only**: staged as `b256_menutext01_e.GVP` (era string lowercase `.gvp`, TLanguage.cpp:153); fnv re-hashed THIS turn: MATCH | loose GVPL — no action (keep lowercase era names on re-stage for tooling) |
| 15 | `f256_alphabet.gvp`, `f256_symbolsetumei_eng.gvp`, `f128_keyeng.gvp`, `f064_wordmojitex_eng.gvp` | R-d keyboard/help glyph banks `0x48/0x49/2/3` (TLanguage.cpp:104-106) | NO data.json rows; goldens 48 B each, fnvs `FD64FE8173D72E60`/`5849AF58ED09690C`/`BC9F63CC364D1D96`/`7A502F0A7A9AA3A4` (fontq-5 intake) | **PRESENT** ×4 — fnvs re-hashed THIS turn: ALL MATCH (`.GVP` case drift on 3 of 4, same note as row 14) | loose GVPL — no action |
| 16 | `Logo_e.prs` | (staged already, completeness row) title/logo animation frames | golden: PRS 0x542c fnv `38F68B92898B8F60` / decompressed 492848 B fnv `1C29B433471C69A8` (p2-logo-e-supply-1 §S3) | **PRESENT** as decompressed `logo_e.gvm` (fnv re-hashed THIS turn: MATCH) | `load_streamed_prs_texture("logo_e", …)` TAdSEGAlogo.cpp:105 → `%s.prs` TObjPlayer_8023E480.cpp:37-44; **`logo_e.slices.json` provenance (task item): lane-FRMB runtime-reference sidecar (3848 B, gitignored), generated per-slice from logo_e.gvm for the `GX_FRAMES_SLICES` gate hook — expected hashes NEVER compiled into host code (local_assets README + gx_logo_driver.cpp:199/:311, p2-frames-1:26). Re-derivable from the gvm; NOT a disc asset — stays out of the staging list.** |

## 2. STAGING LIST (copy-pasteable — filenames only; stage lowercase era names)

```
f256_hyouji.prs
f256_hyouji_b.gvp
f256_hyouji_c.gvp
b256_mainmenu.gvp
f256_actionpallet_a.gvp
f256_actionpallet_b.gvp
f256_actionpallet_c.gvp
r256_symparts.gvp
f256_duelcount.gvp
f256_carsol.gvp
TextEnglish.pr2
TextEnglish.pr3
```

Minimum viable for R-c swap-in alone: `f256_hyouji.prs f256_hyouji_b.gvp b256_mainmenu.gvp`.
Rows 5-9 only gate a FULL R-d window tree (extra TLUT banks); row 12 only gates the G4 row-6
decision. All ABSENT items land in `host/bringup/local_assets/` (gitignored); receipts =
size+fnv1a64 in the card note, bytes never committed (AGENTS §2).

## 3. Currently substituting → real-asset swap point (file:line in host)

| active stand-in | host cite | substituted what | real swap-in point |
|---|---|---|---|
| synthetic CI8 bank+page `build_ci8_fixture` (R-a hold at HEAD — rc-slice real-file block authored but driver at HEAD still builds the synthetic bank/page; `grep -c gx_rc_list` in gx_menu_dl.h = 0 same-turn) | `host/gx/dl/gx_menu_driver.cpp:53-70` | chrome CI8 page + 256-entry RGBA8 bank | replace supply block with `f256_hyouji.prs` slot-1 page × `f256_hyouji_b.gvp` bank (rc-slice §1d: LIST-C/D word tables BYTE-IDENTICAL, only bind inputs change; §5 cells + tile fnvs re-pin) |
| `sinbd.gvr` page × `hyouji_a.gvp` bank pair (real era bytes, wrong slot) | rc-slice §1a/§1d; drive order §3 | era chrome pixel art (slot 1) + frame bank 0x41 + interior bank 0x44 | same block: LIST-C ← `f256_hyouji_b` × `f256_hyouji_b.gvp`; LIST-D ← `b256_mainmenu` × `b256_mainmenu.gvp` (bank 0x44) |
| 1×1 white PASSCLR bind `g_white1x1` | `host/gx/dl/gx_menu_driver.cpp:87` (bind `:90`) | TEX0-off flat fill | dropped per rc-slice §3 at chrome-land; LIST-A bands die with it |
| flat interior `C_FILL = 0xFF282828` (era-adjacent gray; era has NO flat interior word) | `host/gx/dl/gx_menu_dl.h` constants (chromecolors §3 C_FILL row) | slot-11 body-slice texture | LIST-D × `b256_mainmenu` supply (row 3) |
| fade-in frame-1 alpha (α=17 open / α=0 main-menu) → steady-state `0xFFFFFFFF` | rc-slice §2 (needs BP decode, chrome-colors §4.2) | animated alpha tint | NOT an asset swap — BP-lane (deferred L, first-window B1) |
| O3 fabricated text-pair blob → `f7_TWindowKeyBoardSoft__language_text_resources` | `host/bringup/f7_language.cpp:536-548` (D-F7-3; probe loud `:470`) | real `TextEnglish.pr2/.pr3` SoftKeyboardLayout | stage row 12 + decide G4 row 6 (pin fabricated vs mint reproducible fixture, p2-f8-g4-spec-1 row 9) |
| non-English language branches loud-only | `host/bringup/f7_language.cpp:537-540` (D-F7-4) | 4 other language sets | only if multi-language ever enters scope — NOT on this checklist's critical path |
| `fake_disc/sinbd_tex.gvr` + `gsl_tab2.dat` (ladder4 AN walk fixture) | `host/bringup/fake_disc/` (p2-tex-supply §1) | — | **PERMANENT synthetic** (AGENTS §2 generator-reproducible law); never swap |

Discipline: zero builds, submodule untouched (object-level reads @6b38b53837), disc paths never
printed (path-class names only), no asset bytes committed, own-path add, never pushed, board
untouched. data.json absence-of-rows disclosed per-field rather than back-filled from memory.
*Claims==stat: this file only.*
