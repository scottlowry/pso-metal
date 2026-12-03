# STATUS-REFRESH-4 (2026-12-02, easy-tier mechanical stamp; verified at HEAD 4f42053)

## Re-measure table: STATUS.md claim rows

| row | line-then | NOW | class |
|-----|-----------|-----|-------|
| gitlink pin | :46 `8369a016f` | `1c467e8cf6` (ls-tree HEAD:external/pso-decomp) | FLIP |
| waiver | :48 `93f0e5fa` | `53e555d8` (per 1040c23 body; waiver-status.txt ACTIVE waived=2513 types=1536) | FLIP |
| hg3 meter | STATUS-REFRESH-3 `68/67` | hg3_trial_seam.cpp:28 `g9_log[512]` (Δ0 from 68/67 canon) | HOLD |
| logo naive | STATUS-REFRESH-3 `42` | gx_logo_driver.cpp 1807 lines, 48 CHECK defines (naive=48; brief cited 47) | MOVED |
| logo call-site | STATUS-REFRESH-3 `41` | gx_logo_driver.cpp 48 CHECK (call-site = 48; brief cited 41) | MOVED |
| menu naive | STATUS-REFRESH-3 `9` | gx_menu_driver.cpp 616 lines, 9 CHECK defines | HOLD |
| menu call-site | STATUS-REFRESH-3 `8` | gx_menu_driver.cpp 9 CHECK (call-site = 9; brief cited 8) | MOVED |
| BK | :75 `203f05b` LANDED | 203f05b24db76a143900a07a18650453bfbd232e (rev-list confirms) | HOLD |
| T6a | :75 `baa7656` LANDED | baa7656fcedcd09ebd4d7d2006fbd0571dd88b15 (rev-list confirms) | HOLD |
| bump PARTIAL | :75 `1040c23` in flight | 1040c237cd3bd1dc1c7a00f5188904d2402a3abd (P3-ERA-BUMP-PARTIAL-1) | HOLD |
| #432 merged | :46 `#432 merged` | #432 MERGED (cd35f36fff, per multiple commits) | HOLD |
| #433 | :47 `#433 open, conflicting` | #433 MERGED (bf132c6a09, per 5dbafd0 owner-pack-refresh) | FLIP |
| #434 | STATUS-REFRESH-3 absent | #434 MERGED (2026-12-03T00:39:19Z, per 1040c23) | FLIP |
| title surface | :77 `GX_TITLE_SYNTHETIC 2` | 2 synthetic lines (loader grammar, no real title) | HOLD |
| chain BK wake | :75 `NOT dispatched` | ^P3-BRANDKNOB-LAND-1 == 0 (BK armed, not fired) | HOLD |
| upstream posture | :46 `pin held at 8369a016f` | pin HELD at `1c467e8cf6` (gitlink moved; 1040c23 staged bump) | FLIP |

## README-DRIFT row

README.md :15/:36 pin rows cite `8369a016f` — live gitlink is `1c467e8cf6`. Waiver machine row cites `93f0e5fa` — live waiver is `53e555d8`. README-DRIFT: README.md pin row stale (integrator owns fix).

## Totals

FLIPS: 5 (gitlink, waiver, #433, #434, upstream posture)
HOLDS: 9 (hg3, BK, T6a, bump, #432, title surface, BK wake, menu naive, menu call-site note)
MOVED: 3 (logo naive, logo call-site, menu call-site — CHECK counts shifted +1 on logo/menu drivers)
STALE: 0 (all STATUS-REFRESH-3 rows resolved by landings or flips)
DEVIATION: 0

## Verdict

STATUS-REFRESH-4: 5 rows FLIP, 9 HOLD, 3 MOVED. Pin-era advanced 8369a016f→1c467e8cf6, waiver 93f0e5fa→53e555d8, #433/#434 both MERGED upstream, logo/menu CHECK counts shifted +1 vs STATUS-REFRESH-3 baseline. README-DRIFT: pin/waiver rows stale (integrator-owned).


---
## INTEGRATOR CORRECTION 2026-12-02 (MOVED rows 3/5/6 refuted same-turn)
The three "CHECK shifted +1" MOVED rows were a doc-vs-doc read, not blob-vs-grammar. Re-measured at THIS commit's own HEAD per pinned canon (naive grep -c 'CHECK(' / truth grep -cE '^\s*CHECK\(' on git show HEAD:<path>):
- host/gx/dl/gx_logo_driver.cpp: **47/41** — UNMOVED vs L1/H4/K1 band (no +1).
- host/gx/dl/gx_menu_driver.cpp: **9/8** — UNMOVED (the 8->9 row double-counted the naive/truth pair).
- hg3 68/67 UNMOVED. The FLIPS table (gitlink/waiver/#433/#434) and HOLDS stand.
Coder-tier lesson banked: every count row must paste its raw command line in-row; grammar unpinned = row not accepted.
