# P3-REPIN-426-3 — v6 fix-forward sheet: D3 retype + full mk body-sweep @8369a016f (sole authority for the REMAINING v5 residue only)

Numbered extension (recipe-versioning law) of docs/p3-repin-426-2.md (v5). This doc is the
**sole authority for the remaining v5 residue ONLY**: the seat-deferred §2d mk-needle body sweep,
the D3 prs_glue retype, the waiver-header datum, and the gate battery — it does NOT re-type the
landed 38e8b9e (typed seam set) or 9153ebc (gitlink → 8369a016f); both stand untouched.
HEAD at authoring: **d8910e7** (same-turn; 2d5a7c1 verified ancestor; `git diff --name-only
2d5a7c1..HEAD` = docs/p3-brand-knob-1.md only — code identical to the v5-stop state). Submodule
live checkout @**8369a016f** (rev-parse same-turn). Era cites below marked **@new** = 8369a016f,
**@426** = e8a9f67dd, **@old** = 6b38b53837. ZERO-BUILD: no make executed, no clang, no build/
writes; method = HEAD copies + `git archive` scratch trees (v4/v5 regime). Disc paths never
printed; local_assets path-class only.

## 1. D3 needle retype — prs_glue, both mk mirrors (paste-ready)

**ROOT-CAUSE CORRECTION (machine-derived):** stop-datum 1 says #429 moved the literal. FALSE.
`git log -S 'prs_output_window' 6b38b53837..8369a016f -- src/pso/system/prs.cpp
include/pso/system/prs.h` = **107f6233c "Cleanpassxy … (#424)"** — the move was ALREADY dead at
@426: prs.cpp:49 @426 = `    window = prs_output_window;` (literal count 0) and prs.h:24 @426 =
`u8 prs_output_window[0x17FF] AT_ADDRESS(0x80001800);` — byte-identical line @426 and @new.
v4 §2d's "all other 24 mk needles ALIVE at tip" claim was false for D3 from its own typed tip
(v5 §4 admits: existence loop covered paths only). Same for §2 logo (below). The D3 **law** is
unchanged in intent (bringup.mk:74-78 comment + docs/p2-bringup-1.md §D3 :91-96: "macOS refuses
fixed mappings; the copy differs from the read-only decomp source in that single window literal
and nothing else. Guards: literal count must be 1; reverse-sed roundtrip diff -q byte-identical").
Intent attaches to the fixed-address window law, not to a file: the law's sole seat moved
prs.cpp→prs.h, so per AGENTS §3 ("rule or line you depend on … cite at the *current* pin and let
the generators re-extract") the guard belongs on **prs.h:24** — with two form facts: (a) raw
`grep -c '0x80001800'` @new prs.h = **2** (prose comment :23 + code :24), so the guard must pin
the full AT_ADDRESS-line form (count==1); (b) prs.cpp side keeps a count==1 guard on the
rebase-site `window = prs_output_window;` (:49, count machine-verified 1 @new, 0 pre-existing
`pso_prs_window_base` hits → roundtrip-safe).

**F1 — host/bringup/bringup.mk** (old sides byte-verified count==1 at HEAD d8910e7 via applier):
```
:15  PRS_SRC     := $(DECOMP_ROOT)/src/pso/system/prs.cpp
:15+ PRS_HDR     := $(DECOMP_ROOT)/include/pso/system/prs.h
:79- $(GEN)/prs_glue.cpp: $(PRS_SRC) $(BRINGUP)/include/prs_window_glue.h | $(GEN) $(OUT)/waiver.stamp
:79+ $(GEN)/prs_glue.cpp: $(PRS_SRC) $(PRS_HDR) $(BRINGUP)/include/prs_window_glue.h | $(GEN) $(OUT)/waiver.stamp
:80-	@n=$$(grep -c '0x80001800' $(PRS_SRC)); \
:81-	 [ "$$n" = 1 ] || { echo "GUARD: $(PRS_SRC) has $$n window literals (expected exactly 1) — stop"; exit 1; }
:82-	@sed 's/0x80001800/pso_prs_window_base/' $(PRS_SRC) > $@
:83-	@sed 's/pso_prs_window_base/0x80001800/' $@ > $@.roundtrip
:84-	@diff -q $@.roundtrip $(PRS_SRC) >/dev/null || \
:85-	  { echo "GUARD: glue copy drifted beyond the single window literal"; rm -f $@; exit 1; }
:80+	@n=$$(grep -c 'window = prs_output_window;' $(PRS_SRC)); \
:81+	 [ "$$n" = 1 ] || { echo "GUARD: $(PRS_SRC) has $$n prs_output_window assignment sites (expected exactly 1) — stop"; exit 1; }
:82+	@m=$$(grep -c 'u8 prs_output_window\[0x17FF\] AT_ADDRESS(0x80001800);' $(PRS_HDR)); \
:83+	 [ "$$m" = 1 ] || { echo "GUARD: $(PRS_HDR) has $$m window definitions (expected exactly 1) — stop"; exit 1; }
:84+	@sed 's/window = prs_output_window;/window = pso_prs_window_base;/' $(PRS_SRC) > $@
:85+	@sed 's/window = pso_prs_window_base;/window = prs_output_window;/' $@ > $@.roundtrip
:86+	@diff -q $@.roundtrip $(PRS_SRC) >/dev/null || \
:87+	  { echo "GUARD: glue copy drifted beyond the single window rebase"; rm -f $@; exit 1; }
```
(echo :87 unchanged; `$(PRS_HDR)` added as prerequisite so header drift forces re-guard).

**F2 — host/link/link.mk :57-60** (mirror rule; comment says "same guards as bringup.mk D3"):
```
:57- $(GEN)/prs_glue.cpp: $(D)/src/pso/system/prs.cpp | $(GEN)
:58-	@n=$$(grep -c '0x80001800' $<); [ "$$n" = 1 ] || { echo "GUARD: $$n window literals"; exit 1; }
:59-	@sed 's/0x80001800/pso_prs_window_base/' $< > $@
:57+ $(GEN)/prs_glue.cpp: $(D)/src/pso/system/prs.cpp $(D)/include/pso/system/prs.h | $(GEN)
:58+	@n=$$(grep -c 'window = prs_output_window;' $<); [ "$$n" = 1 ] || { echo "GUARD: $$n window assignment sites"; exit 1; }
:59+	@m=$$(grep -c 'u8 prs_output_window\[0x17FF\] AT_ADDRESS(0x80001800);' $(D)/include/pso/system/prs.h); [ "$$m" = 1 ] || { echo "GUARD: $$m window defs in prs.h"; exit 1; }
:60+	@sed 's/window = prs_output_window;/window = pso_prs_window_base;/' $< > $@
```
(:60 old = sed+diff roundtrip line stays verbatim after the new :60+; pattern names: new side
adds the prs.h-side rebase of §3 below to make this compile at all.)

**F3 — host/bringup/include/types.h:68** (port mirror; REQUIRED, see §3):
```
:68- #define AT_ADDRESS(addr) : (addr)
:68+ #define AT_ADDRESS(addr) __attribute__((weak))   /* D3-ext #424: era prs.h:24 now DEFINES the window; ': (addr)' is CodeWarrior placement syntax, inparseable on host. Weak keeps one merged instance; the fixed-address law stays rebased by prs_glue sed @prs.cpp:49. */
```

## 2. FULL deferred-class sweep @8369a016f — machine counts

Class re-inventory (v6 method, exhaustive superset of v4's "26"): **13 shell-glue recipes** —
bringup.mk 9 (prs_glue, move_data, fade, l3-logo, l3-quest, l3-gsl, l4-gvr, l5-tex, l5-gxtexture;
grep/awk check counts 1+4+6+6+3+3+6+8+9 = **46**, logo's loop expands to 8 must_contains patterns
→ 53 content assertions) + link.mk 4 (prs_glue 1, fade 3, move 2, msl_maps 1 = **7**). Total
**60 content checks / 20 mk-side needles incl. sed-roundtrip pairs**. Every recipe executed
(guard bodies, no clang) against tree_@new from HEAD mk:

| # | recipe | verdict | evidence |
|---|---|---|---|
| 1 | bringup prs_glue | **MOVED → F1** | GUARD "0 window literals" red @426 AND @new |
| 2 | bringup move_data_glue | UNMOVED — checked, no action | rc=0 @new (sig+body+end, MemoryMove.cpp:8 regime from landed v2 §5) |
| 3 | bringup prs_fade_glue | UNMOVED — checked, no action | rc=0; anchors n1=308 n2=320 end=330 @new |
| 4 | bringup l3-logo | **MOVED → F5** | must_contains 2/8 dead @426 AND @new |
| 5 | bringup l3-quest | UNMOVED — checked, no action | rc=0 @new |
| 6 | bringup l3-gsl | UNMOVED — checked, no action | rc=0 @new |
| 7 | bringup l4-gvr | UNMOVED — checked, no action | rc=0 @new (S24 pair landed in 38e8b9e — not re-typed here) |
| 8 | bringup l5-tex | UNMOVED — checked, no action | rc=0 @new |
| 9 | bringup l5-gxtexture | UNMOVED — checked, no action | rc=0 @new |
| 10 | link prs_glue | **MOVED → F2** | same literal guard, red @new (manual) |
| 11 | link prs_fade_glue | UNMOVED — checked, no action | anchors alive @new (manual: buf 1/alloc 1/brace-found) |
| 12 | link move_data_glue | UNMOVED — checked, no action | sig 1, body line exact @new (manual) |
| 13 | link msl_maps | UNMOVED (guard) / **PARSE-DEFECT** → F4 | awk-extract count 2 == guard @new; recipe body's clang syntax leg = seat-only |

Generator-driven glue (ladder6/7/8×2/9, hg2, font = 7 targets, needles inside python — v5 §2's
9/9 class): **all rc=0 @new** re-attested this turn with patched mk (sweep 16/16 green, §7).
**Totals: MOVED 2 recipes (+1 mk parse defect) → 5 typed hunks F1,F2,F3,F5a,F5b; UNMOVED
10 recipes, checked, no action.**

**F5 — bringup.mk :197/:199** (l3-logo must_contains; movers machine-attributed #412 3d5a2755b
(`is_vi_config_answered` free fn → member call; @new TLogo.cpp:152
`if ((vi_config != NULL) && vi_config->is_answered()) {`) and #426 (0xA → named enum;
@new TLogo.cpp:194 `request_main_phase(MAIN_PHASE_TRIAL_AGREEMENT);`, era MainPhase.h:23
@new `MAIN_PHASE_TRIAL_AGREEMENT = 10` = 0xA value-preserved)):
```
:197- 'is_vi_config_answered'          → 'vi_config->is_answered()'
:199- 'request_main_phase(0xA)'        → 'request_main_phase(MAIN_PHASE_TRIAL_AGREEMENT)'
```
Other 6 logo strings verified present @new body-rebuild (is_sega_logo_done 2,
is_logo_exit_requested 2, is_adx_logo_done 2, switch (state) 1, void TLogo::render() {} 1,
main_phase_state.next = phase 1; leak-guard init_logo_scene 0 = correct).

**F4 — link.mk:119-120** (introduced by the landed 38e8b9e itself — git blame same-turn):
`$(OBJ)/era_system_DiscDirectory.o \\\\` → `… \ ` and `$(OBJ)/era_system_StringCharTable.o \\\\`
→ `… \ ` (double-backslash kills continuation; `make -f host/link/link.mk <any target>` dies
"missing separator" at HEAD on ALL trees — pre-existing latent, link.mk not in run.sh battery,
but it is this batch's own damage; fix-forward, mk-side lane).

## 3. prs-golden exposure — compile-visible law (named)

YES, the .h relocation changes host-visible law, independent of the mk guard:
- **Declaration→definition flip.** @old prs.h carried no window object; @new prs.h:24 defines
  `u8 prs_output_window[0x17FF] AT_ADDRESS(0x80001800);`. Era types.h:61 (@old and @new —
  unchanged) defines `AT_ADDRESS(addr) : (addr)`; the **host mirror** host/bringup/include/
  types.h:68 mirrors it verbatim ("everything else mirrors the era header exactly" — its own
  contract). Consequence: **every host TU reaching era prs.h fails to PARSE** at @new — 7 direct
  graph paths: prs_glue.cpp (via prs.cpp:4 include), prs_support.cpp:5, prs_golden_test.cpp:28,
  ladder_test.cpp:46, ladder3_test.cpp:73, ladder3_quest_prelude.h:17, and both mk-generated
  prs_fade_glue.cpp header lines (bringup.mk:153 / link.mk:66). Zero-build: proven by grammar
  (array declarator + `: (const)` = no valid C++ production), NOT by clang — F3's weak-attribute
  neutralization is **seat-compile-exposed** (first build event proves it).
- **Multiple-strong-definition.** With AT_ADDRESS neutralized empty, every includer emits a
  strong definition → duplicate-symbol at link (boot_spine links prs_glue.o+prs_support.o;
  ladder_test more). `__attribute__((weak))` merges — the reason F3 chose weak over empty.
- **Golden semantics untouched.** prs 16/16: substrate CHECK (prs_golden_test.cpp:67-68) asserts
  `pso_prs_window_base == pso_arena_base + 0x1800` — crt0-side law, unchanged; the decoder's
  window still binds the arena slot via the F1 sed at prs.cpp:49; the weak host-side array
  instance stays unreferenced (0 prs_output_window tokens in generated prs_glue.cpp — §7).
  16/16 count expected UNCHANGED.
- **Scope bound:** era SharedMemory.h:106 @new also carries AT_ADDRESS(0x8000AA30) — ZERO host
  consumers (grep clean same-turn) — no action. prs.h has zero era-headers re-including it —
  exposure is exactly the 7 paths listed.

## 4. Waiver-header regen — ruling datum

d4382fcd → 93f0e5fa (2924/3468 over 1549 types, 544 keep-flags per seat-stop receipt; waived
99/31 + keep-flags 3369 byte-match v5 §3 typed numbers; B4 stop#23 PASS: 5 gained names all
KEEP-flag 0). **CORRECT-BY-LAW: YES.** v4 §6 step 4 prescribes exactly this ("B4: gen_waivers on
tip worktree → header re-pin + d4382fcd→new-sha re-approval"); the header is a deterministic
function of (HEAD TSV, era tree) — the era world moved, so the committed header MUST move with
it; keeping d4382fcd would be the AGENTS §2 "sha pinned to the wrong era of corpus" failure.
AGENTS §2's ban is on regen *without re-running every downstream verify guard* — the seat battery
(§5) re-runs all three verify stamps + link gate by construction. **Ruling: the next seat carries
`build/waivers/pso_assert_waivers.h` + `waiver-status.txt` + `host/bringup/waiver-header.sha256`
(→93f0e5fa…) in the SAME fix commit with disclosure — no separate ruling needed** — conditioned:
the regen must reproduce sha256 93f0e5fa byte-exactly at seat (else stop #25) and re-approval is
Scott's sign-off, which the commit itself is. Bonus: this re-pin also closes v4 open-q#3 (the
committed d4382fcd never reproduced from HEAD tooling even @pin; post-seat header = live regen of
live TSV at live pin). input_slices/status byproducts: regenerate-at-green, same commit.

## 5. Combined remaining-gate meter (seat, 8369a016f, post-fix)

All legs, expected counts from v5-era receipts (stop-datum 1 + landplan §5, code-identical trees):
9/9 regen rc=0 (v5 §2 table; re-attested §2) · B4 99/31/3369 sites 3468 · S21 existence loop
DEAD:NONE · run.sh rc=0 + **exactly 14 EXIT=0** (grep-counted same-turn) · boot_spine EXIT=0 ·
prs **16/16** · ladders 13/26/27/28/18/18 · ladder7 **62/62** · HG1 **29/29** · HG2 **270/270** ·
hg3_walk **26/26** · hg3_trial **63/63** · hg3_input **17/17** · font F1-F7 GREEN · link **8/8**
(F2+F4 make this leg executable again) · run_window.sh rc=0 · run_dl.sh rc=0 · menu **13/13** ·
logo fixture **13/13** · logo-genuine **13/13** · frames **24/24** · frames+exit **37/37** ·
settled pair nearest **25/25** + linear **25/25** · AV-1 **10/10** · driver CHECK total **42** ·
composite sha **c5dbc75d…/18011 B** byte-equal + capture **d5ede9bb**/29799 B + canvas
**0da56e92**/12082 B · supply goldens re-verify MATCH. Any deviation = STOP condition #22/#26.

## 6. Seat-ready + events + stop-conditions

**SEAT-READY: YES (conditional on first build event proving F3).** Events: **target 1** (apply
F1-F5 to 3 files + regen + full battery = one make cycle; brand-knob/T2/T5/a3/synth lanes untouched
— zero overlap: my hunks are bringup.mk/link.mk/types.h + waivers, theirs driver/menu/seam).
Cap 3: +1 for a weak-attribute/parse surprise at compile, +2 for a second compile consequence of
the header definition flip (e.g. -fno-common interplay) — each fix iteration reported, never swept.
**v6 stop-conditions (v4 #17-#22, v5 #23-#24 carry):** **25.** seat B4 regen ≠ 93f0e5fa or waived
set ≠ 99/31 — STOP, re-datum (never hand-pin the sha file). **26.** any F-hunk old side absent/
duplicated at apply — STOP #24 grammar. **27.** first compile fails inside era prs.h under F3 —
STOP, read error, do NOT broaden AT_ADDRESS to other headers blind (scope = §3's 7 paths).
**28.** link.mk still unparseable post-F4 — recipe drift, STOP. **29.** 14×EXIT=0 band off at
seat = the seat datum itself, not a failure to force.

## 7. Dry-run receipts table (all same-turn; scratch mirror repo_v6 = HEAD tarball + F1-F5 applied; trees = git archive, outside repo)

| check | result |
|---|---|
| F1-F5 old-side asserts | byte-exact count==1 ×6 (python applier, HEAD copies) |
| patched sweep @tree_8369a016f | bringup **16/16 GREEN** (9 shell + 7 generator glue); link text targets **3/3 GREEN** |
| generated prs_glue.cpp | :49 = `window = pso_prs_window_base;`; `0x80001800`+`prs_output_window` count **0** |
| generated l3-logo | `vi_config->is_answered()` ×1 + `MAIN_PHASE_TRIAL_AGREEMENT` ×1 |
| **teeth (AGENTS §1): planted known-bad** | both new guards RED vs tree_@old (6b38b53837) — prs_glue + l3-logo rc≠0 ✓ gates can fail |
| make -n full plan | link.mk parses (fails "missing separator" @HEAD pre-F4 — defect confirmed); bringup.mk -n rc=0 |
| msl_maps guard (no clang) | awk-extract `map[256] = {` count **2** == guard @new |
| MainPhase enum law | @new MainPhase.h:23 `MAIN_PHASE_TRIAL_AGREEMENT = 10` (0xA preserved) |
| unpatched HEAD sweep @new | 19 units: RED prs_glue, l3-logo, link×4 (incl parse) — exactly the typed set, nothing else |

Residue after this sheet: **build events only** (F3 compile proof + §5 battery). Nothing in the
v5 seat-deferred class remains untyped except the seat-compile-exposed transitives (v4 §2f note).

ZERO-BUILD; submodule read-only (object/archive reads, checkout untouched @8369a016f); disc paths
never printed; local_assets path-class only; own-path add exactly docs/p3-repin-426-3.md (v6
extension; landed 38e8b9e/9153ebc NOT re-typed); no -A, no amend, no push, no kanban.
Claims==stat: docs/p3-repin-426-3.md
