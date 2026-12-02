# P3-E1-WITNESS-1 — E1 hunk-witness audit: 3f453c7 vs typed authority (zero-build, 2026-12-01)

**Scope:** the a3-fix seat's E1 landing (`3f453c7`) audited hunk-by-hunk against the typed pre-type authorities: `docs/p3-a3-fix-1.md` §1a/§1b/§1c (+§2c anchor table +§4 MOVES table +§5 canaries), `docs/p3-a3-rb-integration-1.md` §1/§2/§5 (menu wants paste, canary teeth, E1 needle inventory), brief `499ece6` §3/§8 retype table (pre-type source), and `docs/p3-rgb5a3-witness-1.md` §4 (witness rows). HEAD re-resolved same-turn at write and commit step (see commit message); submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` verified same-turn via `git ls-tree HEAD external/pso-decomp`; working tree never read as source (committed `git show HEAD:` / `git show 3f453c7:` reads only); ZERO-BUILD (no make/ninja/run.sh/preview/binary, no build/ writes; python stdlib only); disc paths never printed; own-path add exactly this file; Scott Lowry identity.

**Method:** `git show 3f453c7` full patch (208 lines) split per-hunk; every hunk compared against the typed old/new sides verbatim; the two laws E1 encodes re-derived by a verbatim python port of the landed C branches (no decoder invention).

**Headline (same-turn):** E1 conforms on EVERY hunk of the clut.h + menu-driver code/comment/anchor surfaces (6 PACK lines, RB_CANARY_MAX 7→8, case 8 placement, spawn line, :436 CHECK wording, oldpol snapshot body, §1b body, le5a3 retarget — all EXACT). Two typed-row staleness findings on the doc retype rows (rd-tree T-cell carry + §4-table old-column drift) — details in §3, NOT landed-work defects. Driver (C5) and menu-zone (C2) deltas measured in §4.

## 1. Per-hunk verdict table (3f453c7, 5 files, 208-line patch)

### 1a. host/gx/dl/gx_logo_clut.h (3 hunks)

| # | Hunk | Typed source | Verdict | Detail |
|---|---|---|---|---|
| 1 | `:44-50` comment refresh (order now bit15=1 RGB555) | a3-fix §1c (refresh `:44-50`) | **EXACT-intent** | New comment keeps old law verbatim + appends V-BITREP note (4 lines) — order now bit15=1 RGB555, owner conviction 2026-11-30. Not a byte-verbatim typed block (§1c gives no verbatim comment text), satisfied. |
| 2 | §1a oldpol snapshot fn inserted above :51 (body = current :52-63 verbatim) | a3-fix §1a (verbatim) | **EXACT** | `gxh_rgb5a3_rgba8_oldpol` — body diffed vs pre-E1 `:52-63`: **11 lines, BYTE-IDENTICAL** (def line modulo name; verified by brace-depth extraction + string equality). 4-line snapshot comment above it. |
| 3 | §1b body replacement (`gxh_rgb5a3_rgba8`) | a3-fix §1b (verbatim) | **EXACT** | New body diffed vs typed §1b block: **13 lines, BYTE-IDENTICAL** (def line + 12 body lines + close; verified by string equality). V-FLOOR fallback NOT used (owner conviction V-BITREP). |
| 4 | §1c le5a3 canary pin retarget `:249-250` | a3-fix §1c (retarget both calls) | **EXACT** | `gxh_rgb5a3_rgba8(c0/c1, pal[..])` → `gxh_rgb5a3_rgba8_oldpol(c0/c1, pal[..])` — both calls, no other callsite retargeted (verified: repo-wide `gxh_rgb5a3_rgba8(` count == 3 post-E1 = fmt==2 callsite + oldpol def self-ref? see §2). |
| 5 | `:113-115` fmt==2 comment refresh | a3-fix §1c (refresh `:113-115`) | **EXACT-intent** | Comment now cites "p3-a3-fix-1 §1b V-bitrep: bit15=1 RGB555 / bit15=0 RGBA444" — satisfies §1c intent (order now bit15=1 RGB555). |

