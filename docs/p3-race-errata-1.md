# P3-RACE-ERRATA-1 (integrator, docs only, ZERO-BUILD)

Discrepancy on record: `fe104dc` (P3-A3FIX-SEAT-BRIEF-1) claims own-path add but its stat shows
2 files — `docs/p3-a3fix-seat-brief-1.md` (190) + `docs/p3-t6a-seat-brief-1.md` (156). Cause:
concurrent BK/T6a lane had pre-staged its file into the shared index; the a3-fix lane's plain
`git commit` swept it. Both files legitimate, both lanes disclosed (c620ec4 + 9d68c8e); content
intact; no rewrite (amend forbidden).

LAW (forward): lanes commit with explicit pathspec — `git commit -m MSG -- <own-path>` — never
bare `git commit` after a shared `git add`; never leave staged-but-uncommitted content in the
index at lane end. Integrator audits `git show --stat` vs claims line for every lane commit at
consolidation.

Discipline: zero builds; submodule untouched @8369a016f; own-path add exactly 1 file; no -A, no
amend, no push (this doc), no kanban; Scott Lowry identity; disc paths never printed.
Claims==stat: docs/p3-race-errata-1.md

## APPEND 2026-12-02 (integrator) — wave-3 race, second incident on record

docs/p3-intake-pack-1.md swept into cda1128 (STAMP-3) and 4ac2e7f (intake-pack message rode sibling
census file); b0ecfb4 reset-cleaned, re-landed as 99b5295. Authoritative landings (latest own-path):
intake-pack-1 = d8d730f; title-debt-census-1 = owner's own commit when it lands, else 4ac2e7f with
this disclosure; mergeday-precode-1 = still untracked live lane work, unassigned by design.
Sibling lanes disclosed in-commit; content byte-identical; no rewrite. Re-check:
git show --stat cda1128 4ac2e7f d8d730f 99b5295.

## APPEND 2026-12-02 (integrator) — reseat-seat sweep, third incident on record

579217b (P3-RC-RESEAT STOP datum) bare-committed mid-lane and swept sibling docs/p3-dispatch-pack-2.md;
its message line "explicit pathspec" is FALSE for that commit — disclosure rides fc6dd13, which is the
authoritative own-path landing of dispatch-pack-2 (latest-own-path law). No rewrite. Trio payload state
unchanged by the sweep (docs only). Re-check: git show --stat 579217b fc6dd13.

## APPEND 2026-12-02 (integrator) — fourth + fifth sweep rows

51b8e58 (P3-CAR3-ADJUDICATE-1) carried docs/p3-t3-sliceprediff-1.md bulk (claims 1 file, stat 2 —
sibling disclosed in its own delivery); authoritative sliceprediff landing = 0ebe301 (latest own-path).
7b8f2cc (T5DBLRUN-APPEND) carried docs/p3-postland-anchor-1.md; authoritative = bf7151f disclosure
commit (own-path). All content byte-identical per sibling disclosures; no rewrite. Re-check:
git show --stat 51b8e58 0ebe301 bf7151f.

## APPEND 3 (2026-12-02, integrator) — sixth sweep row

38477ed (P3-WAKECARDS-REFRESH-1) swept sibling dispatch-pack-3's initial staged blob
(claims 1 file, stat 2). Sibling lane self-resolved: authoritative pack-3 landing = 802e71d
with in-message disclosure; sibling commit not amended. Content legitimate both sides;
no rewrite. Re-check: git show --stat 38477ed 802e71d.
