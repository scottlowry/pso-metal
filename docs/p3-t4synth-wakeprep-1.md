# P3-T4SYNTH-WAKEPREP-1 — T4-synth wake-prep refresh (ZERO-BUILD; post-R-c')

**Write-step HEAD:** `9c517b6` (re-resolved same-turn at write; commit-step re-resolved same-turn at commit). Branch `main`. ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; committed reads `git show HEAD:` / `git ls-tree HEAD` / `git log --grep` / `git status --porcelain` (read-only, never staged) only; working tree never read as source; the host/bringup working tree is NEVER touched (T2 seat may hold dirty edits under `host/bringup` — never read, never staged, never touched); submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched; in-flight untracked sibling docs (`docs/p3-432-delta-1.md`, `docs/p3-t9c-arm-1.md`, `docs/t4b/*` / `docs/t5arm-stamp*` outputs — none present at write step) untouched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity. Claims==stat: docs/p3-t4synth-wakeprep-1.md (1 file).

**Scope:** T4-synth is the last chain rung lacking post-R-c' wake-level typing. This doc re-bases the P-gate table, the paste-ready dispatch GOAL (post-R-c' meters baked), the VERIFY-NOW block for the wake, and the CONDITIONAL/abort/minute-gate rows against the landed post-R-c' state (`b21b669` P3-RC-RESEAT-2). Card `69857c5` + precheck `5e3e2fe` + stamps `b692adf`/`140749d` are the base; this doc is a wake-prep refresh, not a retype of the arm card.

**Precedents:** format precedent = `docs/p3-t2-wakeprep-1.md` (`1bade09` + `9c517b6` stamp, cited not copied). The task-named format precedents `docs/p3-t3-wakeprep-1.md` and `docs/p3-bkt6a-wakeprep-1.md` are **ABSENT** — verified at write step: `git log --all --grep='^P3-T3-WAKEPREP'` == 0 and `git log --all --grep='^P3-BKT6A-WAKEPREP'` == 0; no such paths exist in HEAD (`git ls-tree HEAD docs/ | grep -i wakeprep` == only `p3-t2-wakeprep-1.md` + `p3-wake-cards-45-1.md` + `p3-wake-cards-8-13.md` + `p3-wake-pack-1.md` + `p3-wakepack-97-stamp-1.md`). `docs/p3-t4synth-arm-1.md` §4/§5 and `docs/p3-t4synth-precheck-1.md` §1 are the P-gate authority.

**P3-T4B-REAUDIT:** **ABSENT** — `git log --all --grep='^P3-T4B-REAUDIT'` == 0 at write step; no such doc in HEAD. Recorded honestly as absent-or-landed = absent.

**T2/T3 in-flight:** `^P3-T2-SEAT-1` == 0 and `^P3-T3-SEAT-1` == 0 at write step (anchored greps, `git log --all --grep`). Both seats are in flight / not yet landed; the wake flips P2.

---

## 1. Updated P-gate table (vs card `69857c5` §4 + precheck `5e3e2fe` §1)

