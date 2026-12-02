# P3-A3FIX-INTAKE-1 — a3-fix seat (SEAT 2) intake card: needle re-verify @`2897ed4`, expected meter Δ0 intake→landing, collision exclusion vs live v7+v7b batch (ZERO-BUILD, 2026-12-01)

Card for `docs/p3-a3-fix-1.md` seat, SEAT 2 — immediately after the live combined v7+v7b
seat batch (halt-memo: batch stopped pre-commit, rerun first on resume per 426-5 §2).
HEAD `2897ed4` verified same-turn at write; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975`
(`git ls-tree HEAD` same-turn, era pin `8369a016f`) untouched; all counts via
`git show HEAD:<path> | grep` — working tree never read; 13-file dirty v6 baseline never
touched; `git status --porcelain -- host/gx/dl/` = empty (a3-fix surface clean).
Band `af7e609..HEAD` non-docs = `host/input/input_state.cpp` + `host/link/host_backings.c`
only (54b974f comment-cite remaps) — neither on a3-fix surface;
`gx_logo_driver.cpp` md5 `c91647d2a435c2e7e5f7f9d2dcfefd07` @HEAD == l7p4-refix §0/§9
receipt at both ends (1780 lines); `host/gx/dl/` empty in `git diff --name-only 712618b..HEAD`
⇒ rb-integration cites hold; `af7e609` = ancestor, `9c6d1e0` resolvable post-rewrite.

## 1 — Typed old sides re-verified @`2897ed4` (all same-turn; p3-l7p4-refix-1.md §3/§4)

Driver `host/gx/dl/gx_logo_driver.cpp`, `grep -cF` counts:

| needle (verbatim) | count | line |
|---|---|---|
| `the pre-fix behavior, the owner's "random lines") must land >=0.5.` (§3 needle) | 1 | :919 ✓ |
| `* Gate can fail both ways` (§3 insert anchor, after :919 before :920) | 1 | :920 ✓ |
| `static unsigned canary_flat` (§4-1) | 1 | :924 ✓ |
| `double c_ti = coh(got` / `double c_flat = coh(canary_flat` (§4-2) | 1 / 1 | :974 / :975 ✓ |
| `threshold 0.500; noise ~1.0` (§4-3) | 1 | :976 ✓ |
| `CHECK(c_ti < 0.5 && c_flat >= 0.5,` (§4-4) | 1 | :978 ✓ |
| SKIPPED leg `CHECK(1, "L7-P4 coherence gate SKIPPED …` (:982) | 1 | :982 ✓ |

Anatomy spot-checks (§1 cites): `rgb()` lambda :936 ✓; H-adj :940 / V-adj :945 ✓; xorshift
seed :952 (FY body :955-962) ✓; flat-expand callsite :927 present — doc prose abbreviates
2nd arg (`fmt,` vs landed `g_host_tlut_banks[0].fmt,`): cite-shorthand, NOT a §3/§4 needle,
non-blocking; return statement at :972, lambda close `};` at :973 — doc "(#973)" cite off-by-
one inside its own :936-973 block range, zero seat effect; twin `p2frmb_coherence` :334-361 ✓;
:915-983 window `CHECK(` = 2 (:978 + :982) — denominators exactly as l7p4-refix §6 asserts.
**All five typed needles + anchor count==1 at cited lines: l7p4-refix §7 stop-4 discharged
pre-seat; no re-anchor owed.**

E1 inventory anchors (rb-integration §5) @HEAD: `gx_menu_driver.cpp` `:57`
`#define RB_CANARY_MAX 7` ✓; `:215/:221/:222` cream `PACK(246,238,222,255)` ✓; `:233` cream ✓;
`:234` `PACK(0,0,0,255)` ✓ (string count==2 in file — line-cite-driven edit, not string-unique);
`:235` `PACK(164,0,0,255)` ✓; `:436` ±0 CHECK wording ✓. `gx_logo_clut.h`: rgb5a3 body
:73-86 ✓ (V-bitrep), fmt-2 callsite :139 ✓, ti8x4 law :157-166 ✓, CMPR-rgb565-only :216-217 ✓, le5a3
oldpol callsites :272-273 ✓. `rgb5a3_rgba8_oldpol` repo-wide = 7 hits (clut.h 4: fn def :59 + 2 callsites :272-273 + 1 comment :54; driver CA-A3-2 +3) ⇒ E1 LANDED (3f453c7) —
oldpol-pinned exemption: L9-U3 le5a3 canary receipt EXONERATED byte-for-byte (oldpol-pinning is the exoneration); a3-fix-first precondition for R-c discharged.

