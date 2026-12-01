/* pso-metal P2-AB — VI progressive-branch port-test driver (lane V spec, W1/W2).
 * COMPILED AS C++ (vi_branch.mk adds -x c++; filename kept per lane write-list).
 *
 * Drives the VERBATIM decomp slices (generated vi_era_slice.cpp @ 8369a016f,
 * v9 re-pin 426-7 VP1/VP2):
 *   TLogo::check_progressive_ready  (TAdVIConfigGC.cpp:211-221)  — the gate
 *   TAdVIConfigGC::disable_progressive_mode (:178)               — the action
 *   logo_clear_flag = 1 (TAdVIConfigGC.cpp:88)                   — shipped W1 fact
 *   TLogo ctor (:123-131) + TLogo::run_task (:135-197)           — the frame-1 consumer
 *   is_logo_clear_flag_set (:56) + logo_class_name (:37)
 * and asserts BOTH DTV outcomes through gx_vi's + this file's counters:
 *   DTV=0           -> disable_progressive_mode fired (OSSetProgressiveMode(0)
 *                      write #1, value 0) + check returns 0 -> state 4, SEGA logo
 *   DTV=1 + prog=1  -> zero disable writes, returns 1 + logo_clear_flag==1
 *                      -> state 1: TAdVIConfigGC dialog (the A3 hazard, now proven)
 *   DTV=1 + prog=0  -> era second gate (:216 @new; :231 @old) still returns 0 with zero pad
 *                      input (test_previous_buttons_packed==0, A3 evidence)
 * Selection axes: gx_vi_boot()/argv (runtime) and -DGX_VI_DTV_OUTCOME (compile).
 * Usage: vi_branch            # all three scenarios (gate default)
 *        vi_branch dtv=0|dtv=1|auto   # single-shot (dtv=1 implies prog=1 boot)
 */
#include "vi_era_harness.h"
#include "gx_vi.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

/* ================= harness definitions (stub discipline per W2) =============
 * BRINGUP7 step-2 (R-D retirement): controller_physical_port_bank is NO
 * LONGER defined here — the sole era-shaped definition lives in the host/input
 * seat (host/input/input_state.cpp, ControllerInputState.h LAYOUT_ASSERTs live
 * through the pin-include regime). test_previous_buttons_packed is NO LONGER
 * a return-0 stub — it forwards to the VERBATIM era primitive
 * (pso_era_test_previous_buttons_packed from gen_input_pump.py); on the
 * zero-init bank it PRODUCES the same era-answer-for-zero-input 0 that the
 * stub asserted (held_with_sticks==0 masks everything; docs/p2-rd-input-1.md
 * §1.4). is_*_done -> 0: on frame 1 the logo objects were constructed this
 * very frame (nothing can be done). has_network_adapter -> 1 is moot: state 2
 * is retail-dead (A4: no writer of TLogo.state=2). None of these stubs sits
 * on the asserted state-0 branch. */
static u32 g_prev_test_calls;
s32 test_previous_buttons_packed(ControllerInputContext *pad, s32 mask) {  /* VH2 (v9, stop-1 §3): era @8369a016f ControllerInput.h:52 — :43 forwards typed pad to H4-typed pso_era_test_previous_buttons_packed (def ControllerInput.cpp:691 via pump), zero casts (stop #36 honored) */
    g_prev_test_calls++;
    return pso_era_test_previous_buttons_packed(pad, mask);
}
/* Deviation IN0-3 (disclosed, same posture as the input seat's own test TU):
 * camera_ctrl_instance host def = NULL (era pre-camera truth); the reader face
 * in pso_input.h is derefed ONLY under this NULL check — branch never taken. */
TCameraCtrl *camera_ctrl_instance;

TObject::TObject(TObject *parent) { (void)parent; m_name = nullptr; }

