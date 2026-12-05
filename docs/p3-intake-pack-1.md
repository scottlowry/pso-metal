# P3-INTAKE-PACK-1 — consolidated intake snapshot pack (zero-build, paste-ready)

**Lane:** zero-build paper lane. Inherits the six source docs (not re-derived): `docs/p3-meter-ledger-1.md` (through ERRATA-7) · `docs/p3-title-queue-census-1.md` · `docs/p3-wave-errata-1.md` · `docs/p3-432-sym-impact-1.md` · `docs/p3-band-delta-2.md` · `docs/p3-landing-errata-prep-1.md`. Plus `docs/p3-t2-verifystamp-1.md` for the T2 verdict. No working-tree reads as source; committed reads via `git show HEAD:` / `git status --porcelain` only. Submodule gitlink untouched. No -A/amend/push/kanban/builds. Identity: Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-intake-pack-1.md (1 file).

Purpose: one authority snapshot for the next seat queue. Every queued-seat lane re-derives the same baseline facts and tips move mid-lane — this doc collapses that. Briefs cite this doc by path; each row carries the ONE command that re-verifies it at wake.

---

## 1. Baseline block

- **HEAD:** `f26129124e85de779d3d9fddeac1c4aef41a8b88` at write-step (P3-WAVE-ERRATA-1, docs-only). Commit-step HEAD drifted mid-lane by sibling docs-only commits (P3-ERRATA-STAMP-1/6 STATUS, P3-T4SYNTH-PRECHECK-1, P3-ERRATA-STAMP-6 README, P3-FORK-HYGIENE-1); host/ committed-tree delta EMPTY across the drift band (docs-only). **Lane-log disclosure:** my staged copy of this file was swept into sibling commit `b0ecfb4` (P3-ERRATA-STAMP-6, STATUS) mid-lane — the sibling lane's `b0ecfb4` briefly contained this file; it was then repaired by the sibling (reset --mixed, unpushed own commit; current HEAD is clean and this file is untracked on disk). I never swept anything and never amended.
- **gitlink `external/pso-decomp`:** `8369a016f5f2ca900945c77e2c43a31989e13975` — HELD (band-delta-2 / repin-status-1 HOLD). Re-check: `git ls-tree HEAD external/pso-decomp` (expect `160000 commit 8369a016f…`).
- **waiver `host/bringup/waiver-header.sha256`:** `93f0e5fa…` — re-check: `git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8` (expect `93f0e5fa`). Any other sha = STOP.
- **gitlink / waiver are MUST-NOT-move** at any seat (waiver moves only via the v8-batch one-disclosed-commit law; any hash move beyond `93f0e5fa` needs Scott's explicit OK).
- **Dirty-state expectation (live, uncommitted):** exactly the 3 trio files, all ` M` — `host/gx/dl/gx_menu_dl.h` (+149), `host/gx/dl/gx_menu_driver.cpp` (+178), `host/gx/preview/preview.sh` (+9) — the R-c' seat-lane payload. Engine files (`gx_dl.c` / `gx_dl.h` / `gx_dl_metal.m`) are COMMITTED (`2082ffb` P3-RD-MULTIBIND-1); README/STATUS are clean. Untracked: `build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/` (5 dirs) + `scratch/` — no untracked sibling docs live (the `docs/p3-title-queue-census-1.md` / `docs/p3-bkt6a-arm-1.md` untracked siblings cited in older docs are now tracked).
- **Exact re-check command at wake (one line):**
  `git status --porcelain && git diff --cached --name-only`
  — expect: exactly ` M` ×3 (the trio) + 6 untracked lines (5 build/ dirs + scratch/), and the staged set EMPTY. Any other shape = a sweep/collision happened — escalate, do not re-derive.
- **Staged content law:** nothing is staged at intake (`git diff --cached --name-only` = 0). This lane stages nothing and commits one file via explicit pathspec only.
- **Recent subjects (for orientation):** `f261291` P3-WAVE-ERRATA-1 · `0e6de6f` P3-TITLE-QUEUE-CENSUS-1 · `3c45cf9` P3-LANDING-ERRATA-PREP-1 · `5f11d3a` P3-T2-VERIFYSTAMP-1 · `ca78ba8` P3-BKT6A-ARM-1 · `9f662b1` P3-432-SYM-IMPACT-1 · `30bb230` P3-REPIN-STATUS-1 · `0d27f31` P3-MULTIBIND-STOP-1 · `2082ffb` P3-RD-MULTIBIND-1 · `c84a08b` P3-T3-ARM-1 · `8b19ede` P3-PUBLIC-STATUS-2 · `112a2f2` P3-METER-LEDGER-1 · `33f5fd5` P3-SUPPLY-ASK-2 · `f538433` P3-BAND-DELTA-2 · `4826366` P3-OPENSEET-PRESCREEN-2 · `69857c5` P3-T4SYNTH-ARM-1.

---

## 2. Seat-queue table (every rung)

Columns: rung · carded doc (cite by path) · trigger status (live @`f261291`) · blocker class · legal-now. Trigger statuses inherit census §2 + t2-verifystamp + wave-errata; meter rows are NOT re-derived here (see §3).

| # | Rung | Card | Trigger status | Blocker class | Legal now? |
|---|---|---|---|---|---|
| 1 | **T1** (payload-arm → title mints) | `docs/p3-t1-presheet-1.md` (pre-authored; no arm card) | **LANDED** (`ba3a7a4`) | NONE — landed | n/a |
| 2 | **R-d4** (L9-S2 gate rewrite) | `docs/p3-rd4-presheet-1.md` | **LANDED** (`bf5785c`) | NONE — landed | n/a |
| 3 | **a3** (a3-fix, RGB5A3) | `docs/p3-a3fix-arm-1.md` (+ E1 `3f453c7` + E2 `aad13b8`) | **LANDED** (both shas ancestor YES) | NONE — landed | n/a |
| 4 | **R-c-prime / MULTIBIND** (R-c reseat) | `docs/p3-rcprime-card-1.md` (`f636785`, pre-inked; rc-arm `10ee3ac` historical) | **IN-FLIGHT / STOP — NOT SEATED.** Engine LANDED (`2082ffb`, 3 files, +103/−14); stop-datum landed (`0d27f31`: menu **17/19**, 7 ±0 MISMATCH rows, sheet-dispute — NOT a regression; `verify_failures=1`; CA-R3 not a true-teeth witness). Trio **uncommitted** (3 M live). rcprime §1 gate rows (`19/19 PASS` + `verify_failures=0` + `run.sh rc=0`) NOT met. | **SEAT** — R-c' blocked on the rc2 retype sheet (the 7-cell geometry-vs-want-table sheet-dispute needs an explicit retype-sheet lane, NOT a want-retype at the seat; `docs/p3-multibind-stop-1.md` + `docs/p3-rc-consolidate-1.md`) | **NO** — do NOT dispatch R-c' against `2082ffb`; re-arm only after the retype-sheet lands + a clean R-c' landing carries the gate rows |
| 5 | **T2** (`initialize_lobby_title_scene` real supply leg) | `docs/p3-t2-arm-1.md` (`25ed29d`, STALE — superseded by wake-cards §2 `b4f8aed` + t2-hunkretype `8ced82e`; refresh `4464d77` historical; brief `docs/p3-t2-seat-brief-1.md`) | UNLANDED (0 `^P3-T2-SEAT-1`; `g9_t2_`/`title_scene_instance`/`tts` == 0) | **WAKE-CHAIN** — R-c unlanded (card §4 row 1: R-c stop/unlanded ⇒ T2 stays PARKED). Law-free, bytes-free — chain-gated only | **NO** — **T2-ARM-NEEDS-RETYPE** (t2-verifystamp `5f11d3a`): §1b GOAL NOT dispatchable at HEAD; re-issue only at a clean R-c' landing carrying the rcprime §1 gate rows |
| 6 | **T3** (TTitleScene ctor real) | `docs/p3-t3-arm-1.md` (`c84a08b`, refreshed; supersedes stale `2e7eae8`) | UNLANDED (`g9_log[256]` == 1 @`:28`; hg3 64/63; 0 T3 markers) | **WAKE-CHAIN** — T2 unlanded (card §4 row 1) | **NO** |
| 7 | **BK** (brand-knob) | `docs/p3-bkt6a-arm-1.md` §1 (`ca78ba8`, FULL card; supersedes stale `p3-bk-arm-1.md` 521b458/8d96e57) | UNLANDED (`GX_LOGO_BRAND` == 0; alternation still original 6 subjects) | **WAKE-CHAIN** — T3 unlanded (card §4 row 1) | **NO** |
| 8 | **T6a** (mk link-row move) | `docs/p3-bkt6a-arm-1.md` §2 (`ca78ba8`, FULL card; supersedes stale `p3-t6a-arm-1.md` 877ce8e) | UNLANDED (`title:` == 0; 0 INPUT sites; A1–A6 needles count==1) | **WAKE-CHAIN** — BK unlanded (card §4 row 1) | **NO** |
| 9 | **T4-synth** (synth-subset) | `docs/p3-t4synth-arm-1.md` (`69857c5`) | UNLANDED (title surface 0s; no `P3-T4-SYNTH`; T4 stop-1 fires today) | **WAKE-CHAIN** — T2+T3+R-c+BK+T6a all unlanded (card §4: P1–P7 must flip GO). NOT bytes-gated (synth-only; era-art gate 0 held) | **NO** (paper pre-check legal only — see §2.1) |
| 10 | **T4-full** (era-art full look) | `docs/p3-t4-arm-1.md` (`b8ff685`) + `docs/p3-t4-seat-brief-1.md` | UNLANDED (precondition held: title surface 0) | **BYTES** — primary; also **WAKE-CHAIN** (T2/T3/R-c) + **A3-LAW conditional** (H-1: no format field in title source; contested-polarity route fires ONLY if real GVRT fmt==2-CLUT — a3-census owns verdict) | **NO** — needs `Title_eng.prs`/`.gvm` (row A1) + chain |
| 11 | **T5** (on-screen present + blink) | `docs/p3-t5-arm-1.md` (`08a9ab2`) | UNLANDED (no `P3-T4-SYNTH`; no receipt `docs/p3-t4-synth-1.md`; k4 intake == 0) | **WAKE-CHAIN** — T4-synth unlanded (card §4 row 1). **BYTES** — LEG 2 genuine capture (`GX_TITLE_EXIT=171`, N=171) + owner-eyeball era-art acceptance need the same asset; synth LEG 1 (N=121) is bytes-free but still T4-gated | **NO** |
| 12 | **Owner eyeball** (row 10, post-queue review) | **NO card** (morning-pack §8 row 10) | NOT STARTED | **NONE-READY** — post-queue review; needs the T4/T5 renders + the A2 owner footage (post-PRESS-START frame) | **NO** |
| 13 | **Pin bump** (row B, re-pin recipe) | **NO card** (recipe `docs/p3-repin-430-1.md` + census `docs/p3-repin-431-1.md`) | **HELD** — NOT STARTED | **SEAT** — held at `8369a016f` until upstream #432/#433 land-or-die (band-delta-2 HOLD; repin-status-1 HOLD) | **NO** — see §4 |
| 14 | **T4b** (builder-memcheck legs SG-R1/R2/R3/R5) | **NO arm card** — folded into T4-synth (legs per t45-intake §2; presheet `docs/p3-t4b-presheet-1.md`) | UNLANDED | **WAKE-CHAIN** — same gate as T4-synth (T2/T3/R-c/BK/T6a) | **NO** |
| 15 | **T9c** (mode-select, post-chain) | **NO card** (presheet `docs/p3-t9c-presheet-1.md`) | UNLANDED — post-chain, non-title-chain | **NONE-READY** — out of title-chain scope; owner-supply gated (C2–C9) | **NO** |

### 2.1 Paper/owner actions legal at intake (NO seat dispatch)

1. **R-c-prime disposition (the ONE in-flight seat-side action)** — read `docs/p3-multibind-stop-1.md` + `docs/p3-rcprime-card-1.md` + `docs/p3-rc-consolidate-1.md`; disposition the 7-cell sheet-dispute (no blind re-type, no trio edit). First action; no dispatch.
2. **BK / T6a paper re-arm** — read `docs/p3-bkt6a-arm-1.md` (`ca78ba8`, FULL cards); no seat until T3 lands (BK) / BK lands (T6a).
3. **T4-synth paper pre-check (law-free)** — re-grep the T4-synth VERIFY-NOW block (`docs/p3-t4synth-arm-1.md` §5) at HEAD; SG-1 era-cite adjudication already CLEARED (@8369a016f); dispatch gate stays unmet.
4. **T2 / T3 paper re-arm** — re-read `docs/p3-t2-arm-1.md` (stale; wake-cards §2 `b4f8aed` supersedes) + `docs/p3-t3-arm-1.md` (`c84a08b`); no seats.
5. **Owner-action set (A1/A2/A3)** — see §5.

**Verdict: NO seat dispatch is legal at `f261291`.** Chain is parked at R-c-prime/MULTIBIND (SEAT blocker); T2+ is WAKE-CHAIN-gated; T4-full/T5 are BYTES-gated; pin-bump is HELD (#432). No GO fabricated.

---

## 3. Meter quick-table (citing ledger rows by name only — ledger §9/§11 governs)

All rows are ERRATA-7 (`docs/p3-meter-ledger-1.md`) truth/ERRATA/STALE-BY-LANDING rows; intake-greps-govern; never quote STALE-BY-LANDING or ERRATA as live.

| Meter | Live @`f261291` (committed) | Expected-at-landing / target | Status class |
|---|---|---|---|
| hg3_trial_test (`grep -c 'CHECK('` label / truth) | 64 / 63 | post-T3 (TD-FOLD-2 `ee048ac`): **68 label / 67 truth** (+4, single HG3.282 block, anchor :441, needle==1 @:443, PRE-TYPED==1) | TRUTH / STALE-BY-LANDING |
| driver `gx_logo_driver.cpp` (naive / call-site) | 42 / 41 | 42 / 41 — UNMOVED | TRUTH |
| menu `gx_menu_driver.cpp` file-grep (CHECK file-grep) | 8 | post-R-c': **9** | STALE-BY-LANDING (live 8) |
| RB_CANARY_MAX @`gx_menu_driver.cpp:57` | 8 | post-R-c': **12** | STALE-BY-LANDING (live 8) |
| spawn_canary (lines / calls) | 9 lines / 8 calls | post-R-c': **13 lines / 12 calls** (ids 1–12; ids 9–12 = CA-R1..4) | STALE-BY-LANDING (live 9/8) |
| A88C5A36FCE92E31 (chrome-page CHECK) | 0 | post-R-c': **≥1** | STALE-BY-LANDING (live 0) |
| g9_log cap (`hg3_trial_seam.cpp:28-29`) | 256 | post-T3: **512** | STALE-BY-LANDING (live 256) |
| menu preview | 13/13 HEAD (pre-E2) → **14/14** post-E2 (`aad13b8`, leg-count held 13/13) | post-R-c': **19/19** (`== gx_menu R-a+R-b+R-c: 19/19 PASS ==`; 13+4 spawns+1 CHECK) | 14/14 = landed pre-R-c truth (not ERRATA); 19/19 STALE-BY-LANDING; wake-cards' "14/14 post-R-c" arithmetic = ERRATA |
| menu stats post-R-c' (blast §1) | dl_calls=2, verts=40, tris=20 | post-R-c': dl_calls=3, verts=100, tris=50, vtxdesc=3, verify_failures=0 | STALE-BY-LANDING |
| run.sh (script EXIT=0 / printed / legs) | 14 / 15 / 14 | rc=0 same-run gate; 15 printed (hg3_input double-echo) | TRUTH |
| trio-capture pins `c5dbc75d…/18011 B` · `d5ede9bb…/29799 B` · `0da56e92…/12082 B` | grep 4 | STABLE | TRUTH |
| waiver | 93f0e5fa | 93f0e5fa (v8-batch only) | TRUTH |
| gitlink | 8369a016f… | 8369a016f… | TRUTH |
| title suite k4 | 0 (title surface absent) | T4 → 5 (SG-1..SG-5; intake §3) · T4b → 13 · T5 → 14 or 15 (terminal pinned at T5 landing receipt) | EXPECTED, never a receipt |
| T2 FIX rows | hg3 63 (label 64) Δ0; menu 19/19 post-R-c' (not 14/14); title suite 0; zero-pin-move; vectors :118/:395 byte-identical; FIX rows 3/5/7/8/9 before E1 | FIX rows 3/5/7/8/9 before E1 | TRUTH |
| BK rows | fixture/genuine 13/13·13/13; frames 24/24; frames+exit 37/37 (+7 SKIPPED non-sega); settled 25/25 ALL brands; driver 42; menu 19/19; hg3 68/67 (post-T3); RB 12 (post-R-c'); g9_log 512 | bkt6a-hunkretype `1cc22a8` (43 BK rows / 20 spans +7 re-typed at seat; 0.4964 MUST-NOT-FIRE) | TRUTH (rows) + STALE-BY-LANDING (RB 12 / hg3 68/67 / g9_log 512) |

Errata stamps QUEUED for the integrator (not fired — sibling docs untouchable; see wave-errata §3): STATUS/README trigger-landed rows; t3-arm E-3/§6 "5 M" → 3 M trio; supply-ask "6 M" → 3 M trio; meter-ledger §8/§9 menu-preview rows (13/13 → 14/14 post-E2; 14/14-as-ERRATA is scope-conflation); t4synth-arm §4 "R-c landed — RB_CANARY_MAX 12" gate unsatisfied (live 8).

---

## 4. Upstream block (pin HOLD; #432 ANCHOR-THREAT; bump-once-after-land-or-die)

- **Pin `8369a016f` stays HELD.** Do NOT bump. Inherited from p3-433-census-1 (HOLD-STILL-STRONGER) + p3-repin-431-1 (HOLD); band-delta-2 confirms rather than supersedes: 5 commits in band (`da80bba99` #430 1255 files + `18f1dbc14d` #431 321 files + README×2 + LICENSE), net 1329 files +20,672/−19,211, zero renames/deletes, `linked_units.txt`/`splits.txt` byte-identical pin→tip, anchor homes TObject.cpp + render_util.cpp both #430-touched (render_util `set_cull_none` :38→:37), 20/26 overlap files touched, 6 untouched, symbols.txt consumed rows content-identical (line-shift only: `controller_input_state` :46364→:46690), 37/53 linked-input units touched by #430, 15/53 by #431.
- **ANCHOR-THREAT note for #432 merge** (`docs/p3-432-sym-impact-1.md`, 9f662b1): both anchor homes restructured (TObject.cpp loses hand-written sinit + 3 DestructorChain globals; render_util.cpp absorbs render_util_head + RenderUtilData); 26/26 anchor-surface files touched; `-sym on` rebuilds every game-code TU (all 53 era objects re-link with extra `.text` sections after their own code and `__sinit`; 11 units gain compiler-generated sinits; 4 TU merges); anchor slices l7/l8/tobj (TObject.cpp :280/:506/:572/:641) + l7 ru (render_util.cpp :38) both stale at the new head; consumed symbols.txt rows 12/12 clean by name/address; config.yml force_active renames; linked_units.txt drops 4 units; splits.txt re-derives 4 units. **Do NOT bump now** — the re-pin recipe must be extended first (§5 of the sym-impact doc); the 4 anchor sig anchors count=1 at identical lines do NOT hold post-#432.
- **#432 state:** OPEN · MERGEABLE · head `600df0d16cae897c1eaee839504b10a25ce11324` (23 commits, 73 files, +2,107/−2,433) · base `4792e06d5a2878e41f5b0eb36f13f3dbf20128c5` (== upstream tip) · CI match-gate PASS. **#433 state:** OPEN · head `7821aaa2…` (39 commits, 1,129 files, 60/94 anchor-touched, 26-file overlap, 5 conflict files) · supersedes the census's 17 path-dead rows (middleware/ + .c re-home).
- **Bump law (bump-once-after-land-or-die):** bump ONCE to the post-merge tip only after (a) v7/v8 seat batch green at `8369a016f`, AND (b) #432/#433 land-or-die, AND (c) full run.sh at the post-merge tip — never concurrent with the seat lane. Pump stops at §4 STOP-1 Class-R (`controller_stuff`→`update_controller_input` rename + non-lexical body retypes = re-basing pairs NEXT batch, not this bump) ⇒ bump-batch expectation stays "5/6 gens green + pump at stop-1".
- **No local impact:** nothing moves locally; pso-metal builds against the held pin; every band-introduced change lives upstream.
- **Re-check command at wake:** `git ls-tree HEAD external/pso-decomp` (expect `8369a016f…`) + `gh pr view 432 --json state,mergeable,headRefOid` / `gh pr view 433 --json state,mergeable` (expect OPEN/MERGEABLE).

---

## 5. Owner-asks shortlist (inherited from `docs/p3-supply-ask-consol-2.md` — not re-derived)

Ordered by blocking-ness. All asks OPEN/ABSENT unless marked.

1. **A1 — `Title_eng.prs` / `Title_eng.gvm`** (BYTES — TOP) — preferred raw PRS stream bytes verbatim; accepted alt `Title_eng.gvm`, byte-exact decompress-only, GVMH magic @0, ≤ 0x100000. Gates: T4 full-look (landplan §1.1 bytes gate) · T5 LEG 2 genuine capture (`GX_TITLE_EXIT=171`, N=171) · owner-eyeball era-art acceptance (post-queue). 0/12 census. Re-check: `ls host/bringup/local_assets/ | grep -i 'Title_eng'` (expect EMPTY).
2. **A2 — `Title_eng` footage** (owner action; footage, not a file) — one post-PRESS-START frame from EP1-US play footage (±0 anchor); A2 kit landed `8a3795d`, A2-KIT-READY, frame PENDING. Gates: owner-eyeball row 10. Re-check: owner confirms frame landed (out-of-band; no repo command).
3. **A3 — signboard/main-menu footage** (owner action) — a3 discriminator still live: signboard (274,114) magenta-vs-near-black + menu stem (71,335) cream-vs-gray. Re-check: owner confirms (out-of-band).
4. **A4–A6 — R-c trio assets** (`f256_hyouji.prs`, `f256_hyouji_b.gvp`, `b256_mainmenu.gvp`) — OPEN; authenticity-only, NON-blocking.
5. **B1–B9** — OPEN (per consol-2).
6. **C1–C9** — OPEN, post-chain (T9c: `f256_player_tex_eng.prs` C2, `f256_selectgamen_a_eng.prs` C3, `f256_ad_eng.prs` C4, `AdDrawLineTask.prs` C5 (data-class 0x4800), `f512_midashi_eng.prs` C6, `f256_ad_pic_2.prs` C7, `f256_backtext.prs` C8, `f128_ray.prs` C9).
7. **2 NO-ACTION sidecars** — `title_eng.slices.json`, `f256_hyouji.slices.json` (derived by us; do NOT ask).
8. 28 PASS rows (incl. synth pair `title_synth.gvm` + `title_synth.slices.json`, 65606 B, fnv `0xFC1F1EB79CB71A66`, landed `c317ce5`) + 0 DEAD + 0 LANDED.

---

## 6. One-command re-verifies per row (at wake)

| Row | Command |
|---|---|
| HEAD | `git rev-parse HEAD` (expect `f261291…` — drift is docs-only sibling commits; host/ diff EMPTY in that band) |
| gitlink | `git ls-tree HEAD external/pso-decomp` (expect `8369a016f…`) |
| waiver | `git show HEAD:host/bringup/waiver-header.sha256 \| cut -c1-8` (expect `93f0e5fa`) |
| dirt | `git status --porcelain && git diff --cached --name-only` (expect ` M`×3 trio + 6 untracked + 0 staged) |
| R-c engine | `git log -1 --format=%h --grep '^P3-RD-MULTIBIND-1'` (expect `2082ffb`) |
| R-c' NOT seated | `git log -1 --format=%h --grep '^P3-RC-RESEAT-1'` (expect EMPTY) |
| menu 17/19 stop-datum | `git log -1 --format=%s 0d27f31` (expect P3-MULTIBIND-STOP-1) |
| hg3 label/truth | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` (expect 64 label; truth = 63 via call-site grep) |
| driver naive | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` (expect 42) |
| RB_CANARY_MAX | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` (expect `#define RB_CANARY_MAX 8`) |
| CHECK file-grep | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'CHECK('` (expect 8) |
| spawn_canary | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'spawn_canary('` (expect 9) |
| A88C5A36 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'A88C5A36FCE92E31'` (expect 0) |
| g9_log cap | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[256\]'` (expect match) |
| title surface | `git ls-tree HEAD host/gx/dl/ \| grep -i title` (expect EMPTY) + `git grep -n 'GX_TITLE_SYNTHETIC' HEAD -- host/` (expect EMPTY) |
| synth pair | `ls host/bringup/local_assets/ \| grep -i 'title_synth'` (expect 2 files) |
| pin bump | `gh pr view 432 --json state,mergeable` + `gh pr view 433 --json state,mergeable` (expect OPEN/MERGEABLE) |
| T4-synth verify | `git show HEAD:docs/p3-t4synth-arm-1.md \| sed -n '/## 5/,/^## /p'` (re-grep VERIFY-NOW rows; expect title surface 0s, RB 8, gitlink held) |

---

## 7. Discipline + stamp

Zero-build: no make/ninja/run.sh/preview/binary. Committed reads only. Submodule checkout + gitlink untouched. No -A/amend/push/kanban. Sibling docs cited read-only, never staged or touched. The 3 dirty trio files are R-c' payload — NEVER read as source, never staged, never committed by this lane. Disc paths never printed; local_assets path-class only. No staged content left behind. Identity: Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-intake-pack-1.md (1 file).

---

## 8. Lane log (appended at commit time)

**P3-INTAKE-PACK-1 commit-step note (2026-12-02):** this file was staged mid-lane and swept into sibling commit `b0ecfb4` (STATUS errata) and later `cda1128` (T3-ARM errata) — the concurrent sibling lanes race the shared index with plain commits that sweep any staged content; neither sibling commit is mine to amend (no amend law). The committed blob is verified byte-identical to the file this lane authored (138 lines, `diff` clean). This commit lands the honest stamp: content landed; attribution disclosed here and in the commit message. Claims==stat: docs/p3-intake-pack-1.md (1 file).

---

## 9. INTAKE-REFRESH block (P3-INTAKE-REFRESH-1, 2026-12-02)

**HEAD (re-resolved same-turn):** `2c6f58e` (P3-T5DBLRUN-REAUDIT-1-DISCLOSE, 2026-12-02, docs-only). Pack rows were authored at `f261291`; the band f261291..2c6f58e is docs-only sibling commits (host/ committed-tree delta EMPTY; trio + engine files untouched by this lane).

### (1) Queue-state deltas as of now — one re-verify command per row

| Row | Now | Re-verify |
|---|---|---|
| HEAD | `2c6f58e` (2c6f58e) | `git rev-parse HEAD` |
| gitlink `external/pso-decomp` | `8369a016f` — HELD | `git ls-tree HEAD external/pso-decomp` (expect `160000 commit 8369a016f…`) |
| waiver | `93f0e5fa` | `git show HEAD:host/bringup/waiver-header.sha256 \| cut -c1-8` (expect `93f0e5fa`) |
| dirt | 3 M trio (`gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh`) + 6 untracked (`build/bringup`, `build/gxdl`, `build/gxwindow`, `build/input`, `build/vi_branch`, `scratch`) — staged EMPTY | `git status --porcelain && git diff --cached --name-only` (expect ` M`×3 + 6 untracked + 0 staged) |
| engine P3-RD-MULTIBIND-1 | LANDED `2082ffb` | `git log -1 --format=%h --grep '^P3-RD-MULTIBIND-1'` (expect `2082ffb`) |
| R-c' / RC-RESEAT-1 | **STOP — PARTIAL, NOT SEATED** — `579217b` (menu 18/19; sole FAIL CA-R3/CA-11; 24/24 exact readback; 0 MISMATCH; stats green; run.sh rc=0; trio left dirty uncommitted) | `git log -1 --format='%h %s' --grep '^P3-RC-RESEAT-1'` (expect `579217b`) |
| rc2-retype | WANT-side adjudication LANDED `aef5e5e` (LIST-D geometry era-true, STAYS; 7 want rows retyped) | `git log -1 --format=%h --grep '^P3-RC2-RETYPE'` (expect `aef5e5e`) |
| CA-R3 adjudication | **IN FLIGHT — no commit, no doc**: subject grep `^P3-CAR3` / `car3` EMPTY; `docs/p3-car3-adjudicate-1.md` ABSENT (not untracked, not landed) | `git log --oneline --grep='car3'` + `ls docs/p3-car3-adjudicate-1.md` (both EMPTY/ABSENT) — do not fabricate a verdict |
| t2-wakeprep | `1bade09` LANDED (P3-T2-WAKEPREP-1, T2 PARKED, GOAL paste-ready) | `git log -1 --format=%h --grep '^P3-T2-WAKEPREP-1'` (expect `1bade09`) |
| runbook-precheck | `f721b02` LANDED (P3-RUNBOOK-PRECHECK-1 — RUNBOOK-AMEND-1/2 numbered, NEEDS-TYPING before runbook fires; runbook does NOT fire now — RC-RESEAT-1 not a landing) | `git log -1 --format=%h --grep '^P3-RUNBOOK-PRECHECK-1'` (expect `f721b02`) |
| wave5-audit | `743c113` LANDED (P3-WAVE5-AUDIT-1 — SQ1-SQ10 queue queued, fire nothing) | `git log -1 --format=%h --grep '^P3-WAVE5-AUDIT-1'` (expect `743c113`) |
| t5dblrun reaudit | `3aab964` + `7b8f2cc` (APPEND) + `2c6f58e` (DISCLOSE) — landed, verdict NEEDS-STAMP (cites OK; trigger false; gates FAIL; no GO flips) | `git log -1 --format=%h --grep '^P3-T5DBLRUN-REAUDIT-1'` (expect `2c6f58e`) |
| public-status-3 | `49ebf71` LANDED (P3-PUBLIC-STATUS-3, README+STATUS) | `git log -1 --format=%h --grep '^P3-PUBLIC-STATUS-3'` (expect `49ebf71`) |
| t6a arm | `877ce8e` (P3-T6A-ARM-1, OLDER than pack rows — superseded by `ca78ba8` FULL card §2; NOT newer; do not re-read as live) | `git log -1 --format=%h --grep '^P3-T6A-ARM-1'` (expect `877ce8e`) |
| menu CHECK / spawn / RB_CANARY_MAX | live HEAD (committed, pre-R-c' state): 8 / 9 / 8 @:57 — NOT the post-R-c' 19/19-9/12 values (those are EXPECTED-AT-LANDING only) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'CHECK('` (expect 8) · `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'spawn_canary('` (expect 9) · `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` (expect `#define RB_CANARY_MAX 8`) |
| hg3 / driver / g9_log | hg3 label 64 (truth 63); driver 42; g9_log[256] present @`hg3_trial_seam.cpp:28` | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` (expect 64) · `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` (expect 42) · `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[256\]'` (expect match) |
| A88C5A36FCE92E31 | 0 (pre-R-c') | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'A88C5A36FCE92E31'` (expect 0) |
| title surface | EMPTY | `git ls-tree HEAD host/gx/dl/ \| grep -i title` + `git grep -n 'GX_TITLE_SYNTHETIC' HEAD -- host/` (expect EMPTY) |
| synth pair | 2 files present | `ls host/bringup/local_assets/ \| grep -i 'title_synth'` (expect 2) |
| T2 / T3 / BK subjects | EMPTY (T2/T3/BK unlanded) | `git log --oneline --grep='^P3-T2-SEAT-1$'` / `--grep='^P3-T3-SEAT-1$'` / `--grep='^P3-BRANDKNOB-LAND-1'` (expect EMPTY) |
| pin bump | HELD | `gh pr view 432 --json state,mergeable` + `gh pr view 433 --json state,mergeable` (expect OPEN/MERGEABLE) |

### (2) Corrected legal-now column (at `2c6f58e`)

- **Reseat-v2 is the ONLY legal-now seat-side action** — and only as a reseat re-dispatch decision AFTER the car3 adjudication lands/is ruled. CA-R3 adjudication is IN FLIGHT (no commit, no doc); the trio remains dirty-and-disputed. **Nothing else is seat-legal**: T2 PARKED (t2-wakeprep 1bade09 — do NOT dispatch), T3/BK/T6a/T4-synth/T4-full/T5/owner-eyeball/pin-bump all PARKED/HELD per chain. Paper-only legal actions: (a) disposition the 7-cell sheet-dispute (no blind re-type, no trio edit); (b) BK/T6a paper re-arm reads; (c) T4-synth paper pre-check re-grep (gate stays unmet); (d) T2/T3 paper re-arm reads.
- **No seat dispatch is legal at `2c6f58e`.** Chain remains parked at R-c-prime/MULTIBIND (SEAT blocker) + CA-R3 adjudication pending. No GO fabricated.

### (3) Supersede-list — pack rows this block overrides

- §1 baseline HEAD row (`f261291…`) — superseded by `2c6f58e`.
- §1 recent-subjects line — superseded by the refresh block's deltas (f721b02, 743c113, 3aab964..2c6f58e, 1bade09, 49ebf71, 579217b, aef5e5e).
- §2 row 4 R-c-prime legal-now cell — superseded: reseat-v2 pending car3 card; do NOT dispatch R-c' against 2082ffb as before; the 579217b STOP-PARTIAL datum (18/19, CA-R3 only) supersedes the 17/19 stop-datum.
- §2 row 5 T2 legal-now cell — superseded: T2 remains PARKED per 1bade09 (T2 PARKED; GOAL paste-ready; do NOT dispatch).
- §2.1 item 1 — superseded: reseat disposition is now "pending car3 card", not "first action".
- §2.1 verdict line ("NO seat dispatch legal at f261291") — superseded: NO seat dispatch legal at 2c6f58e (same conclusion, updated HEAD).
- §3 meter rows (menu 8 / spawn 9 / RB_CANARY_MAX 8 / hg3 64/63 / driver 42 / A88C5A36 0 / g9_log 256) — superseded by the same-turn re-verify values (unchanged numerically; only the HEAD-relative framing updates).
- §6 re-verify commands — superseded by the refresh-block table (same commands, updated expectations/HEAD).
- Rows 8 (T6a) — `877ce8e` is NOT newer than the pack; it is superseded by `ca78ba8` FULL card §2 — no re-read as live.

### Discipline / stamp

Zero-build: no make/ninja/run.sh/preview/binary. Committed reads only; trio + in-flight sibling docs (p3-car3-adjudicate-1.md, p3-t2-fixprep-1.md, p3-t3-sliceprediff-1.md, p3-postland-anchor-1.md) NEVER read/staged/touched. Explicit-pathspec add+commit of this file only; no -A/amend/push/kanban; submodule gitlink 8369a016f untouched; no staged content left behind. Identity: Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-intake-pack-1.md (1 file).
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-intake-pack-1.md:36 needle "alternation still original 6 subjects" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
