/* P2-HG3 rung-6 "arrival at the trial screen" — bringup-side seam backings
 * (card BRINGUP-5, legs HG3-275..281; spec docs/p2-rung6-seams-1.md §1 S8-S15,
 * §3 Card BRINGUP-5 + docs/p2-bringup5-roster-1.md grades).
 *
 * Every symbol here is (i) a COUNTED extern for a class-(c)/(d) era body that
 * has NOT landed (records entry + args, never fakes era behavior — the ROSTER
 * grades govern each disposition: lane-J camera halves (d), font lane (d),
 * texture/heap/window (c) members, the six gx-landed legs cited not re-minted
 * per L8-5), (ii) an LB-3 fail-loud per the brief: p9_fail_loud_mode_scene
 * (L9-1 unlanded create_mode_scene arms) and load_floor_sound_bank UN-ARMED
 * (L9-2 audio-dark; boot-spine §4 memcard/audio skip regime), or (iii) an
 * era-zero honest default: is_area_transfer_pending()==0 (rung-5 pending==0
 * guard precedent) and probe_card_slot()==0 (no memcard wired — the era
 * no-card first-boot shape per docs/p2-memcard-1.md §2, which is exactly the
 * branch that SHOWS the trial screen).
 *
 * NO l7_note events fire from this file: the rung-5 LC7_* order vector stays
 * byte-identical; the witness log here is the separate g9_* vector.
 */
#include "ladder9_trial_prelude.h"
#include "f7_seat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/* ---- witness log (separate from g8_* / LC7_*) ---- */
const char *g9_log[512]; int g9_log_n;   /* [T3 H6] 256->512: T3 adds ~54 notes/run (5 mints); atomic w/ guard + prelude extern + test shm struct */
void g9_note(const char *tag) { if (g9_log_n < 512) g9_log[g9_log_n++] = tag; }

int g9_slot_calls[64];
int g9_ld[30], g9_rl[30];
int g9_fires, g9_audio_loud_fires, g9_audio_arm;
int g9_init_leg_calls[10];
int g9_cam_ctor, g9_cam_parent_is_tl_camera, g9_cam_mode;
int g9_quad_sprites, g9_winmain_ctor, g9_particle_heap;
int g9_sin_arg, g9_cos_arg, g9_light_n;
int g9_bgm_calls, g9_bgm_never_selected;
int g9_queued_destroy_calls, g9_runsls_calls, g9_noop_calls;
int g9_probe_slot, g9_probe_and_check, g9_check_status, g9_find_file, g9_poll_memcard;
int g9_timeset_ctor, g9_timeset_parent_is_tl_01;   /* [T3 H7] title pair RETIRED — §2.4 era-store witnesses replace the counters */
int g9_scroll_ctor, g9_scroll_args[2];
int g9_change_state_calls, g9_change_state_last;
int g9_tail_calls[6];
/* T2 pair-23 inner era legs — SILENT counters (receipt-metered, §4-G1; the strict
 * g9_note vectors hg3_trial_test.cpp:118/:395 stay byte-identical: exactly ONE note
 * per pair-23 load firing, same tag). */
int g9_t2_inner[8];            /* n23-1..8, §1 vector order, monotonic per firing */
int g9_t2_prs_rc = -1;         /* last load_streamed_prs_texture return (era s32) */
int g9_t2_row_fire[4];         /* lobby_load_callback_table rows :91-94, forward */
unsigned g9_title_bound = 0;   /* GVRT names bound into title_texture_entries */
unsigned g9_title_fmt[21];     /* dir fmt words BE, recorded NOT decoded (bytes-discovery, §5) */
/* [T3 §3.1 S16 counted-leg records — EV-5 stacked below T2's g9_t2_ block]: */
int g9_part_ids[3], g9_part_n; f32 g9_part_pos_z, g9_view[10]; int g9_view_n;
void *g9_fade_parent, *g9_fade_cb; int g9_bgm_title_adx;
const void *g9_loud_mode;
int g9_area_pending;                        /* is_area_transfer_pending backing (era-zero default 0; S10 abort-branch canary arms 1) */

