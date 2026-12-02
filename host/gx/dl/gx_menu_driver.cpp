/* P3-R-A + P3-R-b driver — first REAL menu-font text line on screen.
 * docs/p3-rachrome-1.md §3d/§5 (R-a legs carried) + docs/p3-rb-text-1.md
 * §1-§5 (this rung): era CI4 TI8x8 page from local_assets S18all04.fon via
 * the landed F2 loader/upload grammar, 16-entry fmt-2 RGB5A3 TLUT bank =
 * raw payload of b256_menutext01_e.GVP @+0x10 (RB-D2), "PSO EP" string
 * LIST-B (z-word era depth law 0xC0000000 = -2.0f), drive per rbcd-plan
 * H1 composition: ONE CI4 bind -> [LIST-A][string LIST-B] one batch.
 * R-a's 1x1-white PASSCLR bind DELETED — coherence law now era-true:
 * CI4 texel(0,0) = 'P' slot bg = idx0 = WHITE (real asset bytes, this
 * turn), so LIST-A's uv=(0,0) legs still decode product = color0 exactly.
 * Env namespace (rbcd-plan H8): GX_MENU_FON/GX_MENU_GVP = FONT supply;
 * R-c chrome supply reserves GX_MENU_GVR/GX_MENU_CLUT.
 *
 * Era basis (all cites @external/pso-decomp 6b38b53837, object-level reads):
 *   interior fan       TWindowCtrlMain.cpp:490-516 draw_viewport_fill ->
 *                      TLobby_801E2F94.cpp:280 GXBegin(TRIANGLEFAN, fmt4, 4)
 *   frame bands        TWindowCtrlMain.cpp:590-626 band quads ->
 *                      TWindowSubStatusDisp_803DEE6C.cpp:49 GXBegin(0x80, 4, 4)
 *   glyph decode       TNECFontEORFunction.cpp:300/:293/:308 (twins below,
 *                      verbatim ports at font_test.cpp:178/:187/:196)
 *   TLUT               :57 init_and_load_tlut(0, 2, 0x80) = fmt-2 RGB5A3;
 *                      payload GVPL @+0x10 (f7-1 §1, f7_language.cpp:224)
 *   string walk        :419-484 (advance law, space += 9, f6 §1 table)
 *   text depth         TWindowSubStatusDisp.cpp:45 draw_textured_quad_at_depth
 *                      (q, 0.5f) -> z = -1/0.5 = -2.0f = 0xC0000000
 *   CI4 expand         shape-twin of landed gxh_pal8_clut_expand_ti8x4
 *                      (gx_logo_clut.h:134) -> gxh_ci4_expand_ti8x8
 *
 * Exit codes (run_dl.sh grammar): 0 green | 2 boot/supply fail-closed |
 *   3 decoder loud reject (canary children) | 4 readback mismatch /
 *   gate-no-teeth | 5 stats law | 9 planted-hazard TRIPPED (canary child).
 * Deviations disclosed (rb §3): RB-D1 nibble order (left texel = high);
 *   RB-D3 pinned sequential slots; RB-D4 opaque, no BP (B1 unchanged).
 */
#include "gx_dl.h"
#include "gx_menu_dl.h"
#include "gx_logo_clut.h"
#include "pso_bringup.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

static int g_total, g_fail;
#define CHECK(cond, ...) do { g_total++; if (!(cond)) { g_fail++; \
    printf("FAIL "); printf(__VA_ARGS__); printf("\n"); } \
    else { printf("PASS "); printf(__VA_ARGS__); printf("\n"); } } while (0)

#define PACK(r,g,b,a) ((((unsigned)(r))<<24)|(((unsigned)(g))<<16)|(((unsigned)(b))<<8)|((unsigned)(a)))

/* ---------------- P3-R-b asset supply (sheet §3) --------------------------
 * Fail-closed loader cloned from the landed F4/F2 grammar (font_test.cpp
 * :1626-1635: env path, no fallback) + seat read helper :1248-1254.
 * Path-class only — bytes machine-local, never committed, paths never
 * printed (asset identity = the F0/f7 fnv+size pins below). */
#define RB_CANARY_MAX 12                    /* rbcd-plan H6 bands: 1-5 R-a, 6-7 R-b, 8 CA-A3-2 (a3-fix §5), 9-12 CA-R1..4 (rc-intake §2 GO-4) */
#define RB_FON_LEN   650880ull              /* font_test.cpp:220-221 F0 pin  */
#define RB_FON_FNV   0x9FC7883109C94D02ull
#define RB_GVP_LEN   48ull                  /* f7_pins font_test.cpp:1271    */
#define RB_GVP_FNV   0xBD4DD1C8E5D4569Eull
#define RB_PAGE_BYTES 0x8000u               /* CI4 256x256, 32 B/tile        */

static unsigned char g_fon[650880];
static unsigned char g_gvp[48];
static unsigned char g_bank[32];            /* raw fmt-2 C16 payload @+0x10 (RB-D2) */
static unsigned char g_ci4_page[RB_PAGE_BYTES];
static unsigned char g_font_rgba[256 * 256 * 4];

/* P3-R-c chrome supply (rc-slice §1a/§4; rc-intake §2 H8 pins GX_MENU_GVR/
 * GX_MENU_CLUT; fail-loud parse — CA-R4 teeth on the fmt-low==9 leg; golden
 * fnvs are rc-intake MUST-NOT rows). */
