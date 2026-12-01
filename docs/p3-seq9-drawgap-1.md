# P3-SEQ9-DRAWGAP-1 — draw-side fidelity spec: LINEAR@CLAMP sampling + native settled plate (card t_drawgap, R-d draft, ZERO-BUILD)

Repo HEAD `01fe997`; era pin `6b38b53837` (submodule untouched; all era cites inherited
from `docs/p3-seq9-era-draw-1.md` §1–§4, object-level at the pin). Every host cite below
was re-opened same-turn by this lane at HEAD — but concurrent lanes move tips: the seat
lane MUST re-anchor each line number against current HEAD before typing.

**Status change (integrator relay, 2026-11-29): this card is the PRIMARY fix path.**
Card t_seq9fix (SEQ9 build seat) returned STOP: no decode-law defect exists — a 40+
variant bisection found the 13-px comb in the RAW CMPR index bytes (literal white rows
at ~13-texel pitch = baked era gloss artwork), and the owner reference carries the same
structure at its own capture scale. The seat committed nothing; its on-disk receipt is
pending — the numbers below are this lane's independent same-turn scan of the untouched
owner reference, not a restatement of the narrative.

## 0 — Owner-reference scan (gate anchor; sha256 `b7e84aa5…bc2c98`, working copy machine-local)

Stdlib PNG decode + datum §1 census metric (per-row `min(r,g,b)>=200` frac across the
blue bbox `b>r+40, 70<b<250, g<b`; flag `>=0.5`). Image 1054×570, blue bbox 627×211
@ (210,189)–(836,399).

| measurement | value |
|---|---|
| flagged pale clusters | {189–193} {224–227} {259–262} {365–367} {399} |
| cluster-start gaps | 35 / 35 / 106 / 34 px |
| gap ÷ 13 texels | **2.62–2.69 px/texel** — reference gloss pitch = 13 texels ✓ STOP premise |
| inter-band baseline (non-flagged rows) | pale-frac median 0.2105, max 0.4848 |
| core white-frac (rows r,g,b≥240) per cluster | 0.912–0.938 / 0.641–0.643 / 0.392–0.485 / 0.522–0.536 |
| shoulder rows (flank every cluster, ≥1 per side) | pale 0.47–0.92 (jumps with band) but white 0.08–0.44 ≈ baseline |
| shoulder/core white ratio | 0.15–0.48, never > 0.50 |
| vertical band-edge softness (strongest cluster, ±2-row window, per-column intermediate luma) | **0.9305** (348 soft / 26 hard) |

Read: each gloss band = soft white core (2–3 ref rows ≈ 1 texel row) + AA shoulder rows
on both sides; the transition is a RAMP (93% of columns carry intermediate levels), not a
step. The port's nearest 1:1 draw emits the same 13-texel pitch as binary 2-row pure-white
pairs with baseline-flush flanks — that hard-edged rendering of era-true data is what the
owner sees as "glitchy lines". (Horizontal-contour AA was NOT measured this turn; only the
vertical leg above.)

## 1 — Gap table: era law vs port draw (filter + offset rows are ROOT-CAUSE)

