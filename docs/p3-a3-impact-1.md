# P3-A3-IMPACT-1 — RGB5A3 polarity+scaling impact-scope census (zero-build, 2026-11-30)

Impact census ONLY — no recommendation, no adjudication. Discriminator pending owner/hardware
evidence per `docs/p3-rgb5a3-witness-1.md` (conviction: landed `gxh_rgb5a3_rgba8` sign-bit
polarity INVERTED vs 4-witness external consensus; scaling floor-vs-bitrep ±1 deltas). HEAD
`2b1f969` verified same-turn; landed law re-read `git show HEAD:host/gx/dl/gx_logo_clut.h`
(:51-64, byte-identical to witness §2); submodule gitlink `external/pso-decomp` @`6b38b53837`
untouched. All ext-law numbers below computed THIS turn by stdlib python on untouched
`local_assets` path-class bytes (`hyouji_a.gvp`, `sinbd.gvr`, `b256_menutext01_e.GVP`,
`logo_e.gvm`+slice table); grounding proof: the same mirror reproduces landed anchors
`3FEBC95CA3096AB4`/`75E6E1F3C5B61E26` AND dead rc-slice anchors `924D6BE10A84FFE4`/
`34A90D91CE9B171B` byte-exact. Three ext variants counted where they differ: **XF** =
ext-order+floor (= sheet-port), **XC** = ext-consensus (bit-rep scaling), **L** = landed (status quo).

## 1. Callsite + twin census (complete)

Direct C callsites of `gxh_rgb5a3_rgba8` — **3**:

| # | site | feeds |
|---|---|---|
| C1 | `host/gx/dl/gx_logo_clut.h:116` (inside `gxh_tlut_rgba8` fmt==2) | all TLUT fmt-2 decode |
| C2 | `host/gx/dl/gx_logo_clut.h:249` (`gxh_cmpr_block_rgba8_le5a3_canary` pal[0]) | L9-U3 planted canary |
| C3 | `host/gx/dl/gx_logo_clut.h:250` (same, pal[1]) | L9-U3 planted canary |

Transitive consumers of `gxh_tlut_rgba8(fmt2)` — **3 expanders / 5 binary call sites**:

| # | site | gate/anchor fed |
|---|---|---|
| T1 | `gx_logo_clut.h:125` `gxh_pal8_clut_expand_lut` → `gx_logo_driver.cpp:813` | L7-C1E (skipped vacuous in genuine regime); `:927` L7-P4 flat-canary |
| T2 | `gx_logo_clut.h:141` `gxh_pal8_clut_expand_ti8x4` → `gx_logo_driver.cpp:828` | **the signboard display surface** → L7-P1/P2/P3/P4, logo-genuine 13-leg suite, accepted board render |
| T3 | `host/gx/dl/gx_menu_dl.h:237` `gxh_ci4_expand_ti8x8` → `gx_menu_driver.cpp:131` | **R-b menu font** → 11-cell ±0, CA-7 trip cells, PASS line prose |

Law-bearing twins (branch on bit15, NOT decode reimplementations):
`host/bringup/f7_language.cpp:232` (era `TLanguageFontPalette.cpp:19-28` inversion transform,
verbatim) + `host/bringup/font_test.cpp:1334` (its test mirror) — see §5-Q2;
`gx_logo_clut.h:67` `gxh_rgb565_rgba8` explicitly non-branching (separate CMPR law, untouched);
`ladder6_logo_prelude.h:136` / `ladder5_gx_defs.h:51` enum declarations only.
Python mirrors in docs/receipts — **5**: rc-slice §1a (XF, its anchors proven DEAD),
rc-retype §1 (L), witness §4 (all three), `gx_menu_driver.cpp:209` comment-receipt (L, cell
retype), chrome-colors §2/§3 code-literal table (L-computed).

## 2. Flip vs invariant under the ext law (machine-counted)

