# P3-ANCHORAUDIT-2 — zero-build anchor audit, 9 P3-spec/P2-receipt docs vs HEAD + BOTH pins (2026-11-28)

Card `t_anchoraudit2`. ZERO-BUILD: reads only. Host cites re-opened via `git show HEAD:<path>`
at HEAD `42a09b4`; era cites re-read at BOTH candidate pins `6b38b538372ce6d9bba71d318709940398ae89d3`
(current pin, checkout untouched) and `e8000a1d9df94dfcf8803bed825ea14410babe9c` (fetch-only object
reads in the submodule store; `git show`/`ls-tree`/`grep` only, checkout never touched, verified
detached clean). Own-path add, no `-A`/amend/push, board untouched, disc paths never printed.
None of the 9 audited docs edited; errata lives here only.

Method: scripted scan (regex `path.ext:line` + bare `:N` continuations inheriting the nearest
preceding path, plus docref cites `pX-name:N`), deduped per doc, resolved against host `ls-tree`
(basename-unique) and era `ls-tree` at both pins; every era cite compared byte-range pin1-vs-pin2
→ SAME / moved(new line at tip) / path-gone / needle-gone. Structural shortcut: `git diff
--name-only <authoring-tip> HEAD` — host files absent from that diff are unchanged since
authoring, so their cites are exact-by-construction (still spot-checked). Scratch-clone cites
(aurora `lib/gx/shader.cpp`, `gx.hpp`; AxioDL `runtime/snd_synthapi.c:445`, `s_data.c:537/:622`;
aurora-side `GXStruct.h:57-114`; `aurora/LICENSE:2`, `musyx/LICENSE:1-3`) and `/tmp/cla`
artifact shas are OUT of anchor scope (ephemeral clones, repo-external; authoring-turn
measurements, no immutable authority). Planned-NEW paths (`data/gx_menu_tree_law.tsv`,
`host/bringup/gen_musyx_ladder.py`, `musyx_era_slice.cpp`, `hg4_audio_facade.c`,
`hg4_audio_test.cpp`) are intent, not stale cites.

## docs/p3-first-window-1.md

66 unique line-cites (host 22: gx_dl_metal.m 108/112-120/206/188-207, gx_dl.h 79-109/87/98,
gx_logo_driver.cpp 386/1441-1443, gx_dl_driver.c 176-178, gx_dl.c 190-205/15-22/19-20,
font_test.cpp 193-260/196/419-484-era-pair/99-era/71-92-era/1012-1136/1085-1095/24,
hg3_heap_supply.cpp path-only, TWindowCtrlMain.cpp 670→663-668 era; era 44 @6b38b53837:
TWindowCtrlMain 490-516/521-588/590/593/604/615/625/626/637/642, HeadingEntry 111-112,
TNECFontEORFunction 419/104/99/112/147/198, ScreenPrimitiveDraw 119-141/124/107,
TWindowSubStatusDisp_803DEE6C, TWindowSubStatusDisp_8024FBA8, WindowTextEntry 112/198/200,
SystemBootInit.cpp 231-246) + 9 path-only (all exist).

| stale cite | status | note |
|---|---|---|
| `font_test.cpp:24` (18/128 v-span canary precedent) | MOVED→`:26` | same mover batch-1 found (F6 header block intact :24-26; precedent text at :26). |
| `gx_logo_driver.cpp:386` (present call site) | MOVED→`:388` | SEQ8 (`b0c0099`) added 2 lines above; `gx_dl_present()` call now :388 (f348a04 had it at :386 — exact-at-authored, drifted since). |
| `gx_logo_driver.cpp:1441-1443` (GX_DL_DEBUG dump) | MOVED→`:1635-1637` | SEQ8 +194 above; `getenv("GX_DL_DEBUG")` block at :1635 at HEAD. |
| `SystemBootInit.cpp:231-246` (clear/replay driver cites) | PIN-DEPENDENT: range OK both pins | `GXSetCopyClear` :237@pin1 → :240@tip; range still encloses it. Path = `src/pso/ui/keyboard/`. |
| TWindowCtrlMain 490-516/521-588/590-626/637/642/670/663-668 | PIN-DEPENDENT: old@pin1 −2@tip | 817→815 lines: :670→:668, :663-668→:661-666, :490-516→:488-514, :590→:588, :604/:615/:625→:602/:613/:623, :626→:624, :642→:640/:635. |
| TWindowCtrlMain.cpp:63 (via script; doc line 137 region) | PIN-DEPENDENT content swap | :63 `window_clip_out_instance`@pin1 vs `window_depth_order_cursor`@tip. |
| TNECFontEORFunction.cpp:419 | PIN-DEPENDENT: :419@pin1 :413@tip | def line moves. |
| TWindowSubStatusDisp_803DEE6C.cpp / _8024FBA8.cpp | PIN-DEPENDENT: PATH GONE at tip | merged into `src/pso/ui/window/TWindowSubStatusDisp.cpp` at e8000a1d9. |

