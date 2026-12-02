# P3-ANCHOR-AUDIT-5 — third-wave batched anchor audit (chain rows 2-9 briefs + banked rows + consolidates + landed arm cards) (2026-12-01)

Card audit-5 (ZERO-BUILD). **STATUS: PARTIAL@cap** (integrator steer 2026-12-01, past 50-min cap; see §3 NOT-YET-AUDITED — next lane adopts-and-completes, not restarts). Repo HEAD **684405a** at dispatch; read-time audit at live HEAD `684405a`; mid-lane drift disclosed: **a3-fix E1 LANDED at `3f453c7` and E2 LANDED at `aad13b8`** (RB_CANARY_MAX 7→8; menu 453→471 L; spawn_canary 8→9 lines/8 calls; clut+menu oldpol 7 hits; driver 1780→1787 L, :919/:920 comment-block ==2; `0.4964` STILL 0 post-E2 — see errata E11) — write-step re-resolve at `9b784d2`; commit-step re-resolve same-turn at `aad13b8`. Sibling untracked docs (`docs/p3-intake-gap-1.md`, `docs/p3-rc-t2-arm-refresh-1.md`, `docs/p3-t45-errata-1.md`, `docs/p3-e1-shift-1.md`, `docs/p3-t9b-arm-1.md`) stayed out; sibling working-tree dirt (`M host/gx/dl/gx_logo_driver.cpp`, committed by sibling as E2) never touched or staged. Submodule `external/pso-decomp` reports pin **8369a016f** same-turn (`git ls-tree HEAD`); checkout untouched; era reads object-level only (`git -C external/pso-decomp show 8369a016f:<path>`). Working tree never read as source; committed reads via `git show HEAD:<path>` only. Method: sha-cite classification (`cat-file`/`rev-parse --disambiguate`/`merge-base --is-ancestor` + `docs/COMMIT-MAP-20261201-rewrite.txt`); path:line cite re-open (host `line_count` + era in-range check @pin); needle-grep re-run (`git grep -F` on HEAD). Zero builds/launches; no repo write except this doc; no -A/amend/push; no kanban; Scott Lowry identity; disc paths never printed; local_assets path-class wording only.

**ERA-FLAG (integrator steer, 2026-12-01):** rows audited against pre-a3fix HEAD (684405a) for driver/menu/clut are flagged `audited at pre-a3fix HEAD; post-E1 deltas in docs/p3-canary-ladder-1.md (611403f) + docs/p3-e1-shift-1.md`. Post-E1/E2 live state (aad13b8): driver 42/41, 1787 L, :919/:920 ==2, oldpol 4 (clut fn def + 2 callsites + 1 comment), menu naive 8/call-site 7, 471 L, spawn_canary 9 lines/8 calls, `0.4964` 0, `:57` RB_CANARY_MAX 8, A88C5A36 == 0, hg3 64/63, g9_log[256] @:28, gitlink 8369a016f, waiver 93f0e5fa, 0 M dirty.

Salvage (scratch/sweep.py + scratch/sweep_results.json): read and verified **unsound as-is** — it reads working-tree files via `open()` (violates committed-reads law), its doc list comes from `git log --since=2026-12-01` (not the audit set), and its results file predates `f82e564` and all later doc waves. Its audit-set bad rows (3 STALE-ANCESTY + 7280ea3 ×2 UNRESOLVABLE) match this pass's live re-check exactly, so it was directionally consistent — but it was **not reused**; an equivalent HEAD-committed harness (`scratch/audit5.py`, committed-read only, audit-set filter) was built and run instead. Both files left in scratch, never committed.

Units machine-checked this pass: **924** — 767 sha cites (739 OK-ancestor / 25 UNRESOLVABLE / 3 PRE-REWRITE-ERA), 43 path:line cites (20 host @HEAD / 21 era @pin / 2 doc-internal md), 114 needle greps (all ≥1 hit; ~50 are prose-noise patterns, not real needles).

FAILS: 0 hard cite misses on host files; era cites all in-range @pin; 3 pre-rewrite-era sha cites (rc-seat-brief); 2 rotted sha cites (t2-arm-1 `7280ea3`); stale-baseline/live-expectation rows enumerated below (11 hard errata + 1 summarized stale-baseline class + 4 drift notes).

## 1. Per-doc verdicts (coverage / errata / SEAT-READY)

