# P3-RC-INTAKE-1 — R-c reseat intake freshness: hunk map needle-checked vs HEAD, merged seat card (supersession chain + final canary map + pin table), disjointness (zero-build)

Card p3-rc-intake (ZERO-BUILD). HEAD `68f3fe9` verified same-turn at write; submodule
`external/pso-decomp` gitlink `8369a016f` untouched (era reads inherit pinned cites; no new
era reads). Salvage: prior lane on this card died pre-landing — path clean-absent,
`git log --all` / stash / scratch machine-searched this turn, zero partials; complete-from-zero.
All host needles re-opened via `git show HEAD:<path>` (working tree never trusted); R-c's five
target files (`gx_menu_dl.h`, `gx_menu_driver.cpp`, `preview.sh`, `gx_dl.mk`, `gx_logo_clut.h`)
`git status --porcelain` = empty (not in the 13-file v6 dirty set — verified this turn).
Disc paths never printed; local_assets path-class only; no asset bytes committed.

## 1. Hunk-map verdicts vs HEAD `68f3fe9` (rc-prep §1 + datum §4, needle-by-needle)

**STILL VALID — `gx_menu_dl.h` (281 ln, byte-unchanged since `39b3c77`).** :39 `GX_MENU_W` ·
:47 LISTBS band · :192-193 `GxMenuGlyph` · :281 `#endif /* GX_MENU_DL_H */` (tail anchor ✓).
Zone bands :195-219/:221-240/:242-279 confirmed — fn sigs land :197/:227/:246 (zone heads are
comment lines; no re-anchor needed). `grep gx_rc_list` = 0 (dl.h + driver): C/D tables still
untyped, R-c adds macros at :47 band + ONE tail block before :281.

**STILL VALID — `gx_menu_driver.cpp` (453 ln, byte-unchanged since `39b3c77`).** All 21 zone
needles hit: :11-12 `GX_MENU_GVR/GX_MENU_CLUT` names · :57 `#define RB_CANARY_MAX 7` ·
:70 `rb_fnv` · :77 `load_assets` · :125 `build_ci4_page` · :134 string-swap plant ·
:179 `drive_str` · :190 `drive_swap` · :195 `unsigned got[16]` · :196 `n > 16` · :212 cells
`[11]` · :215/:221/:222 cream `PACK(246,238,222,255)` · :233-235 CA-7 trio (cream/black255/
red, landed-era) · canary_main sig :239 (zone :238) · :253 switch · :350-352 data-driven
`default:` · spawn_canary sig :357 (zone :356) · :381 `int main` · spawn list 7 calls
:387-397 · :417/:419/:426 builder memcmp CHECKs · :428 page-fnv CHECK · :431 drive ·
:433 `/tmp/menu_dump.ppm` · :435-437 sample · :436 T-cell CHECK · :443-446 compound stats
CHECK (`vtxdesc==3 && dl_calls==2 && tris==20 && verts==40`). Z1 `build_ci8_fixture` and
`g_white1x1` GONE confirmed (0 hits) — rc-prep's replacement map stands.

