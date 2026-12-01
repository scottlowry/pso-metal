# P3-PR432-TRACK-1 — pin-bump GO trigger track sheet (docs only, own-path, ZERO-BUILD, read-only upstream via gh api)

Observation window: `2026-12-01T16:00:43Z`–`2026-12-01T16:02:43Z` (UTC, `date -u` this lane). All upstream reads object-level/API only: no checkout, no fetch, no comment/review/approval/merge. pso-metal submodule gitlink and dirty sibling-lane files untouched.

## 0. Baseline anchors
- pso-metal gitlink (current pin, `git ls-tree HEAD -- external/pso-decomp`): `8369a016f5f2ca900945c77e2c43a31989e13975`.
- Upstream `zeroz41/pso-decomp` master tip (`gh api git/ref/heads/master`): `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5`.
- `compare/4792e06d5a...master` → status `identical`, ahead_by `0`: **zero upstream commits after 4792e06d5a**.
- Pre-authored recipes: `docs/p3-pinbump-1.md` LANDED (2a1b37d, TARGET-parameterized 8369a016f→then-tip, authored when tip==4792e06d5a). `docs/p3-pinbump-classr-1.md` **NOT LANDED** (no matching file in docs/ this turn) — STOP-1 pump Class-R rebase still unauthored.

