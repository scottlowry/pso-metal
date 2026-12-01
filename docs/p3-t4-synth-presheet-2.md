# P3-T4-SYNTH-PRESHEET-2 — T4-synth-subset seat pre-typed: SG-1 era-cite adjudication machine-first @8369a016f (T4 HOLD → CLEARED), string-anchored byte hunks with re-grep-at-seat duty, meter rows, stops, SEAT-READY verdict (2026-12-01)

Zero-build pre-sheet (card t4-synth-presheet-2). Repo HEAD `9e752df` verified same-turn
(`git rev-parse --short HEAD`; HEAD moved twice mid-lane by doc-only sibling lanes — lane-start
read `9c38494`, final read same-turn `9e752df`; all host reads `git show HEAD:<path>`, working
tree never read). Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` same-turn
(`git ls-tree HEAD external/pso-decomp`; checkout never read). Sheets consumed IN FULL this
turn: p3-t4-presheet-1, p3-t4b-presheet-1, p3-t45-intake-1, p3-t45b-intake-1, p3-synth-title-1,
p3-link-surface-audit-1, AGENTS.md; sections: p3-t5-census-1 (full), p3-meter-ledger-1 §0/§2-§6,
p3-repin-426-6 §6-§8, p3-repin-426-5 §2, p3-synth-epi-1 §5, p3-t23-intake-1 receipt rows,
p3-repin-426-6-seat-stop-1 (v9 mandate). Era reads: object-level `git show` at BOTH pins via
subprocess (blob hashes + line alignment; @8369a016f for all tip content; old-pin
`6b38b53837` blobs read ONLY to adjudicate T4's own STALE-PIN cites — same method t4-presheet-1
§"Companions" and synth-title-1 used; submodule checkout + gitlink untouched). Discipline: zero
builds, zero launches, zero capture runs, zero disc reads; disc paths never printed;
local_assets path-class names only; own-path add exactly this one file; no -A, no amend, no
push, no kanban; Scott Lowry identity; 13 dirty v6 files + untracked build/ dirs untouched.
Prior presheets stay authority for what they typed; this sheet adds adjudication + seat-paste
hunks, and SUPERSEDES only: T4 §1 STALE-PIN status (resolved here) and the link-surface-audit
T4 HOLD row (CLEARED).

## 1. T4 HOLD ADJUDICATION — every era cite T4 consumes, machine-first @`8369a016f`

Method: per file, blob-hash compare `6b38b53837:path` vs `8369a016f:path` same-turn; for
BLOB-DIFF files, per cited range: verbatim substring re-anchor, else best-offset line-align with
diff disclosure. `==` = blob-identical (all T4 cites valid as-written at tip).

| Era file (T4 cite) | blob old→new | Verdict @tip |
|---|---|---|
| `include/pso/math/AngleLookup.h` (:6-19) | `06300b5e7` == | **STABLE** |
| `src/pso/math/SinCosTable.cpp` (:16) | `d467d8297` == | **STABLE** |
| `src/pso/render/gjSystem.c` (:233-245 table formula) | `c42d2ef54` == | **STABLE** |
| `src/pso/render/ScreenPrimitiveDraw.cpp` (:22/:27) | `a70ea003a` == | **STABLE** (`setup_blended_textured_draw` @:27 confirmed) |
| `src/pso/ui/frontend/TTitleScene.cpp` (:57-215 SG-1, :287, :289-317, :348-352, :353-355, :361-373, :58, :119, :171) | `5377022c6`→`a60f8a7fe` | **MOVED, all re-anchored** — §1.1 below |
| `src/pso/ui/TTitleMenu.cpp` (:35-37…:137) | `c266ee3d9`→`c7162fa17` | **MOVED +1, typed bodies law-identical** — §1.2 |
| `src/pso/ui/frontend/TTitleBackground.cpp` (:16-17…:152) | `ae89fd6cc`→`37b040199` | **STABLE-LINE, sig retype** — §1.3 |
| `src/pso/ui/frontend/TitleBackground.cpp` (:18-41, :43-52 SG-1, :54-60) | `b03278ab3`→`35eb5592e` | **MOVED −7** — §1.1/§1.4 |
| `src/pso/ui/TitleTextures.cpp` (:22-45 overlay, :64-66 bind) | `7752af383`→`135b9e49e` | **STABLE-LINE**: `TUnk_804EE470::render`→`TTitleLogo::render` SAME :22-45 (22/24 lines verbatim; only `TParticleCtrl::begin/end_effect_render`→free); :64-66 **STABLE** |
| `src/pso/render/ChunkMaterialState.cpp` (:191-196) | `14740d726`→`da2562d05` | **MOVED→:190-195** verbatim |
| `src/pso/render/render_util.cpp` (:186-202, :286, :289) | `215f2ee1b`→`fca16f09c` | **MOVED→:185-201 / :277 / :280** verbatim (t4b §1.1 pin numbers confirmed) |
| `src/pso/system/task/TObject.cpp` (:146-153 render_nodes) | `19676d092`→`570e3af7a` | **MOVED→:143-150**, 7/8 lines: `FOREACH_NODE(…)` macro → spelled-out `for` loop — expansion-equivalent, walk order unchanged |
| `src/pso/ui/frontend/DrawLine.cpp` (:42 `render_pass`) | `d5b3e588c` → ABSENT | **DELETED**; gate law survives: `TMainTask::get_render_pass()` call sites grep-live @tip (`TCameraCtrl.cpp:334` et al.); T4 §1 prose cite only — NO synth-subset leg consumes it |
| `src/pso/unk/TLobby_80228154.cpp` (:32-107) + `TLobby_801E2F94.cpp` (:49-53) + `include/pso/unk/TLobby_80228154.h` (:21-24) | all → ABSENT | **DELETED, successors verified same-turn**: `draw_screen_sprite`→`src/pso/map/FloorTransition.cpp:31`; `draw_with_camera`→`src/pso/render/ScreenSpriteDraw.cpp:48`; union→`NJS_COLOR` (lives `include/pso/system/NinjaTypes.h` grep-hit @tip) — exactly T4 §1.5 [post-repin] + link-audit §1 rows |
| `src/pso/ui/window/TWindowSubStatusDisp_803DEE6C.cpp` (:67-118, :121-125) | `ffedaebfd` → ABSENT | **DELETED, successors verified same-turn**: `draw_rotated_quad`→`src/pso/ui/window/ScreenQuadDraw.cpp:62`; `set_draw_texture_and_color`→`:116` — t4b §1.1 pin numbers confirmed |
| `include/pso/unk/text_803DA798.h` (:11-15), `src/pso/unk/text_803DD5E0.cpp` (:302-361) | both → ABSENT | **DELETED — H-1 HOLD-prose only** (GVRT fmt law, pixel-side). NO synth-subset leg consumes; H-1/H-2 stay bytes-gated (t45 §2) |

### 1.1 SG-1 tables — the HOLD leg, resolved

`TTitleScene.cpp` (tip `a60f8a7fe`), all four promoted payloads machine-verified same-turn:

| Table | old-pin range | tip range | Byte verdict |
|---|---|---|---|
| `title_texture_entries` names (incl. `f256_ad` @:58→**:57**) | :57-79 | **:56-78** | **VERBATIM** (substring match) |
| `title_sprite_frames[46]` (incl. `[10]` = `{256,32,0,0,0,0,255,31,0,0}` old :119 → tip **:112**) | :109-156 | **:102-149** | **VERBATIM** (slice-equal) |
| `lobby_record_table[46]` | :161-208 | **:152-199** | **NORM-IDENTICAL**: every row byte-equal after `TITLE_SPRITE_TEXTURE_LIST` → `&title_texture_list` spell-out (#429 class, `reinterpret_cast` dropped — semantics identical); record-10 row `(193.0f,338.0f)` old :172 → tip **:163** |
| `title_texture_filename_table` | :213-215 | **:203-205** | **VERBATIM** |
| `title_background_tiles[8]` (`TitleBackground.cpp`) | :43-52 | **:36-45** | **VERBATIM** (substring match) |

**Sheet erratum disclosed:** T4 §1.4 cites record-10 at old `:171`; at old-pin bytes that line is
record-9 (`352,172`); the `(193,338)` row is old `:172` / tip `:163`. Typed PAYLOAD unaffected
(the LIST-B words in T4 §1.4 are correct); cite-number only.

Other TTitleScene cites re-anchored (prose/chain legs, no seat bytes): `:287` render-empty →
**:272** verbatim; `:289-317` run_task → **~:274-302** (t5-census §2 flags confirmed; body diffs
= `set_fallback_main_phase(2)`→`MAIN_PHASE_TITLE`, `request_main_phase(3)`→
`MAIN_PHASE_OPENING_MOVIE` enum spell-out + bool simplification — values identical);
`:348-352` → **:333-337** verbatim; `:353-355` ctor children → **:338-340** (= `new
TTitleLogo(tl_clipout)` @:340, link-audit row confirmed); `:361-373` view override →
**:346-358** verbatim.

### 1.2 `TTitleMenu.cpp` @tip (all +1)

:35-37→:36-38 (`TLobby::` prefixes dropped → free `draw_with_camera`/`get_record`); :46-55→
:47-56 (F2 row: `!= 0` guards dropped, operands identical); **:53-54 wave leg → :54-55
VERBATIM** (SG-3 formula bytes survive untouched); :81-123→:82-124 (40/43; deltas =
`TParticleCtrl::begin/end_effect_render`→free ×2, `TLobby::draw_with_camera(TLobby::get_record
(0xA)…) 0xA,0x22`→free-call spell-out @:95); :90-95→:91-96; :97-116→:98-117 VERBATIM; :118-121
→:119-122; :125-138→:126-139 VERBATIM.

### 1.3 `TTitleBackground.cpp` @tip — stable lines, retyped sigs

All T4/t4b cites hold at the SAME line numbers; deltas are signature-shape only (t4b §1
[post-v5] note machine-confirmed): :25 pulse def / :55 rotate / :73 rings — free-fn-with-`owner`
→ method (`(s32 owner,…)`→`TTitleBackground::…(…)`, `saddr`→`s32` @:76, owner args dropped
:100/:108/:118); :126-137 render — `TParticleCtrl::begin/end`→free, `(saddr)this` args dropped;
:79-85 angle / :88 color / :139-141 run_task **VERBATIM**; :16-17 constants→:14-15; :146-149→
:147-150; :152 `clear_lobby_global_flags` no longer at :152 (call-site law survives — prose leg,
T4 open-Q 3 unaffected). Wire payload of every ring/pulse/rotate quad T4 types is unchanged.

### 1.4 `TitleBackground.cpp` @tip — −7 shift

:18-41 `draw_title_background_quads` → :11-34 (22/24; deltas = `void *`→`NJS_TEXLIST *` param
spell-out + dropped `static_cast` — #429 class); :31-37→:24-30 VERBATIM; :43-52 tiles→:36-45
VERBATIM; :54-56 layer→:47-49 (sig spell-out); :59-60→:52-53.

**VERDICT: T4 HOLD (link-audit "conditional re-anchor + pixel gates") — era re-anchor condition
CLEARED at `8369a016f`.** Every needle T4's synth subset consumes is STABLE or MOVED-with-mapped
twin, all tip numbers typed above; zero cite lacks a twin; pixel-gate half of the HOLD row was
never a T4-paper blocker (bytes-gated, t45 §2). t45-intake §1 STALE-PIN row → resolved.
T4 §6 stop-4 (v5-mid-seat needle loss) cannot fire at seat: gitlink FROZEN @`8369a016f`
(pin-bump = row-B only, held for #432 per `2a1b37d`/`0e04f03` via t45b §4).

## 2. BYTE-TYPED HUNKS — synth-subset legs, STRING-ANCHORED (v9 lands code BEFORE this seat)

Heads-up honored: v8 STOPPED (426-6 seat datum), v9 will land code changes before this seat
runs ⇒ **every old side below is a unique needle TEXT, never a line number; re-grep count==1 at
seat HEAD is MANDATORY before any paste** (stop-3-class law; brand-knob §8-1 grammar). All
count==1 checks below ran same-turn at HEAD `9e752df` via `git show HEAD:<path>`.

**H-A NEW `host/gx/dl/gx_title_dl.h`** — old side: file ABSENT (verified: `git ls-tree HEAD
host/gx/dl/` zero title entries; same check re-run at seat). Payload = promoted tables re-
extracted at seat from `git show 8369a016f:…` per §1.1 tip ranges (adopt tip spell-outs:
`&title_texture_list`, tip line numbers); + SG-2 concrete LIST-B (t4 §1.4 words, `0xAARRGGBB`
= tint alpha per wave); + B2/B3 rotated-quad builders (t4b §1.2/§2 law — word-level, synth-legal
as builder+memcmp, NO ring emission); + sin/cos mirror (gjSystem.c:233-245 formula, not libm).
**H-B NEW `host/gx/dl/gx_title_driver.cpp`** — old side: file ABSENT (same-turn verified, re-run
at seat). Frame composition over `gxh_dl_draw_plate` (`gx_dl.h:96-102`); `GX_TITLE_*` env law
(supply §5; `GX_TITLE_SYNTHETIC=1` REQUIRED, banner receipt `SYNTHETIC title supply — NOT era
art`, t23 :140; `GX_TITLE_SLICES` intentionally UNSET, synth-title §5); blink frames via
`GX_TITLE_EXIT`; `title-genuine` subject = exit-3 loud-UNAVAILABLE while supply census 0/12;
`bound == min(21, count)` law; B1 opaque-deviation policy (t4 §5), CPU-composite additive, ZERO
new C in `gx_dl.c`/`gx_dl_metal.m`; ring/pulse/blend/banner emissions GATED (non-0xA texids
unbound → fail loud, supply §4).
**H-C `host/gx/dl/gx_dl.mk`** — old needles (each count==1 @HEAD): line `menu: $(BIN)/gx_menu`
and line `$(BIN)/gx_menu: $(OUT)/gx_menu_driver.o $(OUT)/gx_dl.o $(OUT)/gx_dl_metal.o \\`; new
side: `title: $(BIN)/gx_title` row + `$(BIN)/gx_title: $(OUT)/gx_title_driver.o $(OUT)/gx_dl.o
$(OUT)/gx_dl_metal.o \\` block cloning menu-row grammar (`:33` law), same link-object family,
**no `INPUT_OBJS`** (T5 stop-5). Zero `title:`/`INPUT` hits verified @HEAD.
**H-D `host/gx/preview/preview.sh`** — old needles (each count==1 @HEAD): `:54`
`case "$SUBJECT" in window|dl|menu|logo|logo-genuine|frames-genuine) ;; *)`; `:6`+`:55`
`# usage: preview.sh <window|dl|menu|logo|logo-genuine|frames-genuine> [iterations=3]` (two
sites, both rewritten identically); new side: `title-synth|title-genuine` appended to the case
alternation + both usage strings; dispatch block per t4 §2 (separate driver binary, shared
subject grammar, census OQ-5). `:59-60` OUTDIR law UNEDITED (verified @HEAD, md5 family stable).
**Collision law: brand-knob (queue row 6) rewrites the SAME `:54-55` lines if it lands first —
first-lander law, later lane re-anchors by needle quote, never line number (t45 §1, t45b
stop-5). At seat: grep current case line, splice titles into whatever alternation is live.**
**H-E T4b-subset gates (SG-R1/R2/R3/R5)** — no separate file hunks; ride H-A/H-B as builder +
memcmp legs; [after-T4] needles = H-A/H-B shapes above; HOLD-a3 (i)(ii)(iii) land as loud-SKIP
CHECKs (denominators identical, brand-knob §2 H5 grammar); SG-R4/B4/B5 emission = genuine-only,
OUT (t45b stop-8).

