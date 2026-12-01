# P3-T9A-INTAKE-1 — T9a seat intake card (mode-select structural walk, synth-epi pair): ledger §5 3-line format, verified counts @HEAD, pin table, collision row vs live v8+v9 batch, queue position (2026-12-01)

Zero-build intake lane (card t9a-intake). Repo HEAD `718b545` verified same-turn (`git rev-parse`);
submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` same-turn (`git ls-tree HEAD
external/pso-decomp`; checkout never read). Sheets consumed IN FULL this turn: p3-t9a-presheet-1
(landed `7940732`, ancestor verified), p3-t9-census-1, p3-synth-epi-1, p3-meter-ledger-1 §0/§4/§5 +
ERRATA-1/2/3/4 (`9bb3ee6`), p3-morning-pack-1 §7.4/§8, p3-repin-426-6 §6/§7, p3-repin-426-6-seat-stop-1
§3, p3-t45b-intake-1 (card grammar). Completes card coverage for the §8 ladder (a3fix `dd560ff`,
rc `022845b`, t23 `8fd4047`, brandknob `2897ed4`, t6a `69aa327`, t45 `bfa03cd`, t45b `01508f3`, v8 =
426-6 itself). All host reads via `git show HEAD:<path>` — dirty tree never read. Discipline: zero
builds, zero launches, zero gens, zero era reads this lane, zero disc reads; disc paths never
printed; local_assets path-class names only; no -A, no amend, no push, no kanban; Scott Lowry
identity; 13 dirty v6-baseline files untouched.

## 1. LIVE-VERIFIED INTAKE FACTS @HEAD `718b545` (this turn; `git show HEAD:` content)

| Meter / marker | @HEAD now | Law / significance |
|---|---|---|
| hg3_trial | **truth 63 / label 64** | call-site grep `grep "CHECK(" \| grep -vc '^\s*#'` = 63; naive `grep -c` = 64; one `#define` decl line = label+1 (ledger §0) |
| menu | file-grep 8 (NOT the meter) | meter = run.sh printf 13/13 today; **14/14 expected at T9a landing** (R-c §8 row 3 +1; C3) |
| driver | naive grep **42** | `gx_logo_driver.cpp`; 42 stays 42 (C5) |
| g9_log cap | **256** (`hg3_trial_seam.cpp:28-29`) | T3-UNLANDED marker; seat requires 512 |
| `p9_counted_scene_mint(5)` in gen | **0** | T8c-UNLANDED marker (H3/H9 promote target; also `g9_scene_mint` in test = 0) |
| waiver header @HEAD | sha256 `d4382fcd0659…` | committed header still old pin; v8 lands `93f0e5fa` in its one disclosed commit (C6 + ERRATA-4 §F); post-v8 seats grep `93f0e5fa`, never either-move by this lane |
| H1/H2/H6/H7 needles | count **1** each | gen `chs2` line · S8 comment line · seam `int g9_tail_calls[6];` · `s32 TLanguage::set_language(s8 lang)` — all re-verified this turn |
| H4/H5 [after-T3] quote anchors | **0** / **0** | `TParticleCtrl *create_particle_controller(…)` prelude / `TObject(TObject *parent) : m_up(parent) {}` ladder7-run prelude — expected-absent pre-T3; count==1 REQUIRED at seat HEAD (presheet §2 law) |
| probe tuple needle (`"game_mode_scene_instance = new TAdTrialAgreementGC(tl_01);",`) | count **1** | H3 appends case5 line to this tuple |
| synth-epi artifacts (local_assets path-class) | **15/15 present** | 7 `epi_*.gvm` + 7 sidecars + `epi_addrawlinetask_synth.prs` — staged walkable supply (synth-epi §2/§4) |
| T9a presheet | landed `7940732`, ancestor of HEAD | blueprint governs hunks/gates/stops |

**Queue-arithmetic expectation (ILLUSTRATIVE — deltas authoritative, intake greps govern):** T9a
lands only after v7/v8 + T3 + 285/286 + T6b + T7 + T8 seats (none in HEAD content yet: truth 63,
cap 256, mint(5)=0). Serial from 63: T3 +4 → 67 (label 68); 285 +6 → 73; 286 +n286(=8, pinned C1
CLOSED `056129a`) → 81; T6b +4 → 85; T7 +10 → 95; T8 +8 → **103 truth / 104 label intake**;
T9a **+5 → 108 truth / 109 label** (ledger §2 row 15 + ERRATA-1/2/3 recomputed with ERRATA-3 +4;
routing of unnumbered seats shifts absolutes — §8 has no T6b/T7/T8/285/286 rows, ERRATA-4 §D
grammar: "if routed before, absolutes shift, deltas hold, receipt states grep figure"). **The
post-v8/post-chain re-grep at seat HEAD is a disclosed seat duty** (stop-3-class law; this card's
absolutes are estimates).

