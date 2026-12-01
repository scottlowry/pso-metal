# P3-A3FIX-ABSOLUTES-1 — post-a3-fix intake-absolutes snapshot (PRE-PARED, a3-fix NOT yet landed)

Zero-build. Repo HEAD `4cdf20b` verified same-turn; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` same-turn (`git ls-tree HEAD external/pso-decomp`). All current-HEAD values below verified same-turn via `git show HEAD:` — working tree never read.

**STATUS: a3-fix NOT LANDING YET.** Latest REPIN log entry is a STOP DATUM (`807c1c5`); the v7+v10 batch has NOT landed at write. Every "post-landing" value in this file is an **expectation** derived from the typed diffs in `docs/p3-l7p4-refix-1.md` §3 (driver comment insert, +7 lines) and `docs/p3-a3fix-seat-brief-1.md` §3 (E1/E2 hunk list). Do NOT paste any post-landing cite as-is; re-run the §4 block at live HEAD the moment a3-fix lands, or a downstream wake must re-grep every cite below :919.

## 1. What a3-fix landing CHANGES in grep-space

| # | Change | Mechanism | grep-space effect |
|---|---|---|---|
| C1 | `RB_CANARY_MAX` 7 → 8 | `gx_menu_driver.cpp:57` in-place edit (comment `RB_CANARY_MAX` line) — same line count | `grep -c RB_CANARY_MAX` unchanged; line :57 content changes; menu `wc -l` unchanged by this edit alone |
| C2 | New canary id 8 = CA-A3-2 (prints REJECTED per U3 grammar) | inserted `case 8` before `:350` default + ONE `spawn_canary` line after `:397` (brief §3) | menu lines **below :350 shift** by the case-8 block + 1 spawn line (exact delta NOT typed at write — re-grep at seat); `RB_CANARY_MAX` 8; standalone roster gains id 8 (rc 9) |
| C3 | le5a3 bodies (oldpol-pinned) | `gx_logo_clut.h:249-250` — both le5a3 CMPR endpoint calls retargeted to `gxh_rgb5a3_rgba8_oldpol`; new snapshot fn `gxh_rgb5a3_rgba8_oldpol` inserted above `:51` (§1a, body = current :52-63 verbatim) | `rgb5a3_rgba8_oldpol` repo-wide: 0 → 1 (new function name in grep-space); clut.h lines below `:51` shift by the §1a block size (exact delta NOT typed at write — re-grep at seat) |
| C4 | `gxh_rgb5a3_rgba8` body polarity flip (V-bitrep) | `gx_logo_clut.h:51-64` replaced with a3-fix §1b V-BITREP block verbatim (bit15=1 opaque RGB555 / bit15=0 RGBA444) | body lines change (count same-ish — §1b block vs :51-64; exact delta NOT typed at write); `gxh_rgb565_rgba8` untouched |
| C5 | Comment-only diff at `gx_logo_driver.cpp:919` | l7p4-refix §3 typed insert, 7 comment lines, after :919 before :920 (`* Gate can fail both ways…`) | **+7 lines in `gx_logo_driver.cpp`** — every doc cite below :919 shifts +7 (see §3). Check denominators byte-identical; driver `wc -l` 1780 → 1787 |
| C6 | E2 print values become baseline | l7p4-refix §6 + a3-fix §4: TI 0.2625 / CANARY 0.6851 (4dp) under committed V-bitrep | E2 receipt/log lines print these; no code-value move (comment-only + body edits, no printf/CHECK change) |
| C7 | Menu CHECK wording `:436` | `:436` CHECK text → "8 T cells (3 gray stems + 5 white)" | string-unique edit; no line shift |
| C8 | Doc retype rows (E1) | `docs/p3-rd-tree-1.md` §3, `docs/p3-rc-prep-1.md` §4 page cite → `A88C5A36FCE92E31`, `docs/p2-seq9-datum-1.md` §7 rows; anchor retypes bank `40A37C89BD9DC619` / box `8A580ADF570EF35B` / page `A88C5A36FCE92E31` (32/34 rc-retype slots) | docs-only; not driver grep-space |

E2 (battery + driver comment) does NOT move any meter denominator (CA-A3-1: leg counts STAY). Menu 13/13 leg-count STAYS (only leg-12 values move); driver naive `CHECK(` grep stays **42**; driver md5 `c91647d2…` **changes** (comment insert — md5 is a hash of bytes, NOT a pin).

## 2. What must NOT move (with exact intake commands)

| Pin | Value | Command |
|---|---|---|
| Driver CHECK total | 42 | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` |
| Driver line count (pre-E1) | 1780 | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| wc -l` (→ 1787 post-E2) |
| Driver md5 (pre-E1) | `c91647d2a435c2e7e5f7f9d2dcfefd07` | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| md5` (post-E2: CHANGES — comment-only, not a pin) |
| CMPR trio composite | `c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb` / 18011 B | `git show HEAD:docs/p2-seq9-datum-1.md \| grep c5dbc75d` |
| CMPR trio capture | `d5ede9bbaf5342d19979c9f83d805bff24317dd7e2f70dc959bc3e9916a043f4` / 29799 B | `git show HEAD:docs/p2-seq9-datum-1.md \| grep d5ede9bb` |
| CMPR trio canvas | `0da56e92f701cb3352a3d6736b43651512af0632f31ead06a8d1e766a6f3ff1d` / 12082 B | `git show HEAD:docs/p2-seq9-datum-1.md \| grep 0da56e92` |
| L9 fnvs | C2 `0x40CAE59E…`, G1 `0xFC6DDD85…`, H1 `0x0D55D692…`, F1 `0x652A191B…`/`0x1228EAD3…` | grep §7 rows in `docs/p2-seq9-datum-1.md` |
| Supply goldens | sinbd `0x580CC3F5451A3EDC` · hyouji_a `0x7818A36ACF96C1EB` · font `0xBD4DD1C8E5D4569E` | `git show HEAD:docs/p3-meter-ledger-1.md \| grep -E 'sinbd\|hyouji_a\|BD4DD1C8'` |
| Submodule gitlink | `8369a016f5f2ca900945c77e2c43a31989e13975` | `git ls-tree HEAD external/pso-decomp` |
| Waiver pin | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` (landed @f82e564; brief's `d4382fcd…` cite is STALE — govern by grep, not by the brief) | `git show HEAD:host/bringup/waiver-header.sha256` |
| Menu RB_CANARY_MAX (pre) | 7 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` |
| Menu line count (pre) | 453 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| wc -l` |
| Menu anchors (pre) | PACK(246,238,222,255) ×4 (:215/:221/:222/:233) · PACK(0,0,0,255) ×2 (:234 line-cite-driven) · PACK(164,0,0,255) ×1 (:235) | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -cF 'PACK(246,238,222,255)'` etc. |
| All suite leg counts | menu 13/13 · fixture 13/13 · genuine 13/13 · era regime 13/13 · frames 24/24 · exit 37/37 · settled 25/25 · AV-1 10/10 · prs 16/16 · ladder 62/62 · walk 26/26 · input 17/17 · hg3 63 truth/64 label | battery receipts (CA-A3-1 declares STAYS) |

Any move of these = collision STOP; a3-fix moves ZERO hashes and ZERO leg counts (zero-pin-move promise, intake §2). MAY-move (not violations): decode-anchor retypes, le5a3 bodies (oldpol-pinned), RB_CANARY_MAX 7→8, PACK flips (`0xF6EEDEFF`→`0xBBBBBBFF` ×4, `0xA40000FF`→`0x000000B6`, `0x000000FF`→`0x00000000`), brand-knob cite line-shifts, doc retype rows.

## 3. Below-:919 line-cite shifts (driver file) — +7 arithmetic

Typed diff (l7p4-refix §3, CHOSEN option (a)): **7 comment lines** inserted after `gx_logo_driver.cpp:919` (line 919 = `the pre-fix behavior, the owner's "random lines") must land >=0.5.`; insert lands between :919 and :920 (`* Gate can fail both ways…`). Comment-only ⇒ no needle string moves, no CHECK/printf/value change, meter denominators identical.

**Arithmetic: any line cite `L` below :919 becomes `L + 7`. Lines at or above :919 unchanged.**

Current-HEAD values verified same-turn:

- H1 `gvr_env0 getenv` :663 — ABOVE :919, UNCHANGED
- H2/H3 `int k = 8 + seq_tiles[i][4];` :1187, :1220, :1422 — count 3, ALL below → **:1194, :1227, :1429** (:1422 = inside L9-S2 loud-SKIP block, **NEVER edit** — stays :1429)
- H2 band-cond :1201 → **:1208** · C1 CHECK-txt :1210 → **:1217**
- H4 canvas path :1312/:1313 (+CHECK-txt :1319) → **:1319/:1320 (+:1326)** · faded path :1696/:1697 (+CHECK-txt :1703) → **:1703/:1704 (+:1710)**
- H6 canary needle :1711 (`/* base 0         */`) → **:1718** · K1 txt :1736 → **:1743**
- H7 `compose_settled_plate(8,` :1762 → **:1769** · printf :1764 → **:1771**
- H5 support cites: :982 SKIPPED-grammar → **:989** · :989-990 frames-env → **:996-997** · :1176 EXIT-getenv → **:1183** · :1604-1605 restore triplet → **:1611-1612** · :1756 SETTLED-getenv → **:1763**
- Driver :918-919 context (the insert site) → :918-926 pre-insert lines unchanged at top; :920 `* Gate can fail both ways…` → **:927**
- :915-983 window `CHECK(` count (:978 + :982) → **:985 + :989** (count stays 2)

**Downstream cards with below-:919 cites:**

1. **brand-knob 2897ed4 (stop-8)** — `docs/p3-brandknob-intake-1.md` §1 needle table + §4 stop-8 duty ("a3-fix landed ⇒ re-grep all cites below :919 before paste; needle strings stay unique; cite-shift only"). Affected rows: all H2-H7 needles (above). Expected post-E2 values: every cite +7; driver CHECK count stays **42**; needle strings byte-identical; st `0xD3018C25BA766BD6` / adx `0x00AA24B290CB3926` stand (a3-free raster proof unchanged).
2. **BK brief 731c463 (docs/p3-bk-seat-brief-1.md)** — P13 stop-8 duty (same needle set): "all H2–H7 needles are BELOW `gx_logo_driver.cpp:919` ⇒ re-grep every intake-§1 needle string verbatim at seat HEAD, use printed lines". Same +7 arithmetic; P13 expects count==1 at re-printed line; any ≠1 ⇒ re-anchor from sheet §2 quotes; ambiguous ⇒ STOP.
3. **t5-presheet §3 (docs/p3-t5-presheet-1.md)** — §1 table row (grammar twin): `gx_logo_driver.cpp:1176-1177` getenv (`GX_FRAMES_EXIT`) → **:1183-1184**. §4 meter row: driver naive grep **42** (Δ0). §3 owner-eyeball plan has no driver line cites (artifact paths only).
4. **R-c (docs/p3-rc-seat-brief-1.md)** — §4.3 cite-shift duty: a3-fix E2 ⇒ every R-c cite below :919 in the driver shifts +7; all such needles string-unique ⇒ re-grep verbatim, needle-not-line. R-c opens driver read-only at most (peek cite :668-671 is ABOVE :919, unaffected). R-c also opens `gx_menu_driver.cpp` (menu cites below :350 shift by the menu delta — see §1 C2, exact count untyped; re-grep at seat).
5. **T2 / T3 / T6a** — no driver below-:919 cites found at write (grep-verified: no `:9xx`-or-above driver cites in their docs); T6a intake (69aa327) cites menu/host surfaces only. If a wake finds a new cite below :919, +7 applies.

**Menu-file line shifts (E1, not driver):** `gx_menu_driver.cpp:350`-below cites (`:397` spawn, `:436` CHECK, `:443-446` stats, `:350` default) shift by the case-8 block + 1 spawn line — exact delta NOT typed at write (brief §3 does not enumerate case-8 body); re-grep at seat HEAD, do not trust pre-shift menu cites. `RB_CANARY_MAX` :57 and `wc -l` (453) are pre-E1 values; post-E1 `wc -l` ≈ 453 + (case-8 lines + 1 spawn line) — measure at seat.

**clut.h shifts (E1):** lines below `:51` shift by the §1a oldpol snapshot block size (exact count untyped); `:249-250` le5a3 callsites and `:51-64` body are the E1 surface. Re-grep at seat.

## 4. Run-this-after-a3-fix-lands (auto-refresh command block)

```bash
cd ~/Hermes/pso-metal
echo "=== HEAD ==="; git rev-parse --short HEAD
echo "=== gitlink ==="; git ls-tree HEAD external/pso-decomp
echo "=== oldpol (expect 1 post-E1, 0 pre-E1) ==="
git grep -c rgb5a3_rgba8_oldpol HEAD -- host/ || echo 0
echo "=== driver absolutes ==="
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('      # expect 42
git show HEAD:host/gx/dl/gx_logo_driver.cpp | wc -l                # expect 1780 pre / 1787 post
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -nF 'the pre-fix behavior, the owner'
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -nF '* Gate can fail both ways'
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -nF 'L7-P4 coherence gate SKIPPED'
for n in 'int k = 8 + seq_tiles[i][4];' 'compose_settled_plate(8,' 'GX_FRAMES_EXIT' 'GX_FRAMES_SETTLED'; do
  git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -nF "$n"
done
echo "=== menu absolutes ==="
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'            # RB_CANARY_MAX
git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l                  # 453 pre
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -n 'spawn_canary' | tail -3
echo "=== clut.h ==="
git show HEAD:host/gx/dl/gx_logo_clut.h | grep -n 'gxh_rgb5a3_rgba8' | head
echo "=== waiver ==="
git show HEAD:host/bringup/waiver-header.sha256
echo "=== E2 baseline ==="
echo "TI 0.2625 / CANARY 0.6851 (post-E1/E2 print baseline)"
```

Pre-landing (current state): oldpol == 0 ⇒ a3-fix NOT landed — absolutes are pre-E1 BASELINE; downstream wakes MUST NOT paste post-landing cites; re-run the block at the wake's own HEAD and use printed lines (needle-not-line law).

## 5. Known-stale / flagged

- Seat brief §1(8) waiver cite `d4382fcd…` is STALE (landed blob @HEAD = `93f0e5fa…`). Govern by grep, not by the brief.
- E1 menu/clut.h line shifts: exact inserted-line counts NOT typed at write (brief §3 gives hunk pointers, not hunk sizes). The only exact known driver delta is +7 (comment-only).
- Menu case-8 body text not typed in brief; `wc -l` post-E1 unknown.
- Brand-knob/BK/R-c/T5 docs were written against pre-a3-fix cites; ALL below-:919 cites in those docs are stale the moment E2 lands.

*Claims==stat: docs/p3-a3fix-absolutes-1.md*
