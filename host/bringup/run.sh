#!/bin/sh
# P2-Q one-command bringup runner: builds the bringup fragment (port flags +
# waiver regen + guarded era-prs glue) and executes everything.
# Exit 0 only if the boot spine AND all golden cases pass.
set -e
B=$(cd "$(dirname "$0")" && pwd)
R=$(cd "$B/../.." && pwd)
export PSO_FAKE_DISC="$B/fake_disc"

echo "== pso-metal bringup: build (DECOMP_ROOT=${DECOMP_ROOT:-$R/external/pso-decomp}) =="
make -C "$B" -f bringup.mk "${MAKE_GOALS:-all}"

echo
echo "== boot spine: crt0 -> mini OSInit -> DVD shim -> era PrsDecoder::prs_decompress =="
"$R/build/bringup/bin/boot_spine"
echo "boot_spine: EXIT=0 (era game function executed on arm64)"

echo
echo "== PRS golden vectors (oracle: hand-traced from era prs.s) =="
"$R/build/bringup/bin/prs_golden_test"
echo "prs_golden_test: EXIT=0"

echo
echo "== P2-Y boot ladder: era PRS wrappers (TScreenFadeController) + era heap (memory.cpp over OSAlloc port) =="
"$R/build/bringup/bin/ladder_test"
echo "ladder_test: EXIT=0"
echo
echo "== P2-AE boot ladder 3: resource_decompress_buffer era-caller chain + GSL config table off fake_disc + TLogo state machine to 7 =="
"$R/build/bringup/bin/ladder3_test"
echo "ladder3_test: EXIT=0"
echo
echo "== P2-AN boot ladder 4: texture supply chain — era find_gvrt_texture_chunk walk over a synthetic GVR off fake_disc, descriptor + texel buffer at the upload doorstep =="
"$R/build/bringup/bin/ladder4_test"
echo "ladder4_test: EXIT=0"
echo
echo "== P2-AU boot ladder 5: texture UPLOAD — AN pack through era init_texture_header_and_alloc∘init_ginja_texture_header∘get_texture_buffer_size(GXGetTexBufferSize bpp)∘alloc_buffer_from_heap, heap read-back hash == fixture texels =="
"$R/build/bringup/bin/ladder5_test"
echo "ladder5_test: EXIT=0"
echo
echo "== P2-BA boot ladder 6: texture CONSUMER — the sinbd texlist walk resolves through the era consumer chain (load_texture_entry dispatch -> loaders[1] -> find_gvrt_texture_chunk -> create_texture_state -> reload_texture_slot_pixels) under the AR per-TU NJS shadow; NJS_HANDLE adapter receipt per docs/p2-gx-tex-consumer.md §3 =="
"$R/build/bringup/bin/ladder6_test"
echo "ladder6_test: EXIT=0"
echo
echo "== P2-L7 boot ladder 7 (rung-5 PLAY-1): the five promoted run_frame legs EXECUTE era bodies verbatim (begin_frame TMainTask::TObject.cpp:640, poll_reset_request ControllerInput.cpp:258, process_async_file_reads AsyncFileRead.cpp:198 parse-PASS@apply-7, update_sound_request_slots SoundRequests.cpp:340 guard, is_ready TLobby_800F8AA8.cpp:1371 via LB-2 pump seam); invariants by REAL reads + flip probes, L7-R3 order unchanged =="
echo "== P2-L7 boot ladder 7 (rung-5 PLAY-2): the main_task flag spine EXECUTE era bodies verbatim — L2 run_task TObject.cpp:283-290, R3 render :509-525 (incl. the :510 ALLOW_OR_DISALLOW_CHILD re-pin), R4 render_screen_overlay :644-652, + the three era-empty REAL bodies (render_after_scene :505, debug_render_overlay :533, TObject::debug_render :174 promoted); the 8 sub-passes stay counted externs, render_pass era-INIT 1 @:25 (spec §3 D7); probes L7-P5..P9 + invariants L7-I2a..e by REAL reads =="
echo "== P2-L7 boot ladder 7 (rung-5 PLAY-3): render_tick R9 decomposition EXECUTES era bodies verbatim — :491-505 (closure :505, §3 D2) + the 13-leg era-ordered roster (9 verbatim sub-slices: kbd run_tasks SystemBootInit.cpp:100-107 §3 D5 + run_end_of_render_tasks :113-115, effect_render :10/:12 §3 D4, set_cull_none render_util.cpp:39, scene_fog enable/disable :26-32, copy_efb gjSystem.c:52-57, present_frame :59-61); GX capture seams + counted legs 4/6 + SINGLE present (rides LOGO-3 gx-side, never re-minted); lbl_805D3584=1 era INIT (§3 D7); probes L7-P10..P12 + invariants L7-I3a..d + rung-5 EXIT probes L7-Ea..Ec (is_ready gate -> request_main_phase REAL fire, cur 1->0xA->2->5 host-driven walk on the byte-anchored :342/:343/:346/:389/:390 — dispatcher body = rung-6) =="
"$R/build/bringup/bin/ladder7_test"
echo "ladder7_test: EXIT=0"
echo
echo "== P2-HG1 handle-program golden: window registry bound on the crt0 era-window anchors (IMAGE g_sinbd +0x32000 / POOL THeap +0x34000 / ARAM offset-space @pso_aram_base); NJS_HANDLE(T,slot) BYTE-exact round-trip, slot==0<->NULL, ARAM leg + L-FLOOR unbind fail-loud, stamp-at-genesis WRITE-ONCE, and the NEGATIVE CANARY — a planted W-INT stack-derived site MUST loud-reject (gate-can-fail proof, docs/p2-handle-program-1.md §5) =="
"$R/build/bringup/bin/hg1_test"
echo "hg1_test: EXIT=0"
echo
echo "== P2-HG2 static-tree golden: crt0 4th anchor row W-STATIC-TREE [0x80080000,0x80081000) <-> arena+0x80000 (STA1 §3); pso_static_tree_stage() stages the 82x32 blob (81 census cells + texlist_null_name rider) + ONE L-IMAGE bind; unbound-reject pre-stage, per-cell VALUE/CROSSING/CONTENT byte-exact vs python-generated era vectors (246 acceptance asserts), TEffect.cpp:98-style texlist chain-walk through the registry, RW-arena memmove-into-payload era fidelity, and the NEGATIVE CANARY — g2h(0x80081000) exclusive end MUST trip where the legacy single-base fallback would resolve silently (docs/p2-static-init-1.md §5) =="
"$R/build/bringup/bin/hg2_test"
echo "hg2_test: EXIT=0"
echo
echo "== P2-HG3 rung-6 the walk (BRINGUP-4, HG3-271..274): the REAL dispatcher body (SystemBootInit.cpp main — L8-1 renamed) walks cur 1->0xA->2 through era :389-390; GENERATED 22-row main_phase_table host copy (era block byte-validated; rows {0,1,2,5,10} + NULL sentinels slot-mapped, unregistered slots = LB-3 loud canaries); S18 switch_to_fallback_promoted from the rung-5 fail-loud stand-in (forced result==3 walk) + request_queued (result==2) + 3 helpers; TLogo::exit_logo_scene VERBATIM fires EXACTLY ONCE per logo departure (19-root delete_layer_children REAL + call_funcs_reverse REAL over the 18-ptr host-copy logo table — 9 release halves back-to-front witness log, load halves provably never called); shutdown_and_reset_system stays LB-3; texture pair legs cite the gx seat (gx_logo_driver.cpp:233-238/:867-877), counter-backed here (L8-5) =="
"$R/build/bringup/bin/hg3_walk_test"
echo "hg3_walk_test: EXIT=0"
echo
echo "== P2-HG3 rung-6 arrival at the trial screen (BRINGUP-5, HG3-275..281): phase-10 store-chain END-TO-END through the REAL dispatcher — table[0xA].init = VERBATIM init_trial_agreement_phase composition (S9 :541) runs the 45-line scene-init body (:448-492) over the GENERATED 23+7 pair tables (two-source byte-validated, 62-callee census) with ROSTER-graded counted externs (lane-J camera/font/texture/heap/window) + the S8 forward walker REAL; multi_chg_game_mode_state 29->0x17 with the :547 one-behind law; the frame wrapper (:494-530) walks change-state 1->2->0 re-minting the trial scene EXACTLY ONCE (REAL TAdTrialAgreementGC ctor :84-93, m_name pin, no-card probe branch, scroll window shell NOT built); on_agree == mode-8 store, on_decline -> request_main_phase(0) -> loop-exit -> shutdown LB-3 = the honest-quit canary; apply_settings NULL-branch leg ONLY (O1 era-true: no shim, no SystemSaveData supply); canaries x4 (audio-dark LB-3 un-armed walk, 25 loud create arms, pending==1 walker abort, branch-discipline probe) =="
PSO_F7_DIR="$B/local_assets" "$R/build/bringup/bin/hg3_trial_test"
echo "hg3_trial_test: EXIT=0"
echo
echo "== P2-INPUT R-D/R-E single source (BRINGUP-6 seat, BRINGUP-7 injected[] shadow fix): hg3_input canary suite — injection writes ONLY the raw shadow; PADRead->read_pads->bind->controller_stuff->keyboard pump VERBATIM (one read_pads/frame). C0a era disconnected values on bank+cis x3 pumps, C0b all-14-mask era-zero answers through REAL primitives on bank pad AND cis.keyboard (R-E both sides), C0/HG-287 DEFAULT-DECLINE rider (no injected input reaches agree), C0c planted-A teeth FLIP+restore+disconnect, C1 compaction divergence (bank 1:1 vs cis compacted, same raw two mappings, logical_slot helper), C2 derived-word edge law (scale/flip 86, pressed f1 -> cleared f3, held persists), C3 keyboard mirror pump-only (no-pump-no-press, one-frame drain) =="
PSO_INPUT_LOG="$R/build/input/run.log" "$R/host/input/run_input.sh"
echo "hg3_input: EXIT=0 (17/17; suite has live teeth — wrong state cannot pass)"
echo
echo "== P2-FONT visit-A/B (docs/p2-fontq-1.md §4/§5): F1 statics byte-golden — era-parsed golden header vs committed host copy (palette[10]+advance[191]+24 geometry pins, two-source); F2 CI4 decode — calc_ci4_tile_offset/pack_status_flags/upload_font_glyph replayed against local_assets/S18all04.fon (asset fnv re-verified from the SAME file, stride-exact 7232 glyphs), 4 fnv-pinned anchor rects (0x20/0x41/0xDF/0xE000->0xE0 fold edge) + composite; CANARIES ARMED — planted wrong-tile interleave permutation + planted wrong-stride 0x64 MUST trip the pinned fnvs (inert canary = gate FAIL); F3 map_char_to_font_code/get_font_char_advance — 34 pinned (input,code,advance) triples; F4 load/bind — load_menu_font span on host texture substrate (2 CI4 pages + NJS_TEXNAME twin 0xDCF28+i/0x08800000, palette+ramp, 288-entry sentinel law, epoch0/flags3), TLUT bank-0 twin init_and_load_tlut(0,2,0x80) via run_task + set_context_texture_palette_bank(i,0) x2, WRONG-BANK + FLIPPED-RAMP canaries MUST trip the bank gate (§5), EOR spawn on end_of_render_root, free_menu_font teardown ORDER object->list->table->palette->data, disc resolver GSL-first/else-loose vs fake_disc font_gsl_tab.dat with era-verbatim find_gsl_entry linked. F5 cache/eviction — find_cached_glyph :353/upload_glyph_if_needed :334/run_task state-machine replay (hash code&0x7F, way1 +0x80, pool [0x100..0x11E], permanent fallback [0x11F], pending==cur-1 evict-next, upload->flags->epoch++ round trip, u8 wrap both directions, sentinel-epoch quirk), B1..B10 scenario journal fnv-pinned + F2 decode tie, WRONG-HASH-WAY (+0x40) canary MUST trip placement+journal (§5 visit-C). F6 render — draw_menu_font_string :419 verbatim walk + parse_text_control_codes :71 (\\tC0-9 palette/\\tCG pulse NULL-instance era value, \\tJ/\\tE) + bind :401 + set_glyph_quad_extents :99 (18px cell, v1=v0+0.0703125=18/256, adv/256 u-span, per-quad law asserts); quad-stream fnv gate for pinned ASCII + SJIS strings incl \\tC + \\n legs (15 draws / 15 uploads), wrapper stream-equality (draw_menu_text scale 0.5, white color -1), WRONG-V-SPAN (18/128) canary MUST flip the stream fnv (§5 visit-C). Fail-closed when local_assets absent (gx preview precedent) =="
FONT_FON="$B/local_assets/S18all04.fon" FONT_F7_DIR="$B/local_assets" "$R/build/bringup/bin/font_test"
echo "font_test: EXIT=0"
echo
echo "BRINGUP GREEN"