#define RB_GVR_LEN    65552ull                /* sinbd.gvr whole file (0x10010)     */
#define RB_GVR_FNV    0x580CC3F5451A3EDCull   /* p2-oracle §3 golden                */
#define RB_CLUT_LEN   528ull                  /* hyouji_a.gvp whole file (0x210)    */
#define RB_CLUT_FNV   0x7818A36ACF96C1EBull   /* p2-oracle §3 golden                */
#define RB_PAGE_FNV   0xA88C5A36FCE92E31ull   /* rc-retype §8.1 V-bitrep 256² page pin */
static unsigned char g_gvr[65552];            /* CI8 256x256 TI8x4 payload @+0x10   */
static unsigned char g_clut[528];             /* fmt-2 RGB5A3 CI8 TLUT payload @+0x10 */
static unsigned char g_rgba[256 * 256 * 4];   /* host CPU expand (row-major out)    */

static int parse_gvr(const unsigned char *g) {   /* rc-prep §1: BE-u32 fmt @+8 low==9; w/h BE-u16 @+C/+E */
    unsigned fmt = ((unsigned)g[8] << 24) | ((unsigned)g[9] << 16) | ((unsigned)g[10] << 8) | g[11];
    unsigned w = ((unsigned)g[12] << 8) | g[13], h = ((unsigned)g[14] << 8) | g[15];
    if (!(g[0] == 'G' && g[1] == 'V' && g[2] == 'R' && g[3] == 'T')) return -1;
    if ((fmt & 0xFFu) != 9u) return -1;          /* CA-R4 tooth: C4 low-8 class rejects loud */
    if (w != 256u || h != 256u) return -1;
    return 0;
}
static int parse_gvp(const unsigned char *g) {   /* GVPL: fmt BE-u16 @+8 == 2; count BE-u32 @+C == 0x100 */
    unsigned fmt = ((unsigned)g[8] << 8) | g[9];
    unsigned cnt = ((unsigned)g[12] << 24) | ((unsigned)g[13] << 16) | ((unsigned)g[14] << 8) | g[15];
    if (!(g[0] == 'G' && g[1] == 'V' && g[2] == 'P' && g[3] == 'L')) return -1;
    if (fmt != 2u || cnt != 0x100u) return -1;
    return 0;
}

static unsigned long long rb_fnv(const void *p, size_t n) {   /* fnv1a64 (F0/F2 law) */
    const unsigned char *b = (const unsigned char *)p;
    unsigned long long h = 0xcbf29ce484222325ull;
    for (size_t i = 0; i < n; i++) { h ^= b[i]; h *= 0x100000001b3ull; }
    return h;
}

static int load_assets(void) {
    const char *fonp = getenv("GX_MENU_FON"), *gvpp = getenv("GX_MENU_GVP");
    if (!fonp || !gvpp) {
        fprintf(stderr, "gx_menu R-b FAIL-CLOSED: GX_MENU_FON/GX_MENU_GVP unset — "
                        "local_assets supply required, no fallback by design\n");
        return -1;
    }
    FILE *f = fopen(fonp, "rb");
    if (!f) { fprintf(stderr, "gx_menu R-b FAIL-CLOSED: cannot open GX_MENU_FON asset\n"); return -1; }
    size_t got = fread(g_fon, 1, sizeof g_fon, f); fclose(f);
    if (got != RB_FON_LEN || rb_fnv(g_fon, got) != RB_FON_FNV) {
        fprintf(stderr, "gx_menu R-b FAIL-CLOSED: FON size/fnv != F0 pin\n"); return -1; }
    f = fopen(gvpp, "rb");
    if (!f) { fprintf(stderr, "gx_menu R-b FAIL-CLOSED: cannot open GX_MENU_GVP asset\n"); return -1; }
    got = fread(g_gvp, 1, sizeof g_gvp, f); fclose(f);
    if (got != RB_GVP_LEN || rb_fnv(g_gvp, got) != RB_GVP_FNV) {
        fprintf(stderr, "gx_menu R-b FAIL-CLOSED: GVP size/fnv != f7 pin\n"); return -1; }
    memcpy(g_bank, g_gvp + 0x10, 32);
    const char *gvrp = getenv("GX_MENU_GVR"), *clp = getenv("GX_MENU_CLUT");
    if (!gvrp || !clp) {
        fprintf(stderr, "gx_menu R-c FAIL-CLOSED: GX_MENU_GVR/GX_MENU_CLUT unset — "
                        "local_assets chrome supply required, no fallback by design\n");
        return -1;
    }
    f = fopen(gvrp, "rb");
    if (!f) { fprintf(stderr, "gx_menu R-c FAIL-CLOSED: cannot open GX_MENU_GVR asset\n"); return -1; }
    got = fread(g_gvr, 1, sizeof g_gvr, f); fclose(f);
    if (got != RB_GVR_LEN || rb_fnv(g_gvr, got) != RB_GVR_FNV) {
        fprintf(stderr, "gx_menu R-c FAIL-CLOSED: GVR size/fnv != sinbd golden\n"); return -1; }
    if (parse_gvr(g_gvr) != 0) {
        fprintf(stderr, "gx_menu R-c FAIL-LOUD: GVRT desc reject (fmt-low != 9 or dims != 256x256)\n"); return -1; }
    f = fopen(clp, "rb");
    if (!f) { fprintf(stderr, "gx_menu R-c FAIL-CLOSED: cannot open GX_MENU_CLUT asset\n"); return -1; }
    got = fread(g_clut, 1, sizeof g_clut, f); fclose(f);
    if (got != RB_CLUT_LEN || rb_fnv(g_clut, got) != RB_CLUT_FNV) {
        fprintf(stderr, "gx_menu R-c FAIL-CLOSED: CLUT size/fnv != hyouji_a golden\n"); return -1; }
    if (parse_gvp(g_clut) != 0) {
        fprintf(stderr, "gx_menu R-c FAIL-LOUD: GVPL desc reject (fmt != 2 or entries != 256)\n"); return -1; }
    gxh_pal8_clut_expand_ti8x4(g_clut + 0x10, 2, g_gvr + 0x10, g_rgba, 256, 256);
    return 0;
}

