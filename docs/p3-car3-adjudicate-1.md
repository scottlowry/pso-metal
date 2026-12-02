# P3-CAR3-ADJUDICATE-1 — CA-R3 tooth re-adjudication + reseat-v2 card

Date 2026-12-02. Lane: ZERO-BUILD P3-CAR3-ADJUDICATE (paper lane; the sole remaining blocker
on the title chain). Branch main. HEAD at dispatch 1bade09; reseat stop 579217b (P3-RC-RESEAT-1
STOP — PARTIAL: menu 18/19, ONLY CA-R3 fails, 0 MISMATCH, 24/24 ±0 readback PASS, stats law
PASS, page-fnv A88C5A36FCE92E31 PASS, run.sh rc=0). Three dirty trio files
(`host/gx/dl/gx_menu_dl.h` / `host/gx/dl/gx_menu_driver.cpp` / `host/gx/preview/preview.sh`) =
R-c' seat-lane payload + retype + CA-R3 re-anchor: READ-ONLY here (plain-file read), NEVER
edited/staged/reverted. Engine files (`gx_dl.c` / `gx_dl_metal.m` / `gx_dl.h`) never touched —
committed reads via `git show HEAD:` only. Submodule gitlink 8369a016f untouched. Waiver
93f0e5fa held. No kanban. No push. No builds. Claims==stat: this file only.

## 0. One-line answer

