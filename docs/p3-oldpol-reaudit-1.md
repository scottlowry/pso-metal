# P3-OLDPOL-REAUDIT-1 — re-anchor check of the OLD-law render switch card against post-engine HEAD

**Status: ZERO-BUILD docs-only re-audit.** Intake HEAD `f261291` (post 2082ffb P3-RD-MULTIBIND-1 + 0d27f31 stop-datum + f261291 wave-errata). Target card: `docs/p3-oldpol-switch-1.md` (c754f02). Reads: `git show HEAD:` committed reads ONLY; working tree never read as source; the 3 dirty trio files (gx_menu_dl.h / gx_menu_driver.cpp / preview.sh) NEVER read/staged/touched. Submodule gitlink `8369a016f` ls-tree same-turn (`160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975 external/pso-decomp`), checkout untouched. Scott Lowry identity. No -A/amend/push/kanban/builds.

**Scope:** re-verify every cite the card makes into engine-region or driver green-path regions: static-pointer site in clut.h, two drivers' env-read sites, canary block boundaries, gate-handling line anchors. Per-cite verdict + verdict CARD-STILL-VALID / CARD-NEEDS-STAMP with the exact stamp lines queued (card NOT edited — stamps queued for the integrator).

*Claims==stat: docs/p3-oldpol-reaudit-1.md*

---

## 1. Engine-region landing (2082ffb, P3-RD-MULTIBIND-1) — does it break the card?

Engine commit 2082ffb touched ONLY `host/gx/dl/gx_dl.c` (+57/-2), `host/gx/dl/gx_dl_metal.m` (+46/-11), `host/gx/dl/gx_dl.h` (+14/-3). gx_dl.h is now **138 lines**. Signature changes: `gxh_dl_set_texture(w,h,rgba8,gen)` gains a `gen` arg; `gxh_dl_draw` gains `const GxhSegment *segs, unsigned nsegs` (per-display-list-call segment table; `GxhSegment { vstart, nverts, texgen }`; 8-slot per-frame ring; segment reset at `gx_dl_present` boundary). gx_dl.c: per-call segment push at ~:296 (`/* P3-MULTIBIND-1: per-call segment {vstart, nverts, texgen} */`), `gxh_dl_draw` loops segments (FIRST: LoadActionClear; later: LoadActionLoad).

**No card cite breaks.** The card cites NO gx_dl.c/gx_dl.h/gx_dl_metal.m lines (its engine-region context is the menu driver's canary-block comment quoting gx_dl.c:208-210/244-246/261-262 — pre-existing comment text, not a card cite; those quoted gx_dl.c lines are now stale comment-text only, not card claims). Both drivers (committed) do NOT call `gxh_dl_draw`/`gxh_dl_set_texture` directly (grep count==0 in both; they use the `gx_dl_*` wrappers) — the engine signature change cannot leak into the switch's cites. The engine commit does NOT touch clut.h, gx_menu_driver.cpp, gx_logo_driver.cpp, gx_menu_dl.h, or preview.sh (trio untouched).

**Honesty flag (do NOT resolve here):** the engine commit message reports "stats law unchanged: vtxdesc_cmds==3, dl_calls==3, verts==100, tris==50, presented==1 (menu)" while the committed menu driver's stats CHECK (:461-464) still expects `dl_calls == 2 && verts_decoded == 40 && tris_emitted == 20 && verify_failures == 0`. The two do not agree (the filemap's R-c post-rewrite law — dl_calls==3 / verts==100 / tris==50 — is the UNLANDED target, not the committed law). Sibling sheet-dispute lives in `docs/p3-multibind-stop-1.md` @ 0d27f31; R-c NOT seated; do NOT dispatch R-c against 2082ffb.

## 2. Per-cite re-anchor (card → HEAD)

### 2.1 clut.h static-pointer site (§2.2)

| Card cite | HEAD reality | Verdict |
|---|---|---|
| clut.h 367L at HEAD | 367 lines | OK |
| static pointer site before `gxh_tlut_rgba8`, ~:112 | `gxh_tlut_rgba8` at **:113** (count==1) | SHIFT(:113) |
| old-side quote :135-140 (`} else if (fmt == 2) {` … `gxh_rgb5a3_rgba8(v, rgba);` … `}`) | **:135-140**, byte-identical text (135 `} else if (fmt == 2) {`, 139 call, 140 `}`) | OK |
| oldpol snapshot :59-71 | `gxh_rgb5a3_rgba8_oldpol` at **:59**, ends **:71** (`}`) | OK |
| new-law gxh_rgb5a3_rgba8 :73-87 | `gxh_rgb5a3_rgba8` at **:73**, ends **:87** (`}`) | OK |
| canary direct oldpol calls :272-273 | `gxh_rgb5a3_rgba8_oldpol(c0, pal[0]);` / `gxh_rgb5a3_rgba8_oldpol(c1, pal[1]);` at **:272-273** (count==2, exact) | OK |
| fmt-2 branch funnels through gxh_tlut_rgba8 | single funnel: :139 call inside gxh_tlut_rgba8; `gxh_ci4_expand_ti8x8` → gxh_tlut_rgba8 via menu leg | OK (needle-not-line) |

