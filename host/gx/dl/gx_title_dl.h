/* P3-T4-synth — title-scene DL payload header (docs/p3-t4-synth-presheet-2.md
 * §2 H-A + fleet/cards-20261204/D-H16-b-t4-successor-sheet.md §2 with the
 * A1-e PASS-5 corrections block binding).
 *
 * The five era tables are PROMOTED VERBATIM from the decomp pin
 * 1c467e8cf6f17d6f41cefca6f7f2656e34831855:
 *   src/pso/ui/frontend/TTitleScene.cpp      :57-79, :103-150, :153-200, :204-206
 *   src/pso/ui/frontend/TitleBackground.cpp  :37-46
 * (ranges re-extracted at seat via git show + sed per sheet §2 table; the
 * era-table-is-truth law: values are typed from the extraction output, never
 * from prose). Host-promotion deviation, disclosed: the NJS_SPRITE records'
 * `&title_texture_list` / `title_sprite_frames` tail pointers are carried as
 * trailing comments — the host build has no NJS_TEXLIST; every VALUE word is
 * byte-identical to the era initializer.
 *
 * Two-source law (SG-1): the driver re-streams these arrays into a canonical
 * LE byte stream and fnv1a64s it against the pins below, which were computed
 * INDEPENDENTLY (python, same-turn as typing) from the sed-extraction files:
 *   tex_entries : name bytes + 2x i16 LE per entry   0x31d969012f360d45
 *   sprite_frames: 46 x 10 i16 LE                    0x64397b83bd92ebbc
 *   lobby_records: 46 x (5 f32 LE + 1 i16 LE)         0x47a894291502c889
 *   filenames    : 5 raw name bytes (no pad)          0xfcffb7c352de5255
 *   bg_tiles     : 8 x 5 i16 LE                       0xada3706fa4e5d421
 *
 * Word conventions are the landed gx_menu_dl.h law (:31-39): f32 data words
 * enter the host list byte-swapped (W()), color and command words stay raw
 * BE32; LIST-B regime = 1 cmd + 4 verts x 6 words + terminator, padded to
 * GX_MENU_LISTB_WORDS (32 = 1+24+1+6 pads; GX_MENU_LISTB_WORDS regime — the
 * A1-e C2 correction binds over the sheet's "+7 zero pad" prose: the
 * landed define counts term+6 zeros, `while (n < 32)` builder law).
 *
 * sin/cos mirror: era gjSystem.c (middleware/ginja/src @:245 region)
 * init_sin_cos_table formula re-run — 0x10000 pairs, full turn, NO quarter
 * fold, lookup wraps &0xFFFF per AngleLookup.h. Era table is truth; the host
 * mirror builds the SAME formula (libm at init is the era's own recipe).
 * DEGREES_TO_ANGLE multiplier spell-out per A1-e C3: the era tip writes
 * sin_table_lookup((s32)(DEGREES_TO_ANGLE * ((f32)((frame % 120) * 3)))) —
 * macro value 65536.0f/360.0f, f32 bits 0x43360b61 (== the 182.04445f cite
 * rounded; sheet literal superseded by the tip spell-out, numerics equal).
 */
#ifndef GX_TITLE_DL_H
#define GX_TITLE_DL_H

#include "gx_dl.h"

#define GX_TITLE_W(be32) __builtin_bswap32(be32)

/* ---------------- promoted era tables (values verbatim @1c467e8cf6) ------- */
typedef struct { const char *name; u16 anim_width, anim_height; } GxTitleTexName;
typedef struct { s16 anm_w, anm_h, anm_ofsx, anm_ofsy,
                 tex_ofsx, tex_ofsy, tex_w, tex_h, sh_tname, ch_tname; } GxTitleTexAnim;
typedef struct { f32 x, y, z, sx, sy; s16 flags; } GxTitleSprite;
typedef struct { u16 x, y, w, h, texid; } GxTitleBgTile;

