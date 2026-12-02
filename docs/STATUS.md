# STATUS — pso-metal snapshot (2026-12-02; §10 refresh 2026-12-02 GOVERNS — it supersedes header/§1/README status and queue claims where they conflict)

Current truth era: parse battery **apply-8** (`docs/p2-stitch-apply8.md`,
measured at the pre-v5 pin `6b38b53837`), decomp input pinned at
**`8369a016f`** — the #426–#429 band (v5 seam set `581c3ea` + gitlink detach
`240d895`; read-only, bring-your-own). Waiver header `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`
verified equal to its pin `host/bringup/waiver-header.sha256` by same-turn
read (the at-pin regen `93f0e5fa…` ruled CORRECT-BY-LAW per v6 §5; landed inside seat-5
`f82e564`).
**Current HEAD is green** — seat-5 landed `f82e564` (merged v7–v11 batch; integrator-verified
`run.sh` rc=0, receipt `c639659`; the v6 typed D3+body-sweep fix-forward rode inside it); a3-fix
E1+E2 landed since (`3f453c7`/`aad13b8`; `run.sh` rc=0 same-run, TI 0.2625 / CANARY 0.6851, menu
preview 14/14 incl. id-8 CA-A3-2 canary — leg-count held 13/13). Upstream #424 (`107f6233c`; v6 §2
root-cause correction — earlier notes blamed #429) moved the sole `0x80001800` window literal out
of `prs.cpp` into `include/pso/system/prs.h` — the D3 `prs_glue` guard
(`host/bringup/bringup.mk:81`, "expected exactly 1") passes at HEAD; the typed D3+body-sweep sheet
landed inside seat-5 `f82e564` (`docs/p3-repin-426-2-seat-stop-1.md` is historical). Suite meters
below are the last actual green receipts at pre-v5 HEADs `bf5785c`/`ba3a7a4` plus the post-E2
receipts @`aad13b8`; counts that cannot re-run until green are marked stale — none are at HEAD
(`run.sh` rc=0 at `aad13b8`). Every number cites its ledger line; where the receipt predates
apply-8 the era is named. Consistency audit: `docs/p2-public-audit-1.md`.

## 1. Meters

| meter | value | ledger cite |
|---|---|---|
| true-LP64 parse (official `make -C build parse-lp64`) | **1,167 PASS / 513 FAIL** of 1,680 (69.5%) | `docs/p2-stitch-apply8.md:24` |
| arm64_32 legacy parse anchor | **1,605 / 1,680**; regression floor 1,605 (`python3 tools/parse_gate.py`) | `docs/p2-stitch-apply7.md:47`; gate on disk `tools/parse_gate.py:34` |
| rebind collateral (regressions vs control battery) | **empty set** | `docs/p2-stitch-apply7.md:48`, `docs/p2-apply7-recensus.md:37` |
| executing suites (`bash host/bringup/run.sh`) | **rc=0, FAIL=0 suite-wide** @`ba3a7a4` and at HEAD `aad13b8` (run.sh rc=0 same-run, 15 EXIT=0 greps = 14 suite legs + 1 pre-existing run_input.sh dup echo; seat-5 `f82e564` receipt `c639659`; a3-fix E1+E2 `3f453c7`/`aad13b8`): hg3_trial **63/63** truth / 64 label · ladder7 62/62 · hg3_walk 26/26 · hg3_input 17/17 · HG1 29/29 · HG2 270/270 · prs 16/16 — last 575/575 sum predates T1's +3 | `ba3a7a4` receipt; design `docs/p3-t1-presheet-1.md`; @cffc6f0 sum superseded |
| frame-loop test binary | **43/43 PASS** (28 PLAY-1 + 15 PLAY-2) | `docs/p2-ladder7-play2.md:29` |
| display-list replay | **210/210** samples, verify_failures=0 | `docs/p2-stitch-apply7.md:56` |
| logo window gates | genuine **13/13** + fixture **13/13** + AV-1 10/10 + frames+exit **37/37** + settled pair nearest **25/25** / linear **25/25** (`bf5785c`, pre-v5 — receipts; post-E2 @`aad13b8`: genuine 13/13 PASS TI 0.2625 / CANARY 0.6851, menu preview 14/14 incl. id-8 CA-A3-2 canary rc=9 — leg-count held 13/13); **NEAREST settled-plate owner-accepted** | `bf5785c` receipt, `docs/p3-seq9-drawgap-1.md` §7, `docs/p2-oracle-1.md` §5 |
| RGB5A3 polarity | **OWNER-CONVICTED 2026-11-30** (witness pair-renders + BB screenshot): landed `gxh_rgb5a3_rgba8` polarity wrong; V-bitrep = gate-truth; **a3-fix LANDED** (E1 `3f453c7`: menu RB_CANARY_MAX 7→8 @:57 + case-8 CA-A3-2 rc=9 + :454 wording; E2 `aad13b8`: driver :919 comment-only insert, TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005) — R-c armed (arm card `10ee3ac`); `docs/p3-rc-retype-1.md` §8 — audit-4 adds: `docs/p3-rb-text-1.md` §4 + `p3-chrome-colors-1.md` (0xFFF→**24**) need stamp on next touch | `docs/p3-rgb5a3-witness-1.md`, `docs/p3-a3-fix-1.md`, `docs/p3-anchor-audit-4.md` |
| first-link boot slice | **8/8 receipts** (Mach-O) | `docs/p2-stitch-apply7.md:60` |
| waiver machine | **2,946 / 3,333** asserts over **1,549** types (pre-v5 pin; at-pin regen **2,924 / 3,468 / 1,549** ruled CORRECT-BY-LAW v6 §5 — landed inside seat-5 `f82e564`; pinned `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` (`host/bringup/waiver-header.sha256`, verified same-turn at HEAD)) | `docs/p2-stitch-apply7.md:51`; `docs/p3-repin-426-3.md` §5 |
| big-endian hazard index | 629 files carry ≥1 hazard (of 3,814 scanned) | `docs/be-index-summary.md` §intro |

