# P3-BKVERIFY-TICK-1 — BK wake verify-block tick (lane E12, easy-tier mechanical)

FAMILY=BKVERIFY-TICK  N=1  kind=tick
Author: Scott Lowry <Scott@ScottLowry.net>  (zero-build, committed reads only)

**HEAD at read (snapshot) time:** `aec9ca1` (drifted under concurrent sibling docs commits; re-resolved same-turn at write + commit).
**REFRESH-3 present:** YES — section `## WAKE-CARDS-REFRESH-3` (commit `bfd5d8d`, verified at HEAD `9c958ee`) is used as the AUTHORITATIVE T3-landed state source per lane law. T3 LANDED `eb8affe` (P3-T3-SEAT-1): hg3 68/67, g9_log 256->512, PRE-TYPED==1; BK wake PARKED / NOT dispatched; BK trigger = T3 landing now MET.
**Zero dispatch language:** this lane measures only — it does NOT dispatch the BK seat.

---

## §1 — BK wake card verify block re-run @ HEAD `aec9ca1` (§3 `[WAKE-T3-LANDED] — BK wake`, trigger = T3 landing)

T3 has LANDED (`eb8affe`), so the card's ink-time EXPECTED-AT-LANDING rows (gated on T3) have flipped to MET.

| Row | Command | EXPECTED | OBSERVED | VERDICT |
|-----|---------|----------|----------|---------|
| §1-0 | `git rev-parse --short HEAD` | record `<L>` | `aec9ca1` | INFO (HEAD record) |
| §1-1 | `git log --format=%s \| grep -m1 -E '^P3-T3-SEAT-1 '` | >=1 (T3 trigger) | `eb8affe` FOUND | MET (T3 landed) |
| §1-2 | `git show HEAD:host/bringup/hg3_trial_seam.cpp` g9_log cap | 512 (T3 flip) | `g9_log[512]`=1, `g9_log[256]`=0 | MET (256->512) |
| §1-3 | `hg3_trial_test.cpp` truth `CHECK(` non-comment | 67 | 67 | MET |
| §1-4 | `hg3_trial_test.cpp` label `CHECK(` total | 68 | 68 | MET |
| §1-5 | `gx_menu_driver.cpp :57` RB_CANARY_MAX | 12 | 12 | MET |
| §1-6 | `gx_logo_driver.cpp` `midpoint (TI 0.2763` (gate a) | 1 | 1 | MET |
| §1-7 | `gx_logo_driver.cpp` `0.4821` (gate b) | 1 | 1 | MET |
| §1-8 | `gx_logo_driver.cpp` `owner-verified board tile-pair midpoint` (gate d) | 1 | 1 | MET |
| §1-9 | `gx_logo_driver.cpp` `0.4964` (MUST-NOT-FIRE, 4a4efc3 §1) | 0 | 0 | MET |
| §1-10 | `gx_menu_driver.cpp` `A88C5A36FCE92E31` | >=1 | 2 | MET |
| §1-11 | `gx_logo_driver.cpp` `CHECK(` naive | 42 UNMOVED | 42 | MET |
| §1-12 | `gx_logo_driver.cpp` `int k = 8 + seq_tiles[i][4];` | 3 | 3 | MET |
| §1-13 | `preview.sh` `GX_LOGO_BRAND` (pre-land; >=1 => BK already landed => STOP) | 0 | 0 | MET (BK still parked) |
| §1-14 | `preview.sh :54,55` first-lander alternation | window\|dl\|menu\|logo\|logo-genuine\|frames-genuine | matches | MET |
| §1-15 | `docs/p2-seq9-datum-1.md` trio byte-exact `:161-163` | 4 | 4 | MET |
| §1-16 | `waiver-header.sha256` cut -c1-8 | 93f0e5fa | 93f0e5fa | MET |
| §1-17 | `git ls-tree HEAD external/pso-decomp` | 8369a016f… | 8369a016f5f2ca900945c77e2c43a31989e13975 | MET |
| §1-18 | `git status --porcelain \| grep -c '^ M'` | 0 | 0 | MET |

**§1 totals: 19 rows — 18 MET (incl. 6 ink-time EXPECTED-AT-LANDING now flipped) / 0 EXPECTED-AT-LANDING / 0 GAP.**

---

## §2 — BK-landing verify block re-run @ HEAD `aec9ca1` (§4 `[WAKE-BK-LANDED] — T6a wake`, trigger = BK landing — CANNOT FLIP UNTIL BK FIRES)

BK is the next chain leg and has NOT fired. The two true BK-landing gates stay EXPECTED-AT-LANDING; the stability/absolutes and the now-T3-driven rows (hg3 68, g9_log 512) are MET.

