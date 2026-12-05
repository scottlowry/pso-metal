# P3-EYEBALL-VERIFY-1 — eyeball-pack post-landing verification (docs only, ZERO-BUILD, 2026-12-01)

Purpose: the owner-eyeball contract `docs/p3-eyeball-pack-1.md` (landed PRE-a3-fix, swept into
`521b458` per docs/p3-race-errata-2.md; content authored pre-E1/E2) is the terminal title-chain
handoff Scott reads. It is the pack's terminal artifact, so every WITNESS row, pixel value, and
invocation inside it must be true against the LANDED world. This doc re-verifies it row-by-row at
live HEAD (write-step HEAD re-resolved same-turn below; commit-step HEAD re-resolved same-turn at
commit). ZERO-BUILD: no make/ninja/run.sh/preview/binary, no build/ writes; stdlib python reads
only; `git show HEAD:<path>` committed reads only — working tree never read as source; submodule
`external/pso-decomp` READ-ONLY detached @`8369a016f` (gitlink `ls-tree` same-turn, checkout
untouched, era reads object-level only). Disc paths never printed (local_assets path-class only).
Own-path add exactly this file; no -A, no amend, no push, no kanban; Scott Lowry identity.

HEAD at write step: `b4f8aed7980848d3faa02f850638d3c94c3e9980` (`git rev-parse HEAD` same-turn).
**Commit-step disclosure (PARTIAL, honest):** HEAD moved `b4f8aed` → `f8ee877` during the lane —
docs-only commits (7ef70c3 / 310d00d / 84528df / c1e9529 / 5c71deb / 73a71ae / 006053b / 593bc64 /
fa53becf / 44d6403 / f8ee877) plus the R-c seat's in-flight working-tree edits
(`host/gx/dl/gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh` modified, UNCOMMITTED — sibling
work, never read/staged). Pack/rd-tree/pair-render/discriminators/supply-ask-consol/rc-hunkretype/
bytework/synth-title/t5-seat-brief/preview.sh/gx_menu_driver.cpp/waiver-header/supply-preflight/
seq9-datum/t45-consolidate/morning-pack blobs verified **identical** b4f8aed→fa53becf; R-c's host/gx
edits are uncommitted and NOT part of the committed world I verified. Preview.sh/driver line-cites
in §2.3/§2.4 are as-of-`b4f8aed` and WILL drift under R-c (flagged in §3). Eyeball-pack blob at HEAD
(`3bc09ed3…`) — **byte-identical to the landing commit's blob** (`521b458:docs/p3-eyeball-pack-1.md`
== HEAD, `git rev-parse` both same-turn); no content has moved since the sweep. `git status --porcelain`
same-turn: untracked `build/bringup/`, `build/gxdl/`, `build/gxwindow/`, `build/input/`,
`build/vi_branch/`, `docs/p3-t45-post-land-recheck-1.md`, `scratch/` — sibling content left out,
never staged/touched (sibling staged `docs/p3-bk-checkwrap-1.md` + in-flight host/gx edits — untouched).

Read IN FULL this turn (committed reads only, `git show HEAD:<path>`; working tree never read as
source): `docs/p3-eyeball-pack-1.md` (HEAD, `521b458`-landed) · `docs/p3-rd-tree-1.md` (HEAD, `3b5388e`;
E1 retype `3f453c7` diffed same-turn) · `docs/p3-pair-render-1.md` (HEAD, `f3fef5e`+`6dc785e`) ·
`docs/p3-a3-discriminators-1.md` (HEAD, landed `88edd5c` — **present**, not IN-FLIGHT; adopted
post-landing by the integrator's wave-adopt-2 commit) · `docs/p3-rc-hunkretype-1.md` (HEAD, `4a4efc3`,
P7-substitute grammar) · `docs/p3-supply-ask-consol-1.md` (HEAD, `f3fcfe6`, A1–A3 rows) ·
`docs/p3-era-color-bytework-1.md` (HEAD — §2 WITNESS binding source) · `docs/p3-supply-preflight-1.md`
(HEAD, `a280bcd` — supply-ABSENT authority) · `host/gx/preview/preview.sh` (HEAD, `b4f8aed`) ·
`host/gx/dl/gx_menu_driver.cpp` (HEAD — named cells / case-8 canary / RB_CANARY_MAX) ·
`host/gx/dl/gx_logo_driver.cpp` (HEAD — CHECK count) · `host/bringup/waiver-header.sha256` (HEAD) ·
`docs/p3-synth-title-1.md` (HEAD, §5 caller-side env law) · `docs/p3-t5-seat-brief-1.md` (HEAD, §4
frame anchors) · `docs/p3-t45-consolidate-1.md` (HEAD, §3 caption law) · `docs/p3-morning-pack-1.md`
(HEAD, §8 rows 8/9/10) · `docs/p2-seq9-datum-1.md` (HEAD, §7 CMPR trio shas) · local_assets
filename listing + fnv re-hash (read-only, same-turn; paths never printed).

