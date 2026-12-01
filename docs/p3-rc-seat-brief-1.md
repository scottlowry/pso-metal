# P3-RC-SEAT-BRIEF-1 — paste-ready seat brief for the R-c reseat (SEAT 3; pre-typed from HEAD `7329b6c`, ZERO-BUILD, 2026-12-01)

Purpose: seat 3 dispatches verbatim when unlocked — zero typing by integrator at wake.
Queue: v8+v9 combined batch (seat 1, LIVE, owns code/build) → a3-fix (seat 2, GO card
`dd560ff`) → **R-c reseat (seat 3, this brief)**. Anchor pre-check `ca63288` ruled R-c
CLEAR: 16/16 rows UNAFFECTED, 0 BROKEN / 0 SHIFT — **type as authored**.
Discipline of this card: zero builds/launches; committed reads `git show HEAD:<path>` only;
working tree never read (13 dirty v6 files + live sibling v8/v9 dirt as found); submodule
gitlink `8369a016f` untouched (verified `git ls-tree HEAD` same-turn); disc paths never
printed; local_assets path-class only; own-path add exactly `docs/p3-rc-seat-brief-1.md`;
no -A, no amend, no push, no kanban; Scott Lowry identity.

## 1. Role line

**Build seat holder.** ONE commit (code + landing receipt) **or** a stop-datum commit — no
third outcome. Target 1 build event, cap 2 (a3-fix §8 hazard arithmetic: fix-before-R-c = 2
events for the pair; R-c alone earns 1). Full run.sh battery at landing; intake greps govern
(ledger §0 law) — this card's absolutes are paper until seat greps at seat HEAD.

## 2. Read list (exact paths; governing sections only)

| order | doc (landing sha) | what governs |
|---|---|---|
| 1 | `docs/p3-rc-retype-1.md` (596a5d0) | **§8 = SOLE R-c authority** — §8.1 V-bitrep tables (pasted verbatim from a3-fix §2, paste-not-retype law), §8.2 blueprint+6 menu PACK wants, §8.3 GO-1..6 all RESOLVED-GO, §8.4 RC-L7P4-1 rung (lives in a3-fix E2 — NOT R-c), §8.5 hard order a3-before-R-c, §8.6 rb-text §4 stale-quote-carry. §1–§7 = history, DEAD for typing. |
| 2 | `docs/p3-a3-fix-1.md` (4666f92) | §2c 6 menu PACK wants + §7 (2 events) — the §8.1 consumption source; ERRATA row :192 (L7-P4 STABLE, STOP-3 NO-FIRE; TI 0.2625 / CANARY 0.6851). |
| 3 | `docs/p3-rc-intake-1.md` (022845b; 77ecf4e/4ef3fa4-era per task, re-resolved via `git log --diff-filter=A` this turn; §6 erratum: commit parent was bfa03cd) | §1 hunk-map verdicts (per-file still-valid/drifted), §2 merged seat card: reading order, meter expectations, **final canary id map (ids 9–12, max 12, GO-4)**, pins MAY/MUST-NOT, §3 disjointness, §4 top-3 drift stops, §5 open questions. |
| 4 | `docs/p3-rc-prep-1.md` §1 | hunk map = structure law (preview cites superseded: use rc-intake §1 audit-3 corrections + `:54-55` whitelist fix). |
| 5 | `docs/p3-rc-slice-1.md` §1b/§1c/§2/§3/§4/§6 | structure/grammar/geometry UNCHANGED authority; §1a/§5 decode values DEAD twice over. |
| 6 | `docs/p3-rc-seat-datum-1.md` §4 | frozen seat decisions CARRY (drive `gx_menu_list_b_str`, stats `vtxdesc==3`/`dl_calls==3`/`tris==50`/`verts==100`, `got[32]`, 24-cell roster, C2 FLIP `0x03070BFF`, names/macros/tail, supply offsets, peek cite `gx_logo_driver.cpp:668-671` audit-3 drift); §3 candidate column DEAD. |
| 7 | `docs/p3-a3fix-intake-1.md` (dd560ff) | what a3-fix changes under R-c's feet: le5a3 bodies, RB_CANARY_MAX 7→8, comment-only diff at `gx_logo_driver.cpp:919` shifting R-c cites below it (§4 duty here). |
| 8 | `docs/p3-a3-rb-integration-1.md` (de9061d) | §3 13/13 suite intake (only leg 12 values move), §4 canary map, §5 E1 needle inventory. |
| 9 | `docs/p3-post-v8-anchor-precheck-1.md` (ca63288) | §1 R-c 16-row block + §2 seat-3 row: **CLEAR — type as authored**. |
| 10 | `docs/p3-repin-426-6.md` §6/§7 + `docs/p3-repin-426-7.md` §5 | files the landed v8+v9 batch contains (seat-1 preconditions reference); battery row carried VERBATIM (no new legs). |
| 11 | `docs/p3-meter-ledger-1.md` §2 row 3 + §5 R-c card + ERRATA-4 §C/§D | menu **13→14** (R-c row unchanged by ERRATA-4; §C: RB_CANARY_MAX truth @HEAD 7, a3-fix E1 lands 8, R-c lands final 12); §D absolutes illustrative; §F waiver law. |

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

