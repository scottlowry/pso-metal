# P3-A3-DISCRIMINATORS-1 — A3 footage discriminator PRE-COMPUTE: the 32/34 rc-retype slots as ONE comparison (zero-build, 2026-12-01)

**Purpose.** The moment Scott supplies ONE signboard/main-menu frame (supply sheet row A3),
the rc-retype slots 32/34 verdict must be a single comparison, not a session. This doc
pre-computes every discriminator pixel from committed era byte sources only; the checker
script SPEC in §6 prints the verdict in one run. No owner image exists yet — the script is
NOT run against any owner image (none exists). HEAD `282a817` verified same-turn at write;
submodule gitlink `external/pso-decomp` = `8369a016f…` (ls-tree same-turn, checkout untouched,
read-only). Every anchor below re-derived THIS turn by a stdlib-python port of the landed
loader grammar (`gx_logo_clut.h:51-64` oldpol + V-bitrep, both verbatim at `3f453c7`;
`gxh_pal8_clut_expand_ti8x4` :134-143; CI4 twins in `gx_menu_dl.h:227-240` +
`gx_menu_driver.cpp:98-135`). No new decoder laws; no host file edited; no build.

**Laws (ported verbatim, 3f453c7).**
- OLD (landed pre-fix, `gxh_rgb5a3_rgba8_oldpol`): bit15=1 → RGBA444 nibbles ×17, α=(v>>12)&7 (0→transparent, else ×255/7 floor); bit15=0 → RGB555 ×255/31, a=255.
- NEW (V-bitrep, `gxh_rgb5a3_rgba8` @3f453c7): bit15=1 → RGB555 bit-rep (`(c<<3)|(c>>2)`), a=255; bit15=0 → RGBA444 bit-rep (`(c<<4)|c`, α `(a<<5)|(a<<2)|(a>>1)`).
- Fallback V-floor (ext-order + floor) retained for reference only — not adopted.

**Asset goldens re-verified THIS turn (all MATCH):** `sinbd.gvr` 65552 B fnv `580CC3F5451A3EDC` · `hyouji_a.gvp` 528 B fnv `7818A36ACF96C1EB` · `b256_menutext01_e.GVP` 48 B fnv `BD4DD1C8E5D4569E` · `S18all04.fon` 650880 B fnv `9FC7883109C94D02` · CI4 page raw fnv `718A773131A3473D` (matches p3-a3-impact-1 §2 invariant class) · bank fnv OLD `5430FC251C0E5F40` / V-BITREP `40A37C89BD9DC619` / V-FLOOR `C9EA0308B3E522F4` (all three reproduce witness §4 / a3-fix §2a exactly) · opaque/alpha: OLD 93/163, V-BITREP 187/69 · page fnv OLD `3FEBC95CA3096AB4` / V-BITREP `A88C5A36FCE92E31` / V-FLOOR `924D6BE10A84FFE4` · box fnv OLD `75E6E1F3C5B61E26` / V-BITREP `8A580ADF570EF35B` / V-FLOOR `34A90D91CE9B171B`.

## 1. Discriminator table (every anchor pixel, OLD vs NEW, raw + over-black composited)

Screen coords assume the accepted 1:1 quad geometry (256² signboard at (192,112); R-b text block at (70,330), 18-px tall, 66-px span). "Over-black" = source-over composite on the actual black window interior — the honest footage-relevant form for semi-transparent cells. Raw = uncomposited RGBA.

