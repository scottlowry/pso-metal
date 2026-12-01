# P3-T78-POSTLAND-1 — T7/T8 post-landing anchor recheck (docs only, ZERO-BUILD, authored 2026-12-01)

Purpose: per-row post-landing anchor re-verify of the T7/T8 family against the landed tree. The T7
brief (`docs/p3-t7-seat-brief-1.md` at `e5adf7e` + dirt-errata `e13b9ca`), the T8 brief
(`docs/p3-t8-seat-brief-1.md` at `4067bca` + dirt-errata `5916d96`), their shared checklist
(`docs/p3-t78-consolidate-1.md` at `83c2d61`), and the wake-pack §9.3 banked-rows paragraph
(`docs/p3-wake-pack-1.md`) ALL predate the seat-5 landing `f82e564`. Every needle string and
line-cite re-grepped at live HEAD `521b458` (write-step; commit-step re-resolved same-turn — see
commit trailer). Sibling doc commits since dispatch (2e7eae8 T3-ARM-1, a280bcd SUPPLY-PREFLIGHT-1, 23b251a T45-POSTLAND-1, 521b458 BK-ARM-1) — PLUS post-write (8d96e57 BK-ARM-1-DISCLOSURE, 930b86c waiver-audit, 92f7064 own-path removal of this file) — are all docs-only; host/ diff EMPTY; code delta 0. Discipline: committed reads only (`git show HEAD:` /
`git ls-tree` / `git cat-file` / `git grep HEAD` / era reads object-level via
`git -C external/pso-decomp show 8369a016f:<path>` — checkout untouched, gitlink 8369a016f never
moved); working tree never read as source; live sibling docs stayed out, cited read-only; no builds;
disc paths never printed; local_assets path-class only; Scott Lowry identity.

## Standing re-read laws (errata-applied, f82e564)

1. **0-M + untracked build dirs** (19 dirt-stamps; authoritative command `git status --porcelain |
   grep -c '^ M' == 0`): at write-step HEAD `521b458` → **0** (was 13 M as-found at authoring).
   Untracked: `build/bringup/`, `build/gxdl/`, `build/gxwindow/`, `build/input/`, `build/vi_branch/`
   (the 5 §9.3-named dirs — all present, never committed) **plus `scratch/`** (a 6th untracked entry
   NOT named in §9.3's list — flagged honestly, not a §9.3 violation: it is not one of the five
   named build dirs and is not tracked).
2. **Waiver 93f0e5fa-only** (ERRATA-4 §F): `git cat-file blob HEAD:build/waivers/pso_assert_waivers.h |
   shasum -a 256` → `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` — **CONFIRMED**,
   equals the v8-landed sha; any other move = Scott's explicit OK.

## Verdict up front — T7/T8 NOT SEAT-READY at 521b458

The seat-5 landing (`f82e564`, v7–v11 batch) landed the v8 REPIN + waiver flip only. T3, 285/286
flips, T6b, T7, T8a/b/c are ALL unlanded. Every T7 §1 precondition row P2/P3/P4/P7 and every T8
§1 leg row fails at HEAD. Per-doc seat-ready flags: **T7 brief: NO. T8 brief: NO. T78 consolidate:
NO. Wake-pack §9.3 banked rows: cite-only, NOT seat-ready.** No T7/T8 land receipts exist at HEAD
(`docs/p3-t7-land-1.md`, `docs/p3-t8a-land-1.md`, `docs/p3-t8b-land-1.md`, `docs/p3-t8c-land-1.md`
ALL ABSENT). The known T8 open item from the t9 census is carried honestly in §5 below.

## §1. T7 brief (e5adf7e + e13b9ca) — per-row recheck

Baseline @593580d (pre-landing): all FAIL by design; brief §2-B until chain lands. Re-run at
521b458:

| row | command | expected | live HEAD | verdict |
|---|---|---|---|---|
| P1 | `git log --oneline -1 --grep 'REPIN-V11-SEAT'` (subject match) | green REPIN-V11-SEAT atop sheet 6ede866 | f82e564 subject-match YES; `6ede866` ancestor of f82e564 YES; waiver `93f0e5fa…` (above) | **CONFIRMED** |
| P2 | prelude `grep -c 'TTitleMenu'` | ≥1 | **0** | **BROKEN** (T3 unlanded) |
| P2 | seam `grep -n 'g9_log\[' \| head -1` | cap 512 | `:28` `g9_log[256]` / `:29` guard `< 256` — cap **256** (prelude :173 same) | **BROKEN** (T3 unlanded) |
| P3 | `git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/` | ≥1 under `host/input` ONLY; n286=8; papers ancestors | **0 hits** (input_state.cpp:41 still `= 0`); papers 229ec69/056129a both ancestor YES (papers landed, code NOT) | **BROKEN** (flips unlanded) |
| P4 | gen `grep -c 'update_title_prompt'` | ≥1 | **0** | **BROKEN** (T6b unlanded) |
| P5 | era reachability law: TTitleScene.cpp:342-344 suspend / :248-254 un-suspend via TScreenFadeIn / :365 mint / :274-302 run_task / :262-271 dispatch_title_choice / :276-285 probe_card_slot branch / TScreenFadeController.cpp:96-105 fade-in law | all era cites exact | **ALL EXACT** — :342-344 suspend_update block ✓; :248-254 set_flag_and_clear_download ✓; :365 `new TScreenFadeIn(tl_fade, destroy_download_server);` ✓; :274 run_task signature ✓; :262-271 dispatch_title_choice ✓; :276-285 probe_card_slot ==0 branch ✓; TScreenFadeController.cpp:96-105 `alpha - 8.0f` ≤0 ✓ | **CONFIRMED** (era law unchanged) |
| P6 | test `grep -cF "'{95}'"` | today 0 | **0** | **CONFIRMED** (expect-0) |
| P6 | test `grep -c '0x20000000'` | expect 0 | **0** | **CONFIRMED** (expect-0) |
| P6 | test `grep -cF 'pso_input_key_report({97},1)'` | ≥1 post-landing | **0** | **BROKEN** (T7 unlanded — pre-landing expectation) |
| P7 | typed-form-blind inventory: `void TTitleMenu::handle_cursor_input() {` / `cursor = cursor - 1;` / `play_sound_effect(0x54100` / `state = 2;` / `play_sound_effect(0x40042309` / `TTitleMenu` in gen | every needle count==1 at seat HEAD | all **0** (gen:183 `game_mode_scene_change_state = 2;` is NOT the T7 needle — different context) | **BROKEN** (T7 unlanded) |
| meter | hg3 truth/label | +10 ⇒ 80/81 truth (post-T7) | **63 truth / 64 label** (grep -c CHECK( = 64; truth = 63 per label−1 law) — NOT landed | **BROKEN** (T7 unlanded) |
| meter | driver | 42 | **42** (gx_logo_driver.cpp CHECK count) | **CONFIRMED** (Δ0) |
| meter | menu printf | 14/14 | **13/13** proxy; naive file-grep 8 / call-site 7 (NOT the meter); R-c unlanded | **BROKEN** (R-c unlanded; 14/14 is the post-R-c expectation) |
| meter | run.sh | 14 | **14** (`grep -c 'EXIT=0'`) | **CONFIRMED** |
| meter | g9_log cap | 512 | **256** (seam :28 / prelude :173) | **BROKEN** (T3 unlanded) |
| meter | ladder7 62/62, walk 26/26, input 17/17 | Δ0 | cited from meter ledger (`docs/p3-meter-ledger-1.md`); ZERO-BUILD — not re-run, not fabricated | cited (not run) |
| L3 | test forked-child grammar :461-463 | fork+_exit+waitpid | **EXACT** — :461 `pid_t kid = fork();` :462 `if (kid == 0) _exit(child_walk());` :463 `int st = 0; while (waitpid(kid, &st, 0) < 0) { }` | **CONFIRMED** |
| exit(9) | test `grep -c 'exit(9)'` | ≥1 (L3 grammar) | **5** (lines 15/130/267/481/535 — none in the L3 cite region; grammar present, not necessarily in :461-463) | **CONFIRMED** (count ≥1) |
| L1/L2 | gen needles (above) | ≥1 each | all 0 | **BROKEN** |

**T7 verdict: NOT SEAT-READY** — P2/P3/P4/P7 FAIL; T3/285-286/T6b unlanded. Apply-anchors-doc-first; do
NOT arm T7.

## §2. T8 brief (4067bca + 5916d96) — per-row recheck

| row | command | expected | live HEAD | verdict |
|---|---|---|---|---|
| all | stacked-after law (T7 P1–P4 green) | all green | P2/P3/P4 FAIL | **BROKEN** (stacked-after law; T8 does not start) |
| T8a | gen `grep -c 'handle_cursor_input'` | ≥1 | **0** | **BROKEN** |
| T8b | gen `grep -cF 'new TScreenFadeOut(tl_fade, queue_destruction_and_cleanup);'` | ==1 | **0** | **BROKEN** |
| T8c | gen `grep -cE 'enter_chg_game_mode\\|enter_game_mode_change\\|request_change_game_mode\\|open_keyboard'` | ≥4 | **0** | **BROKEN** |
| typed-blind | every [after-T7] quote-needle count==1 | all ==1 | all 0 | **BROKEN** |
| T8a | gen `grep -cE 'this->alpha \\+= 8\\.0f;\\|this->alpha = 255\\.0f;\\|suspend_update\\(\\);'` | ≥3 | **0** | **BROKEN** |
| T8a | gen `grep -c 'TScreenFadeOut::run_task'` | ≥1 | **0** | **BROKEN** |
| T8a | gen `grep -cE 'step_fade_opacity_(increase\\|decrease)\\|init_fadeout_state\\|screen_fade_controller'` | expect 0 | **0** | **CONFIRMED** (expect-0) |
| T8a | seam `grep -cE 'g9_fade_cb\\|g9_fade_alpha'` | ≥2 (A-3) | **0** | **BROKEN** |
| era | TScreenFadeController.cpp:211-220 / :236-245 / :25 / :223-232 | twin-trap guard cites exact | **ALL EXACT** (:211-220 decrease ✓ :236-245 increase ✓ :25 global ✓ :223-232 init_fadeout_state ✓) | **CONFIRMED** |
| era | TScreenFadeOut::run_task (in TScreenFadeController.cpp) | 32-tick golden 8..255, callback-once@32 | **:72** `alpha += 8.0f` / `>= 255.0f` ✓ — 32 ticks ✓ | **CONFIRMED** (era law unchanged) |
| era | MallocLoadFilePrc.cpp:1392-1406 | load-phase variant `tl_fade->run_tasks()`, NOT title ticker | **EXACT** — :1392-1406 `tl_fade->run_tasks()` + `render_nodes()` ✓ | **CONFIRMED** |
| T8b | pmf order + `MAIN_PHASE_MODEM_CHECK` ≥1 | B-2 intake | **0** (gen grep) | **BROKEN** (T8b unlanded) |
| T8c | `p9_counted_scene_mint` ≥4 arms 5/6/21/3 | ==1 per T9a marker (5) | **0** | **BROKEN** (T8c unlanded) |
| T8c | `p9_fail_loud_mode_scene` roster 26→22 | receipt grep figure; era line as trailing comment | **4** gen rows (baseline @c1cfd28 unchanged) | **CONFIRMED** (baseline unchanged; 26→22 is the post-T8c expectation — NOT landed) |
| T8c | T9a marker `p9_counted_scene_mint(5)` | present | **0** | **BROKEN** |
| meter | T8a +3 / T8b +3 / T8c +2; terminal 103 truth/104 label | deltas authoritative | NOT landed — hg3 still 63/64 | **BROKEN** (T8 unlanded) |
| era | F10 swap machine _Scenes.cpp:492-507 (state machine; queue_destruction :498; state 2 → create_mode_scene) | F10 cite exact | **ALL EXACT** (:492-507 ✓; :340-341 case 5 `new TAdSelectGameModeGC(tl_01)` ✓; :299-303 open_select_game_mode_scene state=5 ✓; :391 case 21 TAdExNetConfirmGC ✓; :417 case 3 TAdDialingSelectGC ✓) | **CONFIRMED** (era law unchanged) |
| bringup.mk | :308/:320 v6/v8 vs :60-81 T8 line-disjoint | re-anchor at seat HEAD | line-drift — :308/:320 = prs_glue.cpp guard block; :60-81 = mkdir block; NOT exact at HEAD | **SHIFT** (era-pin; re-anchor at seat HEAD per T8's own law — not re-verified) |

**T8 verdict: NOT SEAT-READY** — all three legs FAIL; stacked-after law (T6b/T7 unlanded).

## §3. T78 consolidate (83c2d61) — per-row recheck

Baseline re-verified @c1cfd28 (pre-land) — re-run at 521b458:

| row | expected | live HEAD | verdict |
|---|---|---|---|
| §1 hg3 truth/label | 63/64 | **63 truth / 64 label** (grep 64, truth 63) | **CONFIRMED** |
| §1 g9_log cap @:28 | 256 | **256** (seam :28) | **CONFIRMED** (T3 unlanded) |
| §1 driver | 42 | **42** | **CONFIRMED** |
| §1 prelude TTitleMenu | 0 | **0** | **CONFIRMED** (T3 unlanded) |
| §1 run.sh | 14 | **14** | **CONFIRMED** |
| §1 waiver | landed d4382fcd@c1cfd28 → now 93f0e5fa | **93f0e5fa…** | **SHIFT** (v8-landed; expected — errata-applied) |
| §1 gitlink | 8369a016f | **8369a016f5f2ca900945c77e2c43a31989e13975** | **CONFIRMED** |
| §1 pump flip-assign sites | 0 | **0** | **CONFIRMED** (flips unlanded) |
| §1 gen fade/nav markers (`handle_cursor_input\\|update_title_prompt\\|TScreenFadeController\\|"fade"`) | 0 | **0** | **CONFIRMED** |
| §1 seam snd/fade counters | 0 | **0** (g9_fade_cb/alpha 0; no snd counters) | **CONFIRMED** |
| §1 p9_fail_loud_mode_scene gen rows | 4 | **4** | **CONFIRMED** |
| §1 0x54100\\|0x40042309 gen | 0 | **0** | **CONFIRMED** |
| §1 k4 ABSENT | absent | **ABSENT** | **CONFIRMED** |
| §1 13 M as-found | 13 M → now 0 M + untracked build/ | **0 M** + 5 named untracked build dirs + scratch/ | **SHIFT** (errata-applied) |
| §3 v8 landed + waiver 93f0e5fa PRE==POST | green REPIN-V11-SEAT atop 6ede866 | f82e564 YES; 6ede866 ancestor YES; waiver 93f0e5fa | **CONFIRMED** |
| §3 T3 landed (cap 512 + TTitleMenu ≥1) | ≥1 + cap 512 | prelude TTitleMenu **0**; cap **256** | **BROKEN** |
| §3 285/286 flip CODE | ≥1 under host/input ONLY | **0** sites | **BROKEN** |
| §3 T6b landed (update_title_prompt ≥1) | ≥1 | **0** | **BROKEN** |
| §3 T6a NOT prereq | no command (row 7 = gx_dl link) | row 7 link plumbing only — no command | N/A |
| §3 leg-to-leg chain (T8a→T8b→T8c) | needle count==1 | all 0 | **BROKEN** |
| §4 T7 0x54100 gen | ≥1 | **0** | **BROKEN** |
| §4 T7 0x40042309 gen | ≥1 | **0** | **BROKEN** |
| §4 T7 `cursor = 3` gen | ≥1 | **0** | **BROKEN** |
| §4 T7 `pso_input_key_report({97},1)` test | ≥1 | **0** | **BROKEN** |
| §4 T7 `{95}` test | expect 0 | **0** | **CONFIRMED** |
| §4 T7 `0x20000000` test | expect 0 | **0** | **CONFIRMED** |
| §4 T7 `exit(9)` test | ≥1 | **5** | **CONFIRMED** |
| §4 T8a alpha trio | ≥3 | **0** | **BROKEN** |
| §4 T8a twin zero-grep | expect 0 | **0** | **CONFIRMED** |
| §4 T8a TScreenFadeOut::run_task gen | ≥1 | **0** | **BROKEN** |
| §4 T8a seam g9_fade_cb\\|g9_fade_alpha | ≥2 | **0** | **BROKEN** |
| §4 T8b 4-handler gen | ≥4 | **0** | **BROKEN** |
| §4 T8b MAIN_PHASE_MODEM_CHECK | ≥1 | **0** | **BROKEN** |
| §4 T8c p9_counted_scene_mint | ≥4 | **0** | **BROKEN** |
| §4 T8c p9_fail_loud_mode_scene roster | 26→22 (receipt grep figure) | **4** (baseline; not landed) | **CONFIRMED** (baseline unchanged; 26→22 NOT landed) |
| §5 trio doc-row :161-163 | expect 4 | **4** (`c5dbc75d`/`d5ede9bb`/`0da56e92` at :161-163) | **CONFIRMED** |
| §5 L9 fnvs :164/:165/:169/:174 | expect 4 | **4** (40CAE59E :164; FC6DDD85 :165; 652A191B :169; 0D55D692 :174) | **CONFIRMED** |
| §5 L9S2_* | expect 33 | **33** | **CONFIRMED** |
| §5 gitlink | 8369a016f5f2ca900945c77e2c43a31989e13975 | **MATCH** | **CONFIRMED** |
| §5 waiver | 93f0e5fa… | **93f0e5fa…** | **CONFIRMED** |
| §1F driver ≠42 | 42 | **42** | **CONFIRMED** |
| §1F menu ≠14/14 | 14/14 | **13/13** (R-c unlanded) | **BROKEN** (R-c unlanded) |
| §1F run.sh ≠14 | 14 | **14** | **CONFIRMED** |
| §1F g9_log cap ≠512 | 512 | **256** | **BROKEN** (T3 unlanded) |
| §1F suspension-regime | stop-5 | era law CONFIRMED (above) | **CONFIRMED** |

**T78 verdict: NOT SEAT-READY** — §3 rows FAIL (T3/flips/T6b/T8-chain); §4 needles BROKEN.

## §4. Wake-pack §9.3 banked-rows paragraph — per-row recheck

| row | expected | live HEAD | verdict |
|---|---|---|---|
| 0-dirt | 0 M + untracked build/ | **0 M** + 5 named untracked build dirs + scratch/ (6th, flagged) | **CONFIRMED** (0 M; scratch/ flagged) |
| waiver | 93f0e5fa in tree | **93f0e5fa…** | **CONFIRMED** |
| RB_CANARY_MAX | still 7 @b14dbad (gx_menu_driver.cpp :57) — a3-fix NOT landed | **:57 `#define RB_CANARY_MAX 7`** | **CONFIRMED** |
| R-c A88C5A36 | == 0 (row 3 unlanded) | **0** | **CONFIRMED** |
| hg3 | 64 label / 63 truth (T3 unlanded) | **64 / 63** | **CONFIRMED** |
| g9_log cap | 256 @:28 | **256** (seam :28) | **CONFIRMED** |
| driver CHECK | 42 (UNMOVED) | **42** | **CONFIRMED** |
| gitlink | 8369a016f HELD | **8369a016f…** | **CONFIRMED** |
| Banked rows — T6b `5c9f4db`(+`fd16fac`+`88e4c48`+`1fe277b`) / checklist `1b2d13b` | ancestor YES | **all YES** | **CONFIRMED** |
| Banked rows — T7 `e5adf7e`(+`e13b9ca`) / checklist `83c2d61` | ancestor YES | **YES** | **CONFIRMED** |
| Banked rows — T8 `4067bca`(+`5916d96`) / checklist `83c2d61` | ancestor YES | **YES** | **CONFIRMED** |
| Banked rows — T9a `76ec006`(+`b14dbad`) / checklist `ee0a191` | ancestor YES | **YES** | **CONFIRMED** |
| Banked rows — T9b `2c22284` PARTIAL@cap / checklist `ee0a191` | ancestor YES | **YES** (PARTIAL@cap stands) | **CONFIRMED** |
| Banked rows — arm cards | TBD-verify arm-card paths | `docs/p3-t7-arm-1.md` **PRESENT** at HEAD (sibling-landed via 521b458 — note 521b458's own message Claims==stat names only `docs/p3-bk-arm-1.md` while its stat carries 3 files (bk-arm-1 + eyeball-pack-1 + t7-arm-1); Claims≠stat anomaly NOT adjudicated here — sibling doc stayed out); `docs/p3-t8-arm-1.md`/`docs/p3-t9a-arm-1.md`/`docs/p3-t6b-arm-1.md`/`docs/p3-t9b-arm-1.md` **ABSENT** | **SHIFT** (T7 arm card landed since write-turn) |
| Banked rows — serial cite-only per 334e77e §4 | no arm cards | T7 arm card exists (sibling-landed); T8/T9a/T6b/T9b arm cards ABSENT; T6b/T7/T8/T9a/T9b code ALL unlanded | **CONFIRMED** (cite-only; T7 arm card ≠ landed code) |
| §9.3 stale row: "1 M = ERRATA-6 in flight (docs/p3-meter-ledger-1.md, uncommitted)" | stale | **STALE** — ERRATA-6 landed `00d449e` (ancestor YES); now 0 M | **SHIFT** (errata-applied) |

**Wake-pack §9.3 verdict: cite-only — NOT seat-ready.** All banked rows are doc-briefs; the code
they describe is unlanded.

## §5. Known T8 open item — carried honestly (t9 census line 111)

| item | status |
|---|---|
| **T8 F10 swap to case-5 mint** (t8 presheet not landed at intake; t5 §4 T8 row prices it; t9 census line 111: "LANDED-ON-PAPER ONLY") | **LANDED-ON-PAPER ONLY** — t8 presheet NOT landed at intake; t5 §4 T8 row prices it; at HEAD 521b458 the swap is NOT landed: `p9_counted_scene_mint` = 0, `p9_fail_loud_mode_scene` = 4 (baseline, NOT 26→22), T9a marker `p9_counted_scene_mint(5)` = 0 |

This is the one open item the T8 brief/T78 consolidate cannot close on paper: the F10 swap to
case-5 mint (the T8c case-5 arm) is a paper-price, not a landed code path. T9a (`scene:create(case5)`)
depends on it.

## §6. Exact counts

- Needle rows re-grepped: **105** table rows across the five docs (T7 §1–§4: 18; T8 §1–§5: 22;
  T78 §1–§6: 42; wake-pack §9.3: 16; T8 open-item: 1; misc: 6) — all rows re-run at write-step HEAD
  `521b458`.
- **CONFIRMED** rows: **54** (era cites, 0-expect rows, pins, ancestors, dirt-law, waiver, driver,
  run.sh, hg3 label/truth, gitlink).
- **BROKEN** rows: **38** (T7/T8 legs, T3/flips/T6b unlanded, typed-form needles, T8a/b/c, T9a marker,
  menu 14/14).
- **SHIFT** rows: **5** (waiver d4382fcd→93f0e5fa by v8; 13 M → 0 M by dirt-errata; §9.3 ERRATA-6-in-flight
  stale row; bringup.mk :308/:320 line-drift; T7 arm card sibling-landed since write-turn).
- N/A: 1 (T6a NOT prereq — no command); OTHER: 7 (§5 open-item rows, header/footer).
- 0 SHIFTS of host/ era-cite line numbers: all era cites (TTitleScene.cpp :248-254/:262-271/:274-302/:276-285/:342-344/:365; TScreenFadeController.cpp :25/:72/:96-105/:211-220/:223-232/:236-245; MallocLoadFilePrc.cpp:1392-1406; _Scenes.cpp :299-303/:340-341/:492-507) EXACT at 8369a016f.
- Per-doc seat-ready: T7 NO · T8 NO · T78 NO · wake-pack §9.3 cite-only NO.

## §7. What is NOT verified (honesty)

- ladder7 62/62, hg3_walk 26/26, hg3_input 17/17, logo/frames/AV-1/prs/link — cited from the meter
  ledger, NOT re-run (ZERO-BUILD).
- `run.sh` full rc=0 — NOT re-run (ZERO-BUILD); only `grep -c 'EXIT=0'` = 14.
- Menu 14/14 (post-R-c) — NOT met (R-c unlanded); 13/13 proxy + file-grep 8/call-site 7 at HEAD.
- Upstream #432 state — NOT re-checked (no gh; not a T7/T8 gate).
- T7/T8 land receipts (`docs/p3-t7-land-1.md` etc.) — ABSENT at HEAD.
- T9a/T9b landing state — NOT re-verified here (T9 lane owns; cited via t9-census + wake-pack).
- `scratch/` untracked dir — flagged (not a §9.3-named build dir; not tracked).

*Claims==stat: docs/p3-t78-postland-1.md*
