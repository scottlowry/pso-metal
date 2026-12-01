# P3-T3-SEAT-BRIEF-1 — paste-ready seat brief for T3 (SEAT 4–5, morning-pack §8 row 5; pre-typed from HEAD `c620ec4`, ZERO-BUILD, 2026-12-01)

Purpose: seat 5 dispatches verbatim when unlocked — zero typing by integrator at wake.
Queue: v8+v9+v10 batch (row 1) → a3-fix (2) → R-c (3) → T2 (4) → **T3 (5, this brief)**.
Anchor pre-check `ca63288` ruled T3 CLEAR with 1 errata row (folded into the sheet as §8
SHIFT rows, `31c7042`); §7 errata E1–E8 landed `02ac575`; ERRATA-3/4 fix the meter delta to
**+4**. Per E8 seat-ready is **HOLD until t23 §4/§5 preconditions land** — at brief-authoring
HEAD `c620ec4` the batch (v8/v9 STOP datums `9c2bf21`/`807c1c5`) and T2 (brief `49c7d30`, seat
unrun) are BOTH unlanded, so every P-row below carries its live-observed state.
Discipline of this card: zero builds/launches/gens; committed reads `git show HEAD:<path>` only;
working tree never read (13 dirty v6 files + sibling v8 dirt as found); submodule gitlink
`8369a016f` untouched (verified `git ls-tree HEAD` same-turn); era reads object-level
`git show 8369a016f:<path>` only; disc paths never printed; local_assets path-class only;
own-path add exactly `docs/p3-t3-seat-brief-1.md`; no -A, no amend, no push, no kanban;
Scott Lowry identity.

## 1. Role line

**Build seat holder** (one seat at a time; every other lane zero-build). ONE commit (code +
landing receipt) **or** a stop-datum commit. Events **1 typ / cap 2** (sheet §5, morning-pack §8
row 5): type hunks → rebuild hg3_trial* → full run.sh (carrier gain recompiles all bringup
binaries in the same event). **HARD CAP 50 min seat wall-clock** → commit PARTIAL with explicit
NOT-seat-ready rows. Intake greps govern (ledger §0 law); Δ0 rows are landing-state-relative
(ERRATA-4 §E).

## 2. Read list (exact paths; governing sections; errata authority)

