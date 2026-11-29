/* P3-R-A driver — first visible window: menu chrome on screen.
 * docs/p3-rachrome-1.md §3d drive sequence, §5 canary plan. Zero new C in
 * gx_dl.c/gx_dl_metal.m: pure host-authored BE32 word tables + drive.
 *
 * Era basis (all cites @external/pso-decomp 6b38b53837, object-level reads):
 *   interior fan       TWindowCtrlMain.cpp:490-516 draw_viewport_fill ->
 *                      TLobby_801E2F94.cpp:280 GXBegin(TRIANGLEFAN, fmt4, 4)
 *   frame bands        TWindowCtrlMain.cpp:590-626 band quads ->
 *                      TWindowSubStatusDisp_803DEE6C.cpp:49 GXBegin(0x80, 4, 4)
 *   PASSCLR substitute sheet §2: TEX0-off vertex (uv=(0,0), gx_dl.c:177) +
 *     1x1 host-synthetic WHITE RGBA8 -> tex*color0 product = color0 exactly
 *     (era PASSCLR has no TEV selector on this replay; synthetic, no disc).
 *   CI8 glyph bank     ScreenPrimitiveDraw.cpp:62-69 CI branch oracle law:
 *     gxh_pal8_clut_expand_ti8x4 (p2-oracle-1 §1/§3) with a host-synthetic
 *     fmt-3 RGBA8-carrier TLUT bank (BB-1 carrier regime, gx_logo_clut.h) —
 *     slot rebind, no new C (sheet §3d "M2").
 * Deviations honored: X1 (screen coords era-baked in words, sheet §1e);
 *   opaque chrome, no BP (B1 deferred); no separators (G1/R-c deferred).
 *
 * Exit codes (run_dl.sh grammar): 0 green | 2 boot | 3 decoder loud reject
 *   (canary children) | 4 readback mismatch / gate-no-teeth | 5 stats law |
 *   9 planted-hazard TRIPPED (canary child success).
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

/* ---- synthetic CI8 font-page fixture (no disc bytes; R-a types the wire,
 * the art is a placeholder 'T' glyph: box (8,8)-(20,26), top bar rows 8-9,
 * stem cols 13-14, ink = TLUT idx1 = (0,255,0,255), bg = idx0 = black.
 * COHERENCE LAW (single-texture replay: gxh_dl_draw uses the LAST bind for
 * the whole batch): page texel (0,0) = idx2 = WHITE. LIST-A legs decode
 * uv=(0,0) (TEX0 off, gx_dl.c:177), so the CI8 bind yields product = color0
 * exactly — the sheet §2 1x1-white PASSCLR substitute, preserved under the
 * §3d two-bind drive order. ---- */
static unsigned char g_bank[256 * 4];          /* fmt 3 RGBA8 carrier (BB-1) */
static unsigned char g_page[256 * 256];        /* TI 8x4 container bytes     */
static unsigned char g_rgba[256 * 256 * 4];    /* row-major expand output    */

static void build_ci8_fixture(void) {
    for (int i = 0; i < 256; i++) {
        unsigned char *e = g_bank + i * 4;
        if (i == 0)      { e[0]=0;   e[1]=0;   e[2]=0;   e[3]=255; }
        else if (i == 1) { e[0]=0;   e[1]=255; e[2]=0;   e[3]=255; }
        else if (i == 2) { e[0]=255; e[1]=255; e[2]=255; e[3]=255; }
        else             { e[0]=e[1]=e[2]=(unsigned char)i; e[3]=255; }
    }
    memset(g_page, 0, sizeof g_page);
    g_page[0] = 2;                             /* texel(0,0) = white sub     */
    for (int y = 8; y < 26; y++)
        for (int x = 8; x < 20; x++) {
            int ink = (y < 10) || (x == 13 || x == 14);
            size_t off = (size_t)32 * ((x >> 3) + 32 * (y >> 2)) + (size_t)8 * (y & 3) + (x & 7);
            g_page[off] = (unsigned char)(ink ? 1 : 0);
        }
    gxh_pal8_clut_expand_ti8x4(g_bank, 3, g_page, g_rgba, 256, 256);
}

