# P3-WAKE-CARDS-45-1 — pre-inked wake cards for the next four chain landings (R-c → T2 → T3 → BK → T6a)

**Write-step HEAD:** `88edd5c` (re-resolved same-turn at write; commit-step re-resolved same-turn). ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; committed reads `git show HEAD:` / `git grep HEAD` only; working tree never read as source; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched, era reads object-level only; sibling docs cited read-only, never staged or touched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity.

**How to use:** each section is self-contained. The integrator wake runs ONE verify block (all rows pasted as exact commands), then pastes ONE GOAL line. A row marked EXPECTED-AT-LANDING cannot be verified before the trigger lands — it is stated from the owning arm card, not from live output. A row marked SUPERSEDES names the row it kills and the doc/sha that owns the substitution. A failed VERIFY-NOW row is an errata row in §5 — never silently pass.

**Provenance / precedents:** pre-inked arm-card family (a3fix-arm 9f67daf+4917411, seat5-arm 1cb9743+206801b, rc-arm 10ee3ac+4464d77-refresh, t2-arm 25ed29d, t3-arm 2e7eae8, bk-arm 521b458+8d96e57, t6a-arm 877ce8e). Fleet win today: zero-typing wakes (arm cards + hunkretype). HARD CAP 30 min per wake-card; PARTIAL per wake-card is acceptable and reported in §6.

---

## §1 — [WAKE-Rc-LANDED] — R-c reseat (SEAT 3; trigger = a3-fix E1+E2 landed)

**Owning cards:** rc-arm `10ee3ac` (+ refresh `4464d77`), rc-seat-brief `6c4dbda`/errata `935b38a` (§7 skeleton), rc-hunkretype `4a4efc3` (anchored-grep fix + fingerprint set), rc-consolidate `7280ea9` (over `7280ea3` — E-3: `7280ea3` is invalid, cite `7280ea9`).

**Trigger already satisfied at write-step HEAD** (E1 `3f453c7` + E2 `aad13b8` both landed) — R-c is the seat-3 dispatch that has NOT fired yet (`A88C5A36FCE92E31` == 0, `RB_CANARY_MAX` == 8).

