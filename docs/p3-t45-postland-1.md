# P3-T45-POSTLAND-1 — post-landing recheck of T4/T5 briefs + consolidate + arm cards vs HEAD `684405a` (ZERO-BUILD, 2026-12-01)

Purpose: re-verify every needle, fnv cite and line-cite in the five pre-landing docs against current HEAD content, and emit per-row CONFIRMED / SHIFT(line-delta) / BROKEN verdicts with live-HEAD values. Pack row 8 (T4-synth-subset; wake-pack row 8 / morning-pack §8 row 8) may not seat until this recheck is CONFIRMED. Distinct from the m3u lane's pointer doc `docs/p3-t45-post-land-recheck-1.md` (ABSENT at HEAD — in flight; not touched, not a substitute for it).

Method: committed reads `git show HEAD:<path>` / `git ls-tree` / `git grep` / `git log` only; working tree never read as source; era reads object-level at pin `8369a016f` (submodule checkout untouched, never checked out); local_assets path-class listing + fnv pre-gate computation only (never contents as source); no builds, no launches, no capture runs. All cited shas re-verified `merge-base --is-ancestor` YES same-turn: `765c2b6` `73a430e` `3818bf5` `b8ff685` `08a9ab2` `f82e564` all YES. `93f0e5fa` / `d4382fcd` disclosed as waiver-LAW values, never ancestor-claimed. Identity: Scott Lowry.

**Intake HEAD re-resolved same-turn at write: `684405a` (`git rev-parse HEAD`). HEAD moved 3 docs-only commits since dispatch (3bbe762 STATUS-9 → 5778584 README-STATUS-2 → 684405a T9-POST-LAND-ANCHORS-1); host/ diff EMPTY; submodule gitlink `8369a016f` ls-tree same-turn, checkout untouched.**

## 1. Explicit re-read rows (the two stale-baseline rows)

| # | row | doc claim (stale) | live HEAD `684405a` | verdict |
|---|---|---|---|---|
| R1 | dirty-state expectation | 13 M (seat-5 era) | `git status --porcelain` == 0 M (`grep -c '^ M'` == 0) + 5 untracked `build/` dirs (`build/bringup` `build/gxdl` `build/gxwindow` `build/input` `build/vi_branch`) + `scratch/` | **CONFIRMED-AS-0-M** (dirt-errata `acaa1ca`/`765c2b6`/`73a430e` stands; 13-M rows re-read as 0-M) |
| R2 | waiver header | `d4382fcd…` (pre-v8) | `git show HEAD:host/bringup/waiver-header.sha256` == `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` | **CONFIRMED-93f0e5fa-ONLY** (d4382fcd superseded by f82e564; 93f0e5fa STABLE) |

## 2. SG-1 era re-extract (ps2 §1.1 pins, pin `8369a016f`)

All ranges read object-level at pin; payload bytes re-verified same-turn:

| Table (ps2 §1.1) | tip range | live HEAD pin | verdict |
|---|---|---|---|
| `title_texture_entries[21]` names (incl `f256_ad`) | :56-78 | `sed -n '56,78p'` == declaration `:56`, 21 entries `:57-77`, closing `:78`; `f256_ad` @:57 ✓ | **CONFIRMED** |
| `title_sprite_frames[46]` (incl `[10]` = `{256,32,0,0,0,0,255,31,0,0}`) | :102-149 | declaration `:102`, entries `:103-148` (46), closing `:149`; `[10]` = `{256, 32, 0, 0, 0, 0, 255, 31, 0, 0}` at **:113** | **CONFIRMED-PAYLOAD** — SHIFT on the table cite: ps2 §1.1 says `[10]` tip `:112`; live `:113` (+1). Bytes VERBATIM at the cited pattern; line-number cite off by one |
| `lobby_record_table[46]` | :152-199 | declaration `:152`, entries `:153-198` (46), closing `:199`; record-10 `(193.0f,338.0f)` @ **:163** (ps2 says :163 ✓) | **CONFIRMED** (NORM-IDENTICAL, `&title_texture_list` spell-out intact) |
| `title_texture_filename_table` | :203-205 | declaration `:203`, payload `:204`, closing `:205` | **CONFIRMED** |
| `title_background_tiles[8]` (`TitleBackground.cpp`) | :36-45 | declaration `:36`, 8 entries `:37-44`, closing `:45` | **CONFIRMED** |

