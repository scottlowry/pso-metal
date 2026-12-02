# docs/p3-section9-fill-tracker-1.md — wake-pack §9 arm-card fill tracker

Authored @HEAD `281f4a5` (same-turn re-resolve at write), ZERO-BUILD, own-path; submodule gitlink `8369a016f` untouched (ls-tree same-turn); no builds, no -A/amend/push/kanban; Scott Lowry identity; disc paths never printed; local_assets path-class only. Sibling-lane working-tree state is disclosed read-only, never repaired or committed.

## How to read this sheet

- **FILLED** = doc exists at HEAD and landed via a commit in this repo.
- **NOT AT HEAD** = untracked (in flight, sibling-owned) or absent entirely — do NOT author, do NOT commit.
- **claims==stat** = the `Claims==stat:` line in the landing commit's message vs the actual file list in `git show --stat <sha>`. MATCH = one file claimed and one file in stat; INCIDENT = claim and stat disagree.
- **Landing sha** = `git log --oneline -1 -- <path>` (latest commit that touched the file; for swept files this is the sweep commit, noted as such).

## §9.2 table cross-check — rows 2–9 (pack rows; morning-pack §8 rows 2–8 + pack row 9)

| pack row | seat | card path | status @HEAD | landing sha / subject | claims==stat |
|---|---|---|---|---|---|
| 2 | a3-fix | `docs/p3-a3fix-arm-1.md` | FILLED | `4917411` (ARM-2, post-v11 re-arm); `540a2f3` (drift disclosure); `9f67daf` (ARM-1) | MATCH (3 commits, 1 file each) |
| 3 | R-c | `docs/p3-rc-arm-1.md` | FILLED | `10ee3ac` P3-RC-ARM-1 | MATCH |
| 4 | T2 | `docs/p3-t2-arm-1.md` | FILLED | `25ed29d` P3-T2-ARM-1 | MATCH |
| 5 | T3 | `docs/p3-t3-arm-1.md` | FILLED | `2e7eae8` P3-T3-ARM-1 | MATCH |
| 6 | brand-knob | `docs/p3-bk-arm-1.md` | FILLED | `521b458` P3-BK-ARM-1 (sweep incident) + `8d96e57` disclosure | MATCH on `8d96e57`; INCIDENT on `521b458` (lane disclosed) |
| 7 | T6a | `docs/p3-t6a-arm-1.md` | FILLED | `877ce8e` P3-T6A-ARM-1 | MATCH |
| 8 | T4-synth-subset | `docs/p3-t4-arm-1.md` | FILLED | `b8ff685` P3-T4-ARM-1 | MATCH |
| 9 | T5-capture N=121 | `docs/p3-t5-arm-1.md` | FILLED | `08a9ab2` P3-T5-ARM-1 | MATCH |

Rows 4/5/8/9 in §9.2 said "TBD-verify / no arm-card doc" at write-turn; T2, T3, T4, T5 all landed since. §9.5's T2/BK/T6a TBD-verify rows are all superseded by landings.

## Per-file detail (13 files)

### `docs/p3-t3-arm-1.md` — FILLED
- exists at HEAD: YES · landing sha: `2e7eae8` · subject: `P3-T3-ARM-1` (pre-inked T3 arm card, wake-pack row 5)
- claims==stat: MATCH (message: `docs/p3-t3-arm-1.md (1 file)`; stat: 1 file, 51 lines)
- trigger: T2 landing (chain a3-fix → R-c → T2 → T3); gate: t23 §2 plus-4 CHECKs 68 label / 67 truth; regen GUARD-miss = STOP; g9_log cap 256→512 flip; T-d PRE-TYPED single HG3.282 block (4 CHECKs, anchor :441, needle==1 @:443); cap 50 min → PARTIAL, 1 event / cap 2.

### `docs/p3-bk-arm-1.md` — FILLED (incident, lane-disclosed)
- exists at HEAD: YES · landing sha: `521b458` (sweep) + `8d96e57` (disclosure append)
- claims==stat: **INCIDENT** on `521b458` — message claims 1 file; stat swept `docs/p3-eyeball-pack-1.md` + `docs/p3-t7-arm-1.md` in addition to `docs/p3-bk-arm-1.md` (3 files); lane disclosed at `8d96e57` (MATCH, 1 file, 2 lines); consolidated at race-errata-2 `afa5fff`.
- trigger: T3 landing (chain …→ T3 → BK; wake-pack row 6); gate: fixture/genuine 13/13 + frames 24/24 + exit 37/37 (7 SKIPPED non-sega) + settled 25/25 all brands; driver 42 UNMOVED; menu 14/14; hg3 68/67; run.sh rc=0 + 14×EXIT=0; §6 pins byte-exact. Cap 40 min → PARTIAL, 1 event / cap 2.

