# P3-LINK-SURFACE-AUDIT-1 — census: queued seat sheets vs era symbols deleted/moved @8369a016f (BUILD EVENT 3 class sweep; census only, zero fixes)

HEAD `e367f59` (verified same-turn), submodule READ-ONLY detached @`8369a016f5f2ca900945c77e2c43a31989e13975`
(verified same-turn), 13 dirty v6 baseline files untouched (git status: 13 M + untracked build dirs only).
ZERO-BUILD: method = scratch mirror + `git archive` era trees @8369a016f and @6b38b53837 + identifier-vocab
diff + `git grep -l -w` spot-verify at `8369a016f` + per-sheet token/path scan. Disc paths never printed;
local_assets path-class only. Purpose: prevent chained seat deaths after v8 (v8 lane owns
`docs/p3-repin-426-6.md` — untouched here).

## 1. Deleted-symbol set (era @6b38b53837 vocab − @8369a016f vocab, 6749 tokens; link-relevant members, all `git grep -l -w` = 0 hits @8369a016f)

| era symbol / path | status @8369a016f | successor (verified) |
|---|---|---|
| `mem_alloc`, `mem_free` | DELETED tree-wide (memory.h extern-C block gone) | none — v8 mandate (i); port cites `hg3_walk_seam.cpp:62`, `hg3_heap_supply.cpp:45/5/7` (TOBoss4Rock.cpp body-home gone) |
| `pso_era_test_pressed_buttons_packed(void*,int)` | pump-harness mangling drift (era fn `test_pressed_buttons_packed` SURVIVES at `src/pso/system/ControllerInput.cpp:680`; failure is harness-decl vs rename-at-emit signature — `input_test.cpp:42` vs `gen_input_pump.py:166`) | v8 mandate (ii) |
| `TUnk_804EE470` | DELETED (renamed) | `TTitleLogo` — `include/pso/ui/TTitleLogo.h`, `TitleTextures.cpp:51`, `TTitleScene.cpp:340` |
| `TAdSinglePlyChrSelectGC_8001ED80.cpp` | DELETED (split) | `…_GlobalState.cpp` + `…_CardSequence.cpp` (frontend/) |
| `TAdMultiChgGameModeGC_8023E7A8.cpp` | DELETED (split) | `TAdMultiChgGameModeGC_Scenes.cpp` + `TAdMultiChgGameModeGC.cpp` |
| `TObjPlayer_8023E480.cpp` | DELETED (address-name gone) | player lane renamed TU (cite-stale only) |
| `text_803DD5E0.cpp`, `text_803DA798.h` | DELETED (merged) | law lives in merged units (synth-title §verified) |
| `TLobby_801E2F94.cpp`, `TLobby_80228154.cpp` | DELETED | `draw_screen_sprite`→`src/pso/map/FloorTransition.cpp:31`; `draw_with_camera`→`src/pso/render/ScreenSpriteDraw.cpp:48` |
| `TLobbySpriteColor` (union) | DELETED | `NJS_COLOR` |
| `TWindowSubStatusDisp_803DEE6C.cpp` | DELETED | `draw_rotated_quad`→`src/pso/ui/window/ScreenQuadDraw.cpp:62-109` |
| `TAdSelectGameModeGC_802C4748.cpp` | DELETED (merged) | `src/pso/ui/frontend/TAdStorySelectGC.cpp` |
| `lbl_805D69E8`, `m_30`, `unk_1C`, `color0`, `gbix` (bare word), `TQuestListVM_8007EAF8.cpp`, `DrawLine.cpp`, `TOBoss4Rock.cpp` | DELETED | data/member/local-level names; `gbix` survives only as `gbix_magic`/`gbix_size` members (`include/pso/render/psoLoadTexture.h:15-16`) |
| logo TUs `TAdSEGAlogo.cpp` etc. | MOVED | `src/pso/ui/` → `src/pso/ui/frontend/` (contents present) |

Survivors spot-verified @new (no exposure): `initialize_lobby_title_scene`, `create_mode_scene`,
`TTitleScene`/`TTitleMenu`/`TTitleBackground`/`TitleTextures`/`TScreenFadeController`/`TObject` paths,
t7/t8 needle strings (`handle_cursor_input`, `dispatch_title_choice`, `start_offline_seq`,
`update_title_prompt`, `cursor = cursor - 1`), all t3 §2.1 SRC dict paths, all t8 era path cites.

