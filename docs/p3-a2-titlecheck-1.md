# P3-A2-TITLECHECK-1 — A2 title-footage intake kit: ONE owner frame → one-command verdict (ZERO-BUILD, own-path, 2026-12-01)

**Purpose.** Supply sheet row A2 (docs/p3-supply-ask-consol-1.md, f3fcfe6): Scott owes ONE post-PRESS-START title frame from his EP1-US footage — the ±0 era anchor no synthetic render can substitute (T4-synth genuine legs + eyeball H-5/§284 rows gate on it). This doc makes that ONE frame worth a ONE-COMMAND verdict the moment it lands. The checker script SPEC is authored in-doc, NOT run (no owner image exists); nothing is staged, committed, or built.

HEAD `6f7378c` verified same-turn; submodule gitlink `external/pso-decomp` = `8369a016f…` (ls-tree same-turn, checkout untouched, era reads never performed). Read IN FULL this turn (committed reads, `git show HEAD:` only): docs/p3-a3-discriminators-1.md (§6 checker-script SPEC grammar — mirrored, NOT re-derived), docs/p3-supply-ask-consol-1.md (f3fcfe6 A1/A2 rows), docs/p3-eyeball-pack-1.md (H-5 caveat row + §3 WITNESS grammar + §4 caption law + §5 vision-QA rules), docs/p3-t4-synth-presheet-2.md (`git ls-tree HEAD docs | grep -i presheet` — located exactly: docs/p3-t4-synth-presheet-2.md; its §6 E4 landing-receipt addendum is the only law the eyeball pack cites from it), docs/p3-t4-presheet-1.md (§1.2/§1.3/§1.4 geometry+timing+V-band/depth laws), docs/p3-title-supply-1.md §2 (record inventory + PRESS START resolution), docs/p3-synth-title-1.md §1/§2 (synth title bytes + landed loader grammar), docs/p3-t5-presheet-1.md §1/§2 (N=121 wave anchors). Provenance shas verified `merge-base --is-ancestor` YES same-turn: f3fcfe6 c317ce5 718b545 c797bc0 73a430e 0febdd9 cc9a0ce 991c27f 3818bf5 9e752df de04cca a280bcd 88edd5c 282a817 2e7eae8. **CITE-DEFER (not ancestor-claimed in this commit): 7600a02 611403f b4f8aed 006053b 6d10938 — provenance/adoption cites only (88edd5c = a3-discriminators adoption); no ancestor-claim asserted for these.** `93f0e5fa` disclosed as waiver-LAW value, never ancestor-claimed.

**Pointer honesty (stated, not papered):** the task-named law "title_layout_rows/texgen_budget §11" does NOT exist in any committed doc — no literal `title_layout_rows` or `texgen_budget` string appears in the presheet, eyeball pack, or any doc/ (machine-grepped same-turn). What the eyeball pack actually cites from the presheet is §6 E4 (landing-receipt contents: k4 11/12 + SG-3 wire-stream golden). The layout-row / V-band / depth laws live in p3-title-supply-1 §2 + p3-t4-presheet-1 §1.2–§1.5; the "slide-in" mechanic belongs to the mode-select chain (T9c, TAdTitleGC 10-frame banner window), NOT the title chain — the title chain's timing constants are the wave/pulse/rings laws typed below. No law is invented to fill the gap.

## 1. The A2 ask (supply-ask-consol-1 §A row A2, f3fcfe6)

**Ask:** capture ONE post-PRESS-START frame from the owner's own PSO EP1-US play footage. Owner image, NOT a file — never staged, never committed, never a local_assets drop (that path-class holds disc-derived bytes; a captured frame is an owner artifact). Blocks: T4/T5 ±0 pixel anchor + owner-eyeball era-art acceptance (H-5/§284); no anchor exists today (supply census 0/12).

**What a supplied frame MUST show to be usable:**

| # | Row | Law (source) | Verifiable today? |
|---|---|---|---|
| F1 | Whole composed **640×480** title-present render, 4:3 (preview grammar — eyeball-pack §2; t4-presheet-1 §7-Q5 view override 640×480) — no crops, no alpha strips, no index swatches, no montage/derivative | YES (dims) |
| F2 | **Post-PRESS-START phase** — PRESS START prompt visible (state 0; H-5 anchor; t4 §1.3 state-0 = record 0xA drawn only) | YES (band present) |
| F3 | **Original artifact only** — no re-encode, no rescale, no crop, no montage derivative (bb-anchor-1 precedent: scaled+re-encoded PC captures are corroborating-only, never disc-truth; eyeball §5.2 two-independent-images rule; seq9/seq8 lossy-derivative trap) | YES (declared by owner; checker never regenerates) |
| F4 | Never committed, never in repo — `git ls-files \| grep -ciE '\\.png$\|\\.ppm$\|capture'` == 0 invariant (t45 §2) | YES (checked at intake) |
| F5 | No `Title_eng.prs/.gvm` bytes exist (supply A1 ABSENT — supply-ask-consol-1 §A; supply-preflight @a280bcd: 7 ABSENT rows, FAIL-CLOSED-RISK) — so era-TRUE pixels are UNKNOWN; the frame validates geometry/phase/timing only today | N/A (blocker, named) |

