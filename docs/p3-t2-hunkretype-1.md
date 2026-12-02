# P3-T2-HUNKRETYPE-1 — T2 brief hunk old-side RE-DERIVATION post-a3fix (docs only, ZERO-BUILD)

**Write-step HEAD:** `bba9fee007b2b551e17b7e5e7056f63bf90f25b7` (re-resolved same-turn at write; commit-step HEAD re-resolved same-turn at commit — see §9). Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` (`git ls-tree HEAD` same-turn; checkout untouched; era reads object-level only, never read as source). Working tree never read as source; committed reads via `git show HEAD:` only. ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; python stdlib only. Own-path: this doc only. No -A, no amend, no push, no kanban. Disc paths never printed; local_assets path-class names only. Scott Lowry identity.

**Task:** T2 (Seat 4) queues behind R-c. Its typed hunks and verify rows were authored PRE-a3-fix, and the E1/E2 shifts (driver +7 below :919; menu +17/+18 below the case-8 zone; clut.h +23 below :51) moved grep-space under any cite in those zones. Re-grep every typed hunk old-side and needle in the T2 brief (`49c7d30`), the T2 consolidate (`acaa1ca`), and the T2 arm card (`25ed29d`) at live HEAD; verdict STANDS / MOVED (RE-TYPED old-side verbatim, corrected line numbers) / SEAT-TIME-DUE (depends on R-c landing — R-c moves RB_CANARY_MAX 8→12, menu to 14/14 legs, A88C5A36 page fnv into rc-prep; list what T2 wake re-checks then).

**Authority sources read in full (committed):** T2 seat brief `49c7d30` (docs/p3-t2-seat-brief-1.md), T2 consolidate `acaa1ca` (docs/p3-t2-consolidate-1.md), T2 arm card `25ed29d` (docs/p3-t2-arm-1.md), refresh errata `4464d77` (docs/p3-rc-t2-arm-refresh-1.md — E-2/E-3b false-positive rows + E-3 rotted 7280ea3), E1-shift PRE-COMPUTE `7600a02` (docs/p3-e1-shift-1.md — landed; the a3fix-absolutes `3150a1e` doc pre-dated it and its §1/§3 menu/clut shift deltas were UNtyped at write — superseded by 7600a02's measured values), sibling E2-measured hunk re-derivation `4a4efc3` (docs/p3-rc-hunkretype-1.md — cite-only: E2 fingerprint gate set (a)–(d), RC-HUNKRETYPE verdict; NOT re-derived here), canary-ladder `611403f` (docs/p3-canary-ladder-1.md), a3fix-absolutes `3150a1e` (docs/p3-a3fix-absolutes-1.md — §1 C-classes), a3fix-arm refresh `4464d77` §10 NOT-READY rows, AGENTS.md. Landed commits read same-turn: `3f453c7` (E1) + `aad13b8` (E2, measured: driver 1787 L, :920-926 comment insert, 42 CHECKs unchanged).

## 0 — Shift zones (measured, landed)

| Zone | Mechanism | Delta |
|---|---|---|
| Driver `host/gx/dl/gx_logo_driver.cpp` | E2 `aad13b8` (7 comment lines inserted between :919 and :920, comment-only, 1780→1787) | lines ≥ 920 shift **+7** (measured — e1-shift-1 `7600a02` §4: 130 downstream rows incl. `:927`/`:985`/`:989`/`:1429`/`:1769`; NOT re-derived here); lines ≤ 919 unchanged; needle strings byte-identical; driver CHECK total STAYS **42** (41 call-site-anchored); driver `wc -l` 1780→1787; TI 0.2625 / CANARY 0.6851 (deviation 0.000); `0.4964` count STILL **0** post-E2 (errata E11 — E2 fingerprint is `must land >=0.5.`/`Gate can fail both ways` ==2, NOT `0.4964`); E2 fingerprint gate set (a)–(d) in docs/p3-rc-hunkretype-1.md (4a4efc3), cite-only |
| Menu `host/gx/dl/gx_menu_driver.cpp` | E1 `3f453c7` (case-8 block 17 lines before :350 default; 1 spawn line after old :397; 453→471) | lines 350–397 shift **+17**; lines ≥ 398 shift **+18**; lines < 350 unchanged; `:57` in-place 7→8 (+0); `wc -l` 471; RB_CANARY_MAX **8**; spawn_canary 9 lines / 8 calls; oldpol **3** in menu (4 repo-wide: clut fn def + 2 le5a3 callsites + 1 comment); menu naive CHECK( **8** (pre-R-c); `:436`→`:454` wording `8 T cells (3 gray stems + 5 white)`; `:350` default→`:367`; `:397`→`:414` |
| clut `host/gx/dl/gx_logo_clut.h` | E1 `3f453c7` (§1a oldpol snapshot fn inserted above :51; §1b body flip; §1c le5a3 retarget; 344→367) | lines below :51 shift **+23** (§1a block above :51); `gxh_rgb5a3_rgba8_oldpol` repo-wide **4** hits; clut `wc -l` 367 |
| RB_CANARY_MAX `:57` (menu) | E1 in-place edit (same line count) | :57 unchanged line; content 7→8 |

T2's own docs carry **zero driver-zone (≥920) cites and zero menu-zone (≥350) cites** (verified: t2-arm §1/§2 name-only driver greps; brief §8 C6 cites are hg3/gen files untouched by a3-fix; consolidate cites driver/menu by name or `:57`/`:393`/`:118`/`:395`/`:136`/`:44`/`:61`/`:122` — none in-zone). This is the load-bearing reason T2's old-side needles are mostly STANDS — the only in-zone-relevant rows are `:57` (out-of-zone, in-place) and the R-c-gated content gates.

## 1 — T2 brief (`49c7d30`) — re-derivation rows

### 1a — §3 preconditions P0–P19

| # | Command (as written) | Live value @bba9fee | Verdict |
|---|---|---|---|
| P0 | `git rev-parse HEAD` | `bba9fee…` | informational — record L (write-step HEAD above) |
| P1 | `git ls-tree HEAD external/pso-decomp` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | STANDS |
| P2 | `git show HEAD:host/input/include/pso_input.h \| grep -cF 'ControllerInputContext *pad'` | **3** | STANDS |
| P3 | `git show HEAD:host/gx/vi_branch.mk \| grep -cF 'DECOMP_SHA := 8369a016f'` | **0** — needle mismatch: live file line 25 reads `DECOMP_SHA  := 8369a016f` (double space) | **MOVED** — see RE-TYPED below |
| P4 | `git show HEAD:host/bringup/waiver-header.sha256 \| cut -c1-8` | `93f0e5fa` | STANDS (C3 resolved; waiver `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` verified same-turn via `git cat-file blob HEAD:build/waivers/pso_assert_waivers.h \| shasum -a 256`) |
| P5 | `git log --oneline -30 \| grep -m1 -iE 'P3-RC-SEAT\|R-C.*SEAT'` (loose fallback) | returns `c253a39` (T4/T5 errata doc commit — NOT an R-c landing); anchored subject `git log -1 --format=%s \| grep -c '^P3-RC-RESEAT'` = **0** | **MOVED** — loose pattern STALE-NOW (E-3b); grammar RE-TYPED below; condition SEAT-TIME-DUE (R-c unlanded) |
| P6 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -cF '#define RB_CANARY_MAX 12'` | **0** (live :57 = `RB_CANARY_MAX 8`, a3-fix alone) | **SEAT-TIME-DUE** — R-c landing gate (P6/P7/P8-adjacent); 8 ⇒ queue order unmet ⇒ STOP |
| P7 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -cF 'A88C5A36'` | **0** | **SEAT-TIME-DUE** — R-c landing gate (page-anchor paste proxy) |
| P8 | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -cF 'g9_log[256]'` | **1** (`:28`, `const char *g9_log[256]; int g9_log_n;`) | STANDS — T3-unlanded marker intact (see §5) |
| P9 | `git show HEAD:docs/p3-t2-presheet-1.md \| grep -cF '## 10 — SHIFT-ERRATA'` | **1** | STANDS |
| P10 | `git show HEAD:host/bringup/include/ladder9_trial_prelude.h \| grep -nF 'extern char pso_system_card_filename[0x20];'` | count **1**, `:135` | STANDS (:135 post-v7b; needle-not-line governs — live :135 ✓) |
| P11 | `ls host/bringup/local_assets/title_synth.gvm host/bringup/local_assets/title_synth.slices.json` | both present (65606 B + 607 B, existence only, no bytes) | STANDS |
| P12 | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -cF '"chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),'` | **1** (`:61`) | STANDS |
| P13 | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -cF '"tts"'` | **0** | STANDS (pre-T2; T2 flips to 1) |
| P14 | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -cF '# ---------------- HG3-275 S8: run_load_callback_table (forward walker) -------'` | **1** (`:122`) | STANDS |
| P15 | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -cF 'int g9_tail_calls[6];'` | **1** (`:44`) | STANDS |
| P16 | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -cF 'P9_LD(23, "ld:lobby.init_title_scene")   P9_RL(23, "rl:lobby.destroy_global")'` | **1** (`:136`) | STANDS |
| P17 | `git show HEAD:host/bringup/bringup.mk \| grep -cF '$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o'` | **1** (`:588` post-v8-batch) | STANDS |
| P18 | `git grep -c 'title_scene_instance' HEAD -- host/ \| wc -l` | **0** | STANDS (EV-4 gap live; T2 owns the def-add) |
| P19 | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` | **64** (truth 63, label 64) | STANDS |

