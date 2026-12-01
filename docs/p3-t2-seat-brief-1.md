# P3-T2-SEAT-BRIEF-1 — paste-ready SEAT 4 dispatch: T2 FULL seat (synth title receipts)

Authored at pso-metal HEAD `5c2e44e` (`git rev-parse` same-turn; `git show HEAD:docs/p3-t2-presheet-1.md | grep -cF '## 10 — SHIFT-ERRATA'` = 1 — §10 landed). Submodule READ-ONLY detached `8369a016f` (gitlink; era reads `git show <pin>:<path>` object-level only, checkout never touched). Dispatches verbatim when unlocked (morning-pack §8 order rows 1–3 landed: v8-batch, a3-fix, R-c). Governing status: T2 FULL seat synth-walkable, stop-1 discharged (morning-pack §7.4); anchor precheck CLEAR with 1 errata line (precheck-1 §2 seat-4 row `ca63288`, folded into t2 §10). ZERO-BUILD for THIS lane; the seat IS the build seat holder.

## 1 — Role / cap

- **Build seat holder** (exactly one lane runs make/test binaries; every cite below re-anchors at seat HEAD same-turn — tips move mid-wave).
- **Events:** typical 2 / **cap 4** (t2 §9.7 corrected estimate — supersedes §8 row-4 "2/3"; +1 fix-retry headroom for the PRS-link leg). E1 = flip + CI-default run (no env). E2 = synth supply run (receipts + fnv two-source).
- **HARD CAP 50 min:** at cap, commit PARTIAL with explicit NOT-seat-ready rows — the ETA signal beats grinding.
- One commit: landing receipt or stop-datum. Law-free rung (landplan §3 via t2 §9.7): a3-free, bytes-free.

## 2 — Read list (governing sections)

| doc | governs |
|---|---|
| `docs/p3-t2-presheet-1.md` | **§9 + §10 = SOLE T2 AUTHORITY** (pre-§9 §2.1-H1b/§3.2/§4-G4/§5-stop1/§6-stop1-2 struck/superseded); §2.2 H2 carrier + §3.1 H3a stand as typed |
| `docs/p3-t23-intake-1.md` | §2 meter grammar (truth/label, collision detector), §4 T2 card (preconditions/MUST-NOT/MAY), §5 standing stops, §6 NOT-typable-blind |
| `docs/p3-synth-title-1.md` | §1 artifact goldens, §5 env contract, §6 honest limits — the T2 E2 input supply |
| `docs/p3-meter-ledger-1.md` | §0 measurement law (menu meter = run.sh printf, NOT file grep), §2 row 4, §5 T2 card, **ERRATA-4 §E** (all Δ0 landing-state-relative) + **§F** (waiver law) |
| `docs/p3-post-v8-anchor-precheck-1.md` | §1 T2 table (8 rows: 0 BROKEN, 1 text-safe SHIFT +5), §2 seat-4 verdict CLEAR with 1 errata |
| `docs/p3-repin-426-6.md` §6/§7 + `docs/p3-repin-426-7.md` §5 | v8/v9 batch file surface = the landed state your cites ride (mk/H2 cite drift) |
| `docs/p3-backhalf-reconcile-1.md` | §1 truth table — T2 rides as B2 blocker for T4/T5; your landing unblocks that line |
| `docs/p3-morning-pack-1.md` | §7.4 (synth-walkable row) + §8 row 4 |
| `AGENTS.md` | binding lane law — never restated |

## 3 — Preconditions (exact commands, ALL at seat HEAD same-turn; any fail ⇒ STOP §6)