**FLIPS — 8 hard C literal wants** (all menu-side; no hardcoded fnv wants exist in host code):
gx_menu_driver.cpp g_want T1/T7/T8 `0xF6EEDEFF`→`0xBBBBBFFF` (3, idx3 `0x7BBB`);
g_ca7_want all 3 (idx3 cream→gray; idx2 red `0xA40000FF`→`0x000000B6`; idx1 black→α-only
`0x000000FF`→`0x00000000`). C1/C2/C3 R-a carry + T2–T6 idx0-white: unchanged. Font bank
15/16 entries change RGBA under XF/XC (only `0xFFFF` agrees).

**FLIPS — 32 of 34 rc-retype §2/§3 slots** under XC (XF: 33/34): bank `5430FC25`→`40A37C89`
(XF: revives `C9EA0308`), box `75E6E1F3`→`8A580ADF` (XF: `34A90D91`), page `3FEBC95C`→
`A88C5A36` (XF: `924D6BE1`), pal[255] `(0,0,0,0)`→`(0,0,0,255)`, split 93/163→187/69,
all 13 G-cell RGB (`0x6011`(197,0,139)→(0,17,17), `0x60EF`→(0,238,255), `0xCEF7`(238,255,119)
→(156,189,189), `0x0078`(0,24,197)→(0,119,136), `0x5033`→(0,51,51)), all 13 α (255-collapse
→ 219/219/255/0/182 pattern; XF prints 218/0/182), C1 carry `0x0018C5FF`→`0x00778800`;
distinct=245 SURVIVES XC (XC splits floor-collapsed pair) but 244 under XF.
rd-tree-1 §3: 9 inherited values (2 fnv + 6 D-P + carry row) follow identically.

**FLIPS — 1 gate threshold leg**: L7-P4 flat-canary leg — CPU-proxy coherence (mean adj
RGB-dist/255, tiled/flat): L 0.2416/0.6187 (receipt space 0.2763/0.7164), XF 0.2477/0.6990,
**XC 0.1866/0.4821 — canary < the 0.500 floor → leg FAILS/teeth-lost under XC only**;
needs owner-image re-derivation, not just re-anchor. L9-U3 canary: assertions SURVIVE XC
(sim over sega_e01: rdom 2705→2282 > cap 16, bdom 374→670 ≥ 150, wf 0.944→0.946 ≥ 0.90,
at0 61→205) but all printed receipt stats move; canary's "old law" definition self-shifts.

**FLIPS — ~10 receipt numerics**: p2-oracle §3 era-GENUINE row (region fnv `C7088D6B25AA194A`
— 640-space readback, seat re-measure only; palette fnv `5430FC25`; TI 0.2763; canary 0.7164),
L7-P2 proven-transparent counts (all-zero words 6444→218, a=0 10284→29362), chrome-colors 4
glyph-palette literals (`0xFFF`(24,255,255,255)→(255,255,255,0); `0x3FFF`→(255,255,255,109);
`0x5FFF`→(255,255,255,182); `0x7FFF` unchanged), rb-text §4 dead-table 8 rows.

**LAW-INVARIANT — 11 classes**: L7-P1/P3 (runtime-self refs), L7-T1/era-supply structural legs
(call counts), rb CI4 page fnv `0x718A773131A3473D` + rc §5 tile-index fnvs + idx column
(index space), raw asset fnvs (`580CC3F5`/`7818A36A`/`BD4DD1C8`), GVPL/GVRT headers, LIST-A/B
wire tables + C_INK + stats legs (vtxdesc/dl_calls/tris/verts) + geometry/walk/grammar,
fmt-3 legs (R-a C1–C3, AV-1, fixture regime), CMPR family (`gxh_rgb565_rgba8` + L8 + L9 truth
legs + pinned trio composite/capture/canvas `c5dbc75d`/`d5ede9bb`/`0da56e92` — byte-exact
expected to survive, verify-only), f7/font_test inversion twins (era-verbatim bit ops),
L9-U3 CHECK assertion structure. **Count: 8 C wants + 32/34 retype slots + 9 rd-tree + 1
threshold + ~10 receipts flip; 11 classes invariant.**

