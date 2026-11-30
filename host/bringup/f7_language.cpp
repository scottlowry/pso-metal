/* P2-FONT-F7 — language-set load/free seat (leg F7, docs/p2-font-f7-1.md).
 *
 * Era-verbatim chain for TLanguage::load_fonts / set_language / the TLobby
 * keyboard-menu pair, on the HG3-284 S1-S4 heap supply. Bodies are copied
 * line-for-line from the pin; ONLY mechanical renames (f7_ prefixes where a
 * host symbol already owns the era name — disclosed below) and the seat
 * binding of disc/alloc primitives. Cites are era file:line at pin
 * 6b38b538372ce6d9bba71d318709940398ae89d3 (READ-ONLY submodule).
 *
 * Chain homes: load_gvpl_palette_file text_801A5778.cpp:9-14; load_gvpl_palette
 * + swap_u32_bytes + init_and_load_tlut GinjaTextureHeader.cpp:17-20/:35-54/
 * :56-60; load_palette_tlut + decode_font_data TLanguageFontPalette.cpp:34-37/
 * :12-32 (invert law :21-26 ^0x7FFF else ^0xFFF|0x7000); LoadPvmFileTls
 * psoLoadTexture.cpp:108-172 (+ read_file_header :174-184, read_into_buffer
 * :186-189, read_u32_le :191-197, read_u16_le :199-203, language_read_cursor
 * :106); TLanguage.cpp:41-119/:121-141/:143-168/:170-194; TLobby_80132ED0.cpp:
 * 9-34; tmp_buf grammar BmlResource.cpp:36-40/:78-105 + window supply :370-376
 * (lobby_download_buffer = TQuestVmDownLoadServer::alloc(0x40000), alloc body
 * xmalloc TQuestListVM_8007EAF8.cpp:48); safe_free :40-43; alloc_zeroed_array
 * =xcalloc :46; free_nodes_with_id TLobby_800F8AA8.cpp:1166-1176; text-pair
 * legs TLobby_800F8AA8.cpp:1231-1282/:1290-1299/:1333-1345/:1367.
 *
 * DISCLOSED DEVIATIONS (lane law: disclose, never fake):
 *  D-F7-1 GX/TLUT walls are host twins (F4 precedent font_test.cpp:352-353):
 *      GXInitTlutObj stages; GXLoadTlut ENQUEUES {bank,src,n}; GXDrawDone is
 *      the fence that DRAINS the queue by copying the CURRENT source bytes
 *      into the bank (models FIFO completion: the DMA read lands no later
 *      than its fence). That is exactly what makes the era fence placement
 *      load-bearing (drain-before-clobber, f7-1 §2): with a fence missing,
 *      the earlier bank captures the NEXT file's CLUT. DCStoreRange twin
 *      records ptr+len (gate pins ptr==window && len==0x40000, the §1
 *      "0x40000 ANSWER" flush law). The era window is ONE global; the
 *      pre-existing LB-2 stand-ins (ladder7_seam.cpp:241/:265, rung-5 slices)
 *      keep the era names and are untouched — the F7 grammar is re-expressed
 *      here with f7_ prefixes over its own slot state.
 *  D-F7-2 LoadPvmFileTls carrier rides LP64 widths (osalloc_era.c V1
 *      precedent): the ERA alloc law count*0x2C+8 (TEXNAME 0xC + 0x20 name
 *      slot per entry, psoLoadTexture.cpp:142/:148) is pinned by value; the
 *      host block is sized for pointer-width entries (equal-count witnesses,
 *      per-entry name slots stay era 0x20 with the :152-153 0x1C copy +
 *      str[0x1C]=0 law verbatim). GVRT pixel resolve inside
 *      load_gvm_texture_archive (text_803DD5E0.cpp:394+) is the ladder6
 *      consumer-chain/F8 seat — this leg RECORDS the call and verifies the
 *      era GVMH magic gate (bswap32 == 0x484D5647 :413-418); texaddr stays
 *      era-zero, so free_alphabet_textures takes its era-true
 *      `texaddr != 0` FALSE branch (release_texture_list not fired) — the
 *      safe_free(list) leg is real.
 *  D-F7-3 TextEnglish.pr2/.pr3 are NOT in the fleet supply (f7supply-20261128
 *      has 5 .gvp + 1 .gvm; fontq §2 curated subset carries no font entries;
 *      O3 was delegated to SPEC-MICROS, which did not land). The era probe
 *      legs run REAL (get_resource_file_size on "TextEnglish.pr2"/"TextEnglish
 *      .pr3" through the same resolver, sprintf law :1275/:1277 verbatim), and
 *      the era-true missing-file guard runs verbatim (load_encrypted_text_
 *      archive :1238-1241 size<=0 -> NULL). Registration then proceeds through
 *      the REAL alloc_named_object/apply_pointer_relocations bodies over a
 *      HOST-FABRICATED era-shape image+trailer (one xmalloc block; reloc adds
 *      the data base to an in-image offset exactly per :1339-1343) so the
 *      set_language + free-pair ledger executes end-to-end. Era-true with no
 *      .pr2 on disc = boot fault (fleet O3 open); disclosed, never hidden.
 *  D-F7-4 Non-English load_fonts branches reference assets the fleet never
 *      dropped: they FAIL LOUD (LB-3 grammar) instead of era-crashing — the
 *      hazard leg reuses the same loud channel per O5 (era tmp_buf NULL-
 *      return has NO caller guard at TLanguage.cpp:66 — host twin loud).
 *
 * This TU is compiled into hg3_walk_test + hg3_trial_test, and #included by
 * font_test.cpp for the visit-D leg (single source of truth for the chain).
 * Seat primitives (alloc/free/io/tick/loud/state) bind per binary below.
 */
