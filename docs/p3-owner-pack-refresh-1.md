# P3-OWNER-PACK-REFRESH-1 — owner-action pack re-measure at post-T3 metal HEAD (ZERO-BUILD, own-path, 2026-12-02)

Purpose: re-measure every owner-action ask in `docs/p3-owner-pack-1.md` (the one page for Scott, written at HEAD `d8d730f`, P3-OLDPOL-REAUDIT-1) against live HEAD. Append-only new file; landed pack text untouched. Audience: the era-witness/asset-supplier (Scott). ZERO-BUILD: no make/ninja/run.sh/preview/binary; committed reads via `git show HEAD:` / `git ls-tree` / `git grep` / `gh pr view` (read-only) only; `local_assets` read as a names-only path-class listing (bytes never printed, never committed); submodule gitlink `external/pso-decomp` `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched. Dirty host/ files NEVER read/staged/touched (working tree at write-step carries only `build/**` + `scratch/` untracked junk + no host/ M). Disc paths never printed. No -A/amend/push/kanban/builds. Scott Lowry identity. Claims==stat: docs/p3-owner-pack-refresh-1.md (1 file).

Headline: HEAD re-resolved at write-step (`git log -1 --format=%H`; see report for both steps). The pack was authored pre-T2/T3/R-c-reseat and pre-upstream-merge; its T2/T3/R-c/upstream claims are STALE-BY-LANDING. Every ask below is re-measured at live HEAD; nothing is silently passed.

## 1. A1 — Title_eng bytes (the ONE byte-drop that gates T5 genuine title)

| row | evidence | NOW |
|---|---|---|
| Exact filenames wanted (path-class only) | `host/bringup/local_assets/Title_eng.prs` (preferred: raw PRS stream, NO container header/magic; PRS-decompress only to the `.gvm` alternative) / `host/bringup/local_assets/Title_eng.gvm` (byte-exact decompress-only, GVMH magic @offset 0, size ≤ 0x100000) — from pack §1, unchanged | still wanted, unchanged |
| Path-class availability in the class dir | `ls host/bringup/local_assets` at HEAD (names only, no sizes/bytes): **no `Title_eng.*` present**; synth pair only (`title_synth.gvm` + `title_synth.slices.json`, record-0xA silhouette, never era art) | **STILL OPEN — 0 in the class dir** |
| Code-side dependency (loader) | T2 seat `305c9e4` (P3-T2-SEAT-1) LANDED: `host/bringup/hg3_trial_seam.cpp` reads `GX_TITLE_GVM` (`:174`) + synth opt-in refuse (`:202-203`); `load_streamed_prs_texture` decl+def live (`ladder9_trial_prelude.h:156` / `hg3_trial_seam.cpp:169`); EV-4 `title_scene_instance` def T2-owns (gen:462, single emit, guard :442 requires era slice count==1); 0x100000 cap; era-named basename (`Title_eng.*`) = genuine no opt-in; non-era = `GX_TITLE_SYNTHETIC=1` REQUIRED, absent ⇒ refuse exit 2; expected=min(21,count); banner + T2-S1/T2-S2 receipts (fnv `0xFC1F1EB79CB71A66` repo-prime, receipt-verified, never re-derived zero-build) | **UNBLOCKED-BY: T2 seat `305c9e4` (loader ready)** — code side satisfied |
| What unblocks | T4 full-look (bytes gate in landplan §1.1 — `v5 → T2 → T3 → [a3 gate] R-c → [bytes gate] T4 → T5`); T5-capture LEG 2 (the only legal genuine run — T5 gated on T4 + Title_eng supply, per `docs/p3-t45-post-land-recheck-1.md` @ `593bc64`); owner-eyeball era-art acceptance | **unchanged** |
| T5 gate NOW | `^P3-T4-SYNTH-1` anchored == 0 (T4 not landed); title surface 0 (`ls-tree host/gx/dl/` title == 0; `gx_dl.mk` `title:` == 0; `preview.sh` `title` == 0; `gx_title_driver.cpp`/`gx_title_dl.h` ABSENT; `GX_TITLE_SYNTHETIC` 2 lines = T2 loader only); Title_eng 0/12; pointer doc `593bc64` POINTER-ACTIVE / T4/T5 SEAT-READY: NO; double-run seat leg NOT-RECHECKED | **T5 STILL PARKED — bytes gate OPEN; LEG 2/3 NOT tonight** |
| Owner action | **ONE `Title_eng.prs`/`.gvm` byte drop** | **PENDING (unchanged)** |

**Bottom line for A1:** the byte-drop is the ONLY gate for genuine title pixels. The loader is ready (T2 landed); the drop is not. Do NOT stage `title_eng.slices.json` — derived by us from the landed `.gvm`, never owner-staged.

## 2. A2 — title scene frame (ONE post-PRESS-START frame)

| row | evidence | NOW |
|---|---|---|
| What is wanted | ONE owner post-PRESS-START frame from your own PSO EP1-US play footage — title present, state 0, PRESS START quad (record 0xA) only, 640×480 4:3, no crops/re-encode (pack §2; kit `8a3795d`, A2-KIT-READY) | unchanged |
| Kit status | `8a3795d` (P3-A2-TITLECHECK-1) LANDED: 14-row checker spec, PRESS START (193,338)-(449,370), menu rows 0xB-0xE, pulse/rings/overlay quads, wave anchors f=0:127/30:255/60:127/90:0/119:120, 6 timing constants | **LANDED** |
| Status NOW | frame **PENDING** — owner footage; ±0 era-pixel cell rows PENDING A1 supply (today the checker prints geometry/phase/timing EXPECTATION-ONLY; no ±0 rows) | **STILL OPEN** |
| Unblocked-by | A1 (bytes) for the ±0 rows; kit already landed | **none for the frame itself** — owner footage |

## 3. A3 — signboard wall + EP main-menu frame

| row | evidence | NOW |
|---|---|---|
| What is wanted | ONE logo/title-phase signboard wall frame + any EP main-menu frame with the title string (pack §2; `docs/p3-a3-impact-1` §3; supply-ask-consol-2 row A3) | unchanged |
| Discriminator context | RGB5A3 polarity is the landed-but-owner-convicted discriminator: signboard px (274,114) magenta-vs-near-black + menu stem (71,335) cream-vs-gray (AA px (95,332) red-vs-black; chrome glyph palette cyan-ramp-vs-translucent-white); `docs/p3-rgb5a3-witness-1.md` closes landed-polarity-contradiction as STOP-level datum — the only remaining discriminator is owner footage / authoritative spec | **owner footage still REQUIRED** |
| R-c discriminator claim | pack said: "R-c discriminator still UNSETTLED at HEAD (a3-fix E1 `3f453c7` + E2 `aad13b8` landed; R-c' not seated)" | **STALE-BY-LANDING** — R-c reseat `b21b669` CLOSED: menu 19/19, `verify_failures=0`, CA-R3 gap resolved, trio 0 M |
| Status NOW | frame **PENDING** — owner footage (signboard wall + EP main-menu with title string) | **STILL OPEN** |
| Unblocked-by | none (owner footage; no code dependency; R-c reseat closure removes the pack's "R-c not seated" blocker but the frame is owner-pending regardless) | — |

## 4. Approvals pending your word

| ask | pack claim (d8d730f) | NOW (live HEAD) |
|---|---|---|
| Fork-branch delete list | NONE pending (`43b4e86`: 7 fork-side PRs all CLOSED, never merged; head branches already deleted from the fork; only `refs/pull/N/head` remain; all DIVERGED vs origin/master — step-6 gate NOT met; list EMPTY) | **UNCHANGED — still NONE** (live `gh pr list -R scottlowry/pso-decomp --state all`: #1-#7 all CLOSED, never merged; head branches gone). Do NOT prune `master` or any of the 7 closed heads |
| Upstream commits/PRs awaiting your word | ZERO in flight (`#432` ANCHOR-THREAT `9f662b1` + `#433` middleware re-org both OPEN/HELD; pin `8369a016f` HELD) | **ZERO in flight — now for a different reason: both are MERGED**. `#432` MERGED 2026-12-02T19:40:26Z (`-sym` generated static-initializers); `#433` MERGED 2026-12-02T23:25:38Z (`middleware/` per-library folders) — both verified live via `gh pr view` (read-only). `#434` (FMA spell-out, baseRefOid == bump candidate `bf132c6a09`) MERGED 2026-12-03T00:39:19Z |
| Era-pin bump posture | pack: pin `8369a016f` HELD; bump gated on land-or-die + #432/#433 + full run.sh at post-merge tip (band-delta-2 HOLD; repin-status-1 HOLD; `4826366` prescreen) | **pin `8369a016f` STILL HELD** (gitlink unchanged at HEAD). Posture changed: land-or-die resolved to LAND; single era-pin bump at seat-clear gated on `docs/p3-pinbump-433-census-1.md` (`653b800`) — HOLD condition (#434 terminal) is now MET (#434 MERGED) → flip condition "GO-BUMP-NOW-AT-SEAT-CLEAR" is satisfiable at seat-clear (BK armed, not dispatched). **NOT now** — never concurrent with a seat lane; any gitlink move = STOP-census |

## 5. What is NOT blocked on you right now (re-measured)

| item | pack claim | NOW |
|---|---|---|
| T2 — `tts`/`title_scene_instance` | UNLANDED (`tts`==0, `title_scene_instance`==0) per `0e6de6f` census | **STALE** — T2 LANDED `305c9e4` (P3-T2-SEAT-1, audited `92546f0`; EV-4 def T2-owned; `tts`==1; g9_t2_ 12/1/1 across 3 host files; load_streamed_prs_texture decl+def ==2) |
| T3 — hg3/g9_log | UNLANDED (hg3 64/63, g9_log cap 256) | **STALE** — T3 LANDED `eb8affe` (P3-T3-SEAT-1): hg3 meter 68/67, `g9_log` 512, run.sh 15/15 legs 0 FAIL (integrator-same-turn) |
| BK — `GX_LOGO_BRAND` | UNLANDED (==0) | **STILL TRUE** — `GX_LOGO_BRAND` == 0 (preview.sh grep == 0; no host/ hit); BK armed, not dispatched (`52f27ce` PARTIAL-1 disclosed; `^P3-BRANDKNOB-LAND-1` == 0) |
| T6a — `title:` | UNLANDED (`title:`==0) | **STILL TRUE** — `gx_dl.mk` `title:` == 0 |
| T4-synth — paper pre-check | paper-only (SG-1 CLEARED @8369a016f; dispatch gate unmet) | **STILL TRUE** — SG-1 CLEARED; T4 PARKED behind BK/T6a (`934d554` t45-arms-adjudication: chain order rows 6–7 precede row 8; pointer `593bc64` must be re-adjudicated READY-AT-LANDING before dispatch) |
| A4–A6 trio + B1–B9 + C2–C9 assets | OPEN/ABSENT, none on the title chain tonight | **STILL TRUE** — `f256_hyouji.prs` / `f256_hyouji_b.gvp` / `b256_mainmenu.gvp` (R-c re-pin set) absent from the class dir; sidecars `title_eng.slices.json` / `f256_hyouji.slices.json` are derived by us — do NOT stage |

## 6. Bottom line

| | |
|---|---|
| Original sheet count (owner-pack-1, `d8d730f`) | **3** — ONE `Title_eng.prs`/`.gvm` byte drop + ONE A2 post-PRESS-START frame + ONE A3 signboard/menu frame |
| Current owner-action count at HEAD | **3** — A1 byte drop STILL PENDING (code-side unblocked by T2 `305c9e4`), A2 frame STILL PENDING (kit `8a3795d` landed), A3 frame STILL PENDING (R-c reseat `b21b669` closed; footage still required) |
| Approvals pending word | **0** — fork-branch delete list EMPTY (7 closed PRs, branches deleted); upstream ZERO in flight (#432/#433/#434 all MERGED) — nothing awaits Scott's merge/review word |
| The one byte-drop gating T5 genuine title | **A1 `Title_eng.prs`/`.gvm`** — path-class names only, gitignored drop dir; raw PRS preferred, decompress-only alt; GVMH magic @0; size ≤ 0x100000; never hand-decompress; no golden exists; never stage `title_eng.slices.json` (derived by us) |

Until A1 lands, T4-full stays gated, T5 LEG 2 stays out, owner-eyeball stays EXPECTATION-ONLY, and the only legal title-side render remains synth (record-0xA silhouette; `GX_TITLE_SYNTHETIC=1` + banner receipt; `GX_TITLE_SLICES` UNSET). Synth is never era art and never a substitute for A1.

*Claims==stat: docs/p3-owner-pack-refresh-1.md (1 file). Discipline: zero builds, no launches, no disc reads, no kanban; explicit-pathspec add; no -A/amend/push; disc paths never printed; local_assets path-class names only; sibling docs cited read-only, never staged/touched; submodule gitlink `8369a016f` held; identity Scott Lowry <Scott@ScottLowry.net>.*