## 2 — Expected meter deltas, intake→landing (a3-fix §4: values move, leg counts NEVER)

Driver naive `grep -c "CHECK("` = **42** @HEAD (truth callsites 41; ledger §0 label law).
CA-A3-1 declares §4 STAYS "logo suite leg counts" ⇒ **42 must read 42 at intake grep**;
l7p4-refix :919 diff is comment-only ⇒ denominators byte-identical.

- **a3-fix @intake**: hg3 63 truth / 64 label Δ0 (no hg3 file opened); menu **13/13 leg-count**
  (values-only §2c); driver naive grep **42**; fixture 13/13, genuine 13/13, era regime 13/13,
  frames 24/24, exit 37/37, settled 25/25, AV-1 10/10, prs 16/16, ladder7 62/62, walk 26/26,
  input 17/17, run.sh EXIT=0 ×14 — ALL Δ0. E2 predicted L7-P4 print under committed V-bitrep:
  **TI 0.2625 / CANARY 0.6851** (4dp; l7p4-refix §6 — STOP-3 STABLE / NO-FIRE, floor 0.500
  kept as owner tile-pair midpoint 0.4964).
- **MUST NOT move**: CMPR trio — composite `c5dbc75d…`/18011 B (full:
  `c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb`), capture `d5ede9bb…`/
  29799 B, canvas `0da56e92…`/12082 B; L9 fnvs (C2 `0x40CAE59E…`, G1 pair `0xFC6DDD85…`,
  H1 `0x0D55D692…`, F1 `0x652A191B…`/`0x1228EAD3…`) + L8-P3/4; supply goldens sinbd
  `0x580CC3F5…` / hyouji_a `0x7818A36A…` / font `0xBD4DD1C8…`; era pin gitlink `8369a016f`;
  driver total 42; every suite leg count above; waiver pin — frozen this seat, but intake-grep
  the landed header sha (C6: current `93f0e5fa`-era, NOT a3-fix §4's `d4382fcd` cite).
- **MAY move**: decode-anchor wants retyped — bank `40A37C89BD9DC619` / box `8A580ADF570EF35B`
  / page `A88C5A36FCE92E31`, 32/34 rc-retype slots, PACK `0xF6EEDEFF`→`0xBBBBBBFF` (×4),
  `0xA40000FF`→`0x000000B6`, `0x000000FF`→`0x00000000`; le5a3 canary bodies (old-polarity
  pinned); RB_CANARY_MAX 7→8 at E1 (id 8 = CA-A3-2; R-c lands final 12); logo L7-P1..P3
  printed runtime-self fnvs (no compiled-in expected, verdicts GREEN); doc retype rows
  (rd-tree §3, rc-prep §4, seq9 §7); **brand-knob cite line-shifts below
  `gx_logo_driver.cpp:919` (+7 comment-line insert §3) are cite-updates, NOT pin moves** —
  needle strings stay unique.

**ZERO-PIN-MOVE PROMISE (explicit):** the a3-fix seat moves ZERO hashes and ZERO leg counts —
decoder-body edit reaches only `gxh_rgb5a3_rgba8`; every §4 STAYS pin above byte-exact at E2;
any move = collision STOP (a3-fix §7 stop-4).

## 3 — Collision zone vs live v7+v7b batch (checked file-by-file at `2897ed4`)

Live batch file list (per brief; verified present/absent in HEAD tree same-turn):
ladder preludes `ladder5_tex_prelude.h`, `ladder6_tex_prelude.h`, `ladder6_gx_prelude.h`,
`ladder6_logo_prelude.h`, `ladder7_run_prelude.h`, `ladder9_trial_prelude.h` ·
`hg3_trial_seam.cpp` · `ladder7_seam.cpp` · `ladder7_test.cpp` · `host/input/input.mk` ·
`host/gx/vi_branch.mk` · `host/bringup/gen_ladder6_slices.py` · dolphin/mtx shims
(`compat/collision/pin_dolphin_types.h`, `compat/dialect/pshim/dolphin/hw_regs.h`,
`compat/facade/dolphin/os/{OSAlloc,OSTime}.h`, `compat/repin/dolphin/**` ×6,
`host/bringup/include/dolphin/os/OSAlloc.h`, `host/input/include/dolphin/pad.h`,
`host/psosh_mtx.h`).
a3-fix file surface: `host/gx/dl/gx_logo_clut.h` + `host/gx/dl/gx_menu_driver.cpp` +
`host/gx/dl/gx_logo_driver.cpp` comment line at :919 (+ docs rows above).
**Intersection = ∅** — every live-batch path checked at HEAD; the two `ladder6_*_prelude.h`
share the `host/gx/dl/` directory but zero filenames; a3-fix opens no prelude/seam/mk/py/shim.
Dirty-13 set disjoint too (none under `host/gx/dl/`). Seat order unchanged: v7+v7b lands
FIRST (its regen legs move glue/regen fnvs — legit moves, not a3-fix's surface).

## 4 — Stops (numbered)

1. E2 L7-P4 print deviates **>0.005** on either leg from TI 0.2625 / CANARY 0.6851 (4dp) ⇒
   l7p4-refix §4 fallback armed (same E2 event, ONE follow-on commit); unexplained after
   fallback ⇒ escalate.
2. E2 print `c_flat < 0.500` OR `c_ti ≥ 0.500` under committed V-bitrep ⇒ genuine teeth loss ⇒
   STOP-3 fires, escalate; never silently re-tune the floor.
3. Any §4-STAYS hash (c5dbc75d trio, L9/L8 fnvs, supply goldens, gitlink `8369a016f`) moves ⇒
   canary-pin failure ⇒ revert.
4. Any §1 needle here (or l7p4-refix §3/§4) count ≠1 at seat step ⇒ re-anchor at commit step;
   unresolvable ⇒ stop.
5. Driver naive CHECK grep ≠ 42 at intake ⇒ CA-A3-1 witness-stack break ⇒ STOP-with-datum to
   ledger, never type around it.
6. Mirror fails to reproduce bank `40A37C89BD9DC619` at seat ⇒ sheet-vs-seat derivation break
   (a3-fix §7-1), stop.
7. Owner footage / `/tmp/a3_pair` renders ambiguous ⇒ no conviction, sheet shelved (a3-fix §7-2).
8. Live v7+v7b batch lands ANY path in §3's a3-fix surface (∅ verified at `2897ed4`; recheck at
   seat step) ⇒ collision stop.
9. Any edit required outside {clut.h §1 lines, menu E1 needle list `:57`/`:215`/`:221`/`:222`/
   `:233`/`:234`/`:235`/`:436`/case-8/spawn, logo `:919` comment insert, doc retype rows} ⇒
   STOP-6 grammar, re-plan.
10. R-c already typed with landed wants ⇒ anchor swap rides ONE commit (a3-fix §7-5).
11. ±0 got α=255 vs want α<255 at `:234/:235` ⇒ sampler composites alpha ⇒ structural
    readback-model break (rb-integration §6-4), stop — NOT a retype.

## 5 — Flags (flagged, NOT edited — owners' lanes)

- ledger §5 a3-fix card MAY row types `0xF6EEDEFF→0xBBBBBFFF` — one F short of authority
  (a3-fix §2c + rb-integration §1 + mirror spot-check: `0xBBBBBBFF`). Ledger typo; this card
  follows sheet authority; ledger touch owed.
- a3-fix §4 STAYS carries waiver pin `d4382fcd` — superseded by C6 ruling (`93f0e5fa`-era);
  seat greps landed header sha (stop covered by C6 law, §2 MUST-NOT row).
- a3-fix §4 L7-P4 row old column cites `0.0804/0.1599`-class = L8-P4 values — already
  append-errated at a3-fix §9/9da9c24; no action.

Discipline: zero builds/launches; committed reads via `git show` only; disc paths never
printed; local_assets path-class only; submodule untouched @`8369a016f`; 13 dirty files never
read/touched; no -A/amend/push; no kanban; Scott Lowry identity; own-path add exactly 1 file.
*Claims==stat: docs/p3-a3fix-intake-1.md*