/* ---- P2-FONT-F7 seat install (trial binary): alloc/free ride the 284 S1-S4
 * era chain (mem_alloc/safe_free -> xmalloc -> global_allocator -> OSAlloc);
 * the loose disc-FS branch maps era-verbatim lowercase names onto the
 * gitignored local_assets mount at PSO_F7_DIR (F4 FONT_FON law, f7supply
 * note: era FS case-agnostic, loader strings NEVER normalized). */
extern "C" void *mem_alloc(u32);   /* H3 (v8): era deleted @8369a016f — carrier: hg3_heap_supply.cpp H1 extern "C" block (port-local) */
extern void f7_safe_free(void*);   /* port-local C++ */
static void *f7t_alloc(u32 n) { return mem_alloc(n); }
static void  f7t_free(void *p) { f7_safe_free(p); }
static const char *f7t_path(const char *name, char *buf, size_t cap) {
    const char *root = getenv("PSO_F7_DIR"); snprintf(buf, cap, "%s/%s", root ? root : ".", name); return buf; }
static s32 f7t_filesize(const char *name) { char b[1200]; struct stat st; if (stat(f7t_path(name, b, sizeof b), &st) != 0) return -1; return (s32)st.st_size; }
static s32 f7t_readfile(const char *name, void *dst, s32 n) {
    char b[1200]; FILE *f = fopen(f7t_path(name, b, sizeof b), "rb"); if (!f) return -1;
    size_t got = fread(dst, 1, (size_t)n, f); fclose(f);
    if (got < (size_t)n) memset((char*)dst + got, 0, (size_t)n - got);   /* sector tail = present-on-disc padding (load_file law) */
    return n; }
static u8 *f7t_state(void) { return reinterpret_cast<u8 *>(TAdSinglePlyChrSelectGC::get_global_state()); }  /* W7 (v7b): era decl TAdSinglePlyChrSelectGC.h:73 returns SystemSaveData * @8369a016f; * F7Seat.state is the port u8 * byte-view contract (f7_seat.h:17) — pointer->pointer * byte-view cast at the port boundary, no copy, no truncation, layout untouched. */
static void l9_fatal(const char *what);
static void f7t_loud(const char *why) { l9_fatal(why); }
static struct F7TInstall { F7TInstall() {
    F7Seat seat; memset(&seat, 0, sizeof seat);
    seat.alloc = f7t_alloc; seat.freef = f7t_free; seat.filesize = f7t_filesize; seat.readfile = f7t_readfile;
    seat.tick = [](void){}; seat.state = f7t_state; seat.loud = f7t_loud;
    f7_install_seat(&seat);
} } f7_t_install;

static void l9_fatal(const char *what) {
    fprintf(stderr, "L9 FATAL: %s — era-zero/contract violation (LB-3)\n", what);
    exit(9);
}
extern void (*g8_flush_hook)(void);         /* shared-canary persistence hook (hg3_walk_seam.cpp) */

/* ---- L9-1 / L9-2 fail-loud seams ---- */
void p9_fail_loud_mode_scene(s32 mode) {    /* create_mode_scene arm whose scene class has NOT landed (25 arms) */
    g9_fires++;
    g9_loud_mode = (const void *)(long)mode;
    if (g8_flush_hook) g8_flush_hook();
    char buf[160];
    snprintf(buf, sizeof buf, "create_mode_scene launched UNLANDED scene arm (mode %d) — L9-1 loud canary", mode);
    l9_fatal(buf);
}
void load_floor_sound_bank(s32 floor) {     /* audio/SoundPlayback.h:22 — L9-2 audio-dark */
    if (!g9_audio_arm) {
        g9_audio_loud_fires++;
        if (g8_flush_hook) g8_flush_hook();
        l9_fatal("load_floor_sound_bank under audio-dark (no musyx/ARAM host analog — boot-spine §4); golden walk arms counted witness");
    }
    g9_init_leg_calls[9]++;
    g9_note("i:soundbank");
}

