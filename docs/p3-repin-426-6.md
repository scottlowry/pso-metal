# P3-REPIN-426-6 — v8 sheet: link-class retypes H1–H4 + folded R0 + LINKED probe instrument (numbered extension of 426-5; 426-5 stays SOLE AUTHORITY for its typed W/S/G hunks)

Numbered extension (recipe-versioning law) of docs/p3-repin-426-5.md (v7b) and
docs/p3-repin-426-4.md (v7). HEAD **e367f59** (verified same-turn) = stop-3 datum
(docs/p3-repin-426-5-seat-stop-3.md — the authority for what died and why); submodule
READ-ONLY detached @**8369a016f5f2ca900945c77e2c43a31989e13975** (verified same-turn, checkout
untouched). Working tree carries the same 13 DIRTY v6 proven-fix files (git status = 13 M +
untracked build/ only, verified same-turn) — read as **baseline**. This sheet ADDS: R0 (proven
event-2 fix, no seat event spent) + H1/H1a/H2/H3 (allocator-linkage class) + H4 (input-harness
link class) + the linked-probe instrument (§5), and MERGES with v7 S/G + v7b W into ONE seat
batch. **@new** = 8369a016f. ZERO-BUILD lane: scratch mirror + `git archive` era tree (outside
repo) + old-side asserts + `make -n --always-make` plan checks + `nm` on PRE-EXISTING untracked
build outputs (stale, disclosed §4). Disc paths never printed; local_assets path-class only.

## 0. VERDICT (lead)

**SEAT-READY: YES.** All 6 new typed old sides byte-exact **count==1 vs current tree** same-turn
(python raw-string count, repo files READ-only: R0, H1, H1a, H2, H3, H4 — §2/§3/§1); every
replacement symbol cited to era file:line @8369a016f (§1/§2/§3); linked-probe instrument defined
AND dry-run rc=0 via `make -n --always-make` (§5: 21 binary targets enumerated across 6 mk
invocations, no test execution). v7+v7b typed hunks STAND UNCHANGED (stop-3 §3: all 26/26+27
old sides re-verified clean at seat; classes A/B/W all stand).

**BASELINE LINKS: NO** — current HEAD+13dirty WITHOUT any v7/v7b/v8 hunk does NOT link, on two
independent grounds: (1) the compile stage dies first — 15 .o targets fatal at @new dolphin
edges without S1–S5 (v7 §1 makek.log); (2) BOTH link classes of this sheet are LIVE at baseline
too, pin-driven and hunk-independent: stale-but-real artifacts at lane-start show
`build/bringup/hg3_heap_supply.o` exporting `__Z9mem_allocj`/`__Z8mem_freePv` (C++-mangled) while
`build/bringup/hg3_walk_seam.o` references `_mem_alloc` (nm, same-turn, §4 staleness disclosed),
and `build/input/input_test.o` references `__Z35pso_era_test_pressed_buttons_packedPvi` while
`build/input/gen/input_pump_glue.o` exports `__Z35pso_era_test_pressed_buttons_packedP22ControllerInputContexti`.
The seat starts from a non-linking tree; nothing in v7/v7b fixes these two classes.

## 1. Class 1 — allocator linkage (BUILD EVENT 3): H1/H1a/H2/H3

**Era evidence @new (machine-derived, archive tree).** `mem_alloc`/`mem_free`: ZERO hits
tree-wide include/+src/ (grep @8369a016f); `src/pso/boss/darkfalz/TOBoss4Rock.cpp` ABSENT;
`include/pso/system/memory.h` @new has NO extern "C" block — surviving decls: :13 `void
safe_free(void *allocation);` / :14 `void xfree(void *p);` / :15 `void * xmalloc(u32 bytes);` /
:22 `void *sys_alloc(u32 size);` / :19 `void init_system_heap_and_global_allocator(u8*, s32);`.
@old carrier (cited for history): `git show 6b38b53837:include/pso/system/memory.h` :6-9
`extern "C" { void *mem_alloc(u32 bytes); void mem_free(void *allocation); }` + :12 inline
`operator new[]`. Def homes of surviving symbols @new: `src/pso/system/memory.cpp:34 void *
xmalloc(u32 bytes) {`, `:45 void xfree(void *p) {`, sys family `:52/:59/:64/:71`, boot `:26`.
`operator new/delete` @new: era src has ZERO defs (grep: only `::operator` CALLERS) → port S2
defs (hg3_heap_supply.cpp:46-49) are sole carriers — no dup vs memory.o; `new[]` memory.h:8-9
is extern-decl with ZERO era def @new and NO new[] reference in any hg3-linked TU set (grep
hg3_*.{cpp,h}, f7_language.cpp, generated glue: comment-hits only).