## 1. PR #432 current state (verbatim counts, gh api)
- **State: OPEN.** Title "Build the game code with -sym on and let the compiler generate the static initializers", author Elias843, created 2026-12-01T13:48:50Z, updatedAt 2026-12-01T13:53:26Z.
- head `908a104e50a75e5ff15307d2b176ebece8407d53` (20 commits, unchanged since prescreen), base `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` (== tip), 65 changed files, +1452.
- `mergeable=MERGEABLE`, `mergeStateStatus=CLEAN`, `reviewDecision=""` (no review submitted).
- Review comments: **0**. Issue comments: **1** — `github-actions` bot only: "✅ CI passed · `908a104e50`" (Build+DOL SHA-1 ✅, no regressions ✅, linked units link ✅, symbols.txt ✅; Linked units 1,786→1,783 **−3**; debt 2,886→2,798 **−88**; hand-written static initializers 11→**0**). Timeline: 20 `committed` + 1 `commented` (bot). **Maintainer (zeroz41) signal: none — no review, no comment, no approval.** CI rollup: `match-gate` COMPLETED/SUCCESS.
- Same-day merge velocity (#430/#431 pattern: open→merged in hours) still holds as prior; #432 sat OPEN ~2h12m at observation with CLEAN state.

## 2. New upstream PRs since 4792e06d5a + anchor-surface relevance
Enumerated `gh pr list --state all --limit 12`: #432 is the highest/newest number; no PR opened after #432; #431/#430 already consumed in census-431/prescreen. **New PRs since base 4792e06d5a: exactly #432 itself.**
- #432 vs consumed era-input blob table (p3-pinbump-1.md §1, 28 rows): overlap = **2 files** — `src/pso/render/render_util.cpp` (l7 ru) and `src/pso/system/task/TObject.cpp` (l7+tobj+l8 dlc). Their pin→tip tip-column blob shas (`c622f6464`, `35c47564a`) are **stale in the merged branch**; l7 slice + tobj/l8-dlc cites need re-verify at then-tip.
- Non-overlapping #432 surface (headers, -sym build flags, static-initializer removal ×11, extern-"C" −13) touches no queued-sheet blob row; pump Class-R STOP-1 surface (`ControllerInput.cpp` controller_stuff→update_controller_input rename) is **not further touched** by #432's 65-file list.

## 3. GO trigger — exact bump conditions
Single bump of pso-metal gitlink `8369a016f` → TARGET, where TARGET is decided by #432's terminal state (bump waits for seat-clear post-v8 per prescreen HOLD; this sheet defines the trigger only, no bump executed):
- **(a) #432 merged** → TARGET = master tip at bump time (contains 432). Re-anchor under merged branch: pinbump §1 guard hunks all still authored vs 4792e06d5a — #432 adds a further re-anchor pass on the **2 overlap blobs** (render_util.cpp, TObject.cpp: new shas, possible line shifts feeding l7/tobj/l8 slices) + §2 cite-refix rows re-resolved at then-tip; ERA sha256 manifest lines (ControllerInput/ChunkMaterialState/KeyboardKeyState/TObjChara) re-run through generator (only re-derivable, never hand-edited).
- **(b) #432 closed unmerged** → TARGET = `4792e06d5a` exactly; p3-pinbump-1.md applies **as-authored** (its tip column == TARGET; zero re-anchor work).
- **(c) new merged PR(s) after #432** (any author, incl. stacked on #432) → fold into **same bump**: TARGET = then-tip at bump time; re-run §1/§2 verification at final TARGET — diff pin→TARGET, not pin→4792e06d5a→…incrementally.
- Class-R recipe (`p3-pinbump-classr-1.md`): not landed; when authored it must pin TARGET per branch — under (b) anchored at 4792e06d5a directly; under (a)/(c) author at then-tip from the start.
- Check before firing: `gh api repos/zeroz41/pso-decomp/git/ref/heads/master` (TARGET truth) + `gh pr view 432 --json state,headRefOid,mergeable` (branch pick). Never guess; never write to upstream.

## 4. Verdict
HOLD continues — trigger not fired (OPEN as of observation). Cheap re-check cadence: state + master tip only; §2 overlap list (2 blobs) is the only re-anchor delta the merged branch imposes beyond p3-pinbump-1.md as-authored.

Claims==stat: this file alone (docs/p3-pr432-track-1.md, 1 file); Scott Lowry identity; no -A, no amend, no push; submodule checkout+gitlink untouched; sibling-owned dirty files untouched.

---

## §TRACK-2 — refresh at `2026-12-01T20:21:49Z` UTC (append-only, same file; same protocol: gh api + read-only `git ls-remote`, zero writes upstream, HEAD a28f2e1 verified same-turn at write AND commit step)

### 1. PR #432 current state (verbatim, `gh pr view 432 --json state,mergedAt,mergeCommit,headRefOid,mergeable`)
- **state OPEN** · mergedAt `null` · mergeCommit `null` · headRefOid `908a104e50a75e5ff15307d2b176ebece8407d53` (**unchanged** since TRACK-1) · mergeable `MERGEABLE`. updatedAt `2026-12-01T13:53:26Z` — no upstream activity on the PR since the TRACK-1 window.
- Issue comments (`gh api repos/zeroz41/pso-decomp/issues/432/comments | jq length`): **1** — same single `github-actions` CI-pass bot comment; review comments unchanged (0). Maintainer (zeroz41) signal: still **none** — no review, no comment, no approval. #432 has now sat OPEN ~6h33m at observation with unchanged head.

### 2. New upstream PRs since 4792e06d5a + tip movement
- `gh pr list --repo zeroz41/pso-decomp --state all --limit 10`: #432 remains highest/newest number; **no PR opened after #432**; #431 (MERGED 05:13:33Z, base da80bba993)/#430/#429…/#424 all at-or-before the 4792e06d5a era (already consumed), #423 CLOSED. **New PRs since base 4792e06d5a: still exactly #432 itself.**
- `git ls-remote origin refs/heads/master` (read-only, allowed): `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` — **tip has NOT moved** since TRACK-1; zero merges moving tip. pso-metal gitlink `8369a016f` untouched.

### 3. Bump-condition state line (vs §3 rules of this sheet)
- (a) merged → bump to then-tip: **NOT FIRED** (OPEN). (b) closed unmerged → bump `4792e06d5a`: **NOT FIRED**. (c) fold new merged PRs into same bump: **nothing to fold** (no new merges, tip stationary). → **HELD**.

### 4. Verdict
- **HELD — #432 OPEN at unchanged head `908a104e50`, master tip stationary at `4792e06d5a`, maintainer signal zero; tip NOT moved, so no LOUD flag: seat-4 pin expectations at `8369a016f` stand, and any bump still rides post-seat per morning-pack §8 row B.** Cheap re-check cadence unchanged: `pr view 432 --json state` + `ls-remote refs/heads/master` only.

Claims==stat: this file alone (docs/p3-pr432-track-1.md, append-only, 1 file); Scott Lowry identity; no -A, no amend, no push; submodule checkout+gitlink untouched; live sibling docs/p3-rc-consolidate-1.md stayed out.

---

## §TRACK-3 — refresh at `2026-12-01T22:28:44Z` UTC (append-only, same file; same protocol: gh api + read-only `git ls-remote`, zero writes upstream)

### 1. PR #432 current state (verbatim, `gh pr view 432 --json state,mergedAt,mergeCommit,mergeable,headRefOid`)
- **state OPEN** · mergedAt `null` · mergeCommit `null` · headRefOid `908a104e50a75e5ff15307d2b176ebece8407d53` (**unchanged** since TRACK-1/2) · mergeable `MERGEABLE`.
- Issue comments (`gh api repos/zeroz41/pso-decomp/issues/432/comments | jq length`): **1** — same single `github-actions` CI-pass bot comment; review comments (`gh api repos/zeroz41/pso-decomp/pulls/432/reviews | jq length`): **0**. Maintainer (zeroz41) signal: still **none** — no review, no comment, no approval.
- Time since open: created `2026-12-01T13:48:50Z`; now `2026-12-01T22:28:44Z` → **~8h40m OPEN**, zero head movement, zero new comments/reviews since TRACK-2 (~2h07m ago).

### 2. New upstream PRs since 4792e06d5a + tip movement
- `gh pr list --repo zeroz41/pso-decomp --state all --limit 12`: #432 remains highest/newest number; **no PR opened after #432**; #431 MERGED 05:13:33Z, #430 MERGED 01:21:26Z, #429/#428/#427/#426/#425/#424 all MERGED, #423 CLOSED, #422 MERGED, #421 CLOSED — all at-or-before the 4792e06d5a era (already consumed). **New PRs since base 4792e06d5a: still exactly #432 itself.**
- `git ls-remote origin refs/heads/master` (read-only): `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` — **tip has NOT moved** since TRACK-1/2; zero merges moving tip. pso-metal gitlink `8369a016f` untouched; zero upstream writes this turn.

### 3. New-band seed census — NOT TRIGGERED (#432 not merged)
- No merged band since 4792e06d5a (tip stationary, #432 open): no new-band seed census applies. #432's own overlap (2 files vs consumed era blob table — `src/pso/render/render_util.cpp` l7-ru, `src/pso/system/task/TObject.cpp` l7+tobj+l8-dlc) remains the only re-anchor delta IF #432 merges; bump-recipe impact (p3-pinbump-1.md §1/§2 rows re-anchor at then-tip; ERA sha256 manifest lines for ControllerInput/ChunkMaterialState/KeyboardKeyState/TObjChara re-run through generator) unchanged from TRACK-1/2.

### 4. Velocity signal (open-path branch of the sheet)
- #431: opened 05:05:19Z, merged 05:13:33Z → **~8min** (same-day pattern, zero maintainer signal). #430: 18:10:28Z→01:21:26Z (~7h11m). #432: opened 13:48:50Z, still OPEN at ~8h40m with **zero maintainer signal, zero head movement** — well past the #431 same-day merge pattern (8min) and past #430's ~7h11m too; it is outrunning the velocity pattern but remains CLEAN/MERGEABLE. No LOUD flag — seat-4 pin expectations at `8369a016f` stand.
- **Next-check recommendation:** cheap cadence unchanged — `gh pr view 432 --json state,headRefOid` + `git ls-remote origin refs/heads/master` (both observed, both cheap, both read-only); re-run this §TRACK-3 in ~4h or on any upstream activity, whichever first. Do NOT fire bump while OPEN; do NOT bump `4792e06d5a` (that is only the closed-unmerged branch).

### 5. Bump-condition state line (vs §3 rules of this sheet)
- (a) merged → bump to then-tip: **NOT FIRED** (OPEN). (b) closed unmerged → bump `4792e06d5a`: **NOT FIRED**. (c) fold new merged PRs into same bump: **nothing to fold** (no new merges, tip stationary). → **HELD**.

### Verdict
- **HELD — #432 OPEN at unchanged head `908a104e50`, master tip stationary at `4792e06d5a`, maintainer signal zero, velocity pattern outrun (~8h40m vs #431's ~8min).** No new-band census applies; seat-4 pin expectations at `8369a016f` stand; any bump still rides post-seat per morning-pack §8 row B.

Claims==stat: this file alone (docs/p3-pr432-track-1.md, append-only, 1 file); Scott Lowry identity; no -A, no amend, no push; submodule checkout+gitlink untouched; sibling docs stayed out.