Honesty law (see `AGENTS.md` §3): parse-clean means *compilable*, never
*runtime-correct*. The 1,167 is a parse meter; executed logic is the ladder
table below, nothing else.

## 2. What actually executes (rung table)

Era code enters as byte-verbatim slices from the pinned decomp tree via
fail-loud generators (`AGENTS.md` §2); host code supplies seams only.

| rung | what runs natively | green receipt |
|---|---|---|
| 1–2 | crt0/arena init, PRS decode of a synthetic archive entry | `host/bringup/run.sh` (219/219, `docs/p2-ladder7-play3.md`); `docs/p2-bringup-1.md`..`p2-bringup-3.md` |
| 3 | GSL archive table walk (era `find_gsl_entry` verbatim) | same run.sh; `docs/p2-tex-supply.md` |
| 4 | GVRT/GVPL texture supply: synthetic 32×32 PAL8 GVR walked by the era chunk finder | same run.sh; `docs/p2-tex-supply.md`, commit-era note in `docs/p2-public-audit-1.md` §1c |
| 5 | texture consumer chain (Ginja table → upload doorstep) | same run.sh; `docs/p2-gx-tex-consumer.md` |
| 6 | logo driver: era CLUT supply chain end-to-end into a Metal drawable — genuine plate **owner-verified**; CMPR twice-fixed (BE-u16 RGB565 endpoints + MSB-first index bits `f2e470d`); **NEAREST settled-plate owner-accepted**; R-d4 band-character legs + STRIP (exit 9) / SMEAR (exit 8) canaries; LINEAR+deflicker env-gated, default off | `docs/p2-oracle-1.md` §5, `docs/p2-seq9-datum-1.md` §7/§8, `docs/p3-seq9-drawgap-1.md` §7, `bf5785c`; issue #8 (closed) |
| 7 | title frame loop: five promoted `TLogo::run_frame` legs execute era bodies verbatim, order-matched against the era source, with flip probes reading real era stores back | `docs/p2-ladder7-1.md` §1-2 (28/28) |
| 7b | trial screen input-live: era pump-flip landed on rung-5/6 seams (`6e40264`, hg3_input 17/17 with live teeth); title START-press chain mapped (F2 start mask, unlanded — rung T6) | `docs/p3-input-live-1.md`, `docs/p3-t5-census-1.md` |
| 8 | title scene mint (T1): era `apply_settings` tail verbatim + change-state walk 1→2→0 — `create_mode_scene` case 0 mints `TTitleScene(tl_01)`; planted-NULL canary trips the early-return in-run | `ba3a7a4`: hg3_trial 63/63, run.sh rc=0 FAIL=0; `docs/p3-t1-presheet-1.md`, `docs/p3-title-census-1.md` |
| boot slice | first linked LP64 Mach-O: era PRS/heap/DVD chain, 8/8 receipts | `docs/p2-stitch-apply7.md:59-60`, `docs/p2-first-link.md` |

