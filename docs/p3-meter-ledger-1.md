# P3-METER-LEDGER-1 — combined suite-meter + pin ledger for tonight's queue (2026-11-30)

Card meter-ledger-1 (ZERO-BUILD, HEAD `dd0cf23` verified same-turn at write; submodule
`external/pso-decomp` gitlink `8369a016f` untouched, checkout never read as source).
Purpose: ~15 landed sheets each assert suite-meter expectations; nobody owned the COMBINED
trajectory. This doc reconciles all of them mechanically. T1's 61/64 mislabel (audit-3
erratum) proved these drift; every row below is grep-verified or cited with doc:line.

## 0. Measurement law (single source of truth for "64")

- **Truth meter** = run.sh printf / call-site CHECK count (`grep "CHECK(" | grep -v '^\s*#'`).
- **Label** = naive `grep -c "CHECK("` — includes the one `#define`-style decl line ⇒ label = truth + 1.
- **Live verification @HEAD `dd0cf23` (this turn):** `host/bringup/hg3_trial_test.cpp` naive grep =
  **64**, call-site = **63**. Baseline truth **63/63**, label **64**.
- Other suite meters are run.sh printf values, NOT grep of one file: menu 13/13, logo fixture
  13/13, logo-genuine 13/13, frames 24/24, frames+exit 37/37, settled pair 25/25 (grep of
  `gx_menu_driver.cpp` alone = 8 — do NOT use file grep for the menu meter).
- `driver CHECK total 42` = naive grep of `host/gx/dl/gx_logo_driver.cpp` (live-verified 42 @HEAD);
  brand-knob, R-d4, audit-4, landplan all agree — **no conflict** on 42.
- **Per-lane law (all sheets concur): intake grep governs.** Deltas are the durable claim;
  absolute numbers written against unlanded predecessors are estimates. Landing receipts state
  the grep figure.

## 1. Per-doc meter claims (machine-extracted)

