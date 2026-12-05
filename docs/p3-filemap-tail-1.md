# P3-FILEMAP-TAIL-1 — filemap NOT-READY tail closure for rows 8-9 (T4/T5) + T2 §9.1/§9.2 body ranges (ZERO-BUILD)

Authored 2026-12-01. Closes the three named NOT-READY rows left by `docs/p3-filemap-1.md` (`282a817`) so the BK→T4→T5 legs ride a complete collision map. **Basis HEAD (write step, re-resolved same-turn): `b4f8aed`.** **Commit-step HEAD (re-resolved same-turn): `73a71ae`** — drift since write = 3 docs-only sibling commits (`593bc64` P3-T45-POST-LAND-RECHECK-1 · `006053b` P3-RC-PLAYBOOK-1 · `73a71ae` P3-MORNING-RUNBOOK-1 — host/ diff EMPTY, zero code delta, all values below re-verified identical at `73a71ae`). All reads committed-only: `git show HEAD:<path>` / `git ls-tree HEAD` / `git grep HEAD` / `git -C external/pso-decomp show 8369a016f:<path>` (object-level era reads at the frozen pin; submodule checkout untouched). Working tree never read as source (`M docs/p3-rc-slice-1.md` — a live sibling's in-flight edit — and `scratch/` never read or staged; the pointer doc `docs/p3-t45-post-land-recheck-1.md` LANDED at `593bc64` and is cited committed-read-only, never read from the dirty tree). Disc paths never printed; local_assets path-class names only; no -A/amend/push/kanban/builds; Scott Lowry identity.

**Headline:** the three NOT-READY rows are all three CLOSED below. The filemap's remaining flags (R-c basis-HEAD rows; BK H5 CHECK-49 question) are queue-state / in-flight, not filemap defects — named with cites, not re-derived.

---

## 0. Basis baselines (live @`73a71ae`, this turn — write-step `b4f8aed` re-verified identical)

| metric | live @`73a71ae` |
|---|---|
| menu `gx_menu_driver.cpp` | **471L**; RB_CANARY_MAX **8** @:57; naive CHECK **8** / call-site-anchored **7**; roster 1..8; no A88C5A36 / 0.4964 (R-c unlanded) |
| driver `gx_logo_driver.cpp` | **1787L**; naive CHECK **42** / call-site **41**; :919 comment insert landed (aad13b8, E2); 0.4964 == **0** (4-gate fingerprint (a)-(d) set) |
| clut `gx_logo_clut.h` | **367L**; oldpol 4 hits (def + 2 le5a3 callsites + 1 comment); V-bitrep flip landed |
| hg3 `hg3_trial_test.cpp` | **549L**; label **64** / truth **63**; `timeset.restart_main_phase();` needle @:443 (count==1); no P3-T2/T3-SEAT-1 subjects in history |
| hg3 `hg3_trial_seam.cpp` | `g9_log[256]` @:28 (T3 unlanded); `int g9_tail_calls[6];` @:44; `P9_LD(23, "ld:lobby.init_title_scene")   P9_RL(23, …)` @:136 (count==1) |
| hg3 `gen_ladder9_trial.py` | `"chs2"` @:61; S8 comment @:122 (count==1); `def slice_line` @:81; `def emit_data` @:109; `DATA_BLOCKS` @:118-120 |
| hg3 `ladder9_trial_prelude.h` | `struct TTitleScene : TObject {` @:99-101 (shell); `extern char pso_system_card_filename[0x20];` @:135; `extern int g9_title_ctor, g9_title_parent_is_tl_01, g9_timeset_ctor, g9_timeset_parent_is_tl_01;` @:167 |
| `bringup.mk` | `INPUT` trio @:30-32; `$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o` needle @:588 (count==1); hg3_trial_test link rule @:580-588 |
| `ladder7_run_prelude.h` | `struct TObject {` @:195; member pair @:196 (`u32 m_flags; TObject *m_prev, *m_down, *m_next;`); `run_tasks` @:198 |
| `ladder7_seam.cpp` | `void TObject::run_tasks() {` @:148 |
| `gx_dl.mk` | `BRINGUP := $(REPO)/host/bringup` @:9; `menu: $(BIN)/gx_menu` @:33 (count==1); `L6CXXFLAGS :=` @:42; `$(OUT)/gen: | $(OUT)` @:52; link rows :83-84 (gx_logo) / :89 (gx_logo_av1); `$(BIN)/gx_menu: $(OUT)/gx_menu_driver.o … \\` @:104 (count==1) |
| `preview.sh` | usage :6; exit-3 channel :40; case alternation `window\|dl\|menu\|logo\|logo-genuine\|frames-genuine` @:54 (per-line count==1; 3 hits across file :6/:54/:55); usage echo @:55; OUTDIR refusal :60; menu block :185-193 |
| supply pair | `title_synth.gvm` 65606 B fnv `0xFC1F1EB79CB71A66` + `title_synth.slices.json` 607 B fnv `0xEB23B61F7CBA5376` (synth-title §1/§2); Title_eng **0** |
| gitlink | `8369a016f5f2ca900945c77e2c43a31989e13975` (ls-tree same-turn) |
| waiver | `93f0e5fa…` (post-v8 one-disclosed-commit; `d4382fcd` superseded) |
| dirt-state | 1 M (authoritative command, `git status --porcelain | grep -c '^ M'` == 1 — `M docs/p3-rc-slice-1.md`, a live sibling's in-flight edit; never read as source); untracked = 5 build/ dirs + scratch/ + own doc |

---

## 1. NOT-READY closure — row 1: T4 H-A/H-B byte-body line ranges (ps2 not read) → CLOSED

ps2 §2 (`docs/p3-t4-synth-presheet-2.md`, tip `c797bc0`; E4 fold `c797bc0`) names H-A/H-B as **NEW files** — no old-side line ranges exist (verified same-turn: `git ls-tree HEAD host/gx/dl/` — zero title entries). The byte-body line ranges are the **era table ranges** that H-A re-extracts at seat (ps2 §1.1, all verified object-level at pin `8369a016f` this turn; the errata E-11 / sweep2 §4 both confirm 5/5 with the one named SHIFT):

| Table (ps2 §1.1) | tip range (pin `8369a016f`) | contents | verdict |
|---|---|---|---|
| `title_texture_entries[21]` (incl `f256_ad` @:57) | **:56-78** (decl :56, 21 entries :57-77, closing :78) | 21 `NJS_TEXNAME` entries | **CONFIRMED** (sweep2 §4) |
| `title_sprite_frames[46]` (incl `[10]` = `{256, 32, 0, 0, 0, 0, 255, 31, 0, 0}` @:113) | **:102-149** (decl :102, 46 entries :103-148, closing :149) | 46 `NJS_TEXANIM` frames | **CONFIRMED-PAYLOAD** — one line-cite SHIFT: ps2 §1.1 cites `[10]` tip `:112`; live `:113` (+1; bytes verbatim at :113) |
| `lobby_record_table[46]` | **:152-199** (decl :152, 46 entries :153-198, closing :199; record-10 `(193.0f,338.0f)` @:163) | 46 `NJS_SPRITE` records | **CONFIRMED** (NORM-IDENTICAL; `&title_texture_list` spell-out intact) |
| `title_texture_filename_table` | **:203-205** (decl :203, payload :204, closing :205) | `{"Title", "Title_eng", "Title_eng", "Title_eng", "Title_eng"}` | **CONFIRMED** |
| `title_background_tiles[8]` (`TitleBackground.cpp`) | **:36-45** (decl :36, 8 entries :37-44, closing :45) | 8 `TitleBackgroundTile` entries | **CONFIRMED** |

H-A (`host/gx/dl/gx_title_dl.h` — NEW) payload: promoted tables re-extracted at seat per the tip ranges above (adopt tip spell-outs; `f256_ad` @:57; `[10]` @:113 — needle-not-line), + SG-2 concrete LIST-B (`0xAARRGGBB` tint alpha per wave), + B2/B3 rotated-quad builders (t4b §1.2/§2 law — word-level, synth-legal as builder+memcmp), + sin/cos mirror (gjSystem.c:233-245 formula — not libm; verified live at pin this turn).

H-B (`host/gx/dl/gx_title_driver.cpp` — NEW) payload: frame composition over `gxh_dl_draw_plate` (`gx_dl.h:96-102` — comment block :96-98, decl :99-102, live @`73a71ae`; zero title files in ls-tree); `GX_TITLE_*` env law (`GX_TITLE_SYNTHETIC=1` REQUIRED, banner receipt `SYNTHETIC title supply — NOT era art`, t23 :140; `GX_TITLE_SLICES` intentionally UNSET); blink frames via `GX_TITLE_EXIT`; `title-genuine` subject = exit-3 loud-UNAVAILABLE while supply census 0/12/13; `bound == min(21, count)` law; B1 opaque-deviation policy (t4 §5), CPU-composite additive, ZERO new C in `gx_dl.c`/`gx_dl_metal.m`; ring/pulse/blend/banner emissions GATED (non-0xA texids unbound ⇒ fail loud).

**H-C (`gx_dl.mk` — not a NEW file; needles count==1 live):** `menu: $(BIN)/gx_menu` @:33 + `$(BIN)/gx_menu: $(OUT)/gx_menu_driver.o … \\` @:104 — clone `:33` grammar for `title:` row + `$(BIN)/gx_title` block, same link-object family, **no `INPUT_OBJS`** (T5 stop-5).

**H-D (`preview.sh` — not NEW; needles count==1 live):** `:54` case alternation + `:6`+`:55` usage strings (3 hits across file, per-line count==1 each) — append `title-synth|title-genuine` to whatever alternation is live; `:59-60` OUTDIR law UNEDITED (md5 family stable).

**H-E (T4b-subset gates):** no separate file hunks; ride H-A/H-B as builder + memcmp legs; HOLD-a3 (i)(ii)(iii) land as loud-SKIP CHECKs (denominators identical, brand-knob §2 H5 grammar); SG-R4/B4/B5 emission = genuine-only, OUT.

**H-A/H-B byte-body line ranges: CLOSED.** Seat-time duty unchanged and by design: re-extract era tables at seat HEAD per ps2 §1.1 tip ranges (P9; needle-not-line; any §1.1 range ≠ table ⇒ STOP that slice, pin-flag).

---

## 2. NOT-READY closure — row 2: T5 hunk line ranges (presheet not read) → CLOSED

T5 (row 9) owns ZERO new files — its hunks are **+1–2 CHECK legs inside T4's own files** (`gx_title_driver.cpp`; `gx_title_dl.h` iff the canary needs a decl). The T5 presheet §2 (`docs/p3-t5-presheet-1.md`, tip `de04cca`) gives the N=121 leg table, the acceptance legs L1–L6, the fnv gate design, and the LEG 1/2/3 runner commands — no line numbers exist (T4's files are absent). Ranges, now fully closed:

**Legs (presheet §2, verbatim anchors):**

| # | Leg | Frames | Gate |
|---|---|---|---|
| L1 | wave alpha stream | f=0..120 | color0 byte per frame; anchors **f=0→127, 30→255, 60→127, 90→0, 119→120** (t45b §3) + wrap f=120≡f=0 (121st frame == 1st ⇒ period proof) |
| L2 | state-0-only | all | PRESS START record 0xA drawn every frame (TTitleMenu.cpp:126-139 at state 0; driver has NO input face — pump temptation = stop-5) |
| L3 | draw-vector count | all | 22-23 GXBegins per frame per t4 §1.6 order (bg 8 → pulse → blend 8 → rings 5 → rec 0xA → overlay 2); on synth only texid 0 `f256_ad` bound ⇒ non-0xA draws fail loud at bind |
| L4 | pulse window | none tonight | `frame%300∈[150,170]` unreachable in 0..120 — absence in N=121 is correct, not a miss; genuine N=171 variant proves it (LEG 3) |
| L5 | rings | none | disclosed-absent until T4b; θ=`frame<<16/900` never asserted from a synth frame |
| L6 | synthetic silhouette | all | PRESS START band = 16-px CI8 checkerboard {0x00,0xFF} rows y=0..31 (synth-title §2) — shape only, "NOT era art" receipt line printed |

**Runner commands (presheet §1, verbatim — seat-only):**
- LEG 1: `GX_TITLE_EXIT=121 sh host/gx/preview/preview.sh title-synth 1` — subject exports `GX_TITLE_SYNTHETIC=1` + `host/bringup/local_assets/title_synth.gvm` (path-class); `GX_TITLE_SLICES` intentionally UNSET; OUTDIR default `/tmp/preview-title-synth-<stamp>`; expected exit 0; driver receipt prints `SYNTHETIC title supply — NOT era art`.
- LEG 2: `title-genuine` with era names pointed at `Title_eng.gvm`/`title_eng.slices.json` ⇒ expected exit 3 loud-UNAVAILABLE (Title_eng absent, census 0/12/13); ANY other exit = STOP.
- LEG 3 (NOT tonight): genuine N-variants `GX_TITLE_EXIT=171` (pulse window) / `=901` (one ring revolution).

**Per-frame gate design (presheet §2):** repo fnv1a64 prime `0x100000001B3`, offset `0xCBF29CE484222325` — **NOT std FNV-1a**; determinism double-run FIRST (run LEG 1 twice, byte-identical; any nondeterminism = harness defect, STOP); per-frame PNG fnv over 121 files; **wire-stream gate: fnv of the concatenated color0 byte stream f=0..120 + per-anchor emission-list fnv — verified against the T4 receipt golden (grepped same-turn at Q2; NO values typed here)**. Synth-title §1/§2 goldens: `title_synth.gvm` 65606 B fnv `0xFC1F1EB79CB71A66`; sidecar `title_synth.slices.json` 607 B fnv `0xEB23B61F7CBA5376`; GVRT chunk `0x6BF718ECA9BD93F4`.

**Meter delta:** k4 0 → 11/12 at T4 receipt; +1–2 legs (blink ±0 CHECK + planted wrong-texid canary, permanent-vs-trip-only per t45 OQ-1) ⇒ **terminal k4 12-14 pinned at T5's landing receipt** (ps2 §3 envelope). Zero new files outside T4's own files; hg3 Δ0 (zero hg3 CHECKs); menu/driver/frames Δ0.

**T5 hunk line ranges: CLOSED** (needle-level: +1–2 legs inside T4's own files, N=121 anchors + wrap; line numbers are T4-seat-owned and do not exist yet). Seat-time duty: re-grep Q1/Q2/Q3/Q4 at seat HEAD; every figure re-run at seat HEAD before typing (intake-greps-govern).

---

## 3. NOT-READY closure — row 3: T2 §9.1/§9.2 exact body line ranges (presheet not fully read) → CLOSED

Both §9 bodies are fully read this turn (t2 presheet tip `98aa432`, 530 lines). Live needles re-verified @`b4f8aed` this turn (count==1 each):

| Hunk | File | Old-side needle (count==1) | New side | Body size |
|---|---|---|---|---|
| H1a | `gen_ladder9_trial.py` | `    "chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),` @:61 | append `    "tts":   F("src/pso/ui/frontend/TTitleScene.cpp"),` | **+1 line** |
| H1b | `gen_ladder9_trial.py` | S8 comment `# ---------------- HG3-275 S8: run_load_callback_table (forward walker) -------` @:122 | INSERT 18-line python block (keep#1 12 lines + keep#2 6 lines; see below) BEFORE :122 | **+18 lines** |
| H2 | `ladder9_trial_prelude.h` | `extern char pso_system_card_filename[0x20];` @:135 | INSERT 17-line carrier block AFTER :135 (§2.2: `/* ---- T2 title supply carriers` … `*/`) | **+17 lines** |
| H3a | `hg3_trial_seam.cpp` | `int g9_tail_calls[6];` @:44 | INSERT 9-line silent-counters block (§3.1: `/* T2 pair-23 inner era legs — SILENT counters …` + 5 `int`/`unsigned` decls) AFTER :44 | **+9 lines** |
| H3b | `hg3_trial_seam.cpp` | `P9_LD(23, "ld:lobby.init_title_scene")   P9_RL(23, "rl:lobby.destroy_global")` @:136 | **REPLACE** the 1-line instantiation with the 69-line corrected §9.1 body (below) | **+68 lines** (net) |
| §9.6 | `bringup.mk` | `$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o` @:588 | gain ONE prereq pair `$(GEN)/prs_glue.o $(OUT)/prs_support.o \` (required by §9.1's `pso_bringup_run_prs` call; neither object on the current rule — verified) | **+1 line** |

**§9.1 H3b corrected body (69 lines, replaces :136 verbatim; FIX rows 3/5/7/8/9):** `P9_RL(23, "rl:lobby.destroy_global")` keep line + `void p9_slot_ld_23(void) { … }` wrapper + `extern "C" s32 pso_bringup_run_prs(u8 *out, u8 *in, s32 cap);` decl + era :91-94 inner-table carriers (silent) + `t2_row0/rel0/row1/rel1/row3/rel3` statics + `s32 load_streamed_prs_texture(const char *name, NJS_TEXLIST *texlist)` loader body (row 1 AGREE; row 2 fopen-fail; row 3 FIX cap 0x200000→0x100000, n<0x3C floor KEPT; row 4 short-read; row 5 FIX PRS magic-sniff branch (GVMH@0 → parse; else decompress via landed host decoder); row 8 FIX era-named basename = genuine, else `GX_TITLE_SYNTHETIC` opt-in REQUIRED; row 7 FIX expected = min(21, count); row 9 FIX banner + [SYNTHETIC] prefixes; rows 6/10 AGREE — `bound == min(21, count)` + real→21/synth→1; receipts T2-S1/T2-S2).

**§9.2 H1b corrected rows (18 lines, inserted before :122; EV-4 def ownership + EV-2 retype; other §2.1 rows stand):** `keep("initialize_lobby_title_scene  [T2]", *slice_fn("tts", "void initialize_lobby_title_scene(void) {", [… 8 lines incl EV-2 retype `update_menu_cursor();` @tip :377-385 …]))` (12 lines) + `keep(*emit_data("tts", ["TTitleScene *title_scene_instance;"]))` (6 lines) — EV-4 FIX: T2 ADDS the def (first-lander owns; T3 drops its own def row at ITS intake). `DATA_T2_TEX/NAMES/LOBBY` guards [post-v5]: slice bodies byte-identical pin↔tip (texlist pin `:57-79`↔tip `:56-78`, lobby table pin `:90-95`↔tip `:83-88`, filename table pin `:213-215`↔tip `:203-205`, defs pin `:219/:221`↔tip `:208/:210` — all zero-diff).

**§9.3 re-count (all verified this turn at `4666f92`, cited read-only):** H1a needle **1** (old text 0); H1b S8-comment **1**; H2 `pso_system_card_filename` **1**; H3a `int g9_tail_calls[6];` **1**; H3b `P9_LD(23, …)   P9_RL(23, …)` **1**; seam `ld:lobby.init_title_scene` **1**; mk needle `$(GEN)/ladder9_trial_glue.o …` **1**; hg3_trial_test.cpp `CHECK(` = **64** → meter **63** (audit-3 grep−1 law).

**§9.6 amendment:** hg3_trial_test link rule (:588 live, needle `$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o` count==1) gains ONE prereq pair — no new source TU authored; no other mk rule moves; T2 adds ZERO CHECKs.

**§9.7 events:** machine count of §9-added compile-visible legs = **1** (§9.6 mk link line; §9.1/§9.2 code rides existing E1 regen/compile); corrected estimate **2 typical / cap 4** (was 2/3 — +1 fix-retry headroom for the PRS-link leg).

**T2 §9.1/§9.2 body line ranges: CLOSED.** Seat-time duty: re-grep §9.3 needles at seat HEAD (any drift → retype, T2 stop-5 law).

---

## 4. Per-file rows (IN CHAIN ORDER; rows 8-9 = T4/T5)

### Row 8 — T4 (synth-subset), brief `765c2b6` (over `2d1398b`), ps2 `c797bc0`

| file | rung/hunk | live @`73a71ae` | collision class | landing constraint | gate expectation |
|---|---|---|---|---|---|
| `host/gx/dl/gx_title_dl.h` | H-A — NEW (plan-only) | ABSENT (ls-tree 0 title entries) | none (new file) | T4 lands before T5 | k4 0→11/12 at receipt (SG-1/2/3/5 + SG-R1/2/3/5 + HOLD-a3×3) or 12 (+SG-4-partial) — PINNED at receipt |
| `host/gx/dl/gx_title_driver.cpp` | H-B — NEW (plan-only) | ABSENT | none (new file) | T4 lands before T5 | same k4 figure; SG-3 wire-stream golden printed beside k4 (ps2 §6 E4 fold — sole T5 §2 gate) |
| `host/gx/dl/gx_dl.mk` | H-C — `title:` row + link block (clone `:33` grammar; no `INPUT_OBJS`) | `menu:` :33 (count==1); link row :104 (count==1) | **T6a (row 7) vs T4 (row 8) — adjacent-line, confirmed** (see §5) | T6a → T4 (rows 7<8); re-grep H-C post-T6a (P7) | link suite 8/8 Δ0; T4 k4 0→11/12 |
| `host/gx/preview/preview.sh` | H-D — append `title-synth\|title-genuine` to live `:54` alternation; rewrite `:6`+`:55` usage | :54/:6/:55 count==1 each (3 hits across file) | **BK (row 6) vs T4 (row 8) — same-line, confirmed** (see §5) | BK → T4 (rows 6<8); needle-re-anchor post-BK (P6) | T4 k4 11/12; menu 14/14 Δ0 (R-c-landed) |
| `host/bringup/local_assets/title_synth.gvm` + `title_synth.slices.json` | supply pair (T4 consumes, never authors) | pair 2; fnv `0xFC1F1EB79CB71A66` (65606 B); sidecar 607 B fnv `0xEB23B61F7CBA5376`; Title_eng 0 | none | T4 seat duty | stop-9 synth-only; pre-launch gate (Q5/Q6) |
| `docs/p3-t4-synth-1.md` | T4 landing receipt (own-path commit) | ABSENT (no P3-T4-SYNTH-1 subject; no receipt) | none | T4 → T5 | receipt pins k4 11/12 + SG-3 golden (E4 fold) — Q2 consumed by T5 |
| `host/gx/dl/gx_logo_clut.h` | NONE | 367L | none (T4 adds zero clut hunks) | Δ0 | Δ0 |
| `host/gx/dl/gx_logo_driver.cpp` | NONE (T4 adds zero driver hunks) | 1787L, 42 naive CHECK | none | Δ0 | driver 42 MUST-NOT (stop-7) |
| `host/gx/dl/gx_menu_driver.cpp` | NONE (T4 adds zero menu hunks) | 471L, RB_CANARY_MAX 8 | none | Δ0 | menu 14/14 (R-c-landed) |
| `host/gx/dl/gx_menu_dl.h` | NONE | 281L | none | Δ0 | Δ0 |
| `host/gx/dl/run_dl.sh` / `host/bringup/run.sh` / `host/gx/run_window.sh` | NONE (zero title hits in any run script) | — | none | Δ0 | run.sh 14×EXIT=0 rc=0 |
| `host/input/**` | NONE (T4 adds zero input hunks; v8 H4 landed) | `pso_input.h` :69-70 `ControllerInputContext *pad` | none | Δ0 | Δ0 |
| `host/bringup/gen_ladder9_trial.py` / `gen/ladder9_trial_glue.cpp` | NONE (T4 adds zero gen hunks; T4 is gx_dl.mk/preview.sh/title files only) | — | none | Δ0 | hg3 67/68 (T3-landed) — Δ0 at T4 |
| `host/bringup/bringup.mk` | NONE (T4 adds zero mk hunks) | — | none | Δ0 | Δ0 |

### Row 9 — T5 (capture N=121), brief `73a430e` (over `9e937b8`), presheet `de04cca`

| file | rung/hunk | live @`73a71ae` | collision class | landing constraint | gate expectation |
|---|---|---|---|---|---|
| `host/gx/dl/gx_title_driver.cpp` | LEG 1 +1–2 CHECK legs inside T4's own file (blink ±0 + planted wrong-texid canary) | ABSENT (T4 unlanded) | T4 → T5 (rows 8<9, sequential; T5 edits inside T4's files — no shift beyond T4's own) | T4 → T5 | terminal k4 12-14 pinned at receipt |
| `host/gx/dl/gx_title_dl.h` | LEG 1 canary decl iff needed | ABSENT | same as above | T4 → T5 | same k4 figure |
| `host/gx/preview/preview.sh` | NONE (runs preview.sh — LEG 1/2 — never edits it) | :54/:6/:55 live | none | T4 → T5 | preview.sh 14/14 Δ0 at T5 (post-R-c) |
| `host/gx/dl/gx_dl.mk` | NONE (no T5 hunks) | :33/:104 live | none | T4 → T5 | link suite 8/8 Δ0 |
| `host/bringup/local_assets/title_synth.gvm` | LEG 1 input (pre-gate, never authors) | 2-file pair present; fnv `0xFC1F1EB79CB71A66` | none | T4 → T5 | stop-8: fnv mismatch ⇒ STOP before launching |
| `docs/p3-t5-capture-1.md` | T5 landing receipt (own-path commit) | ABSENT | none | T4 → T5 | receipt pins terminal k4 12-14 + double-run fnv pair + wire-stream-vs-T4-golden verdict + LEG 2 exit-3 proof |
| `host/gx/dl/gx_logo_driver.cpp` / `gx_menu_driver.cpp` / `gx_logo_clut.h` / `gx_menu_dl.h` | NONE (T5 adds zero driver/menu/clut hunks) | 1787L / 471L / 367L / 281L | none | Δ0 | driver 42 MUST-NOT; menu 14/14 Δ0 |
| `host/bringup/**` (hg3_trial_seam/test, gen_ladder9_trial.py, ladder9_trial_prelude.h, ladder7_*, bringup.mk) | NONE (T5 adds zero hg3 hunks) | 64/63 label/truth; cap 256 | none | Δ0 | hg3 67/68 (T3-landed) — Δ0 at T5 |
| `host/bringup/hg3_walk_seam.cpp` / `hg3_walk_test.cpp` / `gen_ladder8_walk.py` | NONE | — | none | Δ0 | walk 26/26 Δ0 |
| `host/gx/run_window.sh` | NONE (verified via grep of all 7 briefs — no run_window.sh hunk) | — | none | Δ0 | Δ0 |

### T2 (row 4) — the tail-adjacent row; §9.1/§9.2 hunks (see §3 above)

| file | hunk | live @`73a71ae` | collision class | landing constraint | gate expectation |
|---|---|---|---|---|---|
| `host/bringup/gen_ladder9_trial.py` | H1a (+1 after :61) + H1b (+18 before :122) | :61 `"chs2"` / :122 S8 comment, count==1 each | T2 vs T3 same-line (:61 append + :122 insert-before) — **first-lander T2** | T2 → T3 (rows 4<5) | hg3 63/63 Δ0 (zero CHECKs) |
| `host/bringup/include/ladder9_trial_prelude.h` | H2 (+17 after :135) | :135 `pso_system_card_filename`, count==1 | T2 vs T3 far (T2 :135 insert-after; T3 :99-100 above + :167 below) | T2 → T3 | Δ0 |
| `host/bringup/hg3_trial_seam.cpp` | H3a (+9 after :44) + H3b (+68 replacing :136) | :44 `int g9_tail_calls[6];` / :136 `P9_LD(23, …)`, count==1 each | T2 vs T3 adjacent (H3a :44 vs H7 :41 — 3 lines apart; H3b :136 vs H8 :182/H9 :186/H10 :185) | T2 → T3 | hg3 63/63 Δ0 |
| `host/bringup/bringup.mk` | §9.6 (+1 prereq pair at :588) | :588 link-rule needle, count==1 | none (single-rung; T6a mirror-read-only) | T2 seat | Δ0 — no new CHECKs; hg3 63/63 Δ0 |
| `host/bringup/gen/ladder9_trial_glue.cpp` | REGEN (never hand-edited) | — | T2 vs T3 via generator | T2 → T3 | glue fnv re-cert at each landing |
| `host/bringup/include/ladder7_run_prelude.h` / `ladder7_seam.cpp` | NONE (T2 adds zero ladder7 hunks) | :195-200 struct TObject / :148 run_tasks | none | Δ0 | ladder7 62/62 Δ0 |

---

## 5. Collision class vs already-mapped rungs — CONFIRMED zones

**T6a → gx_dl.mk (+3/+2) vs T4 → gx_dl.mk (H-C :33/:104): CONFIRMED adjacent-line.**
- T6a A1: append INPUT/INPUT_OUT/INPUT_OBJS trio after BRINGUP line :9 → **+3 lines** (live :33 `menu:` → post-A1 :36; live :104 link row → post-A1 :107).
- T6a A2: insert `$(INPUT_OBJS):` sub-make rule before `$(OUT)/gen: | $(OUT)` :52 → **+~2 lines** (post-A1 :55 → post-A2 ~:57; post-A1 :107 → post-A2 ~:106-109).
- T4 H-C needles live at :33 and :104 — **both are shifted by both inserts** (T6a lands first, rows 7<8). No textual overlap of the new content (T6a edits :9/:52/:83-84/:89/:42/:90; T4 edits the :33 `menu:` row grammar + :104 link row — different lines, same file).
- **Resolution: T4 re-greps H-C needles post-T6a (P7); text governs, never line numbers** (needle-not-line law). This is NOT a textual collision — it is a shift collision, and the filemap's adjacent-line class is **confirmed, not refuted**.

**BK → preview.sh (:54-55) vs T4 → preview.sh (H-D :54-55/:6): CONFIRMED same-line.**
- BK (row 6) splices AFTER the live case line (P12 first-lander branch) — appends brand-knob grammar to :54-55 zone; T4 (row 8) edits the same alternation itself (append `title-synth|title-genuine`). Same lines, same file.
- **Resolution: BK lands first (rows 6<8); T4 re-anchors post-BK by needle quote, never line number** (t45 §1 / t45b stop-5). Not a filemap defect — the class is correctly named in 282a817.

**BK → gx_logo_driver.cpp vs T6a → gx_logo_driver.cpp (A6 stub :90): CONFIRMED far zones.**
- T6a A6 stub :90 + include +1 at :16-21 (above BK's H1 :663). BK's hunks (H1-H7) are ≥:663 — untouched by T6a's insert except the +1 shift below :21 (post-BK, BK already landed; no BK re-grep duty). Neither shifts the other's regions materially. Landing order BK → T6a (rows 6<7).

**T6a → bringup.mk (mirror-read-only) vs T2 → bringup.mk (§9.6 prereq pair :588): CONFIRMED disjoint.**
- T6a reads bringup.mk text-only (P11: trio verbatim + sub-make rule, :29-31/:414-415 STALE-BY-QUEUE, grep TEXT); T2's §9.6 edits :588 link rule. Zero textual overlap; zero shift (different regions).

**T4 → gx_dl.mk vs T6a → gx_dl.mk vs T5: CONFIRMED sequential, T4 → T5.**
- T4 creates `title:` row + link block (H-C); T5 owns NO gx_dl.mk hunks (runs preview.sh only). T5 edits inside T4's own files only (gx_title_driver.cpp +1–2 legs; gx_title_dl.h iff decl needed). No line-number shift beyond T4's own.

**BK H5 CHECK-49 flag (filemap §6):** NOT adjudicated by this doc — the filemap §6 flag (BK brief §4.3 "driver total stays 42" vs §5 "7 SKIPPED legs reuse CHECK(1,…)") is the seat's machine-count duty (P9 stop-7: driver CHECK ≠ 42 ⇒ STOP-with-datum). **STATUS: IN-FLIGHT** — `docs/p3-bk-checkwrap-1.md` does not exist at HEAD (`git ls-tree`/`git log` both empty; lane f494c190 resolving). Cite IN-FLIGHT; the flag remains OPEN pending the bk-checkwrap lane.

---

## 6. Landing-order constraint (rows 3→9, per morning-pack §8)

```
R-c (row 3) → T2 (row 4) → T3 (row 5) → BK (row 6) → T6a (row 7) → T4 (row 8) → T5 (row 9)
```

Hard-order constraints on rows 8-9:
1. **T4 → T5** (rows 8<9): T5's +1–2 legs ride T4's own files; T5's Q1/Q2 flip only at T4's landing commit (Q1 = binary sources + subjects + target + getenv ≥1; Q2 = receipt with k4 11/12 + SG-3 golden).
2. **T6a → T4** (rows 7<8): T6a lands first; T4 re-greps H-C needles post-T6a (P7).
3. **BK → T4** (rows 6<8): BK lands first; T4 re-anchors H-D post-BK by needle quote (P6).
4. **T2 → T3** (rows 4<5): T3 stacks AFTER T2's inserted blocks (same-needle :61/:122; EV-4 def ownership; T3 drops its own def row).
5. **R-c → T2 → T3**: T2/T3 seat-order stop-1 (T2/T3 unlanded = T4 does not start); T4 P4/P5 (T3 unlanded cap 256/truth 63; R-c unlanded RB_CANARY_MAX 8) remain FAIL — queue-state, not filemap defects.

---

## 7. Gate expectation (chain, cumulative — rows 8-9 rows only)

| gate | intake (post-E1/E2) | after T2 | after T3 | after BK | after T6a | after T4 | after T5 |
|---|---|---|---|---|---|---|---|
| menu run.sh legs | 13/13 | 14/14 | 14/14 | 14/14 | 14/14 | **14/14 (Δ0)** | **14/14 (Δ0)** |
| menu file-grep naive/call-site | 8/7 | 9/8 | 9/8 | 9/8 | 9/8 | 9/8 (Δ0) | 9/8 (Δ0) |
| RB_CANARY_MAX | 8 | **12** | 12 | 12 | 12 | 12 (Δ0) | 12 (Δ0) |
| spawn_canary | 9/8 | **13/12** | 13/12 | 13/12 | 13/12 | 13/12 (Δ0) | 13/12 (Δ0) |
| driver naive CHECK | 42 | 42 | 42 | **42 (UNMOVED, §6 flag pending)** | 42 | 42 (Δ0) | 42 (Δ0) |
| driver lines | 1787 | 1787 | 1787 | **1787+N** | **1787+N+1** | same | same |
| hg3 label/truth | 64/63 | 64/63 (Δ0) | **68/67** | 68/67 | 68/67 | 68/67 (Δ0) | 68/67 (Δ0) |
| g9_log cap | 256 | 256 | **512** | 512 | 512 | 512 | 512 |
| logo fixture/genuine | 13/13 | 13/13 | 13/13 | 13/13 | 13/13 | 13/13 (Δ0) | 13/13 (Δ0) |
| frames 24/24 · exit 37/37 · settled 25/25 | Δ0 | Δ0 | Δ0 | **37/37 non-sega +7 SKIPPED · settled 25/25 all brands** | Δ0 | Δ0 | Δ0 |
| link 8/8 · ladder7 62/62 · walk 26/26 · input 17/17 · prs 16/16 · HG2 270/270 · AV-1 10/10 | Δ0 | Δ0 | Δ0 | Δ0 | Δ0 | Δ0 | Δ0 |
| k4 title suite | 0 | 0 | 0 | 0 | 0 | **11 or 12 (pinned at receipt)** | **12-14 (terminal, pinned at receipt)** |
| run.sh 14×EXIT=0 | rc=0 | rc=0 | rc=0 | rc=0 | rc=0 | rc=0 | rc=0 |

Δ0 law: any non-menu/non-hg3/non-k4/non-BK-SKIPPED move = collision STOP (per-seat briefs' zero-pin-move promises).

---

## 8. §6 flag + named status

- **BK H5 CHECK-49 flag (filemap §6):** IN-FLIGHT — `docs/p3-bk-checkwrap-1.md` does not exist at HEAD (lane f494c190; no git log). The flag is the seat's machine-count duty (P9 stop-7). NOT adjudicated here; do not read the untracked sibling doc as source.
- **R-c rows (filemap basis-HEAD):** R-c is dispatching RIGHT NOW (basis HEAD); P7 (0.4964) is SUPERSEDED by the 4-gate fingerprint set (a)-(d) per `4a4efc3` — do not STOP-branch on it. Collision law holds at basis HEAD, not a seat-ready claim.
- **`docs/p3-t45-post-land-recheck-1.md` (pointer doc):** **LANDED** — `593bc64` P3-T45-POST-LAND-RECHECK-1 (the m3u lane's pointer doc, committed; `git log -1 --format=%h -- <path>` → `593bc64`). Verdict inside it: **POINTER-ACTIVE — T4/T5 SEAT-READY: NO** (dispatch gate NOT satisfied; the false ABSENT abort is extinguished by presence + self-naming, but neither T4 nor T5 may dispatch at this HEAD — T4-G1/G2/G3/G4 NOT MET: R-c 12-canary / T2 `P3-T2-SEAT-1` / T3 cap 512 + truth 67; T5-G1/G2/G3/G4 NOT MET: T4 subject / receipt k4 11/12 / SG-3 golden / title surface). This doc cites it committed-read-only (`git show 593bc64:docs/p3-t45-post-land-recheck-1.md`); it is NOT a substitute for the dispatch decision.

---

## 9. Exact counts + verdict

- **Rows closed this doc: 3/3** (T4 H-A/H-B byte-body line ranges; T5 hunk line ranges; T2 §9.1/§9.2 body line ranges) — all three named NOT-READY rows from `282a817` §NOT-READY are now closed with exact, live-verified values.
- **Still-open named:** none from the filemap's NOT-READY tail. Remaining flags are queue-state / in-flight, not filemap defects: R-c rows (basis-HEAD, R-c dispatching — P7 fingerprint set (a)-(d)); BK H5 CHECK-49 flag (IN-FLIGHT, lane f494c190, no doc at HEAD); pointer doc `docs/p3-t45-post-land-recheck-1.md` (LANDED `593bc64` — POINTER-ACTIVE, T4/T5 SEAT-READY: NO, dispatch gate NOT satisfied); T4/T5/T2 remain unlanded (queue-blocked per pointer-doc gates T4-G1..G4 / T5-G1..G4 — R-c 12-canary / T2 / T3 cap 512 + truth 67 / T4 subject+receipt+surface).
- **Verdict: FILEMAP-TAIL-COMPLETE** — 3/3 NOT-READY rows closed; the three named queue-state flags remain explicitly named and cited (none are filemap defects). The BK→T4→T5 legs ride a complete collision map.

*Claims==stat: docs/p3-filemap-tail-1.md*

---
**P3-L2-STAMP-13 (2026-12-02) — filemap-tail-1 landing-errata stamp (append-only, zero-build, own-path explicit pathspec; trio committed b21b669, 0 M; submodule 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Stale lines :13 ("471L; RB_CANARY_MAX 8 @:57; naive CHECK 8 / call-site 7; roster 1..8; no A88C5A36") / :198 ("R-c unlanded RB_CANARY_MAX 8") / :235 ("R-c 12-canary / T2 / T3 cap 512 + truth 67" as still-open flags).
Corrected: driver 616L; RB_CANARY_MAX 12 @:57; CHECK 9 (naive 9); spawn 13/12; roster 1..12; A88C5A36 = 2; R-c 12-canary gate MET (b21b669); trio committed (0 M); T4/T5/T2 remain unlanded (T3 unlanded: cap 256 / label 64 / truth 63).
Re-check: `git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'` -> RB_CANARY_MAX 12; `git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l` -> 616.
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-filemap-tail-1.md:50 needle "title-synth|title-genuine" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-filemap-tail-1.md:122 needle ":54/:6/:55 count==1 each (3 hits across file)" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
