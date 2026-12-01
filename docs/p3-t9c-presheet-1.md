# P3-T9C-PRESHEET-1 — pre-type of T9c STRUCTURAL legs (supply-gated), episode/mode-select screen @HEAD (ZERO-BUILD, 2026-12-01)

Repo HEAD `00d449e` same-turn (`git rev-parse`), submodule `external/pso-decomp` detached @`8369a016f`
same-turn (`git submodule status`). Zero builds, zero launches, zero disc reads; era cites are object-level
`git show 8369a016f:<path>` @pin (census p3-t9-census-1 §1–§2, synth-epi p3-synth-epi-1 §1–§5, consolidate
p3-t9-consolidate-1 §6, supply-ask §SUPPLY-CURRENT A-4, t9a brief 76ec006). Discipline: own-path add exactly
this one file; no -A, no amend, no push, no kanban; Scott Lowry identity; disc paths never printed;
local_assets path-class names only; **no synthetic bytes substitute for owner pixels** (synth-never-owner-art;
supply-ask law). Not a seat brief — pre-typing only; the T9c seat consumes this at wake.

Scope: T9c = draw rung of the mode-5 episode/mode-select screen (census §4): steady-state vector ≈41 textured
quads (M1 8+poly, M2 1, M4 8, M5 2, M6/7 16, M8 6) + 5 `draw_menu_text` + line-prims, entry anims typed
(ray 32-f, backtext 15-f cycle, slides); synth silhouette + `preview.sh modesel-*` subject (frames-genuine
grammar, exit-3 loud). Three events, per census §4, after T9a/T9b land.

## 1. Per-element supply-gate table (what is REAL-era-byte-gated, what it blocks)

| Leg | Era consumer @pin | Supply-ask item that unblocks GENUINE pixels | Zero-supply typable today? |
|---|---|---|---|
| M1 `TAdBackGC` | `TAdBackGC.cpp:28-50,:51-68`; texnames adpic01..08 (`:15-22`); `draw_title_background_layer` (`TitleBackground.cpp:21-32,:36-45,:47-49`) | `f256_ad_pic_2.prs` (promotion P1) | YES — ctor wiring, 8-quad table, load-order row; gate conditions cite `TAdBackGC.cpp:90` + `_Scenes.cpp:107-109`; HARD-GATED: backdrop golden/fnv |
| M2 `TAdBackTxtGC` | `TAdBackTxtGC.cpp:17-32,:45-59`; tex frame/3 cycle 0..4, 15-f | `f256_backtext.prs` (P2) | YES — 15-frame cycle structure; HARD-GATED: quad golden |
| M3 `TAdRayGC` | `TAdRayGC.cpp:17-42,:44-64,:82-85`; tex `frames` left/`+0x14` right, self-destruct `>0x1F` | `f128_ray.prs` (P3) | YES — ≤4-quad entry-anim leg + self-destruct row; HARD-GATED: ray quads/fnv |
| M4 `TAdTitleGC(4)` | `TAdTitleGC.cpp:55-72,:91-101,:127,:133-142`; tex idx 0, v-band 0.3125..0.390625 | `f512_midashi_eng.prs` (P4) | YES — banner slide-in leg + v-band cite; HARD-GATED: 8-quad golden, `draw_menu_text` block 0x13 |
| M5 `TAdTitleTexGC` | `TAdTitleTexGC.cpp:64-82,:114-119,:137-140`; tex `f256_player_tex_eng` | `f256_player_tex_eng.prs` (N1) | YES — 2-quad leg structure + alpha ramp; HARD-GATED: quad golden |
| M6/M7 `TAdSelectTxtGC` ×2 | `TAdSelectTxtGC.cpp:114-117`; subs `TAdSelectTxtSubGC.cpp:18-26,:30-47,:53-76` | `f256_selectgamen_a_eng.prs` (N2) | YES — 8 subs/entry, row 6/7 cell mapping, pop scale; HARD-GATED: 16-quad golden; **button labels baked in N2 — no font leg** |
| M8 `TAdSelectCurGC` | `TAdSelectCurGC.cpp:195-213,:41-75,:89-109,:125-192,:222-232`; uv v 0.875..0.9453125, two states | `f256_ad_eng.prs` (N3) | YES — 3 quads/entry, state machine, alpha decay 25/f; HARD-GATED: cursor golden/fnv |
| M9 `TAdGuideTxtGC` | `TAdGuideTxtGC.cpp:55-64,:10-19,:34-46`; 2× `draw_menu_text`, font lane | NONE — landed `.fon`s; strings = entry-ids only (TextEnglish pair rows 11-12 gate STRINGS, D-F7-3) | YES — structure + centered-x math + alpha clamp; HARD-GATED: string-entry rendering until pair+decode seat |
| M10 `TAdDrawLineCtrl` | `TAdDrawLineCtrl.cpp:160-165,:144-150`; group 0xA; `load_draw_line_task_resource` → `new RelocatedFile(path, 0x4800)` | `AdDrawLineTask.prs` (N4) — **RelocatedFile data blob, not GVM/GVRT** | YES — ctrl-object construction + NULL-law (`:161-164`) + §3 zero-prim blob; HARD-GATED: line-prim legs, line geometry/color, never fabricated |
| Scene-level roster | `_Scenes.cpp:103-138` (23+7 rows) + `create_mode_scene` case 5 (`:340-341`), `open_select_game_mode_scene` state 5 (`:299-303`) | none beyond the 8 above; scene-level load/free already counted host-side | YES — roster wiring/load-order rows fully zero-supply |

