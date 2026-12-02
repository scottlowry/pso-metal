# P3-INSTRUMENT-AUDIT-2 — instrument audit re-run through fixed tooling (zero-build, 2026-12-01)

HEAD `2772a0ecfa9022873ec1664a147848e97223a89d` verified same-turn at write step
(intake afa5fff1 → 2772a0e, sibling docs-only wave; `git status --porcelain` shows
sibling-lane working-tree dirt — ALL read-only, never touched, never read as source).
Submodule `external/pso-decomp` READ-ONLY detached @**8369a016f** (`git ls-tree`
same-turn: 160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975, checkout untouched).
ZERO-BUILD: no make/ninja/run.sh/preview/binary; python stdlib + repo read-only tools only.
Repo reads on tracked content (`git show HEAD:path`); scratch read-only (never committed,
never modified). Owner-image paths never printed; disc paths never printed.

Trigger: fleet law — shared scratch PNG reader once shipped a broken Paeth predictor
(`2*prev[x]-c` instead of `a+b-c`) and repo fnv1a64 uses prime `0x100000001B3` —
any historical pixel census or fnv golden run through a bad instrument must be
convicted or EXONERATED-BY-DIVERGENCE before it anchors a seat. Precedent:
`docs/p3-instrument-audit-1.md` (04264d6, broken-Paeth impact audit) and
`docs/p3-instrument-audit-3.md` (8226626, probe/closure/token-visibility audit).
This doc re-runs the FIXED-tooling side: every committed pixel/hash instrument,
plus the doc-embedded supply-receipt script, against LANDED goldens.

## 1. Instrument inventory

| # | instrument | kind | location |
|---|---|---|---|
| 1 | `fnv1a64` (python) | repo fixture generator, committed | `host/bringup/fake_disc/gen_gvr_fixture.py:44-48` |
| 2 | `fnv1a64` (C++) | landed C-branch port, committed | `host/bringup/font_test.cpp:214-215` (F0/F2/F5/F6) + `:1260-1262` (`f7_fnv`) |
| 3 | `fnv1a64` (C) | landed C-branch port, committed | `host/bringup/ladder4_supply.c:37-41` (`p2an_fnv1a64`) |
| 4 | `fnv1a64` (C++) | landed C-branch port, committed | `host/gx/dl/gx_menu_driver.cpp:70-73` (`rb_fnv`) |
| 5 | `verify_supply.py` | doc-embedded receipt script (NOT committed; extracted verbatim from `docs/p3-supply-ask-1.md` §3, 96 lines) | run from `host/bringup/local_assets/` |
| 6 | `ppm2png.py` | repo pixel-writer, committed | `host/gx/preview/tools/ppm2png.py` |
| 7 | PNG reader (unfilter/Paeth) | NONE at HEAD, NONE in scratch | see §3 |
| 8 | `scratch/sweep.py` + `scratch/audit5.py` | untracked fleet scratch, read-only | `scratch/sweep.py` (sha-cite sweep, NOT pixel/hash), `scratch/audit5.py` (sha-cite/path:line harness, NOT pixel/hash) |

Scanned-and-excluded (hash but NOT pixel/fnv goldens): `gen_font_statics.py`,
`gen_hg2_static_tree.py`, `gen_ladder6_slices.py`, `gen_ladder7_runframe.py`,
`gen_ladder8_walk.py`, `gen_ladder9_trial.py`, `gen_input_pump.py`, `gen_waivers.py`,
`vi_slice_gen.py`, `compat/repin/tools/gen_shadows.py`, `gen_dialect_shadows.py`
(all use stdlib `hashlib.sha256` for provenance/manifest pins, not fnv1a64 goldens);
`tools/be_scan.py` (endianness classifier), `tools/parse_gate.py` (parse-regression gate,
runs make — out of zero-build scope), `tools/assert_policy.py` (layout assert classifier,
runs clang probes — out of scope), `tools/layout_probe/*.cpp` (layout probes),
`tools/link_hygiene.sh`. Scratch files carry zero Paeth/png/fnv references
(grep: zero hits, §3).

## 2. Test runs (same-turn, command + output)

### 2a. Python fnv1a64 vs COMMITTED fixture goldens (gen_gvr_fixture.py:44-48)

Committed bytes via `git show HEAD:path` (working tree never read as source), stdlib re-impl
of the exact function (`h = (h ^ c) * 0x100000001B3`, basis `0xCBF29CE484222325`, 64-bit mask):