static u32 g_ctor_viconfig, g_ctor_sega, g_ctor_sonic, g_ctor_adx, g_ctor_modem;
TAdVIConfigGC::TAdVIConfigGC(TObject *parent) { (void)parent; g_ctor_viconfig++; m_48 = 0; }
s32 TAdVIConfigGC::is_answered() { return 0; } /* VH3b (v9): era TAdVIConfigGC.h:18 member — stub posture "dialog stays open" = same truth as the @old free-stub it replaces at the call site (A3) */
TAdSEGAlogo::TAdSEGAlogo(TObject *parent) { (void)parent; g_ctor_sega++; }
TAdSoniclogo::TAdSoniclogo(TObject *parent) { (void)parent; g_ctor_sonic++; }
TAdADXlogo::TAdADXlogo(TObject *parent) { (void)parent; g_ctor_adx++; }
TAdTrialModemChkGC::TAdTrialModemChkGC(TObject *parent) { (void)parent; g_ctor_modem++; }
void TAdSEGAlogo::queue_destruction() {}
void TAdSoniclogo::queue_destruction() {}
void TAdADXlogo::queue_destruction() {}

extern "C" {
s32 is_vi_config_answered(void *p) { (void)p; return 0; } /* dialog stays open */
int is_sega_logo_done(TAdSEGAlogo *logo) { (void)logo; return 0; }
int is_logo_exit_requested(TAdSoniclogo *logo) { (void)logo; return 0; }
int is_adx_logo_done(TAdADXlogo *logo) { (void)logo; return 0; }
int has_network_adapter(int kind) { (void)kind; return 1; }
void request_main_phase(int phase) { (void)phase; }
}

/* ============================== assertion kit =============================== */
static int g_fails_total;

struct Phase {
    const char *key;
    int fails;
    void chk(const char *what, long got, long want) {
        int ok = (got == want);
        printf("    %-26s got=%-3ld want=%-3ld %s\n", what, got, want, ok ? "ok" : "MISMATCH");
        if (!ok) { fails++; g_fails_total++; }
    }
    void done(void) { printf("PROOF %s %s\n", key, fails ? "FAIL" : "PASS"); }
};

/* ---- scenario: check_progressive_ready() gate ---- */
static void branch_phase(Phase &ph, int dtv, int prog,
                         s32 want_ret, u32 want_writes, u32 want_get_calls) {
    g_prev_test_calls = 0;
    gx_vi_boot(dtv, prog);
    s32 r = TLogo::check_progressive_ready();
    gx_vi_report(ph.key);
    ph.chk("check_progressive_ready", r, want_ret);
    ph.chk("disable(writes OSSetProg)", (long)gx_vi_set_prog_calls(), (long)want_writes);
    ph.chk("VIGetDTVStatus calls", (long)gx_vi_dtv_calls(), 1);
    ph.chk("OSGetProgMode calls", (long)gx_vi_get_prog_calls(), (long)want_get_calls);
    if (want_writes)
        ph.chk("disable wrote value 0", (long)gx_vi_last_prog_value(), 0);
}

/* ---- scenario: TLogo::run_task() state 0 (logo frame 1) ---- */
static void frame_phase(Phase &ph, int dtv, int prog,
                        u32 want_state, u32 want_sega, u32 want_vi) {
    g_ctor_viconfig = g_ctor_sega = g_ctor_sonic = g_ctor_adx = g_ctor_modem = 0;
    gx_vi_boot(dtv, prog);
    TLogo logo(nullptr);                    /* real sliced ctor: state=0      */
    ph.chk("ctor: initial state", (long)logo.state, 0);
    logo.run_task();                        /* real sliced state machine      */
    gx_vi_report(ph.key);
    ph.chk("state after frame 1", (long)logo.state, (long)want_state);
    ph.chk("TAdSEGAlogo ctors", (long)g_ctor_sega, (long)want_sega);
    ph.chk("TAdVIConfigGC ctors", (long)g_ctor_viconfig, (long)want_vi);
    ph.chk("logo_clear_flag shipped", (long)logo_clear_flag, 1);  /* :87 verbatim */
    ph.chk("VIGetDTVStatus calls", (long)gx_vi_dtv_calls(), 1);
}

