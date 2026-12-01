# P3-T6A-INTAKE-1 — T6a seat intake card (meter-ledger §5 format; re-dispatch of dead t6a lane)

Card t6a-intake (ZERO-BUILD). HEAD `2897ed4` verified same-turn at write (`git rev-parse`);
submodule `external/pso-decomp` detached `8369a016f5f2ca900945c77e2c43a31989e13975` per
`git submodule status` same-turn, checkout + gitlink untouched. Blueprint:
`docs/p3-t6-presheet-1.md` §2a (LEG A) + §7.4 (T6a UNAFFECTED by errata — link/plumbing only),
read in full THIS turn. Format authority: `docs/p3-meter-ledger-1.md` §5 (truth = printf /
call-site grep, label = naive `grep -c "CHECK("`, +1 = one decl line). Queue position:
HALT-20261130 order — after a3-fix, R-c, T2, T3, brand-knob; before T4-synth-subset, T5.
All counts below are `git show HEAD:<path> | grep` THIS turn — working tree NEVER read
(13 dirty v6-baseline files untouched; seat lane owns them). `git log 3630d87..HEAD` on
`gx_dl.mk` + `gx_logo_driver.cpp` = EMPTY — presheet cites re-verified, no drift; line
numbers below re-anchored, stale-sheet copies not trusted.

## 1. PASTE-READY INTAKE CARD (§5 grammar)

