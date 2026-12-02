# P3-T4B-PRESHEET-1 — rings rung typed: era ring-draw anatomy @pin, rotated-quad builder stacking after T4, a3-HOLD split, canary + zero-pin promise (2026-11-30)

Zero-build pre-sheet (card T4b; budget split per census §5: rings 5 quads = T4b, "E4 not spendable
without a named trip"). Repo HEAD `c317ce5` same-turn (`git rev-parse`; `05aecc9` was start-of-lane HEAD — sibling paper
lanes T2-errata/status/a3-pair/synth-title landed mid-lane, all claims below re-verified at
`c317ce5` this turn); submodule
`external/pso-decomp` reports pin `8369a016f` same-turn (`git submodule status`, checkout + gitlink
untouched). **Every era cite below `git show 8369a016f:<path>` object-level THIS turn**; old-pin
`6b38b53837` cites appear as **[old-pin]** where T4 typed them and this sheet re-anchors at pin.
Companions read in full THIS turn: p3-t5-census-1 (rings→T4b split, 22/23 GXBegin law, stop-3
NONE), p3-t4-presheet-1 (§1 draw-chain anatomy, §2 seat plan `gx_title_dl.h` +
`compose_settled_plate` + `gx_menu_build_list_b` reuse, HOLD list, SG-1..5, E1-E4 law),
p3-title-supply-1 (record/format grammar, `Title_eng` ask, fail-loud synth), p3-brand-knob-1
(loud-SKIP grammar for law-anchored legs, zero-pin receipt form). Host reads `git show HEAD:<path>`:
`gx_menu_dl.h` (full builder grammar), `gx_dl.mk` targets, `preview.sh` :54-55 subject case,
`gx_logo_driver.cpp` L9S2_* macro block. Discipline: zero builds, zero launches, zero disc reads;
disc paths never printed; local_assets path-class names only; own-path add exactly this one file;
no -A, no amend, no push; no kanban; Scott Lowry identity.

## 1. ERA RINGS ANATOMY @`8369a016f` — `TTitleBackground::draw_title_rings` leg

Call site: `src/pso/ui/frontend/TTitleBackground.cpp:133` `draw_title_rings(-120.0f, frame)` —
pass 4 of `render()` `:126-137` (after bg tiles `:130`, pulse `:131`, blend quads `:132`);
`frame++` is the whole update leg (`run_task` `:139-141`). **[post-v5]** free-fn-with-owner →
method retype at v5; tip line numbers stable vs T4's `:73-123` cites, but two supporting defs
MOVED (below).

### 1.1 Leg map (file:line at pin)

| Part | Cite @pin | Fact |
|---|---|---|
| `draw_title_rings` | `src/pso/ui/frontend/TTitleBackground.cpp:73-123` | angle `:80-87`; color `:88`; `q.ux=q.vx=0` `:89-90` (set once, all 5 quads); `set_additive_blend` `:91`; `begin_screen_draw(1)` `:92`; `bind_title_texture_list` `:93`; ring1 tex 11 `:94-101`; ring2 tex 12 `:102-109`; orbitals `:110-120` (loop `i<3`, no re-bind — orbitals ride tex 12 from `:102`); `end_screen_draw` `:121`; `set_default_alpha_blend` `:122` |
| angle derivation | `TTitleBackground.cpp:80-87` | `lobby_global_flags&2 ? (s32)((frame<<16)/450.0f) : (u32)(frame<<16)/900` ; `&1 ⇒ angle = -angle` — title boot path flags cleared (`clear_lobby_global_flags` `:152`) ⇒ typed law = **θ(f) = ⌊(u32)(f<<16)/900⌋** integer division, forward (T4 open-Q 3 stands) |
| angle table | `src/pso/render/gjSystem.c:234-250` (def; formula `:245`) **[old-pin]** T4 cite `:233-245` | 65536 pairs, `angle = (3.14159203f*(f32)j)/65536.0f`, `j = 2i` → table[i] = full-turn pair; `sin_table_lookup`/`cos_table_lookup` decls `include/pso/math/AngleLookup.h:18-19`, asm bodies `src/pso/math/SinCosTable.cpp:16-22` (orig_asm inc files not in tree; wrap = `&0xFFFF` per `AngleLookup.h:6-7` comment — full pair table, no quarter fold) |
| `rotate_title_background_quad` | `TTitleBackground.cpp:55-68` | corner math, §1.3 |
| `draw_rotated_quad` | `src/pso/ui/window/ScreenQuadDraw.cpp:62-109` **[post-v5]** (T4 cite `src/pso/ui/window/TWindowSubStatusDisp_803DEE6C.cpp:67-118` [old-pin] — file retired by v5 split; body law identical, spot-verified this turn) | `GXBegin(0x80, fmt4, 4)` + 4×(POS3F32/CLR1U32/TEX2F32); same wire shape as `draw_textured_quad_at_depth` `ScreenQuadDraw.cpp:37-57` → census stop-3 NONE stands at pin |
| `set_draw_texture_and_color` | `ScreenQuadDraw.cpp:116-119` | `load_list_texture(idx,0,0,0)`; `constant_material_color = ((color&0xFFFFFF)<<8) | (color>>24)` — ARGB→RGBA numeric rotate |
| `calc_pulse_flash_color` | `src/pso/render/render_util.cpp:185-201` **[old-pin]** (T4 cite `:186-202`) | trapezoid, §1.4 |
| constants | `TTitleBackground.cpp:20-21` | `ring_offsets[3][2] = {{-137,-79},{137,-79},{0,156}}`, `ring_center = {320,220}` |
| `TitleQuad` struct | `include/pso/ui/frontend/TTitleBackground.h:36-42` | f32 slots `[0]=x,[1]=y,[2]=z,[3]=bx,[4]=by,[5]=cx,[6]=cy,[7]=pad_1C,[8]=u,[9]=v,[10]=uw,[11]=ux,[12]=vx,[13]=vh` |

