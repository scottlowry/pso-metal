# P3-BK-CHECKWRAP-1 — BK H5 CHECK-wrap adjudication pre-type (BK §4.3 vs §5; filemap §6 flag; ZERO-BUILD)

Scope: the flag the filemap lane raised (`docs/p3-filemap-1.md` §6, `282a817`): BK brief §4.3
asserts "No new CHECKs anywhere: driver total stays 42" while its §5 receipt wraps 7 SKIPPED
legs in `else CHECK(1, …)` — a naive `grep -c 'CHECK('` at the BK landing would move
42→49 (call-site 41→48), colliding with the UNMOVED-42 gate that every wake greps
(rc-arm `10ee3ac`/`521b458` §1, t2-arm `25ed29d` §1, bk-arm `521b458` §1/§4, t3-arm `2e7eae8`
§1/§4, canary-ladder `611403f` §2/§3, meter-ledger ERRATA-6 `00d449e` baseline row, wake-pack
§9.2 rows 3/6). This doc pre-types BOTH lawful resolutions in full so the BK seat (or the
meter-ledger owner) picks with zero discovery. It does not type the code, does not move any
meter, does not re-derive the shift actuals (cited, not re-measured).

Basis HEAD `fa53bec` (re-resolved same-turn at write and at commit). Submodule gitlink
`8369a016f` held — `git ls-tree HEAD external/pso-decomp` = `160000 commit
8369a016f5f2ca900945c77e2c43a31989e13975` same-turn, checkout untouched. Committed reads via
`git show HEAD:` only; working tree never read as source; no `-A`/amend/push/kanban/builds;
disc paths never printed; local_assets path-class only; Scott Lowry identity.

---

## 1. The flag, restated exactly

The BK brief (`docs/p3-bk-seat-brief-1.md` @`6e2c02d`) is internally disagreeing:

- **§4.3 (line 80):** "No new CHECKs anywhere: driver total stays 42, all sega-mode printed
  numerics byte-identical (sheet §6 zero-pin-move promise)."
- **§5 (line 93):** "frames+exit | 37/37 | 37/37; **non-sega modes: 37/37 + 7 SKIPPED lines**
  | Δ0 denominator (SKIPPED legs reuse `CHECK(1,…)`)" and **§4 (line 66-69)**: "H5 loud-SKIP
  wrapper `else CHECK(1, \"L9-<leg> SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d;
  owner-eyeball capture, no era-truth census for this family)\", brand, logo_brand_base);`
  wrapping S1 :1323-1381, S2 :1418-1489 (2 CHECKs), S3 :1492-1537, U1 :1539-1580, U2
  :1582-1605, U3 :1607-1628 — SKIPPED-leg grammar = every skipped leg prints its own
  `CHECK(1,…)` line".

The sheet (`docs/p3-brand-knob-1.md` @`f3fc36a` §2 H5) types the same grammar verbatim:

```c
else CHECK(1, "L9-<leg> SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)", brand, logo_brand_base);
```

wrapping **6 blocks / 7 CHECKs** (L9-S1 1 CHECK; L9-S2 2 CHECKs incl. STRIP/SMEAR forks; L9-S3 1;
L9-U1 1; L9-U2 1; L9-U3 1 — verified live at HEAD `fa53bec`: the 7 blocks' naive `CHECK(` token
count is 7, the call-site-anchored count is 7). Post-E2 (+7 comment-only insert at :919) the
span is S1 :1330-1388, S2 :1425-1496, S3 :1499-1544, U1 :1546-1587, U2 :1589-1612,
U3 :1614-1635 (per `docs/p3-bkt6a-hunkretype-1.md` §1 rows 18-23, cited, not re-derived).

The filemap flag (§6, `282a817`) is correct: the 7 wraps sit in `else` branches that print
`CHECK(1, …)` lines, so the typed source carries **7 new naive `CHECK(` tokens** and **7 new
call-site-anchored `^\s*CHECK(` lines**, moving 42→49 and 41→48. A naive grep at the BK landing
would fail every UNMOVED-42 gate — not because the meter moved, but because the naive label
now counts the SKIPPED lines. That is a static-grep/meter-denominator conflation, not a real
meter move (sega mode prints 37/37, non-sega prints 37/37 + 7 SKIPPED lines — the denominator
is preserved because the 7 SKIPPED legs each increment `total` exactly as the real CHECKs did).

