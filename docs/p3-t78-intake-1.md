# P3-T78-INTAKE-1 — T7 nav/confirm + T8a/b/c fade seat intake cards (ledger §5 3-line grammar; dep-graph resolved; meters grepped @HEAD; collision vs LIVE v8+v9 seat batch) (2026-12-01)

Zero-build intake card (task t78). Repo HEAD `ca63288` verified same-turn (`git rev-parse --short HEAD`).
Submodule `external/pso-decomp` reports detached clean `8369a016f5f2ca900945c77e2c43a31989e13975`
same-turn (`git submodule status`); checkout + gitlink untouched; **zero era reads this lane** (cards
cite the presheets; era lines are their authority). **Host-read method disclosure: every host count
below is `git show HEAD:<path> | grep` — HEAD blobs only; the working tree was NEVER read** (13 dirty
v6-baseline seat files + `build/**` as found, untouched). Sibling-owned paths untouched:
`docs/p3-t9a-intake-1.md`, `docs/p3-post-v8-anchor-precheck-1.md`, the seat batch working tree.
Companions read in full this turn: p3-t7-presheet-1, p3-t8-presheet-1, p3-t6-presheet-1 §7 errata,
meter-ledger §0/§2/§3/§5 + ERRATA-2/3/4, morning-pack §7.2 + §8, repin-426-6 §6, repin-426-7 §0/§3
surface. Disc paths never printed; local_assets path-class only; own-path add exactly 1 file; no -A,
no amend, no push; no kanban; Scott Lowry identity.

## 1. Live meter datum @HEAD `ca63288` (grep figures this turn; truth = call-site, label = naive)

- `hg3_trial_test.cpp`: naive `grep -c 'CHECK('` = **64**, call-site (excl `^\s*#`) = **63** ⇒ truth
  **63 / label 64** — T3/T6b/T7/T8 all UNLANDED on HEAD.
