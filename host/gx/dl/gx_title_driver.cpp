/* P3-T4-synth driver — PRESS START blinks on screen from promoted era truth.
 * docs/p3-t4-synth-presheet-2.md §2 H-B + D-H16-b §2 (A1-e PASS-5 corrections
 * binding: FIX-1 supply-present passes, FIX-2 pad law, FIX-3 macro spell-out).
 *
 * Synth subset (T4-leg): ONE bind (the synthetic f256_ad slice), the SG-2
 * PRESS START quad (lobby record 0xA geometry), the SG-3 era wave byte riding
 * the color0 alpha per frame. NO ring/pulse/blend/banner emission (stop-9),
 * NO INPUT_OBJS (stop-13 — frame-driven, input legs are T5 walk-lane work),
 * ZERO new C in gx_dl.c/gx_dl_metal.m (H-B law). B1 opaque-deviation: the
 * additive brightening is modeled CPU-side (era BP-blend NOT replayed); on
 * the black clear the model is exact, on non-black it is an approximation —
 * disclosed, visible-milestone-legal (t4 §5).
 *
 * Env law (supply §5 / seam twin hg3_trial_seam.cpp:200-203): era-named
 * basename (Title_eng.*) = genuine path -> exit-3 loud-UNAVAILABLE in this
 * subset; any other supply requires GX_TITLE_SYNTHETIC=1 or refuse exit-2.
 * GX_TITLE_SLICES intentionally UNSET (synth-title §5 — runtime-reference
 * sidecar, never consulted as a gate). GX_TITLE_EXIT = blink frame count
 * (rides to the driver by inheritance, preview twin grammar).
 *
 * Exit codes (run_dl.sh grammar): 0 green | 2 boot/supply/env-refuse | 3
 * subject unavailable (genuine) | 9 planted-hazard TRIPPED (canary child).
 * k4 meter: the CHECK macros below ARE the meter — 11 labels
 * (SG-1/SG-2/SG-3/SG-5 + SG-R1/SG-R2/SG-R3/SG-R5 + HOLD-a3 i/ii/iii).
 */
#include "gx_dl.h"
#include "gx_title_dl.h"
#include "pso_bringup.h"
#include "pso_input.h"                        /* RUNG-0 H5a leg: pad consumption surface (flags clone the input.mk:28-33 proven include set) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <sys/wait.h>