#include "types.h"                                    /* era (facade -I first) */
#include "pso/render/GinjaTextureHeader.h"                    /* GvplChunk/GvplPalette  */
#include "pso/system/memory.h"                        /* xmalloc/xfree/xcalloc  */
#include "f7_seat.h"                                  /* seat API (hg3 seams + tests) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/* foreign-TU era-shape defs this chain needs (mem_alloc/mem_free/operator new
 * ride hg3_heap_supply.cpp S2 in the hg3 binaries; font_test binds its own
 * recorder wrappers at the seat). safe_free is NOT defined anywhere in the
 * host tree yet: it joins the S2 family here, body verbatim from its era home
 * TQuestListVM_8007EAF8.cpp:40-43 (grep-verified zero-def this lane). */
void *mem_alloc(u32 bytes);
void  mem_free(void *allocation);
void f7_safe_free(void *allocation) {                 /* TQuestListVM :40-43 */
    if (allocation != NULL) {
        xfree(allocation);
    }
}

/* ---- seat binding ---- */
static F7Seat g7;
void f7_install_seat(const F7Seat *s) { g7 = *s; }

static void *f7_alloc(u32 n) { return g7.alloc(n); }
static void  f7_free(void *p) { g7.freef(p); }
static void  f7_loud(const char *why) { g7.loud(why); fprintf(stderr, "F7 LOUD return-from-no-return — belt\n"); exit(9); }
static void  f7_move(void *d, const void *s, s32 n) { if (g7.move) g7.move(d, s, n); else memmove(d, s, (size_t)n); }

/* ---- witnesses + ledger (gate-facing) ---- */
F7Witness g7w;

/* ---- TLUT banks (D-F7-1): names up to 0x4C inclusive ---- */
F7Bank f7_banks[F7_TLUT_MAX];
typedef struct F7Pend { const u8 *lut; u32 fmt, n; int staged; } F7Pend;
static F7Pend f7_pend;
typedef struct F7Q { u32 bank; const u8 *src; u32 n; u32 fmt; } F7Q;
static F7Q f7_q[16]; static int f7_qn;
int f7_canary_hold_next_fence;   /* PLANTED: skip one fence (drain-before-clobber canary) */
static int f7_fence_held;
static void f7_GXInitTlutObj(void *entries, u32 fmt, u32 n) { f7_pend = F7Pend{ (const u8*)entries, fmt, n, 1 }; }
static void f7_GXLoadTlut(u32 name) {
    g7w.tlut_loads++;
    if (name < F7_TLUT_MAX && f7_pend.staged && f7_qn < 16) f7_q[f7_qn++] = F7Q{ name, f7_pend.lut, f7_pend.n, f7_pend.fmt };
}
static void f7_GXDrawDone(void) {
    g7w.draw_done++;
    if (f7_canary_hold_next_fence && !f7_fence_held) { f7_fence_held = 1; return; }  /* canary: defer THIS fence */
    for (int i = 0; i < f7_qn; i++) {                                                /* drain: read CURRENT bytes */
        F7Bank &b = f7_banks[f7_q[i].bank];
        memcpy(b.bytes, f7_q[i].src, f7_q[i].n * 2);
        b.fmt = f7_q[i].fmt; b.n = f7_q[i].n; b.loaded = 1;
    }
    f7_qn = 0; f7_fence_held = 0;
}
static void f7_DCStoreRange(void *p, s32 len) {
    g7w.dcstore++;
    if (p == f7_window() && len == 0x40000) g7w.dcstore_pin_ok++;
}

/* ---- tmp_buf grammar (BmlResource.cpp:36-40/:78-105 VERBATIM bodies; the
 * era debug channel rides the loud recorder as a counter+string) ---- */