**v8/v9 batch surface (from 426-6 §6 + 426-5 §2 + 426-6-seat-stop-1 §v9 mandate):** NEW
`host/bringup/include/dolphin/mtx/GeoTypes.h`, `dolphin/mtx.h`, `docs/p3-repin-426-6-linked-
probe.sh`; MOD ladder7_run_prelude.h, ladder9_trial_prelude.h, ladder6_tex_prelude.h,
ladder5_tex_prelude.h, ladder5_seam.cpp, ladder5_test.cpp, hg3_trial_seam.cpp, hg3_walk_seam.cpp,
hg3_heap_supply.cpp, ladder7_seam.cpp, ladder7_test.cpp, `host/input/include/pso_input.h`,
input.mk:25-26, vi_branch.mk:48; REGEN gen_ladder6_slices.py glue×5 + pump manifest
`input_slices.sha256`; v9 §3 adds `vi_era_harness.h:49` + `vi_branch_driver.c:41`. **All surface
= `host/bringup/**` + `host/input/**` + `build/waivers/**` ⇒ ZERO overlap with T4 surface
(`host/gx/**`).** Named non-file overlaps: (a) waiver sha `d4382fcd…`@HEAD → `93f0e5fa…` rides
v8/v9's one disclosed commit — T4 seat GREPS it (whichever is committed at seat HEAD), never
owns it (C6 law, re-verified @HEAD this turn: `d4382fcd0659357f`); (b) v8 §5 linked probe GREEN +
battery = precondition (t45b stop-2); (c) **T6a (row 7, before T4 row 8) moves `gx_dl.mk` link
rows + driver :90 stub — SAME FILE as H-C, different zone: re-grep H-C needles post-T6a**;
(d) brand-knob preview.sh same-line zone (H-D).