| doc | suite | claim (delta / absolute) | cite |
|---|---|---|---|
| p3-t1-presheet-1 (LANDED c7f1ecf) | hg3_trial | 61→64 label (truth 60→63, +3 CHECKs); naive-grep baseline — audit-3 stamped label off-by-one | :203-205; audit-3 §drift |
| p3-landplan-1 | hg3_trial, menu | combined 63→66 (label 67), menu 13→14; baseline battery incl. driver 42, EXIT=0 ×14 | §5 :211-228 |
| p3-repin-426-4 (v7) | full battery | restated: hg3 63/63 · menu 13/13 · driver CHECKs 42 · HG2 270/270 · prs 16/16 · link 8/8 · AV-1 10/10 (0 delta; regen outputs move) | §5 :186-189 |
| p3-a3-fix-1 | all | hg3 64/64 label STAYS; menu leg count 13/13 UNCHANGED (values-only edit); frames 24/24+37/37, fixture 13/13, ladder 62/62, walk 26/26, input 17/17, prs 16/16, AV-1 10/10 STAYS; CMPR trio UNMOVED; decode anchors retype (32/34 slots → V-bitrep bank 40A37C89, box 8A580ADF, page A88C5A36) | :186, :194 |
| p3-rc-retype-1 + morning-pack §1/3 | menu | **13→14** (+1 two-source chrome-page fnv CHECK); RB_CANARY_MAX 11→12; hg3 Δ0 | mp :36; landplan :224 |
| p3-t2-presheet-1 | hg3_trial | adds ZERO CHECKs; meter stays 63; waiver-pin cite `d4382fcd` (era-of-cite, see §3 C6) | :316-318; mp :34 |
| p3-t3-presheet-1 | hg3_trial | **64→67 label (truth 63→66, +3)**; g9_log 256→512; glue manifest+fnv MOVES; 3 witness-text retargets | :343-344, :356-358 |
| p3-brand-knob-1 | logo suite | driver total **42 stays 42**; fixture 13/13, genuine 13/13, frames 24/24, exit 37/37, settled 25/25 UNMOVED (sega default); pins byte-exact expected | :3, :70, :91 |
| p3-t6-presheet-1 | hg3_trial | current 63/63 (grep 64−1); **T6a Δ0**; **T6b intake 66 → 70 (+4, label 71)**; glue fnv MOVES; title-walk vectors retarget MOVE (disclosed) | :194-199, :211-213 |
| p3-t4-presheet-1 | title suite | **new `title` subject** — SG-1..5 structural; CHECK count NOT pinned by sheet (landplan "est 10-20"); hg3 63/63 + menu 13/13 + frames 24/24 drift = stop-6 | :225-238, :276; landplan :227 |
| p3-t4b-presheet-1 | all | meters unmoved: hg3 63/63, menu 13/13, frames 24/24, settled 25/25 (intake cites stale vs queue — see §3 C3/C4; Δ0 basis-free) | :186-187 |
| p3-t5-census-1 | title | title +1-2 (blink ±0 + planted-wrong-texid canary) | landplan :228 |
| p3-input-live-1 / 285flip | hg3_trial | 285 carrier: NO new gate (Δ0); **286 flipper: hg3_trial_test.cpp EDIT (arm + L1/L2/L3 legs + canary) ⇒ +n286, n286 UNPINNED by any sheet** — see §3 C1 | :104-118, §5 :175-181 |
| p3-t7-presheet-1 | hg3_trial | baseline law `grep − 1`; T6b intake 66→70; **T7 +10 ⇒ 80/80 truth (label 81)**; seat re-counts | :130 |
| p3-t8-presheet-1 | hg3_trial | working tree 63/63 (grep 64); **T8a +3 / T8b +3 / T8c +2** from post-T7 landed baseline (intake re-greps; refuses absolute); glue fnv MOVES; menu cite "13/13 (R-c re-anchor pending)" = §3 C3 | :164-166, :187, :193 |
| p3-t9a-presheet-1 | hg3_trial | grep 64 = 63/63 @HEAD; **T9a +5** (G-1/G-2/G-3 + SM-C1/C2) from post-T8 landed baseline (intake governs); T8c G-8 case5 retarget; glue fnv MOVES | :116-118, receipt |
| p3-rd4-presheet-1 (LANDED ae03529) | logo | region CHECK stays 2, **total 42 unchanged**; zero pin moves (c5dbc75d/d5ede9bb/0da56e92 byte-exact receipts) | §6; receipt ae03529 |
| p3-l7p4-refix-1 (RC-L7P4) | logo | comment-only diff @:919 ⇒ **meter 13/13 identical**; TI 0.2625 / FLAT 0.6851 predicted print under V-bitrep; no decoder edit, no hash moves | :174; receipt eb77375 |
| p3-footage-reverify-1 / instrument-audit-1 | none | zero gate thresholds pinned by broken reader ⇒ **zero re-anchor cards owed** to a3-fix/brand-knob | receipts 2b1d93a/2d844a9 |
| p3-anchor-audit-4 §3 | all | lands-queue serial meter + brand-knob driver 42 ✓ + landplan §5 re-verified (grep 64→63/63, driver 42) | audit-4 §1-§3 |
| p3-seq9-drawgap-1 / 17ef3e4 | frames | settled pair 25/25 PASS (nearest acceptance); R-d4 rides datum §8 | receipts |

## 2. Sequence trajectory (§1 morning-pack order; truth meter, label = +1 in parens)

Constants across all rows unless stated: driver 42 · fixture 13/13 · genuine 13/13 · frames
24/24 · exit 37/37 · settled 25/25 · ladder7 62 · walk 26 · input 17 · prs 16 · HG2 270 · link 8 ·
AV-1 10 · EXIT=0 ×14 · composite `c5dbc75d`/18011B + capture `d5ede9bb`/29799B + canvas
`0da56e92`/12082B pinned. `n286` = 286 flipper's unpinned CHECK adds.

