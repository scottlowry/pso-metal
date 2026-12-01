# P3-BK-ARM-1 — pre-inked BK (brand-knob) arm card: run verbatim the moment T3 lands (chain a3-fix → R-c → T2 → T3 → BK; wake-pack row 6; ZERO-BUILD; trigger only — brief is authority)

GOAL (paste-ready): `Execute docs/p3-bk-seat-brief-1.md (6e2c02d) VERBATIM at landing HEAD — brief = authority, this card = trigger only. SEAT 6, 1 event / cap 2, HARD CAP 40 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-bk-consolidate-1.md (cca138c).`

## 1. T3 landing verify (tip = landing; all rows must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # landing HEAD <L> — record in wake receipt
git log --format=%s | grep -m1 -E '^P3-T3-SEAT-1 '                          # T3 landing (t3 brief §8 skeleton) — expect >=1; 0 => T3 unlanded => §4 row 1
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect 512 (T3's flip); 256 => T3-unlanded => §4 row 1
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^\s*#'   # expect 67 truth (label 68); 63/64 => T3-unlanded => §4 row 1
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('               # expect 68 label
# rows 1–5 witnesses (brief §3 P1–P8; intake greps govern — ledger §0 law):
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'                  # expect #define RB_CANARY_MAX 12 (R-c landed) — 8 => R-c unlanded; 7 => a3-fix unlanded => §4 row 1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4964'              # expect >=1 (E2 landed; TI 0.2625 / CANARY 0.6851 band = BASELINE); 0 => E2 unlanded => §4 row 1
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'    # expect 1 (chrome-page CHECK present = menu 14 era); 0 => R-c unlanded => §4 row 1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('               # expect 42 UNMOVED (stop-7; comment-only E2 diff cannot move); ≠42 => witness-stack break => §4 row 3
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF 'int k = 8 + seq_tiles[i][4];'   # expect 3 (H2 :1187 / H3 :1220 / :1422 S2-internal — NEVER edit :1422)
git show HEAD:host/gx/preview/preview.sh | grep -c 'GX_LOGO_BRAND'          # expect 0 pre-land (row 6 unlanded); ≥1 => BK already landed => §4 row 1b
git show HEAD:host/gx/preview/preview.sh | sed -n '54,55p'                  # expect first-lander alternation window\|dl\|menu\|logo\|logo-genuine\|frames-genuine (no title-*) — T4-first branch carries title-* => needle-quote re-anchor (t45 §1 / t45b stop-5), never line-number; third-party grammar => §4 row 5
```

Gate rows (wake-pack row 6 — post-landing battery; run at seat HEAD, truth = run.sh printf, never file grep — ledger §0 law): fixture/genuine **13/13 · 13/13** · frames **24/24** · frames+exit **37/37** (non-sega: 37/37 + **7 SKIPPED** lines) · settled **25/25 ALL brands** (sega/st/adx) · driver CHECK **42 UNMOVED** · menu **14/14** post-R-c · hg3 **68/67** (T3) · run.sh rc=0 + 14×EXIT=0 · all §6 pins byte-exact · gitlink `8369a016f` · waiver `93f0e5fa` only (`d4382fcd` ⇒ STOP — v8 unlanded).

## 2. Prior state (verified same-turn at write-HEAD `684405a`)

- `git merge-base --is-ancestor f82e564 HEAD` YES — REPIN-V11-SEAT landed; waiver `93f0e5fa` in tree; hg3 **64 label / 63 truth**; g9_log cap **256** @`:28`; no `P3-T3-SEAT-1` in history (T3 UNLANDED — card armed and waiting).
- T3 unlanded; a3-fix/R-c/T2 also UNLANDED at write-turn: `:57` reads `RB_CANARY_MAX 7`, `0.4964` == 0, `A88C5A36FCE92E31` == 0; driver CHECK 42 (call-site-anchored 41); RB_CANARY sole home = `gx_menu_driver.cpp`; `int k = 8 + seq_tiles[i][4];` == 3; `GX_LOGO_BRAND` == 0; `preview.sh` `:54-55` first-lander alternation (no `title-*`).
- 0-dirt baseline (post-`f82e564`): `git status --porcelain | grep -c '^ M'` == 0 (authoritative per `acaa1ca` dirt-errata — the seat4/seat5-era "expect 13 M" rows are stale; re-read as 0 M + untracked `build/` dirs (bringup/gxdl/gxwindow/input/vi_branch) + `scratch/`; never chase ghost dirt).
- `git ls-tree HEAD external/pso-decomp` == `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` — gitlink unchanged, checkout untouched.
- STALE-ROW LAW: brief/consolidate preamble rows citing "13 M" + `d4382fcd` are stale by one event — expect 0 M + `93f0e5fa`; the waiver moves ONLY as `93f0e5fa` (v8 one-disclosed-commit, ledger §F); any other hash move needs Scott's explicit OK.

## 3. Dispatch (all §1 pass => paste GOAL verbatim; brief = authority)

- Authorities with write-time shas (`git log --oneline -1 -- <path>` @`684405a`): goal = `docs/p3-bk-seat-brief-1.md` **6e2c02d** (over `731c463`); checklist = `docs/p3-bk-consolidate-1.md` **cca138c** (over `362bb37`); intake GO = `docs/p3-brandknob-intake-1.md` **2897ed4**; sheet = `docs/p3-brand-knob-1.md` **f3fc36a** + ADDENDUM **5825c2b**. RE-RESOLVE-AT-WAKE: re-run `git log --oneline -1 -- docs/p3-bk-seat-brief-1.md` and `git log --oneline -1 -- docs/p3-bk-consolidate-1.md`; if either sha moved, use wake value (sheets may gain errata between ink and wake).
- BK is pack row 6 — T3 (row 5) MUST land first (chain order a3-fix → R-c → T2 → T3 → BK); rows 1–5 landed per brief §3 P1–P8 (v10 GeoTypes `GC_Mtx`≥1 + probe green, a3-fix E1/E2, R-c menu 14, T2, T3 hg3 68/512). Gate rows above; seat-time re-anchor duty (stop-8): a3-fix E2 comment-only diff at `gx_logo_driver.cpp:919` ⇒ every H2–H7 needle is BELOW :919 — re-grep every intake-§1 needle string verbatim at typing HEAD, use printed lines (needle-not-line; strings stay unique). Dispatch does NOT run the §7 capture recipe (owner/eyeball loop); st/adx fnvs `0xD3018C25BA766BD6` / `0x00AA24B290CB3926` are capture-confirmation, NOT gates.

## 4. Abort rows (any mismatch => do NOT dispatch)

1. T3 unlanded / landed-but-anomalous (§1 rows 2–5 fail, or T3 landed with double-dispatch) => BK stays PARKED, chain halts at T3; dispose T3 stop-datum per `docs/p3-t3-consolidate-1.md` (`ee048ac`); re-arm this card at T3 landing. `GX_LOGO_BRAND` ≥1 => BK already landed => STOP-escalate, never double-dispatch.
2. a3-fix E2 receipt deviation >0.005 (actuals vs TI 0.2625 / CANARY 0.6851) => NO DISPATCH: escalate per `5913b8b` §1 branch B — never seat atop a deviated baseline.
3. Driver CHECK ≠42 (stop-7 witness-stack break) => STOP-with-datum to ledger, never type around; also `0.4964` == 0 (E2 unlanded) => stop-datum only.
4. Moved undeclared pin — any trio sha/size, L9 fnv, supply golden, gitlink, or waiver differs from §1 values without explicit declaration in the T3 landing msg => STOP-census per `dd560ff` §2/§4 stop-12: escalate to Scott, never retype/absorb.
5. `preview.sh` T4-first branch (`title-synth|title-genuine` in :54-55) => re-anchor by needle quote, splice BRAND validation after the LIVE case line (t45 §1 / t45b stop-5); neither grammar => third-party edit => STOP.

Cites ancestor-of-write-HEAD `684405a` verified same-turn: `f82e564` `6e2c02d` `cca138c` `731c463` `362bb37` `2897ed4` `f3fc36a` `5825c2b` `10ee3ac` `25ed29d` `e8a591a` `ee048ac` `acaa1ca` `dd560ff` `5913b8b` YES; `93f0e5fa` = waiver-LAW value, never ancestor-claimed. Discipline: no -A, no amend, no push, no kanban, no builds; Scott Lowry identity; committed reads via `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` verified same-turn, checkout untouched; disc paths never printed; local_assets path-class only; live sibling docs stayed out. Claims==stat: docs/p3-bk-arm-1.md (1 file)

RACE DISCLOSURE (own-path append, no amend — repo law, race precedent `9b7a105`): commit `521b458` claimed own-path add but its stat shows 3 files — this card + `docs/p3-eyeball-pack-1.md` + `docs/p3-t7-arm-1.md` — because those sibling files were pre-staged in the shared index when the bare `git commit` fired (lane-end law breach: lanes must commit with explicit pathspec `git commit -m MSG -- <own-path>`, never bare). Content intact, both lanes disclosed; no rewrite, no amend, no push. Sibling staged `docs/p3-waiver-audit-1.md` in the index left untouched.