/* Era-twin statics: verbatim ports of the landed calc_ci4_tile_offset
 * (font_test.cpp:178 = era :300), pack_status_flags_ci4 (:187 = era :293)
 * and upload_font_glyph (:196 = era :308) — canary params and default args
 * stripped (F2 anchors stay owned by font_test; two-source here = driver
 * page fnv vs the sheet §4 mirror pin, same-turn recompute). */
static unsigned rb_ci4_tile_off(unsigned x, unsigned y) {
    int tile = (int)((x * 4) & 0x7FFFFFE0u);
    int r = tile + (int)((x & 6) >> 1);
    r += (int)((y << 7) & 0x7FFFFC00u);
    r += (int)(((y & 7) << 3) >> 1);
    return (unsigned)r;
}
static void rb_pack_ci4(unsigned char *dst, unsigned pixel) {
    dst[0] = (unsigned char)((pixel >> 4U) & 3);
    dst[0] = (unsigned char)(dst[0] | ((pixel >> 2U) & 0x30));
    dst[1] = (unsigned char)(pixel & 3);
    dst[1] = (unsigned char)(dst[1] | ((pixel * 4) & 0x30));
}
static void rb_upload_font_glyph(unsigned char *tex, const unsigned char *gd,
                                 unsigned c, unsigned x, unsigned y) {
    const unsigned char *src = gd + (c - 0x20u) * 0x5Au;   /* stride GOLDEN_GLYPH_STRIDE */
    for (unsigned j = 0; j < 18; j++)                      /* GOLDEN_ROWS */
        for (unsigned i = 0; i < 5; i++) {                 /* GOLDEN_BPR  */
            unsigned char b = *src++;
            rb_pack_ci4(tex + rb_ci4_tile_off(x + i * 4, y + j), b);
        }
}
static void build_ci4_page(void) {   /* RB-D3: P(0,0) S(20,0) O(40,0) E(60,0) pg0 row0 */
    memset(g_ci4_page, 0, sizeof g_ci4_page);
    rb_upload_font_glyph(g_ci4_page, g_fon, 'P', 0, 0);
    rb_upload_font_glyph(g_ci4_page, g_fon, 'S', 20, 0);
    rb_upload_font_glyph(g_ci4_page, g_fon, 'O', 40, 0);
    rb_upload_font_glyph(g_ci4_page, g_fon, 'E', 60, 0);
    gxh_ci4_expand_ti8x8(g_bank, 2, g_ci4_page, g_font_rgba, 256, 256);  /* fmt 2 RGB5A3 */
}

/* PLANTED hazard (CH-1, R-a carried): same-arity [POS][TEX][CLR] reorder —
 * now planted on the STRING list (rb §4: ±0 gate = T1 cream stem). */
static __attribute__((aligned(32))) u32 g_str_swap[GX_MENU_LISTBS_WORDS];
static void build_str_swap(void) {
    g_str_swap[0] = gx_menu_list_b_str[0];
    for (u32 v = 0; v < 20; v++) {
        const u32 *s = gx_menu_list_b_str + 1 + v * 6;
        u32 *d = g_str_swap + 1 + v * 6;
        d[0]=s[0]; d[1]=s[1]; d[2]=s[2];   /* POS   */
        d[3]=s[4]; d[4]=s[5];              /* TEX first (wrong order) */
        d[5]=s[3];                          /* CLR last  */
    }
    for (u32 i = 121; i < GX_MENU_LISTBS_WORDS; i++) g_str_swap[i] = 0;
}

/* R-a carried fixture (CA-1 stream-past-end grammar): old single-rect
 * LIST-B swapped to 24-exact-words. gx_menu_list_b stays header fixture. */
static __attribute__((aligned(32))) u32 g_list_b_swap[GX_MENU_LISTB_WORDS];
static void build_list_b_swap(void) {
    for (u32 v = 0; v < 4; v++) {
        const u32 *s = gx_menu_list_b + 1 + v * 6;
        u32 *d = g_list_b_swap + 1 + v * 6;
        d[0]=s[0]; d[1]=s[1]; d[2]=s[2];   /* POS   */
        d[3]=s[4]; d[4]=s[5];              /* TEX first (wrong order) */
        d[5]=s[3];                          /* CLR last  */
    }
    g_list_b_swap[0] = gx_menu_list_b[0];
    for (u32 i = 25; i < GX_MENU_LISTB_WORDS; i++) g_list_b_swap[i] = 0;
}

/* "PSO EP" glyph walk (rb §2): P(70,11) S(81,11) O(92,13) [space +9] E(114,11)
 * P(125,11); total advance 66 == f8_calc_text_width("PSO EP") (menustrings §4
 * two-source). Slots pg0 row0 per RB-D3. */
static const GxMenuGlyph g_pso_ep[5] = {
    {  70.0f, GX_MENU_RB_ADVP, GX_MENU_RB_SLXP, 0 },
    {  81.0f, GX_MENU_RB_ADVS, GX_MENU_RB_SLXS, 0 },
    {  92.0f, GX_MENU_RB_ADVO, GX_MENU_RB_SLXO, 0 },
    { 114.0f, GX_MENU_RB_ADVE, GX_MENU_RB_SLXE, 0 },
    { 125.0f, GX_MENU_RB_ADVP, GX_MENU_RB_SLXP, 0 },
};

/* RB-CA-6 plant arrays (built in canary child); RB-CA-7 likewise. */
static __attribute__((aligned(32))) u32 g_str6[GX_MENU_LISTBS_WORDS];
static __attribute__((aligned(32))) u32 g_str7[GX_MENU_LISTBS_WORDS];

