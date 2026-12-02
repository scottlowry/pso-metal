# P3-WAKE-CARDS-8-13 — back-half wake pack (rungs 8–13; BANKED half + T4/T5 finalization legs)

**Dispatch-order law.** Banked post-§8 rows (T6b → T7 → T8 → T9a → T9b) fire ONLY after every wake-pack pack row (rows 2–9: a3-fix → R-c → T2 → T3 → brand-knob → T6a → **T4-synth → T5-capture**) has landed, per the serial cite-only law (`334e77e` §4 — FIRES-AFTER-PACK-ROWS). No wake dispatches a banked row on a bare sheet. All commands are committed-tree reads (`git show HEAD:` / `git grep HEAD` / `git ls-tree` / `git cat-file`); working tree never read as source; submodule `external/pso-decomp` READ-ONLY detached @`8369a016f` (era reads object-level only); zero builds/launches; disc paths never printed; local_assets path-class only; Scott Lowry identity.

**Authored at HEAD `006053b`** (`git rev-parse HEAD`, same-turn); commit-step HEAD re-resolved same-turn. Submodule gitlink `8369a016f` held (`git ls-tree HEAD -- external/pso-decomp` → `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975`, same-turn). 0-dirt (`git status --porcelain | grep -c '^ M'` == 0, same-turn; untracked = 5 `build/` dirs + `scratch/` only — never committed, never read as source).

