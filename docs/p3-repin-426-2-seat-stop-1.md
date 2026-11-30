# P3-REPIN-426-2 SEAT STOP DATUM 1 — untracked; batch halted at gate step 5, build event 1

STATE AT STOP (all same-turn verified):
- pso-metal HEAD = 9153ebc (2 commits landed per recipe order):
  38e8b9e = pre-detach typed seam set (21 files, 171+/184-; applier asserted every
  old side byte-exact count-once at execution HEAD c7f1ecf; re-anchor disclosures below)
  9153ebc = gitlink 6b38b53837 -> 8369a016f5f2ca900945c77e2c43a31989e13975 (detached clean;
  ls-remote origin master byte-equal target — stop #24 NOT triggered)
- Uncommitted tree changes: build/waivers/pso_assert_waivers.h + waiver-status.txt
  (B4 regen ACTIVE 2924/3468 over 1549 types, 544 keep-flags; sha256 93f0e5faa9713ca0…),
  host/bringup/waiver-header.sha256 (d4382fcd -> 93f0e5fa, NOT yet approved — gate never ran),
  host/input/input_slices.sha256 (tip regen copy, header names tip 8369a016f).
- Nothing pushed. No build past first make step succeeded.

GATE STATUS: run.sh FAILED at first make target:
  GUARD: …/src/pso/system/prs.cpp has 0 window literals (expected exactly 1) — stop
  (bringup.mk:80-81 D3 prs_glue guard). No EXIT=0 lines executed (count 0 of 14 band —
  re-honestly counted at new tip: UNREACHABLE with stale D3 guard).

ROOT CAUSE (machine-derived, object-level, tip bytes):
- 6b38b53837 prs.cpp:49  = `    window = (u8 *)0x80001800;`
- e8000a1d9 (v2 §1 premise): literal count 0 / prs_output_window 1 / AT_ADDRESS(0x80001800)
  count == 1 — the definition line still lived IN prs.cpp, so grep -c '0x80001800' = 1.
- 8369a016f: prs.cpp:49 = `    window = prs_output_window;`; the sole 0x80001800 literal
  moved to include/pso/system/prs.h:24 `u8 prs_output_window[0x17FF] AT_ADDRESS(0x80001800);`
  (#429 spell-out family). D3 needle class = §2d mk-needle body sweep, explicitly seat-only
  per v5 §4 ("existence loop here covers paths only") — v5 §2 "no new drift class" claim held
  for paths but NOT for mk needle bodies.

RE-TYPE SCOPE (successor card): the D3 guard + sed-rebase pair (bringup.mk:80-84) and its
law "glue copy differs from era source in that single window literal ONLY" no longer apply to
a source that has no literal. Honest successor must re-derive: (a) does host -I graph resolve
pso/system/prs.h AT_ADDRESS (attribute? compat define? BSS array exposure 0x17FF),
(b) prs_golden_test/boot_spine era-prs leg addressing law under symbol window vs
pso_prs_window_base rebase, (c) link.mk:60-62 prs_fade_glue sed roundtrip (same literal grep
on TScreenFadeController.cpp — verify alive at tip in the same sweep). Candidate minimal form:
guard on `prs_output_window` count==1 @prs.cpp:49 + AT_ADDRESS(0x80001800) count==1 @prs.h:24,
sed prs.h-side out of the include graph, or window-global interposition — NOT chosen blind.

SEAT RESOLUTIONS ALREADY LANDED IN 38e8b9e (disclosed):
- Re-anchor vs post-typing commits: generators byte-unchanged b9e06a2..c7f1ecf (diff = only
  gx_logo_driver.cpp + hg3_trial_test.cpp). No typed hunk touches hg3_trial_test.cpp.
- gx §2i/S19: four def needles verified byte-present at ae03529-current :49/:54/:55/:98;
  GX_CITE comment values re-anchored at tip-execution bytes: register_texture_logo_e
  :236,865 -> :240,1133 (assignment leg moved by R-d4), free_held_object :875 -> :1143,
  load_sonic :234 -> :238, free_sonic :231 -> :235 (values land in generated comments only).
- hg3_trial_seam.cpp S13: member noop def converted in place to free def (S14 member decl
  dropped; def/decl pair stays consistent — compile-exposed leg, untested at stop).
- ladder9_trial_prelude.h: get_global_state carrier retyped u8* -> SystemSaveData* to follow
  the v3 §1g sig retype (compile-consequence of typed rule, disclosed).
- link.mk: v2 §5 TU remaps + move_data_glue dep path TLobby_803DE778.cpp -> MemoryMove.cpp
  (same S20 remap the existence loop requires; v4 §2e table row :19 counterpart).
- Deferred disclosed: §2h pin-strings (except pump manifest emit header), S22/LB-1/
  ladder4_gvr_prelude comment-only cites, §2d optional cosmetic prelude stub.

RECEIPTS AT STOP (all real tool output, this session):
- 9/9 regen rc=0 at tip worktree: g9 23 slices + census-62 holds + 4 verbatim/25 loud;
  g8 ER 22/22 + LOGO 18-ptr; g7 24+5; g6s 37 slices incl V5-3 sig retype + rebased stamps;
  g6logo :222/:94; fs 43 present-asserts era sha 9276e4e20748f36e…; pump 60; hg2 81/81+rider;
  B4 single-TSV census waived 99/3468 over 31 types, keep-flags 3369 — byte-matches v5 §3;
  gained names ArmorPmtRecord_size/ItemToolPmt_size/MagPmtRecord_size/UnitPmtEntry_size/
  WeaponParams_size all KEEP-flag 0 (stop #19/#23 PASS).
- S21 existence loop: every src/pso+include/pso literal in bringup.mk, link.mk, input.mk,
  gx_dl.mk, gx_window.mk + 7 edited generators resolves alive at tree_8369a016f — DEAD: NONE.
- Unrun gates: run.sh EXIT band, run_window.sh, run_dl.sh, logo/genuine/frames/frames+exit/
  menu/hg3_trial suites, composite sha c5dbc75d leg, supply goldens re-verify.

VERDICT: recipe machinery VALID through step 4; step 5 blocked by one untyped mk needle
(prs D3). Successor: re-type D3 per scope above, re-run full battery at 9153ebc tree state
(commits 1+2 already land the batch; only the seat-datum + gate receipts remain).
