# P3-T7-ARM-1 — pre-inked T7 arm card: run verbatim the moment T6b lands (FIRES-AFTER-PACK-ROWS — NOT-NOW; ZERO-BUILD; trigger only — brief is authority)

GOAL (paste-ready): `Execute docs/p3-t7-seat-brief-1.md (e13b9ca, dirt-errata over e5adf7e) VERBATIM at landing HEAD — brief = authority, this card = trigger only. SEAT 7 T7, 1 ev/cap 2 (t7 §5), HARD CAP 25 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t78-consolidate-1.md (83c2d61).`

## 1. T6b landing verify (tip = landing; all rows must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # landing HEAD <L> — record in wake receipt
git log -1 --format=%s | grep -c 'P3-T6B-LAND-1'                          # expect 1 (P3-T6B-LAND-1 grammar, 6c16996 §1); 0 => t7-brief P4 pattern: check P3/P4 rows directly; both fail => §4 row 1
git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/   # expect ≥1 under host/input ONLY; any hit under host/gx/** => §4 row 3
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'update_title_prompt'  # expect ≥1 (P4, t7 §1); 0 => T6b unlanded => §4 row 1
git show HEAD:host/bringup/include/ladder9_trial_prelude.h | grep -c 'TTitleMenu'  # expect ≥1 (P2, T3 carrier); 0 => §4 row 2
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect cap 512 (P2); 256 => §4 row 2
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF 'pso_input_key_report({97},1)'  # expect ≥1 post-T6b (E-1/E-3 corrected payload); 0 => §4 row 1
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF '{95}'            # expect 0 (mask-4-UNREACHABLE dead payload, P6); ≥1 => §4 row 5
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c '0x20000000'        # expect 0 (E-2 hand-extension slip, P6); ≥1 => §4 row 5
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'handle_cursor_input'  # expect 0 pre-T7 (T7's own slice; ≥1 => T7 already landed => STOP, escalate)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('              # expect 42 UNMOVED (MUST-NOT, CA-A3-1)
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'  # expect 4 (trio pin rows, t78 §5)
git ls-tree HEAD external/pso-decomp                                      # expect 160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975 (gitlink HELD)
```

Deviation rule (t78 §3 dep-graph / t7 §2 P5): whichever suspension regime T6b landed, goldens press ≥w33 (ctor `TTitleScene.cpp:342-344` SUSPENDS menu, un-suspend only via `set_flag_and_clear_download` `:248-254` fired by `TScreenFadeIn` callback minted `:365`; fade law `TScreenFadeController.cpp:96-105` alpha 255 −8/frame ≤0 @frame 32) — pre-w33 press => stop-5, pin-flag receipt, never type around.

## 2. Prior state (verified same-turn at write-HEAD `684405a`)

- `git merge-base --is-ancestor f82e564 HEAD` YES — REPIN-V11-SEAT landed (receipt c639659); waiver `93f0e5fa` in tree (`git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256` == 93f0e5fa…).
- T6b UNLANDED at write-HEAD: `update_title_prompt` grep == 0; 285/286 flips == 0 sites under host/ (`git grep` row empty); papers 229ec69/056129a ancestors YES but NOT sufficient (n286=8).
- T3 UNLANDED: prelude `TTitleMenu` == 0; seam `g9_log[256]` @:28 (cap 256, not 512).
- driver 42 naive / 41 call-site-anchored (UNMOVED); menu CHECK( == 8 (file grep — NOT the meter); `A88C5A36` == 0; `0.4964` == 0; `spawn_canary(` == 8 (pre-E1); trio rows == 4; gitlink `8369a016f` HELD.
- 0-dirt baseline per dirt-errata authoritative command: `git status --porcelain | grep -c '^ M'` == 0; untracked = 5 `build/` dirs + `scratch/` (6 entries) — never committed, never read as source.
- Live sibling docs p3-rc-arm-1/p3-t2-arm-1/p3-bk-arm-1/p3-t6a-arm-1/p3-t3-arm-1 (landed 2e7eae8)/p3-supply-preflight-1 (landed a280bcd)/p3-meter-ledger-1/p3-wake-pack-1 stayed out, cited read-only.
- STALE-ROW FLAG: seat4/seat5-era "expect 13 M" rows in briefs are stale by one event — expect 0 M (f82e564); brief preamble "13 dirty seat files as-found" do not chase.

## 3. Dispatch (all §1 rows pass => paste GOAL verbatim; brief = authority)

- Authorities with write-time shas (`git log --oneline -1 -- <path>` @`684405a`): goal = `docs/p3-t7-seat-brief-1.md` **e13b9ca** (dirt-errata over e5adf7e); landing checklist = `docs/p3-t78-consolidate-1.md` **83c2d61** (dirt-errata over 0382da6, SHARED with T8a/b/c — verify exact filename via `git ls-tree HEAD docs/` before dispatch). RE-RESOLVE-AT-WAKE: re-run both `git log --oneline -1 -- <path>`; if either sha moved, use wake value.
- T7 is BANKED (no pack row; serial cite-only per 334e77e §4) — FIRES-AFTER-PACK-ROWS, NOT-NOW: chain order per t78 §3 dep-graph `v8 → 285 → 286 → T6b → T7 → T8a → T8b → T8c → T9a`; T6a (row 7) is NOT a T7 prereq (t78 §3, t7 stop-1). T7 does NOT arm until T6b lands AND its §1 rows pass.

## 4. Abort rows (any mismatch => do NOT dispatch)

1. T6b stopped/unlanded (§1 rows 2/4 fail) ⇒ T7 stays PARKED; chain halts at T6b; dispose T6b stop-datum per `docs/p3-t6b-consolidate-1.md` (6c16996); re-arm this card at T6b landing.
2. Precondition P1/P2 fail (v8 unlanded / T3 carrier+cap missing) ⇒ no typing; v8 unlanded ⇒ baseline red-at-link, stop-datum; T3 unlanded/out-of-order ⇒ STOP-datum (t7 brief §2 P1/P2).
3. Pump-flip site under `host/gx/**` ⇒ census violation, revert, escalate (t7 §5 stop-11).
4. Moved undeclared pin — trio / gitlink / waiver / driver ≠42 / menu printf ≠14/14 / run.sh ≠14 ⇒ STOP-census per `dd560ff` §2 / `dd560ff` §4 stop-12: escalate to Scott, never retype/absorb.
5. Corrected-form violation — `{95}` ≥1 or `0x20000000` ≥1 at T6b landing (P6), or any t7 §2 quote-needle `grep -cF` ≠ 1 (P7 typed-form-blind) ⇒ STOP that leg, re-anchor vs landed text, pin-flag receipt; never type blind.
6. Fade suspension regime mismatch — pre-w33 presses typed, or T6b drive honors suspend inconsistently ⇒ stop-5, pin-flag receipt, no dispatch.

Cites ancestor-of-write-HEAD `684405a` verified same-turn: `10ee3ac` `25ed29d` `e5adf7e` `e13b9ca` `83c2d61` `0382da6` `5f75f60` `7e72fc8` `5c9f4db` `6c16996` `f693125` `85f0124` `f82e564` `6ede866` `c1cfd28` `229ec69` `056129a` `334e77e` `76ec006` `2c22284` `5916d96` `1b2d13b` `ee0a191` `fd16fac` `88e4c48` `1fe277b` `5c9f4db` YES; `93f0e5fa` = waiver-LAW value, never ancestor-claimed. Discipline: no -A, no amend, no push, no kanban, no builds; Scott Lowry identity; committed reads via `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` detached-sync verified same-turn, checkout untouched; disc paths never printed; local_assets path-class only; live sibling docs stayed out, cited read-only. Claims==stat: docs/p3-t7-arm-1.md (1 file)
Drift disclosure (own-path append, no amend): write-step HEAD `684405a` moved mid-lane to `a280bcd` = P3-T3-ARM-1 (2e7eae8) + P3-SUPPLY-PREFLIGHT-1 (a280bcd), docs-only, zero code delta; all §1/§2 absolutes re-verified identical at `a280bcd` (42/41, `:57`=7, prelude `TTitleMenu` 0, `g9_log[256]` @:28, flips 0, `update_title_prompt` 0, kbd 0/0/0, trio 4, waiver `93f0e5fa`, gitlink `8369a016f`, 0 M) and all ancestor cites re-YES at `a280bcd` same-turn — T6b still unlanded, card armed and waiting.
