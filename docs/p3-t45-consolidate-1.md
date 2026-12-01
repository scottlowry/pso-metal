# P3-T45-CONSOLIDATE-1 — integrator wake checklists for T4-synth-subset then T5-capture landings (docs only, ZERO-BUILD, authored 2026-12-01)

Two wake sections, run in queue order (§8 rows 8→9): T4 landing wake first; T5 wake dispatches only
once the T4 landing receipt flipped Q1/Q2 GO. All commands committed-tree reads (`git show` /
`git ls-tree` / `git grep`) — working tree never read as source. Governing: T4
`docs/p3-t4-seat-brief-1.md` (`2d1398b`) over ps2 `718b545` (SEAT-READY YES; E4 fold `c797bc0`);
T5 `docs/p3-t5-seat-brief-1.md` (`9e937b8`) over presheet `9e752df` + E3 fold `de04cca` + t45b
Card 2; meter law ledger ERRATA-4 §D/§E/§F + ERRATA-5 (`1420448`) line "at T4/T5 seats: hg3 truth
**67 / label 68** queue-expected … T4/T5 add ZERO hg3 CHECKs ⇒ intake == landing"; owner-artifact
plan `docs/p3-t5-presheet-1.md` §3; era-color `docs/p3-era-color-bytework-1.md` §2 (`0febdd9`);
race law `9b7a105`; wake grammar `docs/p3-wake-pack-1.md` (`2230ba3`) Seat 8/9 rows. All cited shas
`merge-base --is-ancestor` = YES at authoring HEAD same-turn. `93f0e5fa` = waiver-LAW value, not a
repo object. Shared loops apply to BOTH sections: Claims==stat + `fe104dc` race-check per
seat4-consolidate §2 pattern; pins zero-move per t3-consolidate §5 command set (trio grep 4 +
sizes 18011/29799/12082 B, L9 fnvs 4, supply goldens, gitlink `8369a016f…` + submodule leading
space, waiver `93f0e5fa…` STABLE — T4/T5 MUST-NOT-move any); push+ls-remote on green branch only
(`git push origin main; git ls-remote origin refs/heads/main` == local HEAD); ERRATA-6 on
deviation only (one append-only section to `docs/p3-meter-ledger-1.md`).

---

## 1. T4-synth-subset landing wake (seat 8; receipt = `P3-T4-SYNTH-1` commit + `docs/p3-t4-synth-1.md`)

**Branches:** A COMMITTED-green ⇒ spot-verify §3 → push → arm T5 (§2) + §3 owner trigger |
B STOP-DATUM ⇒ no push, route to missing blocker (B1 v8-probe / B2 T2+T3 / B3 first-lander / P5 R-c) |
C PARTIAL with NOT-seat-ready rows ⇒ no push, re-dispatch | D undeclared pin move ⇒ STOP-census |
E `title-synth` already present BEFORE landing (P10 nonzero = T4 already landed by rogue lane) ⇒
escalate | F Δ0 breakage (hg3 ≠67/68, menu ≠14, driver ≠42, frames suite drift = stop-6) ⇒
STOP-with-datum.

**Spot-verify (all `git show HEAD:` at wake):**

```bash
# 1. k4 0→11/12 — figure comes from the RECEIPT, never paper (B4/OQ-1; pinned at THIS landing)
git show HEAD:docs/p3-t4-synth-1.md | grep -E 'k4|SG-3|golden'
#   expect: k4 = 11 (SG-1/2/3/5 + SG-R1/2/3/5 + HOLD-a3×3) OR 12 (+SG-4-partial); intake was 0:
git ls-tree <pre-T4-HEAD> -- host/gx/dl/ | grep -c title          # expect 0 at intake
git ls-tree HEAD -- host/gx/dl/ | grep -c title                   # expect >=2 (gx_title_dl.h + gx_title_driver.cpp)
git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'title:'              # expect >=1 (target present)
git show HEAD:host/gx/preview/preview.sh | grep -c 'title-synth\|title-genuine'  # expect >=1 (subjects spliced into LIVE alternation, needle-not-line)
# 2. SG-3 wire-stream golden PRESENT beside k4 figure (ps2 §6 E4 two-sided promise):
#    fnv1a64 (repo prime 0x100000001B3) color0 byte-stream f=0..120 + per-anchor emission-list
#    fnvs f=0/30/60/90/119/120. GOLDEN ABSENT ⇒ STOP — escalate to T4 lane, NEVER invent baseline.
# 3. GX_TITLE_SYNTHETIC lines present (synth contract + banner law, stop-10):
git show HEAD:host/gx/dl/gx_title_driver.cpp | grep -c 'GX_TITLE_'            # expect >=1
git grep -n 'GX_TITLE_SYNTHETIC' HEAD -- host/gx/                            # REQUIRED=1 env law present
git show HEAD:docs/p3-t4-synth-1.md | grep -c 'SYNTHETIC title supply — NOT era art'  # receipt MUST print banner line
# 4. Δ0 rows (T4 opens no bringup, no suite growth):
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('              # 68 label / truth 67 — Δ0 post-T3
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1  # 512 — Δ0 (T3's flip)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('                # 42 — MUST-NOT
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -n 'define RB_CANARY_MAX'  # 12 (R-c state) — Δ0
# 5. synth-subset ONLY (stop-9): era-art gate unchanged —
ls host/bringup/local_assets | grep -ci Title_eng                             # expect 0; nonzero ⇒ STOP (full-T4 = separate re-typed lane)
# 6. Title_eng 0/12 ⇒ title-genuine = exit-3 loud-UNAVAILABLE channel intact (preview.sh :40-era)
```

