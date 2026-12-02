# P3-T3-ARM-1 — pre-inked T3 seat arm card: run verbatim the moment T2 lands (ZERO-BUILD; trigger only — brief is authority)

**Write-step HEAD:** `4826366` (re-resolved same-turn at write). Commit-step HEAD re-resolved same-turn at commit; drift since write = docs-only sibling commits (host/ committed-tree delta ZERO, re-verified same-turn via `git show HEAD:`). Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn (`160000 commit 8369a016f…`); checkout untouched; era reads object-level only (`git -C external/pso-decomp show <sha>:<path>` / `git -C external/pso-decomp grep -c …`); working tree NEVER read as source; committed reads via `git show HEAD:` / `git grep HEAD` only. ZERO-BUILD — no make/ninja/run.sh/preview/binary, no `build/` writes. Own-path: this doc only — never stage sibling docs or the R-c seat-lane payload. No -A, no amend, no push, no kanban. Disc paths never printed; local_assets path-class names only. Scott Lowry identity (Scott Lowry <Scott@ScottLowry.net>).

**Supersedes:** `2e7eae8` (the 2026-12-01-era card) — refreshed at `4826366` with every line-number cite re-anchored against live HEAD via `git show HEAD:<path>`; the brief's shas are STALE BY DEFAULT (re-resolve at wake). All host needle count==1 re-checks PASSED at write-step HEAD; the gen S8-comment needle re-typed at HEAD (errata E-1).

**Errata E-1 (gen S8 comment needle):** the T2 brief P14 needle `# ------------ HG3-275 S8: run_load_callback_table (forward walker) -------` (12 dashes) returns **0** at HEAD — STALE. Live needle (16 dashes, count==1 @`:122`, `od -c`-verified): `# ---------------- HG3-275 S8: run_load_callback_table (forward walker) -------`. The chs2 needle is unchanged (count==1 @`:61`). Needle-not-line governs; never trust a typed old-side until its `grep -cF` == 1 at seat HEAD.

**Errata E-2 (mk needle):** `:585` (pre-v8) → `:588` (post-v8/post-batch); text needle `$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o` count==1 @`:588` (verified).

**Errata E-3 (dirt):** 0 M baseline (dirt-errata `f82e564`); live at write = **5 M sibling-owned seat-lane payload** (`host/gx/dl/gx_dl.c`, `host/gx/dl/gx_dl.h`, `host/gx/dl/gx_menu_dl.h`, `host/gx/dl/gx_menu_driver.cpp`, `host/gx/preview/preview.sh` — R-c reseat in-flight, never read/staged/touched by this lane) + untracked `build/` ×5 + `scratch/` + sibling untracked docs (shape only — never chase ghost dirt).

**Errata E-4 (stale pre-typed line-cites):** `:162→:167` (H5 extern), `:195→:196` (H3 member pair), `:265→:266` (E5(b) extern), `:585→:588` (mk needle) — all verified LIVE at `4826366` (count==1).

---

