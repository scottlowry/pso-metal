/* P3-R-A — menu-chrome DL word tables (docs/p3-rachrome-1.md §3).
 *
 * Placeholder-parameterized builders (§3a/§3b) + the sheet's fully-concrete
 * worked-example arrays (§3c, word-select page 640x480 era 4:3). All words
 * BE32, era-FIFO byte-true. Authoring laws honored here (sheet §2):
 *  - fan (0xA4) + quad (0x84) vertex descriptors ONLY — never a 0x98-family
 *    cmd byte (swallowed as CLRPOS flush before the vdesc switch,
 *    gx_dl.c:237-241; gate asserts clrpos_flushes == 0).
 *  - X1 deviation (sheet §1e): XF-free host replay (gx_dl.c:19-20) carries
 *    FINAL screen coords in x/y; z stays era-baked (-10.0f = 0xC1200000),
 *    inert 3rd word.
 *  - LIST-A rides TEX0-off (4 w/v, decoder supplies uv=(0,0), gx_dl.c:177)
 *    with a 1x1 white PASSCLR substitute bind; LIST-B rides TEX0-on (6 w/v,
 *    POS->CLR->TEX order per TWindowSubStatusDisp:50-62).
 * Pad counts: LIST-A 82 content + 6 zeros = 88 words = 352 B; LIST-B
 * 25 content + 7 zeros = 32 words = 128 B (sheet §3c size law: 32B multiple;
 * walk returns at the first zero word, gx_dl.c:223).
 */
#ifndef GX_MENU_DL_H
#define GX_MENU_DL_H

#include "gx_dl.h"
#include "gx_logo_clut.h"        /* P3-R-b: gxh_tlut_rgba8 for the CI4 expand   */
#include <string.h>

/* F(v) = BE32 IEEE754 of f32 v (sheet §3 helper) */
static inline u32 gx_menu_f32w(f32 v) {
    u32 u; memcpy(&u, &v, 4); return __builtin_bswap32(u);
}

/* Sheet-notation word -> host u32. The decoder byte-swaps DATA words on
 * read (pos/uv via get_f32, clr via be at gx_dl.c:179) but CMD words raw
 * (gx_dl.c:222, gx_dl_begin gx_dl.c:100-103). Convention (identical to
 * gx_dl_driver.c PATH B: bew_f32 swap + dl_put(WANT()) raw):
 *  - f32 words (coords, z, uv) enter the host list byte-swapped -> W().
 *  - color words enter RAW in sheet 0xAARRGGBB notation: decoder's be()
 *    restores the numeric, then unpacks R from the MSB (gx_dl.c:150-153).
 * Command words (0xA4000400, 0x84001000, 0x84000400) stay raw. */
#define GX_MENU_W(be32) __builtin_bswap32(be32)

#define GX_MENU_LISTA_WORDS 88u   /* 352 B: fan 17 + quad 65 + pad 6 */
#define GX_MENU_LISTB_WORDS 32u   /* 128 B: header 1 + 4x6 + pad 7   */
/* P3-R-b (docs/p3-rb-text-1.md §2): string LIST-B — 1 cmd + 6*4N content
 * words + terminator, padded to a 32 B multiple. N=5 ("PSO EP"): 121 + 1
 * term + 6 pad = 128 words = 512 B. nverts field is 16-bit: strings up to
 * 4096 glyphs ride one list (loud cap: split at 256 verts, R-b pins 5). */
#define GX_MENU_LISTBS_WORDS 128u
/* P3-R-c (docs/p3-rc-slice-1.md §1c): chrome LIST-C = 1 cmd + 64 verts x 6 w
 * = 385 + 1 term + 6 pad = 392 words (1568 B, 49 x 32B); interior LIST-D =
 * 1 + 16 verts x 6 + 1 + 6 = 104 words (416 B, 13 x 32B). */
#define GX_MENU_LISTC_WORDS 392u
#define GX_MENU_LISTD_WORDS 104u

/* §3a LIST-A: interior era fan (draw_viewport_fill shape, 4 verts x 4 words)
 * + ONE QUADS vertex descriptor, 4 bands x 4 verts x 4 words, band corner
 * order (x0,y0)(x0,y1)(x1,y1)(x1,y0) per TWindowSubStatusDisp:49-62.
 * X0,Y0,X1,Y1 = window rect (screen px, y-down); CAP = border cap px;
 * ZB = era-baked z word; C_FILL/C_CAP = BE RGBA words (R MSB). */
