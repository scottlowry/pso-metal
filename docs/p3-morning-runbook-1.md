# P3-MORNING-RUNBOOK-1 — zero-discovery morning runbook for the P3 seat chain (ZERO-BUILD, docs only, own-path)

**Purpose:** tonight's chain (R-c → T2 → T3 → BK → T6a → T4 → T5 → owner-eyeball) may not finish before Scott wakes. This runbook makes ANY future wake zero-discovery: paste the snapshot block, read the decision tree, hit the upstream checklist, see what Scott owes, restart the fleet. Every command is runnable in one paste.

**Authored @HEAD `006053b`** (re-resolved same-turn at write), ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes, no test runs; committed reads via `git show HEAD:` / `git grep HEAD` only; working tree never read as source; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched, era reads object-level only; sibling docs cited read-only, never staged or touched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class names only; Scott Lowry identity; AI-assisted wave, human reviewer/submitter Scott Lowry. **Claims==stat: docs/p3-morning-runbook-1.md (1 file).**

**How to read:** §1 = state-at-dawn (one paste). §2 = decision tree (which rung to dispatch next, given which predecessors landed). §3 = upstream #432/#433 land-or-die checklist. §4 = supply-ask pointer (what Scott owes). §5 = fleet restart recipe. §6 = HELD items ledger (do NOT dispatch past without Scott's word). §7 = counts + verdict.

---

## §1 — State-at-dawn snapshot (ONE paste; every line runnable)

```bash
cd /Users/scott/Hermes/pso-metal
git rev-parse --short HEAD                                    # tip <L> — record in wake receipt
git rev-list --count origin/main..HEAD                        # public-vs-local gap: 32 (unpushed)
git log --oneline -1 origin/main                              # public tip 2772a0e (P3-RACE-ERRATA-2-APPEND)
git status --porcelain                                        # expect: 5 build/ dirs + scratch/ untracked; NO M/A/D
git status --porcelain | grep -c '^ M'                        # expect 0 (dirt-errata authoritative command)
git ls-tree HEAD external/pso-decomp                          # expect 160000 commit 8369a016f…975
# seat-in-flight detection (all must be silent/clean at dawn):
git log --oneline --since='2026-12-01 16:00' -- host/        # expect: only aad13b8 (E2) + 3f453c7 (E1), both landed
git diff --name-only -- host/                                # expect EMPTY (no in-flight host/ worktree edit)
git diff --name-only -- docs/                                 # expect EMPTY (no tracked docs in-flight edit)
ls ~/.hermes/profiles/pso-decomp/cache/delegation/live/ | tail -5   # delegate transcripts — READ-ONLY, never touched
# arm-cards present list (all 13 — verify presence, not sha):
for f in a3fix rc t2 t3 bk t4 t5 t6a t6b t7 t8 t9a t9b; do
  [ -f docs/p3-$f-arm-1.md ] && echo "PRESENT docs/p3-$f-arm-1.md ($(wc -l < docs/p3-$f-arm-1.md) lines)" || echo "ABSENT docs/p3-$f-arm-1.md"
done
# meter baseline greps (live @HEAD):
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'      # expect '#define RB_CANARY_MAX 8' (E1 landed; R-c unlanded)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l             # expect 471
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('    # expect 8 (naive)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cE '^\s*CHECK\('  # expect 7 (call-site)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'spawn_canary('  # expect 9 (1 sig + 8 calls)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'A88C5A36FCE92E31'  # expect 0 (R-c unlanded)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | wc -l             # expect 1787
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('    # expect 42 (naive, UNMOVED)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('  # expect 41 (call-site)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('     # expect 64 (label, T3 unlanded)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'  # expect 63 (truth)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # expect cap 256 (T3 unlanded; 512 => T3 landed first => STOP)
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8    # expect 93f0e5fa (only-93f0e5fa-else-Scott-OK)
git show HEAD:docs/p3-rc-prep-1.md | grep -c 'A88C5A36FCE92E31'  # expect >=1 (rc-prep cite, paste-proxy anchor)
git show HEAD:host/gx/preview/preview.sh | grep -c 'GX_LOGO_BRAND'  # expect 0 (BK unlanded)
# pr-watch health (the watcher that fires #432/#433 land-or-die):
ps aux | grep pr-watch.py | grep -v grep                       # expect 1 process line (PID 21913 @ write-turn)
stat -f '%Sm %N' ~/Hermes/pso-decomp/fleet/pr-watch-state.json # expect mtime within minutes of now
gh pr view 432 --repo zeroz41/pso-decomp --json state,mergeable,headRefOid,createdAt   # expect OPEN/MERGEABLE/908a104e50…
gh pr view 433 --repo zeroz41/pso-decomp --json state,mergeable,headRefOid,createdAt   # expect OPEN/MERGEABLE/b2fea7a5…
```