## 3. Known gaps by class (counts python-verified at the pre-v5 pin
`6b38b53837` under apply-8 — re-measure gated on the v6 green battery; the
partitions sum exactly: 485+9+2+17 = 513 = FAIL total)

| class | count | what it blocks / status | ledger cite |
|---|---|---|---|
| NJS handle wall (`NJS_OBJECT_size` asserts) | **485** | the big parse blocker: pointer-in-u32 era regime; ~805 TUs already absorbed, remaining need adapter edits + the address-stamping (handle) program | `docs/p2-tail-2.md:31` |
| — subset: enumerated adapter-queue | 169 rows / 673 sites | fix shapes authored as paste-ready diffs; batch-1 top-30 files supplied (164 sites, probe-verified before/after) | `docs/p2-adapter-queue-1.md:28,49-50` |
| — subset: runtime-gated rows | **258** | parse-adopted, runtime correct only after the handle program; ledger-tagged | `docs/p2-apply7-recensus.md:72` |
| FloorPopulation layout asserts | **9** | one named struct family, verdict-owned | `docs/p2-tail-2.md:32` |
| MusyX audio TU residues | **2** | named files, body-level asm needs host facade supply, not waivers | `docs/p2-tail-2.md:33`, `docs/p2-apply7-recensus.md:74` |
| named tail | **17** | 5 new-wall-behind TUs, 3 inline-asm ports specced (2 flip whole TU), 4 one-line network decl alignments specced 4/4 probe-clean, 3 handle-dialect, 2 layout/ABI verdict asks | `docs/p2-stitch-apply8.md:36`, `docs/p2-tail-2.md:34-40,75-111,126-192` |

Beyond parse: runtime correctness for stamped pointers, link scale-up from
the boot slice toward real frame states, and audio host-shim are separate
programs — see README Roadmap.

## 4. How to pick a unit of work

1. Read `AGENTS.md` (rules) and `CONTRIBUTORS.md` (PR contract) first; both
   are binding for PRs.
2. Pick a class from §3 you can hold in your head; open its cited ledger doc
   and reproduce its *measurement command* on your machine (you need your own
   legally-obtained `pso-decomp` checkout for anything that compiles era
   code — see README "Building").
3. Small & self-contained → §5 list below. Class work → start with authored
   one-liners (the 4 network declaration alignments, the 2 specced asm-port
   flips) before anything touching the 485-row wall.
4. Verify by delta, never by file existence (`AGENTS.md` §1); keep the whole
   suite green (`bash host/bringup/run.sh`); one coherent piece per PR.
5. This repo is often worked by several agents at once: builds and generated
   files are serialized by the maintainer — if your PR touches `build/`
   generated outputs or the waiver pin, say so in the PR text.

## 5. Good first issues

All runnable with a contributor's own checkout; none needs game content —
fixtures are synthetic by design (`host/bringup/fake_disc/README.md`).

1. **Extend the byte-swap test suite.** `tests/pso_byteswap_test.c` carries
   38 `CHECK` invocation lines (counted python-grep this session; 38 checks
   at authoring, commit `661e8a4`); add round-trip/unaligned cases for any
   accessor not pinched by an existing check, incl. the swap-around cipher.
   Must stay green under `-O0/-O2/UBSan` via `bash tests/run_byteswap.sh`.
   Pure host tooling, no era code.
2. **Make the pin guards prove they can fail.** Add a negative test that
   plants a wrong header hash against `host/bringup/waiver-header.sha256`
   verification and asserts a non-zero stop (the manual canary is recorded in
   `docs/p2-stitch-apply6.md` §"link-GUARD"). Rationale: `AGENTS.md` §1 —
   "a gate that cannot fail is decoration."
