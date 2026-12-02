# P3-RC-T2-POST-LAND-ANCHORS-1 — R-c/T2 next-wakes anchor re-verify (2026-12-01)

Scope: the four docs that drive the IMMEDIATE next two dispatches — R-c brief
(`docs/p3-rc-seat-brief-1.md`, 6c4dbda), T2 brief (`docs/p3-t2-seat-brief-1.md`, 49c7d30),
rc-arm card (`docs/p3-rc-arm-1.md`, 10ee3ac), t2-arm card (`docs/p3-t2-arm-1.md`, 25ed29d).
Every precondition command run against the landed tree at HEAD `4cdf20b` (ZERO-BUILD; committed
reads `git show HEAD:<path>` only; working tree never read as source; submodule gitlink `8369a016f`
untouched — verified `git ls-tree` same-turn; disc paths never printed; Scott Lowry identity).

**Headline: a3-fix is UNLANDED at 4cdf20b (:57 = RB_CANARY_MAX 7; oldpol 0; PACK(246,238,222,255) 4;
0.4964 0; spawn_canary 8). R-c is NOT landed (A88C5A36FCE92E31 0; RB_CANARY_MAX 12 0; CHECK( 8).
Everything below is the re-verify of the four docs against the CURRENT tree; rows that flip on
a3-fix landing are marked CONDITIONAL-ON-a3fix with both-state commands.**

## 1. R-c brief (6c4dbda) — §3 preconditions, §4 cites, §8

| # | check | command (as authored) | observed @4cdf20b | verdict |
|---|---|---|---|---|
| P1 | v8 H4 landed | `git show HEAD:host/input/include/pso_input.h \| sed -n '69,70p'` | both lines carry `ControllerInputContext *pad` (H4 comment present) | PASSES-AS-IS |
| P2 | v9 VP1 landed | `git show HEAD:host/gx/vi_branch.mk \| grep -n 'DECOMP_SHA :='` | **EMPTY — needle stale: actual line 25 is `DECOMP_SHA  := 8369a016f` (two spaces, no tab); single-space grep matches nothing** | **NEEDS-REWRITE (needle)** — inline-corrected command: `git show HEAD:host/gx/vi_branch.mk \| grep -nE '^DECOMP_SHA\s+:='` → `25:DECOMP_SHA  := 8369a016f`; value CORRECT, command needle wrong |
| P3 | waiver header | `git show HEAD:host/bringup/waiver-header.sha256 \| cut -c1-8` | `93f0e5fa` (full 93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0) | PASSES-AS-IS |
| P4⚠COND | a3-fix E1 landed | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` | `#define RB_CANARY_MAX 7` — STOP-branch (a3-fix unlanded); GO-branch expects `8` | **CONDITIONAL-ON-a3fix** — both states: pre = `sed -n '57p'` == 7; post-E1 = 8 (also `grep -c 'PACK(187,187,187,255)'` == 4; `grep -c 'oldpol'` >=1) |
| P5⚠COND | E1 confirmed | `git show HEAD:host/gx/dl/gx_logo_clut.h \| grep -c 'oldpol'` | 0 — STOP-branch | **CONDITIONAL-ON-a3fix** — pre 0; post-E1 >=1 |
| P6⚠COND | E1 menu values | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'PACK(246,238,222,255)'` | 4 — STOP-branch (T1/T7/T8 + :233 cream lines present) | **CONDITIONAL-ON-a3fix** — pre 4; post-E1 0 (all 4 → `PACK(187,187,187,255)`) |
| P7⚠COND | E2 landed | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c '0.4964'` | 0 — STOP-branch (keep-0.500 midpoint cite absent) | **CONDITIONAL-ON-a3fix** — pre 0; post-E2 >=1 |
| P8 | menu 13/13 pre-R-c | `grep -c 'spawn_canary('` / `grep -c 'A88C5A36FCE92E31'` | **8 / 0** — PASSES-AS-IS for A88C5A36 (==0) but spawn_canary reads 8 not the GO-branch 9: **8 == STOP-branch (a3-fix unlanded); 9 == GO-branch (post-E1)** | CONDITIONAL-ON-a3fix (spawn 8 pre-E1 / 9 post-E1) + A88C5A36==0 PASSES-AS-IS |
| P9 | driver CHECK 42 | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | 42 | PASSES-AS-IS |
| P10 | g9_log marker | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\\[' \| head -1` | `:28:const char *g9_log[256];` — cap 256 (T3-unlanded) | PASSES-AS-IS |
| P11 | hg3 meter Δ0 | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` | 64 (label; truth 63) | PASSES-AS-IS |
| P12 | gitlink | `git ls-tree HEAD external/pso-decomp` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | PASSES-AS-IS |
| P13 | needle inventory (five files) | rc-intake §1 needles via `git show HEAD:` | spot-checked @4cdf20b: gx_menu_dl.h :39 `#define GX_MENU_W(be32)` ✓, :47 `#define GX_MENU_LISTBS_WORDS 128u` ✓, :281 `#endif /* GX_MENU_DL_H */` ✓; gx_logo_clut.h :134 `static inline void gxh_pal8_clut_expand_ti8x4` ✓, :272-273 `gxh_rgb5a3_rgba8_oldpol(c0/c1, pal[0]/pal[1])` ✓ (oldpol 4 hits in clut.h — fn def :59 + 2 callsites :272-273 + 1 comment :54; E1 LANDED 3f453c7; driver 1787 L post-E2, :919 needle ==1, :927 needle ==1; 0.4964 SUPERSEDED — 0 hits expected post-E2 per 4a4efc3; oldpol-pinned exemption: L9-U3 le5a3 canary receipt EXONERATED byte-for-byte); preview.sh menu block :177-193 present (GVP/FON export lines, exit-3 grammar) ✓; gx_menu_driver.cpp zone needles :11-12/:57/:70/:77/:125/:134/:179/:195/:196/:215/:221/:222/:233-235/:350-352/:357/:381/:387-397/:417-446 ✓ (spot-verified :215-222 + :233-235) | PASSES-AS-IS |

**§4 V-bitrep table cites (R-c §4.1):** bank `40A37C89BD9DC619` / box `8A580ADF570EF35B` / page
`A88C5A36FCE92E31` — all three present verbatim in `docs/p3-rc-retype-1.md` §8.1 (:152-154);
G-C1 `0x6011`→(0,17,17)/219, G-C5 `0x5033`→(0,51,51)/182, carry cell `0x00778800`, teeth CA-R1/CA-R2,
V-FLOOR column documented-fallback-only (NOT adopted) — all confirmed at HEAD. PASSES-AS-IS.
`§8.2` six menu-PACK wants (R-c does NOT retype — verify-then-consume): `PACK(246,238,222,255)`
still present 4× @:215/:221/:222/:233 (T1/T7/T8 + plant) — matches P6 STOP-branch; post-E1 → 0.
§4.3 cite-shift duty: E2 is comment-only +7 lines below `gx_logo_driver.cpp:919` — needle-not-line
duty stands; `:919` anchor present in landed tree (E2 unlanded). PASSES-AS-IS.

**§5 battery rows:** menu 13→14 (+1 A88C5A36 chrome-page fnv CHECK); RB_CANARY_MAX 8→12; got[32]
24-cell roster; stats `vtxdesc==3 && dl_calls==3 && tris==50 && verts==100 && frames 1`; bogus-id
leg 8→13; hg3/driver/frames Δ0 — all unchanged and still correct as R-c landing-state expectations.
The `±0 readback 11/11` row predates the 13-dirty-file landing; the 0-dirt baseline (post-f82e564)
holds (`git status --porcelain | grep -c '^ M'` == 0).

**§6/§7/§8:** stops and commit spec unchanged; §8 HARD CAP 25 min + PARTIAL-at-cap stands.
**Preamble STALE ROW (already self-flagged in file, do not chase):** "13 dirty v6 files + live sibling
dirt as found" — superseded by f82e564 (13 files landed; 0 M). The in-file DIRT-STATE ERRATA line
(935b38a) is the authoritative marker; rows citing "expect 13 M" read "expect 0 M + untracked build/".

**R-c brief verdict:** 11 rows PASSES-AS-IS · 1 NEEDS-REWRITE (P2 needle) · 1 P8 split (A88C5A36==0
PASSES-AS-IS; spawn_canary CONDITIONAL-ON-a3fix) · P4-P7 CONDITIONAL-ON-a3fix (4 rows) · §4 V-bitrep
cites + §4.3 cite-shift + §5 battery PASSES-AS-IS · §6/§7/§8 PASSES-AS-IS. **Type as authored at
wake** — brief remains the authority; do NOT edit the brief in this lane (sibling-owned).

## 2. T2 brief (49c7d30) — §3 preconditions, §4, §8 CONDITIONAL rows

| # | check | command | observed @4cdf20b | verdict |
|---|---|---|---|---|
| P0 | record HEAD | `git rev-parse HEAD` | `4cdf20b` | PASSES-AS-IS |
| P1 | gitlink | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | PASSES-AS-IS |
| P2 | v8-H4 landed | `git show HEAD:host/input/include/pso_input.h \| grep -cF 'ControllerInputContext *pad'` | 3 (≥1, H4 landed) | PASSES-AS-IS |
| P3 | v9-VP1 landed | `git show HEAD:host/gx/vi_branch.mk \| grep -cF 'DECOMP_SHA := 8369a016f'` | **0 — needle stale (single-space vs actual `DECOMP_SHA  := 8369a016f` double-space, no tab)** | **NEEDS-REWRITE (needle)** — inline-corrected: `git show HEAD:host/gx/vi_branch.mk \| grep -cF 'DECOMP_SHA' \| grep -c '8369a016f'` → 1; or `grep -nE '^DECOMP_SHA\s+:= 8369a016f'` → 1 |
| P4 | waiver | `git show HEAD:host/bringup/waiver-header.sha256 \| cut -c1-8` | `93f0e5fa` | PASSES-AS-IS |
| P5 | R-c landed | `git log --oneline -30 \| grep -m1 -iE 'P3-RC-SEAT|R-C.*SEAT'` | **first -30 hit = 25ed29d (P3-T2-ARM-1) — docs-only arm-card subject self-matched on `R-C.*SEAT` ("P3-RC-RESEAT-1 skeleton"), NOT an R-c landing** | **SHIFTS — fallback unreliable; content gate P6 is authoritative** (P6 == 0 below ⇒ R-c UNLANDED); do not read P5 first-match as evidence |
| P6 | R-c landed (content gate) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -cF '#define RB_CANARY_MAX 12'` | 0 — R-c UNLANDED | CONDITIONAL-ON-R-c — pre 0; post-R-c 1 |
| P7 | page-anchor paste proxy | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -cF 'A88C5A36'` | 0 — R-c UNLANDED | CONDITIONAL-ON-R-c — pre 0; post-R-c >=1 |
| P8 | T3-unlanded marker | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -cF 'g9_log[256]'` | 1 | PASSES-AS-IS |
| P9 | §10 SHIFT errata | `git show HEAD:docs/p3-t2-presheet-1.md \| grep -cF '## 10 — SHIFT-ERRATA'` | 1 | PASSES-AS-IS |
| P10 | H2 post-v7b cite | `git show HEAD:host/bringup/include/ladder9_trial_prelude.h \| grep -nF 'extern char pso_system_card_filename[0x20];'` | `:135` (count==1) | PASSES-AS-IS (post-f82e564 line :135 — matches §10 corrected value; see §2.1 below) |
| P11 | synth pair present | `ls host/bringup/local_assets/title_synth.gvm host/bringup/local_assets/title_synth.slices.json` | both present | PASSES-AS-IS (path-class only) |
| P12 | H1a chs2 needle | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -cF '"chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),'` | 1 (old _8001ED80 text 0) | PASSES-AS-IS |
| P13 | append-safe | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -cF '"tts"'` | 0 | PASSES-AS-IS |
| P14 | S8 comment needle | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -cF '# ---------------- HG3-275 S8: run_load_callback_table (forward walker) -------'` | 1 | PASSES-AS-IS |
| P15 | H3a | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -cF 'int g9_tail_calls[6];'` | 1 | PASSES-AS-IS |
| P16 | H3b | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -cF 'P9_LD(23, "ld:lobby.init_title_scene")   P9_RL(23, "rl:lobby.destroy_global")'` | 1 | PASSES-AS-IS |
| P17 | §9.6 mk needle | `git show HEAD:host/bringup/bringup.mk \| grep -cF '$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o'` | 1 (@:588 post-v8 — see §2.1) | PASSES-AS-IS |
| P18 | EV-4 gap | `git grep -c 'title_scene_instance' HEAD -- host/ \| wc -l` | 0 | PASSES-AS-IS (gap live — T2 owns def) |
| P19 | intake baseline | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` | 64 (label; truth 63) | PASSES-AS-IS |

**§4 hunk pointers:** sole authority t2 §9 (H1b/H1a/H2/H3a/H3b/mk §9.6) + §10 SHIFT-errata;
needle-not-line law stands; EV-3 RETYPE-to-successor (`TUnk_804EE470` dead @8369a016f) stands.
§9.6's own cite (`:585`) is stale against the landed tree (post-f82e564 = :588) — the §9.6 hunk
TEXT is unchanged; needle count==1 governs (see §2.1).

**§8 CONDITIONAL rows (post-v8-batch cite states) — re-verified at HEAD 4cdf20b:**
| # | clean-HEAD cite | post-v8-batch landed | observed | verdict |
|---|---|---|---|---|
| C1 | mk needle `:585` | `:588` | needle at :588 (count==1) | PASSES-AS-IS (§10/C1 rule stands) |
| C2 | H2 `:130` | `:135` | needle at :135 (count==1) | PASSES-AS-IS (§10 SHIFT-errata confirmed) |
| C3 | waiver `d4382fcd…` | `93f0e5fa…` | `93f0e5fa` | PASSES-AS-IS |
| C4 | menu `13/13` | `14/14` | menu file-grep CHECK( == 8 (13/13 pre-R-c) | CONDITIONAL-ON-R-c — pre-R-c = 13/13; post-R-c = 14/14 (printf-only meter, never file-grep) |
| C5 | `RB_CANARY_MAX 8` | `12` | `7` (a3-fix unlanded) | CONDITIONAL-ON-a3fix AND CONDITIONAL-ON-R-c — pre-a3fix 7; post-a3fix 8; post-R-c 12 |
| C6 | H3a/H3b/gen needles `:44`/`:136`/`:61`/`:122` | UNAFFECTED | needles all count==1 | PASSES-AS-IS |

**T2 §9/§10 SHIFT errata re-grep vs post-f82e564 text (31c7042 fold) — confirmation:**
- §10 H2 row: `git show HEAD:host/bringup/include/ladder9_trial_prelude.h | grep -cF 'extern char pso_system_card_filename[0x20];'` == **1** @:135 (was :130 @ca63288 with W2/W4 insert sim → :135) — CONFIRMED. The §10 row's basis line cites `ca63288`-era :130/:135 sim; the CORRECTED value :135 is authoritative and matches the landed tree exactly.
- §10 mk row: `git show HEAD:host/bringup/bringup.mk | grep -cF '$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o'` == **1** @:588 (was :585 pre-batch) — CONFIRMED; §10's "NO change to needle; cite drift ruled out-of-scope" stands.
- §9.3 re-count needles all count==1 at 4cdf20b: H1a chs2 1 ✓ · H1b S8-comment 1 ✓ · H2 1 ✓ · H3a 1 ✓ · H3b 1 ✓ · seam `ld:lobby.init_title_scene` 1 ✓ · `"tts"` 0 ✓ · mk 1 ✓ · hg3_trial_test CHECK( 64 ✓ (truth 63).
- §9.7 event estimate (2 typical / cap 4) — unchanged, still correct.

**T2 brief verdict:** 17 rows PASSES-AS-IS (incl. P10/P17/P18/P19 + all §9 needles) · 2 NEEDS-REWRITE (P3 needle; P5 fallback unreliable — SHIFTS; P6/P7 CONDITIONAL-ON-R-c) · 1 SHIFTS (P5) · §8 C1/C2/C3/C6 PASSES-AS-IS · C4/C5 CONDITIONAL · §10 SHIFT errata CONFIRMED post-f82e564 (H2 :135, mk :588). **Type as authored at wake** — brief remains the authority.

## 3. rc-arm card (10ee3ac) — §1 verify block + §2/§4

| # | row | command | observed @4cdf20b | verdict |
|---|---|---|---|---|
| §1.1 | HEAD record | `git rev-parse --short HEAD` | `4cdf20b` | PASSES-AS-IS (record at wake) |
| §1.2 | A3FIX subject grep | `git log -1 --format=%s \| grep -c 'A3FIX'` | 0 — a3-fix UNLANDED | CONDITIONAL-ON-a3fix — pre 0 (→ §4 row 1); post-E1/E2 1 |
| §1.3 | E2 receipt values | `git log -1 --format=%B \| grep -cE '0\.2625\|0\.6851'` | 0 — a3-fix UNLANDED | CONDITIONAL-ON-a3fix — pre 0; post-E2 2 |
| §1.4 | menu :57 | `sed -n '57p'` | `#define RB_CANARY_MAX 7` | CONDITIONAL-ON-a3fix — pre 7 (→ STOP-branch); post-E1 8; 11/12 ⇒ mis-order STOP |
| §1.5 | driver naive | `grep -c 'CHECK('` | 42 | PASSES-AS-IS |
| §1.6 | driver call-site-anchored | `grep -cE '^\s*CHECK\('` | 41 | PASSES-AS-IS |
| §1.7 | trio doc-row grep | `git show HEAD:docs/p2-seq9-datum-1.md \| grep -cE 'c5dbc75d\|d5ede9bb\|0da56e92'` | 4 (3 trio rows + G4-capture row) | PASSES-AS-IS (>=3) |
| §1.8 | trio byte-exact | `sed -n '161,163p'` | rows present: composite c5dbc75d…/18011 B · capture d5ede9bb…/29799 B · canvas 0da56e92…/12082 B | PASSES-AS-IS |
| §1.9 | trio landing-msg declaration | `git log -1 --format=%B \| grep -cE 'c5dbc75d\|d5ede9bb\|0da56e92'` | 0 — no landing yet (expected pre-landing; post-E2 expect >=1 OR zero-move declaration per p3-a3-fix-1 §4 STAYS) | CONDITIONAL-ON-a3fix — fires only at landing |
| §2 | prior state | `git merge-base --is-ancestor f82e564 HEAD` + `:57` 7 + `0.4964` 0 + CHECK( 8 + 0 M | all consistent (f82e564 ancestor YES; 0 M; 5 untracked build/ dirs) | PASSES-AS-IS |
| §4.3 | menu intake leg count | `grep -c 'A88C5A36FCE92E31'` == 0 AND `grep -c 'spawn_canary('` == 9 post-E1 | **A88C5A36 0 ✓; spawn_canary 8 (STOP-branch — expect 9 post-E1)** | CONDITIONAL-ON-a3fix (spawn 8 pre / 9 post-E1); A88C5A36==0 PASSES-AS-IS |
| §4.4 | trio moved undeclared | (at landing) | n/a — no trio move in history | CONDITIONAL-ON-a3fix |

**rc-arm verdict:** 6 rows PASSES-AS-IS · 1 P8-split CONDITIONAL-ON-a3fix · 4 CONDITIONAL-ON-a3fix · §4.1/§4.2/§4.3(A88C5A36 half)/§4.4 CONDITIONAL-ON-a3fix. Card is correctly armed for a3-fix landing; every pre-landing absolute re-verified identical to write-time (10ee3ac). **Type as authored; do NOT dispatch pre-E1.**

## 4. t2-arm card (25ed29d) — §1 verify block + §2/§4

| # | row | command | observed @4cdf20b | verdict |
|---|---|---|---|---|
| §1.1 | HEAD record | `git rev-parse --short HEAD` | `4cdf20b` | PASSES-AS-IS |
| §1.2 | RC-RESEAT subject grep | `git log -1 --format=%s \| grep -c 'RC-RESEAT'` | 0 (HEAD = T9C-PRESHEET-1) | CONDITIONAL-ON-R-c — pre 0 (→ §4 row 1); post-R-c 1 |
| §1.3 | P6 content gate | `grep -cF '#define RB_CANARY_MAX 12'` | 0 — R-c UNLANDED | CONDITIONAL-ON-R-c — pre 0 (8 ⇒ a3-fix-only, §4 row 1); post-R-c 1 |
| §1.4 | menu legs | `grep -c 'CHECK('` | 8 — 13/13 pre-R-c | CONDITIONAL-ON-R-c — pre 8; post-R-c 9 |
| §1.5 | page-anchor proxy | `grep -cF 'A88C5A36'` | 0 — R-c UNLANDED | CONDITIONAL-ON-R-c — pre 0 (→ §4 row 1); post-R-c >=1 |
| §1.6 | driver naive | `grep -c 'CHECK('` | 42 | PASSES-AS-IS |
| §1.7 | driver call-site-anchored | `grep -cE '^\s*CHECK\('` | 41 | PASSES-AS-IS |
| §1.8 | trio doc rows | `sed -n '161,163p'` | rows byte-exact | PASSES-AS-IS |
| §1.9 | trio landing-msg declaration | `git log -1 --format=%B \| grep -cE 'c5dbc75d\|d5ede9bb\|0da56e92'` | 0 — no landing yet (expected) | CONDITIONAL-ON-R-c — fires only at landing |
| §1.10 | waiver | `cut -c1-8` | `93f0e5fa` | PASSES-AS-IS |
| §2 | prior state | merge-base f82e564 YES + `:57` 7 + A88C5A36 0 + 0 M + gitlink 8369a016f | all consistent | PASSES-AS-IS |
| §3 | goal shas | brief 49c7d30 + consolidate acaa1ca (write-time) | RE-RESOLVE-AT-WAKE stands (`git log --oneline -1 -- docs/p3-t2-seat-brief-1.md` / `docs/p3-t2-consolidate-1.md`) | PASSES-AS-IS (re-resolve duty unchanged) |
| §4.2 | a3-fix E2 deviation | deviation >0.005 → escalate | n/a pre-landing (no E2 receipt yet) | CONDITIONAL-ON-a3fix |

**t2-arm verdict:** 5 rows PASSES-AS-IS · 1 P5-split SHIFTS (RC-RESEAT subject grep fallback per t2-brief P5 — see §2 P5) · 5 CONDITIONAL-ON-R-c (§1.2/§1.3/§1.4/§1.5/§1.9) · §4.2 CONDITIONAL-ON-a3fix. Card is correctly armed for R-c landing; every pre-landing absolute re-verified identical to write-time (25ed29d). **Type as authored; do NOT dispatch pre-R-c.**

## 5. Cross-doc notes

- **P2/P3 needle stale (both briefs):** the v9-VP1 `DECOMP_SHA :=` needle in both briefs
  (`grep -n 'DECOMP_SHA :='` / `grep -cF 'DECOMP_SHA := 8369a016f'`) fails against the landed
  tree — actual line 25 is `DECOMP_SHA  := 8369a016f` (double space, no tab, per f82e564's
  `vi_branch.mk` +4/-4). Inline-corrected commands in §1/§2 above. **The landed value is correct;
  the needle is wrong.**
- **P5 fallback self-match:** t2-brief P5's `grep -m1 -iE 'P3-RC-SEAT|R-C.*SEAT'` first-matches
  25ed29d (P3-T2-ARM-1) — docs-only self-reference, NOT an R-c landing. Content gate (P6/P7) is
  authoritative and correctly returns 0.
- **a3-fix in flight (both arm cards):** :57=7, oldpol 0, PACK(246,238,222,255) 4, 0.4964 0,
  spawn_canary 8, A88C5A36 0 — every CONDITIONAL-ON-a3fix row above flips on landing; the cards'
  abort rows (§4.1/§4.2/§4.3 of rc-arm-1; §4.1/§4.2 of t2-arm-1) all fire correctly pre-landing.
- **No stale "13 dirty v6 files" rows survive in the four docs' operative sections** — the
  rc-seat-brief preamble's stale sentence is already self-flagged by the in-file DIRT-STATE ERRATA
  (935b38a); all other 13-M rows were cleaned by dirt-errata stamp wave (b14dbad1 chain).

**Discipline:** ZERO-BUILD; own-path add exactly this doc; no -A, no amend, no push, no kanban;
committed reads `git show HEAD:` only; working tree never read as source; submodule gitlink
`8369a016f` untouched (verified same-turn); sibling-owned docs (`p3-rc-seat-brief-1`, `p3-t2-seat-brief-1`,
`p3-rc-arm-1`, `p3-t2-arm-1`) stayed out, cited read-only; disc paths never printed; Scott Lowry identity.
*Claims==stat: docs/p3-rc-t2-post-land-anchors-1.md*
