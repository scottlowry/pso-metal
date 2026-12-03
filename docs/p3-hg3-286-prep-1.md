# P3-HG3-286-PREP-1 — HG3-286 counted-row landing map @ HEAD (post-T3 world)

Lane N4 (medium), wave 20261202-refill-6. ZERO-BUILD: no make/ninja/run.sh/preview/binaries.
Repo pso-metal. Intake HEAD **5dbafd0457f855557bec685e26098cc2d54f6713** (re-resolved at write-step,
same-turn); submodule `external/pso-decomp` @ `8369a016f5f2ca900945c77e2c43a31989e13975`
(ls-tree same-turn, checkout never run). **Working tree never authority**: host/ read via
`git show HEAD:<path>` only — the BK seat's dirty `host/gx/dl/gx_logo_driver.cpp` (git status
same-turn) is never read/staged/touched; `build/**` untouched; own-path writes only; never
pushed; never staged anything but this file; no -A/amend; disc paths never printed; Scott Lowry
identity.

**Scope (LADDER LAW — climb ONLY rungs SPELLED by rows).** The rung-map doc resolved from
`git ls-tree HEAD docs/ | grep -i 'runeprep\|286'` is **`docs/p2-hg3-rungprep-1.md`**
(PM-HG3-RUNGPREP, "pre-pinned landing maps for HG3-286 / 287 / 288 / 289"), re-anchored at
`cffc6f0` by `docs/p2-hg3-rungprep-2.md`. §1 is the HG3-286 rung: 3 counted host rows +
era anchor + canary + prereqs + gate. This map carries those rows, verified at HEAD, plus
the typed-hunk map of the landed seat-ready sheet `docs/p3-286flip-1.md` (n286=8, the sole
`pso_input_pump_live` flipper) as the insertion-anchor layer. Anything the rung-map does
NOT spell is marked **OUT-OF-LADDER** (§6). M8's recheck (`docs/p3-hg3-285-recheck-1.md`)
was read at HEAD as the governing post-T3 re-anchor of every host cite.

**T3 status (live HEAD):** `eb8affe` (P3-T3-SEAT-1) LANDED — meter **68 grep / 67 truth**
(`grep -c 'CHECK(' host/bringup/hg3_trial_test.cpp` == 68, same-turn; truth = grep − 1 per
the audit-3 law). 285 is **NOT landed**: zero `p9_log_*` symbols in host/bringup
(`grep p9_log_reset_scroll|p9_log_add_pending_scroll|p9_log_advance_scroll` in
`hg3_trial_test.cpp` == 0; `p9_log_scroll_reset_law` absent in prelude). Every 286 hunk
below is stacked **[after-285]** — post-285 needles are EXPECTED-AT-285, never typed blind.

## 1. HG3-286 rows spelled by the rung-map doc — anchors at HEAD