3. **Unit-test the parse-floor gate.** `tools/parse_gate.py` is stdlib-only
   but its summary-regex/floor math has no tests; add pytest-free asserts for
   `TOTAL=/FAIL=/PASS=` parsing and baseline arithmetic with synthetic summary
   fixtures. CI-friendly.
4. **Fixture-tree regression test for the hazard scanner.** `tools/be_scan.py`
   indexes big-endian hazards (`docs/be-index-summary.md`, 5 categories);
   add a tiny synthetic source tree pinning one hit per category plus the
   risk-formula edges, so scanner changes can't silently lose a pattern.
5. **Fixture regeneration verifier.** `host/bringup/fake_disc/README.md`
   promises byte-identical regeneration; wire a check that runs
   `python3 host/bringup/fake_disc/gen_gvr_fixture.py` into a scratch copy
   and `cmp`s the emitted fixture against the committed bytes, as a script
   others can call in CI.
6. **Shell hardening pass.** `bash -n` + `shellcheck` clean the suite
   runners (`host/bringup/run.sh`, `host/gx/run_window.sh`,
   `host/gx/run_vi.sh`, `tests/*.sh`), quoting all word-splitting sites;
   output lines' formats are parsed by gates, so keep stdout byte-identical.
7. **Newcomer glossary doc.** One page defining, plainly and with links: the
   two data models (ILP32 probe vs LP64 runtime), layout waiver, header pin,
   format-keep types, verbatim slices, fail-loud guards — the README
   "approach" section assumes them. Docs-only PR.

*Every item above was phrased for public readers: no personal paths, no
game content, no internal process vocabulary.*

## 6. Status refresh — 2026-12-01 (all cites machine-verified same-turn at `9c2bf21`; commit-time HEAD `9bb3ee6` — drift = two doc-only sibling lanes, zero code delta, all cites re-verified ancestors)

- **Queue position.** The v8 combined seat (v7+v7b typed set + v8 link retypes + R0) ran
  its landing clean — 26/26 v7+v7b groups + 6/6 v8 old sides byte-exact count==1, 9/9
  regen rc=0, waiver B4 regen byte-identical at `93f0e5fa…`, S21 DEAD:NONE — then
  **halted at linked-probe leg 5** (STOP #34+#35: untyped `vi_branch_driver.c:43` `void*`
  wrapper forwarding into the H4-typed `pso_era_test_previous_buttons_packed` — a link-class
  call site outside the audited batch surface; a cast there = laundering, refused). The
  typed set **STANDS unchanged**; battery never entered; tree reverted to lane-start.
  **v9 vi-harness retype: successor mandate issued, sheet in authoring** (type
  `vi_era_harness.h:49` + `vi_branch_driver.c` at the new `ControllerInput.h:52` class;
  probe errata folded). Datum: `docs/p3-repin-426-6-seat-stop-1.md` (`9c2bf21`). Next after
  v9 lands: **a3-fix → R-c → T2 → T3 → brand-knob → T6a → T4-synth-subset → T5 capture**,
  per the governing queue `docs/p3-morning-pack-1.md` §8 (`34a0c8c`, itself written at
  `e367f59`); intake greps govern every seat.
- **Pin state.** Decomp pin **HELD @`8369a016f`** (gitlink re-verified this turn via
  `git ls-tree HEAD -- external/pso-decomp`) until upstream **#432 land-or-die**
  (`docs/p3-repin-431-1.md` §5 HOLD, `0e04f03`). #432 CURRENT state from the track sheet
  (`docs/p3-pr432-track-1.md`, `5719f15`, observation 2026-12-01T16:00–16:02Z UTC):
  **OPEN**, MERGEABLE/CLEAN, head `908a104e50` (20 commits), base == master tip
  `4792e06d5a`, zero maintainer signal, CI pass. On terminal state: bump **once**,
  straight to the then-current tip, full run.sh at seat-clear; the census 15-refix-cite
  list rides that batch.
- **Instrument upgrade landed.** The seat gate is now the **linked-probe**: a LINKED-binary
  sweep across all suite targets replaces `-fsyntax-only` (stop-3 §3(iii),
  `docs/p3-repin-426-5-seat-stop-3.md`, `e367f59`). Teeth proven in-seat: legs 1–4 GREEN
  (16 binaries compile+link, fresh nm receipts), leg 5 RED caught the linkage-class defect
  `-fsyntax-only` structurally cannot see (`9c2bf21` §2).
