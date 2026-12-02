# P3-E1-SHIFT-1 — E1/E2 landing anchor-shift PRE-COMPUTE (pre-typed, ZERO-BUILD, 2026-12-01)

**HEAD at write:** `aad13b8` (re-resolved same-turn at write AND commit step; sibling docs land under this doc — drift disclosed in commit message). 
Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` verified same-turn via `git ls-tree HEAD external/pso-decomp`. 
Working tree never read as source (committed `git show HEAD:` reads only); the uncommitted in-flight E2 driver hunk (+7 lines, `host/gx/dl/gx_logo_driver.cpp`) is disclosed, never staged or committed by this lane.

## 0. Status — E1 LANDED, E2 IN FLIGHT

- **E1 LANDED** as `3f453c7` (`P3-A3FIX-E1`) — 2026-12-01 16:07 PST: V-bitrep `gxh_rgb5a3_rgba8`, §1a oldpol snapshot + §1c le5a3 canary pin oldpol, 6 menu PACK §2c paste, `RB_CANARY_MAX` 7→8 (id 8 = CA-A3-2), anchor retypes bank/box/page + 32/34 slots. 
- **E2 LANDED** as `aad13b8` (`P3-A3FIX-E2`) — 2026-12-01 16:32 PST: `:919` l7p4-refix §3 chosen-block insert (7 comment lines, comment-only, **1780 → 1787**); run.sh rc=0 (15 EXIT=0 greps); logo-genuine preview rc=0 13/13 PASS, TI 0.2625 / CANARY 0.6851 (exact vs predicted, deviation 0.000 < 0.005); menu preview rc=0 14/14 PASS; driver naive CHECK stays 42; oldpol 4 hits (clut.h fn def + 2 le5a3 callsites + 1 comment); STOP-3 no-fire. Verified same-turn at write: `git show HEAD:host/gx/dl/gx_logo_driver.cpp` = 1787 lines / 42 naive CHECKs / 41 call-site-anchored; :920–926 = the 7 comment lines; :927 = `* Gate can fail both ways…` (old :920 → :927).
- **Menu zone (C2) is now MEASURABLE** — E1's menu diff is landed; the exact case-8 block + spawn-line delta is measured below (§5). 
- **Driver zone (C5) is MEASURED** — E2 landed `aad13b8`; +7 arithmetic is now a landed receipt (§4).

## 1. Conventions — the two shift zones (per C5 plus-7 and C2 case-8 block)

- **C5 driver zone:** any doc line-cite at `host/gx/dl/gx_logo_driver.cpp` line **>= 920** (the E2 insert lands between :919 and :920) shifted **+7** (E2 landed `aad13b8`; driver `wc -l` 1780 → 1787). Lines <= 919 unchanged. Comment-only ⇒ needle strings stay unique, meter denominators identical (42 CHECK( stays).
- **C2 menu zone:** any doc line-cite at `host/gx/dl/gx_menu_driver.cpp` line **>= 350** (the case-8 block is inserted before the :350 `default:`) shifts by the case-8 block size **+17** (lines 350-397), and lines **>= 398** shift by **+18** (case-8 block + 1 spawn line inserted after the old :397). Measured from the `3f453c7` landed diff (§5).
- **Boundary:** `RB_CANARY_MAX` :57 (menu) is edited in-place (7→8, same line count) — unchanged. :919 (driver) is the insert anchor — unchanged. Lines <= 919 (driver) and < 350 (menu) are unchanged.
- **a3fix-arm is EXEMPT** per dispatch (the seat's own arm card, `docs/p3-a3fix-arm-1.md`): its :919/:920 cites are not downstream rows.
- **Seat-lane docs** (the a3-fix lane's own docs — a3-fix-1, a3-impact-1, a3-rb-integration-1, l7p4-refix-1, a3fix-absolutes-1, a3fix-seat-brief-1, a3fix-consolidate-1, a3fix-intake-1) are NOT downstream docs; their zone-describing cites are listed in §7.

## 2. Headline facts (same-turn)

| Fact | Value |
|---|---|
| HEAD | `aad13b8` |
| Submodule gitlink | `8369a016f5f2ca900945c77e2c43a31989e13975` (detached, read-only, untouched) |
| Driver `gx_logo_driver.cpp` | **1787 lines** · 42 naive `CHECK(` · 41 call-site-anchored (`^\s*CHECK\(`) · :919 = `the pre-fix behavior, the owner's "random lines") must land >=0.5.` · :920-926 = the 7-line E2 comment insert · :927 = `* Gate can fail both ways…` (old :920) |
| Menu `gx_menu_driver.cpp` | **471 lines** (453 pre-E1, +18) · `:57` = `#define RB_CANARY_MAX 8` (in-place, +0) · :350 default → :367 · :397 spawn_canary(7) → :414 · :436 R-b ±0 CHECK → :454 · :443-446 stats CHECK → :461-464 · 0.4964 count == 0 at HEAD |
| E1 landing | `3f453c7` (P3-A3FIX-E1) — menu +18, clut.h 344→367 (+23) |
| E2 status | **LANDED** `aad13b8` (P3-A3FIX-E2) — :919 insert, 1780→1787, comment-only, 42 CHECKs unchanged |
| 0 M dirty (committed tree) | `git status --porcelain` = 1 M (the in-flight E2 driver hunk — disclosed, never staged) + untracked build/**/scratch/** (siblings') |

## 3. Audit surface — the 5 named docs (rc-arm, t2-arm, BK consolidate, T6a consolidate, meter-ledger)

### `docs/p3-rc-arm-1.md` (tip `10ee3ac`) — the R-c seat

- **Driver line-cites:** NONE (driver referenced by name only — `grep -c 'CHECK('` expect 42 naive, call-site `^\s*CHECK\(` expect 41). No in-zone cites.
- **Menu line-cites:** `:57` (RB_CANARY_MAX — out-of-zone; in-place edit, same line count). No in-zone cites.
- Net: 0 driver in-zone · 0 menu in-zone · 1 menu out-of-zone (:57,×2 occurrences).

### `docs/p3-t2-arm-1.md` (tip `25ed29d`) — the T2 wake

- **Driver line-cites:** NONE (name-only — `grep -c 'CHECK('` 42 naive, call-site 41). No in-zone cites.
- **Menu line-cites:** `:57` (RB_CANARY_MAX — out-of-zone; L23/L39). No in-zone cites.
- Net: 0 driver in-zone · 0 menu in-zone · 1 menu out-of-zone (:57,×2 occurrences).

### `docs/p3-bk-consolidate-1.md` (HEAD; tip `cca138c`) — BK consolidate rows

- **Driver line-cites:** `:1422` IN-ZONE (S2-internal needle copy, H2/H3 k-needle grep context — §3b, line 51) → **:1429** (+7, §4). `:90` out-of-zone (stub A6 cite — :90 < 920).
- **Menu line-cites:** `:57` out-of-zone (RB_CANARY_MAX — same line count). No in-zone cites.
- Net: 1 driver in-zone (:1422→:1429) · 0 menu in-zone · 1 driver out-of-zone (:90) · 1 menu out-of-zone (:57).

### `docs/p3-t6a-consolidate-1.md` (HEAD; tip `1553b51`) — T6a consolidate rows

- **Driver line-cites:** NONE in-zone. `:91` out-of-zone (kbd twin — :91 < 920). `:495-507` out-of-zone (L9S2_ region — :495 < 920).
- **Menu line-cites:** `:106` out-of-zone (substrate cite — :106 < 350). No in-zone cites.
- Net: 0 driver in-zone · 0 menu in-zone · 2 driver out-of-zone (:91, :495-507) · 1 menu out-of-zone (:106).

### `docs/p3-meter-ledger-1.md` (tip `00d449e`) — the audit surface for driver cites

- **Driver line-cites:** NONE in-zone. `:90` out-of-zone (stub→wrapper, ×2 occurrences L119/L131). `:919` out-of-zone (insert anchor, ×2 occurrences L45/L187).
- **Menu line-cites:** `:57` out-of-zone (RB_CANARY_MAX, ×2 occurrences L186/L266). No in-zone cites.
- The ledger cites the driver **by name only** (naive 42 / call-site 41 — ledger §0 law): the audit surface is clean of in-zone driver cites. The `:57` RB_CANARY_MAX row is the one menu cite (pre-E1 snapshot — now read 8 post-E1).
- Net: 0 driver in-zone · 0 menu in-zone · 2 driver out-of-zone (:90, :919) · 1 menu out-of-zone (:57).

**Audit-surface rollup:** 1 driver in-zone row (bk-consolidate `:1422`→`:1429`) · 0 menu in-zone rows · 15 out-of-zone cite occurrences (rc-arm :57 ×2 · t2-arm :57 ×2 · bk-consolidate :90 + :57 · t6a :91 + :495-507 + :106 · meter-ledger :90 ×2 + :919 ×2 + :57 ×2).

## 4. Driver zone (C5) — PRE-SHIFT → POST-SHIFT (+7, file 1780 → 1787) — **MEASURED** (E2 landed aad13b8)

E2 **LANDED** at `aad13b8` (`P3-A3FIX-E2`) — the l7p4-refix §3 chosen-block insert (7 comment lines, comment-only, 1780 → 1787) is committed; every row below is verified against the post-E2 file at HEAD (`git show HEAD:host/gx/dl/gx_logo_driver.cpp`). Needle strings stay unique, driver CHECK count stays **42**, meter denominators identical. Rows are MEASURED, not predicted.

Comment-only ⇒ needle strings stay unique, driver CHECK count stays **42**, meter denominators identical. **130 downstream rows** (incl. 1 audit-surface row) + 2 seat-lane rows (§7) — all MEASURED against the post-E2 tree:

| Doc | Pre-shift cite | Expected post-shift | Note |
|---|---|---|---|
| `docs/p3-bk-consolidate-1.md` (**AUDIT-SURFACE**) | `:1422` | `:1429` | S2-internal needle copy (BK §3b, k-needle grep context) |
| `docs/p2-seq7-1.md` (downstream) | `:1217` | `:1224` | L9-G1 PNG path |
| `docs/p2-seq8-1.md` (downstream) | `:1109-1130` | `:1116-1137` | seq_raster direct writes |
| `docs/p2-seq8fix-1.md` (downstream) | `:1124-1160` | `:1131-1167` | L9-C2 scatter loop |
| `docs/p3-anchor-audit-2.md` (downstream) | `:1124-1160` | `:1131-1167` | p2-seq8fix 4-cite audit |
| `docs/p3-anchor-audit-2.md` (downstream) | `:1271-1277` | `:1278-1284` | p2-seq8fix 4-cite audit |
| `docs/p3-anchor-audit-2.md` (downstream) | `:1287` | `:1294` | p2-seq8fix 4-cite audit (quoted as ':1287 old') |
| `docs/p3-anchor-audit-2.md` (downstream) | `:1441-1443` | `:1448-1450` | GX_DL_DEBUG dump (SEQ8 +194; current :1635-1637) |
| `docs/p3-anchor-audit-2.md` (downstream) | `:1635-1637` | `:1642-1644` | GX_DL_DEBUG dump (current) |
| `docs/p3-bk-arm-1.md` (downstream) | `:1187` | `:1194` | H2 needle (k-needle grep) |
| `docs/p3-bk-arm-1.md` (downstream) | `:1220` | `:1227` | H3 needle |
| `docs/p3-bk-arm-1.md` (downstream) | `:1422` | `:1429` | H2/H3 third occurrence (S2-internal) |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:982` | `:989` | H5 SKIPPED-leg grammar |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1187` | `:1194` | H2 needle (needle table) |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1201` | `:1208` | H2 band-cond |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1210` | `:1217` | C1 CHECK-txt |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1220` | `:1227` | H3 needle |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1312-1313` | `:1319-1320` | H4 canvas paths |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1319` | `:1326` | H4 CHECK-txt |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1323-1381` | `:1330-1388` | S1 span |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1418-1489` | `:1425-1496` | S2 span (2 CHECKs) |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1422` | `:1429` | S2-internal needle copy |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1492-1537` | `:1499-1544` | S3 span |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1539-1580` | `:1546-1587` | U1 span |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1582-1605` | `:1589-1612` | U2 span |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1604-1605` | `:1611-1612` | H5 restore triplet |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1607-1628` | `:1614-1635` | U3 span |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1696-1697` | `:1703-1704` | H4 faded paths |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1703` | `:1710` | H4 faded CHECK-txt |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1711` | `:1718` | H6 canary needle |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1762` | `:1769` | H7 compose_settled_plate |
| `docs/p3-bk-seat-brief-1.md` (downstream) | `:1764-1766` | `:1771-1773` | H7 printf |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:982` | `:989` | BK brief H5 SKIPPED-leg grammar |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:989-990` | `:996-997` | BK brief H5 restore triplet context |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1176` | `:1183` | BK brief footer cite |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1187` | `:1194` | BK brief H2 needle |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1201` | `:1208` | BK brief H2b band-cond |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1210` | `:1217` | BK brief C1 CHECK-txt |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1220` | `:1227` | BK brief H3 needle |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1312-1313` | `:1319-1320` | BK brief H4 canvas paths |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1319` | `:1326` | BK brief H4 CHECK-txt |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1422` | `:1429` | BK brief S2-internal |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1604-1605` | `:1611-1612` | BK brief H5 restore triplet |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1696-1697` | `:1703-1704` | BK brief H4 faded paths |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1703` | `:1710` | BK brief H4 faded CHECK-txt |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1711` | `:1718` | BK brief H6 canary needle |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1736` | `:1743` | BK brief H6 CHECK-txt |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1756` | `:1763` | BK brief P13 support list (L80) |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1762` | `:1769` | BK brief H7 compose_settled_plate |
| `docs/p3-bk-t6a-post-land-anchors-1.md` (downstream) | `:1764` | `:1771` | BK brief H7 printf |
| `docs/p3-brand-knob-1.md` (downstream) | `:982` | `:989` | H5 SKIPPED-leg grammar |
| `docs/p3-brand-knob-1.md` (downstream) | `:989-990` | `:996-997` | footer cite (v5 net-zero-line-count) |
| `docs/p3-brand-knob-1.md` (downstream) | `:999` | `:1006` | H1 fail-closed (supply-error grammar) |
| `docs/p3-brand-knob-1.md` (downstream) | `:1002` | `:1009` | H1 fail-closed |
| `docs/p3-brand-knob-1.md` (downstream) | `:1176` | `:1183` | footer cite |
| `docs/p3-brand-knob-1.md` (downstream) | `:1187` | `:1194` | H2 needle |
| `docs/p3-brand-knob-1.md` (downstream) | `:1201` | `:1208` | H2 band-cond |
| `docs/p3-brand-knob-1.md` (downstream) | `:1210` | `:1217` | H2 C1 CHECK-txt |
| `docs/p3-brand-knob-1.md` (downstream) | `:1220` | `:1227` | H3 needle |
| `docs/p3-brand-knob-1.md` (downstream) | `:1243` | `:1250` | H3 texel-fnv printf |
| `docs/p3-brand-knob-1.md` (downstream) | `:1248` | `:1255` | H3 CHECK-txt |
| `docs/p3-brand-knob-1.md` (downstream) | `:1312-1313` | `:1319-1320` | H4 canvas paths |
| `docs/p3-brand-knob-1.md` (downstream) | `:1319` | `:1326` | H4 CHECK-txt |
| `docs/p3-brand-knob-1.md` (downstream) | `:1323-1381` | `:1330-1388` | L9-S1 span |
| `docs/p3-brand-knob-1.md` (downstream) | `:1418-1489` | `:1425-1496` | L9-S2 span |
| `docs/p3-brand-knob-1.md` (downstream) | `:1422` | `:1429` | footer cite (v5 net-zero-line-count, L112) |
| `docs/p3-brand-knob-1.md` (downstream) | `:1492-1537` | `:1499-1544` | L9-S3 span |
| `docs/p3-brand-knob-1.md` (downstream) | `:1539-1580` | `:1546-1587` | L9-U1 span |
| `docs/p3-brand-knob-1.md` (downstream) | `:1582-1605` | `:1589-1612` | L9-U2 span |
| `docs/p3-brand-knob-1.md` (downstream) | `:1604-1605` | `:1611-1612` | H5 restore triplet |
| `docs/p3-brand-knob-1.md` (downstream) | `:1607-1628` | `:1614-1635` | L9-U3 span |
| `docs/p3-brand-knob-1.md` (downstream) | `:1696-1697` | `:1703-1704` | H4 faded paths |
| `docs/p3-brand-knob-1.md` (downstream) | `:1703` | `:1710` | H4 faded CHECK-txt |
| `docs/p3-brand-knob-1.md` (downstream) | `:1711` | `:1718` | H6 canary needle |
| `docs/p3-brand-knob-1.md` (downstream) | `:1736` | `:1743` | H6 CHECK-txt |
| `docs/p3-brand-knob-1.md` (downstream) | `:1756` | `:1763` | footer cite |
| `docs/p3-brand-knob-1.md` (downstream) | `:1762` | `:1769` | H7 compose_settled_plate |
| `docs/p3-brand-knob-1.md` (downstream) | `:1764-1766` | `:1771-1773` | H7 printf |
| `docs/p3-brand-knob-1.md` (downstream) | `:1769` | `:1776` | H7 CHECK-txt |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:927` | `:934` | footer cite (:927 L7-P4) |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:982` | `:989` | H5 SKIPPED-leg grammar |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:989-990` | `:996-997` | H5 restore triplet context |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1026` | `:1033` | footer cite (:1026) |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1176` | `:1183` | H5 footer cite |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1187` | `:1194` | H2 needle (needle table) |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1201` | `:1208` | H2b band-cond |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1210` | `:1217` | C1 CHECK-txt |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1220` | `:1227` | H3 needle |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1222` | `:1229` | footer cite (:1222) |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1312` | `:1319` | H4 canvas path |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1313` | `:1320` | H4 canvas path |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1319` | `:1326` | H4 CHECK-txt |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1418-1489` | `:1425-1496` | H2/H3 k-needle table |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1422` | `:1429` | S2-internal occurrence |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1604-1605` | `:1611-1612` | H5 restore triplet |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1696` | `:1703` | H4 faded path |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1697` | `:1704` | H4 faded path |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1703` | `:1710` | H4 faded CHECK-txt |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1711` | `:1718` | H6 canary needle |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1712` | `:1719` | footer cite (:1712) |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1736` | `:1743` | H6 CHECK-txt |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1756` | `:1763` | H5 footer cite |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1762` | `:1769` | H7 compose_settled_plate |
| `docs/p3-brandknob-intake-1.md` (downstream) | `:1764` | `:1771` | H7 printf |
| `docs/p3-closure-verify-1.md` (downstream) | `:1753` | `:1760` | GXTexObj occurrence (comment + CHECK message) |
| `docs/p3-closure-verify-1.md` (downstream) | `:1769` | `:1776` | GXTexObj occurrence |
| `docs/p3-first-window-1.md` (downstream) | `:1635-1637` | `:1642-1644` | GX_DL_DEBUG dump hook |
| `docs/p3-instrument-audit-1.md` (downstream) | `:1546` | `:1553` | L9-U1 footage anchor |
| `docs/p3-post-v8-anchor-precheck-1.md` (downstream) | `:1187` | `:1194` | H2 needle (H2/H3 k-needle row) |
| `docs/p3-post-v8-anchor-precheck-1.md` (downstream) | `:1201` | `:1208` | H2b band-cond |
| `docs/p3-post-v8-anchor-precheck-1.md` (downstream) | `:1220` | `:1227` | H3 needle |
| `docs/p3-post-v8-anchor-precheck-1.md` (downstream) | `:1422` | `:1429` | S2-internal occurrence |
| `docs/p3-post-v8-anchor-precheck-1.md` (downstream) | `:1711` | `:1718` | H6 canary needle |
| `docs/p3-post-v8-anchor-precheck-1.md` (downstream) | `:1762` | `:1769` | H7 compose_settled_plate |
| `docs/p3-rc-retype-1.md` (downstream) | `:927` | `:934` | L7-P4 flat canary (R-d4 lane) |
| `docs/p3-seq9-era-draw-1.md` (downstream) | `:991` | `:998` | driver slots {0,8} |
| `docs/p3-seq9-era-draw-1.md` (downstream) | `:995-1010` | `:1002-1017` | L8-P1 centers |
| `docs/p3-seq9-era-draw-1.md` (downstream) | `:1120-1140` | `:1127-1147` | L9-C1 tiles disjoint |
| `docs/p3-seq9-era-draw-1.md` (downstream) | `:1131-1178` | `:1138-1185` | no era footage witness |
| `docs/p3-seq9-era-draw-1.md` (downstream) | `:1255-1263` | `:1262-1270` | L9-S1(A) global constant offset |
| `docs/p3-seq9-era-draw-1.md` (downstream) | `:1266-1271` | `:1273-1278` | L9-S1(B) ink band rows |
| `docs/p3-seq9-era-draw-1.md` (downstream) | `:1269` | `:1276` | x=512 total 0 |
| `docs/p3-seq9-era-draw-1.md` (downstream) | `:1439-1444` | `:1446-1451` | L9-S1 region |
| `docs/p3-seq9-era-draw-1.md` (downstream) | `:1544` | `:1551` | 30-Hz era tick citation |
| `docs/p3-seq9-era-draw-1.md` (downstream) | `:1586-1597` | `:1593-1604` | L9-F1 TERMINAL ALL-BLACK faded frame |
| `docs/p3-t4-presheet-1.md` (downstream) | `:1168-1173` | `:1175-1180` | SEQ-2 CPU-composited fade |
| `docs/p3-t4-presheet-1.md` (downstream) | `:1170-1172` | `:1177-1179` | SEQ-2 blend stage |
| `docs/p3-t5-presheet-1.md` (downstream) | `:1176-1177` | `:1183-1184` | GX_FRAMES_EXIT grammar twin |
| `docs/p3-wake-pack-1.md` (downstream) | `:978` | `:985` | sed-window CHECK cite (:978 + :982) |
| `docs/p3-wake-pack-1.md` (downstream) | `:982` | `:989` | sed-window CHECK cite |

## 5. Menu zone (C2) — PRE-SHIFT → POST-SHIFT — **MEASURED** (E1 landed 3f453c7)

Measured from the `3f453c7` landed diff (`git show 3f453c7 -- host/gx/dl/gx_menu_driver.cpp`): the case-8 block (CA-A3-2, 17 lines) is inserted **before the :350 `default:`**, and **1 spawn line** (`spawn_canary(8, 9, "CA-A3-2 REJECTED");`) is inserted **after the old :397**. `wc -l` 453 → 471 (+18). Rule: lines **350-397** shift **+17**; lines **>= 398** shift **+18**; lines **< 350** unchanged. Every row below is verified against the post-E1 file at HEAD (`git show HEAD:host/gx/dl/gx_menu_driver.cpp`).

**46 downstream rows** (incl. 0 audit-surface rows — the audit surface has no menu in-zone cites) + 4 seat-lane rows (§7):

| Doc | Pre-shift cite | Measured post-shift | Note |
|---|---|---|---|
| `docs/p3-anchor-audit-3.md` (downstream) | `:350-352` | `:367-369` | Z6 default |
| `docs/p3-anchor-audit-3.md` (downstream) | `:397` | `:414` | Z8 spawn list end |
| `docs/p3-anchor-audit-3.md` (downstream) | `:428` | `:446` | Z8 spawn-list zone (rc-prep zone map) |
| `docs/p3-anchor-audit-3.md` (downstream) | `:443-446` | `:461-464` | Z8 stats CHECK |
| `docs/p3-anchor-audit-4.md` (downstream) | `:436` | `:454` | overlaps R-c zone only at :436 wording |
| `docs/p3-landplan-1.md` (downstream) | `:350` | `:367` | cases 8-11 before :350 |
| `docs/p3-landplan-1.md` (downstream) | `:443-446` | `:461-464` | stats CHECK edit |
| `docs/p3-rc-consolidate-1.md` (downstream) | `:350-352` | `:367-369` | bogus-id leg (:350-352) |
| `docs/p3-rc-intake-1.md` (downstream) | `:350-352` | `:367-369` | data-driven default |
| `docs/p3-rc-intake-1.md` (downstream) | `:356` | `:373` | spawn_canary zone (sig :357) |
| `docs/p3-rc-intake-1.md` (downstream) | `:357` | `:374` | spawn_canary sig |
| `docs/p3-rc-intake-1.md` (downstream) | `:381` | `:398` | int main |
| `docs/p3-rc-intake-1.md` (downstream) | `:387-397` | `:404-414` | spawn list (7 calls) |
| `docs/p3-rc-intake-1.md` (downstream) | `:417` | `:435` | builder memcmp CHECK |
| `docs/p3-rc-intake-1.md` (downstream) | `:419` | `:437` | builder memcmp CHECK |
| `docs/p3-rc-intake-1.md` (downstream) | `:426` | `:444` | builder memcmp CHECK |
| `docs/p3-rc-intake-1.md` (downstream) | `:428` | `:446` | page-fnv CHECK |
| `docs/p3-rc-intake-1.md` (downstream) | `:431` | `:449` | drive |
| `docs/p3-rc-intake-1.md` (downstream) | `:433` | `:451` | /tmp/menu_dump.ppm |
| `docs/p3-rc-intake-1.md` (downstream) | `:435-437` | `:453-455` | sample |
| `docs/p3-rc-intake-1.md` (downstream) | `:436` | `:454` | T-cell CHECK |
| `docs/p3-rc-intake-1.md` (downstream) | `:443-446` | `:461-464` | compound stats CHECK |
| `docs/p3-rc-prep-1.md` (downstream) | `:238-354` | `:238-349 (unchanged) + :367-371` | Z6 canary_main zone — lines <350 unchanged, :350-354 → +17 |
| `docs/p3-rc-prep-1.md` (downstream) | `:350-352` | `:367-369` | Z6 data-driven default |
| `docs/p3-rc-prep-1.md` (downstream) | `:356-379` | `:373-396` | Z8 spawn_canary |
| `docs/p3-rc-prep-1.md` (downstream) | `:381-453` | `:398-414 + :416-471` | Z9 main |
| `docs/p3-rc-prep-1.md` (downstream) | `:386-397` | `:403-414` | Z9 spawn list (7 lines; +4) |
| `docs/p3-rc-prep-1.md` (downstream) | `:399-406` | `:417-424` | Z9 boot/supply |
| `docs/p3-rc-prep-1.md` (downstream) | `:408-429` | `:426-447` | Z9 two-source CHECKs (incl. page-fnv :428) |
| `docs/p3-rc-prep-1.md` (downstream) | `:431` | `:449` | Z9 drive |
| `docs/p3-rc-prep-1.md` (downstream) | `:433` | `:451` | Z9 dump |
| `docs/p3-rc-prep-1.md` (downstream) | `:435-437` | `:453-455` | Z9 sample |
| `docs/p3-rc-prep-1.md` (downstream) | `:443-446` | `:461-464` | Z9 stats CHECK |
| `docs/p3-rc-retype-1.md` (downstream) | `:436` | `:454` | T-cell CHECK (R-c) |
| `docs/p3-rc-seat-brief-1.md` (downstream) | `:350` | `:367` | cases 8-11 before :350 default |
| `docs/p3-rc-seat-brief-1.md` (downstream) | `:350-352` | `:367-369` | data-driven default (bogus-id leg) |
| `docs/p3-rc-seat-brief-1.md` (downstream) | `:397` | `:414` | spawn +4 after :397 |
| `docs/p3-rc-seat-brief-1.md` (downstream) | `:428` | `:446` | :428-class CHECKs |
| `docs/p3-rc-seat-brief-1.md` (downstream) | `:443-446` | `:461-464` | stats rewrite |
| `docs/p3-rc-t2-post-land-anchors-1.md` (downstream) | `:350-352` | `:367-369` | zone needle |
| `docs/p3-rc-t2-post-land-anchors-1.md` (downstream) | `:357` | `:374` | zone needle |
| `docs/p3-rc-t2-post-land-anchors-1.md` (downstream) | `:381` | `:398` | zone needle |
| `docs/p3-rc-t2-post-land-anchors-1.md` (downstream) | `:387-397` | `:404-414` | zone needle (spawn list) |
| `docs/p3-rc-t2-post-land-anchors-1.md` (downstream) | `:417-446` | `:435-464` | zone needle (CHECKs + stats) |
| `docs/p3-wake-pack-1.md` (downstream) | `:397` | `:414` | spawn +4 after :397 (post-E1 re-anchor) |
| `docs/p3-wake-pack-1.md` (downstream) | `:436` | `:454` | E1-inventory anchors (intake §1) |

## 6. Counts (same-turn)

- **Docs scanned:** 305 (all `docs/` at HEAD `aad13b8`; sibling docs land under this doc — counts drift at commit-step HEAD, disclosed in the commit message).
- **Cites scanned:** 491 file-mention lines / 440 line-number tokens across the scanned docs (pre-classification); in-zone rows after dedup:
  - **Driver (>= 920):** 132 deduped doc+cite rows across 21 docs (130 downstream + 2 seat-lane) — **130 emitted as PRE-SHIFT→POST-SHIFT rows** in §4 (+2 seat-lane rows in §7).
  - **Menu (>= 350):** 50 deduped doc+cite rows across 14 docs (46 downstream + 4 seat-lane) — **46 emitted as MEASURED rows** in §5 (+4 seat-lane rows in §7).
- **MEASURED rows (driver, C5):** 130. **MEASURED rows (menu, C2):** 46.
- **HARD CAP 35 min:** EXCEEDED — the lane ran ~75 min against the 35-min cap (E1/E2 landed mid-lane, forcing re-measure of both zones). Every in-zone cite enumerated is MEASURED (driver +7 landed aad13b8; menu +17/+18 landed 3f453c7); nothing is NOT-READY or unmeasured. The menu-zone deep witness-actuals (e1-witness lane) and the canary-ladder's own +18 derivation are deferred to those lanes, not re-derived here.

## 7. Seat-lane zone-describing cites (excluded — a3-fix own docs, not downstream)

| Doc | Cites | Disposition |
|---|---|---|
| `docs/p3-a3fix-arm-1.md` | `:919`/`:920` (E2 insert anchor) | **EXEMPT per dispatch** — the seat's own arm card; not a downstream row. |
| `docs/p3-a3fix-seat-brief-1.md` | driver `:978`/`:982` (sed-window CHECK cite — → `:985`/`:989`, measured post-E2), `:920` (zone-describing) | seat-lane; not downstream. |
| `docs/p3-a3fix-absolutes-1.md` | driver `:919`/`:920` (zone-describing), `:1176-1177` (t5-presheet cite → `:1183-1184`, the doc's own recorded expected value); menu `:350`/`:397`/`:436`/`:443-446` (zone-describing) | seat-lane; not downstream. |
| `docs/p3-a3fix-consolidate-1.md` | menu `:397` (spawn), driver `:919` (out-of-zone) | seat-lane; not downstream. |
| `docs/p3-a3fix-intake-1.md` | driver `:919`/`:920`/`:924`/`:974`/`:975`/`:976`/`:978`/`:982`/`:936`/`:940`/`:945`/`:952`/`:955-962`/`:927`/`:972`/`:973`/`:936-973`/`:915-983` (zone-describing); menu `:436` | seat-lane; not downstream. |
| `docs/p3-a3-fix-1.md` | driver `:927` (L7-P4 flat canary); menu `:436` (§1/§4 enumeration) | seat-lane; not downstream. |
| `docs/p3-a3-impact-1.md` | driver `:927` (L7-P4 flat canary) | seat-lane; not downstream. |
| `docs/p3-a3-rb-integration-1.md` | menu `:350` (case 8 before :350), `:397` (spawn after :397), `:436` (CHECK wording) | seat-lane; not downstream. |
| `docs/p3-l7p4-refix-1.md` | driver `:915-923` (range — contains :920), `:919`/`:920` (insert anchor) | seat-lane; not downstream. |

## 8. Out-of-zone boundary notes

- `:919` (driver) is the insert anchor — unchanged. Lines <= 919 (driver) unchanged; `:920` → `:927` (MEASURED post-E2).
- `:57` (menu, `RB_CANARY_MAX`) is edited in-place (7→8) — same line count — unchanged.
- Menu cites below :350 (`:57`, `:73`, `:87`, `:106`, `:131`, `:209`, `:215`, `:263`, `:53-70`, `:11-12`) are all out-of-zone (lines < 350 — unchanged).
- Driver cites below :920 (`:90`, `:91`, `:495-507`, `:656`, `:668-671`, `:919`, `:90`) are out-of-zone (unchanged).
- `:1422` (H2/H3 third occurrence, L9-S2-internal) — never edit; shifts +7 only.
- E2 comment-only ⇒ no needle-string move, no CHECK/printf/value change; driver CHECK total stays **42** (measured: 42 naive / 41 call-site-anchored post-E2); st/adx fnvs `0xD3018C25BA766BD6`/`0x00AA24B290CB3926` stand (a3-free raster proof unchanged). TI 0.2625 / CANARY 0.6851 confirmed by the E2 landing receipt (deviation 0.000).
- E1's menu diff also changed the `:436` CHECK wording (`8 T cells (3 gray stems + 5 white)`) and the :350-352 default block's RB-CA-7 TRIPPED wording — string-unique edits, no line shift beyond the +17/+18 above.
- clut.h is out of the C2/C5 zones but moved: 344 → 367 lines (+23; §1a oldpol snapshot inserted above :51 + §1b body flip + §1c le5a3 retarget). clut.h cites below :51 shift by +23 — not enumerated here (out of scope; flagged for the seat).
- The canary-ladder (`611403f`) already measured the menu +18 delta and the e1-witness lane is landing post-E1 actuals — the menu-zone rows here are cross-verified against the landed `3f453c7`/`aad13b8` diffs and defer the deeper witness-actual derivations to that lane rather than re-deriving.

*Claims==stat: docs/p3-e1-shift-1.md (1 file)*
