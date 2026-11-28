# P2-FONT-F7-OPEN — closure sheet for docs/p2-font-f7-1.md §5 items O1–O4

Lane PM-SPEC-MICROS, 2026-11-28 (card `PM-SPEC-MICROS`). Zero-build evidence
sheet: closes **O1, O2, O3, O4**; **O5 (tmp_buf NULL-return hazard) stays OPEN**
for the build seat. No `host/**` writes, no builds, no asset bytes committed,
no disc path printed anywhere (path-class wording only), submodule READ-ONLY
detached `6b38b538372ce6d9bba71d318709940398ae89d3` (clean `git status --short`
empty + `git rev-parse HEAD` match verified same-turn), board untouched, never
pushed.

Era reads: ONLY `git show`/`git grep`/`git ls-tree`/`git cat-file -e` at the
pin. Asset reads: this-lane Python byte-parse, read-only. `config/GPOE8P/data.json`
was opened via `git show 6b38b53837…:config/GPOE8P/data.json` in the port-pin
repo family (never the main checkout's working state).

**Positive controls (all passed):** full-file `fnv1a64` re-Hash of
TextureEnglish.gvm this lane = `6A29CC5D67ED5493` = f7supply-20261128.md:10
receipt value (byte-identity with the extracting lane); live `sha1sum` of the
local TextEnglish .pr2/.pr3 pair = the data.json @ pin ledger values (§3);
`git grep` known-present tokens first in every screen (e.g. `read_u32_le`,
`calc_gvm_entry_stride`, `target_scroll_y`); every era path `git ls-tree`/
`cat-file -e`-verified before citing (one corrected guess: `psoLoadTexture.cpp`
lives at `src/pso/render/`, not `src/pso/system/`).

---

## O1 — GVMH count pin: **5** (double-convention trap located and resolved)

**Two era header passes exist; they swap `size` in opposite directions.**

- Pass A — `TLanguage::read_file_header` (psoLoadTexture.cpp:174-184, function
  @:174 at pin): `read_into_buffer(hdr,4)` (:186-189), then `hdr->size =
  read_u32_le()` + `bswap_32`, `hdr->flags = read_u16_le()` + `bswap_16`,
  `hdr->count = read_u16_le()` + `bswap_16`; returns `count`. `read_u32_le`/
  `read_u16_le` (:191-203) are true LE byte-accumulators; `bswap_32` is a real
  swap (TLobby_801E2F94.cpp:544-547). **Net: every field is the big-endian
  interpretation of the disk byte stream.** LoadPvmFileTls consumes ONLY
  `count` (:133 → :142-143) and `flags` (:151-163); `hdr.size` is never read
  on this path — the trap is inert here.
- Pass B — `load_gvm_texture_archive` (text_803DD5E0.cpp:394-460): reads
  `GvmTextureHeader` (text_803DD5E0.h:13-18: magic u32@0, size u32@4, flags
  u16@8, texture_count s16@A) natively BE, then `bswap32_in_place` on magic
  and size only (:413-414, magic gate `0x484D5647` :415); `list->nbTexture =
  header->texture_count` **unswapped** (:419 → BE interpretation, same net as
  Pass A), and `gvm_stream_seek(header->size + 8, 0)` (:421) uses the
  **little-endian interpretation** of the disk size bytes — i.e. the two
  passes net *opposite* values for `size`.

**Measured this lane (asset bytes, read-only):** first16
`47564d48 c8000000 000f 0005 …` (= f7supply-20261128.md:10, reproduced by
re-hash control). Net per era: `flags = 0x000F`, **`count = 5`** (BE of disk
bytes `00 05`; LE would be 1280 — absurd against the 228-B texlist alloc
`count*0x2C+8`, psoLoadTexture.cpp:142) and `size = 200` LE-interpreted
(Pass B). Coherence check: GVRT magic measured at file offset **208 = 200+8**
(matching :421), and all five chunk magics sit at 208 / 32992 / 65776 / 98560
/ 106768 (regex magic-scan, 5 GVRT + 1 GVMH, nothing else).
**Pin: count = 5, flags = 0x000F.** Host twin law: count/flags = BE-of-stream;
chunk-stream start = LE(`size`)+8. Never apply Pass A's swap to `size`.

## O2 — localized_alphabet_list texlist spec (dir walk :148-164 census)

Era demand: each `load_fonts` language arm calls `LoadPvmFileTls` exactly once
(TLanguage.cpp:76/:84/:92/:100/:108 at pin — English default arm :108); the
returned `NJS_TEXLIST*` is stored in `localized_alphabet_list` and re-minted
every load (freed via `free_alphabet_textures`, cited p2-font-f7-1.md §2
load/free pair).

Measured census (dir region starts at offset 12; per-entry layout attr u16 +
0x1C name + fmt u16 + dims u16 + global(GBIX) index u32, stride
`calc_gvm_entry_stride(0x000F)` = 0x1E+2+2+4 = **0x26** — text_803DD5E0.cpp:
354-361 function @:354; walk psoLoadTexture.cpp:148-164; directory copy into
texlist `replace_gvm_texture_directory` :302-351, attr merge :328, name move
:330-336, global_index copy + attr bit :344-347):

| attr | name | dir fmt u16 | dir dims u16 | GBIX idx | GVRT desc (measured) |
|---|---|---|---|---|---|
| 0 | `b256_alphabet` | 0x0A08 | 0x0066 | 0x000AFC80 | 256×256 fmt 0x0A08 |
| 1 | `f256_symbolsetumei_eng` | 0x0A08 | 0x0066 | 0x000B7B79 | 256×256 |
| 2 | `b256_menutext01_e` | 0x0A08 | 0x0066 | 0x000AFC84 | 256×256 |
| 3 | `f128_keyeng` | 0x0A08 | 0x0055 | 0x000BFE52 | 128×128 |
| 4 | `f064_wordmojitex_eng` | 0x0A08 | 0x0044 | 0x000B7B7F | 64×64 |

Attrs are sequential 0..4 = stream order (S1 law, p2-logo-e-supply-1.md;
binding loop text_803DD5E0.cpp:424-429 requires attr==i lookup per stream
chunk). **Naming trap for the resolver:** the atlas texture for palette
`f256_alphabet.gvp` is named **`b256_alphabet`** (b-prefix, not f) — do not
normalize stem prefixes. Dir end 12+5·0x26 = 202 ≤ 200+8 chunk start 208
(measured; 6 B slack is never walked).

**Host assert plan (F7 gate, zero-build spec):** post-load twin asserts
(a) `nbTexture == 5`; (b) name multiset == the 5 rows above exactly (counted,
this lane, from the asset bytes); (c) attr k == stream index for k 0..4;
(d) block size `5*0x2C+8 = 228 B` (psoLoadTexture.cpp:142 alloc law;
0x2C = NJS_TEXNAME stride, 0x20 name span :148); (e) chunk walk consumes
EXACTLY: 208 + 0x8010 + 0x8010 + 0x8010 + 0x2010 + 0x810 = **108832 = file
size** (measured occupied = chunk size-field (LE) + 8 each, law :421/:435-442
— `data = gvm_stream_read(chunk->size - 8)` :442).

## O3 — TextEnglish .pr2/.pr3 identity check (verdict: WHAT runs at gate time)

Era legs (TLobby_800F8AA8.cpp:1268-1282 @ pin, function @:1268):
`load_text_resource_pair("TextEnglish")` = `sprintf "%s.pr2"` →
`load_encrypted_text_archive` → data; `"%s.pr3"` → same → relocs;
`alloc_named_object(name, data, size, relocs)` (:1290-1299: TRelDataFile under
`resource_load_task_root`, `strncpy(file->name, …)` :1294,
`apply_pointer_relocations` :1298). Era-side checks are only
`get_resource_file_size(name) <= 0 → NULL` (:1238-1241) — **era runs NO
content identity check** on the pair; corruption is caught only if PRS/XOR
fails downstream. Disclosed era quirk (build-seat decision, flag for R5):
the shared `size` local at :1269-1279 means the .pr3 load OVERWRITES the .pr2
size before `alloc_named_object` — the node's `size` field carries the
**trailer's** decompressed size, not the data's. Host twin must mirror this
verbatim or consciously deviate with a note.

Machine-side identity anchor (this lane): `config/GPOE8P/data.json` @ pin
(top-level dict; `files` list **658 rows**, exactly **10 rows** ending
`.pr2`/`.pr3` — counted via `git show … | python json filter`, same-turn):

| file | bytes | sha1 (ledger) |
|---|---|---|
| TextEnglish.pr2 | 45408 | `90159606e25c4a486f84d189f854ea163b40756e` |
| TextEnglish.pr3 | 109 | `f26ede40afdd5fa2ee4a78be6c52db4797d78723` |

The other four language pairs (French 42836/112, German 43217/111, Japanese
43358/114, Spanish 42050/111 — all sha1-distinct, 10/10 unique strings
observed this turn) ride the same ledger; each row declares its `pair`.

**F7 gate identity check (spec):** hash the two local_assets pair files
(read-only; path-class only) and require **byte-size + sha1 equality to the
TextEnglish rows above**, plus inequality against the other eight ledger
sha1s (anti cross-language mixup), plus the asymmetric sizes (45408 ≫ 109)
rule out a .pr2/.pr3 leg swap. Then a structural leg: the 8-byte encrypted
prefix must parse as (archive_size, seed) u32s driving
`SubtractiveRng::set_seed/xor_buffer(size−8)` + `prs_decompress_buffer`
(:1220-1223 tmp_buf arm :1242-1246; :1249-1258 TGStream arm) to a plaintext
whose declared `archive_size` ≥ payload. **LIVE CONTROL PASSED this lane:**
the local pair's measured sha1sum+wc -c == ledger values (row 1-2 exact), so
the extracted subset already satisfies the gate — no re-extraction needed.
The five GVP/atlas supplies are NOT in data.json (0 rows matching — counted);
their ledger is fleet `f7supply-20261128.md` (fnv1a64 + first16 + size per
row; the gvm row was re-hashed to identity this lane, §O1).

## O4 — atlas bit-depth: **CI4 (4bpp), all five — CONFIRMED, two grounds**

1. **Data-size law (measured this lane):** per GVRT chunk, occupied = size+8
   and pixel data = size−8 (era reads `chunk->size - 8` after the 16-B
   chunk header, text_803DD5E0.cpp:435-442; desc = GvrTextureDesc
   format u32@+8 / width u16@+C / height u16@+E, text_803DA798.h:11-15 —
   "GX format and attribute bits, then the size"). Measured
   fmt = **0x0A08 for all five**; w/h = 256²,256²,256²,128²,64²; data =
   32768, 32768, 32768, 8192, 2048 = **w·h·4/8 exactly, five-for-five**
   (Python integer check, same-turn; the 8/2/16-bpp alternatives match none).
2. **CLUT fit:** the palette supply is five GVPL files, format word 2 = C16
   and entry_count **16** (first16 `…0002…0010` BE, f7supply-20261128.md:5-9;
   GVPL anatomy verdict carried from p2-font-f7-1.md §1: 16B header +
   32B inline ramp = the whole supply, size@+4 LE = 0x28 = 48−8). 16 C16
   entries ⇔ a 4-bit index — the CI4 inference in p2-font-f7-1.md §5 O4 is
   **CONFIRMED, not merely inferred**. Era decode carries `&chunk->desc`
   opaquely into `bind_texlist_texture` (:444) — no bit-unpack at the pin,
   so bit-depth authority is exactly these two grounds.
   Contrast kept: hyouji's 256-entry C16 ramp serves CI8 (p2-font-f7-1.md:45
   carrying p2-oracle-1.md:66) — same format word domain, different
   entry_count ⇒ entry_count, not format alone, fixes the depth.

## Method / honesty (this sheet)

All numbers measured same-turn by the methods named inline (Python byte-parse
of the read-only asset; `git show`-at-pin JSON filter; `wc -c`/`shasum -a1`;
integer arithmetic), or carried with explicit cite (GVPL anatomy, hyouji
contrast). No guessed paths cited without `ls-tree`/`cat-file -e` control;
zero-hit screens: `.gvm/.gvp` rows in data.json = 0 (control: same filter
returns 10 pr-rows + 658 list length, non-zero). Asset bytes gitignored,
never staged, disc path never printed (path-class wording: "local_assets",
"the curated extracted subset"). Submodule clean+detached @ pin pre/post;
pso-metal read at committed tip; claims==stat: this docs file only.
