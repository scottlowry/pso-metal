# P3-RC-RETYPE-1 — R-c decode anchors retyped to the LANDED RGB5A3 law (zero-build, 2026-11-30)

**This doc is the sole authority for R-c's §1a/§5 decode anchors.** It supersedes every
numeric decode value in p3-rc-slice-1 §1a/§5 and p3-rc-seat-datum-1 §3's candidate column
promotes to gate wants here; rc-slice's STRUCTURE/GRAMMAR (geometry §1b/§1c, tint §2,
bind-order §3, zero-new-C §4, canary roster §5, file list §6) stands unchanged. HEAD
`d07b265` verified same-turn; submodule `external/pso-decomp` READ-ONLY @`6b38b53837`
(object-level reads only, checkout untouched). Stand-ins re-hashed THIS turn, all MATCH:
`sinbd.gvr` 0x10010 fnv1a64 `580CC3F5451A3EDC`; `hyouji_a.gvp` 0x210 fnv `7818A36ACF96C1EB`
(== rc §1a goldens); font bank `b256_menutext01_e.GVP` 48 B fnv `BD4DD1C8E5D4569E`. Path-class
only; bytes never committed; `gx_logo_driver.cpp` (live R-d4 seat) never opened.

## 1. Mirror law + cross-check BEFORE use

Python (stdlib) mirror = line-for-line transcription of landed `gxh_rgb5a3_rgba8`
(`gx_logo_clut.h:51-64`) + `gxh_tlut_rgba8` fmt==2 BE-u16 carrier (`:103-104`) +
`gxh_pal8_clut_expand_ti8x4` addressing (`:134-143`, w=h=256, tw=32):
`v&0x8000 → RGBA444 nibbles ×17, a3=(v>>12)&7 → 0 or a3·255/7`; `else → RGB555
(v>>10),(v>>5),(v&31) ×255/31, a=255`. Cross-check vs landed suite expectations (all
same-turn on real bytes): font entry3 `0x7BBB` → **(246,238,222,255)** == T1/T7/T8 cream want;
`0x5000` (in font bank) → **(164,0,0,255)** == CA-7 red want; sheet-port of §1a prose
(bit15=1→RGB555 a=255; bit15=0→RGBA444) reproduces BOTH bad values instead: (187,187,187,255)
/ (0,0,0,182). Enumeration proof: mirror applied to ALL 256 real `hyouji_a` bank entries
(not sampled); cell wants below are function evaluations on real payload bytes — lane-delta
double-derivation: every landed value here independently re-derives p3-rc-seat-datum-1 §1.3/§3
(bank `5430FC251C0E5F40`, 93 opaque, 245 distinct, page/box fnvs, all 14 PACKs) from source.

## 2. RETYPED §1a anchors (old → new; fnv1a64 over RGBA8 bytes)

| anchor | sheet §1a (sheet-port, DEAD) | landed-law (GATE LAW) |
|---|---|---|
| bank RGBA8 fnv | `C9EA0308B3E522F4` | `5430FC251C0E5F40` |
| 96×96 box decoded rgba fnv | `34A90D91CE9B171B` | `75E6E1F3C5B61E26` |
| 256² page decoded rgba fnv | `924D6BE10A84FFE4` | `3FEBC95CA3096AB4` |
| pal[0] (`0xFFFF`) | (255,255,255,255) | (255,255,255,255) — UNCHANGED |
| pal[255] (`0x8000`) | (0,0,0,255) | (0,0,0,0) |
| opaque entries | 187 | 93 |
| alpha<255 entries | 69 | 163 |
| distinct RGBA | 244 | 245 |

Raw-bytes census rows (sizes/fnvs/headers: GVPL fmt=2 count=0x100, GVRT fmt-low=9 w=h=256)
verify unchanged — decode-independent. §5 tile-index fnvs (TL…BR + box `07D11B37ABDE67B6`)
and the idx column are index-space, decode-independent: CARRIED as-is (datum §1.4: 10/10 +
13/13 MATCH).