/* PLANTED hazard (CH-1): LIST-B with CLR/TEX record order swapped — same
 * 6 w/v arity, parses clean; only the ±0 texel gate can see it (sheet §5). */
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

static const unsigned char g_white1x1[4] = {255, 255, 255, 255};

static void drive(void) {   /* sheet §3d drive sequence */
    gx_dl_set_texture(1, 1, g_white1x1);                    /* PASSCLR sub  */
    gx_dl_set_vtx_desc(GX_DL_VA_TEX0, 0);                   /* 4 w/v slice  */
    gx_dl_call_display_list(gx_menu_list_a, sizeof gx_menu_list_a);
    gx_dl_set_texture(256, 256, g_rgba);                    /* CI8 rebind   */
    gx_dl_set_vtx_desc(GX_DL_VA_TEX0, GX_DL_DIRECT);        /* 6 w/v slice  */
    gx_dl_call_display_list(gx_menu_list_b, sizeof gx_menu_list_b);
    gx_dl_flush();
    gx_dl_present();
    gxh_dl_flush();
}

/* ±0 sample gate: exact packed-RGBA equality (no tolerance used). */
static int sample_exact(const unsigned *xs, const unsigned *ys,
                        const unsigned *want, int n) {
    unsigned got[16];
    if (n > 16 || gxh_dl_sample(xs, ys, got, n) != 0) return -1;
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

static const unsigned g_xs[9] = {52, 170, 10,  52, 287, 170, 55, 60, 55};
static const unsigned g_ys[9] = {312, 370, 10, 370, 370, 420, 315, 320, 320};
static const unsigned g_want[9] = {
    PACK(255,255,255,255),   /* (52,312)  top cap band    = C_CAP x white */
    PACK(0,0,0,255),         /* (170,370) interior        = C_FILL x white */
    PACK(3,7,11,255),        /* (10,10)   outside         = clear          */
    PACK(255,255,255,255),   /* (52,370)  left cap band                     */
    PACK(255,255,255,255),   /* (287,370) right cap band                    */
    PACK(255,255,255,255),   /* (170,420) bottom cap band                   */
    PACK(0,255,0,255),       /* (55,315)  glyph ink texel(9,9)  x C_INK     */
    PACK(0,255,0,255),       /* (60,320)  glyph stem texel(14,14)           */
    PACK(0,0,0,255),         /* (55,320)  glyph cell bg texel(9,14)         */
};

static void drive_swap(void);

/* ---------------- canary children (GX_MENU_CANARY=1..5) ------------------ */
static int canary_main(int n) {
    if (pso_bringup_install() != 0) return 2;
    OSInit();
    setenv("GX_DL_TEXN", "256", 1);
    if (gx_dl_boot() != 0) return 2;
    GXColor clear = {3, 7, 11, 255};
    gx_dl_clear_color(clear);
    build_ci8_fixture();
    build_list_b_swap();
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
        case 4: { /* CH-1 silent same-arity reorder: parses clean, presents
                   * wrong pixels -> ±0 texel gate must catch (sheet §5) */
            drive_swap();
            unsigned got[1];
            if (gxh_dl_sample(g_xs + 6, g_ys + 6, got, 1) != 0) return 6;
            if (got[0] == g_want[6]) {
                fprintf(stderr, "gx_menu CH-1: reorder PRESENTED CORRECT — ±0 gate has NO teeth\n");
                return 4;
            }
            fprintf(stderr, "gx_menu CH-1 TRIPPED: same-arity [POS][TEX][CLR] reorder parsed clean, ±0 texel gate caught it (got %08X want %08X)\n",
                    got[0], g_want[6]);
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
        default:
            fprintf(stderr, "gx_menu: bad GX_MENU_CANARY=%d (1..5)\n", n);
            return 2;
    }
}

static void drive_swap(void) {
    gx_dl_set_texture(1, 1, g_white1x1);
    gx_dl_set_vtx_desc(GX_DL_VA_TEX0, 0);
    gx_dl_call_display_list(gx_menu_list_a, sizeof gx_menu_list_a);
    gx_dl_set_texture(256, 256, g_rgba);
    gx_dl_set_vtx_desc(GX_DL_VA_TEX0, GX_DL_DIRECT);
    gx_dl_call_display_list(g_list_b_swap, sizeof g_list_b_swap);
    gx_dl_flush();
    gx_dl_present();
    gxh_dl_flush();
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
    printf("== R-a canaries: planted-bad MUST LOUD-reject (sheet §5) ==\n");
    spawn_canary(1, 3, "vtxdesc stream past end of list (fmt=4 n=4)");
    spawn_canary(2, 3, "unhandled CP/GP cmd 0xac");   /* sheet §5 CA-2 predicted
      'unsupported prim 0xa8' (gx_dl.c:208-210); that branch is UNREACHABLE for
      vdesc words — run_words' switch (gx_dl.c:244-246) routes unknown prim
      families to the generic reject (gx_dl.c:261-262) BEFORE run_stream sees
      them. Same loud class: exit(3), code-3 grammar; disclosed, not forced. */
    spawn_canary(3, 3, "DL size not 32B aligned");
    spawn_canary(4, 9, "CH-1 TRIPPED");
    spawn_canary(5, 9, "CH-2 TRIPPED");

    if (pso_bringup_install() != 0) return 2;
    OSInit();
    setenv("GX_DL_TEXN", "256", 1);
    if (gx_dl_boot() != 0) { fprintf(stderr, "gx_menu: boot failed\n"); return 2; }
    GXColor clear = {3, 7, 11, 255};
    gx_dl_clear_color(clear);
    build_ci8_fixture();

    /* two-source word-table gate: placeholder builders vs sheet §3c concrete */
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

    drive();

    if (getenv("GX_DL_DEBUG")) gxh_dl_dump("/tmp/menu_dump.ppm");

    int bad = sample_exact(g_xs, g_ys, g_want, 9);
    CHECK(bad == 0, "R-a ±0 readback: 9/9 exact samples — caps (4 bands) white, interior black, clear (3,7,11), glyph ink/stem green, cell bg black (sheet §3d gate + texel leg)");
    gx_dl_note_verify(bad < 0 ? 1 : bad, 9);

    const GxDlStats *s = gx_dl_stats();
    printf("gx_menu: vtxdesc_cmds=%u dl_calls=%u clrpos_flushes=%u verts=%u tris=%u presented=%u verify_failures=%u\n",
           s->vtxdesc_cmds, s->dl_calls, s->clrpos_flushes, s->verts_decoded,
           s->tris_emitted, s->frames_presented, s->verify_failures);
    CHECK(s->vtxdesc_cmds == 3 && s->dl_calls == 2 && s->clrpos_flushes == 0
          && s->tris_emitted == 12 && s->frames_presented == 1
          && s->verify_failures == 0,
          "R-a stats law (sheet §3d): vtxdesc_cmds==3, dl_calls==2, clrpos_flushes==0 (no 0x98 swallow), tris_emitted==12 (fan 2 + quads 8 + glyph 2), 1 frame, 0 verify failures");

    gxh_dl_close();
    printf("== gx_menu R-a: %d/%d PASS ==\n", g_total - g_fail, g_total);
    if (g_fail) return 4;
    printf("gx_menu: PASS — first VISIBLE WINDOW CHROME: era-fan interior + QUADS frame bands + TEX0/CI8 glyph quad, zero new C in the replay\n");
    return 0;
}
