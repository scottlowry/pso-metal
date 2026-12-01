# P3-T6A-SEAT-BRIEF-1 — paste-ready seat brief for the T6a pump-link seat (SEAT 7; pre-typed from HEAD `731c463`, ZERO-BUILD, 2026-12-01)

Purpose: seat 7 dispatches verbatim when unlocked — zero typing by integrator at wake.
Queue (morning-pack §8 row 7): v8+v9+v10 combined batch (row 1) → a3-fix (2) → R-c (3) →
T2 (4) → T3 (5) → brand-knob (6, `docs/p3-bk-seat-brief-1.md`) → **T6a (row 7, this brief)**
→ T4-synth-subset (8). Ungated by flips (row 7 gate cell); leg A only — T6b is a separate
gated rung (286-flip CODE + t6 §7.2 corrected G-3), NOT this seat.
Authority: `docs/p3-t6-presheet-1.md` §2a (LEG A hunk table) + §3/§5/§7 errata rows (§7.4:
T6a UNAFFECTED by errata — link/plumbing only) + `docs/p3-t6a-intake-1.md` (`69aa327` +
§ERRATA-R2 fold: governing queue truth = morning-pack §8 + 8-ERRATA, conclusion unchanged) +
`docs/p3-backhalf-reconcile-1.md` T6a-touching rows (T4 row blocker B3 brand-knob/T6a
first-lander needle state; presheet-2 §2(c): T6a moves `gx_dl.mk` link rows + driver :90 stub
— SAME FILE as T4 H-C, different zone).
Discipline of this card: zero builds/launches; committed reads `git show HEAD:<path>` only;
working tree never read (13 dirty v6-baseline files + live sibling dirt as found); submodule
gitlink `8369a016f` untouched (verified `git ls-tree HEAD` same-turn); disc paths never
printed; local_assets path-class only; own-path add per §7; no -A, no amend, no push, no
kanban; Scott Lowry identity.

## 1. Role line

**Build seat holder.** ONE commit (code + landing receipt) **or** a stop-datum commit — no
third outcome. Target 1 build event, cap 2 (row 7 events cell; presheet §5: T6a = 1 — mk +
driver wrapper, rebuild gxdl set, logo/menu/dl suites green). Plumbing-only: this leg makes
the pump REACHABLE in gx_dl link scope and flips NOTHING (flag default 0 = dead branch;
census stop-5 — no driver-side pump — stays law). Full run.sh battery at landing; intake
greps govern (ledger §0 law).

## 2. Read list (exact paths; governing sections only)

