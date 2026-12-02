# P3-RC-PLAYBOOK-1 — R-c landing playbook (integrator next-wake runbook; ZERO-BUILD)

**Status: PLAYBOOK-READY.** This doc pre-computes BOTH R-c landing scenarios so the T2 seat dispatches with zero discovery minutes after R-c's completion message lands. Authored 2026-12-01 at live HEAD `593bc64` (re-resolved same-turn at write). ZERO-BUILD: no make/ninja/run.sh/preview/binary, no build/ writes. Committed reads `git show HEAD:` / `git log` / `git ls-tree` only; working tree never read as source; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched; sibling docs cited read-only, never staged or touched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity.

**Provenance (all cited shas ancestor-verified YES same-turn at `593bc64`):**
- `docs/p3-rc-hunkretype-1.md` @`4a4efc3` (R-c brief hunk re-derivation — 51 STANDS / 18 RETYPED / 1 NOTE; steer-priority ERRATA ROW: 0.4964 ≥1 SUPERSEDED by 4-gate fingerprint set (a)-(d))
- `docs/p3-wake-cards-45-1.md` @`b4f8aed` (LANDED this session — 4 wake-cards, 49 VERIFY-NOW-PASSED + 19 EXPECTED-AT-LANDING + 7 SUPERSEDES errata rows; cite b4f8aed, NOT IN-FLIGHT)
- `docs/p3-filemap-1.md` @`282a817` (per-file landing map rows 3-9; T2/T3 gen same-needle :61+:122, BK/T4 preview.sh :54-55, T6a/T4 dl.mk adjacent, T2/T3 seam adjacent; §6 BK CHECK-49 flag)
- `docs/p3-canary-ladder-1.md` @`611403f` (RB_CANARY_MAX 7→8→12 ladder; file-grep ≠ run.sh meter law)
- `docs/p3-mkfix-card-1.md` @`58816c2` (bringup.mk :65-66 stale "99"→"2924" comment fix; CARD-READY-FOR T2)
- `docs/p3-t2-arm-1.md` @`25ed29d` (T2 arm card — fires at R-c landing)
- `docs/p3-t2-hunkretype-1.md` @`8ced82e` (109 rows: 80 STANDS / 11 MOVED / 16 SEAT-TIME-DUE / 2 informational; M1-M11 retypes)
- `docs/p3-rc-t2-arm-refresh-1.md` @`4464d77` (4464d77 refresh — E-1..E-3b errata; historical vs 8ced82e)
- `docs/p3-rc-seat-brief-1.md` @`935b38a` (R-c brief; P1-P13 preconditions; P7 0.4964 stale — superseded)
- `docs/p3-rc-consolidate-1.md` @`7280ea9` (over 7280ea3 — E-3: 7280ea3 invalid)
- `docs/p3-t2-seat-brief-1.md` @`49c7d30` · `docs/p3-t2-consolidate-1.md` @`acaa1ca` · `docs/p3-t2-presheet-1.md` (SOLE T2 authority for §9+§10)
- `docs/p3-wake-pack-1.md` §9.2 row 4 (T2: 50 min cap, typ 2 / cap 4 events; t2 §9.7 supersedes §8 row-4 2/3)
- `docs/p3-sync-draft-1.md` @`88edd5c` · `docs/p3-wakepack-97-stamp-1.md` @`6d10938` · `docs/p3-e1-polarity-errata-1.md` @`6d10938` · `docs/p3-race-errata-2.md` @`2772a0e` (incidents 1-3)
- Waiver value `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` disclosed as waiver-LAW value, never ancestor-claimed.

