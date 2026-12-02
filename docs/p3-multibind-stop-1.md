# P3-MULTIBIND STOP — PARTIAL (engine landed; menu sheet-dispute; R-c' NOT seated)

Date 2026-12-02. Lane: RD-MULTIBIND (shared-replay engine change). Branch main.
HEAD at dispatch 73e3e83; engine hunks committed as P3-RD-MULTIBIND-1 (explicit pathspec:
gx_dl.c / gx_dl_metal.m / gx_dl.h only). The R-c' trio (gx_menu_dl.h / gx_menu_driver.cpp /
preview.sh) is UNTOUCHED — never revert, never re-edit. Submodule gitlink 8369a016f held.
Waiver 93f0e5fa held. No push. No kanban.

## State
- Battery NOT fully green: menu is 17/19 with 7 MISMATCH rows. All non-menu subjects are
  delta-zero byte-identical (gx_dl / logo fixture / logo-genuine / frames-genuine /
  gx_logo_av1 via run_window.sh / run.sh).
- STOP branch per rcprime card §3.1: MISMATCH rows -> sheet-dispute datum verbatim.
  NO want-retype at the seat. NO trio edit. NO variant sweeps.

## Exact captured rows (verbatim from driver-iter1.out, preview menu 1, 2026-12-02)

MISMATCH rows (7, all ±0, all chrome-region cells):
  sample(52,312) got 8CFF42FF want 00778800 — ±0 MISMATCH
  sample(66,326) got 00778800 want 001111DB — ±0 MISMATCH
  sample(66,390) got 002222DB want 9CBDBDFF — ±0 MISMATCH
  sample(146,390) got 003131FF want 00778800 — ±0 MISMATCH
  sample(98,390) got 00778800 want 001111DB — ±0 MISMATCH
  sample(66,358) got 003333B6 want 9CBDBDFF — ±0 MISMATCH
  sample(146,358) got 11BBDDDB want 00778800 — ±0 MISMATCH

PASS/FAIL lines (verbatim):
  PASS CA-1..CA-12 spawns: rc=3/3/3/9/9/9/9/9/9/9/9/2 (ids 1-12; CA-R1..4 ids 9-12 firing)
  FAIL R-c ±0 readback: 24/24 exact — 13 chrome G cells (9-slice corners/edges/interior, REAL CI8 x V-bitrep RGB5A3) + 8 T cells (3 gray stems + 5 white) + 3 carried (C1 chrome carry 0x00778800, C2 outside-rect clear, C3 clear)
  gx_menu: vtxdesc_cmds=3 dl_calls=3 clrpos_flushes=0 verts=100 tris=50 presented=1 verify_failures=1
  FAIL R-c stats law (rc-prep §4 SETTLED / datum §4 frozen): vtxdesc_cmds==3 (one per list-header vdesc C/D/str, gx_dl.c:255 semantics), dl_calls==3 (LIST-A dead from green drive), clrpos_flushes==0 (no 0x98 swallow), tris_emitted==50 (chrome 32 + interior 8 + text 10; 4 degenerate zero-area included), verts==100 (64+16+20), 1 frame, 0 verify failures
  == gx_menu R-a+R-b+R-c: 17/19 PASS ==

Page-fnv PASS (chrome-page pin A88C5A36FCE92E31): PASS — "R-c two-source chrome-page fnv == sinbd x hyouji_a TI8x4 expand vs rc-retype §8.1 V-bitrep python mirror pin A88C5A36FCE92E31 (two-source CPU-side)"

## Why this is a sheet-dispute, not a code regression
The 7 failing cells are exactly the 9-slice cells the interior overdraws: LIST-C (chrome
9-slice, seg 0) is drawn, then LIST-D (interior, seg 1) paints the SAME rect (interior
quads at the full rect: header x[50..68] y[310..338], body x[50..162] y[338..361], band
x[50..162] y[361..365], bottom x[50..162] y[365..404]) — so the interior wins every
overlap. Verified: each got value reproduces exactly from the interior quad's texel
(e.g. (66,326) -> header texel(246,16) = 00778800; (66,390) -> bottom texel(16,160) =
002222DB; (52,312) -> header texel(232,2) = 8CFF42FF; (146,390) -> bottom texel(99,160) =
003131FF; (98,390) -> bottom texel(49,160) = 00778800; (66,358) -> body texel(16,100) =
003333B6; (146,358) -> body texel(99,100) = 11BBDDDB). The want table (recomputed this
turn from the real assets) expects the 9-slice corners/edges visible — i.e. the frame on
top — which is not what the trio's geometry + drive order (frame then interior, rc-slice
§3 + datum §5(a)) produces. The trio's geometry (interior at same origin, w=112) is
inconsistent with its own want table. Neither pure order makes all 24 cells pass with
that geometry (under frame-on-top, G-D13 (106,387) reads bottom-edge texel(56,77) =
9CBDBDFF, not the want 00778800). This is a sheet/geometry inconsistency in the trio,
not an engine defect: vertex stream, stats law, and the draw order are byte-identical to
the trio's own drive law.

## Delta-zero subjects (verified same-run)
- gx_dl: 30 frames, 15 dl_calls, verts=120 tris=60, presented=30, verify_failures=0, PASS
- preview dl: driver rc=0, dump hook fired
- preview logo (fixture): 13/13 PASS
- preview logo-genuine: 13/13 PASS
- preview frames-genuine: 24/24 PASS
- run_window.sh: gx_window rc=0, gx_logo 13/13, gx_logo_av1 10/10, rc=0
- run.sh: rc=0, 15 EXIT=0 greps (hg3_input double-echoes; 14 distinct legs), BRINGUP GREEN

## Not seated
- R-c' reseat (phase B / P3-RC-RESEAT-1) NOT dispatched: the menu is 17/19 with 7 MISMATCH
  rows; the multibind commit's message cannot honestly carry the 19/19 PASS +
  verify_failures=0 + run.sh rc=0 gate rows (run.sh rc=0 IS green). Per card §1, do NOT
  dispatch R-c' against an unproven message.
- NOT a want-retype: values retype only via a retype card consuming the MISMATCH rows.

## Expected-at-landing (NOT fabricated)
- 19/19 PASS, verify_failures=0, 0 MISMATCH rows — NOT achieved (see above).
- CA-R3 trips because of the moved bind (not interior overdraw) — NOT verified; the canary
  currently trips on the interior overdraw (G-C1 reads header texel 00778800 != want
  001111DB).

---
**P3-L2-STAMP-9 (2026-12-02) — multibind-stop-1 landing-errata stamp (append-only, zero-build, own-path explicit pathspec; trio committed b21b669, 0 M; submodule 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Stale lines :1 ("R-c' NOT seated") / :10 ("menu is 17/19 with 7 MISMATCH rows") / :65 ("R-c' reseat NOT dispatched").
Corrected: R-c' reseat LANDED — P3-RC-RESEAT-2 `b21b669` (CA-11 hunk; 19/19 + run.sh rc=0; trio committed; 0 M; menu 19/19 LANDED-TRUTH; RB_CANARY_MAX 12 @:57; CHECK 9; spawn 13/12; A88C5A36 >=1 (2); driver 616L; preview.sh 342L). The 17/19 sheet-dispute record stays the canonical post-engine-landing record — it is history, not the current verdict.
Re-check: `git log -1 --format=%s --grep '^P3-RC-RESEAT-2'` -> P3-RC-RESEAT-2.
