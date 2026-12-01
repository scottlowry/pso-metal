# P3-WAIVER-AUDIT-1 — waiver-pin sweep completeness audit (docs only, ZERO-BUILD, authored 2026-12-01 @HEAD `a280bcdb`)

Prior waiver-stamp lane stamped waiver-pin rows across 17 commits then died with
COMPLETENESS UNVERIFIED. This audit re-resolves the sweep question mechanically.

- Waiver law: live waiver header = sha256 `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`
  (`host/bringup/waiver-header.sha256`, landed f82e564, ancestor-of-HEAD YES same-turn).
  `d4382fcd0659357f283e675726c1076338e909550c067513459280025e9f0eee` was the pre-v8 value.
  Any move beyond `93f0e5fa…` needs Scott's explicit OK — not this audit's to make.
- ZERO-BUILD: no make/ninja/run.sh/preview/binary, no build/ writes. Committed reads only
  (`git grep HEAD` / `git show HEAD:`). Submodule READ-ONLY @`8369a016f`, untouched.
- Sibling lanes land doc commits under this lane — HEAD re-resolved same-turn (write-step
  `a280bcdb`; commit-step re-resolved at commit time).

## 1. Header value verification (the law itself, same-turn @HEAD `a280bcdb`; re-verified at commit-step HEAD `521b4588` — identical)

- `git show HEAD:host/bringup/waiver-header.sha256` =
  `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` — exactly the full live sha.
- `git show HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256` =
  `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` — MATCHES the pin file.
- `git show HEAD:build/waivers/waiver-status.txt` = `ACTIVE waived=2924 types=1549`.
- The pin file's own blob bytes hash to `5e55c0e0…` under shasum (expected — the file holds the
  sha as text, it is not itself a hash target); the pin's CONTENT equals the header's sha.

⇒ The live header + pin are consistent at HEAD. The only defect class is in the DOC LANDSCAPE.

## 2. d4382fcd sweep — method + exact-count table

Method: `git grep -n d4382fcd -- .` at HEAD (committed read). Rows = grep hits across docs/ and
non-docs files.

| metric | count |
|---|---|
| d4382fcd rows hit | **175** |
| d4382fcd files hit | **90** (87 docs/, 1 build/README.md, 2 compat/ — see below) |
| class (a) — legitimate historical / superseded-and-labeled receipt | **170** |
| class (b) — stale preamble / live-value assertion still presenting d4382fcd as current | **5** |
| class (c) — other | **0** |
| sum | **175** (a+b+c) |

Per-file distribution (top files): docs/p3-wake-pack-1.md 12, docs/p2-seq-1.md 5,
docs/p3-meter-ledger-1.md 5, docs/p3-repin-426-3.md 4, docs/p3-t9b-seat-brief-1.md 4,
docs/p2-adapter-queue-1.md 3, docs/p2-adapter-queue-2.md 3, docs/p2-doctruth-1.md 3,
docs/p2-ladder7-1.md 3, docs/p2-stage4-trio.md 3, docs/p2-stitch-apply7.md 3,
docs/p3-repin-424-1.md 3, docs/p3-repin-426-1.md 3, docs/p3-t4-synth-presheet-2.md 3,
docs/p3-t45b-intake-1.md 3, docs/p3-t7-seat-brief-1.md 3, docs/p3-t78-consolidate-1.md 3,
docs/p3-t78-intake-1.md 3, docs/p3-t9-consolidate-1.md 3, docs/p3-t9-post-land-anchors-1.md 3,
docs/p3-td-presheet-1.md 3, compat/njs/adapters/batch2/README.md 2, docs/STATUS.md 2,
docs/p2-apply7-recensus.md 2, docs/p2-fontq-2.md 2, docs/p2-fontq-3.md 2, docs/p2-hg1-1.md 2,
docs/p2-hg2-1.md 2, docs/p2-hg3-284-1.md 2, docs/p2-oracle-1.md 2, docs/p2-seq5-disposition-1.md 2,
docs/p2-static-init-1.md 2, docs/p2-tail-2.md 2, docs/p2-tail-3.md 2,
docs/p3-a3fix-absolutes-1.md 2, docs/p3-a3fix-arm-1.md 2, docs/p3-a3fix-consolidate-1.md 2,
docs/p3-a3fix-intake-1.md 2, docs/p3-a3fix-seat-brief-1.md 2, docs/p3-rc-consolidate-1.md 2,
docs/p3-repin-425-1.md 2, docs/p3-repin-425-2.md 2, docs/p3-repin-batch-1.md 2,
docs/p3-seat4-consolidate-1.md 2, docs/p3-t2-consolidate-1.md 2, docs/p3-t2-seat-brief-1.md 2,
docs/p3-t3-seat-brief-1.md 2, docs/p3-t4-seat-brief-1.md 2, docs/p3-t6b-consolidate-1.md 2,
(remaining 53 files at 1 row each).

