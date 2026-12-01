# P3-TD-BYTEAUDIT-1 — adversarial byte-audit of the T-d 65-line block (docs/p3-td-presheet-1.md §3)

ZERO-BUILD; HEAD `00d449e` re-resolved same-turn at write AND commit step (`git rev-parse HEAD`; lane start `b14dbad` → `abe861c` → `00d449e` mid-lane, docs-only sibling bands `P3-PR432-TRACK-3` `abe861c` and `P3-METER-LEDGER-1-ERRATA-6` `00d449e` — `git diff --name-only b14dbad..00d449e` minus docs = 0 lines — verified same-turn below). Submodule read-only object-level only; working tree never read as source (untracked build/ as-found; live sibling docs stayed out, cited read-only). Own-path add exactly `docs/p3-td-byteaudit-1.md`.

## 1 — Source slice re-extracted (not trusted from the sheet)

`git show HEAD:docs/p3-t3-presheet-1.md`, exact line slice **248–312 = 65 lines** (verified `awk NR>=248 && NR<=312 | wc -l` == 65 at `00d449e`).
- Line 248 (first): `    /* ============ HG3-282/S16 T3 golden: REAL TTitleScene ctor ============`
- Line 312 (last): `    }`
- Matches the t3-presheet §2.5 fence (`### 2.5` at :246, ` ```cpp ` at :247, fence close at :313) — the slice is the full fenced block, no extra lines.

## 2 — Delivery diff vs re-extraction, byte-for-byte

The td-presheet §3 block (code fence after `## 3`, 65 lines, first `    /* ============ HG3-282/S16...`, last `    }`) was diffed against the slice with **only** the two declared E5(b) substitutions applied:

1. sheet :280 (282a leg) — old `&& ts->overlay_layer && ts->overlay_layer->unk_1C == (void *)tl_clipout` → new `&& ts->overlay_layer && ts->overlay_layer->owner == tl_clipout` (count == 1 in slice; residual `unk_1C` == 0)
2. sheet :300 (282c leg) — old `&& title_scene_instance->overlay_layer->unk_1C == (void *)tl_clipout,` → new `&& title_scene_instance->overlay_layer->owner == tl_clipout,` (count == 1 in slice; residual `unk_1C` == 0)

**Result: 0 line diffs across 65 lines.** No other substitutions anywhere. The E5(b) before/after strings match `docs/p3-t3-presheet-1.md` §7 E5(b) text ("(b) §2.5 witnesses `ts->overlay_layer->unk_1C == (void *)tl_clipout` (282a) and the 282c canary leg become `ts->overlay_layer->owner == tl_clipout`"); the declared swap 2 correctly substitutes the actual 282c receiver (`title_scene_instance`, sheet :300) rather than the loose `ts` spelling in the §7 prose — the old-string count==1 assertion pins the right line. `unk_1C` residual across the whole 65-line block == 0.

## 3 — Insertion anchor claim (string-anchored, HEAD blob)

`git show HEAD:host/bringup/hg3_trial_test.cpp`:
- `:441` = `    }` — 281f close ✓
- `:442` = `    reset_main_phase_state();` ✓
- `:443` = `    timeset.restart_main_phase();                        /* REAL slice :901-903 */` ✓

## 4 — Needle claim

`grep -cF '    timeset.restart_main_phase();'` @HEAD blob == **1** (@:443) ✓

## 5 — CHECK-count math

- Block contains exactly **4** `CHECK(` call-sites (lines 22, 37, 52, 57 of the block; 282a golden, 282b counted-leg args, 282c canary, 282d NULL-parent canary) ✓ — matches t23 §2's "4 CHECK call-sites".
- No other meter-bearing tokens in the block (no `meter`/`tally`/`expect`/`gate`; `g9_*` refs are read-only snapshots/counters, not meter writes) ✓
- hg3_trial_test.cpp `grep -c 'CHECK('` @HEAD == **64** label (unchanged since delivery; T3 UNLANDED) ✓

## 6 — Verdict

**CLEAN.** The td-presheet §3 block is byte-exact against the re-extracted sheet §2.5 slice at `00d449e` with exactly the two declared E5(b) swaps (each asserted count==1, residual 0), the anchor (:441/:442/:443) and needle (count==1 @:443) claims hold, and the block carries exactly 4 CHECK call-sites and nothing else meter-bearing.

*Discipline: ZERO-BUILD; repo reads `git show HEAD:<path>` only; submodule object-level; own-path add exactly docs/p3-td-byteaudit-1.md; no -A, no amend, no push, no kanban; Scott Lowry identity; disc paths never printed; live sibling docs stayed out.*
