# P3-T1-PRESHEET-1 — rung T1 payload-arm past the apply_settings NULL gate, pre-authored zero-build (seat types verbatim)

Authored at pso-metal HEAD `404b6e7` (git rev-parse same-turn), submodule
`external/pso-decomp` READ-ONLY detached `6b38b538372ce6d9bba71d318709940398ae89d3`
(git submodule status same-turn; every era cite object-level `git show 6b38b53837:<path>`
THIS turn; tip `8369a016f` present locally, [tip] cross-checks object-level only).
Source: docs/p3-title-census-1.md rung T1 row + §5 stop-conditions; companions read in
full THIS turn: AGENTS.md, p3-title-census-1, p2-rd-input-1, p3-input-live-1, p3-rc-prep-1
(hunk map), p3-rd4-presheet-1 (zero-pin-move ledger). ZERO-BUILD: no make/test/preview,
no seat, no `build/**` write; file set = this doc only. Disc paths never printed;
local_assets path-class names only; no kanban.

**Scope (census T1):** transient non-NULL SystemSaveData stand-in (HG3.281c canary
grammar promoted to a golden leg) → apply_settings tail → open_title_scene → change-state
machine → `create_mode_scene` case 0 → TTitleScene shell ctor count.
File: `host/bringup/hg3_trial_test.cpp` EDIT ONLY. Events: 1.

## 0 — Era authority (what the payload must satisfy, read verbatim this turn)

`src/pso/ui/frontend/TAdTimeSetGC.cpp:885-899` @pin:

```
void TAdTimeSetGC::apply_settings() {
    SystemSaveData *state = (SystemSaveData *)TAdSinglePlyChrSelectGC::get_global_state();
    if (state == NULL) { change_state(1); return; }
    TLanguage::set_language(state->language);
    update_music_stream_gain(state->music_stream_gain);
    set_cue_stream_user_gain(state->cue_stream_gain);
    TLobby::init_sound_mode();
    unload_lobby_scene_resources();
    load_lobby_scene_resources();
    TAdMultiChgGameModeGC::open_title_scene();
}
```

The gate reads ONLY the pointer (`get_global_state` = verbatim
`return (u8 *)system_save_payload;`, `TAdSinglePlyChrSelectGC_8001ED80.cpp:5-7`) and then
THREE fields: `language @0x7`, `music_stream_gain @0x4`, `cue_stream_gain @0x6` of era
struct `SystemSaveData` (`include/pso/ui/frontend/TAdSinglePlyChrSelectGC.h:35-47`,
`LAYOUT_ASSERT sizeof == 0x11C` :49 — read this turn; offsets follow from
`u32 checksum; s16 music_stream_gain; s8 cue_stream_gain; s8 language;`). No checksum
validation, no size probe on this path — passing the NULL gate is purely pointer-shape.
Downstream (era): `open_title_scene` = sync + mode 0 + change 1
(`TAdMultiChgGameModeGC_8023E7A8.cpp:313-317`, read this turn); frame wrapper 3-case
machine destroy→create (`:494-509` read this turn); `create_mode_scene` case 0 =
`game_mode_scene_instance = new TTitleScene(tl_01)` (`:336-338`).

**Honesty law (census §5.6, O1):** the arm below is a SYNTHETIC test-minted buffer — a
SystemSaveData-SHAPED block that passes the NULL gate so the WALK can continue; it
carries NO era save semantics (zeroed except `language=1`), is armed and restored
in-process around one call (HG3.281c grammar), and is NOT a memcard shim or boot supply.
Era boot stance stays NULL: HG3.277b (payload NULL) and HG5-H9 closure
(payload NULL at exit) remain green unedited. Owner default O1 ("no card shim") is
respected because no walk ever starts with a non-NULL payload.

[tip] flags (object-level @8369a016f this turn): `apply_settings` body moved :885→:873
(`TAdTimeSetGC.cpp:873/:876/:886`); `TAdMultiChgGameModeGC_8023E7A8.cpp` SPLIT — gone at
tip, successor `src/pso/ui/frontend/TAdMultiChgGameModeGC.cpp` + `_Scenes.cpp`
(ls-tree); `SystemSaveData` struct stable (`include/.../TAdSinglePlyChrSelectGC.h:36`,
LAYOUT_ASSERT :50). T1 needles are host-side only → immune to v4 re-pin code churn;
receipt must cite era lines as pin-numbers.

## 1 — Exact file + needle hunk list (old-side grep-count==1 verified same-turn at 404b6e7)

All counts via `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c '<needle>'` this turn.

