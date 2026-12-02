# P3-RESEATV2-BRIEF-1 — reseat-v2 seat dispatch brief (ZERO-BUILD)

**Write-step HEAD:** `2c6f58e` (re-resolved same-turn at write; commit-step re-resolved same-turn at commit). Branch `main`. ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; committed reads (`git show HEAD:` / `git ls-tree` / `git log` / `git status --porcelain` / `git diff`) only; working tree never read as source beyond the read-only dirty-trio diff spot-check in §2; the 3 sibling-owned trio files (`host/gx/dl/gx_menu_dl.h` / `host/gx/dl/gx_menu_driver.cpp` / `host/gx/preview/preview.sh`) are NEVER staged, NEVER touched, never edited — the seat itself commits exactly the trio at landing; submodule gitlink `8369a016f…` ls-tree same-turn, checkout untouched; in-flight sibling docs untouched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity.

**Scope:** pre-type the reseat-v2 seat dispatch brief so the seat fires verbatim the moment the CA-R3 adjudication card (`docs/p3-car3-adjudicate-1.md`, subject `^P3-CAR3-ADJUDICATE`) lands. The trio is dirty mid-seat (R-c' payload + the 579217b retype edits — 3 M live); this doc does NOT touch it, stage it, or commit it.

**CRITICAL DISCLOSURE (read first):** the reseat seat has ALREADY stopped once — commit `579217b` (P3-RC-RESEAT-1 STOP — PARTIAL) is the latest `P3-RC-RESEAT-1`-anchored subject. The 7 g_want PACK substitutions + CA-R3 re-anchor were applied to the trio; menu **18/19** (only FAIL leg CA-R3 rc=4 want 9, `'PRESENTED CORRECT — gate has NO teeth'`), 0 MISMATCH rows, 24/24 exact readback PASS, stats verify_failures=0, run.sh rc=0 — but **the reseat is NOT landed**: 19/19 NOT achieved, CA-R3 plant is structurally toothless under the landed segment law (segment records texgen at call time; plant fills slot 0 AFTER LIST-C records texgen=0), trio left dirty. **Do NOT dispatch the reseat-v2 seat before the CA-R3 adjudication card lands.** This brief exists so the seat can fire verbatim at that landing.

---

## §1 — Preconditions as FACTS (live at write-step HEAD `2c6f58e`)

1. **Engine landed:** `2082ffb` (P3-RD-MULTIBIND-1 — per-display-list-call segment table + generation-keyed texture store). Anchored grep: `git log -1 --format=%h --grep='^P3-RD-MULTIBIND-1'` → `2082ffb`.
2. **7 retyped g_want rows APPLIED in the dirty trio driver** (per 579217b): `git diff -- host/gx/dl/gx_menu_driver.cpp | grep -c 'g_want'` == 11 (anchored `^[+-].*g_want` == 10); spot-check `PACK(0,238,255,219)` (G-C2 TR corner, 146,326) present in the diff; menu 18/19 (only FAIL leg CA-R3), 0 MISMATCH rows, 24/24 exact readback PASS, stats `vtxdesc_cmds=3 dl_calls=3 verts=100 tris=50 verify_failures=0`, page-fnv A88C5A36FCE92E31 PASS, non-menu delta-zero (dl rc=0 / logo 13/13 / logo-genuine 13/13 / frames-genuine 24/24 / run_window.sh rc=0 / run.sh rc=0 15 EXIT=0 greps / 14 distinct legs).
3. **CA-11 hunk = only remaining code delta.** The 7 g_want rows + CA-R3 re-anchor are already in the dirty trio; the only code delta left is the CA-11 hunk from the CA-R3 adjudication card. The seat reads the hunk from `docs/p3-car3-adjudicate-1.md` — see §3 FILL-BY-LANDING slot.
4. **Trio stays dirty payload** — the 3 modified files (`gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh`) remain dirty in the working tree until a clean landing commits them; never read as source for verify rows beyond the read-only diff spot-check, never staged by this paper lane.
5. **Holds:** waiver `93f0e5fa` (committed `host/bringup/waiver-header.sha256`), gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` (`external/pso-decomp`), trio-capture pins (c5dbc75d…/18011 B · d5ede9bb…/29799 B · 0da56e92…/12082 B — STABLE, never retype).

---

## §2 — VERIFY-NOW block (anchored greps; all rows exact commands; verdict labels per row)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                              # <L> — record in wake receipt
# engine landing gate (must be PASS at wake):
git log -1 --format=%h --grep='^P3-RD-MULTIBIND-1'                                # expect 2082ffb
# reseat-v2 seat trigger gate (must be EMPTY at wake — no P3-RC-RESEAT-2 has landed yet):
git log -1 --format=%s | grep -c '^P3-RC-RESEAT-2'                                 # expect 0 at tip
# reseat-1 stop-datum gate (non-tip; do NOT dispatch against it):
git log -1 --format=%s --grep='^P3-RC-RESEAT-1'                                     # expect 579217b (STOP — PARTIAL)
# RB_CANARY_MAX @:57 (committed HEAD is 8; dirty trio carries 12 — EXPECTED-AT-LANDING 12):
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'                         # expect '#define RB_CANARY_MAX 8'
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'RB_CANARY_MAX'               # expect 1 (committed)
# g_want retyped spot-check (dirty trio — read-only diff; anchored, never staged):
git diff -- host/gx/dl/gx_menu_driver.cpp | grep -c 'g_want'                        # expect 11 unanchored / 10 anchored ^[+-].*g_want
git diff -- host/gx/dl/gx_menu_driver.cpp | grep 'PACK(0,238,255,219)'              # expect 1 (G-C2 retype row present)
# waiver + gitlink hold gates:
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                         # expect 93f0e5fa
git ls-tree HEAD external/pso-decomp                                               # expect 8369a016f…
# dirt gate (trio stays dirty at wake — expect 3 M, sibling-owned, never staged):
git status --porcelain | grep -c '^ M'                                             # expect 3 (trio only)
```

**Landing-message gate:** the `P3-RC-RESEAT-2` commit message MUST carry verbatim — (1) the adjudication-stated menu count (default 19/19, `== gx_menu R-a+R-b+R-c: 19/19 PASS ==`) · (2) `verify_failures=0` (stats line) · (3) `run.sh rc=0` (same run). If absent, do NOT trust the landing — re-grep the commit's own files, do NOT dispatch the follow-on triggers.

**Live reality at HEAD (`2c6f58e`):** the 579217b STOP-datum message carries `18/19` (CA-R3 FAIL) — gate row 1 FAILS at wake; rows 2 (verify_failures=0 ✓) and 3 (run.sh rc=0 ✓) hold per the stop-datum. **Do NOT dispatch the reseat-v2 seat before the CA-R3 adjudication card lands.**

---

## §3 — Seat GOAL (paste-ready; do NOT paste before the dispatch gate is met)

**Dispatch gate:** the CA-R3 adjudication card (`docs/p3-car3-adjudicate-1.md`, subject `^P3-CAR3-ADJUDICATE`) is LANDED (anchored grep == 1 at tip) AND the §2 VERIFY-NOW block is PASSED.

> Execute this brief VERBATIM at the CA-R3-adjudication-landing HEAD — brief = authority; the trio is the R-c' payload + retype edits (3 M, sibling-owned, NEVER read as source for verify rows, NEVER staged before the seat's own commit); ZERO-BUILD discipline until the seat's own run.
>
> **FILL-BY-LANDING slot (never fabricate):** the one doc+section the seat reads for the CA-11 hunk is **`docs/p3-car3-adjudicate-1.md`, the CA-11 hunk spec section (section pointer to be filled at landing — the card is NOT LANDED at this brief's authoring; subject grep `^P3-CAR3-ADJUDICATE` == 0 at `2c6f58e`). The seat MUST read that section and apply that hunk verbatim; if the card is absent, do NOT fabricate spec text — STOP and report the missing card.**
>
> 1. Read the CA-11 hunk from the adjudication card (FILL-BY-LANDING slot above); apply it to `gx_menu_driver.cpp` (and any other trio file the card names — the 579217b READY line: no new hunks to `gx_menu_dl.h` or `preview.sh` unless the card says otherwise).
> 2. Build: `make -f host/gx/dl/gx_dl.mk all menu`.
> 3. Preview: `sh host/gx/preview/preview.sh menu 1` (via the preview.sh subject — see §4 FAIL-CLOSED).
> 4. Expect: **19/19** (or the adjudication-stated new count) — **0 MISMATCH**, `verify_failures=0` (stats line), page-fnv A88C5A36FCE92E31 PASS; non-menu delta-zero subjects (dl/logo/logo-genuine/frames-genuine) + `run_window.sh` + `run.sh` rc=0 (15 EXIT=0 greps / 14 distinct legs).
> 5. One commit: **`P3-RC-RESEAT-2`**, explicit pathspec over exactly the trio (`host/gx/dl/gx_menu_dl.h` / `host/gx/dl/gx_menu_driver.cpp` / `host/gx/preview/preview.sh`) — never `-A`, never other paths, no amend.

---

## §4 — FAIL-CLOSED clause (verbatim)

> genuine/menu suite legs run ONLY through host/gx/preview/preview.sh subjects, which export the gitignored local_assets env (GX_MENU_FON etc.); direct binary launches fail CLOSED by design — a missing-asset failure is NOT a code regression, rerun via the subject, never stop the seat on it.

---

## §5 — STOP branches + caps

- **MISMATCH-remains** (any MISMATCH row after the CA-11 hunk lands) → sheet-dispute datum; STOP and write the datum (do NOT retype wants beyond the 7 + the CA-11 hunk).
- **CA trip-mismatch** (CA-R3 / CA-11 leg does not trip as the adjudication card specifies) → capture verbatim (PASS/FAIL lines, stderr, rc, want) and STOP with the datum; do NOT loosen the gate or touch wants beyond the card.
- **Non-menu-move** (any non-menu delta-zero subject moves: dl/logo/logo-genuine/frames-genuine/run_window.sh/run.sh) → collision STOP; do NOT land; escalate.
- **6-build cap:** max 6 build invocations per seat (make / preview / non-menu legs); at the cap, commit PARTIAL with explicit NOT-seat-ready rows — never grind past it.
- **45-min cap + minute gates:** typical 2 events / cap 4 (E1 = make + preview menu 1; E2 = non-menu delta-zero battery + run.sh); HARD CAP 45 min — at cap, commit PARTIAL with NOT-seat-ready rows, do NOT dispatch the follow-on triggers.
- **Landing-message gate:** if the `P3-RC-RESEAT-2` message lacks the 3 rows (§2), do NOT dispatch follow-on triggers — re-grep the commit's own files, escalate.

---

## §6 — Post-landing triggers (only at CLEAN `P3-RC-RESEAT-2` landing)

- **[WAKE-Rc-LANDED]** fires **T2** via the 1bade09 GOAL paragraph (`docs/p3-t2-wakeprep-1.md` §2 — paste-ready, dispatch-gate inline, post-reseat meter values baked: RB_CANARY_MAX **12** @`:57` · CHECK file-grep **9** · spawn_canary **13 lines / 12 calls** · A88C5A36FCE92E31 ≥ **1** · `gx_menu_driver.cpp` **615 lines** · menu preview **19/19** · driver 42/41 UNMOVED · hg3 64/63 Δ0 · stats `vtxdesc_cmds=3 dl_calls=3 verts=100 tris=50 verify_failures=0` · waiver `93f0e5fa` · gitlink `8369a016f…`) AND the **runbook** via the `3c45cf9` + `f721b02` AMENDs (14-order stamp runbook, RUNBOOK-AMEND-1/2 corrected pattern + corrected expectation — do NOT fire the runbook before the amends land).

---

## §7 — Discipline + stamp

Zero-build until the seat fires: no make/ninja/run.sh/preview/binary from THIS paper lane; committed reads only; working tree never read as source beyond the read-only diff spot-check in §2; sibling trio NEVER read/staged/touched by this lane; in-flight sibling docs (`p3-t2-fixprep-1.md`, `p3-t3-sliceprediff-1.md`, `p3-postland-anchor-1.md`, `p3-runbook-fold` / `sq-fire` / `intake-refresh` outputs — whichever appear) untouched; submodule gitlink `8369a016f` untouched; own-path add exactly `docs/p3-reseatv2-brief-1.md`; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity. Claims==stat: docs/p3-reseatv2-brief-1.md (1 file).
