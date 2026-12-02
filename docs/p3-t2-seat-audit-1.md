# P3-T2-SEAT-AUDIT-1 — independent claims audit of the T2 seat commit 305c9e4

**Scope:** `305c9e4` (P3-T2-SEAT-1), audited against committed state at HEAD `0eeaa9d` (T2
commit is ancestor of HEAD; zero host/bringup commits between 305c9e4 and HEAD —
`git log --oneline 305c9e4..HEAD -- host/bringup/` EMPTY — so HEAD committed reads == 305c9e4
committed state). ZERO-BUILD (grep/log/diff only; no run.sh, no binaries). No working-tree
host/ reads (T3 seat live) — all reads via `git show HEAD:path` / `git grep HEAD -- host/`.

**Method:** `git show 305c9e4` (message + stat + diff), `git diff 305c9e4~1 305c9e4` (empty
test-vector check), `git grep -c/-n` at HEAD (host/ only), waiver-sha256 + gitlink ls-tree
comparisons at both parents, submodule era-def reads (read-only, `external/pso-decomp`).

---

## Row 1 — claims==stat (message says 5 files)

Message: `Claims==stat: host/bringup/gen_ladder9_trial.py host/bringup/include/ladder9_trial_prelude.h
host/bringup/include/ladder7_run_prelude.h host/bringup/hg3_trial_seam.cpp host/bringup/bringup.mk (5 files).`

`git show 305c9e4 --stat`:
- host/bringup/bringup.mk | 5 +-
- host/bringup/gen_ladder9_trial.py | 79 +++
- host/bringup/hg3_trial_seam.cpp | 93 +++
- host/bringup/include/ladder7_run_prelude.h | 3 +-
- host/bringup/include/ladder9_trial_prelude.h | 33 +++
- `5 files changed, 209 insertions(+), 4 deletions(-)`

Same 5-file set, same order-independent set, zero sibling files. **PASS.**

## Row 2 — factual claims vs live HEAD

