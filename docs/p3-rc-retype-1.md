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

## 8. ACCEPTED — V-bitrep adopted on owner conviction; this §8 is now the sole R-c authority (2026-11-30, HEAD `0e89227` verified same-turn)

**Status flip:** The owner convicted landed RGB5A3 polarity 2026-11-30 ("ones on the right":
bit15=1 ⇒ RGB555 opaque, bit15=0 ⇒ RGBA444, bit-rep scaling) — V-bitrep is now gate-truth
(law: docs/p3-rgb5a3-witness-1.md; derivation: docs/p3-a3-fix-1.md §2). **§2/§3/§5's
landed-law tables and §6's SEAT-READY flag are SUPERSEDED by this §8** — kept above as
landed-era history, not seat input; §4's propagation table is superseded by a3-fix §4's
gate-delta table (rd-tree 9 rows + rc-prep/seq9 cites re-pin THERE, not here). §1's
sheet-port disproof and §5's era-text verification stand as record. Coverage count moves to
a3-fix's machine count: **32 of 34 slots move under V-BITREP** (pal[0] + distinct hold).

### 8.1 Adopted anchor tables — PASTED VERBATIM from a3-fix §2 (paste-not-retype law: derivation, method validation, and witness-consensus proofs live there; NOTHING recomputed here)

§2a (8 slots):

| anchor | landed (rc-retype, dies) | V-BITREP pinned | V-floor |
|---|---|---|---|
| bank RGBA8 fnv | `5430FC251C0E5F40` | **`40A37C89BD9DC619`** | `C9EA0308B3E522F4` |
| 96×96 box fnv | `75E6E1F3C5B61E26` | **`8A580ADF570EF35B`** | `34A90D91CE9B171B` |
| 256² page fnv | `3FEBC95CA3096AB4` | **`A88C5A36FCE92E31`** | `924D6BE10A84FFE4` |
| pal[0] `0xFFFF` | (255,255,255,255) | UNCHANGED | UNCHANGED |
| pal[255] `0x8000` | (0,0,0,0) | **(0,0,0,255)** | (0,0,0,255) |
| opaque entries | 93 | **187** | 187 |
| alpha<255 entries | 163 | **69** | 69 |
| distinct RGBA | 245 | **245 UNCHANGED** | 244 |

§2b (26 slots: 13 G-cell RGB + 13 α):

| cell | bank val | landed (dies) | **V-BITREP RGB / α** | V-floor α |
|---|---|---|---|---|
| G-C1 (16,16) | `0x6011` | (197,0,139)/255 | **(0,17,17)/219** | 218 |
| G-C2 (80,16) | `0x60EF` | (197,57,123)/255 | **(0,238,255)/219** | 218 |
| G-C3 (16,80) | `0xCEF7` | (238,255,119)/145 | **(156,189,189)/255** | 255 |
| G-C4 (80,80) | `0x0078` | (0,24,197)/255 | **(0,119,136)/0** | 0 |
| G-C5 (48,16) | `0x5033` | (164,8,156)/255 | **(0,51,51)/182** | 182 |
| G-C6 (48,80) | `0x6011` | (197,0,139)/255 | **(0,17,17)/219** | 218 |
| G-C7 (16,48) | `0xCEF7` | (238,255,119)/145 | **(156,189,189)/255** | 255 |
| G-C8 (80,48) | `0x0078` | (0,24,197)/255 | **(0,119,136)/0** | 0 |
| G-C9 (48,48) | `0x0078` | (0,24,197)/255 | **(0,119,136)/0** | 0 |
| G-C10 (40,16) | `0x5033` | (164,8,156)/255 | **(0,51,51)/182** | 182 |
| G-D11/D12/D13 | `0x0078` | (0,24,197)/255 | **(0,119,136)/0** | 0 |

Carries + pins (a3-fix §2a note, same paste law): raw-bytes census rows and tile-index fnvs
(TL…BR + box `07D11B37ABDE67B6`) stay decode-independent — CARRIED (this doc §2); Datum §3
carry cell C1 (52,312)→texel(2,2) idx1 `0x0078`: PACK `0x0018C5FF` → **`0x00778800`**
(0,119,136,0); Chrome-page two-source CHECK re-pins `3FEBC95CA3096AB4` →
**`A88C5A36FCE92E31`**. Canary teeth (a3-fix §2b): CA-R1 G-C1 (0,17,17)≠G-C2 (0,238,255) ✓;
CA-R2 G-C5 (0,51,51)≠G-C7 (156,189,189) ✓. **V-FLOOR is NOT adopted** (V-BITREP pinned by
witness consensus); it appears only in the pasted columns as the documented fallback.

### 8.2 Seat instruction — R-c reseat blueprint (replaces §6)