## 4. Hunk source pointers (paste-not-retype law)

1. **Anchor/gate values:** `docs/p3-rc-retype-1.md` §8.1 ONLY (V-bitrep): bank
   `40A37C89BD9DC619` / box `8A580ADF570EF35B` / page `A88C5A36FCE92E31` (chrome-page two-source
   CHECK value — the menu-leg +1); 13 G-cell wants G-C1..C10/D11..D13 (e.g. G-C1 `0x6011` →
   (0,17,17)/219 … see §8.1 table verbatim); C1 carry cell PACK `0x00778800`; teeth CA-R1
   (0,17,17)≠(0,238,255), CA-R2 (0,51,51)≠(156,189,189). **DEAD — never paste:** rc-slice
   §1a/§5, retype §2/§3, datum §3, prep §4 `924D6BE1…`, and V-FLOOR column (fallback-only).
2. **§8.2 blueprint:** rc-prep §1 hunk map + datum §4 frozen decisions + a3-fix §2c's 6 menu
   PACK wants (already landed by a3-fix E1 — R-c does NOT retype them; verify-then-consume).
3. **Post-a3-fix cite re-grep duty:** a3-fix E2 is a comment-only +7-line insert at
   `gx_logo_driver.cpp:919` ⇒ every R-c cite BELOW :919 in that file shifts. All such needles
   are string-unique ⇒ **cite-shift only**: re-grep the verbatim needle at seat HEAD, use the
   printed line, apply needle-not-line. R-c opens the logo driver read-only at most (peek cite
   :668-671 sits ABOVE :919, unaffected); driver file itself gets ZERO R-c hunks.
4. **Hunk inventory (three files, per rc-intake §1/§3):** `host/gx/dl/gx_menu_dl.h` — :47 macro
   band (LISTC 392u / LISTD 104u) + ONE tail block before :281; `host/gx/dl/gx_menu_driver.cpp`
   — supply block, drive, `got[16]`→`got[32]` @:195/:196, 24-cell roster, canaries case 9–12
   before :350 default, spawn +4 after :397, CHECKs (:428-class + NEW chrome-page fnv CHECK),
   :443-446 stats rewrite `vtxdesc==3 && dl_calls==3 && tris==50 && verts==100 && frames 1`;
   `host/gx/preview/preview.sh` — ONE hunk :185-193 (+GVR/CLUT presence + export, exit-3
   grammar). `gx_dl.mk`: ZERO hunks. `gx_logo_clut.h`: read-only consumer.
5. **Canary map:** rc-intake §2 final map governs (id 8 = CA-A3-2 owned by a3-fix; R-c = 9/10/11/12
   CA-R1..4, CA-R4 rc=2 + rc-4 teeth-guard). If at seat id 8 ≠ CA-A3-2 or class differs ⇒
   escalate, never reuse a slot.

## 5. Battery / meter expectations (post-R-c delta rows; truth=run.sh printf, label=grep)

| meter | intake (seat-3, post-a3-fix) | landing (post-R-c) | delta |
|---|---|---|---|
| menu suite | **13/13** leg-count | **14/14** | +1 two-source chrome-page fnv CHECK (`A88C5A36FCE92E31`) |
| `RB_CANARY_MAX` | 8 (post-E1) | **12** | +4 canaries ids 9–12 (GO-4; ERRATA-4 §C grammar) |
| ±0 readback | 11/11 | 24-cell roster @`got[32]` | 13 G + 8 T + 3 C; α<255 wants ride alpha-passthrough |
| stats CHECK | vtxdesc==3/dl_calls==2/tris==20/verts==40 | `vtxdesc==3 && dl_calls==3 && tris==50 && verts==100 && frames 1` | rewrite, not new leg |
| bogus-id leg | 8 → rc=2 | **13 → rc=2** via :350-352 | data-driven on max |
| hg3_trial | 63 truth / 64 label | Δ0 | 63/63 unchanged |
| driver CHECK | 42 | 42 Δ0 | MUST-NOT move |
| logo fixture/genuine | 13/13 · 13/13 | Δ0 | era regime 13/13 too |
| frames/exit/settled | 24/24 · 37/37 · 25/25 | Δ0 | L7-P4 gate reads post-E2 band, expect green (ledger C8) |
| run.sh | rc=0, 14×EXIT=0 | same | MUST-NOT move |
| all §2-constants (ladder7 62, walk 26, input 17, prs 16, HG2 270, link 8, AV-1 10, ladder6 18) | as ledger §2 | Δ0 | any non-menu move = collision STOP |

