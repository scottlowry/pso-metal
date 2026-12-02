# P3-WAKEPACK-97-STAMP-1 — pre-drafted §9.7 append block (docs only, ZERO-BUILD)

**Status: PRE-DRAFTED, NOT LANDED.** This lane does **not** edit `docs/p3-wake-pack-1.md`
(append-only-at-integrator-authority, §9.6 style; integrator push/commit gate is HELD). The
block below is paste-ready verbatim: the integrator appends it to `docs/p3-wake-pack-1.md`
and commits under a single own-path commit later.

**Authored @HEAD `f3fef5e`** (write-step HEAD `58816c2` re-resolved same-turn, then re-resolved same-turn at commit step; HEAD moved 3 docs-only sibling commits since first write), ZERO-BUILD, own-path add via
explicit pathspec; submodule gitlink `8369a016f` HELD (`git ls-tree HEAD -- external/pso-decomp`
→ `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975`, same-turn); working tree never read as
source (committed reads via `git show HEAD:` only); sibling untracked/staged docs (`docs/p3-t9b-arm-1.md`
in flight, `build/` dirs, `scratch/`) stayed out — cited read-only, never staged or touched; all
cited shas merge-base --is-ancestor YES same-turn (list in the block); no -A/amend/push/kanban/builds;
disc paths never printed; Scott Lowry identity. **Claims==stat: docs/p3-wakepack-97-stamp-1.md (1 file).**

**Discrepancy notes vs the intake brief (git value wins):**
- e1-witness was briefed "sha TBD by integrator" — **landed `3ca51a3`** (P3-E1-WITNESS-1, HEAD). Cite `3ca51a3`.
- Races: `521b458`/`930b86c`/`215d524` ARE in race-errata-2 + its append; `f2d979d` (432-prescreen sweep of
  t9a-arm-1) is **NOT** in race-errata-2 + appends — its disclosure lives in the t9a-arm-1 lane's own
  removal/re-add chain (`9b784d2` → `f499357` → `7ceddd4`) and intake-gap-1 §3/§4, which flags it "NOT disclosed".
  The block states this honestly.

---

<!-- ==== PASTE-READY BLOCK BEGINS — integrator pastes verbatim into docs/p3-wake-pack-1.md ==== -->

### 9.7 POST-WAVE STATUS (2026-12-01 afternoon/evening; append-only, integrator, authored @HEAD `f3fef5e`, ZERO-BUILD; submodule gitlink `8369a016f` held — `git ls-tree HEAD -- external/pso-decomp` → `160000 commit 8369a016f…975` same-turn; working tree never read as source; committed reads via `git show HEAD:`; live sibling docs stayed out — cited read-only; all cited shas merge-base --is-ancestor YES same-turn; no -A/amend/push/kanban/builds; Scott Lowry identity; disc paths never printed)

**Scope note:** this stamp records what landed across the afternoon/evening wave and is the
post-wave status sheet; it does NOT dispatch anything. Per-row gates still fire at their own
wakes. Corrections vs the intake brief are marked inline.

#### (1) a3-fix LANDED — E1 `3f453c7` + E2 `aad13b8` (SEAT 2, a3-fix, 1ev/cap3) — DONE

- **E1 `3f453c7`** (P3-A3FIX-E1): V-bitrep `gxh_rgb5a3_rgba8` (bit15=1 opaque RGB555 / bit15=0 RGBA444);
  §1a oldpol snapshot + §1c le5a3 canary pin; 6 menu PACK §2c paste; `RB_CANARY_MAX` 7→8 (id 8 = CA-A3-2);
  anchor retypes bank/box/page + 32/34 slots. Claims==stat: **5 files claimed / 5 in stat — MATCH**
  (`docs/p2-seq9-datum-1.md`, `docs/p3-rc-prep-1.md`, `docs/p3-rd-tree-1.md`, `host/gx/dl/gx_logo_clut.h`,
  `host/gx/dl/gx_menu_driver.cpp`).