**Regime ruling = port-local extern "C" block at the def site** (mandate option (ii), disclosed
as port-side linkage carrier now that era decls are gone). Chosen over xmalloc-direct because:
it keeps the def bodies byte-unchanged (S2 verbatim-body law, TOBoss4Rock @old shape), keeps the
f7w_alloc/f7t_alloc bodies and hg3_trial_test.cpp:135 CHAIN prose (mem_alloc -> xmalloc ->
global_allocator -> sys_alloc -> OSAllocFromHeap; all legs cited @new above) true verbatim, keeps
the `_mem_free` export the free leg rides, and touches ONE file instead of retyping 3+ call
sites. Pointer-in-u32 law: pure void*/u32 signature, no wraps added or removed; no -w
broadening; no new -I libs/dolphin.

**H1a — host/bringup/hg3_heap_supply.cpp:5-7** (old side count==1 §0; comment honesty — body
homes were @old-only and must say so):
```
5- *   mem_free / mem_alloc  <- src/pso/boss/darkfalz/TOBoss4Rock.cpp:8-13
6- *   ::operator new/delete <- src/pso/quest/TQuestListVM_8007EAF8.cpp:34-38
7- * (new[] comes free via include/pso/system/memory.h:12 once mem_alloc exists).
5+ *   mem_free / mem_alloc  <- @old src/pso/boss/darkfalz/TOBoss4Rock.cpp:8-13
6+ *                            (@new 8369a016f: pair DELETED tree-wide, home absent)
7+ *   ::operator new/delete <- @old src/pso/quest/TQuestListVM_8007EAF8.cpp:34-38
8+ *                            (@new: zero era defs — port S2 defs are sole carriers)
9+ * (new[]: @old inline memory.h:12; @new memory.h:8-9 decl-only, zero era defs —
10+ *  no new[] ref in any TU of the linked sets; probe nm screen asserts closure).
```

**H1 — host/bringup/hg3_heap_supply.cpp:39-45** (old side count==1 §0):
```
39- /* ---- S2: the four era-shape thin defs (verbatim bodies at the cites) ---- */
40- void mem_free(void *allocation) {
41-     if (allocation != NULL) {
42-         xfree(allocation);
43-     }
44- }                                                        /* TOBoss4Rock.cpp:8-11 */
45- void *mem_alloc(u32 bytes) { return xmalloc(bytes); }    /* TOBoss4Rock.cpp:13 */
39+ /* ---- S2: the four era-shape thin defs (verbatim bodies at the cites) ---- */
40+ /* H1 (v8): PORT-LOCAL extern "C" linkage carrier — era @8369a016f deleted
41+  * mem_alloc/mem_free tree-wide (0 hits include/+src/; @old carrier
42+  * memory.h:6-9 extern "C" @6b38b53837 gone; @new memory.h:13-15 keeps only
43+  * safe_free/xfree/xmalloc; body home TOBoss4Rock.cpp absent). Refs binding
44+  * _mem_alloc: hg3_walk_seam.cpp:62 / hg3_trial_seam.cpp:53 (BUILD EVENT 3).
45+  * Def bodies byte-unchanged; xmalloc/xfree defs era @new memory.cpp:34/:45
46+  * via memory.o. operator new/delete below STAY C++ (never extern "C"). */
47+ extern "C" {
48+ void mem_free(void *allocation) {
49+     if (allocation != NULL) {
50+         xfree(allocation);
51+     }
52+ }                                                        /* @old TOBoss4Rock.cpp:8-11 */
53+ void *mem_alloc(u32 bytes) { return xmalloc(bytes); }    /* @old TOBoss4Rock.cpp:13 */
54+ }
```