static const GxTitleTexName gx_title_tex_entries[21] = {
    { "f256_ad", 0, 0 },
    { "f256_psotitle", 0, 0 },
    { "f256_psotitle02", 0, 0 },
    { "f256_titlealpha01", 0, 0 },
    { "f256_titlealpha02", 0, 0 },
    { "f256_titlealpha03", 0, 0 },
    { "f256_titlealpha04", 0, 0 },
    { "f256_titlealpha05", 0, 0 },
    { "f256_titlealpha06", 0, 0 },
    { "f256_titlealpha07", 0, 0 },
    { "f256_titlealpha08", 0, 0 },
    { "f512_mahoujin", 0, 0 },
    { "f512_mahoujin_b", 0, 0 },
    { "s256_1st_title01", 0, 0 },
    { "s256_1st_title02", 0, 0 },
    { "s256_1st_title03", 0, 0 },
    { "s256_1st_title04", 0, 0 },
    { "s256_1st_title05", 0, 0 },
    { "s256_1st_title06", 0, 0 },
    { "s256_1st_title07", 0, 0 },
    { "s256_1st_title08", 0, 0 },
};

static const GxTitleTexAnim gx_title_sprite_frames[46] = {
    { 256, 256, 0, 0, 0, 0, 256, 256, 0, 0 },
    { 256, 256, 0, 0, 0, 0, 256, 256, 1, 0 },
    { 256, 256, 0, 0, 0, 0, 256, 256, 2, 0 },
    { 256, 256, 0, 0, 0, 0, 256, 256, 3, 0 },
    { 128, 128, 0, 0, 0, 0, 256, 256, 4, 0 },
    { 128, 128, 0, 0, 0, 0, 256, 256, 5, 0 },
    { 128, 128, 0, 0, 0, 0, 256, 256, 6, 0 },
    { 128, 128, 0, 0, 0, 0, 256, 256, 7, 0 },
    { 256, 96, 0, 0, 0, 0, 255, 95, 8, 0 },
    { 256, 160, 0, 0, 0, 96, 255, 255, 8, 0 },
    { 256, 32, 0, 0, 0, 0, 255, 31, 0, 0 },
    { 256, 32, 0, 0, 0, 32, 255, 63, 0, 0 },
    { 256, 32, 0, 0, 0, 64, 255, 95, 0, 0 },
    { 256, 32, 0, 0, 0, 96, 255, 127, 0, 0 },
    { 256, 32, 0, 0, 0, 128, 255, 159, 0, 0 },
    { 16, 18, 0, 0, 0, 224, 15, 241, 0, 0 },
    { 16, 18, 0, 0, 0, 224, 15, 241, 0, 0 },
    { 16, 18, 0, 0, 0, 224, 15, 241, 0, 0 },
    { 16, 18, 0, 0, 0, 224, 15, 241, 0, 0 },
    { 16, 18, 0, 0, 16, 224, 31, 241, 0, 0 },
    { 16, 18, 0, 0, 16, 224, 31, 241, 0, 0 },
    { 16, 18, 0, 0, 16, 224, 31, 241, 0, 0 },
    { 16, 18, 0, 0, 16, 224, 31, 241, 0, 0 },
    { 16, 18, 0, 0, 32, 224, 47, 241, 0, 0 },
    { 16, 18, 0, 0, 32, 224, 47, 241, 0, 0 },
    { 16, 18, 0, 0, 32, 224, 47, 241, 0, 0 },
    { 16, 18, 0, 0, 32, 224, 47, 241, 0, 0 },
    { 16, 18, 0, 0, 49, 224, 64, 241, 0, 0 },
    { 16, 18, 0, 0, 49, 224, 64, 241, 0, 0 },
    { 16, 18, 0, 0, 49, 224, 64, 241, 0, 0 },
    { 16, 18, 0, 0, 49, 224, 64, 241, 0, 0 },
    { 16, 18, 0, 0, 65, 224, 80, 241, 0, 0 },
    { 16, 18, 0, 0, 65, 224, 80, 241, 0, 0 },
    { 16, 18, 0, 0, 65, 224, 80, 241, 0, 0 },
    { 16, 18, 0, 0, 65, 224, 80, 241, 0, 0 },
    { 16, 18, 0, 0, 81, 224, 96, 241, 0, 0 },
    { 16, 18, 0, 0, 81, 224, 96, 241, 0, 0 },
    { 16, 18, 0, 0, 81, 224, 96, 241, 0, 0 },
    { 16, 18, 0, 0, 81, 224, 96, 241, 0, 0 },
    { 128, 24, 0, 0, 0, 128, 127, 151, 0, 0 },
    { 16, 18, 0, 0, 128, 32, 144, 50, 0, 0 },
    { 16, 18, 0, 0, 144, 32, 160, 50, 0, 0 },
    { 16, 18, 0, 0, 160, 32, 176, 50, 0, 0 },
    { 16, 18, 0, 0, 49, 224, 55, 242, 0, 0 },
    { 16, 18, 0, 0, 55, 224, 71, 242, 0, 0 },
    { 16, 18, 0, 0, 87, 224, 103, 242, 0, 0 },
};

