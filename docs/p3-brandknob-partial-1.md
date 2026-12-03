# P3-BRANDKNOB-PARTIAL-1 — SEAT 6 brand-knob PARTIAL at cap-tooth (ZERO hunks typed, ZERO builds; intake fully green; NOT-seat-ready rows enumerated)

**Seat:** BK (SEAT 6, row 6), wave 20261202 chain. Authority: `docs/p3-bk-seat-brief-1.md` (6e2c02d, brief = authority) · `docs/p3-bk-consolidate-1.md` (cca138c) · intake GO `2897ed4` · sheet `docs/p3-brand-knob-1.md` (f3fc36a + ADDENDUM 5825c2b) · `docs/p3-bkt6a-hunkretype-1.md` (1cc22a8, 20 driver spans +7) · `docs/p3-wake-cards-45-1.md` §3 (b4f8aed) · `docs/p3-postland-anchor-1.md` (bf7151f) · wake-prep `docs/p3-bkt6a-wakeprep-1.md` §1b–§1g.

**Verdict: PARTIAL — NOT-seat-ready.** HARD CAP 40 min seat wall-clock exceeded (integrator cap notice at ~41 min) before any hunk was typed; cap-tooth law: never type blind past cap, never force-land. Landing anchor `P3-BRANDKNOB-LAND-1` deliberately NOT used in the commit subject — BK is unlanded; T6a's §2b anchored-predecessor gate must not see a false >=1.