## 2. What is computable NOW (geometry, layout rows, timing constants, V-band/depth law rows)

All normalized coords = era const / 640×480 frame. `1:1` assumed (R-a/R-b precedent); OQ-5 view_scale 0.85f (t4-presheet-1 §7-Q5; TTitleScene.cpp:361-373) is a caveat, never silently fixed — the checker prints a SCALE-UNCERTAINTY row, never a fix.

**PRESS START quad (record 0xA, era-law typed):** rect (193,338)–(449,370) → x0=**0.3015625**, y0=**0.7041667**, x1=**0.7015625**, y1=**0.7708333** (w 0.4, h 0.0666667); uv (0,0)–(255/256,31/256) = u 0..**0.99609375**, v 0..**0.12109375**; texid 0 (`f256_ad`); flags 0x22 (tint + additive); depth −10 → wire z −10.0f = `0xC1200000`; state 0 draws ONLY this record (t4 §1.3). Center (321,354) → (**0.5019531**, **0.7375**).

**Menu rows 0xB..0xE (state 1/2, NOT present in state 0):** (193, 300/332/364/396), 256×32 each, texid 0, flags 0x20, color0 `0xFFFFFFFF`:
- row 0xB: y0=**0.625**, y1=**0.6916667** (uv band 32..63 → v 0.125..0.24609375)
- row 0xC: y0=**0.6916667**, y1=**0.7583333** (uv band 64..95 → v 0.25..0.37109375)
- row 0xD: y0=**0.7583333**, y1=**0.825** (uv band 96..127 → v 0.375..0.49609375)
- row 0xE: y0=**0.825**, y1=**0.8916667** (uv band 128..159 → v 0.5..0.62109375)

**Background layers (always drawn, state-independent):** 8 logo tiles tex 13..20 (`s256_1st_title01..08`), uv (0,0)–(1,1), opaque, depth **−150** → z-word **−150.0f**; 8 layer tiles tex 3..10 (`f256_titlealpha01..08`), blended, depth **−130** → z-word **−130.0f**; pulse (depth **−140** → z-word **−140.0f**): centered (320,200)→(**0.5**, **0.4166667**), half-size 0.5·128·4.2t, tex 12 (`f512_mahoujin_b`), uv (0.57421875,0)–(0.82421875,0.25); rings (depth **−120** → z-word **−120.0f**): 5 rotated quads, center (320,220)→(**0.5**, **0.4583333**), tex 11 (`f512_mahoujin`) uv 0..0.83984375² radius 430; tex 12 uv 0..0.34765625² radius 178; 3 orbitals uv (0.349609375,0)+0.203125² radius 104 at offsets {(-137,-79),(137,-79),(0,156)}.

**Overlay (drawn last):** quads (64,61)–(320,317) → (**0.1**, **0.1270833**)–(**0.5**, **0.6604167**) and (320,61)–(576,317) → (**0.5**, **0.1270833**)–(**0.9**, **0.6604167**), uv (0,0)–(1,1), tex 1/2, depth 0.1 → z-word **−10.0f**.

