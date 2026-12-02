# P3-WAKE-PACK-1 — integrator dispatch pack: next wakes, seat by seat (docs only, ZERO-BUILD, authored 2026-12-01)

**Dispatch-order law.** One build seat at a time — repo-wide, no parallel seats. Each seat row
below dispatches **verbatim from its governing brief** (zero typing by the integrator at wake;
precondition commands below are copied from the briefs' §preconditions, not retyped). **Stop
grammar:** any precondition mismatch ⇒ no typing, ONE stop-datum commit citing the failing grep
verbatim, revert per stop-1/stop-3 grammar — landing commit or stop-datum, no third outcome.
Commit law (`docs/p3-race-errata-1.md`, `9b7a105`): explicit pathspec commits, never leave
staged content, Claims==stat.

**Authored at HEAD `9e937b8`; commit-step HEAD disclosed in the commit message** (moved
mid-lane to `3305902` by doc-only sibling lanes `1420448` meter-ledger ERRATA-5 + `3305902`
v10b — zero code delta). Verified same-turn: submodule gitlink **HELD @`8369a016f`**
(`git ls-tree HEAD -- external/pso-decomp`), upstream **#432 OPEN**
(`gh pr view 432 --repo zeroz41/pso-decomp --json state,mergeable,headRefOid` →
OPEN / MERGEABLE / head `908a104e50` — read-only, zero upstream writes). Chain facts: v9 seat
STOPPED at probe leg 6 (`807c1c5`, GC_Mtx class; datum `docs/p3-repin-426-7-seat-stop-1.md`);
v10 sheet landed `1190de7` then **adopted+corrected by v10b lane `3305902`** —
**SEAT-READY YES** (v10 §5 PARTIAL superseded; probe v3 is a seat-side step, leg-0 gate +
stop #37 guard); independent closure-verify **CONVICT 2 gaps** (`d97ccb5`,
`docs/p3-closure-verify-1.md` — both now typed per v10b gap ledger: v10 G1=T1, cv G1=S2 row 35,
cv G2=§8(3)). Brief set COMPLETE (T-d HOLD): a3-fix `fe104dc`/`c620ec4`, R-c `6c4dbda`, T2
`49c7d30`, T3 `abb0be2`/`9e69f49`, BK `731c463`, T6a `9d68c8e`/`fe104dc`, T4 `2d1398b`, T5
`9e937b8`; reconcile `3370734` + folds `5c2e44e`, race errata `9b7a105`, era-color census
`819fd2f`, meter-ledger ERRATA-5 `1420448` (seat-4 gate = probe v3 REPLACES probe v2).

---

## Seat 1 — v7–v10 combined batch (queue row 1; dispatch label "seat-4"; wake FIRST — unblocks every row below)

- **Goal:** land the full v7+v7b+v8+v9+v10 typed set as one disclosed batch — T1 final-form
  era-verbatim `host/bringup/include/dolphin/mtx/GeoTypes.h` closes the dolphin-include class;
  linked probe v3 GREEN before battery.
- **Governing:** `docs/p3-repin-426-8.md` + `docs/p3-repin-426-8-closure.sh` (landed `1190de7`,
  corrected by v10b `3305902`: **SEAT-READY YES**), rides v7–v9 sheets as printed (`807c1c5`
  stop datum is the input).
- **Arm condition:** ARMED NOW — sheet committed + v10b correction landed `3305902`; nothing
  else gates it.
- **Hard cap:** sheet prints no seat wall-clock cap; events per v8 §7 battery carried VERBATIM
  + leg-0 gate line (§5); stops 30–37 bind, NEW stop-37: any dolphin edge outside the §1 census
  table = class NOT closed ⇒ STOP with datum, revert.
- **Key gate:** probe v3 — leg 0 closure gate BEFORE any make (RED pre-land teeth: missing=11;
  with T1 state: GREEN 0/78), then legs 1–5 + per-mk-line gx_dl legs 6.

Preconditions (verbatim, `docs/p3-repin-426-8.md` §3):


## 3. Probe v3 = v9 §4 linked probe + leg 0 (all-lane parse gate) + explicit gx_dl per-TU legs

Seat materializes `docs/p3-repin-426-8-linked-probe.sh` = v9 §4 text VERBATIM plus:

```bash
# leg 0 (NEW, before any make): closure gate — parse-only, ZERO-BUILD.
bash docs/p3-repin-426-8-closure.sh   # rc!=0 = uncensused dolphin edge = STOP #37
# leg 6 (per stop-1 §3: per-mk-line legs for every gx_dl TU, real -I order):
run gxdl-logo   -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_logo"
run gxdl-logoav -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_logo_av1"
run gxdl-menu   -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_menu"
run gxdl-drv    -f host/gx/dl/gx_dl.mk all
```

Leg 0 semantics: re-derives plans via `make -n`, re-runs the §1 sweep against the APPLIED tree
(shim overlay read from the landing files themselves), exits 1 on ANY missing symbol — so a
header edge outside this sheet's table fails BEFORE make, at the gate. `bash -n` rc=0
(same-turn). Offline dry-logic run @pre-land tree: RED (teeth — G1 missing without T1);
with T1 state: GREEN 0/78 (§1, same-turn).


---


## Seat 2 — a3-fix

- **Goal:** flip `gxh_rgb5a3_rgba8` to V-bitrep gate truth + menu E1 pack values + `RB_CANARY_MAX` 7→8 (CA-A3-2 id 8) + E2 deviation canaries.
- **Governing:** `docs/p3-a3fix-seat-brief-1.md` (`fe104dc`/`c620ec4`) over `docs/p3-a3-fix-1.md` + intake.
- **Arm condition:** seat-1 batch LANDING receipt present (`git log | grep -i REPIN` latest = landing, NOT `807c1c5`-style STOP datum) and a3-fix surface disjoint from batch diff.
- **Hard cap:** 45 min seat wall-clock → PARTIAL with stop datum; 1 event typ / cap 3.
- **Key gate:** E2 deviation legs — TI 0.2625 / CANARY 0.6851 (4dp, >0.005 ⇒ stop-1 fallback leg), STOP-3 leg `c_flat<0.500 | c_ti>=0.500` (floor 0.500 = owner tile-pair midpoint 0.4964, STABLE/NO-FIRE); NEW stop-12: v10 batch moving CMPR trio ⇒ STOP-escalate, never retype.

Preconditions (verbatim from the governing brief's §preconditions):

## 1. Preconditions — exact commands at seat HEAD (all committed reads via `git show`; disc never read)

```bash
cd ~/Hermes/pso-metal
git rev-parse --short HEAD                                        # record in receipt
git ls-tree HEAD external/pso-decomp                              # expect 8369a016f5f2ca900945c77e2c43a31989e13975
# (1) v7-v10 batch landed?
git log --oneline | grep -i REPIN | head -3                       # expect LATEST = batch LANDING receipt.
#   If latest is a "STOP DATUM" row (write-time state: 807c1c5) => batch UNLANDED => seat HOLD, do NOT dispatch.
git status --porcelain -- host/gx/dl/                             # expect EMPTY (a3-fix surface clean)
#   LAND = batch landing sha; check disjointness (card §3 proved intersection empty):
git diff --name-only "${LAND}~1..${LAND}" | grep -E 'gx_logo_clut\.h|gx_menu_driver\.cpp|gx_logo_driver\.cpp' || echo DISJOINT   # expect DISJOINT
# (2) driver meter + surface
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('    # expect 42 (intake §2 / CA-A3-1; !=42 => stop-5)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | wc -l               # expect 1780 pre-E1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | md5                 # expect c91647d2a435c2e7e5f7f9d2dcfefd07 pre-E1
# (3) menu state — 13/13 or 14/14
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'        # expect `#define RB_CANARY_MAX 7 ...` => menu 13/13 pre-E1
#   8 => E1 already landed (mis-dispatch) => STOP; 11/12 => R-c landed FIRST => a3-fix §7-5 order break => STOP
git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l               # expect 453
# (4) E1-inventory anchors (intake §1; menu :57/:215/:221/:222/:233/:234/:235/:436 + clut)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF 'PACK(246,238,222,255)'   # expect 4 (:215/:221/:222/:233)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF 'PACK(0,0,0,255)'         # expect 2 — :234 edit is LINE-CITE-driven, string NOT unique
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF 'PACK(164,0,0,255)'       # expect 1 (:235)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '215p;221p;222p;233p;234p;235p;436p'   # eyeball vs rb-integration §1 table
git show HEAD:host/gx/dl/gx_logo_clut.h | sed -n '51,64p'         # rgb5a3 body (:73 def; V-bitrep post-E1, landed 3f453c7)
git show HEAD:host/gx/dl/gx_logo_clut.h | sed -n '116p'           # expect gxh_rgb5a3_rgba8(v, rgba);  (fmt-2 callsite)
git show HEAD:host/gx/dl/gx_logo_clut.h | sed -n '134,143p'       # ti8x4 law block
git show HEAD:host/gx/dl/gx_logo_clut.h | sed -n '193,194p'       # expect gxh_rgb565_rgba8 pair (CMPR rgb565-only)
git show HEAD:host/gx/dl/gx_logo_clut.h | sed -n '249,250p'       # expect `gxh_rgb5a3_rgba8_oldpol(c0/c1, pal[..])` le5a3 callsites; oldpol-pinned exemption (L9-U3 le5a3 canary receipt EXONERATED byte-for-byte)
# (5) oldpol 0-hits (E1 unlanded)
git grep -c rgb5a3_rgba8_oldpol HEAD -- host/ || echo 0           # expect ≥3 (E1 landed; oldpol-pinned exemption: L9-U3 le5a3 canary receipt EXONERATED byte-for-byte)
# (6) typed needles in driver — every count must be 1
for n in 'must land >=0.5.' '* Gate can fail both ways' 'static unsigned canary_flat' \
         'double c_ti = coh(got' 'double c_flat = coh(canary_flat' 'threshold 0.500; noise ~1.0' \
         'CHECK(c_ti < 0.5 && c_flat >= 0.5,' 'L7-P4 coherence gate SKIPPED'; do
  printf '%-42s %s\n' "$n" "$(git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF -- "$n")"
done
git show HEAD:host/gx/dl/gx_logo_driver.cpp | sed -n '915,983p' | grep -c 'CHECK('   # expect 2 (:978 + :982)
# (7) CMPR trio landed pins + v10-batch pin-change watch (NEW stop-12)
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'   # expect >=3 (§7 landed rows)
git show HEAD:docs/p3-repin-426-8.md | grep -iE 'composite|capture|canvas|c5dbc75d|d5ede9bb|0da56e92' \
  || echo "(receipt absent — use actual v10 landing doc name)"
#   If the batch landing receipt RECORDS MOVED trio values => STOP-12: escalate to Scott, do NOT retype, do NOT absorb.
# (8) waiver pin state (frozen this seat; C6 law)
git show HEAD:host/bringup/waiver-header.sha256                   # write-time landed blob = d4382fcd0659357f... (v9 93f0e5fa
                                                                  #  move NOT landed, trio stays dirty-in-tree). Governing law =
                                                                  #  93f0e5fa-era. Seat greps, touches NEITHER direction.
```

Any precondition mismatch above ⇒ the matching §6 stop fires before any edit.

---


## Seat 3 — R-c reseat

- **Goal:** reseat chrome anchor tables — RC-L7P4 ids 9–12, `RB_CANARY_MAX` 8→12, menu 13→14 (A88C5A36 chrome-page CHECK).
- **Governing:** `docs/p3-rc-seat-brief-1.md` (`6c4dbda`) over `docs/p3-rc-retype-1.md` §8 (SOLE authority; ca63288 CLEAR — type as authored).
- **Arm condition:** a3-fix E1+E2 landed: menu `:57` = `RB_CANARY_MAX 8`, `oldpol` ≥1, `0.4964` ≥1. STOP-branch (any fail) = stop-datum only.
- **Hard cap:** 25 min seat wall-clock → PARTIAL; 1 event typ / cap 2.
- **Key gate:** menu 14/14 post-landing; driver CHECK 42 MUST-NOT; spawn +4 after :397 post-E1 re-anchor (needle-not-line).

Preconditions (verbatim from the governing brief's §preconditions):

## 3. Preconditions — verify FIRST at seat HEAD, in order (all `git show HEAD:`; working tree never read)

| # | check | exact command | PASS at seat-3 wake | FAIL branch |
|---|---|---|---|---|
| P1 | v8 batch landed (H4 retype) | `git show HEAD:host/input/include/pso_input.h \| sed -n '69,70p'` | both lines carry `ControllerInputContext *pad` | `void *pad` → v8 unlanded → STOP (queue order) |
| P2 | v9 batch landed (VP1 re-pin) | `git show HEAD:host/gx/vi_branch.mk \| grep -n 'DECOMP_SHA :='` | `25:\tDECOMP_SHA := 8369a016f` | `6b38b5383` → v9 unlanded → STOP |
| P3 | waiver header landed-state | `git show HEAD:host/bringup/waiver-header.sha256` | `93f0e5fa…` (v8 one-disclosed-commit state, ledger §F) | `d4382fcd…` = pre-v8 → STOP (pairs with P1/P2) |
| P4 ⚠CONDITIONAL | **a3-fix E1 landed** (hard order, rc-retype §8.5) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` | **GO-branch:** `#define RB_CANARY_MAX 8` → continue P5–P9; **STOP-branch:** `… 7` → a3-fix not landed → seat does NOT type; emit stop-datum only | — |
| P5 ⚠CONDITIONAL | a3-fix E1 confirmed (belt: oldpol present) | `git show HEAD:host/gx/dl/gx_logo_clut.h \| grep -c 'oldpol'` | ≥1 (GO-branch) / 0 (STOP-branch) | — |
| P6 ⚠CONDITIONAL | a3-fix E1 menu values landed | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'PACK(246,238,222,255)'` | 0 (all 4 moved to `PACK(187,187,187,255)` by E1; GO-branch) / 4 (landed-era → STOP-branch) | — |
| P7 ⚠CONDITIONAL | a3-fix E2 landed (L7-P4 band re-derived; §8.4 gate reads post-E2 band) | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c '0.4964'` | ≥1 (GO-branch; keep-0.500 midpoint cite) / 0 (E2 pending → STOP-branch: §8.5 wants describe COMMITTED code) | — |
| P8 | menu leg state @intake (13, not 14) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'spawn_canary('` ; `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'A88C5A36FCE92E31'` | 9 (8 calls+sig post-E1; ⚠CONDITIONAL: 8 ⇒ STOP-branch) AND 0 (chrome-page CHECK absent = menu 13; R-c adds it = 14) | 1 on second grep ⇒ R-c already landed → stop, escalate |
| P9 | driver CHECK 42 (MUST-NOT) | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | 42 (naive label, CA-A3-1; unchanged whether E2 landed — comment-only diff) | ≠42 ⇒ witness-stack break ⇒ STOP-with-datum to ledger, never type around |
| P10 | g9_log marker state | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` | cap **256** (T3-unlanded at seat-3 slot; `:28`-era line) | 512 ⇒ T3 landed out of order ⇒ drift, re-anchor all cites |
| P11 | hg3 meter Δ0 baseline | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` | 64 label (63 truth) | ≠64 ⇒ queue drift ⇒ STOP-with-datum |
| P12 | submodule pin | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | any other ⇒ era-pin move by another lane ⇒ STOP |
| P13 | needle inventory before typing | rc-intake §1 five-file needles re-grepped via `git show HEAD:` — every typed-old-side count==1 at cited line (audit-3 law: never type blind) | all count==1 | any ≠1 ⇒ re-anchor; unresolvable ⇒ stop |

**CONDITIONAL summary (P4–P8):** GO-branch = a3-fix E1+E2 landed ⇒ R-c types CA-R1..4 as
**ids 9–12**, `RB_CANARY_MAX` **8→12**, spawn **+4 after :397 (post-E1 re-anchor — E1 inserts
≈+10 lines below :57, so :387-397/:417-446 cites shift; re-grep, needle-not-line)**. STOP-branch
= any of P4–P7 fails ⇒ no typing, one stop-datum commit citing the failing grep verbatim.

---


## Seat 4 — T2 FULL (synth title receipts)

- **Goal:** T2 seat — EV-4 `title_scene_instance` def-add + synth title receipts (GX_TITLE_SYNTHETIC banner legs, fnv two-source `0xFC1F1EB79CB71A66` repo-prime).
- **Governing:** `docs/p3-t2-seat-brief-1.md` (`49c7d30`) over `docs/p3-t2-presheet-1.md` §9+§10 (SOLE T2 authority).
- **Arm condition:** R-c landed (`RB_CANARY_MAX 12` ==1, A88C5A36 paste proxy ≥1) + synth pair present on disk (ABSENT ⇒ STOP, never fabricate).
- **Hard cap:** 50 min seat wall-clock → PARTIAL with NOT-seat-ready rows; typ 2 / cap 4 (t2 §9.7 supersedes §8 row-4 2/3).
- **Key gate:** banner/S1/S2/bound-1/walk-end receipt legs + two-source fnv; g9_log[256]==1 T3-unlanded marker; NEW stop: era-pin move at seat = STOP.

Preconditions (verbatim from the governing brief's §preconditions):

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

---


## Seat 5 — T3

- **Goal:** T3 seat — regen slice_fn legs + title-scene hunks; hg3 64→68 label (63→67 truth, ERRATA-3/4 +4); g9_log cap 256→512 flip belongs HERE.
- **Governing:** `docs/p3-t3-seat-brief-1.md` (`abb0be2` + `9e69f49` drift/P2 fix) over t3 presheet §7 (E2/E3/E4 needles SOLE authority) + §8 SHIFT rows.
- **Arm condition:** v8+v9+v10 batch landed (P2: count 3 / `93f0e5fa` / batch-land commit) AND T2 landed (P3: `"tts"`==1, `g9_t2_`≥1 ⇒ delete T3's own def row, EV-4 dedup).
- **Hard cap:** 50 min seat wall-clock → PARTIAL; 1 event typ / cap 2.
- **Key gate:** t23 §2 intake/landing +4 CHECKs; regen GUARD-miss = STOP-never-retype-blind; **T-d sub-leg HOLD** (§6: v7b-green-gate UNSATISFIED at authoring ⇒ HOLD, severable, seat re-greps SystemSaveData shape).

Preconditions (verbatim from the governing brief's §preconditions):

## 3. Preconditions — verify FIRST at seat HEAD, in order (all `git show HEAD:`; working tree never read)

| # | check | exact command | PASS at seat-5 wake | observed @`c620ec4` | FAIL branch |
|---|---|---|---|---|---|
| P1 | submodule pin | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca…975` | ✅ same | any other ⇒ era-pin moved ⇒ §7 E1–E6 byte-verification re-run at new tip before ANY typing (E8 gitlink-scoped note), else STOP |
| P2 ⚠CONDITIONAL | **v8+v9+v10 batch landed** (regen slice_fn + baseline link depend on it — §E baseline red-at-link) | `git show HEAD:host/input/include/pso_input.h \| grep -c 'ControllerInputContext \*pad'` ; `git show HEAD:host/bringup/waiver-header.sha256` ; `git log --oneline \| grep -iE 'REPIN-426-(6\|7\|8) SEAT'` | 3 / `93f0e5fa…` / batch-land commit present (probe-green receipt in its message) | **1 (pre-v8 residue elsewhere; :69-70 still `void *pad`) / `d4382fcd…` / STOP datums only** (`9c2bf21` leg-5, `807c1c5` leg-6 RED; v10 sheet live w/ sibling) | unlanded ⇒ **queue STOP — do not type**; wait for rows 1–4 |
| P3 ⚠CONDITIONAL | **T2 landed** (T3 after T2 per §8 row order + shared needles `chs2`/S8, first-lander law) | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -c '"tts"'` ; `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -c 'g9_t2_'` | 1 / ≥1 | **0 / 0** ⇒ T2 seat unrun | 0 ⇒ STOP (queue order); if landed ⇒ EV-4: `title_scene_instance` def present ⇒ **delete T3's own def row** (t23 §3; double-def = link error, stop-(c) grammar) |
| P4 | g9_log 256 marker (T3-unlanded state) | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -c 'g9_log\[256\]'` | 1 (@:28) — intake state; landing flips to 512 (H6) | ✅ 1 | 512 ⇒ T3 already landed ⇒ stop, escalate |
| P5 | hg3 meter intake | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` ; `… \| grep 'CHECK(' \| grep -vc '^[[:space:]]*#'` | **64 label / 63 truth** → expect **68 / 67** at landing (+4, ERRATA-3/4 §B) | ✅ 64/63 | ≠64 ⇒ queue drift ⇒ STOP-with-datum to ledger, never type around |
| P6 | EV-3 retype-to-successor adoption | `git show HEAD:docs/p3-t3-presheet-1.md \| grep -c 'TTitleLogo::TTitleLogo'` ; `git grep -c 'TUnk_804EE470' 8369a016f` | ≥1 (§7 E2 landed) AND 0 hits tree-wide (dead-confirmed) | ✅ / ✅ | ⇒ E2/E3/E4 needles are SOLE era-needle authority; no TUnk_ text may appear in typed hunks |
| P7 | driver/menu witnesses (MUST-NOT / Δ0) | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` ; `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` | 42; `RB_CANARY_MAX` per row-2/3 state (7 pre-a3/E1 8 post; never a T3 edit) | ✅ 42 / 7 | ≠42 ⇒ STOP-with-datum |
| P8 | T3 base needles inventory | every §1 typed-old-side `grep -cF` via `git show HEAD:` at seat HEAD: gen `chs2` (@:61 [post-v5] form, §8 row 1), S8 comment (@:122), H4 `struct TTitleScene : TObject {`+ctor (:99–100), H5 extern (:162→:167 post-batch), H3 member pair (:195→:196), E5(b) extern (:265→:266), seam :44/:182/:185/:186, T-a/b/c (:220/:416/:437), T-d (:443), mk needle (:585→:588 post-batch) | all count==1 at cited-or-shifted line | base cites verified unshifted @`c620ec4` this turn | any ≠1 ⇒ re-anchor via §4; unresolvable ⇒ stop |

---


## Seat 6 — brand-knob

- **Goal:** `GX_LOGO_BRAND=sega|st|adx` knob (sega 8 / st 16 / adx 0) — unset = sega byte-identical, zero-pin.
- **Governing:** `docs/p3-bk-seat-brief-1.md` (`731c463`) over `docs/p3-brand-knob-1.md` (f3fc36a + ADDENDUM 5825c2b, SOLE hunk authority) + intake `2897ed4` (GO).
- **Arm condition:** rows 1–5 landed — v10 GeoTypes `GC_Mtx`≥1 + probe green (P4), a3-fix E1/E2 (P5/P6: RB_CANARY_MAX ≥8, `0.4964`≥1), R-c (P7: A88C5A36FCE92E31==1), T3 (P8: cap 512 + hg3 68 label).
- **Hard cap:** 40 min seat wall-clock → PARTIAL; 1 event typ / cap 2.
- **Key gate:** fixture/genuine 13/13 + frames 24/24 + exit 37/37 w/ 7 SKIPPED non-sega + settled 25/25 all brands; driver CHECK 42 UNMOVED; P12 preview.sh :54-55 first-lander branch (vs T4 zone, needle-not-line); P13 stop-8 :919 re-grep duty.

Preconditions (verbatim from the governing brief's §preconditions):

## 3. Preconditions — verify FIRST at seat HEAD, in order (all `git show HEAD:`; working tree never read)

| # | check | exact command | PASS at seat-6 wake | FAIL branch |
|---|---|---|---|---|
| P1 | v8 batch landed (H4) | `git show HEAD:host/input/include/pso_input.h \| sed -n '69,70p'` | both lines carry `ControllerInputContext *pad` | `void *pad` → row 1 unlanded → STOP (queue order; stop-9) |
| P2 | v9 pin (VP1) | `git show HEAD:host/gx/vi_branch.mk \| grep -n 'DECOMP_SHA :='` | `25:\tDECOMP_SHA := 8369a016f` | `6b38b5383` → STOP |
| P3 | waiver header landed state | `git show HEAD:host/bringup/waiver-header.sha256` | `93f0e5fa…` (v8 one-disclosed-commit, ledger §F) | `d4382fcd…` = pre-v8 → STOP (pairs P1/P2) |
| P4 ⚠CONDITIONAL | v10 successor landed (v9 STOP datum `807c1c5` discharged) | `git ls-tree HEAD host/bringup/include/dolphin/mtx/ ; git show HEAD:host/bringup/include/dolphin/mtx/GeoTypes.h \| grep -c 'GC_Mtx'` | v10 sheet landed (resolve sha via `git log --oneline -- docs/p3-repin-426-8.md`) + `GC_Mtx` count ≥1 AND v8 linked-probe GREEN + battery = precondition (t45b stop-2) → GO; **if v10 not yet landed but v8/v9 rows pass: STOP — row 1 incomplete, probe leg 6 (gxdl) red-at-link class untyped** | — |
| P5 ⚠CONDITIONAL | a3-fix E1 landed | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` | GO-branch: `#define RB_CANARY_MAX 8` or higher (R-c landed ⇒ 12) → continue; STOP-branch: `… 7` → a3-fix unlanded → seat does NOT type; emit stop-datum only | — |
| P6 | a3-fix E2 landed (baseline print values) | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c '0.4964'` | ≥1 — TI 0.2625 / CANARY 0.6851 band is BASELINE at this seat (0 → STOP-branch: row 2 unlanded) | 0 ⇒ STOP-datum |
| P7 | R-c landed (row 3 before row 6) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'A88C5A36FCE92E31'` | 1 (chrome-page CHECK present = menu 14 era) | 0 ⇒ rows 3–5 unlanded ⇒ STOP (queue order) |
| P8 | T3 landed (row 5 before row 6) | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` | cap **512** + `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` → 68 label (67 truth) | 256/64 ⇒ T3 unlanded ⇒ out-of-order ⇒ STOP-with-datum; other ⇒ record drift, intake greps govern (brand-knob opens no bringup file — witness only) |
| P9 | **driver CHECK == 42 (stop-7)** | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | **42** (naive label, CA-A3-1; comment-only E2 diff cannot move it) | ≠42 ⇒ witness-stack break (C5) ⇒ STOP-with-datum to ledger, never type around |
| P10 | RB_CANARY home = menu driver only | `git grep -l 'RB_CANARY' HEAD -- 'host/gx'` | sole hit `host/gx/dl/gx_menu_driver.cpp` | any hit in `gx_logo_driver.cpp`/other ⇒ id-space collision ⇒ STOP, escalate (intake §3: logo SKIPs assign zero ids) |
| P11 | submodule pin | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | any other ⇒ era-pin move by another lane ⇒ STOP |
| P12 ⚠CONDITIONAL | preview.sh :54-55 first-lander state vs T4 zone | `git show HEAD:host/gx/preview/preview.sh \| sed -n '54,55p'` | **first-lander branch:** alternation `window\|dl\|menu\|logo\|logo-genuine\|frames-genuine` (no `title-*`) → type sheet §3 splice after :55 as authored; **T4-first branch:** line already carries `title-synth\|title-genuine` (out-of-order row 8) → re-anchor by needle quote, splice BRAND validation after the LIVE case line, never by line number (t45 §1 / t45b stop-5 / presheet-2 collision law) | neither grammar ⇒ third-party edit ⇒ STOP |
| P13 | **stop-8 re-grep duty (a3-fix E2 :919 cite shift)** | all H2–H7 needles are BELOW `gx_logo_driver.cpp:919` ⇒ re-grep every intake-§1 needle string verbatim at seat HEAD, use printed lines (needle-not-line; strings stay unique ⇒ cite-shift only, mechanical) | every count==1 at re-printed line | any ≠1 ⇒ re-anchor from sheet §2 quotes; ambiguous ⇒ STOP (sheet stop-1) |

**CONDITIONAL summary (P4–P6, P12):** GO-branch = rows 1–5 landed (v8+v9+v10 batch linked,
a3-fix E1+E2, R-c, T2, T3) ⇒ brand-knob types H1–H7 + preview hunks as authored, cites
re-printed per P13. STOP-branch = any P1–P7/P9–P11 fail ⇒ no typing, one stop-datum commit
citing the failing grep verbatim.

---


## Seat 7 — T6a pump-link (LEG A only)

- **Goal:** pump-link LEG A — `gx_dl.mk` link rows A1–A5 + driver :90 stub A6; T6b is a SEPARATE gated rung, NOT this seat.
- **Governing:** `docs/p3-t6a-seat-brief-1.md` (`fe104dc` pre-staged content + `9d68c8e` disclosure) over t6 presheet §2a + intake `69aa327` (+§ERRATA-R2).
- **Arm condition:** rows 1–6 landed — v10 probe green (P3), a3-fix+R-c (P4), T3 hg3 68 label + g9_log 512 (P5/P6), brand-knob `GX_LOGO_BRAND` ≥1 (P8).
- **Hard cap:** 40 min seat wall-clock → PARTIAL; 1 event typ / cap 2.
- **Key gate:** Δ0 on hg3 (adds ZERO CHECKs); P12 pump-flip sites under host/gx == 0 at intake; P10 stop-3 duty — verify vs ACTUAL landed diff (sheets lie, diffs don't); P11 mirror trio text-verbatim (line numbers STALE-BY-QUEUE).

Preconditions (verbatim from the governing brief's §preconditions):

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

---


## Seat 8 — T4-synth-subset

- **Goal:** synth-only title subset — new `gx_title_dl.h`/`gx_title_driver.cpp`, preview title subjects; k4 0→11/12 pinned at THIS receipt + E4 SG-3 wire-stream golden.
- **Governing:** `docs/p3-t4-seat-brief-1.md` (`2d1398b`) over ps2 `718b545` (SEAT-READY YES; E4 fold `c797bc0`) + `bfa03cd` §2; blockers queue-only per reconcile `3370734`.
- **Arm condition:** P1–P7 flip GO — v8/v9+v10 batch landed probe-green, T2+T3 landed (512 / 67 truth), R-c 12, brand-knob/T6a landed (preview + gx_dl.mk zones re-anchored), pin HELD.
- **Hard cap:** 45 min seat wall-clock → PARTIAL with NOT-seat-ready rows; events per §8 row 8 (3/4 morning-pack, brief governs).
- **Key gate:** SG-1 era re-extract vs ps2 §1.1 byte-for-byte; synth pair fnv pre-launch gate `0xFC1F1EB79CB71A66`; `Title_eng` 0 (synth-subset ONLY, stop-9); genuine exit-3 until Title_eng; synth never substitutes owner pixels.

Preconditions (verbatim from the governing brief's §preconditions):

## 3. Preconditions — verify FIRST at seat HEAD, in order (all `git show HEAD:`; working tree never read)

Live state @`9b7a105` this turn in the PASS column: every unlanded row is **⚠CONDITIONAL — false
at write-turn**; this brief dispatches only when P1–P4 flip GO.

| # | check | exact command | GO | FAIL branch (live @`9b7a105`) |
|---|---|---|---|---|
| P1 ⚠COND | v8 batch landed (B1, stop-2): H4 retype | `git show HEAD:host/input/include/pso_input.h \| sed -n '69,70p'` | both lines `ControllerInputContext *pad` | `void *pad` → v8 unlanded → **seat does not start** (LIVE: void* ⇒ FAIL) |
| P2 ⚠COND | v9 landed + probe GREEN (B1): the v9 STOP datum `807c1c5` (probe leg 6 gxdl4 RED, GC_Mtx class) must be superseded by a landed v10 batch | `git show HEAD:host/gx/vi_branch.mk \| grep -n 'DECOMP_SHA :='` ; `git log --oneline -10 \| grep -iE 'REPIN-426-8\|v10'` | `DECOMP_SHA := 8369a016f` line present AND v10 landing commit with probe-green receipt | line absent / only STOP datum → baseline red-at-link (ledger §E) → **seat does not start** (LIVE: absent ⇒ FAIL) |
| P3 ⚠COND | waiver header landed-state (grep, never own — C6/§F) | `git show HEAD:host/bringup/waiver-header.sha256` | `93f0e5fa…` (post-v8 one-disclosed-commit) | `d4382fcd…` = pre-v8 → pairs with P1/P2 STOP (LIVE: d4382fcd ⇒ FAIL); any OTHER sha ⇒ STOP+escalate |
| P4 ⚠COND | T2+T3 seats landed per §8 order rows 4-5 (stop-1 / B2) | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` ; `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep 'CHECK(' \| grep -vc '^\s*#'` | g9_log cap **512** (T3's flip) AND hg3 truth **67** (label 68) | cap 256 / truth 63 = T3-unlanded marker ⇒ **seat does not start** (LIVE: 256 / 63 ⇒ FAIL). Any other pair ⇒ queue drift ⇒ STOP-with-datum |
| P5 | R-c/menu state upstream (row 3) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -n 'define RB_CANARY_MAX'` | `12` (R-c landed) | `7`/`8` ⇒ rows 2-3 unlanded ⇒ STOP (LIVE: 7 ⇒ FAIL) |
| P6 ⚠COND | preview.sh first-lander zone (stop-5 / B3): brand-knob row 6 and T6a row 7 precede | `git show HEAD:host/gx/preview/preview.sh \| sed -n '54p'` | whatever alternation is LIVE (6-8 subjects — needle quote governs, never line number) | `title-synth` already present ⇒ T4 already landed → stop, escalate (LIVE: original six subjects ⇒ brand-knob NOT first-lander yet; at seat splice titles into the live alternation) |
| P7 ⚠COND | T6a state for H-C needles (ps2 §2(c): same file, different zone) | `git show HEAD:host/gx/dl/gx_dl.mk \| grep -n 'menu:'` | menu row(s) present post-T6a link-row move ⇒ re-grep H-C needles against landed text | zero hits ⇒ unexpected ⇒ STOP-re-anchor (LIVE: `:33 menu:` + `:104` link row intact ⇒ T6a unlanded) |
| P8 | era-pin HELD (stop-4 discharged; MUST-NOT) | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | any other sha ⇒ pin bump by another lane (row B, #432-held) ⇒ STOP, never chase (LIVE: holds ✓) |
| P9 | SG-1 era re-extract at seat (ps2 B4 duty — type, don't trust paper) | `git show 8369a016f:src/pso/ui/frontend/TTitleScene.cpp \| sed -n '56,78p;102,149p;152,199p;203,205p'` vs ps2 §1.1 tip ranges | payloads match ps2 §1.1 table byte-for-byte (tables VERBATIM; lobby_record_table NORM-IDENTICAL w/ `&title_texture_list` spell-out) | any §1.1 range ≠ table ⇒ STOP that slice, pin-flag receipt (stop-11) |
| P10 | k4 zero at intake | `git ls-tree HEAD host/gx/dl/ \| grep -c title` ; `git show HEAD:host/gx/dl/gx_dl.mk \| grep -c 'title:'` ; `git show HEAD:host/gx/preview/preview.sh \| grep -c title` | `0` / `0` / `0` (LIVE: all 0 ✓) | nonzero ⇒ T4 already landed → stop, escalate |
| P11 | synth supply pair staged (never fabricate) | `ls host/bringup/local_assets \| grep -c title_synth` (path-class listing only) | 2 (`title_synth.gvm` + `.slices.json`; fnv pre-gate `0xFC1F1EB79CB71A66`, 65606 B) | absent ⇒ STOP — supply §5 ask, never generate at seat (LIVE: 2 ✓) |
| P12 | era-art gate state | `ls host/bringup/local_assets \| grep -ci Title_eng` | 0 = expected (synth-subset ONLY, stop-9; `title-genuine` = exit-3) | nonzero ⇒ real bytes landed ⇒ STOP: this brief covers synth subset only; full-T4 = separate re-typed lane (LIVE: 0 ✓) |
| P13 | driver/menu/frames baseline (stop-6 anchors) | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | driver naive 42 (LIVE: 42 ✓); menu 14/14 printf + frames 24/24·37/37·25/25 = run.sh receipts, Δ0 | ≠42 ⇒ witness-stack break ⇒ STOP-with-datum to ledger |
| P14 | needle inventory before typing | ps2 §2 H-A..H-E old-side needles each `grep -cF` == 1 at seat HEAD (re-verified count==1 this turn @`9b7a105` for H-C `menu: $(BIN)/gx_menu` :33 + link row :104, H-D `:54` case + `:6`/`:55` usage sites — note :55 carries echo-quoting, grep each site's own line) | all count==1 | any ≠1 ⇒ re-anchor by needle quote; unresolvable ⇒ STOP (no -w/-i/-E slack — a broadened hit is not a hit) |

**CONDITIONAL summary:** at write-turn every queue blocker (B1 v8/v9 probe-green, B2 T2/T3,
B3 first-lander state, P5 R-c) is CONFIRMED-UNSATISFIED — dispatch this brief only at a seat HEAD
where P1–P7 flip GO. B4 (k4 11-vs-12) is not a blocker — it is pinned by THIS seat's receipt.

---


## Seat 9 — T5-capture N=121

- **Goal:** N=121 capture (LEG1 synth anchors 0→127/30→255/60→127/90→0/119→120 + wrap; LEG2 title-genuine exit-3 ONLY) + row-10 owner-eyeball artifacts (frames 0/30/60/90/119/120, 640×480).
- **Governing:** `docs/p3-t5-seat-brief-1.md` (`9e937b8`) over presheet `9e752df` (PREREQ-T4) + E3 fold `de04cca` + t45b Card 2.
- **Arm condition:** T4 landing commit present AND its receipt carries **k4 11/12 AND the E4 SG-3 wire-stream golden** (golden absent ⇒ STOP-escalate, never invent baseline). Fully pre-typed once flipped — no discovery owed.
- **Hard cap:** 35 min seat wall-clock → PARTIAL; 1–2 events typ / cap 2.
- **Key gate:** determinism double-run FIRST; wire-stream gate greps Q2 receipt same-turn; OUTDIR-outside-repo hard stop (:59-60 exit-2, zero capture bytes committed); waiver law 93f0e5fa-only else Scott explicit OK.

Preconditions (verbatim from the governing brief's §preconditions):

## 3. PREREQ list — verification commands FIRST at seat HEAD (working tree never read)

Live @`9b7a105` this turn: every Q1–Q4 row FAILS ⇒ **⚠CONDITIONAL — this brief dispatches only
after T4-synth-subset lands**; Q rows carry GO/STOP branches.

| # | check | exact command | GO | FAIL branch (live) |
|---|---|---|---|---|
| Q1 ⚠COND | T4-synth-subset landed (t5 §6 item 1 / §5 stop-2): **every §1 PREREQ-T4 row flipped PRESENT** | `git ls-tree HEAD host/gx/dl/ \| grep -c title` ; `git show HEAD:host/gx/preview/preview.sh \| grep -c 'title-synth\|title-genuine'` ; `git show HEAD:host/gx/dl/gx_dl.mk \| grep -c 'title:'` ; `git show HEAD:host/gx/dl/gx_title_driver.cpp \| grep -c 'GX_TITLE_'` | all ≥1 (binary sources + subjects + target + getenv present) | ANY 0 ⇒ seat does not start (LIVE: 0/0/0, file absent ⇒ FAIL) |
| Q2 ⚠COND | T4 landing receipt figures (t5 §5 stop-5: k4 from receipt, never from paper) | `git log --oneline \| grep -i 'P3-T4-SYNTH-1'` then `git show HEAD:docs/p3-t4-synth-1.md \| grep -E 'k4\|SG-3\|golden'` | receipt present with **k4 = 11 or 12** (grep figure) AND **SG-3 wire-stream golden: fnv1a64 color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120** (ps2 §6 E4 makes both mandatory) | k4 figure absent ⇒ STOP; **golden absent ⇒ STOP — receipt broke the E4 two-sided promise, escalate to T4 lane, NEVER invent baseline numbers here** (LIVE: no receipt ⇒ FAIL) |
| Q3 ⚠COND | v8+v9 landed, probe green (stop-4; t45b Card 2 via Card 1 stop-2) | `git show HEAD:host/bringup/waiver-header.sha256` | `93f0e5fa…` present-tense check (v8 one-disclosed-commit state) | `d4382fcd…` ⇒ v8 unlanded ⇒ does not start (LIVE: d4382fcd ⇒ FAIL; v9 probe leg 6 RED datum `807c1c5` supersession required, same as T4 brief P2) |
| Q4 | T2/T3 landed (row order; meter preconditions) | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` ; `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep 'CHECK(' \| grep -vc '^\s*#'` | cap 512 AND truth 67 (label 68) | 256/63 ⇒ rows 4-5 unlanded ⇒ STOP (LIVE: 256/63 ⇒ FAIL) |
| Q5 | supply pre-launch gate (stop-8) | `ls host/bringup/local_assets \| grep -c title_synth` + repo-prime fnv1a64 (prime `0x100000001B3`, offset `0xCBF29CE484222325` — NOT std FNV-1a) of `title_synth.gvm` | pair present AND fnv == `0xFC1F1EB79CB71A66` (65606 B) | fnv mismatch ⇒ capture input drifted ⇒ **STOP before launching** (LIVE: pair present, 2/2) |
| Q6 | era-art gate state | `ls host/bringup/local_assets \| grep -ci Title_eng` | 0 = expected (synth-only tonight) | nonzero ⇒ STOP — re-plan with real bytes, this brief is synth-subset grammar (LIVE: 0 ✓) |
| Q7 | landed shared laws this seat relies on (verified LANDED @`9bb3ee6`, t5 §1; re-grep) | `git show HEAD:host/gx/preview/preview.sh \| grep -n 'never committable'` ; `grep -n 'subject unavailable'` on same | OUTDIR refusal `:60`-era + exit-3 channel `:40`-era both present | absent ⇒ runner changed under us ⇒ re-anchor line cites, STOP if law gone (LIVE: present ✓) |
| Q8 | meter baseline re-grep (intake greps govern) | driver `grep -c 'CHECK('` on `gx_logo_driver.cpp` | 42 (LIVE ✓); menu 14/14 printf, frames 24/24·37/37·25/25, k4 intake == Q2 receipt figure | any drift ⇒ stop-5/stop-6 discipline, STOP-with-datum |

**CONDITIONAL summary:** Q1/Q2 flip together at the T4 landing commit; until then this seat is
PREREQ-blocked on paper AND in fact. Once flipped, the seat is fully pre-typed: §4 commands
verbatim, §5 leg table as acceptance checklist, §6 frame set for the eyeball, §7 deltas — no
discovery owed at seat time.

---

## ERRATA-WAKE-PACK-1a (append-only, integrator, authored @HEAD `a54e79c`, ZERO-BUILD)

- **Seat-4 row (Seat 1, dispatch label "seat-4") Key-gate line: probe v3 (v10 §probe, §3 block above) SUPERSEDED** by `docs/p3-probe3-audit-1.md` §4 (`a54e79c`) as-printed corrected probe — v3-as-printed **INSUFFICIENT** (S1 era byte-parity/alias set, stop-31 guard counts, 8(3) twin absence all silent), v3 **+ leg 0b** **SUFFICIENT** for the seat-4 gate; leg 0b runs after leg 0, before legs 1–6, parse-only; twin counter MUST use bash-3.2-guarded `{ grep -v -x "$G" || true; }` (naive form silent-aborts on green path).
- **Downstream rows re-resolved as ancestors of `a54e79c` same-turn — all YES, zero sha drift:** a3-fix `fe104dc`/`c620ec4`, R-c `6c4dbda`, T2 `49c7d30`, T3 `abb0be2`/`9e69f49`, BK `731c463`/`2897ed4`, T6a `9d68c8e`/`fe104dc`, T4 `2d1398b`, T5 `9e937b8`.
- **a3-fix (Seat 2) arm condition: text stands** (still gated on seat-1 batch landing receipt); wake now led by `docs/p3-a3fix-consolidate-1.md` (`5721795`+`5913b8b`), baseline re-resolved @`9d9901e`/`3ab54b7` — driver 42/1780/md5 `c91647d2…`, menu :57=7, gitlink `8369a016f` held.
- **Seat 1/seat-4 wake now additionally led by** `docs/p3-seat4-consolidate-1.md` (`3ab54b7`); v10 closure **CONFIRM / GO for seat-4** per `docs/p3-closure-recheck-1.md` (`c2aa2eb`) — supersedes nothing in `d97ccb5`, confirms it.
- **R-c, T2, T3, BK, T6a, T4, T5: NO CHANGE** since authoring — no post-pack doc amends their cites; R-c arm row re-cited VERBATIM by a3fix-consolidate §4.

---

## SEAT-5 — merged v7→v11 batch (dispatch label "seat-5"; supersedes Seat 1 dispatch row — v11 typing owed per stop-34/35 datum `62ac249`; wake FIRST)

- **Goal:** land v7→v11 merged batch as one disclosed seat — v7–v10b typed set as printed + v11 enum-surface typing (MAIN_PHASE class); expected commit subject **REPIN-V11-SEAT**; probe GREEN before battery (run.sh 14/14 receipt in msg).
- **Governing:** `docs/p3-repin-426-4/5/6/7/8.md` + v10b `3305902` + `docs/p3-repin-426-9.md` (426-9 sha TBD — verify at landing: `git log --oneline -1 -- docs/p3-repin-426-9.md`; seat does not start until present); stop datum `62ac249` rides as input.
- **Prior state (verify FIRST, same-turn):** `git merge-base --is-ancestor 62ac249 HEAD` rc=0; `git log --name-only --pretty= 62ac249..HEAD | grep -v '^$' | grep -vc '^docs/'` == 0 (docs-only commits since datum); `git status --porcelain | grep -c '^ M'` == 13 (dirty baseline as-found); `git ls-tree HEAD -- external/pso-decomp` → gitlink `8369a016f` (checkout untouched).
- **Key gate:** probe v3 **AS PRINTED** (`docs/p3-probe3-audit-1.md` §4, `a54e79c`; leg 0b bash-3.2-guarded twin form mandatory per `e460b59`) + v11's leg-4c extension when 426-9 lands.
- **Abort chain:** stopped again ⇒ ONE stop-datum commit at `docs/p3-repin-426-9-seat-stop-1.md` (stop grammar: failing grep verbatim, revert; landing or stop-datum, no third outcome).
- **Next wake after GREEN:** a3-fix via `docs/p3-a3fix-arm-1.md` (`9f67daf` + ARM-2 append when present — `git log --oneline -1 -- docs/p3-a3fix-arm-1.md`).

> Drift disclosure (row `6e4163c`): write-step HEAD `3818bf5` moved mid-lane to `4d1be61` (sibling docs-only `4917411`/`362bb37`/`4d1be61`, zero code delta) before commit step; all cites re-verified ancestor-of-`4d1be61` same-turn YES, 426-9 still ABSENT (TBD stands), ARM-2 append present = `4917411`, 13-dirty + gitlink `8369a016f` as-found.

---

## §9 POST-SEAT5 RE-WAKE (append-only, integrator, authored @HEAD `b14dbad`, ZERO-BUILD; submodule gitlink `8369a016f` held — `git ls-tree HEAD -- external/pso-decomp` → `160000 commit 8369a016f…975` same-turn; working tree never read as source; live sibling docs p3-t2-arm-1/p3-bk-arm-1/p3-t6a-arm-1/p3-meter-ledger-1 (ERRATA-6 in flight) stayed out — cited read-only; all cited shas merge-base --is-ancestor YES same-turn; no -A/amend/push/kanban/builds; Scott Lowry identity; disc paths never printed)

### 9.1 What landed since this pack was written (seat-5 / 19 dirt-stamps / arm cards)

- **REPIN-V11-SEAT landed `f82e564`** (merged v7→v11 batch: S/G/W + R0/H + VH/VP + T1/M1 @pin `8369a016f`) — integrator-verified **run.sh rc=0** (740-line log, 15 EXIT=0 greps = 14 suite legs + 1 pre-existing run_input.sh dup echo, menu 13/13 pre-R-c, driver CHECK 42, trio c5dbc75d/18011 B + d5ede9bb/29799 B + 0da56e92/12082 B byte-exact); receipt **`c639659`** (`docs/p3-seat5-receipt-1.md`). The pack Seat 1 dispatch row (`2230ba3`) and SEAT-5 row (`6e4163c` + `4a607b8`) are **superseded as dispatch rows** — seat-5 is DONE, not dispatched.
- **19 dirt-stamps landed (b14dbad1 chain, all docs-only, intake HEAD `2c22284` re-resolved same-turn, from `f82e564`)** — 11 briefs: `499ece6`(a3-fix) `935b38a`(R-c) `e8a591a`(T3) `6e2c02d`(BK) `d2d7d36`(T6a) `765c2b6`(T4) `73a430e`(T5) `e13b9ca`(T7) `5916d96`(T8) `b14dbad`(T9a) `1fe277b`(T6b); 8 consolidates: `acaa1ca`(T2) `7280ea9`(RC) `cca138c`(BK) `1553b51`(T6a) `1b2d13b`(T6B) `ee0a191`(T9) `83c2d61`(T78) `548f189`(seat4). All stamp "expect 0 M + untracked build/" (13 baseline files landed in f82e564).
- **rc-arm card `10ee3ac`** (`docs/p3-rc-arm-1.md`) — pre-inked R-c arm card, fires at a3-fix landing (~13:55-14:30); §2 stale-row flag: seat4/seat5-era "expect 13 M" rows incl rc-seat-brief `6c4dbda` preamble stale by one event, cite `f82e564`.
- **T9b brief `2c22284`** (`docs/p3-t9b-seat-brief-1.md`, PARTIAL@cap; §12 drift: f82e564 CODE landed mid-lane ⇒ waiver datum now `93f0e5fa…`, v8 [post-v8] re-anchor seat-time-due, v9 leg PARTIAL).
- **T7/T8 briefs `e5adf7e`/`4067bca`** (+ dirt-errata `e13b9ca`/`5916d96`); **T9a/T6b briefs `76ec006`/`5c9f4db`** (+ dirt-errata `b14dbad`/`1fe277b`; T6b brief errata `fd16fac` + `88e4c48`).
- **ERRATA-6 in flight** — working-tree edit to `docs/p3-meter-ledger-1.md` (§ERRATA-6 at :258, uncommitted, intake HEAD `b14dbad`); live sibling doc — NOT touched, NOT committed here. TBD-verify: `git log --oneline -1 -- docs/p3-meter-ledger-1.md` → `eaa5d5d` (last committed tip).
- **T2/BK/T6a arm cards in flight** — `docs/p3-t2-arm-1.md`, `docs/p3-bk-arm-1.md`, `docs/p3-t6a-arm-1.md` — no committed sha; TBD-verify: `git log --oneline -1 -- docs/p3-t2-arm-1.md` / `docs/p3-bk-arm-1.md` / `docs/p3-t6a-arm-1.md` (all ABSENT at write-turn).

### 9.2 Per-row dispatch table — pack rows 2–9 (pack rows; morning-pack §8 queue rows 2–8 + pack row 9; morning-pack §8 row 9 = T4b NOT carried, see 9.4)

| pack row | seat | governing brief sha | checklist sha | arm card sha | cap | gate |
|---|---|---|---|---|---|---|
| 2 | a3-fix | `docs/p3-a3fix-seat-brief-1.md` @ `499ece6` (over `fe104dc`/`c620ec4`) | `docs/p3-a3fix-consolidate-1.md` @ `5913b8b` (over `5721795`) | `docs/p3-a3fix-arm-1.md` @ `4917411` (ARM-2 over `9f67daf`) — FILLED | 45 min → PARTIAL; 1 ev / cap 3 | E2 deviation legs TI 0.2625/CANARY 0.6851 (>0.005 ⇒ stop-1 fallback leg); STOP-3 leg floor 0.500 = midpoint 0.4964; RB_CANARY_MAX 7→8; menu 13/13 leg-count |
| 3 | R-c | `docs/p3-rc-seat-brief-1.md` @ `935b38a` (over `6c4dbda`) | `docs/p3-rc-consolidate-1.md` @ `7280ea9` (over `a28f2e1`/`a875759`) | `docs/p3-rc-arm-1.md` @ `10ee3ac` — FILLED | 25 min → PARTIAL; 1 ev / cap 2 | menu 14/14 post-landing; driver CHECK 42 MUST-NOT; spawn +4 after :397 (post-E1 re-anchor, needle-not-line) |
| 4 | T2 | `docs/p3-t2-seat-brief-1.md` @ `49c7d30` | `docs/p3-t2-consolidate-1.md` @ `acaa1ca` (over `c4024e3`) | `docs/p3-t2-arm-1.md` — TBD-verify (`git log --oneline -1 -- docs/p3-t2-arm-1.md`; ABSENT at write-turn) | 50 min → PARTIAL; typ 2 / cap 4 | banner/S1/S2/bound-1/walk-end receipt legs + two-source fnv `0xFC1F1EB79CB71A66`; g9_log[256]==1 T3-unlanded marker; era-pin move = STOP |
| 5 | T3 | `docs/p3-t3-seat-brief-1.md` @ `e8a591a` (over `abb0be2`/`9e69f49`) | `docs/p3-t3-consolidate-1.md` @ `ee048ac` (over `429503c`) | none — TBD (no arm-card doc; next-wake = BK via checklist) | 50 min → PARTIAL; 1 ev / cap 2 | t23 §2 +4 CHECKs (68 label/67 truth); regen GUARD-miss = STOP; **T-d PRE-TYPED** (SUPERSEDED HOLD — see 9.4); cap 256→512 flip |
| 6 | brand-knob | `docs/p3-bk-seat-brief-1.md` @ `6e2c02d` (over `731c463`) | `docs/p3-bk-consolidate-1.md` @ `cca138c` (over `362bb37`) | `docs/p3-bk-arm-1.md` — TBD-verify (`git log --oneline -1 -- docs/p3-bk-arm-1.md`; ABSENT at write-turn) | 40 min → PARTIAL; 1 ev / cap 2 | fixture/genuine 13/13 + frames 24/24 + exit 37/37 (7 SKIPPED non-sega) + settled 25/25; driver CHECK 42 UNMOVED; preview.sh first-lander branch |
| 7 | T6a | `docs/p3-t6a-seat-brief-1.md` @ `d2d7d36` (over `9d68c8e`/`fe104dc`) | `docs/p3-t6a-consolidate-1.md` @ `1553b51` (over `4d1be61`) | `docs/p3-t6a-arm-1.md` — TBD-verify (`git log --oneline -1 -- docs/p3-t6a-arm-1.md`; ABSENT at write-turn) | 40 min → PARTIAL; 1 ev / cap 2 | Δ0 on hg3 (zero CHECKs); P12 pump-flip sites host/gx == 0; P10 stop-3 duty vs ACTUAL landed diff; P11 mirror trio verbatim |
| 8 | T4-synth-subset | `docs/p3-t4-seat-brief-1.md` @ `765c2b6` (over `2d1398b`) | `docs/p3-t45-consolidate-1.md` @ `3818bf5` | none — TBD (no arm-card doc) | 45 min → PARTIAL; 3/4 events (§8 row 8) | SG-1 era re-extract vs ps2 §1.1 byte-for-byte; synth pair fnv pre-launch `0xFC1F1EB79CB71A66`; Title_eng 0 (synth-subset ONLY, stop-9); k4 0→11/12 at THIS receipt |
| 9 | T5-capture N=121 | `docs/p3-t5-seat-brief-1.md` @ `73a430e` (over `9e937b8`) | `docs/p3-t45-consolidate-1.md` @ `3818bf5` (shared with row 8) | none — TBD (no arm-card doc) | 35 min → PARTIAL; 1–2 ev / cap 2 | determinism double-run FIRST; wire-stream gate greps Q2 receipt same-turn; OUTDIR-outside-repo hard stop; waiver `93f0e5fa`-only |

### 9.3 Chain-state block — what f82e564 changed (intake absolutes re-resolved @`b14dbad` same-turn)

- **0-dirt**: 13 baseline dirties COMMITTED in f82e564 (34 files) → authoritative expectation = `git status --porcelain | grep -c '^ M' == 0` + untracked build/ dirs (build/bringup, build/gxdl, build/gxwindow, build/input, build/vi_branch — never committed, never read as source). All 19 dirt-stamps cite this. Seat4/seat5-era "expect 13 M" rows are stale — re-read as 0-M; re-typing absolutes needs Scott (STATUS.md:194 flag in receipt c639659).
- **Live working-tree state @write-turn**: 1 M = ERRATA-6 in flight (docs/p3-meter-ledger-1.md, uncommitted) — stale-by-one-event vs the 0-M authoritative command; cite, do not repair.
- **Waiver**: `93f0e5fa…` in tree (was `d4382fcd` pre-v8; sha256 re-verified same-turn). Waiver-law rows re-read as 93f0e5fa-only-else-Scott-OK.
- **RB_CANARY_MAX**: still `7` @`b14dbad` (gx_menu_driver.cpp :57) — a3-fix (row 2) has NOT landed; no pack row may bump it; row-2/3 P4 rows stay conditional GO-branch at 8.
- **R-c**: A88C5A36FCE92E31 == 0 — row 3 unlanded; menu still 13-era; spawn_canary == 9 post-E1 (row 3 P8).
- **E2**: 0.4964 == 0 — row 2 E2 unlanded; TI 0.2625/CANARY 0.6851 bands still pending (row 2 gate).
- **hg3**: 64 label / 63 truth (T3 unlanded); g9_log cap 256 (@:28); driver CHECK 42 (UNMOVED); A88C5A36FCE92E31 == 0; gitlink `8369a016f` HELD (ls-tree same-turn); upstream #432 OPEN; submodule read-only detached.
- **Banked post-§8 rows** (no pack rows; serial cite-only per 334e77e §4): T6b `5c9f4db`(+`fd16fac`+`88e4c48`+`1fe277b`) / checklist `1b2d13b`; T7 `e5adf7e`(+`e13b9ca`) / checklist `83c2d61`; T8 `4067bca`(+`5916d96`) / checklist `83c2d61`; T9a `76ec006`(+`b14dbad`) / checklist `ee0a191`; T9b `2c22284` PARTIAL@cap / checklist `ee0a191`. No arm cards for any banked row — TBD-verify `git log --oneline -1 -- docs/p3-t7-arm-1.md` / `docs/p3-t8-arm-1.md` / `docs/p3-t9a-arm-1.md` / `docs/p3-t6b-arm-1.md` / `docs/p3-t9b-arm-1.md` (all ABSENT at write-turn).

### 9.4 §8 rows SUPERSEDED (pack-side marks; morning-pack §8 rows named)

- **§8 row 1 (v7 seat)** → SUPERSEDED: landed as v11 merged batch `f82e564` (REPIN-V11-SEAT, receipt c639659); pack Seat 1 dispatch row (`2230ba3`) and SEAT-5 row (`6e4163c`, `4a607b8`) are DONE records, not dispatch rows.
- **§8 row 9 (T4b)** → SUPERSEDED/no-dispatch: pack carries no T4b seat (Seat 8 = T4-synth-subset, Seat 9 = T5-capture); T4b "T4 unlanded → NO" stands — do not dispatch.
- **Pack Seat 5 (T3) T-d HOLD** → SUPERSEDED: PRE-TYPED per `eaa5d5d` (ERRATA-5-ADD, T-d HOLD→PRE-TYPED) + `ee048ac` (TD-FOLD-2 §6-note): single HG3.282 golden+canary block (4 CHECKs = T3's whole +4, 64/63→68/67), anchor :441, needle==1 @:443, seat verify ONE command `git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED' ==1` (ca63288 gate grammar stale).
- **All briefs/consolidates' "expect 13 M" preamble rows** → SUPERSEDED: expect 0 M + untracked build/ (19 dirt-stamps).
- **All briefs/consolidates' waiver "d4382fcd" preamble rows** → SUPERSEDED: `93f0e5fa` in tree (f82e564; re-verified same-turn).
- **Seat-5-era preconditions** (v7-v10 batch landed / 13-dirty / d4382fcd) → SUPERSEDED: f82e564 landed; waiver 93f0e5fa; 0-dirt (see 9.3).
- Pack Seat 4 T2 P4 row (waiver 93f0e5fa-only, d4382fcd⇒STOP) — text stands (GO-branch now satisfied), not superseded.

### 9.5 Stale rows / TBD-verify (explicit — do not dispatch past)

- **ERRATA-6** — uncommitted working-tree edit (docs/p3-meter-ledger-1.md §ERRATA-6 at :258, intake HEAD `b14dbad`) — TBD-verify `git log --oneline -1 -- docs/p3-meter-ledger-1.md` → `eaa5d5d` (last committed tip); do NOT edit or commit.
- **T2/BK/T6a arm cards** — TBD-verify `git log --oneline -1 -- docs/p3-t2-arm-1.md` / `docs/p3-bk-arm-1.md` / `docs/p3-t6a-arm-1.md` (ABSENT at write-turn; in flight).
- **T9b brief `2c22284`** PARTIAL@cap §12 drift — v8 [post-v8] re-anchor seat-time-due; do not dispatch past that row without re-verify.
- **Banked rows (T6b/T7/T8/T9a/T9b)** — briefs `5c9f4db`/`e5adf7e`/`4067bca`/`76ec006`/`2c22284`, checklists `1b2d13b`/`83c2d61`/`ee0a191`; no arm cards — TBD-verify arm-card paths per 9.3; serial cite-only per 334e77e §4.
- **Next wake after GREEN** (chain state): a3-fix (row 2) is next — `9f67daf` + `4917411` ARM-2, rc-arm card `10ee3ac` fires at a3-fix landing; R-c (row 3) armed on that landing.

### 9.6 ERRATA (append-only, integrator, authored @HEAD `ee519dd`, ZERO-BUILD; all cited shas merge-base --is-ancestor YES same-turn)

- **ERRATA-6 landed `00d449e`** (P3-METER-LEDGER-1-ERRATA-6, own-path, intake HEAD `b14dbad` re-resolved same-turn, commit-step HEAD `abe861c`; ERRATA-5 §A re-grep loop CLOSED with landed receipts: driver naive 42/call-site 41, menu file-grep naive 8/call-site 7 (run.sh printf 13/13 proxy), hg3 truth 63/label 64 (T-d/T3 unlanded), g9_log cap 256 (T3 unlanded), RB_CANARY_MAX 7 = pre-a3-fix snapshot at b14dbad, waiver 93f0e5fa landed, 7/7 Δ0 CONFIRMED, zero deviations) — during this lane. The §9.1/§9.5 "ERRATA-6 in flight, uncommitted, eaa5d5d last committed tip" claims are **SUPERSEDED** by this landing: meter-ledger tip is now `00d449e` (ancestor of this commit); T-d PRE-TYPED verdict (eaa5d5d/ee048ac) stands independently. Do NOT re-read 9.5's ERRATA-6 row as authoritative for tip state.
- **T2 arm card `docs/p3-t2-arm-1.md` appeared as untracked mid-lane** — ABSENT at write-turn stands; TBD-verify command in 9.2/9.5 remains authoritative (`git log --oneline -1 -- docs/p3-t2-arm-1.md`; in flight, live sibling — NOT touched here).
- **0-dirt re-verified same-turn at this commit**: `git status --porcelain | grep -c '^ M'` == 0 (working tree clean for tracked docs; untracked build/ dirs + docs/p3-t2-arm-1.md only).
- **T2 arm card landed `25ed29d`** (P3-T2-ARM-1, own-path, write-step HEAD 10ee3ac → commit-step HEAD ee519dd, docs-only drift, zero code delta; pre-inked T2 arm card, fires at R-c landing ~15:15; §2 prior-state 0-dirt + gitlink 8369a016f verified same-turn) — during this lane. §9.2 row 4 "arm card TBD-verify" and §9.5's T2 arm-card row are **SUPERSEDED** by this landing: T2 arm card is FILLED @ `25ed29d` (brief 49c7d30 + consolidate acaa1ca cited inside, marked re-resolve-at-wake).