/* ---- generated-table slot counters (the GENERATED glue table wires these by
 * pair index: 0..22 game_mode_select_scene_callbacks, 23..29 lobby table; era
 * callee names baked into the tags, matching the two-source roster) ---- */
#define P9_LD(i, tag) void p9_slot_ld_##i(void) { g9_ld[i]++; g9_slot_calls[i]++; g9_note(tag); }
#define P9_RL(i, tag) void p9_slot_rl_##i(void) { g9_rl[i]++; g9_slot_calls[32 + i]++; g9_note(tag); }
/* GMS rows 0..22 (load half fires forward; release half fires only on a reverse walk) */
P9_LD(0,  "ld:cam.reset_view_state")    P9_RL(0,  "rl:cam.reset")            /* (d) lane-J */
P9_LD(1,  "ld:cam.init_default_view")   P9_RL(1,  "rl:cam.reset_default_view") /* (d) lane-J */
/* pair 2 — P2-FONT-F7 flip (f7-1 §3 row 2): BOTH halves counted -> REAL era
 * chain (TLobby_80132ED0.cpp:30-34 / :25-28 VERBATIM via f7_language.cpp on
 * the HG3-284 S1-S4 heap supply). Counters/tags/positions byte-identical to
 * the P9 macros (HG3.276a order vector + INIT_LD[2] stay strict); NO extra
 * g9_note from the era legs. */
void p9_slot_ld_2(void) { g9_ld[2]++; g9_slot_calls[2]++; g9_note("ld:kbd.update_menu"); f7_lobby_update_keyboard_menu(); }
void p9_slot_rl_2(void) { g9_rl[2]++; g9_slot_calls[32 + 2]++; g9_note("rl:kbd.free_soft"); f7_lobby_free_keyboard_soft_resources(); }
P9_LD(3,  "ld:tex.f256_ad_pic_2")       P9_RL(3,  "rl:chrsel.free_global")
P9_LD(4,  "ld:tex.f256_backtext")       P9_RL(4,  "rl:chrsel.free_singleton")
P9_LD(5,  "ld:tex.f128_ray")            P9_RL(5,  "rl:ray.destroy_instance")
P9_LD(6,  "ld:chrsel.multi_load")       P9_RL(6,  "rl:chrsel.multi_free")
P9_LD(7,  "ld:timeset.load_scene")      P9_RL(7,  "rl:timeset.free_scene")   /* row 8 pair: era bodies EMPTY (ROSTER §2) */
P9_LD(8,  "ld:tex.f512_multiplay")      P9_RL(8,  "rl:gamestartsub.destroy")
P9_LD(9,  "ld:chrsel.alloc_char_bufs")  P9_RL(9,  "rl:chrsel.free_callbacks")/* deny-roots watch (ROSTER §6.4) — counted, never executed */
/* row 11 (i=10) pair = REAL era-empty verbatim slices in the glue TU (self-contained init witness — no counter here) */
P9_LD(11, "ld:multi.load_confirm_tex")  P9_RL(11, "rl:multi.free_confirm_tex")
P9_LD(12, "ld:tex.logo_e")              P9_RL(12, "rl:logo.free_held")       /* gx REAL: gx_logo_driver.cpp:236,865 / :875 — L8-5 counter-backed */
P9_LD(13, "ld:tex.sonic")               P9_RL(13, "rl:tex.sonic_free")       /* gx REAL: :234 / :231 — L8-5 */
P9_LD(14, "ld:chat.init_heap")          P9_RL(14, "rl:chat.free_lines")
P9_LD(15, "ld:prate.register")          P9_RL(15, "rl:prate.free")
P9_LD(16, "ld:snapshot.load_buffers")   P9_RL(16, "rl:snapshot.free_buffers")
P9_LD(17, "ld:kbd.reset_b")             P9_RL(17, "rl:kbd.reset_a")
P9_LD(18, "ld:win.reset_windows")       P9_RL(18, "rl:win.free_all")         /* GVPL bank watch (ROSTER §6.4) */
P9_LD(19, "ld:lobby.set_ending_cb")     P9_RL(19, "rl:lobby.free_ending_cb")
P9_LD(20, "ld:kbd.load_resources")      P9_RL(20, "rl:kbd.free_resources")   /* era bodies EMPTY (ROSTER §2 row 21) */
P9_LD(21, "ld:quest.alloc_buffer")      P9_RL(21, "rl:chrsel.free_singleton2") /* quest-VM trap watch (ROSTER §6.4) */
P9_LD(22, "ld:drawline.load")           P9_RL(22, "rl:drawline.free")
/* lobby table rows 0..6 -> pair indices 23..29 */
/* H3b [T2] — §9.1 CORRECTED body (replaces P9_LD(23,...) instantiation; FIX rows 3/5/7/8/9). */
P9_RL(23, "rl:lobby.destroy_global")   /* release half STAYS counted (census T2 = load leg) */
void p9_slot_ld_23(void) { g9_ld[23]++; g9_slot_calls[23]++; g9_note("ld:lobby.init_title_scene");
                           initialize_lobby_title_scene(); }