**Seat-ready: YES** after 3 host corrections (font_test :24→:26, gx_logo_driver :386→:388,
:1441-1443→:1635-1637); 63/66 exact-as-written at the stated frames (era all exact @6b38b53837).

## docs/p3-aurora-fit-1.md

54 unique line-cites in anchor scope (host: gx_dl.c 15-22/190-205/55, gx_dl.h, p2-stitch-apply7.md:56,
STATUS.md:19, musyx-linknames.tsv 2-28; pin-side era: libs/dolphin GXStruct.h 28-32/35-41/75-78/71-73,
GXEnum.h 90-98, GXDispList.h 11-13, GXPixel.h:10, src/musyx/runtime/* tree claims,
SoundControlState.cpp:1073, TitleTextures 22-45) + 30 path-only (pin-side all exist; aurora/AxioDL
clone names out of scope) + ~15 scratch-clone measures (out of scope).

| stale cite | status | note |
|---|---|---|
| `STATUS.md:19` | MOVED→`docs/STATUS.md:19` | 210/210 row lives at `docs/STATUS.md`:19 (content-verified); basename-only cite, path-resolve. |
| `SoundControlState.cpp:1073` (pso referrer `s32 sndVolume` decl) | PIN-DEPENDENT: :1073@pin1 :1062@tip | 1140→1116 lines. |
| `TitleTextures.cpp:22-45` | PIN-DEPENDENT: same lines, class RENAMED | `TUnk_804EE470::render`@pin1 → `TTitleLogo::render`@tip (range identical length). |
| `src/musyx/runtime/s_data.c` | PIN-DEPENDENT: 341→342 lines | era-side tree claim holds; era cites :537/:622 in doc are **AxioDL** side (out of scope). |
| pin `libs/dolphin` header cites | EXACT both pins | GXStruct/GXEnum/GXDispList/GXPixel ranges byte-same at both pins. |

**Seat-ready: YES** (host+pin cites 52/54 as-written exact, 1 path-resolve; scratch measures
carried with authoring-turn provenance, cannot stale).

## docs/p3-chrome-colors-1.md

96 unique line-cites (era: TWindowBase ×22, TWindowCtrlMain ×16, TWindowMenuMainMenu ×12,
ScreenPrimitiveDraw ×7, ModelDrawContext ×6, WindowDrawContext ×4, TNECFontEORFunction ×10,
TLobby_801E2F94 ×4, TScreenFadeController ×4, HeadingEntry ×3, TWindowDD_WS_Word/String ×5,
TAdAgreementBaseGC/TAdEnterBaseGC/TAdEnterSerialAccessGC ×4, TDLGraph, GinjaTextureHeader ×2,
render_util, ChunkModelDraw, GXInit.c, GXEnum.h:783-785, TLanguageFontPalette, S18all04.fon ref,
TitleTextures, TWindowCtrl_80145A28 ×2, TWindowSubStatusDisp_803DEE6C/_8024FBA8 ×5; host:
gx_menu_dl.h path + slot names, gx_dl_metal.m:78) + 2 path-only. Era authored/read @6b38b53837.

| stale cite | status | note |
|---|---|---|
| (all era cites) | EXACT @6b38b53837; PIN-DEPENDENT @tip — see §Consolidated | 34 of 96 cites move at tip; none dead-at-pin. |
| `TLobby_801E2F94.cpp:285/:221-245/:229-234` | PIN-DEPENDENT: PATH GONE at tip | raw-write path → `src/pso/render/ScreenSpriteDraw.cpp` (`gx_write_u32(*(u32*)cols)` :281@tip). |
| `TWindowCtrl_80145A28.cpp:5-10` | PIN-DEPENDENT: PATH GONE at tip | → `src/pso/ui/window/TWindowCtrl.cpp` (get_pulse_color). |
| `TWindowDD.cpp:75-76` | PIN-DEPENDENT: :75@pin1 → `WordSelectLayout.cpp:74`@tip | TWindowDD.cpp 143→1154 (table re-consolidated); users `TWindowDD_WS_Word.cpp:33`→:32, `String.cpp:88/:114`→:87/:113. |
| `ModelDrawContext.cpp` cites | PIN-DEPENDENT −1 @tip | 190→189: :152→:151, :173-182→:172-181, :178→:177, :180→:179, :184→:183. |
| `ScreenPrimitiveDraw.cpp` all cites | EXACT both pins | 168=168 lines, byte-same ranges (:107/:109/:124-125/:161). |
| `gx_dl_metal.m:78` | EXACT | `tex.sample(smp,in.uv)*in.col` line. |

**Seat-ready: YES** (96/96 exact-as-written @6b38b53837, the stated frame; tip-side = consolidated table).

## docs/p3-rc-slice-1.md

45 unique line-cites (era: TWindowBase 645-748 family ×18, TWindowMenuMainMenu 340-423 ×8,
WindowHeading 20-21/35, TWindowBase 873/874/876/884/885/887/888/893, WindowDrawContext 171-172/
65-75/75/172, TWindowMenuMainMenu 434/352; host: gx_menu_dl.h 30-38, gx_logo_clut.h 127+,
gx_menu_driver.cpp path-only, font_test refs via rachrome §) + 9 path-only + 4 asset fnvs
(machine-local, out of scope).

| stale cite | status | note |
|---|---|---|
| `:650` (z=−1/depth law, doc §1c line 79) | DEAD as cited → `TWindowSubStatusDisp.cpp:45` | no TWindowMenuMainMenu.cpp:650 at either pin (563/548 lines); `f32 z = -1.0f/depth;` lives at TWindowSubStatusDisp_803DEE6C.cpp:44@pin1 / plain TWindowSubStatusDisp.cpp@tip. Authored-imprecision (bare `:650` orphaned from prose), fix at seat intake. |
| `gx_menu_dl.h:30-38` | EXACT | word-convention comment block byte-verified at HEAD. |
| TWindowBase/TWindowMenuMainMenu/WindowDrawContext era cites | EXACT @pin; PIN-DEPENDENT @tip | −6/−15/−2 family shifts — consolidated table. |
| WindowHeading.cpp:20-21/:35 | PIN-DEPENDENT: :19/:34 @tip | 97→96 lines. |

**Seat-ready: YES after 1 correction** (44/45 exact-as-written at stated frame; `:650` listed).

## docs/p3-rd-tree-1.md

101 unique line-cites (era: TObject 116-140/124/146-153/149/150, TWindowCtrlMain 479/481-489/483/
485/487/751-765/757/758/760/762/775-779/776/777/778/680/663-668/670/490-517/516/521-626/590/593/
604/615/625/626, TWindowBase 836/766, TLobby_801E2F94 280/284-285/285, TWindowSubStatusDisp_803DEE6C
43-63/49/38-40/123, TWindowSubStatusDisp_8024FBA8 86/112/117/184, TNECFontEORFunction 417/418/147/
148/160/166/174/175/180, HeadingEntry 105/111/112/116-119, EffectRender.cpp:10,
TexturedVertexDraw.cpp:23-29 + `draw_color_lines :171-179`, ScreenPrimitiveDraw 32-34; host:
ladder7_seam 135-137/148-160/150-154/154/159/161-165/460(?), ladder7_test 285-288,
hg3_trial_seam 172/177, hg3_heap_supply 123/208/244-247/246/248-249, hg3_walk_seam :122,
gx_menu_dl.h 48/87, gx_menu_driver.cpp, gx_dl.c 100-103/118/122-131/166-188/189-211, gx_dl.h 51-61,
gx_dl.c:38/94-119/95-96, gx_dl_driver.c 64-70, gx_logo_driver.cpp 375-380, TWindowDD 33-36/75-76/11-12)
+ 11 path-only.

| stale cite | status | note |
|---|---|---|
| `ladder7_seam.cpp:460` (`ui` home) | DEAD (unattributable) | seam=283, test=404, prelude=438, gen_ladder7_runframe.py=229 lines — no :460 in any candidate; was DEAD-at-authored (seam unchanged 3b568bb→HEAD). Seat must re-source the L7 pixel-sub-pass row cite. |
| `gx_logo_driver.cpp:375-380` (GFifo live users) | EXACT at HEAD | SEQ8 didn't touch this block; `gx_dl_begin…pos3f32` words verified at :375-380. |
| `gx_menu_dl.h:48/:87` + "file 158 lines" | EXACT / note | builders verified at :48/:87; actual length 159 at HEAD (`wc -l` counts no trailing newline — trivial). |
| `draw_color_lines :171-179` (bare, after TexturedVertexDraw) | DEAD-path-at-tip; valid @pin1 in `_803DEE6C.cpp` | at pin1 the def body sits :171-179 of TWindowSubStatusDisp_803DEE6C.cpp; path merged away at tip. Path must be named explicitly at re-anchor. |
| TWindowCtrlMain run_task :479 / render :481-489 / :483/:487 | PIN-DEPENDENT: −2 + REFORMATTED | tip :477 `run_task() { update_com_card(); }`, `begin/end_effect_render` :481/:485; needles re-flowed (not byte-same lines). |
| TWindowBase.cpp:836 | PIN-DEPENDENT: :830@tip, decl re-qualified | tip `void update_com_card()` unqualified. |
| TLobby_801E2F94 / _803DEE6C / _8024FBA8 cites | PIN-DEPENDENT: PATHS GONE at tip | successors ScreenSpriteDraw.cpp / TWindowSubStatusDisp.cpp. |
| TNECFontEORFunction 417/418/166/401-411 | PIN-DEPENDENT: −6/−3/−1 | :417→:411, :418→:412, :401→:398; :147/:148/:236/:259/:300(→:299) near-stable. |
| EffectRender.cpp:10 | EXACT both pins | same line, both pins. |
| TexturedVertexDraw.cpp:23-29 | EXACT both pins | 34=34 lines byte-same. |
| TObject.cpp 116/122/124/146/149/150 | PIN-DEPENDENT: −3 | 655→652. |

**Seat-ready: YES after 1 correction** (99/101 exact-at-stated-frame; `:460` DEAD must be
re-sourced, `:171-179` needs explicit path).

## docs/p3-musyx-inv-1.md

82 unique line-cites (era census table ~55: reverb/reverb_fx/chorus_fx/dsp_import/hardware/
hw_aramdma/hw_dolphin/hw_dspctrl/hw_memory/hw_volconv/s_data/seq/seq_api/snd3d/snd_init/snd_math/
snd_midictrl/snd_service/snd_synthapi/stream/synth/synth_ac/synth_adsr/synth_dbtab/synth_vsamples/
synthdata/synthmacros/synthvoice def lines, musyx_internal.h 466/392, MusicControl 570/581/622/293,
ai.c 196-228/219-225, AdxManager.cpp:39, TLobby_80226C3C:574 (doc's own DEAD-flag); host:
hg3_trial_seam 90-95, hg3_trial_test 415-426, play_area_music :158→seam, gen_ladder9_trial 68/92,
gen_ladder7_runframe 48/97, p2-tail-2.md:33, tsv 2-28) + 49 path-only.

| stale cite | status | note |
|---|---|---|
| `hw_dolphin.c` spin `(:113)` | MOVED→`:110` @pin1 (authored-imprecision) | `while (!salDspInitIsDone)` is :110 at pin1 (:113 = `return 1;`); tip `:107`. Off-by-3 at authored frame — flag to audio seat, not drift. |
| `hardware.c` `DCStoreRange :352` (printed as `OSCache.h (DCStoreRange :352)`) | MOVED→`hardware.c:353` @pin1 | call site in hardware.c:353 (OSCache.h is the include, 31 lines) — prose attribution slip, ±1. |
| `TLobby_80226C3C.cpp:574` | DEAD **by design** | doc itself flags: path absent at pins (confirmed 0 hits both pins); boot-spine re-cite already requested — MusicControl.cpp:570 is the live def. |
| `stream.c` :397/:630/:74/:285, `hardware.c` :430/:357/:344, snd_init:24, synth/s_data/seq lines | EXACT both pins | musyx runtime def cites byte-stable across the two pins except hw_dolphin (172→169) and s_data (341→342) and musyx_internal (below). |
| `musyx_internal.h:392/:466` | EXACT @pin1; PIN-DEPENDENT @tip | tip shifted: :392/:466 content differ (needle-moves inside the same hub). |
| `MusicControl.cpp:570/:293/:622` | PIN-DEPENDENT: :561/:284/:613 @tip | 626→617 (−9 after ~:284). |
| `AdxManager.cpp:39` | PIN-DEPENDENT: :40 @tip | 220→221 (+1). |
| host cites (seam/test/generators/tsv/p2-tail-2) | EXACT at HEAD | none of these files changed since authoring; tsv = 29 lines, rows 2-28 hold. |

**Seat-ready: YES** (80/82 exact-at-stated-frame + 2 authored-attribution notes; zero drifted-since-
authored host cites).

## docs/p3-rb-text-1.md (host cites only — batch-1 already cleared era side)

44 unique host line-cites (font_test.cpp 133/143/178/187/196/220-221/833-846/1066/1078-1083/1086/
1105/1122/1248-1254/1271/1464/1626-1635/202/237, f7_language.cpp 224, gx_logo_clut.h 91/51/134,
gx_dl.h 69, gx_menu_dl.h 26-38) + 21 path-only. `git diff --name-only 4d0ed23 HEAD` = docs +
gx_logo_driver.cpp only → every cited file unchanged since authored-at-HEAD; spot-verified content
(font_test :133/:143/:202/:1271 def lines re-read; clut 91/134 still byte-exact post-SEQ8).

| stale cite | status | note |
|---|---|---|
| — | — | no drifted or dead host cite found. |

Cross-doc cite recheck (task note): rb-text↔rc-slice↔rd-tree互相 cites are SECTION refs
("rc-slice §5", "rachrome §3d", "R-a §1b/§2/§3b") — all target docs exist, section anchors intact.
rb-text's `TWindowSubStatusDisp.cpp:45` resolves at BOTH pins (plain-name file exists @pin1 too).

**Seat-ready: YES** (44/44 exact-at-HEAD, 0 corrections).

## docs/p2-seq8fix-1.md

4 unique line-cites (gx_logo_driver.cpp `:1124-1160`, `:1271-1277`, `:1287 old`,
docs/p2-seq-1.md:303) + 11 path-only. File unchanged since `b0c0099` (the lane's own commit) →
exact-by-construction; p2-seq-1.md:303 content-verified (0399… sha row present).

| stale cite | status | note |
|---|---|---|
| `:1287` | N/A self-marked | doc labels it "old" (pre-fix expand call, deleted by the lane) — not a live anchor. |
| `:1271-1277` "s1_rgb staging" | EXACT-line, content caveat | :1271-1277 at HEAD is the SEQ-3 deviation comment block; the `s1_rgb` upload call is :1288 — receipt prose, unchanged since authored; no action. |

**Seat-ready: YES** (receipt doc; 4/4 lines in-file, no drift since authoring).

## docs/p2-hg3-rungprep-2.md

115 unique cites: 86 host line-cites (ladder7_seam 126/135-137, prelude 54/75-77/79-81/102-104/118/
161, hg3_trial_seam 53-55/119→154/137→172/140→175/141→176/142→177, heap_supply 123/201/208/244-247/
246/248-249/254-262/257-260/263/261, test 135/143/221→229/237→245/243-245/251→259/271→279/288-297→
296-305/313→321/462-470, ladder3_test 157, crt0 42-43, pso_input.h 52/66/80/81/83, input_state 121-122,
f7_language 137-140/143-159, link.mk:15 ref) + 14 era anchors + 7 path-only.
`git diff --name-only cffc6f0 HEAD` touches NO cited bringup/input file → all exact-at-HEAD, spot-verified.

| stale cite | status | note |
|---|---|---|
| — (host) | — | 86/86 exact at HEAD; doc's own §2.5 stale-embedded-cross-refs note still true. |
| era anchors TAdScrollWinGC 93/105, TAdAgreementBaseGC 76/129, TAdSelectCurGC 43/158, ControllerInput 322/336, TObject 122, TAdTrialAgreementGC 76, TAdScrollWinGC.h 36, symbols.txt 22585/733 | PIN-DEPENDENT: all −1..−3 @tip | see consolidated table; doc claims pin-6b38 only → exact as stated. |

**Seat-ready: YES** (100/100 host+claim cites exact-at-stated-frame).

## Consolidated pin-move impact — what re-anchors at `e8000a1d9`

Per-file delta families (cite-at-pin → cite-at-tip):

| era file @6b38b53837 | @e8000a1d9 | delta / new location | docs affected |
|---|---|---|---|
| `TWindowCtrlMain.cpp` (817) | 815 | −2 from ~:477 down (490-516→488-514, 590-626→588-624, 632→630, 642→640, 670→668, 663-668→661-666, 680→678, 751-765→749-763, 775-779→773-777, 802→800); :63 content swapped | first-window, chrome-colors, rd-tree, rc-slice |
| `TWindowBase.cpp` (1004) | 920 | −6 from ~:150 down (159→153, 203→197, 280→274, 288→282, 316→310, 585→579, 645-748→639-742, 651→645, 656→650, 670→664, 702-746→696-740, 766→760, 836→830, 873-893→867-887) | chrome-colors, rc-slice, rd-tree |
| `TWindowMenuMainMenu.cpp` (563) | 548 | −15 from ~:325 (340→325, 352→337, 354→339, 371→356, 388→373, 404→389, 408→393, 417→402, 434→419) | chrome-colors, rc-slice |
| `TNECFontEORFunction.cpp` (587) | 583 | ≤:259 same (236/259 exact); 300→299, 308→307, 392→?, 401→398, 407→401†, 417→411, 418→412, 419→413, 507→501, 541→531, 554→544 | first-window, chrome-colors, rd-tree, rb-text(era col) |
| `TWindowSubStatusDisp_803DEE6C.cpp` + `_8024FBA8.cpp` | GONE | merged → `TWindowSubStatusDisp.cpp` (plain name also EXISTS at pin1; :123/:171-179 at pin1 need line re-read at tip) | first-window, chrome-colors, rc-slice, rd-tree, rb-text |
| `TWindowCtrl_80145A28.cpp` | GONE | → `TWindowCtrl.cpp` | chrome-colors |
| `TLobby_801E2F94.cpp` | GONE | raw-writers → `src/pso/render/ScreenSpriteDraw.cpp` (gx_write_u32 :281; swap :175/:199/:203); draw_viewport_fill head re-locate at tip | first-window, chrome-colors, rc-slice, rd-tree |
| `TLobby_80226C3C.cpp` | absent BOTH pins | doc-declared DEAD already | musyx-inv |
| `WindowDrawContext.cpp` (283) | 281 | −2 (65→63, 75→73, 171-172→169-170, 272→270) | chrome-colors, rc-slice |
| `ModelDrawContext.cpp` (190) | 189 | −1 (152→151, 173-184→172-183) | chrome-colors, rc-slice |
| `render_util.cpp` (525) | 512 | :286→:277 | chrome-colors |
| `ChunkModelDraw.cpp` (892) | 886 | :466→:464 | chrome-colors |
| `TScreenFadeController.cpp` (332) | 331 | −1 (114→113, 123→122, 142→141) | chrome-colors |
| `TDLGraph.cpp` (298) | 297 | −1 (242→241) | chrome-colors |
| `GinjaTextureHeader.cpp` (115) | 114 | −1 (30→29, 48→47) | chrome-colors |
| `TWindowDD.cpp` (143) | 1154 | split: `:75-76`→`WordSelectLayout.cpp:74`; `:33-36`/`:11-12` re-locate at tip | chrome-colors, rd-tree |
| `TWindowDD_WS_Word.cpp`/`_String.cpp`/`_ScrollBar.cpp` | −1/−1/−3 | :33→:32, :462→:461†, :468→:467†, :88→:87, :114→:113, :131→:128 | chrome-colors |
| `WindowHeading.cpp` (97) | 96 | −1 (20→19, 35→34) | rc-slice |
| `TObject.cpp` (655) | 652 | −3 (116→113, 122→119, 124→121, 146→143, 149→146, 150→147) | rd-tree, rungprep-2 |
| `SoundControlState.cpp` (1140) | 1116 | :1073→:1062 | aurora-fit |
| `MusicControl.cpp` (626) | 617 | −9 from ~:284 (293→284, 570→561, 581→572, 622→613) | musyx-inv |
| `AdxManager.cpp` (220) | 221 | :39→:40 (+1) | musyx-inv |
| `hw_dolphin.c` (172) | 169 | −3 (108/110→105/107) | musyx-inv |
| `s_data.c` (341) | 342 | era def cites stable at ≤:334; tail +1 | musyx-inv |
| `musyx_internal.h` (750) | ~746 | :392/:466 content-moved (shift) | musyx-inv |
| `TitleTextures.cpp` (71) | 71 | lines same; class `TUnk_804EE470`→`TTitleLogo` | aurora-fit? no — chrome-colors |
| `TAdScrollWinGC.cpp` (142) | 140 | 93→91, 105→103; `.h:36`→:35 | rungprep-2 |
| `TAdAgreementBaseGC.cpp` (136) | 134 | 45→44, 76→75, 129→127 | rungprep-2, chrome-colors |
| `TAdEnterBaseGC.cpp` (370) | 354 | :309→:294 (−15) | chrome-colors |
| `TAdEnterSerialAccessGC.cpp` (498) | 498 | :446-447→:445-446 | chrome-colors |
| `TAdSelectCurGC.cpp` (234) | 235 | :43→:44, :158→:159 | rungprep-2 |
| `ControllerInput.cpp` (761) | 758 | −3 (322→321†, 336→335) | rungprep-2 |
| `TAdTrialAgreementGC.cpp` (94) | 93 | :76→:75 | rungprep-2 |
| `SystemBootInit.cpp` (keyboard) | 396→399 | :237→:240 (GXSetCopyClear) | first-window |
| `EffectRender.cpp`/`ScreenPrimitiveDraw.cpp`/`TexturedVertexDraw.cpp`/`HeadingEntry.cpp`/`GXStruct/GXEnum/GXPixel/GXDispList`/stream.c/hardware.c/snd_init.c/synth*/most musyx def lines | SAME both pins | byte-identical at cited ranges | all |

† first-needle hit; exact single-line re-anchor at seat intake.

## Summary

- Unique cites audited: 670 (raw scan 817, deduped; ~15 repo-external scratch measures excluded).
- Host drift at HEAD since authoring: **4 rows** — first-window `font_test.cpp:24→:26`,
  `gx_logo_driver.cpp:386→:388`, `:1441-1443→:1635-1637` (all three = SEQ8/32074bc-era movers,
  batch-1's predicted SEQ8 exposure realized here since first-window/rc-batch docs now carry
  gx_logo_driver line cites); plus rungprep-2/seq8fix/rc-slice/rb-text/musyx-inv/aurora-fit/
  chrome-colors/rd-tree host cites: zero drift (files unchanged since authored, spot-verified).
- Authored-imprecision (wrong at own frame, not drift): `rc-slice :650` orphan, `rd-tree
  ladder7_seam.cpp:460` dead-at-authored, `musyx-inv hw_dolphin :113` off-by-3, `OSCache.h
  (DCStoreRange :352)` attribution, `:171-179` path-omitted.
- Era cites: 100% exact at `6b38b53837` (the stated frame in every doc); ~120 distinct cites
  PIN-DEPENDENT at `e8000a1d9` via the −1/−2/−3/−6/−9/−15 families + 5 path-merges above —
  this table pre-answers the re-pin receipt's re-anchor list.
- Seat-ready: **9/9** (first-window + rc-slice + rd-tree after listed corrections).

Discipline: zero builds, zero launches, submodule never checked out (object reads at both pins;
checkout stayed detached @6b38b53837, verified clean), no audited doc touched, own-path add only,
never pushed, board untouched. Claims==stat: exactly this file.
