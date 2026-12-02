# P3-WAVE-ERRATA-1 — errata-fire check on the just-landed wave (2026-12-02)

**Lane:** zero-build paper lane. Scope: the seven docs landed in the last wave —
`69857c5` T4SYNTH-ARM-1 · `4826366` OPENSEET-PRESCREEN-2 · `f538433` BAND-DELTA-2 ·
`33f5fd5` SUPPLY-ASK-2 · `112a2f2` METER-LEDGER-1 · `8b19ede` PUBLIC-STATUS-2 ·
`c84a08b` T3-ARM-1. Method: `git show --stat` vs the commit's own claims==stat line
(file count); then a cross-doc consistency sweep against live HEAD reads
(`git show HEAD:` / `git grep HEAD` only — working tree never read as source).
Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree re-verified same-turn
(`160000 commit 8369a016f…`); checkout untouched. No -A, no amend, no push, no kanban,
no builds. Sibling docs cited read-only, never staged or touched. Scott Lowry identity.

**Audit HEAD:** `9f662b1` (P3-432-SYM-IMPACT-1, docs-only sibling drift since `30bb230`
— zero code delta, verified `git show --stat` docs-only). Working tree at audit: 3
sibling-owned M files (trio: `host/gx/dl/gx_menu_dl.h` / `host/gx/dl/gx_menu_driver.cpp`
/ `host/gx/preview/preview.sh`) + untracked `build/` ×5 + `scratch/` + sibling
untracked doc `docs/p3-bkt6a-arm-1.md` (left alone). Sibling engine files
(`gx_dl.c` / `gx_dl.h` / `gx_dl_metal.m`) were committed by `2082ffb` (P3-RD-MULTIBIND-1)
between `c84a08b` and the audit HEAD — the wave's "live seat payload" dirt changed
underneath the wave's docs. That drift is the core of this audit.

---

## 1. Per-doc AUDIT rows (claims==stat vs live state)

| commit | doc | claims==stat | verdict |
|---|---|---|---|
| `69857c5` | docs/p3-t4synth-arm-1.md (1 file) | 1 file / 120 lines — match | claims OK; cite-rot on R-c-state rows |
| `4826366` | docs/p3-openset-prescreen-2.md (1 file) | 1 file / 58 lines — match | claims OK |
| `f538433` | docs/p3-band-delta-2.md (1 file) | 1 file / 123 lines — match | claims OK |
| `33f5fd5` | docs/p3-supply-ask-consol-2.md (1 file) | 1 file / 120 lines — match | claims OK; cite-rot on dirt-count row |
| `112a2f2` | docs/p3-meter-ledger-1.md (1 file, append-only +104) | 1 file / 104 lines — match | claims OK; cite-rot on menu-preview rows |
| `8b19ede` | README.md + docs/STATUS.md (2 files) | 2 files / 52+ / 36− — match | claims OK; swept-sibling flag + cite-rot |
| `c84a08b` | docs/p3-t3-arm-1.md (1 file) | 1 file / 94+ / 31− — match | claims OK; cite-rot on dirt-count rows |

No commit swept sibling content beyond its claimed own-path files (no sibling doc or
sibling code file appears in any of the seven `--stat` sets).

### 1.1 `69857c5` P3-T4SYNTH-ARM-1 — docs/p3-t4synth-arm-1.md
- Claims: 1 file (120 lines). Stat: 1 file / 120 lines. MATCH.
- VERIFY-NOW block (§5) claims live @73e3e83: `RB_CANARY_MAX 8` @:57, driver 42 naive,
  hg3 63 truth / 64 label, g9_log[256]==1, waiver `93f0e5fa`, gitlink `8369a016f…`,
  gx_dl.mk `menu: $(BIN)/gx_menu` needle count==1, link-row needle count==1,
  preview.sh `:54` case needle count==1, `ls-tree title`==0, `gx_dl.mk` `title:`==0,
  `preview.sh` title==0, `GX_TITLE_SYNTHETIC`==0, `git status` `^ M`==3.
- Live @`9f662b1`: all still match (RB 8 ✓; driver 42 ✓; hg3 64/63 ✓; g9_log 256 ✓;
  waiver 93f0e5fa ✓; gitlink ✓; menu needle 1 ✓; link row 1 ✓; preview :54 ✓;
  title surface 0 ✓; `GX_TITLE_SYNTHETIC` grep empty ✓; 3 M trio ✓).
