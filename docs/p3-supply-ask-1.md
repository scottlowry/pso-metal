# P3-SUPPLY-ASK-1 — consolidated owner staging sheet: every outstanding supply ask in one pass (2026-11-30)

Card t_supplyask (zero-build). Purpose: Scott extracts era files with his own Dolphin tooling and has
one session tonight — this doc consolidates ALL outstanding owner-supply asks into a single actionable
sheet. Repo HEAD `e9c9133` at intake, **`b59a841` verified same-turn at commit step — v5 wave landed
mid-run** (`2ffdbbd` T4-presheet, `c694b46`/`b59a841` landplan, `581c3ea`/`240d895` repin: submodule
gitlink `6b38b53837` → **`8369a016f`** @240d895, detached, untouched by this lane). ALL era cites
here and in the source docs below are **@`6b38b53837` (old pin, pre-detach)** — pin-marked per law.
Sources read THIS turn: p3-supply-gap-1 (12-file ask + goldens + grammar), p3-rc-retype-1 +
p3-rc-seat-datum-1 (stand-ins, swap-in contract), p3-title-supply-1 (Title_eng.prs ask + receipt
grammar + .gvm alternative), p3-title-census-1 §3/§4 (T2/T4 supply deps), p2-frames-1 (sidecar
grammar); mid-run arrivals factored in: p3-landplan-1 §2 (T2↔supply merged truth table — confirms
the GVMH walk grammar + 0x100000 cap used by §3's script: hdr LE@4, flags BE@8, count BE@0xA, dir
0xC stride 0x26), p3-t4-presheet-1 (footage ask, H-2/H-5), p3-a3-impact-1 (discriminator asks).
local_assets inventory re-listed THIS turn: 12 entries, **0 of the 13 asks present**.
Machine-counted dedup (this turn): supply-gap §2 list (12) ∪ title-supply §3 ask (1) = **13 unique,
0 overlap**. Disc paths never printed; path-class names only; asset bytes never committed.

## 1. THE TABLE — every file still wanted (13 rows, deduped)

| # | file (stage lowercase) | size class | lane unblocked / era-look when staged | current stand-in (status) |
|---|---|---|---|---|
| 1 | `f256_hyouji.prs` | unknown; decompressed GVM ≤ 0x200000 (disc-route alloc law, supply-gap row 1) | **R-c swap-in**: chrome frame slot-1 `f256_hyouji_b` texels (LIST-C) + first-menu interior slot-11 `b256_mainmenu` texels (LIST-D) + whole 13-slot HUD chrome set | `sinbd.gvr` × `hyouji_a.gvp` real-era-wrong-bank pair (rc-retype §6 blueprint SEAT-READY: YES) |
| 2 | `f256_hyouji_b.gvp` | 0x210 expected (GVPL 256-entry, hyouji_a precedent; NOT a golden) | R-c: chrome frame TLUT bank `0x41` | synthetic CI8 bank (`build_ci8_fixture`) |
| 3 | `b256_mainmenu.gvp` | 0x210 expected (same law) | R-c LIST-D: first-menu interior TLUT bank `0x44` | flat `C_FILL=0xFF282828` gray |
| 4 | `f256_hyouji_c.gvp` | 0x210 expected | R-d window tree: bank `0x42` | bank absent → tree incomplete |
| 5 | `f256_actionpallet_a.gvp` | 0x210 expected | R-d tree: bank `0x45` | same |
| 6 | `f256_actionpallet_b.gvp` | 0x210 expected | R-d tree: bank `0x46` | same |
| 7 | `f256_actionpallet_c.gvp` | 0x210 expected | R-d tree: bank `0x47` | same |
| 8 | `r256_symparts.gvp` | 0x210 expected | R-d tree: bank `1` (symbol parts) | same |
| 9 | `f256_duelcount.gvp` | 0x210 expected | R-d tree: bank `0x4A` | same |
| 10 | `f256_carsol.gvp` | 0x210 expected | R-d tree: bank `0x43` (window_ui theme) | same |
| 11 | `TextEnglish.pr2` | **45408 B** (data.json row, sha1 `90159606e25c4a486f84d189f854ea163b40756e`) | G4 row-6 DECISION input only (real SoftKeyboardLayout blob) — NO pixel progress | O3 fabricated blob (`f7_language.cpp:536-548`, D-F7-3) |
| 12 | `TextEnglish.pr3` | **109 B** (data.json row, sha1 `f26ede40afdd5fa2ee4a78be6c52db4797d78723`) | pair with row 11 (encrypted text pair) | same |
| 13 | `Title_eng.prs` | unknown; decompressed ≤ **0x100000** (era 1 MiB alloc law, title-supply §1 — larger contradicts era, flag it) | **T2/T4 title dress**: ALL title pixels (PSOT banner, rings, pulse, PRESS-START sprite rec 0xA, menu recs 0xB-0xE; 21-texture texlist) | `title_synth.gvm` designed (title-supply §4) but T4 FULL title leg REQUIRES real file (census stop-1) |

