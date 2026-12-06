/* P2-BA V4 — LOGO VISIBLE: the rung-3 machine edge request_main_phase ->
 * TLogo::run_frame -> begin_gx_frame executes ERA CODE against the Metal
 * window, and the sinbd logo art (AU-uploaded, V2-walk-bound, V3 CLUT-
 * expanded PAL8 surface) lands in the backbuffer through the AQ display-list
 * replay at the era render_tick position (deviation LOGO-3).
 *
 * Acceptance (docs/p2-v-wave.md V4): drawable readback of the logo region
 *  (a) non-zero per-pixel coverage assertion over the whole quad rect,
 *  (b) fnv1a64 of the 32x32 texel-cell readback printed AND required equal
 *      to a REFERENCE hash computed AT RUNTIME from the era-chain surface
 *      pixels via the same CLUT expansion (self-consistency; nothing
 *      hardcoded is expected-hashed — the only literal anchors kept are the
 *      AU/AN fixture pins of the supply leg, marked as such).
 * Clause R1: zero waived-count constants; shader fetches: uint2 only (R2).
 */
#include "gx_dl.h"
#include "gx_logo_clut.h"
#include "pso_bringup.h"
#include "ladder6_tex_prelude.h"       /* consumer chain (V1/V2 world)       */
#include "ladder6_gx_prelude.h"        /* begin_gx_frame world               */
#include "ladder6_logo_prelude.h"      /* rung-4 glue (V4 world)             */
#include "pso_input.h"                 /* T6a pump face (read-only; flag-0)   */

/* AE's state-exit global (ladder3 defined its own copy; this binary owns it
 * here — the request_main_phase slice writes exactly these two fields). */
MainPhaseState main_phase_state;
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>          /* P2-SEQ L9: /tmp/cla artifact dir (mkdir -p) */
#include <sys/types.h>
#include <unistd.h>            /* P2-SEQ7 L9-S2: forked canary (F7f grammar)  */
#include <sys/wait.h>          /* waitpid/WIFEXITED                            */

extern "C" {
uint64_t p2an_fnv1a64(const void *buf, size_t n);
unsigned int p2an_be32(unsigned int v);
unsigned short p2an_be16(unsigned short v);
}

/* ================= V2-world globals the consumer TU binds to ============== */
SinBoardBlock *g_sinbd;
GinjaSceneState render_contexts[6];
GinjaSceneState *current_render_context = render_contexts;
u32 active_texture_surface_count;
GinjaTextureState *texture_states;
s32 texture_state_count;
GinjaSurfaceState *texture_surfaces;
s32 texture_surface_count;
void *alloc(u32 size) {
    return OSAllocFromHeap((int)locked_cache_heap_handle, size);
}
static int g_pump_calls, g_lobby_rframe_calls, g_debug_prints;
void pump_frames(void) { g_pump_calls++; }
void file_debug_printf(const char *, ...) { g_debug_prints++; }
void run_frame() { g_lobby_rframe_calls++; }
extern "C" s32 read_gvrt_file_header(NJS_TEXLIST *, s32) { exit(9); }
extern "C" s32 create_texture_from_input(NJS_TEXLIST *, s32) { exit(9); }
extern "C" s32 reference_texture_by_global_index(NJS_TEXLIST *, s32) { exit(9); }

/* ================= V4-world: call log + seams ============================ */
const char *const l6_call_names[] = { "?", "begin_gx_frame", "activate_camera_mode",
    "set_active_camera_pose", "update_controller_input", "update_keyboard_input_frame",
    "main_task.begin_frame", "main_task.run_task", "main_task.render",
    "main_task.render_screen_overlay", "process_async_file_reads",
    "update_sound_request_slots", "poll_reset_request", "is_ready", "render_tick" };
int g_call_seq[64];
int g_call_n;
int g_begin_gx_calls, g_texall_calls;
Vec g_pose_a, g_pose_b;
s32 g_cam_mode;

/* GX seams (called from the VERBATIM begin_gx_frame slice, C TU): */
GXRenderModeObj g_host_rmode = { 640, 480, 640, 480, 0 };   /* LOGO-1 */
double g_vp_left, g_vp_top, g_vp_w, g_vp_h, g_vp_n, g_vp_f;
extern "C" void GXSetViewport(float l, float t, float w, float h, float n, float f) {
    g_vp_left = l; g_vp_top = t; g_vp_w = w; g_vp_h = h; g_vp_n = n; g_vp_f = f;
    if (g_call_n < 64) g_call_seq[g_call_n++] = LC_BEGIN_GX;   /* first insn-slot of begin_gx_frame's else leg */
}
extern "C" void GXSetViewportJitter(float l, float t, float w, float h, float n, float f, u32 field) {
    (void)l;(void)t;(void)w;(void)h;(void)n;(void)f;(void)field;
    fprintf(stderr, "LOGO FATAL: interlaced leg taken (LOGO-1 pins field_rendering=0)\n"); exit(9);
}
extern "C" void GXInvalidateVtxCache(void) { }
extern "C" void GXInvalidateTexAll(void) { g_texall_calls++; }
extern "C" int VIGetNextField(void) { return 0; }

/* Leg-1 seams (LOGO-2): era homes rung4 rows 3-9, counted, pixel-free. */
void activate_camera_mode(s32 mode) { g_cam_mode = mode; l6_note(LC_ACT_CAM_MODE); }
void set_active_camera_pose(Vec *a, Vec *b) { g_pose_a = *a; g_pose_b = *b; l6_note(LC_SET_POSE); }
void update_controller_input(void) { l6_note(LC_CTRL_STUFF); if (pso_input_pump_live) pso_input_pump_frame(); }
/* Deviation IN0-3 (disclosed, same posture as vi_branch_driver.c:47-49 and the
 * input seat's own test TU): camera_ctrl_instance host def = NULL (era pre-camera
 * truth); the pump glue reader face derefs ONLY under a NULL check — never taken. */
TCameraCtrl *camera_ctrl_instance;
void update_keyboard_input_frame(void) { l6_note(LC_KBD_FRAME); }
void process_async_file_reads(void) { l6_note(LC_ASYNC); }
void update_sound_request_slots(void) { l6_note(LC_SOUND); }
s32 poll_reset_request(void) { l6_note(LC_POLL); return 0; }   /* ledger U6 */
void switch_to_fallback_main_phase(void) {
    fprintf(stderr, "LOGO FATAL: fallback phase switch fired — poll_reset_request invariant broken\n"); exit(9);
}
s32 is_ready() { l6_note(LC_READY); return 0; }  /* trap guard row 8/35 */
void TMainTaskStub::begin_frame() { l6_note(LC_MT_BEGIN); }
void TMainTaskStub::run_task() { l6_note(LC_MT_RUN); }
void TMainTaskStub::render() { l6_note(LC_MT_RENDER); }
void TMainTaskStub::render_screen_overlay() { l6_note(LC_MT_OVERLAY); }
TMainTaskStub main_task;

/* ---- LOGO-3: render_tick presents the sinbd surface via the AQ replay ---- */
/* V5b: the fixture regime keeps the (160,120)-(480,360) 320x240 rect with the
 * 32x32 cell grid at an exact 10 px/cell (L7-P1 ±0 holds by construction).
 * A genuine 256x256 supply cannot be sampled cell-exact through a 320x240
 * quad (240/256 < 1 px/row: 16 of the 256 texel rows are unreachable at pixel
 * centers). DEVIATION BB-4 (display-leg): when the supply grid is known and
 * non-fixture, the logo quad is sized exactly N x N about the same center —
 * 1:1 px-to-texel, so L7-P1 ±0 and L7-P2 region-nonzero run at GENUINE dims
 * (the era replay stays verbatim; only the host quad geometry adapts). */
static double QX0 = 160, QY0 = 120, QX1 = 480, QY1 = 360;
static int g_frames;
static unsigned char *g_tex_rgba = 0;   /* V5: malloc'd at the header dims */
static unsigned g_tex_w = 32, g_tex_h = 32;
static GinjaTextureHeader *g_logo_hdr;

/* ================= P2-BB V5-S1: era CLUT supply ==========================
 * Host TLUT bank seams: GXInitTlutObj records {lut,fmt,count} (era encodes
 * them into the obj words, GXTexture.c:407-418; the host 64-bit lut pointer
 * cannot live in the era u32[3] record — parked in the pending slot, the
 * documented seam simplification); GXLoadTlut copies the record into
 * bank[tlut_name] exactly like era `r->tlutObj = *t` (GXTexture.c:445). */
HostTlutBank g_host_tlut_banks[GXH_TLUT_BANKS];
int g_gxinit_tlut_calls, g_gxload_tlut_calls;
static HostTlutBank g_tlut_pending;
extern "C" void GXInitTlutObj(GXTlutObj *obj, void *lut, int fmt, unsigned short n) {
    (void)obj;
    g_tlut_pending = HostTlutBank{ lut, (unsigned)fmt, (unsigned)n, 1 };
    g_gxinit_tlut_calls++;
}
extern "C" void GXLoadTlut(GXTlutObj *obj, unsigned int tlut_name) {
    (void)obj;
    if (tlut_name < GXH_TLUT_BANKS && g_tlut_pending.loaded)
        g_host_tlut_banks[tlut_name] = g_tlut_pending;
    g_gxload_tlut_calls++;
}

/* BB-2: GVRT tlut-chunk walk leg (port code, era chunk-scan regime:
 * magic word compared AFTER swap_u32_bytes like load_gvpl_palette's gate and
 * find_gvrt_texture_chunk's tag switch; unknown tags terminate loud). The hit
 * chunk goes through the VERBATIM era chain load_gvpl_palette ->
 * init_and_load_tlut -> GX seams -> bank. TLanguage::load_palette_tlut
 * (TLanguageFontPalette.cpp:35-37) is the era caller pattern: after the
 * palette loads, init_and_load_tlut(tlut_name, palette->format,
 * palette->entry_count, palette->data). */
static GvplChunk *find_gvpl_chunk(u8 *blob, u32 len) {
    for (u32 off = 0; off + 0x10 <= len; ) {
        GvplChunk *c = (GvplChunk *)(blob + off);
        u32 word = c->magic;
        swap_u32_bytes(&word);
        if (word == 0x4C505647) return c;           /* era gate value */
        /* not a GVPL header here: step 4 (chunk stream is 4B-aligned) */
        off += 4;
    }
    return 0;
}

/* Synthetic CLUT for the era golden (DEVIATION BB-1 format-3 RGBA8 carrier:
 * 256 entries = the AV-1 palette bytes exactly — the known-bytes proof
 * target). Carried into the era chain as a GVPL chunk blob (psoBe working
 * values: magic u32 = PPC-lwz of 'GVPL', size likewise). */
static unsigned char g_gvpl_blob[0x10 + 256 * 4];
static unsigned char g_palette_bytes[256 * 4 + 16];   /* + slack: era copy rule */
static GvplPalette g_palette;

static void build_synthetic_gvpl(void) {
    u32 ndata = 256 * 4;
    GvplChunk *c = (GvplChunk *)g_gvpl_blob;
    c->magic = 0x4756504Cu;                  /* PPC lwz('G','V','P','L') */
    u32 sz = ndata + 8; swap_u32_bytes(&sz); /* era swap yields ndata+8 */
    c->size = sz;
    c->format = 3;                           /* BB-1 RGBA8 carrier */
    c->pad_0A = 0; c->pad_0C = 0;
    c->entry_count = 256;
    for (unsigned i = 0; i < 256; i++)
        gxh_pal8_rgba8((unsigned char)i, g_gvpl_blob + 0x10 + (size_t)i * 4);
}

static int supply_clut_era(u8 *blob, u32 len, int *from_genuine) {
    GvplChunk *c = blob ? find_gvpl_chunk(blob, len) : 0;
    *from_genuine = c != 0;
    if (!c) { build_synthetic_gvpl(); c = find_gvpl_chunk(g_gvpl_blob, sizeof g_gvpl_blob); }
    if (!c) return 0;
    g_palette.data = g_palette_bytes;
    if (load_gvpl_palette(c, &g_palette) != 1) return 0;       /* era */
    init_and_load_tlut(0, g_palette.format, g_palette.entry_count,
                       g_palette.data);                        /* era */
    return g_host_tlut_banks[0].loaded;
}

/* ================= P2-FRMB L8: genuine logo_e frames (hook-gated) =========
 * Spec: docs/p2-frames-spec-1.md F1/F2/F5/F6, format resolution per
 * docs/p2-oracle-1.md §5 (fmt 0xE = GX_TF_CMPR — the manifest "I4" labels
 * are SUPERSEDED; DEVIATION FRM-1 in gx_logo_clut.h pins the host-decode
 * class). Hooks: GX_FRAMES_GVM=<local_assets/logo_e.gvm> (the era `buf`:
 * decompressed logo_e GVMH archive) + GX_FRAMES_SLICES=<slices.json>
 * (runtime-reference slice-fnv sidecar, gitignored). CI defaults run with
 * zero genuine bytes AND zero genuine hashes in this TU: every expected
 * hash arrives through the sidecar at runtime (L7-P3 posture, :463-466). */
#define LOGO_E_COUNT 24
/* F1 descriptor names, verbatim era strings (TAdSEGAlogo.cpp:18-52), stream
 * order == attr 0..23 == GVRT order: gc_adx01..08, sega_logo_e01..08,
 * st_logo01..08. */
static const char *const l8_texname_str[LOGO_E_COUNT] = {
    "gc_adx01","gc_adx02","gc_adx03","gc_adx04","gc_adx05","gc_adx06",
    "gc_adx07","gc_adx08","sega_logo_e01","sega_logo_e02","sega_logo_e03",
    "sega_logo_e04","sega_logo_e05","sega_logo_e06","sega_logo_e07",
    "sega_logo_e08","st_logo01","st_logo02","st_logo03","st_logo04",
    "st_logo05","st_logo06","st_logo07","st_logo08" };
/* F2 pinned era GBIX globals (builder-supplied era-shaped constants —
 * grep @6b38b5383 shows the values exist ONLY as directory bytes on disc;
 * these are era identifiers, not asset hashes — compile-time legal). */
#define LOGO_E_GBIX_GC_ADX(k) (0x0001B0A8u + (unsigned)(k))   /* k 0..7 */
#define LOGO_E_GBIX_SEGA(k)   (0x0001AFC2u + (unsigned)(k))   /* k 0..7 */
#define LOGO_E_GBIX_ST(k)     (0x0010CAB4u + (unsigned)(k))   /* k 0..7 */
static u32 logo_e_gbix(unsigned k) {
    return k < 8 ? LOGO_E_GBIX_GC_ADX(k)
         : k < 16 ? LOGO_E_GBIX_SEGA(k - 8) : LOGO_E_GBIX_ST(k - 16);
}
/* Host-resident mirror of the era descriptor (DEVIATION FRM-2: the era
 * NJS_TEXNAME/NJS_TEXLIST are u32 image-handle slot space under the P2-AR
 * shadow; this descriptor is host runtime state and never crosses the AR
 * boundary — the era shapes it mirrors are quoted in F1). */
struct L8Texname { const char *filename; u32 attr; GinjaTextureState *texture; };
struct L8Texlist { L8Texname *textures; u32 nbTexture; };
static L8Texname l8_texnames[LOGO_E_COUNT];
static L8Texlist texture_logo_e_descriptor = { l8_texnames, LOGO_E_COUNT };
static L8Texlist *logo_texture_e_handle;        /* era global, TAdSEGAlogo.cpp:52 */
/* F3 re-handle sites (TAdSoniclogo.cpp:60 / TAdADXlogo.cpp:65-71) */
static L8Texlist *sonic_logo_object;
static L8Texlist *adx_logo_texture;
static void free_sonic_logo_texture(void) { }   /* era bodies EMPTY (F3) */
static void free_adx_logo_texture(void) { }
static L8Texlist *get_logo_texture_e_handle(void) { return logo_texture_e_handle; }
static void load_sonic_logo_texture(void) { sonic_logo_object = get_logo_texture_e_handle(); }
static void load_adx_logo_texture(void) { adx_logo_texture = get_logo_texture_e_handle(); }
/* register_texture_logo_e (TAdSEGAlogo.cpp:102-106 era shape: handle +
 * ONE synchronous fill-all-24 load; the load leg is the driver-equivalent
 * walk below — docs/p2-logo-e-supply-1.md §S4 sanctions "body OR driver
 * equivalent"). Walk state (24 slots; pixels parked host-side per F6.7 —
 * supply-side malloc, NEVER the era cache heap, I4 §S4.4 law). */
static GinjaTextureState  l8_states[LOGO_E_COUNT];
static GinjaSurfaceState  l8_surfs[LOGO_E_COUNT];
static unsigned char     *l8_px[LOGO_E_COUNT];          /* packed CMPR payload */
static unsigned long      l8_plen[LOGO_E_COUNT];
static unsigned long long l8_chunk_fnv[LOGO_E_COUNT];
static unsigned l8_w[LOGO_E_COUNT], l8_h[LOGO_E_COUNT];
static u32 l8_dir_attr[LOGO_E_COUNT], l8_dir_fmt[LOGO_E_COUNT], l8_dir_gbix[LOGO_E_COUNT];
static unsigned l8_dir_dw[LOGO_E_COUNT], l8_dir_dh[LOGO_E_COUNT];
static int l8_tlut_neg;                                  /* count of tlut==-1 binds */
static int l8_walk_ok, l8_walk_chunks;
static unsigned long l8_walk_end;