| order | doc (landing sha) | what governs |
|---|---|---|
| 1 | `docs/p3-t6-presheet-1.md` §2a/§3/§5/§7 | **SOLE hunk authority**: A1–A6 needle/action table; scope law (`gx_menu`:106/`gx_dl`:138 substrates stay UNlinked; `title:` target absent — T4 owns its own rule, T6a never pre-edits a line that doesn't exist; open-Q5 discharged at landing-first law); §3 T6a hg3 0-delta; §5 stops 1/3/6; §7 errata — **T6a UNAFFECTED (§7.4)**: E-1/E-2/E-3/7.2 rows are T6b typing only. |
| 2 | `docs/p3-t6a-intake-1.md` (69aa327 + §ERRATA-R2) | §1 paste-ready intake card (hg3 67/68 queue-expected post-T3, ERRATA-3 "+4 not +3"; 285/286 land AFTER T5 per §8 rows, NOT inside baseline); §2 MUST-NOT pin table; §3 MAY MOVE; §4 A1–A6 needles re-verified count==1 @2897ed4 + mirror trio verbatim + `[post-v7]` RE-ANCHOR FLAG; §5 stops 1–8; §6 collision verdict DISJOINT vs v7+v7b typed set. |
| 3 | `docs/p3-morning-pack-1.md` §8 row 7 + 8-ERRATA | queue position, events 1/2, "stop-3 re-check vs landed v8 diff at seat". |
| 4 | `docs/p3-backhalf-reconcile-1.md` (3370734+1b) | T4 row B3 (brand-knob/T6a needle state feeds T4 re-grep — this seat's landing receipt must print A1–A6 landed line figures for T4's post-T6a re-grep); ERRATA-R2 fold provenance. |
| 5 | `docs/p3-t4-synth-presheet-2.md` §2 H-C + §2(c) | downstream collision law: T6a lands FIRST (row 7 < 8); T4 re-greps H-C needles post-T6a — no HOLD this direction. |
| 6 | `docs/p3-bk-seat-brief-1.md` §3/§4 | row-6 predecessor: brand-knob hunks all sit BELOW driver :663 — A6 needle :90 is ABOVE ⇒ brand-knob landing shifts NOTHING for T6a cites (verified cite-order this turn). |
| 7 | `docs/p3-meter-ledger-1.md` §5 + ERRATA-3 (b591551) | 3-line card grammar; T3 +4 → 67/68 baseline arithmetic. |

## 3. Preconditions — verify FIRST at seat HEAD, in order (all `git show HEAD:`; working tree never read)

| # | check | exact command | PASS at seat-7 wake | FAIL branch |
|---|---|---|---|---|
| P1 | v8 batch landed (H4) | `git show HEAD:host/input/include/pso_input.h \| sed -n '69,70p'` | both lines carry `ControllerInputContext *pad` | `void *pad` → row 1 unlanded → STOP |
| P2 | waiver header landed state | `git show HEAD:host/bringup/waiver-header.sha256` | `93f0e5fa…` (v8 one-disclosed-commit; ledger C6/§F) | `d4382fcd…` = pre-v8 → STOP; other hash ⇒ waiver-law breach ⇒ STOP, escalate (only-`93f0e5fa`-else-Scott-OK) |
| P3 ⚠CONDITIONAL | v10 successor landed (v9 STOP datum `807c1c5` discharged) | `git show HEAD:host/bringup/include/dolphin/mtx/GeoTypes.h \| grep -c 'GC_Mtx'` + v8 linked-probe GREEN + battery = precondition (t45b stop-2) | ≥1 + probe green → GO; absent/unlanded ⇒ row 1 incomplete (gxdl probe red-at-link) ⇒ STOP | — |
| P4 | a3-fix + R-c landed (rows 2–3) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'A88C5A36FCE92E31'` | 1 (menu-14 era post-R-c) | 0 ⇒ rows 3–5 unlanded ⇒ STOP (queue order) |
| P5 ⚠CONDITIONAL | **T3 landed — hg3 intake state 67/68** | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` | **GO-branch: 68 label (67 truth, ERRATA-3 +4)** → continue; **STOP-branch: 64** ⇒ T3 absent ⇒ per intake §5 stop-1 STOP, re-anchor, report — check `git log` for T3 landing before seating | other figure ⇒ 285/286 landed OUT-OF-ORDER (stop-8): intake expectation shifts +6/+8, Δ0 claim unaffected, absolutes re-grep — intake greps govern, proceed only with receipt-documented re-baseline |
| P6 | T3 seam witness | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` | cap **512** | 256 ⇒ contradicts P5 ⇒ queue drift ⇒ STOP-with-datum |
| P7 | driver CHECK 42 (MUST-NOT) | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | 42 (naive label; verified @2897ed4) | ≠42 ⇒ STOP-with-datum to ledger, never type around |
| P8 | brand-knob landed (row 6 before row 7) | `git show HEAD:host/gx/preview/preview.sh \| grep -c 'GX_LOGO_BRAND'` | ≥1 (row 6 landed) | 0 ⇒ row 6 unlanded ⇒ STOP (queue order); note: T6a cite set is brand-knob-independent per read-6, but serialization law binds |
| P9 | **A1–A6 needles re-grep on LANDED text** (6 verified @2897ed4; sheets lie, diffs don't) | per intake §4 table: `git show HEAD:host/gx/dl/gx_dl.mk \| grep -cF '<needle>'` for A1 (`BRINGUP   := $(REPO)/host/bringup`) A2 (`$(OUT)/gen: \| $(OUT)`) A3 (`\tclang -target $(LINK_TARGET) -o $@ $(LOGOBJS) $(BRINGOBJS) $(FRAMEWORKS)`) A4 (`\tclang -target $(LINK_TARGET) -o $@ $(OUT)/gx_logo_driver_av1.o`) A5 (`L6CXXFLAGS := …`) + `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -cF 'void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }'` | all count==1 (line numbers re-printed at seat HEAD; A6 must land at printed line ABOVE :663 — brand-knob zone no contact) | any ≠1 ⇒ STOP-hunk, re-anchor vs landed file (presheet §2a law, intake stop-2) |
| P10 | **stop-3 duty — actual landed diff, not sheet rows** | `git log --name-only <v8-batch-start>..HEAD -- host/gx/dl/gx_dl.mk host/gx/dl/gx_logo_driver.cpp` (resolve batch range at seat via `git log --oneline`) | diff names NEITHER file in an edit commit (v8/v9/v10 sheets touch `gx_dl.mk` ONLY in `make -n` plan-check rows — verify vs ACTUAL landed diff, intake §5 stop-3 "verify vs actual diff at seat intake, sheets lie, diffs don't") | any v7–v10 commit EDITS either file ⇒ STOP-hunk A1–A6, re-anchor at post-v10 HEAD, disclose |
| P11 | **mirror trio @bringup.mk verbatim + [post-v7] re-anchor duty** | `git show HEAD:host/bringup/bringup.mk \| grep -n 'INPUT       := \$(REPO)/host/input'` ; same for `INPUT_OUT   := \$(BUILD_DIR)/input` ; `grep -n 'INPUT_OBJS'` ; `grep -n 'no-print-directory -C'` (sub-make rule) | all three trio lines + sub-make rule present VERBATIM (tabs preserved); **line numbers :29-31/:414-415 are STALE-BY-QUEUE — v7 batch edits `bringup.mk`; grep the TEXT, never trust the numbers** | text differs ⇒ stop-7: adopt LANDED text (mirror source governs), disclose |
| P12 | **zero pump-flip sites under host/gx/** (gate law, intake §2 row) | `git grep -n 'pso_input_pump_live' HEAD -- host/gx` | count **0** at intake (today: only decl `pso_input.h:52`, seam gate `ladder7_seam.cpp:136`, def `input_state.cpp:41`) | any hit ⇒ pre-existing gx-lane pump ⇒ census stop-5 violation ⇒ STOP, do NOT seat A6 |
| P13 | link-scope pre-state | `git show HEAD:host/gx/dl/gx_dl.mk \| grep -c 'INPUT'` (0 today) ; `git show HEAD:host/gx/dl/gx_dl.mk \| grep -c 'title:'` (0 — T4's E1 line, never pre-edited) ; `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'pso_input'` (0 — A6 include is NEW) | 0 / 0 / 0 | ≠0 ⇒ another lane moved ⇒ re-anchor, STOP if unexplained |
| P14 | submodule pin | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | any other ⇒ era-pin move ⇒ STOP |

**CONDITIONAL summary (P3, P5):** GO-branch = v10 landed + probe green + T3 landed (hg3
68 label) ⇒ T6a types A1–A6 as authored with **Δ0 on hg3 (adds ZERO CHECKs)**. STOP-branch =
any P1–P4/P6–P14 fail ⇒ no typing, one stop-datum commit citing the failing grep verbatim.
285/286 out-of-order (P5 third branch) ⇒ re-baseline absolutes per stop-8, Δ0 law unchanged.

## 4. Hunk source pointers (paste-not-retype law)

1. **`host/gx/dl/gx_dl.mk` (A1–A5), presheet §2a table verbatim:** A1 append INPUT/INPUT_OUT/
   INPUT_OBJS trio after `BRINGUP` line — trio text VERBATIM from LANDED `bringup.mk` (P11
   governs; stop-7 adoption rule); A2 insert `$(INPUT_OBJS):` sub-make rule before
   `$(OUT)/gen: | $(OUT)` — `bringup.mk` grammar verbatim, **tabs preserved**; A3 logo link
   line `$(BRINGOBJS) $(INPUT_OBJS) $(FRAMEWORKS)`; A4 av1 link continuation `$(FRAMEWORKS)`
   line gains `$(INPUT_OBJS)` before it; A5 `L6CXXFLAGS` gains `-I$(REPO)/host/input/include`.
2. **`host/gx/dl/gx_logo_driver.cpp` (A6) at re-printed :90:** counted stub → pump-gated
   wrapper `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); if (pso_input_pump_live)
   pso_input_pump_frame(); }` (mirror `ladder7_seam.cpp:135-136` grammar); kbd twin :91 stays
   NOTE-ONLY (one-pump law); `#include "pso_input.h"` in driver include block (:16-21, NEW —
   P13 proves zero refs today). Flag-0 ⇒ wrapper emits byte-identical `l6_note` vector;
   **receipt must print the flag-0 proof grep**.
