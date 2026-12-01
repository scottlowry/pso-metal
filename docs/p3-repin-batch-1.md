# P3-REPIN-BATCH-1 — diff-ready re-pin spec: era pin 6b38b53837 → tip 107f6233c

Zero-build pre-author of the 7 blockers in docs/p3-repin-424-1.md. All own-path
facts read at HEAD `861ac55` via `git show HEAD:<file>` same-turn; all tip facts via
`git show 107f6233c:<path>` / `git grep 107f6233c` (submodule checkout untouched,
detached clean @6b38b53837; zero builds, zero launches, disc paths never printed).
Build-lane recipe + STOP list at §8. Card t_repinprep.

## 0. Census deltas found while pre-authoring (add to the batch scope)

- **C-a (missed by 424-1): `src/pso/unk/TLobby_803DE778.cpp` is DELETED at tip** —
  it was not in the 44-input table. `move_data` + `copy_u16_array` live at
  `src/pso/system/MemoryMove.cpp:8` / `:15` (def lines quoted this turn;
  move_data sig + `memmove(dst, src, n);` body line verbatim-identical to pin).
  Consumers: bringup.mk:19,120,123-134; link.mk:67; ladder7_run_prelude.h:98.
- **C-b (missed): `find_gvrt_texture_chunk` SIG changed at tip** —
  `src/pso/system/MatrixStack.cpp:159` `u32 *find_gvrt_texture_chunk(GvrTextureDesc
  *desc, u32 *out_id, u32 *data) {` (pin: `TLobby *lobby` first param; body
  `move_data(desc, p + 2, 8);`). ladder4 awk anchor bringup.mk:250 + body guard
  :252 FAIL at tip — pre-fixed in §5.1.
- **C-c (correction to 424-1 §2a(3)): the census rename `pso_prs_window_base →
  prs_output_window` is NOT viable verbatim.** tip prs.h:24
  `u8 prs_output_window[0x17FF] AT_ADDRESS(0x80001800);` is a C++ tentative
  DEFINITION (array) in every TU including prs.h — collides (same-name
  type-mismatched duplicate def) with a host `u8 *prs_output_window` def in
  crt0.c. §1 gives the workable primary (no rename) + the census-literal
  fallback. `AT_ADDRESS` = `#define AT_ADDRESS(addr) : (addr)` (types.h:61,
  UNCHANGED pin→tip) — MWCC colon-declarator, hard syntax error under clang;
  neutralization precedent: compat/dialect/pso_dialect_compat.h:26-27,
  waiver-header types.h-claim mechanism (build/gen_waivers.py docstring).
- **C-d: `TQuestVmDownLoadServer::is_ready()` has NO def at tip** (git grep: only
  `TMessageWindowController::is_ready()` CALL sites at
  src/pso/quest/TQuestVmDownLoadServer.cpp:587/1060/1114). ladder7's "lobby"
  slice has no 1:1 tip successor — seat decision (§5.2).
- **C-e: waiver site-drift figures in 424-1 don't reproduce with raw methods**:
  measured this turn — sorted site-text diff `include src` = **244** `<`/`>`
  lines (49×2 would be 98); unique-name set diff = **222** lines; raw per-file
  `git grep -c` diff nonzero (path renames read as del+add). Census's 49 /
  0-site-count-diff used gen_waivers' own extraction (macro-indirect + joined
  continuations). Seat must reconcile with the generator's scan at tip, §4.

## 1. Blocker 1 — prs_glue guard rewrite (bringup.mk, link.mk, glue header)

Tip facts verified this turn: prs.cpp `0x80001800` count **0**, `prs_output_window`
count **1** (single hit `49:    window = prs_output_window;`); prs.h
`AT_ADDRESS(0x80001800)` count **1**; prs.cpp includes `"pso/system/prs.h"` (line 4).