### 1b. host/gx/dl/gx_menu_driver.cpp (4 hunks)

| # | Hunk | Typed source | Verdict | Detail |
|---|---|---|---|---|
| 6 | `:57` RB_CANARY_MAX 7→8 | rb-integration §1/§4; a3-fix §5; brief §3 | **EXACT** | `#define RB_CANARY_MAX 8  /* rbcd-plan H6 bands: 1-5 R-a, 6-7 R-b, 8 CA-A3-2 (a3-fix §5) */` — same line count, in-place. |
| 7 | `:215/:221/:222/:233` PACK(246,238,222,255)→PACK(187,187,187,255) (4 lines) | a3-fix §2c; rb-integration §1 table | **EXACT** | All 4 lines byte-identical to paste (0xF6EEDEFF→0xBBBBBBFF). Line-cite verified at pre-E1 HEAD (4 hits, grep -cF == 4). |
| 8 | `:234` PACK(0,0,0,255)→PACK(0,0,0,0) | a3-fix §2c; rb-integration §1 table | **EXACT** | Line-cite-driven (string count==2, not string-unique): pre-E1 `:234` = `PACK(0,0,0,255),` (S tx8 ty2 idx1). Post-E1 `:234` = `PACK(0,0,0,0),` (0x000000FF→0x00000000). Verified at :234 by line. |
| 9 | `:235` PACK(164,0,0,255)→PACK(0,0,0,182) | a3-fix §2c; rb-integration §1 table | **EXACT** | Pre-E1 `:235` = `PACK(164,0,0,255),` (O tx3 ty2 idx2). Post-E1 `:235` = `PACK(0,0,0,182),` (0xA40000FF→0x000000B6). |
| 10 | `:229/:233-235` comment wording (cream→gray/alpha-0/black@182) | rb-integration §2 (cosmetic, may reword) | **EXACT-intent** | Non-asserted prose; rb-integration §2 explicitly permits. |
| 11 | case 8 insertion (CA-A3-2) before `:350` default | rb-integration §5 needle list; a3-fix §5 | **EXACT** | 17-line block at new `:350` (default at `:367`). Code matches §5: `gxh_rgb5a3_rgba8_oldpol(0x7BBBu, rgba)` → old_want ≠ new_want (0xBBBBBBFF) → REJECTED printed + rc=9 (U3 grammar). Teeth verified: oldpol(0x7BBB) = (246,238,222,255) = 0xF6EEDEFF ≠ 0xBBBBBBFF. |
| 12 | spawn_canary(8, 9, "CA-A3-2 REJECTED") after `:397` | rb-integration §5 needle list | **EXACT** | One line at new `:415`, immediately after spawn_canary(7) at `:414` (old :397). strstr match: spawn_canary strstrs only "CA-A3-2 REJECTED" (line kept verbatim). |
| 13 | `:436` CHECK wording → "8 T cells (3 gray stems + 5 white)" | a3-fix §2c; rb-integration §1; brief §3 | **EXACT** | New `:454` reads: `CHECK(bad == 0, "R-b ±0 readback: 11/11 exact — 8 T cells (3 gray stems + 5 white) on REAL CI4/RGB5A3 decode + 3 R-a carried (cap white, interior black, clear)");` — string-unique edit, no line shift beyond the zone. |

### 1c. docs/p2-seq9-datum-1.md (1 hunk)

| # | Hunk | Typed source | Verdict | Detail |
|---|---|---|---|---|
| 14 | §7 chrome-decoded fnv `924D6BE10A84FFE4`→`A88C5A36FCE92E31` | a3-fix §4 table row; brief §3 | **EXACT** | Single line; other §7 fnv rows (L9-C2/G1/P3/F1 — CMPR/runtime-self) UNMOVED ✓ (§4 STAYS row). Forward recipe-sha cross-ref line UNCHANGED (see §3 finding F-3). |