| Row | Command | EXPECTED | OBSERVED | VERDICT |
|-----|---------|----------|----------|---------|
| §2-0 | `git rev-parse --short HEAD` | record `<L>` | `aec9ca1` | INFO (HEAD record) |
| §2-1 | `git log -1 --format=%s \| grep -c 'P3-BRANDKNOB-LAND-1'` | 1 (BK landed) | 0 | EXPECTED-AT-LANDING (BK not fired) |
| §2-2 | `preview.sh` `GX_LOGO_BRAND` count | >=1 (BK first-lander) | 0 | EXPECTED-AT-LANDING (BK not fired) |
| §2-3 | `gx_logo_driver.cpp` `CHECK(` naive | 42 (BK MUST-NOT move) | 42 | MET |
| §2-4 | `gx_logo_driver.cpp` `^\s*CHECK\(` call-site | 41 | 41 | MET |
| §2-5 | `hg3_trial_test.cpp` `CHECK(` label | 68 (T3 landed at wake) | 68 | MET (T3-driven, not BK) |
| §2-6 | `hg3_trial_seam.cpp` g9_log cap | 512 (T3 flip) | 512 @:28 | MET (T3-driven, not BK) |
| §2-7 | `git grep pso_input_pump_live HEAD -- host/gx` | 0 (P12 gate law) | 0 | MET |
| §2-8 | drift note: `git log --name-only f82e564..HEAD -- host/gx/dl/gx_dl.mk host/gx/dl/gx_logo_driver.cpp` | no v7–v10 batch edit | names `gx_logo_driver.cpp` via `aad13b8` (E2 comment-only, disclosed) | MET (VERIFY-NOW-PASSED-WITH-NOTE) |
| §2-9 | `bringup.mk` `INPUT := $(REPO)/host/input` trio mirror text | present VERBATIM | :30-32/:418 | MET |
| §2-10 | `git status --porcelain \| grep -c '^ M'` | 0 | 0 | MET |
| §2-11 | `waiver-header.sha256` cut -c1-8 | 93f0e5fa | 93f0e5fa | MET |
| §2-12 | `git ls-tree HEAD external/pso-decomp` | 8369a016f… | 8369a016f… | MET |
| §2-13 | `gx_dl.mk :9` A1 `BRINGUP := $(REPO)/host/bringup` | 1 | 1 | MET |
| §2-14 | `gx_dl.mk :52` A2 `$(OUT)/gen: | $(OUT)` | 1 | 1 | MET |
| §2-15 | `gx_dl.mk :84` A3 link cmd | 1 | 1 | MET |
| §2-16 | `gx_dl.mk :89` A4 av1.o cmd | 1 | 1 | MET |
| §2-17 | `gx_dl.mk :42` A5 `L6CXXFLAGS :=` | 1 | 1 | MET |
| §2-18 | `gx_logo_driver.cpp :90` A6 `controller_stuff` | 1 | 1 | MET |

**§2 totals: 19 rows — 17 MET / 2 EXPECTED-AT-LANDING / 0 GAP.**

---

## §3 — REFRESH-3 tail BK-wake state rows (authoritative T3-landed source, re-run @ HEAD `aec9ca1`)

| Row | Command | REFRESH-3 EXPECTED | OBSERVED | VERDICT |
|-----|---------|--------------------|----------|---------|
| R3-1 | `hg3_trial_test.cpp` label/truth `CHECK(` | 68 / 67 | 68 / 67 | MET |
| R3-2 | `hg3_trial_seam.cpp` `g9_log[512]` / `g9_log[256]` | 1 / 0 | 1 / 0 | MET |
| R3-3 | `docs/p3-td-presheet-1.md` `grep -c PRE-TYPED` | 1 | 1 | MET |
| R3-4 | `git log --format=%s \| grep -m1 -E '^P3-T3-SEAT-1 '` | `eb8affe` (was 0 @REFRESH-2) | `eb8affe` | MET (BK trigger fired) |
| R3-5 | `git log --format=%s \| grep -c '^P3-BRANDKNOB-LAND-1'` | BK PARKED, not dispatched | 0 | MET (BK still parked) |

**§3 totals: 5 rows — 5 MET / 0 GAP.**

---

## §4 — Drift / disclosure rows (never silently passed)

| Row | Observation | Classification |
|-----|-------------|----------------|
| D-1 | REFRESH-3 (HEAD `9c958ee`) flagged `docs/p3-pinbump-433-census-1.md` ABSENT @ HEAD -> PENDING-H1 (433-wait condition). At current HEAD the census file is LANDED by `653b800` (P3-PINBUMP-433-CENSUS-1). 433-wait now resolved; verdict rides the landed census. | DRIFT-NOTED (post-REFRESH-3 sibling land; not a BK-wake GAP) |
| D-2 | Untracked working-tree shape @ snapshot: `?? build/bringup/ build/gxdl/ build/gxwindow/ build/input/ build/vi_branch/ scratch/` + sibling in-flight `docs/p3-waiver-sweep-audit-1.md`. Zero `^ M` tracked files. Sibling docs/build dirs never read/staged/touched. | DISCLOSED (dirt-errata shape, not a GAP) |
| D-3 | HEAD drift under concurrent sibling commits: read `aec9ca1` -> write `f6800d5`. host/ committed-tree delta absent (sibling docs-only + E15 dirt-shape tick). | RE-RESOLVED same-turn (lane law) |

---

## Totals + verdict

| Category | Count |
|----------|-------|
| MET | 40 |
| EXPECTED-AT-LANDING | 2 (both BK-landing gates: §2-1 `P3-BRANDKNOB-LAND-1`, §2-2 `GX_LOGO_BRAND`; cannot flip until BK fires) |
| GAP | NONE |

**Verdict: BK-WAKE-VERIFY-MET — BK's wake trigger (T3 landing) is MET at `eb8affe`; the §1 BK-wake card re-runs 18/18 MET at HEAD. BK itself is correctly PARKED / NOT dispatched (BK-landing gates §2-1/§2-2 remain EXPECTED-AT-LANDING — cannot flip until BK fires). 0 GAP. No seat dispatched by this lane.**

**HEADs observed:** read/snapshot `aec9ca1` / write-step `f6800d5` / commit-step `<re-resolve same-turn>`.
Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` held (ls-tree same-turn, checkout untouched); committed reads only (`git show HEAD:` / `git log` / `git ls-tree` / `git grep`); trio/host/ bringup payload (`eb8affe`) never read/staged/touched; no -A/amend/push/kanban; disc paths never printed; Scott Lowry identity.

**Claims==stat: docs/p3-bkverify-tick-1.md (1 file)**