**Headline disclosure (live HEAD `593bc64`):** R-c is NOT landed (`RB_CANARY_MAX` == 8 @:57, `A88C5A36FCE92E31` == 0, `^P3-RC-RESEAT` anchored subject grep == 0 — verified same-turn). a3-fix E1+E2 LANDED (`3f453c7` menu :57 7→8 + `aad13b8` driver :919 +7, comment-only, 1787L). a3-fix gates (a)-(d) all PASS at HEAD (verified same-turn): midpt 1 / 0.4821 1 / E2 msg 0.2625×2+0.6851×2 / owner-verified-midpoint 1; `0.4964` == 0 (SUPERSEDED — do NOT STOP-branch on it). Menu 471L; spawn 9 lines/8 calls; file-grep CHECK 8/7; driver 42/41 UNMOVED; hg3 64 label/63 truth; g9_log[256]==1 @:28 (T3-unlanded marker); trio rows :161-163 byte-exact (grep 4); 0 M dirt; waiver `93f0e5fa`; gitlink `8369a016f`.

---

## [SCENARIO A] — R-c LANDED (R-c's completion message lands)

### A.1 — Verify block (all rows; verdict labels per row)

Paste into the integrator's wake receipt. VERIFY-NOW rows = re-verified at live HEAD `593bc64` this turn; EXPECTED-AT-LANDING rows = stated from the owning arm card, never fabricated.

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                             # <L> — record in wake receipt (live 593bc64)
git rev-list -1 --grep='^P3-A3FIX-E2' HEAD                                       # expect aad13b8… (4a4efc3 anchored-grep fix, S5; SUPERSEDES rc-arm row-2 tip-position gate)
git log -1 --format=%s | grep -c '^P3-RC-RESEAT'                                 # expect 1 at R-c landing (anchored ^P3-RC-RESEAT — M2/8ced82e + E-3b; loose fallback returns doc commits — DO NOT use)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'midpoint (TI 0.2763'       # expect 1 (gate a); live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4821'                   # expect 1 (gate b); live 1 — VERIFY-NOW-PASSED
git log -1 --format=%B aad13b8 | grep -oE '0\.2625|0\.6851' | sort | uniq -c   # expect 2 each (gate c, grep -oE NOT -c — S4 rotten-row fix); live 2/2 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'owner-verified board tile-pair midpoint'  # expect 1 (gate d); live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4964'                   # expect 0 — SUPERSEDED by gates (a)-(d) (4a4efc3 §1; BK-P6 same rot); MUST-NOT-FIRE; live 0 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'                       # expect RB_CANARY_MAX 12 at R-c landing (P6 content gate); live 8 (a3-fix-only) — EXPECTED-AT-LANDING
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('                   # expect 9 (8 pre-R-c + 1 chrome-page fnv CHECK = 14/14 legs); live 8 — EXPECTED-AT-LANDING
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'spawn_canary('            # expect 13 lines / 12 calls (1 sig + 12 calls); live 9 (1 sig + 8 calls) — EXPECTED-AT-LANDING
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'         # expect >=1 (chrome-page CHECK, R-c §8.1 page anchor); live 0 — EXPECTED-AT-LANDING
git show HEAD:docs/p3-rc-prep-1.md | grep -c 'A88C5A36FCE92E31'                # expect >=1 in rc-prep page cite (paste-proxy anchor); live 1 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('                   # expect 42 naive UNMOVED (CA-A3-1, MUST-NOT); live 42 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('             # expect 41 call-site-anchored; live 41 — VERIFY-NOW-PASSED
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('                  # expect 64 label UNMOVED (Δ0); live 64 — VERIFY-NOW-PASSED
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # expect 63 truth; live 63 — VERIFY-NOW-PASSED
git show HEAD:docs/p2-seq9-datum-1.md | sed -n '161,163p'                        # trio byte-exact :161-163 — composite c5dbc75d…/18011 B · capture d5ede9bb…/29799 B · canvas 0da56e92…/12082 B; live byte-exact (grep 4) — VERIFY-NOW-PASSED
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                       # expect 93f0e5fa (v8-batch only; any other => waiver law => STOP); live 93f0e5fa — VERIFY-NOW-PASSED
git ls-tree HEAD external/pso-decomp                                              # expect 8369a016f… (MUST-NOT move); live 8369a016f… — VERIFY-NOW-PASSED
git status --porcelain | grep -c '^ M'                                            # expect 0 (dirt-errata authoritative command, acaa1ca); live 0 — VERIFY-NOW-PASSED
```

**Meters (exact integers, never file-grep substitutions — ledger §0 law: file-grep ≠ run.sh meter):**
- RB_CANARY_MAX 12 @:57 (live 8 — post-R-c expectation; :57 same-line in-place edit)
- menu run.sh printf 14/14 (13 pre-R-c + 1 chrome-page fnv CHECK; NOT runnable zero-build — §0 law proxy = file-grep 8→9, canary row, per ERRATA-6)
- spawn_canary 13 lines / 12 calls (live 9/8; post-R-c: ids 1–12, ids 9–12 = CA-R1..4, rc 9,9,9,2; bogus id 13 → rc=2)
- A88C5A36FCE92E31 ≥1 in rc-prep (live 1; page cite paste-proxy) + menu ≥1 at landing
- driver 42 naive / 41 call-site UNMOVED (live 42/41 — VERIFY-NOW-PASSED)
- hg3 64 label / 63 truth UNMOVED (live 64/63 — VERIFY-NOW-PASSED)
- trio :161-163 byte-exact (live grep 4 — VERIFY-NOW-PASSED)
- gitlink `8369a016f…` (live — VERIFY-NOW-PASSED)
- waiver `93f0e5fa…` (live — VERIFY-NOW-PASSED)
- 0 M dirt (live 0 — VERIFY-NOW-PASSED)
- g9_log[256]==1 @:28 (live — T3-unlanded marker; STANDS; [512]==0)
- oldpol 4 hits (clut.h fn def + 2 callsites + 1 comment) (live 4 — VERIFY-NOW-PASSED)
- 0.4964 == 0 (live — SUPERSEDED, MUST-NOT-FIRE)

**Deviation rule:** E2 actuals vs TI 0.2625 / CANARY 0.6851 — deviation >0.005 on either leg => NO DISPATCH, escalate (5913b8b §1 branch B). Trio sha moved without explicit landing-msg declaration => §4 row 4, stop-12. A88C5A36 already == 1 at intake => R-c already landed => stop, escalate.

### A.2 — Full paste-ready T2 seat GOAL block

Paste this verbatim into `delegate_task` as the GOAL (self-contained; no context block needed beyond the delegation scaffolding):

```
Execute docs/p3-t2-seat-brief-1.md (49c7d30) VERBATIM at landing HEAD — brief = authority; SEAT 4 T2 FULL, E1+E2 typ 2 / cap 4 events (wake-pack §9.2 row 4, t2 §9.7 supersedes §8 row-4 2/3), HARD CAP 50 min, PARTIAL-at-cap with NOT-seat-ready rows. Post-landing consolidation per docs/p3-t2-consolidate-1.md (acaa1ca — SUPERSEDED-BY docs/p3-t2-hunkretype-1.md (8ced82e) retypes; arm card docs/p3-t2-arm-1.md (25ed29d) grammar-fixed per 4464d77/8ced82e — anchored '^P3-RC-RESEAT' subject (M2/M9), dispose target 7280ea9 (M10), waiver 93f0e5fa (M4/M8), 4-file add list (M11: gen_ladder9_trial.py + ladder9_trial_prelude.h + hg3_trial_seam.cpp + bringup.mk — glue is build/-generated, never committed)). mkfix absorption per docs/p3-mkfix-card-1.md (58816c2) CARD-READY-FOR verdict — ONE-FOR-ONE bringup.mk :65-66 comment lines (stale "99" → "2924", "+ keep-flags" → "+ 1549 RUNTIME-WAIVE types + keep-flags", 544 keep-flags per header STATE line) inside the same battery run, NEVER standalone, run.sh rc=0 same-run (never apply without it). T2/T3 collision rows stated as T2-first law (filemap 282a817 §collision-summary): gen_ladder9_trial.py :61 append + :122 insert-before (SAME NEEDLE — T2 owns title_scene_instance def, EV-4; T3 stacks AFTER T2's block, drops its own def row); hg3_trial_seam.cpp H3a :44 (silent counters) vs T3 H7 :41 (g9_title_ctor pair) adjacent, H3b :136 (P9_LD wrapper+loader body) vs T3 H8 :182/H9 :186/H10 :185 below — T3 re-anchors needle-not-line post-T2; ladder9_trial_prelude.h H2 :135 insert-after (T2 carrier block) vs T3 H4 :99-100 above / H5 :167 below — T3 H5 re-anchors post-T2; glue via generator, never hand-edit (T2 owns the def; fnv re-cert at each landing). T2 consumes ZERO canary ids (§5 pin law). Gate: banner/S1/S2/bound-1/walk-end receipt legs + two-source fnv 0xFC1F1EB79CB71A66 repo-prime (live constant, runtime SEAT-TIME-DUE); g9_log[256]==1 T3-unlanded marker (STANDS); era-pin move at seat = STOP (bump HELD for #432); hg3 64/63 label/truth Δ0 (zero CHECK adds); driver 42/41 UNMOVED; menu 14/14 post-R-c.
```

### A.3 — delegate_task context block (~10 lines — wrap the GOAL above)

```
Role: SEAT 4 T2 FULL (synth title receipts) — R-c just landed (trigger fired).
Authorities (re-resolve at wake; use wake values if shas moved): brief docs/p3-t2-seat-brief-1.md (49c7d30) + consolidate docs/p3-t2-consolidate-1.md (acaa1ca) + arm docs/p3-t2-arm-1.md (25ed29d, grammar-fixed per 4464d77/8ced82e) + presheet docs/p3-t2-presheet-1.md (§9+§10 SOLE T2 authority).
Verify before typing: anchored '^P3-RC-RESEAT' subject grep == 1; RB_CANARY_MAX 12 == 1; A88C5A36FCE92E31 >= 1; menu 14/14 printf + file-grep 9; driver 42/41 UNMOVED; hg3 64/63 UNMOVED; trio :161-163 byte-exact; waiver 93f0e5fa; gitlink 8369a016f; 0-dirt.
Synth pair present on disk (title_synth.gvm + title_synth.slices.json) — ABSENT ⇒ STOP, never fabricate.
Discipline: zero builds before typing (ZERO-BUILD reads only; builds/run.sh at the seat's existing event); committed reads via git show HEAD: only; working tree never read as source; submodule checkout untouched; no -A/amend/push/kanban; own-path add exactly the 4 code files + landing receipt doc; Claims==stat: the 4 files + receipt (never glue).
Hard cap: 50 min seat wall-clock → PARTIAL with NOT-seat-ready rows; typ 2 / cap 4 events.
Stop rows: R-c unlanded/stopped (anchored subject grep == 0 / RB_CANARY_MAX != 12) ⇒ PARKED; synth pair absent ⇒ STOP; era-pin move ⇒ STOP; moved undeclared pin (trio/gitlink/waiver/L9 fnvs/supply goldens) ⇒ STOP-census; regen GUARD-miss ⇒ STOP (never retype blind); g9_log 256→512 flip at intake ⇒ T3-out-of-order ⇒ STOP.
Escalation: waiver/pin/order-law class => do NOT absorb — escalate to Scott verbatim (see Scenario B).
```

---

## [SCENARIO B] — R-c STOPPED/PARTIAL (R-c's completion message lands as a stop-datum)

### B.1 — Parse-the-stop-datum checklist (in order)

1. **Which stop class?**
   - **Hunkretype row** (old-side needle drift, line-cite shift, rotten fingerprint — the P7 0.4964 class): the failure is a typing-input defect, not a seat defect. Owner: `docs/p3-rc-hunkretype-1.md` @`4a4efc3` (51 STANDS / 18 RETYPED / 1 NOTE) + `docs/p3-t2-hunkretype-1.md` @`8ced82e`. Fix = retype doc, not seat re-dispatch.
   - **Brief row** (P1-P13 precondition fail — e.g. P7 0.4964 stale, P8 spawn/A88C5A36 mismatch, P10/P11 drift): owner = `docs/p3-rc-seat-brief-1.md` @`935b38a` P-rows + `docs/p3-rc-consolidate-1.md` @`7280ea9`. Re-verify anchored greps at the true HEAD (never from memory); the STOP-branch wants describe COMMITTED code (brief §8.5).
   - **Arm row** (arm card row-1/2/3 fail — anchored `^P3-RC-RESEAT` subject grep == 0, RB_CANARY_MAX != 12, A88C5A36 == 0): owner = `docs/p3-rc-arm-1.md` @`10ee3ac` + `docs/p3-rc-t2-arm-refresh-1.md` @`4464d77` (E-1..E-3b; SUPERSEDED-BY 8ced82e) + `docs/p3-wake-cards-45-1.md` @`b4f8aed` §1. DISPOSE per `docs/p3-rc-consolidate-1.md` @`7280ea9` (7280ea3 invalid — E-3). Never use the loose fallback pattern (`git log --oneline -30 | grep -m1 -iE 'P3-RC-SEAT|R-C.*SEAT'`) — it returns non-R-c doc commits (E-3b).
   - **Consolidate row** (post-landing consolidation mismatch): owner = `docs/p3-rc-consolidate-1.md` @`7280ea9`.
2. **Which authority to re-strike?** hunkretype rows → the RETYPE-SHEET (a retype doc lane, not a seat); brief rows → the brief (re-anchored needle-not-line, never line numbers); arm rows → the arm card (anchored subject grep + content-gate); consolidate rows → the consolidate (dispose target 7280ea9).
3. **Stop-datum receipt**: record verbatim greps (`git rev-parse --short HEAD`, the failing command + its output, the row that failed) in a stop-datum commit — one commit, own-path, citing the failing grep verbatim. Never type around a failed row.

### B.2 — Rebuild-loop entry rules

- **Fix sheet lane FIRST** — a retype/errata doc lands before any seat re-dispatch. The retype-sheet is a paper lane; the seat does not re-dispatch atop an unretyped brief.
- **Seat re-dispatch ONLY with RETYPE-SHEET landed** — re-verify the anchored greps at the re-dispatch HEAD; the arm card's §1 rows must all pass (or be EXPECTED-AT-LANDING); the 4464d77 refresh + 8ced82e retypes must be reflected in the seat's typing.
- **No variant sweeps — 10-iteration bail law** (AGENTS §4): if the retype-sheet or seat does not progress in ~10 iterations, stop, record findings as a doc/comment, hand back rather than sweep variants hoping one sticks.
- **Never re-type from era-peek** — the E6 table (sole regen authority) and the seat-time re-grep (stop-8/P13 needle-not-line) govern; never trust line numbers, always re-grep the needle.
- **Partial at cap** — HARD CAP 20 min; commit PARTIAL at cap with NOT-seat-ready rows named; never silently complete.

### B.3 — Escalation line for Scott (waiver/pin/order-law class)

If the stop is a waiver/pin/order-law class — waiver sha ≠ `93f0e5fa…` (d4382fcd ⇒ v8 unlanded ⇒ STOP; any other ⇒ waiver law §6) / gitlink moved / trio sha moved undeclared / order-law breach (T2 or T3 landed before R-c; g9_log 256→512 flip at intake; T3 out of order) / E2 deviation >0.005 on either leg / synth pair absent — **do NOT absorb it. Escalate verbatim:**

```
Scott — R-c stop-datum: <row> <grep verbatim> — this is a waiver/pin/order-law class (<which>). Per fleet law this is not absorbable by a fix-sheet lane; per 5913b8b §1 branch B / dd560ff §2 zero-pin-move promise / §4 stop-12, escalate. No seat re-dispatch until this is adjudicated.
```

Escalation routes: waiver law §6 → Scott OK only; order-law breach → integrator chain-halts-at-R-c (T2/T3 parked); E2 deviation >0.005 → 5913b8b §1 branch B (no dispatch of R-c, hence none of T2).

---

## [BOTH] — consolidation reminders queued for the next integrator push

1. **Sync-draft application decision** — `docs/p3-sync-draft-1.md` @`88edd5c` (PARTIAL, adopted byte-verbatim, apply-gated): post-E2 README/STATUS 1-for-1 edit draft (R1–R5 rows: L22-24 old-polarity block, L72 logo-row polarity prose, L210 STATUS A3-fix-in-flight prose, + arm-card count row). Integrator decides apply-or-hold at consolidation; do NOT apply from this lane; re-apply every host-facing row at the R-c landing HEAD (verify :57/:454/spawn/A88C5A36/hg3/g9_log/driver there) before treating any row as applied.
2. **§9.7 paste (6d10938)** — `docs/p3-wakepack-97-stamp-1.md` @`6d10938` (pre-drafted append block, integrator paste-gated): integrator pastes the 9.7 block into `docs/p3-wake-pack-1.md` (append-only, own-path commit) and records it; the block carries (1) a3-fix E1+E2 LANDED status, (2) arm-card fill state, (3) 0.4964 stale-expectation correction. Paste-gated — do NOT paste from this lane.
3. **Race-errata incidents 3-4 append re-issuance held-by-gate** — `docs/p3-race-errata-2.md` @`2772a0e` records incidents 1-3 (`521b458` bk-arm sweep / `930b86c` waiver-audit sweep / `215d524` t6b-arm sweep; append landed 2772a0e). Incident 4 is NOT yet recorded; the append re-issuance for incidents 3-4 is HELD by the integrator gate — do NOT issue from this lane; the integrator re-issues the append at its own gate.
4. **Polarity stamps (deleg on m5u now)** — `docs/p3-e1-polarity-errata-1.md` @`6d10938` (adopted): 47 rgb5a3-mentioning docs classified; CONVICTED-POLARITY STAMP work is a follow-up stamp lane (§2 stamp-work list), delegated on m5u now. Not this lane's work; cite the errata doc, do not re-derive.
5. **BK §6 flag (future wake)** — `docs/p3-filemap-1.md` §6 flag: BK H5 7-SKIPPED-CHECK question (brief §4.3 "driver total stays 42" vs §5 "7 SKIPPED legs reuse CHECK(1,…)" — 7 new naive CHECK( call-sites if real; 42→49 unless wrapped). NOT adjudicated; BK seat must machine-count at its seat HEAD (P9 stop-7: driver CHECK ≠ 42 ⇒ STOP-with-datum). Neither BK nor T6a is stop-grade (BK-TYPES-NOT-CLEAN / T6A-TYPES-NOT-CLEAN — seat-time re-grep governs).

---

## Counts + verdict

- **Verify block:** 21 command rows (15 VERIFY-NOW-PASSED at `593bc64` + 5 EXPECTED-AT-LANDING + 1 informational HEAD-record row) — pasted above, outputs shown.
- **Meters:** 12 exact rows (RB_CANARY_MAX 12/:57, menu run.sh 14/14, spawn 13/12, A88C5A36 ≥1, driver 42/41, hg3 64/63, trio :161-163 grep 4, gitlink, waiver 93f0e5fa, 0-dirt, g9_log[256]==1, oldpol 4) — exact integers, file-grep ≠ meter law reaffirmed.
- **Scenario A:** verify block + paste-ready T2 GOAL block + delegate_task context block (~10 lines) — all pre-computed.
- **Scenario B:** 3-part checklist (classify → re-strike → rebuild loop) + escalation line for Scott — pre-computed.
- **BOTH:** 5 consolidation reminders queued for the next integrator push — pre-computed.
- **Verdict:** PLAYBOOK-READY — both scenarios pre-computed, all cites re-verified at live HEAD `593bc64` same-turn.

*Claims==stat: docs/p3-rc-playbook-1.md (1 file)*
