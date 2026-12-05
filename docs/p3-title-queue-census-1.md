# P3-TITLE-QUEUE-CENSUS-1 — title-screen queue census (ZERO-BUILD, 2026-12-02)

Zero-build paper lane. Repo tip at write: `30bb230` (git rev-parse same-turn); commit-step re-resolved same-turn at commit: `5f11d3a` — drift since write = 3 docs-only sibling commits (P3-432-SYM-IMPACT-1 `9f662b1`, P3-BKT6A-ARM-1 `ca78ba8`, P3-T2-VERIFYSTAMP-1 `5f11d3a`), host/ committed-tree delta EMPTY in that band (git diff 30bb230..5f11d3a -- host/ = 0). Committed reads only
(`git show HEAD:` / `git grep HEAD` / `git ls-tree` / `git log --format=%s`); working tree never read
as source except the read-only `host/bringup/local_assets/` listing (path-class names only; bytes
never committed). Submodule `external/pso-decomp` gitlink `8369a016f5f2ca900945c77e2c43a31989e13975`
ls-tree same-turn, checkout untouched. Disc paths never printed. Sibling-owned modified code files
(3 M: `gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh` — live R-c seat-lane payload, uncommitted)
never read/staged/touched; engine trio (`gx_dl.c` / `gx_dl.h` / `gx_dl_metal.m`) was committed by
P3-RD-MULTIBIND-1 (`2082ffb`) — never staged, never touched. No -A/amend/push/kanban/builds.
Claims==stat: docs/p3-title-queue-census-1.md (1 file).

Purpose: one row per title-family rung with status and the EXACT blocking predicate, from live
evidence only. Supply asks inherited verbatim from `docs/p3-supply-ask-consol-2.md` (landed 33f5fd5) —
not re-derived; OPEN/LANDED/DEAD ask rows are restated, never re-derived.

## 1. Live state snapshot (same-turn greps @`5f11d3a`)

| Marker | Value | Read-out |
|---|---|---|
| HEAD | `5f11d3a` P3-T2-VERIFYSTAMP-1 (docs only, ZERO-BUILD); `30bb230` P3-REPIN-STATUS-1 at write | `git rev-parse HEAD` |
| gitlink `external/pso-decomp` | `8369a016f…` (HELD — band-delta-2 / repin-status-1 HOLD) | `git ls-tree HEAD external/pso-decomp` |
| waiver `host/bringup/waiver-header.sha256` | `93f0e5fa…` (v8 LANDED f82e564; any other => STOP) | `git show HEAD:… | cut -c1-8` |
| hg3_trial_test `CHECK(` | label **64** / truth **63** (`grep -vc '^[[:space:]]*#'` = 63) | T3-UNLANDED marker (expect 68/67 post-T3) |
| `g9_log[` cap | `256` @`:28` (`g9_log[256]` == 1) | T3-UNLANDED marker (T3 flips 256→512) |
| `g9_t2_` / `title_scene_instance` in host/ | **0** / **0 hits** (EV-4 link gap live) | T2-UNLANDED marker |
| `P3-T2-SEAT-1` / `P3-T3-SEAT-1` / `P3-R-C-RESEAT-1` / `P3-BK-` / `P3-T6A-` / `P3-T4-SYNTH` / `P3-T5` subjects | **0 hits each** (`^P3-RD-MULTIBIND-1` = 1 — engine LANDED, not seated) | all unlanded; R-c' NOT seated |
| `RB_CANARY_MAX` (`gx_menu_driver.cpp:57`) | **8** (a3-fix-only; R-c expects 12) | R-c-UNLANDED marker |
| `GX_TITLE_SYNTHETIC` / `GX_TITLE_` in host/ | **0 hits** | title surface ABSENT |
| `git ls-tree HEAD host/gx/dl/` title count / `gx_dl.mk` `title:` / `preview.sh` title | **0** / **0** / **0** | T4-absent marker |
| local_assets: `Title_eng.prs` / `Title_eng.gvm` | **0** (listing) | A1 OPEN; 0/12 census |
| local_assets: `title_synth.gvm` + `title_synth.slices.json` | **2 present** (65606 B / 607 B, fnv `0xFC1F1EB79CB71A66` / `0xEB23B61F7CBA5376`, landed `c317ce5`) | synth pair LANDED |
| `preview.sh` alternation `:54` | `window|dl|menu|logo|logo-genuine|frames-genuine` (no `title-*`) | first-lander state intact |
| `git status --porcelain` | 3 M (R-c trio payload) + 5 `build/` dirs + `scratch/` | nothing staged |
| P3-RD-MULTIBIND-1 (`2082ffb`) | LANDED (engine: per-display-list-call segment table + generation-keyed texture store; 3 files, +103/-14) | engine hunk committed |
| P3-MULTIBIND-STOP-1 (`0d27f31`) | LANDED (partial stop-datum: menu **17/19**, 7 MISMATCH rows — sheet-dispute, NOT a regression) | R-c' NOT seated |
| P3-BKT6A-ARM-1 (`ca78ba8`) | LANDED mid-lane — BK + T6a FULL cards now exist | §0 rung-status table: T2 CARDED (25ed29d stale; wake-cards §2 b4f8aed supersedes) · T3 CARDED (c84a08b) · BK CARDED (§1) · T6a CARDED (§2) · T4-synth CARDED (69857c5) · T4-bytes CARDED (b8ff685) · T5 CARDED (08a9ab2) · R-c-prime CARDED (f636785) |