**DRIFTED — `preview.sh` (now 333 ln; R-d3 `5c0d750` +5, exactly audit-3's row).** rc-prep's
preview cites DEAD; audit-3's corrections re-verified at HEAD: menu block :177-211 · names
comment :180-181 · FON/GVP :185-192 · export :193 · select :212-219 (:215 dump/`gx_menu`) ·
dispatch :321. **One correction audit-3 missed: whitelist `:52-53` → `:54-55`** (brand-knob's
own :54-55 cites concur). usage :6 unchanged. R-c hunk = ONE hunk at :185-193 (+GVR/CLUT
presence + export, exit-3 grammar) — datum §4's `:185-193` cite holds at HEAD.

**STILL VALID — `gx_dl.mk` (142 ln): menu :33, deps :99-101, link :104-106; R-c zero hunks.**
**STILL VALID — `gx_logo_clut.h`: `gxh_pal8_clut_expand_ti8x4` def @:134** (rc-prep anchor);
:73-86 rgb5a3 body is V-bitrep (landed 3f453c7), :272-273 le5a3 calls → `gxh_rgb5a3_rgba8_oldpol`; `oldpol` snapshot PRESENT (clut.h 4 hits: fn def :59 + 2 callsites :272-273 + 1 comment :54; driver CA-A3-2 +3) ⇒ a3-fix E1 LANDED (3f453c7) —
oldpol-pinned exemption: L9-U3 le5a3 canary receipt EXONERATED byte-for-byte (oldpol-pinning is the exoneration) (see §2 preconditions).
**STILL VALID — H9 font_test.cpp spot**: :220 `FON_EXPECT_LEN 650880ull`, :1271 GVP pin
`BD4DD1C8E5D4569E`, :1626 loader getenv grammar — exact this turn.

## 2. Merged R-c seat intake card

**Reading order (supersession arrows; consume top→bottom, DEAD rows never typed):**
1. `p3-rc-prep-1` §1 hunk map — structure law, with §1-rows above (preview: use audit-3 +
   `:54-55` fix). §4 meter derivation — `tris==50` SETTLED (32+8+10) carries; page-fnv cite
   `924D6BE10A84FFE4` → SUPERSEDED (retype §2) → SUPERSEDED (retype §8.1) = `A88C5A36FCE92E31`.
2. `p3-rc-slice-1` — STRUCTURE/grammar/geometry §1b/§1c/§2/§3/§4/§6 UNCHANGED authority;
   §1a/§5 decode values DEAD twice over (sheet-port → landed → V-bitrep).
3. `p3-rc-seat-datum-1` §4 — frozen seat decisions CARRY (drive `gx_menu_list_b_str`,
   stats `vtxdesc==3/dl_calls==3/tris==50/verts==100`, `got[32]`, 24-cell roster 13G+8T+3C
   with T idx0-7 pinned (CA-6 scans i=4..8), C2 FLIPS to `0x03070BFF`, names/macros/tail,
   supply parse offsets, peek cite = `gx_logo_driver.cpp:668-671` (audit-3 drift)); §3
   candidate column DEAD → promoted to retype §3 → superseded by §8.1.
4. `p3-rc-retype-1` **§8 = SOLE R-c authority** (§1-§7 history); §8.1 V-bitrep tables PASTED
   verbatim from a3-fix §2 — bank `40A37C89BD9DC619` / box `8A580ADF570EF35B` / page
   `A88C5A36FCE92E31`, 13 G-cell wants (0,17,17)/219 … , C1 carry PACK `0x00778800`;
   §8.3 GO-1..6 all fired; §8.4 RC-L7P4-1 rung lives in a3-fix E2 / logo driver — NOT R-c;
   §8.5 hard order below.
5. `p3-a3-fix-1` §2c 6 menu PACK wants + §7 (2 events) + ERRATA row :192 (L7-P4 STABLE,
   STOP-3 NO-FIRE; predicted TI 0.2625 / CANARY 0.6851, deviation >0.005 arms l7p4 stop-1).
6. `p3-a3-rb-integration-1` §3 (13/13 suite intake; only leg 12 values move) + §4 canary map
   + §5 E1 needle inventory (disjointness anchor).
7. `p3-anchor-audit-3` (8 preview rows + datum peek) and `p3-anchor-audit-4` §2-§3
   (landplan stale rows; stamps owed to STATUS.md + rb-text §4 — not R-c's paths).
8. `p3-meter-ledger-1` §5 R-c card + §4 pin table + ERRATA (285 = +6 not Δ0 — moves
   POST-R-c absolutes only; R-c row 3 unchanged).
9. `p3-swapin-1` §4 — **R-c' is a SEPARATE lane** (real-bytes swap, 1ev/cap2, precondition
   R-c landed menu 14/14 + max 12): do NOT conflate with this reseat. R-c lands on STAND-INS
   (supply 0/13 non-blocking); §2 bytes-dependent rows govern R-c', not R-c.

**Expected meter (intake-greps-govern; re-grep at seat HEAD, this card is paper):**
- @intake (post-a3-fix): menu **13/13** leg-count, hg3 63/63 (naive grep 64), logo driver
  CHECK 42, frames 24/24 · 37/37 · 25/25, fixture/genuine 13/13 — all Δ0.
- @land: menu **14/14** (+1 two-source chrome-page fnv CHECK, value `A88C5A36FCE92E31`);
  `RB_CANARY_MAX` 8→**12**; ±0 roster 24 cells @`got[32]`; :443-446 rewritten
  `vtxdesc==3 && dl_calls==3 && tris==50 && verts==100 && frames 1`; hg3 63 Δ0; logo/frames
  suites Δ0; bogus id 13 → rc=2 via :350-352.

**Final canary id map (GO-4; supersedes prep §4/datum §4 "ids 8-11, max 11"):**
| id | name | rc | owner |
|---|---|---|---|
| 1-3 | CA-1/2/3 (stream/cmd/align) | 3 | R-a landed |
| 4-7 | CH-1/CH-2/RB-CA-6/RB-CA-7 | 9 | R-b landed |
| 8 | CA-A3-2 (oldpol T1 ≠ `0xBBBBBBFF`) | 9 | a3-fix E1 |
| 9 | CA-R1 TL↔TR u-swap (G-C1≠G-C2 teeth) | 9 | R-c |
| 10 | CA-R2 C↔E v-span swap (G-C5≠G-C7) | 9 | R-c |
| 11 | CA-R3 bind-after-LIST-C residue | 9 | R-c |
| 12 | CA-R4 GVRT fmt-low≠9 parse reject | **2** (+rc 4 teeth-guard) | R-c |
Shift note: CA-R1..4 = 8→9, 9→10, 10→11, 11→12 vs prep §1 H6 map; spawn +4 after :397
(post-E1 re-anchor).

**Pins — MAY move (R-c only):** `RB_CANARY_MAX` 8→12 · V-bitrep anchor/±0 pastes (§8.1 +
a3-fix §2c) · menu 13→14 · `got[16]`→`got[32]` @:195/196 · stats compound CHECK rewrite ·
:47 macro band (LISTC 392u / LISTD 104u) · tail block before dl.h :281 · preview :185-193
ONE hunk. **MUST NOT (collision STOP):** c5dbc75d composite/18011 B · d5ede9bb capture/29799 B
· 0da56e92 canvas/12082 B · supply goldens sinbd `580CC3F5451A3EDC` / hyouji_a
`7818A36ACF96C1EB` / font `BD4DD1C8E5D4569E` · gitlink `8369a016f` · logo driver 42 · hg3 63 ·
all non-menu suite meters · run.sh 14×EXIT=0 · tile-index fnvs + `07D11B37ABDE67B6`
(decode-independent).

**Precondition (hard, rc-retype §8.5): a3-fix E1+E2 must land FIRST.** Verified UNMET at
`68f3fe9`: :57 still `7` (E1→8), `oldpol` repo-wide 0 hits, :215/:221/:222/:233-235 still
landed-era values. R-c types only against post-E1 HEAD so §8.1 wants describe committed code.

## 3. Disjointness vs live + queued lanes (per file)

| file | R-c hunk | other claimants | verdict |
|---|---|---|---|
| `gx_menu_dl.h` | tail block + :47 macros | a3-fix E1 read-only; T3 MUST-NOT `gx_menu*` (ledger card); v6/v7b/286flip/v9/t23 zero | disjoint (post-E1 seq) |
| `gx_menu_driver.cpp` | supply block, drive, cells, canaries, spawn, CHECKs, stats | a3-fix E1 (sequential predecessor; needle inventory rb-integration §5); T8 MUST-NOT menu zone; none live | disjoint |
| `preview.sh` | ONE hunk :185-193 | T4 later adds title subjects (different zones); brand-knob cites :54-55 only | disjoint by hunk |
| `gx_dl.mk` | ZERO hunks | T6a MAY move link rows | disjoint (abstention) |
| `gx_logo_clut.h` | read-only consumer | a3-fix E1 owns :51-64/:249-250 | not an R-c edit |
| `docs/p3-rc-intake-1.md` | own path, clean-absent verified | no lane named it | own-path 1 file |
Live lanes (v7b regen/glue, 286flip hg3_trial_test.cpp+pump, v9-contingency T9 papers,
t23-intake T2/T3 papers): zero overlap with `host/gx/**`. 13 dirty v6 files: never read/touched.

## 4. Top-3 drift risks + stops

1. **E1 lands mid-window** → every driver cite past :57 shifts ~+10 and :57 becomes 8.
   STOP: re-run §1 needle inventory at seat HEAD before typing; any needle count≠1 ⇒ stop,
   re-anchor, never type blind (audit-3 law).
2. **Canary-map generation conflict** — blueprint chain carries two maps (7→11/ids 8-11 vs
   8→12/ids 9-12). STOP: this card §2 map governs (GO-4 + rb-integration §4); at seat if
   id 8 ≠ CA-A3-2 or case-class differs ⇒ escalate, never reuse a slot.
3. **Dead-value bleed** — stale tables live inside otherwise-valid docs (rc-slice §1a/§5,
   retype §2/§3, datum §3, prep §4 `924D6BE1`). STOP: paste ONLY retype §8.1/a3-fix §2
   (rb-integration §6 stop-1: any §1 new ≠ paste ⇒ halt, no recompute); α<255 wants ride
   alpha-passthrough — sampler composites α ⇒ structural readback break ⇒ STOP, not retype.

## 5. Open questions (seat decides; don't force gates)

1. `vtxdesc_cmds==3` frozen (datum §4, gx_dl.c:255 walk semantics) — swapin open-Q1 forces the
   3-vs-4 question at R-c' two-bind; R-c stand-in drive keeps 3, receipt states it.
2. C2 (170,370): datum froze FLIP to `0x03070BFF` (24-cell roster); drop-to-23 alternative
   remains on record — machine-count sample roster at seat.
3. LIST-C/D two-source: datum froze inline `gx_menu_build_list_c/d` builders + memcmp (python
   mirror proven byte-exact 385/385 + 97/97); arrays-only branch dead.
4. L7-P4 band: R-c's suite gate reads the post-E2 re-derived band (keep-0.500, midpoint
   0.4964), never the old floor; logo driver stays untouched by this lane.
