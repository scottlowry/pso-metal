# P3-METER-LEDGER-1 — combined suite-meter + pin ledger for tonight's queue (2026-11-30)

Card meter-ledger-1 (ZERO-BUILD, HEAD `712618b` verified same-turn at write; submodule
`external/pso-decomp` gitlink `8369a016f` untouched, checkout never read as source).
Purpose: ~15 landed sheets each assert suite-meter expectations; nobody owned the COMBINED
trajectory. This doc reconciles all of them mechanically. T1's 61/64 mislabel (audit-3
erratum) proved these drift; every row below is grep-verified or cited with doc:line.

## 0. Measurement law (single source of truth for "64")

- **Truth meter** = run.sh printf / call-site CHECK count (`grep "CHECK(" | grep -v '^\s*#'`).
- **Label** = naive `grep -c "CHECK("` — includes the one `#define`-style decl line ⇒ label = truth + 1.
- **Live verification @HEAD `712618b` (this turn):** `host/bringup/hg3_trial_test.cpp` naive grep =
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
| p3-t1-presheet-1 (LANDED ba3a7a4) | hg3_trial | 61→64 label (truth 60→63, +3 CHECKs); naive-grep baseline — audit-3 stamped label off-by-one | :203-205; audit-3 §drift |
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
| p3-rd4-presheet-1 (LANDED bf5785c) | logo | region CHECK stays 2, **total 42 unchanged**; zero pin moves (c5dbc75d/d5ede9bb/0da56e92 byte-exact receipts) | §6; receipt bf5785c |
| p3-l7p4-refix-1 (RC-L7P4) | logo | comment-only diff @:919 ⇒ **meter 13/13 identical**; TI 0.2625 / FLAT 0.6851 predicted print under V-bitrep; no decoder edit, no hash moves | :174; receipt caa5214 |
| p3-footage-reverify-1 / instrument-audit-1 | none | zero gate thresholds pinned by broken reader ⇒ **zero re-anchor cards owed** to a3-fix/brand-knob | receipts 4fbb370/04264d6 |
| p3-anchor-audit-4 §3 | all | lands-queue serial meter + brand-knob driver 42 ✓ + landplan §5 re-verified (grep 64→63/63, driver 42) | audit-4 §1-§3 |
| p3-seq9-drawgap-1 / 17a6e7e | frames | settled pair 25/25 PASS (nearest acceptance); R-d4 rides datum §8 | receipts |

## 2. Sequence trajectory (§1 morning-pack order; truth meter, label = +1 in parens)

Constants across all rows unless stated: driver 42 · fixture 13/13 · genuine 13/13 · frames
24/24 · exit 37/37 · settled 25/25 · ladder7 62 · walk 26 · input 17 · prs 16 · HG2 270 · link 8 ·
AV-1 10 · EXIT=0 ×14 · composite `c5dbc75d`/18011B + capture `d5ede9bb`/29799B + canvas
`0da56e92`/12082B pinned. `n286` = 286 flipper's unpinned CHECK adds.

| # | seat | hg3 truth intake | hg3 truth landing (label) | menu | driver | logo suite | frames suite | title suite | other meter |
|---|---|---|---|---|---|---|---|---|---|
| 0 | @712618b now | 63 | 63 (64) | 13 | 42 | 13/13+13/13 | 24/24·37/37·25/25 | 0 | — |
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
4. seq8-restamp + a3-rb-integration lanes: no landed meter claims as of HEAD 712618b
   (footage-reverify restamp list = doc numerics only, zero gate effect).

Discipline: zero builds; submodule untouched @8369a016f; working tree never read (13 dirty v6
files); all counts via `git show HEAD:<path> | grep`; no kanban; Scott Lowry identity; no
-A/amend/push; own-path add exactly docs/p3-meter-ledger-1.md; disc paths never printed.
Claims==stat: docs/p3-meter-ledger-1.md

## ERRATA (2026-11-30 19:45, rd-seq flag + two-source verify)

- Rows §1/11 + §5 card "285 Δ0" WRONG: 285flip machine-counts its own landing at grep 70 = meter 69/69 (docs/p3-285flip-1.md :194-197, :228 — six typed CHECKs in H1-H5). Truth: 285 = +6 (66 -> 72 label 73), and 286 adds its own n286 on top. Affected absolutes from row 11 onward: T6b intake 72+n286, T7 82+n286, T8 90+n286, T9a 95+n286 (label +1 each; deltas hold — intake-greps-govern unchanged). n286 pinning duty unchanged (286flip lane carries it in its brief).
- Corroborated independently by docs/p3-rd-seq-1.md §2 trajectory (63->66->72->72+n286->76+n286->86+n286). Integrator append, zero builds. Claims==stat: docs/p3-meter-ledger-1.md

## ERRATA-2 (2026-11-30 19:55, 286flip landing 056129a + integrator recompute)

- 286flip PINS n286 = 8 (6 goldens + 2 canaries, machine-count in its §3) — C1 CLOSED. ERRATA-1 above left T7/T8/T9a absolutes omitting T6b own +4; corrected trajectory truth: 285 lands 72, 286 lands 80 (label 81), T6b +4 -> 84, T7 +10 -> 94, T8 +8 -> 102, T9a +5 -> 107 (labels +1 throughout). Deltas all unchanged; intake-greps-govern unchanged.

## ERRATA-3 (t23-intake 8fd4047): T3 delta is +4 CHECKs not +3 — its typed T-d block contains 4 call-sites (sheet/ledger/rd-seq row inherit correction: post-285 72 -> T3 lands 76; downstream +4-not-3 shifts T6b intake to 80(+n286=88 after 286)... recompute at seat intake per governing law; deltas-authoritative, these absolutes illustrative). Also T3 H1 as-written chs2 needle count==0 at HEAD: adopt T2 §9.3 [post-v5] text (documented there). Integrator append; Claims==stat: docs/p3-meter-ledger-1.md

## ERRATA-4 (2026-12-01, post-stop-3 trajectory fold; v8 seat MID-FLIGHT — expectations, not receipts. ZERO-BUILD append at HEAD `02ac575` verified same-turn; submodule @`8369a016f`; working tree never read (sibling v8 dirt as found); all counts `git show HEAD:<path> | grep`; 22 cited shas + 11 cited doc paths re-resolved at HEAD same-turn.)