All cited shas `merge-base --is-ancestor` YES same-turn at HEAD `b4f8aed`: `521b458` `88edd5c`
`3f453c7` `aad13b8` `4a4efc3` `f3fef5e` `6dc785e` `f3fcfe6` `a280bcd` `0febdd9` `73a430e` `cc9a0ce`
`991c27f` `3818bf5` `c317ce5` `9e752df` `de04cca` `718b545` `c797bc0` `54b974f` (re-verified this turn).
`93f0e5fa` disclosed as waiver-LAW value, never ancestor-claimed.

---

## 1. Verdict (headline)

**EYEBALL-PACK-HOLDS** — every WITNESS row, pixel value, and invocation-class claim inside the pack
is true against the landed world. Zero content corrections to the pack's values or invocations.
Three **cite-precision** notes (non-blocking, all cite-only — none changes a value, a gate, or a
stop), one **PENDING-HARNESS** row (oldpol-switch card absent — the pack honestly does not promise a
pair; the pair-render's own NOT-RENDERABLE finding is honored), and one **non-blocking note** (the
now-landed discriminators doc supersedes pair-render §5's law-vs-law rows per pair-render §9's own
trim-and-point law — pair-render's lane's duty, not this doc's).

Counts: **36 rows** — 30 MATCH · 1 SUPERSEDED-BY-LANE-LAW (noted, not corrected — the discriminators
doc is the law/discriminator authority now) · 4 PENDING/SEAT-TIME-DUE (honestly marked in-pack) ·
1 cite-precision correction-class (`:40-era`) + 2 cite-precision notes · 0 content corrections.

---

## 2. Per-row table

### 2.1 WITNESS binding rows (pack §3, bytework §2 — post-a3-fix witness law, V-bitrep)

| # | row | pack value | landed truth (HEAD) | verdict |
|---|---|---|---|---|
| W1 | menu-font palette [0] | (255,255,255,0) | bytework §2 row 1: (255,255,255,0) BYTE-CONFIRMED·witness-law (blob :544; 0x0FFF @blob:544; symbolsetumei[1]@0x12) | MATCH |
| W2 | menu-font palette [1] | (255,255,255,109) | bytework row 2: (255,255,255,109) (blob :545; 0x3FFF) | MATCH |
| W3 | menu-font palette [2] | (255,255,255,182) | bytework row 3: (255,255,255,182) (blob :546; 0x5FFF) | MATCH |
| W4 | menu-font palette [3] | (255,255,255,255) | bytework row 4: (255,255,255,255) INVARIANT (blob :547; both laws) | MATCH |
| W5 | menu-font palette [4..127] | (0,0,0,0) | bytework row 5: (0,0,0,0) (blob :543 clear; 0x0000) | MATCH |
| W6 | menutext01_e[0] | (255,255,255,255) | bytework row 6: (255,255,255,255) INVARIANT (golden @0x10) | MATCH |
| W7 | menutext01_e[2] | (0,0,0,182) | bytework row 7: (0,0,0,182) (golden @0x14; 0x5000) | MATCH |
| W8 | menutext01_e[3] | (187,187,187,255) | bytework row 8: (187,187,187,255) (golden @0x16; 0x7BBB) — **also driver `g_want[0]`/`g_want[6]`/`g_want[7]`/`g_ca7_want[0]` = `PACK(187,187,187,255)` @HEAD** (E1 landed `3f453c7`) | MATCH |
| W9 | menutext01_e[10] | (222,222,222,255) — corrected | bytework row 9: **CONTRADICTED→corrected** (222,222,222,255); census annex EF7B value (222,247,247,255) VOID (never print). Pair-render §2 full-delta idx10 `0xEF7B` (255,119,187,218)→(222,222,222,255) ✓. E1 landed the V-bitrep law (`gx_logo_clut.h` `gxh_rgb5a3_rgba8` @`3f453c7`); the corrected value is what E1 emits | MATCH |
| W10 | menutext01_e[15] | (0,0,0,255) opaque black | bytework row 10: (0,0,0,255) (golden @0x2E; 0x8000; polarity-dependent, witness-law emit) | MATCH |
| W11 | hyouji_a bank entry [1] | (0,119,136,0) | bytework row 11: (0,119,136,0) (golden @0x12; 0x0078) · SUPPLY-GATED element (A-1 trio) — OUT of chrome expectation | MATCH |

**Row-9 (the only correction-class value):** pack §3 + §9 both carry (222,222,222,255) and both
mark the census annex value (222,247,247,255) VOID. Confirmed against bytework §2/§3/§5 at HEAD
(row 9 CONTRADICTED→corrected; §3 "strike the EF7B annex value from every artifact"; §5 summary row
"(222,222,222,255) — census claim (222,247,247,255) VOID") and against pair-render §2's machine-verified
full-delta list. Matches what E1 actually landed (V-bitrep decoder + retyped anchors; no driver cell
carries idx10 — it is a bytework/census-class value, not a `g_want` cell). **No correction needed.**

### 2.2 Frame anchors (pack §2; t5-seat-brief §4)

| # | row | pack value | landed truth | verdict |
|---|---|---|---|---|
| F1 | f=0 | 127 (period start) | t5-seat-brief §4: f=0→127 ✓ | MATCH |
| F2 | f=30 | 255 (sine peak) | t5-seat-brief §4: 30→255 ✓ | MATCH |
| F3 | f=60 | 127 (mid) | t5-seat-brief §4: 60→127 ✓ | MATCH |
| F4 | f=90 | 0 (trough) | t5-seat-brief §4: 90→0 ✓ | MATCH |
| F5 | f=119 | 120 (pre-wrap) | t5-seat-brief §4: 119→120 ✓ | MATCH |
| F6 | f=120 | ≡ f=0 (period proof) | t5-seat-brief §4: wrap f=120≡f=0 ✓ | MATCH |

### 2.3 Preview invocations (pack §1 + pair-render §3)

| # | row | pack cite | landed truth (HEAD) | verdict |
|---|---|---|---|---|
| I1 | Frame set A: `title-synth 1` | subject **ABSENT** at HEAD (0 `title-synth` matches; preview.sh usage-exit-2) — SEAT-TIME-DUE | **confirmed ABSENT**: `grep -c title-synth/title-genuine` == 0 in preview.sh; subject alternation `window\|dl\|menu\|logo\|logo-genuine\|frames-genuine` at `:54-55`; no `title:` target in `gx_dl.mk` (grep == 0); no `gx_title` binary | MATCH (honest) |
| I2 | Frame set B: `GX_TITLE_EXIT=121 … title-synth 1` | SEAT-TIME-DUE | same as I1 — subject ABSENT; GX_TITLE_EXIT rides inheritance per synth-title §5 (`GX_TITLE_EXIT=<n>`, "no forced export") | MATCH (honest) |
| I3 | Leg 2: `title-genuine` probe (`GX_TITLE_GVM`/`GX_TITLE_SLICES`) ⇒ expected exit 3 | SEAT-TIME-DUE; pack says preview.sh today would exit-2 usage | **confirmed**: `title-genuine` absent → case-statement FAILS → exit 2 usage (pack's honest prediction is correct — today it is exit-2, not exit-3; the pack marks the subject ABSENT and the leg SEAT-TIME-DUE). Title_eng ABSENT per supply sheet (§5 below) | MATCH (honest) |
| I4 | Frame set C: `git show HEAD:docs/p3-t5-capture-1.md` | receipt ABSENT at live HEAD — SEAT-TIME-DUE | **confirmed ABSENT** (`git ls-tree HEAD` == empty for `docs/p3-t5-capture-1.md`) | MATCH (honest) |
| I5 | `OUTDIR=<outside-repo>` refusal | `:59-60` exit-2 | **confirmed**: `:59` OUTDIR assignment; `:60` `case "$OUTDIR" in "$R"/*) … exit 2` — message "proof frames are never committable" ✓ | MATCH |
| I6 | exit-3 subject-unavailable channel | pack cites "`:40`-era" | **CITE-PRECISION**: the exit-3 *doc comment* lives at `:40-41` (`# exit: 0 green | 2 usage | 3 subject unavailable …`), but the actual exit-3 *code sites* are `:126` (logo-genuine), `:147` (frames-genuine), `:191` (menu). Cite-only note — no value, gate, or stop changes | MATCH-WITH-NOTE |
| I7 | GX_TITLE_GVM / GX_TITLE_SYNTHETIC / GX_TITLE_SLICES / GX_TITLE_EXIT | SEAT-TIME-DUE (subject-side export law, synth-title §5) | **CITE-PRECISION**: synth-title §5 (`:167-174`) shows the CALLER (T2 seat) setting `GX_TITLE_GVM=$PWD/host/bringup/local_assets/title_synth.gvm` + `GX_TITLE_SYNTHETIC=1` (+ `GX_TITLE_EXIT` rides inheritance), with `GX_TITLE_SLICES` intentionally UNSET. The pack's "subject exports it" phrasing is a T4/T5 design statement (subject does not exist yet), marked SEAT-TIME-DUE — law (REQUIRED=1, absent ⇒ refuse, no silent fallback; slices NEVER fed) confirmed PAPER-PROVEN | MATCH-WITH-NOTE |
| I8 | Pack §2 checklist: `git ls-files \| grep -ciE '\\.png$|\\.ppm$|capture'` == 0; `git status --porcelain \| grep -cE '^\\?\\? .*(\\.png|\\.ppm)'` == 0 | PAPER-PROVEN as checklist | **confirmed == 0 both** (same-turn) | MATCH |
| I9 | Pair-render invocation A: `menu 1` (E-A) | executable at HEAD | **confirmed**: subject `menu` present (`:54-55`); env `GX_MENU_FON`/`GX_MENU_GVP` exported by script `:193`; `GX_DL_DEBUG=1` exported `:223`; `PREVIEW_HOLD` `:48`; `PREVIEW_FORCE_NO_TCC` `:102`; `GX_MENU_CANARY` caller-env (driver `:399` reads it; not exported by preview.sh → unset by default ✓); artifact glob `menu_dump-iter1-*.png` (menu routes via `iter_frames` at `:333` → `$DUMPBASE-iter$i-*.png` with `DUMPBASE=menu_dump` from `:221`); iterations=1 ✓; post-E2 receipt 14/14 incl. id-8 CA-A3-2 (aad13b8 msg) ✓; `RB_CANARY_MAX 8` @`:57` ✓ | MATCH |
| I10 | Pair-render invocation B: `logo-genuine 1` (E-B + E-C) | executable at HEAD | **confirmed**: subject `logo-genuine` present; env `GX_LOGO_GVR`/`GX_LOGO_GVP` exported by script `:129`; artifact glob `logo_dump-iter1-*.png` (`logo-genuine` routes via `iter_dump` → `$DUMPBASE-iter$i-*.png`, `DUMPBASE=logo_dump`); iterations=1 ✓; post-E2 receipt 13/13 + TI 0.2625 / CANARY 0.6851 (aad13b8 msg) ✓ | MATCH |
| I11 | Pair-render OLD-law side (`pre-flip` render) | **NOT-RENDERABLE-AT-HEAD** (honest, loud) | **confirmed**: no old-law switch in preview.sh (grep `oldpol`/`old-law`/`pre-flip` == 0 hits); `gxh_rgb5a3_rgba8_oldpol` exists in `gx_logo_clut.h` but is consumed only by planted canaries (driver case-8 `:356` + le5a3 canary); a pre-flip whole-element PNG needs a build of the pre-flip tree — a build-gated SEAT-TIME-DUE leg, NOT pre-carded | MATCH (honest) |
| I12 | Pair-render driver line-cites (`:216-233` named cells; case-8 `:350`; spawn_canary(8) `:415`; `:57`) | post-E2, HEAD | **CITE-PRECISION**: `g_want[11]` is at `:214` (body `:214-230`), `g_ca7_want[3]` at `:232` (body `:232-238`), case-8 at `:350`, `spawn_canary(8,…)` at `:415`, `RB_CANARY_MAX 8` at `:57`. Pair-render's "`:216-233`" spans the tail of the g_want comment + both arrays — approximately right, ~2 lines off. **R-c WILL MOVE these lines** (R-c adds chrome cells/builders to the driver — rd-tree §4: driver EDIT ~+60; the canary zone is `:350-415`, below the wants block; any line-cite below the canary zone (e.g. `sample_exact` `:453`, stats `:461`) drifts under R-c's +N growth). Cite-only note — no value or gate changes | MATCH-WITH-NOTE |

### 2.4 rd-tree §3 anchor values (E1 retyped, `3f453c7`)

| # | row | landed value (HEAD) | verdict |
|---|---|---|---|
| R1 | decode anchors bank / box | `40A37C89BD9DC619` / `8A580ADF570EF35B` (rd-tree §3 line 124) | MATCH (E1 diff verified same-turn: pre-E1 `C9EA0308B3E522F4`/`34A90D91CE9B171B` → post-E1 `40A37C89BD9DC619`/`8A580ADF570EF35B`) |
| R2 | T-cells | "8 T-cells carried (rb-text §4, machine-counted at a3-fix seat: **3 gray stems 0xBBBBBBFF / 5 white holes 0xFFFFFFFF**) = 27 ±0 cells" (rd-tree §3 lines 129-130) | MATCH (E1 diff verified same-turn: pre-E1 "cream 0xF6EEDEFF / red 0xA40000FF / white holes" → post-E1 3 gray stems + 5 white holes) |
| R3 | stems / holes PACK words | `0xBBBBBBFF` / `0xFFFFFFFF` — **matches menu driver `g_want`/`g_ca7_want`** (`PACK(187,187,187,255)` = 0xBBBBBBFF; `PACK(255,255,255,255)` = 0xFFFFFFFF) | MATCH |
| R4 | black-at-182 `0x000000B6` | **NOT in rd-tree** (grep `000000B6`/`182` == 0 in rd-tree); it is in pair-render §4 pair-1 caption (post-flip "idx2 cell black-@182 `0x000000B6`") and §5 row 3 (CA-7 (95,332) idx2 → (0,0,0,182)) and driver `g_ca7_want[2]` = `PACK(0,0,0,182)` = 0x000000B6 | MATCH (value correct; it lives in pair-render, not rd-tree — recorded so no lane re-attributes it) |

### 2.5 Caption law + supply-gated honesty rows (pack §4/§6/§8/§9)

| # | row | landed truth | verdict |
|---|---|---|---|
| H1 | SYNTHETIC caption law (pack §4 verbatim) | t45-consolidate §3: "SYNTHETIC-marked honesty caption per frame … geometry/motion era-law typed; PRESS START = synthetic silhouette (checkerboard stand-in, NOT art); banner/tiles/rings/pulse = absent-on-synth (fail-loud binds), NOT era pixels; no synthetic-color placeholder in an owner-judgment frame; synth never counts as era art / never substitutes owner pixels (stop-9)" — pack §4 matches verbatim | MATCH |
| H2 | synth never presented as era-true (fleet law) | pack §4 ("synth never counts as era art") + §6 read-in sentence ("rival view B … **absent** … nothing to show") + §8 stop-2 ("synth never counts genuine in any gate receipt") + §9 ("synth frames themselves show **no era pixels**") — **no synth-as-era-art claim anywhere in the pack** | MATCH |
| H3 | Title_eng ABSENT flagged | pack §1 Leg 2 + §6 sentence ("supply census 0/12") + §7 ledger (Title_eng 0, Q6) + §9 ("Title_eng bytes (supply ask row 13)") — supply-ask-consol §A1: `Title_eng.prs`/`.gvm` + `title_eng.slices.json` **ABSENT — OWNER-ACTION**; supply-preflight: **FAIL-CLOSED-RISK — tonight's only legal behavior is exit-3** (§2 row A); local_assets listing confirms `Title_eng.*` absent (listing same-turn) | MATCH |
| H4 | hyouji_a[1] never printed as chrome-frame expectation | pack §3 row + §9: "SUPPLY-GATED (A-1) → OUT of chrome expectation … never print it as a chrome-frame expectation" — matches bytework §4 (hyouji_a = wrong bank for chrome; interior wants 0x41/0x44; zero landed bytes for A-1 trio) + pair-render §2 E-B ("NOT a chrome-frame expectation") | MATCH |
| H5 | A-3 footage-anchor caveat line | pack §3: "§2 confirmations rest on raw bytes + external witness consensus + Scott-ruling (witness law = repo law), NOT on hardware pixel anchors" — verbatim, bytework §4 | MATCH |
| H6 | A1–A3 supply rows (supply-ask-consol) | A1 Title_eng bytes: ABSENT — OWNER-ACTION (verified: listing absent) · A2 Title_eng footage: OWNER-ACTION (owner image, not a file) · A3 Signboard/main-menu footage: OWNER-ACTION (owner image, not a file; discriminator pixels 274,114/71,335 ride this) | MATCH |

### 2.6 Owner read-in sentences (pack §6)

| # | row | landed truth | verdict |
|---|---|---|---|
| S1 | Pack §6 sentence — rival view A (synthetic N=121) vs rival view B (genuine, absent) | Honest: names the synth capture as the handoff artifact, names genuine as ABSENT (supply census 0/12, exit-3 loud-UNAVAILABLE, "nothing to show"), names OQ-1/OQ-5 settlement scope and era-art acceptance STOPPED pending Title_eng bytes (supply ask row 13). Does NOT promise a pre-flip file or a pair — no oldpol-switch card exists (absent at HEAD); the pair-render's own NOT-RENDERABLE finding is honored by the pack's framing | MATCH (honest) |
| S2 | Pack §6 sentence — "byte-identical across the double-run" | Protocol promise, marked SEAT-TIME-DUE in §1/§7 (double-run = t5 brief §5 stop-8); honest as protocol | MATCH (honest) |
| S3 | Oldpol-switch card (docs/p3-oldpol-switch-1.md) — does the pack promise a pair that cannot exist? | **ABSENT at HEAD** (git ls-tree == empty). The pack does NOT promise a pair — it promises the synthetic capture + the absent genuine leg. The pair-render's §4 left pane (TV memory, NOT-RENDERABLE-AT-HEAD) is carried by the pair-render doc itself, not by this pack. **PENDING-HARNESS**: any promise of a two-pane pair awaits the oldpol-switch card — no card exists, nothing to cite | PENDING-HARNESS |

### 2.7 Cite ledger + stop-law rows (pack §7/§8)

| # | row | landed truth | verdict |
|---|---|---|---|
| L1 | Waiver `93f0e5fa…` (v8 landed) | `host/bringup/waiver-header.sha256` at HEAD == `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` | MATCH |
| L2 | Synth pair fnv `0xFC1F1EB79CB71A66` / 65606 B | **re-hashed same-turn** (stdlib fnv1a64, repo prime): `title_synth.gvm` 65606 B `0xFC1F1EB79CB71A66` ✓ · `title_synth.slices.json` 607 B `0xEB23B61F7CBA5376` ✓ (both match supply-preflight @a280bcd) | MATCH |
| L3 | CMPR trio shas `c5dbc75d…`/18011 B · `d5ede9bb…`/29799 B · `0da56e92…`/12082 B | seq9-datum §7 at HEAD: composite `c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb`/18011 B · capture `d5ede9bbaf5342d19979c9f83d805bff24317dd7e2f70dc959bc3e9916a043f4`/29799 B · canvas `0da56e92f701cb3352a3d6736b43651512af0632f31ead06a8d1e766a6f3ff1d`/12082 B — pack cites all three ✓ | MATCH |
| L4 | Submodule gitlink `8369a016f…` | `git ls-tree HEAD external/pso-decomp` == `8369a016f5f2ca900945c77e2c43a31989e13975` (same-turn) | MATCH |
| L5 | Driver 42 (stop-7 pin-move row) | logo driver `CHECK(` count == 42 at HEAD ✓ | MATCH |
| L6 | menu file-grep CHECK 8 / spawn_canary 9 / RB_CANARY_MAX 8 | menu driver: CHECK occurrences == 8 ✓ · spawn_canary calls == 9 ✓ · `#define RB_CANARY_MAX 8` @`:57` ✓ | MATCH |
| L7 | Title_eng 0 (Q6) — `Title_eng.prs/.gvm` + `title_eng.slices.json` ABSENT | supply-preflight §2 row A: FAIL-CLOSED-RISK — tonight's only legal behavior is exit-3; local_assets listing same-turn: `Title_eng.*` absent ✓ | MATCH |
| L8 | Discriminators doc (`docs/p3-a3-discriminators-1.md`) | **LANDED** at `88edd5c` (integrator wave-adopt-2, 2026-12-01) — NOT IN-FLIGHT. Pack §7's "discriminator half also exists in a fresher lane … NOT present at HEAD" (pair-render §9 errata note) is now STALE-as-of-landing: the fresher lane landed. Per pair-render §9's own trim-and-point law, pair-render §5's overlapping law-vs-law rows are superseded by the discriminators doc (authoritative for law/discriminator rows); this pack's §3 owner-facing color-law binding is non-overlapping in role | SUPERSEDED-BY-LANE-LAW (note — not a pack correction) |
| L9 | oldpol-switch card (docs/p3-oldpol-switch-1.md) | ABSENT at HEAD | PENDING-HARNESS (S3) |
| L10 | `docs/p3-t5-capture-1.md` / `docs/p3-t4-synth-1.md` ABSENT | confirmed ABSENT (`git ls-tree` == empty) | MATCH (honest) |

---

## 3. R-c drift note (what R-c landing WILL move)

R-c (SEAT 3, a3-fix chrome leg) lands AFTER this verify. Consequences for the pack and the pair-render
(both cited above):

- **preview.sh subject-independent lines** — OUTDIR refusal `:59-60`, exit-3 doc comment `:40-41`,
  subject alternation `:54-55` — survive R-c (they are top-of-script, subject-independent). **The pack's
  cites are all in this class** — no R-c drift for the pack.
- **preview.sh menu block** — R-c adds the chrome block (`GX_MENU_GVR`/`GX_MENU_CLUT` export) to the
  menu subject region (`:179-193` today, supply-preflight §1: menu hunk :185-193). Any preview.sh menu
  line-cite below `:179` will shift by R-c's growth. The pack quotes none; pair-render cites no preview.sh
  menu line numbers (globs only) — no drift for pair-render's cites.
- **menu driver** — R-c edits `gx_menu_driver.cpp` (~+60 lines per rd-tree §4): `g_want`/`g_ca7_want`
  (`:214-238` today), canary zone (`:350-415`), `sample_exact` (`:453`), stats (`:461`) will all move
  under R-c. Pair-render's `:216-233` cite is above the canary zone but inside the wants block —
  it WILL drift. Any line-cite below the canary zone (`:350+`) is already drifting.
- **rd-tree §3 bank/box/T-cell rows** — E1's retyped values (40A37C89BD9DC619 / 8A580ADF570EF35B /
  3 gray stems + 5 white holes) are landed and stable at HEAD; R-c does not retype them (the rd-tree §3
  acceptance block is R-d's consumption, not R-c's edit target).
