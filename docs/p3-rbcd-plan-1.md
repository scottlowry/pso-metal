# P3-RBCD-PLAN-1 — collision-free landing order for R-b/R-c/R-d on the four shared gx_menu files (2026-11-28)

Zero-build integration plan (card t_rbcdplan). Host cites re-opened THIS turn at HEAD `efbce76`
via `git show HEAD:<path>` (all four files dumped with line numbers; `git log 13a01a7..HEAD` proves
none of the four, nor `font_test.cpp`, moved since the anchor-audit tip — the four files are
byte-stable since R-a landed). Submodule READ-ONLY @`6b38b53837` (transitioning `e8000a1d9`);
era cites inside the rungs' sheets are pinned-immutable (anchor-audit scope note). Sheets read in
full: p3-rachrome-1 (R-a, LANDED `00c498c`), p3-rb-text-1 (R-b), p3-rc-slice-1 (R-c),
p3-rd-tree-1 (R-d), p3-menustrings-1 (string seeds; cites at same tip `efbce76`), AGENTS.md.

## 1. Per-file hunk map (HEAD `efbce76` line cites; what each rung ADDS; pairwise conflicts)

**`host/gx/dl/gx_menu_dl.h` (158 lines).** Zones: :26 f32w, :38 `GX_MENU_W`, :40-41 word-count
macros, :48-81 `gx_menu_build_list_a`, :87-103 `gx_menu_build_list_b`, :109-117 R-a geometry
constants, :122-147 concrete `gx_menu_list_a`, :149-157 concrete `gx_menu_list_b`, :158 `#endif`.
- R-b ADDS (sheet §3): `GX_MENU_LISTBS_WORDS` macro at :41 band; slot/advance constants; `GxMenuGlyph`
  + `gx_menu_build_list_b_str` (~18 ln) + `gxh_ci4_expand_ti8x8` (~14 ln) + concrete §2 128-word
  array — one mid-file macro hunk + one tail block inserted before :158.
- R-c ADDS (sheet §6.1): LIST-C 392-word + LIST-D 104-word concrete arrays + builder-law comment —
  one tail block, also before :158.
- R-d ADDS (sheet §2.2): `GxMenuWinNode` + `gx_menu_draw_window` (~45 ln) tail, AND EDITS :109-157
  (R-a LIST-A/LIST-B constants+tables demote to canary fixtures).
- CONFLICTS: R-b×R-c — both insert at the same `#endif` anchor (:157/158) → tail collision.
  R-d×both — demote-edit touches :122-157 that they extend around + anchor moved. Sequential
  landing re-anchors each tail at lane intake → clean; any two in one tree = 3-way line conflict.

**`host/gx/dl/gx_menu_driver.cpp` (293 lines).** Zones: Z1 supply `build_ci8_fixture` :41-70;
Z2 CH-1 plant :72-85 + `g_white1x1` :87; Z3 `drive()` :89-99; Z4 `sample_exact` :101-115
(`unsigned got[16]` cap :104); Z5 cells `g_xs/g_ys/g_want` :117-129 (arrays sized [9]);
Z6 `canary_main` :133-194 (switch :146-193, `default:` :190-192); Z7 `drive_swap` :196-206;
Z8 `spawn_canary` :208-231; Z9 `main` :233-293 — spawn list :239-247, boot/supply :249-255,
two-source gate :257-269, drive :271, dump :273 (`/tmp/menu_dump.ppm`), sample :275-277,
stats CHECK :283-286.
- R-b: + loader (~10 ln) & CI4 twins (~25 ln) after Z1; Z2 white bind deleted-or-fixture (sheet §1
  law 2); Z3 rewrite (CI4 single-bind, LIST-A+B one batch); Z5 9→11 cells; Z6 cases 6-7 + default
  msg; Z9 two-source append :269, spawn +2 lines :247, stats :283-286 (tris 12→20).
- R-c: Z1 REPLACED (real sinbd×hyouji_a fopen+header parse, sheet §4); Z3 rewrite (sheet §3 order);
  Z5 13 G cells (+carry); Z6 cases 8-11; Z9 stats (dl_calls≥3, tris — see §3 below).