## 2. CARD — T9a seat (ledger §5 3-line paste block)

```
T9a @intake: [post-v7][after-T8] re-anchor ALL presheet §2 hunks + re-grep at seat HEAD post-v8/
  post-chain (call-site grep `grep "CHECK(" | grep -vc '^\s*#'` = truth, naive = truth+1; @718b545
  live 63/64; expected intake = post-T8 landing truth — illustrative serial 103/104, see §1);
  land = intake +5 (G-1/G-2/G-3 + SM-C1/SM-C2; H9 retarget adds ZERO); menu 14/14 printf; driver
  42; frames 24/24·exit 37/37·settled 25/25 — all Δ0 at landing; g9_log cap 512 + count==1
  `p9_counted_scene_mint(5)` REQUIRED as chain-landed markers; glue regen manifest + fnv MOVE.
MUST NOT: §4 pin table — gitlink 8369a016f (bump = row B only), c5dbc75d/18011B + d5ede9bb/29799B +
  0da56e92/12082B trio, L9 fnvs, supply goldens, synth-epi artifact fnvs; waiver law: landing
  93f0e5fa ONLY (any other move needs Scott's explicit OK); L9S2_*; a3-fix files; run.sh/
  preview.sh/gx_dl.mk/any mk row; host/input/**, host/gx/** (incl. v9 vi harness zone); any color/
  pixel value; any 286 arm; AdDrawLineTask.prs through any GVM/GVRT walk; TAdStorySelectGC or
  _802C4748 naming.
MAY: presheet §2 five files ONLY — gen_ladder9_trial.py, include/ladder9_trial_prelude.h,
  include/ladder7_run_prelude.h, hg3_trial_seam.cpp, hg3_trial_test.cpp; glue fnv (fail-loud drift
  guard re-cert); T8c G-8 case5 leg retarget H9 (ONLY expectation edit, disclosed); probe-tuple
  append; new g9 counters (`g9_reg_seq[256]`/`g9_reg_n`/`g9_smode_ctor`/`g9_dl_ctrl_fires`).
```

## 3. Numbered stops (any ⇒ STOP that leg, receipt, never paper over)

1. Chain unlanded at intake — v7/v8 uncommitted, linked probe (426-6 §5) not green, g9_log cap
   still 256, or T6b/T7/T8 absent ⇒ seat does not start (presheet stop-1; stop-35; ERRATA-4 §E:
   baseline links NO pre-v8).
2. Any needle absent/ambiguous at seat HEAD ⇒ STOP that hunk, re-anchor from presheet §2 quotes
   (stop-2; [post-v7] duty on ALL needles — v7 set unknown-shape touched ladder9/ladder7 TUs).
3. `p9_counted_scene_mint(5)` count != 1 (T8c variant desugared) ⇒ STOP H3/H9, re-anchor case5 arm
   from era line `game_mode_scene_instance = new TAdSelectGameModeGC(tl_01);` (`_Scenes.cpp:340-342`
   @8369a016f) (presheet stop-4).
4. **synth-epi pair files absent** (any of the 15 staged artifacts missing at seat time) ⇒ STOP —
   never fabricate substitute bytes in-seat; regeneration ONLY via the doc-fenced synth-epi §4
   script into local_assets (path-class), fourfold NOT-era labeling preserved.
5. **Structural walk = ZERO pixel-law claims** (render-QA law): any color/pixel value typed,
   `draw_line_task_data` armed, or `AdDrawLineTask.prs` routed through a GVM/GVRT walk ⇒ STOP
   (presheet stop-6; census stop-2 — RelocatedFile data class; a3 HOLD; future wants V-bitrep
   `a3-convicted` rows ONLY).
6. H5 seq-hook drifts any byte-green suite ⇒ revert hook, census-pricing fallback (counted-stub
   shells + 9/10-note golden), disclose variant (presheet stop-5).
7. Any 286 arm / pump-flip attempt in T9a ⇒ STOP — 286 is T9b's precondition only (presheet §5);
   nav-on-cis vs back/confirm-on-physical-bank spread never collapsed (census stop-5).