**Intake state (fully re-verified at typing HEAD `ec2f307`, green):**
- Pre-fire HEAD `f6800d5`; drift band `f6800d5..ec2f307` = 2 docs-only commits (21e71d9 P3-BKVERIFY-TICK-1, ec2f307 P3-TDPOST-VERIFY-1); `git diff --stat f6800d5..ec2f307 -- host/` == EMPTY.
- §1b VERIFY block ALL-GREEN: T3 landed `eb8affe6d4f2f5db0f2394ad9ef60cb45bf10ea8` (`^P3-T3-SEAT-1` grep == 1); g9_log cap 512 @`hg3_trial_seam.cpp:28`; hg3 68 label / 67 truth; RB_CANARY_MAX 12 @`gx_menu_driver.cpp:57`; menu CHECK 9 naive; spawn 13 lines / 12 calls; A88C5A36FCE92E31 == 2; menu driver 616 lines; logo driver CHECK 42 naive / 41 call-site UNMOVED; fingerprint gates (a) 1 / (b) 1 / (c) 0.2625×2 + 0.6851×2 / (d) 1; `0.4964` == 0 (MUST-NOT-FIRE honored, not STOP-branched); int k needle count 3; GX_LOGO_BRAND == 0 (BK unlanded — dispatch legal); preview.sh :54-55 first-lander alternation (no title-*); trio grep == 4; waiver `93f0e5fa`; gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` HELD (checkout untouched); 0 M live.
- §1d abort rows 1–7 re-run at intake: ALL PASS (no abort fired).
- Brief §3 P-rows at seat HEAD: P1 PASS (`ControllerInputContext *pad` both lines :69-70); P2 PASS by value — live `:25` `DECOMP_SHA  := 8369a016f` (brief needle cited single-space `DECOMP_SHA :=`; value-needle re-grep, needle-not-line); P3 PASS; P4 PASS (GC_Mtx == 2, v10 doc landed 3305902); P5 PASS (12 ≥ 8 GO-branch); P6 RETYPED → gates (a)-(d) PASS (0.4964 stale-fingerprint errata, 4a4efc3 + 1cc22a8 §1 row 33); P7 PASS (A88C ≥ 1); P8 PASS (512 / 68/67); P9 PASS (42); P10 PASS (RB_CANARY sole home `gx_menu_driver.cpp`); P11 PASS; P12 PASS (first-lander branch → sheet §3 splices as authored); P13 re-grep inventory COMPLETE (below).
- stop-8 re-grep at typing HEAD `ec2f307` (all verbatim, printed lines): H1 `gvr_env0 getenv` :663 count 1; `int k = 8 + seq_tiles[i][4];` count 3 = :1194 (H2) / :1227 (H3) / :1429 (S2-internal NEVER-edit); band-cond :1208 count 1; C1 CHECK-txt :1217 count 1; canvas :1319/:1320 + CHECK-txt :1326; faded :1703/:1704 + CHECK-txt :1710; H6 canary needle :1718 (comment byte-exact); K1 txt :1743; H7 `compose_settled_plate(8,` :1769 + printf :1771; L7-P4 grammar :989; S1 :1330-1388 / S2 :1425-1496 / S3 :1499-1544 / U1 :1546-1587 / U2 :1589-1612 / U3 :1614-1635 span heads verified. Working tree byte-identical to HEAD on both edit targets (`git diff --quiet HEAD -- host/gx/dl/gx_logo_driver.cpp host/gx/preview/preview.sh` clean).

**Typed spans: NONE.** `host/gx/dl/gx_logo_driver.cpp` and `host/gx/preview/preview.sh` untouched — zero hunks, zero edits, files byte-identical to `ec2f307`.

**NOT-seat-ready rows (explicit):**
1. H1 env-read + fail-closed block (after :663) — UNtyped.
2. H2 base-param (first `int k` :1194) + band-cond :1208 + C1 CHECK-txt :1217 `%s`-parameterization — UNtyped.
3. H3 base-param (second `int k` :1227) — UNtyped; :1429 copy NEVER-edit (intact).
4. H4 brand_tag instrument paths :1319-1320/:1703-1704 + CHECK-txt :1326/:1710 — UNtyped.
5. H5 loud-SKIP wraps S1/S2(×2)/S3/U1/U2/U3 (7 CHECKs) + U1-U3 non-sega restore triplet (:1611-1612 verbatim) — UNtyped.
6. H6 canary :1718 → `logo_brand_canary` + K1 txt :1743 `(%d == %s…)` — UNtyped.
7. H7 :1769 `compose_settled_plate(logo_brand_base,…)` + printf :1771 `%s` brand_slices — UNtyped.
8. preview.sh §3 hunks (BRAND default + fail-closed case after :54-55; SETTLED-inheritance log line beside :153-155 set-only; usage comment :19-30 append) — UNtyped.
9. Battery legs NOT RUN: logo fixture 13/13 · logo-genuine 13/13 · frames 24/24 · frames+exit 37/37 (non-sega +7 SKIPPED) · settled 25/25 all brands · menu 19/19 · hg3 Δ0 — all unmeasured this seat.

**Meters (all UNMOVED, Δ0 — nothing was typed):** GX_LOGO_BRAND 0 · driver 42/41 · hg3 68/67 · g9_log 512 · menu 9 naive/13-12 spawn/12 @:57 · trio 4 · waiver 93f0e5fa · gitlink 8369a016f.

**Builds used: 0 of 1 target (cap 2).** Seat entered no build, no launch, no preview.sh subject. Battery checkpoint 0:25 passed with seat not entered → PARTIAL per §1e law.

**Blocker datum:** intake verification + authority-doc reads (brief, sheet, intake, hunkretype, wake-prep, driver span survey) consumed the full seat window before typing; typing HEAD `ec2f307` verified green at cap-notice moment. Chain status: BK remains unlanded and re-armable — the full §1b block passed once at `ec2f307`; re-dispatch must re-verify §1b/§1d verbatim at the new typing HEAD (stop-8 duty unchanged).

**Discipline:** zero builds run, zero launches; committed reads only until typing window (none taken); own-path add exactly `docs/p3-brandknob-partial-1.md` (explicit pathspec, no -A); no amend, no push, no kanban; submodule gitlink `8369a016f` ls-tree same-turn, checkout untouched; disc paths never printed; local_assets path-class only; Scott Lowry identity (Scott Lowry <Scott@ScottLowry.net>).

*Claims==stat: docs/p3-brandknob-partial-1.md (1 file)*