| # | Claim (message) | Live truth @HEAD (0eeaa9d) | Verdict |
|---|---|---|---|
| 2a | `g9_t2_inner` present (H3a silent counters) | `int g9_t2_inner[8];` hg3_trial_seam.cpp:48 (plus `g9_t2_prs_rc`:49, `g9_t2_row_fire[4]`:50, `g9_title_bound`:51, `g9_title_fmt[21]`:52); uses at :161-162; prelude mention ladder9_trial_prelude.h:162 | **PASS** |
| 2b | `load_streamed_prs_texture` decl+def counts | decl 1 (ladder9_trial_prelude.h:156, `s32 load_streamed_prs_texture(const char *name, NJS_TEXLIST *texlist);`), def 1 (hg3_trial_seam.cpp:169) | **PASS** |
| 2c | `title_scene_instance` def exactly 1 in whole tree (git grep -c at HEAD -- host/) | Raw `git grep -c title_scene_instance HEAD -- host/` = `gen_ladder9_trial.py:4` (lines :161 assignment string, :442 guard-list entry, :461 comment, :462 emit), 0 elsewhere. The def string `TTitleScene *title_scene_instance;` appears 2x in the gen script — once as the era-source guard (count==1 check) and once as the emit body — and is emitted exactly ONCE at build time into the glue (build artifact, not committed). No committed file defines it; T3 has not landed (dedup law first-lander-wins). Message claim "EV-4 title_scene_instance def T2-owns" is satisfied. Caveat: the raw grep -c does NOT read 1 — by design the def string lives in the guard+emit pair (presheet §9.2 pre-typed exactly this). **PASS with disclosure** |
| 2d | `ld:lobby.init_title_scene` seam count 1 | grep at HEAD: seam :146 exactly 1 (`g9_note("ld:lobby.init_title_scene")` inside `p9_slot_ld_23`, replacing the `P9_LD(23,...)` macro; no macro duplication — `P9_LD(23)` line gone, `P9_RL(23)` kept at :145). Test file carries the note in vectors :118/:395 (expected, not the seam) | **PASS** |
| 2e | test vectors `:118/:395` byte-identical vs 305c9e4~1 | `git diff 305c9e4~1 305c9e4 -- host/bringup/hg3_trial_test.cpp` EMPTY (`wc -l` = 0); lines :118/:395 carry the note string | **PASS** |
| 2f | `TLobby::reset_counter` decl+def present | decl ladder7_run_prelude.h:146-147 (`static void reset_counter();` in the `TLobby` struct), def hg3_trial_seam.cpp:162 (`void TLobby::reset_counter(void) { g9_t2_inner[6]++; }`) | **PASS** (message cites "ladder7 :146" — the struct line; the decl itself sits on :147 — off-by-one nit only, substance exact) |
| 2g | mk pair added once | bringup.mk diff: exactly one added line — `$(GEN)/prs_glue.o $(OUT)/prs_support.o \` (in the `$(BIN)/hg3_trial_test` link line), 2 objects, 1 line | **PASS** |
| 2h | mkfix substitution one-for-one (net-zero line drift in comment region) | bringup.mk comment region :65-66: old 2 lines → new 2 lines (`(2924` / `... over 1549 RUNTIME-WAIVE types + keep-flags) is force-included`), net drift 0, exact wording matches card 58816c2 §3 (lines 65-66 only, 2→2) | **PASS** |
| 2i | EV-2 bare call in gen | gen_ladder9_trial.py:162 — `"    update_menu_cursor();"` (bare call, no `TLobby::` prefix) inside the H1b keep-slice; EV-2 retype as typed | **PASS** |
| 2j | zero pin/waiver/gitlink moves (8369a016f, 93f0e5fa) | gitlink `external/pso-decomp` = 8369a016f5f2ca900945c77e2c43a31989e13975 at both 305c9e4~1 and 305c9e4 (unchanged); `build/waivers/pso_assert_waivers.h` sha256 = 93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0 at both (unchanged) | **PASS** |

## Row 3 — deviation honesty

**3a. LP64 NJS structs.** Message: "LP64 NJS_TEXNAME/TEXLIST local defs per F7 D-F7-2 precedent —
era NinjaTypes.h LAYOUT_ASSERTs parse red in hg3 TUs, disclosed deviation".
Code (ladder9_trial_prelude.h:146-147):
`struct NJS_TEXNAME { char *filename; u32 attr; union { u32 texaddr; u32 texture; u32 global_index; }; };`
`struct NJS_TEXLIST { NJS_TEXNAME *textures; u32 nbTexture; };`
Prelude comment cites era GinjaMaterialState.h:48 (NJS_TEXNAME) + era NinjaTypes.h @8369a016f:14-17
(NJS_TEXLIST), "field names/order era-true".
Submodule era reads (read-only, external/pso-decomp): era NJS_TEXNAME = `{ char *filename; u32 attr; union { uaddr texaddr; GinjaTextureState *texture; u32 global_index; }; }` (ILP32: uaddr=4B); era NJS_TEXLIST = `{ NJS_TEXNAME *textures; u32 nbTexture; }`.
Host carrier = F7 D-F7-2 precedent pattern (f7_seat.h: `struct F7TexName { char *filename; u32 attr; u32 texaddr; };` / `struct F7TexList { F7TexName *textures; s32 nbTexture; };` — filename stays char*, everything else 4B). Host union collapsed to u32 x3 vs era's pointer-bearing union — consistent with the F7 precedent and the prelude comment ("LP64: filename stays char*"). The message's deviation wording ("local defs per F7 D-F7-2 precedent ... disclosed deviation") matches the code exactly. **PASS.**

**3b. Walk-line seat fix.** Message: "SEAT FINDING disclosed: §9.1 walk-line size-word bug (read
magic at off; landed law frames_walk_gvm :273-275 = GVRT magic check + size at off+4, advance
sz+8) — corrected at seat, fail-loud chunk desync added."
Code (hg3_trial_seam.cpp:210-216):
`if (off + 0x10 > n || memcmp(b + off, "GVRT", 4)) { fprintf(stderr, "trial: GX_TITLE_GVM chunk-stream desync at 0x%lX\n", off); free(b); exit(2); }`
then `off += (b[off+4] | (b[off+5] << 8) | (b[off+6] << 16) | ((unsigned long)b[off+7] << 24)) + 8;`
— GVRT magic check AT off BEFORE size word; size word AT off+4; advance sz+8; fail-loud exit(2). Matches the disclosure. (Note: the message cites `frames_walk_gvm :273-275` for the check; the landed law is at :269-271 with the size word at :273-275 and the advance at :303 — substance accurate, line-citation slightly off; the seam comment itself correctly cites :269-271.) **PASS.**

## Row 4 — meter re-cert

Message: "hg3_trial 63/63 (label 64 UNMOVED, zero CHECK adds)".
`git grep -c "CHECK(" HEAD -- host/bringup/hg3_trial_test.cpp` = **64** — includes the `#define CHECK(cond, ...)` macro-definition line (:28), so **63 real CHECK invocations** (label 64 = grep count; truth 63 = invocations). 305c9e4~1→305c9e4 diff for hg3_trial_test.cpp is EMPTY — **zero CHECK adds** (and zero line changes). **PASS.**

Battery figures (run.sh rc=0, BRINGUP GREEN 15, E2-synth receipts, preview subjects, fnv match,
walk-end == file end) are not re-verifiable from committed state alone (no builds — seat lane owns
the battery). Claims marked here as PASS are the committed/grep-verifiable subset only.

## Bottom line

**T2-CLAIMS-VERIFIED.**

Every grep/diff-verifiable row passes. Disclosure caveat (not a defect): the raw
`git grep -c title_scene_instance HEAD -- host/` returns 4 lines in gen_ladder9_trial.py (assignment
string, guard-list entry, comment, emit) — the emitted def is exactly one, by design (guard+emit
pair), and no other committed file defines the symbol. Minor nits on record: (i) message cites
"ladder7 :146" for the reset_counter decl (struct line; decl sits on :147); (ii) message cites
`frames_walk_gvm :273-275` for the GVRT check (landed at :269-271; size word at :273-275, advance
at :303). Both are citation-accuracy nits, not substance. Zero defects found.

**Not audited here (out of scope, seat lane owns the battery):** run.sh rc=0 / BRINGUP GREEN 15 /
hg3_trial 63/63 live run / E2-synth receipts / preview subjects / fnv two-source match / walk-end
receipts — unverifiable without building; no builds performed.

**Discipline:** zero builds; no working-tree host/ reads (git show HEAD: only); sibling docs
untouched; explicit-pathspec own-path add; no -A, no amend, no push; gitlink 8369a016f untouched;
no kanban; no staged content left.
