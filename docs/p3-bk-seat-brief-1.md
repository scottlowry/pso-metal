# P3-BK-SEAT-BRIEF-1 — paste-ready seat brief for the brand-knob seat (SEAT 6; pre-typed from HEAD `6c4dbda`, ZERO-BUILD, 2026-12-01)

Purpose: seat 6 dispatches verbatim when unlocked — zero typing by integrator at wake.
Queue (morning-pack §8 row 6): v8+v9+v10 combined batch (row 1) → a3-fix (row 2) → R-c
(row 3) → T2 (row 4) → T3 (row 5) → **brand-knob (row 6, this brief)** → T6a (row 7).
Authority: `docs/p3-brand-knob-1.md` (typed sheet, `f3fc36a`+ADDENDUM `5825c2b`) +
`docs/p3-brandknob-intake-1.md` (`2897ed4` — verdict GO, needles HOLD).
Discipline of this card: zero builds/launches; committed reads `git show HEAD:<path>` only;
working tree never read (13 dirty v6-baseline files + live sibling dirt as found); submodule
gitlink `8369a016f` untouched (verified `git ls-tree HEAD` same-turn); disc paths never
printed; local_assets path-class only; own-path add per §7; no -A, no amend, no push, no
kanban; Scott Lowry identity.

## 1. Role line

**Build seat holder.** ONE commit (code + landing receipt) **or** a stop-datum commit — no
third outcome. Target 1 build event, cap 2 (sheet §6: driver recompile + full meter pass;
preview.sh is shell — same event for atomicity, itself zero-build). Full run.sh battery at
landing; intake greps govern (ledger §0 law) — this card's absolutes are paper until seat
greps at seat HEAD.

## 2. Read list (exact paths; governing sections only)

| order | doc (landing sha) | what governs |
|---|---|---|
| 1 | `docs/p3-brand-knob-1.md` (f3fc36a + ADDENDUM @5825c2b) | **SOLE hunk authority**: §1 brand table (sega 8 / st 16 / adx 0), §2 driver hunks H1–H7 (paste-not-retype), §3 preview.sh hunks, §4 leg disposition, §5 ST/ADX expected fnvs (capture-confirmation, NOT gates), §6 zero-pin-move promise + pin list, §8 stops 1–6. |
| 2 | `docs/p3-brandknob-intake-1.md` (2897ed4) | §1 needle table @HEAD (all HOLD; H2/H3 count-3 law: :1187 H2, :1220 H3, **:1422 S2-internal — NEVER edit**), seat-time re-anchor duty (E2 :919 cite shift → stop-8), §2 ST/ADX a3-free proof (CMPR-only raster; `0xD3018C25BA766BD6`/`0x00AA24B290CB3926` stand), §3 intake card + MUST-NOT list, §4 stops 7–9. |
| 3 | `docs/p3-morning-pack-1.md` §8 row 6 + 8-ERRATA | queue position, stop-9 (rides AFTER combined batch), events 1/2, row-5 T3-before-row-6 order. |
| 4 | `docs/p3-a3fix-intake-1.md` (dd560ff) + `docs/p3-a3-fix-1.md` ERRATA :192 | what a3-fix lands under brand-knob's feet: E2 comment-only diff at `gx_logo_driver.cpp:919`; L7-P4 STABLE, STOP-3 NO-FIRE; E2 print values **TI 0.2625 / CANARY 0.6851 = baseline at this seat**. |
| 5 | `docs/p3-rc-retype-1.md` §8 + `docs/p3-rc-seat-brief-1.md` §5 | R-c already landed at seat HEAD (row 3 < 6): menu 14/14, RB_CANARY_MAX 12, ids 9–12 — brand-knob Δ0 on all of it; logo-suite SKIPs assign ZERO canary ids (intake §3). |
| 6 | `docs/p3-t4-synth-presheet-2.md` §2 H-D + `docs/p3-t45-intake-1.md` §6 OQ-3 | preview.sh :54-55 collision law vs T4 zone: brand-knob first-lander by queue (row 6 < 8); if T4 landed first → needle-quote re-anchor law (t45 §1, t45b stop-5). |
| 7 | `docs/p3-meter-ledger-1.md` §2/§5 + ERRATA | meter grammar (truth=printf, label=grep); driver 42 = CA-A3-1 naive label, four-witness agreement (C5). |
| 8 | `docs/p3-repin-426-7-seat-stop-1.md` + sibling `docs/p3-repin-426-8.md` (v10, live) | v9 halt datum + v10 successor surface: P4 witness only — this seat never edits bringup/input/v10 files. |