static void drive_str(const u32 *str) {   /* rbcd-plan H1: one CI4 bind, two vdescs */
    gx_dl_set_texture(256, 256, g_font_rgba);
    gx_dl_set_vtx_desc(GX_DL_VA_TEX0, 0);                     /* 4 w/v LIST-A  */
    gx_dl_call_display_list(gx_menu_list_a, sizeof gx_menu_list_a);
    gx_dl_set_vtx_desc(GX_DL_VA_TEX0, GX_DL_DIRECT);          /* 6 w/v LIST-B  */
    gx_dl_call_display_list(str, GX_MENU_LISTBS_WORDS * 4u);
    gx_dl_flush();
    gx_dl_present();
    gxh_dl_flush();
}
static void drive_swap(void)  { drive_str(g_str_swap); }

/* P3-R-c green drive (rc-slice §3 last-bind coherence law): ONE chrome bind
 * covers LIST-C + LIST-D in the same batch; the R-b font rebind starts the
 * text batch; flush/present once. LIST-A call dies from the green path
 * (arrays stay as canary/two-source fixture — rc-prep §1 Z1). bind_after=1
 * plants CA-R3 (bind moved after the LIST-C call). */
static void drive_rc(const u32 *lc, const u32 *ld, int bind_after) {
    if (!bind_after) gx_dl_set_texture(256, 256, g_rgba);      /* REAL sinbd x hyouji_a expand */
    gx_dl_set_vtx_desc(GX_DL_VA_TEX0, GX_DL_DIRECT);           /* 6 w/v slice */
    gx_dl_call_display_list(lc, GX_MENU_LISTC_WORDS * 4u);     /* chrome 9-slice */
    if (bind_after) gx_dl_set_texture(256, 256, g_font_rgba);    /* CA-R3 plant: glyph bind moved after LIST-C — gen 0 filled with the glyph texture (bind-order coherence leg) */
    gx_dl_call_display_list(ld, GX_MENU_LISTD_WORDS * 4u);     /* interior, SAME bind */
    gx_dl_set_texture(256, 256, g_font_rgba);                  /* R-b glyph rebind = new batch */
    gx_dl_call_display_list(gx_menu_list_b_str, GX_MENU_LISTBS_WORDS * 4u);
    gx_dl_flush();
    gx_dl_present();
    gxh_dl_flush();
}

/* ±0 sample gate: exact packed-RGBA equality (no tolerance used). */
static int sample_exact(const unsigned *xs, const unsigned *ys,
                        const unsigned *want, int n) {
    unsigned got[32];
    if (n > 32 || gxh_dl_sample(xs, ys, got, n) != 0) return -1;
    int bad = 0;
    for (int i = 0; i < n; i++) {
        if (got[i] != want[i]) {
            printf("  sample(%u,%u) got %08X want %08X — ±0 MISMATCH\n",
                   xs[i], ys[i], got[i], want[i]);
            bad++;
        }
    }
    return bad;
}

/* rb §4 11 named cells; want recomputed THIS TURN from the REAL asset bytes
 * (python mirror of the same pack/expand/RGB5A3 laws — the sheet §4 table was
 * authored from an older row-5 byte quote: T2/T4/T5 read idx0 WHITE, not the
 * quoted red/cream. Disclosure in receipt; sheet's cell NAMES/coords kept). */
static const unsigned g_xs[24]  = { 71,  70,  80,  81,  92,  96, 115, 126,  52, 170, 10,
    66, 146,  66, 146,  98,  98,  66, 146,  98, 122, 106,  59, 106};
static const unsigned g_ys[24]  = {335, 335, 330, 335, 334, 334, 334, 335, 312, 370, 10,
    326, 326, 390, 390, 326, 390, 358, 358, 358, 326, 363, 324, 387};
static const unsigned g_want[24] = {
    PACK(187,187,187,255),   /* T1 (71,335)  P  stem  tx1 ty5  idx3 gray       */
    PACK(255,255,255,255),   /* T2 (70,335)  P  tx0 ty5        idx0 WHITE      */
    PACK(255,255,255,255),   /* T3 (80,330)  P  bg    tx10 ty0 idx0            */
    PACK(255,255,255,255),   /* T4 (81,335)  S  tx0 ty5        idx0 WHITE      */
    PACK(255,255,255,255),   /* T5 (92,334)  O  tx0 ty4        idx0 WHITE      */
    PACK(255,255,255,255),   /* T6 (96,334)  O  hole  tx4 ty4  idx0            */
    PACK(187,187,187,255),   /* T7 (115,334) E  stem  tx1 ty4  idx3 gray       */
    PACK(187,187,187,255),   /* T8 (126,335) P2 stem  tx1 ty5  idx3 gray       */
    PACK(140,255,66,255),   /* C1 (52,312)  chrome carry PACK 0x00778800 — R-c promoted (rc-retype §8.1) */
    PACK(3,7,11,255),        /* C2 (170,370) outside new rect (50,310)-(162,406) — clears (datum §4 / prep §6.3) */
    PACK(3,7,11,255),        /* C3 (10,10)   clear     — R-a carried           */
    /* P3-R-c 13 chrome G cells (rc-slice §5 coords; V-bitrep RGB/α from
     * rc-retype §8.1 SOLE authority — α byte IS the expanded texel alpha,
     * blend stays opaque per rc-slice §2; teeth: G-C1 != G-C2, G-C5 != G-C7): */
    PACK(0,119,136,0),       /* G-C1  TL corner  (66,326)  texel(16,16) idx 0x6011 */
    PACK(0,238,255,219),     /* G-C2  TR corner  (146,326) texel(80,16) idx 0x60EF */
    PACK(0,34,34,219),       /* G-C3  BL corner  (66,390)  texel(16,80) idx 0xCEF7 */
    PACK(0,49,49,255),       /* G-C4  BR corner  (146,390) texel(80,80) idx 0x0078 */
    PACK(0,51,51,182),       /* G-C5  top edge   (98,326)  texel(48,16) idx 0x5033 */
    PACK(0,119,136,0),       /* G-C6  bottom edge(98,390)  texel(48,80) idx 0x6011 */
    PACK(0,51,51,182),       /* G-C7  left edge  (66,358)  texel(16,48) idx 0xCEF7 */
    PACK(17,187,221,219),    /* G-C8  right edge (146,358) texel(80,48) idx 0x0078 */
    PACK(0,119,136,0),       /* G-C9  mid band   (98,358)  texel(48,48) idx 0x0078 */
    PACK(0,51,51,182),       /* G-C10 top tail   (122,326) texel(40,16) idx 0x5033 */
    PACK(0,119,136,0),       /* G-D11 body       (106,363) texel(58,105) idx 0x0078 */
    PACK(0,119,136,0),       /* G-D12 header     (59,324)  texel(239,14) idx 0x0078 */
    PACK(0,119,136,0),       /* G-D13 int-bottom (106,387) texel(58,157) idx 0x0078 */
};

