/* P2-HG3 HG3-284 — heap supply S1-S4 + trial-window handle stamp (BUILD SEAT).
 *
 * S2 thin-wraps: the FOUR era-shape defs the era binds in un-compilable foreign
 * TUs, re-expressed VERBATIM in shape per docs/p2-hg3-284prep-1.md §9 S2:
 *   mem_free / mem_alloc  <- @old src/pso/boss/darkfalz/TOBoss4Rock.cpp:8-13
 *                            (@new 8369a016f: pair DELETED tree-wide, home absent)
 *   ::operator new/delete <- @old src/pso/quest/TQuestListVM_8007EAF8.cpp:34-38
 *                            (@new: zero era defs — port S2 defs are sole carriers)
 * (new[]: @old inline memory.h:12; @new memory.h:8-9 decl-only, zero era defs —
 *  no new[] ref in any TU of the linked sets; probe nm screen asserts closure).
 * Roster grade (c) — "crosses an allocator seam" (docs/p2-bringup5-roster-1.md:11-13).
 *
 * S3: obj_heap/alt_heap are DEFINED by the era THeap.cpp VERBATIM compile
 * (:7-8); spawn per the init_main_task law (TObject.cpp:250-251: new THeap
 * (0x7a000,16) / new THeap(0x17000,16) — the pool itself xmalloc-sourced,
 * THeap.cpp:84/:106-107; the pools are NOT fixed-address — the W-POOL anchor
 * (crt0.c:42-43) is tag-space SHAPE only, prep §9 S3 "do not conflate").
 *
 * S4: boot order — init_system_heap_and_global_allocator over the sys-heap
 * carve BEFORE any mint (era SystemBootInit.cpp:275 call shape; constants +
 * call = committed precedent ladder3_test.cpp:210-211/:228), so every handle
 * the 284 stamp mints lives in an era pool and enters the W-POOL regime
 * legally (prep §9 S4).
 *
 * LP64 width deviations (disclosed, precedent osalloc_era.c V1): the era ILP32
 * payloads are minted at era byte sizes where the payload is pointer-free
 * (handle block 0x98, lines 0xF0, scrollbar 0xC host-exact 2xf32+s32); the
 * pointer tables ride host width (items, guest 0x78) and the 30 entries ride
 * host carrier width (era 0x2C, WindowTextEntry.h:36) — equal-stride, count-
 * pinned witnesses.
 */
#include "ladder9_trial_prelude.h"
#include "pso_bringup.h"
#include "pso/system/memory.h"     /* era decls: xmalloc/xfree + memory.h:12 new[] law */
#include "pso/system/AllocatorCallbacks.h"  /* global_allocator decl (memory.cpp:8 home) */
#include "pso/system/THeap.h"      /* era THeap twin (verbatim compile, bringup.mk theap_era.o) */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/* ---- S2: the four era-shape thin defs (verbatim bodies at the cites) ---- */
/* H1 (v8): PORT-LOCAL extern "C" linkage carrier — era @8369a016f deleted
 * mem_alloc/mem_free tree-wide (0 hits include/+src/; @old carrier
 * memory.h:6-9 extern "C" @6b38b53837 gone; @new memory.h:13-15 keeps only
 * safe_free/xfree/xmalloc; body home TOBoss4Rock.cpp absent). Refs binding
 * _mem_alloc: hg3_walk_seam.cpp:62 / hg3_trial_seam.cpp:53 (BUILD EVENT 3).
 * Def bodies byte-unchanged; xmalloc/xfree defs era @new memory.cpp:34/:45
 * via memory.o. operator new/delete below STAY C++ (never extern "C"). */
extern "C" {
void mem_free(void *allocation) {
    if (allocation != NULL) {
        xfree(allocation);
    }
}                                                        /* @old TOBoss4Rock.cpp:8-11 */
void *mem_alloc(u32 bytes) { return xmalloc(bytes); }    /* @old TOBoss4Rock.cpp:13 */
    }
void operator delete(void *p) {                          /* TQuestListVM_8007EAF8.cpp:34-36 */
    xfree(p);
}
void *operator new(size_t size) { return xmalloc(size); } /* :38 */

/* ---- era data twin defs (zero-def grammar, ladder7_seam.cpp:26-33 precedent;
 * prep §1 message-log row: "Host work: era-def twin chat_log_lines[30]") ---- */