## 1. VERIFY-NOW block (paste at wake — expect T2 landed; every row must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # <L> — record in wake receipt
git log -1 --format=%s | grep -c '^P3-T2-SEAT'                             # expect 1 (anchored ^P3-T2-SEAT — t3-hunkretype §3a row 2; E-3b class; 0 => §4 row 1)
git rev-list -1 --grep='^P3-T2-SEAT' HEAD                                  # expect a sha — T2's landing commit (tip-position-agnostic; record)
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c '"tts"'         # expect 1 (P3 content gate — T2's own def row, EV-4; 0 => §4 row 1)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_t2_'           # expect >=1 (P3 content gate; 0 => §4 row 1)
git grep -c 'title_scene_instance' HEAD -- host/ | wc -l                   # expect >=1 (T2 first-lander owns the def, t23 §3 EV-4; T3 must NOT re-define — its own def row is dropped at seat)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log\[256\]'     # expect 1 — T3-unlanded marker; 512 => T3 landed first = queue violation => §4 row 2
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('           # expect 64 label (T2 adds ZERO CHECKs — t2 §5 Δ0); ≠64 => §4 row 3
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # expect 63 truth (#define at :28)
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                # expect 93f0e5fa (v8 landed; any other => waiver law => §4 row 5)
git ls-tree HEAD external/pso-decomp                                       # expect 8369a016f… (MUST-NOT move; any other => §4 row 5)
git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED'               # expect 1 (TD-FOLD-2 / ERRATA-5-ADD — the ONE seat verify command; ≠1 => §4 row 4)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -cF '    timeset.restart_main_phase();'   # expect 1 (T-d needle, :443 base; count==1 governs, not the line)
git status --porcelain | grep -c '^ M'                                     # baseline 0 M; live = sibling-owned seat-lane payload (see Errata E-3; disclose, never stage)
```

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
git show HEAD:host/bringup/bringup.mk | grep -cF '$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o'   # mk :588 (Errata E-2)
```

**Deviation rule:** T2 landing is the trigger and the ONLY row that must match; the T3 intake state (64/63, g9_log[256]==1, waiver 93f0e5fa, gitlink 8369a016f, driver 42, menu :57 RB_CANARY_MAX 8 pre-R-c) must be UNCHANGED by T2 (Δ0 law) — any drift here is a collision signal, not a meter move.

## 2. CONDITIONAL branches (keyed to predecessor state)

### 2a — T2 landed (anchored subject grep == 1 AND rev-list sha AND tts == 1 AND g9_t2_ ≥ 1 AND title_scene_instance ≥ 1)
→ Dispatch T3 GOAL (§3) verbatim. T3 intake re-anchors the shared needles (`chs2` line, S8 comment — T2's own edits; needle-not-line) and drops its own `title_scene_instance` def row (EV-4; t23 §3 — T2 owns the def; double-def = link error, stop-(c) grammar). T3's seam counters stack BELOW T2's `g9_t2_` block (EV-5 — needle text count==1 governs; only insert position shifts). T-d verify is the ONE command `grep -c 'PRE-TYPED'` == 1 (supersedes ca63288 stale grammar).

### 2b — T2 stopped / unlanded (anchored subject grep == 0 OR rev-list empty OR tts == 0 OR g9_t2_ == 0)
→ T3 stays PARKED. Do NOT dispatch. Route per consolidate §1 branch B (no PUSH; re-dispatch per wake-pack header grammar). Check which upstream row is actually missing — rows 1–4 hard-order law (v5 → T2 → T3 → R-c/T4/T5); P2 FAIL (batch unlanded) ⇒ queue STOP, wait for rows 1–4. Re-arm this card at T2 landing. Never retype T3 blind from era-peek.

### 2c — Both moved the gitlink (repo pin `git ls-tree HEAD external/pso-decomp` != 8369a016f AND/OR submodule checkout `git submodule status` != detached 8369a016f — i.e. the parent pin and/or the checkout moved)
→ STOP-census, never dispatch. Pin is HELD for #432 land-or-die — do NOT bump. Escalate to Scott with the full datum (HEAD <L>, pin values, both branches). Era-pin move at seat = STOP. Do not touch the submodule checkout.

## 3. Dispatch GOAL (paste-ready — dispatches T3; brief = authority; cite, never duplicate hunks)

`Execute docs/p3-t3-seat-brief-1.md VERBATIM at landing HEAD — brief = authority; re-resolve the brief sha at wake (git log --oneline -1 -- docs/p3-t3-seat-brief-1.md); SEAT 5 T3 FULL, 1 event / cap 2, HARD CAP 50 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t3-consolidate-1.md (re-resolve at wake: git log --oneline -1 -- docs/p3-t3-consolidate-1.md); T-d ONE-command seat verify (git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED' == 1 — single HG3.282 golden+canary block, 4 CHECKs = T3's entire +4, 64/63→68/67 label/truth, anchor after 281f close :441, needle == 1 @:443 — supersedes ca63288 stale "T-d stays v7b-green-gated" grammar); regen GUARD-miss = STOP (E6 table sole regen authority — never retype blind from era-peek; any slice_fn/must_contain/emit_data GUARD sys.exit = STOP with datum, never edit guards); g9_log cap 256→512 flip — ATOMIC across seam :28/:29 + prelude :173 + test :35 shm struct + :54 memcpy (+ :128 mmap scales with :35); EV-4 first-lander drop (T3 drops its own title_scene_instance def row — T2 owns the def; t23 §3; double-def = link error); EV-5 stack below T2's g9_t2_ counters (seam :44 anchor — needle count==1 governs, only insert position shifts); EV-2 body-rewrite class: retype any keep()/slice line that fails vs post-T2 HEAD after diffing against git show 8369a016f:<path> — never edit guards (T2 stop-5 grammar); EV-3 stop-(d) branch: if the ttex slice needle is dead at the post-T2 tree (TUnk_804EE470 renamed — successor TTitleLogo family), pin-flag that child slice or retype to successor — all other T3 needles are line-independent; landing hg3 68 label / 67 truth; own-path list exactly: host/bringup/gen_ladder9_trial.py · host/bringup/include/ladder7_run_prelude.h · host/bringup/include/ladder9_trial_prelude.h · host/bringup/ladder7_seam.cpp · host/bringup/hg3_trial_seam.cpp · host/bringup/hg3_trial_test.cpp · docs/p3-t3-seat-1.md (seat writes; states grep figures per intake-greps-govern). Owning sheets by path: docs/p3-t3-seat-brief-1.md (brief — authority) · docs/p3-t3-consolidate-1.md (landing checklist) · docs/p3-td-presheet-1.md (T-d PRE-TYPED block, b6bc58c + c1cfd28) · docs/p3-landplan-1.md §1.1/§1.2 (queue order + EV-2..EV-5) · docs/p3-t3-hunkretype-1.md (re-typed old-sides — apply, never re-derive) · docs/p3-t3-linkguard-1.md (link-surface pre-census + FLAG-1..6 — apply, never re-derive).`

**Pre-typed correction rows (linkguard c754f02 — cite-only, never re-typed here):** FLAG-1 (carrier `pad_28`/`pad_30` — era TTitleScene.h uses `pad_28`/`pad_30`, not `m_28`/`m_30`; typed carrier + 282a/282c witnesses follow the era tip) · FLAG-2 (g9_log flip atomicity — seam/prelude/test, above) · FLAG-3 (NJS_ARGB field order — dump era struct before typing the carrier; do NOT type blind) · FLAG-4 (ScreenProjection field names — dump `gjSystem.h` before typing the carrier) · FLAG-5 (M9_SRC dependency gap — extend bringup.mk M9_SRC/glue-rule deps with the six new era files before seating) · FLAG-6 (t3-hunkretype IN-FLIGHT risk — if docs/p3-t3-hunkretype-1.md lands before seat, re-read it and apply its retyped old-sides; it is LANDED at `2ca99f7` — apply it).

## 4. Abort rows (any mismatch => do NOT dispatch)

1. **T2 unlanded/stopped** (§1 rows 2–5 fail: anchored subject grep == 0 / rev-list empty / tts == 0 / g9_t2_ == 0 / title_scene_instance == 0) ⇒ T3 stays PARKED; route per consolidate §1 branch B; re-arm this card at T2 landing.
2. **T3 landed out of order** (§1 row 7: `g9_log[256]` == 0 or `g9_log[512]` == 1 before this wake) ⇒ queue violation; STOP, escalate to Scott — never dispatch T3 on top of an already-flipped marker.
3. **hg3 intake ≠ 64 label / 63 truth** (§1 rows 8–9) ⇒ collision detector fired, not meter growth — STOP-with-datum to ledger, never type around (t23 §2; brief §5 hg3 row).
4. **T-d PRE-TYPED marker ≠ 1** (§1 row 12) ⇒ TD-FOLD/ERRATA-5-ADD state drifted — STOP-escalate; never re-type T-d blind from decode/era-peek.
5. **T3 needle ≠ 1 at post-T2 HEAD** (any of the 15 needle rows) ⇒ T2's landing moved a shared needle — STOP-with-datum; re-anchor via t3-hunkretype §1b SHIFT rows; unresolvable ⇒ stop. Never type around.
6. **EV-2 body-rewrite class** (any keep()/slice line typed against stale text fails vs post-T2 HEAD) ⇒ retype that line after diffing against `git show 8369a016f:<path>`; fail-loud guards catch misses — NEVER edit guards (T2 stop-5 grammar); unresolvable ⇒ stop.
7. **EV-3 stop-(d)** (ttex slice needle dead at post-T2 tree — `TUnk_804EE470` renamed, successor TTitleLogo family) ⇒ pin-flag that child slice or retype to successor; all other T3 needles line-independent; never type blind.
8. **Pin moves without declaration** (gitlink ≠ `8369a016f`, waiver ≠ `93f0e5fa`, driver ≠ 42, trio rows `:161-163` / L9 fnvs / supply goldens moved) ⇒ collision STOP; waiver: any other sha needs Scott's explicit OK (ERRATA-4 §F). Era-pin move at seat = STOP (bump HELD for #432 land-or-die).
9. **T2 landed with T3 already flipped** (g9_log[256] == 0 / [512] == 1 at wake — P4-class anomaly) ⇒ STOP-census (consolidate §1 branch E); never paper over.
10. **HARD-HALT — consecutive stops**: two consecutive wake-verify attempts fail (e.g. row-level stop at T2 landing AND at the re-check before dispatch, or the seat stops twice) ⇒ chain hard-halts — NO further T2/T3/BK/T6a dispatches; escalate to Scott with the full datum (HEAD <L>, rows failed, predecessor state); do NOT retry the chain blind.

## 5. Minute-gates

| Gate | Wall-clock | Action |
|---|---|---|
| Verify-block paste | 0:00–0:05 | Every row green or STOP — no dispatch on partial green |
| GOAL dispatch | ~0:05 | Paste §3 GOAL line verbatim (≤5 min from wake) |
| Battery checkpoint | ~0:30 | hg3 label/truth 68/67 in progress (not necessarily green); if the seat has not entered the battery by 30 min, or hg3 has not moved past 64/63 by 30 min, escalate to PARTIAL with NOT-seat-ready rows named |
| HARD CAP | 0:50 | Commit PARTIAL with explicit NOT-seat-ready rows — never force-land; never exceed the seat wall-clock |

(Seat law from brief §5: 1 event / cap 2, HARD CAP 50 min seat wall-clock; events = typ + battery. The minute-gates above anchor the wake/dispatch window, not the seat's own battery budget.)

## 6. Prior state (verified same-turn at write-HEAD `4826366`)

- T3 trigger UNLANDED: `"tts"` == 0, `g9_t2_` == 0, `title_scene_instance` refs in `host/` == 0 (EV-4 link gap live) — T2 seat unrun; T2 lands only atop rows 1–4 (v8+v9+v10 batch, a3-fix, R-c), so this card stays PARKED until T2 lands.
- v8+v9+v10 batch LANDED (P2 satisfied): pad count == 3 (`host/input/include/pso_input.h`), waiver `93f0e5fa` @HEAD.
- T3-unlanded intake: hg3 **64 label / 63 truth** (`CHECK(`==64, `#define` at `:28`); g9_log cap **256** (`g9_log[256]` == 1 @`:28`, guard `if (g9_log_n < 256)` @`:29`); driver CHECK == **42** (UNMOVED, Δ0); menu `:57` reads `RB_CANARY_MAX 8` (post-E1 `3f453c7`; R-c unlanded → 12 pending; NEVER a T3 edit); T3 markers (`g9_part_ids`/`x:chr-sel-reset`/`HG3.282`) == 0 in the seam.
- `docs/p3-td-presheet-1.md` @HEAD: PRE-TYPED marker == 1 (per eaa5d5d ERRATA-5-ADD + ee048ac TD-FOLD-2: single HG3.282 golden+canary block, 4 CHECKs = T3's entire +4, 64/63→68/67 label/truth, anchor after 281f close `:441`, needle count==1 @`:443`). T-d carrier shape RESOLVED zero-build (presheet §2b: no rename, `language` survives, W2 fwd-decl `:105` + def `:130` + extern `:131`).
- 0-M baseline; live = 5 M sibling-owned seat-lane payload (Errata E-3; never staged); untracked = build/ ×5 + scratch/ + sibling untracked docs (stayed out, never touched).
- Submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn; checkout untouched; era reads object-level — E2 line :51/:52, E3 :340, E4 :365 verified live at the pin (count==1); `TUnk_804EE470` == 0 hits tree-wide at the pin (dead-confirmed — E2/E3/E4 needles sole authority).
- T3 needles (12 host needles + 3 T-a/b/c + mk) ALL count==1 at write-HEAD `4826366` (re-anchored, E-4): gen `chs2` @`:61` · S8 comment @`:122` (E-1 needle) · H4 `:99-100` · H5 extern `:167` · H3 member pair `:196` · E5(b) extern `:266` · seam `:44`/`:182`/`:185`/`:186` · T-a/b/c `:220`/`:416`/`:437` · T-d `:443` · mk `:588` (E-2 needle).
- Landed-commit evidence cited same-turn: brief `e8a591a` · consolidate `ee048ac` · td-presheet `c1cfd28` (drift-append; `b6bc58c` original) · hunkretype `2ca99f7` · linkguard `c754f02` · landplan `a9efcb2` · wake-cards `b4f8aed` (§2 = the T2→T3 wake card this card supersedes/refreshes).

## 7. Verdict

**CARD-READY-FOR (T2→T3 wake, trigger only).** Pre-inked — trigger (T2 landing) not landed at write-step HEAD `4826366`; the card is complete for the trigger. No PARTIAL rows — the card is complete; the trigger is what is unlanded. T3 PARKED until T2 lands; re-arm at T2 landing.

*Claims==stat: docs/p3-t3-arm-1.md (1 file) — 3 sibling-owned modified code files at intake (gx_menu_dl.h / gx_menu_driver.cpp / preview.sh) now **5 M** live (gx_dl.c / gx_dl.h added by the R-c lane): host/gx/dl/gx_dl.c · host/gx/dl/gx_dl.h · host/gx/dl/gx_menu_dl.h · host/gx/dl/gx_menu_driver.cpp · host/gx/preview/preview.sh — never read/staged/touched by this lane; submodule gitlink `8369a016f…` held; sibling docs stayed out (cited read-only); no -A/amend/push/kanban/builds; Scott Lowry identity.*

---
**P3-ERRATA-STAMP-3 (2026-12-02) — t3-arm E-3/§6 5-M-to-3-M.** Errata E-3 line 11, §6 line 105 and the claims line (line 114, "now **5 M** live") claim "5 M sibling-owned seat-lane payload" — stale.
Corrected: live = 3 M trio only (host/gx/dl/gx_menu_dl.h / host/gx/dl/gx_menu_driver.cpp / host/gx/preview/preview.sh); engine files gx_dl.c / gx_dl.h / gx_dl_metal.m committed by `2082ffb` P3-RD-MULTIBIND-1; commit-message "now 8 sibling-owned M live" is also stale (README/STATUS committed by `8b19ede`).
Re-check: `git status --porcelain | grep -c '^ M'` → 3; `git log -1 --grep '^P3-RD-MULTIBIND-1' HEAD` → `2082ffb`.

---
**P3-L2-STAMP-3 (2026-12-02) — row 3 collapse pointer (§7 AMEND-FOLD).** Stamp already fired pre-landing as P3-ERRATA-STAMP-3 `cda1128` (E-3/§6 5-M-to-3-M) — collapse to one-line pointer, no re-append. Trio now COMMITTED (b21b669, 0 M); landing facts: 19/19 + run.sh rc=0; RB_CANARY_MAX 12 @:57; CHECK 9; spawn 13/12; A88C5A36 >=1 (2); driver 616L; preview.sh 342L. Re-check: `git status --porcelain -- host/ | grep -c '^ M'` -> 0.
