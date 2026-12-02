# P3-T2-WAKEPREP-1 — T2 wake-fire prep (ZERO-BUILD)

**Write-step HEAD:** `de3f8d3` (re-resolved same-turn at write; commit-step re-resolved same-turn at commit). Branch `main`. ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; committed reads `git show HEAD:` / `git ls-tree` / `git status --porcelain` (read-only, never staged) only; working tree never read as source; the 3 sibling-owned trio files (`host/gx/dl/gx_menu_dl.h` / `host/gx/dl/gx_menu_driver.cpp` / `host/gx/preview/preview.sh`) are NEVER read, never staged, never touched — every verify row uses `git show HEAD:path`; submodule gitlink `8369a016f…` ls-tree same-turn, checkout untouched; in-flight sibling docs cited read-only, never staged or touched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity.

**Scope:** take verifystamp `5f11d3a` §3 corrected GOAL line and re-verify EVERY cite/needle inside it against current HEAD (`de3f8d3`), and bake the post-reseat meter values into a paste-ready dispatch form. The trio is dirty mid-seat (R-c' payload + retype edits, 3 M live) — cite HEAD states and state which expectations flip on `P3-RC-RESEAT-1` landing.

**CRITICAL DISCLOSURE (read first):** the reseat seat has ALREADY stopped once — commit `579217b` (P3-RC-RESEAT-1 STOP — PARTIAL) is the latest `P3-RC-RESEAT-1`-anchored subject. The 7 g_want rows + CA-R3 re-anchor were applied to the trio, menu **18/19** (only FAIL leg CA-R3 rc=4 want 9, `'PRESENTED CORRECT — gate has NO teeth'`), 0 MISMATCH rows, 24/24 exact readback PASS, stats verify_failures=0, run.sh rc=0 — but **the reseat is NOT landed**: 19/19 NOT achieved, CA-R3 plant is structurally toothless under the landed segment law (segment records texgen at call time; plant fills slot 0 AFTER LIST-C records texgen=0), trio left dirty, NOT committed. **T2 is PARKED behind the reseat. Do NOT dispatch T2 at HEAD.**

**Base authority:** docs/p3-t2-verifystamp-1.md (`5f11d3a`) — verdict **T2-ARM-NEEDS-RETYPE**; its §3 corrected GOAL line + abort rows are the base; this doc re-verifies and bakes the post-reseat meter values into the dispatch-ready form. RC2-RETYPE-1 (`aef5e5e`) is the retype-sheet authority for the 7 MISMATCH rows + CA-R3 re-anchor (its §6 READY line, already consumed by the 579217b seat).

---

## §1 — Re-verification of every cite/needle in the verifystamp §3 corrected GOAL line (at HEAD `de3f8d3`)

| # | cite / needle | live @`de3f8d3` | verdict |
|---|---|---|---|
| 1 | brief `docs/p3-t2-seat-brief-1.md` (`49c7d30`) | subject `P3-T2-SEAT-BRIEF-1` — ancestor YES | **PASS** (unchanged) |
| 2 | t2-hunkretype doc (`8ced82e`) SUPERSEDES t2-arm card (`25ed29d`) | both present; `8ced82e` subject `P3-T2-HUNKRETYPE-1` — ancestor YES | **PASS** (supersede stands) |
| 3 | refresh (`4464d77`) historical | subject `P3-RC-T2-ARM-REFRESH-1` — ancestor YES | **PASS** (historical) |
| 4 | consolidate `docs/p3-t2-consolidate-1.md` (`acaa1ca`) | subject `P3-T2-CONSOLIDATE-1-DIRT-ERRATA` — ancestor YES | **PASS** |
| 5 | mkfix-card `58816c2` (CARD-READY-FOR verdict) | subject `P3-MKFIX-CARD-1` — ancestor YES; §3 exact substitutions: line 65 `(99`→`(2924`; line 66 `# ILP32-targeted LAYOUT_ASSERT waivers + keep-flags) is force-included` → `# ILP32-targeted LAYOUT_ASSERT waivers over 1549 RUNTIME-WAIVE types + keep-flags) is force-included` | **PASS** — still pending, still applies |
| 6 | bringup.mk lines 65-66 stale wording (live @HEAD) | `# from this lane. The committed build/waivers/pso_assert_waivers.h (99` / `# ILP32-targeted LAYOUT_ASSERT waivers + keep-flags) is force-included` — **stale wording still live** | **PASS** — fix still pending, one-for-one |
| 7 | dispatch-gate: rcprime §1 gate rows (`19/19 PASS` + `verify_failures=0` + `run.sh rc=0` same-run) | **NOT met** — 579217b STOP-datum: menu 18/19 (only FAIL CA-R3), verify_failures=0 ✓, run.sh rc=0 ✓, 0 MISMATCH — 19/19 leg FAILS | **EXPECTED-AT-LANDING** — gate rows are the dispatch precondition; NOT met at HEAD |
| 8 | E2 anchored grep (`git rev-list -1 --grep='^P3-A3FIX-E2' HEAD`) | `aad13b8cff57d6aed6ef0019f79d9d229f07d56c` | **PASS** |
| 9 | fingerprint gates (a)–(d) | midpt `midpoint (TI 0.2763` count==1 · `0.4821` count==1 · E2 msg `0.2625`×2 + `0.6851`×2 · `owner-verified board tile-pair midpoint` count==1 | **PASS** |
| 10 | `0.4964` SUPERSEDED + MUST-NOT-FIRE | count==0 | **PASS** (do NOT STOP-branch on it) |
| 11 | menu `:57` RB_CANARY_MAX | `#define RB_CANARY_MAX 8` (committed; dirty trio carries the R-c' payload — never read as source) | **EXPECTED-AT-LANDING** — post-R-c' = 12 (ERRATA-7; task truth) |
| 12 | menu CHECK file-grep | `8` (live committed; call-site 7) | **EXPECTED-AT-LANDING** — post-R-c' = 9 |
| 13 | menu spawn_canary | `9` lines (8 calls) (live committed) | **EXPECTED-AT-LANDING** — post-R-c' = 13 lines / 12 calls (ids 1–12; ids 9–12 = CA-R1..4) |
| 14 | menu A88C5A36FCE92E31 | `0` (live committed) | **EXPECTED-AT-LANDING** — post-R-c' ≥1 (chrome-page CHECK) |
| 15 | rc-prep A88C5A36 paste-proxy | `docs/p3-rc-prep-1.md` grep == 1 | **PASS** |
| 16 | driver `gx_logo_driver.cpp` 42/41 | naive 42 / call-site 41 (live; 1787 L) | **PASS** (MUST-NOT move — Δ0) |
| 17 | hg3 `hg3_trial_test.cpp` | 64 label / 63 truth (live) | **PASS** (Δ0 — T2 adds zero CHECKs) |
| 18 | trio pins `:161-163` | `c5dbc75d`/18011 B · `d5ede9bb`/29799 B · `0da56e92`/12082 B — grep == 4 | **PASS** (STABLE) |
| 19 | waiver | `93f0e5fa` (live) | **PASS** |
| 20 | gitlink | `8369a016f5f2ca900945c77e2c43a31989e13975` (live) | **PASS** |
| 21 | dirt M count | `3` (trio — sibling-owned, never staged) | **STALE-BY-LANDING** — expect 0 M once the trio commits |
| 22 | untracked shape | 6 lines live: 5 build/ dirs (`build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/`) + `scratch/` — no sibling docs, no this card at HEAD (this card untracked at write-step) | **STALE-BY-LANDING** — shape only, do not chase ghost dirt |
| 23 | R-c anchored subject `^P3-RC-RESEAT-1` | `git log -1 --format=%s | grep -c '^P3-RC-RESEAT-1'` == 0 at tip (`de3f8d3` is a sibling docs commit); 579217b STOP-datum exists in history (non-tip) | **EXPECTED-AT-LANDING** — expect 1 at a CLEAN landing (tip == the P3-RC-RESEAT-1 commit) |
| 24 | `2082ffb` P3-RD-MULTIBIND-1 landing | `git log -1 --format=%h --grep '^P3-RD-MULTIBIND-1'` → `2082ffb` — engine LANDED | **DISCLOSED** — partial stop-datum `0d27f31` stands (17/19, verify_failures=1, 7 MISMATCH — sheet-dispute) |
| 25 | rc-reseat stop-datum (`579217b`) | 7 g_want PACK substitutions + CA-R3 re-anchor applied to trio (dirty, NOT committed); menu 18/19 (CA-R3 rc=4 want 9, 'PRESENTED CORRECT — gate has NO teeth'); 0 MISMATCH; 24/24 exact readback PASS; stats vtxdesc=3 dl_calls=3 verts=100 tris=50 verify_failures=0; page-fnv A88C5A36FCE92E31 PASS; run.sh rc=0 (15 EXIT=0/14 legs); non-menu delta-zero | **DISCLOSED** — reseat NOT landed; 19/19 gate FAILS |

**Per-row totals:** PASS 14 · EXPECTED-AT-LANDING 5 (rows 7, 11, 12, 13, 14, 23 — gated on R-c' clean landing; live values are pre-landing by design, never fabricated) · STALE-BY-LANDING 2 (rows 21, 22) · DISCLOSED 2 (rows 24, 25).

---

## §2 — Final T2 dispatch GOAL paragraph (paste-ready; post-reseat meter values baked)

**Do NOT paste before the dispatch gate (row 7) is met.** Paste-ready form (dispatch-gate inline):

> Execute docs/p3-t2-seat-brief-1.md (49c7d30) VERBATIM at R-c' landing HEAD — brief = authority; t2-hunkretype doc (8ced82e) SUPERSEDES t2-arm card (25ed29d), refresh (4464d77) historical; SEAT 4 T2 FULL, E1+E2 typ2/cap4, HARD CAP 50 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t2-consolidate-1.md (acaa1ca); mkfix-card 58816c2 absorbed INTO T2's event per its CARD-READY-FOR verdict — ONE-FOR-ONE bringup.mk comment lines 65-66 per the card's exact substitutions (line 65 `(99` → `(2924`; line 66 `# ILP32-targeted LAYOUT_ASSERT waivers + keep-flags) is force-included` → `# ILP32-targeted LAYOUT_ASSERT waivers over 1549 RUNTIME-WAIVE types + keep-flags) is force-included`) inside the same battery run, NEVER standalone, with run.sh rc=0 same-run. DISPATCH-GATE: R-c' landing message MUST carry `19/19 PASS` (menu preview, `== gx_menu R-a+R-b+R-c: 19/19 PASS ==` — 13 pre-R-c legs + 4 spawns + 1 CHECK) + `verify_failures=0` (stats line) + `run.sh rc=0` (same run) — the `2082ffb` partial stop-datum (`0d27f31`: 17/19, verify_failures=1, 7 MISMATCH) AND the `579217b` reseat stop-datum (18/19, CA-R3 FAIL, reseat NOT landed) both do NOT satisfy it; if absent, T2 stays PARKED, do NOT dispatch. Post-reseat meters (baked, ERRATA-7 truth): RB_CANARY_MAX **12** @`:57` · CHECK file-grep **9** · spawn_canary **13 lines / 12 calls** (ids 1–12; ids 9–12 = CA-R1..4) · A88C5A36FCE92E31 ≥ **1** (chrome-page CHECK) · `gx_menu_driver.cpp` **615 lines** (471→615, +178/−17) · menu preview **19/19** (NOT 14/14 — pre-R-c E2-world value, ERRATA; NOT 18/19 — 579217b stop-datum) · driver 42/41 UNMOVED · hg3 64/63 Δ0 · stats `vtxdesc_cmds=3 dl_calls=3 verts=100 tris=50 verify_failures=0` · trio-capture STABLE (c5dbc75d…/18011 B · d5ede9bb…/29799 B · 0da56e92…/12082 B) · waiver `93f0e5fa` · gitlink `8369a016f…` · dirt expectation at wake: **0 M + untracked shape (5 build/ dirs + scratch/ + in-flight sibling docs)** — at intake (trio in flight): **3 M (sibling trio, never staged) + 6 untracked**.

---

## §3 — VERIFY-NOW block (for the integrator wake — all rows exact commands, verdict labels per row)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                             # <L> — record in wake receipt
# anchored subject gate (tip-position; at a CLEAN landing the tip IS the P3-RC-RESEAT-1 commit):
git log -1 --format=%s | grep -c '^P3-RC-RESEAT-1'                                # expect 1 at CLEAN R-c' landing; live 0 at tip de3f8d3 (579217b STOP-datum exists in history, non-tip) — EXPECTED-AT-LANDING
# E2 anchored gate (must remain PASS at landing):
git rev-list -1 --grep='^P3-A3FIX-E2' HEAD                                       # expect aad13b8… — VERIFY-NOW-PASSED (live, re-verified)
# post-R-c' meter proofs (live-verified at de3f8d3 as pre-landing baseline):
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'                       # expect #define RB_CANARY_MAX 12 (live 8 — EXPECTED-AT-LANDING)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('                   # expect 9 (live 8 — EXPECTED-AT-LANDING)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'spawn_canary('            # expect 13 lines (live 9 — EXPECTED-AT-LANDING)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -oE 'spawn_canary\([0-9]' | wc -l   # expect 12 calls (live 8 — EXPECTED-AT-LANDING)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'         # expect >=1 (live 0 — EXPECTED-AT-LANDING)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l                              # expect 615 (live 471 — EXPECTED-AT-LANDING)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('                   # expect 42 UNMOVED (live 42 — VERIFY-NOW-PASSED)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('             # expect 41 UNMOVED (live 41 — VERIFY-NOW-PASSED)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('                 # expect 64 UNMOVED (live 64 — VERIFY-NOW-PASSED)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'  # expect 63 (live 63 — VERIFY-NOW-PASSED)
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'     # expect 4 (live 4 — VERIFY-NOW-PASSED)
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                      # expect 93f0e5fa (live 93f0e5fa — VERIFY-NOW-PASSED)
git ls-tree HEAD external/pso-decomp                                             # expect 8369a016f… (live 8369a016f… — VERIFY-NOW-PASSED)
git status --porcelain | grep -c '^ M'                                           # expect 0 (trio committed; live 3 — EXPECTED-AT-LANDING)
git status --porcelain | grep '^??'                                               # expect 5 build/ dirs + scratch/ + in-flight sibling docs (shape only)
# 0.4964 must-not-fire (SUPERSEDED gate; do NOT STOP-branch on it):
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4964'                   # expect 0 (live 0 — VERIFY-NOW-PASSED)
```

**Landing-message gate (rcprime §1, authoritative on subject drift):** the `P3-RC-RESEAT-1` commit message MUST carry verbatim — (1) `19/19 PASS` (menu preview, `== gx_menu R-a+R-b+R-c: 19/19 PASS ==`) · (2) `verify_failures=0` (stats line) · (3) `run.sh rc=0` (same run). If absent, do NOT trust the landing — re-grep the commit's own files, do NOT dispatch T2 against an unproven message.

**Live reality at HEAD (`de3f8d3`):** the 579217b STOP-datum message carries `18/19` (CA-R3 FAIL) — gate row 1 FAILS; rows 2 (verify_failures=0 ✓) and 3 (run.sh rc=0 ✓) hold. **Do NOT dispatch T2.**

---

## §4 — Conditional rows

**A. Reseat LANDED** (`^P3-RC-RESEAT-1` == 1 at tip + gate rows met: 19/19 + verify_failures=0 + run.sh rc=0) → dispatch T2 per §2 GOAL paragraph; consolidation per docs/p3-t2-consolidate-1.md (`acaa1ca`).

**B. Reseat STOPPED AGAIN** (any `^P3-RC-RESEAT-1` failure, or a `0d27f31`/`579217b`-class stop-datum recurrence: MISMATCH rows / 18/19-class partial / verify_failures>0 / run.sh rc≠0) → T2 PARKED; chain halts at R-c; wake the **reseat re-dispatch** instead — the 579217b STOP-datum names the blocker: CA-R3 plant is structurally toothless under the landed segment law (segment records texgen at call time; plant fills slot 0 AFTER LIST-C records texgen=0). Resolution requires an **engine-side change** (e.g., bind-after-LIST-C must record the pre-plant generation rather than 0, or a retype-card-sanctioned alternative anchor that trips under the segment law) or an **explicit integrator ruling** — both out of this paper lane's scope. The rc2-retype lane's work (7 g_want rows + CA-R3 re-anchor per `docs/p3-rc2-retype-1.md` §6) is ALREADY applied and captured in the dirty trio — do NOT re-type it here; the trio must stay dirty until a clean landing commits it. Do NOT dispatch T2 against a re-stopped seat.

---

## §5 — Abort rows + hard-halt

1. **R-c' stopped/unlanded** → T2 PARKED; chain halts at R-c; dispose R-c stop-datum per `docs/p3-rc-consolidate-1.md` (latest `7280ea9`); re-arm at R-c landing. (LIVE at HEAD — 579217b STOP-datum.)
2. **E2 deviation >0.005** on either leg (TI 0.2625 / CANARY 0.6851) → NO DISPATCH — escalate first (`5913b8b` §1 branch B).
3. **Moved undeclared pin** (trio/gitlink/waiver/L9 fnvs/supply goldens) → STOP-census per `dd560ff` §2 / §4 stop-12 (zero-pin-move promise).
4. **Landing message lacks the 3 gate rows** → do NOT dispatch; re-grep commit files; escalate.
5. **Dirt/shape collision** (extra host/ M, staged content present, trio staged/committed, untracked sibling doc swept) → STOP collision row; escalate integrator; never re-derive the trio silently.
6. **Hard-halt:** any leg fails with no progress → STOP-with-datum (10-iteration bail law, AGENTS §4 / rcprime §3); HARD CAP 50 min at the seat → commit PARTIAL with NOT-seat-ready rows (NOT-seat-ready = explicit rows; never grind past the cap).

---

## §6 — Minute-gates for the T2 seat brief

From `docs/p3-t2-seat-brief-1.md` §1 (`49c7d30`):
- **Events:** typical **2** / **cap 4** (t2 §9.7 corrected estimate — supersedes §8 row-4 "2/3"; +1 fix-retry headroom for the PRS-link leg). E1 = flip + CI-default run (no env). E2 = synth supply run (receipts + fnv two-source).
- **HARD CAP 50 min:** at cap, commit PARTIAL with explicit NOT-seat-ready rows — the ETA signal beats grinding.
- One commit: landing receipt or stop-datum. Wake-card law: 30-min HARD CAP per wake-card (wake-cards-45-1 provenance) — the wake itself stays inside 30 min; the seat brief's 50-min cap governs the seat event, not the wake.
- Consolidation after landing per `docs/p3-t2-consolidate-1.md` (`acaa1ca`).

---

## §7 — Post-reseat meter flips (expected at `P3-RC-RESEAT-1` CLEAN landing; ERRATA-7 truth, never live)

| Meter | Live @`de3f8d3` (pre-landing) | Post-R-c' clean landing |
|---|---|---|
| RB_CANARY_MAX @`:57` | 8 | **12** |
| CHECK file-grep (`grep -c 'CHECK('`) | 8 (call-site 7) | **9** |
| spawn_canary | 9 lines / 8 calls | **13 lines / 12 calls** (ids 1–12; ids 9–12 = CA-R1..4) |
| A88C5A36FCE92E31 | 0 | **≥1** (chrome-page CHECK) |
| `gx_menu_driver.cpp` lines | 471 | **615** (+178/−17) |
| menu preview | 14/14 (post-E2, pre-R-c — landed truth) | **19/19** (`== gx_menu R-a+R-b+R-c: 19/19 PASS ==` — 13+4+1) |
| stats | dl_calls=2 tris=20 verts=40 verify_failures=0 (R-b law; stop-datum 17/19 shows verify_failures=1) | dl_calls=3 verts=100 tris=50 vtxdesc=3 verify_failures=0 |
| CA-R1..4 | rc 9/9/9/2 (stop-datum; CA-R3 rc=4 in 579217b) | rc 9/9/9/2 present (re-read actual lines; never retype) |

Driver 42/41 UNMOVED · hg3 64/63 Δ0 · trio-capture STABLE · waiver 93f0e5fa · gitlink 8369a016f — TRUTH (unchanged).

---

## §8 — Dirt/untracked drift disclosure

- **Live M count:** 3 — exactly the sibling trio (`host/gx/dl/gx_menu_dl.h` / `host/gx/dl/gx_menu_driver.cpp` / `host/gx/preview/preview.sh`), R-c' seat payload (incl. the 579217b retype edits), NEVER read as source, NEVER staged.
- **Untracked shape (live @`de3f8d3`):** 6 lines — 5 build/ dirs + `scratch/` (sibling docs all committed; this card untracked at write-step, committed at the commit step — shape re-resolves at wake).
- **Staged content:** EMPTY (verified same-turn).
- **Dirt-errata authoritative command** (`acaa1ca`): `git status --porcelain | grep -c '^ M'` == 0 — expected post-landing; at intake (trio in flight) it reads 3 — do not re-type the row as "3" at the seat; re-verify the trio's landing.

---

## §9 — Discipline + stamp

Zero-build: no make/ninja/run.sh/preview/binary. Committed reads only (`git show HEAD:` / `git ls-tree` / `git status --porcelain`); working tree never read as source; sibling trio NEVER read/staged/touched; in-flight sibling docs cited read-only, never staged or touched; submodule gitlink `8369a016f` untouched, checkout never touched; own-path add exactly `docs/p3-t2-wakeprep-1.md`; no -A/amend/push/kanban; disc paths never printed; local_assets path-class only; Scott Lowry identity. Claims==stat: docs/p3-t2-wakeprep-1.md (1 file).

---

## T2-CHAIN-1 stamp (2026-12-02, append-only, ZERO-BUILD)

**Authority chain (cited, not re-derived; all shas ancestor-of-HEAD same-turn):** this doc wakeprep `1bade09` (`docs/p3-t2-wakeprep-1.md`) · fixprep `dcf8300` (`docs/p3-t2-fixprep-1.md` — FIX rows 3/5/7/8/9 + EV-2 diff table) · dispatch-pack-2 refresh stamp `034fe1c` (`docs/p3-dispatch-pack-2.md` — landed, baseline dirt-shape refresh, fire-time HEAD `51b8e58`) · `b21b669` P3-RC-RESEAT-2 (landed — reseat seat). All verified ancestor same-turn (`git merge-base --is-ancestor` → YES).

**Fixed read-order for the T2 seat (at landing HEAD, after this stamp):**
1. **This doc §2 paste-ready GOAL** (dispatch-gate inline — do NOT paste before the gate rows are met) + §3 VERIFY-NOW block + §4 conditional rows (LANDED → dispatch T2 / STOPPED AGAIN → T2 PARKED).
2. **`docs/p3-t2-fixprep-1.md` §1 FIX rows 3/5/7/8/9** (pre-typed authority for T2's E1 — rows READY, no BLOCKED, no trio targets) + **§2 EV-2 diff table** (line 3 RETYPES to `update_menu_cursor()`; 7/8 body lines SURVIVE).
3. **Cited sheets by path, in order:** `docs/p3-t2-seat-brief-1.md` (`49c7d30` — authority; SEAT 4 T2 FULL, E1+E2 typ2/cap4, HARD CAP 50 min, PARTIAL-at-cap) → `docs/p3-t2-hunkretype-1.md` (`8ced82e` — SUPERSEDES t2-arm card `25ed29d`; refresh `4464d77` historical) → `docs/p3-t2-presheet-1.md` (§9 merged law — sole T2 authority on conflict; §9.1/§9.2 corrected texts verbatim) → `docs/p3-t2-consolidate-1.md` (`acaa1ca` — post-landing consolidation) → `docs/p3-meter-ledger-1.md` ERRATA-7 (post-reseat meter values) → mkfix-card `58816c2` (CARD-READY-FOR — absorbed INTO T2's event, ONE-FOR-ONE bringup.mk lines 65-66, never standalone).

**Contradiction adjudication vs live HEAD (`58385b6`, post-`b21b669` landing — disclose, never rewrite landed text):**
- *Dirt/untracked state* — BOTH docs (wakeprep §8/row 21-22 at write-step `de3f8d3`; fixprep §4 at write-step `0ebe301`) cite 3 M dirty trio files + 6 untracked (5 build/ dirs + `scratch/`) + 0 staged. Live HEAD reads **0 M** (trio committed via `b21b669` — `gx_menu_dl.h` blob `d90e6643`, `gx_menu_driver.cpp` blob `03545b9d`, `preview.sh` blob `20404df3` — never read the working tree as source) + **6 untracked** (5 build/ dirs + `scratch/`). STALE-BY-LANDING — expected, disclose not fix.
- *Meters* — wakeprep's baked post-reseat values vs live HEAD: RB_CANARY_MAX **12** @`:57` ✓ · CHECK file-grep **9** ✓ · spawn_canary **13 lines / 12 calls** ✓ (12 calls via `grep -oE 'spawn_canary\([0-9]'`) · A88C5A36FCE92E31 **≥1** ✓ (live 2) · `gx_menu_driver.cpp` lines: wakeprep says **615**, live is **616** (file ends `... return 0;\n}\n`) — off by one, disclose not retype · menu preview **19/19** (landed commit message `b21b669`: "19/19 + run.sh rc=0") · driver 42/41 ✓ · hg3 64/63 ✓ · waiver `93f0e5fa` ✓ · gitlink `8369a016f` ✓.
- *Needles (fixprep §1/§3 vs live HEAD)* — presheet doc unchanged between `0ebe301` and HEAD (`git diff 0ebe301..HEAD -- docs/p3-t2-presheet-1.md` = 0); needles hold: row 3 `n > 0x200000` count 1 ✓ · row 5 `not a GVMH archive` count 1 ✓ · row 7 anchor `uint64_t hf = t2_fnv1a64(b, n);` sheet 2 ✓ · row 8 anchor `unsigned long hdr = b[4]` sheet 2 ✓ · row 9 T2-S1/S2 needles (exact §3.2-hunk strings) 1 each ✓ · `bound-by-name == 21` 1 ✓ · prs_support.cpp `s32 pso_bringup_run_prs` count 1 ✓ · `title_scene_instance` host/** grep 0 ✓ (EV-4 gap real — T2 ADDS the def; T3 drops its own). Fixprep's "3 M trio NOT committed" citation is stale-by-landing; its needle state is valid at live HEAD.
- *Dispatch-gate observation (not re-derived)* — `b21b669` (P3-RC-RESEAT-2) message carries `19/19` + `run.sh rc=0` but NOT `verify_failures=0` verbatim. Wakeprep §3 landing-message gate (rcprime §1) requires all three gate rows; per §5 row 4 the seat must NOT dispatch on an unproven message — this is disclosed for the T2 seat, not adjudicated here. T2 dispatch remains PARKED-until-gate; this stamp is paper-only and is NOT a go/no-go.

**Seat-intake:** both docs present at HEAD and self-named — `docs/p3-t2-wakeprep-1.md` (`1bade09`, `# P3-T2-WAKEPREP-1 — T2 wake-fire prep`) and `docs/p3-t2-fixprep-1.md` (`dcf8300`, `# P3-T2-FIXPREP-1 — T2 FIX rows 3/5/7/8/9 pre-typed`); this stamp is the chain-1 append.

*Claims==stat: docs/p3-t2-wakeprep-1.md (1 file, append-only).*
