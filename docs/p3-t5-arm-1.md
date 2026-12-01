# P3-T5-ARM-1 — pre-inked T5 arm card: run verbatim the moment T4 lands (wake-pack §9 order, row 9; ZERO-BUILD; trigger only — brief is authority)

GOAL (paste-ready): `Execute docs/p3-t5-seat-brief-1.md (9e937b8) VERBATIM at landing HEAD — brief = authority, this card = trigger only. SEAT 9 T5-capture N=121, 1–2 typ/2 cap, HARD CAP 35 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t45-consolidate-1.md (3818bf5) — shared owner-eyeball trigger.`

## 1. T4 landing verify (tip = landing; all rows must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # landing HEAD <L> — record in wake receipt
git log --format=%s | grep -m1 -E '^P3-T4-SYNTH-1 '                               # T4 landing subject (t4 brief §7 skeleton) — expect >=1; 0 => §4 row 1
git show HEAD:docs/p3-t4-synth-1.md | grep -E 'k4'                        # k4 11/12 receipt-pin — expect receipt present, k4 = 11 or 12 (B4/OQ-1; figure from receipt, never paper); absent => §4 row 1
git show HEAD:docs/p3-t4-synth-1.md | grep -E 'SG-3|golden'               # SG-3 wire-stream golden present — expect fnv1a64 color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120; absent => §4 row 1 (STOP-escalate to T4 lane, never invent baseline)
git ls-tree HEAD host/gx/dl/ | grep -c title                              # Q1 shape — expect >=2 (gx_title_dl.h + gx_title_driver.cpp); 0 => T4-unlanded => §4 row 1
git show HEAD:host/gx/preview/preview.sh | grep -c 'title-synth\|title-genuine'   # expect >=1
git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'title:'                      # expect >=1
git show HEAD:host/gx/dl/gx_title_driver.cpp | grep -c 'GX_TITLE_'         # expect >=1
```

## 2. Prior state (verified same-turn at write-HEAD `4cdf20b`)

- `git merge-base --is-ancestor f82e564 HEAD` YES — REPIN-V11-SEAT landed.
- T4 UNLANDED at write-turn: no `P3-T4-SYNTH-1` in history; title surface absent (`ls-tree` title == 0; `gx_title_driver.cpp` absent); no `docs/p3-t4-synth-1.md` receipt.
- 0-dirt baseline: `git status --porcelain | grep -c '^ M'` == 0 (authoritative per `acaa1ca` dirt-errata — 13-M rows stale); `??` = 5 `build/` dirs + `scratch/`.
- `git ls-tree HEAD external/pso-decomp` == `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` — gitlink unchanged, checkout untouched.

## 3. Dispatch (all §1 pass => paste GOAL verbatim; brief = authority)

- Authorities with write-time shas (`git log --oneline -1 -- <path>` @`4cdf20b`): goal = `docs/p3-t5-seat-brief-1.md` **9e937b8** (dirt-errata tip **73a430e**); checklist = `docs/p3-t45-consolidate-1.md` **3818bf5** §2 T5 section + §3 SHARED owner-eyeball trigger (frames 0/30/60/90/119/120 whole-element 640×480 renders via preview.sh title-synth, OUTDIR outside repo, SYNTHETIC-marked honesty captions, MEDIA: attach, neutral prompts; owner word settles OQ-1/OQ-5 only). RE-RESOLVE-AT-WAKE: re-run `git log --oneline -1 -- docs/p3-t5-seat-brief-1.md` and `git log --oneline -1 -- docs/p3-t45-consolidate-1.md`; if either sha moved, use wake value.
- **EXPLICIT pointer:** `docs/p3-t45-post-land-recheck-1.md` verdict must be **READY-AT-LANDING** (or its errata folded) before dispatch — m3u lane producing now; T5 cannot legitimately dispatch against a broken T4 receipt (T4-side gate applies to T5).

## 4. Abort rows (any mismatch => do NOT dispatch)

1. T4 unlanded (§1 rows 2–8 fail) or receipt missing k4 11/12 / SG-3 golden => T5 stays PARKED, chain halts at T4; golden absent => STOP-escalate to T4 lane, NEVER invent baseline numbers.
2. Era-art gate (stop-9): `ls host/bringup/local_assets | grep -ci Title_eng` == 0 = expected — Title_eng bytes absent => synthetic-marked only, never genuine claims; nonzero => STOP: re-plan with real bytes, this brief is synth-subset grammar.
3. Supply pre-launch gate (Q5): `ls host/bringup/local_assets | grep -c title_synth` == 2 AND fnv1a64 (repo prime `0x100000001B3`, offset `0xCBF29CE484222325`) of `title_synth.gvm` == `0xFC1F1EB79CB71A66` (65606 B) — fnv mismatch => STOP before launching the eyeball set.

Cites ancestor-of-write-HEAD `4cdf20b` verified same-turn: `f82e564` `73a430e` `9e937b8` `3818bf5` `9e752df` `de04cca` `718b545` `c797bc0` `2d1398b` `acaa1ca` YES; `93f0e5fa` = waiver-LAW value, never ancestor-claimed. Discipline: no -A, no amend, no push, no kanban, no builds; Scott Lowry identity; committed reads via `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` verified same-turn, checkout untouched; disc paths never printed; local_assets path-class only; live sibling docs (p3-t45-post-land-recheck-1.md m3u lane, p3-t2-arm-1, p3-t4-arm-1) stayed out, cited read-only. Claims==stat: docs/p3-t5-arm-1.md (1 file)