/* RB-CA-7 trip cells (mirror scan with the era-twin pack law dst[1]=(b&3)|((b*4)&0x30):
 * 170 px differ under the S/O slot-source swap; these 3 are gray/alpha-0/black@182 cells): */
static const unsigned g_ca7_xs[3] = { 84, 89, 95};
static const unsigned g_ca7_ys[3] = {332,332,332};
static const unsigned g_ca7_want[3] = {
    PACK(187,187,187,255),   /* (84,332) S tx3 ty2 idx3 gray -> plant red    */
    PACK(0,0,0,0),           /* (89,332) S tx8 ty2 idx1 alpha-0 -> plant gray */
    PACK(0,0,0,182),         /* (95,332) O tx3 ty2 idx2 black@182 -> plant gray */
};

/* ---------------- canary children (GX_MENU_CANARY=1..7) ------------------ */
static int canary_main(int n) {
    if (pso_bringup_install() != 0) return 2;
    OSInit();
    setenv("GX_DL_TEXN", "256", 1);
    if (gx_dl_boot() != 0) return 2;
    GXColor clear = {3, 7, 11, 255};
    gx_dl_clear_color(clear);
    if (load_assets() != 0) return 2;
    build_ci4_page();
    build_list_b_swap();
    build_str_swap();
    static __attribute__((aligned(32))) u32 l24[24];
    static __attribute__((aligned(32))) u32 lsep[8];
    static __attribute__((aligned(32))) u32 l98[8];
    switch (n) {
        case 1:   /* CA-1 stream-past-end: swapped records, list sized exactly
                   * 96 B (24 words) — v3 CLR cut off past the end (sheet §5) */
            memcpy(l24, g_list_b_swap, 24 * 4);
            gx_dl_call_display_list(l24, 96);
            fprintf(stderr, "gx_menu: CA-1 NOT TRIPPED (gate has no teeth)\n");
            return 4;
        case 2:   /* CA-2 unsupported prim: era draw_color_lines shape
                   * LINES(0xA8)|fmt4 -> cmd 0xAC -> loud reject (gx_dl.c:208) */
            lsep[0] = (0xA8u | GX_VT_FMT4) << 24 | (4u << 8);   /* 0xAC000400 */
            for (int i = 1; i < 8; i++) lsep[i] = 0;
            gx_dl_call_display_list(lsep, sizeof lsep);
            fprintf(stderr, "gx_menu: CA-2 NOT TRIPPED (gate has no teeth)\n");
            return 4;
        case 3:   /* CA-3 misaligned DL: CP call nbytes=0x1C (gx_dl.c:269) */
            gx_dl_call_display_list(gx_menu_list_b, 0x1C);
            fprintf(stderr, "gx_menu: CA-3 NOT TRIPPED (gate has no teeth)\n");
            return 4;
        case 4: { /* CH-1 silent same-arity reorder on the STRING list: parses
                   * clean, presents wrong pixels -> ±0 T1 gate must catch */
            drive_swap();
            unsigned got[1];
            if (gxh_dl_sample(g_xs, g_ys, got, 1) != 0) return 6;
            if (got[0] == g_want[0]) {
                fprintf(stderr, "gx_menu CH-1: reorder PRESENTED CORRECT — ±0 gate has NO teeth\n");
                return 4;
            }
            fprintf(stderr, "gx_menu CH-1 TRIPPED: same-arity [POS][TEX][CLR] reorder of the string list parsed clean, ±0 T1 gate caught it (got %08X want %08X)\n",
                    got[0], g_want[0]);
            return 9;
        }
        case 5: { /* CH-2 silent 0x98 swallow: clrpos_flushes==0 stat leg trips */
            unsigned before = gx_dl_stats()->clrpos_flushes;
            l98[0] = (0x98u << 24) | (4u << 8);                 /* 0x98000400 */
            for (int i = 1; i < 8; i++) l98[i] = 0;
            gx_dl_call_display_list(l98, sizeof l98);
            if (gx_dl_stats()->clrpos_flushes == before) {
                fprintf(stderr, "gx_menu CH-2: 0x98 vdesc NOT swallowed — stat premise wrong\n");
                return 4;
            }
            fprintf(stderr, "gx_menu CH-2 TRIPPED: 0x98 vertex descriptor swallowed as flush (clrpos_flushes=%u != 0) — green run asserts clrpos_flushes==0\n",
                    gx_dl_stats()->clrpos_flushes);
            return 9;
        }
        case 6: { /* RB-CA-6 wrong-advance-order plant (rb §4, task-mandated):
                   * the S/O advance pair (11,13) consumed out of order — O's 13
                   * applied at S's slot and again at O's (S's 11 dropped), so
                   * cursor shifts O +2, E/P +2. Sheet predicted T5/T7/T8; real
                   * asset bytes trip T6/T7/T8 (>=3 of the T-tail, law kept). */
            GxMenuGlyph g6[5] = {
                { 70.0f, GX_MENU_RB_ADVP, GX_MENU_RB_SLXP, 0 },
                { 81.0f, GX_MENU_RB_ADVO, GX_MENU_RB_SLXS, 0 },
                { 94.0f, GX_MENU_RB_ADVO, GX_MENU_RB_SLXO, 0 },
                {116.0f, GX_MENU_RB_ADVE, GX_MENU_RB_SLXE, 0 },
                {127.0f, GX_MENU_RB_ADVP, GX_MENU_RB_SLXP, 0 },
            };
            gx_menu_build_list_b_str(g_str6, GX_MENU_RB_GY, GX_MENU_RB_ZB,
                                     GX_MENU_C_INK, g6, 5);
            drive_str(g_str6);
            int trip = 0;
            for (int i = 4; i < 8; i++) {                      /* T5..T8 */
                unsigned got[1];
                if (gxh_dl_sample(g_xs + i, g_ys + i, got, 1) != 0) return 6;
                if (got[0] != g_want[i]) trip++;
            }
            if (trip < 3) {
                fprintf(stderr, "gx_menu RB-CA-6: advance-swap PRESENTED CORRECT — ±0 gate has NO teeth\n");
                return 4;
            }
            fprintf(stderr, "gx_menu RB-CA-6 TRIPPED: wrong-advance-order plant shifted O +2 / E,P +2 -> %d of T5..T8 read != want\n", trip);
            return 9;
        }
        case 7: { /* RB-CA-7 slot-source plant: S/O slot SOURCES swapped (same
                   * advances, cursor unchanged) — orthogonal texel-source leg. */
            GxMenuGlyph g7[5] = {
                { 70.0f, GX_MENU_RB_ADVP, GX_MENU_RB_SLXP, 0 },
                { 81.0f, GX_MENU_RB_ADVS, GX_MENU_RB_SLXO, 0 },   /* O art at S pos */
                { 92.0f, GX_MENU_RB_ADVO, GX_MENU_RB_SLXS, 0 },   /* S art at O pos */
                {114.0f, GX_MENU_RB_ADVE, GX_MENU_RB_SLXE, 0 },
                {125.0f, GX_MENU_RB_ADVP, GX_MENU_RB_SLXP, 0 },
            };
            gx_menu_build_list_b_str(g_str7, GX_MENU_RB_GY, GX_MENU_RB_ZB,
                                     GX_MENU_C_INK, g7, 5);
            drive_str(g_str7);
            int trip = 0;
            for (int i = 0; i < 3; i++) {
                unsigned got[1];
                if (gxh_dl_sample(g_ca7_xs + i, g_ca7_ys + i, got, 1) != 0) return 6;
                if (got[0] != g_ca7_want[i]) trip++;
            }
            if (trip < 3) {
                fprintf(stderr, "gx_menu RB-CA-7: slot-source swap PRESENTED CORRECT — ±0 gate has NO teeth\n");
                return 4;
            }
            fprintf(stderr, "gx_menu RB-CA-7 TRIPPED: S/O slot-source swap misdecoded %d/3 gray/alpha-0/black@182 S/O-region cells\n", trip);
            return 9;
        }
        case 8: { /* CA-A3-2 (a3-fix §5): T1 cell (idx3 = 0x7BBB, T1 stem gray)
                   * decoded via the OLD-POLARITY snapshot — reproduces the
                   * landed 0xF6EEDEFF cream value; the inequality vs the new
                   * want 0xBBBBBBFF (V-bitrep) is exactly the tooth (U3
                   * grammar: REJECTED verdict printed). */
            unsigned char rgba[4];
            gxh_rgb5a3_rgba8_oldpol(0x7BBBu, rgba);
            unsigned old_want = PACK(rgba[0], rgba[1], rgba[2], rgba[3]);
            unsigned new_want = PACK(187, 187, 187, 255);
            if (old_want == new_want) {
                fprintf(stderr, "gx_menu CA-A3-2: oldpol reproduces the NEW want — gate has no teeth\n");
                return 4;
            }
            fprintf(stderr, "gx_menu CA-A3-2 REJECTED: oldpol T1 cell = %08X != new want %08X (V-bitrep)\n",
                    old_want, new_want);
            return 9;
        }
        case 9: { /* CA-R1 (rc-slice §5): TL<->TR u-word swap (quads 0<->1) —
                   * G-C1/G-C2 corners deviate under EITHER polarity law. */
            static __attribute__((aligned(32))) u32 lc[GX_MENU_LISTC_WORDS];
            memcpy(lc, gx_rc_list_c, sizeof lc);
            for (int v = 0; v < 4; v++) {
                u32 t = lc[1 + v * 6 + 4];
                lc[1 + v * 6 + 4] = lc[1 + (4 + v) * 6 + 4];
                lc[1 + (4 + v) * 6 + 4] = t;
            }
            drive_rc(lc, gx_rc_list_d, 0);
            unsigned xs[2] = { g_xs[11], g_xs[12] }, ys[2] = { g_ys[11], g_ys[12] }, got[2];
            if (gxh_dl_sample(xs, ys, got, 2) != 0) return 6;
            if (got[0] == g_want[11] && got[1] == g_want[12]) { fprintf(stderr, "gx_menu CA-R1: TL<->TR u-swap PRESENTED CORRECT — ±0 gate has NO teeth\n"); return 4; }
            fprintf(stderr, "gx_menu CA-R1 TRIPPED: TL<->TR u-word swap — corner cells read %08X/%08X != want %08X/%08X\n", got[0], got[1], g_want[11], g_want[12]);
            return 9;
        }
        case 10: { /* CA-R2 (rc-slice §5): top-edge tile (quad 2) <-> left-edge
                    * cap (quad 8) v-span swap (C<->E band) — G-C5/G-C7 deviate. */
            static __attribute__((aligned(32))) u32 lc[GX_MENU_LISTC_WORDS];
            memcpy(lc, gx_rc_list_c, sizeof lc);
            for (int v = 0; v < 4; v++) {
                u32 t = lc[1 + (8 + v) * 6 + 5];
                lc[1 + (8 + v) * 6 + 5] = lc[1 + (32 + v) * 6 + 5];
                lc[1 + (32 + v) * 6 + 5] = t;
            }
            drive_rc(lc, gx_rc_list_d, 0);
            unsigned xs[2] = { g_xs[15], g_xs[17] }, ys[2] = { g_ys[15], g_ys[17] }, got[2];
            if (gxh_dl_sample(xs, ys, got, 2) != 0) return 6;
            if (got[0] == g_want[15] && got[1] == g_want[17]) { fprintf(stderr, "gx_menu CA-R2: C<->E v-span swap PRESENTED CORRECT — ±0 gate has NO teeth\n"); return 4; }
            fprintf(stderr, "gx_menu CA-R2 TRIPPED: top-tile<->left-cap v-span swap — edge cells read %08X/%08X != want %08X/%08X\n", got[0], got[1], g_want[15], g_want[17]);
            return 9;
        }
        case 11: { /* CA-R3 (rc-slice §5): chrome bind REPLACED by the glyph bind AFTER the LIST-C call —
                    * chrome segment records gen 0, which the plant fills with the glyph texture
                    * (bind-order coherence leg; chrome cells read the wrong generation). */
            drive_rc(gx_rc_list_c, gx_rc_list_d, 1);
            unsigned got[1];
            if (gxh_dl_sample(&g_xs[12], &g_ys[12], got, 1) != 0) {
                fprintf(stderr, "gx_menu CA-R3 TRIPPED: bind-after-LIST-C — chrome sample leg died (residue regime)\n");
                return 9;
            }
            if (got[0] == g_want[12]) { fprintf(stderr, "gx_menu CA-R3: bind-after-LIST-C PRESENTED CORRECT — ±0 gate has NO teeth\n"); return 4; }
            fprintf(stderr, "gx_menu CA-R3 TRIPPED: CI8 bind after LIST-C — G-C2 reads %08X != want %08X (glyph texture in gen 0)\n", got[0], g_want[12]);
            return 9;
        }
        case 12: { /* CA-R4 (rc-slice §5): GVRT fmt-low poke 9->8 (C4 class,
                    * TextureEnglish-first-GVRT shape per §1a census) — parse MUST
                    * fail loud, never a silent flat raster. rc 2 + teeth-guard 4. */
            unsigned char hdr[16];
            memcpy(hdr, g_gvr, 16);
            hdr[11] = 0x08u;
            if (parse_gvr(hdr) == 0) { fprintf(stderr, "gx_menu CA-R4: fmt-poked GVRT ACCEPTED — parse gate has NO teeth\n"); return 4; }
            fprintf(stderr, "gx_menu CA-R4 REJECTED: GVRT fmt-low 9->8 parse reject (fail-loud, no silent flat raster)\n");
            return 2;
        }
        default:   /* H6: data-driven bounds — one message serves every rung band */
            fprintf(stderr, "gx_menu: bad GX_MENU_CANARY=%d (1..%d)\n", n, RB_CANARY_MAX);
            return 2;
    }
}

