# P3-T23-INTAKE-1 — T2+T3 intake freshness: dual-baseline drift table, meter/canary reconciliation, merged seat cards (zero-build)

Card p3-t23-intake-1 (prior lane on this path died pre-landing; salvage check same-turn:
`git ls-files` + worktree absent, complete-from-zero disclosed). Authored at pso-metal HEAD
`68f3fe9` (`git rev-parse` same-turn; `git log 4666f92..HEAD -- <T2/T3 host files>` = **empty**
— band since T2 §9 typing is docs-only, so every §9.3 count carries verbatim to HEAD).
Submodule READ-ONLY detached `8369a016f` (gitlink untouched; era/tip reads object-level
`git show <pin>:<path>` THIS turn; `6b38b53837` = citation pin only). **426-5 checked: NOT
landed** (`git ls-files` zero hits) — the merge-order authority for v7b wave-2 rows is still
pending; rows below cite the law, seat re-anchors against 426-5-as-landed.
Read IN FULL this turn: t2-presheet §9 (sole T2 authority), t3-presheet-1, repin-426-4 §1-2
(+§3/§4/§6 for wave-2 zones), 285flip-1, meter-ledger-1 §1/§5 + errata, landplan-1
§1.2 EV rows/§1.1/§2/§5/§6, swapin-1 §3. The 13 dirty v6/v7 files: never read — file-level
`git diff --numstat` machine counts only (set-equal to the 4b0f284 datum; no new dirt rows
this turn). ZERO-BUILD: no make/test/preview, no seat, no `build/**` write. Disc paths never
printed; local_assets path-class names only.

## 1 — Per-file drift table (T2+T3 hunk set). Col A = vs CURRENT committed HEAD `68f3fe9`
(all counts `git show HEAD:<path> | grep -cF` THIS turn). Col B = vs dirty working-tree state.
Rows marked **[re-anchor]** = v7/v7b typed hunks land between sheet-typing and seat-time
⇒ seat-time re-anchor per 426-5 merge order (426-5 absent ⇒ v7 batch = dirty 13 + 426-4
typed set lands first; v7b wave-2 retypes land with it or as its successor).

