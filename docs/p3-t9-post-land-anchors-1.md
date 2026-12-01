# P3-T9-POST-LAND-ANCHORS-1 — T9 family post-land anchor re-verify (ZERO-BUILD, docs only, 2026-12-01)

Purpose: re-verify every precondition command and every line-pinned cite in the T9a/T9b seat
briefs against the landed tree; classify PASSES-AS-IS / SHIFTS(new line) / NEEDS-REWRITE (corrected
command inline); string-anchored rows self-heal — line-pinned only; verify the synth-epi 15-file
presence list still matches HEAD ls (STOP-not-fabricate rows); k4 serial-continuity rows cite-only —
confirm the referenced receipt docs still resolvable; per-brief verdict: dispatch-ready /
apply-anchors-doc-first.

Intake HEAD `4cdf20b` (task pin). Re-resolved same-turn: drift is **docs-only** — `3150a1e`
(P3-A3FIX-ABSOLUTES-1), `b8ff685` (P3-T4-ARM-1), `08a9ab2` (P3-T5-ARM-1), then mid-write
`e3ca6f3` (P3-RC-T2-POST-LAND-ANCHORS-1), `cd433df` (P3-BK-T6A-POST-LAND-ANCHORS-1), `3bbe762`
(P3-STATUS-9), `5778584` (P3-README-STATUS-2) — `git diff --stat 4cdf20b..HEAD -- host/` is EMPTY; every host read below is at
the final HEAD (`5778584` at commit step; `08a9ab2` at write). Submodule gitlink
`8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn; checkout untouched. Live sibling docs
(`p3-bk-t6a-post-land-anchors-1.md`, `p3-rc-t2-post-land-anchors-1.md`, `p3-t4-arm-1.md`,
`p3-t5-arm-1.md`, `p3-t45-post-land-recheck-1.md`) stayed out — cited read-only. Working tree never
read as source.
All host reads via `git show HEAD:<path>` / `git grep` / `git ls-tree`; disc paths never printed;
local_assets path-class only; no -A/amend/push/kanban; Scott Lowry identity.

Authoring-state rows below are quoted from the briefs as-authored (HEAD `593580d` for T9b,
`0382da6`/`593580d` for T9a); the PASS criteria and commands — never the authoring-state values —
are what is re-verified.

## T9a — `docs/p3-t9a-seat-brief-1.md` (`76ec006`)

### §1 precondition rows — observed @HEAD `5778584`

| # | row | command (verbatim) | observed | verdict |
|---|---|---|---|---|
| P1 | synth-epi pair present (path-class) | `ls host/bringup/local_assets/epi_*.gvm host/bringup/local_assets/epi_*.slices.json host/bringup/local_assets/epi_addrawlinetask_synth.prs \| wc -l` | **15** | PASSES-AS-IS (15/15) |
| P2 | v8+v9 landed | `git show HEAD:host/bringup/waiver-header.sha256`; `git show HEAD:host/input/include/pso_input.h \| sed -n '69,70p'` | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` (post-v8); both lines contain `ControllerInputContext *pad` | PASSES-AS-IS (authoring-state `d4382fcd…` row is STALE — the PASS criterion `93f0e5fa…` is met; do not re-read the stale row as authoritative) |
| P3 ⚠COND | T2/T3 landed | T2: `git grep -c 'title_scene_instance' HEAD -- host/`; T3: `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1`; `git show HEAD:host/bringup/include/ladder9_trial_prelude.h \| grep -c 'TTitleMenu'` | T2: **0**; T3: `28:const char *g9_log[256]; int g9_log_n;` (cap **256**); TTitleMenu carrier: **0** | FAILS-AT-HEAD — chain unlanded (T2/T3 absent; wake-pack row 5, ERRATA-4 §E: baseline links NO pre-v8). Not an anchor defect — the command resolves; the gate is unmet. STOP-branch stands. |
| P4 | T6b+T7+T8 landed | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -c 'p9_counted_scene_mint(5);'` | **0** | FAILS-AT-HEAD — T8c unlanded (H3/H9 promote target absent; also `g9_scene_mint` = 0). STOP-branch stands. |
| P5 | H4/H5 [after-T3] quote anchors | prelude `grep -cF 'TParticleCtrl *create_particle_controller(const Vec *pos, s32 id, s32 use_self);'`; ladder7_run_prelude `grep -cF 'TObject(TObject *parent) : m_up(parent) {}'` | **0 / 0** | FAILS-AT-HEAD — expected-absent pre-T3; T3 unlanded ⇒ not re-anchorable now. Re-anchor duty (presheet quotes) survives; do NOT type from paper. |
| P6 | H1/H2/H6/H7 + probe tuple needles | card §1 five needles, `grep -cF` via `git show HEAD:` (exact strings) | chs2 line: **1** · S8 comment line: **1** · `int g9_tail_calls[6];`: **1** · `s32 TLanguage::set_language(s8 lang)`: **1** · probe tuple `"game_mode_scene_instance = new TAdTrialAgreementGC(tl_01);",`: **1** | PASSES-AS-IS (all count==1 — string-anchored, self-heal) |
| P7 | submodule pin | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | PASSES-AS-IS |

### Line-pinned cites — T9a

| cite | @HEAD `5778584` | verdict |
|---|---|---|
| `pso_input.h:69-70` (P2 `sed -n '69,70p'`) | both lines = the two `H4 (v8)` `ControllerInputContext *pad` decls — exact | PASSES-AS-IS |
| `hg3_trial_seam.cpp:28` (g9_log cap marker line) | still line 28: `const char *g9_log[256]; int g9_log_n;` | PASSES-AS-IS (line/content unchanged; state is T3-unlanded) |
| era `_Scenes.cpp:340-342` / `TAdDrawLineCtrl.cpp:161-164` @`8369a016f` | era — object-level @pin, host drift does not move it | PASSES-AS-IS (era) |

No SHIFTS and no NEEDS-REWRITE in the line-pinned set; needle-anchored rows (H1/H2/H3/H6/H7) are
string-anchored and self-heal — re-count at seat HEAD per intake-greps-govern.

### T9a per-brief verdict

**NOT dispatch-ready.** P3/P4/P5 FAIL — chain unlanded (T2/T3/T6b/T7/T8 all absent;
`p9_counted_scene_mint(5)` = 0; H4/H5 anchors 0/0; cap 256; `title_scene_instance` = 0). Verdict:
**apply-anchors-doc-first** — this anchors doc is the deliverable; the T9a seat does not dispatch
until (a) the chain lands (T2 → T3 → T6b → T7 → T8, per wake-pack rows 4–6 + t78 §3 dep-graph) and
(b) the P-rows above re-verify green at the new HEAD. Do NOT re-type the brief from paper.

## T9b — `docs/p3-t9b-seat-brief-1.md` (`2c22284`)

### §3 precondition rows — observed @HEAD `5778584`

| # | blocker | command (verbatim) | observed | verdict |
|---|---|---|---|---|
| P1 | 286 pump-flip CODE landed | `git grep -nE 'pso_input_pump_live[[:space:]]*=[[:space:]]*1' HEAD -- host/` | **0 sites** | FAILS-AT-HEAD — CODE-GATED; seat does not start (sole flipper = 286 CODE seat; never driver-side pump). Not an anchor defect. |
| P2 | T9a landed (walk armed on structure) | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -cF 'new TAdSelectGameModeGC(tl_01);'`; HG3.290 block present in test | **0**; HG3.290: **0** | FAILS-AT-HEAD — T9a unlanded. STOP-branch A stands (t9-consolidate branch B). |
| P3 | T9a chain marker | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -c 'p9_counted_scene_mint(5)'` | **0** | CONSISTENT-AT-HEAD — T9a unlanded; post-T9a expectation is 0 (promoted), so 0 is inconclusive — cannot distinguish "promoted" from "never minted". Not re-typeable from paper. |
| P4 | T6b landed (serial continuity, cite-only) | t9-consolidate (`334e77e`) §4 row-3 hg3 truth grep: `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep 'CHECK(' \| grep -vc '^[[:space:]]*#'` | **63** (label 64) | FAILS-AT-HEAD — T6b unlanded (expected ≥85 at T6b land; full serial illustrative 108/109 post-T9a). Whole serial unlanded — not an anchor defect. |
| P5 | k4 serial continuity (cite-only) | §5 block: `git show HEAD:docs/p3-t4-synth-1.md \| grep -E 'k4\|SG-3\|golden'`; `git show HEAD:docs/p3-t5-capture-1.md \| grep -E 'N=121\|anchor\|wrap\|double-run\|golden\|k4'`; `git show HEAD:host/gx/dl/gx_title_driver.cpp \| grep -c 'CHECK('` | receipt docs **ABSENT** (see § k4 below); `gx_title_driver.cpp` **ABSENT** | **NEEDS-REWRITE** — corrected command inline: **none possible** — receipts unresolvable; STOP-not-fabricate (do NOT re-type k4 from paper; re-verify at T4/T5 landing, k4 pinned at T4/T5 receipts per `3818bf5` §1–§2) |
| P6 | 285/286 papers landed | `git merge-base --is-ancestor 229ec69 HEAD && git merge-base --is-ancestor 056129a HEAD` | **YES / YES** | PASSES-AS-IS (n286=8 pinned, C1 CLOSED) |
| P7 | v8+v9 batch landed | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -c 'W3\|H3'` region reads; `hg3_trial_test.cpp` NOT in v8 surface; v9 vi-harness overlap | v8 LANDED (waiver 93f0e5fa; seam H3 carrier present at `:53`); v9 vi-harness **ABSENT** (`vi_branch.mk` not in tree) | PARTIAL — v8 PASSES-AS-IS; v9 unlanded ⇒ overlap row PARTIAL (seat-time, verify at seat) |
| P8 | waiver header landed state | `git cat-file blob HEAD:build/waivers/pso_assert_waivers.h \| shasum -a 256` | `93f0e5fa…` | PASSES-AS-IS (post-v8; brief's authoring-state `d4382fcd…` row is STALE — C6/FLAG grammar) |
| P9 | driver 42 MUST-NOT | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | **42** | PASSES-AS-IS |
| P10 | hg3 intake re-grep | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` | **64 naive / 63 truth** | PASSES-AS-IS (intake baseline identical to authoring state — 64 label; re-grep governs) |
| P11 | submodule pin | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | PASSES-AS-IS |
| P12 | needle inventory before typing | typed-old-side re-grep at cited line; `{97}`≥1 / `{95}`==0 / `0x20000000`==0 (`6c16996` §3c) | `{97}` not present (T9b unlanded — expected 0); `{95}` == **0** ✓; `0x20000000` present at `host/input/input_state.cpp:13` (era-data mask constant in the input seat, NOT the E-2 wrong form — note, not a fail) | seat-time / inconclusive at HEAD — not verifiable before T9b types |
| P13 | HG3 block-id collision scan | intake scan vs landed T6b/T7/T8/T9a block ids | max landed block **HG3.284l** (T6b/T7/T8/T9a all absent) | PASSES-trivially — nothing landed to collide (seat-time re-scan still required at dispatch) |

### Line-pinned cites — T9b

| cite | @HEAD `5778584` | verdict |
|---|---|---|
| `gen_ladder9_trial.py:133` (S11 host face — `open_time_set_scene`) | line 133 = `("open_time_set_scene", "void TAdMultiChgGameModeGC::open_time_set_scene() {",` — exact | PASSES-AS-IS |
| `hg3_trial_test.cpp:159` (S11 host face — call site) | line 159 = `    TAdMultiChgGameModeGC::open_time_set_scene();` — exact | PASSES-AS-IS |
| prelude `:66` (S11 host face — `static void open_time_set_scene();`) | line 66 = `    static void open_time_set_scene();` — exact | PASSES-AS-IS |
| `hg3_trial_seam.cpp:53` (H3 v8 carrier line — line-disjoint vs seam counter appends) | line 53 = `extern "C" void *mem_alloc(u32);   /* H3 (v8): … */` — exact | PASSES-AS-IS |
| era `TAdSelectGameModeGC::run_task()` `:62-85` / `TAdSelectCurGC::run_task()` `:125-192` @`8369a016f` | era — object-level @pin, host drift does not move it | PASSES-AS-IS (era) |

No SHIFTS in the line-pinned set; needle-anchored rows self-heal (re-count at seat HEAD).

### T9b per-brief verdict

**NOT dispatch-ready.** P1/P2/P3/P4 FAIL — CODE-GATED (pump flip 0); T9a unlanded (case5 arm 0,
HG3.290 absent); T6b unlanded (hg3 truth 63 < 85). P5 is unresolvable (receipt docs ABSENT).
Verdict: **apply-anchors-doc-first** — this anchors doc is the deliverable; T9b does not dispatch
until the 286 CODE flip lands, T9a lands (P3/P2 green), the serial reaches T6b-land truth ≥85, and
the k4 receipts resolve. Do NOT re-type the brief from paper.

## Synth-epi presence (STOP-not-fabricate rows) — @HEAD `5778584`

`ls host/bringup/local_assets/epi_*.gvm host/bringup/local_assets/epi_*.slices.json host/bringup/local_assets/epi_addrawlinetask_synth.prs | wc -l` → **15**. The 15 staged artifacts still match HEAD ls exactly:

7 `epi_*.gvm`: `epi_f128_ray_synth.gvm` · `epi_f256_ad_eng_synth.gvm` · `epi_f256_ad_pic_2_synth.gvm` · `epi_f256_backtext_synth.gvm` · `epi_f256_player_tex_eng_synth.gvm` · `epi_f256_selectgamen_a_eng_synth.gvm` · `epi_f512_midashi_eng_synth.gvm`
7 `epi_*.slices.json`: `epi_f128_ray_synth.slices.json` · `epi_f256_ad_eng_synth.slices.json` · `epi_f256_ad_pic_2_synth.slices.json` · `epi_f256_backtext_synth.slices.json` · `epi_f256_player_tex_eng_synth.slices.json` · `epi_f256_selectgamen_a_eng_synth.slices.json` · `epi_f512_midashi_eng_synth.slices.json`
1 `epi_addrawlinetask_synth.prs`

**STOP-not-fabricate stands**: all 15 present; regeneration ONLY via the synth-epi §4 doc-fenced
script into local_assets; fourfold NOT-era labeling preserved; no substitute bytes ever typed in-seat.

## k4 serial-continuity rows (cite-only) — @HEAD `5778584`

Referenced receipt docs — **NOT resolvable**:

- `docs/p3-t4-synth-1.md` — ABSENT (no commit ever added it; only `p3-t4-synth-presheet-2.md` exists).
- `docs/p3-t5-capture-1.md` — ABSENT (no commit ever added it).
- `host/gx/dl/gx_title_driver.cpp` — ABSENT (T4/T5 unlanded).

Referenced checklist docs — resolvable, cite-only:

- `docs/p3-t45-consolidate-1.md` (`3818bf5`) — resolvable; §1–§2 carry the k4 figure grammar
  (T4: k4 = 11 or 12 from RECEIPT, never paper; T5 terminal: T4 figure + 1–2 envelope, pinned at
  T5 receipt; T7/T8/T9a/T9b move k4 ZERO — any drift = branch F).
- `docs/p3-t9-consolidate-1.md` (`334e77e`) — resolvable; §4 row-4 k4 cite-only command
  (`git show HEAD:host/gx/dl/gx_title_driver.cpp | grep -c 'CHECK('`) unrunnable at this HEAD.

Corrected command inline: **none** — k4 cannot be verified until T4/T5 land. Do NOT substitute a
paper figure; k4 is pinned at the T4/T5 landing receipts.

## Drift + PARTIAL disclosure

Write-step HEAD `4cdf20b` → drift to `5778584` (write-step `08a9ab2`; `git diff --stat 4cdf20b..HEAD
-- host/` EMPTY throughout) via 7 docs-only sibling commits (`3150a1e` P3-A3FIX-ABSOLUTES-1,
`b8ff685` P3-T4-ARM-1, `08a9ab2` P3-T5-ARM-1, `e3ca6f3` P3-RC-T2-POST-LAND-ANCHORS-1, `cd433df`
P3-BK-T6A-POST-LAND-ANCHORS-1, `3bbe762` P3-STATUS-9, `5778584` P3-README-STATUS-2); every host cite
re-verified at the final HEAD.
0-dirt re-check: only untracked build/ dirs + sibling-owned untracked docs (`p3-bk-t6a-post-land-anchors-1.md`,
`p3-rc-t2-post-land-anchors-1.md`, `p3-t4-arm-1.md`, `p3-t5-arm-1.md`) + scratch/ present — no ` M` rows.
All cited shas `merge-base --is-ancestor` YES same-turn at the final HEAD (`76ec006` `2c22284` `f693125`
`457a1a7` `85f0124` `334e77e` `3818bf5` `7940732` `229ec69` `056129a` `6c16996` `7329b6c`);
`93f0e5fa`/`d4382fcd` disclosed as waiver-LAW/content values, not repo objects. HARD CAP: this doc is
the deliverable; no dispatch, no typing past the STOP branches. No -A, no amend, no push, no kanban,
no builds; Scott Lowry identity; disc paths never printed; local_assets path-class only.

*Claims==stat: docs/p3-t9-post-land-anchors-1.md*
