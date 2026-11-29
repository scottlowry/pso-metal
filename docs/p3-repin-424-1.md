# P3-REPIN-424-1 — zero-build drift census: era pin 6b38b53837 → upstream tip 107f6233c

Method: all new-tip facts read via `git show 107f6233c:<path>` / `git diff` from the
pso-decomp objects — submodule checkout untouched (still detached clean @6b38b53837),
zero builds, zero launches, disc paths never printed.

## 0. Range facts (task-context correction)

The pin→tip span is **10 commits, 2954 changed path rows** — not 65 files.
#424 (`Cleanpassxy`, merged 2026-11-29T02:14Z) is itself **65 content files**;
in between sit #412–#422 (3d5a2755b, a52454293, 384c84fe0, 61168badf, 6b3f2902e,
620fdbed8, b261ec08a, 30e4c0552, 4c1fbbdf2). The build-blocking drift below is
mostly NOT #424 — it is the whole 10-commit band.

## 1. Per-file table: 44 era inputs consumed by pso-metal generators

Columns: DRIFT = status in 6b38b53837..107f6233c; 424 = touched by #424 directly.

| era input | drift | 424 | consumed by | guard at new tip |
|---|---|---|---|---|
| src/pso/system/prs.cpp | M | **424** | bringup.mk `prs_glue.cpp` | **FAILS** — literal `0x80001800` count 0 (want 1); see §2a |
| src/pso/system/TScreenFadeController.cpp | M | – | bringup.mk `prs_fade_glue.cpp` | **passes** — both wrapper signatures count==1 at tip; anchors are grep-recomputed, era-true by construction |
| src/pso/render/CameraCapture.cpp | M | **424** | gen_hg2_static_tree | sig-count guards; must re-run at regen |
| src/pso/render/ChunkMaterialState.cpp | M | **424** | gen_input_pump | **FAILS** — ERA sha line moved (dd2671f5…→tip hash); slices re-extract |
| src/pso/render/psoLoadTexture.cpp | M | **424** | gen_ladder6_slices | doc anchor :108-203 CHANGED (3 hunks); guard re-run at regen |
| src/pso/ui/font/TNECFontEORFunction.cpp | M | **424** | gen_font_statics | TLUT anchor line survives (1 hit); palette anchors present; 108-line churn — adv-191 count assert needs regen-run |
| src/pso/render/GinjaModelQueue.cpp / GinjaTextureTable.cpp | – | – | gen_ladder6_slices | UNTOUCHED — guards era-true |
| src/pso/render/NinjaUtil.cpp, SceneFog.cpp, gjSystem.c | – | – | hg2/runframe/logo | UNTOUCHED |
| src/pso/audio/SoundRequests.cpp | M | – | gen_ladder7_runframe | sig guards; regen-run |
| src/pso/effect/particle/EffectRender.cpp | M | – | gen_ladder7_runframe | sig guards; regen-run |
| src/pso/object/TObjSinBoard.cpp, src/pso/object/base/TObjChara.cpp | M | – | ladder6_slices / input_pump | TObjChara ERA sha **MOVED** (9528f5aa…→tip) |
| src/pso/system/ControllerInput.cpp | M | – | input_pump, ladder7_runframe | ERA sha **MOVED** (f84360c2…→tip); anchor :302-338 pMoved −1 content-same |
| src/pso/ui/keyboard/KeyboardKeyState.cpp | M | – | input_pump | ERA sha **MOVED** (3313cdb3…→tip) |
| src/pso/system/AsyncFileRead.cpp, TGStream.cpp | M | – | ladder7_runframe | sig guards; TGStream holds 2 LAYOUT_ASSERT sites (text stable) |
| src/pso/system/task/TObject.cpp | M | – | ladder7/8 | delete_children count **19==19 at tip (OK)**; :250-251 pMoved −3 content-same |
| src/pso/ui/TLogo.cpp | M | – | logo/runframe/walk | logo 18-name byte-guard: regen-run |
| src/pso/ui/font/TFontSmallTask.cpp | M | – | walk/trial | regen-run |
| src/pso/ui/keyboard/SystemBootInit.cpp | M | – | logo/runframe/walk | anchor :275 **CHANGED** (hunk overlap) |
| src/pso/ui/frontend/TAdMcSelectCursorGC.cpp / TAdMcSelectMcGC.cpp | M | – | gen_hg2_static_tree | regen-run |
| src/pso/ui/frontend/TAdMultiChgGameModeGC.cpp | M | – | gen_ladder9_trial | slice_lines OK (tip=1) |
| src/pso/ui/frontend/TAdTrialAgreementGC.cpp | M | – | gen_ladder9_trial | on_agree/on_decline slice_lines **OK at tip**; body bytes differ |
| src/pso/ui/frontend/TAdTimeSetGC.cpp | M | – | gen_ladder9_trial | 58-line churn; `times` guards regen-run |
| src/pso/ui/frontend/TAdMultiChgGameModeGC_8023E7A8.cpp | **RENAMED** → TAdMultiChgGameModeGC_Scenes.cpp | – | gen_ladder9_trial | 2 slice_lines **path-FAIL**, content **found** at _Scenes.cpp:539/:545 — path edit only |
| src/pso/ui/frontend/TAdPlayerLoadGC_80076BBC.cpp | **RENAMED** → CardLoadSequenceState.cpp | – | gen_ladder9_trial | path re-point |
| src/pso/ui/frontend/TAdSinglePlyChrSelectGC_801FBF54.cpp | **RENAMED** → …GC_CardSequence.cpp | – | gen_ladder9_trial | path re-point (614-line churn) |
| src/pso/ui/frontend/TAdSinglePlyChrSelectGC_8001ED80.cpp | **DELETED** (−9) | – | gen_ladder9_trial | content absorbed into …_Accessors.cpp — re-anchor needed |
| src/pso/unk/TLobby_800F8AA8.cpp | **DELETED** (−1452, TU dissolved) | – | gen_ladder7_runframe | anchors gone from tree: `free_nodes_with_id` → TLobby.h:79 + named bodies; `load_text_resource_pair` → src/pso/system/MallocLoadFilePrc.cpp:1241 — **re-anchor project** |
| src/pso/unk/TLobby_801E2F94.cpp | **RENAMED** → src/pso/render/ScreenSpriteDraw.cpp | – | gen_ladder7_runframe | path re-point |
| src/pso/unk/text_803D96A8/803DA798/803DD5E0.cpp | **RENAMED** → MatrixStack.cpp / render/TextureState.cpp / render/TextureLoad.cpp | – | gen_ladder6_slices | path re-point |
| src/pso/player/TObjPlayer_8023E480.cpp | **RENAMED** → src/pso/player/PrsTextureLoad.cpp | – | gen_ladder6_slices | path re-point |
| src/pso/ui/frontend/TAdSinglePlyChrSelectGC_803DA038.cpp | **RENAMED** → TextureNameExtension.cpp | – | gen_ladder6_slices | path re-point |
| src/pso/boss/volopt/TBoss3VoloptMonitor.cpp | M | – | gen_hg2_static_tree | regen-run |
| include/types.h | – | – | build/gen_waivers.py | UNTOUCHED — waiver input stable |