static u64 t2_fnv1a64(const u8 *d, unsigned long n) {   /* local clone of p2an grammar; no cross-TU dep */
    u64 h = 0xcbf29ce484222325ull;
    for (unsigned long i = 0; i < n; i++) { h ^= d[i]; h *= 0x100000001b3ull; }
    return h;
}
/* era :91-94 inner-table carriers (silent) — era-named defs for the emitted glue table: */
void load_title_menu_resources(void)  { g9_t2_row_fire[0]++; } void free_title_menu_resources(void) {}
void clear_lobby_global_flags(void)   { g9_t2_row_fire[1]++; } void free_lobby_global_flags(void) {}
void load_title_texture_resources(void) {}                     /* row 2 = era EMPTY load/free_title_texture_resources
                                                                  (TitleTextures.cpp:55-56) — VERBATIM no-ops */
void free_title_texture_resources(void) {}
void load_title_background_resources(void) { g9_t2_row_fire[3]++; } void free_title_background_resources(void) {}
/* T2 counted-stub riders (§3.2): */
void update_menu_cursor(void) { g9_t2_inner[1]++; }            /* tip bare-call; F7 REAL impl stays f7_lobby_update_menu_cursor */
void TLobby::reset_counter(void) { g9_t2_inner[6]++; }
void set_current_floor_area(s32) { g9_t2_inner[7]++; }

extern "C" s32 pso_bringup_run_prs(u8 *out, u8 *in, s32 cap); /* landed host prs decoder —
    host/bringup/prs_support.cpp:7 (needle `s32 pso_bringup_run_prs`, count 1 @HEAD); rc = output
    byte count, -1 = era error (prs.cpp tail `return size;` / `return -1;` @pin) */