NOT wanted tonight (explicit non-asks, deduped from census §3 / title-supply §3 tail):
`f512_midashi_eng.prs`, `f256_ad_pic_2.prs`, `f256_backtext.prs`, `f128_ray.prs`,
`f512_multiplay.prs`, `title.adx`, `sinbd.gvr`-class memcard payloads (not a loose disc file),
any `*.slices.json` sidecar (we derive those — §2 below). Rows 4-10 gate only the FULL R-d tree;
minimum viable for R-c alone = rows 1-3 (supply-gap §2).

## 1b. NON-DISC OWNER ASKS (zero extraction cost — footage/screenshot, same sitting)

| Ask | Class | What it unblocks | Source (pin-marked) |
|---|---|---|---|
| PSO EP1 US **title footage** (or one frame of post-PRESS-START look) | owner image | T4/T5 owner-image gate — `Title_eng.prs` bytes alone have NO ±0 pixel anchor until footage lands; post-PRESS-START SEQ-2 look | p3-t4-presheet-1 H-5/§284 (same-turn arrival) |
| ONE frame of logo/title-phase **signboard wall** + any EP main-menu frame with title string | owner image | RGB5A3 polarity discriminator (a3): signboard px (274,114) magenta-vs-near-black, menu stem (71,335) cream-vs-gray — decides 32/34 rc-retype slots without a build | p3-a3-impact-1 §"cheapest discriminators" |

Not staging files — capture from your own play footage; nothing in `local_assets/`, nothing committed.

## 2. EXTRACTION NOTES per file family (established logo-family grammar; supply-gap §0 resolution law)

All names below hit the LOOSE disc branch — no gsl TOC home at `6b38b53837` for any of them.

- **Rows 1, 13 (`*.prs` texture archives)** — stage RAW `%s.prs` stream bytes verbatim (no container
  header/magic — literal/near/far token stream, `hi|size==0` END; PRS law landed, `prs_golden_test.cpp`).
  **Alternative accepted: the DECOMPRESSED GVM form** (`f256_hyouji.gvm` / `Title_eng.gvm`) —
  byte-exact PRS output only, `GVMH` magic at offset 0, no hand-patching (logo_e precedent: staged as
  `logo_e.gvm`; rc-slice §4 either-accepts). `Title_eng.gvm` additionally ≤ 0x100000.
- **Rows 2-10 (`*.gvp` TLUT banks)** — loose GVPL raw disc bytes, tiny files (0x210 = 16 B header +
  256 × BE-u16 RGB5A3 entries; 48 B = 16-entry font-class). No decompression, no conversion.
  Stage **lowercase** era names (`sinbd`/`.GVP` case drift today caused row-14 drift note — keep era
  case exactly).
- **Rows 11-12 (`TextEnglish.pr2/.pr3`)** — stage RAW encrypted disc bytes verbatim; do NOT decrypt
  (era XOR/PRS decode chain deliberately not the host seat, f7_language.cpp:470 D-F7-3).
- **Sidecars**: `title_eng.slices.json` / `f256_hyouji.slices.json` (per-slice fnv sidecars,
  `GX_FRAMES_SLICES` grammar, p2-frames §1/F6.1) are DERIVED BY US from the landed `.gvm` after
  staging. Owner stages NOTHING for these.