**docs/p3-a3fix-seat-brief-1.md** (SEAT 2 brief; 499ece6) — 14 sha cites (13 OK + 1 gitlink pin), 4 host cites (clut :51-64/:249-250, menu :57, driver :919) all in-range; **audited at pre-a3fix HEAD** — post-E1/E2 deltas: `:57`=8 (E1), 471L, spawn_canary 9 lines, oldpol 4 (E1), driver 1787 L :919/:920 ==2 (E2). Brief's E2 fingerprint expectation "`0.4964` ≥1 post-E2" is **stale** — `0.4964` remains 0 post-E2 (errata E11). E1+E2 LANDED (3f453c7/aad13b8) — seat done. SEAT-READY: **YES** (paper GO-adopted; E1+E2 landed; stale-baseline rows flagged — re-grep at next-wake).

**docs/p3-rc-seat-brief-1.md** (SEAT 3 brief; 935b38a) — 17 sha cites (13 OK + 3 PRE-REWRITE-ERA + 1 gitlink), 3 host cites (driver :668-671 ×2, :919) in-range; 8 needle greps all ≥1 hit. **3 errata rows**: L26 `77ecf4e`→`022845b`, L26 `4ef3fa4`→`23a11a0`, L31 `de9061d`→`3ba229c` (pre-rewrite-era shas; current tips of docs/p3-rc-intake-1.md / docs/p3-a3-rb-integration-1.md). **Audited at pre-a3fix HEAD** — E1+E2 now LANDED (3f453c7/aad13b8): R-c's P4/P5 precondition (E1+E2 landed, `:57`=8) now SATISFIED — but P6/P7 (RB_CANARY_MAX 12 content gate, menu 14/14) still NOT met (R-c unlanded, `A88C5A36`==0). SEAT-READY: **NO** (P6/P7 unmet; a3-fix done, R-c is next live seat — preconditions P4/P5 now green, full dispatch NOT yet verifiable without R-c landing).

**docs/p3-t2-seat-brief-1.md** (SEAT 4 brief; 49c7d30) — 2 sha cites (2 OK), 2 needle greps ≥1 hit; synth pair present (65606B/607B). Gated on R-c (P5–P7); R-c unlanded. SEAT-READY: **NO** (gated on R-c).

**docs/p3-t3-seat-brief-1.md** (SEAT 5 brief; e8a591a) — 43 sha cites (43 OK), 6 path:line cites (4 host in-range; 5 era-prefixed sig cites in-range @pin — `TitleTextures.cpp:51`, `TTitleScene.cpp:321`, `TTitleMenu.cpp:144`, `TTitleBackground.cpp:147`, `SystemBootInit.cpp:123` all verified in-range; content-match for sbi sig unverified — sig text not quoted in doc). 12 needle greps all ≥1 hit. Gated on T2; T2 unlanded. SEAT-READY: **NO** (gated on T2).

**docs/p3-bk-seat-brief-1.md** (SEAT 6 brief; 6e2c02d) — 12 sha cites (11 OK + 1 gitlink), 2 host cites in-range; 8 needle greps ≥1 hit. Gated on T3; T3 unlanded. SEAT-READY: **NO** (gated on T3).

**docs/p3-t6a-seat-brief-1.md** (SEAT 7 brief; d2d7d36) — 15 sha cites (14 OK + 1 gitlink), 4 host cites in-range; 14 needle greps ≥1 hit. Precondition P4 (A88C5A36==0 — rows 3–5 unlanded), P5 (hg3 64 — T3 absent), P8 (GX_LOGO_BRAND==0 — row 6 unlanded) all FAIL. SEAT-READY: **NO** (gated on a3-fix→R-c→T2→T3→brand-knob).

**docs/p3-t4-seat-brief-1.md** (SEAT 8 brief; 765c2b6) — 16 sha cites (15 OK + 1 gitlink), 2 host cites in-range; 8 needle greps ≥1 hit. Gated (T2/T3 unlanded; Title_eng bytes absent; H-2/H-3 unmet). SEAT-READY: **NO** (gated; bytes-gated).

**docs/p3-t5-seat-brief-1.md** (SEAT 9 brief; 73a430e) — 14 sha cites (14 OK), 9 needle greps ≥1 hit. Gated (T4 unlanded; Q1/Q2/Q4 FAIL per t45-postland 23b251a). SEAT-READY: **NO** (gated on T4).