- **T6a**: @intake hg3 truth = naive `grep -c "CHECK(" host/bringup/hg3_trial_test.cpp` − 1;
  queue-expected **67 (label 68)** (63 now + 0 a3-fix + 0 R-c + 0 T2 + 4 T3 per ledger
  ERRATA-3 "+4 not +3"; 285/286 flip seats land AFTER T5 per morning-pack §7.2 rows 10.5/10.6
  — NOT inside T6a's baseline) → land **67 (label 68)**: **Δ0 — T6a adds ZERO CHECKs**
  (presheet §3 "T6a: hg3_trial 0-delta"). menu **14/14** post-R-c (not 13 — ledger C3), Δ0.
  driver **42** (verified naive grep 42 @HEAD 2897ed4), Δ0. logo fixture 13/13 + genuine
  13/13 + AV-1 10/10 + frames 24/24 + exit 37/37 + settled 25/25 + link 8/8 + ladder7 62 +
  walk 26 + input 17 + prs 16 + HG2 270 — ALL UNMOVED (link set grows, targets don't; flag-0
  wrapper emits byte-identical `l6_note` vector). MUST NOT move: `host/input/**`, waiver
  header sha (PRE==POST, D8 verify-only), c5dbc75d trio, L9S2_* rows, gitlink `8369a016f`.
  MAY move: `gx_dl.mk` link rows (A1–A5), `gx_logo_driver.cpp` :90 stub→wrapper + one
  `#include` (A6).

## 2. MUST NOT MOVE — pin list (any move = collision STOP)

| pin / promise | value @HEAD verified |
|---|---|
| era gitlink `external/pso-decomp` | `8369a016f` (submodule status same-turn; paper lanes never move it) |
| composite | `c5dbc75d…`/18011B |
| capture | `d5ede9bb…`/29799B |
| canvas | `0da56e92…`/12082B |
| L9S2_* pin rows | `gx_logo_driver.cpp:495-507` region — 33 `L9S2_` refs present @HEAD, untouched by A1–A6 (t4b zero-pin promise inherited) |
| L9 fnvs / supply goldens | L9-C2 `0x40CAE59E…`, L9-G1 `0xFC6DDD85…`, L9-H1 `0x0D55D692…`, L9-F1 pair, L8-P3 pair, sinbd/hyouji_a/font goldens (ledger §4 UNMOVED list) |
| waiver header sha | `build/waivers/waiver-header.sha256` PRE==POST — file is DIRTY (v6 lane); seat greps LANDED sha at intake, never the sheet constant (ledger C6) |
| `host/input/**` | ZERO edits (API, slices, `pso_input.h`, `input.mk`, `input_state.cpp` — all as landed) |
| run.sh | 14×EXIT=0 |
| pump flip sites | `pso_input_pump_live` ZERO under `host/gx/**` at intake AND at landing (grep THIS turn: only decl `pso_input.h:52`, seam gate `ladder7_seam.cpp:136`, def `input_state.cpp:41` = 0) — any flip site in gx lane = census stop-5 violation, revert leg A |

## 3. MAY MOVE

- `host/gx/dl/gx_dl.mk`: A1 trio-append, A2 sub-make-rule insert, A3/A4 link-line grows,
  A5 include-flag — census §3 row 2 flips to LINKED (not a suite meter).
- `host/gx/dl/gx_logo_driver.cpp` :90: counted stub → pump-gated wrapper (A6) + `#include
  "pso_input.h"` in driver include block (:16-21; grep THIS turn: driver has ZERO `pso_input`
  refs — the include is NEW). l6 vector byte-identical flag-0; receipt states flag-0 proof grep.
- NOT touched: `ladder9_trial_glue.cpp` regen/fnv (T6b moves those, not T6a), `bringup.mk`
  (T6a reads it mirror-only), `vi_branch.mk` (v7b S5 owns its :48 row — T6a never opens).

## 4. OLD-SIDE NEEDLES — re-verified count==1 THIS turn @`2897ed4` (from `3630d87` cites, drift-checked)

| # | file | needle (`grep -cF` target) | line @2897ed4 | count |
|---|---|---|---|---|
| A1 | gx_dl.mk | `BRINGUP   := $(REPO)/host/bringup` | :9 | 1 |
| A2 | gx_dl.mk | `$(OUT)/gen: \| $(OUT)` | :52 | 1 |
| A3 | gx_dl.mk | `\tclang -target $(LINK_TARGET) -o $@ $(LOGOBJS) $(BRINGOBJS) $(FRAMEWORKS)` | :84 | 1 |
| A4 | gx_dl.mk | `\tclang -target $(LINK_TARGET) -o $@ $(OUT)/gx_logo_driver_av1.o` | :89 (continuation :90 carries `$(BRINGOBJS) $(FRAMEWORKS)`) | 1 |
| A5 | gx_dl.mk | `L6CXXFLAGS := -std=c++17 -g $(COMMON) -I$(BRINGUP) -I$(BRINGUP)/include -I$(GXDIR) -I$(DLDIR) \` | :42 | 1 |
| A6 | gx_logo_driver.cpp | `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }` | :90 (kbd twin :91 stays NOTE-ONLY — one-pump law) | 1 |

Line numbers UNCHANGED vs presheet (log-empty proof above). Supporting anchors fetched
verbatim THIS turn: mirror trio `bringup.mk` :29-31 (`INPUT       := $(REPO)/host/input` /
`INPUT_OUT   := $(BUILD_DIR)/input` / `INPUT_OBJS  := $(INPUT_OUT)/input_state.o
$(INPUT_OUT)/gen/input_pump_glue.o`), sub-make rule :414-415 (`$(INPUT_OBJS):` +
`@$(MAKE) --no-print-directory -C $(INPUT) -f input.mk $@` — tabs preserved), link-line
grammar `ladder7_seam.cpp:135-136`, face `pso_input.h` :52/:80/:83/:84, `gx_dl.mk` vars
REPO :5 / FRAMEWORKS :27 / BRINGOBJS :76 defined (A3/A4 targets exist), `gx_dl.mk` INPUT
refs == 0 today, `title:` target absent (count 0 — T6a scope logo/av1 only; T4 adds its own
rule, open-Q5 discharged at landing-first law). `[post-v7]` RE-ANCHOR FLAG stands:
`bringup.mk` is DIRTY + edited by v7 — grep the trio VERBATIM on the LANDED text at seat
intake, never trust :29-31/:414 line numbers.

## 5. NUMBERED STOPS (any → STOP that hunk, receipt, never paper over)

1. Intake naive hg3 grep ≠ landed-truth expectation of §1 (or queue predecessor T3 absent —
   check `git log` for T3 landing before seating): STOP, re-anchor, report; intake grep governs.
2. Any of A1–A6 needles count ≠ 1 on LANDED text at seat HEAD → STOP-hunk, re-anchor vs
   landed file (presheet §2a law).
3. v7+v7b landed commit file list names `gx_dl.mk` or `gx_logo_driver.cpp` → STOP-hunk A1–A6,
   re-anchor at post-v7 HEAD (this turn: NOT named in typed set — see §6; verify vs actual
   diff at seat intake, sheets lie, diffs don't).
4. `pso_input_pump_live` flip site appears under `host/gx/**` at intake or landing → stop-5
   violation (census), revert leg A.
5. Waiver-header sha PRE≠POST after A1–A6 (it must never move — leg A touches no waiver file)
   → STOP, revert.
6. Any logo/av1/menu/dl suite byte-green vector drifts post-landing (flag-0 wrapper proof) →
   STOP, receipt, revert A6.
7. `bringup.mk` landed trio text differs from §4 verbatim (v7 retyped it) → adopt landed
   text (mirror source governs), disclose.
8. 285/286 flip seats landed OUT-OF-ORDER before T6a → hg3 intake expectation shifts by +6/+8
   (ledger ERRATA-1/-2); Δ0 claim unaffected, absolutes re-grep (intake-greps-govern).

## 6. COLLISION ZONE — live v7+v7b seat batch (HOLD check)

v7+v7b typed surface (v7 `af7e609` §4 + v7b `docs/p3-repin-426-5.md` W1–W7/S2/S5, read THIS
turn): `host/bringup` ladder5/6/7/9 preludes + `hg3_trial_seam.cpp` + `ladder7_seam.cpp` +
`ladder7_test.cpp` + `host/input/input.mk:25-26` + `vi_branch.mk:48` + `gen_ladder6_slices.py`
+ new `host/bringup/include/dolphin/mtx{.h,/GeoTypes.h}` shims + `bringup.mk`/`link.mk` rows.
`gx_dl.mk` appears in BOTH sheets ONLY in `make -n` plan-check rows (rc=0 verification, not an
edit hunk); `gx_logo_driver.cpp` appears NOWHERE in either sheet's typed set. T6a file surface
= {`host/gx/dl/gx_dl.mk`, `host/gx/dl/gx_logo_driver.cpp`} → **DISJOINT — no HOLD.**
Residual contact (legal, non-colliding): T6a A2 CONSUMES `input.mk` via sub-make grammar
(read-only); A6 consumes `pso_input.h` include (read-only). v7+v7b must land + commit BEFORE
T6a seats (serialization law, morning-pack §1 "one seat = strict serialization").

## 7. VERDICT

**GO** (paper-verified at `2897ed4`; seat runs intake greps per §5-1/§6 stop-3 diff check).
1 event typ / 2 cap (presheet §5). Law-free leg (landplan stop-3: pump/F-chain legs UNAFFECTED).
Zero builds THIS turn; no repo write except this doc; disc paths never printed; local_assets
path-class only; no -A, no amend, no push; no kanban; Scott Lowry identity; 13 dirty baseline
files untouched; submodule checkout + gitlink untouched @`8369a016f`.
*Claims==stat: docs/p3-t6a-intake-1.md*

§ERRATA-R2 (integrator fold 2026-12-01, from docs/p3-backhalf-reconcile-1.md): §1's "285/286 flip after T5 per §7.2 rows 10.5/10.6" cites non-governing §7 text. Governing truth = morning-pack §8 row order (+ 8-ERRATA) and docs/p3-t6b-intake-1.md (7329b6c, HOLD). Conclusion unchanged.
*Claims==stat: docs/p3-t6a-intake-1.md (append-only)*
