# P3-BKT6A-WAKEPREP-1 — BK + T6a wake-fire prep (ZERO-BUILD; bake the two back-half rungs' dispatches so their wakes are pure typing)

**Write-step HEAD:** `93193da` (re-resolved same-turn at write; commit-step re-resolved same-turn at commit). Branch `main`. ZERO-BUILD — no make/ninja/run.sh/preview/binary, no `build/` writes; committed reads only (`git show HEAD:` / `git ls-tree` / `git grep HEAD` / `git log` / `git status --porcelain`); working tree NEVER read as source; sibling-owned trio files NEVER read/staged/touched (at intake: 0 M live); in-flight sibling docs (incl. untracked `docs/p3-t3-wakeprep-1.md`, `docs/p3-432-delta-1.md`) untouched; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class names only; Scott Lowry identity (Scott Lowry <Scott@ScottLowry.net>).

**Scope:** take the two back-half arm cards (`docs/p3-bkt6a-arm-1.md`, `ca78ba8` + e7c9431 skip-note) and bake the post-RC-RESEAT-2 truth (`b21b669`, re-verified live at `93193da` — docs-only sibling commits `9c517b6`/`2a3b530`/`93193da` since `b21b669`, `host/` committed-tree delta EMPTY in that band) into paste-ready BK + T6a dispatch GOAL paragraphs + VERIFY-NOW blocks + CONDITIONAL branches + abort rows + minute-gates, so the [WAKE-T3-LANDED] and [WAKE-BK-LANDED] wakes are pure typing. **BK trigger = T3 landing (`^P3-T3-SEAT-1`); T6a trigger = BK landing (`^P3-BRANDKNOB-LAND-1`). Both triggers UNLANDED at write-step HEAD — both rungs stay PARKED.**

**Format precedent:** `docs/p3-t2-wakeprep-1.md` (`1bade09`) · `docs/p3-t3-wakeprep-1.md` (UNTRACKED in-flight sibling, read read-only per task directive — subject grep `^P3-T3-WAKEPREP` == 0 at write-step HEAD; NOT landed; never staged/touched).

**Base authority:** BK — `docs/p3-bk-seat-brief-1.md` (`6e2c02d`, brief = authority) · `docs/p3-bk-consolidate-1.md` (`cca138c`) · `docs/p3-brandknob-intake-1.md` (`2897ed4` — verdict GO) · `docs/p3-brand-knob-1.md` (`f3fc36a` + ADDENDUM `5825c2b` — sole hunk authority) · `docs/p3-bkt6a-hunkretype-1.md` (`1cc22a8` — 20 driver spans +7, needle-not-line) · `docs/p3-postland-anchor-1.md` (`bf7151f` — shift table, authoritative re-landing of `7b8f2cc`) · `docs/p3-meter-ledger-1.md` ERRATA-7 BK row · `docs/p3-dispatch-pack-2.md` (`ff6eb65` refresh stamp). T6a — `docs/p3-t6a-seat-brief-1.md` (`d2d7d36`, brief = authority) · `docs/p3-t6a-consolidate-1.md` (`1553b51`) · `docs/p3-t6a-intake-1.md` (`69aa327`) · `docs/p3-bkt6a-hunkretype-1.md` (`1cc22a8`) · `docs/p3-meter-ledger-1.md` ERRATA-7 T6a row.

**Critical disclosures (read first):**

1. **T3 wake-prep NOT landed.** `docs/p3-t3-wakeprep-1.md` is UNTRACKED (in-flight sibling); subject grep `^P3-T3-WAKEPREP` == 0 at write-step HEAD. It was read read-only as a format precedent per the task directive and is never staged or touched. Its baked values (T3 1 event / cap 2, HARD CAP 50 min; hg3 68/67; g9_log 512; T2-unlanded marker) are cited as a cross-check, not as authority for this lane's BK/T6a rows.
2. **T2 seat is RUNNING** (anchored `^P3-T2-SEAT-1` == 0 — not landed). T3 unlanded (`^P3-T3-SEAT-1` == 0). BK unlanded (`^P3-BRANDKNOB-LAND-1` == 0). T6a unlanded. The chain ahead of BK is T3; the chain ahead of T6a is BK. Both rungs are parked; this doc arms them.
3. **Task-brief cap phrase does NOT match BK authority.** The task-brief "4-build/50-min caps" is T2's grammar (typ 2 / cap 4, HARD CAP 50 min) and is NOT the BK seat brief's authority: BK is **1 build event / cap 2, HARD CAP 40 min seat wall-clock** (brief §8 + wake-card `b4f8aed` §3 + dispatch pack Lane 3 — all three agree). Baked per brief authority. T6a is the same grammar class (1 ev / cap 2, HARD CAP 40 min — brief §8). T3's 50-min cap is T3-specific (per T3 wakeprep §6: "NOT 4; the typ2/cap4 grammar is T2's").
4. **Task-brief HEAD anchor `b21b669` is stale-by-landing.** HEAD is `93193da` at write-step (docs-only sibling commits `9c517b6` P3-T2-CHAIN-1, `2a3b530` P3-T5ARM-REAUDIT-1, `93193da` P3-T4B-REAUDIT-1 since `b21b669`; `host/` committed-tree delta EMPTY — verified same-turn via `git diff --stat b21b669..93193da -- host/`). Every value in this doc re-verified live at `93193da`.
5. **Task-brief "cards were authored pre-R-c' with 8/9/9-8/0 rows" — those expectations flip now.** Card §1f/§2f prior-state rows (RB_CANARY_MAX 8 @`:57` / menu CHECK file-grep 8 / spawn 9 lines / 8 calls / A88C5A36 == 0 / driver 471 lines / menu 14-era) are STALE-BY-LANDING. Post-R-c' truth (live at `93193da`): **RB_CANARY_MAX 12 @`:57` / menu naive CHECK 9 / call-site 8 / spawn 13 lines / 12 calls (ids 1–12; ids 9–12 = CA-R1..4) / A88C5A36FCE92E31 == 2 / driver 616 lines** (postland-anchor table says 615 — +1 = the CA-11 hunk inside `b21b669`, disclosed in `eecbe33`). These are the baked values.

---

## §1 — BK (SEAT 6; trigger = T3 landing)

**Role:** Build seat holder — 1 event / cap 2, HARD CAP 40 min seat wall-clock, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per `docs/p3-bk-consolidate-1.md` (`cca138c`); intake GO `2897ed4`; sheet `f3fc36a` + ADDENDUM `5825c2b`. Owning briefs/sheets by path (never duplicate hunks): `docs/p3-bk-seat-brief-1.md` (`6e2c02d` — authority) · `docs/p3-bk-consolidate-1.md` (`cca138c`) · `docs/p3-brandknob-intake-1.md` (`2897ed4`) · `docs/p3-brand-knob-1.md` (`f3fc36a` + `5825c2b`) · `docs/p3-bkt6a-hunkretype-1.md` (`1cc22a8` — 20 driver spans +7 re-typed at seat, BK-TYPES-NOT-CLEAN) · `docs/p3-wake-cards-45-1.md` §3 (`b4f8aed`).

### 1a. Re-verification of every baked value at write-step HEAD `93193da` (post-R-c' truth, committed reads)