**RE-TYPED P3 (old-side needle, verbatim):**
`git show HEAD:host/gx/vi_branch.mk | grep -cF 'DECOMP_SHA  := 8369a016f'   # == 1 — DOUBLE space (file line 25); single-space needle returns 0 at both brief-authoring HEAD (5c2e44e) and live HEAD`
Value side (DECOMP_SHA == 8369a016f) is SATISFIED at live HEAD — the needle text was never satisfiable as written (pre-existing errata, NOT a3-fix-caused). The brief's intent (v9-VP1 landed ⇒ ==1) is re-typable with the double-space needle.

**RE-TYPED P5 (old-side needle, verbatim):**
`git log -1 --format=%s | grep -c '^P3-RC-RESEAT'   # == 1 at R-c landing (anchored subject, E-3b grammar fix); loose fallback `git log --oneline -30 | grep -m1 -iE 'P3-RC-SEAT|R-C.*SEAT'` is STALE-NOW (returns non-R-c doc commits, e.g. c253a39, at live HEAD)`
Condition (R-c landed) remains SEAT-TIME-DUE — see §6.

### 1b — §4 hunks (§9.1–§9.6, §10)

| # | Needle (as typed) | Live value @bba9fee | Verdict |
|---|---|---|---|
| §9.1 H3b | `P9_LD(23, "ld:lobby.init_title_scene")   P9_RL(23, "rl:lobby.destroy_global")` (`:136`) | count **1**, `:136` | STANDS |
| §9.2 H1b | bare `update_menu_cursor();` per tip `TTitleScene.cpp:379` (EV-2 RETYPE; pin form `TLobby::` DEAD) — era-side cite | era file pinned @8369a016f, held; T2 types ZERO `TUnk_804EE470` (EV-3 — prose-only in brief §4/§7, zero typed-hunk occurrences) | STANDS (a3-fix touches zero era files; era-pin held) |
| §9.3 H1a | `    "chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),` (`:61`) | count **1**, `:61` | STANDS |
| §9.3 re-count | H1b S8-comment / H2 / H3a / H3b / seam ld:lobby / mk / hg3 CHECK( — intake re-count | **1/1/1/1/1/1/64** all live ✓ | STANDS |
| §9.4 G4 | `expected = min(21, count)` restatement (synth→1 + banner; real→21) | typed string present in presheet §9.1 (`expected = count < 21u ? count : 21u`) | STANDS |
| §9.6 mk prereq pair | `$(GEN)/prs_glue.o $(OUT)/prs_support.o` prereq pair (§9.6; needle `$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o`) | needle count **1**, `:588` | STANDS |
| §10 SHIFT-errata | H2 base cite `:130`→`:135`, needle text unchanged, count==1 governs | **1**, `:135` | STANDS |

### 1c — §5 battery / pins / receipts

| Row | Live value @bba9fee | Verdict |
|---|---|---|
| hg3 label 64 / truth 63 (Δ0) | **64** / **63** (`grep -vc '^[[:space:]]*#'` = 63) | STANDS |
| menu 14/14 (run.sh printf, post-R-c) | menu file-grep 8 (pre-R-c); run.sh `EXIT=0` == **14**; actual menu meter = run.sh printf (not runnable zero-build) | SEAT-TIME-DUE (R-c) — count 14 STANDS as leg-count; meter expectation post-R-c |
| driver naive 42 / call-site 41 | **42** / **41** (`#define CHECK(` at `:393`) | STANDS (Δ0, E2 comment-only) |
| Δ0 suite receipts (logo 13/13 · genuine 13/13 · frames 24/24 · exit 37/37 · settled 25/25 · link 8/8 · prs 16/16 · ladder7 62/62 · walk 26/26 · input 17/17 · HG2 270/270 · AV-1 10/10 · run.sh EXIT=0 ×14) | run.sh EXIT=0 == 14 verified; remainder are seat-run receipts (E2 receipt: logo-genuine 13/13, menu preview 14/14 incl. id-8 canary, BRINGUP GREEN) | SEAT-TIME-DUE (receipts, not greps) |
| E2 synth receipt legs — banner `SYNTHETIC title supply — NOT era art` / `T2-S1 supply receipt: [SYNTHETIC]` / `T2-S2 walk receipt: [SYNTHETIC]` with `count 1, bound-by-name 1/21 (expected 1)` / walk end == file end | strings + formats verified present in presheet §9.1 (banner ×2, T2-S1/T2-S2 prints, expected = min(21,count), off == n print); synth pair present (65606 B + 607 B) | SEAT-TIME-DUE (runtime receipts at E2 seat) — §5 key row |
| G3 two-source fnv (runtime-only) vs sidecar golden `0xFC1F1EB79CB71A66` (gvm; repo prime `0x100000001B3`) | golden constant consistent across brief §5 / consolidate §3e / synth-title §1 / eyeball-pack / t45-postland (65606 B; walk end 54+65552 == 65606 == file end) | SEAT-TIME-DUE (runtime-only compare, F6.1) — §5 key row |
| gitlink 8369a016f | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975`; submodule status ` (heads/master-7-g8369a016f)` detached | STANDS |
| trio+sizes c5dbc75d…/18011 B · d5ede9bb…/29799 B · 0da56e92…/12082 B | rows byte-exact `:161-163`; grep 4 matches; sizes match doc | STANDS |
| L9S2_* census macros | driver `L9S2_` grep **33** hits; T2 touches zero driver lines | STANDS |
| supply goldens sinbd 0x580CC3F5… / hyouji_a 0x7818A36A… / font 0xBD4DD1C8… | constants cited; T2 touches zero supply-side files | STANDS |
| hg3_trial_test.cpp byte-identical incl. vectors :118/:395 | `:118` + `:395` both present, `ld:lobby.init_title_scene` ×2; a3-fix diffs touch zero hg3 files | STANDS |
| RB_CANARY id space: T2 consumes ZERO ids | T2 adds zero ids; menu has 8 ids (1–8) pre-R-c; `spawn_canary` == 9 lines / 8 calls | STANDS |
| waiver `93f0e5fa…` | `93f0e5fa` (full `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`) | STANDS |

### 1d — §6 stops

| Row | Verdict |
|---|---|
| t2 §6 stops 3–7 STAND (fmt outside landed decode set; byte-green drift ⇒ revert; re-pin v4 mid-seat ⇒ STOP that slice only; walk-end/bound fail on real bytes ⇒ stop-6 loud; T1-style edits ⇒ re-anchor) | STANDS |
| t23 §5 standing stops | STANDS |
| **NEW — era-pin move at seat = STOP** (gitlink or checkout ≠ 8369a016f; bump HELD for upstream #432 land-or-die, morning-pack §8 row B) | STANDS — §5 key row |
| Synth input pair absent (P11) = STOP | STANDS (pair present at HEAD) |
| Precondition fail (P1–P19) = STOP | STANDS |
| 50-min cap ⇒ PARTIAL with NOT-seat-ready rows | STANDS |

### 1e — §7 commit spec + §8 conditional branches

| Row | Verdict |
|---|---|
| §7 commit spec — own-path 5 files, Claims==stat, P3-T2-SEAT-1 skeleton | **MOVED** — 5th path `host/bringup/gen/ladder9_trial_glue.cpp` does NOT exist at HEAD (gen output lands in `build/bringup/gen/`, untracked; no `*/gen/*.cpp` exists in the committed tree; AGENTS §2 forbids hand-editing generated files). RE-TYPED `git add` list (4 committable host paths): `host/bringup/gen_ladder9_trial.py host/bringup/include/ladder9_trial_prelude.h host/bringup/hg3_trial_seam.cpp host/bringup/bringup.mk`. Claims==stat must equal the actual stat — a 5-file claim vs 4-file stat = the receipt lies (self-check duty, §7) |
| §8 C1 — mk needle :585 clean → :588 post-v8 | STANDS — live `:588` |
| §8 C2 — H2 :130 → :135 | STANDS — live `:135` |
| §8 C3 — waiver d4382fcd → 93f0e5fa | STANDS — live `93f0e5fa` (d4382fcd appears only as FAIL-branch sentinel) |
| §8 C4 — menu 13/13 → 14/14 (R-c +1) | SEAT-TIME-DUE (R-c; live file-grep 8 / run.sh EXIT=0 14 legs; meter printf post-R-c) |
| §8 C5 — RB_CANARY_MAX 8 → 12 (R-c) | SEAT-TIME-DUE (R-c; live 8) |
| §8 C6 — H3a/H3b/gen needles :44/:136/:61/:122 UNAFFECTED | STANDS — all four live at exact lines (`:44` tail_calls, `:136` P9_LD, `:61` chs2, `:122` S8-comment) |

## 2 — T2 consolidate (`acaa1ca`) — re-derivation rows

### 2a — §3 meter + receipt spot-verify

| Row | Live value @bba9fee | Verdict |
|---|---|---|
| §3a hg3 label == 64 | **64** | STANDS |
| §3a hg3 truth == 63 (`grep -vc '^[[:space:]]*#'`) | **63** | STANDS |
| §3b `g9_log[256]` == 1 @:28 (UNFLIPPED by T2) | **1**, `:28` | STANDS — §5 key row |
| §3b `g9_log[512]` == 0 | **0** | STANDS |
| §3c run.sh `EXIT=0` == 14 | **14** (14 legs; E2 receipt: 14 suite legs + 1 pre-existing dup echo) | STANDS |
| §3c `sed -n '57p'` shows `#define RB_CANARY_MAX 12` | **8** (live) | **SEAT-TIME-DUE** — R-c landing gate (post-R-c expect 12) |
| §3c `A88C5A36` ≥ 1 | **0** | **SEAT-TIME-DUE** — R-c landing gate (page-anchor paste proxy) |
| §3d driver naive == 42 | **42** | STANDS |
| §3d driver call-site == 41 | **41** (`^\s*CHECK\(`) | STANDS |
| §3e GX_TITLE_SYNTHETIC receipt lines (banner / T2-S1 / T2-S2 / walk-end / G3 fnv vs sidecar `0xFC1F1EB79CB71A66`) | strings/formats verified in presheet §9.1; golden constant consistent | **SEAT-TIME-DUE** — runtime receipts at E2 seat |
| §3f Δ0 battery constants (logo 13/13 · genuine 13/13 · frames 24/24 · exit 37/37 · settled 25/25 · link 8/8 · prs 16/16 · ladder7 62 · walk 26 · input 17 · HG2 270 · AV-1 10) | seat-run receipts | **SEAT-TIME-DUE** |

### 2b — §4 pin trio + gitlink + waiver zero-move checks

| Row | Live value @bba9fee | Verdict |
|---|---|---|
| gitlink `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | ✓ exact | STANDS |
| `git submodule status` — leading space, detached | ` 8369a016f5f2ca900945c77e2c43a31989e13975 external/pso-decomp (heads/master-7-g8369a016f)` | STANDS |
| waiver `git cat-file blob HEAD:build/waivers/pso_assert_waivers.h \| shasum -a 256` == `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` | **exact match** | STANDS |
| CMPR trio rows (composite c5dbc75d…/18011 B · capture d5ede9bb…/29799 B · canvas 0da56e92…/12082 B) — seat receipt lines | rows `:161-163` byte-exact; grep 4 | STANDS |
| L9S2_* census macros / supply goldens / hg3_trial_test.cpp byte-ident / RB_CANARY id space zero consumed | driver `L9S2_` == 33; T2 consumes zero ids; test file untouched by a3-fix | STANDS |
| EV-4 first-lander flip (T2 owns the def): `git grep -c 'title_scene_instance' HEAD -- host/ \| wc -l` — was 0 pre-T2 ⇒ now ≥ 1 file | **0** pre-T2 (T2 will flip to ≥ 1) | STANDS (pre-T2 state; the flip is a seat-time action) |
| `"tts"` — was 0 pre-T2 ⇒ now == 1 | **0** pre-T2 (T2 flips to 1) | STANDS (pre-T2 state) |

### 2c — §8 failure branch + §9 same-turn baseline

| Row | Live value @bba9fee | Verdict |
|---|---|---|
| §8 `git status --porcelain \| grep -c '^ M'` — dirt-errata: expect 0 (authoritative; 13-M rows stale per acaa1ca errata) | **0** | STANDS |
| §9 gitlink 8369a016f ls-tree YES | ✓ | STANDS |
| §9 run.sh EXIT=0 grep 14 | **14** | STANDS |
| §9 driver naive 42 / call-site 41 (`#define` :393) | **42** / **41** / `:393` | STANDS |
| §9 hg3 label 64 / truth 63 | **64** / **63** | STANDS |
| §9 menu file-grep 8 | **8** | STANDS (post-E1, pre-R-c; 13 legs per canary-ladder; meter = run.sh printf §0) |
| §9 `:57` `RB_CANARY_MAX 7` (pre-a3-fix) | `:57` = **8** (post-E1; R-c pending → 12) | **MOVED** — RE-TYPED below |
| §9 waiver HEAD blob `d4382fcd…` / worktree `93f0e5fa…` (pre-v8) | HEAD blob = worktree = **93f0e5fa** | **MOVED** — RE-TYPED below |
| §9 `ControllerInputContext *pad` count 1 (v8 unlanded) | **3** | **MOVED** — RE-TYPED below |
| §9 `g9_log[256]` == 1 @:28; `[512]` == 0 | **1** @:28; **0** | STANDS |
| §9 dirty 13 (v6-baseline) | **0** (dirt-errata; 13 baseline files landed in f82e564) | **MOVED** — RE-TYPED below |
| §9 brief P9 SHIFT-ERRATA == 1 | **1** | STANDS |
| §9 P13 `"tts"` == 0 | **0** | STANDS |
| §9 P18 `title_scene_instance` host files == 0 | **0** | STANDS |
| §9 preview.sh subjects `window|dl|menu|logo|logo-genuine|frames-genuine` (no title subject) | verified: no `title` subject string in preview.sh | STANDS |

**RE-TYPED §9 rows (old-side verbatim):**
- `:57`: `git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'` → `#define RB_CANARY_MAX 8` (post-E1 3f453c7; in-place, same line count)
- waiver: `git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8` → `93f0e5fa` (HEAD blob = worktree; d4382fcd is a FAIL-branch sentinel only)
- pad count: `git show HEAD:host/input/include/pso_input.h | grep -cF 'ControllerInputContext *pad'` → **3**
- dirt: `git status --porcelain | grep -c '^ M'` → **0** (authoritative per acaa1ca dirt-errata)

## 3 — T2 arm card (`25ed29d`) — re-derivation rows

### 3a — §1 R-c landing verify (landing-time gates)

| # | Command (as written) | Live value @bba9fee | Verdict |
|---|---|---|---|
| 1 | `git rev-parse --short HEAD` | `bba9fee` | informational — record L |
| 2 | `git log -1 --format=%s \| grep -c 'RC-RESEAT'` — fallback `git log --oneline -30 \| grep -m1 -iE 'P3-RC-SEAT\|R-C.*SEAT'` | subject grep == **0**; loose fallback returns `c253a39` (NOT an R-c landing) | **MOVED** — grammar RE-TYPED below; condition SEAT-TIME-DUE |
| 3 | `grep -cF '#define RB_CANARY_MAX 12'` | **0** | **SEAT-TIME-DUE** (live :57 = 8) |
| 4 | `grep -c 'CHECK('` (menu) — expect 9 post-R-c (8 pre-R-c) | **8** | **SEAT-TIME-DUE** (pre-R-c state) |
| 5 | `grep -cF 'A88C5A36'` — expect ≥ 1 | **0** | **SEAT-TIME-DUE** (pre-R-c) |
| 6 | driver `grep -c 'CHECK('` — expect 42 | **42** | STANDS (E2 comment-only, unchanged) |
| 7 | driver `grep -cE '^\s*CHECK\('` — expect 41 | **41** | STANDS |
| 8 | trio doc-row `sed -n '161,163p'` | rows byte-exact (composite/capture/canvas) | STANDS |
| 9 | `git log -1 --format=%B \| grep -cE 'c5dbc75d\|d5ede9bb\|0da56e92'` — declared-pin-move exception | **0** (no R-c landing msg at tip; rc brief declares ZERO legitimate trio moves — any move must be explicitly named in the landing msg) | **SEAT-TIME-DUE** (landing-time gate) |
| 10 | `cut -c1-8` waiver-header.sha256 — expect 93f0e5fa | `93f0e5fa` | STANDS |

**RE-TYPED §1 row 2 (landing-verify grammar, ^PREFIX anchored per landing-verify law):**
`git log -1 --format=%s | grep -c '^P3-RC-RESEAT'` — expect 1 at R-c landing; 0 at live HEAD (R-c unlanded). The loose fallback (`grep -m1 -iE 'P3-RC-SEAT|R-C.*SEAT'`) is STALE-NOW — matches any commit message containing "r-c" and "seat" anywhere (live: returns `c253a39`, a T4/T5 errata doc commit, not an R-c landing) — do NOT use at wake (E-3b).

**RE-TYPED §1 rows 3–5 (content gates, anchored subject unchanged — file greps, no anchor needed):**
`grep -cF '#define RB_CANARY_MAX 12'` == 1 · `grep -c 'CHECK('` (menu) == 9 · `grep -cF 'A88C5A36'` >= 1 — all three are R-c-landing gates; live 0/8/0.

### 3b — §2 prior state

| Row | Live value @bba9fee | Verdict |
|---|---|---|
| `git merge-base --is-ancestor f82e564 HEAD` | **YES** | STANDS |
| a3-fix landing grep `git log --oneline \| grep -m1 -E 'P3-A3FIX-E[12]'` (fe104dc §7 grammar) | returns **3ca51a3** (e1-witness doc commit whose message contains "P3-A3FIX-E1") — false-positive (E-2) | **MOVED** — grammar RE-TYPED below; a3-fix LANDED (E1 `3f453c7` + E2 `aad13b8`) |
| `:57` reads `RB_CANARY_MAX 7`, `A88C5A36` grep == 0 | `:57` = **8**; `A88C5A36` == **0** | **MOVED** — RE-TYPED below |
| 0-dirt baseline `git status --porcelain \| grep -c '^ M'` == 0 | **0** | STANDS (authoritative per acaa1ca dirt-errata) |
| untracked `??` = 5 `build/` dirs + live sibling docs in flight | 5 `build/` dirs + `scratch/` (no live sibling docs in flight at this HEAD; anchor-audit-5 1a26292 committed) | STANDS in shape (E-1 composition drifted — dirt-errata governs; not re-typed) |
| `git ls-tree HEAD external/pso-decomp` == `160000 commit 8369a016f…` | **exact match** | STANDS |
| double-dispatch anomaly row (R-c landed with zero A3FIX rows ⇒ STOP-escalate) | a3-fix LANDED (E1+E2), R-c unlanded — row correctly unexercised | STANDS (no anomaly) |

**RE-TYPED §2 rows (old-side verbatim):**
- a3-fix landing check: `git log -1 --format=%s | grep -c '^P3-A3FIX'` (anchored subject, rc-arm §1 row-2 grammar) — **0** at tip `bba9fee` (R-c unlanded; E1+E2 landed mid-lane). The loose `grep -m1 -E 'P3-A3FIX-E[12]'` on full messages is STALE-NOW — matches any doc commit whose message contains "P3-A3FIX-E1/2" (live: returns `3ca51a3`).
- `:57`: `git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'` → `#define RB_CANARY_MAX 8` (post-E1)

### 3c — §3 dispatch + §4 abort rows

| Row | Live value @bba9fee | Verdict |
|---|---|---|
| §3 authorities — goal = brief `49c7d30`; landing checklist = consolidate `acaa1ca` (= c4024e3 + dirt-errata stamp) | `git log --oneline -1 -- docs/p3-t2-seat-brief-1.md` → **49c7d30** ✓ unchanged; `git log --oneline -1 -- docs/p3-t2-consolidate-1.md` → **acaa1ca** ✓ unchanged | STANDS (re-resolve-at-wake duty stands) |
| §3 re-resolve-at-wake duty | — | STANDS (re-run both `git log -1 -- <path>` at wake; if either moved, use wake value) |
| §4 row 1 — R-c stopped/unlanded ⇒ T2 PARKED, chain halts at R-c, dispose per rc-consolidate; re-arm at R-c landing | R-c unlanded (RC-RESEAT subject == 0; RB_CANARY_MAX 12 == 0; A88C5A36 == 0) | STANDS — §5 key row (parked posture) |
| §4 row 1 dispose target `7280ea3` (rc-consolidate cite) | `7280ea3` NOT a valid object (rotted); live rc-consolidate tip = **7280ea9** | **MOVED** — RE-TYPED below |
| §4 row 2 — a3-fix E2 deviation > 0.005 ⇒ ESCALATE FIRST | E2 landed, deviation **0.000 < 0.005** (TI 0.2625 / CANARY 0.6851) | STANDS (row not exercised; the escalation gate is intact) |
| §4 row 3 — moved undeclared pin (trio/gitlink/waiver) without explicit declaration in R-c landing msg ⇒ STOP-census | live: gitlink ✓ trio ✓ waiver ✓ (all unchanged); R-c unlanded | STANDS |

**RE-TYPED §4 row 1 dispose target (old-side verbatim):** `docs/p3-rc-consolidate-1.md` latest row → **7280ea9** (dirt-errata stamp, not the rotted `7280ea3` — E-3).

## 4 — Key rows (explicit, as the task orders)

### 4a — banner/S1/S2/bound-1/walk-end receipt legs (T2 E2 receipts)

Typed strings/formats (presheet §9.1, verified present at HEAD):
- Banner: `SYNTHETIC title supply — NOT era art` (×2 in presheet)
- `T2-S1 supply receipt:%s archive %lu bytes fnv1a64 = 0x%016llX (path withheld; bytes never committed)` — `[SYNTHETIC]` prefix when synth
- `T2-S2 walk receipt:%s hdr 0x%lX flags 0x%04X count %u, bound-by-name %u/%u (expected %u), walk end 0x%lX%s` — `[SYNTHETIC]` prefix; `off == n ? " == file end" : " != FILE END"`
- G4: `expected = count < 21u ? count : 21u` — synth ⇒ count=1 ⇒ expected 1; bound must equal 1 (G4 leg)
- Fixture walk invariant: walk end 54+65552 = 65606 == file end (synth-title §1, verified consistent)

**Verdict: SEAT-TIME-DUE.** These are runtime receipts (E2 seat, GX_TITLE_GVM + GX_TITLE_SYNTHETIC=1) — not verifiable zero-build. The typed strings/formats are STANDS; the actual prints, the bound-1 leg, and walk-end == file end are T2's E2 evidence, produced at seat.

### 4b — two-source fnv `0xFC1F1EB79CB71A66`

Golden constant (repo prime `0x100000001B3`, offset `0xCBF29CE484222325` — NOT std FNV-1a; synth-title §1 / brief §5 / consolidate §3e / eyeball-pack / t45-postland / t5-seat-brief — all consistent, 65606 B, GVMH hdr.size=0x2e flags=0x000F count=1). Sidecar `title_synth.slices.json` 607 B fnv `0xEB23B61F7CBA5376`.

**Verdict: SEAT-TIME-DUE** — the two-source compare is runtime-only (F6.1: loader prints fnv; seat compares in python same-turn; never a compiled-in hash). The constant is STANDS; the actual compare happens at E2.

### 4c — g9_log[256] == 1 T3-unlanded marker (:28)

**STANDS** — live `g9_log[256]` == **1** at `:28` (`const char *g9_log[256]; int g9_log_n;`); `g9_log[512]` == **0**. The marker is UNFLIPPED by T2 (T2 types zero seam lines touching g9_log — §9.2 EV-4 adds `title_scene_instance`, §9.3 re-count verified 1/1/1/1/1/1/64). Consolidate §3b expects exactly this state post-T2.

### 4d — era-pin move = STOP row

**STANDS** — brief §6 NEW era-pin rule (gitlink or checkout ≠ 8369a016f ⇒ STOP; bump HELD for upstream #432 land-or-die, morning-pack §8 row B) + consolidate §1 STOPPED branch (era-pin moved at seat ⇒ escalate — bump HELD for #432) + consolidate §8 failure branch. gitlink verified `8369a016f…` same-turn; checkout untouched. A88C5A36 (the R-c page-anchor paste) does NOT move the era pin.

## 5 — SEAT-TIME-DUE inventory (what T2 wake re-checks after R-c lands)

R-c moves RB_CANARY_MAX 8→12, menu to 14/14 legs, A88C5A36 page fnv into rc-prep. T2 wake re-checks, in order:

1. **P5** — anchored subject `git log -1 --format=%s | grep -c '^P3-RC-RESEAT'` == 1 (rc-seat-brief §7 grammar)
2. **P6** — `grep -cF '#define RB_CANARY_MAX 12'` == 1 (content gate; 8 ⇒ queue order unmet ⇒ STOP)
3. **P7** — `grep -cF 'A88C5A36'` ≥ 1 (page-anchor paste proxy)
4. **Menu 14/14** — run.sh printf (ledger §0: file grep ≠ meter); menu file-grep CHECK( == 9 (8 pre-R-c + 1 two-source chrome-page fnv CHECK); spawn_canary == 10 lines / 9 calls post-R-c (8 ids pre-R-c)
5. **Arm §1 row 9** — trio-in-msg: if R-c declares a trio move (rc brief declares ZERO legitimate trio moves — any move must be explicitly named in the landing msg), `git log -1 --format=%B | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'` ≥ 1 with explicit declaration; undeclared move ⇒ STOP-census per dd560ff §2/§4
6. **Arm §1 row 2** — R-c landing msg carries RC-RESEAT subject; `git log -1 --format=%s` anchored subject == 1
7. **Waiver 93f0e5fa STABLE** — `cut -c1-8` == `93f0e5fa` (d4382fcd ⇒ v8-batch unlanded; any other ⇒ waiver law STOP)
8. **Trio byte-exact** — `sed -n '161,163p'` rows unchanged
9. **Gitlink** — `git ls-tree HEAD external/pso-decomp` == `8369a016f…` (unchanged)
10. **g9_log[256] == 1 @:28** — UNFLIPPED by T2; `g9_log[512]` == 0
11. **hg3 label 64 / truth 63** — Δ0; zero CHECK adds
12. **Driver 42/41** — Δ0 (E2 comment-only, unchanged)
13. **Synth pair** — `ls` present (path-class only)
14. **0-dirt baseline** — `git status --porcelain | grep -c '^ M'` == 0
15. **Brief/consolidate authority shas** — re-resolve `git log --oneline -1 -- docs/p3-t2-seat-brief-1.md` (49c7d30) and `git log --oneline -1 -- docs/p3-t2-consolidate-1.md` (acaa1ca); if either moved, use wake value
16. **E2 receipts** — banner/S1/S2/bound-1/walk-end (§4a), two-source fnv vs `0xFC1F1EB79CB71A66` (§4b) — E2 seat evidence
17. **EV-4 flip** — `title_scene_instance` ≥ 1 file; `"tts"` == 1
18. **0.4964 errata** — live 0 post-E2 (E11); do NOT treat 0.4964 ≥1 as an R-c/T2 gate. E2 fingerprint (a)–(d) per docs/p3-rc-hunkretype-1.md (4a4efc3), cite-only: (a) `grep -c 'midpoint (TI 0.2763'` == 1; (b) `grep -c '0.4821'` == 1; (c) E2 landing msg carries TI 0.2625 ×2 AND CANARY 0.6851 ×2 (`grep -oE`, not `-c` — single-line msg); (d) `grep -c 'owner-verified board tile-pair midpoint'` == 1. All four verified PASS at live HEAD; the T2 wake must NOT fire any STOP-branch on 0.4964.
19. **E1/E2 measured shifts** — driver +7 (≥920, 130 rows, 7600a02 §4) and menu +17/+18 (≥350, 46 rows, 7600a02 §5) are MEASURED, not pending — any T2 row citing them cites the landed commits/e1-shift doc, not an expectation. The a3-fix lane owns the E2 fingerprint gate set (rc-hunkretype-1 4a4efc3); T2 cites it, does not re-derive.

## 6 — MOVED rows summary (re-typed, verbatim)

| # | Doc | Row | RE-TYPED old-side |
|---|---|---|---|
| M1 | brief §3 P3 | vi_branch.mk grep needle | `git show HEAD:host/gx/vi_branch.mk \| grep -cF 'DECOMP_SHA  := 8369a016f'` == 1 (double space; single-space returns 0) |
| M2 | brief §3 P5 | loose fallback pattern | `git log -1 --format=%s \| grep -c '^P3-RC-RESEAT'` (anchored; loose pattern returns non-R-c doc commits) |
| M3 | consolidate §9 | `:57` RB_CANARY_MAX 7 | `sed -n '57p'` → `#define RB_CANARY_MAX 8` (post-E1) |
| M4 | consolidate §9 | waiver HEAD blob d4382fcd/worktree 93f0e5fa | both → `93f0e5fa…` (HEAD blob = worktree) |
| M5 | consolidate §9 | pad count 1 | **3** |
| M6 | consolidate §9 | dirty 13 | **0** (dirt-errata) |
| M7 | arm §2 | a3-fix landing grep (loose) | `git log -1 --format=%s \| grep -c '^P3-A3FIX'` (anchored; loose returns doc commits) |
| M8 | arm §2 | `:57` reads 7 | `#define RB_CANARY_MAX 8` (post-E1) |
| M9 | arm §1 row 2 | loose fallback pattern | `git log -1 --format=%s \| grep -c '^P3-RC-RESEAT'` (anchored, E-3b) |
| M10 | arm §4 row 1 | dispose target 7280ea3 | `7280ea9` (live rc-consolidate tip; 7280ea3 invalid — E-3) |
| M11 | brief §7 | 5th git-add path `host/bringup/gen/ladder9_trial_glue.cpp` | 4-file add list (glue is build/-generated, never committed): `gen_ladder9_trial.py` + `ladder9_trial_prelude.h` + `hg3_trial_seam.cpp` + `bringup.mk` |

## 7 — Counts

Per-doc row counts (every typed hunk old-side and needle in brief + consolidate + arm card, re-grepped at live HEAD):

| Document | STANDS | MOVED | SEAT-TIME-DUE | informational | Total |
|---|---|---|---|---|---|
| T2 brief (49c7d30) — §3 preconditions P0–P19 | 15 | 2 (P3, P5) | 2 (P6, P7) | 1 (P0) | 20 |
| T2 brief — §4 hunks | 6 | 0 | 0 | 0 | 6 |
| T2 brief — §5 battery/pins | 9 | 0 | 4 (menu 14/14, Δ0 suite receipts, E2 receipt legs, two-source fnv) | 0 | 13 |
| T2 brief — §6 stops | 6 | 0 | 0 | 0 | 6 |
| T2 brief — §7/§8 commit spec + conditionals | 4 | 1 (§7 5th path) | 2 (C4, C5) | 0 | 7 |
| T2 consolidate (acaa1ca) — §3 meter/receipt + §4 pins + §8 failure branch | 15 | 0 | 4 (§3c sed :57, §3c A88C5A36, §3e receipt legs, §3f Δ0 battery) | 0 | 19 |
| T2 consolidate — §9 baseline | 11 | 4 (:57, waiver, pad, dirty) | 0 | 0 | 15 |
| T2 arm card (25ed29d) — §1 | 4 | 1 (row 2 grammar) | 4 (rows 3,4,5,9) | 1 (row 1) | 10 |
| T2 arm card — §2 | 5 | 2 (landing grep, :57) | 0 | 0 | 7 |
| T2 arm card — §3/§4 | 5 | 1 (§4 row 1 dispose target) | 0 | 0 | 6 |

**Exact counts (authoritative):**
- STANDS: 15 + 6 + 9 + 6 + 4 + 15 + 11 + 4 + 5 + 5 = **80**
- MOVED: 2 + 0 + 0 + 0 + 1 + 0 + 4 + 1 + 2 + 1 = **11**
- SEAT-TIME-DUE: 2 + 0 + 4 + 0 + 2 + 4 + 0 + 4 + 0 + 0 = **16** (brief §3 P6/P7 = 2; brief §5 = 4; brief §8 C4/C5 = 2; consolidate §3 = 4; arm §1 rows 3/4/5/9 = 4 → 2+4+2+4+4 = 16)
- informational: 2 (P0, arm row 1)
- **Total rows: 80 + 11 + 16 + 2 = 109**

**Verdict: T2-BRIEF-TYPES-RETYPED** — 11 MOVED rows (M1–M11), all re-typed with verbatim old-sides above; 16 SEAT-TIME-DUE rows (all R-c-gated or runtime receipts); 80 STANDS rows (the bulk of T2's typed old-sides are needle-not-line-stable and a3-fix-immune by construction). PARTIAL at cap: counts as measured same-turn; T2 dispatch remains R-c-gated. T2 is NOT seat-ready at live HEAD (R-c unlanded — P5/P6/P7 unmet, RB_CANARY_MAX 8, A88C5A36 == 0, menu file-grep 8). T2-BRIEF-TYPES-RETYPED is the honest verdict; the seat dispatches only at R-c landing with the §5 wake-recheck list executed same-turn.

## 8 — Drift note (same-turn)

HEAD moved mid-lane: write-step HEAD `bba9fee…`; sibling commits `58816c2` (P3-MKFIX-CARD-1, docs-only) and `3ca51a3` (P3-E1-WITNESS-1, docs-only) landed while this doc was built — both docs-only, zero code delta, neither touches T2's files. Commit-step HEAD re-resolved same-turn at commit (§9). Sibling untracked docs (`scratch/`) stayed out, never read or staged here. The staged-then-landed `docs/p3-e1-shift-1.md` (7600a02) is cited as landed source — it is in HEAD at write. **PARTIAL at the 30-min cap** (integrator steer): counts below are as-measured at write-step HEAD and re-verified at commit-step HEAD where possible; T2 dispatch remains R-c-gated (P5/P6/P7 unmet; RB_CANARY_MAX 8; A88C5A36 == 0; menu file-grep 8) — no GO row is flipped by fiat.

## 9 — Provenance

- Sources: brief `49c7d30` · consolidate `acaa1ca` · arm `25ed29d` · refresh errata `4464d77` · E1-shift `7600a02` · rc-hunkretype `4a4efc3` (cite-only) · canary-ladder `611403f` · a3fix-absolutes `3150a1e` · E1 `3f453c7` · E2 `aad13b8` · anchor-audit-5 `1a26292` (E11 errata) · AGENTS.md — all committed reads via `git show`, all ancestor-of-HEAD at write.
- Write-step HEAD: `bba9fee007b2b551e17b7e5e7056f63bf90f25b7` (same-turn, at write). Commit-step HEAD: re-resolved same-turn at commit (see commit message).
- Claims==stat: docs/p3-t2-hunkretype-1.md (1 file).
