# P3-RC-PREP-1 — R-c seat-prep refresh at HEAD `6b60620` (card t_rcprep, zero-build)

Purpose: make the R-c seat lane (menu LIST-C/D chrome pages, docs/p3-rc-slice-1.md) pure
typing work. The rbcd-plan (docs/p3-rbcd-plan-1.md) was authored at tip `efbce76`, BEFORE
R-b landed; R-b (`04fc1a1`) rewrote the collision surface. Every zone/hazard below re-read
THIS turn via `git show HEAD:<path>` (working tree never trusted; submodule gitlink read
`git ls-tree HEAD` = `6b38b538372ce6d9bba71d318709940398ae89d3`, checkout untouched, no new
era reads needed — sheet cites are pinned-immutable per plan H10). Landed R-b delta sizes
(`git diff --stat efbce76 6b60620`): `gx_menu_dl.h` +123 (158→281 ln), `gx_menu_driver.cpp`
352 changed (293→453 ln), `preview.sh` +19 net (315→328 ln), `gx_dl.mk` UNTOUCHED.

## 1. Refreshed per-file hunk map at HEAD `6b60620` (R-c edit targets, file:line re-read same-turn)

**`host/gx/dl/gx_menu_dl.h` (281 ln; was 158).** Zones now: :26-29 f32w · :39 `GX_MENU_W` ·
:41-42 LISTA/LISTB word macros · :43-47 LISTBS band (macro @:47, NOT :41 — plan's band claim
landed +6 off) · :49-109 R-a builders · :111-123 R-a constants · :125-162 R-a concrete
arrays · :164-190 R-b comment + slot/advance constants (`GX_MENU_RB_*`) · :192-193
`GxMenuGlyph` · :195-219 `gx_menu_build_list_b_str` · :221-240 `gxh_ci4_expand_ti8x8` ·
:242-279 concrete `gx_menu_list_b_str` · **:281 `#endif` ← R-c tail anchor (plan said :158)**.
R-c ADDS: `GX_MENU_LISTC_WORDS 392u` / `GX_MENU_LISTD_WORDS 104u` at the :47 band; LIST-C
(392 w = 1+64·6+1 term→pad) + LIST-D (104 w = 1+16·6+1→pad) concrete arrays + builder-law
comment as ONE tail block before :281. `grep gx_rc_list` at HEAD = 0 (dl.h and driver) —
tables not yet typed, plan/supply-gap claim still true at this tip.

**`host/gx/dl/gx_menu_driver.cpp` (453 ln; was 293).** Plan zone map re-verified:
- Z1 `build_ci8_fixture` :41-70 → **GONE** (grep 0 hits). Replaced by R-b supply: pins
  :57-62 (`RB_CANARY_MAX 7` @:57 — R-c edits to 11), buffers :64-68, `rb_fnv` :70-75,
  `load_assets` :77-96 (env `GX_MENU_FON`/`GX_MENU_GVP`, fail-closed rc=2 via main :405),
  era-twins :103-124, `build_ci4_page` :125-132.
- Z2 CH-1 :72-85 → now STRING-swap plant :134-147 (+ CA-1 fixture :149-162, `g_pso_ep`
  :164-173, `g_str6/7` :175-177). `g_white1x1` → **GONE** (R-b deleted the bind).
- Z3 drive :89-99 → `drive_str` :179-188, `drive` :189, `drive_swap` :190 (Z7 dissolved
  into a one-liner). R-c rewrite target.
- Z4 `sample_exact` :101-115 → :192-206; **`unsigned got[16]` @:195, `n>16` reject @:196**
  — cap intact, R-c MUST bump (see §3).
- Z5 cells [9] :117-129 → **[11] @:212-226** + CA-7 cells :228-236.
- Z6 canary_main :133-194 → :238-354 (switch :253, cases 1-7 :254-349, data-driven
  `default:` :350-352). R-c adds cases 8-11 before :350.