### A. v8 seat row (successor to §2 row 1; the bracketed "seat-15/v8 candidate" note and the §4 row "gitlink `8369a016f`→`da80bba99` | v8 seat ONLY" are SUPERSEDED — v8 does NOT move the gitlink: `ef9e6d8` lands at @`8369a016f`, `01508f3` §4 lists gitlink MUST-NOT-move, bump = morning-pack §8 row B only, target `4792e06d5a` per `2a1b37d`, HELD until #432 land-or-die per `0e04f03`.)

Expected meters **UNCHANGED Δ0** vs v7b §5 / 426-6 §7 (carried VERBATIM — "no new legs"): hg3 63 (grep 64 — re-verified both figures at HEAD this turn) · menu 13/13 · driver 42 · ladder6 18/18 · ladder7 62/62 · input 17/17 · every other §2-constant meter UNMOVED. H/R0 are linkage/shape retypes, not CHECK-count moves — one grep-level reason per new typed item (all counts @HEAD this turn):
- **H1/H1a** `hg3_heap_supply.cpp` :39-45 / :5-7 — wraps the two EXISTING thin defs in `extern "C"` + comment honesty rewrite; file contains **0** `CHECK(` tokens at HEAD ⇒ no leg added.
- **H2/H3** `hg3_walk_seam.cpp:62` / `hg3_trial_seam.cpp:53` — decl byte-kept, comment-only retype; both seam files **0** `CHECK(` at HEAD.
- **H4** `pso_input.h:69-70` — header decl param retype `void*`→`ControllerInputContext*`; header **0** `CHECK(`; input meter's home `input_test.cpp` is NOT in the 426-6 §6 file surface ⇒ 17/17 untouched.
- **R0** `ladder6_tex_prelude.h:110-115` — decl param retype u8→s32; header **0** `CHECK(`; 18/18 + 62/62 are stop-3 §2 real-binary receipts (`e367f59`), not new legs.
- Legit moves in the same batch: regen/glue fnv (§4 table), `input_slices.sha256` wholesale rewrite via pump regen (426-6 §6 step-9 + §9(ii)), landing of the 13 dirty v6 files incl. waiver header `93f0e5fa` in ONE disclosed commit (morning-pack §8 row 1, `34a0c8c`). GATE: 426-6 §5 linked probe GREEN before run.sh battery (stop-35; `-fsyntax-only` never substituted).

### B. T3 row — slice_fn needle corrections per `docs/p3-t3-presheet-1.md` §7 E1–E8 (`02ac575`); meter delta UNAFFECTED (+4 stays +4 — needles are regen guards, not CHECK legs)