**host/bringup/bringup.mk:80-87** — OLD (verbatim at HEAD):
```
	@n=$$(grep -c '0x80001800' $(PRS_SRC)); \
	 [ "$$n" = 1 ] || { echo "GUARD: $(PRS_SRC) has $$n window literals (expected exactly 1) — stop"; exit 1; }
	@sed 's/0x80001800/pso_prs_window_base/' $(PRS_SRC) > $@
	@sed 's/pso_prs_window_base/0x80001800/' $@ > $@.roundtrip
	@diff -q $@.roundtrip $(PRS_SRC) >/dev/null || \
	  { echo "GUARD: glue copy drifted beyond the single window literal"; rm -f $@; exit 1; }
	@rm -f $@.roundtrip
	@echo "gen: prs_glue.cpp (era prs.cpp + 1 window-literal rebase, guarded)"
```
NEW:
```
	@n=$$(grep -c 'prs_output_window' $(PRS_SRC)); \
	 [ "$$n" = 1 ] || { echo "GUARD: $(PRS_SRC) has $$n prs_output_window refs (expected exactly 1) — stop"; exit 1; }; \
	 l=$$(grep -c '0x80001800' $(PRS_SRC)); \
	 [ "$$l" = 0 ] || { echo "GUARD: $(PRS_SRC) window literal returned ($$l) — stop"; exit 1; }; \
	 a=$$(grep -c 'AT_ADDRESS(0x80001800)' $(DECOMP_ROOT)/include/pso/system/prs.h); \
	 [ "$$a" = 1 ] || { echo "GUARD: prs.h AT_ADDRESS anchor count $$a (want 1) — stop"; exit 1; }
	@cp $(PRS_SRC) $@
	@diff -q $@ $(PRS_SRC) >/dev/null || \
	  { echo "GUARD: prs_glue.cpp not era-verbatim — stop"; rm -f $@; exit 1; }
	@echo "gen: prs_glue.cpp (era prs.cpp VERBATIM — tip names the window symbol; D3 sed retired)"
```
Comment block :74-78 (D3 text) — append one line:
`# REPIN-1: at tip 107f6233c the literal is gone; sed identity -> cp.`

**host/link/link.mk:57-60** — OLD:
```
$(GEN)/prs_glue.cpp: $(D)/src/pso/system/prs.cpp | $(GEN)
	@n=$$(grep -c '0x80001800' $<); [ "$$n" = 1 ] || { echo "GUARD: $$n window literals"; exit 1; }
	@sed 's/0x80001800/pso_prs_window_base/' $< > $@
	@sed 's/pso_prs_window_base/0x80001800/' $@ > $@.rt; diff -q $@.rt $< >/dev/null || { echo GUARD: drift; exit 1; }; rm -f $@.rt
```
NEW:
```
$(GEN)/prs_glue.cpp: $(D)/src/pso/system/prs.cpp | $(GEN)
	@n=$$(grep -c 'prs_output_window' $<); [ "$$n" = 1 ] || { echo "GUARD: $$n prs_output_window refs"; exit 1; }
	@l=$$(grep -c '0x80001800' $<); [ "$$l" = 0 ] || { echo "GUARD: literal returned"; exit 1; }
	@cp $< $@; diff -q $@ $< >/dev/null || { echo GUARD: drift; exit 1; }
```

**host/bringup/include/prs_window_glue.h** — NEW full content (PRIMARY, C-c):
```
/* era-window glue: force-included into the generated prs_glue copy of the
 * decomp's prs.cpp (bringup.mk deviation D3; REPIN-1: era source references
 * prs_output_window directly, declared pso/system/prs.h:24). Claim types.h
 * behind its guard, then neutralize the MWCC AT_ADDRESS colon-declarator
 * (types.h:61) so prs.h's array lands as a host BSS tentative def. */
#ifndef PSO_PRS_WINDOW_GLUE_H
#define PSO_PRS_WINDOW_GLUE_H
#include "types.h"
#undef AT_ADDRESS
#define AT_ADDRESS(addr) /* REPIN-1: address pin dropped host-side (compat/dialect precedent) */
#include "../pso_bringup.h"
#endif
```
Consequence (seat-verify): prs_glue.o owns a BSS `prs_output_window[0x17FF]`;
crt0/pso_bringup.h/golden/boot_slice KEEP `pso_prs_window_base` UN-renamed (arena
substrate + golden CHECK :67 still pass — they're independent symbols now;
nothing else reads the window via g2h — verified this turn: no host consumer).

**FALLBACK (census-literal rename)** — every site naming `pso_prs_window_base`
at HEAD (git grep HEAD, this turn): crt0.c:18,107 · pso_bringup.h:27 ·
prs_golden_test.cpp:67 · boot_slice.cpp:46 · bringup.mk:82-83 · link.mk:59-60 ·
docs/p2-bringup-1.md:93 · docs/p3-repin-424-1.md:69. Requires a shadow
`pso/system/prs.h` shim under host/bringup/include (-I order already wins) —
NOT recommended (hand-dup of era header). Receipt docs = errata rows only.

