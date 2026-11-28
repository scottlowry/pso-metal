# P2-FONT-F7SPEC — F7 (language-set load/free) zero-build chain spec (PM-FONT-F7SPEC, 2026-11-28)

Intake pins, all reads same-session at these revs: era = DECOMP_ROOT pin
`6b38b538372ce6d9bba71d318709940398ae89d3` (submodule READ-ONLY, clean verified
pre+post); pso-metal committed state = tip `e3964d7` (`git show`/`git grep` at
that rev only; FONT-C working dirt `host/bringup/{font_test,gen_font_statics,run.sh}`
never read, never touched). Supply facts from
`/Users/scott/Hermes/pso-decomp/fleet/f7supply-20261128.md` (integrator receipts:
fnv1a64 + size + first16 hex; bytes gitignored, path never printed here — asset
names only). Zero builds, zero launches, board untouched, never pushed.
Method for every file:line cited: `git show <rev>:<path> | nl -ba` window read.
Path-class control: all 10 era paths + all 9 host/doc paths cited below
`git cat-file -e`-verified at their rev this session (one initial guess
`src/pso/unk/text_801A5778.h` corrected to `include/pso/unk/text_801A5778.h` by
that control).

## 1. GVPL 48-byte file anatomy (VERDICT: NOT header-only)

Era parser chain: `load_gvpl_palette_file` (text_801A5778.cpp:9-15:
`load_disc_file` :11 → `load_gvpl_palette` :12 → `DCStoreRange(palette->data,
0x40000)` :13 → `safe_free(file)` :14) → `load_gvpl_palette`
(GinjaTextureHeader.cpp:35-54). Structs `GvplChunk`/`GvplPalette`:
include/pso/unk/text_803DAFA8.h:9-17/:20-26.

| file offset | field | F7 value (all five .gvp) | era read |
|---|---|---|---|
| +0x00 | magic u32 | `47 56 50 4C` 'GVPL' | swap_u32_bytes'd compare to `0x4C505647` (:38-41; swap :17-20) |
| +0x04 | size u32 LE | `0x28` (= filesize−8, GVR chunk rule) | read + swap (:42-43); copy length = size−8 = **32 B** (:44) |
| +0x08 | format u16 BE | `2` = C16 | stored raw, no swap (:48) |
| +0x0A | pad s16 | 0 | → palette.pad_06 (:45) |
| +0x0C | pad s16 | 0 | → palette.pad_08 (:46) |
| +0x0E | entry_count s16 BE | `0x10` = **16** | stored raw (:47) |
| +0x10..0x2F | `GvplChunk::data` payload | 16 × u16 C16 = 32 B = the whole CLUT | `move_data` (:44) |

Consistency: 16 B header + 32 B payload = 48 B = `size(0x28)+8`; the f7supply
first16 hex is **byte-identical across all five files** (only the 32 B payload
varies — fnvs differ: alphabet `FD64FE8173D72E60`, symbolsetumei_eng
`5849AF58ED09690C`, keyeng `BC9F63CC364D1D96`, wordmojitex_eng
`7A502F0A7A9AA3A4`, menutext01_e `BD4DD1C8E5D4569E`, all kind: fnv1a64).
Positive control (shape): `f256_hyouji_a.gvp` 0x210 = 16 B header + 512 B =
256 C16 entries, same parser (docs/p2-logo-e-supply-1.md:31-34 byte map,
:49 manifest row, fnv `0x7818A36ACF96C1EB` kind: fnv1a64).
The `f256/b256` prefix is atlas nomenclature, not entry count — a 16-entry
CLUT is the palette for a 4bpp-indexed atlas (inference, kind: reasoning;
contrast p2-oracle-1.md:66: hyouji 256 C16 entries serve CI8). OPEN O4: atlas
bit-depth of the five localized textures not measured this lane.