- **Cite-rot:** the card's R-c framing is stale: the engine hunks LANDED
  (`2082ffb` P3-RD-MULTIBIND-1, 2026-12-02 08:34) and the stop-datum landed
  (`0d27f31` P3-MULTIBIND-STOP-1, menu 17/19, 7 MISMATCH rows, sheet-dispute — R-c' NOT
  seated, no want-retype). §4's P1–P4 gate "R-c landed — RB_CANARY_MAX 12" is therefore
  NOT satisfied (live RB 8) and the card honestly parks; the §5 "R-c-UNLANDED marker"
  phrasing is now ambiguous — the trigger landed but the reseat did not. No edit fired
  from this lane (sibling doc).

### 1.2 `4826366` P3-OPENSEET-PRESCREEN-2 — docs/p3-openset-prescreen-2.md
- Claims: 1 file (58 lines). Stat: 1 file / 58 lines. MATCH.
- Figures consistent with STATUS §10 (`8b19ede`): #432 `600df0d1…` (23 commits, 73 files,
  MERGEABLE, CI match-gate PASS), #433 `7821aaa2…` retitled (39 commits, 1,129 files,
  60/94 anchor-touched, 26-file overlap, 5 conflict files still present), pin HELD
  @8369a016f. Trio dirty-state claim ("the dirty trio … not touched") still accurate.
- No stale engine-state claims. **PASS.**

### 1.3 `f538433` P3-BAND-DELTA-2 — docs/p3-band-delta-2.md
- Claims: 1 file (123 lines). Stat: 1 file / 123 lines. MATCH.
- Figures consistent with the landed `30bb230` repin-status card: 5 commits
  (`da80bba99` #430 1255 files + `18f1dbc14d` #431 321 files + README×2 + LICENSE),
  net 1329 files, +20,672/−19,211, zero renames/deletes, `linked_units.txt`/`splits.txt`
  byte-identical, anchor homes TObject.cpp + render_util.cpp #430-touched, 20/26 overlap
  touched, 6 untouched. Verdict HOLD consistent. Commit-message "3 dirty code files"
  still accurate (trio). **PASS.**

### 1.4 `33f5fd5` P3-SUPPLY-ASK-2 — docs/p3-supply-ask-consol-2.md
- Claims: 1 file (120 lines). Stat: 1 file / 120 lines. MATCH.
- Live @`9f662b1`: `local_assets/` listing = 29 entries (28 assets + README) — matches
  the doc's 28 PASS rows + README count. Ask rows (24) still ABSENT on the listing.
- **Cite-rot:** body/commit-message claim "6 sibling-owned M files (gx_dl.c/gx_dl.h/
  gx_dl_metal.m/gx_menu_dl.h/gx_menu_driver.cpp/preview.sh)" — STALE at audit. Live = 3 M
  trio only (engine files committed by `2082ffb`; README/STATUS committed by `8b19ede`).