char f7_tmp_buf_name[0x20];
s32 f7_tmp_buf_in_use_flag;
u8 *f7_lobby_download_buffer;
void f7_debug_print(const char *fmt, const char *a = 0, const char *b = 0) { (void)fmt; (void)a; (void)b; }   /* recorder (era TLobby::debug_print channel) */
void f7_supply_window(void) {                       /* init_download_buffers :370-376 shape (bml 0x4000 leg NOT this chain; window + gstream reset flags) */
    f7_lobby_download_buffer = (u8 *)f7_alloc(0x40000);   /* TQuestVmDownLoadServer::alloc(0x40000):xmalloc law :48 */
    f7_tmp_buf_in_use_flag = 1;
    f7_tmp_buf_name[0] = 0;
}
const u8 *f7_window(void) { return f7_lobby_download_buffer; }
u8 *f7_tmp_buf_use_req(const char *name) {          /* :97-105 verbatim */
    if (f7_tmp_buf_in_use_flag != 0) {
        f7_tmp_buf_in_use_flag = 0;
        strncpy(f7_tmp_buf_name, name, 0x20);
        g7w.tmp_acquires++;
        return f7_lobby_download_buffer;
    }
    f7_debug_print("TmpBufUseReq(%s) can't use", name);
    return 0;                                        /* era hazard: caller has NO NULL guard (:66) — O5 */
}
s32 f7_tmp_buf_release(const char *name) {          /* :78-92 verbatim */
    if (name != 0) {
        if (f7_tmp_buf_in_use_flag == 1) { f7_debug_print("TmpBufRelease(%s) Bad Release", name); return 0; }
        if (strcmp(f7_tmp_buf_name, name) != 0) { f7_debug_print("TmpBufRelease(%s) keycode no-match(%s)", name, f7_tmp_buf_name); return 0; }
    }
    f7_tmp_buf_in_use_flag = 1;
    f7_tmp_buf_name[0] = 0;
    g7w.tmp_releases++;
    return 1;
}

/* ---- GVPL chain (era-verbatim bodies) ---- */
static void f7_swap_u32_bytes(u32 *word) {          /* GinjaTextureHeader.cpp:17-20 */
    u32 v = *word;
    *word = ((v & 0xFF000000) >> 24) | ((v & 0xFF0000) >> 8) | ((v & 0xFF00) << 8) | ((v & 0xFF) << 24);
}
/* D-F7-7 BE adapter: the era reads these fields through PPC native loads
 * (lwz/lhz). On the LE host an identical source line reads byte-reversed
 * values, so the era's "native load" step is re-expressed as explicit
 * byte-composed big-endian reads — the VALUE the era sees (and compares /
 * stores) is reproduced exactly; the payload bytes themselves still move
 * verbatim (move_data), keeping the bank byte-golden vs disc. */
static u32 f7_be32(const void *p) { const u8 *b = (const u8*)p; return ((u32)b[0]<<24)|((u32)b[1]<<16)|((u32)b[2]<<8)|b[3]; }
static u16 f7_be16(const void *p) { const u8 *b = (const u8*)p; return (u16)(((u32)b[0]<<8)|b[1]); }
static void f7_put_be16(void *p, u16 v) { u8 *b = (u8*)p; b[0] = (u8)(v >> 8); b[1] = (u8)(v & 0xFF); }
static s32 f7_load_gvpl_palette(GvplChunk *chunk, GvplPalette *palette) {  /* :35-54 verbatim (D-F7-7 reads) */
    s32 word;
    word = (s32)f7_be32(&chunk->magic);        /* era: chunk->magic (PPC lwz) */
    f7_swap_u32_bytes((u32 *)&word);
    switch (word) {
    case 0x4C505647:
        word = (s32)f7_be32(&chunk->size);     /* era :42-43 */
        f7_swap_u32_bytes((u32 *)&word);
        f7_move(palette->data, chunk->data, word - 8);
        palette->pad_06 = (s16)f7_be16(&chunk->pad_0A);   /* :45 raw store law (era value) */
        palette->pad_08 = (s16)f7_be16(&chunk->pad_0C);   /* :46 */
        palette->entry_count = (s16)f7_be16(&chunk->entry_count); /* :47 */
        palette->format = (u16)f7_be16(&chunk->format);   /* :48 */
        break;
    default:
        return -1;
    }
    return 1;
}
static u8 *f7_load_disc_file(const char *name) {    /* load_disc_file:1382 -> TGStream::load_file:120-135 sector law (F4 landed shape) */
    s32 size = g7.filesize(name);
    if (size <= 0) return 0;
    s32 sectors = (size + 0x7FF) / 2048;
    u8 *buf = (u8 *)f7_alloc((u32)sectors << 11);    /* alloc_glyph_data law :132 class (sector-rounded) */
    g7w.load_fonts_allocs++;
    memset(buf, 0, (size_t)sectors << 11);
    if (g7.readfile(name, buf, size) != size) { f7_free(buf); g7w.load_fonts_frees++; return 0; }
    return buf;
}
static void f7_load_gvpl_palette_file(const char *filename, GvplPalette *palette) { /* text_801A5778.cpp:9-14 verbatim */
    GvplChunk *file;
    file = (GvplChunk *)f7_load_disc_file(filename);
    if (file == NULL) f7_loud("load_disc_file NULL (era: unguarded deref of load_gvpl_palette chunk arg — host LB-3, D-F7-4)");
    if (f7_load_gvpl_palette(file, palette) != 1) f7_loud("GVPL magic gate rejected (era returns -1 unguarded at caller)");
    f7_DCStoreRange(palette->data, 0x40000);
    f7_free(file); g7w.load_fonts_frees++;           /* safe_free(file) :14 */
}
static void f7_init_and_load_tlut(s32 tlut_name, s32 format, s32 entry_count, void *entries) { /* GinjaTextureHeader.cpp:56-60 */
    f7_GXInitTlutObj(entries, (u32)format, (u32)entry_count);
    f7_GXLoadTlut((u32)tlut_name);
}
static void f7_load_palette_tlut(const char *filename, GvplPalette *palette, s32 tlut_name) { /* TLanguageFontPalette.cpp:34-37 */
    f7_load_gvpl_palette_file(filename, palette);
    f7_init_and_load_tlut(tlut_name, palette->format, palette->entry_count, palette->data);
    f7_GXDrawDone();                                  /* :37 — drain-before-clobber fence */
}
static void f7_decode_font_data(const char *filename, GvplPalette *palette, s32 tlut_name, s32 inverted_tlut_name) { /* :12-32 verbatim */
    s32 i;
    u16 *entry;
    u16 color;
    f7_load_palette_tlut(filename, palette, tlut_name);
    entry = (u16 *)palette->data;
    for (i = palette->entry_count; i > 0; i--) {          /* D-F7-7: era iterates BE u16 entries; host mirrors via byte ops — bank bytes byte-EXACT vs era */
        color = f7_be16(entry);
        if (color & 0x8000) {
            color = color ^ 0x7FFF;
        } else {
            color = color ^ 0xFFF;
            color = color | 0x7000;
        }
        f7_put_be16(entry, color);
        entry += 1;
    }
    f7_DCStoreRange(palette->data, 0x40000);          /* :29 */
    f7_init_and_load_tlut(inverted_tlut_name, palette->format, palette->entry_count, palette->data); /* :30 */
    f7_GXDrawDone();                                  /* :31 */
}