## 3. Supply pair fnv + Title_eng gate (T4 P11/P12; T5 Q5/Q6)

| # | check | expected | live HEAD `684405a` | verdict |
|---|---|---|---|---|
| S1 | `ls host/bringup/local_assets | grep -c title_synth` | 2 | 2 (`title_synth.gvm` + `title_synth.slices.json`) | **CONFIRMED** |
| S2 | fnv1a64 (repo prime `0x100000001B3`, offset `0xCBF29CE484222325` — NOT std FNV-1a) of `title_synth.gvm` | `0xFC1F1EB79CB71A66` (65606 B) | size **65606 B**; fnv == **`0xFC1F1EB79CB71A66`** | **CONFIRMED** (byte-for-byte) |
| S3 | `ls host/bringup/local_assets | grep -ci Title_eng` | 0 (synth-subset ONLY, stop-9) | **0** | **CONFIRMED** |
| S4 | `git ls-files | grep -ciE '\.png$|\.ppm$|capture'` | 0 | 0 | **CONFIRMED** |
| S5 | `git status --porcelain | grep -cE '^\?\? .*(\.png|\.ppm)'` | 0 | 0 (only build/ scratch) | **CONFIRMED** |

## 4. Title surface + receipts (T4 P10/P14; T5 Q1/Q2)

| # | check | expected | live HEAD `684405a` | verdict |
|---|---|---|---|---|
| T1 | `git ls-tree HEAD host/gx/dl/ | grep -c title` | 0 (intake) | **0** | **CONFIRMED** (T4 unlanded) |
| T2 | `git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'title:'` | 0 (intake) | **0** | **CONFIRMED** |
| T3 | `git show HEAD:host/gx/preview/preview.sh | grep -c 'title-synth\|title-genuine'` | 0 (intake) | **0** (`grep -c title` == 0) | **CONFIRMED** |
| T4 | `git show HEAD:host/gx/dl/gx_title_driver.cpp | grep -c 'GX_TITLE_'` | 0 (file absent) | file ABSENT; `git grep -c 'GX_TITLE_' HEAD -- host/` == 0 hits | **CONFIRMED** |
| T5 | `git log --oneline | grep -i 'P3-T4-SYNTH-1'` | absent | **absent** | **CONFIRMED** (no receipt) |
| T6 | `git show HEAD:docs/p3-t4-synth-1.md` | absent | **absent** (`fatal: path ... does not exist`) | **CONFIRMED** |
| T7 | `git show HEAD:docs/p3-t5-capture-1.md` | absent | **absent** | **CONFIRMED** |
| T8 | k4 0→11/12 pinned at FIRST T4 landing receipt | pinned at receipt (never from paper) | k4 intake = 0; receipt absent; **NOT YET PINNED** | **CONFIRMED-AS-NOT-YET-LANDED** (k4 remains 0; 11/12 pending at T4 receipt) |

## 5. Needle re-verify at live HEAD (T4 P14 / P6 / P7 / P1 / P2 / P13 / T5 Q8 / Q7)

