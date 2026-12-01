# P3-T6B-ARM-1 — pre-inked T6b arm card: run verbatim the moment T6a lands (T6a = pump-link, wake-pack row 7; ZERO-BUILD; trigger only — brief is authority)

BANKED-ROW CARD — FIRES-AFTER-PACK-ROWS, NOT-NOW. Banked post-§8 row (wake-pack §9.3: T6b `5c9f4db`(+`fd16fac`+`88e4c48`+`1fe277b`) / checklist `1b2d13b`; no arm cards — serial cite-only per 334e77e §4); NOT a wake-pack §8/Seat dispatch row (reconcile `3370734` R1 gap). MAY FIRE ONLY after the pack rows ahead of it in the chain (through T5 — rows 2–9: a3-fix → R-c → T2 → T3 → brand-knob → T6a → T4-synth → T5-capture) have dispatched, per 334e77e §4 serial law (T6b land = serial-cite-only prerequisite for T9a/T9b; receipt grep figure binds). DO NOT dispatch now.

GOAL (paste-ready): `Execute docs/p3-t6b-seat-brief-1.md (5c9f4db) VERBATIM at landing HEAD — brief = authority, this card = trigger only. T6b LEG B (pump state-machine), 1 ev typ / cap 2, HARD CAP 25 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t6b-consolidate-1.md (1b2d13b).`