static inline void gx_menu_build_list_a(u32 *d, f32 X0, f32 Y0, f32 X1, f32 Y1,
                                        f32 CAP, u32 ZB, u32 C_FILL, u32 C_CAP) {
    u32 zb = GX_MENU_W(ZB);
    u32 cf = C_FILL, cc = C_CAP;   /* color words raw — see W() note above */
    u32 n = 0;
    d[n++] = (GX_DL_TRI_FAN  | GX_VT_FMT4) << 24 | (4u << 8);   /* 0xA4000400 */
    d[n++] = gx_menu_f32w(X0 + CAP); d[n++] = gx_menu_f32w(Y0 + CAP); d[n++] = zb; d[n++] = cf;
    d[n++] = gx_menu_f32w(X1 - CAP); d[n++] = gx_menu_f32w(Y0 + CAP); d[n++] = zb; d[n++] = cf;
    d[n++] = gx_menu_f32w(X1 - CAP); d[n++] = gx_menu_f32w(Y1 - CAP); d[n++] = zb; d[n++] = cf;
    d[n++] = gx_menu_f32w(X0 + CAP); d[n++] = gx_menu_f32w(Y1 - CAP); d[n++] = zb; d[n++] = cf;
    d[n++] = (GX_DL_QUADS    | GX_VT_FMT4) << 24 | (16u << 8);  /* 0x84001000 */
    /* top band */
    d[n++] = gx_menu_f32w(X0);         d[n++] = gx_menu_f32w(Y0);         d[n++] = zb; d[n++] = cc;
    d[n++] = gx_menu_f32w(X0);         d[n++] = gx_menu_f32w(Y0 + CAP);   d[n++] = zb; d[n++] = cc;
    d[n++] = gx_menu_f32w(X1);         d[n++] = gx_menu_f32w(Y0 + CAP);   d[n++] = zb; d[n++] = cc;
    d[n++] = gx_menu_f32w(X1);         d[n++] = gx_menu_f32w(Y0);         d[n++] = zb; d[n++] = cc;
    /* bottom band */
    d[n++] = gx_menu_f32w(X0);         d[n++] = gx_menu_f32w(Y1 - CAP);   d[n++] = zb; d[n++] = cc;
    d[n++] = gx_menu_f32w(X0);         d[n++] = gx_menu_f32w(Y1);         d[n++] = zb; d[n++] = cc;
    d[n++] = gx_menu_f32w(X1);         d[n++] = gx_menu_f32w(Y1);         d[n++] = zb; d[n++] = cc;
    d[n++] = gx_menu_f32w(X1);         d[n++] = gx_menu_f32w(Y1 - CAP);   d[n++] = zb; d[n++] = cc;
    /* left band */
    d[n++] = gx_menu_f32w(X0);         d[n++] = gx_menu_f32w(Y0 + CAP);   d[n++] = zb; d[n++] = cc;
    d[n++] = gx_menu_f32w(X0);         d[n++] = gx_menu_f32w(Y1 - CAP);   d[n++] = zb; d[n++] = cc;
    d[n++] = gx_menu_f32w(X0 + CAP);   d[n++] = gx_menu_f32w(Y1 - CAP);   d[n++] = zb; d[n++] = cc;
    d[n++] = gx_menu_f32w(X0 + CAP);   d[n++] = gx_menu_f32w(Y0 + CAP);   d[n++] = zb; d[n++] = cc;
    /* right band */
    d[n++] = gx_menu_f32w(X1 - CAP);   d[n++] = gx_menu_f32w(Y0 + CAP);   d[n++] = zb; d[n++] = cc;
    d[n++] = gx_menu_f32w(X1 - CAP);   d[n++] = gx_menu_f32w(Y1 - CAP);   d[n++] = zb; d[n++] = cc;
    d[n++] = gx_menu_f32w(X1);         d[n++] = gx_menu_f32w(Y1 - CAP);   d[n++] = zb; d[n++] = cc;
    d[n++] = gx_menu_f32w(X1);         d[n++] = gx_menu_f32w(Y0 + CAP);   d[n++] = zb; d[n++] = cc;
    d[n++] = 0x00000000u;                                        /* terminator */
    while (n < GX_MENU_LISTA_WORDS) d[n++] = 0x00000000u;        /* pad to 352 B */
}

