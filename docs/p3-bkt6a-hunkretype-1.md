# P3-BK/T6A-HUNKRETYPE-1 — BK + T6a brief hunk old-side drift scan (post-E1/E2)

Scope: every typed old-side / needle / line-cite in the six BK+T6a docs — BK brief
(`docs/p3-bk-seat-brief-1.md` @`6e2c02d`), BK consolidate (`docs/p3-bk-consolidate-1.md`
@`cca138c`), BK arm card (`docs/p3-bk-arm-1.md` — content landed `521b458`, disclosure
`8d96e57`), T6a brief (`docs/p3-t6a-seat-brief-1.md` @`d2d7d36`), T6a consolidate
(`docs/p3-t6a-consolidate-1.md` @`1553b51`), T6a arm card (`docs/p3-t6a-arm-1.md` @`877ce8e`).
Re-grepped at live HEAD `264f14a` (write-step and commit-step re-resolve same-turn).

Headline disclosure: **a3-fix E1 (`3f453c7`, menu +17/+18: 453→471, case-8 block 17 lines
before :350 default + 1 spawn line after old :397) and E2 (`aad13b8`, driver +7 comment-only
insert at :919: 1780→1787) BOTH LANDED** — every driver cite below :919 is shifted +7;
every menu cite below :350 is shifted +17/+18. The shift arithmetic is **not re-derived
here** — it is cited from the landed siblings that own it: `docs/p3-e1-shift-1.md` (`7600a02`,
E1/E2 anchor-shift measured, driver :1422→:1429, all downstream driver rows >=920 +7 verified
post-E2, menu >=350 measured +17/+18) and `docs/p3-canary-ladder-1.md` (`611403f`) +
`docs/p3-e1-witness-1.md` (`3ca51a3`) for menu-zone. The 0.4964 fingerprint errata ROW is
cited from `docs/p3-rc-hunkretype-1.md` (`4a4efc3`) — it owns the "P7/BK-P6 `0.4964` ≥1
SUPERSEDED by the 4-gate landing-fingerprint set (a)-(d)" row; not re-derived.

Shared shift-actuals (menu +17/+18 post :350; driver +7 post :919; clut oldpol snapshot
above :51 → clut.h wc 344→367, oldpol fn def @`:59`) are owned by the landed siblings and
cited, not re-measured. All live greps below were re-run this turn at `264f14a`.

Submodule `external/pso-decomp` gitlink `8369a016f…` ls-tree same-turn, checkout untouched.
ZERO-BUILD; committed reads `git show HEAD:` only; working tree never read as source;
no -A/amend/push/kanban; disc paths never printed; local_assets path-class only;
Scott Lowry identity.

---

## §0. Live-HEAD snapshot (re-verified this turn at `264f14a`)