| # | baked value | live @`93193da` | verdict |
|---|---|---|---|
| 1 | RB_CANARY_MAX **12 @`:57`** (post-R-c'; card §1f said 8) | `#define RB_CANARY_MAX 12` @`:57` | **PASS** (post-R-c' flip, verified live) |
| 2 | menu CHECK file-grep **9** (naive) / **8** (call-site) (card §1f said 8) | 9 naive / 8 call-site | **PASS** (post-R-c' flip) |
| 3 | spawn_canary **13 lines / 12 calls** (ids 1–12; ids 9–12 = CA-R1..4) (card §1f said 9/8) | 13 lines (`grep -c 'spawn_canary('`) / 12 calls (`grep -oE 'spawn_canary\([0-9]' \| wc -l`) | **PASS** (post-R-c' flip) |
| 4 | A88C5A36FCE92E31 **≥1** (card §1f said 0) | 2 (`#define` @`:77` + CHECK @`:592`) | **PASS** (post-R-c' flip) |
| 5 | driver (gx_menu_driver.cpp) **616 lines** (card/pack said 615 — CA-11 plant +1) | `wc -l` = 616 | **PASS** (postland-anchor table 615 SUPERSEDED by CA-11 +1; `eecbe33` disclosure) |
| 6 | logo driver **42 naive / 41 call-site UNMOVED** (stop-7) | 42 / 41 — live committed | **PASS** (Δ0) |
| 7 | hg3 **64 label / 63 truth** (T3-unlanded marker; wake expectation 68/67) | 64 label / 63 truth (`CHECK(`==64, `#define` at `:28`) | **PASS** (T3 unlanded — trigger unmet) |
| 8 | g9_log cap **256** (`g9_log[256]` @`hg3_trial_seam.cpp:28`, `g9_log[512]` == 0) (wake expectation 512) | 1 / 0 | **PASS** (T3 unlanded — trigger unmet) |
| 9 | fingerprint gate (a) — block present | `midpoint (TI 0.2763` count==1 | **PASS** |
| 10 | fingerprint gate (b) — teeth-loss | `0.4821` count==1 | **PASS** |
| 11 | fingerprint gate (c) — E2 msg `grep -oE` 2+2 | `0.2625` ×2 + `0.6851` ×2 (`git log -1 --format=%B aad13b8`) | **PASS** |
| 12 | fingerprint gate (d) — owner-verified-midpoint present | `owner-verified board tile-pair midpoint` count==1 | **PASS** |
| 13 | `0.4964` == **0** — MUST-NOT-FIRE (4a4efc3 §1; do NOT STOP-branch on it) | 0 | **PASS** |
| 14 | int k == **3** @`:1194`/`:1227`/`:1429` (postland table 2b rows 1–3, UNAFFECTED; never-edit :1429) | 3 — `grep -n 'int k = 8 + seq_tiles[i][4];'` prints 1194/1227/1429 | **PASS** |
| 15 | GX_LOGO_BRAND == **0** (pre-land marker; ≥1 ⇒ BK already landed ⇒ §4 row 1b-iii) | 0 (`grep -c 'GX_LOGO_BRAND'` preview.sh) | **PASS** (BK unlanded — trigger unmet) |
| 16 | preview.sh `:54-55` first-lander alternation (no title-*) | `case "$SUBJECT" in window|dl|menu|logo|logo-genuine|frames-genuine) ;; *)` == 1 @`:54` | **PASS** |
| 17 | trio doc rows `:161-163` | `c5dbc75d|d5ede9bb|0da56e92` grep == 4 | **PASS** (byte-exact :161-163) |
| 18 | waiver `93f0e5fa` (`cut -c1-8`) | 93f0e5fa | **PASS** |
| 19 | gitlink `8369a016f…` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | **PASS** |
| 20 | driver CHECK == 42 (stop-7 witness-stack break ⇒ STOP) | 42 (see row 6) | **PASS** |
| 21 | dirt | 0 M live; untracked = 5 build/ dirs + scratch/ + 2 in-flight sibling docs (`docs/p3-t3-wakeprep-1.md`, `docs/p3-432-delta-1.md`) — shape only | **PASS** |
| 22 | anchored `^P3-T3-SEAT-1` | 0 | **UNADJUDICATED** — trigger unlanded (T3 PARKED behind T2; T2 seat RUNNING). Settle-grep: `git log --format=%s | grep -c '^P3-T3-SEAT-1 '` (expect >=1 at T3 landing; also `git rev-list -1 --grep='^P3-T3-SEAT-1 ' HEAD`) |
| 23 | a3-fix E2 deviation | 0.2625 ×2 / 0.6851 ×2, deviation **0.000** vs TI 0.2625 / CANARY 0.6851 (≤0.005 gate) | **PASS** |
| 24 | `git diff --stat b21b669..93193da -- host/` | EMPTY (docs-only drift band) | **PASS** |

**Per-row totals:** PASS 23 · UNADJUDICATED 1 (row 22 — T3 trigger unlanded; settle-grep in row) · 0 STALE-BY-LANDING (card §1f rows 1/2/3/4/5 are the post-R-c' flips, all PASS) · 0 DISCLOSED (all drift bands disclosed in §3).

### 1b. VERIFY-NOW block (paste at wake — expect T3 landed; every row must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                              # <L> — record in wake receipt
# anchored predecessor gate (tip-position-agnostic; 0 => §1c row 1):
git log --format=%s | grep -c '^P3-T3-SEAT-1 '                                    # expect >=1 (P3-T3-SEAT-1 grammar, t3 brief §8 skeleton); 0 => §1c row 1
git rev-list -1 --grep='^P3-T3-SEAT-1 ' HEAD                                      # expect a sha — T3's landing commit (record)
# T3 content gates (EV-4-class marker — T3's flip):
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect cap 512 (T3's flip); 256 => T3-unlanded => §1c row 1
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('                # expect 68 label (67 truth); 64 => T3-unlanded => §1c row 1
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # expect 67 truth
# post-R-c' meter proofs (Δ0 — BK adds zero menu legs/CHECKs at wake; must hold):
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'                       # expect #define RB_CANARY_MAX 12
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('                   # expect 9
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'spawn_canary('            # expect 13 lines
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -oE 'spawn_canary\([0-9]' | wc -l   # expect 12 calls
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'        # expect >=1
git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l                             # expect 616
# logo driver + fingerprint gates (a)-(d) — stop-7 witness-stack + 4-gate fingerprint law:
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('                  # expect 42 UNMOVED (≠42 => §1c row 4)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('             # expect 41 call-site
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'midpoint (TI 0.2763'    # gate a — expect 1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4821'                  # gate b — expect 1
git log -1 --format=%B aad13b8 | grep -oE '0\.2625|0\.6851' | sort | uniq -c   # gate c — expect 2 each (grep -oE not -c)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'owner-verified board tile-pair midpoint'   # gate d — expect 1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4964'                  # expect 0 — MUST-NOT-FIRE (4a4efc3 §1; do NOT STOP-branch on it)
# int k anchors (postland-anchor 2b rows 1-3 — needle-not-line, all UNAFFECTED):
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF 'int k = 8 + seq_tiles[i][4];'   # expect 3 (H2 :1194 / H3 :1227 / :1429 S2-internal — never edit :1429)
# GX_LOGO_BRAND intake marker (pre-land; >=1 => BK already landed => §1c row 2):
git show HEAD:host/gx/preview/preview.sh | grep -c 'GX_LOGO_BRAND'              # expect 0 (pre-land; >=1 => BK already landed => §1c row 2)
git show HEAD:host/gx/preview/preview.sh | sed -n '54,55p'                      # expect first-lander alternation window|dl|menu|logo|logo-genuine|frames-genuine (no title-*)
# trio rows + pin + waiver + dirt (BK intake state, MUST-NOT drift):
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'     # expect 4 (trio byte-exact :161-163)
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                     # expect 93f0e5fa (v8 landed; any other => §1c row 5)
git ls-tree HEAD external/pso-decomp                                            # expect 8369a016f… (MUST-NOT move; any other => §1c row 6)
git status --porcelain | grep -c '^ M'                                          # expect 0 (trio committed; 0 M at intake; untracked shape = 5 build/ dirs + scratch/ + in-flight sibling docs)
```

**Deviation rule:** T3 landing is the trigger and the ONLY row that must match; the BK intake state (post-R-c' meters 12/9/13-12/2/616, driver 42/41, fingerprint (a)-(d), int k 3, GX_LOGO_BRAND 0, alternation, trio 4, waiver 93f0e5fa, gitlink 8369a016f, 0 M) must be UNCHANGED by T3 (Δ0 law) — any drift here is a collision signal, not a meter move.

### 1c. CONDITIONAL branches (keyed to predecessor state)

### 1c-i — T3 landed (anchored subject grep == >=1 AND g9_log cap 512 AND hg3 68/67 AND RB_CANARY_MAX 12 AND fingerprint (a)-(d) PASS AND A88C5A36 >=1 AND driver 42)
→ Dispatch BK GOAL (§1e) verbatim. T3 landed means T2 also landed (chain order row 4 → 5 → 6). Needle-not-line re-grep duty (stop-8): a3-fix E2 comment-only diff at `gx_logo_driver.cpp:919` ⇒ every H2–H7 needle is BELOW :919 — re-grep every intake-§1 needle string verbatim at typing HEAD, use printed lines; strings stay unique. Dispatch does NOT run the §7 capture recipe (owner/eyeball loop); st/adx fnvs `0xD3018C25BA766BD6` / `0x00AA24B290CB3926` are capture-confirmation, NOT gates.

### 1c-ii — T3 stopped / unlanded (anchored subject grep == 0 OR g9_log 256 OR hg3 ≠ 68/67 OR RB_CANARY_MAX ≠ 12)
→ BK stays PARKED. Do NOT dispatch. Route per consolidate §1 branch B (no PUSH; re-dispatch per wake-pack header grammar). Check which upstream row is actually missing — rows 1–5 hard-order law (v8+v9+v10 batch → R-c → T2 → T3 → BK); P2 FAIL (batch unlanded) ⇒ queue STOP, wait for rows 1–4. Re-arm this card at T3 landing. Never retype BK blind from era-peek.

### 1c-iii — BK already landed (GX_LOGO_BRAND >= 1 at wake — §1b row)
→ STOP-escalate, never double-dispatch. Report to Scott with the datum (HEAD <L>, GX_LOGO_BRAND count, the landing commit). Never paper over a double-land.

### 1c-iv — Both moved the gitlink (repo pin `git ls-tree HEAD external/pso-decomp` != 8369a016f AND/OR submodule checkout `git submodule status` != detached 8369a016f)
→ STOP-census, never dispatch. Pin is HELD for #432 land-or-die — do NOT bump. Escalate to Scott with the full datum (HEAD <L>, pin values, both branches). Era-pin move at seat = STOP. Do not touch the submodule checkout.

### 1c-v — HARD-HALT (two consecutive wake-verify attempts fail — e.g. row-level stop at T3 landing AND at the re-check before dispatch)
→ Chain hard-halts — NO further T2/T3/BK/T6a dispatches; escalate to Scott with the full datum (HEAD <L>, rows failed, predecessor state); do NOT retry the chain blind.

### 1d. Abort rows (any mismatch => do NOT dispatch)

1. **T3 unlanded/stopped** (§1b rows 2–5 fail: anchored subject grep == 0 / g9_log 256 / hg3 ≠ 68/67 / RB_CANARY_MAX ≠ 12) ⇒ BK stays PARKED; route per consolidate §1 branch B; re-arm this card at T3 landing.
2. **BK already landed** (§1b `GX_LOGO_BRAND` >= 1) ⇒ STOP-escalate, never double-dispatch.
3. **a3-fix E2 deviation > 0.005** (actuals vs TI 0.2625 / CANARY 0.6851 — live E2 msg: 0.2625 ×2 / 0.6851 ×2, deviation 0.000) ⇒ NO DISPATCH: escalate per `5913b8b` §1 branch B — never seat atop a deviated baseline.
4. **Driver CHECK ≠ 42** (stop-7 witness-stack break) ⇒ STOP-with-datum to ledger, never type around; also `0.4964` == 0 is expected (gates (a)-(d), not 0.4964) — NOT a stop.
5. **Moved undeclared pin** (trio sha/size, L9 fnv, supply golden, gitlink, waiver differ from §1 values without explicit declaration in the T3 landing msg) ⇒ STOP-census per `dd560ff` §2/§4 stop-12: escalate to Scott, never retype/absorb.
6. **T4-first preview.sh branch** (`title-synth|title-genuine` in :54-55) ⇒ re-anchor by needle quote, splice BRAND validation after the LIVE case line (t45 §1 / t45b stop-5); neither grammar ⇒ third-party edit ⇒ STOP.
7. **HARD-HALT — consecutive stops**: two consecutive wake-verify attempts fail ⇒ chain hard-halts — NO further T2/T3/BK/T6a dispatches; escalate to Scott with the full datum (HEAD <L>, rows failed, predecessor state); do NOT retry the chain blind.

### 1e. Minute-gates (wake-card law + seat brief §8; brief = authority)

| Gate | Wall-clock | Action |
|---|---|---|
| Verify-block paste | 0:00–0:05 | Every row green or STOP — no dispatch on partial green |
| GOAL dispatch | ~0:05 | Paste §1g GOAL line verbatim (≤5 min from wake) |
| Battery checkpoint | ~0:25 | fixture/genuine 13/13 · 13/13 in progress (not necessarily green); if the seat has not entered the battery by 25 min, or hg3 has not moved past 64/63 by 25 min, escalate to PARTIAL with NOT-seat-ready rows named |
| HARD CAP (seat) | 0:40 | Commit PARTIAL with explicit NOT-seat-ready rows — never force-land; never exceed the seat wall-clock |

**Seat budget:** 1 build event / cap 2 (brief §1 + morning-pack §8 row 6 — NOT 4; the typ2/cap4 grammar is T2's). Events = driver recompile + full meter pass (preview.sh is shell — same event for atomicity, itself zero-build). HARD CAP 40 min seat wall-clock. The wake-card's own 30-min HARD CAP governs the wake itself (wake-cards-45-1 §header law); the seat's 40-min cap governs the seat event.

### 1f. Dispatch GOAL (paste-ready — dispatches BK; brief = authority; cite, never duplicate hunks)

> Execute docs/p3-bk-seat-brief-1.md (6e2c02d — re-resolve at wake: `git log --oneline -1 -- docs/p3-bk-seat-brief-1.md`) VERBATIM at landing HEAD — brief = authority; SEAT 6, 1 event / cap 2, HARD CAP 40 min seat wall-clock, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-bk-consolidate-1.md (cca138c — re-resolve at wake: `git log --oneline -1 -- docs/p3-bk-consolidate-1.md`); intake GO 2897ed4; sheet f3fc36a + 5825c2b; 0.4964 MUST-NOT-FIRE — 4-gate fingerprint set (a)-(d) per docs/p3-rc-hunkretype-1.md (4a4efc3); bkt6a-hunkretype 1cc22a8 — 20 driver spans +7 (all re-typed at seat, not at ink; BK-TYPES-NOT-CLEAN — neither stop-grade); T3-first ordering (rows 1-5); stop-8 :919 re-grep duty (every intake-§1 needle re-grepped verbatim at typing HEAD, needle-not-line); no §7 capture recipe at seat (st/adx fnvs 0xD3018C25BA766BD6 / 0x00AA24B290CB3926 are capture-confirmation, NOT gates). FAIL-CLOSED clause (verbatim): genuine/menu suite legs run ONLY through host/gx/preview/preview.sh subjects, which export the gitignored local_assets env (GX_MENU_FON etc.); direct binary launches fail CLOSED by design — a missing-asset failure is NOT a code regression, rerun via the subject, never stop the seat on it. Zero-build lineage: this dispatch is paper-armed; the seat is build-gated — no seat dispatch on partial green. Hard cap 40 min; minute-gates: verify-block 0:00–0:05 (every row green or STOP) · GOAL dispatch ~0:05 (paste ≤5 min from wake) · battery checkpoint ~0:25 (fixture/genuine 13/13 · 13/13 in progress — if the seat has not entered the battery by 25 min, or hg3 has not moved past 64/63 by 25 min, escalate to PARTIAL with NOT-seat-ready rows named) · HARD CAP 0:40 (commit PARTIAL with explicit NOT-seat-ready rows — never force-land, never exceed the seat wall-clock). Post-R-c' meter values (baked per meter-ledger ERRATA-7): driver 42 UNMOVED · fixture/genuine 13/13 · 13/13 · frames 24/24 · frames+exit 37/37 (non-sega: 37/37 + 7 SKIPPED lines) · settled 25/25 ALL brands · menu 19/19 · hg3 68/67 · RB_CANARY_MAX 12 · A88C5A36FCE92E31 >=1 · run.sh rc=0 + 14 legs (printed 15) · waiver 93f0e5fa · gitlink 8369a016f. Read first (in order): docs/p3-bkt6a-arm-1.md (ca78ba8 §1) · docs/p3-bk-seat-brief-1.md (6e2c02d — authority) · docs/p3-bk-consolidate-1.md (cca138c) · docs/p3-brandknob-intake-1.md (2897ed4) · docs/p3-brand-knob-1.md (f3fc36a + 5825c2b) · docs/p3-bkt6a-hunkretype-1.md (1cc22a8 — 20 driver spans +7 re-typed at seat) · docs/p3-wake-cards-45-1.md §3 (b4f8aed) · docs/p3-meter-ledger-1.md ERRATA-7 (post-R-c' values).

**Pre-typed correction rows (linkguard/bkt6a-hunkretype — cite-only, never re-typed here):** 0.4964 RETYPED → gates (a)-(d) (4a4efc3 §1 + 1cc22a8 §3.1) · 20 driver spans +7 post-E2 (H2 :1194 / H3 :1227 / S2-internal :1429 / S1 :1330-1388 / S2 :1425-1496 / S3 :1499-1544 / U1 :1546-1587 / U2 :1589-1612 / U3 :1614-1635 / restore :1611-1612 / H6 :1718 / H7 :1769 / H7 printf :1771-1773 / H4 :1319-1320 / H4 :1326 / H4 :1703-1704 / H4 :1710 / L7-P4 :989 / H2 :1208 / H4 :1326 — all +7 post-E2) · int k needle set :1194/:1227/:1429 (never-edit :1429) · RB_CANARY_MAX 12 post-R-c' (12 @:57; 8 = stale pre-R-c' baseline) · menu 19/19 post-R-c' (14/14 pre-R-c-era = ERRATA).

### 1g. Prior state (verified same-turn at write-step HEAD `93193da`)

- **BK UNLANDED**: `GX_LOGO_BRAND` == **0**; preview.sh `:54-55` first-lander alternation (no title-*); int k == 3 @`:1194/:1227/:1429` (postland table 2b rows 1–3 UNAFFECTED).
- **T3 UNLANDED**: hg3 **64 label / 63 truth**; g9_log cap **256** (`g9_log[256]` @`:28`, `g9_log[512]` == 0); anchored `^P3-T3-SEAT-1` == 0; T-d PRE-TYPED marker == 1 (`grep -c 'PRE-TYPED'` == 1 — seat-verify command, T3 owns).
- **T2 RUNNING** (`^P3-T2-SEAT-1` == 0): T3 stays PARKED behind T2; BK stays PARKED behind T3.
- **R-c' LANDED** (`b21b669`): menu 19/19 (CA-11 hunk, plant binds glyph texture after LIST-C), RB_CANARY_MAX 12 @`:57`, CHECK 9 naive / 8 call-site, spawn 13 lines / 12 calls, A88C5A36FCE92E31 == 2, driver 616 lines committed.
- **a3-fix E1+E2 LANDED**: driver 42/41 UNMOVED (E2 comment-only insert :919, 1780→1787); fingerprint (a)-(d) PASS (midpt 1 / 0.4821 1 / E2 msg 0.2625×2 + 0.6851×2 / owner-verified-midpoint 1); `0.4964` == 0 (stale — MUST-NOT-FIRE); driver CHECK 42/41.
- **Post-R-c' dirt**: 0 M; untracked = 5 build/ dirs (`build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/`) + `scratch/` + 2 in-flight sibling docs (`docs/p3-t3-wakeprep-1.md`, `docs/p3-432-delta-1.md`) — shape only, never chase ghost dirt.
- **Drift band**: `b21b669..93193da` = docs-only sibling commits (`9c517b6` P3-T2-CHAIN-1, `2a3b530` P3-T5ARM-REAUDIT-1, `93193da` P3-T4B-REAUDIT-1); `host/` committed-tree delta EMPTY (`git diff --stat b21b669..93193da -- host/` == EMPTY).
- **e7c9431 skip-note** (in-flight `docs/p3-bkt6a-arm-1.md`): queued dirt-shape stamp NOT fired — self-healed at HEAD `b692adf` (live `??` == 6 == card expectation; 7th `??` committed at `0801757`). No stamp fired; BK/T6a remain PARKED (triggers unlanded). This doc re-bakes the same dirt-shape row at `93193da`: live `??` == 8 (5 build/ dirs + scratch/ + 2 in-flight sibling docs) — 2 NEW in-flight sibling docs since the e7c9431 skip-note; shape only, never staged/touched.
- Landed-commit evidence cited same-turn: brief `6e2c02d` · consolidate `cca138c` · intake `2897ed4` · sheet `f3fc36a` + `5825c2b` · hunkretype `1cc22a8` · wake-cards `b4f8aed` §3b · postland-anchor `bf7151f` · meter-ledger ERRATA-7 (`112a2f2` + `95b7364`) · dirt-errata `f82e564` · a3-fix E1 `3f453c7` / E2 `aad13b8` · dispatch-pack refresh `ff6eb65`.

### 1h. Verdict

**CARD-READY-FOR (T3→BK wake, trigger only).** Pre-inked — trigger (T3 landing) not landed at write-step HEAD `93193da`; the card is complete for the trigger. No PARTIAL rows — the card is complete; the trigger is what is unlanded. BK PARKED until T3 lands; re-arm at T3 landing.

---

## §2 — T6a (SEAT 7; trigger = BK landing)

**Role:** Build seat holder — 1 ev / cap 2, HARD CAP 40 min seat wall-clock, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per `docs/p3-t6a-consolidate-1.md` (`1553b51`); intake GO `69aa327`; owning sheets by path: `docs/p3-t6a-seat-brief-1.md` (`d2d7d36` — authority) · `docs/p3-t6a-consolidate-1.md` (`1553b51`) · `docs/p3-bkt6a-hunkretype-1.md` (`1cc22a8` — T6a A1–A6 needles STANDS; substrates `:106`/`:138` MOVED -2 (live `:104`/`:136`); trio `:29-31`/`:414-415` MOVED +1/+3 (live `:30-32`/`:417-418`); P10 expect-EMPTY DRIFT NOTE; 2 STALE baseline rows) · `docs/p3-wake-cards-45-1.md` §4 (`b4f8aed`).

T6a consumes ZERO canary ids — plumbing only: A1–A5 (`gx_dl.mk`) + A6 (pump-gated wrapper at :90 + NEW include; flag-0 ⇒ byte-identical l6_note vector; kbd twin :91 stays NOTE-ONLY; receipt must print the flag-0 proof grep). Δ0 on hg3 (zero CHECKs); Δ0 on driver 42; menu unchanged; `title:` target NEVER created; `gx_menu`/`gx_dl` substrates UNlinked; `bringup.mk` mirror-ONLY read (zero hunks); `vi_branch.mk` never opened; `host/input/**` ZERO edits; `ladder9_trial_glue.cpp` untouched (T6b's); L9S2_* pin rows :495-507 region untouched (33 refs at intake — re-count at landing, Δ0).

### 2a. Re-verification of every baked value at write-step HEAD `93193da` (post-R-c' truth, committed reads)

| # | baked value | live @`93193da` | verdict |
|---|---|---|---|
| 1 | A1 `BRINGUP   := $(REPO)/host/bringup` | count==1 @`gx_dl.mk:9` | **PASS** (STANDS — postland table 2b row 4 UNAFFECTED) |
| 2 | A2 `$(OUT)/gen: | $(OUT)` | count==1 @`:52` | **PASS** (UNAFFECTED) |
| 3 | A3 `clang -target $(LINK_TARGET) -o $@ $(LOGOBJS) $(BRINGOBJS) $(FRAMEWORKS)` | count==1 @`:84` | **PASS** (UNAFFECTED) |
| 4 | A4 `clang -target $(LINK_TARGET) -o $@ $(OUT)/gx_logo_driver_av1.o` | count==1 @`:89` | **PASS** (UNAFFECTED) |
| 5 | A5 `L6CXXFLAGS :=` | count==1 @`:42` | **PASS** (UNAFFECTED) |
| 6 | A6 `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }` | count==1 @`gx_logo_driver.cpp:90` (kbd twin :91 NOTE-ONLY) | **PASS** (UNAFFECTED) |
| 7 | substrates `$(BIN)/gx_menu:` / `$(BIN)/gx_dl:` | `:104` / `:136` (card §2f cited :106/:138 — MOVED -2 per bkt6a-hunkretype §4/§5; cite live, needle-not-line) | **PASS** |
| 8 | P11 mirror trio text — `INPUT       := $(REPO)/host/input` @`:30` · `INPUT_OUT   := $(BUILD_DIR)/input` @`:31` · `INPUT_OBJS  := $(INPUT_OUT)/input_state.o $(INPUT_OUT)/gen/input_pump_glue.o` @`:32` · sub-make rule `@$(MAKE) --no-print-directory -C $(INPUT) -f input.mk $@` @`:418` (`:417` rule header `$(INPUT_OBJS):`) — tabs preserved | all four lines present VERBATIM — live `:30`/`:31`/`:32`/`:417`/`:418` | **PASS** (card §2a live :30-32/:417-418 already correct; :29-31/:414-415 stale-by-queue cites remain stale) |
| 9 | P12 gate law — `git grep -n 'pso_input_pump_live' HEAD -- host/gx` | **0** | **PASS** (no pre-existing gx-lane pump) |
| 10 | P10 drift note — `git log --name-only f82e564..HEAD -- host/gx/dl/gx_dl.mk host/gx/dl/gx_logo_driver.cpp` | `gx_logo_driver.cpp` named via `aad13b8` (E2 comment-only insert, disclosed) — `gx_dl.mk` EMPTY | **PASS** (literal expect-EMPTY SUPERSEDED per 1cc22a8 §5 row 22 / §6 row 8 — duty STANDS) |
| 11 | driver **42 naive / 41 call-site Δ0** | 42 / 41 — live committed (1787 lines) | **PASS** |
| 12 | hg3 **64 label / 63 truth** (T3-unlanded marker; wake expectation 68/67) | 64 label / 63 truth | **PASS** (T3 unlanded — trigger unmet) |
| 13 | g9_log cap **256** (`g9_log[256]` @`hg3_trial_seam.cpp:28`) | 1 (`g9_log[512]` == 0) | **PASS** (T3 unlanded — trigger unmet) |
| 14 | menu **19/19** (unchanged by T6a — post-R-c' truth; card §2f said 14-era) | menu 19/19 committed (b21b669) | **PASS** (post-R-c' flip; T6a adds ZERO menu legs) |
| 15 | `title:` target | 0 (`grep -c 'title:'` gx_dl.mk == 0) | **PASS** (never created) |
| 16 | `pso_input` in gx_dl.mk + driver | 0 (A6 include is NEW) | **PASS** (A6 not yet typed) |
| 17 | `INPUT_OBJS` absent in gx_dl.mk | 0 (A1 inserts `BRINGUP` line + `INPUT` mirror — trio is mirror-only) | **PASS** |
| 18 | anchored `^P3-BRANDKNOB-LAND-1` | 0 | **UNADJUDICATED** — trigger unlanded (BK PARKED behind T3; T3 unlanded). Settle-grep: `git log --format=%s | grep -c '^P3-BRANDKNOB-LAND-1 '` (expect >=1 at BK landing; also `git rev-list -1 --grep='^P3-BRANDKNOB-LAND-1 ' HEAD`) |
| 19 | GX_LOGO_BRAND == 0 | 0 (pre-land marker) | **PASS** (BK unlanded) |
| 20 | waiver `93f0e5fa` | 93f0e5fa | **PASS** |
| 21 | gitlink `8369a016f…` | 8369a016f… | **PASS** |
| 22 | dirt | 0 M; untracked = 5 build/ dirs + scratch/ + 2 in-flight sibling docs | **PASS** |
| 23 | trio doc rows `:161-163` | grep == 4 | **PASS** |
| 24 | `git diff --stat b21b669..93193da -- host/` | EMPTY | **PASS** |

**Per-row totals:** PASS 23 · UNADJUDICATED 1 (row 18 — BK trigger unlanded; settle-grep in row) · 0 DISCLOSED (drift bands disclosed in §3).

### 2b. VERIFY-NOW block (paste at wake — expect BK landed; every row must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                              # <L> — record in wake receipt
# anchored predecessor gate (tip-position-agnostic; 0 => §2c row 1):
git log --format=%s | grep -c '^P3-BRANDKNOB-LAND-1 '                             # expect >=1 (P3-BRANDKNOB-LAND-1 grammar, bk-seat-brief §7 skeleton); 0 => §2c row 1
git rev-list -1 --grep='^P3-BRANDKNOB-LAND-1 ' HEAD                               # expect a sha — BK's landing commit (record)
# BK content gates (EV-4-class marker — BK's landed state):
git show HEAD:host/gx/preview/preview.sh | grep -c 'GX_LOGO_BRAND'              # expect >=1 (row-6 landed; content gate authoritative — bk-brief P12 first-lander zone); 0 => §2c row 1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('                  # expect 42 UNMOVED (BK MUST-NOT move — driver 42/41 naive label, CA-A3-1); ≠42 => §2c row 2
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('             # expect 41 call-site; ≠41 => STOP, never type around
# T3 content gates (must be UNCHANGED by BK — Δ0 law):
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('                # expect 68 label (67 truth, ERRATA-3 +4; T3 landed at wake); 64 => T3 unlanded => §2c row 2
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # expect 67 truth
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect cap 512 (T3's flip); 256 => queue drift => §2c row 2
# P12 gate law (wake-pack row 7 — MUST be 0):
git grep -n 'pso_input_pump_live' HEAD -- host/gx                          # expect 0; any hit => pre-existing gx-lane pump => census stop-5 => §2c row 4
# P10 duty (actual landed diff, not sheet rows):
git log --name-only f82e564..HEAD -- host/gx/dl/gx_dl.mk host/gx/dl/gx_logo_driver.cpp   # expect names gx_logo_driver.cpp via aad13b8 (E2 comment-only insert, disclosed); gx_dl.mk EMPTY — DRIFT NOTE: literal expect-EMPTY SUPERSEDED (1cc22a8 §6 row 8 / §5 row 22); duty STANDS
# P11 mirror trio text (tabs part of needle; live :30-32/:417-418):
git show HEAD:host/bringup/bringup.mk | grep -n 'INPUT       := \$(REPO)/host/input'   # INPUT_OUT/INPUT_OBJS + sub-make rule all present VERBATIM — live :30-32/:417-418
git show HEAD:host/bringup/bringup.mk | grep -n 'INPUT_OUT   := \$(BUILD_DIR)/input'   # (trio line 2)
git show HEAD:host/bringup/bringup.mk | grep -n 'INPUT_OBJS  := \$(INPUT_OUT)/input_state.o \$(INPUT_OUT)/gen/input_pump_glue.o'   # (trio line 3)
git show HEAD:host/bringup/bringup.mk | grep -n 'no-print-directory -C'             # (sub-make rule — :418)
# A1–A6 needles (all count==1 at typing HEAD — needle-not-line):
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'BRINGUP   := \$(REPO)/host/bringup'      # A1 :9
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF '\$(OUT)/gen: | \$(OUT)'                  # A2 :52
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'clang -target \$(LINK_TARGET) -o \$@ \$(LOGOBJS) \$(BRINGOBJS) \$(FRAMEWORKS)'   # A3 :84
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'clang -target \$(LINK_TARGET) -o \$@ \$(OUT)/gx_logo_driver_av1.o'   # A4 :89
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'L6CXXFLAGS :='                  # A5 :42
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF 'void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }'   # A6 :90
# substrates (needle-not-line):
git show HEAD:host/gx/dl/gx_dl.mk | grep -n -E '\$\(BIN\)/gx_menu:|\$\(BIN\)/gx_dl:'   # expect :104 / :136 (substrates UNlinked)
# title: target (MUST be 0 — never created):
git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'title:'                              # expect 0
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'pso_input'                  # expect 0 (A6 include is NEW)
# trio rows + pin + waiver + dirt (T6a intake state, MUST-NOT drift):
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'     # expect 4 (trio byte-exact :161-163)
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                     # expect 93f0e5fa (only-93f0e5fa-else-Scott-OK); any other hash => §2c row 6
git ls-tree HEAD external/pso-decomp                                            # expect 8369a016f… (MUST-NOT move)
git status --porcelain | grep -c '^ M'                                          # expect 0 (trio committed; 0 M at intake)
```

**Re-grep duty line (wake-time):** re-run every typed old-side needle string verbatim at typing HEAD, use the printed line — needle-not-line; do not trust line numbers.

### 2c. CONDITIONAL branches (keyed to predecessor state)

### 2c-i — BK landed (anchored subject grep == >=1 AND GX_LOGO_BRAND >= 1 AND driver 42/41 AND hg3 68/67 AND g9_log 512 AND P12 0 AND P10 drift note AND P11 trio text verbatim)
→ Dispatch T6a GOAL (§2e) verbatim. T6a consumes ZERO canary ids — plumbing only; flag-0 ⇒ byte-identical l6_note vector; receipt must print the flag-0 proof grep.

### 2c-ii — BK stopped / unlanded (§2b rows 2-3 fail: anchored subject grep == 0 / GX_LOGO_BRAND == 0)
→ T6a stays PARKED. Do NOT dispatch. Route per consolidate §1 branch B (no PUSH; re-dispatch per wake-pack header grammar). Check which upstream row is actually missing — rows 1–6 hard-order law (v8+v9+v10 → R-c → T2 → T3 → BK → T6a); P2 FAIL ⇒ queue STOP, wait for rows 1–6. Re-arm this card at BK landing. Never retype T6a blind from era-peek.

### 2c-iii — BK landed with T3 unlanded (hg3 ≠ 68 label / truth ≠ 67 / g9_log cap ≠ 512 at wake — queue drift)
→ STOP-with-datum. Do NOT seat T6a atop a 64/256 baseline. Report queue drift to Scott; re-verify per intake §5 stop-1; re-arm at the correct landing.

### 2c-iv — Both moved the gitlink (repo pin `git ls-tree HEAD external/pso-decomp` != 8369a016f AND/OR submodule checkout `git submodule status` != detached 8369a016f)
→ STOP-census, never dispatch. Pin is HELD for #432 land-or-die — do NOT bump. Escalate to Scott with the full datum (HEAD <L>, pin values, both branches). Era-pin move at seat = STOP. Do not touch the submodule checkout.

### 2c-v — HARD-HALT (two consecutive wake-verify attempts fail — e.g. row-level stop at BK landing AND at the re-check before dispatch)
→ Chain hard-halts — NO further BK/T6a/T4-synth dispatches; escalate to Scott with the full datum (HEAD <L>, rows failed, predecessor state); do NOT retry the chain blind.

### 2d. Abort rows (any mismatch => do NOT dispatch)

1. **BK stopped/unlanded** (§2b row 2 AND row 3 both fail) ⇒ T6a stays PARKED, chain halts at BK; re-arm this card at BK landing.
2. **T3 unlanded at BK landing** (hg3 ≠ 68 label / truth ≠ 67 / g9_log cap ≠ 512) ⇒ stop-1 re-anchor: report queue drift, re-verify per intake §5 stop-1, do NOT seat atop a 64/256 baseline.
3. **P10 stop-3 duty breach** — any v7–v10 batch commit EDITS `gx_dl.mk`/`gx_logo_driver.cpp` (actual diff, not sheet rows — live diff names `gx_logo_driver.cpp` via `aad13b8`, comment-only, disclosed; NO v7–v10 batch edit) ⇒ STOP-hunk A1–A6, re-anchor at post-v10 HEAD, disclose (consolidate branch F / intake stop-3).
4. **P12 pump-flip site under `host/gx` at intake or landing** (or any `pso_input_pump_live = 1` assignment in `host/`) ⇒ census stop-5 violation ⇒ STOP, never seat A6; revert leg A if already typed (consolidate branch D).
5. **P11 mirror trio text differs at landing** (tabs/content) ⇒ stop-7: adopt LANDED text, disclose, never re-type blind.
6. **Waiver hash ≠ `93f0e5fa…`** ⇒ STOP, escalate (waiver law — only-93f0e5fa-else-Scott-OK; ledger §F); never re-pin by hand.
7. **Era-pin move** — gitlink ≠ `8369a016f` ⇒ STOP (morning-pack row B only, #432-held); never checkout, era reads object-level only.
8. **Undeclared pin move** (trio doc rows / L9 fnvs / gitlink / waiver) ⇒ STOP-census per `dd560ff` §2 zero-pin-move promise / §4 stop-12: escalate to Scott, never retype/absorb.
9. **HARD-HALT — consecutive stops**: two consecutive wake-verify attempts fail (e.g. row-level stop at BK landing AND at the re-check before dispatch) ⇒ chain hard-halts — NO further BK/T6a/T4-synth dispatches; escalate to Scott with the full datum (HEAD <L>, rows failed, predecessor state); do NOT retry the chain blind.

### 2e. Minute-gates (wake-card law + seat brief §8; brief = authority)

| Gate | Wall-clock | Action |
|---|---|---|
| Verify-block paste | 0:00–0:05 | Every row green or STOP — no dispatch on partial green |
| GOAL dispatch | ~0:05 | Paste §2f GOAL line verbatim (≤5 min from wake) |
| Battery checkpoint | ~0:25 | hg3 stays 68/67 (T6a adds ZERO CHECKs); if the seat has not entered the battery by 25 min, or hg3 has not moved past 64/63 by 25 min, escalate to PARTIAL with NOT-seat-ready rows named |
| HARD CAP (seat) | 0:40 | Commit PARTIAL with explicit NOT-seat-ready rows — never force-land; never exceed the seat wall-clock |

**Seat budget:** 1 ev / cap 2 (brief §1 + morning-pack §8 row 7 — NOT 4). Events = mk + driver wrapper, rebuild gxdl set, logo/menu/dl suites green. HARD CAP 40 min seat wall-clock. (The wake-card's own 30-min HARD CAP governs the wake; the seat's 40-min cap governs the seat.)

### 2f. Dispatch GOAL (paste-ready — dispatches T6a; brief = authority; cite, never duplicate hunks)

> Execute docs/p3-t6a-seat-brief-1.md (d2d7d36 — re-resolve at wake: `git log --oneline -1 -- docs/p3-t6a-seat-brief-1.md`) VERBATIM at landing HEAD — brief = authority; SEAT 7, 1 ev / cap 2, HARD CAP 40 min seat wall-clock, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t6a-consolidate-1.md (1553b51 — re-resolve at wake: `git log --oneline -1 -- docs/p3-t6a-consolidate-1.md`); bkt6a-hunkretype 1cc22a8 — substrates -2 (live :104/:136), trio +1/+3 (live :30-32/:417-418), P10 drift note, A1-A6 needles STANDS; T6a consumes ZERO canary ids — plumbing only (A1–A5 gx_dl.mk + A6 pump-gated wrapper at :90 + NEW include; title: NEVER; bringup.mk mirror-only; host/input/** ZERO edits; flag-0 ⇒ byte-identical l6_note vector; receipt must print the flag-0 proof grep); hg3 Δ0 (zero CHECKs); driver 42 Δ0; menu 19/19 unchanged (post-R-c' truth). FAIL-CLOSED clause: N/A (T6a is plumbing-only — no preview.sh subject legs). Zero-build lineage: this dispatch is paper-armed; the seat is build-gated — no seat dispatch on partial green. Hard cap 40 min; minute-gates: verify-block 0:00–0:05 (every row green or STOP) · GOAL dispatch ~0:05 (paste ≤5 min from wake) · battery checkpoint ~0:25 (hg3 stays 68/67 — if the seat has not entered the battery by 25 min, or hg3 has not moved past 64/63 by 25 min, escalate to PARTIAL with NOT-seat-ready rows named) · HARD CAP 0:40 (commit PARTIAL with explicit NOT-seat-ready rows — never force-land, never exceed the wall-clock). Post-R-c' meter values (baked per meter-ledger ERRATA-7): driver 42/41 UNMOVED · hg3 68/67 · g9_log 512 · menu 19/19 · zero canary ids · waiver 93f0e5fa · gitlink 8369a016f. Read first (in order): docs/p3-bkt6a-arm-1.md (ca78ba8 §2) · docs/p3-t6a-seat-brief-1.md (d2d7d36 — authority) · docs/p3-t6a-consolidate-1.md (1553b51) · docs/p3-bkt6a-hunkretype-1.md (1cc22a8 — substrates -2, trio +1/+3, P10 drift note, A1-A6 needles STANDS) · docs/p3-wake-cards-45-1.md §4 (b4f8aed) · docs/p3-meter-ledger-1.md ERRATA-7 (post-R-c' values).

**Pre-typed correction rows (linkguard/bkt6a-hunkretype — cite-only, never re-typed here):** substrates :106/:138 MOVED -2 (live :104/:136) · trio :29-31/:414-415 MOVED +1/+3 (live :30-32/:417-418) · P10 expect-EMPTY DRIFT NOTE (live diff names gx_logo_driver.cpp via aad13b8 — E2 comment-only, disclosed; gx_dl.mk EMPTY) · 2 STALE baseline rows (authoring-time 13-M rows) · A1–A6 needles STANDS (:9/:52/:84/:89/:42/:90) · menu 19/19 post-R-c' (14/14 pre-R-c-era = ERRATA).

### 2g. Prior state (verified same-turn at write-step HEAD `93193da`)

- **T6a UNLANDED**: A1–A6 needles all count==1 at live lines — A1 `BRINGUP   := $(REPO)/host/bringup` @`gx_dl.mk:9` · A2 `$(OUT)/gen: | $(OUT)` @`:52` · A3 `clang -target $(LINK_TARGET) -o $@ $(LOGOBJS) $(BRINGOBJS) $(FRAMEWORKS)` @`:84` · A4 `clang -target $(LINK_TARGET) -o $@ $(OUT)/gx_logo_driver_av1.o` @`:89` · A5 `L6CXXFLAGS :=` @`:42` · A6 stub `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }` count==1 @`gx_logo_driver.cpp:90` (kbd twin :91 note-only) — P9 needles re-grepped same-turn; **A1–A6 NOT yet typed** (INPUT 0 / `title:` 0 / `pso_input` 0 in `gx_dl.mk` + driver; `INPUT_OBJS` absent).
- **BK UNLANDED**: `GX_LOGO_BRAND` == **0**; preview.sh `:54-55` first-lander alternation (no title-*).
- **T3 UNLANDED**: hg3 label **64** / truth **63** (expect 68/67 at wake); seam cap `g9_log[256]` @`hg3_trial_seam.cpp:28` (expect 512).
- **R-c' LANDED** (`b21b669`): RB_CANARY_MAX **12 @`:57`** (card §2f said 8 — STALE-BY-LANDING); menu naive CHECK **9** / call-site **8** (card §2f said 8 — STALE-BY-LANDING); spawn **13 lines / 12 calls** (card §2f said 9/8 — STALE-BY-LANDING); A88C5A36FCE92E31 **== 2** (card §2f said 0 — STALE-BY-LANDING); driver **616 lines** (card/pack said 615 — CA-11 +1).
- **P10 stop-3 duty**: `git log --name-only f82e564..HEAD -- host/gx/dl/gx_dl.mk host/gx/dl/gx_logo_driver.cpp` == names `host/gx/dl/gx_logo_driver.cpp` via `aad13b8` (E2 comment-only insert, disclosed) — NO v7–v10 batch edit (sheets touch `gx_dl.mk` only in make -n plan-check rows).
- **P12 gate law**: `git grep -n 'pso_input_pump_live' HEAD -- host/gx` == **0** — no pre-existing gx-lane pump; `pso_input_pump_live = 1` assignment count **0** in `host/`.
- **P11 mirror trio**: `bringup.mk` trio lines present VERBATIM at live lines — `INPUT       := $(REPO)/host/input` @`:30` · `INPUT_OUT   := $(BUILD_DIR)/input` @`:31` · `INPUT_OBJS  := $(INPUT_OUT)/input_state.o $(INPUT_OUT)/gen/input_pump_glue.o` @`:32` · sub-make rule `@$(MAKE) --no-print-directory -C $(INPUT) -f input.mk $@` @`:418` (`:417` rule header) — tabs preserved; line numbers :29-31/:414-415 are STALE-BY-QUEUE (v7 batch shifted +1/+3) — grep TEXT, never trust numbers.
- **P10 drift note**: `gx_dl.mk` EMPTY (no commit in f82e564..HEAD edits it); `gx_logo_driver.cpp` named via E2 `aad13b8`.
- **Waiver**: `host/bringup/waiver-header.sha256` == `93f0e5fa…` (v8 one-disclosed-commit; ledger §F — waiver law); any other hash needs Scott's explicit OK.
- **gitlink**: `git ls-tree HEAD external/pso-decomp` == `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` — HELD; checkout untouched.
- **Trio doc rows**: `docs/p2-seq9-datum-1.md` :161-163 byte-exact — composite `c5dbc75d…`/18011 B · capture `d5ede9bb…`/29799 B · canvas `0da56e92…`/12082 B (any move = branch D STOP-census).
- **Substrates (bkt6a-hunkretype §4/§5)**: `gx_dl.mk` substrates `:106`/`:138` MOVED -2 → live `:104`/`:136` (`$(BIN)/gx_menu:` / `$(BIN)/gx_dl:`) — cite live, needle-not-line.
- **0-dirt baseline**: `git status --porcelain | grep -c '^ M'` == **0** at intake; untracked = 5 build/ dirs + scratch/ + 2 in-flight sibling docs (`docs/p3-t3-wakeprep-1.md`, `docs/p3-432-delta-1.md`) — shape only, never chase ghost dirt.
- Landed-commit evidence cited same-turn: brief `d2d7d36` · consolidate `1553b51` · intake `69aa327` · hunkretype `1cc22a8` · wake-cards `b4f8aed` §4b · dirt-errata `f82e564` · a3-fix E2 `aad13b8` · P10/P12/P11 rows live-verified same-turn.

### 2h. Verdict

**CARD-READY-FOR (BK→T6a wake, trigger only).** Pre-inked — trigger (BK landing) not landed at write-step HEAD `93193da`; the card is complete for the trigger. No PARTIAL rows — the card is complete; the trigger is what is unlanded. T6a PARKED until BK lands; re-arm at BK landing.

---

## §3 — Discipline + stamp

Zero-build: no make/ninja/run.sh/preview/binary, no `build/` writes by this lane. Committed reads only (`git show HEAD:` / `git ls-tree` / `git grep HEAD` / `git log` / `git status --porcelain`); working tree never read as source; in-flight sibling docs (`docs/p3-t3-wakeprep-1.md`, `docs/p3-432-delta-1.md`) cited read-only, never staged or touched; submodule gitlink `8369a016f` untouched, checkout never touched; own-path add exactly `docs/p3-bkt6a-wakeprep-1.md`; no -A/amend/push/kanban; disc paths never printed; local_assets path-class only; Scott Lowry identity. Claims==stat: docs/p3-bkt6a-wakeprep-1.md (1 file).

*Note — T3 wake-prep (`docs/p3-t3-wakeprep-1.md`) is UNTRACKED at write-step HEAD and is NOT landed (subject grep `^P3-T3-WAKEPREP` == 0). This lane does not depend on it landing; it was read read-only as the format precedent per the task directive. The T3 wake-prep's baked values are cited as a cross-check, never as authority for this lane's BK/T6a rows.*

---

**P3-T2L-STAMP-5 (2026-12-02) — T2-landing errata stamp (append-only, zero-build, own-path explicit pathspec; committed reads only — host/ working tree never read/staged/touched, T3 seat stopped-as-payload per 1057347; submodule gitlink 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Re-verified at HEAD `d3145e7` (305c9e4 P3-T2-SEAT-1 in history; T3 seat STOPPED per 1057347). No landed text rewritten.

1. **T2 seat RUNNING — stale.**
   stale: #2 disclosures "T2 seat is RUNNING (anchored `^P3-T2-SEAT-1` == 0 — not landed)" + §1g prior state "**T2 RUNNING** (`^P3-T2-SEAT-1` == 0): T3 stays PARKED behind T2; BK stays PARKED behind T3"
   corrected: T2 LANDED at 305c9e4 — T3 is no longer trigger-blocked; T3 unlanded (hg3 64/63; g9_log 256; `^P3-T3-SEAT-1` == 0 — seat STOPPED per 1057347); BK stays PARKED behind T3 (trigger = T3 landing, still unmet).
   re-check: `git rev-list -1 --grep='^P3-T2-SEAT-1' HEAD` → 305c9e4b8fdf…; `git log --format=%s | grep -c '^P3-T3-SEAT-1 '` → 0.

2. **Row 22 T2-unlanded detail — stale.**
   stale: §1a row 22 "anchored `^P3-T3-SEAT-1` | 0 | **UNADJUDICATED** — trigger unlanded (T3 PARKED behind T2; T2 seat RUNNING)"
   corrected: T2 landed at 305c9e4; row 22's T3-trigger half is still UNADJUDICATED (`^P3-T3-SEAT-1` == 0; T3 unlanded) — the "T2 seat RUNNING" detail is stale. P11/P12 rows verified NOT stale (INPUT trio text :30-32/:417-418 present VERBATIM; `pso_input_pump_live` == 0 — both unchanged by T2's landing).
   re-check: `git show HEAD:host/bringup/bringup.mk | grep -n 'INPUT       :='` → :30; `git grep -n 'pso_input_pump_live' HEAD -- host/gx` → 0.

Claims==stat: docs/p3-bkt6a-wakeprep-1.md (1 file).
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-bkt6a-wakeprep-1.md:44 needle "preview.sh `:54-55` first-lander alternation (no title-*)" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-bkt6a-wakeprep-1.md:86 needle "expect first-lander alternation window|dl|menu|logo|logo-genuine|frames-genuine (no title-*)" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-bkt6a-wakeprep-1.md:142 needle "preview.sh `:54-55` first-lander alternation (no title-*)" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-bkt6a-wakeprep-1.md:289 needle "preview.sh `:54-55` first-lander alternation (no title-*)" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