**H2 — host/bringup/hg3_walk_seam.cpp:62** (old side count==1 §0; decl byte-unchanged, stale
cite replaced):
```
62- extern "C" void *mem_alloc(u32);   /* era linker name: memory.h:6 extern "C" block — hg3_heap_supply.o exports _mem_alloc */
62+ extern "C" void *mem_alloc(u32);   /* H2 (v8): era deleted @8369a016f (0 hits) — C-linkage now carried by the PORT-LOCAL extern "C" block at hg3_heap_supply.cpp (H1), which exports _mem_alloc */
```

**H3 — host/bringup/hg3_trial_seam.cpp:53** (old side count==1 §0; same class; file also
carries W7@65/W3@169 from v7b — no overlap, this line is below the :48-52 comment block):
```
53- extern "C" void *mem_alloc(u32);   /* era linker name (memory.h:6 extern "C") */
53+ extern "C" void *mem_alloc(u32);   /* H3 (v8): era deleted @8369a016f — carrier: hg3_heap_supply.cpp H1 extern "C" block (port-local) */
```

**Audited non-sites (no hunk, machine-verified same-turn):** `f7_language.cpp:83-84` — C++
declarations of mem_alloc/mem_free with ZERO call sites in that TU (grep: only lines 78/83/84) →
emit no reference, cannot break under H1; `font_test.cpp:1232-1233` — its OWN C++-mangled defs,
font binary link set = font_test.o + ladder3_gsl_glue.o only (bringup.mk:614) → hg3_heap_supply.o
absent, no collision; `hg3_walk_seam.cpp:63`/`hg3_trial_seam.cpp:54` `f7_safe_free` — port-local
C++ def f7_language.cpp:85, in both link sets (bringup.mk:527/:587) → consistent; era `safe_free`
(memory.h:13) never called by port TUs (grep `safe_free(` = comments + f7_safe_free only).
Both hg3 binaries link hg3_heap_supply.o (bringup.mk:526/:586) → ONE def-site fix closes
hg3_walk_test AND hg3_trial_test.

## 2. Class 2 — input harness link (BUILD EVENT 3, second): H4

**Era evidence @new:** `include/pso/system/ControllerInput.h:49 s32
test_pressed_buttons_packed(ControllerInputContext *pad, s32 mask);` + `:52`
test_previous_buttons_packed, SAME shape; defs `src/pso/system/ControllerInput.cpp:680`/`:691`
(sig lines byte-identical to header); `ControllerInputContext` def `ControllerInputState.h:7`,
`ControllerInputState.h:44 ControllerInputContext controllers[4];`.

**Mechanism:** gen_input_pump.py L8-1 rename-at-emit (FREE_RENAME :34, slice :114/:117) emits
the era defs verbatim as C++ free functions `pso_era_test_*_packed(ControllerInputContext*, s32)`
— the pump sigs match @new exactly (regen rc=0 stop-3 §1); the hand-written decls
pso_input.h:69-70 still carry the @old `void *pad` shape (committed manifest
host/input/input_slices.sha256:29 `void *pad` line = @old pin 6b38b53837 artifact) → C++-mangled
ref `...Pvi` vs def `...P22ControllerInputContexti` (nm, §4). :71
test_controller_flag_4c_color already carries `ControllerInputContext *` — precedent of this
exact retype class. extern "C" block :55-62 covers only the six CMS (era extern-"C"-region)
samplers; CIS-derived decls :63-71 are C++ — regime holds, H4 keeps them C++ (LB-6: decl
matching definition).

**H4 — host/input/include/pso_input.h:69-70** (old side count==1 §0):
```
69- s32   pso_era_test_pressed_buttons_packed(void *pad, s32 mask);
70- s32   pso_era_test_previous_buttons_packed(void *pad, s32 mask);
69+ s32   pso_era_test_pressed_buttons_packed(ControllerInputContext *pad, s32 mask);  /* H4 (v8): era @8369a016f ControllerInput.h:49 — @old void* tightened; pump def ControllerInput.cpp:680 */
70+ s32   pso_era_test_previous_buttons_packed(ControllerInputContext *pad, s32 mask); /* H4 (v8): same class — era @new ControllerInput.h:52 / ControllerInput.cpp:691 (unreferenced today, typed to drift) */
```
`ControllerInputContext` visible via pso_input.h:14 include of ControllerInputState.h:7. Call
sites input_test.cpp:42/51/52/61/62/66 pass `&...controllers[0]` = ControllerInputContext*
(ControllerInputState.h:44) → exact-type, zero cast, no pointer truncation anywhere.