| property | era law @6b38b53837 | port current @HEAD | gap / verdict |
|---|---|---|---|
| **min/mag filter** 🔴 | MIN LINEAR + MAG LINEAR — `GXInitTexObj` defaults (GXTexture.c:181/184/203, conv :283-285), NO `GXInitTexObjLOD` on the logo chain (GinjaDrawUtil.cpp:107-126) | Metal sampler Nearest/Nearest (gx_dl_metal.m:172-175) AND shipped TEXN fragment uses `tex.read(uint2)` — sampler ignored entirely (gx_dl_metal.m:139-145) | **ROOT-CAUSE of complaint 2**: nearest emits hard binary gloss rows; LINEAR (with fractional placement, next row) yields core+shoulders |
| **sample alignment** 🔴 | ~2px global constant offset (port-proven integer 1:1 up to it; era-draw §2, driver :1255-1263 L9-S1(A)) | integer 1:1, texel centers hit exactly (`(i+0.5)*RW/g_tex_w`, driver :1002-1003) | **ROOT-CAUSE co-factor**: at exact integer 1:1 bilinear ≡ nearest — the era's fractional offset is what ACTIVATEs the LINEAR blend (era-draw §3) |
| wrap | CLAMP/CLAMP literal args (GinjaDrawUtil.cpp:122; GXEnum.h:182-187) | ClampToEdge (gx_dl_metal.m:174) | OK |
| texel format path | CMPR GPU fetch (fmt word 0xE, GXEnum.h:151); no CPU unpack | CPU `gxh_cmpr_expand_ti8x8` → RGBA8 upload (driver :995-996; gx_logo_clut.h:206; gx_dl_metal.m:182-190) | pinned deviation (acceptable: same decoded texels feed sampling; GPU CMPR not required for the fix) |
| slice composition | 8 spatial tiles/brand EVERY frame, fixed rects `title_background_tiles[8]` (TitleBackground.cpp:43-52, 58-60), 640×512 clipped at 480 | one slice per present, slots {0,8} (driver :991); native mosaic exists ONLY as CPU composite (L9-C2 :1144-1178), presented via superseded 256² canvas dup 2.5×/1.875× (L9-G1 :1180-1226) | **ROOT-CAUSE of complaint 1** ("just the S"): no subject presents the settled 8-quad plate |
| resolution/canvas | native 1:1 pixel rects, nothing scaled (era-draw §2) | SEQ-3 canvas regime stretches a 256² texture over 640×480 (driver :1224-1226) | forbidden for the settled artifact (era-draw §5) |
| phase set | SEGA→ST→ADX, tex_base 8/16/0 (era-draw §1) | SEGA leg only (`GX_FRAMES_EXIT`, driver :1102) | ST/ADX plate draws missing (spec §2.5) |
| phase timing | ledger fade-in 32 → hold 61 → fade-out 32 ticks (era-draw §1; driver :1544-1549); settled frame = any hold tick, alpha 0 | CPU-model fade leg exists (:1556-1597); no env ends a run on the settled plate | **GX_FRAMES_SETTLED=1 hook missing** (spec §2.6) |
| modulate / clear | white 0xFFFFFFFF, opaque 1-stage GX_MODULATE; clear black (era-draw §1/§4) | color0 white passthrough (driver :381), clear {0,0,0,0} (:386, :1145) | OK |

## 2 — Change spec (typed by a BUILD SEAT lane; nothing here is implemented)

### 2.1 LINEAR sampler state (gx_dl_metal.m)
Beside `g_smp` (:172-175) create `g_smp_lin`: `MTLSamplerMinMagFilterLinear` min+mag,
`ClampToEdge` S/T. Select via env `GX_DL_FILTER=nearest|linear` (default `nearest` —
keeps every existing ±0 readback gate byte-identical: L7-P1 :801, L8-P1, L9-G1). Bind the
selected state at :219.

### 2.2 Sampling fragment variant (gx_dl_metal.m)
The shipped TEXN body (:139-145) is `tex.read`-based — no sampler path. Add a
`GX_DL_FILTER=linear` fragment body using the ALREADY-PROVEN vector form
`tex.sample(smp, in.uv)` (FSHOP=3 body, :75-79 — same MSL lowering the P2-AQ note at
:50-56 blesses; do NOT use scalar read overloads). Gate: linear regime only; nearest
regime keeps the read() body so the ±0 instruments stay in the failure-surface-free path.

### 2.3 GX filter-mode mapping (host seam documentation)
Add the mapping table as a comment at the sampler site (no new era seam needed — the logo
chain never calls `GXInitTexObj`; `host/psosh_gx.h:105/122/135` tags it BLOCKING-GPU for
the later AR path): `GX_LINEAR→MTLSamplerMinMagFilterLinear`,
`GX_NEAREST→Nearest`; `GX_CLAMP→ClampToEdge`, `GX_REPEAT→Repeat`, `GX_MIRROR→MirrorRepeatOnce`
(GXEnum.h:182-187 values). Era default state (LINEAR/LINEAR/CLAMP/CLAMP) ==
`GX_DL_FILTER=linear` + existing ClampToEdge.

### 2.4 Fractional global offset (driver + era-draw §3 dependency)
LINEAR at integer alignment ≡ nearest — the blend needs the era's ~2px fractional offset.
Spec: env `GX_LOGO_OFF_X/Y` (float, default `2.0/0.0` PLACEHOLDER — exact fractional part
must be calibrated against the reference before the gate lands; open question Q1) applied
to the settled plate quad rects. Half-texel law: with `sample()`, uv=0 maps to texel
CORNER (Metal) vs texel CENTER (GX); at 1:1 quad size, offset quad corners by −0.5 px and
keep uv 0..1, or inset uv by 0.5/w — pick ONE, document at the site, verify with the seam
leg (§3 G3).