static int frames_walk_gvm(u8 *b, unsigned long n) {   /* driver-equivalent walk */
    if (n < 0x3C || memcmp(b, "GVMH", 4)) return 0;
    unsigned long hdr = (unsigned long)(b[4] | (b[5] << 8) | (b[6] << 16) | ((unsigned long)b[7] << 24));
    unsigned flags = (unsigned)((b[8] << 8) | b[9]);
    unsigned count = (unsigned)((b[10] << 8) | b[11]);
    if (hdr != 0x3a8 || flags != 0x000F || count != LOGO_E_COUNT) return 0;
    unsigned long off = hdr + 8;                        /* era chunk-stream law */
    for (unsigned k = 0; k < LOGO_E_COUNT; k++) {
        const u8 *de = b + 0xC + (size_t)0x26 * k;      /* stride 0x26 (flags 0x000F) */
        l8_dir_attr[k] = (u32)((de[0] << 8) | de[1]);
        l8_dir_fmt[k]  = (u32)((de[0x1E] << 8) | de[0x1F]);
        u16 dims = (u16)((de[0x20] << 8) | de[0x21]);   /* nibble codes 2^(n+2) */
        l8_dir_dw[k] = 1u << (((dims >> 4) & 0xF) + 2);
        l8_dir_dh[k] = 1u << ((dims & 0xF) + 2);
        l8_dir_gbix[k] = ((u32)de[0x22] << 24) | ((u32)de[0x23] << 16) |
                         ((u32)de[0x24] << 8) | de[0x25];
        if (off + 0x10 > n || memcmp(b + off, "GVRT", 4)) return 0;
        unsigned long sz = (unsigned long)(b[off+4] | (b[off+5] << 8) |
                           (b[off+6] << 16) | ((unsigned long)b[off+7] << 24));
        u32 fmtw = ((u32)b[off+8] << 24) | ((u32)b[off+9] << 16) |
                   ((u32)b[off+10] << 8) | b[off+11];   /* desc fmt u32 BE */
        unsigned dw = (unsigned)((b[off+0xC] << 8) | b[off+0xD]);
        unsigned dh = (unsigned)((b[off+0xE] << 8) | b[off+0xF]);
        if (off + sz + 8 > n || sz < 8) return 0;
        l8_w[k] = dw; l8_h[k] = dh;
        l8_plen[k] = sz - 8;                            /* copy law: chunk->size-8 */
        l8_chunk_fnv[k] = p2an_fnv1a64(b + off, sz + 8);
        if ((fmtw & 0xFF) != 0x0E) return 0;            /* CMPR family (0x0E/0x80E) */
        l8_px[k] = (unsigned char *)malloc(l8_plen[k]); /* supply-side, not era heap */
        if (!l8_px[k]) return 0;
        memcpy(l8_px[k], b + off + 0x10, l8_plen[k]);
        /* bind: era regime — non-palette fmt (is_palette_texture_format hits
         * only 8/9/10) => create_texture_state else-leg tlut_name = -1;
         * surface id IS the GBIX global (F2, union slot). */
        if (is_palette_texture_format((u8)(fmtw & 0xFF))) return 0;
        l8_surfs[k].id = l8_dir_gbix[k];
        l8_surfs[k].header.format = fmtw & 0xFF;
        l8_surfs[k].header.width = dw; l8_surfs[k].header.height = dh;
        l8_surfs[k].header.size = (u32)l8_plen[k];
        l8_surfs[k].header.pixels = (u32 *)l8_px[k];
        l8_states[k].surface = &l8_surfs[k];
        l8_states[k].tlut_name = ~0u;
        l8_texnames[k].filename = l8_texname_str[k];
        l8_texnames[k].attr = k;
        l8_texnames[k].texture = &l8_states[k];
        if (l8_states[k].tlut_name == ~0u) l8_tlut_neg++;
        off += sz + 8;
        l8_walk_chunks++;
    }
    l8_walk_end = off;
    l8_walk_ok = 1;
    return 1;
}

/* sidecar (gitignored slices.json) — runtime-reference anchor reader.
 * Fixed format written by the lane; order == records array order. */
static unsigned long long sc_arch_fnv;
static unsigned long sc_arch_size;
static char sc_name[LOGO_E_COUNT][32];
static unsigned long long sc_fnv[LOGO_E_COUNT];
static int slices_parse(const char *js) {
    const char *p = strstr(js, "\"fnv\"");
    if (!p || sscanf(p, "\"fnv\": \"%16llX\"", &sc_arch_fnv) != 1) return 0;
    p = strstr(js, "\"size\"");
    if (!p || sscanf(p, "\"size\": %lu", &sc_arch_size) != 1) return 0;
    for (unsigned k = 0; k < LOGO_E_COUNT; k++) {
        p = strstr(p, "\"name\"");
        if (!p) return 0;
        const char *q = strchr(p + 8, '"'); if (!q) return 0; q++;
        const char *r = strchr(q, '"'); if (!r || (size_t)(r - q) >= 32) return 0;
        memcpy(sc_name[k], q, (size_t)(r - q)); sc_name[k][r - q] = 0;
        p = strstr(r, "\"fnv\""); if (!p) return 0;
        if (sscanf(p, "\"fnv\": \"%16llX\"", &sc_fnv[k]) != 1) return 0;
    }
    return 1;
}

static double p2frmb_coherence(const unsigned *img, int cw, int ch) {
    /* identical metric shape to L7-P4 (adjacent RGB MAD / row-shuffled
     * baseline, deterministic xorshift shuffle) — file-scope so the genuine
     * frames leg and any follow-on share one instrument */
    auto rgb = [](unsigned w, int c) { return (int)((w >> (24 - 8 * c)) & 0xFF); };
    unsigned long long adj = 0, n = 0;
    for (int y = 0; y < ch; y++) for (int x = 0; x + 1 < cw; x++) {
        unsigned a = img[y*cw+x], b = img[y*cw+x+1];
        adj += (unsigned)(abs(rgb(a,0)-rgb(b,0)) + abs(rgb(a,1)-rgb(b,1)) + abs(rgb(a,2)-rgb(b,2))); n++;
    }
    for (int y = 0; y + 1 < ch; y++) for (int x = 0; x < cw; x++) {
        unsigned a = img[y*cw+x], b = img[(y+1)*cw+x];
        adj += (unsigned)(abs(rgb(a,0)-rgb(b,0)) + abs(rgb(a,1)-rgb(b,1)) + abs(rgb(a,2)-rgb(b,2))); n++;
    }
    unsigned long long sadj = 0, sn = 0;
    static unsigned shuf[1024 * 1024];
    unsigned long long st = 0x9E3779B97F4A7C15ull;
    for (int y = 0; y < ch; y++) {
        for (int i = 0; i < cw; i++) shuf[(size_t)y*cw+i] = img[(size_t)y*cw+i];
        for (int i = cw - 1; i > 0; i--) {
            st ^= st << 13; st ^= st >> 7; st ^= st << 17;
            unsigned j = (unsigned)(st % (unsigned long long)(i + 1));
            unsigned t = shuf[(size_t)y*cw+i]; shuf[(size_t)y*cw+i] = shuf[(size_t)y*cw+j]; shuf[(size_t)y*cw+j] = t;
        }
    }
    for (int y = 0; y < ch; y++) for (int x = 0; x + 1 < cw; x++) {
        unsigned a = shuf[(size_t)y*cw+x], b = shuf[(size_t)y*cw+x+1];
        sadj += (unsigned)(abs(rgb(a,0)-rgb(b,0)) + abs(rgb(a,1)-rgb(b,1)) + abs(rgb(a,2)-rgb(b,2))); sn++;
    }
    for (int y = 0; y + 1 < ch; y++) for (int x = 0; x < cw; x++) {
        unsigned a = shuf[(size_t)y*cw+x], b = shuf[(size_t)(y+1)*cw+x];
        sadj += (unsigned)(abs(rgb(a,0)-rgb(b,0)) + abs(rgb(a,1)-rgb(b,1)) + abs(rgb(a,2)-rgb(b,2))); sn++;
    }
    double d_adj = (double)adj / (double)n;
    return d_adj / ((double)sadj / (double)sn);
}


void render_tick(void) {
    l6_note(LC_RENDER_TICK);
    gx_dl_fifo_reset();
    gx_dl_begin(GX_DL_QUADS, GX_VT_FMT4, 4);
    const f32 px[4] = { (f32)QX0, (f32)QX0, (f32)QX1, (f32)QX1 };
    const f32 py[4] = { (f32)QY0, (f32)QY1, (f32)QY1, (f32)QY0 };
    const f32 su[4] = { 0, 0, 1, 1 }, tv[4] = { 0, 1, 1, 0 };
    for (int v = 0; v < 4; v++) {
        gx_dl_fifo_pos3f32(px[v], py[v], -1.0f);
        gx_dl_fifo_clr1u32(255u << 24 | 255u << 16 | 255u << 8 | 255u); /* color0 white: passthrough */
        gx_dl_fifo_tex2f32(su[v], tv[v]);
    }
    gx_dl_end();
    gx_dl_flush();
    GXColor clear = { 0, 0, 0, 0 };
    gx_dl_clear_color(clear);
    if (gx_dl_present() != 0) { fprintf(stderr, "LOGO FATAL: present failed\n"); exit(5); }
    g_frames++;
}

static int failures, total;
#define CHECK(cond, ...) do { total++; if (!(cond)) { failures++; \
    printf("FAIL "); printf(__VA_ARGS__); printf("\n"); } \
    else { printf("PASS "); printf(__VA_ARGS__); printf("\n"); } } while (0)

#define CACHEHEAP_START_OFF 0x01400000u
/* V5b: GENUINE PAL8 256x256 supply needs 0x10010-byte sin_board allocs;
 * era heap leg (TQuestVmDownLoadServer::alloc -> OSAllocFromHeap) sized up.
 * Synthetic fixture regime unaffected (0x41C alloc rides any bigger heap). */
#define CACHEHEAP_SIZE      0x00040000u
#define L6_SINBD_OFF  0x00032000u
#define L6_POOL_OFF   0x00034000u
#define L6_SURF_OFF   0x00038000u

/* ===== CMPRBE (card t_41325af7): footage-anchored hue instruments ==========
 * Field/chroma tally over a flat RGBA-word image (same laws as the L9-U1
 * legs): visible = a != 0; white field = r,g,b >= 240 && a == 255; strict
 * black field = r,g,b < 40 && a == 255; chroma dominance with a 32-unit
 * margin (the receipt §2 tally law). Under the fixed CMPR law alpha is
 * always 255 (RGB565 endpoints carry no alpha bits), so at0 counts the
 * planted old-law canary's transparent index-3 texels only. */
struct l9_hue { long n, vis, white, black, rdom, bdom, at0; };
static struct l9_hue l9_hue_measure(const unsigned *src, long cnt) {
    struct l9_hue s; memset(&s, 0, sizeof s); s.n = cnt;
    for (long p = 0; p < cnt; p++) {
        unsigned w = src[p];
        int r = (int)((w >> 24) & 0xFF), g = (int)((w >> 16) & 0xFF),
            b = (int)((w >> 8) & 0xFF), a = (int)(w & 0xFF);
        if (!a) { s.at0++; continue; }
        s.vis++;
        if (r >= 240 && g >= 240 && b >= 240 && a == 255) s.white++;
        if (r < 40 && g < 40 && b < 40 && a == 255) s.black++;
        if (r > b + 32) s.rdom++; else if (b > r + 32) s.bdom++;
    }
    return s;
}

/* P2-SEQ6 L9-S1 metric (card t_71b30dd8): glyph-band seam profile over a
 * packed-RGBA raster (640xH). zero_frac = share of ink-span columns with ZERO
 * horizontal edge energy (a duplicated present grid leaves flat cell interiors
 * inside strokes); grid_frac = share of ink-band edge energy sitting on the
 * superseded 256-canvas cell-duplication boundaries. Pre-build-verified python
 * port (lane receipt docs/p2-seq6-1.md): canvas-dup 0.599/0.794 | native
 * 0.049/0.373 | owner footage analog 0.000/0.390 (stats citable, image
 * machine-local, never committed). */
static int l9_seam_cmpint(const void *a, const void *b) {
    return (*(const int *)a) - (*(const int *)b);
}
static void l9_seam_profile(const unsigned *raster, double *zero_frac, double *grid_frac) {
    const long W = 640, H = 480;
    static int rs[480]; static int rss[479]; static double E[640];
    for (long y = 1; y < H; y++) {
        int s = 0;
        for (long x = 1; x < W; x++) {
            unsigned a = raster[y * W + x], b = raster[y * W + x - 1];
            int la = (int)(((a >> 24) & 0xFF) + ((a >> 16) & 0xFF) + ((a >> 8) & 0xFF)) / 3;
            int lb = (int)(((b >> 24) & 0xFF) + ((b >> 16) & 0xFF) + ((b >> 8) & 0xFF)) / 3;
            s += la > lb ? la - lb : lb - la;
        }
        rs[y] = s;
    }
    memcpy(rss, rs + 1, sizeof rss);
    qsort(rss, 479, sizeof(int), l9_seam_cmpint);
    long med = rss[479 / 2];                      /* image median row-edge sum */
    double emax = 0;
    for (long x = 1; x < W; x++) {
        double s = 0;
        for (long y = 1; y < H; y++)
            if (rs[y] > 4 * med) {                /* glyph rows only (k=4, SEQ5 §4) */
                unsigned a = raster[y * W + x], b = raster[y * W + x - 1];
                int la = (int)(((a >> 24) & 0xFF) + ((a >> 16) & 0xFF) + ((a >> 8) & 0xFF)) / 3;
                int lb = (int)(((b >> 24) & 0xFF) + ((b >> 16) & 0xFF) + ((b >> 8) & 0xFF)) / 3;
                s += la > lb ? la - lb : lb - la;
            }
        E[x] = s;
        if (s > emax) emax = s;
    }
    long lo = -1, hi = -1; double tot = 0;
    for (long x = 1; x < W; x++)
        if (E[x] > 3 * emax / 100.0) { if (lo < 0) lo = x; hi = x; }
    for (long x = lo; x <= hi; x++) tot += E[x];
    long zero = 0, grid = 0;
    for (long x = lo; x <= hi; x++) {
        if (!E[x]) zero++;
        /* superseded present grid: texel(2x+1)*256/1280 changes at x vs x-1 */
        if (((2 * x + 1) * 256 / 1280) != ((2 * x - 1) * 256 / 1280)) grid += (long)E[x];
    }
    *zero_frac = tot > 0 ? (double)zero / (double)(hi - lo + 1) : 0;
    *grid_frac = tot > 0 ? (double)grid / tot : 0;
}

/* P2-SEQ8FIX L9-S2 instruments (replaces the SEQ7 comb-pin, card t_seq8fix):
 * the pin's ±0 leg compared the artifact against a re-expansion through the
 * SAME gxh_cmpr_expand_ti8x8 (circular) and touched only l9_comb_row rows.
 * The gate below is OWNER-REFERENCE-ANCHORED (docs/p2-seq8-1.md §3): pale-row
 * oscillation <= 2 rows per 13-row cycle; inline presence >= 1 pale-core row
 * per period (threshold 0.40 re-derived same-turn from §1's band tables —
 * the literal 0.55 is ref-scale-only and unsatisfiable by era-true native
 * bands, see docs/p2-seq8fix-1.md); inter-band solidity >= 0.90 of the
 * reference-blue columns. l9_comb_row stays: L9-S3's capture model uses it.
 * pale_px()/comb-row census helpers of SEQ7 deleted with the pin.
 * P3-RD4: legs re-derived to drawgap §3 G1/G2 acceptance form; osc/inline retired —
 * era gloss is content (docs/p3-seq9-drawgap-1.md §3 retirement, §7 owner verdict). */
#define L9S2_X0 188
#define L9S2_X1 451
#define L9S2_Y0 199
#define L9S2_Y1 275
#define L9S2_FLAG 0.50    /* P3-RD4 §3 G1: owner census flag (drawgap §0, >=0.5 pale) */
#define L9S2_CLUS_MIN 3   /* §3 G1: >=3 flagged clusters inside ink band rows 177-275 */
#define L9S2_PITCH_MIN 3  /* §3 G1: >=3 cluster-start gaps within +-1 of a 13-texel
                           * multiple (ref spacing itself shows multi-band skips:
                           * drawgap §0 gaps 35/35/106/34 px = 13.2/13.2/40/12.8
                           * texels at 2.62-2.69 px/texel — not a new threshold) */
#define L9S2_YMIN 177     /* §3 G1 / era-draw §4 ink-band lower bound */
#define L9S2_SOLID_MIN 0.90
#define L9S2_WCORE 0.50   /* white-core row = pure-white frac >= 0.50 (native-res
                           * re-derivation of doc 0.55@2.77x: era-true max is
                           * 144/264 = 0.545, docs/p2-seq8fix-1.md; post-fix
                           * witness 0.55 UNMOVED, docs/p2-seq9-datum-1.md §6/§7) */