| # | seat | hg3 truth intake | hg3 truth landing (label) | menu | driver | logo suite | frames suite | title suite | other meter |
|---|---|---|---|---|---|---|---|---|---|
| 0 | @dd0cf23 now | 63 | 63 (64) | 13 | 42 | 13/13+13/13 | 24/24·37/37·25/25 | 0 | — |
| 1 | v7 seat | 63 | 63 (64) | 13 | 42 | UNMOVED | UNMOVED | 0 | regen/glue fnv MOVE; wave-2 6 units must go green |
| 2 | a3-fix | 63 | 63 (64) | 13 | 42 | 13/13 legs, wants V-bitrep | 24/24·37/37 (le5a3 canary keeps old-polarity bodies) | 0 | anchors retyped; CMPR trio UNMOVED |
| 3 | R-c reseat | 63 | 63 (64) | **13→14** | 42 | UNMOVED | UNMOVED | 0 | RB_CANARY_MAX 11→12; ±0 cells 21-24 @got[32] |
| 4 | T2 | 63 | 63 (64) | 14 | 42 | UNMOVED | UNMOVED | 0 | glue fnv MOVE; gen: print count +1 |
| 5 | T3 | 63 | **66 (67)** | 14 | 42 | UNMOVED | UNMOVED | 0 | g9_log 256→512; glue fnv MOVE; 3 witness texts retarget |
| 6 | brand-knob | 66 | 66 (67) | 14 | **42 stays 42** | 13/13·13/13·24·37·25 | UNMOVED | 0 | sega-default byte-ident; non-sega exit 37/37 + 7 SKIPPED lines |
| 7 | T6a | 66 | 66 (67) | 14 | 42 | UNMOVED (flag-0 wrapper byte-ident) | UNMOVED | 0 | gx_dl.mk link rows move (not a suite meter) |
| 8 | [bytes] T4 | 66 | 66 (67) | 14 | 42 | UNMOVED | UNMOVED | **new, k4 = TBC (sheet unpinned; landplan est 10-20)** | preview.sh +title subjects |
| 9 | T4b | 66 | 66 (67) | 14 | 42 | UNMOVED | UNMOVED | k4 (SKIPPED denominators identical) | — |
| 10 | T5 | 66 | 66 (67) | 14 | 42 | UNMOVED | UNMOVED | k4 + 1-2 | GX_TITLE_EXIT leg |
| 11 | 285flip (2 seats) | 66 | **66 + n286 (67 + n286)** | 14 | 42 | UNMOVED | UNMOVED | k4+ | 285 Δ0 (no new gate); 286 = test-edit arm+L1/L2/L3+canary |
| 12 | T6b | 66+n286 | **70 + n286 (71 + n286)** | 14 | 42 | UNMOVED | UNMOVED | k4+ | +4 CHECKs; glue fnv MOVE; title-walk vectors retarget |
| 13 | T7 | 70+n286 | **80 + n286 (81 + n286)** | 14 | 42 | UNMOVED | UNMOVED | k4+ | +10 (T7-1..8+C-1+C-2, arms may share) |
| 14 | T8a/b/c | 80+n286 | **88 + n286 (89 + n286)** | 14 | 42 | UNMOVED | UNMOVED | k4+ | +3/+3/+2; L9-1 roster 26→22; glue fnv MOVE |
| 15 | T9a | 88+n286 | **93 + n286 (94 + n286)** | 14 | 42 | UNMOVED | UNMOVED | k4+ | +5; T8c G-8 retarget (no meter add); glue fnv MOVE |

[seat-15/v8 candidate: repin-430-1 chains after v7, gitlink 8369a016f→da80bba99, suite meters
all Δ0, g8/g6s/waivers UNMOVED — not renumbered into this table per morning-pack addendum.]

**Truth column = `hg3 truth landing`; label column in parens is what raw `grep -c "CHECK("`
will print. Sheets writing "64/64", "67/67", "81" are in LABEL space; run.sh printf is TRUTH.**

## 3. Conflict rows (machine-detected; governing rule: **intake greps govern**, per-lane law)

