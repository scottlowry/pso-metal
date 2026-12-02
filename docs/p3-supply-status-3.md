# P3-SUPPLY-STATUS-3 — owner supply-ask status refresh after T2 loader landing (ZERO-BUILD, own-path)

Purpose: refresh the per-ask table against the live tree after the T2 loader landing (`305c9e4`, P3-T2-SEAT-1) and re-issue the ONE status sheet. The killed supply-status-2 lane never landed (`git show HEAD:docs/p3-supply-status-2.md` → fatal: path does not exist in 'HEAD' — this doc replaces it). ZERO-BUILD: no make/ninja/run.sh/preview/binary, no build/ writes; committed reads `git ls-tree HEAD` / `git show HEAD:<path>` / `git rev-parse HEAD` only; working tree never read as source except the read-only local_assets filename listing (path-class names only; bytes never committed, never hashed here). Disc paths never printed; local_assets path-class names only. Submodule `external/pso-decomp` gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched. No -A, no amend, no push, no kanban, no builds, no writes outside this doc. Scott Lowry identity. Claims==stat: docs/p3-supply-status-3.md (1 file).

Intake state (write-step, same-turn): HEAD `e242ee63736313b1b5a3850b9fbf3e846ab17a53`; `git status --porcelain` same-turn → 0 tracked modifications (untracked `build/bringup`, `build/gxdl`, `build/gxwindow`, `build/input`, `build/vi_branch`, `scratch/` — sibling-owned, never read/staged/touched); `git ls-tree HEAD external/pso-decomp` → `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` (HELD).

**T2 loader landing — what changed for the owner (305c9e4, P3-T2-SEAT-1):** the §9.1 loader now magic-sniffs `GX_TITLE_GVM` bytes — `GVMH` at 0 → parse directly; else PRS stream → decompress via the landed PRS decoder first; size cap 0x100000; synth opt-in refuse (`GX_TITLE_SYNTHETIC=1` required for non-era names); expected=min(21,count); banner + receipts. Era-true title pixels are now gated **ONLY on staged files arriving** — no further host code is needed for the REAL-supply walk (title-supply §4 env contract, landed in this commit). Era-name `Title_eng.*` basename = genuine path; `GX_TITLE_SYNTHETIC=1` opt-in for non-era names.

**Title_eng presence grep (same-turn, committed-tree only):** `git ls-tree HEAD host/bringup/local_assets/` → **`100644 blob 108f593…  host/bringup/local_assets/README.md` ONLY** — zero asset files committed. Untracked local listing (read-only, class-name only): `title_synth.gvm` + `title_synth.slices.json` (synth-only silhouette, LANDED c317ce5) — **no `Title_eng.prs` / `Title_eng.gvm` / `Title_eng.*` era-named file present**.

Verdict key: **OPEN** = ask outstanding (this turn). **ABSENT** = asset not on the live listing (local or committed). **OPEN-IMAGE** = owner image, not a file.

## A. TITLE CHAIN — do NOW

| # | Ask (path-class) | Status @ write-step | What unblocks if arrived |
|---|---|---|---|
| A1 | `host/bringup/local_assets/Title_eng.prs` (preferred) / `Title_eng.gvm` | **OPEN — ABSENT.** Committed tree: README-only. Local listing: synth pair only, no era-name file. | **drop `Title_eng.prs` or `.gvm` into `host/bringup/local_assets/` per title-supply §4; T2 loader consumes both forms (magic-sniff landed at 305c9e4) — zero further host code needed for REAL-supply walk; T4 full-look then unblocks.** |
| A2 | `Title_eng` footage — owner image, not a file | **OPEN-IMAGE.** (not a file; not listed by path) | T4/T5 ±0 pixel anchor + owner-eyeball era-art acceptance; A2 kit LANDED (8a3795d), frame PENDING |
| A3 | Signboard / main-menu footage — owner image, not a file | **OPEN-IMAGE.** (not a file) | a3-fix/R-c discriminator: signboard px (274,114) magenta-vs-near-black + menu stem (71,335) cream-vs-gray |
| A4 | `host/bringup/local_assets/f256_hyouji.prs` (alt `.gvm`) | **OPEN — ABSENT.** | R-c swap-in: LIST-C slot-1 page × `f256_hyouji_b.gvp` (bank 0x41) + first-menu interior (LIST-D slot-11 × `b256_mainmenu`) |
| A5 | `host/bringup/local_assets/f256_hyouji_b.gvp` | **OPEN — ABSENT.** | R-c: chrome frame TLUT bank 0x41 |
| A6 | `host/bringup/local_assets/b256_mainmenu.gvp` | **OPEN — ABSENT.** | R-c: first-menu interior slot-11 TLUT bank 0x44 |

## B. DECISION / R-d — non-pixel, non-title-chain

| # | Ask (path-class) | Status @ write-step | What unblocks if arrived |
|---|---|---|---|
| B1 | `host/bringup/local_assets/TextEnglish.pr2` | **OPEN — ABSENT.** | G4 row-6 decision (TWindowKeyBoardSoft BLOB-GATED); T9c guide/banner strings (blocks 0x13/0x15/0x28) |
| B2 | `host/bringup/local_assets/TextEnglish.pr3` | **OPEN — ABSENT.** | same pair with B1 |
| B3 | `host/bringup/local_assets/f256_hyouji_c.gvp` | **OPEN — ABSENT.** | full R-d window tree: banks 0x42/0x45/0x46/0x47/1/0x4A/0x43 |
| B4 | `host/bringup/local_assets/f256_actionpallet_a.gvp` | **OPEN — ABSENT.** | same |
| B5 | `host/bringup/local_assets/f256_actionpallet_b.gvp` | **OPEN — ABSENT.** | same |
| B6 | `host/bringup/local_assets/f256_actionpallet_c.gvp` | **OPEN — ABSENT.** | same |
| B7 | `host/bringup/local_assets/r256_symparts.gvp` | **OPEN — ABSENT.** | same |
| B8 | `host/bringup/local_assets/f256_duelcount.gvp` | **OPEN — ABSENT.** | same |
| B9 | `host/bringup/local_assets/f256_carsol.gvp` | **OPEN — ABSENT.** | same |

