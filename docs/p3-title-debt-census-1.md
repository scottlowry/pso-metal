# P3-TITLE-DEBT-CENSUS-1 — title-screen executable units at held pin 8369a016f (2026-12-02)

Zero-build census (mining only). Submodule `external/pso-decomp` READ-ONLY, era cites are
`git show 8369a016f:<path>` object-level reads, this turn; checkout + gitlink untouched; pso-decomp
gets ZERO writes/commits/staged content. Scope: title/landing/boot-menu-semantics units named by the
task + the shared title helper; no builds, no launches, no disc reads, disc paths never printed.
Discipline: own-path add exactly this one file, explicit pathspec, no -A, no amend, no push; sibling
dirty trio (gx_menu_dl.h / gx_menu_driver.cpp / preview.sh) and staged docs/p3-bkt6a-arm-1.md are live-lane
state — never read, never staged, never touched; index left clean at lane end.

## 0. Scope and method

Units censused (split-path / name carries title/landing/boot-menu semantics, or is the shared title helper):

| # | TU (splits.txt path) | .text @8369a016f | fns | named | sub_/fn_ placeholders |
|---|---|---|---|---|---|
| 1 | pso/ui/frontend/TTitleScene.cpp | 0x80336054–0x80336874 (2080B) | 22 | 22 | 0 |
| 2 | pso/ui/frontend/TTitleBackground.cpp | 0x80336874–0x80336E6C (1528B) | 12 | 12 | 0 |
| 3 | pso/ui/frontend/TitleBackground.cpp (shared 8-quad helper) | 0x8001C388–0x8001C5E8 (608B) | 3 | 3 | 0 |
| 4 | pso/ui/TTitleMenu.cpp | 0x80335918–0x80335E7C (1380B) | 11 | 11 | 0 |
| 5 | pso/ui/TitleTextures.cpp (holds TTitleLogo — renamed from TUnk_804EE470) | 0x80335E7C–0x80336054 (472B) | 10 | 10 | 0 |
| 6 | pso/ui/TLogo.cpp | 0x8013F264–0x8013F810 (1452B) | 14 | 14 | 0 |
| 7 | pso/ui/frontend/TAdADXlogo.cpp | 0x80019848–0x80019A68 (544B) | 10 | 10 | 0 |
| 8 | pso/ui/frontend/TAdSEGAlogo.cpp | 0x8001BF4C–0x8001C1C4 (632B) | 9 | 9 | 0 |
| 9 | pso/ui/frontend/TAdSoniclogo.cpp | 0x8001C1C4–0x8001C388 (452B) | 7 | 7 | 0 |
| 10 | pso/ui/frontend/TitleMenuText.cpp | 0x802A0A30–0x802A0A60 (48B) | 1 | 1 | 0 |
| 11 | pso/ui/frontend/TAdTitleGC.cpp | 0x802A0A60–0x802A1020 (1472B) | 10 | 10 | 0 |
| 12 | pso/ui/frontend/TAdTitleTexGC.cpp | 0x802A4D74–0x802A5208 (1172B) | 9 | 9 | 0 |
| 13 | pso/ui/keyboard/SystemBootInit.cpp | 0x8000F764–0x8000FE54 (1776B) | 27 | 27 | 0 |
| 14 | pso/system/MainPhaseCheck.cpp | 0x8000F740–0x8000F764 (36B) | 1 | 1 | 0 |
| 15 | os/OSReboot.c | 0x80373938–0x80373B44 (524B) | 3 | 3 | 0 |
| 16 | gba/GBAJoyBoot.c | 0x804329CC–0x80433890 (3780B) | 11 | 2 | 9 |
| 17 | pso/ui/frontend/OpeningMovie.cpp | 0x802A1020–0x802A1440 (1056B) | 12 | 12 | 0 |
| 18 | pso/ui/frontend/EndingSequence.cpp | 0x803075EC–0x80307B70 (1412B) | 16 | 16 | 0 |
| 19 | pso/ui/frontend/TAdBackGC.cpp | 0x8029A6EC–0x8029A97C (656B) | 7 | 7 | 0 |
| 20 | pso/ui/frontend/TAdBackTxtGC.cpp | 0x8029BA3C–0x8029BCB4 (632B) | 7 | 7 | 0 |
| 21 | pso/ui/frontend/TAdSystemFileCheckGC.cpp | 0x8036DE10–0x8036EF0C (4348B) | 35 | 35 | 0 |
| 22 | pso/ui/frontend/TAdEp3Exist.cpp | 0x8036EF84–0x8036F4DC (1368B) | 10 | 10 | 0 |