| # | conflict | adjudication |
|---|---|---|
| C1 | **286 flipper vs T6b/T7 baseline**: T6 §3 numbers T6b intake = 66 "post-T3", but input-live §5 makes the 286 seat an hg3_trial_test.cpp EDIT (arm + L1/L2/L3 legs + canary) landing BEFORE T6b ⇒ intake = 66 + n286; n286 pinned by NO sheet | intake-greps-govern. Deltas hold (+4/+10/+8/+5); absolutes shift by n286. **Action: 285flip sheet must pin n286** (its landing receipt grep figure becomes T6b intake). T6/T7 already self-protect ("landing seat re-counts, receipt states grep figure"). |
| C2 | **T3 space mix**: T3 writes "hg3_trial 64/64 → 67/67" (label) while T1-erratum/audit-3 law says meter truth = 63→66 | intake-greps-govern + state space. Not a delta conflict: +3 agrees; T3's landing check `grep -c == 67` is correct in label space. |
| C3 | **menu cite staleness**: T8 (:193) and T4b (:187) STAY-assert "menu 13/13" while R-c lands menu **14** earlier in the queue | intake-greps-govern. R-c's +1 governs; T8/T4b promises are Δ0 — re-anchor their STAYS to "menu 14/14" at intake. No delta conflict. |
| C4 | **T4/T4b intake cites** "hg3 63/63" vs queue reality 66 (they land post-T3) | intake-greps-govern; their stop-6 drift check must run against intake grep, not the written 63. |
| C5 | brand-knob 42 vs R-d4 42 vs a3-impact/L7-P4 legs | **no conflict** — 4 witnesses (rd4 :281, brand-knob :3, audit-4 §1, live grep @HEAD) all 42; a3-fix keeps le5a3 canary old-polarity bodies so total 42 holds; l7p4-refix comment-only, denominators identical. |
| C6 | **waiver pin two values**: T2 cites `d4382fcd` untouched; STATUS records at-pin regen `93f0e5fa` ruled CORRECT-BY-LAW per v6 §5 (v6 seat commit carries it; header/status/sha256 files are among the 13 dirty v6 files) | v6 datum governs: current waiver pin = `93f0e5fa` era-of-v6; T2's cite was era-of-pin at its authoring. v8: B4 header+status byte-identical pin→tip ⇒ no waiver re-pin (repin-430-1). Seats must grep the landed header sha at intake, not the sheet's constant. |
| C7 | T7 label "80/80 (label 81)" vs raw arithmetic | consistent: 80 truth = label 81. No conflict; keep both in receipts per T7's own grammar. |
| C8 | a3-impact §4 "L7-P4 leg FAILS under consensus (0.4821 < 0.500)" vs RC-L7P4 verdict | l7p4-refix (landed, later authority) adjudicated: 0.4821 was the UNNORMALIZED proxy; V-bitrep real metric FLAT canary 0.6851 ≥ 0.500 ⇒ teeth INTACT, keep threshold with comment-only re-derivation cite. R-c/brand-knob seats: expect L7-P4 green, meter 13/13. |

## 4. Pin ledger — what legitimately MOVES vs every sheet's zero-move promises

**UNMOVED across the ENTIRE queue (every sheet promises; collision STOP on any move):**
composite `c5dbc75d…`/18011B · capture `d5ede9bb…`/29799B · canvas `0da56e92…`/12082B ·
L9-C2 `0x40CAE59E…` · L9-G1 pair `0xFC6DDD85…` · L9-H1 `0x0D55D692…` · L9-F1
`0x652A191B…`/`0x1228EAD3…` · L8-P3 `0x9361A125…`/`0x519212BF…` · supply goldens sinbd
`0x580CC3F5…` / hyouji_a `0x7818A36A…` / font `0xBD4DD1C8…` · submodule gitlink `8369a016f`
(only v7b/v8 seats may move it — paper lanes never) · run.sh 14×EXIT=0 · all non-hg3/non-menu
suite meters (ladder7 62, walk 26, input 17, prs 16, HG1 29, HG2 270, link 8, AV-1 10).

**LEGITIMATE MOVES (single table seats check against):**

| pin / meter | moved by | nature |
|---|---|---|
| `ladder9_trial_glue.cpp` regen manifest + fnv | T2, T3, T6b, T8, T9a (and v7/v8 regen) | gen edited ⇒ fail-loud drift guard re-certifies (AGENTS §2); NOT a collision |
| hg3_trial meter 63→66→(66+n286)→70+n286→88+n286→93+n286 | T3 +3, 286 +n286, T6b +4, T7 +10, T8 +8, T9a +5 | additive; intake grep governs each step |
| menu 13→14 | R-c (+1 two-source chrome-page fnv CHECK) | a3-fix itself Δ0 (values-only) |
| decode-anchor wants: bank/box/page fnv + 32/34 rc-retype slots + 13 G-cells + PACK flips | a3-fix (V-bitrep adoption), then R-c pastes §8.1 | re-anchor by law (§8.5: decoder code before anchor tables) |
| RB_CANARY_MAX 11→12 | R-c (GO-4) | in-code |
| g9_log cap 256→512 | T3 (H6) | in-code |
| witness texts HG3.279a/281e-b/281f | T3 retargets (semantics preserved) | expectation edits |
| title-walk note vectors | T6b retarget (disclosed); T4b/T8 append-only | expectation edits |
| L9-1 canary roster note 26→22; `g9_bgm_never_selected` leg | T8c | disclosed retargets |
| T8c G-8 case5 | T9a H9 | only expectation edit; no meter add |
| `gx_dl.mk` link rows + driver :90 stub→wrapper | T6a | byte-ident l6 vector; flag-0 proof grep in receipt |
| waiver header `d4382fcd`→`93f0e5fa` | v6 (LANDED ruling); v8 = NO further move | C6 above |
| gitlink `8369a016f`→`da80bba99` | v8 seat ONLY (post-v7-green conditional) | g8/g6s/waivers UNMOVED at tip |

