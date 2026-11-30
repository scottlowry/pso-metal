# P3-TITLE-SUPPLY-1 — Title_eng.prs era load chain, record inventory with format law, owner ask, synthetic fallback, GX_TITLE_* namespace (2026-11-30)

Card t_titlesupply (zero-build). Purpose: T2/T4 seats type without discovery. Repo HEAD `c7f1ecf`
same-turn (T1 landed mid-wave: title MINTS through the real chain — supply is the next leg);
submodule `external/pso-decomp` READ-ONLY detached @`6b38b53837`, every era cite below
`git show 6b38b53837:<path>` object-level THIS turn, checkout + gitlink untouched. Docs read in
full THIS turn: p3-title-census-1 (supply §3 + rungs T1-T5), p3-supply-gap-1 (12-file ask grammar,
§0 resolution grammar), p2-frames-1 (GVMH/GVRT walk law + slices.json sidecar grammar). Host reads
`host/bringup/**`, `host/gx/dl/gx_logo_driver.cpp`, `host/link/gen/prs_glue.cpp` THIS turn.
Discipline: zero builds, zero launches, zero disc reads; disc paths never printed; local_assets
path-class names only; asset bytes never committed; own-path add exactly this one file.

## 1. ERA SUPPLY CHAIN — how `Title_eng.prs` bytes reach the loader @`6b38b53837`

| # | Era leg | Cite | Fact |
|---|---|---|---|
| S1 | `initialize_lobby_title_scene` | `src/pso/ui/frontend/TTitleScene.cpp:393-402` | `:396` copies `title_texture_filename_table`; `:397` `lobby_title_texture_list = &title_texture_list`; `:398` `load_streamed_prs_texture(names.archive[current_language], &title_texture_list)`. Filename table `{"Title","Title_eng","Title_eng","Title_eng","Title_eng"}` `:213-215` — ENGLISH (index 1) loads `Title_eng` |
| S2 | name→path | `src/pso/player/TObjPlayer_8023E480.cpp:37-52` | `:40` `sprintf(buf,"%s.prs")` → `:41` `load_disc_file` → `:46` `buf = TQuestVmDownLoadServer::alloc(0x100000)` → `:47` `prs_decompress_buffer(h, buf)` → `:48` `load_gvm_texture_archive(buf, texlist)` |
| S3 | disc resolution | p3-supply-gap §0 (TGStream.cpp:347-365, verified there) | gsl-first, then LOOSE disc — `Title_eng.prs` has no gsl TOC home; loose branch only |
| S4 | PRS wrapper | decl `include/pso/system/prs.h:45`; def `src/pso/system/TScreenFadeController.cpp:309-319` (pin placement) | `new PrsDecoder` → `prs_decompress(dst, src, 0)` → delete |
| S5 | PRS decoder body | `src/pso/system/prs.cpp:35` (`PrsDecoder::prs_decompress`), `:44` `window = (u8 *)0x80001800` | fixed guest window; host mirror `pso_prs_window_base` = arena + `GUEST_PRS_WINDOW_OFF` (`host/bringup/pso_bringup.h:27`) |
| S6 | archive parse | `src/pso/unk/text_803DD5E0.cpp:394-463` (`load_gvm_texture_archive`) | GVMH → directory → `seek(header->size + 8)` → per-texture GVRT chunk, payload `chunk->size - 8`; `tlut_name = -1` default (palette-skipped binds) |

**Streamed PRS → GVM in memory: YES.** There is NO `.gvm` on disc for this asset — the era reads
`%s.prs` and decompresses into a 1 MiB alloc before parsing the GVMH. **Decompressed size budget:
0x100000** (`TObjPlayer_8023E480.cpp:46`; the disc-route sibling `load_disc_prs_texture` `:54-72`
allocs 0x200000 but title never rides it) — a staged `Title_eng.gvm` bigger than 1 MiB contradicts
era law and must be flagged, not absorbed.

**PRS header law: LANDED — no new decode work at T2.** The PRS stream carries NO container header
or magic: raw token stream (literal runs / near tokens / far tokens, `hi|size == 0` = END). Landed
evidence: `host/bringup/prs_golden_test.cpp` (P2-Q step 19 — every golden byte hand-traced from the
era PPC in `prs.s` @ pin: control bits LSB-first, far-token offset `(hi<<5)+(size>>3)-0x2000`,
0x17FF window flush, epilogue) + the one-literal-diff copy `src/pso/system/prs.cpp` →
`host/bringup/prs_support.cpp`/`host/link/gen/prs_glue.cpp`; suite green (`prs 16/16` in run.sh per
`c7f1ecf` receipt). T2 may decompress a raw `.prs` supply or accept the pre-decompressed form
(rc-slice §4 either-accepts slack, same as supply-gap row 16).