- Z8 `spawn_canary` :208-231 → :356-379. Z9 main :233-293 → :381-453: spawn list
  :386-397 (7 lines; +4), boot/supply :399-406, two-source CHECKs :408-429 (4 CHECKs incl.
  page-fnv :428), drive :431, dump `/tmp/menu_dump.ppm` :433, sample :435-437, **stats
  single compound CHECK :443-446** (plan said :283-286 — re-anchor; R-c EDITS this CHECK,
  does not append a new block).
- R-c supply = NEW chrome block after :132 (statics `g_gvr[65552]`/`g_clut[528]`/
  `g_rgba[256·256·4]`, extend `load_assets` with `GX_MENU_GVR`/`GX_MENU_CLUT`, fail-loud
  parse GVPL fmt==2 / GVRT fmt-low==9 / dims 256², expand via landed
  `gxh_pal8_clut_expand_ti8x4` (gx_logo_clut.h:134 anchor, rc §4)).

**`host/gx/preview/preview.sh` (328 ln; was 315).** usage :6 · whitelist :52-53 · menu block
now **:172-206** (FON/GVP fail-closed :180-187, export :188, marked-skip preflight :189-205)
· DRIVER/DUMP select :207-214 (:210 `menu`→`/tmp/menu_dump.ppm`, `WINNAME=gx_menu`) ·
`iter_frames` :261-306 · dispatch :314-318 (:316 `menu`→`iter_frames`). R-c hunk = extend
:180-188 (+GVR/CLUT presence checks + export, same exit-3 grammar) — ONE hunk, post-R-b.

**`host/gx/dl/gx_dl.mk` (142 ln).** `menu` :33, driver.o deps :99-101 already list
`gx_menu_dl.h`+`gx_logo_clut.h`, link :104-106. R-c adds zero objects/flags → **zero hunks
re-verified** (rc §4 "Zero new C").

## 2. Plan §4 hazards H1–H10 vs landed code

- **H1 PARTIALLY FALSE.** rc §3 snippet's text leg calls `gx_menu_list_b` (R-a single-glyph,
  4 verts/2 tris) — R-b retired that leg for the string: landed `drive_str` rides
  `gx_menu_list_b_str` (20 verts/10 tris, driver :184). "R-c §3 order is a strict superset
  of R-b's drive" holds ONLY if R-c types `gx_menu_list_b_str` as the text batch; typing §3
  verbatim breaks all 8 T cells and the 50-tris law. (Also rc §3's `g_rgba` CI8 expand and
  LIST-A-replacement exist nowhere at HEAD — all NEW R-c code.)
- **H2 VERIFIED-FIXED.** R-b lane landed the preview export (:179-188, exit-3 :186); R-c
  extends the same block.
- **H3 VERIFIED.** single subject `menu` at :6/:52/:210/:316; no new subject.
- **H4 VERIFIED.** `/tmp/menu_dump.ppm` driver :433 + preview :210; keep.
- **H5 STALE-ASSIGNMENT.** cap still 16 (:195). R-c total = 13G+8T(+3C) = 21–24 > 16 →
  the bump is R-c's duty, not R-d's (plan left it "whichever rung first exceeds 16").
- **H6 VERIFIED, half-done.** bands 1-5/6-7 landed; `RB_CANARY_MAX` :57 hardcodes 7 —
  R-c edits constant + adds cases 8-11; data-driven default :350-352 serves (plan's
  "kill three repeated hunks" already paid by R-b).
- **H7 CONFIRMED.** every anchor moved: #endif 158→281, driver zones shifted ~+160,
  preview menu block 22→35 ln. Plan §5 recipe cites are DEAD at this tip — use §1 here.
- **H8 RESOLVED by R-b.** landed code pins chrome names `GX_MENU_GVR`/`GX_MENU_CLUT`
  (driver :11-12, preview :175-176; neither exported yet — grep 0 hits). R-c must use
  exactly these names.
- **H9 VERIFIED.** font_test.cpp at HEAD: :26 wrong-v-span comment, twins :178/:187/:196,
  F0 pins :220-221, seat read :1248-1254, GVP pin :1271, loader grammar :1626-1635 — all
  exact this turn.
