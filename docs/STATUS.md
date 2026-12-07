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

## STATUS-REFRESH-9 (2026-12-06 pad-wiring landing band, integrator; wave 2026-12-06-A; zero-build doc band; receipts named by fleet deliverable — fleet/ is git-excluded)

- **R9-1** [LANDED a1797c6] 2026-12-06 P3-PADWIRING-R0 LANDED (a1797c6): controller pad wiring H1–H6 in FIX-2 order (knob→flags→stub→link→loop; 3 files host/gx/dl/ gx_dl.mk + gx_dl_metal.m + gx_title_driver.cpp, 90+/4−). Battery **19/19 UNCHANGED** — zero new CHECK lines (diff new-side `CHECK(` grep = 0; E189 M2 proof; post-hunk print face gx_title_driver.cpp:1359 @a1797c6). Goldens REV2 triple **byte-identical** (attract `0x07C57A8C4EDE6F88` :947 @a1797c6 / menu `0x41B6E6D43A624954` :948 @a1797c6 / scripted `0xB87CB58095DF5292` :1306/:1338/:1341 @a1797c6 — H1 knob + H3 ternary fence; R24 receipt). Seam shape: FUNCTION-POINTER extern-C shells in the shared .m (AUDIT-8 FIX-3; nm link-level single-def proof, POSTR0-E233 §14; canonical 3-line AUDIT-12-XFOOT.md :43-45). DISCLOSED deviation: connect at title-main head, not window-create (window-create lives in the SHARED .m; seam pointers NULL-until-installed keep logo/menu byte-identical — R24). run.sh faces: file **14** `EXIT=` / green-log **15** `EXIT=0` (E189 M5 + E66 CORRECTION-2 + E71 ERRATA-2). DISCLOSED-RED: run.sh rc=2 = PRE-EXISTING trial G4 `bound 20 expected 21` (hg3_trial_seam.cpp:220-221 @a1797c6; R24) — independent of Rung-0 (bringup sources untouched). trial-G4 disposition SEALED **harness-side EXPECTATION-STALE** (TRIAL-G4-E230.md POST-TAKEOVER CORRECTION C3 18:1x, superseding the 17:43 takeover N4 asset-side face): era binds title textures POSITIONALLY (TextureLoad.c:392 @pin 1c467e8cf6, `i == attr & 0xFFFF`; title path TTitleScene.cpp:383/:205 @pin 1c467e8cf6), Dec-5 gvm disc-faithful (slot 0 = f256_ad_eng, GVRTSCAN-E301 GVRT-CONFIRMED), harness strcmp-clone disagrees; fix = BRANCH-C port-side re-clone; owner AUTHORIZED 2026-12-06 evening (own card + own commit; E278 amendment had withdrew branch-B). Seat window: owner GO 16:22; seat executed 16:23–16:31 (R24; AUDIT-13 CONVICT-3). input_test 17/17, hg3 68/67 canon pair, waiver `b98aea33`, gitlink `1c467e8cf6` all UNMOVED.
- **R9-2** [CONDITION: LAND-AT-SEAT-R1 — STILL-CONDITIONAL] 2026-12-06 RUNG1-TEARDOWN sheet FINAL: E66 7/7; AUDIT-6 verdict SHEET-FIX-NEEDED (A6-C1) STAMPED 15:06; CORRECTION-2 16:2x governs the 15-log/14-file split. Rung-1 NOT landed — only the HELD RUNG-0b delta exists (+1 line `gxh_dl_flush();` at gx_title_driver.cpp frame-loop head :1127 @a1797c6, uncommitted, owner GO pending). AUDIT-14-R0B.md sealed **R0B-GO-WITH-NOTES**; owner D1 **GO** 19:5x — the flush commit fires immediately after this docs band; not landed at time of writing this row. (AUDIT-13 X4: R2 STILL-CONDITIONAL.)
- **R9-3** [LAND-NOW-DOC-ONLY — re-inked] 2026-12-06 GX_CHAIN ladder VERIFIED face: E67 11 sections adversarially verified E133 (22/22 mech rows CONFIRM, 0 convictions); stamps S-1/S-2/S-3 applied 15:17. **Rung-0 LANDED a1797c6; Rungs 2-6 SEAT-READY behind Rung-1** (re-inked per AUDIT-13 X4). E67 §10 faces pre-date seat; kept as verified-at-15:17 historical + a1797c6 binding note. Era laws dossier E134 695L verified AUDIT-9 DOSSIER-SEAT-GO 0 convicts.
- **R9-4** [LAND-NOW-DOC-ONLY] 2026-12-06 char-select correction chain CLOSED: AUDIT-5 B9/B10 convictions verified E132 (pin-proven both faces, §7 repro 10/10); E135 tranche adds R11/R13/R14 citation-level rows (substance holds; proofs R-ROWS-PROOF-E203); unified plan AUDIT-7-takeover 1 op APPLIED 15:17 (E62 §ERRATA live, witnessed ERRATA-WITNESS-E191 + CORRECTED-ROLL-E202); E68 ARM-READY 4/4 gates, cite-clean. **Owner scope question (P3 CARD-3-vs-Rung-2) stands open** (AUDIT-11 R-1). CARD3-INTAKE: CURRENT (CARD3-FACE-E185.md:19); F5 settle-measurement is the seat's designed first act.
- **R9-5** [CONDITION: HELD-LATENT — STILL-CONDITIONAL] 2026-12-06 DISCLOSED-LATENT: slice manifests (vi_slice_manifest.txt, input_slices.sha256 — 4 entries) + vi_branch.mk DECOMP_SHA all pinned at 8369a016f face while era pin is 1c467e8cf6 (PREP-442-E121 verified both faces; gates PASS because checked against recorded face). Mandatory intake at next bump batch (BUMPBATCH-PLAN-E188). No action owed tonight; bump stays HELD (E69 land-or-die; #442 maintainer REVIEW 15:24 steered into E188). (AUDIT-13 X4: R5 STILL-CONDITIONAL HELD.)
- **R9-6** [LAND-NOW-DOC-ONLY — re-inked] 2026-12-06 meter truth after Rung-0: battery **19/19 CURRENT, UNCHANGED this rung** (post-SG-P `3b51539` face stands; 21/21 only post-Rung-1 with disclosed Δ+2 — E66 H9); run.sh two faces (file 14 / green-log 15) + DISCLOSED-RED rc=2 trial G4 (pre-existing, R24 + TRIAL-G4-E230.md); **goldens REV2 triple SURVIVED — MEASURED same-turn post-commit at a1797c6 (R36)**: attract :947 @a1797c6 / menu :948 @a1797c6 / scripted :1306/:1338/:1341 @a1797c6; **Rung-1 leg remains survive-PREDICTED** (three independent reasonings) (re-inked per AUDIT-13 CONVICT-4); input_test 17/17 + hg3 68/67 + waiver `b98aea33...5a91` shasum-MATCH re-verified zero-build (POSTR0-E233 §10-§12).
- **R9-7** [LAND-NOW-DOC-ONLY — number re-inked] 2026-12-06 wave 2026-12-06-A fleet face: **wave census at landing band: 166 units (Ornith 130 / Qwen4:high 30 / ThinkingCap:xhigh 6 — AUDIT-11 R-4; R33 restatement)** *(count as of 16:43 crossfoot; final day census pending W6 index — roster R40-R48 added ~20+ more units tonight; do NOT re-invent a number)*; papers index FULL-SEAL-SNAP-E205 + FINAL-CROSSFOOT-E225; tier eval EVAL-SUBS-20261206 (all four tiers KEEP; phantom-seal law fixed); checker tier doubled by owner (AUDIT-8 first product). (Re-inked per AUDIT-13 CONVICT-5 + 18:2x steer qualifier.)
- **Erratum a1797c6 (hunk count):** commit body said '12 hunks' — 12 logical hunks typed (H1a/H1b/H2/U-CHECK/H3/H4-installer/H4-handler/H5a/H5b/H6 + two comment-carriers); physical diff hunks = 9 (NUMSTAT-E257/AUDIT-12 X1). No code change implied.
- **Erratum a1797c6 (trial classification):** trial-G4 reclassified post-commit: harness strcmp-clone vs era positional bind law (TextureLoad.c:392 @pin 1c467e8cf6); disc-true asset vindicated; BRANCH-C authorized by owner this evening; own card + own commit follows.

## STATUS-REFRESH-10 (2026-12-06 midnight band, integrator; suite-face supersession; zero-build doc row)

- **R10-1** [CORRECTS R9-1/R9-6 run.sh clause — rows stay verbatim per ledger law] 2026-12-06 20:33/20:44 PST: full `run.sh` measured TWICE from scrubbed environments — first from the session shell with all GX_TITLE_* + PSO_F7_DIR explicitly unset (RC=0, 15 `EXIT=0`, hg3_trial 67/67, hg3_input 17/17), then under `env -i` with PATH-only isolation (RC=0, 15 `EXIT=0`, `BRINGUP GREEN`) — both at tip `1e05646` (post REFRESH-9/FLUSH/GITIGNORE band). The suite as-committed NEVER exports `GX_TITLE_GVM`; the T2-S1 supply walk inside `load_streamed_prs_texture` (hg3_trial_seam.cpp:174-175 @a1797c6) returns the era absent-supply value and the G4 counter-check never fires. All afternoon `run.sh rc=2 = trial: G4 fail bound 20 expected 21` faces (R24 16:2x, R36 17:49) were INHERITED-ENV supply-live mode from the 17:01 capture shell — SECOND incidence of the SHELL-ENV BLEED class, this time on the suite leg itself; no committed face of the suite was red since `8ccebae`.
- **R10-2** [LAW STANDS, SCOPE MOVES] The trial-G4 physics finding is NOT retracted: under supply-live invocation (GX_TITLE_GVM exported) the harness strcmp-clone at hg3_trial_seam.cpp:212 @a1797c6 still disagrees with the era positional bind law (TextureLoad.c:392 @pin 1c467e8cf6), disc-true asset vindicated (E301 raw parse, E319 SUPPLY-FACE STABLE 27/27). BRANCH-C stays owner-AUTHORIZED but is re-scoped from suite-gate to supply-live correctness — it gates future title-live/CARD-3 supply runs, not the meter. Supply-live mode ALSO exposes a second pre-G4 gate found tonight (`env -i` direct trial run with GVM+PSO_F7_DIR exported exits 9 at the F7 English-only load_fonts FATAL, LB-3, BEFORE reaching G4): supply-live bring-up needs either the non-English font set staged or the leg reordered — morning owner conversation (D8).
- **R10-3** [RECEIPTS] clean logs: /tmp/postland_runsh_2033.log, /tmp/cleanenv_runsh_2044.log (RC lines + 15 EXIT=0 greps). 82c6a99 FLUSH body's inherited-red clause is corrected-by-supersession by this row (commit bodies are immutable; this is the append-only fix). README :75 suites row needs NO change — its 2026-12-05 GREEN 15/15 stamp is now re-certified at 1e05646 by this band. AI-assisted.

## STATUS-REFRESH-11 (2026-12-06 late band, integrator; AUDIT-16 fold record + one correction row; zero-build)

- **R11-1** [CORRECTS R9-2 face-clause — row stays verbatim] 2026-12-06 21:0x: R9-2's phrase "(+1 line `gxh_dl_flush();` at gx_title_driver.cpp frame-loop head :1127 @a1797c6, uncommitted)" carries a face mismatch caught by AUDIT-16-DOCSPATCH.md (S5/S8, sealed 20:43): at committed `a1797c6` the frame-loop head is :1125 and :1127 reads `if (!g_menu_open) {` — :1127 was the WORKTREE face of the then-held line. Final state at time of writing: the line IS committed as `82c6a99` (P3-RUNG0b-FLUSH-1, owner GO 19:5x, landing receipts in its body) where :1127 is its committed-face position; the "uncommitted/GO pending" wording was accurate at paste time (20:3x) and is superseded by this dated row per ledger law. Public tip now `e7d48ea`.
- **R11-2** [FOLD RECORD] tonight's docs band closed with quadruple witness E303 (sheet) / E311 (33-row recheck: 31 APPLY-CLEAN, 0 SHIFT, 2 fleet-side MISS-as-written) / AUDIT-13 (DOCS-GO-WITH-CORRECTIONS) / AUDIT-16 (GO-WITH-CORRECTIONS). Corrections dispositioned: applied-at-paste = R9-1 `@pin 1c467e8cf6` on the TTitleScene.cpp:383/:205 cite + owner-word tense on R9-1/R9-2 (both disclosed in the 18a504e body); declined-optional = TextureLoad.c ":424 expr" precision (392 @pin is the function-head cite, pin-safe); accepted-cosmetic = blank line between REFRESH-9 header and first bullet (E303 pre-rendered block shape); post-dated by R11-1 = the R9-2 face clause. Fleet-side P-row notes (E311 S2-F2/F3, P3/P4 bold-face) bind at pack apply, no repo effect. Rung-1 paper separately adjudicated READY by AUDIT-15 (SEAT-GO-WITH-CORRECTIONS, 5 prose stamps, zero gate/needle defects) for the morning GO. AI-assisted.