## 1. T6a landing verify (tip = landing; all rows must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # landing HEAD <L> — record in wake receipt
git log -1 --format=%s | grep -c 'P3-T6A-LAND'                              # expect 1 (P3-T6A-LAND-1 grammar, t6a brief §7); 0 => unlanded => §4 row 1
git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'INPUT_OBJS'                    # expect >=3 (A1–A6 landed, 0->>=3); 0 => T6a unlanded => §4 row 1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF 'void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }'  # expect 0 (A6 stub needle removed); 1 => §4 row 1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('              # expect 42 naive (C5/CA-A3-1, T6a Δ0); !=42 => stop-5, never type around
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('             # expect 68 label (67 truth, post-T3 ERRATA-3 +4; T6a Δ0); 64/63 => T3 unlanded => §4 row 2
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect cap 512 (T3 landed); 256 => T3 unlanded => §4 row 2
git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/gx   # expect 0 — pump-flip under gx = census stop-5 violation => §4 row 3
git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/     # expect hits ONLY under host/input (286 flip code = T9b surface; T6a consumes none)
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                  # expect 93f0e5fa STABLE (v8 landed; any other => waiver law => STOP)
```

## 2. Prior state (verified same-turn at write-HEAD `67efe13`)

- Brief `5c9f4db` (+`fd16fac`+`88e4c48`+`1fe277b`, tip `1fe277b`) and consolidate `6c16996` (+`1b2d13b`, tip `1b2d13b`): ancestor YES. ALL pack rows through T5 UNLANDED at write-turn — T6a UNLANDED: `INPUT_OBJS`==0, stub needle==1, driver 42/41, hg3 64/63, g9_log 256 @:28, prelude TTitleMenu 0, `update_title_prompt` 0, menu :57 == `RB_CANARY_MAX 7`, `A88C5A36`==0, pump sites host/input==0 and host/gx==0; waiver `93f0e5fa…`; 0-dirt; gitlink `8369a016f` HELD; trio==4; L9 fnvs==4; L9S2_==33; run.sh==14.
- T6b brief P1–P6 at write-turn: P1 SAT (waiver `93f0e5fa`); P2 FAIL (T3 unlanded); P3 FAIL (hg3 64 < 67+6 serial); P4 FAIL (pump sites host/input==0 — 286flip unlanded); P5 FAIL (A6 unlanded); P6 PARTIAL (pins/trio/L9/L9S2_/run.sh/gitlink OK; OQ4 seat duty at typing time). Stale-row flag: seat4/seat5-era "expect 13 M" rows stale — expect 0 M + untracked build/.

## 3. Dispatch (§1 rows pass => paste GOAL verbatim; brief = authority)

- Authorities with write-time shas (`git log --oneline -1 -- <path>` @`67efe13`): brief = `docs/p3-t6b-seat-brief-1.md` **1fe277b**; checklist = `docs/p3-t6b-consolidate-1.md` **1b2d13b**. RE-RESOLVE-AT-WAKE: re-run both `git log --oneline -1 -- <path>`; if either sha moved, use wake value (sheets may gain errata between ink and wake).
- Banked-row law: serial cite-only per `334e77e` §4 (T6b land = serial continuity prerequisite for T9a/T9b — receipt grep figure binds); queue position per `1b2d13b` §0 = after 286flip, before T7→T8→T9a→T9b (`7329b6c` §6); T6a consumes NO blocker (`4d1be61` §7: next-wake = T6b arm check, ONE-LINE RE-STATE HOLD UNCHANGED, 286-flip CODE gate stands, §6.5 firewall). Pack rows 2–9 (through T5) dispatch first — T6a is row 7, T4/T5 (rows 8/9) dispatch after it and BEFORE this card fires.

## 4. Abort rows (any mismatch => do NOT dispatch)

1. T6a stopped/unlanded (§1 row-2 == 0 or any §1 row fails) => T6b stays PARKED; chain halts at T6a; dispose per `4d1be61` stop-datum; re-arm this card at T6a landing.
2. T3/286flip still unlanded at T6a landing (hg3 < 67/68, pump sites host/input == 0, or g9_log cap != 512) => T6b HOLD stands — 286-flip CODE gate is T9b's precondition surface (brief §4); do not dispatch; re-arm after the blocker lands.
3. Moved undeclared pin (trio/L9 fnvs/L9S2_/gitlink/waiver) => stop-12: escalate to Scott, never retype/absorb (`dd560ff` §2 zero-pin-move promise).
4. Typed-form slip (`{95}` payload or `0x8|0x20000000` word) => branch D STOP-census, revert leg B, no push, escalate (`1b2d13b` §1 branch D / brief stop-4/5). Pump-flip assignment under `host/gx/**` => census stop-5 violation, revert (`1b2d13b` branch D / brief stop-12).

Cites ancestor-of-write-HEAD `67efe13` verified same-turn: `5c9f4db` `fd16fac` `88e4c48` `1fe277b` `6c16996` `1b2d13b` `7329b6c` `2230ba3` `ee519dd` `334e77e` `3370734` `dd560ff` `9b7a105` `5f75f60` `69aa327` `4d1be61` `85f0124` YES; `93f0e5fa` = waiver-LAW value, never ancestor-claimed. Discipline: no -A, no amend, no push, no kanban, no builds; Scott Lowry identity; committed reads via `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` detached-sync verified same-turn, checkout untouched; disc paths never printed; local_assets path-class only; live sibling docs (incl. untracked T6a arm card, T7 arm card, T9b reanchor) stayed out. Claims==stat: docs/p3-t6b-arm-1.md (1 file)
Drift disclosure (own-path append, no amend): write-step HEAD `67efe13` moved mid-lane to commit-step HEAD `98aa432` (docs-only waiver-stamp wave + T9b reanchor, zero host/ code delta; all §1/§2 absolutes re-verified identical at `98aa432` same-turn: hg3 64/63, g9_log 256@:28, prelude TTitleMenu 0, driver 42/41, stub needle 1, INPUT_OBJS 0, menu :57 RB_CANARY_MAX 7, waiver 93f0e5fa, 0-dirt, gitlink 8369a016f, trio 4, L9 fnvs 4, L9S2_ 33, run.sh 14, pump sites 0/0); all cites ancestor YES at commit-step HEAD — card armed-for-nothing (all pack rows unlanded), FIRES-AFTER-PACK-ROWS, NOT-NOW.

RACE DISCLOSURE (own-path append, no amend — race precedent `9b7a105` + race-errata-2 `afa5fff`): commit `215d524` (own-path add, bare commit) swept sibling pre-staged `docs/p3-t8-arm-1.md` (52-line T8 arm card, own Claims==stat + drift disclosure) into its stat — 2 files ≠ Claims line (1 file); content legitimate and intact, no rewrite, no amend, no push; lane-end law breach recorded (bare commit must be `git commit -m MSG -- <own-path>`). Sibling staged `docs/p3-t6a-arm-1.md` in the shared index was NOT touched, never swept, never "repaired" — left staged for its own lane.