/* §3b LIST-B: one glyph quad (TEX0 fmt4 leg, CI8 bank bound), 6 words/vertex,
 * order POS->CLR->TEX (TWindowSubStatusDisp:50-62). uv law = texel/256
 * (window_dd_texel_scale, TWindowDD.cpp:11). Corner order per sheet:
 * (gx,gy)(gx,gy+gh)(gx+gw,gy+gh)(gx+gw,gy). */
static inline void gx_menu_build_list_b(u32 *d, f32 gx, f32 gy, f32 gw, f32 gh,
                                        f32 s0, f32 t0, f32 s1, f32 t1,
                                        u32 C_INK, u32 ZB) {
    u32 zb = GX_MENU_W(ZB), ci = C_INK;   /* color word raw — W() note */
    u32 n = 0;
    d[n++] = (GX_DL_QUADS | GX_VT_FMT4) << 24 | (4u << 8);       /* 0x84000400 */
    d[n++] = gx_menu_f32w(gx);      d[n++] = gx_menu_f32w(gy);      d[n++] = zb; d[n++] = ci;
    d[n++] = gx_menu_f32w(s0);      d[n++] = gx_menu_f32w(t0);
    d[n++] = gx_menu_f32w(gx);      d[n++] = gx_menu_f32w(gy + gh); d[n++] = zb; d[n++] = ci;
    d[n++] = gx_menu_f32w(s0);      d[n++] = gx_menu_f32w(t1);
    d[n++] = gx_menu_f32w(gx + gw); d[n++] = gx_menu_f32w(gy + gh); d[n++] = zb; d[n++] = ci;
    d[n++] = gx_menu_f32w(s1);      d[n++] = gx_menu_f32w(t1);
    d[n++] = gx_menu_f32w(gx + gw); d[n++] = gx_menu_f32w(gy);      d[n++] = zb; d[n++] = ci;
    d[n++] = gx_menu_f32w(s1);      d[n++] = gx_menu_f32w(t0);
    d[n++] = 0x00000000u;
    while (n < GX_MENU_LISTB_WORDS) d[n++] = 0x00000000u;        /* pad to 128 B */
}

/* ---- §3c fully-concrete worked example (word-select page, 640x480 era 4:3)
 * rect (50,310)-(290,430), CAP=16, ZB=0xC1200000 (-10.0f),
 * C_FILL=0xFF000000 / C_CAP=0xFFFFFFFF (TWindowDD.cpp:75-76), C_INK=0xFFFFFFFF.
 * Glyph cell 12x18 at (54,314), uv box (8,8)->(20,26) of a 256^2 CI8 page. */
#define GX_MENU_A_X0 50.0f
#define GX_MENU_A_Y0 310.0f
#define GX_MENU_A_X1 290.0f
#define GX_MENU_A_Y1 430.0f
#define GX_MENU_A_CAP 16.0f
#define GX_MENU_ZB    0xC1200000u        /* f32 -10.0f, era-baked depth word */
#define GX_MENU_C_FILL 0xFF000000u
#define GX_MENU_C_CAP  0xFFFFFFFFu
#define GX_MENU_C_INK  0xFFFFFFFFu

/* §3c words verbatim in sheet BE32 notation; GX_MENU_W applies the host
 * data-word convention (cmd words raw). */