| # | file | old-side needle | count | action |
|---|---|---|---|---|
| H1 | `host/bringup/hg3_trial_test.cpp` | `    reset_main_phase_state();` + newline + `    timeset.restart_main_phase();` (the pair immediately after the HG3-281c canary block close `    }` @:368; anchor line `timeset.restart_main_phase();` count) | 1 | INSERT the HG3-281e golden + HG3-281f canary block (§2) BEFORE this pair |
| H2 (optional, same file) | `host/bringup/hg3_trial_test.cpp` | `branch-discipline canary, never a boot state).` (header comment :7) | 1 | amend comment: append ` T1 golden HG3.281e adds a SECOND transient in-process arm (docs/p3-t1-presheet-1.md), same restore-next-statement grammar — still never a boot state.` |

No other file touched: prelude (`ladder9_trial_prelude.h:93/:108/:128-129`), seam
(`hg3_trial_seam.cpp:41-44/:103-142/:163/:179-188`), gen slice (`gen_ladder9_trial.py:278-291`
apply_settings VERBATIM slice incl. tail — already emitted; tail counters exist as
landed seams), run.sh — all UNTOUCHED. `initialize_lobby_title_scene` stays the counted
`ld:` stub (T2 owns the flip).

## 2 — Full typed replacement code for the payload-arm (insert block, H1)

Shape source: §0 era struct read at pin (verified — no fail-closed trip). `t1_payload`
uses the host carrier `SystemSaveData` (prelude :128, three consumed fields + checksum,
offsets byte-match era for everything the slice reads). Baselines captured as DELTAS —
order-robust against HG3-281b/281c which already fired the tail once (g9_tail_calls[0..3]
==1, g9_ld[23..29] >=2 after init-walk+281c, g9_rl[23..29]==1 after 281c).

