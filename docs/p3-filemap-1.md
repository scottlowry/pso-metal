# P3-FILEMAP-1 — per-file landing map for the queued chain (ZERO-BUILD)

Authored 2026-12-01 (PARTIAL — 30-min cap hit; R-c dispatch in flight; rows below marked `basis HEAD` are not re-verified against a moving target — collision law holds at this HEAD, re-grep at seat per needle-not-line law).

**Basis HEAD (write step, re-resolved same-turn): `f3fef5e`.** Commit-step HEAD recorded in the commit message. Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched. Working tree never read as source; all reads via `git show HEAD:` committed reads. Disc paths never printed; local_assets path-class only.

**Post-E1/E2 baseline** (cite `docs/p3-canary-ladder-1.md` @`611403f` + `docs/p3-e1-shift-1.md` @`7600a02` — NOT 453/1780): menu **471L** (453 pre-E1 + 18: case-8 block + 1 spawn line), RB_CANARY_MAX **8** @:57 (in-place, +0), spawn_canary **9 lines/8 calls** (ids 1–8, id 8 = CA-A3-2 rc 9), menu naive CHECK **8** / call-site **7** (unchanged), menu run.sh meter legs **13/13** (leg-count STAYS through a3-fix; only leg-12 values moved), case-8 block before :367 (`default:` :350→:367), :436 CHECK wording → :454 ("8 T cells (3 gray stems + 5 white)"), stats :443-446 → :461-464, got[16]→got[32] at :195/:196 (unchanged, <350), roster ids **1..8** (rc 3,3,3,9,9,9,9,9), bogus id 9 → rc=2. Driver **1787L** post-E2 (`aad13b8`, comment-only :919 insert, +7, 42 naive / 41 call-site CHECK( unchanged, md5 4d9276d7…), :927 = `* Gate can fail both ways…` (old :920), 0.4964 == **0** at HEAD (E11 errata — TI 0.2625 / CANARY 0.6851 bands carry the comment, NOT 0.4964). clut.h: **oldpol 4 hits** (def + 2 le5a3 callsites + 1 comment), V-bitrep flip landed. hg3 **64 label / 63 truth** (T3 unlanded), g9_log cap **256** @:28, g9_log[256]==1, hg3_trial_test.cpp :220/:416/:437/:443 witness sites live, gen_ladder9_trial.py :61 chs2 / :122 S8 comment, ladder9_trial_prelude.h :99/:135/:167 live, hg3_trial_seam.cpp :28/:41/:44/:136/:182/:185/:186 live. Menu meter: 13/13 run.sh printf (file-grep 8 ≠ meter, §0 law). Menu file-grep 8 naive / 7 call-site ≠ run.sh meter. Waiver `93f0e5fa…`, gitlink held.

**Queued chain (rows 3–9; a3-fix row 2 LANDED — E1 3f453c7 + E2 aad13b8):**
1. R-c (row 3, brief `935b38a`) → 2. T2 (row 4, brief `49c7d30`) → 3. T3 (row 5, brief `e8a591a`) → 4. BK (row 6, brief `6e2c02d`) → 5. T6a (row 7, brief `d2d7d36`) → 6. T4 (row 8, brief `765c2b6`) → 7. T5 (row 9, brief `73a430e`).

---

## Per-file map

### 1. `host/gx/dl/gx_menu_driver.cpp` — 471L (post-E1)
| rung | hunk region (post-E1 live lines) | notes |
|---|---|---|
| R-c (row 3) | :195/:196 got[16]→got[32] (supply block/drive, :100-200 zone); case 9–12 insert before :367 default (post-E1 :350→:367); spawn +4 after :415 (post-E1 :397→:414/415); CHECKs :428-class (→ :445-class post-E1) + NEW chrome-page fnv CHECK (A88C5A36FCE92E31); stats rewrite :461-464 (vtxdesc==3 && dl_calls==3 && tris==50 && verts==100 && frames 1) | **sole queued rung** — no collision |
| a3-fix E1/E2 | (landed) | 7→8 @:57, case-8 block, :454 wording, :461-464 stats, oldpol 4 hits in clut.h |
| BK/T4/T5 | NONE | Δ0 |

- Collision class: **NONE** (single-rung file). a3-fix already landed at this file — R-c's P4/P5/P6 (RB_CANARY_MAX 8, oldpol ≥1, PACK(246,238,222,255)==0) all PASS at HEAD; **P7 FAILS (0.4964==0 — STOP-branch, §8.5 wants describe COMMITTED code)**. R-c's hunks re-anchor post-E1 (E1 shift: lines ≥350 +17, ≥398 +18 — `docs/p3-e1-shift-1.md` §1).
- Gate meter expectation post-R-c: menu 13/13→14/14 (+1 chrome-page fnv CHECK); RB_CANARY_MAX 8→12; spawn_canary 9/8→13/12; naive 8→9 / call-site 7→8; roster 1..8→1..12 (ids 9–12 = CA-R1..4, rc 9,9,9,2); stats → vtxdesc==3 && dl_calls==3 && tris==50 && verts==100 && frames 1; bogus id 13→rc=2.
- **R-c is dispatching RIGHT NOW — rows marked `basis HEAD`, collision law holds at this HEAD; do not re-read as seat-ready.**

### 2. `host/gx/dl/gx_menu_dl.h` — 281L (untouched by E1/E2)
| rung | hunk region | notes |
|---|---|---|
| R-c (row 3) | :47 macro band (LISTC 392u / LISTD 104u) + ONE tail block before :281 | **sole queued rung** — no collision |

- Collision class: **NONE**. No line shift from E1/E2 (different file).
- Gate: menu-leg +1 (chrome-page) rides on this file's LIST-B builder? No — chrome-page fnv rides the driver; this file carries LISTC/LISTD macros only.

### 3. `host/gx/dl/gx_logo_driver.cpp` — 1787L (post-E2)
| rung | hunk region (post-E2 = pre-E2 +7 for lines ≥920) | notes |
|---|---|---|
| BK (row 6) | H1 env-read + fail-closed block after gvr_env0 :663 (ABOVE :919, unchanged); H2/H3 k-needle :1201/:1210→:1208/:1217 + :1422→:1429 (third occurrence S2-internal, NEVER edit); H4 canvas/faded :1312-1313/:1696-1697→:1319-1320/:1703-1704 + CHECK-txt :1319/:1703→:1326/:1710; H5 loud-SKIP wrapper else CHECK(1,…) wrapping S1 :1323-1381→:1330-1388, S2 :1418-1489→:1425-1496 (2 CHECKs), S3 :1492-1537→:1499-1544, U1 :1539-1580→:1546-1587, U2 :1582-1605→:1589-1612, U3 :1607-1628→:1614-1635; ONE state-guard triplet per U1–U3 non-sega branch (restore :1604-1605→:1611-1612); H6 canary :1711→:1718; H7 :1762→:1769 + printf :1764-1766→:1771-1773 | **7 SEGA-calibrated CHECKs wrapped (S1/S2×2/S3/U1/U2/U3); SKIPPED legs reuse CHECK(1,…) — see §6 flag** |
| T6a (row 7) | A6 stub :90 (counted stub → pump-gated wrapper `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); if (pso_input_pump_live) pso_input_pump_frame(); }`) + kbd twin :91 NOTE-ONLY + NEW `#include "pso_input.h"` in include block :16-21 (+1 line at top) | **A6 :16-21/:90 — ABOVE :919, unchanged by E2; different zone from BK (all BK hunks ≥663)** |
| R-c (row 3) | NONE (read-only peek :668-671 ABOVE :919; cite-shift duty only) | ZERO hunks |
| a3-fix E2 | (landed aad13b8) | :919 insert, +7, comment-only, 42 CHECK( stays |
| T4/T5/T2/T3 | NONE | Δ0 |

- Collision class: **BK (row 6) vs T6a (row 7)** — same file, **far** zones (T6a :16-21/:90; BK :663+), no line overlap, no shift between them (T6a's include +1 at :16-21 shifts everything below by +1, including BK's :663 cite — but BK lands FIRST (row 6 < 7) so BK's cites are re-grepped at BK seat HEAD; T6a's cites re-printed at T6a seat HEAD per P9). **Landing order: BK → T6a** (queue rows 6<7). Neither shifts the other's regions materially (T6a's A6 :90 is above BK's H1 :663).
- Gate meter expectation post-BK: fixture/genuine 13/13 · frames 24/24 · exit 37/37 (non-sega +7 SKIPPED lines, denominators identical) · settled 25/25 all brands · driver CHECK 42 UNMOVED · menu 14/14 · hg3 68/67 Δ0. Post-T6a: hg3 Δ0 (67/68), driver 42 Δ0, pump-flip sites host/gx/** == 0 at landing.
- **Flag (BK/T6a):** briefs treat this as disjoint zones — TRUE for line numbers, but both rungs share one file; T6a's brief §read-6 "brand-knob hunks all sit BELOW driver :663 — A6 needle :90 is ABOVE ⇒ brand-knob landing shifts NOTHING for T6a cites" is correct. Reverse direction: T6a's +1 include at :16-21 shifts BK's H1 cite :663→:664 AFTER T6a lands — BK already landed by then (row 6<7), so no BK re-grep duty.

### 4. `host/gx/dl/gx_logo_clut.h` — 367L (post-E1, +23)
| rung | hunk region | notes |
|---|---|---|
| E1 (landed) | oldpol snapshot :54/:59/:73 + le5a3 canary pin (:272-273) | V-bitrep flip landed |
| R-c (row 3) | NONE (read-only consumer; oldpol ≥1 = P5 GO-branch) | |
| BK/T6a/T4/T5/T2/T3 | NONE | Δ0 |

- Collision class: **NONE**. No queued rung edits this file.

### 5. `host/gx/dl/gx_dl.mk` — live (menu: :33, link row :104, L6CXXFLAGS :42, $(OUT)/gen: :52, BRINGUP :9)
| rung | hunk region | notes |
|---|---|---|
| T6a (row 7) | A1 append INPUT/INPUT_OUT/INPUT_OBJS trio after BRINGUP line :9 (+3 lines → :33→:36, :104→:107); A2 insert `$(INPUT_OBJS):` sub-make rule before `$(OUT)/gen: | $(OUT)` :52 (+~2 lines); A3 logo link line $(BRINGOBJS) $(INPUT_OBJS) $(FRAMEWORKS) (:83-84); A4 av1 link continuation gains $(INPUT_OBJS) before $(FRAMEWORKS) (:89); A5 L6CXXFLAGS :42 gains `-I$(REPO)/host/input/include` | mirror trio text VERBATIM from landed bringup.mk (:30-32, :417-418, :430/:525/:585); P10 stop-3 duty vs ACTUAL landed diff |
| T4 (row 8) | H-C needles: `menu: $(BIN)/gx_menu` (:33→post-T6a :36) + `$(BIN)/gx_menu: $(OUT)/gx_menu_driver.o … \\` link row (:104→post-T6a :106-107) — clone `:33` grammar for `title:` row + `$(BIN)/gx_title` block, same link-object family, **no `INPUT_OBJS`** (T5 stop-5) | re-grep H-C post-T6a (P7) |
| R-c (row 3) | NONE | ZERO hunks (R-c brief §4.4) |
| a3-fix/E2/BK | NONE | Δ0 |

- Collision class: **T6a (row 7) vs T4 (row 8)** — same file, different zones (T6a :9-52/:83/:89/:42; T4 :33/:104), **adjacent-line** (T6a's A1/A2 inserts shift :33/:104 by +3/+2 — needle-not-line, text governs). **Landing order: T6a → T4** (queue rows 7<8). T4 re-greps H-C needles post-T6a (P7).
- Gate meter: link suite 8/8 Δ0 (T6a link SET grows, TARGETS don't); T4 k4 0→11/12 at receipt.

### 6. `host/gx/preview/preview.sh` — live (usage :6, exit-3 :40, case :54, echo :55, OUTDIR :59-60, SETTLED log :153-155, menu block :185-193, dump-hook :217)
| rung | hunk region | notes |
|---|---|---|
| R-c (row 3) | ONE hunk :185-193 (menu block: +GVR/CLUT presence + export, exit-3 grammar) | post-E1/E2 unchanged (different lines) |
| BK (row 6) | BRAND default + fail-closed case (exit-2 usage grammar :40) after live subject-case line (P12 — **:54-55 zone**); ONE SETTLED-inheritance log line beside :153-155 (ONLY when var set); usage comment :19-30 append; OUTDIR per-brand by recipe (dump-hook :217 STAYS fixed) | P12 first-lander branch (row 6 < 8) |
| T4 (row 8) | H-D: :54 case alternation — append `title-synth\|title-genuine` to whatever is LIVE; :6 comment usage rewrite; :55 echo rewrite (:59-60 OUTDIR law UNEDITED) | P6 — T4-first branch → re-anchor by needle quote |
| T5 (row 9) | NONE (runs preview.sh — LEG 1/2 — never edits it) | |

- Collision class: **R-c (row 3) vs BK (row 6)** — far (:185-193 vs :153-155), no line overlap. **BK (row 6) vs T4 (row 8)** — **same-line/adjacent** (:54-55 case alternation + usage echo): BK splices AFTER the live case line (P12 first-lander), T4 edits the alternation itself (P6 re-anchor by needle quote). **Landing order: R-c → BK → T4** (rows 3<6<8). R-c lands BEFORE BK — R-c's :185-193 hunk is below BK's :153-155 hunk, no shift. BK's :54-55 splice vs T4's :54/:55 edit — T4 MUST re-anchor post-BK (needle quote, never line number — t45 §1/t45b stop-5).
- Gate meter: BK fixture/genuine 13/13 · frames 24/24 · exit 37/37 (non-sega +7 SKIPPED) · settled 25/25 all brands; T4 k4 11/12; menu 14/14 Δ0.
- **Flag:** T4's P6 says "at seat splice titles into the live alternation" — TRUE only post-BK; pre-BK the alternation is the original six subjects. BK's P12 first-lander branch is the load-bearing disjointness rule.

### 7. `host/bringup/bringup.mk` — live (INPUT trio :30-32, sub-make rule :417-418, link rules :430/:525/:585, hg3_trial_test prereq needle :588 post-v8)
| rung | hunk region | notes |
|---|---|---|
| T2 (row 4) | §9.6 ONE prereq pair `$(GEN)/prs_glue.o $(OUT)/prs_support.o` in hg3_trial_test link rule (:585 clean-HEAD → :588 post-v8; needle `$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o` count==1) | §8 C1/C2 cite drift (needle-not-line) |
| T6a (row 7) | NONE (mirror-ONLY read — P11: trio verbatim + sub-make rule; line numbers :29-31/:414-415 STALE-BY-QUEUE, grep TEXT) | zero hunks |
| T3/BK/T4/T5 | NONE | T3 P8 needle re-grep duty only (:588) |

- Collision class: **NONE** (single-rung edit; T6a mirror-read-only).
- Gate meter: Δ0 — no new CHECKs (T2 adds ZERO CHECKs; hg3 63/63 label 64 Δ0).

### 8. `host/bringup/gen_ladder9_trial.py` — live (:61 chs2, :122 S8 comment, :209 emit_data, :388 slice_line)
| rung | hunk region | notes |
|---|---|---|
| T2 (row 4) | H1a append `"tts":   F("src/pso/ui/frontend/TTitleScene.cpp"),` after :61 (chs2 needle); H1b INSERT T2 slice+data block BEFORE :122 S8 comment (:122 live) | H1b = §9.2 corrected rows (bare `update_menu_cursor();` + `keep(*emit_data("tts", ["TTitleScene *title_scene_instance;"]))` — T2 owns the def) |
| T3 (row 5) | H1 append SRC entries after T2's "tts" entry (re-anchor intake — same :61 zone, STACK after T2); H2 INSERT T3 slice+data block BEFORE :122 S8 comment (same needle — T3 stacks AFTER T2's block); regen legs ttex/tts/tmenu/tbg/sbi (sigs + must_contain) + slice_line :388 + emit_data :209 + mply :110 (:208 title_scene_instance DROPPED, EV-4) | H1/H2 same-needle collision with T2 |

- Collision class: **T2 (row 4) vs T3 (row 5)** — **same-line** (:61 append + :122 insert-before). **Landing order: T2 → T3** (queue rows 4<5, first-lander law). T3 stacks AFTER T2's inserted block at :122 (EV-5 — T3 block below T2's g9_t2_* counters at seam :44). Both briefs acknowledge this (T2 §8 C6 "UNAFFECTED" = v8-batch shift, not T2/T3). **EV-4:** T2 owns the `title_scene_instance` def (first-lander); T3 must DROP its own def emission at intake (`tts` key present ⇒ no duplicate SRC row; `title_scene_instance` def present ⇒ drop T3's def row). T3 KEEPS `lobby_game_mode_state` + `multi_chr_select_slot_chosen` rows (T3-original).
- Gate meter: T2 hg3 63/63 Δ0 (zero CHECK adds); T3 +4 → 67 truth / 68 label (+4: 282a golden, 282b counted-leg, 282c wrong-parent canary, 282d NULL-parent canary). Glue fnv re-cert (gen edited).

### 9. `host/bringup/include/ladder9_trial_prelude.h` — live (:99 struct TTitleScene : TObject { shell, :135 extern char pso_system_card_filename[0x20];, :167 extern g9_title_ctor pair)
| rung | hunk region | notes |
|---|---|---|
| T2 (row 4) | H2 INSERT carrier block AFTER :135 (pso_system_card_filename extern; post-v7b cite :130→:135, §10 SHIFT-errata) | H2 carrier block (§2.2) |
| T3 (row 5) | H4 REPLACE shell decl block :99-100 (struct TTitleScene : TObject { + ctor) with real carrier + child carriers + externs (§2.3); H5 REPLACE extern line :167 (g9_title_ctor pair) with timeset pair only + T3 counter externs (§2.3 tail) | H4 :99-100 ABOVE T2's :135 insert-point (unaffected by T2); H5 :167 BELOW :135 — shifts by T2's carrier-block size (re-anchor needle-not-line) |

- Collision class: **T2 (row 4) vs T3 (row 5)** — same file, different zones (T2 :135 insert-after; T3 :99-100 above + :167 below). **Landing order: T2 → T3.** T3's H5 (:167) needs re-anchor post-T2 (needle text count==1 governs). T2's H2 insert shifts T3's H5 cite downward by carrier-block size (~+10).
- Gate meter: Δ0 (T2 zero CHECK adds; T3 adds zero prelude CHECKs).

### 10. `host/bringup/hg3_trial_seam.cpp` — live (:28 g9_log, :41 g9_title_ctor pair, :44 int g9_tail_calls[6];, :136 P9_LD(23,…), :182 TTitleScene ctor line, :185 apply_bgm_col_ctrl, :186 TLanguage::set_language)
| rung | hunk region | notes |
|---|---|---|
| T2 (row 4) | H3a INSERT silent counters AFTER :44 (int g9_tail_calls[6];); H3b REPLACE :136 (P9_LD(23, "ld:lobby.init_title_scene")   P9_RL(23, "rl:lobby.destroy_global")) with hand-written wrapper + loader body (§9.1 corrected: PRS magic-sniff, 0x100000 budget cap, GX_TITLE_SYNTHETIC opt-in refuse, expected = min(21, count) G4, banner + [SYNTHETIC] receipt prefixes) | P9_RL(23, …) kept verbatim; ZERO hg3_trial_test.cpp edits |
| T3 (row 5) | H6 g9_log[256]→512 (:28 + guard :29); H7 REPLACE :41 (g9_title_ctor pair → timeset pair + T3 counters); H8 DELETE :182 (TTitleScene ctor line — body now REAL slice); H9 BEFORE :186 (TLanguage::set_language) INSERT T3 counted stub defs; H10 :185 apply_bgm_col_ctrl arg-capture upgrade (`g9_bgm_title_adx = name && !strcmp(name, "title.adx");`) | H6 :28 (above T2's H3a :44); H7 :41 (above T2's H3a :44 — both BEFORE :44, adjacent!); H8 :182 (below T2's H3b :136 — shifts by T2's H3b insertion size); H9 :186 (below :136 — shifts); H10 :185 (below :136 — shifts) |

- Collision class: **T2 (row 4) vs T3 (row 5)** — same file, **adjacent/same-zone** (H3a :44 vs H7 :41 — 3 lines apart, same g9_* counter block; H3b :136 vs H9 :186/H10 :185 — below, shifts by T2's insertion). **Landing order: T2 → T3** (rows 4<5, first-lander). T3's H8/H9/H10 must re-anchor post-T2 (needle-not-line). T2's H3b insertion at :136 shifts T3's H8 :182 → :182+N and H9 :186 → :186+N (N = wrapper+loader body size, ~30-40 lines).
- Gate meter: T2 hg3 63/63 Δ0; T3 64→68 label / 63→67 truth (+4), g9_log 256→512 (H6).

### 11. `host/bringup/hg3_trial_test.cpp` — live (:220 T-a, :416 T-b, :437 T-c, :443 T-d anchor)
| rung | hunk region | notes |
|---|---|---|
| T3 (row 5) | T-a :220 witness retarget (HG3.279a parenthetical: shell → REAL ctor); T-b :416 witness retarget (281e-b); T-c :437 witness retarget (281f); T-d INSERT HG3.282 golden+canary block BEFORE :443 (`timeset.restart_main_phase();` — anchor after 281f close :441) | **sole queued rung** |

- Collision class: **NONE** (single-rung file).
- Gate meter: hg3 64 label / 63 truth → 68 label / 67 truth (+4). T-a/b/c retargets add ZERO CHECKs; T-d adds 4 (282a golden, 282b counted-leg, 282c wrong-parent canary, 282d NULL-parent canary).

### 12. `host/bringup/include/ladder7_run_prelude.h` — live (:195 struct TObject, :196 member pair, :199-200)
| rung | hunk region | notes |
|---|---|---|
| T3 (row 5) | H3 REPLACE :199-200 (struct TObject member pair) with carrier gain: `enum { SUSPEND_UPDATE = 0x0004 };` + `TObject *m_up;` + silent ctor `TObject(TObject *parent) : m_up(parent) {}` + `suspend_update()` decl + `SUSPEND_UPDATE` constant (§2.2); insert inside `struct TObject {` after :200 member line; suspend_update def rides ladder7_seam.cpp next to TObject::run_tasks (:148) | **sole queued rung** |

- Collision class: **NONE**.

### 13. `host/bringup/ladder7_seam.cpp` — live (suspend_update rides next to TObject::run_tasks :148)
| rung | hunk region | notes |
|---|---|---|
| T3 (row 5) | suspend_update def (§2.2 — `m_flags |= SUSPEND_UPDATE;` one-liner, DrawLine.cpp:40 grammar) | **sole queued rung** |

- Collision class: **NONE**.

### 14. `host/bringup/gen/ladder9_trial_glue.cpp` — generated
| rung | hunk region | notes |
|---|---|---|
| T2 (row 4) | regen (manifest+fnv re-cert — gen edited ⇒ fail-loud drift guard, AGENTS §2) | via gen_ladder9_trial.py |
| T3 (row 5) | regen (manifest+fnv re-cert — gen edited) | via gen_ladder9_trial.py |

- Collision class: **T2 vs T3 via generator** — same generated file, never hand-edited (AGENTS §2). **Landing order: T2 → T3.** Glue fnv re-cert at each landing.

### 15. `host/gx/dl/gx_title_dl.h` + `host/gx/dl/gx_title_driver.cpp` — NEW (absent at HEAD)
| rung | hunk region | notes |
|---|---|---|
| T4 (row 8) | H-A NEW gx_title_dl.h (promoted tables re-extracted at seat per P9/ps2 §1.1 tip ranges; + SG-2 LIST-B 0xAARRGGBB; + B2/B3 rotated-quad builders; + sin/cos mirror gjSystem.c:233-245); H-B NEW gx_title_driver.cpp (frame composition over gxh_dl_draw_plate gx_dl.h:96-102; GX_TITLE_* env law; ring/pulse/blend/banner emissions GATED — non-0xA texids unbound ⇒ fail loud; ZERO new C in gx_dl.c/gx_dl_metal.m) | ps2 §2 byte-typed hunks — **BYTE-BODY LINE RANGES NOT VERIFIED THIS TURN (NOT-READY, see §NOT-READY)** |
| T5 (row 9) | LEG 1 synth anchors 0→127/30→255/60→127/90→0/119→120 + wrap (f=120≡f=0); +1–2 CHECK legs (blink ±0 + planted wrong-texid canary) inside T4's own files; LEG 2 title-genuine exit-3 ONLY | T4 lands first (row 8 < 9) |

- Collision class: **T4 (row 8) vs T5 (row 9)** — same files, sequential (T4 creates, T5 edits inside). **Landing order: T4 → T5** (rows 8<9). T5's +1–2 legs are inside T4's own files — no line-number shift beyond T4's own.
- Gate meter: T4 k4 0→11/12 (pinned at T4 receipt; SG-3 wire-stream golden: fnv1a64 color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120 — sole T5 §2 gate); T5 terminal k4 12/13/14 (+1–2 legs).

### 16. `host/input/**` — pso_input.h :69-70 (v8 H4 landed), input_state.cpp :41/:142
| rung | hunk region | notes |
|---|---|---|
| (all queued rungs) | NONE | v8 batch landed (pso_input.h H4 :69-70 `ControllerInputContext *pad`); T6a consumes via read-only sub-make + include — ZERO host/input/** edits |

- Collision class: **NONE**. No queued rung edits host/input/**.

### 17. `host/gx/run_window.sh` — live (never edited by any queued rung)
| rung | hunk region | notes |
|---|---|---|
| (all queued rungs) | NONE | verified via grep of all 7 briefs — no run_window.sh hunk |

- Collision class: **NONE**. (Task listed it; no rung proposes edits.)

### 18. hg3 walk files — `host/bringup/hg3_walk_seam.cpp`, `hg3_walk_test.cpp`, `gen_ladder8_walk.py`
| rung | hunk region | notes |
|---|---|---|
| (all queued rungs) | NONE | no brief touches walk files (T3 = trial files only; walk 26/26 Δ0 witness) |

- Collision class: **NONE**.

### 19. Docs retype targets (receipts)
| rung | doc | notes |
|---|---|---|
| R-c (row 3) | docs/p3-rc-reseat-1.md | own-path commit |
| T2 (row 4) | (none — 5 code files only) | |
| T3 (row 5) | docs/p3-t3-seat-1.md | own-path commit |
| BK (row 6) | docs/p3-brandknob-land-1.md | own-path commit |
| T6a (row 7) | docs/p3-t6a-land-1.md | own-path commit |
| T4 (row 8) | docs/p3-t4-synth-1.md | own-path commit (k4 11/12 + SG-3 golden) |
| T5 (row 9) | docs/p3-t5-capture-1.md | own-path commit (terminal k4 + double-run fnv + wire-stream-vs-T4-golden) |

- Collision class: **NONE** (distinct receipt docs per rung).

---

## Combined gate meter expectation (chain, cumulative)
| gate | intake (post-E1/E2) | after R-c | after T2 | after T3 | after BK | after T6a | after T4 | after T5 |
|---|---|---|---|---|---|---|---|---|
| menu run.sh legs | 13/13 | **14/14** | 14/14 | 14/14 | 14/14 | 14/14 | 14/14 | 14/14 |
| menu file-grep naive/call-site | 8/7 | **9/8** | 9/8 | 9/8 | 9/8 | 9/8 | 9/8 | 9/8 |
| RB_CANARY_MAX | 8 | **12** | 12 | 12 | 12 | 12 | 12 | 12 |
| spawn_canary | 9/8 | **13/12** | 13/12 | 13/12 | 13/12 | 13/12 | 13/12 | 13/12 |
| roster ids | 1..8 | **1..12** | 1..12 | 1..12 | 1..12 | 1..12 | 1..12 | 1..12 |
| roster rc (ids 9–12) | — | **9,9,9,2** | 9,9,9,2 | 9,9,9,2 | 9,9,9,2 | 9,9,9,2 | 9,9,9,2 | 9,9,9,2 |
| driver naive CHECK | 42 | 42 | 42 | 42 | **42 (UNMOVED)** | 42 | 42 | 42 |
| driver call-site CHECK | 41 | 41 | 41 | 41 | 41 | 41 | 41 | 41 |
| driver lines | 1787 | 1787 | 1787 | 1787 | **1787+N (BK inserts)** | **1787+N+1** (T6a include +1) | same | same |
| hg3 label/truth | 64/63 | 64/63 | 64/63 (Δ0) | **68/67** | 68/67 | 68/67 | 68/67 | 68/67 |
| g9_log cap | 256 | 256 | 256 | **512** | 512 | 512 | 512 | 512 |
| logo fixture/genuine | 13/13 | 13/13 | 13/13 | 13/13 | 13/13 | 13/13 | 13/13 | 13/13 |
| frames 24/24 · exit 37/37 · settled 25/25 | Δ0 | Δ0 | Δ0 | Δ0 | **37/37 (non-sega +7 SKIPPED) · settled 25/25 all brands** | Δ0 | Δ0 | Δ0 |
| link 8/8 · ladder7 62/62 · walk 26/26 · input 17/17 · prs 16/16 · HG2 270/270 · AV-1 10/10 | Δ0 | Δ0 | Δ0 | Δ0 | Δ0 | Δ0 | Δ0 | Δ0 |
| k4 title suite | 0 | 0 | 0 | 0 | 0 | 0 | **11 or 12 (pinned at receipt)** | **12/13/14 (terminal, pinned at receipt)** |
| run.sh 14×EXIT=0 | rc=0 | rc=0 | rc=0 | rc=0 | rc=0 | rc=0 | rc=0 | rc=0 |

**Δ0 law:** any non-menu/non-hg3/non-k4/non-BK-SKIPPED move = collision STOP (per-seat briefs' zero-pin-move promises).

---

## Collision summary (rung pairs that share files)
| pair | file | class | order constraint |
|---|---|---|---|
| BK vs T6a | gx_logo_driver.cpp | far (T6a :16-21/:90 vs BK :663+) | BK → T6a (rows 6<7) |
| BK vs T4 | preview.sh | **same-line/adjacent (:54-55)** | BK → T4 (rows 6<8), T4 needle-re-anchor (P6) |
| R-c vs BK | preview.sh | far (:185-193 vs :153-155) | R-c → BK (rows 3<6) |
| R-c vs T4 | preview.sh | far (:185-193 vs :6/:54/:55) | R-c → T4 (rows 3<8) |
| T6a vs T4 | gx_dl.mk | adjacent-line (:33/:104 shift +3/+2) | T6a → T4 (rows 7<8), T4 needle-re-anchor (P7) |
| T2 vs T3 | gen_ladder9_trial.py | **same-line (:61 append + :122 insert-before)** | T2 → T3 (rows 4<5), T3 stacks after T2's block |
| T2 vs T3 | hg3_trial_seam.cpp | adjacent (H3a :44 vs H7 :41; H3b :136 vs H8 :182/H9 :186/H10 :185) | T2 → T3 (rows 4<5), T3 re-anchors below :136 |
| T2 vs T3 | ladder9_trial_prelude.h | far (T2 :135 insert-after; T3 :99-100 above + :167 below) | T2 → T3 (rows 4<5), T3 H5 re-anchors below T2's insert |
| T2 vs T3 | gen/ladder9_trial_glue.cpp | via generator (never hand-edit) | T2 → T3 (rows 4<5) |
| T4 vs T5 | gx_title_dl.h + gx_title_driver.cpp | sequential (T4 creates, T5 edits inside) | T4 → T5 (rows 8<9) |
| T2 vs T3 (EV-4) | prelude/gen title_scene_instance def | **same-line** (T2 owns the def; T3 drops its own) | T2 first (rows 4<5), T3 intake dedup |

## NOT-READY (named, per PARTIAL law)
- **T4 H-A/H-B byte-body line ranges** — ps2 §2 (`docs/p3-t4-synth-presheet-2.md` @`718b545`) not read this turn; hunk regions given are needle-level only (H-A/H-B new files, H-C :33/:104, H-D :54/:55/:6). Byte-body line ranges are seat-time re-grep duties.
- **T5 hunk line ranges** — t5 presheet §2 leg table not read this turn; hunk region given as N=121 anchors (f=0/30/60/90/119/120/120-wrap) + +1–2 CHECK legs inside T4's files. Seat-time re-grep.
- **T2 §9.1/§9.2 exact body line ranges** — t2 presheet §9 not fully read; H3b :136/H3a :44/H1a :61/H1b :122/H2 :135/§9.6 :588 verified live at basis HEAD. Body line ranges seat-time re-grep.
- **R-c hunks** — rows marked `basis HEAD` (R-c dispatching NOW); P7 (0.4964==0) currently FAILS → R-c STOP-branch per its brief; collision law holds at basis HEAD, not a seat-ready claim.
- BK H5 7-SKIPPED-CHECK question (see §6 flag) — not adjudicated this turn.

## §6 flag — BK H5 CHECK-count question
BK brief §4.3 says "No new CHECKs anywhere: driver total stays 42" and §5 says "non-sega modes: 37/37 + 7 SKIPPED lines … SKIPPED legs reuse CHECK(1,…)". The 7 SKIPPED legs each add an `else CHECK(1, …)` call-site in the source (S1 :1323-1381, S2×2 :1418-1489, S3 :1492-1537, U1 :1539-1580, U2 :1582-1605, U3 :1607-1628 = 7 new naive CHECK( call-sites). Naive `grep -c 'CHECK('` would move 42→49 unless the SKIPPED legs are wrapped in a form that reuses an existing CHECK or the SKIPPED lines print via a different macro. **This is a real disagreement between BK's brief §4.3 ("driver total stays 42") and §5/sheet ("7 SKIPPED legs reuse CHECK(1,…)") — NOT adjudicated this turn; seat must machine-count at its seat HEAD (P9 stop-7: driver CHECK ≠ 42 ⇒ STOP-with-datum).** If the SKIPPED lines are real CHECK call-sites, the brief's "42 UNMOVED" claim is false and the seat must stop-7-datum. If they are wrapped inside existing CHECK blocks (e.g. else-branch inside an existing CHECK's argument), the count stays 42.

---

## Honest notes
- a3-fix (row 2) LANDED — E1 (3f453c7, menu/clut) + E2 (aad13b8, driver :919 comment insert). This map is rows 3–9 only.
- Menu :350/:367/:397/:415/:436/:454/:443-446/:461-464 live line cites are POST-E1 measured (`docs/p3-e1-shift-1.md` §5). Lines ≥920 driver are POST-E2 (+7). R-c's :195/:196/:185-193 are POST-E1 unchanged (<350 / different file).
- **R-c P7 FAILS at basis HEAD** (0.4964==0) — R-c is on its STOP-branch per its brief (§8.5 wants describe COMMITTED code). This map does NOT claim R-c dispatch is safe; it marks R-c rows `basis HEAD` per the steer.
- hg3 67/68 + g9_log 512 + RB_CANARY_MAX 12 + menu 14/14 are ALL post-T3/R-c expectations, not live.
- 0.4964 == 0 at basis HEAD — E2's comment insert carries TI 0.2625 / CANARY 0.6851 (exact vs predicted) but not the 0.4964 midpoint cite. R-c's P7 (0.4964 ≥1) is not satisfiable at this HEAD — flag to the integrator.

*Claims==stat: docs/p3-filemap-1.md*
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-filemap-1.md:78 needle "pre-BK the alternation is the original six subjects" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