- **Receipts**: size + fnv1a64 (+ GVMH dims for `.gvm` form) pasted into the card note; bytes never
  committed. Run §3's script on each staged file — it prints the exact paste-ready line.

## 3. DROP-IN VERIFICATION SCRIPT (stdlib python; lives in THIS doc, not in repo code)

Extract to e.g. `/tmp/verify_supply.py`, then from `host/bringup/local_assets/`:
`python3 /tmp/verify_supply.py f256_hyouji.prs f256_hyouji_b.gvp b256_mainmenu.gvp ...`
or `python3 /tmp/verify_supply.py *` for everything staged. Known goldens (supply-gap rows 4/10-16,
data.json rows 11-12) diff MATCH/MISMATCH; new arrivals print paste-ready receipt lines.
**Validated THIS turn**: all 10 landed golden files re-hash ALL MATCH through this exact script
(repo fnv convention `gen_gvr_fixture.py:44` — prime `0x100000001B3`, NOT std FNV-1a; GVMH walk
reproduces logo_e 24/24 GVRT and TextureEnglish 5× fmt 0xa08, both == doc goldens).

```python
#!/usr/bin/env python3
# verify_supply.py — P3 supply staging receipts (stdlib only).
# Usage: python3 verify_supply.py <staged-file>...   (run against local_assets contents)
# Prints size + fnv1a64 + header dims per file, diffs vs landed goldens where one
# exists, and emits paste-ready receipt lines. Disc paths never printed here.
import hashlib, struct, sys

# prime 0x100000001B3 = repo fnv convention (gen_gvr_fixture.py:44), NOT std FNV-1a
FNV_P, FNV_OFF, MASK = 0x100000001B3, 0xCBF29CE484222325, (1 << 64) - 1
def fnv1a64(b):
    h = FNV_OFF
    for c in b:
        h = ((h ^ c) * FNV_P) & MASK
    return h

# goldens: size (or None=unknown) + fnv1a64 (or None) + optional sha1 (data.json rows)
GOLD = {
    "f256_hyouji_a.gvp":        (0x210,   0x7818A36ACF96C1EB, None),
    "hyouji_a.gvp":             (0x210,   0x7818A36ACF96C1EB, None),  # staged short name
    "sinbd.gvr":                (0x10010, 0x580CC3F5451A3EDC, None),
    "textureenglish.gvm":       (108832,  0x6A29CC5D67ED5493, None),
    "s18all04.fon":             (650880,  0x9FC7883109C94D02, None),
    "logo_e.gvm":               (492848,  0x1C29B433471C69A8, None),
    "b256_menutext01_e.gvp":    (48,      0xBD4DD1C8E5D4569E, None),
    "f256_alphabet.gvp":        (48,      0xFD64FE8173D72E60, None),
    "f256_symbolsetumei_eng.gvp":(48,     0x5849AF58ED09690C, None),
    "f128_keyeng.gvp":          (48,      0xBC9F63CC364D1D96, None),
    "f064_wordmojitex_eng.gvp": (48,      0x7A502F0A7A9AA3A4, None),
    "textenglish.pr2":          (45408,   None, "90159606e25c4a486f84d189f854ea163b40756e"),
    "textenglish.pr3":          (109,     None, "f26ede40afdd5fa2ee4a78be6c52db4797d78723"),
}

def headers(b, name):
    """Per rc-seat-datum §4 / p2-frames §1 byte law: magic ASCII @0; chunk size
    LE-u32 @+4 (raw reading); GVRT fmt BE-u32 @+8 (low byte = fmt), w/h BE-u16
    @+C/+E; GVPL fmt BE-u16 @+8==2, entry_count BE-u32 @+C, payload @0x10;
    GVMH flags BE-u16 @+8, count BE-s16 @+A, dir len at +4 (report LE+BE)."""
    out = []
    if b[:4] == b"GVMH":
        le, be = struct.unpack_from("<I", b, 4)[0], struct.unpack_from(">I", b, 4)[0]
        fl, ct = struct.unpack_from(">H", b, 8)[0], struct.unpack_from(">h", b, 0xA)[0]
        out.append("GVMH hdr.size=0x%x(flags=0x%04X count=%d) raw+4 LE=0x%x BE=0x%x"
                   % (le if le < 0x100000 else be, fl, ct, le, be))
        # walk directory+GVRT chunks: off = 8 + dirlen; per chunk off += 8 + size
        off = 8 + (le if le < 0x100000 else be)
        n = 0
        while off + 8 <= len(b) and n < 64:
            mg = b[off:off + 4]
            sz_le, sz_be = struct.unpack_from("<I", b, off + 4)[0], struct.unpack_from(">I", b, off + 4)[0]
            sz = sz_le if sz_le <= len(b) - off - 8 else sz_be
            if mg == b"GVRT":
                fmt, w, h = struct.unpack_from(">I", b, off + 8)[0] & 0xFFFF, \
                    struct.unpack_from(">H", b, off + 0xC)[0], struct.unpack_from(">H", b, off + 0xE)[0]
                out.append("  GVRT[%d] fmt=0x%x %dx%d" % (n, fmt, w, h))
                n += 1
            elif mg != b"GVMH":
                break
            off += 8 + sz
        out.append("  GVRT chunks walked: %d" % n)
    elif b[:4] == b"GVRT":
        fmt, w, h = struct.unpack_from(">I", b, 8)[0] & 0xFFFF, \
            struct.unpack_from(">H", b, 0xC)[0], struct.unpack_from(">H", b, 0xE)[0]
        out.append("GVRT fmt=0x%x %dx%d" % (fmt, w, h))
    elif b[:4] == b"GVPL":
        fmt, cnt = struct.unpack_from(">H", b, 8)[0], struct.unpack_from(">I", b, 0xC)[0]
        out.append("GVPL fmt=%d entries=%d" % (fmt, cnt))
    else:
        out.append("no container magic — raw PRS/.fon stream: receipt = size+fnv only")
    return out

def main(paths):
    for p in paths:
        b = open(p, "rb").read()
        key = p.rsplit("/", 1)[-1].lower()
        h = fnv1a64(b)
        print("== %s  size=0x%x (%d)  fnv1a64=0x%016X" % (key, len(b), len(b), h))
        for line in headers(b, key):
            print("   " + line)
        g = GOLD.get(key)
        if g:
            sz_ok = (g[0] is None or g[0] == len(b))
            fn_ok = (g[1] is None or g[1] == h)
            sh_ok = (g[2] is None or hashlib.sha1(b).hexdigest() == g[2])
            print("   GOLDEN: size %s  fnv %s  sha1 %s  -> %s" % (
                "MATCH" if sz_ok else "MISMATCH", "MATCH" if fn_ok else "MISMATCH",
                "n/a" if g[2] is None else ("MATCH" if sh_ok else "MISMATCH"),
                "ALL MATCH" if (sz_ok and fn_ok and sh_ok) else "REJECT"))
        else:
            print("   no golden on file (new arrival) — paste these receipt lines:")
            print("   %s  %d  fnv1a64 0x%016X" % (key, len(b), h))
            for line in headers(b, key):
                if line.startswith("GVMH"):
                    print("   GVMH hdr.size=0x<hex> flags=0x<hex> count=<n>   (%s)" % line)

if __name__ == "__main__":
    main(sys.argv[1:])
```