### 1.2 Rotation math (verbatim, both helpers)

`rotate_title_background_quad(quad, center, angle, radius)` `:55-68`:
```
sin_r = radius * sin_table_lookup(angle);  cos_r = radius * cos_table_lookup(angle);
q->x  = 0.5f*(sin_r - cos_r) + c[0];       q->y = -((0.5f*(sin_r + cos_r)) - c[1]);
q->bx = cos_r; q->by = sin_r;              q->cx = -sin_r; q->cy = cos_r;
```
Square of side `radius` centered on `c`, edge-b = (cos_r, sin_r), edge-c = (-sin_r, cos_r).
`draw_rotated_quad(q)` `:62-109` walk (slot names from §1.1 table):
```
z  = -1.0f/q[2];  color = (u32)constant_material_color;   // FIFO POS = coord*z (era pre-scale;
v0 = (q0, q1)                      uv (q8,  q9)           // host X1 deviation emits FINAL
v1 = v0 + (q3, q4)                 uv (q8+q10, q9+q11)    // screen coords, z word era-baked,
v2 = v1 + (q5, q6)                 uv (…+q12, …+q13)      // per gx_menu_dl.h header law)
v3 = v0 + (q5, q6)                 uv (q8+q12, q9+q13)
```
**UV-slot law (typed, do not "fix"):** struct order is `uw,ux,vx,vh` — the FIFO reads
`[11]=ux` as v-delta of edge-1 and `[12]=vx` as u-delta of edge-3. Rings keep `ux=vx=0`
(`:89-90`) ⇒ axis-aligned uv square `(u,v)→(u+uw,v+vh)` with u along edge-b, v along edge-c.

### 1.3 Per-quad geometry table (all 5, era order)

| # | tex | name | angle fed | radius | center | uv window | q[2] → wire z-word |
|---|---|---|---|---|---|---|---|
| 1 | 11 | `f512_mahoujin` | `-θ` | 430 | (320,220) | `(0,0)+0.83984375²` (=430/512) | `-1/(depth)` → **0xC2F00000** (-120.0f) |
| 2 | 12 | `f512_mahoujin_b` | `+θ` | 178 | (320,220) | `(0,0)+0.34765625²` (=178/512) | `-1/(1+depth)` → **0xC2EE0000** (-119.0f) |
| 3-5 | 12 | `f512_mahoujin_b` | `-θ*2` | 104 | orbit `+θ` | `(0.349609375,0)+0.203125²` (=179/512,104/512) | `-1/(2+depth)` → **0xC2EC0000** (-118.0f) |

Orbital center law `:115-116`: `pos = (320 − ox·cos θ + oy·sin θ, 220 + ox·sin θ + oy·cos θ)` over
`ring_offsets[i]`. Counter-rotation pair: ring1 = −θ, ring2 = +θ, orbitals orbit +θ while spinning
−2θ. Period: θ(900) = 65536 ≡ 0 → **one full revolution per 900 frames (15 s @60 Hz)**; Δθ = 72-73
units/frame (floor division, non-accumulated).