### 1.5 `112a2f2` P3-METER-LEDGER-1 — docs/p3-meter-ledger-1.md (ERRATA-7)
- Claims: 1 file (104 append-only lines). Stat: 1 file / 104 lines. MATCH.
- All ERRATA-7 §8 live figures re-verified @`9f662b1`: run.sh 14 script EXIT=0 lines /
  15 printed / 14 legs ✓; driver naive 42 / call-site 41 ✓ (naive re-verified); hg3
  64 label / 63 truth ✓; RB_CANARY_MAX 8 @:57 ✓ (post-R-c' target 12); menu CHECK file-grep
  8 ✓ (target 9); spawn 9 lines / 8 calls ✓ (target 13/12); A88C5A36FCE92E31 == 0 ✓ (target ≥1);
  g9_log cap 256 ✓ (target 512); waiver 93f0e5fa ✓; gitlink 8369a016f… ✓; trio-capture grep 4 ✓;
  menu 471 lines ✓.
- **Cite-rot (two rows, same root):** (i) §8 "menu preview HEAD: **13/13** (pre-R-c)" —
  stale: the a3-fix receipts (`aad13b8`, README/STATUS §10) landed menu preview **14/14**
  post-E2 (13 legs + id-8 CA-A3-2 canary rc=9, leg-count held 13/13). 13/13 is the pre-E2
  value, not the live HEAD value. (ii) §9 R-c-prime row labels "menu **14/14**" as ERRATA
  ("pre-R-c-era errata") — scope-conflation: 14/14 is the landed pre-R-c truth (post-E2),
  not an erratum; what is ERRATA is the wake-cards' *post-R-c* 14/14 arithmetic
  (13+1 CHECK = 14/14), which the ledger correctly supersedes with 19/19. Do not conflate.

### 1.6 `8b19ede` P3-PUBLIC-STATUS-2 — README.md + docs/STATUS.md
- Claims: 2 files (README 32 lines, STATUS 56 lines). Stat: 2 files / 52+ / 36−. MATCH.
- Public claims vs receipts on disk: all MATCH —
  - TI 0.2625 / CANARY 0.6851 / deviation 0.000 < 0.005 ✓ (`aad13b8` receipt).
  - menu preview 14/14 incl. id-8 CA-A3-2 canary rc=9, leg-count held 13/13 ✓ (`aad13b8`).
  - run.sh rc=0 same-run, 15 EXIT=0 greps = 14 legs + 1 dup ✓ (`aad13b8` / `c639659`).
  - waiver 93f0e5fa in tree ✓ (`c639659` + live HEAD read).
  - seat-5 landed `f82e564` / receipt `c639659` ✓.
  - hg3 64 label / 63 truth ✓ · g9_log 256 ✓ · driver 42 naive / 1787 lines ✓ · menu 471 lines ✓
    · spawn_canary 9 (8 calls) ✓ · CHECK 8 (7 real) ✓ · A88C5A36==0 ✓ · GX_LOGO_BRAND==0 ✓ ·
    gitlink 8369a016f held ✓ (all live @`9f662b1`).
  - Upstream #432/#433 both OPEN (600df0d1 / 7821aaa2, MERGEABLE, CI PASS) ✓ — consistent
    with `4826366` prescreen.
- **Swept-sibling flag (owner-lane ambiguity, NOT a content sweep):** `8b19ede` committed
  `README.md` + `docs/STATUS.md` as its own deliverable. Per `c84a08b`'s commit message,
  those two files were, at `c84a08b` intake, sibling-owned R-c seat-lane payload in-flight
  ("task-intake 3 M … now 8 sibling-owned M live" — 6 engine + README + STATUS). The
  public-status lane committed them first; the R-c lane re-dirtied them afterward; they are
  now clean again with no commit between `c84a08b` and `30bb230` touching them (the R-c
  lane's disposition — revert/discard — is unverifiable from committed reads). FLAGGED for
  the integrator; no content edit fired from this lane (README/STATUS are sibling-owned).
- **Cite-rot:** STATUS §10 / §9 and the §9 bullet claim "trigger RD-MULTIBIND-1 not landed
  at this HEAD (anchored subject grep EMPTY)" — now **FALSE**: `2082ffb` P3-RD-MULTIBIND-1
  is landed (`git log -1 --grep '^P3-RD-MULTIBIND-1'` → `2082ffb`). README "R-c in flight"
  is still true (trio uncommitted) but omits the landed stop-datum (`0d27f31`: menu 17/19,
  7 MISMATCH rows, sheet-dispute, R-c' NOT seated, no want-retype). §9's "menu 13→14" band
  wording is also stale relative to the stop-datum's 17/19.

### 1.7 `c84a08b` P3-T3-ARM-1 — docs/p3-t3-arm-1.md
- Claims: 1 file (94+ / 31−). Stat: 1 file / 94+ / 31−. MATCH.
- T3 needle cites spot-checked @`9f662b1`: gen chs2 :61 ✓ · S8 comment :122 (16-dash E-1
  needle) ✓ · prelude H4 :99 ✓ · bringup.mk :588 (E-2) ✓ · T-d :443 needle ✓ · T-a :220 ✓
  (all count==1). T3-unlanded intake rows still live: hg3 64/63 ✓ · g9_log 256 ✓ · driver 42 ✓
  · menu :57 RB_CANARY_MAX 8 ✓ · PRE-TYPED==1 ✓ (per `docs/p3-td-presheet-1.md` grep).
- **Cite-rot:** Errata E-3 + §6 claim "live = 5 M sibling-owned seat-lane payload"
  (gx_dl.c/gx_dl.h/gx_menu_dl.h/gx_menu_driver.cpp/preview.sh) — STALE: live = 3 M trio
  (engine files committed by `2082ffb`; `gx_dl_metal.m` also committed). §7 "T3 PARKED until
  T2 lands" still true (T2 unlanded). The commit message's "now 8 sibling-owned M live"
  (incl. README/STATUS) is also stale (README/STATUS now clean, engine committed, trio 3 M).

---

## 2. Cross-doc consistency sweep

### (a) Meter ledger vs arm cards — no hard contradiction; one scope-conflation
- **T3-arm vs ledger:** consistent. Ledger §5 T3 card: land 68 label / 67 truth (TD-FOLD-2,
  4 CHECKs), g9_log 256→512, driver 42, RB 8 pre-R-c; T3-arm §3 GOAL: 64/63→68/67, g9_log
  256→512, driver 42, RB 8 (NEVER a T3 edit). ✓
- **T4synth-arm vs ledger:** consistent. Ledger: k4 T4+5→5 (intake §3) / 11-or-12 (ERRATA-4
  §D, receipt-pin — flagged by the ledger itself as two different EXPECTED figures); T4-arm
  §4 pins k4 11-vs-12 at this receipt. Ledger marks landplan "est 10-20" ERRATA — T4-arm
  cites intake §3's machine count (5). RB 8 live / 12 post-R-c ✓ both. menu 19/19 post-R-c'
  ✓ both. ✓
- **rcprime-card vs ledger:** consistent. Ledger §9 R-c-prime row matches rcprime §1/§2:
  19/19 PASS gate, stats dl_calls=3 verts=100 tris=50 vtxdesc=3 verify_failures=0, RB 12,
  CHECK 9, spawn 13 lines/12 calls, A88C5A36 ≥1, trio-capture STABLE, driver 42/41,
  hg3 64/63. ✓ One scope-conflation (ledger labels 14/14 as ERRATA while the receipts and
  public docs carry 14/14 as landed pre-R-c truth) — see §1.5.
- **Ledger §8 vs live HEAD:** one stale figure (menu preview 13/13 → should read 14/14
  post-E2). All other §8 figures re-verified ✓.
- **Stop-datum (`0d27f31`) vs ledger/rcprime:** consistent — the stop-datum reports
  menu 17/19 / 7 MISMATCH rows / CA-R1..4 ids 9-12 rc 9/9/9/2 / verify_failures=1 /
  A88C5A36 PASS — which matches the rcprime card's pre-fix baseline (17/19 + verify_failures=1,
  CA-9..12 rc 9/9/9/2) exactly, and confirms R-c' NOT seated (no 19/19 PASS row).

### (b) Public claims (README / STATUS §10) vs receipt docs on disk — MATCH
- `aad13b8` (P3-A3FIX-E2): TI 0.2625 / CANARY 0.6851 / deviation 0.000 < 0.005 / menu
  preview 14/14 / leg-count held 13/13 / driver naive CHECK 42 / 1780→1787 — all quoted
  exactly in README + STATUS §10. ✓
- `c639659` (P3-SEAT5-RECEIPT-1): seat-5 `f82e564` landed / run.sh rc=0 / 15 EXIT=0 greps /
  menu 13/13 pre-R-c / driver 42 / trio byte-exact / waiver 93f0e5fa / 0-M baseline —
  all quoted in README + STATUS §10. ✓ (The 13/13 leg-count in README is the pre-R-c
  leg-count; preview 14/14 is post-E2 — both consistent with the receipts.)
- Public claims NOT yet matched by any receipt (flagged, not edited): R-c' landing rows
  (19/19 PASS / verify_failures=0) — **not landed** (stop-datum); no receipt exists.

### (c) Docs claiming the trio/engine working-tree state — stale since `c84a08b`
| doc | claim | live now | verdict |
|---|---|---|---|
| p3-t4synth-arm-1.md §5/§8 | 3 dirty code files (trio) | 3 M trio ✓ | OK (but R-c-state framing stale — see 1.1) |
| p3-t3-arm-1.md E-3/§6 | 5 M sibling-owned payload | 3 M trio (engine committed 2082ffb) | STALE — QUEUED |
| p3-supply-ask-consol-2.md | 6 sibling-owned M files | 3 M trio | STALE — QUEUED |
| p3-openset-prescreen-2.md | dirty trio | 3 M trio ✓ | OK |
| p3-band-delta-2.md (msg) | 3 dirty code files | 3 M trio ✓ | OK |
| p3-meter-ledger-1.md ERRATA-7 | live sibling trio | 3 M trio ✓ | OK (HEAD/menu-preview figures stale — see 1.5) |
| README.md / docs/STATUS.md §9/§10 | trigger RD-MULTIBIND-1 not landed; trio in flight | trigger LANDED (2082ffb); trio in flight; stop-datum landed | STALE — QUEUED |

---

## 3. Errata stamps QUEUED (not fired — this lane does not edit sibling docs)

1. **STATUS §10 + §9 (`8b19ede`)**: "trigger RD-MULTIBIND-1 not landed at this HEAD
   (anchored subject grep EMPTY)" is false @`9f662b1`. Stamp: trigger landed (`2082ffb`);
   stop-datum landed (`0d27f31`): menu 17/19, 7 MISMATCH rows (±0, chrome-region), sheet-dispute
   not a regression, R-c' NOT seated, no want-retype, no 19/19 PASS row — do not quote
   19/19 PASS as current truth. Do NOT edit from this lane.
2. **README.md "R-c in flight"** (`8b19ede`): add stop-datum datum (menu 17/19, sheet-dispute).
   Do NOT edit from this lane.
3. **p3-t3-arm-1.md E-3 + §6** (`c84a08b`): "5 M sibling-owned seat-lane payload" → 3 M trio
   (engine committed `2082ffb`); commit-message "now 8 sibling-owned M live" → 3 M trio
   (README/STATUS now clean). Do NOT edit from this lane.
4. **p3-supply-ask-consol-2.md** (`33f5fd5`): "6 sibling-owned M files" → 3 M trio.
   Do NOT edit from this lane.
5. **p3-meter-ledger-1.md ERRATA-7 §8/§9** (`112a2f2`): "menu preview HEAD: 13/13" → 14/14
   post-E2 (`aad13b8`); §9 "14/14 = pre-R-c-era errata" → scope-conflation (14/14 is landed
   pre-R-c truth; what is ERRATA is the post-R-c 14/14 arithmetic). Do NOT edit from this lane.
6. **8b19ede ownership ambiguity** (README.md + docs/STATUS.md were sibling-owned R-c payload
   per `c84a08b`'s message; committed by the public-status lane, later re-dirtied by the R-c
   lane, now clean): integrator to confirm the R-c lane's disposition of the README/STATUS
   dirt. Not a content edit.
7. **p3-t4synth-arm-1.md §4** (`69857c5`): P1–P4 gate "R-c landed — RB_CANARY_MAX 12" is
   unsatisfied (live RB 8; stop-datum; no R-c' landing) — card honestly parks; flag only,
   no edit needed from this lane.

## 4. Counts + verdict

- **Per-doc audits:** 7/7 (claims==stat all MATCH; 0 swept-sibling content beyond claimed
  files).
- **Cite-rot rows:** 7 (2 in `112a2f2`, 1 in `8b19ede`, 1 in `c84a08b`, 1 in `33f5fd5`,
  1 in `69857c5`, 1 ownership flag in `8b19ede`).
- **Cross-doc contradictions:** 0 hard (no delta conflicts, no wrong deltas); 1
  scope-conflation (menu 14/14: landed pre-R-c truth vs wake-cards' post-R-c arithmetic)
  and 1 stale HEAD-state claim set (public-facing trigger/dirt rows).
- **Verdict:** **ERRATA-FIRE-COMPLETE** — claims==stat all seven pass; no swept sibling
  content; no seat dispatched; no content edits fired (this lane wrote only this doc);
  7 stamps QUEUED for the integrator. Submodule gitlink `8369a016f` held; working tree
  untouched; sibling docs cited read-only.

*Claims==stat: docs/p3-wave-errata-1.md (1 file)*