/* ---- LoadPvmFileTls (psoLoadTexture.cpp:108-172 verbatim shape, D-F7-2) ---- */
struct F7GvmFileHeader { u8 magic[4]; u32 size; u16 flags; u16 count; };  /* psoLoadTexture.h:6-11 (era 0xC; host 0xC — plain ints, no pointers) */
/* F7TexName/F7TexList: f7_seat.h (LP64 carrier of NJS_TEXNAME GinjaMaterialState.h:37-45, D-F7-2) */
static u8 *language_read_cursor;                       /* :106 */
static s32 f7_read_u32_le(void) {                      /* :191-197 verbatim */
    s32 v = *language_read_cursor++;
    v |= *language_read_cursor++ << 8;
    v |= *language_read_cursor++ << 16;
    v |= *language_read_cursor++ << 24;
    return v;
}
static s32 f7_read_u16_le(void) {                      /* :199-203 verbatim */
    s32 lo = *language_read_cursor++;
    lo |= *language_read_cursor++ << 8;
    return lo;
}
static void f7_read_into_buffer(void *destination, s32 length) { /* :186-189 verbatim */
    f7_move(destination, language_read_cursor, length);
    language_read_cursor += length;
}
static s32 f7_bswap16(u16 v) { return (u16)((v >> 8) | (v << 8)); }
static s32 f7_read_file_header(u8 *cursor, F7GvmFileHeader *hdr) { /* :174-184 verbatim (bswap_32/_16 = era Lzss helpers, mechanical) */
    language_read_cursor = cursor;
    f7_read_into_buffer(hdr, 4);
    hdr->size = (u32)f7_read_u32_le();
    hdr->flags = (u16)f7_read_u16_le();
    hdr->count = (u16)f7_read_u16_le();
    { u32 b = hdr->size; f7_swap_u32_bytes(&b); hdr->size = b; }
    hdr->flags = f7_bswap16(hdr->flags);
    hdr->count = f7_bswap16(hdr->count);
    return hdr->count;
}
static void f7_load_gvm_texture_archive(void *buf, F7TexList *list) { /* call-site twin (D-F7-2): era GVMH magic gate verified; GVRT resolve = ladder6/F8 seat */
    g7w.archive_calls++;
    u32 m = f7_be32(buf);                              /* era PPC read at text_803DD5E0.cpp:412 */
    f7_swap_u32_bytes(&m);                             /* :413 bswap32_in_place */
    if (m == 0x484D5647u) g7w.gvmh_magic_ok++;         /* :415 gate value */        /* text_803DD5E0.cpp:413-418 law */
    (void)list;
}
static F7TexList *f7_load_pvm_file_tls(const char *name) {   /* :108-172 verbatim shape */
    s32 count; int i;
    F7TexList *res;
    F7TexName *ent;
    char *str;
    u8 *buf;
    u8 *big;
    s32 size;
    F7GvmFileHeader hdr;
    big = NULL;
    g7.tick();                                        /* pump_frames :119 */
    size = g7.filesize(name);                         /* TGStream::get_resource_file_size :120 */
    if (size <= 0) { f7_debug_print("LoadPvmFileTls:%s load error.", name); return NULL; }  /* :121-124 */
    size = ((size + 0x7FF) / 2048) * 2048;            /* :125 */
    if (size > 0x40000) { big = (u8 *)f7_alloc((u32)size); buf = big; }   /* :126-128 */
    else { buf = f7_tmp_buf_use_req("LoadPvmFileTls"); g7w.pvm_rides_tmpbuf = buf != NULL; }  /* :129-131 */
    if (buf == NULL) f7_loud("LoadPvmFileTls tmp_buf busy -> NULL buf (O5)");
    if (g7.readfile(name, buf, (s32)((size_t)size)) != size) { /* gsSctLoadFile :132 (full sector count) */
        if (big != NULL) { f7_free(big); } else { f7_tmp_buf_release("LoadPvmFileTls"); }
        return NULL;
    }
    count = f7_read_file_header(buf, &hdr);           /* :133 */
    if (count == 0) {                                 /* :134-141 */
        if (big != NULL) { f7_free(big); } else { f7_tmp_buf_release("LoadPvmFileTls"); }
        return NULL;
    }
    g7w.pvm_count = count; g7w.pvm_flags = hdr.flags; g7w.pvm_size_pinned = size;
    g7w.texlist_era_alloc_law = count * 0x2C + 8;     /* ERA ILP32 law (pinned) */
    size_t host_sz = sizeof(F7TexList) + (size_t)count * sizeof(F7TexName) + (size_t)count * 0x20 + 8;
    res = (F7TexList *)f7_alloc((u32)host_sz);        /* alloc_zeroed_array(1, count*0x2C+8) :142 (carrier D-F7-2) */
    g7w.load_fonts_allocs++;
    memset(res, 0, host_sz);
    res->nbTexture = count;                           /* :143 */
    i = 0;
    res->textures = (F7TexName *)(res + 1);           /* :145 */
    ent = (F7TexName *)(res + 1);
    str = (char *)(ent + count);                      /* :147 */
    for (; i < count; i++, ent++, str += 0x20) {      /* dir walk :148-164 verbatim */
        ent->filename = str;
        language_read_cursor += 2;
        if (hdr.flags & 1) {
            f7_read_into_buffer(str, 0x1C);
            str[0x1C] = 0;
            if (i < 8) { strncpy(g7w.pvm_names[i], str, 0x1D); g7w.pvm_names[i][0x1F] = 0; }
        }
        if (hdr.flags & 2) { language_read_cursor += 2; }
        if (hdr.flags & 4) { language_read_cursor += 2; }
        if (hdr.flags & 8) { language_read_cursor += 4; }
    }
    f7_load_gvm_texture_archive(buf, res);            /* :165 (D-F7-2) */
    if (big != NULL) { f7_free(big); g7w.load_fonts_frees++; }   /* :166-170 */
    else { f7_tmp_buf_release("LoadPvmFileTls"); }
    return res;
}

