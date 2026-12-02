# P3-RC-HUNKRETYPE-1 — R-c brief hunk old-side RE-DERIVATION (post-E1/E2)

**Scope:** every typed hunk/old-side needle in `docs/p3-rc-seat-brief-1.md` (935b38a) + `docs/p3-rc-consolidate-1.md` (7280ea9) — re-grepped against live HEAD. Sibling reads (rc-arm 10ee3ac, canary-ladder 611403f, rc-t2-arm-refresh 4464d77, rc-prep 39b3c77-landed, e1-shift 7600a02) are cite-only. ZERO-BUILD; committed `git show HEAD:` reads only; working tree never read as source; submodule gitlink `8369a016f` ls-tree only, checkout untouched; disc paths never printed; local_assets path-class only; own-path add; no -A/amend/push/kanban; Scott Lowry identity.

**Headline disclosure:** E2 LANDED while this lane ran — `aad13b8` (`P3-A3FIX-E2`, driver :919 7-line comment insert, 1780→1787, comment-only, 42 CHECKs unchanged). HEAD moved `c253a39` → `7600a02` → `1a26292` → `bba9fee` during the lane (e1-shift-1 + anchor-audit-5 + t9b-arm sibling docs; zero host/ delta since `1a26292`). ALL greps below re-run at write-step HEAD `1a26292`; commit-step HEAD `bba9fee` re-resolved same-turn and every key grep re-verified identical at that tip (menu 471 L / driver 1787 L / CHECK 42 / `RB_CANARY_MAX 8` @:57 / `default:` @:367 / `spawn_canary(8…)` @:415 / `rb_fnv` @:446 / stats @:461 / `got[16]` @:195). The brief's E2-pending framing ("0.4964 ≥1 GO-branch") is stale — see §1.

---

## §1 — THE ERRATA ROW (steer priority — call out first): brief P7 / BK-P6 `0.4964` ≥1 SUPERSEDED

**Verdict: RETYPE.** Root cause: the :919 chosen-block was typed VERBATIM from l7p4-refix §3, which records the midpoint only as prose (owner-verified board tile-pair midpoint of TI 0.2763 / FLAT 0.7164 = 0.4964 arithmetically; the literal string `0.4964` NEVER lands in the driver by design). The landed driver carries the band law as prose ("the 0.500 floor is the owner-verified board tile-pair midpoint (TI 0.2763 / FLAT 0.7164…)"), never `0.4964`.

This is expectation rot, NOT a stop condition. **The R-c wake: `0.4964` ≥1 expectation SUPERSEDED BY THIS ROW; the STOP-branch must NOT fire on it.**

**Substitute landing-fingerprint gate set (re-grepped at live HEAD `1a26292`, same-turn):**

| # | gate | command | live output | verdict |
|---|---|---|---|---|
| (a) | block present | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'midpoint (TI 0.2763'` | **1** | PASS |
| (b) | teeth-loss cite present | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c '0.4821'` | **1** | PASS |
| (c) | E2 receipt values in landing msg | `git log -1 --format=%B aad13b8 \| grep -oE '0\.2625\|0\.6851'` | `0.2625` ×2, `0.6851` ×2 | PASS |
| (d) | :915-930 block present | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'owner-verified board tile-pair midpoint'` | **1** | PASS |

(c) cross-check vs rc-arm §1 row-3 ("grep -cE '0.2625|0.6851' expect 2"): the landed E2 msg is a single-line subject+body, so `-c` counts LINES = **1**, not 2 — the "expect 2" is itself rotten (same class); the correct check is `grep -oE` match-count == 2 per value (as pasted above), or `grep -cE` ≥1 line containing both. See §2.

**The landed :915-930 block (verbatim, HEAD `1a26292`):**

```
    /* ---------- P2-ORCL L7-P4: container-layout coherence gate ----------
     * Mean adjacent-pixel color distance (H+V) over the readback logo rect
     * vs its row-shuffled baseline: correct TI 8x4 decode of real art lands
     * ~0.3, the planted WRONG-decode CANARY (same pixels expanded FLAT —
     * the pre-fix behavior, the owner's "random lines") must land >=0.5.
     * Band law (RC-L7P4-1 re-derivation, docs/p3-l7p4-refix-1.md §2): the 0.500
     * floor is the owner-verified board tile-pair midpoint (TI 0.2763 / FLAT
     * 0.7164, docs/p2-oracle-1.md §5) under THIS normalized ratio metric and is
     * palette-LAW-STABLE: V-bitrep moves TI->0.2625 / canary->0.6851 (margins
     * -47.5% / +37.0%). The 0.4821 "teeth loss" (docs/p3-a3-impact-1.md §2) was
     * the UNNORMALIZED proxy (adjacent MAD/255, no shuffle denominator) — not
     * this instrument; floor holds, do NOT re-tune on proxy numbers.
     * Gate can fail both ways: PASS requires tiled-metric < 0.5 AND
     * canary-metric >= 0.5. Both printed. Fixture regime (no genuine blob)
     * SKIPS the metric but keeps the count (era regime = 13 legs). */
