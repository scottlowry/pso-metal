# P3-T9B-REANCHOR-1 — T9b drift re-anchor PRE-TYPE (docs only, ZERO-BUILD, 2026-12-01)

Purpose: wake-pack §9.5 rule — the T9b brief `2c22284` is PARTIAL-at-cap with §12 drift
(f82e564 CODE landed mid-lane; waiver datum now `93f0e5fa…`; v8 post-v8 re-anchor seat-time-due;
v9 leg PARTIAL). No wake may dispatch past it without re-verify. This doc re-anchors **every
needle, line-cite, and meter expectation** in the three authoritative docs against live HEAD,
pre-typed, so the future T9b seat TYPES with zero discovery. It does NOT edit the brief or the
checklist — it supersedes them by citation.

Authority (read in full, same-turn):
- `docs/p3-t9b-seat-brief-1.md` (`2c22284`) — §2 read list, §3 P1–P13, §4 scope pointers, §5 k4
  receipt-pin continuity, §6 supply-gate stop, §7 pins/waiver law, §8 battery/meter expectations,
  §9 stops, §10 commit spec, §11 HARD CAP, §12 drift rows.
- `docs/p3-t9-consolidate-1.md` (`ee0a191`, T9/T9b shared checklist) — §1 outcome branches,
  §2 race audit, §3a synth-epi presence, §3b typed-form checks, §3c meters, §4 T9b blocker rows,
  §5 pins, §6 next wake + failure branch, DIRT-STATE ERRATA.
- `docs/p3-wake-pack-1.md` §9.3 (chain-state block) — and §9.4/§9.5/§9.6 for the T9b row.

Method: all host reads via `git show HEAD:<path>` / `git grep HEAD` / `git ls-tree HEAD` /
`git cat-file blob HEAD:`; era reads object-level only (`git show 8369a016f:<path>`, submodule
checkout untouched); working tree never read as source (the one existence-count below is the
checklist-prescribed `ls` of the path-class `local_assets/` dir — contents never read, never
hashed, never copied); zero builds/launches. Disc paths never printed; local_assets path-class
only. Write-step HEAD `521b458`; commit-step HEAD re-resolved same-turn at commit step.

**Collision check:** target `docs/p3-t9b-reanchor-1.md` absent at HEAD and untracked (verified
same-turn). No sibling file touched — live sibling docs (incl. `p3-t9-post-land-anchors-1.md`,
`p3-t45-postland-1.md`, `p3-t7-arm-1.md`, `p3-eyeball-pack-1.md`) cited read-only.

## 0. Drift summary (brief authoring `593580d` → commit-step `88e4c48` → this doc `521b458`)

- **f82e564 REPIN-V11-SEAT CODE landed mid-lane** (34 non-docs paths: waiver header `93f0e5fa…`
  replaces `d4382fcd…`; 13 baseline v6 dirties landed → 0-dirt; v7 S/G/W + v8 R0/H + v9 VH/VP +
  v10 T1 + v11 M1 all in one commit). **Host/ diff 88e4c48..521b458 EMPTY** — drift since the
  brief's commit-step is docs-only (38 commits 88e4c48→684405a + 2e7eae8/23b251a/521b458).
- **v9 leg LANDED with v8** — `host/gx/vi_branch.mk`, `host/gx/vi_branch_driver.c`,
  `host/gx/vi_era_harness.h`, `host/gx/vi_slice_manifest.txt` are all in the f82e564 34-path list.
  Brief §12's "vi_branch.mk ABSENT ⇒ v9 leg unlanded" row is **STALE/ERRONEOUS** (the file exists
  at both 88e4c48 and 521b458; f82e564 is its last touch). The sibling post-land-anchors doc
  (`684405a`, HEAD-of-record at authoring) carried the same stale "v9 ABSENT" row — corrected
  here. P7's v9-overlap row is therefore **LANDED, zero-overlap-with-T9b-files confirmed**.