Any §1 pin move without receipt declaration ⇒ branch D. Deviation from these expectations ⇒
ERRATA-6, never silent absorption.

---

## 2. T5-capture landing wake (seat 9; receipt = `docs/p3-t5-capture-1.md` pinning terminal k4)

Dispatch only at a HEAD where T4 flipped Q1/Q2: all four Q1 commands ≥1 AND T4 receipt carries
k4 11/12 + SG-3 golden. **Branches:** same A–F grammar | E third branch: `GX_TITLE_EXIT` capture
bytes found IN REPO ⇒ hard stop (§5 law below) | F: k4 ≠ T4-receipt figure + 1–2 envelope (12–14,
ps2 §3).

**Spot-verify (N=121 protocol, t5-presheet §1/§2 = SOLE protocol authority; capture RUNS AT SEAT,
wake reads receipt + tree only):**

```bash
# 1. N=121 LEG 1 receipt (only tonight-legal capture): GX_TITLE_EXIT=121 sh host/gx/preview/preview.sh
#    title-synth 1 — full frame%120 sine period + wrap; wave anchors f=0→127, 30→255, 60→127,
#    90→0, 119→120; wrap f=120≡f=0 = period proof; GX_TITLE_SLICES UNSET (intentional, synth §5).
git show HEAD:docs/p3-t5-capture-1.md | grep -E 'N=121|anchor|wrap|double-run|golden|k4'
#   expect: determinism DOUBLE-RUN FIRST stated; wire-stream gate grepped vs T4 receipt SAME-TURN;
#   L4 pulse ABSENCE in N=121 correct not a miss; terminal k4 = T4 figure + 1–2, pinned here.
# 2. LEG 2: title-genuine = exit-3 ONLY (no genuine capture while census 0/12):
git show HEAD:docs/p3-t5-capture-1.md | grep -c 'exit-3\|exit 3'              # receipt states genuine exit-3 leg
# 3. OUTDIR-outside-repo VERIFIED (hard stop 1 — t5 §5): preview.sh refuses in-repo OUTDIR exit-2
git show HEAD:host/gx/preview/preview.sh | grep -n 'never committable'        # present (:59-60 era; absent ⇒ runner changed under us ⇒ re-anchor/STOP)
git show HEAD:host/gx/preview/preview.sh | grep -n 'subject unavailable'      # present (:40-era exit-3 channel)
git ls-files | grep -ciE '\.png$|\.ppm$|capture'                              # expect 0 — captures NEVER in repo
git status --porcelain | grep -cE '^\?\? .*(\.png|\.ppm)'                     # expect 0 new image files anywhere; artifacts stay /tmp/preview-title-synth-<stamp>/ path-class
# 4. supply pre-launch gate (stop-8) receipt-stated: title_synth.gvm fnv == 0xFC1F1EB79CB71A66 (65606 B)
# 5. Δ0 + pins: identical command set to §1 items 4/6 + header pins block (T5 adds ZERO hg3 CHECKs;
#    driver 42; menu 14/14; frames 24/24·37/37·25/25; waiver 93f0e5fa-only law).
```

---

## 3. OWNER-ARTIFACT trigger (SHARED — fires at T4 landing for `title-synth` subject; full N=121 frame set at T5)

No gates on owner images (render-QA law, 0 events). Frame set: **f=0, 30, 60, 90, 119, 120** — five
wave anchors + wrap, each a **whole composed 640×480 title-present render** via preview.sh subject
`title-synth` (T4-gated; at T4 wake render what EXISTS, at T5 wake send the full N=121 capture set),
OUTDIR **outside repo** (`:59-60` refuses in-repo paths, exit-2 — proof frames never committable):

```bash
OUTDIR=/tmp/preview-title-synth-<stamp> sh host/gx/preview/preview.sh title-synth 1   # run at wake; files stay under /tmp path-class
```

- **Era-color bindings = `docs/p3-era-color-bytework-1.md` §2 WITNESS column (post-a3-fix),
  verbatim:** menu-font[0] (255,255,255,0), [1] (255,255,255,109), [2] (255,255,255,182), [3]/[6]
  (255,255,255,255) polarity-INVARIANT, [4..127] (0,0,0,0); menutext01_e[0] (255,255,255,255),
  [2] (0,0,0,182), [3] (187,187,187,255), [15] (0,0,0,255); hyouji_a[1] (0,119,136,0)
  SUPPLY-GATED; row 9 menutext01_e[10] = **(222,222,222,255)** — census EF7B claim CONTRADICTED
  (raw-byte arbiter, fold `2a03046`), never print the census value.
- **SYNTHETIC-marked honesty caption per frame** (t5 §3, re-typed): geometry/motion era-law typed;
  PRESS START pixels = synthetic silhouette (checkerboard stand-in, NOT art); banner/tiles/rings/
  pulse = absent-on-synth (fail-loud binds), NOT era pixels; no synthetic-color placeholder in an
  owner-judgment frame; synth never counts as era art / never substitutes owner pixels (stop-9).
- **Attach via `MEDIA:/tmp/preview-title-synth-<stamp>/<frame>.png`** by-name reference; neutral
  vision prompts, never primed: "which element is visible where, and does its position change
  between these frames?" / "read the alpha ramp you observe at the four mid frames" — never "is
  this beautiful", never "this should look like PSO".
- **Owner word closes the loop ONLY on:** OQ-1 motion set (wave+pulse = tonight's set?) and
  OQ-5 view_scale 1:1 vs 0.85 (never silently fixed). Era-art acceptance remains STOPPED pending
  `Title_eng` bytes (supply ask row 13). Any deviation from this trigger's cited plan ⇒ ERRATA-6.