- **Owner asks.** One consolidated plain-language sheet: `docs/p3-supply-ask-1.md`
  §SUPPLY-CURRENT (`78eacf8`) — era-pixel supply (chrome trio, `Title_eng`, footage
  anchors, mode-select +8), pending decisions (AA smoothing, optional 12-asset pass), and
  the standing waiver law (any hash move beyond `93f0e5fa…` needs explicit owner OK).
  Supply census at last re-list: 0/12 staged.

## 7. Status refresh — 2026-12-01 late (GOVERNS over §6 currency and §1/README status claims where they conflict)

- **Chain position (verified same-turn at `3305902`; all shas `git log --oneline` confirmed).**
  v9 combined batch STOPPED at linked-probe leg 6 — GC_Mtx class, datum `807c1c5`
  (`docs/p3-repin-426-7-seat-stop-1.md`); typed set STANDS. v10 sheet landed `1190de7`
  (PARTIAL cap-steer) then **adopted+corrected by the v10b lane at `3305902`: SEAT-READY YES**
  (probe v3 = seat-side step; leg-0 closure gate + stop #37 guard). Independent closure-verify
  **CONVICT** `d97ccb5` (`docs/p3-closure-verify-1.md`): 2 gaps (G1 GC_Mtx bringup edge, G2
  input+vi GeoTypes edge) — both typed per v10b gap ledger. Seat-4 (row 1) batch is **ARMED
  NOW**; per-seat dispatch rows with arm conditions + precondition commands:
  `docs/p3-wake-pack-1.md`.
- **Brief set COMPLETE** (queue row 1 then rows 2–9): a3-fix `fe104dc`/`c620ec4`, R-c `6c4dbda`,
  T2 `49c7d30`, T3 `abb0be2`/`9e69f49` (**T-d HOLD** — v7b-green-gate unsatisfied, severable),
  brand-knob `731c463`, T6a `9d68c8e`/`fe104dc`, T4-synth `2d1398b`, T5-capture `9e937b8`;
  reconcile `3370734` + folds (`5c2e44e`), race errata `9b7a105` (explicit-pathspec commit law),
  era-color census `819fd2f`, meter-ledger ERRATA-5 `1420448` (seat-4 gate = probe v3 replaces
  probe v2; batch adds zero CHECKs).
- **Pin / upstream.** Decomp pin **HELD @`8369a016f`** (`git ls-tree HEAD` re-verified this turn);
  upstream **#432 still OPEN** (`gh pr view 432 --repo zeroz41/pso-decomp --json state` —
  MERGEABLE, head `908a104e50`; read-only, zero upstream writes). Bump-on-terminal-state law
  unchanged (§6).
- **Walkable-title ETA band: 14:30–15:30 local (2026-12-01)** — assumes seat-4 batch lands green
  first pass (queue rows 2–9 ≈ 50–55 min/seat at brief caps). **Each further stop adds ≈ +50
  min.** T5 capture = row 9; owner eyeball = row 10.
- **Owner-supply asks UNCHANGED** — see `docs/p3-supply-ask-1.md` §SUPPLY-CURRENT (R3 verdict
  "verified-current no-edit" at `3370734`): era-pixel supply (chrome trio, `Title_eng`, footage
  anchors, mode-select +8), pending AA/12-asset decisions, waiver law `93f0e5fa…`-only-else-
  explicit-Scott-OK. Tree state: 13 dirty v6 files + untracked `build/**` remain seat-lane
  property; untouched by doc lanes (§6 meter rows otherwise stand).

## 8. Status refresh — 2026-12-01 evening (GOVERNS over §7 currency; all cites verified ancestors of `eaa5d5d` this turn)