The naive grep is what the fleet greps (ledger §0 truth law: label = naive `grep -c "CHECK("`;
call-site = `grep "CHECK(" | grep -v '^\s*#'`), so the disagreement is load-bearing: it decides
whether the UNMOVED-42 gate at every wake fires at BK's landing.

---

## 2. The two lawful resolutions

### RESOLUTION A — typed set absorbs inside existing blocks (RECOMMENDED)

Re-type §5 / sheet §2 H5 so the 7 wraps print as **non-`CHECK(` lines** (a `printf` +
`total++` pair, or equivalently a single skip-counter helper) instead of `else CHECK(1, …)`.
This keeps:

- the naive grep at **42** and the call-site count at **41** (no new `CHECK(` token — verified
  machine-counted below);
- the 37/37 meter denominator identical across brands (the 7 SKIPPED lines still print loud and
  still increment `total`, exactly as the L7-P4 fixture-regime SKIPPED grammar does — `CHECK(1, …)`
  is a `total++` + a loud print, and so is `total++; printf(…)`);
- sega-mode byte-identical output (the `if (brand_sega)` branch is untouched; every needle is a
  substitution);
- every wake gate (rc-arm §1, t2-arm §1, bk-arm §1/§4, t3-arm §1/§4, canary-ladder §2/§3,
  meter-ledger ERRATA-6 baseline, wake-pack §9.2 rows 3/6) green at BK's landing with zero retype.

The only thing it gives up: the SKIPPED line is no longer the exact L7-P4 `CHECK(1, …)` grammar.
The loud-SKIP contract (prints its own line, never silent-pass, denominator identical) is
preserved byte-for-byte in observable behavior. The brief §4.3 claim "No new CHECKs anywhere"
becomes TRUE, not just nominally.

### RESOLUTION B — honest meter move

Accept the 7 SKIPPED legs as real `CHECK(1, …)` call-sites and move the naive grep 42→49 and
the call-site count 41→48. The 37/37 meter itself does **not** move (sega and non-sega both
print 37/37 — the 7 SKIPPED lines replace the 7 real CHECKs 1:1). Every row that hardcodes
42/41 across the fleet must be retyped. This is honest but expensive: it re-arms 12+ docs
(enumeration in §5) and re-opens the UNMOVED-42 gate that the fleet's stop-7 / stop-5 / stop-1
discipline depends on. It also changes what "UNMOVED" protects — the naive grep would no longer
mean "no new CHECKs", it would mean "7 skipped-leg prints + 35 real CHECKs".

---

## 3. Machine-count of the typed text

Verified at HEAD `fa53bec` (committed reads, python stdlib, no build). HEAD baseline:

```
HEAD naive CHECK( tokens: 42        (grep -c 'CHECK(')
HEAD call-site-anchored ^\s*CHECK(: 41
```

The 6 blocks (post-E2 spans) contain exactly 7 naive `CHECK(` tokens and 7 call-site lines:

| block | post-E2 span | CHECKs | naive tokens | call-site lines |
|---|---|---|---|---|
| L9-S1 | :1330-1388 | 1 (`CHECK(s1rc == 0 …)`) | 1 | 1 |
| L9-S2 | :1425-1496 | 2 (`CHECK(s2_dim …)` + `CHECK(wmax …)`) | 2 | 2 |
| L9-S3 | :1499-1544 | 1 (`CHECK(prc3 == 0 …)`) | 1 | 1 |
| L9-U1 | :1546-1587 | 1 (`CHECK(wf_ref …)`) | 1 | 1 |
| L9-U2 | :1589-1612 | 1 (`CHECK(wf_can …)`) | 1 | 1 |
| L9-U3 | :1614-1635 | 1 (`CHECK(wf_old …)`) | 1 | 1 |
| **total** | | **7** | **7** | **7** |

Simulation of the typed text (python, HEAD source with each block replaced by its wrapped
form):

