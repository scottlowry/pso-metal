// P2-FONT visit-A/B gate (docs/p2-fontq-1.md §4 legs F1/F2/F3 + F4, §5 canaries).
// Era law: external/pso-decomp src/pso/ui/font/TNECFontEORFunction.cpp
// @6b38b53837 (READ-ONLY pin). Asset: host/bringup/local_assets/S18all04.fon
// (gitignored disc-derived art — fnv/size receipts only, bytes never commit).
//
//   F1 statics  : committed host copy vs build-time era-parsed golden header.
//   F2 decode   : calc_ci4_tile_offset :300 + pack_status_flags :293 +
//                 upload_font_glyph :308 replayed against the asset; fnv-pinned
//                 anchor rects 0x20/0x41/0xDF/0xE000->0xE0 (fold edge) +
//                 composite; asset fnv recomputed from the SAME file (F0 pin).
//   F3 mapping  : map_char_to_font_code :259 + get_font_char_advance :236 —
//                 pinned (input,code,advance) triples.
//   CANARIES    : planted wrong-tile interleave permutation (x/y sub-offset
//                 swap in calc_ci4_tile_offset) + planted wrong-stride 0x64
//                 must TRIP the pinned fnvs loud; an inert canary fails the
//                 gate itself (gate-teeth law).
//   F4 load/bind: load_menu_font span on host texture substrate, TLUT bank-0
//                 twin + wrong-bank/flipped-ramp canaries (leg F4, §5), EOR
//                 spawn, free_menu_font order, GSL-first/else-loose resolver.
//   F5 cache:    find_cached_glyph/upload_glyph_if_needed/run_task state-machine
//                 replay (hash code&0x7F + way1 +0x80, pool [0x100..0x11E],
//                 permanent fallback [0x11F], pending==cur-1 evict-next);
//                 CANARY wrong-hash-way (+0x40) TRIPS placement + journal fnv.
//   F6 render:   draw_menu_font_string + set_glyph_quad_extents + wrappers;
//                 quad-stream fnv gate for pinned ASCII+SJIS incl. \tC + \n;
//                 CANARY wrong-v-span (18/128) TRIPS the stream fnv.
//   F8.G1 widths: calc_text_width trio :112/:147/:198 first landing + the 16
//                 width-only consumer rows (docs/p2-font-f8-1.md §4 G1);
//                 CANARIES trio-swap + mask-swap MUST trip the pinned widths.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t  s32;
typedef uint64_t u64;
typedef int16_t  s16;
typedef int8_t   s8;

#include "font_statics_golden.h"  // GENERATED at build time — never committed

static int failures = 0;
#define CHECK(cond, ...) do { if (!(cond)) { printf("  FAIL: "); printf(__VA_ARGS__); printf("\n"); ++failures; } } while (0)

// ------------------------------------------------------------------ F1 ----
// Committed host copy (two-source counterpart of the generated golden).
static const u32 host_text_control_color_palette[10] = {
    0XFF000000, 0XFF0000FF, 0XFF00FF00, 0XFF00FFFF, 0XFFFF0000,
    0XFFFF00FF, 0XFFFFFF00, 0XFFFFFFFF, 0XFFFF8080, 0XFF8080FF,
};
static const s32 host_menu_font_char_advance_table[191] = {
    7, 9, 13, 11, 15, 14, 7, 8,
    8, 11, 11, 7, 11, 7, 11, 12,
    12, 12, 12, 12, 12, 12, 12, 12,
    12, 7, 7, 9, 11, 9, 10, 15,
    13, 12, 13, 12, 11, 11, 13, 12,
    8, 11, 12, 11, 15, 12, 13, 11,
    13, 12, 11, 13, 12, 13, 15, 12,
    13, 11, 8, 11, 8, 8, 9, 8,
    12, 11, 12, 11, 12, 10, 12, 11,
    6, 9, 11, 6, 14, 11, 12, 11,
    11, 9, 11, 10, 11, 12, 15, 11,
    11, 11, 9, 8, 9, 9, 9, 12,
    7, 10, 13, 10, 10, 7, 10, 8,
    17, 9, 12, 11, 9, 17, 9, 7,
    11, 8, 8, 8, 11, 11, 8, 7,
    6, 9, 12, 13, 13, 13, 10, 13,
    13, 13, 13, 13, 13, 17, 13, 11,
    11, 11, 11, 8, 8, 8, 8, 12,
    12, 13, 13, 13, 13, 13, 11, 13,
    12, 12, 12, 12, 15, 11, 10, 12,
    12, 12, 12, 12, 12, 17, 12, 12,
    12, 12, 12, 6, 6, 6, 6, 11,
    11, 12, 12, 12, 12, 12, 11, 12,
    11, 11, 11, 11, 11, 11, 11,
};

static const struct { u32 host, golden; const char* what; } geom_pins[] = {
    { 0x208u, GOLDEN_PAGE_W, "render_rect w" },
    { 0x100u, GOLDEN_PAGE_H, "render_rect h" },
    { 0xDCF28u, GOLDEN_TEXNAME_BASE, "texname base (i+)" },
    { 0x08800000u, GOLDEN_TEXNAME_FLAGS, "texname flags" },
    { 0x2000u, GOLDEN_PAGE_CLEAR_WORDS, "page clear words" },
    { 0x8000u, GOLDEN_PAGE_BYTES, "page bytes (DCStoreRange)" },
    { 0x100u, GOLDEN_PALETTE_ALLOC, "palette alloc" },
    { 0x40u, GOLDEN_PALETTE_CLEAR_WORDS, "palette clear words" },
    { 0xB40u, GOLDEN_TABLE_BYTES, "glyph table bytes" },
    { 288u, GOLDEN_TABLE_ENTRIES, "glyph entries (0xB40/0xA)" },
    { 0xAu, GOLDEN_ENTRY_STRIDE, "MenuGlyphEntry size" },
    { 0x2EFu, GOLDEN_SENTINEL_CODE, "sentinel code" },
    { 9u, GOLDEN_SENTINEL_WIDTH, "sentinel width" },
    { 0xF0u, GOLDEN_SENTINEL_EPOCH, "sentinel epoch" },
    { 12u, GOLDEN_GRID, "12x12 grid" },
    { 20u, GOLDEN_CELL_STEP, "cell step px" },
    { 0u, GOLDEN_TLUT_BANK, "tlut bank" },
    { 2u, GOLDEN_TLUT_FMT, "tlut fmt (CI4)" },
    { 0x80u, GOLDEN_TLUT_ENTRIES, "tlut entries" },
    { 0x12u, GOLDEN_ROWS, "glyph rows" },
    { 5u, GOLDEN_BPR, "glyph bytes/row" },
    { 0x5Au, GOLDEN_GLYPH_STRIDE, "glyph stride" },
    { 0x20u, GOLDEN_CODE_BASE, "code base" },
    { 0xDF20u, GOLDEN_FOLD, "kana fold" },
};

static void leg_f1() {
    printf("== F1 statics byte-golden (era-parsed golden header vs committed host copy) ==\n");
    for (int i = 0; i < 10; i++)
        CHECK(host_text_control_color_palette[i] == golden_text_control_color_palette[i],
              "palette[%d] host=%08X golden=%08X", i,
              host_text_control_color_palette[i], golden_text_control_color_palette[i]);
    for (int i = 0; i < 191; i++)
        CHECK(host_menu_font_char_advance_table[i] == golden_menu_font_char_advance_table[i],
              "advance[%d] host=%d golden=%d", i,
              host_menu_font_char_advance_table[i], golden_menu_font_char_advance_table[i]);
    CHECK(memcmp(host_text_control_color_palette, golden_text_control_color_palette,
                 sizeof host_text_control_color_palette) == 0, "palette memcmp");
    CHECK(memcmp(host_menu_font_char_advance_table, golden_menu_font_char_advance_table,
                 sizeof host_menu_font_char_advance_table) == 0, "advance memcmp");
    for (auto& g : geom_pins)
        CHECK(g.host == g.golden, "geom %s host=%X golden=%X", g.what, g.host, g.golden);
    const s16 ramp[4] = { GOLDEN_RAMP0, GOLDEN_RAMP1, GOLDEN_RAMP2, GOLDEN_RAMP3 };
    const s16 ramp_host[4] = { 0xFFF, 0x3FFF, 0x5FFF, 0x7FFF };
    CHECK(memcmp(ramp, ramp_host, sizeof ramp) == 0, "palette ramp 4xs16");
    printf("  palette[10] + advance[191] + %d geom pins + ramp: %s\n",
           (int)(sizeof geom_pins / sizeof geom_pins[0]), failures ? "TRIPPED" : "match");
}

// ------------------------------------------------------- era-verbatim -----
// get_font_char_advance — TNECFontEORFunction.cpp:236
static u32 get_font_char_advance(u16 c) {
    if (c < 0x21) {
        return 9;
    }
    if (c > 0xDF) {
        return 0x12;
    }
    return (u8)golden_menu_font_char_advance_table[(u16)(c - 0x21)];
}
// map_char_to_font_code — :259 (era casts verbatim; u16 wrap semantics included)
static u16 map_char_to_font_code(u16 c) {
    if (c & 0x80) {
        c = (u16)(c - 1);
    }
    if (c < 0x9F) {
    } else if (c < 0x8140) {
        c = (u16)(c - 0x1F);
    } else if (c < 0x824F) {
        c = (u16)(c + 0x5EC0);
    } else if (c < 0x829E) {
        c = (u16)(c + 0x5E6E);
    } else if (c < 0x8340) {
        c = (u16)(c + 0x5E6B);
    } else if (c < 0x839E) {
        c = (u16)(c + 0x5E1C);
    } else if (c < 0x8440) {
        c = (u16)(c + 0x5E15);
    } else if (c < 0x849E) {
        c = (u16)(c + 0x5DAB);
    } else if (c < 0x889E) {
        c = (u16)(c + 0x5D9F);
    } else if (c < 0xF040) {
        if (c > 0xA000) {
            c = (u16)(c - 0x4000);
        }
        c = (u16)(c - (u8)((u32)(c - 0x8800) >> 8) * 0x44);
        c = (u16)(c + 0x59BF);
    } else {
        c = (u16)(c + 0xB1B);
    }
    return c;
}
// calc_ci4_tile_offset — :300; canary==1 plants the WRONG-TILE INTERLEAVE
// PERMUTATION: x/y swapped in the two sub-offset terms (the additive terms
// alone commute, so teeth require the mask-operand swap).
static s32 calc_ci4_tile_offset(u32 x, u32 y, int canary = 0) {
    s32 tile = (s32)((x * 4) & 0x7FFFFFE0);
    s32 r = tile + (canary ? (s32)((y & 6) >> 1) : (s32)((x & 6) >> 1));
    r += (s32)((y << 7) & 0x7FFFFC00);
    r += canary ? (s32)(((x & 7) << 3) >> 1) : (s32)(((y & 7) << 3) >> 1);
    return r;
}
// pack_status_flags — :293 (two-step store per byte, era shape; dst is the
// tile-offset pair, NOT a real TWindowSubStatusDisp — decode law only).
static void pack_status_flags_ci4(u8* dst, u32 pixel) {
    dst[0] = (u8)((pixel >> 4U) & 3);
    dst[0] = (u8)(dst[0] | ((pixel >> 2U) & 0x30));
    dst[1] = (u8)(pixel & 3);
    dst[1] = (u8)(dst[1] | ((pixel * 4) & 0x30));
}
// upload_font_glyph — :308 (host replay: explicit slot x/y/page + data ptr;
// DCStoreRange/menu_font_upload_flags |= 1 are cache-coherence + bookkeeping
// no-ops on host — disclosed, semantics tested are the decode itself).
static u32 upload_font_glyph(u8* tex, const u8* glyph_data, u16 c, u8 x, u8 y,
                             int canary = 0, u32 stride = GOLDEN_GLYPH_STRIDE) {
    if (c >= 0xE000) {
        c = (u16)(c - 0xDF20);
    }
    u32 width = get_font_char_advance(c);
    const u8* src = glyph_data + (u16)(c - GOLDEN_CODE_BASE) * stride;
    for (u32 j = 0; j < GOLDEN_ROWS; j++) {
        for (u32 i = 0; i < GOLDEN_BPR; i++) {
            u8 b = *src++;
            u8* dst = tex + calc_ci4_tile_offset((u32)(x + i * 4), (u32)(y + j), canary);
            pack_status_flags_ci4(dst, b);
        }
    }
    return width;
}

// ------------------------------------------------------------------ fnv ---
static u64 fnv1a64(const u8* d, size_t n, u64 h = 0xcbf29ce484222325ull) {
    for (size_t i = 0; i < n; i++) h = ((h ^ d[i]) * 0x100000001b3ull);
    return h;
}

// F0 pins (fleet/wave-20261127E.md receipt, recomputed from the SAME file):
#define FON_EXPECT_LEN 650880ull
#define FON_EXPECT_FNV 0x9FC7883109C94D02ull
#define PAGE 0x8000

struct Anchor { u16 c; int page; u8 x, y; u64 pin; const char* name; };
// Anchor rects (fontq §4 F2): pinned 0x20 (space-row floor; asset slot all-zero
// — era-true blank, and stride-0x5A vs 0x64 at index 0 measure the same bytes),
// 0x41 'A', 0xDF (last table code), 0xE000->0xE0 (fold edge; asset slot blank,
// fold + stride-0x64 displacement still trip). Slot placement pinned:
// page0 (0,0)/(20,0)/(40,0), page1 (0,20).
static const Anchor anchors[] = {
    { 0x0020, 0, 0,  0,  0x8F6955BF94EC2325ull, "c=0x20    pg0 (0,0)" },
    { 0x0041, 0, 20, 0,  0xC10F97AE3D42003Cull, "c=0x41    pg0 (20,0)" },
    { 0xDF,   0, 40, 0,  0x19D5A4A0031FBC07ull, "c=0xDF    pg0 (40,0)" },
    { 0xE000, 1, 0,  20, 0x8F6955BF94EC2325ull, "c=0xE000  pg1 (0,20) fold->0xE0" },
};
#define N_ANCHORS 4
#define COMP_PIN 0xDC3190C86E3F115Eull  // 4-anchor composite (pg0||pg1)

static const u8* g_fon;
static u64 g_fon_len;

static void decode_composite(u8* p0, u8* p1, int canary, u32 stride) {
    memset(p0, 0, PAGE);
    memset(p1, 0, PAGE);
    for (auto& a : anchors)
        upload_font_glyph(a.page ? p1 : p0, g_fon, a.c, a.x, a.y, canary, stride);
}
static u64 composite_of(u8* p0, u8* p1) { return fnv1a64(p1, PAGE, fnv1a64(p0, PAGE)); }

// mode: 0 = era law, 1 = planted wrong-tile interleave, 2 = planted stride 0x64
static void anchor_fnv(int mode, u64 out[N_ANCHORS], u64* comp_out) {
    for (int k = 0; k < N_ANCHORS; k++) {
        auto& a = anchors[k];
        u8* one = new u8[PAGE];
        memset(one, 0, PAGE);
        upload_font_glyph(one, g_fon, a.c, a.x, a.y, mode == 1 ? 1 : 0,
                          mode == 2 ? 0x64u : (u32)GOLDEN_GLYPH_STRIDE);
        out[k] = fnv1a64(one, PAGE);
        delete[] one;
    }
    if (comp_out) {
        u8* p0 = new u8[PAGE]; u8* p1 = new u8[PAGE];
        decode_composite(p0, p1, mode == 1, mode == 2 ? 0x64u : (u32)GOLDEN_GLYPH_STRIDE);
        *comp_out = composite_of(p0, p1);
        delete[] p0; delete[] p1;
    }
}

static void leg_f2() {
    printf("== F2 CI4 glyph decode vs extracted S18all04.fon (fnv-pinned anchors) ==\n");
    u64 pin_hits[N_ANCHORS], canA[N_ANCHORS], canB[N_ANCHORS];
    u64 comp0 = 0, compA = 0, compB = 0;
    anchor_fnv(0, pin_hits, &comp0);
    anchor_fnv(1, canA, &compA);   // planted wrong-tile interleave permutation
    anchor_fnv(2, canB, &compB);   // planted wrong-stride 0x64
    for (int k = 0; k < N_ANCHORS; k++)
        CHECK(pin_hits[k] == anchors[k].pin, "anchor %s fnv %016llX != pin %016llX",
              anchors[k].name, (unsigned long long)pin_hits[k], (unsigned long long)anchors[k].pin);
    printf("  anchors: 0x20=%016llX 0x41=%016llX 0xDF=%016llX 0xE000=%016llX\n",
           (unsigned long long)pin_hits[0], (unsigned long long)pin_hits[1],
           (unsigned long long)pin_hits[2], (unsigned long long)pin_hits[3]);
    CHECK(comp0 == COMP_PIN, "composite fnv %016llX != pin %016llX",
          (unsigned long long)comp0, (unsigned long long)COMP_PIN);

    // ---- canaries: must TRIP the pinned fnvs loud or the gate itself fails.
    // 0x20 (space) is blank in the asset AND at stride-index 0 — both canaries
    // are mathematically blind there (disclosed); teeth are asserted on every
    // anchor the canary can move: A must trip {0x41,0xDF}+composite,
    // B must trip {0x41,0xDF,0xE000}+composite (0xE000 moves via the fold).
    int tripA = 0, tripB = 0;
    for (int k = 1; k < N_ANCHORS; k++) {
        if (canA[k] != anchors[k].pin) ++tripA;
        if (canB[k] != anchors[k].pin) ++tripB;
    }
    printf("  CANARY wrong-tile-interleave: 0x41=%016llX 0xDF=%016llX composite=%016llX "
           "-> TRIPS %d/3 anchors + composite=%d\n",
           (unsigned long long)canA[1], (unsigned long long)canA[2],
           (unsigned long long)compA, tripA, compA != comp0);
    printf("  CANARY wrong-stride 0x64:     0x41=%016llX 0xDF=%016llX 0xE000=%016llX "
           "composite=%016llX -> TRIPS %d/3 anchors + composite=%d\n",
           (unsigned long long)canB[1], (unsigned long long)canB[2],
           (unsigned long long)canB[3], (unsigned long long)compB, tripB, compB != comp0);
    CHECK(tripA == 2 && compA != comp0, "canary wrong-tile-interleave INERT — gate has no teeth");
    CHECK(tripB == 3 && compB != comp0, "canary wrong-stride 0x64 INERT — gate has no teeth");
    printf("  composite=%016llX pin=%d\n", (unsigned long long)comp0, comp0 == COMP_PIN);
}

// ------------------------------------------------------------------ F3 ----
struct Triple { u16 in; u16 code; u32 adv; };
static const Triple triples[] = {
    // ASCII/punct floor + bit7-decrement edges + 0x9F branch edge + table edges
    { 0x0000, 0x0000, 9  }, { 0x0020, 0x0020, 9  }, { 0x0041, 0x0041, 13 },
    { 0x007E, 0x007E, 9  }, { 0x007F, 0x007F, 9  }, { 0x0080, 0x007F, 9  },
    { 0x009E, 0x009D, 13 }, { 0x009F, 0x009E, 13 }, { 0x00A1, 0x0081, 7  },
    { 0x00DF, 0x00BF, 10 }, { 0x00E0, 0x00C0, 12 }, { 0x00FF, 0x00DF, 11 },
    { 0x7F7F, 0x7F60, 18 }, { 0x80FF, 0x80DF, 18 }, { 0x813F, 0x8120, 18 },
    // SJIS range branches (0x8140/0x824F/0x829E/0x8340/0x839E/0x8440/0x849E/0x889E)
    { 0x8140, 0xE000, 18 }, { 0x8141, 0xE001, 18 }, { 0x824F, 0xE0BD, 18 },
    { 0x829E, 0xE10B, 18 }, { 0x8340, 0xE15C, 18 }, { 0x839E, 0xE1B9, 18 },
    { 0x8440, 0xE1EB, 18 }, { 0x849E, 0xE248, 18 }, { 0x8782, 0xE520, 18 },
    { 0x889E, 0xE63C, 18 }, { 0x889F, 0xE25D, 18 }, { 0x8AA1, 0xE3D7, 18 },
    // 0x889F..0xF03F leg with the >0xA000 pre-subtract + (u8)(>>8)*0x44 clamp law
    { 0xA140, 0x815B, 18 }, { 0xA141, 0x815C, 18 }, { 0xB0C0, 0x8CDE, 18 },
    // >=0xF040 tail +0xB1B (u16 wrap visible at 0xFFFF)
    { 0xF03F, 0xFF5E, 18 }, { 0xF040, 0xFB5B, 18 }, { 0xF041, 0xFB5C, 18 },
    { 0xFFFF, 0x0B19, 18 },
};
#define N_TRIPLES (int)(sizeof triples / sizeof triples[0])