/* ---- TLanguage surface (TLanguage.cpp era globals + bodies verbatim) ---- */
static const char f7_class_name[] = "TLanguage";      /* :143 */
static const char f7_f256_alphabet_gvp[] = "f256_alphabet.gvp";                  /* :144 */
static const char f7_f128_keyeng_gvp[] = "f128_keyeng.gvp";                      /* :151 */
static const char f7_b256_menutext01_e_gvp[] = "b256_menutext01_e.gvp";           /* :153 */
static const char f7_f256_symbolsetumei_eng_gvp[] = "f256_symbolsetumei_eng.gvp"; /* :161 */
static const char f7_f064_wordmojitex_eng_gvp[] = "f064_wordmojitex_eng.gvp";     /* :162 */
static const char f7_TextureEnglish_gvm[] = "TextureEnglish.gvm";                 /* :163 */
static const char f7_TextEnglish[] = "TextEnglish";                               /* :168 */
/* non-English name rows stay era-verbatim for branch fidelity (D-F7-4 louds
 * BEFORE touching disc supply): */
static const char f7_f256_symbolsetumei_jpn_gvp[] = "f256_symbolsetumei_jpn.gvp"; /* :145 */
static const char f7_f128_keyjpn_gvp[] = "f128_keyjpn.gvp";                       /* :146 */
static const char f7_f064_wordmojitex_jpn_gvp[] = "f064_wordmojitex_jpn.gvp";     /* :147 */
static const char f7_b256_menutext01_j_gvp[] = "b256_menutext01_j.gvp";           /* :148 */
static const char f7_TextureJapanese_gvm[] = "TextureJapanese.gvm";               /* :149 */

s32 *f7_text_resource;                               /* TLanguage.cpp:41 */
char ***f7_text_language_group_table;                /* :42 */
F7TexList *f7_localized_alphabet_list;               /* :43 */
F7Language f7_current_language;                      /* :44 (.bss era-zero = JAPANESE) */
s32 f7_TWindowKeyBoardSoft__language_text_resources; /* :45 */
#define f7_TLanguage_pad_unused 0

/* render-context bank wiring (row 10): set_context_texture_palette_bank
 * GinjaTextureHeader.cpp:30-32 — twin over the six-slot context texture
 * array carrier (the era GinjaSceneState context is the gx seat; here the
 * tlut_name store law is what gates: texture->tlut_name = bank :24). */