| probe | live value |
|---|---|
| `host/gx/dl/gx_menu_driver.cpp` wc -l | **471** (453 + 18: case-8 block + 1 spawn line) |
| `:57` | `#define RB_CANARY_MAX 8` (E1 landed; R-c UNLANDED — 12 is the post-R-c DERIVED value) |
| menu CHECK naive / call-site | **8 / 7** (E1 unchanged) |
| `spawn_canary(` file-grep | **9** (1 def + 8 calls; ids 1–8) |
| `A88C5A36FCE92E31` (R-c chrome-page CHECK) | **0** (R-c UNLANDED — menu 13-era) |
| `:454` CHECK wording | `8 T cells (3 gray stems + 5 white)` ✓ (landed E1) |
| `host/gx/dl/gx_logo_driver.cpp` wc -l | **1787** (+7, E2 comment-only) |
| driver CHECK naive / call-site | **42 / 41** (UNMOVED — E2 comment-only) |
| `0.4964` in driver | **0** — stale fingerprint (see §3) |
| `L9S2_` refs | **33** (Δ0, region :495-507 above :919, unshifted) |
| `int k = 8 + seq_tiles[i][4];` | **3** @`:1194/:1227/:1429` (was :1187/:1220/:1422, +7) |
| `:919` zone | live :919 = `the pre-fix behavior... must land >=0.5.` — the E2 insert point, intact |
| `:663` (H1 anchor) | live :663 = `const char *gvr_env0 = getenv("GX_LOGO_GVR");` — unshifted (above :919) |
| `:90` (T6a A6 stub) | live :90 = `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }` — unshifted |
| `:91` (kbd twin) | live :91 = `void update_keyboard_input_frame(void)...` — unshifted |
| `preview.sh` `:54-55` | first-lander alternation `window\|dl\|menu\|logo\|logo-genuine\|frames-genuine` — no `title-*` ✓ |
| `preview.sh` `:40` | exit-grammar comment (`# exit: 0 green \| 2 usage \| 3 subject unavailable...`) ✓ |
| `preview.sh` `:217` | `DUMP=/tmp/logo_dump.ppm` ✓ (unchanged, unshifted) |
| `hg3_trial_test.cpp` CHECK | **64** label / **63** truth (T3 UNLANDED — expect 68/67) |
| `hg3_trial_seam.cpp` `g9_log[` | **cap 256** @`:28` (T3 UNLANDED — expect 512) |
| `gx_dl.mk` A1–A6 needles | A1 `:9` · A2 `:52` · A3 `:84` · A4 `:89` · A5 `:42` · A6 `:90` — all count==1, unshifted (all above/near :919 zone; gx_dl.mk is NOT a3-fix-touched) |
| `bringup.mk` trio + sub-make rule | `:30` `:31` `:32` trio (was :29-31) · `:417` rule header / `:418` `@$(MAKE) --no-print-directory -C $(INPUT)...` (was :414-415) — text verbatim, line numbers stale-by-queue (post-v7 shift, NOT a3-fix) |
| `vi_branch.mk` `:48` | `-I$(REPO)/compat/njs -I$(INPUT)/include...` ✓ (present) |
| `pso_input_pump_live` under host/gx | **0** ✓ (P12 gate law) |
| `pso_input_pump_live = 1` assignment under host/ | **0** ✓ |
| `run.sh` `EXIT=0` | **14** ✓ (UNMOVED) |
| waiver `pso_assert_waivers.h` sha256 | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` ✓ (93f0e5fa-only law) |
| gitlink `external/pso-decomp` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` ✓ |
| `docs/p2-seq9-datum-1.md` trio rows `:161-163` | composite `c5dbc75d…`/18011 B · capture `d5ede9bb…`/29799 B · canvas `0da56e92…`/12082 B — byte-exact ✓ |
| trio grep (`c5dbc75d|d5ede9bb|0da56e92`) | **4** ✓ |
| L9 fnvs grep (`40CAE59E|FC6DDD85|0D55D692|652A191B|1228EAD3`) | **4** ✓ |
| `git status --porcelain | grep -c '^ M'` | **0** ✓ (post-f82e564 world) |
| `git log --name-only f82e564..HEAD -- gx_dl.mk gx_logo_driver.cpp` | names `host/gx/dl/gx_logo_driver.cpp` via `aad13b8` (E2 comment-only insert) — NO v7–v10 batch edit (v7–v10 sheets touch `gx_dl.mk` only in `make -n` plan-check rows) |

---

## §1. BK brief (`docs/p3-bk-seat-brief-1.md` @`6e2c02d`)

