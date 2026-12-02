# P3-RC2-RETYPE-1 — Sheet-dispute retype card: R-c' 7 MISMATCH rows (zero-build, partial)

Date 2026-12-02. Lane: RC2-RETYPE (sheet-dispute adjudication, NOT a seat). Branch main @ `2082ffb`
(engine landed) + stop-datum `0d27f31` (menu 17/19, 7 MISMATCH rows, sheet-dispute, NOT a regression).
Three dirty trio files (`host/gx/dl/gx_menu_dl.h`, `host/gx/dl/gx_menu_driver.cpp`,
`host/gx/preview/preview.sh`) = R-c' seat-lane payload: READ-ONLY here, never edited/staged/reverted.
No build, no compile, no preview run, no `make`. stdlib-python mirrors only. Submodule gitlink
`8369a016f` untouched (object-level reads only). No kanban. No push. Claims==stat: this file only.

## 0. Scope + the one-line answer

**Fix side = WANT-side (retype the 7 chrome-carry/chrome-cell want rows to the interior texels).**
The LIST-D geometry is era-true and STAYS. The 7 MISMATCH rows are 9-slice chrome cells that
LIST-D (interior, full-rect quads at same origin, w=112) overdraws while the want table expects
frame texels. Under the era law (TWindowMenuMainMenu::draw_frame @ `8369a016f`) the interior is
drawn at the FULL frame origin, same as the chrome — NOT inset. The interior overdraws the chrome;
the chrome is visible only in the regions LIST-D does not cover. The want table is wrong for those
cells.

## 1. Authorities cited (deferred, not re-derived)

- 7 MISMATCH rows verbatim: multibind-stop datum `0d27f31` (docs/p3-multibind-stop-1.md) — rows,
  got values, and the interior-texel reproduction are recorded there and re-verified here via the
  landed-branch mirror.
- Frozen word tables + roster composition: rc-seat-datum §4 (docs/p3-rc-seat-datum-1.md) — LIST-C
  392u / LIST-D 104u, 24-cell roster 13G+8T+3C, C2 flip law.
- Governing meters: meter-ledger ERRATA-7 (`112a2f2`) — menu 19/19 post-R-c', RB_CANARY_MAX 12 @:57,
  CHECK 9, spawn 13/12, A88C5A36 ≥1.
- Sheet prose: rc-slice §5 (13 G-cell wants, texel idx/coords) + rc-retype §8.1 (V-BITREP wants).
- Landed C branch mirror: `gxh_rgb5a3_rgba8` V-bitrep (bit15=1 → RGB555 opaque `(v>>10)<<3|(v>>10)>>2`;
  bit15=0 → RGBA444 `(v>>8)<<4|(v>>8)`, α=`(a<<5)|(a<<2)|(a>>1)`) + `gxh_pal8_clut_expand_ti8x4`
  TI 8x4 addressing (32B/tile, w=h=256, tw=32), both from committed `host/gx/dl/gx_logo_clut.h` @HEAD.
  Mirror verified: chrome page fnv == `A88C5A36FCE92E31` (rc-retype §8.1 V-bitrep pin) — the mirror
  reproduces the landed law, and every got value below reproduces from the interior quad's texel.

## 2. Era law — interior geometry (why geometry stays)

Era (TWindowMenuMainMenu.cpp @ `8369a016f`, :325-407): `q.x0 = frame->x`, `q.y0 = frame->y + y`;
header corner 18×28 px at (frame->x, frame->y); top strip full-w below it (23 px); body loop 4-px
rows (h=6 → one 4-px row, step-4 because h<16); bottom quad full-w (39 px) at y=55; all at the FULL
frame origin, w = frame->w. `setup_content_frame` (:409-419) sets CLIP bounds only (x+10, y+51,
x+w-10, y+h-39) — applied to the ENTRIES (clip_and_transform_quad), never to the interior frame.
`init_layout` gives the content context the same pivot as the outer frame (mx=my=0, flags 0x800 set).
LIST-D typed by the trio matches this verbatim: header x[50,68] y[310,338] u[230,248] v[0,28];
top strip x[50,162] y[338,361] u[0,116] v[80,103]; body x[50,162] y[361,365] u[0,116] v[103,107];
bottom x[50,162] y[365,404] u[0,116] v[135,174]. **LIST-D is NOT inset in the era. Insetting it would
be WRONG. Geometry side: no hunk.**