```bash
git rev-parse HEAD                                                   # P0: record; all brief cites re-anchor to THIS sha
git ls-tree HEAD external/pso-decomp                                 # P1: must show 8369a016f… — see stop-PIN below
git show HEAD:host/input/include/pso_input.h | grep -cF 'ControllerInputContext *pad'   # P2 v8-H4 landed: == 3 (1 today = pre-H4 :71 only ⇒ v8 unlanded ⇒ STOP)
git show HEAD:host/gx/vi_branch.mk | grep -cF 'DECOMP_SHA := 8369a016f'                 # P3 v9-VP1 landed: == 1
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8          # P4: == 93f0e5fa (v8 landed the 13). d4382fcd ⇒ v8 NOT landed ⇒ STOP
git log --oneline -30 | grep -m1 -iE 'P3-RC-SEAT|R-C.*SEAT'          # P5: R-c landed (content gate P6 is authoritative if subject drifts)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF '#define RB_CANARY_MAX 12'       # P6: == 1 (a3-fix alone = 8 ⇒ row-3 unlanded ⇒ STOP)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF 'A88C5A36'    # P7 R-c §8.1 page-anchor paste proxy: >= 1; TRUE menu 14/14 only from run.sh printf at E1 (ledger §0: file grep ≠ menu meter)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cF 'g9_log[256]'                   # P8: == 1 — T3-unlanded marker. 512 ⇒ T3 landed first = queue violation ⇒ STOP
git show HEAD:docs/p3-t2-presheet-1.md | grep -cF '## 10 — SHIFT-ERRATA'                 # P9: == 1 (SHIFT errata applied)
git show HEAD:host/bringup/include/ladder9_trial_prelude.h | grep -nF 'extern char pso_system_card_filename[0x20];'   # P10: count==1, cite :135 post-v7b (:130 pre-batch — text-authoritative, needle-not-line)
ls host/bringup/local_assets/title_synth.gvm host/bringup/local_assets/title_synth.slices.json   # P11: both present. ABSENT ⇒ STOP, NEVER fabricate (path-class only; bytes never committed/printed)
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF '"chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),'   # P12 H1a [post-v5]: == 1 (old _8001ED80 text == 0)
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF '"tts"'   # P13: == 0 (append-safe)
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF '# ---------------- HG3-275 S8: run_load_callback_table (forward walker) -------'  # P14: == 1
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cF 'int g9_tail_calls[6];'         # P15 H3a: == 1
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cF 'P9_LD(23, "ld:lobby.init_title_scene")   P9_RL(23, "rl:lobby.destroy_global")'     # P16 H3b: == 1
git show HEAD:host/bringup/bringup.mk | grep -cF '$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o'               # P17 §9.6: == 1 (line :585 clean-HEAD vs :588 post-v8 — CONDITIONAL §8)
git grep -c 'title_scene_instance' HEAD -- host/ | wc -l             # P18: == 0 — EV-4 link gap still live ⇒ T2 owns the def (first-lander)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('     # P19: == 64 (label) = truth 63 — intake baseline
```

## 4 — Hunk pointers

- **Sole authority = t2 §9 errata hunks** (pre-§9 struck): **§9.1** H3b FULL replacement body (PRS magic-sniff, 0x100000 budget cap, `GX_TITLE_SYNTHETIC` opt-in refuse, `expected = min(21, count)` G4, banner + `[SYNTHETIC]` receipt prefixes); **§9.2** H1b corrected rows (bare `update_menu_cursor();` per tip :379 — pin form `TLobby::` DEAD; PLUS `keep(*emit_data("tts", ["TTitleScene *title_scene_instance;"]))` — T2 ADDS the def, T3 drops its own at its intake); **§9.3** H1a [post-v5] needle + intake re-count table; **§9.4** G4 restatement (synth⇒1+banner, real⇒21); **§9.6** ONE `bringup.mk` prereq pair `$(GEN)/prs_glue.o $(OUT)/prs_support.o`; **§10 SHIFT-errata** — H2 base cite `:130`→`:135`, needle TEXT unchanged, count==1 governs. §2.2 H2 carrier block and §3.1 H3a counters stand as typed. T2 = ZERO edits to `hg3_trial_test.cpp`; `P9_RL(23, …)` kept verbatim.
- **Needle-not-line law** (t23 §6, precheck §1 mk row): apply by full-text needle, every old side asserted count==1 at seat HEAD immediately before its insert; line numbers informational only.
- **EV-3 = RETYPE-to-successor**, ruled per **t23 §6 + t3 §7 E7** (cited, NOT duplicated here): the `TUnk_804EE470` name is dead @`8369a016f` (0 hits) — the gitlink IS `8369a016f`, so pin-flagging is unavailable; successor family = `TTitleLogo`. **T2 types ZERO `TUnk_804EE470` references** — that retype work belongs to T3's hunks; T2 seat never pulls it forward.