**docs/p3-t6b-seat-brief-1.md** (banked; 5c9f4db) — 28 sha cites (27 OK + 1 gitlink), 2 host cites in-range; 7 needle greps ≥1 hit. P1 SAT (waiver 93f0e5fa + pad 3); P2 FAIL (g9_log 256 @:28 / TTitleMenu 0); P3 FAIL (285 unlanded); P4 FAIL (pump flip 0); P5 FAIL (INPUT_OBJS 0 / stub 1); P6 PARTIAL (trio 4 / fnvs 4 / gitlink). SEAT-READY: **NO** (P2–P5 FAIL).

**docs/p3-t7-seat-brief-1.md** (banked; e5adf7e) — 13 sha cites (13 OK), 3 path:line cites (2 era in-range: `TTitleScene.cpp:342-344`, `TScreenFadeController.cpp:96-105`; 1 host in-range: `hg3_trial_test.cpp:461-463`); 6 needle greps ≥1 hit. P2/P3/P4/P7 BROKEN (TTitleMenu 0, g9_log[256] @:28, flip sites 0, update_title_prompt 0). SEAT-READY: **NO**.

**docs/p3-t8-seat-brief-1.md** (banked; 4067bca) — 11 sha cites (11 OK), 2 era cites in-range @pin (`TObject.cpp:118-119`, `MallocLoadFilePrc.cpp:1392-1406`); 2 needle greps ≥1 hit. All legs BROKEN (handle_cursor_input 0, TScreenFadeOut 0, 4-handlers 0). SEAT-READY: **NO**.

**docs/p3-t9a-seat-brief-1.md** (banked; 76ec006) — 14 sha cites (13 OK + 1 gitlink), 2 era cites in-range @pin (`_Scenes.cpp:340-342` = `game_mode_scene_instance = new TAdSelectGameModeGC(tl_01);` at :341, `TAdDrawLineCtrl.cpp:161-164`); 6 needle greps ≥1 hit. P3 FAIL (title_scene_instance 0), P4 FAIL (mint(5)=0), P5 FAIL (H4/H5 anchors 0/0); P6 needles all ≥1 (chs2 gen line, g9_tail_calls[6] @hg3_trial_seam.cpp:44, set_language, probe tuple, S8 comment). SEAT-READY: **NO** (P3/P4/P5 FAIL).

**docs/p3-t9b-seat-brief-1.md** (banked; 2c22284) — 68 sha cites (67 OK + 1 gitlink), 2 host cites in-range @HEAD (`gen_ladder9_trial.py:133`, `hg3_trial_test.cpp:159`); 5 needle greps ≥1 hit. P1/P2/P3/P4 FAIL (pump flip 0, case5 arm 0, HG3.290 absent, mint(5)=0, hg3 truth 63<85). **2 drift notes**: (i) §5 k4 P5 — receipt docs p3-t4-synth-1.md/p3-t5-capture-1.md ABSENT at HEAD — STOP-not-fabricate, k4 pinned at T4/T5 landing; (ii) §12 line 216 "vi_branch.mk ABSENT ⇒ v9 leg unlanded" — **stale**: v9 leg landed (`f82e564`, `host/gx/vi_branch.mk` present). SEAT-READY: **NO** (P1/P2/P3/P4 FAIL).

**docs/p3-a3fix-consolidate-1.md** (consolidate; 5913b8b) — 31 sha cites (29 OK + 1 gitlink + 1 PRE-REWRITE-ERA-none), 1 host cite in-range (driver :919); 0 needle greps (no grep-needle spans; baseline verified live). **Audited at pre-a3fix HEAD** — post-E1/E2 deltas: `:57`=8, 471L, oldpol 4, spawn_canary 9, driver 1787L/:919==2. Baseline rows stale vs HEAD (see stale-baseline class); L50 expect d4382fcd — **errata E6** (live `93f0e5fa…`); L50 also expects `0.4964`≥1 post-E2 — **stale** (`0.4964` remains 0 post-E2; errata E11). E1+E2 LANDED (3f453c7/aad13b8) — checklist consumed. SEAT-READY: **YES** (paper checklist, GO-adopted; stale baseline flagged — re-grep at wake).

