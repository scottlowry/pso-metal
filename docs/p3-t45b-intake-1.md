# P3-T45B-INTAKE-1 — back-half ladder seats pre-typed: T4-synth-subset + T5-capture (N=121) intake cards, ledger §5 format, collision rows vs live v8 batch (2026-12-01)

Zero-build intake lane (card t45b-intake). Repo HEAD `2a1b37d` verified same-turn (`git rev-parse`);
submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` same-turn (`git ls-tree HEAD
external/pso-decomp`; checkout never read). Sheets consumed IN FULL this turn: p3-t45-intake-1,
p3-t4-presheet-1, p3-t4b-presheet-1, p3-t5-census-1, p3-synth-title-1, p3-synth-epi-1,
p3-morning-pack-1 §8, p3-meter-ledger-1 §5 (+§0 law, §4 pins, ERRATA-1/2/3),
p3-link-surface-audit-1 (T4 = HOLD row: conditional re-anchor + pixel gates), p3-repin-426-6 §6,
p3-repin-426-5 §2. Queue position per morning-pack §8 rows 8/9/10 (T6a → T4-synth-subset →
T5-capture → owner eyeball). **Link-surface HOLD honored: this card types the synth-walkable
subset only; every era-pixel/footage/genuine leg stays owner-supply gated.**
Discipline: zero builds, zero launches, zero capture runs, zero disc reads; disc paths never
printed; local_assets path-class names only; own-path add exactly this one file; no -A, no amend,
no push, no kanban; Scott Lowry identity; 13 dirty v6-baseline files never touched (all host reads
via `git show HEAD:<path>`).

## 1. LIVE-VERIFIED INTAKE FACTS @HEAD `2a1b37d` (this turn; `git show HEAD:` content, never dirty tree)

| Meter | @HEAD now | Law |
|---|---|---|
| hg3_trial | **truth 63 / label 64** | call-site grep: `grep "CHECK(" \| grep -vc '^\s*#'` = 63; naive `grep -c` = 64; the one decl line is the `#define CHECK(...)` (ledger §0) |
| menu | file-grep 8 (NOT the meter) | meter = run.sh printf 13/13 today; **14/14 expected at these seats** (R-c row 3 lands +1; C3) |
| driver | naive grep **42** | `gx_logo_driver.cpp`; brand-knob "42 stays 42" (C5) |
| title suite k4 | **0** | `gx_title_dl.h`/`gx_title_driver.cpp` ABSENT at HEAD (fatal), preview.sh ZERO title hits, `gx_dl.mk` ZERO `title:` target — all verified this turn |
| g9_log cap | 256 | T3-unlanded marker (`hg3_trial_seam.cpp:28-29` @HEAD); T3 row 5 lands 256→512 |
| waiver header @HEAD | sha256 `d4382fcd0659357f…` | committed header still old pin; v8 batch lands `93f0e5fa` (stop-3 B4 byte-exact, C6) — post-v8 seats grep `93f0e5fa`, never either-move by a T4/T5 lane |

