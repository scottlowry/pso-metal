# P3-REPIN-426-7 — v9 sheet: vi-branch harness retype (VH) + vi-slice re-pin (VP) + probe v2 (numbered extension of 426-6; v8 stays SOLE AUTHORITY for H1–H4/R0; 426-5 for W/S/G; 426-4 for bodies)

Numbered extension (recipe-versioning law) of docs/p3-repin-426-6.md (v8 — stop-1 §3 v9
mandate executor) and docs/p3-repin-426-6-seat-stop-1.md (THE stop datum). HEAD **88fd330**
(verified same-turn; HEAD drift vs 9c2bf21 = doc-only sibling lanes — `git diff --name-only
9c2bf21..88fd330` minus docs/ = **empty**, verified). Submodule READ-ONLY detached
@**8369a016f5f2ca900945c77e2c43a31989e13975** (verified same-turn; `git rev-parse --short HEAD`
= **8369a016f**, 9 chars, machine-checked this turn — VP1 must carry exactly that string).
13-file dirty v6 baseline + untracked build/ as found (stop-1 §4). **@new** = 8369a016f.
ZERO-BUILD lane: old-side python raw-count, era reads `git show`, probe v2 dry-run only
(`bash -n` + `DRYRUN=1 make -n` plan rc=0); no compile/link/test ever attempted. Disc paths
never printed; local_assets path-class only.

## 0. VERDICT (lead)

**SEAT-READY: YES.** All **12 v9 old sides byte-exact count==1 vs CURRENT tree same-turn**
(VH1, VH1a, VH2, VH2a, VH2b, VH3, VH3b, VH3c, VH3d, VP1, VP2-whole-file; python raw-count,
repo files READ-only). Every typed replacement cited to era file:line @8369a016f (§1).
Tree-wide same-class call-site audit: **14 call sites enumerated, all CLEAN-or-typed** (§2) —
plus the seat-blocking discovery §2-D1 (vi slice pin drift) resolved in-sheet by the VP re-pin,
whose 7/7 range windows were recomputed from `git show 8369a016f` this turn and MATCH. Probe
v2 §4: bash-3.2 `-n` rc=0, safe-expansion smoke GREEN under `/bin/bash` 3.2.57 `set -u`,
`DRYRUN=1` 6/6 legs plan rc=0. v7/v7b/v8 typed set STANDS UNCHANGED (stop-1 §3).

## 1. Era evidence @8369a016f (verbatim, `git show` same-turn)