## 3. Preconditions — verify FIRST at seat HEAD, in order (all `git show HEAD:`; working tree never read)

| # | check | exact command | PASS at seat-6 wake | FAIL branch |
|---|---|---|---|---|
| P1 | v8 batch landed (H4) | `git show HEAD:host/input/include/pso_input.h \| sed -n '69,70p'` | both lines carry `ControllerInputContext *pad` | `void *pad` → row 1 unlanded → STOP (queue order; stop-9) |
| P2 | v9 pin (VP1) | `git show HEAD:host/gx/vi_branch.mk \| grep -n 'DECOMP_SHA :='` | `25:\tDECOMP_SHA := 8369a016f` | `6b38b5383` → STOP |
| P3 | waiver header landed state | `git show HEAD:host/bringup/waiver-header.sha256` | `93f0e5fa…` (v8 one-disclosed-commit, ledger §F) | `d4382fcd…` = pre-v8 → STOP (pairs P1/P2) |
| P4 ⚠CONDITIONAL | v10 successor landed (v9 STOP datum `807c1c5` discharged) | `git ls-tree HEAD host/bringup/include/dolphin/mtx/ ; git show HEAD:host/bringup/include/dolphin/mtx/GeoTypes.h \| grep -c 'GC_Mtx'` | v10 sheet landed (resolve sha via `git log --oneline -- docs/p3-repin-426-8.md`) + `GC_Mtx` count ≥1 AND v8 linked-probe GREEN + battery = precondition (t45b stop-2) → GO; **if v10 not yet landed but v8/v9 rows pass: STOP — row 1 incomplete, probe leg 6 (gxdl) red-at-link class untyped** | — |
| P5 ⚠CONDITIONAL | a3-fix E1 landed | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` | GO-branch: `#define RB_CANARY_MAX 8` or higher (R-c landed ⇒ 12) → continue; STOP-branch: `… 7` → a3-fix unlanded → seat does NOT type; emit stop-datum only | — |
| P6 | a3-fix E2 landed (baseline print values) | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c '0.4964'` | ≥1 — TI 0.2625 / CANARY 0.6851 band is BASELINE at this seat (0 → STOP-branch: row 2 unlanded) | 0 ⇒ STOP-datum |
| P7 | R-c landed (row 3 before row 6) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'A88C5A36FCE92E31'` | 1 (chrome-page CHECK present = menu 14 era) | 0 ⇒ rows 3–5 unlanded ⇒ STOP (queue order) |
| P8 | T3 landed (row 5 before row 6) | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` | cap **512** + `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` → 68 label (67 truth) | 256/64 ⇒ T3 unlanded ⇒ out-of-order ⇒ STOP-with-datum; other ⇒ record drift, intake greps govern (brand-knob opens no bringup file — witness only) |
| P9 | **driver CHECK == 42 (stop-7)** | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | **42** (naive label, CA-A3-1; comment-only E2 diff cannot move it) | ≠42 ⇒ witness-stack break (C5) ⇒ STOP-with-datum to ledger, never type around |
| P10 | RB_CANARY home = menu driver only | `git grep -l 'RB_CANARY' HEAD -- 'host/gx'` | sole hit `host/gx/dl/gx_menu_driver.cpp` | any hit in `gx_logo_driver.cpp`/other ⇒ id-space collision ⇒ STOP, escalate (intake §3: logo SKIPs assign zero ids) |
| P11 | submodule pin | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | any other ⇒ era-pin move by another lane ⇒ STOP |
| P12 ⚠CONDITIONAL | preview.sh :54-55 first-lander state vs T4 zone | `git show HEAD:host/gx/preview/preview.sh \| sed -n '54,55p'` | **first-lander branch:** alternation `window\|dl\|menu\|logo\|logo-genuine\|frames-genuine` (no `title-*`) → type sheet §3 splice after :55 as authored; **T4-first branch:** line already carries `title-synth\|title-genuine` (out-of-order row 8) → re-anchor by needle quote, splice BRAND validation after the LIVE case line, never by line number (t45 §1 / t45b stop-5 / presheet-2 collision law) | neither grammar ⇒ third-party edit ⇒ STOP |
| P13 | **stop-8 re-grep duty (a3-fix E2 :919 cite shift)** | all H2–H7 needles are BELOW `gx_logo_driver.cpp:919` ⇒ re-grep every intake-§1 needle string verbatim at seat HEAD, use printed lines (needle-not-line; strings stay unique ⇒ cite-shift only, mechanical) | every count==1 at re-printed line | any ≠1 ⇒ re-anchor from sheet §2 quotes; ambiguous ⇒ STOP (sheet stop-1) |

**CONDITIONAL summary (P4–P6, P12):** GO-branch = rows 1–5 landed (v8+v9+v10 batch linked,
a3-fix E1+E2, R-c, T2, T3) ⇒ brand-knob types H1–H7 + preview hunks as authored, cites
re-printed per P13. STOP-branch = any P1–P7/P9–P11 fail ⇒ no typing, one stop-datum commit
citing the failing grep verbatim.

## 4. Hunk source pointers (paste-not-retype law)

1. **Driver (`host/gx/dl/gx_logo_driver.cpp`), sheet §2 verbatim:** H1 env-read + fail-closed
   block (insert after `gvr_env0` needle :663; rc=2 grammar) — PASTE full block; H2/H3
   `int k = 8 + seq_tiles[i][4];` → `logo_brand_base` (first/second occurrence; **:1422
   third occurrence = L9-S2-internal — NEVER edit**); H2 band-cond :1201 + C1 CHECK-txt :1210
   `%s`-parameterization (sega prints byte-identically); H4 canvas/faded paths :1312-1313/
   :1696-1697 + CHECK-txt :1319/:1703 (S1/S3 paths stay hardcoded); H5 loud-SKIP wrapper
   `else CHECK(1, "L9-<leg> SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball
   capture, no era-truth census for this family)", brand, logo_brand_base);` wrapping S1
   :1323-1381, S2 :1418-1489 (2 CHECKs), S3 :1492-1537, U1 :1539-1580, U2 :1582-1605,
   U3 :1607-1628 — SKIPPED-leg grammar = every skipped leg prints its own `CHECK(1,…)` line
   (L7-P4 :982 grammar, denominators identical all brands, never silent-pass); ONE state-guard
   triplet per U1–U3 non-sega branch (restore verbatim from :1604-1605, zero extra sega
   presents); H6 canary :1711 → `logo_brand_canary` (canary must stay DIFFERENT family:
   {sega:0, st:0, adx:8}); H7 :1762 `compose_settled_plate(8,` → `(logo_brand_base,` +
   printf :1764-1766 `%s` brand_slices.
