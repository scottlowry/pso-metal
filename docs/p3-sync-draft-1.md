# P3-SYNC-DRAFT-1 — post-E2 landing-consolidation sync (DRAFT — apply NOTHING; PARTIAL)

Status: **DRAFT — propose only, never applied by this lane. PARTIAL** (un-drafted rows named in §6; verdict in §7). ZERO-BUILD: no build/test/run anywhere; committed reads via `git show HEAD:` only; working tree never read as source; submodule `external/pso-decomp` gitlink held @`8369a016f` (`git ls-tree HEAD -- external/pso-decomp` same-turn), checkout untouched; disc paths never printed; local_assets path-class only; no -A/amend/push/kanban/builds; Scott Lowry identity; Claims==stat one file (this doc).

**Draft-time HEAD** (re-resolved same-turn at write; re-resolved again at commit — every row is marked VERIFIED-AGAINST-LIVE-HEAD same-turn): `1cc22a89b48ed4ae7dd8a48dace7c3fa486dcfa9`.

**R-c STAMPS (read first):** R-c is dispatching at this moment and will move menu/driver lines again. Every proposed row below carries a **basis HEAD + re-apply-after-R-c** stamp. Nothing in this draft is final for post-R-c state; the owner/integrator must re-apply every host-facing row at the R-c landing HEAD (verify :57/:454/spawn/A88C5A36/hg3/g9_log/driver there) before treating any row as applied.

## 0. Why this exists

A3-fix **E2 LANDED** (`aad13b8`, 2026-12-01): driver comment-only insert at :919 (1780→1787, 7 lines), `run.sh` rc=0 same-run (15 EXIT=0 greps = 14 suite legs + 1 pre-existing `run_input.sh` dup echo), logo-genuine preview rc=0 13/13 PASS (TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005), menu preview rc=0 14/14 PASS (13 pre-existing legs byte-identical + new id-8 CA-A3-2 canary rc=9). E1 (`3f453c7`) had already landed: menu RB_CANARY_MAX 7→8 @:57, roster 1..8, case-8 block (CA-A3-2), :454 wording "8 T cells (3 gray stems + 5 white)", menu 471 lines.

`README.md` + `docs/STATUS.md` at HEAD still describe the **pre-E1 world**: old polarity implied by the suite prose ("correction branch GO, pre-typed, queued ahead of R-c"; "palette re-verify rides the a3-fix seat"), menu roster 1-7 / RB_CANARY_MAX 7 era prose ("RB_CANARY_MAX still 7", "a3-fix running"), and **14 committed arm-card docs are uncounted in any index** — no README/STATUS row counts them.

This doc emits the exact post-E2 sync as **PROPOSED 1-for-1 line edits**. It is a draft: no target file is touched, nothing is staged, nothing is committed except this doc.

