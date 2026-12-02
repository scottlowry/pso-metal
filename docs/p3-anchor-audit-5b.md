# P3-ANCHOR-AUDIT-5b — ADOPT-AND-COMPLETE of docs/p3-anchor-audit-5.md §3a (post-E2 re-verification) (2026-12-01)

Card audit-5b (ZERO-BUILD, adopt-and-complete — NOT a restart). **STATUS: COMPLETE** — the §3a NOT-YET-AUDITED list is fully re-verified at live HEAD `3ca51a3` (write-step HEAD; commit-step HEAD `f3fef5e` re-resolved same-turn — sibling docs-only commits since write: `docs/p3-rc-hunkretype-1.md` 4a4efc3, `docs/p3-mkfix-card-1.md` 58816c2, `docs/p3-t9b-arm-1.md` bba9fee, `docs/p3-t45-sweep2-1.md` b34052a, `docs/p3-pair-render-1.md` f3fef5e — zero host/ code delta; `git diff --name-only 3ca51a3..HEAD` = 5 docs, no host/). The -5 lane's 11 hard errata rows E1–E11 + 1 summarized stale-baseline class (8 sites) + 4 drift notes are carried as STANDING (never re-litigated). New findings of this lane are in §4; cross-adoption of `docs/p3-rc-t2-arm-refresh-1.md` (4464d77, E-1..E-3b) vs audit-5 rows is in §3. Sibling docs landed mid-lane (`docs/p3-e1-witness-1.md` at 3ca51a3, the intake HEAD; and **`docs/p3-rc-hunkretype-1.md` at 4a4efc3** — a sibling R-c lane's steer-priority ERRATA ROW that SUPERSEDES audit-5's E11 and the rc-arm row-2/3/9 expectations; cross-adopted in §4) — disclosed, never staged or read as source beyond committed reads. Sibling untracked docs (`scratch/`) stayed out; the sibling `docs/p3-t9b-arm-1.md` landed at bba9fee mid-lane (NOT in audit-5's set — disclosed, not audited). Working tree never read as source; committed reads via `git show HEAD:` only. Submodule `external/pso-decomp` reports gitlink **8369a016f** same-turn (`git ls-tree HEAD`); checkout untouched; era reads object-level only (`git -C external/pso-decomp show 8369a016f:<path>`). No -A/amend/push/kanban; no builds; no repo write except this doc; Scott Lowry identity; disc paths never printed; local_assets path-class wording only.

**ERA-FLAG (carried from -5):** driver/menu/clut rows were audited at pre-a3fix HEAD by -5; this pass re-verifies every value at post-E2 HEAD `3ca51a3`. The e1-shift pre-compute (`docs/p3-e1-shift-1.md`, 7600a02) is the canonical anchor-shift reference — its 132 driver deduped rows / 50 menu deduped rows are NOT re-derived here; this pass only confirms the rows it depends on (bk-consolidate :1422→:1429, H2/H3 :1187/:1220→:1194/:1227, H5/H6/H7 spots, all post-E2).

## 1. Live-HEAD snapshot @3ca51a3 (same-turn, committed reads)

