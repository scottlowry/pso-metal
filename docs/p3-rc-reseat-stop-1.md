# P3-RC-RESEAT STOP — PARTIAL (reseat NOT landed; CA-R3 canary fails after re-anchor)

Date 2026-12-02. Lane: P3-RC-RESEAT (R-c' reseat WITH retype — seat work for the 7 sheet-dispute
want rows + CA-R3 re-anchor, per `docs/p3-rc2-retype-1.md`). Branch main.
HEAD at dispatch aef5e5e (re-resolved at intake: aef5e5e); HEAD at commit: 597e6cf
(sibling docs-only commit P3-OPENSEET-REBIND-3 landed concurrently — touches no trio file;
trio payload intact: exactly 3 modified files, +319/-17 — R-c' payload + this seat's edits).

## State
- The 7 g_want PACK substitutions + CA-R3 re-anchor were applied to `gx_menu_driver.cpp`
  by exact-needle edits (each needle count==1 before the edit). No hunks to `gx_menu_dl.h`
  or `preview.sh` (per the READY line: both take zero new hunks).
- Menu battery (`sh host/gx/preview/preview.sh menu 1`, OUTDIR /tmp/preview-menu-20261202-101249):
  **18/19 PASS** — the ONLY FAIL leg is CA-R3 (CA-11). **No MISMATCH rows**; 24/24 exact
  readback PASS; stats law PASS; page-fnv PASS.
- CA-R3 re-anchor did NOT trip: the forked child exits rc=4 (want 9) —
  `gx_menu CA-R3: bind-after-LIST-C PRESENTED CORRECT — ±0 gate has NO teeth`.
- Non-menu regression legs are delta-zero (no subject move): dl rc=0 / 0 failures;
  logo 13/13; logo-genuine 13/13; frames-genuine 24/24; run_window.sh rc=0
  (gx_window rc=0, gx_logo 13/13, gx_logo_av1 10/10); run.sh rc=0, 15 EXIT=0 lines
  (14 distinct legs; hg3_input double-echoes).

## Exact captured rows (verbatim from driver-iter1.out, preview menu 1, 2026-12-02)

PASS/FAIL lines (verbatim):
  PASS CA-9 forked child: rc=9 (want 9), stderr 'gx_menu CA-R1 TRIPPED: TL<->TR u-word swap — corner cells read 00778800/001111DB != want 00778800/00EEFFDB' (want 'CA-R1 TRIPPED')
  PASS CA-10 forked child: rc=9 (want 9), stderr 'gx_menu CA-R2 TRIPPED: top-tile<->left-cap v-span swap — edge cells read 00778800/003333B6 != want 003333B6/003333B6' (want 'CA-R2 TRIPPED')
  FAIL CA-11 forked child: rc=4 (want 9), stderr 'gx_menu CA-R3: bind-after-LIST-C PRESENTED CORRECT — ±0 gate has NO teeth' (want 'CA-R3 TRIPPED')
  PASS CA-12 forked child: rc=2 (want 2), stderr 'gx_menu CA-R4 REJECTED: GVRT fmt-low 9->8 parse reject (fail-loud, no silent flat raster)' (want 'CA-R4 REJECTED')
  PASS R-c two-source chrome-page fnv == sinbd x hyouji_a TI8x4 expand vs rc-retype §8.1 V-bitrep python mirror pin A88C5A36FCE92E31 (two-source CPU-side)
  PASS R-c ±0 readback: 24/24 exact — 13 chrome G cells (9-slice corners/edges/interior, REAL CI8 x V-bitrep RGB5A3) + 8 T cells (3 gray stems + 5 white) + 3 carried (C1 chrome carry 0x00778800, C2 outside-rect clear, C3 clear)
  gx_menu: vtxdesc_cmds=3 dl_calls=3 clrpos_flushes=0 verts=100 tris=50 presented=1 verify_failures=0
  PASS R-c stats law (rc-prep §4 SETTLED / datum §4 frozen): vtxdesc_cmds==3 (one per list-header vdesc C/D/str, gx_dl.c:255 semantics), dl_calls==3 (LIST-A dead from green drive), clrpos_flushes==0 (no 0x98 swallow), tris_emitted==50 (chrome 32 + interior 8 + text 10; 4 degenerate zero-area included), verts==100 (64+16+20), 1 frame, 0 verify failures
  == gx_menu R-a+R-b+R-c: 18/19 PASS ==

## Why CA-R3 does not trip after the re-anchor (structural, not a want error)

The landed engine (P3-MULTIBIND-1, segment table in HEAD) records a segment's
`texgen` at call time (`gx_dl.c` `gx_dl_call_display_list`: `texgen = g_texgen`),
then the plant (`drive_rc` bind_after=1) creates slot 0 with the REAL chrome
texture AFTER the LIST-C call already recorded texgen=0 (initial, never bound this
frame). The chrome segment therefore resolves against slot 0 = the real chrome
texture at present time — the bind-after-LIST-C plant is structurally toothless:
no sampled cell (interior-covered or chrome-visible) can observe it.
The retype card's §5 prediction ("under bind-after-LIST-C it reads residue →
trips ✓" for G-C2 (146,326), chrome TR corner) is NOT borne out by the landed
engine; the re-anchor is applied as specified and the leg fails exactly as
captured above. This is an engine/canary design gap — not a want-table error,
and not a reason to touch wants beyond the 7 listed or to edit the engine
(both out of this seat's scope).

## Not landed — STOP
- 19/19 NOT achieved (18/19; CA-R3 rc=4 want 9). The reseat is NOT seated and NOT
  committed: the trio stays dirty in the working tree (the R-c' payload + the 7
  want substitutions + the CA-R3 re-anchor), exactly as dispatched.
- Per the brief's STOP branch: re-dispatch requires an engine-side change
  (e.g., bind-after-LIST-C must record the pre-plant generation rather than 0,
  or a retype-card-sanctioned alternative anchor that trips under the segment
  law) or an explicit integrator ruling — both out of this seat's scope.
- No MISMATCH rows remain; the 7 retyped wants are correct (24/24 exact PASS).
- Delta-zero subjects hold (no subject move).

## Discipline
- Explicit pathspec add+commit over this doc only; trio left dirty; no -A, no amend,
  no push; no kanban; sibling paper-lane docs untouched; submodule gitlink
  8369a016f held; waiver 93f0e5fa held; disc paths never printed; local_assets
  path-class only; no build/writes to trio-foreign files.

*Claims==stat: docs/p3-rc-reseat-stop-1.md (1 file)*