2. **Preview (`host/gx/preview/preview.sh`), sheet §3:** BRAND default + fail-closed case
   (exit-2 usage grammar :40) after live subject-case line (P12); one SETTLED-inheritance log
   line beside :153-155 ONLY when var set (unset ⇒ zero new stdout); usage comment :19-30
   append; OUTDIR per-brand by recipe — driver dump-hook `/tmp/logo_dump.ppm` (:217) STAYS
   fixed.
3. **No new CHECKs anywhere: driver total stays 42, all sega-mode printed numerics
   byte-identical (sheet §6 zero-pin-move promise).** Era cites §1 table verified at
   `8369a016f` (ADDENDUM: stop-3 discharged, no era re-anchor work).
4. **Expected st/adx capture values (sheet §5; NOT gates, never retype from decode):** L9-C2
   raster fnv st `0xD3018C25BA766BD6` / adx `0x00AA24B290CB3926`; owner recipe = sheet §7
   (seat lane must NOT run — owner/eyeball loop).

## 5. Battery / meter expectations (post-landing delta rows; truth=run.sh printf, label=grep)

| meter | intake (seat-6) | landing (post-brand-knob) | delta |
|---|---|---|---|
| logo fixture / genuine | 13/13 · 13/13 | 13/13 · 13/13 | Δ0 (sega default) |
| frames suite | 24/24 | 24/24 | Δ0 |
| frames+exit | 37/37 | 37/37; **non-sega modes: 37/37 + 7 SKIPPED lines** | Δ0 denominator (SKIPPED legs reuse `CHECK(1,…)`) |
| settled pair | 25/25 | **25/25 ALL brands** (sega/st/adx) | Δ0; EXIT legs absent in settled-only anyway |
| driver CHECK | 42 | 42 | MUST-NOT move (stop-7) |
| menu suite | 14/14 post-R-c | 14/14 | Δ0; zero canary ids consumed (P10) |
| hg3_trial | 67 truth / 68 label post-T3 | Δ0 | opens no bringup file |
| RB_CANARY ids home | `gx_menu_driver.cpp` only | unchanged | logo SKIPs assign zero ids |
| all §6 pins | c5dbc75d…/18011B · d5ede9bb…/29799B · 0da56e92…/12082B · L9-C2 `0x40CAE59E…` · G1 pair `0xFC6DDD85…` · H1 `0x0D55D692…` · F1 pair · L8-P3 pair · supply sinbd `0x580CC3F5…`/hyouji_a `0x7818A36A…` | byte-exact | any move = collision STOP, never re-pin |
| gitlink | `8369a016f` | Δ0 | MUST-NOT (row B only, #432-held) |
| run.sh | rc=0, 14×EXIT=0 | same | MUST-NOT move |

## 6. Stops (grammar)

1. **Sheet §8 stops 1–6 STAND verbatim** (needle count≠1 re-anchor; sega-mode meter or §6 pin
   move = collision STOP; [post-v5] era cites already discharged at `8369a016f`; capture fnv
   ≠ §5 expected ⇒ STOP/retype-sheet-or-oracle, NEVER retype from decode; R-dominant ink on
   first ST/ADX capture ⇒ decode-law escalation, hold knob landing, owner ask; preview
   fail-closed regression ⇒ STOP before eyeball).
2. **Intake §4 additions:** stop-7 driver CHECK ≠42 ⇒ STOP-with-datum to ledger; stop-8
   a3-fix landed ⇒ re-grep all cites below :919 before paste (P13, cite-shift only); stop-9
   brand-knob rides AFTER combined batch (P1–P4).
3. **Any §6 pin move = STOP** (zero-pin-move promise is the seat's whole contract): disclose,
   revert, no re-pin, no paper-over.
4. **No-era-pin-move:** gitlink `8369a016f` MUST-NOT (bump = morning-pack row B only); era
   reads object-level `git show 8369a016f:<path>` only; checkout never read.
5. **No -w/-i/-E broadening:** every needle grep verbatim (audit-3 law) — a broadened hit is
   not a hit.
6. **Waiver law:** waiver header moves ONLY as `93f0e5fa` (v8 landing, ruled); any other hash
   move anywhere needs Scott's explicit OK (ledger §F). This seat edits no waiver file;
   PRE==POST by grep.
7. **Scope fence:** edits outside {`gx_logo_driver.cpp` H1–H7 mapped hunks, `preview.sh` §3
   hunks} ⇒ STOP, re-plan. `:1422` S2-internal needle copy NEVER edited; a3-fix file set
   (`gx_menu_driver.cpp`, `gx_logo_clut.h`) NEVER edited; bringup/input files NEVER edited.
8. **Mid-window landings:** anything lands during the seat window shifting driver cites ⇒
   re-run P13 inventory at commit step; T4 title-subjects landing mid-window into :54-55 zone
   ⇒ P12 T4-first branch.

## 7. Commit spec

- **Own-path list (exactly):** `host/gx/dl/gx_logo_driver.cpp` · `host/gx/preview/preview.sh`
  · landing-receipt doc `docs/p3-brandknob-land-1.md` (seat writes; states grep figures per
  intake-greps-govern, incl. per-brand capture fnv prints once owner runs §7 recipe).
  `git add` per-path only — **no -A**.
- **Claims==stat:** message file list == `git show --stat` file list, exactly.
- **Message skeleton:** `P3-BRANDKNOB-LAND-1 (build seat, SEAT 6 row 6, 1 event/cap 2,
  ZERO-BUILD until battery; HEAD <sha> verified same-turn at write AND commit step; submodule
  gitlink 8369a016f ls-tree same-turn, checkout untouched): <what typed: H1 env+fail-closed,
  H2-H7 base-param substitutions, 7 loud-SKIP wraps, preview BRAND+log+usage>; battery:
  fixture/genuine 13/13, frames 24/24, exit 37/37 (non-sega +7 SKIPPED), settled 25/25 all
  brands, driver 42 UNMOVED, all §6 pins Δ0; stops honored per §6; disc paths never printed;
  no -A/amend/push/kanban; Scott Lowry identity. Claims==stat: <own-path list>`
- **Forbidden:** push, amend (drift disclosed append-style in next own-path commit), kanban,
  touching sibling-owned docs (`p3-repin-426-8.md`, `p3-a3fix-seat-brief-1.md`,
  `p3-t2-seat-brief-1.md`, `p3-backhalf-reconcile-1.md`, `p3-era-color-census-1.md` stay out),
  reading the dirty working tree as source.

## 8. HARD CAP

**HARD CAP 40 min seat wall-clock.** At cap: commit PARTIAL — own-path code already typed plus
this brief's unfinished grep rows explicitly flagged (grep command + expected vs observed),
stop-datum line citing the blocker; never push, never exceed event cap, never type blind past
cap.

*Claims==stat: docs/p3-bk-seat-brief-1.md*

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L9. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