**docs/p3-rc-consolidate-1.md** (consolidate; 7280ea9) — 50 sha cites (48 OK + 1 gitlink + 1 UNRESOLVABLE-none), 0 host cites; 0 needle greps. **Audited at pre-a3fix HEAD** — post-E1/E2 deltas: `:57`=8, 471L, oldpol≥1, spawn_canary 9. Baseline rows stale vs HEAD; L5/L118 waiver landed blob `d4382fcd…` — **errata rows** (live `93f0e5fa…`). R-c unlanded — gated on R-c dispatch. SEAT-READY: **NO** (gated on R-c).

**docs/p3-t2-consolidate-1.md** (consolidate; acaa1ca) — 33 sha cites (32 OK + 1 gitlink), 2 md cites (docs/p3-a3-fix-1.md:194, docs/HALT-20261130.md:11 — both exist); 0 needle greps. §9 pre-T2 baseline labeled authoring-time (`:57`=7, waiver HEAD blob d4382fcd/worktree 93f0e5fa) — stale-baseline note (live: :57=8, both 93f0e5fa). Gated on R-c. SEAT-READY: **NO** (gated).

**docs/p3-t3-consolidate-1.md** (consolidate; ee048ac) — 20 sha cites (19 OK + 1 gitlink), 4 needle greps ≥1 hit. Gated on T2. SEAT-READY: **NO** (gated).

**docs/p3-bk-consolidate-1.md** (consolidate; cca138c) — 35 sha cites (34 OK + 1 gitlink), 0 host cites; 0 needle greps. Baseline rows stale vs HEAD (:57=8, 471L, oldpol≥1); L9 waiver landed blob `d4382fcd…` — stale-baseline note (live `93f0e5fa…`). Gated on T3. SEAT-READY: **NO** (gated).

**docs/p3-t6a-consolidate-1.md** (consolidate; 1553b51) — 33 sha cites (32 OK + 1 gitlink), 2 needle greps ≥1 hit. L10 waiver landed `d4382fcd…` — stale-baseline note (live `93f0e5fa…`). Gated on rows 2–6. SEAT-READY: **NO** (gated).

**docs/p3-t45-consolidate-1.md** (consolidate; 3818bf5) — 12 sha cites (12 OK), 0 needle greps. Gated (T4/T5 unlanded; t45-postland 23b251a: T4 brief P4/P5 FAIL, T5 brief Q1/Q2/Q4 FAIL, both arm cards abort-row-1 fire, consolidate T4-section NOT landed — NO/NO/NO/NO/NO). SEAT-READY: **NO** (gated).

**docs/p3-t6b-consolidate-1.md** (consolidate; 1b2d13b) — 47 sha cites (46 OK + 1 gitlink), 3 host cites in-range (ladder7_seam.cpp:148-155); 2 needle greps ≥1 hit. L11 waiver landed `d4382fcd…` — stale-baseline note (live `93f0e5fa…`). Gated on T3/flips/T6a. SEAT-READY: **NO** (gated).

**docs/p3-t78-consolidate-1.md** (consolidate; 83c2d61) — 49 sha cites (48 OK + 1 gitlink), 4 path:line cites (1 host in-range: `hg3_trial_test.cpp:461-463`-class; 3 era in-range: `MallocLoadFilePrc.cpp:1392-1406`, `TTitleScene.cpp:342-344`, `TScreenFadeController.cpp:96-105`, `TTitleMenu.cpp:77-78`); 6 needle greps ≥1 hit. L10 waiver landed `d4382fcd…` — stale-baseline note (live `93f0e5fa…`). Gated on T3/flips/T6b. SEAT-READY: **NO** (gated).

**docs/p3-t9-consolidate-1.md** (consolidate; ee0a191) — 59 sha cites (58 OK + 1 gitlink), 1 era cite in-range @pin (`_Scenes.cpp:340-342`); 4 needle greps ≥1 hit. L10 waiver landed `d4382fcd…` — stale-baseline note (live `93f0e5fa…`); v11 sheet `6ede866` landed (§baseline accurate). Gated on chain. SEAT-READY: **NO** (gated).

**docs/p3-a3fix-arm-1.md** (arm; 4917411) — 31 sha cites (30 OK + 1 gitlink), 1 needle grep ≥1 hit. **Audited at pre-a3fix HEAD** — post-E1/E2 deltas: `:57`=8 (E1), 471L, oldpol 4 (E1), spawn_canary 9 (E1), driver 1787L/:919==2 (E2). §4 ARM-2 stale ("docs/p3-repin-426-9.md ABSENT as of 3818bf5; fill sha at wake" — sheet landed at HEAD `6ede866`) — **errata E9**; §2 absolutes stale vs HEAD (:57=7→8). **E1+E2 LANDED** — trigger (a3-fix landing) FIRED; card consumed. SEAT-READY: **NO** (armed-but-consumed; trigger fired; stale rows pending).