## 5 — Battery / meter (t23 §2 grammar; truth = run.sh printf, label = naive `grep -c 'CHECK('` = truth+1)

- **hg3_trial:** intake label-grep 64 (truth 63) → **landing 64 (63), Δ0, zero CHECK adds.** Any T2-receipt grep ≠ 64 = **collision detector fired** — STOP, not meter growth (t23 §2).
- **menu 14/14** (run.sh printf, post-R-c, ledger C3 — file-grep forbidden as meter) · **driver naive 42 Δ0** · **logo fixture 13/13 · genuine 13/13 · frames 24/24 · exit 37/37 · settled 25/25 · link 8/8 · prs 16/16 · ladder7 62/62 · walk 26/26 · input 17/17 · HG2 270/270 · AV-1 10/10 · run.sh EXIT=0 ×14 — all Δ0.** Per ERRATA-4 §E every Δ0 reads "relative to the v8-landed, probe-green state" (P2–P4 enforce that state before you start).
- **E2 synth receipt legs** (env per synth-title §5, path-class values only): `GX_TITLE_GVM=<local_assets path-class>/title_synth.gvm`, `GX_TITLE_SYNTHETIC=1`, `GX_TITLE_EXIT` rides inheritance, `GX_TITLE_SLICES` INTENTIONALLY UNSET. Required prints: banner line `SYNTHETIC title supply — NOT era art`, `T2-S1 supply receipt: [SYNTHETIC]` (fnv1a64, path withheld), `T2-S2 walk receipt: [SYNTHETIC]` with `count 1, bound-by-name 1/21 (expected 1)`, walk end == file end. **G3 two-source, runtime only:** loader fnv vs sidecar golden `0xFC1F1EB79CB71A66` (gvm; repo prime `0x100000001B3`) compared in python same-turn — never a compiled-in hash (F6.1).
- **Pins MUST-NOT-MOVE (collision STOP on any move):** gitlink/submodule `8369a016f` · trio+sizes `c5dbc75d…`/18011 B, `d5ede9bb…`/29799 B, `0da56e92…`/12082 B · `L9S2_*` census macros · supply goldens sinbd `0x580CC3F5…` / hyouji_a `0x7818A36A…` / font `0xBD4DD1C8…` · `hg3_trial_test.cpp` byte-identical incl. note vectors `:118`/`:395` · RB_CANARY id space: **T2 consumes ZERO ids** · **waiver law: `93f0e5fa…` is the ONLY accepted sha post-v8; any other hash move needs Scott's explicit OK** (ERRATA-4 §F; grep landed header, never re-type it).
- **MAY (legit moves, not collisions):** `gen/ladder9_trial_glue.cpp` regen manifest+fnv (gen edited ⇒ fail-loud drift-guard re-cert, AGENTS §2) · `gen:` print count +1 · seam TU hash · bringup.mk one prereq pair (§9.6).

## 6 — Stops

