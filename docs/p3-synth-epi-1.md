# P3-SYNTH-EPI-1 — synthetic episode/mode-select supply: per-child need table, 7 title_synth-pattern GVMs + 1 structure-only drawline blob, deterministic receipts, GX_EPI_* contract (2026-11-30)

Card t_synthepi (ZERO-BUILD). Repo HEAD `fd02332` verified same-turn (dirty v6-seat worktree
untouched by this lane — no build/, bringup.mk, link.mk or waiver file written; git status
same-turn shows only seat-lane modifications, none by this card). Submodule `external/pso-decomp`
detached @`8369a016f` same-turn (`git submodule status`), checkout + gitlink untouched; every era
cite below is `git show 8369a016f:<path>` object-level THIS turn unless marked **[old-pin]**
(`6b38b53837`). Sources read in full THIS turn: p3-t9-census-1 (spec: 10-child mint roster, N1-N4 +
4 promotions, stop-2 class rules), p3-synth-title-1 (byte law + fourfold labeling + determinism
precedent), p3-supply-ask-1 (fnv repo prime `0x100000001B3` per `gen_gvr_fixture.py:44`, §3 verifier
grammar), p3-title-supply-1 §4 (synthetic design) + §5 (GX_TITLE_* namespace precedent). Era code
additionally read in full or in cited windows THIS turn: `TAdSelectGameModeGC.cpp`, `TAdBackGC.cpp`,
`TAdBackTxtGC.cpp`, `TAdRayGC.cpp`, `TAdTitleGC.cpp`, `TAdTitleTexGC.cpp`, `TAdSelectTxtGC.cpp`,
`TAdSelectTxtSubGC.cpp`, `TAdSelectCurGC.cpp`, `TAdDrawLineCtrl.cpp`, `TitleBackground.cpp`,
`TItemLoad.cpp:286-308`, `TRelDataFile.h`, `DrawLineResource.h`, `MallocLoadFilePrc.cpp:1100-1342`,
`prs.cpp` (full), `PrsTextureLoad.cpp:40-48`. Discipline: zero builds/launches, zero disc reads —
every artifact byte derived by the §4 script; disc paths never printed; asset bytes never committed
(artifacts in gitignored `host/bringup/local_assets/`, 14→29 entries, `git check-ignore` verified);
only repo write: this doc; own-path add exactly one file; no -A, no amend, no push; no kanban;
Scott Lowry identity.

## 0. NAMING HONESTY (rides census §0 — unchanged by this lane)

This supply serves `TAdSelectGameModeGC` (mode-5, TWO-BUTTON single/multi picker). If the milestone
name means the STORY/EPISODE picker (`TAdStorySelectGC`, mode-4 store), re-anchor is required; the
owner footage ask (census §5) stands — see §6.

## 1. PER-CHILD SUPPLY NEEDS TABLE (10 mints, ctor `TAdSelectGameModeGC.cpp:93-113` @pin; cites are
draw-code reads THIS turn, not census hearsay)