**KEEP CA-R3. Re-anchor the plant (do NOT retire the tooth).** The current bind-after-LIST-C
plant is structurally toothless under the landed engine law because it re-binds the SAME chrome
texture after the LIST-C call. The teeth-ful replacement keeps the exact plant identity
("bind moved after the LIST-C call") and the sanctioned re-anchored cell (G-C2, 146,326):
plant a **wrong texture** (the frame's glyph texture) after LIST-C, so the chrome segment's
recorded generation (gen 0, unbound at call time) resolves at draw time to the glyph texture
instead of the real chrome — the chrome-visible cell reads the wrong texel → the forked child
exits rc=9 (want 9). Want rc is UNCHANGED (9); the sampled cell is UNCHANGED (G-C2); the want
table is UNCHANGED (7 retyped cells stay); no other hunk.

## 1. Authorities read (deferred, not re-derived)

- Reseat stop datum `579217b` / docs/p3-rc-reseat-stop-1.md — 18/19, CA-11 rc=4 want 9, 0
  MISMATCH, 24/24 readback, stats law PASS, page-fnv PASS, run.sh rc=0, trio dirty.
- Retype card `docs/p3-rc2-retype-1.md` §5 — the failed prediction: "under bind-after-LIST-C
  it reads residue → trips ✓" for G-C2 — REFUTED by the landed engine (see §3).
- Blast card `docs/p3-multibind-blast-1.md` §5(a) + §6 canary list — CA-R3's original intent:
  bind-order flip = the multi-bind coherence tooth (post-R-c' ids 9–12 CA-R1..4).
- Multibind-stop datum `0d27f31` / docs/p3-multibind-stop-1.md — original CA-R3 rc rows (17/19,
  CA-R3 tripped via interior overdraw under the ORIGINAL wants).
- Landed engine law at HEAD: `gx_dl.c` `gx_dl_call_display_list` records `texgen = g_texgen`
  at CALL time (`u32 vstart = g_vcn, texgen = g_texgen;` then `seg_record`); `gx_dl_flush`
  records one segment per FIFO drain with `texgen = g_texgen`; `gx_dl_set_texture` fills slot
  `g_gen_count`, sets `g_texgen = g_gen_count`, increments `g_gen_count`; `seg_record` fail-loud
  on >8 segments; `gx_dl_set_texture` fail-loud on >8 generations per frame (`g_gen_count >=
  MAX_TEXGEN` → exit(3)); segments + `g_gen_count` reset at the `gx_dl_present` boundary;
  `g_texgen` persists across frames; `gxh_dl_draw` draws each segment with
  `g_tex_store[segs[i].texgen]` (fail-loud if `texgen >= MAX_TEXGEN` or slot empty).
  `gx_dl.h` — `GxhSegment { vstart, nverts, texgen }`; `gxh_dl_set_texture(..., unsigned gen)`;
  segment table resets at present boundary, `g_st`/`frames_presented` cumulative.
- Driver (dirty, plain-file read, 615-line version with retype applied) — drive_rc at :245-256,
  case 11 at :483-494, spawn_canary at :512+, `g_want[]` retyped, RB_CANARY_MAX 12 @:57.

## 2. Why the current plant is toothless under the landed law (structural, not a want error)

Landed law: the segment records `texgen = g_texgen` at the moment of the display-list call.
The current plant (bind_after=1): skips the pre-LIST-C bind; LIST-C records `texgen = g_texgen`
= **0** (initial, never bound this frame); the plant then calls `gx_dl_set_texture(256, 256,
*g_rgba*)` — the REAL chrome texture — which fills slot 0 with the chrome texture and sets
`g_texgen = 0`. LIST-D records `texgen = 0`. The font rebind fills slot 1 (gen 1). Draw:
seg0 (LIST-C) → slot 0 → real chrome; seg1 (LIST-D) → slot 0 → real chrome; seg2 (text) →
slot 1 → glyph. Result is byte-identical to the green path — no sampled cell can observe the
moved bind. The retype card's §5 prediction ("reads residue → trips") is NOT borne out: the
plant fills the very slot LIST-C recorded, with the very texture LIST-C should have used.

## 3. Per-candidate verdicts

### (i) Plant-bind BEFORE LIST-C (wrong texture pre-bind, then real chrome bind, then LIST-D)
- Mechanics: plant binds junk (glyph) before LIST-C → gen 0; LIST-C records gen 0 (glyph);
  real chrome bind after LIST-C → gen 1; LIST-D records gen 1 (chrome); glyph bind → gen 2;
  LIST-B-STR records gen 2. Chrome cells (LIST-C) read glyph → G-C2 trips.
- Honest verdict: **viable**, but changes the plant identity ("bind-before-LIST-C", not
  "bind-after-LIST-C") and needs a junk texture that does not exist in the driver (glyph is the
  only other real texture; a junk/zero texture would need a new static + data). Not minimal.
- Not selected.

### (ii) Plant between LIST-C and LIST-D — wrong texture, sampling a cell only LIST-C covers
- Mechanics: skip the pre-LIST-C chrome bind; LIST-C records gen 0 (initial); plant binds the
  **glyph texture** between LIST-C and LIST-D (the one other real texture in the frame) —
  fills slot 0 with the glyph texture, sets `g_texgen = 0`; LIST-D records gen 0; glyph rebind
  → gen 1; LIST-B-STR records gen 1. Chrome cells (LIST-C) read slot 0 = glyph texture →
  G-C2 (146,326) — chrome-visible, only LIST-C covers it (LIST-D header corner x[50,68], top
  strip y[338,361], body y[361,365], bottom y[365,404] — none cover (146,326)) — reads the
  wrong texel ≠ want 0x00EEFFDB → forked child exits rc=9 (want 9). ✓
- Honest verdict: **SELECTED** — keeps the "bind-after-LIST-C" identity (the bind that should
  be before LIST-C is moved after it), keeps the retype card's sanctioned re-anchored cell
  (G-C2), keeps the want rc (9), changes one plant line + the case-11 message. The plant is
  the SAME drive structure as the current plant — only the wrong texture is bound.

### (iii) Two-plants-swap ordering (swap chrome bind with glyph bind across LIST-C/LIST-D)
- Mechanics: bind glyph before LIST-C, chrome after LIST-C — this is candidate (i) with the
  real chrome texture re-bound. Viable but identical to (i) in teeth and more invasive
  (three binds vs two). Not selected.

### (iv) Declare CA-R3's intent structurally enforced; re-anchor to texgen ring overflow fail-loud
- The ring overflow (`g_gen_count >= MAX_TEXGEN` → exit(3)) is engine-observable and
  driver-side testable (9 binds in one frame → rc 3, stderr "more than 8 texture generations
  in one frame — fail-loud"). BUT it is a different fault law (the ring bound), not bind-order
  coherence. No surviving canary covers bind-order coherence: CA-R1/R2 are geometry swaps
  (TL<->TR u-word, C<->E v-span), CA-R3 is the only tooth for the segment/generation law,
  CA-R4 is a parse-reject leg, CA-1..8 are stream/parse/reorder/swallow/advance/slot-source/
  oldpol. Retiring CA-R3 leaves the multi-bind segment law untested — a real gap. NOT
  warranted; CA-R3 is kept and re-anchored, not retired.

### (v) Retire CA-R3 with a replacement class
- The blast card (§6) and the retype card (§5) BOTH name CA-R3 as the multi-bind coherence
  tooth; no surviving canary covers it; candidate (ii) makes the two authorities coexist.
  Retire is NOT warranted. (If it were: the honest meter delta would be 19/19 → 18/18 with the
  coherence tooth gone — rejected.)

## 4. Cross-check — CA-R1/R2/R4 still trip per 579217b rows

Per 579217b (P3-RC-RESEAT-1 STOP — PARTIAL, verbatim rows):
  CA-R1 (id 9): rc=9 PASS (TL<->TR u-word swap — corner cells read 00778800/001111DB != want 00778800/00EEFFDB)
  CA-R2 (id 10): rc=9 PASS (top-tile<->left-cap v-span swap — edge cells read 00778800/003333B6 != want 003333B6/003333B6)
  CA-R3 (id 11): rc=4 FAIL (want 9) ← this adjudication
  CA-R4 (id 12): rc=2 PASS (GVRT fmt-low 9->8 parse reject)

The hunk below touches only the CA-R3 plant line + case-11 comment/message. CA-R1 (case 9,
samples g_xs[11]/g_xs[12] vs g_want[11]/g_want[12]), CA-R2 (case 10, samples g_xs[15]/g_xs[17]
vs g_want[15]/g_want[17]) and CA-R4 (case 12, parse gate) are untouched — their 9/9/2 rows
hold. Green drive (bind_after=0) untouched — the 24/24 readback and the stats law are
unchanged.

## 5. Exact reseat-v2 hunk spec — gx_menu_driver.cpp CA-11 case

Target file: `host/gx/dl/gx_menu_driver.cpp` (dirty, plain-file read-only, 615-line version with
retype applied — verified line count 615, RB_CANARY_MAX 12 @:57). All needles verified count==1
against the dirty file this turn. Do NOT touch the trio's other hunks or the want table.

**Hunk 1 (REQUIRED — the plant), line 249:**
```
-    if (bind_after) gx_dl_set_texture(256, 256, g_rgba);       /* CA-R3 plant */
+    if (bind_after) gx_dl_set_texture(256, 256, g_font_rgba);    /* CA-R3 plant: glyph bind moved after LIST-C — gen 0 filled with the glyph texture (bind-order coherence leg) */
```
  needle (count==1): `if (bind_after) gx_dl_set_texture(256, 256, g_rgba);`
  (The green path line 246 `if (!bind_after) ...` is a different string — needle unique.)

**Hunk 2 (recommended honesty re-word — comment, lines 483-484):**
```
-        case 11: { /* CA-R3 (rc-slice §5): CI8 bind moved AFTER the LIST-C call —
-                    * chrome cells read pre-bind residue (last-bind coherence leg). */
+        case 11: { /* CA-R3 (rc-slice §5): chrome bind REPLACED by the glyph bind AFTER the LIST-C call —
+                    * chrome segment records gen 0, which the plant fills with the glyph texture
+                    * (bind-order coherence leg; chrome cells read the wrong generation). */
```
  needle (count==1): `case 11: { /* CA-R3 (rc-slice §5): CI8 bind moved AFTER the LIST-C call —`

**Hunk 3 (recommended honesty re-word — TRIPPED message, line 492):**
```
-            fprintf(stderr, "gx_menu CA-R3 TRIPPED: CI8 bind after LIST-C — G-C2 reads %08X != want %08X (residue)\n", got[0], g_want[12]);
+            fprintf(stderr, "gx_menu CA-R3 TRIPPED: CI8 bind after LIST-C — G-C2 reads %08X != want %08X (glyph texture in gen 0)\n", got[0], g_want[12]);
```
  needle (count==1): `G-C2 reads %08X != want %08X (residue)`

**Do NOT touch:** line 491 teeth-guard (`PRESENTED CORRECT — ±0 gate has NO teeth`, rc 4) — it
is the honest no-teeth guard and stays; the spawn_canary line `spawn_canary(11, 9, "CA-R3 TRIPPED");`
(:556) — want rc stays **9**, want line stays **"CA-R3 TRIPPED"** (the case prints exactly that
line on the trip branch); the sampled cell (`g_xs[12]`/`g_ys[12]` = G-C2, 146,326) — unchanged;
the want table (`g_want[12]` = PACK(0,238,255,219)) — unchanged.

**New want rc: 9 (unchanged).** The re-anchor changed the sampled cell, not the rc; the canary
was already rc-9. New plant code: the glyph texture is bound after LIST-C (Hunk 1). No other rc
changes anywhere in the roster (CA-1..12 = 3/3/3/9/9/9/9/9/9/9/9/2 unchanged).

**Meter delta: 19/19 restored.** CA-R3 goes rc=4 FAIL → rc=9 PASS; the menu goes 18/19 → 19/19;
RB_CANARY_MAX stays 12; CHECK 9 stays; the 7 retyped wants stay; the 24/24 readback stays;
0 MISMATCH rows stay; stats law stays (vtxdesc=3 dl_calls=3 verts=100 tris=50 verify_failures=0);
page-fnv A88C5A36FCE92E31 stays; run.sh rc=0 stays.

## 6. Paste-ready reseat-v2 seat goal (P3-RC-RESEAT-2)

> Zero-build-free seat work on the trio (zero builds for the CA-R3 hunk itself — no binary
> touched here; the seat is allowed to BUILD and run):
> 1. Apply the CA-11 hunk above (Hunk 1 required; Hunks 2/3 recommended) to the dirty driver
>    `host/gx/dl/gx_menu_driver.cpp` by exact-needle edits (each needle count==1 before the edit).
>    No other file, no other hunk, no want-table edit, no engine touch.
> 2. Build + run: `make -f host/gx/dl/gx_dl.mk menu` (or the project's standard menu build),
>    then `GX_DL_DEBUG=1 ./build/gxdl/bin/gx_menu` (and `sh host/gx/preview/preview.sh menu 1`).
>    Expect: 19/19 PASS — CA-11 forked child rc=9 want 9, stderr 'CA-R3 TRIPPED'; no MISMATCH
>    rows; 24/24 exact readback PASS; stats law PASS (vtxdesc_cmds=3 dl_calls=3 verts=100
>    tris=50 verify_failures=0); page-fnv A88C5A36FCE92E31 PASS; driver rc=0.
> 3. Non-menu regression legs delta-zero: dl rc=0; logo 13/13; logo-genuine 13/13;
>    frames-genuine 24/24; run_window.sh rc=0; run.sh rc=0 (15 EXIT=0 lines, 14 distinct legs).
> 4. If any leg regresses or CA-R3 does not trip: STOP, re-adjudicate, do not commit.
> 5. Land P3-RC-RESEAT-2: explicit pathspec over EXACTLY the trio
>    (`host/gx/dl/gx_menu_dl.h host/gx/dl/gx_menu_driver.cpp host/gx/preview/preview.sh`),
>    19/19 + run.sh rc=0 + page-fnv PASS in the commit message; identity Scott Lowry
>    <Scott@ScottLowry.net>; no -A, no amend, no push; submodule gitlink 8369a016f untouched;
>    never leave staged content.

## 7. Discipline + claims==stat

- Zero builds/launches here (paper lane). Plain-file reads of the dirty trio only; engine files
  committed reads only; no engine edit; no trio edit/stage/revert; no sibling-doc touch; no
  kanban; no push; no -A/amend; explicit pathspec commit of THIS doc only; submodule gitlink
  8369a016f held; waiver 93f0e5fa held; disc paths never printed; local_assets path-class only.
- Claims==stat: docs/p3-car3-adjudicate-1.md (1 file).