- **E2 `aad13b8`** (P3-A3FIX-E2): `:919` l7p4-refix §3 chosen-block insert (7 comment lines, comment-only,
  driver 1780→1787). run.sh rc=0 same-run (15 EXIT=0 greps = 14 suite legs + 1 pre-existing run_input.sh dup
  echo; BRINGUP GREEN); logo-genuine preview rc=0 **13/13 PASS, TI 0.2625 / CANARY 0.6851 (exact vs predicted,
  deviation 0.000 < 0.005)**; menu preview rc=0 **14/14 PASS** (13 pre-existing legs byte-identical + new id-8
  CA-A3-2 canary rc=9 REJECTED `oldpol T1 cell = F6EEDEFF != new want BBBBBBFF`; only ±0 leg values moved);
  driver naive CHECK stays **42**; oldpol **4 hits** (clut.h fn def + 2 le5a3 callsites + 1 comment);
  STOP-3 no-fire (`c_ti 0.2625 < 0.500`; `c_flat 0.6851 >= 0.500` — floors hold); Claims==stat: **1 file claimed /
  1 in stat — MATCH** (`host/gx/dl/gx_logo_driver.cpp`).
- **Post-E1/E2 live meters (verified same-turn @`f3fef5e`; unchanged from `58816c2`):** menu `:57` = `RB_CANARY_MAX 8`; menu wc **471**
  (453→471, +18 = 17 case-8 block + 1 spawn line); menu file-grep CHECK naive **8** / call-site **7** (case-8
  block added NO CHECK); spawn_canary **9 lines / 8 calls** (8 + 1 sig line); menu legs = **14/14** (run.sh
  printf; 13 pre-existing + id-8); driver wc **1787** (1780→1787, comment-only); driver naive CHECK **42** /
  call-site-anchored **41** (UNMOVED); `oldpol` **4** (clut.h: fn def + 2 callsites + 1 comment); driver oldpol **0**;
  `A88C5A36FCE92E31` **0** (R-c absent); `0.4964` **0** (stale expectation — see (3)); `must land >=0.5.` == **1**;
  `Gate can fail both ways` == **1**; trio doc rows **4 matches** byte-exact (composite `c5dbc75d…/18011 B` ·
  capture `d5ede9bb…/29799 B` · canvas `0da56e92…/12082 B` · G4 row).
- **Stale expectation corrected:** the a3fix brief + consolidate + rc-arm §1's "`0.4964` ≥1 post-E2" fingerprint
  is **stale** — E2's actual fingerprint is the two comment-block needles (each 1 hit), not `0.4964` (anchor-audit-5
  errata E11, `1a26292`). Do NOT gate on `0.4964`.

#### (2) Arm-card fill state — per `docs/p3-section9-fill-tracker-1.md` (`7b8cd6c`) + what landed since

**Tracker state (`7b8cd6c`, rows 2–9):** row 2 a3-fix FILLED @`4917411`/`540a2f3`/`9f67daf` (MATCH ×3); row 3
R-c FILLED @`10ee3ac` (MATCH); row 4 T2 FILLED @`25ed29d` (MATCH); row 5 T3 FILLED @`2e7eae8` (MATCH); row 6
brand-knob FILLED @`521b458` + `8d96e57` (incident, lane-disclosed; consolidated at `afa5fff`); row 7 T6a FILLED
@`877ce8e` (MATCH); row 8 T4 FILLED @`b8ff685` (MATCH); row 9 T5 FILLED @`08a9ab2` (MATCH). Banked rows: T6b FILLED
@`215d524` + `281f4a5` (incident, lane-disclosed; consolidated at `2772a0e`); T7 FILLED @`521b458` (incident; lane
disclosed `8d96e57`); T8 FILLED @`215d524` (incident; lane disclosed `281f4a5`); T9a NOT AT HEAD (untracked);
T9b STILL-MISSING (absent entirely).