| Mint | Child | Needs | Evidence (byte-level, @`8369a016f`) |
|---|---|---|---|
| M1 | `TAdBackGC` | TEXTURE ×8 | `draw_backdrop` = pure polygon (`TAdBackGC.cpp:28-50`, `tex=NULL`) **but** `render()` also calls `draw_title_background_layer` (`:51-68`: `:59` `draw_backdrop`, `:62` `draw_title_background_layer(&chr_select_ad_pic_2_texture_descriptor, 0, -1, m_depth)`) → 8 quads sampling `chr_select_ad_pic_2_texnames[8]` (`:15-22`: `f256_adpic01..04` 256², `f128_adpic05..08` 128²) with uv 0..1 (`TitleBackground.cpp:24-27` q[4..7]=0,0,1,1; tile table `:37-46` tex idx 0..7) → **texture-backed, not pure geometry** |
| M2 | `TAdBackTxtGC` | TEXTURE ×5 | `draw_character_background_frame` full-uv quad (`TAdBackTxtGC.cpp:17-32`), tex `frame/3` cycling 0..4 (`:45,:48-59`) over `f256_backtext01..05` (`:74-77`) |
| M3 | `TAdRayGC` | TEXTURE ×40 | `draw_ray_quads` (`TAdRayGC.cpp:17-40`) samples `f128_ray_left01..20`/`f128_ray_right01..20` (`:98-140`) at uv 0..1 (`TAdRayGC_ray_quad_table[4][8]` `:142-147`); self-destructs after entry (`:82-85`) — needed for entry animation, not steady-state |
| M4 | `TAdTitleGC(4)` | TEXTURE ×2 (+drawline group 8) | `draw_title_layer` tex `layer>0xB` → 0 for title 4 (`TAdTitleGC.cpp:133-142`), v-band 40·(title+off)/512 = 0.3125..0.390625 → texel rows 160..199 (`:67-69`); texlist `f512_midashi_eng` + `f512_midashi_eng_b` (`:20`); `_b` unbound-by-sampling here |
| M5 | `TAdTitleTexGC` | TEXTURE ×1 | `render_status_pair` 2 full-uv quads (`TAdTitleTexGC.cpp:120-133`, 4-float quad form) over `f256_player_tex_eng` (`:24`) |
| M6/7 | `TAdSelectTxtGC` ×2 | TEXTURE ×2 (1 sampled) | 16 `TAdSelectTxtSubGC` quads, uv cells `32·col/256 × 28·row/256` (`TAdSelectTxtSubGC.cpp:75-78`), rows 6/7 → texel rows 168..223 full width; tex `m_row>8`=0 → `f256_selectgamen_a_eng` sampled, `_b_eng` bound-not-sampled (`:64`; names `TAdSelectTxtGC.cpp:20-21`) — button labels BAKED in era pixels (no font leg) |
| M8 | `TAdSelectCurGC` | TEXTURE ×1 | 3 quads/entry, uv v 0.875..0.9453125, u 0..0.1875 (idle) / 0.19140625..0.37890625 (confirmed) → texel rows 224..242, cols 0..97 (`TAdSelectCurGC.cpp:41-75`); tex `f256_ad_eng` (`:115`) |
| M9 | `TAdGuideTxtGC` | NONE (font lane) | 2 × `draw_menu_text` only (`TAdGuideTxtGC.cpp:34-46`) — landed `.fon` supply; also `create_draw_line_ctrl(this,9,0)` (`:63`) |
| M10 | `create_draw_line_ctrl(this,0xA,0)` | BLOB (data class) | line prims from `DrawLineGroup[0xA]` of `AdDrawLineTask.prs` via `RelocatedFile` — NOT a GVM (class change, census §2 N4); texture-free vector geometry (`TAdDrawLineCtrl.cpp:131-135` `draw_screen_color_strip`) |

**Tally: 9 of 10 mint legs touch supply — 7 archives / 59 texture names (M1-M8) + 1 data blob (M10,
also feeding M4/M9 ctrl legs); only M9's TEXT lane is supply-free (font, landed). Pure-logic among
texture-backed: M1's black polygon, M8's geometry — but both ALSO sample textures, per cites above.
No mint is texture-free except M9.**

## 2. SYNTH ARCHIVES (7 GVMs, 59 textures — title_synth byte law, generalized; receipts printed by
the p3-supply-ask-1 §3 verifier run same-turn on the production staging)

Byte law identical to p3-synth-title-1 §2 except: (i) hdr.size = `8 + 0x26·n` LE @4 (walk anchor
first chunk @ `8+hdr.size` — `gvm_stream_seek(header->size + 8, 0)`, `src/pso/render/TextureLoad.cpp:419`
@pin; **[old-pin]** `text_803DD5E0.cpp:421` is the pre-merge home of the same law), flags BE `0x000F`
@8, count BE @0xA = n; 4-byte zero gap after last dirent (logo_e regime, constant); (ii) **synthetic
marker in the era-SKIPPED dims slot**: dirent u16 @+0x20 = `0x5359` ('SY') instead of the era-observed
`0x0066` — era walker does `record += 2` there (title_synth §2 law), GVRT desc dims authoritative, so
the marker is byte-safe AND machine-detectable (no era archive carries 0x5359 in any dirent); (iii)
fill law per §1 sampled bands: full-texture 16px CI8 0x00/0xFF checkerboard where the consumer
samples uv 0..1 (M1/M2/M3/M5), band-limited rows with all-zero remainder where the consumer samples a
v-band (M4 rows 160..199 of 512; M6/7 rows 168..223 of 256 in tex0, tex1 ALL zero; M8 rows 224..242 ×
cols 0..97). Format 0x09 CI8, TI8x4 swizzle — design choice, NOT a fmt-discovery event (census §2
stop-2 stays armed for real arrivals).

