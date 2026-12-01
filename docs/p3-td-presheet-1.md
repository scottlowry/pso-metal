# P3-TD-PRESHEET-1 — T-d (HG3.282 block) pre-typed for the T3 seat: definition cites, HEAD-state verification, carrier-shape resolution, final byte-exact text (zero-build, HEAD `206801b`)

Lane-start HEAD `206801b` (`git rev-parse` same-turn); submodule gitlink `8369a016f` (`ls-tree` same-turn; era reads object-level `git show 8369a016f:<path>` only, checkout never touched); all host counts via `git show HEAD:<path> | grep -cF` same-turn; working tree never read as source (13 M + untracked build/ as-found); live sibling docs `docs/p3-repin-426-9.md`/`docs/p3-wake-pack-1.md`/`docs/p3-seat5-arm-1.md` stayed out, cited read-only. ZERO-BUILD: no make/gen/run.sh/ninja/binaries; scratch extraction outside repo; sheets never edited.

## 1 — What T-d is (every definition cite, quoted)

- `docs/p3-t3-presheet-1.md` §1 T-d row (HEAD :113): file `host/bringup/hg3_trial_test.cpp`, needle `    timeset.restart_main_phase();` count 1, action "INSERT HG3.282 golden+canary block (§2.5) BEFORE its enclosing pair (same grammar as T1 H1 — now sits between 281f close and this line; block goes after 281f, before `reset_main_phase_state();` that precedes it — anchor on this unique line, keep T1's block order intact)".
- `docs/p3-t3-seat-brief-1.md` §6 (`abb0be2` + drift-append `9e69f49`): "the HG3.282 block inserted in `hg3_trial_test.cpp` before the `timeset.restart_main_phase();` line (`:443` base) — golden 282a + counted-leg 282b + canaries 282c/282d; it is the entire +4 meter delta."
- `docs/p3-t23-intake-1.md` (`8fd4047`) §2: "T3's OWN typed T-d block contains 4 CHECK call-sites (282a golden, 282b counted-leg args, 282c wrong-parent canary, 282d NULL-parent canary)"; §5-1: "T-d declares `static SystemSaveData t3_payload;` + `t3_payload.language = 1` against TODAY's struct at `:127`"; §6 NOT-typable-blind: "T-d's `SystemSaveData` member grammar (v7b outcome)".
- `docs/p3-post-v8-anchor-precheck-1.md` (`ca63288`) §2 seat 4–5 row: "CLEAR with 1 errata row; **T-d stays v7b-green-gated**"; §1 T3 addendum (folded as sheet §8): "T-d `static SystemSaveData` follows W2 fwd-decl shape (carrier def now `:132+`)".
- `docs/p3-t3-consolidate-1.md` (`429503c`) §6 one-line re-state: "landing grep==68 ⇒ T-d GO-and-landed (block = the entire +4); hg3 still 64 with T3 PARTIAL ⇒ HOLD STANDS, stop-datum must name the landed `ladder9_trial_prelude.h` `SystemSaveData` carrier shape (re-grep …, retype-by-name, never gate-edit; T-d severable)".