```cpp
    /* ============ HG3-281e/S15 T1 golden: payload-arm -> title MINTS =========
     * docs/p3-t1-presheet-1.md §0/§2. SYNTHETIC stand-in (test-minted, zeroed
     * except language==ENGLISH to ride the F7 same-language early-return,
     * D-F7-4), transient arm restored next statement — O1 intact: no boot
     * supply, no card shim. Era law: TAdTimeSetGC.cpp:892-898 tail order @pin
     * + open_title_scene :313-317 + frame wrapper :497-509 + case 0 :336-338
     * (all VERBATIM slices landed via gen_ladder9_trial.py). */
    {   static SystemSaveData t1_payload;           /* carrier prelude :128; consumed-field offsets match era TAdSinglePlyChrSelectGC.h:35-47 @pin */
        memset(&t1_payload, 0, sizeof t1_payload);
        t1_payload.language = 1;                    /* F7_LANGUAGE_ENGLISH (f7_seat.h:22) */
        reset_main_phase_state();
        multi_chg_game_mode_state = 8; chg_game_mode_state_synced = 8;
        game_mode_scene_change_state = 0; game_mode_scene_instance = &timeset;
        int cs_e = g9_change_state_calls, ti_e = g9_title_ctor, qd_e = g9_queued_destroy_calls;
        int pr_e = g_present_calls, rt_e = g_render_tick_calls, log_e = g9_log_n;
        int tb_e[6], lb[7], rb[7];
        for (int i = 0; i < 6; i++) tb_e[i] = g9_tail_calls[i];
        for (int i = 0; i < 7; i++) { lb[i] = g9_ld[23+i]; rb[i] = g9_rl[23+i]; }
        system_save_payload = &t1_payload;          /* TRANSIENT arm — the T1 stand-in */
        timeset.apply_settings();                   /* REAL slice :885-899 — TAIL branch */
        system_save_payload = NULL;                 /* restored next statement (281c grammar) */
        {   static const char *const T1_TAIL[18] = {   /* era :892-898 call order, two-source vs era file */
                "t:language", "t:gain", "t:cue-gain", "t:sound-mode",
                "rl:lobby.free_global", "rl:tex.chr_sel_slot_free", "rl:tex.select_cursor_free",
                "rl:tex.select_gamen_free", "rl:tex.player_tex_free", "rl:tex.midashi_free",
                "rl:lobby.destroy_global",
                "ld:lobby.init_title_scene", "ld:tex.midashi", "ld:tex.player_tex",
                "ld:tex.select_gamen", "ld:tex.select_cursor", "ld:tex.chr_sel_slot",
                "ld:lobby.update_cursor" };
            int okv = g9_log_n == log_e + 18;
            for (int i = 0; okv && i < 18; i++) okv = !strcmp(g9_log[log_e + i], T1_TAIL[i]);
            int deltas = g9_tail_calls[0] == tb_e[0] + 1 && g9_tail_calls[1] == tb_e[1] + 1
                      && g9_tail_calls[2] == tb_e[2] + 1 && g9_tail_calls[3] == tb_e[3] + 1
                      && g9_tail_calls[4] == tb_e[4] && g9_tail_calls[5] == tb_e[5];
            for (int i = 0; i < 7; i++) deltas = deltas && g9_ld[23+i] == lb[i] + 1
                                            && g9_rl[23+i] == rb[i] + 1;
            CHECK(okv && deltas && g9_change_state_calls == cs_e
                  && multi_chg_game_mode_state == 0 && chg_game_mode_state_synced == 8
                  && game_mode_scene_change_state == 1 && game_mode_scene_instance == &timeset
                  && system_save_payload == NULL,
                  "HG3.281e-a/S15-T1 golden: non-NULL stand-in drives the FULL era tail in :892-898 order (18-note vector; unload = reverse walk over the 7 lobby pairs 29->23, load = forward 23->29, call_funcs_reverse/run_load_callback_table REAL riders gen :172-177) — NO :888 early-return (change_state count unmoved), open_title_scene REAL stores (synced 8 one-behind, mode 0, change 1), live scene untouched, payload back to NULL");
        }
        int st1 = -1;
        run_game_mode_select_frame();               /* case 1: destroy the time-set shell */
        st1 = game_mode_scene_change_state;
        run_game_mode_select_frame();               /* case 2: create case 0 -> MINT title */
        CHECK(g9_queued_destroy_calls == qd_e + 1 && st1 == 2
              && g9_title_ctor == ti_e + 1 && g9_title_parent_is_tl_01
              && game_mode_scene_instance != NULL && game_mode_scene_instance != &timeset
              && game_mode_scene_change_state == 0
              && g_present_calls == pr_e + 2 && g_render_tick_calls == rt_e + 2,
              "HG3.281e-b/S15-T1 golden walk: the REAL change-state machine walks 1->2->0 on the post-arm stores — time-set destroyed exactly once (queue_destruction counted deferral), create_mode_scene case 0 MINTS TTitleScene(tl_01) through the era switch (shell ctor counted — T3 owns the real ctor); frame spine law held (2 frames -> present==render_tick delta-for-delta, R9); title REACHED by the chain, not by store poke");
        game_mode_scene_instance = NULL;
        multi_chg_game_mode_state = 29; chg_game_mode_state_synced = 29; game_mode_scene_change_state = 0;   /* harness restore (era .data mutable); payload stays NULL */
    }
    /* HG3-281f T1 canary (can fail): planted NULL restores the EARLY-RETURN on
     * the IDENTICAL pre-state — proves 281e flipped by the ARM, not residue. */
    {   reset_main_phase_state();
        multi_chg_game_mode_state = 8; chg_game_mode_state_synced = 8;
        game_mode_scene_change_state = 0; game_mode_scene_instance = &timeset;
        int cs_f = g9_change_state_calls, ti_f = g9_title_ctor, log_f = g9_log_n;
        int tb_f[6]; for (int i = 0; i < 6; i++) tb_f[i] = g9_tail_calls[i];
        timeset.apply_settings();                   /* payload NULL — era boot stance */
        CHECK(g9_change_state_calls == cs_f + 1 && g9_change_state_last == 1
              && g9_log_n == log_f + 1 && !strcmp(g9_log[log_f], "x:change-state")
              && g9_tail_calls[0] == tb_f[0] && g9_tail_calls[1] == tb_f[1]
              && g9_tail_calls[2] == tb_f[2] && g9_tail_calls[3] == tb_f[3]
              && multi_chg_game_mode_state == 8 && game_mode_scene_change_state == 0
              && g9_title_ctor == ti_f && game_mode_scene_instance == &timeset,
              "HG3.281f T1 canary TRIPPED (teeth): planted NULL restores the :888-891 early-return — change_state(1)+return ONLY (single note x:change-state), tail counters frozen, stores unmoved, title never re-minted; 281e ran the OPPOSITE branch on identical pre-state, so the gate can fail");
        game_mode_scene_instance = NULL;
        multi_chg_game_mode_state = 29; chg_game_mode_state_synced = 29; game_mode_scene_change_state = 0;
    }
```

(Requires `<cstring>` memset/strcmp — both already used in-file: `memset` @:355,
`strcmp` @:152. No new includes.)