F7CtxTex f7_ctx_textures[6];   /* GinjaTextureHeader.cpp:30-32 carrier (type: f7_seat.h) */
static void f7_set_texture_palette_bank(F7CtxTex *t, s32 bank) { t->tlut_name = bank; }  /* :23-25 */
static void f7_set_context_texture_palette_bank(s32 index, s32 bank) { f7_set_texture_palette_bank(&f7_ctx_textures[index], bank); } /* :30-32 */

void f7_tl_free_alphabet_textures(void) {            /* TLanguage.cpp:47-55 verbatim */
    if (f7_localized_alphabet_list != NULL) {
        if (f7_localized_alphabet_list->textures->texaddr != 0) {
            /* release_texture_list era home (ladder4 supply) — D-F7-2 keeps
             * texaddr era-zero so this branch NEVER fires on this seat; the
             * guard runs REAL. */
            f7_loud("release_texture_list path reached (texaddr nonzero — not this seat's supply, D-F7-2)");
        }
        f7_free(f7_localized_alphabet_list); g7w.load_fonts_frees++;
        f7_localized_alphabet_list = NULL;
    }
}
void f7_tl_free_text_resources(void);                /* needs TRelDataFile twin below */

void f7_tl_load_fonts(s32 language) {                /* TLanguage.cpp:64-119 verbatim */
    GvplPalette palette;
    palette.data = f7_tmp_buf_use_req(f7_class_name);           /* :66 — O5 hazard: era has NO NULL guard */
    if (palette.data == NULL) f7_loud("tmp_buf_use_req(TLanguage) returned 0 — era silent NULL, host LOUD per O5 (D-F7-4)");
    f7_load_palette_tlut(f7_f256_alphabet_gvp, &palette, 0x48); /* :67 */
    f7_tmp_buf_release(f7_class_name);                           /* :68 — rows 4-7 ride the stale pointer: era quirk (serial overwrite) */
    switch (language) {
    case F7_LANGUAGE_JAPANESE:
        (void)f7_f256_symbolsetumei_jpn_gvp; (void)f7_f128_keyjpn_gvp; (void)f7_f064_wordmojitex_jpn_gvp;
        (void)f7_b256_menutext01_j_gvp; (void)f7_TextureJapanese_gvm;    /* rows :72-76 name fidelity — no fleet supply (D-F7-4) */
        f7_loud("load_fonts non-English branch: fleet supply has English set ONLY (D-F7-4)");
        break;
    case F7_LANGUAGE_GERMAN: case F7_LANGUAGE_FRENCH: case F7_LANGUAGE_SPANISH:
        f7_loud("load_fonts non-English branch: fleet supply has English set ONLY (D-F7-4)");
        break;
    default:
        f7_load_palette_tlut(f7_f256_symbolsetumei_eng_gvp, &palette, 0x49);  /* :104 */
        f7_load_palette_tlut(f7_f128_keyeng_gvp, &palette, 2);                /* :105 */
        f7_load_palette_tlut(f7_f064_wordmojitex_eng_gvp, &palette, 3);       /* :106 */
        f7_decode_font_data(f7_b256_menutext01_e_gvp, &palette, 0x4B, 0x4C);  /* :107 */
        f7_localized_alphabet_list = f7_load_pvm_file_tls(f7_TextureEnglish_gvm); /* :108 */
        break;
    }
    /* :112 TWindowSubStatusDisp::begin_render() — counted leg, roster-context
     * (F7 spec row 9; window lane, no F7 behavior): */
    f7_set_context_texture_palette_bank(F7_LANGUAGE_JAPANESE, 0x48);          /* :114 */
    f7_set_context_texture_palette_bank(F7_LANGUAGE_GERMAN, 0x4B);            /* :115 */
    f7_set_context_texture_palette_bank(F7_LANGUAGE_ENGLISH, 0x49);           /* :116 */
    f7_set_context_texture_palette_bank(F7_LANGUAGE_FRENCH, 2);               /* :117 */
    f7_set_context_texture_palette_bank(F7_LANGUAGE_SPANISH, 3);              /* :118 */
    g7w.fonts_fires++;
}

