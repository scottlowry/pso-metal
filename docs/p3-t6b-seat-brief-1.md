# P3-T6B-SEAT-BRIEF-1 — paste-ready seat brief for the T6b pump state-machine leg (LEG B; pre-typed from HEAD `0382da6`, ZERO-BUILD, 2026-12-01)

Purpose: seat dispatches verbatim when unblocked — zero typing at wake. Authority: `docs/p3-t6-presheet-1.md` **§7 corrected rows** — sole T6b blueprint: E-1 kbd bit `0x4` pairs code **97** (`ControllerInput.cpp:33-34` index-aligned tables), E-2 `pack_button_mask(8)` = **`0x8` ALONE** (`:669-671`; `8<<0x16` dies under `0x3C000000`), E-3 corrected G-3 payload `{97}`, 7.2 mask wording (`all_direction_mask(4)` = `0x4` single bit), 7.3 press-window law (presses ONLY post-fade-frame-32, `ceil(255/8)` machine-derived), 7.4 **T6b CORRECTED-AND-READY** + card `docs/p3-t6b-intake-1.md` (`7329b6c`, **HOLD-ungated** — its §7 blocker rows re-listed as re-verify-at-dispatch commands below) + `docs/p3-t6b-consolidate-1.md` (`6c16996`, wake checklist). Scope: `TTitleMenu::run_task` `:126-139` + `update_title_prompt` `:47-56` VERBATIM gen slices, `add_parent` stores into T3 base ctor, `TObject::run_tasks` `:113-141` REAL replacing counted twin, scene/render + `play_sound_effect` counted stubs (`g9_snd` `0x52D01`-once), G-1..G-4 + C-1..C-3 — **NOT T6a's pump-link**. Role: ONE commit or stop-datum; 1 ev typ / 2 cap; law-free; full battery; intake greps govern. Discipline: zero builds/launches; `git show HEAD:` reads only; working tree never read (13-dirty seat lane as found); era reads object-level `git show 8369a016f:` only; disc paths never printed; local_assets path-class only; no -A/amend/push/kanban; Scott Lowry identity.

## 1. Preconditions-as-commands — blocker re-verify AT DISPATCH (card §7 HOLD rows; any FAIL ⇒ HOLD stands, stop-datum only)