## 2–3. Blockers 2/3 — input_slices.sha256 ERA rows

New tip shas computed THIS turn (`git show 107f6233c:<path> | shasum -a 256`;
pin-side recomputation byte-matched all 4 manifest rows first):

**host/input/input_slices.sha256:1-5** — OLD lines (HEAD):
```
# P2-RDPREP input slice manifest — pin 6b38b53837 (era shas + slice shas)
ERA f84360c2afc54813e0f19de37e71a7e6aaa8975588d2472bdf9e9ae21523d789  src/pso/system/ControllerInput.cpp
ERA dd2671f5c7e9e633754e30cfda775fd3545292feddf677999c30aa1cdc482f3a  src/pso/render/ChunkMaterialState.cpp
ERA 3313cdb3b077bce1792c0769d62ec3babd169dfba5622fb296bcdec5a1ca6e09  src/pso/ui/keyboard/KeyboardKeyState.cpp
ERA 9528f5aaf081ba209cb4a39dbba484ae8b87da3f4cf3f393ea076e1aa46a930a  src/pso/object/base/TObjChara.cpp
```
NEW lines:
```
# P3-REPIN input slice manifest — tip 107f6233c (era shas + slice shas)
ERA fcca3ab27c90e061e39e86129981fb2d6309d75ed8f91ec23f879940606bfdd7  src/pso/system/ControllerInput.cpp
ERA 66b2376c2a829ab7351967873c25e35c21b76d61ce662181738e4708fa241e1c  src/pso/render/ChunkMaterialState.cpp
ERA 476201d020b388f7b47f3468646784d7e6d1c058419c83cd16f9f3f423c81d69  src/pso/ui/keyboard/KeyboardKeyState.cpp
ERA 2821c8581cdf994eaee078b7290f0bb9145e3583eb6190c00f9af68c72ff73a0  src/pso/object/base/TObjChara.cpp
```
`build/input/gen/input_slices.sha256` is UNTRACKED generator output
(input.mk:46-47 — gen_input_pump.py writes it each run): no edit; it re-emits at
the regen build event. The ~61 SLICE rows re-extract then — **their pin shas are
NOT pre-writable zero-build** (content = generator emit), §7.

## 4. Blocker 4 — waiver header d4382fcd — **BUILD-EVENT item, no fake output**

Current authority verified this turn: `host/bringup/waiver-header.sha256` =
`d4382fcd0659357f283e675726c1076338e909550c067513459280025e9f0eee`; header
consumed AS-IS (non-noop) by COMMON `-include` (bringup.mk:52).

Re-run command (needs an ON-DISK tree at tip — gen_waivers scans files, so a
seat-side worktree; never touch the submodule checkout):
```
git -C external/pso-decomp worktree add <scratch>/decomp-tip 107f6233c
python3 build/gen_waivers.py --decomp <scratch>/decomp-tip --out build/waivers
# then: shasum -a 256 build/waivers/pso_assert_waivers.h > host/bringup/waiver-header.sha256
# and:  git -C external/pso-decomp worktree remove <scratch>/decomp-tip
```
Verify guards needing re-seal (all read `waiver-header.sha256`; all three fail
closed until re-pinned — git grep HEAD this turn): bringup.mk:68-71
(`$(OUT)/waiver.stamp`), link.mk:47-54 (`$(OBJ)/waiver.stamp`),
input.mk:32-35 (`$(INPUT_OUT)/waiver.stamp`). Plus: parse meter (build/Makefile)
full re-run; link gate; and `data/assert-verdicts.tsv` verdict rows for changed
assert names — fail-closed by design (missing PSO_LA_FLAG_* name = compile
error, per gen_waivers docstring).

Site-count stability proof: 424-1 §2b's "49 changed site-text lines / per-file
site counts stable 0 diffs" does NOT reproduce with raw greps (C-e: 244-text-
lines / 222-names / raw per-file nonzero). Authoritative reconciliation = the
generator's OWN extraction diff pin→tip, run at seat (step B4 of §8). If any
new/renamed waivable name intersects DENY_FORMAT_ROOTS, STOP (§8 list).

## 5. Blocker 5 — ladder6/7/9 + mk path re-points (old cite → new cite, HEAD lines)