## 3. RETYPED §5 — 13 G-cell gate wants (±0 RGB; PACK = RGBA; tint `0xFFFFFFFF` = identity)

| cell | texel | idx / bank val | §5 OLD (DEAD) | **NEW want RGB** | α |
|---|---|---|---|---|---|
| G-C1 | (16,16) | 2 `0x6011` | (0,17,17)/218 | **(197,0,139)** | 255 |
| G-C2 | (80,16) | 45 `0x60EF` | (0,238,255)/218 | **(197,57,123)** | 255 |
| G-C3 | (16,80) | 3 `0xCEF7` | (156,189,189)/255 | **(238,255,119)** | 145 |
| G-C4 | (80,80) | 1 `0x0078` | (0,119,136)/0 | **(0,24,197)** | 255 |
| G-C5 | (48,16) | 8 `0x5033` | (0,51,51)/182 | **(164,8,156)** | 255 |
| G-C6 | (48,80) | 2 `0x6011` | (0,17,17)/218 | **(197,0,139)** | 255 |
| G-C7 | (16,48) | 3 `0xCEF7` | (156,189,189)/255 | **(238,255,119)** | 145 |
| G-C8 | (80,48) | 1 `0x0078` | (0,119,136)/0 | **(0,24,197)** | 255 |
| G-C9 | (48,48) | 1 `0x0078` | (0,119,136)/0 | **(0,24,197)** | 255 |
| G-C10 | (40,16) | 8 `0x5033` | (0,51,51)/182 | **(164,8,156)** | 255 |
| G-D11 | (58,105) | 1 `0x0078` | (0,119,136)/0 | **(0,24,197)** | 255 |
| G-D12 | (239,14) | 1 `0x0078` | (0,119,136)/0 | **(0,24,197)** | 255 |
| G-D13 | (58,157) | 1 `0x0078` | (0,119,136)/0 | **(0,24,197)** | 255 |

α column: collapses to 255 except idx-3 cells (`0xCEF7` → 4·255/7 = 145) — §5's 218/182/0
alphas are sheet-port artifacts; recorded for the BP leg, still not composited (rc §2).
Canary teeth hold under the new table: CA-R1 G-C1 (197,0,139) ≠ G-C2 (197,57,123) ✓; CA-R2
G-C5 (164,8,156) ≠ G-C7 (238,255,119) ✓. Datum §3 carry cell **C1 (52,312) → texel (2,2),
idx 1, PACK `0x0018C5FF` (0,24,197,255)** — promoted too (replaces LIST-A flat-white carry).
Chrome-page two-source CHECK value (datum §4 "whatever the adjudicated law yields") is now
PINNED: `3FEBC95CA3096AB4`.

**Coverage (machine-counted, this turn): 34 §1a/§5 value slots (8 + 13 RGB + 13 α); 33
changed old→new, 1 unchanged (pal[0]). No §1a/§5 decode value left unretyped.**

## 4. Propagation — p3-rd-tree-1 §3 inherited bad values (orig → corrected; that doc NOT edited here)

| rd-tree §3 site | orig (DEAD) | corrected |
|---|---|---|
| decode anchors (L124) | `C9EA0308B3E522F4` / `34A90D91CE9B171B` | `5430FC251C0E5F40` / `75E6E1F3C5B61E26` |
| D-P parent TL (16,16) | (0,17,17) | (197,0,139) |
| D-P TR (624,16) | (0,238,255) | (197,57,123) |
| D-P BL (16,464) | (156,189,189) | (238,255,119) |
| D-P BR (624,464) | (0,119,136) | (0,24,197) |
| D-P top-tile (320,16) | (0,51,51) | (164,8,156) |
| D-P bottom-tile (320,464) | (0,17,17) | (197,0,139) |
| "13 G-cells carried" (L129) | rc §5 sheet-port set | §3 table above |