char *chat_log_lines[30];                                /* TWindowMessageLog.cpp:31 */
void *scroll_win_texture_handle;                         /* TAdScrollWinGC.cpp:22 (.sbss era-zero) */

/* ---- witnesses (externs: ladder9_trial_prelude.h) ---- */
int g9_stamp_sys_mints, g9_stamp_objheap_mints, g9_stamp_loud_fires, g9_canary_plant_null;
int g9_stamp_alloc_bytes, g9_stamp_append_lines, g9_stamp_chat_appends;
int g9_stamp_trio[3], g9_stamp_reveal_fires, g9_stamp_clamp_fires;
int g9_stamp_texlist_get_calls, g9_stamp_delay_base, g9_stamp_text_group, g9_stamp_text_id0;
int g9_winctrl_task_root_mint, g9_winctrl_instance_mint, g9_winctrl_viewport_mints, g9_winctrl_ctrl_mints;
void *g9_stamp_handle_block;
void *g9_stamp_items;
void *g9_stamp_entry_handles[30];
void *g9_stamp_lines;
void *g9_stamp_scrollbar;
void *g9_winctrl_task_root, *g9_winctrl_instance, *g9_winctrl_viewport_roots[6];
f32 g9_stamp_marker_uv[4];

/* sys-heap carve span (S4 constants = ladder3_test.cpp:210-211 precedent) */
#define HGS_SYSHEAP_START_OFF 0x1000000u
#define HGS_SYSHEAP_SIZE      0x00600000

static void hgs_loud(const char *what) {                  /* LB-3 grammar (hg3_trial_seam l9_fatal) */
    g9_stamp_loud_fires++;
    extern void (*g8_flush_hook)(void);
    if (g8_flush_hook) g8_flush_hook();
    fprintf(stderr, "HG3-284 FATAL: %s — live-handle/write-once law violated (LB-3)\n", what);
    exit(9);
}

/* ---- S4 + S3: era-boot-order supply install (test runs this FIRST) ---- */
int p9_heap_supply_boot(void) {
    if (pso_bringup_install() != 0) return 1;             /* arena (hg3 binary never installed one) */
    OSInit();                                             /* mini OSInit (osinit.c:25-43, era SystemBootInit.cpp:271-275 shape) */
    init_system_heap_and_global_allocator(pso_arena_base + HGS_SYSHEAP_START_OFF, (s32)HGS_SYSHEAP_SIZE);  /* :275 call shape; ladder3 precedent */
    if (!global_allocator) return 2;
    obj_heap = new THeap(0x7a000, 16);                    /* TMainTask::init_main_task TObject.cpp:250 */
    alt_heap = new THeap(0x17000, 16);                    /* :251 */
    return (obj_heap && alt_heap && obj_heap->heap_nodes && alt_heap->heap_nodes) ? 0 : 3;
}

/* ---- 284: TWindowCtrlMain root-chain stamp (flip of seam :137 / prelude :100-102).
 * Era ctor law TWindowCtrlMain.cpp:424-448: window_task_root = new TObject(NULL) :429,
 * instance = new TObject(window_task_root) :432, 6x viewport window_root =
 * new TObject(window_task_root) :437 — TObject::operator new -> obj_heap->heap_alloc
 * (TObject.cpp:221-223). COUNTERS ONLY (no g9_note: the HG3.276a init order vector
 * is strict — the stamp rides inside the counted i:winmain leg). Screen/Sub/ClipOut
 * controllers :440/:443/:446 stay (c)-class COUNTED mint witnesses (row twins
 * 285-289 still stubbed — recorded, never faked). ---- */
static void *hgs_obj_new(const char *name) {
    void *o = obj_heap->heap_alloc(sizeof(TObject));
    g9_stamp_objheap_mints++;
    if (!o) hgs_loud("TObject root mint under obj_heap (TObject.cpp:221-223 chain)");
    memset(o, 0, sizeof(TObject));
    static_cast<TObject *>(o)->m_name = name;
    return o;
}
void p9_winctrl_stamp(void) {
    g9_winctrl_task_root = hgs_obj_new("window task root");   g9_winctrl_task_root_mint++;
    g9_winctrl_instance = hgs_obj_new("TWindowCtrl");         g9_winctrl_instance_mint++;
    for (int i = 0; i < 6; i++) {
        g9_winctrl_viewport_roots[i] = hgs_obj_new("viewport window root");
        g9_winctrl_viewport_mints++;
    }
    g9_winctrl_ctrl_mints = 3;   /* Screen/Sub/ClipOut COUNTED (era ctor :440-446; controllers = (c) family, next rung) */
}

