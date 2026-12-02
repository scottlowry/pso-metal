# P3-T3-HUNKRETYPE-1 — T3 brief hunk old-side RE-DERIVATION post-a3fix (docs only, ZERO-BUILD)

**Write-step HEAD:** `44d6403aa7d67d6d45bfe1384f9045a6fe7915a3` (re-resolved same-turn at write). **Commit-step HEAD:** `41a13c1665b469762dbe1e0496d1d4b89969cffa` (re-resolved same-turn at commit; drift since write = docs-only sibling commits `529efa3`/`6f7378c`/`41a13c1` + `f8ee877` R-c reseat-datum (docs-only) — zero host/ code delta in committed tree; R-c seat in-flight UNCOMMITTED working-tree edits (`host/gx/dl/gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh`, 3 M + staged `docs/p3-bk-checkwrap-1.md`) never read/staged/touched; committed reads via `git show HEAD:` unaffected and re-verified identical at commit-step HEAD). Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` (`git ls-tree HEAD` same-turn; checkout untouched; era reads object-level only via `git -C external/pso-decomp show <sha>:<path>` / `git -C external/pso-decomp grep -c ...`; never read as source). Working tree NEVER read as source; committed reads via `git show HEAD:` only. ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; python stdlib only. Own-path: this doc only. No -A, no amend, no push, no kanban. Disc paths never printed; local_assets path-class names only. Scott Lowry identity. AI-assisted, human reviewer/submitter Scott Lowry.

**Task:** T3 (Seat 5) queues behind T2 (R-c → T2 → T3). Its brief (`e8a591a`), consolidate (`ee048ac`, over `429503c`), arm card (`2e7eae8`) and T-d presheet (`docs/p3-td-presheet-1.md`, tip `b6bc58c` + drift-append `c1cfd28`) were authored PRE-a3-fix and PRE-v8-batch. Every typed hunk old-side/needle/line-cite re-grepped at live HEAD; verdict STANDS / MOVED (RE-TYPED old-side verbatim, corrected lines) / SEAT-TIME-DUE (gated on R-c or T2 — name the gate; T3-unlanded `g9_log[256]==1` marker @`:28` must stay intact until T3 flips it to 512). T3 touches `hg3_trial_test.cpp` + regen guard regions — a3-fix did NOT move those (E1 menu/E2 driver zones only); expect mostly STANDS, plus the brief's driver/menu-era preamble rows (expect-13-M, d4382fcd, RB 7, 453L) which are stale-by-era.

**Authority sources read in full (committed, same-turn):** T3 brief `e8a591a` (docs/p3-t3-seat-brief-1.md), T3 consolidate `ee048ac` (docs/p3-t3-consolidate-1.md, over `429503c`), T3 arm card `2e7eae8` (docs/p3-t3-arm-1.md), T-d presheet (docs/p3-td-presheet-1.md @HEAD), plus authorities docs/p3-e1-shift-1.md (`7600a02`) + docs/p3-canary-ladder-1.md (`611403f`) — CITE-DEFER measured shifts, NOT re-derived; mkfix card `58816c2` (docs/p3-mkfix-card-1.md) — cite-only, do NOT duplicate; sibling hunkretype pattern `8ced82e` (docs/p3-t2-hunkretype-1.md) + `4a4efc3` (docs/p3-rc-hunkretype-1.md); 19 dirt-stamps (b14dbad-chain, intake `2c22284`, from `f82e564`); dirt-errata `f82e564`. Landed commits read same-turn: `f82e564` (REPIN-V11-SEAT), `3f453c7` (E1), `aad13b8` (E2). AGENTS.md.

## 0 — Shift zones (measured, landed — cite-only, NOT re-derived)

| Zone | Mechanism | Delta |
|---|---|---|
| Driver `host/gx/dl/gx_logo_driver.cpp` | E2 `aad13b8` (7 comment lines between :919 and :920, comment-only, 1780→1787; 42 CHECKs unchanged; :920-926 insert; TI 0.2625 / CANARY 0.6851, deviation 0.000; 0.4964 STILL 0 post-E2 — E11 errata, superseded by E2 fingerprint gate set (a)–(d) per `4a4efc3`, cite-only) | lines ≥ 920 shift **+7** (e1-shift-1 `7600a02` §4; 130 rows); lines ≤ 919 unchanged; needle strings byte-identical |
| Menu `host/gx/dl/gx_menu_driver.cpp` | E1 `3f453c7` (case-8 block 17 lines before :350 default; 1 spawn line after old :397; 453→471) | lines 350–397 shift **+17**; lines ≥ 398 shift **+18**; lines < 350 unchanged; `:57` in-place 7→8 (+0); RB_CANARY_MAX **8**; spawn_canary 9 lines / 8 calls; naive CHECK 8 / call-site 7; menu leg-count STAYS 13/13 (run.sh printf, §0 law) |
| clut `host/gx/dl/gx_logo_clut.h` | E1 `3f453c7` | lines below :51 shift **+23** (344→367); out of T3's own-path fence |

T3's own files carry **zero driver/menu in-zone cites** (verified — all T3 hunk targets are hg3/gen/prelude/mk files untouched by a3-fix; the a3-fix zones are Δ0 for T3's hunks).

## 1 — T3 brief (`e8a591a`) — re-derivation rows

### 1a — §3 preconditions P1–P8

| # | Command (as written) | Live value @`44d6403` | Verdict |
|---|---|---|---|
| P1 | `git ls-tree HEAD external/pso-decomp` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | STANDS |
| P2 | pad count `grep -c 'ControllerInputContext \*pad'` | **3** (brief observed 1 — pre-v8 residue) | **MOVED** — RE-TYPED below |
| P2 | waiver `git show HEAD:host/bringup/waiver-header.sha256` | **93f0e5fa** (brief observed `d4382fcd…`) | **MOVED** — RE-TYPED below |
| P2 | batch-land grep `git log --oneline \| grep -iE 'REPIN-426-(6\|7\|8) SEAT'` | returns STOP-datum commits (62ac249/807c1c5/9c2bf21 + loose 540a2f3) — NOT the landed batch | **MOVED** — RE-TYPED below |
| P3 | T2 landed: `"tts"`==1 + `g9_t2_`≥1 | **0 / 0** (T2 unlanded — EV-4 gap live) | **SEAT-TIME-DUE** — T2 gate |
| P4 | `g9_log[256]`==1 @`:28` | **1** @`:28`; `[512]`==0; guard line `:29` `if (g9_log_n < 256)` intact | STANDS — T3-unlanded marker intact |
| P5 | hg3 `CHECK(`==64 + truth==63 | **64 / 63** (`#define` at `:28`) | STANDS |
| P6 | `TTitleLogo::TTitleLogo` ≥ 1 in presheet + `TUnk_804EE470`==0 tree-wide | presheet grep == **3**; pin grep == **0** (via submodule) | STANDS (command form noted below) |
| P6 | command form `git grep -c 'TUnk_804EE470' 8369a016f` | **invalid in the parent repo** (submodule objects not in parent) | **MOVED** — RE-TYPED below |
| P7 | driver `CHECK(`==42 | **42** | STANDS |
| P7 | menu `:57` `RB_CANARY_MAX` (7 pre-a3/E1, 8 post) | **8** (post-E1 `3f453c7`; R-c unlanded → 12 pending) | **MOVED** — RE-TYPED below |
| P8 | base needles inventory (all count==1) | gen `chs2` @`:61` ✓ · S8 comment @`:122` ✓ · H4 `struct TTitleScene`+ctor @`:99-100` ✓ · H5 extern @`:167` ✓ · H3 member pair @`:196` ✓ · E5(b) extern @`:266` ✓ · seam `:44`/`:182`/`:185`/`:186` ✓ · T-a/b/c `:220`/`:416`/`:437` ✓ · T-d `:443` ✓ · mk `:588` ✓ — all count==1 | STANDS |

**RE-TYPED P2 (old-side verbatim, batch-land anchor):** `git log --oneline -30 | grep -m1 -iE 'REPIN-V11-SEAT|REPIN-426-9'` → **f82e564** (`REPIN-V11-SEAT` — the merged v7–v11 batch landed; the brief's `REPIN-426-(6|7|8) SEAT` pattern matches only STOP-datum commits, not the landed batch). Loose pattern STALE-NOW — anchored grammar `git log --oneline -30 | grep -m1 -E '^P3-REPIN-V11-SEAT|REPIN-V11-SEAT'` — the live landed commit `f82e564` is the P2-satisfied batch-land evidence (waiver `93f0e5fa…` rides it).
**RE-TYPED P2 (waiver):** `git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8` → `93f0e5fa` (full `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` verified via `git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256`). `d4382fcd` is a FAIL-branch sentinel only.
**RE-TYPED P2 (pad):** `git show HEAD:host/input/include/pso_input.h | grep -cF 'ControllerInputContext *pad'` → **3** (v8 batch `f82e564` landed).
**RE-TYPED P6 (era needle form):** `git -C external/pso-decomp grep -c 'TUnk_804EE470' 8369a016f -- .` → **0** (dead-confirmed; E2/E3/E4 needles sole authority). The parent-repo form `git grep -c 'TUnk_804EE470' 8369a016f` is invalid — submodule objects are not in the parent repo.
**RE-TYPED P7 (menu :57):** `git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'` → `#define RB_CANARY_MAX 8` (post-E1 `3f453c7`; in-place, same line count; R-c pending → 12).

### 1b — §4 hunk pointers / §8 SHIFT rows

| §8 SHIFT row | stale cite | live value | Verdict |
|---|---|---|---|
| H1 | as-written `…_8001ED80.cpp` chs2 (count 0, BROKEN pre-existing) | `    "chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),` @`:61` — count==1 | STANDS — brief §4 table already re-types the needle (§9.3-form adoption, t23 §6 ruling cited); brief §1 H1 row still carries the dead `8001ED80` needle (presheet §1 — flag, not re-typed here) |
| H4 | prelude :99–100 | UNMOVED :99/:100 (W2@105 lands below) | STANDS |
| H5 | prelude extern :162 | :167 (+5) | STANDS — live `:167` |
| H3 | run_prelude member pair :195 | :196 (+1) | STANDS — live `:196` |
| E5(b) | run_prelude extern block :265 (sheet prose :267) | :266 (+1) | STANDS — live `:266` |
| mk | `bringup.mk` prereq needle :585 | :588 (+3, post-v8) | STANDS — live `:588` |

### 1c — §5 battery / meter expectations

| Row | Live value | Verdict |
|---|---|---|
| hg3 63 truth / 64 label → 67/68 (+4) | 64/63 (intake; landing = seat-time) | STANDS (expectation) |
| g9_log 256 → 512 (H6) | `:28`/`:29` intact; [512]==0 | STANDS (expectation; flip = seat-time action) |
| glue `ladder9_trial_glue.cpp` manifest+fnv | — | SEAT-TIME-DUE (regen at seat; fail-loud re-cert) |
| witness texts | HG3.279a/281e-b/281f retargeted | SEAT-TIME-DUE (runtime receipts) |
| menu suite Δ0 | file-grep 8 (pre-R-c); meter = run.sh printf (not runnable zero-build) | STANDS-as-expectation (R-c-gated 14/14) |
| driver 42 Δ0 | 42 | STANDS |
| other bringup suites Δ0 | run.sh `EXIT=0` == 14 | STANDS (expectation) |
| MUST-NOT pins | gitlink ✓ · trio rows byte-exact `:161-163` (grep 4) ✓ · L9 fnvs (grep 4) ✓ · supply goldens (constants cited) ✓ · note-vector `:118`/`:395` present ✓ | STANDS |
| waiver law | 93f0e5fa only-else-Scott-OK | STANDS — live `93f0e5fa` |

### 1d — §6 T-d CONDITIONAL sub-leg

Brief §6 re-state = **HOLD** (v7b-green gate UNSATISFIED @`c620ec4`) — **STALE**: the T-d presheet (`b6bc58c` + `c1cfd28`) §5 verdict = **PRE-TYPED** (4 CHECKs = T3's entire +4; 64/63→68/67; anchor after 281f close `:441`, needle count==1 @`:443`); the brief's own §6-note already re-states this. One-command verify: `git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED'` → **1** ✓ STANDS.

### 1e — §7 stops / §8 commit spec

§7 stops 1–10 — STANDS (grammar, not line-anchored). §8 own-path list — 7 paths (gen · run_prelude · prelude · ladder7_seam · hg3_seam · hg3_test · landing-receipt doc); all 6 host paths exist (landing-receipt doc ABSENT, seat-time) ✓ STANDS. No invalid glue path in T3's own-path list (glue is `build/`-generated, never committed — unlike T2's M11). §8 message skeleton — STANDS.

## 2 — T3 consolidate (`ee048ac`) — re-derivation rows

### 2a — §3 meter spot-verify

| Row | Live value @`44d6403` | Verdict |
|---|---|---|
| §3a hg3 label == 64 | 64 | STANDS |
| §3a hg3 truth == 63 | 63 | STANDS |
| §3b `g9_log[256]` == 1 @`:28` | 1 @`:28` | STANDS — §5 key row |
| §3b `[512]` == 0 | 0 | STANDS |
| §3c driver == 42 | 42 | STANDS |
| §3d menu `:57` (7 pre-a3 / 8 E1 / 12 post-R-c; wake expect 12) | **8** (live; R-c unlanded) | **MOVED** — RE-TYPED below |
| §3d run.sh `EXIT=0` == 14 | 14 | STANDS |
| §3e pad == 3 | 3 | STANDS |
| §3e `"tts"` == 1 (T2 landed) | **0** | **SEAT-TIME-DUE** — T2 gate |
| §3e `g9_t2_` ≥ 1 (T2 landed) | **0** | **SEAT-TIME-DUE** — T2 gate |

**RE-TYPED §3d (old-side verbatim):** `git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'` → `#define RB_CANARY_MAX 8` (post-E1 `3f453c7`; R-c pending → 12). "At T3 wake rows 1–4 landed ⇒ expect 12" is stale-by-era — the live ladder (canary-ladder `611403f` §3/§4) says post-R-c = 12; R-c unlanded → 8.

### 2b — §4 regen needles (E2/E3/E4)

| Row | Live value | Verdict |
|---|---|---|
| `TUnk_804EE470` tree-wide == 0 | 0 (via submodule) | STANDS |
| E2 `TTitleLogo::TTitleLogo(TObject *parent) : TObject(parent) {` + `owner = parent;` | `:51`/`:52` — count==1 (TitleTextures.cpp) | STANDS |
| E3 `overlay_layer = new TTitleLogo(tl_clipout);` | `:340` — count==1 (TTitleScene.cpp) | STANDS |
| E4 `new TScreenFadeIn(tl_fade, destroy_download_server);` | `:365` — count==1 | STANDS |
| E7 EV-3 retype-to-successor | no `TUnk_` text in typed hunks | STANDS |
| GUARD-miss = STOP | — | STANDS (grammar) |

### 2c — §5 pins zero-move

| Row | Live value | Verdict |
|---|---|---|
| trio rows `:161-163` (c5dbc75d/d5ede9bb/0da56e92) | grep 4; rows byte-exact | STANDS |
| L9 fnvs (40CAE59E/FC6DDD85/0D55D692/652A191B/1228EAD3) | grep 4 | STANDS |
| gitlink 8369a016f | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | STANDS |
| submodule status detached | ` (heads/master-7-g8369a016f)` | STANDS |
| waiver `git show HEAD:host/bringup/waiver-header.sha256` + blob shasum | `93f0e5fa…` (full sha verified) | STANDS |

### 2d — §6 T-d disposition re-state

**HOLD re-state — STALE** (already superseded in the consolidate's own §6-note by the presheet §5 PRE-TYPED verdict) — MOVED-note; no re-type needed beyond the doc's own note.

### 2e — §8 next wake (BK) — cited rows verbatim

BK P8 row (`g9_log[256]` cap 512 + hg3 68 label / 67 truth) — **SEAT-TIME-DUE** (T3 unlanded; live 256/64).

### 2f — §10 failure branch

`git status --porcelain | grep -c '^ M'` — "expect the tracked-dirty seat lane as found" — **MOVED**: baseline 0 M (dirt-errata `f82e564`; 19 dirt-stamps stamp "expect 0 M + untracked build/"); live `44d6403` = **3 M** (sibling BK in-flight dirt — `host/gx/dl/gx_menu_dl.h`, `host/gx/dl/gx_menu_driver.cpp`, `host/gx/preview/preview.sh` — never staged/touched by this lane; committed reads via `git show HEAD:` unaffected). RE-TYPED: expect 0 M baseline; live 3 M sibling-owned; never `git add` these.

## 3 — T3 arm card (`2e7eae8`) — re-derivation rows

### 3a — §1 T2 landing verify

| # | Command (as written) | Live value @`44d6403` | Verdict |
|---|---|---|---|
| 1 | `git rev-parse --short HEAD` | `44d6403` | informational |
| 2 | subject grep `git log -1 --format=%s \| grep -c 'P3-T2-SEAT'` | **0** | **SEAT-TIME-DUE** — T2 gate; loose pattern STALE-NOW (E-3b class) — RE-TYPED below |
| 3 | `"tts"` == 1 | **0** | **SEAT-TIME-DUE** — T2 gate |
| 4 | `g9_t2_` ≥ 1 | **0** | **SEAT-TIME-DUE** — T2 gate |
| 5 | `title_scene_instance` refs ≥ 1 | **0** | **SEAT-TIME-DUE** — EV-4 gap live |
| 6 | `g9_log[256]` == 1 | **1** @`:28` | STANDS — §5 key row |
| 7 | hg3 `CHECK(` == 64 | **64** | STANDS |
| 8 | truth == 63 (`#define` :28) | **63** | STANDS |
| 9 | waiver `cut -c1-8` == 93f0e5fa | `93f0e5fa` | STANDS |
| 10 | gitlink 8369a016f | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | STANDS |
| 11 | PRE-TYPED marker == 1 | **1** | STANDS |
| 12 | T-d needle == 1 | **1** @`:443` | STANDS |

**RE-TYPED §1 row 2 (anchored grammar per landing-verify law):** `git log -1 --format=%s | grep -c '^P3-T2-SEAT'` — expect 1 at T2 landing; 0 at live HEAD (T2 unlanded). Loose `grep -c 'P3-T2-SEAT'` matches any commit message containing the substring (E-3b class) — do NOT use at wake.

### 3b — §2 prior state

| Row | Live value @`44d6403` | Verdict |
|---|---|---|
| T2 trigger UNLANDED | tts==0, g9_t2_==0, title_scene_instance==0 | STANDS (live state) |
| v8+v9+v10 batch LANDED | pad==3, waiver 93f0e5fa, f82e564 ancestor YES | STANDS |
| T3-unlanded intake | hg3 64/63 ✓ · g9_log cap 256 ✓ · driver 42 ✓ · menu `:57` RB_CANARY_MAX **7** → **8** | **MOVED** — RE-TYPED below |
| T3 markers (`g9_part_ids`/`x:chr-sel-reset`/`HG3.282`) == 0 | 0 code hits (one `:221` comment mention — the HG3.279a parenthetical) | STANDS |
| PRE-TYPED marker == 1 | 1 | STANDS |
| 0-dirt baseline | baseline 0 M (dirt-errata); live 3 M sibling BK in-flight (never staged) | STANDS-as-baseline (see §2f) |
| gitlink 8369a016f ls-tree | exact match | STANDS |
| E2/E3/E4 era needles | `:51`/`:52`/`:340`/`:365` verified live (submodule object-level) | STANDS |
| `TUnk_804EE470` == 0 | 0 (submodule) | STANDS |

**RE-TYPED §2 row (menu :57):** `git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'` → `#define RB_CANARY_MAX 8` (post-E1 `3f453c7`; NEVER a T3 edit; expect 12 only post-rows-2/3).

### 3c — §3 dispatch + §4 abort rows

| Row | Verdict |
|---|---|
| §3 authorities (brief `e8a591a`, consolidate `ee048ac`, presheet `b6bc58c` + `c1cfd28`) | STANDS — all ancestor YES same-turn |
| §3 gates (t23 §2 +4 CHECKs; GUARD-miss STOP; g9_log flip; T-d PRE-TYPED) | STANDS |
| §3 T-d verify command | STANDS — marker == 1 |
| §3 arm condition (P2 ✓ + P3 ✗) → T3 PARKED | STANDS — live state (the gate is correctly unmet) |
| §4 row 1 (T2 unlanded → PARKED) | STANDS — §5 key row |
| §4 rows 2–6 (T3 out-of-order / hg3 ≠ 64/63 / PRE-TYPED ≠ 1 / pin moves / T2 landed with T3 flipped) | STANDS (not exercised; row 4 unexercised — marker == 1) |

## 4 — T-d presheet (`docs/p3-td-presheet-1.md` @HEAD) — re-derivation rows

### 4a — §2 HEAD state table

| Check (as written) | Live value @`44d6403` | Verdict |
|---|---|---|
| T-d needle `grep -cF '    timeset.restart_main_phase();'` | **1** @`:443` | STANDS |
| hg3_trial_test.cpp `grep -c 'CHECK('` | **64** label / 63 truth | STANDS |
| T3 markers | 0 code hits (one `:221` comment mention) | STANDS |
| T2 markers (gen `"tts"` / seam `g9_t2_`) | 0 / 0 | STANDS |
| `waiver-header.sha256` @HEAD | `d4382fcd…` | **MOVED** — RE-TYPED below |
| H5 extern line / H3 member pair / E5(b) extern block | count 1 each @`:162`/`:195`/`:265` | **MOVED** — RE-TYPED below |
| carrier @HEAD prelude: `:107` use / `:127` def / `:128` extern | — | **MOVED** — RE-TYPED below |
| same-TU precedent t1_payload | `:376-378` — present, byte-exact (`static SystemSaveData t1_payload;` + `.language = 1;`) | STANDS |

**RE-TYPED §2 (waiver):** `git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8` → `93f0e5fa` (v8 batch `f82e564` landed; full sha `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` verified same-turn).
**RE-TYPED §2 (H5/H3/E5(b) lines):** H5 extern → **`:167`** (+5) · H3 member pair → **`:196`** (+1) · E5(b) extern block → **`:266`** (+1). Needle-not-line governs; all count==1.
**RE-TYPED §2 (carrier):** use → **`:110`** · def → **`:130`** · extern → **`:131`** (post-W2 fwd-decl `:105`; W4 `get_card_load_sequence_state` `:133`; filename `:135`). `system_save_payload` extern `:131`; def `:130` (post-W2; `:132+` incl W4 per §2b — W4 is below the def, so the def stays `:130`).

### 4b — §2b carrier-shape resolution

"No rename, `language` survives, def `:127`→`:130` (post-W2) → `:132+` incl W4" — live: def `:130` ✓ (W2 fwd-decl `:105` landed `f82e564`; W4 `:133` landed). **STANDS** (§2b cites 426-5 typed new-sides, re-confirmed by 426-9 `6ede866`).

### 4c — §3 final byte-exact text (65-line block)

Anchor neighborhood: 281f close `:441` / `reset_main_phase_state();` `:442` / `timeset.restart_main_phase();` `:443` — live ✓ **STANDS**. E5(b) two substitutions (`unk_1C`→`owner`, `:280`/`:300` in block) — needle text, count==1 each (verified at write); no line-cite — STANDS.

### 4d — §4 gate status

"T2 unlanded, v8+v9+v10 batch unlanded (`d4382fcd` @HEAD), wave-2 code reverted-in-tree awaiting v11+ re-arm" — **STALE** (batch LANDED `f82e564`; wave-2 LANDED; v11 sheet `6ede866` landed). The stale-gate statement is superseded by the presheet's own §5 PRE-TYPED verdict. Residual-risk item (iii) (a3-fix/R-c landed diffs do not rewrite T1's 281e/281f) — ✓ STANDS (`:441–443` neighborhood stable).

### 4e — §5 verdict PRE-TYPED

STANDS — marker == 1; block is host-side text (immune to era-pin moves; §2b carrier-shape resolution cites 426-5 typed new-sides re-confirmed STAND by 426-9).

### 4f — §6 drift note

"carrier def still prelude `:127` (wave-2 UNLANDED)" — **MOVED**: live def `:130` (wave-2 LANDED `f82e564`). "waiver `d4382fcd` @HEAD" — **MOVED**: live `93f0e5fa`.

## 5 — Stale-by-era preamble rows (19 dirt-stamps / ladder updates)

| Row | Doc-line instances | Live truth @`44d6403` | Disposition |
|---|---|---|---|
| expect-13-M | brief §0 discipline · brief §9 drift note · consolidate §10 · td-presheet §0 | baseline **0 M** + untracked build/ (dirt-errata `f82e564`; 19 dirt-stamps b14dbad-chain stamp "expect 0 M + untracked build/", intake `2c22284`); live **3 M** sibling BK in-flight (`gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh` — never staged/touched by this lane) + staged sibling `docs/p3-bk-checkwrap-1.md` | **RE-TYPED** — authoritative command `git status --porcelain \| grep -c '^ M' == 0` at baseline; live 3 M sibling-owned |
| d4382fcd | brief §3 P2 · td-presheet §2/§4/§6 | `93f0e5fa` (full sha verified) — waiver law, only-value, never ancestor-claimed | **RE-TYPED** |
| RB 7 | brief §3 P7 · arm §2 · consolidate §3d ladder-note | `:57` = **8** (post-E1 `3f453c7`; R-c unlanded → 12 pending) | **RE-TYPED** |
| 453L | **ZERO hits in the four docs** (grep verified) | menu 453→471 (+18) is the cite-only measured delta (e1-shift-1 `7600a02` §5; canary-ladder `611403f` §4) | zero rows — recorded as zero-hit confirmation; no re-type needed |
| driver 1780→1787 | not in the four docs (cite-only) | 1787 (+7, E2 `aad13b8`) | cite-only |

## 6 — Key rows (explicit, as the task orders)

- **regen GUARD-miss = STOP grammar** — STANDS (brief §7 NEW stop 3; consolidate §4; arm §3 gates): any `slice_fn`/`must_contain`/`emit_data` GUARD line (`signature count 0 (want 1)` / gen `sys.exit`) = STOP with datum — never retype a needle blind from decode/era-peek; E6 table sole regen authority.
- **PRE-TYPED == 1 one-command verify** — STANDS: `git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED'` == **1** (b6bc58c + c1cfd28). `ca63288` stale-grammar warning ("T-d stays v7b-green-gated") is retained-but-stale — superseded by the presheet §5 verdict; do NOT dispatch past it.
- **cap 256→512 flip point** — STANDS: H6, T3's own; live `:28`/`:29` intact (`g9_log[256]`==1, guard `if (g9_log_n < 256)`); the `g9_log[256]==1` marker must stay intact until T3 flips it to 512 — flip is the seat-time action (SEAT-TIME-DUE).
- **99 ILP32 bringup.mk note** — cite-only, do NOT duplicate: rides T2's mkfix absorption per docs/p3-mkfix-card-1.md (`58816c2`) (T2 §9.6 mk prereq needle `:585→:588`, post-v8/post-batch, needle-not-line). T3's own bringup.mk touch is the `:588` prereq needle (§1b row, STANDS). Do NOT re-type the mkfix card.
- **T-d PRE-TYPED vs ca63288 stale grammar** — STANDS (brief §6-note + consolidate §6-note already re-state; verify ==1).
- **0.4964** — not in T3's files; cite-only (e1-shift/canary-ladder: `0.4964` == 0 post-E2; E11 errata superseded by E2 fingerprint gate set (a)–(d) per `4a4efc3`).
- **T3-unlanded `g9_log[256]==1` marker @`:28`** — STANDS, §5 key row: must stay intact until T3 flips it to 512 (SEAT-TIME-DUE).
- **EV-4 first-lander flip** — T2 owns `title_scene_instance` def; T3 drops its own def row (t23 §3). T3's markers (`g9_part_ids`/`x:chr-sel-reset`/`HG3.282`) == 0 code hits (one `:221` comment mention). SEAT-TIME-DUE (T2).

## 7 — Verdict

**T3-BRIEF-TYPES-11-RETYPED.** 11 distinct logical RE-TYPED rows (~30 doc-line instances): expect-13-M (dirt) · waiver d4382fcd→93f0e5fa · RB_CANARY_MAX 7→8 (brief P7 + arm §2) · consolidate §3d expect-12→live 8 · pad 1→3 · batch-land grep loose→anchored (`f82e564` REPIN-V11-SEAT) · P6 git grep form→submodule form · td-presheet §2 H5/H3/E5(b) lines (:162/:195/:265→:167/:196/:266) · td-presheet §2/§6 carrier lines (:107/:127/:128→:110/:130/:131; §6 drift-note :127→:130) · T-d HOLD→PRE-TYPED (brief §6 + consolidate §6 + td-presheet §4 — already re-stated in docs' own §6-notes; stale main-body rows) · arm §1 row 2 loose pattern→anchored `^P3-T2-SEAT`. 453L: zero hits in the four docs — recorded, no re-type.

Counts: **STANDS** — the bulk (P1/P4/P5/P8/1b/1c/2c/3a-rows-6-12/3b/3c/4a-needle/4c/4e/4f-neighborhood; all hunk needles count==1); **SEAT-TIME-DUE** — P3 T2 gate (tts/g9_t2_/title_scene_instance 0/0/0), consolidate §3e, arm §1 rows 2-5, glue fnv, witness texts, g9_log flip, menu meter post-R-c (14/14), 68/67 landing, BK §8 rows, EV-4 flip; **RE-TYPED** — 11 logical rows (§5 + per-doc tables); **STALE-note** — td-presheet §4 stale gate statement (batch landed; superseded by presheet §5 PRE-TYPED).

**Queue posture: T3 PARKED** (T2 unlanded — tts==0, g9_t2_==0, title_scene_instance==0; R-c unlanded — RB_CANARY_MAX 8 not 12, A88C5A36==0). The a3-fix zones (driver +7, menu +17/+18) are Δ0 for T3's hunk targets; T3's files are a3-fix-untouched. HARD CAP: partial — 453L/driver-1780 zero-hit confirmations + per-doc tallies are exact; no unread legs remain beyond the SEAT-TIME-DUE set (T2 gate + seat-time actions).

*Claims==stat: docs/p3-t3-hunkretype-1.md (1 file)*