| artifact (path-class, gitignored) | era archive served | size | fnv1a64 (repo prime) | verifier walk |
|---|---|---|---|---|
| `epi_f256_ad_pic_2_synth.gvm` | P1 `f256_ad_pic_2.prs` (M1) | 328128 (0x501c0) | `0x1EFCC40D66D2E5D7` | `GVMH hdr.size=0x138(flags=0x000F count=8)`; GVRT[0..3] fmt=0x9 256x256, [4..7] 128x128; walked 8/8 |
| `epi_f256_backtext_synth.gvm` | P2 `f256_backtext.prs` (M2) | 327966 (0x5011e) | `0xD5FDC1E5828C2A06` | `hdr.size=0xc6 count=5`; 5× fmt=0x9 256x256; 5/5 |
| `epi_f128_ray_synth.gvm` | P3 `f128_ray.prs` (M3) | 657536 (0xa0880) | `0x107850F0AC5AABF3` | `hdr.size=0x5f8 count=40`; 40× fmt=0x9 128x128; 40/40 |
| `epi_f512_midashi_eng_synth.gvm` | P4 `f512_midashi_eng.prs` (M4) | 524412 (0x8007c) | `0x44716CFADD317C0B` | `hdr.size=0x54 count=2`; 2× fmt=0x9 512x512; 2/2 |
| `epi_f256_player_tex_eng_synth.gvm` | N1 (M5) | 65606 (0x10046) | `0xB877663EADEB0F47` | `hdr.size=0x2e count=1`; fmt=0x9 256x256; 1/1 |
| `epi_f256_selectgamen_a_eng_synth.gvm` | N2 (M6/7) | 131196 (0x2007c) | `0x45C10A926D0D4103` | `hdr.size=0x54 count=2`; 2× fmt=0x9 256x256; 2/2 |
| `epi_f256_ad_eng_synth.gvm` | N3 (M8) | 65606 (0x10046) | `0x4836171765964E5B` | `hdr.size=0x2e count=1`; fmt=0x9 256x256; 1/1 |
| `epi_addrawlinetask_synth.prs` | N4 (M10, §3) | 363 (0x16b) | `0xBF714CAF3E3DABC3` | `no container magic — raw PRS stream: receipt = size+fnv only` (census §7 stop-2 grammar honored) |

All ≤ 0x100000 era alloc cap (`PrsTextureLoad.cpp:46` @pin). Each `.gvm` ships a same-named
`.slices.json` sidecar (7 more files, fnvs in the §4 run output) — reference-only, F6.1 law
unchanged: synthetic NEVER feeds `*_eng.slices.json` expectations. Texture names byte-identical vs
the @pin texname rosters cited in §1; every dirent carries dims-slot `0x5359`. Walk-back proof this
turn: all 7 archives re-decoded through an independent TI8x4 mirror — 59/59 payloads exact vs fill
law, every walk end == file end, every dirent marker present.

## 3. `AdDrawLineTask.prs` — RelocatedFile law at pin + structure-only synthetic: BUILD

Loader chain @`8369a016f` (all object-level this turn): `load_draw_line_task_resource`
(`TAdDrawLineCtrl.cpp:144-150`) → `new RelocatedFile("AdDrawLineTask.prs", 0x4800)`
(`TItemLoad.cpp:286-301`): `operator new[](0x4800)`; `create_item_buff`; `read_disc_file` (>0);
`prs_decompress_alloc(item_buff, buffer, size)`; `apply_rel_relocations`
(`MallocLoadFilePrc.cpp:1322-1342`): trailer = last 0x20 of the DECOMPRESSED image (`RelFileTrailer`,
`TRelDataFile.h:8-14`: u32 reloc_offset, u32 reloc_count, pad[8], u32 root_offset, pad[12] — BE guest
reads); patch loop `cur += *offsets++ * 4; *(uaddr*)cur += (uaddr)data` over `reloc_count` u16
word-delta offsets; `root = data + root_offset`. Consumer: `draw_line_task_data = (DrawLineGroup*)root`
(`DrawLineResource.h:14-18`: {s32 key_count; DrawLineKey* keys; DrawLineRecord* lines}, 12 B);
`create_draw_line_ctrl` (`TAdDrawLineCtrl.cpp:160-165`) returns NULL when data absent — scene runs,
ctrls absent; `start_lines_for_key` loops `i != key_count` (`:189-196`), `start_line` skips when
`speed==0` (`:45-49`).

