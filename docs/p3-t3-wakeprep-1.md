# P3-T3-WAKEPREP-1 — T3 wake-fire prep (ZERO-BUILD; bake the next seat's dispatch so [WAKE-T2-LANDED] is pure typing)

**Write-step HEAD:** `eecbe33` (re-resolved same-turn at write; commit-step re-resolved same-turn at commit). Branch `main`. **Commit-step drift disclosed same-turn:** sibling lane `6be7983` (P3-432-DELTA-1) landed between write and commit — docs-only sibling commits (7 files, +444, 0 host/ delta, 0 gitlink change), every host-side re-verification in §1 STANDS verbatim at commit-step HEAD (re-checked: RB_CANARY_MAX 12 / CHECK 9 / spawn 13/12 / A88C5A36 2 / driver 616 / hg3 64/63 / g9_log 256 / tts 0 / g9_t2_ 0 / title_scene_instance 0 refs / PRE-TYPED 1 / T-d needle 1 / waiver 93f0e5fa / gitlink 8369a016f / 0 M). ZERO-BUILD — no make/ninja/run.sh/preview/binary, no `build/` writes; committed reads only (`git show HEAD:` / `git ls-tree` / `git status --porcelain`); working tree NEVER read as source; sibling-owned trio files NEVER read/staged/touched (at intake: 0 M live; untracked shape = 5 build/ dirs + scratch/); submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched; in-flight sibling docs untouched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class names only; Scott Lowry identity (Scott Lowry <Scott@ScottLowry.net>).

**Scope:** take the T3 arm card (`docs/p3-t3-arm-1.md`, c84a08b) + the T3 sliceprediff (`docs/p3-t3-sliceprediff-1.md`, 0ebe301) and bake the post-RC-RESEAT-2 meter values (HEAD `b21b669`) into a paste-ready T3 dispatch GOAL paragraph + VERIFY-NOW block + conditional rows + abort rows + minute-gates, so the [WAKE-T2-LANDED] wake is pure typing. T2 is the trigger and is NOT landed at write-step HEAD — T3 stays PARKED. Format precedent: `docs/p3-t2-wakeprep-1.md` (1bade09).

**Base authority:** `docs/p3-t3-arm-1.md` (full) · `docs/p3-t3-sliceprediff-1.md` (verdict T3-ARM-CURRENT; 3 dead-needle retypes E1/E3/E4 verbatim; 8 queued seat-time stamps in §7; EV-4 def-drop row) · `docs/p3-meter-ledger-1.md` ERRATA-7 T3 rows (hg3 **68 label / 67 truth** post-T3; g9_log **256→512**; TD-FOLD-2 anchor `:441`, needle==1 @`:443`, seat verify = `grep -c 'PRE-TYPED'` == 1) · `docs/p3-t2-wakeprep-1.md` (format precedent) · `docs/p3-t3-seat-brief-1.md` (e8a591a — the seat brief; authority) · `docs/p3-t3-consolidate-1.md` (ee048ac — landing checklist).

