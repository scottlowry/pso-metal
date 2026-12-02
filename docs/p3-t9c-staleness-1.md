# P3-T9C-STALENESS-1 — T9c pre-sheet post-E1 staleness recheck (docs only, ZERO-BUILD, 2026-12-01)

Repo HEAD `bba9fee` at write (`git rev-parse HEAD`); intake HEAD re-resolved same-turn; commit-step HEAD re-resolved same-turn at commit (HEAD moves under sibling lanes — see commit message). Submodule
`external/pso-decomp` gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` same-turn
(`git ls-tree HEAD external/pso-decomp`) — checkout untouched, era reads object-level only
(`git show 8369a016f:<path>` via the submodule's own object store). Zero builds, zero launches,
zero disc reads; working tree never read as source (`git status --short` = staged `docs/p3-t9b-arm-1.md` +
untracked `build/**`/`scratch/`/`docs/p3-e1-witness-1.md`-family siblings, all left untouched); all cited
shas merge-base --is-ancestor YES same-turn; own-path add exactly this one file; no -A, no amend, no push,
no kanban; disc paths never printed; local_assets path-class only; Scott Lowry identity.

**Subject:** `docs/p3-t9c-presheet-1.md` (4cdf20b) — pre-type of T9c STRUCTURAL legs (supply-gated),
episode/mode-select screen. Its era cites, needle counts, menu/roster assumptions and
"a3-fix unlanded" conditions pre-date E1 (3f453c7, RB_CANARY_MAX 7→8) and E2 (aad13b8, driver
1780→1787) — both landed before this recheck. Rechecked against live HEAD below. Companion reads
(in full, at HEAD): `docs/p3-a3fix-absolutes-1.md` (3150a1e, in full first — C1–C8 table),
`docs/p3-canary-ladder-1.md` (611403f, in full — landed post-E1 meter grammar),
`docs/p3-t9-consolidate-1.md` (ee0a191, in full — T9/T9b shared checklist),
`docs/p3-t9a-seat-brief-1.md` (76ec006 content, live tip b14dbad, in full — brief rows cited),
`docs/p3-t9a-presheet-1.md` (7940732, open-Q5 read), `docs/p3-t9-census-1.md` (54b974f, in full),
`docs/p3-synth-epi-1.md` (54b974f, §1–§6 read), `docs/p3-supply-ask-1.md` (78eacf8, §SUPPLY-CURRENT A-4),
`docs/p3-meter-ledger-1.md` (00d449e, re-grepped).

**PARTIAL (25-min cap):** driver/menu/clut line-shift actuals are CITED from the two landed mid-lane docs (7600a02 + 611403f) — NOT re-derived here. Era-cite re-greps (Section 2 rows 4-8) and the staleness verdicts are same-turn. NOT-YET: any seat-side line-shift re-derivation for this doc (delegated to the seat that consumes it); full §1-§5 per-row re-grep of every era cite (spot-verified only — rows 4-8).

## 1. Live-HEAD state snapshot (cited from landed docs; non-shift rows same-turn)

| surface | value @bba9fee | pre-sheet expectation (4cdf20b era) |
|---|---|---|
| Repo HEAD | `bba9fee` (write-step; commit-step re-resolved at commit) | `00d449e` (STALE) |
| submodule gitlink | `8369a016f…` (held) | `8369a016f…` (holds) |
| driver `gx_logo_driver.cpp` | **CITING** docs/p3-e1-shift-1.md (7600a02) + docs/p3-canary-ladder-1.md (611403f) — driver 42 naive / 41 call-site, **1787** lines (E2 +7), md5 changed (not a pin), `0.4964` = 0, TI 0.2625 / CANARY 0.6851 — NOT re-derived here | 42 naive; 1780; md5 `c91647d2…`; `0.4964` = 0 (pre-E1 baseline); E2 NOT landed |
| menu `gx_menu_driver.cpp` | **CITING** docs/p3-e1-shift-1.md (7600a02) + docs/p3-canary-ladder-1.md (611403f) — RB_CANARY_MAX 8 @:57 (7→8), **471** lines (+18), naive 8 / call-site 7, spawn_canary 9 lines / 8 digit-arg calls (ids 1–8), case 8 @:350, :454 wording "8 T cells (3 gray stems + 5 white)", A88C5A36 = 0 (R-c unlanded) — NOT re-derived here | 7 @:57; 453; 8/7; 8 (1 def + 7 calls); :436 wording "8 T cells…" (pre-E1 :436); A88C5A36 = 0 |
| clut.h | **CITING** docs/p3-e1-shift-1.md (7600a02) + docs/p3-canary-ladder-1.md (611403f) — `gxh_rgb5a3_rgba8_oldpol` 4 hits (E1 landed) — NOT re-derived here | 0 hits (pre-E1) |
| waiver `host/bringup/waiver-header.sha256` | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` | `93f0e5fa…` (unchanged) |
| hg3 `hg3_trial_test.cpp` | **CITING** docs/p3-canary-ladder-1.md (611403f) — 64 label / 63 truth (T3 unlanded) | 64/63 (unchanged) |
| g9_log cap (`hg3_trial_seam.cpp:28`) | **CITING** docs/p3-canary-ladder-1.md (611403f) — **256** (T3 unlanded; not 512) | 256 (unchanged) |
| meter-ledger t9c/modesel grep | **0 hits** (`grep -ci -E 't9c|modesel'`) | 0 hits (unchanged) |
| local_assets (path-class, contents never read) | 29 entries; **15** synth-epi pair (7 `epi_*.gvm` + 7 `epi_*.slices.json` + 1 `epi_addrawlinetask_synth.prs`); **0 of 8** genuine mode-select names (no `f256_player_tex_eng.prs` / `f256_selectgamen_a_eng.prs` / `f256_ad_eng.prs` / `AdDrawLineTask.prs` / `f512_midashi_eng.prs` / `f256_ad_pic_2.prs` / `f256_backtext.prs` / `f128_ray.prs`) | 0 of 8 genuine (unchanged) |
| T9a/T9b chain state | NOT landed: `p9_counted_scene_mint(5)` = 0 (P4 expects 1); `TAdSelectGameModeGC` in `gen_ladder9_trial.py` = 0; `HG3.290` = 0; `g9_reg_seq` = 0; `TTitleMenu` carrier = 0; `title_scene_instance` = 0; k4 (`gx_title_driver.cpp`) ABSENT | P4 expects 1; P3 expects cap 512 + carrier ≥1 — FAIL (queue-line preconditions, NOT era-side) |
| staged sibling file | `docs/p3-t9b-arm-1.md` (A) — left untouched, never read as source | — |

## 2. Per-row recheck (cite → pre-sheet assertion → live-HEAD re-grep → verdict)

| # | cite | pre-sheet assertion | live-HEAD re-grep (same-turn) | verdict |
|---|---|---|---|---|
| 1 | L3 | `Repo HEAD 00d449e` same-turn | `git rev-parse HEAD` = `bba9fee` (write-step; moved 00d449e→1a26292→bba9fee since) | **STALE** (line-delta: HEAD sha; era pin still holds) |
| 2 | L3-4 | submodule detached @`8369a016f` | `git ls-tree HEAD external/pso-decomp` = `160000 commit 8369a016f…` | HOLDS |
| 3 | L11 | "T9c = draw rung of the **mode-5 episode/mode-select screen**" | milestone name unsettled — census §0/§5 footage ask still open; `TAdStorySelectGC` (mode 4) vs `TAdSelectGameModeGC` (mode 5) undecided | **SEAT-TIME-DUE** (footage §5; never pre-typed) |
| 4 | L11-12 | "steady-state vector ≈41 textured quads (M1 8+poly, M2 1, M4 8, M5 2, M6/7 16, M8 6)" | census §4 arithmetic: 8+1+8+2+16+6 = 41 ✓ (era-side, pin-stable) | HOLDS |
| 5 | L20-29 | §1 M1-M10 supply-gate table — era cites `TAdBackGC.cpp:28-50,:51-68,:15-22,:90`; `TAdBackTxtGC.cpp:17-32,:45-59`; `TAdRayGC.cpp:17-42,:44-64,:82-85`; `TAdTitleGC.cpp:55-72,:91-101,:127,:133-142`; `TAdTitleTexGC.cpp:64-82,:114-119,:137-140`; `TAdSelectTxtGC.cpp:114-117`; `TAdSelectTxtSubGC.cpp:18-26,:30-47,:53-76`; `TAdSelectCurGC.cpp:195-213,:41-75,:89-109,:125-192,:222-232`; `TAdGuideTxtGC.cpp:55-64,:10-19,:34-46`; `TAdDrawLineCtrl.cpp:160-165,:144-150` | all spot-verified against `8369a016f:` object store — lines match (backdrop quad :28-50 ✓, texnames :15-22 ✓, :90 register ✓; backtext 15-f cycle :45-59 ✓ (frame >= 0xE ⇒ wrap), tex frame/3 ✓; ray self-destruct `frames>0x1F` → queue_destruction :82-85 ✓; title v-band 0.3125..0.390625 (40·4/512..40·5/512) + depth `-1/(113-i)` :133-142 ✓; select-cur run_task :125-192 ✓, load_select_cursor_texture :222-232 ✓, ctor :195-213 ✓; guide ctor :55-64 ✓, render :10-19 ✓; drawline `load_draw_line_task_resource` → `new RelocatedFile(path, 0x4800)` :144-150 ✓, NULL-law `create_draw_line_ctrl` :160-165 ✓) | HOLDS (era-side, pin-stable) |
| 6 | L29 | Scene-level roster `_Scenes.cpp:103-138` (23+7 rows) + `create_mode_scene` case 5 `:340-341` + `open_select_game_mode_scene` state 5 `:299-303` | **file does not exist at pin** — only `src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp` (git ls-tree). Lines re-anchor cleanly: callbacks[23] @:103, rows 107-109 = ad_pic_2/backtext/ray ✓, :126 load_draw_line_task_resource ✓; lobby_scene_release_callback_table[7] @:130, rows 132-135 = midashi/player_tex/select_gamen/select_cursor ✓; open_select_game_mode_scene :299-303 (state=5 at :301) ✓; create_mode_scene case 5 `:340-341` ✓ | **STALE** (file-name; line-cite re-anchors; needle-not-line law) |
| 7 | L35-40 | §2 zero-supply typable: ctor roster wiring (M1..M9 ctor order; M10 NULL law); layout consts `:34-36`; rects `{185,198}/{155,250}`, size `{302,28}`; depth `-1/(113-i)`; load-order rows 107-109 + 132-135; `create_mode_scene` case 5 → `open_select_game_mode_scene` state 5; gate cites (backtext 15-f cycle :34-51; ray self-destruct :82-85; cursor :41-75,:125-192; guide alpha clamp +25/f; title slide-in 10-f; banner `layer>0xB` ⇒ tex 0 :136; N2 row 6/7 :64) | all verified vs pin (layout consts :34-36 ✓ rects/size ✓; backtext 15-f ✓; ray :82-85 ✓; cursor :125-192 ✓; guide :34-46 render/alpha ✓ (+25/f clamp); title :91-101 slide-in ✓ + :136 `set_draw_texture_and_color(layer > 0xB, color)` ✓; TAdSelectTxtGC :114-117 ✓) — **`:34-51` backtext cite = render window; :34-51 vs verified 15-f wrap at :45-59** | HOLDS with needle note |
| 8 | L39 | Synth-leg consumption `GX_EPI_*` + `GX_EPI_SYNTHETIC=1` — discharges silhouettes/counted text/snd only; never counts genuine pixels | synth-epi §5 contract (in full) unchanged; 15/15 staged; 0/8 genuine | HOLDS |
| 9 | L43 | HARD-GATED: ALL fnv/golden comparisons; genuine-pixel legs (M1-M8, M4/M9 ctrl-line geometry); string-entry rendering; line-primitive legs (M10); **`draw_line_task_data` armed (a3-fix unlanded ⇒ T9c genuine-color legs HOLD)** | 0/8 genuine staged ✓; **a3-fix LANDED** (E1 3f453c7 + E2 aad13b8) — the unlanded-condition clause is void | **STALE** (line-delta: a3-fix landed; genuine-color legs no longer held by this clause; supply-gate unchanged) |
| 10 | L44 | `preview.sh modesel-*` genuine subject: frames-genuine grammar only once footage settles naming (census §5); synth-only subject otherwise | footage §5 still open (naming wall); preview.sh at HEAD has no modesel subject | HOLDS (gate unchanged) |
| 11 | L48-49 | "no T9c meter serial is pinned in any landed doc (grep of `docs/p3-meter-ledger-1.md` @HEAD = 0 hits for t9c/modesel)" | `git show HEAD:docs/p3-meter-ledger-1.md \| grep -ci -E 't9c|modesel'` = **0** | HOLDS |
| 12 | L53 | §3 row 1 "Supply arrives pre-T9c": T9c can type genuine legs; driver CHECK unpinned; hg3 +nT9c checks unpinned; Δ0 law unchanged; genuine-subject `preview.sh modesel-*` legal; fmt-discovery event per new archive (outside {0x09, 0xa08, 0x0E} ⇒ STOP-census-ask); footage §5 still required | driver 42/41 @1787 (unchanged by E2) ✓; hg3 64/63 (unchanged) ✓; Δ0 law unchanged ✓; fmt-discovery/stop-2 era-side ✓; footage open ✓ | HOLDS |
| 13 | L54 | §3 row 2 "Supply arrives at-T9c": Genuine legs HOLD; synth silhouette + counted text/snd leg proceeds; **G-1 count-9→12 retarget is T9c's (t9a open-Q5, pre-authorized)**; hg3 receipt states structural-walk counts only | t9a open-Q5 verbatim ("when the T9c seat arms `draw_line_task_data`, G-1's count-9 golden retargets to 12 there (that retarget is T9c's, pre-authorized by this row)") — unchanged | HOLDS (pre-authorization, not a live count) |
| 14 | L55 | §3 row 3 "Never": structural legs + synth silhouette + preview.sh synth-only subject only; **0 of 8 genuine legs**; G-1 retarget deferred to T9c wake; all HARD-GATED rows stay GATED-BY-SUPPLY; T9c not skippable (census §6: structural walk reachable in ONE seat session post-T8) | 0/8 genuine staged ✓; synth pair 15/15 ✓; census §6 text unchanged | HOLDS (walk reachable post-T8 — T9a/T9b chain NOT landed: seat-time-due) |
| 15 | L59-60 | stop 1: GATED-BY-SUPPLY typed with guessed value ⇒ STOP | fabrication law unchanged | HOLDS |
| 16 | L61-63 | stop 2: Synth substitution into T9c acceptance ⇒ STOP | synth-epi §5 contract unchanged | HOLDS |
| 17 | L64-65 | stop 3: naming wall — `TAdStorySelectGC`/`TAdSelectGameModeGC_802C4748` cites = stale/wrong ⇒ STOP-census | census §0/§7 stop-1/4 unchanged; footage open | HOLDS |
| 18 | L66-67 | stop 4: N4 class error — `AdDrawLineTask.prs` routed through any GVM/GVRT walk ⇒ STOP | synth-epi §3/§6 unchanged; N4 still data-class | HOLDS |
| 19 | L68 | stop 5: fmt outside {0x09, 0xa08, 0x0E} ⇒ census stop-2 | era-side, unchanged | HOLDS |
| 20 | L69 | stop 6: **a3-fix unlanded ⇒ genuine-color legs HOLD; synth/geometry legs legal (census stop-6)** | **a3-fix LANDED** (E1 3f453c7 + E2 aad13b8) — census stop-6's unlanded-condition is void; synth/geometry legs remain legal; genuine-color legs now gated by supply (0/8), not by the unlanded clause | **STALE** (line-delta: a3-fix landed; census stop-6 needs re-read at T9c wake) |
| 21 | L70 | stop 7: Guide strings never fabricated — entry-ids counted until TextEnglish pair + decode seat (D-F7-3) | TextEnglish pair still unlanded (0 of 8 mode-select names; font lane = landed `.fon`s); D-F7-3 law unchanged | HOLDS |
| 22 | L71 | stop 8: T9c does not re-arm T9a/T9b legs — append-only, never re-armed (consolidate §1/§4) | consolidate §1/§4 unchanged; T9a/T9b not landed | HOLDS |
| 23 | L75-77 | §5 verdict: pre-typed structural skeleton; NOT pre-typed = all genuine legs + driver leg + genuine preview + G-1 retarget + hg3/driver/menu serials | all remainder items still unpinned (meter-ledger grep = 0; driver leg needs wake+footage; G-1 retarget T9c's) | HOLDS |
| 24 | L84 | §5 remainder: "hg3/driver/menu meter serials for T9c — unpinned; receipt-grep grammar only" | hg3 64/63 (T3 unlanded); driver 42/41 @1787; menu 13/13 (R-c unlanded); meter-ledger 0 hits | HOLDS |
| 25 | L88 | `Claims==stat: docs/p3-t9c-presheet-1.md` | file exists @4cdf20b, ancestor YES | HOLDS |
| 26 | §3 row 2 + consolidate §6 | "G-1 count-9→12 retarget is T9c's, pre-authorized (t9a open-Q5)" + consolidate §6 "T9b green ⇒ T9c gate note: remains gated — 8 supply arrivals (N1–N4 + 4 promotions, census §2), footage ask settles naming wall (census §5), a3-fix landed (stop-6/census stop-6); G-1 count-9→12 retarget is T9c's, pre-authorized (t9a open-Q5). No wake without those." | a3-fix landed ✓ (flipped TRUE); **8 supply arrivals still 0/8**; **footage still unsettled**; G-1 pre-authorization unchanged | **SEAT-TIME-DUE** (a3-fix gate now GREEN; supply + footage gates still RED — T9c NOT dispatchable) |

**Counts: 26 rows — HOLDS 19 · STALE 4 (rows 1, 6, 9, 20) · SEAT-TIME-DUE 2 (rows 3, 26) · needle-note 1 (row 7).**

## 3. STALE rows — retype (1-for-1 wording where feasible)

**Row 1 — L3 HEAD (line-delta):**
- Pre-sheet: "Repo HEAD `00d449e` same-turn (`git rev-parse`)"
- Retype: "Repo HEAD `bba9fee` same-turn (`git rev-parse HEAD`); submodule `external/pso-decomp` gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` same-turn (`git ls-tree HEAD external/pso-decomp`)."

**Row 6 — L29 roster (needle: file-name `_Scenes.cpp` → `TAdMultiChgGameModeGC_Scenes.cpp`):**
- Pre-sheet: "Scene-level roster | `_Scenes.cpp:103-138` (23+7 rows) + `create_mode_scene` case 5 (`:340-341`), `open_select_game_mode_scene` state 5 (`:299-303`)"
- Retype: "Scene-level roster | `src/pso/ui/frontend/TAdMultiChgGameModeGC_Scenes.cpp:103-138` (23+7 rows) + `create_mode_scene` case 5 (`:340-341`), `open_select_game_mode_scene` state 5 (`:299-303`) — file-name re-anchored at pin `8369a016f` (no `_Scenes.cpp` exists at pin; line-cites verified verbatim: callbacks[23] @:103, rows 107-109 = ad_pic_2/backtext/ray, :126 load_draw_line_task_resource; lobby[7] @:130, rows 132-135 = midashi/player_tex/select_gamen/select_cursor; :299-303 state 5; :340-341 case 5)."

**Row 9 — L43 HARD-GATED clause (line-delta: a3-fix landed):**
- Pre-sheet: "`draw_line_task_data` armed (a3-fix unlanded ⇒ T9c genuine-color legs HOLD)."
- Retype: "`draw_line_task_data` armed only with genuine supply (0/8 staged; a3-fix LANDED E1 3f453c7 + E2 aad13b8 — the unlanded-condition clause is void; genuine-color legs are gated by the 8 supply arrivals + footage, not by the a3-fix condition)."

**Row 20 — §4 stop 6 (line-delta: a3-fix landed):**
- Pre-sheet: "a3-fix unlanded ⇒ genuine-color legs HOLD; synth/geometry legs legal (census stop-6)."
- Retype: "a3-fix LANDED (E1 3f453c7: RB_CANARY_MAX 8, menu 471, clut.h oldpol 4 hits, :454 wording; E2 aad13b8: driver 1787, TI 0.2625 / CANARY 0.6851, md5 changed, 42/41 unchanged) ⇒ genuine-color legs are no longer held by the unlanded condition; synth/geometry legs remain legal; genuine-color legs still require the 8 supply arrivals (0/8 staged) + footage §5; census stop-6's condition is stale — re-read at T9c wake."

**Row 7 needle note (not a retype — cite-note for the seat):** backtext 15-frame cycle cited as `:34-51` in the presheet ("backtext 15-frame cycle (`:34-51`)"); at pin the 15-f wrap lives at `TAdBackTxtGC::run_task` (`frame >= 0xE ⇒ frame = 0`) with the render window `:45-59`; the cite still resolves to the same function — re-grep needle `frame >= 0xE` at seat.

## 4. Verdict

**T9C-PRESHEET-STALE-4 — 4 ROWS STALE (rows 1, 6, 9, 20); 19 HOLDS; 2 SEAT-TIME-DUE (naming wall; T9a/T9b-chain + supply/footage gate); 1 needle-note. (PARTIAL@cap — driver/menu/clut line-shift actuals cited, not re-derived; era cites spot-verified, not exhaustively re-grepped.)**

No row flips a pre-sheet GATED/HARD-GATED verdict: the supply-gate table (§1), zero-supply/HARD-GATED split (§2), meter grammar (§3), stop set (§4) and §5 verdict all survive intact at live HEAD — every STALE row is either a HEAD/sha drift (row 1), a file-name needle (row 6), or an a3-fix-landed condition clause (rows 9, 20). The era-side cites (M1–M10, roster, layout consts, depth/rects/size) are pin-stable and verified; the T9c gate note (consolidate §6) now reads: **a3-fix ✓ (landed); 8 supply arrivals ✗ (0/8); footage ✗ (unsettled); G-1 retarget pre-authorized but T9c's own event — T9c NOT dispatchable.** T9c remains seat-time-due behind the T9a/T9b chain (P3/P4/P5 FAIL: g9_log 256 ≠ 512, TTitleMenu carrier 0, counted-mint(5) 0 ≠ 1).

No pre-sheet row was promoted or demoted; the retype table above is the only correction set, applied as a doc-only recheck (the presheet itself is untouched — sibling-owned).

*Claims==stat: docs/p3-t9c-staleness-1.md*