**The `0x40000` answer.** `DCStoreRange(palette->data, 0x40000)`
(text_801A5778.cpp:13, TLanguageFontPalette.cpp:29) is NOT a palette-data size:
`palette.data = tmp_buf_use_req("TLanguage")` (TLanguage.cpp:66) returns
`lobby_download_buffer` (BmlResource.cpp:101), which is allocated exactly
0x40000 = 256 KiB via `TQuestVmDownLoadServer::alloc(0x40000)`
(BmlResource.cpp:372). The flush covers the whole shared scratch window; real
supplied palette bytes per file = size−8 = 32. There is **no ARAM sidecar and
no GVM-embedded CLUT leg**: the five inline payloads are the entire era
palette supply; `TextureEnglish.gvm` (108832 B, fnv1a64 `6A29CC5D67ED5493`)
supplies **pixels only** via the LoadPvmFileTls leg (§2 row 8). Era golden for
this parser already verified on host as a verbatim slice:
`find_gvpl_chunk`/`build_synthetic_gvpl`/`supply_clut_era`
(gx_logo_driver.cpp:147-189, GVPL-branch-agnostic walk) — note
`grep -ci gvpl host/bringup/fake_disc/gen_gvr_fixture.py` = 0 hits (zero-hit
control: same-command `grep -ci gvr` = 18 hits; the fixture generates GVR, the
GVPL golden lives in gx_logo_driver.cpp:163-178 / era text above).

## 2. Per-row spec — English set (`TLanguage::load_fonts` default branch)

Order is load_fonts:64-119 verbatim (function @:64 at pin; fontq §1.5's ":65"
is body-off-by-one drift, corrected).

| row | era stmt | cite | host gate |
|---|---|---|---|
| 1 | `palette.data = tmp_buf_use_req("TLanguage")` | TLanguage.cpp:66; strings class_name :143 | owner-slot grammar BmlResource.cpp:97-105; **era hazard disclosed**: busy slot → returns 0 (:104), no NULL guard at caller — host twin must fail loud |
| 2 | `load_palette_tlut("f256_alphabet.gvp", bank 0x48)` | TLanguage.cpp:67, string :144 | §1 chain + `init_and_load_tlut(0x48,…)` TLanguageFontPalette.cpp:36 + **GXDrawDone :37** |
| 3 | `tmp_buf_release("TLanguage")` | TLanguage.cpp:68; release grammar BmlResource.cpp:78-92 | slot freed but rows 4-7 still write through the stale pointer (era quirk — safe only because the window is serially overwritten) |
| 4 | `load_palette_tlut("f256_symbolsetumei_eng.gvp", 0x49)` | :104, string :161 | as row 2, bank 0x49, GXDrawDone (TLanguageFontPalette.cpp:37) |
| 5 | `load_palette_tlut("f128_keyeng.gvp", 2)` | :105, string :151 | bank 2 |
| 6 | `load_palette_tlut("f064_wordmojitex_eng.gvp", 3)` | :106, string :162 | bank 3 |
| 7 | `decode_font_data("b256_menutext01_e.gvp", 0x4B, 0x4C)` | :107, string :153 | TLanguageFontPalette.cpp:12-32: load_palette_tlut→0x4B (raw) + GXDrawDone (:17→:37), in-place invert loop :19-28 (bit15: ^0x7FFF else ^0xFFF\|0x7000), DCStoreRange 0x40000 :29, init_and_load_tlut→0x4C :30, GXDrawDone :31 |
| 8 | `localized_alphabet_list = LoadPvmFileTls("TextureEnglish.gvm")` | :108, string :163 | LoadPvmFileTls leg psoLoadTexture.cpp:108-172: pump_frames :119; size :120; sector-round (108832+0x7FF)/2048*2048 = **110592 = 0x1B000 ≤ 0x40000** (measured, integer law :125-126) ⇒ rides **tmp_buf** path :130 (NOT TQuestVmDownLoadServer::alloc :127); gsSctLoadFile :132; GVMH header :133/:174-184 (field-order verdicts ride p2-logo-e-supply-1.md §S1 map — OPEN O1 on read+bswap double convention, do not re-derive here); texlist `alloc_zeroed_array(1, count*0x2C+8)` :142; dir walk :148-164 (flags&1 ⇒ 0x1C name copy :152); load_gvm_texture_archive :165; buffer release :166-170 |
| 9 | `TWindowSubStatusDisp::begin_render()` | :112 | roster-context call, counted leg |
| 10 | `set_context_texture_palette_bank` ×5: (J→0x48, G→0x4B, E→0x49, F→2, S→3) | :114-118; body GinjaTextureHeader.cpp:30-32 (`texture->tlut_name = bank`) | render-context texture slots get their language bank **every** load_fonts call, all five languages, regardless of active one |