8. Any §4 pin move (both waiver shas at their moment) ⇒ collision STOP, revert, report; waiver
   hash move beyond `93f0e5fa` requires Scott's explicit OK (supply §B law).
9. Cite to `TAdSelectGameModeGC_802C4748.*` or `TAdStorySelectGC` code/naming ⇒ STOP (stale
   [post-v5]; naming wall — owner footage ask settles which screen "episode select" means).
10. Any other byte-green suite drifts ⇒ revert that leg, report (presheet stop-8).

## 4. MUST NOT MOVE pins (ledger §4; collision STOP on any move)

composite `c5dbc75d…`/**18011 B** · capture `d5ede9bb…`/**29799 B** · canvas `0da56e92…`/**12082 B** ·
submodule gitlink `8369a016f` (verified this turn; bump = §8 row B only, HELD until #432
land-or-die `0e04f03`) · **waiver law: only move allowed = v8's landing of `93f0e5fa`; any other
hash move needs Scott's explicit OK** · L9-C2 `0x40CAE59E…` · L9-G1 pair `0xFC6DDD85…` · L9-H1
`0x0D55D692…` · L9-F1 `0x652A191B…`/`0x1228EAD3…` · L8-P3 `0x9361A125…`/`0x519212BF…` · supply
goldens sinbd `0x580CC3F5…` / hyouji_a `0x7818A36A…` / font `0xBD4DD1C8…` · `L9S2_*` macros ·
synth-epi artifact fnvs (15 staged files, §2 table of synth-epi) · run.sh 14×EXIT=0 · all
non-hg3/non-menu suite meters (ladder7 62, walk 26, input 17, prs 16, HG2 270, link 8, AV-1 10).

## 5. MAY MOVE rows (the legitimate-moves ledger §4 table, T9a-relevant subset)

`ladder9_trial_glue.cpp` regen manifest + fnv (gen edited ⇒ fail-loud drift guard re-certifies) ·
hg3_trial meter intake → intake+5 (additive; receipt states grep figure) · T8c G-8 case5 leg
witness retarget (counted-mint → REAL-ctor, H9 — ONLY expectation edit; T3 precedent) · probe
tuple append (S11/S12/S13 landed bodies extend, never rewrite) · L9-1 loud-arm roster: **Δ0**
(case5 already non-loud post-T8c; 21 stays 21).

## 6. Collision zone row vs the LIVE v8+v9 batch (surface: p3-repin-426-6 §6 + seat-stop-1 §3)

| v8+v9 batch surface | T9a surface (§2 five files) | verdict |
|---|---|---|
| `gen_ladder6_slices.py` (v7b G5–G7); REGEN glue×5 + pump manifest | `gen_ladder9_trial.py` | disjoint FILE |
| `ladder6_tex_prelude.h` R0 + G1–G4; `ladder5/6/7 prelude` mods | `include/ladder7_run_prelude.h` (H5 one-line ctor hook) | shared PRELUDE FAMILY, disjoint lines; H5 anchor is [after-T3] quote — re-anchor at seat |
| `hg3_trial_seam.cpp`: H3@:53 + W7@65/W3@169 | same FILE: H6 below post-T8 counter block (EV-5), H7 stacks after S16 | shared file, disjoint regions; needles `g9_tail_calls[6]`/:`set_language` count==1 @HEAD this turn; serial-after-v8 by queue |
| `hg3_walk_seam.cpp`, `hg3_heap_supply.cpp`, `ladder5/7_seam.cpp`, `ladder5/7_test.cpp` | none (T9a test edits land in `hg3_trial_test.cpp`; v8 Δ0 there) | disjoint |
| `pso_input.h` H4; **v9 mandate: `vi_era_harness.h:49` + `vi_branch_driver.c:41` retype** + probe errata (stop-1 §3); `input.mk:25-26` + `vi_branch.mk:48` rows | none — T9a opens NO `host/gx/**`, NO `host/input/**`, NO mk row | **disjoint** |
| 13 dirty v6 baseline files land in v8's ONE disclosed commit (waiver `93f0e5fa` rides) | never touched; waiver grep-not-own | disjoint |

**Verdict: NOT fully file-disjoint — exactly one shared file (`hg3_trial_seam.cpp`) plus disjoint
line regions in the ladder7-run prelude family; all overlaps are QUEUE-ORDERED, not concurrent
(T9a is [post-v7][after-T8], v8 = §8 row 1 lands first). The v8/v9 signature surface named in the
brief — ladder preludes/hg3 seams/pso_input.h/vi harness/mk rows/gen scripts — is disjoint from
T9a's except the trial-seam stacking zone, which EV-5 (stack-below) + intake re-anchor govern.**

## 7. Queue position row (§8 ladder)

**T9a is NOT in morning-pack §8 rows 1–9** (1 v8 · 2 a3-fix · 3 R-c · 4 T2 · 5 T3 · 6 brand-knob ·
7 T6a · 8 T4-synth-subset · 9 T5-capture; plus row 10 owner-eyeball, row B pin-bump). It is
**BANKED after row 9/10**: its gate chain (T6b→T7→T8, plus 285/286 flip seats) carries NO §8 row —
§8 governs the queue and stopped numbering at the title lane; per ERRATA-4 §D grammar the
unnumbered seats' routing shifts absolutes, deltas hold, intake greps govern. Legacy position =
§1 row 14 ("[post-v7][after-T8]", 2ev/cap3) — text stands per §7.1 (`7940732` receipt check);
§7.4 lists T9a **synth-walkable with NO owner supply** (structural walk on the synth-epi pair),
so no bytes/footage gate on this rung; only a3 V-bitrep row (zero color wants typed) and the
v7+T8 stack-after chain.

## 8. T9b / T9c gating notes

- **T9b** (1 ev, `hg3_trial_test.cpp` only): nav delay-6/period-1 + wrap-2,
  `wait_directions_released` gate golden, confirm mask-4, back mask-2 → state-8 store. Sole
  precondition = **286 pump-flip SEAT landed**: paper landed `056129a` (n286=8 pinned, C1 CLOSED)
  but the flip is NOT in HEAD content (truth 63 live; §8 carries no 286 row). Never armed by T9a
  (presheet §5 split line; stop-7 above).
- **T9c** (3 ev, new `host/gx/dl/**` modesel driver leg + `gx_dl.mk` + `preview.sh` rows): synth
  legs walkable NOW via the `GX_EPI_*` contract (synth-epi §5, 8 hooks + `GX_EPI_SYNTHETIC=1`
  gate; ctrl objects carry ZERO line prims by law); **GENUINE pixels owner-gated** — 8 supply
  arrivals (N1–N4 + 4 promotions, census §2; supply rows still 0/12) + footage ask (census §5
  settles the naming wall) + a3-fix landed (stop-6/census stop-6); G-1 count-9 → 12 retarget on
  arming `draw_line_task_data` is T9c's, pre-authorized (presheet OQ-5).

**Commit-step drift disclosure:** HEAD moved `718b545`→`85f0124` mid-lane via two doc-only sibling
commits (`c875abe` v9 sheet p3-repin-426-7, `85f0124` T9b intake card; `git diff --name-only` =
docs only, zero code delta) — every §1 grep above remains exact at commit HEAD; T9b sibling card's
queue arithmetic (post-T9a intake 108/109) corroborates §1 serial independently.

Discipline: zero builds, zero launches, zero gens, zero era reads (all facts via landed docs +
`git show HEAD:<path>` this turn); submodule checkout + gitlink untouched @`8369a016f`; 13 dirty
v6 files never read/touched; untracked `build/**` never read; disc paths never printed;
local_assets path-class names only, bytes never committed; own-path add exactly
docs/p3-t9a-intake-1.md; no -A, no amend, no push, no kanban; Scott Lowry identity.
*Claims==stat: docs/p3-t9a-intake-1.md*

## 9. ERRATA — P3-BACKHALF-RECONCILE-1 fold (append-only; needles "103 truth / 104 label intake"/"108 truth / 109 label" re-verified count==1 @HEAD `31c7042` this turn)

- **E6 (GO-scope clarification + chain-gap stamp):** this card's "GO" is a **typing/paper verdict**
  (§7: card complete, intake greps done) — never a start-now signal: execution sits on the same
  banked HOLD chain as T7/T8/T9b (`285→286 CODE→T6b→T7→T8a/b/c→T9a`, t78 §3), which carries no §8
  row. First gap in that chain at `31c7042`: **T6b intake card unlanded** (sibling owns
  `docs/p3-t6b-intake-1.md` — never opened/read by this lane) and pump_live still 0 (re-verified).
  §1 serial cross-check CLOSED: t9b §3 independently reproduces 108/109 post-T9a — t78 §2's
  88+n286-form terminal restated per E5 (t78 §8 fold); deltas agree across all three cards.
Claims==stat (this fold): docs/p3-t9a-intake-1.md (append-only, zero builds, gitlink untouched @`8369a016f`).
