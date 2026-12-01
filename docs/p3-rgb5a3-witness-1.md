# P3-RGB5A3-WITNESS-1 — external RGB5A3 oracle leg CLOSED: landed polarity CONTRADICTED (STOP-level datum) (zero-build, 2026-11-30)

Closes `docs/p3-rc-retype-1.md` §7.1 residual #1 (dolphin-emu `DecodeRGB5A3` oracle
witness, left open by rc-retype §5). HEAD `ba3a7a4` verified same-turn; landed law
re-read via `git show HEAD:host/gx/dl/gx_logo_clut.h` lines 51-64, byte-identical to
rc-retype's cite. Submodule gitlink `external/pso-decomp` = `6b38b53837…` (untouched).
Bank re-hashed THIS turn from untouched `local_assets` bytes, path-class + hashes only.

## 1. Witnesses fetched (raw GitHub, this turn)

| # | source | RGB5A3 unpack | lineage |
|---|---|---|---|
| W1 | dolphin-emu master `Source/Core/VideoCommon/TextureDecoder_Common.cpp:327-345` | `DecodePixel_RGB5A3` | authoritative |
| W2 | dolphin-emu tag `5.0` same file `:307-325` | byte-structurally identical law | stable since 2018 |
| W3 | `Producdevity/SuperMarioGalaxyVita tools/hdtex/gxdecode.py::_rgb5a3` (mirrors their own `vgx_texdecode.cpp`) | vectorized GX decoder, Vita-side | independent reimplementation, no declared Dolphin lineage |
| W4 | `suloku/gcmm source/bannerload.c::Decode5A3` (on-GC homebrew) | banner/icon RGB5A3 | **derived** — header credits old Dolphin svn `TextureDecoder.cpp`; separate codebase, NOT separate opinion |
| H | `dolphin-emu master Source/Core/VideoCommon/LookUpTables.h` | `Convert3/4/5To8` scaling helpers | W1's constants |

## 2. Quoted laws, line-for-line

LANDED `gxh_rgb5a3_rgba8` (`host/gx/dl/gx_logo_clut.h:51-64`, @ba3a7a4):

```c
static inline void gxh_rgb5a3_rgba8(unsigned short v, unsigned char rgba[4]) {
    if (v & 0x8000) {
        unsigned a = (v >> 12) & 7;
        rgba[0] = (unsigned char)(((v >> 8) & 0xF) * 17);
        rgba[1] = (unsigned char)(((v >> 4) & 0xF) * 17);
        rgba[2] = (unsigned char)((v & 0xF) * 17);
        rgba[3] = (unsigned char)(a == 0 ? 0 : a * 255 / 7);
    } else {
        rgba[0] = (unsigned char)(((v >> 10) & 0x1F) * 255 / 31);
        rgba[1] = (unsigned char)(((v >> 5) & 0x1F) * 255 / 31);
        rgba[2] = (unsigned char)((v & 0x1F) * 255 / 31);
        rgba[3] = 255;
    }
}
```

EXTERNAL CONSENSUS W1 (master `:327-345`; W2 identical modulo whitespace):

```cpp
static inline u32 DecodePixel_RGB5A3(u16 val)
{
  int r, g, b, a;
  if ((val & 0x8000))
  {
    r = Convert5To8((val >> 10) & 0x1f);   // 1RRRRRGGGGGBBBBB -> RGB555
    g = Convert5To8((val >> 5) & 0x1f);
    b = Convert5To8((val    ) & 0x1f);
    a = 0xFF;
  }
  else
  {
    a = Convert3To8((val >> 12) & 0x7);    // 0AAARRRRGGGGBBBB -> RGBA444
    r = Convert4To8((val >> 8) & 0xf);
    g = Convert4To8((val >> 4) & 0xf);
    b = Convert4To8((val    ) & 0xf);
  }
  return r | (g << 8) | (b << 16) | (a << 24);
}
```

Scaling helpers H (`LookUpTables.h`, bit-replication): `Convert4To8 = (v<<4)|v`;
`Convert5To8 = (v<<3)|(v>>2)`; `Convert3To8 = (v<<5)|(v<<2)|(v>>1)`. W3 `_expand`
uses the same three shift forms; W4 `convert5to8/4to8/3to8` likewise (W4 additionally
alpha-blends against a gradient bg and forces `a=0xFF` — banner compositing, not the
unpack; its branch order is what witnesses).

Branch table (logical BE-u16 value; all four witnesses read the TLUT entry big-endian:
W1 `DecodePixel_Paletted` applies `Common::swap16` before unpack, W3 `'>u2'`, W4 native
PPC — same logical value as our fmt==2 BE-u16 carrier):

| condition | landed | W1/W2/W3/W4 | rc-slice §1a sheet-port prose |
|---|---|---|---|
| `bit15 = 1` | RGBA444, α=(v>>12)&7 (0→transparent) | **RGB555 opaque, a=0xFF** | RGB555 ×255/31, a=255 |
| `bit15 = 0` | RGB555 opaque, a=255 | **RGBA444, α=(v>>12)&7** | RGBA444 ×17, α→0 or ×255/7 |

Field extraction inside each branch (shifts, masks, nibble×17) is identical on both
sides — the ONLY order delta is the sign-bit polarity. Landed's `a == 0 ? 0 :` guard is
numerically redundant (`0*255/7 == Convert3To8(0) == 0`) — agrees with consensus.