__attribute__((aligned(32)))
static const u32 gx_menu_list_a[GX_MENU_LISTA_WORDS] = {
    0xA4000400u,
    GX_MENU_W(0x42840000u),GX_MENU_W(0x43A30000u),GX_MENU_W(0xC1200000u),0xFF000000u,   /* interior v0 (66,326) */
    GX_MENU_W(0x43890000u),GX_MENU_W(0x43A30000u),GX_MENU_W(0xC1200000u),0xFF000000u,   /* v1 (274,326)         */
    GX_MENU_W(0x43890000u),GX_MENU_W(0x43CF0000u),GX_MENU_W(0xC1200000u),0xFF000000u,   /* v2 (274,414)         */
    GX_MENU_W(0x42840000u),GX_MENU_W(0x43CF0000u),GX_MENU_W(0xC1200000u),0xFF000000u,   /* v3 (66,414)          */
    0x84001000u,
    GX_MENU_W(0x42480000u),GX_MENU_W(0x439B0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,   /* top    (50,310)      */
    GX_MENU_W(0x42480000u),GX_MENU_W(0x43A30000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,
    GX_MENU_W(0x43910000u),GX_MENU_W(0x43A30000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,
    GX_MENU_W(0x43910000u),GX_MENU_W(0x439B0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,
    GX_MENU_W(0x42480000u),GX_MENU_W(0x43CF0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,   /* bottom (50,414)      */
    GX_MENU_W(0x42480000u),GX_MENU_W(0x43D70000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,
    GX_MENU_W(0x43910000u),GX_MENU_W(0x43D70000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,
    GX_MENU_W(0x43910000u),GX_MENU_W(0x43CF0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,
    GX_MENU_W(0x42480000u),GX_MENU_W(0x43A30000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,   /* left   (50,326)      */
    GX_MENU_W(0x42480000u),GX_MENU_W(0x43CF0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,
    GX_MENU_W(0x42840000u),GX_MENU_W(0x43CF0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,
    GX_MENU_W(0x42840000u),GX_MENU_W(0x43A30000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,
    GX_MENU_W(0x43890000u),GX_MENU_W(0x43A30000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,   /* right  (274,326)     */
    GX_MENU_W(0x43890000u),GX_MENU_W(0x43CF0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,
    GX_MENU_W(0x43910000u),GX_MENU_W(0x43CF0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,
    GX_MENU_W(0x43910000u),GX_MENU_W(0x43A30000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,
    0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,
};

__attribute__((aligned(32)))
static const u32 gx_menu_list_b[GX_MENU_LISTB_WORDS] = {
    0x84000400u,
    GX_MENU_W(0x42580000u),GX_MENU_W(0x439D0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3D000000u),GX_MENU_W(0x3D000000u),  /* (54,314) uv(8,8)  */
    GX_MENU_W(0x42580000u),GX_MENU_W(0x43A60000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3D000000u),GX_MENU_W(0x3DD00000u),  /* (54,332) uv(8,26) */
    GX_MENU_W(0x42840000u),GX_MENU_W(0x43A60000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3DA00000u),GX_MENU_W(0x3DD00000u),  /* (66,332) uv(20,26)*/
    GX_MENU_W(0x42840000u),GX_MENU_W(0x439D0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3DA00000u),GX_MENU_W(0x3D000000u),  /* (66,314) uv(20,8) */
    0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,
};

/* =====================================================================
 * P3-R-b (docs/p3-rb-text-1.md): REAL menu-font text line.
 *
 * String LIST-B generalization: per-glyph six-word quads (POS->CLR->TEX,
 * R-a §3b corner order (x0,y0)(x0,y1)(x1,y1)(x1,y0)) from the advance law.
 * Emission per §2: x1 = x0 + adv, y1 = y0 + 18, u0 = slotx/256,
 * u1 = u0 + adv/256, v0 = sloty/256, v1 = v0 + 0.0703125 (= 18/256).
 * z-word era DEPTH LAW: text rides draw_textured_quad_at_depth(q, 0.5f)
 * (TWindowSubStatusDisp.cpp:45) -> z = -1/0.5 = -2.0f = 0xC0000000 —
 * NOT R-a chrome's -10.0f.
 * ===================================================================== */

/* "PSO EP" pinned law (§2): origin (70,330); walk 70->81(P,11)->92(S,11)
 * ->105(O,13)->+9=114->125(E,11)->136(P,11) = era-true total advance 66.
 * Slots pg0 row0 (RB-D3 sequential placement, f5_reset grid law). */
#define GX_MENU_RB_GY      330.0f
#define GX_MENU_RB_ZB      0xC0000000u     /* f32 -2.0f era text depth   */
#define GX_MENU_RB_H       18.0f           /* glyph cell height px       */
#define GX_MENU_RB_SPACE   9u              /* space leg: cursor += 9     */
#define GX_MENU_RB_ADVP    11u
#define GX_MENU_RB_ADVS    11u
#define GX_MENU_RB_ADVO    13u
#define GX_MENU_RB_ADVE    11u
#define GX_MENU_RB_SLXP    0u              /* slot x: P(0) S(20) O(40) E(60) */
#define GX_MENU_RB_SLXS    20u
#define GX_MENU_RB_SLXO    40u
#define GX_MENU_RB_SLXE    60u

typedef struct { f32 x0; u8 adv; u16 slotx; u16 sloty; } GxMenuGlyph;
   /* caller walks: x0 cursor += adv; space leg = cursor += 9, no entry */

/* §2 builder: returns word count incl. terminator; caller pads to 32 B
 * multiple. cmd = (0x80|4)<<24 | (4n)<<8 (QUADS fmt4, never 0x98-family). */
static inline u32 gx_menu_build_list_b_str(u32 *d, f32 gy, u32 ZB, u32 CI,
                                           const GxMenuGlyph *g, u32 n) {
    u32 zb = GX_MENU_W(ZB), ci = CI;   /* color word raw — W() note above */
    u32 w = 0;
    d[w++] = (GX_DL_QUADS | GX_VT_FMT4) << 24 | ((4u * n) << 8);
    for (u32 i = 0; i < n; i++) {
        f32 x0 = g[i].x0, x1 = x0 + (f32)g[i].adv;
        f32 y1 = gy + GX_MENU_RB_H;
        f32 u0 = (f32)g[i].slotx / 256.0f, u1 = u0 + (f32)g[i].adv / 256.0f;
        f32 v0 = (f32)g[i].sloty / 256.0f, v1 = v0 + 0.0703125f;
        d[w++] = gx_menu_f32w(x0); d[w++] = gx_menu_f32w(gy);  d[w++] = zb; d[w++] = ci;
        d[w++] = gx_menu_f32w(u0); d[w++] = gx_menu_f32w(v0);
        d[w++] = gx_menu_f32w(x0); d[w++] = gx_menu_f32w(y1);  d[w++] = zb; d[w++] = ci;
        d[w++] = gx_menu_f32w(u0); d[w++] = gx_menu_f32w(v1);
        d[w++] = gx_menu_f32w(x1); d[w++] = gx_menu_f32w(y1);  d[w++] = zb; d[w++] = ci;
        d[w++] = gx_menu_f32w(u1); d[w++] = gx_menu_f32w(v1);
        d[w++] = gx_menu_f32w(x1); d[w++] = gx_menu_f32w(gy);  d[w++] = zb; d[w++] = ci;
        d[w++] = gx_menu_f32w(u1); d[w++] = gx_menu_f32w(v0);
    }
    d[w++] = 0x00000000u;
    while (w < GX_MENU_LISTBS_WORDS) d[w++] = 0x00000000u;   /* pad to 512 B */
    return w;
}

/* CI4 TI8x8 expand: shape-twin of the landed gxh_pal8_clut_expand_ti8x4
 * (gx_logo_clut.h:134, anchor-audit corrected lines). 32 B/tile; per-texel
 * byte fetch + nibble select = RB-D1 (left texel = HIGH nibble, standard
 * GC CI4; the F2 pack law at font_test.cpp:187 writes the nibble fields in
 * this pairing — wrong order trips T1/T2/T5 per sheet §4). TLUT lookup via
 * the landed gxh_tlut_rgba8 (fmt 2 = RGB5A3, BE u16 read). */
static inline void gxh_ci4_expand_ti8x8(const void *lut, unsigned fmt,
                                        const unsigned char *page,
                                        unsigned char *rgba8,
                                        unsigned w, unsigned h) {
    for (unsigned y = 0; y < h; y++)
        for (unsigned x = 0; x < w; x++) {
            size_t src = (size_t)32 * ((x >> 3) + (w >> 3) * (y >> 3))
                       + (size_t)4 * (y & 7) + ((x >> 1) & 3);
            unsigned char b = page[src];
            unsigned idx = (x & 1) ? (b & 0xFu) : (b >> 4);
            gxh_tlut_rgba8(lut, fmt, (unsigned char)idx,
                           rgba8 + ((size_t)y * w + x) * 4);
        }
}

/* §2 concrete "PSO EP" array (BE32 sheet notation, 128 words / 512 B;
 * GX_MENU_W on data words, color words raw, cmd raw — R-a §3c law).
 * Two-source gate: gx_menu_build_list_b_str(g_pso_ep,...) == this, memcmp. */
__attribute__((aligned(32)))
static const u32 gx_menu_list_b_str[GX_MENU_LISTBS_WORDS] = {
    0x84001400u,GX_MENU_W(0x428C0000u),GX_MENU_W(0x43A50000u),GX_MENU_W(0xC0000000u),
    0xFFFFFFFFu,GX_MENU_W(0x00000000u),GX_MENU_W(0x00000000u),GX_MENU_W(0x428C0000u),
    GX_MENU_W(0x43AE0000u),GX_MENU_W(0xC0000000u),0xFFFFFFFFu,GX_MENU_W(0x00000000u),
    GX_MENU_W(0x3D900000u),GX_MENU_W(0x42A20000u),GX_MENU_W(0x43AE0000u),GX_MENU_W(0xC0000000u),
    0xFFFFFFFFu,GX_MENU_W(0x3D300000u),GX_MENU_W(0x3D900000u),GX_MENU_W(0x42A20000u),
    GX_MENU_W(0x43A50000u),GX_MENU_W(0xC0000000u),0xFFFFFFFFu,GX_MENU_W(0x3D300000u),
    GX_MENU_W(0x00000000u),GX_MENU_W(0x42A20000u),GX_MENU_W(0x43A50000u),GX_MENU_W(0xC0000000u),
    0xFFFFFFFFu,GX_MENU_W(0x3DA00000u),GX_MENU_W(0x00000000u),GX_MENU_W(0x42A20000u),
    GX_MENU_W(0x43AE0000u),GX_MENU_W(0xC0000000u),0xFFFFFFFFu,GX_MENU_W(0x3DA00000u),
    GX_MENU_W(0x3D900000u),GX_MENU_W(0x42B80000u),GX_MENU_W(0x43AE0000u),GX_MENU_W(0xC0000000u),
    0xFFFFFFFFu,GX_MENU_W(0x3DF80000u),GX_MENU_W(0x3D900000u),GX_MENU_W(0x42B80000u),
    GX_MENU_W(0x43A50000u),GX_MENU_W(0xC0000000u),0xFFFFFFFFu,GX_MENU_W(0x3DF80000u),
    GX_MENU_W(0x00000000u),GX_MENU_W(0x42B80000u),GX_MENU_W(0x43A50000u),GX_MENU_W(0xC0000000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E200000u),GX_MENU_W(0x00000000u),GX_MENU_W(0x42B80000u),
    GX_MENU_W(0x43AE0000u),GX_MENU_W(0xC0000000u),0xFFFFFFFFu,GX_MENU_W(0x3E200000u),
    GX_MENU_W(0x3D900000u),GX_MENU_W(0x42D20000u),GX_MENU_W(0x43AE0000u),GX_MENU_W(0xC0000000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E540000u),GX_MENU_W(0x3D900000u),GX_MENU_W(0x42D20000u),
    GX_MENU_W(0x43A50000u),GX_MENU_W(0xC0000000u),0xFFFFFFFFu,GX_MENU_W(0x3E540000u),
    GX_MENU_W(0x00000000u),GX_MENU_W(0x42E40000u),GX_MENU_W(0x43A50000u),GX_MENU_W(0xC0000000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E700000u),GX_MENU_W(0x00000000u),GX_MENU_W(0x42E40000u),
    GX_MENU_W(0x43AE0000u),GX_MENU_W(0xC0000000u),0xFFFFFFFFu,GX_MENU_W(0x3E700000u),
    GX_MENU_W(0x3D900000u),GX_MENU_W(0x42FA0000u),GX_MENU_W(0x43AE0000u),GX_MENU_W(0xC0000000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E8E0000u),GX_MENU_W(0x3D900000u),GX_MENU_W(0x42FA0000u),
    GX_MENU_W(0x43A50000u),GX_MENU_W(0xC0000000u),0xFFFFFFFFu,GX_MENU_W(0x3E8E0000u),
    GX_MENU_W(0x00000000u),GX_MENU_W(0x42FA0000u),GX_MENU_W(0x43A50000u),GX_MENU_W(0xC0000000u),
    0xFFFFFFFFu,GX_MENU_W(0x00000000u),GX_MENU_W(0x00000000u),GX_MENU_W(0x42FA0000u),
    GX_MENU_W(0x43AE0000u),GX_MENU_W(0xC0000000u),0xFFFFFFFFu,GX_MENU_W(0x00000000u),
    GX_MENU_W(0x3D900000u),GX_MENU_W(0x43080000u),GX_MENU_W(0x43AE0000u),GX_MENU_W(0xC0000000u),
    0xFFFFFFFFu,GX_MENU_W(0x3D300000u),GX_MENU_W(0x3D900000u),GX_MENU_W(0x43080000u),
    GX_MENU_W(0x43A50000u),GX_MENU_W(0xC0000000u),0xFFFFFFFFu,GX_MENU_W(0x3D300000u),
    GX_MENU_W(0x00000000u),0x00000000u,
    0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,
};


/* ---- P3-R-c (docs/p3-rc-slice-1.md §1b/§1c): 9-slice chrome LIST-C +
 * interior slot-11 LIST-D — fully-concrete BE32 arrays, era emission order
 * (top group TL/TR/tile/tail -> bottom group -> middle-row L-cap/R-cap/tile/
 * tail -> degenerate zero-height row 2, TWindowBase.cpp:735-746 at fh=96).
 * Builder law (§1b, paste-not-retype): caps u=[0,w/256]/[(96-w)/256,96/256]
 * 1:1; edge/center bands TILED at 32 px u=[32/256,(32+min(rem,32))/256];
 * tail compresses rem px to rem/256; uv=0.125(32)/0.25(64)/0.375(96).
 * ZB 0xC1200000 (-10.0f, context->depth=0.1), tint ONE word 0xFFFFFFFF
 * (steady-state fully-open alpha substitute, rc-slice §2). Swap-in contract
 * (rc-slice §1d): word tables BYTE-IDENTICAL when f256_hyouji/b256_mainmenu
 * supply lands — only bind inputs change (R-c' lane, docs/p3-swapin-1 §4). */
__attribute__((aligned(32)))
static const u32 gx_rc_list_c[GX_MENU_LISTC_WORDS] = {
    0x84004000u,GX_MENU_W(0x42480000u),GX_MENU_W(0x439B0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x00000000u),GX_MENU_W(0x00000000u),GX_MENU_W(0x42480000u),
    GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x00000000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x42A40000u),GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E000000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x42A40000u),
    GX_MENU_W(0x439B0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E000000u),
    GX_MENU_W(0x00000000u),GX_MENU_W(0x43020000u),GX_MENU_W(0x439B0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E800000u),GX_MENU_W(0x00000000u),GX_MENU_W(0x43020000u),
    GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E800000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x43220000u),GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3EC00000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x43220000u),
    GX_MENU_W(0x439B0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3EC00000u),
    GX_MENU_W(0x00000000u),GX_MENU_W(0x42A40000u),GX_MENU_W(0x439B0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E000000u),GX_MENU_W(0x00000000u),GX_MENU_W(0x42A40000u),
    GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E000000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x42E40000u),GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E800000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x42E40000u),
    GX_MENU_W(0x439B0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E800000u),
    GX_MENU_W(0x00000000u),GX_MENU_W(0x42E40000u),GX_MENU_W(0x439B0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E000000u),GX_MENU_W(0x00000000u),GX_MENU_W(0x42E40000u),
    GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E000000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x43020000u),GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E400000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x43020000u),
    GX_MENU_W(0x439B0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E400000u),
    GX_MENU_W(0x00000000u),GX_MENU_W(0x42480000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x00000000u),GX_MENU_W(0x3E800000u),GX_MENU_W(0x42480000u),
    GX_MENU_W(0x43CB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x00000000u),
    GX_MENU_W(0x3EC00000u),GX_MENU_W(0x42A40000u),GX_MENU_W(0x43CB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E000000u),GX_MENU_W(0x3EC00000u),GX_MENU_W(0x42A40000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E000000u),
    GX_MENU_W(0x3E800000u),GX_MENU_W(0x43020000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E800000u),GX_MENU_W(0x3E800000u),GX_MENU_W(0x43020000u),
    GX_MENU_W(0x43CB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E800000u),
    GX_MENU_W(0x3EC00000u),GX_MENU_W(0x43220000u),GX_MENU_W(0x43CB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3EC00000u),GX_MENU_W(0x3EC00000u),GX_MENU_W(0x43220000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3EC00000u),
    GX_MENU_W(0x3E800000u),GX_MENU_W(0x42A40000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E000000u),GX_MENU_W(0x3E800000u),GX_MENU_W(0x42A40000u),
    GX_MENU_W(0x43CB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E000000u),
    GX_MENU_W(0x3EC00000u),GX_MENU_W(0x42E40000u),GX_MENU_W(0x43CB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E800000u),GX_MENU_W(0x3EC00000u),GX_MENU_W(0x42E40000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E800000u),
    GX_MENU_W(0x3E800000u),GX_MENU_W(0x42E40000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E000000u),GX_MENU_W(0x3E800000u),GX_MENU_W(0x42E40000u),
    GX_MENU_W(0x43CB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E000000u),
    GX_MENU_W(0x3EC00000u),GX_MENU_W(0x43020000u),GX_MENU_W(0x43CB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E400000u),GX_MENU_W(0x3EC00000u),GX_MENU_W(0x43020000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E400000u),
    GX_MENU_W(0x3E800000u),GX_MENU_W(0x42480000u),GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x00000000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x42480000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x00000000u),
    GX_MENU_W(0x3E800000u),GX_MENU_W(0x42A40000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E000000u),GX_MENU_W(0x3E800000u),GX_MENU_W(0x42A40000u),
    GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E000000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x43020000u),GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E800000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x43020000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E800000u),
    GX_MENU_W(0x3E800000u),GX_MENU_W(0x43220000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3EC00000u),GX_MENU_W(0x3E800000u),GX_MENU_W(0x43220000u),
    GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3EC00000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x42A40000u),GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E000000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x42A40000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E000000u),
    GX_MENU_W(0x3E800000u),GX_MENU_W(0x42E40000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E800000u),GX_MENU_W(0x3E800000u),GX_MENU_W(0x42E40000u),
    GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E800000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x42E40000u),GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E000000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x42E40000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E000000u),
    GX_MENU_W(0x3E800000u),GX_MENU_W(0x43020000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E400000u),GX_MENU_W(0x3E800000u),GX_MENU_W(0x43020000u),
    GX_MENU_W(0x43AB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E400000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x42480000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x00000000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x42480000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x00000000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x42A40000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E000000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x42A40000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E000000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x43020000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E800000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x43020000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E800000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x43220000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3EC00000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x43220000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3EC00000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x42A40000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E000000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x42A40000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E000000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x42E40000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E800000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x42E40000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E800000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x42E40000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E000000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x42E40000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E000000u),
    GX_MENU_W(0x3E000000u),GX_MENU_W(0x43020000u),GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3E400000u),GX_MENU_W(0x3E000000u),GX_MENU_W(0x43020000u),
    GX_MENU_W(0x43BB0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3E400000u),
    GX_MENU_W(0x3E000000u),0x00000000u,0x00000000u,0x00000000u,
    0x00000000u,0x00000000u,0x00000000u,0x00000000u,
};