| design | naive `CHECK(` | call-site `^\s*CHECK(` | meter (non-sega) |
|---|---|---|---|
| RESOLUTION A (printf + total++) | **42** | **41** | 13 L7 + 11 L8 + 6 L9-kept + 7 SKIPPED = **37/37** |
| Sheet-as-typed (`CHECK(1,…)` per leg) | **49** | **48** | 13 L7 + 11 L8 + 6 L9-kept + 7 SKIPPED = **37/37** |

The meter denominator is identical in both designs (37/37 in sega mode and in non-sega mode) —
the only difference is the static naive/call-site grep. That is the entire substance of the
flag.

**RESOLUTION A verbatim alternative block** (replaces the sheet's §2 H5 `else CHECK(1, …)`
grammar; each skipped leg prints its own line and increments `total` so the denominator is
identical; sega mode untouched):

```c
/* RESOLUTION A — non-CHECK SKIPPED-leg grammar (BK §4.3-conformant).
 * Loud print + total++ = exactly the L7-P4 CHECK(1, …) semantics, minus the
 * CHECK( token. The 7 SKIPPED legs print their own line, never silent-pass,
 * denominator identical across brands. Sega mode is byte-identical. */
} else {
    total++;
    printf("  L9-S1 SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)\n",
           brand, logo_brand_base);
}
```

For S2 (2 legs), the else-branch prints two lines (one per leg):

```c
} else {
    total++;
    printf("  L9-S2-G1 SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)\n",
           brand, logo_brand_base);
    total++;
    printf("  L9-S2-G2 SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)\n",
           brand, logo_brand_base);
}
```

Machine-count over this typed text (same harness as above, HEAD source with each of the 7
blocks replaced by the RESOLUTION A wrapped form): **naive = 42, call-site = 41**. The 7
SKIPPED printf lines add 0 `CHECK(` tokens. The `total++` lines are already the same counter
the CHECK macro uses — `static int failures, total;` (driver :392) is in scope.

Note on the state-guard triplet (sheet §2 H5): "Inside non-sega else-branches of U1–U3, ONE
state guard before H1: `gx_dl_set_texture(256, 256, seq_texb); render_tick(); gxh_dl_flush();`" —
this is a non-CHECK line inside the same else-branch and does not affect the grep count.

---

## 4. RESOLUTION B — honest meter move: the enumeration

If the BK seat (or the meter-ledger owner) picks RESOLUTION B, every row below hardcodes
42/41 and must be retyped. The proposed 1-for-1 wording is `42→49` (naive) / `41→48` (call-site);
the UNMOVED promise becomes "7 SKIPPED legs reuse CHECK(1,…) — naive 49 / call-site 48
(37/37 meter denominator unchanged)".

### 4.1 Named rows (the files the task named)