## 3 — Walk-leg expectations (post-arm transitions the seat asserts)

| Step | Fires (era law) | Host witness expected |
|---|---|---|
| arm `system_save_payload=&t1_payload` | — (test store) | prelude extern moves |
| `apply_settings` gate :888 | NOT taken | `g9_change_state_calls` +0 |
| tail :892-898 | set_language REAL chain (same-language early-return 0), gains, init_sound_mode, unload (reverse 29→23), load (forward 23→29), open_title_scene | 18 notes `T1_TAIL` exactly; `g9_tail_calls[0..3]` +1 each; `g9_ld[23..29]`/`g9_rl[23..29]` +1 each; `f7_tl_set_language(1)` returns 0 (idempotence, F7d precedent) |
| `open_title_scene` :313-317 | sync + mode 0 + change 1 | stores `synced==8, multi==0, change==1` |
| frame 1 (`run_game_mode_select_frame` case 1) | destroy live instance | `g9_queued_destroy_calls`+1, instance NULL, change 2; spine +1 present/+1 tick |
| frame 2 (case 2 → `create_mode_scene` case 0) | `new TTitleScene(tl_01)` | `g9_title_ctor`+1, `g9_title_parent_is_tl_01`, instance ≠ NULL, change 0; spine +1/+1 |
| restore | payload NULL + mode stores 29/29/0 | HG5-H9 closure CHECK (:433, payload NULL) unedited, green |
| canary :888-891 | early-return | `g9_change_state_calls`+1, last==1, note `x:change-state` ONLY (+1 log), tail/title frozen |

No `change_state(1)`→store coupling on the golden path: `TAdTimeSetGC::change_state` is
a COUNTED shell (seam :179) — the walk is driven by `open_title_scene`'s REAL store slice.

## 4 — Gate sketch (era-law + census-anchored; NO thresholds from our own decode)

Meter = note vector + counters + store reads, two-source against the era file order
(census §4 T1 row: "meter = notes/counters, two-source vs era file order"). Every
expected value above derives from §0 era bodies already landed verbatim
(gen `:278-291`, `:172-177`) or from the era table order
(`lobby_scene_release_callback_table` 7 pairs, LOBBY_ROSTER gen :319-326 byte-guarded).
No pixel/raster/decode numbers appear in T1 at all. Strict-vector law: trial vector is
strict per hg3_trial_seam comment law (census §5.4) — order, not just presence.

## 5 — Canary

HG3.281f (§2): planted NULL on the identical pre-state MUST trip the :888-891
early-return (single `x:change-state` note, tail frozen). Teeth = discrimination:
281e ran the opposite branch minutes earlier on the same setup. Grammar = in-process,
immediately-restored (HG3.281c precedent, not the F7f fork — no LOUD exit involved;
fork class reserved for LB-3 paths). A canary that cannot fail = decoration (AGENTS §1);
here the golden leg itself is the proof-of-contradiction.

## 6 — Receipts: what moves, what stays; collision check

MOVES (all inside the hg3_trial binary):
- `hg3_trial_test` PASS meter: 61/61 → **64/64** (3 new CHECKs; current 61 =
  `grep -o "CHECK(" | wc -l` on `git show HEAD:` this turn; run.sh:64 prints EXIT=0,
  meter from the binary's own printf).
- hg3_trial internal note/counter totals (g9_log_n final, g9_tail_calls, g9_ld/rl[23..29],
  g9_title_ctor, g9_queued_destroy_calls, g_present/g_render_tick) — leg-local, no
  external consumer asserts absolutes across the 281 region (HG3.281b runs BEFORE the
  new legs and asserts `t0==0` at its own baseline: unharmed).
- Optional cosmetic: run.sh:62 rung-6 prose says "apply_settings NULL-branch leg ONLY
  (O1 era-true: no shim, no SystemSaveData supply)" — becomes partially stale (a
  transient golden arm now exists; no boot supply still). Census T1 file list is
  hg3_trial_test.cpp ONLY → seat does NOT edit run.sh; integrator folds one prose line
  into the next bringup receipt. Disclosed, not papered over.

STAYS (byte-green, same-commit verifiable by re-run):
- All other suite meters: ladder7 62/62, hg3_walk 26/26, hg3_input 17/17, logo,
  frames/frames+exit, menu 13/13, window FIXTURE, VI PROOF keys, link 8/8 (rd4 §5 table
  + p2-rd-input §2 ledger).