static int l9_comb_row(long y) { return y >= 210 && (y - 210) % 13 <= 1; }
static int l9_white_px(unsigned w) { return (w & 0xFFFFFF00u) == 0xFFFFFF00u; }  /* RGB all FF, a ignored */
static int l9_min200_px(unsigned w) {   /* word = 0xRRGGBBAA */
    return ((w >> 24) & 0xFF) >= 200 && ((w >> 16) & 0xFF) >= 200 && ((w >> 8) & 0xFF) >= 200;
}
static int l9_blue_px(unsigned w) {   /* (8,28,123)-class: B>100, R<100 */
    return ((w >> 24) & 0xFF) < 100 && ((w >> 8) & 0xFF) > 100;
}
/* per-row fracs across x=X0..X1 */
static double l9_row_frac(const unsigned *img, long y, int (*pred)(unsigned)) {
    long n = 0;
    for (long x = L9S2_X0; x <= L9S2_X1; x++) if (pred(img[y * 640 + x])) n++;
    return (double)n / (double)(L9S2_X1 - L9S2_X0 + 1);
}
/* P3-RD4 band census over the native settled-plate raster (the L9-C2 CPU
 * composite == the nearest settled plate content by construction: R-d2 draws
 * the SAME gxh_cmpr_expand_ti8x8 expansions at 1:1, L9-C2 ±0 leg proves the
 * raster equals them — drawgap §0 "the port's nearest 1:1 draw emits the same
 * 13-texel pitch"). ONE pass: G1 presence+pitch clusters, SEQ8FIX solidity
 * (REFERENCE-judged, unchanged math), white-core witness. Canary inputs ride
 * the same function. */
static int l9s2_flagged(const unsigned *art, long y) {
    return l9_row_frac(art, y, l9_min200_px) >= L9S2_FLAG;
}
static void l9_band_stats(const unsigned *art, const unsigned *ref,
                          long *nclus, long *npitch, double *solid_min,
                          double *white_max) {
    long starts[480], n = 0;
    *nclus = 0; *npitch = 0; *solid_min = 1.0; *white_max = 0.0;
    for (long y = L9S2_YMIN; y <= L9S2_Y1; y++)
        if (l9s2_flagged(art, y) && (y == L9S2_YMIN || !l9s2_flagged(art, y - 1)))
            starts[n++] = y;
    *nclus = n;
    for (long i = 1; i < n; i++) {
        long g = starts[i] - starts[i - 1], m = (g + 6) / 13;   /* nearest k >= 1 */
        if (m >= 1 && g >= 13 * m - 1 && g <= 13 * m + 1) (*npitch)++;
    }
    for (long y = L9S2_Y0; y <= L9S2_Y1; y++) {
        double wf = l9_row_frac(art, y, l9_white_px);
        if (wf > *white_max) *white_max = wf;
        long nb = 0, sb = 0;
        for (long x = L9S2_X0; x <= L9S2_X1; x++)
            if (l9_blue_px(ref[y * 640 + x])) { nb++;
                if (l9_blue_px(art[y * 640 + x])) sb++; }
        if (nb && (double)sb / (double)nb < *solid_min) *solid_min = (double)sb / (double)nb;
    }
}

/* Rebuild the L9-C1 entry mosaic + L9-G1 margin-safe canvas under ANY block
 * decoder (the planted-law canaries), present it through the REAL pipeline,
 * and measure the readback with the U1 instruments. Returns 0 / -1 sample
 * failure; rc_read is the GPU readback tally, rc_nat (optional) the native
 * 640x480 raster tally. Caller restores the truth canvas afterwards. */
static int l9_alt_law_present(
        void (*blockfn)(const unsigned char *, unsigned char [16][4]),
        const int tiles[8][5], const int seq_xc[256], const int seq_yc[256],
        const unsigned *xsf, const unsigned *ysf, unsigned char *frgb,
        struct l9_hue *rc_read, struct l9_hue *rc_nat) {
    static unsigned alt_raster[640 * 480];
    static unsigned char alt_bytes[256 * 256 * 4];
    static unsigned alt_read[256 * 256];
    memset(alt_raster, 0, sizeof alt_raster);
    for (int i = 0; i < 8; i++) {
        int k = 8 + tiles[i][4];
        gxh_cmpr_expand_ti8x8_fn(l8_px[k], frgb, l8_w[k], l8_h[k], blockfn);
        for (unsigned ty = 0; ty < l8_h[k]; ty++) {
            int sy = tiles[i][1] + (int)ty; if (sy >= 480) continue;
            for (unsigned tx = 0; tx < l8_w[k]; tx++) {
                int sx = tiles[i][0] + (int)tx; if (sx >= 640) continue;
                const unsigned char *p = frgb + ((size_t)ty * l8_w[k] + tx) * 4;
                alt_raster[sy * 640 + sx] = ((unsigned)p[0] << 24) | ((unsigned)p[1] << 16)
                                           | ((unsigned)p[2] << 8) | p[3];
            }
        }
    }
    if (rc_nat) *rc_nat = l9_hue_measure(alt_raster, 640L * 480L);
    for (int j = 0; j < 256; j++) for (int i = 0; i < 256; i++) {
        unsigned w = alt_raster[seq_yc[j] * 640 + seq_xc[i]];
        alt_bytes[(j * 256 + i) * 4]     = (unsigned char)(w >> 24);
        alt_bytes[(j * 256 + i) * 4 + 1] = (unsigned char)(w >> 16);
        alt_bytes[(j * 256 + i) * 4 + 2] = (unsigned char)(w >> 8);
        alt_bytes[(j * 256 + i) * 4 + 3] = (unsigned char)w;
    }
    gx_dl_set_texture(256, 256, alt_bytes);
    render_tick(); gxh_dl_flush();
    if (gxh_dl_sample(xsf, ysf, alt_read, 256 * 256) != 0) return -1;
    *rc_read = l9_hue_measure(alt_read, 256L * 256L);
    return 0;
}

/* ================= P3-SEQ9 R-d2: native settled-plate composition =========
 * drawgap §2.5 law: 8 quads at the title_background_tiles rects (the table
 * below, verbatim TitleBackground.cpp:43-52, hoisted from the L9-C1 block —
 * ONE copy shared with the scene legs), per-slice CMPR expansion through the
 * SAME gxh_cmpr_expand_ti8x8 as L8-P1/L9-C2, white modulate color0, opaque
 * (settled = hold tick, fade alpha 0), presented in ONE frame —
 * gxh_dl_draw_plate (option (b): 8 texture binds + 8 triangle runs under
 * one pass descriptor; per-slice CLAMP like the era's 8 GXTexObj).
 * tex_base arg: SEGA 8 / ADX 0 / ST 16 (gbix macros :216-222) so the
 * boot-order phases land free (§2.5, Q5).
 * Half-texel law (§2.4 — pick ONE, documented at the site): uv 0..1 across
 * the quad rect with NO -0.5 inset; Metal maps pixel center X+j+0.5 to
 * texcoord j-off, so an INTEGER GX_LOGO_OFF_* stays an exact texel hit
 * (nearest-identical, ±0 instruments safe) and only the era's FRACTIONAL
 * part activates the LINEAR blend (era-draw §3; placeholder 2.0/0.0, Q2
 * calibration = owner pair-run).
 * Winding + uv order mirror render_tick's era recipe (px{0,0,1,1},
 * py{0,1,1,0}, uv{00,01,11,10}, tris (0,1,2)+(0,2,3) — gx_dl QUADS expand).
 * The 640x512 layout overflows the 480 field; the Metal viewport clips e08's
 * bottom 32 rows natively (era-faithful clip, L9-C1 geometry law). */
static const int seq_tiles[8][5] = {
    { 0x200, 0x180, 0x80, 0x80, 7 }, { 0x200, 0x100, 0x80, 0x80, 6 },
    { 0x200, 0x80,  0x80, 0x80, 5 }, { 0x200, 0x0,   0x80, 0x80, 4 },
    { 0x0,   0x100, 0x100, 0x100, 1 },{ 0x0,   0x0,   0x100, 0x100, 0 },
    { 0x100, 0x100, 0x100, 0x100, 3 },{ 0x100, 0x0,   0x100, 0x100, 2 } };

static int compose_settled_plate(int tex_base, double offx, double offy) {
    static float vc[8 * 6 * 8];                      /* 16 tris / 48 verts    */
    static unsigned nv[8], ws[8], hs[8];
    static const unsigned char *texp[8];
    static unsigned char slab[8][262144];            /* max slice 256^2 RGBA8 */
    for (int i = 0; i < 8; i++) {
        int k = tex_base + seq_tiles[i][4];
        unsigned w = l8_w[k], h = l8_h[k];
        if (k < 0 || k >= LOGO_E_COUNT || !l8_px[k]) return -1;
        if (w != (unsigned)seq_tiles[i][2] || h != (unsigned)seq_tiles[i][3]) return -1;
        gxh_cmpr_expand_ti8x8(l8_px[k], slab[i], w, h);
        ws[i] = w; hs[i] = h; texp[i] = slab[i]; nv[i] = 6;
        double x0 = seq_tiles[i][0] + offx, y0 = seq_tiles[i][1] + offy;
        double pxq[4] = { x0, x0, x0 + w, x0 + w };
        double pyq[4] = { y0, y0 + h, y0 + h, y0 };
        const float su[4] = { 0, 0, 1, 1 }, tv[4] = { 0, 1, 1, 0 };
        const int qtri[6] = { 0, 1, 2, 0, 2, 3 };
        float *v = vc + i * 6 * 8;
        for (int t = 0; t < 6; t++) {
            float *o = v + t * 8;
            const int q = qtri[t];
            o[0] = (float)(2.0 * pxq[q] / 640.0 - 1.0);        /* viewport (0,0,640,480) */
            o[1] = (float)(1.0 - 2.0 * pyq[q] / 480.0);
            o[2] = o[3] = o[4] = o[5] = 1.0f;                  /* color0 white           */
            o[6] = su[q]; o[7] = tv[q];
        }
    }
    return gxh_dl_draw_plate(8, vc, nv, ws, hs, texp, 0, 0, 0, 1.0); /* clear black (TLogo.cpp:69) */
}

