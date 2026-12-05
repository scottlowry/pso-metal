# P3-T45-SWEEP2-1 — second-sweep CONFIRM of the T4/T5 adopt-and-correct errata (docs only, ZERO-BUILD, 2026-12-01)

**Second-sweep CONFIRM of `docs/p3-t45-errata-1.md`** (c253a39) — the adopt-and-correct step (E-1..E-17) that the errata's §6 second-sweep CONFIRM duty names UN-DONE. This doc re-runs the errata's every re-typed row against the combined typed set at the current HEAD and CONFIRMs / REFUTES / MOVED-BY-E1E2s each. Fresh eyes; no row flipped by fiat.

**Intake HEAD re-resolved same-turn at write: `3ca51a3` (`git rev-parse HEAD`).** HEAD moved 3 docs-only commits since write (`58816c2` P3-MKFIX-CARD-1 · `bba9fee` P3-T9B-ARM-1 · `4a4efc3` P3-RC-HUNKRETYPE-1 — host/ diff EMPTY, zero code delta); re-resolved same-turn at commit step: **`4a4efc3`** — all values below re-verified identical at `4a4efc3` (RB_CANARY_MAX 8 @:57 · driver 1787 lines · 0 M · 0 porcelain png · g9_log[256] @:28 · gitlink held). Since the errata's own commit-step (`c253a39`, on `6a96d9d`) the queue advanced: `7600a02` (P3-E1-SHIFT-1) → `1a26292` (P3-ANCHOR-AUDIT-5) → `3ca51a3` (P3-E1-WITNESS-1) → `58816c2` → `bba9fee` → `4a4efc3`. All cited shas `merge-base --is-ancestor` YES same-turn: `c253a39` `23b251a` `611403f` `7600a02` `3f453c7` `aad13b8` `765c2b6` `73a430e` `3818bf5` `b8ff685` `08a9ab2` `684405a` `7ceddd4` `6a96d9d` `f82e564` `c639659` — 16/16 YES. `93f0e5fa…` disclosed as waiver-LAW value, never ancestor-claimed. Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn; checkout untouched; era reads object-level only (`git -C external/pso-decomp show 8369a016f:…`). No builds, no launches, no capture runs, no writes outside this doc. Identity: Scott Lowry.

**DRIFT DISCLOSURE (the headline fact of this sweep):** between the errata's write-step (`7ceddd4`) and its own commit-step (`6a96d9d`), **a3-fix E2 LANDED at `aad13b8`** (P3-A3FIX-E2 — `:919` l7p4-refix §3 chosen-block insert, 7 comment lines, 1780→1787, comment-only, 42 CHECKs unchanged, run.sh rc=0 15 EXIT=0, menu preview rc=0 **14/14 PASS** incl. new id-8 CA-A3-2 canary rc=9 REJECTED, TI 0.2625 / CANARY 0.6851 exact vs predicted). The errata's drift disclosure (§preamble, line 21) disclosed E1 (`3f453c7`) but stated "a3-fix E2 … **still UNLANDED**" — stale at its own commit-step and at HEAD. The errata's §1 preamble claims "every re-typed row is re-verified at the commit-step HEAD before the commit lands"; the stale rows below (E-6 RB_CANARY_MAX 7, E-12 dirt-state 1 M) prove that re-verify did not actually cover those rows.

## 1. Read-set and doc tips (re-resolved same-turn)

| doc (tip @ HEAD) | role | tip |
|---|---|---|
| `docs/p3-t4-seat-brief-1.md` | T4 brief (conviction base) | `765c2b6` (dirt-errata over `2d1398b`) ✓ |
| `docs/p3-t5-seat-brief-1.md` | T5 brief | `73a430e` (dirt-errata over `9e937b8`) ✓ |
| `docs/p3-t45-consolidate-1.md` | consolidate checklist | `3818bf5` ✓ |
| `docs/p3-t4-arm-1.md` | T4 arm card | `b8ff685` ✓ |
| `docs/p3-t5-arm-1.md` | T5 arm card | `08a9ab2` ✓ |
| `docs/p3-t45-postland-1.md` | conviction (23b251a) | `23b251a` ✓ |
| `docs/p3-t45-errata-1.md` | the errata (c253a39) | `c253a39` ✓ |
| `docs/p3-a3fix-absolutes-1.md` | a3-fix absolutes (post-E2 world) | `3150a1e` ✓ |
| `docs/p3-canary-ladder-1.md` | post-E1 canary-ladder truth table | `611403f` ✓ |
| `docs/p3-e1-shift-1.md` | post-E1/E2 shift pre-compute | `7600a02` ✓ |