## 3. METER EXPECTATIONS (ledger §5 3-line card format; k4 rows carried from t45b §2/§3)

```
T4-synth-subset @intake: RE-GREP ALL at seat HEAD post-v8/v9+post-T2/T3+post-T6a (stop-3):
  expected hg3 truth 67 / label 68 (ERRATA-3 +4 grammar; LIVE @9e752df = 63/64 — T3 seat
  UNLANDED, intake greps govern), menu 14/14 printf, driver naive 42, frames 24/24·37/37·
  25/25, k4 0 (gx_title files absent — re-verify at seat) — ALL Δ0 at this landing; k4 truth=
  printf / label=naive grep of new title files (+1 per CHECK-macro decl); land k4 = 11
  (SG-1/2/3/5 + SG-R1/2/3/5 + HOLD-a3×3) or 12 (+SG-4-partial) — PINNED at landing receipt (OQ-1).
MUST NOT: §4 pins (c5dbc75d…/18011B · d5ede9bb…/29799B · 0da56e92…/12082B · gitlink 8369a016f ·
  waiver BOTH d4382fcd@HEAD/93f0e5fa@post-v8 — grep, never either-move · L9 fnvs · supply goldens ·
  L9S2_* · run.sh 14×EXIT=0) — any move = collision STOP; hg3/menu/driver/frames meter drift
  (stop-6 re-anchored); no ±0 era-pixel cell gate, no rings/SG-R4 emission, no title-genuine
  pixel claim (supply 0/12/13); T5 row carries k4 +1-2 ⇒ terminal 12-14 pinned at T5 receipt.
MAY: NEW gx_title_dl.h + gx_title_driver.cpp; gx_dl.mk `title:` row (needles §2 H-C); preview.sh
  title subjects (H-D, post-brand-knob needle re-anchor); title suite 0→11/12; CPU-composite
  additive model per t4 §5 policy.
```