- f82e564 touched **3 of T9b's 5 own-path files** — `hg3_trial_seam.cpp` (H3 :53 comment + W7
  :64 retype + W3 :169), `include/ladder9_trial_prelude.h` (W2 fwd decl :102-104 + W4 decl
  :130-131), `include/ladder7_run_prelude.h` — plus `hg3_trial_test.cpp` NOT touched (verified).
  Post-v8 re-anchor of the seam/prelude needles is **SEAT-TIME-DUE** (not a paper claim).
- T9a brief `76ec006` landed mid-lane (ancestor YES); its §2 order-6 row is readable read-only.
- ERRATA-6 landed `00d449e` (§9.6 of wake-pack) — §9.1/§9.5's "ERRATA-6 in flight, uncommitted,
  eaa5d5d" claims are **SUPERSEDED**; meter-ledger tip = `00d449e`. T2 arm card landed `25ed29d`
  (§9.6) — T2 arm-card row no longer TBD-verify. 0-dirt re-verified (0 M + untracked build/ +
  scratch/ + sibling untracked docs).
- Sibling docs landed since the brief: `p3-t9-post-land-anchors-1.md` (684405a) — its per-row
  T9b verdicts are **re-verified here at HEAD 521b458**, not adopted from paper.
- **T9b remains NOT dispatch-ready**: P1/P2/P4 FAIL (pump flip 0, case5 arm 0 + HG3.290 absent,
  hg3 truth 63 < 85), P5 unresolvable (k4 receipts absent). Apply-anchors-doc-first stands.

## 1. Brief (`2c22284`) §3 precondition rows — re-anchored