**Verdict: a legal synthetic EXISTS** — with `reloc_count=0` the loop never executes, so no
base-address dependence and no fabricated era pointers/records. Blob: 24 `DrawLineGroup`s (indices
0..0x17 = full tree-wide `create_draw_line_ctrl` cite set, grep this turn: `2, 8..0x17`; this lane
consumes only 8/9/0xA) × 12 zero bytes → every group `key_count=0`, `keys`/`lines` never dereferenced;
trailer `reloc_offset=0, reloc_count=0, root_offset=0` (BE) with the two pad fields carrying
`SYNTH000` / `EPISYNTH-PAD` ASCII (inert: `apply_rel_relocations` reads only the three u32s).
Decompressed image 320 B ≪ 0x4800 cap. Disc form = real PRS stream: literal-only encoder against the
era decoder grammar (`prs.cpp:63-95` @pin: LSB-first control bits, 1=literal, selector-0 + 16-bit-form
`size|hi==0` END; tail control values 0x7F / `((1<<k)-1)|(1<<(k+1))` / 0x02 derived bit-exactly) and
**round-trip self-proved by an independent era-grammar decoder reimplemented in the §4 script**
(`assert prs_decode(stream) == img`, plus 12 tail lengths checked). Zero line content: the T9c seat
gets ctrl OBJECTS (structure leg countable) and ZERO line primitives — era line geometry/color would
be fabricated art, refused per synth-never-owner-art law.

## 4. REGENERATION + DETERMINISM (script lives in this doc, per supply-ask §3 / title_synth §4 precedent)