## 3. R0 — folded proven fix (NO seat event spent)

**R0 — host/bringup/include/ladder6_tex_prelude.h:110-115** (old side count==1 §0 vs current
tree; = stop-3 §2 BUILD EVENT 2 fix, ALREADY re-verified GREEN at real binaries: ladder6 18/18,
ladder7 62/62 rc=0 — rung-7 band UNCHANGED per v7b §5). Era @new evidence:
`src/pso/ui/frontend/TextureNameExtension.cpp:26 s32 is_palette_texture_format(s32 format) {` +
`include/pso/ui/frontend/TextureNameExtension.h:7 s32 is_palette_texture_format(s32 format);`
(@old u8-def/int-decl MWCC drift GONE); gen_ladder6_slices.py:214-215 emits the s32 def verbatim;
`gx_logo_driver.cpp:291` arg `(u8)(fmtw & 0xFF)` stays valid under s32 param — no hunk.
```
110- /* is_palette_texture_format: TAdSinglePlyChrSelectGC_803DA038.cpp:26-34
111-  * (cases 8/9/10). Era homes declare it BOTH as extern "C" s32(int)
112-  * (text_803DA798.cpp:11-13) and define s32(u8) — MWCC tolerated the drift.
113-  * The unified slice TU carries ONE regime: C++ decl matching the definition
114-  * (deviation LB-6, documented in the V1 receipt; call sites pass desc->format). */
115- s32 is_palette_texture_format(u8 format);
110+ /* R0 (v8): is_palette_texture_format — era @8369a016f home
111+  * src/pso/ui/frontend/TextureNameExtension.cpp:26 s32(s32), header :7
112+  * s32(s32); the @old u8-def/int-decl MWCC drift is GONE (old homes cited
113+  * @6b38b53837 only). LB-6 law: C++ decl matching the definition;
114+  * gen_ladder6_slices.py:215 carries the s32 def verbatim @new. */
115+ s32 is_palette_texture_format(s32 format);
```

## 4. Receipts (all same-turn; era tree = `git archive 8369a016f…` into scratch OUTSIDE repo)

| check | result |
|---|---|
| typed old sides vs CURRENT tree | **6/6 byte-exact count==1** (R0, H1, H1a, H2, H3, H4; python raw-count, repo READ-only) |
| era symbol census @new | mem_alloc/mem_free **0 hits** include/+src/; TOBoss4Rock.cpp absent; TQuestListVM_8007EAF8.cpp → renamed TQuestListVM.cpp, zero operator defs; memory.cpp def lines :34/:45/:52/:59/:64/:71/:26; ControllerInput.cpp :680/:691; TextureNameExtension.cpp:26/.h:7 |
| nm on PRE-EXISTING untracked build outputs (**STALE** — seat-4 battery attempt, typed-set regen; deterministic, never committed) | hg3_heap_supply.o `T __Z9mem_allocj`/`T __Z8mem_freePv`; hg3_walk_seam.o `U _mem_alloc`; input_test.o `U __Z35...Pvi`; input_pump_glue.o `T __Z35...P22ControllerInputContexti`; ladder6_tex_consumer.o `T __Z25is_palette_texture_formati` — both mismatch directions machine-confirmed |
| `make -n --always-make` plan (probe dry-run) | bringup all = **13/13 bin targets** (boot_spine, prs_golden_test, ladder, ladder3–7, hg1, hg2, hg3_walk, hg3_trial, font) + input 1 + link.mk 1 + gx_window 1 + vi_branch 2 + gx_dl 4 = **21 binaries**, all invocations rc=0 |
| submodule | detached @8369a016f5f2ca900945c77e2c43a31989e13975, checkout untouched |