## 3. Per-row verdicts (all 7 disputed rows + the 2 adjacent verified rows)

Interior quad coverage of the cells (era law): header corner covers x[50,68] y[310,338]; top strip
covers x[50,162] y[338,361]; body covers x[50,162] y[361,365]; bottom covers x[50,162] y[365,404].
Chrome is visible only in x[68,162] y[310,338] (right part of top band) and y[404,406] (2-px bottom
strip).

| cell | screen px | chrome want (old, DEAD) | interior quad | interior texel | interior value (era law) | verdict |
|---|---|---|---|---|---|---|
| C1 (52,312) | 52,312 | 00778800 (TL corner texel(2,2) idx1) | header corner | (232,2) | **8CFF42FF** | **RETYPE → 8CFF42FF** |
| G-C1 (66,326) | 66,326 | 001111DB (TL corner texel(16,16) idx2) | header corner | (246,16) | **00778800** | **RETYPE → 00778800** |
| G-C3 (66,390) | 66,390 | 9CBDBDFF (BL corner texel(16,80) idx3) | bottom | (16,160) | **002222DB** | **RETYPE → 002222DB** |
| G-C4 (146,390) | 146,390 | 00778800 (BR corner texel(80,80) idx1) | bottom | (99,160) | **003131FF** | **RETYPE → 003131FF** |
| G-C6 (98,390) | 98,390 | 001111DB (bottom edge texel(48,80) idx2) | bottom | (49,160) | **00778800** | **RETYPE → 00778800** |
| G-C7 (66,358) | 66,358 | 9CBDBDFF (left edge texel(16,48) idx3) | top strip | (16,100) | **003333B6** | **RETYPE → 003333B6** |
| G-C8 (146,358) | 146,358 | 00778800 (right edge texel(80,48) idx1) | top strip | (99,100) | **11BBDDDB** | **RETYPE → 11BBDDDB** |
| G-C9 (98,358) | 98,358 | 00778800 (mid band texel(48,48) idx1) | top strip | (49,100) | 00778800 | **KEEP** (coincidental pass: interior texel == chrome want; passes either way) |
| G-D11 (106,363) | 106,363 | 00778800 (body texel(58,105) idx1) | body | (58,105) | 00778800 | **KEEP** (interior cell, correct as-is) |
| G-D12 (59,324) | 59,324 | 00778800 (header texel(239,14) idx1) | header corner | (239,14) | 00778800 | **KEEP** (interior cell, correct as-is) |
| G-D13 (106,387) | 106,387 | 00778800 (bottom texel(58,157) idx1) | bottom | (58,157) | 00778800 | **KEEP** (interior cell, correct as-is) |

Interior-texel values above verified via the landed-branch mirror on real assets (chrome page fnv
`A88C5A36FCE92E31` == rc-retype §8.1 pin) and reproduce the stop-datum got values verbatim. Chrome-texel
wants re-verified from rc-slice §5/rc-retype §8.1 (idx column, V-bitrep α column).

Cross-check rule (sheet prose vs landed mirror): all 7 interior values match the stop-datum got
values byte-for-byte; no row disagrees → no UNRESOLVED-ORACLE rows. The chrome wants that were kept
(G-C2/C5/C10 — exposed cells) are unchanged.

## 4. Fix-side verdict

**WANT-side (7 cells).** LIST-D geometry: NO hunk (era-true). LIST-C geometry: NO hunk (era-true).
Want table (`g_want[]` in `gx_menu_driver.cpp`): 7 cells retyped to the interior texels.
Green gate (24/24) passes under the interior-on-top drive after the retype. Neither pure order
fails: interior-on-top passes 24/24; frame-on-top fails G-D13 (stop-datum §3.2: chrome bottom-edge
texel(56,77) = 9CBDBDFF != want 00778800) — the era order (chrome first, interior second) is the
surviving one and is already what the trio drives.