- **Chain position.** Seat-4's combined v7–v10b batch stopped cleanly at linked-probe leg 4b (`62ac249`); the typed set stands and the defect it exposed was closed by the v11 sheet, landed SEAT-READY YES (`6ede866`; v10b sheet at `3305902`). **Seat-5 is running now**: merged v7→v11 batch under the probe-v4 gate, dispatched from the arm card (`1cb9743`, errata `206801b`).
- **Failure classes.** Every failure class found so far is closed by machine sweep and independently audited: closure re-check CONFIRM (`c2aa2eb`), instrument audit SOUND with 0 toothless legs (`8226626`).
- **Title milestone band.** Honest estimate ~16:00–16:30 local (checked 13:42 PST) for a walkable title **if seat-5 goes green**; each further stop adds ≈ +55 min.
- **Dispatch readiness.** Every remaining rung has brief + landing checklist + arm card banked today: T3 (brief `abb0be2`/`9e69f49`, T-d pre-typed `b6bc58c`/`c1cfd28`), T4/T5 (`3818bf5`), T6a (`4d1be61`), T6b (`6c16996`), T7/T8 (`0382da6`), T9a/T9b (`334e77e`), a3-fix arm + post-v11 re-arm (`9f67daf`/`4917411`), wake rows reconciled (`6e4163c`, `3370734`).
- **Pin state.** Upstream #432 still OPEN, unchanged head, master tip `4792e06d5a` unmoved (TRACK-2, `402405e`); decomp pin HELD @`8369a016f` (gitlink re-verified this turn). On terminal state: bump once, straight to the then-current tip, post-seat per census law (§6).
- **Owner asks UNCHANGED** — `docs/p3-supply-ask-1.md` §SUPPLY-CURRENT.

## 9. Status refresh — 2026-12-01 late afternoon (post-seat-5; historical, superseded by §10 — all cites verified ancestors of `4cdf20b` this turn)

- **Chain position.** 5 re-pin seats burned through — v6 stop datum, v7 stop-3 (`e367f59`), v8 stop-1 (`9c2bf21`), v9 stop-1 (`807c1c5`), v10/v11 combined stop-1 (`62ac249`) — 4 drift classes closed by machine sweep + independent audit (closure CONFIRM `c2aa2eb`; instrument audit 0 toothless legs `8226626`; token-visibility v11 sheet `6ede866` SEAT-READY YES).
- **Batch landed.** Seat-5 landed the merged v7–v11 batch `f82e564` (34 files, +407/−194): probe v4 GREEN (CLOSURE 78 missing=0; leg-4c glue rc=0; zero nm leaks), integrator-verified `run.sh` rc=0 (receipt `c639659`); waiver `93f0e5fa` in tree (was `d4382fcd`); 13-dirty baseline committed → 0-M rows; pump manifest regen landed; ERRATA-6 (`00d449e`) CONFIRMED zero-deviation 7/7.
- **A3-fix LANDED.** Decoder-law flip (RGB5A3 polarity; E1 menu `RB_CANARY_MAX` 7→8; E2 driver rung) — E1 `3f453c7` + E2 `aad13b8` (run.sh rc=0 same-run; logo-genuine preview 13/13 TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005; menu preview 14/14 incl. id-8 CA-A3-2 canary rc=9 — leg-count held 13/13); arm card `9f67daf`+`4917411`; RB_CANARY_MAX 8 (roster 1..8, case-8 CA-A3-2); driver 42 naive / 41 call-site, 1787 lines; menu 13/13 (leg-count); hg3 64/63; g9_log 256; A88C5A36==0; 0.4964==0 (STOP-3 values in comments: TI 0.2625 / CANARY 0.6851).
- **Then R-c → T2 → title.** R-c chrome seat (menu 13→14, RB_CANARY_MAX 8→12, arm card `10ee3ac`) is in flight at this HEAD (typed trio uncommitted; trigger RD-MULTIBIND-1 not landed); T2 (brief `49c7d30` + consolidate `c4024e3`, arm card `25ed29d`) fires at R-c landing; title walkable after T2.
- **Title milestone band: honest estimate — R-c ~25 min (in flight), T2 ~50 min, zero-further-stops assumption, each further stop adds ≈ +50 min** (the ~16:30–17:30 band is stale post-E2; re-stated 2026-12-02).
- **Dispatch readiness.** a3-fix LANDED (`9f67daf`+`4917411` cards; E1 `3f453c7` + E2 `aad13b8`), R-c (`10ee3ac`), T2 (`25ed29d`), T3 (`abb0be2`/`9e69f49`, T-d pre-typed `b6bc58c`/`c1cfd28`), T6a (`4d1be61`), T6b (`6c16996`), T7/T8 (`0382da6`), T9a/T9b (`334e77e`), wake rows reconciled (`6e4163c`, `3370734`).
- **Pin / upstream.** Decomp pin HELD @`8369a016f` (gitlink re-verified this turn); upstream #432 + #433 both OPEN, heads moved since the census (#432 `600df0d1` 23 commits/73 files; #433 `7821aaa2` retitled, 39 commits/1129 files, both MERGEABLE/CI-pass, 26-file overlap) — census verdict HOLD-STILL-STRONGER (`docs/p3-433-census-1.md`, superseded-prescreen per `docs/p3-openset-prescreen-2.md`); bump-once law unchanged (§6).
- **Owner asks UNCHANGED** — `docs/p3-supply-ask-1.md` §SUPPLY-CURRENT.

