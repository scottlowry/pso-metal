# STATUS — pso-metal (2026-12-04)

Public snapshot of the title-screen bring-up. Every number cites its landed
ledger commit; values marked **RECEIPT** come from a landed commit message —
not re-derivable from a file grep. Zero builds: this sheet is a paper record,
not a build log.

## What renders today

- **Logo** — genuine plate owner-verified; logo preview 13/13 PASS and
  logo-genuine 13/13 PASS (RECEIPT, `b21b669`); driver 42 naive / 41
  call-site CHECK lines, 1787 lines.
- **Frames** — frames-genuine 24/24 PASS (RECEIPT, `b21b669`).
- **Menu chrome + font text** — **19/19 PASS** (RECEIPT, `b21b669`):
  R-a+R-b+R-c chrome (9-slice LIST-C/D) + interior overdraw (geometry proven
  era-true) + two-source chrome-page fingerprint matches the pin
  (`A88C5A36…`) + font-text legs; verify_failures=0, CA-R1..4 canary legs
  firing; RB_CANARY_MAX 12 @:57, 9 CHECK lines, 13 spawn lines / 12 canary
  calls, driver 616 lines.
- **Input** — hg3_input 17/17 with live teeth (wrong state cannot pass);
  `run.sh` rc=0, 14 distinct legs (RECEIPT, `b21b669`).

## Chain status (supersedes prior "In flight" section — STATUS-REFRESH-5 + certify tick era, 2026-12-03; chain rows re-normed 2026-12-04)

- **T2 seat** — **LANDED `305c9e4`** (P3-T2-SEAT-1: era-verbatim `initialize_lobby_title_scene`
  supply, §9.1 loader + walk-line size-word seat-finding corrected, BRINGUP GREEN 15,
  hg3_trial 63/63, synth receipts two-source). The old "not yet landed" line was WRONG-stale.