Wake-pack §9 rows 8-9 (`docs/p3-wake-pack-1.md`, HEAD): arm-card cells **still read `none — TBD (no arm-card doc)`** (lines 427/428) — the errata's re-typed cells (`b8ff685`/`08a9ab2`) are the superseding authority, not the wake-pack doc itself (errata never edits convicted docs — correct discipline).

## 2. Per-row second-sweep verdicts (every re-typed row, E-1 through E-17)

Legend: **C** = CONFIRMED (live grep reproduces the errata claim) · **R** = REFUTED (live grep contradicts the errata claim) · **M** = MOVED-BY-E1E2 (errata claim stale post-E1/E2; post-E2 live value given, citing `docs/p3-e1-shift-1.md` 7600a02 deltas).

### E-1 (T4 P4, T3 unlanded — FAIL) — C
Live: `g9_log[256]` @:28 (`git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\['` → `28:const char *g9_log[256]; int g9_log_n;`); truth **63** (`grep 'CHECK(' | grep -vc '^\s*#'`); label **64** (`grep -c 'CHECK('`); 0 hits for `P3-T2-SEAT-1`/`P3-T3-SEAT-1` subject-anchored `git log --oneline | grep -E '^[0-9a-f]{7} P3-T[23]-SEAT-1 '`. T3 genuinely unlanded (not satisfiable at HEAD). Verdict: NOT-seat-ready — **CONFIRMED** (genuinely blocked).

### E-2 (T4 P5, R-c unlanded — FAIL) — C-STRUCTURE / M-SUBCLAIM
Live: `#define RB_CANARY_MAX 8` @:57 (post-E1, `3f453c7`); menu naive CHECK **8** / call-site **7** (`grep -c 'CHECK('` / `grep -cE '^\s*CHECK\('`); roster **1..8** (`grep -oE 'spawn_canary\([0-9]'` → 8 calls); menu wc **471**; `A88C5A36` **0** (R-c unlanded); `0.4964` **0** (post-E1/E2); driver **1787** lines (post-E2). Errata claim "menu 14/14 NOT met (run.sh printf 13/13 pre-R-c per c639659)": **M** — post-E2 `aad13b8` landed "menu preview rc=0 14/14 PASS (13 pre-existing legs byte-identical + new id-8 CA-A3-2 canary rc=9 REJECTED)". Menu preview legs moved 13→14 at E2; the run.sh printf meter (13/13 per c639659, pre-E2) remains zero-build-unverifiable; R-c's 14/14 target (roster 1..12 + A88C5A36 chrome-page CHECK) still NOT met. Verdict: **C** on the blocker (R-c unlanded, `RB_CANARY_MAX 8 ≠ 12`); **M** on the menu 14/14 sub-claim. NOT-seat-ready — CONFIRMED.

### E-3 (T5 Q1, T4 unlanded — FAIL) — C
Live: `ls-tree HEAD host/gx/dl/ | grep -c title` → **0**; `preview.sh | grep -c 'title-synth\|title-genuine'` → **0**; `gx_dl.mk | grep -c 'title:'` → **0**; `git show HEAD:host/gx/dl/gx_title_driver.cpp` → **fatal: path does not exist**; `git grep -c 'GX_TITLE_' HEAD -- host/` → **0 hits**. NOT-seat-ready — CONFIRMED (genuinely blocked).

### E-4 (T5 Q2, T4 receipt absent — FAIL) — C
Live: `git log --oneline | grep -E '^[0-9a-f]{7} P3-T4-SYNTH-1 '` → **0 hits**; `git show HEAD:docs/p3-t4-synth-1.md` → **fatal: path does not exist**; k4 intake **0** (title surface 0). NOT-seat-ready — CONFIRMED (genuinely blocked).

### E-5 (T5 Q4, T3 unlanded — FAIL) — C
Identical to E-1: cap 256 @:28, truth 63, label 64, 0 P3-T2/T3-SEAT-1 subjects. NOT-seat-ready — CONFIRMED.