## 2. RECORD INVENTORY — what the tables need host-side (formats from era cites, nothing invented)

| Era table | Cite @pin | Shape | Host-side need |
|---|---|---|---|
| `title_texture_entries[21]` (`NJS_TEXNAME`) | `TTitleScene.cpp:57-79`; struct `include/pso/render/GinjaMaterialState.h:37-44` | `{char *filename; u32 attr; union {texaddr; texture; global_index};}` — every entry inits `{name,0,0}` | verbatim data copy; **NO format field in the texlist** — formats are supplied by the archive (below). `NJS_TEXLIST {textures, 21}` `:81`; `NJS_TEXLIST` struct `include/pso/system/NinjaTypes.h:13-16` |
| `title_sprite_frames[46]` (`NJS_TEXANIM`) | `TTitleScene.cpp:109-156`; struct `NinjaTypes.h:20-25` | 10×s16 `{sx,sy,cx,cy,u1,v1,u2,v2,texid,attr}` = 20 B/cell; texid values used 0..8 | verbatim; `texid` indexes the bound texlist |
| `lobby_record_table[46]` (`NJS_SPRITE`) | `TTitleScene.cpp:161-208`; struct `NinjaTypes.h:44-50` | `{p(3×f32), sx, sy, ang, tlist, tanim}` = 32 B; every record points `tanim = title_sprite_frames` (BASE, not per-record offset) and `tlist = &title_texture_list` | verbatim; frame selection is a DRAW-TIME arg: `TLobby::draw_with_camera(TLobby::get_record(0xA), 0xA, 0x22, -1e+01f)` `src/pso/ui/TTitleMenu.cpp:94` → `draw_screen_sprite(sprite, frame_index, flags, depth)` `src/pso/unk/TLobby_80228154.cpp:32-107` uses `sprite->tanim[frame_index]`; `get_record` def `src/pso/ui/TitleTextures.cpp:62` |

**Record 0xA resolution (the PRESS START leg, era-cited):** `lobby_record_table[10]` = position
`(193, 338)`, scale `(1,1)`, `ang 0`; cell `title_sprite_frames[10]` = `{256×32, centre 0,0,
uv 0..255 × 0..31, texid 0}` → texture entry 0 = **`f256_ad`**, v-band rows 0-31. Flags `0x22` =
tint (2: `set_constant_material` sine-alpha rides `color.a`, `TTitleMenu.cpp:46-55,:92`) + additive
blend (`0x20` → `begin_screen_draw(1)`); depth `-10` → `depth = -1.0f/depth` (`:102`).

**Format law (era texlist construction at pin, `text_803DD5E0.cpp`):**
- `GvmTextureHeader {u32 magic; u32 size; u16 flags; s16 texture_count;}` (`include/pso/unk/
  text_803DD5E0.h:13-18`; TLanguage twin `GvmFileHeader` `include/pso/render/psoLoadTexture.h:5-10`) —
  magic BE `0x484D5647` "GVMH", size BE
  (both bswapped before compare, `:410-415`); `list->nbTexture = header->texture_count` —
  **the archive count overrides 21** (`:417`).
- Directory `replace_gvm_texture_directory` (`:302-349`): per entry u16 `attr` (low half = GBIX
  image index; match loop `attr & 0xFFFF == i` `:425-430`), then per `flags` bits: &1 name
  (0x1C field, moved into the texname slot), &2 format u16, &4 dims u16, &8 globals (4-word copy,
  attr tag 0x00800000 / 0x01000000 when |0x400). Stride `calc_gvm_entry_stride` (`:354-361`) =
  2 | 0x1E+2+2+4 → **0x26 for flags 0x000F** (the observed logo_e regime, p2-frames §1).
- Per-texture `GVRT` chunk (`include/pso/unk/text_803DD5E0.h:20-24`): magic BE `0x54525647`, size
  BE, then `GvrTextureDesc {u32 format; u16 width; u16 height;}` (`include/pso/unk/
  text_803DA798.h:11-15`) — **this is where per-texture format lives**; payload = `size - 8`.
- `tlut_name = -1` default → palette-skipped bind unless the archive supplies CLUT (census open-Q 3;
  pin code silent).