| file | hunk rows | A: needles vs HEAD `68f3fe9` | B: vs dirty state |
|---|---|---|---|
| `host/bringup/gen_ladder9_trial.py` | T2 H1a/H1b · T3 H1/H2 | `chs2` **[post-v5]** text **1** (old `…_8001ED80.cpp` text **0** — v5 rename landed; T3-as-written H1 needle STALE, must adopt §9.3 form) · S8-comment **1** (`:122`) · `"tts"` key absent (append safe) | clean (= HEAD). v7b touches NO gen_ladder9 row (v7 §4 ran it rc=0 unedited) |
| `host/bringup/include/ladder9_trial_prelude.h` | T2 H2 · T3 H4/H5 | H2 `pso_system_card_filename` **1** (`:130`) · H4 `struct TTitleScene : TObject {` + ctor line **1/1** (`:99-100`) · H5 extern line **1** (`:162`) · **wave-2 land zone `:107` SystemSaveData** (P6/P7c/P8a/P8b retype target; struct def sits `:127` — AFTER the `:107` use = the RED) | clean (= HEAD). **[re-anchor]** v7b wave-2 retypes `:107` — lands BETWEEN T3 H4 (`:99-100`) and H5 (`:162`), and shifts T2 H2's `:130` line (text survives) |
| `host/bringup/include/ladder7_run_prelude.h` | T3 H3 | member pair `u32 m_flags; TObject *m_prev, *m_down, *m_next;` **1** — at `:195` (sheet cite `:199-200` drifted −4 via v5 S23 include; text-authoritative) | clean (= HEAD). **[re-anchor]** v7 **S3** retypes `:52-55` (`struct Vec` block → shim include; block byte-present at `:53-54` this turn) — same file, above T3's carrier; shim pair `dolphin/mtx{.h,/GeoTypes.h}` new files ride v7 batch |
| `host/bringup/ladder7_seam.cpp` | T3 §2.2 (`suspend_update` def next to `TObject::run_tasks`) | def at `:148` ✓ (sheet cite holds) | clean. **[re-anchor]** wave-2 **P9a** retypes `:184` (`clear_shadow_pass_request` decl mismatch) — same file, 36 lines below T3's insert |
| `host/bringup/hg3_trial_seam.cpp` | T2 H3a/H3b · T3 H6-H10 | H3a `int g9_tail_calls[6];` **1** (`:44`) · H3b `P9_LD(23…)+P9_RL(23…)` **1** (`:136`) · H6 g9_log[256] **1** (`:28`) · H7 counters **1** (`:41`) · H8 ctor shell **1** (`:182`) · H9 set_language **1** (`:186`) · H10 apply_bgm **1** (`:185`) | clean (= HEAD). T2 H3a and T3 §3.1 share the `:44` anchor (EV-5): T3 block stacks below T2's `g9_t2_*` counters; text needle survives. 285flip H5 edits seam `:177` COMMENT only — lands after T3 in rd-seq order; no needle overlap |
| `host/bringup/hg3_trial_test.cpp` | T2 ZERO-edit · T3 T-a/b/c/d | T-a **1** (`:220`) · T-b **1** (`:416`) · T-c **1** (`:437`) · T-d **1** (`:443`) · naive `CHECK(` = **64** = truth **63** (#define at `:28`) · `title_scene_instance` refs in `host/**` = **0** (EV-4 link gap live) | clean (= HEAD) |
| `host/bringup/bringup.mk` | T2 §9.6 (one prereq pair on hg3_trial_test link rule) | needle `$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o` **1** (`:585`) | **DIRTY** (11+/8−, v7 retype baseline; contents never read). **[re-anchor]** — seat applies to post-v7-landing bytes, needle-not-line |
| `host/bringup/prs_support.cpp` | T2 §9.1 dependency (no edit) | `s32 pso_bringup_run_prs` **1** ✓ | clean |
| `host/bringup/hg3_heap_supply.cpp` | — (285flip zone; T3 seam-neighbor, no T2/T3 hunk) | n/a | clean — 285's H2/H3/H4 land here AFTER T3 (rd-seq order); T3's seam deletes never reach it |
| `include/types.h` (bringup) | — | no hunk; T2/T3 add no types (285flip's same law: existing typedefs suffice) | **DIRTY** (1/1) — v7 batch owns; collision detector = if v7b's types change breaks `f32` binding, both seats fail loud at compile |

Net: **all 21 T2+T3 needles count==1 at HEAD except T3 H1's as-written `chs2` text (0)**;
drift since typing is line-cite rot only (`:199→:195`), never text. Three **[re-anchor]**
rows + bringup.mk = the v7/v7b landing surface.

## 2 — Meter + canary reconciliation

- **T2 adds ZERO CHECKs — machine-confirmed, ledger row correct.** T2's file set never edits
  `hg3_trial_test.cpp` (H4 zero-edit); the `CHECK` macro is test-TU-local (`:28` #define) and
  no T2 hunk lives in that TU; loader body (§9.1) emits printf receipts only. Meter stays
  **63/63 (label 64)** at T2 landing. This restates the ledger correction as an intake
  assertion: any T2-receipt `grep` ≠ 64 = collision detector fired, not meter growth.
- **T3 meter: ledger/sheet claim +3; T3's OWN typed T-d block contains 4 CHECK call-sites**
  (282a golden, 282b counted-leg args, 282c wrong-parent canary, 282d NULL-parent canary —
  `sed '/### 2.5/,/### 3.1/p' | grep -c 'CHECK('` = **4** this turn). T-a/b/c retargets add
  none (sheet agrees). So typed-verbatim landing = truth **63→67, label 64→68**, not the
  claimed 67. Ledger §1 row / §2 row-5 / §5 card / C2 and rd-seq §2 trajectory inherit the −1.
  Per ledger's own law **intake greps govern**: T3 seat types the block verbatim (four legs,
  two of them teeth-bearing canaries — dropping 282b is a behavior change, not a typo fix),
  receipt states the grep figure, and this doc is the correction record (delta claims
  downstream shift +1: 285flip card "66+n286" basis was already superseded by the ledger
  errata's +6 line; its numbers inherit this finding too — 285 seat re-greps regardless).
  Alternative (merge 282b into 282a) = owner/seat call, NOT intake-side retype (landplan
  stop-law: never edit gates blind).
- **Canary id space — no collisions.** HEAD `gx_menu_driver.cpp:57` `RB_CANARY_MAX = 7`
  (machine-read). rb-integration (3ba229c) §4 map: CA-A3-2 = id 8 at E1 (7→8); R-c CA-R1..4
  shift 8-11→9-12; final max 12. T2/T3 consume **zero** ids from that space: T2 receipts are
  printf lines; T3's 282c/282d are in-process planted-mint CHECK canaries in the hg3 zone
  (rd4 zero-pin promise holds — T3 edits no `RB_CANARY_MAX`/`gx_menu*`/`gx_logo_driver`/
  `preview.sh`). T3's note tags (`x:chr-sel-reset`, `x:ene-reset`, `x:title-view`,
  `x:part-ctrl`, `x:title-fadein`, `x:title-irtc`) = 0 hits repo-wide today (fresh, safe);
  `x:bgm` reuse is by design; `x:title-ctor` retires with its only emitter (seam `:182`).
  Env namespace: T2's `GX_TITLE_*` rows landplan §4 ledgered unique; `GX_TITLE` 0 hits in
  `host/bringup/` at HEAD (no premature user).

## 3 — EV-1 / EV-2 / EV-4 status (landplan §1.2)

- **EV-1 (v5-regen vs needles): DISCHARGED except T3 H1.** v5 landed (581c3ea); T2 §9.3
  re-count carried to HEAD verbatim (§1 above); T3's H1 old-text needle = 0 → adopt
  [post-v5] form at seat.
- **EV-2 (#429 body rewrites): FOLDED, re-verified at tip THIS turn.**
  `git show 8369a016f:src/pso/ui/frontend/TTitleScene.cpp` body `:376-383` =
  `update_menu_cursor();` bare (T2 §9.2 retype correct); 21-name texlist / filename table /
  lobby table zero-diff pin↔tip (per §9.2, still cited as machine-proof). T3's ctor
  must_contain lines are era-text signature needles — line-independent (sheet §0 [tip] flag
  ctor :336→:321; text unchanged).
- **EV-4 (`title_scene_instance` dedup): T2 def STILL first-lander; T3 STILL carries the
  drop.** `git grep title_scene_instance HEAD -- host/**` = 0 → T2's added def row is still
  required (link gap live); landplan §1.1 order (T2 before T3) unchanged → T2 owns; T3 intake
  deletes its §2.1 def emission `"TTitleScene *title_scene_instance;"` (KEEPS
  `lobby_game_mode_state` + `multi_chr_select_slot_chosen` rows — those are T3-original, no
  dedup). Era def byte-identical pin `:219` ↔ tip `:208` (both grepped this turn). Double-def
  failure mode = link error (loud, cheap) — T3 stop-(c) grammar.

## 4 — Merged seat cards (ledger §5 3-line format; truth=printf, label=grep)

- **T2** (preconditions: v7 batch landed GREEN incl. wave-2 (v7b) through P6/P7c/P8a/P8b —
  hg3_trial units are the RED ones; a3-fix landed; both touch zero T2 files except
  bringup.mk/waiver zone → re-anchor there): @intake grep hg3 == 64 (truth 63) Δ0, menu per
  intake grep (13 if R-c unlanded per landplan §1.1 order; ledger §5 card assumed post-R-c 14 —
  C3; T2 is Δ0 either way), driver 42; waiver pin = **`93f0e5fa…`** (C6: grep the landed
  header sha, never the sheet's `d4382fcd` constant). MUST NOT: c5dbc75d/d5ede9bb/0da56e92
  trio, L9S2_*, supply goldens, gitlink@8369a016f, `hg3_trial_test.cpp` byte-identical
  (vectors :118/:395), zero CHECK adds (§2). MAY (legit moves): `ladder9_trial_glue.cpp`
  regen manifest+fnv (gen edited — fail-loud re-cert, AGENTS §2), gen: print count +1,
  bringup.mk `:585` one prereq pair (post-v7 bytes), seam TU hash.
- **T3** (preconditions: T2 landed (H1/H2 stack order + EV-4 def-drop duty); v7b landed
  (ladder7_run_prelude.h S3 + `:107` SystemSaveData retype + ladder7_seam.cpp P9a all precede
  T3's inserts in-file); EV-3 `TUnk_804EE470` tip-rename decision taken at intake — pin-flag
  the `ttex` child slice vs retype to successor family, per T3 stop-(d)): @intake grep hg3 ==
  64 (truth 63) → land **grep == 68 (truth 67; +4 per §2 correction, NOT the sheet's 67)**;
  menu Δ0 per intake grep; g9_log cap 256→512 (H6). MUST NOT: gx_logo_driver/gx_menu*/
  preview.sh/RB_CANARY_MAX (rd4 promise intact), double-define `title_scene_instance`
  (EV-4 drop row), note-vector byte-identity outside ctor legs, gitlink. MAY (legit moves):
  glue regen manifest+fnv, 3 witness-text retargets (279a/281e-b/281f, semantics preserved),
  `g9_title_ctor`/`g9_title_parent_is_tl_01` flags retired, `x:title-ctor` tag retired,
  `apply_bgm_col_ctrl` arg capture (counter/note stable), ladder7_run_prelude.h carrier gain
  (behavior-quiet — no existing path constructs through parent-taking base outside title
  mints; sheet verified), T-d `SystemSaveData` local follows v7b's landed carrier shape
  (rename-adaptive, never re-typed blind).

## 5 — Top-3 collision risks + stops

1. **v7b wave-2 lands inside T3's edit files** (prelude `:107`, ladder7 files, bringup.mk):
   the shape of the landed `SystemSaveData` carrier (rename/move/forward-decl) is unknown
   until 426-5 lands; T3's T-d block declares `static SystemSaveData t3_payload;` +
   `t3_payload.language = 1` against TODAY's struct at `:127`. STOP: T3 never types before
   v7b-green; at seat, re-anchor T-d + H4/H5 against post-v7b bytes (needle text, not
   lines); if v7b renamed the type, the block follows the rename — that's retype-by-name,
   not gate-editing. (426-5 merge order governs.)
2. **T3 meter truth-vs-claim (67 vs 68 label)** — a seat asserting the sheet's `grep==67`
   against a typed-verbatim 4-CHECK block produces a false collision STOP on its own
   receipt. Mitigated by §2: intake grep figure governs; receipt states delta `+4` and
   cites this doc as correction. If owner instead elects block-merge (282b into 282a),
   that's a disclosed sheet errata, same turn, before typing.
3. **EV-4 double-def / stack-order rot on shared needles** (gen `chs2`+S8, seam `:44`):
   T2-first law + intake grep before each insert (T3 §5c duty): `tts` key present ⇒ skip
   duplicate SRC row; S8-comment still count==1 ⇒ T3 block lands below T2's inserted block;
   `title_scene_instance` def present in glue ⇒ delete T3's row. Failure modes are loud
   (duplicate text match at apply = fail-loud applier; double symbol = link error).

Standing stops: T2 stops 1-7 (§9 folded) + T3 stops a-f — unchanged and governing; any
byte-green suite drift ⇒ revert (census §5.4); any pin in ledger §4 UNMOVED column moved ⇒
collision STOP; walk-end/bound gate fail on real bytes ⇒ stop-6 (T2 G4 §9.4 law:
`bound == min(21, count)`, synth ⇒ 1 + banner `SYNTHETIC title supply — NOT era art`).

## 6 — NOT typable blind (plainly)

- T3's H1 SRC `chs2` needle as written in the landed sheet (count 0 at HEAD) — [post-v5]
  text from T2 §9.3 is the live needle.
- Any line-number application in `ladder7_run_prelude.h` (:199-200 cite → live :195) or in
  `ladder9_trial_prelude.h` around `:107`/`:127` until v7b lands — text needles only, and
  even those re-grepped at seat.
- T-d's `SystemSaveData` member grammar (v7b outcome), EV-3 `TUnk_804EE470` successor
  mapping (tip rename is real: TTitleLogo family), waiver sha (intake grep, C6), menu meter
  figure (intake grep, C3), and T3's landing CHECK absolute (intake grep = baseline+4, §2).
- Nothing here needs disc bytes: T2 E2-synth is legitimate per landplan stop-1 refinement
  (rows 7-9), T3 needs zero supply (census §5.1/5.2 do not gate it). Real `Title_eng` arrival
  re-anchors T2 G3/G4 legs at E2 only — not the typing.

Discipline: zero builds, zero launches, zero disc reads; submodule checkout+gitlink
untouched @8369a016f; 13 dirty files never read (numstat names/counts only); all host counts
via `git show HEAD:<path> | grep` same-turn; disc paths never printed; local_assets
path-class only; own-path add exactly docs/p3-t23-intake-1.md; no -A, no amend, no push;
no kanban; Scott Lowry identity.
Claims==stat: docs/p3-t23-intake-1.md