| order | doc (landing sha) | what governs |
|---|---|---|
| 1 | `docs/p3-t3-presheet-1.md` (596a5d0-era body + **§7 E1–E8 `02ac575`** + **§8 SHIFT rows `31c7042`**) | **SOLE T3 typing authority**: §1 hunk list H1–H10/T-a–T-d, §2/§3 typed code, §5 stops a–f, §6 T4-open-questions. **§7 E2/E3/E4 replacement needles = SOLE AUTHORITY for era regen needles — pre-errata `:152`/`:158` (`TUnk_804EE470` sig + `new TUnk_804EE470(tl_clipout);`) and `:160` (`TLobby::`-qualified `TScreenFadeIn` needle) are STRUCK, dead @`8369a016f` (0 hits tree-wide).** §8 SHIFT rows govern cite state. §3's `64→67`/`+3` claim STRUCK (ERRATA-3: +4). E5 witness/carrier updates govern over §2.3/§2.5 pin-era forms; E7 records EV-3 = RETYPE-to-successor (adopted, not re-decidable at seat). |
| 2 | `docs/p3-t23-intake-1.md` (`8fd4047`) | §2 meter truth (**T-d block = 4 CHECK call-sites**; land grep==68 / truth 67), §4 T3 card (preconditions, MUST-NOT/MAY), §5 **stop-1** (v7b-green before typing; T-d follows landed carrier shape), §6 NOT-typable-blind list. |
| 3 | `docs/p3-meter-ledger-1.md` (`31e274d`) §2 row 5 + §5 T3 card | as corrected by **ERRATA-3** (`b591551`) and **ERRATA-4 §B** (`9bb3ee6`): struck `66 (67)` rows → land **truth 67 / label 68**; g9_log 256→512 stays T3's; §C RB_CANARY_MAX 7→8→12 grammar; §E Δ0 landing-state-relative; §F waiver law (`93f0e5fa`-only-else-Scott-OK; @HEAD-d4382fcd pre-v8). |
| 4 | `docs/p3-morning-pack-1.md` §8 row 5 + **8-ERRATA** | queue order governs (rows 1–4 first, T3 after T2, shared-needle first-lander law); row 5 meter cell = `+4 per ERRATA-3 — land grep==68/truth 67; g9_log 256→512`; row B = pin bump HELD @`8369a016f` until #432 land-or-die. |
| 5 | `docs/p3-post-v8-anchor-precheck-1.md` (`ca63288`) §1 T3 tables + §2 seat 4–5 row | **CLEAR with 1 errata row; T-d stays v7b-green-gated**; 24 rows, 0 NEW broken (H1 pre-existing already ruled), 4 text-safe SHIFT (+5 prelude H5, +1 run_prelude H3, +1 E5(b) extern, H4 unmoved); E2/E3/E4 era needles count==1 @pin, immune to v8/v9. |
| 6 | `docs/p3-backhalf-reconcile-1.md` T3-adjacent rows | T4 row blocker B2 (T3 code unlanded), T6b row (`7329b6c` HOLD cites T3), §5 drift line: v9 STOP datum `807c1c5` = every "v8/v9+probe GREEN" precondition CONFIRMED-UNSATISFIED. |
| 7 | `docs/p3-t2-presheet-1.md` §9.3 + `docs/p3-t2-seat-brief-1.md` (`49c7d30`) | `chs2` [post-v5] live needle (H1 adopted form); T2 landed-shape reference for EV-4 dedup + `g9_t2_` counter stack state. |
| 8 | `AGENTS.md` §2 | fail-loud glue regen manifest+fnv re-cert law (gen edited ⇒ NOT a collision). |

## 3. Preconditions — verify FIRST at seat HEAD, in order (all `git show HEAD:`; working tree never read)