5. External RGB5A3 oracle leg (dolphin `DecodeRGB5A3`) open — ORACLE question, no longer
   gates this seat (rc-retype §8.3).

Discipline: zero builds/launches; committed reads `git show HEAD:` only; submodule gitlink
`8369a016f` untouched; disc paths never printed; local_assets path-class only; 13 dirty v6
files never touched; own-path add exactly 1 file; no -A/amend/push; no kanban; Scott Lowry
identity.
*Claims==stat: docs/p3-rc-intake-1.md*

## 6. COMMIT-STEP ERRATUM (append-only; landing commit 022845b claimed HEAD 68f3fe9 at "write+commit" — commit-step rev-parse was bfa03cd)

Honest correction per 712618b/63c9ca6/e9ff16e precedent (amend forbidden): write-step HEAD
`68f3fe9` stands as measured; actual commit parent was `bfa03cd`. Drift band
`68f3fe9..bfa03cd` = 5 commits (repin-426-5 addendum, meter-ledger ERRATA-1/2, 286flip-1,
t45-intake-1): `git diff --name-only` band = 4 docs files, **zero `host/gx/` files** — every
§1/§2 needle holds at bfa03cd (re-verified this step: `RB_CANARY_MAX 7` @:57, `oldpol` 0 hits
repo-wide ⇒ a3-fix-first precondition still UNMET). Consumed-by-band fact: §3 row "286flip"
now has a landed SHEET (`docs/p3-286flip-1.md`, n286=8 pinned — ledger C1 CLOSED per
ERRATA-2); it stays a docs-only lane, code disjointness unchanged; downstream hg3 absolutes
(285 +6, T6b intake 80 truth @full-queue) move only POST-R-c rows, this card's intake
"63 (label 64)" at R-c's queue slot (post-a3-fix, pre-T2) unaffected. Sibling intake lane
`t45-intake-1` independently concurs: `preview.sh :54-55` whitelist positions and R-c/R-c'
"no preview edit collision — textual intersection only". Zero builds; own-path append-only
touch of my doc; no -A/amend/push; Scott Lowry identity.
*Claims==stat: docs/p3-rc-intake-1.md*