```
$ python3 - <<'EOF'  # hash host/bringup/fake_disc/sinbd_tex.gvr + gsl_tab2.dat via git show
sinbd_tex.gvr:  size=1052 fnv=0x93b9be4e18606d07 (doc 0x93b9be4e18606d07) MATCH
  texels (offset 0x1C, 1024 B): fnv=0xa92d59be5839fce5 (doc 0xa92d59be5839fce5) MATCH
gsl_tab2.dat:  size=192 fnv=0x8041c06854655464 (no doc pin; 4×0x30 entries ✓)
```

Golden source: `docs/p2-tex-supply.md:12` (image fnv), `docs/p2-gx-tex-consumer.md:37` (texels fnv).

### 2b. fnv1a64 (python convention) vs LANDED supply goldens from gitignored local_assets
(path-class `host/bringup/local_assets/`, present — recomputed ONLY from these)

```
sinbd.gvr              size=65552 fnv=0x580CC3F5451A3EDC  golden 0x580CC3F5451A3EDC  MATCH
hyouji_a.gvp           size=528   fnv=0x7818A36ACF96C1EB  golden 0x7818A36ACF96C1EB  MATCH
b256_menutext01_e.GVP  size=48    fnv=0xBD4DD1C8E5D4569E  golden 0xBD4DD1C8E5D4569E  MATCH
S18all04.fon           size=650880 fnv=0x9FC7883109C94D02 golden 0x9FC7883109C94D02  MATCH
TextureEnglish.gvm     size=108832 fnv=0x6A29CC5D67ED5493 golden 0x6A29CC5D67ED5493  MATCH
logo_e.gvm             size=492848 fnv=0x1C29B433471C69A8 golden 0x1C29B433471C69A8  MATCH
f256_alphabet.gvp      size=48    fnv=0xFD64FE8173D72E60  golden 0xFD64FE8173D72E60  MATCH
f256_symbolsetumei_eng.GVP size=48 fnv=0x5849AF58ED09690C golden 0x5849AF58ED09690C  MATCH
f128_keyeng.GVP        size=48    fnv=0xBC9F63CC364D1D96  golden 0xBC9F63CC364D1D96  MATCH
f064_wordmojitex_eng.GVP size=48  fnv=0x7A502F0A7A9AA3A4  golden 0x7A502F0A7A9AA3A4  MATCH
```

Golden sources: `docs/p2-seq9-datum-1.md` :172-173 (sinbd/hyouji_a), `docs/p2-font-f7-1.md` :37-39 (menutext01_e), `docs/p3-supply-ask-1.md` §3 GOLD table (10 goldens), `docs/p2-frames-1.md` :17 (logo_e).

### 2c. `verify_supply.py` (doc-embedded, extracted verbatim to /tmp, run from local_assets/)

10/10 landed goldens **ALL MATCH**; GVMH walks reproduce: logo_e 24/24 GVRT (fmt 0xe),
TextureEnglish 5× fmt 0xa08, hyouji_a GVPL 256 entries, sinbd GVRT 0xa09 256×256,
menutext01_e GVPL 16 entries — all == doc receipts. title_synth pair prints doc-receipt
lines byte-exact (`65606 B 0xFC1F1EB79CB71A66` / `607 B 0xEB23B61F7CBA5376` — note: title_synth
is an "era synth" file, NOT in the doc-embedded GOLD table, prints as new-arrival — expected).
Note: the script crashes on directory arguments (`IsADirectoryError`, rc≠0) — file-only
usage per the doc; disclosed, not a golden defect.

### 2d. C++/C ports (landed C-branch) — line-by-line identical, port-verified

`font_test.cpp:214-215`, `:1260-1262` (`f7_fnv`), `ladder4_supply.c:41` (`p2an_fnv1a64`),
`gx_menu_driver.cpp:73` (`rb_fnv`) — all: basis `0xCBF29CE484222325`, prime `0x100000001B3`
(`0x100000001b3ull` / `0x100000001B3ull`), `h ^= b[i]; h *= prime;` (font_test.cpp:215 /
ladder4_supply.c:41) or `h = ((h ^ c) * prime)` (gen_gvr_fixture.py:47) — mathematically
identical, same 64-bit mask. NOT compiled (zero-build law); the python re-implementation
of the identical loop passes 2a/2b/2c, and each port was read at HEAD same-turn. Honest
caveat: C++ correctness is line-by-line-verified, not execution-verified (no binary run).