| # | needle | expected (doc) | live HEAD `684405a` | verdict |
|---|---|---|---|---|
| N1 | `host/gx/dl/gx_dl.mk` `menu: $(BIN)/gx_menu` (:33) | count==1 | **:33, count==1** | **CONFIRMED** |
| N2 | `host/gx/dl/gx_dl.mk` link row `$(BIN)/gx_menu: $(OUT)/gx_menu_driver.o … \\` (:104) | count==1 | **:104, count==1** | **CONFIRMED** |
| N3 | `host/gx/preview/preview.sh` :54 case alternation | needle text unique at :54 | **:54** `case "$SUBJECT" in window|dl|menu|logo|logo-genuine|frames-genuine)` — alternation text count==3 across file (:6 comment / :54 case / :55 usage echo), per-line count==1 each | **CONFIRMED** |
| N4 | `host/gx/preview/preview.sh` :6 comment usage | present | **:6** `# usage: preview.sh <window|dl|menu|logo|logo-genuine|frames-genuine> …` | **CONFIRMED** |
| N5 | `host/gx/preview/preview.sh` :55 usage echo | present | **:55** `echo "usage: preview.sh <…>" >&2; exit 2;; esac` | **CONFIRMED** |
| N6 | `host/gx/preview/preview.sh` OUTDIR refusal `:60` era (never committable) | present | **:60** `case "$OUTDIR" in "$R"/*) echo "preview: OUTDIR must live OUTSIDE the repo ($R): proof frames are never committable" >&2; exit 2;; esac` | **CONFIRMED** |
| N7 | `host/gx/preview/preview.sh` exit-3 channel `:40` era | present | **:40** `# exit: 0 green | 2 usage | 3 subject unavailable (genuine subjects' local_assets) | 4 preflight TCC known-mode` | **CONFIRMED** |
| N8 | `host/input/include/pso_input.h` :69-70 | `ControllerInputContext *pad` (v8) | **:69-70** `s32 pso_era_test_pressed_buttons_packed(ControllerInputContext *pad, s32 mask)` / `…previous_buttons_packed(ControllerInputContext *pad, s32 mask)` | **CONFIRMED** (v8 LANDED — brief's P1 LIVE:void* FAIL stale) |
| N9 | `host/gx/vi_branch.mk` `DECOMP_SHA :=` | `8369a016f` present | **:25** `DECOMP_SHA  := 8369a016f` | **CONFIRMED** (v7–v11 batch `f82e564` landed, probe v4 GREEN per STATUS.md + receipt `c639659`) |
| N10 | `host/bringup/hg3_trial_seam.cpp` `g9_log[` @:28 | 256 (T3 unlanded) | **:28** `const char *g9_log[256];` | **CONFIRMED-AS-T3-UNLANDED** (doc's queue-expected 512 ≠ live 256; flip belongs to T3) |
| N11 | `host/bringup/hg3_trial_test.cpp` hg3 truth | 63 truth (label 64) queue-expected | **label 64 / truth 63** (`grep -c 'CHECK('` == 64; `grep 'CHECK(' | grep -vc '^\s*#'` == 63) | **CONFIRMED** (T3 unlanded; doc expects 67/68 post-T3) |
| N12 | `host/gx/dl/gx_logo_driver.cpp` driver `CHECK(` | 42 (MUST-NOT) | **42** | **CONFIRMED** |
| N13 | `host/gx/dl/gx_menu_driver.cpp` `define RB_CANARY_MAX` | 7 (R-c unlanded) | **:57** `#define RB_CANARY_MAX 7` | **CONFIRMED** (doc expects 12 post-R-c; flip belongs to R-c) |
| N14 | `host/gx/dl/gx_menu_driver.cpp` printf | 14/14 queue-expected (post-R-c); file-grep naive 8 ≠ meter | **file-grep naive 8**; run.sh printf 13/13 pre-R-c (per `c639659` seat-5 receipt) — 14/14 NOT met (R-c unlanded) | **SHIFT-BY-QUEUE-STATE** (14/14 is post-R-c expectation; live 13/13, naive 8) |
| N15 | gitlink `external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | **`8369a016f5f2ca900945c77e2c43a31989e13975`** (ls-tree, submodule checkout untouched) | **CONFIRMED** |
| N16 | waiver sha256 | `93f0e5fa…` (post-v8) | **`93f0e5fa…`** (see R2) | **CONFIRMED** |

Frames suite `24/24 · exit 37/37 · settled 25/25` (T4 §5 / T5 §7 / consolidate §1 item 4): **NOT-RECHECKED-AT-RECHECK** — run.sh receipt-only figures (c639659 receipt carries EXIT=0 15 = 14 legs + 1 dup; no frames suite figure printed there); zero-build law forbids re-running. Flagged NOT-YET-VERIFIED.

## 6. Per-doc verdicts

| doc (sha @ HEAD) | recheck verdict | seat-ready |
|---|---|---|
| `docs/p3-t4-seat-brief-1.md` @ `765c2b6` (over `2d1398b`) | Preconditions P1/P2/P3/P6/P7/P8/P9/P10/P11/P12/P13/P14 GO (12); P4/P5 FAIL (T3/T2 unlanded 256/63; R-c unlanded 7) (2). Stale LIVE:void*/d4382fcd/256-63/7 rows superseded by f82e564. Needle N8 now GO (was FAIL). SG-1 payloads byte-verified at pin with one line-cite SHIFT (:112→:113). | **NO — NOT seat-ready** (P4/P5 blockers) |
| `docs/p3-t5-seat-brief-1.md` @ `73a430e` (over `9e937b8`) | Q1/Q2/Q4 FAIL (T4 unlanded; no receipt; T3 unlanded); Q3/Q5/Q6/Q7 GO (waiver 93f0e5fa; pair 2 + fnv ✓; Title_eng 0; OUTDIR :60 + exit-3 :40 present); Q8 mixed (driver 42 ✓; menu 13/14 pre-R-c; frames not re-verifiable). | **NO — NOT seat-ready** (Q1/Q2/Q4) |
| `docs/p3-t45-consolidate-1.md` @ `3818bf5` | T4 §1 spot-verify: k4 receipt ABSENT (FAIL); ls-tree title 0 (expected ≥2 — FAIL); gx_dl.mk title: 0 (FAIL); preview.sh title 0 (FAIL); GX_TITLE_ lines 0 (FAIL); banner line absent (FAIL); Δ0 rows hg3 64/63 (≠67/68 — T3 unlanded), g9_log 256 (≠512 — T3 unlanded), driver 42 ✓, RB_CANARY_MAX 7 (≠12 — R-c unlanded), Title_eng 0 ✓, exit-3 :40 ✓. T5 §2 spot-verify: receipt ABSENT (FAIL); exit-3 leg absent; OUTDIR :60 + :40 ✓; images 0 ✓; fnv receipt-stated n/a (receipt absent). Era-color §2 witness row 9 = (222,222,222,255) ✓ VERBATIM vs live `docs/p3-era-color-bytework-1.md` §2 (menu-font/menutext01_e/hyouji_a rows all match). | **NO — NOT dispatchable** (T4 not landed) |
| `docs/p3-t4-arm-1.md` @ `b8ff685` | §1 verify rows 1-9: HEAD re-resolved `684405a` ✓; no `P3-T2-SEAT-1`/`P3-T3-SEAT-1` in history ✓ (abort row 1 fires: T2/T3 unlanded); `:28` `g9_log[256]` ✓; hg3 truth 63 ✓; ls-tree title 0 ✓; gx_dl.mk title: 0 ✓; preview.sh title 0 ✓; `GX_TITLE_` 0 ✓; 0-dirt ✓; gitlink `8369a016f` ✓. Supply row: pair 2 + fnv ✓ (abort row 2 NOT fired). SG-1 row: seat still re-extracts per ps2 §1.1 (verified above, +1 line-cite SHIFT). **EXPLICIT pointer doc `docs/p3-t45-post-land-recheck-1.md` ABSENT at HEAD** — dispatch gate NOT satisfied; this file is NOT that pointer doc. | **NO — NOT dispatchable** (abort row 1 + pointer-doc absent) |
| `docs/p3-t5-arm-1.md` @ `08a9ab2` | §1 verify rows: no `P3-T4-SYNTH-1` in history ✓ (abort row 1 fires: T4 unlanded); receipt absent ✓; ls-tree title 0 ✓; preview.sh title-synth/genuine 0 ✓; gx_dl.mk title: 0 ✓; gx_title_driver.cpp absent ✓; 0-dirt ✓; gitlink ✓. Supply row: pair 2 + fnv ✓. | **NO — NOT dispatchable** (abort row 1 + pointer-doc absent) |
| `docs/p3-wake-pack-1.md` §9 rows 8-9 (HEAD) | Row 8 (T4-synth-subset): brief `765c2b6` (over `2d1398b`) ✓, checklist `3818bf5` ✓, gate text (SG-1 re-extract byte-for-byte ✓ / synth pair fnv pre-launch ✓ / Title_eng 0 ✓ / k4 0→11/12 at receipt — NOT YET) ✓ textually. Row 9 (T5-capture N=121): brief `73a430e` (over `9e937b8`) ✓, checklist `3818bf5` ✓, gate text (determinism double-run FIRST ✓ / wire-stream gate greps Q2 receipt same-turn ✓ / OUTDIR hard stop ✓ / waiver `93f0e5fa`-only ✓) textually. **SHIFT**: wake-pack rows 8-9 say arm card "none — TBD (no arm-card doc)" — STALE: arm cards `b8ff685` (T4) and `08a9ab2` (T5) LANDED after the pack. | Row 8: **NO** (T4 unlanded); Row 9: **NO** (T4 unlanded) |

## 7. Key adjudications (the rows the chain gate cares about)

- **SG-1 byte-for-byte**: payloads CONFIRMED at pin `8369a016f` (all 5 §1.1 ranges); ONE line-cite SHIFT in ps2 §1.1 table — `[10]` tip `:112` vs live `:113` (+1; bytes at :113 match the cited pattern exactly). The T4 brief's P9 instruction ("payloads match ps2 §1.1 table byte-for-byte") is satisfiable at seat; the :112 cite is stale-by-one.
- **Synth pair fnv** `0xFC1F1EB79CB71A66` pre-launch cite: **CONFIRMED byte-for-byte** (65606 B, pair 2).
- **Title_eng 0 synth-subset-ONLY (stop-9)**: **CONFIRMED** (grep -ci == 0; synth-subset remains the only tonight-legal T4 shape).
- **k4 0→11/12 at first T4 receipt**: intake k4 = 0 CONFIRMED; receipt ABSENT; 11/12 pinned at the T4 landing receipt — NOT YET.
- **T5 determinism double-run FIRST leg**: NOT-RECHECKED-AT-RECHECK — doc §4 gates cite it (run LEG 1 twice, byte-identical; any nondeterminism = harness defect, STOP); wake-pack row 9 gate cites it. Zero-build law: no capture runs at this recheck. Flagged NOT-YET-VERIFIED.
- **OUTDIR-outside-repo hard stop**: **CONFIRMED** — preview.sh `:60` refuses in-repo OUTDIR exit-2 ("proof frames are never committable"); exit-3 channel `:40` intact; images in repo 0; porcelain pngs 0; artifacts stay under `/tmp` path-class.

## 8. Exact counts

- 5 docs read (T4 brief `765c2b6`, T5 brief `73a430e`, consolidate `3818bf5`, T4 arm `b8ff685`, T5 arm `08a9ab2`) + wake-pack §9 rows 8-9 (HEAD) — **6 read-sources, 0 collisions with target file**.
- T4 brief preconditions: 12 GO / 2 FAIL (P4, P5) / 0 unverifiable.
- T5 brief Q-rows: 4 GO / 3 FAIL / 1 mixed (Q8).
- Consolidate §1 T4 spot-verify: 5 PASS (driver 42, Title_eng 0, exit-3 :40, hg3-label 64/truth 63 consistent-with-T3-unlanded, RB_CANARY_MAX 7 consistent-with-R-c-unlanded) / 5 FAIL (k4 receipt, ls-tree, gx_dl.mk, preview.sh, GX_TITLE_ lines, banner) — T4 NOT landed.
- Arm cards: 0/2 dispatchable (both abort rows fire).
- All cited shas `merge-base --is-ancestor` YES same-turn: `765c2b6` `73a430e` `3818bf5` `b8ff685` `08a9ab2` `f82e564` — 6/6 YES.
- Zero-BUILD honored: no make/ninja/run.sh/preview/binary run; no build/ writes.

## 9. Explicit non-goals / NOT-YET rows

- k4 11/12 pin — NOT YET (T4 receipt absent).
- Terminal k4 12–14 pin (T5) — NOT YET (T5 receipt absent).
- Determinism double-run FIRST leg — NOT YET (seat-only, zero-build).
- Frames suite `24/24 · 37/37 · 25/25` — NOT YET (run.sh receipt-only; no frames figure in c639659 receipt; no builds).
- hg3 67/68 + g9_log 512 + RB_CANARY_MAX 12 + menu 14/14 — NOT YET (T3/R-c unlanded; queue-expected).
- `docs/p3-t45-post-land-recheck-1.md` (m3u lane) — ABSENT at HEAD; arm cards' EXPLICIT pointer NOT satisfied by this doc.

*Claims==stat: docs/p3-t45-postland-1.md (1 file)*
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t45-postland-1.md:57 needle "alternation text count==3 across file (:6 comment / :54 case / :55 usage echo), per-line count==1 each" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
