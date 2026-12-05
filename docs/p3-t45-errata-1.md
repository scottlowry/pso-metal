# P3-T45-ERRATA-1 — adopt-and-correct errata for the T4/T5 post-landing conviction (docs only, ZERO-BUILD, 2026-12-01)

**PARTIAL — adopt-and-correct step (NOT-ADOPTED rows below named explicitly; the second-sweep CONFIRM duty in §6 remains UN-DONE).**

**NOT-ADOPTED rows (explicit — do NOT read as adopted):**
1. **T5 determinism double-run FIRST leg** — NOT re-verifiable at this HEAD (zero-build; capture runs are seat-only). Named NO.
2. **Frames suite 24/24 · exit 37/37 · settled 25/25** — NOT re-verifiable at this HEAD (run.sh receipt-only; zero-build). Named NO.
3. **Menu 14/14 printf** — NOT met (R-c unlanded; RB_CANARY_MAX 8, menu naive 8 / call-site 7 post-E1, run.sh printf 13/13 pre-R-c). Named NO.
4. **k4 0→11/12 (T4) and terminal k4 12–14 (T5)** — NOT pinned (receipts absent; k4 intake 0). Named NO.
5. **Wake-pack rows 8-9 seat-ready** — arm-card cells SHIFT-adopted (E-10) but the rows themselves remain NO (T4/T5 unlanded). Not adopted as seat-ready.
6. **Second-sweep CONFIRM duty (§6)** — NOT DONE at this HEAD; this errata adopts the FAIL/SHIFT rows, it does not itself CONFIRM the dispatch. Remaining work: fresh re-verify at the dispatch HEAD, recorded in the dispatch receipt; absent that record, neither T4 nor T5 may dispatch.

**ADOPTED rows:** 14 FAIL + 2 SHIFT = 16 rows, all re-typed against live HEAD `7ceddd4` (§2 rows E-1 through E-10).

Purpose: adopt the post-landing recheck `docs/p3-t45-postland-1.md` (`23b251a`, the conviction) as the binding baseline for the T4/T5 family; SUPERSEDE every FAIL row with a re-typed fix re-verified against live HEAD **same-turn**; flip verdicts honestly (which rows are GO for the seat, which remain NOT-seat-ready and why); state the second-sweep CONFIRM duty; close with a per-doc SEAT-READY YES/NO table and exact counts. This doc **never re-litigates** the conviction — it supersedes its rows, it does not re-open them. The convicted docs themselves are NOT edited; one new file only.