## 5. LINKED-PROBE INSTRUMENT (replaces -fsyntax-only as seat-readiness gate; runs BEFORE battery)

Paste-ready script — seat materializes it as `docs/p3-repin-426-6-linked-probe.sh` (own-path add
in the batch commit) and runs it on the APPLIED tree; `DRYRUN=1` = plan-only mode (used by this
lane, rc=0 §4). Compile+link every lane binary; **executes nothing**; fail-loud on any game-symbol
leak or missing contract export.

```bash
#!/usr/bin/env bash
# P3-REPIN-426-6 v8 linked probe: compile+link ALL lane binaries, run NONE.
set -euo pipefail
cd "${PROBE_REPO:-$(git -C "$(dirname "$0")" rev-parse --show-toplevel)}"
REPO=$PWD; M=(); [ "${DRYRUN:-0}" = 1 ] && M=(-n --always-make)
run(){ local t="$1"; shift; echo "PROBE: $t"; make "${M[@]}" "$@"; }
run bringup  -C host/bringup -f bringup.mk all
run input    -C host/input   -f input.mk all
run linkgate -C host/link    -f link.mk all "D=$REPO/external/pso-decomp"
run gxwindow -C host/gx      -f gx_window.mk all
run vivs     -C host/gx      -f vi_branch.mk all
run gxdl4    -f host/gx/dl/gx_dl.mk all "$REPO/build/gxdl/bin/gx_logo" \
             "$REPO/build/gxdl/bin/gx_logo_av1" "$REPO/build/gxdl/bin/gx_menu"
[ "${DRYRUN:-0}" = 1 ] && { echo "PROBE DRYRUN rc=0 (21 targets planned, none built)"; exit 0; }
B=$REPO/build; LEAK=0
for x in "$B"/bringup/bin/* "$B"/input/bin/* "$B"/gxdl/bin/* "$B"/gxwindow/bin/* \
         "$B"/vi_branch/bin/* "$REPO"/host/link/out/pso_first_link; do
  [ -f "$x" ] || continue
  nm -u "$x" | grep -E 'pso_era_|mem_alloc|mem_free|is_palette_texture_format|ControllerInputContext|xmalloc|xfree|sys_alloc' \
    && { echo "LEAK: $x"; LEAK=1; } || true
done
[ "$LEAK" = 0 ] || { echo "PROBE RED: undefined game symbols at link"; exit 1; }
for x in "$B/bringup/bin/hg3_walk_test" "$B/bringup/bin/hg3_trial_test"; do
  nm "$x" | grep -q ' T _mem_alloc$'; nm "$x" | grep -q ' T _mem_free$'; done
nm "$B/input/bin/input_test" | grep -q ' T __Z35pso_era_test_pressed_buttons_packedP22ControllerInputContexti'
for x in "$B/bringup/bin/ladder6_test" "$B/bringup/bin/ladder7_test" \
         "$B/gxdl/bin/gx_logo" "$B/gxdl/bin/gx_logo_av1"; do
  nm "$x" | grep -q ' T __Z25is_palette_texture_formati'; done
echo "PROBE GREEN: 21 binaries linked; H1/H2/H3 C-name exports, H4 mangled def, R0 s32 def all present; zero leaks"
```

**link.mk disclosure:** link.mk:22 default `D=$(HOME)/Hermes/pso-decomp/pso-decomp` = sibling
tree @4c1fbbdf ≠ pin; the probe passes `D=$REPO/external/pso-decomp` explicitly so the linkgate
leg measures @8369a016f (plan rc=0 with override, §4). **Teeth:** at lane-start this probe MUST
fail H1/H4 asserts on the stale-tree names (§4 nm rows) — gate can fail; it is not decoration.

## 6. Integration — ONE combined seat batch (426-5 §2 order, this sheet merged)