| # | blocker | command | PASS (GO branch) | FAIL (STOP branch) |
|---|---|---|---|---|
| P1 | v8+v9 landed (seat-5 batch) | `git show HEAD:host/bringup/waiver-header.sha256`; `git show HEAD:host/input/include/pso_input.h \| sed -n '69,70p'`; `git log --oneline -1 --grep REPIN-V11-SEAT` + linked-probe-green receipt | `93f0e5fa…` + `ControllerInputContext *pad` + green receipt | `d4382fcd…`/probe-red ⇒ baseline links NO (ERRATA-4 §E) ⇒ HOLD stands |
| P2 | T3 landed | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1`; `git show HEAD:host/bringup/include/ladder9_trial_prelude.h \| grep -c 'TTitleMenu'` | cap **512**; carrier ≥1 | 256 / 0 ⇒ does not start (card stop-2; §2b "gated on flip-landed + T3-landed" verbatim) |
| P3 | 285 code landed | hg3 truth ≥ 67+6 serial (receipt figure); rungprep-1 §1 carrier shape `m_state`/`m_alpha`/`m_close_timer` re-grep at landed text | serial +6 present; shape matches | other shape ⇒ re-anchor flip leg seat-side (card stop-8), T6b unaffected (no scroll contact); absent ⇒ HOLD |
| P4 | **286 flip CODE landed** | `git grep -nE 'pso_input_pump_live *= *1' HEAD -- host/input` | ≥1 non-zero assign site (paper ancestors `229ec69`/`056129a` = YES verified but NOT sufficient; n286=8, C1 CLOSED) | 0 sites ⇒ **T6b does not start** (card stop-1) |
| P5 | **T6a landed (leg A predecessor)** | `git show HEAD:host/gx/dl/gx_dl.mk \| grep -c 'INPUT_OBJS'` (≥3); `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -cF 'void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }'` (0); same file `grep -c 'CHECK('` (42) | ≥3 / 0 / 42 — A1–A6 landed, hg3 67/68 post-T3 baseline (T6a Δ0, `69aa327`/`4d1be61`) | unlanded ⇒ queue-order STOP; leg A consumed READ-only by T6b |
| P6 | pins + OQ4 | `git ls-tree HEAD external/pso-decomp`; trio c5dbc75d/18011B + d5ede9bb/29799B + 0da56e92/12082B; `L9S2_*` 33; run.sh 14×EXIT=0; OQ4: `git show 8369a016f:src/pso/ui/frontend/TObject.cpp \| sed -n '280,300p'` READ before walk entry | gitlink `8369a016f5f2ca900945c77e2c43a31989e13975`; all byte-exact; UPDATING-flag law read | any pin move ⇒ STOP; body unread when typing walk entry ⇒ card stop-13 STOP |

**CONDITIONAL vs predecessors:** GO = P1–P6 pass ⇒ type §2b verbatim + E-1..E-3 applied + 7.3 preamble. STOP-branch = any fail ⇒ one stop-datum commit, HOLD grammar re-stated (t6a-consolidate §6.5 mirror: leg-B typing anywhere else = scope-fence STOP). Intake hg3 = post-chain landed grep figure — illustrative 81/82 (63+T3(4)+285(6)+286(8)); deltas authoritative (+4 land), absolutes shift with routing (ERRATA-2/-3/§D).

## 2. Typed-form checks (the two draft-killing slips + press window; verbatim §7)

| form | required | forbidden | verify |
|---|---|---|---|
| kbd golden | `pso_input_key_report({97},1)` ≥1 | `{95}` ==0 (95↔`0x80` unreachable by `:49` mask-4 twin) | typed+landed grep counts (card stop-4) |
| packed read | `0x8` ALONE; `all_direction_mask(4)` = `0x4` | `0x8\|0x20000000` — `0x20000000` ==0 | grep count 0 pre+post (card stop-5) |
| press window | presses post-fade-frame-32: ctor SUSPENDS (`TTitleScene.cpp:342-344`), un-suspend only via `:248-254` fired by `destroy_download_server` `:222-227` = `TScreenFadeIn` callback minted `:365`; fade `:84-90`/`:96-105` | any golden pressing <32 frames after mint | test-preamble law (7.3); ignore ⇒ T7 stop-5 pin-flag escalation (card stop-6) |

## 3. Meter rows (card `7329b6c` §3; seat+meter+date stamps per data-hygiene law; intake greps govern)

| meter | intake | landing | stamp |
|---|---|---|---|
| hg3_trial | illustrative 81/82 (re-grep at seat) | **+4 ⇒ illustrative 85/86** (G-1..G-4; G-2/G-3 may share arms) | meter hg3, seat T6b, 2026-12-01, card 7329b6c §3 |
| menu | file-grep 8 — NOT the meter | 14/14 printf Δ0 (post-R-c C3) | meter menu-printf, seat T6b, 2026-12-01 |
| driver CHECK | 42 | 42 Δ0 MUST-NOT (C5/CA-A3-1) | meter driver, seat T6b, 2026-12-01 |
| k4 | 0 (title files ABSENT; `gx_dl.mk title:` 0, preview 0) | 0 Δ0 — T6b opens no title driver | meter k4, seat T6b, 2026-12-01 |
| g9_log | cap 512 expected at seat | ≤12 notes/frame, no overflow at walk lengths | meter g9_log, seat T6b, 2026-12-01 |
| run.sh · other suites | 14×EXIT=0 · ladder7 62 · walk 26 · input 17 · prs 16 · HG2 270 · link 8 · AV-1 10 | Δ0; capture witnesses `g_walk_root`/`g_walk_cnt`/`LC7_RT13` byte-green (trip ⇒ stop-11: keep counted twin beside slice) | meter battery, seat T6b, 2026-12-01 |

## 4. Stops + firewall (card §4 fourteen stops bind VERBATIM; waiver/pin law copied verbatim)

Highlights binding: {95}-typed ⇒ STOP / `0x8|0x20000000` ⇒ STOP / pre-w32 press ⇒ STOP / intake naive grep ≠ §3 expectation ⇒ intake grep governs, report deltas, never re-arbitrate on paper (stop-7) / ladder7·hg3_walk byte-green drift ⇒ revert chain leg ENTIRELY, store-poke fallback CLOSED (stop-9) / pump-flip site appears under `host/gx/**` ⇒ census stop-5 violation, revert (stop-12) / pin move incl. glue fnv WITHOUT gen edit ⇒ STOP disclose revert (stop-14). Pins (card §3 verbatim): "gitlink 8369a016f (bump = morning-pack §8 row B only); trio c5dbc75d/18011B + d5ede9bb/29799B + 0da56e92/12082B; L9/L8 fnvs; supply goldens; L9S2_* rows; run.sh 14×EXIT=0; host/input/** ZERO edits … pump flip under host/gx/** (census stop-5 law); **waiver law: 93f0e5fa-only (lands with v8's one disclosed commit), ANY other move needs Scott's explicit OK (ERRATA-4 §F)**". **T6b firewall:** leg A consumed read-only — zero re-type of A1–A6/`gx_dl.mk` link rows/`gx_logo_driver.cpp`/`bringup.mk` mirror (landed T6a surface), `pso_input.h` face never opened (incl. v8 H4 :69-70 zone), `gx_dl.mk` touched ONLY iff link face demands (card §3 MAY); `run_tasks` REAL slice = T6b's, pump wrapper flag-gate = T6a's — never conflated; 286-arming stays T9b's precondition surface.

## 5. Commit spec

Own-path exactly: `host/bringup/gen_ladder9_trial.py` · `host/bringup/include/ladder9_trial_prelude.h` · `host/bringup/hg3_trial_seam.cpp` · `host/bringup/hg3_trial_test.cpp` (+ `host/gx/dl/gx_dl.mk` ONLY iff link face demands) + receipt `docs/p3-t6b-land-1.md`; glue regen manifest + fnv MOVES legit (fail-loud re-cert, ledger §4); prelude edit = drop `void run_task();` from COUNTED externs comment ONLY. Message skeleton: `P3-T6B-LAND-1 (build seat, 1ev/cap2, ZERO-BUILD until battery; HEAD <sha> verified same-turn at write AND commit step; submodule gitlink 8369a016f ls-tree same-turn, checkout untouched; run_task/update_title_prompt VERBATIM slices + add_parent promotion + run_tasks REAL + g9_snd 0x52D01-once; G-1..G-4+C-1..C-3; typed-form checks {97}>=1/{95}==0/0x20000000==0/0x8-alone; presses post-w32; hg3 +4 receipt grep figure, driver 42 Δ0, menu 14/14, k4 0, waiver PRE==POST; stops honored per card §4; disc paths never printed; no -A/amend/push/kanban; Scott Lowry identity. Claims==stat: <own-path list>)`. Next-wake: T6b green ⇒ arm T7 via `docs/p3-t78-consolidate-1.md` (sibling-owned, cite-only; `5f75f60` chain).

**HARD CAP 25 min seat wall-clock.** At cap: commit PARTIAL — typed hunks plus this brief's unfinished grep rows explicitly flagged (command + expected vs observed), stop-datum citing the blocker; never push, never exceed event cap, never type blind past cap. *Claims==stat: docs/p3-t6b-seat-brief-1.md*