## 10. Status refresh — 2026-12-02 (post-a3-fix, post-#433-census; GOVERNS over §9 currency)

- **Chain position.** a3-fix **LANDED** (E1 `3f453c7` + E2 `aad13b8`, 2026-12-01): menu RB_CANARY_MAX 7→8 @:57 (roster 1..8, case-8 CA-A3-2 rc=9, :454 wording "8 T cells (3 gray stems + 5 white)"), driver :919 comment-only insert (1780→1787, CHECK naive 42 / call-site 41), logo-genuine preview 13/13 PASS (TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005), menu preview 14/14 PASS (13 pre-existing legs + id-8 CA-A3-2 canary — leg-count held 13/13), run.sh rc=0 same-run (15 EXIT=0 greps = 14 suite legs + 1 pre-existing run_input.sh dup echo). **R-c chrome seat IN FLIGHT** — typed trio uncommitted at this HEAD (`host/gx/dl/gx_menu_dl.h` / `host/gx/dl/gx_menu_driver.cpp` / `host/gx/preview/preview.sh`); trigger RD-MULTIBIND-1 not landed at this HEAD (anchored subject grep EMPTY); arm card `10ee3ac`. T2 fires at R-c landing. Meters at HEAD (committed reads): hg3 64 label / 63 truth (T3 unlanded), g9_log 256 @:28, driver 42 naive / 1787 lines, menu 471 lines / spawn_canary 9 (8 calls) / CHECK 8 (7 real), A88C5A36==0 (R-c unlanded), 0.4964==0 (STOP-3 values in comments: TI 0.2625 / CANARY 0.6851), GX_LOGO_BRAND==0 (BK unlanded), waiver `93f0e5fa…` (`host/bringup/waiver-header.sha256`, verified same-turn), gitlink `8369a016f` (held).
- **Pin / upstream.** Decomp pin **HELD @`8369a016f`** (gitlink re-verified same-turn). Upstream **#432** (`600df0d1` — 23 commits, 73 files, MERGEABLE, CI match-gate pass, 6-file anchor overlap incl TObject.cpp/render_util.cpp) and **#433** (`7821aaa2` — retitled `middleware/` + `.c` re-home, 39 commits, 1,129 files, MERGEABLE, CI match-gate pass, 60/94 anchor-touched, 26-file #432∩#433 overlap, 5 conflict files file-level still present) both OPEN — pin stays HELD; **census verdict HOLD-STILL-STRONGER** (`docs/p3-433-census-1.md`), strengthened by the delta and superseded-prescreen per `docs/p3-openset-prescreen-2.md` (the census's 17 path-dead rows + rename figures are stale at the new head — re-author at the seat, not here). Bump gated on land-or-die + seat batch; the band-delta census (`docs/p3-band-delta-2.md`) concurs: HOLD, do not re-pin.
- **Dispatch readiness.** a3-fix LANDED; R-c (`10ee3ac`) in flight; T2 (`25ed29d`) fires at R-c landing; T3 (`abb0be2`/`9e69f49`) parked behind T2.
- **Title milestone band.** Honest estimate — R-c ~25 min (in flight) + T2 ~50 min; zero-further-stops assumption, each further stop ≈ +50 min (not re-derived; re-check at R-c landing HEAD).
- **Owner asks UNCHANGED** — `docs/p3-supply-ask-1.md` §SUPPLY-CURRENT.