- **t2 §6 stops 3–7 STAND** (fmt outside landed decode set ⇒ STOP at ROUTING consumer, T2 records only; byte-green suite drift ⇒ revert; re-pin v4 mid-seat ⇒ STOP that slice only; walk-end/bound fail on real bytes ⇒ stop-6 loud; T1-style edits beyond test file touching §2 files ⇒ re-anchor all needles). **Stop-1 discharged, stop-2 superseded: T2 lands FULLY on synth (E1 + E2-synth labeled) — never parse-only** (t2 §9.5; only T4 STOPs on bytes).
- **t23 §5 standing stops:** any byte-green suite drift ⇒ revert; any §4-UNMOVED pin moved ⇒ collision STOP.
- **NEW — era-pin rule: ANY era-pin move at seat time (gitlink or submodule checkout ≠ `8369a016f`) = STOP — the bump is HELD for upstream #432 land-or-die** (morning-pack §8 row B; ERRATA-4 §A: v8 does NOT move it). Never chase a tip mid-seat.
- **Synth input pair absent (P11) = STOP. Never fabricate supply bytes** — regeneration is the supply lane's duty (synth-title §4), not the seat's.
- Precondition fail (P1–P19) = STOP before first build event; commit stop-datum with the failing command output summarized.
- 50-min cap ⇒ commit PARTIAL, NOT-seat-ready rows explicit.

## 7 — Commit spec (one commit, own-path — no `-A`, no amend, no push, no kanban; Scott Lowry identity; disc paths never printed; local_assets path-class names only)

```
git add host/bringup/gen_ladder9_trial.py host/bringup/include/ladder9_trial_prelude.h \
        host/bringup/hg3_trial_seam.cpp host/bringup/bringup.mk host/bringup/gen/ladder9_trial_glue.cpp
```

Skeleton:

```
P3-T2-SEAT-1 (build seat, HEAD <sha> verified same-turn): T2 title supply leg — H1a/H1b(§9.2)/H2/H3a/H3b(§9.1)/mk(§9.6) typed verbatim, §10 SHIFT applied; E1 CI-default green (hg3 63/63 label 64 Δ0, vectors :118/:395 byte-ident), E2-synth receipts (banner + [SYNTHETIC] S1/S2, bound 1/expected 1, fnv two-source vs sidecar, path withheld); Δ0 battery per ledger §2 row 4 + ERRATA-4 §E; zero pin moves (gitlink 8369a016f, trio, L9S2_*, waiver 93f0e5fa); zero CHECK adds, zero canary ids; no -A, no amend, no push, no kanban; Scott Lowry identity. Claims==stat: <exact `git diff --cached --name-only` list> (5 files)
```

Claims==stat must equal the actual stat — verify `git show --stat` self-check after commit; any drift between claims list and stat = the receipt lies, amend forbidden ⇒ disclose in the NEXT own-path commit.

## 8 — CONDITIONAL branches (post-v8-batch cite states; apply TEXT either way)

| # | clean-HEAD cite (pre-batch) | post-v8-batch landed state | rule |
|---|---|---|---|
| C1 | mk needle `:585` | `:588` (dirty-baseline +3 landed untouched) | text needle count==1 governs; line informational (t23 §1, precheck §1) |
| C2 | H2 `pso_system_card_filename` `:130` | `:135` (W2 +3 / W4 +2 inserts) | §10 SHIFT-errata; re-grep at seat, text unchanged |
| C3 | waiver `d4382fcd…` (pre-v8 HEAD) | `93f0e5fa…` (P4) | only 93f0e5fa passes at seat time; other = STOP + Scott OK |
| C4 | menu `13/13` | `14/14` (R-c +1; printf-only) | 13 at seat ⇒ row-3 unlanded ⇒ precondition STOP (never Δ-assume 13) |
| C5 | `RB_CANARY_MAX 8` (a3-fix only) | `12` (R-c landed) | P6 gate; 8 ⇒ queue order unmet |
| C6 | H3a/H3b/gen needles `:44`/`:136`/`:61`/`:122` | UNAFFECTED (precheck §1 T2 rows: W7/H3 net-0, mirror-verified) | re-grep anyway — intake greps govern |

Discipline: zero builds in THIS authoring lane; submodule untouched @`8369a016f`; sibling-owned docs (`p3-repin-426-8.md`, `p3-rc-seat-brief-1.md`, `p3-a3fix-seat-brief-1.md`) never opened; own-path add exactly this doc; no -A, no amend, no push, no kanban; Scott Lowry identity; disc paths never printed; local_assets path-class only.
*Claims==stat: docs/p3-t2-seat-brief-1.md*