```python
#!/usr/bin/env python3
"""P3-SYNTH-EPI-1 - synthetic episode/mode-select supply generator.

Zero disc reads: every output byte derived here. Deterministic: no timestamps,
no RNG, no dict-order dependence. Design law: docs/p3-synth-title-1.md (GVMH
hdr 0x2e regime generalized to n dirents: hdr.size=8+0x26n, 4-byte zero gap
before first chunk; dir stride 0x26; GVRT size=chunk->size-8 law; TI8x4 CI8
addressing host/gx/dl/gx_logo_clut.h:133) + docs/p3-t9-census-1.md (texname
rosters byte-identical @8369a016f; sample bands from consumer uv cites).
Fourfold NOT-era labeling: (a) filename carries '_synth', never era name;
(b) sidecar note; (c) docs/p3-synth-epi-1.md receipt; (d) in-archive dims-slot
marker u16 0x5359 'SY' in the era-SKIPPED dir field (title_synth s2 law: era
walker does `record += 2`, GVRT desc dims authoritative) + all-zero rows
outside cited sample bands where the consumer never samples.
Drawline blob: structure-only RelocatedFile image (11+24... 24 groups, all
key_count=0) + 0x20 trailer, zero relocations (reloc_count=0 => apply_rel_
relocations loop never runs, no base-address dependence), PRS-encoded as a
literal-only stream (era decoder law src/pso/system/prs.cpp:63-95 @8369a016f:
LSB-first control bits, 1=literal, terminator 0-bit/1-bit + size=hi=0x00 END).
Usage: python3 gen_epi_synth.py <outdir>
"""
import json, pathlib, struct, sys

FNV_P, FNV_OFF, MASK = 0x100000001B3, 0xCBF29CE484222325, (1 << 64) - 1
def fnv1a64(b):
    h = FNV_OFF
    for c in b:
        h = ((h ^ c) * FNV_P) & MASK
    return h

def cb16(x, y):  # title_synth high-contrast 16px checkerboard, CI8 0x00/0xFF
    return 0xFF if ((x >> 4) ^ (y >> 4)) & 1 else 0x00

def make_gvm(recs):
    """recs: [(name, W, H, fillfn)] -> (gvm bytes, records list)"""
    chunks, srecords, dirent_bytes = b"", [], b""
    for nm, W, H, fill in recs:
        px = bytearray(W * H)
        for y in range(H):
            for x in range(W):
                v = fill(x, y)
                if v:
                    px[32 * ((x >> 3) + (W >> 3) * (y >> 2)) + 8 * (y & 3) + (x & 7)] = v
        payload = bytes(px)
        gvr = b"GVRT" + struct.pack("<I", len(payload) + 8) + struct.pack(">IHH", 0x00000009, W, H) + payload
        chunks += gvr
        srecords.append({"name": nm, "w": W, "h": H, "gvr_len": len(gvr), "fnv": "%016X" % fnv1a64(gvr)})
        dirent_bytes += struct.pack(">H", 0) + nm.encode().ljust(0x1C, b"\0") + struct.pack(">HHI", 0x0009, 0x5359, 0)
    hdr_size = 8 + len(dirent_bytes)
    header = b"GVMH" + struct.pack("<I", hdr_size) + struct.pack(">HH", 0x000F, len(recs)) + dirent_bytes + b"\0" * 4
    assert len(header) == 8 + hdr_size
    gvm = header + chunks
    off = len(header)
    for r in srecords:
        r["off"], r["size"], r["attr"] = off, r.pop("gvr_len"), 0
        off += r["size"]
    return gvm, srecords

FULL = lambda nm, W, H: (nm, W, H, cb16)
BAND = lambda nm, W, H, y0, y1: (nm, W, H, lambda x, y, a=y0, b=y1: cb16(x, y) if a <= y < b else 0)
CURB = lambda nm: (nm, 256, 256, lambda x, y: cb16(x, y) if 224 <= y <= 242 and x <= 97 else 0)
ZERO = lambda nm, W, H: (nm, W, H, lambda x, y: 0)

ARCHIVES = {
    # era archive -> [synth gvm filename | (texname,W,H,fill)]
    "f256_ad_pic_2": ("epi_f256_ad_pic_2_synth", [
        FULL("f256_adpic01", 256, 256), FULL("f256_adpic02", 256, 256),
        FULL("f256_adpic03", 256, 256), FULL("f256_adpic04", 256, 256),
        FULL("f128_adpic05", 128, 128), FULL("f128_adpic06", 128, 128),
        FULL("f128_adpic07", 128, 128), FULL("f128_adpic08", 128, 128)]),
    "f256_backtext": ("epi_f256_backtext_synth", [FULL("f256_backtext0%d" % i, 256, 256) for i in range(1, 6)]),
    "f128_ray": ("epi_f128_ray_synth",
        [FULL("f128_ray_left%02d" % i, 128, 128) for i in range(1, 21)] +
        [FULL("f128_ray_right%02d" % i, 128, 128) for i in range(1, 21)]),
    "f512_midashi_eng": ("epi_f512_midashi_eng_synth", [
        BAND("f512_midashi_eng", 512, 512, 160, 200),      # title idx 4: v=40*4/512..40*5/512 (TAdTitleGC.cpp:67-69)
        ZERO("f512_midashi_eng_b", 512, 512)]),            # layer>0xB false for title 4 (TAdTitleGC.cpp:136)
    "f256_player_tex_eng": ("epi_f256_player_tex_eng_synth", [FULL("f256_player_tex_eng", 256, 256)]),
    "f256_selectgamen_a_eng": ("epi_f256_selectgamen_a_eng_synth", [
        BAND("f256_selectgamen_a_eng", 256, 256, 168, 224),  # rows 6/7 x 28px cells (TAdSelectTxtSubGC.cpp:75-78)
        ZERO("f256_selectgamen_b_eng", 256, 256)]),          # row>8 false here (TAdSelectTxtSubGC.cpp:64)
    "f256_ad_eng": ("epi_f256_ad_eng_synth", [CURB("f256_ad_eng")]),  # v 0.875..0.9453125 u 0..0.37890625 (TAdSelectCurGC.cpp:45-73)
}

def prs_encode_literal(data):
    """Literal-only PRS stream, era decoder law (prs.cpp:63-95 @8369a016f)."""
    # op order per era decoder: control bits, then each op's src byte immediately.
    # tail variants: k<8 literals then match-bit0 + 16b-form-bit1 + size=hi=0 -> END.
    out = bytearray()
    n = len(data)
    i = 0
    while i < n:
        k = min(8, n - i)
        if k == 8:
            out.append(0xFF)
        elif k == 7:
            out.append(0x7F)  # bits0-6 literal, bit7=0 exits literal loop -> next ctrl bit0=1 -> 16b END
            out += data[i:i+7]
            out += bytes([0x01, 0x00, 0x00])
            return bytes(out)
        else:
            out.append((1 << k) - 1 | (1 << (k + 1)))
            out += data[i:i+k]
            out += bytes([0x00, 0x00])
            return bytes(out)
        out += data[i:i+k]
        i += k
    out += bytes([0x02, 0x00, 0x00])  # n%8==0: bit0=0,bit1=1 -> 16b form -> END
    return bytes(out)

def prs_decode(data):
    """Mini decoder mirroring era grammar exactly; used to self-prove the stream."""
    out = bytearray(); i = 0; ctrl = 0; bits = 1
    def rb():
        nonlocal i
        v = data[i]; i += 1; return v
    def cb():
        nonlocal ctrl, bits
        bits -= 1
        if bits == 0:
            ctrl = rb(); bits = 8
        v = ctrl & 1; ctrl >>= 1; return v
    while True:
        while cb():
            out.append(rb())
        if cb():
            size = rb(); hi = rb()
            if (hi | size) == 0:
                return bytes(out)
            off = (hi << 5) + (size >> 3) - 0x2000
            size &= 7
            size = size + 2 if size else rb() + 1
        else:
            a = cb(); size = a * 2 + cb() + 2; off = rb() - 0x100
        off += len(out)
        for _ in range(size):
            out.append(out[off]); off += 1

# --- drawline blob: 24 groups (cited tree-wide indices 0..0x17), all key_count=0 ---
groups = b"\x00" * (24 * 12)
trailer = struct.pack(">II", 0, 0) + b"SYNTH000" + struct.pack(">I", 0) + b"EPISYNTH-PAD"
img = groups + trailer
assert len(trailer) == 0x20 and len(img) == 0x140
stream = prs_encode_literal(img)
assert prs_decode(stream) == img, "PRS self-check failed"

out = pathlib.Path(sys.argv[1])
lines = []
for era, (fn, recs) in sorted(ARCHIVES.items()):
    gvm, srecs = make_gvm(recs)
    assert len(gvm) <= 0x100000, era  # era 1 MiB alloc law (title-supply s1 S2)
    (out / (fn + ".gvm")).write_bytes(gvm)
    side = {"archive": {"size": len(gvm), "fnv": "%016X" % fnv1a64(gvm)}, "count": len(srecs),
            "era_archive": era + ".prs",
            "records": [dict(r, i=i) for i, r in enumerate(srecs)],
            "note": ("SYNTHETIC placeholder - NOT era art (filename/sidecar-note/doc-receipt/"
                     "dims-slot-0x5359+zero-band fourfold labeling, docs/p3-synth-epi-1.md; design"
                     " pattern docs/p3-synth-title-1.md). Never counts as genuine in a gate receipt;"
                     " hashes are runtime-reference only (p2-frames F6.1).")}
    (out / (fn + ".slices.json")).write_text(json.dumps(side, indent=1) + "\n")
    sj = (out / (fn + ".slices.json")).read_bytes()
    lines.append("%s.gvm  size=%d(0x%x) fnv=0x%016X  count=%d" % (fn, len(gvm), len(gvm), fnv1a64(gvm), len(srecs)))
    lines.append("%s.slices.json  size=%d fnv=0x%016X" % (fn, len(sj), fnv1a64(sj)))
(out / "epi_addrawlinetask_synth.prs").write_bytes(stream)
lines.append("epi_addrawlinetask_synth.prs  size=%d(0x%x) fnv=0x%016X  (image %dB: 24 zero DrawLineGroups + RelFileTrailer, reloc_count=0)"
             % (len(stream), len(stream), fnv1a64(stream), len(img)))
print("\n".join(lines))
```

