# P3-DISPATCH-PACK-3 — title-chain wake-pack: single intake for the next 5 seat wakes (ZERO-BUILD, docs only)

**Write-step HEAD:** `38477ed` (P3-WAKECARDS-REFRESH-1, sibling lane; re-resolved same-turn at write — commit-step re-resolved same-turn at commit). Branch `main`. ZERO-BUILD — no make/ninja/run.sh/preview/binary, no `build/` writes; committed reads `git show HEAD:` / `git ls-tree` / `git log` / `git status --porcelain` (read-only, never staged) only; working tree never read as source — the T2 seat is live under `host/bringup` (5 working-tree-modified files: `bringup.mk` / `gen_ladder9_trial.py` / `hg3_trial_seam.cpp` / `ladder7_run_prelude.h` / `ladder9_trial_prelude.h` — NEVER read, never staged, never touched by this lane); sibling docs cited read-only, never staged or touched; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity. Claims==stat: docs/p3-dispatch-pack-3.md (1 file).

**Purpose:** collapse the remaining title-chain wakes to typing. Six chain rungs in order — T2 (RUNNING) → T3 → BK → T6a → T4-synth → T5-synth. T2 is the only rung not PARKED (reseat `b21b669` landed; seat in flight). Every row below is a wake-prep sheet the next 5 seat wakes (T3 / BK / T6a / T4-synth / T5-synth) type from — replacing the scattered wake-prep docs as single intake. No card contents are duplicated: every row cites the owning wake-prep by path+sha; the seat reads the cited doc first.

**Baseline block (live @write-step HEAD):**