| # | cell | texel/page | bank val | OLD (landed) | NEW (V-bitrep) | raw Δ | over-black Δ | discriminates? |
|---|---|---|---|---|---|---|---|---|
| 1 | signboard (274,114) | texel (82,2) idx2 | `0x6011` | (197,0,139)/255 magenta | (0,17,17)/219 near-black | 197 | 197 | **YES** |
| 2 | signboard (221,119) | texel (29,7) idx3 | `0xCEF7` | (238,255,119)/145 olive | (156,189,189)/255 pale teal | 110 | 121 | **YES** |
| 3 | menu stem (71,335) | page (1,5) idx3 | `0x7BBB` | (246,238,222)/255 cream | (187,187,187)/255 gray | 59 | 59 | **YES** (weakest) |
| 4 | menu O AA (95,332) | page (43,2) idx2 | `0x5000` | (164,0,0)/255 red | (0,0,0)/182 near-black | 164 | 164 | **YES** |
| 5 | menu S stem (84,332) | page (23,2) idx3 | `0x7BBB` | (246,238,222)/255 cream | (187,187,187)/255 gray | 59 | 59 | YES (same as #3) |
| 6 | menu S hole (89,332) | page (28,2) idx1 | `0x0000` | (0,0,0)/255 solid black | (0,0,0)/0 hole | 255 | **0** | **NO over black** — flag, see §3 |

Over-black composited: OLD `(197,0,139)` vs NEW `(0,15,15)` for #1; OLD `(135,145,68)` vs NEW `(156,189,189)` for #2; OLD `(164,0,0)` vs NEW `(0,0,0)` for #4; #3 both opaque (no change).

**The four headline anchors (#1–#4) all discriminate.** #6 (hole-vs-solid) is NOT a valid discriminator over the black interior — do not use it; it discriminates only over a non-black backdrop.

## 2. Decision rule + tolerance band (single comparison)

Per anchor cell, for an observed footage pixel O (composited RGB over the window interior):
- d_OLD = max-channel distance(O, OLD-composited prediction); d_NEW = same vs NEW-composited prediction.
- **Tolerance band: ±20 per channel** (stated engineering rule, NOT a measured constant — the repo has no measured footage tolerance; witness §3 notes sub-1 deltas are invisible, and the min anchor margin is 59 = 1.5× the band, all others ≥2×).
- **Ruling:** d_OLD ≤ 20 and d_NEW > 20 → **OLD law** (landed anchors stand — the 32/34 flip dies). d_NEW ≤ 20 and d_OLD > 20 → **NEW law** (V-BITREP — the 32/34 flip stands, rc-retype §8.1 gate). Both ≤ 20 or both > 20 → **AMBIGUOUS** → no ruling (stop-2), do not seat.
- **32/34 slots verdict:** majority of the 4 headline cells (#1–#4) say NEW → 32/34 slots flip (V-bitrep gate law, a3-fix §2 tables). Majority say OLD → 32/34 slots stay (landed anchors). Mixed or ambiguous → no verdict, owner decides.
- **V-floor vs V-bitrep is NOT adjudicable from footage** (α 218↔219, sub-1) — the checker prints OLD vs NEW only; the V-floor column is shown for reference and must not be read as a verdict.
- Canvas-scale caveat: coords assume the accepted 256²@(192,112) signboard and (70,330) R-b text block. A differently-scaled/cropped footage frame must be mapped first (checker accepts `--x0 --y0 --scale`).

## 3. Neighborhood scan — top-3 discriminating coords per anchor (computed THIS turn)

Rank = position in the ±N-px neighborhood sorted by raw max-delta (higher = stronger). Honest caveat: the raw-delta top-3 for cells #1/#3/#4 are hole/alpha cells whose over-black delta collapses to 0 — raw Δ ≠ discriminating-over-backdrop; the over-black top-3 is the honest list.

| anchor | anchor rank | raw top-3 | over-black top-3 |
|---|---|---|---|
| #1 (274,114) | 34/117 | (268,112),(269,112),(270,112) d=255 | (268,112),(269,112),(270,112) d=255 |
| #2 (221,119) | 130/169 | (215,113),(216,113),(217,113) d=255 | (224,113),(225,113),(226,113) d=255 |
| #3 (71,335) | 26/77 | (72,331),(73,331),(74,331) d=255 — **hole cells, d=0 over black** | (71,332),(72,334),(72,335) d=164 |
| #4 (95,332) | 11/88 | (96,331),(97,331),(98,331) d=255 — **hole cells, d=0 over black** | (95,332),(94,333),(90,334) d=164 |

Anchor-vs-neighbor note: the anchors are NOT the strongest local cells — that is expected (they are the supply-sheet-named pixels). All four still discriminate solidly (raw ≥59, over-black ≥59). The stronger neighbors (#1/#2: d=255; #3/#4 over-black: d=164) are usable as confirmation cells.

## 4. NOT-READY rows (named, partial commit)

- Full 34-slot re-derivation of the rc-retype anchors against footage — NOT done (the four headline discriminators + scan are done; the full bank-cell census, all G-cells and all T-cells under both laws, was not re-run).
- Full-page neighborhood scan (every texel, not just ±6) — NOT done.
- G-C1/C2/C3/C4/C5/C6/C7/C8/C9/C10/D11/D12/D13 full neighborhood scans — NOT done (only the 4 anchors + secondary cells).
- Owner-image run of the checker — impossible today (no image). The script SPEC below is NOT run against any owner image.
- V-floor vs V-bitrep split (α 218↔219) — NOT adjudicable from footage by design; out of scope for this doc.

## 5. Verdict

**READY-FOR-FOOTAGE** for the four headline discriminators (#1–#4): each discriminates under both raw and over-black compositing with ≥1.5× the stated ±20 tolerance band. The 32/34 verdict is a single comparison once the owner supplies the frame (§2 rule). NOT-READY rows are named in §4 — the full 34-slot census and full-page scan are NOT complete; do not present them as done.

## 6. Checker script SPEC (paste-ready; python stdlib only; NOT run against any owner image)

```python
#!/usr/bin/env python3
"""a3_discriminators_check.py — ONE comparison, four anchor cells.
Takes the owner footage PNG path + optional --x0 --y0 --scale mapping.
Prints VERDICT lines. Stdlib only (zlib/struct/argparse/sys)."""
import argparse, struct, zlib

def load_png_rgb(p):                       # canonical reader grammar
    d = open(p, 'rb').read(); i = 8; idat = b''
    while i < len(d):
        ln = struct.unpack('>I', d[i:i+4])[0]; typ = d[i+4:i+8]; data = d[i+8:i+8+ln]; i += 12 + ln
        if typ == b'IHDR': w, h, bd, ct = struct.unpack('>IIBB', data[:10])
        elif typ == b'IDAT': idat += data
    raw = zlib.decompress(idat); ch = {0: 1, 2: 3, 6: 4}[ct]; stride = w * ch
    out = bytearray(stride * h); prev = bytearray(stride); pos = 0
    for y in range(h):
        f = raw[pos]; pos += 1; line = bytearray(raw[pos:pos+stride]); pos += stride
        if f == 1:
            for x in range(ch, stride): line[x] = (line[x] + line[x-ch]) & 255
        elif f == 2:
            for x in range(stride): line[x] = (line[x] + prev[x]) & 255
        elif f == 3:
            for x in range(stride):
                a = line[x-ch] if x >= ch else 0
                line[x] = (line[x] + ((a + prev[x]) >> 1)) & 255
        elif f == 4:
            for x in range(stride):
                a = line[x-ch] if x >= ch else 0; b = prev[x]; c = prev[x-ch] if x >= ch else 0
                pp = a + b - c; pa, pb, pc = abs(pp-a), abs(pp-b), abs(pp-c)
                pr = a if pa <= pb and pa <= pc else (b if pb <= pc else c)
                line[x] = (line[x] + pr) & 255
        out[y*stride:(y+1)*stride] = line; prev = line
    return w, h, ch, out

# --- laws (verbatim ports, gx_logo_clut.h @3f453c7) ---
def oldpol(v):
    if v & 0x8000:
        a = (v >> 12) & 7
        return ((v >> 8) & 0xF) * 17, ((v >> 4) & 0xF) * 17, (v & 0xF) * 17, (0 if a == 0 else a * 255 // 7)
    return ((v >> 10) & 0x1F) * 255 // 31, ((v >> 5) & 0x1F) * 255 // 31, (v & 0x1F) * 255 // 31, 255
def vbitrep(v):
    if v & 0x8000:
        r = (v >> 10) & 0x1F; g = (v >> 5) & 0x1F; b = v & 0x1F
        return (r << 3) | (r >> 2), (g << 3) | (g >> 2), (b << 3) | (b >> 2), 255
    a = (v >> 12) & 7; r = (v >> 8) & 0xF; g = (v >> 4) & 0xF; b = v & 0xF
    return (r << 4) | r, (g << 4) | g, (b << 4) | b, (a << 5) | (a << 2) | (a >> 1)

# --- anchor cells: screen coords assumed at the accepted geometry; --x0/--y0/--scale remap ---
ANCHORS = [
    # (name, canvas_x, canvas_y, old_rgb, old_a, new_rgb, new_a)
    ("signboard (274,114)", 274, 114, (197, 0, 139), 255, (0, 17, 17), 219),
    ("signboard (221,119)", 221, 119, (238, 255, 119), 145, (156, 189, 189), 255),
    ("menu stem (71,335)", 71, 335, (246, 238, 222), 255, (187, 187, 187), 255),
    ("menu O AA (95,332)", 95, 332, (164, 0, 0), 255, (0, 0, 0), 182),
]
TOL = 20

def over_black(rgb, a):
    a_f = a / 255.0
    return tuple(int(round(c * a_f)) for c in rgb)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("png")
    ap.add_argument("--x0", type=float, default=0.0)
    ap.add_argument("--y0", type=float, default=0.0)
    ap.add_argument("--scale", type=float, default=1.0)
    args = ap.parse_args()
    w, h, ch, buf = load_png_rgb(args.png)
    print(f"frame {w}x{h} ch{ch}")
    votes = {"OLD": 0, "NEW": 0, "AMBIGUOUS": 0}
    for name, cx, cy, old_rgb, old_a, new_rgb, new_a in ANCHORS:
        px = int(round(args.x0 + cx * args.scale))
        py = int(round(args.y0 + cy * args.scale))
        if not (0 <= px < w and 0 <= py < h):
            print(f"VERDICT {name}: OUT-OF-FRAME ({px},{py})"); votes["AMBIGUOUS"] += 1; continue
        o = py * w * ch + px * ch
        rgb = (buf[o], buf[o+1], buf[o+2])
        old_c = over_black(old_rgb, old_a)
        new_c = over_black(new_rgb, new_a)
        d_old = max(abs(rgb[i] - old_c[i]) for i in range(3))
        d_new = max(abs(rgb[i] - new_c[i]) for i in range(3))
        if d_old <= TOL and d_new > TOL: verdict = "OLD-LAW (landed)"
        elif d_new <= TOL and d_old > TOL: verdict = "NEW-LAW (V-bitrep)"
        else: verdict = "AMBIGUOUS"
        votes["OLD" if verdict.startswith("OLD") else ("NEW" if verdict.startswith("NEW") else "AMBIGUOUS")] += 1
        print(f"VERDICT {name}: observed {rgb} | OLD-comp {old_c} d={d_old} | NEW-comp {new_c} d={d_new} -> {verdict}")
    print(f"32/34 SLOTS: OLD {votes['OLD']} | NEW {votes['NEW']} | AMBIGUOUS {votes['AMBIGUOUS']} -> "
          + ("FLIP (V-bitrep gate)" if votes["NEW"] > votes["OLD"] and votes["NEW"] > votes["AMBIGUOUS"]
             else "STAY (landed gate)" if votes["OLD"] > votes["NEW"] and votes["OLD"] > votes["AMBIGUOUS"]
             else "NO-VERDICT (owner decides)"))

if __name__ == "__main__":
    main()
```

The checker is paste-ready into `/tmp/` (machine-local, never committed) and prints one
`VERDICT` line per anchor plus a `32/34 SLOTS` summary line. It is NOT run against any
owner image (none exists); run it only once the owner supplies the frame.

## 7. Provenance + discipline

Zero-build; committed reads via `git show HEAD:` only; working tree never read as source
except `local_assets` bytes (path-class names only, never printed, bytes never committed);
submodule gitlink `8369a016f` ls-tree same-turn, checkout untouched; disc paths never printed;
live sibling docs stayed out; no -A/amend/push/kanban; own-path add exactly this file;
Scott Lowry identity. Claims==stat: docs/p3-a3-discriminators-1.md (1 file).
