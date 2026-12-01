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