| # | row | old-side (as authored) | new-side @HEAD `521b458` | status |
|---|---|---|---|---|
| P1 | 286 pump-flip CODE landed (286 CODE seat, sole flipper) | 0 sites ⇒ CODE-GATED | `git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/` = **0** (0 under host/input, 0 under host/gx) | **SEAT-TIME-DUE** — 286 CODE seat unlanded (the flipper); seat does not start |
| P2 | T9a landed (walk armed on structure) | `grep -cF 'new TAdSelectGameModeGC(tl_01);'` ==1 + HG3.290 block present | **0** (gen file); HG3.290 block **0** in host/ | **SEAT-TIME-DUE** — T9a unlanded (chain T6b→T7→T8→T9a); STOP-branch A stands |
| P3 | T9a chain marker (`p9_counted_scene_mint(5)`) | 0 post-T9a (promoted); 1 ⇒ branch B | **0** — inconclusive at HEAD (pre-T9a and post-T9a both read 0) | **SEAT-TIME-DUE** — T9a unlanded; not re-typeable from paper |
| P4 | T6b landed (serial continuity, cite-only) | hg3 truth ≥85 (intake 81/82→land 85/86); full serial illustrative 95/103/104/108/109 | `grep 'CHECK(' \| grep -vc '^[[:space:]]*#'` = **63** (label 64) | **SEAT-TIME-DUE** — T6b unlanded (chain T6b←T7←T8←T9a; front-chain rows 2–9 a3-fix…T5 all unlanded) |
| P5 | k4 serial continuity (T4 `P3-T4-SYNTH-1` + T5 `P3-T5-CAPTURE-1`) | k4 at T5 terminal receipt pin ∈ 12–14 envelope | receipts ABSENT: `docs/p3-t4-synth-1.md` ABSENT; `docs/p3-t5-capture-1.md` ABSENT; `host/gx/dl/gx_title_driver.cpp` ABSENT | **SEAT-TIME-DUE** — T4/T5 unlanded (wake-pack rows 8/9); STOP-not-fabricate; no corrected command exists |
| P6 | 285/286 papers landed | YES/YES @229ec69/056129a | **YES/YES** (merge-base --is-ancestor, same-turn) | **PAPER-PROVEN** (n286=8 pinned, C1 CLOSED — ledger ERRATA-2) |
| P7 | v8+v9 batch landed (post-v8 re-anchor) | v8 ⇒ re-anchor; v9 vi-harness zero overlap | v8 LANDED (f82e564; waiver 93f0e5fa; seam H3 :53 carrier present; `hg3_trial_test.cpp` NOT in f82e564's 34-path list ✓). **v9 LANDED** (vi_branch.mk/vi_branch_driver.c/vi_era_harness.h/vi_slice_manifest.txt in f82e564) — zero overlap with T9b files ✓ (vi_* ≠ T9b surface) | v8 portion **PAPER-PROVEN**; re-anchor of seam/prelude needles (seam :53/:169, prelude :102-104/:130-131) **SEAT-TIME-DUE** — v8 touched 3 of 5 T9b files; verify line-disjointness vs :53 at seat HEAD |
| P8 | waiver header landed state | `d4382fcd…` (pre-v8) → `93f0e5fa…` (post-v8) | `git cat-file blob HEAD:build/waivers/pso_assert_waivers.h \| shasum -a 256` = `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` | **PAPER-PROVEN** (post-v8 value; brief authoring-state `d4382fcd` row stale — C6/FLAG grammar) |
| P9 | driver 42 MUST-NOT | 42 | `grep -c 'CHECK('` in `gx_logo_driver.cpp` = **42** | **PAPER-PROVEN** |
| P10 | hg3 intake re-grep | 64 label (pre-T3 baseline) | `grep -c 'CHECK('` = **64** naive / **63** truth | **PAPER-PROVEN** for the intake figure; **SEAT-TIME-DUE** for the landing figure (intake + nT9b; nT9b UNPINNED — pinned at landing receipt) |
| P11 | submodule pin | `8369a016f…` | `git ls-tree HEAD -- external/pso-decomp` = `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | **PAPER-PROVEN** |
| P12 | needle inventory (typed-old-side re-grep; corrected forms `{97}`≥1 / `{95}`==0 / `0x20000000`==0) | seat-time | `{97}` **0** (gen + test + tree — T6b unlanded, expected); `{95}` **0** ✓; `0x20000000` **0** in `hg3_trial_test.cpp`/gen (note: `host/input/input_state.cpp:13` holds the era-data mask constant `0x20000000` — NOT the E-2 wrong form) | `{95}`/`0x20000000` **PAPER-PROVEN**; `{97}` ≥1 **SEAT-TIME-DUE** (T6b unlanded) |
| P13 | HG3 block-id collision scan | no collision (285–289 planned rows; 286 = pump-flip rung) | max landed block **HG3.284l** (74 distinct HG3.* in host/; HG3.290 absent); nothing landed to collide | **PAPER-PROVEN trivially**; seat-time re-scan still required at dispatch (nothing landed yet) |

**CONDITIONAL summary — unchanged verdict:** GO branch = P1≥1 + P2==1 + P3==0 + P4/P5 at-or-above
receipt pins + P7–P12 green. **STOP-branch A stands** (T9a unlanded: P2==0); **STOP-branch B
stands** (P1: pump 0); k4 (P5) unresolvable until T4/T5 land.

## 2. Brief (`2c22284`) §12 drift rows — re-anchored

| §12 row (as written) | live @521b458 | verdict |
|---|---|---|
| f82e564 REPIN-V11-SEAT CODE landed mid-lane (34 non-docs paths) | f82e564 ancestor YES; 34-path list verified; waiver `93f0e5fa…` (sha256 same-turn); 13 baseline dirties landed → 0-dirt | **CONFIRMED** (host/ diff 88e4c48..521b458 EMPTY) |
| P8 waiver datum @ commit-step HEAD = `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` | identical sha256 same-turn | **CONFIRMED** (authoring-state `d4382fcd…` row stale — do not re-read as authoritative) |
| P7 = v8 batch LANDED ⇒ [post-v8] needle re-anchor now SEAT-TIME DUE | v8 landed; seam H3 :53 + W3 :169 + W7 :64 retype + prelude W2/W4 decls all in f82e564 | **CONFIRMED** — re-anchor seam/prelude needles at seat HEAD (P7 row above) |
| vi_branch.mk ABSENT ⇒ v9 leg unlanded, P7 v9-overlap row = PARTIAL | vi_branch.mk **PRESENT** at 521b458 (blob bd7b6aab…; f82e564 is its last touch, diff 4 lines: DECOMP_SHA + include regime); vi_branch_driver.c/vi_era_harness.h/vi_slice_manifest.txt also landed | **STALE/ERRONEOUS — corrected**: v9 VH/VP leg LANDED with v8; overlap row = zero-overlap-with-T9b-files confirmed (vi_* ≠ T9b surface). P7 v9-overlap row is now LANDED, not PARTIAL |
| T9a brief landed mid-lane (76ec006) — §2 order-6 row now readable read-only | 76ec006 ancestor YES | **CONFIRMED** |
| pump flip-assign 0 / case5 arm 0 / hg3 label 64 / driver 42 re-verified identical @88e4c48 | identical @521b458 (0 / 0 / 64 / 42) | **CONFIRMED** |
| all cited shas (incl. f82e564 76ec006 fd16fac) merge-base --is-ancestor YES | YES/YES/YES same-turn | **CONFIRMED** (85f0124 334e77e 3818bf5 78eacf8 7940732 6c16996 f693125 457a1a7 5f75f60 229ec69 056129a 7329b6c 0e04f03 2230ba3 6e4163c 3370734 9b7a105 fe104dc 5f75f60 b14dbad 6ede866 00d449e 25ed29d all ancestor YES) |
| HARD CAP hit ⇒ commit PARTIAL with rows flagged | this doc is the pre-type; NOT a dispatch; no typing past the STOP branches | unchanged — no wake dispatches past §12 without re-verify (wake-pack §9.5) |

## 3. Checklist (`ee0a191`) re-anchored

### §3a synth-epi presence (path-class dir; contents never read)
| old-side | new-side @521b458 | status |
|---|---|---|
| 7 epi_*.gvm + 7 epi_*.slices.json + 1 epi_addrawlinetask_synth.prs = 15 (STOP-not-fabricate) | **15/15** (7 gvm + 7 slices.json + 1 prs — existence-count, same-turn) | **PAPER-PROVEN** (existence-count only; NOT committed — untracked working-tree artifacts; regeneration ONLY via synth-epi §4 doc-fenced script; never typed in-seat) |

### §3b typed-form checks
| check | old-side | new-side @521b458 | status |
|---|---|---|---|
| `game_mode_scene_instance = new TAdSelectGameModeGC(tl_01);` ==1 (landed case5 arm, era _Scenes.cpp:340-342 form) | 1 | **0** | **SEAT-TIME-DUE** — T9a unlanded (T6b→T7→T8→T9a chain) |
| `p9_counted_scene_mint(5)` expect 0 post-T9a (promoted); 1 ⇒ branch B | 0 | **0** (inconclusive — pre-T9a and post-T9a both read 0) | **SEAT-TIME-DUE** — T9a unlanded |
| `TAdStorySelectGC|802C4748` ==0 (naming wall, stop-9) | 0 | **0** | **PAPER-PROVEN** |
| `g9_reg_seq[g9_reg_n++] = this` ==1 (H5 seq-hook, ladder7_run_prelude.h) | 1 | **0** | **SEAT-TIME-DUE** — T3 unlanded (row 5) |
| `g9_reg_seq` in hg3_trial_seam.cpp ≥1 (H6 def side) | ≥1 | **0** | **SEAT-TIME-DUE** — T3 unlanded (row 5) |

### §3c meters (intake-greps-govern; landing figures SEAT-TIME-DUE)
| meter | old-side | new-side @521b458 | status |
|---|---|---|---|
| hg3_trial label = truth+1 | intake 64 / 63 | **64 naive / 63 truth** | **PAPER-PROVEN** (intake figure; landing = intake + nT9b, label +1, nT9b unpinned) |
| driver CHECK 42 UNMOVED | 42 | **42** | **PAPER-PROVEN** |
| g9_log cap 512 (landing-state) | 512 | **256 @:28** (`const char *g9_log[256]; int g9_log_n;`) | **SEAT-TIME-DUE** — T3 unlanded (row 5); flip 256→512 rides T3's land |
| run.sh EXIT=0 ×14 | 14 | **14** (grep count; rc=0 unverifiable zero-build) | **PAPER-PROVEN** for the count; rc=0 **SEAT-TIME-DUE** (zero-build) |
| prelude :66 `static void open_time_set_scene();` | exact | exact (line 66 unchanged) | **PAPER-PROVEN** |
| gen :133 S11 face `("open_time_set_scene", "void TAdMultiChgGameModeGC::open_time_set_scene() {",` | exact | exact (line 133 unchanged) | **PAPER-PROVEN** |
| hg3_trial_test.cpp :159 `    TAdMultiChgGameModeGC::open_time_set_scene();` | exact | exact (line 159 unchanged) | **PAPER-PROVEN** |
| era `TAdSelectGameModeGC::run_task()` :62-85 / `TAdSelectCurGC::run_task()` :125-192 @8369a016f | exact | :62 / :125 / :172 / :191 / :85 / :192 — all match (object-level @pin) | **PAPER-PROVEN** (era, unmoved by host drift) |
| era `_Scenes.cpp:340-342` case5 arm | exact | object-level @pin unchanged | **PAPER-PROVEN** (era) |
| menu suite 14/14 printf (file-grep 8 NOT the meter) | 14/14 printf; file-grep 8 | file-grep **8** (not the meter); printf unverifiable zero-build | printf **SEAT-TIME-DUE** — R-c row 3 (post-R-c = 14/14) |
| frames 24/24 · exit 37/37 · settled 25/25 | Δ0 | unverifiable zero-build | **SEAT-TIME-DUE** (Δ0 law; seat verifies) |
| loud-arm roster / H9 witness-retarget disclosed | T9a-landed-state | T9a unlanded — not re-anchorable now | **SEAT-TIME-DUE** — T9a unlanded |

### §4 T9b blocker rows (wake re-verify)
| row | old-side | new-side @521b458 | status |
|---|---|---|---|
| 286 pump-flip CODE landed (≥1 hit under host/input, zero under host/gx) | — | **0 sites** (0 under host/gx) | **SEAT-TIME-DUE** — 286 CODE seat unlanded (sole flipper; NEVER driver-side pump — census stop-5) |
| T9a landed (case5 arm ==1; HG3.290 block present) | — | **0 / 0** | **SEAT-TIME-DUE** — T9a unlanded (chain: T6b→T7→T8→T9a) |
| T6b landed (hg3 truth ≥85; receipt grep figure binds) | 85 | **63** (label 64) | **SEAT-TIME-DUE** — T6b unlanded; full serial illustrative 108/109 (post-T9a) — receipt grep figure binds (ERRATA-4 §D) |
| k4 serial continuity (T4 11/12 → T5 12–14; T7/T8/T9a/T9b move k4 ZERO) | 11/12→12-14 | receipt docs + `gx_title_driver.cpp` **ABSENT** | **SEAT-TIME-DUE** — T4/T5 unlanded (rows 8/9); any k4 drift = branch F |
| T8→T9a line landed (285/286 papers; n286=8 pinned, C1 CLOSED) | YES/YES | **YES/YES** | **PAPER-PROVEN** |

### §5 pins (zero-move; any move = branch D)
| check | old-side | new-side @521b458 | status |
|---|---|---|---|
| trio doc-row grep `c5dbc75d|d5ede9bb|0da56e92` ==4 | 4 | **4** (docs/p2-seq9-datum-1.md) | **PAPER-PROVEN** for the doc-row count; byte-exact trio re-hash (18011/29799/12082 B) **SEAT-TIME-DUE** (zero-build; files untracked/local) |
| L9 fnvs grep `40CAE59E|FC6DDD85|0D55D692|652A191B|1228EAD3` ==4 | 4 | **4** | **PAPER-PROVEN** for the doc-row count |
| L9S2_ grep in gx_logo_driver.cpp ==33 | 33 | **33** | **PAPER-PROVEN** |
| gitlink `164000 commit 8369a016f…` | 8369a016f | `8369a016f5f2ca900945c77e2c43a31989e13975` (160000) | **PAPER-PROVEN** |
| waiver `93f0e5fa…` (PRE==POST) | 93f0e5fa | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` | **PAPER-PROVEN** (any other move = Scott's OK; ERRATA-4 §F) |
| supply goldens sinbd `0x580CC3F5…` / hyouji_a `0x7818A36A…` / font `0xBD4DD1C8…` | byte-exact per receipt | doc-cite verified in tree (`docs/p2-font-f7-1.md:42`, `docs/p2-logo-e-supply-1.md:24-25`, `docs/p3-a3fix-absolutes-1.md:33`) | byte-exact re-hash **SEAT-TIME-DUE** (zero-build; contents untracked/local) |
| synth-epi artifact fnvs (15 staged files, synth-epi §2 table) | byte-exact per receipt | existence-count 15/15 (contents never read) | **SEAT-TIME-DUE** (zero-build; sibling `p3-supply-preflight-1.md` @a280bcd re-hashed the epi pair 0xBF714CAF3E3DABC3 — cite, don't re-type) |

### §6 next wake + failure branch
| row | old-side | new-side @521b458 | status |
|---|---|---|---|
| T9a green ⇒ arm T9b (334e77e §4 cite-only; no arm card for T9b) | no arm card (TBD-verify) | `docs/p3-t9b-arm-1.md` ABSENT (git log empty); all five banked-row arm-card paths ABSENT (t9a/t7/t8/t6b/t9b) | **PAPER-PROVEN** (ABSENT confirmed) |
| failure branch: `git status --porcelain \| grep -c '^ M'` == 0 | 0 | **0** (untracked build/ + scratch/ + sibling untracked docs only) | **PAPER-PROVEN** |
| DIRT-STATE ERRATA (13 M → 0 M + untracked build/) | 0 M | 0 M + untracked build/ + scratch/ | **PAPER-PROVEN** |

## 4. Wake-pack §9.3 rows — re-anchored

| row (§9.3) | old-side | new-side @521b458 | status |
|---|---|---|---|
| 0-dirt: 13 baseline dirties COMMITTED in f82e564 → expect 0 M + untracked build/ | 0 M | **0** (`git status --porcelain \| grep -c '^ M'` = 0; untracked build/bringup, build/gxdl, build/gxwindow, build/input, build/vi_branch + scratch/ + sibling docs) | **PAPER-PROVEN** |
| waiver `93f0e5fa…` (was d4382fcd pre-v8) | 93f0e5fa | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` | **PAPER-PROVEN** |
| RB_CANARY_MAX still 7 (gx_menu_driver.cpp :57) — a3-fix unlanded; no pack row may bump | 7 | **7** (`#define RB_CANARY_MAX 7` at :57) | **PAPER-PROVEN** (row-2/3 P4 rows stay conditional GO-branch at 8) |
| R-c: A88C5A36FCE92E31 == 0 | 0 | **0** in host/ (grep count 0; docs-only hits elsewhere) | **PAPER-PROVEN** |
| E2: 0.4964 == 0 (TI 0.2625/CANARY 0.6851 pending) | 0 | **0** (0.4964 / 0.2625 / 0.6851 all 0 hits in host/) | **PAPER-PROVEN** |
| hg3: 64 label / 63 truth (T3 unlanded) | 64/63 | **64 naive / 63 truth** | **PAPER-PROVEN** |
| g9_log cap 256 @:28 | 256 | **256** (`const char *g9_log[256]; int g9_log_n;`) | **PAPER-PROVEN** |
| driver CHECK 42 (UNMOVED) | 42 | **42** | **PAPER-PROVEN** |
| A88C5A36FCE92E31 == 0; gitlink HELD | 8369a016f | `8369a016f5f2ca900945c77e2c43a31989e13975` (160000) | **PAPER-PROVEN** |
| spawn_canary == 9 post-E1 (row 3 P8) | 9 | **7** call sites (387/388/393/394/395/396/397 + def at :357) | **PAPER-PROVEN** at pre-E1 state (row 3 P8 unlanded) |
| Banked post-§8 rows (T6b 5c9f4db+fd16fac+88e4c48+1fe277b / 1b2d13b; T7 e5adf7e+e13b9ca / 83c2d61; T8 4067bca+5916d96 / 83c2d61; T9a 76ec006+b14dbad / ee0a191; T9b 2c22284 / ee0a191) | ancestor YES | **YES/YES/YES/YES/YES** for all 11 shas | **PAPER-PROVEN** |
| No arm cards for banked rows | ABSENT | all 5 arm-card paths ABSENT (t9a/t7/t8/t6b/t9b) | **PAPER-PROVEN** |
| #432 OPEN | OPEN | unverified this turn (zero-build; no network fetch — sibling pr432-track rows cite it; not re-verified here) | **NOT-RECOMPUTED** |

## 5. Brief (`2c22284`) §8 battery/meter expectations — re-anchored

| meter | old-side (brief §8) | new-side @521b458 | status |
|---|---|---|---|
| hg3_trial | intake 64/63 (serial 85/86→95→103/104→108/109 illustrative) | **64 naive / 63 truth** (illustrative serial STALE — ledger ERRATA-2 corrected absolutes: 285 lands 72, 286 lands 80 (label 81), T6b +4 → 84, T7 +10 → 94, T8 +8 → 102, T9a +5 → 107, labels +1; deltas unchanged) | intake **PAPER-PROVEN**; landing figure (intake + nT9b, label +1) **SEAT-TIME-DUE** (nT9b unpinned — pin at landing receipt) |
| menu suite | 14/14 printf | file-grep 8 (NOT the meter); printf unverifiable | **SEAT-TIME-DUE** (R-c row 3) |
| driver CHECK | 42 | **42** | **PAPER-PROVEN** (Δ0 MUST-NOT) |
| run.sh | rc=0, 14×EXIT=0 | EXIT=0 count **14**; rc=0 unverifiable | count **PAPER-PROVEN**; rc=0 **SEAT-TIME-DUE** (zero-build) |
| g9_log cap | 512 (landing-state) | **256** @:28 (T3 unlanded) | **SEAT-TIME-DUE** (T3 row 5) |
| frames | 24/24 · exit 37/37 · settled 25/25 | unverifiable zero-build | **SEAT-TIME-DUE** (Δ0 MUST-NOT) |
| k4 | T5 terminal receipt pin (12–14 envelope, §5) | receipts ABSENT | **SEAT-TIME-DUE** (T4/T5 rows 8/9) |
| RB_CANARY_MAX | 12 (R-c final) | **7** @:57 | **SEAT-TIME-DUE** (R-c row 3) |
| T9a G-1/G-2/G-3 + SM-C1/C2 legs append-only, never re-armed | T9a-landed-state | T9a unlanded | **SEAT-TIME-DUE** (T9a) |

## 6. Brief (`2c22284`) §5 k4 continuity + §6 supply-gate + §7 pins + §9/§10/§11 — disposition

- **§5 k4 receipt-pin continuity**: receipts ABSENT (docs p3-t4-synth-1.md / p3-t5-capture-1.md /
  host/gx/dl/gx_title_driver.cpp). No corrected command exists. **STOP-not-fabricate** — k4 is
  pinned at the T4/T5 landing receipts (3818bf5 §1–§2); do NOT substitute a paper figure.
  Any k4 drift at seat = branch F (revert + ERRATA-6 row).
- **§6 supply-gate stop**: T9c +8 asks (supply-ask §SUPPLY-CURRENT row A-4, `78eacf8`) are NEVER
  synthesized into T9b — `AdDrawLineTask.prs` is the RelocatedFile class (0x4800 blob; size+fnv
  receipt, never through a GVM/GVRT walker — census stop-2/N4). T9b types zero pixel/color values.
  G-1 count-9→12 retarget + footage naming-wall settle + a3-fix = T9c's gate set. Ancestor YES.
  **PAPER-PROVEN** as the stop law; the +8 arrivals themselves are **SEAT-TIME-DUE** (T9c gates).
- **§7 pins** (trio `c5dbc75d…`/**18011 B** · capture `d5ede9bb…`/**29799 B** · canvas `0da56e92…`/**12082 B**;
  L9 fnvs; `L9S2_*` NEVER; gitlink; waiver 93f0e5fa-only-else-Scott-OK): doc-row greps verified
  (4/4/33/8369a016f/93f0e5fa) — byte-exact trio/fnv re-hash **SEAT-TIME-DUE** (zero-build).
- **§9 stops 1–9**: STOP branches verified (P1/P2/P4 FAIL); stop-8 needle-absence grammar — re-anchor
  from census/t9a quotes at seat HEAD.
- **§10 commit spec**: own-path list = `hg3_trial_test.cpp` (own block after T9a's) + prelude
  `run_task` decls (`ladder9_trial_prelude.h` + `ladder7_run_prelude.h`) + `hg3_trial_seam.cpp`
  (counter appends, line-disjoint vs `:53`) + `gen_ladder9_trial.py` + `ladder9_trial_glue.cpp`
  **iff** gen SRC extends (append-only, fail-loud re-cert) + landing receipt doc
  `docs/p3-t9b-land-1.md`. Claims==stat. Paper.
- **§11 HARD CAP 45 min**: at cap → commit PARTIAL, never push, never exceed 2 events. Paper.

## 7. NOT-RECOMPUTED / unverifiable rows (honest list)

- **run.sh rc=0** (zero-build; EXIT=0 count 14 only).
- **printf meters**: menu 14/14, frames 24/24 · exit 37/37 · settled 25/25 (zero-build; Δ0 law).
- **k4 receipt figures** (T4/T5 unlanded; receipts ABSENT — no corrected command).
- **#432 OPEN** (no network fetch this turn; cited via sibling pr432-track rows).
- **Byte-exact trio/supply-goldens re-hash** (zero-build; contents untracked/local — sibling
  supply-preflight-1.md @a280bcd re-hashed the epi pair 0xBF714CAF3E3DABC3; cite, don't re-type).
- **synth-epi 15/15 contents** (existence-count only; contents never read — zero-build).
- **hg3 landing figure** (intake + nT9b; nT9b unpinned — pin at landing receipt).
- **HG3.290 block / HG3.284l** — verified 0 / max landed (host/) — paper-only at this state; seat
  re-scans.

## 8. Verdict

**NOT dispatch-ready** (unchanged from the brief and the sibling anchors doc). T9b does not start
until: (a) 286 CODE seat flips `pso_input_pump_live` ≥1 under host/input (P1), (b) T9a lands
(case5 arm ==1, HG3.290 present, mint(5) promoted — P2/P3), (c) the serial reaches T6b-land truth
≥85 (P4), (d) k4 receipts resolve (P5), (e) P7 re-anchor verified at seat HEAD (v8 touched 3 of
5 T9b files). No wake dispatches past §12 without re-verify (wake-pack §9.5). This doc is the
pre-type; it commits nothing but itself.

Discipline: zero builds; submodule untouched @8369a016f; committed reads only; no -A/amend/push/kanban;
Scott Lowry identity; disc paths never printed; local_assets path-class only.
*Claims==stat: docs/p3-t9b-reanchor-1.md*