## 2. Per-sheet verdicts (22 queued sheets; scan = typed-hunk tokens ∩ deleted-set + era path-cite existence @new + `mem_alloc|mem_free|pso_era_test_pressed_buttons_packed` grep)

Known-name grep: **0 hits in all 22 sheets** for `mem_alloc`/`mem_free`/`pso_era_test_pressed_buttons_packed` —
the two v7-battery link classes are referenced by NO queued sheet directly; exposure below is via
same-class rename/needle drift and lane-inheritance.

| sheet | seat rung | absent/moved @8369a016f symbols referenced | port file:line cites | verdict |
|---|---|---|---|---|
| p3-rc-retype-1 | R-c decode anchor retype | none (host-side RGB5A3 law) | — | CLEAN |
| p3-rc-intake-1 | R-c reseat intake | none | — | CLEAN |
| p3-t2-presheet-1 | T2 title supply leg | `TAdSinglePlyChrSelectGC_8001ED80.cpp` (H1a anchor, :105) — SELF-RE-ANCHORED `[post-v5]` row :445 (GlobalState needle count 1, "tip path exists — verified"); prose-era cites `TAdMultiChgGameModeGC_8023E7A8.cpp` :29/:91, `TObjPlayer_8023E480.cpp` :60, `text_803DD5E0.cpp:417` :456 = pin-marked | gen_ladder9_trial.py:61 | CLEAN (re-anchored) |
| **p3-t3-presheet-1** | T3 TTitleScene ctor shells | `TAdSinglePlyChrSelectGC_8001ED80.cpp` stale H1 anchor (:100; t23:26 rules "T3-as-written H1 needle STALE, must adopt §9.3 form"); **`TUnk_804EE470` in TYPED slice_fn needles: :152 `slice_fn("ttex","TUnk_804EE470::TUnk_804EE470(TObject *parent)…"` vs TitleTextures.cpp @new `TTitleLogo::TTitleLogo` (:51) and :158 needle `"new TUnk_804EE470(tl_clipout);"` vs TTitleScene.cpp @new :340 `new TTitleLogo(tl_clipout)` — needles DEAD at pin**; `m_30`/`unk_1C` carrier names (:64/:73, PIN-ONLY), `lbl_805D69E8` (:67, counted-stub handoff, no link) | gen_ladder9_trial.py, ladder9_trial_prelude.h, ladder7_run_prelude.h | **EXPOSED(era-rename needle class)** |
| p3-t23-intake-1 | T2+T3 intake freshness | carries t3's stale-H1 finding; re-anchor rows :26-32 | — | CLEAN (instrument) |
| p3-t4-presheet-1 | title DRAW rung | typed rows are HOLD gates (:210-214); stale cites `include/pso/unk/text_803DA798.h`, `src/pso/unk/text_803DD5E0.cpp` (:210, HOLD prose), `TLobby_801E2F94.cpp:49-53`/:67-118 (:85/:99/:141/:186) — ALL re-anchored object-level @tip in-sheet (:140-144: successor paths + `TLobbySpriteColor`→`NJS_COLOR` retype); directive "T2/T4 slice needles MUST re-anchor at tip" (:143) | — | HOLD (conditional re-anchor + pixel gates) |
| p3-t4b-presheet-1 | rings rung | draw_rotated_quad anchored to successor `ScreenQuadDraw.cpp:62-109` [post-v5] (:36); old cite pin-marked | — | CLEAN (re-anchored) |
| p3-t45-intake-1 | T4/T4b/T5 intake | flags T4 cites STALE-PIN (:35) with re-anchor plan; `text_803DD5E0`/`color0` prose only | — | CLEAN (instrument) |
| **p3-t6-presheet-1** | title state machine + input-pump reach (Rung-286) | no absent symbol typed (pump fns `pso_input_pump_frame/live` host-defined); **lane-inherits class-2: seat links input_test (`:90-91` INPUT_OBJS sub-make) → hits `pso_era_test_pressed_buttons_packed` undefined (BUILD EVENT 3 second class, untyped)** | input_test.cpp:42-52; gen_input_pump.py:166 | **EXPOSED(class-2 pump-harness, inherited)** |
| p3-t6a-intake-1 | T6a intake card | none typed; lane note above applies to any input-leg run | — | CLEAN |
| p3-brand-knob-1 | GX_LOGO_BRAND knob seat | `gbix` bare word absent @new (:7, macro-law prose; `gbix_magic/_size` members survive); logo TU cites `TAdSEGAlogo.cpp:66-68`/`TAdSoniclogo.cpp:29-31` moved `src/pso/ui/`→`frontend/` — table self-flags "[post-v5: re-verify at tip]" (:7-12) | gx_logo_driver.cpp, preview.sh | HOLD (era-cite re-verify pending) |
| p3-brandknob-intake-1 | brandknob intake | none | — | CLEAN |
| p3-l7p4-refix-1 | RC-L7P4-1 canary instrument | none (instrument holds; no era symbols) | gx_logo_driver.cpp | CLEAN |
| **p3-a3fix-intake-1** | a3-fix SEAT 2 | no absent symbol typed; **hunks target `host/input/input.mk` + `input_state.cpp` (:83) → seat runs input link leg → same class-2 undefined-symbol death** | input_test.cpp:42 | **EXPOSED(class-2 pump-harness, inherited)** |
| p3-a3-rb-integration-1 | a3-fix R-b checklist | none typed (gx_menu_driver host-side) | — | CLEAN |
| p3-synth-title-1 | synthetic title supply | `text_803DD5E0.cpp` cited WITH self-verification absent at pin (:6/:38/:74/:121); data lane, no era needle | — | CLEAN |
| p3-synth-epi-1 | synthetic episode supply | same self-verified old-pin-marked cite (:53) | — | CLEAN |
| p3-t9a-presheet-1 | mode-select structural promotion | `TAdSelectGameModeGC_802C4748`+`TAdStorySelectGC` typed ONLY as stop-guard rule 7 (:175: any cite ⇒ STOP) — self-fencing; `create_mode_scene` survives | hg3_trial_seam.cpp, ladder9_trial_prelude.h | HOLD (self-guarded; owner ask open) |
| p3-t9-census-1 | episode/mode-select frontier | census prose; `802C4748` :30/:151 explicitly states tree holds ONLY merged successor | — | CLEAN (census) |
| p3-t7-presheet-1 | title cursor nav + confirm (rides T6b) | all needle strings verified present @new (TTitleMenu.cpp/TTitleScene.cpp) | gen_ladder9_trial.py, hg3_trial_seam.cpp | CLEAN |
| p3-t8-presheet-1 | fade + teardown + pmf dispatch (rung-5 stack after T7) | all era path cites + SRC add `TScreenFadeController.cpp` verified present @new | gx_menu_driver.cpp, gx_logo_clut.h | CLEAN |
| p3-t5-census-1 | title present rung census | post-v5 successor cites (`_Scenes.cpp` :69) correct; `TUnk_804EE470` :44/:46/:86 [post-v5]-renamed-marked; `color0` prose | — | CLEAN (census) |

