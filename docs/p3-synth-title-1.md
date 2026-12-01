# P3-SYNTH-TITLE-1 — synthetic title supply landed: title_synth.gvm (+ sidecar), lane-ready, double-run deterministic (2026-11-30)

Card t_synthtitle (ZERO-BUILD). Repo HEAD `5825c2b` verified same-turn (≥ `c844c25` by
`git merge-base --is-ancestor`). Submodule gitlink @`8369a016f` (checkout verified same-turn,
**untouched by this lane**); every era byte-law cite is **@`6b38b53837` (old pin)** — at the new
pin `src/pso/unk/text_803DD5E0.cpp` is absent (verified this turn: `git show 8369a016f:…` fatal +
`diff 6b38b53837 8369a016f --stat` shows deletion), so the design-law cites were read object-level
from the old pin, exactly as p3-supply-ask-1 declares for the whole wave. Sources read in full this
turn: p3-title-supply-1 §4/§5 (synthetic design + GX_TITLE_* namespace), p3-supply-ask-1 §3
(verification script + repo fnv prime `0x100000001B3` per `gen_gvr_fixture.py:44` — std FNV-1a
fails every golden), p2-frames-1 §1/§3/§5 (GVMH walk law + slices.json grammar),
`gen_gvr_fixture.py` (header checked first: pure fixture emitter, zero build steps — safe as
grammar reference), local_assets inventory (12 entries, logo family = `logo_e.gvm` +
`logo_e.slices.json` pair — layout mirrored). Discipline: zero builds/launches, **zero disc reads —
every artifact byte derived by the §4 script**; disc paths never printed; asset bytes never
committed (artifacts live in gitignored `host/bringup/local_assets/`, `git check-ignore` verified);
only repo write: this doc; own-path add exactly one file; no -A, no amend, no push.

## 1. ARTIFACT RECEIPT TABLE (printed by docs/p3-supply-ask-1 §3 script, run same-turn)

| artifact (path-class) | size | fnv1a64 (repo prime) | walk result |
|---|---|---|---|
| `host/bringup/local_assets/title_synth.gvm` | 65606 (0x10046) | `0xFC1F1EB79CB71A66` | `GVMH hdr.size=0x2e(flags=0x000F count=1)`; `GVRT[0] fmt=0x9 256x256`; **GVRT chunks walked: 1/1**; walk end 54+65552 = 65606 == file end |
| `host/bringup/local_assets/title_synth.slices.json` | 607 | `0xEB23B61F7CBA5376` | slice rec 0 `{name f256_ad, attr 0, off 54, size 65552, w 256, h 256, fnv 0x6BF718ECA9BD93F4}` — re-hashed from the gvm 1/1 MATCH (chunk bytes [off,off+size), logo_e sidecar regime) |

Paste-ready receipt (title-supply §3.3 grammar, synthetic-named):
```
title_synth.gvm      65606  fnv1a64 0xFC1F1EB79CB71A66
GVMH hdr.size=0x2e flags=0x000F count=1
```
Supply-ask §13 row unaffected: this is the **stand-in**, not the `Title_eng.prs` ask — the real
arrival still prints its own NEW-arrival line when staged.

## 2. BYTE LAW (all re-derived from real logo_e.gvm bytes this turn; zero invention)