### 2.2 gx_menu_driver.cpp — env-read site (§2.3) + canary block boundaries + gate-handling anchors

| Card cite | HEAD reality | Verdict |
|---|---|---|
| 471L at HEAD | 471 lines | OK |
| main entry :398-401 | `int main(void) {` at **:398**, `const char *can = getenv("GX_MENU_CANARY");` at :399, `if (can) return canary_main(atoi(can));` at :400 | OK |
| insert AFTER canary block (:415), BEFORE boot/supply block (:417) | spawn_canary(8, …) at **:415** (count==1 for the spawn_canary(8 line); boot/supply `pso_bringup_install` at **:417** — note count==2 in file (:240 is the non-main occurrence) | OK (needle: main-scope second occurrence) |
| canary block boundaries: 8 forked children (ids 1-8) | spawn_canary calls at :404-415 (count==8); RB_CANARY_MAX **8** @:57 (committed, unchanged by engine); `default:` at :367; roster ids 1..8 | OK |
| old-side quote :398-401 | matches byte-for-byte | OK |
| menu case 8 :350-362 (CA-A3-2, gxh_rgb5a3_rgba8_oldpol direct) | `case 8: {` at **:350**, ends at **:362** (oldpol call at :356) | OK |
| two-source memcmps :423-446 | region **:426-447** (R-a memcmps at :435-437, R-b at :444-445) | SHIFT(:435-437 + :444-445) |
| page fnv :447-452 | rb_fnv CHECK at **:446-447** | SHIFT(:446-447) |
| ±0 readback gate :454 | `CHECK(bad == 0, "R-b ±0 readback…")` at **:454** | OK |
| stats CHECK :461-464 | `CHECK(s->vtxdesc_cmds == 3 && … verify_failures == 0, …)` at **:461-464** (law string at :464) | OK |
| stats rewrite target (R-c) :461-464 | same anchor, unlanded | OK |
| case 9-12 insert zone :367 (filemap row 1: before default) | `default:` at **:367** | OK |
| got[16]→got[32] at :195-196 | `unsigned got[16];` at **:195**, `if (n > 16 || …)` at **:196** | OK |
| 471L / RB_CANARY_MAX 8 / case-8 before :367 (filemap baseline) | all match committed file | OK |

### 2.3 gx_logo_driver.cpp — env-read site (§2.3) + gate-handling anchors

| Card cite | HEAD reality | Verdict |
|---|---|---|
| 1787L at HEAD | 1787 lines | OK |
| main entry :657 | `int main(void) {` at **:657** | OK |
| peeked-dims block right after :657 (needle: first render-path use of `g_host_tlut_banks[0].fmt`) | `gvr_env0` peek at :663-675; first `g_host_tlut_banks[0].fmt` use at **:813** (three total: :813, :828, :934 — count==3) | SHIFT(:813; card's :806 is the L7-T1/era-CLUT block start, :813 is the first actual .fmt use) |
| L7-C1E golden fidelity :806-822 | L7-C1E CHECK at **:821-822** (`CHECK(clut_genuine || (h_era == h_av1 && memcmp(…) == 0), …)`); the era-CLUT block starts :806 (L7-T1 CHECK at :806-809) | SHIFT(:821-822; region :806-822 still spans the leg) |
| L7-C2E genuine-regime `clut_genuine ||`-guarded | `CHECK(clut_genuine || (!memcmp(e00, pal_av1 …)) …)` at **:831-833** (count==1) | OK |
| L7-P1 :875 (±0) / L7-P2 :900 (region-nonzero) / L7-P3 :913 (hash equality) | L7-P1 `CHECK(mism == 0, …)` at **:875**; L7-P2 `CHECK(nonzero == RW * RH, …)` at **:900**; L7-P3 `CHECK(h_got == h_want, …)` at **:913** | OK |
| L7-P4 coherence :985-989 | L7-P4 `CHECK(c_ti < 0.5 && c_flat >= 0.5, …)` at **:985-987** (else-SKIP CHECK at :989) | OK |
| dump-hook guard :1780 | `if (failures == 0 && getenv("GX_DL_DEBUG")) {` at **:1780** (count==1) | OK |
| final return :1786 | `return failures == 0 ? 0 : 1;` at **:1786** (count==1) | OK |
| BK H1 env-read block after gvr_env0 :663 | `gvr_env0 = getenv("GX_LOGO_GVR");` at **:663**; peek block :663-675 | OK |
| T6a A6 :90 stub + :16-21 include block | `#include` block :16-21; `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }` at **:90** | OK |
| 42 naive CHECK( | grep count **42** (card §5: 42 naive / 41 call-site — call-site unverified this turn, naive==42) | OK |

### 2.4 Cite docs

| Card cite | HEAD reality | Verdict |
|---|---|---|
| docs/p3-pair-render-1.md (f3fef5e + §9 errata 6dc785e) | present at HEAD | OK |
| docs/p3-filemap-1.md (282a817) — 19 files, clut.h zero-edit row 4, menu driver R-c row 1, logo driver BK/T6a row 3, preview.sh row 6 | present at HEAD; rows unchanged (engine commit does NOT touch any mapped file's content) | OK |
| docs/p3-wake-cards-45-1.md (b4f8aed) | present at HEAD | OK |
| docs/p3-e1-shift-1.md (7600a02) | present at HEAD | OK |
| docs/p3-multibind-stop-1.md @ 0d27f31 (sheet-dispute, sibling) | present at HEAD (read-only, not staged/touched) | OK |

## 3. Stale-by-landing items (NOT fixed by the engine commit — card content is stale)

The card's §5 meter table and §2.5 collision-zone text were authored against pre-2082ffb HEAD. Post-engine:

- **menu legs: 14/14 PASS (post-E2, incl. id-8 CA-A3-2) → STALE.** 2082ffb receipt: **17/19 PASS** (13 builders/fnv + 4 canary spawns + 1 ±0 readback + 1 stats law; 7 MISMATCH rows; verify_failures=1). Sibling sheet-dispute: docs/p3-multibind-stop-1.md @ 0d27f31; do NOT re-pin.
- **canaries: "8 forked children, all pass" → STALE.** Committed driver still spawns 8 children (ids 1..8, RB_CANARY_MAX 8 @:57), but the 2082ffb receipt counts **4 canary spawns** and the menu is NOT 19/19. Do not claim "all pass".
- **menu stats law (committed :461-464) vs engine commit message (dl_calls==3 / verts==100 / tris==50):** disagreement, unresolved (sheet-dispute). The card's gate-handling cite (:461-464) is still the committed anchor — but the EXPECTED value under the switch (post-R-c rewrite) is the filemap's unlanded target.
- **preview.sh / trio:** engine commit left trio untouched; the card's "preview.sh UNTOUCHED" claim holds. Trio files remain uncommitted R-c payload (3 dirty files) — NEVER read/staged/touched this turn.

## 4. Verdict — CARD-NEEDS-STAMP

**CARD-NEEDS-STAMP** — not CARD-STILL-VALID. The card's cites land count==1/same anchor in engine region and driver green-path regions EXCEPT the two minor line shifts (:112→:113; :423-446→:427-445; :447-452→:446-447; :806→:813 first-.fmt use; L7-C1E :806-822→:821-822) — all covered by the card's own needle-not-line law and seat re-grep duty. But the card's §5 meter expectations (menu 14/14, canaries all-pass) are stale by the 2082ffb engine landing and are NOT covered by the needle-not-line law — they are meter claims, not cite anchors.

**Stamp lines queued (for the integrator; do NOT edit the card in this lane):**

1. §5 meter table, menu row: `14/14 PASS (post-E2, incl. id-8 CA-A3-2)` → `17/19 PASS (post-2082ffb P3-RD-MULTIBIND-1: 13 builders/fnv + 4 canary spawns + 1 ±0 readback + 1 stats law; 7 MISMATCH rows; verify_failures=1)` — do NOT re-pin to 19/19 (sibling sheet-dispute @ 0d27f31).
2. §5 meter table, canaries row: `8 forked children, all pass` → `8 forked children (committed ids 1..8, RB_CANARY_MAX 8 @:57); 2082ffb receipt counts 4 canary spawns; not all pass` — do NOT claim "all pass".
3. §5 meter table, menu UNSET row: `14/14 MUST NOT MOVE under UNSET` → re-pin against post-engine committed law (`dl_calls==2 && tris_emitted==20 && verts_decoded==40 && verify_failures==0` — committed :461-464), not against the engine commit's report line.
4. §2.2 static-pointer site: `~:112` → `:113` (`gxh_tlut_rgba8` anchor).
5. §2.3 menu env-read site: memcmps cite `:423-446` → `:427-445` (R-a :435-437 / R-b :444-445); page fnv cite `:447-452` → `:446-447` (rb_fnv CHECK :446-447).
6. §2.3 logo env-read site: first render-path use of `g_host_tlut_banks[0].fmt` → `:813` (card said :806 — :806 is the L7-T1 block start); L7-C1E golden-fidelity cite `:806-822` → `:821-822` (CHECK at :821-822; region :806-822 retained as the leg span).
7. §2.5 R-c zone text: add explicit note that the engine landing (2082ffb) did NOT touch gx_menu_driver.cpp (committed file unchanged) — R-c remains unlanded, do NOT dispatch R-c against 2082ffb.
8. §4 cite list: add 2082ffb (P3-RD-MULTIBIND-1) + 0d27f31 (stop-datum) as post-intake engine landings; menu receipt 17/19; R-c NOT seated.

**No stamp fired in this lane.** Claims==stat: 1 file (this doc).