## 5. ⚠ Canary teeth side effect (successor must re-anchor)

Retyping the wants kills CA-R3's trip leg: CA-R3 samples G-C1 (66,326), which after the retype reads
the interior texel 00778800 == retyped want → CA-R3 reports "PRESENTED CORRECT" (rc 4) → the canary
gate FAILS. Under the CURRENT wants it trips via the overdraw (G-C1 reads 00778800 != want 001111DB).
**CA-R3's leg must be re-anchored to a chrome-VISIBLE cell** — G-C2 (146,326) is the natural choice:
x=146 ≥ 68, chrome TR corner visible; under bind-after-LIST-C it reads residue → trips ✓.
CA-R1 (TL↔TR u-swap) and CA-R2 (C↔E v-span swap) survive via exposed cells: CA-R1 trips via G-C2
(146,326); CA-R2 trips via G-C5 (98,326). Their CHECK-message wording ("G-C1/G-C2 corners",
"G-C5/G-C7 mismatch") becomes stale for the covered cells — cosmetic, seat's call.

## 6. RC2-RETYPE-READY — reseat-ready verdict line

`RC2-RETYPE-READY — want-side (7 cells); LIST-D/LIST-C geometry stays; CA-R3 re-anchor required.`

Trio hunks a successor seat must apply (against the CURRENT DIRTY trio file, read-only for this lane):

**`host/gx/dl/gx_menu_driver.cpp`** — `g_want[]` table (the 13 chrome G-cell + 3 carried rows, ~:282-309):
- C1 (index 8, `(52,312)`): `PACK(0,119,136,0)` → `PACK(140,255,66,255)` (0x8CFF42FF)
- G-C1 (index 11, `(66,326)`): `PACK(0,17,17,219)` → `PACK(0,119,136,0)` (0x00778800)
- G-C3 (index 13, `(66,390)`): `PACK(156,189,189,255)` → `PACK(0,34,34,219)` (0x002222DB)
- G-C4 (index 14, `(146,390)`): `PACK(0,119,136,0)` → `PACK(0,49,49,255)` (0x003131FF)
- G-C6 (index 16, `(98,390)`): `PACK(0,17,17,219)` → `PACK(0,119,136,0)` (0x00778800)
- G-C7 (index 17, `(66,358)`): `PACK(156,189,189,255)` → `PACK(0,51,51,182)` (0x003333B6)
- G-C8 (index 18, `(146,358)`): `PACK(0,119,136,0)` → `PACK(17,187,221,219)` (0x11BBDDDB)
- CA-R3 case (~:483-494): re-anchor sampled cell from `g_xs[11]`/`g_ys[11]` (G-C1) to `g_xs[12]`/`g_ys[12]` (G-C2, 146,326) so the bind-after-LIST-C leg trips on the chrome-visible cell.
- Optionally re-word CA-R1/CA-R2 CHECK messages (cosmetic).

**`host/gx/dl/gx_menu_dl.h`** — NO hunk (LIST-C/LIST-D word tables stay era-true).
**`host/gx/preview/preview.sh`** — NO hunk.

## 7. NOT done / not seated

- No trio edit, no stage, no commit of the trio. No engine touch. No build/run.
- The 3 carried cells (C2 (170,370) clear, C3 (10,10) clear) and G-C9/G-D11/G-D12/G-D13 stay as-is.
- Canary re-anchor + green re-verify (19/19 PASS, verify_failures=0) are the successor's seat work.
- The stop-datum's own "do NOT dispatch R-c' against this commit" remains in effect until the seat
  lands the retype + re-verifies.

Discipline: zero builds/launches; stdlib python on untouched local_assets bytes, path-class + hashes
only, bytes never committed; disc paths never printed; submodule gitlink untouched @`8369a016f`; no
kanban; no -A/amend/push; own-path add exactly this file.
*Claims==stat: docs/p3-rc2-retype-1.md*