| field | value | law source |
|---|---|---|
| GVMH magic/size | `GVMH` + u32 **LE** `0x2E` @4 | §4 design: hdr.size = header+dir length; era walk anchors first chunk at absolute `8+hdr.size` (`text_803DD5E0.cpp:421` `gvm_stream_seek(header->size + 8, 0)`) → chunk @ `0x36` |
| GVMH flags/count | u16 **BE** `0x000F` @8 / `0x0001` @A | logo_e regime (0x000F/24), TextureEnglish regime (0x000F/5) |
| dir record stride | 0x26: attr u16 BE `0`; name `f256_ad` NUL-padded to 0x1C @+2; fmt u16 BE `0x0009` @+0x1E; u16 `0x0066` @+0x20; globals u32 BE `0` @+0x22 | `calc_gvm_entry_stride(0x000F)` = 0x26; name byte-identical era string `TTitleScene.cpp:58` (texlist entry 0 = texid 0 = record 0xA binding); `0x0066` = logo_e-observed constant in the era-SKIPPED dims slot (all 24 logo_e + 5 TextureEnglish records carry it regardless of size; era code does `record += 2`, authoritative dims are the GVRT desc); globals 0 = no era GBIX asserted for synthetic supply |
| dir→chunk gap | 4 zero bytes (0x32..0x35) | same regime as logo_e (hdr.size 0x3A8 = dir 0x3A4 + 4) |
| GVRT chunk | `GVRT` + u32 LE size `0x10008` (=payload+8) + desc u32 BE `0x00000009`, u16 BE `256`, u16 BE `256` + 65536 B payload | `chunk->size - 8` payload rule (:442); fixture `FMT_PAL8=0x09` packing; logo_e chunk header observed @0x3B0 |
| payload addressing | **TI8x4**: `off = 32*((x>>3)+(w>>3)*(y>>2)) + 8*(y&3) + (x&7)` | landed CI8 law `host/gx/dl/gx_logo_clut.h:133` (era witness `.L_8038BEC4`) |
| content | decoded rows v=0..31 × u=0..255 (record 0xA uv window, `title_sprite_frames[10]`) = 16-px checkerboard of CI8 indices 0x00/0xFF; v≥32 = uniform 0x00 | title-supply §4: silhouette band only; index separation 255 survives ANY TLUT binding (no CLUT in archive — `tlut_name=-1` skip-bind law) |
| size budget | 65606 ≤ 0x100000 | era 1 MiB alloc law (title-supply §1) |

## 3. FOURFOLD NOT-ERA LABELING