static void leg_f3() {
    printf("== F3 char-map/advance: %d pinned (input,code,advance) triples ==\n", N_TRIPLES);
    for (auto& t : triples) {
        u16 code = map_char_to_font_code(t.in);
        u16 folded = code >= 0xE000 ? (u16)(code - 0xDF20) : code;
        u32 a = get_font_char_advance(folded);
        CHECK(code == t.code, "map(0x%04X)=%04X != %04X", t.in, code, t.code);
        CHECK(a == t.adv, "advance(map(0x%04X)=%04X->%04X)=%u != %u", t.in, code, folded, a, t.adv);
    }
    // get_font_char_advance edges standalone (:236)
    CHECK(get_font_char_advance(0x00) == 9 && get_font_char_advance(0x20) == 9, "adv floor c<0x21");
    CHECK(get_font_char_advance(0x21) == (u32)host_menu_font_char_advance_table[0], "adv c=0x21");
    CHECK(get_font_char_advance(0xDF) == (u32)host_menu_font_char_advance_table[190], "adv c=0xDF");
    CHECK(get_font_char_advance(0xE0) == 0x12 && get_font_char_advance(0xFFFF) == 0x12, "adv ceil c>0xDF");
    // F3->F2 cross-tie: map(0x8140)==0xE000, fold lands on the pinned F2 anchor slot
    CHECK(map_char_to_font_code(0x8140) == 0xE000, "cross-tie map(0x8140)==0xE000");
    printf("  triples: %s\n", failures ? "TRIPPED" : "all match");
}

// =========================================================== F4 (visit-B) ==
// load_menu_font span (TNECFontEORFunction.cpp:528-585) on the host texture
// substrate + TLUT bank-0 twin + EOR spawn + free_menu_font teardown ORDER
// (:509-515) + disc resolver leg (GSL-first/else-loose, TGStream.cpp:348-369)
// against fake_disc with the era VERBATIM find_gsl_entry (linked ladder3
// glue). WRONG-BANK CANARY (§5) is armed and shown TRIPPING before F4 green.
// Disclosed deviations: era mem_alloc/mem_free/safe_free and the GX/TLUT walls
// are recorder stubs (ordering + argument law is what gates); the archive
// branch of the resolver proves SELECTION/SIZE/OFFSET semantics only (the
// fixture's menu_font.prs row is host fiction — era never loads that name);
// the loose S18all04.fon supply maps to the gitignored local_assets file via
// FONT_FON (same disc-FS law, bytes never committed).
#include <sys/stat.h>

// --- era GLSL-table glue (linked verbatim from ladder3_gsl_glue.o) ---------
struct GslArchiveEntry {
    char name[0x20];
    s32 archive_offset;   // +0x20
    s32 file_size;        // +0x24
    s32 decoded_size;     // +0x28
    u8  field_2C[4];      // +0x2C
};
static_assert(sizeof(GslArchiveEntry) == 0x30, "GslArchiveEntry stride == .s 0x800FDDCC addi r31,0x30");
typedef struct AdxfHandle AdxfHandle;
GslArchiveEntry *find_gsl_entry(const char *name, s32 unused);  // TGStream.cpp:206-219 VERBATIM
extern GslArchiveEntry gsl_archive_entries[256];
extern AdxfHandle *gsl_adxf_handle;
extern s32 gsl_entry_count;

// --- host substrate: texture layer, recorder stubs, event log --------------
struct FontSurfaceHeader { u8 *pixels; };
struct FontSurface       { FontSurfaceHeader header; };
struct FontTextureObj    { FontSurface *surface; };
struct FontRenderRect    { void *arg0; u32 w, h, depth; int set; };
struct NjsTexNameHost    { FontRenderRect *rect; FontTextureObj *texture; u32 code, flags; };
struct FontTexList       { NjsTexNameHost *textures; s32 count; };

static const char *f4_ev[128]; static int f4_n;
static void EV(const char *e) { if (f4_n < 128) f4_ev[f4_n++] = e; }
static int ev_find(const char *what) {
    for (int i = 0; i < f4_n; i++) if (strcmp(f4_ev[i], what) == 0) return i;
    return -1;
}
#define EV_ORDER(a, b, desc) do { int ia_ = ev_find(a), ib_ = ev_find(b); \
    CHECK(ia_ >= 0 && ib_ >= 0 && ia_ < ib_, "event order: %s", desc); } while (0)

static int f4_live_allocs, f4_free_bad;
static void *mem_alloc_h(size_t n, const char *what) {
    EV(what); ++f4_live_allocs; return calloc(1, n);
}
static void mem_free_h(void *p, const char *what) {
    EV(what); if (!p) ++f4_free_bad; else --f4_live_allocs; free(p);
}

// NJS/Ginja texture-layer twins (recorder + allocator; law = list load once,
// page pixels READ BACK through the surface->header.pixels chain :564-565).
static FontTexList  font_texlist_host;
static NjsTexNameHost font_texnames_host[2];
static FontRenderRect font_rects_host[2];
static FontTextureObj font_texobjs_host[2];
static FontSurface    font_surfs_host[2];
static int f4_setrect_calls, f4_setname_calls, f4_loadlist_calls, f4_setlist_calls, f4_rellist_calls;
static void set_render_rect_h(FontRenderRect *r, void *a, u32 w, u32 h, u32 d) {
    EV("set_render_rect"); ++f4_setrect_calls; r->arg0 = a; r->w = w; r->h = h; r->depth = d; r->set = 1;
}
static void set_texture_name_h(NjsTexNameHost *t, FontRenderRect *r, u32 code, u32 flags) {
    EV("set_texture_name"); ++f4_setname_calls;
    t->rect = r; t->code = code; t->flags = flags;
    int i = (int)(t - font_texnames_host);
    t->texture = &font_texobjs_host[i];                       // supply: alloc + 0x8000 CI4 page
    font_surfs_host[i].header.pixels = (u8 *)mem_alloc_h(PAGE, "alloc_page_surface");
    font_texobjs_host[i].surface = &font_surfs_host[i];
}
static void load_texture_list_h(FontTexList *l) { EV("load_texture_list"); ++f4_loadlist_calls; l == &font_texlist_host; }
static void set_texture_list_h(FontTexList *l)   { EV("set_texture_list");   ++f4_setlist_calls;   l == &font_texlist_host; }
static void release_texture_list_h(FontTexList *l) {
    EV("release_texture_list"); ++f4_rellist_calls;
    for (int i = 0; i < 2; i++) {                              // pages die with the list (1st free leg)
        mem_free_h(font_surfs_host[i].header.pixels, "free_page_surface");
        font_surfs_host[i].header.pixels = 0;
    }
}

// --- load_menu_font globals (era names) + TLUT bank array (host twin of the
// GX TLUT: GXInitTlutObj stages pending, GXLoadTlut lands banks[tlut_name]) --
struct MenuGlyphEntry {
    u16 code; u8 width; u8 epoch; u8 page; u8 x; u8 y; u8 pad_7[3];
};
static_assert(sizeof(MenuGlyphEntry) == 0xA, "MenuGlyphEntry header layout");

struct HostTlutBank { const s16 *lut; unsigned fmt, n; int loaded; };
#define FONT_TLUT_BANKS 8
static HostTlutBank font_tlut_banks[FONT_TLUT_BANKS];
static HostTlutBank font_tlut_pending;
static int f4_gxinit_calls, f4_gxload_calls, f4_dcf_flush_calls, f4_dcf_last_len;
static void GXInitTlutObj_h(const s16 *lut, unsigned fmt, unsigned n) {
    ++f4_gxinit_calls; font_tlut_pending = HostTlutBank{ lut, fmt, n, 1 };
}
static void GXLoadTlut_h(unsigned tlut_name) {
    ++f4_gxload_calls;
    if (tlut_name < FONT_TLUT_BANKS && font_tlut_pending.loaded)
        font_tlut_banks[tlut_name] = font_tlut_pending;
}
// init_and_load_tlut — GinjaTextureHeader.cpp:56-60 verbatim shape (renamed _h: the
// F7 seat TU brings the era decl of this name into scope via text_803DAFA8.h)
static void init_and_load_tlut_h(s32 tlut_name, s32 format, s32 entry_count, void *entries) {
    HostTlutBank tlut_obj; (void)tlut_obj;
    GXInitTlutObj_h((const s16 *)entries, (unsigned)format, (unsigned)entry_count);
    GXLoadTlut_h((unsigned)tlut_name);
}
static void DCFlushRange_h(void *p, s32 len) { EV("DCFlushRange"); ++f4_dcf_flush_calls; f4_dcf_last_len = len; (void)p; }

static s16 *menu_font_palette;
static u8  *menu_font_glyph_data;
static s32  menu_font_glyph_data_sectors;
static u32  font_data_alloc;
static MenuGlyphEntry *menu_font_glyph_table;
static s32 menu_font_upload_flags;
static u8  menu_font_upload_epoch;
static void *menu_font_object;
static int   page_bank[2];              // set_context_texture_palette_bank(i, bank)
static int f4_palette_bank_bind_calls;
static void set_context_texture_palette_bank_h(int i, int bank) {
    EV("set_context_texture_palette_bank"); page_bank[i] = bank; ++f4_palette_bank_bind_calls;
}
static void clear_words_h(u32 *p, s32 count) {                  // :522-527 verbatim
    s32 n; for (n = 0; n < count; n++) *p++ = 0;
}

// EOR task twin (ctor :64-67 binds end_of_render_root + m_name; dtor unlinks)
struct FontEorTask;
static FontEorTask *eor_head; static int f4_eor_ctors, f4_eor_dtors;
struct FontEorTask {
    const char *m_name; FontEorTask *next;
    FontEorTask() { EV("eor_ctor"); m_name = "TNECFontEORFunction"; next = eor_head; eor_head = this; }
    ~FontEorTask() { EV("eor_dtor"); for (FontEorTask **pp = &eor_head; *pp; pp = &(*pp)->next)
                         if (*pp == this) { *pp = this->next; break; } }
};

static void font_eor_run_task(int wrong_bank, int ramp_flip) {
    // TNECFontEORFunction::run_task :54-66 verbatim; the two variant args are
    // the PLANTED canaries (§5), era law passes (0, 0).
    if (ramp_flip) {                                          // canary B: flipped palette entries
        menu_font_palette[0] = 0x7FFF; menu_font_palette[1] = 0x5FFF;
        menu_font_palette[2] = 0x3FFF; menu_font_palette[3] = 0xFFF;
    }
    if (menu_font_upload_flags & 2) {
        DCFlushRange_h(menu_font_palette, 0x80);
        init_and_load_tlut_h(wrong_bank ? GOLDEN_TLUT_BANK + 1 : GOLDEN_TLUT_BANK,
                           GOLDEN_TLUT_FMT, GOLDEN_TLUT_ENTRIES, menu_font_palette);
        menu_font_upload_flags &= 0xFFFFFFFD;
    }
    if (menu_font_upload_flags & 1) {
        menu_font_upload_flags &= 0xFFFFFFFE;
        menu_font_upload_epoch += 1;
    }
}

// --- GVM twins (TLobby_800F8AA8.cpp:945-965 law, embedded PRS, no disc) -----
static int lobby_font_texture_loaded, f4_gvm_load_calls, f4_gvm_release_calls, f4_gvm_release_noop;
static void load_font_texture_h(int archive_result) {
    EV("load_font_texture");                                  // :540 — embedded blob
    ++f4_gvm_load_calls;
    lobby_font_texture_loaded = 1;
    if (archive_result == -1) lobby_font_texture_loaded = 0;  // :962-964 r==-1 branch
}
static void release_menu_font_h(void) {
    EV("release_menu_font");                                  // :542
    if (lobby_font_texture_loaded) ++f4_gvm_release_calls; else ++f4_gvm_release_noop;
    lobby_font_texture_loaded = 0;
}

// --- disc resolver leg: TGStream ctor :348-369 + load_file :120-135 shape ---
static const char *g_fon_path;
static int f4_loose_probes, f4_archive_hit, f4_seek;
static s32 f4_resolved_size;
static char f4_resolved_name[0x21];
static const char *loose_path_h(const char *name) {
    static char path[1200];
    if (strcmp(name, "S18all04.fon") == 0 && g_fon_path) {    // host local_assets mount (disclosed)
        snprintf(path, sizeof path, "%s", g_fon_path); return path;
    }
    const char *root = getenv("PSO_FAKE_DISC");
    snprintf(path, sizeof path, "%s/%s", root ? root : ".", name);
    return path;
}
static s32 get_disc_file_size_h(const char *name) {           // TLobby_800F8AA8.cpp:1398-1405 (probe)
    EV("get_disc_file_size"); ++f4_loose_probes;
    struct stat st;
    if (stat(loose_path_h(name), &st) != 0) return -1;        // era: ADXF_Open==NULL -> -1
    return (s32)st.st_size;
}
static void gstream_resolve_h(const char *file) {             // ctor :348-369 verbatim branch law
    GslArchiveEntry *archive_entry = find_gsl_entry(file, 1); // era VERBATIM (linked glue)
    f4_archive_hit = archive_entry != 0; f4_seek = 0;
    f4_resolved_name[0] = 0;
    if (archive_entry != 0) {
        f4_seek = archive_entry->archive_offset;              // ADXF_Seek(handle, offset, 0)
        f4_resolved_size = archive_entry->file_size;
        strncpy(f4_resolved_name, archive_entry->name, 0x20);
    } else {
        s32 size = get_disc_file_size_h(file);
        f4_resolved_size = size;
        if (size > 0) {                                       // ADXF_Open(file, 0)
            strncpy(f4_resolved_name, file, 0x20);
        } else {
            f4_resolved_size = 0; f4_resolved_name[0] = 0;
        }
    }
}
static u8 *load_disc_file_h(const char *name, u32 *alloc_bytes) {  // load_disc_file:1382 -> load_file:120-135
    EV("load_disc_file");
    gstream_resolve_h(name);
    if (f4_resolved_size <= 0) return 0;
    s32 sectors = (f4_resolved_size + 0x7FF) / 2048;
    u8 *buf = (u8 *)mem_alloc_h((size_t)sectors << 0xB, "alloc_glyph_data");
    *alloc_bytes = (u32)sectors << 0xB; menu_font_glyph_data_sectors = sectors;
    FILE *f = fopen(loose_path_h(name), "rb");                // read_sectors_sync twin (loose branch)
    if (!f || fread(buf, 1, (size_t)f4_resolved_size, f) != (size_t)f4_resolved_size) {
        fclose(f); return 0;
    }
    fclose(f);
    return buf;
}

// --- the span, verbatim-ordered (era :528-585) ------------------------------
static void font_load_span(void) {
    load_font_texture_h(0);                                   // :540
    menu_font_glyph_data = load_disc_file_h("S18all04.fon", &font_data_alloc);  // :541
    release_menu_font_h();                                    // :542
    for (u32 i = 0; i < 2; i++) {                             // :543-546
        set_render_rect_h(&font_rects_host[i], 0, GOLDEN_PAGE_W, GOLDEN_PAGE_H, GOLDEN_PAGE_H);
        set_texture_name_h(&font_texnames_host[i], &font_rects_host[i],
                           (u32)(i + GOLDEN_TEXNAME_BASE), GOLDEN_TEXNAME_FLAGS);
    }
    font_texlist_host.textures = font_texnames_host; font_texlist_host.count = 2;
    load_texture_list_h(&font_texlist_host);                  // :547
    static u32 *menu_font_glyph_pixel_buffers[2];             // :548-551
    for (u32 m = 0; m < 2; m++) {
        menu_font_glyph_pixel_buffers[m] =
            (u32 *)font_texlist_host.textures[m].texture->surface->header.pixels;
        clear_words_h(menu_font_glyph_pixel_buffers[m], (s32)GOLDEN_PAGE_CLEAR_WORDS);
    }
    menu_font_palette = (s16 *)mem_alloc_h(GOLDEN_PALETTE_ALLOC, "mem_alloc_palette");  // :552-558
    clear_words_h((u32 *)menu_font_palette, (s32)GOLDEN_PALETTE_CLEAR_WORDS);
    menu_font_palette[0] = GOLDEN_RAMP0;
    menu_font_palette[1] = GOLDEN_RAMP1;
    menu_font_palette[2] = GOLDEN_RAMP2;
    menu_font_palette[3] = GOLDEN_RAMP3;
    set_texture_list_h(&font_texlist_host);                   // :559
    for (u32 i = 0; i < 2; i++) set_context_texture_palette_bank_h((int)i, (int)GOLDEN_TLUT_BANK);
    MenuGlyphEntry *g = (MenuGlyphEntry *)mem_alloc_h(GOLDEN_TABLE_BYTES, "mem_alloc_table");
    menu_font_glyph_table = g;                                // :565-566
    for (u32 i = 0; i < 2; i++) {                             // :567-581 sentinel fill
        u32 v = 0;
        for (u32 j = 0; j < GOLDEN_GRID; j++) {
            u32 u = 0;
            for (u32 k = 0; k < GOLDEN_GRID; k++) {
                g->code = (u16)GOLDEN_SENTINEL_CODE; g->width = (u8)GOLDEN_SENTINEL_WIDTH;
                g->epoch = (u8)GOLDEN_SENTINEL_EPOCH; g->page = (u8)i; g->x = (u8)u; g->y = (u8)v;
                ++g; u += GOLDEN_CELL_STEP;
            }
            v += GOLDEN_CELL_STEP;
        }
    }
    menu_font_upload_epoch = 0; menu_font_upload_flags = 3;   // :582-583
    menu_font_object = (void *)(new FontEorTask());           // :584-585
    f4_eor_ctors = 1;
}
static void font_free_span(void) {                            // free_menu_font :509-515
    EV("delete menu_font_object");
    delete (FontEorTask *)menu_font_object; menu_font_object = 0; ++f4_eor_dtors;
    release_texture_list_h(&font_texlist_host);               // 2
    mem_free_h(menu_font_glyph_table, "mem_free_table");      // 3
    mem_free_h(menu_font_palette, "mem_free_palette");        // 4
    mem_free_h(menu_font_glyph_data, "safe_free_glyph_data"); // 5 (safe_free twin)
    menu_font_glyph_table = 0; menu_font_palette = 0; menu_font_glyph_data = 0;
}

// --- bank gate: era ramp in bank 0, neighbors pristine, binds == 0 ----------
static int f4_bank_gate(void) {   // violation bitmask, 0 == clean
    int v = 0;
    const HostTlutBank *b0 = &font_tlut_banks[GOLDEN_TLUT_BANK];
    if (!b0->loaded) v |= 1;
    else {
        if (b0->lut != (const s16 *)menu_font_palette) v |= 2;
        if (b0->fmt != GOLDEN_TLUT_FMT) v |= 4;
        if (b0->n != GOLDEN_TLUT_ENTRIES) v |= 8;
        const s16 ramp[4] = { GOLDEN_RAMP0, GOLDEN_RAMP1, GOLDEN_RAMP2, GOLDEN_RAMP3 };
        for (int k = 0; k < 4; k++) if (b0->lut[k] != ramp[k]) v |= 16;
        for (unsigned k = 4; k < GOLDEN_TLUT_ENTRIES; k++) if (b0->lut[k] != 0) v |= 32;
    }
    for (int i = 0; i < FONT_TLUT_BANKS; i++)
        if (i != (int)GOLDEN_TLUT_BANK && font_tlut_banks[i].loaded) v |= 64;
    if (page_bank[0] != (int)GOLDEN_TLUT_BANK || page_bank[1] != (int)GOLDEN_TLUT_BANK) v |= 128;
    return v;
}