s32 load_streamed_prs_texture(const char *name, NJS_TEXLIST *texlist) {
    g9_t2_inner[4]++;
    const char *env = getenv("GX_TITLE_GVM");
    if (!env) { g9_t2_prs_rc = 0; return 0; }                 /* row 1 AGREE — era :42-44 absent */
    FILE *f = fopen(env, "rb");
    if (!f) { fprintf(stderr, "trial: GX_TITLE_GVM set but unreadable\n"); exit(2); }  /* row 2 */
    fseek(f, 0, SEEK_END); unsigned long n = (unsigned long)ftell(f); fseek(f, 0, SEEK_SET);
    if (n < 0x3C || n > 0x100000) {                           /* §9-F3 row 3 FIX: cap 0x200000→0x100000
        * (era budget — supply §1: decompressed size budget 0x100000; a staged Title_eng.gvm
        * bigger than 1 MiB contradicts era law and must be flagged, not absorbed;
        * pin TObjPlayer_8023E480.cpp:46 / tip PrsTextureLoad.cpp:46 `buf = alloc(0x100000);`).
        * n<0x3C floor KEPT (landplan row 3: header+1 record). */
        fprintf(stderr, "trial: GX_TITLE_GVM bad size\n"); fclose(f); exit(2); }
    u8 *b = (u8 *)malloc(n);                                  /* supply-side malloc, never the era cache heap */
    if (!b || fread(b, 1, n, f) != n) { fprintf(stderr, "trial: GX_TITLE_GVM short read\n"); free(b); fclose(f); exit(2); }  /* row 4 */
    fclose(f);
    if (memcmp(b, "GVMH", 4)) {                               /* §9-F5 row 5 FIX: PRS magic-sniff branch —
        * supply §5: GVMH at 0 -> parse directly; else PRS stream -> decompress via landed host
        * prs decoder first (era-wrapper equivalence); rc=2 only if PRS decode also fails */
        u8 *d = (u8 *)malloc(0x100000);                       /* era budget; wrapper (void)cap = era
            * trust regime (prs_support.cpp:8-9) — host flags, never absorbs */
        s32 dn = d ? pso_bringup_run_prs(d, b, 0x100000) : -1;
        free(b);
        if (dn <= 0 || (unsigned long)dn > 0x100000 || memcmp(d, "GVMH", 4)) {
            fprintf(stderr, "trial: GX_TITLE_GVM neither GVMH nor PRS-decodable to GVMH\n"); free(d); exit(2); }
        b = d; n = (unsigned long)dn;
    }
    const char *bn = strrchr(env, '/'); bn = bn ? bn + 1 : env;   /* path never printed */
    const int synth = (strncmp(bn, "Title_eng.", 10) != 0);       /* §9-F8 row 8 FIX: era-named basename =
        * genuine; else explicit opt-in REQUIRED — absent => synthetic path refuses (no silent fallback) */
    if (synth && !getenv("GX_TITLE_SYNTHETIC")) {
        fprintf(stderr, "trial: non-era-named supply and GX_TITLE_SYNTHETIC unset — refuse\n"); free(b); exit(2); }
    unsigned long hdr = b[4] | (b[5] << 8) | (b[6] << 16) | ((unsigned long)b[7] << 24);
    unsigned flags = (b[8] << 8) | b[9], count = (b[10] << 8) | b[11];
    unsigned long off = hdr + 8; unsigned bound = 0;
    for (unsigned k = 0; k < count; k++) {                    /* row 6 AGREE — landed walk clone (frames_walk_gvm :257) */
        const u8 *de = b + 0xC + (size_t)0x26 * k;
        char nm[0x1D]; memcpy(nm, de + 2, 0x1C); nm[0x1C] = 0;
        unsigned fmt = (de[0x1E] << 8) | de[0x1F];
        /* era bind law — middleware/ginja/src/TextureLoad.c @pin
         * 1c467e8cf6f17d6f41cefca6f7f2656e34831855: replace_gvm_texture_directory
         * reads the record's BE-u16 image ordinal (:325) and stamps attr low-16
         * (:326); load_gvm_texture_archive binds chunk i to the entry whose
         * attr low-16 == i (:422-427). GVRT names are directory labels — copied
         * (:328-334), never compared. BRANCH-C positional re-clone (E230 C4 /
         * E278 AMENDMENT): name recorded-not-compared. */
        unsigned ord = (de[0] << 8) | de[1];                 /* era :325 image ordinal (BE-u16; harness BE convention mirrors the :210 fmt read) */
        texlist->textures[k].attr = (texlist->textures[k].attr & 0xFFFF0000u) | ord;  /* era :326 stamp */
        unsigned t = 0;
        while (t < texlist->nbTexture && (texlist->textures[t].attr & 0xFFFFu) != ord) t++;  /* era :422-427 */
        if (t < texlist->nbTexture) { g9_title_fmt[t] = fmt; bound++; }
        if (off + 0x10 > n || memcmp(b + off, "GVRT", 4)) {   /* landed law clone (frames_walk_gvm :269-271): chunk
            * header = GVRT magic + size word AT off+4; size word at off read the magic = garbage (presheet
            §9.1 walk-line correction at seat, same regime as §9-F3/5/7/8/9) */
            fprintf(stderr, "trial: GX_TITLE_GVM chunk-stream desync at 0x%lX\n", off); free(b); exit(2); }
        off += (unsigned long)(b[off+4] | (b[off+5] << 8) | (b[off+6] << 16) | ((unsigned long)b[off+7] << 24)) + 8;
    }
    const unsigned expected = count < 21u ? count : 21u;      /* §9-F7 row 7 FIX — §9.4: real->21, synth->1 */
    if (bound != expected || (!synth && bound != 21u)) {      /* real->21 else stop-6 fail-loud; synth->1 + banner */
        fprintf(stderr, "trial: G4 fail — bound %u expected %u\n", bound, expected); free(b); exit(2); }
    uint64_t hf = t2_fnv1a64(b, n);
    if (synth) printf("  SYNTHETIC title supply — NOT era art\n");   /* §9-F9 row 9: supply §4 VERBATIM */
    printf("  T2-S1 supply receipt:%s archive %lu bytes fnv1a64 = 0x%016llX (path withheld; bytes never committed)\n",
           synth ? " [SYNTHETIC]" : "", n, (unsigned long long)hf);
    printf("  T2-S2 walk receipt:%s hdr 0x%lX flags 0x%04X count %u, bound-by-name %u/%u (expected %u), walk end 0x%lX%s\n",
           synth ? " [SYNTHETIC]" : "", hdr, flags, count, bound, (unsigned)texlist->nbTexture, expected, off,
           off == n ? " == file end" : " != FILE END");
    g9_title_bound = bound; g9_t2_prs_rc = 1; free(b); return 1;
}
P9_LD(24, "ld:tex.midashi")              P9_RL(24, "rl:tex.midashi_free")
P9_LD(25, "ld:tex.player_tex")           P9_RL(25, "rl:tex.player_tex_free")
P9_LD(26, "ld:tex.select_gamen")         P9_RL(26, "rl:tex.select_gamen_free")
P9_LD(27, "ld:tex.select_cursor")        P9_RL(27, "rl:tex.select_cursor_free")
P9_LD(28, "ld:tex.chr_sel_slot")         P9_RL(28, "rl:tex.chr_sel_slot_free")
P9_LD(29, "ld:lobby.update_cursor")      P9_RL(29, "rl:lobby.free_global")