## 4. STOP CONDITIONS

Carried t45b §2 stops 1-8 VERBATIM (1 T2/T3-unlanded seat-order · 2 v8-unlanded/probe-not-green
· 3 post-v8 re-grep governs · 4 SG-1 era re-anchor — DISCHARGED by §1, seat still re-extracts
same-turn · 5 preview.sh brand-knob first-lander needle law · 6 Title_eng absent ⇒ pixel legs
fail-loud SKIP · 7 §4 pin move ⇒ STOP+revert · 8 ring emission out of scope), PLUS:
9. **Era-art gate STOP:** no `Title_eng.prs/.gvm` bytes (supply 0/12/13) ⇒ synth legs ONLY;
   synthetic silhouette NEVER substitutes owner pixels; no placeholder in an owner-judgment
   frame (t45 §2, census stop-1/T5 stop-1).
10. **`GX_TITLE_SYNTHETIC` receipts law (t23 :140, synth-title §3/§5):** synthetic archive
    accepted ONLY with `GX_TITLE_SYNTHETIC=1` + `bound == min(21, count)`; receipt MUST print
    `SYNTHETIC title supply — NOT era art`; `GX_TITLE_SLICES` stays UNSET; synth artifact never
    counts genuine in any gate receipt. Missing banner on a synth-path receipt = STOP.