- Unlanded markers grepped: `gen_ladder9_trial.py` hits for `handle_cursor_input|update_title_prompt|TScreenFadeController|"fade"` = **0**; seam `g9_snd|g9_fade_cb|g9_fade_alpha|g9_scene_mint|p9_counted_scene_mint|0x54100|0x52D01|0x40042309` = **0**; `ladder9_trial_prelude.h:99-100` `TTitleScene : TObject` still **COUNTED shell**; seam `:28-29` `g9_log[256]` ⇒ **cap 256, T3's 512 bump unlanded**; `input_state.cpp:41` `pso_input_pump_live = 0` ⇒ 286 **paper-ungated / code-gated** (n286=8 pinned `056129a`, C1 CLOSED).
- `gx_logo_driver.cpp` naive CHECK = **42** (stays 42 across the run). Menu file-grep = **8** — file
  grep is NOT the menu meter (ledger §0; run.sh printf; 13/13 @HEAD, 14/14 only post-R-c, C3).
  `p9_fail_loud_mode_scene` in gen = **4 lines** (roster 26→22 loud arms after T8c is t8 §4's note).
- Waiver header @HEAD = `d4382fcd0659…` (grep-not-own; `93f0e5fa` lands only in v8's one disclosed
  commit, ERRATA-4 §F + HALT memo).
- **Post-v8 re-grep duty: the seat re-greps EVERY row above at landed HEAD before typing** (ERRATA-4
  §E: baseline red-at-link until v8 lands; intake greps govern — §0 law).
- `host/gx/dl/gx_title_driver.cpp` absent @HEAD (k4 = 0; T4/T5 plate lane unlanded — untouched by this run).

## 2. Intake cards (ledger §5 3-line paste blocks; deltas authoritative, absolutes illustrative — receipt states grep figure)

- **T7** (nav/confirm, t7 presheet §1-§3, 1 ev/cap 2): @intake re-grep @HEAD+chain — ledger card `70 + n286 (label 71 + n286)` expected; ERRATA-3 alt serial `80/81` if flips routed pre-T6b (§7.2 row 12: baseline re-count at landing HEAD, 285's +6 already inside 70) → land **+10 ⇒ 80 + n286 (label 81 + n286)** (T7-1..8 + C-1 + C-2; C-3 rides T7-2 arm; arms may share). Scope: `handle_cursor_input` VERBATIM slice + F5 dispatch switch counted→REAL (delay-6/period-1, wrap 0..3, snd `0x54100`/`0x40042309`) + double-pump canary L3 + t6 `{95}→{97}` correction duty (t6 §7.1 E-1/E-3, quote-anchored test edit). MUST NOT: `host/input/**`, a3 files, `L9S2_*`, c5dbc75d family, gitlink, `run.sh`/`preview.sh`/`gx_dl.mk`; driver 42/menu Δ0. MAY: `gen_ladder9_trial.py` + `ladder9_trial_prelude.h` + `hg3_trial_seam.cpp` + `hg3_trial_test.cpp` only; glue fnv MOVE; title-walk vector retargets (quote-anchored, disclosed).
- **T8a** (fade ticker + teardown F6-F8, t8 §2 A-1..A-3 + G-1..3 + K-1..3, 1 ev): @intake re-grep (post-T7 landed; expected `80 + n286` per card, illustrative) → land **+3** (G-1 32-tick golden `8,16,…,248,255` + G-2 callback-exactly-once + G-3 teardown order `qd:fade` BEFORE `flags|=4`). Scope: `TScreenFadeOut` ctor+`run_task` VERBATIM signature-anchored, `start_offline_seq`/`queue_destruction_and_cleanup`/`hide_title_layers_and_release` slices, `g9_fade_cb`+`g9_fade_alpha[64]` counters (≤45 notes/swap, fits 512). MUST NOT: a3-fix file set, v6/v8 seat files (`bringup.mk` prs_fade_glue zone READ-only precedent — same era file, line-disjoint slices :60-81 vs :308/:320), `host/input/**`, c5dbc75d trio, gitlink, menu zone. MAY: 4 bringup-lane files, glue fnv, g9_log cap ride (512 assumed from T3/T6b — intake verify).
- **T8b** (dispatch→pmf→mode store F9, t8 §2 B-1..B-3 + G-4..6, 1 ev): @intake re-grep (post-T8a landed; needs only A-2's flags) → land **+3**. Scope: `title_choice_stub` + 4 handlers + `dispatch_title_choice` + REAL pmf table (or desugar with era comment + disclosure, stop-4) + 3 `_Scenes` opens stacked below landed S11 + `MAIN_PHASE_MODEM_CHECK` intake check post-v5. MUST NOT: as T8a; T7's landed confirm/nav vectors ride, never re-arm. MAY: same 3 gen/seam/test files; `ladder9_trial_prelude.h` enum add iff absent.
- **T8c** (counted mints case 5/6/21/3 F10 arms, t8 §2 C-1..C-2 + G-7..8, 1 ev, cap +1): @intake re-grep (post-T8b landed) → land **+2**; chain terminal **88 + n286 (label 89 + n286)** (ledger row 14). Scope: S13 KEEP-semantics extend — arms 5/6/21/3 `p9_fail_loud_mode_scene`→`p9_counted_scene_mint` stubs, loud survives ALL others (26→22 roster), BGM `advr.adx` default-arm delta==1 on modes 5/6/3, `g9_bgm_never_selected` retarget disclosed. MUST NOT: as T8a; scene bodies stay T9; 286 flip never armed here. MAY: gen/seam/test, glue fnv, T9a's G-8 case5 retarget stays T9a's.

## 3. Mini dep-graph (resolved from presheets; arrows = hard prereq)

```
v8 seat batch (§8 row 1, lands 93f0e5fa) ──► [all rows: baseline red-at-link until here, ERRATA-4 §E]
T3 (row 5: +4, g9_log 512, TTitleScene ctor mints TScreenFadeIn :365)
  ├─► carriers: cursor/state members ride T3 carrier (t7 L2) ──► T7
  └─► 285flip ─► 286flip (n286=8; pump_live def 0 @HEAD = code-gated) ─► T6b (hard, census stop-2)
T6a (row 7) — NOT a T7 prereq (gx_dl link; walk rides bringup lane, t7 stop-1)
T6b ─► T7 ─► T8a ─► T8b ─► T8c ─► T9a
Frame-32 reachability law (t6 §7.3 = t7 §1.4): ctor SUSPENDS menu; un-suspends ONLY via
TScreenFadeIn callback @frame 32 (alpha 255 −8/frame, callback-once) — T7/T6b goldens press
post-w32 either way (stop-5 escalates if T6b ignores ctor-suspend). Dependency resolves to T3's
ctor slice (fade-IN ticker), NOT to T8's fade-OUT leg — the two tickers are twins (§5 stop T-8).
T8a's armed mint rides T7's confirmed state (G-1); T8b's gate rides T8a's REAL start_offline_seq
(flags&4 only true gate); T8c's swap rides T8b's mode-store legs. No T4/T5/plate-lane edges.
```

## 4. MUST NOT MOVE (every card; any trip = STOP that leg, report)

1. Gitlink/submodule checkout `8369a016f` — bump = morning-pack §8 row B only (`4792e06d5a` per `2a1b37d`, HELD until #432 land-or-die per `0e04f03`).
2. CMPR trio: composite `c5dbc75d…`/18011 B + capture `d5ede9bb…`/29799 B + canvas `0da56e92…`/12082 B.
3. Waiver law: `93f0e5fa` lands ONLY per HALT memo in v8's one disclosed commit; @HEAD datum `d4382fcd…` (grep-not-own); **any other hash move needs Scott's explicit OK** (ERRATA-4 §F).
4. `L9S2_*` census macros + 33 sites (`gx_logo_driver.cpp:495-507` never opened); driver 42; supply goldens; a3-fix file set; `host/input/**`; `bringup.mk`/`link.mk`/prs-mirrors/waiver files (v8 seat zone); `run.sh`/`preview.sh`/`gx_dl.mk`; S11/S12/S13 landed bodies (append/extend only); byte-green suites (ladder7 62/62, hg3_walk 26/26, hg3_input 17/17, logo/menu/frames/AV-1/prs/link).

## 5. Numbered stops (union of t7 §5 + t8 §5; any ⇒ STOP that leg, receipt, never paper over)

1. T6b unlanded at intake ⇒ T7 (and all T8x) do not start (stacked-after law).
2. Any [after-T6b]/[after-T7] quote-needle absent/ambiguous at seat HEAD ⇒ STOP that leg, re-anchor vs landed text, receipt pin-flag (t4b §2 grammar); t6 G-3 `{95}→{97}` correction lands in the same edit iff T6b landed as-written (intake grep `'{95}'` in test file: **0 @HEAD** — folded-§7 path expected; verify at seat).
3. v8/v6 committed file list names a §2/§4 file of these cards beyond declared disjointness (§6) ⇒ STOP, re-anchor at post-v8 HEAD.
4. `probe_card_slot(0)` returns 0 in the armed walk ⇒ time-set branch preempts dispatch (era `:276-285`) — fix supply arm, never paper the era branch.
5. Suspension-regime mismatch: T6b landed drive-through-ctor-suspend ⇒ era-truth conflict — STOP, pin-flag receipt; goldens shift post-w33 either way (frame-32 law §3).
6. 286 flip unlanded ⇒ same as census stop-2; T7/T8 never arm the flip themselves.
7. pmf table fails host-shape compile ⇒ desugar fallback ONLY with era comment + receipt disclosure; silent switch-substitution = trip.
8. **TWIN-TRAP guard row (t8 §1.1):** same unit hosts a SECOND alpha±8 law — `step_fade_opacity_increase/decrease` `:211-220/:236-245` + global `screen_fade_controller` `:25` + `init_fadeout_state` `:223-232`; the title chain never touches it. Slice guards MUST pin `TScreenFadeOut::run_task`'s signature line, never `step_*`; K-3 canary covers mis-slice; fade twin found referenced by any title-path host leg ⇒ STOP, re-datum.
9. `MallocLoadFilePrc.cpp:1392-1406` `tl_fade->run_tasks()` = LOAD-PHASE variant, NOT the title ticker — mis-slice risk (t8 canary C-3 zone).
10. Any byte-green suite drifts or a §4 pin moves ⇒ revert that leg, report.
11. Any pump-flip/dispatch site appears under `host/gx/**` ⇒ census stop-5 violation, revert (gx lane never touched).

## 6. Collision-zone rows vs the LIVE v8+v9 seat batch (surfaced from 426-6 §6 + 426-7 §0/§3)

- **v8 batch surface (426-6 §6):** 426-5 §2 hunks (S1-S5/W1-W7/G1-G8/R0/H1-H4) + regen step-9 (5 gens RUN, glue ×5 + pump manifest REGEN outputs) + 13 dirty baseline, ONE commit.
- **T7/T8x files vs v8 — NOT fully file-disjoint; named overlaps, queue-ordered never concurrent:**
  - `hg3_trial_seam.cpp` SHARED: v8 W7/W3 + H3@`:53` (`mem_alloc` decl; verbatim @HEAD line 53 re-grepped this turn); T7 L2 / T8a A-3 zones = T6b's landed stub/counter blocks (today: `g9_*` `:28-46`) — region-disjoint by construction, **line-disjointness re-verified at seat HEAD** (t8 stop-3 grammar; EV-5 stack-below + intake re-anchor govern, per t9a §6 precedent).
  - `ladder9_trial_prelude.h` SHARED: v8 W2@`:105`/W4@`:129`; T7/T8 edit zone = `:99-100` shell + counted-externs comment — line-disjoint, adjacent; same re-anchor duty.
  - `gen_ladder9_trial.py` + `hg3_trial_test.cpp`: NOT in v8's EDITED surface (G5-G7 = `gen_ladder6_slices.py`); v8 step-9 REGEN re-emits `ladder9_trial_glue.cpp` ⇒ regen-drift overlap is sequence-only: T7/T8 seats land AFTER v8 commit, re-grep their own glue fnv (glue fnv MOVE per card).
  - Waiver `d4382fcd→93f0e5fa`: grep-not-own, lands with v8 (§4 row 3).
- **v9 (426-7) surface:** `host/gx/vi_era_harness.h`, `vi_branch_driver.c`, `vi_branch.mk:25`, `vi_slice_manifest.txt`, probe v2 — vi lane `host/gx/**`: **ZERO overlap** with the four bringup-lane files; probe v2 replaces v8 §5 as seat gate (both must be green pre-battery per §8 row 1 gate grammar).
- **T8a vs v6/v8 prs zone:** same era file `TScreenFadeController.cpp`, different consumers — v6 slices prs wrappers `:308/:320`, T8 slices `:60-81`, line-disjoint (t8 §3, READ-only precedent).
- Sibling-owned `docs/p3-t9a-intake-1.md` + `docs/p3-post-v8-anchor-precheck-1.md` + seat working tree: untouched by this lane, disjoint paths.

## 7. Queue position (morning-pack §8 FINAL QUEUE governs)

T7/T8x carry **no §8 rows 1-10/B row** (ERRATA-4 §D absolutes-shift grammar: 285/286 flips + T6b/T7/T8 chain rides unnumbered after the numbered rows; §7.2 row 12 note: T7 rides after T6b, baseline re-count at landing HEAD). Position: **BANKED** — gate chain `v8 landed (§8 row 1) + probe v2 GREEN` → rows 2-9 → owner-eyeball row 10 → `285flip → 286flip → T6b → T7 → T8a → T8b → T8c → T9a` (T9a card §7 banks itself after this chain). No era-side blockers for T7/T8x paper; all blockers are queue-line.

Discipline: zero builds, zero launches, zero era reads, zero gens; host reads `git show HEAD:` at
`ca63288` ONLY (working tree never read; 13 dirty v6 files untouched); submodule read-only @`8369a016f`,
checkout + gitlink untouched; disc paths never printed; local_assets path-class only; own-path add
exactly `docs/p3-t78-intake-1.md`; no -A, no amend, no push; no kanban; Scott Lowry identity.
*Claims==stat: docs/p3-t78-intake-1.md*

## 8. ERRATA — P3-BACKHALF-RECONCILE-1 fold (append-only; needles "70 + n286"/"88 + n286" re-verified count==1 @HEAD `31c7042` this turn)

- **E5 (§2 absolutes restatement pointer):** "ledger card `70 + n286`" and terminal "`88 + n286`"
  embed pre-ERRATA-3 (66-baseline) grammar. The current illustrative serial is p3-t9a-intake-1 §1
  (re-verified @`718b545`): T7 landing **95**, T8a/b/c terminal **103 truth / 104 label** (n286=8
  folded in), T9a landing 108/109 — corroborated independently by t9b §3. Deltas UNCHANGED and
  cross-card consistent: this card's +10/+3/+3/+2 ≡ t9a "T7 +10 / T8 +8". Per §2's own law
  "deltas authoritative, absolutes illustrative — receipt states grep figure" — no seat re-grep
  owed beyond intake. Real chain blocker rows unchanged: T6b card still UNLANDED at `31c7042`
  (sibling owns `docs/p3-t6b-intake-1.md`), 286-flip CODE still ungated-in-code (pump_live=0,
  zero flip-assign sites — re-verified this turn).
Claims==stat (this fold): docs/p3-t78-intake-1.md (append-only, zero builds, gitlink untouched @`8369a016f`).