/* ---- live-handle gate: stamp target must be NULL (write-once, era ctor :35
 * m_window=NULL precedes the :41 mint store) and the minted handle must be
 * LIVE inside the obj_heap pool. Planted NULL-handle stamps and second writes
 * trip LOUD (canary (a)). ---- */
void p9_live_handle_gate(int slot_was_null, void *h) {
    if (!slot_was_null) hgs_loud("write-once: handle slot already live");
    u8 *pool = (u8 *)obj_heap->heap_nodes;
    if (h == NULL || (u8 *)h < pool || (u8 *)h >= pool + 0x7a000) hgs_loud("live-handle: mint not live inside obj_heap pool");
}

/* ---- get_localized_text_entry era-shape accessor (home TLobby_80132ED0.cpp:22-24
 * = text_language_group_table[group][id]; the era .data table is font/language-lane
 * supply — host returns a stable interned string and WITNESSES the (group,id) read;
 * counted, prep §1 disc row: content supply "belongs to F-gate legs, not 284"). ---- */
const char *p9_get_localized_text_entry(s32 group, s32 id) {
    static char buf[16][24];
    if (!g9_stamp_text_group) { g9_stamp_text_group = group; g9_stamp_text_id0 = id; }
    snprintf(buf[id & 15], sizeof buf[0], "g%02X:%02X", (unsigned)group, (unsigned)id);
    return buf[id & 15];
}
/* has_network_adapter: (c) counted era-zero (offline trial; mode 1 arm never calls it). */
s32 has_network_adapter(s32 a) { (void)a; return 0; }
/* get_player_tex_texture_list: home TAdMultiPlyChrSelectGC_802C6F88.cpp:25 — returns the
 * era .data ptr; the texture lane never loads it on this seat => era-zero NULL store. */
void *get_player_tex_texture_list(void) { g9_stamp_texlist_get_calls++; return NULL; }

/* ---- VERBATIM era slice: TAdScrollWinGC::get_scroll_delay_for_mode
 * (src/pso/ui/frontend/TAdScrollWinGC.cpp:112-130; m_mode rides as arg, mode 1 =>
 * r = 0xA :123 — prep §1). Body copied line-for-line. ---- */
static s32 p9_get_scroll_delay_for_mode(s32 m_mode) {
    s32 r = 0;
    switch (m_mode) {
    case 0:
        if (has_network_adapter(4) != 0) {
            r = 0x14;
        } else {
            r = 0;
        }
        break;
    case 1:
        r = 0xA;
        break;
    case 2:
        r = -1;
        break;
    }
    return r;
}

/* ---- VERBATIM era slice: TWindowMessageLog::load_chat_history
 * (src/pso/ui/window/TWindowMessageLog.cpp:33-42). Offline trial boot => all 30
 * slots NULL => pinned observable: zero append-fires + complete_reveal x1 +
 * clamp_scroll_offset x1 (prep §1 [O->RESOLVED] row). ---- */
static void p9_load_chat_history(void) {
    s32 i;
    for (i = 0; i < 30; i++) {
        if (chat_log_lines[i] != 0) {
            g9_stamp_chat_appends++;                      /* append_line(chat_log_lines[i]) — (a)-grade twin */
            g9_stamp_append_lines++;
        }
    }
    g9_stamp_reveal_fires++;                              /* complete_reveal() :40 */
    g9_stamp_clamp_fires++;                               /* this->clamp_scroll_offset() :41 */
}

/* WindowTextEntry host carrier: era member set (TWindowLayoutRect.h:16-21 +
 * WindowTextEntry.h:14-18) at LP64 widths; era size assert 0x2C (WindowTextEntry.h:36). */
struct HgsTextEntry { f32 x, y, width, height, depth, reveal_pos, reveal_step; char *text; s32 color; u32 flags; };
/* WindowScrollBar era shape (WindowScrollBar.h:12-21 plain struct, LAYOUT_ASSERTs
 * size 0xC / extent@0 / frame@8): 2xf32+s32 is 12 bytes host-EXACT — pointer-free. */
struct HgsScrollBar { f32 x, y; s32 frame; };