| file | line | row (verbatim, trimmed) | proposed 1-for-1 |
|---|---|---|---|
| docs/p3-bk-arm-1.md | :17 | `grep -c 'CHECK('  # expect 42 UNMOVED (stop-7…)` | expect **49** naive (7 SKIPPED legs; denominator 37/37 unchanged) |
| docs/p3-bk-arm-1.md | :23 | Gate rows: "driver CHECK **42 UNMOVED**" | driver CHECK **49** (naive; 7 SKIPPED legs) |
| docs/p3-bk-arm-1.md | :28 | §2 prior state: "driver CHECK 42 (call-site-anchored 41)" | 49 (call-site 48) |
| docs/p3-bk-arm-1.md | :42 | §4 row 3: "Driver CHECK ≠42 (stop-7…)" | Driver CHECK ≠49 |
| docs/p3-t2-arm-1.md | :13 | `grep -c 'CHECK('  # expect 42 naive — driver UNMOVED by R-c` | expect **49** naive |
| docs/p3-t2-arm-1.md | :14 | `grep -cE '^\s*CHECK\('  # expect 41 call-site-anchored` | expect **48** call-site |
| docs/p3-t2-arm-1.md | :39 | drift disclosure: "42/41" | 49/48 |
| docs/p3-rc-arm-1.md | :12 | `grep -c 'CHECK('  # expect 42 naive (CA-A3-1)` | expect **49** naive |
| docs/p3-rc-arm-1.md | :13 | `grep -cE '^\s*CHECK\('  # expect 41 call-site-anchored` | expect **48** call-site |
| docs/p3-rc-arm-1.md | :23 | REPIN-V11-SEAT: "driver 42/41 re-grepped same-turn" | 49/48 |
| docs/p3-rc-arm-1.md | :40 | drift disclosure: "42/…" | 49 |
| docs/p3-t3-arm-1.md | :22 | T3 intake state: "driver 42" | 49 |
| docs/p3-t3-arm-1.md | :28 | T3-unlanded intake: "driver CHECK == **42** (UNMOVED, Δ0)" | **49** |
| docs/p3-t3-arm-1.md | :48 | §5 pin moves: "driver ≠ 42" | ≠ **49** |
| docs/p3-t4-arm-1.md | :22 | T2/T3 unlanded: "driver 42" | 49 |
| docs/p3-t5-arm-1.md | — | **no row hardcodes 42/41** | — |
| docs/p3-canary-ladder-1.md | :52 | live verification: driver naive **42** | **49** |
| docs/p3-canary-ladder-1.md | :53 | live verification: call-site **41** | **48** |
| docs/p3-canary-ladder-1.md | :64 | write-step baseline: driver **42**/**41** | **49**/**48** |
| docs/p3-canary-ladder-1.md | :89 | truth table (naive): 42 (write-step + live + 4 DERIVED columns) | **49** (all 6 columns) |
| docs/p3-canary-ladder-1.md | :90 | truth table (call-site): 41 (write-step + live + 4 DERIVED columns) | **48** (all 6 columns) |
| docs/p3-canary-ladder-1.md | :115 | post-R-c note: "driver UNMOVED (42/41 …)" | (49/48 …) |
| docs/p3-canary-ladder-1.md | :127 | post-BK note: "driver CHECK 42 UNMOVED (stop-7)" | **49** UNMOVED (denominator unchanged) |
| docs/p3-meter-ledger-1.md | :262 | ERRATA-6 row: "naive 42 / call-site 41 | 42 (naive law §0)" | naive **49** / call-site **48** |
| docs/p3-wake-pack-1.md | :422 | §9.2 row 3 (R-c) gate: "driver CHECK 42 MUST-NOT" | driver CHECK **49** MUST-NOT |
| docs/p3-wake-pack-1.md | :425 | §9.2 row 6 (brand-knob) gate: "driver CHECK 42 UNMOVED" | driver CHECK **49** UNMOVED |

**Named rows: 26** (bk-arm 4 · t2-arm 3 · rc-arm 4 · t3-arm 3 · t4-arm 1 · t5-arm 0 ·
canary-ladder 7 · meter-ledger ERRATA-6 1 · wake-pack §9.2 2).

### 4.2 Adjacent rows in the same files (not in the named list; same retype class)

The same files also carry more 42/41 rows — all in the same file:line class. The fleet's cost of B
is materially larger than the 26 named rows:

- **docs/p3-wake-pack-1.md** (§9.5/§9.6 P-rows + chain-state + ERRATA-6 note, 8 more rows):
  :95 (P9/P2 a3-fix row, "expect 42"), :159 (P9, "42 (naive label, CA-A3-1…)"), :231 (P7, "42"),
  :243 (BK key gate, "driver CHECK 42 UNMOVED"), :259 (P9, "**42** (naive label…)"), :293 (P7,
  "42 (naive label; verified @2897ed4)"), :339 (P13, "driver naive 42"), :373 (Q8, "42 (LIVE ✓)"),
  :438 (chain-state block, "driver CHECK 42 (UNMOVED)"), :461 (ERRATA-6 note, "driver naive
  42/call-site 41"), :386/:409 (arm-condition + REPIN-V11-SEAT notes).
- **docs/p3-meter-ledger-1.md** (beyond ERRATA-6): §0 law :18 ("driver CHECK total 42"), §1 rows
  :29/:30/:35/:47 (landplan/repin-426-4/brand-knob/anchor-audit-4), §2 trajectory **rows 0-15**
  (16 rows, each hardcodes 42 in the driver column), §5 cards :125/:127/:130/:132/:136 (v7/R-c/
  brand-knob/T4/T6b), ERRATA-4 §A :169, ERRATA-4 §C :187, ERRATA-4 §D :192, ERRATA-5 §A :215 —
  **≈ 28 more rows in the same file** (16 trajectory + 8 §5/§1 + 4 ERRATA + 1 §0).
- **docs/p3-bk-seat-brief-1.md** (the doc being adjudicated): :32 (§2 read list, "driver 42 =
  CA-A3-1 naive label"), :47 (P9 row, "**42**"), :80 (§4.3, "driver total stays 42"), :95 (§5
  driver CHECK row, "42 | 42"), :110 (§6.2, "stop-7 driver CHECK ≠42"), :141 (commit spec,
  "driver 42 UNMOVED") — **6 rows**.
- **docs/p3-bk-consolidate-1.md**: :29 (branch F, "driver CHECK ≠42"), :50 (§3a, "expect 42"),
  :102 (§7 ERRATA-6, "driver **42**") — **3 rows** (+ :6-7 baseline block).
- **docs/p3-brand-knob-1.md** (sheet): :3 (preamble, "driver total CHECK count stays 42"), :50 (H7,
  "driver total stays 42"), :91 (§6, "42 stays 42"), :112 (footer, "CHECK total 42 holds") — **4 rows**.
- **docs/p3-brandknob-intake-1.md**: :19 (needle table, "driver grep -c CHECK( **42** ✓"), :29 (§3
  intake card, "driver **42 stays 42**"), :35 (stop-7, "driver CHECK ≠ 42") — **3 rows** (+ :21
  stop-8 duty, "driver total must read **42**").
- **docs/p3-armcards-reconcile-1.md**: :19 (driver naive / call-site **42 / 41**), :53 (ladder,
  "driver **42/41** (UNMOVED throughout)"), :62 (t6a-arm, "driver **42/41**"), :63 (t6b-arm,
  "driver **42**"), :64 (t7-arm, "driver **42**"), :77 (E2 note, "driver CHECK count stays 42"),
  :106 (bk-arm gate note, "driver 42") — **7 rows**.
- **docs/p3-t6a-arm-1.md**: :11 (naive 42), :12 (call-site 41), :28 (prior state), :55 (drift) — **4 rows**.
- **docs/p3-t6b-arm-1.md**: :14 (naive 42), :24 (prior state), :40 (drift) — **3 rows**.
- **docs/p3-t7-arm-1.md**: :18 (naive 42), :30 (prior state), :45 (§4 row 4) — **3 rows**.
- **docs/p3-t9a-arm-1.md**: :32 (prior state), :49 (drift) — **2 rows**.
- **docs/p3-t9b-arm-1.md**: :16 (naive 42), :36 (prior-state absolutes), :46 (reanchor gate), :64 (drift) — **4 rows**.

### 4.3 The fleet's cost of RESOLUTION B

- **Named rows: 26.** Adjacent rows in the same files: **≈ 70 more** (meter-ledger ≈ 28, wake-pack
  §9.5/§9.6 ≈ 11, bk-seat-brief 6, bk-consolidate 3, sheet 4, intake 3, armcards-reconcile 7,
  t6a 4, t6b 3, t7 3, t9a 2, t9b 4, bk-arm/t2-arm/rc-arm/t3-arm/t4-arm drift-disclosures ≈ 4).
  **Total: ≈ 96 rows across 14 docs** that hardcode 42/41 and would need a 1-for-1 retype
  (42→49 / 41→48) plus a §4.3-style "UNMOVED" re-statement in every arm card, arm-card
  verdict, ladder table, ledger row, and wake-pack row that says "42 UNMOVED".
- Every re-arm is a docs-only own-path commit with a fresh ancestor-verify, Claims==stat, and a
  fresh hunkretype pass — the BK landing would then need **≥1 docs-only commit per lane** before
  the wake gates go green. The fleet's stop-7/stop-5/stop-1 discipline ("≠42 ⇒ witness-stack
  break") is what B re-arms; the honest alternative is that B is a *meter-ledger decision*,
  not a BK-seat decision, and must be taken before BK types.
- The 37/37 meter denominator is unchanged in both designs; B changes only the static grep
  label. The naive label would no longer mean "no new CHECKs" — it would mean "7 skipped-leg
  prints + 35 real CHECKs", which is a materially weaker invariant than "no new CHECKs".

**The seat-facing cost of A: zero rows retyped.** The UNMOVED-42 gates hold at BK's landing
with no retype, no re-arm, no ledger ERRATA row, and no §9.x gate edits.

---

## 5. Recommendation

**RESOLUTION A — typed set absorbs inside existing blocks.**

Reasoning:

1. **The 37/37 denominator is identical in both designs** (verified in §3) — the only thing
   at stake is the static naive grep. B's entire cost is paying for a label change, not a
   meter change.
2. **Every wake gate is a static grep on 42** — rc-arm, t2-arm, bk-arm, t3-arm, canary-ladder,
   meter-ledger ERRATA-6 baseline, wake-pack §9.2 rows 3/6. B would force every one of those
   to be retyped and re-armed (≈ 96 rows across 14 docs) before the next BK landing can be
   verified. A keeps all of them green with zero retype.
3. **The naive grep is the ledger's "label" law** (truth = run.sh printf; label = naive grep).
   Re-labeling 42 as 49 in 14 docs would make the label mean something else in the same
   breath it was invented to mean — a meter-ledger change disguised as a BK-seat retype.
4. **The 7 SKIPPED lines remain loud and counted** — `printf` + `total++` is the L7-P4
   CHECK(1, …) semantics minus the CHECK( token; the print and the denominator are identical.
   The loud-SKIP contract (prints its own line, never silent-pass, denominator identical
   across brands) is preserved byte-for-byte in observable behavior.
5. **The brief's §4.3 claim ("driver total stays 42") is already true** under A; the sheet's
   §2 H5 grammar is what is wrong. A is a re-type of the sheet's H5 grammar, not a change to
   the promise.

RESOLUTION B is the honest fallback **only if the meter-ledger owner rules that the naive
grep must be a pure count of CHECK( calls** (e.g., to keep the label = truth + 1 invariant
strictly). That is a ledger decision, not a BK-seat decision — and it must be taken BEFORE BK
types, since the seat types H5 from the sheet.

**Verdict: BK-CHECKWRAP-PRE-TYPED (A-RECOMMENDED).**

Seat-facing instruction line (paste-ready):

> **Type H5 as the RESOLUTION A alternative block (printf + total++, one line per leg), NOT
> the sheet's §2 H5 `else CHECK(1, …)` grammar. Do not paste `else CHECK(1, …)`; do not
> re-derive the sheet's §2 H5 text. Driver total stays 42 naive / 41 call-site; the 7
> SKIPPED lines print loud and increment `total` so the 37/37 denominator is identical across
> brands. If the meter-ledger owner has pre-approved RESOLUTION B (naive 49 / call-site 48),
> use the sheet grammar as-typed and update the enumeration in §4 before typing.**

---

## 6. Discipline / provenance

- Basis HEAD `fa53bec` re-resolved same-turn at write and at commit. Submodule gitlink
  `8369a016f` ls-tree same-turn, checkout untouched.
- Committed reads `git show HEAD:` only; working tree never read as source; era reads
  object-level only (no submodule reads this turn).
- Sibling docs cited read-only, never staged or touched.
- All cited shas ancestor-verified YES same-turn: `6e2c02d` `cca138c` `521b458` `1cc22a8`
  `611403f` `282a817` `7600a02` `8ced82e` `88edd5c` `fa53bec`. `93f0e5fa` disclosed as
  waiver-LAW value, never ancestor-claimed.
- Machine-counts: python stdlib, HEAD-source simulation (§3) — naive/call-site counts re-verified
  against the HEAD baseline (42/41) and the sheet-as-typed and RESOLUTION A wrapped forms.
- No -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only;
  Scott Lowry identity.

*Claims==stat: docs/p3-bk-checkwrap-1.md (1 file)*