**Landed since the tracker (all docs-only; verified ancestor-YES same-turn):** a3-fix E1 `3f453c7` + E2 `aad13b8`;
**T9a re-land `7ceddd4`** (own-path re-add of `docs/p3-t9a-arm-1.md`, 49 lines, Claims==stat MATCH — re-adds after
the `f2d979d` sweep-removal `9b784d2` → `f499357`; FIRES-AFTER-PACK-ROWS, NOT-NOW, T8-landing trigger);
`15b15bb` instrument-audit-2; `611403f` canary-ladder-1; `f2d979d` 432-prescreen-1; `4aba82c` intake-gap-1;
`4464d77` rc-t2-arm-refresh-1 (PARTIAL); `fa0d32f` fork-parity-1; `c253a39` t45-errata-1; `6a96d9d` band-census-1;
`7600a02` e1-shift-1; `1a26292` anchor-audit-5 (PARTIAL@cap); `3ca51a3` e1-witness-1; `58816c2` mkfix-card-1;
`4a4efc3` rc-hunkretype-1; `bba9fee` t9b-arm-1; `b34052a` t45-sweep2-1; `f3fef5e` pair-render-1.

**T9b:** arm card **LANDED `bba9fee`** (P3-T9B-ARM-1; FIRES-AFTER-PACK-ROWS, BANKED serial cite-only per
`334e77e` §4; BLOCKED-ON-reanchor-CONFIRM — reanchor `45dac33` §12 drift rows gate, NOT the raw brief). Brief
`2c22284` remains PARTIAL@cap with §12 drift rows (v8 landed → waiver datum `93f0e5fa…`; v9 leg LANDED —
`host/gx/vi_branch.mk` present, brief's vi_branch.mk-ABSENT row stale per t9b-reanchor-1 `45dac33`/anchor-audit-5
E10); k4 receipts ABSENT — STOP-not-fabricate. Do NOT dispatch T9b past §12 without re-verify (serial cite-only per
`334e77e` §4). Tracker's "STILL-MISSING / absent entirely" row is **superseded** by `bba9fee`.

**T3 `2e7eae8` / T6a `877ce8e` / T6b `215d524`+`281f4a5`:** already FILLED in the tracker (listed for completeness).

#### (3) §9.2 rows 2–4 SUPERSEDED

- **Row 2 — a3-fix — DONE.** E1+E2 landed (`3f453c7`/`aad13b8`); arm card `10ee3ac`/`4917411` consumed; seat-2 done.
- **Row 3 — R-c — ARMED (E1+E2 landed; hunk-retype landed).** rc-arm-1 §1 landing-verify rows pass at the E2 landing
  (`aad13b8`): `A3FIX` subject ✓, `0.2625`/`0.6851` in msg ✓, `:57` == `RB_CANARY_MAX 8` ✓, driver naive **42** /
  call-site **41** ✓, trio rows **4 matches** byte-exact ✓, zero-pin-move declared ✓. Arm condition (:57==8 ✓ /
  oldpol ≥1 ✓ / E2 hunk landed ✓) met; **not yet dispatched**. Do NOT re-gate on `0.4964` (stale, see (1)). Note:
  rc-arm-1 §1 row-2's subject grep checks HEAD at landing — at any later wake, re-verify against the landing sha
  `aad13b8` (`git log -1 --format=%s aad13b8 | grep -c 'A3FIX'` == 1), not the current tip.
