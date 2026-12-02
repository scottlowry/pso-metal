# P3-RACE-ERRATA-2 — consolidated disclosure: two claims!=stat race commits, 2026-12-01 afternoon wave (docs only, ZERO-BUILD, integrator)

Two sibling lanes bare-committed while other lanes held staged content (shared-index race
class, precedent `docs/p3-race-errata-1.md` @`9b7a105`). Forward law: raced commits are NOT
rewritten; content legitimacy + disclosure govern. Both incidents were self-disclosed by the
lanes; this doc is the integrator adjudication and the authoritative landing-sha assignment.

## Incident 1 — `521b458` (P3-BK-ARM-1)

- Claims line: `docs/p3-bk-arm-1.md (1 file)`. Stat: 3 files — also swept sibling-staged
  `docs/p3-eyeball-pack-1.md` + `docs/p3-t7-arm-1.md`.
- Disclosed by the bk lane itself at `8d96e57` (P3-BK-ARM-1-DISCLOSURE, own-path append).
- Adjudication: swept content verified legitimate and complete at HEAD (eyeball-pack 165L,
  ends `*Claims==stat: docs/p3-eyeball-pack-1.md (1 file)*`; t7-arm 50L, ends own Claims==stat
  + drift-disclosure paragraph). No removal/re-add required (the `92f7064`/`67efe13` pattern
  was the t78 lane's choice; here the docs stand as landed).
- AUTHORITATIVE LANDING SHAS: `docs/p3-bk-arm-1.md` = `521b458` (card text finalized by
  `8d96e57` append); `docs/p3-eyeball-pack-1.md` = `521b458` (swept); `docs/p3-t7-arm-1.md` =
  `521b458` (swept). Future cites of these two docs cite `521b458` — unless the owning lane
  later commits its own revision, in which case the LATEST own-path commit is the landing sha.

## Incident 2 — `930b86c` (P3-WAIVER-AUDIT-1)

- Claims line: `docs/p3-waiver-audit-1.md (1 file)`. Stat: 2 files — also swept sibling-staged
  `docs/p3-t78-postland-1.md`.
- Disclosed in-lane (commit message body) + by the t78 lane: own-path removal `92f7064`
  (no history rewrite) then own-path re-add `67efe13` (final, complete, 206L at HEAD).
- Adjudication: resolved by the t78 lane within law. `docs/p3-waiver-audit-1.md` = `930b86c`;
  `docs/p3-t78-postland-1.md` = `67efe13` (authoritative — pre-deletion copy inside `930b86c`
  is superseded by 1 insertion/2 deletions drift, final content governs).

## Incident 3 (appended 16:06, same wave) — `215d524` (P3-T6B-ARM-1)

- Claims line: `docs/p3-t6b-arm-1.md (1 file)`. Stat: 2 files — also swept sibling-staged
  `docs/p3-t8-arm-1.md` (52L card). Disclosed by the t6b lane itself at `281f4a5`
  (own-path append; sibling staged docs/p3-t6a-arm-1.md left untouched).
- Adjudication: content legitimate; landing shas — `docs/p3-t6b-arm-1.md` = `215d524`
  (+`281f4a5` append), `docs/p3-t8-arm-1.md` = `215d524` (swept; latest own-path commit
  governs if the t8 lane later revises). Tracker `7b8cd6c` carries the same verdict.

## Law reaffirmation for the wave

Every lane commit from here must be `git add -- own-path && git commit -m MSG -- own-path`;
a pathspec commit on a clean own path cannot sweep. Staged sibling content is never touched,
never swept, never "repaired" — wait or report.

Discipline (this doc): own-path add exactly `docs/p3-race-errata-2.md`; explicit-pathspec
commit; no -A, no amend, no kanban, no builds; working tree reads of staged sibling content
not performed; all shas above merge-base --is-ancestor of HEAD `98aa432`-chain verified
same-turn via git log; submodule untouched; disc paths never printed; Scott Lowry identity.

*Claims==stat: docs/p3-race-errata-2.md (1 file)*