### 2.5 Native settled-plate composition (driver; era-draw §4 law)
New helper `compose_settled_plate(tex_base)`:
- 8 quads at the `seq_tiles` rects (table already verbatim in driver :1107-1111),
  per-slice texture = the slice's CMPR expansion (existing `gxh_cmpr_expand_ti8x8` :995),
  white modulate, alpha 0, drawn in ONE frame.
- Pipeline reality: one `gxh_dl_draw` = one texture (gx_dl_metal.m:205-233; gx_dl.c:315)
  and one present per render_tick. Era structure = 8 separate GXTexObj (CLAMP per slice —
  NO cross-slice blend at x=256/512 seams). Options, in preference order:
  (a) **texture array**: `g_tex_arr[8]` + per-vertex tex-index attr, `sample()` with
      dynamic index (Metal-native, era-exact clamp semantics; shader+vertex-stride change);
  (b) 8 encodes under one pass descriptor, `setFragmentTexture` per draw, present once
      (touches gxh_dl_draw signature only);
  (c) CPU-assembled 640×480 atlas (reuse L9-C2 loop :1148-1161) — REJECTED as era-faithful
      default: bilinear across internal slice seams is a law the console never applied;
      admissible only as the nearest-regime instrument path (it's already L9-G1's CPU twin).