Extract + run (repo root):
```
awk '/^```python$/{f=1;next}/^```$/{f=0}f' docs/p3-synth-epi-1.md > /tmp/gen_epi_synth.py
python3 /tmp/gen_epi_synth.py host/bringup/local_assets
```

**Determinism proof (this turn):** two independent runs into separate scratch dirs produced
byte-identical output across all 15 files (`files: 15 | byte-ident A==B: True`), and the production
run into `host/bringup/local_assets/` matches (same 15 fnvs as the §2 table + sidecars; verifier
re-run on staged bytes prints those exact values).

## 5. T9c SEAT CONSUMPTION CONTRACT — `GX_EPI_*` (namespace consistent with `GX_TITLE_*` precedent, p3-title-supply-1 §5)

One hook per archive (precedent: `GX_LOGO_GVR`/`GX_LOGO_GVP` pair per-file), same load/refusal law:
magic sniff at 0 (`GVMH` → parse direct; PRS stream → landed host decoder first,
`PrsTextureLoad.cpp:40-48` @pin equivalence); size ≤ 0x100000; unset ⇒ zero supply output
(fixture regime); set-but-unreadable/oversize ⇒ rc=2 fail-loud; `GX_EPI_SYNTHETIC=1` REQUIRED to
accept a non-era-named archive (absent ⇒ synthetic path refuses, no silent fallback; present ⇒ receipt
line prints `SYNTHETIC episode-select supply — NOT era art`).

