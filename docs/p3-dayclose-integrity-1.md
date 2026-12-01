# P3-DAYCLOSE-INTEGRITY-1 — end-of-shift integrity sweep, 2026-11-30 wave

Card dayclose1. ZERO-BUILD (python stdlib + git read commands only; no compiles, no binaries run).
HEAD verified same-turn at write: a0dded4. Submodule pin per `git ls-tree`/`submodule status`
same-turn: 8369a016f; checkout+gitlink untouched by this lane. Working tree untouched — reads
only, incl. dirty v6 files (never stashed/checked out). Scope: all 50 commits since
2026-11-30 00:00 local (0 merges).

## §1 Claims==stat vs actual (per-commit machine diff)

Method: last `Claims==stat:` trailer parsed against `git show --name-only` file sets.

- **45/50 exact set-equality** (path-form claims; includes 9153ebc gitlink claim
  `external/pso-decomp` == actual, and multi-file forms like 3cd6b07 `README.md + docs/STATUS.md`).
- **1/50 count-form validated**: 38e8b9e claims "21 files, 171 insertions/184 deletions" —
  `git show --shortstat` = 21 files changed, 171(+), 184(−). EXACT.
- **4/50 missing trailer entirely** (docs-only, single file each; body "own-path add exactly
  one file" claims match reality, so validated-but-implicit):
  aeded59 (docs/p3-a3-scenes-1.md), dbe0d93 (docs/p3-a3-pair-1.md),
  74af6c0 (docs/p3-anchor-audit-3.md), 68ef011 (docs/p3-t2-presheet-1.md).
- **Genuine contradictions: 0.** No commit landed a file its trailer denies, or denied a file it landed.

## §2 Author identity / mailmap

Today's 50 commits carry exactly two identity tuples, both name `Scott Lowry`:
21 × `Scott@ScottLowry.net` (canonical direct) + 29 × `scott.lowry@pso-metal.local`
(the mailmap-mapped repo-local address). Both inside the canonical set.
Placeholder addresses (`hermes@nousresearch.com`, `pso-metal-lane-ai@localhost`): **0 today**,
including 0 post-mailmap (`.mailmap` NEW today at c3fede8, 16:11; maps both placeholders and
`scott.lowry@pso-metal.local` -> `Scott Lowry <Scott@ScottLowry.net>`).

## §3 Submodule pin

`git ls-tree HEAD external/pso-decomp` = gitlink **8369a016f5f2ca900945c77e2c43a31989e13975** ✓.
Checkout: detached (symbolic-ref empty), `status --porcelain` empty (clean) ✓.
Commits today touching `external/pso-decomp`: **only 9153ebc** (6b38b53837 -> 8369a016f detach,
v5 recipe step 2). Zero stray gitlink moves.

## §4 Tracked-dirt reconciliation

`git status --porcelain`: 13 modified + 2 untracked.
The 13 dirty == v6 seat-STOP datum list (docs/p3-repin-426-3-seat-stop-2.md @db4789a, "13
proven-fix files left DIRTY intentionally") **set-equal, machine-checked**:
bringup.mk, link.mk, types.h, ladder3_harness.h, ladder3_logo_prelude.h, ladder3_quest_prelude.h,
ladder4_gvr_prelude.h, ladder3_test.cpp, ladder4_test.cpp, ladder5_test.cpp,
pso_assert_waivers.h, waiver-status.txt, waiver-header.sha256. Zero explained-away extras, zero
missing. Untracked = `build/bringup/` + `build/input/` only — build dirs; no unclaimed
datum/doc leftovers (every datum doc incl. db4789a/67ffd6b/d925580 landed via commit).

## §5 Public == local

`git ls-remote origin`: HEAD and refs/heads/main both = a0dded4… = local HEAD. Branch is
`main` (no origin/master ref exists — earlier SOP text naming master predates rename).
Ahead/behind: zero by identity of shas.

## §6 Today's /tmp artifact registry (existence + fnv/sha spots)

Cited-OUTDIR enumeration machine-extracted from all today-touched docs + commit messages +
full HEAD docs tree; existence checked against live /tmp.

Present (spot hashes fnv1a64 unless noted):

| dir | entries | spot |
|---|---|---|
| /tmp/a3_pair | a3_discriminators.png, run1.png, r1.txt, r2.txt | png 3C21B337887691F2 (r1==r2 txt 6358D5008625D4D7) |
| /tmp/a3_scenes | signboard_pair.png, menutext_pair.png | 62D708439EF7AA12 / 361D510632B195A8 |
| /tmp/cla | seq_sega_composite{,_canvas,_capture}.png, _faded.png | **sha256 byte-verify vs rd4 pins: 18011/29799/12082 B all MATCH c5dbc75d…/d5ede9bb…/0da56e92…** |
| /tmp/rd4_check | driver-iter1.out, logo_dump-iter1-145506.png, preview.log | png 64D50830138B1A07 — file named in ae03529 receipt, present |
| /tmp/tdf_pair3 | deflicker/ linear/ nearest/ + 3 logs | log_deflicker 87251CA3A0261626 |

Flags:
- **tdf_pair3 exists but no HEAD doc or receipt names it** — 3c086e8 says "pair re-rendered at
  /tmp after wipe" without the dir. Exists-uncited (inverse gap), not stale-cite. Action: name it
  on next seq9 touch.
- Missing-but-cited **by today's docs**: /tmp/gen_epi_synth.py (p3-synth-epi-1),
  /tmp/gen_title_synth.py (p3-synth-title-1), /tmp/verify_supply.py (p3-supply-ask-1) — all three
  are **script files whose bodies are embedded fenced in the citing docs** ("extract to e.g.
  /tmp/…"; synth receipts claim awk-extract re-produces staged bytes) → re-derivation cited:
  **YES** for each.
- /tmp/title_dump.ppm in p3-title-census-1 = **future-path citation** for the T4 seat leg (no lane
  has produced it yet) — not a stale delivered-artifact claim.
- Remaining missing cites live in pre-today p2 docs (tdf_pair2, tdf_frames_exit, orcl,
  prev-*, cla_audit_*.png, rd_law_msb.png, menu_dump.*, hg1_baseline_runsh.log, blob.cpp/x.cpp
  scratch probes): OS-wipe-expected class; per fleet law all capture dirs carry
  preview.sh/re-render recipes in their owning docs. No doc cites a now-missing delivered
  artifact WITHOUT a re-derivation path.

## §7 Verdict block

1. claims==stat — **GREEN**: 46/50 validated (45 exact + 1 count-form), 0 contradictions;
   action: 4 receipts (aeded59/dbe0d93/74af6c0/68ef011) lacked the trailer — lane-brief
   checklist reminder, no repo repair.
2. identity/mailmap — **GREEN**: zero placeholder-email commits post-mailmap. Action: none.
3. pin — **GREEN**: gitlink 8369a016f, detached clean, sole mover 9153ebc. Action: none.
4. dirt — **GREEN**: 13 == v6 datum exactly; untracked = build dirs only. Action: none (v7
   seat consumes per plan).
5. public==local — **GREEN**: ls-remote == a0dded4, zero ahead/behind. Action: none.
6. artifacts — **GREEN with note**: all 5 today OUTDIRs live, cla trio byte-matches pins;
   action: name /tmp/tdf_pair3 in seq9 paper next touch.

**OVERALL: GREEN** — wave is self-consistent; no repair commit needed; tree left exactly as
found (13-file v6 dirty baseline intact, submodule untouched). Zero builds; disc paths never
printed; /tmp OUTDIR names only, owner footage paths never printed; own-path add exactly 1
file; no -A/amend/push; no kanban; Scott Lowry identity.