/* ---- light carrier storage (era .data homes TObjLight_80133568.h:59/:61; the
 * verbatim S10 body reads &default_scene_light_config by ADDRESS only and WRITES
 * scene_light_state.direction.x/y/z — REAL stores asserted against harness
 * lookup constants, args 0x1555/0x9000 are the era truth) ---- */
LightEntry default_scene_light_config, scene_light_state;

/* ---- S10 prelude legs (defs for the counted externs; every one notes an
 * "i:" tag so the golden walk can assert the VERBATIM body's call order) ---- */
void set_screen_size(f32 w, f32 h) { (void)w; (void)h; g9_init_leg_calls[0]++; g9_note("i:screen-size"); }
void set_copy_clear_color_argb(u32 argb, s32 a, s32 b) { (void)argb; (void)a; (void)b; g9_init_leg_calls[1]++; g9_note("i:clear-color"); }
void reset_controller_input_state(void) { g9_init_leg_calls[2]++; g9_note("i:reset-ctrl"); }
void clear_resource_load_tasks(void) { g9_init_leg_calls[3]++; g9_note("i:clear-resload"); }
void apply_phase_keyboard_mode(void) { g9_init_leg_calls[5]++; g9_note("i:kbd-mode"); }
s32 is_area_transfer_pending(void) { return g9_area_pending; }   /* era-zero default host state (rung-5 pending==0 guard precedent) */
void play_area_music(char *name) { (void)name; g9_bgm_calls++; } /* audio-dark counted (never selected in-span — asserted) */

void reset_keyboard_state() { g9_init_leg_calls[4]++; g9_note("i:kbd-reset"); }
void TLobby::clear_callback_and_reset_keyboard() { g9_init_leg_calls[6]++; g9_note("i:kbd-clear"); }
void invoke_callback() { g9_note("i:kbd-invoke"); }      /* S10 abort branch only (pending!=0 canary) */
int init_sound_mode() { g9_tail_calls[3]++; g9_note("t:sound-mode"); return 0; }  /* S15 tail — O1: must stay 0 */