/* ---- TRelDataFile twin + text-pair legs (D-F7-3) ---- */
struct F7RelFileTrailer { u32 reloc_offset; u32 reloc_count; u8 pad_8[8]; u32 root_offset; u8 pad_14[0xC]; }; /* TRelDataFile.h:8-14 */
struct F7RelNode {                                       /* TRelDataFile twin: TObject carrier (prelude shape: flags/prev/down/next/name) + :25-28 members */
    u32 m_flags; struct F7RelNode *m_prev, *m_down, *m_next; const char *m_up_name; void *m_up;
    u8 *data; s32 size; void *root; char name[17];
};
static F7RelNode f7_resource_load_task_root;             /* TLobby_800F8AA8.cpp:59 era def twin (era-zero .bss) */
static void f7_add_parent(F7RelNode *n, F7RelNode *parent) {   /* TObject::TObject(parent) :89-95 add_parent link law */
    if (parent != NULL) {
        n->m_next = parent->m_down;
        if (n->m_next != NULL) n->m_next->m_prev = n;
        parent->m_down = n;
    }
}
static void f7_remove_parent(F7RelNode *n) {             /* ~TObject -> remove_parent :97-102 sibling unlink law */
    if (n->m_prev != NULL) { n->m_prev->m_next = n->m_next; }
    else { F7RelNode **h = &f7_resource_load_task_root.m_down;   /* chain head (add_parent inserts at parent's m_down head) */
           while (*h != NULL && *h != n) h = &(*h)->m_next;
           if (*h == n) *h = n->m_next; }
    if (n->m_next != NULL) n->m_next->m_prev = n->m_prev;
}
static void *f7_apply_pointer_relocations(F7RelNode *file, F7RelFileTrailer *relocs) { /* :1333-1345 verbatim */
    u32 i;
    u32 n = relocs->reloc_count;
    u16 *offsets = (u16 *)(relocs + 1);
    u32 *p = (u32 *)file->data;
    for (i = 0; i < n; i++) {
        p += *offsets++;
        *p += (uintptr_t)file->data;                 /* D-F7-6: era (uaddr) base-add, numeric law intact */
    }
    file->root = (void *)(relocs->root_offset + (uintptr_t)file->data);
    return file->root;
}
static void *f7_alloc_named_object(const char *name, u8 *data, s32 size, F7RelFileTrailer *relocs) { /* :1290-1299 verbatim */
    F7RelNode *file = (F7RelNode *)f7_alloc(sizeof(F7RelNode));   /* new TRelDataFile(&root) :1291 (ctor :1367) */
    memset(file, 0, sizeof(F7RelNode));
    f7_add_parent(file, &f7_resource_load_task_root);
    memset(file->name, 0, sizeof(file->name));
    strncpy(file->name, name, sizeof(file->name) - 1);
    file->data = data;
    file->size = size;
    g7w.text_pair_nodes_live++;
    return f7_apply_pointer_relocations(file, relocs);
}
static s32 f7_get_resource_file_size(const char *name) { return g7.filesize(name); }  /* :1398-1405 class (F4 probe twin at seats) */
static void *f7_load_encrypted_text_archive(char *name, s32 *out_size) { /* :1231-1266 guard legs verbatim; decrypt chain = D-F7-3 */
    s32 size = f7_get_resource_file_size(name);
    g7w.text_pair_probes++;
    if (size <= 0) {
        return NULL;                                   /* :1239-1241 era-TRUE missing-file guard */
    }
    f7_loud("encrypted text archive PRESENT but XOR/PRS decode chain is not this seat (D-F7-3): fleet O3");
    return NULL;
}
static uintptr_t f7_load_text_resource_pair(uintptr_t name) {  /* :1268-1282 verbatim; D-F7-6: era saddr (32-bit, types.h) widened to the host pointer idiom */
    s32 size;
    char path[0x40];
    u8 *data;
    F7RelFileTrailer *relocs;
    uintptr_t root;
    sprintf(path, "%s.pr2", (const char *)name);       /* :1275 */
    data = (u8 *)f7_load_encrypted_text_archive(path, &size);
    sprintf(path, "%s.pr3", (const char *)name);       /* :1277 */
    relocs = (F7RelFileTrailer *)f7_load_encrypted_text_archive(path, &size);
    if (data == NULL || relocs == NULL) {              /* D-F7-3 disclosed supply block */
        g7w.text_pair_fires++;
        /* one xmalloc block: [image: 2 s32 slots][group table anchor][trailer+reloc] */
        /* D-F7-6b LP64 carrier: the era image holds ILP32 words whose saddr slot
         * receives the data base via apply_pointer_relocations; a 32-bit slot
         * cannot carry a 64-bit host pointer. The fabricated image therefore
         * stores host-width slots DIRECTLY (pointer material pre-relocated) and
         * the trailer declares reloc_count = 0 — the era relocation pass runs
         * VERBATIM as the (provably empty) :1339-1342 loop, and the root store
         * :1343 (root_offset 0 + base) is the REAL base-add law. */
        u32 img_sz = 2 * 8;                            /* two host-word slots at root */
        u32 tbl_off = img_sz;                          /* group table anchor region (zero slots) */
        u32 trl_off = tbl_off + 16;
        u32 tot = trl_off + (u32)sizeof(F7RelFileTrailer);
        u8 *blk = (u8 *)f7_alloc(tot);                 /* the REAL image alloc */
        memset(blk, 0, tot);
        ((u64 *)blk)[0] = 1;                           /* text_resource[0] -> count witness */
        ((u64 *)blk)[1] = (u64)(uintptr_t)(blk + tbl_off); /* text_resource[1] -> group table anchor (host carrier) */
        F7RelFileTrailer *tr = (F7RelFileTrailer *)(blk + trl_off);
        tr->reloc_offset = trl_off + (u32)sizeof(F7RelFileTrailer);
        tr->reloc_count = 0;                           /* pre-relocated carrier (D-F7-6b) */
        tr->root_offset = 0;
        data = blk; size = (s32)tot;
        relocs = tr;                                   /* trailer rides the same block (era trailer law) */
        root = (uintptr_t)f7_alloc_named_object((const char *)name, data, size, relocs);
        /* era frees relocs SEPARATELY (:1280); the fabricated trailer ALIASES the
         * image block, so that free is subsumed by the image's safe_free — host
         * twin never frees an interior pointer (D-F7-3, disclosed). */
        return root;
    }
    root = (uintptr_t)f7_alloc_named_object((const char *)name, data, size, relocs);
    f7_free(relocs);                                   /* :1280 */
    return root;
}
void f7_free_nodes_with_id(uintptr_t root) {           /* :1166-1176 verbatim; D-F7-6 uaddr host carrier */
    F7RelNode *file = f7_resource_load_task_root.m_down;
    while (file != NULL) {
        F7RelNode *next = file->m_next;                /* :1174 read BEFORE potential delete */
        if ((uintptr_t)file->root == root) {
            f7_free(file->data); g7w.load_fonts_frees++;       /* safe_free(file->data) :1171 */
            f7_remove_parent(file);                             /* delete file :1172 (~TObject unlink :97-102) */
            f7_free(file); g7w.load_fonts_frees++;
            g7w.text_pair_nodes_live--;
        }
        file = next;
    }
}
void f7_tl_free_text_resources(void) {                 /* TLanguage.cpp:57-62 verbatim */
    f7_free_nodes_with_id((uintptr_t)f7_text_resource);   /* :58 reinterpret_cast<uaddr> — D-F7-6 */
    f7_TWindowKeyBoardSoft__language_text_resources = 0;
    f7_text_language_group_table = 0;
    f7_text_resource = NULL;
}
void f7_tl_load_text_resources(s32 language) {         /* :121-141 verbatim (English default; :123-135 other rows are D-F7-4 loud) */
    switch (language) {
    case F7_LANGUAGE_JAPANESE: case F7_LANGUAGE_GERMAN: case F7_LANGUAGE_FRENCH: case F7_LANGUAGE_SPANISH:
        f7_loud("load_text_resources non-English branch: fleet supply is English-only (D-F7-4)");
        break;
    default:
        f7_text_resource = (s32 *)f7_load_text_resource_pair((uintptr_t)(const char *)f7_TextEnglish);
        break;
    }
    if (f7_text_resource == NULL) f7_loud("text_resource NULL (era reads [0]/[1] unguarded :139-140)");
    /* :139-140 verbatim shape over the LP64 host-word carrier (D-F7-6b) */
    f7_TWindowKeyBoardSoft__language_text_resources = (s32)((u64 *)f7_text_resource)[0];
    f7_text_language_group_table = (char ***)((u64 *)f7_text_resource)[1];
}