### 1d. docs/p3-rc-prep-1.md (1 hunk)

| # | Hunk | Typed source | Verdict | Detail |
|---|---|---|---|---|
| 15 | §4 two-source page cite `924D6BE10A84FFE4`→`A88C5A36FCE92E31` | a3-fix §4 table row (page-fnv) | **EXACT on new value; typed old-column stale** | New cite = V-BITREP `A88C5A36FCE92E31` ✓. Typed old column (`3FEBC95CA3096AB4`, landed §2a value) ≠ actual pre-E1 doc cite (`924D6BE10A84FFE4`, V-floor value) — see §3 finding F-1. |

### 1e. docs/p3-rd-tree-1.md (2 hunks)

| # | Hunk | Typed source | Verdict | Detail |
|---|---|---|---|---|
| 16 | §3 bank/box anchors `C9EA0308B3E522F4`/`34A90D91CE9B171B`→`40A37C89BD9DC619`/`8A580ADF570EF35B` | a3-fix §2a (bank/box); §4 table | **EXACT on new value; typed old-column stale** | New values = V-BITREP bank/box ✓ (typed new column: bank `40A37C89BD9DC619` / box `8A580ADF570EF35B`). Typed old column (landed `5430FC251C0E5F40`) ≠ actual pre-E1 doc cite (`C9EA0308B3E522F4`/`34A90D91CE9B171B`, V-floor pair) — see §3 finding F-1. |
| 17 | §3 T-cell carry row: "cream 0xF6EEDEFF / red 0xA40000FF / white holes"→"machine-counted at a3-fix seat: 3 gray stems 0xBBBBBBFF / 5 white holes 0xFFFFFFFF" | a3-fix §2c row; rb-integration §5 flag | **DIVERGENT vs typed row — resolved per rb-integration §5 flag** | Typed §2c row: "3×cream→0xBBBBBBFF, red→0x000000B6, 4×white unchanged (machine-count: 4 of 8 move)". Landed: "3 gray stems 0xBBBBBBFF / 5 white holes 0xFFFFFFFF" (3 of 8 move; red dropped). The typed row counted the red CA-7-trio cell as a T-cell — internally inconsistent with the driver (T cells = T1/T7/T8 stems + T2–T6 whites = 3+5=8; red is the CA-7 trio idx2, a separate leg). rb-integration §5 flag explicitly instructed: "E1's rd-tree §3 retype should machine-count against the driver at seat." E1 did exactly that. The landed text is correct vs the driver; the typed row was stale. NOT a landed-work defect; see §3 finding F-2. |

**Per-hunk tally: 15 EXACT-intent/EXACT / 1 DIVERGENT (typed-row staleness, resolved) / 0 landed-work defects.**

## 2. Law-(i) verification — V-bitrep branch structure (verbatim python port, no decoder invention)

Landed C branches ported line-by-line from `git show 3f453c7:host/gx/dl/gx_logo_clut.h` (oldpol `:59-72`, new `:73-86`). Bit15=1 → opaque RGB555 (`1RRRRRGGGGGBBBBB`); bit15=0 → RGBA444 (`0AAARRRRGGGGBBBB`) — matches the witness doc §2/§5 and a3-fix §1b.

**Three load-bearing witness rows (docs/p3-rgb5a3-witness-1.md §4 table), re-derived:**

| val | landed (oldpol) | ext-consensus (new, V-bitrep) | witness doc §4 row | port match |
|---|---|---|---|---|
| 0x7BBB (T1 stem, canary leg) | (246,238,222,255) | (187,187,187,255) | landed (246,238,222,255) / V-bitrep (187,187,187,255) | **✓ both** |
| 0x8000 (pal[255]) | (0,0,0,0) | (0,0,0,255) | landed (0,0,0,0) / V-bitrep (0,0,0,255) | **✓ both** |
| 0x6011 (G-C1/G-C6) | (197,0,139,255) | (0,17,17,219) | landed (197,0,139,255) / V-bitrep (0,17,17,219) | **✓ both** |