- Batch budget fine: 8 quads = 16 tris / 32 verts vs MAX_TRIS 4096 / MAX_VERTS 2048
  (gx_dl.c:72-73). Non-square texture needs TEXN generalized to TEXW/TEXH
  (gx_dl_metal.m:136-137; driver header-peek square law :604-608 — extend, don't drop).
- Pad handling: e05..e08 blank 128² strips ARE drawn (era draws all 8; zero ink —
  era-draw §4, dup-hash F5) → right column x=512..640 + bottom 32 rows of e08 clipped at
  480 (L9-C1 :1138-1140 geometry checks transfer to the new leg verbatim).
- ST/ADX phases: same helper at tex_base 16 (st_logo01..08) / 0 (gc_adx01..08)
  (gbix macros :216-222; era-draw §1 table) — out of SEQ9's SEGA-only preview scope but
  the helper must take the base as an argument so the boot-order phases land free.

### 2.6 GX_FRAMES_SETTLED=1 (driver + preview.sh)
- Driver: inside the L8 block (after :1101, sibling of the `GX_FRAMES_EXIT` gate :1102),
  when set: the LAST `render_tick` presents the §2.5 settled plate at native 640×480,
  LINEAR@CLAMP when `GX_DL_FILTER=linear`, no canvas-dup stretch (SEQ-3 forbidden,
  era-draw §5). The existing `GX_DL_DEBUG` dump hook (:1635-1637) then emits the settled
  backbuffer to the PPM the preview subject already converts (preview.sh:212, 270-304).
- preview.sh: add an inheritance/log line beside the `GX_FRAMES_EXIT` block
  (:148-150) — grammar identical, fail-closed local_assets posture unchanged
  (:129-146; supplies stay the `GX_LOGO_GVR/GVP` + `GX_FRAMES_GVM/SLICES` files in the
  `host/bringup/local_assets/` path-class).
- Expected artifacts: `$OUTDIR/logo_dump-iter<i>-<stamp>.png` (OUTDIR outside repo,
  :57-58) + optional window-id PNG (:284) when TCC preflight passes.
- Owner-eyeball pair: run ONCE per regime (`GX_DL_FILTER=nearest` then `linear`) so the
  two settled plates go to the owner side-by-side — that closes open question Q1 without
  extra build events (same binary, env-only difference).

## 3 — Gate plan (thresholds ONLY from §0's owner-reference scan + recorded L9-S3 footage-class anchors; NO comb-ABSENCE leg)

**Retired by premise update:** any gate demanding the 13-px gloss rows be absent (this
card's earlier draft direction, and the SEQ8 L9-S2 tolerance reading "osc<=2" that pinned
the bug as rejectable). Under the STOP verdict the gloss IS era content; the L9-S2 legs
A/B/C in the driver (:1309-1383) need re-derivation toward the same band-character target,
and the forked planted-stripe canary's FORCED-PALE corruption model (:1354-1372) must be
re-pinned so "plant gloss" is no longer its notion of corruption — replacing it is seat
work, meter below.

| leg | instrument | threshold | source |
|---|---|---|---|
| G1 band PRESENCE+pitch | §0 census on the settled preview: flagged rows (≥0.5) cluster at pitch 13±1; ≥3 clusters inside ink band rows 177–275 (era-draw §4) | fails on absence or off-pitch | ref (13-texel pitch) |
| G2 band CHARACTER | per cluster: core row pale-frac ≥ (inter-band median + 0.30); ≥1 flank row per side with pale ≥ (core − 0.35) AND white-frac ≤ 0.50 × core white | shoulder/core white ratio cap **0.50** | ref (max measured 0.48; baseline med 0.2105) |
| G3 ramp softness | vertical band-edge per-column intermediate-luma fraction (strongest cluster ±2-row window) | ≥ **0.90** (ref 0.9305; nearest-1:1 emits ~0 by construction) | ref |
| G4 capture-model collapse | L9-S3 analog on the settled plate: 2-row box average + deterministic ±1 noise (driver :1394-1410) → comb pale-vs-blue blue-mean delta | ≤ **140** AND post-model seam zero-frac == **0.000** exactly | recorded L9-S3 anchors (:1428), footage-class |
| G5 plate geometry | four quadrants inked (stroke crosses x=256 on 45 rows; boundary edge sums 0 — L9-S1(B) :1266-1271), x=512 pad column zero-ink, e08 rows clipped at 480 (L9-C1 :1131-1137) | as measured | era law @pin |
| G6 field/chroma | white field ≥ 0.90 of visible, R-dominant ≤ 16, B-dominant ≥ 150 (existing L9-U1 caps :1458-1473, re-measured on the new settled present) | unchanged | owner footage-class |
| canaries | planted nearest-regime present (binary gloss rows) MUST fail G2+G3; planted canvas-dup present MUST fail G5 seam/zero-frac (existing L9-S1 canary grammar :1304-1307) | fail-loud | derived from legs |

Gate-proof artifacts keep the render-QA rule: eyeball verdicts go to the capture-model
PNG (G4), never the raw digital frame alone.

## 4 — Landing order & build-seat attribution

| step | files | seat? | notes |
|---|---|---|---|
| R-d1 filter regime | host/gx/dl/gx_dl_metal.m (sampler, fragment variant), gx_dl.h/.c (TEXW/TEXH, GX_DL_FILTER plumbing) | BUILD SEAT | env-gated; default nearest keeps all current gates green — this step alone must leave run.sh green |
| R-d2 settled plate | host/gx/dl/gx_logo_driver.cpp (compose helper + GX_FRAMES_SETTLED leg) | BUILD SEAT | needs owner Q1 answer or lands env-parameterized (§2.6 pair-run) |
| R-d3 preview hook | host/gx/preview/preview.sh (inheritance line) | BUILD SEAT (tiny) | same event as R-d2 |
| R-d4 gate rewrite | gx_logo_driver.cpp L9-S2 region + §3 legs | BUILD SEAT | cap ≤2 events (R-d1; R-d2+3+4) |
| R-d5 docs | SEQ9 receipt errata pass (t_erratapass running; this card's §1 rows feed it) | zero-build | no seat |

Conflict note: t_seq9fix STOPPED without committing (no driver/clut edits on disk at this
HEAD); the running t_erratapass lane is EXCLUDED from driver/clut files per its brief, so
R-d2/R-d4 own those files cleanly. Re-anchor every line number above at typing time.

## 5 — Open questions (not findings)

1. **Owner regime call (gating):** accept nearest sampling + capture-model presentation,
   or implement LINEAR@fractional-offset sampling (§2.1–2.4)? Spec makes both runnable via
   one env; the side-by-side settled plates decide. Era-draw §3/§Q4.
2. Exact fractional part of the ~2px global offset (needs reference-scale calibration;
   2.0/0.0 placeholder).
3. Texture-array vs per-draw-bind for the 8-slice plate (§2.5 a/b) — seat judgment on
   shader churn; atlas (c) inadmissible for the LINEAR gate path (cross-slice blend).
4. `header.flags` provenance + y-orientation + `present_interval` — carried unchanged from
   era-draw §6 (Q1/Q2/Q6); re-confirm at the settled preview.
5. ST/ADX phase previews: in scope for R-d only as helper base-arg (§2.5); no preview
   subject spec'd yet.
6. L9-S2 disposition: replace or re-derive legs A/B/C toward §3 (seat lane of t_seq9fix's
   successor decides; meter here).

## 6 — Addendum (integrator relay, owner GO received): present-path deflicker + build authorization

**Owner GO (this session, explicit):** implement the real Metal path — LINEAR sampler +
settled plate + deflicker at present — in ONE build-seat event; owner judges the actual
render, not CPU proxies. R-d1+R-d2+R-d3 land together; R-d4 gate rewrite rides AFTER the
owner eyeball (gates derive from the owner reference, and the render must be judged
first).

**New era finding (integrator, post-lane): the era boot present path runs a DEFlicker.**
`get_render_mode_for_tv_format` (gjSystem.c:214-218) maps every TV format to an IntDf
mode: VI_NTSC→`GXNtsc480IntDf`, VI_PAL→`GXPal528IntDf`, VI_MPAL→`GXMpal480IntDf`.
Object verbatim at the pin (GXFrameBuf.c:42-44): vfilter = **{8, 8, 10, 12, 10, 8, 8}**
(sum 64) — a 7-tap vertical smoothing applied at every EFB→XFB copy via
`GXSetCopyFilter` (GXFrameBuffer.h:29). Plain 480i (`GXNtsc480Int`, :46-48) uses
{0,0,21,22,21,0,0} — the Df suffix IS the smoothing. The port has zero equivalent.

**Scope into R-d2/R-d3:** env-gated `GX_DL_DEFLICKER=1` (default off — every ±0 gate
stays green) applying the verbatim 7-tap/64 kernel vertically to the presented/dumped
settled plate. Simplest faithful form: CPU post-filter inside the `GX_DL_DEBUG` dump
hook path on the settled frame (row-domain, zero Metal churn); the row-domain filter
does NOT address column-edge raggedness — that is R-d1's LINEAR sampler. Both are in
scope per the GO.

**Integrator CPU-proxy datum (context only — NOT the acceptance artifact):** with the
verbatim kernel, SEGA letter-region column-spike 15.98→15.85 (deflicker alone;
row-domain as predicted), +0.3-texel tent 13.16; ref 3.66 (ref includes capture-chain
upscaling a 1:1 CPU proxy cannot replicate). Owner verdict on the proxy stack: "just
making it blurry" — proxies overstated softness and still showed the gloss stripes.
Expected GPU truth: tight ~1px AA transitions (LINEAR @ fractional offset), stripes
REMAIN soft (era-true artwork, present in the owner reference at 13-texel pitch).

## 7 — Owner eyeball verdict (2026-11-30): acceptance regime = NEAREST; §5 Q1 resolved

Artifacts: settled plate re-rendered on the FIXED decode at HEAD `17ef3e4` (t_decodfix,
CMPR row-byte index bits now MSB-first), `preview.sh frames-genuine 1`, OUTDIR outside
repo (`/tmp/tdf_pair3`, named per dayclose nit), rc=0, logo suite 25/25 PASS. Three legs shown to owner: (1) linear+GX_DL_DEFLICKER,
(2) linear+0.3-texel offset, (3) nearest. Owner, verbatim: "none of them have the vertical
banding now. 1 is blurry. 2 and 3 look almost the same. can't decide which of 2 and 3 is
better looking. i think 3 is a little sharper and best."

Resolved:
- **§5 Q1:** accepted presentation regime = **NEAREST settled plate** (GX_DL_FILTER
  default unchanged). LINEAR stays as env-gated capability, not the owner look.
- **GX_DL_DEFLICKER rejected as look** ("blurry") — permanent default-off; code kept.
- t_decodfix's bit-order diagnosis externally confirmed: zero vertical banding on all
  three legs by the owner's own eyes.
- §5 Q2 (fractional offset) moot for acceptance — nearest-vs-linear visually near-tied
  on a flat panel; placeholder stands until a scale-calibration need appears.

R-d4 typing duty (conflict flagged, NOT resolved here): §3 G3 threshold ≥0.90 ramp
softness fails by construction under nearest ("nearest-1:1 emits ~0", G3 row) — either
keep G3 as a LINEAR-regime capability leg (measured under GX_DL_FILTER=linear, decoupled
from the acceptance regime; RECOMMENDED) or re-anchor it to nearest-plate metrics.
G4/G5/G6 legs pass on the nearest fixed-decode plate (delta 100.4 / zero-frac 0.000 /
U1 caps — datum §8); G1/G2 dispositions ride §8 + this line for R-d4.

Zero builds; this file only; disc paths never printed; own-path add; no -A/amend/push.

## Deviations introduced

None — zero builds, zero launches, one doc (own-path add). Owner reference scanned as the
untouched original (stdlib decode, no re-encode, no repo decoders); disc paths never
printed; local_assets by path-class + tracked-name only; all host cites re-opened
same-turn at HEAD 01fe997.