### `docs/p3-t6a-arm-1.md` — FILLED
- exists at HEAD: YES · landing sha: `877ce8e` · subject: `P3-T6A-ARM-1` (pre-inked T6a arm card, wake-pack row 7)
- claims==stat: MATCH (message: `docs/p3-t6a-arm-1.md (1 file)`; stat: 1 file, 55 lines)
- trigger: BK landing (chain T3 → BK → T6a; wake-pack row 7); gate: P3-BRANDKNOB-LAND-1 subject + GX_LOGO_BRAND ≥1 + driver 42/41 + hg3 68/67 + g9_log cap 512 + pump-flip sites host/gx == 0 + P10 stop-3 duty (v7–v10 batch never edited gx_dl.mk / driver) + P11 mirror trio verbatim + waiver `93f0e5fa…` + gitlink `8369a016f`. Cap 40 min → PARTIAL, 1 event / cap 2.

### `docs/p3-t6b-arm-1.md` — FILLED (incident, lane-disclosed)
- exists at HEAD: YES · landing sha: `215d524` (sweep) + `281f4a5` (disclosure append)
- claims==stat: **INCIDENT** on `215d524` — message claims 1 file; stat swept `docs/p3-t8-arm-1.md` in addition to `docs/p3-t6b-arm-1.md` (2 files, 92 lines). Lane disclosed at `281f4a5` (MATCH, 1 file, 2 lines). race-errata-2 `afa5fff` covers only `521b458`/`930b86c`; `281f4a5` covers the `215d524` sweep. No amend.
- trigger: T6a landing (T6a = pump-link); gate: P3-T6A-LAND subject + INPUT_OBJS ≥3 + stub needle 0 + driver 42/41 + hg3 68/67 + g9_log cap 512 + pump-flip sites host/gx == 0 + waiver `93f0e5fa` stable. FIRES-AFTER-PACK-ROWS, NOT-NOW. Cap 25 min → PARTIAL.

### `docs/p3-t7-arm-1.md` — FILLED (swept, incident, lane-disclosed)
- exists at HEAD: YES · landing sha: `521b458` (swept — not its own commit)
- claims==stat: **INCIDENT** — the `521b458` commit it landed in claimed `docs/p3-bk-arm-1.md (1 file)`; stat included this file (+ `docs/p3-eyeball-pack-1.md`). Disclosed by lane at `8d96e57`; consolidated at race-errata-2 `afa5fff`.
- trigger: T6b landing (banked post-§8 row; FIRES-AFTER-PACK-ROWS, NOT-NOW); gate: T6b-landing verify per e5adf7e §6 (P3-T7-LAND-1 grammar) + T6b receipt figure. Cap 25 min → PARTIAL, 1 event / cap 2.

### `docs/p3-t8-arm-1.md` — FILLED (swept, incident, lane-disclosed)
- exists at HEAD: YES · landing sha: `215d524` (swept — not its own commit)
- claims==stat: **INCIDENT** — `215d524` claims `docs/p3-t6b-arm-1.md (1 file)`; stat included this file. Lane disclosed at `281f4a5`. No amend.
- trigger: T7 landing (window post-T7; banked row, FIRES-AFTER-PACK-ROWS, NOT-NOW); gate: P3-T7-LAND-1 subject + `handle_cursor_input` ≥1 + `update_title_prompt` ≥1 + `TTitleMenu` ≥1 + g9_log cap 512 + hg3 ≥74 naive (64+10 T7) + pump-flip under host/input only + waiver `93f0e5fa` + gitlink `8369a016f`. 3 legs (T8a/T8b/T8c), 3 ev / cap 4, cap 25 min/leg, T8c cap +1 for pmf host-shape retry.