**Expected dawn-state values @`006053b` (re-verify same-turn, never trust these alone):** HEAD `006053b` (P3-RC-PLAYBOOK-1) · 32 commits ahead of public · 0 tracked dirt · 5 build/ dirs + scratch/ untracked · last host/ commit `aad13b8` (E2, 16:32:45) · RB_CANARY_MAX 8 @`:57` · menu 471 lines · menu CHECK 8/7 · spawn 9 lines/8 calls · A88C5A36 == 0 · driver 1787 lines · driver 42/41 · hg3 64/63 · g9_log cap 256 @`:28` · waiver `93f0e5fa` · gitlink `8369a016f` · pr-watch alive · #432 + #433 OPEN/MERGEABLE.

**Menu legs (run.sh printf is the true meter — ledger §0 law: file grep ≠ run.sh meter; NOT readable zero-build):** 13/13 suite legs (pre-R-c; menu preview rc=0 14/14 PASS post-E2 is a preview-output count = 13 pre-existing + 1 id-8 canary, NOT a run.sh meter bump; suite stays 13/13 until R-c). Post-R-c expectation: 14/14.

**Menu file-grep CHECK count ≠ menu meter** (per `docs/p3-canary-ladder-1.md` 611403f + `docs/p3-meter-ledger-1.md` §0). Do not conflate.

---

## §2 — Decision tree (which rung to dispatch next)

Chain order (wake-pack §9.2/§9.3, superseded rows marked in §9.4): **R-c (row 3) → T2 (row 4) → T3 (row 5) → BK (row 6) → T6a (row 7) → T4 (row 8) → T5 (row 9) → owner-eyeball.** Banked post-§8 rows (T6b/T7/T8/T9a/T9b) are serial cite-only per `334e77e` §4 — NOT dispatched past without re-verify. Triggers + gates from wake-cards-45-1.md (`b4f8aed`), fill tracker `7b8cd6c` (superseded by 006053b reality), t45-post-land-recheck `593bc64` (T4/T5 SEAT-READY: NO).

