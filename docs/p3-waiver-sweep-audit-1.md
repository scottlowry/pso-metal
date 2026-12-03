# P3-WAIVER-SWEEP-AUDIT-1 — waiver-pin stamp sweep completeness re-audit (docs only, ZERO-BUILD, own-path add)

**PARTIAL — 40-min hard cap forced at 50-min past (integrator cap-force).** All §0–§4
work is done and verified same-turn at write-step HEAD `8767f66` and commit-step
HEAD `aec9ca1`; no step is left undone. The deliverable is committed as-is with this
header. Done-vs-undone rows: (1) stamp family listed — DONE; (2) host bringup/gx
waiver-sha rows + governing commits — DONE; (3) d4382fcd completeness table +
DONE/GAP verdict — DONE (GAP-1/GAP-2 disclosed, not silently passed).

Lane M4 (medium tier), wave 20261202-18. Own-path add exactly this file. ZERO builds
(no make/ninja/run.sh/preview/binaries/compiler). Committed reads only
(`git grep HEAD` / `git show HEAD:` / `git log` / `git show --stat`). Working-tree
`host/` files NEVER read/staged/touched (six quarantined T3-seat payload files
under host/bringup/ — read via `git show HEAD:` only, not performed). Sibling staged
files (e.g. `docs/p3-dirt-shape-2.md`) NEVER staged/touched. Submodule gitlink
`8369a016f` untouched. No -A/-a/amend/push/kanban. Scott Lowry identity. Disc paths never printed.

Context: HANDOFF-20261201B says the 17-commit waiver-pin stamp sweep died mid-run and
completeness was UNVERIFIED. This audit re-verifies the sweep at committed HEAD.

## §0 Header facts (verified same-turn at write-step HEAD `8767f66` (write-step), 2026-12-02 16:37 -0800)

- Pin file `host/bringup/waiver-header.sha256` = `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`.
- `git show HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256` = `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` — MATCHES the pin.
- Disk `build/waivers/waiver-status.txt` = `ACTIVE waived=2924 types=1549`.
- Pin landing commit `f82e564` (REPIN-V11-SEAT), ancestor-of-HEAD YES; it also landed `build/waivers/waiver-status.txt` and `pso_assert_waivers.h` (same commit).
- `d4382fcd0659357f283e675726c1076338e909550c067513459280025e9f0eee` = pre-v8 value; not current at HEAD.

## §1 Stamp family (step 1) — candidate stamp commits