__attribute__((aligned(32)))
static const u32 gx_rc_list_d[GX_MENU_LISTD_WORDS] = {
    0x84001000u,GX_MENU_W(0x42480000u),GX_MENU_W(0x439B0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3F660000u),GX_MENU_W(0x00000000u),GX_MENU_W(0x42480000u),
    GX_MENU_W(0x43A90000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3F660000u),
    GX_MENU_W(0x3DE00000u),GX_MENU_W(0x42880000u),GX_MENU_W(0x43A90000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3F780000u),GX_MENU_W(0x3DE00000u),GX_MENU_W(0x42880000u),
    GX_MENU_W(0x439B0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3F780000u),
    GX_MENU_W(0x00000000u),GX_MENU_W(0x42480000u),GX_MENU_W(0x43A90000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x00000000u),GX_MENU_W(0x3EA00000u),GX_MENU_W(0x42480000u),
    GX_MENU_W(0x43B48000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x00000000u),
    GX_MENU_W(0x3ECE0000u),GX_MENU_W(0x43220000u),GX_MENU_W(0x43B48000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3EE80000u),GX_MENU_W(0x3ECE0000u),GX_MENU_W(0x43220000u),
    GX_MENU_W(0x43A90000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3EE80000u),
    GX_MENU_W(0x3EA00000u),GX_MENU_W(0x42480000u),GX_MENU_W(0x43B48000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x00000000u),GX_MENU_W(0x3ECE0000u),GX_MENU_W(0x42480000u),
    GX_MENU_W(0x43B68000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x00000000u),
    GX_MENU_W(0x3ED60000u),GX_MENU_W(0x43220000u),GX_MENU_W(0x43B68000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3EE80000u),GX_MENU_W(0x3ED60000u),GX_MENU_W(0x43220000u),
    GX_MENU_W(0x43B48000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3EE80000u),
    GX_MENU_W(0x3ECE0000u),GX_MENU_W(0x42480000u),GX_MENU_W(0x43B68000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x00000000u),GX_MENU_W(0x3F070000u),GX_MENU_W(0x42480000u),
    GX_MENU_W(0x43CA0000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x00000000u),
    GX_MENU_W(0x3F2E0000u),GX_MENU_W(0x43220000u),GX_MENU_W(0x43CA0000u),GX_MENU_W(0xC1200000u),
    0xFFFFFFFFu,GX_MENU_W(0x3EE80000u),GX_MENU_W(0x3F2E0000u),GX_MENU_W(0x43220000u),
    GX_MENU_W(0x43B68000u),GX_MENU_W(0xC1200000u),0xFFFFFFFFu,GX_MENU_W(0x3EE80000u),
    GX_MENU_W(0x3F070000u),0x00000000u,0x00000000u,0x00000000u,
    0x00000000u,0x00000000u,0x00000000u,0x00000000u,
};

#endif /* GX_MENU_DL_H */