- **Row 4 — T2 — PARKED behind R-c; landing-grep grammar fix per `4464d77` E-2/E-3b.** T2 arm card `25ed29d`
  (P3-T2-ARM-1): RB_CANARY_MAX 12 == **0**, A88C5A36 == **0**, RC-RESEAT subject == **0** at HEAD → do NOT dispatch.
  Two stale greps in the T2 card (per `4464d77`, superseded at wake): (E-2) the a3-fix landing grep
  `git log --oneline | grep -m1 -E 'P3-A3FIX-E[12]'` false-positives on the t2-arm commit's own message
  (returns `25ed29d`) — use the subject-only check (rc-arm §1 row-2) instead; (E-3b) the RC-SEAT fallback pattern
  `grep -m1 -iE 'P3-RC-SEAT|R-C.*SEAT'` false-positives on sibling arm-card commits (returns `877ce8e`) — use
  `git log -1 --format=%s | grep -c 'RC-RESEAT'`. Wake-pack row-3/4 P7 (0.4964 ≥1) superseded by errata E11.
  T2 remains PARKED behind R-c; 4464d77's R-c/T2 stale-row flags (E-1 untracked-set composition, E-2, E-3b, E-4/E-5)
  remain live-row errata.
- **Row 3 — R-c — DISPATCH ON HUNKRETYPE AUTHORITY (`4a4efc3`, P3-RC-HUNKRETYPE-1).** The R-c brief hunk old-sides
  were RE-DERIVED post-E1/E2: verdict RC-BRIEF-NEEDS-RETYPE (12 retyped old-sides; 51 STANDS / 18 RETYPED / 1 NOTE /
  0 SEAT-TIME-DUE). **P7 substitute gate banked** — the brief/BK-P6 `0.4964` ≥1 expectation is SUPERSEDED by the
  4-gate landing-fingerprint set (re-grepped same-turn @HEAD, all ==1/==2): (a) `grep -c 'midpoint (TI 0.2763'` == 1;
  (b) `grep -c '0.4821'` == 1; (c) E2 landing msg carries `0.2625` x2 AND `0.6851` x2 (grep -oE); (d) `grep -c
  'owner-verified board tile-pair midpoint'` == 1. STOP-branch must NOT fire on `0.4964` (still == 0 — that is the
  CORRECT post-E2 state). rc-arm row-2 tip-position gate → anchored
  `git rev-list -1 --grep='^P3-A3FIX-E2' HEAD` (→ `aad13b8`); row-3 expect-2 → `>=1` line / `-o` count == 2 per value;
  row-9 trio-in-msg → scoped to landing commit (E1/E2 msgs carry 0 trio shas; informational, not hard gate).
  E1 adjudication (`3f453c7`): six PACK lines (:215/:221/:222/:233/:234/:235 — values 187,187,187 / 0,0,0,0 / 0,0,0,182)
  + `:436`→`:454` wording ('3 gray stems + 5 white') all LANDED — STANDS; **R-c does NOT retype them.**
  `bba9fee` (T9B-ARM-1) + `b34052a` (t45-sweep2) + `f3fef5e` (pair-render) landed since this stamp's first write —
  recorded below.

#### (4) Waiver sweep — CLOSED

- Audit `930b86c` (P3-WAIVER-AUDIT-1, SWEEP-GAP): 175 d4382fcd rows (90 files) → 170 class-(a) historical/labeled +
  **5 class-(b) live-value/preamble** + 0 class-(c). The 5 class-(b) rows are all cleared by the 5 own-path stamps:
  - `91dbebd` WAIVER-STAMP-1 — `build/README.md:34` (ACTIVE-today row → 93f0e5fa; waived=2924/types=1549 corrected)
  - `168fbac` WAIVER-STAMP-2 — `compat/njs/adapters/batch2/README.md:22` (live-value pin → 93f0e5fa)
  - `435bd54` WAIVER-STAMP-3 — `docs/STATUS.md:6` (header row → 93f0e5fa)
  - `f66b1e8` WAIVER-STAMP-4 — `docs/p2-doctruth-1.md:9` (preamble → 93f0e5fa; numbers corrected)
  - `98aa432` WAIVER-STAMP-5 — `docs/p3-t2-presheet-1.md:264` (ZERO-PIN-MOVE promise → 93f0e5fa)
