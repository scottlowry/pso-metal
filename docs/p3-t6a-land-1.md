# P3-T6A-LAND-1 — T6a pump-link landing receipt (SEAT 7 row 7; 1 ev + fix-once = 2/cap 2; HEAD 2fb0156 verified same-turn at write AND commit step; submodule gitlink 8369a016f ls-tree same-turn, checkout untouched)

Leg A ONLY — plumbing: pump REACHABLE in gx_dl link scope, NOTHING flipped. Zero canary
ids, zero CHECKs added, `title:` never created, `bringup.mk` mirror-ONLY read, `vi_branch.mk`
never opened, `host/input/**` zero edits, `ladder9_trial_glue.cpp` untouched.
Brief `docs/p3-t6a-seat-brief-1.md` @`d2d7d36` executed verbatim; consolidate `1553b51`;
hunkretype `1cc22a8` correction rows applied (substrates live :104/:136 needle-not-line,
trio live :30-32/:417-418, P10 drift note: landed diff names gx_logo_driver.cpp via `aad13b8`
E2 comment-only + `203f05b` BK, gx_dl.mk EMPTY — duty satisfied, no v7–v10 batch edit).

## A1–A6 landed line figures (T4 row-8 post-T6a re-grep duty — reconcile B3)

| # | landed line | text |
|---|---|---|
| A1 | `gx_dl.mk:10-12` | INPUT/INPUT_OUT/INPUT_OBJS trio after `BRINGUP` :9 — VERBATIM from landed `bringup.mk:30-32` (P11 text-grep law) |
| A2 | `gx_dl.mk:55-56` | `$(INPUT_OBJS):` + `\t@$(MAKE) --no-print-directory -C $(INPUT) -f input.mk $@` before `$(OUT)/gen: \| $(OUT)` (now :58) — tabs preserved |
| A3 | `gx_dl.mk:90` | logo link: `$(LOGOBJS) $(BRINGOBJS) $(INPUT_OBJS) $(FRAMEWORKS)` |
| A4 | `gx_dl.mk:96` | av1 continuation: `$(BRINGOBJS) $(INPUT_OBJS) $(FRAMEWORKS)` |
| A5 | `gx_dl.mk:45` | `L6CXXFLAGS` gains `-I$(REPO)/host/input/include` |
| A6 | `gx_logo_driver.cpp:91` | `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); if (pso_input_pump_live) pso_input_pump_frame(); }` + NEW `#include "pso_input.h"` :22; kbd twin :97 NOTE-ONLY (one-pump law) |

**SEAT FINDING (disclosed, append-style) — deviation IN0-3 def at `gx_logo_driver.cpp:92-95`:**
first gx_logo link tripped `Undefined symbols: _camera_ctrl_instance` (referenced from
`input_pump_glue.o` pump glue). Adopted landed precedent `vi_branch_driver.c:47-49` verbatim
posture: `TCameraCtrl *camera_ctrl_instance;` host def = NULL (era pre-camera truth); glue
reader face derefs ONLY under NULL check — branch never taken; flag-0 branch never reached.
Fix-once retry consumed event 2/2.

## Flag-0 proof grep (MUST-print)

```
$ grep -n 'pso_input_pump_live = 0' host/input/input_state.cpp
41:int pso_input_pump_live = 0;        /* step-3 gate: DEFAULT OFF keeps rung-5/6 byte-green */
$ grep -n 'controller_stuff(void)' host/gx/dl/gx_logo_driver.cpp
91:void controller_stuff(void) { l6_note(LC_CTRL_STUFF); if (pso_input_pump_live) pso_input_pump_frame(); }
$ grep -rn 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' host/ --include='*.cpp' --include='*.h' --include='*.mk' | wc -l
0
```
Flag default 0 ⇒ `pso_input_pump_frame()` dead branch ⇒ wrapper emits byte-identical
`l6_note` vector; corroborated by full battery + preview legs below green post-rebuild.

## Battery (run.sh, 1 event; log /tmp/t6a-runsh.log) + preview

- `./host/bringup/run.sh` RC=0; **15 EXIT=0** legs (14 suites + hg3_input DUP-LEG echo);
  FAIL-token lines = 4, all canary/loud-law prose inside PASS lines (:271/:287/:658/:711) —
  0 suite failures. HG2 270/270 · ladder7 62/62 · ladder 13/13 · ladder3 26/26 · walk 26/26 ·
  hg3_input 17/17 · prs 16/16 · font GREEN — all Δ0 vs §5 rows.
- **hg3: 67/67 printed truth, label grep 68 — Δ0** (T6a adds ZERO CHECKs); `g9_log[512]` :28 unmoved.
- preview.sh logo / logo-genuine / menu / dl / frames-genuine: all rc=0 (green grammar;
  window legs MARKED SKIPPED preflight known-mode, BK-era posture unchanged).
- gxdl set rebuilt (fix-once): link lines print `build/input/input_state.o
  build/input/gen/input_pump_glue.o` — **census §3 row 2 flips to LINKED** (the leg's point);
  TARGETS unchanged.

## Post-landing greps (Δ0 rows; brief §5 / consolidate §3-§4)

- driver CHECK naive-line **47** / token `grep -o` **51** / call-site **41** — ALL Δ0 across
  T6a (BK-landed state unmoved; T6a adds zero CHECK tokens; lane F5 tick-4 `340b252`
  independently measured 47-line and stamped BK msg '51' as token miscount — matches).
- `L9S2_` **33** Δ0 (:495-507 region untouched) · `title:` **0** (never created) ·
  substrates `$(BIN)/gx_menu:` :110 / `$(BIN)/gx_dl:` :142 stay UNlinked ·
  `pso_input_pump_live` under host/gx = **1 gate-READ only** (:91), zero assignments —
  census stop-5 law held · waiver `pso_assert_waivers.h` sha256 `93f0e5fa…` **PRE==POST** ·
  gitlink `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` held (ls-tree same-turn) · trio doc rows 4/4 · L9 fnvs 4/4.
- Mid-window landings 2fb0156→340b252 = docs-only (5 commits; `git diff --stat 2fb0156..HEAD`
  on both substrates EMPTY) — §6.7 re-inventory at commit step: P9 needles re-verified.
- Stops: intake §5 stops 1–8 honored; waiver law (only-93f0e5fa); no era-pin move; no -w/-i/-E
  broadening — all needles verbatim, tabs as typed; T6b firewall: zero leg-B surface typed.
- Disc paths never printed; no -A, no amend, no push, no kanban; Scott Lowry identity.

*Claims==stat: host/gx/dl/gx_dl.mk host/gx/dl/gx_logo_driver.cpp docs/p3-t6a-land-1.md*
