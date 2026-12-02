# P3-MERGEDAY-PRECODE-1 — merge-day pre-code for the #432/#433 land-or-die (ZERO-BUILD, read-only, pre-inked)

**ZERO-BUILD:** no make/ninja/run.sh/preview/binary; no build/ writes; read-only `gh` (list/view/diff/api only) + object-level git reads in the era checkout (`git show`/`git log`/`git fetch` read-only — no merge, no branch move, no push, no checkout switch); pso-metal tracked edits: this doc only. Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` untouched; sibling docs never staged/touched; the dirty trio (`host/gx/dl/gx_menu_dl.h`, `host/gx/dl/gx_menu_driver.cpp`, `host/gx/preview/preview.sh` — R-c' seat-lane payload, 3× M unstaged) is never read/staged/touched by this lane. Identity: Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-mergeday-precode-1.md (1 file).

## 0. Rollup

- **Both open PRs (live, this turn — #433 head re-resolved after watcher fire):** #432 (Elias843, `sym-on-build`, 23 commits, 73 files, +2,107/−2,433, head `600df0d16cae897c1eaee839504b10a25ce11324`, created 2026-12-01T13:48:50Z, updated 2026-12-02T12:53:51Z, MERGEABLE/CLEAN, CI `match-gate` PASS, 0 reviews) and #433 (Elias843, `middleware-libs`, **RETITLED** to "Move each middleware library into its own folder under middleware/ and build it with its own flags", 39 commits, 1,130 files, +13,623/−13,577, head `a033e672b6beb6f70c91265a62bf5edf447989ef` — **live-at-write, NOT a fixed bump target**: force-pushed mid-session (new commits: "Give the Ginja library C linkage" 002b571a · "Make set_render_rect a plain function" ac57991b · "Build the Ginja library as C" 230d526c · "Count the middleware in the source quality report" a033e672), created 2026-12-02T01:27:38Z, updated 2026-12-02T17:41:57Z, MERGEABLE/CLEAN, **CI NOT YET REPORTED (transient mid-push state at write — do NOT wait for CI)**, 0 reviews). **Prior prescreen rows (head `7821aaa2c7d5e656586f2109d67313c4b452db13`) are already SUPERSEDED** — this recipe consumes #433's paths/structure only, never fixed shas for the bump target; the bump recipe fetches the tip at seat time. Both base `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` == upstream master tip (verified same-turn via `git ls-remote origin refs/heads/master`).
- **Pin `8369a016f` stays HELD.** Nothing in this lane moves it; no bump executed. Bump is gated on: **(a)** #432/#433 land-or-die (terminal state), **(b)** v7/v8 seat batch green at 8369a016f, **(c)** R-c' reseat lands (trio committed) — all three, then a **single** bump straight to then-current tip at seat-clear, never concurrent with the seat lane (morning-pack §8 row B; band-delta-2 §4; repin-status-1; pinbump-1 §3).
- **Anchor surface inherited, not re-screened:** docs/p3-openset-prescreen-2.md (landed 4826366) + docs/p3-432-sym-impact-1.md (landed 9f662b1). #432 TOUCHES 6 anchor files (TObject.cpp + render_util.cpp both restructured; 26/26 #432∩#433 overlap files touched). #433 TOUCHES 60 of 94 anchor files (per the inherited prescreen; anchor-surface composition may have shifted in the force-push); its 17 path-dead rows are **SUPERSEDED** at the new head — the recipe below consumes the NEW `middleware/<library>/src/...` paths with `.c` extensions (verified live this turn at the new head `a033e672…`, §3.2).
- **SUPERSEDED-BY-RE-RESOLVE note (watcher fire):** prior prescreen rows (7821aaa2) are already SUPERSEDED — the recipe consumes #433's paths/structure only, never fixed shas for the bump target; the bump recipe fetches the tip at seat time (`git ls-remote origin refs/heads/master` at seat, never a fixed sha).

## 1. Verify-block (per branch; exact commands; verdict labels per row)

### 1.1 BOTH-MERGE — both PRs landed (order by chronology: #432 FIRST (older, 2026-12-01T13:48:50Z), then #433 (2026-12-02T01:27:38Z))

```bash
gh pr view 432 --json state,mergedAt,mergeCommit,headRefOid   # expect state MERGED, mergeCommit non-null, headRefOid == 600df0d1…
gh pr view 433 --json state,mergedAt,mergeCommit,headRefOid   # expect state MERGED, mergeCommit non-null, headRefOid == a033e672… (live-at-write; re-resolve at seat, never fixed)
git ls-remote origin refs/heads/master                        # TARGET = then-current tip (post-both-merge merge commit); re-resolve at seat, never guess
```

- Verify TARGET contains BOTH PRs: `git log --oneline -5 <TARGET>` shows both merge commits (or `gh api repos/zeroz41/pso-decomp/commits/<TARGET>` shows the two parents/second-parent structure). **5 file-level conflict rows between the two diffs** (`config/GPOE8P/psov3/linked_units.txt`, `docs/architecture.md`, `src/pso/enemy/wolf/TObjEneBm5Wolf.cpp`, `src/pso/map/CsnQuery.cpp`, `src/pso/system/task/TObject.cpp`) — all 5 files still exist at the re-resolved head `a033e672` (contents API, same-turn), but file-level presence in BOTH diffs is inherited from the prescreen and may have shifted in the force-push; line-level `merge-tree` re-run is impossible this lane. **TObject.cpp is the anchor-critical conflict file** — do NOT merge #433 into a tree carrying #432's TObject.cpp rework blindly; if #433's merge reports conflicts against #432's landed tree, STOP (§3.3). GitHub `mergeable=MERGEABLE` per-PR is the only signal; treat conflicts as unresolved, not resolved.
- **Single bump, straight to then-current tip** (one merged batch at seat-clear; pinbump-1 §3): `8369a016f → TARGET`; re-run §1/§2 verification at final TARGET (diff pin→TARGET, not pin→4792e06d5a→…incrementally); fold any additional merged PRs into the SAME bump (pr432-track-1 §3(c)).

### 1.2 SPLIT — one lands, the other dies (two sub-cases)

- **Case A — #432 landed, #433 died (closed unmerged):** TARGET = master tip fetched AT SEAT TIME (contains #432 only) — never a fixed sha. Re-anchor delta = #432's 2 overlap blobs (render_util.cpp, TObject.cpp — l7 ru + l7/l8/tobj slices) + §2 refix rows re-resolved at then-tip; ERA sha256 manifest lines re-run through generator (ControllerInput/ChunkMaterialState/KeyboardKeyState/TObjChara). **#433's 17 path-dead rows do NOT fire** (no re-home).
- **Case B — #433 landed, #432 died:** TARGET = master tip fetched AT SEAT TIME (contains #433 only) — never a fixed sha. **#433 re-homes the era paths** — the recipe must consume NEW paths (§3.2): `middleware/<library>/src/...` with `.c` extensions; the census's 17 path-dead rows are SUPERSEDED. #432's overlap delta does NOT fire.
- `gh pr view 432 --json state,mergedAt,mergeCommit` / `gh pr view 433 --json state,mergedAt,mergeCommit` → expect one MERGED + one CLOSED (not MERGED). `git ls-remote origin refs/heads/master` → TARGET.

### 1.3 NEITHER — both died (closed unmerged)

- `gh pr view 432 --json state` / `gh pr view 433 --json state` → both CLOSED. `gh pr list --state open --limit 100` → empty (or only non-#432/#433). `git ls-remote origin refs/heads/master` → still `4792e06d5a…`.
- **Pin stays HELD at `8369a016f`.** No bump, no seat actions. Refresh prescreen only: re-run the cheap discriminators (state + tip + mergeable + headRefOid + `gh pr diff 432 --name-only | wc -l`) and append the refresh to docs/p3-openset-prescreen-2.md (append-only, own-path); do NOT re-derive the census or re-screen the anchor surface. Bump-condition §1 of pr432-track-1: (b) closed-unmerged → TARGET = `4792e06d5a` **only if both die AND the pinbump-1 recipe applies as-authored** — but the seat lane must still confirm v7/v8 batch green at 8369a016f + R-c' interlock (§5) before the bump fires.

## 2. Per-branch seat recipe (authored; executed at merge-day, not now)

Sequence (single seat event, cap 2, HARD CAP 40 min; one merged batch at seat-clear per morning-pack §8 row B):

1. **Confirm terminal state** — both `gh pr view` rows above; record mergedAt/mergeCommit.
2. **Record TARGET** — `git ls-remote origin refs/heads/master` (read-only) **AT SEAT TIME**; TARGET = then-current tip. **Fetch-tip-at-seat-time, never fixed shas** (the bump recipe never cites a fixed upstream sha as the target; every TARGET row is re-resolved live at the seat). Never guess; re-resolve same-turn at seat.
3. **Fetch tip** — `git -C external/pso-decomp fetch origin master` (read-only; moves remote-tracking ref only).
4. **Submodule detach at tip** — `git -C external/pso-decomp checkout <TARGET>` (detached); then pso-metal gitlink bump: `git add external/pso-decomp` (updates gitlink in the index; commit lands the bump). Confirm `git ls-tree HEAD external/pso-decomp` == `<TARGET>` in the same commit.
5. **Generator dry-run duty at seat, BEFORE any tracked edit** (merge-event SOP law): `git archive <TARGET> | tar -x -C $SCRATCH/tree`; run all six gens with out-paths under `$SCRATCH/out/` (exactly as pinbump-1 §0); require **5/6 green + pump at stop-1** (or 6/6 if the re-basing batch already landed). Pin-control 6/6 must pass first (tree sanity). Any §1 old-side fails count==1 → halt batch, do not paraphrase.
6. **Bump commit** — one merged batch: (a) gitlink bump, (b) §1 typed generator hunks + §2 sheet refix rows in the same commit, (c) pump manifest regen via generator, (d) full run.sh once. All suite meters Δ0 except regen/glue fnv MOVE (g6s/l8 waiver class UNMOVED per 430-1 §1); waiver `93f0e5fa` UNMOVED; gitlink is the one tracked-file move.
7. **Full run.sh at new pin** — `sh host/bringup/run.sh` (once; never concurrent with the seat lane). Expected: all suite meters Δ0 except regen/glue fnv MOVE; menu/genuine suite legs run ONLY through host/gx/preview/preview.sh subjects (§4).

**Expected meter moves per generator (citing band-delta-2 rows):**

| Generator | Expected at new pin | Citing row |
|---|---|---|
| `gen_ladder6_slices.py` | 0 guard edits (green as-is); expected Δ0 fnv (regen MOVE only) | band-delta-2 §3: TextureLoad.cpp/MatrixStack.cpp moved (#430 only); repin-431-1 §2 (6/10) |
| `gen_ladder8_walk.py` | 0 guard edits (green as-is); expected Δ0 fnv | band-delta-2 §3: TObject.cpp/TFontSmallTask.cpp moved (#430); repin-431-1 §2 (4/4) |
| `gen_ladder7_runframe.py` | 1 typed rewrite (GXSetViewport `:153`); expected green | band-delta-2 §1: render_util.cpp −1 net line (`RAD_TO_ANGLE` removed, `AngleUnits.h` added; `set_cull_none` :38→:37, GXSetCullMode count=1); band-delta-2 §3: render_util.cpp + TObject.cpp #430-touched |
| `gen_ladder9_trial.py` | 4 typed rewrites (card_filename `:107`; sync_mode_state `:132`; `ANGLE_DEGREES(30)` ×2 `:152/:153`); expected green | repin-431-1 §2 (6/8 → census-431 correction 5/8: TAdTrialAgreementGC.cpp blob `c63bd37d5` IDENTICAL) |
| `gen_ladder6_logo.py` | 1 typed rewrite (`:57` FOURCC_LE); expected green | repin-431-1 §2 (4/4: SystemBootInit, TLogo, gjSystem.c, GinjaTextureHeader) |
| `gen_input_pump.py` | 4 Class-L hunks (`:93` 89; `:95` pad_slot_state_buffer[90]; `:148` p->timer = 35; `:152` repeat[i].timer = 35); expected 5/6 green + pump at **stop-1** (Class-R: `controller_stuff`→`update_controller_input` + non-lexical body retypes — re-basing pairs NEXT batch, not this bump); ERA sha256 manifest (input_slices.sha256) re-run through generator wholesale (4 ERA lines + per-slice shas); header string `tip 8369a016f` → `tip <TARGET-short>` | band-delta-2 §2: `controller_input_state` content identical, **line-shift +326 (:46364→:46690)**; symbols.txt stale cites (12 doc-cited rows unchanged at pin, none touched by #432 — 432-sym-impact §3c — but line cites stale at tip); repin-431-1 §2 (4/4: ControllerInput/ChunkMaterialState/KeyboardKeyState/TObjChara) |

**Anchor-surface expected moves (both PRs touch the anchor surface):**

- **TObject.cpp literal retype (band-delta-2 §1):** `new THeap(0x7a000, 16)` → `0x10`; 0 net line shift; all 4 sig anchors count=1 at identical lines :280/:506/:572/:641. At #432 head: hand-written `__sinit_TObject_cpp` + 3 DestructorChain globals removed; compiler-generated `__sinit_TObject_cpp` (scope:local); TMainTask.h/TObject.h drop hand-written `__ct__/__dt__` extern "C" shims (432-sym-impact §2). **5 anchor sig rows renamed at #432 head** (432-sym-impact §3d): `__sinit_TObject_cpp__Fv`→`__sinit_TObject_cpp` (scope:local); `main_task_dtor_chain`→`@7` (scope:local); `end_of_render_root_dtor_chain`→`@8`; `keyboard_task_object_dtor_chain`→`@9`; `sqrt_double_zero/half/three`→`lbl_8043F298/2A0/2A8`. `allow_rendering_shadows__7TObjectFv` / `set_render_deferred__7TObjectFv` / `clear_render_deferred__7TObjectFv` unchanged. L7 cites: **−40 head shift, bodies byte-kept** (pinbump-1 §5); l8 dlc slice re-anchors.
- **render_util.cpp (band-delta-2 §1):** −1 net line; `set_cull_none` :38→:37; GXSetCullMode sig count=1. At #432 head: TU merged with render_util_head.cpp + RenderUtilData.cpp (`#define RENDER_UTIL_CPP`, RenderUtilHelpers.h); `sqrt_double_*` constants → `lbl_8043F298/2A0/2A8` (432-sym-impact §2/§3a); splits.txt: render_util.cpp .text `0x801412D0`–`0x80142770`; linked_units.txt drops RenderUtilData.cpp + render_util_head.cpp (absorbed). `set_cull_none :39` survives signature-anchored (pinbump-1 §5); 0 host cites into the two absorbed TUs.
- **symbols.txt stale cites (band-delta-2 §2):** 12 consumed rows unchanged at pin (names/addresses/sizes/types — none touched by #432's symbols.txt diff, 432-sym-impact §3c); line cites stale at tip — `controller_input_state` :46364→:46690 (+326) is the only line-shift among consumed rows; doc-cited rows (e.g. `:46358` in p2-rd-input-1.md) are stale even at the pin (pre-existing errata, carried not re-written). Expected: **all 12 consumed rows survive content-wise; line-cited docs must re-resolve at seat.**
- **TObject.cpp anchor conflict (both PRs):** TObject.cpp is one of the 5 file-level conflict rows — do not merge #433 blindly after #432; treat the 5 rows as unresolved (§1.1).

**#432 re-anchor delta (if #432 merged):** 2 overlap blobs (render_util.cpp, TObject.cpp) re-anchor; ERA sha256 manifest lines re-run through generator; l7/tobj/l8 slices re-verified; CxxRuntime/`__sinit` surface = 0 consumed (432-sym-impact §5); splits.txt re-derived (render_util/TProtocol/TBoss4DarkFalz/TObjEneBm5Wolf); linked_units.txt drops 4 absorbed TUs; config.yml force_active drops hand-written sinit/dtor-chain names + adds compiler-generated `__ct__/__as__` rows; symbols.txt `__sinit_X_cpp__Fv`→`__sinit_X_cpp` (scope:local), dtor chains→anonymous `@N`, `__arraydtor$NN` renumbering, `sqrt_double_*`→`lbl_8043F298/2A0/2A8`, `__sinit_packet_classes_cpp`→`__sinit_TProtocol_cpp`.

**#433 re-home delta (if #433 merged):** recipe consumes NEW paths (§3.2) — the census's 17 path-dead rows are SUPERSEDED; the re-authored inventory must be re-derived at the seat from the new-head file list. Content-gutted headers (SEAT-ONLY): `include/pso/system/memory.h` (keeps only `new[]`/`delete[]` decls + `#include <ginja/memory.h>` + `<ginja/MemoryMove.h>`), `include/pso/render/GinjaTexture.h` (keeps only `find_texture_entry_by_name`), `include/pso/system/AllocatorCallbacks.h` (moved). Host-side `#include` rebases: memory.h/AllocatorCallbacks.h (ladder_test.cpp:47-48, hg3_heap_supply.cpp:34-35, ladder3_test.cpp:74-75, f7_language.cpp:71, font_test.cpp:1224, prs_glue.cpp:3); GinjaTexture.h comment cites (ladder4_gvr_prelude.h:41, ladder4_test.cpp:71, hg2_test.cpp:43, ladder5_test.cpp:131, ladder5_tex_prelude.h:23); AngleLookup.h (ladder9_trial_prelude.h:44, ladder6_tex_prelude.h:12); comment-cite re-types (memory.cpp/memory.h — hg1_windows.h:24, ladder_test.cpp:2/36, hg3_trial_test.cpp:135, hg3_heap_supply.cpp:48, boot_slice.cpp:4).

## 3. Stop-conditions

### 3.1 Never-fire rows

1. **Pin moved off 8369a016f before seat-clear** (`git ls-tree HEAD external/pso-decomp` ≠ `8369a016f…`) → STOP — era-pin rule (row B, #432/#433-held); never chase.
2. **Bump fired before both PRs reach terminal state** (either OPEN/MERGEABLE at firing time) → STOP — hold; refresh prescreen only.
3. **Bump fired concurrently with the seat lane** (v7/v8 batch unreleased; tree dirty; trio uncommitted) → STOP — seat-clear order law (morning-pack §8 row B; pinbump-1 §3); never bounce intermediate tips.
4. **`TARGET` moved since recording** (intermediate tip appeared between verify and firing) → HOLD again, never bounce through intermediate tips; re-verify at the final TARGET (pinbump-1 §4.4).
5. **Waiver sha ≠ `93f0e5fa`** (`git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8`) → STOP-census.
6. **Gitlink ≠ 8369a016f in any pre-bump state** → STOP (row B).
7. **Trio files found staged/committed/missing/unexpected** (`git status --porcelain -- host/` ≠ exactly the 3 trio paths, all ` M`) → STOP collision row — never sweep, never re-derive; escalate.
8. **CI fail at the new tip** (`match-gate` not PASS) → STOP — do not bump a red tip.
9. **5 conflict rows unresolved at the merge-day tree** (any of `linked_units.txt`, `architecture.md`, `TObjEneBm5Wolf.cpp`, `CsnQuery.cpp`, `TObject.cpp`) → STOP — do not merge #433 blindly after #432; treat conflicts as unresolved, not resolved.

### 3.2 #433 middleware/ re-home class (SUPERSEDED inventory — do NOT carry the census's libs/ rows as live authority)

The census's 17 path-dead rows (`libs/ginja/src/...`, `libs/cri/src/...`, .cpp extensions) are bound to the OLD #433 head (b2fea7a5) and are SUPERSEDED at the current head (`a033e672` — force-pushed mid-session; prior `7821aaa2` rows SUPERSEDED too). **The recipe must consume NEW paths with `.c` extensions** (verified live this turn via the contents API at the new head `a033e672…`):

- `middleware/ginja/src/memory.c` (was `src/pso/system/memory.cpp`) — linked_units.txt:1655; `middleware/ginja/include/ginja/memory.h` (keeps only new[]/delete[] decls + `#include <ginja/memory.h>` + `<ginja/MemoryMove.h>`)
- `middleware/ginja/src/MemoryMove.c` (was `src/pso/system/MemoryMove.cpp`) — linked_units.txt:798
- `middleware/ginja/src/TextureLoad.c` (was `src/pso/render/TextureLoad.cpp`) — linked_units.txt:1653
- `middleware/ginja/src/ChunkMaterialState.c` (was `src/pso/render/ChunkMaterialState.cpp`) — linked_units.txt:1411
- `middleware/ginja/src/MatrixStack.c` (was `src/pso/system/MatrixStack.cpp`) — linked_units.txt:1643
- `middleware/ginja/src/StringCharTable.c` (was `src/pso/system/StringCharTable.cpp`) — linked_units.txt:1644
- `middleware/ginja/src/DiscDirectory.c` (was `src/pso/system/DiscDirectory.cpp`) — linked_units.txt:1656
- `middleware/ginja/src/gjSystem.c` (kept `.c`) — linked_units.txt:1650
- `middleware/cri/src/MiddlewareInterruptLock.cpp` (kept `.cpp`) — linked_units.txt:1422; `middleware/ginja/src/TextureState.c`, `GinjaTextureTable.c`, `GinjaModelQueue.c`, `GinjaTextureHeader.c`, `TextureNameExtension.c`, `SceneFog.c` (.c); `middleware/ginja/include/ginja/{GinjaTexture.h, GinjaMaterialState.h, AngleLookup.h, GinjaTextureHeader.h, AllocatorCallbacks.h}`
- **Host-side `#include` rebases must target `middleware/ginja/include/ginja/...`** (`<ginja/memory.h>`, `<ginja/AllocatorCallbacks.h>`, `<ginja/GinjaTexture.h>`, `<ginja/AngleLookup.h>`); era `include/pso/...` headers that were gutted or moved must NOT be re-typed by hand — rebase at the seat from the new-head content.
- **SEAT-ONLY re-derivation**: the 17 path-dead rows + host `#include` rebases + 2 content-gutted headers are re-authored at the seat from the new-head file list; never from this doc's inventory.

### 3.3 Content-conflict rows (5 files)

All 5 census conflict files are present in the new #433 head (`a033e672…`, contents API, same-turn) and in the #432 diff (head `600df0d1`, unchanged); file-level presence in BOTH diffs is inherited from the prescreen and may have shifted in the force-push; line-level `merge-tree` re-run is impossible this lane (new head objects absent locally; fetching refs would move refs — out of bounds for this lane; `mergeable=MERGEABLE` on GitHub is the only signal). **Treat as unresolved, never resolved.**

## 4. FAIL-CLOSED clause (verbatim)

> genuine/menu suite legs run ONLY through host/gx/preview/preview.sh subjects, which export the gitignored local_assets env (GX_MENU_FON etc.); direct binary launches fail CLOSED by design — a missing-asset failure is NOT a code regression, rerun via the subject, never stop the seat on it

Direct binary launches of the suite fail CLOSED by design; a missing-asset failure is not a code regression — rerun via the subject; never stop the seat on it.

## 5. R-c'-reseat interlock

**The trio payload (gx_menu_dl.h / gx_menu_driver.cpp / preview.sh) stays UNCOMMITTED until docs/p3-rc2-retype-1.md lands** (not landed at authoring — disclose). The engine commit 2082ffb (P3-RD-MULTIBIND-1) is LANDED but the stop-datum (0d27f31: menu 17/19, 7 MISMATCH rows, sheet-dispute, R-c' NOT seated) means the trio is uncommitted and the seat is BUSY. Per the landplan §1.1 order (`v5 → T2 → T3 → R-c → T4 → T5` — R-c is a seat action) + SOP deferral law (live build lanes never chase a new tip; bump at seat-clear straight to then-current tip) + morning-pack §8 row B (bump rides seat-clear AFTER v8 batch releases the tree) + repin-status-1 (build seat BUSY while the modified code files stay dirty — bump defers to seat-clear):

**The merge-day bump goes AFTER the R-c' reseat lands.** Sequence: (1) both PRs reach terminal state; (2) v7/v8 seat batch green at 8369a016f; (3) R-c' reseat lands (docs/p3-rc2-retype-1.md lands → trio committed via P3-RC-RESEAT-1 → tree clean → seat-clear); (4) THEN the single bump to then-current tip at seat-clear. No bump fires before the trio is committed and the seat is clear. Do NOT bump mid-seat or chase intermediate tips.

## 6. Discipline + stamp

ZERO-BUILD: no make/ninja/run.sh/preview/binary; python stdlib + object-level git reads + gh (read-only) only. No tracked file edited except this doc. No `-A`, no amend, no push, no kanban, no PR merge/comment/review. Submodule checkout + gitlink untouched (never checked out/switched; `git fetch` read-only only, never at this lane — no refs moved). Disc paths never printed; local_assets path-class only. Identity: Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-mergeday-precode-1.md (1 file).

**Dirt disclosure (write-step HEAD `f2612912`; commit-step HEAD re-resolved same-turn — sibling lanes have moved HEAD since write, e.g. c3ed698 `P3-OLDPOL-REAUDIT-1`; sibling untracked docs continue to be left alone):** 3 sibling-owned M trio files (`host/gx/dl/gx_menu_dl.h`, `host/gx/dl/gx_menu_driver.cpp`, `host/gx/preview/preview.sh` — R-c' seat-lane payload, unstaged, NEVER read/staged/touched); untracked `build/` ×5 (bringup/gxdl/gxwindow/input/vi_branch) + `scratch/` + sibling untracked docs left alone (e.g. `docs/p3-title-queue-census-1.md` — tracked in HEAD now, left alone regardless); **`git diff --cached --stat` is EMPTY — no staged files** (the task's "staged docs/p3-bkt6a-arm-1.md" is STALE: docs/p3-bkt6a-arm-1.md is LANDED at ca78ba8, not staged); no staged sibling content to leave behind. Submodule gitlink `8369a016f` ls-tree verified same-turn.

**Errata rows:**
1. The 5-conflict file-level rows are unverified at the new heads (new #433 head objects absent locally); line-level merge-tree re-run impossible this lane. At the re-resolved head `a033e672` all 5 files still exist (contents API, same-turn); file-level presence in BOTH diffs is inherited from the prescreen (7821aaa2) and may have shifted in the force-push — treat as unverified, not resolved.
2. #432 ancestry of the pin vs the new head is unverified (new head object absent locally); the census's pin-ancestor result is bound to the old head.
3. docs/p3-rc2-retype-1.md is NOT landed at authoring — the trio stays uncommitted; the R-c' interlock holds as a gate.
4. The census's 17 path-dead rows are SUPERSEDED at the current #433 head; §3.2's new-head paths were verified live this turn via the contents API at the re-resolved head `a033e672…` (12 representative paths + linked_units.txt lines + configure.py MIDDLEWARE_FOLDERS); the full 17-row re-derivation is SEAT-ONLY.
5. **Watcher-fire errata:** #433 was force-pushed mid-session — head moved 7821aaa2→a033e672 (39 commits unchanged, 1,130 files, +13,623/−13,577, new commits 002b571a/ac57991b/230d526c/a033e672). All prior #433-bound rows in this doc (and the prescreen's 60-of-94 touch count) are SUPERSEDED; the recipe consumes paths/structure only. CI not yet reported at write — do NOT wait for CI.