### 2e. `ppm2png.py` (P6/P3 → PNG writer) — P6 round-trip

Synthetic 4×3 P6 (with comment line) → `ppm2png.py` → independent zlib+struct stdlib decode
(no PIL): IHDR CRC32 verified, filter-0 scanlines, **pixel-for-pixel PASS**; P3 ASCII path
rc=0 (`2x2`); missing input rc=2 (unreadable); usage rc=2. Docstring's exit-code law
(0 ok / 2 unreadable / 3 write failure) matches observed behavior.

### 2f. Paeth line — every unfilter/Paeth implementation at HEAD and scratch

```
$ git grep -n -iE 'paeth|unfilter|prev\[' HEAD
(zero hits)
$ grep -rn -iE 'paeth|unfilter|load_png|png' scratch/
(zero hits)
```

Zero Paeth/unfilter/load_png implementations exist in-repo or in scratch at HEAD.
The broken reader (`footage_scan.py`, `seq8_probe.py`, `seq8_ref.py`, `seq8_final.py`,
`seq8_refascii.py`, `side_by_side2.py`) lived in untracked scratch and is ABSENT from
this checkout; the fixed-lineage grammar is documented (`docs/p3-instrument-audit-1.md` §1
"Fixed-lineage: seq8fix/probe.py:38 (`pp = a+b-c`)", `docs/p3-footage-reverify-1.md` §0
"decode = FIXED shared reader (Paeth pp=a+b-c)"). The correct formula row-by-row:

| implementation | formula | correct? |
|---|---|---|
| HEAD repo | none | n/a |
| scratch (this checkout) | none | n/a |
| historical broken (untracked, absent) | `2*prev[x]-c` | BROKEN (convicted, audit-1 §2-3) |
| fixed grammar (documented, untracked) | `pp = a+b-c` | CORRECT per audit-1 §3/footage-reverify |

No Paeth-bearing PNG is committed in-repo (`git ls-tree -r HEAD` for `*.png`/`testdata` =
zero hits) — the "committed test PNG" leg is UNVERIFIABLE in-repo by construction.

## 3. Verdict table

| instrument | location | test run | PASS / BROKEN / UNVERIFIABLE | downstream docs (grep cites) |
|---|---|---|---|---|
| fnv1a64 (python) | `gen_gvr_fixture.py:44-48` | 2a + 2b (committed fixture + 10 local_assets goldens, all MATCH) | **PASS** | p2-tex-supply.md :12/:27, p2-gx-tex-consumer.md :37, p3-supply-ask-1.md §3, p3-synth-title-1.md §1-2, p3-synth-epi-1.md §1, p3-supply-gap-1.md §2, p3-swapin-1.md §2, p3-t5-presheet-1.md §2, p3-t2-presheet-1.md §2, p3-title-census-1.md, p3-title-supply-1.md, p3-anchor-audit-4.md §5, STATUS.md :118 |
| fnv1a64 (C++) | `font_test.cpp:214-215` + `:1260-1262` | 2d (port-verified; python identical-loop MATCH) | **PASS (port-verified, not execution-verified)** | p2-font-f7-1.md §1-2, p2-font-f7-open.md, p2-font-f8-1.md §4, p2-fontq-1/2/4/5 (F0/F2/F5/F6 pins), p2-f8-g2/g3/g4/g5 spec sheets (font_test cites), p3-t5-presheet-1.md §2 (:215/:1262) |
| fnv1a64 (C) | `ladder4_supply.c:37-41` | 2d (port-verified) | **PASS (port-verified)** | p2-tex-supply.md §2, p2-gx-tex-consumer.md §1, p2-v-wave.md §2, p3-t5-presheet-1.md §2 (:41) |
| fnv1a64 (C++) | `gx_menu_driver.cpp:70-73` | 2d (port-verified) | **PASS (port-verified)** | p3-a3-fix-1.md, p3-a3-impact-1.md, p3-a3-rb-integration-1.md, p3-a3-scenes-1.md, p3-a3fix-absolutes-1.md, p3-rb-text-1.md, p3-rc-slice-1.md, p3-rd-tree-1.md |
| verify_supply.py | doc-embedded §3 | 2c (10/10 ALL MATCH + GVMH walks) | **PASS** | p3-supply-ask-1.md §3, p3-morning-pack-1.md §4/§7.4, p3-t5-presheet-1.md §2, p3-t9-census-1.md §N4, p3-t9c-presheet-1.md §N4, p3-dayclose-integrity-2.md §4 |
| ppm2png.py | `host/gx/preview/tools/ppm2png.py` | 2e (P6 round-trip PASS; P3/usage/missing rc verified) | **PASS** | p2-preview-1.md §3, p3-a3-pair-1.md §2, p3-a3-scenes-1.md §1, p3-anchor-audit-1.md §4, p3-first-window-1.md, p3-rachrome-1.md, p3-rb-text-1.md, p3-rc-slice-1.md §3, p3-rd-tree-1.md, host/gx/preview/preview.sh |
| PNG reader (Paeth/unfilter) | none at HEAD/scratch | 2f (zero hits) | **UNVERIFIABLE (none exists)** | p3-instrument-audit-1.md, p3-footage-reverify-1.md, p2-seq8-1.md, p2-seq8fix-1.md, p2-seq-1.md §5/§6, p2-seq9-datum-1.md §6 — all reference the untracked fixed/broken readers; the committed-doc law "fixed grammar pp=a+b-c" stands; zero committed PNG to cross-check |
| scratch/sweep.py, audit5.py | untracked scratch | n/a | **N/A (not pixel/hash instruments)** | — |