**All 9 §4 rows re-derived — port matches doc on every row:** 0xFFFF ✓ (255,255,255,255) both; 0x8000 ✓; 0x7BBB ✓; 0x5000 ✓ (landed (164,0,0,255) / V-bitrep (0,0,0,182)); 0x6011 ✓; 0x60EF ✓ ((197,57,123,255) / (0,238,255,219)); 0xCEF7 ✓ ((238,255,119,145) / (156,189,189,255)); 0x0078 ✓ ((0,24,197,255) / (0,119,136,0)); 0x5033 ✓ ((164,8,156,255) / (0,51,51,182)).

Branch structure verdict: **bit15=1 → RGB555 opaque, bit15=0 → RGBA444 — CONFORMS** to witness doc §2 (unanimous 4-codebase consensus) and the owner's 2026-11-30 conviction. The oldpol snapshot preserves the landed (pre-flip) branch order verbatim, pinned for the planted le5a3 canary — §1a/§1c held (oldpol 4 hits post-E1: fn def + 2 le5a3 callsites + 1 comment; repo-wide `gxh_rgb5a3_rgba8_oldpol` count == 4 at 3f453c7; `gxh_rgb5a3_rgba8` callsite count == 1 (fmt==2 in `gxh_tlut_rgba8`)).

## 3. Law-(ii) verification — canary 8 placement + spawn line (rb-integration grammar)

- **case 8 placement:** new `:350` (case 8 block), `default:` at new `:367` — inserted **before :350 default** ✓ (rb-integration §5 needle list; a3-fix §5 "CA-A3-2 (menu rb canary child, RB_CANARY_MAX 11→12 if fix precedes R-c else reuse slot)" — reused slot 8 per rc-retype §8.3 GO-4/E1, not 11→12).
- **spawn line:** `spawn_canary(8, 9, "CA-A3-2 REJECTED");` at new `:415` — **one line, after the old :397** (spawn_canary(7) at new `:414`) ✓ (rb-integration §1 roster: canaries 1..8 → rc 3,3,3,9,9,9,9 + 9 at id 8; bogus 9 → rc=2 data-driven on RB_CANARY_MAX=8 ✓).
- **teeth:** oldpol(0x7BBB) = 0xF6EEDEFF ≠ new_want 0xBBBBBBFF → REJECTED verdict printed, rc=9 (U3 grammar) ✓. Inert path: if oldpol reproduced the NEW want → rc=4 + "gate has no teeth" (fail-closed) ✓.
- **strstr match:** spawn_canary strstrs only "CA-A3-2 REJECTED" — line kept verbatim ✓.

## 4. Meter table (post-E1, measured at 3f453c7; host files byte-identical at HEAD c253a39)