static const GxTitleSprite gx_title_lobby_records[46] = {
    { 0.0f, -16.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 0.0f, 240.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 256.0f, -16.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 256.0f, 240.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 512.0f, -16.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 512.0f, 112.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 512.0f, 240.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 512.0f, 368.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 96.0f, 172.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 352.0f, 172.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 193.0f, 338.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 193.0f, 300.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 193.0f, 332.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 193.0f, 364.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 193.0f, 396.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 192.0f, 308.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 192.0f, 340.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 192.0f, 372.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 192.0f, 404.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 208.0f, 308.0f, 0.0f, 14.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 208.0f, 340.0f, 0.0f, 14.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 208.0f, 372.0f, 0.0f, 14.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 208.0f, 404.0f, 0.0f, 14.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 432.0f, 308.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 432.0f, 340.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 432.0f, 372.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 432.0f, 404.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 192.0f, 308.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 192.0f, 340.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 192.0f, 372.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 192.0f, 404.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 208.0f, 308.0f, 0.0f, 14.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 208.0f, 340.0f, 0.0f, 14.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 208.0f, 372.0f, 0.0f, 14.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 208.0f, 404.0f, 0.0f, 14.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 432.0f, 308.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 432.0f, 340.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 432.0f, 372.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 432.0f, 404.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 259.0f, 415.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 208.0f, 418.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 224.0f, 418.0f, 0.0f, 12.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 416.0f, 418.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 192.0f, 418.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 208.0f, 418.0f, 0.0f, 12.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
    { 432.0f, 418.0f, 0.0f, 1.0f, 1.0f, 0 },   /* &title_texture_list, title_sprite_frames */
};

static const char *const gx_title_texture_filenames[5] = {
    "Title",
    "Title_eng",
    "Title_eng",
    "Title_eng",
    "Title_eng",
};

static const GxTitleBgTile gx_title_bg_tiles[8] = {
    { 0x200, 0x180, 0x80, 0x80, 7 },
    { 0x200, 0x100, 0x80, 0x80, 6 },
    { 0x200, 0x80, 0x80, 0x80, 5 },
    { 0x200, 0x0, 0x80, 0x80, 4 },
    { 0x0, 0x100, 0x100, 0x100, 1 },
    { 0x0, 0x0, 0x100, 0x100, 0 },
    { 0x100, 0x100, 0x100, 0x100, 3 },
    { 0x100, 0x0, 0x100, 0x100, 2 },
};

/* SG-1 verification pins — fnv1a64 over the canonical LE streams, computed
 * from the sed extractions INDEPENDENTLY of the typing above (python mirror,
 * 2026-12-05 same-turn; recipe in the header comment). */
#define GX_TITLE_FNV_TEX    0x31d969012f360d45ull
#define GX_TITLE_FNV_ANIM   0x64397b83bd92ebbcull
#define GX_TITLE_FNV_SPRITE 0x47a894291502c889ull
#define GX_TITLE_FNV_FILES  0xfcffb7c352de5255ull
#define GX_TITLE_FNV_TILES  0xada3706fa4e5d421ull

/* ---------------- sin/cos mirror (era formula; gjSystem.c:234-250) -------- */
#define GX_TITLE_ANGLE_WRAP 0xFFFF
#define GX_TITLE_DEGREES_TO_ANGLE (65536.0f / 360.0f)

typedef struct { f32 sin, cos; } GxTitleSinCos;
extern GxTitleSinCos gx_title_sin_cos_table[0x10000];
void gx_title_init_sin_cos_table(void);   /* era init_sin_cos_table re-run */
static inline f32 gx_title_sin(s32 angle) {
    return gx_title_sin_cos_table[angle & GX_TITLE_ANGLE_WRAP].sin;
}
static inline f32 gx_title_cos(s32 angle) {
    return gx_title_sin_cos_table[angle & GX_TITLE_ANGLE_WRAP].cos;
}

/* era wave leg (TTitleMenu.cpp tip :55-56, DEGREES_TO_ANGLE spell-out):
 *   wave = 1.0f + sin_table_lookup((s32)(DEGREES_TO_ANGLE * ((f32)((frame % 120) * 3))));
 *   color.a = (f32)(wave / 2.0f);
 * SG-3 truth: byte(f) = (s32)(255.0f * color.a). Strict f32 sequence, no
 * double rounding shortcuts — 64989 @f=119 (not 64990) is the truncation law. */
static inline s32 gx_title_color0_byte(s32 frame) {
    f32 wave = 1.0f + gx_title_sin((s32)(GX_TITLE_DEGREES_TO_ANGLE * ((f32)((frame % 120) * 3))));
    f32 a = (f32)(wave / 2.0f);
    return (s32)(255.0f * a);
}

/* ---------------- SG-2 concrete PRESS START LIST-B ------------------------ *
 * 0xA law (sheet §2): pos (193,338), cell title_sprite_frames[10] =
 * {256,32,...,255,31} -> screen quad (193,338)-(449,370), uv (0,0)-(255/256,
 * 31/256), texid 0 = f256_ad, wire z = era-baked -10.0f = 0xC1200000.
 * AA byte is the era wave byte (GX_TITLE_PS_AA below: typed concrete uses the
 * f=30 crest 255; the driver re-builds per-frame words with the live byte).
 * term + 6 zero pad -> 32 words total (GX_MENU_LISTB_WORDS regime, FIX-2). */
#define GX_MENU_LISTB_WORDS_H 32u
#ifndef GX_MENU_LISTB_WORDS
#define GX_MENU_LISTB_WORDS 32u
#endif

static __attribute__((aligned(32)))
const u32 gx_title_list_b_press_start[GX_MENU_LISTB_WORDS] = {
    (0x84u << 24) | (4u << 8),                                        /* 0x84000400 */
    GX_TITLE_W(0x43410000), GX_TITLE_W(0x43A90000), GX_TITLE_W(0xC1200000), 0xFFFFFFFFu,
    GX_TITLE_W(0x00000000), GX_TITLE_W(0x00000000),                   /* (193,338) uv(0,0) */
    GX_TITLE_W(0x43410000), GX_TITLE_W(0x43B90000), GX_TITLE_W(0xC1200000), 0xFFFFFFFFu,
    GX_TITLE_W(0x00000000), GX_TITLE_W(0x3DF80000),                   /* (193,370) uv(0,31/256) */
    GX_TITLE_W(0x43E08000), GX_TITLE_W(0x43B90000), GX_TITLE_W(0xC1200000), 0xFFFFFFFFu,
    GX_TITLE_W(0x3F7F0000), GX_TITLE_W(0x3DF80000),                   /* (449,370) uv(255/256,31/256) */
    GX_TITLE_W(0x43E08000), GX_TITLE_W(0x43A90000), GX_TITLE_W(0xC1200000), 0xFFFFFFFFu,
    GX_TITLE_W(0x3F7F0000), GX_TITLE_W(0x00000000),                   /* (449,338) uv(255/256,0) */
    0x00000000u,                                                      /* terminator */
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, /* pad 6 */
};

/* SG-2 builder twin (params per gx_menu_build_list_b :93-109 law: 1 cmd +
 * POS->CLR->TEX 6-word verts, corner order (gx,gy)(gx,gy+gh)(gx+gw,gy+gh)
 * (gx+gw,gy), term + while-pad to 32). Emits words bit-identical to the
 * concrete array above for (193,338,256,32) with the live AA byte. */
static inline void gx_title_build_press_start(u32 *d, u32 C_INK) {
    u32 n = 0;
    u32 zb = GX_TITLE_W(0xC1200000);
    d[n++] = (0x84u << 24) | (4u << 8);
    const f32 gxs[4] = { 193.0f, 193.0f, 449.0f, 449.0f };
    const f32 gys[4] = { 338.0f, 370.0f, 370.0f, 338.0f };
    const f32 uvs[4][2] = { { 0.0f, 0.0f }, { 0.0f, 31.0f / 256.0f },
                            { 255.0f / 256.0f, 31.0f / 256.0f }, { 255.0f / 256.0f, 0.0f } };
    for (int i = 0; i < 4; i++) {
        u32 xx, yy; memcpy(&xx, &gxs[i], 4); memcpy(&yy, &gys[i], 4);
        u32 su, tv; memcpy(&su, &uvs[i][0], 4); memcpy(&tv, &uvs[i][1], 4);
        d[n++] = GX_TITLE_W(xx); d[n++] = GX_TITLE_W(yy); d[n++] = zb; d[n++] = C_INK;
        d[n++] = GX_TITLE_W(su); d[n++] = GX_TITLE_W(tv);
    }
    d[n++] = 0x00000000u;
    while (n < GX_MENU_LISTB_WORDS) d[n++] = 0x00000000u;
}

/* ---------------- B2/B3 rotated-quad builders (t4b §1.2/§2 word-level) ----
 * B2 math VERBATIM (sheet §2): pure f32, no format/a3 dependency, radius
 * scaled mirror lookups. B3 = word emission with X1 deviation (coords FINAL
 * screen space, 3rd word era-baked z, CLR raw), quad-only wire (the
 * gx_menu_dl.h:6-8 fan/quad-only law), term + pad to 32.
 * NO ring emission in the T4 synth subset (stop-9): these builders ride as
 * builder+memcmp legs only (H-E); ring/pulse/blend/banner GATED. */
static inline void gx_title_rotate_quad(f32 *q, f32 c0, f32 c1, s32 angle, f32 radius) {
    f32 sin_r = radius * gx_title_sin(angle);
    f32 cos_r = radius * gx_title_cos(angle);
    q[0] = 0.5f * (sin_r - cos_r) + c0;          /* x  */
    q[1] = -((0.5f * (sin_r + cos_r)) - c1);     /* y  */
    q[2] = -10.0f;                               /* era-baked z (wire 0xC1200000) */
    q[3] = cos_r;  q[4] = sin_r;                 /* b edge */
    q[5] = -sin_r; q[6] = cos_r;                 /* c edge */
}

static inline void gx_title_build_rotated_list_b(u32 *d, const f32 *q, u32 CLR) {
    u32 zbits; memcpy(&zbits, &q[2], 4);
    u32 zb = GX_TITLE_W(zbits);                  /* era-baked z, W() data law */
    u32 n = 0;
    d[n++] = (0x84u << 24) | (4u << 8);
    const f32 cx[4] = { q[0], q[0] + q[3], q[0] + q[3] + q[5], q[0] + q[5] };
    const f32 cy[4] = { q[1], q[1] + q[4], q[1] + q[4] + q[6], q[1] + q[6] };
    const f32 uv[4][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
    for (int i = 0; i < 4; i++) {
        u32 xx, yy, su, tv;
        memcpy(&xx, &cx[i], 4); memcpy(&yy, &cy[i], 4);
        memcpy(&su, &uv[i][0], 4); memcpy(&tv, &uv[i][1], 4);
        d[n++] = GX_TITLE_W(xx); d[n++] = GX_TITLE_W(yy); d[n++] = zb; d[n++] = CLR;
        d[n++] = GX_TITLE_W(su); d[n++] = GX_TITLE_W(tv);
    }
    d[n++] = 0x00000000u;
    while (n < GX_MENU_LISTB_WORDS) d[n++] = 0x00000000u;
}

#endif /* GX_TITLE_DL_H */
