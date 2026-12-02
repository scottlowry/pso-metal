# P3-BKT6A-ARM-1 — pre-inked BK + T6a seat arm cards (the two cardless back-half rungs; ZERO-BUILD; trigger only — briefs are authority)

**Write-step HEAD:** `30bb230` (re-resolved same-turn at write; commit-step re-resolved same-turn at commit). ZERO-BUILD — no make/ninja/run.sh/preview/binary, no `build/` writes; committed reads `git show HEAD:` / `git grep HEAD` / `git ls-tree HEAD` only; working tree never read as source; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched; sibling docs cited read-only, never staged or touched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity.

**Supersedes:** `docs/p3-bk-arm-1.md` (`521b458` + `8d96e57` disclosure — pre-hunkretype, stale) and `docs/p3-t6a-arm-1.md` (`877ce8e` — pre-hunkretype, stale) — refreshed at `30bb230` with every line-number cite re-anchored against live HEAD via `git show HEAD:<path>`; hunkretype `1cc22a8` LANDED and supersedes the typed old-sides.

**Purpose:** card the back-half rungs so no seat ever types from a bare presheet — BK and T6a carry FULL cards (VERIFY-NOW block + CONDITIONAL predecessor branches + paste-ready GOAL paragraph citing owning sheets by path + abort rows incl hard-halt + minute-gates); every other queued rung gets a one-line carded/uncarded status row (§0).

**Rung status (all queued rungs, one line each — verified same-turn at `30bb230`):**