### `docs/p3-t9a-arm-1.md` — NOT AT HEAD (untracked, in flight)
- exists at HEAD: NO (no commit; untracked working-tree file — sibling-owned, do not touch, do not commit)
- claims==stat: —
- trigger: T8 landing (post-T8; banked row); gate: T8C-LAND subject + 15 epi assets (`host/bringup/local_assets/`) + `ControllerInputContext *pad` lines + `title_scene_instance` ≥1 + g9_log cap 512 + `TTitleMenu` ≥1 + `p9_counted_scene_mint(5);` ==1 + H1–H7 quote anchors + waiver `93f0e5fa…` + gitlink `8369a016f`. Cap 25 min → PARTIAL, 2 ev / cap 3.

### `docs/p3-t9b-arm-1.md` — STILL-MISSING (absent entirely)
- exists at HEAD: NO (no commit, no working-tree file)
- claims==stat: —
- trigger/gate: not authored — no doc exists. Brief `2c22284` (PARTIAL@cap, v8 [post-v8] re-anchor seat-time-due; §12 drift: f82e564 CODE landed mid-lane ⇒ waiver datum `93f0e5fa…`) exists but no arm card. Do not author here; other lanes own.

### `docs/p3-rc-arm-1.md` — FILLED
- exists at HEAD: YES · landing sha: `10ee3ac` · subject: `P3-RC-ARM-1`
- claims==stat: MATCH (message: `docs/p3-rc-arm-1.md (1 file)`; stat: 1 file, 40 lines)
- trigger: a3-fix landing (~13:55–14:30 window; pack row 3); gate: a3-fix-landing verify (subject grep A3FIX; E2 receipt TI 0.2625/CANARY 0.6851 both-present + ≤0.005 deviation rule; menu :57 RB_CANARY_MAX == 8; driver CHECK naive 42 + call-site-anchored 41; pin trio doc-row + landing-msg zero-pin-move declaration). Menu 14/14 post-landing; spawn +4 after :397. Cap 25 min → PARTIAL, 1 ev / cap 2.

### `docs/p3-t2-arm-1.md` — FILLED
- exists at HEAD: YES · landing sha: `25ed29d` · subject: `P3-T2-ARM-1`
- claims==stat: MATCH (message: `docs/p3-t2-arm-1.md (1 file)`; stat: 1 file, 39 lines)
- trigger: R-c landing (~15:15 window; pack row 4); gate: R-c-landing verify (subject grep RC-RESEAT; P6 RB_CANARY_MAX 12 content gate; menu post-R-c CHECK==9 = 14/14 legs + A88C5A36 proxy; driver 42/41 UNMOVED; trio doc-row sed 161–163 + declared-pin-move exception; waiver `93f0e5fa` stable). banner/S1/S2/bound-1/walk-end receipt legs + two-source fnv `0xFC1F1EB79CB71A66`; g9_log[256]==1 T3-unlanded marker; era-pin move = STOP. Cap 50 min → PARTIAL, typ 2 / cap 4.

### `docs/p3-a3fix-arm-1.md` — FILLED
- exists at HEAD: YES · landing sha: `4917411` (ARM-2, post-v11 re-arm) + `540a2f3` (drift disclosure) + `9f67daf` (ARM-1)
- claims==stat: MATCH on all 3 commits (1 file each; 30 / 1 / 9 lines)
- trigger: seat-4 (v11 batch `f82e564`) landing — pre-inked card armed-and-waiting (branch F); gate: landing verify (REPIN-V10/V11-SEAT subject grep; waiver `93f0e5fa` full-hash + submodule `8369a016f` detached-sync; run.sh rc=0 receipt-in-msg else stop-datum); E2 deviation legs TI 0.2625/CANARY 0.6851 (>0.005 ⇒ stop-1 fallback leg); STOP-3 leg floor 0.500 = midpoint 0.4964; RB_CANARY_MAX 7→8; menu 13/13 leg-count. Cap 45 min → PARTIAL, 1 ev / cap 3.

### `docs/p3-t4-arm-1.md` — FILLED
- exists at HEAD: YES · landing sha: `b8ff685` · subject: `P3-T4-ARM-1`
- claims==stat: MATCH (message: `docs/p3-t4-arm-1.md (1 file)`; stat: 1 file, 37 lines)
- trigger: T2+T3 landing (wake-pack §9 order rows 4→5→8; pack row 8); gate: T2+T3 landing verify (P3-T2-SEAT-1 / P3-T3-SEAT-1 subject-anchored greps + g9_log 512 + hg3 truth 67 + GX_TITLE_SYNTHETIC absent-precondition check) + SG-1 era re-extract byte-for-byte vs ps2 §1.1 + synth pair fnv `0xFC1F1EB79CB71A66` + Title_eng 0 (synth-subset ONLY, stop-9) + k4 0→11/12. Cap 45 min → PARTIAL, 3/4 events (§8 row 8).

