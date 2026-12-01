# P3-REPIN-431-1 — delta census band `8369a016f..4792e06d5a` (ZERO-BUILD, object-level reads only)

Lane: pso-metal merge-event SOP re-pin census. Submodule currently pinned detached @ `8369a016f5f2ca900945c77e2c43a31989e13975`.
Candidate tip `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`. All reads via `git show` / `git diff sha..sha` / `git ls-tree` in the upstream checkout; no checkout/pull anywhere; no build, no run.sh, no test binary. No disc image paths printed.

## 1) True band census (gh file-list truncation bypassed)

Commits in band: **5** —
- `da80bba99` Name constants and write literals by what they mean (#430) — **1255 files** (include/ 220, src/pso/ 1034, config/ 1)
- `18f1dbc14` Cleanup again (#431 merge) — **321 files** (CONTRIBUTING.md 1, config/ 2, include/ 75, src/musyx/ 11, src/pso/ 227, tools/ 5) — matches merge stat line `321 files changed, 3085 insertions(+), 2671 deletions(-)`
- `d44ffc834` README.md — 1
- `6b6be080c` README.md — 1
- `4792e06d5` LICENSE — 1

Net band `git diff -M --name-status 8369a016f..4792e06d5a`: **1329 files, +20672 / −19211** — 1323 M + 6 A, **zero renames, zero deletes**. Classes moved:
- `src/pso/**` 1047, `include/pso/**` 261 (ui 46, object 30, boss 27, network 26, enemy 23, system 23, player 20, quest 18, weapon 12, item 10, audio/effect 5+5, camera/render/map 3+3+3, math 2, technique 4, npc 1)
- `src/musyx/**` 11, `tools/**` 5 (check_pr.py, ci_comment.py, misowned.py, source_quality.py, **sym_sync.py NEW**), `config/GPOE8P/psov3/` 2 (config.yml, symbols.txt), root docs 3 (README/LICENSE/CONTRIBUTING)
- New headers: `include/pso/item/Meseta.h`, `include/pso/math/IntLimits.h`, `include/pso/object/base/EntityId.h`, `include/pso/system/ArrayCount.h`, `include/pso/system/FourCC.h`

Character of the band: #430 is a repo-wide literal→named-constant retype (touches nearly every body line with a magic number); #431 is tooling + symbol/config cleanup; then README/LICENSE churn. No structural moves — but content churn is maximal-width.

## 2) Per-generator guard table — do era inputs move in the band?

Generators located: `host/bringup/gen_ladder6_slices.py`, `host/bringup/gen_ladder7_runframe.py`, `host/bringup/gen_ladder8_walk.py`, `host/bringup/gen_ladder9_trial.py`, `host/gx/dl/gen_ladder6_logo.py`, `host/input/gen_input_pump.py`. Inputs = their `F()`/`SRC` era-path tables. MOVED = blob hash differs pin→tip.

| Generator | Era inputs moved / total | Moved inputs (band shortstat) | Verdict |
|---|---|---|---|
| gen_input_pump | **4/4** | ControllerInput.cpp (58/56), ChunkMaterialState.cpp (21/20), KeyboardKeyState.cpp (16/15), TObjChara.cpp (314/306) | ALL move; manifest header literally reads "tip 8369a016f era shas" — bump invalidates MANIFEST.sha256 wholesale; verbatim era-data lines at risk (TObjChara churn heaviest) |
| gen_ladder6_slices | **6/10** | TextureLoad.cpp (47/46), MatrixStack.cpp (11/9), psoLoadTexture.cpp (8/8), PrsTextureLoad.cpp (5/5), GinjaModelQueue.cpp (3/2), GinjaTextureHeader.cpp (2/1) | same: TextureState, GinjaTextureTable, TextureNameExtension, TObjSinBoard |
| gen_ladder6_logo | **4/4** | SystemBootInit.cpp (5/5), TLogo.cpp (2/2), gjSystem.c (5/4), GinjaTextureHeader.cpp (2/1) | ALL move |
| gen_ladder7_runframe | **11/13** | TLogo, SystemBootInit, TObject.cpp, ControllerInput, AsyncFileRead (1/1), SoundRequests (18/17), MallocLoadFilePrc (31/29), TGStream (17/16), ScreenSpriteDraw (32/31), render_util (11/12), gjSystem.c | same: EffectRender.cpp, SceneFog.cpp |
| gen_ladder8_walk | **4/4** | SystemBootInit, TLogo, TFontSmallTask (16/14), TObject.cpp (2/2) | ALL move; main_phase_table 22-row + logo roster exact-line guards must be re-run at generation |
| gen_ladder9_trial | **6/8** | TFontSmallTask, TAdMultiChgGameModeGC_Scenes (20/19), TAdMultiChgGameModeGC (6/6), TAdTimeSetGC (**65/65** — full-file retype), TAdSinglePlyChrSelectGC_CardSequence (113/111) | same: TAdTrialAgreementGC.cpp, CardLoadSequenceState.cpp, TAdSinglePlyChrSelectGC_GlobalState.cpp |

Summary: **every one of the six generators has at least 4/4-style partial-to-total input drift**; fail-loud exact-line/`must_contain` guards will trip at regeneration on every MOVED input until each generator's anchors are re-verified at the new tip. Header-side moves (ChunkMaterialState.h, NinjaTypes.h, TParticleCtrl.h, TAdSinglePlyChrSelectGC.h) additionally change decl text that slices cite.

## 3) Sha-pin impact — queued sheets' 8369a016f cites, blob hash pin→tip

Docs scanned for `8369a016f` cites (8 of 9; `p3-a3-rb-integration-1.md` cites no gitlink — a3-fix file set stays lane-local). Blob compare `git ls-tree 8369a016f -- p` vs `git ls-tree 4792e06d5 -- p`:

| Doc (queued sheet) | Cited upstream blobs | MOVED | same |
|---|---|---|---|
| p3-repin-426-4.md | 15 | **7**: ChunkMaterialState.h `64b22c668→0b92ae04d`, NinjaTypes.h `96cda62b5→da9d047d7`, ChunkMaterialState.cpp `da2562d05→3bfb62517`, TextureLoad.cpp `df9603faa→8845d0385`, gjSystem.c `c42d2ef54→775296505`, MatrixStack.cpp `4a8909c57→4afcd0b84`, SystemBootInit.cpp `6ec920b64→992eea124` | 2 (EffectRender.cpp `72f75b907`, SoundRequests.h `fca92c9c1`) + host-owned paths n/a |
| p3-repin-426-5.md | 13 | **5**: TParticleCtrl.h `ca11c56d4→ff765155a`, TAdSinglePlyChrSelectGC.h `6787798da→a9b663c59`, CameraCapture.cpp `a7ee49762→7c04c9dd6`, TAdMultiChgGameModeGC_Scenes.cpp `7e6764d91→0177e101d`, SystemBootInit.cpp | 4 (CardLoadSequenceState.cpp/.h, CameraCapture.h, include/types.h) |
| p3-l7p4-refix-1.md | 0 era paths | 0 | host-only cites (gx_logo_clut.h); era reads inherit gitlink cite → invalidated transitively |
| p3-rc-intake-1.md | 0 era paths | 0 | host-only cites (gx_dl.c, gx_logo_driver.cpp); "era reads inherit pinned cites" → transitively stale on bump |
| p3-t23-intake-1.md | 4 | **1**: TTitleScene.cpp `a60f8a7fe→04070733c` | CardLoadSequenceState.h `d7d99d3d8` |
| p3-t45-intake-1.md | 1 | **1**: TTitleScene.cpp | — |
| p3-brand-knob-1.md | 4 | **2**: TAdSoniclogo.cpp `4d0959254→5afe35951` (hunk @@ -37 +37 — the `:30` cite line itself UNMOVED), TitleBackground.cpp `35eb5592e→02d1d23c9` (**+1 line inserted at :7 — all tile-table cites below :7 shift by one**) | TAdSEGAlogo.cpp `04f4fd335` same, TAdADXlogo.cpp `09574fc68` same |
| p3-brandknob-intake-1.md | 0 direct | 0 | rides brand-knob §1 cites + gitlink@8369a016f — inherits both moves above |

Total distinct queued-sheet cited upstream blobs moved: **15**. Notably brand-knob's stop-8 conditional ("re-grep cites below :919") becomes unconditional on TitleBackground for any line ≥7.

## 4) PR #432 pre-screen (verdict only, no adoption)

`Build the game code with -sym on and let the compiler generate the static initializers` (Elias843) — OPEN, MERGEABLE, **base = `4792e06d5a` exactly**, head `908a104e5`, 65 files. Overlap with pso-metal anchor homes:
- `src/pso/system/task/TObject.cpp` + `include/pso/system/task/TObject.h` + `include/pso/system/task/TMainTask.h` — ladder7 `begin_frame`/`render_tick` decomposition homes AND ladder8 `main_phase_table`/`delete_layer_children` guard file.
- `src/pso/render/render_util.cpp` + `render_util.h` + `RenderUtilHelpers.h`/`RenderUtilData.cpp` split — ladder7 sub-leg home.
- Header-side: PlayerCommands.h, TPlyCharData.h, TPlyDispConfig.h, CxxRuntime.h (new static-init runtime), TLobby.h/GuildCardRecord.h splits — decl moves that queued-sheet cites (426-5 class) would collide with.

Verdict: **YES — #432 touches units our anchors live in** (TObject, TMainTask, render_util). If we bump to `4792e06d5a` and #432 merges shortly after (it is based on exactly that tip), every ladder7/8 generator anchor re-verifies a second time. #432 is NOT in the census band.

## 5) Verdict: **HOLD**

Do not queue a bump to `4792e06d5a` (even gated after the live v7+v7b seat batch clears) because:
1. All six generators' era inputs partially-to-wholly move in-band → a full re-anchor/refix wave (generator guards + `tools/sym_sync.py` era) must land between 8369a016f and any bump; zero-build cannot certify guard survival.
2. 15 distinct queued-sheet cited blobs moved (426-4: 7, 426-5: 5, t23/t45: TTitleScene, brand-knob: 2 incl. TitleBackground +1 line-shift) → sheets as written would bake stale fnv/line cites; each needs a refix card at the new tip first.
3. PR #432 sits MERGEABLE with base == candidate tip and touches ladder7/8 anchor homes → bumping now buys a forced second re-pin wave on its merge; wait for #432 to land-or-die, then bump **once** straight to the post-#432 tip with full run.sh after the seat lane releases the tree.

No pso-metal file touched except this doc. Claims==stat: docs/p3-repin-431-1.md, 1 file.