## 3. Scaling deltas (floor division vs bit-replication)

4-bit: `c*17 ≡ (c<<4)|c` — EXACT, no delta. 3-bit α: floor `a*255/7` vs bit-rep differ
at a∈{2,4,6}: 72/145/218 vs 73/146/219. 5-bit: floor `c*255/31` vs bit-rep differ at
c∈{4,8,12,13,16,17,20,21,22,24,25,26,28,29,30} (e.g. 164↔165, 197↔198, 238↔239, 246↔247).
BOTH repo-side laws (landed AND sheet-port, whose §1a prose says "×255/31 / ×255/7" and
whose α=218 at a=6 proves floor) use floor division — both are ±1 vs witness scaling on
those codes.

## 4. Reproduction proofs (stdlib python, this turn)

Probe values (RGBA8):

| val | landed | ext-order+floor (= sheet-port) | ext-consensus (bitrep) |
|---|---|---|---|
| 0xFFFF | (255,255,255,255) | same | same |
| 0x8000 | (0,0,0,0) | (0,0,0,255) | (0,0,0,255) |
| 0x7BBB | (246,238,222,255) | (187,187,187,255) | (187,187,187,255) |
| 0x5000 | (164,0,0,255) | (0,0,0,182) | (0,0,0,182) |
| 0x6011 | (197,0,139,255) | (0,17,17,218) | (0,17,17,219) |
| 0x60EF | (197,57,123,255) | (0,238,255,218) | (0,238,255,219) |
| 0xCEF7 | (238,255,119,145) | (156,189,189,255) | (156,189,189,255) |
| 0x0078 | (0,24,197,255) | (0,119,136,0) | (0,119,136,0) |
| 0x5033 | (164,8,156,255) | (0,51,51,182) | (0,51,51,182) |

Full `hyouji_a` bank (all 256 real entries, fnv1a64 over RGBA8):
landed → `5430FC251C0E5F40`, 93/163, 245 distinct — **reproduces rc-retype §2 exactly**;
ext-order+floor → `C9EA0308B3E522F4`, 187/69, 244 — **reproduces rc-slice §1a (DEAD) exactly**;
ext-consensus → `40A37C89BD9DC619`, 187/69, **245** distinct (±1 α codes split a floor-collapsed pair).
Full 0x10000-space: landed ≡ witness law on only `0x7FFF`/`0xFFFF` (2 entries); sheet-port
≡ witness law except the 3-bit α rows (218 vs 219 at a=6 etc.).

## 5. VERDICT — NEITHER-exact; landed branch order CONVICTED (STOP-level)

1. **Branch order: sheet-port correct, landed INVERTED** vs unanimous 4-codebase external
   consensus (bit15=1 → opaque RGB555; bit15=0 → RGBA444). **⚠ STOP-LEVEL DATUM: the
   landed `gxh_rgb5a3_rgba8` sign-bit polarity is contradicted by every fetched external
   witness. rc-retype §7.1 pre-declared: "a contradiction there would re-open the landed
   decoder (ORACLE question, not seat question)" — that condition has fired.**
2. **Scaling constants: NEITHER repo-side law matches** — landed and sheet-port both use
   floor division (`×255/31`, `×255/7`); consensus uses bit-replication; ±1 deltas on the
   §3 code sets (sheet-port's own 218/145 α values and landed's 197/164/246 RGB wants all
   sit on floor rows). 4-bit path exact on all sides.
3. So the external leg does NOT vindicate landed, and does NOT exactly vindicate the sheet
   either: sheet-port was right about the branch, wrong about the scaling table; landed is
   wrong about the branch (×17 and floor-scaling match witnesses only in the 4-bit arm).

## 6. Non-circularity caveat + effect on rc-retype (no repo edit needed)

The witnesses are the emulator/homebrew community's understanding of GC hardware law —
strong but still external consensus, not a real-hardware capture. Against them stand:
the human-verified signboard render and all accepted goldens, which reproduce ONLY under
landed law (§4 first row; §2/§3 of rc-retype). Per fleet render-QA law that acceptance
chain is same-law self-consistency and cannot adjudicate polarity — but neither can this
witness set alone overturn owner-accepted imagery. Escalation for owner decision (hardware
footage / authoritative spec) is the only remaining discriminator, e.g. a known RGB5A3
entry whose appearance on console differs between the two laws (any a3∈{2,4,6} or
bit15=1 semi-transparent UI element).

rc-retype needs NO edit: its §5 already scoped landed order as repo gate-truth with this
exact leg open, and its §7.1 defines the contradiction branch that fired. **Gate law for
the seat stays LANDED (anchors §2/§3, SEAT-READY flag unmodified) until owner rules**; if
owner convicts landed, that is a new decode-law rung + full re-anchor cascade (bank/box/
page fnvs, 13 G-cells, rd-tree propagation) — a seat/oracle event, NOT a paper edit, and
NOT executable by this or any zero-build lane. This doc's only ask is escalation.

## 7. Discipline

Zero builds/launches; external fetches read-only; stdlib python on untouched
`local_assets` bytes, path-class + hashes only, bytes never committed; disc paths never
printed; no host file edited; submodule read-only @`6b38b53837` (gitlink verified); no
-A, no amend, no push, no kanban; own-path add exactly this file.
*Claims==stat: docs/p3-rgb5a3-witness-1.md*