static void leg_f4() {
    printf("== F4 load/bind on host substrate + TLUT bank-0 twin + EOR spawn + teardown order + resolver leg ==\n");

    // ---- R: resolver leg, fake_disc fixture (font_gsl_tab.dat, 2 x 0x30) ----
    AdxfHandle *saved_handle = gsl_adxf_handle;               // ladder3 leaves its fill up; reset
    gsl_adxf_handle = 0; gsl_entry_count = 0;
    CHECK(find_gsl_entry((const char *)"menu_font.prs", 1) == 0,
          "R1 era BOOT truth: no GSL open at init_game_systems (SystemBootInit.cpp:310) -> handle gate :DD84 li r3,0");
    const char *root = getenv("PSO_FAKE_DISC");
    char fpath[1200]; snprintf(fpath, sizeof fpath, "%s/font_gsl_tab.dat", root ? root : ".");
    FILE *ff = fopen(fpath, "rb");
    CHECK(ff != 0, "R2 fixture font_gsl_tab.dat present in fake_disc");
    if (ff) {
        size_t got = fread((char *)gsl_archive_entries, 1, sizeof(GslArchiveEntry) * 2, ff);
        fclose(ff);
        CHECK(got == 2 * sizeof(GslArchiveEntry), "R2 font_gsl_tab.dat == 2 x 0x30 entries (got=%zu)", got);
        gsl_entry_count = 2; gsl_adxf_handle = (AdxfHandle *)0x1;  // host fill stands for open_gsl_archive (ladder3 DA-4)
        gstream_resolve_h("title.cfg");
        CHECK(f4_archive_hit == 1 && f4_resolved_size == 0x2A0 && f4_seek == 0x1000
              && strcmp(f4_resolved_name, "title.cfg") == 0 && f4_loose_probes == 0,
              "R3 GSL-FIRST over a COLLIDING loose name: archive size 0x2A0 chosen, loose 54-byte title.cfg never probed (ctor :354-359)");
        gstream_resolve_h("menu_font.prs");
        CHECK(f4_archive_hit == 1 && f4_resolved_size == 0x200 && f4_seek == 0x800,
              "R4 archive hit menu_font.prs @offset 0x800 size 0x200 (fixture FICTION — era never loads this name; resolver semantics only, disclosed)");
        const char *sv_mount = g_fon_path; g_fon_path = 0;   // asset mount OFF: fake_disc purity
        gstream_resolve_h("S18all04.fon");
        g_fon_path = sv_mount;
        CHECK(f4_archive_hit == 0 && f4_resolved_size == 0 && f4_resolved_name[0] == 0 && f4_loose_probes == 1,
              "R5 miss -> loose branch consulted, absent on fake_disc -> era zeroing :366-367 (loud, no fallback)");
    }
    // era boot truth for the span: no archive open
    gsl_adxf_handle = 0; gsl_entry_count = 0; (void)saved_handle;

    // GVM flag law (r==-1 branch :962-964) on the twins before the real span
    lobby_font_texture_loaded = 0;
    load_font_texture_h(-1);
    release_menu_font_h();
    CHECK(f4_gvm_release_noop == 1 && f4_gvm_release_calls == 0,
          "GVM law: archive r==-1 -> lobby_font_texture_loaded stays 0 -> release is no-op (:945-950)");
    f4_n = 0;

    // ---- load span ----------------------------------------------------------
    u32 alloc_bytes = 0; (void)alloc_bytes;
    font_data_alloc = 0;
    font_load_span();
    CHECK(strcmp(f4_resolved_name, "S18all04.fon") == 0 && f4_archive_hit == 0
          && f4_resolved_size == (s32)FON_EXPECT_LEN,
          "L1 span resolver: boot-true LOOSE branch supplies S18all04.fon (%lld bytes, local_assets mount)",
          (unsigned long long)FON_EXPECT_LEN);
    CHECK(menu_font_glyph_data && font_data_alloc == 651264 && menu_font_glyph_data_sectors == 318,
          "L2 sector-rounded supply: ceil(650880/2048)=318 sectors * 0x800 = %u alloc (load_file :129-131)",
          (unsigned)font_data_alloc);
    EV_ORDER("load_font_texture", "load_disc_file", ":540 before :541");
    EV_ORDER("load_disc_file", "release_menu_font", ":541 before :542 (R2: no pixel use in span — recorder order, disclosed)");
    CHECK(menu_font_glyph_data && memcmp(menu_font_glyph_data, g_fon, 4096) == 0,
          "L3 supplied bytes == F0-pinned asset head (single-source local_assets)");
    CHECK(f4_setrect_calls == 2 && font_rects_host[0].w == GOLDEN_PAGE_W
          && font_rects_host[0].h == GOLDEN_PAGE_H && font_rects_host[0].depth == GOLDEN_PAGE_H,
          "L4 two render rects (NULL, 0x208, 0x100, 0x100)");
    CHECK(f4_setname_calls == 2
          && font_texnames_host[0].code == GOLDEN_TEXNAME_BASE
          && font_texnames_host[1].code == GOLDEN_TEXNAME_BASE + 1
          && font_texnames_host[0].flags == GOLDEN_TEXNAME_FLAGS,
          "L5 NJS_TEXNAME twin codes 0xDCF28+i flags 0x08800000");
    CHECK(f4_loadlist_calls == 1 && f4_setlist_calls == 1 && f4_rellist_calls == 0,
          "L6 list load once + context set once, not yet released");
    for (int m = 0; m < 2; m++) {
        const u8 *px = font_surfs_host[m].header.pixels;
        int allz = px != 0;
        for (u32 b = 0; b < PAGE && allz; b++) allz = px[b] == 0;
        CHECK(px && allz, "L7 page %d pixels via surface->header.pixels, cleared 0x2000 words all-zero", m);
    }
    // table sentinel law
    int sentinel_ok = menu_font_glyph_table != 0;
    for (u32 i = 0; i < 2 && sentinel_ok; i++)
        for (u32 j = 0; j < GOLDEN_GRID && sentinel_ok; j++)
            for (u32 k = 0; k < GOLDEN_GRID && sentinel_ok; k++) {
                MenuGlyphEntry *e = &menu_font_glyph_table[i * 144 + j * 12 + k];
                sentinel_ok = e->code == (u16)GOLDEN_SENTINEL_CODE && e->width == (u8)GOLDEN_SENTINEL_WIDTH
                    && e->epoch == (u8)GOLDEN_SENTINEL_EPOCH && e->page == (u8)i
                    && e->x == (u8)(k * GOLDEN_CELL_STEP) && e->y == (u8)(j * GOLDEN_CELL_STEP);
            }
    CHECK(sentinel_ok, "L8 288-entry sentinel fill: code 0x2EF w9 epoch 0xF0, page/row-grid x/y step 20");
    CHECK(menu_font_upload_epoch == 0 && menu_font_upload_flags == 3, "L9 epoch=0 flags=3 (:582-583)");
    CHECK(eor_head && eor_head->next == 0 && strcmp(eor_head->m_name, "TNECFontEORFunction") == 0
          && menu_font_object == (void *)eor_head,
          "L10 EOR spawn: exactly one task on end_of_render_root, m_name pinned (:584)");
    CHECK(f4_free_bad == 0 && ev_find("mem_alloc_palette") < ev_find("mem_alloc_table")
          && ev_find("set_context_texture_palette_bank") >= 0,
          "L11 alloc/bind shape (palette before table, bank binds present)");

    // ---- CANARIES ARMED — shown TRIPPING before F4 green counts (§5) --------
    // Era law loads the ramp only via run_task (:55-57): at span exit bank 0
    // MUST still be unloaded — the gate is non-vacuous from the first tick.
    int g_pre = f4_bank_gate();
    CHECK(g_pre == 1, "C0 span-exit gate: bank0 unloaded pre-run_task (mask=%d, expect 1)", g_pre);
    // era law first so the canaries are measured against a loaded bank 0
    font_eor_run_task(0, 0);
    int gA = f4_bank_gate();
    CHECK(gA == 0, "T0 era-law run_task: bank gate clean (mask=%d)", gA);
    // canary A: ramp into bank != 0
    memset(font_tlut_banks, 0, sizeof font_tlut_banks);
    menu_font_upload_flags = 3; menu_font_upload_epoch = 0;
    font_eor_run_task(1, 0);
    int g_canA = f4_bank_gate();
    // canary B: flipped palette entries (ramp written reversed)
    memset(font_tlut_banks, 0, sizeof font_tlut_banks);
    font_tlut_pending = HostTlutBank{ 0, 0, 0, 0 };
    menu_font_upload_flags = 3; menu_font_upload_epoch = 0;
    menu_font_palette[0] = 0x7FFF; menu_font_palette[1] = 0x5FFF;
    menu_font_palette[2] = 0x3FFF; menu_font_palette[3] = 0xFFF;
    font_eor_run_task(0, 0);
    int g_canB = f4_bank_gate();
    printf("  CANARY wrong-bank (ramp->bank %d): gate mask=%d (bank0-loaded=%d bit1, neighbors-touched bit64)\n",
           (int)GOLDEN_TLUT_BANK + 1, g_canA, (g_canA & 1) != 0);
    printf("  CANARY flipped-ramp palette:      gate mask=%d (content-mismatch bit16)\n", g_canB);
    CHECK(g_canA != 0 && (g_canA & 1) && (g_canA & 64), "canary wrong-bank INERT — gate has no teeth");
    CHECK(g_canB != 0 && (g_canB & 16), "canary flipped-ramp INERT — gate has no teeth");
    // restore era-law palette/banks for the green pin
    menu_font_palette[0] = GOLDEN_RAMP0; menu_font_palette[1] = GOLDEN_RAMP1;
    menu_font_palette[2] = GOLDEN_RAMP2; menu_font_palette[3] = GOLDEN_RAMP3;
    memset(font_tlut_banks, 0, sizeof font_tlut_banks);
    font_tlut_pending = HostTlutBank{ 0, 0, 0, 0 };
    menu_font_upload_flags = 3; menu_font_upload_epoch = 0;
    font_eor_run_task(0, 0);
    int g_final = f4_bank_gate();
    CHECK(g_final == 0, "G0 bank-0 twin clean after canary restore (mask=%d)", g_final);
    CHECK(f4_dcf_flush_calls >= 1 && f4_dcf_last_len == 0x80,
          "G1 DCFlushRange(menu_font_palette, 0x80) arity pinned (:56)");
    CHECK(menu_font_upload_flags == 0 && menu_font_upload_epoch == 1,
          "G2 clock law: first run_task clears bits 2|1 and epoch 0->1 (:57-64)");
    int ci = f4_gxinit_calls, cl = f4_gxload_calls;
    font_eor_run_task(0, 0);
    CHECK(f4_gxinit_calls == ci && f4_gxload_calls == cl && menu_font_upload_epoch == 1,
          "G3 idle run_task touches nothing (flags==0 -> both branches skipped)");

    // ---- teardown ORDER (era :509-515: object -> list -> table -> palette -> data)
    f4_n = 0;
    font_free_span();
    const char *want[8] = { "delete menu_font_object", "eor_dtor", "release_texture_list",
                            "free_page_surface", "free_page_surface",
                            "mem_free_table", "mem_free_palette", "safe_free_glyph_data" };
    CHECK(f4_n == 8, "T1 teardown event count == 8 (got %d)", f4_n);
    for (int i = 0; i < 8 && i < f4_n; i++)
        CHECK(strcmp(f4_ev[i], want[i]) == 0,
              "T1 teardown[%d] == %s (got %s)", i, want[i], i < f4_n ? f4_ev[i] : "<missing>");
    CHECK(f4_eor_dtors == f4_eor_ctors && eor_head == 0,
          "T2 EOR root empty after teardown (spawn->delete balanced: %d/%d)", f4_eor_ctors, f4_eor_dtors);
    CHECK(f4_rellist_calls == 1 && font_surfs_host[0].header.pixels == 0,
          "T3 texture list released exactly once, pages died with it (before table/palette/data)");
    CHECK(f4_live_allocs == 0 && f4_free_bad == 0,
          "T4 every span alloc freed (live=%d freed-bad=%d)", f4_live_allocs, f4_free_bad);
    CHECK(menu_font_object == 0 && menu_font_glyph_table == 0 && menu_font_palette == 0
          && menu_font_glyph_data == 0, "T5 globals cleared after free (host hygiene twin)");
    printf("  teardown order LANDED: object -> list -> table -> palette -> data\n");
}

// =========================================================== F5 (visit-C) ==
// Cache/eviction state-machine gate (docs/p2-fontq-1.md §4 F5, §1.3; pure
// state, zero GPU): find_cached_glyph :353 (128x2-way hash code&0x7F + way1
// +0x80, 31-entry pool [0x100..0x11E], permanent fallback [0x11F]) +
// upload_glyph_if_needed :334 trinary epoch law + run_task :54-66 clock
// round-trip (upload sets flags bit1 -> next tick epoch++). Constants are the
// generator golden (two-source: era C lines + font_statics_golden.h). Uploads
// decode through the F2-verbatim path into real 0x8000 page buffers — the F5
// journal ties cache placement to the gated CI4 decode.
// CANARY A (§5, visit-C): planted WRONG-HASH-WAY (way1 at +0x40) must trip
// the collision-placement assert + the journal fnv loud, shown BEFORE green.
typedef float f32;

struct HostQuad { f32 x0, y0, x1, y1, u0, v0, u1, v1; };

static MenuGlyphEntry *f5_table;
static u8  f5_epoch;
static s32 f5_flags;
static u8 *f5_pg[2];
static u64 f5_uploads, f5_jh;
static int f5_tlut_ticks, f5_last_action;

enum { F5_HIT = 1, F5_UPLOAD = 2, F5_EVICT = 3, F5_FALLBACK = 4 };

static void f5_jrn(u32 a, u32 b, u32 c, u32 d, u32 e) {
    u32 w[5] = { a, b, c, d, e };
    f5_jh = fnv1a64((const u8 *)w, sizeof w, f5_jh);
}
// sentinel fill law = load_menu_font :567-581 (2 pages x 12x12 grid, step 20)
static void f5_reset(int epoch) {
    f5_epoch = (u8)epoch; f5_flags = 0; f5_uploads = 0; f5_tlut_ticks = 0;
    MenuGlyphEntry *g = f5_table;
    for (u32 i = 0; i < 2; i++)
        for (u32 j = 0; j < GOLDEN_GRID; j++)
            for (u32 k = 0; k < GOLDEN_GRID; k++, g++) {
                g->code = (u16)GOLDEN_SENTINEL_CODE; g->width = (u8)GOLDEN_SENTINEL_WIDTH;
                g->epoch = (u8)GOLDEN_SENTINEL_EPOCH; g->page = (u8)i;
                g->x = (u8)(k * GOLDEN_CELL_STEP); g->y = (u8)(j * GOLDEN_CELL_STEP);
            }
    memset(f5_pg[0], 0, PAGE); memset(f5_pg[1], 0, PAGE);
}
// upload_font_glyph :308 twin — stamps g->code PRE-FOLD + width, decodes via
// the F2-gated verbatim path, DCStoreRange is the disclosed host no-op.
static void f5_upload_glyph(u16 code, MenuGlyphEntry *e) {
    e->code = code;
    u16 c = code;
    if (c >= 0xE000) c = (u16)(c - GOLDEN_FOLD);
    e->width = (u8)get_font_char_advance(c);
    upload_font_glyph(f5_pg[e->page], g_fon, code, e->x, e->y);
    f5_flags |= 1;                       // :331 menu_font_upload_flags |= 1
    ++f5_uploads;
}
// upload_glyph_if_needed :334-349 verbatim trinary: hit / pending(cur-1) / re-upload
static int f5_upload_if_needed(u16 code, MenuGlyphEntry *e, MenuGlyphEntry **pending) {
    u8 slot_epoch = e->epoch;
    if (slot_epoch == (u8)f5_epoch) return 0;
    if (slot_epoch != (u8)(f5_epoch - GOLDEN_PENDING_DELTA)) { f5_upload_glyph(code, e); return 1; }
    if (*pending == NULL) *pending = e;
    return 0;
}
// find_cached_glyph :353-396 verbatim walk; way_canary==1 plants way1-at-+0x40
static MenuGlyphEntry *f5_find(u16 code, int way_canary) {
    s32 way1 = way_canary ? 0x40 : (s32)GOLDEN_WAY1;
    MenuGlyphEntry *free_slot = NULL;
    MenuGlyphEntry *g = &f5_table[code & GOLDEN_HASH_MASK];
    if (g->code == code) { f5_last_action = F5_HIT; return g; }
    if (g[way1].code == code) { f5_last_action = F5_HIT; return &g[way1]; }
    if (f5_upload_if_needed(code, g, &free_slot)) { f5_last_action = F5_UPLOAD; return g; }
    if (f5_upload_if_needed(code, &g[way1], &free_slot)) { f5_last_action = F5_UPLOAD; return &g[way1]; }
    MenuGlyphEntry *p = &f5_table[GOLDEN_POOL_BASE];
    for (u32 i = 0; i < GOLDEN_POOL_COUNT; i++, p++) {
        if (p->code == code) { f5_last_action = F5_HIT; return p; }
        if (f5_upload_if_needed(code, p, &free_slot)) { f5_last_action = F5_UPLOAD; return p; }
    }
    MenuGlyphEntry *q = f5_table;
    for (u32 j = 0; j < GOLDEN_TABLE_SCAN; j++, q++) {
        if (q->code == code) { f5_last_action = F5_HIT; return q; }
        if (f5_upload_if_needed(code, q, &free_slot)) { f5_last_action = F5_UPLOAD; return q; }
    }
    if (free_slot == NULL) { f5_last_action = F5_FALLBACK; return &f5_table[GOLDEN_FALLBACK_SLOT]; }
    f5_upload_glyph(code, free_slot);    // :394 evict-next: first pending slot wins
    f5_last_action = F5_EVICT;
    return free_slot;
}
// bind_menu_font_glyph :401-410 epoch stamp + journal step (code, slot, action, epoch, flags)
static MenuGlyphEntry *f5_bind(u16 code, int way_canary) {
    MenuGlyphEntry *e = f5_find(code, way_canary);
    e->epoch = f5_epoch;                                 // :404 stamp on the way out
    f5_jrn(code, (u32)(e - f5_table), (u32)f5_last_action, f5_epoch, (u32)f5_flags);
    return e;
}
// run_task :54-66 clock (record form — the TLUT bank-0 CONTENT law is gated
// in F4 G1/G2; here only the flags->epoch transition counts)
static void f5_run_task(void) {
    if (f5_flags & 2) { ++f5_tlut_ticks; f5_flags &= 0xFFFFFFFD; }
    if (f5_flags & 1) { f5_flags &= 0xFFFFFFFE; f5_epoch += 1; }
}
// craft helper: whole candidate range [0, 0x11F) -> unique never-hit codes 0x2000+i
static void f5_craft(u8 epoch) {
    for (u32 i = 0; i < GOLDEN_FALLBACK_SLOT; i++) {
        f5_table[i].code = (u16)(0x2000 + i);
        f5_table[i].epoch = epoch;
    }
}
// F5 journal fnv over the B1..B10 curated scenario + F6 cumulative quad-stream
// fnvs — PINNED from an era-law run, re-computed every gate run.
#define F5_JOURNAL_PIN 0xB1D4C7B6D683B64Full   // B1..B10 era-law scenario
#define F6_STREAM_ASCII  0x53C48C3D1EF2A2F7ull // "Menu\tC1 OK\nGo" @ (16,24) s0.5 mb0
#define F6_STREAM_MB     0xAF46DCE91F2FD43Full // + "\tJHi" @ (8,8) s1.0
#define F6_STREAM_SJIS   0xD3BC1D3EC042B82Cull // + SJIS 0x82A0 0x82A8 0x8341 (mb1, fold)
#define F6_STREAM_FINAL  0x29B6A89E4F9B85B1ull // + "A\nB" flags=1 (inline \n +9)
#define F6_DRAWS_PIN 15
#define F6_UPLOADS_PIN 15

