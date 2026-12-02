# P3-RCPRIME-CARD-1 — R-c' reseat card (pre-inked; trigger = RD-MULTIBIND-1 landing)

**Write-step HEAD:** `f8ee877` (re-resolved same-turn at write; commit-step re-resolved same-turn at commit). **Trigger status at write-step HEAD: NOT landed** — `git log -1 --format=%h --grep '^P3-RD-MULTIBIND-1'` → EMPTY. This card is pre-inked per the datum's own §3 routing item 2 (R-c' reseating = same seat, after the fix lands); trigger-gated rows are stated EXPECTED-AT-LANDING from the datum, never fabricated.

**ZERO-BUILD** — no make/ninja/run.sh/preview/binary, no build/ writes; committed reads `git show HEAD:` / `git grep HEAD` only; working tree never read as source; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched; sibling docs cited read-only, never staged or touched (staged sibling `docs/p3-bk-checkwrap-1.md` left alone — not mine); no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity; AI-assisted wave, human reviewer/submitter Scott Lowry.

**Provenance:** datum `docs/p3-rc-reseat-datum-2.md` @ `f8ee877` (§1 evidence — 17/19 driver rc=4, CA-9..12 rc 9/9/9/2, chrome-page fnv A88C5A36FCE92E31 PASS, stats vtxdesc=3 dl_calls=3 verts=100 tris=50 verify_failures=1, 14 MISMATCH all-FFFFFFFF; §3 routing — item 1 RD-MULTIBIND lane, item 2 R-c' reseating, item 3 T2-wake errata; §4 RD-MULTIBIND acceptance law — segment table, FIRST segment MTLoadActionClear, later LoadActionLoad, true-teeth witness CA-R3 tripped by the moved bind, not global white); template anatomy `docs/p3-wake-cards-45-1.md` @ `b4f8aed` ([WAKE-Rc-LANDED] §1); pointer-needle grammar `docs/p3-t45-post-land-recheck-1.md` @ `593bc64` (VERIFY-NOW / EXPECTED-AT-LANDING / verdict-line / honest-no-GO posture); T2-handoff source `docs/p3-rc-playbook-1.md` @ `006053b` (Scenario A GOAL block) + `docs/p3-wake-cards-45-1.md` @ `b4f8aed` §1 GOAL line.

**How to use:** the integrator wake runs ONE verify block (all rows pasted as exact commands, verdict labels per row), then pastes ONE GOAL line. A row marked EXPECTED-AT-LANDING cannot be verified before the trigger lands — it is stated from the owning datum, never from live output. A failed VERIFY-NOW row is an errata row in §5 — never silently pass.

---

## §1 — [WAKE-MULTIBIND-LANDED] VERIFY-NOW block (all rows; verdict labels per row)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                             # <L> — record in wake receipt (live f8ee877) — informational
git log -1 --format=%h --grep '^P3-RD-MULTIBIND-1'                              # expect non-empty (the trigger); live EMPTY — EXPECTED-AT-LANDING
git status --porcelain -- host/                                                 # expect EXACTLY the 3 trio paths, all ' M'; live 3 paths (M host/gx/dl/gx_menu_dl.h / M host/gx/dl/gx_menu_driver.cpp / M host/gx/preview/preview.sh) — VERIFY-NOW-PASSED
git ls-tree HEAD external/pso-decomp                                            # expect 8369a016f… (MUST-NOT move); live 8369a016f… — VERIFY-NOW-PASSED
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                     # expect 93f0e5fa (v8-batch, 93f0e5fa-only-else-Scott-OK); live 93f0e5fa — VERIFY-NOW-PASSED
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'    # expect 4 (trio-capture pins :161-163, byte-exact); live 4 — VERIFY-NOW-PASSED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('                  # expect 42 naive UNMOVED (CA-A3-1, MUST-NOT); live 42 — VERIFY-NOW-PASSED (baseline)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('           # expect 41 call-site-anchored; live 41 — VERIFY-NOW-PASSED (baseline)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('                # expect 64 label UNMOVED (Δ0); live 64 — VERIFY-NOW-PASSED (baseline)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # expect 63 truth; live 63 — VERIFY-NOW-PASSED (baseline)
git log -1 --format=%B <RD-MULTIBIND-1 sha> | grep -E '19/19 PASS|verify_failures=0|run.sh rc=0'   # expect all 3 gate rows at landing (quoted below); live: no commit — EXPECTED-AT-LANDING
```

**Meter-line gate (quote-verbatim at landing; fallback):** the RD-MULTIBIND-1 landing message MUST carry, verbatim:

1. `19/19 PASS` (menu preview, post-fix truth — `== gx_menu R-a+R-b+R-c: 19/19 PASS ==`);
2. `verify_failures=0` (stats line, post-fix);
3. `run.sh rc=0` (`host/bringup/run.sh`, same-run).

**If the commit's message lacks ANY of these three rows, do NOT trust it — re-grep the commit's own files, never the seat** (`git show <sha>:host/gx/dl/gx_dl.c` + `gx_dl_metal.m` + `gx_dl.h` — segment table per display-list call: `{vstart, nverts, texgen}`; first segment keeps MTLoadActionClear, later segments MUST use LoadActionLoad; `gxh_dl_draw` loops segments in order) — and do NOT dispatch R-c' against an unproven message.

**Baseline-context rows (live at write-step HEAD; informational, NOT gates):** RB_CANARY_MAX 8 @:57 · CHECK file-grep 8 · spawn 9 lines/8 calls · A88C5A36FCE92E31 == 0 · menu preview pre-fix 17/19 PASS + verify_failures=1 (datum §1) · 14 MISMATCH all-FFFFFFFF · CA-9..12 rc 9/9/9/2.

**Deviation rule:** if the trio's bytes move without explicit landing-msg declaration → stop-12 census (dd560ff §2 / §4). If the multibind commit's message lacks the three gate rows → re-grep the commit's files (above), do not dispatch.

---

## §2 — GOAL line (R-c' seat — ONE event; paste-ready)

`Execute at landing HEAD — brief = authority (datum §3 routing item 2 + §4 acceptance law; brief §4.1 P7 substitution honored — NO retypes of values at the seat); R-c' seat, ONE event / cap 2, HARD CAP 40 min, PARTIAL-at-cap with NOT-seat-ready rows. ONE event: make -f host/gx/dl/gx_dl.mk all && make -f host/gx/dl/gx_dl.mk menu — preview does NOT rebuild (datum disclosure: run make FIRST; `all` builds the gx_dl binary (`$(BIN)/gx_dl`), `menu` builds `gx_menu` — make targets in gx_dl.mk: all/logo/logo-av1/menu) — && sh host/gx/preview/preview.sh menu 1 — then READ driver-iter1.out (in the preview OUTDIR, default /tmp/preview-menu-<stamp>/driver-iter1.out): expect '== gx_menu R-a+R-b+R-c: 19/19 PASS ==', 0 MISMATCH rows, stats vtxdesc=3 dl_calls=3 verts=100 tris=50 verify_failures=0 (geometry law must not move), CA-9..12 rc rows present (rc=9/9/9/2 — re-read the actual lines, NEVER retype), page-fnv PASS line (A88C5A36FCE92E31 — chrome-page pin, §8.1) — then sh host/bringup/run.sh: expect rc=0 — then ONE commit 'P3-RC-RESEAT-1' with explicit pathspec over EXACTLY the trio: git add -- host/gx/dl/gx_menu_dl.h host/gx/dl/gx_menu_driver.cpp host/gx/preview/preview.sh && git commit -m '<receipt message>' -- host/gx/dl/gx_menu_dl.h host/gx/dl/gx_menu_driver.cpp host/gx/preview/preview.sh — own-path law; nothing staged left behind (a sibling's A docs/p3-bk-checkwrap-1.md sits staged — NOT yours, never sweep). Receipt message meters (all live at landing): RB_CANARY_MAX 12 @:57 · CHECK file-grep 9 (8 pre-R-c + 1 chrome-page fnv CHECK = 19/19 legs) · spawn 13 lines/12 calls (1 sig + 12 calls; ids 1–12, ids 9–12 = CA-R1..4) · menu preview 19/19 (13+4 spawns+1 CHECK — wake-cards' '14/14' = pre-R-c E2-world preview count; errata cite datum §3 item 3) · driver 42/41 UNMOVED (42 naive / 41 call-site) · hg3 64/63 UNMOVED (64 label / 63 truth) · trio-capture STABLE declaration (composite c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb/18011 B · capture d5ede9bbaf5342d19979c9f83d805bff24317dd7e2f70dc959bc3e9916a043f4/29799 B · canvas 0da56e92f701cb3352a3d6736b43651512af0632f31ead06a8d1e766a6f3ff1d/12082 B — untouched) · waiver 93f0e5fa (v8-batch only) · gitlink 8369a016f (MUST-NOT move) · AI-assisted; human reviewer/submitter Scott Lowry.`

**Preview rc note (datum §1):** preview.sh logs driver rc but counts 0 failures when the artifact exists — pre-existing design; the seat must grep `driver rc=` lines, not the preview exit, for the PASS/FAIL truth.

---

## §3 — STOP branches (all named; no silent pass)

1. **Any MISMATCH rows in driver-iter1.out (post-fix)** → STOP — sheet-dispute datum verbatim: record the exact MISMATCH rows verbatim in a stop-datum (quote the rows + driver rc + PASS/FAIL lines verbatim); NO want-retype at the seat (law: values retype only via a retype card consuming the MISMATCH rows); never edit the trio's wants at the seat; escalate the datum to the integrator.
2. **Any leg <19/19 without MISMATCH rows** → capture the exact PASS/FAIL lines verbatim (never retyped); no variant sweeps; 10-iteration bail (AGENTS §4); record PARTIAL with NOT-seat-ready rows; escalate.
3. **Trio found MODIFIED-with-unexpected-state or MISSING** — `git status --porcelain -- host/` ≠ exactly the 3 trio paths (e.g. extra host/ files modified, trio staged/committed — not ' M' ×3) or the trio is absent from status (a sibling swept/committed/deleted it) → STOP collision row: a sweep happened — escalate the integrator; do not re-derive the trio (it is re-derivable from rc-slice §1c/§1d + prep §1 + datum-1 §4 frozen decisions via the session's splice method, but ONLY via an explicit retype-sheet lane — never silently at the seat); never -A/amend.
4. **Trigger absent at intake** (`^P3-RD-MULTIBIND-1` grep empty) → do NOT dispatch; T2 stays PARKED; re-arm at landing.
5. **Any pin/waiver/gitlink/trio-capture move without explicit landing-msg declaration** → STOP-census per dd560ff §2 / §4 stop-12 (waiver sha ≠ 93f0e5fa, gitlink ≠ 8369a016f, trio-capture shas ≠ the three pinned values).

---

## §4 — T2-handoff line (after R-c' lands)

After R-c' lands, [WAKE-Rc-LANDED] GOAL in `docs/p3-wake-cards-45-1.md` @ `b4f8aed` §1 fires T2 **UNCHANGED** — cite `b4f8aed` + playbook `docs/p3-rc-playbook-1.md` @ `006053b` Scenario A (the full 21-row verify + paste-ready T2 GOAL block: brief `49c7d30` + consolidate `acaa1ca` (SUPERSEDED-BY `8ced82e` retypes) + arm `25ed29d` (grammar-fixed per `4464d77`/`8ced82e`) + mkfix absorption per `58816c2` + T2/T3 collision rows as T2-first law). **Errata:** the playbook's and wake-cards' `menu 14/14` rows = pre-R-c E2-world preview count — post-R-c truth = `== gx_menu R-a+R-b+R-c: 19/19 PASS ==` (13+4 spawns+1 CHECK); cite datum §3 item 3. File-grep gates stand as typed: RB_CANARY_MAX 12 @:57 · CHECK file-grep 9 · spawn 13 lines/12 calls · A88C5A36FCE92E31 ≥1 in driver (chrome-page CHECK). No T2 dispatch is authorized at this HEAD — the trigger has not landed.

---

## §5 — Counts + verdict

- **Docs read:** 3 (datum `f8ee877`, wake-cards `b4f8aed`, pointer-needle `593bc64`) + playbook `006053b` (T2-handoff source, read-only) = 4 read-sources; no collisions with this target file.
- **VERIFY-NOW rows:** 10 (1 informational HEAD-record + 9 live-PASSED: trio still-M, gitlink, waiver, trio-capture grep, driver 42, driver 41, hg3 64, hg3 63) — live at HEAD `f8ee877`.
- **EXPECTED-AT-LANDING rows:** 2 (subject grep `^P3-RD-MULTIBIND-1`; multibind meter lines '19/19 PASS' + 'verify_failures=0' + run.sh rc=0) — both stated from the datum/seat brief, never fabricated.
- **Baseline-context rows:** 5 (RB_CANARY_MAX 8 @:57 · CHECK file-grep 8 · spawn 9 lines/8 calls · A88C5A36 == 0 · 17/19 + verify_failures=1 pre-fix) — informational, not gates.
- **STOP branches:** 5 named (§3).
- **Verdict:** **RCPRIME-CARD-READY** — the card is complete and self-contained; no GO fabricated; all trigger-gated rows honestly EXPECTED-AT-LANDING; T2/T3/BK/T6a stay parked behind the R-c' landing. The R-c' seat dispatches ONLY after the RD-MULTIBIND-1 trigger lands and §1's verify block passes.
- **Drift watch:** HEAD `f8ee877` at write step; re-resolve same-turn at commit step and record both. Submodule `8369a016f` held; checkout untouched; committed reads only.

*Claims==stat: docs/p3-rcprime-card-1.md (1 file)*

---
**P3-L2-STAMP-1 (2026-12-02) — rcprime-card-1 landing-errata stamp (append-only, zero-build, own-path explicit pathspec; trio committed b21b669, 0 M; submodule 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Stale lines :3 (trigger NOT landed) / :16 (live f8ee877) / :26 ("no commit — EXPECTED-AT-LANDING") / :37 (RB_CANARY_MAX 8 / CHECK 8 / spawn 9-8 / A88C5A36=0 / 17-19) / :63 ("No T2 dispatch is authorized at this HEAD") / :70/:72/:75 (f8ee877 drift watch).
Corrected: RC-RESEAT-2 `b21b669` LANDED (CA-11 hunk; 19/19 + run.sh rc=0) — trio COMMITTED (0 M); menu 19/19 LANDED-TRUTH; RB_CANARY_MAX 12 @:57; CHECK 9; spawn 13 lines/12 calls; A88C5A36FCE92E31 >=1 (2); driver 616L; preview.sh 342L. Trigger rows SUPERSEDED — the card's trigger-gated rows are now verifiable-and-MET (19/19 + verify_failures=0 + run.sh rc=0 all carried by b21b669); do not re-type the gate rows at the seat.
Re-check: `git log -1 --format=%h --grep '^P3-RC-RESEAT-2'` -> b21b669; `git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'` -> RB_CANARY_MAX 12.