Method: committed reads `git show HEAD:<path>` / `git ls-tree` / `git grep` / `git log --oneline` only; working tree never read as source (untracked `build/**` dirs + `scratch/` + sibling docs `docs/p3-band-census-1.md` + `docs/p3-e1-shift-1.md` never read or staged — cited read-only, never touched; unstaged `M host/gx/dl/gx_logo_driver.cpp` is a live sibling's in-flight edit — never read as source, never staged); submodule `external/pso-decomp` gitlink held, checkout untouched (`git ls-tree HEAD -- external/pso-decomp` → `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975`, verified same-turn); local_assets path-class listing + fnv pre-gate computation only (`title_synth.gvm`: 65606 B, fnv1a64 repo prime `0x100000001B3` / offset `0xCBF29CE484222325` == `0xFC1F1EB79CB71A66`, re-verified same-turn at live HEAD); no builds, no launches, no capture runs, no writes outside this doc. Identity: Scott Lowry.

**Intake HEAD re-resolved same-turn at write: `7ceddd42ce4781af8ebdec9bc1368a921389d639` (`git rev-parse HEAD`).** Write-step HEAD `7ceddd4` is the anchor for every live-HEAD value below; every re-typed row is re-verified at the commit-step HEAD before the commit lands. All cited shas `merge-base --is-ancestor` YES same-turn: `765c2b6` `73a430e` `3818bf5` `b8ff685` `08a9ab2` `23b251a` `f82e564` `acaa1ca` `c639659` `2c22284` `3f453c7` (11/11 YES). `93f0e5fa…` disclosed as waiver-LAW value, never ancestor-claimed.

**Drift disclosure (same-turn, mid-lane):** between the postland recheck (`23b251a`, HEAD `684405a`) and this write-step, the queue advanced — **a3-fix E1 LANDED at `3f453c7`** (RB_CANARY_MAX 7→8, id8=CA-A3-2; 6 menu PACK §2c paste; `host/gx/dl/gx_menu_driver.cpp` + `host/gx/dl/gx_logo_clut.h` + 3 docs — code delta in the menu/driver region, NOT the title files; title surface still 0-grep). RB_CANARY_MAX is now **8** @:57 (still NOT R-c's 12); a3-fix E2 (0.4964 band) still UNLANDED; R-c (row 3) still UNLANDED. Every absolute below is re-verified at `7ceddd4`, not at the postland HEAD.

---

## 1. Adoption of the conviction (what this errata binds)

The post-landing recheck (`23b251a`) convicted the five queued T4/T5 docs + wake-pack §9 rows 8-9 at HEAD `684405a`. Per-doc verdicts carried here unchanged:

| doc (sha @ HEAD) | postland verdict (adopted) | seat-ready (adopted) |
|---|---|---|
| `docs/p3-t4-seat-brief-1.md` @ `765c2b6` (over `2d1398b`) | 12 GO / 2 FAIL (P4 T3-unlanded; P5 R-c-unlanded); needle N8 now GO; SG-1 byte-verified + 1 line-cite SHIFT | **NO — NOT seat-ready** |
| `docs/p3-t5-seat-brief-1.md` @ `73a430e` (over `9e937b8`) | 4 GO / 3 FAIL (Q1/Q2/Q4) / 1 mixed (Q8) | **NO — NOT seat-ready** |
| `docs/p3-t45-consolidate-1.md` @ `3818bf5` | T4 §1 spot-verify: 5 PASS / 6 FAIL (k4 receipt, ls-tree, gx_dl.mk, preview.sh, GX_TITLE_ lines, banner); T5 §2 receipt ABSENT | **NO — NOT dispatchable** |
| `docs/p3-t4-arm-1.md` @ `b8ff685` | §1 rows 1-9: all rows match-as-unlanded; abort row 1 FIRES; pointer doc ABSENT | **NO — NOT dispatchable** |
| `docs/p3-t5-arm-1.md` @ `08a9ab2` | §1 rows: T4 unlanded; abort row 1 FIRES; pointer doc ABSENT | **NO — NOT dispatchable** |
| `docs/p3-wake-pack-1.md` §9 rows 8-9 (HEAD) | rows 8-9 gate textually present; arm-card cells STALE ("none — TBD") — SHIFT | Row 8: **NO** (T4 unlanded); Row 9: **NO** (T4 unlanded) |

Everything the recheck CONFIRMED (SG-1 payloads byte-for-byte at pin `8369a016f` with one line-cite SHIFT :112→:113; synth pair fnv byte-for-byte; Title_eng 0; OUTDIR :60 exit-2 + exit-3 :40 intact; driver 42; waiver `93f0e5fa`-only; dirt-state (1 unstaged sibling-in-flight M, never read); gitlink held; hg3 64/63, g9_log 256, RB_CANARY_MAX 8 all consistent-with-queue-state) is adopted as CONFIRMED and stays GO — this errata re-verifies each at live HEAD (§2 rows E-10+), never re-litigates.

---

## 2. Numbered §errata — one superseding row per FAIL/SHIFT row, re-typed against live HEAD `7ceddd4`

Each row: the convicted row → live-HEAD verified value → re-typed fix → verdict. No row is flipped to GO by fiat; every verdict is either CONFIRMED-GO (verified) or NOT-seat-ready (reason named).

### E-1 — T4 brief P4 (T2+T3 seats landed — stop-1 / B2) — FAIL adopted
- **Convicted row:** P4 expects g9_log cap **512** (T3's flip) AND hg3 truth **67** (label 68); FAIL branch: cap 256 / truth 63 = T3-unlanded marker ⇒ seat does not start.
- **Live HEAD `7ceddd4`:** `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1` → `:28 const char *g9_log[256]; int g9_log_n;` — cap **256**; `git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^\s*#'` → **63** truth; label `grep -c 'CHECK('` → **64**. No `P3-T2-SEAT-1`/`P3-T3-SEAT-1` subject in history (subject-anchored `git log --oneline | grep -E '^[0-9a-f]{7} P3-T[23]-SEAT-1 '` → 0 hits).
- **Re-typed fix:** P4 remains **FAIL — NOT seat-ready**. Corrected statement: T3 unlanded (cap 256 / truth 63 / label 64). T4 may NOT start until T3 lands (cap 512 + truth 67 + label 68). **Not an errata-fixable row** — it is a queue-state blocker; the errata supersedes the stale-baseline framing, not the queue order.
- **Verdict:** NOT-seat-ready (blocked on T3).

### E-2 — T4 brief P5 (R-c/menu state upstream — row 3) — FAIL adopted
- **Convicted row:** P5 expects `RB_CANARY_MAX 12` (R-c landed); FAIL branch: `7`/`8` ⇒ rows 2-3 unlanded ⇒ STOP.
- **Live HEAD `7ceddd4`:** `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -n 'define RB_CANARY_MAX'` → `:57 #define RB_CANARY_MAX 8` (a3-fix E1 LANDED at `3f453c7` — id8=CA-A3-2; menu naive 8 / call-site 7 post-E1, roster 1..8 per live sibling `docs/p3-canary-ladder-1.md` @ `611403f` — cited read-only). R-c (row 3) still UNLANDED (A88C5A36FCE92E31 == 0; expects 12); menu 14/14 NOT met (run.sh printf 13/13 pre-R-c per `c639659`).
- **Re-typed fix:** P5 remains **FAIL — NOT seat-ready**. Corrected statement: R-c unlanded (`RB_CANARY_MAX 8` @:57; post-E1 state, still NOT 12). T4 may NOT start until R-c lands (`12`). **Not an errata-fixable row** — queue-state blocker.
- **Verdict:** NOT-seat-ready (blocked on R-c).

### E-3 — T5 brief Q1 (T4-synth-subset landed — t5 §6 item 1 / §5 stop-2) — FAIL adopted
- **Convicted row:** Q1 expects all four Q1 greps ≥1 (binary sources + subjects + target + getenv present); FAIL branch: ANY 0 ⇒ seat does not start.
- **Live HEAD `7ceddd4`:** `git ls-tree HEAD host/gx/dl/ | grep -c title` → **0**; `git show HEAD:host/gx/preview/preview.sh | grep -c 'title-synth\|title-genuine'` → **0**; `git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'title:'` → **0**; `git show HEAD:host/gx/dl/gx_title_driver.cpp` → **file ABSENT** (`fatal: path 'host/gx/dl/gx_title_driver.cpp' does not exist in 'HEAD'`); `git grep -c 'GX_TITLE_' HEAD -- host/` → 0 hits (file-absent).
- **Re-typed fix:** Q1 remains **FAIL — NOT seat-ready**. Corrected statement: T4 unlanded; Q1 flips GO only at the T4 landing commit (all four greps ≥1). **Not an errata-fixable row** — queue-state blocker; do not substitute Q2-only evidence.
- **Verdict:** NOT-seat-ready (blocked on T4 landing).

### E-4 — T5 brief Q2 (T4 landing receipt figures — t5 §5 stop-5) — FAIL adopted
- **Convicted row:** Q2 expects `P3-T4-SYNTH-1` in history + `docs/p3-t4-synth-1.md` carrying k4 = 11 or 12 AND SG-3 wire-stream golden (fnv1a64 color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120); FAIL branch: k4 figure absent ⇒ STOP; golden absent ⇒ STOP — receipt broke the E4 two-sided promise, escalate to T4 lane, NEVER invent baseline.
- **Live HEAD `7ceddd4`:** `git log --oneline | grep -E '^[0-9a-f]{7} P3-T4-SYNTH-1 '` → **0 hits** (subject-anchored); `git show HEAD:docs/p3-t4-synth-1.md` → **fatal: path 'docs/p3-t4-synth-1.md' does not exist in 'HEAD'**. k4 intake = 0; 11/12 pinned at T4 receipt — **NOT YET**.
- **Re-typed fix:** Q2 remains **FAIL — NOT seat-ready**. Corrected statement: receipt absent; k4 = 0 (intake); SG-3 golden NOT YET pinned; terminal k4 12–14 (T5) NOT YET pinned. No baseline numbers may be invented at seat — T5 consumes the figure from the T4 receipt, same-turn grep, never from paper.
- **Verdict:** NOT-seat-ready (blocked on T4 receipt).

### E-5 — T5 brief Q4 (T2/T3 landed — row order; meter preconditions) — FAIL adopted
- **Convicted row:** Q4 expects cap 512 AND truth 67 (label 68); FAIL branch: 256/63 ⇒ rows 4-5 unlanded ⇒ STOP.
- **Live HEAD `7ceddd4`:** identical to E-1 (cap 256 @:28; truth 63; label 64; no P3-T2/T3-SEAT-1 subjects).
- **Re-typed fix:** Q4 remains **FAIL — NOT seat-ready**. Corrected statement: same queue-state blocker as T4 P4 (T3 unlanded). T5 may NOT start until T3 lands (cap 512 + truth 67). **Not an errata-fixable row**.
- **Verdict:** NOT-seat-ready (blocked on T3).

### E-6 — Consolidate T4-section NOT-landed rows (T4 spot-verify §1) — 6 FAIL rows adopted
- **Convicted rows:** k4 receipt ABSENT (expected k4 = 11 or 12 from receipt); `ls-tree HEAD -- host/gx/dl/ | grep -c title` (expected ≥2); `gx_dl.mk | grep -c 'title:'` (expected ≥1); `preview.sh | grep -c 'title-synth\|title-genuine'` (expected ≥1); `gx_title_driver.cpp | grep -c 'GX_TITLE_'` (expected ≥1); receipt banner line `SYNTHETIC title supply — NOT era art` (expected ≥1).
- **Live HEAD `7ceddd4`:** receipt absent (E-4); `ls-tree HEAD host/gx/dl/ | grep -c title` → **0**; `gx_dl.mk | grep -c 'title:'` → **0**; `preview.sh | grep -c 'title-synth\|title-genuine'` → **0**; `gx_title_driver.cpp | grep -c 'GX_TITLE_'` → file ABSENT (grep 0); banner line → **absent** (file absent).
- **Δ0 rows (adopted as SHIFT-consistent, NOT GO):** hg3 `grep -c 'CHECK('` → **64** label / **63** truth (≠ 67/68 — T3 unlanded); g9_log `:28` cap **256** (≠ 512 — T3 unlanded); driver `CHECK(` **42** (✓ — MUST-NOT); RB_CANARY_MAX **7** @:57 (≠ 12 — R-c unlanded); Title_eng `ls | grep -ci Title_eng` → **0** (✓ stop-9 synth-only); exit-3 channel `:40` present (✓).
- **Re-typed fix:** all six FAIL rows remain **NOT-seat-ready** (T4 unlanded). The Δ0 rows are SHIFT-consistent with the queue state, not GO for dispatch: the checklist's 67/68 + 512 + 12 expectations are post-T3/R-c queue-forward, not landing-state-relative; they do NOT flip to GO at this HEAD.
- **Verdict:** NOT-seat-ready (T4 not landed).

### E-7 — T4 arm card `b8ff685` §4 abort row 1 — FAIL adopted (T2/T3 unlanded)
- **Convicted row:** abort row 1 fires when §1 rows 2-5 fail (no `P3-T2-SEAT-1`/`P3-T3-SEAT-1` in history; `:28` `g9_log[256]`; hg3 truth 63).
- **Live HEAD `7ceddd4`:** subject-anchored `git log --oneline | grep -E '^[0-9a-f]{7} P3-T2-SEAT-1 |^[0-9a-f]{7} P3-T3-SEAT-1 '` → **0 hits**; `:28` reads `g9_log[256]`; hg3 truth **63** (label 64); ls-tree title **0**; gx_dl.mk `title:` **0**; preview.sh title **0**; `git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/` → 0 (file absent). Abort row 1 **FIRES**.
- **Re-typed fix:** the card stays **NOT dispatchable**; the §1 verify rows are all CONFIRMED-AS-UNLANDED, not FAIL-of-the-card — abort row 1 is the card's correct fire, not a defect. Do NOT dispatch; re-arm at T2+T3 landing.
- **Verdict:** NOT dispatchable (abort row 1 fires; T2/T3 unlanded).

### E-8 — T5 arm card `08a9ab2` §4 abort row 1 — FAIL adopted (T4 unlanded)
- **Convicted row:** abort row 1 fires when §1 rows 2-8 fail (no `P3-T4-SYNTH-1` in history; receipt absent; ls-tree title 0).
- **Live HEAD `7ceddd4`:** subject-anchored `git log --oneline | grep -E '^[0-9a-f]{7} P3-T4-SYNTH-1 '` → **0 hits**; `docs/p3-t4-synth-1.md` ABSENT; ls-tree title **0**; preview.sh `title-synth|title-genuine` **0**; gx_dl.mk `title:` **0**; `gx_title_driver.cpp` ABSENT. Abort row 1 **FIRES**.
- **Re-typed fix:** the card stays **NOT dispatchable**; re-arm at T4 landing.
- **Verdict:** NOT dispatchable (abort row 1 fires; T4 unlanded).

### E-9 — Absent pointer doc `docs/p3-t45-post-land-recheck-1.md` (both arm cards' EXPLICIT pointer) — FAIL adopted
- **Convicted row:** both arm cards require the m3u lane's `docs/p3-t45-post-land-recheck-1.md` verdict READY-AT-LANDING (or its errata folded into the landing receipt) **BEFORE dispatch**.
- **Live HEAD `7ceddd4`:** `git show HEAD:docs/p3-t45-post-land-recheck-1.md` → **fatal: path 'docs/p3-t45-post-land-recheck-1.md' does not exist in 'HEAD'**.
- **Re-typed fix:** the EXPLICIT pointer is **NOT satisfied** at this HEAD — dispatch gate is NOT met by any document currently in the tree. This errata is **NOT** that pointer doc and never substitutes for it (m3u lane's in-flight sibling — cited read-only, never touched, never committed here). Dispatch must wait for the m3u lane's pointer doc or the integrator's explicit fold-in-receipt.
- **Verdict:** dispatch gate NOT satisfied (pointer doc absent).

### E-10 — Wake-pack rows 8-9 stale arm-card cells — SHIFT adopted (2 rows)
- **Convicted rows:** wake-pack §9.2 rows 8-9 cite arm card `"none — TBD (no arm-card doc)"` — STALE.
- **Live HEAD `7ceddd4`:** arm cards LANDED and committed: T4 arm card `docs/p3-t4-arm-1.md` @ `b8ff685` (`git log --oneline -1 -- docs/p3-t4-arm-1.md` → `b8ff685 P3-T4-ARM-1 …`); T5 arm card `docs/p3-t5-arm-1.md` @ `08a9ab2` (`git log --oneline -1 -- docs/p3-t5-arm-1.md` → `08a9ab2 P3-T5-ARM-1 …`).
- **Re-typed fix:** row 8 arm-card cell corrected to `docs/p3-t4-arm-1.md` @ `b8ff685` (re-resolve-at-wake); row 9 arm-card cell corrected to `docs/p3-t5-arm-1.md` @ `08a9ab2` (re-resolve-at-wake). The rows' own gate text is NOT superseded: row 8 gate (SG-1 byte-for-byte ✓ / pair fnv ✓ / Title_eng 0 ✓ / k4 0→11/12 at receipt — **NOT YET**); row 9 gate (determinism double-run FIRST — **seat-only, NOT YET** / wire-stream gate greps Q2 receipt same-turn — **NOT YET** / OUTDIR hard stop ✓ / waiver `93f0e5fa`-only ✓).
- **Verdict:** SHIFT-adopted (cells corrected); rows 8-9 remain **NOT seat-ready** (T4/T5 unlanded).

### E-11 — SG-1 line-cite SHIFT (ps2 §1.1 `[10]` tip :112 vs live :113) — CONFIRMED-GO with 1 SHIFT
- **Convicted row:** ps2 §1.1 table cites `[10]` tip `:112`; live pin `8369a016f` `:113` (+1; bytes VERBATIM at :113; 21 entries `:57-77`, closing `:78`; lobby_record_table record-10 `(193.0f,338.0f)` @:163; filename table `:203-205`; background tiles `:36-45`; `title_texture_entries[21]` `:56-78` incl `f256_ad` @:57; `title_sprite_frames[46]` `:102-149` incl `[10]` @:113; lobby_record_table `:152-199`).
- **Re-typed fix:** the T4 brief's P9 instruction ("payloads match ps2 §1.1 table byte-for-byte") is **satisfiable at seat**; the :112 cite is stale-by-one — seat re-extracts per ps2 §1.1 tip ranges, needle-not-line.
- **Verdict:** CONFIRMED-GO (with the named line-cite SHIFT, not a FAIL).

### E-12 — Dirt-state re-read + waiver re-read (both CONFIRMED at live HEAD)
- **Convicted rows:** dirty-state expectation (13 M seat-5 era) and waiver header `d4382fcd` (pre-v8) — stale baseline rows, re-read as sibling-in-flight M (never read as source) + `93f0e5fa`.
- **Live HEAD `7ceddd4`:** `git status --porcelain | grep -c '^ M'` → **1** — `M host/gx/dl/gx_logo_driver.cpp` (unstaged; a live sibling's in-flight edit — NEVER read as source, NEVER staged; my own file `docs/p3-t45-errata-1.md` is untracked, not committed yet). Untracked: 5 `build/` dirs + `scratch/` + sibling docs `docs/p3-band-census-1.md` + `docs/p3-e1-shift-1.md` + own doc. `git show HEAD:host/bringup/waiver-header.sha256` → **`93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`** (post-v8 one-disclosed-commit state; `d4382fcd…` superseded by f82e564).
- **Verdict:** CONFIRMED-GO (dirt-errata `acaa1ca`/`765c2b6`/`73a430e` stands; waiver `93f0e5fa`-only, any other sha ⇒ STOP+escalate).

### E-13 — Synth pair fnv pre-gate + Title_eng 0 (both CONFIRMED at live HEAD)
- **Convicted rows:** pair `title_synth.gvm` + `title_synth.slices.json` (2); fnv pre-gate `0xFC1F1EB79CB71A66` (65606 B); Title_eng 0 (stop-9 synth-subset-only).
- **Live HEAD `7ceddd4`:** `ls host/bringup/local_assets | grep -c title_synth` → **2**; fnv1a64 (repo prime `0x100000001B3`, offset `0xCBF29CE484222325` — NOT std FNV-1a) of `title_synth.gvm` → **size 65606 B, fnv == `0xFC1F1EB79CB71A66`** (re-computed same-turn); `ls host/bringup/local_assets | grep -ci Title_eng` → **0**; `git ls-files | grep -ciE '\.png$|\.ppm$|capture'` → **0**; `git status --porcelain | grep -cE '^\?\? .*(\.png|\.ppm)'` → **0** (only build/ scratch untracked).
- **Verdict:** CONFIRMED-GO (stop-9 holds; synth-subset is the only tonight-legal T4 shape).

### E-14 — T4 brief P1/P2/P3/P6/P7/P8/P9/P10/P11/P12/P13/P14 — CONFIRMED-GO at live HEAD
- **P1 (v8 landed):** `git show HEAD:host/input/include/pso_input.h | sed -n '69,70p'` → both lines `ControllerInputContext *pad` (v8 LANDED) — GO.
- **P2 (v9 landed, probe GREEN):** `git show HEAD:host/gx/vi_branch.mk | grep -n 'DECOMP_SHA :='` → `:25 DECOMP_SHA  := 8369a016f`; v11 batch `f82e564` landed (REPIN-V11-SEAT; probe v4 GREEN per STATUS.md + receipt `c639659`) — GO.
- **P3 (waiver landed-state):** `93f0e5fa…` (E-12) — GO.
- **P6 (preview.sh first-lander zone):** `:54` case alternation `window|dl|menu|logo|logo-genuine|frames-genuine` (no `title-*` — brand-knob NOT first-lander yet); `:55` usage echo; `:6` comment usage — GO.
- **P7 (T6a state):** `:33 menu: $(BIN)/gx_menu` (count==1) + `:104` link row (count==1) intact — T6a unlanded, re-grep-at-seat duty stands — GO.
- **P8 (era-pin HELD):** `git ls-tree HEAD -- external/pso-decomp` → `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` — GO.
- **P10 (k4 zero at intake):** ls-tree title 0 / gx_dl.mk `title:` 0 / preview.sh title 0 — GO.
- **P11 (supply pair):** 2 + fnv (E-13) — GO.
- **P12 (era-art gate):** Title_eng 0 (E-13) — GO.
- **P13 (driver/menu/frames baseline):** driver `CHECK(` **42** — GO (MUST-NOT); menu 14/14 printf NOT met (R-c unlanded; post-E1 `RB_CANARY_MAX 8`, menu naive 8 / call-site 7, roster 1..8 per `docs/p3-canary-ladder-1.md` @ `611403f`; run.sh printf 13/13 pre-R-c per `c639659`) — SHIFT-consistent, not GO; frames suite 24/24·37/37·25/25 NOT-RECHECKED — seat-only (see §3).
- **P14 (needle inventory):** `:33` count==1; `:104` count==1; `:54` per-line count==1 (3 hits across file: :6 comment / :54 case / :55 echo); `:6`/`:55` present — GO.
- **Verdict:** P1/P2/P3/P6/P7/P8/P9/P10/P11/P12/P14 CONFIRMED-GO (11 rows, incl P9 SG-1 byte-for-byte with the one named line-cite SHIFT); P13 GO on driver 42 only — menu/frames NOT met (blocked on R-c; seat-only respectively).

### E-15 — T5 brief Q3/Q5/Q6/Q7 — CONFIRMED-GO at live HEAD
- **Q3 (v8+v9, probe green):** waiver `93f0e5fa…` (E-12) — GO.
- **Q5 (supply pre-launch gate):** pair 2 + fnv `0xFC1F1EB79CB71A66` (E-13) — GO.
- **Q6 (era-art gate):** Title_eng 0 (E-13) — GO.
- **Q7 (landed shared laws):** `preview.sh | grep -n 'never committable'` → `:60` present; `grep -n 'subject unavailable'` → `:40` present — GO.
- **Verdict:** Q3/Q5/Q6/Q7 CONFIRMED-GO (4 rows).

### E-16 — T5 brief Q8 — MIXED (adopted)
- Driver 42 — GO (verified).
- Menu 14/14 printf — **NOT met** (R-c unlanded; post-E1 `RB_CANARY_MAX 8`, menu naive 8 / call-site 7, roster 1..8 per `docs/p3-canary-ladder-1.md` @ `611403f`; run.sh printf 13/13 pre-R-c per `c639659`; file-grep naive 8 ≠ meter) — SHIFT-consistent, not GO.
- Frames suite 24/24·37/37·25/25 — **NOT-RECHECKED** (zero-build; run.sh receipt-only) — seat-only, NO.
- k4 intake == Q2 receipt figure — **NOT YET** (receipt absent, E-4).
- **Verdict:** MIXED — driver GO; menu/frames/k4 NOT met (blocked on R-c / seat-only / T4 receipt).

### E-17 — Wake-pack rows 8-9 gate-text residuals (both NO)
- Row 8 gate: SG-1 ✓ (E-11) / pair fnv ✓ (E-13) / Title_eng 0 ✓ (E-13) / k4 0→11/12 at receipt — **NOT YET** (E-4). **NO — NOT seat-ready.**
- Row 9 gate: determinism double-run FIRST — **seat-only, NOT-RECHECKED** (zero-build); wire-stream gate greps Q2 receipt same-turn — **NOT YET** (E-4); OUTDIR hard stop ✓ (E-15); waiver `93f0e5fa`-only ✓ (E-12). **NO — NOT seat-ready.**
- Row 10 (owner eyeball) is post-rows-1–9 and carries no seat dispatch.
- **Verdict:** rows 8-9 NOT seat-ready (T4/T5 unlanded; determinism double-run and frames meters are seat-only — named NO).

---

## 3. Verdict flips — what is now GO, what remains NOT-seat-ready

**GO at live HEAD `7ceddd4` (verified same-turn):**
- T4 brief P1, P2, P3, P6, P7, P8, P9, P10, P11, P12, P14 (11 rows) + P13 driver 42 leg (MUST-NOT).
- T5 brief Q3, Q5, Q6, Q7 (4 rows) + Q8 driver 42 leg.
- Consolidate §1 PASS rows (driver 42 ✓; Title_eng 0 ✓; exit-3 :40 ✓; hg3 64/63 and g9_log 256 and RB_CANARY_MAX 8 SHIFT-consistent-with-queue-state, NOT GO for dispatch); era-color §2 witness row 9 `(222,222,222,255)` CONFIRMED (postland, adopted).
- SG-1 byte-for-byte payloads at pin (E-11) with the one named line-cite SHIFT.
- dirt-state (1 unstaged sibling-in-flight M — never read as source; own file untracked) / waiver `93f0e5fa`-only / gitlink `8369a016f` HELD / pair 2 + fnv `0xFC1F1EB79CB71A66` / Title_eng 0 / OUTDIR :60 exit-2 + exit-3 :40 / driver 42 / gitlink held — all CONFIRMED (E-12/E-13/E-15).

**NOT-seat-ready at live HEAD `7ceddd4` (adopted FAIL rows — reason named):**
- T4 brief P4 — T3 unlanded (cap 256 / truth 63 / label 64).
- T4 brief P5 — R-c unlanded (RB_CANARY_MAX 8 @:57).
- T5 brief Q1 — T4 unlanded (all four greps 0 / file absent).
- T5 brief Q2 — T4 receipt absent (k4 0→11/12 NOT YET; SG-3 golden NOT YET).
- T5 brief Q4 — T3 unlanded (same as P4).
- Consolidate §1 T4 NOT-landed rows — k4 receipt / ls-tree title 0 / gx_dl.mk `title:` 0 / preview.sh title 0 / GX_TITLE_ lines 0 / banner absent — all NOT landed (T4).
- Arm cards abort row 1 — T4 arm (T2/T3 unlanded), T5 arm (T4 unlanded) — both FIRE.
- Absent pointer doc `docs/p3-t45-post-land-recheck-1.md` — dispatch gate NOT satisfied (m3u lane, in flight).
- Wake-pack rows 8-9 — arm-card cells SHIFT-adopted (E-10); rows remain NO (T4/T5 unlanded).

**Seat-only, NOT-RECHECKED (zero-build law — named NO, not paper):**
- **T5 determinism double-run FIRST leg** — run LEG 1 twice, byte-identical; any nondeterminism = harness defect, STOP. Zero-build law forbids the capture run at this recheck; **NO — NOT re-verifiable at this HEAD**; must run at seat, never from paper.
- **Frames suite 24/24 · exit 37/37 · settled 25/25** — run.sh receipt-only figures (`c639659` receipt carries EXIT=0 15 = 14 legs + 1 dup; no frames suite figure printed there); **NO — NOT re-verifiable at this HEAD**; must run at seat.
- **Menu 14/14 printf** — R-c unlanded (13/13 pre-R-c); **NO** — blocked on R-c.
- **k4 0→11/12 (T4) / terminal k4 12–14 (T5)** — receipt absent; **NO** — pinned at the T4/T5 landing receipts, never from paper.

---

## 4. Per-doc SEAT-READY summary table (live HEAD `7ceddd4`)

| doc (sha @ HEAD) | verdict | seat-ready |
|---|---|---|
| `docs/p3-t4-seat-brief-1.md` @ `765c2b6` (over `2d1398b`) | 10 GO + P13-driver GO; P4/P5 FAIL; P13 menu/frames NOT met | **NO — NOT seat-ready** (P4 T3-unlanded, P5 R-c-unlanded) |
| `docs/p3-t5-seat-brief-1.md` @ `73a430e` (over `9e937b8`) | Q3/Q5/Q6/Q7 GO; Q8 driver GO; Q1/Q2/Q4 FAIL; double-run + frames + menu NO | **NO — NOT seat-ready** (Q1/Q2/Q4; seat-only legs NO) |
| `docs/p3-t45-consolidate-1.md` @ `3818bf5` | §1: 5 PASS / 6 FAIL; §2: receipt ABSENT (FAIL); era-color §2 row 9 ✓ | **NO — NOT dispatchable** (T4 not landed) |
| `docs/p3-t4-arm-1.md` @ `b8ff685` | §1 rows all match-as-unlanded; abort row 1 FIRES; pointer doc ABSENT | **NO — NOT dispatchable** (abort row 1 + pointer doc absent) |
| `docs/p3-t5-arm-1.md` @ `08a9ab2` | §1 rows match-as-unlanded; abort row 1 FIRES; pointer doc ABSENT | **NO — NOT dispatchable** (abort row 1 + pointer doc absent) |
| `docs/p3-wake-pack-1.md` §9 rows 8-9 (HEAD) | cells SHIFT-adopted (E-10); gate text residuals NOT YET | **NO — NOT seat-ready** (T4/T5 unlanded) |

## 5. Exact counts

- **FAIL rows adopted:** 14 — T4 brief P4, P5 (2); T5 brief Q1, Q2, Q4 (3); consolidate §1 T4 NOT-landed rows (k4 receipt, ls-tree title, gx_dl.mk `title:`, preview.sh title, GX_TITLE_ lines, banner — 6); arm-card abort-row-1 fires (T4 arm, T5 arm — 2); absent pointer doc (1).
- **SHIFT rows adopted:** 2 — wake-pack rows 8-9 stale arm-card cells (E-10).
- **Re-typed against live HEAD:** 16 (14 FAIL + 2 SHIFT), each with a verified live-HEAD value and a re-typed fix.
- **Still-blocked:** 16 — all 14 FAIL rows remain blocked (T3 unlanded ×2: P4, Q4; R-c unlanded ×1: P5; T4 unlanded ×4: Q1, Q2, consolidate 6-row block + both arm-card abort row 1s — named individually: T4 arm abort 1, T5 arm abort 1, pointer doc); the 2 SHIFT rows are corrected cells but rows 8-9 remain NOT seat-ready (T4/T5 unlanded).
- **GO rows (verified, unchanged):** T4 P1/P2/P3/P6/P7/P8/P9/P10/P11/P12/P14 (11) + P13-driver leg; T5 Q3/Q5/Q6/Q7 (4) + Q8-driver leg; SG-1 payloads (1); dirt-state/waiver/gitlink/pair/fnv/Title_eng/OUTDIR/exit-3/driver (adopted, re-verified).
- **Seat-only, named NO:** determinism double-run FIRST leg (T5); frames suite 24/24·37/37·25/25; menu 14/14 printf (blocked on R-c); k4 11/12 (T4) / terminal k4 12–14 (T5).

---

## 6. Second-sweep CONFIRM duty (binding)

This errata **adopts and supersedes** the post-landing recheck's FAIL verdicts — it does **not** seat anything, does **not** substitute for the m3u lane's pointer doc `docs/p3-t45-post-land-recheck-1.md` (absent at this HEAD; if it lands, its READY-AT-LANDING verdict or errata fold is the binding gate), and does **not** flip any row to GO. Before **any** T4 or T5 dispatch, a **second-sweep CONFIRM** must run: a fresh re-verify at the dispatch HEAD (same committed-reads method — `git show`/`ls-tree`/`log --oneline` subject-anchored) of (a) every GO row in §3, (b) every still-blocked row in §2/§3 (E-1 through E-9), (c) the arm-card abort rows and the pointer-doc presence, and (d) the wake-pack rows 8-9 cells (re-resolve arm-card shas via `git log --oneline -1 -- <path>` at dispatch HEAD). The second-sweep CONFIRM is recorded in the dispatch receipt; **absent that record, neither T4 nor T5 may dispatch** — no exception, no fiat flip. This errata's own landing is itself a record of the adopt-and-correct step only.

---

## 7. Non-goals / NOT-YET rows (carried, not resolved here)

- k4 0→11/12 (T4) — NOT YET (receipt absent; pinned at T4 landing receipt).
- Terminal k4 12–14 (T5) — NOT YET (receipt absent; pinned at T5 landing receipt).
- Determinism double-run FIRST leg — NOT YET (seat-only, zero-build).
- Frames suite 24/24·37/37·25/25 — NOT YET (run.sh receipt-only; zero-build).
- hg3 67/68 + g9_log 512 + RB_CANARY_MAX 12 + menu 14/14 — NOT YET (T3/R-c unlanded; queue-expected).
- `docs/p3-t45-post-land-recheck-1.md` (m3u lane) — ABSENT at HEAD; this errata is not that doc.
- Era-color §2 witness row 9 (222,222,222,255) — adopted CONFIRMED from the postland recheck; not re-derived here (postland method, adopted).

*Claims==stat: docs/p3-t45-errata-1.md (1 file)*
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t45-errata-1.md:126 needle "— brand-knob NOT first-lander yet)" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