```
START — paste §1 block. Read the verdicts.
│
├─ Q1: Did R-c land? (git log -1 --format=%s | grep -c '^P3-RC-RESEAT' == 1 AND RB_CANARY_MAX == 12 @:57)
│   ├─ NO (live: 0 / 8) → R-c is the NEXT DISPATCH.
│   │   ├─ Trigger = E1+E2 LANDED (3f453c7/aad13b8) — MET. rc-arm 10ee3ac armed; wake-cards-45 §1 ready.
│   │   ├─ VERIFY-NOW rows pass (16/21); 5 EXPECTED-AT-LANDING rows (menu CHECK 9 / RB_CANARY_MAX 12 / spawn 13 lines-12 calls / A88C5A36 ≥1 / P3-RC-RESEAT subject).
│   │   ├─ GOAL (paste-ready, wake-cards-45 §1b): Execute docs/p3-t2-seat-brief-1.md (49c7d30) VERBATIM at landing HEAD — brief = authority; t2-hunkretype 8ced82e SUPERSEDES t2-arm 25ed29d; mkfix-card 58816c2 absorbed INTO T2's event (one-for-one bringup.mk :65-66 comment lines, inside the same battery run, never standalone); SEAT 4 T2 FULL, typ 2/cap 4, HARD CAP 50 min.
│   │   │   └─ WAIT — T2 is the GOAL OF THE R-C WAKE, not a separate dispatch. R-c ITSELF is dispatched first via rc-arm 10ee3ac. R-c gates: RB_CANARY_MAX 8→12, A88C5A36 ≥1, menu CHECK 9, driver 42/41 UNMOVED, menu 14/14 post-landing (run.sh printf), spawn 13 lines/12 calls.
│   │   ├─ STOP-branches: E2 deviation >0.005 on either leg → NO DISPATCH, escalate (5913b8b §1 branch B); trio moved undeclared → §4 row 4, stop-12; A88C5A36 already == 1 → R-c already landed → stop, escalate.
│   │   └─ If R-c stopped/unlanded → PARK T2; chain halts at R-c; dispose per rc-consolidate 7280ea9 (over 7280ea3 — 7280ea3 invalid, E-3).
│   │
│   └─ YES → R-c landed. R-c receipt = menu CHECK 9 / RB_CANARY_MAX 12 / spawn 13/12 / A88C5A36 ≥1 / driver 42/41 / menu 14/14.
│       ├─ → DISPATCH T2 (row 4) — brief 49c7d30 + consolidate acaa1ca + t2-hunkretype 8ced82e (SUPERSEDES t2-arm 25ed29d) + mkfix-card 58816c2 (absorbed). Trigger: R-c landing. T2 gates: banner/S1/S2/bound-1/walk-end receipt legs + two-source fnv 0xFC1F1EB79CB71A66; g9_log[256]==1 T3-unlanded marker; era-pin move = STOP.
│       │   └─ STOP-branches: T2 unlanded/stopped → PARK T3; g9_log[512] == 1 → T3 landed first = queue violation → STOP (t3-arm §4 row 2).
│       │
│       ├─ → DISPATCH T3 (row 5) — brief e8a591a + consolidate ee048ac + t3-arm 2e7eae8 (FIRES-AFTER-R-c). Trigger: T2 landing. Gates: t23 §2 +4 CHECKs (68 label/67 truth); regen GUARD-miss = STOP; T-d PRE-TYPED (single HG3.282 block, 4 CHECKs, anchor :441, needle==1 @:443, ONE seat verify command `grep -c 'PRE-TYPED'` == 1 — ca63288 stale grammar SUPERSEDED); cap 256→512 flip.
│       │   └─ STOP-branches: hg3 ≠64/63 at wake → collision detector, STOP-with-datum; PRE-TYPED ≠1 → STOP-escalate; T3 out-of-order → escalate.
│       │
│       ├─ → DISPATCH BK (row 6) — brief 6e2c02d + consolidate cca138c + bk-arm 521b458+8d96e57 (incident, lane-disclosed). Trigger: T3 landing. Gates: fixture/genuine 13/13 + frames 24/24 + exit 37/37 (7 SKIPPED non-sega) + settled 25/25 ALL brands; driver 42 UNMOVED; menu 14/14 post-R-c; hg3 68/67; run.sh rc=0 + 14×EXIT=0; §6 pins byte-exact; gitlink; waiver 93f0e5fa-only. bkt6a-hunkretype 1cc22a8: 20 driver spans +7 re-typed at seat; BK-TYPES-NOT-CLEAN — neither stop-grade; seat-time re-grep (stop-8/P13) governs.
│       │   └─ STOP-branches: T3 unlanded/double-dispatch; driver≠42; preview T4-first re-anchor.
│       │
│       ├─ → DISPATCH T6a (row 7) — brief d2d7d36 + consolidate 1553b51 + t6a-arm 877ce8e. Trigger: BK landing. Gates: Δ0 on hg3 (zero CHECKs); driver 42/41; P12 pump-flip sites host/gx == 0; P10 stop-3 duty (v7–v10 batch never edited gx_dl.mk/driver — literal expect-EMPTY SUPERSEDED, duty STANDS); P11 mirror trio verbatim; g9_log 512; A1–A6 needles :9/:52/:84/:89/:42/:90 count==1. bkt6a-hunkretype 1cc22a8: substrates :106/:138 MOVED -2 (live :104/:136), trio +1/+3 (live :30-32/:417-418), A1–A6 STANDS. T6a consumes ZERO canary ids — plumbing only.
│       │   └─ STOP-branches: BK unlanded → PARKED; P10 breach → STOP-hunk re-anchor; P12 pump-flip site → STOP census never seat A6; waiver ≠93f0e5fa → STOP escalate Scott-OK-only.
│       │
│       ├─ → DISPATCH T4 (row 8) — brief 765c2b6 + consolidate 3818bf5 + t4-arm b8ff685. Trigger: T2+T3 landing. ⚠ t45-post-land-recheck `593bc64` verdict: POINTER-ACTIVE, T4 SEAT-READY: **NO** — G1/G2/G3/G4 NOT met (live: RB_CANARY_MAX 8 not 12, 0 P3-T2-SEAT-1 subjects, g9_log 256 not 512, hg3 63/64 not 67/68). Gates: SG-1 era re-extract byte-for-byte vs ps2 §1.1; synth pair fnv pre-launch 0xFC1F1EB79CB71A66; Title_eng 0 (synth-subset ONLY, stop-9); k4 0→11/12 at THIS receipt. Do NOT dispatch T4 past this gate.
│       │   └─ → DISPATCH T5 (row 9) — brief 73a430e + consolidate 3818bf5 (shared) + t5-arm 08a9ab2. Trigger: T4 landing. Gates: determinism double-run FIRST; wire-stream gate greps Q2 receipt same-turn; OUTDIR-outside-repo hard stop; waiver 93f0e5fa-only. ⚠ t45-post-land-recheck `593bc64` verdict: T5 SEAT-READY: **NO** (0 P3-T4-SYNTH-1 subjects, receipt ABSENT, title surface 0s, Title_eng 0 MET, double-run NOT-RECHECKED).
│       │
│       └─ → owner-eyeball (frames 0/30/60/90/119/120, bytework §2 WITNESS bindings, SYNTHETIC captions; supply-ask §A1/A2/A3 owed — see §4).
│
├─ Banked rows (T6b/T7/T8/T9a/T9b): serial cite-only per 334e77e §4 — NOT dispatched past §12 drift rows without re-verify.
│   T6b (215d524+281f4a5, incident): trigger T6a landing. T7 (521b458, swept): trigger T6b landing. T8 (215d524, swept): trigger T7 landing. T9a (7ceddd4 re-land): trigger T8 landing. T9b (bba9fee): trigger T9a landing — BLOCKED-ON-reanchor-CONFIRM (reanchor 45dac33 §12 drift rows gate; vi_branch.mk ABSENT row is STALE — v9 LANDED with f82e564; k4 receipts ABSENT — STOP-not-fabricate). Do NOT dispatch past §12 without re-verify.
│
└─ Bottom line: dispatch R-c next (row 3). Do NOT dispatch T2/T3/BK/T6a past the chain-order gates; the chain halts at R-c until R-c lands.
```