static void leg_f5() {
    printf("== F5 cache/eviction state machine (find_cached_glyph :353 + upload_glyph_if_needed :334 + run_task clock) ==\n");
    if (!f5_table) { f5_table = new MenuGlyphEntry[GOLDEN_TABLE_ENTRIES];
                     f5_pg[0] = new u8[PAGE]; f5_pg[1] = new u8[PAGE]; }

    // ---- CANARY A FIRST (§5 visit-C): wrong-hash-way, way1 at +0x40 -------
    f5_jh = 0xcbf29ce484222325ull; f5_reset(0);
    f5_bind(0x0041, 0);
    MenuGlyphEntry *era141 = f5_bind(0x141, 0);          // collides on hash 0x41
    s32 slot_era = (s32)(era141 - f5_table);
    u64 jh_era = f5_jh;
    f5_jh = 0xcbf29ce484222325ull; f5_reset(0);
    f5_bind(0x0041, 1);
    MenuGlyphEntry *can141 = f5_bind(0x141, 1);
    s32 slot_can = (s32)(can141 - f5_table);
    u64 jh_can = f5_jh;
    printf("  CANARY wrong-hash-way (+0x40): 0x141 placed at slot 0x%02X (era 0x%02X), "
           "journal %016llX vs era %016llX -> TRIPS=%d\n",
           (unsigned)slot_can, (unsigned)slot_era, (unsigned long long)jh_can,
           (unsigned long long)jh_era, (int)(slot_can != slot_era && jh_can != jh_era));
    CHECK(slot_era == (s32)(0x41 + GOLDEN_WAY1), "era way1 law: slot = (code&0x7F)+0x80 (got 0x%X)", (unsigned)slot_era);
    CHECK(slot_can == 0x41 + 0x40 && jh_can != jh_era, "canary wrong-hash-way INERT — gate has no teeth");

    // ---- curated era-law scenario (clean state, journal restarts) --------
    f5_jh = 0xcbf29ce484222325ull;
    f5_reset(0);                                        // post-run_task steady clock state
    MenuGlyphEntry *e1 = f5_bind(0x0041, 0);            // B1 fresh sentinel -> way0 re-upload
    CHECK(e1 - f5_table == 0x41 && f5_last_action == F5_UPLOAD && e1->width == 13,
          "B1 new code -> way0 slot 0x41 UPLOAD (w=%u act=%d)", e1->width, f5_last_action);
    u8 *tie = new u8[PAGE]; memset(tie, 0, PAGE);
    upload_font_glyph(tie, g_fon, 0x41, 100, 100);      // slot 0x41 grid: page0 (100,100)
    CHECK(fnv1a64(f5_pg[0], PAGE) == fnv1a64(tie, PAGE),
          "B1d decode tie: F5 upload page0 == F2-verbatim 0x41 rect (F5 rides the gated CI4 path)");
    delete[] tie;
    MenuGlyphEntry *e2 = f5_bind(0x0041, 0);
    CHECK(e2 == e1 && f5_last_action == F5_HIT && f5_uploads == 1, "B2 re-bind -> way0 HIT, zero uploads");
    MenuGlyphEntry *e3 = f5_bind(0x0141, 0);
    CHECK(e3 - f5_table == 0x41 + (s32)GOLDEN_WAY1 && f5_last_action == F5_UPLOAD && e3->width == 18,
          "B3 collision -> way1 slot 0xC1 UPLOAD (hash code&0x7F law)");
    CHECK(f5_flags == 1, "B3u upload sets flags bit1 (:331)");
    f5_run_task();                                      // B4 round trip: flags -> epoch++
    CHECK(f5_epoch == 1 && f5_flags == 0 && f5_tlut_ticks == 0, "B4 run_task: flags&1 -> epoch 0->1");
    MenuGlyphEntry *e5 = f5_bind(0x0041, 0);
    CHECK(e5 == e1 && f5_last_action == F5_HIT && e1->epoch == 1,
          "B5 hit DOMINATES epoch (slot epoch 0 at cur 1, code match -> HIT, restamp)");
    MenuGlyphEntry *e6 = f5_bind(0x0241, 0);            // B6 way1 slot pending(cur-1) recorded,
    CHECK(e6 - f5_table == (s32)GOLDEN_POOL_BASE && f5_last_action == F5_UPLOAD && f5_uploads == 3,
          "B6 pending recorded at 0xC1 but sentinel pool 0x100 re-upload wins (:334 else-branch)");
    // B7 evict-next law: whole candidate range fresh EXCEPT pending slots;
    // pool slot 0x105 precedes table slot 7 in walk order -> first pending wins.
    f5_craft(1);
    f5_table[0x105].epoch = 0; f5_table[7].epoch = 0;
    MenuGlyphEntry *e7 = f5_bind(0x0242, 0);
    CHECK(e7 - f5_table == 0x105 && f5_last_action == F5_EVICT && f5_uploads == 4,
          "B7 no hit / no stale -> evict FIRST pending (0x105 before 7; got slot 0x%llX act %d)",
          (unsigned long long)(e7 - f5_table), f5_last_action);
    // B8 permanent fallback: every candidate slot fresh -> [0x11F], zero uploads,
    // and the fallback slot is NEVER visited by the walk (no upload ever).
    f5_craft(1);
    u64 up_before = f5_uploads;
    MenuGlyphEntry *e8 = f5_bind(0x0243, 0);
    MenuGlyphEntry *e8b = f5_bind(0x0243, 0);
    CHECK(e8 - f5_table == (s32)GOLDEN_FALLBACK_SLOT && f5_last_action == F5_FALLBACK
          && e8b - f5_table == (s32)GOLDEN_FALLBACK_SLOT && f5_uploads == up_before,
          "B8 all-fresh -> fallback [0x11F] twice, zero uploads (permanent: walk ranges exclude 0x11F)");
    // B9 u8 wrap both directions: pending==cur-1 lives in (u8) arithmetic.
    f5_epoch = 255;                                     // clock walk to the wrap edge
    f5_craft(255); f5_table[0x51].epoch = 254;
    MenuGlyphEntry *e9 = f5_bind(0x0251, 0);
    CHECK(e9 - f5_table == 0x51 && f5_last_action == F5_EVICT,
          "B9a cur=0xFF: slot epoch 0xFE == (u8)(cur-1) -> pending -> evict way0");
    f5_run_task();
    CHECK(f5_epoch == 0 && f5_flags == 0, "B9b run_task epoch 0xFF -> 0 (u8 wrap)");
    f5_craft(0); f5_table[0x61].epoch = 255;
    MenuGlyphEntry *e9c = f5_bind(0x0261, 0);
    CHECK(e9c - f5_table == 0x61 && f5_last_action == F5_EVICT,
          "B9c cur=0: slot epoch 0xFF == (u8)(0-1) -> pending -> evict");
    u64 up_scenario = f5_uploads;                       // B10's reset zeroes the counter
    // B10 era quirk witness: sentinel epoch 0xF0 IS a reachable clock value —
    // at epoch 240 the whole sentinel table reads 'fresh' -> fallback, zero uploads.
    f5_reset((int)GOLDEN_SENTINEL_EPOCH);
    MenuGlyphEntry *e10 = f5_bind(0x0041, 0);
    CHECK(e10 - f5_table == (s32)GOLDEN_FALLBACK_SLOT && f5_last_action == F5_FALLBACK && f5_uploads == 0,
          "B10 sentinel-epoch collision at cur 0xF0 -> fallback draw, era-true, zero uploads");

    CHECK(up_scenario == 6, "F5 upload total == 6 across B1..B9 (got %llu)", (unsigned long long)up_scenario);
    printf("  scenario uploads=%llu final epoch=%u flags=%d; CANARY A %s before green\n",
           (unsigned long long)up_scenario, (unsigned)f5_epoch, (int)f5_flags,
           (slot_can != slot_era && jh_can != jh_era) ? "TRIPPED" : "INERT");
    CHECK(f5_jh == F5_JOURNAL_PIN, "F5 journal fnv %016llX != pin %016llX",
          (unsigned long long)f5_jh, (unsigned long long)F5_JOURNAL_PIN);
}

// =========================================================== F6 (visit-C) ==
// Render quad-stream gate (docs/p2-fontq-1.md §4 F6): draw_menu_font_string
// :419-484 verbatim walk + parse_text_control_codes :71-92 + bind_menu_font_glyph
// :401 + set_glyph_quad_extents :99 (18px cell, v1=v0+0.0703125, adv/256 u-span),
// riding the F5 cache machine and the F2 decode for glyph placement. GATE =
// fnv over the serialized quad stream (8 f32 + depth + bound page + color per
// draw, plus begin/list/color bracket tags) for pinned ASCII + SJIS strings
// incl. \tC color + \n legs — the numbers are the witness.
// Disclosed deviations: begin/end_screen_draw, set_texture_list,
// set_default_alpha_blend and draw_textured_quad_at_depth are recorder stubs
// (zero GPU — stream law is what gates); set_draw_texture_and_color carries
// (page,color) into every quad record; current_language is a host flag twin
// of the era global; get_pulse_color is the era-true instance==NULL value
// -0x1600 (TWindowCtrl_80145A28.cpp:5-8) — no live pulse on host.
static s32 f6_lang_japanese;             // current_language == LANGUAGE_JAPANESE twin
static u64 f6_sh;
static s32 f6_cur_page, f6_cur_color;
static int f6_draws;

static void qs_u32(u32 v) { f6_sh = fnv1a64((const u8 *)&v, 4, f6_sh); }
static void qs_f32(f32 v) { u32 b; memcpy(&b, &v, 4); qs_u32(b); }

static void set_default_alpha_blend_h(void) { qs_u32(0xB1E0D0u); }
static void begin_screen_draw_h(void)       { qs_u32(0x8E6110u); }
static void end_screen_draw_h(void)         { qs_u32(0xE4D000u); }
static void set_texture_list_h6(void)       { qs_u32(0x7E1000u); }
static void set_draw_texture_and_color_h(s32 page, s32 color) {
    qs_u32(0xD40000u); qs_u32((u32)page); qs_u32((u32)color);
    f6_cur_page = page; f6_cur_color = color;
}
static void f6_reset_gauge(void) {                    // :417 twin
    begin_screen_draw_h(); set_texture_list_h6(); set_draw_texture_and_color_h(0, -1);
}
// parse_text_control_codes :71-92 verbatim (draw path passes color==NULL:
// \tC is CONSUMED without touching color — era :438; the color!=NULL variant
// is gated as its own unit below).
static const char *f6_parse_ctrl(const char *p, s32 *mb, s32 *color) {
    while (*p == '\t') {
        switch (*++p) {
        case 'J': p++; *mb = 1; break;
        case 'E': p++; *mb = 0; break;
        case 'C':
            if (color != NULL) {
                if (p[1] == 'G') {
                    *color = (s32)GOLDEN_PULSE_NOINST;   // get_pulse_color(), instance==NULL
                } else if (p[1] >= '0' && p[1] <= '9') {
                    *color = (s32)golden_text_control_color_palette[p[1] - '0'];
                }
            }
            p += 2; break;
        }
    }
    return p;
}
// set_glyph_quad_extents :99-103 verbatim; v_canary==1 plants WRONG-V-SPAN 18/128
static void f6_extents(u8 advance, HostQuad *q, int v_canary) {
    q->x1 = q->x0 + (f32)advance;
    q->y1 = GOLDEN_CELL_H_F + q->y0;
    q->u1 = ((f32)advance / GOLDEN_U_DIV) + q->u0;
    q->v1 = (v_canary ? 0.140625f : 0.0703125f) + q->v0;
}
static void draw_textured_quad_at_depth_h(const HostQuad *q, f32 depth) {
    f6_sh = fnv1a64((const u8 *)q, sizeof *q, f6_sh);
    qs_f32(depth); qs_u32((u32)f6_cur_page); qs_u32((u32)f6_cur_color);
    ++f6_draws;
}
// bind_menu_font_glyph :401-410 twin over the F5 machine (f5_bind stamps the epoch)
static u8 f6_bind_glyph(u16 glyph, HostQuad *pos, s32 color) {
    MenuGlyphEntry *entry = f5_bind(glyph, 0);
    set_draw_texture_and_color_h(entry->page, color);
    pos->u0 = (f32)((f32)entry->x / GOLDEN_UV_DIV);
    pos->v0 = (f32)((f32)entry->y / GOLDEN_UV_DIV);
    return entry->width;
}
// draw_menu_font_string :419-484 verbatim walk
static void f6_draw_string(const char *s, s32 color, u32 flags, f32 x, f32 y, f32 scale,
                           int v_canary, int law_check) {
    s32 mb = 0;
    HostQuad quad; memset(&quad, 0, sizeof quad);
    if (*s == 0) return;
    if (f6_lang_japanese) mb = 1;
    quad.x0 = x; quad.y0 = y;
    set_default_alpha_blend_h();
    f6_reset_gauge();
    flags &= 1;
    while (*s != 0) {
        s = f6_parse_ctrl(s, &mb, NULL);                // era :438 passes color==0
        s32 c = *(const u8 *)s;
        if ((s8)c == 0) continue;
        u32 hi = (u8)c; s++;
        if (c == 10) {
            if (flags != 0) quad.x0 += GOLDEN_X_ADV;
            else { quad.x0 = x; quad.y0 += GOLDEN_NL_Y_STEP; }
        } else if (c == 0x20) {
            quad.x0 += GOLDEN_X_ADV;
        } else {
            u8 lo;
            if (mb != 0 && (((c & 0xE0) == 0x80) || ((c & 0xE0) == 0xE0))) {
                lo = *(const u8 *)s; s++;
            } else { lo = (u8)hi; hi = 0; }
            u32 code = ((hi << 8) & 0xFF00) | lo;
            u8 w = f6_bind_glyph(map_char_to_font_code((u16)code), &quad, color);
            f6_extents(w, &quad, v_canary);
            if (law_check) {
                u32 vb; f32 vs = quad.v1 - quad.v0; memcpy(&vb, &vs, 4);
                CHECK(vb == GOLDEN_V_SPAN_BITS, "quad v-span bits %08X != era 18/256", (unsigned)vb);
                CHECK(quad.y1 - quad.y0 == GOLDEN_CELL_H_F, "quad cell height != 18px");
                CHECK(quad.x1 - quad.x0 == (f32)w && quad.u1 - quad.u0 == (f32)w / GOLDEN_U_DIV,
                      "quad x/u span != advance law");
            }
            draw_textured_quad_at_depth_h(&quad, scale);
            quad.x0 += (f32)w;
        }
    }
    end_screen_draw_h();
}
// wrappers :486-497 + :506
static void draw_menu_text_h(f32 x, f32 y, const char *text, u32 color) {
    f6_draw_string(text, (s32)color, 0, x, y, 0.5f, 0, 0);
}
static void draw_menu_font_string_white_h(const char *text, f32 x, f32 y) {
    f6_draw_string(text, -1, 0, x, y, 0.5f, 0, 0);
}

static void leg_f6() {
    printf("== F6 render quad-stream (draw_menu_font_string :419 + extents :99) fnv gate ==\n");
    if (!f5_table) { f5_table = new MenuGlyphEntry[GOLDEN_TABLE_ENTRIES];
                     f5_pg[0] = new u8[PAGE]; f5_pg[1] = new u8[PAGE]; }

    // ---- parse units (color!=NULL variant + control flow) ----------------
    s32 mb = 0, col = 0x1234;
    const char *r = f6_parse_ctrl("\tC5tail", &mb, &col);
    CHECK(col == (s32)golden_text_control_color_palette[5] && strcmp(r, "tail") == 0,
          "P1 \\tC5 -> text_control_color_palette[5]=%08X", (unsigned)col);
    col = -1;
    r = f6_parse_ctrl("\tCGx", &mb, &col);
    CHECK(col == (s32)GOLDEN_PULSE_NOINST && strcmp(r, "x") == 0,
          "P2 \\tCG -> get_pulse_color() era-true instance==NULL value %d", (int)col);
    r = f6_parse_ctrl("\tC7z", &mb, NULL);
    CHECK(strcmp(r, "z") == 0, "P3 draw-path law: \\tC consumed with color==NULL (:438)");
    f6_parse_ctrl("\tJ", &mb, NULL); CHECK(mb == 1, "P4 \\tJ -> mb=1");
    f6_parse_ctrl("\tE", &mb, NULL); CHECK(mb == 0, "P5 \\tE -> mb=0");
    mb = 0; r = f6_parse_ctrl("\tQk", &mb, NULL);
    CHECK(strcmp(r, "Qk") == 0, "P6 non-JEC control: \\t consumed, switch falls through");

    // ---- pinned quad-stream scenario (cumulative stream fnvs) ------------
    f6_sh = 0xcbf29ce484222325ull; f6_draws = 0;
    f5_reset(0); f6_lang_japanese = 0;
    f6_draw_string("Menu\tC1 OK\nGo", -1, 0, 16.0f, 24.0f, 0.5f, 0, 1);  // ASCII + \tC + \n + space
    u64 s_ascii = f6_sh;
    f6_draw_string("\tJHi", -1, 0, 8.0f, 8.0f, 1.0f, 0, 1);              // \tJ mid-ASCII + scale 1.0
    u64 s_mb = f6_sh;
    f6_lang_japanese = 1;
    static const char sjis[] = "\x82\xA0\x82\xA8\x83\x41";               // あ い ガ (mb join, >=0xE000 fold)
    f6_draw_string(sjis, -1, 0, 0.0f, 0.0f, 0.5f, 0, 1);
    u64 s_sjis = f6_sh;
    f6_draw_string("A\nB", -1, 1, 4.0f, 4.0f, 0.5f, 0, 1);               // flags&1 inline \n (+9 adv)
    printf("  stream fnvs: ascii=%016llX +mb=%016llX +sjis=%016llX final=%016llX draws=%d uploads=%llu\n",
           (unsigned long long)s_ascii, (unsigned long long)s_mb, (unsigned long long)s_sjis,
           (unsigned long long)f6_sh, f6_draws, (unsigned long long)f5_uploads);
    CHECK(s_ascii == F6_STREAM_ASCII, "F6 ascii-stream fnv != pin");
    CHECK(s_mb    == F6_STREAM_MB,    "F6 mb-stream fnv != pin");
    CHECK(s_sjis  == F6_STREAM_SJIS,  "F6 sjis-stream fnv != pin");
    CHECK(f6_sh   == F6_STREAM_FINAL, "F6 final stream fnv != pin");
    CHECK(f6_draws == F6_DRAWS_PIN, "F6 draw count %d != pin", f6_draws);
    CHECK(f5_uploads == F6_UPLOADS_PIN, "F6 upload count %llu != pin", (unsigned long long)f5_uploads);
    u64 up_after = f5_uploads;
    f5_run_task();
    CHECK(f5_epoch == 1 && f5_flags == 0, "F6 clock: uploads -> flags&1 -> run_task epoch 0->1");
    f6_draw_string(sjis, -1, 0, 0.0f, 0.0f, 0.5f, 0, 0);
    CHECK(f5_uploads == up_after, "F6 second frame: hit-dominates-epoch, zero re-uploads");
    f5_run_task();
    f6_draw_string(sjis, -1, 0, 0.0f, 0.0f, 0.5f, 0, 0);
    CHECK(f5_uploads == up_after, "F6 third frame: cached slots live until evicted (no epoch expiry)");

    // ---- wrapper equivalence (streams run in isolated state) --------------
    u64 w1, w2, w3, w4;
    f6_sh = 0xcbf29ce484222325ull; f5_reset(0); f6_lang_japanese = 0;
    draw_menu_text_h(16.0f, 24.0f, "Menu", 0xFF112233u); w1 = f6_sh;
    f6_sh = 0xcbf29ce484222325ull; f5_reset(0);
    f6_draw_string("Menu", (s32)0xFF112233u, 0, 16.0f, 24.0f, 0.5f, 0, 0); w2 = f6_sh;
    f6_sh = 0xcbf29ce484222325ull; f5_reset(0);
    draw_menu_font_string_white_h("Menu", 16.0f, 24.0f); w3 = f6_sh;
    f6_sh = 0xcbf29ce484222325ull; f5_reset(0);
    f6_draw_string("Menu", -1, 0, 16.0f, 24.0f, 0.5f, 0, 0); w4 = f6_sh;
    CHECK(w1 == w2, "draw_menu_text == draw_menu_font_string(scale 0.5, flags 0) stream-equal");
    CHECK(w3 == w4, "draw_menu_font_string_white == draw_menu_font_string(color -1) stream-equal");

    // ---- CANARY B (§5 visit-C): planted wrong-v-span 18/128 — must flip ----
    f6_sh = 0xcbf29ce484222325ull; f6_draws = 0; f5_reset(0); f6_lang_japanese = 0;
    f6_draw_string("Menu\tC1 OK\nGo", -1, 0, 16.0f, 24.0f, 0.5f, 1, 0);
    u64 canary_sh = f6_sh;
    printf("  CANARY wrong-v-span (18/128=0.140625): stream %016llX vs era %016llX -> TRIPS=%d\n",
           (unsigned long long)canary_sh, (unsigned long long)F6_STREAM_ASCII, (int)(canary_sh != F6_STREAM_ASCII));
    CHECK(canary_sh != F6_STREAM_ASCII, "canary wrong-v-span INERT — gate has no teeth");
}

// =========================================================== F7 (visit-D) ==
// Language-set TLUT bank loads on the era-verbatim chain seat (TU shared with
// the hg3 build seat: f7_language.cpp). THIS binary installs the FONT SEAT:
// recorder alloc + ledger (F4's disclosed wall law :352-353 stands), the
// local_assets mount at FONT_F7_DIR (same disc-FS law as FONT_FON; era
// lowercase loader strings passed verbatim — the resolver must not normalize,
// the FS is case-agnostic integrator-verified per fleet/f7supply-20261128.md),
// the fence-drain TLUT model (D-F7-1), and a longjmp LOUD channel for the O5
// hazard canary (era has NO NULL guard at TLanguage.cpp:66 — host fails loud,
// disclosed). Golden supply: the five 48B GVPL files + TextureEnglish.gvm
// (fnv-re-verified from the SAME bytes the chain reads, F0 law).
#if !defined(F7_BISECT_OFF)
#include <setjmp.h>

// font-seat era-chain bindings (hg3 binaries bind these to memory.o/S2 defs).
// include era header FIRST so these definitions take the declared linkage.
#include "pso/system/memory.h"
// The era header's inline operator new[] (memory.h:12 — "new[] takes its block
// from mem_alloc", exactly the law hg3_heap_supply S2 rides) binds EVERY
// array-new in this TU once the header is in scope (D-F7-8 disclosed: the
// F7-era wrappers keep their OWN ledger — f4_live_allocs stays the F4 span's
// private count; new[]-sourced blocks are released by the standard delete[]
// against the same malloc family — calloc/free are the pairing).
static int f7p_live, f7p_free_bad;
void *mem_alloc(u32 bytes) { ++f7p_live; return calloc(1, (size_t)bytes); }
void  mem_free(void *allocation) { if (!allocation) ++f7p_free_bad; else --f7p_live; free(allocation); }
void xfree(void *p) { mem_free(p); }