1. **Filename** carries `synth` (`title_synth.gvm` / `title_synth.slices.json`) — the docs-defined
   convention (title-supply §4: "Output name title_synth.gvm — must NEVER be written under the era
   name Title_eng.gvm"). No other suffix convention exists in docs.
2. **Sidecar `note` field**: "SYNTHETIC placeholder - NOT era art … never counts as genuine in a
   gate receipt (s4d); hashes are runtime-reference only (p2-frames F6.1)" (full text in file).
3. **This doc receipt**: every table above is marked synthetic; the artifact never counts genuine
   in any gate receipt.
4. **In-GVRT unused padding pattern**: payload rows v=32..255 = 61440 straight `0x00` bytes
   (documented signature — no era CI8 art carries an all-zero ¾ of a texture). Verified this turn
   by TI8x4-mirror decode: band is exactly {0x00, 0xFF} checkerboard, all 57344 bytes below
   byte-offset 8192 of the payload are zero.

Driver-side (§4b) receipt print `SYNTHETIC title supply — NOT era art` is a T2 seat behavior, not
an artifact byte; T2 seat must emit it when `GX_TITLE_SYNTHETIC=1` (title-supply §5).

## 4. REGENERATION (deterministic; script embedded here per supply-ask §3 precedent — lives in this doc, not repo code)

```python
#!/usr/bin/env python3
"""P3-SYNTH-TITLE-1 - synthetic title supply generator (title_synth.gvm + sidecar).

Zero disc reads: every output byte is derived here. Deterministic: byte-identical
across runs (no timestamps, no dict-order dependence, no RNG).
Design: docs/p3-title-supply-1.md section 4 (synthetic fallback). Byte regimes
re-derived from the real logo_e.gvm (era walk @6b38b53837, src/pso/unk/
text_803DD5E0.cpp replace_gvm_texture_directory + calc_gvm_entry_stride; that
file is absent at the current gitlink 8369a016f - pin-marked per law):
  GVMH: magic ASCII @0, hdr.size u32 LE @4 (= header+dir length; walk law
        first chunk @ 8+size, seek(header->size+8)), flags u16 BE @8 = 0x000F,
        count s16 BE @A = 1 (era count-override law: nbTexture := header count).
  dir record, stride 0x26: attr u16 BE @0, name 0x1C @2, fmt u16 BE @0x1E,
        dims u16 @0x20 = 0x0066 (logo_e-observed constant; era `record += 2`
        skips this field - authoritative dims live in the GVRT desc),
        globals u32 BE @0x22 = 0 (no era GBIX asserted for synthetic supply).
  GVRT chunk: magic, size u32 LE @4 (= payload+8, `chunk->size - 8` law),
        desc fmt u32 BE / w u16 BE / h u16 BE, payload.
CI8 payload addressing = TI8x4, landed law host/gx/dl/gx_logo_clut.h:133
  off = 32*((x>>3) + (w>>3)*(y>>2)) + 8*(y&3) + (x&7)  (era witness .L_8038BEC4).
Content: record-0xA silhouette ONLY - decoded texel rows y=0..31 x u=0..255
(the uv window title_sprite_frames[10] ever samples) = high-contrast 16px
checkerboard (CI8 index 0x00 vs 0xFF - max index separation, contrast survives
any TLUT binding); y>=32 = uniform 0x00 padding (no era CI8 art carries 61440
straight zero bytes - that is the in-GVRT synthetic signature).
NOT-era art, fourfold labeling: (a) filename carries 'synth', never the era
name Title_eng.gvm; (b) sidecar note field; (c) docs/p3-synth-title-1.md
receipt; (d) uniform 0x00 in-GVRT padding pattern (documented).
Usage: python3 gen_title_synth.py [outdir]   # outdir default .
"""
import json, pathlib, struct, sys

# repo fnv convention, gen_gvr_fixture.py:44 (prime 0x100000001B3, NOT std FNV-1a)
FNV_P, FNV_OFF, MASK = 0x100000001B3, 0xCBF29CE484222325, (1 << 64) - 1

def fnv1a64(b):
    h = FNV_OFF
    for c in b:
        h = ((h ^ c) * FNV_P) & MASK
    return h

W = H = 256

def texel(x, y):
    return 0xFF if (y < 32 and ((x >> 4) ^ (y >> 4)) & 1) else 0x00

px = bytearray(W * H)
for y in range(H):
    for x in range(W):
        px[32 * ((x >> 3) + (W >> 3) * (y >> 2)) + 8 * (y & 3) + (x & 7)] = texel(x, y)
payload = bytes(px)

name = b"f256_ad".ljust(0x1C, b"\0")   # byte-identical era string, TTitleScene.cpp:58 @6b38b53837
dirent = struct.pack(">H", 0) + name + struct.pack(">HHI", 0x0009, 0x0066, 0)  # CI8, logo-e dims-slot constant, no GBIX
# era walk law: first chunk @ 8 + hdr.size (text_803DD5E0.cpp:421 gvm_stream_seek(size+8,0));
# hdr.size = header+dir length (title-supply s4) -> 0x2E, chunk @ 0x36. Dir physically ends at
# 0x32, so a 4-byte zero gap precedes the chunk — same regime as real logo_e (0x3A8 = dir+4).
hdr_size = 8 + len(dirent)
header = b"GVMH" + struct.pack("<I", hdr_size) + struct.pack(">HH", 0x000F, 1) + dirent + b"\0" * (8 + hdr_size - len(dirent) - 12)
gvr = b"GVRT" + struct.pack("<I", len(payload) + 8) + struct.pack(">IHH", 0x00000009, W, H) + payload
gvm = header + gvr
assert len(header) == 0x36, hex(len(header))
assert len(gvm) == 0x36 + 16 + len(payload), len(gvm)
assert len(dirent) == 0x26

out = pathlib.Path(sys.argv[1] if len(sys.argv) > 1 else ".")
(out / "title_synth.gvm").write_bytes(gvm)
sidecar = {
    "archive": {"size": len(gvm), "fnv": "%016X" % fnv1a64(gvm)},
    "count": 1,
    "records": [{"i": 0, "name": "f256_ad", "attr": 0, "off": len(header),
                 "size": len(gvr), "w": W, "h": H, "fnv": "%016X" % fnv1a64(gvr)}],
    "note": "SYNTHETIC placeholder - NOT era art (filename/sidecar-note/doc-receipt/"
            "0x00-padding fourfold labeling, docs/p3-synth-title-1.md; design"
            "docs/p3-title-supply-1.md s4). Never stage as title_eng.slices.json and never"
            "counts as genuine in a gate receipt (s4d); hashes are runtime-reference only"
            "(p2-frames F6.1). Re-generate: python3 gen_title_synth.py <outdir>.",
}
(out / "title_synth.slices.json").write_text(json.dumps(sidecar, indent=1) + "\n")
print("title_synth.gvm          size=%d(0x%x) fnv1a64=0x%016X  GVMH hdr.size=0x%x flags=0x000F count=1  GVRT[0] fmt=0x9 256x256"
      % (len(gvm), len(gvm), fnv1a64(gvm), 8 + len(dirent)))
print("title_synth.slices.json  size=%d fnv1a64=0x%016X"
      % (((out / "title_synth.slices.json").read_bytes().__len__()),
         fnv1a64((out / "title_synth.slices.json").read_bytes())))
```

Extract + run (repo root):
```
awk '/^```python$/{f=1;next}/^```$/{f=0}f' docs/p3-synth-title-1.md > /tmp/gen_title_synth.py
python3 /tmp/gen_title_synth.py host/bringup/local_assets
```

**Determinism proof (this turn):** two independent runs into separate dirs produced byte-identical
`.gvm` (`gvm byte-ident A==B: True`, both fnv `0xFC1F1EB79CB71A66`, 65606 B) and byte-identical
sidecar (both fnv `0xEB23B61F7CBA5376`); the production run's bytes equal both. Verify script
(doc-extracted block) also smoke-tested healthy on `logo_e.gvm` golden → ALL MATCH same turn.

## 5. WHAT THE T2 SEAT CONSUMES (title-supply §5 namespace; env values, no preview.sh required)

```
GX_TITLE_GVM=$PWD/host/bringup/local_assets/title_synth.gvm
GX_TITLE_SYNTHETIC=1
GX_TITLE_EXIT=<n>            # T5 blink frame count, rides inheritance (no forced export)
# GX_TITLE_SLICES: UNSET — intentionally. The sidecar is title_synth.slices.json (reference only);
# §4d/§5 law: synthetic NEVER feeds title_eng.slices.json expectations.
```
Seat-side contract (per §5, T2 typed leg): `GVMH` magic at 0 → parse directly (no PRS leg);
size ≤ 0x100000 ✓; `GX_TITLE_SYNTHETIC=1` REQUIRED to accept this non-era-named archive (absent ⇒
synthetic path refuses, no silent fallback); receipt line prints `SYNTHETIC title supply — NOT era
art`. Count-override law keeps the compile-time gate honest: `nbTexture` is overwritten 21→1 by
the header, entry 0 binds by byte-identical name `f256_ad`, so the 21-name texlist gate
(byte-identity vs `git show 6b38b53837:src/pso/ui/frontend/TTitleScene.cpp:57-79`) stays
supply-independent — exactly the §4 design intent.

## 6. HONEST LIMITS

- **Single texture**: only texid 0 (`f256_ad`) exists in this archive; all other texids ≠ 0 stay
  unbound → any non-0xA draw fails loud. The checkerboard is a placeholder, not silhouette art —
  it fills the 0xA uv window with max index contrast so PRESS-START blink (T5 leg, frame%120 sine
  alpha) is testable, nothing more.
- **T4 FULL title leg still STOP** per landplan/census stop-1: PSOT banner, rings, pulse, menu
  recs 0xB–0xE require real `Title_eng.prs`/`.gvm` (supply-ask §1 row 13 stands). Synthetic gates
  ONLY the T5 PRESS-START blink leg (title-supply §4).
- No CLUT in archive (tlut skip-bind regime) — displayed contrast depends on the seat's TLUT
  binding, indices alone guarantee only 2-level separation.
- Format `0x0009` CI8 is the §4 design choice, NOT the §2 fmt discovery event: real Title_eng fmt
  codes remain unobserved (census stop-2 armed on arrival).
- Byte gap 0x32..0x35 (4 zeros) + era-skipped dims-slot `0x0066` mirror logo_e observed regime;
  a stricter 16-byte chunk alignment (TextureEnglish-style) was NOT applied because §4 prescribes
  hdr.size = header+dir exactly.

*Claims==stat: docs/p3-synth-title-1.md*