**Formats: DISCOVERY EVENT, not prediction.** No format appears in any title source file; the era
never declares one. Observed set in landed supply (all three decoders landed — CI8 0x09:
sinbd/fixture, `is_palette_texture_format` 8/9/10; CI4 0xa08: TextureEnglish ×5; CMPR 0x0E: logo_e
×24, `docs/p2-oracle-1` §5 + CMPRBE endpoints + decodfix row-byte law, `docs/p2-frames-1` §2/§6;
decode landings `3d1bf05`/`2281750`). If real `Title_eng.gvm` GVRT fmt codes fall outside
{0x09 CI8, 0xa08 CI4, 0x0E CMPR} → census stop-2: STOP, census, ask.

## 3. SUPPLY ASK (owner) — one new staging item

Staging dir (path-class): gitignored `host/bringup/local_assets/`. Stage the LOWERCASE era name.
**Exactly one new ask tonight:**

```
Title_eng.prs        # preferred alternative: Title_eng.gvm (era-decompressed form, logo_e precedent — supply accepts either, rc-slice §4)
```

Extraction instructions (established grammar, p3-supply-gap §0/§2):
1. Loose-disc branch (no gsl TOC home for this name) — raw `%s.prs` stream bytes, verbatim;
   do NOT decompress by hand unless emitting the `.gvm` alternative with a PRS tool.
2. If staging `Title_eng.gvm`: it must be byte-exact PRS output (decompress-only; no patching),
   GVMH-magic at offset 0, and ≤ 0x100000 (§1 budget law).
