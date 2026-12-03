# STATUS-REFRESH-5 (2026-12-03, medium-tier docs refresh; verified at HEAD 6a5eb9f)

Lane M4, family=STATUS-REFRESH N=5 kind=refresh. Re-measured every now-current
claim row in `docs/STATUS.md` at live HEAD `6a5eb9f` (write-step) and re-resolved
HEAD again at commit-step (METAL COMMIT LAW). DECOMP read-only; upstream #434/#435
verified with `git` in the pinned submodule, not `gh`. No P3-ERA-REANCHOR-4 present
at write or commit step (H1 seat-C build not yet committed this run).

## Re-measure table: STATUS.md claim rows

| row | line-then (STATUS.md) | NOW @6a5eb9f | class |
|-----|-----------------------|--------------|-------|
| gitlink pin | :46 `1c467e8cf6` (gitlink==checkout) | `1c467e8cf6` (`git ls-tree HEAD external/pso-decomp`) — pin UNCHANGED, not touched | HOLD |
| upstream real tip | :46 silent (pin held at 1c467e8cf6) | origin/master @ `89176df688000e296a8906fc8b71349a9fae4b65`, **1 commit ahead** of pin (`git rev-list --count 1c467e8cf6..origin/master`=1; `89176df688` is #435) | NEW |
| waiver file==pin | :51 `b98aea33` current | `b98aea33` first8; full `b98aea33cbadc65de2d00546e4849321a88398816c3e08d8bf6b5d6946725a91` == README-pinned sha | HOLD |
| waiver meter | :53 `2,558/1,553` | `build/waivers/waiver-status.txt` ACTIVE `waived=2558 types=1553` | HOLD |
| hg3 canon | §1 `68/67` | naive `CHECK(`=68 / anchored-truth=67 (`hg3_trial_test.cpp`) | Δ0 MET |
| logo canon | §1 `47/41` | naive `CHECK(`=47 / anchored `^\s*CHECK\(`=41 (`gx_logo_driver.cpp`) | Δ0 MET |
| menu canon | §1 `9/8` | naive `CHECK(`=9 / anchored `^\s*CHECK\(`=8 (`gx_menu_driver.cpp`) | Δ0 MET |
| g9_log ramp | REFRESH-3 `256->512` | `g9_log[512]`=1 @:28 present, `g9_log[256]`=0 (`hg3_trial_seam.cpp`) | HOLD |
| title surface | :80 `GX_TITLE_SYNTHETIC 2` | 2 lines @ `hg3_trial_seam.cpp:202-203` (loader guard, no real title) | HOLD |
| BK / T6a chain | :28-29, :78 `NOT dispatched` / PARKED | BK `203f05b` + T6a `baa7656` LANDED (rev-parse); chain advanced past wake-prep | HOLD |
| REANCHOR-PARTIAL-2 | :47 `0bb7df8` LANDED | `0bb7df85` P3-ERA-REANCHOR-PARTIAL-2 landed | HOLD |
| REANCHOR-PARTIAL-3 | :47 `db9171c` LANDED | `db9171c9` P3-ERA-REANCHOR-PARTIAL-3 landed | HOLD |
| README-REANCHOR-1 | (integrator) | `58ea5c1` P3-README-REANCHOR-1 landed | HOLD |
| README-REANCHOR-2 | (integrator) | `6a5eb9f` P3-README-REANCHOR-2 landed = current HEAD | HOLD |
| SEAT-C | :47 `7-suite certify pending` | named residuals in `db9171c` (bringup ld / window double-include / input deny-root upstream label / link dvd.h drift); 7-suite certify still gated on seat-C | HOLD (in flight) |
| #434 merged | :48-49 `1c467e8cf6 all MERGED` | #434 = `1c467e8cf6` = the pin, reachable from origin/master | HOLD |
| #435 merged | :48 silent (prior README:127 "open successor under watch") | #435 = `89176df688` = origin/master tip; `git merge-base --is-ancestor 89176df688 origin/master` → YES-MERGED | FLIP |

## README-DRIFT row (report only — README.md never edited by this lane)

- README.md **:127** — "one open successor PR **#435 under watch** — fold-PR, no
  action until merged + Scott word" → **STALE**. Live: #435 = `89176df688` =
  origin/master tip, ancestor-of-origin/master = YES-MERGED. The "#435 under watch"
  claim is false. Integrator owns the in-place fix (README-DRIFT law).
- README.md **:15/:36/:66/:101** — era pin `1c467e8cf6` → matches live gitlink. **NOT drifted.**
- README.md **:76** — waiver machine row `2,558 waived / 1,553 types` + header `b98aea33` → matches live `waiver-status.txt` + `waiver-header.sha256`. **NOT drifted** (README-REANCHOR-2 already corrected it).
- README.md **:66** — parse meters "still stamped at the pre-v5 pin — re-measure OWED" → deliberate integrator-held hold, not a false claim; parse-meter re-read still owed by integrator.
- README-DRIFT verdict: **1 stale claim** (:127 #435 posture). Pin/waiver/parse rows current. Integrator-owned fix.

## Totals

- FLIPS: 1 (#435 open/under-watch → merged; origin/master tip)
- HOLDS: 14 (gitlink pin unchanged, waiver file==pin, waiver meter, hg3, logo, menu, g9_log, title surface, BK/T6a, PARTIAL-2, PARTIAL-3, README-REANCHOR-1, README-REANCHOR-2, SEAT-C)
- NEW: 1 (upstream real tip `89176df688`, 1 commit ahead of pin)
- STALE: 0 (every STATUS-REFRESH-4 row resolved by landings or flips)
- DEVIATION: 0 (staged-sweep guard clean; single-file commit)

## Verdict

STATUS-REFRESH-5: 1 FLIP, 14 HOLD, 1 NEW. The era pin `1c467e8cf6` holds (untouched)
while upstream origin/master advanced 1 commit to `89176df688` (#435), which is now
MERGED — the only flip. Waiver pair `b98aea33` / 2,558 / 1,553 re-read and confirmed
@HEAD. Meter canon Δ0: hg3 68/67, logo 47/41, menu 9/8. Chain advanced: REANCHOR-PARTIAL-2/3
+ README-REANCHOR-1/2 all landed, BK+T6a dispatched, SEAT-C still in flight (7-suite
certify gated). README-DRIFT: 1 stale claim at README.md :127 (#435 "under watch" —
now merged); pin/waiver/parse rows current; integrator-owned fix.

Claims==stat: docs/p3-status-refresh-5.md (1 file). identity user.name 'Scott Lowry' user.email 'Scott@ScottLowry.net'.