Core title/logo units = rows 1–12; boot/landing/system-file-check semantics = rows 13–22.

**Totals: 247 functions, 238 named (96.4%), 9 sub_/fn_ placeholders, 23 named-but-empty stubs (≤4B), 27428B of .text.**
The only 9 placeholders live in ONE unit: `gba/GBAJoyBoot.c` (boot-time GBA link code, not title render).
Every title-screen unit (rows 1–12) is 100% named at the pin.

Method: splits.txt ranges + symbols.txt `type:function` rows at the pin; a symbol counts as
"placeholder" if its name is a `F\d`/`__GBAX\d`/`fn_`/`sub_`-shaped name rather than a semantic name.
`__GBAX01` is kept in the matched column (extern-visible entry, GBAKey.c caller); `GBAJoyBootAsync`
likewise. Placeholder seats ranked by size within GBAJoyBoot.c:

| seat | size | evidence class (one grep-level hint) |
|---|---|---|
| F31 | 0x498 | caller: self-registered write-completion callback (`ret = GBAWriteAsync(chan, bootInfo->writebuf, bootInfo->status, F31)` inside F31's own loop); first line `if (ret == GBA_READY) { if (bootInfo->firstXfer != FALSE) {` — boot-info first-Xfer guard |
| __GBAX01 | 0x1DC | caller: external TU (GBAKey.c:97 `__GBAX01(chan, 0);`); defined at line 148, not called in-TU — extern entry of the boot-info state machine; first line `if (ret == GBA_READY) { bootInfo->keyA = gba->param->keyA; ...` — keyA/keyB handshake + writebuf pack |
| F33 | 0x174 | caller: registered by F31 as read-completion (`ret = GBAReadAsync(chan, bootInfo->readbuf, bootInfo->status, F33)`); first line `if (ret == GBA_READY) { for (bootInfo->i = 33; bootInfo->i < 36; bootInfo->i++) {` — dummyWord[33..35] check |
| F35 | 0x15C | caller: self-registered by F33 (`ret = GBAGetStatusAsync(chan, bootInfo->status, F35)`); first line `if (ret == GBA_READY) { if (OSSecondsToTicks(10) <= OSGetTick() - bootInfo->start) {` — 10s timeout check |
| F37 | 0xFC | caller: registered by F35 (`ret = GBAReadAsync(chan, bootInfo->readbuf, bootInfo->status, F37)`); first line `if (ret == GBA_READY) { if ((bootInfo->readbuf[3] ^ (bootInfo->initialCode >> 24) ...` — readbuf vs initialCode check |
| F25 | 0xD0 | caller: registered by F23 (`ret = GBAResetAsync(chan, bootInfo->status, F25)`); first line `if (ret == GBA_READY && *bootInfo->status != D54[37]) {` — status byte check |
| F27 | 0xD0 | caller: registered by F25 (`ret = GBAGetStatusAsync(chan, bootInfo->status, F27)`); first line `if (ret == GBA_READY && *bootInfo->status != D54[0]) {` — status byte check |
| F23 | 0xA8 | caller: registered by GBAJoyBootAsync (`ret = GBAGetStatusAsync(chan, bootInfo->status, F23)`); first line `if (ret != GBA_READY || (ret = GBAResetAsync(chan, bootInfo->status, F25)) != GBA_READY) {` — chain entry |
| F29 | 0x80 | caller: registered by F27 (`ret = GBAReadAsync(chan, bootInfo->readbuf, bootInfo->status, F29)`); first line `if (ret == GBA_READY) { __GBAX02(chan, bootInfo->readbuf); }` — external decode call |
| F39 | 0x80 | caller: registered by F37 (`ret = GBAWriteAsync(chan, bootInfo->readbuf, bootInfo->status, F39)`); first line `if (ret == GBA_READY) { *bootInfo->status = 0; }` — status clear |

Inline helpers (F72/F95/F104) are `static inline` — not separate seats in symbols.txt; no per-seat evidence needed.

Evidence-class note: every one of the 9 F-seats is a **caller-shaped** seat (static chain callback whose
first line guards the `ret`/`status`/`bootInfo` fields of the boot-info state machine). No vtable-slot or
string-literal evidence class is available for them without a deep mining pass; nothing in the seat list
shows a string literal or a vtable slot. Honest per-seat class: **caller (static callback)**.

## 1. Stub seats (named, ≤4B empty bodies) — secondary placeholder class

Named but 4-byte bodies, ranked by unit: TAdSystemFileCheckGC (4: enter_state_6/7/8/9) · TitleTextures/TTitleLogo (3: run_task, free_title_texture_resources, load_title_texture_resources) · TTitleBackground (3: free_lobby_global_flags, free/load_title_background_resources) · TTitleMenu (2: free/load_title_menu_resources) · TTitleScene (2: render__11TTitleSceneFv, title_choice_stub) · OpeningMovie (2: render, run_task) · EndingSequence (2: render, run_task) · TTitleScene (1 more: lobby_server_choice_stub — 0x8, 2-line) · TLogo (1: render) · TAdADXlogo (1: free_adx_logo_texture) · TAdSoniclogo (1: free_sonic_logo_texture) · SystemBootInit (1: update__16TKeyBoardControlFv) · TAdBackGC (1: run_task) · TAdTitleGC (0) · TAdTitleTexGC (0) · TitleMenuText (0) · OSReboot (0) · GBAJoyBoot (0).

These are the genuinely "unfinished-feeling" named seats: they carry real names and are 4B no-ops
(resource register/free no-ops are era-intentional stubs, not gaps).

## 2. Cross-check — what the port already named (cite only, no re-derivation)

Recent port docs (git log --format=%s, cite by commit):

- p3-t5-census-1 (05aecc9): TTitleScene::render EMPTY; 3 ctor children drive (TTitleBackground, TTitleMenu, TTitleLogo); TTitleMenu 3-state machine (F2 start mask8||kbd4, F4 cursor repeat delay6/period1 + confirm state=2); F5 dispatch_title_choice; F6-F8 32-frame TScreenFadeOut alpha+=8 + teardown flags|=4; F9 pmf table cursor→mode store (0x15/5/3; cursor3 = only phase hop MAIN_PHASE_MODEM_CHECK); F10 create_mode_scene mints (episode select = TAdSelectGameModeGC case5, char select case6). **[post-v5] TUnk_804EE470 → TTitleLogo**; _8023E7A8 split into GC.cpp/_Scenes.cpp.
- p3-t4-presheet-1 (2ffdbbd): TTitleScene::render empty; TTitleBackground::render 4-pass law (tiles tex13-20/tex3-10, pulse tex 0xC frame%300∈[150,170], rings tex11/12 5 rotated quads); TTitleMenu::render state0 record 0xA flags 0x22; sin_table_lookup 1/65536-turn, 182.04445≈65536/360 → period exactly 120 frames; PRESS START LIST-B typed (193,338)-(449,370) uv 0..255×0..31 texid0 z=0xC1200000; menu rows 0xB-0xE all texid 0; draw_screen_sprite walk flags law incl 0x20→begin_screen_draw; TTitleScene::render empty :287 → **TTitleScene/TTitleMenu/TTitleBackground** named; title_texture_list/title_sprite_frames/lobby_record_table/title_texture_entries/title_texture_filename_table/title_background_tiles cited as the byte-body ranges (SG-1 verified byte-for-byte).
- p3-t45-consolidate-1 (3818bf5): T4 brief 2d1398b + ps2 718b545 SEAT-READY YES + E4 fold c797bc0; T5 brief 9e937b8 + presheet 9e752df + E3 de04cca; N=121 protocol receipt-check.
- p3-t4-arm-1 (b8ff685) / p3-t5-arm-1 (08a9ab2): T4 fires at T2+T3 landing; T5 fires at T4 landing; T4 supplies GX_TITLE_SYNTHETIC; T5 receipt pins k4 11/12.
- p3-t4synth-arm-1 (69857c5): synth-only vs bytes-gated leg map; GX_TITLE_* env grammar; T4 supplies title_synth; queue after T6a before T5.
- p3-t45-intake-1 (bfa03cd): needle-by-needle freshness; SG-1 re-anchor @tip ranges; synth-epi check GX_EPI_* vs GX_TITLE_*; T4+5 = 5, T4b = 13, T5 = 14-15 (terminal k4 12-14).
- p3-t45-postland-1 (23b251a) / p3-t45-errata-1 (c253a39) / p3-t45-sweep2-1 (b34052a) / p3-t45-post-land-recheck-1 (593bc64): post-landing convictions; SG-1 byte-for-byte CONFIRMED at pin; synth pair fnv 0xFC1F1EB79CB71A66 CONFIRMED; Title_eng 0 CONFIRMED (stop-9 synth-only); k4 0-to-11/12 NOT-YET-LANDED; menu preview 14/14 post-E2 (R-c unlanded).
- p3-title-census-1 (pre-v5): TTitleScene anatomy (logic + children); TTitleLogo/overlay class-at-pin = TUnk_804EE470; TTitleMenu::render + input; TTitleBackground::render + rings; title_texture_entries/lobby_record_table/title_sprite_frames; `initialize_lobby_title_scene` loads title art; TTitleScene mints TTitleBackground + TTitleMenu + TUnk_804EE470 overlay + BGM title.adx + view override + 3 particle controllers + TScreenFadeIn + TItemReverseTechCtrl.
- p3-t4synth-arm-1/p3-t45-intake-1/p3-t5-census-1 collectively name: **TTitleScene, TTitleMenu, TTitleBackground, TTitleLogo (overlay), TAdMultiChgGameModeGC (trial/title chain), TTitleLogo's TU = TitleTextures.cpp**; byte-tables: title_texture_entries[21], title_sprite_frames[46], lobby_record_table[46], title_texture_filename_table, title_background_tiles[8].

No port doc names any unit in the title family beyond those; nothing in the port names GBAJoyBoot's F-chain, and nothing names TTitleLogo's ctor/dtor internals (TTitleScene :336-382 is the only port-cited anatomy for the overlay class).

## 3. Bottom line

**Title-screen decomp supply at 8369a016f is already thin as a naming-wave candidate.** Every title-screen unit (rows 1–12, the actual title chain) is 100% named — zero `sub_`/`fn_` placeholders, zero stub seats above 4B. The one real naming-wave-shaped seat in the whole title/boot family is **GBAJoyBoot.c's static chain-callback F-chain** — 9 placeholder-named seats, 2 named (`GBAJoyBootAsync`, `__GBAX01`), 3780B of .text — and that is boot-time GBA link code, not title-screen render. The 23 named-but-4B no-op stubs in the title family are era-intentional (resource register/free no-ops, empty render/run_task bodies), not unfinished seats.

Verdict: **DO NOT dispatch a title-screen naming-wave seat.** The remaining title-family supply is the GBAJoyBoot F-chain (F23/F25/F27/F29/F31/F33/F35/F37/F39 + inline F72/F95/F104) if a boot-adjacent naming wave is ever wanted — and that is a boot-time GBA-link wave, not a title wave. The port's T4/T5 lane (synth pair + Title_eng supply + k4 receipt + GX_TITLE_SYNTHETIC) is the live title-family work; it is gated on T2/T3/R-c/BK/T6a landings and is NOT a naming problem.

## 4. Honest gaps / limits of this census

- Placeholder counting is by name shape, not by build — zero-build, no build attempted; `sub_`/`fn_`-shaped names in symbols.txt are the only placeholder signal available offline.
- Evidence-class hints are one grep-level line per seat, per the task's "without deep mining" constraint; no vtable/string-literal evidence was chased.
- `__GBAX02` (0xE4, external, called by F29) lives in GBAKey.c and is NOT censused here; no placeholder-class hints for it.
- The 4B stub seats are named-by-era, not gaps; they are listed so a naming wave does not re-derive them.