## 4. PRE-FORMATTED RECEIPT LINES (blank fields to fill — supply-gap §2 / title-supply §3.3 grammar)

```
f256_hyouji.prs        <size>  fnv1a64 0x________________
f256_hyouji_b.gvp      <size>  fnv1a64 0x________________
b256_mainmenu.gvp      <size>  fnv1a64 0x________________
f256_hyouji_c.gvp      <size>  fnv1a64 0x________________
f256_actionpallet_a.gvp <size>  fnv1a64 0x________________
f256_actionpallet_b.gvp <size>  fnv1a64 0x________________
f256_actionpallet_c.gvp <size>  fnv1a64 0x________________
r256_symparts.gvp      <size>  fnv1a64 0x________________
f256_duelcount.gvp     <size>  fnv1a64 0x________________
f256_carsol.gvp        <size>  fnv1a64 0x________________
TextEnglish.pr2        45408   fnv1a64 0x________________  sha1 90159606e25c4a486f84d189f854ea163b40756e
TextEnglish.pr3        109     fnv1a64 0x________________  sha1 f26ede40afdd5fa2ee4a78be6c52db4797d78723
Title_eng.prs          <size>  fnv1a64 0x________________
# .gvm-alternative form adds one line per title-supply §3.3 (logo_e golden fields):
# Title_eng.gvm        <size>  fnv1a64 0x________________
# GVMH hdr.size=0x<hex> flags=0x<hex> count=<n>
# f256_hyouji.gvm      <size>  fnv1a64 0x________________
# GVMH hdr.size=0x<hex> flags=0x<hex> count=<n>
```