**Authoritative chain (cite-only, do not re-type):**
- Arm cards: T6b = `docs/p3-t6b-arm-1.md` @ `215d524` (+`281f4a5` append) · T7 = `docs/p3-t7-arm-1.md` @ `521b458` (swept by P3-BK-ARM-1; race-errata-2 incident 1 — authoritative per `docs/p3-race-errata-2.md`) · T8 = `docs/p3-t8-arm-1.md` @ `215d524` (swept by P3-T6B-ARM-1; race-errata-2 incident 3 — authoritative per `docs/p3-race-errata-2.md`) · T9a = `docs/p3-t9a-arm-1.md` @ `7ceddd4` · T9b = `docs/p3-t9b-arm-1.md` @ `bba9fee`.
- Briefs: T6b `docs/p3-t6b-seat-brief-1.md` @ `5c9f4db` (+`fd16fac`+`88e4c48`+`1fe277b`) · T7 @ `e5adf7e` (+`e13b9ca`) · T8 @ `4067bca` (+`5916d96`) · T9a @ `76ec006` (+`b14dbad`) · T9b @ `2c22284` (PARTIAL@cap) · T4 @ `765c2b6` (over `2d1398b`) · T5 @ `73a430e` (over `9e937b8`).
- Consolidates: T6b `docs/p3-t6b-consolidate-1.md` @ `1b2d13b` (over `6c16996`) · T7/T8 shared `docs/p3-t78-consolidate-1.md` @ `83c2d61` (over `0382da6`) · T9a/T9b shared `docs/p3-t9-consolidate-1.md` @ `ee0a191` (over `334e77e`) · T4/T5 shared `docs/p3-t45-consolidate-1.md` @ `3818bf5`.
- Recheck authorities: `docs/p3-t78-postland-1.md` @ `67efe13` (race-errata-2 incident 2 — authoritative, NOT `930b86c`'s pre-deletion copy) · `docs/p3-t9b-reanchor-1.md` @ `45dac33` (§12 correction: **v9 LANDED with f82e564 — vi_branch.mk/vi_branch_driver.c/vi_era_harness.h/vi_slice_manifest.txt all in the 34-path list; the brief `2c22284` §12 "vi_branch.mk ABSENT ⇒ v9 leg unlanded" row is STALE/ERRONEOUS**) · `docs/p3-t9c-staleness-1.md` @ `4bb3ab4` (T9C-PRESHEET-STALE-4; **phantom filename `_Scenes.cpp` does NOT exist at pin — real file is `src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp`**; every banked-row cite of the short-form `_Scenes.cpp` is INVALID — re-anchor to the real file) · `docs/p3-t45-sweep2-1.md` @ `b34052a` (T45-ERRATA-REFUTED-AT; 3 REFUTED rows + 1 MOVED-BY-E1E2 class; seat consumption rule names corrections) · `docs/p3-t45-post-land-recheck-1.md` @ `593bc64` (**pointer doc — LANDED**; POINTER-ACTIVE, T4/T5 SEAT-READY: NO).
- Anchored-grep grammar (`4464d77` E-2/E-3b + `4a4efc3`): subject greps MUST be `^PREFIX`-anchored (e.g. `git log --format=%s | grep -m1 -E '^P3-T6A-LAND-1 '` or `git rev-list -1 --grep=^P3-T6A-LAND-1 HEAD`) — naive `grep -c 'P3-T6A-LAND'` false-positives (t2-arm §1/§2 rows).

**Counts exact** (verified same-turn at HEAD `006053b`): VERIFY-NOW rows below (paste-ready); per-rung EXPECTED-AT-LANDING rows marked; 6 rungs (8–13); 0 pack rows landed at this HEAD; 0 banked rows landed; 0 recheck docs stale beyond the named ones.

---

## Rung 8 — T6b (pump state-machine LEG B; BANKED row; FIRES-AFTER-PACK-ROWS)

- **Trigger** (arm card `215d524` §1; anchored grammar): `git log --format=%s | grep -m1 -E '^P3-T6A-LAND-1 '` (expect ≥1; 0 ⇒ unlanded ⇒ park) — tip = T6a landing; fallback `git rev-list -1 --grep=^P3-T6A-LAND-1 HEAD`.
- **Brief/consolidate** (re-resolve-at-wake; sheets may gain errata): `git log --oneline -1 -- docs/p3-t6b-seat-brief-1.md` → expect `1fe277b` (over `5c9f4db`+`fd16fac`+`88e4c48`); `git log --oneline -1 -- docs/p3-t6b-consolidate-1.md` → expect `1b2d13b` (over `6c16996`).
- **Verify-now rows (live HEAD `006053b`):**
  - `git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'INPUT_OBJS'` → **0** (expect ≥3 at landing; 0 ⇒ T6a unlanded ⇒ park)
  - `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF 'void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }'` → **1** (expect 0 at landing; 1 ⇒ T6a unlanded ⇒ park)
  - `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('` → **42** (Δ0 MUST-NOT; ≠42 ⇒ stop-5, never type around)
  - `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('` → **64** naive / **63** truth (expect 68 label / 67 truth post-T3)
  - `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\\[' | head -1` → **:28 `const char *g9_log[256]; int g9_log_n;`** (expect cap 512 post-T3)
  - `git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/gx` → **0** (pump-flip under gx = census stop-5 violation)
  - `git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/` → **0** (expect ≥1 under `host/input` ONLY — 286 flip = T9b surface)
  - `git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8` → **93f0e5fa** (STABLE; any other ⇒ waiver law ⇒ STOP)
  - `git ls-tree HEAD external/pso-decomp` → **160000 commit 8369a016f…** (HELD)
  - `git status --porcelain | grep -c '^ M'` → **0** (0-dirt)
  - trio: `git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'` → **4** (byte-exact pins: composite `c5dbc75d…`/18011 B · capture `d5ede9bb…`/29799 B · canvas `0da56e92…`/12082 B)
- **EXPECTED-AT-LANDING rows (arm card §1, marked):** subject ≥1 (tip) · INPUT_OBJS ≥3 · stub needle 0 · driver CHECK 42 · hg3 68 label (67 truth) · g9_log cap 512 · pump host/gx == 0 + host/ hits ONLY under host/input · waiver 93f0e5fa · 0 M · gitlink 8369a016f.
- **Serial-cite-only law (334e77e §4):** T6b land = serial-cite-only prerequisite for T9a/T9b — receipt grep figure binds; chain position = after 286flip, before T7→T8→T9a→T9b (`1b2d13b` §0); pack rows 2–9 (through T5) dispatch FIRST — T6a is row 7, T4/T5 (rows 8/9) dispatch after it and BEFORE this card fires.
- **ONE known trap:** the **typed-form slip** — `{95}` payload or `0x8|0x20000000` word typed into the G-3 golden/packed read → branch D STOP-census, revert leg B, no push (`1b2d13b` §1 branch D / brief stop-4/5). Corrected forms only: `pso_input_key_report({97},1)` ≥1 (bit 0x4 ↔ code 97) · `0x8` ALONE (pack_button_mask(8) = 0x8; `0x8|0x20000000` is the E-2 hand-extension slip) · `all_direction_mask(4)` = `0x4` single bit. Secondary trap: press-window law — goldens press ONLY post-fade-frame-32 (ctor suspends `TTitleScene.cpp:342-344`; un-suspend only via `:248-254` fired by `TScreenFadeIn` callback minted `:365`); pre-w33 presses = inert = stop-6/T7 stop-5 pin-flag.
- **Authorities re-verified at write-HEAD:** brief `5c9f4db`+`fd16fac`+`88e4c48`+`1fe277b` (tip `1fe277b`) + consolidate `6c16996`+`1b2d13b` (tip `1b2d13b`); arm card `215d524`+`281f4a5`. Stale-row flag: seat4/seat5-era "expect 13 M" rows re-read as 0 M + untracked build/.

## Rung 9 — T7 (title-nav/confirm/dispatch; BANKED row; FIRES-AFTER-PACK-ROWS)

- **Trigger** (arm card `521b458` §1; anchored grammar): `git log --format=%s | grep -m1 -E '^P3-T6B-LAND-1 '` (expect ≥1; 0 ⇒ T6b unlanded ⇒ park) — fallback `git rev-list -1 --grep=^P3-T6B-LAND-1 HEAD`.
- **Brief/consolidate** (re-resolve-at-wake): `git log --oneline -1 -- docs/p3-t7-seat-brief-1.md` → expect `e13b9ca` (over `e5adf7e`); `git log --oneline -1 -- docs/p3-t78-consolidate-1.md` → expect `83c2d61` (over `0382da6`, SHARED with T8a/b/c).
- **Verify-now rows (live HEAD `006053b`):**
  - `git log --format=%s | grep -m1 -E '^P3-T6B-LAND-1 '` → **0** (T6b unlanded)
  - `git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/` → **0** (expect ≥1 under `host/input` ONLY; 0 ⇒ T6b unlanded; any hit under host/gx ⇒ stop-11)
  - `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'update_title_prompt'` → **0** (expect ≥1 at landing; 0 ⇒ T6b unlanded ⇒ park)
  - `git show HEAD:host/bringup/include/ladder9_trial_prelude.h | grep -c 'TTitleMenu'` → **0** (expect ≥1; 0 ⇒ T3 unlanded ⇒ park)
  - `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\\[' | head -1` → **:28 cap 256** (expect 512; 256 ⇒ T3 unlanded)
  - `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF 'pso_input_key_report({97},1)'` → **0** (expect ≥1 post-T6b; 0 ⇒ T6b unlanded)
  - `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF '{95}'` → **0** (expect 0 — mask-4-UNREACHABLE dead payload)
  - `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c '0x20000000'` → **0** (expect 0 — E-2 slip)
  - `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'handle_cursor_input'` → **0** (expect ≥1 at T7 landing; T7's own slice)
  - `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('` → **42** (Δ0 MUST-NOT)
  - `git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'` → **4** (trio)
  - `git ls-tree HEAD external/pso-decomp` → **8369a016f…** (HELD)
  - `git status --porcelain | grep -c '^ M'` → **0**
- **EXPECTED-AT-LANDING rows (arm card §1, marked):** subject ≥1 · pump ≥1 under host/input only, zero under host/gx · update_title_prompt ≥1 · TTitleMenu ≥1 · cap 512 · `pso_input_key_report({97},1)` ≥1 · `{95}` == 0 · `0x20000000` == 0 · handle_cursor_input ≥1 (T7's own slice) · driver 42 UNMOVED · trio 4 · gitlink 8369a016f.
- **Serial-cite-only law (334e77e §4):** T7 fires after T6b lands (chain `v8 → 285 → 286 → T6b → T7 → T8a → T8b → T8c`; `5f75f60` §3 dep-graph); T6a is NOT a T7 prereq (`t78` §3 / t7 stop-1). T6b unlanded ⇒ T7 stays PARKED.
- **ONE known trap:** the **fade-suspension regime mismatch** (stop-5) — whichever regime T6b landed (ctor SUSPENDS `TTitleScene.cpp:342-344`; un-suspend only via `set_flag_and_clear_download` `:248-254` fired by `TScreenFadeIn` callback minted `:365`; fade law `TScreenFadeController.cpp:96-105` alpha 255 −8/frame ≤0 @frame 32), pre-w33 presses typed ⇒ inert ⇒ STOP + pin-flag receipt, never type around.
- **Authorities re-verified:** brief `e5adf7e`+`e13b9ca` (tip `e13b9ca`) + checklist `83c2d61` (tip `83c2d61`); arm card `521b458` (sweep; race-errata-2 incident 1 — authoritative, Claims≠stat anomaly disclosed there, NOT re-adjudicated here). T7/T8 shared checklist filename `docs/p3-t78-consolidate-1.md` verified via `git ls-tree HEAD docs/` (NOT `0382da6` — superseded).

## Rung 10 — T8 (T8a/T8b/T8c fade+teardown/pmf/mints; BANKED row; FIRES-AFTER-PACK-ROWS)

- **Trigger** (arm card `215d524` §1; anchored grammar): `git log --format=%s | grep -m1 -E '^P3-T7-LAND-1 '` (expect ≥1; 0 ⇒ T7 unlanded ⇒ park) — fallback `git log --oneline -30 | grep -m1 -E '^[0-9a-f]{7} P3-T7-LAND-1 '`.
- **Brief/consolidate** (re-resolve-at-wake): `git log --oneline -1 -- docs/p3-t8-seat-brief-1.md` → expect `5916d96` (over `4067bca`); `git log --oneline -1 -- docs/p3-t78-consolidate-1.md` → expect `83c2d61` (SHARED with T7).
- **Verify-now rows (live HEAD `006053b`):**
  - `git log --format=%s | grep -m1 -E '^P3-T7-LAND-1 '` → **0** (T7 unlanded)
  - `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'handle_cursor_input'` → **0** (expect ≥1 at landing; T8a gate)
  - `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'update_title_prompt'` → **0** (expect ≥1; T6b landed)
  - `git show HEAD:host/bringup/include/ladder9_trial_prelude.h | grep -c 'TTitleMenu'` → **0** (expect ≥1; T3 carrier)
  - `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\\[' | head -1` → **:28 cap 256** (expect 512)
  - `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('` → **64** naive (expect ≥74 naive post-T7; receipt grep figure governs)
  - `git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/` → **0** (expect ≥1 under host/input ONLY; zero under host/gx)
  - `git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256 | cut -c1-8` → **93f0e5fa** (STABLE; any other ⇒ STOP)
  - `git ls-tree HEAD -- external/pso-decomp` → **8369a016f…** (HELD)
  - `git status --porcelain | grep -c '^ M'` → **0**
  - `git log --oneline -1 -- docs/p3-t7-land-1.md` → **EMPTY** (T7 receipt ABSENT — expected; lands with T7)
  - `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'p9_counted_scene_mint'` → **0** (expect ≥4 arms 5/6/21/3 post-T8c; T9a marker)
  - `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'p9_fail_loud_mode_scene'` → **4** (baseline unchanged; 26→22 is the post-T8c expectation — NOT landed)
  - `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cE 'step_fade_opacity_(increase|decrease)|init_fadeout_state|screen_fade_controller'` → **0** (twin-trap zero-grep — must STAY 0; any hit ⇒ STOP, re-datum §1.1)
- **EXPECTED-AT-LANDING rows (arm card §1, marked):** subject ≥1 · handle_cursor_input ≥1 · update_title_prompt ≥1 · TTitleMenu ≥1 · cap 512 · hg3 ≥74 naive (64 + 10 T7; truth 73; receipt grep figure governs) · pump ≥1 under host/input only, zero under host/gx · waiver 93f0e5fa PRE==POST · gitlink 8369a016f · 0 M · T7 receipt `docs/p3-t7-land-1.md` landed with the T7 commit.
- **Serial-cite-only law (334e77e §4):** T8a → T8b → T8c in chain order (T8a : T7 landed; T8b : T8a's A-2 flags `start_offline_seq` REAL + `new TScreenFadeOut(tl_fade, queue_destruction_and_cleanup);` ==1; T8c : T8b's mode-store legs); T8 does NOT arm off a PARTIAL T7 unless receipt shows every T7 row green.
- **ONE known trap:** the **F10 paper-only row** — the case-5 mint leg (T8c) is **LANDED-ON-PAPER ONLY** (t9 census 378d524 §3 line 111; `p9_counted_scene_mint` = 0, `p9_fail_loud_mode_scene` = 4 baseline, T9a marker = 0) — T8a/T8b/T8c typed legs are paper-only; T8c requires T8a+T8b receipts green + counted-mint evidence (≥4 arms 5/6/21/3; roster 26→22) before dispatch. Secondary trap: the **twin-trap** — `TScreenFadeController.cpp` hosts a SECOND alpha±8 law (`step_fade_opacity_increase/decrease` :211-220/:236-245 + global `screen_fade_controller` :25 + `init_fadeout_state` :223-232); the title chain NEVER touches it; slice guards MUST pin `TScreenFadeOut::run_task`'s signature line, never `step_*` (guard = twin zero-grep == 0 at seat HEAD; MallocLoadFilePrc.cpp:1392-1406 load-phase variant is a different law — mis-slice ⇒ stop-9).
- **Authorities re-verified:** brief `4067bca`+`5916d96` (tip `5916d96`) + checklist `83c2d61` (shared with T7); arm card `215d524` (sweep; race-errata-2 incident 3 — authoritative, NOT `281f4a5`'s T6b disclosure copy). F10 swap era cite (`_Scenes.cpp:492-507` → **`TAdMultiChgGameModeGC_Scenes.cpp:492-507`** — real file, NOT the phantom `_Scenes.cpp`): state machine :492-507 (`queue_destruction` :498; state 2 → create_mode_scene), case 5 `:340-341` (`new TAdSelectGameModeGC(tl_01)`), open_select_game_mode_scene state 5 `:299-303`, case 21 `:391` (TAdExNetConfirmGC), case 3 `:417` (TAdDialingSelectGC) — all EXACT at pin `8369a016f` (object-level).

## Rung 11 — T9a (episode-select structural walk; BANKED row; FIRES-AFTER-PACK-ROWS)

- **Trigger** (arm card `7ceddd4` §1; anchored grammar): `git log --format=%s | grep -m1 -E '^P3-T8C-LAND-1 '` (expect ≥1; 0 ⇒ T8 unlanded ⇒ park) — fallback `git log --oneline -30 | grep -m1 -E '^[0-9a-f]{7} P3-T8[ABC]-LAND-1 '`.
- **Brief/consolidate** (re-resolve-at-wake): `git log --oneline -1 -- docs/p3-t9a-seat-brief-1.md` → expect `b14dbad` (over `76ec006`); `git log --oneline -1 -- docs/p3-t9-consolidate-1.md` → expect `ee0a191` (tip).
- **Verify-now rows (live HEAD `006053b`):**
  - `git log --format=%s | grep -m1 -E '^P3-T8C-LAND-1 '` → **0** (T8 unlanded)
  - `ls host/bringup/local_assets/epi_*.gvm host/bringup/local_assets/epi_*.slices.json host/bringup/local_assets/epi_addrawlinetask_synth.prs | wc -l` → **15** (P1 synth-epi pair; 15/15 — STOP-not-fabricate if <15)
  - `git show HEAD:host/bringup/waiver-header.sha256` → **93f0e5fa…** (post-v8; d4382fcd ⇒ v8 unlanded ⇒ park)
  - `git show HEAD:host/input/include/pso_input.h | sed -n '69,70p'` → **both lines `ControllerInputContext *pad`** (P2)
  - `git grep -c 'title_scene_instance' HEAD -- host/` → **0** (T2 unlanded; P3 T2 marker)
  - `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\\[' | head -1` → **:28 cap 256** (expect 512; P3 T3 flip)
  - `git show HEAD:host/bringup/include/ladder9_trial_prelude.h | grep -c 'TTitleMenu'` → **0** (expect ≥1; T3 carrier)
  - `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'p9_counted_scene_mint(5);'` → **0** (expect 1 — T8c landed; P4 mint(5)==1 gate)
  - `git show HEAD:host/bringup/include/ladder9_trial_prelude.h | grep -cF 'TParticleCtrl *create_particle_controller(const Vec *pos, s32 id, s32 use_self);'` → **0** (expect 1 — H4 anchor)
  - `git show HEAD:host/bringup/include/ladder7_run_prelude.h | grep -cF 'TObject(TObject *parent) : m_up(parent) {}'` → **0** (expect 1 — H5 anchor)
  - `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF '\"chs2\":  F(\"src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp\"),'` → **1** (H1)
  - `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF '# ---------------- HG3-275 S8: run_load_callback_table (forward walker) -------'` → **1** (H2)
  - `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cF 'int g9_tail_calls[6];'` → **1** (H6)
  - `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cF 's32 TLanguage::set_language(s8 lang)'` → **1** (H7)
  - `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF '\"game_mode_scene_instance = new TAdTrialAgreementGC(tl_01);\",'` → **1** (probe tuple, H3 append)
  - `git ls-tree HEAD external/pso-decomp` → **8369a016f…** (HELD; P7)
  - `git status --porcelain | grep -c '^ M'` → **0**
- **EXPECTED-AT-LANDING rows (arm card §1, marked):** subject ≥1 · epi pair 15 · waiver 93f0e5fa · H4 :69-70 `ControllerInputContext *pad` · title_scene_instance ≥1 · cap 512 · TTitleMenu ≥1 · mint(5) == 1 · H4/H5 == 1/1 · chs2/S8/g9_tail_calls/set_language/probe tuple all == 1 · gitlink 8369a016f.
- **Serial-cite-only law (334e77e §4):** T9a fires after the chain (T6b → T7 → T8a → T8b → T8c) and all pack rows 2–9; T9a land = serial-cite-only prerequisite for T9b — receipt grep figure binds. Queue position per `ee0a191` §0 = after T8c, before T9b (`5f75f60` §3 dep-graph / `3370734` R1 gap).
- **ONE known trap:** the **mint(5)==1 gate** (P4) — `p9_counted_scene_mint(5)` == 1 at T9a dispatch (case5 mint exists to promote); 0 ⇒ chain unlanded ⇒ STOP (card stop-1); ≠1 ⇒ variant desugared ⇒ STOP-3, re-anchor era line `game_mode_scene_instance = new TAdSelectGameModeGC(tl_01);` (`TAdMultiChgGameModeGC_Scenes.cpp:340-342` @pin — real file, NOT phantom `_Scenes.cpp`). Secondary trap: synth-epi pair <15 ⇒ STOP-not-fabricate (never fabricate substitute bytes; regen ONLY via synth-epi §4 doc-fenced script into local_assets, fourfold NOT-era labeling).
- **Authorities re-verified:** brief `76ec006`+`b14dbad` (tip `b14dbad`) + checklist `ee0a191` (tip `ee0a191`); arm card `7ceddd4`. Walk-only honesty row: structural walk = ZERO pixel-law claims — no color/pixel value typed, `draw_line_task_data` NEVER armed, `AdDrawLineTask.prs` NEVER routed through GVM/GVRT walk; M10 NULL law `TAdDrawLineCtrl.cpp:161-164`; future wants = `a3-convicted` rows only.

## Rung 12 — T9b (mode-select inputs-on-walk; BANKED row; FIRES-AFTER-PACK-ROWS)

- **Trigger** (arm card `bba9fee` §1; anchored grammar): `git log --format=%s | grep -m1 -E '^T9A-LAND-1 '` (expect ≥1; 0 ⇒ T9a unlanded ⇒ park) — fallback `git rev-list -1 --grep=^T9A-LAND-1 HEAD`.
- **Gate (BLOCKED-ON-reanchor-CONFIRM):** reanchor `45dac33` ancestor YES (`git merge-base --is-ancestor 45dac33 HEAD` → **YES**, same-turn) + its §2 drift rows still read PAPER-PROVEN/CONFIRMED at then-live HEAD + §1 re-verify rows. **§12 correction (arm card steer-corrected):** brief `2c22284` §12's "vi_branch.mk ABSENT ⇒ v9 leg unlanded" row is **STALE/ERRONEOUS** — v9 VH/VP LANDED with f82e564 (vi_branch.mk/vi_branch_driver.c/vi_era_harness.h/vi_slice_manifest.txt all in the f82e564 34-path list, re-grepped same-turn); the brief's raw v9-PARTIAL row must NOT be re-read as authoritative. The raw brief drift row must NOT be re-read as authoritative; the gate cites reanchor §2 rows, NOT the raw brief §12.
- **Brief/consolidate** (re-resolve-at-wake): `git log --oneline -1 -- docs/p3-t9b-seat-brief-1.md` → expect `2c22284` (PARTIAL@cap); `git log --oneline -1 -- docs/p3-t9-consolidate-1.md` → expect `ee0a191`; reanchor tip: `git log --oneline -1 -- docs/p3-t9b-reanchor-1.md` → **45dac33** (same-turn).
- **Verify-now rows (live HEAD `006053b`):**
  - `git log --format=%s | grep -m1 -E '^T9A-LAND-1 '` → **0** (T9a unlanded)
  - `git merge-base --is-ancestor 45dac33 HEAD` → **YES** (reanchor LANDED — §12 rows resolvable)
  - `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF 'game_mode_scene_instance = new TAdSelectGameModeGC(tl_01);'` → **0** (expect 1 post-T9a — case5 arm, era `TAdMultiChgGameModeGC_Scenes.cpp:340-342` form; 0 ⇒ T9a unlanded ⇒ park)
  - `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c 'p9_counted_scene_mint(5)'` → **0** (expect 0 post-T9a — promoted; 1 ⇒ branch B chain marker)
  - `git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/` → **0** (expect ≥1 under host/input ONLY; 0 ⇒ STOP-branch B — sole flipper = 286 CODE seat; zero under host/gx = stop-11 class)
  - `git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'` → **63** (expect ≥85 post-T6b-land; receipt grep figure binds — illustrative 95/103/104/108/109)
  - `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('` → **42** (Δ0 MUST-NOT)
  - `git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256` → **93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0** (any other ⇒ waiver law ⇒ STOP)
  - `git ls-tree HEAD -- external/pso-decomp` → **8369a016f…** (HELD; #432 land-or-die `0e04f03`)
  - `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_reg_seq'` → **0** (expect ≥1 — H6 def side; T3 unlanded)
  - `git show HEAD:host/bringup/include/ladder7_run_prelude.h | grep -c 'g9_reg_seq\\[g9_reg_n++\\] = this'` → **0** (expect 1 — H5 seq-hook; T3 unlanded)
  - `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\\[' | head -1` → **:28 cap 256** (expect 512 post-T3)
  - `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF '{95}'` → **0** (expect 0) · `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c '0x20000000'` → **0** (expect 0; note: `host/input/input_state.cpp:13` holds the era-data mask constant `0x20000000` — NOT the E-2 wrong form)
  - `git status --porcelain | grep -c '^ M'` → **0**
- **EXPECTED-AT-LANDING rows (arm card §1, marked):** subject ≥1 · reanchor ancestor YES · case5 arm == 1 · mint(5) == 0 · pump ≥1 under host/input only, zero under host/gx · hg3 truth ≥85 (receipt grep figure binds) · driver 42 · waiver 93f0e5fa · gitlink 8369a016f · g9_reg_seq ≥1 · g9_reg_seq[g9_reg_n++] = this == 1.
- **Serial-cite-only law (334e77e §4):** T9b fires after T9a lands (chain `v8 → 285flip → 286flip → T6b → T7 → T8a → T8b → T8c → T9a → T9b`, `5f75f60` §3); pack rows 2–9 (incl. T4/T5) must have landed before T9b is dispatched — any pack row unlanded ⇒ T9b stays PARKED (§4 row 1).
- **ONE known trap:** the **reanchor-CONFIRM block** — do NOT dispatch past §12 without re-verifying reanchor `45dac33` §2 drift rows (f82e564 CONFIRMED — 34-path list re-grepped; waiver 93f0e5fa; 3-of-5 T9b files touched: seam H3 :53 + W7 :64 + W3 :169 + prelude W2 :102-104 + W4 :130-131; `hg3_trial_test.cpp` NOT in f82e564; §12 correction — v9 LANDED, brief row erroneous); reanchor tip re-resolve-at-wake (45dac33 or newer, ancestor YES). Secondary trap: **k4 STOP-not-fabricate** — receipts ABSENT (`docs/p3-t4-synth-1.md` / `docs/p3-t5-capture-1.md` / `host/gx/dl/gx_title_driver.cpp` all ABSENT at HEAD; k4 pinned at T4/T5 landing receipts per `3818bf5` §1–§2; any k4 drift at seat = branch F); supply-gate stop-4 (T9c +8 asks NEVER synthesized into T9b — `AdDrawLineTask.prs` RelocatedFile class, 0x4800 blob, never through GVM/GVRT walker).
- **Authorities re-verified:** brief `2c22284` (PARTIAL@cap) + reanchor `45dac33` + checklist `ee0a191` + intake `85f0124` (+`dd8ca6c` E7 fold); arm card `bba9fee`.

## Rung 13 — T4-synth + T5-capture finalization legs (wake-pack rows 8/9; NOT banked — pack rows, fire BEFORE banked rows)

- **Trigger** (T4 arm card `b8ff685` §1; anchored grammar): `git log --format=%s | grep -m1 -E '^P3-T2-SEAT-1 '` (expect ≥1 — T2 landed) + `git log --format=%s | grep -m1 -E '^P3-T3-SEAT-1 '` (expect ≥1 — T3 landed). T5 arm card `08a9ab2` §1: `git log --format=%s | grep -m1 -E '^P3-T4-SYNTH-1 '` (expect ≥1 — T4 landed).
- **Authorities** (re-resolve-at-wake): T4 arm card `b8ff685` · T5 arm card `08a9ab2` · pointer doc `docs/p3-t45-post-land-recheck-1.md` @ `593bc64` (**LANDED — POINTER-ACTIVE, T4/T5 SEAT-READY: NO** — READY-AT-LANDING verdict NOT met; do NOT dispatch T4/T5 at this HEAD) · sweep2 `b34052a` (T45-ERRATA-REFUTED-AT — consumption rule: RB_CANARY_MAX **8** @:57 not 7 · dirt **0 M** not 1 M · **E2 LANDED** `aad13b8` (menu preview 14/14 post-E2; driver 1787 lines) · menu preview 14/14 met post-E2 while run.sh menu SUITE legs stay **13/13** until R-c per `611403f`) · briefs `765c2b6`/`73a430e` · consolidate `3818bf5`.
- **Verify-now rows (live HEAD `006053b`):**
  - R-c: `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -n 'define RB_CANARY_MAX'` → **`#define RB_CANARY_MAX 8` @:57** (expect 12 at landing; roster 1..8; menu naive 8 / call-site 7; A88C5A36 **0**; 0.4964 **0**; spawn_canary 9 lines / 8 digit-arg calls; menu 471 lines)
  - T2 subject: `git log --format=%s | grep -m1 -E '^P3-T2-SEAT-1 '` → **0** (T2 unlanded)
  - T3 cap: `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\\[' | head -1` → **:28 cap 256** (expect 512 at landing; T3 unlanded)
  - T3 truth: `git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^\\s*#'` → **63** (expect 67; label 64 → expect 68)
  - Title-surface pre-T4 (P10): `git ls-tree HEAD host/gx/dl/ | grep -c title` → **0** · `git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'title:'` → **0** · `git show HEAD:host/gx/preview/preview.sh | grep -c 'title'` → **0** · `git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/` → **0 hits** · `git show HEAD:host/gx/dl/gx_title_driver.cpp` → **fatal: path does not exist** (all 0 — T4 not yet landed, as expected)
  - Supply pair: `ls host/bringup/local_assets | grep -c title_synth` → **2** (`title_synth.gvm` + `title_synth.slices.json`; fnv1a64 repo prime `0x100000001B3` / offset `0xCBF29CE484222325` of `title_synth.gvm` = **0xFC1F1EB79CB71A66**, 65606 B — sweep2 E-13 CONFIRMED)
  - Title_eng: `ls host/bringup/local_assets | grep -ci Title_eng` → **0** (synth-subset ONLY, stop-9; held)
  - SG-1 era re-extract: 5/5 ps2 §1.1 ranges CONFIRMED object-level at pin `8369a016f` (title_texture_entries :56-78, title_sprite_frames :102-149 (one line-cite SHIFT `[10]` tip `:112`→`:113`, +1, bytes verbatim), lobby_record_table :152-199, title_texture_filename_table :203-205, title_background_tiles :36-45) — sweep2 E-11 CONFIRMED-GO
  - Driver baseline: `git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('` → **42** (MUST-NOT; Δ0)
  - T4 receipt: `git log --format=%s | grep -m1 -E '^P3-T4-SYNTH-1 '` → **0** · `git show HEAD:docs/p3-t4-synth-1.md` → **fatal: path does not exist** (receipt ABSENT — T5 cannot dispatch)
  - T5 receipt figures: k4 (`docs/p3-t4-synth-1.md` grep `k4`) → **ABSENT** (expect 11 or 12) · SG-3 golden (`grep -E 'SG-3|golden'`) → **ABSENT** (expect fnv1a64 color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120)
  - T5 title surface (Q1): ls-tree title **0** · preview.sh `title-synth|title-genuine` **0** · gx_dl.mk `title:` **0** · `gx_title_driver.cpp` GX_TITLE_ **0** (expect ≥1 each post-T4)
  - Shared laws: `preview.sh | grep -n 'never committable'` → **:60** (OUTDIR refusal :59-60 exit-2) · `grep -n 'subject unavailable'` → **:40** (exit-3 channel :40) — both present ✓
  - Waiver: `git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256 | cut -c1-8` → **93f0e5fa** ✓ (93f0e5fa-only law)
- **EXPECTED-AT-LANDING rows (arm cards §1, marked):** T4 — T2/T3 subjects ≥1 · cap 512 · hg3 truth 67 (label 68) · title-surface pre-T4 (all 0) · GX_TITLE_SYNTHETIC 0 hits (any nonzero ⇒ T4 already landed ⇒ abort) · T5 — T4 subject ≥1 · receipt k4 = 11 or 12 · SG-3 golden present · ls-tree title ≥2 · preview.sh `title-synth|title-genuine` ≥1 · gx_dl.mk `title:` ≥1 · `gx_title_driver.cpp` GX_TITLE_ ≥1.
- **Serial-cite-only law (334e77e §4):** T4/T5 are **pack rows 8/9** (wake-pack §9.2) — NOT banked rows; they dispatch at pack-row time (after row 7 T6a) and **before** the banked rows fire (FIRES-AFTER-PACK-ROWS). T5 is gated on T4's landing (T4-side gate applies to T5; the pointer doc's §3 verdict governs).
- **ONE known trap:** **neither T4 nor T5 may dispatch at this HEAD** — the pointer doc `593bc64` verdict is POINTER-ACTIVE with SEAT-READY: NO (READY-AT-LANDING NOT met; gates named: T4 gated on R-c 12-canary + T2 + T3; T5 gated on T4 landing + double-run seat leg); k4 unresolvable (receipt ABSENT — STOP-not-fabricate, never substitute paper figure); pointer-doc ABSENT abort extinguished by presence + self-naming (do NOT dispatch off the false-ABSENT abort). Secondary trap: menu 14/14 post-E2 preview PASS vs run.sh menu SUITE legs stay 13/13 until R-c (`611403f` leg-count law) — do not conflate; R-c unlanded (A88C5A36 0, 0.4964 0, roster 1..8, RB_CANARY_MAX 8 ≠ 12).
- **Authorities re-verified:** T4 arm `b8ff685` · T5 arm `08a9ab2` · pointer `593bc64` · sweep2 `b34052a` · conviction `23b251a` (read-only cite) · correction `c253a39` (read-only cite, consumption rule = sweep2 wins) · briefs `765c2b6`/`73a430e` · consolidate `3818bf5`.

---

## Stale rows / flags (do not dispatch past)

- **Banked-row stale flags:** all banked rows are doc-briefs; every code rung is UNLANDED at `006053b` (T6a/T6b/T7/T8/T9a/T9b all 0 subjects; T4/T5 unlanded; T2/T3 unlanded; R-c unlanded). Do NOT dispatch past any of these.
- **T9b brief §12 drift** (v8 post-v8 re-anchor SEAT-TIME-DUE; v9 LANDED — corrected): do not dispatch T9b past §12 without re-verify; use reanchor §2 rows, NOT the raw brief drift row.
- **Phantom filename `_Scenes.cpp`** (t9c-staleness row 6): does NOT exist at pin `8369a016f` — real file is `src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp`; every banked-row cite of the short-form is INVALID. Re-anchor every `_Scenes.cpp` cite to the real file (callbacks[23] @:103, rows 107-109 = ad_pic_2/backtext/ray, :126 load_draw_line_task_resource; lobby_scene_release_callback_table[7] @:130, rows 132-135 = midashi/player_tex/select_gamen/select_cursor; `open_select_game_mode_scene` state 5 :299-303; `create_mode_scene` case 5 :340-341 — lines verified verbatim at pin).
- **T9c staleness** (`4bb3ab4`): T9c NOT dispatchable — 4 STALE rows (rows 1 HEAD sha, 6 file-name, 9 a3-fix-unlanded clause, 20 stop-6 a3-fix-unlanded clause) — 19 HOLDS; 2 SEAT-TIME-DUE; 1 needle-note (backtext 15-f wrap at `TAdBackTxtGC::run_task` :45-59 vs :34-51 cite). a3-fix LANDED (E1 3f453c7 + E2 aad13b8) — the unlanded-condition clauses are void; genuine-color legs gated by 8 supply arrivals (0/8) + footage §5, not by a3-fix.
- **T45 pointer doc** (`593bc64`): LANDED (was IN-FLIGHT at this lane's write); POINTER-ACTIVE, T4/T5 SEAT-READY: NO — READY-AT-LANDING NOT met; do NOT dispatch T4/T5 off the extinguished ABSENT abort.
- **`scratch/` untracked dir** — flagged (6th untracked entry, not a §9.3-named build dir); never committed, never read as source.
- **T4/T5 arm-card sweep2 consumption corrections** (`b34052a`): 3 REFUTED rows (RB_CANARY_MAX 7→8 @:57; dirt 1 M→0 M; E2 "UNLANDED"→LANDED `aad13b8`) + 1 MOVED-BY-E1E2 class (menu 14/14 preview post-E2; run.sh suite legs 13/13) — NOT consumable as unqualified authority; seat rule names corrections.

## Counts

- **Rungs:** 6 (8 T6b · 9 T7 · 10 T8 · 11 T9a · 12 T9b · 13 T4/T5 finalization).
- **Verify-now rows:** T6b 11 · T7 13 · T8 14 · T9a 17 · T9b 14 · T4/T5 16 = **85** rows (all re-grepped at HEAD `006053b`, same-turn).
- **Expected-at-landing rows:** T6b 10 · T7 12 · T8 10 · T9a 12 · T9b 11 · T4 7 · T5 7 = **59** rows (marked, from cards).
- **Landed rungs at HEAD:** 0 (all banked + T4/T5 unlanded).
- **Recheck authorities read:** 5 (t78-postland `67efe13` · t9b-reanchor `45dac33` · t9c-staleness `4bb3ab4` · t45-sweep2 `b34052a` · t45-post-land-recheck `593bc64`) + wake-pack `§9.2/§9.3/§9.5/§9.6` + 5 arm cards + 7 briefs + 3 consolidates.
- **Stale/flag rows:** 6 (banked-row stale · T9b §12 drift · `_Scenes.cpp` phantom · T9c 4-STALE · pointer-doc-not-ready · scratch/).

## Verdict

**WAKE-CARDS-8-13-READY-FOR-ADOPT — PARTIAL-AT-CAP-SAFE; NOT dispatch-ready at HEAD `006053b`.** No rung 8–13 is dispatchable: every code rung is unlanded (T6a/T6b/T7/T8/T9a/T9b all 0 subjects; T4/T5 unlanded; T2/T3/R-c unlanded), and the banked rows FIRES-AFTER-PACK-ROWS (pack rows 2–9 must land first). The pack is a complete, re-verified pre-type: triggers (anchored), verify-now rows (85, pasted at HEAD), expected-at-landing rows (59, marked), serial-cite-only law rows, and the one known trap per card — ready for the completer to adopt (audit-5/5b pattern). No GO is fabricated; no rung is armed.

*Claims==stat: docs/p3-wake-cards-8-13.md (1 file)*