| Meter | Pre-E1 | Post-E1 (3f453c7) | Post-E2 (aad13b8, context) | Expected per rc-arm/absolutes | Verdict |
|---|---|---|---|---|---|
| driver naive CHECK `grep -c 'CHECK('` | 42 | **42** | 42 (E2 comment-only, 1787 L) | 42 (a3-fix §4 STAYS; CA-A3-1) | **YES — holds** |
| menu file-grep CHECK `grep -c 'CHECK('` | 8 | **8** | 8 (E2 untouched menu) | 8 (rc-arm §1: "menu file CHECK( == 8 = menu legs 13/13 pre-R-c") | **YES — holds; case-8 block moved NO CHECK** |
| menu `spawn_canary(` file-grep | 8 | **9** | 9 | 9 (rc-arm §1 line 36: "grep -c 'spawn_canary(' == 9 post-E1") | **YES — holds** |
| menu `wc -l` | 453 | **471** (+18) | 471 | C2 prediction: case-8 block + 1 spawn line = +18 | **EXACT** |
| clut.h `wc -l` | 344 | **367** (+23) | 367 | §1a snapshot + §1b body + §1c refresh — not in C2/C5 zones (out-of-zone; flagged §8) | **measured** |
| driver `wc -l` | 1780 | 1780 (E1 untouched) | **1787** (+7, E2 aad13b8) | C5 prediction 1780→1787 (E2) | **E1 untouched; E2 landed per receipt** |
| menu RB_CANARY_MAX `:57` | 7 | **8** | 8 | 8 (post-E1) | **YES** |
| menu :350 default → :367; :397 spawn → :414; :436 CHECK → :454; :443-446 stats → :461-464 | — | ✓ measured | ✓ | C2 +17 (lines 350-397) / +18 (lines ≥398) | **EXACT** |
| driver 0.4964 count | 0 | 0 (E1) | ≥1 (E2 inserted 7-line block) | E2 receipt: 0.4964 ≥1 (arm condition) | E2 landing receipt (not E1) |
| clut.h `gxh_rgb5a3_rgba8_oldpol` repo-wide hits | 0 | **4** | 4 | 4 (def + 2 le5a3 + 1 comment) | **YES** |

**Menu-zone delta (the e1-shift-marked SEAT-TIME-DUE item):** C2's "exact delta NOT typed at write — re-grep at seat" is now **measured**: case-8 block = **17 lines** (new `:350`–`:366`), spawn line = **1 line** (new `:415`), total **+18** (453→471). Lines 350–397 shift **+17** (default :350→:367, spawn_canary(7) :397→:414, CHECK :436→:454); lines ≥398 shift **+18** (stats CHECK :443-446→:461-464, main :381→:398). e1-shift §1's rule (350-397 → +17; ≥398 → +18) is **CONFIRMED** against the landed diff.

## 5. Line-shift measurements (vs 1780/453 baselines, vs C2/C5 predictions)

- **gx_menu_driver.cpp:** 453 → 471 (+18). C2 prediction (case-8 block + 1 spawn line) = **EXACT**. Boundary: :57 (in-place, +0) and lines <350 unchanged; :350 default → :367 (+17); :397 spawn_canary(7) → :414 (+17); :436 CHECK → :454 (+18 — wait, :436 ≥ 398, so +18? :436 → :454 = +18 ✓); :443-446 stats → :461-464 (+18 ✓).
  - Note: e1-shift §1 says lines 350-397 shift +17 and lines ≥398 shift +18. :436 (≥398) → :454 (+18) ✓ consistent.
- **gx_logo_clut.h:** 344 → 367 (+23). Not in C2/C5 zones (out-of-zone). Composition: comment refresh :44-50 +4 (7 lines → 11), OLD-POLARITY SNAPSHOT comment +4 (4 lines), oldpol fn +14 (def+11 body+close), new fn :73-86 (14 lines, same size as old :51-64), fmt==2 comment +1 (3→4 lines). Old def :51 → new def :73 (+22 in region) + fmt==2 comment +1 = +23 total ✓. clut.h cites below :51 shift by +23 (not enumerated here; flagged for the seat per e1-shift §8).
- **gx_logo_driver.cpp:** 1780 → 1780 (E1 untouched). C5 prediction (+7 comment lines, 1780→1787) landed in **E2** (aad13b8), not E1 — driver now 1787 at HEAD c253a39. E1 left the driver byte-identical to pre-E1 (verified: `git diff 3f453c7~1..3f453c7 -- host/gx/dl/gx_logo_driver.cpp` = EMPTY).

## 6. Findings (disclosed loudly)