`git log --format='%h %s' --grep=waiver --grep=93f0e5fa --grep=stamp` (any-match) yields
the stamp family. Candidate stamp commits (the sweep's actual landing set at HEAD):

| sha | subject (abridged) | files | d4382fcd net |
|---|---|---|---|
| `930b86c` | docs/p3-waiver-audit-1.md — waiver-stamp sweep completeness AUDIT (own-path, ZERO-BUILD) | 1 (audit; +1 swept t78-postland, later removed) | — |
| `91dbebd` | WAIVER-STAMP-1 — build/README.md:34 re-stamp to 93f0e5fa + waived=2924/types=1549 | 1 | 1→0 |
| `168fbac` | WAIVER-STAMP-2 — compat/njs/adapters/batch2/README.md:22 re-stamp | 1 | 2→1 (era :10 kept) |
| `435bd54` | WAIVER-STAMP-3 — docs/STATUS.md:6 re-stamp | 1 | 2→1 (later rewritten to 0) |
| `f66b1e8` | WAIVER-STAMP-4 — docs/p2-doctruth-1.md:9 re-stamp (+waived=2,924) | 1 | 3→2 (era :37/:89 kept) |
| `98aa432` | WAIVER-STAMP-5 — docs/p3-t2-presheet-1.md:264 re-stamp | 1 | 1→0 |
| `92f7064` | P3-T78-POSTLAND-1 — own-path removal of t78-postland doc swept into `930b86c` (race resolution; NOT a stamp) | 1 | — |
| `67efe13` | P3-T78-POSTLAND-1 — re-add (race resolution; NOT a stamp) | 1 | — |

Handoff figure ("17 commits — sweep lane died mid-run") vs verifiable landing set:
6 stamp/audit commits + 2 race-resolution commits are visible at HEAD. claims==stat spot-checked:
each stamp commit's `--stat` = exactly its claimed 1 file. Race note: `930b86c` swept
`docs/p3-t78-postland-1.md` (sibling file-count ≠ Claims line); resolved by `92f7064`
(own-path remove) + `67efe13` (own-path re-add). Sibling docs-only commits under the
band (`4443b90` P3-STATUS-4 full-file rewrite of docs/STATUS.md, `19e25d6`, `8b19ede`,
`8767f66`) were not touched by the stamp lane.

## §2 Host bringup/gx waiver-sha rows (step 2) — git grep 93f0e5fa at HEAD, governing commit per row

Scope: host/bringup + host/gx files carrying `93f0e5fa`. Grep result: exactly one
file/row in either subtree — the pin file itself.

| file:line | row (abridged) | governing commit (git log -1 -S) |
|---|---|---|
| host/bringup/waiver-header.sha256:1 | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` | `f82e564` (REPIN-V11-SEAT) |

The sweep's class-b target set (the docs the stamp lane fixed) — one row per hit:

| file:line | row (abridged) | governing commit |
|---|---|---|
| build/README.md:34 | ACTIVE today — 2,924 of 3,333 … pin 93f0e5fa | `91dbebd` (WAIVER-STAMP-1) |
| compat/njs/adapters/batch2/README.md:22 | waiver pin 93f0e5fa… era, never regen | `168fbac` (WAIVER-STAMP-2) |
| docs/STATUS.md:50 | Waiver **`93f0e5fa`** held — any other hash requires explicit owner OK | `4443b90` (P3-STATUS-4 full-file rewrite; original stamp `435bd54` carried it to :6 then the rewrite re-carried it to :50) |
| docs/p2-doctruth-1.md:9 | 93f0e5fa…, waived=2,924 over 1,549 types | `f66b1e8` (WAIVER-STAMP-4) |
| docs/p3-t2-presheet-1.md:264 | waiver pin 93f0e5fa… untouched | `98aa432` (WAIVER-STAMP-5) |
| README.md:78 | waiver machine | 2,946 / 3,333 … pinned 93f0e5fa | `8b19ede` (P3-PUBLIC-STATUS-2) — row is stale on its number (see §4 GAP-1) |

Full-tree `git grep -n 93f0e5fa HEAD -- .`: **596 rows across 155 files** (audit measured
171 rows / 63 files at its write-step HEAD; the growth is sibling docs citing the same
waiver-LAW value — era/receipt/stale-flag rows, not migration targets). One non-docs row
in the whole tree is the pin file itself.

## §3 d4382fcd completeness (step 3) — every file naming the OLD sha

`git grep -n d4382fcd HEAD -- .` = **271 rows across 114 files** (audit measured
175 rows / 90 files at its write-step HEAD `a280bcdb`; +5 genuine sibling-doc rows
+23 audit self-citation rows since, net 90→114 files, 175→271 rows).

Classification (verified same-turn, `git grep HEAD` + per-row context read):

- **Stamped (migrated) files** — residual d4382fcd rows all explicitly era-labeled:
  | file | residual rows | rows (line) | nature |
  |---|---|---|---|
  | build/README.md | 0 | — | stamped 1→0 (`91dbebd`) |
  | compat/njs/adapters/batch2/README.md | 1 | :10 | era-of-probe receipt ("waiver era d4382fcd… measured == pin") — class a |
  | docs/STATUS.md | 0 | — | stamped 2→1 (`435bd54`), later file rewrite `4443b90` re-carried 93f0e5fa — class a |
  | docs/p2-doctruth-1.md | 2 | :37, :89 | :37 = historical receipt quoting the old FALSE row; :89 = era-labeled pin prefixes — class a |
  | docs/p3-t2-presheet-1.md | 0 | — | stamped 1→0 (`98aa432`) |
- **Audit self-cites**: `docs/p3-waiver-audit-1.md` (23 rows: 17 historical + 6
  self-cites of the stale rows it flagged) — excluded from migration by definition.
- **Other files**: 89 files, all era-of-cite receipts (`PRE==POST`, "at intake",
  "pre-v8", "landed @f82e564", "era" labels) — class (a) historical; the audit's
  classification is re-verified same-turn for every suspect row:
  - `docs/p2-adapter-queue-1.md:14`, `docs/p2-adapter-queue-2.md:13` — apply-7/apply-8 era
    receipts ("measured THIS turn, equal to the D8 pin", "apply-7 era certified, zero regen") — class a.
  - `docs/p2-fontq-3.md:7` — era receipt ("content pin d4382fcd, certifying the integrator-staged ILP32 waiver header") — class a.
  - `docs/p2-ladder7-play2.md:9` — era receipt ("Waiver pin d4382fcd… re-hashed PRE and POST every make this lane") — class a.
  - `docs/p3-repin-426-1.md:207` — present-tense "current committed header (d4382fcd… @HEAD)"
    in a pre-v8-era repin sheet — the audit classified this class (a); disclosed as a judgment call (§4 GAP-2).
  - `docs/p2-ladder7-play23.md:7`, `docs/p2-frames-spec-1.md:9`, `docs/p2-handle-program-1.md:6`,
    `docs/p2-logo-e-supply-1.md:6`, `docs/p2-bringup7-input-1.md:9`, `docs/p2-static-init-1.md:13/:354`,
    `docs/p2-stitch-apply8.md:32`, `docs/p2-tail-3.md:204` — all era receipts — class a.
- **Other d4382fcd rows** (remaining 74 files): era-of-cite receipts or explicitly
  labeled STALE/superseded/pre-v8 rows — class (a). No other live-value/preamble rows found.

Files in the tree naming d4382fcd with NO residual live-value content: 114 files total;
the 5 stamped files carry only era-labeled residual rows or zero rows.

## §4 DONE/GAP verdict

| item | result |
|---|---|
| Class-b 5 rows migrated | **DONE** — verified at HEAD `8767f66` (0/1/0/2/0 residuals, all era-labeled) |
| d4382fcd migration completeness | **DONE** — every remaining d4382fcd row is explicitly historical/era-of-cite (class a) |
| GAP-1 | root `README.md:78` — "waiver machine | 2,946 / 3,333 asserts over 1,549 types" still carries the pre-stamp count; disk `ACTIVE waived=2924 types=1549` (build/README.md:34 corrected to 2,924 by `91dbebd`). NOT in the audit's class-b list, NOT stamped by the sweep. The 93f0e5fa pin itself is correct there. |
| GAP-2 (judgment call) | `docs/p3-repin-426-1.md:207` — present-tense "current committed header (d4382fcd… @HEAD)" — classified class (a) by the audit (pre-v8 era doc); flagged for owner adjudication, not re-stamped here (not my path) |
| GAP-3 (awareness) | `host/bringup/bringup.mk:65-66` comment now reads "2924 ILP32-targeted LAYOUT_ASSERT waivers over 1549 RUNTIME-WAIVE types" — matches disk; the mkfix card (`58816c2`) is no longer needed for that comment |
| Stale-count check | `build/README.md:34` = 2,924/3,333/1,549 = disk ✓; `docs/STATUS.md` = 93f0e5fa-held, no count claim ✓; `docs/p2-doctruth-1.md:9` = 2,924/1,549 = disk ✓; `docs/p3-t2-presheet-1.md:264` = pin-only ✓ |

**DONE/GAP line:** DONE for the sweep's class-b set and the d4382fcd migration; **GAP-1**
(one stale live-value count on the public face, root `README.md:78`, outside the sweep's
class-b set) remains — do NOT treat the waiver-pin stamp sweep as fully verified-complete
until GAP-1 is stamped or explicitly kept as historical.

*Claims==stat: docs/p3-waiver-sweep-audit-1.md (1 file)*