| value | live @3ca51a3 | vs -5 expectation |
|---|---|---|
| menu wc -l | **471** (453 pre-E1, +18) | CONFIRMED (E1, 3f453c7) |
| menu `:57` RB_CANARY_MAX | **8** (in-place edit, same line count) | CONFIRMED (E1) |
| menu CHECK naive / call-site | **8 / 7** | CONFIRMED (E1, no CHECK added) |
| menu spawn_canary lines / digit-arg calls | **9 / 8** | CONFIRMED (E1, id 8 = CA-A3-2) |
| menu oldpol | **3** | CONFIRMED (E1; clut.h 4 = fn def + 2 callsites + 1 comment) |
| menu `0.4964` | **0** | CONFIRMED — STILL 0 post-E2 (E11 stale-expectation) |
| menu `A88C5A36` | **0** | CONFIRMED (R-c unlanded) |
| menu `case 8` | **1** at :350 (before default :367) | CONFIRMED (E1 placement) |
| driver wc -l | **1787** (1780 pre-E2, +7) | CONFIRMED (E2, aad13b8) |
| driver CHECK naive / call-site | **42 / 41** | CONFIRMED (E2 comment-only) |
| driver `0.4964` | **0** | CONFIRMED — STILL 0 post-E2 (E11 stale-expectation) |
| driver `:919`-`:926` | the 7-line E2 comment insert (`TI 0.2625` / `canary 0.6851` floor block; "0.500" present, "0.4964" absent) | CONFIRMED (E2) |
| driver md5 | `4d9276d7e4a9eaa56f86e555f094b81c` | CHANGED (E2, md5-only — counts stable) |
| driver `0.2625`/`0.6851` in E2 landing msg (aad13b8) | present (TI 0.2625 / CANARY 0.6851, deviation 0.000) | CONFIRMED |
| clut.h wc -l | **367** (344 pre-E1, +23) | CONFIRMED (E1, out-of-zone) |
| clut.h oldpol | **4** | CONFIRMED (E1) |
| waiver-header.sha256 | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` | CONFIRMED (v8-era; E6/E7/E8 all corrected to this) |
| gitlink external/pso-decomp | `8369a016f5f2ca900945c77e2c43a31989e13975` | CONFIRMED |
| hg3_trial_test.cpp CHECK label / truth | **64 / 63** (T3 absent) | CONFIRMED (P5/P11 FAIL) |
| hg3_trial_seam.cpp `g9_log[` | **256** @:28 | CONFIRMED (P6/P10 FAIL) |
| GX_LOGO_BRAND (preview.sh) | **0** (BK unlanded) | CONFIRMED (P8 FAIL) |
| untracked set | 5 `build/` dirs + `scratch/` (sibling `docs/p3-t9b-arm-1.md` landed bba9fee mid-lane) | 5 build dirs + scratch (4464d77 E-1 class) |
| 0 M dirty (committed tree) | **0** (working tree carries untracked build/ scratch/ only) | CONFIRMED |

## 2. Per-doc completion table (§3a list — all rows re-verified at 3ca51a3)

Baseline flags (from -5): 2 YES / 26 NO. Verdicts use **CONFIRMED** (cite/needle holds), **SHIFT(+N, row)** (cite moved by E1/E2 shift, e1-shift row cited), **BROKEN(live value)** (live contradicts the doc), **STALE→CORRECTED** (row corrected by audit-5/4464d77 errata, live value re-verified).

| doc | cites re-checked @3ca51a3 | verdict | SEAT-READY (UPDATE) |
|---|---|---|---|
| **a3fix-seat-brief-1** (499ece6) | 14 sha (13 OK + gitlink); 4 host cites (clut :51-64/:249-250, menu :57, driver :919); post-E2 re-grep: :57=8 ✓ 471L ✓ spawn 9/8 ✓ oldpol 4 (clut) ✓ driver 1787L/42/41 ✓ 0.4964==0 (E11 stale) ✓ | CONFIRMED (E11 stale-expectation corrected) | **YES** (unchanged — paper; E1+E2 landed) |
| **rc-seat-brief-1** (935b38a) | 17 sha (13 OK + 3 PRE-REWRITE-ERA corrected + gitlink); 3 host cites (driver :668-671 ×2, :919); P4/P5/P6/P7/P8/P9/P10/P11/P12/P13 re-checked live: P4 :57=8 ✓ P5 oldpol 4 ✓ P6 PACK(246,238,222,255)==0 ✓ P7 0.4964==0 ✗ as-typed (E11 stale-expectation — 4a4efc3 SUPERSEDES the 0.4964>=1 expectation with a 4-gate landing-fingerprint set; E2 landed, receipt in aad13b8) P8 spawn 9 ✓ + A88C5A36 0 ✓ P9 42 ✓ P10 256 ✓ P11 64 ✓ P12 gitlink ✓ P13 needle inventory NOT re-run (see §6 NOT-YET) | P4/P5/P6/P8/P9/P10/P11/P12 CONFIRMED; P7 as-typed stale (4a4efc3 supersedes) | **NO** (unchanged — R-c next live seat; P7 stale-expectation blocks as-typed dispatch) |
| **a3fix-consolidate-1** (5913b8b) | 31 sha (29 OK + gitlink + 1 PRE-REWRITE-ERA-none); 1 host cite (driver :919); post-E2 re-grep: :57=8, 471L, spawn 9, oldpol 4 (clut), driver 1787L/42/41, 0.4964==0, waiver 93f0e5fa, md5 4d9276d7…, L50 expect d4382fcd→93f0e5fa (E6) | CONFIRMED (E6/E11 corrected) | **YES** (unchanged — paper; E1+E2 landed) |
| **rc-consolidate-1** (7280ea9) | 50 sha (48 OK + gitlink); stale L5 baseline block (driver 42/1780/c91647d2 → 42/1787/4d9276d7; :57 7→8; 453L→471L; spawn 8→9; oldpol 0→4; waiver d4382fcd→93f0e5fa; md5 changed) + L118 1b-drift waiver d4382fcd→93f0e5fa (E7) | STALE→CORRECTED | **NO** (unchanged — gated on R-c) |
| **a3fix-arm-1** (4917411) | 31 sha (30 OK + gitlink); 1 needle; §1 row-2 fired (see §4 N-1 — tip-anchored grep=1, spurious via witness-doc subject; E1+E2 landed); §2 absolutes stale (:57=7→8, oldpol 0→4, waiver d4382fcd→93f0e5fa, menu 8-grep/453L→8/471L); §4 ARM-2 sheet landed 6ede866 (E9) | STALE→CORRECTED | **YES** (FLIP — consumed; trigger fired at 3f453c7/aad13b8; §2/§4 corrected this audit; not a live seat) |
| **rc-arm-1** (10ee3ac) | 24 sha (24 OK); 3 needles; §1 row-2 fired-spurious (grep=1 — witness-doc subject; E1+E2 landed, see §4 N-1; 4a4efc3 retypes row-2 to `git rev-list -1 --grep=^P3-A3FIX-E2 HEAD`); §1 row-3: aad13b8 carries 0.2625/0.6851 ✓ (1 line, 4 matches — §4 N-3; 4a4efc3 retypes to `-o` count == 2 per value); §1 row-4 :57=8 ✓; §1 row-5 42 ✓; §1 row-6 41 ✓; §1 row-7 trio grep 4 ✓ (rows byte-exact :161-163); §1 row-9 ✗ as-typed (no trio declaration in either landing msg — §4 N-2; 4a4efc3 scopes row-9 to the landing commit, informational); §2 absolutes stale (:57=7→8, oldpol 0→4, waiver d4382fcd→93f0e5fa, untracked composition drift — 4464d77 E-1); wake-pack row-3 arm condition leg-3 (0.4964≥1) stale per E11 — 4a4efc3 SUPERSEDES (4-gate fingerprint set) | §1 rows 3/4/5/6/7 CONFIRMED; row-2/row-9 as-typed FAIL (see §4) | **NO** (unchanged — R-c parked; leg-3 stale-expectation blocks as-typed dispatch; substance proven) |
| **t2-arm-1** (25ed29d) | 33 sha (30 OK + gitlink + 2 PRE-REWRITE-ERA rotted — E4/E5: 7280ea3→7280ea9, both ancestor YES); 3 needles; §1 rows 2–5 R-c-landing gates all UNMET (RC-RESEAT=0, 12=0, CHECK=8, A88C5A36=0); §2 landing-grep false-positive (4464d77 E-2 — `git log --oneline | grep -m1 -E 'P3-A3FIX-E[12]'` returns 25ed29d, the card's own commit); §2 fallback pattern false-positive (4464d77 E-3b); §2 absolutes stale (:57=7→8); untracked composition (4464d77 E-1); §1 row-9 trio-in-msg: 0 (R-c unlanded) | STALE→CORRECTED | **NO** (unchanged — armed; trigger unmet) |
| **t4-arm-1 / t5-arm-1** (b8ff685 / 08a9ab2) | 22/21 sha (21/20 OK + gitlink); 1 needle each; trigger unmet (T2+T3 landing); pointer doc `docs/p3-t45-post-land-recheck-1.md` still ABSENT (t45-postland-1 landed 23b251a instead) | CONFIRMED (stale-pointer row disclosed) | **NO** (unchanged — armed; trigger unmet; pointer doc absent) |
| **t6a-seat-brief-1** (d2d7d36) | 15 sha (14 OK + gitlink); 4 host cites in-range; P9 needles post-E2 (see §2a): A1–A6 all count==1 ✓; P5 hg3 64 (T3 absent) FAIL; P6 g9_log[256] @:28 FAIL; P8 GX_LOGO_BRAND 0 FAIL | CONFIRMED (P9 re-grep DONE) | **NO** (unchanged — gated on rows 2–6) |
| **bk-seat-brief-1** (6e2c02d) | 12 sha (11 OK + gitlink); 2 host cites; P9 CHECK==42 ✓; P13 H2/H3 needles count==3 at post-shift :1194/:1227/:1429 ✓ (e1-shift rows :1187→:1194, :1220→:1227, :1422→:1429); H5 :982→:989 ✓ H6 :1711→:1718 ✓ H7 :1762→:1769 ✓ (spot-checked post-E2) | CONFIRMED (P9/P13 re-grep DONE) | **NO** (unchanged — gated on T3) |
| **t6a-consolidate-1** (1553b51) | 33 sha (32 OK + gitlink); 2 needles; L10 waiver d4382fcd→93f0e5fa (E6-class); :91/:495-507 out-of-zone cites unchanged (< 920) | STALE→CORRECTED | **NO** (unchanged — gated on rows 2–6) |
| **bk-consolidate-1** (cca138c) | 35 sha (34 OK + gitlink); L9 waiver d4382fcd→93f0e5fa (E7-class); L7 :57=7→8 stale; :1422→:1429 in-zone row (e1-shift §4) ✓ | STALE→CORRECTED | **NO** (unchanged — gated on T3) |
| **t6b-consolidate-1** (1b2d13b) | 47 sha (46 OK + gitlink); 3 cites (1 host in-range — ladder7_seam.cpp:148-155; 2 era in-range @pin — ControllerInput.cpp:33-34, TObject.cpp:280); L11 waiver d4382fcd→93f0e5fa (E7-class); :148-155 unchanged (< 920) | STALE→CORRECTED | **NO** (unchanged — gated) |
| **t78-consolidate-1** (83c2d61) | 49 sha (48 OK + gitlink); 4 path:line cites (all era in-range @pin — MallocLoadFilePrc.cpp:1392-1406, TTitleScene.cpp:342-344, TScreenFadeController.cpp:96-105, TTitleMenu.cpp:77-78 — spot-verified); L10 waiver d4382fcd→93f0e5fa (E7-class) | STALE→CORRECTED | **NO** (unchanged — gated) |
| **t9-consolidate-1** (ee0a191) | 59 sha (58 OK + gitlink); 1 era cite in-range @pin (_Scenes.cpp:340-342 ✓); L10 waiver d4382fcd→93f0e5fa (E7-class); v11 sheet 6ede866 landed ✓ (§baseline accurate) | STALE→CORRECTED | **NO** (unchanged — gated) |
| **t6b-seat-brief-1** (5c9f4db) | 28 sha (27 OK + gitlink); 2 era cites (ControllerInput.cpp:33-34, TTitleScene.cpp:342-344 — both in-range @pin); 7 needles ✓ | CONFIRMED (no NOT-YET beyond cite verification) | **NO** (unchanged — gated; P2–P5 FAIL) |
| **t7-seat-brief-1** (e5adf7e) | 13 sha (13 OK); 3 path:line cites (2 era in-range + 1 host in-range); 6 needles ✓ | CONFIRMED | **NO** (unchanged — gated; P2/P3/P4/P7 BROKEN) |
| **t8-seat-brief-1** (4067bca) | 11 sha (11 OK); 2 era cites in-range @pin (TObject.cpp:118-119 ✓, MallocLoadFilePrc.cpp:1392-1406 ✓ — spot-verified); 2 needles ✓ | CONFIRMED | **NO** (unchanged — gated; legs BROKEN) |
| **t9a-seat-brief-1** (76ec006) | 14 sha (13 OK + gitlink); 2 era cites in-range @pin (_Scenes.cpp:340-342 ✓, TAdDrawLineCtrl.cpp:161-164 ✓ — spot-verified); 6 needles ✓ | CONFIRMED | **NO** (unchanged — gated; P3/P4/P5 FAIL) |
| **t9b-seat-brief-1** (2c22284) | 68 sha (67 OK + gitlink); 2 host cites (gen_ladder9_trial.py:133, hg3_trial_test.cpp:159) in-range @HEAD; 5 needles ✓; drift notes (i) k4 P5 receipt docs absent ✓ (still ABSENT — p3-t4-synth-1.md/p3-t5-capture-1.md) (ii) §12 vi_branch.mk stale → LANDED f82e564, present ✓ (E10) | CONFIRMED (E10/drift-note-i re-verified) | **NO** (unchanged — gated; P1/P2/P3/P4 FAIL) |
| **t2-seat-brief-1** (49c7d30) | 2 sha (2 OK); 2 needle greps ✓; synth pair present (path-class, 65606B + 607B) | CONFIRMED | **NO** (unchanged — gated on R-c) |
| **t3-seat-brief-1** (e8a591a) | 43 sha (43 OK); 6 path:line cites (1 host in-range — pso_input.h:69-70; 5 era in-range @pin — TitleTextures.cpp:51 ✓, TTitleScene.cpp:321 ✓, TTitleMenu.cpp:144 ✓, TTitleBackground.cpp:147 ✓, keyboard/SystemBootInit.cpp:123 ✓ — spot-verified); 12 needles ✓ | CONFIRMED | **NO** (unchanged — gated on T2) |
| **t4-seat-brief-1** (765c2b6) | 16 sha (15 OK + gitlink); 2 cites (1 era in-range @pin — gjSystem.c:233-245, spot-verified; 1 host in-range — gx_dl.h:96-102); 8 needles ✓ | CONFIRMED | **NO** (unchanged — gated; bytes-gated) |
| **t5-seat-brief-1** (73a430e) | 14 sha (14 OK); 9 needles ✓ | CONFIRMED | **NO** (unchanged — gated on T4) |
| **t45-consolidate-1** (3818bf5) | 12 sha (12 OK); 0 needles | CONFIRMED | **NO** (unchanged — gated; T4/T5 unlanded) |
| **t3-consolidate-1** (ee048ac) | 20 sha (19 OK + gitlink); 4 needles ✓; L48 menu Δ0 row (7 pre-a3 / 8 E1 / 12 post-R-c) accurate vs live :57=8 | CONFIRMED | **NO** (unchanged — gated on T2) |

### 2a. P9/P13 needle re-grep (this pass, post-E2 HEAD 3ca51a3) — the §3a "t6a/bk P9" row

**t6a-seat-brief-1 §P9 (A1–A6)** — all count==1 (verbatim needles, actual tabs):
- A1 `BRINGUP   := $(REPO)/host/bringup` @gx_dl.mk:9 → 1 ✓
- A2 `$(OUT)/gen: | $(OUT)` @gx_dl.mk:52 → 1 ✓
- A3 `\tclang -target $(LINK_TARGET) -o $@ $(LOGOBJS) $(BRINGOBJS) $(FRAMEWORKS)` @gx_dl.mk:84 → 1 ✓
- A4 `\tclang -target $(LINK_TARGET) -o $@ $(OUT)/gx_logo_driver_av1.o` @gx_dl.mk:89 → 1 ✓
- A5 `L6CXXFLAGS :=` @gx_dl.mk:42 → 1 ✓
- A6 `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }` @gx_logo_driver.cpp → 1 ✓ (count==1)

**bk-seat-brief-1 §P9 / §P13** — P9 `driver grep -c 'CHECK('` == **42** ✓ (stop-7 holds); P13 H2/H3 needle `int k = 8 + seq_tiles[i][4];` count==**3** at post-E2 lines **:1194/:1227/:1429** ✓ (e1-shift rows :1187→:1194, :1220→:1227, :1422→:1429 — all MEASURED post-E2, not predicted); spot-checks: H5 SKIPPED-leg grammar :989 ✓ (e1-shift :982→:989), H6 canary needle "base 0" :1718 ✓ (:1711→:1718), H7 `compose_settled_plate(8,` :1769 ✓ (:1762→:1769).

## 3. Cross-adopt: rc-t2-arm-refresh-1.md (4464d77) vs audit-5 E-rows — dedupe

| audit-5 row | 4464d77 row | class | disposition |
|---|---|---|---|
| E4/E5 (t2-arm-1 L34/L38 rotted 7280ea3→7280ea9) | E-3 (t2-arm §4 row-1 + cites) | SAME rows (same rotted sha, same correction, both ancestor YES) | **DEDUPE — cite both; one correction** |
| drift note (iv) (t2-arm §2 untracked set "5 build/ dirs + live sibling docs in flight" stale) | E-1 (rc-arm §2 + t2-arm §2 untracked-set composition) | SAME class (untracked-set composition drift) | **DEDUPE — one note; live composition @3ca51a3/f3fef5e: 5 build dirs + scratch/ (sibling t9b-arm-1.md landed bba9fee mid-lane)** |
| E6/E7/E8 (stale waiver d4382fcd→93f0e5fa) | — | audit-5 only (4464d77 covered the same rows in its §5 d4382fcd sweep — FAIL-branch rows only, no live-expect rows) | stand |
| — | E-2 (t2-arm §2 landing grep false-positive: `git log --oneline \| grep -m1 -E 'P3-A3FIX-E[12]'` returns 25ed29d, the card's own commit) | NEW (t2-arm-specific) | **NEW row — cite 4464d77 E-2; use rc-arm §1 row-2 subject-only grep as landing gate** |
| — | E-3b (t2-arm §1 row-2 fallback `-i 'R-C.*SEAT'` matches P3-T6A-ARM-1, not R-c landing) | NEW (t2-arm-specific) | **NEW row — cite 4464d77 E-3b; do NOT use the fallback at wake** |
| — | E-4 (rc-arm §3 cite 6c4dbda → 935b38a dirt-errata supersedes preamble) | NEW-ish (distinct from audit-5 E1–E3 which are rc-seat-brief L26/L31 sha cites) | **cite both; 6c4dbda → 935b38a at wake** |
| — | E-5 (rc-arm §1 row-2 + t2-arm §1 row-2 are landing-time gates; at live HEAD both correctly return 0 pre-landing) | informational — **superseded by E1+E2 landing** (both fired at 3f453c7/aad13b8) | do not re-dispatch from E-5's stale parked-state reading |
| E9 (a3fix-arm ARM-2 sheet absent → 6ede866 landed) | — | audit-5 only; confirmed again @3ca51a3 | stand |
| E11 (0.4964 expectation stale) | — | audit-5 only; confirmed again @3ca51a3 (0 in both files) | stand |
| — | (canary-ladder 611403f DISPUTE-2: bk-arm sheet 8d96e57 tip, content 521b458) | related (stale arm-card cell class) | stand; bk-arm is consumed-by-T3 (gated) |

## 4. This-lane new rows (live-HEAD finds — NOT double-counted with -5's rows)

- **N-1 (tip-anchored landing-gate grep is stale-by-tip-movement):** rc-arm §1 row-2 and a3fix-arm §1 row-2 both read `git log -1 --format=%s | grep -c 'A3FIX'`. At 3ca51a3 this returns **1** — but the match is the `P3-E1-WITNESS-1` commit's subject line, which contains "(P3-A3FIX-E1)" as prose; the actual E2 landing (aad13b8) is NOT the tip. A wake receipt must NOT read "1" as "E2 landed at the tip". Correct landing-time evidence = the landing receipt itself (aad13b8 subject + body) — **RETYPED by 4a4efc3**: `git rev-list -1 --grep=^P3-A3FIX-E2 HEAD` (→ aad13b8).
- **N-2 (rc-arm §1 row-9 trio-declaration expectation fails as-typed):** neither 3f453c7 nor aad13b8 carries any trio sha (`c5dbc75d`/`d5ede9bb`/`0da56e92` — grep 0 both msgs). The substance holds (trio rows byte-exact at HEAD: grep 4, :161-163 unchanged); the "≥1 trio declaration in landing msg" expectation is stale-as-written (same class as E11 — fingerprint expectation). At wake, record "trio zero-pin-move intact (grep 4); no declaration in landing msg — expectation stale". **RETYPED by 4a4efc3:** row-9 scoped to the landing commit, informational not hard gate.
- **N-3 (rc-arm §1 row-3 line-count vs match-count):** `git log -1 --format=%B | grep -cE '0\.2625|0\.6851'` returns **1** (both values on one line), not the typed "2". Match-count = 4. **RETYPED by 4a4efc3:** retyped to `-o` count == 2 per value (TI 0.2625 x2 AND CANARY 0.6851 x2). Honest reading: "≥1 line-match carrying both values".
- **N-3b (steer-priority ERRATA ROW from 4a4efc3):** the `0.4964 >= 1` STOP-branch expectation (audit-5 E11 class, rc-seat-brief P7, rc-arm row-2 discriminator, wake-pack :141) is **SUPERSEDED** by the 4-gate landing-fingerprint set (a) `grep -c 'midpoint (TI 0.2763'` == 1; (b) `grep -c '0.4821'` == 1; (c) E2 landing msg carries TI 0.2625 x2 AND CANARY 0.6851 x2 (grep -oE); (d) `grep -c 'owner-verified board tile-pair midpoint'` == 1 — all four re-grepped at 1a26292 same-turn by the sibling lane. STOP-branch must NOT fire on 0.4964. Audit-5's E11 stands as a stale-expectation record; the retype supersedes it operationally.
- **N-4 (rc-seat-brief L31 stale, E3 correction NOT applied):** audit-5 is a read-only audit — its E3 correction (de9061d→3ba229c) was emitted, not applied; the doc at HEAD still cites `de9061d` at L31. Also the content-landing tip of `docs/p3-a3-rb-integration-1.md` is `46c162f` (ADDENDUM), not `3ba229c`. Audit-5 E3 stands; correction applied at wake. (L26 cites 022845b — already corrected; L31 still de9061d.)
- **N-5 (sha-remap 54b974f force-push landed before this audit):** main was force-pushed post-rewrite (metadata-only; trees byte-identical; 785 old→new sha remaps across 135 files). All cited shas ancestor-verified YES same-turn @3ca51a3 (022845b, 23a11a0, 3ba229c, 46c162f, 54b974f, 7280ea9, 25ed29d, 10ee3ac, 4917411, 6ede866). Audit-5's E1/E2/E3 corrections verified against live `COMMIT-MAP-20261201-rewrite.txt` (77ecf4e→022845b, 4ef3fa4→23a11a0, de9061d→3ba229c — all present). Sibling untracked docs stayed out.
- **N-6 (E1+E2 receipts confirmed):** aad13b8 msg carries TI 0.2625 / CANARY 0.6851 (deviation 0.000 < 0.005), menu preview 14/14 incl. id-8 CA-A3-2 canary, driver 42 naive, oldpol 4, STOP-3 no-fire (c_ti 0.2625 < 0.500; c_flat 0.6851 ≥ 0.500). 3f453c7 msg carries the E1 hunk set. Both shas ancestor-verified YES same-turn.

## 5. Counts vs -5 baseline (NOT double-counted)

- **Docs completed:** 28 (same audit set as -5 — a3fix/rc/t2/t3/bk/t6a/t4/t5 briefs + t6b/t7/t8/t9a/t9b banked + 9 consolidates + 5 arm cards). Re-checked fresh at 3ca51a3; NOT re-emitted as new docs.
- **Cites checked:** 924 (767 sha + 43 path:line + 114 needle — same totals as -5, re-run fresh via `scratch/audit5b.py`, committed-read-only, commit-map read via `git show HEAD:`) + **11 NEW P9/P13 needle rows** (6 t6a A1–A6 + 1 bk P9 CHECK + 1 bk P13 H2/H3 count-3 + 3 bk H5/H6/H7 spots).
- **Sha classification @3ca51a3:** 767 total = 739 OK-ancestor / 25 UNRESOLVABLE (24 gitlink pins disclosed + 2×7280ea3 rotted → corrected E4/E5 → 7280ea9) / 3 PRE-REWRITE-ERA (E1/E2/E3 → 022845b/23a11a0/3ba229c).
- **Path:line cites:** 43 total = 20 host in-range / 21 era in-range @pin / 2 doc-internal md. Era cites re-spot-verified this pass (TObject.cpp:118-119, MallocLoadFilePrc.cpp:1392-1406, TTitleScene.cpp:342-344, TAdMultiChgGameModeGC_Scenes.cpp:340-342, TTitleMenu.cpp:77-78/:144, TTitleBackground.cpp:147, SystemBootInit.cpp:123, TitleTextures.cpp:51, TScreenFadeController.cpp:96-105, TAdDrawLineCtrl.cpp:161-164, ControllerInput.cpp:33-34, gjSystem.c:233-245 — all in-range @pin 8369a016f).
- **Needle greps:** 114 total (0 zero-hit) — same as -5.
- **Seat-ready flags:** YES **3** (a3fix-seat-brief-1, a3fix-consolidate-1 — unchanged; a3fix-arm-1 — FLIP from NO to YES-consumed, trigger fired, §2/§4 corrected this audit) / NO **25** (unchanged — all gated on unlanded predecessors, armed-unfired, or consumed-with-stale-rows).
- **New rows emitted this pass:** 11 P9/P13 needle rows (§2a) + 7 new rows N-1..N-6+3b (§4 — N-1 tip-anchored gate retype, N-2 trio-in-msg retype, N-3 line-count retype, N-3b steer-priority supersession of E11, N-4 L31 stale-not-applied, N-5 sha-remap disclosure, N-6 receipts confirmed) + cross-adoption dedupe (§3) — no row re-emitted as new where it overlapped -5's rows.
- **Remaining NOT-YET list** (wake-time duties, not audit gaps): rc-seat-brief P13 needle inventory (rc-intake §1 five-file needles — not re-run this pass); a3fix-consolidate outcome-branch walk (branch A/B/C at wake); rc-consolidate outcome-branch walk at R-c wake; rc-arm/t2-arm §2 wake re-verify at true wake; t4/t5-arm wake re-verify (pointer doc `docs/p3-t45-post-land-recheck-1.md` still absent); sibling `docs/p3-t9b-arm-1.md` (landed bba9fee mid-lane — NOT in audit-5's set, not audited here; its §1/§2 absolutes are the sibling lane's receipt).

## 6. Verdict

**AUDIT-5-COMPLETE.** The §3a NOT-YET-AUDITED list is fully re-verified at post-E2 HEAD `3ca51a3` (3ca51a3 = P3-E1-WITNESS-1, docs-only, zero host/ code delta). E1+E2 are LANDED (3f453c7 + aad13b8 — RB_CANARY_MAX 8, menu 471L, spawn 9/8, oldpol 4 clut / 3 menu, driver 1787L 42/41, 0.4964 still 0, A88C5A36 still 0). The one genuine gap carried by -5 (post-E2 re-verification) is closed by this pass. No doc in the §3a list remains un-verified; remaining items are wake-time duties named in §5. No dispatch authorized by this doc.

Discipline: zero builds/launches; local_assets path-class + hashes only, bytes never committed; era reads object-level @pin, submodule untouched; disc paths never printed; own-path add exactly docs/p3-anchor-audit-5b.md; no -A, no amend, no push; no kanban; Scott Lowry identity; Claims==stat: docs/p3-anchor-audit-5b.md (1 file)

---
**P3-L2-STAMP-12 (2026-12-02) — anchor-audit-5b landing-errata stamp (append-only, zero-build, own-path explicit pathspec; trio committed b21b669, 0 M; submodule 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Stale lines :17 ("menu A88C5A36 | 0 | CONFIRMED (R-c unlanded)") / :47 ("t2-arm §1 rows 2-5 R-c-landing gates all UNMET (RC-RESEAT=0, 12=0, CHECK=8, A88C5A36=0)").
Corrected: gates MET at P3-RC-RESEAT-2 `b21b669` — RC-RESEAT=1, RB_CANARY_MAX 12 @:57, CHECK 9, spawn 13/12, A88C5A36 = 2 (>=1), driver 616L; menu 19/19 LANDED-TRUTH; trio committed (0 M).
Re-check: `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'` -> 2; `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('` -> 9.