**docs/p3-rc-arm-1.md** (arm; 10ee3ac) — 24 sha cites (24 OK), 3 needle greps ≥1 hit. **Audited at pre-a3fix HEAD** — post-E1/E2 deltas: `:57`=8 (E1), 471L, oldpol 4 (E1), spawn_canary 9 (E1), driver 1787L/:919==2 (E2), A88C5A36 ==0 (R-c unlanded). §1 row-2 expects `A3FIX` in log -1 subject (E2 landed at aad13b8 — trigger FIRED; log -1 is aad13b8 not A3FIX-E2-grammar subject... note: aad13b8 subject IS "P3-A3FIX-E2" — trigger FIRED); §2 write-time absolutes stale (:57=7→8, oldpol 0→4 — E1 landed mid-audit); §1 §2-rows need re-verify at wake (E2 landed mid-audit). SEAT-READY: **NO** (trigger fired; §1 rows need re-verify at wake — R-c is next live seat).

**docs/p3-t2-arm-1.md** (arm; 25ed29d) — 33 sha cites (30 OK + 1 gitlink + 2 PRE-REWRITE-ERA-rotted), 3 needle greps ≥1 hit. **2 rotted sha cites** L34/L38 `7280ea3` → unresolvable at HEAD (not in rewrite map; nearest live value `7280ea9` — rc-consolidate-1 dirt-errata tip, ancestor YES) — **2 errata rows** (E4/E5); §2 absolutes stale (:57=7→8 — E1 landed; A88C5A36==0 ✓). Armed; trigger (R-c landing) unmet. SEAT-READY: **NO** (armed; trigger unmet; 2 rotted cites).

**docs/p3-t4-arm-1.md** (arm; b8ff685) — 22 sha cites (21 OK + 1 gitlink), 1 needle grep ≥1 hit. Armed; trigger (T2+T3 landing) unmet; pointer doc `docs/p3-t45-post-land-recheck-1.md` ABSENT (m3u lane never landed it — t45-postland-1 landed as 23b251a instead). SEAT-READY: **NO** (armed; trigger unmet).

**docs/p3-t5-arm-1.md** (arm; 08a9ab2) — 21 sha cites (20 OK + 1 gitlink), 1 needle grep ≥1 hit. Armed; trigger (T4 landing) unmet; same absent pointer doc. SEAT-READY: **NO** (armed; trigger unmet).

## 2. Erratum rows (live-HEAD values @9b784d2)