### 5.1 gen_ladder6_slices.py (+ bringup.mk ladder4/6 lines, preludes)
| file:line | OLD | NEW |
|---|---|---|
| gen_ladder6_slices.py:23 | `"dd5e0": F("src/pso/unk/text_803DD5E0.cpp"),` | `"dd5e0": F("src/pso/render/TextureLoad.cpp"),` |
| :24 | `"da798": F("src/pso/unk/text_803DA798.cpp"),` | `"da798": F("src/pso/render/TextureState.cpp"),` |
| :25 | `"d96a8": F("src/pso/unk/text_803D96A8.cpp"),` | `"d96a8": F("src/pso/system/MatrixStack.cpp"),` |
| :28 | `"aps": F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_803DA038.cpp"),` | `"aps": F("src/pso/ui/frontend/TextureNameExtension.cpp"),` |
| :29 | `"top": F("src/pso/player/TObjPlayer_8023E480.cpp"),` | `"top": F("src/pso/player/PrsTextureLoad.cpp"),` |

Slice homes at tip verified this turn: MatrixStack.cpp `init_texture_from_gvr_desc`
:191, `is_gvm_load_ok` :199, `resolve_texlist_entry` :206, `find_gvrt_texture_chunk`
:159; TextureLoad.cpp `load_gvm_texture_archive` :392. Generator anchor STRINGS
(:188-192 slice_fn sigs, plt :213 `s32 psoLoadTexture(NJS_TEXLIST *texlist) {`)
must match tip def lines verbatim — re-check at regen (seat).

bringup.mk: | line | OLD → NEW |
|---|---|
| 246 | `GVR_SRC := $(DECOMP_ROOT)/src/pso/unk/text_803D96A8.cpp` → `.../src/pso/system/MatrixStack.cpp` |
| 250 | awk anchor `/^u32 \*find_gvrt_texture_chunk\(TLobby \*lobby, u32 \*out_id, u32 \*data\) \{/` → `/^u32 \*find_gvrt_texture_chunk\(GvrTextureDesc \*desc, u32 \*out_id, u32 \*data\) \{/` (C-b) |
| 252 | body guard `'move_data(lobby, p + 2, 8);'` → `'move_data(desc, p + 2, 8);'` |
| 354-356 | L6_DEPS text_803DD5E0/DA798/D96A8 → render/TextureLoad.cpp, render/TextureState.cpp, system/MatrixStack.cpp |
| 360-361 | L6_DEPS _803DA038 → ui/frontend/TextureNameExtension.cpp; TObjPlayer_8023E480 → player/PrsTextureLoad.cpp |
| 120,134 | move_data comment/echo `TLobby_803DE778.cpp` → `MemoryMove.cpp` (C-a) |
| 19 | `LOBBY_SRC := $(DECOMP_ROOT)/src/pso/unk/TLobby_803DE778.cpp` → `$(DECOMP_ROOT)/src/pso/system/MemoryMove.cpp` |

link.mk:67 `$(GEN)/move_data_glue.cpp: $(D)/src/pso/unk/TLobby_803DE778.cpp` →
`$(D)/src/pso/system/MemoryMove.cpp` (sig/body guards pass at tip verbatim —
verified this turn). host/bringup/include/ladder6_tex_prelude.h:47-49 includes →
`pso/render/TextureState.h` / `pso/render/TextureLoad.h` / `pso/player/PrsTextureLoad.h`
(include-side rename map verified via git diff --name-status);
ladder4_test.cpp:40 + ladder5_test.cpp:22 `#include "pso/unk/text_803DA798.h"` →
`"pso/render/TextureState.h"`. Comment-only cites (ladder4_gvr_prelude.h,
ladder5_tex_prelude.h:76, ladder4_supply.c, f7_language.cpp, font_test.cpp,
gen_gvr_fixture.py, ladder6/7 test files) → batch doc-errata pass, §6.