## 3. Accepted artifacts validated through RGB5A3 pixels + cheapest discriminating predictions

1. **Signboard board render** (sinbd.gvr × hyouji_a fmt-2 bank; human-verified, p2-oracle §3,
   STATUS row 6, owner-eyeballed; 177/256 bank entries bit15=1 → whole color family swaps).
   Cheapest: ONE era screenshot/footage frame of the logo/title-phase signboard wall. Under
   our accepted 1:1 quad geometry (256² at (192,112)): screen px ≈ **(274,114)** [texel
   (82,2) idx2 `0x6011`] → L **(197,0,139)** magenta vs ext **(0,17,17)** near-black; px ≈
   **(221,119)** [texel (29,7) idx3 `0xCEF7`] → L **(238,255,119)** yellow-green vs ext
   **(156,189,189)** pale teal. Any legible wall pixel settles polarity; the L7-P4 XC
   canary-metric failure is a second-order consequence, not needed for the ruling.
2. **R-b "PSO EP" capture** (owner-accepted first real menu text; b256_menutext01_e.GVP bank).
   Cheapest: any EP main-menu footage of the title string: stem px (71,335) L cream
   `(246,238,222)` vs ext gray `(187,187,187)`; O AA px (95,332) L red `(164,0,0)` vs ext
   black — red-in-the-text is landed-only, all-gray text is ext-only.
3. **Chrome glyph palette** (chrome-colors §2, era code literals `0xFFF/0x3FFF/0x5FFF/0x7FFF`):
   footage of ANY menu text drawn through the stock palette: L = opaque cyan→white R-ramp
   (24→255); ext = white with α 0/109/182/255 ramp (translucent-to-solid). One menu screenshot
   with a visible gradient-colored heading settles it.
4. Logo suite L7 genuine legs — same pixels as (1), no separate ask. CMPR/owner-boot-footage
   chain (L8/L9, sega mark) NOT validated through RGB5A3 — canary-only, no owner exposure.

## 4. Re-anchor cascade price IF Scott convicts landed (bullets, no execution)

- Seat/oracle event: edit `gx_logo_clut.h:51-64` (polarity flip; +bitrep helpers if XC);
  1 build + full-suite run; ZERO currently-pinned host fnv moves (none exist on this path).
- Menu wants retype: 6 C literals (T1/T7/T8 + 3 CA-7) → XF/XC values identical (`0xBBBBBFFF`,
  `0x000000B6`, `0x00000000`) — scaling-neutral flip.
- rc-retype doc: retract to XF table = **rc-slice §1a's own DEAD anchors revive as gate law**
  (C9EA0308/34A90D91/924D6BE1) or retype again for XC (40A37C89/8A580ADF/A88C5A36, distinct
  245); 34 slots re-asserted; SEAT-READY flag re-derived either way.
- rd-tree-1 §3: 9 propagation rows re-pinned (paper).
- L7-P4: threshold band re-derivation from owner imagery (XC kills the canary floor at 0.4821
  proxy) — extra gate-design rung, owner-eyeball law.
- Receipt docs (annotation, not rewrite): p2-oracle §3 row, witness §4, STATUS row 6,
  chrome-colors 4 literals + the 24/25 erratum (this lane verified landed floor prints 24),
  rb-text §4.
- Verify-only (expect UNMOVED, disclose at seat): CMPR trio, rb page fnv, tile-index fnvs,
  raw asset fnvs, stats legs, L9-U3 assertions (survive per §2 sim).
- R-c seat itself: unchanged scope, swapped anchor column; T1/T2 title rungs untouched.

## 5. Open questions