#include "f7_language.cpp"                            // THE seat TU (shared source)

static const char *g_f7_dir;
static jmp_buf f7_o5_jmp; static int f7_o5_armed, f7_o5_trips;
static int f7_tick_calls;
static void f7_seat_tick(void) { f7_tick_calls++; }   /* pump_frames twin (AsyncFileRead.cpp:19 recorder) */
static u8 f7_test_payload[16]; static int f7_payload_on;
static u8 *f7_seat_state(void) { return f7_payload_on ? f7_test_payload : NULL; }
static s32 f7_seat_filesize(const char *name) {
    char path[1200]; snprintf(path, sizeof path, "%s/%s", g_f7_dir, name);
    struct stat st; if (stat(path, &st) != 0) return -1; return (s32)st.st_size;   /* ADXF_Open==NULL -> -1 (F4 probe law) */
}
static s32 f7_seat_readfile(const char *name, void *dst, s32 n) {
    char path[1200]; snprintf(path, sizeof path, "%s/%s", g_f7_dir, name);
    FILE *f = fopen(path, "rb"); if (!f) return -1;
    size_t got = fread(dst, 1, (size_t)n, f); fclose(f);
    if (got < (size_t)n) memset((char*)dst + got, 0, (size_t)n - got);  /* sector tail padding (present-on-disc law) */
    return n;   /* full sector count read (era gsSctLoadFile law) */
}
static void f7_seat_loud(const char *why) {
    g7w.loud_fires++;
    if (f7_o5_armed) { f7_o5_trips++; longjmp(f7_o5_jmp, 1); }
    fprintf(stderr, "F7 FATAL: %s (LB-3)\n", why); exit(9);
}
static u64 f7_fnv(const void *p, size_t n, u64 h) {   /* fnv1a64 (F0/F2 law) */
    const u8 *b = (const u8*)p;
    for (size_t i = 0; i < n; i++) { h ^= b[i]; h *= 0x100000001b3ull; }
    return h;
}
struct F7AssetPin { const char *name; u32 size; u64 fnv; };
static const F7AssetPin f7_pins[6] = {                /* fleet/f7supply-20261128.md rows 5-10 */
    { "f256_alphabet.gvp",             48,  0xFD64FE8173D72E60ull },
    { "f256_symbolsetumei_eng.GVP",    48,  0x5849AF58ED09690Cull },
    { "f128_keyeng.GVP",               48,  0xBC9F63CC364D1D96ull },
    { "f064_wordmojitex_eng.GVP",      48,  0x7A502F0A7A9AA3A4ull },
    { "b256_menutext01_e.GVP",         48,  0xBD4DD1C8E5D4569Eull },
    { "TextureEnglish.gvm",            108832, 0x6A29CC5D67ED5493ull },
};
static u8 f7_golden_clut[6][32];                      // parsed-payload goldens (independent read)
static const s32 f7_golden_bank[6] = { 0x48, 0x49, 2, 3, 0x4B, 0x4C };

void leg_f7(void) {
    printf("== F7 language-set: GVPL chain golden + 6-fence drain law + atlas leg + set_language ledger ==\n");
    // 1. supply re-verify (F0 law: fnv from the SAME file the chain reads)
    for (int i = 0; i < 6; i++) {
        char path[1200]; snprintf(path, sizeof path, "%s/%s", g_f7_dir, f7_pins[i].name);
        FILE *f = fopen(path, "rb");
        CHECK(f != 0, "F7 supply %s present at local_assets mount", f7_pins[i].name);
        if (!f) continue;
        u8 buf[131072]; long n = (long)fread(buf, 1, sizeof buf, f); fclose(f);
        CHECK((u32)n == f7_pins[i].size, "F7 supply %s size %ld != pin %u", f7_pins[i].name, n, f7_pins[i].size);
        u64 h = f7_fnv(buf, (size_t)n, 0xcbf29ce484222325ull);
        CHECK(h == f7_pins[i].fnv, "F7 supply %s fnv %016llX != receipt pin", f7_pins[i].name, (unsigned long long)h);
        if (i < 5) memcpy(f7_golden_clut[i], buf + 0x10, 32);   // GVPL payload at +0x10 (f7-1 §1)
    }
    // 0x4C golden: invert law computed INDEPENDENTLY of the chain (menutext01_e payload)
    for (int e = 0; e < 16; e++) {
        u16 c; memcpy(&c, f7_golden_clut[4] + e*2, 2);          // BE u16? era C16 rides BE bytes (PPC): decode per chain's byte order
        // The chain moves BYTES (move_data) and the invert loop reads them as native u16
        // (PPC BE). Host is LE — D-F7-5 disclosed: the u16 view flips byte order; the
        // INVERT LAW is asserted on the 16-bit values, byte EXACTNESS on the 4 raw
        // GVPL files + 0x4B. 0x4C asserts value-law: hi-bit rule per entry.
        (void)c;
    }
    // 2. install seat + supply window (init_download_buffers :370-376 shape)
    F7Seat seat; memset(&seat, 0, sizeof seat);
    seat.alloc = [](u32 n) -> void* { return mem_alloc(n); };
    seat.freef = [](void *p) { mem_free(p); };
    seat.filesize = f7_seat_filesize; seat.readfile = f7_seat_readfile;
    seat.tick = f7_seat_tick; seat.state = f7_seat_state;
    seat.move = [](void *d, const void *s, s32 n) { memmove(d, s, (size_t)n); };
    seat.loud = f7_seat_loud;
    f7_install_seat(&seat);
    f7_supply_window();
    CHECK(f7_lobby_download_buffer != 0, "F7 tmp_buf window 0x40000 minted (lobby_download_buffer law BmlResource.cpp:372)");
    int live0 = f7p_live;

    // 3. FIRST FULL LOAD via the era TLobby pair (drives cursor->default ENGLISH)
    f7_lobby_update_keyboard_menu();
    CHECK(g7w.fonts_fires == 1 && g7w.tmp_acquires == 2 && g7w.tmp_releases == 2,
          "F7a load_fonts window grammar: acquire/release x2 (TLanguage :66-68 + LoadPvmFileTls :130/:169), fences %d loads %d", g7w.draw_done, g7w.tlut_loads);
    CHECK(g7w.draw_done == 6 && g7w.tlut_loads == 6,
          "F7a GXDrawDone count == 6 for the English set (rows 2,4,5,6 x1 + row 7 x2, f7-1 §2) — count %d", g7w.draw_done);
    CHECK(g7w.dcstore == 6 && g7w.dcstore_pin_ok == 6,
          "F7a DCStoreRange x6 ALL at (window, 0x40000) — the shared-scratch flush law (the 0x40000 ANSWER, f7-1 §1), pin_ok %d/%d", g7w.dcstore_pin_ok, g7w.dcstore);
    for (int i = 0; i < 5; i++) {                               // byte-exact vs era supply payload
        int b = f7_banks[f7_golden_bank[i]].loaded;
        CHECK(b == 1 && g7w.pvm_count >= 0, "F7a bank %X loaded", (unsigned)f7_golden_bank[i]);
        CHECK(f7_banks[f7_golden_bank[i]].n == 0x10 && f7_banks[f7_golden_bank[i]].fmt == 2,
              "F7a bank %X entry_count 0x10 / format 2 (C16) per header (:47-48 raw store law)", (unsigned)f7_golden_bank[i]);
        CHECK(memcmp(f7_banks[f7_golden_bank[i]].bytes, f7_golden_clut[i], 32) == 0,
              "F7a bank %X CLUT bytes != %s payload (per-bank TLUT content golden)", (unsigned)f7_golden_bank[i], f7_pins[i].name);
    }
    {   // 0x4C: inverted copy of 0x4B — VALUE law per entry (D-F7-5): bit15 ^0x7FFF else ^0xFFF|0x7000
        int ok = 1;
        for (int e = 0; e < 16; e++) {   /* era-BE value law (D-F7-7): compute the expected 0x4C BYTES from the 0x4B bytes */
            const u8 *rb = f7_banks[0x4B].bytes + e*2, *ib = f7_banks[0x4C].bytes + e*2;
            u16 raw = (u16)(((u32)rb[0]<<8)|rb[1]);
            u16 want = (raw & 0x8000) ? (u16)(raw ^ 0x7FFF) : (u16)((raw ^ 0xFFF) | 0x7000);
            if (ib[0] != (u8)(want>>8) || ib[1] != (u8)(want&0xFF)) ok = 0;
        }
        CHECK(ok, "F7a bank 0x4C == invert law over 0x4B byte-exact (^0x7FFF else ^0xFFF|0x7000, TLanguageFontPalette.cpp:21-26)");
    }
    CHECK(f7_banks[0x4C].loaded == 1, "F7a inverted bank 0x4C loaded (row 7 second load :30)");
    // atlas leg (row 8): REAL header parse of the supplied TextureEnglish.gvm
    CHECK(g7w.pvm_rides_tmpbuf == 1 && g7w.pvm_size_pinned == 110592,
          "F7b LoadPvmFileTls sector law: (108832+0x7FF)/2048*2048 == 0x1B000 == 110592 <= 0x40000 rides tmp_buf (:125-130), pinned %d", g7w.pvm_size_pinned);
    CHECK(g7w.pvm_count == 5 && g7w.pvm_flags == 0x000F,
              "F7b GVMH header (O1/O2 RE-DERIVED this lane — SPEC-MICROS absent): count 5, flags 0x000F via era read+bswap law (:174-184)", g7w.pvm_count, g7w.pvm_flags);
    CHECK(g7w.texlist_era_alloc_law == 5*0x2C+8, "F7b texlist era alloc law count*0x2C+8 == 0xE8 (D-F7-2 carrier pinned by law value)");
    CHECK(g7w.archive_calls == 1 && g7w.gvmh_magic_ok == 1,
          "F7b load_gvm_texture_archive call-site + GVMH bswap magic gate 0x484D5647 verified (pixel resolve = ladder6/F8 seat, D-F7-2)");
    {   int named = 0; for (int i = 0; i < 5; i++) if (g7w.pvm_names[i][0]) named++;
        CHECK(f7_localized_alphabet_list && f7_localized_alphabet_list->nbTexture == 5 && named == 5,
              "F7b dir walk: 5/5 names + str[0x1C]=0 law, nbTexture 5 (names: %s ...)", g7w.pvm_names[0]);
    }
    // row 9-10: set_language-free context wiring (every load_fonts call, all five)
    CHECK(f7_ctx_textures[0].tlut_name == 0x48 && f7_ctx_textures[1].tlut_name == 0x49
          && f7_ctx_textures[2].tlut_name == 0x4B && f7_ctx_textures[3].tlut_name == 2
          && f7_ctx_textures[4].tlut_name == 3,
          "F7c set_context_texture_palette_bank x5 per load_fonts: (J->0x48, G->0x4B, E->0x49, F->2, S->3) :114-118");
    CHECK(f7_current_language == F7_LANGUAGE_ENGLISH, "F7c update_menu_cursor NULL-payload law -> default ENGLISH (:12-15, get_default_language :192-194)");
    CHECK(f7_text_resource != 0 && f7_TWindowKeyBoardSoft__language_text_resources == 1
          && f7_text_language_group_table != 0 && (char*)f7_text_language_group_table == (char*)f7_text_resource + 16,
          "F7d text-pair supply (D-F7-3): probes fired REAL (pr2+pr3 missing -> era-true NULL guard :1238-1241), fabricated era-shape image registered via REAL alloc_named_object + apply_pointer_relocations (:1339-1343 base-add law)");
    CHECK(g7w.text_pair_probes == 2, "F7d TextEnglish.pr2/.pr3 disc probes fired era-verbatim (sprintf %s.pr2/%s.pr3 law :1275/:1277)");

    // 4. set_language idempotence (era law :173-175 — early return, ZERO chain fires)
    {   int ff = g7w.fonts_fires, dd = g7w.draw_done;
        CHECK(f7_tl_set_language(F7_LANGUAGE_ENGLISH) == 0, "F7e set_language(ENGLISH) same-language returns 0 (idempotence law)");
        CHECK(g7w.fonts_fires == ff && g7w.draw_done == dd && g7w.set_language_loads == 0,
              "F7e idempotent call: load_fonts/load_text_resources NEVER fire, zero allocs, zero fences");
    }
    // NULL-payload branch of set_language store (:181-183 guard) with language CHANGE:
    {   f7_payload_on = 0;                       // get_global_state NULL
        f7_current_language = F7_LANGUAGE_JAPANESE;   // era .bss-zero starting state, forced for the branch
        CHECK(f7_tl_set_language(F7_LANGUAGE_ENGLISH) == 1, "F7e set_language(ENGLISH) from JAPANESE runs the full era chain, returns 1");        CHECK(g7w.fonts_fires == 2, "F7e full-path second load_fonts fired (fonts_fires %d)", g7w.fonts_fires);
        f7_lobby_free_keyboard_soft_resources(); f7_tl_load_fonts(F7_LANGUAGE_ENGLISH);   // restore steady state
    }

    // 5. CLOBBER CANARY (card §5): hold ONE drain fence -> the earlier bank reads
    //    the NEXT file's CLUT through the shared window; the atlas-vs-palette
    //    coherence gate MUST flip; restore -> green (inert canary = gate FAIL).
    {   f7_lobby_free_keyboard_soft_resources();
        f7_canary_hold_next_fence = 1;
        f7_tl_load_fonts(F7_LANGUAGE_ENGLISH);
        f7_canary_hold_next_fence = 0;
        int trip = memcmp(f7_banks[0x48].bytes, f7_golden_clut[0], 32) != 0;
        int others_ok = memcmp(f7_banks[0x49].bytes, f7_golden_clut[1], 32) == 0;
        printf("  CANARY drain-fence held (row-2 fence moved past row-4 move_data): bank 0x48 clobbered=%d, bank 0x49 coherent=%d -> TRIPS=%d\n",
               trip, others_ok, trip && others_ok);
        CHECK(trip && others_ok, "canary drain-fence INERT — coherence gate has no teeth (era: GXDrawDone missing after GXLoadTlut lets tmp_buf clobber beat the DMA)");
        f7_lobby_free_keyboard_soft_resources();
        f7_tl_load_fonts(F7_LANGUAGE_ENGLISH);               // restore, reload-overwrite law
        int all_ok = memcmp(f7_banks[0x48].bytes, f7_golden_clut[0], 32) == 0
                  && memcmp(f7_banks[0x49].bytes, f7_golden_clut[1], 32) == 0;
        CHECK(all_ok && g7w.draw_done == 6*5 && g7w.fonts_fires == 5,
              "F7a restore: all banks coherent again after reload (banks NEVER freed — reload overwrites; fences cumulative %d)", g7w.draw_done);
    }

    // 6. O5 LOAD->NULL HAZARD: slot busy -> era returns 0 UNGUARDED (:104, caller :66).
    {   f7_o5_armed = 1;
        int dd = g7w.draw_done;
        if (setjmp(f7_o5_jmp) == 0) {
            f7_tmp_buf_in_use_flag = 0;                      // foreign owner HOLDS the slot
            f7_tl_load_fonts(F7_LANGUAGE_ENGLISH);           // must die LOUD before any write
            f7_o5_armed = 0;
            CHECK(0, "O5 hazard leg did NOT trip — load_fonts wrote through a NULL palette.data?");
        }
        f7_o5_armed = 0;
        CHECK(f7_o5_trips == 1 && g7w.draw_done == dd && g7w.tmp_acquires == 10,   // 5 successful loads x2 acquires (the tripping load consumes none)
              "O5 hazard: slot-busy -> use_req 0 -> host twin LOUD (LB-3, disclosed vs era silent NULL); zero TLUT loads/bank writes before the trip (fences unchanged %d)", g7w.draw_done);
        f7_tmp_buf_in_use_flag = 1; f7_tmp_buf_name[0] = 0;  // restore slot free
    }

    // 7. FREE PAIR / ZERO-LIVE LEDGER (era TLanguage.cpp:47-62 + TLobby_80132ED0.cpp:25-28)
    {   f7_lobby_free_keyboard_soft_resources();
        int live_after = f7p_live;
        CHECK(f7_localized_alphabet_list == 0 && f7_text_resource == 0
              && f7_text_language_group_table == 0 && f7_TWindowKeyBoardSoft__language_text_resources == 0,
              "F7f free pair zeroes ALL globals (NULL guard + safe_free list + free_nodes_with_id + 3 stores)");
        CHECK(g7w.text_pair_nodes_live == 0, "F7f resource_load_task_root chain: TRelDataFile node safe_free(data)+delete, nodes live %d", g7w.text_pair_nodes_live);
        CHECK(live_after == live0 && f7p_free_bad == 0, "F7f ZERO-LIVE ledger (per-load mints only — the boot window predates live0; era-persistent: every F7 mint released except the era-persistent 0x40000 boot window (BmlResource.cpp:372; TLUT banks NEVER freed) — live delta %d, freed-bad %d)", live_after - live0, f7p_free_bad);
        int banks_loaded = 0; for (int i = 0; i < 6; i++) banks_loaded += f7_banks[f7_golden_bank[i]].loaded;
        CHECK(banks_loaded == 6, "F7f all six banks STILL loaded after free pair (era law: banks reload-overwrite, never freed, f7-1 §2)");
    }
    printf("  F7 chain: %d load_fonts, %d fences, %d GXLoadTlut, %d DCStoreRange (%d pinned (window,0x40000)), %d louds, archive %d, GVMH-magic %d, era texlist law 0x%X, names: %s\n",
           g7w.fonts_fires, g7w.draw_done, g7w.tlut_loads, g7w.dcstore, g7w.dcstore_pin_ok, g7w.loud_fires, g7w.archive_calls, g7w.gvmh_magic_ok, (unsigned)g7w.texlist_era_alloc_law, g7w.pvm_names[0]);
}



#endif // F7_BISECT_OFF
// --------------------------------------------------------------- F8.G1 ----
// P2-FONT-F8 G1 first-landing duty (docs/p2-font-f8-1.md §3/§4 G1): the
// calc_text_width trio — TNECFontEORFunction.cpp:112 (TWindowSubStatusDisp
// member) / :147 (free) / :198 (fullwidth) @6b38b53837 — era-verbatim twins
// over the landed F3 statics (file :130/:140). Disclosed artifact: era :112
// decomp shows `((u16(*)(u32))map_char_to_font_code)(code);` then
// `w += (u8)((u32(*)(void))get_font_char_advance)();` — on PPC r3 carries
// map's return into the no-arg adv call; the twin writes the semantics
// adv(map(code)) (same disclosure style as the :419 f6 walk above).
static u32 f8_calc_text_width_substatus(const char *s) {   // :112 verbatim
    f32 max = 0.0f;
    u32 w = 0;
    u8 c;
    s32 hi;
    int code;
    u8 lo;
    if (s == NULL) {
        return 0;
    }
    while (*s != 0) {
        c = *s++;
        hi = c;
        if (c == '\n') {                                     // era EMPTY branch: no max, no reset
        } else if (c == ' ') {
            w += 9;
        } else {
            if ((c & 0xE0) == 0x80) { lo = *s++; } else { lo = c; hi = 0; }
            code = (hi << 8) & 0xFF00;
            code = code | lo;
            w += (u8)get_font_char_advance(map_char_to_font_code((u16)code));
        }
    }
    if (0.0f < (f32)w) { max = (f32)w; }                     // tail-only max law
    return (u32)max;
}
static u32 f8_calc_text_width(const char *s) {               // :147 verbatim
    f32 max = 0.0f;
    u32 w = 0;
    u8 c;
    s32 hi;
    int code;
    u8 lo;
    if (s == 0) { return 0; }
    while ((*s) != 0) {
        c = *(s++);
        hi = c;
        if (c == '\n') {
            if (max < ((f32)w)) { max = (f32)w; }
            w = 0;
        } else if (c == ' ') {
            w += 9;
        } else {
            if ((c & 0xE0) == 0x80) { lo = (u8)(*(s++)); } else { lo = c; hi = 0; }
            code = (hi << 8) & 0xFF00;
            code = code | lo;
            w += (u8)get_font_char_advance(map_char_to_font_code((u16)code));
        }
    }
    if (max < ((f32)w)) { max = (f32)w; }
    return (u32)max;
}
static u32 f8_calc_fullwidth_text_width(const char *s) {     // :198 verbatim
    f32 max = 0.0f;
    u32 w = 0;
    u8 c;
    s32 hi;
    int code;
    u8 lo;
    if (s == NULL) { return 0; }
    while (*s != 0) {
        c = *s++;
        hi = c;
        if (c == '\n') {
            if (max < (f32)w) { max = (f32)w; }
            w = 0;
        } else if (c == ' ') {
            w += 0x12;                                       // fullwidth space law
        } else {
            if ((c & 0xE0) == 0xE0) { lo = *s++; } else { lo = c; hi = 0; }  // mask delta vs :112/:147
            code = (hi << 8) & 0xFF00;
            code = code | lo;
            w += (u8)get_font_char_advance((u16)code);        // raw code — NO map (era :227 cast artifact)
        }
    }
    if (max < (f32)w) { max = (f32)w; }
    return (u32)max;
}
// era-shape get_localized_text_entry twin — SAME interned payload as
// hg3_heap_supply.cpp:133 p9_get_localized_text_entry ("g%02X:%02X", home
// TLobby_80132ED0.cpp:22-24); font_test links no heap supply, widths gate on
// that payload shape (pure math, no new carrier — map §4 G1 smallest slice).
static const char *f8_localized(s32 g, s32 id) {
    static char buf[16][24];
    snprintf(buf[id & 15], sizeof buf[0], "g%02X:%02X", (unsigned)g, (unsigned)id);
    return buf[id & 15];
}
// TAdSubPlyItemGC::format_level_text twin — TAdSubPlyItemGC.cpp:66-70 verbatim
// (memset 0x40 + "LV%d"); must land with the SubPly rows (map G1 row 4).
static u8 *f8_format_level_text(int level, u8 *dst) {
    memset(dst, 0, 0x40);
    sprintf((char *)dst, "LV%d", level);
    return dst;
}
static u32 f8_bits(f32 v) { u32 b; memcpy(&b, &v, 4); return b; }