3. **Scope fence (read-1 §2a):** `gx_menu`/`gx_dl` substrate binaries stay UNlinked; `title:`
   target NOT created; `ladder9_trial_glue.cpp` regen/fnv NOT touched (T6b's); `bringup.mk`
   mirror-ONLY read (zero hunks); `vi_branch.mk` never opened (v7b S5 owns :48);
   `host/input/**` ZERO edits (A2/A6 consume via read-only sub-make grammar + include);
   L9S2_* pin rows :495-507 region untouched (33 refs at intake — re-count at landing, Δ0).
4. **Dead for typing:** presheet §2b (T6b leg B — gated rung, separate seat, 286-flip
   precondition), §7.1 E-1/E-2/E-3 + §7.2 corrected G-3 `{97}` payload (T6b-only, §7.4),
   HALT-20261130 dead-lane resume lines (discharged — cards landed).

## 5. Battery / meter expectations (post-landing delta rows; truth=run.sh printf, label=grep)

| meter | intake (seat-7, post-rows 1–6) | landing (post-T6a) | delta |
|---|---|---|---|
| hg3_trial | 67 truth / 68 label (P5) | **67/68 — Δ0, T6a adds ZERO CHECKs** (presheet §3) | 0 |
| driver CHECK | 42 | 42 | MUST-NOT move (A6 = no CHECK) |
| menu suite | 14/14 post-R-c | 14/14 | Δ0 |
| logo fixture/genuine · AV-1 | 13/13 · 13/13 · 10/10 | same | Δ0 (flag-0 byte-identical vector) |
| frames · exit · settled | 24/24 · 37/37 · 25/25 | same | Δ0 |
| link suite | 8/8 | 8/8 | Δ0 — link SET grows (INPUT_OBJS), TARGETS don't |
| ladder7 · walk · input · prs · HG2 | 62 · 26 · 17 · 16 · 270 | same | Δ0 |
| census §3 row 2 | gx_dl links no INPUT_OBJS | **flips to LINKED** | not a suite meter — the leg's whole point |
| pump-flip sites host/gx/** | 0 (P12) | **0** (A6 = gate READ, never assign) | MUST-NOT move; trip = stop-4 revert leg A |
| waiver header sha | landed grep (P2) | PRE==POST (D8 verify-only — leg A touches no waiver file) | MUST-NOT move |
| run.sh | rc=0, 14×EXIT=0 | same byte-green vectors | MUST-NOT move |
| §2 pins | c5dbc75d…/18011B · d5ede9bb…/29799B · 0da56e92…/12082B · L9 fnvs (C2 `0x40CAE59E…`, G1 `0xFC6DDD85…`, H1 `0x0D55D692…`, F1 pair) · L8-P3 pair · supply goldens sinbd `0x580CC3F5…`/hyouji_a `0x7818A36A…` · gitlink `8369a016f` | byte-exact | any move = collision STOP |

## 6. Stops (grammar)

1. **Intake §5 stops 1–8 STAND verbatim** (T3-absent ⇒ don't seat; needle ≠1 ⇒ STOP-hunk;
   landed v7–v10 diff names gx_dl.mk/gx_logo_driver.cpp in an EDIT ⇒ STOP-hunk re-anchor
   (P10); pump-flip site appears under host/gx/** at intake OR landing ⇒ census stop-5
   violation ⇒ revert leg A; waiver PRE≠POST ⇒ STOP revert; any byte-green vector drifts
   post-landing ⇒ STOP receipt revert A6; bringup.mk trio text differs ⇒ adopt landed text,
   disclose; 285/286 out-of-order ⇒ re-baseline absolutes, Δ0 unaffected).
2. **Waiver law:** waiver header moves ONLY as `93f0e5fa` (v8 landing, ruled); **any other
   hash move anywhere needs Scott's explicit OK** (ledger §F). Seat greps landed sha, never
   re-pins by hand.
3. **No-era-pin-move:** gitlink `8369a016f` MUST-NOT (bump = morning-pack row B only, #432-held);
   era reads object-level only; checkout never read.
4. **No -w/-i/-E broadening:** every needle grep verbatim, case- and whitespace-exact (audit-3
   law) — a broadened hit is not a hit; makefile tabs are part of the needle.
5. **T6b firewall:** leg B (TTitleMenu walk slices, G-1..G-4, canaries C-1..C-3) is NOT this
   seat — 286-flip CODE unlanded, pump_live=0 stands; typing any leg-B surface here =
   scope-fence STOP.
6. **First-lander honesty:** landing receipt prints A1–A6 landed line figures + flag-0 proof
   grep (T4 row 8 post-T6a re-grep duty consumes them — reconcile B3).
7. **Mid-window landings:** brand-knob row 6 landing already assumed at P8; anything else
   lands during the seat window ⇒ re-run P9/P10 inventory at commit step.

## 7. Commit spec

- **Own-path list (exactly):** `host/gx/dl/gx_dl.mk` · `host/gx/dl/gx_logo_driver.cpp` ·
  landing-receipt doc `docs/p3-t6a-land-1.md` (seat writes; states grep figures per
  intake-greps-govern, incl. flag-0 proof grep + A1–A6 landed lines for T4 re-grep).
  `git add` per-path only — **no -A**.
- **Claims==stat:** message file list == `git show --stat` file list, exactly.
- **Message skeleton:** `P3-T6A-LAND-1 (build seat, SEAT 7 row 7, 1 event/cap 2, ZERO-BUILD
  until battery; HEAD <sha> verified same-turn at write AND commit step; submodule gitlink
  8369a016f ls-tree same-turn, checkout untouched): <what typed: A1 INPUT trio from landed
  bringup.mk verbatim, A2 sub-make rule tabs-preserved, A3/A4 link grows, A5 -Ihost/input/
  include, A6 pump-gated wrapper at :90 + NEW include; kbd twin stays note-only>; battery:
  hg3 67/68 Δ0 (zero CHECKs added), driver 42 Δ0, menu 14/14, logo/av1/link/ladder all Δ0
  per §5, flag-0 vector byte-identical (proof grep in receipt), pump-flip sites host/gx = 0
  at landing, waiver PRE==POST; stops honored per §6; disc paths never printed; no -A/amend/
  push/kanban; Scott Lowry identity. Claims==stat: <own-path list>`
- **Forbidden:** push, amend (drift disclosed append-style in next own-path commit), kanban,
  touching sibling-owned docs (`p3-repin-426-8.md`, `p3-a3fix-seat-brief-1.md`,
  `p3-t2-seat-brief-1.md`, `p3-backhalf-reconcile-1.md`, `p3-era-color-census-1.md`,
  `p3-t6b-intake-1.md` stay out), reading the dirty working tree as source.

## 8. HARD CAP

**HARD CAP 40 min seat wall-clock.** At cap: commit PARTIAL — own-path code already typed plus
this brief's unfinished grep rows explicitly flagged (grep command + expected vs observed),
stop-datum line citing the blocker; never push, never exceed event cap, never type blind past
cap.

*Claims==stat: docs/p3-t6a-seat-brief-1.md*

DRIFT DISCLOSURE (append-only, own-path, ZERO-BUILD, HEAD c620ec4 verified same-turn): this
brief's content landed in sibling commit `fe104dc` (2-file stat) — own-path `git add` staged at
seat lane, but the shared index swept it into the a3fix-brief commit before this lane's commit
step (index.lock race); content byte-identical to authored text, no sibling edit of this file
(`c620ec4` receipt concurs). Own-path commit `HEAD` = this append only. Claims==stat:
docs/p3-t6a-seat-brief-1.md (append-only, 1 file)

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L15. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