**In-flight docs (do NOT read as source, never staged/committed):** none tracked in the working tree at write-turn; `docs/p3-t45-post-land-recheck-1.md` landed `593bc64` (not a gap); `docs/p3-wake-cards-45-1.md` landed `b4f8aed` (not a gap); `docs/p3-wake-cards-8-13.md` — **IN-FLIGHT / ABSENT** (never landed; no commit, no working-tree file; verify `git log --oneline -1 -- docs/p3-wake-cards-8-13.md` → ABSENT — do not dispatch past that row without a landed card).

---

## §3 — Upstream #432/#433 land-or-die checklist

**Bump-once rule** (`6a96d9d` §#432-head-on-what-base + `fa0d32f` + `f2d979d` §3): pin `8369a016f` is HELD. Do NOT bump onto `4792e06d5a` now.

| # | PR | state @ dawn | head | created | notes |
|---|---|---|---|---|---|
| 432 | `zeroz41/pso-decomp` #432 — Elias843, "Build the game code with -sym on and let the compiler generate the static initializers" | OPEN / MERGEABLE | `908a104e50a75e5ff15307d2b176ebece8407d53` (unchanged since creation) | 2026-12-01T13:48:50Z | base master@`4792e06d5a` (==live tip); 20 commits; 65 files +1452/−1604; 0 reviews/comments (bot only); zero head movement; 2 anchor source-homes (render_util.cpp, TObject.cpp) + decl-side headers + render_util_head.cpp split-vanish; zero pump-input overlap; pin ancestor of head YES |
| 433 | `zeroz41/pso-decomp` #433 — Elias843, "Move the middleware into libs/<library> and build each library with its own flags" | OPEN / MERGEABLE | `b2fea7a5b777f3151a38cd6bf65f53481d49f244` | 2026-12-02T01:27:38Z | NEW since #432 — fold into the same bump-once rule if it lands |

**Checklist (run at dawn, same-turn re-resolve):**
```bash
# 1. pr-watch health — the watcher that fires land-or-die:
ps aux | grep pr-watch.py | grep -v grep                  # expect 1 line (PID 21913 @ write-turn)
stat -f '%Sm %N' ~/Hermes/pso-decomp/fleet/pr-watch-state.json   # expect mtime within minutes of now
cat ~/Hermes/pso-decomp/fleet/pr-watch-state.json | python3 -c "import json,sys; d=json.load(sys.stdin); [print(k, v['state'], v['mergeable'], v['headRefOid'][:12]) for k,v in d.items() if k in ('432','433')]" 2>/dev/null
# 2. Live PR state (read-only):
gh pr view 432 --repo zeroz41/pso-decomp --json state,mergeable,headRefOid,createdAt
gh pr view 433 --repo zeroz41/pso-decomp --json state,mergeable,headRefOid,createdAt
# 3. Live upstream tip (read-only, nested checkout):
git ls-remote origin master                               # expect 4792e06d5a… (stationary)
# 4. Pin gap (object-level, nested checkout):
git rev-list --count 8369a016f5f2ca900945c77e2c43a31989e13975..4792e06d5a2878e41f5b0eb36f13f3dbf20128c5  # expect 5
# 5. Gitlink must remain the OLD pin until the bump program lands:
git ls-tree HEAD external/pso-decomp                      # expect 8369a016f…975
```

**If #432 (or #433) merges** → TARGET = post-#432 master tip at bump time. Bump ONCE straight to that tip (not pin→tip→post-432 incrementally). Re-anchor: 35 inputs + 15 blobs + 6 manifests (`docs/p3-pinbump-1.md` §1/§2) + **2 additional re-verifies** on the 2 INTERSECTS files (`render_util.cpp` +15 head shift — set_cull_none :38→:103; `TObject.cpp` net −40 head shift) + 6 manifests re-pin AGAIN (fnv moves) + cite-shift re-verification on HELD-pin sheets (`docs/p3-432-prescreen-1.md` §4 annex rows: TObject.cpp cites shift in ladder7-play23/rung4/t8-presheet/ladder7-runframe/repin-424; TObject.h/TMainTask.h unaffected — deletions below :124). Cost ≈ census baseline + 1 re-verify pass + 6 manifest re-pins, NOT a second generator wave. **Fork side (integrator/Scott ONLY, never auto-pushed):** fork is 1 commit behind origin/master post-merge → FF push required (`git ls-remote fork master` / `git rev-list --count fork/master..origin/master` → expect 1).

**If #432/#433 close unmerged** → bump to `4792e06d5a` exactly (p3-pinbump-1.md applies as-authored, zero re-anchor). `docs/p3-band-census-1.md` §4.1/§4.2 apply as-authored (guard-table rows: gen_ladder7_runframe.py:153 GXSetViewport; gen_ladder9_trial.py :107/:132/:152/:153; gen_ladder6_logo.py:57 FOURCC_LE; gen_input_pump.py :93/:95/:148/:152 + Class-R :28/:127/:190a/:221; host cites pso_input.h:63 + input_state.cpp:142; manifest ERA shas at tip: ControllerInput.cpp 8960cbf531464ef8, ChunkMaterialState.cpp 76236fb1ef86aa3e, KeyboardKeyState.cpp 339a971777bf41a2, TObjChara.cpp 4ccedf10e157173f).

**If new PRs merge after #432** → fold into the same bump (target = then-tip; re-verify pin→TARGET, never pin→4792e06d5a→…).

**Census docs to consume:** `docs/p3-band-census-1.md` (`6a96d9d`) — 5 commits, 2 merged PRs (#430 Elias 1255 files +17645/−16599; #431 zeroz 321 files +3085/−2671; overlap 249; union 1327; +README/LICENSE 2 = 1329 files; 1319 era + 10 non-era; 1323 M + 6 A); 33-file anchor set 31 INTERSECTS + 2 DISJOINT + 7 guard-table UNMOVED; zero anchor-surface touch. `docs/p3-432-prescreen-1.md` (`f2d979d`) — EXTENDS-BAND verdict; per-anchor INTERSECTS/DISJOINT rows; §4 annex collision rows. `docs/p3-fork-parity-1.md` (`fa0d32f`) — fork==upstream 0/0 FF-PUSH-REQUIRED noted; pin ancestor of tip; 5 behind. `docs/p3-pinbump-1.md` §1/§2 + `docs/p3-pinbump-classr-1.md` §5 (SEAT-READY YES) — the re-anchor program. `docs/p3-pr432-prescreen-1.md` (LANDED sibling) — read-only reference.

**pr-watch health rule:** process alive + state file mtime within minutes of now = healthy. If the process died: re-arm via `terminal background python3 -u ~/Hermes/pso-decomp/fleet/pr-watch.py` (notify PR-EVENT, persist_on_release). Do NOT dispatch anything past a failed/silent watcher — the land-or-die check rides the watcher.

---

## §4 — Supply-ask pointer (what Scott owes — `docs/p3-supply-ask-consol-1.md` `f3fcfe6` §A rows)

Chain position: a3-fix (LANDED E1+E2) → R-c → T2 → T3 → BK → T6a → T4-synth → T5-capture → owner-eyeball. **A3 (signboard/main-menu footage) blocks the a3-fix discriminator** (signboard px (274,114) magenta-vs-near-black + menu stem (71,335) cream-vs-gray decide rc-retype slots 32/34 — `docs/p3-a3-impact-1.md` §"cheapest discriminators") — but E1/E2 already landed, so A3 is now **post-landing discriminator pre-compute** (`docs/p3-a3-discriminators-1.md`, adopted at `88edd5c`, READY-FOR-FOOTAGE per its verdict line — owner footage required before owner-eyeball).

**§A rows (do NOW, top of sheet) — all 6 OWNER-ACTION:**

| # | Ask (path-class) | One-line action | Blocks |
|---|---|---|---|
| A1 | `host/bringup/local_assets/Title_eng.prs` (alt `.gvm`, ≤ 0x100000, GVMH magic @0) | `dtk vfs cp --no-decompress <pinned game.iso>:Title_eng.prs <dest>` (raw) OR PRS-decompress to `.gvm` | T4-synth title-genuine legs (P12/stop-9; tonight = exit-3 expected, synth NEVER substitutes); T5-capture LEG 2 (only legal genuine run tonight); owner-eyeball era-art acceptance |
| A2 | `Title_eng` footage — **owner image, not a file** | capture ONE post-PRESS-START frame from your own PSO EP1 US play footage (t4-presheet H-5) | T4/T5 ±0 pixel anchor + owner-eyeball era-art acceptance (H-5/§284); no anchor exists today |
| A3 | Signboard / main-menu footage — **owner image, not a file** | capture ONE logo/title-phase signboard wall frame + any EP main-menu frame with title string | a3-fix discriminator (signboard px + menu stem decide rc-retype slots 32/34); owner-eyeball era-art acceptance |
| A4 | `host/bringup/local_assets/f256_hyouji.prs` (alt `.gvm`) | `dtk vfs cp --no-decompress <pinned game.iso>:f256_hyouji.prs <dest>` (raw) OR PRS-decompress to `.gvm` (≤ 0x200000 disc-route alloc law) | R-c swap-in: LIST-C slot-1 page × `f256_hyouji_b.gvp` (bank 0x41) + first-menu interior (LIST-D slot-11 × `b256_mainmenu`) |
| A5 | `host/bringup/local_assets/f256_hyouji_b.gvp` | `dtk vfs cp --no-decompress <pinned game.iso>:f256_hyouji_b.gvp <dest>` (loose GVPL, raw bytes, lowercase era name) | R-c: chrome frame TLUT bank 0x41 (rc-slice §1a) |
| A6 | `host/bringup/local_assets/b256_mainmenu.gvp` | `dtk vfs cp --no-decompress <pinned game.iso>:b256_mainmenu.gvp <dest>` (loose GVPL, raw bytes, lowercase era name) | R-c: first-menu interior slot-11 TLUT bank 0x44 (rc-slice §1a) |

**Notes:** `title_eng.slices.json` / `f256_hyouji.slices.json` sidecars are DERIVED BY US from the landed `.gvm` — never staged by owner (NO-ACTION rows, §D). R-c lands on stand-ins today (`sinbd.gvr` × `hyouji_a.gvp` real-era-wrong-bank pair + synthetic CI8 bank — already present, section E of the consol sheet) — A4–A6 are **authenticity-only, non-blocking for tonight's chain**, but are the R-c re-pin set. 28 PASS rows (13 core + 15 epi synth) are PRESENT; the full count: 24 OWNER-ACTION (A1–A6 + B1–B9 + C1–C9) + 2 NO-ACTION + 28 PASS = 54 rows. Remaining §A-adjacent asks: B1/B2 (TextEnglish.pr2/.pr3 pair — G4 row-6 decision), B3–B9 (7 R-d banks — TWindowBase.cpp:874-882,:906-914), C1 (mode-select footage), C2–C9 (8 mode-select files incl. AdDrawLineTask.prs RelocatedFile data blob 0x4800, never through the archive walker).

**Owner decisions (NOT supply asks):** AA smoothing option (keep/retire — accepted look = sharp, default-off); full 12-asset staging pass (optional — minimum-viable trio = A4–A6); waiver law (`93f0e5fa…`-only, any move needs Scott's explicit OK).

---

## §5 — Fleet restart recipe (any future wake, ZERO-discovery)

**Opening ritual (from `HANDOFF-20261201B.md`, re-verified):**
```bash
git fetch origin && git rev-parse HEAD origin/main && git status --porcelain | grep -c '^ M'   # expect 0 M; HEAD may be ahead of public
git ls-tree HEAD external/pso-decomp                              # expect 8369a016f…975
# re-arm pr-watch if the process died (NOT killed by us — check first):
ps aux | grep pr-watch.py | grep -v grep                          # if empty:
#   terminal background: python3 -u ~/Hermes/pso-decomp/fleet/pr-watch.py   (notify PR-EVENT, persist_on_release)
# resume rafa cron if paused (integrator/Scott action — never auto)
```

**Pin flips (the fleet model pin, per HANDOFF-20261201B):**
- Base fleet pin: **ThinkingCap-Qwen3.8-Flash-Next-oQ4e-mtp:think-1m @ custom:m3u** (base).
- **Inkling-2-Mini-oQ4e-mtp live on custom:m3u / custom:m5u** — the 8+8 test (8 lanes m3u + 8 lanes m5u = 16, wound down clean 2026-12-01). The 8+8 floor = **8 lanes on custom:m3u + 8 lanes on custom:m5u (16 lanes)**. Roster to Scott's stated N (default 4); refill automatically without prompting.
- Do NOT silently flip pins mid-wave — pin flips are Scott's call; record any flip in the wake receipt.

**Brief anatomy reminders (every seat brief):**
- **Pathspec-COMMIT law:** `git add -- <own-path> && git commit -m MSG -- <own-path>` — explicit pathspec add+commit, never bare-commit, never `-A`/`-a`/`--amend`/push. One coherent piece per PR. Staged sibling content is never touched, never swept, never "repaired" — wait or report. (Race precedents list: **521b458** (bk-arm sweep — swept eyeball-pack-1 + t7-arm-1; lane-disclosed `8d96e57`) · **930b86c** (waiver-audit sweep — swept t78-postland-1; t78 lane resolved by own-path remove `92f7064` + re-add `67efe13`, final content governs) · **215d524** (t6b-arm sweep — swept t8-arm-1; lane-disclosed `281f4a5`) · **f2d979d** (432-prescreen sweep — swept t9a-arm-1; NOT disclosed — race-errata incident 4, see §6). Consolidated at `afa5fff` (incidents 1-2) + `2772a0e` (incident 3).)
- **Claims==stat:** every commit's message claims exactly the file(s) in `git show --stat`. MATCH = one file claimed + one file in stat. INCIDENT = claim/stat disagree — disclose, never amend.
- **Race precedents list:** the four above + the race-errata-1 precedent (`9b7a105`). Forward law: raced commits are NOT rewritten; content legitimacy + disclosure govern. Latest own-path commit is authoritative.
- **Cite-defer authorities** (cite, never re-derive): `7600a02` (e1-shift-1 — E1/E2 measured shifts: menu +17/+18 453→471, driver +7 1780→1787) · `611403f` (canary-ladder-1 — merged truth table pre-a3fix→post-BK × 8 counters; menu legs 13/13 pre-R-c, RB_CANARY_MAX 8 post-E1) · `4a4efc3` (rc-hunkretype-1 — 4-gate fingerprint set (a)-(d), 0.4964 SUPERSEDED + MUST-NOT-FIRE) · `8ced82e` (t2-hunkretype-1 — 109 rows, M1–M11 retypes, 8ced82e SUPERSEDES t2-arm 25ed29d) · `282a817` (filemap-1 — 19-file landing map, collision classes) · `1cc22a8` (bkt6a-hunkretype-1 — BK/T6a 43/28 rows, BK-TYPES-NOT-CLEAN) · `264f14a` (anchor-audit-5b — 28-doc re-verification, seat-ready flags) · `b4f8aed` (wake-cards-45-1 — 4 wake cards, 49 VERIFY-NOW rows) · `593bc64` (t45-post-land-recheck-1 — T4/T5 NOT-READY verdicts) · `00d449e` (ERRATA-6 meter-ledger — 7/7 Δ0 CONFIRMED).
- **Stop-and-adopt law:** stopped lanes' complete on-disk drafts are adopted byte-verbatim by the integrator (explicit-pathspec add+commit, never re-typed/edited); Claims trailers pre-present; provenance named; no -A/amend/push. Applied at `6d10938` (4 files) + `88edd5c` (2 files).
- **Zero-build law:** no make/ninja/run.sh/preview/binary; no build/ writes; committed reads via `git show HEAD:` / `git grep HEAD` only; working tree never read as source; disc paths never printed.
- **Submodule law:** gitlink `8369a016f` held; checkout untouched; era reads object-level only; never write to it.
- **Waiver law:** `93f0e5fa…` only (never ancestor-claimed); any move needs Scott's explicit OK.
- **Gitlink law:** `8369a016f` MUST-NOT move; any undeclared move → STOP-census per `dd560ff` §2/§4 stop-12.
- **Stop-and-adopt + stop-grammar:** any precondition mismatch ⇒ no typing, ONE stop-datum commit citing the failing grep verbatim, revert per stop-1/stop-3 grammar — landing commit or stop-datum, no third outcome.
- **Claims==stat trailer:** `Claims==stat: docs/p3-morning-runbook-1.md (1 file)` — one file claimed, one file in stat.

---

## §6 — HELD items ledger (do NOT dispatch past without Scott's word)

| # | Item | State @`006053b` | Held on |
|---|---|---|---|
| H1 | **Consolidation push** — 32 commits ahead of origin/main (`2772a0e` public tip); README/STATUS consolidation (sync-draft) + fork FF push post-#432 | HELD — never auto-pushed; pushes to the fork are integrator/Scott action | Scott's word (integrator/Scott only) |
| H2 | **§9.7 paste** — pre-drafted §9.7 append block (`docs/p3-wakepack-97-stamp-1.md`, adopted at `6d10938`, 224L paste-ready block) | HELD — NOT yet pasted into `docs/p3-wake-pack-1.md` (grep `9.7` → 0 hits); integrator paste-gated, single own-path commit later | Scott's word / integrator paste gate |
| H3 | **sync-draft apply-decision** — `docs/p3-sync-draft-1.md` (adopted at `88edd5c`; post-E2 README/STATUS 1-for-1 edit DRAFT, 31.6KB PARTIAL; every host-facing row stamped basis HEAD `1cc22a8` + re-apply-after-R-c) | HELD — apply-gated by integrator at consolidation; re-apply every host-facing row at R-c landing HEAD (menu/driver lines move: :57 8→12, spawn +4, A88C5A36 0→1, menu legs 13→14, hg3 64→68, g9_log 256→512, driver 42/41 UNMOVED); §5.2 snapshot rows rewritten post-R-c | Scott's word / integrator apply gate |
| H4 | **race-errata incidents-3/4 append text** — race-errata-2.md has incidents 1-3 (521b458/930b86c/215d524; 2772a0e appended incident 3); incident 4 (`f2d979d` — 432-prescreen sweep of `docs/p3-t9a-arm-1.md`; 2 files vs Claims "1 file") NOT disclosed | HELD — integrator-authority to record formally; incident 3's append text already landed (`2772a0e`, race-errata-2 §Incident 3). Draft incident-4 append below, paste-ready | Scott's word / integrator paste gate |
| H5 | **Fork FF push** (post-#432 land-or-die) — fork 1 commit behind origin/master post-merge (the merge commit); never auto-pushed | HELD — integrator/Scott only | #432/#433 land-or-die + Scott's word |
| H6 | **pr-watch re-arm / rafa cron resume** — pr-watch process alive @ write-turn (PID 21913); rafa cron `0e2b6a92dc13` PAUSED (integrator/Scott action) | NOT HELD — but re-arm if the process dies; resume rafa cron = integrator/Scott action | pr-watch health check (§1) |

**Incident-4 append text (paste-ready, HELD — NOT applied; integrator pastes into `docs/p3-race-errata-2.md` under a single own-path commit):**
```markdown
## Incident 4 (appended 2026-12-01 evening, same wave) — `f2d979d` (P3-432-PRESCREEN-1)

- Claims line: `docs/p3-432-prescreen-1.md (1 file)`. Stat: 2 files — also swept sibling-staged
  `docs/p3-t9a-arm-1.md` (49L card). Lane-end law breach; t9a-arm-1 was removed own-path
  (`9b784d2` → `f499357`) then re-landed own-path (`7ceddd4`, 49 lines, Claims==stat MATCH).
- Disclosure: NOT yet disclosed in race-errata-2.md — recorded here for the integrator. Tracker
  `7b8cd6c` + intake-gap-1 §3/§4 flag it "NOT disclosed" (f2d979d incident #4). Latest own-path
  commit governs (`7ceddd4`, authoritative). Content intact (49L @HEAD).
- Landing shas: `docs/p3-432-prescreen-1.md` = `f2d979d`; `docs/p3-t9a-arm-1.md` = `7ceddd4`
  (re-land; pre-removal copy inside `f2d979d` superseded).
```

**Do NOT dispatch past any HELD item without Scott's explicit word.** These are records, not dispatch triggers.

---

## §7 — Counts + verdict

**Counts (same-turn @`006053b`):**
- **Arm cards present: 13/13** — a3fix (`4917411`+`540a2f3`+`9f67daf`) · rc (`10ee3ac`) · t2 (`25ed29d`) · t3 (`2e7eae8`) · bk (`521b458`+`8d96e57` — incident, lane-disclosed) · t4 (`b8ff685`) · t5 (`08a9ab2`) · t6a (`877ce8e`) · t6b (`215d524`+`281f4a5` — incident, lane-disclosed) · t7 (`521b458` — swept, lane-disclosed `8d96e57`) · t8 (`215d524` — swept, lane-disclosed `281f4a5`) · t9a (`7ceddd4` — re-land after `f2d979d` sweep) · t9b (`bba9fee`).
- **Race incidents: 4** — 1 (`521b458`, disclosed `8d96e57`, consolidated `afa5fff`) · 2 (`930b86c`, resolved by t78 lane `92f7064`/`67efe13`, consolidated `afa5fff`) · 3 (`215d524`, disclosed `281f4a5`, consolidated `2772a0e`) · 4 (`f2d979d`, **NOT disclosed** — H4).
- **Commits ahead of public: 32** (origin/main `2772a0e` → HEAD `006053b`).
- **Open PRs: 2** — #432 (Elias843, -sym static-init, OPEN/MERGEABLE, head `908a104e50`, 20 commits, 65 files +1452/−1604) · #433 (Elias843, middleware move, OPEN/MERGEABLE, head `b2fea7a5`, created 2026-12-02T01:27:38Z).
- **Chain rows NOT landed: 7** (R-c/T2/T3/BK/T6a/T4/T5) — a3-fix E1+E2 (row 2) landed. Banked rows T6b/T7/T8/T9a/T9b NOT landed (serial cite-only).
- **Meters (live @HEAD):** RB_CANARY_MAX 8 · menu 471 lines · menu CHECK 8/7 · spawn 9/8 · A88C5A36 == 0 · driver 1787 lines · driver 42/41 · hg3 64/63 · g9_log cap 256 · waiver `93f0e5fa` · gitlink `8369a016f` · 0 tracked dirt · 5 build/ dirs + scratch/ untracked.
- **wake-cards-45-1.md** landed `b4f8aed` (4 cards, 49 VERIFY-NOW rows, 19 EXPECTED-AT-LANDING rows, 7 SUPERSEDES errata rows). **wake-cards-8-13.md** — ABSENT (IN-FLIGHT). **t45-post-land-recheck-1.md** landed `593bc64` (T4/T5 SEAT-READY: NO).
- **Upstream census docs:** band-census `6a96d9d` (1329 files, 31 INTERSECTS, zero anchor-surface touch) · 432-prescreen `f2d979d` (EXTENDS-BAND) · fork-parity `fa0d32f` (0/0 FF-PUSH-REQUIRED) · fork parity fork==upstream `4792e06d5a` live ls-remote.

**Verdict: RUNBOOK-READY** — every command in §1 is runnable in one paste; decision tree (§2) is complete and matches the landed wake cards; upstream checklist (§3) names the exact bump-once rule + docs to consume; supply-ask pointer (§4) is complete (§A rows + remaining asks); fleet restart recipe (§5) is complete; HELD ledger (§6) is complete. **GAPS named (not hidden):** (G1) `docs/p3-wake-cards-8-13.md` absent/IN-FLIGHT — no dispatch past row 8 without a landed card; (G2) incident-4 append text NOT applied (H4); (G3) consolidation push + §9.7 paste + sync-draft apply + fork FF push all HELD pending Scott's word; (G4) T4/T5 SEAT-READY: NO (gates unmet at HEAD — dispatch gate NOT satisfied, do not fabricate a GO).

**No -A, no amend, no push, no kanban, no builds; disc paths never printed; local_assets path-class only; Scott Lowry identity; Claims==stat: docs/p3-morning-runbook-1.md (1 file).**

---

**P3-SQ-FIRE-4 (2026-12-02) — §1/§2/§6 dirt-shape refresh (zero-build, append-only).** Re-verified at fire time (HEAD `51b8e58`, sibling lanes live mid-lane). The dawn-state/meter lines (lines 18/53/233: "0 tracked dirt · 5 build/ dirs + scratch/ untracked") are stale on the M count — the trio dirt (3 M, R-c' seat payload) is live at fire time. Live shape: 3 M (`host/gx/dl/gx_menu_dl.h`, `host/gx/dl/gx_menu_driver.cpp`, `host/gx/preview/preview.sh` — NEVER read/staged/touched) + 6 untracked lines (5 build/ dirs `build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/` + `scratch/`); no sibling docs untracked — `git status --porcelain` re-checked same-turn. Sibling lanes in-flight mid-lane (`docs/p3-t2-fixprep-1.md` staged — sibling, NEVER staged/touched by this lane). No M/A/D claim is false: the "expect 0 M" rows are pre-landing baseline expectations only (dirt-errata acaa1ca is the authoritative command). Landed text never rewritten; successor stamp only.
