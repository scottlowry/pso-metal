# P3-T4-ARM-1 — pre-inked T4 arm card: run verbatim the moment T2+T3 land (wake-pack §9 order, rows 4→5→8; ZERO-BUILD; trigger only — brief is authority)

GOAL (paste-ready): `Execute docs/p3-t4-seat-brief-1.md (2d1398b) VERBATIM at landing HEAD — brief = authority, this card = trigger only. SEAT 8 T4-synth-subset, 3 typ/4 cap, HARD CAP 45 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t45-consolidate-1.md (3818bf5).`

## 1. T2+T3 landing verify (tip = landing; all rows must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # landing HEAD <L> — record in wake receipt
git log --format=%s | grep -m1 -E '^P3-T2-SEAT-1 '                            # T2 landing (t2 brief §7 skeleton) — expect >=1; 0 => T2 unlanded => §4 row 1
git log --format=%s | grep -m1 -E '^P3-T3-SEAT-1 '                            # T3 landing (t3 brief §8 skeleton) — expect >=1; 0 => T3 unlanded => §4 row 1
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect 512 (T3's flip); 256 => T3-unlanded => §4 row 1
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^\s*#'   # expect 67 truth (label 68); 63/64 => T3-unlanded => §4 row 1
git ls-tree HEAD host/gx/dl/ | grep -c title                              # GX_TITLE_SYNTHETIC absent-precondition (T4 supplies, P10): expect 0 — gx_title_driver.cpp/gx_title_dl.h ABSENT
git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'title:'                      # expect 0
git show HEAD:host/gx/preview/preview.sh | grep -c title                  # expect 0
git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/                            # expect 0 lines (title surface absent); any nonzero => T4 already landed => §4 row 1b
```

## 2. Prior state (verified same-turn at write-HEAD `4cdf20b`)

- `git merge-base --is-ancestor f82e564 HEAD` YES — REPIN-V11-SEAT landed.
- T2/T3 UNLANDED at write-turn: no `P3-T2-SEAT-1`/`P3-T3-SEAT-1` in history; `:28` reads `g9_log[256]`, hg3 truth 63, waiver 93f0e5fa (post-v8 landed), driver 42, RB_CANARY_MAX 7 (a3-fix/R-c also UNLANDED — brief P1–P5 queue blockers remain).
- 0-dirt baseline: `git status --porcelain | grep -c '^ M'` == 0 (authoritative per `acaa1ca` dirt-errata — 13-M rows stale); `??` = 5 `build/` dirs + `scratch/`.
- `git ls-tree HEAD external/pso-decomp` == `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` — gitlink unchanged, checkout untouched.

## 3. Dispatch (all §1 pass => paste GOAL verbatim; brief = authority)

- Authorities with write-time shas (`git log --oneline -1 -- <path>` @`4cdf20b`): goal = `docs/p3-t4-seat-brief-1.md` **2d1398b** (dirt-errata tip **765c2b6**); checklist = `docs/p3-t45-consolidate-1.md` **3818bf5** (T4 section, branch A). RE-RESOLVE-AT-WAKE: re-run `git log --oneline -1 -- docs/p3-t4-seat-brief-1.md` and `git log --oneline -1 -- docs/p3-t45-consolidate-1.md`; if either sha moved, use wake value (sheets may gain errata between ink and wake).
- **EXPLICIT pointer:** `docs/p3-t45-post-land-recheck-1.md` verdict must be **READY-AT-LANDING** (or its errata folded into the landing receipt) **BEFORE dispatch** — the m3u lane is producing that doc now; if the verdict is missing/unready at wake, do NOT dispatch — wait or route to the m3u lane.

## 4. Abort rows (any mismatch => do NOT dispatch)

1. T2/T3 unlanded (§1 rows 2–5 fail) => T4 stays PARKED, chain halts at T3; re-arm this card at T2+T3 landing. T4 already landed (§1 row 9 nonzero / title surface present) => STOP-escalate, never double-dispatch. Also parked while brief P1–P5 queue blockers (v8/v9 probe, R-c) are unmet.
2. Synth-title inputs absent (P11): `ls host/bringup/local_assets | grep -c title_synth` expect **2** (`title_synth.gvm` + `.slices.json`; fnv pre-gate `0xFC1F1EB79CB71A66`, 65606 B) — absent => STOP-not-fabricate, never generate at seat; route to supply §5 ask.
3. SG-1 cleared row: seat still re-extracts era per ps2 §1.1 tip ranges (P9; ps2 §1 SG-1 CLEARED @`8369a016f`, all tip ranges typed) — any §1.1 range != table => STOP that slice, pin-flag (stop-11), never type around.

Cites ancestor-of-write-HEAD `4cdf20b` verified same-turn: `f82e564` `765c2b6` `2d1398b` `3818bf5` `718b545` `c797bc0` `9e937b8` `73a430e` `49c7d30` `abb0be2` `acaa1ca` YES; `93f0e5fa` = waiver-LAW value, never ancestor-claimed. Discipline: no -A, no amend, no push, no kanban, no builds; Scott Lowry identity; committed reads via `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` verified same-turn, checkout untouched; disc paths never printed; local_assets path-class only; live sibling docs (p3-t45-post-land-recheck-1.md m3u lane, p3-t2-arm-1, p3-rc-arm-1) stayed out, cited read-only. Claims==stat: docs/p3-t4-arm-1.md (1 file)

## 5. Wake-time stamp block (P3-T4ARM-STAMP-1, 2026-12-02, append-only)

Re-verified at HEAD `b692adf` (zero-build, committed reads via `git show HEAD:` / `git grep HEAD` / `git ls-tree HEAD` / `git status --porcelain` only; 3 dirty trio files never read/staged/touched):

- **Row 1 — dirt 0-M claim BROKEN.** `acaa1ca` 0-M law stale: live = 3 M sibling-owned R-c' trio payload (`gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh`) — never read/staged/touched by this lane. Wake must expect 3 M + untracked `build/` ×5 + `scratch/`, never re-apply 0-M.
- **Row 2 — RB_CANARY_MAX @:57 SHIFT.** 7 → 8 (a3-fix `3f453c7`; roster 1..8; sweep2 correction; `#define RB_CANARY_MAX 8` @`host/gx/dl/gx_menu_driver.cpp`:57). R-c expects 12 at wake (A88C5A36 0, roster 1..12 — R-c unlanded).
- **Row 3 — pointer gate.** `docs/p3-t45-post-land-recheck-1.md` present + self-named (ABSENT abort extinguished); verdict **POINTER-ACTIVE / SEAT-READY: NO** (T4-G1/G2/G3/G4 NOT MET: RB_CANARY_MAX 8 ≠ 12; P3-T2/P3-T3 subjects 0; g9_log 256 @:28; hg3 truth 63/label 64). Do NOT dispatch; wait/route to m3u lane.
- **Row 4 — T2/T3 unlanded, card PARKED.** `git log --format=%s | grep -m1 -E '^P3-T2-SEAT-1 '`/`^P3-T3-SEAT-1 '` both 0 hits; g9_log 256 @:28; hg3 truth 63/label 64. Abort row 1 FIRES; card stays PARKED; re-arm at T2+T3 landing.

*Claims==stat: docs/p3-t4-arm-1.md (1 file). Discipline: zero builds, no binaries, no -A/amend/push, no kanban, submodule gitlink `8369a016f…` untouched, disc paths never printed; identity Scott Lowry <Scott@ScottLowry.net>.*
