# P3-ERA-COLOR-BYTEWORK-1 — every census DECODE-CLAIM row byte-adjudicated under BOTH laws; witness-law verdicts + supply-gate flags for the first owner-facing artifact (zero-build, 2026-12-01)

Card t-era-color-bytework. Repo HEAD `14808c1` re-resolved same-turn (`git rev-parse`; intake read
`9e937b8`, docs-only siblings moved HEAD mid-lane); submodule `external/pso-decomp` detached
@`8369a016f` same-turn (`git submodule status`), era reads object-level `git show 8369a016f:<path>`
(this turn), checkout + gitlink untouched. Docs read IN FULL this turn: p3-era-color-census-1,
p3-rgb5a3-witness-1, p3-t4-synth-presheet-2 (census-citing rows: §2 H-A/H-B tint-word legs, §3/§4
no-era-pixel law, §6 E4), p3-supply-ask-1 §SUPPLY-CURRENT A-1/A-2 (+A-3/A-4 context). Asset reads =
landed `local_assets` path-class, stdlib python (no PIL), bytes never committed; no image viewers
used as arbiter. Landed code files NOT read (witness-1 §2 verbatim quote is the landed-law source).

## 0. SCOPE + LAW

DECODE-CLAIM population = census §0 blanket ("every u16→RGBA8 pair in §2/§3 is DECODE-CLAIM until
byte-cross-checked") resolved to its concrete members: 5 menu-font palette rows (§1/§3), 6 §2 sample
decode-claims (menutext01_e[0],[2],[3],[10],[15] + hyouji_a[1]) = **11 rows**. ARGB8 wire values
(`0xAARRGGBB` literals, `−1` white-modulate swap) are byte-order facts per census §0, NOT decodes —
out of scope, untouched; CMPR logo endpoint row is RGB565 class (witness law N/A), handled as
byte-corroboration in §5. Space: all rows here are **texel-space palette entries** (CI4/CI8 binders);
px-space rows in census §3 carry no decode — px/texel scales stay as census §3 states them (tint leg
1.0 px/texel; 0.5f font scale arg open; A-2 dims needed for pulse UV band).

Two laws, hand-adjudicated per row (both reproduced from witness-1 §2 code text, stdlib re-run this
turn — no decoder in this lane emits anything):
- **LANDED polarity** (`gxh_rgb5a3_rgba8`, floor): bit15=1 → RGBA444 (nibbles ×17, α=`a*255//7`);
  bit15=0 → RGB555 opaque (`c*255//31`, a=255). PRE-a3-fix build emits this column.
- **WITNESS law** (post-Scott-ruling; a3-fix flips decoder code to it; W1/W2/W3/W4, bitrep):
  bit15=1 → RGB555 opaque, `c5(v)=(v<<3)|(v>>2)`, a=255; bit15=0 → RGBA444, `c4(v)=(v<<4)|v`,
  α3 `c3(a)=(a<<5)|(a<<2)|(a>>1)`. **POST-a3-fix build emits this column.**

Scaling-convention note (floor vs bitrep, witness-1 §3): on ALL 11 rows the witness column is
scaling-neutral — α codes hit {0,3,5,7} (divergent set {2,4,6} absent), 5-bit arms hit {0,27,31}
(divergent set absent), 4-bit path exact — so bitrep and floor agree; only the landed column of
EF7B (α=6: 218 floor / 219 bitrep) sits on a floor row. Verdict law: **BYTE-CONFIRMED** = raw code
byte dumped (era blob or fnv-MATCHed golden) AND claim == witness decode (post-a3-fix emits claim);
sub-tag INVARIANT when landed agrees too (claim safe pre-fix as well). **CONTRADICTED** = claim
matches neither law. **STILL-DECODE-CLAIM** = no decode-independent byte backing (zero rows land
here; see §4 for element-binding gates).

## 1. RAW-BYTE DUMPS (decode-independent class)

### 1a. Era blob — menu_font_palette (TNECFontEORFunction.cpp @8369a016f, blob `d5db03c96`)
Verbatim lines (census prose cites `:542-545`; actual tip `:542-547` — see §5 cite-drift):
```
:542  menu_font_palette = new s16[128];
:543  clear_words((u32 *)menu_font_palette, 0x40);          → entries 4-127 = 0x0000
:544  menu_font_palette[0] = 0xFFF;                          → 0x0FFF (source text '0xFFF')
:545  menu_font_palette[1] = 0x3FFF;
:546  menu_font_palette[2] = 0x5FFF;
:547  menu_font_palette[3] = 0x7FFF;
:57   init_and_load_tlut(0, 2, 0x80, menu_font_palette);     → TLUT0 fmt=2 RGB5A3, 128 entries
```
Blob byte offset of `menu_font_palette = new` = 0x34f2. Runtime bank bytes never exist on disc —
the four literals ARE the raw era bytes for these codes.

### 1b. Landed goldens (fnv1a64 repo prime `0x100000001B3`, ALL MATCH census §2/supply-ask §3 goldens THIS turn; GVPL fmt=2, BE-u16 entries @0x10, entry i at file offset 0x10+2i)
```
b256_menutext01_e.GVP (0x30, BD4DD1C8E5D4569E):
  0x10: FFFF 0000 5000 7BBB 3000 6777 1000 2000
  0x20: 0000 6444 EF7B 6111 7999 5777 3333 8000       (b15-set 3, distinct 15)
hyouji_a.gvp (0x210, 7818A36ACF96C1EB) first 16:
  0x10: FFFF 0078 6011 CEF7 6022 5033 6033 EF7B
  0x20: 5033 83BF C7E8 80C6 6055 5000 CE73 6023       (b15-set 177/256, distinct 245/256 —
  census §2 counts re-verified exactly)
```
Cross-presence (codes byte-witnessed in ≥1 landed bank, independent of the source literals):
`0x0FFF` symbolsetumei[1]@0x12,[12]@0x28 + keyeng[1]@0x12,[12]@0x28 · `0x3FFF` symbolsetumei[4]@0x18,
[6]@0x1c + keyeng[2]@0x14 + wordmoji[6]@0x1c,[10]@0x24 · `0x5FFF` 8 hits (alphabet[2]@0x14 …
hyouji_a[59]@0x86) · `0x7FFF` symbolsetumei[2]@0x14 + keyeng[3]@0x16 · `0x0000` menutext[1]@0x12,
[8]@0x20 + hyouji_a[29]@0x4a · `0x8000` entry-15 of ALL five 16-entry banks + hyouji_a[255]@0x20e ·
`0xFFFF` entry-0 of all six banks.

### 1c. Texel index rows (byte class, NO color) — re-verified this turn
`sinbd.gvr` GVRT fmt=0x0a09 (CI8) 256×256, payload@0x20 row `01×16` ✓ census-exact.
`TextureEnglish.gvm` GVMH hdr.size=0xC8, GVRT[0] fmt=0xa08 (CI4) 256×256, first row at chunk
payload offset 0xE0: `11 11 11 11 11 11 11 11 11 11 11 11 1b 44 44 44` ✓ census-exact (row lives at
chunk+0x10, not chunk+0x20 — note for future walkers).

## 2. DUAL-LAW ADJUDICATION (byte offsets = arbiter locations)

| # | element | code @offset | LANDED (pre-fix emits) | WITNESS (post-a3-fix emits) | census claim | verdict |
|---|---|---|---|---|---|---|
| 1 | menu-font [0] | 0x0FFF @blob:544; symbolsetumei[1]@0x12 | (24,255,255,255) | (255,255,255,0) | (255,255,255,0) | BYTE-CONFIRMED (law-dep.) |
| 2 | menu-font [1] | 0x3FFF @blob:545; symbolsetumei[4]@0x18 | (123,255,255,255) | (255,255,255,109) | (255,255,255,109) | BYTE-CONFIRMED (law-dep.) |
| 3 | menu-font [2] | 0x5FFF @blob:546; symbolsetumei[3]@0x16 | (189,255,255,255) | (255,255,255,182) | (255,255,255,182) | BYTE-CONFIRMED (law-dep.) |
| 4 | menu-font [3] | 0x7FFF @blob:547; symbolsetumei[2]@0x14 | (255,255,255,255) | (255,255,255,255) | (255,255,255,255) | BYTE-CONFIRMED **INVARIANT** |
| 5 | menu-font [4..127] | 0x0000 @blob:543 clear; menutext[1]@0x12 | (0,0,0,255) opaque-black | (0,0,0,0) | (0,0,0,0) | BYTE-CONFIRMED (law-dep.) |
| 6 | menutext01_e[0] | 0xFFFF @0x10 | (255,255,255,255) | (255,255,255,255) | (255,255,255,255) | BYTE-CONFIRMED **INVARIANT** |
| 7 | menutext01_e[2] | 0x5000 @0x14 | (164,0,0,255) | (0,0,0,182) | (0,0,0,182) | BYTE-CONFIRMED (law-dep.) |
| 8 | menutext01_e[3] | 0x7BBB @0x16 | (246,238,222,255) | (187,187,187,255) | (187,187,187,255) | BYTE-CONFIRMED (law-dep.) |
| 9 | menutext01_e[10] | 0xEF7B @0x24 | (255,119,187,218) | (222,222,222,255) | (222,247,247,255) | **CONTRADICTED** |
| 10 | menutext01_e[15] | 0x8000 @0x2E | (0,0,0,0) | (0,0,0,255) opaque-black arm | (0,0,0,255) | BYTE-CONFIRMED (law-dep.) |
| 11 | hyouji_a[1] | 0x0078 @0x12 | (0,24,197,255) | (0,119,136,0) | (0,119,136,0) | BYTE-CONFIRMED (law-dep.) + SUPPLY-GATED ELEMENT (§4) |

Divergence reading: rows 1-3,5,7-8,10-11 are polarity-dependent — pre-a3-fix build emits the LANDED
column (visibly wrong whites become tinted, black arms flip transparent/opaque: rows 5 vs 10 are the
exact swap, 0x0000→opaque-black vs 0x8000→transparent under landed, mirrored under witness). Rows
4/6 (FFFF/7FFF = pure white codes) are the only polarity-invariant claims. Post-a3-fix emitters:
the WITNESS column, verbatim, on every row.

Landed/witness pairs on rows 4,6,7,8,9,10,11 match witness-1 §4 probe table byte-for-byte where
overlapping (0xFFFF, 0x8000, 0x7BBB, 0x5000, 0x0078, 0xCEF7) — this re-run reproduces that
independent sheet exactly; row 9 is where the CENSUS annex (not witness-1) errs.

## 3. ROW 9 CONTRADICTED — arbiter bytes inline

Code EF7B = 1110 1111 0111 1011b → RGB555 fields (27,27,27) → witness c5: (222,222,222,255) light
gray. Census annex claim (222,247,247,255) needs fields (27,30,30) = code 0xDEFE — never dumped
here: EF7B occurrences are menutext01_e[10]@0x24, f256_alphabet[3]@0x16, hyouji_a[7]@0x1e and the
value under landed is (255,119,187,218). No law produces 247 for this code. **Strike the EF7B annex
value from every artifact; corrected witness value (222,222,222,255) replaces it (also governs
alphabet[3] and hyouji_a[7]).** Census §2 sample list otherwise correct.

## 4. SUPPLY-GATED FLAGS (stay OUT of any seat-facing expectation)

- **Row 11 / hyouji_a element-binding**: bytes are landed (bank 0x40) and BYTE-CONFIRMED as bank
  content, but census §2/§4 establish hyouji_a = **wrong bank** for chrome — interior wants
  0x41/0x44 (A-1 chrome trio `f256_hyouji.prs`/`f256_hyouji_b.gvp`/`b256_mainmenu.gvp`, 0/12 staged
  per supply-ask §SUPPLY-CURRENT A-1). No chrome-frame or chrome-interior pixel expectation may bind
  this value; it is palette-byte truth only, not chrome-look truth.
- **Chrome trio (A-1) + Title_eng (A-2) classes entirely**: every chrome-interior and title-texel
  color value has ZERO landed bytes (staging folder holds 0 of 12 era names + no Title_eng —
  supply-ask §SUPPLY-CURRENT census) → all such rows are supply-gated in §5, nothing tonight
  graduates them. Title blue-wordmark-class pixel values: A-2-gated (census §4).
- **Mode-select set (A-4)**: `f256_selectgamen_a_eng`-baked button colors (`m_color = entry->text_id`
  rides the archive), cursor/ray/banner art, AdDrawLineTask lerped line colors — zero source
  literals, zero landed era bytes → supply-gated, OUT.
- **A-3 footage anchors**: still zero. §2 confirmations rest on raw bytes + external witness
  consensus + Scott-ruling (witness law = repo law), NOT on hardware pixel anchors; first artifact
  must carry that caveat line verbatim.

## 5. SUMMARY TABLE — first owner-facing artifact binds to THIS

| element | era-true value | evidence class |
|---|---|---|
| menu-font palette [0] | RGBA (255,255,255,0) | BYTE-CONFIRMED·witness-law (era blob :544 + bank corroboration; post-a3-fix emit) |
| menu-font palette [1] | RGBA (255,255,255,109) | BYTE-CONFIRMED·witness-law (blob :545) |
| menu-font palette [2] | RGBA (255,255,255,182) | BYTE-CONFIRMED·witness-law (blob :546) |
| menu-font palette [3] | RGBA (255,255,255,255) | BYTE-CONFIRMED·polarity-invariant (blob :547; both laws) |
| menu-font palette [4..127] | RGBA (0,0,0,0) | BYTE-CONFIRMED·witness-law (blob :543) |
| menutext01_e[0] / [2] / [3] | (255,255,255,255) / (0,0,0,182) / (187,187,187,255) | BYTE-CONFIRMED (golden @0x10/@0x14/@0x16; [0] invariant) |
| menutext01_e[10] | (222,222,222,255) — census claim (222,247,247,255) VOID | CONTRADICTED→corrected·witness-law (golden @0x24) |
| menutext01_e[15] | RGBA (0,0,0,255) opaque black | BYTE-CONFIRMED·witness-law (golden @0x2E) |
| hyouji_a bank entry [1] | RGBA (0,119,136,0) | BYTE-CONFIRMED as bank-0x40 byte · chrome element SUPPLY-GATED (A-1) → OUT of chrome expectation |
| all five 16-entry font banks, full 96 codes | raw BE-u16 rows §1b + census §2 (fnv-MATCHed) | RAW-ASSET byte class (decode-claims derived per §2 law on demand) |
| chrome frame/interior colors | — | SUPPLY-GATED (A-1 trio; interior = CI8×white-tint+α, zero color words — settled datum) |
| title pixels (banner ink, rings, PRESS-START) | — | SUPPLY-GATED (A-2 Title_eng); title tints (α<<24)\|0xFFFFFF, 0xFF005873, gray ramp = era-source ARGB8 byte-order facts, not decodes |
| mode-select pixels | — | SUPPLY-GATED (A-4) |
| SEGA logo CMPR block endpoints | block bytes c0/c1 + 4B indices (RGB565) | raw-asset byte fact; **@27520 CITE-DRIFT**: file 27520 holds `00 00 ff ff 55 55 55 55` (c0=black,c1=white, all-texel-idx1); seq9 #53 string `ff ff 09 50 55 55 00 00` present at 0x2EF88+ (8 aligned hits) — white-class endpoint fact survives, offset number does not; no pixel anchor until A-3 |

## 6. EFFECT ON LIVE SHEETS (no edits made)

- `p3-t4-synth-presheet-2` consumes only era-source ARGB8 tint words (LIST-B `0xAARRGGBB` wave
  alphas) — byte-order facts per census §0, NOT touched by this adjudication; its stop-9/10
  no-era-pixel-claim law stands reinforced: §4 here keeps chrome/title/mode-select OUT of any
  expectation until A-1/A-2/A-4 + A-3 anchors land.
- `p3-era-color-census-1` §0 blanket DECODE-CLAIM status is DISCHARGED for all 11 rows (10 →
  BYTE-CONFIRMED under witness law, 2 of them polarity-invariant; 1 → CONTRADICTED/corrected);
  §2 sample list needs one-value strike (row 9) at next census touch — not edited here (own-path law).
- Cite-drift log @8369a016f (values all confirmed; line numbers only): palette literals `:542-545`
  → `:542-547`; `draw_menu_font_string_white` `:502` → def @`:500`; `logo_e` `block@27520` →
  §5 drift row; TextureEnglish CI4 first row at chunk+0x10 (`0xE0`), sinbd payload at +0x20.

## Discipline

Zero builds, zero launches, zero decoder runs (both-law math = stdlib reimplementation of the two
QUOTED laws, hand-adjudicated, witness-1 §2 text verbatim); stdlib python only (no PIL), fnv1a64
repo prime `0x100000001B3`; asset bytes read-only, only small palette hex rows quoted (census §2
precedent), no bulk payload, no image viewers as arbiter; disc paths never printed, local_assets
path-class names only; submodule read-only @`8369a016f` (gitlink untouched); host/seat code files
never read; sibling docs (t4-synth-presheet-2/repin-426-8/wake-pack-1/STATUS/t4-t5-seat-brief)
read-only or untouched, none edited; own-path add exactly one file; no -A, no amend, no push, no
kanban; Scott Lowry identity. HEAD `9e937b8` at intake, `14808c1` at write step, re-verified at
commit step (docs-only drift; no cited blob or golden moved).
*Claims==stat: docs/p3-era-color-bytework-1.md*