## 5. Seat intake cards (3-line paste blocks; truth=printf, label=grep)

- **v7 seat**: meters @intake: hg3 63/63 (grep 64), menu 13/13, driver 42 — all Δ0; wave-2 6 units go green. MUST NOT move: c5dbc75d/d5ede9bb/0da56e92, L9S2_*, supply goldens, gitlink@8369a016f. MAY move: regen/glue fnv, typed needles.
- **a3-fix**: @intake hg3 63 (64), menu 13/13 leg-count, frames 24/24·37/37, fixture 13/13 — Δ0. MUST NOT: CMPR trio c5dbc75d/d5ede9bb/0da56e92, prs 16/16, ladder/walk/input. MAY: decode wants retyped (bank 40A37C89/box 8A580ADF/page A88C5A36, 32/34 slots, PACK 0xF6EEDEFF→0xBBBBBFFF, 0xA40000FF→0x000000B6), le5a3 canary bodies.
- **R-c reseat**: @intake menu 13/13 → land **14/14** (+1 chrome-page fnv CHECK); hg3 63 Δ0; driver 42. MUST NOT: logo/frames suites, c5dbc75d trio, gitlink. MAY: RB_CANARY_MAX 11→12, §8.1 V-bitrep anchor pastes; order law §8.5: after a3-fix landed.
- **T2**: @intake hg3 63 (label 64) Δ0; menu **14/14** post-R-c (not 13 — C3); all logo/frames Δ0. MUST NOT: c5dbc75d family, L9S2_*, waiver content (intake-grep current sha — C6). MAY: gen glue bytes+fnv (drift guard re-cert), gen: print count.
- **T3**: @intake hg3 63 → land **66 (label 67)** (+3, `grep -c`==67); menu Δ0; g9_log cap 256→512. MUST NOT: gx_logo_driver/gx_menu*/preview.sh (rd4 promise intact). MAY: glue fnv, 3 witness-text retargets, title witness flags retired.
- **brand-knob**: @intake driver **42 stays 42**, fixture/genuine 13/13, frames 24/24, exit 37/37, settled 25/25 all sega-default byte-ident; hg3 66 (label 67) Δ0. MUST NOT: any §6 pin (c5dbc75d trio, L9 fnvs, supply goldens) — any move = collision STOP. MAY: nothing (zero-pin-move promise).
- **T6a**: @intake hg3 66 (67) Δ0; logo/av1/menu/dl byte-green UNMOVED (link set grows, targets don't). MUST NOT: host/input/**, waiver header (PRE==POST), c5dbc75d family, gitlink. MAY: gx_dl.mk link rows, driver :90 stub→wrapper (flag-0 proof grep in receipt).
- **T4** [bytes-gated]: @intake hg3 66 (label 67 — NOT 63, C4), menu 14, driver 42, frames 24/24 — all Δ0. MUST NOT: those drift (stop-6). MAY: NEW gx_title_dl.h/gx_title_driver.cpp/preview subjects; title suite count k4 TBC — pin at landing receipt.
- **T4b**: @intake hg3 66, menu **14** (C3), settled 25/25 — Δ0 all; SKIPPED legs keep denominators identical. MUST NOT: gx_logo_driver.cpp (never opened). MAY: nothing meter-bearing.
- **T5**: @intake same Δ0 + title +1-2 (blink ±0 + wrong-texid canary), GX_TITLE_EXIT only. MUST NOT: hg3/menu/logo/frames. MAY: title suite grows.
- **285flip (2 seats)**: 285 carrier Δ0 (no new gate, heap_supply byte-ident); **286: land hg3 = 66 + n286 (label +1); n286 must be pinned in this receipt — it becomes T6b's intake baseline** (C1). MUST NOT: ladder7_seam.cpp, host/input/**, bringup.mk, pins. MAY: hg3_trial_test.cpp legs, pump_live flip.
- **T6b**: @intake **re-grep** — expected 66 + n286 (label 67 + n286) — land **+4 ⇒ 70 + n286 (label 71 + n286)**; G-2/G-3 may share arms, receipt states grep figure. MUST NOT: driver 42, c5dbc75d family, gitlink. MAY: glue fnv, gx_dl.mk rows, title-walk vector retargets.
- **T7**: @intake re-grep (expected 70 + n286) → land **+10 ⇒ 80 + n286 (label 81 + n286)**. MUST NOT: host/input/**, a3 files, L9S2_*, c5dbc75d, run.sh/preview.sh/gx_dl.mk. MAY: t6 G-3 {95}→{97} correction rides same edit.
- **T8a/b/c**: @intake re-grep (expected 80 + n286) → land **88 + n286 (label 89 + n286)** (+3/+3/+2; sheet refuses absolutes vs unlanded T7). MUST NOT: a3-fix file set, v6 seat files, host/input/**, c5dbc75d trio, menu zone. MAY: glue fnv, L9-1 roster note, g9_bgm_never_selected retarget.
- **T9a**: [post-v7][after-T8] @intake re-anchor ALL hunks + re-grep (expected 88 + n286) → land **93 + n286 (label 94 + n286)** (+5). MUST NOT: c5dbc75d family, L9S2_*, a3-fix files, synth-epi artifacts. MAY: glue fnv, T8c G-8 case5 retarget (only expectation edit).

## 6. Open items this ledger cannot close (flagged, not invented)

1. **n286 unpinned** — only 285flip's landing receipt can; T6b/T7/T8/T9a absolutes inherit it.
2. **k4 (title-suite CHECK count) unpinned** — T4 sheet declared SG-1..5 legs, not a denominator.
3. p3-t5-census-1 declares no hg3/menu delta (planning doc) — row kept at Δ0 per landplan.
4. seq8-restamp + a3-rb-integration lanes: no landed meter claims as of HEAD dd0cf23
   (footage-reverify restamp list = doc numerics only, zero gate effect).

Discipline: zero builds; submodule untouched @8369a016f; working tree never read (13 dirty v6
files); all counts via `git show HEAD:<path> | grep`; no kanban; Scott Lowry identity; no
-A/amend/push; own-path add exactly docs/p3-meter-ledger-1.md; disc paths never printed.
Claims==stat: docs/p3-meter-ledger-1.md

## ERRATA (2026-11-30 19:45, rd-seq flag + two-source verify)

- Rows §1/11 + §5 card "285 Δ0" WRONG: 285flip machine-counts its own landing at grep 70 = meter 69/69 (docs/p3-285flip-1.md :194-197, :228 — six typed CHECKs in H1-H5). Truth: 285 = +6 (66 -> 72 label 73), and 286 adds its own n286 on top. Affected absolutes from row 11 onward: T6b intake 72+n286, T7 82+n286, T8 90+n286, T9a 95+n286 (label +1 each; deltas hold — intake-greps-govern unchanged). n286 pinning duty unchanged (286flip lane carries it in its brief).
- Corroborated independently by docs/p3-rd-seq-1.md §2 trajectory (63->66->72->72+n286->76+n286->86+n286). Integrator append, zero builds. Claims==stat: docs/p3-meter-ledger-1.md

## ERRATA-2 (2026-11-30 19:55, 286flip landing a8496e7 + integrator recompute)

- 286flip PINS n286 = 8 (6 goldens + 2 canaries, machine-count in its §3) — C1 CLOSED. ERRATA-1 above left T7/T8/T9a absolutes omitting T6b own +4; corrected trajectory truth: 285 lands 72, 286 lands 80 (label 81), T6b +4 -> 84, T7 +10 -> 94, T8 +8 -> 102, T9a +5 -> 107 (labels +1 throughout). Deltas all unchanged; intake-greps-govern unchanged.

## ERRATA-3 (t23-intake 4528773): T3 delta is +4 CHECKs not +3 — its typed T-d block contains 4 call-sites (sheet/ledger/rd-seq row inherit correction: post-285 72 -> T3 lands 76; downstream +4-not-3 shifts T6b intake to 80(+n286=88 after 286)... recompute at seat intake per governing law; deltas-authoritative, these absolutes illustrative). Also T3 H1 as-written chs2 needle count==0 at HEAD: adopt T2 §9.3 [post-v5] text (documented there). Integrator append; Claims==stat: docs/p3-meter-ledger-1.md