Rules honored throughout:
- **One-for-one substitutions** where possible (zero net drift protects concurrent cites); genuinely new content goes to exactly ONE appended section at file end per target file (see §5), never interleaved.
- **Waiver rows read 93f0e5fa-only** (`93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`) — never the stale `d4382fcd`; waiver value never ancestor-claimed.
- **Suite leg counts stay 13/13 (menu) until R-c — do NOT bump.** The E2 commit message's "menu preview 14/14" is a preview-output count (13 pre-existing legs + 1 id-8 canary leg), NOT a run.sh meter bump; run.sh meter stays 13/13 (ledger §0 law: file-grep count ≠ run.sh meter). Post-R-c the meter moves 13→14 (not this draft's job).
- **Every proposed row marked VERIFIED-AGAINST-LIVE-HEAD same-turn** at `1cc22a8…` (this draft's HEAD; commit step re-resolves and re-verifies).
- Counts exact; verdict at the end.

## 1. Context read-set (committed reads, all ancestor-YES same-turn at draft-time HEAD)

| doc | role | tip |
|---|---|---|
| `README.md` | target (read in full at HEAD, 144 lines) | HEAD `1cc22a8` |
| `docs/STATUS.md` | target (read in full at HEAD, 215 lines) | HEAD `1cc22a8` |
| `docs/p3-canary-ladder-1.md` | canary-ladder cross-sheet truth table | `611403f` |
| `docs/p3-section9-fill-tracker-1.md` | wake-pack §9 arm-card fill tracker | `7b8cd6c` |
| `docs/p3-intake-gap-1.md` | intake-card gap sweep | `4aba82c` |

Note on context-doc drift (disclosed, not repaired): `p3-canary-ladder-1.md` (611403f) recorded E2 as **NOT landed** at its commit-step (`3f453c7`); it landed since (`aad13b8`). `p3-section9-fill-tracker-1.md` (7b8cd6c) recorded t9a-arm-1 as untracked at write-turn; it is committed now (sweep `f2d979d` → removal `9b784d2`/`f499357` → own-path re-add `7ceddd4`). `p3-intake-gap-1.md` (4aba82c) recorded T9a claims≠stat incident as NOT disclosed; the own-path re-add `7ceddd4` discloses it ("Own-path re-add after sibling-sweep removal f499357"). None of this changes the live-HEAD rows below — every row is re-verified same-turn.

## 2. Live-HEAD snapshot (PROVEN same-turn at `1cc22a8`)

| fact | value @HEAD |
|---|---|
| driver `host/gx/dl/gx_logo_driver.cpp` | 1787 lines (E2 landed, 1780→1787 comment-only :919 insert); CHECK naive **42** / call-site **41**; md5 `4d9276d7e4a9eaa56f86e555f094b81c`; 0.2625 ×1 / 0.6851 ×1 / 0.4964 ×0 (STOP-3 values in comments, not code) |
| menu `host/gx/dl/gx_menu_driver.cpp` | wc -l **471**; `:57` `#define RB_CANARY_MAX 8`; CHECK naive **8** / call-site **7**; spawn_canary **9** (1 def + 8 call-sites); roster ids **1..8** (ids 1–7 rc 3,3,3,9,9,9,9; id 8 = CA-A3-2 rc 9); case 8 at :350 (no CHECK inside); `:454` wording "8 T cells (3 gray stems + 5 white)"; A88C5A36 == **0** (R-c unlanded); :367–:369 data-driven bounds |
| waiver `host/bringup/waiver-header.sha256` | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` |
| gitlink `external/pso-decomp` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` (held) |
| hg3 `host/bringup/hg3_trial_test.cpp` | CHECK naive **64** / call-site **63** (T3 unlanded) |
| `host/gx/preview/preview.sh` | GX_LOGO_BRAND == **0** (BK unlanded) |
| run.sh | rc=0 same-run at `aad13b8` (E2 commit message: 15 EXIT=0 greps = 14 suite legs + 1 pre-existing dup echo; BRINGUP GREEN) |
| logo-genuine preview | rc=0 13/13 PASS @`aad13b8` — TI 0.2625 / CANARY 0.6851 (deviation 0.000 < 0.005) |
| menu preview | rc=0 14/14 PASS @`aad13b8` — 13 pre-existing legs byte-identical + id-8 CA-A3-2 canary rc=9 (preview count; NOT a run.sh meter bump) |

**R-c will move:** menu `:57` 8→12 · spawn +4 (id 9–12, rc 9,9,9,2) · menu 13/13→14/14 · A88C5A36 0→1 · menu wc -l 471→~? (post-R-c measured, not this draft's claim) · driver **42/41 UNMOVED** · hg3 **64/63 (T3 unlanded, T3-owned)** · g9_log **256 (T3-owned)**. Driver comment-only insert at :919 shifts any driver cite below :919 by +7 (post-E2 baseline).

## 3. README.md — proposed edits (line-numbered at live HEAD `1cc22a8`)

Current text quoted verbatim. VERIFIED-AGAINST-LIVE-HEAD same-turn. Every host-facing row carries the basis HEAD + re-apply-after-R-c stamp (see §3 preamble). Zero-net-drift where noted; honest net drift is marked.

**Stamp (applies to every host-facing row R1–R7, S2–S9, S11 below):** Basis HEAD `1cc22a8` · re-apply after R-c — R-c is dispatching now; menu/driver lines move at R-c landing (:57 8→12, spawn +4, A88C5A36 0→1, menu legs 13→14, hg3 64→68, g9_log 256→512, driver 42/41 UNMOVED). Verify at the R-c landing HEAD before applying.

### R1 — L15 (Status paragraph) — stale pre-E2 prose
**Current (L15, verbatim, abridged tail):** "...current HEAD **green** — seat-5 landed `f82e564` (merged v7–v11 batch; integrator-verified `run.sh` rc=0, receipt `c639659`; the v6 typed D3+body-sweep fix-forward rode inside it) — upstream #424 ... title screen = next milestone (STATUS §9, `docs/p3-repin-426-2-seat-stop-1.md`).**"
**Proposed:** insert "**and a3-fix E1+E2 landed since** (`3f453c7`/`aad13b8`; `run.sh` rc=0 same-run, TI 0.2625 / CANARY 0.6851, menu RB_CANARY_MAX 7→8, driver 1780→1787 comment-only)" after the seat-5 clause, before " — upstream #424". Zero net line drift (one line → one line).
**Justification:** stale pre-E2 prose (task-named row); E1/E2 ancestor-YES same-turn.

### R2 — L22–24 (old-polarity block) — stale pending-a3-fix prose
**Current (L22–24, verbatim):**
```
**[2026-11-30: that
plate's COLOR pass ran through the now owner-convicted RGB5A3 polarity — structure
stands, palette re-verify rides the a3-fix seat.]**
```
**Proposed (3 lines → 3 lines):**
```
**[2026-12-01: that
plate's COLOR pass ran through the owner-convicted RGB5A3 polarity — structure
stands; the a3-fix seat landed the correction (E1 `3f453c7`: menu RB_CANARY_MAX 7→8, case-8 CA-A3-2 canary rc=9, :454 wording; E2 `aad13b8`: driver :919 comment-only insert, TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005).]**
```
**Justification:** stale "palette re-verify rides the a3-fix seat" — E2 landed 2026-12-01 (task-named row); cite aad13b8 commit message.

### R3 — L65 (numbers-table header line) — stale suite-era prose
**Current (L65, verbatim):** "## Where the numbers actually are (2026-11-30; parse meters at the pre-v5 pin, suite meters = last green receipts at pre-v5 HEADs `bf5785c`/`ba3a7a4` — current HEAD green post-landing (seat-5 `f82e564`, receipt `c639659`), see STATUS §9; all integrator-run)"
**Proposed:** "## Where the numbers actually are (2026-12-01; parse meters at the pre-v5 pin, suite meters = last green receipts at pre-v5 HEADs `bf5785c`/`ba3a7a4` — current HEAD green post-landing (seat-5 `f82e564`, receipt `c639659`; a3-fix E1+E2 `3f453c7`/`aad13b8`, run.sh rc=0 same-run, TI 0.2625 / CANARY 0.6851), see STATUS §9; all integrator-run)"
**Justification:** stale 2026-11-30 date + missing E2 landing (task-named row).

### R4 — L72 (logo row) — stale "queued ahead of R-c" polarity prose
**Current (L72, verbatim stale clause):** "its polarity was OWNER-CONVICTED 2026-11-30 (witness pair-renders + BB menu screenshot; 'ones on the right' = bit15=1 opaque RGB555 / bit15=0 RGBA444 + bit-replication scaling) — correction branch GO, pre-typed, queued ahead of R-c (`docs/p3-a3-fix-1.md`, `docs/p3-rgb5a3-witness-1.md`)"
**Proposed:** "its polarity was OWNER-CONVICTED 2026-11-30 (witness pair-renders + BB menu screenshot; 'ones on the right' = bit15=1 opaque RGB555 / bit15=0 RGBA444 + bit-replication scaling) — correction LANDED (E1 `3f453c7`: menu RB_CANARY_MAX 7→8 + case-8 CA-A3-2 rc=9 + :454 wording; E2 `aad13b8`: driver :919 comment-only insert, TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005); R-c chrome seat armed (arm card `10ee3ac`) (`docs/p3-a3-fix-1.md`, `docs/p3-rgb5a3-witness-1.md`)" (rest of L72 unchanged)
**Justification:** stale "correction branch GO, pre-typed, queued ahead of R-c" (task-named row: old polarity implied by suite prose); cite aad13b8 + 611403f §2/§4.

### R5 — L74 (suites row) — keep 13/13, disclose roster 1..8
**Current (L74, verbatim stale clauses):**
```
**post-landing HEAD green** — seat-5 `f82e564` landed, receipt `c639659`
```
```
menu 13/13 (R-b 'PSO EP' font `a6ebb43`)
```
**Proposed:**
```
**post-landing HEAD green** — seat-5 `f82e564` landed, receipt `c639659`; a3-fix E1+E2 `3f453c7`/`aad13b8` landed (run.sh rc=0 same-run, TI 0.2625 / CANARY 0.6851)
```
```
menu 13/13 (R-b 'PSO EP' font `a6ebb43`; roster 1..8 post-E1 (case-8 CA-A3-2 rc=9) — leg-count held until R-c)
```
**Justification:** stale pre-E2 prose; menu roster 1..8 / RB_CANARY_MAX 8 post-E1 (task-named row); leg-count stays 13/13 per task law — DO NOT bump.

### R6 — L75 (waiver row) — 93f0e5fa-only + v6 fix-forward landed
**Current (L75, verbatim):** "| waiver machine | 2,946 / 3,333 asserts over 1,549 types, sha-pinned (D8) across three verify guards; at-pin `8369a016f` regen 2,924/3,468/1,549 ruled CORRECT-BY-LAW (v6 §5), carries in the re-pin batch seat commit with disclosure |"
**Proposed:** "| waiver machine | 2,946 / 3,333 asserts over 1,549 types, sha-pinned (D8) across three verify guards; at-pin `8369a016f` regen 2,924/3,468/1,549 ruled CORRECT-BY-LAW (v6 §5) — landed inside seat-5 `f82e564`; pinned `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` (host/bringup/waiver-header.sha256, verified same-turn at HEAD) |" (ledger-cite column unchanged)
**Justification:** waiver rows must read 93f0e5fa-only (task law); v6 fix-forward landed (`f82e564`) — cite STATUS L6–8 + 611403f §2 waiver row.

### R7 — L128–130 (Roadmap Now) — stale "a3-fix running"
**Current (L128–130, verbatim):**
```
   Title screen = next milestone. Seat queue (`docs/p3-morning-pack-1.md` §8): **a3-fix running**
   (decoder-law flip, pre-typed `docs/p3-a3-fix-1.md`) ahead of **R-c chrome seat** — seat-ready on
   retype; RGB5A3 polarity owner-convicted 2026-11-30; **title ladder T2–T5** — presheets + T5 census typed
```
**Proposed (3 lines → 3 lines):**
```
   Title screen = next milestone. Seat queue (`docs/p3-morning-pack-1.md` §8): **a3-fix LANDED**
   (decoder-law flip; E1 `3f453c7` menu RB_CANARY_MAX 7→8 + case-8 CA-A3-2 rc=9; E2 `aad13b8` driver :919 comment-only insert, TI 0.2625 / CANARY 0.6851 — `docs/p3-a3-fix-1.md`) ahead of **R-c chrome seat** — armed (arm card `10ee3ac`); RGB5A3 polarity owner-convicted 2026-11-30, corrected 2026-12-01; **title ladder T2–T5** — presheets + T5 census typed
   (`docs/p3-t2-presheet-1.md`..`docs/p3-t4-presheet-1.md`, `docs/p3-t5-census-1.md`), T1 landed
```
**Justification:** stale "a3-fix running" + "seat-ready on retype" (task-named row: RB_CANARY_MAX 7 era prose); cite aad13b8 + 611403f §5 DISPUTE-5.

## 4. STATUS.md — proposed edits (line-numbered at live HEAD `1cc22a8`)

### S1 — L1 (header) — §6 GOVERNS → §9 GOVERNS
**Current (L1, verbatim):** "# STATUS — pso-metal snapshot (2026-11-30; §6 refresh 2026-12-01 GOVERNS — it supersedes header/§1/README status and queue claims where they conflict)"
**Proposed:** "# STATUS — pso-metal snapshot (2026-12-01; §9 refresh 2026-12-01 GOVERNS — it supersedes header/§1/README status and queue claims where they conflict)"
**Justification:** stale governing-section pointer (§9 header: "GOVERNS over §8 currency"); cite STATUS L206.

### S2 — L8 (waiver header sentence) — v6 fix-forward landed
**Current (L8, verbatim):** "read (the at-pin regen `93f0e5fa…` ruled CORRECT-BY-LAW per v6 §5; carries in the v6 seat commit)."
**Proposed:** "read (the at-pin regen `93f0e5fa…` ruled CORRECT-BY-LAW per v6 §5; landed inside seat-5 `f82e564`)."
**Justification:** stale "carries in the v6 seat commit" (v6 seat commit landed); 93f0e5fa-only ✓.

### S3 — L9–L19 (current-truth paragraph) — red-at-make → green
**Current (L9–L19, verbatim):**
```
**Current HEAD is red at make, pending the v6 fix-forward batch:** upstream
#424 (`107f6233c`; v6 §2 root-cause correction — earlier notes blamed #429) moved
the sole `0x80001800` window literal out of `prs.cpp` into
`include/pso/system/prs.h`, so the D3 `prs_glue` guard
(`host/bringup/bringup.mk:81`, "expected exactly 1") fails loud at make; a
typed D3+body-sweep sheet lands at the next seat event with the full battery
(`docs/p3-repin-426-2-seat-stop-1.md`). Suite meters below are the last
actual green receipts at pre-v5 HEADs `bf5785c`/`ba3a7a4`; counts that
cannot re-run until green are marked stale. Every number cites its ledger
line; where the receipt predates apply-8 the era is named. Consistency
audit: `docs/p2-public-audit-1.md`.
```
**Proposed (11 lines → 7 lines — HONEST NET DRIFT −4, marked; the red-at-make paragraph is flat-out wrong post-E2):**
```
**Current HEAD is green** — seat-5 landed `f82e564` (merged v7–v11 batch; integrator-verified `run.sh` rc=0, receipt `c639659`; the v6 typed D3+body-sweep fix-forward rode inside it); a3-fix E1+E2 landed since (`3f453c7`/`aad13b8`; `run.sh` rc=0 same-run, TI 0.2625 / CANARY 0.6851, menu preview 14/14 incl. id-8 CA-A3-2 canary rc=9 — leg-count held 13/13). Upstream #424 (`107f6233c`; v6 §2 root-cause correction — earlier notes blamed #429) moved the sole `0x80001800` window literal out of `prs.cpp` into `include/pso/system/prs.h` — the D3 `prs_glue` guard
(`host/bringup/bringup.mk:81`, "expected exactly 1") passes at HEAD; the typed D3+body-sweep sheet landed inside seat-5 `f82e564` (`docs/p3-repin-426-2-seat-stop-1.md` is historical).
Suite meters below are the last actual green receipts at pre-v5 HEADs `bf5785c`/`ba3a7a4`; counts that
cannot re-run until green are marked stale — none are at HEAD (`run.sh` rc=0 at `aad13b8`). Every number cites its ledger
line; where the receipt predates apply-8 the era is named. Consistency
audit: `docs/p2-public-audit-1.md`.
```
**Justification:** task-named stale row (red-at-make claim); the 4-line suite-disclaimer is preserved verbatim inside the replacement; cite f82e564 receipt c639659 + aad13b8 commit message.

### S4 — L28 (executing suites row) — stale-due-to-red → green at HEAD
**Current (L28, verbatim):** "| executing suites (`bash host/bringup/run.sh`) | **rc=0, FAIL=0 suite-wide** @`ba3a7a4`: hg3_trial **63/63** · ladder7 62/62 · hg3_walk 26/26 · hg3_input 17/17 · HG1 29/29 · HG2 270/270 · prs 16/16 — **stale-due-to-red**: current HEAD red-at-make (header), last 575/575 sum predates T1's +3 | `ba3a7a4` receipt; design `docs/p3-t1-presheet-1.md`; @cffc6f0 sum superseded |"
**Proposed:** "| executing suites (`bash host/bringup/run.sh`) | **rc=0, FAIL=0 suite-wide** @`ba3a7a4` and at HEAD `aad13b8` (run.sh rc=0 same-run, 15 EXIT=0 greps = 14 suite legs + 1 run_input.sh dup echo; seat-5 `f82e564` receipt `c639659`; a3-fix E1+E2 `3f453c7`/`aad13b8`): hg3_trial **63/63** truth / 64 label · ladder7 62/62 · hg3_walk 26/26 · hg3_input 17/17 · HG1 29/29 · HG2 270/270 · prs 16/16 — last 575/575 sum predates T1's +3 | `ba3a7a4` receipt; design `docs/p3-t1-presheet-1.md`; @cffc6f0 sum superseded |"
**Justification:** stale-due-to-red row; cite aad13b8 commit message.

### S5 — L31 (logo window gates row) — stale-due-to-red → post-E2
**Current (L31, verbatim):** "| logo window gates | genuine **13/13** + fixture **13/13** + AV-1 10/10 + frames+exit **37/37** + settled pair nearest **25/25** / linear **25/25** (`bf5785c`, pre-v5 — stale-due-to-red); **NEAREST settled-plate owner-accepted** | `bf5785c` receipt, `docs/p3-seq9-drawgap-1.md` §7, `docs/p2-oracle-1.md` §5 |"
**Proposed:** "| logo window gates | genuine **13/13** + fixture **13/13** + AV-1 10/10 + frames+exit **37/37** + settled pair nearest **25/25** / linear **25/25** (`bf5785c`, pre-v5 — receipts; post-E2 @`aad13b8`: genuine 13/13 PASS TI 0.2625 / CANARY 0.6851, menu preview 14/14 incl. id-8 CA-A3-2 canary rc=9 — leg-count held 13/13); **NEAREST settled-plate owner-accepted** | `bf5785c` receipt, `docs/p3-seq9-drawgap-1.md` §7, `docs/p2-oracle-1.md` §5 |"
**Justification:** stale-due-to-red row; cite aad13b8 commit message; leg-count held 13/13.

### S6 — L32 (RGB5A3 polarity row) — a3-fix seats ahead → LANDED
**Current (L32, verbatim):** "| RGB5A3 polarity | **OWNER-CONVICTED 2026-11-30** (witness pair-renders + BB screenshot): landed `gxh_rgb5a3_rgba8` polarity wrong; V-bitrep = gate-truth; a3-fix seats ahead of R-c (`docs/p3-rc-retype-1.md` §8) — audit-4 adds: `docs/p3-rb-text-1.md` §4 + `p3-chrome-colors-1.md` (0xFFF→**24**) need stamp on next touch | `docs/p3-rgb5a3-witness-1.md`, `docs/p3-a3-fix-1.md`, `docs/p3-anchor-audit-4.md` |"
**Proposed:** "| RGB5A3 polarity | **OWNER-CONVICTED 2026-11-30** (witness pair-renders + BB screenshot): landed `gxh_rgb5a3_rgba8` polarity wrong; V-bitrep = gate-truth; **a3-fix LANDED** (E1 `3f453c7` menu RB_CANARY_MAX 7→8 + case-8 CA-A3-2 rc=9 + :454 wording; E2 `aad13b8` driver :919 comment-only insert, TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005) — R-c armed (arm card `10ee3ac`); audit-4 adds: `docs/p3-rb-text-1.md` §4 + `p3-chrome-colors-1.md` (0xFFF→**24**) need stamp on next touch | `docs/p3-rgb5a3-witness-1.md`, `docs/p3-a3-fix-1.md`, `docs/p3-anchor-audit-4.md` |"
**Justification:** stale "a3-fix seats ahead of R-c" (task-named row); cite aad13b8 + 611403f §5 DISPUTE-5.

### S7 — L34 (waiver row) — 93f0e5fa-only + v6 landed
**Current (L34, verbatim):** "| waiver machine | **2,946 / 3,333** asserts over **1,549** types (pre-v5 pin; at-pin regen **2,924 / 3,468 / 1,549** ruled CORRECT-BY-LAW v6 §5 — carries with the v6 seat commit) | `docs/p2-stitch-apply7.md:51`; `docs/p3-repin-426-3.md` §5 |"
**Proposed:** "| waiver machine | **2,946 / 3,333** asserts over **1,549** types (pre-v5 pin; at-pin regen **2,924 / 3,468 / 1,549** ruled CORRECT-BY-LAW v6 §5 — landed inside seat-5 `f82e564`; pinned `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` (host/bringup/waiver-header.sha256, verified same-turn at HEAD)) | `docs/p2-stitch-apply7.md:51`; `docs/p3-repin-426-3.md` §5 |"
**Justification:** waiver rows must read 93f0e5fa-only (task law); cite 611403f §2 waiver row.

### S8 — L210 (§9 A3-fix in flight bullet) — stale
**Current (L210, verbatim):** "- **A3-fix in flight.** Decoder-law flip (RGB5A3 polarity; E1 menu `RB_CANARY_MAX` 7→8; E2 rung) is RUNNING now (~14:45 PST start, m3u) — not merely queued; arm card `9f67daf`+`4917411`; RB_CANARY_MAX still 7 (pre-a3-fix snapshot); driver 42/41; menu 13/13; hg3 64/63; g9_log 256; A88C5A36==0; 0.4964==0."
**Proposed:** "- **A3-fix LANDED.** Decoder-law flip (RGB5A3 polarity; E1 menu `RB_CANARY_MAX` 7→8 @:57; E2 driver :919 comment-only insert, 1780→1787) — E1 `3f453c7` + E2 `aad13b8` (run.sh rc=0 same-run; logo-genuine preview 13/13 TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005; menu preview 14/14 incl. id-8 CA-A3-2 canary rc=9 — leg-count held 13/13); arm card `9f67daf`+`4917411`; RB_CANARY_MAX 8 (roster 1..8, case-8 CA-A3-2); driver 42 naive / 41 call-site, 1787 lines, md5 `4d9276d7…`; menu 13/13 (leg-count); hg3 64/63; g9_log 256; A88C5A36==0; 0.4964==0 (STOP-3 values in comments: TI 0.2625 / CANARY 0.6851)."
**Justification:** task-named stale row (RB_CANARY_MAX 7 era prose + menu roster 1-7); cite aad13b8 + 611403f §2/§4.

### S9 — L211 (§9 Then R-c bullet) — stale "fires at a3-fix landing"
**Current (L211, verbatim):** "- **Then R-c → T2 → title.** R-c chrome seat (menu 13→14, RB_CANARY_MAX→12, arm card `10ee3ac`) fires at a3-fix landing; T2 (brief `49c7d30` + consolidate `c4024e3`, arm card `25ed29d`) fires at R-c landing; title walkable after T2."
**Proposed:** "- **Then R-c → T2 → title.** R-c chrome seat (menu 13→14, RB_CANARY_MAX 8→12, arm card `10ee3ac`) fires NOW (a3-fix landed); T2 (brief `49c7d30` + consolidate `c4024e3`, arm card `25ed29d`) fires at R-c landing; title walkable after T2."
**Justification:** stale "fires at a3-fix landing" (a3-fix landed aad13b8); RB_CANARY_MAX 8→12 per ERRATA-4 §C + 611403f §5 DISPUTE-1 (never "11→12").

### S10 — L212 (§9 milestone band) — stale post-E2 band
**Current (L212, verbatim):** "- **Title milestone band: ~16:30–17:30 local (2026-12-01)** — re-stated honestly: a3-fix started ~14:45 (45-min cap), R-c ~25 min, T2 ~50 min, zero-further-stops assumption, each further stop adds ≈ +50 min (seat-5's earlier ~16:00–16:30 band is stale)."
**Proposed:** "- **Title milestone band: ~15:30–16:30 local (2026-12-01)** — re-stated post-E2: a3-fix LANDED ~16:32 (`aad13b8`), R-c ~25 min, T2 ~50 min, zero-further-stops assumption, each further stop adds ≈ +50 min (the ~16:30–17:30 band is stale post-E2)."
**Justification:** stale band (task-named row: pre-E1 world); cite aad13b8 timestamp. (Non-host-facing row — no R-c re-apply duty; re-check band at R-c landing HEAD.)

### S11 — L213 (§9 dispatch readiness) — stale "a3-fix" row
**Current (L213, verbatim):** "- **Dispatch readiness.** a3-fix (`9f67daf`+`4917411`), R-c (`10ee3ac`), T2 (`25ed29d`), T3 (`abb0be2`/`9e69f49`, T-d pre-typed `b6bc58c`/`c1cfd28`), T6a (`4d1be61`), T6b (`6c16996`), T7/T8 (`0382da6`), T9a/T9b (`334e77e`), wake rows reconciled (`6e4163c`, `3370734`)."
**Proposed:** "- **Dispatch readiness.** a3-fix LANDED (`9f67daf`+`4917411` cards; E1 `3f453c7` + E2 `aad13b8`), R-c (`10ee3ac`), T2 (`25ed29d`), T3 (`abb0be2`/`9e69f49`, T-d pre-typed `b6bc58c`/`c1cfd28`), T6a (`4d1be61`), T6b (`6c16996`), T7/T8 (`0382da6`), T9a/T9b (`334e77e`), wake rows reconciled (`6e4163c`, `3370734`)."
**Justification:** stale a3-fix row (task-named row); cite aad13b8.

### S12 — L214 (§9 pin/upstream row) — considered, NOT stale (no edit)
**Current (L214, verbatim):** "- **Pin / upstream.** Decomp pin HELD @`8369a016f` (gitlink re-verified this turn); upstream #432 still OPEN (`abe861c` — MERGEABLE, head `908a104e50`, master tip `4792e06d5a` unmoved; zero upstream writes); bump-once law unchanged (§6)."
**Proposed:** NONE — still true (gitlink verified same-turn; #432 state cited from `abe861c`; not re-verified upstream by this lane — offline). Flag for owner re-check before R-c dispatch.

## 5. Appended-section specs (genuinely new content — one appended section per target file, at file end, never interleaved)

### 5.1 README.md — append at EOF: "## Arm-card index (post-E2, 2026-12-01)"
New content: the 14 committed arm-card docs — none of them counted in the README/STATUS indexes today (that is why this section exists). Rows (all ancestor-YES same-turn; waiver-law value 93f0e5fa never ancestor-claimed):

| arm card | landing sha | role / trigger |
|---|---|---|
| docs/p3-a3fix-arm-1.md | 4917411 (+540a2f3, 9f67daf) | a3-fix (pack row 2) — FIRED, E1+E2 LANDED |
| docs/p3-seat5-arm-1.md | 1cb9743 (+206801b) | seat-5 v7→v11 (landed f82e564) |
| docs/p3-rc-arm-1.md | 10ee3ac | R-c (pack row 3) — fires at a3-fix landing (NOW) |
| docs/p3-t2-arm-1.md | 25ed29d | T2 (pack row 4) — fires at R-c landing |
| docs/p3-t3-arm-1.md | 2e7eae8 | T3 (pack row 5) — fires at T2 landing |
| docs/p3-bk-arm-1.md | 521b458 (+8d96e57 disclosure) | brand-knob (pack row 6) — fires at T3 landing |
| docs/p3-t6a-arm-1.md | 877ce8e | T6a (pack row 7) — fires at BK landing |
| docs/p3-t4-arm-1.md | b8ff685 | T4-synth (pack row 8) — fires at T2+T3 landing |
| docs/p3-t5-arm-1.md | 08a9ab2 | T5-capture (pack row 9) — fires at T4 landing |
| docs/p3-t6b-arm-1.md | 215d524 (+281f4a5 disclosure) | T6b (banked) — fires at T6a landing |
| docs/p3-t7-arm-1.md | 521b458 (swept; +8d96e57 disclosure) | T7 (banked) — fires at T6b landing |
| docs/p3-t8-arm-1.md | 215d524 (swept; +281f4a5 disclosure) | T8 (banked) — fires at T7 landing |
| docs/p3-t9a-arm-1.md | 7ceddd4 (own-path re-add; swept f2d979d → removal 9b784d2/f499357) | T9a (banked) — fires at T8 landing |
| docs/p3-t9b-arm-1.md | **bba9fee** (own-path, 64 lines, ancestor-YES; BLOCKED-ON-reanchor-CONFIRM) | T9b (banked) — fires at T9a landing; §12 drift stands |

Plus a closing note: 14 committed arm-card docs (10+ new since 2026-12-01 15:00); none counted in the README/STATUS indexes — this section is the only index. **Re-apply-after-R-c:** the arm-card index is R-c-independent (cards are doc-lane artifacts) but re-verify the t9a/t9b state at R-c landing HEAD.

### 5.2 STATUS.md — append at EOF: "## 10. Status refresh — 2026-12-01 evening (post-E2; DRAFT, apply nothing)"
New content: post-E2 snapshot + R-c armed + arm-card index pointer. Rows:
- A3-fix LANDED — E1 `3f453c7` + E2 `aad13b8` (2026-12-01): driver 1787 lines (comment-only :919 insert), CHECK naive 42 / call-site 41, md5 `4d9276d7e4a9eaa56f86e555f094b81c`; menu RB_CANARY_MAX 8 (:57), roster 1..8 (case-8 CA-A3-2 rc=9), wc -l 471, CHECK naive 8 / call-site 7, spawn_canary 9 (8 calls), :454 wording "8 T cells (3 gray stems + 5 white)", A88C5A36 == 0; hg3 64/63 (T3 unlanded); g9_log 256 (T3 unlanded); 0.4964 == 0 (STOP-3 values in comments: TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005); GX_LOGO_BRAND == 0 (BK unlanded); waiver `93f0e5fa…` (verified same-turn); gitlink `8369a016f` (held).
- Run.sh rc=0 same-run at `aad13b8` (15 EXIT=0 greps = 14 suite legs + 1 pre-existing dup echo; BRINGUP GREEN). Logo-genuine preview rc=0 13/13 PASS (TI 0.2625 / CANARY 0.6851). Menu preview rc=0 14/14 PASS (13 pre-existing legs + id-8 canary leg) — **leg-count held 13/13** (R-c NOT landed).
- R-c armed — arm card `10ee3ac` (fires at a3-fix landing = NOW); T2 `25ed29d` fires at R-c landing.
- Milestone band ~15:30–16:30 local (2026-12-01) — a3-fix landed ~16:32, R-c ~25 min, T2 ~50 min; each further stop ≈ +50 min.
- 14 committed arm-card docs — see README arm-card index section (appended §5.1).
- Verdict: PARTIAL — owner applies the proposed line edits in §3/§4 + the two appended sections, then re-applies host-facing rows at the R-c landing HEAD.

**Re-apply-after-R-c:** the §5.2 snapshot rows are all host-derived; at R-c landing HEAD, re-verify driver/menu/hg3/g9_log and rewrite this appended section (not the §3/§4 line edits) to post-R-c values.

## 6. Disclosures / non-goals / un-drafted rows (named)

**Un-drafted rows (named, not papered over):**
1. **README L125–127** (Roadmap Now intro: "Current HEAD is **green** — seat-5 landed `f82e564` ... the v6 typed D3+body-sweep fix-forward rode inside it) (`docs/p3-repin-426-2-seat-stop-1.md`, STATUS §9).") — stale pre-E2 prose, same class as R1; NOT drafted (out of this draft's row set). Re-apply with R1 after R-c.
2. **STATUS §6/§7/§8/§9 section-header lines** (e.g. "all cites verified ancestors of `4cdf20b` this turn") — dated historical claims; NOT rewritten (historical, not stale).
3. **README L131–136** — NOT stale (T2–T5 sheets typed, T1 landed — still true); no edit proposed.
4. **STATUS §3–§5 + §2 rung table** (parse meters, gaps, first issues, rung table) — NOT stale (pre-v5 pin era, named era); no edit proposed.
5. **The two appended sections (§5.1/§5.2)** — specced, NOT applied; the owner applies them with the line edits.

**Disclosures / non-goals:**
- **Menu leg-count held 13/13** per task law (do NOT bump to 14/14). E2's "menu preview 14/14" is a preview-output count (13 pre-existing legs + 1 id-8 canary leg), NOT a run.sh meter bump. Post-R-c the meter moves 13→14 (R-c's job, not this draft's).
- **Sibling-owned untracked docs excluded by law** (disclosed by git status, never read as source): `docs/p3-armcards-reconcile-1.md`, `docs/p3-bkt6a-hunkretype-1.md`, `docs/p3-e1-polarity-errata-1.md`, `docs/p3-t5-dblrun-card-1.md`, `docs/p3-wakepack-97-stamp-1.md` (+ `scratch/`, `build/*`).
- **Context docs' own drift disclosed** (§1 note); none of their stale rows are re-litigated here beyond the sync.
- **No builds, no tests, no pushes, no amends, no -A, no kanban.** This lane commits exactly this one doc via own-path explicit pathspec.
- **HEAD moves mid-draft.** Draft-time HEAD `1cc22a8` re-resolved at commit step; every row re-verified same-turn at commit step before commit; if HEAD moved materially, this draft is stale and re-dispatched, not committed.
- **No waiver hash other than 93f0e5fa** anywhere in this doc (never `d4382fcd`; waiver value never ancestor-claimed).

## 7. Verdict

**PARTIAL** — draft committed (own-path, one file); the owner/integrator applies §3 + §4 + §5 at a clean HEAD, then **re-applies every host-facing row at the R-c landing HEAD** (menu/driver lines move). Honest caveats: (a) §4 S3 nets −4 lines (11→7) — the red-at-make paragraph is flat-out wrong post-E2; the 4-line suite-disclaimer is preserved verbatim inside the replacement; (b) the t9b arm card landed own-path (`bba9fee`) mid-draft after this draft's first pass — disclosed; the sibling-owned untracked docs are excluded from this sync; (c) upstream #432 state (`abe861c`) is cited, not re-verified by this offline lane; (d) un-drafted rows named in §6; (e) R-c is dispatching NOW — every host-facing proposed row is stamped basis HEAD `1cc22a8` + re-apply-after-R-c, not final.
