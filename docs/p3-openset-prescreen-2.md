# P3-OPENSEET-PRESCREEN-2 — open-PR pre-screen vs port anchor surface (ZERO-BUILD, read-only, no adoption)

**ZERO-BUILD:** no make/ninja/run.sh/binary; read-only `gh` (list/view/diff/api only); no push, no comment, no review, no merge, no close, no open; decomp checkout untouched (no refs fetched, no branches moved, no checkout-switch; object reads only via gh); pso-metal tracked edits: this doc only. Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` untouched; sibling docs untouchable; the dirty trio (`host/gx/dl/gx_menu_dl.h`, `host/gx/dl/gx_menu_driver.cpp`, `host/gx/preview/preview.sh`) is the seat lane payload — not touched. Identity: Scott Lowry (Scott@ScottLowry.net). Claims==stat: docs/p3-openset-prescreen-2.md (1 file).

## 0. Rollup

- **Total open set (live, this turn): 2 PRs** — #432 (Elias843, `-sym` static initializers) and #433 (Elias843, middleware folder re-org).
- **Census-covered at old heads: 2/2** (both #432 and #433 were screened in `docs/p3-433-census-1.md`).
- **Both are STALE at their current heads** — both got new commits after the census was written (watcher-fired, same day): #432 908a104e5…→600df0d1… (20→23 commits, 65→73 files), #433 b2fea7a5…→7821aaa2… (36→39 commits, 1124→1129 files, **retitled**). Per this lane's discipline, the inherited census authority is NOT re-derived; the cheap discriminating checks are re-run at the current heads only (below) and the census row is marked SUPERSEDED-PRESCREEN where the delta moves a HOLD-STILL premise.
- Pin `8369a016f` stays **HELD**. Nothing in this lane changes that.

## 1. Method (cheap discriminators only, no full census re-derivation)

- `gh pr list --state open --limit 100 --json number,title,author,headRefOid,mergeable` → exactly 2 open PRs.
- Per PR: `gh pr view --json …` (headRefOid, commits, additions/deletions/changedFiles, mergeable, baseRefOid, state, title), `gh pr diff <n> --name-only` for #432 (73 files — `gh pr diff` works under the 300-file cap for #432; #433 exceeds it, so #433's file list was pulled via `gh api repos/zeroz41/pso-decomp/pulls/433/files?per_page=100&page=N` ×12 pages = **1129 files, matches changedFiles**), `gh pr checks` for CI, and the files API `status`/`previous_filename` fields for the rename/add/delete/modify counts.
- Anchor-home surface = the census §2.1 (47 era files) + §2.2 (header homes) table set, deduped → **94 files** (built by hand from the census, not re-derived).
- Overlap = the census's 26-file #432∩#433 set was NOT re-derived; the **current** #432∩#433 overlap was re-computed live at the current heads (both file lists pulled this turn) and is reported alongside.

## 2. Rows

### #432 — `Build the game code with -sym on and let the compiler generate the static initializers`

- **Number/author:** 432 / Elias843 (same as census)
- **headRefOid (CURRENT):** `600df0d16cae897c1eaee839504b10a25ce11324` — census head was `908a104e50a75e5ff15307d2b176ebece8407d53` (STALE)
- **State:** OPEN · mergeable: MERGEABLE · baseRefOid `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` (== upstream tip) · 23 commits (census: 20) · 73 files (census: 65) · +2,107/−2,433 (census: 65 files) · CI `match-gate` **PASS** (run 46885000908)
- **Overlap vs anchor surface (94 files): TOUCHES — 6 files**: `include/pso/render/render_util.h`, `include/pso/system/CxxRuntime.h`, `include/pso/system/task/TMainTask.h`, `include/pso/system/task/TObject.h`, `src/pso/render/render_util.cpp`, `src/pso/system/task/TObject.cpp`
- **#432∩#433 overlap (current heads): 26 files** — same count as the census's 26, but the composition has changed (census never enumerated the 24 unnamed ones, so membership is NOT compared; the two census-named anchor overlap files — **`src/pso/system/task/TObject.cpp`** and **`src/pso/render/render_util.cpp`** — are both still in the current 26).
- **Merge-threat to held pin `8369a016f`: YES** — `src/pso/system/task/TObject.cpp` is a held-pin-era anchor home (l7/l8/tobj), and the `-sym` build-flag change class is the kind that touches many files (73 files / +2,107/−2,433 at the new head, vs the census's 65-file shape). Ancestry of the pin vs the new head is **NOT verified locally** (new head object is absent from the local object store; fetching refs in the checkout would move refs — out of bounds for this lane). Census-verified pin-ancestor only at the OLD head.
- **Verdict: TOUCHES — HOLD the pin.** Do not bump. The `-sym` class plus the TObject.cpp anchor home means a bump-to-then-tip would ride this PR's rework, not the pinbump-1 recipe.

### #433 — `Move each middleware library into its own folder under middleware/ and build it with its own flags`

- **Number/author:** 433 / Elias843 (same as census)
- **Title:** RETITLED — census title was "Move the middleware into libs/<library> and build each library with its own flags" → current title is the `middleware/` form.
- **headRefOid (CURRENT):** `7821aaa2c7d5e656586f2109d67313c4b452db13` — census head was `b2fea7a5b777f3151a38cd6bf65f53481d49f244` (STALE)
- **State:** OPEN · mergeable: MERGEABLE · baseRefOid `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` (== upstream tip) · 39 commits (census: 36) · 1,129 files (census: 1,124) · +13,526/−13,475 (census: +12,538/−12,777) · CI `match-gate` **PASS** (run 46910487627)
- **File class split (current head, files API):** 362 renamed / 719 modified / 31 added / 17 removed (census: 367/719/26/12)
- **Overlap vs anchor surface (94 files): TOUCHES — 60 files** (28 renamed via `previous_filename` + 32 appearing at old paths in the diff). The 34 anchor files NOT in the diff: `include/pso/effect/particle/TParticleCtrl.h`, `include/pso/map/FloorResourceCallbacks.h`, `include/pso/math/AngleUnits.h`, `include/pso/object/TObjSinBoard.h`, `include/pso/object/base/TObjChara.h`, `include/pso/render/ScreenSpriteDraw.h`, `include/pso/render/render_util.h`, `include/pso/system/ArrayCount.h`, `include/pso/system/AsyncFileRead.h`, `include/pso/system/ControllerInput.h`, `include/pso/system/ControllerInputState.h`, `include/pso/system/CxxRuntime.h`, `include/pso/system/FourCC.h`, `include/pso/system/MainPhaseState.h`, `include/pso/system/TGStream.h`, `include/pso/system/THeap.h`, `include/pso/system/TScreenFadeController.h`, `include/pso/system/prs.h`, `include/pso/system/task/TMainTask.h`, `include/pso/system/task/TObject.h`, `include/pso/ui/TLogo.h`, `include/pso/ui/font/TFontSmallTask.h`, `include/pso/ui/frontend/TAdSinglePlyChrSelectGC.h`, `include/pso/ui/frontend/TAdVIConfigGC.h`, `include/pso/ui/keyboard/KeyboardKeyState.h`, `include/pso/ui/keyboard/SystemBootInit.h`, `src/pso/audio/SoundRequests.cpp`, `src/pso/system/THeap.cpp`, `src/pso/system/prs.cpp`, `src/pso/ui/frontend/CardLoadSequenceState.cpp`, `src/pso/ui/frontend/TAdMultiChgGameModeGC.cpp`, `src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp`, `src/pso/ui/frontend/TAdTimeSetGC.cpp`, `src/pso/ui/window/TWindowSubStatusDisp.cpp`
- **#432∩#433 overlap (current heads): 26 files** — count unchanged from census; the census-named anchor overlap files `src/pso/system/task/TObject.cpp` and `src/pso/render/render_util.cpp` both survive in the set. Other current members (new or re-formed since census): `config/GPOE8P/psov3/{config.yml,linked_units.txt,splits.txt,symbols.txt}`, `configure.py`, `docs/architecture.md`, `include/pso/network/TLobby.h`, `tools/link_units.py`, `src/pso/{boss/darkfalz/TBoss4DarkFalz_States.cpp, enemy/gibon/TObjEneBm5GibonU.cpp, enemy/panarms/TObjEnePanBARA.cpp, enemy/panarms/TObjEnePanarms.cpp, enemy/wolf/TObjEneBm5Wolf.cpp, item/TItem.cpp, map/CsnQuery.cpp, network/GuildCardRecord.cpp, network/TLobby.cpp, npc/TNpcPlayer.cpp, object/ambient/TObjCGrass.cpp, object/base/TObjMotion.cpp, object/lobby/LobbyGoGoBall.cpp, player/TObjPlayer.cpp, render/render_util.cpp, system/scene/OfflineGameScene.cpp, system/task/TObject.cpp, ui/hud/TMainCursor.cpp}`
- **5 merge-tree conflict rows — SURVIVE at the file level, line-level unverifiable this lane:** all 5 census conflict files are still in BOTH diffs at the current heads — `config/GPOE8P/psov3/linked_units.txt`, `docs/architecture.md`, `src/pso/enemy/wolf/TObjEneBm5Wolf.cpp`, `src/pso/map/CsnQuery.cpp`, `src/pso/system/task/TObject.cpp`. The census's `git merge-tree --write-tree` re-run is NOT possible this lane: the new #433 head is absent from the local object store and fetching refs would move refs in the checkout (out of bounds). GitHub's `mergeable=MERGEABLE` at the new head is the only conflict signal available; treat the 5-row conflict as unverified-at-the-new-head, not resolved.
- **Path-dead rows — SUPERSEDED-PRESCREEN:** the census's 17 path-dead recipe rows are bound to the old `libs/<library>/src/...` paths. The new head re-homes to **`middleware/<library>/src/...` with `.c` extensions** (e.g. `libs/ginja/src/TextureLoad.cpp` → `middleware/ginja/src/TextureLoad.c`; `MemoryMove.cpp` → `middleware/ginja/src/MemoryMove.c`; `memory.cpp` → `middleware/ginja/src/memory.c`; `.h` files kept `.h`; `MiddlewareInterruptLock.cpp` kept `.cpp` at `middleware/cri/src/MiddlewareInterruptLock.cpp`). The content-gutted header rows (`include/pso/system/memory.h` → `middleware/ginja/include/ginja/memory.h`, etc.) are re-formed at the new head. **The census's `libs/...` path-dead inventory is stale — re-author at the seat, not here.**
- **Verdict: HOLD-STILL-STRONGER — census row SUPERSEDED-PRESCREEN.** The HOLD-STILL premise (#433 re-homes the era paths the pinbump machinery cites) holds and is *strengthened* by the delta (retitle + `.c` conversion + middleware/ rename + 17 removed/31 added files), but the census's specific path-dead rows, rename-similarity figures and conflict line-level verdicts are bound to the old head and are NOT carried as live authority. Bumping straight to `4792e06d5a` is still correct **only if #432 AND #433 both die**; the moment either merges, the bump target and the pre-authored inventory change again.

## 3. Bottom line

- Open set: 2/2 census-covered at old heads; both heads moved (retitled #433, grown #432); both OPEN, MERGEABLE, CI-pass.
- **#432: TOUCHES anchor surface (6 files incl. TObject.cpp + render_util.cpp, the census's two named anchor overlap files). Merge-threat: YES. Pin: HELD.**
- **#433: TOUCHES anchor surface (60 of 94 files). The census's 26 overlap files, 5 conflict rows and 17 path-dead rows are superseded-prescreen at the new head (`middleware/` + `.c`). Pin: HELD.**
- Pin `8369a016f` stays HELD. Nothing in this lane moves it; no bump, no adoption, no tracked-file edit beyond this doc.

## 4. Errata rows (emitted, not carried silently)

1. **#432 ancestry of the pin vs the new head is unverified** — new head object absent locally; the census's `merge-base --is-ancestor` result is bound to the old head. Do not carry it as live authority.
2. **#433 5 merge-tree conflicts are unverified at the new head** — file-level presence confirmed in both diffs; line-level `merge-tree` re-run impossible this lane (no refs fetched). `mergeable=MERGEABLE` on GitHub is the only signal; treat conflicts as unresolved, not resolved.
3. **The 26-file #432∩#433 overlap count is unchanged (26) but composition has changed** — census never enumerated the unnamed 24, so membership cannot be diffed; only the two census-named anchor files (TObject.cpp, render_util.cpp) are confirmed still present.
4. **Anchor-surface touch count (60/94 for #433) is computed on old-path `previous_filename` + old-path filename intersection** — renamed files counted once by old path; files renamed to `middleware/` paths are not double-counted.
5. **#433's title is retitled** — any downstream citation of the old title ("libs/<library>") is stale.
6. **`gh pr diff 433` fails (HTTP 406, >300 files)** — #433's file list came from the files API (paginated ×12), not from `gh pr diff`. #432's list came from `gh pr diff --name-only` (73 files, under cap).

## 5. Re-bind note — 2026-12-02 (P3-OPENSEET-REBIND-3, freshness bookkeeping, NOT a gate change)

**Scope/lane:** ZERO-BUILD, read-only `gh` (list/view/api only), append-only; no landed rows rewritten; pin `8369a016f` untouched; no bump, no adoption. **Freshness bookkeeping, not a gate change:** the bump recipe consumes the fetch-tip-at-seat-time (`git ls-remote origin refs/heads/master` at seat, never a fixed sha) — these rows are freshness bookkeeping only and change nothing about the held pin.

### Current heads (live, this turn — `gh pr view` + `gh api pulls/{n}`)

- **#432** (Elias843, `-sym` static initializers): headRefOid `600df0d16cae897c1eaee839504b10a25ce11324` — **UNCHANGED** since the prescreen/precode rows; **OPEN** · mergeable **MERGEABLE** · state OPEN · base `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` (== tip) · 23 commits · 73 files · `match-gate` **PASS** (run 46885000908) · updated 2026-12-02T12:53:51Z.
- **#433** (Elias843, middleware re-org, **retitled**): headRefOid `a033e672b6beb6f70c91265a62bf5edf447989ef` — **UNCHANGED since the precode re-bind** (7821aaa2→a033e672 force-push was consumed by `docs/p3-mergeday-precode-1.md` (0801757); no new movement since). **OPEN** · mergeable **MERGEABLE** · state OPEN · base `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` (== tip) · 39 commits · **1,130 files** · +13,623/−13,577 · updated 2026-12-02T17:41:57Z · **CI NOT YET REPORTED** (`gh pr checks 433` → "no checks reported on the 'middleware-libs' branch"). Title: "Move each middleware library into its own folder under middleware/ and build it with its own flags".

### Overlap count delta vs prior rows

- **#432∩#433 overlap:** prior rows = **26 files** (prescreen @7821aaa2, unchanged count vs census; precode inherits 26/26 as stale/inherited, composition unverified). **No fresh count at this head** — the conditional re-pull (files API + intersect vs the census's 26-file set) was **SKIPPED** because #433 head == `a033e672…` (unchanged since the precode re-bind, per the task gate). Carry 26 as **last-known, composition unverified** at this head.
- **#433 anchor-surface touches (of 94):** prior rows = **60/94** (prescreen @7821aaa2). **UNVERIFIED at a033e672** — the precode doc inherits it flagged as possibly shifted in the force-push (1129→1130 files, 39 commits, 4 new commits 002b571a/ac57991b/230d526c/a033e672).
- **#432 anchor-surface touches (of 94):** **6 files** (prescreen @600df0d1 — head unchanged, still current; 6 incl. `src/pso/system/task/TObject.cpp` + `src/pso/render/render_util.cpp`, the two census-named anchor overlap files).
- **5 merge-tree conflict files:** all 5 (`config/GPOE8P/psov3/linked_units.txt`, `docs/architecture.md`, `src/pso/enemy/wolf/TObjEneBm5Wolf.cpp`, `src/pso/map/CsnQuery.cpp`, `src/pso/system/task/TObject.cpp`) remain present in both diffs at their current heads (presence inherited from the prescreen/precode; file-level presence in the #433 force-push is contents-API-verified at a033e672 per precode §3); line-level `merge-tree` re-run remains impossible this lane. Treat as **unverified, never resolved**.

### Verdict

**HOLD premise STANDS** — both PRs remain OPEN/MERGEABLE, #433's `middleware/` + `.c` re-home still re-homes the era paths the pinbump machinery cites, and the 5-conflict/anchor-touch shape is unchanged in substance; pin `8369a016f` stays HELD. No gate change; no bump; freshness bookkeeping only.