- **Multibind / reseat (2026-12-02, P3-PUBLIC-STATUS-3).** Engine multi-bind **LANDED** `2082ffb` (per-display-list-call segment table + generation-keyed texture store; integrator-verified run.sh rc=0 / BRINGUP GREEN; gx_dl + preview logo / logo-genuine / frames-genuine delta-zero — menu 17/19 at landing: 7 MISMATCH rows ±0 chrome-region, sheet-dispute, NOT a regression). rc2-retype `aef5e5e` adjudicated the 7-cell sheet dispute WANT-side (LIST-D geometry proven era-true, STAYS; only the 7 want rows retype to interior texels). Reseat attempt `579217b` STOP — PARTIAL: menu 18/19, 0 MISMATCH, 24/24 exact readback, stats law green (vtxdesc_cmds=3 dl_calls=3 verts=100 tris=50 verify_failures=0), run.sh rc=0 — **sole FAIL leg CA-R3/CA-11** (canary-design gap under the call-time-generation law: segment records texgen at call time, plant fills slot 0 AFTER LIST-C — structurally toothless, NOT a want error); adjudication in flight — **not resolved**. Trio left dirty, uncommitted. Do NOT dispatch R-c'/T2/T3 against this STOP-PARTIAL state.
- **Pin / upstream (2026-12-02).** Pin **HELD @`8369a016f`**. #432 ANCHOR-THREAT (`9f662b1`): both anchor homes (TObject.cpp / render_util.cpp) restructured; 26/26 overlap files touched; `-sym on` rebuilds every TU; re-pin recipe must be extended pre-bump; pin stays HELD. #433 OPEN (heads moved since the census; re-verify at seat). Bump gated on land-or-die + seat batch.
- **Supply (2026-12-02).** 24 owner asks OPEN (`33f5fd5` consolidated refresh); **Title_eng bytes (A1) is the top blocker** (T4 full-look / bytes gate / T5-capture LEG 2 / owner-eyeball era-art acceptance); A2/A3 footage + A4–A6 + B1–B9 + C1–C9 OPEN. Synth pair landed `c317ce5` (record-0xA silhouette ONLY — never era art).
- **Chain-position correction.** The line above ("trigger RD-MULTIBIND-1 not landed at this HEAD (anchored subject grep EMPTY)") is stale — corrected here: trigger LANDED `2082ffb`; reseat NOT landed (`579217b` STOP-PARTIAL). T2/T3 still PARKED.

---
**P3-ERRATA-STAMP-1 (2026-12-02) — STATUS §9/§10 trigger-not-landed claim is FALSE.** §9 line 213 ("trigger RD-MULTIBIND-1 not landed"; "menu 13→14" band wording) and §10 line 221 ("trigger RD-MULTIBIND-1 not landed at this HEAD (anchored subject grep EMPTY)") are stale.
Corrected: trigger LANDED — `2082ffb` P3-RD-MULTIBIND-1 (engine hunks gx_dl.c / gx_dl_metal.m / gx_dl.h); stop-datum landed `0d27f31` P3-MULTIBIND-STOP-1 (menu 17/19, 7 MISMATCH rows ±0 chrome-region, sheet-dispute NOT a regression, R-c' NOT seated, no want-retype, no 19/19 PASS row — do not quote 19/19 PASS as current truth; §9's "menu 13→14" band wording is also stale vs the 17/19 datum).
Re-check: `git log -1 --grep '^P3-RD-MULTIBIND-1' HEAD` → `2082ffb`; `git log -1 --grep '^P3-MULTIBIND-STOP-1' HEAD` → `0d27f31`.

---
**P3-ERRATA-STAMP-6 (2026-12-02) — STATUS ownership flag (NOT a content fix).** docs/STATUS.md (and README.md) were sibling-owned R-c seat-lane payload at `c84a08b` intake; committed by the public-status lane (`8b19ede`), later re-dirtied by the R-c lane, now clean — integrator must confirm the R-c lane's disposition of the README/STATUS dirt (revert/discard); this stamp is a flag only.
Corrected fact: file is clean at HEAD (`git status --porcelain` shows no M for docs/STATUS.md); ownership ambiguity unresolved — no content claim here is authoritative on disposition.
Re-check: `git log --oneline -1 -- docs/STATUS.md` → `8b19ede`; `git status --porcelain -- docs/STATUS.md` → empty.
