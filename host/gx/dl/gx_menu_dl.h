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

#endif /* GX_MENU_DL_H */