D-P corrections ride the same palette-entry identity (1:1 cap law makes parent texels ≡ the
G-cell idxes: TL=C1/2, TR=C2/45, BL=C3/3, BR=C4/1, top=C5/8, bottom=C6/2). rd-tree's 8 T-cell
carry (cream `0xF6EEDEFF`/red `0xA40000FF`) is font-bank-side under the SAME landed fn —
UNCHANGED, no correction. Secondary inheritors to re-pin at their own lanes: rc-prep §4
two-source row cites `924D6BE10A84FFE4` → `3FEBC95CA3096AB4`.

## 5. Era-law note (which side is truly era)

The datum's swap claim is verified as TEXT: rc-slice §1a's prose branches are the exact
inverse of landed `gxh_rgb5a3_rgba8`, and the sheet-port of that prose (not any other law)
reproduces every §1a/§5 statistic (bank fnv, 187/69, 244, pal255 α=255) — proven §1 above.
**The era C source at pin does NOT corroborate EITHER branch order: there is no bit-level
RGB5A3 unpack anywhere at `6b38b53837`.** Dolphin GX touches RGB5A3 only as format enums
(`libs/dolphin/include/dolphin/gx/GXEnum.h:149` `GX_TF_RGB5A3`, `:785` `GX_TL_RGB5A3`) and a
tile-shift case (`libs/dolphin/src/gx/GXTexture.c:79`); `src/card/CARDStat.c:33/52` is
offset arithmetic; game-side grep finds no decoder — RGB5A3 unpack is BP hardware at draw
time, never CPU in this corpus. So "era law" is unresolvable from pinned source; the LANDED
order stands as repo gate-truth on accepted artifacts (datum §1.2 legs, independently
reproduced §1 here), and the landed-vs-sheet disagreement remains a candidate hardware-law
finding whose non-circular witness (dolphin-emu `DecodeRGB5A3`) is still an OPEN external leg
(datum §2c/§5) — this doc retypes anchors to landed law; it does not adjudicate hardware truth.

## 6. Seat-ready flag

**SEAT-READY: YES.** Blueprint = rc-slice (structure/grammar/geometry/word tables, unchanged)
+ rc-prep §1 hunk map and §4 frozen seat decisions (drive law, stats `vtxdesc==3`/`dl_calls==3`/
`tris==50`/`verts==100`, H5 bump, RB_CANARY_MAX 11, CA-R1..4, names/macros — all carry)
+ THIS doc's anchor tables (§2/§3 wants, pinned page-fnv CHECK). All former STOP blockers
cleared: gate wants now derive from the landed expand the seat itself calls, so rc-slice §3's
"never invent from our own decode" bar is satisfied by sheet-oracle adjudication landing as
this paper rung; zero build events consumed here; tree untouched by this lane.

## 7. Residual open questions

1. External RGB5A3 oracle witness (dolphin-emu `DecodeRGB5A3`) still un-run — §5's open leg;
   a contradiction there would re-open the landed decoder (ORACLE question, not seat).
2. Swap-in contract (rc §1c) re-pins §2/§3 + tile-index fnvs when `f256_hyouji*` land;
   this table is STAND-IN-scoped (supply 0/12 per rc-prep §3).
3. vtxdesc_cmds 1-vs-2 (rc-prep §6.2) and C2 flip want `0x03070BFF` (decode-independent,
   carries) remain seat-typed decisions — untouched by this retype.

Discipline: zero builds/launches; stdlib python on untouched local_assets bytes, path-class +
hashes only, bytes never committed; disc paths never printed; `gx_logo_driver.cpp` untouched
(live R-d4 seat); submodule object-level @`6b38b53837`; no kanban; own-path add exactly this
file; no -A/amend/push.
*Claims==stat: docs/p3-rc-retype-1.md*
