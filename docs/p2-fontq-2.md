# P2-FONT visit-A receipt — legs F1/F2/F3 landed, canaries armed and TRIPPING (t_0f0b6e0c seat work)

Intake verified same-turn: pso-metal main @cd8329d; submodule world `external/pso-decomp`
detached @6b38b538372ce6d9bba71d318709940398ae89d3, status clean, READ-ONLY all visit
(zero writes/checkouts inside it). Waiver artifact sha256 **d4382fcd0659357f283e675726c1076338e909550c067513459280025e9f0eee**
PRE (intake) == POST (final gates) — content pin d4382fcd, certifying the integrator-staged
99-waiver ILP32 header for the era world pinned at 6b38b53837. `gen_waivers` never run;
`make parse` never run. Assets: only read + hashed, never `git add`ed; disc path never printed.
Budget: **2 build events of 3** (one standalone gate compile, one full-suite chain), ~25 min.
Kanban board untouched. Never pushed.

## Landed (this visit)

- `host/bringup/gen_font_statics.py` — F1 two-source generator (HG3-272 pattern): parses
  era `src/pso/ui/font/TNECFontEORFunction.cpp` @pin (sha256 7cfd9bfc4beadd4a…) into a
  build-time golden header — `text_control_color_palette[10]` +
  `menu_font_char_advance_table[191]` + 23 present-asserted geometry/call shapes
  (0x208/0x100/0xDCF28+i/0x08800000, clear 0x2000 words, page 0x8000, palette 0x100/0x40,
  ramp 0xFFF/3FFF/5FFF/7FFF, table 0xB40=288×0xA, sentinel 0x2EF/9/0xF0, 12×12 step 20,
  `init_and_load_tlut(0,2,0x80,…)`, DCFlushRange 0x80, `set_context_texture_palette_bank(i,0)`,
  DCStoreRange 0x8000, rows 0x12×5 B, stride 0x5A, fold 0xDF20). Fails loud on drift; no fallback.
- `host/bringup/font_test.cpp` — the gate. F1 byte-compare (committed host copy vs generated
  golden, per-element + memcmp + 24 geom pins + ramp). F2 host-verbatim
  `calc_ci4_tile_offset` (:300) / `pack_status_flags_ci4` (:293 two-step store shape) /
  `upload_font_glyph` (:308 fold + `(c-0x20)*0x5A` stride) replayed against
  `host/bringup/local_assets/S18all04.fon` — fail-closed if the gitignored asset is absent
  (gx preview precedent). F3 `map_char_to_font_code` (:259) + `get_font_char_advance` (:236)
  verbatim with era casts.
- `host/bringup/bringup.mk` — new FONT targets appended (`FONT_SRC` read edge is
  TNECFontEORFunction.cpp ONLY; the TFST_SRC→TFontSmallTask.cpp dep edge untouched, verified
  by the unchanged full-suite chain); `all: $(BIN)/font_test`.
- `host/bringup/run.sh` — font_test section appended before BRINGUP GREEN, `FONT_FON` bound to
  the local_assets file (single-source fnv re-compute every gate run).

## Golden numbers (re-computable by run.sh)

| leg | check | value |
|---|---|---|
| F0 re-verify | asset fnv1a64 / size / glyphs | `9FC7883109C94D02` / 650,880 B / 7,232 (stride-exact, ≥0x4380) |
| F1 | palette[10], advance[191], 24 geom pins + ramp | byte-identical host↔golden |
| F2 | anchor 0x20 pg0(0,0) w=9 | `8F6955BF94EC2325` |
| F2 | anchor 0x41 pg0(20,0) w=13 | `C10F97AE3D42003C` |
| F2 | anchor 0xDF pg0(40,0) w=11 | `19D5A4A0031FBC07` |
| F2 | anchor 0xE000 pg1(0,20) fold→0xE0 w=18 | `8F6955BF94EC2325` |
| F2 | composite (0x20‖0x41‖0xDF→pg0, 0xE000→pg1) | `DC3190C86E3F115E` |
| F3 | 34 pinned (input,code,advance) triples | all match (all SJIS branches, bit7-decrement, 0x9F edge, u16-wrap tail, `map(0x8140)==0xE000` cross-tie to the F2 fold anchor) |

## Canaries (armed before F2 green counted; §5 mandate)

- **Wrong-tile interleave permutation** (x/y swapped in the two sub-offset terms of
  `calc_ci4_tile_offset`): 0x41 → `B7A36FAD55E45C9A`, 0xDF → `C52C4CFCCFE7BE26`,
  composite → `28A416D01CDC4E31` — trips 2/3 movable anchors + composite. GATE FAILS if inert.
  (First plant attempt — swapping only the two additive terms — was provably INERT, caught by
  the teeth check before any green claim: addition commutes. Disclosed per gate-teeth law.)
- **Wrong-stride 0x64**: 0x41 → `B5B70D3EF4C40244`, 0xDF → `61AA9874F13AF2C0`,
  0xE000 → `11C361AC7B5FE196` (moves via fold-index displacement), composite →
  `2F7B93C187791526` — trips 3/3 movable anchors + composite.
- Exemption disclosed: anchor 0x20 is the all-blank space slot at stride-index 0 — BOTH canaries
  are mathematically blind there (blank data, index 0 × any stride = 0). Its pin still proofs
  the fold/width/page geometry.

## Asset census (receipts only — bytes gitignored, never commit)

127/7,232 glyph slots blank, non-contiguous (first: index 0=space, 95, 192, 300..308…;
0xE0/index-0xC0 also blank — the pinned fold-edge anchor decodes an era-true blank slot; its
pin + canary-B displacement still gate the fold path). 7,105 populated slots.

## Held (NOT this visit — per brief scope)

F4 load/bind (wrong-bank canary §5 belongs there), F5 cache/eviction, F6 render, F7 language set,
F8 consumers. No §3 host-row flips touched (font lanes F6/F7 own them). R2 disclosure: the
GVM load→release leg of `load_menu_font` (:540→:542) stays out of host scope until F4.

Suite: `host/bringup/run.sh` **rc=0 GREEN** (boot spine + ladders 3–7 + HG1/HG2/HG3 walk/trial +
hg3_input 17/17 + font_test), cited in the final commit message; waiver verified by the
build stamp (D8 verify-only) on every target.