- Generated-slice fnv/sha manifest (`gen_ladder9_trial.py` outputs), `ladder9_trial_prelude.h`,
  `hg3_trial_seam.cpp` — ZERO edits → zero drift-guard events.
- `host/bringup/waiver-header.sha256` pin, local_assets fnvs (rc-prep §3 goldens):
  untouched.
- HG3.277b/HG3.281a-d/HG5-H9 leg texts: unedited (insertion is between blocks).

COLLISION CHECK:
- vs `p3-rd4-presheet-1` (zero-pin-move promise): rd4 edits ONLY
  `host/gx/dl/gx_logo_driver.cpp` L9-S2/S3/U1 + macro band, promises ZERO pin moves and
  logo-suite CHECK-count 2. T1 edits ONLY `hg3_trial_test.cpp` and promises ZERO moves
  to logo/frames pins. Disjoint files, disjoint suites → compatible.
- vs R-c seat in flight (rc-prep §1 hunk map): `gx_menu_dl.h` / `gx_menu_driver.cpp` /
  `preview.sh` menu block / `RB_CANARY_MAX` — zero intersection with
  `hg3_trial_test.cpp`. rd4:199 cites hg3_trial_test.cpp:462-470 only as GRAMMAR
  precedent (citation, not claim). **No file claimed by both sheets and T1 → no
  STOP-level collision.** Census §4 T1 row independently lists this file.
- Submodule: untouched, gitlink @6b38b53837.

## 7 — Build-event estimate + stop-conditions

- Estimate: **1 event** (edit hg3_trial_test.cpp → rebuild bin/hg3_trial_test via
  existing bringup.mk rule → run.sh). Cap 2 (one fix retry). Census §4 agrees.
- STOP (any): (a) any byte-green suite drifts (census §5.4 — trial vector strict;
  revert, report); (b) note-vector mismatch that can't be traced to §0 era order
  (means a seam/gen moved under this sheet — re-anchor, never edit gates blind, rd4
  RE-ANCHOR RULE); (c) owner rejects transient-payload golden (census §5.6, O1
  escalation: memcard/SystemSaveData lane first); (d) re-pin v4 lands mid-seat and the
  H1 needle pair is gone → re-anchor at new tip, era cites stay pin-cited (census §5.5);
  (e) F7 seat-side `f7_tl_set_language(1)` early-return not 0 at leg position (would
  mean the golden walk's language state differs from canary's proven posture) → STOP,
  report actual, D-F7-4 no invented supply.
- This sheet itself: 0 events, 0 launches, 0 disc reads.

## 8 — What T2/T3 can pre-author off T1's shape

- **T3** (real ctor): T1's arm preamble (`payload → apply_settings → open_title_scene →
  2 frames → case 0`) becomes the reusable entry to reach the ctor; T3 then only swaps
  the counted `TTitleScene::TTitleScene` shell (seam :182) for note-vector legs on era
  ctor order `TTitleScene.cpp:336-382` — its golden leg asserts off `ti_e+1` deltas that
  T1's legs already establish as the only other title-ctor firers (HG3.279a + 281e-b),
  so T3's counter expectations are pinned by T1's receipt.
- **T2** (real supply): `g9_ld[23]` (`ld:lobby.init_title_scene`, counted macro seam
  :136) now fires on a golden path twice per run (281e + init-walk); T2 flips pair-23
  load half to the REAL slice + env-fed GVM (`GX_LOGO_GVR` fail-closed grammar
  precedent — READ-ONLY precedent cite, driver HOT); T1's delta-style baselines show
  how to keep walker asserts order-robust across that flip. T2's remaining blocker is
  the staging/fixture event (census §3: exactly one new ask `Title_eng.prs`), not code.
- **T5**: post-arm title-present frames reuse T1's frame-spine expectations (§3 rows)
  as their pre-arm invariant block.
- HG3-292/293-style INTERACTIVE confirm (input pump drives `is_decide_pressed`
  `TAdTimeSetGC.cpp:905-911` → real call site of apply_settings) rides on
  `pso_input_pump_live` (p3-input-live §2) — T1's store-level arm is the walk witness,
  the pump flip stays 286's; open question census §5/Q1 (store-level accepted?) is
  answered GO by this sheet's design but owner word still governs.

Discipline: zero builds, zero launches; era reads object-level @`6b38b53837`, tip reads
object-level only for [tip] deltas; host reads `git show HEAD:<path>` at `404b6e7`
same-turn; disc paths never printed, local_assets path-class names only; own-path add
exactly this doc; no -A, no amend, no push; no kanban.
*Claims==stat: docs/p3-t1-presheet-1.md*
