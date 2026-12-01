# P3-SEAT5-RECEIPT-1 — seat-5 landing receipt (machine-verifiable consolidation record)

Title band: ~16:00–16:30 local; zero-further-stops.

## 1. Commit row
- `f82e564` "REPIN-V11-SEAT: land merged v7–v11 batch (S/G/W + R0/H + VH/VP + T1/M1) @pin 8369a016f"
- `git show --stat f82e564` (re-verified same-turn): **34 files changed, 407 insertions(+), 194 deletions(-)** — claims==stat 34 holds.

## 2. Probe v4 (as reported by seat)
- GREEN — CLOSURE 78 rows missing=0; LEG0b GREEN (single provider, guards 2/2, era byte-parity); all lane legs rc=0 incl. leg 4c (ladder6_logo_glue.o/gx_glue.o compile — the seat-4 RED class); zero nm leaks; all contract exports present.
- Executed instrument: `docs/p3-repin-426-9-probe.sh` — byte-verified vs `a54e79c` §4 text VERBATIM + 426-9 leg-4c extension at seat time (per f82e564 message).

## 3. Integrator re-verify block
- host/bringup/run.sh **rc=0** at 4067bca-era HEAD; log `/tmp/cla/rc5-verify-f82e564.log` (740 lines): `BRINGUP GREEN` @:739, `RUNSH_RC=0` @:740.
- `EXIT=0` grep-count **15** = 14 suite legs + 1 pre-existing `run_input.sh` duplicate echo (hg3_input prints twice @:704/:705) — v6-receipt shape, disclosed by seat.
- Menu **13/13** pre-R-c; driver **CHECK 42** (seat-reported, f82e564 body; wake-pack P7 gate agrees).
- Trio byte-exact (seat-reported): composite `c5dbc75d`/18011 B + capture `d5ede9bb`/29799 B + canvas `0da56e92`/12082 B.

## 4. State-change rows
- 13-dirty v6 baseline **COMMITTED** (landed untouched in f82e564) → checklists' 13-M expectations **stale → 0-M**: `docs/STATUS.md`:194, `docs/p3-a3fix-seat-brief-1.md`:171 never-stage row, `docs/p3-seat5-arm-1.md` §2 expect-13. Consult **Scott** before re-typing any absolutes at a3-fix dispatch.
- Waiver: `build/waivers/pso_assert_waivers.h` header sha256 now **93f0e5fa**… (was d4382fcd); re-verified same-turn against tree.
- Pump manifest regen landed (`host/gx/vi_slice_manifest.txt` in f82e564 stat; reproduces v8 §6 step-9 diff per 6ede866).
- 426-4/5/6/7/8/9 all **STAND as typed**; no post-land errata needed unless stated.

## 5. Next-wake chain
1. a3-fix dispatch imminent — arm card `docs/p3-a3fix-arm-1.md` per `9f67daf` + `4917411` (post-v11 re-arm).
2. R-c — rc-arm card when landed (`docs/p3-rc-arm-1.md` absent at write time; sibling-owned, stayed out).
3. T2 — `49c7d30` seat brief + `c4024e3` consolidate.

---
All cited shas merge-base --is-ancestor YES same-turn (f82e564 a54e79c 9f67daf 4917411 49c7d30 c4024e3 6ede866); submodule gitlink 8369a016f ls-tree same-turn, checkout untouched; ZERO-BUILD — re-verify log cited read-only, nothing re-run; live sibling seat-brief docs + docs/p3-rc-arm-1.md stayed out; no -A, no amend, no push, no kanban; Scott Lowry identity; disc paths never printed; local_assets path-class only. Claims==stat: docs/p3-seat5-receipt-1.md (1 file)