## 6. Stops (grammar)

1. **No-era-pin-move:** gitlink `8369a016f` MUST-NOT (bump = morning-pack §8 row B only, #432-held
   per `0e04f03`/ERRATA-4 §A); era reads object-level `git show 8369a016f:<path>` only; checkout
   never read.
2. **No -w/-I broadening:** every needle grep is verbatim, case- and whitespace-exact (no `-w`,
   no `-i`, no `-E` slack to force a hit). count≠1 ⇒ re-anchor or STOP (audit-3 law) — a
   broadened hit is not a hit.
3. **Waiver law:** waiver header moves ONLY as `93f0e5fa` (v8-batch landing, ruled); **any other
   hash move anywhere needs Scott's explicit OK** (ledger §F / supply §B `78eacf8`). Seat greps
   landed header sha at intake, never re-pins by hand.
4. **Hard order (rc-retype §8.5):** any P4–P7 STOP-branch ⇒ no typing; stop-datum only. §8.1
   wants must describe COMMITTED a3-fix code.
5. **Dead-value bleed:** any §1 typed-new ≠ rc-retype §8.1 / a3-fix §2c paste ⇒ halt, no
   recompute (rb-integration §6 stop-1).
6. **Alpha break:** ±0 MISMATCH got α=255 vs want α<255 ⇒ sampler composites ⇒ structural
   readback-model break ⇒ STOP, not a retype.
7. **Canary generation conflict:** id 8 ≠ CA-A3-2 ⇒ escalate, never reuse a slot.
8. **MUST-NOT pins:** c5dbc75d…/18011 B · d5ede9bb…/29799 B · 0da56e92…/12082 B · supply goldens
   sinbd `580CC3F5…` / hyouji_a `7818A36A…` / font `BD4DD1C8…` · tile-index fnvs incl
   `07D11B37ABDE67B6` · all non-menu suite meters · driver 42 · hg3 63.
9. **Mid-window landings:** anything lands during the seat window below driver :57 ⇒ re-run P13
   inventory at commit step; E2 :919 shift ⇒ §4.3 re-grep duty.
10. **Scope fence:** edits outside {gx_menu_dl.h :47+tail, gx_menu_driver.cpp mapped hunks,
    preview.sh :185-193} ⇒ STOP-6 grammar, re-plan. `gx_logo_driver.cpp` never edited;
    L7-P4 rung (§8.4) NOT this seat; R-c' swapin (`docs/p3-swapin-1.md` §4) is a SEPARATE lane
    — land on stand-ins, don't conflate.
11. **Open Q's stay seat-frozen per datum §4:** vtxdesc_cmds==3 (receipt states it), C2 FLIP
    `0x03070BFF` (24-cell roster; machine-count at seat), LIST-C/D inline builders+memcmp.

## 7. Commit spec

- **Own-path list (exactly):** `host/gx/dl/gx_menu_driver.cpp` · `host/gx/dl/gx_menu_dl.h` ·
  `host/gx/preview/preview.sh` · landing-receipt doc `docs/p3-rc-reseat-1.md` (seat writes;
  states grep figures per intake-greps-govern). `git add` per-path only — **no -A**.
- **Claims==stat:** message file list == `git show --stat` file list, exactly.
- **Message skeleton:** `P3-RC-RESEAT-1 (build seat, SEAT 3, 1 event/cap 2, ZERO-BUILD until
  battery; HEAD <sha> verified same-turn at write AND commit step; submodule gitlink
  8369a016f ls-tree same-turn, checkout untouched): <what typed: §8.1 V-bitrep anchor pastes,
  ids 9-12 CANARY_MAX 8->12, got[32] 24-cell roster, chrome-page CHECK A88C5A36FCE92E31,
  stats rewrite, preview ONE hunk :185-193>; battery: menu 13->14, all else Δ0 per §5;
  stops honored per §6; disc paths never printed; no -A/amend/push/kanban; Scott Lowry
  identity. Claims==stat: <own-path list>`
- **Forbidden:** push, amend (drift disclosed append-style in next own-path commit per repo
  precedent), kanban, touching sibling-owned docs (`p3-backhalf-reconcile-1`, `p3-era-color-census-1`
  stay out), reading the dirty working tree as source.

## 8. HARD CAP

**HARD CAP 25 min seat wall-clock.** At cap: commit PARTIAL — own-path code already typed plus
this brief's unfinished grep rows explicitly flagged (grep command + expected vs observed),
stop-datum line citing the blocker; never push, never exceed event cap, never type blind past
cap.

*Claims==stat: docs/p3-rc-seat-brief-1.md*

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L8. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
