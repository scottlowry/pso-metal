# P3-T6A-ARM-ERRATA-1 — dated append-only errata stamp beside docs/p3-t6a-arm-1.md (877ce8e); prior-state absolutes inked pre-R-c/pre-T2/pre-T3 now superseded by the live chain — ZERO-BUILD, own-path, no push

Dated append-only errata @ HEAD `203f05b`. Source card `docs/p3-t6a-arm-1.md` §2 prior-state block @`:29` was inked at a pre-R-c / pre-T2 / pre-T3 baseline (hg3 64/63, seam `g9_log[256]`, `RB_CANARY_MAX 7`, menu `A88C5A36FCE92E31`==0). The live chain has since landed T3 (`eb8affe`), T2 (`305c9e4`) and R-c (`b21b669`); each stale absolute below is superseded by integrator-verified live truth re-grepped same-turn. **Card body NOT retyped** — the wake consumes this errata beside it.

## Stale rows (doc:line → then → live → governing landing sha)

| # | doc:line (committed HEAD) | then (stale, at ink) | live (now, re-grep same-turn) | governing landing sha |
|---|---------------------------|----------------------|-------------------------------|-----------------------|
| 1 | `docs/p3-t6a-arm-1.md:29` | hg3 label **64** / truth **63** | hg3 label **68** / truth **67** | `eb8affe` (P3-T3-SEAT-1, T3) |
| 2 | `docs/p3-t6a-arm-1.md:29` | seam cap `g9_log[256]` @`hg3_trial_seam.cpp`:28 | `g9_log[512]` @:28 (seam) | `eb8affe` (T3) |
| 3 | `docs/p3-t6a-arm-1.md:29` | `RB_CANARY_MAX 7` @`gx_menu_driver.cpp`:57 | `RB_CANARY_MAX 12` @:57 | `b21b669` (P3-RC-RESEAT-2, R-c) |
| 4 | `docs/p3-t6a-arm-1.md:29` | menu `A88C5A36FCE92E31` == **0** | `A88C5A36FCE92E31` == **2** | `b21b669` (R-c) |
| 5 | `docs/p3-t6a-arm-1.md:41` | menu **14/14** unchanged; driver baseline assumed pre-R-c | driver file **616L** (471→616, CA-11; naive CHECK label **42** / call-site **41** UNMOVED); menu **19/19** | `b21b669` (R-c) |

## Live re-grep (same-turn, committed reads via `git show HEAD:`)

- hg3 label: `git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('` == **68**; truth `grep -cE '^\s*CHECK\('` == **67** (`eb8affe`, T-d carried the whole +4).
- seam cap: `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1` → `28:const char *g9_log[512]; int g9_log_n;` (`eb8affe`, T3).
- RB_CANARY_MAX: `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -n 'RB_CANARY_MAX'` → `57:#define RB_CANARY_MAX 12 ... @:57` (`b21b669`, R-c GO-4).
- A88C5A36: `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36'` == **2** (`b21b669`, R-c chrome-page CHECK).
- driver/menu: `git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l` == **616** (616L); menu **19/19** (`b21b669`).

## Anchors (git log / ls-tree / porcelain, same-turn)

- `eb8affe` = P3-T3-SEAT-1 — `git log -1 --format=%h %s eb8affe`: hg3 **64/63 → 68/67**, g9_log ramp **256 → 512** (seam :28 + Shm).
- `b21b669` = P3-RC-RESEAT-2 — `git log -1 --format=%h %s b21b669`: `RB_CANARY_MAX 12` @:57, `A88C5A36FCE92E31` == 2, driver **616L**, menu **19/19**; `git merge-base --is-ancestor b21b669 HEAD` → **YES** (ancestor-of-HEAD).
- gitlink: `git ls-tree HEAD external/pso-decomp` == `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` — HELD; checkout untouched.
- host/ dirt: `git status --porcelain -- host/ | grep -c '^ M'` == **0** (0-dirt baseline).

## Discipline
no `-A`, no amend, no push, no kanban, no builds; committed reads via `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` detached-sync verified same-turn, checkout untouched; disc paths never printed; Scott Lowry identity.

FAMILY=T6A-ARM-ERRATA N=1 kind=errata. Claims==stat: docs/p3-t6a-arm-errata-1.md (1 file)
ERRATA-COMPLETE 5


---
## INTEGRATOR CORRECTION 2026-12-02 (row 5 — errata's own live column was stale)
Row 5 conflated two files and pre-dated `203f05b` (which this very doc cites as its HEAD):
- `616L` = `host/gx/dl/gx_menu_driver.cpp` (naive `grep -c 'CHECK('` == **9**, truth `^\s*CHECK\(` == **8**). Menu is correctly 19/19 via `b21b669`.
- `42/41` was `host/gx/dl/gx_logo_driver.cpp` **pre-BK**. Post-`203f05b` at HEAD: **47/41** (naive/truth, same grammar) — truth 41 UNMOVED per the seat's own disclosure; naive rose via BK else-wraps. The seat msg's `42->51` counts else-tokens, a different grammar; canonical era pair is 47/41.
- No wake-consumer error possible: T6a's gate rows use menu 9/8 + trio + canary values, none of which depend on row 5's driver figure.