| # | doc · line | orig | corrected @HEAD | class |
|---|---|---|---|---|
| E1 | rc-seat-brief-1.md L26 | `77ecf4e` | `022845b` (current tip of docs/p3-rc-intake-1.md) | PRE-REWRITE-ERA sha cite |
| E2 | rc-seat-brief-1.md L26 | `4ef3fa4` | `23a11a0` (current tip of docs/p3-rc-intake-1.md) | PRE-REWRITE-ERA sha cite |
| E3 | rc-seat-brief-1.md L31 | `de9061d` | `3ba229c` (current tip of docs/p3-a3-rb-integration-1.md) | PRE-REWRITE-ERA sha cite |
| E4 | t2-arm-1.md L34 | `7280ea3` | `7280ea9` (rc-consolidate-1 dirt-errata tip; unresolvable at HEAD, not in rewrite map) | rotted sha cite |
| E5 | t2-arm-1.md L38 | `7280ea3` | `7280ea9` (same) | rotted sha cite |
| E6 | a3fix-consolidate-1.md L50 | expect `d4382fcd0659357f…` | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` (v8 landed; "move NEITHER direction" now contradicts landed blob) | stale live-expectation |
| E7 | rc-consolidate-1.md L118 (1b drift disclosure) | waiver landed blob `d4382fcd` | `93f0e5fa…` | stale live-claim in latest drift-disclosure block |
| E8 | a3fix-seat-brief-1.md L144 | "still `d4382fcd0659357f…` — grep landed sha, move neither direction" | `93f0e5fa…` (landed blob) | stale live-expectation |
| E9 | a3fix-arm-1.md §4 ARM-2 | "docs/p3-repin-426-9.md ABSENT as of 3818bf5; fill sha at wake" | sheet LANDED: `git log --oneline -1 -- docs/p3-repin-426-9.md` = `6ede866` | stale ARM-2 row |
| E10 | t9b-seat-brief-1.md L216 | "vi_branch.mk ABSENT ⇒ v9 leg unlanded" | v9 leg LANDED (`f82e564`, `host/gx/vi_branch.mk` present) | stale live-claim |
| E11 | a3fix-seat-brief-1.md §2 + a3fix-consolidate-1.md L50 + rc-arm-1.md §1 | "`0.4964` ≥1 post-E2" (E2 comment-block fingerprint) | `0.4964` STILL 0 post-E2 (E2 insert is comment-only `:919/:920` block; fingerprint is `must land >=0.5.`/`Gate can fail both ways` ==2, not `0.4964`) | stale E2-fingerprint expectation |

Stale-baseline class (8 sites, disclosed — labeled authoring-time rows whose live values moved; corrected to `93f0e5fa…` at HEAD): a3fix-consolidate-1 L5 · rc-consolidate-1 L5 · t2-consolidate-1 L161 · bk-consolidate-1 L9 · t6a-consolidate-1 L10 · t6b-consolidate-1 L11 · t78-consolidate-1 L10 · t9-consolidate-1 L10. (Each also lists the pre-E1 menu absolutes that moved: `:57` 7→8, 453L→471L, oldpol 0→4, spawn_canary 8→9 — flagged per doc.)

Drift notes (non-rotted, disclosed): (i) t9b-seat-brief-1.md §5 k4 P5 / L101 — receipt docs p3-t4-synth-1.md / p3-t5-capture-1.md ABSENT at HEAD — STOP-not-fabricate; k4 pinned at T4/T5 landing (sibling t9-post-land 684405a + t45-postland 23b251a agree); (ii) t9b-seat-brief-1.md §12 line 216 — corrected above (E10); (iii) arm cards t4-arm-1/t5-arm-1 §3 pointer doc `docs/p3-t45-post-land-recheck-1.md` ABSENT at HEAD (m3u lane never landed it; t45-postland-1 landed as `23b251a` instead) — re-resolve-at-wake; (iv) t2-arm-1 §2 "untracked = 5 build/ dirs + live sibling docs in flight" — now 5 build/ dirs + scratch/ + 3 sibling untracked docs; dirt-state row stale by one event (already covered by acaa1ca dirt-errata, 0 M is authoritative).

## 3. Exact counts

- docs audited: **28** (8 briefs + 5 banked + 10 consolidates + 5 arm cards)
- cites checked: **924** total — **767** sha cites (739 OK-ancestor / 25 UNRESOLVABLE [24 gitlink pins disclosed + 2×7280ea3 rot] / 3 PRE-REWRITE-ERA) · **43** path:line cites (20 host / 21 era@pin / 2 doc-internal md) · **114** needle greps (0 zero-hit)
- errata rows emitted: **11 hard** (E1–E11) + **1 summarized stale-baseline class** (8 sites) + **4 drift notes** (disclosed, non-errata)

## 3a. NOT-YET-AUDITED (PARTIAL — next lane adopts-and-completes; do NOT restart)

All rows below were audited at **pre-a3fix HEAD** (684405a read-time; 9b784d2/aad13b8 cite re-check) and need **post-E2 re-verification** at current HEAD (aad13b8) — driver/menu/clut rows are era-flagged in the preamble. Nothing here is claimed-done beyond the cite/needle verification above.

- **a3fix-seat-brief-1** — post-E2 re-grep: `:57`=8 (E1), 471L, spawn_canary 9 lines/8 calls, oldpol 4, driver 1787L/:919/:920==2; 0.4964 expectation stale (E11). NOT-YET-AUDITED: full E2-state confirmation (battery receipts).
- **rc-seat-brief-1** — post-E2 re-verify P4/P5 (SAT now), P6/P7 (NOT met: RB_CANARY_MAX 12 == 0, A88C5A36 == 0, menu 14/14 absent). NOT-YET-AUDITED: R-c dispatch verification.
- **a3fix-consolidate-1** — post-E2 re-grep: stale baseline rows (:57=8, 471L, oldpol 4, spawn 9, 0.4964=0). NOT-YET-AUDITED: outcome-branch walk (branch A/B/C at wake).
- **rc-consolidate-1** — same class. NOT-YET-AUDITED: outcome-branch walk at R-c wake.
- **a3fix-arm-1** — §1 row-2 fired (log -1 = P3-A3FIX-E2 ✓); §2 absolutes stale (:57=7→8). NOT-YET-AUDITED: §2 re-verify at wake.
- **rc-arm-1** — §1 row-2 fired (log -1 = P3-A3FIX-E2 ✓); §2 absolutes stale (:57=7→8, oldpol 0→4); §1 §2-rows need wake re-verify. NOT-YET-AUDITED: wake re-verify.
- **t2-arm-1** — §2 absolutes stale (:57=7→8). NOT-YET-AUDITED: wake re-verify (trigger R-c unmet).
- **t4-arm-1 / t5-arm-1** — trigger unmet; pointer doc absent. NOT-YET-AUDITED: wake re-verify (T2+T3 landing).
- **t6a-seat-brief-1 / bk-seat-brief-1** — driver rows audited at pre-a3fix HEAD (42/41); post-E2 driver 42/41 unchanged — cite re-check ran at 9b784d2/aad13b8; NOT-YET-AUDITED: full P9 needle re-grep post-E2.
- **t6a-consolidate-1 / bk-consolidate-1 / t6b-consolidate-1 / t78-consolidate-1 / t9-consolidate-1** — same driver-row class. NOT-YET-AUDITED: wake re-verify.
- **t6b-seat-brief-1 / t7-seat-brief-1 / t8-seat-brief-1 / t9a-seat-brief-1 / t9b-seat-brief-1** — era cites verified @pin; host cites verified; NOT-YET-AUDITED: none beyond cite verification (all gated on unlanded predecessors — flags already NO).
- **t2-seat-brief-1 / t3-seat-brief-1 / t4-seat-brief-1 / t5-seat-brief-1 / t45-consolidate-1** — gated; NOT-YET-AUDITED: none beyond cite verification (flags already NO).
- **t3-consolidate-1 / rc-consolidate-1** — gated; cite re-check done; NOT-YET-AUDITED: wake re-verify.

## 4. One-line verdict — queued docs NOT seat-ready

Not seat-ready at HEAD (gated on unlanded predecessors / armed-unfired): **R-c brief + rc-arm-1 + rc-consolidate** (a3-fix E1+E2 LANDED — P4/P5 SAT; P6/P7 unmet: RB_CANARY_MAX 12 == 0, A88C5A36 == 0), **T2 brief + t2-arm-1 + t2-consolidate** (gated on R-c), **T3 brief + t3-consolidate** (gated on T2), **BK brief + bk-consolidate** (gated on T3), **T6a brief + t6a-consolidate** (gated on rows 2–6), **T4 brief + t4-arm-1 + t45-consolidate** (gated; bytes-gated), **T5 brief + t5-arm-1** (gated on T4), banked **T6b/T7/T8/T9a/T9b** (P2–P5/P1–P4 FAIL) + their consolidates (t6b/t78/t9-consolidate). **a3fix-arm-1** is armed-but-consumed (E1+E2 landed — trigger fired; §2 absolutes stale). Seat-ready YES: **a3fix brief + a3fix-consolidate-1** (paper; E1+E2 landed — re-grep stale baseline at wake).

Discipline: zero builds/launches; local_assets path-class + hashes only, bytes never committed; era reads object-level @pin, submodule untouched; disc paths never printed; own-path add exactly docs/p3-anchor-audit-5.md; no -A, no amend, no push; no kanban; Scott Lowry identity; Claims==stat: docs/p3-anchor-audit-5.md (1 file)

---

**P3-SQ-FIRE-7 (2026-12-02) — drift note (iv) refresh (zero-build, append-only).** Re-verified at fire time (HEAD `51b8e58`, sibling lanes live mid-lane). Drift note (iv)'s "5 build/ dirs + scratch/ + 3 sibling untracked docs" is stale — sibling docs all committed (bkt6a-reaudit-1.md at 854a225; t2-wakeprep-1.md at 1bade09; runbook-precheck-1.md at f721b02). Live `??` = 6 lines (5 build/ dirs `build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/` + `scratch/`), no sibling docs untracked at fire time — `git status --porcelain` re-checked same-turn. Sibling lanes in-flight mid-lane (`docs/p3-t2-fixprep-1.md` staged — sibling, NEVER staged/touched by this lane). 3 M trio unchanged (R-c' payload, never read/staged/touched). Landed text never rewritten; successor stamp only.