- **Actually pending**: era-bump decision **A/B for owner** (`fleet/cards-20261203/H3-bump-dossier.md`;
  band pushed 2026-12-03 f9ed551→53e6c2c; upstream since advanced to `f76e1a061b` — see
  Upstream posture); **T4-synth precheck re-tick CLOSED READY** (2026-12-04: every splice
  anchor reproduces at 92b3b0a by NEEDLE quote; stamp line-cites void — live: elif :119,
  dispatch :226-233, loop case :333-336, R-c hunk :189-214 byte-identical; exit-2 grammar now
  **4** (BK BRAND guard @:57), seam cites :174/:202-203, waiver live `b98aea33`, k4 pin =
  landing-receipt duty); **T4-synth LANDED** (P3-T4SYNTH-SEAT-1 — subject anchor; `b63f51a` at application): alternation 6→8 (`title-synth|title-genuine`); exit-2 stays 4 / exit-3 11→13 (wake re-measure 11 pre-splice; 2 new title supply-absent blocks; sheet 9→10/11 projected from stale face-9 — DISCLOSED, never silently re-pinned); k4 pin 12 anchored / 13 naive + SG-3 wire-stream golden 0x8FC69B98A8E487A7 in landing receipt; canon meters Δ0 (hg3 68/67 · logo 47/41 · menu 9/8); gitlink 1c467e8cf6 UNCHANGED; waiver b98aea33 unmoved; Title_eng supply STAGED 2026-12-05 — Era-asset gate below); F8.G2-G5 **LANDED** 2026-12-03 (`d664b3e`..`d6be905`, 6 commits, font_test.cpp-only band; G2 R2->F9, R3 seam->287, G4 R6 blob-decision open; integrator confirm: font_test rc=0 F1-F8 GREEN 16 canaries TRIP, canon Δ0 by construction); ship-queue NP1/C1 per-PR words (drafts
  `fleet/pr-bodies-20261203/`, collision-audit CLEAN M6; offsets re-derived @`f76e1a061b`
  2026-12-04 after #440 reformat voided all prior line numbers).
- **Chain beyond T2** — T3 `eb8affe`, BK `203f05b`, T6a `baa7656` ALL LANDED (the old
  "parked behind T2" framing is retired); remaining rungs T5-synth/T5-capture (T4-synth LANDED
  P3-T4SYNTH-SEAT-1 `b63f51a` 2026-12-05; wake-prep/arm cards
  `1bade09`, `8bbe068`, `ca78ba8`, `e17e498`, `6865867` remain the dispatch table;
  2026-12-04 gap flag: neither T5 sub-rung has a dedicated arm card — generic
  `p3-t5-arm-1.md` names neither).
- **Synth title pair** landed (`c317ce5`): a synthetic title GVM + slices
  JSON (gitignored local assets — silhouette/structural legs only, never
  era art).

## Era-asset gate

Title_eng.prs / Title_eng.gvm (full-look title; T4/T5 genuine capture) and
the R-c chrome trio (f256_hyouji.prs / f256_hyouji_b.gvp /
b256_mainmenu.gvp — authenticity-only, non-blocking) are **owner-supplied
bytes** required for era-true pixels. Title_eng WAS the top blocker —
**STAGED locally 2026-12-05** (integrator supply; file-drop gate SATISFIED — verbatim
receipt below). Synth legs stay legal; genuine-pixel acceptance stays owner-eyeball
gated (A2/A3 footage rows unchanged).
Title_eng.prs/.gvm remain CONSUMABLE as-is (loader decodes PRS streams —
REFRESH-2 law): file drop only, zero host code pending.

> **Integrator supply update (2026-12-05 — verbatim, fleet/cards-20261204/D-M6-b-supply-asks.md §Integrator supply update):** Row 1 (A1 Title_eng.prs): OPEN -> **LOCALLY AVAILABLE**. Staged by integrator from the pinned era image via the established line `dtk vfs cp --no-decompress <pinned game.iso>:files/Title_eng.prs -> host/bringup/local_assets/` (disc paths per standing law). Receipt: raw 294,586 B fnv1a64 0xF2BAFD5ABFA9500A; era-decoder walk OK, decompressed 984,192 B <= 0x100000 budget; GVMH magic @0. Bytes stay gitignored, never committed. Genuine-capture lane (T5 stage-2) unblocked by this; A2/A3 footage rows unchanged (owner images).

## Upstream posture

- Decomp pin **bumped to `1c467e8cf6`** (gitlink==checkout, verified same-turn
  2026-12-02; substrate `1040c23` + re-anchor SEAT-A/B `0bb7df8`/`db9171c` + **SEAT-C
  `29c5588` (P3-ERA-REANCHOR-4) LANDED — 7-suite certified lane + integrator re-run
  2026-12-03; input deny-root KEEP-class = upstream label move, W-10**). Upstream **#432 `cd35f36fff` / #433 `bf132c6a09` / #434
  `1c467e8cf6` / **#435 `89176df688` all MERGED upstream**. The single seat-clear bump fired per the land-or-die
  ruling; #435 IS a further upstream move at seat-clear — **bump decision OPEN for owner**
  (options A/B priced: `fleet/cards-20261203/H3-bump-dossier.md`; standing rec: this wave push band, then SEAT-D).
  2026-12-04 update: **#436..#440 also MERGED**; origin/master == fork == `f76e1a061b`
  (ls-remote read-back); **ZERO open upstream PRs** (verified by census) — no land-or-die
  band-hold remains against a SEAT-D bump.
- Waiver **`b98aea33`** current (re-stamped-with-proof by re-anchor seat-B `db9171c`: prior
  pin `53e555d8` scanned on the stale 8369a016f checkout; regen at tip==checkout is era
  truth; meter 2,558/1,553) — any other hash requires explicit owner OK.

## Method

Era code is decompiled byte-exact and re-linked against the pinned decomp
tree; host code supplies seams only. Every rung ships **±0 fingerprint
gates** and planted canaries (fail-loud, no laundering); the suite stays
green (`run.sh` rc=0) or the lane stops — no partial landings. The fleet is
AI-assisted; every gate row cites its ledger commit.

## Not yet

T5-synth/T5-capture (chain-gated; T4-synth LANDED P3-T4SYNTH-SEAT-1 `b63f51a`;
T5 arm-card GAP per E14 still open — no dedicated arm cards); full-look title and
genuine capture (Title_eng supply STAGED 2026-12-05 — file-drop gate met; T5-capture
+ owner-eyeball acceptance pending); owner eyeball (post-queue review);
pin bump (SEAT-D decision owner-open, band unheld); T9c mode-select (post-chain,
definition-pending, owner-supply gated).

---
## STATUS-REFRESH-2 (2026-12-02, easy-tier mechanical stamp; verified at HEAD e6ee12a)
- P3-T2-SEAT-1 LANDED 305c9e4: title supply leg in tree (era-verbatim initialize_lobby_title_scene slice + GVM/PRS loader, synthetic receipts two-source green). Independent audit: T2-CLAIMS-VERIFIED (92546f0).
- T3 (title ladder wiring) typed-in-payload, mid-verification — not yet landed; rows above saying 'T2 in flight' are stale-by-landing.
- Era-asset gate narrowed: Title_eng.prs/.gvm now CONSUMABLE as-is (loader decodes PRS streams) — file drop only, zero host code pending.

## STATUS-REFRESH-3 (2026-12-02, easy-tier mechanical stamp; verified at HEAD 40584e19)
- **T3 seat LANDED** — `eb8affe` (P3-T3-SEAT-1): title-ladder wiring real-supply in tree; hg3 meter **68/67** (64/63 -> +4 = T-d, t23 section 2 law); g9_log 256->512; run.sh battery 15/15 legs EXIT=0, 0 FAIL. `^P3-T3-SEAT-1 == 0` (T3 is tip).
- **Chain position -- BK wake next**: BK (brand-knob) armed behind T3, **NOT dispatched** (`^P3-BRANDKNOB-LAND-1 == 0`); wake-prep landed (`docs/p3-bkt6a-wakeprep-1.md`, `51c812f`); T6a/T4-synth/T5-synth still PARKED behind BK.
- **Predecessors all landed** (anchored greps): a3-fix E1+E2 `3f453c7`/`aad13b8`; R-c reseat `b21b669` (menu 19/19, trio 0 M); T2 seat `305c9e4` (initialize_lobby_title_scene loader).
- **Title surface still 0** (re-grep live @HEAD `40584e19`): `GX_TITLE_SYNTHETIC` 2 lines / `GX_TITLE_GVM` 6 lines (loader grammar only, `hg3_trial_seam.cpp`); `gx_title_driver.cpp`/`gx_title_dl.h` absent (ls-tree 0); `k4` 0. No real title scene -- synth legs only; full-look still Title_eng-gated.

## STATUS-REFRESH-6 (2026-12-04, integrator; facts from wave 2026-12-04 A/B lane deliverables — fleet/ is git-excluded, so receipts are named by deliverable, not commit)
- Upstream `#436..#440` MERGED; tip `f76e1a061b` (#440 lint runner + clang-format CI, 2,293 files reformatted → ALL historical line-number cites in every sheet are void unless re-measured at the new tip). Fork mirror == tip. ZERO open upstream PRs (D-H8 pre-screen): the SEAT-D bump is purely an owner decision now.
- KEYSTONE (D-H1, integrator-verified): `#435..#440` changed ZERO match outcomes — delta 27,572→27,572, new-exact 0, regressions 0; 123 functions re-homed at SAME addresses; −8 units = `#435` folds. Era world intact at the band edge.
- Trio canonical faces (E1, grammar-named law: raw lines vs entries): era-pin `1c467e8cf6` = splits 10,641 / linked_units 1,784 raw = 1,782 entries / symbols 60,409 → tip `f76e1a061b` = 10,615 / 1,776 raw = 1,774 entries / 60,407. Symbols face delta (E11): 17 era-only / 15 tip-only / 60,392 common.
- NP1/C1 offset re-derivation COMPLETE at `f76e1a061b` (D-H2: 67 rows re-measured, H13/M1 line numbers superseded).
- PARKS METERING RECLASSED (A1 double-check): "live sub-100 park score" claims are STALE — 0 of 27,572 function rows have fuzzy<100 in BOTH banked f9-tip reports; park branch-name score tokens (97.73, 99.63, …) are historical naming, not meters (the meter is fuzzy==100, tools/progress_map.py:98). Park-ladder true-price adjudication in flight (D-H6).
- T4-synth precheck re-tick CLOSED **READY** (D-H9): every splice anchor reproduces at 92b3b0a by needle quote; six seat deltas embedded in the seat brief. T5-synth/T5-capture arm-card GAP flagged (E14): no dedicated arm cards exist.
  - (SUPERSEDED 2026-12-05 by T4-synth LANDED P3-T4SYNTH-SEAT-1 `b63f51a` — D-H23-b REFRESH-7)
- Fleet posture: 17-lane tiered paper fleet (Ornith easy / Qwen4:high medium+hard / ThinkingCap:xhigh double-check on m3u+m5u) live since 20:49 PST; last CODE landing remains F8.G2-G5 (`d6be905`); this REFRESH is a doc-only commit.

## STATUS-REFRESH-7 (2026-12-05, integrator; wave 2026-12-05-A — T4-synth landing + Title_eng supply staging; zero-build doc band; receipts named by deliverable — fleet/ is git-excluded)
- T4-synth LANDED — `b63f51a` (P3-T4SYNTH-SEAT-1, subject anchor): alternation 6→8 (`title-synth|title-genuine`); exit-2 stays 4 / exit-3 11→13 (wake re-measure 11 pre-splice; 2 new title supply-absent blocks; sheet 9→10/11 projected from stale face-9 — DISCLOSED, never silently re-pinned); k4 pin 12 anchored / 13 naive (NEVER the 13 post-genuine semantic total — 12 checks incl SG-4-partial; +1 naive = macro def, menu 9/8 class) + SG-3 wire-stream golden 0x8FC69B98A8E487A7 in landing receipt; canon meters Δ0 (hg3 68/67 · logo 47/41 · menu 9/8); R-c hunk :189-214 byte-identical vs wake face (diff empty); gitlink 1c467e8cf6 UNCHANGED; waiver b98aea33 unmoved; claims==stat per landing body; suite = canonical 52e302d split 10/10 EXIT=0 (full-run step-1 rc=2 = W-10 input-TU KEEP class); preview dl rc=0, title-synth rc=0 12/12, title-genuine rc=3 loud-UNAVAILABLE by design; window rc=4 TCC known-mode.
- Title_eng supply STAGED (A1 file-drop gate SATISFIED, 2026-12-05): raw 294,586 B fnv1a64 0xF2BAFD5ABFA9500A; era-decoder walk OK, decompressed 984,192 B <= 0x100000 budget; GVMH magic @0; bytes gitignored, never committed. Verbatim source: fleet/cards-20261204/D-M6-b-supply-asks.md §Integrator supply update. Genuine-capture lane (T5 stage-2) unblocked; A2/A3 footage rows unchanged (owner images).
- Flip-stamp batch: 37 §3.1 rows applied post-landing — 32 STAMP + 1 RE-ANCHOR (p3-eyeball-verify-1.md :110→:108) + 4 SKIP (2 HISTORICAL, 2 P6-⚠COND); keyed to fleet/cards-20261204/D-H17-b/verify-results.json; pre-ink set = D-H23-b.
- T5-synth/T5-capture next (chain-gated); T5 arm-card GAP per E14 still open — no dedicated arm cards.
- This REFRESH is a doc-only band: commit 1 = docs/STATUS.md + README.md (reconcile-in-place); commit 2 = the 21 stamped ledger docs (append-only flip stamps). Zero pushes from the drafting lane; integrator pushes per D-H14-b §3.

## STATUS-REFRESH-8 (2026-12-05 F-window, integrator adoption of stalled M4 lane; zero-build doc band; receipts named by fleet deliverable — fleet/ is git-excluded)
- Suite band re-anchor (the owed D-H23-b item): exit-3 stays 13; **k4 pin = 14** per T5-CAPTURE receipt (commit 4544973; fleet/cards-20261205/WAVEC-ROSTER.md T5 row: "k4 14 pinned — synth 12/12, genuine 13/13, naive 15 def-class"). The T4-era "12 anchored / 13 naive" wording in the ledger rows above is historical receipt text, left verbatim per ledger law; this row binds over it as the current face. Cross-check witness: fleet/cards-20261205/E16-band-witness.md (independent grep, 53 doc lines).
- Title PASS-3 landed locally at ceecf44 (P3-T5-PASS3-BILINEAR-1; two-source driver fnv == mirror4 0x62F433A25AFC1C37, 0/1,228,800 bytes, 13/13 checks); public main FF'd to ceecf44 earlier this session (ls-remote read-back).
- Corner-blocks defect reclassified non-structural (amplitude/phase, +10..19% band brightness; seam+keying ruled out by two-source decode) — fleet/cards-20261205/CORNER-FORENSICS-M1.md; no sampling-law seat iterations for corners.
- Upstream: PR #441 (enum naming, 708 files) MERGED at 68728b91ca 2026-12-05 22:13Z; fork master FF'd to same (0/0 verified, ls-remote read-back). Era gitlink UNCHANGED at 1c467e8cf6 — pin bump HELD to next free build seat with full run.sh; band delta census SEALED LOW-RISK (fleet N1-BAND-CENSUS-441.md: band = 7 commits #435-#441 / 2,567 files; 9,290 enum subs, ZERO value changes; lobby_record_table values 46/46 identical, table MOVED :153-200→:100-147; ALL line-number cites 100% stale, symbol/content cites safe — bump needs a re-anchor pass over fleet docs citing raw line numbers).
- Errata law: fleet/cards-20261205/ERRATA-20261205-F.md (E-F1..E-F9) binds over 2026-12-05 morning/noon docs where cited (fade-in stagger retired; menu baselines 327/360/392/425).
- Title MENU PASS-1 landed: `P3-T5-MENU-PASS1-1` — era menu compositor state-1 face (rows 11-14 atomic draw + additive cursor bar texture records {15,19,23}+c per TTitleMenu.cpp:99-111 @1c467e8cf6), record10 PRESS-START gated to state-0. Model knob GX_TITLE_MENU / GX_TITLE_CURSOR (disclosed: capture/acceptance aid, not era input state — real input wiring is a later rung). k4 pin MOVED 14→15 (DISCLOSED, not silent): +SG-M1 state-window probe, +SG-M2 menu-face two-source golden 0x43F7AE1E2EA11CAF (python mirror t4seat/py_canvas_mirror5.py, 0-mismatch byte compare 1,228,800 B). Attract golden 0x62F433A25AFC1C37 byte-identical after probe (restore witness live: MENU-RESTORE-DRIFT guard). Additive bar rounding = MODEL (sp[ch]*texelA/255 truncation, saturate 255; era TEV accumulates) — mirrored EXACTLY by mirror5, so the two-source gate binds it. Binds over the pre-ERRATA fade/stagger premise (E-F1: rows+bar atomic on press tick, NO stagger).
- W-10 RETIRED (P3-INPUTGLUE-REANCHOR-1): full `host/bringup/run.sh` rc=0 with 15 EXIT=0 lines — first full-suite green at pin 1c467e8cf6 (previous best: split 10/10 + step-1 rc=2). Root causes fixed, all at-object verified: (1) era ginja/ChunkMaterialState.h include chain killed input TUs (LP64-unparseable NJS_* asserts) — replaced by reader-face shadow host/input/include/ginja/ChunkMaterialState.h (PadSlot/PadButtonMapping only, field-order asserts: held@0x8 conn@0x30; sizeof grows 0x34→0x38 under LP64 pointer, safe — pad state is never byte-replayed); (2) gen_input_pump traced guards stale vs pin face (0x59→89, 0x5A→90, 0x23→35 decimal renders, newton_sqrtf __fmadds form, read_pads(void)/init unused-arg sigs); (3) era renamed controller_stuff→update_controller_input — dual-export preserved (pump chain keeps pso_era_* prefix via FREE_RENAME; bare era symbol = counting seam shells in ladder7_seam.cpp/gx_logo_driver.cpp + preludes/name-tables re-inked); (4) new compat PPC FMA shims __fmadds/__fmad/__fnmsub/__fnmsubs via __builtin_fma (arm64 HW FMA = PPC single-rounding semantics exact). Meters: input_test 17/17, ladder7_test 62/62, gx_title battery 15/15 unchanged (attract golden 0x62F433A25AFC1C37 byte-identical). Unblocks the input-wiring card (menu state from real pad path).
- Title MENU PASS-2 landed (P3-T5-MENUPASS2-1): era TTitleMenu state machine (0 attract / 1 open / 2 confirmed-terminal; START 0x8 edge opens, UP/DOWN 0x10/0x20 wrap ±1 with delay-6/period-1 repeat (edge + every frame while hold_frames>=7), A 0x4 edge-only confirm, NO B-path — all cites TTitleMenu.cpp:48-140 + ControllerInput.cpp:727-738 @1c467e8cf6 per FADE-CURSOR-LAWS-E52.md) + TScreenFade overlay MODEL (entry fade-in 255-8n/resume tick32 DROPS presses, confirm spawns fade-out mirror; black full-screen composite out=(d*(255-A)+127)/255 LAST pass). State-2 draws confirmed bar set {27,31,35}+c — pin-decoded law: those cells are GREEN (peak (0,82,0)), NOT amber; no GT frame exists for the confirmed face (bank = attract+open only) — structure locked via mirror6 instead. Battery 15 -> 18 CHECKs (DISCLOSED): +SG-T1..T5 model invariants, +SG-T6 green-face census (3900 green-class, 0 warm), +SG-T7 scripted full-timeline byte-lock 0x4188B88C72D2A2EB (python mirror t4seat/py_canvas_mirror6.py 0/1,228,800 same-turn; script knob GX_TITLE_MENU_SCRIPT="tick:hexbits"). Attract golden byte-identical (entry fade completes tick 32, golden tail untouched); menu golden 0x43F7AE1E2EA11CAF byte-identical through the conf_off refactor. U-MODEL: fade-OUT spawn tick simplified (era gates dispatch on attract_timeout, constant unverified — banked in FADE-CURSOR-LAWS §/code comments). Pad-to-window wiring is the next rung (pump lane green: input_test 17/17 @69527b8); scene-swap on teardown rides CHAR-SELECT (census gap 6).
- MENUPASS2 cadence correction (P3-T5-MENUPASS2-FIX1, per AUDIT-3-HOLDCADENCE.md double-checker, 2 CONVICTs): (a) hold counters now increment on the EDGE frame (era update_button_hold_counter keys on held; MainFrame.cpp:32 counters run BEFORE run_task :39) -> repeat threshold hold>=7 fires t7..t10 of a 10-tick hold: +5 moves (T-REPEAT asserts cursor 1 from 0; the code's own :1028-era comment had it right, the first implementation didn't); (b) A/START get NO counter path at all (absent from input_button_mask_table[14] — era: held-repeat structurally impossible) — gt_edge repeatable flag, phantom-confirm window closed. mirror6 REV2 synced same-law; scripted byte-lock survives UNCHANGED 0x4188B88C72D2A2EB (0/1,228,800; single-tick script entries never exercised the repeat path), attract+menu goldens byte-identical, battery 18/18 rc=0 re-run same-turn.
- CARD-2 PARTICLE FAN LANDED (P3-T5-PARTICLEFAN-1): wordmark under-bar = emitters 483/484 needle streaks (era slot-5 f032 32x32 via E54 walk-proven effect_nt grammar; streak w/h scales 112x1/20.8x1; LCG seed-1 6-draw spawn order; age-fade trapezoid FE/FO per-emitter) + 485 fog veil (atlas frame0 cell, 64x16 footprint, cyan-biased MODEL tints) - anchor (320,200) E53. CAL constants (K 17/8, L34, AX 164/96, AY 6.0, FMAX 255, KFOG 9, FOGFADE 48) locked to GT: band (180,209,220) vs (178,213,231), bright 0.562 vs 0.66 (-9.8pt within tolerance), core (255,255,255)/1.000, sky untouched. SG-P acceptance check NEW (19/19 battery). GOLDENS REV2 re-pinned two-source: attract 0x07C57A8C4EDE6F88, menu 0x41B6E6D43A624954, scripted 0xB87CB58095DF5292 (mirror4/5/6 fan-synced, ALL 0-mismatch/1,228,800 same-turn). B residual -11 documented as ring-band deficit class (R-B -6..-12), NOT absorbed by the fan.
- E59+E60 SEAT MAPS CONSUMED (P3-E5960-CHAIN-FIX): premise correction pin-verified same-turn — title confirm dispatches game-mode scenes (state_handler_pmf_table[4] TTitleScene.cpp:93-98 via get_transition_cursor :268); MAIN_PHASE_CHAR_CREATE queued by OpeningMovie.cpp:145 or slot-select TAdSinglePlyChrSelectGC.cpp:107. Roadmap re-inked in README. Laws banked: C5 creation repeat (immediate/7-pause/every-3) NOT the title law; C7 entry fade = TChCrEffFade(15,1) hex wipe NOT TScreenFade; D-table implement-now = flag-4 render stop incl. fan. Cards: card-3 (char-select) re-gated behind opening-movie/slot-select decision; next build rungs unchanged (pad wiring E61 live; confirm-teardown now).