void init_menu_scene_lights(LightEntry *cfg, s32 n) { (void)cfg; g9_light_n = n; g9_note("i:lights"); }
f32 sin_table_lookup(s32 angle) { g9_sin_arg = angle; g9_note("i:sin"); return 0.25f; }   /* table DATA = math lane; ARG is the era truth checked by the test */
f32 cos_table_lookup(s32 angle) { g9_cos_arg = angle; g9_note("i:cos"); return 0.75f; }
void TParticleCtrl::init_heap(u32 size) { g9_particle_heap = (int)size; g9_init_leg_calls[7]++; g9_note("i:part-heap"); }
void create_quad_sprites(void) { /* W3 (v7b): free @8369a016f — era TParticleCtrl.h:89 */ g9_quad_sprites++; g9_init_leg_calls[8]++; g9_note("i:quad"); }
TCameraCtrl::TCameraCtrl(TObject *parent) { g9_cam_ctor++; g9_cam_parent_is_tl_camera = (parent == tl_camera); g9_note("i:cam-ctor"); }  /* (d) lane-J counted; parent arg is era truth */
void TCameraCtrl::select_active_controller(s32 mode) { g9_cam_mode = mode; g9_note("i:cam-mode"); }  /* distinct from rung-5 activate_camera_mode (era names differ) — mode 9 pin */
TWindowCtrlMain::TWindowCtrlMain() { g9_winmain_ctor++; p9_winctrl_stamp(); g9_note("i:winmain"); }  /* HG3-284 flip: era ctor root-chain law TWindowCtrlMain.cpp:424-448 (obj_heap mints :429/:432/:437); no extra notes — the HG3.276a order vector is strict */

/* ---- S12/S13/S14 shells ---- */
void TObject::queue_destruction() { g9_queued_destroy_calls++; g9_note("x:queue-destroy"); }
TAdAgreementBaseGC::TAdAgreementBaseGC(TObject *parent) { (void)parent; g9_note("x:agree-base-ctor"); }
TAdScrollWinGC::TAdScrollWinGC(TAdTrialAgreementGC *owner, s32 a, s32 b) { (void)owner; g9_scroll_ctor++; g9_scroll_args[0] = a; g9_scroll_args[1] = b; g9_note("x:scroll-shell"); m_window = p9_scroll_window_stamp(&m_window, a, (const char *)(long)b); g9_note("x:scroll-mint"); }  /* HG3-284 flip: counted shell -> live-handle stamp (era ctor :27-61 store law, §9 census mints, write-once gate; method twins 285-289 stay counted) */
TAdTimeSetGC::TAdTimeSetGC(TObject *parent) { g9_timeset_ctor++; g9_timeset_parent_is_tl_01 = (parent == tl_01); g9_note("x:timeset-ctor"); }
void TAdTimeSetGC::change_state(s32 new_state) { g9_change_state_calls++; g9_change_state_last = new_state; g9_note("x:change-state"); }
void TAdTimeSetGC::load_scene_resources() { g9_note("x:timeset-load-w"); }
void TAdTimeSetGC::free_scene_resources() { g9_note("x:timeset-free-w"); }
/* [T3 H8] shell ctor DELETED — body now REAL VERBATIM slice in glue TU (era TTitleScene.cpp:321-367); witness flags retired (§2.4) */
void TAdSinglePlyChrSelectGC::run_save_load_sequence() { g9_runsls_calls++; }
void noop() { g9_noop_calls++; }  /* S13: era free noop (TCharSaveSequence.cpp:78); S14 member decl dropped — def converts in place beside the chrsel stub block */
void TAdMultiChgGameModeGC::apply_bgm_col_ctrl(const char *name) { g9_bgm_title_adx = name && !strcmp(name, "title.adx"); g9_bgm_calls++; g9_note("x:bgm"); }   /* [T3 H10] arg-capture upgrade — counter+note unchanged (string.h :24) */
/* [T3 §3.2] S16 counted legs (census T3 rejections) — BEFORE TLanguage::set_language: */
void TAdMultiPlyChrSelectGC::reset_slot_selections() { g9_note("x:chr-sel-reset"); }   /* COUNTED — TAdChrSelPlyPlateGC.cpp:204-212 (arrays + reset_slot_selection_table chain): chr-select lane */
void TObjEneDolmOlm::reset_count() { g9_note("x:ene-reset"); }                          /* COUNTED — lbl_805D69E8 def not in-file (extern TObjEneDolmOlm.cpp:73): enemy lane */
s32 CameraViewParams::begin_override() {                                                /* COUNTED — era :992-999 reads view_state.flags 0x400 + apply(): render-adjacent, first-window §4 */
    g9_view[0]=screen.projection.center_x; g9_view[1]=screen.projection.center_y;
    g9_view[2]=screen.viewport_width; g9_view[3]=screen.viewport_height;
    g9_view[4]=scissor.x0; g9_view[5]=scissor.y0; g9_view[6]=scissor.x1; g9_view[7]=scissor.y1;
    g9_view[8]=view_scale[0]; g9_view[9]=view_scale[1]; g9_view_n++; g9_note("x:title-view"); return 1; }