3. Receipt in the established old-disc-extractor output grammar (paste into the card note):
   `Title_eng.prs  <dec-size>  fnv1a64 0x<16-hex>` and, for the `.gvm` form, one extra line
   `GVMH hdr.size=0x<hex> flags=0x<hex> count=<n>` — same fields as the logo_e golden
   (`docs/p2-logo-e-supply-1` §S3; local_assets README law "receipts = size + fnv1a64 + header
   dims"). **Disc paths never printed; asset bytes never committed.**
4. A `title_eng.slices.json` sidecar (per-slice fnvs, runtime-reference grammar, p2-frames §1/F6.1)
   is DERIVED by us from the landed `.gvm` — NOT a disc asset, stays out of the ask.

NOT on tonight's ask (census §3, deferred): `f512_midashi_eng.prs`, `f256_ad_pic_2.prs`,
`f256_backtext.prs`, `f128_ray.prs`, `f512_multiplay.prs` (counted `ld:tex.*` stubs suffice,
`host/bringup/hg3_trial_seam.cpp:115-141`), `title.adx` (audio lane).

## 4. SYNTHETIC FALLBACK DESIGN (census-disclosed; pre-real-file T5 PRESS-START eyeball only)

Generator: extend `host/bringup/fake_disc/gen_gvr_fixture.py` grammar (deterministic,
generator-reproducible per AGENTS §2; today it writes a single GVR — add a GVM writer). Output name
**`title_synth.gvm`** — must NEVER be written under the era name `Title_eng.gvm`.

Structure (every dimension from era cites only):
- `GVMH` header: magic `"GVMH"` / `hdr.size` = header+dir length (walk law `seek(size+8)`, §1 S6),
  flags `0x000F`, count `1` — same byte regime as verified logo_e (p2-frames §1).
- Directory: 1 record, stride 0x26: attr u16 `0`, name `"f256_ad"` (byte-identical era string,
  entry 0 of `TTitleScene.cpp:58`), fmt u16 `0x0009` (CI8), dims `0x100×0x100`, globals slot.
  Byte layout of every header field mirrors a generator re-derivation of real `logo_e.gvm` (no
  new byte-law invention; psoProt/psoBe regimes per `compat/README-byteswap.md` §2, as the fixture
  header documents).
- 1 GVRT chunk: `"GVRT"`, desc `{format 0x09, 256, 256}` BE, payload 65536 B CI8 (TI8x4 — landed
  decode law), size field = payload+8 (`chunk->size - 8` rule).
- Content: **record 0xA silhouette ONLY** — texel rows v=0..31 × u=0..255 (the uv window
  `title_sprite_frames[10]` ever samples, §2) filled with a high-contrast block pattern; v≥32
  zeros. Total ≈ 65 KB + 0x36 header — fits the era 0x100000 budget with margin.

Honest-labeling law: NOT era art, fourfold — (a) filename carries `synth`; (b) the driver prints
`SYNTHETIC title supply — NOT era art` on the supply receipt line; (c) any preview PNG subject is
marked SYNTHETIC; (d) synthetic supply NEVER counts as genuine in a gate receipt and never feeds
`title_eng.slices.json` expectations (no sidecar exists for it).

Gate compatibility: era law overwrites `nbTexture→1` and binds entry 0 with the byte-identical era
name, so the T2 compile-time 21-name texlist gate (byte-identity vs `git show
6b38b53837:src/pso/ui/frontend/TTitleScene.cpp:57-79`) stays independent of which supply is loaded.
All texids ≠0 stay unbound → any non-0xA draw fails loud: T4's FULL title leg still requires the
real file (census stop-1 honored); synthetic gates only the T5 PRESS-START blink leg
(frame%120 sine alpha, `TTitleMenu.cpp:46-55`).

## 5. GX_TITLE_* HOST LEGS (real-vs-synthetic supply selection; namespace consistent with precedent)

Precedent survey (this turn): `GX_LOGO_GVR`/`GX_LOGO_GVP` (`gx_logo_driver.cpp:656,:708-717,:741-743`
— rc=2 "set but unreadable" / "too large" fail-loud), `GX_FRAMES_GVM`+`GX_FRAMES_SLICES`
(`:987-1002` — hook-gated, unset ⇒ zero output, byte-identical fixture regime), `GX_MENU_*`
(`GX_MENU_GVR/GVP/FON/CANARY/...`), preview.sh fail-closed exit-3 loud-UNAVAILABLE (`frames-genuine`,
p2-frames §5 PM-FRAMES block).

| Env var | Role | Leg behavior |
|---|---|---|
| `GX_TITLE_GVM=<path>` | sole supply hook | read bytes; magic sniff: `GVMH` at 0 → parse directly; else PRS stream → decompress via LANDED host prs decoder first (era-wrapper equivalence §1); size cap 0x100000 (§1 law); unset ⇒ zero title-supply output (fixture regime byte-identical); set-but-unreadable/oversize ⇒ rc=2 fail-loud (grammar `:999-1002`) |
| `GX_TITLE_SLICES=<path>` | runtime-reference sidecar (`title_eng.slices.json`: archive fnv + per-slice {name,fnv}) | expected hashes NEVER compiled (F6.1 law); requires genuine supply — sidecar absent/unsatisfied ⇒ loud SYNTHETIC marking, legs count only under both hooks + `GX_TITLE_GVM` genuine |
| `GX_TITLE_SYNTHETIC=1` | explicit opt-in for `title_synth.gvm` | REQUIRED to accept a non-era-named/sidecar-less archive; absent ⇒ synthetic path refuses (no silent fallback); present ⇒ prints the `NOT era art` receipt line (§4b) |
| `GX_TITLE_EXIT=<n>` | blink-leg frame count for T5 | rides inheritance like `GX_FRAMES_EXIT` (p2-frames §5) — no preview.sh forced export |

preview.sh: two subjects at intake — `title-synth` (exports `GX_TITLE_SYNTHETIC=1` + fake_disc path,
PNG marked SYNTHETIC) and `title-genuine` (exports the real pair, exit-3 loud-UNAVAILABLE when
absent, frames-genuine grammar). Census open-Q 5 recommendation stands: separate driver binary,
shared subject grammar (no shared lines with `gx_menu`).

## 6. INVENTORY STATUS (machine-listed this turn — `ls host/bringup/local_assets/`)

Present (12 entries): `README.md`, `S18all04.fon`, `TextureEnglish.gvm`, `b256_menutext01_e.GVP`,
`f064_wordmojitex_eng.GVP`, `f128_keyeng.GVP`, `f256_alphabet.gvp`, `f256_symbolsetumei_eng.GVP`,
`hyouji_a.gvp`, `logo_e.gvm`, `logo_e.slices.json`, `sinbd.gvr`.

Title-relevant coverage: **ZERO** — none of the 12 serves `Title_eng` (census §3 "0/12 arrivals"
re-verified unchanged). New asks: **1** (`Title_eng.prs` / `Title_eng.gvm`, §3). Machine-derived,
not asked: `title_eng.slices.json` post-arrival. Deferred non-asks: 6 (§3 tail list).

Discipline: zero builds, zero launches; era reads object-level @`6b38b53837`, submodule untouched;
disc paths never printed, local_assets path-class names only, bytes never committed; no kanban;
own-path add exactly one file; no -A, no amend, no push.
*Claims==stat: docs/p3-title-supply-1.md*