| # | rung-map row (§1) | insertion anchor (needle, same-turn count at HEAD) | at HEAD | status |
|---|---|---|---|---|
| 1 | `host/bringup/ladder7_seam.cpp:135-137` — ctrl/kbd seams stay counters, become REACHED; 286 is the sole `pso_input_pump_live` flipper (`host/input/include/pso_input.h:52` decl; seat comment `ladder7_seam.cpp:126` "only HG3-286+ probes flip it") | `if (pso_input_pump_live) pso_input_pump_frame();` count==1 @:136; `only HG3-286+ probes flip it` count==1 @:126; `pso_input_pump_live` flip-site grep (`pso_input_pump_live = `) == **0** (sole assignment is `input_state.cpp:41` `= 0`) | **HOLDS** (line-exact, content verbatim; sole-flipper invariant re-confirmed: 1 gate site, 0 flip sites) |
| 2 | `host/bringup/include/ladder9_trial_prelude.h:75-77` — `struct TAdScrollWinGC {` grows `m_alpha`/`m_state`/`m_close_timer` (L7-1: members = exactly the sliced body touches) + `run_task()` twin decl; today only `m_window` @:77 exists; `run_task` has **ZERO** hits in prelude at HEAD | `struct TAdScrollWinGC {` count==1 @:75 (comment `method twins (285-289) stay counted` count==1 @:75); `TWindowMessageLog *m_window;` count==1 @:77 (stale cite-tail `NULL at :35, stamped once at :41` — 286-flip H2 retargets to `:33/:39`, @8369a016f) | **HOLDS** (line-exact; growth is a 286 hunk, not yet typed) |
| 3 | `host/bringup/hg3_heap_supply.cpp:246` → HEAD **:258** — trio[1] `g9_stamp_trio[1]++` (`update_scroll_position — 285-law twin COUNTED, not faked`) — 286 asserts THROUGH the real `add_pending_scroll`/`advance_scroll` writes (285's slice), never a counted twin (twins-never-faked law, seam `:142`→HEAD **:271** comment) | `g9_stamp_trio[1]++` count==1 @:258; twin comment `method twins 285-289 stay counted` count==1 @ seam **:271** | **HOLDS** (line-shift only; content verbatim) |
| 4 | prelude stamp-locals block — the 285-era `int m_alpha = 0, m_state = 0, m_close_timer = 0; ...` (rungprep-1 §1 "the stamp holds them as locals") — 286 moves the stores to the REAL object (286flip H3) | needle count==1 @ heap_supply **:213** (`int m_alpha = 0, m_state = 0, m_close_timer = 0; (void)m_alpha; ...`) | **HOLDS** (content verbatim; :201→:213 drift by T3) |
| 5 | Era anchor — `TAdScrollWinGC.cpp::run_task` body, **:73-101 @8369a016f** (286flip §1; rungprep-1 cited :75-103 at old pin `6b38b538`, drift −2) | era cites from landed sheets (not re-opened this turn — submodule checkout forbidden); symbols `run_task__14TAdScrollWinGCFv` symbols.txt:22585 (rungprep-1) | **CITED-NOT-REOPENED** |
| 6 | Canary — raw-vs-bank R-E asymmetry (rungprep-1 §1): `pso_input_pad_axes(0,0,0,cx,cy)` (`pso_input.h:81`, raw PADStatus units) + one pump lands `controllers[0].cstick_y = -cy` **unless `cy ∈ [-31,+30]` raw → 0** (era `ControllerInput.cpp:302/:308/:322-323/:336-338`, ERA sign flip `cstick_y = -slot->substickY`); trip conditions (i) planted `cstick_y == +cy`; (ii) planted symmetric deadzone `|cy| ≤ 31 → 0`; goldens drive `d=+31`/`d=-32` through the pump; **direct bank pokes CLOSED** (poke tests nothing — same era slice runs seat-side) | host side: `pso_input.h:52` pump-gate decl verbatim @:52; `input_state.cpp:121-122` raw-store-defers injector (`substickX/substickY` stores @:121/:122) verbatim | **HOLDS** (host side same-turn; era side cited) |
| 7 | Supply prereqs — 284 DONE (live `m_window` @:77 satisfies the :96/:100 guards); input seat LIVE (BRINGUP7 step-3); W-POOL shape anchor | `crt0.c:42-43` verbatim (`PSO_W_POOL, 0x80034000u, 0x80038000u, 0x00034000u,`) | **HOLDS** |
| 8 | GATE — 286 waits on 285's carrier (sign-split visibility = float writes into `pending_scroll @0x94` on the live handle; 285+286 = 2 events, rungprep-1 §5). 1-build-event estimate: **1** (2 if batched with 285) | 285 carrier NOT landed at HEAD (zero `p9_log_*` hits) — gate is **NOT GREEN** | **EXPECTED-AT-285** |

## 2. Insertion-anchor layer (landed typed sheet `docs/p3-286flip-1.md` — hunks, re-anchored to HEAD)

| hunk | file | needle (HEAD, count==1 unless noted) | status at HEAD |
|---|---|---|---|
| H1 (post-285) | prelude | `int  p9_log_scroll_reset_law(int impl);` — **ABSENT** (285 not landed) | **EXPECTED-AT-285** |
| H2 (HEAD-stable) | prelude | `struct TAdScrollWinGC {` @:75 → `struct TAdScrollWinGC : TObject {` (era h:14 base); `TWindowMessageLog *m_window;` @:77 → + `u32 m_alpha; s32 m_state; s32 m_close_timer;` + `void run_task();` (era h:27/:31/:32/:18); stale cite-tail `NULL at :35, stamped once at :41` → `:33/:39` | **HOLDS** (needle count==1; hunk UNTYPED) |
| H3 (HEAD-stable) | heap_supply | `int m_alpha = 0, m_state = 0, m_close_timer = 0; (void)m_alpha; (void)m_state; (void)m_close_timer;  /* :34/:38/:39 zero stores; :36 m_mode = mode / :37 pad_48 = 0 ride the block */` @:213 → one-for-one REPLACE (stores move to the REAL object at H4) | **HOLDS** (needle count==1) |
| H4 (HEAD-stable) | seam | `TAdScrollWinGC::TAdScrollWinGC(TAdTrialAgreementGC *owner, s32 a, s32 b) {` @:271 → one-for-one REPLACE (`g9_scroll_self = this` + REAL zero-stores + existing stamp; comment retarget `run_task twin LANDED real at 286; update_scroll_position + 287-289 stay counted`) | **HOLDS** (needle count==1; hunk UNTYPED) |
| H5 (HEAD-stable) | seam | `TAdTimeSetGC::TAdTimeSetGC(TObject *parent) {` @:272 → INSERT BEFORE (`f32 g9_run_marker[4]; TAdScrollWinGC *g9_scroll_self;` + `TAdScrollWinGC::run_task()` verbatim slice + `p9_scroll_cstick_sign_law`) | **HOLDS** (needle count==1; hunk UNTYPED) |
| H6 (post-285) | test | `    p9_log_reset_scroll();  /* restore clean state — byte-green legs below see era-zero */` — **ABSENT** | **EXPECTED-AT-285** |
| H7 (post-285) | test | `g9_scroll_self->m_state = 0; g9_scroll_self->m_close_timer = 0; g9_scroll_self->m_alpha = 0;` — **ABSENT** (post-H6 text) | **EXPECTED-AT-285** |

HEAD-stable needle set (all ==1, same-turn, `git show HEAD:`): prelude :75/:77/:267 (`p9_handle_f32` fwd-decl); seam :271/:272/:271-comment; heap_supply :213/:258/:275; ladder7_seam :126/:136; test :243-245 (284d census grammar, 33 sys / 9 obj / 30 entries — **unmoved, no mint**), :256-259 (284i), :277-279 (284l canary, stale embedded cite `seam :140 (HG3-289's row)` at :279 — flagged, never fixed by this lane), :263/:268/:288/:527/:559/:604 (fork precedents), :228-229 (279c), :297-305 (280a/b), :319-321 (278a). Sole-flipper invariant: **0** flip sites repo-wide (`pso_input_pump_live = ` == 1 hit, the `= 0` def).

## 3. Meter prediction (286 adds k CHECKs ⇒ expect 68+k)

- k = **8** (286flip §3: "n286 PINNED = 8" — ledger C1 discharged; 286a–h).
- HEAD-only (pre-285): **68 grep + 8 = 76** · truth **67 + 8 = 75** (audit-3 law).
- Full-queue (285 landed, +6): **74 grep + 8 = 82** · truth **73 + 8 = 81** (M8 recheck §2 corrected figure; supersedes 286flip's stale pre-T3 "80 truth / 81 label" intake math — grep-governs).
- T6b/T9b intake re-anchor from this receipt's landing grep figure (ledger §5); both stay armed.

## 4. Canary spec (rung-map-spelled + typed sheet)

- **286g — planted raw-sign (284l two-impl grammar, the binding proof).** `p9_scroll_cstick_sign_law(impl)`: impl 0 = era sign law (`pso_input_pad_axes(0,0,0,0,31)` + pump + `cstick_y == -31`); impl 1 = planted no-flip (`cstick_y == +31`). Gate: `impl 0 == 1 && impl 1 == 0`. **MUST FAIL when planted** — the refuted law stays refuted. Trip condition (rungprep-1 §1): (i) planted `cstick_y == +cy`; (ii) planted symmetric deadzone `|cy| ≤ 31 → 0`.
- **286h — planted double-pump (284j/F7f grammar).** Forked child: `pso_input_pad_press(0, 0x10)` + **two pumps in one frame** → read_pads `memmove(prev<-cur)` (ChunkMaterialState.cpp:53), diff = old^cur :63, pressed = map(cur & diff) :68 → old==cur, diff==0 → pressed-edge loss; child exits **9** when the edge is LOST (era law reproduced = trip witness); parent checks `WEXITSTATUS(st) == 9`; parent COW-clean (counter unchanged).
- **Goldens (MUST pass):** 286a L1 counted witness (6 seam frames → counters +6, PADRead shim 1/frame, CTRL→KBD adjacency, pressed edge after ONE pump); 286b d<0 arm (raw +31 → -31 → `0.3f * -6.0f` @0x94); 286c d>0 arm (raw -32 → +32 → `0.3f * 7.0f`); 286d asymmetry (raw -31 → +31 → deadzone → 0, falls through both arms); 286e alpha ramp/clamp (0xFF by call 22) + marker rect 531/353/603/373; 286f close-timer (call 5, early return, alpha frozen). Direct bank pokes CLOSED. Census 33/9 unmoved; `queue_destruction` +1 in 286f (a counter, not a mint). Flag restored to 0 at section tail (byte-green).
- **Not rung-map-spelled** (typed by 286flip, not rungprep-1 §1): 286d/286e/286f/286h bodies, the `p9_run_marker` 4-float witness, `g9_scroll_self` witness assignment.

## 5. Canary-binding proof the seat must print

1. `p9_scroll_cstick_sign_law(0) == 1 && p9_scroll_cstick_sign_law(1) == 0` — gate shown with BOTH impls (the refuted law stays refuted; 284l/285d grammar).
2. 286h fork witness: `WIFEXITED(st) && WEXITSTATUS(st) == 9` (trip-loud, LB-3) + parent COW-clean (parent counter unchanged, flush persisted).
3. 286a–f golden CHECKs pass — printed in the landing receipt.
4. Census `g9_stamp_sys_mints == 33 && g9_stamp_objheap_mints == 9` unmoved (HG3.284d row intact).
5. Meter: `grep -c 'CHECK('` == intake+8 (76 pre-285; 82 post-285) — recount, STOP on contradiction.
6. `pso_input_pump_live` restored to 0 at section tail (byte-green: ladder7 62/62 · hg3_walk 26/26 · hg3_input 17/17 identical).
7. Stale-cite retargets printed (prelude :77 cite-tail :35/:41→:33/:39; seam :271 comment → `run_task twin LANDED real at 286; update_scroll_position + 287-289 stay counted`).

## 6. OUT-OF-LADDER (not spelled by rung-map rows — valid findings, not failures)

- The typed-hunk bodies (H1 pump faces / static_assert / `P9BankR` reader face; H4 `g9_scroll_self` witness; H5 `run_task` slice + `p9_scroll_cstick_sign_law` body; H7 hunks) — typed by `docs/p3-286flip-1.md`, not by rungprep-1 §1. Carried here as insertion-anchor layer only.
- Post-285 needles (H1/H6/H7) — EXPECTED-AT-285, not verifiable at HEAD; seat must STOP-re-anchor, never type blind.
- T6b/T9b unarm (gate-disclosure duty), note-vector retargets, T6b/T9b intake re-anchors — receipt duties, not 286 rungs.
- trio[2]/memset/stamp-locals → 285's row; trio[0]/[1] stay counted; `update_scroll_animation` NOT touched; `close()`/`close_window` HELD (286f sets `m_state = 1` directly).
- 287/288/289 rows — different rungs (287 state machine, 288 cursor slice, 289 close/destruct ordering); not 286's rows.
- Stale embedded cites (test :279 `seam :140`; heap_supply :273 `hg3_trial_seam.cpp:140`) — flagged, never fixed by this lane.

## 7. Method / honesty

Host reads: `git show HEAD:<path>` only, same-turn, at HEAD 5dbafd0 — no working-tree authority, no host/ writes, no build/ touch. Era cites: from landed sheets (rungprep-1/-2, 286flip, M8 recheck) — NOT re-opened this turn (submodule checkout forbidden). Zero builds; zero launches; no waiver touch; no disc path printed; no -A/amend/push/kanban; own-path exactly this file. Claims==stat: docs/p3-hg3-286-prep-1.md