TParticleCtrl *create_particle_controller(const Vec *pos, s32 id, s32 use_self) {       /* COUNTED — entry-table supply (particle_global_entry_table) not landed; era fallthrough shape returns 0 (TParticleCtrl.cpp:52) */
    (void)use_self; if (g9_part_n < 3) g9_part_ids[g9_part_n] = id; g9_part_n++; g9_part_pos_z = pos->z; g9_note("x:part-ctrl"); return NULL; }
TScreenFadeIn::TScreenFadeIn(TObject *parent, void (*callback)(TObject *)) { (void)parent; g9_fade_parent = (void *)tl_fade; g9_fade_cb = (void *)callback; g9_note("x:title-fadein"); }  /* COUNTED (era :85 ignores parent, lives under tl_fade) */
void destroy_download_server(TObject *fade) { (void)fade; }                             /* SILENT — E5(c) free-fn @tip :222; address taken at ctor :365 leg; era body = T5/later */
TItemReverseTechCtrl *TItemReverseTechCtrl::create(TObject *parent) { (void)parent; g9_note("x:title-irtc"); return NULL; }  /* COUNTED — class-(c) ctor chain */
s32 TLanguage::set_language(s8 lang) { g9_tail_calls[0]++; g9_note("t:language"); return f7_tl_set_language(lang); }   /* P2-FONT-F7 flip (prelude :118 row): stub -> REAL TLanguage.cpp:170-190 chain (idempotence early-return law live; the 281c canary arms language==current => era-true 0; O1 NULL-payload boot never reaches the tail) */
void update_music_stream_gain(s32 user) { g9_tail_calls[1]++; g9_note("t:gain"); }
void set_cue_stream_user_gain(s32 gain) { g9_tail_calls[2]++; g9_note("t:cue-gain"); }

/* ---- memcard probe chain: era-zero no-card shape (boot-spine §4 skipped;
 * docs/p2-memcard-1.md §2 proves the trial screen IS the no-card branch) ---- */
s32 TAdPlayerLoadGC::probe_card_slot(saddr chan) { (void)chan; g9_probe_slot++; g9_note("p:slot"); return 0; }
s32 TAdPlayerLoadGC::probe_and_check_card(saddr chan) { (void)chan; g9_probe_and_check++; g9_note("p:and-check"); return 0; }
s32 TAdPlayerLoadGC::check_memcard_status(s32 chan) { (void)chan; g9_check_status++; g9_note("p:status"); return 0; }
s32 TAdPlayerLoadGC::find_card_file(saddr chan, const char *name) { (void)chan; (void)name; g9_find_file++; g9_note("p:find"); return 0; }
s32 poll_memcard_result(s32 chan) { (void)chan; g9_poll_memcard++; g9_note("p:poll"); return 0; }