- **Era-rows labeled (class (a), retained):** `compat/njs/adapters/README.md:14` (era-of-probe receipt);
  `compat/njs/adapters/batch2/README.md:10` (era-of-probe receipt); `docs/STATUS.md:209` (era-labeled receipt);
  `docs/p2-doctruth-1.md:37` + `:89` (receipt + era-labeled); `docs/p3-t2-presheet-1.md` — 0 d4382fcd rows remain.
  Verified same-turn @HEAD: all five files now carry `93f0e5fa…`; remaining d4382fcd hits are all era-labeled.
- Waiver-law rows remain `93f0e5fa…` only (never ancestor-claimed; never re-pinned without re-running every
  downstream verify guard). `930b86c`'s own sweep (175 rows @write-step, 203 @commit-step incl. self-citation) is
  historical record — superseded by the stamp wave.

#### (5) Upstream — pin HELD; bump-once on land-or-die

- **Pin HELD `8369a016f`** (gitlink ls-tree same-turn; checkout untouched). Bump-once rule (`6a96d9d` §#432-head-on-what-base;
  `fa0d32f`): merged → bump once to post-#432 tip; closed unmerged → bump `4792e06d5a` exactly; new merged PRs →
  fold into same bump. **Do NOT bump onto `4792e06d5a` now.**
- **Fork parity 0/0 (`fa0d32f`):** origin=`zeroz41/pso-decomp`, fork=`scottlowry/pso-decomp` (+duplicate scott alias),
  elias=`Elias843`, f7/f8 local mirrors; fork==upstream both `4792e06d5a` live ls-remote, 0 behind 0 ahead,
  merge-base=tip (FF-PUSH-REQUIRED noted — integrator/Scott action, NOT pushed). Pin `8369a016f` ancestor of tip,
  5 commits behind, pin..PR-head=25.
- **#432 OPEN EXTENDS-BAND (`f2d979d`):** Elias843 `-sym static-init` work, OPEN/MERGEABLE, base=master@`4792e06d5a`
  (==live tip), head=`sym-on-build@908a104e`, 20 commits, 65 files +1452/-1604, created 2026-12-01T13:48:50Z;
  2 anchor source-homes (`render_util.cpp`, `TObject.cpp`) + decl-side headers + `render_util_head.cpp` split-vanish;
  zero pump-input overlap; pin ancestor of head YES. Bump-once rule applies — hold pin, fold #432 in at then-tip.