R-c reseat types: **rc-prep §1 hunk map + rc-seat-datum §4 frozen decisions** (drive law
`gx_menu_list_b_str`, stats `vtxdesc_cmds==3`/`dl_calls==3`/`tris==50`/`verts==100`, H5
got[32], CA-R1..4 teeth, names/macros, supply offsets — all carry; RB_CANARY_MAX 11→12 per
GO-4 below) **+ this §8.1 tables + a3-fix §2c's 6 menu-driver PACK wants**:
`gx_menu_driver.cpp:215` T1, `:221` T7, `:222` T8 cream `PACK(246,238,222,255)` →
`PACK(187,187,187,255)` (0xF6EEDEFF→`0xBBBBBBFF`); `:233` CA-7 cream → `PACK(187,187,187,255)`;
`:234` CA-7 black idx1 → `PACK(0,0,0,0)`; `:235` CA-7 red idx2 → `PACK(0,0,0,182)`
(0xA40000FF→`0x000000B6`). CHECK `:436` wording → "8 T cells (3 gray stems + 5 white)";
`g_want` T2–T6 idx0 white UNCHANGED (a3-fix §2c).

### 8.3 Conditional branches → RESOLVED-GO (one line each)

- **GO-1** a3-fix header "⚠ APPLY ONLY ON OWNER CONVICTION" — convicted 2026-11-30; branch fired, V-bitrep tables are gate law.
- **GO-2** a3-fix §1b/§2 "V-BITREP vs V-FLOOR fallback" — GO V-BITREP (witness consensus); V-FLOOR stays fallback-only, unadopted.
- **GO-3** a3-fix §1c oldpol canary pin (`clut.h:249-250` retarget + doc-comment refresh) — GO; typed in a3-fix's E1, before this seat.
- **GO-4** a3-fix §5 CA-A3-2 "RB_CANARY_MAX 11→12 if fix precedes R-c else reuse slot" — GO 11→12 (fix precedes R-c, §8.5).
- **GO-5** a3-fix §6/§7 stop-2 "owner footage/pair-render ambiguous ⇒ no seat" — cleared; pair renders judged, conviction issued.
- **GO-6** a3-fix §8 "R-c MUST consume THIS doc's §2 tables in place of rc-retype §2/§3" — GO; §8.1 IS that consumption, SEAT-READY flag now lives in this §8.

Not polarity-conditional, unchanged: §7.1 dolphin-emu oracle leg stays open as external
witness (ORACLE question, no longer gates this seat); §7.2 swap-in contract stays
supply-gated (`f256_hyouji*` arrival); §7.3 vtxdesc 1-vs-2 + C2 flip want remain frozen
datum-§4 seat decisions.

### 8.4 ⚠ SEAT SUB-TASK RC-L7P4-1 (its own numbered rung — LOUD: do NOT silently re-anchor)

**The L7-P4 flat-canary loses its teeth under bitrep scaling.** Witness (a3-impact §"L7-P4"
+ §2 FLIPS): CPU-proxy coherence L 0.2416/0.6187 vs **XC 0.1866/0.4821 — canary < the 0.500
floor → leg FAILS under XC (V-BITREP) only**; a3-fix §4 records "re-measure; verdict expected
stable; STOP-3" (margin flips ⇒ structural consequence beyond polarity, escalate). Remedy is
**threshold-band RE-DERIVATION from owner imagery** (a3-impact §4: "extra gate-design rung,
owner-eyeball law"), not a value swap. Rung scope: L7-P4 lives in the logo driver
(`gx_logo_driver.cpp:927`, R-d4 lane — untouched by this seat and by this doc); the rung runs
in the a3-fix wave's E2 (suite + re-measure + pair regen) and its re-derived band lands there;
R-c's suite gate reads the post-re-derivation band, never the old 0.500 floor.

### 8.5 Ordering vs a3-fix (hard)

**R-c reseat runs AFTER a3-fix lands** — decoder code before anchor tables: a3-fix E1
(clut.h §1 + menu §2c + §5 canaries) + E2 (§8.4 rung) commit first, so §8.1 wants describe
COMMITTED code, never a pending decoder. Matches a3-fix §8 queue (fix ⇒ R-c ⇒ T2 ⇒ T3/T4/T5)
and its hazard line (fix before R-c = 2 events total).

### 8.6 Errata echo (carries)

rb-text §4's stale row-5 quote (its closing parenthetical: T2/T4/T5 read idx0 WHITE from that
quote; driver table `:208-211` is authority — disclosed in a3-scenes' two-source check)
**stays stale and carries into the V-bitrep era**: the idx0-white wants themselves are
UNCHANGED (a3-fix §2c), so no seat "fixes" rb-text §4 wants from §8 — only its row-5 quote
note is wrong, owned by rb-text's own lane.

**SEAT-READY (this §8, replacing §6): YES**, gated on §8.5 ordering; blueprint = rc-slice
structure + rc-prep §1 + datum §4 frozen decisions + §8.1 + §8.2 + §8.4 rung.

Discipline: zero builds/launches; paste-not-retype (no values recomputed in this section);
append-only §8, history intact; path-class only, bytes never committed; disc paths never
printed; `gx_logo_driver.cpp` untouched; submodule gitlink untouched @`8369a016f`; no
kanban; own-path add exactly this file; no -A/amend/push.
*Claims==stat: docs/p3-rc-retype-1.md*