| Row | Card-time (69857c5) | Precheck (5e3e2fe, f261291) | Live @HEAD `9c517b6` (post-`b21b669`) | Verdict |
|---|---|---|---|---|
| P1 v8/v9 probe GREEN (linked-probe / battery v4) | pending (v8 STOPPED) | SATISFIED-SINCE (`f82e564`, probe v4 GREEN, committed record) | unchanged — `f82e564` ancestor YES, waiver `93f0e5fa` STANDS | **SATISFIED-SINCE** (unchanged since precheck) |
| waiver `host/bringup/waiver-header.sha256` | `93f0e5fa` (d4382fcd => STOP) | `93f0e5fa` STANDS | `93f0e5fa` (git show HEAD:) | **STANDS** |
| P2 T2+T3 landed — hg3 truth/label 67/68, g9_log cap 512 | T3-UNLANDED (63/64, 256) | UNSATISFIED — unchanged (hg3 63/64, g9_log 256@:28, 0 markers) | hg3 truth **63** / label **64** (`grep -vc` = 63); `g9_log[256]` @`:28` (cap 256, NOT 512); `^P3-T2-SEAT-1` == 0, `^P3-T3-SEAT-1` == 0 | **UNSATISFIED — in flight** (record live greps == 0 at write step; wake flips) |
| P3 R-c' landed — RB_CANARY_MAX 12 | UNSATISFIED (8, engine landed but seat NOT) | UNSATISFIED — unchanged (8, trio M) | **`b21b669` P3-RC-RESEAT-2 LANDED** — RB_CANARY_MAX **12** @`:57`; CHECK file-grep **9**; spawn_canary **13 lines / 12 calls**; A88C5A36FCE92E31 **2**; `gx_menu_driver.cpp` **616 L**; `preview.sh` **342 L**; menu **19/19 + run.sh rc=0** (`== gx_menu R-a+R-b+R-c: 19/19 PASS ==`, verify_failures=0, 0 MISMATCH, 24/24 exact readback); trio committed 0 M | **SATISFIED-SINCE** (main delta vs card/precheck — see below) |
| P4 BK/T6a landed — preview.sh first-lander + gx_dl.mk link rows moved | BK-UNLANDED / T6a-UNLANDED | UNSATISFIED — unchanged (GX_LOGO_BRAND == 0; mk title: == 0; alternation 6-subject) | `GX_LOGO_BRAND` == 0 (`preview.sh` grep == 0); `title:` == 0 in mk; `title:` == 0 in preview.sh; alternation still original 6 subjects (`:54` case, `:6`/`:55` usage lines count 2; `:54` needle count==1); mk link rows unmoved (`:33` `menu: $(BIN)/gx_menu` count==1; `:104` link row count==1); `ls-tree host/gx/dl/` title == 0; `GX_TITLE_SYNTHETIC` == 0; `^P3-BRANDKNOB-LAND-1` == 0; `^P3-T6A-LAND-1` == 0 | **UNSATISFIED — unchanged** |
| B4 k4 pinned (11 or 12 at THIS landing receipt) | not pinned (card-time duty) | UNSATISFIED — unchanged (k4 == 0) | title surface absent (ls-tree title == 0; mk `title:` == 0; preview.sh title == 0; `GX_TITLE_SYNTHETIC` == 0); k4 == 0 | **UNSATISFIED — unchanged** (pinned by the seat's landing receipt, not this card) |
| Era-art gate — Title_eng absent (synth-only) | 0 Title_eng | STANDS (0 Title_eng; synth pair PRESENT — committed-record claim; working-tree local_assets NOT re-read this step — T2 seat dirty-tree rule) | committed-record claim held; working tree never read | **STANDS** (not re-verified at this step; seat re-greps) |
| Gitlink `external/pso-decomp` | `8369a016f…` MUST-NOT move | STANDS | `8369a016f5f2ca900945c77e2c43a31989e13975` (ls-tree same-turn) | **STANDS** |

**Net (post-R-c'):** P1 SATISFIED-SINCE · waiver STANDS · P2 UNSATISFIED (in flight — 0 anchored seat subjects at write step) · P3 **SATISFIED-SINCE** (b21b669) · P4 UNSATISFIED · B4 UNSATISFIED · era-art gate STANDS (held, not re-verified) · gitlink STANDS. Dispatch gate **still NOT met** (P2 + P4 + B4 all open) — T4-synth stays PARKED behind T6a. Only P3 flipped since card-time; P1 flipped earlier.

### What flips at P3 (the main delta vs 69857c5)

Card `69857c5`'s P3 row ("UNSATISFIED — RB_CANARY_MAX 8") is **superseded** by `b21b669`. Concretely:

- `gx_menu_driver.cpp` **615 → 616 L** (off-by-one vs the T2-CHAIN-1 stamp's 615 — disclose, do not retype).
- RB_CANARY_MAX **8 → 12** @`:57` (CA-R1..4 ids 9–12; comment re-worded in the landed hunk).
- CHECK file-grep **8 → 9**; spawn_canary **9 → 13 lines / 8 → 12 calls**; A88C5A36FCE92E31 **0 → 2** (chrome-page CHECK).
- Menu preview **19/19 PASS** (`== gx_menu R-a+R-b+R-c: 19/19 PASS ==`) + `verify_failures=0` + `run.sh rc=0` (15 EXIT=0 lines, 14 distinct legs) — landed-commit message carries all three gate rows verbatim. NOTE: `9c517b6` T2-CHAIN-1 stamp claimed `verify_failures=0` ABSENT from `b21b669`'s message; this lane re-read the message — `verify_failures=0` IS present (stats line `gx_menu: … verify_failures=0; PASS R-c two-source chrome-page fnv == pin A88C5A36FCE92E31`). Disclosed here as a disagreement, not adjudicated; the seat must not rely on an unproven gate — re-grep the landing commit's own files if in doubt.
- `preview.sh` menu leg is now **green-path**: R-c chrome-supply hunk committed (`sinbd.gvr` + `hyouji_a.gvp` — `GX_MENU_GVR`/`GX_MENU_CLUT` exports + fail-closed `exit 3` grammar); `preview.sh` **342 L** (+9). Alternation remains the original 6 subjects (`window|dl|menu|logo|logo-genuine|frames-genuine`) — **no new title subjects**; the R-c hunk does NOT add subjects, it adds the chrome-supply export block. The alternation needle law (`:54` count==1, `:6`/`:55` usage lines count==2) holds at HEAD; seat re-anchors by needle quote, never line number.
- Trio committed 0 M (`gx_menu_dl.h` blob `d90e6643` · `gx_menu_driver.cpp` blob `03545b9d` · `preview.sh` blob `20404df3` — never read as source).

---

## 2. Paste-ready T4-synth dispatch GOAL (post-R-c' meters baked; FAIL-CLOSED verbatim)

**Do NOT paste before the dispatch gate (P2 + P4 + B4 + era-art gate) is met.** Paste-ready form:

> Execute docs/p3-t4-seat-brief-1.md (`2d1398b`) VERBATIM at T6a-landing HEAD — brief = authority; SEAT 8 T4-synth-subset, 3 typ / 4 cap, HARD CAP 45 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t45-consolidate-1.md; owning sheets: docs/p3-t4-synth-presheet-2.md (`718b545` + §6 E4 fold `c797bc0` — sole hunk authority), docs/p3-t4-presheet-1.md, docs/p3-t4b-presheet-1.md, docs/p3-t45-intake-1.md §2 (synth-walkable subset), docs/p3-t5-presheet-1.md §1 (landing checklist), docs/p3-t5-presheet-1.md §2 (N=121 leg expectations), docs/p3-t5-arm-1.md (downstream T5 trigger). FAIL-CLOSED clause (verbatim): genuine/menu suite legs run ONLY through host/gx/preview/preview.sh subjects, which export the gitignored local_assets env (GX_MENU_FON etc.); direct binary launches fail CLOSED by design — a missing-asset failure is NOT a code regression, rerun via the subject, never stop the seat on it.

**Dispatch gate (all must be met at the wake, not this card):** P1 v8/v9 probe GREEN (`f82e564` — SATISFIED-SINCE) · waiver `93f0e5fa` (STANDS) · P2 T2+T3 landed (hg3 truth 67 / label 68, g9_log cap 512, `^P3-T2-SEAT-1` and `^P3-T3-SEAT-1` == 1) · P3 R-c' landed (RB_CANARY_MAX 12 — SATISFIED-SINCE @`b21b669`) · P4 BK/T6a landed (`^P3-BRANDKNOB-LAND-1` == 1, `^P3-T6A-LAND-1` == 1, GX_LOGO_BRAND >= 1, gx_dl.mk link rows moved post-T6a, preview.sh first-lander state = whatever the live alternation is) · B4 k4 pinned at THIS landing receipt (11 or 12) · era-art gate still 0 (Title_eng absent → synth-only; nonzero → STOP, full-T4 = separate re-typed lane).

**Post-R-c' meters baked (ERRATA-7 truth, never fabricated; live @HEAD `9c517b6`):** RB_CANARY_MAX **12** @`:57` · CHECK file-grep **9** (call-site 9) · spawn_canary **13 lines / 12 calls** (ids 1–12; ids 9–12 = CA-R1..4) · A88C5A36FCE92E31 **2** (chrome-page CHECK) · `gx_menu_driver.cpp` **616 L** (471 → 616, +145/−17 net) · menu preview **19/19 PASS** (`== gx_menu R-a+R-b+R-c: 19/19 PASS ==` — 13 pre-R-c legs + 4 spawns + 1 chrome CHECK; NOT 14/14 pre-R-c E2-world value; NOT 17/19 0d27f31 / 18/19 579217b stop-datums) · driver **42 naive / 41 call-site** UNMOVED · logo driver **1787 L** · hg3 **64 label / 63 truth** (T3-unlanded — EXPECTED-AT-LANDING: 68/67) · waiver `93f0e5fa` · gitlink `8369a016f…` · dirt expectation at wake: **0 M + untracked shape (5 build/ dirs + scratch/ + in-flight sibling docs)** · stats `vtxdesc_cmds=3 dl_calls=3 clrpos_flushes=0 verts=100 tris=50 presented=1 verify_failures=0` · run.sh `rc=0` (15 EXIT=0 lines, 14 distinct legs).

---

## 3. VERIFY-NOW block (for the wake; all rows exact commands; verdict labels per row)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                              # <L> — record in wake receipt
# P3 R-c' gate (tip IS the P3-RC-RESEAT-2 commit at a clean landing):
git log -1 --format=%s | grep -c '^P3-RC-RESEAT-2'                               # expect 1 (live 1 at 9c517b6? no — tip is 9c517b6 sibling docs commit; b21b669 in history, non-tip — EXPECTED-AT-LANDING-for-tip; the landing IS landed)
git log -1 --format=%s | grep -c '^P3-RC-RESEAT-1'                               # expect 0 (579217b STOP-datum superseded; b21b669 is the 2nd reseat)
# P2 in-flight (wake flips):
git log --all --grep='^P3-T2-SEAT-1' --oneline | wc -l                            # expect 1 at wake (live 0 — EXPECTED-AT-LANDING)
git log --all --grep='^P3-T3-SEAT-1' --oneline | wc -l                            # expect 1 at wake (live 0 — EXPECTED-AT-LANDING)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('                 # expect 68 label (live 64 — EXPECTED-AT-LANDING)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # expect 67 truth (live 63 — EXPECTED-AT-LANDING)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1     # expect cap 512 (live 256 — EXPECTED-AT-LANDING)
# P4 BK/T6a (wake flips):
git log -1 --format=%s | grep -c 'P3-BRANDKNOB-LAND-1'                            # expect 1 (live 0 — EXPECTED-AT-LANDING)
git show HEAD:host/gx/preview/preview.sh | grep -c 'GX_LOGO_BRAND'                # expect >=1 (live 0 — EXPECTED-AT-LANDING)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('                    # expect 42 UNMOVED (live 42 — VERIFY-NOW-PASSED)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('             # expect 41 UNMOVED (live 41 — VERIFY-NOW-PASSED)
git log --all --grep='^P3-T6A-LAND-1' --oneline | wc -l                           # expect 1 (live 0 — EXPECTED-AT-LANDING)
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'INPUT_OBJS'                         # expect >=3 (live 0 — EXPECTED-AT-LANDING; T6a's A1-A5 mk rows)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF 'void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }'   # expect 0 (live 1 — EXPECTED-AT-LANDING; A6 stub retired)
git grep -n 'pso_input_pump_live' HEAD -- host/gx                                # expect 0 (P12 gate law; any hit => census stop-5) — live 0 — VERIFY-NOW-PASSED
git show HEAD:host/bringup/bringup.mk | grep -n 'INPUT       := \$(REPO)/host/input'   # P11 mirror trio TEXT grep (tabs part of needle; :29-31 STALE-BY-QUEUE) — live :30-32/:418 — VERIFY-NOW-PASSED
# P3 R-c' meters (live, re-verified same-turn):
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'                       # expect #define RB_CANARY_MAX 12 (live 12 — VERIFY-NOW-PASSED)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('                   # expect 9 (live 9 — VERIFY-NOW-PASSED)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'spawn_canary('            # expect 13 lines (live 13 — VERIFY-NOW-PASSED)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -oE 'spawn_canary\([0-9]' | wc -l   # expect 12 calls (live 12 — VERIFY-NOW-PASSED)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'         # expect >=1 (live 2 — VERIFY-NOW-PASSED)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l                              # expect 616 (live 616 — VERIFY-NOW-PASSED)
git show HEAD:host/gx/preview/preview.sh | wc -l                                 # expect 342 (live 342 — VERIFY-NOW-PASSED)
git show HEAD:host/gx/preview/preview.sh | grep -cF 'exit 3'                     # expect 9 (live 9 — VERIFY-NOW-PASSED; exit-3 grammar live, R-c chrome-supply hunk committed)
git show HEAD:host/gx/preview/preview.sh | sed -n '54p'                          # case line — expect original 6 subjects, count==1 (live — VERIFY-NOW-PASSED; re-anchor by needle quote at seat)
git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine'   # expect 3 lines (:6 + :54 + :55) — live 3 — VERIFY-NOW-PASSED
# H-B anchor re-check (post-engine 2082ffb; card :96-102 stale):
git show HEAD:host/gx/dl/gx_dl.h | grep -n 'gxh_dl_draw_plate'                    # expect 107 (live 107 — VERIFY-NOW-PASSED)
git show HEAD:host/gx/dl/gx_dl.h | sed -n '107,110p'                             # expect the 4-line signature (live — VERIFY-NOW-PASSED; symbol + signature STANDS)
# pins / gates:
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                      # expect 93f0e5fa (live 93f0e5fa — VERIFY-NOW-PASSED)
git ls-tree HEAD external/pso-decomp                                             # expect 8369a016f… (live — VERIFY-NOW-PASSED)
git status --porcelain | grep -c '^ M'                                           # expect 0 (trio committed; live 0 — VERIFY-NOW-PASSED)
git status --porcelain | grep '^??'                                               # expect 5 build/ dirs + scratch/ (+ in-flight sibling docs; live 6 lines — shape only)
# T4 absent at HEAD (must stay absent until the seat dispatches):
git ls-tree HEAD host/gx/dl/ | grep -c title                                      # expect 0 (live 0 — VERIFY-NOW-PASSED)
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'title:'                             # expect 0 (live 0 — VERIFY-NOW-PASSED)
git show HEAD:host/gx/preview/preview.sh | grep -c title                          # expect 0 (live 0 — VERIFY-NOW-PASSED)
git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/                                    # expect 0 (live 0 — VERIFY-NOW-PASSED)
```

**Live reality at HEAD `9c517b6`:** P3 gate rows ALL PASS (b21b669 landed; tip is a sibling docs commit, so `^P3-RC-RESEAT-2` tip-position grep reads 0 at tip — the landing is landed in history; re-grep the tip's own message + file states, never trust the tip-position gate alone). P2/P4/B4 remain open — **do NOT dispatch T4-synth at HEAD**.

---

## 4. CONDITIONAL / abort rows + minute-gates

**Conditional rows:**

- **A. Wake fires at T6a landing** (`^P3-T6A-LAND-1` == 1 + BK-landed meters + H-B anchor + 0 M + waiver + gitlink) → dispatch T4-synth per §2 GOAL paragraph (SEAT 8, 3 typ / 4 cap, HARD CAP 45 min).
- **B. T2/T3 stopped/unlanded at wake** → T4-synth PARKED; chain halts at T3; re-arm at T3 landing (do NOT type around the first-lander law or the 67/68 gate).
- **C. BK/T6a stopped/unlanded** → T4-synth PARKED behind T6a; do NOT dispatch; re-arm at T6a landing.
- **D. Era-art gate flipped** (Title_eng bytes present in local_assets — working-tree read, seat-time duty) → STOP — full-T4 = separate re-typed lane; this card covers synth subset only.
- **E. B4 k4 pinned NOT 11/12 at the seat's landing receipt** → do NOT dispatch; pin k4 11 (SG-1/2/3/5 + SG-R1/2/3/5 + HOLD-a3×3) or 12 (+SG-4-partial) at the receipt; never fabricate.

**Abort rows (any mismatch ⇒ do NOT dispatch / STOP, never paper over):**

1. T2/T3 unlanded (hg3 truth ≠67, g9_log cap ≠512) ⇒ T4-synth stays PARKED.
2. v8/v9 unlanded or probe not green (waiver ≠93f0e5fa) ⇒ does not start.
3. BK/T6a unlanded (`GX_LOGO_BRAND` == 0, `^P3-T6A-LAND-1` == 0, mk link rows unmoved, `title:` still 0) ⇒ PARKED behind T6a; do not type around first-lander law.
4. `Title_eng` bytes present ⇒ STOP (full-T4 separate lane).
5. `title_synth.gvm` absent or fnv mismatch (not `0xFC1F1EB79CB71A66`) ⇒ STOP-not-fabricate; route to supply §5 ask.
6. SG-1 era re-extraction drift vs ps2 §1.1 tip ranges ⇒ STOP that slice, pin-flag receipt.
7. preview.sh first-lander needle count ≠1 at seat HEAD ⇒ STOP, re-anchor by needle quote.
8. gx_menu_dl.h tail-anchor drift ⇒ STOP — new header/binary only (EV-7).
9. Any §5 pin move (gitlink ≠8369a016f, waiver ≠93f0e5fa, trio pins, L9 fnvs, supply goldens, L9S2_*, run.sh 14×EXIT=0) ⇒ STOP-census.
10. Ring/pulse/banner emission out of scope ⇒ STOP; genuine-only.
11. `GX_TITLE_SYNTHETIC` receipt law violation ⇒ STOP.
12. hg3/menu/driver/frames suite drift at seat ⇒ stop-6, revert, report.
13. T4 already landed (ls-tree title ≠0, mk `title:` ≠0, preview.sh title ≠0, GX_TITLE_SYNTHETIC present) ⇒ STOP-escalate, never double-dispatch.

**Minute-gates:**

- **Wake-prep lane (this doc):** HARD CAP 30 min / 40 tool calls (task-set); zero-build; 1 commit.
- **Seat dispatch (this card's trigger):** 45 min seat wall-clock → PARTIAL with explicit NOT-seat-ready rows; never push, never exceed 4 events (typ 3 / cap 4).
- **Wake-card law:** 30-min HARD CAP per wake-card — the wake itself stays inside 30 min; the seat brief's 45-min cap governs the seat event, not the wake.
- **k4 landing-receipt duty:** pin k4 11 or 12 at THIS landing receipt; print the SG-3 wire-stream golden (fnv1a64 of concatenated color0 byte stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120) beside it — sole baseline T5 §2 greps. Terminal 12–14 pinned at T5 receipt.

---

## 5. Prior state (verified same-turn at write-HEAD `9c517b6`)

- HEAD `9c517b6` (P3-T2-CHAIN-1); b21b669 P3-RC-RESEAT-2 LANDED (menu 19/19, verify_failures=0, run.sh rc=0, trio committed 0 M); T2/T3/BK/T6a/T4-synth ALL UNLANDED (anchored greps == 0); RB_CANARY_MAX 12 @`:57`; driver 42/41 1787 L; hg3 64/63; waiver 93f0e5fa; gitlink 8369a016f; title surface absent; alternation 6-subject with committed R-c chrome-supply hunk (exit-3 grammar live); `??` = 6 lines (5 build/ dirs + scratch/); staged EMPTY; in-flight untracked sibling docs (p3-432-delta-1.md, p3-t9c-arm-1.md, t4b/t5arm-stamp outputs) absent at write step.
- **T5 is downstream (row 9):** this card's dispatch arms T5 only after T4 lands — T5 trigger per `docs/p3-t5-arm-1.md` (k4 receipt + SG-3 golden + title surface present).

Cites ancestor-of-write-HEAD `9c517b6` verified same-turn: `69857c5` `5e3e2fe` `b692adf` `140749d` `1bade09` `dcf8300` `9c517b6` `b21b669` `f82e564` `2082ffb` `0d27f31` `579217b` `5e3e2fe` YES; `93f0e5fa` = waiver-LAW value, never ancestor-claimed. Discipline: no -A, no amend, no push, no kanban, no builds; Scott Lowry identity; committed reads via `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` verified same-turn, checkout untouched; disc paths never printed; local_assets path-class only; sibling docs cited read-only, never staged or touched; in-flight untracked sibling docs untouched. Claims==stat: docs/p3-t4synth-wakeprep-1.md (1 file).

---

**P3-T2L-STAMP-3 (2026-12-02) — T2-landing errata stamp (append-only, zero-build, own-path explicit pathspec; committed reads only — host/ working tree never read/staged/touched, T3 seat stopped-as-payload per 1057347; submodule gitlink 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Re-verified at HEAD `d3145e7` (305c9e4 P3-T2-SEAT-1 in history; T3 seat STOPPED per 1057347). No landed text rewritten.

1. **T2-in-flight state — stale.**
   stale: header "T2/T3 in-flight: `^P3-T2-SEAT-1` == 0 and `^P3-T3-SEAT-1` == 0 at write step" + §1 P2 row "hg3 truth 63 / label 64; g9_log[256] @:28 (cap 256, NOT 512); `^P3-T2-SEAT-1` == 0, `^P3-T3-SEAT-1` == 0 | UNSATISFIED — in flight" + §5 "T2/T3/BK/T6a/T4-synth ALL UNLANDED (anchored greps == 0)"
   corrected: T2 LANDED at 305c9e4 (`^P3-T2-SEAT-1` == 1; tts ≥ 1; g9_t2_ ≥ 1; title_scene_instance ≥ 1); T3 still UNLANDED (hg3 64/63; g9_log 256; `^P3-T3-SEAT-1` == 0 — seat STOPPED per 1057347). P2's T2 half MET; T3 half unmet — T4-synth stays PARKED behind T3 (+ T6a).
   re-check: `git rev-list -1 --grep='^P3-T2-SEAT-1' HEAD` → 305c9e4b8fdf…; `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log\\[256\\]'` → 1.

2. **GX_TITLE_SYNTHETIC == 0 rows — stale.**
   stale: §1 P4 row "`GX_TITLE_SYNTHETIC` == 0" + §1 B4 row "title surface absent (ls-tree title == 0; mk `title:` == 0; preview.sh title == 0; `GX_TITLE_SYNTHETIC` == 0); k4 == 0 | UNSATISFIED — unchanged"
   corrected: `GX_TITLE_SYNTHETIC` == 2 lines in hg3_trial_seam.cpp (T2's landed loader: synth opt-in refuse + receipt); ls-tree title == 0 / mk `title:` == 0 / preview.sh title == 0 / k4 == 0 all STILL true (T4/T5 files absent — T4-absent claim unchanged).
   re-check: `git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/` → 2; `git ls-tree HEAD host/gx/dl/ | grep -c title` → 0.

3. **VERIFY-NOW T2 expectation — stale.**
   stale: §3 "git log --all --grep='^P3-T2-SEAT-1' --oneline | wc -l # expect 1 at wake (live 0 — EXPECTED-AT-LANDING)" + "git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/ # expect 0 (live 0 — VERIFY-NOW-PASSED)"
   corrected: T2 landed — live 1 (305c9e4b8fdf…); `GX_TITLE_SYNTHETIC` live == 2 lines (T2's loader landed — the "expect 0" is the pre-T2 T4-absent precondition, no longer valid for the host/ tree; the T4-absent claim is about gx_title files, which remain absent).
   re-check: `git log --all --grep='^P3-T2-SEAT-1' --oneline | wc -l` → 1; `git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/` → 2.

Claims==stat: docs/p3-t4synth-wakeprep-1.md (1 file).
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t4synth-wakeprep-1.md:23 needle "alternation still original 6 subjects (`:54` case, `:6`/`:55` usage lines count 2; `:54` needle count==1)" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t4synth-wakeprep-1.md:38 needle "Alternation remains the original 6" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t4synth-wakeprep-1.md:87 needle "expect original 6 subjects, count==1" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t4synth-wakeprep-1.md:145 needle "alternation 6-subject with committed R-c chrome-supply hunk" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