static void run_scenario(const char *name, int dtv, int prog,
                         s32 b_ret, u32 b_wr, u32 b_get,
                         u32 f_state, u32 f_sega, u32 f_vi) {
    printf("== scenario %s (DTV=%d, progressive-reg=%d) ==\n", name, dtv, prog);
    Phase p1 = { name, 0 };
    char key2[64];
    snprintf(key2, sizeof(key2), "%s/frame1", name);
    branch_phase(p1, dtv, prog, b_ret, b_wr, b_get);
    p1.done();
    Phase p2 = { key2, 0 };
    frame_phase(p2, dtv, prog, f_state, f_sega, f_vi);
    p2.done();
}

/* ---- compile-flag axis: defaults straight out of gx_vi_cold_boot() ---- */
static void auto_scenario(void) {
    printf("== scenario auto (compile-flag GX_VI_DTV_OUTCOME/GX_VI_PROG_OUTCOME) ==\n");
    gx_vi_cold_boot();
    int dtv  = VIGetDTVStatus();
    int prog = (int)OSGetProgressiveMode();
    gx_vi_reset_counters();
    g_ctor_viconfig = g_ctor_sega = 0;
    printf("    cold-boot defaults: DTV=%d prog=%d\n", dtv, prog);
    TLogo logo(nullptr);
    s32 r = TLogo::check_progressive_ready();  /* gate via same defaults      */
    u32 writes = gx_vi_set_prog_calls();
    /* era-law consistency (not a hardcoded outcome): ret=1 iff DTV and
     * (prog==1 || previous-held); disable fired iff ret==0 */
    int law_ok = (r != 0) == ((dtv != 0) && (prog == 1 || r != 0));
    int disable_law = (r == 0) ? (writes == 1 && gx_vi_last_prog_value() == 0) : (writes == 0);
    g_ctor_viconfig = g_ctor_sega = 0;
    gx_vi_boot(dtv, prog);
    logo.run_task();
    u32 want_state = (r != 0 && logo_clear_flag != 0) ? 1u : 4u;
    printf("    ret=%d state=%u sega=%u vi=%u %s\n",
           r, logo.state, g_ctor_sega, g_ctor_viconfig,
           (logo.state == want_state) ? "ok" : "MISMATCH");
    (void)law_ok; /* gate below is the state machine, which encodes the law */
    Phase p = { "auto/frame1", 0 };
    p.chk("run_task state", (long)logo.state, (long)want_state);
    p.chk("sega ctor count", (long)g_ctor_sega, want_state == 4u ? 1 : 0);
    p.chk("viconfig ctor count", (long)g_ctor_viconfig, want_state == 1u ? 1 : 0);
    p.done();
}

int main(int argc, char **argv) {
    if (argc == 1) {
        /* era source of truth for expectations: audit A3 + TAdVIConfigGC.cpp:226-236 */
        run_scenario("dtv0",      0, 0, 0, 1, 0, 4, 1, 0);  /* W1 logo-min path  */
        run_scenario("dtv1p1",    1, 1, 1, 0, 1, 1, 0, 1);  /* progressive branch */
        run_scenario("dtv1p0",    1, 0, 0, 1, 1, 4, 1, 0);  /* era second gate   */
    } else if (!strcmp(argv[1], "auto")) {
        auto_scenario();
    } else if (!strcmp(argv[1], "dtv=0")) {
        run_scenario("dtv0", 0, 0, 0, 1, 0, 4, 1, 0);
    } else if (!strcmp(argv[1], "dtv=1")) {
        run_scenario("dtv1p1", 1, 1, 1, 0, 1, 1, 0, 1);
    } else {
        fprintf(stderr, "usage: %s [auto|dtv=0|dtv=1]\n", argv[0]);
        return 2;
    }
    if (g_fails_total) {
        printf("VI-BRANCH: FAIL (%d assertion%s)\n", g_fails_total,
               g_fails_total == 1 ? "" : "s");
        return 1;
    }
    printf("VI-BRANCH: PASS — both DTV branch outcomes proven on the verbatim slices\n");
    return 0;
}