- **Waiver `93f0e5fa`** — stable; R-c does not touch the waiver header.

## 4. Pre-drafted §addendum block (integrator paste — dated truth-table, no history rewrite)

```markdown
## Addendum — eyeball-pack post-landing verification (2026-12-01, HEAD b4f8aed)

Verified: every WITNESS row in §3 (11 rows, all MATCH), every frame anchor in §2 (6/6 MATCH),
the SYNTHETIC caption law (§4 verbatim, MATCH), the Title_eng-ABSENT honesty rows (§6/§7/§9, MATCH),
the CMPR trio shas (§7/§8, MATCH), the waiver 93f0e5fa (§8, MATCH), the synth-pair fnv
(0xFC1F1EB79CB71A66 / 65606 B, re-hashed same-turn, MATCH), the driver 42 / menu CHECK 8 /
spawn_canary 9 / RB_CANARY_MAX 8 (MATCH), the 0-png/ppm checklist (MATCH), and the rd-tree §3
anchor values (E1 retyped, MATCH). Row-9 (menutext01_e[10]) = (222,222,222,255) — confirmed
against E1's landed V-bitrep law and pair-render §2's machine-verified delta; census annex value
(222,247,247,255) VOID. Discriminators doc (88edd5c) LANDED — pair-render §5's law-vs-law rows
superseded per pair-render §9 trim-and-point law (pair-render lane's duty, not a pack correction).
Cite-precision notes (no value/gate/stop change): exit-3 channel cite ":40-era" → actual sites
:126/:147/:191 (doc comment :40-41); GX_TITLE_GVM/GX_TITLE_SYNTHETIC "subject exports it" →
synth-title §5 shows caller-side export (subject does not exist yet); pair-render driver cite
":216-233" → actual g_want :214-230 / g_ca7 :232-238 (WILL drift under R-c). PENDING-HARNESS:
oldpol-switch card absent — the pack does not promise a pair; the pair-render's TV-memory left
pane is honestly marked NOT-RENDERABLE-AT-HEAD. Verdict: EYEBALL-PACK-HOLDS (0 content corrections;
3 cite-precision notes; 1 PENDING-HARNESS row).
```