| # | check | exact command | PASS at seat-5 wake | observed @`c620ec4` | FAIL branch |
|---|---|---|---|---|---|
| P1 | submodule pin | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca…975` | ✅ same | any other ⇒ era-pin moved ⇒ §7 E1–E6 byte-verification re-run at new tip before ANY typing (E8 gitlink-scoped note), else STOP |
| P2 ⚠CONDITIONAL | **v8+v9+v10 batch landed** (regen slice_fn + baseline link depend on it — §E baseline red-at-link) | `git show HEAD:host/input/include/pso_input.h \| grep -c 'ControllerInputContext \*pad'` ; `git show HEAD:host/bringup/waiver-header.sha256` ; `git log --oneline \| grep -iE 'REPIN-426-(6\|7\|8) SEAT'` | 3 / `93f0e5fa…` / batch-land commit present (probe-green receipt in its message) | **1 (pre-v8 residue elsewhere; :69-70 still `void *pad`) / `d4382fcd…` / STOP datums only** (`9c2bf21` leg-5, `807c1c5` leg-6 RED; v10 sheet live w/ sibling) | unlanded ⇒ **queue STOP — do not type**; wait for rows 1–4 |
| P3 ⚠CONDITIONAL | **T2 landed** (T3 after T2 per §8 row order + shared needles `chs2`/S8, first-lander law) | `git show HEAD:host/bringup/gen_ladder9_trial.py \| grep -c '"tts"'` ; `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -c 'g9_t2_'` | 1 / ≥1 | **0 / 0** ⇒ T2 seat unrun | 0 ⇒ STOP (queue order); if landed ⇒ EV-4: `title_scene_instance` def present ⇒ **delete T3's own def row** (t23 §3; double-def = link error, stop-(c) grammar) |
| P4 | g9_log 256 marker (T3-unlanded state) | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -c 'g9_log\[256\]'` | 1 (@:28) — intake state; landing flips to 512 (H6) | ✅ 1 | 512 ⇒ T3 already landed ⇒ stop, escalate |
| P5 | hg3 meter intake | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` ; `… \| grep 'CHECK(' \| grep -vc '^[[:space:]]*#'` | **64 label / 63 truth** → expect **68 / 67** at landing (+4, ERRATA-3/4 §B) | ✅ 64/63 | ≠64 ⇒ queue drift ⇒ STOP-with-datum to ledger, never type around |
| P6 | EV-3 retype-to-successor adoption | `git show HEAD:docs/p3-t3-presheet-1.md \| grep -c 'TTitleLogo::TTitleLogo'` ; `git grep -c 'TUnk_804EE470' 8369a016f` | ≥1 (§7 E2 landed) AND 0 hits tree-wide (dead-confirmed) | ✅ / ✅ | ⇒ E2/E3/E4 needles are SOLE era-needle authority; no TUnk_ text may appear in typed hunks |
| P7 | driver/menu witnesses (MUST-NOT / Δ0) | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` ; `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` | 42; `RB_CANARY_MAX` per row-2/3 state (7 pre-a3/E1 8 post; never a T3 edit) | ✅ 42 / 7 | ≠42 ⇒ STOP-with-datum |
| P8 | T3 base needles inventory | every §1 typed-old-side `grep -cF` via `git show HEAD:` at seat HEAD: gen `chs2` (@:61 [post-v5] form, §8 row 1), S8 comment (@:122), H4 `struct TTitleScene : TObject {`+ctor (:99–100), H5 extern (:162→:167 post-batch), H3 member pair (:195→:196), E5(b) extern (:265→:266), seam :44/:182/:185/:186, T-a/b/c (:220/:416/:437), T-d (:443), mk needle (:585→:588 post-batch) | all count==1 at cited-or-shifted line | base cites verified unshifted @`c620ec4` this turn | any ≠1 ⇒ re-anchor via §4; unresolvable ⇒ stop |

## 4. Hunk pointers — needle-not-line law + §8 SHIFT re-grep rows

**Law (t23 §5-1, precheck, sheet §8 header): type TEXT needles, count==1 governs; line numbers
below are states, not instructions.** Sheet §1 H1–H10/T-a–T-d = the hunk set; §7 E5 governs
carrier/witness forms (`TTitleLogo` + `TObject *owner` replaces `TUnk_804EE470`/`void *unk_1C`;
282a/282c witnesses → `overlay_layer->owner == tl_clipout`; §3.2 stub → free-fn
`destroy_download_server`; tip ctor span `:321-367`). No T3 hunk touches
`gx_logo_driver.cpp`/`gx_menu*`/`preview.sh`/`RB_CANARY_MAX` (rd4 zero-pin promise).

| §8 SHIFT row | stale cite | value at batch-landed state | basis |
|---|---|---|---|
| H1 | as-written `…_8001ED80.cpp` chs2 (count 0, BROKEN pre-existing) | `    "chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),` | §8 row 1 (t23 §6 ruling cited); live @:61 |
| H4 | prelude :99–100 | **UNMOVED :99/:100** (W2@105 lands below) | precheck §1 T3 |
| H5 | prelude extern :162 | **:167 (+5)** | W2 +3 / W4 +2 (426-5 §1) |
| H3 | run_prelude member pair :195 | **:196 (+1)** | S3 (426-4 §1) |
| E5(b) | run_prelude extern block :265 (sheet prose :267) | **:266 (+1)** | same S3 leg |
| mk | `bringup.mk` §9.6-neighbor prereq needle :585 | **:588 post-v7** (t2 brief C-row law) | dirty-baseline lands; needle-not-line |

Shared-anchor duties: H1/H2 stack **after** T2's inserted block (EV-5: T3 block below T2's
`g9_t2_*` counters at seam `:44` — text needle survives); intake re-grep before each insert
(sheet §5c): `tts` key present ⇒ no duplicate SRC row; `title_scene_instance` def present ⇒
drop T3's def emission (KEEPS `lobby_game_mode_state` + `multi_chr_select_slot_chosen` rows —
T3-original, t23 §3 EV-4).