- **H10 VERIFIED.** gitlink @6b38b53837; type from sheets, do not chase `e8000a1d9`.

## 3. Supply state (local_assets re-censused THIS turn; path-class names only)

Case-insensitive `ls host/bringup/local_assets/`: **ALL 12 staging names ABSENT — 0 arrivals
since p3-supply-gap-1.** `f256_hyouji.prs`, `f256_hyouji_b.gvp`, `b256_mainmenu.gvp`,
`f256_hyouji_c.gvp`, `f256_actionpallet_a/b/c.gvp`, `r256_symparts.gvp`,
`f256_duelcount.gvp`, `f256_carsol.gvp`, `TextEnglish.pr2`, `TextEnglish.pr3` — none exist
(no case-variant either). R-c minimum-viable swap-in set = 0/3. **R-c is NOT blocked**:
it lands on the stand-in pair, both present and re-hashed this turn (fnv1a64 == rc §1a
goldens): `sinbd.gvr` 65552 B (0x10010) fnv `580CC3F5451A3EDC` sha1
`874ec33708e6901099bd2f00928df77d1792fcd5`; `hyouji_a.gvp` 528 B (0x210) fnv
`7818A36ACF96C1EB` sha1 `428b4d90dadf0b528ff0891c57479c8c77723899`. Font pair R-b rides also
match: `S18all04.fon` 650880 B fnv `9FC7883109C94D02`; `b256_menutext01_e.GVP` 48 B fnv
`BD4DD1C8E5D4569E`. Swap-in (Scott's staging pass) re-pins §5 G-cell wants + tile fnvs —
that re-pin belongs to R-c's gate only (plan §2 hazard, still accurate).

## 4. R-c canary/gate table — re-derived per combined-stats law, array arithmetic shown

Header-word decode (nverts = `(w>>8)&0xFFFF`; quads = nverts/4; tris = 2·quads):
LIST-C `0x84004000` → 64 v → 16 q → **32 tris** (degenerate row-2 4 q INCLUDED; rc §5
`2·(16+4+4)=48` double-counts them — SETTLED: chrome = 32+8 = **40**); LIST-D `0x84001000`
→ 16 v → 4 q → **8 tris**; string `0x84001400` → 20 v → 5 q → **10 tris** (R-b carry).

| meter | arithmetic | R-c green |
|---|---|---|
| tris_emitted | 32+8+10 | **50** |
| verts_decoded | 64+16+20 | **100** |
| dl_calls | C, D, str (LIST-A's 2 calls die; R-b's 2 → 3) | **3** |
| vtxdesc_cmds | plan §3 says 2 (one per batch); rc §3 snippet emits 1 (text shares chrome desc) — LANE-TYPED, assert what the drive emits | 1-or-2 |
| cells ±0 | 13 G (rc §5 G-C1..C10+G-D11..13) + 8 T carry (landed :212-222) + 3 C carry (:223-225; C2 fate open, §6) = 21–24 | >16 ⇒ bump `got[16]`→`got[32]` @:195/196 |
| invariants | clrpos_flushes==0, frames_presented==1, verify_failures==0 | carried |
| two-source | R-b's 4 CHECKs (:417/:419/:426/:428) + chrome-decoded 256² fnv vs python mirror (rc §1a `924D6BE10A84FFE4` on stand-ins) | +1 |

Canary roster n=8..11 (rc §5), rc values per landed trip grammar:
`CA-R1` TL↔TR quad u-words → G-C1/G-C2 ±0 trip → **rc 9** (CH-1 class); `CA-R2` C↔E band
v-spans → G-C5/G-C7 mismatch → **rc 9**; `CA-R3` CI8 bind AFTER LIST-C → chrome reads
residue → **rc 9**; `CA-R4` feed `TextureEnglish.gvm` first GVRT (fmt 0xa08, low≠9) into
supply parse → loud fail-loud reject **rc 2** (boot/supply class — parse lives in
`load_assets`, not the DL walk; rc §6's stale "rc=3/env trip" predates R-b's rc-9 grammar —
see §6), `rc 4` teeth-guard if inert. Bad n=12 → **rc 2** via default :350-352 (constants
`RB_CANARY_MAX` 7→11). Spawn list gains 4 lines after :397; stats CHECK :443-446 rewrites
to `dl_calls==3 && tris==50 && verts==100` (+ vtxdec per typed drive).

## 5. Landing-order deltas caused by R-b (what the plan got wrong/stale)

1. rc §3 text leg `gx_menu_list_b` → **must be `gx_menu_list_b_str`** (H1 falsified; 50-tris
   / 100-verts / 8T-carry laws all hinge on it).
2. "R-c: Z1 REPLACED (:41-70)" unanchored — `build_ci8_fixture` no longer exists; R-c adds
   a NEW chrome supply block (after :132) + `load_assets` extension, replacing nothing.
3. H5 buffer bump transfers from R-d to **R-c** (24 cells vs cap 16).
4. All plan §5 recipe insert-cites stale: tail anchor :158→**:281**; stats :283-286→
   **:443-446 (edit the compound CHECK)**; preview :175-193→**:180-188**.
5. H8 names no longer "pick now" — **pinned** `GX_MENU_GVR`/`GX_MENU_CLUT` in landed
   comments; lane just types them.
6. White-bind drop + TEX0-off retirement already executed by R-b (driver header :8-10) —
   rc §3's DROP notes are historical, zero remaining work.
7. New shared line the plan never mapped: `RB_CANARY_MAX` @driver :57 (in R-b's supply
   block) — R-c must edit it (7→11).
8. `GX_MENU_LISTBS_WORDS` landed at :47, not ":41 band exact"; LIST-C/D macros join :47 band.
9. vtxdesc_cmds R-c: plan 2 vs rc-snippet 1 — unresolved-by-design, gate text must match
   the typed drive (meter = builder-derived law, plan §3 preamble).
10. Plan §2 swap-in-hazard paragraph still accurate (stand-ins fnv-verified this turn);
    "R-c green needs R-b only" — re-confirmed, supply-0/12 does NOT block the landing.
11. Two-source precedent expanded by R-b (4 CHECKs incl. CPU-side page fnv) — R-c should
    mirror with the chrome page-fnv CHECK; plan §3's gate row didn't list it.
12. `drive_swap` (plan Z7) dissolved to one-liner :190 — no zone to preserve.

## 6. Open questions (NOT findings — lane decides, do not force gates)

1. `CA-R4` rc class: supply-parse reject returns via `load_assets` = rc **2** (recommended,
   boot/supply fail-closed grammar) vs rc 3 (decoder-loud class, rc §6's stale note).
2. `vtxdesc_cmds` 1 vs 2 (§4 above) — which drive shape gets typed.
3. C2 (170,370) carry cell: new frame rect (50,310)-(162,406) leaves x=170 OUTSIDE chrome →
   want flips from black to clear `0x03070BFF`, or drop the cell (13G+8T+2C=23). Plan §3
   addresses C1/C3 fates only.
4. LIST-C/D two-source: rc §4 declares zero new C (concrete arrays only) while §1c gives a
   builder LAW — does the lane inline a ~15-ln builder for a memcmp CHECK (R-b precedent),
   or land arrays-only? Plan §3 law says "sheets quoted only as prior arithmetic" — arrays
   without builder leave the C/D tables single-source.
5. Whether the seat lands LIST-C/D on stand-ins now and defers the swap-in re-pin to a
   follow-up event (supply 0/12 today; plan §2 says the re-pin belongs to R-c's gate).

Discipline: zero builds, zero launches; host reads `git show HEAD:<path>` only (working tree
never trusted); submodule object-level @`6b38b53837`, checkout untouched; disc image path
never printed, local_assets = path-class names only, bytes never committed; own-path add, no
-A/amend/push; board untouched (card t_rcprep). `*Claims==stat: this file only.*`