Landing order = v7b §2 exactly, with insertions: (1) S1+S2 shims; (2) S3+W1; **(3) G1–G4
ladder6_tex_prelude.h then R0 (same file, :110-115, below G-region — no overlap)** + G5–G7 gen +
G8; (4) W2+W4; (5) W7 then W3 hg3_trial_seam.cpp + **H3 (:53, same file, disjoint lines)**;
**(5b) H1a then H1 hg3_heap_supply.cpp** (content-independent of (5); file untouched by v7/v7b);
**(5c) H2 hg3_walk_seam.cpp**; (6) W5; (7) W6; (8) S5 mk rows + **H4 pso_input.h**; (9) REGEN 5
generators (pump regen now emits the @new manifest — input_slices.sha256 :29 void* line IS the
@old drift artifact; commit regen per v7b open-q (iii)). Then **§5 linked probe (must go GREEN)**
before run.sh battery. Batch file surface: v7b's 2 new + 10 modified + 6 regenerated + 13 dirty
baseline, PLUS modified hg3_heap_supply.cpp, hg3_walk_seam.cpp, pso_input.h (hg3_trial_seam.cpp +
ladder6_tex_prelude.h already listed) + new docs/p3-repin-426-6-linked-probe.sh. Events: target
1, cap 3 (v6 rule) — R0 consumed no event (pre-typed here).

## 7. Battery meter (v7 §5 / v7b §5 — carried VERBATIM; no new legs; R0 proven counts included)

9/9 regen rc=0 · B4 waived 99/3468 over 31 types keep-flags 3369 / full regen 2924/3468
@**93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0** · S21 DEAD:NONE · **§5
linked probe GREEN (21/21)** · run.sh rc=0 + exactly 14 EXIT=0 · boot_spine · prs 16/16 ·
ladders 13/26/27/28 · ladder6 **18/18** · ladder7 **18/18 → 62/62** (R0-proven band, v7b §5
UNCHANGED-counts note) · HG1 29/29 · HG2 270/270 · hg3_walk 26/26 · hg3_trial 63/63 · hg3_input
17/17 · font F1-F8 GREEN · link 8/8 · run_window.sh rc=0 · run_dl.sh rc=0 · menu 13/13 · logo
fixture/genuine 13/13 · frames 24/24 + exit 37/37 · settled 25/25+25/25 · AV-1 10/10 · driver
CHECKs 42 · composite c5dbc75d…/18011 B + capture d5ede9bb/29799 B + canvas 0da56e92/12082 B ·
supply goldens MATCH. Any deviation = stop #22/#26 grammar.

## 8. Stops

Carried v6 #22/#26 grammar + v7b §6 **30–33** (extended: "any S/G/**W**" → any S/G/W/**R0/H**
old side absent/duplicated at apply), PLUS: **34.** any deleted-symbol / linkage discovery
BEYOND the typed classes (H1-class allocator pair, H4-class input harness, R0) found mid-seat =
STOP — no in-seat discovery; the §5 probe exists precisely so this discovery happens here, not
there. **35.** §5 probe RED (any nm leak, any missing contract export, any binary that fails to
link) = STOP before battery; never substitute -fsyntax-only for it. **36.** H4 or R0 "fixed" by
laundering (extern "C" on a CIS/C++ def, casts at call sites, or reverting the pump to @old
sigs) = STOP — the typed side is decl-matches-definition only.

## 9. Open questions / honesty

(i) H1 makes `_mem_free` exported again — hg3 binaries never referenced the C name for free
(walk/trial free legs ride f7_safe_free); export present is era-@old-faithful, harmless,
probe-asserted. (ii) input_slices.sha256 committed content @old is a tracked-file drift the
step-(9) regen replaces — regen authority unchanged. (iii) rung-7 62/62 after R0 is a stop-3
binary receipt, not a parse claim (AGENTS §3: parse-green ≠ runtime-correct; battery earns the
rest). (iv) probe nm denylist regex is game-symbol-scoped; host libc/MSL undefs are expected.

ZERO-BUILD (plan checks `make -n --always-make` only; no compile/link/test run; stale-object nm
disclosed §4); submodule read-only (checkout untouched @8369a016f); era reads via git
show/archive outside repo; repo working tree otherwise untouched; own-path add exactly
docs/p3-repin-426-6.md; no -A, no amend, no push, no kanban; Scott Lowry identity; disc paths
never printed. Claims==stat: docs/p3-repin-426-6.md