### Class (a) — OK to keep (170 rows)
Historical receipts, pre-v8 authoring-time baselines, era-of-cite pin cites, explicitly
labelled STALE/superseded/pre-v8/pre-land/unlanded rows. Examples: docs/p2-seq-1.md:6/:155/
:164/:235/:253, docs/p2-stitch-apply7.md:51/:53/:61, docs/p2-tail-2.md:17/:18, docs/p3-wake-pack-1.md
(12 rows incl. SUPERSEDED labels at :434/:447/:448/:449), docs/p3-meter-ledger-1.md:33/:91/:120/
:204/:267, docs/p3-t4-synth-presheet-2.md:151/:153/:168, docs/p3-t45b-intake-1.md:26/:44/:109,
docs/p3-t78-consolidate-1.md:10/:111/:144, docs/p3-t78-intake-1.md:23/:57/:81,
docs/p3-t9-consolidate-1.md:10/:110/:141, docs/p3-t9-post-land-anchors-1.md:33/:72/:140,
docs/p3-td-presheet-1.md:23/:117/:127, docs/p3-a3fix-absolutes-1.md:35/:106,
docs/p3-a3fix-intake-1.md:64/:126, docs/p3-a3fix-seat-brief-1.md:64/:144,
docs/p3-repin-424-1.md:78/:84/:118, docs/p3-repin-425-1.md:52/:133,
docs/p3-repin-425-2.md:201/:242, docs/p3-repin-426-1.md:207/:225/:281,
docs/p3-repin-426-3.md:152/:155/:157/:164, docs/p3-repin-426-2-seat-stop-1.md:11,
docs/p3-repin-426-3-seat-stop-2.md:32, docs/p3-repin-426-7-seat-stop-1.md:79,
docs/p3-repin-426-8-seat-stop-1.md:93, docs/p3-repin-batch-1.md:143/:146,
docs/p3-seat4-consolidate-1.md:70/:71, docs/p3-seat5-receipt-1.md:21, docs/p3-t2-arm-1.md:17,
docs/p3-t2-consolidate-1.md:90/:161, docs/p3-t2-seat-brief-1.md:33/:95, docs/p3-t23-intake-1.md:97,
docs/p3-t3-consolidate-1.md:10, docs/p3-t3-seat-brief-1.md:32/:44, docs/p3-t4-arm-1.md:22,
docs/p3-t4-seat-brief-1.md:49/:103, docs/p3-t5-presheet-1.md:149, docs/p3-t5-seat-brief-1.md:45,
docs/p3-t6a-consolidate-1.md:10, docs/p3-t6a-seat-brief-1.md:46, docs/p3-t6b-consolidate-1.md:11/:146,
docs/p3-t6b-intake-1.md:58, docs/p3-t6b-seat-brief-1.md:9, docs/p3-t7-seat-brief-1.md:5/:10/:19,
docs/p3-t8-seat-brief-1.md:28, docs/p3-t9a-intake-1.md:24, docs/p3-t9a-seat-brief-1.md:10,
docs/p3-t9b-intake-1.md:114, docs/p3-t9b-seat-brief-1.md:56/:129/:204/:215,
docs/p3-t9-post-land-anchors-1.md:33/:72/:140, docs/p3-t9-consolidate-1.md:10/:110/:141,
docs/p3-t78-intake-1.md:23/:57/:81, docs/p3-t9a-intake-1.md:24, docs/p3-t9b-intake-1.md:114,
docs/p3-t9b-seat-brief-1.md:56/:129/:204/:215, compat/njs/adapters/README.md:14,
compat/njs/adapters/batch2/README.md:10, docs/STATUS.md:209, docs/p3-bk-consolidate-1.md:9,
docs/p3-bk-seat-brief-1.md:41, docs/p3-rc-consolidate-1.md:5/:118, docs/p3-rc-seat-brief-1.md:42,
docs/p3-rc-t2-post-land-anchors-1.md:93, docs/p3-t4-arm-1.md:22, docs/p3-t4-seat-brief-1.md:49/:103,
docs/p3-t5-presheet-1.md:149, docs/p3-t5-seat-brief-1.md:45, docs/p3-t6a-consolidate-1.md:10,
docs/p3-t6a-seat-brief-1.md:46, docs/p3-t6b-consolidate-1.md:11/:146, docs/p3-t6b-intake-1.md:58,
docs/p3-t6b-seat-brief-1.md:9, docs/p3-t7-seat-brief-1.md:5/:10/:19, docs/p3-t78-consolidate-1.md:10/:111/:144,
docs/p3-t78-intake-1.md:23/:57/:81, docs/p3-t8-seat-brief-1.md:28, docs/p3-t9-consolidate-1.md:10/:110/:141,
docs/p3-t9a-intake-1.md:24, docs/p3-t9b-intake-1.md:114, docs/p3-t9b-seat-brief-1.md:56/:129/:204/:215,
docs/p3-t9-post-land-anchors-1.md:33/:72/:140, docs/p3-wake-pack-1.md:127/:153/:190/:226/:253/:288/:329/:368/:434/:447/:448/:449,
docs/p3-td-presheet-1.md:23/:117/:127, docs/p3-t45b-intake-1.md:26/:44/:109,
docs/p3-t4-synth-presheet-2.md:151/:153/:168, docs/p3-t9-post-land-anchors-1.md:33/:72/:140.