### 5.2 gen_ladder7_runframe.py (dissolved TU — real re-anchor)
| line | OLD | NEW |
|---|---|---|
| :34 | `"lobby": F("src/pso/unk/TLobby_800F8AA8.cpp"),` | `"lobby": F("src/pso/system/MallocLoadFilePrc.cpp"),` + `"qds": F("src/pso/quest/TQuestVmDownLoadServer.cpp"),` (split) |
| :37 | `"rt": F("src/pso/unk/TLobby_801E2F94.cpp"),   # sha bf97a50e79cb` | `"rt": F("src/pso/render/ScreenSpriteDraw.cpp"),   # render_tick def at tip :487 (pin :491)` |
| :100-103 | slice_fn("lobby", `"s32 TQuestVmDownLoadServer::is_ready() {"`, …) | **NO TIP DEF FOUND (C-d)** — seat re-anchor: read TQuestVmDownLoadServer.cpp:587 area; candidate successor = inlined `TMessageWindowController::is_ready()` usage or renamed body. Decision required; if body genuinely dissolved, the LB-2 seam leg must be re-sourced from the named TU or the leg demoted — seat call, flagged §7. |
| :147-156 | slice_fn("rt", `"void render_tick(void) {"`, … `:491-505`) | path only (sig line byte-identical at tip :487, verified); update `:491-505` comment → `:487-501` |

`load_text_resource_pair` (f7 text-pair legs): pin TLobby_800F8AA8.cpp:1268-1282 →
**tip src/pso/system/MallocLoadFilePrc.cpp:1241** `void **load_text_resource_pair(const
char *name) {` (verified this turn). `free_nodes_with_id` decl → tip
include/pso/network/TLobby.h:79 (NOT unk/ — 424-1 §2c abbreviated path).
bringup.mk:391 comment + :402 L7RF_SRC TLobby_800F8AA8.cpp →
`$(DECOMP_ROOT)/src/pso/quest/TQuestVmDownLoadServer.cpp $(DECOMP_ROOT)/src/pso/system/MallocLoadFilePrc.cpp`.
Cite comments: f7_language.cpp:20-21,425, f7_seat.h:5, ladder7_run_prelude.h:12,
119-120,147,303, ladder7_seam.cpp:41-42,101,139, ladder7_test.cpp:77,122,299,319,
host/gx/dl/ladder6_logo_prelude.h:17, host/gx/gx_era.h:62, gx_window_driver.c:8,89
→ errata table (§6), zero functional.

### 5.3 gen_ladder9_trial.py
| line | OLD | NEW |
|---|---|---|
| :55 | `"mfcg": F(".../TAdMultiChgGameModeGC_8023E7A8.cpp"),` | `"mfcg": F("src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp"),` — slice content found at tip :539/:545 (quoted this turn, single-line bodies) |
| :59 | `"plr": F(".../TAdPlayerLoadGC_80076BBC.cpp"),` | `"plr": F("src/pso/ui/frontend/CardLoadSequenceState.cpp"),` — 3-line slice at tip :5-7 (`get_card_load_sequence_state`) — same shape, path-only |
| :60 | `"chs": F(".../TAdSinglePlyChrSelectGC_801FBF54.cpp"),` | `"chs": F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.cpp"),` |
| :61 | `"chs2": F(".../TAdSinglePlyChrSelectGC_8001ED80.cpp"),` | `"chs2": F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),` — def at tip :5 `SystemSaveData *TAdSinglePlyChrSelectGC::get_global_state() {` (NEW return type `SystemSaveData*` vs pin `u8*` — slice_fn sig string :277 `u8 *TAdSinglePlyChrSelectGC::get_global_state() {` MUST become `SystemSaveData *TAdSinglePlyChrSelectGC::get_global_state() {`, and prelude decl ladder9_trial_prelude.h:108 `static u8 *get_global_state();` re-types — seat compile check) |

bringup.mk:541,545-547 M9_SRC → `_Scenes.cpp` / `CardLoadSequenceState.cpp` /
`_CardSequence.cpp` / `TAdSinglePlyChrSelectGC_GlobalState.cpp`. :12,:16 comments
→ same-name errata.

## 6. Blocker 6 — doc corpus: errata-append vs in-place

Rule (AGENTS §2 / card law): receipt docs are never edited in place — one
`## Errata (P3-REPIN-BATCH-1)` row appended per doc; living inventories/specs
take in-place path fixes in the same batch commit.

**In-place (living docs, path cites rotting):** docs/abi.md,
docs/be-index-summary.md, docs/boot-spine.md, docs/p1-datamodel.md,
docs/p1-format-net-disc.md, docs/p1-format-saves.md, docs/p1-init-ledger.md,
docs/p2-defer-audit.md, docs/p2-residual-census.md, docs/STATUS.md (pin line 5),
compat/RESULTS.md.