If a `.gvm` arrival shows GVRT fmt outside landed decode set {0x09 CI8, 0xa08 CI4, 0x0E CMPR} →
census stop-2 (STOP, census, ask) — flag in the note, don't absorb. Title count≠21 → era count
override is law (nbTexture = header count), note the real number.

## 5. PRIORITY FOR TONIGHT'S SITTING (which 3 move the most visible progress)

1. **`f256_hyouji.prs`** — the single biggest era-look lever live tonight: R-c swap-in blueprint is
   SEAT-READY (rc-retype §6) with gate wants already retyped to landed law; real slot-1 page +
   slot-11 interior pixels convert to visible menu chrome on the next seat run. No other lane has a
   ready consumer.
2. **`f256_hyouji_b.gvp`** — pairs with #1 (LIST-C needs page × bank 0x41; page alone can't bind).
3. **`b256_mainmenu.gvp`** — completes the R-c MINIMUM VIABLE trio (supply-gap §2): first-menu
   interior bank 0x44, kills the flat-gray stand-in.
4. **`Title_eng.prs`** — highest raw visual delta (entire title screen) but T2-T4 seats are unlanded
   build rungs (census §4), so staged bytes don't become pixels tonight — stage it if time allows,
   it unblocks tomorrow's title lane and the §2 fmt discovery event.
5. Rows 4-10 (7 R-d tree banks) — full window tree only, incremental chrome depth.
6. Rows 11-12 (TextEnglish pair) — decision input for G4 row-6 only; zero pixel progress. Last.
Zero-cost side items: §1b's two footage grabs (no disc work, unlock a3 discriminator + T4/T5 gate).

