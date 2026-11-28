// P2-FONT visit-A gate (docs/p2-fontq-1.md §4 legs F1/F2/F3, §5 canaries).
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

    if (failures) { printf("FONT GATE: %d FAILURES — RED\n", failures); return 1; }
    printf("FONT F1/F2/F3 GREEN: statics golden-identical; 4 anchor rects + composite fnv-pinned; "
           "canaries interleave+stride0x64 TRIP; %d map/advance triples\n", N_TRIPLES);
    return 0;
}