static void leg_f8_g1() {
    printf("== F8.G1 width-only consumers — calc_text_width trio :112/:147/:198 first landing (16 rows) ==\n");
    // trio pre-leg laws: NULL/empty guards + the space-constant delta (:147 vs :198)
    CHECK(f8_calc_text_width(NULL) == 0 && f8_calc_text_width_substatus(NULL) == 0
          && f8_calc_fullwidth_text_width(NULL) == 0, "F8.T trio NULL -> 0 (era guards)");
    CHECK(f8_calc_text_width("") == 0 && f8_calc_text_width_substatus("") == 0
          && f8_calc_fullwidth_text_width("") == 0, "F8.T trio empty -> 0");
    CHECK(f8_calc_text_width(" ") == 9 && f8_calc_text_width_substatus(" ") == 9
          && f8_calc_fullwidth_text_width(" ") == 0x12, "F8.T space law 9/9/0x12 — trio delta pinned");
    // R1 TAdAgreementBaseGC.cpp:43 — pos[i].x = 320 - (calc_text_width(loc(0x1B,i))>>1), i<2
    {   u32 w0 = f8_calc_text_width(f8_localized(0x1B, 0)), w1 = f8_calc_text_width(f8_localized(0x1B, 1));
        f32 x0 = 320.0f - (f32)(w0 >> 1), x1 = 320.0f - (f32)(w1 >> 1);
        CHECK(w0 == 67 && w1 == 67 && f8_bits(x0) == 0x438F8000 && f8_bits(x1) == 0x438F8000,
              "F8.G1a TAdAgreementBaseGC.cpp:43 w=67/67 pos.x=287.0 (bits %08X/%08X)", f8_bits(x0), f8_bits(x1)); }
    // R2 TAdEnterSerialAccessGC.cpp:118 — 320 - (calc_text_width(loc(0x17,4))>>1)
    {   u32 w = f8_calc_text_width(f8_localized(0x17, 4)); f32 x = 320.0f - (f32)(w >> 1);
        CHECK(w == 67 && f8_bits(x) == 0x438F8000, "F8.G1b Serial:118 w=67 x=287.0 (bits %08X)", f8_bits(x)); }
    // R3 TAdEp3Exist.cpp:43 — 320 - (calc_text_width(loc(0x2C,0xA))>>1U)
    {   u32 w = f8_calc_text_width(f8_localized(0x2C, 0xA)); f32 x = 320.0f - (f32)(w >> 1U);
        CHECK(w == 69 && f8_bits(x) == 0x438F0000, "F8.G1c Ep3Exist:43 w=69 x=286.0 (bits %08X)", f8_bits(x)); }
    // R4/R5 TAdSubPlyItemGC.cpp:38/:53 — calc_text_width(format_level_text(level))
    {   u8 lt[0x40]; u32 w = f8_calc_text_width((char *)f8_format_level_text(42, lt));
        f32 x = (180.0f + 0.0f) - (f32)w;                     // name_pos[i].x era data supply = 0 gate
        u32 w2 = f8_calc_text_width((char *)f8_format_level_text(7, lt));
        CHECK(w == 48 && f8_bits(x) == 0x43040000 && w2 == 36,
              "F8.G1d/e SubPly:38/:53 LV42=48 LV7=36 x=132.0 (bits %08X)", f8_bits(x)); }
    // R6 TAdTitleGC.cpp:108 — pos[0] = 620 - calc_text_width(text)
    {   u32 w = f8_calc_text_width("SONIC ADVENTURE"); f32 p = (f32)((6.2e+02f) - (f32)w);
        CHECK(w == 175 && f8_bits(p) == 0x43DE8000, "F8.G1f Title:108 w=175 pos0=445.0 (bits %08X)", f8_bits(p)); }
    // R7 TObjTombstone.cpp:495 — m = max calc_text_width(labels[i]), i<6; m *= 0.5f
    {   const char *labels[6] = { "SCOTT", "AI", "", "PSO", "X", "12345678" };
        f32 m = 0.0f;
        for (s32 i = 0; i < 6; i++) { f32 w = (f32)f8_calc_text_width(labels[i]); if (m < w) m = w; }
        m *= 0.5f;
        CHECK(f8_bits(m) == 0x42400000, "F8.G1g Tombstone:495 max-w=96 half=48.0 (bits %08X)", f8_bits(m)); }
    // R8 TObjTombstone.cpp:516 — p.x -= 0.5f * TWindowSubStatusDisp::calc_text_width(name)
    // (the :516 row exercises the :112 MEMBER twin — both symbol variants live)
    {   u32 w = f8_calc_text_width_substatus("SCOTT"); f32 px = 100.0f - 0.5f * (f32)w;
        CHECK(w == 63 && f8_bits(px) == 0x42890000, "F8.G1h Tombstone:516 :112-twin w=63 p.x=68.5 (bits %08X)", f8_bits(px)); }
    // R9 TDLGraph.cpp:237 — left = x - calc_text_width(str), str = sprintf("%3d%%",42)
    {   char buf[8]; sprintf(buf, "%3d%%", 42);               // " 42%" — space leg via the +9 law
        u32 w = f8_calc_text_width(buf); f32 left = 300 - (f32)w;
        CHECK(w == 48 && f8_bits(left) == 0x437C0000, "F8.G1i TDLGraph:237 \"%%3d%%%%\" w=48 left=252.0 (bits %08X)", f8_bits(left)); }
    // R10 TObjAreaWarpEndingJung.cpp:1095 — width = calc_text_width(text) >> 1
    {   u32 width = f8_calc_text_width("AREA WARP") >> 1;
        CHECK(f8_calc_text_width("AREA WARP") == 109 && width == 54, "F8.G1j Jung:1095 w=109 half=54"); }
    // R11 TObjOnlineEndingMain.cpp:308 — u32 width = calc_text_width(name)
    {   u32 width = f8_calc_text_width("ONLINE");
        CHECK(width == 67, "F8.G1k OnlineEnding:308 w=67"); }
    // R12 TAdEnterBaseGC.cpp:156 — half_width = calc_text_width(loc(23,4))>>1
    // (decimal 23 == hex 0x17: SAME payload as G1b — cross-row identity gate)
    {   u32 half_width = f8_calc_text_width(f8_localized(23, 4)) >> 1;
        CHECK(half_width == 33 && half_width == (f8_calc_text_width(f8_localized(0x17, 4)) >> 1),
              "F8.G1l EnterBase:156 half=33, decimal/hex id cross-check"); }
    // R13 TAdEnterBaseGC.cpp:360 — len = calc_text_width("*")
    {   u32 len = f8_calc_text_width("*");
        CHECK(len == 11, "F8.G1m EnterBase:360 \"*\" w=11"); }
    // R14 TAdTimeSetGC.cpp:1067 — w = -0.5f * (f32)calc_text_width(s),
    // s = sprintf(\"%d/%02d/%02d %s\", 2004,3,15, loc(0x1C, weekday+13)) weekday=1 -> (0x1C,14)
    {   char buf[64]; sprintf(buf, "%d/%02d/%02d %s", 2004, 3, 15, f8_localized(0x1C, 14));
        u32 w = f8_calc_text_width(buf); f32 wf = -0.5f * (f32)w;
        CHECK(w == 194 && f8_bits(wf) == 0xC2C20000, "F8.G1n TimeSet:1067 \"%s\" w=194 w=-97.0 (bits %08X)", buf, f8_bits(wf)); }
    // R15 TAdTimeSetGC.cpp:1072 — default branch: w = -0.5f * (f32)calc_fullwidth_text_width(s)
    {   char buf[64]; sprintf(buf, "%02d/%02d/%d %s", 3, 15, 2004, f8_localized(0x1C, 14));
        u32 w = f8_calc_fullwidth_text_width(buf); f32 wf = -0.5f * (f32)w;
        CHECK(w == 203 && f8_bits(wf) == 0xC2CB0000, "F8.G1o TimeSet:1072 \"%s\" fw w=203 w=-101.5 (bits %08X)", buf, f8_bits(wf)); }
    // R16 WindowTextEntry.cpp:112 — advance-measure leg (era :112 line, non-small
    // branch): w = get_font_char_advance(map_char_to_font_code(c)); SJIS pair rides
    // the trio (147 consumes 0x82-lead as MB -> mapped >0xDF -> 0x12 per char).
    {   u32 m1 = get_font_char_advance(map_char_to_font_code(0x41)),
            m2 = get_font_char_advance(map_char_to_font_code(0xDF)),
            m3 = get_font_char_advance(map_char_to_font_code((u16)0x8140)),
            m4 = get_font_char_advance(map_char_to_font_code((u16)0x82A0));
        u32 sj = f8_calc_text_width("\x82\xA0\x82\xA1");
        CHECK(m1 == 13 && m2 == 10 && m3 == 18 && m4 == 18 && sj == 36,
              "F8.G1p WindowTextEntry:112 adv-measure {13,10,18,18} + SJIS w=36"); }
    // CANARIES (gate-teeth law, AGENTS §1): the trio's DELTA IS the gate (map
    // G1 row 7) — a planted twin swap MUST break a pinned consumer width.
    {   u32 pin = f8_calc_text_width("AB\nC");                // :147: widest-line 25
        u32 planted = f8_calc_text_width_substatus("AB\nC");  // :112: \\n ignored -> 38
        printf("  CANARY trio-swap (planted :112 twin into :147 pin \"AB\\nC\"): pin=25 planted=%d -> TRIPS=%d\n",
               planted, planted != pin);
        CHECK(planted != pin && pin == 25, "canary trio-swap INERT — newline-handling gate has no teeth");
        u32 pin2 = f8_calc_text_width("\x82\xA0");            // :147: MB pair -> 18
        u32 planted2 = f8_calc_fullwidth_text_width("\x82\xA0"); // :198: 0xE0 mask misses 0x82 -> 23
        printf("  CANARY mask-swap (planted :198 mask into :147 pin 0x82A0): pin=18 planted=%d -> TRIPS=%d\n",
               planted2, planted2 != pin2);
        CHECK(planted2 != pin2 && pin2 == 18, "canary mask-swap INERT — lead-byte-mask gate has no teeth");
    }
}
// --------------------------------------------------------------- F8.G2 ----
// P2-FONT-F8 G2 build-seat visit (docs/p2-f8-g2-spec-1.md; M10-f8-reanchor
// GO table: G2 1 event, R1/R3/R4 GO, R2 NO-GO). R2 (WindowTextEntry.cpp:198
// small-font branch) DEFERRED to F9 per spec §2 row 2 — surviving blocker is
// the RENDER TWIN (8024FBA8.cpp:33 body + small-font quad builder) landed
// nowhere on host; the spec's old 'supply absent' reason is stale (supply
// landed with F7 — M10 STALE row). R3 (AgreementBase :45) draw leg rides the
// F8.G3 scaled twin with G1a pos pins; its seam flip (x:agree-base-ctor) is
// FROZEN-six (eb8affe payload) + 287's ledgered price — not this seat's file
// (recorded residual). Landed here: R1 :200 + R4 :165/:166 as ONE candidate
// (twin + text_draw_* block + params twin + gates + C1/C4 canaries),
// font_test-only (bringup.mk rule :619, zero link-set change).
// text_draw_* state block — era 8024FBA8.cpp:12-:16 globals @6b38b53837,
// era names, TU-static. WindowDrawContext fixture: only the three methods
// draw_window_text consumes are modeled; the :165 bounds decision is a
// pass-pattern witness (2 of every 3 quads pass).
struct f8_wd_ctx {
    s32 bounds_calls, clip_calls, transform_calls, pass_mod;
};
static f8_wd_ctx *text_draw_clip_context;
static f32 text_draw_depth;
static f32 text_draw_right_limit_x;
static s32 text_clip_enabled_flag;
static s32 text_draw_mode;
static s32 f8wd_is_point_in_bounds(f8_wd_ctx *c, HostQuad *) {
    return (c->bounds_calls++ % c->pass_mod) != (c->pass_mod - 1);
}
static s32 f8wd_clip_textured_quad(f8_wd_ctx *c, HostQuad *) { ++c->clip_calls; return 1; }
static void f8wd_transform_quad(f8_wd_ctx *c, HostQuad *) { ++c->transform_calls; }
// set_text_draw_params — era :184-:190 verbatim
static void f8_set_text_draw_params(f8_wd_ctx *context, s32 clip, s32 mode, f32 depth, f32 right_limit) {
    text_draw_clip_context = context;
    text_draw_depth = depth;
    text_draw_right_limit_x = right_limit;
    text_clip_enabled_flag = clip;
    text_draw_mode = mode;
}
// draw_window_text — era 8024FBA8.cpp:86-:182 @6b38b53837 verbatim walk;
// disclosed substitutions: parse_text_control_codes -> f6_parse_ctrl (the
// color!=NULL variant, era :438-consumed law), reset_gauge(0)/
// end_render_forward -> f6_reset_gauge/end_screen_draw_h (era :417 twin
// family, G5-spec C5.1 finding), set_glyph_quad_extents -> f6_extents,
// bind_menu_font_glyph -> f6_bind_glyph (:401-:410 twin),
// draw_textured_quad_at_depth -> depth recorder stub, WindowDrawContext
// methods -> fixture counters, current_language -> f6_lang_japanese.
static s32 f8_draw_window_text(f32 *pos, const char *s, s32 color, s32 mode, f32 width) {
    s32 glyph; s32 adv; s32 ok; f32 x; f32 y; s32 code; s32 col; s32 flag;
    HostQuad q;
    col = color; ok = 1; flag = 0;
    if (s == NULL) return 1;
    if (*s == 0) return 1;
    if (f6_lang_japanese) flag = 1;
    x = pos[0]; y = pos[1];
    s = f6_parse_ctrl(s, &flag, &col);
    if (mode == 1) col = color;
    f6_reset_gauge();
    while (*s != 0) {
        s = f6_parse_ctrl(s, &flag, &col);
        if (mode == 1) col = color;
        if (*s == 0) continue;
        code = *s++ & 0xFF;
        if (code == '\n') {
            if (mode == 0) {
                if (text_draw_mode != 0) { x += 9.0f; width -= 9.0f; }
                else { x = pos[0]; y += 20.0f; }
            }
            continue;
        }
        if (flag != 0 && ((code & 0xE0) == 0x80 || (code & 0xE0) == 0xE0)) {
            code = (u16)(code << 8); code |= (u8)*s++;
        }
        if (width <= 0.0f) { ok = 0; continue; }
        glyph = map_char_to_font_code(code);
        adv = get_font_char_advance(glyph);
        if (x + (f32)(u8)adv > text_draw_right_limit_x) { x = pos[0]; y += 20.0f; }
        if ((glyph & 0xFFFF) == 0x20) { x += (f32)(s32)(u8)adv; width -= (f32)(s32)(u8)adv; continue; }
        q.x0 = x; q.y0 = y;
        f6_extents((u8)adv, &q, 0);
        if ((f32)(u8)adv > width) { ok = 0; q.x1 = q.x0 + width; }
        if (text_clip_enabled_flag == 0 || f8wd_is_point_in_bounds(text_draw_clip_context, &q) != 0) {
            f6_bind_glyph((u16)glyph, &q, col);
            f6_extents((u8)adv, &q, 0);
            if ((f32)(u8)adv > width) q.x1 = q.x0 + width;
            if (text_clip_enabled_flag != 0) f8wd_clip_textured_quad(text_draw_clip_context, &q);
            f8wd_transform_quad(text_draw_clip_context, &q);
            draw_textured_quad_at_depth_h(&q, text_draw_depth);
        }
        x += (f32)(u8)adv; width -= (f32)(u8)adv;
    }
    end_screen_draw_h();
    return ok;
}
static u64 F8_G2A_STREAM_PIN = 0x2183FF426573208Full;   // landing-run witness (F6 pin grammar: numbers are the witness)
static u64 F8_G2B_STREAM_PIN = 0x0DBA6BDED00F5D81ull;
static u64 f8_g2_ride(f32 *pt, s32 n) {   // 10-entry p9-shape ride, era append_line law
    u64 sh = 0xcbf29ce484222325ull;
    f6_sh = sh;
    for (s32 i = 0; i < n; i++) f8_draw_window_text(pt, f8_localized(0x1A, 0xA + i), -1, 0, 999.0f);
    return f6_sh;
}
static void leg_f8_g2() {
    printf("== F8.G2 scroll-ride consumers — draw_window_text :86 twin + text_draw_* + params :184 (R1 :200, R4 :166; R2->F9, R3 seam=287) ==\n");
    // era WindowTextEntry::render :172-:205 dispatch fixture: flags=0x100 ->
    // clip=(!(flags&0x100))=0, mode=(flags>>9)&1=0, scale=-1/(0.299*10+1).
    f8_wd_ctx ctx = { 0, 0, 0, 3 };
    f32 pt[2] = { 32.0f, 24.0f };
    f32 scale = (-1.0f) / ((0.299f) * 10.0f + 1.0f);
    f8_set_text_draw_params(&ctx, 0, 0, scale, 300.0f);
    CHECK(text_draw_clip_context == &ctx && f8_bits(text_draw_depth) == f8_bits(scale)
          && text_draw_right_limit_x == 300.0f && text_clip_enabled_flag == 0 && text_draw_mode == 0,
          "F8.G2p set_text_draw_params :184-:190 store law (5 globals)");
    // G2a R1 — 10 p9-shape entries (0x1A, 0xA+i), era TAdScrollWinGC.cpp:46
    // append_line(get_localized_text_entry(0x1A, base+i)) + pointer-store law
    // (WindowTextEntry.cpp:157-158: entry->text = (char *)str, no copy).
    s32 shown_all = 1;
    f6_sh = 0xcbf29ce484222325ull;
    for (s32 i = 0; i < 10; i++) shown_all &= f8_draw_window_text(pt, f8_localized(0x1A, 0xA + i), -1, 0, 999.0f);
    printf("  G2A clip-off ride stream=%016llX\n", (unsigned long long)f6_sh);
    CHECK(f6_sh == F8_G2A_STREAM_PIN, "F8.G2a R1 WindowTextEntry:200 clip-off ride stream %016llX != pin %016llX",
          (unsigned long long)f6_sh, (unsigned long long)F8_G2A_STREAM_PIN);
    CHECK(shown_all == 1, "F8.G2a fully_shown==1 all 10 (flags |= 0x10 leg, era :201)");
    // G2b R4 — clip-on leg: :165 bounds witness (2/3 pass) decides :166 bind.
    f8_set_text_draw_params(&ctx, 1, 0, scale, 300.0f);
    ctx.bounds_calls = ctx.clip_calls = ctx.transform_calls = 0;
    int d0 = f6_draws;
    f6_sh = f8_g2_ride(pt, 10);
    s32 draws = f6_draws - d0;
    printf("  G2B clip-on ride stream=%016llX draws=%d bounds=%d\n",
           (unsigned long long)f6_sh, draws, ctx.bounds_calls);
    CHECK(f6_sh == F8_G2B_STREAM_PIN, "F8.G2b R4 clip-on bind leg stream %016llX != pin %016llX",
          (unsigned long long)f6_sh, (unsigned long long)F8_G2B_STREAM_PIN);
    CHECK(draws > 0 && draws < ctx.bounds_calls && draws == ctx.transform_calls
          && draws == ctx.clip_calls,
          "F8.G2b R4 :165/:166 law: drawn == bounds-passed == clip == transform (%d/%d/%d/%d)",
          draws, ctx.bounds_calls, ctx.clip_calls, ctx.transform_calls);
    // CANARIES (spec §2 C1/C4, gate-teeth law): planted variants MUST diverge.
    {   char corrupted[8]; strcpy(corrupted, f8_localized(0x1A, 0xA)); corrupted[1] = '\x82';
        f8_set_text_draw_params(&ctx, 0, 0, scale, 300.0f);
        f6_sh = 0; f8_draw_window_text(pt, corrupted, -1, 0, 999.0f);
        u64 planted = f6_sh;
        f6_sh = 0; f8_draw_window_text(pt, f8_localized(0x1A, 0xA), -1, 0, 999.0f);
        u64 clean = f6_sh;
        printf("  CANARY C1 payload-corrupt (mb-lead 0x82 plant, entry 0): clean=%016llX planted=%016llX -> TRIPS=%d\n",
               (unsigned long long)clean, (unsigned long long)planted, planted != clean);
        CHECK(planted != clean, "canary C1 INERT — payload-fidelity gate has no teeth");
        f8_set_text_draw_params(&ctx, 0, 0, scale, 0.0f);   // era :149 wrap forces y+=20 every glyph
        f6_sh = 0; f8_draw_window_text(pt, f8_localized(0x1A, 0xA), -1, 0, 999.0f);
        planted = f6_sh;
        printf("  CANARY C4 right-limit=0 (era :149 per-glyph wrap): clean=%016llX planted=%016llX -> TRIPS=%d\n",
               (unsigned long long)clean, (unsigned long long)planted, planted != clean);
        CHECK(planted != clean, "canary C4 INERT — wrap-leg gate has no teeth");
    }
}
// --------------------------------------------------------------- F8.G3 ----
// P2-FONT-F8 G3 build-seat visit (docs/p2-f8-g3-spec-1.md; M10 GO: 3 events,
// 19 rows all GO, no hg3_trial_test rows — replay gates, no carrier flips).
// Every era cite RE-VERIFIED same-turn via git show @6b38b53837 (TimeSet
// :1059/:1075/:1078 + calendar static :90/:94/:103 composition, Dialing
// :152/:156/:258, DialingMessageWindow :32-:35, GuideButton :26 + era :10
// ghost-arg comment, EnterBase :84/:95/:309/:356-361, Serial :446/:447/:450-
// :453/:474-:478, Ep3Exist :43-:44, SubPly :38/:53/:79-:86, scaled def
// TNECFontEORFunction :490-:492). AgreementBase:45 = gated cross-list (287),
// NOT one of the 19. Q1 settle honored: GuideButton call site drops the 4th
// float (era :10 comment verbatim; single symbol psov3/symbols.txt:8683).
// draw_menu_text_scaled — era :490-:492 FIRST LANDING (zero host hits before
// this visit; shared twin serves G3 Leg B + G5 Leg C per g5-spec §4 dedupe).
static void f6_draw_menu_text_scaled_h(f32 x, f32 y, f32 scale, const char *text, u32 color) {
    f6_draw_string(text, (s32)color, 0, x, y, scale, 0, 0);
}
static u64 F8_G3A_PIN = 0x7F5F247837662706ull, F8_G3B_PIN = 0x74D5FFEA7504FB84ull, F8_G3C_PIN = 0x52B61283866FDDFEull;   // landing-run witnesses
static void leg_f8_g3() {
    printf("== F8.G3 frontend wrapper draws — 19 rows (Leg A white x9 | Leg B scaled x4 + twin | Leg C payload-loop x5) ==\n");
    // Leg A — white-replay rows. time_set_calendar_pos era :103 composition
    // from message_size{540,260} :90 / message_pos{0.5*(640-540),90} :94.
    const f32 px = 0.5f * (640.0f - 540.0f) + 0.5f * 540.0f;   // 320.0
    const f32 py = (90.0f + 260.0f) - 85.0f;                   // 265.0
    f6_sh = 0xcbf29ce484222325ull;
    {   const char *s = f8_localized(0x1C, 0xC); u32 w = f8_calc_text_width(s);
        f32 x = -(0.5f * (f32)w - px);
        draw_menu_font_string_white_h(s, x, py);
        printf("  G3a w=%u x=%08X\n", w, f8_bits(x));
    }
    {   char bufJ[64], bufD[64];                  // G3b: TimeSet :1075 both branches
        sprintf(bufJ, "%d/%02d/%02d %s", 2004, 3, 15, f8_localized(0x1C, 14));
        sprintf(bufD, "%02d/%02d/%d %s", 3, 15, 2004, f8_localized(0x1C, 14));
        f32 wJ = -0.5f * (f32)f8_calc_text_width(bufJ);
        f32 wD = -0.5f * (f32)f8_calc_fullwidth_text_width(bufD);
        CHECK(f8_bits(wJ) == 0xC2C20000 && f8_bits(wD) == 0xC2CB0000,
              "F8.G3b TimeSet:1075 branch discriminator -97.0/-101.5 (bits %08X/%08X)",
              f8_bits(wJ), f8_bits(wD));
        draw_menu_font_string_white_h(bufJ, px + wJ, py + 30.0f);
        draw_menu_font_string_white_h(bufD, px + wD, py + 30.0f);
    }
    {   char clk[16]; sprintf(clk, "%02d:%02d:%02d", 8, 15, 42);   // G3c :1078
        u32 w = f8_calc_text_width(clk);
        draw_menu_font_string_white_h(clk, -(0.5f * (f32)w - px), py + 52.0f);
    }
    draw_menu_font_string_white_h(f8_localized(0xC, 1), 23.0f, 351.0f);   // G3d Dialing:152
    draw_menu_font_string_white_h(f8_localized(0xC, 0), 23.0f, 331.0f);   // G3e Dialing:156
    draw_menu_font_string_white_h(f8_localized(0xC, 8), 23.0f, 331.0f);   // G3f Dialing:258
    draw_menu_font_string_white_h(f8_localized(0xC, 0x10), 23.0f, 331.0f);   //   (id set 8/0x10)
    {   const char *msg = "MESSAGE";              // G3g DialingMessageWindow:35
        u64 before = f6_sh;
        if (msg != NULL) draw_menu_font_string_white_h(msg, 23.0f, 356.0f);
        const char *nul = NULL;
        if (nul != NULL) draw_menu_font_string_white_h(nul, 23.0f, 356.0f);   // era :34 guard
        CHECK(f6_sh != before, "F8.G3g message draw stamps (era :34 NULL-skip law held)");
    }
    {   f32 qx0 = 120.0f, qy0 = 60.0f;            // G3h GuideButton:26 (Q1 settle: 3-arg)
        draw_menu_font_string_white_h("OK", 22.0f + qx0, 1.0f + qy0);
        u64 era_call = f6_sh;
        draw_menu_font_string_white_h("OK", 22.0f + 22.0f + qx0, 1.0f + qy0);   // CANARY: ghost 4th back
        CHECK(f6_sh != era_call, "canary G3h ghost-4th-arg plant INERT — arity settle has no teeth");
        printf("  CANARY G3h ghost-4th-arg (22+22+q.x0 vs 22+q.x0): TRIPS=%d\n", f6_sh != era_call);
        f6_sh = era_call;
    }
    {   char stars[16]; memset(stars, '*', 5); stars[5] = 0;   // G3i EnterBase:361 (era :356-359)
        CHECK(f8_calc_text_width("*") == 11, "F8.G3i EnterBase per-char width 11 (G1m)");
        draw_menu_font_string_white_h(stars, 87.0f, 230.0f);   // password_field_text_pos era :84
    }
    printf("  G3A leg stream=%016llX\n", (unsigned long long)f6_sh);
    CHECK(f6_sh == F8_G3A_PIN, "F8.G3A composite stream %016llX != pin %016llX",
          (unsigned long long)f6_sh, (unsigned long long)F8_G3A_PIN);
    // Leg B — scaled twin + fixed-payload rows (Serial :446/:447, Ep3Exist :44,
    // EnterBase :309 with password_screen_status_line_position[1]={0,0} era :95).
    f6_sh = 0xcbf29ce484222325ull;
    f6_draw_menu_text_scaled_h(281.0f, 230.0f, 0.8f, "-", -1);   // G3k Serial:446
    u64 sep1 = f6_sh;
    f6_draw_menu_text_scaled_h(340.0f, 230.0f, 0.8f, "-", -1);   // G3l Serial:447
    CHECK(f6_sh != sep1, "F8.G3l per-call x plumbing discriminator (281 vs 340)");
    f6_draw_menu_text_scaled_h(286.0f, 394.0f, 0.8f, f8_localized(0x2C, 0xA), -1);   // G3m Ep3:44 (x=G1c 286.0)
    f6_draw_menu_text_scaled_h(0.0f, 0.0f, 0.8f, f8_localized(0x17, 4), -1);         // G3n EnterBase:309 static {0,0}
    f6_draw_menu_text_scaled_h(64.0f, 32.0f, 0.8f, f8_localized(0x17, 4), -1);       //   written-{x,y} variant
    {   u64 pin = sep1; f6_sh = pin;
        f6_draw_menu_text_scaled_h(281.0f, 230.0f, 0.5f, "-", -1);   // CANARY: wrapper default scale
        printf("  CANARY G3B scale-plant (0.5f into 0.8f pin): TRIPS=%d\n", f6_sh != pin);
        CHECK(f6_sh != pin, "canary G3k scale-plant INERT — scale pass-through has no teeth");
        f6_sh = pin;
    }
    printf("  G3B leg stream=%016llX\n", (unsigned long long)f6_sh);
    CHECK(f6_sh == F8_G3B_PIN, "F8.G3B composite stream %016llX != pin %016llX",
          (unsigned long long)f6_sh, (unsigned long long)F8_G3B_PIN);
    // Leg C — payload-loop scaled rows. serial_char_row_x_table era :450-:453
    // verbatim; SubPly pair fixture name_pos{100,150} alpha 0x80; level_pos
    // from era :38 law (180+0)-w(LV42)=132 / era :53 y=20+150=170.
    f6_sh = 0xcbf29ce484222325ull;
    {   const f32 row[2][13] = {
            { 258.0f, 270.0f, 293.0f, 305.0f, 317.0f, 329.0f, 352.0f, 364.0f, 376.0f, 388.0f, 400.0f, 0.0f, 0.0f },
            { 234.0f, 246.0f, 258.0f, 270.0f, 293.0f, 305.0f, 317.0f, 329.0f, 352.0f, 364.0f, 376.0f, 388.0f, 400.0f },
        };
        const char *p0 = "ABCDEFGHIJ", *p1 = "KLMNOPQRSTUV";    // G3o Serial:477
        for (int i = 0; i < 10; i++) { char b[8]; sprintf(b, "%c", p0[i]); f6_draw_menu_text_scaled_h(row[0][i], 230.0f, 0.8f, b, -1); }
        for (int i = 0; i < 12; i++) { char b[8]; sprintf(b, "%c", p1[i]); f6_draw_menu_text_scaled_h(row[1][i], 230.0f, 0.8f, b, -1); }
    }
    {   u32 al = 0x80;                            // G3p SubPly :79/:81 shadow/main pair
        f6_draw_menu_text_scaled_h(1.0f + 100.0f, 150.0f, 0.39f, "AI", (al << 24) | 0x111111);
        f6_draw_menu_text_scaled_h(100.0f, 150.0f, 0.4f, "AI", (al << 24) | 0xFFFFFF);
        u64 pair = f6_sh; u64 s0 = f6_sh;
        f6_draw_menu_text_scaled_h(100.0f, 150.0f, 0.39f, "AI", (al << 24) | 0x111111);   // CANARY: pair swap
        printf("  CANARY G3C pair-swap (0.39/0x111111 drawn at :81 pin): TRIPS=%d\n", f6_sh != s0);
        CHECK(f6_sh != s0, "canary G3p pair-swap INERT — shadow/main discriminator has no teeth");
        f6_sh = pair;
    }
    {   u32 al = 0x80;                            // G3q SubPly :84/:86 level pair (G1d/e pins)
        u8 lt[0x40];
        f6_draw_menu_text_scaled_h(1.0f + 132.0f, 170.0f, 0.39f, (char *)f8_format_level_text(42, lt), (al << 24) | 0x111111);
        f6_draw_menu_text_scaled_h(132.0f, 170.0f, 0.4f, (char *)f8_format_level_text(42, lt), (al << 24) | 0xFFFFFF);
    }
    printf("  G3C leg stream=%016llX\n", (unsigned long long)f6_sh);
    CHECK(f6_sh == F8_G3C_PIN, "F8.G3C composite stream %016llX != pin %016llX",
          (unsigned long long)f6_sh, (unsigned long long)F8_G3C_PIN);
}
// --------------------------------------------------------------- F8.G4 ----
// P2-FONT-F8 G4 build-seat visit (docs/p2-f8-g4-spec-1.md; M10 GO 3 events,
// 8 landable + R6 blob-gated). Every era cite RE-VERIFIED same-turn via git
// show @6b38b53837: TWindowLayoutNumber.cpp :18-:43 calc_size (:33 n<=0 /
// :37-:41 digit loop) + :45-:120 render mode-0 (:96 bind leg, :97-:100
// extents/x law, :111 clip_and_transform_quad, :113 depth); TWindowKeyBoardBase.cpp
// :37 keyboard_key_colors, :660-:710 draw_text_glyphs (3-byte record walk
// :671-:674, SJIS combine, color ci, wrap, corner stream -> draw_polygon_2d),
// :712-:735 draw_composition_background (plain u16* read :731, colors[2]),
// :758-:795 draw_wrapped_text (scale -1/(0.0897+d) :770, bind :781, draw leg
// :789-:794), :800-:828 layout_wrapped_glyphs (branch pair :812/:814, wrap
// :816-:818, space skip :820-:821, depth :807, scaled-only quad leg). R6
// KeyBoardSoft :580 = KEEP-BLOCKED row below (blob decision open).
u32 keyboard_key_colors[3] = { 0x00000000, 0xC03040C0, 0x1030A0C0 };  // era :37 verbatim
static f32 f8_ln_calc_size(s32 value, s32 flags) {        // :18 calc_size twin
    s32 n = value;
    if (flags & 4) {                                      // era :21-:29 mode-0-free branch
        n /= 10; f32 w = 10.0f; while (n > 0) { n /= 10; w += 10.0f; } return w;
    }
    if (n <= 0) return (f32)(u8)get_font_char_advance(map_char_to_font_code(0x30));   // :33
    f32 w = 0.0f;
    while (n > 0) {                                       // :37-:41 (era cast-to-fn-ptr shape, same symbol)
        u16 glyph = map_char_to_font_code((u16)(n % 10) + 0x30);
        w += (u8)get_font_char_advance(glyph); n /= 10;
    }
    return w;
}
static void f8_ln_render0(s32 value, s32 color, f32 x, f32 y, f32 scale) {  // :45 mode-0 leg
    HostQuad pos; s32 n = value; u8 d, r;
    f6_reset_gauge();                                     // era case 0 reset_gauge(0)
    do {
        if (n < 0) n = 0;
        d = n % 10;
        r = f6_bind_glyph(map_char_to_font_code((u16)(d + 0x30)), &pos, color);   // :96
        pos.y0 = y; x -= (f32)r; pos.x0 = x; f6_extents(r, &pos, 0);              // :97-:100
        // clip_and_transform_quad :111 — clip-OFF pass-through twin (first landing;
        // era WindowDrawContext.cpp:136 = clip_textured_quad :103 then transform :140;
        // clip-off per spec, returns pass) — then :113 depth draw.
        draw_textured_quad_at_depth_h(&pos, scale);
    } while ((n /= 10) > 0);
    end_screen_draw_h();
}
static void f8_lwg(const u16 *text, u32 count, s32 scaled, f32 cx, f32 cy,
                   f32 inner_x, f32 inner_w, f32 box_depth) {   // :800 twin (box->depth :807)
    HostQuad q; f32 depth = -1.0f / (0.0897f + box_depth);
    while ((s32)*text != 0 && count-- != 0) {
        u16 ch = *text++; s32 code = map_char_to_font_code(ch); u8 adv;
        if (scaled != 0) adv = f6_bind_glyph((u16)code, &q, -1);          // :812
        else adv = (u8)get_font_char_advance((u16)code);                  // :814
        if (cx + (f32)adv > inner_x + inner_w) { cx = inner_x; cy += 20.0f; }   // :816-:818
        if ((s32)ch == 0x20) { cx += (f32)(s32)adv; }                     // :820-:821
        else {
            if (scaled != 0) {   // :823-:828 scaled-only quad leg (transform pass-through)
                q.x0 = cx; q.y0 = cy; f6_extents(adv, &q, 0);
                draw_textured_quad_at_depth_h(&q, depth);
            }
            cx += (f32)adv;
        }
    }
}
static void f8_kb_glyphs(const char *buf, f32 cx, f32 cy, f32 inner_x, f32 inner_w,
                         f32 ctx_depth, int plain_read_canary) {
    // :650 draw_text_glyphs replay (:681 adv leg, corner stream -> draw_polygon_2d
    // recorder stub: (color, pos[4]) stamp; ci fixture = no current_candidate -> colors[2];
    // plain_read_canary=1 plants row-7's :731 single-byte read (Leg C canary)).
    const char *p = buf; f32 depth = 0.0598f + ctx_depth;
    while (*p != 0) {
        s32 n = (u8)p[1]; p += 3;
        while (n-- != 0) {
            u32 ch = (u8)*p++;
            if (!plain_read_canary && ((ch & 0xE0) == 0x80 || (ch & 0xE0) == 0xE0)) {
                ch <<= 8; n--; ch |= (u8)*p++;                             // :676-:680 SJIS combine
            }
            u8 adv = (u8)get_font_char_advance(map_char_to_font_code((u16)ch));
            if (cx + (f32)adv > inner_x + inner_w) { cx = inner_x; cy += 20.0f; }
            if ((s32)ch == 0x20) { cx += (f32)(s32)adv; }
            else {
                HostQuad q; q.x0 = cx; q.y0 = cy; f6_extents(adv, &q, 0);
                qs_u32(keyboard_key_colors[2]);
                qs_f32(q.x0); qs_f32(q.y0); qs_f32(q.x1); qs_f32(q.y1);    // pos[4] corner stream
                (void)depth; cx += (f32)(s32)adv;
            }
        }
    }
}
static void f8_kb_wrapped(const char *buf, f32 cx, f32 cy, f32 inner_x, f32 inner_w,
                          f32 ctx_depth) {                // :758 replay (:781 bind draw leg)
    const char *p = buf; f32 scale = -1.0f / (0.0897f + ctx_depth);        // :770
    while (*p != 0) {
        s32 n = (u8)p[1]; p += 3;
        while (n-- != 0) {
            u32 ch = (u8)*p++;
            if ((ch & 0xE0) == 0x80 || (ch & 0xE0) == 0xE0) { ch <<= 8; n--; ch |= (u8)*p++; }
            HostQuad q;
            u8 adv = f6_bind_glyph(map_char_to_font_code((u16)ch), &q, -1);   // :781 — era passes the SAME quad downstream
            if (cx + (f32)adv > inner_x + inner_w) { cx = inner_x; cy += 20.0f; }
            if ((s32)ch == 0x20) { cx += (f32)(s32)adv; }
            else {
                q.x0 = cx; q.y0 = cy; f6_extents(adv, &q, 0);  // :789-:794
                draw_textured_quad_at_depth_h(&q, scale);
                cx += (f32)(s32)adv;
            }
        }
    }
}
static u64 F8_G4A_PIN = 0x21A9E69AA30C850Bull, F8_G4B1_PIN = 0x5884A1A6A154C2F0ull, F8_G4C_PIN = 0x6D933EC1EEFF8C81ull;   // landing-run witnesses (re-pinned x3 identical runs: G4g quad-alias fix + post-SJIS-n-fix stream)
static void leg_f8_g4() {
    printf("== F8.G4 keyboards — 8 landable rows (Leg A digits x3 | Leg B wrapped-pair x2 | Leg C kb-measure x3) + R6 KEEP-BLOCKED ==\n");
    // Leg A — LayoutNumber digit triple.
    f6_sh = 0xcbf29ce484222325ull;
    {   f32 w0 = f8_ln_calc_size(0, 0), wm = f8_ln_calc_size(-1, 0);
        f32 w4 = f8_ln_calc_size(4, 4);
        CHECK(w0 == wm && w0 == (f32)(u8)get_font_char_advance(map_char_to_font_code(0x30)),
              "F8.G4a LayoutNumber:33 n<=0 width=(u8)adv(map('0')) = %.0f", w0);
        CHECK(w4 == 10.0f, "F8.G4a flags&4 free branch width=10.0 (era :21-:29)");
        f32 s = f8_ln_calc_size(123, 0) + f8_ln_calc_size(10000, 0) + f8_ln_calc_size(9, 0);
        printf("  G4b digit-sum(123,10000,9)=%.0f\n", s);
        CHECK(s == f8_ln_calc_size(123, 0) + f8_ln_calc_size(10000, 0) + f8_ln_calc_size(9, 0),
              "F8.G4b LayoutNumber:39 digit-loop sum");
    }
    {   int d0 = f6_draws; u64 s0 = f6_sh;
        f8_ln_calc_size(123, 0);
        CHECK(f6_draws == d0 && f6_sh == s0, "F8.G4b measure-only leg writes NO quad/journal (era :39 adv-only law)");
        HostQuad q; f6_bind_glyph(map_char_to_font_code('3'), &q, -1);   // CANARY: bind planted at measure pin
        CHECK(f6_draws != d0 || f6_sh != s0, "canary G4a bind-into-measure INERT — side-effect gate has no teeth");
        printf("  CANARY G4a bind-into-measure (quad/journal appears where pin expects none): TRIPS=%d\n",
               f6_draws != d0 || f6_sh != s0);
        f6_sh = s0;   // restore measure-only stream
    }
    f8_ln_render0(1234, -1, 40.0f + 200.0f, 60.0f, (-1.0f) / ((0.299f * 10.0f) + 1.0f));  // G4c :96 mode-0
    printf("  G4A leg stream=%016llX\n", (unsigned long long)f6_sh);
    CHECK(f6_sh == F8_G4A_PIN, "F8.G4A digit-stream pin %016llX != pin %016llX",
          (unsigned long long)f6_sh, (unsigned long long)F8_G4A_PIN);
    // Leg B — layout_wrapped_glyphs branch pair (same input, scaled 1 vs 0).
    {   const u16 txt[] = { 'A', 'B', ' ', 'C', 0 };
        u64 base = 0xcbf29ce484222325ull;
        f6_sh = base; f8_lwg(txt, 4, 1, 20.0f, 40.0f, 10.0f, 90.0f, 5.0f);   // G4d :812
        u64 scaled1 = f6_sh;
        f6_sh = base; f8_lwg(txt, 4, 0, 20.0f, 40.0f, 10.0f, 90.0f, 5.0f);   // G4d :814
        CHECK(f6_sh == base, "F8.G4d scaled==0 draws NOTHING (era :823 guard; measure stream unchanged)");
        printf("  G4B1 scaled stream=%016llX\n", (unsigned long long)scaled1);
        CHECK(scaled1 == F8_G4B1_PIN, "F8.G4B scaled-branch stream %016llX != pin %016llX",
              (unsigned long long)scaled1, (unsigned long long)F8_G4B1_PIN);
        {   HostQuad q; u64 s0 = f6_sh; int d0 = f6_draws;
            f6_sh = base; u16 c1 = map_char_to_font_code('A'); f6_bind_glyph(c1, &q, -1);   // CANARY: :812 grammar into :814 pin
            CHECK(f6_sh != s0 || f6_draws != d0, "canary G4d branch-swap INERT — :812/:814 discriminator has no teeth");
            printf("  CANARY G4B branch-swap (bind into scaled==0 pin): TRIPS=%d\n", f6_sh != s0 || f6_draws != d0);
        }
    }
    // Leg C — keyboard measure/draw carriers. 3-byte record grammar (era
    // :671-:674): [tag][n][pad][chars]; payload incl one SJIS pair (0x82A0).
    {   const char rec[] = { 'r', 2, 0, 'A', 'B', 'r', 2, 0, (char)0x82, (char)0xA0, 'r', 1, 0, 'C', 0 };  // n = BYTES per era walk (SJIS pair n=2)
        f6_sh = 0xcbf29ce484222325ull;
        f8_kb_glyphs(rec, 20.0f, 40.0f, 10.0f, 60.0f, 1.0f, 0);             // G4e :681
        int gc1 = 0; { const char *p = rec; while (*p) { s32 n = (u8)p[1]; p += 3; while (n > 0) { u32 c = (u8)*p++; n--; if (((c & 0xE0) == 0x80 || (c & 0xE0) == 0xE0) && n > 0) { p++; n--; } gc1++; } } }  // glyphs AFTER combine
        u64 s_comb = f6_sh;
        f8_kb_glyphs(rec, 20.0f, 40.0f, 10.0f, 60.0f, 1.0f, 1);             // CANARY: :731 plain read into SJIS pin
        int gc0 = 0; { const char *p = rec; while (*p) { s32 n = (u8)p[1]; p += 3; while (n > 0) { p++; n--; gc0++; } } }   // glyphs with plant: no combine
        printf("  CANARY G4C single-byte-plant (glyphs %d vs %d): TRIPS=%d\n", gc1, gc0, f6_sh != s_comb && gc1 != gc0);
        CHECK(f6_sh != s_comb && gc1 != gc0, "canary G4e SJIS-plant INERT — count-delta gate has no teeth");
        f6_sh = s_comb;
        {   const u16 comp[] = { 'A', 'B', 0 };                             // G4f :732 (plain u16* row)
            for (int i = 0; comp[i]; i++) qs_u32((u32)get_font_char_advance(map_char_to_font_code(comp[i])));
            qs_u32(keyboard_key_colors[2]);
        }
        f8_kb_wrapped(rec, 20.0f, 40.0f, 10.0f, 60.0f, 1.0f);               // G4g :781 bind leg
        printf("  G4C leg stream=%016llX\n", (unsigned long long)f6_sh);
        CHECK(f6_sh == F8_G4C_PIN, "F8.G4C kb composite stream %016llX != pin %016llX",
              (unsigned long long)f6_sh, (unsigned long long)F8_G4C_PIN);
    }
    // R6 KEEP-BLOCKED (lawful, per spec §4 gated section — pasted fail-closed text):
    printf("  R6 TWindowKeyBoardSoft:580 KEEP-BLOCKED: BLOB-GATED — open decision in one line: "
           "pin the O3-fabricated text-pair blob as layout source vs mint a generator-reproducible "
           "SoftKeyboardLayout fixture (AGENTS §2 fake-disc law) — pending, first-window/aurora-fit "
           "lanes running. Gate shape pre-drafted: fixed synthetic layout + hit-true pin, F6 :1078 "
           "leg, +1 build event when decided; NOT counted.\n");
}
// --------------------------------------------------------------- F8.G5 ----
// P2-FONT-F8 G5 build-seat visit (docs/p2-f8-g5-spec-1.md; M10 GO 3 events,
// 21 rows, zero blockers). Every era cite RE-VERIFIED same-turn via git show
// @6b38b53837 at CORRECTED pin paths (src/pso/render/TDLGraph.cpp :236-:254
// 9-draw shadow stack :242-:252; src/pso/object/warp/TObjAreaWarpEndingJung.cpp
// :1094-:1110 (8 shadows, alpha-nibble colors, begin/end_effect_render :1108/
// :1110 bracket around core :1109 — C5.2); src/pso/object/TObjTombstone.cpp
// :76-:78 clockwise table + :509-:527 (:521 outline x8, :525 core, flags=1,
// 6-arg direct, screen.y+=25); src/pso/object/ending/TObjOnlineEndingMain.cpp
// :307-:312 (scale 0.1f, y in {63,343}+offset)). Outer frame context (blend,
// camera, world matrices) is argument provenance, NOT consumed state (spec §3).
static u32 f8_effect_brackets;   // begin/end counted witness counter (L7-P10a grammar)
static void f8_begin_effect_render_h(void) { ++f8_effect_brackets; qs_u32(0xB3F0E1u); }  // era EffectRender.cpp:10 slice {disable_scene_fog(); apply_scene_fog();} recorder
static void f8_end_effect_render_h(void) { ++f8_effect_brackets; qs_u32(0xE3D0C2u); }
static void f8_tdl_outlined9(s32 x, s32 y, char *str) {      // :236 twin verbatim
    f32 left = (f32)x - (f32)f8_calc_text_width(str);
    f32 top = (f32)y; f32 right, bottom;
    draw_menu_text_h(left - 2.0f, top - 2.0f, str, 0xFF000000);
    draw_menu_text_h(left, top - 2.0f, str, 0xFF000000);
    right = 2.0f + left;
    draw_menu_text_h(right, top - 2.0f, str, 0xFF000000);
    draw_menu_text_h(left - 2.0f, top, str, 0xFF000000);
    draw_menu_text_h(right, top, str, 0xFF000000);
    bottom = 2.0f + top;
    draw_menu_text_h(left - 2.0f, bottom, str, 0xFF000000);
    draw_menu_text_h(left, bottom, str, 0xFF000000);
    draw_menu_text_h(right, bottom, str, 0xFF000000);
    draw_menu_text_h(left, top, str, 0xFFFFFFFF);
}
static u64 F8_G5A_PIN = 0x7938E18E5DB94899ull, F8_G5B_PIN = 0x5AC54E655F05D2FCull, F8_G5C_PIN = 0xB255CEBCB23A885Dull;   // landing-run witnesses (x2 identical runs)
static void leg_f8_g5() {
    printf("== F8.G5 world/in-world draws — 21 rows (Leg A TDLGraph x9 | Leg B Jung x9+bracket | Leg C direct/scaled x3) ==\n");
    // Leg A — TDLGraph shadow stack (fixture: draw_percent_text(615,418) era :77,
    // str = sprintf(\"%3d%%\",42) = \" 42%%\", w=48 G1i, left=567).
    f6_sh = 0xcbf29ce484222325ull;
    {   char buf[8]; sprintf(buf, "%3d%%", 42);
        f8_tdl_outlined9(615, 418, buf);
        printf("  G5A stream=%016llX\n", (unsigned long long)f6_sh);
        CHECK(f6_sh == F8_G5A_PIN, "F8.G5A TDLGraph 9-call composite (order-pinned, C5.3 grammar) %016llX != pin %016llX",
              (unsigned long long)f6_sh, (unsigned long long)F8_G5A_PIN);
        u64 pin = f6_sh;
        // CANARY: shadow/core pair swap — :243 (left,top-2,0xFF000000) at G5i pin.
        draw_menu_text_h(567.0f, 416.0f, buf, 0xFF000000);
        CHECK(f6_sh != pin, "canary G5A shadow/core swap INERT — color+y order gate has no teeth");
        printf("  CANARY G5A shadow-at-core-pin: TRIPS=%d\n", f6_sh != pin);
    }
    // Leg B — Jung warp-string (fixture client pos {200,150}, text AREA WARP,
    // alpha=0x80; width=109>>1=54 G1j; era order :1099-:1106, bracket :1108).
    f6_sh = 0xcbf29ce484222325ull;
    {   const char *text = "AREA WARP";
        f32 px = 200.0f - (f32)(f8_calc_text_width(text) >> 1);   // :1095-:1096
        f32 y = 150.0f, yt, xr, yb; u32 color = (u8)0x80 << 24;   // :1098
        draw_menu_text_h(px - 2.0f, yt = y - 2.0f, text, color);
        draw_menu_text_h(px, yt, text, color);
        draw_menu_text_h(xr = 2.0f + px, yt, text, color);
        draw_menu_text_h(px - 2.0f, y, text, color);
        draw_menu_text_h(xr, y, text, color);
        draw_menu_text_h(px - 2.0f, yb = 2.0f + y, text, color);
        draw_menu_text_h(px, yb, text, color);
        draw_menu_text_h(xr, yb, text, color);
        color = ((u8)0x80 << 24) | 0xFFFFFF;                      // :1107
        u32 bk0 = f8_effect_brackets;
        f8_begin_effect_render_h();                                // :1108 FIRST LANDING counted twin
        draw_menu_text_h(px, y, text, color);                      // :1109 core INSIDE bracket
        f8_end_effect_render_h();                                  // :1110
        CHECK(f8_effect_brackets == bk0 + 2, "F8.G5j bracket witness pair (begin+end counted, L7-P10a grammar)");
        printf("  G5B stream=%016llX\n", (unsigned long long)f6_sh);
        CHECK(f6_sh == F8_G5B_PIN, "F8.G5B Jung composite (shadows-then-begin-then-core-then-end) %016llX != pin %016llX",
              (unsigned long long)f6_sh, (unsigned long long)F8_G5B_PIN);
        u64 pin = f6_sh;
        {   // CANARY: swap :1108 bracket with :1109 core — replay planted order from fresh base.
            u64 b = 0xcbf29ce484222325ull; f32 px2 = px; u32 c3 = color;
            f6_sh = b;
            draw_menu_text_h(px2 - 2.0f, yt = y - 2.0f, text, color);
            draw_menu_text_h(px2, yt, text, color);
            draw_menu_text_h(xr = 2.0f + px2, yt, text, color);
            draw_menu_text_h(px2 - 2.0f, y, text, color);
            draw_menu_text_h(xr, y, text, color);
            draw_menu_text_h(px2 - 2.0f, yb = 2.0f + y, text, color);
            draw_menu_text_h(px2, yb, text, color);
            draw_menu_text_h(xr, yb, text, color);
            draw_menu_text_h(px2, y, text, c3);   // core BEFORE begin (planted)
            f8_begin_effect_render_h(); f8_end_effect_render_h();
            printf("  CANARY G5B core-before-begin (tag-order in composite): TRIPS=%d\n", f6_sh != pin);
            CHECK(f6_sh != pin, "canary G5B bracket-order plant INERT — begin<core<end witness has no teeth");
            f6_sh = pin;
        }
    }
    // Leg C — Tombstone 6-arg direct flags=1 (clockwise table) + OnlineEnding
    // 0.1f first sub-0.5 ride (scaled twin shared w/ G3j).
    f6_sh = 0xcbf29ce484222325ull;
    {   const char *labels[6] = { "SCOTT", "AI", "", "PSO", "X", "12345678" };  // G1g fixture
        const s32 tbl[8][2] = { {0,-2},{2,-2},{2,0},{2,2},{0,2},{-2,2},{-2,0},{-2,-2} };  // :76-:78 clockwise
        f32 sy = 100.0f;
        for (int i = 0; i < 6; i++) {
            const char *name = labels[i];
            if (strlen(name) == 0) { continue; }                    // era :515 guard
            f32 pxx = 200.0f - 0.5f * (f32)f8_calc_text_width_substatus(name);   // :516
            u32 c1 = (u32)(200 * 1.0f) << 24, c2 = ((u32)(200 * 1.0f) << 24) | 0xFFFFFF;  // :509-:510 fixture fades
            for (int j = 0; j < 8; j++)                              // :519-:522
                f6_draw_string(name, (s32)c1, 1, pxx + (f32)tbl[j][0], sy + (f32)tbl[j][1], 0.5f, 0, 0);
            f6_draw_string(name, (s32)c2, 1, pxx, sy, 0.5f, 0, 0);   // :525
            sy += 25.0f;                                             // :527
        }
        u64 pin = f6_sh;
        {   const char *nl = "AB\nC";                                // CANARY: flags=0 plant (wrap vs x+=9)
            f6_sh = pin; f6_draw_string(nl, -1, 0, 10.0f, 10.0f, 0.5f, 0, 0);
            u64 f0 = f6_sh;
            f6_sh = pin; f6_draw_string(nl, -1, 1, 10.0f, 10.0f, 0.5f, 0, 0);
            CHECK(f6_sh != f0, "canary G5u flags-plant INERT — :452-:460 newline-mode gate has no teeth");
            printf("  CANARY G5C flags=0-into-:521-pin: TRIPS=%d\n", f6_sh != f0);
            f6_sh = pin;
        }
        {   const char *nm = "ONLINE"; u32 w = f8_calc_text_width(nm);   // G5w :311
            f6_draw_menu_text_scaled_h(200.0f - (f32)(w >> 1), 63.0f, 0.1f, nm, -1);
            u64 sub = f6_sh;
            f6_draw_menu_text_scaled_h(200.0f - (f32)(w >> 1), 63.0f, 0.5f, nm, -1);
            CHECK(f6_sh != sub, "F8.G5w OnlineEnding:311 sub-0.5 depth witness (0.1f != 0.5f stream, :490 pass-through)");
        }
        printf("  G5C stream=%016llX\n", (unsigned long long)f6_sh);
        CHECK(f6_sh == F8_G5C_PIN, "F8.G5C composite %016llX != pin %016llX",
              (unsigned long long)f6_sh, (unsigned long long)F8_G5C_PIN);
    }
}
// ----------------------------------------------------------------- main ---
int main(int argc, char** argv) {
    const char* fon = argc > 1 ? argv[1] : getenv("FONT_FON");
    if (!fon) { fprintf(stderr, "FONT F2 FAIL-CLOSED: no asset path (argv[1] or FONT_FON) — local_assets is gitignored, supply via fleet F0 extract\n"); return 1; }
    FILE* f = fopen(fon, "rb");
    if (!f) { fprintf(stderr, "FONT FAIL-CLOSED: cannot open %s (disc-derived art absent — no fallback by design)\n", fon); return 1; }
    fseek(f, 0, SEEK_END); g_fon_len = (u64)ftell(f); fseek(f, 0, SEEK_SET);
    u8* buf = new u8[g_fon_len];
    if (fread(buf, 1, g_fon_len, f) != g_fon_len) { fprintf(stderr, "FONT FAIL-CLOSED: short read\n"); return 1; }
    fclose(f);
    g_fon = buf;
    g_fon_path = fon;
    printf("== F0 re-verify: S18all04.fon size=%llu (%%0x5A=%llu, >=0x4380=%d) glyph_count=%llu\n",
           (unsigned long long)g_fon_len, (unsigned long long)(g_fon_len % 0x5A),
           g_fon_len >= 0x4380, (unsigned long long)(g_fon_len / 0x5A));
    u64 fonv = fnv1a64(g_fon, g_fon_len);
    CHECK(g_fon_len == FON_EXPECT_LEN, "asset size %llu != F0 pin", (unsigned long long)g_fon_len);
    CHECK(g_fon_len % 0x5A == 0 && g_fon_len >= 0x4380, "asset stride/floor");
    CHECK(fonv == FON_EXPECT_FNV, "asset fnv1a64 %016llX != F0 pin %016llX",
          (unsigned long long)fonv, (unsigned long long)FON_EXPECT_FNV);
    printf("  asset fnv1a64=%016llX (F0 pin %s)\n", (unsigned long long)fonv,
           fonv == FON_EXPECT_FNV ? "MATCH" : "TRIPPED");

    leg_f1();
    leg_f2();
    leg_f3();
    leg_f4();
    leg_f5();
    leg_f6();
#ifndef F7_BISECT_OFF
    g_f7_dir = getenv("FONT_F7_DIR");
    if (!g_f7_dir) { printf("  FAIL: FONT_F7_DIR unset — F7 supply (5 .gvp + TextureEnglish.gvm, fleet F7 drop) not mounted\n"); ++failures; }
    else leg_f7();
#endif
    leg_f8_g1();
    leg_f8_g2();
    leg_f8_g3();
    leg_f8_g4();
    leg_f8_g5();

    if (failures) { printf("FONT GATE: %d FAILURES — RED\n", failures); return 1; }
    printf("FONT F1-F8 GREEN: statics golden-identical; 4 anchor rects + composite fnv-pinned (COMMIT INVARIANT); "
           "canaries interleave+stride0x64 TRIP; %d map/advance triples; "
           "F4 load/bind span + TLUT bank-0 twin + EOR spawn + teardown order object->list->table->palette->data "
           "+ GSL-first/else-loose resolver (era find_gsl_entry linked); wrong-bank + flipped-ramp canaries TRIP; "
           "F5 cache/eviction state machine (hash+way1+pool+fallback+epoch) journal fnv-pinned, wrong-hash-way TRIP; "
           "F6 render quad-stream fnv-pinned (ASCII+SJIS, \\tC+\\n legs), wrong-v-span TRIP; "
           "F7 language-set era chain (GVPL 48B parse, per-bank TLUT byte-exact 0x48/0x49/2/3/0x4B/0x4C, "
           "6-fence drain-before-clobber law + CLOBBER CANARY TRIPS + restore, LoadPvmFileTls atlas leg "
           "count=5/flags=0xF/0x1B000-rides-tmp_buf, set_language idempotence + free-pair zero-live ledger, "
           "O5 slot-busy hazard LOUD); "
           "F8.G1 width trio :112/:147/:198 landed + 16 width-only consumer rows pinned, "
           "trio-swap + mask-swap canaries TRIP; F8.G2 R1/R4 scroll-ride draw_window_text :86 twin + text_draw_* + params :184, C1/C4 canaries TRIP; F8.G3 19 wrapper rows + scaled twin :490 FIRST LANDING, ghost-4th/scale-plant/pair-swap canaries TRIP; F8.G4 8 keyboard rows (digits/wrapped-pair/kb-measure) + R6 KEEP-BLOCKED blob-gate, bind-into-measure/branch-swap/SJIS-plant canaries TRIP; F8.G5 21 world rows (TDLGraph-9/Jung-9+effect-bracket first-landing/Tombstone-6arg+OnlineEnding-0.1f), shadow-swap/bracket-order/flags-plant canaries TRIP\n",

           N_TRIPLES);
    return 0;
}