### 1.4 Color/alpha law + explicit RGB5A3 flag split (a3 discriminator pending)

`calc_pulse_flash_color(0,0x58,0x73, frame,300,150,165,180)` (`render_util.cpp:185-201`):
`phase = f%300`; outside [150,180] → base; rise `t=(phase−150)/15` (150→165), fall `t=(180−phase)/15`
(165→180); per channel `c = (u8)((f32)(255−c)·t + c)` (u8 truncation store). Returns ARGB
`0xFFRRGGBB`; after the §1.1 rotate the **wire CLR numeric = 0xRRGGBBFF**:

| phase | 149/150 | 155 | 160 | 164 | 165 | 170 | 175 | 180/181 |
|---|---|---|---|---|---|---|---|---|
| CLR numeric | 0x005873FF | 0x558FA1FF | 0xAAC7D0FF | 0xEEF3F5FF | 0xFFFFFFFF | 0xAAC7D0FF | 0x558FA1FF | 0x005873FF |

(symmetry is law: same denominator both flanks; full 30-phase enumeration seat-side machine work,
T4 SG-3 grammar — boundary ulps never hand-extended.)

**Flag split (task-mandated):**
- **Law-free, typed fully:** the CLR numeric word path (integer rotate + f32 trapezoid, §1.4) —
  touches NO RGB5A3 bank; alpha constant 0xFF on all 5 ring quads (no wave leg here — that is
  record 0xA only); additive blend `set_additive_blend` = BP-register → T4 §5 B1 opaque-deviation
  policy governs (CPU-composite model, no new C in `gx_dl.c`/`gx_dl_metal.m`).
- **HOLD-a3 (placeholder, §3):** ring **texel decode** — `f512_mahoujin`/`f512_mahoujin_b`
  (tex 11/12) formats live only in the archive GVRT (supply §2: no format in title source);
  CI8/CI4 with fmt-2 TLUT routes through `gxh_tlut_rgba8` RGB5A3 polarity + 3-bit texel alpha
  composing multiplicatively with the CLR word (H-1/H-2). Every ±0 pixel gate on ring art is
  a3-touched ⇒ HOLD-a3. Geometry/word/color-numeric legs above are format-agnostic at word level
  and stay typed (a3-impact §2 split, census stop-3 grammar).

### 1.5 Worked LIST-B, f=0 identity pose (BE32 sheet notation; `W()` + raw color per
`gx_menu_dl.h:31-39` law; 1 cmd + 24 content + term + 7 pad = 32 words per quad):

```
ring1 (tex 11): 0x84000400,
 W(0x42D20000),W(0x40A00000),W(0xC2F00000),0x005873FF, W(0),W(0),                    /* (105,5) */
 W(0x4405C000),W(0x40A00000),W(0xC2F00000),0x005873FF, W(0x3F570000),W(0),          /* (535,5) */
 W(0x4405C000),W(0x43D98000),W(0xC2F00000),0x005873FF, W(0x3F570000),W(0x3F570000), /* (535,435) */
 W(0x42D20000),W(0x43D98000),W(0xC2F00000),0x005873FF, W(0),W(0x3F570000), 0, pads  /* (105,435) */
ring2 (tex 12): corners (231,131)(409,131)(409,309)(231,309) z=0xC2EE0000, uv (0,0)+0.34765625²
orbitals: (405,89)(509,89)(509,193)(405,193) | (131,89)(235,89)(235,193)(131,193) |
          (268,324)(372,324)(372,428)(268,428)  z=0xC2EC0000, uv (0.349609375,0)+0.203125²
```
Machine-derived from §1.2-§1.4 THIS turn by stdlib f32 mirror of `gjSystem.c:245` table +
`TTitleBackground.cpp:55-68` — the typed words ARE the two-source witness (rb/rbcd §3 law).

## 2. BUILDER SPEC — `host/gx/dl/gx_title_dl.h` (T4 §2 planned file; hunks stack-after-T4)

`gx_title_dl.h`/`gx_title_driver.cpp` are ABSENT at HEAD `c317ce5` (ls same-turn — T4 seat not
landed). All needles below are **[after-T4] quote-anchors into T4's landing shapes**; intake
stop-condition: **any anchor absent or ambiguous at seat-time HEAD ⇒ STOP that hunk, re-anchor
from these quotes at current HEAD (brand-knob §8-1 grammar); never edit blind.**