## 3. Named for v8 / successor pre-author (census, not fixes)

1. **T3 is the only queued sheet that types needles on a renamed era symbol** (`TUnk_804EE470` → `TTitleLogo`):
   two slice_fn needles (p3-t3-presheet-1:152, :158) die at regen-against-pin before any link. Needs a
   tip-side needle adoption in the same regime as t2's `[post-v5]` row (t23 §drift table already mandates it).
2. **Class-2 pump-harness drift is INHERITED by every seat whose leg links `input_test`**: named here: T6
   (p3-t6-presheet-1:90-91) and a3-fix (p3-a3fix-intake-1:83). v8 mandate (ii) covers the fix; any seat
   landing before v8 lands must expect the `pso_era_test_pressed_buttons_packed` link stop independent of
   its own typed content.
3. No queued sheet references `mem_alloc`/`mem_free` (class-1) — T6/T7/T8/gx lanes die at the LINK GATE only
   via `hg3_walk_test`/`hg3_trial_test` binaries that v8 mandate (i) already owns.
4. Stale-path HOLD list awaiting owner/re-verify (no seat-stop predicted): brand-knob logo path re-verify;
   T4 conditional needle re-anchor directive; t9a self-guard stop-7.

Claims==stat: docs/p3-link-surface-audit-1.md (1 file). Own-path add only; no -A, no amend, no push, no kanban;
Scott Lowry identity. ZERO-BUILD: no make/run.sh/ninja/test binaries executed.