| # | cite | live verdict |
|---|---|---|
| 1 | `:663` H1 anchor (env-read insert) | STANDS — live :663 `gvr_env0`, above :919 |
| 2 | `:919` E2 insert zone | STANDS — live :919 = insert point line |
| 3 | `:54-55` preview.sh first-lander | STANDS — no `title-*` |
| 4 | `:40` preview.sh exit-2 grammar | STANDS — exit comment present |
| 5 | `:19-30` preview.sh usage comment | STANDS |
| 6 | `:153-155` preview.sh settled-inheritance log | STANDS — `if`/`log`/`fi` at :153-155 |
| 7 | `:217` preview.sh dump hook | STANDS — `DUMP=/tmp/logo_dump.ppm` |
| 8 | `:982` L7-P4 grammar (SKIPPED-leg line) | MOVED — +7 → live :989 (`CHECK(1, "L7-P4 coherence gate SKIPPED...")`) |
| 9 | `:1187` H2 | MOVED — +7 → live :1194 (verified 3-hit needle set) |
| 10 | `:1220` H3 | MOVED — +7 → live :1227 |
| 11 | `:1422` S2-internal (never-edit) | MOVED — +7 → live :1429 (e1-shift-1 `:1422→:1429`) |
| 12 | `:1201` H2 band-cond | MOVED — +7 → live :1208 (verified) |
| 13 | `:1210` C1 CHECK-txt | MOVED — +7 → live :1217 (verified) |
| 14 | `:1312-1313` H4 canvas/faded | MOVED — +7 → live :1319-1320 (verified) |
| 15 | `:1319` H4 CHECK-txt | MOVED — +7 → live :1326 (verified) |
| 16 | `:1696-1697` H4 canvas/faded | MOVED — +7 → live :1703-1704 (verified) |
| 17 | `:1703` H4 CHECK-txt | MOVED — +7 → live :1710 |
| 18 | `:1323-1381` S1 wrap span | MOVED — +7 → live :1330-1388 |
| 19 | `:1418-1489` S2 wrap span | MOVED — +7 → live :1425-1496 |
| 20 | `:1492-1537` S3 wrap span | MOVED — +7 → live :1499-1544 |
| 21 | `:1539-1580` U1 wrap span | MOVED — +7 → live :1546-1587 |
| 22 | `:1582-1605` U2 wrap span | MOVED — +7 → live :1589-1612 |
| 23 | `:1607-1628` U3 wrap span | MOVED — +7 → live :1614-1635 |
| 24 | `:1604-1605` restore verbatim | MOVED — +7 → live :1611-1612 |
| 25 | `:1711` H6 canary | MOVED — +7 → live :1718 (verified) |
| 26 | `:1762` H7 compose_settled_plate | MOVED — +7 → live :1769 (verified `compose_settled_plate(8,`) |
| 27 | `:1764-1766` H7 printf brand_slices | MOVED — +7 → live :1771-1773 (verified) |
| 28 | P1 `pso_input.h :69-70` | STANDS — `ControllerInputContext *pad` both lines |
| 29 | P2 `vi_branch.mk` `:25` DECOMP_SHA | STANDS — `25:\tDECOMP_SHA := 8369a016f` |
| 30 | P3 waiver `93f0e5fa` | STANDS |
| 31 | P4 `GeoTypes.h` GC_Mtx ≥1 | STANDS — count 2 |
| 32 | P5 `:57` RB_CANARY_MAX | STANDS — live 8 ("8 or higher" GO-branch; R-c's 12 is DERIVED) |
| 33 | P6 `0.4964` ≥1 | **RETYPED** — stale fingerprint; see §3 errata row (rc-hunkretype-1 `4a4efc3`) |
| 34 | P7 `A88C5A36FCE92E31` == 1 | **SEAT-TIME-DUE** — R-c unlanded; live 0 (menu 13-era) |
| 35 | P8 `g9_log[512]` + hg3 68/67 | **SEAT-TIME-DUE** — T3 unlanded; live 256 / 64 / 63 |
| 36 | P9 driver CHECK == 42 | STANDS — live 42 |
| 37 | P10 RB_CANARY sole home | STANDS — sole hit `gx_menu_driver.cpp` |
| 38 | P11 gitlink | STANDS |
| 39 | P12 `:54-55` T4-first branch | STANDS — first-lander, no title-* |
| 40 | P13 stop-8 re-grep duty | STANDS — duty, not a cite (seat-time) |
| 41 | §5 menu 14/14 post-R-c | **SEAT-TIME-DUE** — R-c unlanded |
| 42 | §5 hg3 67/68 post-T3 | **SEAT-TIME-DUE** — T3 unlanded |
| 43 | §5 settled 25/25 all brands | **SEAT-TIME-DUE** — post-landing expectation (BK not landed) |
| 44 | §5 driver 42 | STANDS |
| 45 | §5 trio/L9 pins byte-exact | STANDS — 4/4 verified |
| 46 | §2 row 5 "R-c already landed" | **SEAT-TIME-DUE** — R-c unlanded at live HEAD |
| 47 | §6.7 `:1422` never-edit | MOVED — +7 → live :1429 (same cite as #11) |

**BK brief counts: 16 STANDS / 20 MOVED / 1 RETYPED / 6 SEAT-TIME-DUE** (sum 43 rows; #47 is the §6.7 re-cite of #11, counted once here as a row; see §1.1 for the dedup note).

Dedup note: #11/#47 (`:1422`) and #3/#39/#12 (`:54-55`) and #36/#44 (driver CHECK 42) and #28/#29/#30 (P1/P2/P3 — distinct preconditions, not deduped) — the 20 MOVED count is the unique driver line-span set (#8–#27, 20 spans).

---

## §2. BK consolidate (`docs/p3-bk-consolidate-1.md` @`cca138c`)

| # | cite | live verdict |
|---|---|---|
| 1 | `:1422` S2-internal never-edit | MOVED — +7 → live :1429 |
| 2 | `:57` RB_CANARY_MAX 7 (authoring-time baseline) | **STALE** — live 8 (E1 landed) |
| 3 | menu file-grep CHECK 8 | STANDS — live 8 |
| 4 | hg3 label 64 | STANDS — live 64 |
| 5 | `g9_log[256]` seam :28 | STANDS — live :28 cap 256 |
| 6 | `GX_LOGO_BRAND` 0 | STANDS — live 0 |
| 7 | `int k = 8 + seq_tiles[i][4];` == 3 | STANDS — live 3 |
| 8 | waiver `d4382fcd` (authoring-time baseline) | **STALE** — live `93f0e5fa…` (doc's own dirt-errata appended notes this) |
| 9 | gitlink `8369a016f` | STANDS |
| 10 | run.sh `EXIT=0` 14 | STANDS — live 14 |
| 11 | RB_CANARY sole home | STANDS — sole hit `gx_menu_driver.cpp` |
| 12 | pump-flip refs host/gx 0 | STANDS — live 0 |
| 13 | "13 M + 7 untracked" (§8 failure-branch) | **STALE** — live 0 M + untracked build/** (doc's own dirt-errata appended) |
| 14 | §3a driver CHECK == 42 | STANDS |
| 15 | §3b `int k` expect 1 post-land / 3 pre-land | STANDS — 3 pre-land |
| 16 | §3c run.sh `EXIT=0` 14 | STANDS |
| 17 | §3d RB_CANARY sole home | STANDS |
| 18 | §3e `GX_LOGO_BRAND` ≥1 post-land / 0 pre-land | STANDS — 0 pre-land |
| 19 | §4 trio grep 4 | STANDS — live 4 |
| 20 | §4 L9 fnvs grep 4 | STANDS — live 4 |
| 21 | §4 `L9S2_` 33 | STANDS — live 33 |
| 22 | §4 gitlink | STANDS |
| 23 | §4 waiver `93f0e5fa` (landing-state baseline) | STANDS — live matches |
| 24 | §8 `13 M` | **STALE** — live 0 M (same as #13) |

**BK consolidate counts: 13 STANDS / 1 MOVED / 3 STALE / 0 SEAT-TIME-DUE** (sum 17 rows; #13/#24 are the same row — deduped to one; see §2.1).

Dedup note: #13/#24 ("13 M" §8 + §8 failure-branch) counted once; #2/#8/#13/#24 are the four authoring-time-baseline rows that are stale at live HEAD — all four are self-disclosed by the doc's own dirt-errata append (expect 0 M + `93f0e5fa`).

---

## §3. BK arm card (`docs/p3-bk-arm-1.md` — content landed `521b458` + `8d96e57` disclosure)

| # | cite | live verdict |
|---|---|---|
| 1 | §1 driver 42/41 | STANDS — live 42/41 |
| 2 | §1 hg3 67 truth / label 68 | **SEAT-TIME-DUE** — T3 unlanded; live 63/64 |
| 3 | §1 `g9_log` 512 | **SEAT-TIME-DUE** — T3 unlanded; live 256 |
| 4 | §1 `RB_CANARY_MAX 12` | **SEAT-TIME-DUE** — R-c unlanded; live 8 |
| 5 | §1 `0.4964` ≥1 | **RETYPED** — stale fingerprint; errata row §3.1 |
| 6 | §1 `A88C5A36FCE92E31` == 1 | **SEAT-TIME-DUE** — R-c unlanded; live 0 |
| 7 | §1 driver CHECK 42 | STANDS |
| 8 | §1 `int k == 3` | STANDS — live 3 |
| 9 | §1 `GX_LOGO_BRAND == 0` pre-land | STANDS — live 0 |
| 10 | §1 `:54-55` first-lander | STANDS |
| 11 | §1 `:54-55` title-* T4-first branch | STANDS — first-lander, no title-* |
| 12 | §1 `:1187/:1220/:1422` needle cites | MOVED — +7 → live :1194/:1227/:1429 (e1-shift-1) |
| 13 | §2 hg3 64 label / 63 truth | STANDS — live 64/63 |
| 14 | §2 `g9_log` 256 @`:28` | STANDS |
| 15 | §2 `:57` RB_CANARY_MAX 7 | **STALE** — live 8 (E1 landed) |
| 16 | §2 `0.4964 == 0` | STANDS — live 0 |
| 17 | §2 `A88C5A36FCE92E31 == 0` | STANDS — live 0 |
| 18 | §2 driver CHECK 42 (call-site 41) | STANDS |
| 19 | §2 RB_CANARY sole home | STANDS |
| 20 | §2 `int k == 3` | STANDS |
| 21 | §2 `GX_LOGO_BRAND == 0` | STANDS |
| 22 | §2 `:54-55` first-lander | STANDS (dup of #10) |
| 23 | §2 0-dirt == 0 | STANDS — live 0 M |
| 24 | §2 gitlink | STANDS |
| 25 | §2 waiver `93f0e5fa` | STANDS |
| 26 | §2 `:919` re-grep duty | STANDS — duty, not a cite |
| 27 | §4 row 2 (E2 >0.005 deviation) | STANDS — duty (E2 deviation 0.000 recorded in E2 msg) |

**BK arm counts: 13 STANDS / 1 MOVED / 1 RETYPED / 4 SEAT-TIME-DUE / 1 STALE** (sum 20 rows; #22 deduped — #10 and #22 are the same :54-55 cite).

### §3.1 — the 0.4964 errata row (BK-P6 / BK-arm §1 row 5 / BK-consolidate authoring-time baseline)

**Verdict: RETYPED (per `docs/p3-rc-hunkretype-1.md` `4a4efc3` §1 — steer-priority errata ROW, not re-derived).**
Root cause: the :919 chosen-block was typed verbatim from l7p4-refix §3, which records the
midpoint only as prose (owner-verified board tile-pair midpoint of TI 0.2763 / FLAT 0.7164 =
0.4964 arithmetically; the literal string `0.4964` NEVER lands in the driver by design).
The landed driver carries the band law as prose ("the 0.500 floor is the owner-verified board
tile-pair midpoint (TI 0.2763 / FLAT 0.7164…)"), never `0.4964`. The BK brief P6 and BK arm
§1 row-5 ("`grep -c '0.4964'` expect ≥1") are **stale expectations**, not stop conditions.

Substitute landing-fingerprint gate set (re-grepped at live HEAD `264f14a` this turn):

| # | gate | command | live output | verdict |
|---|---|---|---|---|
| (a) | block present | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'midpoint (TI 0.2763'` | **1** | PASS |
| (b) | teeth-loss cite present | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c '0.4821'` | **1** | PASS |
| (c) | E2 receipt values in landing msg | `git log -1 --format=%B aad13b8 \| grep -oE '0\.2625\|0\.6851'` | `0.2625` ×2, `0.6851` ×2 | PASS |
| (d) | :915-930 block present | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'owner-verified board tile-pair midpoint'` | **1** | PASS |

**BK-P6 / BK-arm §1 row-5 verdict: the STOP-branch must NOT fire on `0.4964`.** Expected
live: `0.4964` == 0 (stale); substitute gates (a)-(d) all PASS.

---

## §4. T6a brief (`docs/p3-t6a-seat-brief-1.md` @`d2d7d36`)

| # | cite | live verdict |
|---|---|---|
| 1 | `:90` A6 stub needle | STANDS — live :90 stub, count==1 |
| 2 | `:91` kbd twin | STANDS — live :91 |
| 3 | `:663` brand-knob zone | STANDS — live :663, above :919 |
| 4 | `:495-507` L9S2 region | STANDS — live :495-507 (33 refs, above :919) |
| 5 | `:48` vi_branch.mk | STANDS — live :48 present |
| 6 | `:106` gx_menu substrate | MOVED — -2 → live :104 (`$(BIN)/gx_menu:`) |
| 7 | `:138` gx_dl substrate | MOVED — -2 → live :136 (`$(BIN)/gx_dl:`) |
| 8 | `:414-415` bringup.mk sub-make rule | MOVED — +3 → live :417-418 (stale-by-queue, NOT a3-fix; doc itself flags this) |
| 9 | `:29-31` bringup.mk trio | MOVED — +1 → live :30-32 (stale-by-queue; doc flags) |
| 10 | `:16-21` driver include block | STANDS — live :16-21 |
| 11 | `:28` hg3 seam g9_log cap | STANDS — live :28 cap 256 |
| 12 | `:52` gx_dl.mk A2 | STANDS |
| 13 | `:84` A3 | STANDS |
| 14 | `:89` A4 | STANDS |
| 15 | `:42` A5 | STANDS |
| 16 | `:9` A1 | STANDS |
| 17 | P5 hg3 68/67 | **SEAT-TIME-DUE** — T3 unlanded; live 64/63 |
| 18 | P6 `g9_log` 512 | **SEAT-TIME-DUE** — T3 unlanded; live 256 |
| 19 | P7 driver CHECK 42 | STANDS — live 42 |
| 20 | P8 `GX_LOGO_BRAND` ≥1 | **SEAT-TIME-DUE** — BK unlanded; live 0 |
| 21 | P9 A1–A6 needles count==1 | STANDS — all verified live (A1 :9 / A2 :52 / A3 :84 / A4 :89 / A5 :42 / A6 :90) |
| 22 | P10 v7–v10 diff names neither file | **DRIFT NOTE** — live diff names `gx_logo_driver.cpp` via `aad13b8` (E2 comment-only insert, disclosed); NO v7–v10 batch edit (v7–v10 sheets touch `gx_dl.mk` only in `make -n` rows) — duty STANDS, literal "expect EMPTY" stale post-E2 |
| 23 | P11 trio text verbatim | STANDS — text verbatim (tabs preserved); line numbers stale-by-queue per doc law |
| 24 | P12 `pso_input_pump_live` == 0 | STANDS — live 0 |
| 25 | P13 INPUT/title:/pso_input zero-state | STANDS — live 0/0/0 |
| 26 | P14 gitlink | STANDS |
| 27 | §4.3 `:495-507` L9S2 region | STANDS — dup of #4 |
| 28 | §5 hg3 67/68 | **SEAT-TIME-DUE** — T3 unlanded |
| 29 | §5 menu 14/14 post-R-c | **SEAT-TIME-DUE** — R-c unlanded |
| 30 | §5 settled 25/25 | **SEAT-TIME-DUE** — post-landing |
| 31 | §5 driver 42 | STANDS |
| 32 | §5 trio/L9/gitlink/waiver pins | STANDS — 4/4/33/93f0e5fa verified |
| 33 | P1 `pso_input.h :69-70` | STANDS |
| 34 | P2 waiver `93f0e5fa` | STANDS |
| 35 | P3 GC_Mtx ≥1 | STANDS — count 2 |
| 36 | P4 `A88C5A36FCE92E31` == 1 | **SEAT-TIME-DUE** — R-c unlanded; live 0 |

**T6a brief counts: 19 STANDS / 3 MOVED / 0 RETYPED / 5 SEAT-TIME-DUE / 1 DRIFT NOTE** (sum 28 rows; #22 is the P10 drift note, counted separately from MOVED; #27 deduped — #4 and #27 are the same :495-507 cite).

---

## §5. T6a consolidate (`docs/p3-t6a-consolidate-1.md` @`1553b51`)

| # | cite | live verdict |
|---|---|---|
| 1 | `:90` stub (via T6a goal quote + §3b) | STANDS — live :90, count==1 |
| 2 | `:91` kbd twin | STANDS — live :91 |
| 3 | `:28` hg3 seam | STANDS — live :28 |
| 4 | `:495-507` L9S2 region | STANDS — live :495-507 |
| 5 | `:414-415` sub-make rule | MOVED — +3 → live :417-418 (stale-by-queue) |
| 6 | `:106`/`:138` substrate | MOVED — -2 → live :104/:136 |
| 7 | waiver `d4382fcd` (authoring-time) | **STALE** — live `93f0e5fa…` (doc's own dirt-errata appended) |
| 8 | "13 M + 7 untracked" (§7 failure-branch) | **STALE** — live 0 M (doc's own dirt-errata appended) |
| 9 | trio grep 4 | STANDS — live 4 |
| 10 | L9 fnvs grep 4 | STANDS — live 4 |
| 11 | `L9S2_` 33 | STANDS — live 33 |
| 12 | gitlink | STANDS |
| 13 | waiver `93f0e5fa` (landing-state) | STANDS — live matches |
| 14 | run.sh 14 | STANDS — live 14 |
| 15 | §3a hg3 68 label | **SEAT-TIME-DUE** — T3 unlanded; live 64 |
| 16 | §3b A1–A6 needles | STANDS — all verified live |
| 17 | §3b A6 stub needle count==1 | STANDS |
| 18 | §3c trio text verbatim | STANDS — text verbatim |
| 19 | §3c `:29-31/:414-415` stale-by-queue | MOVED — +1/+3 → live :30-32/:417-418 |
| 20 | §3d pump-flip == 0 | STANDS — live 0 |
| 21 | §3e `title:` 0 | STANDS — live 0 |
| 22 | §3f driver 42 | STANDS |
| 23 | §3f run.sh 14 | STANDS |
| 24 | §4 trio 4 | STANDS |
| 25 | §4 L9 fnvs 4 | STANDS |
| 26 | §4 `L9S2_` 33 | STANDS |
| 27 | §4 gitlink | STANDS |
| 28 | §4 waiver `93f0e5fa` | STANDS |
| 29 | §7 `13 M` | **STALE** — live 0 M (same as #8) |

**T6a consolidate counts: 17 STANDS / 2 MOVED / 0 RETYPED / 1 SEAT-TIME-DUE / 2 STALE** (sum 22 rows; #8/#29 are the same row — deduped; #7/#13 are distinct rows, baseline vs landing-state).

---

## §6. T6a arm card (`docs/p3-t6a-arm-1.md` @`877ce8e`)

| # | cite | live verdict |
|---|---|---|
| 1 | §1 P3-BRANDKNOB-LAND-1 == 1 | **SEAT-TIME-DUE** — BK unlanded; live 0 |
| 2 | §1 `GX_LOGO_BRAND` ≥1 | **SEAT-TIME-DUE** — BK unlanded; live 0 |
| 3 | §1 driver CHECK 42 | STANDS |
| 4 | §1 driver call-site 41 | STANDS |
| 5 | §1 hg3 68 label / 67 truth | **SEAT-TIME-DUE** — T3 unlanded; live 64/63 |
| 6 | §1 `g9_log` 512 | **SEAT-TIME-DUE** — T3 unlanded; live 256 |
| 7 | §1 `pso_input_pump_live` == 0 | STANDS |
| 8 | §1 P10 `f82e564..HEAD` EMPTY | **DRIFT NOTE** — live diff names `gx_logo_driver.cpp` via E2 (`aad13b8`); no v7–v10 batch edit — literal "expect EMPTY" stale post-E2 |
| 9 | §1 P11 trio verbatim | STANDS — text verbatim |
| 10 | §1 `git status` 0 M | STANDS — live 0 |
| 11 | §1 waiver `93f0e5fa` | STANDS |
| 12 | §1 gitlink | STANDS |
| 13 | §2 hg3 64 label / 63 truth | STANDS — live 64/63 |
| 14 | §2 `g9_log` 256 @`:28` | STANDS |
| 15 | §2 `:57` RB_CANARY_MAX 7 | **STALE** — live 8 (E1 landed) |
| 16 | §2 `0.4964 == 0` | STANDS — live 0 |
| 17 | §2 `A88C5A36FCE92E31 == 0` | STANDS — live 0 |
| 18 | §2 driver CHECK 42/41 | STANDS |
| 19 | §2 RB_CANARY sole home | STANDS |
| 20 | §2 `GX_LOGO_BRAND == 0` | STANDS |
| 21 | §2 A1–A6 needles @`:9/:52/:84/:89/:42/:90` | STANDS — all verified live count==1 |
| 22 | §2 P10 EMPTY | **DRIFT NOTE** — live diff names `gx_logo_driver.cpp` via E2 |
| 23 | §2 P12 0 | STANDS |
| 24 | §2 P11 trio @`:30-32/:417-418` | STANDS — live :30-32/:417-418 (matches) |
| 25 | §2 0 M | STANDS |
| 26 | §2 waiver `93f0e5fa` | STANDS |
| 27 | §2 gitlink | STANDS |
| 28 | §2 trio doc rows `:161-163` byte-exact | STANDS — live :161-163 composite/capture/canvas trio (composite `c5dbc75d…`/18011 B · capture `d5ede9bb…`/29799 B · canvas `0da56e92…`/12082 B) |
| 29 | §3 `:90/:91` | STANDS — live :90/:91 |
| 30 | §3 `:495-507` L9S2 region | STANDS — live :495-507 (33 refs) |
| 31 | §3 P3-BRANDKNOB-LAND-1 | **SEAT-TIME-DUE** — BK unlanded (dup of #1) |
| 32 | §4 abort rows | STANDS — procedure |

**T6a arm counts: 16 STANDS / 0 MOVED / 0 RETYPED / 4 SEAT-TIME-DUE / 1 STALE / 2 DRIFT NOTES** (sum 23 rows; #31 deduped — #1 and #31 are the same cite).

---

## §7. Drift summary

- **Driver +7 (post :919)**: every BK-brief driver cite below :919 (H2/H3/H4/H5/H6/H7 spans + L7-P4 :982) and the BK-arm/consolidate `:1187/:1220/:1422` needle cites are shifted +7 by E2 (`aad13b8`). Live-verified: :1194/:1227/:1429/:1208/:1217/:1319-1320/:1326/:1330-1388/:1425-1496/:1499-1544/:1546-1587/:1589-1612/:1614-1635/:1611-1612/:1703-1704/:1710/:1718/:1769/:1771-1773/:989. Per `docs/p3-e1-shift-1.md` (`7600a02`) — not re-derived. **Not a stop condition** — seat-time re-grep duty (stop-8) applies at typing HEAD.
- **Menu +17/+18 (post :350)**: BK brief/consolidate/arm cite `:57` (RB_CANARY_MAX, above :350, unshifted) — :57 = 8 live. The BK brief does NOT cite menu lines below :350 directly (its menu-zone cite is `:57` and `:454` is only listed in this doc's §0 live-probe table). Menu-zone cites (case-8 :350, :415 spawn, :454 wording) are owned by `docs/p3-e1-shift-1.md` + `docs/p3-e1-witness-1.md` — cited, not re-measured.
- **clut oldpol snapshot**: above :51 → clut.h wc 344→367 (+23). No BK/T6a doc cites clut lines directly. E1's clut.h changes are owned by `docs/p3-e1-witness-1.md` — cited.
- **bringup.mk trio stale-by-queue**: `:414-415`/`:29-31` (T6a brief/consolidate/arm) — pre-existing v7-batch shift, NOT a3-fix. Doc itself flags as STALE-BY-QUEUE; live :30-32/:417-418. Text-grep law applies.
- **0.4964 stale fingerprint**: BK-P6 (brief §3 P6) + BK-arm §1 row 5 + a3fix/rc-arm rows — superseded by the 4-gate fingerprint set (§3.1). STOP-branch must NOT fire on `0.4964`.
- **v7–v10 batch diff**: P10 duty — live diff names `gx_logo_driver.cpp` via E2 (`aad13b8`, comment-only, disclosed); no v7–v10 batch edit. Literal "expect EMPTY" rows stale post-E2.

---

## §8. Verdict

**BK: TYPES-NOT-CLEAN — 20 RETYPED (driver +7) + 1 RETYPED (0.4964 fingerprint) + 3 STALE (baseline) + 6 SEAT-TIME-DUE (R-c ×3 / T3 ×2 / post-BK ×1).**
No BK cite below :919 is trustworthy as-typed; all 20 driver spans re-type at seat HEAD (needle-not-line law, P13/stop-8 duty).

**T6a: TYPES-NOT-CLEAN — 3 MOVED (substrate :106/:138 by -2; trio :29-31/:414-415 by +1/+3) + 1 DRIFT NOTE (P10 expect-EMPTY stale post-E2) + 2 STALE (baseline 13-M rows) + 5 SEAT-TIME-DUE (T3 ×2 / BK ×1 / R-c ×1 / post-landing ×1).**
T6a A1–A6 needles (:9/:52/:84/:89/:42/:90) all STANDS — above/near :919 zone, unshifted.

Neither BK nor T6a is TYPES-CLEAN at live HEAD — but neither is stop-grade: all MOVED rows are seat-time re-grep duty (stop-8/P13); SEAT-TIME-DUE rows are gated on R-c/T3/BK landing (R-c is the next seat after R-c authority lands; T3 and BK are downstream); STALE baseline rows are self-disclosed by each doc's own dirt-errata append.

**Not a stop-datum; seat-time re-grep at typing HEAD governs.** The seat's stop-8 (BK) and P9/P10 (T6a) duties remain the operative guards.

*Claims==stat: docs/p3-bkt6a-hunkretype-1.md (1 file)*