Note: T9c needs **no new load grammar** (census §2: same streamed-PRS grammar; N4 is the exception, data-class).

## 2. Zero-supply-typable vs HARD-GATED (per leg)

**Zero-supply typable now (T9c STRUCTURAL legs only):**
- Ctor roster wiring (M1..M9 in ctor order; M10 registers nothing — NULL law); layout consts `:34-36`; rects `{185,198}/{155,250}`, size `{302,28}`; depth -1/(113-i).
- Load-order rows: `game_mode_select_scene_callbacks[23]` rows 107-109 + `lobby_scene_release_callback_table[7]` rows 132-135; `create_mode_scene` case 5 → `open_select_game_mode_scene` (state 5).
- Gate conditions citing era decls: backtext 15-frame cycle (`:34-51`); ray self-destruct `frames>0x1F` (`:82-85`); cursor `idle/confirmed` states + `confirmation` flag (`:41-75,:125-192`); guide alpha clamp +25/f; title slide-in 10-frame window; banner `layer>0xB` ⇒ tex 0 (`:136`); N2 row 6/7 (`:64`) — all cites as text, no bytes.
- Synth-leg consumption: `GX_EPI_*` pair + `GX_EPI_SYNTHETIC=1` — **discharges silhouettes/counted text/snd only; never counts genuine pixels** (synth-epi §5 contract; census §4 stop-6).
- M9 font-lane structure (landed `.fon`s) and M10 NULL-law object construction (zero line prims).

**HARD-GATED (never fabricate; mark GATED-BY-SUPPLY row, not a typed value):**
- ALL fnv/golden comparisons of the 8 real files (P1-P4 + N1-N4); genuine-pixel legs (M1-M8 textured quads, M4/M9 ctrl-line geometry); string-entry rendering (TextEnglish pair + decode seat — entry-ids only meanwhile); line-primitive legs (M10); `draw_line_task_data` armed (a3-fix unlanded ⇒ T9c genuine-color legs HOLD).
- `preview.sh modesel-*` genuine subject: frames-genuine grammar only once footage settles naming (census §5); synth-only subject otherwise.

## 3. Meter expectations — arrival-conditional table

Meter rows below are expectation-only; **no T9c meter serial is pinned** in any landed doc (grep of
`docs/p3-meter-ledger-1.md` @HEAD = 0 hits for t9c/modesel). T9c is 3 events per census §4.