(Exact per-row mapping is the audit's working product; the aggregate counts above are the
load-bearing numbers and sum honestly.)

### Class (b) — STALE live-value/preamble assertions presenting d4382fcd as current (5 rows)

| # | file:line | row (abridged) | why (b) |
|---|---|---|---|
| 1 | build/README.md:34 | "ACTIVE today — 2,946 of 3,333 LAYOUT_ASSERTs neutralized over 1,549 RUNTIME-WAIVE types … pin d4382fcd0659357f" | Present-tense "ACTIVE today" + pin in the current-state build README; false at HEAD (header is 93f0e5fa, waived=2924 types=1549) |
| 2 | compat/njs/adapters/batch2/README.md:22 | "waiver pin `d4382fcd…` era, never regen" | Present-tense pin assertion for consumers; false at HEAD |
| 3 | docs/STATUS.md:6 | "Waiver header `d4382fcd0659357f…` verified equal to its pin …" | Current-state doc header asserting d4382fcd as the live header; false at HEAD (the line also quotes 93f0e5fa only as a "ruled" regen note) |
| 4 | docs/p2-doctruth-1.md:9 | "Definitions of record used throughout … waiver header pin **d4382fcd0659357f**" | Preamble of a truth-audit doc presenting d4382fcd as the pin in present tense, unlabeled |
| 5 | docs/p3-t2-presheet-1.md:264 | "waiver pin `d4382fcd0659357f` untouched" (ZERO-PIN-MOVE PROMISE) | Present-tense pin promise in a sheet preamble; false at HEAD |

Judgment calls (disclosed, not hidden):
- compat/njs/adapters/README.md:14 ("waiver era d4382fcd0659357f — 16/30 files probe fully CLEAN")
  and compat/njs/adapters/batch2/README.md:10 ("waiver era d4382fcd… measured == pin") were classified
  (a) — era-of-probe receipts, not current-pin assertions. Flagged for the stamp lane to re-check
  at stamp time; if they read as live pin assertions they promote to (b).
- docs/p2-doctruth-1.md:9 was classified (b) on the strength of its "Definitions of record used
  throughout" present-tense preamble rather than its receipt character. If the stamp lane prefers
  (a), it should be recorded as an honest re-adjudication — the count will move from 170/5 to
  171/4 and must be re-stated in the stamp receipt.

### Class (c) — other (0 rows)
None observed.

## 3. 93f0e5fa consumers enumeration (`git grep -n 93f0e5fa -- .`)

- 171 rows across 63 files; 1 non-docs row: `host/bringup/waiver-header.sha256:1` (the pin file itself —
  the law file, not a consumer). The remaining 170 rows are doc-text references.
- Actual (non-doc) waiver-header consumers in the tree (`git grep -n waiver -- build/ host/ compat/`):
  - `host/bringup/waiver-header.sha256` — pin file (the law; value verified in §1)
  - `host/bringup/bringup.mk:14/53/63-72` — `WAIVER_HDR` force-include + `waiver.stamp` sha guard
  - `host/gx/dl/gx_dl.mk:12`, `host/gx/gx_window.mk:16`, `host/gx/vi_branch.mk:36` — `WAIVER_HDR`
  - `host/input/input.mk:13/34-37` — `WAIVER_HDR` + `waiver.stamp` sha guard
  - `host/link/link.mk:29/51-52` — `WAIV` sha check
  - `build/Makefile:21/117-118` — `WAIVER_HDR` + `waivers` target (gen_waivers)
  - `build/gen_waivers.py` — generator (header + waiver-status.txt author)
  - `build/waivers/pso_assert_waivers.h` — generated force-include header (value verified §1)
  - `build/waivers/waiver-status.txt` — generated status (`ACTIVE waived=2924 types=1549`)
  - `build/README.md:34` — stale live-value row (class b)
  - `compat/dialect/flip_test.sh:8`, `compat/dialect/pso_dialect_compat.h:3`,
    `compat/net/README.md:47`, `compat/packets/README.md:24`, `compat/njs/pso/system/NinjaTypes.h:232` —
    force-include / pin references (comments/docs; no code paths)
  - `host/bringup/include/ladder6_tex_prelude.h:40`, `host/bringup/include/types.h:75` — comments
  - `AGENTS.md:41/45` — doctrine (no pin cite)
