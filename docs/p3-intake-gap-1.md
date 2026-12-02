# P3-INTAKE-GAP-1 — intake-card gap sweep: seat queue arm-card completeness (docs only, ZERO-BUILD)

**Write-step HEAD `281f4a5`; commit-step HEAD recorded in the commit message** (`git rev-parse HEAD` re-resolved same-turn — HEAD moved `281f4a5` → `7b8cd6c` → `f2d979d` → `15b15bb` during this sweep, all docs-only sibling commits; one in-flight sibling lane (a3-fix E2) has `host/gx/dl/gx_logo_driver.cpp` modified in the worktree — never read as source, never touched). Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` HELD (`git ls-tree HEAD -- external/pso-decomp` same-turn; checkout never touched; era reads object-level only). Repo `/Users/scott/Hermes/pso-metal`, branch main. All cited shas `git merge-base --is-ancestor <sha> HEAD` YES same-turn at the inventory HEAD (list in §4). Disc paths never printed; local_assets path-class only. ZERO-BUILD: no build/test/run anywhere. Own-path add of this one doc only; never -A/amend/push; Claims==stat one file; Scott Lowry identity.

Law (seat lanes must type from cards, never from a bare presheet): every rung in the seat queue must have a complete card triple (seat brief + consolidate/checklist + arm card) **BEFORE its turn**. This doc is the gap ledger. Banked post-§8 rows (T6b/T7/T8/T9a/T9b) are serial cite-only per `334e77e` §4 — no pack dispatch row; a gap there is still a named GAP row.

Universal stop-grammar source (every rung): `docs/p3-wake-pack-1.md` header (`2230ba3`) — "any precondition mismatch ⇒ no typing, ONE stop-datum commit citing the failing grep verbatim, revert per stop-1/stop-3 grammar — landing commit or stop-datum, no third outcome" — plus `docs/p3-race-errata-1.md` (`9b7a105`) commit law (explicit pathspec, latest own-path commit authoritative). Per-rung stop sources named per row.

---

## §1 — Per-rung inventory (wake-pack §9.2/§9.3 order)

Columns: **brief sha** (tip = `git log -1 --format='%h %s' -- <path>` at write-step HEAD, plus the rev sha the wake-pack row cites) · **checklist** (tip + wake-pack row cite) · **arm card** (path / status / own-path landing sha) · **meter-ledger row** (docs/p3-meter-ledger-1.md) · **stop-grammar source** · **GAP**.

| rung | brief sha | checklist sha | arm card | meter-ledger row | stop-grammar source | GAP |
|---|---|---|---|---|---|---|
| a3-fix (E1 LANDED `3f453c7`; E2 pending) | `499ece6` (row 2: `499ece6` over `fe104dc`/`c620ec4`) | `5913b8b` (row 2: `5913b8b` over `5721795`) | **FILLED** `docs/p3-a3fix-arm-1.md` @ `4917411` (ARM-2 over `9f67daf`); 40 lines @HEAD | row 2: hg3 63→63 (64); menu 13/13; frames 24/24·37/37 | `docs/p3-a3fix-intake-1.md` `dd560ff` §4 stops 1–11 + stop-12 (pin-change watch); `5913b8b` §1 branch B | none (trigger met mid-sweep: E1 landed — RB_CANARY_MAX 8 @`:57` verified same-turn; R-c armed by `10ee3ac`) |
| R-c | `935b38a` (row 3: `935b38a` over `6c4dbda`) | `7280ea9` (row 3: `7280ea9` over `a28f2e1`/`a875759`) | **FILLED** `docs/p3-rc-arm-1.md` @ `10ee3ac`; 40 lines @HEAD | row 3: menu 13→14; RB_CANARY_MAX 11→12; hg3 63 (64) | rb-integration §6 stop-1; `5913b8b` §1 branch F (R-c stopped ⇒ parked); `dd560ff` §2/§4 stop-12 | none |
| T2 | `49c7d30` (row 4: `49c7d30`) | `acaa1ca` (row 4: `acaa1ca` over `c4024e3`) | **FILLED** `docs/p3-t2-arm-1.md` @ `25ed29d`; 39 lines @HEAD | row 4: hg3 63 (64); menu 14; glue fnv MOVE | t2 §9.5 (stop-1 discharged / stop-2 superseded; stops 3–7 stand); `ca63288` CLEAR precheck | none |
| T3 | `e8a591a` (row 5: `e8a591a` over `abb0be2`/`9e69f49`) | `ee048ac` (row 5: `ee048ac` over `429503c`) | **FILLED** `docs/p3-t3-arm-1.md` @ `2e7eae8`; 51 lines @HEAD | row 5: hg3 63→66 (67); g9_log 256→512 | t23 §5 stop-1 (`docs/p3-t23-intake-1.md` `8fd4047`); t3 brief §5 hg3 collision detector | none |
| brand-knob (BK) | `6e2c02d` (row 6: `6e2c02d` over `731c463`) | `cca138c` (row 6: `cca138c` over `362bb37`) | **FILLED** `docs/p3-bk-arm-1.md` @ `521b458` + disclosure `8d96e57`; 48 lines @HEAD | row 6: hg3 66 (67); driver 42 stays 42; sega/non-sega byte-ident | sheet stop-1; stop-8 re-grep duty (a3-fix E2 :919); `t45b` stop-5 (preview.sh T4-first branch); `dd560ff` §2/§4 stop-12 | **INCIDENT row** — 521b458 stat 3 files vs Claims "1 file" (see §3) |
| T6a | `d2d7d36` (row 7: `d2d7d36` over `9d68c8e`/`fe104dc`) | `1553b51` (row 7: `1553b51` over `4d1be61`) | **FILLED** `docs/p3-t6a-arm-1.md` @ `877ce8e`; 55 lines @HEAD | row 7: hg3 66 (67); gx_dl.mk link rows move | t6a seat brief §5 stop-1/stop-3/stop-8 (intake §5); `4d1be61` stop-datum | none (card landed `877ce8e` during this sweep — was untracked at draft) |
| T4-synth-subset | `765c2b6` (row 8: `765c2b6` over `2d1398b`) | `3818bf5` (row 8: `3818bf5`) | **FILLED** `docs/p3-t4-arm-1.md` @ `b8ff685`; 37 lines @HEAD | row 8: hg3 66 (67); k4 new TBC; preview.sh +title subjects | t4 brief stop-1/B2 (T2+T3 landed); stop-11 (SG-1 era re-extract pin-flag); stop-9 (synth-subset ONLY) | none |
| T5-capture | `73a430e` (row 9: `73a430e` over `9e937b8`) | `3818bf5` (row 9: `3818bf5`, shared with row 8) | **FILLED** `docs/p3-t5-arm-1.md` @ `08a9ab2`; 36 lines @HEAD | row 10: hg3 66 (67); k4 + 1-2; GX_TITLE_EXIT | t5 brief §5 stop-1 (zero capture bytes committed); stop-9 era-art gate (Title_eng 0) | none |
| T6b (banked) | `1fe277b` (§9.3: `5c9f4db` + `fd16fac` + `88e4c48` + `1fe277b`) | `1b2d13b` (§9.3: `1b2d13b`) | **FILLED** `docs/p3-t6b-arm-1.md` @ `215d524` + disclosure `281f4a5`; 40 lines @HEAD | row 12: hg3 66+n286 → 70+n286 (71+n286); +4 CHECKs | card stop-1 (T6a unlanded); stop-4/5 (typed-form slip branch D); stop-7 (intake naive grep); stop-9 (ladder7 drift); stop-11/12 (pump under host/gx); stop-13 (body unread); stop-14 (pin move); `dd560ff` §2/§4 stop-12 | **INCIDENT row** — 215d524 stat 2 files vs Claims "1 file" (see §3) |
| T7 (banked) | `e13b9ca` (§9.3: `e5adf7e` + `e13b9ca`) | `83c2d61` (§9.3, shared T78) | **FILLED but lane-end law breach** `docs/p3-t7-arm-1.md` — committed via 521b458 sweep (not own-path); 50 lines @HEAD | row 13: hg3 70+n286 → 80+n286 (81+n286); +10 | t7 brief §2 P1/P2 (stop-1 stacked-after); stop-6 (P3); stop-11 (host/gx hits); stop-5 (pre-w33 press); `dd560ff` §2/§4 stop-12 | **GAP row** — own-path commit never landed; landing sha = 521b458 (swept); disclosure `8d96e57` + `afa5fff` + `2772a0e` |
| T8 (banked) | `5916d96` (§9.3: `4067bca` + `5916d96`) | `83c2d61` (§9.3, shared T78) | **FILLED but lane-end law breach** `docs/p3-t8-arm-1.md` — committed via 215d524 sweep (not own-path); 52 lines @HEAD | row 14: hg3 80+n286 → 88+n286 (89+n286); +3/+3/+2; L9-1 roster 26→22 | t8 stop-1 (T6b/T7 unlanded); stop-7 (pmf desugar); stop-11 (host/gx); `dd560ff` §2/§4 stop-12 | **GAP row** — own-path commit never landed; landing sha = 215d524 (swept); disclosure `281f4a5` + `2772a0e` |
| T9a (banked) | `b14dbad` (§9.3: `76ec006` + `b14dbad`) | `ee0a191` (§9.3: `ee0a191`) | **FILLED but lane-end law breach** `docs/p3-t9a-arm-1.md` @ `f2d979d` — committed via 432-prescreen-1 sweep (not own-path); 49 lines @HEAD | row 15: hg3 88+n286 → 93+n286 (94+n286); +5; T8c G-8 retarget | card stop-1 (T6b+T7+T8 landed); stop-3 (needle variant); stop-4 (synth-epi pair absent); stop-12 (pin move); 286-flip STOP (T9b precondition) | **GAP row** — own-path commit never landed; landing sha = f2d979d (swept); **claims≠stat incident NOT yet disclosed** (see §3) |
| T9b (banked) | `2c22284` (§9.3: `2c22284`, PARTIAL@cap) | `ee0a191` (§9.3: `ee0a191`) | **ABSENT** — no `docs/p3-t9b-arm-1.md` doc exists (no path, no file, no commit) | **none** (banked post-§8, not carried in the ledger table; §9.3 serial cite-only) | card stop-1 (286 CODE landed); card stop-3; census stop-5; stop-4 (supply-gate §6); stop-11 (pump under host/gx); card grammar stops 1–9 | **GAP row** — arm card doc never authored (see §2) |

**Summary**: 13 rungs inventoried. All 13 have a brief + checklist at HEAD (T9b brief is PARTIAL@cap — see note). **12 of 13 have an arm card present at HEAD** (T9b does not). 4 rows have GAP rows: T7, T8, T9a (lane-end law breach via sweep commits, content intact — T7/T8 disclosed, T9a undisclosed) and T9b (card entirely absent). 3 rows have claims≠stat incidents: BK (521b458), T6b (215d524), T9a (f2d979d) — two lane-disclosed, one NOT disclosed yet.

Note on T9b brief: `2c22284` is PARTIAL@cap with §12 drift rows (v8 LANDED mid-lane ⇒ waiver datum now `93f0e5fa…`; [post-v8] re-anchor seat-time-due; `vi_branch.mk` ABSENT ⇒ v9 leg PARTIAL; T9a brief landed mid-lane; k4 receipts ABSENT — STOP-not-fabricate). The T9b card (when authored) must carry the same PARTIAL/drift state, not a clean GO.

Note on T9a card: `docs/p3-t9a-arm-1.md` at `f2d979d` cites brief `76ec006` (tip `b14dbad`) and checklist `ee0a191`, says RE-RESOLVE-AT-WAKE — do not dispatch past that row without re-verify.

---

## §2 — GAP rows (exact doc the next wake needs)

| # | rung | gap | exact doc the next wake needs |
|---|---|---|---|
| G1 | T9b | Arm card `docs/p3-t9b-arm-1.md` ABSENT — no file, no commit, no doc; wake-pack §9.3 TBD-verify gap | Authored + committed arm card `docs/p3-t9b-arm-1.md` (same shape: paste-ready GOAL, §1 trigger verify, §2 prior-state, §3 dispatch, §4 abort rows, PRE-INKED, PARTIAL/drift carried verbatim from `2c22284` §12) — or a recorded "banked row, serial cite-only" disposition per `334e77e` §4. **T9b must NOT be dispatched past §12 drift rows without re-verify** (serial cite-only; T9a green ⇒ T9b arm is a SEPARATE next-wake) |
| G2 | T7 | Arm card committed via 521b458 sweep (not own-path) — lane-end law breach; content legitimate, intact | No doc owed beyond the existing disclosure (`8d96e57` + `afa5fff` + `2772a0e`); a clean own-path re-land of `docs/p3-t7-arm-1.md` is owed by the T7 lane (latest own-path commit = authoritative per `afa5fff`) — do NOT re-add here |
| G3 | T8 | Arm card committed via 215d524 sweep (not own-path) — lane-end law breach; content legitimate, intact | No doc owed beyond the existing disclosure (`281f4a5` + `2772a0e`); a clean own-path re-land of `docs/p3-t8-arm-1.md` is owed by the T8 lane — do NOT re-add here |
| G4 | T9a | Arm card committed via f2d979d sweep (not own-path) — lane-end law breach; content legitimate, intact; claims≠stat incident NOT yet disclosed | No doc owed beyond a disclosure commit owed by the 432-prescreen-1 lane (or a T9a-lane own-path re-land per `afa5fff` landing-sha law) — do NOT re-add here |

---

## §3 — Fresh arm-card cross-check (commits since 2026-12-01 15:00, resolved via `git log --oneline --since '2026-12-01 15:00' -- 'docs/p3-*-arm-1.md'`)

| commit | card | stat (`git show --stat`) | Claims line (message) | verdict |
|---|---|---|---|---|
| `2e7eae8` (15:26) | t3-arm-1 | 1 file, 51 insertions | "docs/p3-t3-arm-1.md (1 file)" | ✓ MATCH |
| `521b458` (15:34) | bk-arm-1 | **3 files** (bk-arm-1 46 + eyeball-pack-1 165 + t7-arm-1 50) | "docs/p3-bk-arm-1.md (1 file)" | **✗ MISMATCH** — disclosed by `8d96e57` + `afa5fff`; docs stand, landing shas assigned (bk-arm-1 @ 521b458; t7-arm-1 @ 521b458) |
| `8d96e57` (15:40) | bk-arm-1-disclosure | 1 file, 2 insertions | "docs/p3-bk-arm-1.md (1 file)" | ✓ MATCH |
| `215d524` (15:50) | t6b-arm-1 | **2 files** (t6b-arm-1 40 + t8-arm-1 52) | "docs/p3-t6b-arm-1.md (1 file)" | **✗ MISMATCH** — disclosed by `281f4a5` + `2772a0e`; docs stand, landing shas assigned (t6b-arm-1 @ 215d524; t8-arm-1 @ 215d524) |
| `afa5fff` (15:51) | race-errata-2 (not an arm card) | 1 file, 43 insertions | **no Claims==stat line** (integrator disclosure) | ✗ note — Claims==stat line absent (disclosure-only commit; not a repair here) |
| `877ce8e` (~15:52) | t6a-arm-1 | 1 file, 55 insertions | "docs/p3-t6a-arm-1.md (1 file)" | ✓ MATCH |
| `281f4a5` (~15:52) | t6b-arm-1-disclosure | 1 file, 2 insertions | "docs/p3-t6b-arm-1.md (1 file)" | ✓ MATCH |
| `7b8cd6c` (~15:53) | section9-fill-tracker-1 (not an arm card) | 1 file, 49 insertions | "docs/p3-section9-fill-tracker-1.md (1 file)" | ✓ MATCH |
| `2772a0e` (~15:55) | race-errata-2-append (not an arm card) | 1 file, 9 insertions | **no Claims==stat line** | ✗ note — Claims==stat absent (disclosure-append commit; not a repair here) |
| `f2d979d` (~15:58) | 432-prescreen-1 | **2 files** (432-prescreen-1 84 + t9a-arm-1 49) | "docs/p3-432-prescreen-1.md (1 file)" | **✗ MISMATCH** — t9a-arm-1 swept; **NOT yet disclosed** (2772a0e covers 215d524 only); landing sha = f2d979d |

Existence + non-empty at the inventory HEAD (`git show HEAD:<path>`, HEAD `f2d979d` at inventory):

| card | HEAD lines |
|---|---|
| `docs/p3-a3fix-arm-1.md` | 40 ✓ |
| `docs/p3-rc-arm-1.md` | 40 ✓ |
| `docs/p3-t2-arm-1.md` | 39 ✓ |
| `docs/p3-t3-arm-1.md` | 51 ✓ |
| `docs/p3-bk-arm-1.md` | 48 ✓ |
| `docs/p3-t4-arm-1.md` | 37 ✓ |
| `docs/p3-t5-arm-1.md` | 36 ✓ |
| `docs/p3-t6a-arm-1.md` | 55 ✓ |
| `docs/p3-t6b-arm-1.md` | 40 ✓ |
| `docs/p3-t7-arm-1.md` | 50 ✓ |
| `docs/p3-t8-arm-1.md` | 52 ✓ |
| `docs/p3-t9a-arm-1.md` | 49 ✓ (committed @ f2d979d, swept — see §3) |
| `docs/p3-t9b-arm-1.md` | **ABSENT entirely** — GAP G1 |

---

## §4 — Cited shas ancestor-verified same-turn (`git merge-base --is-ancestor <sha> HEAD` at the inventory HEAD `f2d979d`, re-verified same-turn before commit)

`499ece6 5913b8b 4917411 935b38a 7280ea9 10ee3ac 49c7d30 acaa1ca 25ed29d e8a591a ee048ac 2e7eae8 6e2c02d cca138c 521b458 8d96e57 d2d7d36 1553b51 765c2b6 3818bf5 73a430e 08a9ab2 b8ff685 1fe277b 1b2d13b 215d524 e13b9ca 83c2d61 5916d96 b14dbad ee0a191 2c22284 877ce8e 281f4a5 f2d979d 3f453c7 2772a0e` — all YES. `93f0e5fa` = waiver-LAW value, never ancestor-claimed. `2230ba3` (wake-pack header cite) and `9b7a105` (race-errata cite) ancestor YES at this HEAD.

---

## §5 — Notes / disclosures

- Working tree at inventory (HEAD `15b15bb` at last re-resolve): untracked `build/bringup/ build/gxdl/ build/gxwindow/ build/input/ build/vi_branch/ scratch/ docs/p3-canary-ladder-1.md docs/p3-rc-t2-arm-refresh-1.md`; `M host/gx/dl/gx_logo_driver.cpp` (a3-fix E2 in flight by a sibling lane — never read as source, never touched); staged `D docs/p3-t9a-arm-1.md` (sibling T9a lane's staged deletion — never touched); `git status --porcelain | grep -c '^ M'` == 1 (the in-flight E2 edit, not a commit). Never read as source.
- **Mid-sweep landing:** `3f453c7` P3-A3FIX-E1 (SEAT 2, a3-fix) LANDED during this sweep — RB_CANARY_MAX 7→8 @`:57` (verified same-turn at HEAD `f2d979d`: 8; driver CHECK 42 naive). The a3-fix row is no longer "running"; E2 (comment-only diff at :919 + print values) is pending. R-c (row 3) armed via `10ee3ac`.
- **Mid-sweep landing:** `f2d979d` P3-432-PRESCREEN-1 swept `docs/p3-t9a-arm-1.md` into its stat (2 files vs Claims "1 file") — claims≠stat incident #4, **NOT yet disclosed** (2772a0e covers 215d524 only). Docs stand; landing sha = f2d979d.
- This sweep did NOT repair, re-land, or re-add any card. Incidents are disclosed, not repaired (G2/G3/G4). T9b gap is named, not papered over.
- Sibling lanes land doc commits in real time; every sha here was re-resolved same-turn. If HEAD moves before commit, the commit message records both the write-step and commit-step shas.

No -A, no amend, no push, no kanban, no builds; Scott Lowry identity; disc paths never printed; local_assets path-class only. Claims==stat: docs/p3-intake-gap-1.md (1 file).