| Arrival state | Meter expectations (T9c) | Notes |
|---|---|---|
| **Supply arrives pre-T9c** (all 8 files staged + receipts) | T9c can type genuine legs; driver CHECK unpinned (new `host/gx/dl/**` driver leg, census open-Q 5, separate-binary law); hg3 meter +nT9c checks unpinned (illustrative serial none exists — receipt states grep figure); frames/exit/settled Δ0 law unchanged; genuine-subject `preview.sh modesel-*` legal | fmt-discovery event per new archive (census §2/stop-2; outside {0x09, 0xa08, 0x0E} ⇒ STOP-census-ask); footage §5 still required for ±0 anchor |
| **Supply arrives at-T9c** (staging mid-seat) | Genuine legs HOLD; synth silhouette + counted text/snd leg proceeds (synth-never-owner-art law); G-1 count-9→12 retarget is T9c's (t9a open-Q5, pre-authorized); hg3 receipt states structural-walk counts only | Do not arm `draw_line_task_data`; do not mark genuine |
| **Never** (no supply) | T9c ships structural legs + synth silhouette + preview.sh synth-only subject only; **0 of 8 genuine legs**; G-1 retarget deferred to T9c wake; all HARD-GATED rows stay GATED-BY-SUPPLY | T9c is not skippable — the walk is law-free and reachable (census §6: structural on-screen walk reachable in ONE seat session post-T8) |

## 4. Stops

1. **GATED-BY-SUPPLY typed with a guessed value ⇒ STOP** — any fnv/golden/size/line-geometry value typed
   instead of a GATED-BY-SUPPLY row = fabrication; do not proceed, do not "fill in".
2. **Synth substitution into T9c acceptance ⇒ STOP** — synthetic bytes never count as genuine owner pixels
   (synth-never-owner-art law; supply-ask law). Synth legs may only discharge structural/counted legs;
   the 8 owner-ask rows stay live and unmodified (synth-epi §5).
3. **Naming wall** — any `TAdStorySelectGC` / `TAdSelectGameModeGC_802C4748` cite = stale/wrong scene ⇒
   STOP-census (census §0/§7 stop-1); milestone name unsettled until §5 footage.
4. **N4 class error** — `AdDrawLineTask.prs` routed through any GVM/GVRT walk ⇒ STOP (RelocatedFile data blob;
   receipt = size+fnv only; verify_supply "no container magic" branch).
5. **fmt outside {0x09, 0xa08, 0x0E}** on any real arrival ⇒ census stop-2 (STOP, census, ask).
6. **a3-fix unlanded** ⇒ genuine-color legs HOLD; synth/geometry legs legal (census stop-6).
7. **Guide strings never fabricated** — entry-ids counted until TextEnglish pair + decode seat (D-F7-3; census stop-7).
8. **T9c does not re-arm T9a/T9b legs** — append-only, never re-armed (consolidate §1/§4).

## 5. Verdict — how much of T9c is pre-typed NOW

**Pre-typed (this doc):** the full structural skeleton of T9c — per-element supply-gate table (§1), the
zero-supply-typable vs HARD-GATED split (§2), 3-row arrival-conditional meter table (§3), and the stop set
(§4). This is the pre-type; it authorizes **no typed bytes, no fnv, no genuine leg**.

**Not pre-typed / remainder (named):**
- ALL genuine-pixel legs of M1..M8 + M10 line-prim legs (8 real files + footage §5) — HARD-GATED.
- The driver leg (new `host/gx/dl/**` modesel driver, census open-Q 5) — needs T9c wake + footage/naming.
- `preview.sh modesel-*` genuine subject — needs §5 footage anchor.
- G-1 count-9→12 retarget — T9c's own event, pre-authorized but NOT pre-typed here.
- hg3/driver/menu meter serials for T9c — unpinned; receipt-grep grammar only.

Remainder is entirely supply-gated; nothing in §5 remainder is typeable from era decls alone.

*Claims==stat: docs/p3-t9c-presheet-1.md*