## 4. Re-run-or-exonerate verdicts for downstream docs

- **Exonerated by MATCH** (goldens re-computed same-turn, all 10 local_assets + 2 committed
  fixture values): p2-seq9-datum-1.md (sinbd/hyouji_a goldens :172-173), p2-font-f7-1.md
  (menutext01_e fnv :39), p2-fontq-1/2 (F0 pin 0x9FC7883109C94D02 :39), p2-frames-1.md (logo_e
  0x1C29B433471C69A8 :17), p3-supply-ask-1.md (10-golden table), p3-synth-title-1.md (title_synth
  pair), p3-synth-epi-1.md, p3-t5-presheet-1.md (toolchain line), p3-anchor-audit-4.md §5
  (verify_supply 10/10 claim), p3-t5-presheet-1.md §2 ("Tool validation already earned").
- **Exonerated by zero-hit grep**: every doc citing a Paeth reader — p3-instrument-audit-1.md
  (§1 reader-lineage inventory), p3-footage-reverify-1.md (fixed-reader re-verification),
  p2-seq8-1.md §4 (broken-reader conviction), p2-seq8fix-1.md, p2-seq-1.md (CMPRBE conviction
  101037/0/82.89% — self-proving), p2-seq9-datum-1.md §6. The fixed grammar is documented and
  no broken copy exists in-tree; the exposure class is EMPTY. No doc re-anchor owed.
- **Unverifiable-by-construction** (runtime-self values; no zero-build path): L9 fnvs
  (C2 screen fnv 0x40CAE59E0D47FF9C, G1 pair 0xFC6DDD859FC8C462, H1 0x0D55D6924D0E3F74,
  F1 0x652A191B8E00D2A7, L8-P3 0x9361A12592C3EAFF/0x519212BF0EC01446, L8-P4 0.0804/0.1599)
  from docs/p2-seq9-datum-1.md :164-166 — produced by the C driver at runtime; the
  zero-build re-run cannot recompute them. All OTHER L9 numbers (supply goldens, tallies)
  verified above.
- **No BROKEN row** — no instrument in scope is broken; no STOP-AND-REPORT needed.
- **No re-anchor cards owed.** Every pixel/fnv anchor reproduces on fixed tooling.

Residual hygiene (no action taken):
1. `gen_gvr_fixture.py:44` vs prime line `:47` cite skew — already disclosed by
   p3-anchor-audit-4.md §5 and p3-t5-presheet-1.md §2 ("prime at :47"); the script itself is
   correct, goldens unaffected. Not re-litigated.
2. `verify_supply.py` crashes on directory arguments (`IsADirectoryError`) — file-only
   usage per its docstring; disclosed, not fixed (doc-embedded, not committed).
3. `ppm2png.py` docstring lists exit codes 0/2/3 but usage returns 2 (indistinguishable
   from unreadable input) — cosmetic, disclosed.
4. The historical broken/fixed scratch readers remain untracked and ABSENT in this checkout —
   any future owner-image scan must route through a fixed reader; nothing in-repo provides one.

Discipline: zero builds/launches; stdlib python + repo read-only tools; no repo write
except this doc; no -A, no amend, no push, no kanban, no builds; own-path add exactly this
file. Submodule untouched. Disc paths never printed.
*Claims==stat: docs/p3-instrument-audit-2.md*
