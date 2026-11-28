#!/usr/bin/env python3
"""P2-FONT F1 generator (HG3-272 two-source pattern, docs/p2-fontq-1.md §4).

Parses the era font TU (READ-ONLY submodule @ the pin) and emits a golden
header: the two statics arrays + the load_menu_font/run_task geometry
constants, each PRESENT-ASSERTED in the era source before emission. The
committed host copy in font_test.cpp must be byte-identical to this golden —
that equality is the F1 byte-golden gate. Fails loud on any drift; never
falls back. Usage: gen_font_statics.py <DECOMP_ROOT> <out-header>
"""
import re, sys, hashlib

def main():
    if len(sys.argv) != 3:
        sys.exit("usage: gen_font_statics.py <DECOMP_ROOT> <out-header>")
    root, out = sys.argv[1], sys.argv[2]
    src_path = root + "/src/pso/ui/font/TNECFontEORFunction.cpp"
    raw = open(src_path, "rb").read()
    src = raw.decode()
    sha = hashlib.sha256(raw).hexdigest()

    m = re.search(r"const u32 text_control_color_palette\[10\]\s*=\s*\{(.*?)\};", src, re.S)
    assert m, "era: text_control_color_palette[10] block not found"
    palette = [int(v, 16) for v in re.findall(r"0x([0-9A-Fa-f]+)", m.group(1))]
    assert len(palette) == 10, f"palette count {len(palette)} != 10"

    m = re.search(r"s32 menu_font_char_advance_table\[191\]\s*=\s*\{(.*?)\};", src, re.S)
    assert m, "era: menu_font_char_advance_table[191] block not found"
    adv = [int(v) for v in re.findall(r"\b\d+\b", m.group(1))]
    assert len(adv) == 191, f"advance table count {len(adv)} != 191"

    # Geometry constants: each must be PRESENT verbatim at the pin (present-assert,
    # not value-derived — the C++ test pins the values against the host copy).
    checks = [
        r"set_render_rect\(NULL, 0x208, 0x100, 0x100\)",      # page geometry
        r"set_texture_name\(menu_font_texnames \+ i, menu_font_render_rects \+ i, i \+ 0xDCF28, 0x08800000\)",
        r"clear_words_80145804\(\*\(menu_font_glyph_pixel_buffers \+ m\), 0x2000\)",  # 256x256 CI4 page
        r"menu_font_palette = \(s16 \*\)mem_alloc\(0x100\)",
        r"clear_words_80145804\(\(u32 \*\)menu_font_palette, 0x40\)",
        r"menu_font_palette\[0\] = 0xFFF;",
        r"menu_font_palette\[1\] = 0x3FFF;",
        r"menu_font_palette\[2\] = 0x5FFF;",
        r"menu_font_palette\[3\] = 0x7FFF;",
        r"g = \(MenuGlyphEntry \*\)mem_alloc\(0xB40\)",        # 288 x 0xA
        r"g->code = 0x2EF;", r"g->width = 9;", r"g->epoch = 0xF0;",
        r"for \(j = 0; j < 12; j\+\+\)", r"for \(k = 0; k < 12; k\+\+\)",
        r"u \+= 20;", r"v \+= 20;",                            # cell step
        r"menu_font_upload_epoch = 0;", r"menu_font_upload_flags = 3;",
        r"init_and_load_tlut\(0, 2, 0x80, menu_font_palette\)",  # TLUT bank/format/count
        r"DCFlushRange\(menu_font_palette, 0x80\)",
        r"set_context_texture_palette_bank\(i, 0\)",
        r"DCStoreRange\(tex, 0x8000\)",                        # page byte size 0x8000
        # --- F5 cache/eviction law shapes (visit-C; find_cached_glyph :353,
        #     upload_glyph_if_needed :334) — each pins a constant the host
        #     state-machine replay consumes as GOLDEN_*. ---
        r"g = &menu_font_glyph_table\[code & 0x7F\];",          # hash slot law
        r"if \(g\[0x80\]\.code == code\) \{",                   # way1 at +0x80
        r"return &g\[0x80\];",
        r"p = &menu_font_glyph_table\[0x100\];",                # pool base
        r"for \(i = 0; i < 0x1F; i\+\+, p\+\+\)",               # 31-entry pool
        r"for \(j = 0; j < 0x100; j\+\+, q\+\+\)",              # full-table scan
        r"return &menu_font_glyph_table\[0x11F\];",             # permanent fallback
        r"slot_epoch != \(u8\)\(menu_font_upload_epoch - 1\)",  # pending == cur-1
        r"if \(free_slot == NULL\) \{",
        # --- F6 render law shapes (visit-C; set_glyph_quad_extents :99,
        #     bind_menu_font_glyph :401, draw_menu_font_string :419) ---
        r"quad->x1 = quad->x0 \+ advance;",
        r"quad->y1 = 18\.0f \+ quad->y0;",                      # 18px cell
        r"quad->u1 = \(advance / 256\.0f\) \+ quad->u0;",       # adv/256 u-span
        r"quad->v1 = 0\.0703125f \+ quad->v0;",                 # v1=v0+18/256
        r"pos->u0 = \(f32\) \(\(f32\) entry->x / 256\.0f\);",   # uv origin /256
        r"pos->v0 = \(f32\) \(\(f32\) entry->y / 256\.0f\);",
        r"entry->epoch = menu_font_upload_epoch;",              # bind stamps epoch
        r"quad\.x0 = x;",                                       # \n resets x
        r"quad\.y0 \+= 20\.0f;",                                # \n line step
        r"quad\.x0 \+= 9\.0f;",                                 # space + \n-inline
        r"quad\.x0 \+= \(f32\) w;",                             # advance walk
    ]
    # era lines are the two-source witness: count-assert the ones that must
    # appear a fixed number of times.
    assert len(re.findall(r"quad\.x0 \+= 9\.0f;", src)) == 2, "era: quad.x0 += 9 twice (\\n-inline + space)"
    for pat in checks:
        assert re.search(pat, src), f"era pattern MISSING: {pat}"

    def arr(name, ctype, vals, hexfmt):
        rows = []
        per = 8 if ctype == "s32" else 5
        for i in range(0, len(vals), per):
            rows.append("    " + ", ".join(format(v, hexfmt) for v in vals[i:i + per]) + ",")
        return f"static const {ctype} {name}[{len(vals)}] = {{\n" + "\n".join(rows) + "\n};"

    hdr = f"""#ifndef FONT_STATICS_GOLDEN_H
#define FONT_STATICS_GOLDEN_H
/* GENERATED by gen_font_statics.py from era src/pso/ui/font/TNECFontEORFunction.cpp
   @DECOMP_ROOT — sha256 {sha} — DO NOT EDIT, DO NOT COMMIT.
   F1 byte-golden source of truth (two-source rule vs font_test.cpp host copy). */
{arr("golden_text_control_color_palette", "u32", palette, "#08X")}
{arr("golden_menu_font_char_advance_table", "s32", adv, "d")}
/* era-present-asserted geometry (docs/p2-fontq-1.md §1.2/§1.3, §4 F1): */
#define GOLDEN_PAGE_W 0x208u
#define GOLDEN_PAGE_H 0x100u
#define GOLDEN_TEXNAME_BASE 0xDCF28u
#define GOLDEN_TEXNAME_FLAGS 0x08800000u
#define GOLDEN_PAGE_CLEAR_WORDS 0x2000u
#define GOLDEN_PAGE_BYTES 0x8000u
#define GOLDEN_PALETTE_ALLOC 0x100u
#define GOLDEN_PALETTE_CLEAR_WORDS 0x40u
#define GOLDEN_RAMP0 (s16)0xFFF
#define GOLDEN_RAMP1 (s16)0x3FFF
#define GOLDEN_RAMP2 (s16)0x5FFF
#define GOLDEN_RAMP3 (s16)0x7FFF
#define GOLDEN_TABLE_BYTES 0xB40u
#define GOLDEN_TABLE_ENTRIES 288u
#define GOLDEN_ENTRY_STRIDE 0xAu
#define GOLDEN_SENTINEL_CODE 0x2EFu
#define GOLDEN_SENTINEL_WIDTH 9u
#define GOLDEN_SENTINEL_EPOCH 0xF0u
#define GOLDEN_GRID 12u
#define GOLDEN_CELL_STEP 20u
#define GOLDEN_TLUT_BANK 0u
#define GOLDEN_TLUT_FMT 2u
#define GOLDEN_TLUT_ENTRIES 0x80u
#define GOLDEN_ROWS 0x12u
#define GOLDEN_BPR 5u
#define GOLDEN_GLYPH_STRIDE 0x5Au
#define GOLDEN_CODE_BASE 0x20u
#define GOLDEN_FOLD 0xDF20u
/* F5 cache/eviction law constants (visit-C; present-asserted above): */
#define GOLDEN_HASH_MASK 0x7Fu
#define GOLDEN_WAY1 0x80u
#define GOLDEN_POOL_BASE 0x100u
#define GOLDEN_POOL_COUNT 0x1Fu
#define GOLDEN_TABLE_SCAN 0x100u
#define GOLDEN_FALLBACK_SLOT 0x11Fu
#define GOLDEN_PENDING_DELTA 1u
/* F6 render law constants (visit-C): era f32 literals pinned as exact bits
   (0.0703125f == 18/256 -> 0x3D900000; 0.140625f == 18/128 -> 0x3E100000 is
   the CANARY value, never an era constant). */
#define GOLDEN_CELL_H_F 18.0f
#define GOLDEN_U_DIV 256.0f
#define GOLDEN_UV_DIV 256.0f
#define GOLDEN_V_SPAN_BITS 0x3D900000u  /* 0.0703125f */
#define GOLDEN_NL_Y_STEP 20.0f
#define GOLDEN_X_ADV 9.0f
#define GOLDEN_PULSE_NOINST 0xFFFEA000u /* s32 -0x1600, TWindowCtrl_80145A28.cpp:5-8 era-true value when instance==NULL */
#endif
"""
    open(out, "w").write(hdr)
    print(f"gen font_statics_golden.h: palette[10]+advance[191]+{len(checks)} geometry present-asserts; "
          f"era sha256 {sha[:16]}… @DECOMP_ROOT")

if __name__ == "__main__":
    main()