### E-6 (consolidate T4-section NOT-landed — 6 FAIL adopted) — C-6 / R-1 Δ0
6 FAIL rows: k4 receipt ABSENT ✓ · ls-tree title **0** ✓ · gx_dl.mk `title:` **0** ✓ · preview.sh title **0** ✓ · `gx_title_driver.cpp` ABSENT (grep 0) ✓ · banner line absent (file absent) ✓ — all **CONFIRMED**.
Δ0 rows: hg3 label **64** / truth **63** ✓ (≠ 67/68, T3 unlanded) · g9_log cap **256** ✓ (≠ 512, T3 unlanded) · driver `CHECK(` **42** ✓ (MUST-NOT) · **RB_CANARY_MAX `7` @:57 — REFUTED (live `8` @:57, post-E1 `3f453c7`; errata's own drift disclosure + E-2 + adoption table all say 8 — the Δ0 row is a stale pre-E1 value)** · Title_eng `ls | grep -ci Title_eng` → **0** ✓ (stop-9 synth-only) · exit-3 channel `:40` present ✓.

### E-7 (T4 arm card §4 abort row 1 — FAIL adopted) — C
Live: 0 `P3-T2-SEAT-1`/`P3-T3-SEAT-1` subjects ✓ · `:28` `g9_log[256]` ✓ · hg3 truth **63** (label 64) ✓ · ls-tree title **0** ✓ · gx_dl.mk `title:` **0** ✓ · preview.sh title **0** ✓ · `git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/` → **0** ✓. Abort row 1 **FIRES** — CONFIRMED (NOT dispatchable; do NOT dispatch).

### E-8 (T5 arm card §4 abort row 1 — FAIL adopted) — C
Live: 0 `P3-T4-SYNTH-1` subjects ✓ · `docs/p3-t4-synth-1.md` ABSENT ✓ · ls-tree title **0** ✓ · preview.sh `title-synth|title-genuine` **0** ✓ · gx_dl.mk `title:` **0** ✓ · `gx_title_driver.cpp` ABSENT ✓. Abort row 1 **FIRES** — CONFIRMED (NOT dispatchable; do NOT dispatch).

### E-9 (absent pointer doc — FAIL adopted) — C
Live: `git show HEAD:docs/p3-t45-post-land-recheck-1.md` → **fatal: path does not exist**. Pointer doc ABSENT — CONFIRMED (dispatch gate NOT satisfied; errata is not that pointer doc — correct).

### E-10 (wake-pack rows 8-9 stale arm-card cells — SHIFT adopted) — C
Live: T4 arm tip `git log -1 --format='%h %s' -- docs/p3-t4-arm-1.md` → `b8ff685` ✓; T5 arm tip → `08a9ab2` ✓. Cells corrected in the errata (the superseding authority — wake-pack itself unchanged at HEAD, still `none — TBD`, which is expected: errata never edits convicted docs). Row gate text residuals (row 8: SG-1 ✓ / pair fnv ✓ / Title_eng 0 ✓ / k4 NOT YET; row 9: double-run NOT YET / wire-stream NOT YET / OUTDIR ✓ / waiver ✓) — CONFIRMED. Rows 8-9 remain **NOT seat-ready** — CONFIRMED.

### E-11 (SG-1 line-cite SHIFT — CONFIRMED-GO) — C (5/5 ranges, ≥3 required)
Verified object-level at pin `8369a016f` (`git -C external/pso-decomp show 8369a016f:…`):
- `title_texture_entries[21]` (`src/pso/ui/frontend/TTitleScene.cpp`) :56-78 — declaration :56, 21 entries :57-77, closing :78; `f256_ad` @:57 ✓
- `title_sprite_frames[46]` :102-149 — declaration :102, 46 entries :103-148, closing :149; `[10]` = `{256, 32, 0, 0, 0, 0, 255, 31, 0, 0}` @:113 (+1 vs ps2 §1.1 `:112` — the named SHIFT) ✓
- `lobby_record_table[46]` :152-199 — declaration :152, 46 entries :153-198, closing :199; record-10 `(193.0f,338.0f)` @:163 ✓
- `title_texture_filename_table` :203-205 — declaration :203, payload :204, closing :205 ✓
- `title_background_tiles[8]` (`TitleBackground.cpp`) :36-45 — declaration :36, 8 entries :37-44, closing :45 ✓

All 5 ranges match the errata's claim, with the one named line-cite SHIFT (:112→:113, +1, bytes verbatim). CONFIRMED.

### E-12 (dirt-state + waiver — CONFIRMED-GO) — R / M
Waiver `git show HEAD:host/bringup/waiver-header.sha256` → `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` — **CONFIRMED** (post-v8 one-disclosed-commit state).
Dirt-state `git status --porcelain | grep -c '^ M'` → **0** (untracked: 5 `build/` dirs + `scratch/` + sibling doc `docs/p3-t9b-arm-1.md`) — errata claimed **1 M** (`M host/gx/dl/gx_logo_driver.cpp`, the in-flight E2 hunk). **REFUTED/MOVED-BY-E1E2**: the sibling's in-flight E2 hunk landed at `aad13b8` before this errata's own commit-step (`6a96d9d`); the row survived unchanged. Live dirt-state is 0 M. Dirt-errata `acaa1ca`/`765c2b6`/`73a430e` stands (authoritative command == 0). CONFIRMED on the errata's intent (0 M at HEAD); REFUTED on the stated value (1 M).

### E-13 (supply pair fnv + Title_eng 0 — CONFIRMED-GO) — C
Live: `ls host/bringup/local_assets | grep -c title_synth` → **2** (`title_synth.gvm` + `title_synth.slices.json`, untracked path-class — never committed, same method as the errata/postland); fnv1a64 (repo prime `0x100000001B3`, offset `0xCBF29CE484222325`) of `title_synth.gvm` → size **65606 B**, fnv == **`0xFC1F1EB79CB71A66`** (re-computed same-turn) ✓; `ls … | grep -ci Title_eng` → **0** ✓ (stop-9 synth-subset-only); `git ls-files | grep -ciE '\.png$|\.ppm$|capture'` → **0** ✓; `git status --porcelain | grep -cE '^\?\? .*(\.png|\.ppm)'` → **0** ✓. CONFIRMED.

### E-14 (T4 P1/P2/P3/P6/P7/P8/P9/P10/P11/P12/P13/P14 — CONFIRMED-GO) — C (11 GO + P13-driver; P13-menu M)
- P1 (v8): `pso_input.h` :69-70 — both lines `ControllerInputContext *pad` ✓ GO.
- P2 (v9): `vi_branch.mk` :25 `DECOMP_SHA  := 8369a016f` (double-space in-place edit, line unchanged) ✓ GO.
- P3 (waiver): `93f0e5fa…` (E-12) ✓ GO.
- P6 (preview first-lander zone): `:54` case alternation (per-line count 1; 3 hits across file: :6 comment / :54 case / :55 echo) ✓ · `:55` usage echo ✓ · `:6` comment usage ✓ GO.
- P7 (T6a state): `gx_dl.mk` :33 `menu: $(BIN)/gx_menu` (count 1) ✓ · :104 `gx_menu: $(OUT)/gx_menu_driver.o … \\` (count 1) ✓ GO.
- P8 (era-pin HELD): gitlink `8369a016f…` ✓ GO.
- P10 (k4 zero at intake): ls-tree title 0 ✓ · gx_dl.mk `title:` 0 ✓ · preview.sh title 0 ✓ GO.
- P11 (supply pair): 2 + fnv (E-13) ✓ GO.
- P12 (era-art gate): Title_eng 0 (E-13) ✓ GO.
- P13 (driver/menu/frames baseline): driver `CHECK(` **42** ✓ (MUST-NOT — unchanged through E1/E2, comment-only); menu 14/14 printf NOT met — **M** (post-E2 menu preview 14/14 PASS; run.sh printf 13/13 per c639659 pre-E2, zero-build-unverifiable); frames suite 24/24·37/37·25/25 NOT-RECHECKED — seat-only (unchanged).
- P14 (needle inventory): `:33` count 1 ✓ · `:104` count 1 ✓ · `:54` per-line count 1 ✓ · `:6`/`:55` present ✓ GO.
Verdict: P1/P2/P3/P6/P7/P8/P9/P10/P11/P12/P14 **CONFIRMED-GO (11 rows, incl P9 SG-1 with the one named line-cite SHIFT)**; P13 GO on driver 42 leg only; menu/frames NOT met (menu M, frames seat-only).

### E-15 (T5 Q3/Q5/Q6/Q7 — CONFIRMED-GO) — C (4 rows)
- Q3 (v8+v9): waiver `93f0e5fa…` (E-12) ✓.
- Q5 (supply pre-launch gate): pair 2 + fnv `0xFC1F1EB79CB71A66` (E-13) ✓.
- Q6 (era-art gate): Title_eng 0 (E-13) ✓.
- Q7 (landed shared laws): `preview.sh | grep -n 'never committable'` → `:60` ✓ · `grep -n 'subject unavailable'` → `:40` ✓.
Verdict: Q3/Q5/Q6/Q7 **CONFIRMED-GO**.

### E-16 (T5 Q8 — MIXED) — C-driver / M-menu / NO-frames / C-k4-NOT-YET
- Driver 42 ✓ (GO).
- Menu 14/14 printf — **M**: post-E2 menu preview rc=0 **14/14 PASS** (13 pre-existing legs byte-identical + new id-8 CA-A3-2 canary rc=9 REJECTED; roster 1..8; RB_CANARY_MAX 8; A88C5A36 0; 0.4964 0 — R-c still unlanded). Not GO for dispatch.
- Frames suite 24/24·37/37·25/25 — **NO** (zero-build; run.sh receipt-only; still NOT-RECHECKED).
- k4 intake == Q2 receipt figure — **NOT YET** (receipt absent, E-4).
Verdict: **MIXED** — driver GO; menu MOVED-BY-E1E2 (preview legs 14/14 post-E2); frames NO; k4 NOT YET.

### E-17 (wake-pack rows 8-9 gate-text residuals — both NO) — C
- Row 8: SG-1 ✓ (E-11) · pair fnv ✓ (E-13) · Title_eng 0 ✓ (E-13) · k4 0→11/12 at receipt **NOT YET** (E-4). NO — NOT seat-ready.
- Row 9: determinism double-run FIRST — **seat-only, NOT-RECHECKED** (zero-build) · wire-stream gate greps Q2 receipt same-turn — **NOT YET** (E-4) · OUTDIR hard stop ✓ (E-15) · waiver `93f0e5fa`-only ✓ (E-12). NO — NOT seat-ready.
Verdict: rows 8-9 NOT seat-ready — CONFIRMED.

## 3. Spot-checks — the conviction rows the errata declared still-blocked (genuinely blocked?)

| # | row | errata claim | live HEAD 4a4efc3 | verdict |
|---|---|---|---|---|
| S1 | T3 g9_log cap | 256 @:28 (not 512) | `:28 const char *g9_log[256];` ✓ (no P3-T3-SEAT-1 in history) | GENUINELY BLOCKED |
| S2 | R-c RB_CANARY_MAX | 8 (not 12) | `:57 #define RB_CANARY_MAX 8` ✓ · A88C5A36 **0** · 0.4964 **0** · roster 1..8 | GENUINELY BLOCKED |
| S3 | title surface | 0s | ls-tree title **0** · gx_dl.mk `title:` **0** · preview.sh title **0** · gx_title_driver.cpp ABSENT · `GX_TITLE_`/`GX_TITLE_SYNTHETIC` **0 hits** | GENUINELY BLOCKED |
| S4 | k4 | 0 (not 11/12) | receipt absent (no P3-T4-SYNTH-1 subject) · docs/p3-t4-synth-1.md ABSENT · title surface 0 | GENUINELY BLOCKED |

No blocked row has secretly become satisfiable — with ONE named exception: the **menu 14/14 preview** sub-claim (E-2/E-14-P13/E-16) is stale post-E2 (menu preview rc=0 14/14 PASS at `aad13b8`). The R-c blocker itself (`RB_CANARY_MAX 8 ≠ 12`, roster 1..8, A88C5A36 0, 0.4964 0) stands.

## 4. SG-1 byte-for-byte at pin `8369a016f` (independently re-derived — ≥3 of 5 required; all 5 verified)

All 5 ps2 §1.1 ranges verified object-level at pin (see E-11 table). Payload bytes match the errata's claim; the one named SHIFT (ps2 §1.1 `[10]` tip `:112` vs live `:113`, +1, bytes verbatim at :113) is confirmed and is the only SHIFT in the set. The T4 brief's P9 instruction ("payloads match ps2 §1.1 table byte-for-byte") remains satisfiable at seat (needle-not-line).

## 5. Counts

- **Rows verified this sweep:** 17 errata rows (E-1..E-17), 16 FAIL/SHIFT re-typed rows + E-11 SG-1 + E-12 dirt/waiver + E-13 supply + E-14 (11 GO + P13 driver) + E-15 (4 GO) + E-16 (MIXED) + E-17 (2 NO).
- **CONFIRMED:** E-1 ✓ · E-2 blocker-structure ✓ (M on menu sub-claim) · E-3 ✓ · E-4 ✓ · E-5 ✓ · E-6 6 NOT-landed + 5 Δ0 ✓ (1 Δ0 R) · E-7 ✓ · E-8 ✓ · E-9 ✓ · E-10 ✓ · E-11 ✓ (5/5) · E-13 ✓ · E-14 P1/P2/P3/P6/P7/P8/P9/P10/P11/P12/P14 + P13-driver ✓ · E-15 ✓ (4) · E-16 driver leg ✓ (menu M, frames NO, k4 NOT YET) · E-17 ✓ (2 rows).
- **REFUTED:** E-6 Δ0 RB_CANARY_MAX `7` @:57 → live **8** @:57 (stale pre-E1 value, errata's own disclosure + E-2 say 8) · E-12 dirt-state `1 M` → live **0 M** (E2 landed `aad13b8` before errata commit-step `6a96d9d`; errata's "re-verified at commit-step HEAD" claim contradicted by this row surviving) · drift-disclosure "E2 still UNLANDED" → **E2 LANDED `aad13b8`** (stale at errata commit-step and at HEAD).
- **MOVED-BY-E1E2:** menu 14/14 (E-2/E-14-P13/E-16): post-E2 live = menu preview rc=0 **14/14 PASS** (13 pre-existing + id-8 canary rc=9 REJECTED; menu 471 lines; roster 1..8; RB_CANARY_MAX 8; driver 1787 lines +7 comment-only at :920-926, :927 = `* Gate can fail both ways…`). Driver line-cite deltas per `7600a02` §4 (+7 below :919); menu line-cite deltas per `7600a02` §5 (+17 for :350-397, +18 for >=398; :436→:454; default :350→:367; spawn :397→:414).
- **Spot-checks:** 4/4 genuinely blocked (S1–S4).
- **SG-1:** 5/5 ranges verified (≥3 required).

## 6. Verdict

**T45-ERRATA-REFUTED-AT** — the errata (c253a39) is NOT consumable as unqualified authority. Three named rows are REFUTED (E-6 Δ0 RB_CANARY_MAX `7`→live `8`; E-12 dirt-state `1 M`→live `0 M`; drift-disclosure "E2 still UNLANDED"→E2 LANDED `aad13b8`), all staleness introduced by E2 landing between the errata's write-step and its own commit-step (`6a96d9d`) — the errata's "re-verified at the commit-step HEAD" claim did not actually cover them. One class is MOVED-BY-E1E2 (menu 14/14 preview legs, post-E2 14/14 PASS — R-c still unlanded).

**Not refuted (the errata's load-bearing structure stands):** no false GO exists (every GO row verified live; every FAIL row remains genuinely blocked; no row flipped to GO by fiat); the 14 FAIL rows stay blocked (T3 unlanded ×2 — P4, Q4; R-c unlanded ×1 — P5; T4 unlanded ×11 — Q1, Q2, consolidate 6-row block, both arm-card abort rows, pointer doc); the GO rows (T4 P1/P2/P3/P6/P7/P8/P9/P10/P11/P12/P14 + P13-driver leg; T5 Q3/Q5/Q6/Q7 + Q8-driver leg; SG-1 byte-for-byte; supply pair fnv; Title_eng 0; OUTDIR :60 exit-2 + exit-3 :40; waiver 93f0e5fa-only; gitlink held; hg3 64/63; g9_log 256; driver 42) are **CONFIRMED at HEAD 4a4efc3**.

**Seat consumption rule (binding):** T4/T5 may consume the errata ONLY with these named corrections applied: RB_CANARY_MAX **8** @:57 (not 7) · dirt-state **0 M** at HEAD (not 1 M) · E2 **LANDED** (menu preview 14/14 PASS; driver 1787 lines; TI 0.2625 / CANARY 0.6851) · menu preview 14/14 **met post-E2** (run.sh printf meter 13/13 unverifiable zero-build) · R-c **still unlanded** (A88C5A36 0, 0.4964 0, roster 1..8, RB_CANARY_MAX 8 not 12). Until the m3u lane's pointer doc `docs/p3-t45-post-land-recheck-1.md` lands with a READY-AT-LANDING verdict (or the integrator folds this errata into the landing receipt), neither T4 nor T5 may dispatch — no exception, no fiat flip.

*Claims==stat: docs/p3-t45-sweep2-1.md (1 file)*
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t45-sweep2-1.md:82 needle "case alternation (per-line count 1;" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