Totals: 44 inputs → **33 M / 8 renamed / 2 deleted / 6 untouched**; #424 hits 5 of them.

## 2a. prs.cpp window literal — what #424 did + minimal guard fix

Pin :49 `window = (u8 *)0x80001800;` → tip `window = prs_output_window;`.
The literal moved to **include/pso/system/prs.h:24** (added by #424):
`u8 prs_output_window[0x17FF] AT_ADDRESS(0x80001800);` (tip prs.h AT_ADDRESS count == 1).
tip prs.cpp: `0x80001800` count **0**, `prs_output_window` count **1**; prs.cpp still
`#include "pso/system/prs.h"`.

Minimal era-true guard update (bringup.mk:80-82):
1. replace `grep -c '0x80001800' == 1` on prs.cpp with: `grep -c 'prs_output_window' == 1` **and** `grep -c '0x80001800' == 0` on prs.cpp, plus `grep -c 'AT_ADDRESS(0x80001800)' == 1` on prs.h;
2. sed rebase becomes identity copy (era source already references the symbol); roundtrip diff guard retained;
3. host/bringup/include/prs_window_glue.h must now define `prs_output_window` as the
   host arena-window alias (rename of `pso_prs_window_base`; type must match `u8[…]`/decay-to-pointer use at the one site).
This is strictly *more* era-true: the generated copy becomes the era source verbatim.

## 2b. sha-pinned slice inputs + waiver header

- **host/input/input_slices.sha256 + build/input/gen/input_slices.sha256**: all 4 ERA rows
  MOVED at tip (ControllerInput f84360c2…, ChunkMaterialState dd2671f5…, KeyboardKeyState
  3313cdb3…, TObjChara 9528f5aa… — verified by git-show-shasum at tip vs manifest). Pin-side
  manifest==pin verified. All ~61 SLICE rows must re-extract via gen_input_pump guards.
- **waiver header d4382fcd0659…**: consumed as approval-pin by bringup.mk:68-71
  (`waiver.stamp` sha check), header currently active (non-noop) and byte-matches.
  LAYOUT_ASSERT corpus scan pin→tip: **49 site-text lines differ** (assert name/condition
  changes: GyaranzoYawOffset/NanoDrago_angle_offset re-fielded, 3 Shinowa rows replaced by
  2 SyncItemHeader rows, 3 Challenge* size rows added, etc. — from #412-band renames, not #424
  itself; #424 touches no LAYOUT_ASSERT line). Per-file site counts stable (0 diffs).
  ⇒ **gen_waivers output WOULD move at tip** → d4382fcd must be re-approved (new sha pin)
  and the parse-gate TSV verdicts re-run for renamed/added assert names.

## 2c. Cite-rot: 20+ load-bearing doc anchors at tip (hit-checked mechanically via -U0 hunk overlap)

| anchor | verdict at tip |
|---|---|
| prs.cpp :49 window literal | **CHANGED** (§2a) |
| BmlResource.cpp :97-105 | **CHANGED** (hunk overlap) |
| BmlResource.cpp :370-376 | **CHANGED** (hunk overlap) |
| TLanguage.cpp :41-194 | **CHANGED** (11 hunks) |
| memory.cpp :26-54 | **EXACT** |
| TObject.cpp :250-251 | **pMoved −3** → :247-248, content-same |
| SystemBootInit.cpp :275 | **CHANGED** (hunk) |
| psoLoadTexture.cpp :108-203 | **CHANGED** (3 hunks; 424 file) |
| TQuestListVM.cpp :40-43 | **pMoved −2 → content-DIFF** |
| ControllerInput.cpp :302-338 | **pMoved −1** → :301-337, content-same |
| TLobby_800F8AA8.cpp :1166-1176 | **CHANGED** — TU dissolved; body re-found via named TUs |
| TLobby_800F8AA8.cpp :1268-1282 | **CHANGED** — now MallocLoadFilePrc.cpp:1241 (`void**` sig, era shape kept) |
| TAdScrollWinGC.cpp body | **CHANGED** (bytes differ) |
| TAdAgreementBaseGC.cpp body | **CHANGED** (bytes differ) |
| TAdSelectCurGC.cpp body | **CHANGED** (bytes differ) |
| TAdTrialAgreementGC.cpp body | **CHANGED** (bytes differ; both settle slice_lines EXACT at tip) |
| TNECFontEORFunction.cpp :112 / :147 / :198 | **EXACT** ×3 |
| TNECFontEORFunction.cpp :419 / :490 / :506 | **pMoved −6** ×3 → :413/:484/:500, content-same |
| symbols.txt settle rows (185 addrs cited in docs, 133 rows present at pin) | **121/133 byte-identical, 0 relocated, 12 relabeled** (address+size rows keep, symbol name changes, e.g. get_field44__11TWindowCtrlFv→get_message_log__11TWindowCtrlFv @0x8026AD44); GuideButton Q1 settle row 0x80145778 size 0x2C **identical** |

Tally: EXACT 5 · pMoved 6 (5 content-same, 1 content-diff) · CHANGED 11 · symbols rows 12/133 relabel.

## 3. VERDICT — HOLD

Re-pin to 107f6233c is **not now-safe**. Blockers (each mechanical, none era-semantic):
1. prs_glue guard edit (§2a) — mk+glue-header, small;
2. input_slices.sha256 ×2 manifests + all ERA/SLICE rows regen (§2b);
3. waiver header re-approval: d4382fcd moves (§2b) → gen_waivers regen + new sha pin + parse-gate re-run for the ~8 changed/added assert names;
4. gen_ladder6_slices: 6 path re-points (renames) + psoLoadTexture slice re-verify;
5. gen_ladder7_runframe: lobby TU **dissolved** — real re-anchor work (2 function bodies → new homes) + rt rename;
6. gen_ladder9_trial: 4 path re-points + chs2 deleted-source re-anchor;
7. doc corpus cite-rot re-anchoring (§2c) for the 11 CHANGED anchors used by landed/settled cards.

**Sequencing**: HOLD pin @6b38b53837 through **SEQ7-fix** and **R-a first-window** — every
guard above is green at the pin, and re-pin touches generator inputs that both lanes'
build events would churn simultaneously; the first repin build would then confound
R-a's canary triage with guard-batch fallout. Land the repin as one dedicated batch
(items 1–3 + 4–6 per generator) AFTER R-a's present-rung lands, as its own build event
(expected **2 build events**: guard-batch + 1 fix iteration), with §2c doc re-anchoring
in the same commit. #424's prs.h change is a genuine era-truth improvement (named
window) — worth adopting at that batch, not urgent.