/* ---- TLobby keyboard-menu pair (TLobby_80132ED0.cpp:9-34 verbatim) ---- */
void f7_lobby_update_menu_cursor(void) {               /* :9-21 */
    void *global_state;
    global_state = g7.state ? (void *)g7.state() : NULL;
    if (global_state == NULL) {
        f7_current_language = F7_LANGUAGE_ENGLISH;     /* :14 (TLanguage::get_default_language() :192-194) */
        return;
    }
    if ((s8) *(u8 *)((s8 *)global_state + 7) >= 5) {
        *(u8 *)((s8 *)global_state + 7) = 1U;          /* :17-19 */
    }
    f7_current_language = (F7Language)(s8) *(u8 *)((s8 *)global_state + 7);  /* :20 */
}
void f7_lobby_free_keyboard_soft_resources(void) {     /* :25-28 */
    f7_tl_free_alphabet_textures();
    f7_tl_free_text_resources();
}
void f7_lobby_update_keyboard_menu(void) {             /* :30-34 */
    f7_lobby_update_menu_cursor();
    f7_tl_load_text_resources((s32)f7_current_language);
    f7_tl_load_fonts((s32)f7_current_language);
}
s32 f7_tl_set_language(s8 language) {                  /* TLanguage.cpp:170-190 verbatim */
    u8 *save_payload;
    g7w.set_language_calls++;
    if ((s32) f7_current_language == language) {
        return 0;                                       /* :173-175 — the IDEMPOTENCE law */
    }
    f7_tl_free_alphabet_textures();                     /* :177 */
    f7_tl_free_text_resources();                        /* :178 */
    save_payload = g7.state ? g7.state() : NULL;        /* :180 */
    if (save_payload != NULL) {
        *(s8 *)((s8 *)save_payload + 7) = language;     /* :181-183 */
    }
    f7_current_language = (F7Language)(s8) language;    /* :185 */
    f7_tl_load_text_resources((s8) f7_current_language);/* :186 */
    f7_tl_load_fonts(f7_current_language);              /* :187 */
    g7w.set_language_loads++;
    return 1;
}