## 5. Battery / meter expectations (truth=run.sh printf, label=grep)

| meter / leg | intake | landing | delta / note |
|---|---|---|---|
| hg3_trial | 63 truth / 64 label | **67 / 68** | **+4 CHECKs** (t23 §2, ERRATA-3 `b591551`, ERRATA-4 §B): 282a golden, 282b counted-leg args, 282c wrong-parent canary, 282d NULL-parent canary — T-a/b/c retargets add none. Receipt states grep figure + cites t23 §2 (sheet's `67/67` claim struck; ≠68 on typed-verbatim = collision detector, not meter growth) |
| g9_log cap | 256 (@:28) | 512 | H6 legit move (≈54 notes across 5 mints/run; guard line flips with it) |
| glue `ladder9_trial_glue.cpp` manifest+fnv | — | MOVES | gen edited ⇒ AGENTS §2 fail-loud re-cert, NOT collision |
| 5 slice_fn regen legs, post-errata (E6 table, all count==1 @`8369a016f`) | — | regen rc=0 | `ttex` sig `TTitleLogo::TTitleLogo(TObject *parent) : TObject(parent) {` @`TitleTextures.cpp:51` + must_contain `owner = parent;` `:52`; `tts` ctor sig @`frontend/TTitleScene.cpp:321` (body :321-367) + 9 must_contain incl E3 `new TTitleLogo(tl_clipout);` `:340` + E4 `new TScreenFadeIn(tl_fade, destroy_download_server);` `:365`; `tmenu` sig `TTitleMenu.cpp:144`; `tbg` sig `frontend/TTitleBackground.cpp:147`; `sbi` sig `keyboard/SystemBootInit.cpp:123` — plus `slice_line` `:388`, `emit_data` `:209`+mply `:110` (`:208` `title_scene_instance` DROPPED, EV-4) |
| witness texts | HG3.279a/281e-b/281f | retargeted | 3 texts, semantics preserved; `g9_title_ctor`/`g9_title_parent_is_tl_01` flags + `x:title-ctor` tag retired |
| menu suite | per intake grep (printf, NOT file-grep; 14/14 post-R-c expected, C3) | Δ0 | T3 adds zero menu legs |
| driver CHECK / logo fixture+genuine / frames / exit / settled | 42 · 13/13 · 24/24 · 37/37 · 25/25 | Δ0 | all UNMOVED (§E landing-state-relative) |
| other bringup suites | ladder7 62 · walk 26 · input 17 · prs 16 · HG2 270 · link 8 · AV-1 10 · run.sh 14×EXIT=0 | Δ0 | any non-hg3 move = collision STOP |
| MUST-NOT pins | gitlink `8369a016f`; CMPR trio `c5dbc75d…`/18011 B · `d5ede9bb…`/29799 B · `0da56e92…`/12082 B; L9/L8 fnvs (L9-C2 `0x40CAE59E…`, L9-G1 `0xFC6DDD85…`, L9-H1 `0x0D55D692…`, L9-F1 `0x652A191B…`/`0x1228EAD3…`, L8-P3); supply goldens sinbd `580CC3F5…`/hyouji_a `7818A36A…`/font `BD4DD1C8…`; note-vector byte-identity `:118/:395` outside ctor legs | UNMOVED | **waiver law: header moves ONLY as `93f0e5fa` with the v8-batch landing; any other hash move anywhere needs Scott's explicit OK** (ledger §F); grep landed header at intake, never re-pin by hand |

## 6. T-d CONDITIONAL sub-leg — **HOLD** (at brief-authoring state)

**What T-d is (precheck/t23):** the HG3.282 block inserted in `hg3_trial_test.cpp` before the
`timeset.restart_main_phase();` line (`:443` base) — golden 282a + counted-leg 282b + canaries
282c/282d; it is the entire +4 meter delta. **Precheck ruling (ca63288 §2 seat 4–5 row):
"T-d stays v7b-green-gated"** — t23 §5-1: T-d declares `static SystemSaveData t3_payload;` +
`t3_payload.language = 1`, and v7b wave-2 retypes prelude `:107` (today: use-before-def `:107`
vs struct `:127` = the RED); precheck §1 T3: T-d follows W2 fwd-decl shape, carrier def now
`:132+` post-v7b.
**Gate satisfied now? NO — verified this turn:** v8 seat STOP datum `9c2bf21` (probe leg 5 RED),
v9 seat STOP datum `807c1c5` (leg 6 gxdl4 RED, GC_Mtx class; backhalf-reconcile §5: "all
v8/v9+probe GREEN precondition rows CONFIRMED-UNSATISFIED"), v10 successor (`p3-repin-426-8.md`)
live/unlanded; live greps: `pso_input.h:69-70` still `void *pad`, prelude `:107/:127` shape
unmoved. ⇒ **T-d: HOLD.** (Whole-seat typing also HOLD via E8 + t23 §4/§5: T2 unlanded,
bringup.mk re-anchor pending.) At unlock: re-grep
`git show HEAD:host/bringup/include/ladder9_trial_prelude.h | grep -n 'SystemSaveData'` and type
T-d against the **landed carrier shape** — if v7b renamed/moved the type, the block follows the
rename (retype-by-name, never gate-editing). T-d is severable: if the rest of T3 lands clean and
only T-d is blocked, commit PARTIAL + stop-datum naming the shape.

## 7. Stops (grammar)

1. **t23 §5 stop-1:** no T3 typing before v7b-green; at seat, re-anchor T-d + H4/H5 against
   post-v7b bytes (text needles, re-grepped). P2/P3 FAIL ⇒ no typing, stop-datum commit only.
2. **E8:** seat-ready HOLD — §7 errata cleared the needle class ONLY; typing still gated by
   t23 §4/§5 preconditions (T2 landed, v7b/wave-2 green, bringup.mk re-anchor). Not GO from §7.
3. **NEW — regen guard miss:** any `slice_fn`/`must_contain`/`emit_data` GUARD line
   (`signature count 0 (want 1)` / gen `sys.exit`) = **STOP with datum — never retype a needle
   blind from decode/era-peek**; E6 table is the sole regen authority; an un-E6'd miss means
   tree state ≠ authority state.
4. **Era-pin move at seat = STOP:** gitlink `8369a016f` MUST-NOT move (bump = morning-pack §8
   row B only, HELD until #432 land-or-die); any sha move seen at seat ⇒ re-run §7 byte-verify
   at new tip before continuing (E8 gitlink-scoped note), else STOP.
5. **T2-shape divergence (sheet stop-(c)):** carrier/def shape ≠ §4 predicts ⇒ STOP, re-anchor
   H1/H2 + data-def dedup at post-T2 HEAD; never double-define `title_scene_instance`.
6. **Byte-green suite drift (stop-(a)):** any Δ0 row in §5 moves ⇒ revert+report; note-vector
   mismatch untraceable to §0 line order (stop-(b)) ⇒ re-anchor seam/gen, never edit gates.
7. **g9_log overflow at 512 (stop-(e))** ⇒ bump law, disclose.
8. **MUST-NOT pin moved** (trio, L9 fnvs, supply goldens, driver 42, waiver beyond `93f0e5fa`)
   ⇒ collision STOP; waiver: any other move needs Scott's explicit OK.
9. **No needle broadening:** verbatim `grep -cF`, no `-w`/`-i`/`-E` slack; count≠1 ⇒ re-anchor
   per §4 table or STOP — a broadened hit is not a hit.
10. **Scope fence:** edits outside the six files in §8's own-path list ⇒ STOP, re-plan. No
    `gx/dl`/`preview.sh`/`RB_CANARY_MAX` edits (rd4 promise); `run.sh` untouched.

## 8. Commit spec

- **Own-path list (exactly):** `host/bringup/gen_ladder9_trial.py` ·
  `host/bringup/include/ladder7_run_prelude.h` · `host/bringup/include/ladder9_trial_prelude.h` ·
  `host/bringup/ladder7_seam.cpp` · `host/bringup/hg3_trial_seam.cpp` ·
  `host/bringup/hg3_trial_test.cpp` · landing-receipt doc `docs/p3-t3-seat-1.md` (seat writes;
  states grep figures per intake-greps-govern). `git add` per-path only — **no -A**.
- **Claims==stat:** message file list == `git show --stat` file list, exactly.
- **Message skeleton:** `P3-T3-SEAT-1 (build seat, SEAT 5, 1 event/cap 2, HARD CAP 50 min;
  HEAD <sha> verified same-turn at write AND commit step; submodule gitlink 8369a016f ls-tree
  same-turn, checkout untouched): <what typed: H1–H10/T-a–T-d per t3-presheet §1 with §7
  E2/E3/E4 needles SOLE authority + §8 SHIFT re-grep; EV-4 def-row drop; T-d follows landed
  SystemSaveData shape>; battery: hg3 63->67 truth / 64->68 label (+4 per t23 §2 + ERRATA-3),
  g9_log 256->512, glue fnv re-cert, all else Δ0 per §5; stops honored per §7; disc paths never
  printed; no -A/amend/push/kanban; Scott Lowry identity. Claims==stat: <own-path list>`
- **Forbidden:** push, amend (drift disclosed append-style in next own-path commit), kanban,
  touching sibling-owned docs (`p3-repin-426-8.md`, `p3-closure-verify-1.md`,
  `p3-bk-seat-brief-1.md`, `p3-t6a-seat-brief-1.md` stay out), reading the dirty working tree
  as source.

## 9. COMMIT-STEP DRIFT DISCLOSURE (append-only, own-path; fleet law)

HEAD moved `c620ec4`→`9b7a105`→`2d1398b` between write and commit steps (commit `abb0be2`
message parenthetical asserted a match — corrected here; that commit also carried one P2
observation error, fixed above). Band machine-checked: `9d68c8e` (t6a drift append),
`9b7a105` (P3-RACE-ERRATA-1), `abb0be2` (mine), `2d1398b` (t4 brief) — `git diff --stat`
= docs only, **zero code delta** ⇒ every §3 P-row observation and §4/§6 grep stands verbatim
at `2d1398b`. P2 correction: `ControllerInputContext *pad` count pre-v8 = **1**, not 0 — pre-v8
residue at `:71` (`pso_era_test_controller_flag_4c_color`, v9-sheet-proven typed), while the
v8-H4 targets `:69-70` remain `void *pad`; PASS-state target 3 unchanged. Submodule gitlink
re-read same-turn @`8369a016f`. Commit step uses explicit pathspec per `9b7a105` forward law.

*Claims==stat: docs/p3-t3-seat-brief-1.md*

## §6-note (2026-12-01, ZERO-BUILD append-only): T-d RESOLVED PRE-TYPED — §6 HOLD re-state now stale
`docs/p3-td-presheet-1.md` (`b6bc58c` + drift note `c1cfd28`) §5 verdict = **PRE-TYPED**: T-d = the single HG3.282 golden+canary insertion block (4 CHECK call-sites = T3's entire +4 delta, hg3 64/63→68/67); final 65-line byte-exact block in presheet §3 (sheet §2.5 lines 248–312 verbatim + E5(b)'s two unk_1C→owner swaps), insertion anchor after 281f close `:441` in `hg3_trial_test.cpp`, needle count==1 @`:443`, re-grep-at-seat duty stated. This supersedes §6's "T-d HOLD" re-state (`9e69f49`) and the `ca63288` "T-d stays v7b-green-gated" grammar — gate discharged, former rows retained but stale. T3 seat runs exactly ONE verification: `git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED'` (==1). All three cited shas ancestor-verified same-turn.

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L11. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
