# P3-ARM-CARDS-RECONCILE-1 — pre-inked arm-card chain reconciliation (docs only, ZERO-BUILD)

Zero-build; docs-only; committed reads via `git show HEAD:` only; working tree never read as source (sibling in-flight host/ hunks never read/staged/committed); submodule `external/pso-decomp` gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` HELD, checkout untouched; disc paths never printed; local_assets path-class only; no -A/amend/push/kanban/builds; Scott Lowry identity.

**Live HEAD (re-resolved same-turn at write AND commit step): `b34052a`** (P3-T45-SWEEP2-1, docs-only). HEAD moved from `3ca51a3` mid-lane (docs-only sibling commits `58816c2`/`bba9fee`/`4a4efc3`/`b34052a`; host/ diff EMPTY). The §0 snapshot was re-grepped at `3ca51a3`; E1/E2-era meter actuals are DEFERRED to the three landed authorities — `docs/p3-canary-ladder-1.md` (`611403f`), `docs/p3-rc-t2-arm-refresh-1.md` (`4464d77`), `docs/p3-rc-hunkretype-1.md` (`4a4efc3`) — cited, not re-grepped, per integrator steer.

**Headline:** 12 cards audited — all 12 now committed at HEAD (rc/t2/t3/bk/t6a/t6b/t7/t8/t9a/t4/t5 at their landings; t9a-arm landed `7ceddd4`; t9b-arm landed `bba9fee` — the untracked on-disk copy was committed mid-lane). a3-fix arm card (`4917411`, exempt) NOT audited. **E1 landed `3f453c7` (RB_CANARY_MAX 7→8, case-8 present, spawn_canary 8→9, menu 453→471); E2 landed `aad13b8` (driver comment-only insert at :919, 1780→1787, TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005)** — the task anticipated E2 pending; it landed mid-lane. R-c / T2 / T3 / BK / T6a / T4 / T5 / T6b / T7 / T8a/b/c / T9a / T9b are ALL UNLANDED at `b34052a`.

## §0 — Live-HEAD snapshot (re-grepped at `3ca51a3`; values cited from canary-ladder `611403f` / rc-t2-arm-refresh-1 `4464d77` / rc-hunkretype-1 `4a4efc3` per integrator steer — NOT re-grepped at `b34052a`)

| absolute | live value | card expectation |
|---|---|---|
| menu `:57` `RB_CANARY_MAX` | **8** (`#define RB_CANARY_MAX 8`, bands 1-5 R-a / 6-7 R-b / 8 CA-A3-2) | rc-arm §1 = 8 ✓; t2/t3/t6a/t6b/t7/t4 §2 stale (cite 7) |
| menu `CHECK(` naive / call-site | **8 / 7** (13/13 legs) | rc-arm §2 = 8 ✓; t2-arm §1 = 9 post-R-c ✓ (expects 8 pre) |
| menu `spawn_canary(` | **9** (1 def + 8 calls) | rc-arm §4 row 3 = 9 ✓; t7-arm §2 stale (cite 8) |
| menu `wc -l` | **471** (+18: case-8 block +1 spawn line; :350-397 shift +17, ≥398 shift +18) | canary-ladder 471 ✓ |
| menu `A88C5A36FCE92E31` | **0** (R-c unlanded) | rc-arm §4 row 3 = 0 ✓; t2-arm §1 = ≥1 at R-c ✓ |
| menu `:454` wording | `R-b ±0 readback: 11/11 exact — 8 T cells (3 gray stems + 5 white)` | post-E1 ✓ (was :436 pre-E1) |
| driver `CHECK(` naive / call-site | **42 / 41** | UNMOVED (E2 comment-only) ✓ |
| driver `wc -l` | **1787** (+7 at :919) | a3fix-absolutes C5 ✓ |
| driver `0.2625` / `0.6851` | **1 / 1** (comment block) | E2 baseline ✓ |
| driver `0.4964` | **0** — never existed in any committed driver (see §8.1) | BROKEN gate family |
| hg3 `CHECK(` label / truth | **64 / 63** (T3 unlanded) | t3/t4/bk/t6a/t6b/t8 all cite 64/63 ✓ |
| g9_log cap | **256** @`hg3_trial_seam.cpp:28` | T3-unlanded marker ✓ |
| `GX_LOGO_BRAND` in preview.sh | **0** (BK unlanded) | t6a-arm §1 = ≥1 at BK ✓ |
| `GX_TITLE_SYNTHETIC` / `title:` / `gx_title_driver.cpp` | **0 / 0 / absent** (T4 unlanded) | t4-arm §1 = 0 ✓; t5-arm §1 = ≥2 at T4 ✓ |
| `pso_input_pump_live` in `host/gx` | **0** | t6a/t6b/t9a/t9b ✓ |
| waiver `host/bringup/waiver-header.sha256` | **93f0e5fa…** (full `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`) | all cards ✓ |
| gitlink `external/pso-decomp` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | all cards ✓ |
| `git status --porcelain | grep -c '^ M'` | **0** (live seat's E2 hunk committed at `aad13b8`) | rc-arm/t2/t4/t5 §2 = 0 ✓; committed t9b-arm §2 = 0 ✓ (stale untracked copy cited 1 M — superseded by `bba9fee`) |

## §1 — Trigger-agreement table (each card's landing-subject grep vs the preceding rung's brief/checklist §7 grammar)

| card | trigger grep (as written) | brief §7/§8/commit-spec grammar (verified at HEAD) | verdict |
|---|---|---|---|
| rc-arm `10ee3ac` | `git log -1 --format=%s \| grep -c 'A3FIX'` (§1 row 2) | `P3-A3FIX-E1`/`P3-A3FIX-E2` (fe104dc §7, `:173-175`) | AGREE — token substring match; design is log-1-only (see §8.3) |
| t2-arm `25ed29d` | `git log -1 --format=%s \| grep -c 'RC-RESEAT'` (§1 row 2) | `P3-RC-RESEAT-1` (rc-seat-brief `6c4dbda` §7, `:137`) | AGREE — subject-only grep; fallback pattern BROKEN (see §8.2) |
| t3-arm `2e7eae8` | `git log -1 --format=%s \| grep -c 'P3-T2-SEAT'` (§1 row 2) | `P3-T2-SEAT-1` (t2-seat-brief `49c7d30` §7, `:84`) | AGREE — substring match |
| bk-arm `521b458`+`8d96e57` | `git log --format=%s \| grep -m1 -E '^P3-T3-SEAT-1 '` (§1 row 2) | `P3-T3-SEAT-1` (t3-seat-brief `e8a591a` §8, `:143`) | AGREE — anchor-with-space prefix, matches `P3-T3-SEAT-1 (build seat…` |
| t6a-arm `877ce8e` | `git log -1 --format=%s \| grep -c 'P3-BRANDKNOB-LAND-1'` (§1 row 2) | `P3-BRANDKNOB-LAND-1` (bk-seat-brief `6e2c02d` §7, `:136`) | AGREE |
| t6b-arm `215d524`+`281f4a5` | `git log -1 --format=%s \| grep -c 'P3-T6A-LAND'` (§1 row 2) | `P3-T6A-LAND-1` (t6a-seat-brief `d2d7d36` §7, `:135`) | AGREE — substring |
| t7-arm `521b458` (swept) | `git log -1 --format=%s \| grep -c 'P3-T6B-LAND-1'` (§1 row 2) | `P3-T6B-LAND-1` (t6b-seat-brief `5c9f4db`, `:43`) | AGREE |
| t8-arm `215d524` (swept) | `git log -1 --format=%s \| grep -c 'P3-T7-LAND-1'` (§1 row 2) | `P3-T7-LAND-1` (t7-seat-brief `e13b9ca`/`e5adf7e`, `:40`) | AGREE |
| t9a-arm `7ceddd4` | `git log -1 --format=%s \| grep -c 'P3-T8C-LAND'` + fallback `git log --oneline -30 \| grep -m1 -iE 'P3-T8[ABC]-LAND'` (§1 rows 2-3) | `P3-T8A/B/C-LAND-1` (t8-seat-brief `4067bca`, `:32` — "subjects B/C likewise") | AGREE — fallback matches all three legs |
| t4-arm `b8ff685` | `grep -m1 -E '^P3-T2-SEAT-1 '` + `grep -m1 -E '^P3-T3-SEAT-1 '` (§1 rows 2-3) | `P3-T2-SEAT-1` (t2 §7) + `P3-T3-SEAT-1` (t3 §8) | AGREE |
| t5-arm `08a9ab2` | `grep -m1 -E '^P3-T4-SYNTH-1 '` (§1 row 2) | `P3-T4-SYNTH-1` (t4-seat-brief `2d1398b` §7, `:133`) | AGREE |
| t9b-arm `bba9fee` | `git log -1 --format=%s \| grep -c 'T9A-LAND'` (§1 row 2) | `P3-T9A-LAND-1` (t9a-seat-brief `76ec006`, `:36`) | AGREE — substring |

No card's trigger token disagrees with its brief's grammar. All 12 agree. The defects are in the gates/prior-state rows, not the subjects.

## §2 — Absolute-agreement vs the canary ladder (cross-checked against `docs/p3-canary-ladder-1.md` @`611403f` + `docs/p3-a3fix-absolutes-1.md` @`3150a1e`)

Ladder (live-PROVEN @`3f453c7`/`15b15bb`, canary-ladder PROVEN column): RB_CANARY_MAX **8** (post-E1) → **12** (post-R-c) · menu **13/13** → **14/14** (post-R-c; file-grep 8→9 naive) · spawn_canary **9** (post-E1) → 13/12 (post-R-c) · hg3 **64/63** → **68/67** (post-T3) · g9_log **256** → **512** (post-T3) · driver **42/41** (UNMOVED throughout) · case-8 present (post-E1).

| card | ladder row it expects | ladder-consistent? |
|---|---|---|
| rc-arm §1 | :57 == **8** (post-E1); menu CHECK 8 pre-R-c; spawn_canary **9** | ✓ — matches canary-ladder post-E1 PROVEN column |
| rc-arm §3 | R-c scope = menu 13→14 (A88C5A36 chrome-page CHECK) | ✓ |
| t2-arm §1 | RB_CANARY_MAX **12**; menu CHECK **9** (8 = 13/13 pre); A88C5A36 ≥1 | ✓ — post-R-c DERIVED column |
| t3-arm §1/§3 | hg3 **64/63** pre-T3 → **68/67** gate; g9_log 256→512 flip | ✓ — post-T3 column |
| bk-arm §1 | :57 == **12** (post-R-c); hg3 **67 truth/68 label**; g9_log **512**; menu **14/14** | ✓ — post-T3/post-BK column |
| t6a-arm §1 | hg3 **68/67**; g9_log **512**; driver **42/41** | ✓ — post-T3 |
| t6b-arm §1 | hg3 **68/67**; g9_log **512**; driver **42** | ✓ |
| t7-arm §1/§4 | driver **42**; menu printf ≠14/14 → abort | ✓ |
| t8-arm §1 | hg3 **≥74 naive (64 + 10 T7); truth 73** | **✗ STALE ARITHMETIC** — post-T3 baseline is 68/67, so post-T7 should be **78 label / 77 truth**; gate still functions via `>=`, but the arithmetic and "truth 73" figure contradict the ladder |
| t9a-arm §1 | cap **512**; hg3 untested at wake (T8c landing) | ✓ |
| t4-arm §1 | g9_log **512**; hg3 truth **67** (label 68) | ✓ — post-T3 |
| t5-arm §1 | no meter expectations (title surface only) | n/a ✓ |
| t9b-arm §1 | hg3 truth **≥ 85** (chain T6b→T7→T8→T9a serial; illustrative 95/103/104/108/109) | ✓ as an expectation (receipt grep figure binds); not a ladder value |

One genuine arithmetic contradiction (t8-arm); the rest reconcile row-by-row against the canary-ladder PROVEN column.

## §3 — Post-E1/E2 staleness flags (E1 @`3f453c7`; E2 @`aad13b8`; live HEAD `3ca51a3`)

E1 moved: menu `:57` 7→8 (in-place, line unchanged) · case 8 inserted at `:350` · one `spawn_canary` line after old `:397` (now `:415`) · `:436` CHECK wording → "8 T cells…" (now `:454`) · menu wc 453→471 (:350-397 shift +17, ≥398 shift +18) · clut.h lines below `:51` shift +23 (out-of-zone) · driver wc UNCHANGED at E1.

E2 moved: 7 comment lines inserted after driver `:919` (before `:920`) · driver wc 1780→**1787** · every below-`:919` cite shifts +7 · driver CHECK count stays 42 · md5 changes (comment-only, not a pin) · **`0.4964` needle never existed** (see §8.1).

Per-card staleness:

- **rc-arm**: §2 prior-state rows stale — "`:57` reads RB_CANARY_MAX 7" (live: **8**); "a3-fix UNLANDED at 4067bca" (E1+E2 landed; the drift disclosure "a3-fix still unlanded" is false); §4 row 3 "spawn_canary == 9 post-E1" ✓ (correct); §2 "menu file CHECK( == 8" ✓; §2 "0.4964 grep == 0 => a3-fix UNLANDED" — broken gate (§8.1); §1 row 3 "expect 2" (landing msg carries both values on one line — actual 1; card documents a fallback ✓); §1 row 9 "expect ≥1 trio sha in landing msg" — **actual 0 at both E1 and E2 landings** (trio stable; gate conservative, not a move — see §8.4).
- **t2-arm**: §2 prior-state stale — "`:57` reads RB_CANARY_MAX 7" (live: **8**); "a3-fix + R-c UNLANDED" (E1+E2 landed; R-c unlanded); §1 row 2 fallback pattern false-positive (§8.2); §1 row 2 landing grep `P3-A3FIX-E[12]` returns `25ed29d` itself (self-match false-positive — sibling refresh doc errata E-2, confirmed same-turn); §2 "CHECK 8" ✓; "A88C5A36 == 0" ✓; waiver/gitlink/trio rows ✓.
- **t3-arm**: §2 — "menu `:57` reads RB_CANARY_MAX 7 (pre-a3-fix/E1 state — NEVER a T3 edit; expect 8/12 only post-rows-2/3, never a T3 edit)" — stale cite (live: **8**); card's own note ("expect 8/12 only post-rows-2/3") is the correct framing ✓; §1 rows all functional ✓ (hg3 64/63 pre-T3, g9_log[256]==1 marker, PRE-TYPED==1, needle count==1, driver 42, waiver 93f0e5fa, gitlink).
- **bk-arm**: §1 row-5 `int k = 8 + seq_tiles[i][4];` cites pre-E2 lines `:1187/:1220/:1422` (live post-E2: **:1194/:1227/:1429** — count==3 still ✓); §2 — "`:57` reads RB_CANARY_MAX 7" (live: **8**); "0.4964 == 0" — broken gate (§8.1); "driver CHECK 42" ✓; "int k == 3" ✓; "GX_LOGO_BRAND == 0" ✓; "preview.sh :54-55" ✓ (preview.sh untouched by E1/E2).
- **t6a-arm**: §2 — "RB_CANARY_MAX 7 @:57" (live: **8**); "0.4964 == 0" — broken gate (§8.1); "hg3 label 64 / truth 63" ✓ (T3 unlanded); "A1–A6 needles @ gx_dl.mk :9/:52/:84/:89/:42/:90 + driver :90" ✓ (gx_dl.mk/driver :90 untouched by E1/E2 — :90 is ABOVE :919); "P11 trio @bringup.mk :30-32/:418" ✓ (bringup.mk untouched); "0 M" ✓ (live: 0 M); "trio doc rows :161-163" ✓.
- **t6b-arm**: §2 — "menu :57 == RB_CANARY_MAX 7" (live: **8**); "hg3 64/63" ✓; "g9_log 256@:28" ✓; "stub needle 1" ✓; "INPUT_OBJS 0" ✓; "trio 4" ✓; "L9S2_ 33" ✓ (unverified this turn — snapshot cite); "run.sh 14" ✓ (snapshot cite).
- **t7-arm**: §2 — "`spawn_canary(` == 8 (pre-E1)" (live: **9**); "menu CHECK( == 8" ✓; "0.4964 == 0" — broken gate (§8.1); "trio 4" ✓; "driver 42/41" ✓; "prelude TTitleMenu 0" ✓ (T3 unlanded).
- **t8-arm**: §1 row-6 stale arithmetic (§2); §2 — "hg3 CHECK( == 64 naive (63 truth / 64 label, T3 unlanded)" ✓ (correct — T3 unlanded); "g9_log[256] @:28" ✓; "driver 42" ✓; "pump-flips 0" ✓.
- **t9a-arm**: §2 is post-E1-aware ✓ — "`:57` reads RB_CANARY_MAX 8 (a3-fix E1 LANDED mid-lane at `3f453c7`)" ✓; "menu file-grep 8" ✓; "A88C5A36 == 0" ✓; "driver 42/41" ✓; "hg3 64/63" ✓; "gitlink 8369a016f" ✓; "synth-epi 15/15" ✓ (snapshot); §1 rows all functional ✓. No stale rows.
- **t4-arm**: §2 — "RB_CANARY_MAX 7 (a3-fix/R-c also UNLANDED)" (live: **8**, R-c unlanded); §1 rows functional ✓ (g9_log 512, hg3 truth 67, title absent — all post-T3 expectations, correctly NOT yet met).
- **t5-arm**: §2 fine — "T4 UNLANDED" ✓; "title surface absent" ✓; "no P3-T4-SYNTH-1 in history" ✓; "0-dirt == 0" ✓; no E1/E2-sensitive cites. Clean.
- **t9b-arm** (`bba9fee`, committed mid-lane — untracked copy superseded): the stale untracked copy cited "0.2625 == 0; 0.6851 == 0" and "0-dirt == 1 M" — BOTH superseded by the committed version (re-verified at commit-step `58816c2`: 0.2625 == 1 / 0.6851 == 1 / 0-dirt == 0). "0.4964 == 0" — broken gate (§8.1), confirmed by the committed card itself ("0.4964 == 0 — E2 does NOT touch 0.4964"). "HG3.284l / 74 distinct HG3.*" — unverified at `3ca51a3` (not core). "menu file-grep 8 / spawn_canary 9 / A88C5A36 == 0 / RB_CANARY_MAX 8" ✓ (post-E1-aware). §1 rows functional ✓ (T9A-LAND substring, 45dac33 ancestor ✓).

**Stale below-`:919` driver line refs** (all cited as pre-E2 values by the cards — E2's +7 shift makes them stale at live HEAD):
- bk-arm §1: `int k = 8 + seq_tiles[i][4];` cites `:1187/:1220/:1422` → live `:1194/:1227/:1429` (count==3 still ✓; the card's own stop-8 duty (re-grep at typing HEAD, needle-not-line) is the correct mitigation — flag, do not paste).
- a3fix-absolutes doc §3 table: H2/H3 `:1187/:1220/:1422→:1194/:1227/:1429` ✓ (post-E2 values are correct there).
- t5-presheet §3 (not an arm card): `gx_logo_driver.cpp:1176-1177→:1183-1184` ✓.

**Stale menu-line refs** (E1's +17/+18 shift; cards citing them):
- a3fix-absolutes doc §1 C2: ":397 spawn → :415" ✓ (canary-ladder PROVEN: spawn at :415).
- a3fix-absolutes doc §1 C7: ":436 CHECK wording → :454" — doc says :436 (pre-E1); canary-ladder + live HEAD confirm :454 ✓. No arm card cites :436/:454 directly.

## §4 — Wake-collision rows (no two cards may claim to fire at the same subject with different gate sets)

**COLLISION-1 — bk-arm vs t4-arm, both fire at T3 landing.**
- bk-arm: trigger `^P3-T3-SEAT-1 ` (§1 row 2); gates = rows-1–5 witnesses (`0.4964` broken gate) + wake-pack row 6 battery (fixture/genuine 13/13, frames 24/24, exit 37/37 + 7 SKIPPED, settled 25/25, driver 42, menu 14/14, hg3 68/67, run.sh rc=0 + 14×EXIT=0, pins byte-exact).
- t4-arm: trigger `^P3-T2-SEAT-1 ` AND `^P3-T3-SEAT-1 ` (§1 rows 2-3); gates = g9_log 512 + hg3 truth 67 + title-surface absent-precondition (GX_TITLE_SYNTHETIC == 0).
- Both fire on the same subject (`P3-T3-SEAT-1`) with **different gate sets**. Not a defect — the chain requires both rungs at T3 landing — but the wake must dispatch BOTH (serial), not pick one. t4-arm additionally requires T2 landed (it is not) and the t45-post-land-recheck pointer doc (ABSENT — see §8.5).

**COLLISION-2 — rc-arm vs t2-arm vs t3-arm (serial, distinct subjects)** — no collision; chain order is a3-fix → R-c → T2 → T3.

**COLLISION-3 — t6b-arm vs t7-arm** — distinct subjects (T6a-LAND vs T6B-LAND-1); no collision.

**COLLISION-4 — t7-arm vs t8-arm** — distinct (T6B-LAND-1 vs T7-LAND-1); no collision.

**COLLISION-5 — t8-arm vs t9a-arm** — distinct (T7-LAND-1 vs T8C-LAND); no collision (T8a/T8b subjects `P3-T8A/B-LAND-1` have NO arm card — fine, t8-arm covers the T8 trio via the T7 trigger).

**COLLISION-6 — t9a-arm vs t9b-arm** — distinct (T8C-LAND vs T9A-LAND); no collision.

**COLLISION-7 — t4-arm vs t5-arm** — distinct (T2+T3 landing vs T4 landing); no collision.

**INTERNAL ambiguity (t6b-arm):** its §1 trigger is T6a landing (`P3-T6A-LAND`), but its §3 says "pack rows 2–9 (through T5) dispatch first — T4/T5 dispatch after T6a and BEFORE this card fires". Effective trigger = max(T6a landing, T4+T5 dispatched) — the §1 verify block would still run at the first T6a landing. Flag; wake must not dispatch T6b at the T6a landing alone.

## §5 — Contradiction table (card/row vs card/row)

| # | contradiction | adjudication |
|---|---|---|
| R1 | t3-arm §2 "RB_CANARY_MAX 7" vs t9a-arm §2 "RB_CANARY_MAX 8 (E1 LANDED)" vs live HEAD 3ca51a3 | **8 wins** (canary-ladder PROVEN @`3f453c7`; live re-grep ✓) — t3-arm stale |
| R2 | bk-arm §1 row-5 "0.4964 ≥1 => E2 landed" vs live HEAD (0.4964 grep == 0, E2 LANDED) vs a3-rb-integration §1 (0.4964 = owner-board-tile-pair midpoint design value, NOT a printed needle) vs l7p4-refix §3 (chosen insert prints 0.500/0.2625/0.6851, never 0.4964) | **0.4964 gate is BROKEN** — family-wide (rc-seat-brief P7, bk-brief P6, wake-pack row 2, rc-arm §2 snapshot, a3fix-arm-1 R-c condition, canary-ladder §2 write-step baseline, t7-arm §2, t9b-arm §2). Correct gate = `0.2625` ≥1 + `0.6851` ≥1 + driver wc **1787** + landing msg values. See §8.1 |
| R3 | t8-arm §1 row-6 "≥74 naive (64 + 10 T7; truth 73)" vs canary-ladder post-T3 column (68/67) vs T7 brief "meter +10 grep figure" | **78 label / 77 truth is post-T7 expectation** (68+10 / 67+10); t8-arm's arithmetic ignores the +4 T3 CHECKs. Gate still functional (`>=`); figure stale |
| R4 | t2-arm §1 fallback `grep -m1 -iE 'P3-RC-SEAT\|R-C.*SEAT'` returns `c253a39` (P3-T45-ERRATA-1 — matches "r-c"+"seat" in the long message) vs t2-arm §1 row-2 subject-only grep | **fallback is a false-positive** (sibling refresh doc errata E-3b confirmed same-turn) — do NOT use the fallback; use subject-only grep |
| R5 | t2-arm §2 landing grep `grep -m1 -E 'P3-A3FIX-E[12]'` returns `25ed29d` (t2-arm's own commit body) vs rc-arm §1 row-2 subject-only grep | **false-positive** — use rc-arm's subject-only pattern (sibling refresh doc errata E-2 confirmed same-turn) |
| R6 | fill tracker T7 row (`7b8cd6c`): "T6b-landing verify per e5adf7e §6 (**P3-T7-LAND-1 grammar**)" vs t7-arm §1 gate (`P3-T6B-LAND-1`, t6b brief §7) | **tracker mis-citation** — t7-arm's gate is correct; tracker's T7 row cites the wrong token |
| R7 | fill tracker T9a row (`7b8cd6c`): "NOT AT HEAD — untracked" vs live HEAD (`7ceddd4`, P3-T9A-ARM-1, own-path re-add) | **tracker stale** — t9a-arm LANDED |
| R8 | wake-pack §9.2 rows 8-9 arm-card cells: "none — TBD (no arm-card doc)" vs t4-arm `b8ff685` + t5-arm `08a9ab2` landed | **stale cells** — t45-errata E-10 SHIFT-adopted (cells corrected to b8ff685/08a9ab2, rows remain NOT seat-ready) |
| R9 | rc-arm §1 row-3 "expect 2" (0.2625/0.6851 in landing msg) vs aad13b8 actual (both values on ONE line → grep -cE == **1**) vs rc-arm's own fallback ("same-value grep in landing receipt doc rows") | **1 ≠ 2** — gate conservative; fallback documented; E2 landed with deviation 0.000 ✓ |
| R10 | rc-arm §1 row-9 "expect ≥1 trio sha in landing msg" vs 3f453c7/aad13b8 actual (grep == **0** at both) | **conservative gate, no move** — trio byte-exact verified; neither landing msg declared the zero-pin-move; treat as "trio stable ✓, declaration unmet" (§8.4) |
| R11 | t9b-arm §2 "0.2625 == 0; 0.6851 == 0" (untracked copy) vs live HEAD (**1 / 1**) vs its own "re-verified at 7ceddd4" label (pre-E2) | **stale prior-state** — superseded by committed `bba9fee` (post-E1/E2-aware: 0.2625 == 1 / 0.6851 == 1) |
| R12 | t9b-arm §2 "0-dirt == 1 M" (untracked copy) vs live HEAD (**0 M** — seat's E2 hunk committed at `aad13b8`) | **stale prior-state** — superseded by committed `bba9fee` (0-dirt == 0) |
| R13 | t6b-arm §3 "T6a is row 7, T4/T5 (rows 8/9) dispatch after it and BEFORE this card fires" vs t6b-arm §1 trigger "T6a landing" | **internal ambiguity** — effective trigger = max(T6a landing, T4+T5 dispatched) |
| R14 | bk-arm §1 row-5 "int k :1187/:1220/:1422" vs E2-shifted live `:1194/:1227/:1429` | **stale line refs** — count==3 still ✓; needle-not-line mitigation is the card's own stop-8 duty |
| R15 | t9a-arm §2 "git status --porcelain | grep -c '^ M' == 0" (write-HEAD `281f4a5`) vs t9b-arm §2 "1 M" (write-HEAD `f2d979d`, untracked copy) vs live `3ca51a3` (0 M) | **consistent snapshots** — both labeled; live 0 M ✓; committed t9b-arm (`bba9fee`) reads 0 M ✓ |

## §6 — Per-card VERDICT

| card | verdict | row list |
|---|---|---|
| rc-arm `10ee3ac` | **RETYPE-NEEDED** | §2 prior-state rows (stale RB_CANARY_MAX 7 / "a3-fix UNLANDED"); §1 row-9 conservative gate (no-move); §1 row-2/3 fragile log-1 design (§8.3); §1 row-3 expect-2 vs actual-1 |
| t2-arm `25ed29d` | **RETYPE-NEEDED** | §1 fallback false-positive (R4); §2 landing-grep self-match (R5); §2 prior-state stale (RB_CANARY_MAX 7); waiver/gitlink/trio rows CLEAN |
| t3-arm `2e7eae8` | **CLEAN** | §1 rows all functional (hg3 64/63, g9_log[256]==1, PRE-TYPED==1, needle==1, driver 42, waiver 93f0e5fa, gitlink); §2 stale snapshot cite (RB_CANARY_MAX 7) noted, not a defect |
| bk-arm `521b458`+`8d96e57` | **RETYPE-NEEDED** | §1 row-5 broken `0.4964` gate (R2); §1 stale line refs `:1187/:1220/:1422` (R14); §2 stale (RB_CANARY_MAX 7) |
| t6a-arm `877ce8e` | **RETYPE-NEEDED** | §2 stale rows (RB_CANARY_MAX 7, 0.4964==0); §1 rows all functional (subject, GX_LOGO_BRAND, driver 42/41, hg3 68/67, g9_log 512, P10/P11, waiver, gitlink) — CLEAN |
| t6b-arm `215d524`+`281f4a5` | **RETYPE-NEEDED** | §2 stale rows (RB_CANARY_MAX 7); §1 rows all functional; §3 internal ambiguity (R13) |
| t7-arm (swept `521b458`) | **RETYPE-NEEDED** | §2 stale rows (spawn_canary 8→9; 0.4964==0 broken gate); §1 rows all functional (P3-T6B-LAND-1, pso_input_pump_live, update_title_prompt, TTitleMenu, g9_log 512, {97}/{95}/0x20000000, handle_cursor_input==0, driver 42, trio 4, gitlink) — CLEAN |
| t8-arm (swept `215d524`) | **RETYPE-NEEDED** | §1 row-6 stale hg3 arithmetic (R3); §1 rows 1-5/7-10 functional (subject, handle_cursor_input, update_title_prompt, TTitleMenu, g9_log 512, pump-flips under host/input only, waiver, gitlink, 0 M, receipt) |
| t9a-arm `7ceddd4` | **CLEAN** | §1 rows all functional; §2 post-E1-aware ✓ (RB_CANARY_MAX 8, menu 8, A88C5A36 == 0, driver 42/41, hg3 64/63, gitlink, synth-epi 15/15, waiver 93f0e5fa) — committed 7ceddd4, Claims==stat MATCH |
| t9b-arm `bba9fee` | **RETYPE-NEEDED** | §2 stale rows (untracked-copy) superseded by committed version; committed version is post-E1/E2-aware ✓; §1 rows functional (T9A-LAND substring, 45dac33 ancestor, case5 arm ==1, mint(5) ==0, pump flip ≥1 under host/input, hg3 ≥85, driver 42, waiver 93f0e5fa, gitlink, H6/H5 seq-hooks); 0.4964 broken gate (§8.1); HG3.284l/74-distinct snapshot unverified |
| t4-arm `b8ff685` | **RETYPE-NEEDED** | §2 stale row (RB_CANARY_MAX 7); §1 rows functional; **additionally blocked on the ABSENT t45-post-land-recheck pointer doc** (§8.5) |
| t5-arm `08a9ab2` | **CLEAN** | §1 rows functional; §2 fine (T4 unlanded ✓); **additionally blocked on the ABSENT t45-post-land-recheck pointer doc** (§8.5) |

No card is OK-PENDING-E2 in the strict sense — E2 landed mid-lane (`aad13b8`), so every E2-dependent row has now moved. Rows that only E2 would have moved: rc-arm §1 rows 2-3 (E2-receipt gates — now true at `aad13b8` but fragile-by-log-1 design, §8.3); bk-arm §1 row-5 (0.4964 — BROKEN, §8.1); t9b-arm §2 (0.2625/0.6851 — now 1/1, stale in the untracked copy; committed version correct).

## §7 — Merged trigger-chain diagram (a3-fix → T9b) with exact landing-subject tokens

```
a3-fix (E1 3f453c7 ✓ LANDED · E2 aad13b8 ✓ LANDED)
   │  subject: P3-A3FIX-E1 / P3-A3FIX-E2  (fe104dc §7)
   ▼
R-c (pack row 3)
   │  subject: P3-RC-RESEAT-1  (6c4dbda §7) — rc-arm fires at a3-fix landing
   ▼
T2 (pack row 4)
   │  subject: P3-T2-SEAT-1  (49c7d30 §7) — t2-arm fires at R-c landing; t3-arm fires at T2 landing
   ▼
T3 (pack row 5)
   │  subject: P3-T3-SEAT-1  (e8a591a §8) — bk-arm + t4-arm fire at T3 landing (COLLISION-1)
   ▼
BK (pack row 6)
   │  subject: P3-BRANDKNOB-LAND-1  (6e2c02d §7) — t6a-arm fires at BK landing
   ▼
T6a (pack row 7)
   │  subject: P3-T6A-LAND-1  (d2d7d36 §7) — t6b-arm fires at T6a landing (gated on T4+T5 dispatch, R13)
   ▼
T4 (pack row 8)
   │  subject: P3-T4-SYNTH-1  (2d1398b §7) — t5-arm fires at T4 landing
   ▼
T5 (pack row 9)
   │  subject: P3-T5-CAPTURE-1  (9e937b8 §7, line 138)
   │
   ├─ banked (post-§8, FIRES-AFTER-PACK-ROWS, serial cite-only per 334e77e §4):
   │   T6b  subject: P3-T6B-LAND-1  (5c9f4db, line 43) — t7-arm fires at T6b landing
   │   T7   subject: P3-T7-LAND-1  (e13b9ca/e5adf7e, line 40) — t8-arm fires at T7 landing
   │   T8a  subject: P3-T8A-LAND-1  (4067bca, line 32)
   │   T8b  subject: P3-T8B-LAND-1  (4067bca, line 32)
   │   T8c  subject: P3-T8C-LAND-1  (4067bca, line 32) — t9a-arm fires at T8c landing
   │   T9a  subject: P3-T9A-LAND-1  (76ec006, line 36) — t9b-arm fires at T9a landing
   │   T9b  subject: P3-T9B-LAND-1  (2c22284 §10) — NO downstream card
   ▼
END (T9b = terminal banked row)
```

All rungs UNLANDED except a3-fix (E1/E2). Trigger tokens verified against the briefs at HEAD (§1 table).

## §8 — Cross-cutting defects (family-wide)

### §8.1 — `0.4964` gate is BROKEN family-wide
`0.4964` is the owner-board-tile-pair midpoint design value (l7p4-refix §2, `0.4964` = midpoint of TI 0.2763 / FLAT 0.7164). The E2 insert (l7p4-refix §3, chosen option (a), landed at `aad13b8`) prints **0.500 / 0.2763 / 0.7164 / 0.2625 / 0.6851 / 0.4821** — **never 0.4964**. The grep gate `grep -c '0.4964' >= 1` therefore returns **0 at live HEAD even with E2 landed** — a false "E2 unlanded" STOP. Affected gates (all citing `0.4964` ≥1 as the E2-landed check):
- rc-arm §2 snapshot ("0.4964 == 0 => a3-fix UNLANDED") — stale snapshot
- bk-arm §1 row-5 ("0.4964 == 0 => E2 unlanded => §4 row 1") — **BROKEN gate**
- bk-seat-brief P6 (`6e2c02d` `:44`) — **BROKEN gate**
- rc-seat-brief P7 (`6c4dbda` `:46`) — **BROKEN gate**
- wake-pack §9.2 row 2 gate (`:256`) — **BROKEN gate**
- a3fix-arm-1 (`4917411`, EXEMPT) R-c arm condition "menu :57=8, oldpol ≥1, 0.4964 ≥1" — broken gate inherited (disclosed, exempt)
- rc-t2-arm-refresh-1 (`4464d77`, sibling PARTIAL doc) — inherited (noted, not adopted)
- canary-ladder §2 write-step baseline row — stale (corrected there)
**Correct gate:** `grep -c '0.2625'` ≥1 + `grep -c '0.6851'` ≥1 + driver `wc -l` == **1787** + landing msg carries both values (deviation ≤0.005 — actual `aad13b8`: deviation 0.000). All three verified at live HEAD. **Sibling corroboration:** `docs/p3-rc-hunkretype-1.md` (`4a4efc3`) SUPERSEDES the `0.4964` ≥1 expectation with a 4-gate landing-fingerprint set (a) `grep -c 'midpoint (TI 0.2763'` == 1; (b) `grep -c '0.4821'` == 1; (c) E2 landing msg carries TI 0.2625 x2 AND CANARY 0.6851 x2 (grep -oE, not -c); (d) `grep -c 'owner-verified board tile-pair midpoint'` == 1 — cited read-only; this doc agrees with that adjudication.

### §8.2 — t2-arm §1 fallback pattern false-positive (R4)
`git log --oneline -30 | grep -m1 -iE 'P3-RC-SEAT|R-C.*SEAT'` returns **`c253a39` (P3-T45-ERRATA-1)** at live HEAD — matches "r-c"+"seat" anywhere in a long doc message. Do NOT use the fallback; use the subject-only grep `grep -c 'RC-RESEAT'` (returns 0 at live HEAD ✓ R-c unlanded).

### §8.3 — rc-arm §1 row-2/3 fragile log-1 design
The gates `git log -1 --format=%s | grep -c 'A3FIX'` and `git log -1 --format=%B | grep -cE '0\.2625|0\.6851'` are log-1-only — they fire on the tip commit. At the actual landings they return 1/1 ✓ (3f453c7, aad13b8), but at arbitrary later HEADs (e.g. `3ca51a3` P3-E1-WITNESS-1, whose body contains "A3FIX" and "0.2625/CANARY 0.6851") they ALSO return 1 — false-positive at non-landing tips. Correct reading: use the gate only at the landing tip (record landing HEAD in the wake receipt; never at an arbitrary tip).

### §8.4 — rc-arm §1 row-9 (trio declaration in landing msg)
Expect ≥1 trio sha in the landing msg; actual **0 at both E1 (`3f453c7`) and E2 (`aad13b8`)**. The trio is byte-exact (verified) — the gate is conservative, not a move. Correct reading: verify the trio by tree grep (`sed -n '161,163p'`), not by the landing msg.

### §8.5 — t4-arm + t5-arm blocked on ABSENT pointer doc
Both cards carry an EXPLICIT pointer: `docs/p3-t45-post-land-recheck-1.md` verdict must be READY-AT-LANDING (or errata folded) **before dispatch**. The doc is ABSENT at live HEAD (`git ls-tree HEAD docs/p3-t45-post-land-recheck-1.md` EMPTY; no commit). t45-errata (`c253a39`) adopts this as FAIL row E-9. Neither T4 nor T5 may dispatch regardless of trigger state — even if T3/T4 landed, the pointer gate blocks.

### §8.6 — Fill-tracker / wake-pack stale cells
- `docs/p3-section9-fill-tracker-1.md` (`7b8cd6c`): T9a row "NOT AT HEAD — untracked" → **stale** (t9a-arm landed `7ceddd4`); T9b row "STILL-MISSING — absent entirely" → **stale** (t9b-arm landed `bba9fee`); T7 row gate mis-cites `P3-T7-LAND-1` for the T6b-landing verify (R6).
- `docs/p3-wake-pack-1.md` §9.2 rows 8-9 arm-card cells "none — TBD (no arm-card doc)" → **stale** (t4-arm `b8ff685`, t5-arm `08a9ab2` landed; t45-errata E-10 SHIFT-adopted).
- `docs/p3-wake-pack-1.md` §9.2 row 2 gate "0.4964 ≥1" → **stale/broken** (§8.1).
- `docs/p3-wake-pack-1.md` §9.2 row 6 arm-card cell "TBD-verify" → stale (bk-arm landed `521b458`+`8d96e57`; canary-ladder DISPUTE-2).

## §9 — Sibling-produced docs cited read-only (never staged/committed/read as source)

- `docs/p3-rc-t2-arm-refresh-1.md` (`4464d77`) — PARTIAL refresh of rc-arm/t2-arm §1–§2; confirms R4/R5 errata rows; inherited broken `0.4964` gate; NOT adopted verbatim (sibling-owned, partial, superseded by this doc's reconciliation).
- `docs/p3-rc-hunkretype-1.md` (`4a4efc3`) — R-c brief hunk old-side re-derivation (post-E1/E2); SUPERSEDES the `0.4964` ≥1 expectation with a 4-gate landing-fingerprint set (§8.1 agrees); 70 rows inventoried (51 STANDS / 18 RETYPED / 1 NOTE); NOT adopted verbatim (sibling-owned) — cited as the landed sibling authority for the gate fix.
- `docs/p3-t45-errata-1.md` (`c253a39`) — adopts FAIL/SHIFT rows for T4/T5 briefs + both arm cards; NOT dispatchable; SHIFT-adopts wake-pack rows 8-9 cells.
- `docs/p3-t45-sweep2-1.md` (`b34052a`) — second-sweep CONFIRM of the t45-errata; REFUTES 3 rows (E-6 Δ0 RB_CANARY_MAX 7→8, E-12 dirt 1 M→0 M, drift-disclosure E2-unlanded→E2-landed); NOT consumable as unqualified authority — cited, not adopted.
- `docs/p3-section9-fill-tracker-1.md` (`7b8cd6c`) — fill tracker; stale cells noted in §8.6.
- `docs/p3-e1-witness-1.md` (`3ca51a3`) — E1 hunk-witness audit; E2 landed mid-audit (`aad13b8`); measured menu shift (+17/+18).
- `docs/p3-e1-shift-1.md` (`7600a02`) — measured E1 menu-shift arithmetic (:350-397 +17, ≥398 +18); cited read-only.
- `docs/p3-canary-ladder-1.md` (`611403f`) — merged truth table; 5 DISPUTE rows; used as the absolute authority for §2.
- `docs/p3-a3fix-absolutes-1.md` (`3150a1e`) — post-a3-fix intake-absolutes; C1–C8 hunk effects; +7 arithmetic.
- `docs/p3-a3fix-absolutes-1.md` §3 — below-:919 cite-shift table (H2/H3 `:1187/:1220/:1422→:1194/:1227/:1429`) — correct post-E2 values.

## §10 — What this doc does NOT prove

- Not a dispatch authorization. Every rung remains UNLANDED; every arm card remains pre-inked; this doc reconciles semantics only.
- Not a runtime/meter verification (zero-build; run.sh is a seat-only gate).
- Not a re-pin (gitlink/waiver/trio untouched).
- Not a retype of the nine cards (sibling-owned; this doc supersedes them as the single authority for the seat and future wakes).

Claims==stat: docs/p3-armcards-reconcile-1.md (1 file)