| Env var | Artifact staged | Discharges (census §2 rows) |
|---|---|---|
| `GX_EPI_BACK_PIC2_GVM` | `epi_f256_ad_pic_2_synth.gvm` | P1 — M1 8-quad backdrop leg |
| `GX_EPI_BACKTEXT_GVM` | `epi_f256_backtext_synth.gvm` | P2 — M2 1-quad 15-f cycle leg |
| `GX_EPI_RAY_GVM` | `epi_f128_ray_synth.gvm` | P3 — M3 entry-anim ≤4-quad leg (32-f window) |
| `GX_EPI_MIDASHI_GVM` | `epi_f512_midashi_eng_synth.gvm` | P4 — M4 8-quad slide-in leg |
| `GX_EPI_PLAYER_TEX_GVM` | `epi_f256_player_tex_eng_synth.gvm` | N1 — M5 2-quad leg |
| `GX_EPI_SELECTGAMEN_GVM` | `epi_f256_selectgamen_a_eng_synth.gvm` | N2 — M6/7 16-sub-quad leg |
| `GX_EPI_CUR_GVM` | `epi_f256_ad_eng_synth.gvm` | N3 — M8 6-quad cursor leg |
| `GX_EPI_DRAWLINE_PRS` | `epi_addrawlinetask_synth.prs` | N4 — M4/M9/M10 ctrl-object construction (zero line prims, §3) |
| `GX_EPI_SYNTHETIC=1` | gate, all of the above | no era-name acceptance; loud-marked receipts |

These discharge the SYNTH-leg supply requirement of census §4 T9c (41-quad silhouette + ctrl
structure) only. All 8 GENUINE owner-ask rows stay live and unmodified — staging a real arrival still
prints its own NEW-arrival receipt line (title_synth §1 precedent, row-unaffected law).

## 6. HONEST LIMITS

- **Naming ambiguity stands (census §0/§5):** this supply serves `TAdSelectGameModeGC` (2-button
  mode picker). If the milestone means `TAdStorySelectGC` (episode picker), re-anchor needed — M1-M4
  classes may be shared but must be re-censed there; **owner footage ask (§5 census) unchanged and
  still the cheapest resolver.**
- Checkerboard placeholders, not silhouettes; button labels are BAKED in era N2 pixels
  (census M6/7) — no font lane can substitute; rows read as flat pattern until real `f256_selectgamen_a_eng` lands.
- Drawline synthetic yields ctrl objects + zero line prims (fabricated line geometry refused, §3);
  T9c line-primitive legs stay counted-until-genuine.
- fmt 0x09 CI8 is a design choice; real-archive fmts remain a fmt-discovery event per arrival
  (census §2/stop-2: outside {0x09, 0xa08, 0x0E} ⇒ STOP-census-ask).
- Texture dims inferred from name prefix + full-uv consumer cites (f256→256², f128→128², f512→512²);
  real archives could differ — arrival re-derivation still required.
- Drawline group count 24 = max cited tree-wide at pin; real blob may carry more (unknown).
- a3-fix unlanded ⇒ index-only contrast (0x00/0xFF), color-regime agnostic; guide/banner STRINGS
  still entry-ids only (D-F7-3 law untouched).
- Sidecars reference-only (F6.1); synthetic never counts genuine in any gate receipt; T4-style
  FULL-genuine legs for this screen still require the 8 real files.

Discipline: zero builds, zero launches, zero disc reads; era reads object-level @`8369a016f`,
submodule untouched; host untouched except this doc + gitignored local_assets staging (14→29
entries, bytes never committed); disc paths never printed, local_assets path-class names only;
no kanban; own-path add exactly one file; no -A, no amend, no push; Scott Lowry identity.
*Claims==stat: docs/p3-synth-epi-1.md*