### 1a. Verify block (all rows; verdict labels per row)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # <L> — record in wake receipt
git rev-list -1 --grep='^P3-A3FIX-E2' HEAD                                 # expect aad13b8… — 4a4efc3 anchored-grep fix (row-2 tip-position gate, SUPERSEDES rc-arm row-2 'A3FIX' tip-position grep)
git log -1 --format=%s | grep -c '^P3-RC-RESEAT'                           # expect 1 at R-c landing (anchored, t2-hunkretype M2 / rc-t2-arm-refresh E-3b); EXPECTED-AT-LANDING — live 0
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'midpoint (TI 0.2763'   # expect 1 (gate a); live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4821'              # expect 1 (gate b); live 1 — VERIFY-NOW-PASSED
git log -1 --format=%B aad13b8 | grep -oE '0\.2625|0\.6851' | sort | uniq -c   # expect 2 each (gate c, grep -oE not -c — S4 rotten-row fix); live 2/2 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'owner-verified board tile-pair midpoint'   # expect 1 (gate d); live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4964'              # expect 0 — 0.4964 ≥1 expectation SUPERSEDED by gate set (a)-(d) (4a4efc3 §1; BK-P6 same rot) — do NOT STOP-branch on it; live 0 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'                  # expect RB_CANARY_MAX 12 at R-c landing (P6 content gate, authoritative); live 8 (a3-fix-only) — EXPECTED-AT-LANDING
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('              # expect 9 (8 = 13/13 legs pre-R-c + 1 chrome-page CHECK = 14/14 legs; run.sh printf is the true meter, ledger §0); live 8 — EXPECTED-AT-LANDING
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'spawn_canary('       # expect 13 lines / 12 calls (1 sig + 12 calls); live 9 (1 sig + 8 calls) — EXPECTED-AT-LANDING
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'    # expect >=1 (chrome-page CHECK, R-c §8.1 page anchor); live 0 — EXPECTED-AT-LANDING
git show HEAD:docs/p3-rc-prep-1.md | grep -c 'A88C5A36FCE92E31'             # expect >=1 in rc-prep page cite (paste-proxy anchor); live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('              # expect 42 naive UNMOVED (CA-A3-1, MUST-NOT); live 42 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('      # expect 41 call-site-anchored; live 41 — VERIFY-NOW-PASSED
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('             # expect 64 label UNMOVED (Δ0); live 64 — VERIFY-NOW-PASSED
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # expect 63 truth; live 63 — VERIFY-NOW-PASSED
git show HEAD:docs/p2-seq9-datum-1.md | sed -n '161,163p'                   # trio byte-exact :161-163 — composite c5dbc75d…/18011 B · capture d5ede9bb…/29799 B · canvas 0da56e92…/12082 B; live byte-exact (grep 4) — VERIFY-NOW-PASSED
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                # expect b98aea33 (v8-batch, b98aea33-only-else-Scott-OK); live b98aea33 — VERIFY-NOW-PASSED
git ls-tree HEAD external/pso-decomp                                       # expect 1c467e8cf6… (MUST-NOT move); live 1c467e8cf6… — VERIFY-NOW-PASSED
git status --porcelain | grep -c '^ M'                                     # expect 0 (dirt-errata authoritative command, acaa1ca); live 0 — VERIFY-NOW-PASSED
git status --porcelain | grep '^??'                                        # expect 5 build/ dirs + scratch/ + live sibling docs (shape only; file-set composition drifted since 4464d77 — S9 NOTE, do not chase ghost dirt); live 8 (5 build/ dirs + scratch/ + sibling docs + this card) — VERIFY-NOW-PASSED (shape)
```

**Deviation rule:** E2 actuals vs TI 0.2625 / CANARY 0.6851 — deviation >0.005 on either leg => NO DISPATCH, escalate (5913b8b §1 branch B). Trio sha moved without explicit landing-msg declaration => §4 row 4, stop-12.

### 1b. GOAL line (paste-ready — dispatches T2)

`Execute docs/p3-t2-seat-brief-1.md (49c7d30) VERBATIM at landing HEAD — brief = authority, t2-hunkretype doc (8ced82e) SUPERSEDES t2-arm card (25ed29d), refresh (4464d77) historical; SEAT 4 T2 FULL, E1+E2 typ2/cap4, HARD CAP 50 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t2-consolidate-1.md (acaa1ca); mkfix-card 58816c2 absorbed INTO T2's event per its CARD-READY-FOR verdict — ONE-FOR-ONE bringup.mk comment lines 65-66 (stale "99" → "2924", "+ keep-flags" → "+ 1549 RUNTIME-WAIVE types + keep-flags") inside the same battery run, NEVER standalone, with run.sh rc=0 same-run.`

### 1c. Stop rows

- R-c stopped/unlanded (§1a row-2 anchored grep fails / A88C5A36 == 0 at tip) => T2 stays PARKED, chain halts at R-c; dispose R-c stop-datum per `docs/p3-rc-consolidate-1.md` (latest `7280ea9`); re-arm at R-c landing.
- E2 deviation >0.005 on either leg => NO DISPATCH — escalate first (5913b8b §1 branch B).
- Moved undeclared pin (trio/gitlink/waiver/L9 fnvs/supply goldens) => STOP-census per dd560ff §2 / §4 stop-12.
- A88C5A36 already == 1 at intake => R-c already landed => stop, escalate.

---

## §2 — [WAKE-T2-LANDED] — T3 wake (SEAT 5; trigger = T2 landing)

**Owning cards:** t3-arm `2e7eae8`, t3-seat-brief `e8a591a` (over abb0be2/9e69f49), t3-consolidate `ee048ac` (over 429503c), t-d presheet `b6bc58c`+`c1cfd28`, TD-FOLD-2 `ee048ac`.

### 2a. Verify block (all rows)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # <L> — record in wake receipt
git log -1 --format=%s | grep -c 'P3-T2-SEAT'                             # expect 1 (P3-T2-SEAT-1 grammar, t2-seat-brief-1 §7); EXPECTED-AT-LANDING — live 0
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c '"tts"'         # expect 1 (P3 content gate — T2's own def row, EV-4; 0 => stop); EXPECTED-AT-LANDING — live 0
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_t2_'           # expect >=1 (P3 content gate; 0 => stop); EXPECTED-AT-LANDING — live 0
git grep -c 'title_scene_instance' HEAD -- host/ | wc -l                   # expect >=1 (T2 first-lander owns the def, t23 §3 EV-4; T3 must NOT re-define); EXPECTED-AT-LANDING — live 0
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log\[256\]'     # expect 1 — T3-unlanded marker; 512 => T3 landed first = queue violation => STOP (t3-arm §4 row 2); live 1 — VERIFY-NOW-PASSED
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('             # expect 64 label (T2 adds ZERO CHECKs; Δ0); EXPECTED-AT-LANDING — live 64 — VERIFY-NOW-PASSED (Δ0 today)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # expect 63 truth; live 63 — VERIFY-NOW-PASSED
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                # expect b98aea33 (v8 landed; any other => waiver law => STOP); live b98aea33 — VERIFY-NOW-PASSED
git ls-tree HEAD external/pso-decomp                                       # expect 1c467e8cf6…; live 1c467e8cf6… — VERIFY-NOW-PASSED
git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED'               # expect 1 (TD-FOLD-2 / ERRATA-5-ADD — single HG3.282 golden+canary block; the ONE seat verify command); live 1 — VERIFY-NOW-PASSED
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF '    timeset.restart_main_phase();'   # expect 1 (T-d needle, @:443 base; count==1 governs, not the line); live 1 — VERIFY-NOW-PASSED
```

**Stale gate grammar warning (ca63288):** ca63288 ruled "T-d stays v7b-green-gated" — that grammar is STALE. ee048ac TD-FOLD-2 supersedes it: single HG3.282 golden+canary insertion block (4 CHECKs = T3's entire +4, 64/63→68/67 label/truth), anchor :441, needle==1 @:443. The T-d seat verify is the ONE command `grep -c 'PRE-TYPED'` == 1 — do not re-type T-d blind from era-peek.

**Stop rows:** T2 unlanded/stopped (rows 2-3 fail) => PARKED, chain halts at T2 (t3-consolidate §1 branch B; check which upstream row is missing — rows 1-4 hard-order); hg3 ≠64/63 at wake => collision detector, STOP-with-datum; regen GUARD-miss => STOP (never retype blind from era-peek — E6 table sole regen authority); g9_log 256→512 flip => H6, T3's own flip, expected after T3 lands (68/67 label/truth); T-d PRE-TYPED ≠1 => STOP-escalate; T3 landed-out-of-order (g9_log[256] == 0 / g9_log[512] == 1 before this wake) => STOP, escalate (t3-arm §4 row 2).

### 2b. GOAL line (paste-ready — dispatches T3)

`Execute docs/p3-t3-seat-brief-1.md (e8a591a) VERBATIM at landing HEAD — brief = authority; SEAT 5 T3 FULL, 1 event / cap 2, HARD CAP 50 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t3-consolidate-1.md (ee048ac); T-d ONE-command seat verify PRE-TYPED==1 + needle==1 @:443 (supersedes ca63288 stale grammar — single HG3.282 block, anchor :441); regen GUARD-miss = STOP; g9_log cap 256→512 flip (H6); landing hg3 68/67.`

---

## §3 — [WAKE-T3-LANDED] — BK wake (SEAT 6; trigger = T3 landing)

**Owning cards:** bk-arm `521b458`+`8d96e57` (disclosure), bk-seat-brief `6e2c02d` (over 731c463), bk-consolidate `cca138c` (over 362bb37), brandknob-intake `2897ed4`, sheet `f3fc36a`+`5825c2b`.

### 3a. Verify block (all rows)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # <L> — record in wake receipt
git log --format=%s | grep -m1 -E '^P3-T3-SEAT-1 '                         # expect >=1 (P3-T3-SEAT-1 grammar, t3 brief §8 skeleton); EXPECTED-AT-LANDING — live 0
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect cap 512 (T3's flip); EXPECTED-AT-LANDING — live 256 (T3 unlanded => stop)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # expect 67 truth (label 68); EXPECTED-AT-LANDING — live 63
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('               # expect 68 label; EXPECTED-AT-LANDING — live 64
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'                  # expect RB_CANARY_MAX 12 (R-c landed); EXPECTED-AT-LANDING — live 8
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'midpoint (TI 0.2763'   # expect 1 (gate a — SUPERSEDES bk-arm row-6 0.4964≥1; 0.4964 MUST-NOT-FIRE); live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4821'              # expect 1 (gate b); live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'owner-verified board tile-pair midpoint'   # expect 1 (gate d); live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4964'              # expect 0 — MUST-NOT-FIRE (4a4efc3 §1; BK-P6 same rot); live 0 — VERIFY-NOW-PASSED (gate is (a)-(d), not 0.4964)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'    # expect 1 (chrome-page CHECK = menu 14 era); EXPECTED-AT-LANDING — live 0
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('              # expect 42 UNMOVED (stop-7); live 42 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF 'int k = 8 + seq_tiles[i][4];'   # expect 3 (H2 :1194 / H3 :1227 / :1429 S2-internal — never edit :1429; +7 post-E2 per bkt6a-hunkretype §1 rows 9-11); live 3 — VERIFY-NOW-PASSED
git show HEAD:host/gx/preview/preview.sh | grep -c 'GX_LOGO_BRAND'          # expect 0 pre-land (row 6 unlanded); live 0 — VERIFY-NOW-PASSED (>=1 => BK already landed => STOP)
git show HEAD:host/gx/preview/preview.sh | sed -n '54,55p'                  # expect first-lander alternation window|dl|menu|logo|logo-genuine|frames-genuine (no title-*); live PASS — VERIFY-NOW-PASSED (needle-quote, not line numbers)
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'   # expect 4 (trio byte-exact :161-163); live 4 — VERIFY-NOW-PASSED
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                # expect b98aea33 (v8 landed; d4382fcd => STOP — v8 unlanded); live b98aea33 — VERIFY-NOW-PASSED
git ls-tree HEAD external/pso-decomp                                       # expect 1c467e8cf6…; live 1c467e8cf6… — VERIFY-NOW-PASSED
git status --porcelain | grep -c '^ M'                                     # expect 0 (dirt-errata authoritative command); live 0 — VERIFY-NOW-PASSED
```

Gate rows (wake-pack row 6 — post-landing battery, seat HEAD, truth = run.sh printf, never file grep): fixture/genuine 13/13 · 13/13 · frames 24/24 · frames+exit 37/37 (non-sega: 37/37 + 7 SKIPPED lines) · settled 25/25 ALL brands · driver CHECK 42 UNMOVED · menu 14/14 post-R-c · hg3 68/67 · run.sh rc=0 + 14×EXIT=0 · §6 pins byte-exact · gitlink · waiver b98aea33 only. **bkt6a-hunkretype `1cc22a8` note (BK section): 20 driver spans +7 (all re-typed at seat, not at ink); BK-TYPES-NOT-CLEAN — 1 RETYPED (0.4964 fingerprint), 3 STALE (authoring-time baseline), 6 SEAT-TIME-DUE (R-c/T3-gated); neither stop-grade; seat-time re-grep (stop-8/P13) governs.**

### 3b. GOAL line (paste-ready — dispatches BK)

`Execute docs/p3-bk-seat-brief-1.md (6e2c02d) VERBATIM at landing HEAD — brief = authority; SEAT 6, 1 event / cap 2, HARD CAP 40 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-bk-consolidate-1.md (cca138c); intake GO 2897ed4; sheet f3fc36a+5825c2b; 0.4964 MUST-NOT-FIRE — 4-gate fingerprint set (a)-(d) per docs/p3-rc-hunkretype-1.md (4a4efc3); bkt6a-hunkretype 1cc22a8 — 20 driver spans +7 re-typed at seat; T3-first ordering (rows 1-5); stop-8 :919 re-grep duty; no §7 capture recipe at seat.`

---

## §4 — [WAKE-BK-LANDED] — T6a wake (SEAT 7; trigger = BK landing)

**Owning cards:** t6a-arm `877ce8e`, t6a-seat-brief `d2d7d36` (over 9d68c8e/fe104dc), t6a-consolidate `1553b51` (over 4d1be61).

### 4a. Verify block (all rows)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # <L> — record in wake receipt
git log -1 --format=%s | grep -c 'P3-BRANDKNOB-LAND-1'                     # expect 1 (P3-BRANDKNOB-LAND-1 grammar, bk-seat-brief §7); EXPECTED-AT-LANDING — live 0
git show HEAD:host/gx/preview/preview.sh | grep -c 'GX_LOGO_BRAND'         # expect >=1 (row-6 landed; content gate authoritative — bk-brief P12 first-lander zone); EXPECTED-AT-LANDING — live 0
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('              # expect 42 (BK MUST-NOT move — driver 42/41 naive label); live 42 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('      # expect 41 call-site-anchored; live 41 — VERIFY-NOW-PASSED
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('             # expect 68 label (67 truth, ERRATA-3 +4; T3 landed at wake); EXPECTED-AT-LANDING — live 64
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect cap 512 (T3's flip); EXPECTED-AT-LANDING — live 256 (queue drift => §4 row 2)
git grep -n 'pso_input_pump_live' HEAD -- host/gx                          # expect 0 (P12 gate law, wake-pack row 7); live 0 — VERIFY-NOW-PASSED (any hit => pre-existing gx-lane pump => census stop-5 => STOP)
git log --name-only f82e564..HEAD -- host/gx/dl/gx_dl.mk host/gx/dl/gx_logo_driver.cpp   # expect NO v7–v10 batch edit — DRIFT NOTE: live names gx_logo_driver.cpp via aad13b8 (E2 comment-only insert, disclosed); no v7–v10 batch edit (v7–v10 sheets touch gx_dl.mk only in make -n plan-check rows) — literal "expect EMPTY" SUPERSEDED (1cc22a8 §6 row 8 / §5 row 22); duty STANDS — VERIFY-NOW-PASSED-WITH-NOTE
git show HEAD:host/bringup/bringup.mk | grep -n 'INPUT       := \$(REPO)/host/input'   # P11 mirror trio TEXT grep (tabs part of needle; :29-31 STALE-BY-QUEUE): INPUT_OUT/INPUT_OBJS + sub-make rule all present VERBATIM — live :30-32/:418 — VERIFY-NOW-PASSED
git status --porcelain | grep -c '^ M'                                     # expect 0 (stale-preamble re-read; dirt-errata authoritative command); live 0 — VERIFY-NOW-PASSED
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                # expect b98aea33 (v8 one-disclosed-commit; only-b98aea33-else-Scott-OK); live b98aea33 — VERIFY-NOW-PASSED
git ls-tree HEAD external/pso-decomp                                       # expect 1c467e8cf6…; live 1c467e8cf6… — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'BRINGUP   := \$(REPO)/host/bringup'      # A1 :9 — live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF '\$(OUT)/gen: | \$(OUT)'                  # A2 :52 — live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'clang -target \$(LINK_TARGET) -o \$@ \$(LOGOBJS) \$(BRINGOBJS) \$(FRAMEWORKS)'   # A3 :84 — live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'clang -target \$(LINK_TARGET) -o \$@ \$(OUT)/gx_logo_driver_av1.o'   # A4 :89 — live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'L6CXXFLAGS :='                  # A5 :42 — live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF 'void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }'   # A6 :90 — live 1 — VERIFY-NOW-PASSED
```

**bkt6a-hunkretype lane slot:** deleg_9b2ebfa6 — LANDED at `1cc22a8` (P3-BK/T6A-HUNKRETYPE-1, docs/p3-bkt6a-hunkretype-1.md, 43 BK rows / 28 T6a rows). Cite `1cc22a8`, not IN-FLIGHT. Key T6a rows: A1–A6 needles :9/:52/:84/:89/:42/:90 all STANDS; substrates :106/:138 MOVED -2 (live :104/:136); trio :29-31/:414-415 MOVED +1/+3 (live :30-32/:417-418); P10 DRIFT NOTE (above); 2 STALE (authoring-time 13-M baseline rows — stale by dirt-errata, never chase). T6A-TYPES-NOT-CLEAN — seat-time re-grep (stop-8/P13) governs; neither BK nor T6a is stop-grade. **Re-grep duty line (wake-time): re-run every typed old-side needle string verbatim at typing HEAD, use the printed line — needle-not-line; do not trust line numbers.**

### 4b. GOAL line (paste-ready — dispatches T6a)

`Execute docs/p3-t6a-seat-brief-1.md (d2d7d36) VERBATIM at landing HEAD — brief = authority; SEAT 7, 1 ev / cap 2, HARD CAP 40 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t6a-consolidate-1.md (1553b51); bkt6a-hunkretype 1cc22a8 — substrates -2 (live :104/:136), trio +1/+3 (live :30-32/:417-418), P10 drift note, A1–A6 needles STANDS; T6a consumes ZERO canary ids — plumbing only (A1–A5 gx_dl.mk + A6 pump-gated wrapper at :90 + NEW include; title: NEVER; bringup.mk mirror-only; host/input/** ZERO edits; flag-0 ⇒ byte-identical l6_note vector; receipt must print flag-0 proof grep); hg3 Δ0 (zero CHECKs); driver 42 Δ0; menu 14/14 unchanged.`

---

## §5 — Errata rows (failed VERIFY-NOW rows + rotten-row discoveries — do NOT silently pass)

- **E-1 (T6a P10):** literal "expect EMPTY" row SUPERSEDED — live diff names `gx_logo_driver.cpp` via `aad13b8` (E2 comment-only insert, disclosed); no v7–v10 batch edit. Owner: `1cc22a8` §5 row 22 / §6 row 8. Duty STANDS; re-verify no v7–v10 commit edits either file.
- **E-2 (BK row-6):** `0.4964` ≥1 expectation SUPERSEDED by the 4-gate fingerprint set (a)–(d) per `4a4efc3` §1; `0.4964` count == 0 at live HEAD and MUST-NOT-FIRE. Owner: `4a4efc3` §1 + `1cc22a8` §1 (BK 20 driver spans +7 all re-typed at seat).
- **E-3 (T2 row-2):** t2-arm §1 row-2 loose fallback `git log --oneline -30 | grep -m1 -iE 'P3-RC-SEAT|R-C.*SEAT'` is STALE-NOW (returns non-R-c doc commit `c253a39`); grammar RE-TYPED anchored `'^P3-RC-RESEAT'` (t2-hunkretype M2; rc-t2-arm-refresh E-3b). Cite `8ced82e`; `4464d77` refresh rows E-1..E-3b historical.
- **E-4 (T3 gate):** ca63288 "T-d stays v7b-green-gated" grammar STALE; ee048ac TD-FOLD-2 SUPERSEDES — single HG3.282 block, 4 CHECKs, 64/63→68/67, anchor :441, needle==1 @:443, seat verify = `grep -c 'PRE-TYPED'` == 1.
- **E-5 (R-c row-3):** rc-arm row-2 tip-position gate + row-3 expect-2 rotten — anchored `git rev-list -1 --grep='^P3-A3FIX-E2' HEAD` → `aad13b8` (4a4efc3 S5); E2 receipt values: `grep -oE` match-count == 2 per value, not `grep -cE` lines == 2 (S4).
- **E-6 (R-c row-9):** trio-in-msg row-9 (rc-arm §1) is informational, not a hard gate — neither landed E1 nor E2 message carries trio shas (4a4efc3 S6); trio stability declared by receipt docs + trio doc rows, not the landing msg.
- **E-7 (untracked-set composition):** 4464d77-era "5 build dirs + live sibling doc" shape holds; file-set drifted (5 build dirs + scratch/ + live sibling docs in flight). Do not chase ghost dirt (4a4efc3 S9 NOTE).

---

## §6 — Counts + verdict

- **4 wake-cards** (R-c→T2, T2→T3, T3→BK, BK→T6a), each with self-contained verify block + paste-ready GOAL line.
- **§1 (R-c):** 21 rows — 16 VERIFY-NOW-PASSED + 5 EXPECTED-AT-LANDING (+1 informational HEAD-record row); **§2 (T2):** 11 rows — 7 VERIFY-NOW-PASSED + 4 EXPECTED-AT-LANDING (+1 informational); **§3 (T3):** 18 rows — 12 VERIFY-NOW-PASSED + 6 EXPECTED-AT-LANDING (+1 informational); **§4 (BK):** 18 rows — 14 VERIFY-NOW-PASSED + 4 EXPECTED-AT-LANDING (+1 informational).
- **VERIFY-NOW-PASSED totals:** 49 rows, each re-run at live HEAD 88edd5c same-turn. **EXPECTED-AT-LANDING:** 19 rows (all gated on the trigger landing — stated from owning arm card, never fabricated). **SUPERSEDES:** 7 errata rows (§5).
- **Verdict:** WAKE-CARDS-45-1-LANDS-READY-FOR-WAKE — all four triggers are post-E2 (a3-fix E1+E2 LANDED; R-c/T2/T3/BK/T6a NOT yet landed). The R-c wake is the immediate next step (a3-fix already satisfied at HEAD); T2/T3/BK/T6a are parked behind it in chain order. No PARTIAL rows — the doc itself is complete; the triggers are what are unlanded.
- **Drift watch:** HEAD 88edd5c at write step; re-resolve same-turn at commit step and record both. Submodule `8369a016f` held; checkout untouched; committed reads only.

*Claims==stat: docs/p3-wake-cards-45-1.md (1 file)*

---

**P3-SQ-FIRE-6 (2026-12-02) — §1a row 41 refresh (zero-build, append-only).** Re-verified at fire time (HEAD `51b8e58`, sibling lanes live mid-lane). Line 41's "live 8 — 5 build/ + scratch/ + sibling docs + this card" is stale on the sibling-docs + this-card composition. Live `??` = 6 lines (5 build/ dirs `build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/` + `scratch/`), no sibling docs untracked at fire time — `git status --porcelain` re-checked same-turn. Sibling lanes in-flight mid-lane (`docs/p3-t2-fixprep-1.md` staged — sibling, NEVER staged/touched by this lane). 3 M trio unchanged (R-c' payload, never read/staged/touched). Landed text never rewritten; successor stamp only.

---
**P3-L2-STAMP-2 (2026-12-02) — wake-cards-45-1 landing-errata stamp (append-only, zero-build, own-path explicit pathspec; trio committed b21b669, 0 M; submodule 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Stale lines :3/:178/:180 (HEAD 88edd5c drift watch — superseded) / :22 ("live 0" — now 1) / :28-31 (EXPECTED-AT-LANDING — now MET) / :107 (A88C5A36 expect 1, live 0 — now 2) / :118/:158 ("menu 14/14 post-R-c" — ERRATA; 19/19 LANDED-TRUTH).
Corrected: RC-RESEAT-2 `b21b669` LANDED (CA-11 hunk; 19/19 + run.sh rc=0) — trio COMMITTED (0 M); menu 19/19 LANDED-TRUTH; RB_CANARY_MAX 12 @:57; CHECK 9; spawn 13 lines/12 calls; A88C5A36FCE92E31 >=1 (2); driver 616L; preview.sh 342L. Self-healed: :40/:115/:143 dirt rows "live 0 — VERIFY-NOW-PASSED" — 0 M again after trio commit (b21b669); hg3 64 / g9_log 256 UNMOVED (T3 unlanded).
Re-check: `git status --porcelain -- host/ | grep -c '^ M'` -> 0; `git log -1 --format=%s | grep -c '^P3-RC-RESEAT'` -> 1; `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'` -> 2.
---

**P3-WAKECARDS-REFRESH-1 (2026-12-02) — dated refresh stamp (zero-build, append-only, own-path commit; trio never read as source/staged/touched; T2 seat live under host/bringup NEVER touched; in-flight sibling docs untouched).** Re-verified live at HEAD `51c812f` (P3-BKT6A-WAKEPREP-1). Landed text above never rewritten. Working tree at stamp: `docs/STATUS.md` M (in-flight sibling, unstaged, never touched) + 3 M host/bringup files (T2 seat live dirty-tree — NEVER read/staged/touched: bringup.mk, gen_ladder9_trial.py, include/ladder9_trial_prelude.h) + 6 untracked (5 build/ dirs `build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/` + `scratch/`); 0 staged A/M; wake-cards file itself clean (matches HEAD — sibling P3-L2-STAMP-2 block landed at d537331, preserved verbatim). Trio host/gx/ porcelain EMPTY (authoritative clean-trio proof); trio-capture pins untouched.

**(1) Cards SATISFIED / retired.**
- **R-c' card** (`docs/p3-rcprime-card-1.md`): DONE — `b21b669` P3-RC-RESEAT-2 (CA-11 hunk applied; plant binds glyph texture `g_font_rgba` after LIST-C; no want-table/anchor/engine/other-file touch): menu **19/19** (`== gx_menu R-a+R-b+R-c: 19/19 PASS ==`, CA-11 forked child rc=9, 0 MISMATCH, 24/24 exact readback, vtxdesc=3 dl_calls=3 verts=100 tris=50 verify_failures=0, page-fnv A88C5A36FCE92E31 PASS, driver rc=0) + run.sh rc=0 (15 EXIT=0 lines, 14 distinct legs, BRINGUP GREEN); trio COMMITTED (explicit pathspec: gx_menu_dl.h +149 / gx_menu_driver.cpp +179/−17 / preview.sh +9; 0 M). Card §1 rows "expect EXACTLY the 3 trio paths M" and "615 lines" are SUPERSEDED — host/gx/ porcelain now EMPTY; 616L.
- **Trio-dirt premises** (sheet §1a dirt rows, rcprime §1): SUPERSEDED — 3 M trio → 0 M at b21b669; sheet §1a row-41 shape note superseded.
- **T2 PARKED-until-Rc rows** (sheet §1 stop row 1, dispatch-pack-2 "T2 stays PARKED"): SUPERSEDED — dispatch-gate MET by b21b669 (19/19 PASS + verify_failures=0 + run.sh rc=0 — all three gate rows present verbatim in the landing message; `9c517b6`'s "verify_failures=0 ABSENT" disclose is WRONG vs the live message, disclosed here as the live truth). T2 dispatch GOAL (`1bade09`) is LIVE; T2 seat RUNNING (wake-confirmed). Sheet §1 GOAL line (carries pre-R-c meters) is NOT the wake dispatcher — the 1bade09 GOAL is.

**(2) Wake triggers now LIVE — one line per class.**
- **WAKE-Rc-LANDED (§1):** SATISFIED — R-c landed `b21b669`; §1's EXPECTED-AT-LANDING rows now MET (RB_CANARY_MAX 12 @:57 live; CHECK 9 live; spawn 13 lines/12 calls live; A88C5A36FCE92E31 2 live; menu 19/19 receipt-verified; driver 616L; preview.sh 342L).
- **WAKE-T2-LANDED (§2):** PENDING SEAT VERDICT — T2 seat in flight (host/bringup dirty tree, never touched); anchored `^P3-T2-SEAT-1` == 0 live; T2 wake-prep landed (`1bade09` + `dcf8300` + `9c517b6`). Predecessor grep: `git log --all --grep='^P3-T2-SEAT-1' --oneline | wc -l` (expect 1 at wake) + `git rev-list -1 --grep='^P3-T2-SEAT' HEAD` — NOTE: unanchored `^P3-T2-SEAT` ALSO matches `49c7d30` P3-T2-SEAT-**BRIEF**-1 (false-match hazard; use `^P3-T2-SEAT-1`).
- **WAKE-T3-LANDED (§3):** OPEN — parked behind T2; wake-prep landed (`docs/p3-t3-wakeprep-1.md`, `8bbe068`). Predecessor grep: `git log --format=%s | grep -m1 -E '^P3-T3-SEAT-1 '` (= `git log --all --grep='^P3-T3-SEAT-1' --oneline | wc -l`) — live 0.
- **WAKE-BK-LANDED (§4):** OPEN — parked behind T3; wake-prep landed (`docs/p3-bkt6a-wakeprep-1.md`, `51c812f` §1 BK). Predecessor grep: same `^P3-T3-SEAT-1` — live 0.
- **WAKE-T6A-LANDED:** OPEN — parked behind BK; wake-prep landed (`docs/p3-bkt6a-wakeprep-1.md`, `51c812f` §2 T6a); arm card `877ce8e`. Predecessor grep: `git log -1 --format=%s | grep -c 'P3-BRANDKNOB-LAND-1'` — live 0.
- **WAKE-T4-SYNTH-LANDED:** OPEN — parked behind T6a; wake-prep landed (`docs/p3-t4synth-wakeprep-1.md`, `e17e498`); arm card `69857c5`. Predecessor grep: `git log --all --grep='^P3-T6A-LAND-1' --oneline | wc -l` — live 0. P2 T2+T3 UNSATISFIED (in flight, wake flips); P4 BK/T6a UNSATISFIED; pointer gate NOT met (`593bc64` POINTER-ACTIVE / SEAT-READY: NO); era-art gate STANDS.
- **WAKE-T5-SYNTH-LANDED:** OPEN — parked behind T4; wake-prep landed (`docs/p3-t5-wakeprep-1.md`, `6865867`); arm card `08a9ab2`+`95d44b9`. Predecessor grep: `git log --format=%s | grep -m1 -E '^P3-T4-SYNTH-1 '` — live 0 (receipt absent; title surface 0s).

**(3) Corrections (all live-verified at `51c812f`).**
- Driver **616L** committed (`gx_menu_driver.cpp` 471→616, +145/−17; +1 CA-11 delta vs 615); RB_CANARY_MAX **12** @`:57` (was 8); CHECK naive **9** (was 8); spawn_canary **13 lines / 12 calls** (was 9/8); A88C5A36FCE92E31 **2** (was 0); logo driver **42 naive / 41 call-site UNMOVED** (1787 L); hg3 **64 label / 63 truth UNMOVED** (T3 unlanded); `g9_log[256]` @`:28` UNMOVED (T3-unlanded marker).
- **Menu 19/19** LANDED-TRUTH (receipt `b21b669`; 13 pre-R-c + 4 spawns + 1 chrome CHECK; NOT 14/14 pre-R-c E2-world; NOT 17/19 stop-datum `0d27f31`; NOT 18/19 stop-datum `579217b`). **preview.sh 342L** (333→342, +9 hunk intact).
- **Gitlink `8369a016f` HELD** (ls-tree same-turn); **waiver `93f0e5fa` HELD** (cut -c1-8 same-turn); trio-capture pins `:161-163` (c5dbc75d/d5ede9bb/0da56e92) untouched by b21b669.
- **Pin-bump DEFERRED to seat-clear** — 432-delta census (`docs/p3-432-delta-1.md`, `6be7983` + `9de948a` stamp) recommendation: **bump-with-433-wait** — do NOT bump now; do NOT bump to cd35f36fff as a fixed target; single bump at seat-clear straight to then-current tip; #432/#433 both OPEN/CONFLICTING; bump-now vs bump-with-433-wait is decided by the 432-delta census AT seat-clear, never before; SOP law: never concurrent with the seat lane.
- **b21b669 gate rows** — all three present verbatim in the landing message (19/19 PASS, verify_failures=0, run.sh rc=0) — corrects the `9c517b6` disclose; the seat must re-grep the landing commit's own files if in doubt (never the seat).

**(4) Standing wake classes still open (one line each).**
- T2 seat: RUNNING — dispatch-gate MET; `^P3-T2-SEAT-1` == 0; pending seat verdict.
- T3 wake: OPEN — parked behind T2 (`8bbe068` wake-prep landed).
- BK wake: OPEN — parked behind T3 (`51c812f` wake-prep landed).
- T6a wake: OPEN — parked behind BK (`51c812f` wake-prep landed).
- T4-synth wake: OPEN — parked behind T6a (`e17e498` wake-prep landed); P2 UNSATISFIED / P4 UNSATISFIED / pointer gate NOT met.
- T5-synth wake: OPEN — parked behind T4 (`6865867` wake-prep landed); trigger == 0; pointer gate unmet; bytes gate OPEN (Title_eng 0/12 owner blocker).
- R-c' retired (DONE at b21b669); trio-dirt premises retired; T2 PARKED-until-Rc rows retired.

Landed text never rewritten; append-only. No seats dispatched by this lane. Identity: Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-wake-cards-45-1.md (1 file).
---
## WAKE-CARDS-REFRESH-2 (2026-12-02, easy-tier mechanical stamp; verified at HEAD e6ee12a)
1. Fleet RE-TIERED per Scott: 12 subs — easy 6x Qwen3.6-35B-A3B-oQ4e-mtp:coder (4 m5u + 2 m3u, command-list lanes only) | medium 4x Inkling-2-Mini (m5u) | hard 2x ThinkingCap-Qwen3.8-Flash-Next-oQ4e-mtp:think-1m (m3u, adjudication/audit). keep-N watchdog CAP now 12.
2. T3 card state: seat STOPPED mid-hunks (1057347 stop-datum; 6 host/ files dirty as PAYLOAD — H1-H10+R1-R3 typed UNVERIFIED); WAKE = RESUME payload (finish T-d per td-presheet PRE-TYPED + battery + ONE P3-T3-SEAT-1 commit), NOT fresh dispatch.
3. T2 LANDED 305c9e4; audit T2-CLAIMS-VERIFIED 92546f0; supply-status-3 4e655b6: A1 = file-drop-only gate now.
4. Pin-bump posture: BUMP-HOLDS-STILL (openset-3 0eeaa9d); bump-with-433-wait stands.

## WAKE-CARDS-REFRESH-3 (2026-12-02, easy-tier mechanical stamp; verified at HEAD 9c958ee)
1. **§2 T3 WAKE — trigger MET + T3 LANDED** `eb8affe` (P3-T3-SEAT-1). Live at HEAD `9c958ee`: `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('` -> **68** label / `grep -vc '^[[:space:]]*#'` -> **67** truth (68/67 label/truth ✓); `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log\[512\]'` -> **1** / `g9_log[256]` -> **0** (ramp 256->512, seam :28 ✓); PRE-TYPED needle == 1. Seat payload = **3 intake retypes + 1 window-math arbitration**, quoted verbatim from the `eb8affe` landing msg (never re-derived): (a) carrier names pad_28/pad_30 over sheet paraphrase (prelude SEAT CORRECTION wins); (b) SUSPEND_UPDATE qualified TObject:: (H3 landed it in-struct); (c) TParticleCtrl given era-true public TObject base (era TParticleCtrl.h:18) so the VERBATIM S16 ctor-slice upcast is legal; (d) window-math arbitration: 282a note-vector tail-anchored (live run refuted the log_c+9 equality — the block's own preamble fires 19 notes before the ctor vector; 282c/282d independently prove the 9-note ctor law on a quiet window; gate meter untouched). hg3 Δ0-vs-earlier today (64/63->68/67); g9_log 256->512 = T3's own H6 flip.
2. **Next chain leg = BK wake — PARKED, NOT dispatched** (this lane stamps state only). Wake-prep `51c812f` (P3-BKT6A-WAKEPREP-1) already landed; BK trigger = T3 landing, now MET at `eb8affe` (`git log --format=%s | grep -m1 -E '^P3-T3-SEAT-1 '` -> `eb8affe`, was 0 at REFRESH-2). BK seat NOT fired by this lane — dispatch belongs to the integrator/BK-seat lane.
3. **Fleet RE-TIERED per Scott 2026-12-02** — 18 subs: **EASY 8x** Ornith-1.5-35B-A3B-oQ4e-mtp@m3u | **MEDIUM 8x** Inkling-2-Mini-oQ4e-mtp@m5u | **HARD 2x** ThinkingCap-Qwen3.8-Flash-Next-oQ4e-mtp:think-xhigh@m3u.
4. **Pin-bump posture:** #432 AND #433 both **MERGED** upstream (zeroz41/pso-decomp) today — 432 @ 2026-12-02T19:40:26Z, 433 @ 2026-12-02T23:25:38Z (`gh pr view` same-turn). 433-wait condition **MET**. Census verdict rides `docs/p3-pinbump-433-census-1.md` — **ABSENT at HEAD** (`git ls-tree HEAD docs/p3-pinbump-433-census-1.md` -> empty) -> **PENDING-H1** (verdict to be written at seat-clear / when census lands).

Landed text never rewritten; append-only. No seats dispatched by this lane. ZERO-BUILD — committed reads only (`git show HEAD:` / `git log` / `git ls-tree` / `gh pr view` read-only); working tree never read as source; trio host/bringup files (T3 seat payload, `eb8affe`) never read/staged/touched; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn; no -A/amend/push/kanban; disc paths never printed; local_assets path-class only; Scott Lowry identity.

**Claims==stat: docs/p3-wake-cards-45-1.md (1 file)**

---
## WAKE-CARDS FLEET-ROW CORRECTION (2026-12-02, integrator, HEAD 5383f82)
REFRESH-3 row 1 MEDIUM count is stale-by-dispatch: the brief was inked before Scott's mid-wave order. Standing tier NOW: EASY 8x Ornith-1.5-35B-A3B-oQ4e-mtp@m3u | MEDIUM 4x Inkling-2-Mini-oQ4e-mtp@m5u | HARD 2x ThinkingCap-Qwen3.8-Flash-Next-oQ4e-mtp:think-xhigh@m3u. Fleet total 14. Easy 8 and hard 2 rows unchanged; keep-N watchdog cap tracks these numbers.

---
INTEGRATOR ERRATUM (20261203, M18 wake-errata landed): live-state VALUES on the expect/live command lines re-normed to HEAD `7ec89f7` (gitlink `1c467e8cf6…` via REANCHOR-4; waiver `b98aea33` re-stamped with proof at db9171c). Fixed-point historical stamps (banner write-step HEAD, landing-stamp text, drift-watch 'same-turn' lines, footer) left verbatim — they recorded truth at their timestamps; read them as history. Wake-card dispatch law unchanged: re-resolve all live values at your own step.