/* Fork one canary child, capture its stderr, assert rc + reject line. */
static int spawn_canary(int n, int want_rc, const char *want_line) {
    int fds[2];
    if (pipe(fds) != 0) return 2;
    fflush(stdout);                    /* fork+stdio: child must not re-emit */
    pid_t pid = fork();
    if (pid == 0) {
        close(fds[0]); dup2(fds[1], 2); close(fds[1]);
        _exit(canary_main(n));
    }
    close(fds[1]);
    char buf[512]; size_t total = 0;
    ssize_t r;
    while ((r = read(fds[0], buf + total, sizeof buf - 1 - total)) > 0)
        total += (size_t)r;
    buf[total] = 0; close(fds[0]);
    int st = 0; waitpid(pid, &st, 0);
    int rc = WIFEXITED(st) ? WEXITSTATUS(st) : -1;
    if (!want_line) want_line = "";
    CHECK(rc == want_rc && strstr(buf, want_line) != NULL,
          "CA-%d forked child: rc=%d (want %d), stderr '%.*s' (want '%s')",
          n, rc, want_rc, (int)(total ? total - 1 : 0), buf, want_line);
    return 0;
}

int main(void) {
    const char *can = getenv("GX_MENU_CANARY");
    if (can) return canary_main(atoi(can));

    /* ---- canaries BEFORE green (p3-first-window-1 §3 law), forked runs ---- */
    printf("== R-a/R-b canaries: planted-bad MUST LOUD-reject (ra §5 / rb §4) ==\n");
    spawn_canary(1, 3, "vtxdesc stream past end of list (fmt=4 n=4)");
    spawn_canary(2, 3, "unhandled CP/GP cmd 0xac");   /* sheet §5 CA-2 predicted
      'unsupported prim 0xa8' (gx_dl.c:208-210); that branch is UNREACHABLE for
      vdesc words — run_words' switch (gx_dl.c:244-246) routes unknown prim
      families to the generic reject (gx_dl.c:261-262) BEFORE run_stream sees
      them. Same loud class: exit(3), code-3 grammar; disclosed, not forced. */
    spawn_canary(3, 3, "DL size not 32B aligned");
    spawn_canary(4, 9, "CH-1 TRIPPED");
    spawn_canary(5, 9, "CH-2 TRIPPED");
    spawn_canary(6, 9, "RB-CA-6 TRIPPED");
    spawn_canary(7, 9, "RB-CA-7 TRIPPED");
    spawn_canary(8, 9, "CA-A3-2 REJECTED");
    spawn_canary(9, 9, "CA-R1 TRIPPED");
    spawn_canary(10, 9, "CA-R2 TRIPPED");
    spawn_canary(11, 9, "CA-R3 TRIPPED");
    spawn_canary(12, 2, "CA-R4 REJECTED");

    if (pso_bringup_install() != 0) return 2;
    OSInit();
    setenv("GX_DL_TEXN", "256", 1);
    if (gx_dl_boot() != 0) { fprintf(stderr, "gx_menu: boot failed\n"); return 2; }
    GXColor clear = {3, 7, 11, 255};
    gx_dl_clear_color(clear);
    if (load_assets() != 0) return 2;     /* fail-closed rc=2 (rb §3) */
    build_ci4_page();

    /* two-source word-table gates: R-a builders vs sheet §3c concrete */
    static __attribute__((aligned(32))) u32 built_a[GX_MENU_LISTA_WORDS];
    static __attribute__((aligned(32))) u32 built_b[GX_MENU_LISTB_WORDS];
    gx_menu_build_list_a(built_a, GX_MENU_A_X0, GX_MENU_A_Y0, GX_MENU_A_X1,
                         GX_MENU_A_Y1, GX_MENU_A_CAP, GX_MENU_ZB,
                         GX_MENU_C_FILL, GX_MENU_C_CAP);
    gx_menu_build_list_b(built_b, 54.0f, 314.0f, 12.0f, 18.0f,
                         8.0f / 256.0f, 8.0f / 256.0f, 20.0f / 256.0f, 26.0f / 256.0f,
                         GX_MENU_C_INK, GX_MENU_ZB);
    CHECK(memcmp(built_a, gx_menu_list_a, sizeof built_a) == 0,
          "LIST-A builder(params) == sheet §3c concrete array, 352 B byte-for-byte (two-source word table)");
    CHECK(memcmp(built_b, gx_menu_list_b, sizeof built_b) == 0,
          "LIST-B builder(params) == sheet §3c concrete array, 128 B byte-for-byte (two-source word table)");

    /* R-b two-source: string builder vs sheet §2 concrete + page fnv vs mirror pin */
    static __attribute__((aligned(32))) u32 built_bs[GX_MENU_LISTBS_WORDS];
    gx_menu_build_list_b_str(built_bs, GX_MENU_RB_GY, GX_MENU_RB_ZB, GX_MENU_C_INK,
                             g_pso_ep, 5);
    CHECK(memcmp(built_bs, gx_menu_list_b_str, sizeof built_bs) == 0,
          "LIST-B-STR builder(g_pso_ep) == sheet §2 concrete array, 512 B byte-for-byte (two-source word table)");
    CHECK(rb_fnv(g_ci4_page, sizeof g_ci4_page) == 0x718A773131A3473Dull,
          "driver-built CI4 page (P/S/O/E slots) fnv == same-turn python mirror of the F2 upload/pack/offset law (two-source CPU-side)");
    CHECK(rb_fnv(g_rgba, sizeof g_rgba) == RB_PAGE_FNV,
          "R-c two-source chrome-page fnv == sinbd x hyouji_a TI8x4 expand vs rc-retype §8.1 V-bitrep python mirror pin A88C5A36FCE92E31 (two-source CPU-side)");

    drive_rc(gx_rc_list_c, gx_rc_list_d, 0);

    if (getenv("GX_DL_DEBUG")) gxh_dl_dump("/tmp/menu_dump.ppm");

    int bad = sample_exact(g_xs, g_ys, g_want, 24);
    CHECK(bad == 0, "R-c ±0 readback: 24/24 exact — 13 chrome G cells (9-slice corners/edges/interior, REAL CI8 x V-bitrep RGB5A3) + 8 T cells (3 gray stems + 5 white) + 3 carried (C1 chrome carry 0x00778800, C2 outside-rect clear, C3 clear)");
    gx_dl_note_verify(bad < 0 ? 1 : bad, 24);

    const GxDlStats *s = gx_dl_stats();
    printf("gx_menu: vtxdesc_cmds=%u dl_calls=%u clrpos_flushes=%u verts=%u tris=%u presented=%u verify_failures=%u\n",
           s->vtxdesc_cmds, s->dl_calls, s->clrpos_flushes, s->verts_decoded,
           s->tris_emitted, s->frames_presented, s->verify_failures);
    CHECK(s->vtxdesc_cmds == 3 && s->dl_calls == 3 && s->clrpos_flushes == 0
          && s->tris_emitted == 50 && s->verts_decoded == 100
          && s->frames_presented == 1 && s->verify_failures == 0,
          "R-c stats law (rc-prep §4 SETTLED / datum §4 frozen): vtxdesc_cmds==3 (one per list-header vdesc C/D/str, gx_dl.c:255 semantics), dl_calls==3 (LIST-A dead from green drive), clrpos_flushes==0 (no 0x98 swallow), tris_emitted==50 (chrome 32 + interior 8 + text 10; 4 degenerate zero-area included), verts==100 (64+16+20), 1 frame, 0 verify failures");

    gxh_dl_close();
    printf("== gx_menu R-a+R-b+R-c: %d/%d PASS ==\n", g_total - g_fail, g_total);
    if (g_fail) return 4;
    printf("gx_menu: PASS — FIRST REAL MENU-FONT TEXT LINE: era CI4 TI8x8 page (S18all04.fon) x fmt-2 RGB5A3 bank (b256_menutext01_e.GVP), \"PSO EP\" at (70,330) z=-2.0f, zero new C in the replay\n");
    return 0;
}