**GXDrawDone placement law (measured count: 6 for the English set)** — rows
2,4,5,6 ×1 (TLanguageFontPalette.cpp:37) + row 7 ×2 (:37+:31). Placement is
immediately after every `GXLoadTlut` (GinjaTextureHeader.cpp:56-60) and is
**functionally load-bearing**: all five loads share ONE tmp_buf window, so the
previous bank's CLUT DMA must drain before the next `move_data` clobbers
palette->data (§1 rows 3-7). Host twin: any drain fence at the same edges
satisfies era semantics (R5) — dropping one is the natural planted canary
(wrong-bank precedent: docs/p2-fontq-1.md §5).

**Load half / free pair / set_language.** Load trigger
`TLobby::update_keyboard_menu` = update_menu_cursor + load_text_resources +
load_fonts (TLobby_80132ED0.cpp:30-34; cursor law :9-21 — payload byte +7,
≥5 clamps to 1; GMS-table caller text_802A1020.cpp:139/:141).
Release `TLobby::free_keyboard_soft_resources` (TLobby_80132ED0.cpp:25-28) =
`free_alphabet_textures` (TLanguage.cpp:47-55: NULL guard, texaddr≠0 →
`release_texture_list`, `safe_free(list)`, NULL) + `free_text_resources`
(:57-62: `TLobby::free_nodes_with_id((uaddr)text_resource)` = walk
`resource_load_task_root.m_down`, match root, `safe_free(file->data)+delete
file` (TLobby_800F8AA8.cpp:1166-1176), then zero globals :59-61). TLUT banks
are NEVER freed — reload overwrites (bank 0x48…0x4C).
`text_resource` supply = `load_text_resource_pair` ("TextEnglish" .pr2+.pr3
encrypted archives, registered via `alloc_named_object`→TRelDataFile node;
TLobby_800F8AA8.cpp:1268-1282/:1290-1299, callers TLanguage.cpp:121-141).
`set_language` (TLanguage.cpp:170-190): same-language early-return 0 (:173-175)
⇒ free pair :177-178 → payload+7 store :180-183 → current_language :185 →
load_text_resources :186 → load_fonts :187 → return 1. Default language =
LANGUAGE_ENGLISH (:192-194).

## 3. Host row flips (re-read verbatim at tip e3964d7)

Quoted controls first: tip `git grep` hit known token
`p8_lobby_free_keyboard_soft` (hg3_walk_seam.cpp:102) before the row sweep.

| host row @e3964d7 | verbatim state | flips at F7? |
|---|---|---|
| hg3_walk_seam.cpp:102 | `P8SLOT(p8_lobby_free_keyboard_soft) /* (d) font/lobby lane — RELEASE */` (pair 2, load half :101 `p8_lobby_update_keyboard_menu(void) { }`) | **YES** — (d) release-half counted → real free pair (§2) |
| hg3_trial_seam.cpp:79 | `P9_LD(2, "ld:kbd.update_menu") P9_RL(2, "rl:kbd.free_soft") /* (d) font lane */` | **YES** — pair-2 both halves |
| gen_ladder8_walk.py:251 (+:250) | `…free_keyboard_soft_resources: R+"lobby_free_keyboard_soft"  # (d) font/lobby lane counted — RELEASE half (fires)` | **YES** — generator wiring marker |
| ladder9_trial_prelude.h:116 | `struct TLanguage { static s32 set_language(s8 language); }; /* S15 tail — COUNTED (font/language lane; fires ONLY on a non-NULL payload — O1 keeps 0) */` | **YES** — stub → real set_language |
| host/link/link.mk:15 | `system/TLanguageFontPalette (+init_and_load_tlut, load_gvpl_palette_file)` projected OUT | **YES (joint F4/F7)** — F4 landed host twins; era TU link completes at F7 |
| ladder9_trial_prelude.h:74 | `TAdScrollWinGC { /* window chain = (c)/(d) font lane — NOT built (card S13); shell ctor counts */ }` | **NO** — F6 (glyph surface), not F7 |
| gx_logo_driver.cpp:144 | cites TLanguageFontPalette.cpp:35-37 as era caller pattern | consistency check only (fontq §3) |