`include/pso/system/ControllerInput.h`:
```
49:s32 test_pressed_buttons_packed(ControllerInputContext *pad, s32 mask);
52:s32 test_previous_buttons_packed(ControllerInputContext *pad, s32 mask);
```
`src/pso/system/ControllerInput.cpp` defs :680/:691 (sig lines byte-identical to header).
`include/pso/system/ControllerInputState.h`:
```
7:struct ControllerInputContext {
44:    ControllerInputContext controllers[4];
45:    ControllerInputContext keyboard;
```
(:45 = the type proof for input_test.cpp's 4c_color `&…keyboard` rows, §2-D.)
Re-pin windows (§3 VP2), same-turn `git show`: `src/pso/ui/TLogo.cpp` :37
`const char *logo_class_name = "TLogo";` / :56 `int is_logo_clear_flag_set(void) {  return logo_clear_flag; }`
/ :123-131 ctor EXACT / :135-197 run_task same lines, 6 drifted lines; `src/pso/ui/frontend/TAdVIConfigGC.cpp`
:88 / :178 / :211-221 (check_progressive_ready; body drifts @old :231 `(x == 0)` → @new :216 `!x` —
identical truth table, A3 era-zero answer preserved). New harness surface forced by the re-pin:
`include/pso/ui/frontend/TAdVIConfigGC.h:18 s32 is_answered();` (member — @new run_task :152 calls
`vi_config->is_answered()` where @old called free `is_vi_config_answered(vi_config)`) and
`include/pso/system/MainPhase.h:23 MAIN_PHASE_TRIAL_AGREEMENT = 10,` (@new run_task :194 names it;
@old literal `0xA` = same value).

## 2. Class audit — every site of the H4/forwarder class, tree-wide, machine grep (rg) same-turn

| site | type state | action |
|---|---|---|
| host/input/include/pso_input.h:69/:70 decls | `void *pad` @current tree | STANDS: v8 H4 retypes (count==1 proven at stop-1 §1) |
| host/input/include/pso_input.h:71 (4c_color) | already `ControllerInputContext *` (era ControllerInput.h:48) | no hunk |
| host/input/input_test.cpp:42/51/52/61/62/66 | `&controller_physical_port_bank.controllers[0]` / `&controller_input_state.controllers[0]` = ControllerInputContext* (CIS.h:44) | exact-type under H4, zero cast (v8 §2 audited) |
| host/input/input_test.cpp:43/53/54/111/114/117 (4c_color) | `&controller_input_state.keyboard` = ControllerInputContext* (CIS.h:45 — keyboard IS the struct type) | clean, no hunk |
| host/gx/vi_era_harness.h:49 forwarder DECL | `void *pad` — **untyped** | **VH1** |
| host/gx/vi_branch_driver.c:41 forwarder DEF | `void *pad` — **untyped** | **VH2** |
| host/gx/vi_branch_driver.c:43 forwarding call | forwards own `pad`; typed by VH2 → exact to H4 decl | no hunk |
| generated vi_era_slice.cpp call site (VP2 range 7, @new TAdVIConfigGC.cpp:216) | `&controller_physical_port_bank.controllers[0]` = ControllerInputContext* | exact after VH1 + re-pin |
| host/input/gen_input_pump.py:114/:117 emit lines | already @new typed sigs | no hunk (glue def/decl typed; leg 2 GREEN receipt) |
| host/input/input_slices.sha256:29/:32 committed @old `void *pad` rows | tracked drift artifact | v8 §6 step-9 pump regen replaces (stop-1 §1 pump-manifest receipt) |
| host/input/input_state.cpp | includes pso_input.h; ZERO pso_era_test_* calls (grep) | clean |
| host/bringup/f7_language.cpp:83-84 | decl-only zero-caller (v8 §1 audited non-site precedent) | no hunk |
| driver :16/:31-33 + docs mentions | comment text only | non-sites |

**D1 discovery (this audit's purpose — no surprise #34 at seat):** `vi_branch.mk:76` rule
`$(SLICE): … vi_era_harness.h` — **any** v9 edit of vi_era_harness.h forces vi-slice regen, and
`vi_slice_gen.py:25` hard-FATALs `decomp @ 8369a016f != pinned 6b38b5383` (mk:25 `DECOMP_SHA :=
6b38b5383`; also fatal on a fresh tree WITHOUT any v9 edit — `build/vi_branch/` today holds only
an empty `bin/`, no slice file, so leg 5 was ALWAYS structurally RED at @new pin; the stopped
lane never saw it because driver.c died first at :43). The gen's own docstring names the fix:
"re-verify slices then update vi_branch.mk + manifest — re-pinning the branch proofs must be an
explicit act." This sheet IS that act (VP1+VP2). Residual pin mentions audited no-hunk:
`vi_slice_gen.py:10/:20` (docstring default, always overridden by mk env), `run_vi.sh:28` (echo
string), gx_dl/menu/logo-lane comment cites (no gate — gx_dl.mk carries NO vi/slice reference,
grep this turn; stop-1 §3 "share vi_branch.mk" = include-regime only, not file surface).

## 3. Typed hunks (paste-ready; old side = current tree byte-exact count==1, §0)

```
VH1a host/gx/vi_era_harness.h:3-10
 3- * The generated slice TU (build/vi_branch/vi_era_slice.cpp, produced by
 4- * vi_slice_gen.py from pso-decomp @ 6b38b5383, sha-pinned per range) contains
 5- * REAL function bodies copied byte-verbatim:
 6- *   TLogo.cpp:36 (logo_class_name), :56 (is_logo_clear_flag_set),
 7- *   :123-131 (TLogo ctor), :135-197 (TLogo::run_task, state machine)
 8- *   TAdVIConfigGC.cpp:87 (logo_clear_flag = 1  — the W1 shipped-value fact),
 9- *   :192 (TAdVIConfigGC::disable_progressive_mode),
10- *   :226-236 (TLogo::check_progressive_ready — the W1 contract gate)
 3+ * The generated slice TU (build/vi_branch/vi_era_slice.cpp, produced by
 4+ * vi_slice_gen.py from pso-decomp @ 8369a016f, sha-pinned per range — v9
 5+ * re-pin 426-7 VP1/VP2) contains REAL function bodies copied byte-verbatim:
 6+ *   TLogo.cpp:37 (logo_class_name), :56 (is_logo_clear_flag_set),
 7+ *   :123-131 (TLogo ctor), :135-197 (TLogo::run_task, state machine)
 8+ *   TAdVIConfigGC.cpp:88 (logo_clear_flag = 1  — the W1 shipped-value fact),
 9+ *   :178 (TAdVIConfigGC::disable_progressive_mode),
10+ *   :211-221 (TLogo::check_progressive_ready — the W1 contract gate)

VH1 host/gx/vi_era_harness.h:49
49- s32 test_previous_buttons_packed(void *pad, s32 mask);
49+ s32 test_previous_buttons_packed(ControllerInputContext *pad, s32 mask); /* VH1 (v9, stop-1 §3): era @8369a016f ControllerInput.h:52 — H4-class void* tightened (LB-6 decl matches def, def = VH2); type visible via :48 pso_input.h:14 → ControllerInputState.h:7 */

VH3 host/gx/vi_era_harness.h:66-70
66- struct TAdVIConfigGC {
67-     TAdVIConfigGC(TObject *parent);
68-     static void disable_progressive_mode();
69-     u32 m_48;                /* TAdVIConfigGC.h:18 — set by set_field48_clear_global */
70- };
66+ struct TAdVIConfigGC {
67+     TAdVIConfigGC(TObject *parent);
68+     static void disable_progressive_mode();
69+     s32 is_answered();       /* VH3 (v9): era @new TAdVIConfigGC.h:18 member — re-pinned run_task :152 calls vi_config->is_answered(); harness precedent ladder3_harness.h:145 */
70+     u32 m_48;                /* @old TAdVIConfigGC.h:18; @new renamed twin :15 u32 answered (v9 re-pin) */
71+ };

VH3d host/gx/vi_era_harness.h:92-96
92- /* Remaining extern "C" helpers referenced by the verbatim run_task slice —
93-  * defined as counting stubs in vi_branch_driver.c (host-truth values; none
94-  * is on the asserted state-0 frame-1 path except via the branch under test). */
95- extern "C" {
96- s32 is_vi_config_answered(void *p);          /* TLogo.h:42 / TLogo.cpp:57    */
92+ /* Extern "C" helpers referenced by the era-@old run_task slice text — VH3d
93+  * (v9): after the @8369a016f re-pin the slice calls vi_config->is_answered()
94+  * (member, VH3); is_vi_config_answered keeps ZERO callers — link-silent
95+  * carrier kept (f7_language decl-only precedent; deleting at seat would be a
96+  * fresh discovery class = stop #34, refused). */
97+ extern "C" {
98+ s32 is_vi_config_answered(void *p);          /* @old TLogo.h:42 / TLogo.cpp:57 — zero callers @new */

VH3c host/gx/vi_era_harness.h:102
102- void request_main_phase(int phase);          /* state-7 exit, out of scope   */
102+ void request_main_phase(int phase);          /* state-7 exit, out of scope   */
103+ enum { MAIN_PHASE_TRIAL_AGREEMENT = 10 };    /* VH3c (v9): era @new MainPhase.h:23 = 10 — re-pinned run_task :194 names it (@old literal 0xA, same value) */

VH2a host/gx/vi_branch_driver.c:4-9
 4-  * Drives the VERBATIM decomp slices (generated vi_era_slice.cpp @ 6b38b5383):
 5-  *   TLogo::check_progressive_ready  (TAdVIConfigGC.cpp:226-236)  — the gate
 6-  *   TAdVIConfigGC::disable_progressive_mode (:192)               — the action
 7-  *   logo_clear_flag = 1 (TAdVIConfigGC.cpp:87)                   — shipped W1 fact
 8-  *   TLogo ctor (:123-131) + TLogo::run_task (:135-197)           — the frame-1 consumer
 9-  *   is_logo_clear_flag_set (:56) + logo_class_name (:36)
 4+  * Drives the VERBATIM decomp slices (generated vi_era_slice.cpp @ 8369a016f,
 5+  * v9 re-pin 426-7 VP1/VP2):
 6+  *   TLogo::check_progressive_ready  (TAdVIConfigGC.cpp:211-221)  — the gate
 7+  *   TAdVIConfigGC::disable_progressive_mode (:178)               — the action
 8+  *   logo_clear_flag = 1 (TAdVIConfigGC.cpp:88)                   — shipped W1 fact
 9+  *   TLogo ctor (:123-131) + TLogo::run_task (:135-197)           — the frame-1 consumer
10+  *   is_logo_clear_flag_set (:56) + logo_class_name (:37)

VH2b host/gx/vi_branch_driver.c:15
15-  *   DTV=1 + prog=0  -> era second gate (:231) still returns 0 with zero pad
15+  *   DTV=1 + prog=0  -> era second gate (:216 @new; :231 @old) still returns 0 with zero pad

VH2 host/gx/vi_branch_driver.c:41
41- s32 test_previous_buttons_packed(void *pad, s32 mask) {
41+ s32 test_previous_buttons_packed(ControllerInputContext *pad, s32 mask) {  /* VH2 (v9, stop-1 §3): era @8369a016f ControllerInput.h:52 — :43 forwards typed pad to H4-typed pso_era_test_previous_buttons_packed (def ControllerInput.cpp:691 via pump), zero casts (stop #36 honored) */

VH3b host/gx/vi_branch_driver.c:53
53- TAdVIConfigGC::TAdVIConfigGC(TObject *parent) { (void)parent; g_ctor_viconfig++; m_48 = 0; }
53+ TAdVIConfigGC::TAdVIConfigGC(TObject *parent) { (void)parent; g_ctor_viconfig++; m_48 = 0; }
54+ s32 TAdVIConfigGC::is_answered() { return 0; } /* VH3b (v9): era TAdVIConfigGC.h:18 member — stub posture "dialog stays open" = same truth as the @old free-stub it replaces at the call site (A3) */

VP1 host/gx/vi_branch.mk:25
25- DECOMP_SHA  := 6b38b5383
25+ DECOMP_SHA  := 8369a016f

VP2 host/gx/vi_slice_manifest.txt — WHOLE-FILE REPLACE (11 lines; every window recomputed from
`git show 8369a016f:<path>` bytes this turn, 7/7 MATCH; EXACT rows keep sha, shifted lines
re-derived, drifted rows carry @new-text sha):
```
# pso-metal P2-AB verbatim era-slice manifest — pin pso-decomp @ 8369a016f (v9 re-pin 426-7 VP2).
# Columns: <src-relative-path> <start-line> <end-line> <sha256-of-exact-range>
# Extracted in order into one generated TU (vi_slice_gen.py). Any decomp
# drift in these ranges FAILS the build — the branch proof re-pins explicitly.
src/pso/ui/TLogo.cpp 37 37 99d995bef6d0e3e0d8273545856881819c94f22d65504f171a4d0160f0de220c
src/pso/ui/TLogo.cpp 56 56 0948b10c5ee95e0344d841a3d73b3d1074397d42fb3e35542c2ae4c02143dbb7
src/pso/ui/TLogo.cpp 123 131 b8823af14df48954708f97058b2fdeac0da7a690e36ae077aa036b5e8ca2ac31
src/pso/ui/TLogo.cpp 135 197 4e268358e2030e56c7e4f5d865dba77d1d4da4d3decfb97c0831a6ccc07c37ae
src/pso/ui/frontend/TAdVIConfigGC.cpp 88 88 c7db818d37eedefdb75cbeee799b4c80e5aad6255a19e441e11d81dc61640381
src/pso/ui/frontend/TAdVIConfigGC.cpp 178 178 f1b4ea3b3cfd8bbc3836271cf427923b3704cf48b4d52be1929bbdc94662d13f
src/pso/ui/frontend/TAdVIConfigGC.cpp 211 221 3218b579ffd1d174477b47de5d3f57c1e4363069846455cd730de331081326ac
```

## 4. Probe v2 — REPLACES v8 §5 as the seat gate (both errata folded)

Erratum #1 (bash 3.2.57, macOS default): `make "${M[@]}"` with empty `M=()` under `set -u`
aborts "M[@]: unbound variable" — fixed by safe expansion `make ${M[@]+"${M[@]}"}` (smoke-tested
this turn under /bin/bash 3.2.57). Erratum #2 (stop-1 §2 receipt + §4/link-set law): the v8 §5
loop asserted `ladder7_test` carries ` T __Z25is_palette_texture_formati` — FALSE: the R0-def TU
`gen/ladder6_tex_consumer.o` is NOT in ladder7_test's link set (bringup.mk:426-431: crt0/osinit/
osalloc_era/dvd_shim/move_data_glue/ladder7_runframe_glue/ladder7_seam/ladder8_s18_glue/
INPUT_OBJS/ladder7_test.o); §4's own nm evidence cites ladder6_tex_consumer.o, never ladder7.
Re-derived from mk link sets: ladder6_test carries it (bringup.mk:383 — stop-1 nm receipt
proves), gx_logo + gx_logo_av1 carry it via BRINGOBJS (gx_dl.mk:79 `$(BRINGUB)/gen/
ladder6_tex_consumer.o`; derivable, unexecuted — gxdl4 leg never ran at stop). Assert DROPPED
for ladder7_test. Addition (teeth for VH): both vi binaries must carry ` T
__Z28test_previous_buttons_packedP22ControllerInputContexti` (driver def, VH2) + ` T
__Z36pso_era_test_previous_buttons_packedP22ControllerInputContexti` (glue def, INPUT_OBJS link).

```bash
#!/usr/bin/env bash
# P3-REPIN-426-7 v9 linked probe (replaces 426-6 §5): compile+link ALL lane binaries, run NONE.
# Erratum fixes: (1) bash-3.2 safe array expansion; (2) export asserts re-derived per link set.
set -euo pipefail
cd "${PROBE_REPO:-$(git -C "$(dirname "$0")" rev-parse --show-toplevel)}"
REPO=$PWD; M=(); [ "${DRYRUN:-0}" = 1 ] && M=(-n --always-make)
run(){ local t="$1"; shift; echo "PROBE: $t"; make ${M[@]+"${M[@]}"} "$@"; }
run bringup  -C host/bringup -f bringup.mk all
run input    -C host/input   -f input.mk all
run linkgate -C host/link    -f link.mk all "D=$REPO/external/pso-decomp"
run gxwindow -C host/gx      -f gx_window.mk all
run vivs     -C host/gx      -f vi_branch.mk all
run gxdl4    -f host/gx/dl/gx_dl.mk all "$REPO/build/gxdl/bin/gx_logo" \
             "$REPO/build/gxdl/bin/gx_logo_av1" "$REPO/build/gxdl/bin/gx_menu"
[ "${DRYRUN:-0}" = 1 ] && { echo "PROBE DRYRUN rc=0 (targets planned, none built)"; exit 0; }
B=$REPO/build; LEAK=0
for x in "$B"/bringup/bin/* "$B"/input/bin/* "$B"/gxdl/bin/* "$B"/gxwindow/bin/* \
         "$B"/vi_branch/bin/* "$REPO"/host/link/out/pso_first_link; do
  [ -f "$x" ] || continue
  nm -u "$x" | grep -E 'pso_era_|mem_alloc|mem_free|is_palette_texture_format|ControllerInputContext|xmalloc|xfree|sys_alloc' \
    && { echo "LEAK: $x"; LEAK=1; } || true
done
[ "$LEAK" = 0 ] || { echo "PROBE RED: undefined game symbols at link"; exit 1; }
for x in "$B"/bringup/bin/hg3_walk_test "$B"/bringup/bin/hg3_trial_test; do
  nm "$x" | grep -q ' T _mem_alloc$'; nm "$x" | grep -q ' T _mem_free$'; done
nm "$B/input/bin/input_test" | grep -q ' T __Z35pso_era_test_pressed_buttons_packedP22ControllerInputContexti'
# R0 export: ONLY binaries whose link set carries gen/ladder6_tex_consumer.o
# (bringup.mk:383 ladder6_test; gx_dl.mk:79 BRINGOBJS -> gx_logo + gx_logo_av1).
# ladder7_test link set (bringup.mk:426-431) does NOT carry it — assert dropped (erratum #2).
for x in "$B/bringup/bin/ladder6_test" "$B/gxdl/bin/gx_logo" "$B/gxdl/bin/gx_logo_av1"; do
  nm "$x" | grep -q ' T __Z25is_palette_texture_formati'; done
# VH class exports (both vi binaries): driver forwarder def + glue era def (INPUT_OBJS link).
for x in "$B/vi_branch/bin/vi_branch" "$B/vi_branch/bin/vi_branch_flagdtv"; do
  nm "$x" | grep -q ' T __Z28test_previous_buttons_packedP22ControllerInputContexti'
  nm "$x" | grep -q ' T __Z36pso_era_test_previous_buttons_packedP22ControllerInputContexti'; done
echo "PROBE GREEN: lane binaries linked; H1/H2/H3 C-name exports, H4+VH mangled defs, R0 s32 def all present; zero leaks"
```

**Dry-run receipts (this lane, DRYRUN=1 = plan-only):** `/bin/bash -n` rc=0 (bash 3.2.57);
`DRYRUN=1` run rc=0, 6/6 PROBE legs emitted, `make -n --always-make` plan across 6 mk
invocations — no compiler/linker ever invoked. link.mk `D=` override disclosure carried v8 §5.

## 5. Merge order — v9 rides the SAME combined batch (426-6 §6, no renumber)

Insert after v8 §6 step (8) (S5 mk rows + H4 pso_input.h): **(8b) VH1a → VH1 → VH3 → VH3d →
VH3c** (vi_era_harness.h, disjoint regions, top-down within file) then **VH2a → VH2b → VH2 →
VH3b** (vi_branch_driver.c) then **VP1** (vi_branch.mk:25) then **VP2** (vi_slice_manifest.txt
whole-file) — all before step (9) REGEN; probe leg 5's slice rule then regenerates
vi_era_slice.cpp from the @new checkout at re-pinned windows (mk-rule, not one of the 9 regen
generators). **(8c)** v8 §6's probe step uses the §4 v9 script (paste-ready here; seat
materializes as `docs/p3-repin-426-7-linked-probe.sh`, own-path add in the batch commit),
replacing `docs/p3-repin-426-6-linked-probe.sh` — v8 §5 script is SUPERSEDED, never pasted.
Batch file surface: v8 §6 list PLUS modified vi_era_harness.h, vi_branch_driver.c,
vi_branch.mk, vi_slice_manifest.txt + new docs/p3-repin-426-7-linked-probe.sh. Battery meter,
stops 30–36 grammar, regen receipts, waiver trio: all carried from v8 §7/§8/§1 VERBATIM (no new
legs; VH class proven at link only when §4 probe goes GREEN at seat). Events: target 1, cap 3
(v6 rule).

## 6. Honesty / open questions

(i) VH3c enum mirrors era value 10; run_task :194 calls `request_main_phase(int)` — enum→int
promotion, no layout claim. (ii) `is_vi_config_answered` decl+def kept with ZERO callers after
re-pin (VH3d) — deletion refused as fresh in-seat discovery class. (iii) probe's vi-assert
mangled names derived from the proven `__Z35…P22ControllerInputContexti` pattern + Itanium
lengths (28/36 chars); the gate can fail — that's teeth, not decoration. (iv) stop-1 §3 "menu/
frames/run_dl legs share vi_branch.mk" — machine check this turn: gx_dl.mk has NO vi/slice/
DECOMP_SHA reference; only host/gx/run_vi.sh drives vi_branch.mk. (v8 §4 "21 binaries" count
carried as-is; §4 v9 echo made count-free to avoid restating an unverified total.) (v) this
lane touched NOTHING in the repo except this doc; submodule checkout untouched @8369a016f.

ZERO-BUILD (era reads `git show`; probe v2 verified by `bash -n` + `DRYRUN=1 make -n` plan
only; no nm used — build/vi_branch holds no binaries); own-path add exactly
docs/p3-repin-426-7.md; no -A, no amend, no push, no kanban; Scott Lowry identity; disc paths
never printed; local_assets path-class only. Claims==stat: docs/p3-repin-426-7.md
