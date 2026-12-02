# P3-RC-SEAT-DATUM-1 — R-c seat STOP pre-build @HEAD e11121e (build seat t_rc, ZERO-BUILD)

Verdict: **STOP before build event 1.** rc-slice §1a's "python port of the C law" has the
RGB5A3 branches SWAPPED relative to the landed decoder its own §4 mandates
(`gxh_pal8_clut_expand_ti8x4` → `gxh_rgb5a3_rgba8`, gx_logo_clut.h:107-118). (Tip moved to
df1627e mid-lane: 2 commits, docs-only, zero code files — all cites here re-verified
against unmodified code zones at e11121e execution anchor.) Every derived anchor — §1a bank
`C9EA0308B3E522F4` / box `34A90D91CE9B171B` / page `924D6BE10A84FFE4`,
§5's 13 G-cell wants, §4 two-source row, §5 tile α column — is unreachable via the landed
expand on the verified stand-in bytes. The ±0 gate would fail red on first run; typing
landed-decode values instead violates "expected values ONLY from sheets… never invent from
our own decode". Zero of 3 build events consumed; tree untouched; submodule object-level
@6b38b53837; datum left untracked per card STOP clause.

## 1. Proof legs (all same-turn, stdlib python on untouched local_assets bytes, path-class only)

1. BRANCH INVERSION. Landed: `v&0x8000 → {r,g,b = nibbles (v>>8),(v>>4),v &0xF ×17; a=(v>>12)&7
   → 0 or ×255/7}`; `else → {r,g,b = (v>>10),(v>>5),v &31 ×255/31; a=255}`. Sheet §1a text:
   "bit15=1 → RGB555 … a=255; bit15=0 → RGBA444" — exact inverse.
2. LANDED CODE WAS GATE-TRUTH AT HEAD (pre-E1 era; SUPERSEDED by rc-retype §8 ACCEPTED, V-bitrep landed 3f453c7 — oldpol snapshot stays for the pinned CMPR trio + CA-A3-2 exemption). Font bank `b256_menutext01_e.GVP` entry3 = 0x7BBB:
   landed → (246,238,222,255) = driver :215 T1/T7/T8 cream want (R-b 13/13 green, owner-accepted
   text line); sheet-port → (187,187,187,255) — would flip all 8 T cells + CA-7 red leg
   (0x5000 → landed (164,0,0,255) = :235 want; sheet-port (0,0,0,182)). V5 genuine logo
   render (owner-accepted) rode the same expand on real sinbd-family GVRT × GVPL bytes.
3. SHEET STATS REPRODUCE ONLY UNDER SHEET-PORT. hyouji_a entries @0x10 BE-u16: pal[0]=0xFFFF,
   pal[255]=0x8000. Landed port: pal255 (0,0,0,0), 93 opaque, 245 distinct, bank fnv
   5430FC251C0E5F40. Sheet-port: pal255 (0,0,0,255), 187/69 opaque split, 244 distinct, bank
   fnv == §1a `C9EA0308B3E522F4` — the §1a/§5 numbers are the sheet-port's, not the C's.
4. EVERYTHING ELSE VERIFIES. Tile-index fnvs 10/10 MATCH (§5 TL/TE/TR/LE/CC/RE/BL/BE/BR +
   96×96 box — decode-independent). §5 idx column matches landed TI8x4 addressing 13/13.
   §1c builder law reproduced BOTH word tables byte-exact in python: LIST-C 385/385 words
   (16 quads incl. degenerate row-2), LIST-D 97/97 (4 quads). Geometry/dl laws solid;
   palette law is the sole rot.

## 2. Why no seat-side fix

- (a) type §5 wants → gate red = forcing a gate (forbidden).
- (b) retype from landed decode → invents from own decode (forbidden; §3 below is a
  disclosure table, NOT gate law).
- (c) flip `gxh_rgb5a3_rgba8` branches → touches the human-verified P2-ORCL shared TLUT leg
  feeding logo CMPR endpoints, R-b bank, AV-1, composite-sha family = pin moves = collision
  STOP by card law. Adjudicating GC hardware RGB5A3 branch order is an ORACLE question
  (dolphin DecodeRGB5A3 witness), not a seat edit.

## 3. Candidate L0 cell values under the LANDED expand (landed-era record; SUPERSEDED by rc-retype §8.1 V-bitrep + 3f453c7; retype ONLY after
sheet/oracle adjudication) — texel idx from §5 (all confirmed), PACK = RGBA:

| cell | texel | idx | landed PACK | sheet §5 (sheet-port) |
|---|---|---|---|---|
| G-C1 (66,326) | (16,16) | 2 0x6011 | 0xC5008BFF | (0,17,17,218) |
| G-C2 (146,326) | (80,16) | 45 0x60EF | 0xC5397BFF | (0,238,255,218) |
| G-C3 (66,390) | (16,80) | 3 0xCEF7 | 0xEEFF7791 | (156,189,189,255) |
| G-C4 (146,390) | (80,80) | 1 0x0078 | 0x0018C5FF | (0,119,136,0) |
| G-C5 (98,326) | (48,16) | 8 | 0xA4089CFF | (0,51,51,182) |
| G-C6 | (48,80) | 2 | 0xC5008BFF | (0,17,17,218) |
| G-C7 | (16,48) | 3 | 0xEEFF7791 | (156,189,189,255) |
| G-C8/C9/D11/D12/D13 | (80,48)/(48,48)/(58,105)/(239,14)/(58,157) | 1 | 0x0018C5FF | (0,119,136,0) |
| G-C10 (122,326) | (40,16) | 8 | 0xA4089CFF | (0,51,51,182) |
| C1 (52,312) | (2,2) | 1 | 0x0018C5FF | (was LIST-A flat white carry) |

Chrome-page fnv under landed expand on real bytes: 3FEBC95CA3096AB4 (≠ §1a 924D6BE10A84FFE4).
96-box rgba fnv under landed: 75E6E1F3C5B61E26 (≠ 34A90D91CE9B171B). Landed α column collapses
to 255 except 0x91 (idx3) — §5's 218/182/0 alphas are sheet-port artifacts.

## 4. Seat decisions frozen for the successor (typed + pre-verified this turn)

- Drive per rc §3 + prep H1 fix: text batch = `gx_menu_list_b_str`; ONE chrome bind, font
  rebind, then flush/present. LIST-A call dies from drive; array stays as canary/two-source fixture.
- Stats law for the compound CHECK (:443-446 rewrite): `vtxdesc_cmds==3` (walk counts ONE per
  list-header vdesc word — C/D/str; plan-2/snippet-1 resolved by reading gx_dl.c:255 semantics),
  `dl_calls==3`, `tris==50` (32+8+10, prep §4 SETTLED arithmetic), `verts==100`, frames 1.
- H5: `got[16]`→`got[32]` + `n>16`→`n>32` @:195/196; 24-cell roster = 13G + 8T (indices 0-7
  MUST stay put — CA-6 scans i=4..8) + 3C; C2 (170,370) want FLIPS to clear 0x03070BFF
  (outside new rect (50,310)-(162,406)) per prep §6.3 recommendation.
- RB_CANARY_MAX 7→11 @:57; cases 8/9/10 → rc 9 (CA-R1 TL↔TR u-word swap trips G-C1/C2 — both
  cells differ under EITHER law, trip leg survives; CA-R2 C↔E v-span swap trips G-C5 vs G-C7;
  CA-R3 bind-after-LIST-C reads residue), case 11 = CA-R4 parse reject → rc 2 (prep §6.1
  recommended; implemented as local copy with GVRT fmt byte poked 0x09→0x08 =
  TextureEnglish-first-GVRT class per §1a census; teeth-guard rc 4).
- Two-source: inline `gx_menu_build_list_c/d` in gx_menu_dl.h (python mirror PROVEN byte-exact
  vs §1c, §1 above) + memcmp CHECKs (R-b precedent) + chrome-page fnv CHECK (value = whatever
  the adjudicated law yields).
- Supply parse offsets (real bytes): magic ASCII @0; chunk size LE-u32 @+4 (sheet prose
  "len 0x10008/0x208" is the LE value — cosmetic); GVRT fmt BE-u32 @+8 low-byte==9; w/h BE-u16
  @+C/+E (logo-driver peek :661-664 same grammar); GVPL fmt BE-u16 @+8 ==2; entry_count BE-u32
  @+C ==0x100 (sheet said u16 @+C — bytes 00 00 01 00); payloads @0x10. Whole-file fnv+size
  pins make residual prose risk nil.
- Names H8-pinned: GX_MENU_GVR / GX_MENU_CLUT; macros at :47 band (LISTC 392u / LISTD 104u);
  tail block before dl.h :281 `#endif`; preview.sh ONE hunk @:185-193 export+presence, exit-3
  grammar; gx_dl.mk zero hunks.

## 5. Disposition

Needs a paper rung before seat retry: rc-slice amendment (or -2 sheet) retyping §1a/§5 via an
ORACLE-adjudicated RGB5A3 branch law — the landed-vs-sheet disagreement is itself a candidate
hardware-law finding (neither text matches my recall of dolphin; dolphin-emu
TextureDecoder RGB5A3 is the non-circular witness class, same as t_decodfix used for CMPR).
p3-rd-tree-1 §3 inherits the SAME sheet-port cell values (0,17,17)/(0,238,255)/… — its
acceptance table must ride the retype too. Prep §3's asset re-hash and anchor-audit's
citize pass CANNOT catch this class (raw bytes match under both ports; decode anchors were
declared "machine-local, out of scope"). Future seat-prep: re-derive every §5-class cell
through the actual landed function (python port of the exact landed branches, or host-binary
probe) before the lane touches needles.

Discipline: zero builds/launches; local_assets path-class + hashes only, bytes never
committed; disc paths never printed; tree untouched; submodule checkout untouched @6b38b53837
(object-level reads only); no kanban; own-path add n/a (doc left UNTRACKED per STOP clause);
no commit, no -A, no amend, no push. *Claims==stat: this file only (untracked).*