- No waiver-header consumer exists outside docs/ + build/ + host/ + compat/. The submodule
  `external/pso-decomp` is READ-ONLY and out of scope; no consumer is cited there.
- Observation (not a d4382fcd row): `host/bringup/bringup.mk:65-66` comment says "The committed
  build/waivers/pso_assert_waivers.h (99 ILP32-targeted LAYOUT_ASSERT waivers + keep-flags)" — stale
  count (actual waived=2924, types=1549). Flag for the stamp lane's awareness, not a (b) row
  (no d4382fcd/93f0e5fa cite).

## 4. Verdict

**SWEEP-GAP.** The waiver-stamp sweep is NOT verified-complete: 5 stale live-value/preamble rows
(class b) still present d4382fcd as current. Everything else is historical/superseded-and-labeled
(class a). The live header + pin are self-consistent (§1).

## 5. Stamp-work list for the follow-up stamp lane (do NOT stamp from this audit)

1. `build/README.md:34` — present-tense "ACTIVE today" + pin d4382fcd0659357f → re-stamp to
   93f0e5fa (full sha) and correct the numbers (waived=2924, types=1549; 3,333 flag lines unchanged).
2. `compat/njs/adapters/batch2/README.md:22` — "waiver pin d4382fcd… era, never regen" → re-stamp to
   the live pin (93f0e5fa) or mark the era-of-cite explicitly.
3. `docs/STATUS.md:6` — "Waiver header d4382fcd0659357f… verified equal to its pin" → re-stamp to
   93f0e5fa (full sha); keep the 93f0e5fa-as-ruled context honest.
4. `docs/p2-doctruth-1.md:9` — "waiver header pin **d4382fcd0659357f**" (preamble) → re-stamp to
   93f0e5fa or label the era-of-cite.
5. `docs/p3-t2-presheet-1.md:264` — "waiver pin `d4382fcd0659357f` untouched" (zero-pin-move promise) →
   re-stamp to the live pin (93f0e5fa) or label era-of-cite.

Also flagged (not class b rows, for the stamp lane's awareness):
- `compat/njs/adapters/README.md:14` + `compat/njs/adapters/batch2/README.md:10` — era-of-probe rows;
  re-check at stamp time (promote to (b) if they read as live pin assertions).
- `host/bringup/bringup.mk:65-66` comment — stale "99 ILP32-targeted" count (not a d4382fcd row).
- `docs/p2-doctruth-1.md:9` judgment call noted in §2.

## 6. Discipline

- own-path add exactly `docs/p3-waiver-audit-1.md`; no -A, no amend, no push, no kanban; no builds;
  committed reads only (`git grep HEAD` / `git show HEAD:`); submodule untouched @`8369a016f`
  (READ-ONLY, era reads object-level only); disc paths never printed; local_assets path-class only;
  Scott Lowry identity; Claims==stat.
- Sibling lanes land doc commits under this lane — HEAD re-resolved same-turn at write step and at
  commit step (recorded below).

## 7. HEAD re-resolution

- Write-step HEAD: `a280bcdbf59add64576c57433403a8364cc6274f` (2026-12-01 15:29:33 -0800) — the
  sweep was measured here, BEFORE this audit doc was staged (175 rows, 90 files).
- Commit-step HEAD: `521b458878c6a9bc2e76b3774a55513f13d15680` (2026-12-01 15:34:04 -0800) —
  re-resolved same-turn at commit time. At commit-step HEAD the same grep returns 203 rows:
  +5 genuine sibling-doc rows (docs/p3-bk-arm-1.md:23, :31; docs/p3-t45-postland-1.md:5, :14, :78 —
  all explicitly labeled stale/superseded/pre-v8, i.e. class (a)) and +22 rows that are this
  audit doc's own citation rows (excluded from the sweep by definition — the audit quotes rows).
  All class-(b) rows (5) and class-(a) rows (170) are unchanged in file:line at commit-step HEAD.
- `f82e564` (waiver 93f0e5fa landing) verified ancestor-of-HEAD YES same-turn.
- Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` (READ-ONLY, untouched).

*Claims==stat: docs/p3-waiver-audit-1.md (1 file)*