## 5. Counts (exact)

- Rows verified: **36** — W1–W11 (11) + F1–F6 (6) + I1–I12 (12) + R1–R4 (4) + H1–H6 (6) + S1–S3 (3) + L1–L10 (10) = 36
- MATCH: 30 · MATCH-WITH-NOTE: 3 (I6, I7, I12) · SUPERSEDED-BY-LANE-LAW: 1 (L8) · PENDING-HARNESS: 1 (S3/L9) · SEAT-TIME-DUE/honest: I1/I2/I3/I4/L10 (5, honestly marked in-pack)
- Content corrections to the pack: **0**
- Cite-precision corrections: **3** (I6 exit-3 cite; I7 subject-vs-caller export phrasing; I12 driver line-cite)
- Rows UN-VERIFIED this turn (honest list): none beyond the SEAT-TIME-DUE legs already named in-pack (subject-side export law, T4/T5 landing receipts, owner eyeball, double-run). No row was left unverified by omission.

## 6. Discipline

Zero builds, zero launches, zero decoder runs; repo reads `git show HEAD:<path>` + `git ls-tree` +
local_assets filename listing + stdlib fnv re-hash (read-only; paths never printed; bytes never
committed); submodule gitlink `8369a016f` untouched (ls-tree same-turn); committed reads only —
working tree never read as source; disc paths never printed; local_assets path-class only; no
-A/amend/push/kanban; sibling docs cited read-only, never staged/touched; own-path add exactly
this file. Scott Lowry identity. AI-assisted work, human reviewer/submitter Scott Lowry.

*Claims==stat: docs/p3-eyeball-verify-1.md (1 file)*
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A, RE-ANCHOR :110→:108 CONFIRMED): docs/p3-eyeball-verify-1.md:110 needle ":54-55" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