## C. MODE-SELECT (T9c) — post-chain, genuine pixels only

| # | Ask (path-class) | Status @ write-step | What unblocks if arrived |
|---|---|---|---|
| C1 | Mode-select footage — owner image, not a file | **OPEN-IMAGE.** | T9c ±0 anchor + milestone-name settlement (mode-5 `TAdSelectGameModeGC` vs mode-4 `TAdStorySelectGC`); rides the same sitting |
| C2 | `host/bringup/local_assets/f256_player_tex_eng.prs` (N1) | **OPEN — ABSENT.** | T9c genuine pixels: M5 |
| C3 | `host/bringup/local_assets/f256_selectgamen_a_eng.prs` (N2) | **OPEN — ABSENT.** | T9c genuine pixels: M6/M7 |
| C4 | `host/bringup/local_assets/f256_ad_eng.prs` (N3) | **OPEN — ABSENT.** | T9c genuine pixels: M8 |
| C5 | `host/bringup/local_assets/AdDrawLineTask.prs` (N4 — RelocatedFile data blob, 0x4800, NOT GVM/GVRT) | **OPEN — ABSENT.** | T9c genuine pixels: M10 (data-class) |
| C6 | `host/bringup/local_assets/f512_midashi_eng.prs` (promo 1) | **OPEN — ABSENT.** | T9c genuine pixels: M4 |
| C7 | `host/bringup/local_assets/f256_ad_pic_2.prs` (promo 2) | **OPEN — ABSENT.** | T9c genuine pixels: M1 |
| C8 | `host/bringup/local_assets/f256_backtext.prs` (promo 3) | **OPEN — ABSENT.** | T9c genuine pixels: M2 |
| C9 | `host/bringup/local_assets/f128_ray.prs` (promo 4) | **OPEN — ABSENT.** | T9c genuine pixels: M3 |

**C2–C9 rows UNCHANGED (T9c DEFINITION-PENDING):** the 305c9e4 T2 landing is title-specific (title-chain loader); it does NOT move any C2–C9 row, does NOT unblock T9c, and does NOT change the T9c seat state. T9c remains PARKED — naming wall open (C1 footage OPEN-IMAGE), 8/8 files ABSENT, no seat brief (`docs/p3-t9c-seat-brief-1.md` ABSENT), T9a/T9b unlanded, no meter serials, no landing receipt. Synth-epi pair (15/15 staged, class-name only) stays synth-only and never substitutes.

## D. Owner-action ranking (A1 first)

1. **A1** — `Title_eng.prs` / `.gvm` byte drop (unblocks T4 full-look; the ONE genuine-supply gate).
2. **A2 / A3** — footage images (unblocks T4/T5 ±0 anchor + a3-fix/R-c discriminator).
3. **A4–A6** — R-c trio (f256_hyouji.prs, f256_hyouji_b.gvp, b256_mainmenu.gvp).
4. **B1 / B2** — TextEnglish pair.
5. **B3–B9** — R-d banks (7 files).
6. **C1** — mode-select footage (owner image; settles T9c naming wall).
7. **C2–C9** — T9c files (8 files; post-chain, DEFINITION-PENDING — re-check at T9b landing + definition inputs).

## E. No-action / pass (unchanged, not re-derived)

- **NO-ACTION sidecars:** `title_eng.slices.json` (derived by us from landed `Title_eng.gvm`); `f256_hyouji.slices.json`. Never staged by owner.
- **PASS rows (already in local_assets, class-name only):** 13 core (`S18all04.fon`, `TextureEnglish.gvm`, `b256_menutext01_e.GVP`, `f064_wordmojitex_eng.GVP`, `f128_keyeng.GVP`, `f256_alphabet.gvp`, `f256_symbolsetumei_eng.GVP`, `hyouji_a.gvp`, `logo_e.gvm`, `logo_e.slices.json`, `sinbd.gvr`, `title_synth.gvm`, `title_synth.slices.json`) + 15 epi-synth files — all present, synth never counts genuine.
- **Synth fallback status (unchanged):** SG-1 CLEARED machine-first @8369a016f; synth legs only; `GX_TITLE_SYNTHETIC=1` REQUIRED for the synth pair; synth artifact never counts genuine in any gate receipt.

## F. Discipline / cites

ZERO-BUILD — no make/ninja/run.sh/preview.sh launches; stdlib reads only; local_assets read-only (filename listing only, class-name only, bytes never committed). Submodule `external/pso-decomp` detached @`8369a016f` (ls-tree same-turn, checkout untouched). Disc paths never printed; local_assets class names only. Own-path add exactly this one file; no -A, no amend, no push, no kanban, no builds, no writes outside this doc. Scott Lowry identity.

Sources read IN FULL (committed, `git show HEAD:<path>`, this turn): docs/p3-supply-ask-consol-2.md (33f5fd5) §0/§A/§B/§C, docs/p3-title-supply-1.md (§4 env contract + §5), docs/p3-t9c-arm-1.md (C2–C9 rows + VERIFY-NOW block), `git show 305c9e4 --format='%B' -s` (T2 loader landing: magic-sniff PRS, 0x100000 cap, synth opt-in refuse, expected=min(21,count), banner+receipts).

*Claims==stat: docs/p3-supply-status-3.md (1 file).*
