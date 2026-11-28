/* P2-FONT-F7 seat API — shared surface of host/bringup/f7_language.cpp
 * (era chain homes cited IN the TU: text_801A5778.cpp:9-14,
 * GinjaTextureHeader.cpp:17-60, TLanguageFontPalette.cpp:12-37,
 * TLanguage.cpp:41-194, TLobby_80132ED0.cpp:9-34, psoLoadTexture.cpp:106-203,
 * BmlResource.cpp:36-105/370-376, TLobby_800F8AA8.cpp:1166-1345/1367).
 * Deviations D-F7-1..5 are documented at the defs in f7_language.cpp. */
#ifndef F7_LANGUAGE_SEAT_H
#define F7_LANGUAGE_SEAT_H
#include "types.h"

typedef struct F7Seat {
    void *(*alloc)(u32 n);                            /* era mem_alloc class   */
    void  (*freef)(void *p);                          /* era safe_free class   */
    s32   (*filesize)(const char *name);              /* get_resource_file_size */
    s32   (*readfile)(const char *name, void *dst, s32 n); /* gsSctLoadFile/load_file twin */
    void  (*tick)(void);                              /* pump_frames (AsyncFileRead.cpp:19) */
    u8   *(*state)(void);                             /* get_global_state      */
    void  (*move)(void *d, const void *s, s32 n);     /* move_data (NULL = memmove) */
    void  (*loud)(const char *why);                   /* LB-3 channel (no return) */
} F7Seat;

enum F7Language { F7_LANGUAGE_JAPANESE = 0, F7_LANGUAGE_ENGLISH = 1,
                  F7_LANGUAGE_GERMAN = 2, F7_LANGUAGE_FRENCH = 3,
                  F7_LANGUAGE_SPANISH = 4 };          /* ui/Language.h:4-10 verbatim */

typedef struct F7Witness {
    int fonts_fires, tlut_loads, draw_done, dcstore, dcstore_pin_ok;
    int tmp_acquires, tmp_releases;
    int load_fonts_allocs, load_fonts_frees;
    int archive_calls, gvmh_magic_ok, pvm_rides_tmpbuf;
    int pvm_size_pinned, pvm_count, pvm_flags, texlist_era_alloc_law;
    int text_pair_probes, text_pair_fires, text_pair_nodes_live;
    int loud_fires, set_language_calls, set_language_loads;
    char pvm_names[8][0x20];
} F7Witness;
extern F7Witness g7w;

#define F7_TLUT_MAX 0x4D
typedef struct F7Bank { u8 bytes[512]; u32 fmt; u32 n; int loaded; } F7Bank;
extern F7Bank f7_banks[F7_TLUT_MAX];
extern int f7_canary_hold_next_fence;                 /* planted fence-hold canary */

struct F7TexName { char *filename; u32 attr; u32 texaddr; };  /* NJS_TEXNAME LP64 carrier (D-F7-2) */
struct F7TexList { F7TexName *textures; s32 nbTexture; };
extern s32   *f7_text_resource;                       /* TLanguage.cpp:41 */
extern char ***f7_text_language_group_table;          /* :42 */
extern F7TexList *f7_localized_alphabet_list;         /* :43 */
extern F7Language f7_current_language;                /* :44 */
extern s32 f7_TWindowKeyBoardSoft__language_text_resources; /* :45 */
extern u8 *f7_lobby_download_buffer;                  /* BmlResource.cpp:38 (F7 slot state — D-F7-1) */
extern s32 f7_tmp_buf_in_use_flag;                    /* :40 */

typedef struct F7CtxTex { s32 tlut_name; } F7CtxTex;  /* GinjaTextureHeader.cpp:23-32 carrier */
extern F7CtxTex f7_ctx_textures[6];

void f7_install_seat(const F7Seat *s);
void f7_supply_window(void);                          /* init_download_buffers :370-376 shape */
const u8 *f7_window(void);
void f7_lobby_update_keyboard_menu(void);             /* TLobby_80132ED0.cpp:30-34 */
void f7_lobby_free_keyboard_soft_resources(void);     /* :25-28 */
s32  f7_tl_set_language(s8 language);                 /* TLanguage.cpp:170-190 */
void f7_tl_load_fonts(s32 language);                  /* :64-119 */
#endif