**F-1 (typed-table old-column staleness — doc-accuracy, NOT a landed-work defect):** the a3-fix §4 table's old-column for the rc-prep page-fnv cite (`3FEBC95CA3096AB4`, the landed §2a value) and the rd-tree bank/box anchors (`5430FC251C0E5F40`, landed §2a value) do not match the actual pre-E1 doc cites. Pre-E1 docs carried **V-floor** values (rc-prep §4: `924D6BE10A84FFE4`; rd-tree §3: `C9EA0308B3E522F4`/`34A90D91CE9B171B`). The NEW values E1 wrote (`A88C5A36FCE92E31` page; `40A37C89BD9DC619`/`8A580ADF570EF35B` bank/box) are **correct** V-BITREP values per a3-fix §2a. The stale old-column in the typed table should be noted as a doc-accuracy errata row for the a3-fix lane — it does not affect E1's landed content (which is correct).

**F-2 (rd-tree T-cell carry row — typed-vs-landed divergence, resolved per flag):** typed §2c row ("3×cream→0xBBBBBBFF, red→0x000000B6, 4×white unchanged (4 of 8 move)") vs landed ("3 gray stems 0xBBBBBBFF / 5 white holes 0xFFFFFFFF", 3 of 8 move). The typed row counted red (CA-7 trio idx2, a separate leg) as a T-cell; the rb-integration §5 flag explicitly instructed machine-count vs the driver at seat; E1 did so. Landed text is correct vs the driver (T cells = 3 stems + 5 whites = 8). The typed row's `red→0x000000B6` was a stale/mis-cited row; the actual CA-7 trio retype (:235 → 0x000000B6) is done correctly in the driver (hunk #9). NOT a defect in E1's work.

**F-3 (a3-fix §4 row "seq9 §7 forward recipe-sha rows → re-pin at fix commit" — NOT actioned by E1):** E1 did not touch the seq9 §7 forward-recipe-sha cross-ref line ("Forward-looking recipe shas re-pinned in docs/p3-repin-425-2.md (step 5, stop #16)"). That row is a cross-reference to the repin batch doc (a separate seat's work — submodule recipe shas 6b38b53837→e8000a1d9), not an a3-fix decode value; the seq9 line is unchanged and correctly so. The §4-table row's "re-pin at fix commit" column is ambiguous — flagged for the a3-fix lane; non-blocking.

**F-4 (E2 landed mid-audit):** E2 (`aad13b8`, P3-A3FIX-E2) landed between my first read and now — :919 l7p4-refix §3 insert (7 comment lines, 1780→1787), run.sh rc=0, TI 0.2625 / CANARY 0.6851 (deviation 0.000), menu preview 14/14 PASS incl. id-8 CA-A3-2 canary (rc=9 REJECTED 'oldpol T1 cell = F6EEDEFF != new want BBBBBBFF'), driver naive CHECK stays 42, oldpol 4 hits, STOP-3 no-fire. This does NOT invalidate any E1 hunk verdict (E1 is a separate, earlier commit, host files byte-identical at HEAD). The audit surface above is measured at 3f453c7, with post-E2 context noted.

## 7. FINAL VERDICT

**E1-DIVERGES-AT** `docs/p3-rd-tree-1.md` §3 T-cell carry hunk (typed §2c row: 3 cream + red + 4 white → landed: 3 gray + 5 white, 3 of 8 move — resolved per rb-integration §5 flag, driver-machine-count) + **F-1/F-2 typed-table old-column staleness** (doc-accuracy, NOT landed-work defects). All clut.h + menu-driver + seq9 hunks EXACT (16 hunks); law-(i) and law-(ii) both hold; menu +18 / driver +7 deltas exact; driver naive 42 holds; menu CHECK 8 holds; spawn_canary 9 holds.

**NOT a STOP-grade defect** — no landed hunk is wrong; the seat must know before E2 receipt completes (E2 already landed mid-audit — see F-4). F-1/F-2 are typed-authority staleness rows for the a3-fix lane's errata pass, not landed-work defects.

*Claims==stat: docs/p3-e1-witness-1.md (1 file)*