```

(`grep -c '0.4964'` = 0 at HEAD — confirmed; E2's `:920-926` = the 7 inserted comment lines; `:927` = `* Gate can fail both ways…`; driver wc = 1787; driver CHECK = 42; all four gates PASS.)

**BK brief P6 (cite-only note, not retyped — sibling brief):** `docs/p3-bk-seat-brief-1.md` :44 carries the identical `grep -c '0.4964'` ≥1 expectation ("TI 0.2625 / CANARY 0.6851 band is BASELINE at this seat"). Same rot, same disposition: superseded by THIS row — the BK wake must not fire its STOP-branch on it. Cite-only; no edit made (own-path law).

---

## §2 — Sweep: other post-E2 fingerprint expectations in brief + consolidate + rc-arm (same failure class)

| # | doc:row | expectation | live (HEAD `1a26292`) | verdict |
|---|---|---|---|---|
| S1 | brief P7 | `grep -c '0.4964'` ≥1 (E2 landed) | **0** | RETYPE — §1 fingerprint set; 0.4964 ≥1 expectation SUPERSEDED |
| S2 | brief P9 | driver `grep -c 'CHECK('` == 42 | **42** | STANDS — comment-only E2, count unchanged |
| S3 | consolidate §3b | driver wc -l == 1787 post-E2 | **1787** | STANDS — measured |
| S4 | rc-arm §1 row-3 | `git log -1 --format=%B \| grep -cE '0\.2625\|0\.6851'` expect 2 | **1** (single-line msg; `-c` counts lines; `-o` matches = 2 each) | RETYPE — expect "≥1 line containing both values" or `grep -oE` count == 2 per value |
| S5 | rc-arm §1 row-2 | `git log -1 --format=%s \| grep -c 'A3FIX'` == 1 at tip | **0** (tip = `1a26292` anchor-audit-5; tip-position gate, not content) | RETYPE — anchored landing-time gate: `git rev-list -1 --grep='^P3-A3FIX-E2' HEAD` → `aad13b8` (verified) |
| S6 | rc-arm §1 row-9 | `git log -1 --format=%B \| grep -cE 'c5dbc75d\|d5ede9bb\|0da56e92'` ≥1 (trio-in-msg, zero-pin-move declaration) | **0** — NEITHER landed E1 nor E2 message carries trio shas | RETYPE — scoped to the landing commit (`git log -1 --format=%B aad13b8 \| grep -cE 'c5dbc75d\|d5ede9bb\|0da56e92'` = 0); the landed E1/E2 messages do NOT carry the zero-pin-move declaration — trio stability is declared by the LANDING REceipt docs (p3-a3-fix-1.md §4 STAYS) and by the trio doc rows (§3d below, all byte-exact) — treat row-9 as informational, not a hard gate |
| S7 | rc-arm §2 row-2 | `0.4964` grep == 0 (pre-E2 discriminator) | **0** — unchanged, but the discriminator is rotten: the landed post-E2 fingerprint is the §1 block | RETYPE — replace with §1 (a)-(d) gate set; 0.4964 == 0 is the expected state at ALL post-E1 heads, not an arm-condition discriminator |
| S8 | wake-pack :141 (cite-only) | "a3-fix E1+E2 landed: menu `:57` = `RB_CANARY_MAX 8`, `oldpol` ≥1, `0.4964` ≥1" | :57 == 8 ✓, oldpol == 4 ✓, 0.4964 == 0 ✗ | RETYPE (same as S1 — arm condition reads "0.4964 ≥1"; superseded by §1; wake must not STOP-branch on it) |
| S9 | rc-arm §2 row-4 / untracked-set | "5 build dirs + live sibling in-flight doc" | 5 build dirs + `scratch/` + `docs/p3-t9b-arm-1.md` (untracked); t9b-seat-brief committed 2c22284; composition drifted since 4464d77 | NOTE — shape holds (5 build dirs); file-set stale; do not chase ghost dirt |
| S10 | brief §3 P2 exact-string | `25:\tDECOMP_SHA := 8369a016f` | `25:DECOMP_SHA  := 8369a016f` (two spaces, not tab+space) | RETYPE pattern (needle-not-line) — VALUE `8369a016f` ✓; `grep -n 'DECOMP_SHA :='` returns the right line |

No other post-E2 fingerprint expectation survives as a content check — brief P8's `A88C5A36` == 0 (R-c unlanded) and `spawn_canary(` == 9 are content checks and both HOLD (§3).

---

## §3 — Per-hunk table (R-c brief + consolidate)

Verdict legend: **STANDS** = unique match at live HEAD, seat types it verbatim · **RETYPED** = emit RE-TYPED old-side quoted verbatim from `git show HEAD:` with correct line numbers at write-step HEAD `1a26292` · **SEAT-TIME-DUE** = depends on E2's driver +7 (none — E2 LANDED; see §4). Post-E1 shift grammar (e1-shift 7600a02, measured from landed `3f453c7`): menu lines 350-397 → +17; lines ≥398 → +18; driver lines ≥920 → +7 (E2 landed, `aad13b8`).

### 3A — brief §3 preconditions (P1–P13)

| # | check | old-side | live HEAD `1a26292` | verdict |
|---|---|---|---|---|
| P1 | pso_input.h :69-70 `ControllerInputContext *pad` | sed -n '69,70p' | both lines carry `ControllerInputContext *pad` (`pso_era_test_pressed_buttons_packed` / `pso_era_test_previous_buttons_packed`) | STANDS |
| P2 | vi_branch.mk `DECOMP_SHA := 8369a016f` | `25:\tDECOMP_SHA := 8369a016f` | `25:DECOMP_SHA  := 8369a016f` (two spaces) | RETYPED — pattern only; value ✓ |
| P3 | waiver `93f0e5fa…` | `cut -c1-8` | `93f0e5fa` | STANDS |
| P4 | menu :57 `#define RB_CANARY_MAX 8` | sed -n '57p' | `#define RB_CANARY_MAX 8` (in-place, same line) | STANDS |
| P5 | clut.h `oldpol` ≥1 | grep -c 'oldpol' | **4** (fn def :59 + 2 callsites :272-273 + comment) | STANDS |
| P6 | PACK(246,238,222,255) == 0 | grep -c | **0** (all 4 moved to `PACK(187,187,187,255)` by E1) | STANDS |
| P7 | driver `0.4964` ≥1 | grep -c | **0** — SUPERSEDED | RETYPED — §1 fingerprint set (a)-(d) |
| P8 | menu spawn_canary == 9 AND A88C5A36 == 0 | grep -c | **9** (1 sig + 8 calls) / **0** (R-c unlanded) | STANDS |
| P9 | driver CHECK == 42 | grep -c 'CHECK(' | **42** | STANDS |
| P10 | g9_log cap 256 | grep -n 'g9_log\[' | `:28:const char *g9_log[256]; int g9_log_n;` | STANDS |
| P11 | hg3 64 label | grep -c 'CHECK(' | **64** | STANDS |
| P12 | gitlink `8369a016f` | ls-tree | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | STANDS |
| P13 | needle inventory count==1 | rc-intake §1 five-file needles | spot-verified: canary_main sig :239 (unchanged, above :350: `static int canary_main(int n)` count 1) · `switch (n)` :253 → 1 · `int main(void)` :398 → 1 · `spawn_canary(8, 9, "CA-A3-2 REJECTED");` :415 → 1 · `default:` :367 → 1 · `CHECK(memcmp(built_a` :435 → 1 · `CHECK(rb_fnv(g_ci4_page` :446 → 1 · `/tmp/menu_dump.ppm` :451 → 1 · `int bad = sample_exact(g_xs` :453 → 1 · `CHECK(s->vtxdesc_cmds == 3 && s->dl_calls == 2` :461 → 1 | STANDS |

### 3B — brief §4 hunk inventory (R-c's own typing)

| # | hunk | old-side (pre-E1) | post-E1/E2 live line | verdict |
|---|---|---|---|---|
| H1 | dl.h :47 macro band (LISTC 392u / LISTD 104u) | `#define GX_MENU_LISTBS_WORDS 128u` @:47 | :47 — UNCHANGED (out-of-zone) | STANDS |
| H2 | dl.h tail block before :281 | `#endif /* GX_MENU_DL_H */` @:281 | :281 — UNCHANGED | STANDS |
| H3 | driver supply block after :132 | `}` closing `build_ci4_page` @:132 | :132 — UNCHANGED (out-of-zone; :133 = blank) | STANDS |
| H4 | drive zone | `static void drive_str(const u32 *str)` @:179 | :179 — UNCHANGED (out-of-zone) | STANDS |
| H5 | got[16]→got[32] @:195/:196 | `unsigned got[16];` @:195 · `if (n > 16 \|\| gxh_dl_sample(xs, ys, got, n) != 0) return -1;` @:196 | :195/:196 — UNCHANGED | STANDS |
| H6 | 24-cell roster (cells :212-226) | `static const unsigned g_xs[11]` @:212 · `g_ys[11]` @:213 · `g_want[11]` @:214 (11 cells, lines 212-225) · `g_ca7_*` @:228-236 | :212-225 / :228-236 — UNCHANGED (above :350) | STANDS |
| H7 | canaries case 9–12 before :350 default | `default:` @:350 (pre-E1) | `:367` — `        default:   /* H6: data-driven bounds — one message serves every rung band */` | RETYPED |
| H8 | spawn +4 after :397 | last spawn line @:397 (pre-E1) | `:415` — `    spawn_canary(8, 9, "CA-A3-2 REJECTED");` (insert after :415; post-E1 spawn list :404-415) | RETYPED |
| H9 | CHECKs :428-class + NEW chrome-page fnv CHECK | page-fnv CHECK @:428 (pre-E1) | `:446` — `    CHECK(rb_fnv(g_ci4_page, sizeof g_ci4_page) == 0x718A773131A3473Dull,` | RETYPED |
| H10 | :443-446 stats rewrite `vtxdesc==3 && dl_calls==3 && tris==50 && verts==100 && frames 1` | compound stats CHECK @:443-446 (pre-E1) | `:461-464` — verbatim: `    CHECK(s->vtxdesc_cmds == 3 && s->dl_calls == 2 && s->clrpos_flushes == 0\n          && s->tris_emitted == 20 && s->verts_decoded == 40\n          && s->frames_presented == 1 && s->verify_failures == 0,\n          "R-b stats law (rb §4 / rbcd-plan §3): …");` | RETYPED |
| H11 | preview.sh ONE hunk :185-193 | fail-closed block + export @:185-193 (pre-E1) | :184-193 — live: `:184 if [ "$SUBJECT" = menu ]; then` / `:185 RB_FON=…` / `:187 if [ ! -f "$RB_FON" ] …` / `:190-191 exit 3` / `:193 export GX_MENU_FON=…; export GX_MENU_GVP=…` | STANDS (needle-not-line; block unchanged, brief's :185-193 ≈ live :184-193) |
| H12 | canary map ids 9–12 (CA-R1..4, rc 9,9,9,2) | typed NEW | — (post-R-c expectation; live: `case 9:` grep == 0, `RB_CANARY_MAX 8`) | STANDS (expectation; R-c unlanded) |

### 3C — brief §5 battery-table rows (post-R-c expectations; live = pre-R-c)

| # | row | live HEAD `1a26292` | verdict |
|---|---|---|---|
| B1 | menu 13→14 (+1 two-source chrome-page fnv CHECK) | file-grep CHECK == 8; meter = run.sh printf (not runnable zero-build) | STANDS (pre-R-c expected) |
| B2 | RB_CANARY_MAX 8→12 | :57 == 8 | STANDS (pre-R-c expected) |
| B3 | ±0 readback 11/11 → 24-cell roster @got[32] | `got[32]` grep == 0; `0x00778800` grep == 0; cells 11 (:212-225) | STANDS (pre-R-c expected) |
| B4 | stats CHECK rewrite (not new leg) | :461-464 live | RETYPED (see H10) |
| B5 | bogus-id leg 8→13 via :350-352 | `default:` @:367; `grep -c 'CHECK(' == 8` | RETYPED — :367-369 |
| B6 | hg3 63/64 Δ0 | 64 | STANDS |
| B7 | driver 42 Δ0 | 42 | STANDS |
| B8 | logo fixture/genuine 13/13 · frames 24/24 · exit 37/37 · settled 25/25 | run.sh meters (not runnable zero-build) | STANDS (DERIVED, seat-only) |
| B9 | run.sh rc=0, EXIT=0 ×14 | grep -c 'EXIT=0' == **14** | STANDS |

### 3D — consolidate §3a/§3b/§3d/§4 (spot-verify rows)

| # | row | live HEAD `1a26292` | verdict |
|---|---|---|---|
| C1 | `A88C5A36FCE92E31` grep expect 1 (post-R-c) | **0** (R-c unlanded) | STANDS (pre-R-c expected) |
| C2 | `#define RB_CANARY_MAX 12` expect 1 (post-R-c) | **0** (live 8) | STANDS (pre-R-c expected) |
| C3 | `spawn_canary(` expect 13 (post-R-c) | **9** (1 sig + 8 calls) | STANDS (pre-R-c expected) |
| C4 | `got[32]` ≥1 @:195/:196 (post-R-c) | **0** (live :195 `got[16]`) | STANDS (pre-R-c expected) |
| C5 | `tris==50` expect 1 (post-R-c) | **0** (live `tris_emitted == 20` at :462) | STANDS (pre-R-c expected) |
| C6 | `LISTC 392u|LISTD 104u` expect 2 (:47 band, post-R-c) | **0** (live :47 `GX_MENU_LISTBS_WORDS 128u`) | STANDS (pre-R-c expected) |
| C7 | bogus-id leg 13 => rc=2 via :350-352 | `default:` @:367 (`:367-369` zone) | RETYPED — :367-369 |
| C8 | driver `grep -c 'CHECK('` == 42 | **42** | STANDS |
| C9 | driver `wc -l` == 1787 post-E2 | **1787** | STANDS |
| C10 | hg3 `grep -c 'CHECK('` == 64 | **64** | STANDS |
| C11 | run.sh `grep -c 'EXIT=0'` == 14 | **14** | STANDS |
| C12 | trio rows byte-exact (`c5dbc75d…`/18011 B · `d5ede9bb…`/29799 B · `0da56e92…`/12082 B) | sed -n '161,163p' matches; grep -cE == **4** | STANDS |
| C13 | L9 fnvs `40CAE59E|FC6DDD85|0D55D692|652A191B|1228EAD3` == 4 | **4** | STANDS |
| C14 | gitlink `8369a016f…` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | STANDS |
| C15 | waiver `93f0e5fa…` STABLE | `93f0e5faa9713ca0` | STANDS |
| C16 | clut.h `sed -n '249,250p'` (oldpol bodies) | **STALE** — :249-250 now reads unrelated loop code | RETYPED — `sed -n '272,273p'` → `gxh_rgb5a3_rgba8_oldpol(c0, pal[0]);` / `gxh_rgb5a3_rgba8_oldpol(c1, pal[1]);` (verbatim, HEAD `1a26292`) |
| C17 | `git grep -c rgb5a3_rgba8_oldpol HEAD -- host/` ≥3 | **5** (clut.h 4 + menu 1) | STANDS |
| C18 | menu `grep -cF '0x00778800'` ≥1 (C1 carry, post-R-c) | **0** (R-c unlanded) | STANDS (pre-R-c expected) |

---

## §4 — E1 landed-diff adjudication (git show 3f453c7) — six PACK lines + :436→:454 wording

E1 landed `3f453c7` (menu +18, clut.h +23). The six PACK anchor lines are ABOVE :350 (out-of-zone) — line numbers unchanged; values moved. R-c does NOT retype them (brief §4 item 2: "already landed by a3-fix E1 — R-c does NOT retype them; verify-then-consume").

| # | line | pre-E1 (684405a) | post-E1 (HEAD `1a26292`) | verdict |
|---|---|---|---|---|
| 1 | :215 T1 | `PACK(246,238,222,255)` | `PACK(187,187,187,255)` | E1 LANDED — STANDS (verified; R-c consumes) |
| 2 | :221 T7 | `PACK(246,238,222,255)` | `PACK(187,187,187,255)` | E1 LANDED — STANDS |
| 3 | :222 T8 | `PACK(246,238,222,255)` | `PACK(187,187,187,255)` | E1 LANDED — STANDS |
| 4 | :233 CA-7 (84,332) | `PACK(246,238,222,255)` | `PACK(187,187,187,255)` | E1 LANDED — STANDS |
| 5 | :234 CA-7 (89,332) | `PACK(0,0,0,255)` | `PACK(0,0,0,0)` | E1 LANDED — STANDS |
| 6 | :235 CA-7 (95,332) | `PACK(164,0,0,255)` | `PACK(0,0,0,182)` | E1 LANDED — STANDS |

`:436`→`:454` wording (R-b ±0 readback CHECK):
- pre-E1 `:436`: `CHECK(bad == 0, "R-b ±0 readback: 11/11 exact — 8 T cells on REAL CI4/RGB5A3 decode (stems cream idx3, bg/hole/AA-white idx0) + 3 R-a carried (cap white, interior black, clear)");`
- post-E1 `:454`: `CHECK(bad == 0, "R-b ±0 readback: 11/11 exact — 8 T cells (3 gray stems + 5 white) on REAL CI4/RGB5A3 decode + 3 R-a carried (cap white, interior black, clear)");`
- verdict: E1 LANDED (`3f453c7` diff hunk `@@ -433,7 +451,7 @@`) — wording moved from "stems cream idx3" to "3 gray stems + 5 white" — STANDS; R-c does NOT retype (only the stats rewrite at :461-464 + the NEW chrome-page fnv CHECK are R-c's).

Related landed E1 facts (verified): `RB_CANARY_MAX 7→8` @:57 (in-place, same line); case-8 block (17 lines) inserted before the :350 `default:` → default now at :367; 1 spawn line `spawn_canary(8, 9, "CA-A3-2 REJECTED");` inserted after old :397 → now at :415; menu 453→471 (+18); clut.h 344→367 (+23) — oldpol snapshot inserted above :51 (old :51 = `gxh_rgb5a3_rgba8` fn; new fn def at :73; OLD-POLARITY SNAPSHOT at :56-58, fn at :59).

---

## §5 — Counts + verdict

**Inventory (per-hunk rows across brief §3 + §4 + §5 + consolidate §3a/§3b/§3d/§4 + §4 six PACK + wording + steer/sweep):**

- Brief §3 preconditions P1–P13: 13 rows → STANDS 11 (P1, P3, P4, P5, P6, P8, P9, P10, P11, P12, P13) · RETYPED 2 (P2 pattern, P7 fingerprint)
- Brief §4 hunks H1–H12: 12 rows → STANDS 8 (H1 dl.h band, H2 tail, H3 supply, H4 drive, H5 got[16], H6 roster, H11 preview.sh, H12 canary map) · RETYPED 4 (H7 canaries, H8 spawn, H9 CHECKs, H10 stats)
- Brief §5 battery rows B1–B9: 9 rows → STANDS 7 (B1, B2, B3, B6, B7, B8, B9) · RETYPED 2 (B4 stats rewrite → H10, B5 bogus-id → H7-class)
- Consolidate §3a/§3b/§3d/§4 rows C1–C18: 18 rows → STANDS 16 (C1–C6, C8–C15, C17, C18) · RETYPED 2 (C7 bogus-id, C16 clut sed)
- E1 adjudication (six PACK + wording): 7 rows → STANDS 7 (E1 landed; R-c consumes)
- Steer §1 errata row + §2 sweep: 11 rows → RETYPED 8 (§1 errata, S1, S4, S5, S6, S7, S8, S10) · STANDS 2 (S2 driver CHECK 42, S3 wc 1787) · NOTE 1 (S9 untracked-set composition)

**Totals: 70 rows inventoried. STANDS 51 · RETYPED 18 · NOTE 1 · SEAT-TIME-DUE 0.** (Brief §4.3's driver +7 re-grep duty has ZERO R-c driver cites below :919 — E2 LANDED aad13b8 so the +7 class is MEASURED, not pending; no R-c hunk depends on it.)

**Verdict: RC-BRIEF-NEEDS-RETYPE.** First: §1 ERRATA ROW — brief P7 / BK-P6 `0.4964` ≥1 expectation is SUPERSEDED by the 4-gate fingerprint set (a)-(d); STOP-branch must NOT fire on it. Retyped old-sides the R-c wake consumes (not the brief's verbatim):
1. P7 → §1 (a)-(d) fingerprint gate set (verbatim commands + outputs pasted)
2. canaries case 9–12 → before :367 `default:` (was ":350")
3. spawn +4 → after :415 (`spawn_canary(8, 9, "CA-A3-2 REJECTED");`), was "after :397"
4. :428-class CHECKs → :446 (rb_fnv page CHECK), was ":428"
5. :443-446 stats rewrite → :461-464 (verbatim old-side pasted)
6. bogus-id leg via :350-352 → :367-369 (both brief §5 B5 and consolidate §3a C7)
7. clut.h witness-law `sed -n '249,250p'` → `sed -n '272,273p'` (verbatim lines pasted)
8. P2 pattern → `grep -n 'DECOMP_SHA :='` (value `8369a016f` verified; two-space grammar, not tab)
9. rc-arm row-3 expect-2 → "≥1 line containing both values" / `grep -oE` count == 2 per value
10. rc-arm row-2 tip-position gate → `git rev-list -1 --grep='^P3-A3FIX-E2' HEAD` (→ aad13b8)
11. rc-arm row-9 trio-in-msg → scoped to landing commit; landed msgs carry 0 trio shas (informational, not hard gate)
12. S8 wake-pack :141 arm condition (cite-only, no edit) — same 0.4964 ≥1 rot as §1; wake must not STOP-branch on it. S9 untracked-set composition (NOTE — 5 build dirs + scratch/ + docs/p3-t9b-arm-1.md untracked; t9b-seat-brief committed 2c22284; do not chase ghost dirt). S10 = P2 pattern (item 8). S2/S3 stand verbatim (driver CHECK 42, wc 1787).

Everything else stands verbatim (P1/P3/P4/P5/P6/P8/P9/P10/P11/P12/P13; H1-H6, H11, H12; C1-C6, C8-C15, C17-C18; all E1 adjudication rows; steer S2/S3/S9).

*Claims==stat: docs/p3-rc-hunkretype-1.md (1 file)*