## 2. Rung census (columns: rung / carded Y-N with doc cite / status / blocker / exact missing asset)

Blocker taxonomy: **SEAT** (engine/seat-side disposition) · **BYTES** (owner asset drop) ·
**A3-LAW** (owner polarity/discriminator) · **WAKE-CHAIN** (predecessor rung unlanded) ·
**NONE-READY** (owner-action / not seat-dispatchable / out of scope).

| Rung | Card | Status | Blocker | Exact missing asset (BYTES rows) |
|---|---|---|---|---|
| **T1** (payload-arm → title mints) | YES — `docs/p3-t1-presheet-1.md` (pre-authored; no arm card) | **LANDED** (`ba3a7a4`, ancestor YES) | NONE — landed | n/a |
| **R-d4** (L9-S2 gate rewrite) | YES — `docs/p3-rd4-presheet-1.md` | **LANDED** (`bf5785c`, ancestor YES) | NONE — landed | n/a |
| **a3** (a3-fix, RGB5A3) | YES — `docs/p3-a3fix-arm-1.md` (+ E1 `3f453c7` + E2 `aad13b8`) | **LANDED** (both shas ancestor YES; V-bitrep = gate law, owner conviction 2026-11-30) | NONE — landed | n/a |
| **R-c-prime / MULTIBIND** (R-c reseat: 12-canary, chrome-page fnv, LIST-C/D) | YES — `docs/p3-rcprime-card-1.md` (`f636785`, pre-inked R-c' reseat card; trigger RD-MULTIBIND-1 landing — FIRED `2082ffb`; trio UNCOMMITTED). rc-arm `10ee3ac` + rc-t2-arm-refresh `4464d77` = historical | **IN-FLIGHT / STOP — NOT SEATED**. Engine LANDED (`2082ffb`, 3 files); stop-datum LANDED (`0d27f31`: menu 17/19, 7 MISMATCH rows all chrome-region ±0 cells — 9-slice corners/edges vs interior overdraw; geometry-vs-want-table sheet-dispute, NOT a code regression); trio (`gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh`) UNCOMMITTED (3 M live) | **SEAT** — R-c' not seated; disposition of the 7-cell sheet-dispute per `docs/p3-rc-consolidate-1.md` + `docs/p3-multibind-stop-1.md`; no blind re-type | n/a (stand-ins present: sinbd.gvr × hyouji_a.gvp real-era-wrong-bank pair + synthetic CI8 bank) |
| **T2** (`initialize_lobby_title_scene` real supply leg) | YES — `docs/p3-t2-arm-1.md` (`25ed29d`, STALE by E2/R-c-era values; wake-cards §2 `b4f8aed` supersedes its verify block; rc-t2-arm-refresh `4464d77` historical; brief `docs/p3-t2-seat-brief-1.md`) | UNLANDED (0 `P3-T2-SEAT-1`; `tts` == 0; `g9_t2_` == 0; `title_scene_instance` == 0) | **WAKE-CHAIN** — R-c unlanded (card §4 row 1: R-c stop/unlanded ⇒ T2 stays PARKED). Law-free, bytes-free (synth legs legal), but chain-gated | n/a for synth legs (title_synth pair PRESENT); T2 is supply-parse-only, never needs Title_eng |
| **T3** (TTitleScene ctor real) | YES — `docs/p3-t3-arm-1.md` (`c84a08b`, refreshed; supersedes stale `2e7eae8`) | UNLANDED (`g9_log[256]` == 1 @`:28`; hg3 64/63; 0 T3 markers) | **WAKE-CHAIN** — T2 unlanded (card §4 row 1). a3-free, zero pixels | n/a |
| **BK** (brand-knob) | YES — `docs/p3-bkt6a-arm-1.md` §1 (`ca78ba8`, FULL card; supersedes stale `p3-bk-arm-1.md` 521b458/8d96e57 pre-hunkretype) | UNLANDED (`GX_LOGO_BRAND` == 0; alternation still original 6 subjects) | **WAKE-CHAIN** — T3 unlanded (card §4 row 1) | n/a |
| **T6a** (mk link-row move) | YES — `docs/p3-bkt6a-arm-1.md` §2 (`ca78ba8`, FULL card; supersedes stale `p3-t6a-arm-1.md` 877ce8e pre-hunkretype) | UNLANDED (`title:` == 0; 0 INPUT sites; A1–A6 needles count==1) | **WAKE-CHAIN** — BK unlanded (card §4 row 1) | n/a |
| **T4-synth** (synth-subset: SG-1/2/3/5 + T4b R1/2/3/5 + HOLD-a3 loud-SKIP + E1 driver) | YES — `docs/p3-t4synth-arm-1.md` (`69857c5`) | UNLANDED (title surface 0s; no `P3-T4-SYNTH`) | **WAKE-CHAIN** — T2+T3+R-c+BK+T6a all unlanded (card §4: P1–P7 must flip GO). NOT bytes-gated (synth-only; era-art gate 0 held) | n/a (title_synth pair PRESENT; `GX_TITLE_SLICES` intentionally UNSET) |
| **T4-full** (era-art full look: banner/tiles/rings/pulse/overlay, 22/23 GXBegin, owner-image ±0 anchors) | YES — `docs/p3-t4-arm-1.md` (`b8ff685`, at `4cdf20b`) + `docs/p3-t4-seat-brief-1.md` | UNLANDED (precondition held: title surface 0) | **BYTES** — primary; also **WAKE-CHAIN** (T2/T3/R-c: card §4 row 1) + **A3-LAW conditional** (H-1: title source carries no format field; contested-polarity route fires ONLY if real GVRT fmt==2-CLUT — a3-census owns verdict) | **`host/bringup/local_assets/Title_eng.prs`** (preferred: raw PRS stream bytes verbatim; accepted alt `Title_eng.gvm`, byte-exact decompress-only, GVMH magic @0, ≤ 0x100000) — supply-ask-consol-2 row A1, OPEN/ABSENT (0/12) |
| **T5** (on-screen present + blink; LEG 1 synth N=121; LEG 2 genuine) | YES — `docs/p3-t5-arm-1.md` (`08a9ab2`) | UNLANDED (no `P3-T4-SYNTH`; no receipt `docs/p3-t4-synth-1.md`; k4 intake = 0) | **WAKE-CHAIN** — T4-synth unlanded (card §4 row 1). **BYTES** — LEG 2 genuine capture (`GX_TITLE_EXIT=171`, N=171) + owner-eyeball era-art acceptance need the same asset; synth LEG 1 (N=121) is bytes-free but still T4-gated | LEG 2: `Title_eng.prs` / `Title_eng.gvm` (same row A1) |
| **Owner eyeball** (row 10, post-queue review) | **NO — cardless** (morning-pack §8 row 10: no arm doc) | NOT STARTED | **NONE-READY** — post-queue review; needs the T4/T5 renders + the A2 owner footage (post-PRESS-START frame). Owner image, NOT a file | **footage, not a file** — A2: one post-PRESS-START frame from EP1-US play footage (owner action; A2 kit landed `8a3795d`, A2-KIT-READY, frame PENDING) |
| **Pin bump** (row B, re-pin recipe) | **NO — cardless** (recipe `docs/p3-repin-430-1.md` + census `docs/p3-repin-431-1.md`, no arm card) | HELD — NOT STARTED | **SEAT** — held at `8369a016f` until upstream #432/#433 land-or-die (band-delta-2 HOLD; repin-status-1 HOLD) | n/a |
| **T4b** (builder-memcheck legs SG-R1/R2/R3/R5) | NO arm card — folded into T4-synth (legs per t45-intake §2; presheet `docs/p3-t4b-presheet-1.md`) | UNLANDED | **WAKE-CHAIN** — same gate as T4-synth (T2/T3/R-c/BK/T6a) | n/a (synth-side) |
| **T9c** (mode-select, post-chain) | **NO — cardless** (presheet `docs/p3-t9c-presheet-1.md`; no arm doc) | UNLANDED — post-chain, non-title-chain | **NONE-READY** — out of title-chain scope; owner-supply gated | **BYTES (post-chain):** `f256_player_tex_eng.prs` (C2), `f256_selectgamen_a_eng.prs` (C3), `f256_ad_eng.prs` (C4), `AdDrawLineTask.prs` (C5, data-class 0x4800), `f512_midashi_eng.prs` (C6), `f256_ad_pic_2.prs` (C7), `f256_backtext.prs` (C8), `f128_ray.prs` (C9) — supply-ask-consol-2 rows C2–C9, all OPEN/ABSENT |

**Ask rows inherited from supply-ask-consol-2 (not re-derived):** A1 Title_eng (OPEN), A2 Title_eng
footage (OPEN — owner action), A3 signboard/main-menu footage (OPEN — owner action; a3 discriminator
still live: signboard (274,114) magenta-vs-near-black + menu stem (71,335) cream-vs-gray), A4–A6
R-c trio assets (OPEN: f256_hyouji.prs, f256_hyouji_b.gvp, b256_mainmenu.gvp — authenticity-only,
non-blocking), B1–B9 (OPEN), C1–C9 (OPEN, post-chain), 2 NO-ACTION sidecars (title_eng.slices.json,
f256_hyouji.slices.json — derived by us), 28 PASS rows (incl. synth pair), 0 DEAD, 0 LANDED.

## 3. READY-NOW list (rung, first action)

Ordered by chain-legality; every row is a paper/owner action, NOT a dispatch.

1. **R-c-prime / MULTIBIND (live seat lane)** — first action: read `docs/p3-multibind-stop-1.md` +
   `docs/p3-rcprime-card-1.md` (`f636785`; trigger = RD-MULTIBIND-1 landing, FIRED `2082ffb`) +
   `docs/p3-rc-consolidate-1.md`; disposition the 7-cell sheet-dispute (trio geometry vs want table;
   no blind re-type, no trio edit). R-c' is the only rung with an in-flight seat payload; engine is
   LANDED (`2082ffb`). This is the ONE rung with a live seat-side action.
2. **BK / T6a paper re-arm** — first action: read `docs/p3-bkt6a-arm-1.md` (`ca78ba8`, FULL cards
   superseding stale `p3-bk-arm-1.md` / `p3-t6a-arm-1.md`); no seat until T3 lands (BK) / BK lands
   (T6a).
3. **T4-synth paper pre-check (law-free)** — first action: re-grep the T4-synth VERIFY-NOW block
   (`docs/p3-t4synth-arm-1.md` §5) at HEAD `5f11d3a` (title surface 0s, synth pair PRESENT, waiver
   `93f0e5fa`, gitlink held, alternation 6-subject); SG-1 era-cite adjudication is already CLEARED
   (@8369a016f) — the dispatch gate stays unmet (T2/T3/R-c/BK/T6a).
4. **T2 (paper re-arm)** — first action: re-read `docs/p3-t2-arm-1.md` (`25ed29d` stale; wake-cards
   §2 `b4f8aed` supersedes); do NOT seat; re-arm only at R-c landing (card §4 row 1).
5. **T3 (paper re-arm)** — first action: re-read `docs/p3-t3-arm-1.md` (`c84a08b`); no seat until T2 lands.
6. **Owner-action asks (not seat)** — A1 `Title_eng.prs`/`.gvm` (byte drop, T4 full-look + T5 LEG 2),
   A2 Title_eng footage (post-PRESS-START frame, ±0 anchor), A3 signboard footage (a3 discriminator)
   — route to Scott; no seat action until these land.
7. **T4-full / T5 / owner-eyeball / pin-bump** — not seatable now; see blockers above.

## 4. Counts + verdict

- Rungs tabled: 15 (T1, R-d4, a3, R-c-prime/MULTIBIND, T2, T3, BK, T6a, T4-synth, T4-full, T5,
  owner-eyeball, pin-bump, T4b, T9c) — 4 LANDED (T1, R-d4, a3, RD-MULTIBIND engine) /
  1 IN-FLIGHT-STOP (R-c-prime/MULTIBIND) / 8 UNLANDED-chain-gated (T2, T3, BK, T6a, T4-synth, T4-full,
  T5, T4b) / 3 cardless (owner-eyeball, pin-bump, T9c).
- **READY-NOW:** 3 seat-side paper actions (R-c-prime disposition; BK/T6a paper re-arm; T4-synth paper
  pre-check) + 1 owner-action set (A1/A2/A3). No seat dispatch is legal at `5f11d3a`.
- **Verdict: CENSUS-READY, NOTHING SEAT-READY.** Chain is parked at R-c-prime/MULTIBIND (stop-datum,
  SEAT blocker); T2+ is WAKE-CHAIN-gated; T4-full/T5 are BYTES-gated; pin-bump is HELD (#432). No GO
  fabricated. No seat dispatched.

*Claims==stat: docs/p3-title-queue-census-1.md (1 file). Discipline: zero builds, no launches, no
captures, no disc reads, no kanban; explicit-pathspec add; no -A/amend/push; disc paths never
printed; local_assets path-class only; sibling docs cited read-only, never staged or touched;
submodule gitlink `8369a016f` held; identity Scott Lowry <Scott@ScottLowry.net>.*
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-title-queue-census-1.md:53 needle "alternation still original 6 subjects" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-title-queue-census-1.md:84 needle "alternation 6-subject" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