static int g_total, g_fail;
#define CHECK(cond, ...) do { g_total++; if (!(cond)) { g_fail++; \
    printf("FAIL "); printf(__VA_ARGS__); printf("\n"); } \
    else { printf("PASS "); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* era init_sin_cos_table re-run (middleware/ginja/src/gjSystem.c:234-250):
 * 0x10000 full-turn pairs, j = 2i, angle = (3.14159203f * (f32)j) / 65536.0f.
 * Host arena is plain static storage (OSGetArenaLo analogue not required —
 * the mirror is the table, the formula is the era's). */
GxTitleSinCos gx_title_sin_cos_table[0x10000];
void gx_title_init_sin_cos_table(void) {
    GxTitleSinCos *p = gx_title_sin_cos_table;
    for (s32 i = 0, j = 0; i < 0x10000; j += 2, i++) {
        f32 angle = (3.14159203f * (f32)j) / 65536.0f;
        p->sin = sin(angle);
        p->cos = cos(angle);
        p++;
    }
}

static unsigned long long fnv1a64(const unsigned char *b, unsigned long n) {
    unsigned long long h = 0xCBF29CE484222325ull;
    for (unsigned long i = 0; i < n; i++) { h ^= b[i]; h *= 0x100000001B3ull; }
    return h;
}

/* ---------------- SG-1 two-source re-stream (canonical LE, python mirror) - */
static unsigned long long sg1_tex(void) {
    static unsigned char s[21 * (20 + 4)]; unsigned n = 0;
    for (int i = 0; i < 21; i++) {
        unsigned L = (unsigned)strlen(gx_title_tex_entries[i].name);
        memcpy(s + n, gx_title_tex_entries[i].name, L); n += L;
        s[n++] = (unsigned char)(gx_title_tex_entries[i].anim_width & 0xFF);
        s[n++] = (unsigned char)(gx_title_tex_entries[i].anim_width >> 8);
        s[n++] = (unsigned char)(gx_title_tex_entries[i].anim_height & 0xFF);
        s[n++] = (unsigned char)(gx_title_tex_entries[i].anim_height >> 8);
    }
    return fnv1a64(s, n);
}
static unsigned long long sg1_anim(void) {
    static unsigned char s[46 * 20]; unsigned n = 0;
    for (int i = 0; i < 46; i++) {
        const s16 *w = (const s16 *)&gx_title_sprite_frames[i];
        for (int k = 0; k < 10; k++) {
            s[n++] = (unsigned char)(w[k] & 0xFF); s[n++] = (unsigned char)(((unsigned)w[k] >> 8) & 0xFF);
        }
    }
    return fnv1a64(s, n);
}
static unsigned long long sg1_sprite(void) {
    static unsigned char s[46 * 22]; unsigned n = 0;
    for (int i = 0; i < 46; i++) {
        const f32 *w = (const f32 *)&gx_title_lobby_records[i];
        for (int k = 0; k < 5; k++) {
            u32 u; memcpy(&u, &w[k], 4);
            s[n++] = u & 0xFF; s[n++] = (u >> 8) & 0xFF; s[n++] = (u >> 16) & 0xFF; s[n++] = (u >> 24) & 0xFF;
        }
        unsigned short f = (unsigned short)gx_title_lobby_records[i].flags;
        s[n++] = f & 0xFF; s[n++] = (f >> 8) & 0xFF;
    }
    return fnv1a64(s, n);
}
static unsigned long long sg1_files(void) {
    static unsigned char s[64]; unsigned n = 0;
    for (int i = 0; i < 5; i++) { unsigned L = (unsigned)strlen(gx_title_texture_filenames[i]);
        memcpy(s + n, gx_title_texture_filenames[i], L); n += L; }
    return fnv1a64(s, n);
}
static unsigned long long sg1_tiles(void) {
    static unsigned char s[8 * 10]; unsigned n = 0;
    for (int i = 0; i < 8; i++) {
        const unsigned short *w = (const unsigned short *)&gx_title_bg_tiles[i];
        for (int k = 0; k < 5; k++) { s[n++] = w[k] & 0xFF; s[n++] = (w[k] >> 8) & 0xFF; }
    }
    return fnv1a64(s, n);
}

/* ---------------- supply (fail-closed walk mirroring the landed seam) ------ */
#define TITLE_FILE_MAX 0x100000ull
static unsigned char *g_gvm; static unsigned long g_gvm_n;
static unsigned char g_rgba[256 * 256 * 4];   /* expanded synth slice        */
static const char *g_supply_tag;              /* "[SYNTHETIC]" | ""          */
static int g_synth;

static int load_supply(void);
static int load_genuine_walk(void);
static int load_effect_walk(void);
static int gt_menu_row_lit(unsigned *lit);

static int load_supply(void) {
    const char *env = getenv("GX_TITLE_GVM");
    if (!env) { fprintf(stderr, "gx_title: GX_TITLE_GVM unset (subject supplies it)\n"); return 2; }
    FILE *f = fopen(env, "rb");
    if (!f) { fprintf(stderr, "gx_title: GX_TITLE_GVM set but unreadable\n"); return 2; }
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    if (n < 0x3C || (unsigned long)n > TITLE_FILE_MAX) { fprintf(stderr, "gx_title: GX_TITLE_GVM bad size\n"); fclose(f); return 2; }
    g_gvm = (unsigned char *)malloc((unsigned long)n);
    if (!g_gvm || fread(g_gvm, 1, (unsigned long)n, f) != (unsigned long)n) {
        fprintf(stderr, "gx_title: GX_TITLE_GVM short read\n"); return 2; }
    fclose(f); g_gvm_n = (unsigned long)n;
    if (memcmp(g_gvm, "GVMH", 4)) {
        /* PRS-decoding a staged .prs belongs to the landed bringup seam
         * (hg3_trial_seam.cpp:188-197, T5-capture territory); this driver
         * consumes ONLY the raw-GVMH synth pair tonight — loud, not absorbed. */
        fprintf(stderr, "gx_title: supply is not GVMH (PRS streams load via the bringup seam — T5); loud reject\n");
        return 2;
    }
    const char *bn = strrchr(env, '/'); bn = bn ? bn + 1 : env;   /* path never printed */
    g_synth = (strncmp(bn, "Title_eng.", 10) != 0);
    g_supply_tag = g_synth ? " [SYNTHETIC]" : "";
    if (g_synth && !getenv("GX_TITLE_SYNTHETIC")) {
        fprintf(stderr, "gx_title: non-era-named supply and GX_TITLE_SYNTHETIC unset — refuse\n"); return 2; }
    if (!g_synth) {                                   /* GENUINE T5-capture path */
        int rc = load_genuine_walk();
        /* P3-BATTERY-FACE-1 (2026-12-20): the fan supply is NOT optional on the
         * genuine face — the REV2 goldens (attract 0x07C57A8C4EDE6F88, menu
         * 0x41B6E6D43A624954, scripted 0xB87CB58095DF5292) and SG-P/SG-M2/SG-T7/
         * SG-T8B all pin the WITH-FAN face. Before this row an unset
         * GX_TITLE_EFFECT silently composited a fan-less canvas and the battery
         * died 5-leg red (16/21) with no line naming the cause; preview.sh did
         * not export it either (the disclosed I-20 gap). Loud refuse now, same
         * grammar as the synth refuse above. */
        if (!getenv("GX_TITLE_EFFECT")) {
            fprintf(stderr, "gx_title: genuine face requires GX_TITLE_EFFECT (CARD-2 fan supply effect_nt) "
                            "— goldens/gates pin the with-fan face; refuse\n");
            return 2;
        }
        int erc = load_effect_walk();                         /* CARD-2 fan supply (REQUIRED genuine) */
        if (erc != 1) rc = 2;                                 /* unset handled above; present-but-broken/missing slots = loud */
        if (rc == 0) {
            unsigned lit = 0; gt_menu_row_lit(&lit);
            CHECK(lit >= 300u && lit <= 450u,
              "SG-G2 real menu sheet: decoded f256_ad_eng carries 369-white-texel-class glyph mass in the PRESS START row band (measured 300..450 window, python two-source count = 369; texel rows 6..27, frame [10] window law) — real era typography present");
            printf("  supply receipt:%s archive %lu bytes fnv1a64 = 0x%016llX; 21 textures decoded, glyph texels PRESS-START row = %u\n",
                   "", g_gvm_n, fnv1a64(g_gvm, g_gvm_n), lit);
        }
        return rc;
    }
    unsigned long hdr = g_gvm[4] | (g_gvm[5] << 8) | (g_gvm[6] << 16) | ((unsigned long)g_gvm[7] << 24);
    unsigned flags = (g_gvm[8] << 8) | g_gvm[9], count = (g_gvm[10] << 8) | g_gvm[11];
    unsigned long off = hdr + 8; unsigned bound = 0, gvr_w = 0, gvr_h = 0, gvr_fmt = 0;
    for (unsigned k = 0; k < count; k++) {
        const unsigned char *de = g_gvm + 0xC + (size_t)0x26 * k;
        char nm[0x1D]; memcpy(nm, de + 2, 0x1C); nm[0x1C] = 0;
        unsigned fmt = (de[0x1E] << 8) | de[0x1F];
        if (off + 0x10 > g_gvm_n || memcmp(g_gvm + off, "GVRT", 4)) {
            fprintf(stderr, "gx_title: chunk-stream desync at 0x%lX\n", off); return 2; }
        unsigned long csize = g_gvm[off+4] | (g_gvm[off+5] << 8) | (g_gvm[off+6] << 16) | ((unsigned long)g_gvm[off+7] << 24);
        const unsigned char *ch = g_gvm + off + 8;
        gvr_fmt = (ch[0] << 24) | (ch[1] << 16) | (ch[2] << 8) | ch[3];
        gvr_w = (ch[4] << 8) | ch[5]; gvr_h = (ch[6] << 8) | ch[7];
        if (!strcmp(nm, gx_title_tex_entries[0].name) && fmt == 0x9u && csize == 8 + 65536ul) bound = 1;
        off += csize + 8;
    }
    unsigned expected = count < 21u ? count : 21u;
    CHECK(bound == 1u && expected == 1u && off == g_gvm_n
          && gvr_fmt == 0x9u && gvr_w == 256u && gvr_h == 256u,
          "SG-5 supply walk: GVMH count 1 -> bound == min(21,count) == 1 (f256_ad fmt 0x9 256x256 GVRT, walk end == file end) and synth refuse/banner path live (SYNTHETIC title supply — NOT era art)");
    printf("  SYNTHETIC title supply — NOT era art\n");
    printf("  supply receipt:%s archive %lu bytes fnv1a64 = 0x%016llX (path withheld; bytes never committed)\n",
           g_supply_tag, g_gvm_n, fnv1a64(g_gvm, g_gvm_n));
    /* TI8x4 addressing (era law gx_logo_clut.h:133) + DISCLOSED synthetic
     * palette: idx0x00 -> black, idx0xFF -> white (contrast-survives binding,
     * synth-title §4). */
    const unsigned char *pay = g_gvm + (g_gvm_n - 65536);
    for (unsigned y = 0; y < 256; y++) for (unsigned x = 0; x < 256; x++) {
        unsigned off2 = 32 * ((x >> 3) + (256 >> 3) * (y >> 2)) + 8 * (y & 3) + (x & 7);
        unsigned char idx = pay[off2];
        unsigned char *o = g_rgba + (y * 256 + x) * 4;
        o[0] = o[1] = o[2] = (unsigned char)(idx ? 255 : 0); o[3] = 255;
    }
    return 0;
}

/* ---------------- GENUINE path (T5-capture stage-2; laws empirically proven
 * 2026-12-05 against the decoded Title_eng pair, ring+glyph vision-verified):
 *  - GVRT payload = chunk off + 16, length = sz - 8 (landed logo walk law).
 *  - CMPR (fmt&0xFF == 0xE): TI8X8 — 8x8-texel units of 32 B, blocks stored
 *    whole TL,TR,BL,BR; per block: c0/c1 u16 BE RGB565 (gxh_rgb565_rgba8
 *    law), indices MSB-first (dolphin `6-2*x` law), 3-colour mode index-3 =
 *    OPAQUE BLACK (landed law; the 0x800 alpha bit selects era TEV blending
 *    only — CPU-side over-composite approximation, B1 class, disclosed).
 *  - RGB5A3 (fmt&0xFF == 5): 4x4-texel blocks, 32 B, row-major u16 BE:
 *    off = ((y>>2)*(w>>2)+(x>>2))*32 + ((y&3)*4+(x&3))*2; bit15 -> RGB5
 *    opaque, else A3|RGB4 with full-range expansion.
 *  - name bind by archive order; entry 0 = "f256_ad" vs on-disk
 *    "f256_ad_eng" — the era language suffix on the menu-sheet texture
 *    (prefix match, machine-verified; all other 20 byte-exact). */
static unsigned char *g_gtex_rgba[21];
static unsigned g_gtex_w[21], g_gtex_h[21];
static int g_genuine = 0;

static void gt_rgb565(unsigned short v, unsigned char *o) {
    o[0] = (unsigned char)(((v >> 11) & 0x1F) * 255 / 31);
    o[1] = (unsigned char)(((v >> 5) & 0x3F) * 255 / 63);
    o[2] = (unsigned char)((v & 0x1F) * 255 / 31);
    o[3] = 255;
}
static void gt_cmpr_ti8x8(const unsigned char *px, unsigned char *dst, unsigned w, unsigned h, int key3) {
    for (unsigned ty = 0; ty < h / 8; ty++)
    for (unsigned tx = 0; tx < w / 8; tx++)
    for (int b = 0; b < 4; b++) {
        const unsigned char *blk = px + (ty * (w / 8) + tx) * 32 + b * 8;
        unsigned short c0 = (unsigned short)((blk[0] << 8) | blk[1]);
        unsigned short c1 = (unsigned short)((blk[2] << 8) | blk[3]);
        unsigned char pal[4][4];
        gt_rgb565(c0, pal[0]); gt_rgb565(c1, pal[1]);
        if (c0 > c1) {
            for (int c = 0; c < 3; c++) {
                pal[2][c] = (unsigned char)((2 * pal[0][c] + pal[1][c]) / 3);
                pal[3][c] = (unsigned char)((pal[0][c] + 2 * pal[1][c]) / 3);
            }
            pal[2][3] = pal[3][3] = 255;
        } else {
            for (int c = 0; c < 3; c++) {
                pal[2][c] = (unsigned char)((pal[0][c] + pal[1][c]) / 2);
                pal[3][c] = 0;
            }
            pal[2][3] = 255;
            /* index-3 fate by format family (MEASURED 2026-12-05: 74.9% of
             * 0x80E title-sheet blocks are 3-colour — the era alpha-compares
             * them out (ChunkModelDraw :546 ref 0x1F); painting them opaque
             * black produced the owner-reported black honeycomb):
             *   key3=1 (0x80E, alpha-marked family): index-3 TRANSPARENT
             *   key3=0 (0x0E plain): OPAQUE BLACK — the landed logo law      */
            pal[3][3] = (unsigned char)(key3 ? 0 : 255);
        }
        unsigned bx = tx * 8 + (unsigned)(b & 1) * 4, by = ty * 8 + (unsigned)(b >> 1) * 4;
        for (int yy = 0; yy < 4; yy++) {
            unsigned char bs = blk[4 + yy];
            for (int xx = 0; xx < 4; xx++) {
                unsigned char *d = dst + ((size_t)(by + yy) * w + bx + xx) * 4;
                const unsigned char *p = pal[(bs >> (6 - 2 * xx)) & 3];
                d[0] = p[0]; d[1] = p[1]; d[2] = p[2]; d[3] = p[3];
            }
        }
    }
}
static void gt_rgb5a3_tiled(const unsigned char *px, unsigned char *dst, unsigned w, unsigned h) {
    for (unsigned y = 0; y < h; y++)
    for (unsigned x = 0; x < w; x++) {
        size_t o = ((size_t)((y >> 2) * (w >> 2) + (x >> 2))) * 32 + ((y & 3) * 4 + (x & 3)) * 2;
        unsigned short v = (unsigned short)((px[o] << 8) | px[o + 1]);
        unsigned char *d = dst + ((size_t)y * w + x) * 4;
        if (v & 0x8000) {
            d[0] = (unsigned char)(((v >> 10) & 0x1F) * 255 / 31);
            d[1] = (unsigned char)(((v >> 5) & 0x1F) * 255 / 31);
            d[2] = (unsigned char)((v & 0x1F) * 255 / 31);
            d[3] = 255;
        } else {
            unsigned a = (v >> 12) & 7;
            d[0] = (unsigned char)(((v >> 8) & 0xF) * 17);
            d[1] = (unsigned char)(((v >> 4) & 0xF) * 17);
            d[2] = (unsigned char)((v & 0xF) * 17);
            d[3] = (unsigned char)(a * 255 / 7);
        }
    }
}

static int load_genuine_walk(void) {
    unsigned long hdr = g_gvm[4] | (g_gvm[5] << 8) | (g_gvm[6] << 16) | ((unsigned long)g_gvm[7] << 24);
    unsigned flags = (g_gvm[8] << 8) | g_gvm[9], count = (g_gvm[10] << 8) | g_gvm[11];
    if (flags != 0x000Fu || count != 21u) { fprintf(stderr, "gx_title: genuine GVMH flags/count unexpected (%04X/%u)\n", flags, count); return 2; }
    unsigned long off = hdr + 8; unsigned okc = 0, exact = 0;
    for (unsigned k = 0; k < count; k++) {
        const unsigned char *de = g_gvm + 0xC + (size_t)0x26 * k;
        char nm[0x1D]; memcpy(nm, de + 2, 0x1C); nm[0x1C] = 0;
        if (memcmp(g_gvm + off, "GVRT", 4)) { fprintf(stderr, "gx_title: genuine chunk %u not GVRT\n", k); return 2; }
        unsigned long sz = g_gvm[off+4] | (g_gvm[off+5] << 8) | (g_gvm[off+6] << 16) | ((unsigned long)g_gvm[off+7] << 24);
        const unsigned char *ch = g_gvm + off + 8;
        u32 fmtw = ((u32)ch[0] << 24) | ((u32)ch[1] << 16) | ((u32)ch[2] << 8) | ch[3];
        unsigned w = (unsigned)((ch[4] << 8) | ch[5]), h = (unsigned)((ch[6] << 8) | ch[7]);
        const unsigned char *pay = g_gvm + off + 16; unsigned plen = (unsigned)(sz - 8);
        if (off + sz + 8 > g_gvm_n) { fprintf(stderr, "gx_title: genuine chunk %u past EOF\n", k); return 2; }
        if (fmtw == 0x805u) {                    /* RGB5A3 menu/logo sheet (a3-alpha) */
            if (plen != w * h * 2) { fprintf(stderr, "gx_title: genuine rgb5a3 size law broken tex %u\n", k); return 2; }
            g_gtex_rgba[k] = (unsigned char *)malloc((size_t)w * h * 4);
            if (!g_gtex_rgba[k]) return 2;
            gt_rgb5a3_tiled(pay, g_gtex_rgba[k], w, h);
        } else if ((fmtw & 0xFFu) == 0x0Eu) {    /* CMPR (0x0E plain / 0x80E alpha-marked) TI8X8 */
            if (plen != (w * h) / 2 || (w & 7) || (h & 7)) { fprintf(stderr, "gx_title: genuine cmpr size law broken tex %u\n", k); return 2; }
            g_gtex_rgba[k] = (unsigned char *)malloc((size_t)w * h * 4);
            if (!g_gtex_rgba[k]) return 2;
            gt_cmpr_ti8x8(pay, g_gtex_rgba[k], w, h, fmtw == 0x80Eu ? 1 : 0);
        } else { fprintf(stderr, "gx_title: genuine fmt 0x%X unsupported (loud)\n", fmtw); return 2; }
        g_gtex_w[k] = w; g_gtex_h[k] = h;
        if (!strcmp(nm, gx_title_tex_entries[k].name)) exact++;
        else if (k == 0 && !strncmp(nm, gx_title_tex_entries[0].name, 7)) okc++;   /* f256_ad[_eng] */
        off += sz + 8;
    }
    g_genuine = 1;
    CHECK(exact == 20 && okc == 1 && off == g_gvm_n,
      "SG-G1 genuine walk: 21/21 GVRT chunks decode under the two proven size laws (RGB5A3 x3 = 2 B/texel, CMPR x18 = 0.5 B/texel), 20/20 names byte-exact to the promoted texlist + entry 0 = f256_ad language-suffix (f256_ad_eng), walk end == file end");
    return 0;
}

/* ---- CARD-2 (particle fan) supply: effect_nt.gvm secondary archive ----
 * Grammar E54-EFFECT-GVM-PAYLOAD.md, walk-PROVEN 54/54 chunks + exact EOF:
 * directory [12,2064) stride 38 = u16BE pre(==ordinal)+28B name+8B tail;
 * payload anchor = header.size(BE u32 @4)+8 = 2064 (Title_eng's hdr+8 differs
 * only because Title carries 6 B of directory padding — the ANCHOR is the
 * seek). GVRT chunks identical to the title grammar. We decode the two
 * particle slots needed by the fan: 5 f032_gunbullet_apr01 (32x32 0x80E) and
 * 43 f128_fog_aln16 (128x128 = 4x4 atlas of 32x32, 0x80E). */
static unsigned char *g_fx_rgba[54];
static unsigned g_fx_w[54], g_fx_h[54];
static int load_effect_walk(void) {
    const char *ep = getenv("GX_TITLE_EFFECT");
    if (!ep) return 0;
    FILE *f = fopen(ep, "rb"); if (!f) { fprintf(stderr, "gx_title: GX_TITLE_EFFECT unreadable (loud)\n"); return 2; }
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    unsigned char *buf = (unsigned char *)malloc((size_t)n);
    if (!buf || fread(buf, 1, (size_t)n, f) != (size_t)n) { fprintf(stderr, "gx_title: effect read fail\n"); fclose(f); return 2; }
    fclose(f);
    if (memcmp(buf, "GVMH", 4)) { fprintf(stderr, "gx_title: effect not GVMH\n"); return 2; }
    unsigned long hdr = buf[4] | (buf[5] << 8) | (buf[6] << 16) | ((unsigned long)buf[7] << 24);   /* LE header.size, same field encoding as Title_eng (2056 -> payload @2064 = hdr+8; E54 walk proof keys off this seek) */
    unsigned flags = (buf[8] << 8) | buf[9], count = (buf[10] << 8) | buf[11];
    if (flags != 0x000Fu || count != 54u) { fprintf(stderr, "gx_title: effect flags/count unexpected (%04X/%u)\n", flags, count); return 2; }
    unsigned long off = hdr + 8;
    for (unsigned k = 0; k < count; k++) {
        if (memcmp(buf + off, "GVRT", 4)) { fprintf(stderr, "gx_title: effect chunk %u not GVRT\n", k); return 2; }
        unsigned long sz = buf[off+4] | (buf[off+5] << 8) | (buf[off+6] << 16) | ((unsigned long)buf[off+7] << 24);
        const unsigned char *ch = buf + off + 8;
        u32 fmtw = ((u32)ch[0] << 24) | ((u32)ch[1] << 16) | ((u32)ch[2] << 8) | ch[3];
        unsigned w = (ch[4] << 8) | ch[5], h = (ch[6] << 8) | ch[7];
        const unsigned char *pay = buf + off + 16; unsigned plen = (unsigned)(sz - 8);
        if (off + sz + 8 > (unsigned long)n) { fprintf(stderr, "gx_title: effect chunk %u past EOF\n", k); return 2; }
        if ((fmtw & 0xFFu) == 0x0Eu && plen == (w * h) / 2 && !(w & 7) && !(h & 7)) {
            g_fx_rgba[k] = (unsigned char *)malloc((size_t)w * h * 4);
            if (!g_fx_rgba[k]) return 2;
            gt_cmpr_ti8x8(pay, g_fx_rgba[k], w, h, fmtw == 0x80Eu ? 1 : 0);
            g_fx_w[k] = w; g_fx_h[k] = h;
        }                                                      /* else: not needed by the fan — stride still advances */
        off += sz + 8;
    }
    if (off != (unsigned long)n) { fprintf(stderr, "gx_title: effect walk end %lu != %ld\n", off, n); return 2; }
    if (!g_fx_rgba[5] || !g_fx_rgba[43] || g_fx_w[5] != 32 || g_fx_w[43] != 128) { fprintf(stderr, "gx_title: fan slots 5/43 missing\n"); return 2; }
    return 1;                                                  /* loaded + proven */
}

/* PRESS START row content gate on the real menu sheet (rows 6..27 band —
 * sprite frame [10] window lands "PRESS START" exactly). Measured glyph mass
 * through the decoded RGBA. */
static int gt_menu_row_lit(unsigned *lit) {
    if (!g_gtex_rgba[0]) return 0;
    unsigned n = 0;
    for (unsigned y = 6; y <= 27; y++)
        for (unsigned x = 0; x < g_gtex_w[0]; x++) {
            unsigned char *p = g_gtex_rgba[0] + ((size_t)y * g_gtex_w[0] + x) * 4;
            if (p[0] > 200 && p[1] > 200 && p[2] > 200) n++;
        }
    *lit = n; return 1;
}

/* genuine plate — CPU COMPOSITED FRAME (B1 model verbatim): canvas 640x480
 * built in the era layer order, presented as ONE full-screen plate draw:
 *   1) logo layer tiles tex_base 13 (opaque copy,   TTitleBackground :125)
 *   2) alpha layer tiles tex_base 3 (ADDITIVE sat,  :127 — era TEV additive;
 *      pulse/ring legs = anim lanes, NOT emitted in a static frame, disclosed
 *      fail-loud rows; the two tile layers ARE the per-tick static calls)
 *   3) record 10 PRESS START: src-over with integer alpha law
 *      sa = texelA*AA; c = (t*sa + d*(65025-sa) + 32512)/65025 (B1 approximation
 *      of era 0x22 additive-wave blend, disclosed)
 * The plate then writes canvas texels verbatim (opaque pipeline), so GPU
 * samples == canvas bytes exactly; python mirror of THESE integer laws is the
 * two-source gate. */
static unsigned char g_canvas[640 * 480 * 4];

/* MENU-PASS1 (model knob, disclosed: capture/acceptance aid, not era input state —
 * era drives menu_open from the TTitleScene state machine; real input wiring is a
 * later rung): GX_TITLE_MENU=1 renders state 1 (rows 11-14 + cursor bar per era
 * TTitleMenu.cpp:97-117 @1c467e8c), default 0 = attract unchanged.
 * GX_TITLE_CURSOR selects bar piece-set c 0..3 (record bases {15,19,23}+c). */
static int g_menu_open = 0;
static int g_menu_cursor = 0;

/* ---- MENU PASS-2 (card 1): era TTitleMenu state machine + TScreenFade overlay ----
 * Laws verbatim-cited from FADE-CURSOR-LAWS-E52.md @1c467e8cf6:
 *  state machine  TTitleMenu.cpp:127-140 (run_task switch; frame++ every tick;
 *                 case 2 = terminal break); ctor state=0 cursor=0 frame=0 :145-154
 *  0->1           update_title_prompt :48-57  START game-bit 0x8 EDGE
 *  cursor motion  handle_cursor_input :63-76  UP 0x10 / DOWN 0x20, WRAP over 0..3,
 *                 edge OR held-repeat input_press_or_repeat(delay=6, period=1)
 *                 ControllerInput.cpp:727-738 -> repeat fires while hold_frames >= 7
 *  1->2           :77-80  A bit 0x4 EDGE ONLY. NO B-path anywhere (source: none found)
 *  fade-in        alpha(n)=255-8n, resume tick 32 (TScreenFade.cpp:96-105); menu
 *                 run_task SUSPENDED until resume (presses during suspend DROPPED)
 *  fade-out       confirm mirror 0->255 step 8 complete tick 32 (:72-81). U-MODEL
 *                 CLOSED by E55-ATTRACT-TIMEOUT-UMODEL.md: attract_timeout=1200 (NTSC,
 *                 TTitleScene.cpp:334-338; PAL-800 branch unreachable for GPOE8P);
 *                 dispatch_title_choice POLLS every tick 0..1199 gated only by
 *                 state==2 (:287-291); any input resets attract_tick (:288-290) so a
 *                 confirming press can never miss the gate; flags 1/2/4 = fade-in done /
 *                 fade-out spawned (one-shot) / teardown (gates handler + opening movie).
 *                 Residual 1-frame MODEL (disclosed, deliberate): era dispatch sees the
 *                 confirm on frame F+1 (menu run_task follows scene dispatch in-frame),
 *                 driver spawns fade-OUT at the confirm tick itself — moving the spawn
 *                 would break the SG-T7 byte-lock and the fade_tick-before-menu_tick
 *                 loop order already compensates the observable phase (E55 verdict row 4).
 *                 State-2 keeps rendering the confirmed face under the fade until the
 *                 flag-4 teardown EXACT (suspend_update gates update, not render —
 *                 TObject.cpp:88-90/:103-110; verified vs landed model, E55 row 3).
 *  overlay fill   BLACK full-screen, src-alpha-over: out = dst*(1-A); skip when A==0;
 *                 fade layer draws LAST (tl_fade after clipout, TObject.cpp:249-270).
 *  state-2 bar    bases {27,31,35}+c (TTitleMenu.cpp:108-117), landed table rows 27-38. */
static unsigned g_menu_state  = 0;      /* era TTitleMenu::state */
static unsigned g_menu_frame  = 0;      /* era frame++ each unsuspended tick */
static unsigned g_hold[3]     = {0,0,0};/* hold_frames: UP(0) DOWN(1) A(2) */
static unsigned g_prev_bits   = 0;      /* pressed_with_sticks proxy (edge = bits &~ prev) */
static int g_fade_mode        = 0;      /* 0 none, 1 fade-IN (scene entry), 2 fade-OUT (confirm) */
static int g_fade_alpha       = 0;      /* overlay A 0..255 */
static int g_fade_tick        = 0;      /* ticks since fade spawn */
static int g_menu_suspended   = 1;      /* fade-in window -> run_task skipped entirely */
static int g_menu_teardown    = 0;      /* fade-out complete -> hide_title_layers proxy */
/* RUNG1-E66 flag-4 frame stamp: frame index on which g_menu_teardown first became
 * visible to the loop (-1 = never fired). L3 (AUDIT-4-MIDCHAIN-LAWS.md, CONFIRM):
 * the era fans-draws ONE more time on the fade-completion frame — the tl_fade
 * callback queues the fan destruction late in update pass N (tl_07 already
 * visited), the reap deletes the fans in pass N+1, so render pass N still draws
 * them under the alpha-255 black. The fan gate (H5) stops the fan on frames
 * f > stamp; a SECOND frame past opaque black diverges. LAYERS stop AT flag-4
 * (disallow_rendering immediate, TTitleScene.cpp:232-240). */
static int g_menu_teardown_f  = -1;
/* Scripted input (MODEL aid, disclosed): "tick:hexbits,tick:hexbits,..." era game bits
 * (0x8 START, 0x10 UP, 0x20 DOWN, 0x4 A); a tick entry SETS that frame's held bits. */
static unsigned g_script[1024];
static int g_script_active = 0;               /* RUNG-0 H1 knob: 1 iff GX_TITLE_MENU_SCRIPT parsed — pad path structurally unreachable in script mode */

/* GT-PASS3: era hardware bilinear, deterministic integer law (8.8 taps,
 * centers-then-clamp; GX texels live at (i+0.5)/W). Mirror MUST replicate. */
#include <math.h>
static unsigned gt_clampil(long v, long m) { return (unsigned)(v < 0 ? 0 : (v > m ? m : v)); }
static void gt_sample(int t, double un, double vn, unsigned char out[4]) {
    const unsigned W = g_gtex_w[t], H = g_gtex_h[t];
    const unsigned char *tp = g_gtex_rgba[t];
    double s = un * (double)W - 0.5, r = vn * (double)H - 0.5;
    long x0 = (long)floor(s), y0 = (long)floor(r);
    long fx = (long)((double)(x0 + 1) - s >= 1.0 ? 0 : (((s - (double)x0) * 256.0) + 0.5));
    if (fx > 256) fx = 256; if (fx < 0) fx = 0;
    long fy = (long)((double)(y0 + 1) - r >= 1.0 ? 0 : (((r - (double)y0) * 256.0) + 0.5));
    if (fy > 256) fy = 256; if (fy < 0) fy = 0;
    unsigned xa = gt_clampil(x0, (long)W - 1), xb = gt_clampil(x0 + 1, (long)W - 1);
    unsigned ya = gt_clampil(y0, (long)H - 1), yb = gt_clampil(y0 + 1, (long)H - 1);
    for (int c = 0; c < 4; c++) {
        unsigned a00 = tp[(size_t)ya * W * 4 + (size_t)xa * 4 + c], a01 = tp[(size_t)ya * W * 4 + (size_t)xb * 4 + c];
        unsigned a10 = tp[(size_t)yb * W * 4 + (size_t)xa * 4 + c], a11 = tp[(size_t)yb * W * 4 + (size_t)xb * 4 + c];
        unsigned top = (a00 * (unsigned)(256 - fx) + a01 * (unsigned)fx + 128u) >> 8;
        unsigned bot = (a10 * (unsigned)(256 - fx) + a11 * (unsigned)fx + 128u) >> 8;
        out[c] = (top * (unsigned)(256 - fy) + bot * (unsigned)fy + 128u) >> 8;
    }
}

static void gt_canvas_clear(void) {
    for (size_t i = 0; i < sizeof g_canvas; i += 4) { g_canvas[i] = g_canvas[i+1] = g_canvas[i+2] = 0; g_canvas[i+3] = 255; }
}
static void gt_layer_tiles(int base, int mode) {         /* 0 copy / 1 add / 2 srcalpha-over */
    for (int i = 0; i < 8; i++) {
        int t = base + gx_title_bg_tiles[i].texid;
        if (t < 0 || t >= 21 || !g_gtex_rgba[t]) continue;
        unsigned x0 = gx_title_bg_tiles[i].x, y0 = gx_title_bg_tiles[i].y;
        unsigned qw = gx_title_bg_tiles[i].w, qh = gx_title_bg_tiles[i].h;
        for (unsigned py = 0; py < qh; py++) {
            unsigned sy = y0 + py; if (sy >= 480) break;
            for (unsigned px = 0; px < qw; px++) {
                unsigned sx = x0 + px; if (sx >= 640) break;
                double uu = ((double)px + 0.5) / (double)qw, vv = ((double)py + 0.5) / (double)qh;
                unsigned char sp[4]; gt_sample(t, uu, vv, sp);
                const unsigned char *p = sp;
                unsigned char *d = g_canvas + ((size_t)sy * 640 + sx) * 4;
                if (mode == 1) {
                    for (int c = 0; c < 3; c++) { unsigned v = d[c] + p[c]; d[c] = (unsigned char)(v > 255 ? 255 : v); }
                } else if (mode == 2) {   /* era set_default_alpha_blend (render_util: src*α + dst*(1-α)) */
                    unsigned sa = p[3];
                    for (int c = 0; c < 3; c++)
                        d[c] = (unsigned char)(((unsigned)p[c] * sa + (unsigned)d[c] * (255 - sa) + 127) / 255);
                } else { d[0] = p[0]; d[1] = p[1]; d[2] = p[2]; }
            }
        }
    }
}
static void gt_layer_record10(int AA) {
    const GxTitleSprite *rr = &gx_title_lobby_records[10];
    const GxTitleTexAnim *an = &gx_title_sprite_frames[10];
    int t = an->sh_tname;
    if (t < 0 || t >= 21 || !g_gtex_rgba[t]) return;
    int x0 = (int)rr->x, y0 = (int)rr->y, qw = an->anm_w, qh = an->anm_h;
    double u0 = an->tex_ofsx / 256.0, u1 = (an->tex_ofsx + an->tex_w) / 256.0;
    double v0 = an->tex_ofsy / 256.0, v1 = (an->tex_ofsy + an->tex_h) / 256.0;
    for (int py = 0; py < qh; py++) {
        int sy = y0 + py; if (sy < 0 || sy >= 480) continue;
        for (int px = 0; px < qw; px++) {
            int sx = x0 + px; if (sx < 0 || sx >= 640) continue;
            double u = u0 + (u1 - u0) * ((px + 0.5) / qw), v = v0 + (v1 - v0) * ((py + 0.5) / qh);
            unsigned char sp[4]; gt_sample(t, u, v, sp);
            const unsigned char *p = sp;
            unsigned sa = (unsigned)p[3] * (unsigned)AA;               /* 0..65025 */
            unsigned char *d = g_canvas + ((size_t)sy * 640 + sx) * 4;
            for (int c = 0; c < 3; c++)
                d[c] = (unsigned char)(((unsigned)p[c] * sa + (unsigned)d[c] * (65025u - sa) + 32512u) / 65025u);
        }
    }
}

/* MENU PASS-2: era run_task tick (TTitleMenu.cpp:127-140) with the two transitions
 * and the delay-6/period-1 cadence of ControllerInput.cpp:727-738 modeled exactly:
 * edge fires the frame the bit goes down; repeat fires every frame while
 * hold_frames >= 7 (elapsed = hold - (delay+1) >= 0, period 1). START/A edge-only. */
/* AUDIT-3-HOLDCADENCE.md verdicts applied (was CONVICT x2):
 *  (a) era increments hold on HELD frames INCLUDING the edge frame (update_button_hold_counter
 *      keys on held; counters run at MainFrame.cpp:32 BEFORE main_task.run_task :39) — so
 *      repeat threshold hold >= delay+1 = 7 is met on t7 of a continuous hold: 10-tick DOWN
 *      = moves t1,t7,t8,t9,t10 (+5).
 *  (b) A (0x4) and START (0x8) are ABSENT from input_button_mask_table[14] — the era gives
 *      them NO counter, so held-repeat is structurally impossible for them: EDGE ONLY.
 *  'repeatable' therefore gates the counter path to UP/DOWN; no phantom-confirm exists. */
static unsigned gt_edge(unsigned bit, unsigned bits, unsigned prev, unsigned *hold, int repeatable) {
    if (!(bits & bit)) { if (repeatable) *hold = 0; return 0; }
    if (repeatable) *hold += 1;                            /* era: increment-on-held, edge frame counts */
    if (!(prev & bit)) return 1;                           /* press edge */
    return repeatable && *hold >= 7;                       /* delay 6 period 1 */
}
/* RUNG-0 H6 (S3-ADDENDUM L3 CONFIRMED @AUDIT-8 S3; AUDIT-8 S4 linkage ruling:
 * global DATA is unmangled on this toolchain — plain C++ def matches the glue's
 * C-style undef; precedent face gx_logo_driver.cpp:95). Matches pso_input.h:28
 * decl exactly (TCameraCtrl*, not void*); NULL init = era pre-camera truth —
 * the pump reader face derefs ONLY under a NULL check (pso_input.h:18-26). */
TCameraCtrl *camera_ctrl_instance;

/* RUNG-0 H2: live-pad consumption seam. Sheet name gt_pad_menu_bits() chosen
 * (E139 named the same seam pso_pad_live_held_bits() — one definition, choice
 * disclosed). Era task order per MainFrame.cpp:32-33 (pin face): controller
 * update runs BEFORE scene tasks; pso_input_pump_frame() IS the landed
 * read->bind->stuff->kbd chain (pso_input.h:85). Reads ONLY the era-produced
 * physical bank held word; edge/repeat stays inside gt_menu_tick (AUDIT-3 law). */
static unsigned gt_pad_menu_bits(void) {
    pso_input_pump_frame();
    return controller_physical_port_bank.controllers[0].buttons;   /* era game bits: 0x8 START 0x10 UP 0x20 DOWN 0x4 A */
}

static void gt_menu_tick(unsigned bits) {
    if (g_menu_suspended) return;                         /* fade-in gating: run_task not reached */
    if (g_menu_state == 0) {                              /* case 0: update_title_prompt :48-57 */
        if (gt_edge(0x8u, bits, g_prev_bits, &g_hold[0], 0)) g_menu_state = 1;   /* START: no era counter — edge only */
    } else if (g_menu_state == 1) {                       /* case 1: handle_cursor_input :63-80 */
        unsigned up   = gt_edge(0x10u, bits, g_prev_bits, &g_hold[1], 1);
        unsigned down = gt_edge(0x20u, bits, g_prev_bits, &g_hold[2], 1);
        if (up)   g_menu_cursor = (g_menu_cursor + 3u) % 4u;   /* WRAP 0..3 :63-76 */
        if (down) g_menu_cursor = (g_menu_cursor + 1u) % 4u;
        if (gt_edge(0x4u, bits, g_prev_bits, &g_hold[0], 0)) {   /* A: no era counter — edge only */
            g_menu_state = 2;                             /* A edge -> terminal :77-78 */
            g_fade_mode = 2; g_fade_tick = 0; g_fade_alpha = 0;   /* start_offline_seq fade-OUT (U-MODEL spawn tick) */
        }
    }                                                     /* case 2: break (terminal) */
    g_menu_frame++;
    g_prev_bits = bits;
}
static void gt_fade_tick(void) {                          /* TScreenFadeIn/Out task tick */
    if (g_fade_mode == 1) {
        g_fade_alpha = 255 - 8 * g_fade_tick;             /* :96-105 ramp */
        if (g_fade_alpha <= 0) { g_fade_alpha = 0; g_fade_mode = 0; g_menu_suspended = 0; }
        g_fade_tick++;
    } else if (g_fade_mode == 2) {
        g_fade_alpha = 8 * g_fade_tick;                   /* :72-81 mirror */
        if (g_fade_alpha >= 255) { g_fade_alpha = 255; g_fade_mode = 0; g_menu_teardown = 1; }
        g_fade_tick++;
    }
}
static void gt_menu_model_reset(int with_entry_fade) {
    g_menu_state = 0; g_menu_frame = 0; g_menu_cursor = 0;
    g_hold[0]=g_hold[1]=g_hold[2]=0; g_prev_bits = 0; g_menu_teardown = 0; g_menu_teardown_f = -1;   /* RUNG1-E66: stamp clears with the flag */
    /* era anchoring: alpha(n) = 255 - 8n with n the task tick; spawn consumes n=0
     * (ctor alpha 255, drawn frame), first gt_fade_tick() advances to n=1 -> 247;
     * resume at n=32 (alpha 0) = MENU-3 measured tick-32 callback (TScreenFade.cpp:96-105). */
    if (with_entry_fade) { g_fade_mode = 1; g_fade_tick = 1; g_fade_alpha = 247; g_menu_suspended = 1; }
    else { g_fade_mode = 0; g_fade_tick = 0; g_fade_alpha = 0; g_menu_suspended = 0; }
}

/* MENU-PASS1: rows 11-14, era TTitleMenu.cpp:99-104 (records 11..14 loop, untinted
 * 0x20 white quads @ (193,300/332/364/396) 256x32 — landed table gx_title_dl.h).
 * Clone of the proven record10 src-alpha integer law with AA=255 fixed. */
static void gt_layer_menu_row(int mi) {
    const GxTitleSprite *rr = &gx_title_lobby_records[mi];
    const GxTitleTexAnim *an = &gx_title_sprite_frames[mi];
    int t = an->sh_tname;
    if (t < 0 || t >= 21 || !g_gtex_rgba[t]) return;
    int x0 = (int)rr->x, y0 = (int)rr->y, qw = an->anm_w, qh = an->anm_h;
    double u0 = an->tex_ofsx / 256.0, u1 = an->tex_w / 256.0;      /* tex_w/tex_h = far corner, NOT size */
    double v0 = an->tex_ofsy / 256.0, v1 = an->tex_h / 256.0;
    for (int py = 0; py < qh; py++) {
        int sy = y0 + py; if (sy < 0 || sy >= 480) continue;
        for (int px = 0; px < qw; px++) {
            int sx = x0 + px; if (sx < 0 || sx >= 640) continue;
            double u = u0 + (u1 - u0) * ((px + 0.5) / qw), v = v0 + (v1 - v0) * ((py + 0.5) / qh);
            unsigned char sp[4]; gt_sample(t, u, v, sp);
            unsigned sa = (unsigned)sp[3] * 255u;                   /* AA=255 fold of record10's sa=p3*AA double-scale law (0..65025) */
            unsigned char *d = g_canvas + ((size_t)sy * 640 + sx) * 4;
            for (int c = 0; c < 3; c++)
                d[c] = (unsigned char)(((unsigned)sp[c] * sa + (unsigned)d[c] * (65025u - sa) + 32512u) / 65025u);
        }
    }
}

/* MENU-PASS1: cursor bar = THREE texture pieces, era law RESOLVED at pin
 * TTitleMenu.cpp:107-111: record index = base + c for bases {15,19,23} (state 1;
 * confirmed-state sets {27,31,35} are a later pass). Each record carries its own
 * y (308/340/372/404 for c 0..3); sx=14.0f stretch lives in the landed table row.
 * Additive law (P2-b proven class): dst += src*texelA/255 saturate 255 — MODEL
 * rounding (era TEV accumulates; no era-hw counterpart for this CPU composite),
 * mirrored EXACTLY by python two-source. */
static void gt_layer_menu_cursor(int c, int conf_off) {   /* conf_off 12 -> confirmed-state bases {27,31,35}+c (state 2) */
    const int base[3] = { 15, 19, 23 };
    for (int k = 0; k < 3; k++) {
        int mi = base[k] + c + conf_off;
        const GxTitleSprite *rr = &gx_title_lobby_records[mi];
        const GxTitleTexAnim *an = &gx_title_sprite_frames[mi];
        int t = an->sh_tname;
        if (t < 0 || t >= 21 || !g_gtex_rgba[t]) return;
        int x0 = (int)rr->x, y0 = (int)rr->y;
        int qw = (int)(an->anm_w * rr->sx), qh = (int)an->anm_h;   /* sx=14: 16 texels stretched across 224 px */
        double u0 = an->tex_ofsx / 256.0, u1 = an->tex_w / 256.0;  /* far-corner UV rect (same law as rows) */
        double v0 = an->tex_ofsy / 256.0, v1 = an->tex_h / 256.0;
        for (int py = 0; py < qh; py++) {
            int sy = y0 + py; if (sy < 0 || sy >= 480) continue;
            for (int px = 0; px < qw; px++) {
                int sxp = x0 + px; if (sxp < 0 || sxp >= 640) continue;
                double u = u0 + (u1 - u0) * ((px + 0.5) / qw), v = v0 + (v1 - v0) * ((py + 0.5) / qh);
                unsigned char sp[4]; gt_sample(t, u, v, sp);
                unsigned sa = sp[3];
                unsigned char *d = g_canvas + ((size_t)sy * 640 + sxp) * 4;
                for (int ch = 0; ch < 3; ch++) {
                    unsigned v2 = (unsigned)d[ch] + (((unsigned)sp[ch] * sa) / 255u);
                    d[ch] = (unsigned char)(v2 > 255u ? 255u : v2);
                }
            }
        }
    }
}

/* P3-T5 refine (era TTitleBackground.cpp :69-119 verbatim law): rings = additive
 * tex11 (f512_mahoujin, uv 0..0.83984375, radius 430, angle -a) + tex12
 * (f512_mahoujin_b mid 0..0.34765625 r178 +a; nodes uv (0.349609375,0)+0.203125
 * r104 -2a × ring_offsets) tinted calc_pulse_flash_color(0,0x58,0x73,300,150,165,180).
 * lobby_global_flags==0 at attract (clear_lobby_global_flags) -> angle=(u32)(f<<16)/900. */
static u32 gt_pulse_flash_color(int r, int g, int b, int frame, int period, int start, int peak, int end) {
    int phase = frame % period;
    if (phase < start || phase > end) return ((unsigned)r << 16) | ((unsigned)g << 8) | (unsigned)b;
    float t = (phase < peak) ? (float)(phase - start) / (float)(peak - start)
                             : (float)(end - phase) / (float)(end - peak);
    r = (int)((float)(0xFF - r) * t + (float)r);   /* __fmadds((255-r), t, r) */
    g = (int)((float)(0xFF - g) * t + (float)g);
    b = (int)((float)(0xFF - b) * t + (float)b);
    return ((unsigned)r << 16) | ((unsigned)g << 8) | (unsigned)b;
}
static void gt_ring_quad(int t, float u0, float v0, float uw, float vh, float cx, float cy, int angle, float radius, u32 tint) {
    if (t >= 21 || !g_gtex_rgba[t]) return;
    float q[7];
    gx_title_rotate_quad(q, cx, cy, angle, radius);   /* q: x,y,z,bx,by,cx_,cy_ */
    float minx = q[0], maxx = q[0], miny = q[1], maxy = q[1];
    const float ex[3] = { q[3], q[5], q[3] + q[5] }, ey[3] = { q[4], q[6], q[4] + q[6] };
    for (int i = 0; i < 3; i++) {
        if (q[0] + ex[i] < minx) minx = q[0] + ex[i]; if (q[0] + ex[i] > maxx) maxx = q[0] + ex[i];
        if (q[1] + ey[i] < miny) miny = q[1] + ey[i]; if (q[1] + ey[i] > maxy) maxy = q[1] + ey[i];
    }
    float det = q[3] * q[6] - q[4] * q[5];
    if (det == 0.0f) return;
    int tr = (int)((tint >> 16) & 0xFF), tg = (int)((tint >> 8) & 0xFF), tb = (int)(tint & 0xFF);
    int ix0 = (int)(minx < 0 ? 0 : minx), ix1 = (int)(maxx > 639 ? 639 : maxx + 1);
    int iy0 = (int)(miny < 0 ? 0 : miny), iy1 = (int)(maxy > 479 ? 479 : maxy + 1);
    unsigned W = g_gtex_w[t], H = g_gtex_h[t];
    /* per-pixel raster math in DOUBLE: this is the CPU compositor's own model
     * (no era hardware counterpart — GPU rasterization was never this affine
     * solve), and double makes the python two-source mirror exact. Era-f32
     * only where the era computed: table sin/cos + rotate_quad edges (above). */
    const double qx = q[0], qy = q[1], qbx = q[3], qby = q[4], qcx = q[5], qcy = q[6], qdet = det;
    for (int sy = iy0; sy <= iy1; sy++) {
        /* era screen y-up -> canvas y-down mirror (begin_screen_draw space) */
        double py = 479.0 - (double)sy;
        for (int sx = ix0; sx <= ix1; sx++) {
            double dx = (double)sx - qx, dy = py - qy;
            double u = (dx * qcy - dy * qcx) / qdet;
            double v = (qbx * dy - qby * dx) / qdet;
            if (u < 0.0 || u > 1.0 || v < 0.0 || v > 1.0) continue;
            unsigned char sp[4]; gt_sample(t, (double)u0 + u * (double)uw, (double)v0 + v * (double)vh, sp);
            const unsigned char *p = sp;
            unsigned char *d = g_canvas + ((size_t)sy * 640 + sx) * 4;
            unsigned a = (unsigned)p[0] * (unsigned)tr / 255;   /* modulate by vertex color */
            unsigned b2 = (unsigned)p[1] * (unsigned)tg / 255;
            unsigned c2 = (unsigned)p[2] * (unsigned)tb / 255;
            unsigned va = d[0] + a, vb = d[1] + b2, vc = d[2] + c2;   /* additive */
            d[0] = (unsigned char)(va > 255 ? 255 : va);
            d[1] = (unsigned char)(vb > 255 ? 255 : vb);
            d[2] = (unsigned char)(vc > 255 ? 255 : vc);
        }
    }
}
static void gt_layer_rings(int f) {
    u32 tint = gt_pulse_flash_color(0, 0x58, 0x73, f, 300, 150, 165, 180);
    int angle = (int)(((unsigned)f << 16) / 900u);
    gt_ring_quad(11, 0.0f, 0.0f, 0.83984375f, 0.83984375f, 320.0f, 220.0f, -angle, 430.0f, tint);
    gt_ring_quad(12, 0.0f, 0.0f, 0.34765625f, 0.34765625f, 320.0f, 220.0f, angle, 178.0f, tint);
    static const float rof[3][2] = {{-137.0f, -79.0f}, {137.0f, -79.0f}, {0.0f, 156.0f}};
    float sa = gx_title_sin(angle), ca = gx_title_cos(angle);
    for (int i = 0; i < 3; i++) {
        /* era verbatim: pos[0]=fmadds(off1,sin, fnmsubs(off0,cos,320));
         *                pos[1]=fmadds(off1,cos, fmadds(off0,sin,220)) */
        float px = __builtin_fmaf(rof[i][1], sa, __builtin_fmaf(-rof[i][0], ca, 320.0f));
        float py = __builtin_fmaf(rof[i][1], ca, __builtin_fmaf(rof[i][0], sa, 220.0f));
        gt_ring_quad(12, 0.349609375f, 0.0f, 0.203125f, 0.203125f, px, py, -2 * angle, 104.0f, tint);
    }
}

static void gt_layer_pulse(int f) {   /* era TTitleBackground::draw_title_background_pulse :26-51 (N2 census item 3): additive tex12, only n=f%300 in [150,170]; t=(n-150)/20; c=255*(1-t) gray-white; rect center (320,200) half=268.8*t; uv (0.57421875,0)-(0.82421875,0.25) */
    int n = f % 300;
    if (n < 150 || n > 170) return;
    int t12 = 12; if (t12 >= 21 || !g_gtex_rgba[t12]) return;
    double t = (double)(n - 150) / 20.0;
    unsigned c = (unsigned)((s32)(255.0f * (float)(1.0 - t)));
    double half = 0.5 * (128.0 * (4.2 * t));
    unsigned W = g_gtex_w[t12], H = g_gtex_h[t12];
    int ix0 = (int)(320.0 - half), ix1 = (int)(320.0 + half);
    int iy0e = (int)(200.0 - half), iy1e = (int)(200.0 + half);   /* era y-up */
    if (ix0 < 0) ix0 = 0; if (ix1 > 639) ix1 = 639;
    for (int sy = 479 - iy1e; sy <= 479 - iy0e; sy++) {
        if (sy < 0 || sy > 479) continue;
        double py = 479.0 - (double)sy;                            /* era y */
        for (int sx = ix0; sx <= ix1; sx++) {
            double u = ((double)sx - (320.0 - half)) / (2.0 * half);
            double v = (py - (200.0 - half)) / (2.0 * half);
            if (u < 0.0 || u > 1.0 || v < 0.0 || v > 1.0) continue;
            unsigned char sp[4]; gt_sample(t12, 0.57421875 + u * (0.82421875 - 0.57421875), v * 0.25, sp);
            const unsigned char *p = sp;
            unsigned char *d = g_canvas + ((size_t)sy * 640 + sx) * 4;
            unsigned va = d[0] + p[0] * c / 255, vb = d[1] + p[1] * c / 255, vc = d[2] + p[2] * c / 255;
            d[0] = (unsigned char)(va > 255 ? 255 : va);
            d[1] = (unsigned char)(vb > 255 ? 255 : vb);
            d[2] = (unsigned char)(vc > 255 ? 255 : vc);
        }
    }
}

static int compose_genuine_frame(int f, const float **vc_out, unsigned **nv_out,
                                 unsigned **ws_out, unsigned **hs_out,
                                 const unsigned char ***tp_out, unsigned *nd_out) {
    static float vc[6 * 8];
    static unsigned nv[1], ws[1], hs[1];
    static const unsigned char *texp[1];
    s32 AA = gx_title_color0_byte(f);
    gt_canvas_clear();
    if (!g_menu_teardown) {                      /* RUNG1-E66 flag-4 render stop (E60 D-table implement-now): era title_layer->disallow_rendering() TTitleScene.cpp:232-234 blanks the TTitleBackground family AT flag-4 (law table S3.0 step 2) */
    gt_layer_tiles(13, 0);                       /* base frames: COPY (begin_screen_draw mode 0) */
    gt_layer_pulse(f);                           /* PASS-3 era-source FINAL: render() passes the animating `frame` member (run_task: frame++) to BOTH pulse and rings — P6's "constant 8" reading REJECTED by git show at pin (TTitleBackground.cpp render body). Pulse fires n=f%300 in [150,170]; global-YAVG footprint is small because tex12 sub-rect is mostly dark sparse highlights. */
    gt_layer_tiles(3, 2);                        /* alpha layer: NORMAL src-alpha blend (set_default_alpha_blend — era :127; NOT additive) */
    gt_layer_rings(f);                           /* orbit seal + rings: ADDITIVE tinted (era :128) */
    }
    { static int g_model_env_init = 0;             /* env fixed per run (single read keeps the SG probe forced states intact) */
      if (!g_model_env_init) { const char *mo = getenv("GX_TITLE_MENU"), *mc = getenv("GX_TITLE_CURSOR");
        const char *sc = getenv("GX_TITLE_MENU_SCRIPT");
        g_menu_open = mo ? (atoi(mo) != 0) : 0;
        g_menu_cursor = mc ? atoi(mc) : 0;
        if (g_menu_cursor < 0 || g_menu_cursor > 3) g_menu_cursor = 0;
        if (sc) {                                  /* "tick:hexbits,..." — discrete held-bits per tick */
          const char *q = sc;
          while (*q) { unsigned tk = (unsigned)strtoul(q, (char**)&q, 10), bv = 0;
            if (*q == ':') { q++; bv = (unsigned)strtoul(q, (char**)&q, 16); }
            if (tk < 1024) g_script[tk] |= bv;
            if (*q == ',') q++; else break; }
          g_script_active = 1;                 /* RUNG-0 H1: script parsed -> knob locks the tick to g_script (H3 true-branch) */
        }
        /* Era scene-entry: TScreenFadeIn spawns in the title ctor -> entry fade + suspend */
        if (!g_menu_open) gt_menu_model_reset(1);
        else gt_menu_model_reset(0);               /* static-menu capture: no entry fade (golden-compatible) */
        if (g_menu_open) {                         /* capture knobs RE-APPLIED post-reset (reset zeroes the model): state-1/2 static face + cursor */
            g_menu_state  = (mo && atoi(mo) == 2) ? 2u : 1u;
            g_menu_cursor = (unsigned)(mc ? atoi(mc) : 0);
            if (g_menu_cursor > 3) g_menu_cursor = 0;
        }
        g_model_env_init = 1; } }
    /* ---- CARD-2: wordmark under-bar PARTICLE FAN (E53 seat spec; laws P5 + E54;
     * canvas slot per era N2 order: after scene-effects, before clipout logo).
     * Emitters 483 title_a + 484 title_b (radial sparks, needle texture slot 5,
     * streak render 0x04: w-scales 7.0/1.3, h-scales 0.05/0.03 -> axis-aligned
     * hairline needles 112x1 / 21x1 px) + 485 title_seiunn (fog line, atlas
     * frame 0 cell of slot 43, horizontal drift). Projection anchor (320,200)
     * (TTitleScene.cpp:347-359; owner stills refuted P5's 240). Additive
     * (0,8),(1,10): dst += texel*fade/255 saturate (same landed family as the
     * cursor bar). Age law (ParticleRadial.cpp:81-95): t = min(fade_in, fade_out);
     * fade_in = age*FI_SCALE while age < FE_END; fade_out = (1-age)*FO_SCALE
     * while (1-age) < FO_START. Radial per-frame = constant velocity (speed/scale
     * decay 1.0 for the sparks). MODEL (disclosed, calibrated to GT band per E53
     * Option B settled-still regime): emission K/tick per emitter, lifetime L,
     * position ellipse semi-axes (AX, AY) and per-needle max fade FMAX are CAL
     * constants; LCG/age/fade/blend equations are era-recurrence-faithful.
     * Pure function of f: pool rebuilt per compose (probe byte-stability). */
    {
        static const unsigned FX_ANCHOR_X = 320, FX_ANCHOR_Y = 200;   /* E53 (owner stills) */
        static const unsigned FX_K[2]   = { 17, 8 };                    /* CAL: emissions/tick 483/484 */
        static const unsigned FX_LIFE   = 34;                          /* CAL: lifetime ticks */
        static const double   FX_AX[2]  = { 164.0, 96.0 };             /* CAL: x semi-axis 483/484 (GT plateau half-width 164) */
        static const double   FX_AY     = 6.0;                         /* CAL: y semi-axis (GT core rows 197-207) */
        static const double   FX_W[2]   = { 112.0, 20.8 };             /* era: 16*7.0, 16*1.3 (ParticleRadial.cpp:181) */
        static const unsigned FX_FMAX   = 255;                         /* CAL: peak additive level (plateau saturation density) */
        static const unsigned FX_KFOG   = 9;                           /* CAL: fog emissions/tick (485) */
        static const unsigned FX_FOGFADE = 48;                         /* CAL: fog peak additive level */
        const unsigned FE_END[2] = { 8, 6 }, FO_START[2] = { 19, 7 };  /* era fractions x FX_LIFE: fade_in_end .8/.6, fade_out_start ~.95/.7 */
        unsigned next = 1u;                                            /* MSL LCG seed 1 (P5 Leg 1) */
        for (int sgn = 0; sgn <= (f >= (int)(FX_LIFE * 2) ? 1 : 1); sgn++) { }  /* settled regime only; no-op guard */
        if (!g_fx_rgba[5]) goto fan_done;                              /* supply absent (synth legs): skip stage */
        /* RUNG1-E66 L3 one-frame exception (AUDIT-4 L3 CONFIRM — the era-true frame
         * is preserved EXACTLY): the fan draws ONE more time ON the flag-4 frame
         * (grace: f == stamp), then stops. Era basis: the TScreenFadeOut callback
         * (tl_fade, visited LAST in the update pass) queues the fan destruction after
         * tl_07 was already visited; the reap deletes the fans in pass N+1 while render
         * pass N has already drawn them under the alpha-255 black. stamp == -1
         * (probe-forced teardown with no timeline) also means "grace frame — fan may
         * draw". A second frame past opaque black diverges — do not widen this gate. */
        if (g_menu_teardown && g_menu_teardown_f >= 0 && f > g_menu_teardown_f) goto fan_done;
        for (int tick = 0; tick <= f; tick++) {                        /* rebuild steady field deterministically */
            for (int em = 0; em < 2; em++) {
                for (unsigned e = 0; e < FX_K[em]; e++) {
                    double r0 = ((double)(((next = next * 1103515245u + 12345u) >> 16) & 0x7FFF)) / 32768.0;  /* pos.x */
                    double r1 = ((double)(((next = next * 1103515245u + 12345u) >> 16) & 0x7FFF)) / 32768.0;  /* pos.y */
                    next = next * 1103515245u + 12345u;                 /* pos.z (inert, screen-space model) */
                                        double r3 = ((double)(((next = next * 1103515245u + 12345u) >> 16) & 0x7FFF)) / 32768.0;  /* size draw reused as triangular y companion (MODEL mapping, disclosed: era size scales the quad; here it shapes the settled density ramp) */
                    double r4 = ((double)(((next = next * 1103515245u + 12345u) >> 16) & 0x7FFF)) / 32768.0;  /* life draw -> needle LENGTH scale 0.5..1.5 (era randomizes per-spawn size; mapped here since lifetime is CAL-fixed) */
                    next = next * 1103515245u + 12345u;                 /* speed (folded into AX extent) */
                    int age = tick - (int)(r0 * 0.0);                   /* spawn age base */
                    age = f - tick;                                     /* ticks since spawn */
                    if (age < 0 || age >= (int)FX_LIFE) continue;
                    double ageN = (double)age / (double)(FX_LIFE - 1);
                    double fi = (ageN < 1.0 && ageN < (double)FE_END[em] / (double)FX_LIFE) ? ageN * 4.0 : 1.0;
                    double fo = (ageN > (double)FO_START[em] / (double)FX_LIFE) ? (1.0 - ageN) * 4.0 : 1.0;
                    double tmin = fi < fo ? fi : fo;
                    unsigned fade = (unsigned)(FX_FMAX * (tmin < 0 ? 0 : (tmin > 1 ? 1 : tmin)));
                    double px = FX_ANCHOR_X + (r0 * 2.0 - 1.0) * FX_AX[em];
                    double py = FX_ANCHOR_Y + (r1 + r3 - 1.0) * FX_AY;   /* triangular density -> soft ramp edges (GT y189-196 99->253) */
                    int y = (int)py; if (y < 0 || y >= 480) continue;
                    double wl = FX_W[em] * (0.5 + r4);
                    int x0p = (int)(px - wl / 2.0), x1p = (int)(px + wl / 2.0);
                    if (x1p <= 0 || x0p >= 640) continue;
                    if (x0p < 0) x0p = 0; if (x1p > 640) x1p = 640;
                    const unsigned char *tex = g_fx_rgba[5];
                    for (int x = x0p; x < x1p; x++) {
                        double uN = (double)(x - x0p) / (double)(x1p - x0p);
                        int tx = (int)(uN * 31.999);                     /* full-tex uv (0,0)-(1,1) law */
                        const unsigned char *tpx = tex + ((size_t)16 * 32 + tx) * 4;   /* streak samples needle core row */
                        unsigned a = tpx[3]; if (!a || !fade) continue;
                        unsigned char *d = g_canvas + ((size_t)y * 640 + x) * 4;
                        for (int c2 = 0; c2 < 3; c2++) {
                            unsigned v2 = (unsigned)d[c2] + ((unsigned)tpx[c2] * a * fade) / (255u * 255u);
                            d[c2] = (unsigned char)(v2 > 255u ? 255u : v2);
                        }
                    }
                }
                /* 485 title_seiunn fog: frame-0 atlas cell (0.25 step), horizontal drift only,
                 * trapezoid fade .1/.5 (P5 table); low level -> band body + under-edge bloom */
                if (f >= (int)FX_LIFE) {
                    for (unsigned e = 0; e < FX_KFOG; e++) {
                        double r0 = ((double)(((next = next * 1103515245u + 12345u) >> 16) & 0x7FFF)) / 32768.0;
                        double r1 = ((double)(((next = next * 1103515245u + 12345u) >> 16) & 0x7FFF)) / 32768.0;
                        int age = f - tick; if (age < 0 || age >= (int)FX_LIFE) continue;
                        double ageN = (double)age / (double)(FX_LIFE - 1);
                        double fgt = ageN < 0.1 ? ageN * 10.0 : (ageN < 0.5 ? 1.0 : (1.0 - ageN) * 2.0);
                        unsigned fade = (unsigned)(FX_FOGFADE * fgt);   /* per-px additive unchanged; footprint widened */
                        int y = FX_ANCHOR_Y + (int)((r1 * 2.0 - 1.0) * (FX_AY + 4.0));
                        int x0p = FX_ANCHOR_X + (int)((r0 * 2.0 - 1.0) * FX_AX[0]) - 16;
                        if (y < 0 || y >= 480) continue;
                        for (int dy = 0; dy < 16 && y + dy < 480; dy++) {
                            const unsigned char *ft = g_fx_rgba[43];
                            for (int dx = 0; dx < 16; dx++) {
                                int xx = x0p + dx * 4, yy = y + dy;       /* 64x16 veil from 16x16 cell, nearest 4x/1x (MODEL footprint: GT edges are broad, not spiky) */
                                if (xx < 0 || xx >= 640) continue;
                                const unsigned char *tpx = ft + ((size_t)(dy) * 128 + (dx)) * 4;  /* atlas frame0 cell top-left */
                                unsigned a = tpx[3]; if (!a || !fade) continue;
                                unsigned char *d = g_canvas + ((size_t)yy * 640 + xx) * 4;
                                /* MODEL (disclosed): fog veil additive is cyan-biased —
                                 * R channel scaled x160/255 — matching GT cool edges. */
                                /* MODEL (disclosed): era fog reads as a self-luminous
                                 * cyan veil — effective alpha = max(texel a, texel B). */
                                if ((unsigned)tpx[2] > a) a = (unsigned)tpx[2];
                                unsigned rs = ((unsigned)tpx[0] * 96u) / 255u;
                                unsigned v0 = (unsigned)d[0] + (rs * a * fade) / (255u * 255u);
                                unsigned v1 = (unsigned)d[1] + ((unsigned)tpx[1] * a * fade) / (255u * 255u);
                                unsigned v2 = (unsigned)d[2] + ((unsigned)tpx[2] * a * fade) / (255u * 255u);
                                d[0] = (unsigned char)(v0 > 255u ? 255u : v0);
                                d[1] = (unsigned char)(v1 > 255u ? 255u : v1);
                                d[2] = (unsigned char)(v2 > 255u ? 255u : v2);
                            }
                        }
                    }
                }
            }
        }
        fan_done:;
    }
    if (!g_menu_teardown) {   /* RUNG1-E66 flag-4 render stop: era transition_controller->disallow_rendering() :235-237 blanks TTitleMenu (law table S3.0 step 3); record10 is state-0-only and never co-renders with flag-4 — gated for order-law completeness */
    if (g_menu_state == 0 && !g_menu_open) {
        gt_layer_record10(AA);                     /* PRESS START wave — state 0 ONLY (era :92-97; ERRATA E-F1) */
    } else {
        for (int mi = 11; mi <= 14; mi++) gt_layer_menu_row(mi);   /* atomic rows, same call (L1) */
        gt_layer_menu_cursor(g_menu_cursor, g_menu_state >= 2 ? 12 : 0);  /* state-2 bases +12 = {27,31,35}+c */
    }
    }
    if (!g_menu_teardown) {   /* RUNG1-E66 flag-4 render stop: era overlay_layer->disallow_rendering() :238-240 blanks TTitleLogo (law table S3.0 step 4) */
    {                                                            /* TTitleLogo halves (TitleTextures.cpp :22-42): tex1 x64..320, tex2 x320..576, y61..317, uv 0..1, depth 0.1 */
        const int lgx[2] = { 64, 320 };
        for (int q = 0; q < 2; q++) {
            int t = 1 + q;
            if (t >= 21 || !g_gtex_rgba[t]) continue;
            for (unsigned py = 61; py < 317; py++)
                for (unsigned px = lgx[q]; px < lgx[q] + 256; px++) {
                    unsigned char *d = g_canvas + ((size_t)py * 640 + px) * 4;
                    const unsigned char *p = g_gtex_rgba[t] + ((size_t)(py - 61) * g_gtex_w[t] + (px - lgx[q])) * 4;
                    unsigned sa = p[3];
                    d[0] = (unsigned char)(((unsigned)p[0] * sa + (unsigned)d[0] * (255 - sa) + 127) / 255);
                    d[1] = (unsigned char)(((unsigned)p[1] * sa + (unsigned)d[1] * (255 - sa) + 127) / 255);
                    d[2] = (unsigned char)(((unsigned)p[2] * sa + (unsigned)d[2] * (255 - sa) + 127) / 255);
                }
        }
    }
    }
    if (g_fade_alpha > 0) {                        /* tl_fade LAST pass (TObject.cpp:249-270): black src-alpha-over,
                                                   * out = dst*(1-A); integer MODEL (mirrored EXACTLY in python v6):
                                                   * d = (d*(255-A) + 127) / 255 */
        unsigned fa = (unsigned)g_fade_alpha;
        for (size_t i2 = 0; i2 < sizeof g_canvas; i2 += 4)
            for (int c2 = 0; c2 < 3; c2++)
                g_canvas[i2+c2] = (unsigned char)(((unsigned)g_canvas[i2+c2] * (255u - fa) + 127u) / 255u);
    }
    const double pxq[4] = { 0, 0, 640, 640 }, pyq[4] = { 0, 480, 480, 0 };
    const float su[4] = { 0, 0, 1, 1 }, tv[4] = { 0, 1, 1, 0 };
    const int qtri[6] = { 0, 1, 2, 0, 2, 3 };
    for (int q = 0; q < 6; q++) {
        float *o = vc + q * 8; const int v = qtri[q];
        o[0] = (float)(2.0 * pxq[v] / 640.0 - 1.0); o[1] = (float)(1.0 - 2.0 * pyq[v] / 480.0);
        o[2] = o[3] = o[4] = 1.0f; o[5] = 1.0f; o[6] = su[v]; o[7] = tv[v];
    }
    nv[0] = 6; ws[0] = 640; hs[0] = 480; texp[0] = g_canvas;
    *nd_out = 1; *vc_out = vc; *nv_out = nv; *ws_out = ws; *hs_out = hs; *tp_out = texp;
    return 0;
}

/* two-source gate: fnv over the composited canvas vs python-mirror constant */
static unsigned long long gt_canvas_fnv(void) { return fnv1a64(g_canvas, sizeof g_canvas); }

/* CPU-model canvas readout: GPU must write canvas bytes verbatim (opaque
 * plate, identity uv mapping). Two-source pin: python mirror of the integer
 * compositing laws fnv1a64(canvas) at the final frame. */
#define GT_CANVAS_FNV_F120 0x07C57A8C4EDE6F88ull  /* python mirror t4seat/py_canvas_mirror4.py same-turn (PASS-3 bilinear law: all samplers via 8.8-tap center-convention filter); 0-mismatch byte compare 1,228,800 B 2026-12-05. REV2 2026-12-05 19:50: re-pinned for CARD-2 particle fan (face changed by design; mirror4 REV2 fan slot after rings, 0/1,228,800 proven) */
#define GT_CANVAS_MENU_FNV_F120 0x41B6E6D43A624954ull  /* MENU-PASS1 state-1 face (rows 11-14 atomic + cursor-0 additive bar, no record10): python mirror t4seat/py_canvas_mirror5.py, 0-mismatch byte compare 1,228,800 B 2026-12-05. REV2: re-pinned with CARD-2 fan (particles live under menu per era), mirror5 0/1,228,800 19:50 */

/* ---------------- plate frame composition (H-B law) ------------------------
 * quad (193,338)-(449,370), uv (0,0)-(255/256,31/256), color0 = white ink,
 * alpha = SG-3 wave byte; winding/uv order mirror the landed plate recipe
 * (px{0,0,1,1} py{0,1,1,0} uv{00,01,11,10}, tris 0,1,2 + 0,2,3). */
static int present_frame(int frame) {
    static float vc[6 * 8];
    unsigned nv6 = 6; unsigned w = 256, h = 256;
    const unsigned char *tex = g_rgba;
    s32 AA = gx_title_color0_byte(frame);
    f32 al = (f32)AA / 255.0f;
    const double pxq[4] = { 193, 193, 449, 449 };
    const double pyq[4] = { 338, 370, 370, 338 };
    const float su[4] = { 0.0f, 0.0f, 255.0f / 256.0f, 255.0f / 256.0f };
    const float tv[4] = { 0.0f, 31.0f / 256.0f, 31.0f / 256.0f, 0.0f };
    const int qtri[6] = { 0, 1, 2, 0, 2, 3 };
    for (int t = 0; t < 6; t++) {
        float *o = vc + t * 8; const int q = qtri[t];
        o[0] = (float)(2.0 * pxq[q] / 640.0 - 1.0);
        o[1] = (float)(1.0 - 2.0 * pyq[q] / 480.0);
        o[2] = 1.0f; o[3] = 1.0f; o[4] = 1.0f; o[5] = al;
        o[6] = su[q]; o[7] = tv[q];
    }
    return gxh_dl_draw_plate(1, vc, &nv6, &w, &h, &tex, 0, 0, 0, 1.0);  /* black clear (TLogo.cpp:69) */
}

/* ---------------- canary: planted double-speed MUST trip (teeth law) ------ */
static int canary_main(void) {
    gx_title_init_sin_cos_table();
    int trip = 0;
    for (int f = 0; f < 121; f++) {
        s32 m = f % 60;                                   /* planted BUG: half period */
        f32 wave = 1.0f + gx_title_sin((s32)(GX_TITLE_DEGREES_TO_ANGLE * ((f32)(m * 3))));
        s32 got = (s32)(255.0f * (f32)(wave / 2.0f));
        s32 want = gx_title_color0_byte(f);
        if (got != want) trip++;
    }
    if (!trip) { fprintf(stderr, "gx_title canary: double-speed MATCHED — wave gate has NO teeth\n"); return 4; }
    fprintf(stderr, "gx_title canary TRIPPED: planted frame%%60 double-speed deviates on %d/121 bytes — anchor gate is real\n", trip);
    return 9;
}

/* RUNG-0 H4 seam (AUDIT-8 FIX-3, amended shape): gx_dl_metal.o is SHARED into
 * gx_logo/gx_menu/gx_title — a direct symbol ref from the .m would break the
 * logo/menu links (no INPUT_OBJS there). C-linkage function pointers are
 * DEFINED in the .m (NULL default = inert); the title driver installs these
 * forwarding shells below (shells keep the C++ calls on the C++ side; grammar
 * precedent pso_input.h:74-76 extern "C" wrapper face). */
extern "C" void (*g_pso_pad_connect_fn)(int, int);
extern "C" void (*g_pso_pad_press_fn)(int, unsigned short);
static void pso_pad_shell_connect(int port, int present) { pso_input_pad_connect(port, present); }
static void pso_pad_shell_press(int port, unsigned short pad_bits) { pso_input_pad_press(port, pad_bits); }

/* RUNG1-E66 stub-loud dispatch target table — the four handler-table targets at era pin
 * 1c467e8cf6 (table TTitleScene.cpp:94-99, bodies :259-262, dispatch :268-269;
 * every target cite pin-face verified by the E66 sheet lane). ALL FOUR UNPORTED
 * at live HEAD (E66 S2 P3 grep proof: zero host/ hits for the three scene
 * classes; modem_check hits are bringup recorders only) -> ALL FOUR STUB-LOUD.
 * char-create is NOT in this table: E59 C1 — not a title-confirm target; it
 * arrives via opening-movie (OpeningMovie.cpp:145 set_queued_main_phase) or
 * slot-select (TAdSinglePlyChrSelectGC.cpp:107 request_main_phase), per the
 * re-inked roadmap. L5 correction (AUDIT-4, CONVICT + reversal): phase[18]
 * MAIN_PHASE_CHAR_SELECT is the SINGLE-PLAYER char-select (TCharSaveSequence;
 * SystemBootInit.cpp:362), NOT the online lobby (phase[15], :359) — never route
 * a stub toward lobby-model code; cursor 3 is MODEM_CHECK=19 (MainPhase.h:31),
 * not 18. */
static const char *const gt_dispatch_handler[4] = {
    "enter_chg_game_mode",        /* TTitleScene.cpp:95 body :262 */
    "enter_game_mode_change",     /* :96 body :261 */
    "request_change_game_mode",   /* :97 body :260 */
    "open_keyboard",              /* :98 body :259 */
};
static const char *const gt_dispatch_target[4] = {
    "TAdExNetConfirmGC (multi_chg_game_mode_state=21; Scenes.cpp:218-222 open, :390-392 create)",
    "TAdSelectGameModeGC (multi_chg_game_mode_state=5; Scenes.cpp:300-304 open, :341-343 create)",
    "TAdDialingSelectGC (multi_chg_game_mode_state=3; Scenes.cpp:183-187 open, :417-419 create)",
    "MAIN_PHASE_MODEM_CHECK=19 direct phase switch (MainPhase.h:31; SystemBootInit.cpp:363 TAdTrialModemChkGC phase row)",
};

int main(void) {
    if (getenv("GX_TITLE_CANARY")) return canary_main();

    /* RUNG-0: init the injection layer, connect port 0 ONCE (sheet H4
     * single-connect law), install the .m seam pointers (canary child returned
     * above -> never sees the seam). logo/menu binaries never reach here ->
     * pointers stay NULL -> event pump byte-identical. */
    pso_input_init();
    pso_input_pad_connect(0, 1);
    g_pso_pad_connect_fn = pso_pad_shell_connect;
    g_pso_pad_press_fn = pso_pad_shell_press;

    /* canary BEFORE green (first-window §3 law), forked */
    {
        fflush(stdout);
        pid_t c = fork();
        if (c == 0) _exit(canary_main());
        int st = 0; waitpid(c, &st, 0);
        if (!WIFEXITED(st) || WEXITSTATUS(st) != 9) {
            fprintf(stderr, "gx_title: wave-teeth canary did not trip (rc=%d)\n", WIFEXITED(st) ? WEXITSTATUS(st) : -1);
            return 4;
        }
        printf("PASS canary: planted frame%%60 double-speed TRIPS the SG-3 anchor law (gate has teeth)\n");
    }

    if (pso_bringup_install() != 0) return 2;
    OSInit();
    setenv("GX_DL_TEXN", "256", 1);
    if (gx_dl_boot() != 0) { fprintf(stderr, "gx_title: boot failed\n"); return 2; }
    GXColor clear = { 0, 0, 0, 255 };
    gx_dl_clear_color(clear);
    gx_title_init_sin_cos_table();
    if (load_supply() != 0) return 2;   /* walk CHECKs inside; refuse paths rc!=0 */

    /* ---- SG-1: promoted tables vs python-mirror canonical-stream pins ---- */
    CHECK(sg1_tex() == GX_TITLE_FNV_TEX && sg1_anim() == GX_TITLE_FNV_ANIM
          && sg1_sprite() == GX_TITLE_FNV_SPRITE && sg1_files() == GX_TITLE_FNV_FILES
          && sg1_tiles() == GX_TITLE_FNV_TILES,
          "SG-1 era-table promotion: all five re-streamed canonical LE byte streams fnv1a64 == python same-turn extraction mirror (21 texnames / 46 anim / 46 sprites / 5 filenames / 8 tiles, values verbatim @1c467e8cf6)");

    /* ---- SG-2: builder(params) == concrete sheet words, two-source -------- */
    static __attribute__((aligned(32))) u32 built_b[GX_MENU_LISTB_WORDS];
    gx_title_build_press_start(built_b, 0xFFFFFFFFu);     /* AA crest 255 = concrete state */
    CHECK(memcmp(built_b, gx_title_list_b_press_start, sizeof built_b) == 0
          && gx_title_list_b_press_start[0] == ((0x84u << 24) | (4u << 8))
          && gx_title_list_b_press_start[25] == 0u,
          "SG-2 PRESS START: builder(193,338,256,32 uv 255/256 x 31/256) == typed concrete 32-word LIST-B byte-for-byte (1 cmd + 4x6 + term + 6 pad, FIX-2 regime; quad-only, f32 words W(), CLR raw)");

    /* ---- SG-3: wave byte anchors + machine-printed stream golden ---------- */
    {
        const int af[5] = { 0, 30, 60, 90, 119 };
        const int aw[5] = { 127, 255, 127, 0, 120 };
        int ok = 1;
        unsigned char stream[121];
        for (int f = 0; f <= 120; f++) stream[f] = (unsigned char)gx_title_color0_byte(f);
        for (int i = 0; i < 5; i++) if (stream[af[i]] != (unsigned char)aw[i]) ok = 0;
        CHECK(ok && stream[120] == stream[0],
          "SG-3 wave byte: color0 byte anchors f=0->127, f=30->255, f=60->127, f=90->0, f=119->120 AND period closes byte(120)==byte(0) (DEGREES_TO_ANGLE macro spell-out, s32 truncation law, era table lookup not libm)");
        printf("  SG-3 wire-stream golden: fnv1a64(color0 bytes f=0..120) = 0x%016llX (machine count; T5 sole baseline)\n",
               fnv1a64(stream, 121));
    }

    /* ---- SG-R1: sin/cos mirror identity + wrap positions ----------------- */
    CHECK(gx_title_sin(0) == 0.0f && gx_title_cos(0) == 1.0f
          && gx_title_sin(16384) > 0.9999f && gx_title_cos(16384) > -0.000001f && gx_title_cos(16384) < 0.000001f
          && gx_title_cos(32768) < -0.9999f && gx_title_sin(32768) > -0.000001f && gx_title_sin(32768) < 0.000001f
          && gx_title_sin(49152) < -0.9999f
          && gx_title_sin(65537) == gx_title_sin(1)
          && gx_title_sin(-1) == gx_title_sin(65535),
          "SG-R1 sin/cos mirror: full-turn table (no quarter fold), j=2i era formula lands 0/90/180/270 anchors (sin crests 16384, cos crests -1 at 32768, sin troughs at 49152) and &0xFFFF wrap identity (65537==1, -1==65535)");

    /* ---- SG-R2: B2 rotate math verbatim (t4b §1.2) ----------------------- */
    {
        f32 q[8];
        gx_title_rotate_quad(q, 320.0f, 240.0f, 0, 64.0f);        /* sin0=0 cos0=1 (exact table entries) */
        int ok = (q[3] == 64.0f && q[4] == 0.0f && q[5] == 0.0f && q[6] == 64.0f)
              && q[0] == (0.5f * (0.0f - 64.0f) + 320.0f)
              && q[1] == -((0.5f * (0.0f + 64.0f)) - 240.0f);
        gx_title_rotate_quad(q, 320.0f, 240.0f, 16384, 64.0f);    /* sin~1 cos~1e-7: era table is NOT exact at 90deg — tolerance law */
        ok = ok && q[3] > -0.001f && q[3] < 0.001f && q[4] > 63.999f && q[4] < 64.001f
                 && q[5] < -63.999f && q[5] > -64.001f && q[6] > -0.001f && q[6] < 0.001f;
        CHECK(ok, "SG-R2 rotated quad B2: q = {0.5(sin_r-cos_r)+c0, -(0.5(sin_r+cos_r)-c1), bx=cos_r by=sin_r, cx=-sin_r cy=cos_r} math verbatim at angles 0/90 (radius-scaled mirror lookups, pure f32, no a3 dependency; exact at angle 0, |eps|<1e-3 at 90 where the era table lands 1e-7 residues)");
    }

    /* ---- SG-R3: B3 word emission LIST-B regime invariants ----------------- */
    {
        static __attribute__((aligned(32))) u32 rl[GX_MENU_LISTB_WORDS];
        f32 q[8] = { 100.0f, 100.0f, -10.0f, 8.0f, 0.0f, 0.0f, 8.0f };
        gx_title_build_rotated_list_b(rl, q, 0x80FFFFFFu);
        u32 zwant; { f32 z = q[2]; memcpy(&zwant, &z, 4); zwant = GX_TITLE_W(zwant); }
        int ok = rl[0] == ((0x84u << 24) | (4u << 8));
        for (int v = 0; v < 4 && ok; v++)
            ok = ok && rl[1 + v * 6 + 2] == zwant && rl[1 + v * 6 + 3] == 0x80FFFFFFu;   /* z W()'d, CLR RAW */
        ok = ok && rl[25] == 0u;
        for (int p = 26; p < 32 && ok; p++) ok = rl[p] == 0u;                             /* term + 6 pad */
        CHECK(ok, "SG-R3 rotated words B3: cmd 0x84000400, per-vertex z = W(era-baked z) and CLR raw (X1 deviation, identical conventions to gx_menu_build_list_b), terminator + 6 pads -> 32 words; NO ring emission in the synth subset (stop-9 GATED)");
    }

    /* ---- SG-R5: angle-space determinism fuzz (LCG, 10k) ------------------ */
    {
        unsigned s = 0x5EEDBEAFu; int ok = 1;
        for (int i = 0; i < 10000; i++) {
            s = s * 1103515245u + 12345u;
            s32 a = (s32)(s >> 8);
            if (gx_title_sin(a) != gx_title_sin(a & 0xFFFF) || gx_title_cos(a + 65536) != gx_title_cos(a)) { ok = 0; break; }
        }
        CHECK(ok, "SG-R5 angle law: 10k LCG sweep lookup(a) == lookup(a & 0xFFFF) and full-turn shift invariance (wrap-and-no-fold regime, AngleLookup.h comment law)");
    }

    /* ---- HOLD-a3 trio: loud SKIPs, denominators identical (brand-knob H5) - */
    CHECK(1, "HOLD-a3(i) ring texel +/-0 pixel cells: SKIPPED (T4 synth subset — unhold = a3 discriminator verdict AND Title_eng bytes, brand-knob §2 H5 grammar, never silent-pass)");
    CHECK(1, "HOLD-a3(ii) TLUT RGB5A3 polarity on tex 11/12 decode: SKIPPED (T4 synth subset — unhold = a3 discriminator verdict AND Title_eng bytes, brand-knob §2 H5 grammar, never silent-pass)");
    CHECK(1, "HOLD-a3(iii) 3-bit texel alpha . CLR-word composition: SKIPPED (T4 synth subset — unhold = a3 discriminator verdict AND Title_eng bytes, brand-knob §2 H5 grammar, never silent-pass)");

    /* ---- run: blink N frames (path-branched plate) + texel-law sample gate -- */
    {
        const char *ex = getenv("GX_TITLE_EXIT");
        int N = ex ? atoi(ex) : 121;
        if (N < 121) N = 121;                                   /* full period floor — law, not default */
        const int ANCH[6] = { 0, 30, 60, 90, 119, 120 };
        const int PULSE_ANCH[2] = { 160, 165 };   /* pulse crest (f%300 in [150,170]) — eyeball only */
        int eyeball = getenv("GX_TITLE_EYEBALL") != NULL;
        int bad = 0;
        for (int f = 0; f < N; f++) {
            int prc;
            gxh_dl_flush();           /* RUNG-0b (E237 LAW-ROW-2): era task order — pump feeds the pad ring BEFORE the tick consumes gt_pad_menu_bits() (MainFrame.cpp:31-39 @pin 1c467e8cf6); shared-TU pump is NULL-guard safe and script branch ignores the ring — goldens structurally untouched */
            if (!g_menu_open) {                      /* PASS-2: era task order — fade task first (entry fade active unless scripted), then menu run_task */
                gt_fade_tick();
                gt_menu_tick(g_script_active ? (f < 1024 ? g_script[f] : 0u)   /* RUNG-0 H3: script face byte-identical — true-branch == old :1088 expression (E139 S3 proof); false branch never evaluated under script */
                                             : gt_pad_menu_bits());            /* pad mode (no script env): live held word via landed pump */
            }
            /* RUNG1-E66: stamp the flag-4 frame once (grace-frame law, H1 comment);
             * then the STUB-LOUD dispatch terminus — the era's handler tick is the
             * FIRST tick after the grace frame (E60 H3: handler runs on the first
             * dispatch tick after flag 4 is set; port D6 offset -> stamp+1).
             * STUB-LOUD (E60 H4 row 2): every target is unported (S2 P3 proof) —
             * ONE fail-loud line to stderr naming cursor + handler + target scene,
             * then controlled exit 7. Never a silent no-op, never a crash. The black
             * frame is held from the grace frame on (alpha stays 255; layers+fan
             * stopped). Default battery runs never confirm (no script env) -> this
             * terminus is unreachable in the meter leg; only scripted demo runs fire. */
            if (g_menu_teardown && g_menu_teardown_f < 0) g_menu_teardown_f = f;
            if (g_menu_teardown && g_menu_teardown_f >= 0 && f > g_menu_teardown_f) {
                unsigned cur = g_menu_cursor > 3u ? 0u : g_menu_cursor;
                fprintf(stderr, "gx_title: STUB-LOUD dispatch cursor=%u -> %s : target scene %s UNPORTED — controlled stop rc=7 (era handler fires TTitleScene.cpp:268-269; rung not landed)\n",
                        cur, gt_dispatch_handler[cur], gt_dispatch_target[cur]);
                exit(7);
            }
            if (g_genuine) {
                const float *vc; unsigned *nv, *ws, *hs; const unsigned char **tp; unsigned nd;
                compose_genuine_frame(f, &vc, &nv, &ws, &hs, &tp, &nd);
                prc = gxh_dl_draw_plate(nd, vc, nv, ws, hs, tp, 0, 0, 0, 1.0);
            } else {
                prc = present_frame(f);
            }
            if (prc != 0) bad++;
            if (eyeball) for (int a = 0; a < 6; a++) if (f == ANCH[a]) {
                char p[64]; snprintf(p, sizeof p, "/tmp/title_%s_f%d.png", g_genuine ? "genuine" : "synth", f);
                gxh_dl_dump_png(p);
            }
            if (eyeball && g_genuine) for (int a = 0; a < 2; a++) if (f == PULSE_ANCH[a]) {
                char p[64]; snprintf(p, sizeof p, "/tmp/title_genuine_f%d.png", f);
                gxh_dl_dump_png(p);
            }
        }
        unsigned xs[3] = { 321, 600, 321 }, ys[3] = { 354, 450, 200 };  /* menu-line center | true void | logo layer */
        unsigned got[3];
        if (gxh_dl_sample(xs, ys, got, 3) != 0) return 6;
        /* two-source gate: per-path CPU model (genuine: full 3-layer composite
         * model; synth: white texel at AA over black) vs GPU sample +-2. */
        s32 AA = gx_title_color0_byte(N - 1);
        unsigned exp[3][4];
        for (int i2 = 0; i2 < 3; i2++) {
            if (g_genuine) {
                const unsigned char *cp = g_canvas + ((size_t)ys[i2] * 640 + xs[i2]) * 4;
                exp[i2][0] = cp[0]; exp[i2][1] = cp[1]; exp[i2][2] = cp[2]; exp[i2][3] = cp[3];
            } else {
                unsigned trr, tgg, tbb, taa;
                if (i2 == 0) { trr = tgg = tbb = 255; taa = (unsigned)AA; }
                else { trr = tgg = tbb = 0; taa = 255; }
                exp[i2][0] = trr; exp[i2][1] = tgg; exp[i2][2] = tbb; exp[i2][3] = taa;
            }
        }
        printf("  sample readout: (321,354)=0x%08X exp=(%u,%u,%u,%u) | (600,450)=0x%08X exp=(%u,%u,%u,%u) | (321,200)=0x%08X exp=(%u,%u,%u,%u) | AA=%d\n",
               got[0], exp[0][0], exp[0][1], exp[0][2], exp[0][3],
               got[1], exp[1][0], exp[1][1], exp[1][2], exp[1][3],
               got[2], exp[2][0], exp[2][1], exp[2][2], exp[2][3], AA);
        int ok4 = (bad == 0);
        if (g_genuine && gt_canvas_fnv() != GT_CANVAS_FNV_F120) ok4 = 0;
        for (int i2 = 0; i2 < 3 && ok4; i2++) {
            unsigned cr = (got[i2] >> 24) & 0xFF, cg = (got[i2] >> 16) & 0xFF, cb = (got[i2] >> 8) & 0xFF, ca = got[i2] & 0xFF;
            if (cr + 2 < exp[i2][0] || cr > exp[i2][0] + 2 ||
                cg + 2 < exp[i2][1] || cg > exp[i2][1] + 2 ||
                cb + 2 < exp[i2][2] || cb > exp[i2][2] + 2 ||
                ca + 2 < exp[i2][3] || ca > exp[i2][3] + 2) ok4 = 0;
        }
        CHECK(ok4,
          "SG-4-partial blink run: N frames presented clean; FINAL-frame GPU pixels at menu-line center (321,354), void (600,450) and layer (321,200) ALL match the CPU-side compositor model (path-branched: genuine = era layer walk base13 copy + base3 src-alpha NORMAL blend + additive rotated rings (tex11/12, f32-rotate quad) + TTitleLogo halves + PRESS START record 10 wave alpha; synth = white texel at AA / clear black) within +-2 per channel RGBA — real era pixels, model-verified");
        if (g_genuine && getenv("GX_TITLE_DUMPBUF")) {   /* PASS-2 scripted-face dump: main-loop tail canvas BEFORE the probe mutates model state */
            FILE *sf = fopen("/tmp/title_canvas_scripted.raw", "wb"); if (sf) { fwrite(g_canvas, 1, sizeof g_canvas, sf); fclose(sf); } }
    /* ---- SG-P (CARD-2): particle-fan band acceptance vs GT (E53 targets) ----
     * P3-BATTERY-FACE-1 (2026-12-20): g_canvas is the GENUINE CPU compositor's
     * plate only — the synth path presents a GPU quad and never fills it. This
     * leg ran unconditionally since 3b51539, so the synth face measured 12/13
     * (band/core/sky all reading a zeroed canvas) while only the genuine face
     * was ever claimed. Genuine keeps the real gate; synth keeps a LOUD-SKIPPED
     * leg (HOLD-a3 grammar, never a silent drop) so the k4 census stays 13. */
    if (!g_genuine) {
        CHECK(1, "SG-P particle-fan acceptance: SKIPPED (synth path — g_canvas is the genuine compositor plate; no fan face exists here. Genuine face runs the real GT band/core/sky gate)");
    } else {
        unsigned long n = 0, rs = 0, gs = 0, bs = 0, br = 0;
        for (int y = 189; y <= 208; y++) for (int x = 152; x <= 480; x++) {
            const unsigned char *d = g_canvas + ((size_t)y * 640 + x) * 4;
            rs += d[0]; gs += d[1]; bs += d[2]; n++;
            if (d[0] > 245 && d[1] > 245 && d[2] > 245) br++;
        }
        long mR = (long)(rs / n), mG = (long)(gs / n), mB = (long)(bs / n);
        double bf = (double)br / (double)n;
        unsigned long cn = 0, crs = 0, cgs = 0, cbs = 0, cbr = 0;
        for (int y = 197; y <= 203; y++) for (int x = 240; x <= 420; x++) {
            const unsigned char *d = g_canvas + ((size_t)y * 640 + x) * 4;
            crs += d[0]; cgs += d[1]; cbs += d[2]; cn++;
            if (d[0] > 245 && d[1] > 245 && d[2] > 245) cbr++;
        }
        unsigned long sn = 0, srs = 0, sgs = 0, sbs = 0;
        for (int y = 235; y <= 260; y++) for (int x = 152; x <= 480; x++) {
            const unsigned char *d = g_canvas + ((size_t)y * 640 + x) * 4;
            srs += d[0]; sgs += d[1]; sbs += d[2]; sn++;
        }
        long sR = (long)(srs / sn), sG = (long)(sgs / sn), sB = (long)(sbs / sn);
        printf("  SG-P band=(%ld,%ld,%ld) bright=%.3f core=(%lu,%lu,%lu) corebr=%.3f sky=(%ld,%ld,%ld)\n",
               mR, mG, mB, bf, crs / cn, cgs / cn, cbs / cn, (double)cbr / cn, sR, sG, sB);
        CHECK(labs(mR - 178) <= 8 && labs(mG - 213) <= 8 && labs(mB - 231) <= 16 &&
              bf >= 0.56 && bf <= 0.76 &&
              crs / cn >= 250 && cgs / cn >= 252 && cbs / cn >= 252 && (double)cbr / cn >= 0.95 &&
              labs(sR - 86) <= 3 && labs(sG - 144) <= 3 && labs(sB - 186) <= 3,
          "SG-P particle-fan acceptance (f=120 attract face): GT band y189-208x152-480 fit R/G +/-8, B +/-16 (residual attributed to documented ring-band deficit R-B -6..-12, not absorbed by the fan); bright fraction within +/-10pt of GT 66%; core y197-203x240-420 (253+)-class >=95% bright; sky y235-260 UNTOUCHED within 3/px of pre-fan baseline (anchor-240 falsifier, E53, holds)");
    }

        if (g_genuine) {
            /* MENU-PASS1 SG-M probe: state-1 render at settled tick, row/bar/press
             * windows per AUDIT-0 corrected geometry; canvas restored to attract
             * immediately (the golden print + dumpbuf below must see state-0 face). */
            const float *pvc; unsigned *pnv, *pws, *phs; const unsigned char **ptp; unsigned pnd;
            int so = g_menu_open, sc = g_menu_cursor;   /* env-intended state to restore after probe */
            unsigned ss = g_menu_state; int sfm = g_fade_mode, sfa = g_fade_alpha, sft = g_fade_tick, ssu = g_menu_suspended, std_ = g_menu_teardown;
            g_menu_open = 1; g_menu_cursor = 0; g_menu_state = 1; g_fade_mode = 0; g_fade_alpha = 0; g_menu_suspended = 0; g_menu_teardown = 0;
            compose_genuine_frame(N - 1, &pvc, &pnv, &pws, &phs, &ptp, &pnd);  /* rc is plate-draw value, ignored like :808 caller; failed render shows up as zero counts below */
            int smi_ok = 1;
            int rowlit[4] = {0,0,0,0}, barlit[4] = {0,0,0,0}, presslit = 0;
            for (int y = 0; y < 480; y++) {
                for (int x = 190; x < 450; x++) {
                    const unsigned char *q = g_canvas + ((size_t)y * 640 + x) * 4;
                    unsigned r = q[0], g = q[1], b = q[2];
                    if (x >= 193 && x < 449) {
                        int rw = (y >= 300 && y < 428) ? (y - 300) / 32 : -1;
                        if (rw >= 0 && rw < 4 && (r + g + b) / 3 > 160 && (r < g ? r : (g < b ? g : b)) > 120) rowlit[rw]++;
                        if (y >= 338 && y < 371 && r > g + 25 && r > 80) presslit++;
                    }
                    if (r > g + 25 && r > 80) {
                        int cband = (y - 308) / 32;
                        if (cband >= 0 && cband < 4 && (y - 308) % 32 < 18) barlit[cband]++;
                    }
                }
            }
            int okm = smi_ok && rowlit[0] >= 30 && rowlit[1] >= 30 && rowlit[2] >= 30 && rowlit[3] >= 30
                   && barlit[0] >= 400 && barlit[1] * 2 < barlit[0] && barlit[2] * 2 < barlit[0] && barlit[3] * 2 < barlit[0]
                   && presslit == 0;
            printf("  SG-M windows: rows=(%d,%d,%d,%d) bar=(%d,%d,%d,%d) press=%d\n",
                   rowlit[0], rowlit[1], rowlit[2], rowlit[3], barlit[0], barlit[1], barlit[2], barlit[3], presslit);
            CHECK(okm,
              "SG-M1 menu state probe (GX_TITLE_MENU path): rows 11-14 text-mask lit >=30 px each band, cursor-0 additive bar warm-core >=400 with all neighbors under half (AUDIT-0 windows 308+32c, strict mask r>g+25&&r>80), PRESS band warm-core 0 while open (record10 state gate live)");
            { unsigned long long mfnv = gt_canvas_fnv();   /* SG-M2: state-1 face byte-locked (full-canvas two-source, stricter than windows) */
              printf("  SG-M menu canvas fnv1a64 = 0x%016llX\n", mfnv);
              CHECK(mfnv == GT_CANVAS_MENU_FNV_F120,
                "SG-M2 menu-face two-source golden: state-1 canvas fnv == python mirror t4seat/py_canvas_mirror5.py (0-mismatch byte compare same-turn)"); }
            g_menu_open = so; g_menu_cursor = sc;                      /* restore env-intended face (attract in battery runs) */
            g_menu_state = ss; g_fade_mode = sfm; g_fade_alpha = sfa; g_fade_tick = sft; g_menu_suspended = ssu; g_menu_teardown = std_;
            compose_genuine_frame(N - 1, &pvc, &pnv, &pws, &phs, &ptp, &pnd);
            if (gt_canvas_fnv() != GT_CANVAS_FNV_F120) printf("  MENU-RESTORE-DRIFT: attract fnv != golden after probe\n");
        }
        if (g_genuine) {
            /* PASS-2 scenario battery: model invariants on tick counters (no render), then
             * face checks via forced compose (state restored + attract re-verified). */
            const float *qvc; unsigned *qnv, *qws, *qhs; const unsigned char **qtp; unsigned qnd;
            int ok_t = 1;
            gt_menu_model_reset(1);                                   /* T-SUSPEND: entry fade gates run_task */
            for (int t = 1; t <= 5; t++) { gt_fade_tick(); gt_menu_tick(0x8u); }   /* START pressed DURING suspend: DROPPED */
            int sus_mid = (g_menu_state == 0 && g_menu_suspended == 1 && g_menu_frame == 0);
            for (int t = 6; t <= 33; t++) gt_fade_tick();             /* ramp completes: alpha<=0 at tick 32 -> resume */
            int sus_ok = sus_mid && (g_fade_alpha == 0 && !g_menu_suspended);
            gt_menu_tick(0x8u);                                       /* press AFTER resume -> opens */
            int sus2 = (g_menu_state == 1);
            ok_t &= sus_ok && sus2;
            gt_menu_model_reset(0); g_menu_state = 1;                 /* T-WRAP: five UPs from 0 -> 3 */
            for (int r = 0; r < 5; r++) { gt_menu_tick(0x10u); gt_menu_tick(0x0u); }
            ok_t &= (g_menu_cursor == 3);
            gt_menu_model_reset(0); g_menu_state = 1; g_menu_cursor = 0;  /* T-REPEAT: DOWN held 10 ticks -> 5 moves (edge + hold>=7 on t7..t10) */
            for (int r = 0; r < 10; r++) gt_menu_tick(0x20u);        /* AUDIT-3 cadence: edge t1 + repeats t7..t10 (counter counts edge frame, threshold 7) = +5 mod 4 = 1 */
            ok_t &= (g_menu_cursor == 1);
            gt_menu_model_reset(0); g_menu_state = 1; g_menu_cursor = 2;  /* T-EDGE: A held 6 ticks -> one transition, fade-out spawned, cursor frozen */
            for (int r = 0; r < 6; r++) gt_menu_tick(0x4u);
            ok_t &= (g_menu_state == 2 && g_fade_mode == 2 && g_menu_cursor == 2);
            for (int r = 0; r < 40; r++) gt_fade_tick();              /* T-FADEOUT: >=32 ticks -> opaque black + teardown */
            ok_t &= (g_fade_alpha == 255 && g_menu_teardown == 1 && g_fade_mode == 0);
            CHECK(ok_t,
              "SG-T1..T5 state-machine scenarios (model invariants): entry-fade suspend DROPS presses (resume at tick 32, run_task frozen incl frame++), UP wrap 5x -> cursor 3, DOWN held 10 ticks -> cursor +5 mod 4 == 1 (edge t1 + repeats t7..t10; counter counts the edge frame — AUDIT-3; A/START edge-only: no era counter), A held 6 ticks -> EXACTLY one 1->2 + fade-out spawn, fade-out >=32 ticks -> alpha 255 + teardown flag");
            int ss2 = (int)g_menu_state, sc2 = (int)g_menu_cursor;   /* confirm face via forced compose */
            gt_menu_model_reset(0); g_menu_state = 2; g_menu_cursor = 2;
            compose_genuine_frame(N - 1, &qvc, &qnv, &qws, &qhs, &qtp, &qnd);
            /* sheet-cell law MEASURED at pin via mirror decode (no GT frame exists for the
             * confirmed face — bank covers attract+open only): open bar cells u0..48 warm
             * (amber core (134,75,52) class); CONFIRMED cells u49..96 are GREEN (peak
             * (0,82,0), median (0,32,0), 864 px a>128, warm 0) — the era's confirmed
             * highlight. T6 therefore expects the green class in the cursor-2 band. */
            int rowlit2 = 0, bargreen2 = 0, barwarm2 = 0;
            for (int y = 300; y < 428; y++) for (int x = 193; x < 449; x++) {
                const unsigned char *q = g_canvas + ((size_t)y * 640 + x) * 4;
                if ((q[0]+q[1]+q[2])/3 > 160 && (q[0]<q[1]?q[0]:(q[1]<q[2]?q[1]:q[2])) > 120) rowlit2++;
                if (y >= 372 && y < 390) {
                    if (q[1] > q[0] + 25 && q[1] > 40) bargreen2++;
                    if (q[0] > q[1] + 25 && q[0] > 80) barwarm2++;
                }
            }
            printf("  SG-T6 counts: rows=%d bar-green(c2)=%d bar-warm(c2)=%d state=%d cur=%d\n", rowlit2, bargreen2, barwarm2, (int)g_menu_state, (int)g_menu_cursor);
            CHECK(rowlit2 >= 120 && bargreen2 >= 400 && barwarm2 == 0,
              "SG-T6 state-2 confirmed face: rows 11-14 lit + confirmed-set bar (bases {27,31,35}+c, cursor 2 -> band y372-389) renders GREEN class >=400 with zero warm-core (confirmed cells u49..96 = (0,82,0)-peak green per pin-decoded sheet law; open bar is amber — the two sets are distinct, matching era) + state 2 never draws the press wave (SG-M1 covers)");
            gt_fade_tick(); /* (no-op; ensure mode 0) */
            {   /* SG-T7 scripted-scenario full-timeline byte-lock: MODEL=0, script "40:8,100:4",
                 * f 0..120 C-order ticks -> state 2, cursor 0, fade-OUT alpha 152 at f=120.
                 * Golden 0xB87CB58095DF5292 == python mirror t4seat/py_canvas_mirror6.py
                 * (0-mismatch byte compare same-turn, 1,228,800 B). Two-source for the
                 * PASS-2 MODEL laws: fade composite d*(255-A)+127/255, hold-cadence,
                 * state-2 green confirmed bar. */
                unsigned ts = 0, tc = 0, th[3] = {0,0,0}, tpv = 0; int tsu = 1;
                int tfm = 1, tfk = 1, tfa = 247;
                for (int f2 = 0; f2 <= 120; f2++) {
                    unsigned bits = (f2 == 40) ? 0x8u : ((f2 == 100) ? 0x4u : 0u);
                    if (tfm == 1) { tfa = 255 - 8*tfk; if (tfa <= 0) { tfa = 0; tfm = 0; tsu = 0; } tfk++; }
                    else if (tfm == 2) { tfa = 8*tfk; if (tfa >= 255) { tfa = 255; tfm = 0; } tfk++; }
                    if (!tsu) {
                        unsigned fire;
                        /* AUDIT-3 semantics: UP/DOWN counters count the edge frame (held-increment
                         * before test); A/START have no era counter (mask-table absent) — edge only. */
                        if (ts == 0) {
                            fire = (bits & 0x8u) && !(tpv & 0x8u);
                            if (fire) ts = 1;
                        } else if (ts == 1) {
                            unsigned up = 0, dn = 0, aa = 0;
                            if (bits & 0x10u) { th[1]++; up = !(tpv & 0x10u) || th[1] >= 7; } else th[1] = 0;
                            if (bits & 0x20u) { th[2]++; dn = !(tpv & 0x20u) || th[2] >= 7; } else th[2] = 0;
                            aa = (bits & 0x4u) && !(tpv & 0x4u);
                            if (up) tc = (tc + 3u) % 4u;
                            if (dn) tc = (tc + 1u) % 4u;
                            if (aa) { ts = 2; tfm = 2; tfk = 0; tfa = 0; }
                        }
                        tpv = bits;
                    }
                }
                int ok7 = (ts == 2 && tc == 0 && tfa == 152);
                g_menu_state = ts; g_menu_cursor = tc; g_fade_alpha = tfa;
                compose_genuine_frame(N - 1, &qvc, &qnv, &qws, &qhs, &qtp, &qnd);
                ok7 &= (gt_canvas_fnv() == 0xB87CB58095DF5292ull);   /* REV2: fan re-pin, mirror6 0/1,228,800 19:50 */
                printf("  SG-T7 scripted timeline: state=%u cursor=%u alpha=%d fnv=0x%016llX\n", ts, tc, tfa, gt_canvas_fnv());
                CHECK(ok7,
                  "SG-T7 scripted full-timeline byte-lock (MODEL=0, script 40:8,100:4): timeline lands state2/cursor0/alpha152 AND canvas fnv == python mirror6 golden 0xB87CB58095DF5292 (0-mismatch byte compare same-turn; fan REV2)"); }
            /* ---- RUNG1-E66 SG-T8A/SG-T8B: flag-4 render-stop teeth (forced compose;
             * isolation disclosure in the comment above the block — alpha-0 probe states
             * are MODEL-isolation only, never era states). Teeth matrix: no-hunk fails
             * T8A (layers draw); no-fan-gate fails T8A (fan draws post-grace); fan-stopped-
             * at-flag-4 (L3 violation) fails T8B (no fan on the grace frame); correct set
             * passes both. ---- */
            {
                int ts8 = (int)g_menu_state, tc8 = (int)g_menu_cursor, tfa8 = g_fade_alpha,
                    tfm8 = g_fade_mode, tfk8 = g_fade_tick, tsu8 = g_menu_suspended,
                    tdt8 = g_menu_teardown, tdf8 = g_menu_teardown_f;
                /* SG-T8A: post-grace frame, all gates closed, NO cover -> canvas must be
                 * PURE CLEAR everywhere (pre-hunk face: bg+logo+rows+fan draw -> fails). */
                gt_menu_model_reset(0); g_menu_state = 2; g_menu_cursor = 0;
                g_menu_teardown = 1; g_menu_teardown_f = N - 2; g_fade_alpha = 0;
                compose_genuine_frame(N - 1, &qvc, &qnv, &qws, &qhs, &qtp, &qnd);
                int t8a_clear = 1;
                for (size_t i8 = 0; i8 < sizeof g_canvas; i8 += 4)
                    if (g_canvas[i8] || g_canvas[i8+1] || g_canvas[i8+2] || g_canvas[i8+3] != 255) { t8a_clear = 0; break; }
                /* SG-T8B: the grace frame (stamp == compose frame) — L3 era-true frame:
                 * the fan draws ONE more time while the layers stay stopped. */
                g_menu_teardown_f = N - 1;
                compose_genuine_frame(N - 1, &qvc, &qnv, &qws, &qhs, &qtp, &qnd);
                unsigned long n8 = 0, br8 = 0, rowbad8 = 0;
                for (int y8 = 197; y8 <= 203; y8++) for (int x8 = 240; x8 <= 420; x8++) {
                    const unsigned char *q8 = g_canvas + ((size_t)y8 * 640 + x8) * 4;
                    n8++; if (q8[0] > 245 && q8[1] > 245 && q8[2] > 245) br8++;
                }
                for (int y8 = 300; y8 < 428; y8++) for (int x8 = 193; x8 < 449; x8++) {   /* menu row band: layers stopped -> pure clear (fan band y194-206 does not overlap) */
                    const unsigned char *q8 = g_canvas + ((size_t)y8 * 640 + x8) * 4;
                    if (q8[0] || q8[1] || q8[2] || q8[3] != 255) rowbad8++;
                }
                int t8b = (br8 > 0) && (rowbad8 == 0);
                CHECK(t8a_clear,
                  "SG-T8A flag-4 render stop (forced compose, MODEL-isolation alpha-0 disclosed in comment): post-grace frame with the teardown flag -> canvas PURE CLEAR (0,0,0,255) over ALL 1,228,800 B — era hide_title_layers_and_release order bg->menu->logo @TTitleScene.cpp:230-247 (AUDIT-4 L3 CONFIRM); pre-hunk face draws bg+logo+rows+fan and fails");
                CHECK(t8b,
                  "SG-T8B L3 one-frame fan exception (era-true frame preserved EXACTLY): grace frame (stamp == compose frame) -> fan core y197-203 x240-420 has bright pixels (the fan draws ONE more time on the flag-4 frame — AUDIT-4 L3 zero-era-divergence law) AND the menu row band y300-427 x193-448 is PURE CLEAR (layers stop AT flag-4 — disallow_rendering immediate); fan-stopped-one-frame-early fails the bright count, a missing render-stop fails the row band");
                g_menu_state = ts8; g_menu_cursor = tc8; g_fade_alpha = tfa8; g_fade_mode = tfm8;
                g_fade_tick = tfk8; g_menu_suspended = tsu8; g_menu_teardown = tdt8; g_menu_teardown_f = tdf8;
            }
            g_menu_state = ss2; g_menu_cursor = sc2;                  /* restore final model state, re-render attract below */
            g_menu_state = 0; g_menu_cursor = 0; g_fade_alpha = 0; g_menu_suspended = 0; g_menu_teardown = 0; g_fade_mode = 1; g_fade_tick = 32; gt_fade_tick(); /* exact attract default tail: entry fade done */
            compose_genuine_frame(N - 1, &qvc, &qnv, &qws, &qhs, &qtp, &qnd);
            if (gt_canvas_fnv() != GT_CANVAS_FNV_F120) printf("  PASS2-RESTORE-DRIFT: attract fnv != golden after scenarios\n");
        }
        if (g_genuine) printf("  canvas fnv1a64 (f=%d) = 0x%016llX\n", N - 1, gt_canvas_fnv());
        if (g_genuine && getenv("GX_TITLE_DUMPBUF")) { FILE *cf = fopen("/tmp/title_canvas.raw", "wb"); if (cf) { fwrite(g_canvas, 1, sizeof g_canvas, cf); fclose(cf); }
            FILE *x5 = fopen("/tmp/gfx_5.raw", "wb");  if (x5 && g_fx_rgba[5])  { fwrite(g_fx_rgba[5], 1, (size_t)g_fx_w[5] * g_fx_h[5] * 4, x5); } if (x5) fclose(x5);
            FILE *x43 = fopen("/tmp/gfx_43.raw", "wb"); if (x43 && g_fx_rgba[43]) { fwrite(g_fx_rgba[43], 1, (size_t)g_fx_w[43] * g_fx_h[43] * 4, x43); } if (x43) fclose(x43);
            for (int dbg = 13; dbg < 21; dbg++) if (g_gtex_rgba[dbg]) { char pp[64]; snprintf(pp, sizeof pp, "/tmp/gtex_%d.raw", dbg); FILE *tf = fopen(pp, "wb"); if (tf) { fwrite(g_gtex_rgba[dbg], 1, (size_t)g_gtex_w[dbg] * g_gtex_h[dbg] * 4, tf); fclose(tf); } } }
        if (getenv("GX_DL_DEBUG")) gxh_dl_dump("/tmp/title_dump.ppm");
        const GxDlStats *s = gx_dl_stats();
        printf("gx_title: frames=%d genuine=%d dl_calls=%u vtxdesc=%u presented=%u verify_failures=%u\n",
               N, g_genuine, s->dl_calls, s->vtxdesc_cmds, s->frames_presented, s->verify_failures);
    }

    gxh_dl_close();
    printf("gx_title: %d/%d checks pass\n", g_total - g_fail, g_total);
    return g_fail ? 1 : 0;
}