**Definition distilled:** T-d is ONE insertion hunk in `host/bringup/hg3_trial_test.cpp` — the HG3.282 golden+canary block (282a golden, 282b counted-leg args, 282c wrong-parent canary, 282d NULL-parent canary; 4 CHECK call-sites = the whole T3 meter delta 64→68 label / 63→67 truth per t23 §2 + ERRATA-3 `b591551`; sheet §3's pre-errata "67/67" claim STRUCK). T-a/T-b/T-c in the same file are text retargets that add zero CHECKs; T-d is T3's only meter-bearing test-file edit.

## 2 — HEAD state (`206801b`, all machine-checked same-turn)

| check | observed | meaning |
|---|---|---|
| T-d needle `grep -cF '    timeset.restart_main_phase();'` | **1** @test :443 | count==1 CONFIRMED |
| hg3_trial_test.cpp `grep -c 'CHECK('` | **64** label / 63 truth (`#define` :28) | T3 UNLANDED |
| T3 markers (`g9_part_ids` / `x:chr-sel-reset` / `HG3.282` code) | 0 code hits (one :221 comment mention) | T3 UNLANDED |
| T2 markers (gen `"tts"` / seam `g9_t2_`) | 0 / 0 | T2 UNLANDED |
| `waiver-header.sha256` @HEAD | `d4382fcd…` | v8 batch UNLANDED (`93f0e5fa` rides a future green commit — 426-8 §4) |
| H5 extern line (prelude) / H3 member pair / E5(b) extern block (run_prelude) | count 1 each @:162 / :195 / :265 | §8 SHIFT cites hold at HEAD |
| carrier @HEAD prelude | :107 `static SystemSaveData *get_global_state();` (use) · :127 `struct SystemSaveData { u32 checksum; s16 music_stream_gain; s8 cue_stream_gain; s8 language; };` (def) · :128 `extern SystemSaveData *system_save_payload;` | wave-2 (W2/W4) UNLANDED — t23 §1 RED zone intact |
| same-TU precedent | landed T1 281e @test :376–378: `static SystemSaveData t1_payload;` + `t1_payload.language = 1;` | T-d's instantiation grammar compiles vs today's bytes, zero delta |

### 2a — "naming carrier shape", concretely
"Carrier shape" = the concrete state of the `SystemSaveData` port carrier in `host/bringup/include/ladder9_trial_prelude.h` after v7b wave-2 lands, i.e. the three variables T-d's two payload lines bind to: (i) type NAME (renamed by the #426-era move/rename or not), (ii) MEMBER set/spelling (does `.language` survive, at what spelling), (iii) COMPLETE-TYPE availability in the `hg3_trial_test.cpp` TU (:107 use-before-:127-def is today's RED; W2 fixes it by forward-decl). The HOLD rule is a dispatch-time test: meter 68 at wake ⇒ T-d typed ⇒ GO-landed (nothing to name); meter 64 + T3 PARTIAL ⇒ T-d severed ⇒ the stop-datum must print `git grep -n 'SystemSaveData' HEAD -- host/bringup/include/ladder9_trial_prelude.h` and state landed name/members/def-line so the successor retypes §2.5's two lines BY NAME — never edit the gate.