/* ---- THE 284 handle stamp: TAdScrollWinGC ctor store law
 * (src/pso/ui/frontend/TAdScrollWinGC.cpp:27-61) over the §9 census mints.
 * Surface per measured sizes: ONE TWindowMessageLog obj_heap node 0x98
 * (TWindowMessageLog.h:33), items [30 ptrs] (WindowLayoutEntries.cpp:100),
 * 30 x ::operator new entries (:126 case-3, rec RESET every row :104 — cols=1),
 * lines mem_alloc(0xF0) (TWindowMessage.cpp:340, 30 x {s32,s32} — era-size exact),
 * WindowScrollBar ::operator new (TWindowMessageLog.cpp:311). ---- */
TWindowMessageLog *p9_scroll_window_stamp(TWindowMessageLog **slot, s32 mode, const char *text) {
    /* era ctor store order :33-:41 */
    scroll_win_texture_handle = get_player_tex_texture_list();       /* :33 handle store (era-zero offline) */
    int m_alpha = 0, m_state = 0, m_close_timer = 0; (void)m_alpha; (void)m_state; (void)m_close_timer;  /* :34/:38/:39 zero stores; :36 m_mode = mode / :37 pad_48 = 0 ride the block */
    s32 base = p9_get_scroll_delay_for_mode(mode);                   /* :40 */
    g9_stamp_delay_base = base;
    int slot_was_null = (*slot == NULL);                             /* :35 m_window = NULL precedes the :41 store */
    void *h = g9_canary_plant_null ? NULL : obj_heap->heap_alloc(0x98);   /* :41 -> create_message_log_window TWindowMessageLog.cpp:269 new */
    g9_stamp_objheap_mints += (h != NULL) ? 1 : 0;
    p9_live_handle_gate(slot_was_null, h);                           /* write-once + live-handle gate (canary (a)) */
    memset(h, 0, 0x98);                                              /* base-ctor zero-init regime; 285 float state era-zero (TWindowAddition.h:24 0x68 / derived 0x84/0x94 ride the block) */
    g9_stamp_handle_block = h;                                       /* m_name = TWindowMessageLog::class_name :306 (witnessed by block liveness) */
    g9_stamp_alloc_bytes = 0;
    /* set_message_window_size(size, 0x1E) :268 => rows 0x1E, cols 1 => count 30 (WindowLayoutEntries.cpp:93-94) */
    g9_stamp_items = mem_alloc(30 * sizeof(void *));                 /* :100 (era 0x78 ILP32; LP64 deviation disclosed) */
    g9_stamp_sys_mints++; g9_stamp_alloc_bytes += (int)(30 * sizeof(void *));
    memset(g9_stamp_items, 0, 30 * sizeof(void *));
    for (int i = 0; i < 30; i++) {                                   /* :126 case 3 x30 identical records (§1 rows-loop law) */
        g9_stamp_entry_handles[i] = ::operator new(sizeof(HgsTextEntry));
        memset(g9_stamp_entry_handles[i], 0, sizeof(HgsTextEntry));
        static_cast<void **>(g9_stamp_items)[i] = g9_stamp_entry_handles[i];
        g9_stamp_sys_mints++;
    }
    g9_stamp_lines = mem_alloc(0xF0);                                /* TWindowMessage.cpp:340 — era-size exact */
    g9_stamp_sys_mints++; g9_stamp_alloc_bytes += 0xF0;
    memset(g9_stamp_lines, 0, 0xF0);                                 /* per-line flags/timer zero :342-345 */
    g9_stamp_scrollbar = ::operator new(sizeof(HgsScrollBar));       /* TWindowMessageLog.cpp:311 — era 0xC host-exact */
    static_cast<HgsScrollBar *>(g9_stamp_scrollbar)->x = 0.0f;
    static_cast<HgsScrollBar *>(g9_stamp_scrollbar)->y = 0.0f;
    static_cast<HgsScrollBar *>(g9_stamp_scrollbar)->frame = 0;
    g9_stamp_sys_mints++;
    p9_load_chat_history();                                          /* log ctor :314 — zero-append pinned observable */
    int mints_before = g9_stamp_sys_mints;
    int lines_before = g9_stamp_append_lines;
    if (mode == 0 || mode == 1) {                                    /* :42-48 switch case 0/1 arm :45-47 */
        for (int i = 0; i < 10; i++) {
            const char *t = p9_get_localized_text_entry(0x1A, base + i);
            HgsTextEntry *e = (HgsTextEntry *)g9_stamp_entry_handles[i];
            e->text = (char *)t;                                     /* set_text_entry_string(e,text,0) POINTER-STORE branch WindowTextEntry.cpp:157-158 (flags=1 => !2 => arg 0; text copy fires ONLY under 0x20 :151-153) */
            g9_stamp_append_lines++;
        }
    } else if (mode == 2 || mode == 3) {                             /* :49-52 */
        HgsTextEntry *e = (HgsTextEntry *)g9_stamp_entry_handles[0];
        e->text = (char *)text; g9_stamp_append_lines++;
    }
    if (g9_stamp_sys_mints != mints_before) hgs_loud("append path allocated (flags=1 pointer-store law, prep §1)");
    (void)lines_before;
    g9_stamp_trio[0]++;                                              /* :54 m_window->complete_reveal() — counted twin (walk pinned by chat-history observable) */
    g9_stamp_trio[1]++;                                              /* :55 update_scroll_position — 285-law twin COUNTED, not faked */
    g9_stamp_trio[2]++;                                              /* :56 reset_scroll — 285-law twin COUNTED (era body writes zeros the block already holds) */
    g9_stamp_marker_uv[0] = 0.71875f; g9_stamp_marker_uv[1] = 0.4765625f;   /* :57-60 marker UVs VERBATIM */
    g9_stamp_marker_uv[2] = 1.0f;    g9_stamp_marker_uv[3] = 0.5546875f;
    *slot = (TWindowMessageLog *)h;                                  /* :41 store — write-once gate already passed */
    return (TWindowMessageLog *)h;
}