11. **Era re-extraction drift at seat:** any §1.1 tip-range byte re-extracted at seat HEAD ≠ the
    table above (possible only via pin bump = row-B, which is itself a MUST-NOT) ⇒ STOP that
    slice, pin-flag receipt (census stop-5 / v5 stop-#24 grammar).
12. Any t4 §6 stop 1-7 that fires stays fireable (stop-1 = card stop-1; stop-6 suite drift;
    stop-7 wire-shape surprise).

## 5. SEAT-READY VERDICT

**SEAT-READY: YES — at current pin `8369a016f`.** The SG-1 tip re-anchor (the era side of the
link-surface T4 HOLD) CLEARED machine-first: zero unmapped needles, all tip ranges typed, wave/
table/geometry payloads byte-identical. Every synth-subset leg is byte-typed with string-anchored
old sides. The seat will TYPE, not discover.
**Named blockers (queue preconditions, not paper gaps — each is a carried stop, all expected
resolved before this seat runs per morning-pack rows 6-8):** (B1) v8/v9 batch landing incl.
linked-probe GREEN (stop-2 — v8 STOPPED at 426-6 datum; seat MUST NOT start on a red baseline);
(B2) T2/T3 SEATS landed (stop-1 — live datum: g9_log cap still 256, hg3 truth still 63, zero
TTitleMenu host hits, all re-verified @HEAD this turn); (B3) brand-knob first-lander state at
seat HEAD for H-D needles + T6a state for H-C needles (stop-5/(c)); (B4) k4 11-vs-12 pinned only
by the landing receipt (OQ-1). No blocker is era-side.

Discipline: zero builds, zero launches, zero capture runs; era reads object-level `git show` at
`8369a016f` + old-pin blobs only for the adjudication diff itself; submodule checkout + gitlink
@`8369a016f` untouched (verified same-turn pre+post of reads); host reads `git show HEAD:` at
`9e752df`; disc paths never printed; local_assets path-class names only; no -A, no amend, no
push, no kanban; Scott Lowry identity; 13 dirty files + untracked build/ dirs untouched.
*Claims==stat: docs/p3-t4-synth-presheet-2.md*

## 6. ERRATA — P3-BACKHALF-RECONCILE-1 fold (append-only; needles re-verified count==1 @HEAD `31c7042` this turn)

- **E4 (landing-receipt contents addendum):** the T4-synth-subset landing receipt MUST print,
  beside the k4 11/12 grep figure (B4), the **SG-3 wire-stream golden**: `fnv1a64` of the
  concatenated color0 byte stream f=0..120 plus per-anchor-frame emission-list fnvs (f=0/30/60/90/
  119/120) — this is the sole baseline the T5 seat's §2 wire-stream gate greps (p3-t5-presheet-1
  §2/§6 assumed this promise; previously one-sided). Zero meter/hunk change: k4 stays 11/12,
  terminal 12–14 at T5 receipt; synth-artifact honesty law (stop-10) unchanged — golden is a
  wire-stream figure, never an era-pixel claim.
Claims==stat (this fold): docs/p3-t4-synth-presheet-2.md (append-only, zero builds, gitlink untouched @`8369a016f`).