- **B1 — table mirror (reuse, do not rebuild):** T4's SG-3 `sin_mirror`/`cos_mirror` over the
  `gjSystem.c:245` formula (needle: T4's table-build helper in `gx_title_dl.h`). T4b extends
  nothing — same table, wrap `&0xFFFF`.
- **B2 — `gx_title_rotate_quad(f32 *q, f32 c0, f32 c1, s32 angle, f32 radius)`**: verbatim
  §1.2 lines from `TTitleBackground.cpp:55-68` (mirror the u8*/f32* pun as a plain f32 array;
  slots per §1.1 table). Pure f32 — no format/a3 dependency.
- **B3 — `gx_title_build_rotated_list_b(u32 *d, const f32 *q, u32 CLR)`:** `z = -1.0f/q[2]`;
  emit `0x84000400` then v0..v3 per §1.2 walk with X1 deviation (coords FINAL screen space,
  3rd word = `W()` of era-baked z, CLR raw — identical conventions to `gx_menu_build_list_b`
  `gx_menu_dl.h:93-109`, cloned shape, no edit to that live-zone file); term + pad to
  `GX_MENU_LISTB_WORDS` (32). Wire stays quad-only (`gx_menu_dl.h:6-8` law; T4 stop-7 governs).
- **B4 — `gx_title_ring_lists(u32 *d, s32 frame)`:** θ per §1.1 angle law; CLR per §1.4 trapezoid
  (mirror of `render_util.cpp:185-201` incl. u8 truncation); fills 5 consecutive 32-word lists in
  era order tex11(−θ,430), tex12(+θ,178), 3×tex12(−2θ,104, orbit centers §1.3).
- **B5 — driver hunk (`gx_title_driver.cpp`, T4 plan):** insert B4 emission + plate binds between
  T4's blend-quad-8 leg and menu record-0xA leg (era order T4 §1.6/T5 §1); tex 11/12 bind rides
  T4's `compose_settled_plate` slice regime (needle: T4's blend-pass emission tail).
  Non-0xA texids fail loud on synth (supply §4) — ring slices bind only under `title-genuine`.