**Row-flip count: 5 F7 (4 exclusive + 1 joint), 1 excluded (F6).**

## 4. Supply dependency map + ordering verdict

F7 needs NO F6. Dependencies at tip state:

- **D1 assets (gitignored drop, path-class only):** 5 `.gvp` (48 B each) +
  `TextureEnglish.gvm` (108832 B) — receipts already landed
  (f7supply-20261128.md rows 5-10). Disc names uppercase-ext except
  `f256_alphabet.gvp`; era loader strings stay lowercase verbatim
  (TLanguage.cpp:144-163) — FS is case-agnostic integrator-verified; our
  resolver must not normalize. Plus `.pr2/.pr3` text pairs (OPEN O3: identity
  check vs the curated 5+5 subset inventory, fontq §2).
- **D2 tmp_buf window:** ≥0x40000 scratch + owner-slot grammar (§2 rows/legs;
  era supply BmlResource.cpp:372). Host today: font_test.cpp:385 has only a
  test-local `mem_alloc_h` shim (measured: sole `mem_alloc` def-class hit in
  host/bringup+host/gx at e3964d7) ⇒ no era-shaped window/owner-slot yet.
- **D3 heap:** every F7 mint bottoms in xmalloc→global_allocator→
  OSAllocFromHeap — load_disc_file sector buffers (2048 B per .gvp, measured
  by file+0x7FF law), texlist `alloc_zeroed_array` (LoadPvmFileTls:142),
  `safe_free`×2 + `delete TRelDataFile` free pair — that is **exactly the
  HG3-284 §9 S1-S4 chain** (docs/p2-hg3-284prep-1.md §9 @579-674: era chain
  fully mapped; host OSAlloc port linked bringup.mk:558; gap = four
  mechanical steps, "landing belongs to the build seat").
- **D4 GVPL parse twin:** ALREADY LANDED golden (gx_logo_driver.cpp:147-189
  verbatim chain + wrong-bank canary precedent P2-FONT-B receipt @b2087c1
  ancestor f05f7ce) — F7 reuses, doesn't rebuild.
- **D5 disc-FS:** load_disc_file GSL-first/else-loose resolver — F4 landed
  era-verbatim `find_gsl_entry` + fake_disc fixture grammar (P2-FONT-B
  receipt); F7's six file legs ride it unchanged.

**Ordering verdict: YES — F7 requires HG3-284 §9 S1-S4 heap supply landed
first (D3), and the tmp_buf owner-slot supply (D2) as its precondition; asset
drop (D1) is mechanical in the same seat visit; GVPL parse (D4) and resolver
(D5) are already satisfied at tip.** F7 runtime position is GMS pair-2 forward
walk (gen_ladder8_walk.py:250; era call-site text_802A1020.cpp:139) ⇒ after
boot spine, consistent with the card framing; nothing in load_fonts/set_language
depends on the F6 glyph surface.

## 5. OPEN (build seat decides, each named)

- O1 GVMH read-order semantics — defer to p2-logo-e-supply-1.md §S1; pin
  TextureEnglish.gvm `count` from header at extract-receipt time.
- O2 localized_alphabet_list texture count/names (dir walk :148-164) — needed
  before F8 consumers.
- O3 TextEnglish.pr2/.pr3 identity in the curated subset (fontq §2 counts).
- O4 atlas bit-depth of the five fonts (16-entry CLUT ⇒ CI4 inference).
- O5 tmp_buf NULL-return hazard (§2 row 1) — host twin fail-loud vs era
  silent: disclose either way.

## Method / honesty

Zero builds, zero make, zero driver/preview launches, zero asset bytes, zero
disc-path prints; submodule clean+detached @6b38b53837 pre/post verified
(`git status --short` empty, `git rev-parse HEAD` match, this-lane reads only
via `git show`/`git grep` at the pin). pso-metal read committed @e3964d7
throughout; FONT-C files excluded from every sweep (grep pathsets named per
call). All counts (6 GXDrawDone, 5/1 rows, 5 fnvs, 110592 B, 32 B payload,
0x40000) measured this session from the cited committed text; no number is
carried from card memory alone. Every claim above is era-cited file:line at
the pin, host-cited at tip, or marked OPEN/inference with kind label.