1. XC vs XF: owner footage settles POLARITY cheaply; the 3-bit α ±1 (218/219) and 5-bit
   floor rows are invisible in footage (sub-1) — needs spec/hardware-grade witness or ship XC
   (consensus) with ±1 receipt deltas pre-accepted.
2. `f7_language.cpp:232` era inversion transform reads COHERENTLY UNDER BOTH polarities (L:
   bit15=1 branch inverts a3 → true "translucent copy"; XC: bit15=0 branch forces a3→7 +
   inverts exactly the 12 RGB nibbles → clean "opaque inverted ghost"). Era TEXT cannot
   adjudicate; do not cite it on either side without resolving which bank the translucent
   window path actually binds.
3. Are the accepted signboard/menu owner verdicts (pre-witness) strong enough to hold landed
   as gate law even if consensus wins? (Fleet law says owner word closes; witness doc says
   acceptance chain is same-law self-consistency.) Owner must know which axis he's ruling.
4. chrome-colors 25-vs-24: round() slip in an accepted doc or a different law used at authoring?

Discipline: zero builds/launches; stdlib python on untouched `local_assets` bytes, path-class +
hashes only, bytes never committed; disc paths never printed; no tracked file edited; submodule
read-only @`6b38b53837`; no kanban; own-path add exactly one file; no -A, no amend, no push.
*Claims==stat: docs/p3-a3-impact-1.md*

## ERRATA (2026-11-30, L7P4-refix authority)

Authority: `docs/p3-l7p4-refix-1.md` §1–§2 + §6/§8 (RC-L7P4-1 discharge). Append-only — all
originals above stand verbatim, unedited; this section restates/flags by cite, never rewrites.

1. **RESTATED — §2 "FLIPS — 1 gate threshold leg" L7-P4 XC + L rows (original :59–61).**
   Those numbers (XC `0.1866/0.4821`, L `0.2416/0.6187`) are UNNORMALIZED PROXY form
   (adjacent RGB-MAD/255, shuffle denominator absent — the §2 parenthetical's own formula),
   NOT the gate metric. Identity proven: proxy = ratio × (own shuffled baseline)/255 —
   `0.6851 × 179.4686/255 = 0.4821` ✓ (proxy FLAT reproductions 122.9456/255, 157.7768/255
   exact 4dp). Real L7-P4 ratio metric under V-bitrep: **TI 0.2625 / FLAT canary 0.6851 —
   BOTH hold at 0.500** (margins −47.5% / +37.0%). **"leg FAILS/teeth-lost under XC only":
   SUPERSEDED — canary STABLE**; floor 0.500 kept, re-derived as owner board tile-pair
   midpoint 0.4964 (p2-oracle §3/§5); law-sensitivity of the RATIO is only −4.4%.
2. **FLAGGED UNVERIFIED — §2 XF row (original :60, "XF 0.2477/0.6990").** NOT reproducible
   from fixture bytes under any tested form (proxy 0.1865/0.4819; ratio 0.2625/0.6850;
   4-ch 0.2342/0.7644 — l7p4-refix §8). Original left as-is, not edited.
3. **FLAGGED UNVERIFIED — §3 item 1 (original :85, "177/256 bank entries bit15=1").**
   Discrepancy vs 187/69 (witness §4 bank split + l7p4-refix §0 grounding, both 187/69
   exact). Original left as-is, not edited.
4. **NOTE — §4 L7-P4 bullet (original :113–114, "XC kills the canary floor at 0.4821
   proxy").** Inherits item 1: kill claim SUPERSEDED; no extra owner-eyeball gate-design
   rung owed on this axis.

Machine-listed touched rows (originals untouched, annotate-only): :59–61 restated, :60-XF
flagged, :85 flagged, :113–114 noted = **4 rows**. Append-only; zero builds; HEAD `712618b`
same-turn; no -A/amend/push; no kanban; Scott Lowry identity.
*Claims==stat: docs/p3-a3-impact-1.md (ERRATA append)*