**Pin-bump interlock (#432) — LIVE at commit-step HEAD `6be7983`:** `docs/p3-432-delta-1.md` LANDED (P3-432-DELTA-1, subject `^P3-432-DELTA` == 1) — #432 merge delta truth vs held pin `8369a016f` (squash-merge `cd35f36fff`, 73 files/+2107/-2433; anchor-home TObject.cpp sig anchors moved -40 lines; render_util.cpp set_cull_none :38→:103; 8/8 re-pin recipe items CONFIRMED vs merged reality). **Do NOT bump the pin at seat.** The delta doc's recommendation: **bump-with-433-wait — do NOT bump now**; do NOT bump to `cd35f36fff` as a fixed target; #433 is OPEN/CONFLICTING vs new tip; the SOP law is a **single bump at seat-clear straight to then-current tip** (never concurrent with the seat lane); gate = v7/v8 seat batch green at 8369a016f + R-c' reseat lands (trio committed) + both PRs terminal state. Any gitlink move at wake/seat = STOP-census, escalate. The t3 sliceprediff sheet-shift table (2 literal needles DEAD at tip: `0x1E3→483`, `0x4B0→1200`; splits.txt:8031→8018; +1-line shifts) arms the post-bump errata wave — do NOT apply at seat; re-anchor at seat per the sliceprediff's pin-bound state.

---

## §1 — Re-verification of every baked value at HEAD `eecbe33` (post-RC-RESEAT-2 truth, committed reads)

| # | baked value | live @`eecbe33` | verdict |
|---|---|---|---|
| 1 | menu preview **19/19** (`== gx_menu R-a+R-b+R-c: 19/19 PASS ==`, CA-11 forked child rc=9, 0 MISMATCH, 24/24 exact readback, vtxdesc_cmds=3 dl_calls=3 verts=100 tris=50 verify_failures=0) | landing msg `b21b669` (P3-RC-RESEAT-2) — commit-time receipt, **RECEIPT-VERIFIED, not re-derivable zero-build** (no host-side grep settles it; settle with wake's run.sh receipt) | **TRUTH (receipt)** |
| 2 | RB_CANARY_MAX **12 @`:57`** | `#define RB_CANARY_MAX 12` — live committed | **PASS** (task truth) |
| 3 | CHECK file-grep **9** (`grep -c 'CHECK('` on gx_menu_driver.cpp) | 9 — live committed | **PASS** |
| 4 | spawn_canary **13 lines / 12 calls** (ids 1–12; ids 9–12 = CA-R1..4) | 13 lines (`grep -c 'spawn_canary('`) / 12 calls (`grep -oE 'spawn_canary\([0-9]' \| wc -l`) — live committed | **PASS** |
| 5 | A88C5A36FCE92E31 **≥1** (chrome-page CHECK) | 2 — live committed | **PASS** |
| 6 | driver (gx_menu_driver.cpp) **616 lines** committed | `wc -l` = 616 — live committed (T2 wakeprep §7 said 615; +1 = the CA-11 hunk inside b21b669) | **PASS** |
| 7 | driver (gx_logo_driver.cpp) **42 naive / 41 call-site UNMOVED** | 42 / 41 — live committed | **PASS** (Δ0) |
| 8 | hg3 `hg3_trial_test.cpp` **64 label / 63 truth** | 64 label / 63 truth (`#define` at `:28`) — live committed | **PASS** (Δ0; T2 adds ZERO CHECKs) |
| 9 | g9_log cap **256** (`g9_log[256]` @`:28`, guard `if (g9_log_n < 256)` @`:29`) | 1 / 1 — live committed; `g9_log[512]` == 0 | **PASS** (T3-unlanded marker) |
| 10 | waiver `93f0e5fa` (`cut -c1-8`) | 93f0e5fa — live committed | **PASS** |
| 11 | gitlink `8369a016f…` (`160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975`) | live committed | **PASS** |
| 12 | hg3 T-d PRE-TYPED marker | `grep -c 'PRE-TYPED'` == 1 — live committed | **PASS** |
| 13 | T-d needle `    timeset.restart_main_phase();` | count==1 @`:443` — live committed | **PASS** |
| 14 | T2 intake rows (tts == 0 / g9_t2_ == 0 / title_scene_instance refs == 0 / anchored `^P3-T2-SEAT` == 0) | 0 / 0 / 0 / 0 — live committed | **PASS — T2 UNLANDED (trigger unmet; T3 PARKED)** |
| 15 | 0 M / untracked shape | 0 M live; untracked = 5 build/ dirs (`build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/`) + `scratch/` — shape only | **PASS** (no sibling docs untracked) |
| 16 | T3 host-needle inventory (15 rows) | all count==1 @`eecbe33`: gen `chs2` @`:61` · S8 comment @`:122` · prelude H4 `:99`/`:100` · H5 extern `:167` · run_prelude H3 `:196` · E5(b) `:266` · seam EV-5 anchor `:44` · H8 `:182` · H10 `:185` · H9 anchor `:186` · T-a `:220` · T-b `:416` · T-c `:437` · mk `:588` | **PASS** (re-verified same-turn, needle-not-line) |

**Per-row totals:** PASS 16 / 0 EXPECTED-AT-LANDING (nothing is EXPECTED-AT-LANDING at the wake — the wake is exactly where T2 lands; rows 1–5 + 16 re-verify at the wake).

---

## §2 — T3 dispatch GOAL paragraph (paste-ready — dispatches T3; brief = authority; cite, never duplicate hunks)

> Execute docs/p3-t3-seat-brief-1.md (e8a591a) VERBATIM at landing HEAD — brief = authority; re-resolve the brief sha at wake (`git log --oneline -1 -- docs/p3-t3-seat-brief-1.md`); SEAT 5 T3 FULL, 1 event / cap 2, HARD CAP 50 min seat wall-clock, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t3-consolidate-1.md (ee048ac — re-resolve at wake: `git log --oneline -1 -- docs/p3-t3-consolidate-1.md`); T-d ONE-command seat verify (`git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED'` == 1 — single HG3.282 golden+canary block, 4 CHECKs = T3's entire +4, 64/63→68/67 label/truth, anchor after 281f close :441, needle == 1 @:443 — supersedes ca63288 stale "T-d stays v7b-green-gated" grammar); regen GUARD-miss = STOP (E6 table sole regen authority — never retype blind from era-peek; any slice_fn/must_contain/emit_data GUARD sys.exit = STOP with datum, never edit guards); g9_log cap 256→512 flip — ATOMIC across seam :28/:29 + prelude :173 + test :35 shm struct + :54 memcpy (+ :128 mmap scales with :35); EV-4 first-lander drop (T3 drops its own `title_scene_instance` def row — T2 owns the def; t23 §3; double-def = link error); EV-5 stack below T2's `g9_t2_` counters (seam :44 anchor — needle count==1 governs, only insert position shifts); EV-2 body-rewrite class: retype any keep()/slice line that fails vs post-T2 HEAD after diffing against `git show 8369a016f:<path>` — never edit guards (T2 stop-5 grammar); EV-3 stop-(d) branch: ttex needle dead at pin (TUnk_804EE470 renamed → TTitleLogo family) — retype-to-successor per presheet E7 (adopted, not re-decidable): sig `TTitleLogo::TTitleLogo(TObject *parent) : TObject(parent) {` (count==1 @`TitleTextures.cpp:51`) + must_contain `owner = parent;` (count==1 @`:52`); all other T3 needles are line-independent; **needle list with retyped successors baked** — E2 ttex keep row (presheet §7, verbatim): `keep("TTitleLogo ctor  [S16 VERBATIM TitleTextures.cpp:51-53 @8369a016f — successor of PIN-ONLY TUnk_804EE470]", *slice_fn("ttex", "TTitleLogo::TTitleLogo(TObject *parent) : TObject(parent) {", ["owner = parent;"]), "ttex")` · E3 tts must_contain slot `new TTitleLogo(tl_clipout);` (was `new TUnk_804EE470(tl_clipout);`; count==1 @`:340`) · E4 tts must_contain slot `new TScreenFadeIn(tl_fade, destroy_download_server);` (was `new TScreenFadeIn(tl_fade, TLobby::destroy_download_server);`; count==1 @`:365`); landing hg3 68 label / 67 truth; own-path list exactly: host/bringup/gen_ladder9_trial.py · host/bringup/include/ladder7_run_prelude.h · host/bringup/include/ladder9_trial_prelude.h · host/bringup/ladder7_seam.cpp · host/bringup/hg3_trial_seam.cpp · host/bringup/hg3_trial_test.cpp · docs/p3-t3-seat-1.md (seat writes; states grep figures per intake-greps-govern). Owning sheets by path: docs/p3-t3-seat-brief-1.md (brief — authority) · docs/p3-t3-consolidate-1.md (landing checklist) · docs/p3-td-presheet-1.md (T-d PRE-TYPED block, b6bc58c + c1cfd28) · docs/p3-landplan-1.md §1.1/§1.2 (queue order + EV-2..EV-5) · docs/p3-t3-hunkretype-1.md (re-typed old-sides — apply, never re-derive) · docs/p3-t3-linkguard-1.md (link-surface pre-census + FLAG-1..6 — apply, never re-derive).

**Pre-typed correction rows (linkguard c754f02 — cite-only, never re-typed here):** FLAG-1 (carrier `pad_28`/`pad_30` — era TTitleScene.h uses `pad_28`/`pad_30`, not `m_28`/`m_30`; typed carrier + 282a/282c witnesses follow the era tip) · FLAG-2 (g9_log flip atomicity — seam/prelude/test, above) · FLAG-3 (NJS_ARGB field order — dump era struct before typing the carrier; do NOT type blind) · FLAG-4 (ScreenProjection field names — dump `gjSystem.h` before typing the carrier) · FLAG-5 (M9_SRC dependency gap — extend bringup.mk M9_SRC/glue-rule deps with the six new era files before seating) · FLAG-6 (t3-hunkretype IN-FLIGHT risk — hunkretype IS LANDED at `2ca99f7`; apply its re-typed old-sides, never re-derive).

**Seat-time rows the seat owns (never fired at wake; flagged so the wake does not re-type):** FLAG-1 at seat (carrier + 282a/282c witnesses → `pad_28`/`pad_30`, era tip) · FLAG-2 at seat (flip g9_log 256→512 atomically: seam :28/:29 + prelude :173 + test :35/:54 + :128) · FLAG-5 at seat (extend bringup.mk M9_SRC/glue-rule deps with the six new era files: tts/tbg/tmenu/ttex/sbi/mply — make will not re-run the gen when those era files change) · FLAG-3/FLAG-4 at seat (dump NJS_ARGB / ScreenProjection era shapes before typing carriers — UNVERIFIED, seat duty).

**EV-4 def-row drop (dedup):** T3 drops its own `title_scene_instance` emit_data row — T2 owns the def (landplan EV-4 + filemap + T2 brief §9.2 + t23 §3). T3 keeps `int lobby_game_mode_state;` (exact-line count==1 @`:209`) and `s32 multi_chr_select_slot_chosen;` (exact-line count==1 @`frontend/TAdMultiPlyChrSelectGC.cpp:110`). Exact post-drop keep row:
```python
keep("title data: lobby_game_mode_state  [S16 era def]",
     *emit_data("tts", ["int lobby_game_mode_state;"]), "tts")
```

**EV-5 stack note:** T3's H7/H9/H10 block stacks BELOW T2's `g9_t2_*` counters (seam `int g9_tail_calls[6];` anchor :44, count==1) — only insert position shifts; text needle count==1 governs.

**Post-R-c' meter truth baked (NOT EXPECTED — verified live at `eecbe33`):** menu 19/19 · RB_CANARY_MAX 12 @`:57` · CHECK 9 · spawn 13 lines / 12 calls · A88C5A36FCE92E31 ≥1 (2 hits) · driver 616 lines · logo driver 42/41 UNMOVED · hg3 64/63 Δ0 · waiver 93f0e5fa · gitlink 8369a016f · dirt 0 M + 5 build/ dirs + scratch/ (shape only).

---

## §3 — VERIFY-NOW block (for the wake — all rows exact commands, verdict labels per row)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                             # <L> — record in wake receipt
# anchored T2-landed gate (tip-position-agnostic; E-3b class; 0 => §4 row 1):
git log -1 --format=%s | grep -c '^P3-T2-SEAT'                                  # expect 1 — T2's landing commit (anchored ^P3-T2-SEAT)
git rev-list -1 --grep='^P3-T2-SEAT' HEAD                                       # expect a sha — T2's landing commit (record)
# T2 content gates (EV-4 first-lander owns the def; g9_t2_ = T2's seam counters):
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c '"tts"'               # expect 1 (T2's own "tts" def row)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cF 'g9_t2_'               # expect >=1 (T2's seam counters; 0 => §4 row 1)
git grep -c 'title_scene_instance' HEAD -- host/ | wc -l                        # expect >=1 (T2 owns the def — never double-define)
# T3-unlanded marker (MUST read 1 at wake; 512 => T3 already landed => queue violation => §4 row 2):
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log\[256\]'         # expect 1 — T3-unlanded marker (g9_log[512] == 0)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log\[512\]'         # expect 0
# post-R-c' meter proofs (Δ0 — T3 adds ZERO menu legs/CHECKs at wake; must hold):
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'                      # expect #define RB_CANARY_MAX 12
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('                  # expect 9
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'spawn_canary('           # expect 13 lines
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -oE 'spawn_canary\([0-9]' | wc -l   # expect 12 calls
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'        # expect >=1
git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l                             # expect 616
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('                  # expect 42 UNMOVED
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('             # expect 41 call-site UNMOVED
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('                 # expect 64 label (Δ0)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # expect 63 truth
# T-d + pin + waiver + dirt (T3 intake state, MUST-NOT drift):
git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED'                     # expect 1 (TD-FOLD-2 / ERRATA-5-ADD — the ONE seat verify command)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF '    timeset.restart_main_phase();'   # expect 1 (T-d needle, :443 base; count==1 governs)
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                     # expect 93f0e5fa (v8 landed; any other => waiver law => §4 row 5)
git ls-tree HEAD external/pso-decomp                                            # expect 8369a016f… (MUST-NOT move; any other => §4 row 5)
git status --porcelain | grep -c '^ M'                                          # expect 0 (dirt-errata authoritative command; at intake 0 — never re-type "3")
```

**Deviation rule:** T2 landing is the trigger and the ONLY row that must match; the T3 intake state (64/63, g9_log[256]==1, waiver 93f0e5fa, gitlink 8369a016f, driver 42, menu 12/9/13/12/2/616, 0 M) must be UNCHANGED by T2 (Δ0 law) — any drift here is a collision signal, not a meter move.

**T3 needle count==1 re-checks at post-T2 HEAD** (T2 lands first — `chs2` line + S8 comment are SHARED needles; T3 re-anchors both, needle-not-line, before typing; every row expects **1**):

```bash
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF '"chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),'   # gen :61 (T2 H1a; T3 re-anchors)
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -cF '# ---------------- HG3-275 S8: run_load_callback_table (forward walker) -------'   # gen :122 (T2 H1b; T3 re-anchors; E-1 needle)
git show HEAD:host/bringup/include/ladder9_trial_prelude.h | grep -cF 'struct TTitleScene : TObject {'   # H4 :99
git show HEAD:host/bringup/include/ladder9_trial_prelude.h | grep -cF 'TTitleScene(TObject *parent);'   # H4 :100
git show HEAD:host/bringup/include/ladder9_trial_prelude.h | grep -cF 'extern int g9_title_ctor, g9_title_parent_is_tl_01, g9_timeset_ctor, g9_timeset_parent_is_tl_01;'   # H5 :167
git show HEAD:host/bringup/include/ladder7_run_prelude.h | grep -cF 'u32 m_flags; TObject *m_prev, *m_down, *m_next;'   # H3 :196
git show HEAD:host/bringup/include/ladder7_run_prelude.h | grep -cF '               *tl_clipout, *tl_fade, *tl_fadeafter;'   # E5(b) :266
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cF 'int g9_tail_calls[6];'   # :44 — EV-5 anchor (T3 stacks BELOW T2's g9_t2_ counters)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cF 'TTitleScene::TTitleScene(TObject *parent) { g9_title_ctor++;'   # :182 — H8 delete (T3-owns)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cF 'void TAdMultiChgGameModeGC::apply_bgm_col_ctrl(const char *name) { (void)name; g9_bgm_calls++; g9_note("x:bgm"); }'   # :185 — H10
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cF 's32 TLanguage::set_language(s8 lang) { g9_tail_calls[0]++;'   # :186 — T-d anchor neighborhood
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF 'CHECK(title1 == 1'   # T-a :220
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF 'g9_title_ctor == ti_e + 1'   # T-b :416
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF 'g9_title_ctor == ti_f && game_mode_scene_instance == &timeset'   # T-c :437
git show HEAD:host/bringup/bringup.mk | grep -cF '$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o'   # mk :588 (Errata E-2 needle)
```

---

## §4 — CONDITIONAL rows (keyed to predecessor state)

### 4a — T2 landed (anchored subject grep == 1 AND rev-list sha AND tts == 1 AND g9_t2_ ≥ 1 AND title_scene_instance ≥ 1)
→ Dispatch T3 GOAL (§2) verbatim. T3 intake re-anchors the shared needles (`chs2` line, S8 comment — T2's own edits; needle-not-line) and drops its own `title_scene_instance` def row (EV-4; t23 §3 — T2 owns the def; double-def = link error, stop-(c) grammar). T3's seam counters stack BELOW T2's `g9_t2_` block (EV-5 — needle text count==1 governs; only insert position shifts). T-d verify is the ONE command `grep -c 'PRE-TYPED'` == 1 (supersedes ca63288 stale grammar).

### 4b — T2 PARTIAL-stopped (anchored subject grep == 1 but a content row fails: tts == 0 / g9_t2_ == 0 / title_scene_instance == 0 / hg3 ≠ 64 / dirt ≠ 0 M / waiver ≠ 93f0e5fa / gitlink ≠ 8369a016f)
→ T3 stays PARKED. Do NOT dispatch. Route per consolidate §1 branch B (no PUSH; re-dispatch per wake-pack header grammar). Check which upstream row is actually missing — rows 1–4 hard-order law (v8+v9+v10 batch, a3-fix, R-c, T2 → T3); P2 FAIL (batch unlanded) ⇒ queue STOP, wait for rows 1–4. Re-arm this card at T2 landing. **Wake the fix-rung** (T2's FIX rows 3/5/7/8/9 + CA-11 plant per the T2 wakeprep/fixprep — never re-type T3 blind from era-peek).

### 4c — T2 collision-stopped (gitlink moved without declaration, or a shared needle count ≠ 1 after T2 landed — T2's landing moved a needle T3 also carries)
→ HARD-HALT. Do NOT dispatch. STOP-census (t23 §2 collision detector); escalate to Scott with the full datum (HEAD <L>, rows failed, both branches). Never type around a moved needle.

---

## §5 — Abort rows (any mismatch => do NOT dispatch)

1. **T2 unlanded/stopped** (§3 rows 2–6 fail: anchored subject grep == 0 / rev-list empty / tts == 0 / g9_t2_ == 0 / title_scene_instance == 0) ⇒ T3 stays PARKED; route per consolidate §1 branch B; re-arm at T2 landing.
2. **T3 landed out of order** (§3 row: `g9_log[256]` == 0 or `g9_log[512]` == 1 at wake) ⇒ queue violation; STOP, escalate — never dispatch T3 on top of an already-flipped marker.
3. **hg3 intake ≠ 64 label / 63 truth** (§3 rows) ⇒ collision detector fired, not meter growth — STOP-with-datum to ledger, never type around (t23 §2; brief §5 hg3 row).
4. **T-d PRE-TYPED marker ≠ 1** (§3 row) ⇒ TD-FOLD/ERRATA-5-ADD state drifted — STOP-escalate; never re-type T-d blind from decode/era-peek.
5. **T3 needle ≠ 1 at post-T2 HEAD** (any of the 15 needle rows) ⇒ T2's landing moved a shared needle — STOP-with-datum; re-anchor via t3-hunkretype §1b SHIFT rows; unresolvable ⇒ stop. Never type around.
6. **EV-2 body-rewrite class** (any keep()/slice line typed against stale text fails vs post-T2 HEAD) ⇒ retype that line after diffing against `git show 8369a016f:<path>`; fail-loud guards catch misses — NEVER edit guards (T2 stop-5 grammar); unresolvable ⇒ stop.
7. **EV-3 stop-(d)** (ttex slice needle dead at post-T2 tree — TUnk_804EE470 renamed, successor TTitleLogo family) ⇒ pin-flag that child slice or retype to successor; all other T3 needles line-independent; never type blind. **At this pin, RETYPE-to-successor is ADOPTED** (presheet E7): E2/E3/E4 retyped successors are the SOLE era-needle authority — no `TUnk_` text may appear in typed hunks.
8. **Pin moves without declaration** (gitlink ≠ `8369a016f`, waiver ≠ `93f0e5fa`, driver ≠ 42, menu 12/9/13/12/2/616 moved, trio rows moved) ⇒ collision STOP; waiver: any other sha needs Scott's explicit OK (ERRATA-4 §F). Era-pin move at seat = STOP (bump HELD for #432 land-or-die).
9. **T2 landed with T3 already flipped** (g9_log[256] == 0 / [512] == 1 at wake — P4-class anomaly) ⇒ STOP-census (consolidate §1 branch E); never paper over.
10. **HARD-HALT — consecutive stops**: two consecutive wake-verify attempts fail (e.g. row-level stop at T2 landing AND at the re-check before dispatch, or the seat stops twice) ⇒ chain hard-halts — NO further T2/T3/BK/T6a dispatches; escalate to Scott with the full datum (HEAD <L>, rows failed, predecessor state); do NOT retry the chain blind.

**§7 stamp firing order at seat landing (8 queued stamps, fired by the seat — NOT by this lane; order = sliceprediff §7):**
1. E2 ttex keep row — `keep("TTitleLogo ctor  [S16 VERBATIM TitleTextures.cpp:51-53 @8369a016f — successor of PIN-ONLY TUnk_804EE470]", *slice_fn("ttex", "TTitleLogo::TTitleLogo(TObject *parent) : TObject(parent) {", ["owner = parent;"]), "ttex")`
2. E3 — tts ctor must_contain slot: `new TTitleLogo(tl_clipout);` (was `new TUnk_804EE470(tl_clipout);`)
3. E4 — tts ctor must_contain slot: `new TScreenFadeIn(tl_fade, destroy_download_server);` (was `new TScreenFadeIn(tl_fade, TLobby::destroy_download_server);`)
4. EV-4 drop — tts emit_data row keeps only `int lobby_game_mode_state;` (drop `TTitleScene *title_scene_instance;`)
5. EV-5 — T3 block stacks BELOW T2's `g9_t2_` counters (seam :44 anchor; insert position shifts only)
6. FLAG-1 at seat — carrier members + 282a/282c witnesses → `pad_28`/`pad_30` (era tip)
7. FLAG-2 at seat — flip g9_log 256→512 atomically (seam :28/:29 + prelude :173 + test :35/:54 + :128)
8. FLAG-5 at seat — extend bringup.mk M9_SRC/glue-rule deps with the six new era files (tts/tbg/tmenu/ttex/sbi/mply)

None of the above is applied by this lane. The arm card is current; no stamp is fired into it.

---

## §6 — Minute-gates + caps

From `docs/p3-t3-arm-1.md` §5 (seat law from brief §1: 1 event / cap 2, HARD CAP 50 min seat wall-clock; events = typ + battery):

| Gate | Wall-clock | Action |
|---|---|---|
| Wake-card HARD CAP | 0:00–0:30 | The wake itself stays inside 30 min (wake-cards-45-1 §header law — wake-card hard cap 30 min; the seat's 50-min cap governs the seat event, not the wake) |
| Verify-block paste | 0:00–0:05 | Every row green or STOP — no dispatch on partial green |
| GOAL dispatch | ~0:05 | Paste §2 GOAL line verbatim (≤5 min from wake) |
| Battery checkpoint | ~0:30 | hg3 label/truth 68/67 in progress (not necessarily green); if the seat has not entered the battery by 30 min, or hg3 has not moved past 64/63 by 30 min, escalate to PARTIAL with NOT-seat-ready rows named |
| HARD CAP (seat) | 0:50 | Commit PARTIAL with explicit NOT-seat-ready rows — never force-land; never exceed the seat wall-clock |

**Seat budget:** 1 typ event / cap 2 (brief §1 + morning-pack §8 row 5 — NOT 4; the typ2/cap4 grammar is T2's) — type hunks → rebuild hg3_trial* → full run.sh (carrier gain recompiles all bringup binaries in the same event). HARD CAP 50 min seat wall-clock. (The wake-card's own 30-min hard cap governs the wake; the 50-min cap governs the seat.)

---

## §7 — Prior state (verified same-turn at write-HEAD `eecbe33`)

- T3 trigger UNLANDED: `"tts"` == 0, `g9_t2_` == 0, `title_scene_instance` refs in `host/` == 0 (EV-4 link gap live) — T2 seat unrun; T3 PARKED behind T2.
- v8+v9+v10 batch LANDED (P2 satisfied): `ControllerInputContext *pad` == 3, waiver `93f0e5fa` @HEAD.
- R-c' LANDED (P3-RC-RESEAT-2, b21b669): menu 19/19, RB_CANARY_MAX 12 @:57, CHECK 9, spawn 13/12, A88C5A36 ≥1 (2), driver 616 lines committed — all re-verified same-turn via `git show HEAD:`.
- T3-unlanded intake: hg3 **64 label / 63 truth** (`CHECK(`==64, `#define` at `:28`); g9_log cap **256** (`g9_log[256]` == 1 @`:28`, guard `if (g9_log_n < 256)` @`:29`); driver 42/41 UNMOVED (Δ0); T3 markers (`g9_part_ids`/`x:chr-sel-reset`/`HG3.282`) == 0 in the seam — re-verified same-turn: `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_part_ids\|x:chr-sel-reset\|HG3.282'` → 0.

**UNADJUDICATED rows (settle-before-dispatch, never fired here):**
- menu preview **19/19** — RECEIPT-VERIFIED from `b21b669` commit message (run.sh receipt, not re-derivable zero-build). No committed grep settles it — settle with the wake's run.sh rc=0 receipt, not a file grep. Do NOT re-type it as a host-side proof.
- The 8 §7 stamp lines (§5) — seat-time by design (never applied by this lane); the only settle is the seat's own regen/link/battery, not a wake grep.
- FLAG-3 (NJS_ARGB field order) / FLAG-4 (ScreenProjection field names) — UNVERIFIED at this pin; settle at seat with the era dumps, never re-typed at wake.
- `docs/p3-td-presheet-1.md` @HEAD: PRE-TYPED marker == 1 (per eaa5d5d ERRATA-5-ADD + ee048ac TD-FOLD-2: single HG3.282 golden+canary block, 4 CHECKs = T3's entire +4, 64/63→68/67 label/truth, anchor after 281f close `:441`, needle count==1 @`:443`). T-d carrier shape RESOLVED zero-build (presheet §2b: no rename, `language` survives, W2 fwd-decl `:105` + def `:130` + extern `:131`).
- 0-M baseline; untracked = 5 build/ dirs + scratch/ (shape only, no sibling docs untracked).
- Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn; checkout untouched; era reads object-level — E2/E3/E4 retyped needles byte-verified count==1 at the pin by the sliceprediff (0ebe301), not re-derived here.
- Landed-commit evidence cited same-turn: brief `e8a591a` (+ dir-errata) · consolidate `ee048ac` · td-presheet `b6bc58c`+`c1cfd28` · sliceprediff `0ebe301` · arm `c84a08b` (+ E-3/E-4 stamps) · hunkretype `2ca99f7` (LANDED — FLAG-6 cleared) · linkguard `c754f02` · wake-cards `b4f8aed` (§2 = the T2→T3 wake card this card refreshes) · post-RC-RESEAT-2 `b21b669` · README/STATUS `8b19ede`.

## §8 — Verdict

**CARD-READY-FOR (T2→T3 wake, trigger only).** Pre-inked — trigger (T2 landing) not landed at write-step HEAD `eecbe33`; the card is complete for the trigger. No PARTIAL rows — the card is complete; the trigger is what is unlanded. T3 PARKED until T2 lands; re-arm at T2 landing.

*Claims==stat: docs/p3-t3-wakeprep-1.md (1 file). Submodule gitlink `8369a016f…` held; 0 M live; untracked = 5 build/ dirs + scratch/ (shape only); in-flight sibling docs untouched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity.*

---

**P3-T2L-STAMP-2 (2026-12-02) — T2-landing errata stamp (append-only, zero-build, own-path explicit pathspec; committed reads only — host/ working tree never read/staged/touched, T3 seat stopped-as-payload per 1057347; submodule gitlink 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Re-verified at HEAD `d3145e7` (305c9e4 P3-T2-SEAT-1 in history; T3 seat STOPPED per 1057347 — 6 host/ files dirty as payload). No landed text rewritten.

1. **T2 intake rows — stale.**
   stale: §1 header note "tts 0 / g9_t2_ 0 / title_scene_instance 0 refs" + §1 row 14 "T2 intake rows (tts == 0 / g9_t2_ == 0 / title_scene_instance refs == 0 / anchored `^P3-T2-SEAT` == 0) | 0 / 0 / 0 / 0 — live committed | PASS — T2 UNLANDED (trigger unmet; T3 PARKED)"
   corrected: T2 LANDED at 305c9e4 — tts ≥ 1 (4 lines: SRC :62 + slice_fn/keep :160-168 + guard :443); g9_t2_ ≥ 1 (14 lines: seam 12 + prelude 2); title_scene_instance ≥ 1 (1 file, 4 lines); anchored `^P3-T2-SEAT-1` == 1 (305c9e4b8fdf…). EV-4 link gap CLOSED (T2's added def row: `keep(*emit_data(\"tts\", [\"TTitleScene *title_scene_instance;\"]))` + gen :461-462).
   re-check: `git grep -c 'title_scene_instance' HEAD -- host/` → 1 file; `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -cF 'g9_t2_'` → 12.

2. **VERIFY-NOW tip-position + tts expectation — stale.**
   stale: §3 "git log -1 --format=%s | grep -c '^P3-T2-SEAT' # expect 1 — T2's landing commit" + "git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c '\"tts\"' # expect 1 (T2's own \"tts\" def row)"
   corrected: tip-position trap — live tip is `d3145e7` (P3-TITLE-SUBJ-PRECHECK-1), so `git log -1` reads 0; the anchored rev-list form returns 305c9e4b8fdf…. tts grep count is 4 (semantic ≥1, NOT ==1). Do NOT read the tip-position gate as the T2-landed proof.
   re-check: `git rev-list -1 --grep='^P3-T2-SEAT-1' HEAD` → 305c9e4b8fdf…; `git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c '\"tts\"'` → 4.

3. **T2-unlanded state / verdict — stale.**
   stale: §5 abort row 1 "T2 unlanded/stopped (§3 rows 2–6 fail…)" + §7 "T3 trigger UNLANDED: \"tts\" == 0, g9_t2_ == 0, title_scene_instance refs in host/ == 0 (EV-4 link gap live) — T2 seat unrun; T3 PARKED behind T2" + §8 "CARD-READY-FOR (T2→T3 wake, trigger only). Pre-inked — trigger (T2 landing) not landed at write-step HEAD `eecbe33`"
   corrected: trigger LANDED at 305c9e4 — §4a's dispatch condition is MET, BUT the T3 seat is STOPPED mid-hunks per 1057347 (H1-H10+R1-R3 typed, UNVERIFIED; T-d+battery+land NOT run; 6 host/ files dirty as payload) — the wake must RESUME the stopped seat (finish T-d, battery, ONE P3-T3-SEAT-1 commit), NOT dispatch a fresh T3. g9_log[256] == 1 / [512] == 0 stands (T3 unlanded).
   re-check: `git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log\\[256\\]'` → 1; `git log --format=%s | grep -c '^P3-T3-SEAT-1 '` → 0.

Claims==stat: docs/p3-t3-wakeprep-1.md (1 file).
