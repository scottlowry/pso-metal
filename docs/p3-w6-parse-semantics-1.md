# P3-W6-PARSE-SEMANTICS-1 — parse battery adjudication (landed by integrator 2026-12-03)

Provenance: adjudicated by fleet lane H2 (hard tier, zero-build) at
fleet/cards-20261203/W6-parse-semantics.md; every load-bearing number
independently re-measured by the integrator same-day (units@1c467e8cf6
ls-tree = 1609, units@89176df688 = 1601, 1102+507 = 1609 echo, and the
SEAT-C certify battery re-run at 29c5588 reproduced TOTAL=1609 FAIL=507
PASS=*** Landed here so README :70 cites an in-repo authority; W-6
closes with it.

---

# W6 PARSE-BATTERY SEMANTICS — lane H2 adjudication (2026-12-03, zero-build, CAP 60/35)
HEADs observed: DECOMP HEAD=1c467e8cf6f17d6f41cefca6f7f2656e34831855 (=pin; tip 89176df688, 1 commit past, measured `rev-list --count`=1). METAL write-step HEAD=4459e6a75e00cb87fbdb3efd8a324087d3d768e3 (moved from 6a5eb9fb06395b1599b67f0ecab019789b7aa2bf mid-pass by H1 — recorded, not touched). No commit-step (deliverable dir is OUTSIDE the git repo; plain file per lane law).

## Q1: row-class -> gate outcome (read tools/parse_gate.py + the make parse rule; paste the deciding code lines)
Deciding lines (all pasted from `git show HEAD:` @METAL 4459e6a7/6a5eb9fb):
- units discovery (build/Makefile, `$(UNITS)` rule): `@cd $(DECOMP_ROOT) && find src middleware \( -name '*.cpp' -o -name '*.c' \) | sort > $@`
- per-unit verdict (PARSE_RECIPE): `*.cpp) clang++ $$extra $$CXXFLAGS_PARSE "$$abs" > "$(PARSE_DIR)/err/$$safe.err" 2>&1 || echo "$$f" >> "$(PARSE_DIR)/fail.txt" ;;`
- summary (PARSE_RECIPE): `total=$$(wc -l < $(UNITS) | tr -d ' '); fail=$$(wc -l < $(PARSE_DIR)/fail.txt | tr -d ' '); echo "== $(TAG): TOTAL=$$total FAIL=$$fail PASS=$$((total-fail))"` — PASS is DERIVED, no third state exists
- allowlist gate (PARSE_RECIPE): `extra=""; if [ -n "$$NJS_LEG" ]; then case "$$f" in *.cpp) grep -qxF "$$f" $(NJS_ALLOWLIST) && extra="-I$(REPO)/compat/njs" ;; esac; fi` — and `parse: export NJS_LEG :=` (empty, Makefile:152) vs `parse-lp64: export NJS_LEG := 1` (:163): **the ILP32 `parse` gate leg never reads njs_allowlist.txt**
- certification (tools/parse_gate.py): `BASELINE = int(os.environ.get("PSO_PARSE_BASELINE", "1605"))` … `if passed < BASELINE: print(f"parse_gate: FAIL — regression of {BASELINE - passed} unit(s) …") ; return 1`

| row class (present / dead-at-tip / relocated / middleware-kept) | expected | actual per code | class |
|---|---|---|---|
| present, clang rc=0 | PASS | not appended to fail.txt; PASS=total−fail | correct |
| present, clang rc≠0 | FAIL | `\|\| echo "$f" >> fail.txt` → FAIL++ | correct |
| dead-at-tip (retired/absent in checkout) | SKIP | NEITHER — `find` never emits it; vanishes from TOTAL, FAIL, PASS silently (no skip counter exists in PARSE_RECIPE) | by-design invisible (denominator shrink) |
| relocated (RA2-confirmed rewrite @db9171c) | counted once at new path | find emits new path only; old path invisible | correct |
| middleware-kept (11 ginja .c; musyx runtime) | normal parse, C-mode (musyx: `clang++ $$MUSYX_CXXFLAGS -x c++`) | yes; allowlist irrelevant on this leg (NJS_LEG empty) | correct |

## Q2: is FAIL=507 expected-correct, bug, or mixture? (addend-echo: 507 = ...)
**Mixture: measurement correct, calibration stale.** All 507 FAILs are genuine `clang++ -fsyntax-only` rc≠0 on files PRESENT at pin (find-based units; absent files cannot FAIL), and none are caused by the 811→685 shrink (that file is read only under NJS_LEG=1, i.e. the LP64 leg). The stale part: db9171c's "parse 0" is `make parse` exit (recipe ends in `tee`, always 0) — NOT gate certification; running tools/parse_gate.py as-is at PASS=*** prints `parse_gate: FAIL — regression of 503 unit(s)` and returns 1.
Addend echo (command-printed): `507 = 1609 - 1102 | 1609 = 1102 + 507 | gate-gap 1605 - 1102 = 503 | pin-units 1609 = 1675-era - 66-absorbed (p3-eb-land-1.md:14) | tip-units 1609 - 8-deleted(pin..tip) = 1601`

## Q3: correct denominator (1609? 1680? 1102+507=?) — paste the sum command
**1,609 at pin; 1,601 at tip; 1,680 dead.** Measured same-session: `git -C DECOMP ls-tree -r --name-only 1c467e8cf6 -- src middleware | grep -E '\.(c|cpp)$' | wc -l` → **1609** (= 1102+507, matches both legs' TOTAL); same at 89176df688 → **1601** (pin..tip = 1 commit, 8 `.c/.cpp` D-rows incl. `D middleware/cri/src/gcrna/GcrnaStream.cpp`, `D src/pso/network/TradeSession.cpp`). 1,680 is the Phase-0 probe count on the pre-v5-pin tree (Makefile comment "669/1680 @ arm64_32"; README §numbers header itself admits "parse meters still stamped at the pre-v5 pin — re-measure OWED"). Legacy PASS 171/1,609 (docs/p3-eb-land-1.md:18/:25, rc=1) shares TOTAL=1609 — denominator never moved between 171 and 1102 legs; the 931-PASS swing is waiver/prelude re-anchor, not units.

## Q4: README replacement row (ready-to-apply exact text, integrator lands after H1)
Target = README.md **:70** (brief said :66/:70 — measured STALE row: legacy-anchor row is :70; LP64 HELD rows :71/:72 untouched, W-3). Replace:
`| arm64_32 parse gate (legacy anchor) | **1,605 / 1,680** — `tools/parse_gate.py` floor 1605 |`
with:
`| arm64_32 parse gate (legacy anchor) | **1,102 / 1,609** — `make -C build parse` @1c467e8cf6 (units = tree find; 1,680 denominator dead since pre-v5 pin, 1,601 at tip 89176df688); FAIL=507 genuine clang fails; `tools/parse_gate.py` floor 1605 = **503 above current PASS — floor re-stamp owed at H1 certify (PSO_PARSE_BASELINE)** |`
(Only if H1 cert reproduces 1102/1609; else integrator substitutes H1's measured pair. H1's LP64-leg certify may separately re-stamp :71/:72 — out of H2 scope, HELD rows.)

## Q5: draft gate patch if needed (file beside this, never applied)
**No patch — code shows no bug.** FAIL/PASS/TOTAL semantics are faithful (every FAIL = real clang failure on a present file; no skip class by design; allowlist correctly LP64-only). The 1,605 floor is DOCUMENTED manual calibration (parse_gate.py docstring: "Baseline history: 669 … -> 1,605"), re-stamped per era, and re-stamp is an H1-cert/integrator decision, expressible today via `PSO_PARSE_BASELINE=1102 python3 tools/parse_gate.py` with zero code change. Writing a DRAFT patch would be authoring beyond evidence; skipped per brief conditional.

STALE/DEVIATION rows found: (a) brief cites README :66/:70 — actual rows :70-:72. (b) brief cites allowlist 811→685 rows; db9171c file line-counts measured 827→705 (`git show db9171c^:build/njs_allowlist.txt | wc -l` = 827, `git show db9171c:build/njs_allowlist.txt | wc -l` = 705) — consistent with 811/685 data rows + 16/20 header-comment lines, not re-litigated. (c) METAL HEAD moved mid-pass (6a5eb9fb→4459e6a7, H1 seat) — all MEAL reads cited from 6a5eb9fb-era `git show HEAD:` + db9171c pins, immune.
