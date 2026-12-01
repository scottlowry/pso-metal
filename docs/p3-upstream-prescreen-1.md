# P3-UPSTREAM-PRESCREEN-1 — open-queue pre-screen vs era-anchor surface (ZERO-BUILD)

Provenance: authored at pso-metal HEAD 63c9ca6 (moved c7a16ba→63c9ca6 mid-turn, v8 seat live —
disclosed; HEAD-object reads via `git show` only, dirty worktree untouched, own-path commit,
no -A/amend/push). Submodule detached @8369a016f, gitlink untouched. Upstream reads: gh
authenticated + local object reads in pso-decomp worktree (both band shas present, no fetch).

## 1. Queue facts (same-turn double-check: REST length + search total)

- **OPEN PRs at zeroz41/pso-decomp: 0.** REST `pulls?state=open` length=0 AND search
  `is:pr is:open` total_count=0; re-verified same-turn at authoring — still 0.
- Upstream tip = `da80bba99` "Name constants and write literals by what they mean" (#430,
  Elias843, merged 2026-12-01T01:21Z). Pin→tip = exactly **1 commit** (`rev-list --count`=1).
- **Cap trap confirmed empirically:** `gh pr view 430 --json files | length` = **100** (capped);
  true band = **1255 files, +17645/−16599** (`git diff --shortstat` at object level; matches
  p3-repin-430-1 §0). All counts below are git-object-derived, never gh-file-list-derived.
- CONFLICTING PRs: none possible — queue empty. Mergeable/checks sweep: vacuous.

## 2. Era-anchor surface (machine-derived at pso-metal HEAD)

65 era-path literals across 14 operating files (gen_*.py + bringup/link/gx_dl/input/vi_branch
mk + run.sh); **34 of them changed inside the band**. 25 host era-include edges: 0 dead at tip
(v8 census). 6 prelude-header era cites: 0 changed. Row = the sole unconsumed upstream delta
(open queue contributes no rows):

| delta | era files touched | readers (of our 9 gens + glue) | predicted v-next-band impact |
|---|---|---|---|
| #430 = **v8 band** 8369a016f→da80bba99 | 34/65 anchor paths (M1250/A5; 5 new macro headers incl. FourCC.h/IntLimits.h/ArrayCount.h) | fs 1/1, hg2 5/5, g7 11/13, g9 5/8, g6logo 4/4, pump 4/4 (all FAIL-at-tip → typed retypes in p3-repin-430-1 §2); g8 4/4-touched-but-PASS, g6slices 6/10 PASS, waivers 0 (B4 byte-identical) | **body-drift, already typed**: 6/9 gens FAIL raw at tip → 9/9 PASS under §2 set; glue: bringup 1 RED (ladder4_gvr `case 0x58494247:` dead → F7-9 FOURCC_LE GBIX), link.mk/gx_dl/input/vi light-or-none |

symbols.txt: 21 rename pairs in band, fleet grep 0 hits — no anchor-surface reach (v8 census §0).

## 3. scottlowry ship-queue state

- scottlowry OPEN PRs: **0** (search total_count=0). Ship queue fully drained: #430 merged
  upstream today at tip; our #423/#421/#420 closed UNMERGED 2026-11-29 (absorbed into the
  #424/#425/#427 clean-wave lineage). 2 of last 15 upstream commits carry author "Scott Lowry"
  (our landed work). Nothing of ours awaiting merge → no stale-branch cleanup pending beyond
  normal fork-prune.

## 4. Recommendation

Expect exactly ONE band next: the v8 bump 8369a016f→da80bba99 (#430 naming wave), already
censused, dry-run-verified and seat-ready per p3-repin-430-1 — with v8 chained after the v7
seat-residue batch lands green at the pin. The open queue being empty means tonight's
unanticipated-drift risk from *queued* work is zero: no PR exists that can merge and move the
tip before v8 seats, so pre-author effort should NOT chase speculative bands; upstream rhythm
(last 15 commits: zeroz 7 / Elias 6 / Scott 2) says a new wave (#431+) can fire any hour, and
when the watcher daemon prints its first PR-EVENT, the machine rows above plus the 65-path
literal surface give instant band classification (new-merge file list ∩ anchor paths → impact
class without re-discovery). While seats are blocked, pre-author: (a) a v9 contingency sheet
that reruns this ∩-check against the then-tip on event, (b) nothing else upstream-shaped —
better paper value sits in non-upstream lanes. No new pins, guards, or recipes needed tonight
for the empty queue.

Claims==stat: docs/p3-upstream-prescreen-1.md
