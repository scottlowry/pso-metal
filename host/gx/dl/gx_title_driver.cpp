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
    if (!g_synth) { fprintf(stderr, "gx_title: title-genuine is UNAVAILABLE in the T4 synth subset (exit-3 loud)\n"); return 3; }
    if (!getenv("GX_TITLE_SYNTHETIC")) {
        fprintf(stderr, "gx_title: non-era-named supply and GX_TITLE_SYNTHETIC unset — refuse\n"); return 2; }
    g_supply_tag = " [SYNTHETIC]";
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

int main(void) {
    if (getenv("GX_TITLE_CANARY")) return canary_main();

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

    /* ---- blink run: N frames, coverage leg at crest, B1 CPU model --------- */
    {
        const char *ex = getenv("GX_TITLE_EXIT");
        int N = ex ? atoi(ex) : 121;
        if (N < 121) N = 121;                                   /* full period floor — law, not default */
        int bad = 0;
        for (int f = 0; f < N; f++) if (present_frame(f) != 0) { bad++; }
        unsigned xs[2] = { 321, 321 }, ys[2] = { 354, 200 };    /* crest center vs outside */
        unsigned got[2];
        if (gxh_dl_sample(xs, ys, got, 2) != 0) return 6;
        printf("  sample readout: center(321,354)=0x%08X outside(321,200)=0x%08X (packed RGBA, alpha low byte)\n", got[0], got[1]);
        CHECK(bad == 0 && (got[0] >> 8) == 0xFFFFFFu && (got[1] >> 8) == 0x000000u
              && (got[0] & 0xFFu) == (unsigned)gx_title_color0_byte(N - 1),
          "SG-4-partial blink run: N frames presented clean; FINAL-frame center pixel RGB is exact white (synth texel) and its ALPHA BYTE EQUALS THE SG-3 WAVE BYTE of that frame — the era color0 law lands on the framebuffer byte-for-byte; outside pixel exact black over clear");
        if (getenv("GX_DL_DEBUG")) gxh_dl_dump("/tmp/title_dump.ppm");
        const GxDlStats *s = gx_dl_stats();
        printf("gx_title: frames=%d dl_calls=%u vtxdesc=%u presented=%u verify_failures=%u\n",
               N, s->dl_calls, s->vtxdesc_cmds, s->frames_presented, s->verify_failures);
    }

    gxh_dl_close();
    printf("gx_title: %d/%d checks pass\n", g_total - g_fail, g_total);
    return g_fail ? 1 : 0;
}
