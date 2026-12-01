# P3-T3-ARM-1 — pre-inked T3 arm card: run verbatim the moment T2 lands (window ~T2 landing; ZERO-BUILD; trigger only — brief is authority)

GOAL (paste-ready): `Execute docs/p3-t3-seat-brief-1.md (e8a591a) VERBATIM at landing HEAD — brief = authority, this card = trigger only. SEAT 5 T3 FULL, 1 event / cap 2, HARD CAP 50 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t3-consolidate-1.md (ee048ac).`

## 1. T2 landing verify (tip = landing; all rows must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # landing HEAD <L> — record in wake receipt
git log -1 --format=%s | grep -c 'P3-T2-SEAT'                             # expect 1 (P3-T2-SEAT-1 grammar, t2-seat-brief-1 §7 message skeleton); 0 => §4 row 1
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c '"tts"'        # expect 1 (P3 content gate — T2's own def row, EV-4; 0 => §4 row 1)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_t2_'           # expect >=1 (P3 content gate; 0 => §4 row 1)
git grep -c 'title_scene_instance' HEAD -- host/ | wc -l                   # expect >=1 (T2 first-lander owns the def, t23 §3 EV-4; T3 must NOT re-define — its own def row is dropped at seat)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log\[256\]'     # expect 1 — T3-unlanded marker; 512 => T3 landed first = queue violation => §4 row 2
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('           # expect 64 label — T2 adds ZERO CHECKs (t2 §5 Δ0); ≠64 => collision detector fired => §4 row 3
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # expect 63 truth (#define at :28)
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                # expect 93f0e5fa (v8 landed; any other => waiver law => §4 row 5)
git ls-tree HEAD external/pso-decomp                                       # expect 8369a016f… (MUST-NOT move; any other => §4 row 5)
git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED'               # expect 1 (TD-FOLD-2/ERRATA-5-ADD — single HG3.282 golden+canary block; the ONE seat verify command)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF '    timeset.restart_main_phase();'   # expect 1 (T-d needle, @:443 base; count==1 governs, not the line)
```

Deviation rule: T2 landing is the trigger and the ONLY row that must match; the T3 intake state (64/63, g9_log[256]==1, waiver 93f0e5fa, gitlink 8369a016f, driver 42, `:57` pre-a3/E1 state) must be UNCHANGED by T2 (Δ0 law) — any drift here is a collision signal, not a meter move.

## 2. Prior state (verified same-turn at write-HEAD `684405a`)

- T3 trigger UNLANDED at write-HEAD: `"tts"` == 0, `g9_t2_` == 0, `title_scene_instance` refs in `host/` == 0 (EV-4 link gap live) — T2 seat unrun; T2 lands only atop rows 1–3 (v8+v9+v10 batch, a3-fix, R-c), so this card stays PARKED until T2 lands.
- v8+v9+v10 batch LANDED (P2 satisfied): `pso_input.h` pad count == 3 (`:69-71`), waiver `93f0e5fa…` @HEAD.
- T3-unlanded intake: hg3 **64 label / 63 truth** (T-d unlanded; `CHECK(`==64, `#define` at `:28`); g9_log cap **256** (`g9_log[256]` == 1 @`:28`); driver CHECK == **42** (UNMOVED, Δ0); menu `:57` reads `RB_CANARY_MAX 7` (pre-a3-fix/E1 state — NEVER a T3 edit; expect 8/12 only post-rows-2/3, never a T3 edit); T3 markers (`g9_part_ids`/`x:chr-sel-reset`/`HG3.282`) == 0.
- `docs/p3-td-presheet-1.md` @HEAD: PRE-TYPED marker == 1 (per eaa5d5d ERRATA-5-ADD + ee048ac TD-FOLD-2: single HG3.282 golden+canary block, 4 CHECKs = T3's entire +4, 64/63→68/67 label/truth, anchor after 281f close `:441`, needle `    timeset.restart_main_phase();` count==1 @`:443`). T-d carrier shape RESOLVED zero-build (presheet §2b: no rename, `language` survives, def :132+ post-W2/W4).
- `git status --porcelain | grep -c '^ M'` == **0** — 13 baseline files landed in `f82e564`; untracked = 5 `build/` dirs + live sibling in-flight docs (stayed out, never touched).
- Target file `docs/p3-t3-arm-1.md` ABSENT at HEAD and untracked (no collision) — no prior arm card exists (wake-pack row 5: "none — TBD (no arm-card doc; next-wake = BK via checklist)").
- Submodule gitlink `8369a016f5f2ca…975` ls-tree same-turn; checkout untouched; era reads object-level (`git show 8369a016f:<path>` via submodule repo) — E2 line :51/:52, E3 :340, E4 :365 verified live; `TUnk_804EE470` == 0 hits tree-wide at the pin (dead-confirmed, E2/E3/E4 needles sole authority).

## 3. Dispatch (all §1 pass => paste GOAL verbatim; brief = authority)

- Authorities with write-time shas (`git log --oneline -1 -- <path>` @`684405a`): goal = `docs/p3-t3-seat-brief-1.md` **e8a591a** (over `abb0be2`/`9e69f49`); landing checklist = `docs/p3-t3-consolidate-1.md` **ee048ac** (over `429503c`); T-d authority = `docs/p3-td-presheet-1.md` (`b6bc58c` + drift-append `c1cfd28`, per eaa5d5d/ee048ac). RE-RESOLVE-AT-WAKE: re-run `git log --oneline -1 -- docs/p3-t3-seat-brief-1.md` and `git log --oneline -1 -- docs/p3-t3-consolidate-1.md` and `git log --oneline -1 -- docs/p3-td-presheet-1.md`; if either moved, use wake value (sheets may gain errata between ink and wake).
- Gates (wake-pack row 5): **t23 §2 plus-4 CHECKs — hg3 64→68 label / 63→67 truth**; **regen GUARD-miss = STOP** (never retype blind from era-peek; E6 table sole regen authority); **g9_log cap 256→512 flip** (H6, T3's own); **T-d PRE-TYPED** (supersedes HOLD — ca63288 "T-d stays v7b-green-gated" grammar stale; 68⇒GO-landed, 64+PARTIAL⇒HOLD naming-carrier-shape branch retired).
- T-d seat verify ONE command: `git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED'` == **1**.
- Arm condition (wake-pack Seat 5 row): v8+v9+v10 batch landed (P2: pad count 3 / `93f0e5fa` / batch-land commit present) AND T2 landed (P3: `"tts"`==1, `g9_t2_`≥1 ⇒ delete T3's own def row — EV-4, t23 §3; double-def = link error, stop-(c) grammar).
- T3 scope per brief §1/§8: ONE commit (code + landing receipt) or a stop-datum commit; **1 event typ / cap 2**, **HARD CAP 50 min seat wall-clock** → commit PARTIAL with explicit NOT-seat-ready rows. Own-path list exactly: `host/bringup/gen_ladder9_trial.py` · `host/bringup/include/ladder7_run_prelude.h` · `host/bringup/include/ladder9_trial_prelude.h` · `host/bringup/ladder7_seam.cpp` · `host/bringup/hg3_trial_seam.cpp` · `host/bringup/hg3_trial_test.cpp` · `docs/p3-t3-seat-1.md` (seat writes; states grep figures per intake-greps-govern).

## 4. Abort rows (any mismatch => do NOT dispatch)

1. T2 unlanded/stopped (§1 rows 2–3 both fail) ⇒ T3 stays PARKED; route per consolidate §1 branch B (no PUSH; re-dispatch per wake-pack header grammar; check which upstream row is actually missing — rows 1–4 hard-order law; P2 FAIL ⇒ queue STOP, wait for rows 1–4). Re-arm this card at T2 landing.
2. T3 landed out of order (§1 row 6: `g9_log[256]` == 0 / `g9_log[512]` == 1 before this wake) ⇒ queue violation; STOP, escalate to Scott — never dispatch T3 on top of an already-flipped marker.
3. hg3 intake ≠ 64 label / 63 truth at wake (§1 rows 7–8) ⇒ collision detector fired, not meter growth — STOP-with-datum to ledger, never type around (t23 §2; brief §5 hg3 row).
4. T-d PRE-TYPED marker ≠ 1 (§1 row 11) ⇒ TD-FOLD/ERRATA-5-ADD state drifted — STOP-escalate; never re-type T-d blind from decode/era-peek.
5. Pin moves without declaration (gitlink ≠ `8369a016f`, waiver ≠ `93f0e5fa`, driver ≠ 42, trio `c5dbc75d…`/`d5ede9bb…`/`0da56e92…` or L9 fnvs/supply goldens moved) ⇒ collision STOP; waiver: any other sha needs Scott's explicit OK (ERRATA-4 §F). Era-pin move at seat = STOP (bump HELD for #432 land-or-die).
6. T3 landed-out-of-order or T2 landed with T3 already flipped (P4-class anomaly) ⇒ STOP-census, never paper over (consolidate §1 branch E).

Cites ancestor-of-write-HEAD `684405a` verified same-turn: `e8a591a` `ee048ac` `abb0be2` `9e69f49` `429503c` `b6bc58c` `c1cfd28` `eaa5d5d` `8fd4047` `ca63288` `10ee3ac` `25ed29d` `b591551` `1420448` `02ac575` `31c7042` YES; `93f0e5fa` = waiver-LAW value, never ancestor-claimed. Discipline: no -A, no amend, no push, no kanban, no builds; Scott Lowry identity; committed reads via `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` detached-sync verified same-turn, checkout untouched; era reads object-level only; disc paths never printed; local_assets path-class only; live sibling docs (`p3-repin-426-9.md`, `p3-wake-pack-1.md`, `p3-seat5-arm-1.md`, `p3-rc-arm-1.md`, `p3-t2-arm-1.md`) stayed out, cited read-only. Claims==stat: docs/p3-t3-arm-1.md (1 file)