30-second pass check after staging: `cd host/bringup/local_assets && python3 /tmp/verify_supply.py *`
— every row-1-3 arrival must print a NEW-arrival receipt line (no golden exists yet — that's the
point: those fnvs BECOME the new goldens for rc-prep §3's 0/12 census flip).

Discipline: zero builds/launches; local_assets read-only inventory + stdlib re-hash of untouched
bytes (path-class names + hashes only); submodule object-level @`6b38b53837`, checkout + gitlink
untouched; disc paths never printed; asset bytes never committed; no kanban; own-path add exactly
this one file; no -A, no amend, no push.
*Claims==stat: docs/p3-supply-ask-1.md*

## §SUPPLY-CURRENT (2026-12-01) — consolidated refresh, plain language

Fresh one-pass owner sheet. Sections §1–§5 above stand verbatim; this is what to act on tonight.
All cites machine-re-verified same-turn at repo HEAD `ef9e6d8` (each doc's last-touch commit, all
ancestors of HEAD — tips moved since §1 was written, no stale shas copied). Staging folder still
holds 29 entries = landed/synth fixtures only: **0 of 12 era staging names, 0 of 8 mode-select
names, no `Title_eng` arrival** (re-listed same-turn).

### A. Only real pixels come from you (era-pixel-gated — stand-ins walk, but never look era)

| # | Want (stage lowercase into the staging folder) | What your file turns on | Authority (doc § + commit at HEAD) |
|---|---|---|---|
| 1 | Chrome trio: `f256_hyouji.prs` + `f256_hyouji_b.gvp` + `b256_mainmenu.gvp` | Menu chrome becomes real era artwork (frame + interior colors; today = stand-in gray/synthetic) | p3-supply-gap-1 §2 `e3dbc2f`; p3-morning-pack-1 §7.4① `34a0c8c` |
| 2 | `Title_eng.prs` (or `Title_eng.gvm`, ≤1 MiB) | The whole title screen's art (banner, rings, PRESS-START sprite) | p3-title-supply-1 §3 `54b974f`; morning-pack §7.4② `34a0c8c` |
| 3 | Footage: one title/post-PRESS-START frame, or mode-select screen at rest | Pixel anchors we can check against — **zero such anchors exist today**; no disc work, just a grab | this doc §1b `54b974f`; p3-t9-census-1 §5 `54b974f` |
| 4 | Mode/episode-select set, +8 files: NEW `f256_player_tex_eng.prs` `f256_selectgamen_a_eng.prs` `f256_ad_eng.prs` `AdDrawLineTask.prs` + promoted `f512_midashi_eng.prs` `f256_ad_pic_2.prs` `f256_backtext.prs` `f128_ray.prs` | That screen with genuine pixels. `AdDrawLineTask.prs` is a different class (relocated data blob): receipt = size+hash only, never run through the archive walker | p3-t9-census-1 §2 `54b974f`; morning-pack §7.4④ `34a0c8c` |

### B. Your pending decisions

| # | Decision | Current state | Authority |
|---|---|---|---|
| 5 | AA smoothing option — era deflicker/softening toggle: keep offering it for comparison renders, or retire? | Accepted look = sharp (nearest); smoothing rejected "blurry", default-off, code kept | p3-seq9-drawgap-1 §6–§7 `54b974f` |
| 6 | Full 12-asset staging pass — optional. Nothing blocks without it; only real-pixel legs need it | Minimum-viable trio = row 1; rows 4–10 only deepen menus | p3-supply-gap-1 §2 `e3dbc2f`; morning-pack §7.4 `34a0c8c` |
| 7 | Waiver law (standing): the waiver-table hash is pinned at `93f0e5fa…`; **any move beyond it needs your explicit OK** | Regen must reproduce `93f0e5fa` byte-exactly or stop; your sign-off = the commit itself | p3-repin-426-3 §4 `54b974f`; p3-meter-ledger-1 §3 C6 `54b974f` |

### C. No owner supply needed — walks now

| # | What | Authority |
|---|---|---|
| 8 | Title structural walk, full pass (synthetic title bytes) | morning-pack §7.4 `34a0c8c` |
| 9 | Mode-select structural walk (synthetic pair) | morning-pack §7.4 `34a0c8c`; p3-synth-epi-1 `54b974f` |
| 10 | Menu chrome pass on stand-ins | morning-pack §7.4 `34a0c8c` |
| 11 | All law-free work (color-law fix, text pass, brand knob, input states) | morning-pack §7.4 + §8 queue `34a0c8c` |

### D. 30-second arrival check after any staging

| # | Test | Authority |
|---|---|---|
| 12 | `cd host/bringup/local_assets && python3 /tmp/verify_supply.py *` (script in §3 above) — every era arrival must print a NEW-arrival receipt line (no golden yet); that printout flips the 0/12 census, still 0/12 tonight | this doc §3/§5 `54b974f`; p3-rc-prep-1 §3 `54b974f`; morning-pack §7.4 item 5 `34a0c8c` |

Discipline: zero builds; local_assets path-class inventory only (bytes untouched, never committed);
submodule detached @`8369a016f` untouched (`git submodule status` same-turn); 13 dirty v6 baseline
files untouched; disc paths never printed; own-path append-only exactly this file; no -A, no amend,
no push; no kanban; Scott Lowry identity. HEAD drift note: brief said `2bc5e06`; `06caa1e` at
write step, `ef9e6d8` re-verified at commit step (both docs-only lanes landed between) — every
cited last-touch sha unchanged and still an ancestor.
Claims==stat: docs/p3-supply-ask-1.md