/* ---- canary (c): teardown FLAG-STORE law (docs/p2-hg3-284prep-1.md §6
 * [O->RESOLVED WITH CORRECTION]: era queue_destruction = m_flags |= 0x0001
 * (QUEUE_DESTRUCTION TObject.h:29, inline def :124; twin TAdADXlogo.cpp:69;
 * symbols :733 size:0x10). impl 0 = era flag-store; impl 1 = the REFUTED
 * R7SEAMS ":F430 list-insert" characterization (links the object into a list
 * head WITHOUT setting the QUEUE bit — consumption is the run_tasks sweep
 * TObject.cpp:116-140, which reads the FLAG). Returns 1 iff the impl obeys
 * the pinned law. The counted seam def (hg3_trial_seam.cpp:140) is HG3-289's
 * row and is NOT flipped here; a planted list-insert MUST fail this gate. ---- */
int p9_teardown_flag_store_law(TObject *o, int impl) {
    static TObject *refuted_list_head;                 /* the ":F430" shape, planted */
    o->m_flags = 0; refuted_list_head = NULL;
    if (impl == 1) {
        o->m_prev = refuted_list_head; refuted_list_head = o;   /* list insert, no flag — refuted law */
    } else {
        o->m_flags |= 0x0001;                                   /* era law: TObject.h:124 */
    }
    return (o->m_flags & 0x0001) != 0;                          /* sweep-consumability = the bit */
}

/* ---- supply-leg probes the HG3-284 test section reads ---- */
int p9_chain_probe(void **a, void **b) {              /* xmalloc->global_allocator->sys_alloc->OSAllocFromHeap end-to-end */
    void *p = mem_alloc(0x20), *q = mem_alloc(0x20);
    int ok = p && q && p != q && ((uintptr_t)p & 0x1F) == 0 && ((uintptr_t)q & 0x1F) == 0
             && (u8 *)p >= pso_arena_base + HGS_SYSHEAP_START_OFF && (u8 *)p < pso_arena_base + HGS_SYSHEAP_START_OFF + HGS_SYSHEAP_SIZE
             && (u8 *)q >= pso_arena_base + HGS_SYSHEAP_START_OFF && (u8 *)q < pso_arena_base + HGS_SYSHEAP_START_OFF + HGS_SYSHEAP_SIZE;
    mem_free(p); mem_free(q);                          /* xfree->release->OSFreeToHeap free leg */
    *a = p; *b = q;
    return ok;
}
int p9_handle_in_obj_pool(void *p) {
    u8 *pool = (u8 *)obj_heap->heap_nodes;
    return p && (u8 *)p >= pool && (u8 *)p < pool + 0x7a000;
}
f32 p9_handle_f32(int off) { return *(f32 *)((u8 *)g9_stamp_handle_block + off); }
int p9_entry_count_live(void) { int n = 0; for (int i = 0; i < 30; i++) if (g9_stamp_entry_handles[i]) n++; return n; }