- **SUPERSEDED (struck, retained)**: §1 T3 row "64→67 label (truth 63→66, +3)", §2 row 5 landing "66 (67)", §4 meter row "T3 +3", §5 T3 card "land **66 (label 67)** (+3, `grep -c`==67)". Post-stop-3 truth: **+4** (ERRATA-3 `b591551`) → land **truth 67 / label 68** (morning-pack §8 row 5; `01508f3` §1 "67/68 queue-expected" grammar). g9_log 256→512 stays T3's (cap 256 re-verified @HEAD `hg3_trial_seam.cpp:28-29` this turn).
- **SUPERSEDED**: pre-errata needles `:152`/`:158` (`TUnk_804EE470::…` ctor sig / `new TUnk_804EE470(tl_clipout);`) — **dead @`8369a016f`** (0 hits tree-wide); `slice_fn` matches FULL line, gen `sys.exit`s unless count==1 ⇒ T3-as-written dies at **regen-before-link**. Replacements (E2/E3, count-1 each @pin): `TTitleLogo::TTitleLogo(TObject *parent) : TObject(parent) {` (`TitleTextures.cpp:51`, must_contain tightened `parent;`→`owner = parent;` :52) and `"new TTitleLogo(tl_clipout);"` (`TTitleScene.cpp:340`; `new TTitleLogo(` tree-wide 1).
- **NEW third dead must_contain (E4)**: pre-errata `:160` `TLobby::`-qualified needle count **0** @pin → era text is now the FREE fn: `"new TScreenFadeIn(tl_fade, destroy_download_server);"` (`TTitleScene.cpp:365` count 1; def `:222` count 1).
- **E5 witness/carrier updates (expands §5 T3 card's "3 witness-text retargets")**: 282a/282c become `ts->overlay_layer->owner == tl_clipout` (`TObject*`, needle-not-line cite — file under concurrent v8 edits); `void *unk_1C` slot → era-real `TObject *owner` (`TTitleLogo.h:12`), LP64-widening disclosure obsolete at tip; §3.2 stub → free-fn def; tip ctor span `:321-367`. **E6**: every §2.1 sig/must_contain/data line byte-verified count==1 @pin (13-row table); `title_scene_instance` emit_data DROPPED per t23 §3 EV-4 (T2 first-lander).
- **E8**: seat-ready **HOLD unchanged** — E1–E6 clear the needle class only; typing still gated by t23 §4/§5 (T2 landed, v7b/wave-2 green, bringup.mk re-anchor). Not GO from §7 alone.

### C. a3-fix row — canary framing superseded

- **SUPERSEDED (struck, retained)**: "RB_CANARY_MAX 11→12" as written in §1 rc-retype row, §4 table row, §5 R-c card MAY. Truth (`dd560ff` §2 + `3ba229c` §4 via morning-pack row 2): value @HEAD **7** (`gx_menu_driver.cpp:57` re-verified this turn: `#define RB_CANARY_MAX 7`); **a3-fix E1 lands 7→8** (id 8 = CA-A3-2); **R-c lands final 12**.
- Driver **42 stays** (CA-A3-1): naive grep re-verified **42** @HEAD this turn; l7p4-refix comment-only diff at :919 keeps denominators byte-identical; brand-knob cite line-shifts below :919 are cite-updates, NOT pin moves (`dd560ff` §2, `2897ed4` §1).
- Order: a3-fix GO only after baseline links — v8 rules baseline red-at-link (§E) ⇒ a3-fix rides AFTER v8 lands; its class-2 input-leg exposure (`06caa1e` §2 row/§3-2) is closed by v8 H4. Δ0 intake→landing unchanged (values-only edit).

### D. T45b landing rows (`01508f3`; supersedes §2 rows 8–10 absolutes, deltas unchanged)

- At T4-synth-subset / T5-capture seats: hg3 truth **67 / label 68** queue-expected (63 + T3's +4; 285/286 flips are NOT in morning-pack §8 rows 1–10 — if routed before, absolutes shift, deltas hold, receipt states grep figure); menu **14/14**; driver 42; frames 24/24 · exit 37/37 · settled 25/25. T4/T5 add ZERO hg3 CHECKs ⇒ intake == landing for those meters.
- **k4**: §2 rows 8/10 "TBC (sheet unpinned; landplan est 10-20)" **SUPERSEDED** → k4 = **0** @HEAD (title files absent, preview.sh zero title hits, `gx_dl.mk` zero `title:` target — `01508f3` §1 verified at `2a1b37d`); T4-synth-subset lands **11 or 12** (§6 OQ-1; PINNED at landing receipt); T5-capture **+1–2** ⇒ **terminal k4 pinned at the T5 receipt**.
- Precondition both cards (stop-2): v8 landed + 426-6 §5 probe GREEN at seat HEAD — baseline does not link without v8 (§E).

### E. Baseline-red-at-link datum — every Δ0 claim above is LANDING-STATE-RELATIVE

`e367f59` + `ef9e6d8` §0: HEAD+13dirty WITHOUT v7/v7b/v8 hunks does NOT link — compile dies first (15 .o fatal at @new dolphin edges) AND both link classes are pin-driven/hunk-independent (nm receipts: `hg3_heap_supply.o T __Z9mem_allocj` vs `hg3_walk_seam.o U _mem_alloc`; `input_test.o U …Pvi` vs `input_pump_glue.o T …P22ControllerInputContexti`). All "Δ0" assertions in this ledger therefore read "Δ0 relative to the v8-landed, probe-green state." **Intake greps govern — §0 law reaffirmed, unchanged.**

### F. Pin-bump batch (`2a1b37d`) meter effects + waiver law

- Meter effects: all suite meters **Δ0 EXCEPT regen/glue fnv MOVE** (pinbump §3(e); g6s/l8 waiver class UNMOVED per 430-1); 1 event/cap 2; full run.sh once; rides seat-clear post-v8, NEVER concurrent. Pump stops at §4 STOP-1 **Class-R** (`controller_stuff`→`update_controller_input` rename + non-lexical body retypes = re-basing pairs NEXT batch, not this bump) ⇒ bump-batch expectation stays "5/6 gens green + pump at stop-1".
- Waiver law restated (supply §B `78eacf8`, `01508f3` stop-7): **any hash move beyond `93f0e5fa` needs Scott's explicit OK**.
- **FLAG FOR INTEGRATOR (facts + flag; NOT adjudicated here)**: C6 rules current waiver pin = `93f0e5fa` per "v6 (LANDED ruling)", but `01508f3` §1 observes the committed header **@HEAD = `d4382fcd…`** — re-verified this turn: `git show HEAD:host/bringup/waiver-header.sha256` = `d4382fcd0659357f283e675726c1076338e909550c067513459280025e9f0eee`. `93f0e5fa` exists ONLY as dirty-v6 working-tree content + the stop-3 B4 byte-exact regen receipt (`e367f59` §1); it becomes HEAD content when v8's one disclosed commit lands the 13. Operating rule both sheets already apply: pre-seat HEAD governs (`d4382fcd`), post-v8 seats grep `93f0e5fa`; t45b stop-7/§4 treat BOTH shas as MUST-NOT-move at their moment. The §4 waiver row's "LANDED" wording is landing-state-relative in the §E sense — integrator to confirm whether it should read "ruled; lands with v8".

Discipline: zero builds; submodule checkout+gitlink untouched @`8369a016f`; working tree never read; no kanban; Scott Lowry identity; no -A/amend/push; own-path append-only exactly docs/p3-meter-ledger-1.md; disc paths never printed; local_assets path-class only. Claims==stat: docs/p3-meter-ledger-1.md

## ERRATA-5 (2026-12-01, seat-4 v7–v10 batch confirmation + brief-set index. ZERO-BUILD append at HEAD `9e937b8` verified same-turn; submodule gitlink `8369a016f` ls-tree same-turn, checkout untouched; working tree never read (sibling dirt as found); all counts `git show HEAD:<path> | grep`; 14 cited shas ancestor-verified same-turn.)

### A. Seat-4 (v7–v10 batch) meter expectations: UNCHANGED vs v7b §5 / v8 §5

- **Machine proof, batch-level:** the 12 relevant commits (`1190de7` v10, `d97ccb5` closure-verify, and all 10 brief commits in §C) carry **zero non-docs files** (`git show --name-only` × 12, docs-filtered — empty set) ⇒ no CHECK-count move exists anywhere in the v10/v10b/brief paper surface.
- **What v10/v10b add (spot-checked on disk read-only; worktree blob == HEAD blob, zero diff):** single commit `1190de7`, 2 files, Claims==stat — `docs/p3-repin-426-8.md` + `docs/p3-repin-426-8-closure.sh`; **0** `CHECK(` tokens in either blob @HEAD. Sole code-face hunk = **T1**: new shim header `host/bringup/include/dolphin/mtx/GeoTypes.h` (era-verbatim typedefs `GeoTypes.h:11-23`, pure type decls — same 0-CHECK header class as ERRATA-4 §A H4/R0 rows). **No mk flag changes:** v10 §5 :140 "Everything else (S3–S5, G, W, R0/H, VH/VP, regen, linked probe) rides v7–v9 as printed" — S5 stays its already-typed row.
- **Probe v3 adds NO new CHECKs to any suite:** leg-0 (closure gate) + per-mk-line gx_dl legs are bash compile/link run legs, not test-suite `CHECK(` call-sites.
- **Baseline re-verified @`9e937b8` this turn:** hg3 grep **64** (truth 63), driver **42**, `gx_menu_driver.cpp` file-grep **8** (menu meter stays run.sh printf 13/13 — §0 law). All §2 constants and every ERRATA-4 Δ0 row stand verbatim. Landing-state-relativity (§E) unchanged: these remain expectations, not receipts.

### B. Gate-grammar delta: seat-4 gate = probe v3 REPLACES probe v2 (pointer rows only, no restatement)

| pointer | content |
|---|---|
| `docs/p3-repin-426-8.md` §3 | probe v3 = v9 §4 text VERBATIM + leg-0 closure gate + per-mk-line gx_dl legs; §6 stop **#37** (leg-0 RED = #37 by construction) |
| `docs/p3-repin-426-8-closure.sh` | leg-0 script: `bash -n` rc=0; RED teeth pre-land, GREEN 0/78 at v10-state (§4 receipts) |
| `docs/p3-repin-426-7-seat-stop-1.md` | probe v2 STOP datum (`807c1c5`): legs 1–5 GREEN incl vi, leg 6 gxdl GC_Mtx RED; **typed set STANDS** |
| `docs/p3-closure-verify-1.md` (`d97ccb5`) | CONVICT vs HEAD shim surface (v10 absent at lane time); G1+G2 classes BOTH appear in v10 §1 as v7-shim-provided ⇒ §4 re-check duty satisfied: verdict reads CONFIRM-with-convictions-on-prior-sheets; non-dolphin sweep CLEAN |

Every prior gate cite reading "426-6 §5 linked probe" / probe v2 (incl. ERRATA-4 §A GATE line, §D stop-2, and §5 T3/T4 cards) now resolves through this row to **probe v3**; nothing else in those rows changes.

### C. Brief-set index — seat rungs banked behind the v7–v10 batch (all shas `merge-base --is-ancestor` = YES @`9e937b8`, same-turn)

| seat rung | brief doc | commit(s) | status |
|---|---|---|---|
| a3fix | `docs/p3-a3fix-seat-brief-1.md` | `fe104dc` + `c620ec4` | landed; **`fe104dc` is the race-swept 2-file commit** → `docs/p3-race-errata-1.md` (`9b7a105`); 1b = own-path drift append |
| rc | `docs/p3-rc-seat-brief-1.md` | `6c4dbda` | landed |
| t2 | `docs/p3-t2-seat-brief-1.md` | `49c7d30` | landed |
| t3 | `docs/p3-t3-seat-brief-1.md` | `abb0be2` + `9e69f49` | landed; **T-d HOLD** stands (1b re-affirms; §6 precheck grammar) |
| bk | `docs/p3-bk-seat-brief-1.md` | `731c463` | landed |
| t6a | `docs/p3-t6a-seat-brief-1.md` | `fe104dc` (content pre-staged via race) + `9d68c8e` | landed; same `fe104dc` race pointer as a3fix row |
| t4 | `docs/p3-t4-seat-brief-1.md` | `2d1398b` | landed; dispatch gated on v8-land + probe-v3-green preconditions (§8 row 8) |
| t5 | `docs/p3-t5-seat-brief-1.md` | `9e937b8` | landed (= ledger-write HEAD); CONDITIONAL dispatch only after T4 lands |

All brief commits are docs-only (per §A machine check) ⇒ none moves any meter in this ledger; intake cards §5 stand unmodified.

### D. Rows requiring NO adjudication (explicit)

- **k4**: ERRATA-4 §D stands verbatim — 0 @HEAD, T4 receipt pins 11-or-12, T5 receipt terminal. v10/v10b and all briefs add zero title-suite CHECKs.
- **T-d**: HOLD unchanged (`abb0be2` §6 + `9e69f49`); the v7–v10 batch types nothing touching SystemSaveData shape.
- **T6b**: intake re-grep law + own +4 delta unchanged; v10 adds zero hg3 CHECKs ⇒ no new baseline shift for T6b.

### E. Stamp

HEAD `9e937b8` (same-turn; commit-step HEAD disclosed in commit message if drifted by sibling lanes).

Discipline: zero builds; submodule checkout+gitlink untouched @`8369a016f`; working tree never read; sibling-owned docs (p3-repin-426-8, p3-wake-pack-1, STATUS, p3-era-color-bytework-1) read-only, stayed out; no kanban; Scott Lowry identity; no -A/amend/push; own-path append-only exactly docs/p3-meter-ledger-1.md; disc paths never printed; local_assets path-class only. Claims==stat: docs/p3-meter-ledger-1.md

## ERRATA-5-ADD (2026-12-01, one-line fold, ZERO-BUILD)
- **T-d**: HOLD → **PRE-TYPED** — `docs/p3-td-presheet-1.md` (`b6bc58c`+`c1cfd28`) §5 verdict: single HG3.282 golden+canary insertion block, 4 CHECK call-sites = T3's entire +4 delta (hg3 64/63→68/67), byte-exact 65-line block in presheet §3 (sheet §2.5 lines 248–312 verbatim + E5(b)'s two unk_1C→owner swaps), anchor after 281f close `:441`, needle==1 @`:443`, re-grep-at-seat duty stands; the `abb0be2`/`9e69f49` HOLD rows, `429503c` §6 re-state and `ca63288` "v7b-green-gated" grammar above are retained-but-stale (index row `| t3 | … **T-d HOLD** stands` likewise). Seat verify, exactly ONE command: `git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED'` (==1). Claims==stat: docs/p3-meter-ledger-1.md

## ERRATA-6 (2026-12-01, ERRATA-5 §A re-grep loop CLOSED with landed receipts. ZERO-BUILD append; intake HEAD `b14dbad` verified same-turn; submodule gitlink `8369a016f` ls-tree same-turn, checkout untouched; all counts `git show HEAD:<path> | grep` — call-site-anchored (`grep "CHECK(" | grep -v '^\s*#'`) alongside naive; working tree never read.)

| item | governing grep @`b14dbad` | ERRATA-5 §A expectation | verdict |
|---|---|---|---|
| driver `host/gx/dl/gx_logo_driver.cpp` | naive 42 / call-site 41 | 42 (naive law §0) | CONFIRMED |
| menu legs pre-R-C | `gx_menu_driver.cpp` naive 8 / call-site 7 (run.sh printf 13/13 not runnable zero-build; §0 law — proxy = file-grep 8 + canary row) | 13/13 | CONFIRMED |
| hg3 `host/bringup/hg3_trial_test.cpp` | truth 63 / label 64 | 63/64 — T-d/T3 unlanded | CONFIRMED |
| g9_log cap `hg3_trial_seam.cpp:28-29` | 256 | 256 — T3 unlanded | CONFIRMED |
| RB_CANARY_MAX `gx_menu_driver.cpp:57` | 7 | a3-fix in flight | pre-a3-fix snapshot at `b14dbad`; CONFIRMED |
| waiver `host/bringup/waiver-header.sha256` | `93f0e5fa…` (full sha in blob) | 93f0e5fa landed (C6/v6 §5) | CONFIRMED — d4382fcd→93f0e5fa landed with v8 batch |
| pump manifest `host/input/input_slices.sha256` | present @HEAD; path-tip = `f82e564` | regen committed in `f82e564` | CONFIRMED |

**Verdict: ERRATA-5 §A Δ0 predictions 7/7 CONFIRMED at landed state `b14dbad`; zero deviations.** Unlanded-at-HEAD evidence: canary 7 ⇒ pre-a3-fix AND pre-R-c (R-c lands final 12); hg3 63/64 ⇒ pre-T3/pre-T-d; g9_log 256 ⇒ pre-T3. Claims==stat: docs/p3-meter-ledger-1.md

## ERRATA-7 (2026-12-02) — P3-METER-LEDGER-1 consolidated per-seat truth table (ZERO-BUILD append)

Intake HEAD `73e3e83` (re-resolved same-turn at write). Machine-extracted via `git show HEAD:<path>` over the 7 queued seat docs (§7) — no working-tree reads as source (live sibling trio `M host/gx/dl/gx_menu_dl.h` / `M host/gx/dl/gx_menu_driver.cpp` / `M host/gx/preview/preview.sh` = R-c' seat payload; never read, never staged). Submodule `external/pso-decomp` gitlink `8369a016f` ls-tree verified same-turn, checkout untouched. Discipline: zero builds; committed reads only; own-path append-only exactly docs/p3-meter-ledger-1.md; no -A/amend/push/kanban; Scott Lowry identity; disc paths never printed. Prior rows retained-but-stale where this section supersedes them — this section governs intake decisions for the six queued seats.

### 7. Source docs machine-read (all at `73e3e83`)

| # | doc | role |
|---|---|---|
| 1 | docs/p3-rcprime-card-1.md | R-c' reseat card (gates + baseline) |
| 2 | docs/p3-wake-cards-45-1.md | 4 wake cards (R-c→T2→T3→BK→T6a) + errata §5 |
| 3 | docs/p3-t4-arm-1.md | T4 synth-subset card |
| 4 | docs/p3-t5-arm-1.md | T5 capture trigger |
| 5 | docs/p3-t45-intake-1.md | k4 meter + freshness + footage map |
| 6 | docs/p3-landplan-1.md | baseline battery + per-lane gate meter |
| 7 | docs/p3-multibind-blast-1.md | engine-riding subjects + battery |

### 8. Intake grep truth (machine-verified at `73e3e83` this turn)

- `run.sh` script echo lines `EXIT=0`: **14** (`grep -c`); printed lines: **15** (`hg3_input` double-echoes via `run_input.sh:15`); **14 distinct legs** (boot_spine · prs_golden_test · ladder_test · ladder3–6 · ladder7 · hg1 · hg2 · hg3_walk · hg3_trial · hg3_input · font_test).
- driver `gx_logo_driver.cpp`: naive **42** / call-site **41** (both re-verified).
- hg3_trial_test.cpp: label **64** / truth **63** (re-verified).
- `gx_menu_driver.cpp:57` RB_CANARY_MAX: **8** live (post-R-c' target **12**); CHECK file-grep **8** (target **9**); `spawn_canary(` **9 lines / 8 calls** (target **13 lines / 12 calls**); A88C5A36FCE92E31 **0** (target **≥1**).
- `hg3_trial_seam.cpp` g9_log cap: **256** (T3 flip target **512**).
- waiver header: **93f0e5fa** (re-verified). gitlink: **8369a016f…**. trio-capture grep `c5dbc75d|d5ede9bb|0da56e92`: **4**.
- menu preview HEAD: **13/13** (pre-R-c); post-R-c' target **19/19**; stats target `dl_calls=3 verts=100 tris=50 vtxdesc=3 clrpos_flushes=0 frames_presented=1 verify_failures=0`.
- gx_dl battery: `frames=30 vtxdesc_cmds=30 dl_calls=15 verts=120 tris=60 presented=30`.

### 9. Per-seat truth table (governing value · source · status)

Statuses: **TRUTH** = live at intake HEAD. **ERRATA** = superseded — do NOT use. **STALE-BY-LANDING** = pre-landing value, expected to move at the named landing — do not quote as truth.

**R-c-prime (R-c' / RD-MULTIBIND-1):**
- menu preview **19/19** (`== gx_menu R-a+R-b+R-c: 19/19 PASS ==`) — rcprime §1 :31; blast §6 :268; task truth — STALE-BY-LANDING
- menu stats post-R-c' — blast §1 :39-40 / §6 :268 — STALE-BY-LANDING
- RB_CANARY_MAX **12 @:57** — rcprime §2 :45; wake §1a :28; blast §6 :269; task truth — STALE-BY-LANDING (live 8)
- menu CHECK file-grep **9** — rcprime §2 :45; wake §1a :29 — STALE-BY-LANDING (live 8)
- spawn_canary **13 lines / 12 calls** (ids 1–12; ids 9–12 = CA-R1..4) — rcprime §2 :45; wake §1a :30 — STALE-BY-LANDING (live 9/8)
- A88C5A36FCE92E31 **≥1** (chrome-page CHECK) — rcprime §1 :31; wake §1a :31 — STALE-BY-LANDING (live 0)
- menu **13/13 HEAD / 14/14 / 17/19** — ERRATA (13/13 pre-R-c; 14/14 = pre-R-c-era errata, wake :29/:107/:118 + landplan :224/:225 + intake :138; 17/19 = datum §1 pre-fix, rcprime :7/:37) — superseded by 19/19
- driver **42 / 41 UNMOVED** — rcprime :22-23; wake :33-34; landplan :216 — TRUTH
- hg3 **64 / 63 UNMOVED** — rcprime :24-25; wake :35-36; intake :32; landplan :213 — TRUTH
- run.sh **rc=0 + 15 printed EXIT=0 / 14 legs** — blast :169/:292; task truth — TRUTH
- trio-capture pins `c5dbc75d…/18011 B` · `d5ede9bb…/29799 B` · `0da56e92…/12082 B` STABLE — rcprime :21; wake :37; landplan :216 — TRUTH
- waiver **93f0e5fa** — rcprime :20; wake :38 — TRUTH
- gitlink **8369a016f…** — rcprime :19; wake :39 — TRUTH
- pre-fix baseline `RB_CANARY_MAX 8 @:57` · `CHECK 8` · `spawn 9/8` · `A88C5A36 == 0` · `17/19 + verify_failures=1` · `14 MISMATCH all-FFFFFFFF` · `CA-9..12 rc 9/9/9/2` — rcprime :37 — STALE-BY-LANDING (informational, not gates)

**T2:** hg3 **63 (label 64) Δ0** — wake §2 :72-73; landplan :222 — TRUTH. menu **19/19** post-R-c' — STALE-BY-LANDING (landplan :222 "13" is ERRATA at intake). title suite **0**; zero-pin-move promise; vectors :118/:395 byte-identical — landplan :222 — TRUTH. waiver **93f0e5fa** / gitlink **8369a016f…** / trio-capture STABLE — TRUTH. FIX rows 3/5/7/8/9 before E1 (oversize 0x100000; PRS branch; bind expected min(21, matches); refuse synthetic w/o GX_TITLE_SYNTHETIC=1; receipt line `SYNTHETIC title supply — NOT era art`) — landplan §2 — TRUTH.

**T3:** hg3 **68 label / 67 truth** — TD-FOLD-2 `ee048ac` (single HG3.282 block, 4 CHECKs = +4, anchor :441, needle==1 @:443; seat verify = `grep -c 'PRE-TYPED'` == 1) — wake §2 :80/:167; wake §2a :99-101 — STALE-BY-LANDING (live 64/63). **66/67 (3 new CHECKs)** — ERRATA (landplan :223; intake :138) — do NOT re-type. g9_log **256→512** (H6) — wake §2a :99; t4 arm :11; wake §3a :139 — STALE-BY-LANDING (live 256). menu 19/19 (unchanged by T3) — STALE-BY-LANDING. driver 42/41 UNMOVED — TRUTH. waiver/gitlink/trio-capture — TRUTH.

**BK:** driver **42** UNMOVED (stop-7) — wake §3a :108 — TRUTH. fixture/genuine **13/13 · 13/13**; frames **24/24**; frames+exit **37/37** (non-sega: 37/37 + 7 SKIPPED lines); settled **25/25 ALL brands** — wake §3a :118; landplan :215 — TRUTH. hg3 **68 label / 67 truth** — wake §3a :100-101 — STALE-BY-LANDING. RB_CANARY_MAX **12** — wake §3a :102 — STALE-BY-LANDING. A88C5A36 **≥1** (chrome-page CHECK) — wake §3a :107 — STALE-BY-LANDING (live 0). menu **14/14 post-R-c** — ERRATA (pre-R-c era; post-R-c truth 19/19) — wake :118. run.sh **rc=0 + 14 legs** (printed 15) — TRUTH. waiver **93f0e5fa** / gitlink **8369a016f…** — wake §3a :113-114 — TRUTH. bkt6a-hunkretype `1cc22a8` — 43 BK rows / 20 driver spans +7 re-typed at seat; 2 STALE (authoring-time 13-M rows); needle-not-line — wake §3a :154 — TRUTH.

**T6a:** driver **42 / 41 Δ0** — wake §4a :136-137 — TRUTH. hg3 **68 label / 67 truth** — wake §4a :138 — STALE-BY-LANDING. g9_log cap **512** — wake §4a :139 — STALE-BY-LANDING. menu **14/14 unchanged** — ERRATA (post-R-c' truth 19/19) — wake §4b :158. zero canary ids / hg3 Δ0 (zero CHECKs) — wake §4b :158 — TRUTH. bringup.mk INPUT mirror live :30-32/:417-418 (trio +1/+3) — wake §4a :142 — TRUTH. waiver/gitlink — TRUTH.

**T4-synth (T4):** hg3 **68 / 67** (T3 lands first) — landplan :225 "66" ERRATA. k4 **T4 +5 → 5** (SG-1, SG-2, SG-3, SG-4 partial, SG-5; canaries planted trips, not denominators) — intake §3 :89 — TRUTH (proposed machine count; supersedes landplan "est 10-20"). T4b → **13** (SG-R1..R5 5 + HOLD-a3 i/ii/iii 3 loud-SKIP CHECKs) — intake §3 :90 — TRUTH. T5 → **14 or 15** (blink ±0 + planted wrong-texid canary; terminal pinned at T5 landing receipt) — intake §3 :91 — TRUTH. title subject gate est "10-20" — ERRATA (landplan :225; intake §3 :89 supersedes). title_synth inputs **2** (`title_synth.gvm` + `title_synth.slices.json`); fnv `0xFC1F1EB79CB71A66` (65606 B) — t4 arm :34; t5 arm :34 — TRUTH (present). RB_CANARY_MAX **7** (t4 arm :22) — ERRATA (live 8; post-R-c' 12). menu **14** (landplan :225) — ERRATA (post-R-c' truth 19/19). N≥121 (frame%120 + wrap; wave anchors f=0→127/30→255/60→127/90→0/119→120) — intake §4 :116-117; t5 arm :3 — TRUTH. T4 stop-1 fires today (T2/T3 unlanded) — intake §5 :137-138 — TRUTH. title surface absent (ls-tree 0; GX_TITLE_SYNTHETIC 0 lines; no gx_title_driver.cpp/gx_title_dl.h) — t4 arm §1 :8-9 — TRUTH.

**T5 (no card — ledger only):** k4 **11/12 receipt-pin** (B4/OQ-1; figure from receipt, never paper) — t5 arm :10 — STALE-BY-LANDING. SG-3 golden **fnv1a64 color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120** — t5 arm :11 — STALE-BY-LANDING. title suite **14 or 15** — intake §3 :91 — TRUTH (proposed). title +1-2 — landplan :226 — TRUTH (consistent). title surface absent — intake §1 :32-33 — TRUTH.

**Shared/global:** run.sh 14 legs / 15 printed EXIT=0 — blast :169/:292; task truth — TRUTH. composite/capture/canvas `c5dbc75d…/18011 B` · `d5ede9bb…/29799 B` · `0da56e92…/12082 B` — TRUTH. driver 42/41 — TRUTH. hg3 64/63 baseline — TRUTH. AV-1 10/10 (landplan baseline run.sh-style) vs 13/13 (blast §6 battery preview-subject) — TRUTH (two scopes; do not conflate) — landplan :215; blast :277. ladder7 62/62 · hg3_walk 26/26 · hg3_input 17/17 · HG1 29/29 · HG2 270/270 · prs 16/16 · link 8/8 · logo fixture 13/13 · logo-genuine 13/13 · frames 24/24 · frames+exit 37/37 · settled 25/25 nearest + 25/25 linear — TRUTH (landplan :213-217).

### 10. Adjudication rules applied (where docs conflict)

1. **Menu preview count** — 13/13 (HEAD) / 14/14 (wake :29/:107/:118, BK gate :118, landplan :224/:225, intake :138) / 17/19 (datum §1, rcprime :7/:37) are all pre-R-c-era values. **Post-R-c truth = 19/19** (13+4 spawns+1 CHECK) — governs. Wake-cards' "8 = 13/13 legs + 1 chrome-page CHECK = 14/14 legs" arithmetic is ERRATA; CHECK file-grep 9 is the post-R-c' gate value.
2. **hg3 post-T3** — landplan/intake "66 (label 67; 3 new CHECKs)" is ERRATA; TD-FOLD-2 `ee048ac` governs: **68 label / 67 truth, 4 CHECKs**, single HG3.282 block, anchor :441, needle==1 @:443, seat verify = PRE-TYPED==1 (wake §5 E-4; ERRATA-5-ADD §8).
3. **run.sh EXIT=0 count** — blast §4.6/§6 "14 EXIT=0" is script-grep truth; **printed = 15** (hg3_input double-echo via `run_input.sh:15`); 14 distinct legs. Task truth governs.
4. **RB_CANARY_MAX** — t4 arm :22 "7" is ERRATA (stale authoring-time baseline); live 8; post-R-c' = 12 @:57 (task truth + rcprime + blast + wake §1a).
5. **k4 title suite** — landplan "est 10-20" is ERRATA; intake §3 machine count governs: T4 → 5, T4b → 13, T5 → 14 or 15 (terminal pinned at T5 landing receipt). Note: ERRATA-4 §D above pins T4 at "11 or 12" (01508f3 §6 OQ-1) — that is a different (receipt-pin) figure; both are EXPECTED, not receipts — do not conflate; integrator to pick one at T4 receipt.
6. **trio-capture pins** — STABLE; not a hard gate in landing messages (E-6); stability declared by receipt docs.

### 11. 3-line intake cards per queued seat (governing meter row set, verbatim)

**R-c-prime (R-c' / RD-MULTIBIND-1)** — trigger not landed; gates: `19/19 PASS` · `verify_failures=0` · `run.sh rc=0` (rcprime §1).
Line 2: `RB_CANARY_MAX 12 @:57` · `CHECK file-grep 9` · `spawn 13 lines/12 calls` · `A88C5A36FCE92E31 ≥1` · stats `dl_calls=3 verts=100 tris=50 vtxdesc=3 verify_failures=0`.
Line 3: driver 42/41 UNMOVED · hg3 64/63 UNMOVED · trio-capture pins STABLE · waiver 93f0e5fa · gitlink 8369a016f. Live baseline (8/8/9/0/17-19) is stale — never quote as truth.

**T2** — trigger = R-c' landing; hg3 63 (label 64) Δ0; menu 19/19 post-R-c'; title suite 0.
Line 2: E1+E2 typ2/cap4; vectors :118/:395 byte-identical; zero-pin-move promise; waiver 93f0e5fa; trio-capture STABLE.
Line 3: Parked behind R-c'; FIX rows 3/5/7/8/9 before E1; EV-4 tts def-add; EV-1/2 re-anchor at HEAD ≥ 240d895.

**T3** — trigger = T2 landing; hg3 68 label / 67 truth (TD-FOLD-2: 4 CHECKs, single HG3.282 block, anchor :441, needle==1 @:443); g9_log 256→512 (H6).
Line 2: menu 19/19 (unchanged by T3); driver 42/41 Δ0; waiver 93f0e5fa; trio-capture STABLE; PRE-TYPED==1 @:441 seat verify.
Line 3: Parked behind T2; landplan's 66/67-3-new-CHECKs is ERRATA; g9_log 512 at BK wake (queue violation if seen early).

**BK** — trigger = T3 landing; fixture/genuine 13/13 · 13/13 · frames 24/24 · frames+exit 37/37 (+7 SKIPPED non-sega) · settled 25/25 ALL brands · driver CHECK 42 · menu 19/19 · hg3 68/67 · run.sh rc=0 + 14 legs (printed 15).
Line 2: RB_CANARY_MAX 12 · A88C5A36 ≥1 · g9_log cap 512 · waiver 93f0e5fa · gitlink 8369a016f.
Line 3: menu 14/14 row is ERRATA (pre-R-c era); bkt6a-hunkretype 1cc22a8 (43 BK rows, 20 spans +7 re-typed at seat); 0.4964 MUST-NOT-FIRE (4-gate fingerprint (a)-(d)); needle-not-line at seat.

**T6a** — trigger = BK landing; driver 42/41 Δ0; hg3 68 label (67 truth); g9_log 512; menu 19/19 (unchanged).
Line 2: zero canary ids; plumbing only (A1–A5 gx_dl.mk + A6 wrapper :90 + NEW include; title: NEVER; bringup.mk mirror-only; host/input/** ZERO edits); flag-0 ⇒ byte-identical l6_note vector.
Line 3: bringup.mk INPUT mirror live :30-32/:417-418 (trio +1/+3); waiver 93f0e5fa; gitlink 8369a016f; menu 14/14 unchanged row is ERRATA.

**T4-synth (T4)** — trigger = T2+T3 landing (T4 stop-1 fires today); hg3 68/67 (not 66); menu 19/19; title suite +5 → 5.
Line 2: title_synth inputs present (2: `title_synth.gvm` + `.slices.json`; fnv `0xFC1F1EB79CB71A66`; 65606 B); N≥121 (frame%120 + wrap; wave anchors f=0→127/30→255/60→127/90→0/119→120); SG-1..5 synth-side; T4b → 13; T5 → 14 or 15.
Line 3: k4 T4 → 5 (intake §3; landplan est 10-20 and "66" are ERRATA); SG-4/SG-R4 genuine-only (synth fail-loud); title surface absent (ls-tree 0); waiver 93f0e5fa; gitlink 8369a016f.

### 12. Counts + verdict

- **Docs machine-read:** 7/7. **Meter rows:** 40+ (§9; every meter claim in the 7 docs has a row or an ERRATA marker).
- **TRUTH:** ~24 rows · **ERRATA:** ~6 rows (menu 14/14 family; hg3 66/67; landplan k4 est; t4 RB_CANARY_MAX 7; landplan menu 14 at T4/T5; AV-1 scope-conflation note) · **STALE-BY-LANDING:** ~12 rows.
- **Verdict:** **METER-LEDGER-READY** — one per-seat truth table; seats never re-derive drifted numbers. No seat is dispatched by this doc; it is an intake artifact. Every EXPECTED-AT-LANDING row is stated as such, never fabricated.

Discipline: zero builds; submodule checkout+gitlink untouched @8369a016f; working tree never read; no kanban; Scott Lowry identity; own-path append-only exactly docs/p3-meter-ledger-1.md; no -A/amend/push; disc paths never printed; local_assets path-class only. Claims==stat: docs/p3-meter-ledger-1.md

---
**P3-ERRATA-STAMP-5 (2026-12-02) — menu-preview 13/13→14/14 + scope-conflation.** §8 line 296 ("menu preview HEAD: **13/13** (pre-R-c)") and §9 line 310 ("menu **13/13 HEAD / 14/14 / 17/19** — ERRATA (13/13 pre-R-c; 14/14 = pre-R-c-era errata, wake :29/:107/:118 …)") are stale/conflated.
Corrected: 14/14 is the landed pre-R-c truth post-E2 (`aad13b8`; README/STATUS §10) — NOT an erratum; what is ERRATA is the post-R-c 14/14 arithmetic (13 legs + 1 chrome-page CHECK = 14/14), which this ledger supersedes with 19/19; 13/13 is the pre-E2 value (13/13 leg-count holds, preview 14/14).
Re-check: `git show HEAD:README.md | grep -c "menu preview 14/14"` → ≥1; `git show HEAD:docs/STATUS.md | grep -c "menu preview 14/14"` → ≥1; `git log -1 --grep '^P3-A3FIX-E2' HEAD` → `aad13b8`.

---
**P3-L2-STAMP-5 (2026-12-02) — row 5 collapse pointer (§7 AMEND-FOLD).** Stamp already fired pre-landing as P3-ERRATA-STAMP-5 `95b7364` (menu-preview 13/13->14/14 + scope-conflation) — collapse to one-line pointer, no re-append. Trio now COMMITTED (b21b669, 0 M); landing facts: 19/19 + run.sh rc=0; RB_CANARY_MAX 12 @:57; CHECK 9; spawn 13/12; A88C5A36 >=1 (2); driver 616L; preview.sh 342L. Re-check: `git status --porcelain -- host/ | grep -c '^ M'` -> 0.

---

**P3-T2L-STAMP-6 (2026-12-02) — T2-landing errata stamp (append-only, zero-build, own-path explicit pathspec; committed reads only — host/ working tree never read/staged/touched, T3 seat stopped-as-payload per 1057347; submodule gitlink 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Re-verified at HEAD `d3145e7` (305c9e4 P3-T2-SEAT-1 in history; T3 seat STOPPED per 1057347). No landed text rewritten.

1. **T2 rows — stale.**
   stale: §10 "**T2:** hg3 **63 (label 64) Δ0** … FIX rows 3/5/7/8/9 before E1 … — TRUTH" + §11 "**T2** — trigger = R-c' landing … Line 3: Parked behind R-c'; FIX rows 3/5/7/8/9 before E1; EV-4 tts def-add; EV-1/2 re-anchor at HEAD ≥ 240d895"
   corrected: T2 LANDED at 305c9e4 — FIX rows 3/5/7/8/9 landed (0x100000 cap; PRS magic-sniff; synth opt-in refuse; expected=min(21,count); banner+receipts); EV-4 tts def-add landed (gen :461-462); EV-1/2 re-anchor landed; vectors :118/:395 byte-ident (landing receipt); hg3 64 label / 63 truth Δ0 (T2 zero CHECKs) stands; title suite 0 stands; menu 19/19 stands.
   re-check: `git grep -c 'title_scene_instance' HEAD -- host/ | wc -l` → 1; `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('` → 64.

2. **T3 rows — stale.**
   stale: §10 "**T3:** hg3 **68 label / 67 truth** — STALE-BY-LANDING (live 64/63) … menu 19/19 (unchanged by T3) — STALE-BY-LANDING" + §11 "**T3** — trigger = T2 landing … Line 3: Parked behind T2; landplan's 66/67-3-new-CHECKs is ERRATA; g9_log 512 at BK wake"
   corrected: trigger = T2 landing — MET at 305c9e4; the meter values (hg3 68/67; g9_log 512) remain EXPECTED-AT-LANDING (T3 unlanded — live 64/63; live 256). "Parked behind T2" is stale; T3 is no longer trigger-blocked — but the T3 seat is STOPPED per 1057347 (H1-H10+R1-R3 typed, UNVERIFIED; T-d+battery+land NOT run; resume = finish T-d, battery, ONE P3-T3-SEAT-1 commit).
   re-check: `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log\\[256\\]'` → 1; `git log --format=%s | grep -c '^P3-T3-SEAT-1 '` → 0.

3. **T4-synth row — stale.**
   stale: §10 "T4 stop-1 fires today (T2/T3 unlanded) — intake §5 :137-138 — TRUTH. title surface absent (ls-tree 0; GX_TITLE_SYNTHETIC 0 lines; no gx_title_driver.cpp/gx_title_dl.h) — t4 arm §1 :8-9 — TRUTH."
   corrected: T2 landed (stop-1's T2 half satisfied; T3 half still fires — stop-1 NOT cleared); `GX_TITLE_SYNTHETIC` == 2 lines (landed T2 loader); ls-tree 0 / gx_title_driver.cpp absent / gx_title_dl.h absent / k4 == 0 all STILL true.
   re-check: `git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/` → 2; `git ls-tree HEAD host/gx/dl/ | grep -c title` → 0.

Claims==stat: docs/p3-meter-ledger-1.md (1 file).