### 2b — Shape resolved now, zero-build
- `docs/p3-repin-426-5.md` §1 W2 row (:53) + paste block (:79–80): insert `struct SystemSaveData; /* W2 (v7b): era struct TAdSinglePlyChrSelectGC.h:36 — fwd decl` BEFORE prelude :105 (`struct TAdSinglePlyChrSelectGC {`), +3 lines, "port carrier def already at prelude:127+"; W4 row (:55) + paste (:84–85): append `s32 get_card_load_sequence_state(void);` after :129 extern, +2 lines. ⇒ post-wave-2 EXPECTED tree: name UNCHANGED, member list UNCHANGED (`language` survives), def shifts :127→:130 (post-W2) → **:132+ incl. W4**, `system_save_payload` extern :133, H5 line :162→:167 (sheet §8 SHIFT row; text count==1 survives).
- Stop datums prove the typed set STANDS (this precheck's premise): `docs/p3-repin-426-5-seat-stop-3.md` §2 "ALL compile legs GREEN incl. every typed unit: … hg3 seams/tests … wave-2 + classes A/B stand" + §3 "The v7+v7b typed set itself needs NO change"; `docs/p3-repin-426-8-seat-stop-1.md` §2 legs 0/0b/1–5 GREEN (bringup compile+link; P8a/P8b = hg3 heap_supply/trial_test **GREEN at W2**, 426-5 §1 :137) + §3 "Legs 0/0b/1–5 GREEN prove the whole v7–v10b typed set stands UNCHANGED". The dead classes are untyped probe/link surface (`mem_alloc` regime @426-5, `MAIN_PHASE_RESET` enum @426-8) — neither touches `SystemSaveData` or T-d's consumption of it.
⇒ T-d's two payload lines need **no rename-adaptive retype**: they byte-match both HEAD state (t1_payload precedent @:376) and the expected post-wave-2 tree (W2 fwd-decl, proven clean at land).

## 3 — T-d pre-typed: final byte-exact text

Form = `docs/p3-t3-presheet-1.md` §2.5 block (HEAD blob lines 248–312, 65 lines) VERBATIM with only §7 **E5(b)**'s two named substitutions — the sole errata touching T-d text (E1–E4/E6 govern regen needles, none inside this block):
1. sheet :280 (282a leg): `&& ts->overlay_layer && ts->overlay_layer->unk_1C == (void *)tl_clipout` → `&& ts->overlay_layer && ts->overlay_layer->owner == tl_clipout`
2. sheet :300 (282c leg): `&& title_scene_instance->overlay_layer->unk_1C == (void *)tl_clipout,` → `&& title_scene_instance->overlay_layer->owner == tl_clipout,`

(E5(a): §2.3 carriers adopt `TTitleLogo` with era-real `TObject *owner;` (`TTitleLogo.h:12`) — the `void *unk_1C` LP64-punned slot is obsolete at `8369a016f`; `tl_clipout` is `TObject *` (run_prelude extern block `*tl_clipout, *tl_fade, *tl_fadeafter;` count==1 @HEAD :265 → :266 post-S3), so the uncast compares are type-clean.)

```cpp
    /* ============ HG3-282/S16 T3 golden: REAL TTitleScene ctor ============
     * docs/p3-t3-presheet-1.md §0/§2. Entry = T1's arm preamble (payload ->
     * apply_settings -> open_title_scene -> 2 frames -> case 0). Era law:
     * TTitleScene.cpp:336-382 VERBATIM slice (children REAL :353-355; counted
     * externs fire the 9-note vector below in line order). */
    {   static SystemSaveData t3_payload;
        memset(&t3_payload, 0, sizeof t3_payload);
        t3_payload.language = 1;                    /* F7_LANGUAGE_ENGLISH — same posture as 281e */
        reset_main_phase_state();
        multi_chg_game_mode_state = 8; chg_game_mode_state_synced = 8;
        game_mode_scene_change_state = 0; game_mode_scene_instance = &timeset;
        int log_c = g9_log_n, qd_c = g9_queued_destroy_calls, bgm_c = g9_bgm_calls;
        int view_c = g9_view_n, part_c = g9_part_n;
        system_save_payload = &t3_payload; timeset.apply_settings(); system_save_payload = NULL;
        run_game_mode_select_frame(); run_game_mode_select_frame();   /* destroy time-set -> MINT title, REAL ctor */
        TTitleScene *ts = title_scene_instance;
        {   static const char *const T3_CTOR[9] = {   /* era :344,:345,:360,:372,:376-378,:380,:381 — two-source vs file order */
                "x:chr-sel-reset", "x:ene-reset", "x:bgm", "x:title-view",
                "x:part-ctrl", "x:part-ctrl", "x:part-ctrl", "x:title-fadein", "x:title-irtc" };
            int okv = g9_log_n == log_c + 9;
            for (int i = 0; okv && i < 9; i++) okv = !strcmp(g9_log[log_c + i], T3_CTOR[i]);
            CHECK(okv && ts && ts == (TTitleScene *)game_mode_scene_instance && ts->m_up == tl_01
                  && main_phase_state.fallback == 1 && lobby_game_mode_state == 0
                  && ts->attract_timeout == 0x4B0 && ts->attract_tick == 0 && ts->m_30 == 0
                  && ts->m_28 == 0 && ts->auxiliary_window == NULL && ts->transition_flags == 0
                  && ts->title_layer && ts->title_layer->scene == ts && ts->title_layer->m_up == ts
                  && ts->transition_controller && ts->transition_controller->owner == ts
                  && ts->transition_controller->cursor == 0 && ts->transition_controller->state == 0
                  && ts->transition_controller->frame == 0 && ts->transition_controller->color.a == 0.0f
                  && ts->transition_controller->color.r == 1.0f && ts->transition_controller->color.g == 1.0f
                  && ts->transition_controller->color.b == 1.0f
                  && ts->transition_controller->m_flags & SUSPEND_UPDATE   /* :357-359 REAL flag leg */
                  && ts->overlay_layer && ts->overlay_layer->owner == tl_clipout
                  && g9_bgm_title_adx && g9_bgm_calls == bgm_c + 1
                  && g9_queued_destroy_calls == qd_c + 1,
                  "HG3.282a/S16-T3 golden: create_mode_scene case 0 runs the REAL era ctor — 9-note vector in :344..:381 order, every REAL store witnesses its era line (fallback 1 :343, 0x4B0 NTSC :349 via REAL get_video_standard==0, child stores :353-355 VERBATIM slices, SUSPEND_UPDATE :358 REAL one-liner), counted legs only record (view/particles/fade/irtc/reset stubs = census T3 rejections), payload restored same statement (281c grammar)");
            CHECK(g9_part_n == part_c + 3 && g9_part_ids[0] == 0x1E3 && g9_part_ids[1] == 0x1E4
                  && g9_part_ids[2] == 0x1E5 && g9_part_pos_z == -47.0f
                  && g9_view_n == view_c + 1
                  && g9_view[0] == 320.0f && g9_view[1] == 200.0f && g9_view[2] == 640.0f
                  && g9_view[3] == 480.0f && g9_view[6] == 20.0f && g9_view[7] == 15.0f
                  && g9_view[8] == 1.0f && g9_view[9] == 0.85f
                  && g9_fade_parent == (void *)tl_fade && g9_fade_cb != NULL
                  && ts->transition_children[0] == NULL && ts->transition_children[2] == NULL,
                  "HG3.282b/S16-T3 counted-leg args: particle ids 0x1E3/4/5 + pos z -47 (:375-378), view-override literals 640x480/320,200/scissor 20x15/scale 1.0,0.85 (:363-372), fade parent tl_fade + callback address (:380) — counted stubs record era ARGS without faking era behavior (stub returns 0 = era fallthrough shape, transition_children stay NULL); T4 replaces render legs, never these numbers");
        }
        /* HG3-282c T3 canary (can fail): planted WRONG-PARENT + NULL-PARENT direct
         * mints — witnesses must track the arg, proving 282a's m_up == tl_01 is not
         * tautological. Era ctor body runs unmodified (no store poke). */
        {   TTitleScene *tsi_b = title_scene_instance; int log_k = g9_log_n;
            new TTitleScene(tl_camera);
            CHECK(title_scene_instance != tsi_b && title_scene_instance->m_up == tl_camera
                  && title_scene_instance->overlay_layer->owner == tl_clipout,
                  "HG3.282c T3 canary TRIPPED (teeth): planted wrong-case parent tl_camera — m_up tracks the ARG, not a constant (era :336/:91), while the overlay child still takes tl_clipout independent of parent (era :355); golden's tl_01 witness therefore discriminates");
            int log_m = g9_log_n;
            new TTitleScene(NULL);              /* NULL-parent: REAL base ctor + all legs survive (m_up==NULL) */
            CHECK(title_scene_instance->m_up == NULL && g9_log_n == log_m + 9
                  && !strcmp(g9_log[log_m], "x:chr-sel-reset")
                  && !strcmp(g9_log[log_m + 8], "x:title-irtc"),
                  "HG3.282d T3 canary TRIPPED (teeth): planted NULL parent — era-order note vector replays IDENTICALLY (9 notes, same first/last), ctor is parent-agnostic above the register leg; a ctor that silently skipped legs on NULL would trip this");
            title_scene_instance = tsi_b;       /* harness restore (era .data mutable; T2 init-slice law keeps NULL reachable) */
        }
        game_mode_scene_instance = NULL;
        multi_chg_game_mode_state = 29; chg_game_mode_state_synced = 29; game_mode_scene_change_state = 0;   /* harness restore (era .data mutable) */
    }
```

**Seat duty (needle-not-line):** before apply, re-grep `grep -cF '    timeset.restart_main_phase();'` == 1 against post-wave-2/post-v11 LANDED bytes; insert the block after the 281f close (`    }` @HEAD :441) and before `    reset_main_phase_state();` (@HEAD :442) / `    timeset.restart_main_phase();` (@HEAD :443) — keep T1 block order intact.

**Same-seat deps (T3's own hunks, one commit — T-d never compiles standalone):** H3 carrier gains (`SUSPEND_UPDATE`, `m_up`), H4/H5 §2.3 carriers + counter externs (E5(a) form), H7/§3.1 counter defs (`g9_part_ids/g9_part_n/g9_part_pos_z/g9_view/g9_view_n/g9_fade_parent/g9_fade_cb/g9_bgm_title_adx`), H9/§3.2 counted stubs firing the 9-note vector (E5(c) free-fn `destroy_download_server`), H6 `g9_log` 512, T2 EV-4 `title_scene_instance` def (T3 drops its own row). Symbols already live at HEAD, verified same-turn: `tl_camera`, `tl_01`, `tl_fade`, `timeset`, `main_phase_state`, `system_save_payload`, `g9_log`, `g9_queued_destroy_calls`, `g9_bgm_calls`, `run_game_mode_select_frame`, `reset_main_phase_state`, `strcmp`/`memset` (landed 281e/281f use them). Meter effect: typed-verbatim landing flips 64→68 label / 63→67 truth (+4, all from T-d).

## 4 — Gate status
t23 §5-1 stop ("no T3 typing before v7b-green") + sheet E8 HOLD govern SEAT DISPATCH — T2 unlanded, v8+v9+v10 batch unlanded (`d4382fcd` @HEAD), wave-2 code reverted-in-tree awaiting v11+ re-arm. They do NOT govern T-d's CONTENT: the gate's single unknown (wave-2 outcome on the carrier) is now named (§2b), so at T3-seat wake the block above types inline with zero discovery. Residual risks disclosed, none blocking: (i) if wave-2 lands DIFFERENTLY from 426-5's typed new-sides at re-arm, re-grep the carrier lines and follow by name (consolidate §6 retype-by-name law, never gate-edit); (ii) pinbump `4792e06d5a` (`docs/p3-pinbump-1.md`, `2a1b37d`) before T3 ⇒ E6 era-text needles re-anchor at new tip — T-d's block is host-side text, immune; (iii) a3-fix/R-c landed diffs do not rewrite T1's 281e/281f (their briefs' scope), so the :441–443 insertion neighborhood is stable.

## 5 — Verdict
**PRE-TYPED.** T-d = 1 hunk; needle count==1 verified @HEAD :443; carrier-shape HOLD condition resolved zero-build (no rename, fwd-decl + def :132+, `language` survives); final 65-line byte-exact text delivered (§3 = sheet §2.5 + E5(b) ×2 legs, machine-extracted, both substituted lines asserted count==1). No independent legs left: T-d has no sub-hunks and its compile deps are T3's own sheet-typed hunks under sole authority. Remaining gate is DISPATCH order (wave-2 + batch + T2 land first, rows 1–4), not a typing gap.

Discipline: ZERO-BUILD; repo reads `git show HEAD:<path>` + submodule object-level @`8369a016f` same-turn; scratch outside repo (block extraction diffed vs sheet fence: 65 lines, 2 substitutions asserted count==1 each, `unk_1C` residual 0); no sheets edited; sibling-owned docs stayed out; all cited shas merge-base --is-ancestor HEAD YES same-turn (`abb0be2` `9e69f49` `8fd4047` `ca63288` `429503c` `b591551` `2a1b37d` `62ac249`); disc paths never printed; local_assets path-class only; own-path add exactly `docs/p3-td-presheet-1.md`; no -A, no amend, no push, no kanban; Scott Lowry identity.
*Claims==stat: docs/p3-td-presheet-1.md (1 file)*

## 6 — COMMIT-STEP DRIFT DISCLOSURE (append-only, own-path; fleet law; commit `b6bc58c`)

Write-step HEAD `4d1be61` moved mid-lane to `206801b` before the commit step (band `4d1be61..206801b` = `4a607b8` `6e4163c` `1cb9743` `6c16996` `6ede866` `206801b` — `git diff --name-only` minus docs/ = **0 lines**, docs-only siblings incl. v11 sheet `docs/p3-repin-426-9.md` landing `6ede866`; commit message's `4d1be61` "verified at commit step" phrasing corrected here). All §2 absolutes re-verified IDENTICAL at `b6bc58c` same-turn: T-d needle count==1, hg3 `CHECK(`==64, carrier def still prelude `:127` (wave-2 UNLANDED — v11 sheet live, seat undispatched per seat5-arm `1cb9743`/`206801b`), waiver `d4382fcd` @HEAD. §4 standing update: "awaiting v11+ re-arm" ⇒ v11 typed sheet now live at `6ede866` (14/14 CLEAN, SEAT-READY YES); nothing in §2b/§3 changes — the carrier-shape resolution cites 426-5 typed new-sides, which 426-9 re-confirms STAND unchanged.
*Claims==stat: docs/p3-td-presheet-1.md (1 file, append-only)*
