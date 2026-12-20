#!/usr/bin/env python3
"""P1-L parse regression gate.

Runs `make -C <repo>/build parse`, extracts the PASS count from the summary,
and FAILS (exit 1) if PASS < BASELINE. This proves the tree never drops below
the arm64_32 achievement. Prints the delta either way.

Baseline history: 669 (Phase-0 compat shim) -> 1416 -> 1,578 (arm64_32
achieved at apply-2) -> 1,576 (apply-5 stage-1 allow-list cost) -> 1,601
(apply-6 adjudication: musyx-as-C++ routing recovers 25 on this leg;
stage-2 rows measure ILP32-clean, zero cost) -> 1,605 (apply-7: NJS_LEG
gate makes the allow-list LP64-only, recovering the -2 stage-1 term; WT
mechanism clears the ILP32 waiver-dup walls on 2 TUs). The floor
decomposes as 1,578 + 25 + 2: pure legacy shape + musyx flip + WT tail.
The collision pin + rebind + net/repin/facade/pshim + NJS shadow regime are
LP64-only: parse-lp64 measures the adopted shape (162 -> 261 -> 350 ->
1,163 -> 1,167 apply-8, ledger in docs/p2-stitch-apply5/6/7/8.md); not gated here.

P3-GATE-RESTAMP-1 (2026-12-20): floor 1,605 -> 1,363, MEASURED this turn —
`make -C build parse` printed `TOTAL=1609 FAIL=246 PASS=***
(target arm64_32-apple-watchos7.0)` on two consecutive runs. The 1,605 floor
belonged to the 1,680-unit pre-v5 era and became unreachable the moment the pin
moved to 1c467e8cf6 (units 1,609; the seat-C re-anchor documented 1,102 and
called the re-stamp owed — docs/p3-w6-parse-semantics-1.md Q2/Q5). A floor no
tree can meet prints FAIL forever, which makes a real regression
indistinguishable from the standing red; re-stamped to today's measured face,
history kept above. Teeth re-proven after the change:
`PSO_PARSE_BASELINE=1364 python3 tools/parse_gate.py` -> rc=1.
The LP64 leg is NOT gated and NOT re-stamped; measured today 280/1,609, i.e.
the 1,167/1,680 headline is dead at this pin and README carries the measured
pair instead.

    python3 tools/parse_gate.py            # gate at 1363
    PSO_PARSE_BASELINE=700 python3 tools/parse_gate.py
    make -C build parse  # (what the gate drives)

Exit codes: 0 = at/above baseline, 1 = regression (or gate could not run).
"""
from __future__ import annotations

import os
import re
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
BASELINE = int(os.environ.get("PSO_PARSE_BASELINE", "1363"))
SUMMARY_RE = re.compile(r"TOTAL=(\d+)\s+FAIL=(\d+)\s+PASS=(\d+)")


def main() -> int:
    proc = subprocess.run(
        ["make", "-C", str(REPO / "build"), "parse"],
        capture_output=True, text=True)
    out = proc.stdout + proc.stderr
    sys.stdout.write(out)
    if proc.returncode != 0:
        print(f"parse_gate: ERROR: `make parse` exited {proc.returncode}; "
              "cannot certify baseline.", file=sys.stderr)
        return 1
    m = None
    for m in SUMMARY_RE.finditer(out):
        pass  # keep the last match (summary line is printed last)
    if not m:
        print("parse_gate: ERROR: no `TOTAL=.. FAIL=.. PASS=..` summary line "
              "found in make output.", file=sys.stderr)
        return 1
    total, fail, passed = (int(x) for x in m.groups())
    delta = passed - BASELINE
    print(f"parse_gate: baseline={BASELINE} (Phase-0 achievement, "
          f"arm64_32 parse target)  actual={passed}/{total}  delta={delta:+d}")
    if passed < BASELINE:
        print(f"parse_gate: FAIL — regression of {BASELINE - passed} unit(s) "
              "below the Phase-0 parse baseline.", file=sys.stderr)
        return 1
    print(f"parse_gate: OK — at or above baseline"
          + (f" (${delta:+d} improvement)" if delta > 0 else " (no drift)." if delta == 0 else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