**Timing constants (title chain — no slide-in mechanic; slide-in is T9c's):**
- Wave (SG-3): `wave = 1.0f + sin_table_lookup((s32)(182.04445f*(f32)((frame % 120) * 3))); color.a = wave / 2.0f` — 120-frame period (182.04445 ≈ 65536/360, 3°/frame); alpha ∈ [0,1]; anchors **f=0→127, f=30→255, f=60→127, f=90→0, f=119→120, f=120≡f=0** (§1.4 note vector).
- Pulse: fires only when `frame % 300 ∈ [150,170]` (20 frames/300, 6.67% duty); grayscale fade `c = 255*(1-t)`, `t=(n-150)/20`.
- Rings angle: `lobby_global_flags&2 ? frame<<16/450 : (u32)frame<<16/900` (&1 negates); rings color trapezoid `calc_pulse_flash_color(0,0x58,0x73,frame,300,150,165,180)` per **300-frame** period.
- Menu state machine: state 0 = PRESS START only; state 1/2 = records 0xB..0xE + cursor triples (state 1: records 15-18 frame 15 (16×18, uv (0,224)-(15,241)), 19-22 frame 19 (224-px bar, uv (16,224)-(31,241)), 23-26 frame 23 (uv (32,224)-(47,241)); state 2: records 27-38). `frame++` per run_task.

**Synth title bytes (reference only, never substitute):** `title_synth.gvm` 65606 B fnv `0xFC1F1EB79CB71A66` (GVMH hdr.size=0x2E flags=0x000F count=1; GVRT[0] fmt=0x09 256×256 CI8; 1/1 walked; chunk bytes = 16px checkerboard band v=0..31 × u=0..255, TI8x4 law `off = 32*((x>>3)+(w>>3)*(y>>2)) + 8*(y&3) + (x&7)`; rows v≥32 uniform 0x00 — the synthetic signature) + `title_synth.slices.json` 607 B fnv `0xEB23B61F7CBA5376` (slice rec 0 `f256_ad` off 54 size 65552 w 256 h 256 fnv `0x6BF718ECA9BD93F4`). Loader grammar = landed GVMH walk (`text_803DD5E0.cpp:394-463`-era law: GVMH → dir → `seek(size+8)` → per-texture GVRT, payload `size-8`; TI8x4 CI8; `tlut_name=-1` default). Synth never counts genuine in any gate receipt; GX_TITLE_SLICES intentionally UNSET.

## 3. Checker SPEC (paste-ready; python stdlib only; NOT run — no owner image exists)

Grammar mirrored EXACTLY from the a3-discriminators §6 SPEC (canonical reader `load_png_rgb` zlib/struct decode, `argparse`, `--x0 --y0 --scale` mapping, ANCHORS-style table, TOL, `over_black`, VERDICT lines). Paste into `/tmp/a2-titlecheck.py` (machine-local, never committed).

```python
#!/usr/bin/env python3
"""a2_titlecheck.py — ONE owner frame -> one-command verdict (geometry + phase + timing).
Takes the owner footage PNG path + optional --x0 --y0 --scale mapping + optional --frame N.
Prints FRAME-GEOMETRY / PHASE / TIMING / SCALE-UNCERTAINTY / BAND-BOUNDARY rows + VERDICT lines.
Stdlib only (zlib/struct/argparse/sys). NOT run against any owner image (none exists)."""
import argparse, struct, zlib

def load_png_rgb(p):                       # canonical reader grammar (a3 §6 verbatim)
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

# --- era-law typed expectations (p3-title-supply-1 §2 + p3-t4-presheet-1 §1.2-§1.5; 1:1 @ 640x480) ---
W, H = 640, 480
PRESS_START_RECT = (193, 338, 449, 370)   # record 0xA; x0,y0,x1,y1 px
MENU_ROW_RECTS = [(193, 300, 449, 332), (193, 332, 449, 364),
                  (193, 364, 449, 396), (193, 396, 449, 428)]  # records 0xB..0xE
OVERLAY_RECTS = [(64, 61, 320, 317), (320, 61, 576, 317)]
WAVE_ANCHORS = {0: 127, 30: 255, 60: 127, 90: 0, 119: 120, 120: 127}  # f=120≡f=0
TOL = 20

def sample(buf, w, ch, x, y):
    o = y * w * ch + x * ch
    return (buf[o], buf[o+1], buf[o+2])

def norm_pt(nx, ny, x0, y0, scale, w, h):
    return int(round(x0 + nx * scale * w)), int(round(y0 + ny * scale * h))

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("png")
    ap.add_argument("--x0", type=float, default=0.0)
    ap.add_argument("--y0", type=float, default=0.0)
    ap.add_argument("--scale", type=float, default=1.0)
    ap.add_argument("--frame", type=int, default=None)
    args = ap.parse_args()
    w, h, ch, buf = load_png_rgb(args.png)
    print(f"frame {w}x{h} ch{ch}")
    # GEOMETRY (preview grammar)
    geom_ok = (w == W and h == H)
    print(f"GEOMETRY: expect {W}x{H} 4:3 | observed {w}x{h} -> {'PASS' if geom_ok else 'GEO-MISMATCH'}")
    # SCALE-UNCERTAINTY (OQ-5 view_scale 0.85 flag — never silently fixed)
    print(f"SCALE-UNCERTAINTY: 1:1 assumed (R-a/R-b precedent); OQ-5 flag view_scale[1]=0.85f "
          f"(TTitleScene.cpp:361-373) UNSET — do not fix; if frame is a scaled capture, "
          f"re-run with --x0 --y0 --scale")
    # PHASE: PRESS START band present vs menu rows present (band-center proxy)
    px0, py0 = norm_pt(0.3015625, 0.7041667, args.x0, args.y0, args.scale, w, h)
    px1, py1 = norm_pt(0.7015625, 0.7708333, args.x0, args.y0, args.scale, w, h)
    pcx, pcy = norm_pt(0.5019531, 0.7375, args.x0, args.y0, args.scale, w, h)
    if not (0 <= pcx < w and 0 <= pcy < h):
        print(f"PHASE: OUT-OF-FRAME ({pcx},{pcy})")
    else:
        band = sample(buf, w, ch, pcx, pcy)
        menu_pts = []
        for (mx0, my0, mx1, my1) in MENU_ROW_RECTS:
            mx, my = norm_pt((mx0 + mx1) / 2 / W, (my0 + my1) / 2 / H,
                             args.x0, args.y0, args.scale, w, h)
            if 0 <= mx < w and 0 <= my < h: menu_pts.append(sample(buf, w, ch, mx, my))
        band_luma = band[0] + band[1] + band[2]
        menu_luma = sum(sum(p) for p in menu_pts) / max(1, len(menu_pts) * 3) if menu_pts else None
        phase = "PRESS-START-PRESENT" if band_luma > 30 else "PRESS-START-ABSENT"
        print(f"PHASE: band({band[0]},{band[1]},{band[2]}) luma={band_luma} -> {phase}"
              + (f" | menu-rows-center luma={menu_luma:.1f}" if menu_luma is not None else ""))
    # TIMING (wave anchors; static frame cannot verify wire alpha — expectation only)
    if args.frame is not None:
        f = args.frame
        if f in WAVE_ANCHORS:
            exp_a = WAVE_ANCHORS[f]
            print(f"TIMING f={f}: expected color0 alpha {exp_a}/255 ({exp_a/255:.4f}) | "
                  f"wire-alpha NOT verifiable from static PNG -> EXPECTATION-ONLY")
        else:
            print(f"TIMING f={f}: no anchor -> EXPECTATION-ONLY (expectation: alpha=(1+sin)/2)")
    else:
        print("TIMING: no --frame -> anchors f=0:127 f=30:255 f=60:127 f=90:0 f=119:120 f=120:127 (wrap)")
    # BAND-BOUNDARY samples (exact normalized coords from era layout consts)
    cells = [
        ("PRESS START top-left", 0.3015625, 0.7041667),
        ("PRESS START top-right", 0.7015625, 0.7041667),
        ("PRESS START bottom-left", 0.3015625, 0.7708333),
        ("PRESS START bottom-right", 0.7015625, 0.7708333),
        ("PRESS START center", 0.5019531, 0.7375),
        ("Menu row 0xB center", 0.5019531, 0.6583333),
        ("Menu row 0xE center", 0.5019531, 0.8583333),
        ("Overlay left-top", 0.1, 0.1270833),
        ("Overlay right-bottom", 0.9, 0.6604167),
        ("Pulse center", 0.5, 0.4166667),
    ]
    for name, nx, ny in cells:
        cx, cy = norm_pt(nx, ny, args.x0, args.y0, args.scale, w, h)
        if not (0 <= cx < w and 0 <= cy < h):
            print(f"BAND-BOUNDARY {name}: OUT-OF-FRAME ({cx},{cy})"); continue
        rgb = sample(buf, w, ch, cx, cy)
        print(f"BAND-BOUNDARY {name} @({nx:.6f},{ny:.6f}): observed {rgb} -> EXPECTATION-ONLY")
    print("VERDICT: geometry/phase/timing ONLY — era pixels need A1 supply (Title_eng bytes) first; "
          "no ±0 color rows today")

if __name__ == "__main__":
    main()
```

**Row counts (exact):** FRAME-GEOMETRY 1 · SCALE-UNCERTAINTY 1 · PHASE 1 · TIMING 1 (or 1 with no --frame) · BAND-BOUNDARY 10 · VERDICT 1 = **14 rows**; no anchor cells carry ±0 color verdicts today.

## 4. Two-stage gate

**TODAY (pre-A1):** the frame validates GEOMETRY (640×480 4:3) / PHASE (band present) / TIMING (wave-anchor expectation for the owner's declared frame, EXPECTATION-ONLY) only. No ±0 color rows: the era pixels are unknown (Title_eng ABSENT).

**AFTER `Title_eng.prs/.gvm` drops (supply A1 lands):** the same script gains **±0 era-pixel cell rows** — pre-stated, NOT runnable today:
- Per-anchor-frame cell colors: cells (200,345), (300,355), (400,365), (210,360) px — the PRESS START quad interior — compared against the era-typed expectation decoded from the landed `.gvm` (TI8x4 CI8 or the era GVRT fmt, via the landed loader grammar) × the wave law `alpha(f) = round(255*(1+sin_mirror((s32)(182.04445f*3*(f%120))))/2)`, composited over the window interior per the a3 over-black law. Tolerance **±0 exact** (repo's ±0 era-pixel cell gate idiom) — with the honest caveat that a scaled/re-encoded PC capture degrades this to a class-window (bb-anchor-1 precedent); the script prints EXACT-MATCH/EXACT-MISMATCH/CLASS-WINDOW, never a fabricated exact verdict.
- v-band boundary rows: sample at the uv boundary rows of each layout row (PRESS START v 0..31/256; menu rows uv bands 32..63/64..95/96..127/128..159 → v 0.125..0.246/0.25..0.371/0.375..0.496/0.5..0.621) — EXACT-MATCH/MISMATCH vs the decoded texture row colors, ±0.
- The a3-discriminators §2 ±20 tolerance band does NOT apply here — it governs the a3 signboard/menu anchors, not the title band; do not conflate.

**The gate is the same script** — today it prints EXPECTATION-ONLY rows; post-A1 it gains the ±0 color rows with values computed from the landed bytes (not typed today).

## 5. Intake command (one command, one drop)

- **Drop path-class:** machine-local, never in the repo, never under `host/bringup/local_assets/`, never committed — e.g. `~/owner-frames/<frame>.png` (path-class only; the frame is an owner image).
- **One command:** `python3 /tmp/a2-titlecheck.py <frame-path> [--frame N] [--scale S]` — paste-ready from §3. No re-encode of the owner frame, no montage, no derivative, no commit of the frame.
- Expected receipt (one line, MATCH/GEO-MISMATCH style): `GEOMETRY: PASS` + `PHASE: PRESS-START-PRESENT` + `TIMING: EXPECTATION-ONLY` + `BAND-BOUNDARY … -> EXPECTATION-ONLY` + the VERDICT line. The moment the frame lands, one command gives the verdict.

## 6. Disclosure — what this CANNOT settle

- **Palette truth pre-supply:** era pixels are UNKNOWN until `Title_eng.prs/.gvm` lands (supply A1 ABSENT; 0/12) — this kit settles geometry/phase/timing only; NO ±0 color verdict is possible today.
- **Sub-1/255 deltas never to the eye** (witness §3; a3 §2 tolerance caveat) — sub-1 alpha deltas are invisible; the 1:1 scale assumption is unverifiable from a static frame.
- **OQ-5 view_scale 0.85f flag** (TTitleScene.cpp:361-373) — never silently fixed; the checker prints SCALE-UNCERTAINTY, never a fix.
- **Phase ambiguity:** a static frame cannot distinguish state 0 (PRESS START) from state 1/2 (menu rows) unambiguously — the checker prints the band-present proxy + menu-row proxy as EXPECTATION-ONLY; the owner's eyeball + A1 supply settle it.
- **No 32/34 rc-retype verdict here** — that is the a3-discriminators checker's job (§2); do not conflate.
- **No genuine render, no synthetic-substitute claim** — synth title bytes are reference-only; the kit never substitutes synth pixels for the owner frame.
- **A1 supply still gates the ±0 rows** — this kit is READY-FOR-FOOTAGE, not ready-for-pixels.

## 7. Counts + verdict

- Doc sections: 7 (§1–§7) + header/purpose; checker rows: 14 (1 GEOMETRY + 1 SCALE + 1 PHASE + 1 TIMING + 10 BAND-BOUNDARY + 1 VERDICT); anchors typed: 1 PRESS START + 4 menu rows + 2 overlay quads + pulse + rings; wave anchors: 6 (f=0/30/60/90/119/120); timing constants: 3 (wave/pulse/rings) + menu state machine; pre-stated ±0 rows: 2 classes (interior cells + v-band boundary rows), values deferred to seat time.
- **Verdict: A2-KIT-READY** — the kit (frame contract, checker SPEC, intake command, two-stage gate) is fully authored and honest; the owner frame itself is PENDING (A2 OWNER-ACTION), and the ±0 color rows are PENDING A1 supply. Not a fabricated GO.

*Claims==stat: docs/p3-a2-titlecheck-1.md (1 file)*