- **T2** — CARDED: `docs/p3-t2-arm-1.md` (`25ed29d`, stale by E2/R-c-era values; wake-cards §2 `b4f8aed` supersedes its verify block; rc-t2-arm-refresh `4464d77` historical). Trigger: R-c landing.
- **T3** — CARDED: `docs/p3-t3-arm-1.md` (`c84a08b` refreshed at `4826366`→`112a2f2` band; supersedes stale `2e7eae8`). Trigger: T2 landing.
- **BK** — **UNCARDED at this HEAD** (existing card stale pre-hunkretype): FULL card in §1 below. Trigger: T3 landing.
- **T6a** — **UNCARDED at this HEAD** (existing card stale pre-hunkretype): FULL card in §2 below. Trigger: BK landing.
- **T4-synth** — CARDED: `docs/p3-t4synth-arm-1.md` (`69857c5`, at `73e3e83`). Trigger: post-T6a (row 8).
- **T4-bytes** — CARDED: `docs/p3-t4-arm-1.md` (`b8ff685`, at `4cdf20b`). Trigger: T2+T3 landed (rows 4→5→8) — hard-gated on owner bytes (Title_eng.prs/.gvm); NOT tonight.
- **T5** — CARDED: `docs/p3-t5-arm-1.md` (`08a9ab2`, at `b8ff685`). Trigger: T4 landing (row 9).
- **R-c-prime** — CARDED: `docs/p3-rcprime-card-1.md` (`f636785`, pre-inked R-c' reseat card; trigger RD-MULTIBIND-1 landing — trio payload UNCOMMITTED, `^P3-RD-MULTIBIND-1` anchored subject grep EMPTY at `30bb230`). rc-arm `10ee3ac` + rc-t2-arm-refresh `4464d77` = historical R-c-era cards.

**Errata E-1 (dirt):** 0-M baseline (dirt-errata `f82e564`); live at write = **3 M sibling-owned seat-lane payload** (`host/gx/dl/gx_menu_dl.h`, `host/gx/dl/gx_menu_driver.cpp`, `host/gx/preview/preview.sh` — R-c' reseat in-flight, never read/staged/touched by this lane) + untracked `build/` ×5 + `scratch/` (shape only — never chase ghost dirt).

**Errata E-2 (0.4964 fingerprint):** the typed `0.4964` >=1 expectation is STALE-RETYPED per `4a4efc3` §1 + `1cc22a8` §3.1 — substitute gates (a)-(d) (block present / 0.4821 teeth-loss / E2 msg `grep -oE` 2+2 / owner-verified-midpoint present). STOP-branch must NOT fire on `0.4964` (live 0).

**Errata E-3 (int k needle cites):** `:1187/:1220/:1422` (stale) → live `:1194/:1227/:1429` (+7 post-E2; `int k = 8 + seq_tiles[i][4];` count==1 each). Needle-not-line governs; seat re-grep duty (stop-8) at typing HEAD.

---

## §1. BK full card (SEAT 6; trigger = T3 landing)

**Role:** Build seat holder — 1 event / cap 2, HARD CAP 40 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per `docs/p3-bk-consolidate-1.md` (`cca138c`); intake GO `2897ed4`; sheet `f3fc36a` + ADDENDUM `5825c2b`. Owning briefs/sheets by path (never duplicate hunks): `docs/p3-bk-seat-brief-1.md` (`6e2c02d`) · `docs/p3-bk-consolidate-1.md` (`cca138c`) · `docs/p3-brandknob-intake-1.md` (`2897ed4`) · `docs/p3-brand-knob-1.md` (`f3fc36a` + `5825c2b`) · `docs/p3-bkt6a-hunkretype-1.md` (`1cc22a8` — 20 driver spans +7 re-typed at seat, BK-TYPES-NOT-CLEAN) · `docs/p3-wake-cards-45-1.md` (`b4f8aed` §3).

### 1a. VERIFY-NOW block (paste at wake — expect T3 landed; every row must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # <L> — record in wake receipt
git log --format=%s | grep -m1 -E '^P3-T3-SEAT-1 '                         # expect >=1 (P3-T3-SEAT-1 grammar, t3 brief §8 skeleton); 0 => §4 row 1
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect cap 512 (T3's flip); 256 => T3-unlanded => §4 row 1
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # expect 67 truth (label 68); 63 => T3-unlanded => §4 row 1
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('               # expect 68 label
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'                  # expect #define RB_CANARY_MAX 12 (R-c landed); 8 => R-c unlanded; 7 => a3-fix unlanded => §4 row 1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'midpoint (TI 0.2763'   # expect 1 (gate a — SUPERSEDES bk-arm row-6 0.4964>=1; 0.4964 MUST-NOT-FIRE)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4821'              # expect 1 (gate b)
git log -1 --format=%B aad13b8 | grep -oE '0\.2625|0\.6851' | sort | uniq -c   # expect 2 each (gate c; grep -oE not -c — S4 rotten-row fix)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'owner-verified board tile-pair midpoint'   # expect 1 (gate d)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c '0.4964'              # expect 0 — MUST-NOT-FIRE (4a4efc3 §1; do NOT STOP-branch on it)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'    # expect >=1 (chrome-page CHECK = menu 14-era); 0 => R-c unlanded => §4 row 1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('               # expect 42 UNMOVED (stop-7); ≠42 => witness-stack break => §4 row 3
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF 'int k = 8 + seq_tiles[i][4];'   # expect 3 (H2 :1194 / H3 :1227 / :1429 S2-internal — never edit :1429; +7 post-E2 per bkt6a-hunkretype §1 rows 9-11)
git show HEAD:host/gx/preview/preview.sh | grep -c 'GX_LOGO_BRAND'          # expect 0 pre-land (row 6 unlanded); >=1 => BK already landed => §4 row 1b
git show HEAD:host/gx/preview/preview.sh | sed -n '54,55p'                  # expect first-lander alternation window|dl|menu|logo|logo-genuine|frames-genuine (no title-*); needle-quote governs, not line numbers
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'   # expect 4 (trio byte-exact :161-163)
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                # expect 93f0e5fa (v8 landed; d4382fcd => STOP — v8 unlanded)
git ls-tree HEAD external/pso-decomp                                       # expect 8369a016f… (MUST-NOT move)
git status --porcelain | grep -c '^ M'                                     # baseline 0 M; live = 3 M sibling-owned seat-lane payload (Errata E-1; disclose, never stage)
```

**Gate rows (wake-pack row 6 — post-landing battery; seat HEAD; truth = run.sh printf, never file grep — ledger §0 law):** fixture/genuine **13/13 · 13/13** · frames **24/24** · frames+exit **37/37** (non-sega: 37/37 + 7 SKIPPED lines) · settled **25/25 ALL brands** (sega/st/adx) · driver CHECK **42 UNMOVED** · menu **19/19** post-R-c' (13/13 pre-R-c-era = ERRATA — ledger §0 governs; wake §3a `:118` "14/14" pre-R-c-era arithmetic is ERRATA) · hg3 **68/67** · run.sh rc=0 + 14 legs (printed 15) · §6 pins byte-exact · gitlink `8369a016f` · waiver `93f0e5fa` only (`d4382fcd` ⇒ STOP).

### 1b. CONDITIONAL branches (keyed to predecessor state)

### 1b-i — T3 landed (anchored subject grep == >=1 AND g9_log cap 512 AND hg3 67 truth / 68 label AND RB_CANARY_MAX 12 AND fingerprint (a)-(d) PASS AND A88C5A36 >=1 AND driver 42)
→ Dispatch BK GOAL (§1c) verbatim. T3 landed means T2 also landed (chain order row 4 → 5 → 6). Needle-not-line re-grep duty (stop-8): a3-fix E2 comment-only diff at `gx_logo_driver.cpp:919` ⇒ every H2–H7 needle is BELOW :919 — re-grep every intake-§1 needle string verbatim at typing HEAD, use printed lines; strings stay unique. Dispatch does NOT run the §7 capture recipe (owner/eyeball loop); st/adx fnvs `0xD3018C25BA766BD6` / `0x00AA24B290CB3926` are capture-confirmation, NOT gates.

### 1b-ii — T3 stopped / unlanded (anchored subject grep == 0 OR g9_log 256 OR hg3 ≠ 68/67 OR RB_CANARY_MAX ≠ 12)
→ BK stays PARKED. Do NOT dispatch. Route per consolidate §1 branch B (no PUSH; re-dispatch per wake-pack header grammar). Check which upstream row is actually missing — rows 1–5 hard-order law (v8+v9+v10 batch → R-c → T2 → T3 → BK); P2 FAIL (batch unlanded) ⇒ queue STOP, wait for rows 1–4. Re-arm this card at T3 landing. Never retype BK blind from era-peek.

### 1b-iii — Both moved the gitlink (repo pin `git ls-tree HEAD external/pso-decomp` != 8369a016f AND/OR submodule checkout `git submodule status` != detached 8369a016f)
→ STOP-census, never dispatch. Pin is HELD for #432 land-or-die — do NOT bump. Escalate to Scott with the full datum (HEAD <L>, pin values, both branches). Era-pin move at seat = STOP. Do not touch the submodule checkout.

### 1c. Dispatch GOAL (paste-ready — dispatches BK; brief = authority; cite, never duplicate hunks)

`Execute docs/p3-bk-seat-brief-1.md (6e2c02d) VERBATIM at landing HEAD — brief = authority; SEAT 6, 1 event / cap 2, HARD CAP 40 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-bk-consolidate-1.md (cca138c); intake GO 2897ed4; sheet f3fc36a+5825c2b; 0.4964 MUST-NOT-FIRE — 4-gate fingerprint set (a)-(d) per docs/p3-rc-hunkretype-1.md (4a4efc3); bkt6a-hunkretype 1cc22a8 — 20 driver spans +7 (all re-typed at seat, not at ink; BK-TYPES-NOT-CLEAN — neither stop-grade); T3-first ordering (rows 1-5); stop-8 :919 re-grep duty (every intake-§1 needle re-grepped verbatim at typing HEAD, needle-not-line); no §7 capture recipe at seat.`

**Pre-typed correction rows (linkguard/bkt6a-hunkretype — cite-only, never re-typed here):** 0.4964 RETYPED → gates (a)-(d) (4a4efc3 §1 + 1cc22a8 §3.1) · 20 driver spans +7 post-E2 (H2 :1194 / H3 :1227 / S2-internal :1429 / S1 :1330-1388 / S2 :1425-1496 / S3 :1499-1544 / U1 :1546-1587 / U2 :1589-1612 / U3 :1614-1635 / restore :1611-1612 / H6 :1718 / H7 :1769 / H7 printf :1771-1773 / H4 :1319-1320 / H4 :1326 / H4 :1703-1704 / H4 :1710 / L7-P4 :989 / H2 :1208 / H4 :1326 — all +7 post-E2) · int k needle set :1194/:1227/:1429 (never-edit :1429) · RB_CANARY_MAX 12 post-R-c (8 live; 7 stale baseline) · menu 19/19 post-R-c' (13/13 pre-R-c-era = ERRATA).

### 1d. Abort rows (any mismatch => do NOT dispatch)

1. **T3 unlanded/stopped** (§1a rows 2-5 fail: anchored subject grep == 0 / g9_log 256 / hg3 ≠ 68/67 / RB_CANARY_MAX ≠ 12) ⇒ BK stays PARKED; route per consolidate §1 branch B; re-arm this card at T3 landing.
2. **BK already landed** (§1a `GX_LOGO_BRAND` >= 1) ⇒ STOP-escalate, never double-dispatch.
3. **a3-fix E2 receipt deviation > 0.005** (actuals vs TI 0.2625 / CANARY 0.6851 — live E2 msg: 0.2625 ×2 / 0.6851 ×2, deviation 0.000) ⇒ NO DISPATCH: escalate per `5913b8b` §1 branch B — never seat atop a deviated baseline.
4. **Driver CHECK ≠ 42** (stop-7 witness-stack break) ⇒ STOP-with-datum to ledger, never type around; also `0.4964` == 0 is expected (gates (a)-(d), not 0.4964) — NOT a stop.
5. **Moved undeclared pin** (trio sha/size, L9 fnv, supply golden, gitlink, waiver differ from §1 values without explicit declaration in the T3 landing msg) ⇒ STOP-census per `dd560ff` §2/§4 stop-12: escalate to Scott, never retype/absorb.
6. **T4-first preview.sh branch** (`title-synth|title-genuine` in :54-55) ⇒ re-anchor by needle quote, splice BRAND validation after the LIVE case line (t45 §1 / t45b stop-5); neither grammar => third-party edit => STOP.
7. **T3 landed with BK already flipped / double-dispatch** (`GX_LOGO_BRAND` >= 1 at wake — row 2 above) ⇒ STOP-census; never paper over.
8. **HARD-HALT — consecutive stops**: two consecutive wake-verify attempts fail (e.g. row-level stop at T3 landing AND at the re-check before dispatch) ⇒ chain hard-halts — NO further T2/T3/BK/T6a dispatches; escalate to Scott with the full datum (HEAD <L>, rows failed, predecessor state); do NOT retry the chain blind.

### 1e. Minute-gates

| Gate | Wall-clock | Action |
|---|---|---|
| Verify-block paste | 0:00–0:05 | Every row green or STOP — no dispatch on partial green |
| GOAL dispatch | ~0:05 | Paste §1c GOAL line verbatim (≤5 min from wake) |
| Battery checkpoint | ~0:25 | fixture/genuine 13/13 · 13/13 in progress (not necessarily green); if the seat has not entered the battery by 25 min, or hg3 has not moved past 64/63 by 25 min, escalate to PARTIAL with NOT-seat-ready rows named |
| HARD CAP | 0:40 | Commit PARTIAL with explicit NOT-seat-ready rows — never force-land; never exceed the seat wall-clock |

### 1f. Prior state (verified same-turn at write-HEAD `30bb230`)

- HEAD `30bb230` (P3-REPIN-STATUS-1); REPIN-V11-SEAT `f82e564` ancestor YES (waiver `93f0e5fa…` in tree).
- **T3 UNLANDED**: `^P3-T3-SEAT-1` anchored grep EMPTY; g9_log cap **256** (`g9_log[256]` == 1 @`:28`, `g9_log[512]` == 0); hg3 **64 label / 63 truth** (`CHECK(` == 64, `#define` at `:28`).
- **R-c UNLANDED**: `RB_CANARY_MAX 8` @`:57` (E1 landed; 12 is the post-R-c DERIVED value); menu CHECK file-grep == **8** (naive; call-site 7 — E1 landed, R-c unlanded); spawn_canary == **9** (1 sig + 8 calls, ids 1–8); `A88C5A36FCE92E31` == **0**; menu 13/13 legs (pre-R-c era; post-R-c' truth 19/19).
- **a3-fix E1+E2 LANDED**: driver 42/41 UNMOVED (E2 comment-only insert :919, 1780→1787); fingerprint (a)-(d) PASS (midpt 1 / 0.4821 1 / E2 msg 0.2625×2 + 0.6851×2 / owner-verified-midpoint 1); `0.4964` == 0 (stale — MUST-NOT-FIRE); driver CHECK 42/41.
- **int k == 3** @`:1194/:1227/:1429` (+7 post-E2); `GX_LOGO_BRAND` == **0**; preview.sh `:54-55` first-lander alternation (no title-*) — `case "$SUBJECT" in window|dl|menu|logo|logo-genuine|frames-genuine)` == 1.
- trio doc rows `:161-163` byte-exact (grep 4); waiver `93f0e5fa`; gitlink `8369a016f…`; 0 M baseline; live = 3 M sibling-owned seat-lane payload + untracked build/ ×5 + scratch/ (6 `??`).
- T3 needles: `chs2` gen needle count==1 @`:61` (T2 H1a); S8 comment needle (E-1 re-typed 16-dash) count==1 @`:122` (T2 H1b); mk `:588` needle count==1; hg3 seam `:44`/`:182`/`:185`/`:186` needles (T3-owns, T2-unlanded so count==1 verified live); PRE-TYPED == 1 (td-presheet, the ONE seat verify command).
- Landed-commit evidence cited same-turn: brief `6e2c02d` · consolidate `cca138c` · intake `2897ed4` · sheet `f3fc36a` + `5825c2b` · hunkretype `1cc22a8` · wake-cards `b4f8aed` §3b · hunkretype `4a4efc3` (0.4964 errata) · dirt-errata `f82e564` · a3-fix E1 `3f453c7` / E2 `aad13b8`.

### 1g. Verdict

**CARD-READY-FOR (T3→BK wake, trigger only).** Pre-inked — trigger (T3 landing) not landed at write-step HEAD `30bb230`; the card is complete for the trigger. No PARTIAL rows — the card is complete; the trigger is what is unlanded. BK PARKED until T3 lands; re-arm at T3 landing.

---

## §2. T6a full card (SEAT 7; trigger = BK landing)

**Role:** Build seat holder — 1 ev / cap 2, HARD CAP 40 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per `docs/p3-t6a-consolidate-1.md` (`1553b51`); intake GO `69aa327`; owning sheets by path: `docs/p3-t6a-seat-brief-1.md` (`d2d7d36`) · `docs/p3-t6a-consolidate-1.md` (`1553b51`) · `docs/p3-bkt6a-hunkretype-1.md` (`1cc22a8` — T6a A1–A6 needles STANDS; substrates `:106/:138` MOVED -2 (live `:104/:136`); trio `:29-31/:414-415` MOVED +1/+3 (live `:30-32/:417-418`); P10 expect-EMPTY DRIFT NOTE; 2 STALE baseline rows) · `docs/p3-wake-cards-45-1.md` (`b4f8aed` §4).

T6a consumes ZERO canary ids — plumbing only: A1–A5 (`gx_dl.mk`) + A6 (pump-gated wrapper at :90 + NEW include; flag-0 ⇒ byte-identical l6_note vector; kbd twin :91 stays NOTE-ONLY; receipt must print the flag-0 proof grep). Δ0 on hg3 (zero CHECKs); Δ0 on driver 42; menu unchanged; `title:` target NEVER created; `gx_menu`/`gx_dl` substrates UNlinked; `bringup.mk` mirror-ONLY read (zero hunks); `vi_branch.mk` never opened; `host/input/**` ZERO edits; `ladder9_trial_glue.cpp` untouched (T6b's); L9S2_* pin rows :495-507 region untouched (33 refs at intake — re-count at landing, Δ0).

### 2a. VERIFY-NOW block (paste at wake — expect BK landed; every row must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # <L> — record in wake receipt
git log -1 --format=%s | grep -c 'P3-BRANDKNOB-LAND-1'                     # expect 1 (P3-BRANDKNOB-LAND-1 grammar, bk-seat-brief §7 skeleton); 0 => §4 row 1
git show HEAD:host/gx/preview/preview.sh | grep -c 'GX_LOGO_BRAND'         # expect >=1 (row-6 landed; content gate authoritative — bk-brief P12 first-lander zone); 0 => row 6 unlanded => §4 row 1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('            # expect 42 (BK MUST-NOT move — driver 42/41 naive label, CA-A3-1); ≠42 => §4 row 2
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('      # expect 41 call-site-anchored; ≠41 => STOP, never type around
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('             # expect 68 label (67 truth, ERRATA-3 +4; T3 landed at wake) — T6a adds ZERO CHECKs ⇒ landing must stay 68/67; 64 => T3 unlanded => §4 row 2
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect cap 512 (T3's flip); 256 => queue drift => §4 row 2
git grep -n 'pso_input_pump_live' HEAD -- host/gx                          # expect 0 (P12 gate law, wake-pack row 7); any hit => pre-existing gx-lane pump => census stop-5 => STOP, never seat A6
git log --name-only f82e564..HEAD -- host/gx/dl/gx_dl.mk host/gx/dl/gx_logo_driver.cpp   # expect NO v7–v10 batch edit — DRIFT NOTE: live names gx_logo_driver.cpp via aad13b8 (E2 comment-only insert, disclosed); no v7–v10 batch edit (v7–v10 sheets touch gx_dl.mk only in make -n plan-check rows) — literal "expect EMPTY" SUPERSEDED (1cc22a8 §6 row 8 / §5 row 22); duty STANDS — VERIFY-NOW-PASSED-WITH-NOTE
git show HEAD:host/bringup/bringup.mk | grep -n 'INPUT       := \$(REPO)/host/input'   # P11 mirror trio TEXT grep (tabs part of needle; :29-31 STALE-BY-QUEUE): INPUT_OUT/INPUT_OBJS + sub-make rule all present VERBATIM — live :30-32/:418 — VERIFY-NOW-PASSED
git status --porcelain | grep -c '^ M'                                     # baseline 0 M; live = 3 M sibling-owned seat-lane payload (Errata E-1; disclose, never stage)
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                # expect 93f0e5fa (v8 one-disclosed-commit; only-93f0e5fa-else-Scott-OK); any other hash => STOP, escalate
git ls-tree HEAD external/pso-decomp                                       # expect 8369a016f…; any other => era-pin move => STOP
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'BRINGUP   := \$(REPO)/host/bringup'      # A1 :9 — live 1
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF '\$(OUT)/gen: | \$(OUT)'                  # A2 :52 — live 1
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'clang -target \$(LINK_TARGET) -o \$@ \$(LOGOBJS) \$(BRINGOBJS) \$(FRAMEWORKS)'   # A3 :84 — live 1
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'clang -target \$(LINK_TARGET) -o \$@ \$(OUT)/gx_logo_driver_av1.o'   # A4 :89 — live 1
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'L6CXXFLAGS :='                  # A5 :42 — live 1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF 'void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }'   # A6 :90 — live 1
```

**Re-grep duty line (wake-time):** re-run every typed old-side needle string verbatim at typing HEAD, use the printed line — needle-not-line; do not trust line numbers.

### 2b. CONDITIONAL branches (keyed to predecessor state)

### 2b-i — BK landed (anchored subject grep == 1 AND GX_LOGO_BRAND >= 1 AND driver 42/41 AND hg3 68/67 AND g9_log 512 AND P12 0 AND P10 drift note AND P11 trio text verbatim)
→ Dispatch T6a GOAL (§2c) verbatim. T6a consumes ZERO canary ids — plumbing only; flag-0 ⇒ byte-identical l6_note vector; receipt must print the flag-0 proof grep.

### 2b-ii — BK stopped / unlanded (§2a rows 2-3 fail: anchored subject grep == 0 / GX_LOGO_BRAND == 0)
→ T6a stays PARKED. Do NOT dispatch. Route per consolidate §1 branch B (no PUSH; re-dispatch per wake-pack header grammar). Check which upstream row is actually missing — rows 1–6 hard-order law (v8+v9+v10 → R-c → T2 → T3 → BK → T6a); P2 FAIL ⇒ queue STOP, wait for rows 1–6. Re-arm this card at BK landing. Never retype T6a blind from era-peek.

### 2b-iii — Both moved the gitlink (repo pin `git ls-tree HEAD external/pso-decomp` != 8369a016f AND/OR submodule checkout `git submodule status` != detached 8369a016f)
→ STOP-census, never dispatch. Pin is HELD for #432 land-or-die — do NOT bump. Escalate to Scott with the full datum (HEAD <L>, pin values, both branches). Era-pin move at seat = STOP. Do not touch the submodule checkout.

### 2c. Dispatch GOAL (paste-ready — dispatches T6a; brief = authority; cite, never duplicate hunks)

`Execute docs/p3-t6a-seat-brief-1.md (d2d7d36) VERBATIM at landing HEAD — brief = authority; SEAT 7, 1 ev / cap 2, HARD CAP 40 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t6a-consolidate-1.md (1553b51); bkt6a-hunkretype 1cc22a8 — substrates -2 (live :104/:136), trio +1/+3 (live :30-32/:417-418), P10 drift note, A1–A6 needles STANDS; T6a consumes ZERO canary ids — plumbing only (A1–A5 gx_dl.mk + A6 pump-gated wrapper at :90 + NEW include; title: NEVER; bringup.mk mirror-only; host/input/** ZERO edits; flag-0 ⇒ byte-identical l6_note vector; receipt must print flag-0 proof grep); hg3 Δ0 (zero CHECKs); driver 42 Δ0; menu unchanged.`

### 2d. Abort rows (any mismatch => do NOT dispatch)

1. **BK stopped/unlanded** (§2a row 2 AND row 3 both fail) ⇒ T6a stays PARKED, chain halts at BK; re-arm this card at BK landing.
2. **T3 unlanded at BK landing** (hg3 ≠ 68 label / truth ≠ 67 / g9_log cap ≠ 512) ⇒ stop-1 re-anchor: report queue drift, re-verify per intake §5 stop-1, do NOT seat atop a 64/256 baseline.
3. **P10 stop-3 duty breach** — any v7–v10 batch commit EDITS `gx_dl.mk`/`gx_logo_driver.cpp` (actual diff, not sheet rows — live diff names `gx_logo_driver.cpp` via E2 `aad13b8`, comment-only, disclosed; NO v7–v10 batch edit) ⇒ STOP-hunk A1–A6, re-anchor at post-v10 HEAD, disclose (consolidate branch F / intake stop-3).
4. **P12 pump-flip site under `host/gx` at intake or landing** (or any `pso_input_pump_live = 1` assignment in `host/`) ⇒ census stop-5 violation ⇒ STOP, never seat A6; revert leg A if already typed (consolidate branch D).
5. **P11 mirror trio text differs at landing** (tabs/content) ⇒ stop-7: adopt LANDED text, disclose, never re-type blind.
6. **Waiver hash ≠ `93f0e5fa…`** ⇒ STOP, escalate (waiver law — only-93f0e5fa-else-Scott-OK; ledger §F); never re-pin by hand.
7. **Era-pin move** — gitlink ≠ `8369a016f` ⇒ STOP (morning-pack row B only, #432-held); never checkout, era reads object-level only.
8. **Undeclared pin move** (trio doc rows / L9 fnvs / gitlink / waiver) ⇒ STOP-census per `dd560ff` §2 zero-pin-move promise / §4 stop-12: escalate to Scott, never retype/absorb.
9. **HARD-HALT — consecutive stops**: two consecutive wake-verify attempts fail (e.g. row-level stop at BK landing AND at the re-check before dispatch) ⇒ chain hard-halts — NO further BK/T6a/T4-synth dispatches; escalate to Scott with the full datum (HEAD <L>, rows failed, predecessor state); do NOT retry the chain blind.

### 2e. Minute-gates

| Gate | Wall-clock | Action |
|---|---|---|
| Verify-block paste | 0:00–0:05 | Every row green or STOP — no dispatch on partial green |
| GOAL dispatch | ~0:05 | Paste §2c GOAL line verbatim (≤5 min from wake) |
| Battery checkpoint | ~0:25 | hg3 stays 68/67 (T6a adds ZERO CHECKs); if the seat has not entered the battery by 25 min, or hg3 has not moved past 64/63 by 25 min, escalate to PARTIAL with NOT-seat-ready rows named |
| HARD CAP | 0:40 | Commit PARTIAL with explicit NOT-seat-ready rows — never force-land; never exceed the seat wall-clock |

### 2f. Prior state (verified same-turn at write-HEAD `30bb230`)

- **T6a UNLANDED**: A1–A6 needles all count==1 at live lines — A1 `BRINGUP   := $(REPO)/host/bringup` @`gx_dl.mk`:9 · A2 `$(OUT)/gen: | $(OUT)` @`:52` · A3 `clang -target $(LINK_TARGET) -o $@ $(LOGOBJS) $(BRINGOBJS) $(FRAMEWORKS)` @`:84` · A4 `clang -target $(LINK_TARGET) -o $@ $(OUT)/gx_logo_driver_av1.o` @`:89` · A5 `L6CXXFLAGS :=` @`:42` · A6 stub `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }` count==1 @`gx_logo_driver.cpp`:90 (kbd twin :91 note-only) — P9 needles re-grepped same-turn; **A1–A6 NOT yet typed** (INPUT 0 / `title:` 0 / `pso_input` 0 in `gx_dl.mk` + driver; `INPUT_OBJS` absent).
- **BK UNLANDED**: `GX_LOGO_BRAND` == **0**; preview.sh `:54-55` first-lander alternation (no title-*); `int k = 8 + seq_tiles[i][4];` == 3 (H2 :1194 / H3 :1227 / :1429).
- **T3 UNLANDED**: hg3 label **64** / truth **63** (expect 68/67 at wake); seam cap `g9_log[256]` @`hg3_trial_seam.cpp`:28 (expect 512).
- **R-c UNLANDED**: `RB_CANARY_MAX 8` @`:57` (post-E1; 12 = post-R-c DERIVED); `A88C5A36FCE92E31` == **0**; menu CHECK file-grep == **8**; spawn_canary == **9** (1 sig + 8 calls).
- **P10 stop-3 duty**: `git log --name-only f82e564..HEAD -- host/gx/dl/gx_dl.mk host/gx/dl/gx_logo_driver.cpp` == names `host/gx/dl/gx_logo_driver.cpp` via `aad13b8` (E2 comment-only insert, disclosed) — NO v7–v10 batch edit (sheets touch `gx_dl.mk` only in make -n plan-check rows).
- **P12 gate law**: `git grep -n 'pso_input_pump_live' HEAD -- host/gx` == **0** — no pre-existing gx-lane pump; `pso_input_pump_live = 1` assignment count **0** in `host/`.
- **P11 mirror trio**: `bringup.mk` trio lines present VERBATIM at live lines — `INPUT       := $(REPO)/host/input` @`:30` · `INPUT_OUT   := $(BUILD_DIR)/input` @`:31` · `INPUT_OBJS  := $(INPUT_OUT)/input_state.o $(INPUT_OUT)/gen/input_pump_glue.o` @`:32` · sub-make rule `@$(MAKE) --no-print-directory -C $(INPUT) -f input.mk $@` @`:418` (`:417` rule header) — tabs preserved; line numbers :29-31/:414-415 are STALE-BY-QUEUE (v7 batch shifted +1/+3) — grep TEXT, never trust numbers.
- **P10 drift note**: `gx_dl.mk` EMPTY (no commit in f82e564..HEAD edits it); `gx_logo_driver.cpp` named via E2 `aad13b8`.
- **Waiver**: `host/bringup/waiver-header.sha256` == `93f0e5fa…` (v8 one-disclosed-commit; ledger §F — waiver law); any other hash needs Scott's explicit OK.
- **gitlink**: `git ls-tree HEAD external/pso-decomp` == `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` — HELD; checkout untouched.
- **Trio doc rows**: `docs/p2-seq9-datum-1.md` :161-163 byte-exact — composite `c5dbc75d…`/18011 B · capture `d5ede9bb…`/29799 B · canvas `0da56e92…`/12082 B (any move = branch D STOP-census).
- **Substrates (bkt6a-hunkretype §4/§5)**: `gx_dl.mk` substrates `:106`/`:138` MOVED -2 → live `:104`/`:136` (`$(BIN)/gx_menu:` / `$(BIN)/gx_dl:`) — cite live, needle-not-line.
- **0-dirt baseline**: `git status --porcelain | grep -c '^ M'` == **0** baseline; live = 3 M sibling-owned seat-lane payload + untracked build/ ×5 + scratch/ (6 `??`; never staged, never touched).
- Landed-commit evidence cited same-turn: brief `d2d7d36` · consolidate `1553b51` · hunkretype `1cc22a8` · wake-cards `b4f8aed` §4b · dirt-errata `f82e564` · a3-fix E2 `aad13b8` · P10/P12/P11 rows live-verified same-turn.

### 2g. Verdict

**CARD-READY-FOR (BK→T6a wake, trigger only).** Pre-inked — trigger (BK landing) not landed at write-step HEAD `30bb230`; the card is complete for the trigger. No PARTIAL rows — the card is complete; the trigger is what is unlanded. T6a PARKED until BK lands; re-arm at BK landing.

---

## §3. Verdict + Claims==stat

**CARD-READY-FOR (BK + T6a, triggers only).** Both back-half rungs now carry FULL cards (§1 BK, §2 T6a) — VERIFY-NOW block + CONDITIONAL branches + paste-ready GOAL paragraph + abort rows incl hard-halt + minute-gates — superseding the stale pre-hunkretype cards (`521b458`/`8d96e57`, `877ce8e`). The other six queued rungs are CARDED (§0 status rows: T2 `25ed29d`, T3 `c84a08b`, T4-synth `69857c5`, T4-bytes `b8ff685`, T5 `08a9ab2`, R-c-prime `f636785`). Triggers (T3 landing for BK; BK landing for T6a) are UNLANDED at write-step HEAD `30bb230`; both cards stay PARKED until their trigger lands. Neither card is stop-grade; BK-TYPES-NOT-CLEAN / T6A-TYPES-NOT-CLEAN per `1cc22a8` — seat-time re-grep (stop-8 / P9) governs.

Cites ancestor-of-write-HEAD `30bb230` verified same-turn: `1cc22a8` `b4f8aed` `4a4efc3` `f82e564` `6e2c02d` `cca138c` `2897ed4` `f3fc36a` `5825c2b` `d2d7d36` `1553b51` `d4382fcd` (stale-only) `93f0e5fa` (waiver-LAW value, never ancestor-claimed) `3f453c7` `aad13b8` YES; `69aa327` = intake-GO (never ancestor-claimed, cited read-only). Discipline: no -A, no amend, no push, no kanban, no builds; Scott Lowry identity; committed reads via `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` verified same-turn, checkout untouched; disc paths never printed; local_assets path-class only; sibling docs (p3-bk-arm-1, p3-t6a-arm-1, p3-t4synth-arm-1, p3-t4-arm-1, p3-t5-arm-1, p3-t2-arm-1, p3-t3-arm-1, p3-rc-arm-1, p3-rc-t2-arm-refresh-1, p3-rcprime-card-1) stayed out, cited read-only.

*Claims==stat: docs/p3-bkt6a-arm-1.md (1 file) — 3 sibling-owned modified code files live at intake (gx_menu_dl.h / gx_menu_driver.cpp / preview.sh — R-c' seat-lane payload): never read/staged/touched by this lane; submodule gitlink `8369a016f…` held; sibling docs stayed out (cited read-only); no -A/amend/push/kanban/builds; Scott Lowry identity.*

*SKIP-NOTE (P3-BKT6A-SKIP-NOTED, 2026-12-02, append-only): queued dirt-shape stamp (card "6 ??" → live 7 ??) NOT fired — self-healed at current HEAD b692adf: live `??` == 6 (5 `build/` dirs + `scratch/`) == card expectation; the 7th `??` (sibling `docs/p3-mergeday-precode-1.md`, at reaudit write-step HEAD) was committed at 0801757. In-flight sibling docs (p3-t2-wakeprep-1.md / p3-runbook-precheck-1.md / p3-title-naming-evidence-1.md / p3-dispatch-pack-2.md) absent at HEAD, untouched. §1/§2 cites re-verified OK at b692adf. No stamp fired; BK/T6a remain PARKED (triggers unlanded).*
