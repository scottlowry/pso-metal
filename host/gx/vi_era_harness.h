/* pso-metal P2-AB — era-shape harness for the verbatim decomp slices.
 *
 * The generated slice TU (build/vi_branch/vi_era_slice.cpp, produced by
 * vi_slice_gen.py from pso-decomp @ 8369a016f, sha-pinned per range — v9
 * re-pin 426-7 VP1/VP2) contains REAL function bodies copied byte-verbatim:
 *   TLogo.cpp:37 (logo_class_name), :56 (is_logo_clear_flag_set),
 *   :123-131 (TLogo ctor), :135-197 (TLogo::run_task, state machine)
 *   TAdVIConfigGC.cpp:88 (logo_clear_flag = 1  — the W1 shipped-value fact),
 *   :178 (TAdVIConfigGC::disable_progressive_mode),
 *   :211-221 (TLogo::check_progressive_ready — the W1 contract gate)
 * The bodies are NOT edited; this header only supplies the minimal class/
 * symbol surface so they PARSE and LINK in a host TU set. Class shapes here
 * are declared-precision mirrors of the era headers (cited per member);
 * struct LAYOUT is host-irrelevant for control-flow proof and stays the
 * layout lane's job (compat/P2-T). Real era headers are not included because
 * their include-graph cost is exactly what P2-T triage is budgeting.
 */
#ifndef PSO_VI_ERA_HARNESS_H
#define PSO_VI_ERA_HARNESS_H

#include "types.h"        /* bringup shadow (same -I contract as gx_era.h) */
#include "gx_era.h"       /* era GX/VI decls incl. int VIGetDTVStatus(void) (:52) */
#include <cstddef>        /* NULL */

/* ---- era OSRtc progressive-mode pair ------------------------------------- *
 * libs/dolphin/include/dolphin/os/OSRtc.h:83-84 (u32 return/arg). Backed by
 * host/gx/gx_vi.c. */
extern "C" {
u32 OSGetProgressiveMode(void);
void OSSetProgressiveMode(u32 on);
}

/* ---- era controller surface (branch's second gate) — R-D RETIRED (BRINGUP7
 * step-2). The former paraphrase twin here declared `ControllerInputState` as
 * a 0x190-byte struct with controllers@0x0 — WRONG SHAPE vs the era 0x1B0
 * (sources/source_status first, contexts @0x20, keyboard @0x160,
 * LAYOUT_ASSERT ControllerInputState.h:43-49) — and owned a second
 * definition of controller_physical_port_bank (vi_branch_driver.c). Both are
 * GONE: the single era-shaped source is the host/input seat
 * (docs/p2-rd-input-1.md §3) — era headers through the pin-include regime,
 * sole def in input_state.cpp (zero-init bank = the same no-pad truth at
 * CORRECT offsets), and the era-idle answer of test_previous_buttons_packed
 * is now PRODUCED by the verbatim primitive (held_with_sticks==0 -> 0, the
 * audit-A3 "not pressed" result preserved) instead of stubbed. The generated
 * slice body is UNCHANGED (same era-name call, era-correct offsets now); the
 * forwarder lives in vi_branch_driver.c. vi_branch.mk adds the seat's
 * include regime + links $(INPUT_OBJS). */
#include "pso_input.h"
s32 test_previous_buttons_packed(ControllerInputContext *pad, s32 mask); /* VH1 (v9, stop-1 §3): era @8369a016f ControllerInput.h:52 — H4-class void* tightened (LB-6 decl matches def, def = VH2); type visible via :48 pso_input.h:14 → ControllerInputState.h:7 */

/* ---- era object tree (minimal shapes; ctor bodies count fires) ----------- */
struct TObject {
    TObject(TObject *parent);
    const char *m_name;      /* TLogo ctor sets m_name = logo_class_name */
};

struct TAdTrialModemChkGC { TAdTrialModemChkGC(TObject *parent); };
struct TAdSEGAlogo   { TAdSEGAlogo(TObject *parent);   void queue_destruction(); };
struct TAdSoniclogo  { TAdSoniclogo(TObject *parent);  void queue_destruction(); };
struct TAdADXlogo    { TAdADXlogo(TObject *parent);    void queue_destruction(); };

/* include/pso/ui/frontend/TAdVIConfigGC.h — disable_progressive_mode is
 * STATIC there (:21), which is what makes the unqualified-object call at
 * TAdVIConfigGC.cpp:228 valid era C++. The real ctor body belongs to the
 * dialog/fonts lane (W4); the harness ctor records the construction. */
struct TAdVIConfigGC {
    TAdVIConfigGC(TObject *parent);
    static void disable_progressive_mode();
    s32 is_answered();       /* VH3 (v9): era @new TAdVIConfigGC.h:18 member — re-pinned run_task :152 calls vi_config->is_answered(); harness precedent ladder3_harness.h:145 */
    u32 m_48;                /* @old TAdVIConfigGC.h:18; @new renamed twin :15 u32 answered (v9 re-pin) */
};

/* include/pso/ui/TLogo.h — check_progressive_ready is static (:26); fields
 * mirror :29-36 (u32 state; five object pointers). run_task is virtual in
 * the era class; non-virtual here is link-equivalent for direct calls. */
struct TLogo : TObject {
    TLogo(TObject *parent);
    static s32 check_progressive_ready();
    void run_task();
    u32 state;
    TAdVIConfigGC      *vi_config;
    TAdTrialModemChkGC *modem_check;
    TAdSEGAlogo        *sega_logo;
    TAdSoniclogo       *sonic_logo;
    TAdADXlogo         *adx_logo;
};

/* logo_clear_flag ships 1 (TAdVIConfigGC.cpp:87 — sliced verbatim; declared
 * bare-C++ like TAdVIConfigGC.h:30). is_logo_clear_flag_set is extern "C"
 * per TLogo.h:41-44 — the slice at TLogo.cpp:56 defines it verbatim. */
extern s32 logo_clear_flag;

/* Extern "C" helpers referenced by the era-@old run_task slice text — VH3d
 * (v9): after the @8369a016f re-pin the slice calls vi_config->is_answered()
 * (member, VH3); is_vi_config_answered keeps ZERO callers — link-silent
 * carrier kept (f7_language decl-only precedent; deleting at seat would be a
 * fresh discovery class = stop #34, refused). */
extern "C" {
s32 is_vi_config_answered(void *p);          /* @old TLogo.h:42 / TLogo.cpp:57 — zero callers @new */
int is_sega_logo_done(TAdSEGAlogo *logo);    /* TLogo.cpp:59                 */
int is_logo_exit_requested(TAdSoniclogo *l); /* TLogo.cpp:61 era decl        */
int is_adx_logo_done(TAdADXlogo *logo);      /* TLogo.h:41                   */
int has_network_adapter(int kind);           /* text_80145A94.cpp:169 (A4:
                                                state-2 path is retail-dead) */
void request_main_phase(int phase);          /* state-7 exit, out of scope   */
enum { MAIN_PHASE_TRIAL_AGREEMENT = 10 };    /* VH3c (v9): era @new MainPhase.h:23 = 10 — re-pinned run_task :194 names it (@old literal 0xA, same value) */
}

#endif /* PSO_VI_ERA_HARNESS_H */