**Queue-arithmetic expectation at these seats (ILLUSTRATIVE — post-v8 re-grep at seat HEAD is a
seat duty per stop-3-class law + ledger §0 "intake greps govern"):** hg3 truth **67 / label 68**
(= 63 + T3's +4 per ERRATA-3 `b591551`; morning-pack row 7 "67/68 queue-expected" grammar), menu
14/14, driver 42, frames 24/24·exit 37/37·settled 25/25. 285/286-flip adds (n286=8 pinned, C1)
are NOT in HEAD content (truth 63 live) and NOT in §8 rows 1-10; if routed before T4, absolutes
shift — deltas hold, receipt states grep figure. T4/T5 add ZERO hg3 CHECKs (title-suite only) ⇒
intake == landing for hg3/menu/driver/frames at both seats.

## 2. CARD 1 — T4-synth-subset seat (morning-pack §8 row 8; sheets p3-t4-presheet-1 + p3-t45-intake-1 §2 + p3-t4b §2/§3 subset)

```
T4-synth-subset @intake: re-grep ALL §1 figures at seat HEAD post-v8 (expected hg3 67/68 truth/label,
  menu 14/14 printf, driver naive 42, frames 24/24·37/37·25/25, k4=0) — ALL Δ0 at this landing; k4
  truth=printf / label=naive grep of new title files (+1 per CHECK-macro decl); land k4 = 11 (row-8
  LANDABLE enumeration SG-1/2/3/5 + SG-R1/2/3/5 + HOLD-a3×3 loud-SKIP) or 12 (t45 §3 SG-4-partial
  leg counts) — TBC by §6 OQ-1, PINNED at landing receipt.
MUST NOT: §4 pin table any member (incl. gitlink 8369a016f, waiver BOTH d4382fcd@HEAD/93f0e5fa@post-v8,
  c5dbc75d/18011B + d5ede9bb/29799B + 0da56e92/12082B trio, L9 fnvs) — any move = collision STOP; no
  hg3/menu/driver/frames meter drift (stop-6 re-anchored); no ±0 era-pixel cell gate, no rings/SG-R4
  emission, no title-genuine pixel claim (supply 0/12; HOLD-a3 = loud-SKIP, never silent-pass).
MAY: NEW host/gx/dl/gx_title_dl.h + gx_title_driver.cpp; gx_dl.mk `title:` target row (`:33` menu-row
  grammar); preview.sh `title-synth`/`title-genuine` subjects (genuine exits 3 loud-UNAVAILABLE
  pre-bytes); title suite 0→11/12; CPU-composite additive model per T4 §5 B1 opaque-deviation policy.
```

**Numbered stops (any ⇒ STOP, receipt, never paper over):**
1. T2/T3 SEATS unlanded at intake (g9_log still 256 / hg3 still 63-truth) ⇒ seat does not start (T4 §6 stop-1 / H-3).
2. v8 batch unlanded or §5 linked-probe (426-6) not green at seat HEAD ⇒ does not start — baseline links NO without v8 (426-6 receipt).
3. Post-v8 re-grep governs: every §1/@intake figure re-run at seat HEAD before typing (stop-3-class law; C4 — sheet-written 63/13 baselines are stale by queue).
4. SG-1 era ranges re-anchor at gitlink `8369a016f` (tip ranges per t5-census §2 flags: tables `:56-79`/`:102+`, dispatch `262-271`, run_task `274-302`, ctor `321+`); old-pin `6b38b53837` cites are STALE-PIN (link-surface T4 HOLD row); drifted range without mapped twin ⇒ STOP that slice only, pin-flag receipt.
5. preview.sh `:54-55` zone: brand-knob (row 6) first-lander ⇒ re-anchor by needle quote, never line number (t45 §1 / brand-knob §8-1 grammar).
6. `Title_eng.prs/.gvm` absent (supply census 0/12 stands per 78eacf8 re-list) ⇒ every pixel leg fail-loud SKIP; no placeholder in an owner-judgment frame (census stop-1 / T5 stop-1).
7. Any §4 pin move (either waiver sha) ⇒ STOP, disclose, revert, never re-pin blind (brand-knob §8-2); waiver move needs Scott's explicit OK (supply §B law).
8. Ring leg out of scope: SG-R4, B4/B5 emission, tex-bind seq 11,12,12,12,12 = `title-genuine` only; E4 unspendable without a named trip (T4 §6 / T4b §3).

## 3. CARD 2 — T5-capture seat N=121 (morning-pack §8 row 9; sheets p3-t5-census-1 §1 + p3-t45-intake-1 §4)

```
T5-capture @intake: same Δ0 set re-grepped post-v8+post-T4 (expected hg3 67/68 truth/label, menu 14/14,
  driver 42, frames suite unmoved); k4 intake = T4-synth-subset LANDING RECEIPT figure (11 or 12 —
  intake grep governs, not this card); land k4 +1-2 (blink ±0 CHECK + planted wrong-texid canary
  permanent-vs-trip-only per t45 OQ-1) ⇒ terminal k4 pinned at THIS receipt.
MUST NOT: hg3/menu/logo/frames meters; §4 pin table (any move = STOP); repo-committed capture bytes —
  OUTDIR must live OUTSIDE the repo, preview.sh `:59-60` refuses in-repo OUTDIR exit-2 (verified @HEAD
  this turn); no INPUT_OBJS link into gx_title (T5 stop-5); no silent view_scale 0.85 fix (OQ-5).
MAY: title suite grows (+1-2 CHECK legs in T4's own files); GX_TITLE_EXIT leg runs; capture artifacts
  under /tmp OUTDIR path-class (t45 §4 block); owner-eyeball scheduling of the synth capture.
```

**N=121 capture protocol (cite t45 §4 line 1 + t5-census §1; typed here, RUN AT SEAT ONLY — zero launches this lane):**
```
GX_TITLE_EXIT=121 sh host/gx/preview/preview.sh title-synth 1
  # subject exports GX_TITLE_SYNTHETIC=1 + host/bringup/local_assets/title_synth.gvm
  # (path-class; GX_TITLE_SLICES intentionally UNSET per synth-title §5 — sidecar never feeds
  #  title_eng.slices.json expectations)
  # OUTDIR default /tmp/preview-title-synth-<stamp>; in-repo OUTDIR refused (:59-60)
  # N≥121 = full frame%120 sine period + wrap frame; wave anchors f=0→127, 30→255, 60→127,
  # 90→0, 119→120 (T4 §1.4/SG-3); static single-frame is NOT the era's title (t5-census §1)
# genuine leg (owner-acceptance class) stays exit-3 loud-UNAVAILABLE until Title_eng lands:
#   N=171 (pulse window frame%300∈[150,170]) / N=901 (one ring revolution) — genuine-only variants,
#   not tonight, never synth-substituted.
```

**Numbered stops:**
1. T4-synth-subset unlanded (no `gx_title` binary / preview subjects) ⇒ seat does not start (row-9 order "after T4").
2. Captures NEVER written into the repo; artifacts stay OUTDIR-outside (proof frames never committable — t5-census §1 OUTDIR law, live-verified).
3. `title-genuine` with no bytes ⇒ owner-eyeball STOP (T5 §6 stop-1); tonight's eyeball artifact = SYNTHETIC-marked N=121 capture only; driver receipt prints `SYNTHETIC title supply — NOT era art`.
4. Post-v8/post-T4 re-grep: k4 intake from T4's landing receipt; this card's numbers are estimates (per-lane law).
5. Driver-side pump temptation ⇒ STOP (T5 §6 stop-5); title present rung needs no input (wave is frame-driven).
6. Any §4 pin move ⇒ collision STOP.

**Owner-eyeball exit row (morning-pack §8 row 10):** post-queue, 0 events — owner views the
N=121 `title-synth` capture (SYNTHETIC PNG, honesty table per t45 §4: geometry/motion era-law
typed, pixel values synthetic silhouette); owner's word closes the rung. Era-art acceptance
remains STOPPED pending `Title_eng` bytes (supply ask row 13 stands) — the synth eyeball settles
shape/wave/motion-set (OQ-1) and view_scale 1:1-vs-0.85 (OQ-5), nothing pixel-era.

## 4. MUST NOT MOVE pins (ledger §4; collision STOP on any move)

composite `c5dbc75d…bbdf2fb`/18011 B · capture `d5ede9bb…`/29799 B · canvas `0da56e92…`/12082 B ·
submodule gitlink `8369a016f` (pin bump = row B only, HELD until #432 land-or-die) · waiver
`93f0e5fa` post-v8 (d4382fcd if v8 unlanded) — any hash move beyond `93f0e5fa` needs Scott's
explicit OK · L9 fnvs: L9-C2 `0x40CAE59E0D47FF9C` · L9-G1 pair `0xFC6DDD85…` · L9-H1
`0x0D55D692…` · L9-F1 `0x652A191B…`/`0x1228EAD3…` · supply goldens sinbd `0x580CC3F5…` /
hyouji_a `0x7818A36A…` / font `0xBD4DD1C8…` · `L9S2_*` census macros (gx_logo_driver.cpp never
opened) · run.sh 14×EXIT=0 · all non-hg3/non-menu/non-title suite meters.

## 5. Collision rows vs the LIVE v8 seat batch (surface from p3-repin-426-6 §6 + p3-repin-426-5 §2)

| v8 batch file surface | T4/T5 surface | verdict |
|---|---|---|
| NEW `host/bringup/include/dolphin/mtx/GeoTypes.h`, `dolphin/mtx.h`, `docs/p3-repin-426-6-linked-probe.sh` | none | disjoint |
| MOD `host/bringup/include/ladder5/6/7/9 prelude headers`; `host/bringup/{gen_ladder6_slices.py,ladder5_seam.cpp,ladder5_test.cpp,hg3_trial_seam.cpp,hg3_walk_seam.cpp,hg3_heap_supply.cpp,ladder7_seam.cpp,ladder7_test.cpp}`; `host/input/include/pso_input.h`; `hg3_trial_test.cpp` (none — v8 Δ0 there) | none — T4/T5 open no bringup/host-input file | disjoint |
| `input.mk:25-26` + `vi_branch.mk:48` allow-list rows; REGEN glue×5 + pump manifest (`input_slices.sha256`) | `gx_dl.mk` + `preview.sh` are T4's — **different mk files** | disjoint |
| 13 dirty v6-baseline files land untouched in v8's one disclosed commit (waiver `93f0e5fa` rides it) | T4/T5 never touch them | disjoint |

**Verdict: file-surface DISJOINT** — v8 never opens `host/gx/**`; T4/T5 never open
`host/bringup/**` or `host/input/**`. Named non-file overlaps: (a) v8's hg3-linked-probe gate is
these seats' precondition (stop-2 both cards); (b) v8 landing moves the waiver sha to `93f0e5fa` —
T4/T5 intake greps that, doesn't own it; (c) `preview.sh :54-55` shared zone is brand-knob↔T4
(row 6 before row 8, first-lander law, stop-5) — NOT v8; (d) v8 regen fnv moves touch no title
artifact (k4=0 today, verified). Zero-move promises: both cards promise zero §4 pin moves ⇒ any
moved sha at seat time = free collision detector.

## 6. Open items / disclosures

1. **k4 11 vs 12** at T4-synth-subset landing: row-8 LANDABLE enumeration excludes SG-4; t45 §3 counts SG-4-partial as a leg. Intake-greps-govern; landing receipt states grep figure.
2. Post-v8 re-grep duty: §1 absolutes are authored at `2a1b37d` pre-v8; every seat re-runs them (stop-3 both cards; stop-3-class law).
3. Salvage: no `docs/p3-t45b-intake-1.md` existed (untracked-absent, `log --all` path-scoped empty) — authored from zero.
4. t45-intake-1 §3 k4 trajectory (5→13→14/15) assumed separate T4/T4b full seats; row-8/9 merged synth-subset grammar supersedes for tonight (11/12 → +1-2 terminal).

Discipline: zero builds, zero launches, zero capture runs; era reads object-level none this lane
(all facts via landed docs + `git show HEAD:<path>`); disc paths never printed; local_assets
path-class only; submodule checkout + gitlink @`8369a016f` untouched; 13 dirty v6 files untouched;
own-path add exactly this one file; no -A, no amend, no push; no kanban; Scott Lowry identity.
*Claims==stat: docs/p3-t45b-intake-1.md*

## 7. ERRATA — P3-BACKHALF-RECONCILE-1 fold (append-only; needles re-verified count==1 @HEAD `31c7042` this turn)

- **E1 (stop-4 + header HOLD stale):** §2 stop-4 premise "old-pin `6b38b53837` cites are STALE-PIN
  (link-surface T4 HOLD row)" is SUPERSEDED — p3-t4-synth-presheet-2 (`718b545`) §1 machine-cleared
  the era re-anchor at `8369a016f` (zero unmapped needles; its §4 stop-4 self-states "DISCHARGED by
  §1") — STOP-4 cannot fire on paper; seat same-turn re-extract duty (ps2 B4) carries. Header
  "Link-surface HOLD honored" now binds ONLY the owner-supply half (pixel/footage/genuine legs stay
  A-2 gated), never era-re-anchor. T4 seat sheet set = t4 presheet + `bfa03cd` §2 + `718b545`
  (byte-typed hunks + SEAT-READY YES); morning-pack row-8 authority pointer omission = RECOMMENDED-R1.
- **E2 (§3 exit row "post-queue"):** means post-§8-rows 1–9. T6b/T7/T8/T9a/T9b are banked AFTER row
  10 with no §8 rows (t78 §7, t9a §7, ERRATA-4 §D) — the eyeball does not gate on, and is not gated
  by, that chain. Era-pixel acceptance still STOPPED pending `Title_eng` bytes.
Claims==stat (this fold): docs/p3-t45b-intake-1.md (append-only, zero builds, gitlink untouched @`8369a016f`).
