# P3-432-PRESCREEN-1 — upstream PR #432 pre-screen vs our anchor surface (ZERO-BUILD, read-only, no adoption)

Lane: standing upstream open-PR pre-screen (same class as `docs/p3-pr432-prescreen-1.md`, which is the
LANDED sibling — this sheet is a fresh same-turn pass with today's data; it modifies no sibling file).
PR: `zeroz41/pso-decomp` **#432**, author Elias843, OPEN, created 2026-12-01T13:48:50Z, head `908a104e50a75e5ff15307d2b176ebece8407d53` (20 commits), base `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` (== current master tip), title "Build the game code with -sym on and let the compiler generate the static initializers".
State: `mergeable=MERGEABLE`, `mergeStateStatus=CLEAN`, `reviewDecision=""`, review comments 0, issue comments 1 (bot only), CI rollup match-gate COMPLETED/SUCCESS (bot comment "✅ CI passed"). No human review, no comment, no approval.
Upstream reads object-level (`git diff 4792e06d5a..908a104e5`, `git show` on shas, `gh api`); submodule gitlink untouched @`8369a016f5f2ca900945c77e2c43a31989e13975`; no checkout, no fetch-push, no upstream write of any kind; disc paths never printed.
Intake HEAD re-resolved same-turn at write: `98aa432d91c6ace05ab925ee7a37346233dc0922` (pso-metal); commit-step HEAD re-resolved same-turn: `7b8cd6c76c3827b6d71cbdd0f0da2bca5a6aa0f5` (drift since write = 5 docs-only sibling commits: afa5fff, 215d524, 877ce8e, 281f4a5, 7b8cd6c; host/ diff EMPTY, code delta 0).

## 0. Facts (same-turn, verbatim)

- `gh pr view 432 --json files` → **65 files**, +1452/−1604 (computed: `[.files[].additions]|add` = 1452, `[.files[].deletions]|add` = 1604). Under the 100-file truncation cap — no pagination needed.
- `gh api repos/zeroz41/pso-decomp/pulls/432/reviews --jq length` → **0**. `issues/432/comments` → **1** (github-actions bot only).
- `gh pr list --author Elias843 --state merged --limit 12`: #430 (2026-11-30T18:10Z→2026-12-01T01:21Z, ~7h11m), #428 (~1h), #427 (~3h28m), #426 (~2h), #414, #413, #411 (~4h), #409, #407, #405, #403, #399 — every one same-day/hours-scale, zero human review comments on any.
- `git ls-remote origin refs/heads/master` → `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` — **tip stationary** (matches TRACK-3 observation). `gh pr list --state all --limit 12`: #432 is the highest/newest number; no PR opened after #432.
- Intake-time observation: #432 OPEN ~10h at write (created 13:48:50Z, now 23:48Z UTC).

## 1) What #432 changes (classification)

(a) **-sym flag wiring** — `configure.py`: `-sym` added to `cflags_pso` (+6/−3, not MusyX or middleware).
(b) **Static initializers — hand-written → compiler-generated.** `config/GPOE8P/psov3/symbols.txt`: 32 sinit/dtor-chain lines — `__sinit_X_cpp__Fv` → `__sinit_X_cpp` (`scope:local`) renames (11), hand-written `DestructorChain` globals deleted (TObject/TObjEneBm5Wolf/GibonU/CsnQuery/GuildCardRecord/OfflineGameScene/TObjEnePanBARA/TObjEnePanarms/TItem/TNpcPlayer/TLobby variants), `.ctors` force_active entries deleted, hand-written copy fns renamed to compiler `__as__` (TPlyDispConfig, TPlyDispConfigSmth, gc_tag, TPlyJoinLobbyEntry), `init__13WallRayResultFv`/`init_and_return__6CsnHitFv`/`init_csn_contact__FP10CsnContact` → `__ct__13WallRayResultFv`/`__ct__6CsnHitFv`/`__ct__10CsnContactFv` (real constructors), `sqrt_double_*` rodata → `lbl_8043F2*`, `bm5_wolf_pack_member_list_dtor_chain` → `@38`. `config/GPOE8P/psov3/config.yml`: `__sinit_*__Fv` force_active removals + copy_*→__as__ renames. `linked_units.txt`: 3 units delinked (`DarkFalzAccessors.cpp` merged into TBoss4DarkFalz_States.cpp; `render_util_head.cpp` and `RenderUtilData.cpp` merged into render_util.cpp). `splits.txt`: render_util/DarkFalz text/rodata spans merged.
(c) **Runtime-decl cleanup** — `include/pso/system/CxxRuntime.h`: `__register_global_object`/`__construct_array`/`__destroy_arr` decls deleted (+1/−21); `__copy` kept. `include/pso/system/task/TMainTask.h`: hand-written `__ct__9TMainTaskFv`/`__dt__9TMainTaskFv` extern-"C" block deleted (139→130 lines, deletion at :127-136, below all live cites). `TObject.h`: comment-only (169→168 lines); `__ct__7TObjectFP7TObject`/`__dt__7TObjectFv` externs KEPT.
(d) **render_util restructure** — head merge absorbs `render_util_head.cpp` (+72/−57, file 510→525 lines): calc_triangle_normal/TevChannelTable/init_tev_swap/etc. moved to top (:1-77), `set_cull_none` survives (pin `:38` → head `:103`), sqrt_double + weak copies moved to helper include `RenderUtilHelpers.h`; `sqrt_double_zero/half/three` externs DELETED from render_util.h (+0/−4). `RenderUtilData.cpp` DELETED (+0/−9).
(e) **TObject.cpp** — head merge (+1/−41, file 651→611): `DestructorChain`/`__sinit_TObject_cpp` externs deleted (net −40 lines in old lines 1-87), `TObject::is_render_deferred/set/clear/allow_rendering_shadows` out-of-line helpers deleted.
(f) **Unit consolidation** — DarkFalzAccessors/render_util_head/RenderUtilData merged; `TObjEneBm5Wolf::get_spawn_position` moved out of TObjCGrass.cpp into its class.
(g) **Helper extraction** — new `*Helpers.h`/`*HelperDecls.h` unit-private headers (panarms, wolf, gibon, TItem, CsnQuery, GuildCardRecord, TLobby, TNpcPlayer, OfflineGameScene, TBoss4DarkFalz_States, RenderUtilHelpers).

**Zero generator-relevant body retypes.** No sliced era function body is modified; the only consumed-era-input bodies are byte-identical, with cite-line shifts.

## 2) Per-anchor INTERSECTS / DISJOINT rows

Anchor homes = the 6 generators' `F()` era-path tables + their header/seam cites (verified `grep -rhoE 'src/pso/[a-zA-Z0-9_/.]+' host/` this turn). Overlap check: `for f in $(gh pr view 432 --json files --jq '.files[].path'); do grep -qF "$f" <(anchors) && echo OVERLAP; done` → **exactly 2 files**.

| Anchor home | Era inputs (F() table) | #432 overlap? | Verdict |
|---|---|---|---|
| gen_ladder6_slices.py | 10 files (ControllerInput, ChunkMaterialState, TextureLoad, MatrixStack, psoLoadTexture, PrsTextureLoad, GinjaModelQueue, GinjaTextureHeader, SystemBootInit, TLogo) | 0 of 10 | DISJOINT |
| gen_ladder7_runframe.py | 13 files (incl. `src/pso/render/render_util.cpp`, `src/pso/system/task/TObject.cpp`) | 2 of 13 | **INTERSECTS** |
| gen_ladder8_walk.py | 4 files (TFontSmallTask, TObject.cpp, …) | 1 of 4 (TObject.cpp) | **INTERSECTS** |
| gen_ladder9_trial.py | 8 files (TAdMultiChgGameModeGC*, TAdTimeSetGC, TAdSinglePlyChrSelectGC_*, TAdTrialAgreementGC, CardLoadSequenceState, GlobalState, TextureState, GinjaTextureTable, TextureNameExtension, TObjSinBoard) | 0 of 8 | DISJOINT |
| gen_ladder6_logo.py | 4 files (SystemBootInit, TLogo, gjSystem.c, GinjaTextureHeader) | 0 of 4 | DISJOINT |
| gen_input_pump.py | 4 files (ControllerInput, ChunkMaterialState, KeyboardKeyState, TObjChara) | 0 of 4 | DISJOINT |
| Host seams (host/bringup, host/gx, host/input) | 0 era files in seams; all era cites are in generators + host-owned manifests | 0 | DISJOINT (host-side cites of TObject.cpp shift, see §4) |
| Seam/prelude `#include` chains | 0 `*Helpers.h` files in our anchor surface | 0 | DISJOINT |

Blob shas (same-turn `git rev-parse`): render_util.cpp `fca16f09c→c622f6464→9168c433c` (pin→tip→#432-head, net +15 lines at head); TObject.cpp `570e3af7a→35c47564a→61e32b41d` (pin→tip→head, net −40). Both already band-moved pin→tip (pinbump-1 §1) — #432 adds a SECOND move on the same 2 files.

## 3) Verdict — is #432 the maintainer's next-merge trajectory?

**YES — plausibly the trajectory.** Evidence (all same-turn):
- Author Elias843: 73 merged PRs (this turn: #399-#430 all MERGED, all same-day/hours-scale: #430 ~7h11m, #428 ~1h, #427 ~3h28m, #426 ~2h, #411 ~4h, #414 ~3h). No human review comments on ANY of these; zero review comments on #432 itself.
- #431 (MERGED 05:13:33Z, ~8min) and #430 (MERGED 01:21:26Z, ~7h11m) same-day pattern; #432 filed 13:48:50Z, still OPEN at ~10h with zero head movement (head unchanged since creation) and zero maintainer signal — it is **outrunning the velocity pattern but remains CLEAN/MERGEABLE**, same shape as the TRACK-3 verdict (~8h40m then, ~10h now).
- #432 is a **debt-class cleanup** matching zeroz41's stated trajectory (#424 "cleanup specific debt items", #429/#430/#431 same-day merges): it deletes 11 hand-written static initializers → compiler-generated, removes 21 renamed functions, 11→0 hand-written sinit entries, debt 2,886→2,798 (−88), linked units 1786→1783 (−3), no regressions (bot CI comment: Build+DOL SHA-1 ✅, no regressions ✅, linked units link ✅, symbols.txt ✅).
- zeroz41's own #419 ("Make the sources link in the host port") and #424 are the same structural class; his velocity is same-day.

**Verdict: EXTENDS-BAND** — #432 IS plausibly the maintainer's next-merge trajectory. Bump-once rule applies: do NOT bump onto `4792e06d5a` now; hold the pin and fold #432 in when it lands (or bump straight to `4792e06d5a` only if #432 closes unmerged).

If #432 merges: **pre-derived bump rows** = p3-pinbump-1.md §1/§2 re-anchor (35 inputs + 15 blobs + 6 manifests) with **2 additional re-verifies** on the same 2 overlap blobs (TObject.cpp net −40 head shift; render_util.cpp +15 head shift, set_cull_none :38→:103), 6 manifests re-pin AGAIN (fnv moves), every queued-sheet fnv/line cite for those 2 blobs stale AGAIN. Cost ≈ census baseline + 1 re-verify pass + 6 manifest re-pins, **not** a second generator wave (no generator gains/loses an input). If #432 dies: bump to `4792e06d5a` exactly — p3-pinbump-1.md applies as-authored (zero re-anchor).

## 4) Annex — collision with HELD-pin sheets still depending on the pin

Grep at HEAD (this turn): queued-sheet era cites in `docs/p3-pinbump-1.md` §2 (16 rows / 14 distinct blobs) and `docs/p3-pinbump-classr-1.md` — **zero of the 65 #432 files** (the only 65-file hits outside the sibling docs are p2-era ledger/rung/presheet docs, none of which are queued re-pin rows). Distinct collisions with HELD-pin sheets:

| Sheet | Cite | #432 impact |
|---|---|---|
| docs/p3-t8-presheet-1.md | TObject.h :31/:33/:124 (SUSPEND_UPDATE), TMainTask.h :65 (tl_fade) | **UNAFFECTED** — TObject.h deletions at :157+ (comment-only, net −1 line); TMainTask.h deletions at :127-136 (extern-"C" block); all lines cited above :124 unchanged |
| docs/p2-ladder7-play23.md | TObject.cpp :25 (render_pass), :35/:37 (EOR roots), :53 (update_flags), :283–290 (run_task), :509–525 (render), :644–652 (render_screen_overlay), :174–176 (debug_render), :533–535, :505–507 | **ALL SHIFT** — render_pass :25→:19 (−6), EOR root :36→:22 (−14), keyboard_task_object :38→:23 (−15); every cite below the head-block (~line 87) shifts by a region-dependent amount (net −40); the :283–290/:509–525/:644–652/:533–535/:505–507/:174–176 cites all live in the moved region and need re-resolve at head |
| docs/p2-rung4-contract.md | TObject.cpp :509, :644, :575 (delete_layer_children) | SHIFT — all below the head block |
| docs/p3-t8-presheet-1.md | TObject.cpp :118-119, :280-287, :301-302 | SHIFT — below the head block |
| docs/p3-t4b-presheet-1.md | render_util.cpp :185-201 (calc_pulse_flash_color) | SHIFT — file restructured (calc_triangle_normal moved to :27-45, set_cull_none :38→:103); the :185-201 range survives in content but shifts |
| docs/p2-njs-adopt-1.md, p2-handle-program-1.md, p2-njs-wave-1.md | render_util.cpp / TObject.cpp (many) | SHIFT — all era cites in those files need re-resolve at then-tip; not queued re-pin rows |
| docs/p2-dialect-triage.md | render_util.cpp (SDK-dialect-header cite) | SHIFT — file restructured |
| docs/p2-hg3-284-1.md, docs/p3-repin-424-1.md | TObject.cpp :250-251, :250-251 (pMoved −3) | SHIFT — below head block |
| docs/p2-link-deps.md | TObject.cpp (base task class) | SHIFT — line cites below head block stale |
| Pump Class-R STOP-1 (p3-pinbump-classr-1.md §0) | ControllerInput.cpp, ChunkMaterialState.cpp, KeyboardKeyState.cpp, TObjChara.cpp | **DISJOINT** — none of the 65 files; pump pairs byte-stable if #432 lands first; re-extraction at post-#432 TARGET is a no-op for this batch |

**Collision class**: no generator, manifest, or queued re-pin row breaks outright — the cost is cite-shift re-verification (§4 rows) on 2 consumed files + 2 vanished split files (RenderUtilData.cpp, render_util_head.cpp — 0 host cites, only p2 docs cite them) + header-side decl drops (CxxRuntime.h, TMainTask.h, render_util.h, TObject.h) that leave every `__ct__`/`__dt__` era-text cite intact.

## Counts (same-turn)

- 65 #432 files: 2 INTERSECTS (render_util.cpp, TObject.cpp), 2 DELETED splits (RenderUtilData.cpp, render_util_head.cpp), 61 DISJOINT.
- Anchor-home rows: 6 generators — 4 DISJOINT, 2 INTERSECTS; 7 seam/prelude rows — all DISJOINT; 11 queued-sheet collision rows — 10 SHIFT + 1 UNAFFECTED.
- 65 files × anchor-home mapping: fully enumerated above; no row un-mapped.

**Claims==stat: docs/p3-432-prescreen-1.md (1 file).** No pso-metal file touched except this doc; no upstream write; submodule gitlink + checkout untouched @`8369a016f`; sibling docs (p3-pr432-prescreen-1.md, p3-pr432-track-1.md) read-only, never modified. Scott Lowry identity; ZERO-BUILD; no -A/amend/push.