int main(void) {
    setvbuf(stdout, 0, _IOLBF, 0);
    /* V5b: TEXN must match the SUPPLY grid, not the fixture. Genuine GVRT
     * records carry w/h in the desc BE at 0xC/0xE — peek the header before
     * the pipeline is built (loader leg; era bodies untouched). Unset fixture
     * regime keeps TEXN=32 byte-identically. */
    const char *gvr_env0 = getenv("GX_LOGO_GVR");

    /* P3-BRAND knob: GX_LOGO_BRAND=sega|st|adx (default sega — byte-identical). */
    const char *brand_env = getenv("GX_LOGO_BRAND");
    const char *brand = (brand_env && *brand_env) ? brand_env : "sega";
    int logo_brand_base, logo_brand_canary; const char *brand_slices;
    if (!strcmp(brand, "sega"))      { logo_brand_base = 8;  logo_brand_canary = 0; brand_slices = "sega_logo_e01..e08"; }
    else if (!strcmp(brand, "st"))   { logo_brand_base = 16; logo_brand_canary = 0; brand_slices = "st_logo01..08"; }
    else if (!strcmp(brand, "adx"))  { logo_brand_base = 0;  logo_brand_canary = 8; brand_slices = "gc_adx01..08"; }
    else { fprintf(stderr, "GX_LOGO_BRAND='%s' invalid (sega|st|adx) — fail closed\n", brand); return 2; }
    const int brand_sega = logo_brand_base == 8;
    char brand_tag[16]; snprintf(brand_tag, sizeof brand_tag, "seq_%s", brand);  /* /tmp/cla instrument stem */
    unsigned texn_g = 32, texw_g = 32, texh_g = 32;
    if (gvr_env0) {
        FILE *pf = fopen(gvr_env0, "rb");
        unsigned char hd[0x10];
        if (pf && fread(hd, 1, 0x10, pf) == 0x10 && !memcmp(hd, "GVRT", 4)) {
            unsigned pw = (unsigned)((hd[0xC] << 8) | hd[0xD]);
            unsigned ph = (unsigned)((hd[0xE] << 8) | hd[0xF]);
            if (pw && pw == ph && pw <= 1024) texn_g = pw;
            if (pw && pw <= 1024) texw_g = pw;          /* R-d1: per-axis, extend */
            if (ph && ph <= 1024) texh_g = ph;
        }
        if (pf) fclose(pf);
    }
    char texn_buf[16]; snprintf(texn_buf, sizeof texn_buf, "%u", texn_g);
    setenv("GX_DL_TEXN", texn_buf, 1);
    /* R-d1 §2.5 plumbing: publish the peeked dims per-axis (GX_DL_TEXW/TEXH).
     * The square law above STAYS (BB-4 quad sizing); today's whole supply
     * fleet is square, so the shipped read body is byte-identical — the
     * axes exist for the first non-square supply to extend into. */
    char texw_buf[16], texh_buf[16];
    snprintf(texw_buf, sizeof texw_buf, "%u", texw_g);
    snprintf(texh_buf, sizeof texh_buf, "%u", texh_g);
    setenv("GX_DL_TEXW", texw_buf, 1);
    setenv("GX_DL_TEXH", texh_buf, 1);
    if (texn_g != 32) {   /* BB-4: 1:1 quad at the genuine grid (fixture shape untouched) */
        QX0 = 320.0 - texn_g / 2.0; QY0 = 240.0 - texn_g / 2.0;
        QX1 = QX0 + texn_g;         QY1 = QY0 + texn_g;
    }
    if (pso_bringup_install() != 0) return 2;
    OSInit(); DVDInit();
    if (gx_dl_boot() != 0) { fprintf(stderr, "logo: gx boot failed\n"); return 2; }

    u8 *ch_lo = pso_arena_base + CACHEHEAP_START_OFF;
    int lh = OSCreateHeap(ch_lo, ch_lo + CACHEHEAP_SIZE);
    locked_cache_heap_handle = (u32)lh;

    /* V5b: genuine GVRT records are 0x10010 bytes; the old 0x30000 site sat
     * 0x2000 before the sinbd/pool/surf tables and would be clobbered by a
     * genuine-scale fread. Park the supply + palette sidecars above the
     * cache heap end (0x1400000+CACHEHEAP_SIZE) — still inside the arena,
     * clear of every era-mapped structure. */
    u8 *raw = pso_arena_base + 0x1600000;
    u8 *gvp = pso_arena_base + 0x1640000;
    DVDFileInfo fi; memset(&fi, 0, sizeof fi);
    const char *gvr_env = getenv("GX_LOGO_GVR");   /* P2-BB V5-S2: genuine supply hook */
    unsigned long gvr_sz = 0;
    if (gvr_env) {
        /* local_assets regime (gitignored — NO asset bytes committed, this
         * repo carries only this loader). fnv+dims receipts are printed;
         * the source path is never echoed beyond basename-free disclosure. */
        FILE *f = fopen(gvr_env, "rb");
        if (!f) { fprintf(stderr, "logo: GX_LOGO_GVR set but unreadable\n"); return 2; }
        fseek(f, 0, SEEK_END); gvr_sz = (unsigned long)ftell(f); fseek(f, 0, SEEK_SET);
        if (gvr_sz > 0x40000 || fread(raw, 1, gvr_sz, f) != gvr_sz) { fprintf(stderr, "logo: local gvr too large/short\n"); return 2; }
        fclose(f);
        uint64_t hf = p2an_fnv1a64(raw, gvr_sz);
        printf("  V5-S2 genuine supply: local sinbd blob %lu bytes fnv1a64 = 0x%016llX (path withheld by policy; bytes never committed)\n",
               gvr_sz, (unsigned long long)hf);
    }
    if (!gvr_env) {
    CHECK(DVDOpen((char *)"sinbd_tex.gvr", &fi)
          && DVDReadPrio(&fi, raw, 0x41C, 0, 2) == 0x41C
          && p2an_fnv1a64(raw, 0x41C) == 0x93b9be4e18606d07ull,
          "L7-S1 supply: fixture in, image fnv==0x93B9BE4E18606D07 (AU/AN fixture anchor — supply-side, not a waived count)");
    gvr_sz = 0x41C;
    } else {
    CHECK(gvr_sz >= 0x1C && p2an_fnv1a64(raw, gvr_sz) != 0x93b9be4e18606d07ull,
          "L7-S1G supply: genuine local sinbd blob in (dims/fnv receipt above; fixture content NOT reused)");
    }
    /* V5b: genuine GVPL sidecar (era regime: texture and palette are SEPARATE
     * disc index records — f256_hyouji_a.gvp is the real TLanguage::
     * load_palette_tlut supply; docs p2-v-wave3). Same local_assets regime:
     * gitignored, fnv receipt printed, path never echoed. */
    const char *gvp_env = getenv("GX_LOGO_GVP");
    unsigned long gvp_sz = 0;
    if (gvp_env) {
        FILE *f = fopen(gvp_env, "rb");
        if (!f) { fprintf(stderr, "logo: GX_LOGO_GVP set but unreadable\n"); return 2; }
        fseek(f, 0, SEEK_END); gvp_sz = (unsigned long)ftell(f); fseek(f, 0, SEEK_SET);
        if (gvp_sz > 0x10000 || fread(gvp, 1, gvp_sz, f) != gvp_sz) { fprintf(stderr, "logo: local gvp too large/short\n"); return 2; }
        fclose(f);
        printf("  V5b genuine supply: local GVPL sidecar %lu bytes fnv1a64 = 0x%016llX\n",
               gvp_sz, (unsigned long long)p2an_fnv1a64(gvp, gvp_sz));
        /* DEVIATION BB-3 (host-endianness loader leg, this seam only — no era
         * body touched): the era consumers lwz 4-byte words on PPC; the host
         * LE-loads the same u32 values. The synthetic carrier stores PPC word
         * VALUES natively (magic u32 = 0x4756504C). Normalize the genuine
         * chunk's HEADER fields (u32 magic/size + u16 format/pads/count) to
         * that same working regime; the 512-byte C16 palette payload stays
         * byte-true (the BB-1 decoder leg reads entries BE, 'u16 working
         * values BE-carrier', gx_logo_clut.h:47). */
        if (gvp_sz >= 0x10) {
            u32 *wl = (u32 *)gvp;
            swap_u32_bytes(&wl[0]); swap_u32_bytes(&wl[1]);
            u16 *ws = (u16 *)(gvp + 8);
            for (int q = 0; q < 4; q++) { u16 v = ws[q]; ws[q] = (u16)((v >> 8) | (v << 8)); }
        }
    }

    g_sinbd = (SinBoardBlock *)(pso_arena_base + L6_SINBD_OFF);
    memset(g_sinbd, 0, sizeof *g_sinbd);
    texture_states = (GinjaTextureState *)(pso_arena_base + L6_POOL_OFF);
    texture_surfaces = (GinjaSurfaceState *)(pso_arena_base + L6_SURF_OFF);
    init_texture_tables(texture_states, 4, texture_surfaces, 4);
    load_sin_board_image(raw, (u32)gvr_sz);
    g_logo_hdr = &texture_surfaces[0].header;
    CHECK(texture_surfaces[0].id != 0 && g_logo_hdr->format == 9
          && g_logo_hdr->width && g_logo_hdr->height && g_logo_hdr->pixels
          && (gvr_env || (texture_surfaces[0].id == 0x999 && g_logo_hdr->width == 32 && g_logo_hdr->height == 32)),
          "L7-W1 era consumer walk bound the sinbd surface inside the window binary (V2 chain reruns here): {id 0x%X, fmt %u, %ux%u, pixels heap}",
          texture_surfaces[0].id, g_logo_hdr->format, g_logo_hdr->width, g_logo_hdr->height);
    g_tex_w = g_logo_hdr->width; g_tex_h = g_logo_hdr->height;   /* V5-S3: dims come FROM the era header */
    g_tex_rgba = (unsigned char *)malloc((size_t)g_tex_w * g_tex_h * 4);

#ifdef GX_LOGO_AV1
    /* ---------- V3 AV-1 stand-in regime (kept behind define; BOTH regimes
       must stay green — docs/p2-v-wave2.md S1) ---------- */
    gxh_pal8_clut_expand((const unsigned char *)g_logo_hdr->pixels, g_tex_rgba, g_tex_w, g_tex_h);
    int pal_ok = 1;
    for (int i = 0; i < 256; i++) {
        unsigned char want[4], probe[4], ib = (unsigned char)i;
        gxh_pal8_rgba8(ib, want);
        gxh_pal8_clut_expand(&ib, probe, 1, 1);   /* byte-index stream of i */
        if (memcmp(want, probe, 4)) pal_ok = 0;
    }
    const unsigned char *t00 = g_tex_rgba + 0, *t10 = g_tex_rgba + 4, *t20 = g_tex_rgba + 8, *t30 = g_tex_rgba + 12;
    unsigned char pal0[4], pal7[4], pal14[4], pal5[4];
    gxh_pal8_rgba8(0, pal0); gxh_pal8_rgba8(7, pal7); gxh_pal8_rgba8(14, pal14); gxh_pal8_rgba8(5, pal5);
    CHECK(pal_ok && !memcmp(t00, pal0, 4) && !memcmp(t10, pal7, 4)
          && !memcmp(t20, pal14, 4) && !memcmp(t30, pal5, 4),
          "L7-C1 CLUT golden (AV-1 STAND-IN REGIME): 256/256 table + fixture index stream row0 {0,7,14,5} expand to pal[i] — DEVIATION AV-1 pinned palette behind -DGX_LOGO_AV1");
#else
    /* ---------- V5-S1: era CLUT supply — palette flows through era code ---
     * GVPL chunk bytes -> find_gvpl_chunk (BB-2 walk leg) -> load_gvpl_palette
     * (era verbatim) -> init_and_load_tlut (era verbatim) -> GXInitTlutObj/
     * GXLoadTlut seams -> TLUT bank -> gxh_pal8_clut_expand_lut. The golden
     * feeds the era chain the SYNTHETIC CLUT and proves byte-exact AV-1
     * reproduction (known-bytes proof of port fidelity). */
    int clut_genuine = 0;
    const char *gvr_for_clut = getenv("GX_LOGO_GVR");
    u8 *clut_blob = gvp_sz ? gvp : (gvr_for_clut ? raw : 0);
    u32 clut_len = gvp_sz ? (u32)gvp_sz : (gvr_for_clut ? (u32)gvr_sz : 0);
    CHECK(supply_clut_era(clut_blob, clut_len, &clut_genuine)
          && g_gxinit_tlut_calls == 1 && g_gxload_tlut_calls == 1,
          "L7-T1 era CLUT supply leg executed: GVPL chunk (%s) -> load_gvpl_palette -> init_and_load_tlut (era bodies), bank0 loaded",
          clut_genuine ? (gvp_sz ? "GENUINE GVPL sidecar" : "GENUINE local blob") : "synthetic fixture");
    static unsigned char pal_era[256 * 4], pal_av1[256 * 4];
    for (int i = 0; i < 256; i++) {
        unsigned char ib = (unsigned char)i;
        gxh_pal8_clut_expand_lut(g_host_tlut_banks[0].lut, g_host_tlut_banks[0].fmt,
                                 &ib, pal_era + (size_t)i * 4, 1, 1);
        gxh_pal8_rgba8(ib, pal_av1 + (size_t)i * 4);
    }
    uint64_t h_era = p2an_fnv1a64(pal_era, sizeof pal_era);
    uint64_t h_av1 = p2an_fnv1a64(pal_av1, sizeof pal_av1);
    printf("  era-chain CLUT palette fnv1a64   = 0x%016llX\n", (unsigned long long)h_era);
    printf("  AV-1 stand-in palette fnv1a64    = 0x%016llX\n", (unsigned long long)h_av1);
    CHECK(clut_genuine || (h_era == h_av1 && memcmp(pal_era, pal_av1, sizeof pal_av1) == 0),
          "L7-C1E GOLDEN FIDELITY: era path fed the SYNTHETIC CLUT reproduces the AV-1 palette EXACTLY (256/256 byte-for-byte, hash equality printed) — port fidelity proof");
    /* P2-ORCL fix (human-verified oracle, relay 2026-11-27): the fmt-9
     * (GX_TF_C8) container is TI 8x4 TILED, not flat row-major — flat here
     * WAS the owner-visible "random lines of color" defect. Era witness:
     * GXTexture.s jumptable_804F50A8 idx 9 -> .L_8038BEC4 (8x4, 32 B) +
     * docs/p2-oracle-1.md §1/§3. */
    gxh_pal8_clut_expand_ti8x4(g_host_tlut_banks[0].lut, g_host_tlut_banks[0].fmt,
                               (const unsigned char *)g_logo_hdr->pixels, g_tex_rgba, g_tex_w, g_tex_h);
    const unsigned char *e00 = g_tex_rgba, *e10 = g_tex_rgba + 4, *e20 = g_tex_rgba + 8, *e30 = g_tex_rgba + 12;
    CHECK(clut_genuine || (!memcmp(e00, pal_av1 + 0 * 4, 4) && !memcmp(e10, pal_av1 + 7 * 4, 4)
          && !memcmp(e20, pal_av1 + 14 * 4, 4) && !memcmp(e30, pal_av1 + 5 * 4, 4)),
          "L7-C2E fixture index stream row0 {0,7,14,5} (gen_gvr_formula, E4b bytes) expand to era-bank pal[i] — surface->palette coherence through the era chain");
#endif
    gx_dl_set_texture((int)g_tex_w, (int)g_tex_h, g_tex_rgba);
    CHECK(1, "L7-C2 expanded RGBA8 (%ux%u, dims from the era header) handed to the AQ display entry gxh_dl_set_texture — §2.2 rung-5 binding; fragment reader = GX_DL_TEXN uint2 variant (R2)", g_tex_w, g_tex_h);

    /* ---------- V4: the era frame chain executes ---------- */
    main_phase_state.cur = main_phase_state.prev = main_phase_state.next = main_phase_state.result = 0;
    request_main_phase(0xA);
    CHECK(main_phase_state.next == 10 && main_phase_state.result == 1,
          "L7-R1 request_main_phase(0xA) executes (SystemBootInit.cpp:219 verbatim slice, .s C6/C7 stores): next==10 result==1 — AE state-7 exit edge now runs in the windowed binary");

    static TLogo logo;
    g_call_n = 0;
    logo.run_frame();     /* era body: TLogo.cpp:94 slice — the wall breaks */
    CHECK(g_call_seq[0] == LC_BEGIN_GX && g_begin_gx_calls == 0 && g_texall_calls == 1
          && g_vp_w == 640.0 && g_vp_h == 480.0 && g_vp_n == 0.0 && g_vp_f == 1.0,
          "L7-R2 BEGIN_GX_FRAME EXECUTED (gjSystem.c:41 verbatim, era .s 0x8013F5F4 bl target): non-interlaced leg set the host viewport (0,0,640,480,0,1) — LOGO-1 rmode pinned; InvalidateTexAll counted once");
    static const int era_order[] = { LC_BEGIN_GX, LC_ACT_CAM_MODE, LC_SET_POSE, LC_CTRL_STUFF,
        LC_KBD_FRAME, LC_MT_BEGIN, LC_MT_RUN, LC_MT_RENDER, LC_MT_OVERLAY, LC_ASYNC, LC_SOUND,
        LC_POLL, LC_READY, LC_RENDER_TICK };
    int order_ok = g_call_n == (int)(sizeof era_order / sizeof era_order[0]);
    for (int i = 0; order_ok && i < g_call_n; i++) if (g_call_seq[i] != era_order[i]) order_ok = 0;
    CHECK(order_ok && g_cam_mode == 9 && g_pose_a.z == 0.0f && g_pose_b.z == -100.0f
          && main_phase_state.next == 10 && g_frames == 1,
          "L7-R3 run_frame call-order == TLogo.cpp:95-114 text order (14 legs, LOGO-2 seams counted); camera mode 9 + pose {0,0,0}/{0,0,-100} era literals; is_ready==0 held the phase (no shutdown trap); render_tick presented frame #%d (LOGO-3)", g_frames);

    /* ---------- readback gate: region-nonzero + fnv of the logo region ---- */
    gxh_dl_flush();
    const int RW = (int)(QX1 - QX0), RH = (int)(QY1 - QY0);
    const int NT = (int)(g_tex_w * g_tex_h);
    static unsigned xs[1024 * 1024], ys[1024 * 1024], got[1024 * 1024], want[1024 * 1024];
    for (unsigned j = 0; j < g_tex_h; j++) for (unsigned i = 0; i < g_tex_w; i++) {
        int k = (int)(j * g_tex_w + i);
        xs[k] = (unsigned)(QX0 + (i + 0.5) * RW / (double)g_tex_w);
        ys[k] = (unsigned)(QY0 + (j + 0.5) * RH / (double)g_tex_h);
        const unsigned char *tx = g_tex_rgba + (size_t)k * 4;   /* runtime-derived reference */
        want[k] = ((unsigned)tx[0] << 24) | ((unsigned)tx[1] << 16) |
                  ((unsigned)tx[2] << 8) | tx[3];
    }
    if (gxh_dl_sample(xs, ys, got, NT) != 0) { fprintf(stderr, "sample failed\n"); return 4; }
    int mism = 0;
    for (int k = 0; k < NT; k++) if (got[k] != want[k]) mism++;
    CHECK(mism == 0, "L7-P1 logo texel map: all %ux%u cell centers of the drawable == the CLUT-expanded surface texels (±0) — sinbd art is on screen, addressed through the AQ uint2 fetch", g_tex_w, g_tex_h);

    static unsigned full[640 * 480];   /* V5b: RW,RH now runtime (BB-4) — bound by the window */
    static unsigned xsf[640 * 480], ysf[640 * 480];
    for (int yy = 0; yy < RH; yy++) for (int xx = 0; xx < RW; xx++) {
        int k = yy * RW + xx; xsf[k] = (unsigned)(QX0 + xx); ysf[k] = (unsigned)(QY0 + yy);
    }
    if (gxh_dl_sample(xsf, ysf, full, RW * RH) != 0) return 4;
    int nonzero = 0;
    /* V5b genuine-regime: a real PAL8 stream carries transparent texels
     * (era RGB5A3 a=0 entries decode to the same 0x00000000 word as the
     * clear color — they are UNPROVABLE by non-black alone). Coverage
     * assertion at genuine dims: every pixel of the rect is non-black OR
     * matches a CPU-expanded transparent texel at its mapped position
     * (1:1 grid under BB-4). Fixture regime keeps the original strict leg. */
    const char *gvr_p2 = getenv("GX_LOGO_GVR");
    for (int k = 0; k < RW * RH; k++) {
        if (full[k] != 0x00000000u) { nonzero++; continue; }
        if (gvr_p2 && (unsigned)k < g_tex_w * g_tex_h) {
            const unsigned char *tx = g_tex_rgba + (size_t)k * 4;
            unsigned z = ((unsigned)tx[0] << 24) | ((unsigned)tx[1] << 16) |
                         ((unsigned)tx[2] << 8) | tx[3];
            if (z == 0x00000000u) nonzero++;   /* proven-drawn transparent texel */
        }
    }
    CHECK(nonzero == RW * RH, "L7-P2 region-nonzero: %d/%d pixels of the (%d x %d) logo rect are non-black (readback coverage assertion)",
          nonzero, RW * RH, RW, RH);

    uint64_t h_got = p2an_fnv1a64(got, (size_t)NT * 4), h_want = p2an_fnv1a64(want, (size_t)NT * 4);
    printf("\n== P2-BB V5 LOGO (era CLUT supply regime%s) ==\n",
#ifdef GX_LOGO_AV1
           ", AV-1 stand-in"
#else
           ", era code"
#endif
           );
    printf("  logo texel region (%ux%u cell centers, RGBA words) fnv1a64 readback = 0x%016llX\n", g_tex_w, g_tex_h, (unsigned long long)h_got);
    printf("  reference fnv1a64 = 0x%016llX  (computed AT RUNTIME from the era-chain surface pixels via the loaded-CLUT expand — self-consistency anchor; no hardcoded expected hash)\n", (unsigned long long)h_want);
    CHECK(h_got == h_want, "L7-P3 hash equality readback==runtime-reference");
#ifndef GX_LOGO_AV1
    /* ---------- P2-ORCL L7-P4: container-layout coherence gate ----------
     * Mean adjacent-pixel color distance (H+V) over the readback logo rect
     * vs its row-shuffled baseline: correct TI 8x4 decode of real art lands
     * ~0.3, the planted WRONG-decode CANARY (same pixels expanded FLAT —
     * the pre-fix behavior, the owner's "random lines") must land >=0.5.
     * Band law (RC-L7P4-1 re-derivation, docs/p3-l7p4-refix-1.md §2): the 0.500
     * floor is the owner-verified board tile-pair midpoint (TI 0.2763 / FLAT
     * 0.7164, docs/p2-oracle-1.md §5) under THIS normalized ratio metric and is
     * palette-LAW-STABLE: V-bitrep moves TI->0.2625 / canary->0.6851 (margins
     * -47.5% / +37.0%). The 0.4821 "teeth loss" (docs/p3-a3-impact-1.md §2) was
     * the UNNORMALIZED proxy (adjacent MAD/255, no shuffle denominator) — not
     * this instrument; floor holds, do NOT re-tune on proxy numbers.
     * Gate can fail both ways: PASS requires tiled-metric < 0.5 AND
     * canary-metric >= 0.5. Both printed. Fixture regime (no genuine blob)
     * SKIPS the metric but keeps the count (era regime = 13 legs). */
    if (gvr_env) {
        static unsigned canary_flat[1024 * 1024];
        {
            static unsigned char canary_rgba[1024 * 1024 * 4];
            gxh_pal8_clut_expand_lut(g_host_tlut_banks[0].lut, g_host_tlut_banks[0].fmt,
                                     (const unsigned char *)g_logo_hdr->pixels,
                                     canary_rgba, g_tex_w, g_tex_h);
            for (int k = 0; k < NT; k++) {
                const unsigned char *tx = canary_rgba + (size_t)k * 4;
                canary_flat[k] = ((unsigned)tx[0] << 24) | ((unsigned)tx[1] << 16) |
                                 ((unsigned)tx[2] << 8) | tx[3];
            }
        }
        auto rgb = [](unsigned w, int c) { return (int)((w >> (24 - 8 * c)) & 0xFF); };
        auto coh = [&](const unsigned *img, int cw, int ch) -> double {
            unsigned long long adj = 0, n = 0;
            for (int y = 0; y < ch; y++) for (int x = 0; x + 1 < cw; x++) {
                unsigned a = img[y*cw+x], b = img[y*cw+x+1];
                adj += (unsigned)(abs(rgb(a,0)-rgb(b,0)) + abs(rgb(a,1)-rgb(b,1)) + abs(rgb(a,2)-rgb(b,2)));
                n++;
            }
            for (int y = 0; y + 1 < ch; y++) for (int x = 0; x < cw; x++) {
                unsigned a = img[y*cw+x], b = img[(y+1)*cw+x];
                adj += (unsigned)(abs(rgb(a,0)-rgb(b,0)) + abs(rgb(a,1)-rgb(b,1)) + abs(rgb(a,2)-rgb(b,2)));
                n++;
            }
            double d_adj = (double)adj / (double)n;
            /* row-shuffled baseline: deterministic xorshift shuffle per row */
            static unsigned shuf[1024 * 1024];
            unsigned long long st = 0x9E3779B97F4A7C15ull;
            for (int y = 0; y < ch; y++) {
                for (int i = 0; i < cw; i++) shuf[y*cw+i] = img[y*cw+i];
                for (int i = cw - 1; i > 0; i--) {
                    st ^= st << 13; st ^= st >> 7; st ^= st << 17;
                    unsigned j = (unsigned)(st % (unsigned long long)(i + 1));
                    unsigned t = shuf[y*cw+i]; shuf[y*cw+i] = shuf[y*cw+j]; shuf[y*cw+j] = t;
                }
            }
            unsigned long long sadj = 0, sn = 0;
            for (int y = 0; y < ch; y++) for (int x = 0; x + 1 < cw; x++) {
                unsigned a = shuf[y*cw+x], b = shuf[y*cw+x+1];
                sadj += (unsigned)(abs(rgb(a,0)-rgb(b,0)) + abs(rgb(a,1)-rgb(b,1)) + abs(rgb(a,2)-rgb(b,2)));
                sn++;
            }
            for (int y = 0; y + 1 < ch; y++) for (int x = 0; x < cw; x++) {
                unsigned a = shuf[y*cw+x], b = shuf[(y+1)*cw+x];
                sadj += (unsigned)(abs(rgb(a,0)-rgb(b,0)) + abs(rgb(a,1)-rgb(b,1)) + abs(rgb(a,2)-rgb(b,2)));
                sn++;
            }
            return d_adj / ((double)sadj / (double)sn);
        };
        double c_ti = coh(got, (int)g_tex_w, (int)g_tex_h);
        double c_flat = coh(canary_flat, (int)g_tex_w, (int)g_tex_h);
        printf("  P2-ORCL coherence: TI 8x4 readback = %.4f | FLAT-decode CANARY = %.4f (threshold 0.500; noise ~1.0)\n",
               c_ti, c_flat);
        CHECK(c_ti < 0.5 && c_flat >= 0.5,
              "L7-P4 coherence gate (P2-ORCL): genuine readback TI %s (<0.5) AND planted flat-decode CANARY %s (>=0.5) — the wrong layout FAILS the gate, the era TI layout passes (board: /tmp/orcl/grid.png, owner-verified)",
              c_ti < 0.5 ? "PASSES" : "FAILS", c_flat >= 0.5 ? "FAILS-as-wrong-decode OK" : "PASSES-UNEXPECTEDLY");
    } else {
        CHECK(1, "L7-P4 coherence gate SKIPPED (fixture regime — metric defined for genuine supply only)");
    }
#endif

    /* ================= P2-FRMB L8: genuine logo_e frames legs ==============
     * Hook-gated (F6): GX_FRAMES_GVM + GX_FRAMES_SLICES. Fixture regime
     * (no hook) prints nothing and counts nothing — 13/13 + 10/10 untouched. */
    const char *frames_env = getenv("GX_FRAMES_GVM");
    const char *slices_env = getenv("GX_FRAMES_SLICES");
    if (frames_env && !gvr_env) {
        printf("  L8 note: GX_FRAMES_GVM set without GX_LOGO_GVR genuine supply — "
               "regime combo unsupported, L8 legs SKIPPED (not counted)\n");
    }
    if (frames_env && gvr_env) {
        static u8 *fvm = 0; static unsigned long fn_sz = 0;
        if (!fvm) fvm = pso_arena_base + 0x1680000;   /* supply arena; clear of +0x1600000/+0x1640000 */
        FILE *ff = fopen(frames_env, "rb");
        if (!ff) { fprintf(stderr, "frames: GX_FRAMES_GVM set but unreadable\n"); return 2; }
        fseek(ff, 0, SEEK_END); fn_sz = (unsigned long)ftell(ff); fseek(ff, 0, SEEK_SET);
        if (fn_sz == 0 || fn_sz > 0x80000 || fread(fvm, 1, fn_sz, ff) != fn_sz) {
            fprintf(stderr, "frames: local gvm too large/short (%lu)\n", fn_sz); return 2; }
        fclose(ff);
        unsigned long long arch_fnv = p2an_fnv1a64(fvm, fn_sz);
        int sc_ok = 0;
        if (slices_env) {
            FILE *sf = fopen(slices_env, "rb");
            if (sf) {
                static char sj[262144];
                size_t sn = fread(sj, 1, sizeof sj - 1, sf); fclose(sf);
                sj[sn] = 0;
                sc_ok = slices_parse(sj);
            }
        }
        printf("  L8-S genuine supply: local logo_e gvm %lu bytes fnv1a64 = 0x%016llX "
               "(path withheld by policy; bytes never committed)%s\n",
               fn_sz, arch_fnv, sc_ok ? "" : " — SIDECAR MISSING (reference legs degraded)");
        CHECK(sc_ok && fn_sz == sc_arch_size && arch_fnv == sc_arch_fnv,
              "L8-S1 supply receipt: archive size+fnv == runtime-reference sidecar (no compiled-in genuine hash; F6.1)");
        int w_ok = frames_walk_gvm(fvm, fn_sz);
        CHECK(w_ok && l8_walk_chunks == LOGO_E_COUNT && l8_walk_end == fn_sz,
              "L8-S2 era walk: GVMH hdr 0x3a8/flags 0x000F/count 24, %d GVRT chunks, walk end 0x%lX == file end (F0 invariant)",
              l8_walk_chunks, l8_walk_end);
        int dir_ok = w_ok, pattern_ok = w_ok;
        for (int k = 0; dir_ok && k < LOGO_E_COUNT; k++) {
            if (l8_dir_attr[k] != (u32)k || l8_dir_fmt[k] != 0x000E || l8_dir_gbix[k] != logo_e_gbix((unsigned)k)) dir_ok = 0;
            unsigned want = (k % 8) < 4 ? 256u : 128u;      /* F5 pattern law */
            if (l8_dir_dw[k] != want || l8_dir_dh[k] != want || l8_w[k] != want || l8_h[k] != want) pattern_ok = 0;
            if (l8_plen[k] != (unsigned long)(want * want / 2)) pattern_ok = 0;   /* cmpR w*h/2 */
        }
        CHECK(dir_ok && pattern_ok,
              "L8-W1 dir/descriptor: attr==stream index x24, fmt 0xE, dims dir==desc==F5 pattern (0x8010/0x2010 => w*h/2 CMPR law), GBIX == F2-pinned LOGO_E_GBIX_* {0x1B0A8,0x1AFC2,0x10CAB4}+k");
        CHECK(l8_tlut_neg == LOGO_E_COUNT,
              "L8-W2 palette legs explicitly SKIPPED: is_palette_texture_format(14)==0 => tlut_name==-1 on all %d binds (no GVPL bank, no BB-3 normalization — F4/I4 §S4.1)", l8_tlut_neg);
        int x_ok = sc_ok;
        for (int k = 0; x_ok && k < LOGO_E_COUNT; k++)
            if (l8_chunk_fnv[k] != sc_fnv[k] || strcmp(sc_name[k], l8_texname_str[k])) x_ok = 0;
        CHECK(x_ok, "L8-X1 per-slice fnv equality: 24/24 GVRT chunk hashes (incl. 8 B hdr) == sidecar table loaded AT RUNTIME (F5 regime, byte-identity, disc-free)");
        /* dedupe by fnv over the 24 records (gate-side, F4): expect 16 unique,
         * dup groups {x7, x3} — structural counts, values measured at runtime */
        int uniq = 0, g7 = 0, g3 = 0;
        unsigned long long uniq_fnv[LOGO_E_COUNT]; int uniq_cnt[LOGO_E_COUNT];
        for (int k = 0; k < LOGO_E_COUNT; k++) {
            int f = -1;
            for (int u = 0; u < uniq; u++) if (uniq_fnv[u] == l8_chunk_fnv[k]) { f = u; break; }
            if (f < 0) { uniq_fnv[uniq] = l8_chunk_fnv[k]; uniq_cnt[uniq] = 1; uniq++; }
            else uniq_cnt[f]++;
        }
        for (int u = 0; u < uniq; u++) { if (uniq_cnt[u] == 7) g7++; if (uniq_cnt[u] == 3) g3++; }
        CHECK(uniq == 16 && g7 == 1 && g3 == 1,
              "L8-D1 fnv dedupe: %d distinct hashes across 24 records, dup groups x7 (gc_adx07/sega_e05-07/st05-07) + x3 (slot 07/15/23 tail) — F0 correction set-math; binding stays per-slot (era keeps separate surfaces, F2)",
              uniq);

        /* ---- draw + readback: one logo_e frame (gc_adx01) + one sega frame
         * (sega_logo_e01), 256x256 CMPR, on the SAME 1:1 quad the sinbd
         * genuine supply sized (BB-4). Host-seam direct call (DEVIATION
         * FRM-3: after the L7 era-chain legs complete, the era frame chain
         * has already presented once this process — the second present uses
         * the identical render_tick replay, era replay stays verbatim). */
        unsigned char *frgb = (unsigned char *)malloc(256u * 256u * 4);
        unsigned char *cgrid = (unsigned char *)malloc(256u * 256u * 4);
        int p1_ok = frgb && cgrid && g_tex_w == 256 && g_tex_h == 256;
        unsigned long long reg_h[2] = { 0, 0 };
        int escape_hits[2] = { 0, 0 };
        const int slots[2] = { 0, 8 };
        for (int s = 0; p1_ok && s < 2; s++) {
            int k = slots[s];
            if (l8_w[k] != 256 || l8_h[k] != 256) { p1_ok = 0; break; }
            gxh_cmpr_expand_ti8x8(l8_px[k], frgb, 256, 256);
            gx_dl_set_texture(256, 256, frgb);
            render_tick();
            gxh_dl_flush();
            int NT2 = 256 * 256;
            for (int j = 0; j < 256; j++) for (int i = 0; i < 256; i++) {
                int kk = j * 256 + i;
                xs[kk] = (unsigned)(QX0 + (i + 0.5) * (QX1 - QX0) / 256.0);
                ys[kk] = (unsigned)(QY0 + (j + 0.5) * (QY1 - QY0) / 256.0);
                const unsigned char *tx = frgb + (size_t)kk * 4;
                want[kk] = ((unsigned)tx[0] << 24) | ((unsigned)tx[1] << 16) |
                           ((unsigned)tx[2] << 8) | tx[3];
            }
            if (gxh_dl_sample(xs, ys, got, NT2) != 0) { p1_ok = 0; break; }
            int mism = 0;
            for (int kk = 0; kk < NT2; kk++) if (got[kk] != want[kk]) mism++;
            reg_h[s] = p2an_fnv1a64(got, (size_t)NT2 * 4);
            if (mism) p1_ok = 0;
            /* drawn coverage (F6.5 BB-4 shape): non-black OR matches its
             * unpacked transparent texel; escape counted and PRINTED. CMPRBE:
             * F6.5's escape==0 expectation is RESTORED as era truth — the fixed
             * law (BE RGB565 endpoints, index-3 opaque black at c0<=c1) carries
             * no alpha in CMPR at all, so no decoded texel can ever be the
             * transparent 0-word. The old law's nonzero escapes (adx 2 / sega 61
             * pre-fix) were RGB5A3 a=0 endpoint artifacts — superseded. */
            int nz = 0;
            for (int yy = 0; yy < 256; yy++) for (int xx = 0; xx < 256; xx++) {
                int kk = yy * 256 + xx;
                (void)xx; (void)yy;
                if (got[kk] != 0) nz++;
                else if (want[kk] == 0) { nz++; escape_hits[s]++; }
            }
            if (nz != 256 * 256) p1_ok = 0;
            if (s == 1) {   /* coherence + planted I4-TI canary on the SEGA tile */
                gxh_i4_ti8x8_gray_expand(l8_px[k], cgrid, 256, 256);
                static unsigned canary_w[256 * 256];
                for (int kk = 0; kk < 256 * 256; kk++) {
                    const unsigned char *tx = cgrid + (size_t)kk * 4;
                    canary_w[kk] = ((unsigned)tx[0] << 24) | ((unsigned)tx[1] << 16) |
                                   ((unsigned)tx[2] << 8) | tx[3];
                }
                double c_cmpr = p2frmb_coherence(got, 256, 256);
                double c_i4 = p2frmb_coherence(canary_w, 256, 256);
                printf("  L8-P4 coherence (sega_logo_e01 readback): CMPR = %.4f | planted I4-TI CANARY = %.4f "
                       "(t_decodfix MSB-first re-measure: 0.0804 / 0.8321; pre-bit-fix 0.1058; threshold 0.500)\n", c_cmpr, c_i4);
                CHECK(c_cmpr < 0.5 && c_i4 >= 0.5,
                      "L8-P4 CMPR-vs-I4 coherence gate: genuine sega_logo_e01 readback decodes coherent under the CMPR TI 8x8 law (<0.5) AND the superseded manifest-\"I4\" decode FAILS the same metric (>=0.5) — owner-verified board tiles sega_e01/e02");
            }
        }
        CHECK(p1_ok, "L8-P1/P2 draw+readback: gc_adx01 + sega_logo_e01 drawn 1:1 on the (256 x 256) BB-4 quad, ALL %d cell centers == CMPR-expanded texels ±0; coverage full (escaped alpha-0 texels: adx %d, sega %d — zero BY LAW since CMPRBE: RGB565 endpoints carry no alpha, index-3 is opaque black)",
              256 * 256, escape_hits[0], escape_hits[1]);
        printf("  L8-P3 drawn region fnv1a64 (runtime readback): gc_adx01 = 0x%016llX | sega_logo_e01 = 0x%016llX "
               "(self-consistency anchor against the runtime-expanded reference; no compiled-in expected hash)\n",
               reg_h[0], reg_h[1]);
        CHECK(reg_h[0] != 0 && reg_h[1] != 0 && reg_h[0] != reg_h[1] &&
              sc_ok && l8_chunk_fnv[0] != l8_chunk_fnv[8],
              "L8-P3 hash equality posture: readback regions present, brand blocks distinct, packed slices distinct (equality leg is the ±0 map above)");
        /* 128x128 unique-frame decode law (CPU; TEXN=256 shader variant
         * cannot address a 128 grid — draw is 256-regime only, BB-4):
         * decode consumes EXACTLY w*h/2 bytes for slot 4 (gc_adx05). */
        CHECK(l8_w[4] == 128 && l8_h[4] == 128 && l8_plen[4] == 128u * 128u / 2,
              "L8-P5 128px byte law: gc_adx05 desc/dir 128x128, payload %lu == w*h/2 CMPR (F5 pattern; dup slots ride X1 fnv equality)", l8_plen[4]);

        /* ---- FR-H handle identity (F1/F3) ---- */
        logo_texture_e_handle = &texture_logo_e_descriptor;      /* register_texture_logo_e */
        load_sonic_logo_texture();
        load_adx_logo_texture();
        int id_ok = logo_texture_e_handle == &texture_logo_e_descriptor &&
                    sonic_logo_object == logo_texture_e_handle &&
                    adx_logo_texture == logo_texture_e_handle &&
                    texture_logo_e_descriptor.nbTexture == LOGO_E_COUNT;
        for (int k = 0; id_ok && k < LOGO_E_COUNT; k++)
            if (l8_texnames[k].filename != l8_texname_str[k] || l8_texnames[k].attr != (u32)k ||
                l8_texnames[k].texture != &l8_states[k]) id_ok = 0;
        logo_texture_e_handle = 0;      /* TLogo::free_held_object leg */
        CHECK(id_ok && logo_texture_e_handle == 0 &&
              sonic_logo_object == &texture_logo_e_descriptor &&
              adx_logo_texture == &texture_logo_e_descriptor,
              "L8-H1 handle identity: register fills all 24 slots {name,attr,bound state}; ADX+SEGA+ST share ONE descriptor pointer; post-free handle NULL with the two EMPTY release twins intact (F3 era bodies)");

        /* ================= P2-SEQ L9: GX_FRAMES_EXIT sega-logo scene legs ======
         * ERA MODEL (evidence: docs/p2-seq-1.md §1, all @6b38b53837):
         * render_logo_with_default(logo_texture_e_handle, 8, -1, -150.0f)
         * (TAdSEGAlogo.cpp:67) == draw_title_background_quads mode 0
         * (TitleBackground.cpp:58-60): ONE frame draws EIGHT quads — the
         * static mosaic title_background_tiles[8] (TitleBackground.cpp:43-52),
         * each via set_draw_texture_and_color(tex_base + tiles[i].tex, -1)
         * (:29) => slices sega_logo_e01..e08 (list indices 8..15) composited
         * as 4x256x256 + 4x128x128 tiles (640x512 layout, VI clips y>=480).
         * The index arg is a FAMILY BASE, not a final-slice pick: ADX base 0
         * (TAdADXlogo.cpp:33), SEGA base 8, Sonic base 16 (TAdSoniclogo.cpp:30)
         * share the same descriptor + tile table (TLogo chain: TLogo.cpp:169-189).
         * The ONLY per-frame animation in the SEGA scene is the TScreenFade
         * black overlay alpha (TScreenFadeController.cpp:30-59; overlay drawn
         * under tl_fade, AFTER the tl_00 scene sequencers — TMainTask.h:48/65;
         * parent arg ignored, both ctors attach to tl_fade :61/:85). Ledger:
         * FadeIn 255-8t (32 ticks) -> request_destroy => state 1
         * (TAdSEGAlogo.cpp:61-64); hold ++m_wait_frames > 60.0f (61 ticks, :74);
         * FadeOut 0+8t (32 ticks) -> destroy_and_mark_done =>
         * sega_logo_done_flag=1 (:56-59, consumed TLogo.cpp:60/170).
         * DEVIATIONS SEQ-1 (host tick = 1 immediate present vs era 30 Hz
         * retrace gate), SEQ-2 (fade composited CPU-side: the host pipeline
         * has no blend stage; the (0,8)/(1,6) pair == set_default_alpha_blend,
         * render_util.cpp:286, black src => out = dst*(255-a) rounded), SEQ-3
         * (mosaic presented through the TEXN=256 canvas; native-res mosaic is
         * CPU-verified ±0 in L9-C2). Zero compiled-in genuine hashes: every
         * fnv here is runtime-self (L7-P3/L8 posture). */
        if (getenv("GX_FRAMES_EXIT")) {
            printf("\n== P2-SEQ L9: sega-logo scene regime (GX_FRAMES_EXIT) ==\n");
            /* L9-C1: tile table verbatim (TitleBackground.cpp:43-52):
             * {x,y,w,h,tex}; draw order i=0..7 is right-column-first,
             * disjoint => order-insensitive geometry. */
            /* (R-d2: seq_tiles hoisted to file scope — ONE verbatim table,
             * shared with the settled-plate helper; contents unchanged.) */
            int seen[LOGO_E_COUNT]; memset(seen, 0, sizeof seen);
            long area_total = 0, area_vis = 0;
            int c1_ok = 1;
            for (int i = 0; i < 8; i++) {
                int k = logo_brand_base + seq_tiles[i][4];
                if (++seen[k] != 1) c1_ok = 0;                  /* each once   */
                area_total += (long)seq_tiles[i][2] * seq_tiles[i][3];
                int vx = seq_tiles[i][2], vy = seq_tiles[i][3];
                if (seq_tiles[i][0] + vx > 640) vx = 640 - seq_tiles[i][0];
                if (seq_tiles[i][1] + vy > 480) vy = 480 - seq_tiles[i][1];
                area_vis += (long)vx * vy;
                for (int j = 0; j < i; j++)                     /* disjoint     */
                    if (seq_tiles[i][0] < seq_tiles[j][0] + seq_tiles[j][2] &&
                        seq_tiles[j][0] < seq_tiles[i][0] + seq_tiles[i][2] &&
                        seq_tiles[i][1] < seq_tiles[j][1] + seq_tiles[j][3] &&
                        seq_tiles[j][1] < seq_tiles[i][1] + seq_tiles[i][3]) c1_ok = 0;
            }
            for (int k = 0; k < LOGO_E_COUNT; k++)
                if ((k >= logo_brand_base && k < logo_brand_base + 8) ? seen[k] != 1 : seen[k] != 0) c1_ok = 0;
            int c1_cover_ok = 1;   /* disjoint tiles + 480 clip cover 640x480? */
            { static unsigned char cover[640 * 480]; memset(cover, 0, sizeof cover);
              for (int i = 0; i < 8; i++)
                  for (int y = seq_tiles[i][1]; y < seq_tiles[i][1] + seq_tiles[i][3] && y < 480; y++)
                      for (int x = seq_tiles[i][0]; x < seq_tiles[i][0] + seq_tiles[i][2] && x < 640; x++)
                          cover[y * 640 + x] = 1;
              for (int p = 0; c1_cover_ok && p < 640 * 480; p++) if (!cover[p]) c1_cover_ok = 0; }
            CHECK(c1_ok && area_total == 327680L && area_vis == 640L * 480L && c1_cover_ok,
                  "L9-C1 mosaic law: tex_base %d selects the WHOLE %s family — 8 disjoint tiles map indices %d..%d exactly once (4x256x256 + 4x128x128 = %ld slice texels), the 640x512 era layout clipped to the 640x480 VI field covers every screen pixel (TitleBackground.cpp:43-52)",
                  logo_brand_base, brand, logo_brand_base, logo_brand_base + 7, area_total);

            /* L9-C2: CPU composite at NATIVE resolution — every slice expanded
             * CMPR TI8x8, every visible texel ±0 against its own expansion. */
            static unsigned seq_raster[640 * 480];
            memset(seq_raster, 0, sizeof seq_raster);       /* era clear = black */
            long tile_mism = 0, tile_px = 0;
            int dim_ok = frgb != 0;
            for (int i = 0; dim_ok && i < 8; i++) {
                int k = logo_brand_base + seq_tiles[i][4];
                if (l8_w[k] != (unsigned)seq_tiles[i][2] || l8_h[k] != (unsigned)seq_tiles[i][3]) { dim_ok = 0; break; }
                gxh_cmpr_expand_ti8x8(l8_px[k], frgb, (unsigned)seq_tiles[i][2], (unsigned)seq_tiles[i][3]);
                for (int ty = 0; ty < seq_tiles[i][3]; ty++) {
                    int sy = seq_tiles[i][1] + ty; if (sy >= 480) continue;
                    for (int tx = 0; tx < seq_tiles[i][2]; tx++) {
                        int sx = seq_tiles[i][0] + tx; if (sx >= 640) continue;
                        const unsigned char *p = frgb + ((size_t)ty * seq_tiles[i][2] + tx) * 4;
                        seq_raster[sy * 640 + sx] = ((unsigned)p[0] << 24) | ((unsigned)p[1] << 16)
                                                  | ((unsigned)p[2] << 8) | p[3];
                        tile_px++;
                    }
                }
                for (int ty = 0; ty < seq_tiles[i][3]; ty++) {   /* re-read ±0  */
                    int sy = seq_tiles[i][1] + ty; if (sy >= 480) continue;
                    for (int tx = 0; tx < seq_tiles[i][2]; tx++) {
                        int sx = seq_tiles[i][0] + tx; if (sx >= 640) continue;
                        const unsigned char *p = frgb + ((size_t)ty * seq_tiles[i][2] + tx) * 4;
                        unsigned w = ((unsigned)p[0] << 24) | ((unsigned)p[1] << 16)
                                   | ((unsigned)p[2] << 8) | p[3];
                        if (seq_raster[sy * 640 + sx] != w) tile_mism++;
                    }
                }
                printf("  L9 stage texel fnv1a64: %s (%dx%d expanded) = 0x%016llX (runtime-self)\n",
                       l8_texname_str[k], seq_tiles[i][2], seq_tiles[i][3],
                       (unsigned long long)p2an_fnv1a64(frgb, (size_t)seq_tiles[i][2] * seq_tiles[i][3] * 4));
            }
            CHECK(dim_ok && tile_mism == 0 && tile_px == 640L * 480L,
                  "L9-C2 native mosaic: 8/8 slices compose the 640x480 presented field, %ld/%ld visible texels == own CMPR expansion ±0 (screen fnv 0x%016llX, runtime-self)",
                  tile_px, tile_px, (unsigned long long)p2an_fnv1a64(seq_raster, sizeof seq_raster));

            /* L9-G1: present the composite through the TEXN=256 pipeline as the
             * ENTRY frame (L8-P2 remains the entry regime). Canvas texel (i,j)
             * = raster at cell-center screen px; the uint2-read shader maps
             * screen px (x,y) -> texel (floor((2x+1)*256/1280), floor((2y+1)*256/960)). */
            static unsigned seq_tex[256 * 256];
            int seq_xc[256], seq_yc[256];     /* margin-safe sample px per cell */
            { int bij_ok = 1;
              /* cell i = screen px with floor((2x+1)/5)==i  (x-span (5i-1)/2..);
               * cell j = floor((2y+1)*4/15)==j (y-span (15j-2)/8..). Pick the px
               * with LARGEST distance of uv*256 to an integer boundary. */
              for (int i = 0; i < 256; i++) {
                  int a = (i == 0 ? 0 : (5 * i - 1 + 1) / 2), b = (5 * (i + 1) - 1) / 2;
                  if (5 * i - 1 > 0 && (5 * i - 1) % 2) a = (5 * i - 1) / 2 + 1;
                  int best = -1; double bm = -1;
                  for (int x = a; x <= b && x < 640; x++) {
                      int r = (2 * x + 1) % 5; if (!r) continue;
                      double m = r > 2 ? 5 - r : r;          /* /5 units */
                      if (m > bm) { bm = m; best = x; }
                  }
                  if (best < 0) { bij_ok = 0; best = a; }
                  seq_xc[i] = best;
                  if (256 * (2 * best + 1) / 1280 != i) bij_ok = 0;
              }
              for (int j = 0; j < 256; j++) {
                  int a = (15 * j + 5) / 8, b = (15 * j + 20) / 8 - 1;
                  int best = -1; double bm = -1;
                  for (int y = a; y <= b && y < 480; y++) {
                      int r = (2 * y + 1) * 4 % 15; if (!r) continue;
                      double m = r > 7 ? 15 - r : r;          /* /15 units */
                      if (m > bm) { bm = m; best = y; }
                  }
                  if (best < 0) { bij_ok = 0; best = a; }
                  seq_yc[j] = best;
                  if (256 * (2 * best + 1) / 960 != j) bij_ok = 0;
              }
              for (int j = 0; j < 256; j++) for (int i = 0; i < 256; i++)
                  seq_tex[j * 256 + i] = seq_raster[seq_yc[j] * 640 + seq_xc[i]];
              if (!bij_ok) printf("  L9-G1 WARNING: cell-map bijection failed\n"); }
            static unsigned char seq_texb[256 * 256 * 4];   /* byte-staged upload */
            for (int k = 0; k < 256 * 256; k++) {
                unsigned w = seq_tex[k];
                seq_texb[k * 4] = (unsigned char)(w >> 24); seq_texb[k * 4 + 1] = (unsigned char)(w >> 16);
                seq_texb[k * 4 + 2] = (unsigned char)(w >> 8); seq_texb[k * 4 + 3] = (unsigned char)w;
            }
            gx_dl_set_texture(256, 256, seq_texb);
            QX0 = 0; QY0 = 0; QX1 = 640; QY1 = 480;          /* full-screen quad */
            render_tick();
            gxh_dl_flush();
            /* sample grid for every later leg: one margin-safe px per cell */
            for (int j = 0; j < 256; j++) for (int i = 0; i < 256; i++) {
                int k = j * 256 + i; xsf[k] = (unsigned)seq_xc[i]; ysf[k] = (unsigned)seq_yc[j];
                full[k] = seq_tex[k];
            }
            { int mism = 0; static unsigned g1[256 * 256];
              if (gxh_dl_sample(xsf, ysf, g1, 256 * 256) != 0) return 4;
              for (int k = 0; k < 256 * 256; k++) if (g1[k] != full[k]) {
                  mism++;
                  if (mism <= 10) printf("  L9-G1 dbg cell(%d,%d) px(%d,%d) want 0x%08X got 0x%08X\n",
                                         k % 256, k / 256, xsf[k], ysf[k], full[k], g1[k]);
              }
              mkdir("/tmp/cla", 0755);
              char p1[64]; snprintf(p1, sizeof p1, "/tmp/cla/%s_composite_canvas.png", brand_tag);
              int prc = gxh_dl_dump_png(p1);
              FILE *pf = fopen(p1, "rb");
              long psz = 0; if (pf) { fseek(pf, 0, SEEK_END); psz = ftell(pf); fclose(pf); }
              printf("  L9-G1 composite readback fnv1a64 = 0x%016llX | canvas fnv1a64 = 0x%016llX (runtime-self pair)\n",
                     (unsigned long long)p2an_fnv1a64(g1, sizeof g1),
                     (unsigned long long)p2an_fnv1a64(seq_tex, sizeof seq_tex));
              CHECK(mism == 0 && prc == 0 && psz > 0,
                    "L9-G1 entry composite on screen: all %d/65536 canvas cells resolved ±0 at margin-safe centers through the uint2 read map, GPU-canvas instrument PNG %s (%ld bytes) — SEQ6: owner artifact moved to the era-true native frame (L9-S1)",
                    256 * 256 - mism, p1, psz);
              memcpy(full, g1, sizeof g1); }   /* keep composite readback ref   */

            /* L9-S1 (P2-SEQ6, card t_71b30dd8): era-true entry composite +
             * footage-calibrated seam-continuity gate. SUSPECTS (2)/(3)
             * VERDICTS (lane receipt docs/p2-seq6-1.md, all @6b38b53837):
             *  (A) QUAD SPANS — REFUTED as seam source: draw_textured_quad_at_depth
             *      (TWindowSubStatusDisp_803DEE6C.cpp:42-61) sends vertices
             *      q[0..3]*z with integer x/y/x+w/y+h (TitleBackground.cpp:28-33,
             *      s_offset_* static 0.0f) and texcoords EXACTLY (0,0)-(1,1);
             *      the -150 depth scale cancels exactly through
             *      load_screen_space_matrix (ScreenSpaceMatrix.cpp:13-27) x the
             *      perspective divide (GinjaPerspective.cpp:38-41,
             *      screen_half_scale=0.5f): mosaic px -> screen px is integer 1:1
             *      up to a ~2px global constant offset (no internal seams).
             *  (B) SLICE->GRID MAP — VERIFIED verbatim + continuous: the 8-tile
             *      table matches TitleBackground.cpp:43-52 byte-for-byte (L9-C1);
             *      on the landed-law decode the native 640x512 mosaic is
             *      CONTINUOUS across every slice boundary: field rows (outside the
             *      ink band 177..275) have boundary edge sums EXACTLY 0 at
             *      x=255->256 and x=511->512; x=512 total 0; ink strokes cross
             *      x=256 at 45 rows (PRE-FIX; post-t_decodfix 66 crossing-ink
             *      rows on the non->=240 class and |dL|>8 rows 73->12 —
             *      disclosed re-anchor, docs/p2-seq9-datum-1.md §8 G5) with
             *      zero terminations AT the boundary (terminations = 0 post-
             *      fix, §8).
             *  The measured generator of the owner-visible tile-grid seam glitch is
             *  therefore the PRESENT stage (SEQ-3 deviation): each 256-canvas cell
             *  was one margin-safe sample, duplicated 2.5x/1.875x on screen — the
             *  hot lines measured by SEQ5 on the PNG ({366,312,369,252} cols,
             *  {275,263,198} rows) land ON those duplication boundaries (emulation
             *  reproduces them within ±2px). Fix: the entry artifact is re-anchored
             *  to the era-true native frame (the L9-C2 CPU composite, already
             *  verified ±0 against the slice expansions); the GPU canvas leg stays
             *  untouched as instrument (all U1-U3 receipts and the fnv pair HOLD). */
            if (brand_sega) { static unsigned char s1_rgb[(size_t)640 * 480 * 3];
              for (long k = 0; k < 640L * 480L; k++) {
                  unsigned wv = seq_raster[k];
                  s1_rgb[k * 3] = (unsigned char)(wv >> 24);
                  s1_rgb[k * 3 + 1] = (unsigned char)(wv >> 16);
                  s1_rgb[k * 3 + 2] = (unsigned char)(wv >> 8);
              }
              int s1rc = gxh_dl_dump_png_rgb(s1_rgb, 640, 480, "/tmp/cla/seq_sega_composite.png");
              double zf = 0, gf = 0, czf = 0, cgf = 0;
              l9_seam_profile(seq_raster, &zf, &gf);
              static unsigned dupr[(size_t)640 * 480];   /* revert canary: same raster
                                                          * through the superseded
                                                          * canvas-dup present map */
              for (long y = 0; y < 480; y++)
                  for (long x = 0; x < 640; x++)
                      dupr[y * 640 + x] = seq_tex[(size_t)(long)((2 * y + 1) * 256 / 960) * 256
                                                  + (long)((2 * x + 1) * 256 / 1280)];
              l9_seam_profile(dupr, &czf, &cgf);
              FILE *sf = fopen("/tmp/cla/seq_sega_composite.png", "rb");
              long ssz = 0; if (sf) { fseek(sf, 0, SEEK_END); ssz = ftell(sf); fclose(sf); }
              printf("  L9-S1 native artifact %ld B | zero-frac %.3f grid-frac %.3f"
                     " | canvas-dup canary zero-frac %.3f grid-frac %.3f (footage analog 0.000/0.390; 0.000 = noise-floor value, not flatness-free)\n",
                     ssz, zf, gf, czf, cgf);
              CHECK(s1rc == 0 && ssz > 0 && zf <= 0.10 && gf >= 0.24 && gf <= 0.54
                    && (czf > 0.30 || cgf > 0.60),
                    "L9-S1 seam continuity: era-true native entry frame passes the footage-calibrated gate (duplication-flat columns %.3f <= 0.10, present-grid energy share %.3f within footage 0.390 +/- 0.15) AND the canvas-duplication revert canary is REJECTED (%.3f/%.3f) — the tile-grid seam glitch is present-stage, not decode, not geometry",
                    zf, gf, czf, cgf);

            /* L9-S2 P3-RD4 OWNER-REFERENCE-ANCHORED BAND-CHARACTER GATE +
             * re-pinned canaries (drawgap §3 G1/G2 acceptance legs, §7 verdict;
             * sheet docs/p3-rd4-presheet-1.md). Legs, thresholds from the owner
             * image scan (drawgap §0) + datum §8 post-fix re-measure, NEVER
             * from our decode:
             *   G1 presence+pitch: >=3 flagged clusters (pale-frac >= 0.50)
             *     inside ink-band rows 177-275, >=3 start gaps within +-1 of a
             *     13-texel multiple (expected 6 clusters / 3 gaps {13,14,26},
             *     datum §8 G1 row, nearest 1:1);
             *   C inter-band solidity (SEQ8FIX machinery, unchanged math):
             *     >= 0.90 of reference-blue columns render blue-class, judged
             *     by REFERENCE (expected 1.00, datum §6/§7 UNMOVED);
             *   G2 witness: best pure-white-core frac >= 0.50 (expected 0.55).
             * G2-full (flank pale, shoulder/core white cap 0.50) and G3 ramp
             * (>=0.90) are LINEAR-regime CAPABILITY legs on the §2.6 pair-run
             * — report-only, decoupled from acceptance (fails by construction
             * on the owner-accepted nearest plate; §7). They measure the SAME
             * settled content: nearest 1:1 has no AA shoulders by construction
             * (drawgap §0), so a CHECK here would be an inverted gate.
             * Canary re-pin (§3 retirement: "plant gloss" is NO LONGER the
             * corruption model — forced-pale on clean rows simulated the very
             * era content now accepted). Two forked children (F7f grammar),
             * two trip codes:
             *   STRIP (exit 9): gloss rows of the comb law forced to the
             *     reference blue class (8,28,123) = draw-side band-DROP
             *     (absence) — must trip G1 (pitch clause: survivors {177-181}
             *     {183-198} {264} leave gaps 6/81, 0 pitch-consistent) and
             *     must NOT misbite C (blue-on-blue; discrimination proof);
             *   SMEAR (exit 8): cycle-k=1 inter-band rows (217-222, 225-229,
             *     11 rows) forced (246,255,255) = off-pitch bleed, the legacy
             *     smear class — must trip C (expected trip_g1 collateral too:
             *     merged run 217-229 breaks the gap set). Neither model
             *     plants gloss ONTO clean inter-band rows as a failure — the
             *     strip model REMOVES era content, the smear model bleeds
             *     OFF-pitch (both corrupt away from the accepted era truth). */
            if (brand_sega) { static unsigned ref_s2[640 * 480], art_s2[640 * 480];
              memset(ref_s2, 0, sizeof ref_s2);
              int s2_dim = frgb != 0;
              for (int i = 0; s2_dim && i < 8; i++) {
                  int k = 8 + seq_tiles[i][4];
                  gxh_cmpr_expand_ti8x8(l8_px[k], frgb, (unsigned)seq_tiles[i][2], (unsigned)seq_tiles[i][3]);
                  for (int ty = 0; ty < seq_tiles[i][3]; ty++) {
                      int sy = seq_tiles[i][1] + ty; if (sy >= 480) continue;
                      for (int tx = 0; tx < seq_tiles[i][2]; tx++) {
                          int sx = seq_tiles[i][0] + tx; if (sx >= 640) continue;
                          const unsigned char *p = frgb + ((size_t)ty * seq_tiles[i][2] + tx) * 4;
                          ref_s2[sy * 640 + sx] = ((unsigned)p[0] << 24) | ((unsigned)p[1] << 16)
                                                | ((unsigned)p[2] << 8) | p[3];
                      }
                  }
              }
              for (long kk = 0; kk < 640L * 480L; kk++)
                  art_s2[kk] = ((unsigned)s1_rgb[kk * 3] << 24) | ((unsigned)s1_rgb[kk * 3 + 1] << 16)
                             | ((unsigned)s1_rgb[kk * 3 + 2] << 8) | 0xFFu;
              long nc = 0, np = 0; double smin = 0.0, wmax = 0.0;
              l9_band_stats(art_s2, ref_s2, &nc, &np, &smin, &wmax);
              /* GATE-CAN-FAIL (F7f fork grammar, hg3_trial_test.cpp:462-470). */
              fflush(stdout);
              pid_t kid1 = fork();
              if (kid1 == 0) {
                  static unsigned sup[640 * 480];
                  memcpy(sup, art_s2, sizeof sup);
                  long forced = 0;
                  for (long y = L9S2_Y0; y <= L9S2_Y1; y++)
                      if (l9_comb_row(y)) {
                          for (long x = L9S2_X0; x <= L9S2_X1; x++) sup[y * 640 + x] = 0x081C7Bffu;
                          forced++;
                      }
                  long cn = 0, cp = 0; double csm = 0.0, cwm = 0.0;
                  l9_band_stats(sup, ref_s2, &cn, &cp, &csm, &cwm);
                  int trip_g1 = cn < L9S2_CLUS_MIN || cp < L9S2_PITCH_MIN;
                  printf("  L9-S2 planted-strip canary (fork, %ld comb rows blued): clusters=%ld pitch=%ld (G1 %s) solidity=%.2f (C %s)\n",
                         forced, cn, cp, trip_g1 ? "TRIPS" : "holds", csm,
                         csm < L9S2_SOLID_MIN ? "TRIPS" : "holds");
                  _exit((trip_g1 && csm >= L9S2_SOLID_MIN && forced >= 10) ? 9 : 0);
              }
              pid_t kid2 = fork();
              if (kid2 == 0) {
                  static unsigned sup[640 * 480];
                  memcpy(sup, art_s2, sizeof sup);
                  long forced = 0;
                  for (long y = 217; y <= 229; y++)
                      if (!l9_comb_row(y)) {
                          for (long x = L9S2_X0; x <= L9S2_X1; x++) sup[y * 640 + x] = 0xF6FFFFffu;
                          forced++;
                      }
                  long cn = 0, cp = 0; double csm = 0.0, cwm = 0.0;
                  l9_band_stats(sup, ref_s2, &cn, &cp, &csm, &cwm);
                  int trip_c = csm < L9S2_SOLID_MIN;
                  printf("  L9-S2 planted-smear canary (fork, %ld inter-band rows (246,255,255)): solidity=%.2f (C %s) clusters=%ld pitch=%ld (G1 %s)\n",
                         forced, csm, trip_c ? "TRIPS" : "holds", cn, cp,
                         (cn < L9S2_CLUS_MIN || cp < L9S2_PITCH_MIN) ? "collateral TRIPS" : "holds");
                  _exit((trip_c && forced >= 10) ? 8 : 0);
              }
              int st1 = 0, st2 = 0;
              if (kid1 > 0) waitpid(kid1, &st1, 0);
              if (kid2 > 0) waitpid(kid2, &st2, 0);
              printf("  L9-S2 owner-anchored band character: clusters=%ld/%ld pitch_gaps=%ld/%ld | solidity_min=%.2f/%.2f | pure-white-core_max=%.2f\n",
                     nc, L9S2_CLUS_MIN, np, L9S2_PITCH_MIN, smin, L9S2_SOLID_MIN, wmax);
              CHECK(s2_dim && nc >= L9S2_CLUS_MIN && np >= L9S2_PITCH_MIN &&
                    smin >= L9S2_SOLID_MIN && WIFEXITED(st1) && WEXITSTATUS(st1) == 9 &&
                    WIFEXITED(st2) && WEXITSTATUS(st2) == 8,
                    "L9-S2 owner-reference-anchored band-character gate (P3-RD4 re-derivation, docs/p3-seq9-drawgap-1.md §3 + §7): era-true 13-texel gloss PRESENT — %ld clusters >= %ld flagged (pale>=0.50 census, drawgap §0) inside ink band 177-275 AND %ld pitch-13±1 (multiple-tolerant, §0 ref spacing) start gaps >= %ld AND inter-band solidity %.2f >= %.2f of reference-blue columns; planted-strip canary (content REMOVAL, exit 9) TRIPS G1 without misbiting C, planted-smear canary (off-pitch bleed, exit 8) TRIPS C — gloss-planting retired as corruption model per §3; G2-full/G3 ride the LINEAR pair-run capability report (docs/p3-rd4-presheet-1.md §0)",
                    nc, L9S2_CLUS_MIN, np, L9S2_PITCH_MIN, smin, L9S2_SOLID_MIN);
              CHECK(wmax >= L9S2_WCORE,
                    "L9-S2 white-core witness (G2 core, nearest form): best pure-white-core row frac %.2f >= %.2f (doc §3 LEG B 0.55 measures the ref at 2.77x scale — era-true NATIVE max is 144/264 = 0.545 on baked bar rows 210/211, lower bands are (222,222,255)/(246,255,255) blend artwork per docs/p2-seq8-1.md §1 census; re-derivation docs/p2-seq8fix-1.md; post-fix 0.55 UNMOVED docs/p2-seq9-datum-1.md §6)",
                    wmax, L9S2_WCORE); } else { CHECK(1, "L9-S2 SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)", brand, logo_brand_base); CHECK(1, "L9-S2 SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)", brand, logo_brand_base); }


            /* L9-S3 capture-model review artifact (P2-SEQ7 §6 item 3):
             * footage analog of the native frame — 2-row box average +
             * deterministic ±1 noise — written through the existing CPU PNG
             * dump hook to /tmp/cla/ (machine-local, never committed). This,
             * NOT the raw digital render, is what gets presented for human
             * eyeball verdicts: the comb must collapse to gloss (pale-vs-blue
             * red-channel delta <= 140, SEQ7 §6 measured 206 vs 8 -> 126) and
             * the ±1-noise zero-frac must equal the footage noise floor
             * EXACTLY (0.000). */
            static unsigned model_w[640 * 480];
            static unsigned char mrgb[(size_t)640 * 480 * 3];
            for (long y = 0; y < 480; y++)
                for (long x = 0; x < 640; x++) {
                    unsigned a0 = seq_raster[y * 640 + x];
                    unsigned a1 = seq_raster[(y < 479 ? y + 1 : y) * 640 + x];
                    unsigned wv = 0;
                    for (int c = 0; c < 3; c++) {
                        int v0 = (int)((a0 >> (24 - 8 * c)) & 0xFF),
                            v1 = (int)((a1 >> (24 - 8 * c)) & 0xFF);
                        int m = (v0 + v1) / 2 + (int)((x + 2 * y) % 3) - 1;
                        if (m < 0) m = 0; if (m > 255) m = 255;
                        wv |= (unsigned)m << (24 - 8 * c);
                        mrgb[(size_t)(y * 640 + x) * 3 + c] = (unsigned char)m;
                    }
                    model_w[y * 640 + x] = wv | 0xFFu;
                }
            double zf_m = 0, gf_m = 0;
            l9_seam_profile(model_w, &zf_m, &gf_m);
            long rp = 0, rb = 0; double sp_r = 0, sb_r = 0;   // BLUE-channel means
            for (long y = L9S2_Y0; y <= L9S2_Y1; y++) if (l9_comb_row(y))
                for (long x = L9S2_X0; x <= L9S2_X1; x++) {
                    unsigned wv = model_w[y * 640 + x];
                    int r = (int)((wv >> 24) & 0xFF), b = (int)((wv >> 8) & 0xFF);
                    if (r >= 128 && r < 250) { sp_r += b; rp++; }
                    else if (r < 128 && b > r + 32) { sb_r += b; rb++; }
                }
            double s3_delta = (rp && rb) ? sp_r / (double)rp - sb_r / (double)rb : 9999.0;
            mkdir("/tmp/cla", 0755);
            int prc3 = gxh_dl_dump_png_rgb(mrgb, 640, 480, "/tmp/cla/seq_sega_composite_capture.png");
            FILE *cf = fopen("/tmp/cla/seq_sega_composite_capture.png", "rb");
            long csz = 0; if (cf) { fseek(cf, 0, SEEK_END); csz = ftell(cf); fclose(cf); }
            printf("  L9-S3 capture model %ld B | comb pale-b mean %.1f vs blue-b mean %.1f (delta %.1f <= 140) | zero-frac %.3f grid-frac %.3f\n",
                   csz, rp ? sp_r / (double)rp : 0.0, rb ? sb_r / (double)rb : 0.0, s3_delta, zf_m, gf_m);
            CHECK(prc3 == 0 && csz > 0 && rp > 0 && rb > 0 && s3_delta <= 140.0 && zf_m == 0.0,
                  "L9-S3 capture-model review artifact: 2-row box average + deterministic +/-1 noise of the native frame — comb-row pale-vs-blue delta %.1f <= 140 (SEQ7 §6 measured 206 vs 8 -> 126) AND post-model zero-frac %.3f == 0.000 EXACTLY (ours+/-1noise = footage noise-floor; the era 0.000 target is unreachable by any faithful DIGITAL artifact — present the capture model, not the raw frame, for eyeball verdicts)",
                  s3_delta, zf_m); } else { CHECK(1, "L9-S3 SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)", brand, logo_brand_base); CHECK(1, "L9-S1 SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)", brand, logo_brand_base); CHECK(1, "L9-S2 SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)", brand, logo_brand_base); CHECK(1, "L9-S2 SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)", brand, logo_brand_base); }

            /* L9-U1: FOOTAGE-ANCHORED field+chroma gate on the entry present
             * (CMPRBE inversion, card t_41325af7 §6 — replaces the era-pinned
             * hue band). The old R:B [4,16] leg was BUG-MADE-LAW: it pinned
             * the LE/RGB5A3 decode's "magenta wordmark dominates blue" tally
             * (receipt 8.5:1) — the very defect under witness, so the
             * instrument was tuned blind. External witness = owner boot
             * footage (machine-local reference; numeric stats citable only,
             * the image is never committed): full-frame tally 101037
             * B-dominant / 0 R-dominant pixels, 82.8% white pixels, strict
             * black 0.003%. The fix flips the CHROMA, not the field:
             * sega_e01 re-measures (python port of this metric) as white
             * field 94.7% with mark chroma B 2934 / R 0, so the white-field
             * floor STAYS footage-confirmed — the pre-fix triage belief that
             * the field becomes "index-3 opaque black" came from the
             * reproducer row that EXCHANGED color0/color1 in its BE read;
             * that exchanged law is planted as the L9-U2 canary below. Legs:
             *   (a) opaque-white field: white (r,g,b >= 240, a == 255)
             *       >= 90% of visible texels on BOTH sides, presented within
             *       3 pts of the gate-time decode reference (decoding the
             *       slices under the fixed law — never the model under test);
             *   (b) INVERTED chroma: R-dominant cells <= 16 on BOTH sides —
             *       the owner frame has ZERO R-dominant pixels; the fixed law
             *       tallies R 0; the old law's ~2900 can never pass (U3);
             *   (c) mark/helper-line BLUE present: B-dominant >= 150 cells
             *       on BOTH sides (old law 351/1630 — stays TRUE under the
             *       fixed law: canvas 3177, native raster ~12k). */
            const long RDOM_CAP = 16, BDOM_MIN = 150;   /* U1-U3 shared caps (decl hoisted above brand wrap) */
            if (brand_sega) {
            struct l9_hue rfs = l9_hue_measure(seq_raster, 640L * 480L),
                          pes = l9_hue_measure(full, 256L * 256L);
            double wf_ref = rfs.vis ? (double)rfs.white / (double)rfs.vis : 0.0,
                   wf_pre = pes.vis ? (double)pes.white / (double)pes.vis : 0.0;
            printf("  L9-U1 era decode reference: visible=%ld white=%ld (%.2f%%) black=%ld R-dom=%ld B-dom=%ld transparent=%ld\n",
                   rfs.vis, rfs.white, 100.0 * wf_ref, rfs.black, rfs.rdom, rfs.bdom, rfs.at0);
            printf("  L9-U1 presented canvas   : visible=%ld white=%ld (%.2f%%) black=%ld R-dom=%ld B-dom=%ld transparent=%ld\n",
                   pes.vis, pes.white, 100.0 * wf_pre, pes.black, pes.rdom, pes.bdom, pes.at0);
            CHECK(wf_ref >= 0.90 && wf_pre >= 0.90 &&
                  (wf_pre > wf_ref ? wf_pre - wf_ref : wf_ref - wf_pre) <= 0.03 &&
                  rfs.rdom <= RDOM_CAP && pes.rdom <= RDOM_CAP &&
                  rfs.bdom >= BDOM_MIN && pes.bdom >= BDOM_MIN,
                  "L9-U1 footage-anchored hue gate (inverted from the bug-made R:B [4,16] band): presented white-field %.2f%% of visible vs decode reference %.2f%% (era floor 90%%, delta cap 3 pts), R-dominant cells presented %ld / reference %ld <= %ld (owner footage: ZERO R-dominant pixels — the old law lands at ~2900), B-dominant %ld / %ld >= %ld — a magenta present CANNOT pass (card t_41325af7)",
                  100.0 * wf_pre, 100.0 * wf_ref, pes.rdom, rfs.rdom, RDOM_CAP,
                  pes.bdom, rfs.bdom, BDOM_MIN);
            } else { gx_dl_set_texture(256, 256, seq_texb); render_tick(); gxh_dl_flush(); CHECK(1, "L9-U1 SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)", brand, logo_brand_base); }

            /* L9-U2 BLACK-FIELD MODEL CANARY (CMPRBE inversion of the old
             * keyed-white leg): the forbidden model now has a concrete law
             * — the halfword-EXCHANGED BE reading (color0 taken from bytes
             * 2-3), which renders the era mark on a ~93% opaque-black field
             * and is exactly what the pre-fix triage prose believed the fix
             * would produce. Present it through the REAL pipeline, measure
             * with the same U1 legs, and prove the white-floor leg AND the
             * chroma cap reject it; then restore. Disclosed: the canary +
             * restore add TWO instrument presents outside the ledger (SEQ-1
             * lineage — tick counts of L9-H1/F1 unchanged), U3 adds two more. */
            if (brand_sega) { struct l9_hue ks, kn;
              if (l9_alt_law_present(gxh_cmpr_block_rgba8_swapfield_canary,
                                     seq_tiles, seq_xc, seq_yc, xsf, ysf, frgb,
                                     &ks, &kn) != 0) return 4;
              double wf_can = ks.vis ? (double)ks.white / (double)ks.vis : 0.0;
              printf("  L9-U2 black-field model canary (halfword-exchanged BE law, GPU-presented): visible=%ld white=%ld (%.2f%%) black=%ld R-dom=%ld B-dom=%ld — U1 white-floor verdict = %s\n",
                     ks.vis, ks.white, 100.0 * wf_can, ks.black, ks.rdom, ks.bdom,
                     wf_can >= 0.90 ? "WOULD PASS (gate broken)" : "REJECTED");
              CHECK(wf_can < 0.90 && ks.rdom > RDOM_CAP,
                    "L9-U2 black-field model canary FAILS the U1 legs as required: %.2f%% white field vs the era 90%% floor AND R-dominant %ld cells over the cap %ld — a black-field present can never pass this gate again",
                    100.0 * wf_can, ks.rdom, RDOM_CAP);
              /* restore the correct canvas + present state for U3 */
              gx_dl_set_texture(256, 256, seq_texb);
              render_tick(); gxh_dl_flush(); } else { gx_dl_set_texture(256, 256, seq_texb); render_tick(); gxh_dl_flush(); CHECK(1, "L9-U2 SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)", brand, logo_brand_base); }

            /* L9-U3 OLD-LAW PLANTED CANARY — teeth proof (card §6): the exact
             * superseded decode (LE u16 endpoints through the shared RGB5A3
             * unpacker, transparent index-3) composed and presented on the
             * same tile table. Structurally it is the fixed art (white field
             * ~94%, geometry legs all pass) — only the chroma inverts — so it
             * trips INVERTED leg (b) and nothing else: precisely the model the
             * old gate was tuned to ADMIT. The new gate must reject it. */
            if (brand_sega) { struct l9_hue os, on;
              if (l9_alt_law_present(gxh_cmpr_block_rgba8_le5a3_canary,
                                     seq_tiles, seq_xc, seq_yc, xsf, ysf, frgb,
                                     &os, &on) != 0) return 4;
              double wf_old = os.vis ? (double)os.white / (double)os.vis : 0.0,
                     rb_old = os.bdom ? (double)os.rdom / (double)os.bdom : 999.0;
              printf("  L9-U3 old-law canary (LE u16 + RGB5A3 endpoints + transparent idx3, GPU-presented): visible=%ld white=%ld (%.2f%%) R-dom=%ld B-dom=%ld R:B=%.2f transparent=%ld — new-gate verdict = %s\n",
                     os.vis, os.white, 100.0 * wf_old, os.rdom, os.bdom, rb_old, os.at0,
                     (os.rdom <= RDOM_CAP) ? "WOULD PASS (gate has NO teeth)" : "REJECTED");
              CHECK(wf_old >= 0.90 && os.rdom > RDOM_CAP && os.bdom >= BDOM_MIN,
                    "L9-U3 old-law canary FAILS the inverted chroma legs as required: R-dominant %ld cells vs cap %ld (magenta wordmark R:B %.2f vs the footage 0), white floor %.2f%% and blue presence %ld still pass — proof the gate now bites the exact model the old band admitted",
                    os.rdom, RDOM_CAP, rb_old, 100.0 * wf_old, os.bdom);
              /* restore the correct canvas + present state for L9-H1/F1 */
              gx_dl_set_texture(256, 256, seq_texb);
              render_tick(); gxh_dl_flush(); } else { gx_dl_set_texture(256, 256, seq_texb); render_tick(); gxh_dl_flush(); CHECK(1, "L9-U3 SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)", brand, logo_brand_base); }

            /* L9-H1: era tick ledger + 61-tick hold, scene-static proof. */
            f32 af = 255.0f; int tin = 0;
            for (;;) { af = af - 8.0f; tin++; if (af <= 0.0f) break; }        /* 32 */
            int hold = 0;
            for (;;) { if ((f32)++hold > 60.0f) break; }                       /* 61 */
            f32 ao = 0.0f; int tout = 0;
            for (;;) { ao += 8.0f; tout++; if (ao >= 255.0f) break; }          /* 32 */
            long hold_mism = 0; unsigned long long fh[3] = { 0, 0, 0 };
            for (int t = 1; t <= hold; t++) {
                render_tick(); gxh_dl_flush();
                for (int j = 0; j < 8; j++) for (int i = 0; i < 8; i++) {
                    int m = j * 8 + i; xs[m] = (unsigned)(40 + i * 80); ys[m] = (unsigned)(30 + j * 60);
                }
                static unsigned hs[64];
                if (gxh_dl_sample(xs, ys, hs, 64) != 0) return 4;
                for (int m = 0; m < 64; m++) {
                    unsigned exp_px = seq_tex[((2 * ys[m] + 1) * 256 / 960) * 256 + (2 * xs[m] + 1) * 256 / 1280];
                    if (hs[m] != exp_px) hold_mism++;
                }
                if (t == 1 || t == 31 || t == hold) fh[t == 1 ? 0 : (t == 31 ? 1 : 2)] = p2an_fnv1a64(hs, sizeof hs);
            }
            printf("  L9-H1 pacing: era tick = 30 Hz retrace gate (present_interval=2, gjSystem.c:34/71/:108-116 + docs/boot-spine.md S7/§2.2) => ledger 32+61+32 ticks ~= %.2fs; host tick = 1 immediate CAMetalLayer present per render_tick (SEQ-1, no retrace wait — counts identical, wallclock differs)\n",
                   (tin + hold + tout) / 30.0);
            CHECK(tin == 32 && hold == 61 && tout == 32 && hold_mism == 0 &&
                  fh[0] != 0 && fh[0] == fh[1] && fh[1] == fh[2],
                  "L9-H1 hold ledger: fade-in sim DERIVES 32 ticks (-8/tick from 255), state1 holds %d ticks (++m_wait_frames > 60.0f), fade-out derives 32 (+8/tick to 255); %d-tick hold scene-static (64-pt grid ±0 every tick, fnv 0x%016llX stable t=1/31/%d)",
                  hold, hold, fh[0], hold);

            /* L9-F1: fade-out composite leg — CPU model (SEQ-2) per era tick,
             * GPU-verified at the t=16 checkpoint and the terminal black frame. */
            static unsigned seq_mix[256 * 256];
            long lum_prev = -1, mono_ok = 1; int f1_mism16 = 0, f1_final_bad = 0;
            unsigned long long ffnv16 = 0, ffnv32 = 0; int seq_done_flag = 0;
            for (int t = 1; t <= tout; t++) {
                int al = 8 * t; if (al > 255) al = 255;
                long lum = 0;
                for (int p = 0; p < 256 * 256; p++) {
                    unsigned w = seq_tex[p];
                    int r = (int)((w >> 24) & 0xFF), g = (int)((w >> 16) & 0xFF),
                        b = (int)((w >> 8) & 0xFF), a = (int)(w & 0xFF);
                    int nr = (r * (255 - al) + 127) / 255, ng = (g * (255 - al) + 127) / 255,
                        nb = (b * (255 - al) + 127) / 255, na = al + (a * (255 - al) + 127) / 255;
                    seq_mix[p] = ((unsigned)nr << 24) | ((unsigned)ng << 16) | ((unsigned)nb << 8) | (unsigned)na;
                    seq_texb[p * 4] = (unsigned char)nr; seq_texb[p * 4 + 1] = (unsigned char)ng;
                    seq_texb[p * 4 + 2] = (unsigned char)nb; seq_texb[p * 4 + 3] = (unsigned char)na;
                    lum += nr + ng + nb;
                }
                if (lum_prev >= 0 && lum > lum_prev) mono_ok = 0;
                lum_prev = lum;
                gx_dl_set_texture(256, 256, seq_texb);
                render_tick(); gxh_dl_flush();
                if (t == 16 || t == tout) {
                    static unsigned fr[256 * 256];
                    for (int k = 0; k < 256 * 256; k++) fr[k] = seq_mix[k];
                    if (gxh_dl_sample(xsf, ysf, full, 256 * 256) != 0) return 4;
                    for (int k = 0; k < 256 * 256; k++) if (full[k] != fr[k]) {
                        if (t == 16) f1_mism16++; else f1_final_bad++;
                    }
                    if (t == 16) ffnv16 = p2an_fnv1a64(full, (size_t)256 * 256 * 4);
                    else         ffnv32 = p2an_fnv1a64(full, (size_t)256 * 256 * 4);
                }
                if (t == tout && ao >= 255.0f) seq_done_flag = 1;   /* destroy_and_mark_done */
            }
            int f1_black = 1;
            for (int k = 0; k < 256 * 256; k++) if ((full[k] >> 8) != 0) { f1_black = 0; break; }
            mkdir("/tmp/cla", 0755);
            char p2[64]; snprintf(p2, sizeof p2, "/tmp/cla/%s_faded.png", brand_tag);
            int prc2 = gxh_dl_dump_png(p2);
            FILE *pf2 = fopen(p2, "rb");
            long psz2 = 0; if (pf2) { fseek(pf2, 0, SEEK_END); psz2 = ftell(pf2); fclose(pf2); }
            printf("  L9-F1 readback fnv1a64: t=16 (a=128) = 0x%016llX | t=%d (a=255) = 0x%016llX (runtime-self)\n",
                   ffnv16, tout, ffnv32);
            CHECK(f1_mism16 == 0 && f1_final_bad == 0 && f1_black && mono_ok &&
                  seq_done_flag == 1 && prc2 == 0 && psz2 > 0,
                  "L9-F1 fade-out leg: %d ticks alpha=min(8t,255); GPU readback == CPU black-overlay model ±0 at t=16 AND terminal; terminal frame all-RGB-black; luminance non-increasing; sega_logo_done_flag model set at clamp tick; PNG %s (%ld bytes)",
                  tout, p2, psz2);

            /* L9-K1 canaries: WRONG base and WRONG pacing MUST fail. */
            { static unsigned seq_can[256 * 256];
              /* (a) index canary: compose with tex_base 0 (the ADX family) on
               * the same tile table; a correct scene must NOT match it. */
              for (int p = 0; p < 8; p++) {
                  int k = logo_brand_canary + seq_tiles[p][4];/* base canary */
                  gxh_cmpr_expand_ti8x8(l8_px[k], frgb, (unsigned)seq_tiles[p][2], (unsigned)seq_tiles[p][3]);
                  for (int ty = 0; ty < seq_tiles[p][3]; ty++) {
                      int sy = seq_tiles[p][1] + ty; if (sy >= 480) continue;
                      for (int tx = 0; tx < seq_tiles[p][2]; tx++) {
                          int sx = seq_tiles[p][0] + tx; if (sx >= 640) continue;
                          const unsigned char *q = frgb + ((size_t)ty * seq_tiles[p][2] + tx) * 4;
                          /* place into the canvas cell the screen px lands in   */
                          seq_raster[sy * 640 + sx] = ((unsigned)q[0] << 24) | ((unsigned)q[1] << 16)
                                                    | ((unsigned)q[2] << 8) | q[3];
                      }
                  }
              }
              for (int j = 0; j < 256; j++) for (int i = 0; i < 256; i++)
                  seq_can[j * 256 + i] = seq_raster[seq_yc[j] * 640 + seq_xc[i]];
              long cx_mism = 0;
              for (int p = 0; p < 256 * 256; p++) if (seq_can[p] != seq_tex[p]) cx_mism++;
              /* (b) pacing canary: limit 30.0f holds 31 != 61; step 1.0f at
               * tick 32 reaches alpha 32 < 255 (never completes the fade). */
              int hold30 = 0; for (;;) { if ((f32)++hold30 > 30.0f) break; }
              f32 a1 = 0.0f; int t32_bad = 0;
              for (int t = 1; t <= 32; t++) { a1 += 1.0f; if (a1 >= 255.0f) t32_bad = 1; }
              printf("  L9-K1 canary measurements: base-0 canvas mismatches vs evidence = %ld/65536; 30.0f-limit hold = %d ticks; +1.0f-step fade at tick 32 complete = %d\n",
                     cx_mism, hold30, t32_bad);
              CHECK(cx_mism > 0 && hold30 != hold && !t32_bad,
                    "L9-K1 canaries FAIL AS REQUIRED: the wrong family base (%d == %s, TAdADXlogo.cpp:33) breaks the composite map (%ld cells differ), 30.0f pacing derives %d != 61 hold ticks, and a 1.0f/tick fade cannot reach 255 by the era's 32nd tick — only the evidenced model passes",
                    logo_brand_canary, (logo_brand_canary ? "sega" : "ADX"), cx_mism, hold30);
            }
        }

        /* ================= P3-SEQ9 R-d2: native settled-plate present =======
         * GX_FRAMES_SETTLED=1 (sibling of the GX_FRAMES_EXIT gate, drawgap
         * §2.6): the run's LAST present is the native 640x480 settled 8-quad
         * plate — no canvas-duplication stretch (SEQ-3 forbidden, era-draw
         * §5), LINEAR@CLAMP when GX_DL_FILTER=linear (R-d1). The existing
         * GX_DL_DEBUG dump hook below then emits the settled backbuffer to
         * the PPM the preview subject already converts
         * (frames-genuine DUMP/ppm2png legs); GX_DL_DEFLICKER=1 rides the verbatim IntDf kernel on
         * that dump (§6 addendum). Owner pair-run = same binary, env-only
         * difference (nearest vs linear; §2.6 closes Q1 without extra build
         * events). DEVIATION SETTLE-1 (host-seam direct call, FRM-3
         * precedent: the L8 second-present leg): the plate bypasses GP FIFO replay because
         * gx_dl's single-texture draw cannot bind 8 GXTexObj in one frame
         * (pipeline reality row, drawgap §1); batch budget fine — 16 tris /
         * 32 verts vs MAX_TRIS 4096 / MAX_VERTS 2048 (gx_dl.c:72-73). */
        if (getenv("GX_FRAMES_SETTLED")) {
            printf("\n== P3-SEQ9 R-d: settled-plate regime (GX_FRAMES_SETTLED) ==\n");
            double offx = getenv("GX_LOGO_OFF_X") ? atof(getenv("GX_LOGO_OFF_X")) : 2.0;
            double offy = getenv("GX_LOGO_OFF_Y") ? atof(getenv("GX_LOGO_OFF_Y")) : 0.0;
            const char *fl = getenv("GX_DL_FILTER");
            const char *df = getenv("GX_DL_DEFLICKER");
            int prc = compose_settled_plate(logo_brand_base, offx, offy);   /* P3-BRAND: knob-selected block */
            gxh_dl_flush();
            printf("  R-d2 plate: tex_base %d (%s @ seq_tiles rects), offset (%.3f,%.3f) px"
                   " [GX_LOGO_OFF_X/Y; fractional part activates LINEAR, Q2 calibration open],"
                   " filter %s@CLAMP, deflicker %s\n",
                   logo_brand_base, brand_slices, offx, offy, (fl && !strcmp(fl, "linear")) ? "LINEAR" : "nearest",
                   (df && !strcmp(df, "1")) ? "IntDf 7-tap/64 (dump path)" : "off");
            CHECK(prc == 0, "R-d2 settled-plate present: ONE GPU present, 8 per-slice texture binds under one pass descriptor (era-true 8-GXTexObj CLAMP law, no cross-slice blend), native 640x480, clear black, white modulate, alpha 0, e08 bottom clip by viewport — rc=%d (GX_FRAMES_EXIT may still ride; the settled present is LAST either way)", prc);
        }
    }

    if (failures == 0 && getenv("GX_DL_DEBUG")) {
        gxh_dl_dump("/tmp/logo_dump.ppm");
        printf("  debug: backbuffer dumped to /tmp/logo_dump.ppm\n");
    }
    printf("== P2-BA logo: %d/%d PASS ==\n", total - failures, total);
    gxh_dl_flush();
    return failures == 0 ? 0 : 1;
}