- **Band-census banked (`6a96d9d`):** 5 commits, 2 merged PRs (#430 Elias 1255 files +17645/-16599; #431 zeroz 321 files
  +3085/-2671; overlap 249; union 1327; +README/LICENSE 2 = 1329 files; 1319 era + 10 non-era; 1323 M + 6 A);
  33-file anchor-file set: 31 INTERSECTS (evidence per file), 2 DISJOINT (`EffectRender.cpp`, `SceneFog.cpp`) + 7
  guard-table UNMOVED files byte-identical; 1288 non-anchor changed era files — zero anchor-surface touch;
  pre-authored guard-table inventory for bump-to-tip-today (no #432); #432-head-on-what-base rows; bump-once rule.

#### (6) Races — disclosed (with one correction)

- **`521b458`** (P3-BK-ARM-1): claimed 1 file; swept `docs/p3-eyeball-pack-1.md` + `docs/p3-t7-arm-1.md` (3 files).
  Lane-disclosed at `8d96e57`; consolidated at `afa5fff` (race-errata-2). Landing shas: bk-arm `521b458`, eyeball-pack
  `521b458` (swept), t7-arm `521b458` (swept). Docs stand.
- **`930b86c`** (P3-WAIVER-AUDIT-1): claimed 1 file; swept `docs/p3-t78-postland-1.md` (2 files). t78 lane resolved by
  own-path remove `92f7064` + re-add `67efe13` (final content governs); consolidated at `afa5fff`. Landing shas:
  waiver-audit `930b86c`, t78-postland `67efe13`.
- **`215d524`** (P3-T6B-ARM-1): claimed 1 file; swept `docs/p3-t8-arm-1.md` (2 files). Lane-disclosed at `281f4a5`;
  consolidated at `2772a0e` (race-errata-2 append). Landing shas: t6b-arm `215d524` (+`281f4a5`), t8-arm `215d524` (swept).
- **`f2d979d`** (P3-432-PRESCREEN-1): claimed 1 file; swept `docs/p3-t9a-arm-1.md` (2 files). **NOT in race-errata-2 +
  its append** — disclosed via the t9a-arm-1 lane's own removal/re-add chain (`9b784d2` → `f499357` → re-land `7ceddd4`)
  and intake-gap-1 §3/§4 (flags it "NOT yet disclosed"). Claims==stat incident #4 — integrator-authority to record
  formally; t9a-arm-1 content is intact (49 lines @HEAD, `7ceddd4`).

#### (7) New authorities index (this wave)

| sha | doc | what |
|---|---|---|
| `611403f` | `docs/p3-canary-ladder-1.md` | merged canary-ladder cross-sheet truth table (pre-a3fix → post-BK) × 8 counters; post-a3fix E1 PROVEN @`15b15bb` (:57 RB_CANARY_MAX 8, spawn_canary 9 lines/8 calls, menu naive 8/call-site 7, menu wc 471, roster 1..8 rc 3,3,3,9,9,9,9,9, :454 wording '8 T cells (3 gray stems + 5 white)') |
| `c253a39` | `docs/p3-t45-errata-1.md` | T4/T5 post-landing conviction ADOPT-AND-CORRECT (16 rows re-typed, E-1..E-10; 6 NOT-ADOPTED rows named; PARTIAL) |
| `3ca51a3` | `docs/p3-e1-witness-1.md` | E1 hunk-witness audit of `3f453c7` (16 hunks; law-(i)/(ii) verified; E2 landed mid-audit F-4) — **landed, not TBD** (correction vs brief) |
| `f3fcfe6` | `docs/p3-supply-ask-consol-1.md` | ONE one-screen owner supply sheet for Scott (24 OWNER-ACTION rows + 2 NO-ACTION sidecar + 28 PASS rows) |
| `521b458` + `8d96e57` | `docs/p3-eyeball-pack-1.md` + `docs/p3-t7-arm-1.md` | eyeball sweep docs (swept by `521b458`; lane-disclosed `8d96e57`; consolidated `afa5fff`) |
| `7600a02` | `docs/p3-e1-shift-1.md` | E1/E2 landing anchor-shift PRE-COMPUTE, both zones MEASURED (menu +17/+18: 453→471; driver +7: 1780→1787) |
| `1a26292` | `docs/p3-anchor-audit-5.md` | third-wave batched anchor audit, PARTIAL@cap (28 docs, 924 machine-checked units; 11 hard errata rows incl. E11) |
| `fa0d32f` | `docs/p3-fork-parity-1.md` | three-way fork parity (0/0; FF-PUSH-REQUIRED; pin ancestor) |
| `6a96d9d` | `docs/p3-band-census-1.md` | next-band upstream delta census (5 commits, 2 PRs, 1329 files, zero anchor-surface touch) |
| `f2d979d` | `docs/p3-432-prescreen-1.md` | #432 pre-screen (EXTENDS-BAND; bump-once rule) |
| `4464d77` | `docs/p3-rc-t2-arm-refresh-1.md` | rc-arm/t2-arm live-HEAD refresh (PARTIAL; stale-row flags E-1..E-3b) |
| `15b15bb` | `docs/p3-instrument-audit-2.md` | fixed-tooling instrument audit re-run (all 6 legs PASS) |
| `4aba82c` | `docs/p3-intake-gap-1.md` | intake-card gap sweep (13 rungs; GAP rows T9b/T7/T8/T9a) |
| `58816c2` | `docs/p3-mkfix-card-1.md` | bringup.mk stale-count comment pre-typed fix card (CARD-READY-FOR T2/T3 seat events) |
| `7ceddd4` | `docs/p3-t9a-arm-1.md` | T9a arm card re-land (49 lines; FIRES-AFTER-PACK-ROWS, NOT-NOW) |

#### (8) Chain-state / next-wake

- **Next wake:** R-c (row 3) — armed per (3); do NOT dispatch T2/T3 past the row-3 landing without the
  R-c receipt. R-c = RC-L7P4 ids 9–12, `RB_CANARY_MAX` 8→12, menu 13→14 (A88C5A36 chrome-page CHECK); driver
  CHECK 42 MUST-NOT; menu 14/14 post-landing (meter = run.sh printf; file grep ≠ meter).
- **T3 (row 5)** armed via `2e7eae8` (FIRES-AFTER-R-c; trigger T2 landing); **BK (row 6)** via `521b458` (trigger T3
  landing); **T6a (row 7)** via `877ce8e` (trigger BK landing); **T4 (row 8)** via `b8ff685` (trigger T2+T3 landing);
  **T5 (row 9)** via `08a9ab2` (trigger T4 landing); **T2 (row 4)** via `25ed29d` (trigger R-c landing) — all pre-inked,
  NOT-NOW, serial cite-only per `334e77e` §4.
- **E11 (stale `0.4964` gate)** is recorded as the single stale-fingerprint row to re-read at wake; every other
  §9.2 row re-verified same-turn @`58816c2` (see (1)/(3)).
- **Working-tree state @write-turn:** staged `A docs/p3-t9b-arm-1.md` (sibling in flight — never touched);
  untracked `build/bringup/ build/gxdl/ build/gxwindow/ build/input/ build/vi_branch/ scratch/` (never read as
  source, never committed). `git status --porcelain | grep -c '^ M'` == **0**.
- **Submodule:** gitlink `8369a016f` HELD; checkout untouched; era reads object-level only.

*Cited shas ancestor-verified same-turn (`git merge-base --is-ancestor`): `3f453c7` `aad13b8` `7b8cd6c` `7ceddd4`
`2e7eae8` `877ce8e` `215d524` `281f4a5` `4464d77` `930b86c` `91dbebd` `168fbac` `435bd54` `f66b1e8` `98aa432` `611403f`
`c253a39` `3ca51a3` `f3fcfe6` `fa0d32f` `f2d979d` `6a96d9d` `521b458` `8d96e57` `afa5fff` `2772a0e` `9b784d2` `f499357`
`1a26292` `7600a02` `15b15bb` `4aba82c` `10ee3ac` `25ed29d` `00d449e` `23b251a` `45dac33` `58816c2` — all YES at write-turn.
`93f0e5fa` = waiver-LAW value, never ancestor-claimed. `92f7064`/`67efe13`/`92f7064` ancestor YES same-turn.
`334e77e` `2c22284` `76ec006` `ee0a191` `b14dbad` `5c9f4db` `1fe277b` `4067bca` `5916d96` `1b2d13b` `83c2d61` `e5adf7e`
`e13b9ca` `b14dbad` — banked-row shas, ancestor YES same-turn (not re-verified inline here; all cited by tracker
`7b8cd6c` and t9a `7ceddd4`). No -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only.*

<!-- ==== PASTE-READY BLOCK ENDS ==== -->

---

## Provenance (this wrapper doc)

- Intake HEAD re-resolved same-turn at write step: `58816c2`.
- This doc is the integrator's paste-source. Do NOT commit the block into `docs/p3-wake-pack-1.md` from this
  lane; the integrator appends it under a single own-path commit.
- No build/make/run.sh/preview/binary; no submodule writes; no working-tree edits; working-tree never read as source.