- R-d: Z9 +live-handle gate :255.5 (BEFORE any GX call, RD-CA-0 law); Z3 → tree dispatch loop;
  Z4 buffer bump (27 > 16); Z5 27 cells; Z6 cases 12-14; Z9 stats :283-286 (dl_calls==5).
- CONFLICTS: Z3, Z5, Z6-insert-point, Z9-stats are rewritten by EVERY pair — R-b×R-c, R-b×R-d,
  R-c×R-d all hard-conflicting. Z1 collides R-b×R-c (append-after-:70 vs replace-:41-70 overlap).
  No pair lands in one tree.

**`host/gx/dl/gx_dl.mk` (142 lines).** `menu` target :29/:33, rules :92-108 (`MENUXXFLAGS` :97-98,
driver.o :99-102 — deps ALREADY list `gx_menu_dl.h`+`gx_logo_clut.h` :100, link :104-106).
All three sheets declare UNCHANGED — verified true: zero new C in replay, same TU, no new objects
or flags. **Zero hunks from any rung → conflict-free.**

**`host/gx/preview/preview.sh` (315 lines).** Zones: usage :6, whitelist :52-53, menu block
:172-193, DRIVER/DUMP select :194-201 (:197 `menu`→`/tmp/menu_dump.ppm`), loop dispatch :301-305
(:303 `menu`→`iter_frames`). All three sheets claim `menu` subject UNCHANGED — **FALSE for R-b/R-c
(cite-rot/hazard, see §4 H2)**: R-b's loader is fail-closed (`rc=2` when `GX_MENU_FON`/`GX_MENU_GVP`
absent, rb §3) and the menu block exports NO asset env (header :172-174: "pure fixture regime, no
local_assets gate") → `preview.sh menu` goes red the moment R-b lands; R-c same for its chrome
GVR/GVP supply. R-b: one hunk inside :175-193 (+FON/GVP export, fail-closed `exit 3` grammar of
:119-125). R-c: extend the SAME block (+chrome export). R-d: zero. R-b×R-c collide at :175-193 if
parallel; sequential fine. R-d: zero.

## 2. Recommended landing sequence + rationale + gate independence

**R-b → R-c → R-d, strictly serial in the seat queue** (matches rd §4's declared order; total
≤3+≤3+≤4 = ≤10 build events). "Data-only first" (R-c tables alongside R-a, pre-loader) is REJECTED:
(1) R-c's own stats law needs R-b's font batch — dl_calls≥3 (rc §5) is C+D+B, and its tris law
says "+ glyph leg's prior count" — an inert-table landing has no green gate to run;
(2) the tail-append anchor conflict just moves to the rebase;
(3) it burns a seat event for zero risk reduction.
R-b first is minimal-risk: its LIST-A carry rides the CI4 page via the texel(0,0)=WHITE coherence
law (rb §1 law 2), so R-a's 9-cell grammar survives inside R-b's 11 — every rung's diff rewrites
the PREVIOUS rung's exact zone set, one author per rewrite.

Gate independence (no rung's green needs a later rung):
- R-b green = rb §4 alone: 11 cells ±0, tris 20, RB-CA-6/7 trip + CA-1..3/CH-1/2 carry. Needs: R-a ✓(landed), local FON/GVP ✓(pinned fns rb §1).
- R-c green = rc §5 alone: 13 G cells + R-b's 8 T carried, dl_calls≥3, CA-R1..4 trip + carry. Needs R-b (earlier) only.
- R-d green = rd §3: 27 cells, dl_calls==5, RD-CA-0..2 + full 14-canary roster. Needs R-b+R-c (earlier) only.
Swap-in hazard: R-c's 96×96 tile fnvs (rc §5) re-pin on `f256_hyouji_b`/`b256_mainmenu` landing
(supply-gap staging) — that re-pin belongs to R-c's gate only; R-d carries R-c's settled cells, so
a later asset swap touches one rung, not three.

## 3. Combined-stats law — one coherent meter for the merged gx_menu gate suite

Meter = the driver's stats line (grammar :280) + cell census + canary roster; **all numbers
builder-derived (Σ over concrete arrays), sheets quoted only as prior arithmetic.** Quad→tri law:
n quads = 2n tris (degenerate quads emit zero-area tris and STILL count).

| rung | tris law (arithmetic) | verts | dl_calls | cells ±0 |
|---|---|---|---|---|
| R-a (landed) | fan 2 + bands 4q·2=8 + glyph 1q·2=2 = **12** | 4+16+4=24 | 2 | 9 |
| R-b | fan 2 + bands 8 + string 5q·2=10 = **20** | 4+16+20=40 | 2 | 11 (8T+3C) |
| R-c | chrome C 16q·2=32 + D 4q·2=8 = **40**, + string carry 10 = **50** | 64+16+20=100 | 3 | 13G+8T+3C |
| R-d | parent C+D 40 + child C+D 40 + string 10 = **90** | 2·(64+16)+20=180 | 5 | 27 = 6 D-P + 13 G + 8 T |

Two flagged discrepancies R-d receipt settles (do not force):
1. rc §5 prints `2·(16+4+4)=48` — double-counts the 4 degenerate row-2 quads already inside
   LIST-C's 16 (rc :120-122). Builder count = 40. rd §3 already demands R-c's lane settle this.
2. rd §3's 90 excludes a viewport-fill fan; that is CONSISTENT only because R-c dropped LIST-A
   (fan+bands) entirely — parent interior rides LIST-D stretch rows at 640×480 (RD-D2/D4). If the
   R-d lane re-adds the era `draw_viewport_fill` fan (:758 leg), meter = 92/184 verts, dl_calls
   still 5 (fan rides parent's C call as 2nd vdesc, R-a LIST-A precedent). Receipt prints whichever
   the arrays emit.
Retired cells: R-b C1 (52,312)→G-set replaces, C3 (10,10)→dies under full-screen parent (RD-D2).
Invariants every rung: `clrpos_flushes==0`, `frames_presented==1`, `verify_failures==0`;
`vtxdesc_cmds`: R-b 3, R-c 2 (TEX0 never goes off), R-d 2-3 (fan decision). Final canary roster:
14 numbered branches = CA-1..3, CH-1/2 (n=1..5) + RB-CA-6/7 + CA-R1..4 (n=8..11) + RD-CA-0..2
(n=12..14).

## 4. Shared hazards

- **H1 last-bind composition (SATISFIED — no rung needs a re-order).** One surviving bind order
  covers all three laws: `boot → set_texture(CI8 real) → [parent C][parent D][child C][child D] →
  set_texture(CI4 font) → [string B] → flush/present`. Chrome shares the one CI8 batch (rc §3),
  font is its own batch (rd §2 verdict), R-a's law "TEX0-off + white bind" is retired by R-b's
  era-true texel(0,0)=WHITE coherence on the CI4 page (rb §1 law 2) — R-c's §3 order is a strict
  superset of R-b's drive, R-d preserves it per-node. The bind that CANNOT exist: text batch
  interleaved between chrome lists (violates rc §3) — RD-CA-1 already trips order swaps.
- **H2 preview.sh false "UNCHANGED" claim** — rb §5 / rc §6 / rd §2 all claim it, but the fail-closed
  loaders prove otherwise (§1 above). Fix assigned: R-b lane edits block :175-193; R-c extends.
- **H3 subject grammar collision** — keep ONE subject name `menu` across all rungs. Adding
  `menu-text`/`menu-tree` subjects means every rung edits the shared lines :6, :52-53, :197, :303
  — a guaranteed 3-way conflict, and owner grammar stays "preview.sh menu N" for every rung.
- **H4 dump-hook filename** — all rungs ride `/tmp/menu_dump.ppm` (:197/driver :273). Safe:
  serial seat ⇒ never concurrent; OUTDIR stamps (`/tmp/preview-menu-<stamp>`, :57) separate
  captures. Do NOT mint per-rung dump names (edits :197 + driver :273 every time).
- **H5 `sample_exact` buffer cap** — `got[16]` at :104 + `n>16` reject: R-d's 27 cells overflow it.
  R-d lane bumps (e.g. [32]); R-b (11) and R-c (13+carry ≤ 24 — R-c lane checks its own total) fit
  or need the same bump — assign buffer-size to whichever rung first exceeds 16.
- **H6 canary numbering** — reserve bands 1-5 R-a / 6-7 R-b / 8-11 R-c / 12-14 R-d; the shared
  `default:` branch (:190-192, hardcoded "1..5") is edited by every rung — R-b makes the message
  data-driven once, killing three repeated hunks. RD-CA-0 must gate BEFORE any GX call (stats show
  `dl_calls==0` on trip) — cannot be planted pre-R-d (no tree yet).
- **H7 tail-anchor drift** — every dl.h append moves :158; each lane re-anchors `#endif`/default/
  stats cites against live HEAD at intake, never against this doc's shas (lane law).
- **H8 rc env-var names unspecified** — rc §4 says "fopen env grammar identical to logo V5-S2" but
  the logo vars are `GX_LOGO_GVR/GVP`; chrome supply vars are unnamed in the sheet. R-c lane picks
  `GX_MENU_*` names (clash with rb's `GX_MENU_GVP` for the FONT TLUT! — rename or namespace now,
  e.g. `GX_MENU_GVR`+`GX_MENU_CLUT` for chrome), and preview :175-193 exports match.
- **H9 cite-rot carry** — anchor-audit already corrected rachrome: `GXVert.h:151→:172`,
  `font_test.cpp:24→:26` (the v-span precedent rb §1/rb-table rows inherit). Use corrected lines.
- **H10 pin transition** — `6b38b53837→e8000a1d9` in flight: era cites in all four sheets are
  pinned-immutable; landing lanes type from sheets, never chase the new tip mid-run (fleet SOP).

## 5. One-screen recipe table (seat lanes follow verbatim)

| rung | files | insert-points (HEAD `efbce76`) | gates | events |
|---|---|---|---|---|
| R-b | `gx_menu_dl.h` E, `gx_menu_driver.cpp` E, `preview.sh` E, doc | dl.h: macro @:41, block before :158; drv: fns @:70/:87, Z3 :89-99, Z5 :117-129, cases @:190, spawn :247, stats :283-286; prev: :175-193 +FON/GVP | 11 cells ±0, tris 20, dl_calls 2, RB-CA-6/7 trip, CA-1..3/CH-1/2 carry | ≤3 |
| R-c | dl.h E, drv E, preview.sh E, doc | dl.h: tail post-R-b (LIST-C/D); drv: Z1 :41-70 replace, Z3, Z5, cases, stats; prev: extend same block +GVR/CLUT (H8 names) | 13 G + 8 T cells, dl_calls 3, tris 50 (40+10; settle 48-vs-40), CA-R1..4 trip + carry | ≤3 |
| R-d | dl.h E, drv E, `data/gx_menu_tree_law.tsv` N, doc | dl.h: tail + demote :109-157; drv: gate @:255, Z3 dispatch, Z4 :104 bump, Z5 27 cells, cases, stats :283-286 | 27 cells ±0, dl_calls 5, tris 90-or-92 builder-derived, RD-CA-0..2 trip, full 14-canary roster, 286/285 ladder green | ≤4 |

Order law: serial, R-b → R-c → R-d; two rungs NEVER share one tree (any pair conflicts in ≥4
zones); every rung keeps `preview.sh menu 1` green (H2 fix rides inside the rung that breaks it);
`gx_dl.mk` untouched by all three.

Discipline: zero builds, zero launches; submodule object-level reads only @`6b38b53837`, checkout
untouched; disc paths never printed (path-class only); own-path add, no -A/amend/push, board
untouched (card t_rbcdplan). *Claims==stat: this file only.*