### `docs/p3-t5-arm-1.md` — FILLED
- exists at HEAD: YES · landing sha: `08a9ab2` · subject: `P3-T5-ARM-1`
- claims==stat: MATCH (message: `docs/p3-t5-arm-1.md (1 file)`; stat: 1 file, 36 lines)
- trigger: T4 landing (wake-pack §9 order, row 9); gate: T4-landing verify (P3-T4-SYNTH-1 subject-anchored grep + k4 11/12 receipt-pin + SG-3 wire-stream golden present — fnv1a64 color0-stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120 — + Q1 title-surface shape) + determinism double-run FIRST + wire-stream gate greps Q2 receipt same-turn + OUTDIR-outside-repo hard stop + waiver `93f0e5fa`-only. Cap 35 min → PARTIAL, 1–2 ev / cap 2.

## Claims!=stat incidents — disclosure only (no amend)

1. **`521b458` (bk-arm)** — claimed `docs/p3-bk-arm-1.md (1 file)`; stat = `docs/p3-bk-arm-1.md` + `docs/p3-eyeball-pack-1.md` + `docs/p3-t7-arm-1.md` (3 files). Both swept files legitimate, content intact, no rewrite/amend; lane disclosed at `8d96e57`; consolidated at `afa5fff` (race-errata-2).
2. **`215d524` (t6b-arm)** — claimed `docs/p3-t6b-arm-1.md (1 file)`; stat = `docs/p3-t6b-arm-1.md` + `docs/p3-t8-arm-1.md` (2 files). Lane's message claims the untracked T8 card "stayed out" — it did not. Lane disclosed at `281f4a5` (own-path append). No amend.

## Banked-row arm-card status (wake-pack §9.3)

| banked row | brief | card status |
|---|---|---|
| T6b | `5c9f4db` (+`fd16fac`+`88e4c48`+`1fe277b`) | FILLED @ `215d524` (incident; lane-disclosed @ `281f4a5`) |
| T7 | `e5adf7e` (+`e13b9ca`) | FILLED @ `521b458` (incident; lane-disclosed @ `8d96e57`) |
| T8 | `4067bca` (+`5916d96`) | FILLED @ `215d524` (incident; lane-disclosed @ `281f4a5`) |
| T9a | `76ec006` (+`b14dbad`) | NOT AT HEAD — untracked |
| T9b | `2c22284` (PARTIAL@cap) | STILL-MISSING — absent entirely |

## STILL-MISSING at HEAD (do NOT author here)

- `docs/p3-t9a-arm-1.md` — untracked (sibling-owned, in flight)
- `docs/p3-t9b-arm-1.md` — absent entirely

## Wake-pack §9.5 superseded/stale rows (re-read at HEAD `281f4a5`)

- **ERRATA-6** — landed `00d449e` (already superseded by 9.6; not re-verified here).
- **T2/BK/T6a arm cards** — T2 FILLED @`25ed29d`; BK FILLED @`521b458`; T6a FILLED @`877ce8e` — all TBD-verify rows superseded by landings.
- **T9b brief `2c22284`** — PARTIAL@cap §12 drift stands; do not dispatch past that row without re-verify.
- **Banked rows** — T6b/T7/T8 FILLED (incidents, lane-disclosed); T9a/T9b NOT FILLED — TBD-verify `git log --oneline -1 -- docs/p3-t9a-arm-1.md` / `docs/p3-t9b-arm-1.md`.
- **Next wake after GREEN** — a3-fix (row 2) is next — `9f67daf` + `4917411` ARM-2, rc-arm card `10ee3ac` fires at a3-fix landing; R-c (row 3) armed on that landing.

## Working-tree state @write-turn (disclosed, never repaired)

- `git status --porcelain`: untracked `docs/p3-t9a-arm-1.md` (sibling-owned), `docs/p3-section9-fill-tracker-1.md` (this file), `scratch/`, `build/bringup build/gxdl build/gxwindow build/input build/vi_branch` (never read as source, never committed).
- HEAD `281f4a5` — t6b-arm disclosure; gitlink `8369a016f` held.