- **B6 — zero mk/preview delta:** rings ride T4's `title:` target + `title-synth`/`title-genuine`
  subjects; `gx_dl.mk` and `preview.sh` UNEDITED by this lane (dispatch family :54-55 is T4's).

## 3. GATE SKETCH — era-order notes + structural pixel gates (law-free only)

**Ring note-vector per frame** (extends T4 §1.6 state-0 vector between blend and menu):
`m:add-blend, sd:begin(1), ld:texlist-bind, q[tex11 z-120], q[tex12 z-119], q×3[tex12 z-118],
sd:end, m:default-blend` → **+5 GXBegin, 20 verts, 160 FIFO words/frame**; total title vector
restores **22 idle / 23 pulse-window** (T4 lands 17/18 with rings disclosed-absent — T4b closes
to census §5 numbers). Angle progression: θ=⌊f·65536/900⌋, identity at f≡0 mod 900.

| Gate | Anchor (all from §1 typed law; zero self-anchoring) | Teeth |
|---|---|---|
| **SG-R1 identity** | f=0 (and f=900) corner coords+uv == §1.5 worked words, bit-exact | wrong radius/uv/z breaks exactness |
| **SG-R2 quarter-turn order** | f=225 (θ=16384): v0(ring1)=(105.0002,435.0002) vs v0(ring2)=(408.9999,130.9999), ±1e-3 f32 (PPC-libm ulp slack; identity anchors stay bit-exact); corner SET self-similar — the walk ORDER is what's gated | sign-swap ⇒ ≥430 px displacement |
| **SG-R3 half-turn orbit** | f=450: centers (183,299)/(457,299)/(320,64) ±1e-3; orbital quads axis-aligned again (−2θ≡0) | wrong orbit law moves centers ≥200 px |
| **SG-R4 walk stats** | +5 GXBegin/20 verts as above; `clrpos_flushes==0`; tex-bind seq 11,12,12,12,12 | missing/reordered quad trips |
| **SG-R5 color byte vector** | CLR stream over 300 frames == §1.4 mirror incl. ramp anchors {150:0x005873FF, 165:0xFFFFFFFF, 180:0x005873FF} | off-by-one window trips |

**HOLD-a3 placeholder rows** (loud-SKIP grammar brand-knob §2 H5 — each prints its own
`CHECK(1, "…SKIPPED…")`, meter denominators identical, never silent-pass): (i) ring texel ±0
pixel cells; (ii) TLUT RGB5A3 polarity on tex 11/12 decode; (iii) 3-bit texel alpha ∘ CLR-word
composition. Unhold = a3 discriminator verdict AND `Title_eng` bytes (H-1/H-2).

**Owner-image ask (no new staging item):** ring eyeball rides T4 §4's existing ask — PSO EP1 US
title footage + `Title_eng.prs` (supply §3, one item). No title footage exists today (T4 §4
absence assertion stands); until then structural gates only, no ±0 era-pixel cell gate claimed.

## 4. CANARY — planted wrong-rotation-order trip

Plant `+θ` at ring1 (tex 11) instead of `−θ` (one-line builder variant, seat-run): SG-R2/Sg-R3
MUST fail at f=225/450 (v0 jumps (105.0,435.0)→(105.0,5.0), 430 px). **Canary-of-canary:** SG-R1
identity CANNOT detect the swap (squares self-similar at θ=0) — the trip proves the rotation-point
anchors carry the teeth, mirroring T4 SG-3 "a gate that cannot fail is decoration" law. Second
planted trip (seat picks one): emit orbitals before ring2 — SG-R4 tex-bind sequence trips.

## 5. RECEIPTS — zero-pin-move promise

T4b edits ONLY T4's own planned files (`gx_title_dl.h`, `gx_title_driver.cpp`). Untouched, hence
pinned byte-identical after this lane: composite family sha **`c5dbc75d…bbdf2fb`/18011 B**,
capture `d5ede9bb…`/29799 B, canvas `0da56e92…`/12082 B, L9-C2 raster fnv `0x40CAE59E0D47FF9C`,
G1/H1/F1 fnv family (brand-knob §6 list); the **`L9S2_*` census macros**
(`gx_logo_driver.cpp:495-507`: `L9S2_X0/X1/Y0/Y1/FLAG/CLUS_MIN/PITCH_MIN/YMIN/SOLID_MIN/WCORE`)
and all 33 L9S2 sites — that driver file is never opened by this lane. Meters unmoved: hg3 63/63,
menu 13/13, frames 24/24, settled pair 25/25, run.sh, logo-genuine 13/13. Any move = collision
STOP, disclose, revert, never re-pin blind (brand-knob §8-2).

## 6. EVENTS, STOPS, OPEN QUESTIONS

**Events: target 1, cap 2.** E1 = rings land in ONE event after T4 (B1-B6 hunks + SG-R1..5 +
canary run + green receipt). E2 held ONLY for a named trip (per T4 §6 E4 discipline). Rings do
NOT re-open T4's budget; T4 receipt's ring-omission disclosure closes at E1.

Stops (any ⇒ STOP, receipt, never paper over):
1. T4 unlanded at intake ⇒ T4b does not start; this sheet stays authority as-is (H-3 grammar).
2. Any [after-T4] needle (§2) absent/ambiguous ⇒ STOP that hunk; re-anchor from quotes at seat
   HEAD; drifted range without mapped twin ⇒ pin-flag receipt (census stop-4 grammar).
3. Era cite drift at intake re-read vs `8369a016f` (esp. T4-filed [old-pin] cites §1.1) ⇒ STOP
   that slice only.
4. a3 discriminator convicts ⇒ SG-R1..5 UNAFFECTED (word-level law-free); HOLD-a3 rows stay
   skipped (census stop-3).
5. Any ring emission needs a wire shape beyond fan/quad (it must not — body read at pin THIS
   turn) ⇒ STOP, re-datum (T4 stop-7).
6. Byte-green suite drift or §5 pin move ⇒ revert, report.
7. Driver-side pump / blend-stage temptation ⇒ STOP (T5 stop-5, T4 §5 policy).

Open questions:
1. Pulse shares tex 12 with ring2/orbitals: plate-slice dedupe under `compose_settled_plate`
   (same texture, three uv windows) — seat call, T4 slice regime expected to cover.
2. Initial `frame` residue (`TTitleBackground.cpp:146-149` comment: era frame starts as heap
   word) — host ctor zeroes ⇒ phase-0 start; owner eyeball tolerance only, no gate.
3. Long-run wrap: this sheet types f∈[0,900] period; `(u32)(f<<16)` beyond f=32768 wraps — captures
   stay within period, no law question tonight.
4. Canary variant choice (sign-swap vs order-swap) — seat picks one, must print its trip line.

Discipline: zero builds, zero launches; era reads object-level @`8369a016f` (submodule checkout +
gitlink untouched, verified same-turn pre+post of reads); [old-pin] `6b38b53837` appears only via
T4's cites, re-anchored at pin THIS turn; host cites `git show HEAD:<path>` at repo HEAD
`c317ce5` same-turn; disc paths never printed; local_assets path-class names only, bytes never
committed; no kanban; own-path add exactly one doc; no -A, no amend, no push.
*Claims==stat: docs/p3-t4b-presheet-1.md*

---

**P3-T4B-STAMP-1 (2026-12-02) — reaudit-1 queued rows 1/2/4/5 (append-only, zero-build, own-path explicit pathspec; committed reads only; trio committed b21b669, 0 M — the single `host/` M at fire time is `host/bringup/gen_ladder9_trial.py`, NOT trio, never read/touched; submodule gitlink 8369a016f untouched; in-flight sibling docs untouched; no -A/amend/push/kanban/builds; Scott Lowry identity).** Re-verified at HEAD `51c812f`. No landed text rewritten.

1. **Trigger predicate — RE-VERIFIED FALSE; T4b stays PARKED (row 1).** Gates @HEAD `51c812f` (same-turn `git log --grep`): `^P3-T2-SEAT-1` 0 hits; `^P3-T3-SEAT-1` 0 hits; `^P3-BRANDKNOB-LAND-1` 0 hits; `^P3-T6A-SEAT-1` 0 hits; `^P3-T4-SYNTH-1` 0 hits. Title surface 0 (`ls-tree HEAD host/gx/dl/ | grep -c title` → 0; `gx_dl.mk` `title:` → 0; `preview.sh` `title` → 0; `GX_TITLE_SYNTHETIC` → 0 lines). R-c reseat LANDED (b21b669, 19/19) but does NOT unblock T4b. Re-arm at T4-synth landing (`^P3-T4-SYNTH-1`) — not earlier.
2. **§5 meter cites SHIFT — C3/C4 (row 2).** Presheet §5 "hg3 63/63, menu 13/13" STALE: menu **19/19** (b21b669 LANDED — run.sh rc=0, 19/19; RB_CANARY_MAX 12 @:57; CHECK file-grep 9; spawn 13/12; A88C5A36 = 2; driver 616L; preview.sh 342L). hg3 **63 truth / 64 label** (T3 unlanded — `g9_log` 256 @:28; intake grep, NOT the written 63). Stop-6 drift check must run against the intake grep, not the written 63. Unchanged, not re-derived (reaudit §4): frames 24/24, settled pair 25/25, run.sh, logo-genuine 13/13 (Δ0). Cite: `git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'` → RB_CANARY_MAX 12; `grep -c 'CHECK('` → 9; `git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'` → 63; `grep -c 'CHECK('` → 64.
3. **SG-R4 scope conflation — recorded (row 4).** Presheet §3 SG-R4 row reads as: stats-law (synth-partial — +5 GXBegin/20 verts, `clrpos_flushes==0`) + tex-bind seq 11,12,12,12,12 (genuine-only, OUT of synth-scope — t4synth-arm §2a/§2b, intake §2 STILL GATED #2). Do NOT claim SG-R4 as a synth-scope leg; synth-scope = SG-R1/R2/R3/R5 (4 legs). Cite: reaudit §5; intake §3 k4 machine count (5 legs incl. SG-R4 = 13 post-genuine-landing total).
4. **R-c reseat LANDED — premise STALE, corrected (row 5).** "3 dirty trio files" premise STALE: trio committed (b21b669, 19/19, run.sh rc=0). `git status --porcelain -- host/gx/dl/gx_menu_dl.h host/gx/dl/gx_menu_driver.cpp host/gx/preview/preview.sh` → EMPTY (0 M). RB_CANARY_MAX 12 @:57; driver 616L (`git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l`); preview.sh 342L (`git show HEAD:host/gx/preview/preview.sh | wc -l`); tail-anchor inert (new-header path EV-7; no `gx_title_dl.h` — `ls-tree HEAD host/gx/dl/ | grep -c title` → 0; `gx_menu_dl.h` never opened by this lane).

*Claims==stat: docs/p3-t4b-presheet-1.md*
