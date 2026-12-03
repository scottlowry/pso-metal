# P3-T45-ARMS-ADJUDICATION-1 — lane H2 (hard tier) post-T3 arms adjudication (2026-12-02 wave; ZERO-BUILD; committed reads via `git show HEAD:` / `git grep HEAD` / `git ls-tree HEAD` only; local_assets path-CLASS names only; disc paths never printed)

**VERDICT: CHAIN-READY — next leg = BK (brand-knob, wake-pack row 6). T3 LANDED mid-lane at `eb8affe` (P3-T3-SEAT-1, the landing commit itself; 6 payload files).** Write-step HEAD `9c958ee`; adjudication basis HEAD `eb8affe`; lane intake HEAD `b9d802e`. Arm docs: bk `521b458`/`8d96e57` · t6a `877ce8e` · t4 `b8ff685` · t5 `08a9ab2` (subject-anchored greps, live).

## 1. Live absolutes at `eb8affe` (all pasted same-turn)

| meter | live | note |
|---|---|---|
| `^P3-T2-SEAT-1` / `^P3-T3-SEAT-1` / `^P3-BRANDKNOB-LAND-1` / `^P3-T4-SYNTH-1` counts | 1 / 1 / 0 / 0 | T2=`305c9e4`, T3=`eb8affe` |
| seam `g9_log[` | `g9_log[512]` @`:28` | T3 flip LANDED |
| hg3 truth / label | 67 / 68 | T3 meters LANDED |
| menu `:57` | `#define RB_CANARY_MAX 12` | R-c LANDED |
| `A88C5A36FCE92E31` in `gx_menu_driver.cpp` | 2 (`#define` :77 + CHECK site :592) | card expected 1 — errata E-5 |
| driver `CHECK(` naive / anchored | 42 / 41 | UNMOVED |
| `int k = 8 + seq_tiles[i][4];` | 3 | |
| `0.4964` driver | 0 | SUPERSEDED must-not-fire fingerprint (`4a4efc3`, `1cc22a8`, `6d10938`); banked substitutes live: `0.6851`==1, `owner-verified board tile-pair midpoint`==1, `TI 0.2625` literal==0 (lands as `TI->0.2625`) |
| preview.sh `GX_LOGO_BRAND` / `:54-55` | 0 / `window\|dl\|menu\|logo\|logo-genuine\|frames-genuine` (no `title-*`) | BK UNLANDED; splice zone intact |
| title surface: ls-tree `host/gx/dl/` title / `gx_dl.mk` `title:` / preview.sh `title` | 0 / 0 / 0 | T4 UNLANDED; `gx_title_driver.cpp` ABSENT; receipt `docs/p3-t4-synth-1.md` ABSENT (k4==0) |
| `git grep GX_TITLE_SYNTHETIC HEAD -- host/` | 1 file, 2 lines (`hg3_trial_seam.cpp:202-203`, T2 loader `305c9e4`) | matches seal "2 lines"; T4 §1 row-9 `expect 0` STALE |
| `pso_input_pump_live` in `host/gx` | 0 | P12 HOLDS |
| P10 duty `git log --name-only f82e564..HEAD -- gx_dl.mk gx_logo_driver.cpp` | `aad13b8` only (E2 comment-only) | T6a `expect EMPTY` STALE |
| bringup.mk trio needle `INPUT       := $(REPO)/host/input` | present | P11 HOLDS |
| waiver `waiver-header.sha256` | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` | HOLDS |
| gitlink `external/pso-decomp` | `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` | HELD; checkout untouched |
| porcelain | 0 M + 6 `??` | T3 seat committed the 6-file payload; E7 dirt-shape tick superseded |
| local_assets path CLASSES | Title_eng class 0/12; title_synth pair class 2/2 present; synth-asset classes present; committed tree = README.md only | no disc content paths/sizes printed |

## 2. Per-arm VERIFY-NOW adjudication

| arm | §1 row results (live at `eb8affe`) | verdict |
|---|---|---|
| **BK** `docs/p3-bk-arm-1.md` | rows 1–6 HOLDS (T3 subj 1, 512, 67/68, RB 12); row-7 `0.4964 ≥1` **STALE-NEEDS-ERRATA** (live 0; substitute gates PASS — STOP-branch MUST-NOT-FIRE); row-8 `A88C5A36==1` **STALE-NEEDS-ERRATA** (live 2; read ≥1); rows 9–12 HOLDS (42/41, k==3, BRAND 0, alternation clean); gate battery rows = seat-time run events, EXPECTED-AT-SEAT (T3 msg banks rc=0, 15/15 legs EXIT=0) | **TRIGGER MET — fires next** after folding banked errata (rows 7–8; `1cc22a8`/`6d10938` govern) |
| **T6a** `docs/p3-t6a-arm-1.md` | row-2 BK subj == 1 → live 0 → PARK row fires correctly; driver 42/41 HOLDS; hg3 68/67 + g9_log 512 rows now **RESOLVED-AT-T3** (were EXPECTED-AT-T3); P12 0 HOLDS; trio/waiver/gitlink HOLDS; row-9 P10 `EMPTY` **STALE-NEEDS-ERRATA** (live `aad13b8` comment-only — legitimate, sanctioned E2; re-derive at wake); §2 prior-state absolutes (64/63, 256, RB 7, A88C5A36 0) **STALE-BY-LANDING** | **PARKED behind BK** (correct) |
| **T4** `docs/p3-t4-arm-1.md` | rows 2–8 ALL HOLDS (T2 1, T3 1, 512, 67, title 0/0/0); row-9 `GX_TITLE_SYNTHETIC` `expect 0` **STALE-NEEDS-ERRATA** (live 2 loader lines; banked `p3-t4synth-precheck-1.md:170-172`); §5 stamp rows 1–2 (3 M / RB 8) **STALE-BY-LANDING** (live 0 M / RB 12); pointer `593bc64` verdict POINTER-ACTIVE/SEAT-READY:NO is pre-T3 — must be re-adjudicated READY-AT-LANDING | **PARKED** — chain order rows 6–7 (BK, T6a) precede row 8; dispatch blocked on refreshed pointer verdict |
| **T5** `docs/p3-t5-arm-1.md` | all §1 rows HOLD toward PARKED (T4 subj 0; receipt ABSENT → k4==0; SG-3 golden ABSENT — never invent baseline; title surface 0s; driver ABSENT); §4 row-2 Title_eng class 0/12 = expected; §4 row-3 title_synth class 2/2 present (fnv pre-gate `0xFC1F1EB79CB71A66` deferred to T4 launch) | **PARKED behind T4** |

## 3. T5 bytes-gate: supply event, NOT law event

Title_eng class 0/12 is a **supply event**: owner owes ONE `Title_eng.prs`/`.gvm` byte drop (`docs/p3-owner-pack-1.md:41` "You owe: ONE `Title_eng.prs`/`.gvm` byte drop"; `docs/p3-supply-status-3.md:7` post-T2 state). LAW explicitly tolerates absence: T5 arm §4 row-2 — absent ⇒ synthetic-marked only, never genuine claims; nonzero ⇒ STOP re-plan. No law change needed; the synth path (title_synth pair class present) is dispatchable without the drop. Closing command: owner byte drop, then re-run `ls host/bringup/local_assets | grep -ci Title_eng`.

## 4. CHAIN-READY (post-T3)

| order | arm | state | must land first |
|---|---|---|---|
| 6 | **BK** | FIRES NOW | nothing — fold banked row-7/8 errata into dispatch; seat runs battery |
| 7 | T6a | PARKED | BK landing (`P3-BRANDKNOB-LAND-1`) |
| 8 | T4-synth | PARKED | BK + T6a landings + pointer `593bc64` verdict refreshed READY-AT-LANDING |
| 9 | T5-capture | PARKED | T4 landing + receipt `docs/p3-t4-synth-1.md` k4 11/12 + SG-3 golden; Title_eng drop only for genuine (synth OK without) |

## 5. ERRATA LIST — wake-cards rows refresh-2 (`3447888`) missed (count 8)

1. refresh-2 row-2 "T3 seat STOPPED mid-hunks / WAKE=RESUME" — SUPERSEDED: T3 LANDED `eb8affe`.
2. refresh-2 row-3 "T2 LANDED" only — omits R-c-landed meters (RB 12 @`:57`, A88C5A36 2); meter rows stale.
3. wake-cards-45 body keeps `0.4964` grep rows (:27, :106); refresh-2 folded no substitute-gate stamp into body (E-2 at :165 names it, greps remain live-broken).
4. DEVIATION: brief context claims refresh-2 marks `t45-post-land-recheck` + `t78-post-land-anchors` lanes MISSING — unfounded at HEAD: refresh-2 section (wake-cards-45 :228+) has no MISSING marks; both docs present in tree (`docs/p3-t45-post-land-recheck-1.md` @`593bc64`; `docs/p3-t78-postland-1.md`, re-landed after `92f7064` removal of the swept `67efe13` copy; wake-cards-8-13:11 cites `67efe13` authoritative). Closing command: `git ls-tree HEAD --name-only docs/ | grep postland`.
5. bk-arm §1 row-8 `A88C5A36==1` vs live 2 — no errata anywhere.
6. t6a-arm §1 row-9 P10 `expect EMPTY` vs live `aad13b8` — no errata on card.
7. t4-arm §5 stamp rows 1–2 (3 M / RB_CANARY_MAX 8) vs live 0 M / 12 — stamp stale-by-landing.
8. t4-arm §1 row-9 `GX_TITLE_SYNTHETIC` `expect 0` vs live 2 — banked only in t4synth-precheck/wake-cards-45, card body un-stamped.

OPEN: none beyond ERRATA-4 closing command; all identifiers above pasted live this session. Discipline: zero builds, no binaries, no -A/amend/push, no kanban; submodule gitlink `8369a016f…` untouched; working tree never read as source; six quarantined `host/` files read via `git show HEAD:` only; disc paths never printed; local_assets path-class only; identity Scott Lowry <Scott@ScottLowry.net>. Claims==stat: docs/p3-t45-arms-adjudication-1.md (1 file).