**Errata-append only (receipts naming dissolved/renamed inputs or rotted
anchors — set from `git grep -ln` this turn, 54 docs):** all
docs/p2-*-1.md / p2-*apply* / p2-*play* / p2-*tail* / p2-*seams* / p2-*spec* /
p2-*wave* / p2-njs-* / p2-fontq-* / p2-font-f7-* / p2-handle-program-1 /
p2-gx-tex-consumer / p2-gx-window / p2-hg* / p2-logo-e-supply-1 / p2-memcard-1 /
p2-oracle-1 / p2-packets-1 / p2-rd-input-1 / p2-repin-saves-1 / p2-static-init-1 /
p2-tex-supply / p2-tex-upload / p2-waivetail-1 / p2-stage4-trio / p2-bringup-1..7 /
p2-adapter-queue-1..2 / p2-bringup5-roster-1 / p2-an4-triage / p2-dialect-triage /
p2-mwccasm-1 / p2-ladder7-* / p2-frames-spec-1 / p2-f8-g4-spec-1 / p2-public-audit-1 /
p2-v-wave / p2-rung4-contract / p2-rung5..7-seams-1 / p3-rachrome-1 / p3-repin-424-1.
Row template: `REP-1 (861ac55-era): <old path:line> → <new path:line> at tip
107f6233c; see docs/p3-repin-batch-1.md §5`. Seat generates rows by re-running
the two greps in §5, never by hand.

## 7. Blocker 7 — NOT settleable zero-build (seat-required)

1. B4 whole: gen_waivers regen (on-disk tip tree needed), new header sha, TSV
   verdict re-runs, parse meter — no output predictable here.
2. §1 primary: prs_glue.cpp compiles + links with neutralized AT_ADDRESS and the
   BSS-array def (two defs of distinct symbols across TUs — link-clean only
   under option A; build event proves it).
3. §5.2 C-d: is_ready successor decision (dissolved body — needs read of tip
   TQuestVmDownLoadServer.cpp + LB-2 seam contract).
4. §5.3 chs2 return-type retype (SystemSaveData*) compile + prelude edit.
5. All ~61 SLICE-row shas (gen_input_pump emit), gen_font_statics adv-191 count
   assert, gen_hg2 81/81 census, logo 18-name byte-guard, TNECFontEORFunction
   palette anchors, TAdScrollWin/Agreement/SelectCur/Trial body-byte guards —
   regen-time guards, green-by-construction only after a build event.
6. symbols.txt 12 relabeled rows' doc-cite impacts (name changes ride on
   settled cards' anchors — spot-check at seat).

## 8. Ordered build-lane recipe (post R-a first-window + SEQ7-fix, per 424-1 §3)

Pre-seat (zero-build, one commit — mechanical text only):
1. §1 bringup.mk + link.mk + prs_window_glue.h (option A primary).
2. §2-3 input_slices.sha256 ERA rows.
3. §5.1-5.3 all path re-points + §5.1 C-a/C-b fixes.
BUILD EVENT 1 (guard batch):
4. B4: tip worktree → gen_waivers → re-pin waiver-header.sha256 → `make -f
   host/bringup/bringup.mk all` + link + input legs + parse meter.
5. Fix iteration on the four §7 unknowns (is_ready, chs2 type, prs_glue link,
   SLICE-row drift).
BUILD EVENT 2 (green + canaries):
6. re-run all test binaries (prs_golden, ladder3-7, hg1-3, font) +
   run.sh/run_window.sh; §6 doc errata/in-place rows appended; submodule back at
   pin @final. Target: **2 build events** (guard-batch + 1 fix iteration).

STOP conditions (any ⇒ HOLD extends @6b38b53837):
- gen_waivers at tip waives a DENY_FORMAT_ROOTS / FORMAT-KEEP type, or parse-gate
  TSV needs a new unreviewed verdict row.
- prs_glue link fails under option A (symbol collision persists) → no silent
  switch to shim without review.
- is_ready leg has no era-true successor body (would require seam re-authoring,
  i.e. a 3rd+ build event / new card).
- SLICE re-extract drifts any slice body text (guard fail-louds) — slice
  semantics changed upstream, not a path fix.
- canary regression in any golden (prs, hg2 81/81, logo 18-name) that can't be
  explained by a cited upstream improvement.
- waiver name-set reconciliation (C-e) lands materially different from 424-1's
  census (49/stable) without a mechanical story.
- any step needs a submodule checkout other than read-only-at-pin + object reads.