- **gitlink** `external/pso-decomp`: `8369a016f…` (ls-tree same-turn) — MUST-NOT move (#432 land-or-die; pin HELD — see §B).
- **waiver** `host/bringup/waiver-header.sha256`: `93f0e5fa…` (cut -c1-8) — any other sha needs Scott's explicit OK.
- **Dirt state (live):** committed tree 0 M (trio committed via `b21b669` P3-RC-RESEAT-2); working-tree 5 M under `host/bringup/` — **T2 seat live payload, never read/staged/touched**; untracked = 6 lines (5 `build/` dirs `build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/` + `scratch/` — shape only, do NOT chase ghost dirt); staged set EMPTY.
- **In-flight state:** R-c' landed — `b21b669` P3-RC-RESEAT-2 (19/19 PASS + run.sh rc=0; trio committed 0 M; menu leg green-path with committed R-c chrome-supply hunk, exit-3 grammar live). **T2 seat RUNNING** — anchored `^P3-T2-SEAT-1` == 0 at write-step (wake flips). Trio `gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh` committed; NEVER read as source; NEVER staged.
- **Post-R-c' meter truth (baked; see §D — do NOT re-verify at wake):** RB_CANARY_MAX **12** @`:57` · CHECK file-grep **9** (call-site 9) · spawn_canary **13 lines / 12 calls** (ids 1–12; ids 9–12 = CA-R1..4) · A88C5A36FCE92E31 **2** · `gx_menu_driver.cpp` **616 L** · logo driver **42 naive / 41 call-site** · 1787 L · menu preview **19/19** (receipt-verified, not re-derivable zero-build) · preview.sh **342 L** · stats `vtxdesc_cmds=3 dl_calls=3 clrpos_flushes=0 verts=100 tris=50 presented=1 verify_failures=0` · run.sh rc=0 (15 EXIT=0 lines, 14 distinct legs) · waiver `93f0e5fa` · gitlink `8369a016f…` · hg3 **64 label / 63 truth** (T3-unlanded — Δ0) · g9_log cap **256** (T3-unlanded marker, `g9_log[256]` @`:28`, `[512]` == 0) · trio pins `c5dbc75d…/18011 B` · `d5ede9bb…/29799 B` · `0da56e92…/12082 B` (stable) · alternation 6-subject (`:54` count==1, `:6`/`:55` usage lines count==2) · H-B anchor `gxh_dl_draw_plate` :107-110.
- **wake-cards-45-1.md refresh:** **LANDED** — `38477ed` (P3-WAKECARDS-REFRESH-1, zero-build, append-only dated refresh block, own-path single-blob commit, HEAD 51c812f): R-c' card DONE (19/19 + run.sh rc=0 + verify_failures=0; trio committed 0 M; trio-dirt premises SUPERSEDED); WAKE-Rc-LANDED SATISFIED; WAKE-T2-LANDED PENDING SEAT VERDICT (`^P3-T2-SEAT-1` == 0); T3/BK/T6a/T4-synth/T5-synth all OPEN, wake-prep docs landed (`8bbe068` / `51c812f` / `e17e498` / `6865867` / `51c812f`); pin-bump DEFERRED to seat-clear (6be7983 + 9de948a: bump-with-433-wait; do NOT bump now); corrections driver 616L / menu 19/19 LANDED-TRUTH / preview.sh 342L / gitlink + waiver held.
- **bkt6a wake-prep:** **LANDED** — `51c812f` (P3-BKT6A-WAKEPREP-1): docs/p3-bkt6a-wakeprep-1.md — BK + T6a wake-fire prep, both rungs armed. NOT ABSENT (the task's PACKED-FROM-ARM fallback was superseded mid-lane by the landed wakeprep; cited as LANDED, arm doc kept as base).

---

## §A — Rung table (single intake; T2 RUNNING + 5 remaining rungs)

| # | Rung | Status | Anchored trigger grep | Wake-prep doc (cite, never duplicate) | Seat caps | One-line gate summary | Predecessor |
|---|---|---|---|---|---|---|---|
| 1 | T2 (lobby title scene real supply leg; SEAT 4) | **RUNNING** | `^P3-RC-RESEAT-2` == 1 (landed `b21b669`; reseat attempt-1 `579217b` STOP-datum superseded) — T2's own landing gate = `^P3-T2-SEAT-1` == 1 + 19/19/verify_failures=0/run.sh rc=0 + post-R-c' meters | `docs/p3-t2-wakeprep-1.md` (`1bade09` + `9c517b6` T2-CHAIN-1 stamp) | E1+E2 typ 2 / cap 4 · HARD CAP 50 min seat wall-clock · wake-card 30-min cap · PARTIAL-at-cap | Dispatch-gate: `19/19 PASS` + `verify_failures=0` + `run.sh rc=0` same-run (`b21b669` carries 19/19 + run.sh rc=0; verify_failures=0 presence DISCLOSED as disagreement — T2-CHAIN-1 stamp says ABSENT, t4synth wakeprep §1 re-read says PRESENT — re-grep the landing commit's own files; do NOT dispatch on an unproven gate) | R-c' (`b21b669`, landed) |
| 2 | T3 (TTitleScene ctor real; SEAT 5) | PARKED | `^P3-T2-SEAT-1` == 1 (tip-position-agnostic) AND `tts` == 1 (`git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -c '"tts"'`) AND `g9_t2_` ≥ 1 AND `title_scene_instance` ≥ 1 (`git grep -c 'title_scene_instance' HEAD -- host/ \| wc -l`); T3-unlanded marker MUST read `g9_log[256]` == 1 @`:28` / `[512]` == 0 | `docs/p3-t3-wakeprep-1.md` (`8bbe068`) | 1 event / cap 2 · HARD CAP 50 min seat wall-clock · wake-card 30-min cap | T2 landed; hg3 64/63 → 68/67 (+4, TD-FOLD-2 single HG3.282 block, 4 CHECKs, anchor after 281f close :441, needle == 1 @:443); g9_log 256→512 atomic flip; EV-4 def-row drop (T2 owns the def); EV-5 stack below T2's g9_t2_ counters | T2 |
| 3 | BK (brand knob; SEAT 6) | PARKED | `^P3-T3-SEAT-1` == 1 AND T3-landed meters (hg3 68 label / 67 truth; g9_log 512) AND `GX_LOGO_BRAND` == 0 (pre-land marker — MUST flip ≥1 at BK landing) | `docs/p3-bkt6a-wakeprep-1.md` (`51c812f` — BK §1; arm doc `docs/p3-bkt6a-arm-1.md` `30bb230` + `e7c9431` skip-note as base) | 1 event / cap 2 · HARD CAP 40 min seat wall-clock · wake-card 30-min cap | T3 landed; BK-TYPES-NOT-CLEAN (seat-time re-grep, stop-8/P13) — 20 driver spans +7 re-typed at seat; bkt6a-hunkretype `1cc22a8` LANDED (not in-flight); 0.4964 MUST-NOT-FIRE (4-gate fingerprint set (a)–(d), 4a4efc3) | T3 |
| 4 | T6a (gx_dl.mk + A6 pump-gated wrapper; SEAT 7) | PARKED | `^P3-BRANDKNOB-LAND-1` == 1 AND `GX_LOGO_BRAND` ≥ 1 AND driver 42/41 UNMOVED AND hg3 68/67 | `docs/p3-bkt6a-wakeprep-1.md` (`51c812f` — T6a §2; arm doc `30bb230` + `e7c9431` skip-note as base) | 1 event / cap 2 · HARD CAP 40 min seat wall-clock · wake-card 30-min cap | BK landed; A1–A6 needles STANDS (A1 `BRINGUP   :=` :9 · A2 `$(OUT)/gen:` :52 · A3 :84 · A4 :89 · A5 `L6CXXFLAGS :=` :42 · A6 stub :90); substrates :106/:138 → live :104/:136 (-2); trio +1/+3 → live :30-32/:417-418; P10 drift note; P11 mirror trio text; P12 `pso_input_pump_live` == 0 in host/gx | BK |
| 5 | T4-synth (synth title receipt; SEAT 8) | PARKED | `^P3-T6A-LAND-1` == 1 AND P2 (T2+T3 landed: hg3 67/68, g9_log 512) AND P4 (BK/T6a landed: `^P3-BRANDKNOB-LAND-1` == 1, `^P3-T6A-LAND-1` == 1, GX_LOGO_BRAND ≥ 1, mk link rows moved) AND B4 k4 pinned at THIS landing receipt (11 or 12) AND era-art gate still 0 (Title_eng absent → synth-only) | `docs/p3-t4synth-wakeprep-1.md` (`e17e498`) | 3 typ / 4 cap · HARD CAP 45 min seat wall-clock · wake-card 30-min cap | P2+P4+B4 met; P1 SATISFIED-SINCE (f82e564); waiver STANDS; P3 R-c' SATISFIED-SINCE (b21b669); dispatch gate NOT met at wake until T6a lands — T4-synth PARKED behind T6a | T6a |
| 6 | T5-synth (N=121 synth blink leg; SEAT 9) | PARKED | `^P3-T4-SYNTH-1 ` == 1 (anchored, trailing space — unanchored `grep -i 'P3-T4-SYNTH-1'` prints 4 false hits; do NOT use it) AND receipt `docs/p3-t4-synth-1.md` present with k4 11/12 + SG-3 wire-stream golden AND title surface ≥ 1 (ls-tree title ≥ 1 / preview.sh title-synth|title-genuine ≥ 1 / mk `title:` ≥ 1 / gx_title_driver.cpp `GX_TITLE_` ≥ 1) AND pointer doc `docs/p3-t45-post-land-recheck-1.md` verdict READY-AT-LANDING | `docs/p3-t5-wakeprep-1.md` (`6865867` — landed mid-lane) | 1–2 typ / 2 cap · HARD CAP 35 min seat wall-clock · wake-card 30-min cap | T4-synth landed; synth-line ONLY (LEG 1); LEG 2/3 stay byte-gated (Title_eng 0/12 OPEN — A1 owner blocker); bytes arrive → full-look upgrade (LEG 1 + LEG 2); terminal k4 = T4 receipt figure + 1–2 = 12–14 envelope | T4-synth |

**Trigger-state honesty (all rows):** at write-step HEAD `38477ed`, anchored greps == 0 for `^P3-T2-SEAT-1`, `^P3-T3-SEAT-1`, `^P3-BRANDKNOB-LAND-1`, `^P3-T6A-LAND-1`, `^P3-T4-SYNTH-1 ` — every rung is PARKED or RUNNING; wakes flip their own predecessor's gate. The wake-cards-45-1 cards' four triggers (R-c→T2, T2→T3, T3→BK, BK→T6a) are the same gate grammar; this pack is the single intake for them (+ T4-synth/T5-synth behind T6a).

**Per-rung read-first order (intake):** wake-prep doc (cited above) → seat brief (authority) → hunkretype/sliceprediff (needle authority, not retype) → consolidate (post-landing) → ledger ERRATA-7 (meters) → pin-bump interlock (§B). No row duplicates a card body — cite, never copy.

---

## §B — Pin-bump interlock (#432 / #433)

**State (live @write-step HEAD):** #432 MERGED `cd35f36fff` (squash-merge, single parent `4792e06d5a`, 73 files/+2107/−2433, 1 commit; band `8369a016f..cd35f36fff` = 6 commits). #433 OPEN (head `a033e672b6beb6f70c91265a62bf5edf447989ef`, base `4792e06d5a` — CONFLICTING vs new tip; 5 file-level conflict rows inherited, not re-screened). Pin `8369a016f` HELD.

**Recommendation — bump-with-433-wait (432-delta census `6be7983` + shift-stamp `9de948a`):**
- Do NOT bump now; do NOT bump to `cd35f36fff` as a fixed target. If #433 rebases+merges first, the tip extends the band again — bumping at cd35f36fff now would bounce the bump (4792e06d5a-era recipe against cd35f36fff, then re-bump).
- **SOP law: single bump at seat-clear straight to then-current tip** (never concurrent with the seat lane; TARGET = master tip fetched AT SEAT TIME). #433's 17 path-dead rows are SUPERSEDED and do NOT fire until #433 lands.
- **Gate:** v7/v8 seat batch green at `8369a016f` + R-c' reseat lands (trio committed — DONE via `b21b669`) + both PRs terminal state — then ONE bump to then-current tip. If #433 dies (closed unmerged) and seat-clear arrives, bump once to then-current tip (= cd35f36fff if nothing else lands).
- **Any gitlink move at wake/seat = STOP-census, escalate** (morning-pack row B only, #432-held; era-pin move at seat = STOP; never checkout, era reads object-level only).

**Shift-stamp rows (from `6be7983` §5 + `9de948a` §7 — the queued sheet-shift check + the shift-stamp lane output arms the post-bump errata wave; NOT fired at wake; seat-time, firing condition on gitlink move to cd35f36fff-or-later; cite, never retype at wake):**

| Doc / cite | Verdict at cd35f36fff |
|---|---|
| `docs/p3-t2-fixprep-1.md` — `PrsTextureLoad.cpp:46` | SURVIVES (`buf = alloc(0x100000);`, line unchanged) — no-action |
| `docs/p3-t2-fixprep-1.md` — `prs.cpp:83/:91` (`return -1;` / `return size;`) | SURVIVES (lines unchanged) — no-action |
| `docs/p3-t2-fixprep-1.md` — `TTitleScene.cpp` pin body :377-385 | STALE +1 line (tip :378-386) — re-anchor at seat |
| `docs/p3-t3-sliceprediff-1.md` — TTitleScene.cpp :208/:209/:321/:323/:334/:338/:339/:340/:345/:361/:365/:366/:388 | STALE +1 line (tip :209/:210/:322/:324/:335/:339/:340/:341/:346/:362/:366/:367/:389) — re-anchor at seat |
| `docs/p3-t3-sliceprediff-1.md` — `create_particle_controller(&v, 0x1E3, 1)` :361 | **DEAD** — tip literal is decimal `483` (pin :361 → tip :362) |
| `docs/p3-t3-sliceprediff-1.md` — `attract_timeout = 0x4B0;` :334 | **DEAD** — tip literal is decimal `1200` (pin :334 → tip :335) |
| `docs/p3-t3-sliceprediff-1.md` — `splits.txt:8031` (TTitleLogo unit lookup) | STALE — tip :8018 (−13) |
| `docs/p3-t3-sliceprediff-1.md` — TitleTextures.cpp:51-53; SystemBootInit.cpp:123 | SURVIVES (lines unchanged; TitleTextures.cpp:51-53 byte-identical) — no-action |
| `docs/p3-t3-sliceprediff-1.md` — TAdMultiPlyChrSelectGC.cpp:110; TTitleMenu.cpp:144; TTitleBackground.cpp:147; TAdMultiChgGameModeGC_Scenes.cpp:192 | STALE +1 line (tip :111/:145/:148/:193) — re-anchor at seat |
| `docs/p3-t3-sliceprediff-1.md` — TTitleLogo.h:12; TTitleScene.h pad_28/pad_30 :31/:33 | SURVIVES (unchanged) — no-action |
| `docs/p3-rd-tree-1.md` — era cites | PIN-BOUND @6b38b53837 — pre-existing stale-by-pin; #432 does NOT worsen the class (TObject.cpp anchor-home shift −40 at tip: sig anchors :280/:506/:572/:641 → :240/:466/:532/:601) |
| `docs/p3-supply-ask-1.md` / supply-gap-1.md / title-supply-1.md | PIN-BOUND @6b38b53837 — pre-existing stale-by-pin; #432 does NOT touch these files; TTitleScene.cpp :57-79 shifts +1 by the band |
| `docs/p3-supply-ask-consol-1.md` / -2.md | TObjPlayer_8023E480.cpp:46 (era-era, old path) PIN-BOUND @6b38b53837 — pre-existing; TWindowBase.cpp:874-882 STALE (content — lines unchanged but literals retyped 0x4A→74, 0x43→67, 0x40→64, 0x41→65 — not a line shift) |
| 8-item re-pin recipe — item 7 (guard re-verification at post-#432 head) | **UNVERIFIED / GATE** — seat-time (37/53 #430, 15/53 #431 must be re-verified at the post-#432 head; never green this lane) |

**Shift-stamp lane output:** the dated §7 stamp block in `docs/p3-432-delta-1.md` (`9de948a`, P3-SHIFT-STAMP-1, 2026-12-02) carries exactly the above as append-only stamp rows — 2 DEAD literal needles T3-era + splits.txt re-derive + +1-line shifts + SURVIVE no-action rows + item-7 carried as explicit seat-time GATE (UNVERIFIED). Firing condition: gitlink move to cd35f36fff-or-later. No shift-stamp rows are fired at wake, at this pack, or in any wake-prep doc.

**Anchor-home movers (TObject.cpp / render_util.cpp):** TObject.cpp 651 → 611 lines (4 sig anchors −40 each); render_util.cpp 511 → 525 lines (`set_cull_none` :38 → :103, +15; TU merge absorbs render_util_head.cpp 78 lines + RenderUtilData.cpp 9 lines). 8/8 re-pin recipe items CONFIRMED vs merged reality (one note: the prescreen's "23 commits" is a PR-branch count, not the merged body — merged = 1 squash commit).

---

## §C — FAIL-CLOSED law (verbatim, once — applies to ALL seats)

> genuine/menu suite legs run ONLY through host/gx/preview/preview.sh subjects, which export the gitignored local_assets env (GX_MENU_FON etc.); direct binary launches fail CLOSED by design — a missing-asset failure is NOT a code regression, rerun via the subject, never stop the seat on it.

---

## §D — Do-not-re-verify list (today's baked meters — the wake must NOT re-verify or re-type these)

**Wake-level re-verify (per rung, only):** the anchored trigger grep + the predecessor's content gates (tts == 1 / g9_t2_ ≥ 1 / title_scene_instance ≥ 1 / hg3 label+truth / g9_log marker / GX_LOGO_BRAND / title surface / pointer verdict / k4 / receipt presence) + waiver + gitlink + dirt shape + (for T5) pointer doc verdict. Nothing else.

**NEVER re-verify / re-type at wake (baked, today's truth — cite only):**

- Post-R-c' meters: RB_CANARY_MAX **12** @`:57` · CHECK file-grep **9** (call-site 9) · spawn_canary **13 lines / 12 calls** (ids 1–12) · A88C5A36FCE92E31 **2** · `gx_menu_driver.cpp` **616 L** · menu preview **19/19** (receipt-verified from `b21b669`, NOT re-derivable zero-build) · preview.sh **342 L** · stats `dl_calls=3 verts=100 tris=50 verify_failures=0` · waiver `93f0e5fa` · gitlink `8369a016f…` · committed tree 0 M (trio committed).
- Logo driver **42 naive / 41 call-site** (1787 L, Δ0 — BK MUST-NOT move) · driver **42/41** UNMOVED · hg3 **64 label / 63 truth** (T3-unlanded — do NOT expect 68/67 at T3 wake before T3 lands; at T3 landing expect 68/67) · g9_log cap **256** (T3-unlanded — do NOT expect 512 before T3 lands).
- Trio pins `c5dbc75d…/18011 B` · `d5ede9bb…/29799 B` · `0da56e92…/12082 B` (byte-exact :161-163 — any move = STOP-census) · alternation 6-subject (`:54` count==1, `:6`/`:55` usage lines count==2) · exit-3 grammar live (`grep -cF 'exit 3'` == 9) · H-B anchor `gxh_dl_draw_plate` :107-110 (symbol + signature STANDS).
- `0.4964` count == 0 (SUPERSEDED fingerprint — MUST-NOT-FIRE; do NOT STOP-branch on it; 4-gate fingerprint set (a)–(d) per 4a4efc3 is the live grammar).
- `^P3-RC-RESEAT-1` == 0 (579217b STOP-datum superseded; `b21b669` is the 2nd reseat) · `^P3-RC-RESEAT-2` == 1 (landed).
- Supply-pair fnv (`0xFC1F1EB79CB71A66`, 65606 B; `0xEB23B61F7CBA5376`, 607 B) + dims — committed-record claims, not re-derived zero-build.
- Menu 19/19 — RECEIPT-VERIFIED from `b21b669`; no host-side grep settles it (settle with the wake's run.sh rc=0 receipt, not a file grep).
- hg3/menu/driver/frames suite drift at seat → stop-6/revert/report (never re-type).

**What the wake MUST re-verify (predecessor gate rows only):** the anchored subject grep + content gates above; hg3 label/truth and g9_log cap (the T3 flip); GX_LOGO_BRAND (BK flip); mk link rows + `title:` presence (T6a/T4-synth flips); title surface + receipt + pointer verdict (T5 flips); waiver + gitlink + dirt shape (collision signals).

---

## §E — Discipline + stamp

Zero-build: no make/ninja/run.sh/preview/binary; committed reads only (`git show HEAD:` / `git ls-tree` / `git log` / `git status --porcelain`); working tree never read as source (T2 seat live under `host/bringup` never touched); sibling docs cited read-only, never staged or touched; submodule gitlink `8369a016f` ls-tree same-turn, checkout never touched; own-path add exactly `docs/p3-dispatch-pack-3.md`; no -A/amend/push/kanban; disc paths never printed; local_assets path-class only; Scott Lowry identity (Scott Lowry <Scott@ScottLowry.net>). Claims==stat: docs/p3-dispatch-pack-3.md (1 file).

**Dirt disclosure (write-step HEAD `38477ed`):** staged EMPTY; committed tree 0 M (trio committed); working-tree 5 M under `host/bringup/` (T2 seat live — `bringup.mk` / `gen_ladder9_trial.py` / `hg3_trial_seam.cpp` / `ladder7_run_prelude.h` / `ladder9_trial_prelude.h` — never read/staged/touched); untracked = 6 lines (5 build/ dirs + scratch/); sibling working-tree doc `docs/p3-wake-cards-45-1.md` modified by sibling lane (never staged/touched). In-flight sibling docs untouched: `docs/p3-t2-wakeprep-1.md` (`9c517b6`), `docs/p3-t3-wakeprep-1.md` (`8bbe068`), `docs/p3-bkt6a-wakeprep-1.md` (`51c812f`), `docs/p3-t4synth-wakeprep-1.md` (`e17e498`), `docs/p3-t5-wakeprep-1.md` (`6865867`), `docs/p3-432-delta-1.md` (`6be7983` + `9de948a` §7 stamp), `docs/p3-wake-cards-45-1.md` (`38477ed`).

**Landing-identity disclosure:** this pack's initial write was swept into sibling commit `38477ed` (P3-WAKECARDS-REFRESH-1) via an index race — the sibling's `git update-index --cacheinfo`-built commit rode my staged blob into the commit (sibling commit message/claims do NOT carry this file). NOT amended (no-amend law); this commit re-asserts the pack's landing identity with corrected content; the sibling commit is untouched.

**Cites ancestor-of-write-HEAD `38477ed` verified same-turn:** `b21b669` `9c517b6` `1bade09` `8bbe068` `e17e498` `6865867` `51c812f` `6be7983` `9de948a` `f2111ea` `38477ed` `e7c9431` `30bb230` `1cc22a8` `4a4efc3` `5e3e2fe` `b692adf` `140749d` `69857c5` `b4f8aed` `ee048ac` `c84a08b` `e8a591a` `73a430e` `3818bf5` `593bc64` `5f11d3a` `034fe1c` `9de948a` YES; `93f0e5fa` = waiver-LAW value, never ancestor-claimed; `6b38b53837`/`8369a016f` = pin-LAW values, never ancestor-claimed.

*Claims==stat: docs/p3-dispatch-pack-3.md (1 file).*

---

## §F — PACK-3-REFRESH-1 (dated 2026-12-02; T2 LANDED, T3 seat STOPPED — honest state)

**Write-step HEAD:** `b590ddb` (P3-T2-STALL-DATUM-1, sibling lane, docs-only; re-resolved same-turn at append). Branch `main`. Append-only dated refresh stamp — landed text above NEVER rewritten; zero-build, committed reads only (`git show HEAD:` / `git log` / `git grep` / `git ls-tree` / `git status --porcelain`); working tree never read as source (6 dirty `host/bringup/` files = T3 seat payload, sibling-owned — never read/staged/touched); sibling docs cited read-only, never staged/touched (incl. `docs/p3-t3-seat-stop-1.md` `1057347` + `docs/p3-t2-seat-stall-datum-1.md` `b590ddb`); submodule gitlink `8369a016f…` ls-tree same-turn, checkout untouched; own-path add exactly `docs/p3-dispatch-pack-3.md`; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity. Claims==stat: docs/p3-dispatch-pack-3.md (1 file).

**Premise note (disclosed):** the refresh brief's "T3 seat RUNNING now" premise is STALE as of this append — the repo shows the T3 seat STOPPED (Scott stop order 13:33; stop-datum `1057347`, landed; 6 host/ files left dirty AS PAYLOAD — `gen_ladder9_trial.py` / `hg3_trial_seam.cpp` / `hg3_trial_test.cpp` / `ladder7_run_prelude.h` / `ladder9_trial_prelude.h` / `ladder7_seam.cpp` — never read/staged/touched). This block reports the repo, not the premise.

**T2 row → LANDED `305c9e4`** (HEAD's ancestor; `^P3-T2-SEAT-1` == 1 verified same-turn — `git log --grep='^P3-T2-SEAT-1' --format='%H' | wc -l` → 1, sha = `305c9e4b8fdf3ccc586e0d742949fe88a509e4c2`; `git rev-list -1 --grep='^P3-T2-SEAT' HEAD` → same). Receipt greps verified at HEAD `b590ddb` via `git show HEAD:` (committed content — T3 payload is working-tree-only, uncommitted):
- `g9_t2_inner` ≥ 1 — `hg3_trial_seam.cpp` 5 lines (:48 decl + :161/:162/:163/:170 riders); `g9_t2_` total == 12/1/1 across `hg3_trial_seam.cpp` / `ladder7_run_prelude.h` / `ladder9_trial_prelude.h` (≥ 1 ✓);
- `load_streamed_prs_texture` decl+def == 2 — decl `ladder9_trial_prelude.h:156` (1) + def `hg3_trial_seam.cpp:169` (1); call site `gen_ladder9_trial.py:165` (1, not counted);
- `title_scene_instance` def == 1 in gen — emitted once at `gen_ladder9_trial.py:462` (T2 EV-4, T2 OWNS the def; guard :442 requires the era slice to carry the line exactly once; `grep -cF 'TTitleScene *title_scene_instance;'` → 2 = guard string :442 + the single emitted def :462);
- synth receipts (landing commit `305c9e4`, receipt-verified, NOT re-derived zero-build): SYNTHETIC banner + T2-S1 fnv1a64 `0xFC1F1EB79CB71A66`/65606 B two-source match + T2-S2 count 1 bound 1/21 expected 1 walk end 0x10046 == file end. hg3 **64 label / 63 truth** Δ0 (verified at HEAD: 64/63 — T2 added ZERO CHECKs); run.sh rc=0 + 19/19 (landing commit battery, receipt).

**T3 row → seat STOPPED** (stop-datum `1057347`; do NOT pre-verify its work — no needle re-checks, no hg3/g9_log flip verification, no seam/gen/prelude inspection; the T3 seat owns all of that; payload under `host/bringup/` is dirty, sibling-owned, untouched). T3's landing gate (unverified) = `^P3-T3-SEAT-1` == 1 (STILL 0) + hg3 64/63 → 68/67 (+4, TD-FOLD-2 single HG3.282 block, 4 CHECKs) + g9_log 256→512 + EV-4 def-row drop (T2 owns the def) + EV-5 stack below T2's `g9_t2_` counters. Resume per `1057347`: finish T-d per §2.5 + E5 + pad_28/30 seat correction, run.sh, hg3 must land exactly 68/67, ONE `P3-T3-SEAT-1` commit.

**Downstream trigger greps re-listed (T2-landed predecessor SATISFIED; T3 still NOT landed — BK/T6a/T4-synth/T5-synth all still gated):**

| # | Rung | Trigger (re-listed @HEAD `b590ddb`) | State |
|---|---|---|---|
| 2 | T3 | `^P3-T2-SEAT-1` == 1 ✓ SATISFIED (`305c9e4`); content gates ✓ (above); T3-unlanded marker MUST read `g9_log[256]` == 1 @`:28` (verified: `hg3_trial_seam.cpp:28` `const char *g9_log[256];` / :29 `if (g9_log_n < 256)`) / `g9_log[512]` == 0 (verified: 0 hits); hg3 64 label / 63 truth Δ0 ✓ | seat STOPPED — resume per stop-datum |
| 3 | BK | `^P3-T3-SEAT-1` == 1 (STILL 0 — stop-datum `1057347` is not a landing) AND T3-landed meters (hg3 68 label / 67 truth; g9_log 512) AND `GX_LOGO_BRAND` == 0 (pre-land marker — MUST flip ≥1 at BK landing) | PARKED |
| 4 | T6a | `^P3-BRANDKNOB-LAND-1` == 1 (STILL 0) AND `GX_LOGO_BRAND` ≥ 1 AND driver 42/41 UNMOVED AND hg3 68/67 | PARKED |
| 5 | T4-synth | `^P3-T6A-LAND-1` == 1 (STILL 0) AND P2 (T2+T3 landed: hg3 67/68, g9_log 512) AND P4 (BK/T6a landed: `^P3-BRANDKNOB-LAND-1` == 1, `^P3-T6A-LAND-1` == 1, GX_LOGO_BRAND ≥ 1, mk link rows moved) AND B4 k4 pinned at THIS landing receipt (11 or 12) AND era-art gate still 0 (Title_eng absent → synth-only) | PARKED |
| 6 | T5-synth | `^P3-T4-SYNTH-1 ` == 1 (anchored, trailing space — unanchored `grep -i` prints 4 false hits; do NOT use it — STILL 0) AND receipt `docs/p3-t4-synth-1.md` present with k4 11/12 + SG-3 wire-stream golden AND title surface ≥ 1 (ls-tree title ≥ 1 / preview.sh title-synth|title-genuine ≥ 1 / mk `title:` ≥ 1 / gx_title_driver.cpp `GX_TITLE_` ≥ 1) AND pointer doc `docs/p3-t45-post-land-recheck-1.md` verdict READY-AT-LANDING | PARKED |

**Trigger-state honesty (re-listed @`b590ddb`):** anchored greps == 1 only for `^P3-T2-SEAT-1` (landed `305c9e4`) and `^P3-RC-RESEAT-2` (landed `b21b669`); `^P3-RC-RESEAT-1` == 1 (`579217b` STOP-datum, superseded — pack-3 §D's baked `== 0` for it is stale and is NOT re-carried); `^P3-T3-SEAT-1` == 0; `^P3-BRANDKNOB-LAND-1` == 0; `^P3-T6A-LAND-1` == 0; `^P3-T4-SYNTH-1 ` == 0. **Pack-3 §A T3-row baked `tts` == 1 is STALE post-T2** — live `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c '"tts"'` → **4** (:62 SRC entry / :160 slice_fn / :168 closer-arg / :443 guard — T2's own landed rows; pre-T2 at `38477ed`/`eecbe33` it was 0). The pack-3/t3-wakeprep §3 baked "== 1" expectation no longer matches live reality — the wake reads the T2-landed content gates above, not the stale count.

**§B pin-bump interlock — bump STAYS DEFERRED:** T3 not cleared (stop-datum + dirty payload) — seat-clear rule. Single bump only at seat-clear straight to then-current tip (never concurrent with the seat lane; TARGET = master tip fetched AT SEAT TIME); gate = v7/v8 seat batch green at `8369a016f` + R-c' reseat lands (DONE `b21b669`) + both PRs terminal (#432 merged `cd35f36fff` / #433 OPEN CONFLICTING — not terminal). Do NOT bump to `cd35f36fff` as a fixed target (#433 rebases → band extends). Any gitlink move at wake/seat = STOP-census, escalate. Pin `8369a016f…` HELD (ls-tree same-turn: `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975`); waiver `93f0e5fa` held (`cut -c1-8` same-turn).

**Post-T2 do-not-re-verify (one line — each remaining wake must NOT re-verify):** the loader — `load_streamed_prs_texture` decl (`ladder9_trial_prelude.h:156`) + def (`hg3_trial_seam.cpp:169`) present, 2 total — never re-derive the loader body; EV-4 `title_scene_instance` def — T2-owned (`gen_ladder9_trial.py:462`), never double-define (T3 drops its own row; T2's own landed def is the single source); synth receipts — T2-S1 fnv1a64 `0xFC1F1EB79CB71A66`/65606 B two-source match + T2-S2 count 1 bound 1/21 expected 1 walk end 0x10046 == file end — proven at landing (`305c9e4`, receipt-verified), never re-derived zero-build.

**Dirt disclosure (write-step HEAD `b590ddb`):** staged EMPTY at append; working tree 6 M under `host/bringup/` (T3 payload — sibling-owned, never read/staged/touched); untracked = 6 lines (5 `build/` dirs `build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/` + `scratch/` — shape only, do NOT chase ghost dirt). In-flight sibling docs untouched.

**Cites ancestor-of-HEAD `b590ddb` verified same-turn:** `305c9e4` (T2 landed, HEAD's ancestor) YES · `802e71d` (pack-3 write) YES · `38477ed` (wake-cards-45-1 refresh) YES · `1bade09` (T2 wakeprep) YES · `9c517b6` (T2-CHAIN-1 stamp) YES · `8bbe068` (T3 wakeprep) YES · `51c812f` (bkt6a wakeprep) YES · `e17e498` (T4-synth wakeprep) YES · `6865867` (T5-synth wakeprep) YES · `6be7983` (432-delta census) YES · `9de948a` (shift-stamp) YES · `b21b669` (R-c' reseat) YES · `afba832` (T4B stamp) YES · `4a4efc3` (4-gate fingerprint) YES · `1cc22a8` (hunkretype) YES · `e7c9431`/`30bb230` (arm base) YES · `1057347` (T3 stop-datum) YES · `b590ddb` (stall-datum, self) YES. (`93f0e5fa`/`6b38b53837`/`8369a016f` = waiver/pin/gitlink LAW values — never ancestor-claimed.)

**Landing-identity disclosure:** append-only dated stamp; landed text above NEVER rewritten; no -A/amend/push/kanban; disc paths never printed; local_assets path-class only; Scott Lowry identity (Scott Lowry <Scott@ScottLowry.net>). Claims==stat: docs/p3-dispatch-pack-3.md (1 file).

---

**P3-T2L-STAMP-1 (2026-12-02) — collapse pointer (append-only, zero-build, own-path explicit pathspec; committed reads only — host/ working tree never read/staged/touched, T3 seat stopped-as-payload per 1057347; submodule gitlink 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** The T2-landing fact class for this doc is ALREADY stamped — sibling lane P3-PACK3-REFRESH-1 (fab48bc, 2026-12-02) fired §F with T2 row → LANDED 305c9e4 (`^P3-T2-SEAT-1` == 1; g9_t2_ 12/1/1 across 3 files; loader decl+def 2; title_scene_instance def == 1; hg3 64/63 Δ0; synth receipts fnv 0xFC1F1EB79CB71A66) + T3 row → seat STOPPED (1057347; 6 host/ files dirty as payload; `^P3-T3-SEAT-1` == 0) + downstream trigger greps re-listed (T3 gated; BK/T6a/T4-synth/T5-synth all PARKED) + pack-3 §A tts ==1 stale note (live 4) + pin-bump deferred + post-T2 do-not-re-verify. No re-append of the fact content (collapse pointer per house pattern — no duplicate stamps).

1. **T2 row / tts==1 stale rows — pointer.** stale: §A row 1 Status "RUNNING" + §A row 2 trigger grep "tts == 1" (baseline block "T2 seat RUNNING"); corrected: T2 LANDED at 305c9e4 (see §F block above; tts live 4 — semantic ≥1, NOT ==1); re-check: `git rev-list -1 --grep='^P3-T2-SEAT-1' HEAD` → 305c9e4b8fdf…; `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c '\"tts\"'` → 4.

Claims==stat: docs/p3-dispatch-pack-3.md (1 file).
