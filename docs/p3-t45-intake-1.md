# P3-T45-INTAKE-1 — T4/T4b/T5 intake freshness: drift check vs post-authoring landings, synth-walkable subset, k4 suite meter, T5 capture protocol, footage-gate map (2026-11-30)

Zero-build intake card (card t45-intake). Repo HEAD `68f3fe9` verified same-turn (`git rev-parse`);
submodule gitlink `8369a016f` same-turn (`git ls-tree HEAD external/pso-decomp`; checkout never read).
Salvage: `docs/p3-t45-intake-1.md` untracked, `log --all` path-scoped empty, scratch clean — complete-from-zero.
Sheets consumed IN FULL this turn: p3-t4-presheet-1 (@`1f9856f`), p3-t4b-presheet-1 (@`c317ce5`,
`05aecc9` start-of-lane), p3-t5-census-1 (@`c694b46`), p3-title-supply-1 §4/§5, p3-synth-title-1 §5,
p3-synth-epi-1 §5 (GX_EPI_* check), p3-swapin-1 §3/§5, p3-meter-ledger-1 §1/§5/§6 (k4), p3-brand-knob-1
(preview.sh dispatch family). Drift bands machine-checked this turn (`git diff --name-only <auth-HEAD>..HEAD |
grep -v ^docs/`). Brief typo disclosed: `cb1fda` does not resolve; brand-knob authoring HEAD is `f3fc36a`
(ancestor OK). Local_assets machine-listed (29 entries, path-class names only): `title_synth.gvm` +
`title_synth.slices.json` present, 7 `epi_*_synth.gvm` + `epi_addrawlinetask_synth.prs` + sidecars present,
`Title_eng.*` ABSENT — 0/13 supply census stands. Discipline: zero builds, zero launches, zero disc reads;
disc paths never printed; local_assets path-class names only; own-path add exactly this one file; no -A,
no amend, no push; no kanban; Scott Lowry identity; 13 dirty v6 files never touched (all reads `git show`).

## 1. FRESHNESS VERDICT — per-needle, at HEAD `68f3fe9`

**Band facts (machine this turn):** preview.sh md5-identical `c694b46`..HEAD (zero title hits re-verified,
zero epi hits, zero BRAND lines — brand-knob seat NOT landed). Non-docs drift exists only in T4's band
(`1f9856f..HEAD` = v5/v6-era landings touching `gx_logo_driver.cpp`, `hg3_trial_seam.cpp`, bringup/gen files);
T4b band (`c317ce5..HEAD`) and T5 band (`c694b46..HEAD`) are README/.mailmap-only. Every host cite consumed
by all three sheets was spot re-verified THROUGH the drift anyway:

| Needle (sheet cite) | Live @HEAD | Verdict |
|---|---|---|
| `gx_menu_dl.h:93-109` builder + `:31-39` W()-law (T4 §2, T4b B3) | signature @:93, pad-to-32 @:108, `GX_MENU_LISTB_WORDS 32u` @:42 | VALID |
| `gx_dl.mk` `menu:` row `:33` grammar; zero `title:` target; zero INPUT refs (T4 §2, T4b B6, rd-seq) | `:33 menu:`, no `title:`, no INPUT | VALID |
| `gx_logo_driver.cpp` `compose_settled_plate` :627; `GX_LOGO_GVR` getenv :663; `L9S2_X0` :495; counted `controller_stuff` :90 | all @cited lines | VALID through band |
| `hg3_trial_seam.cpp` `i:sin`+`g9_sin_arg` :166; `g9_title_ctor` shell :182 | both @cited | VALID |
| preview.sh dispatch family `:6` usage, `:54` case, `:55` usage-repeat, `:59-60` OUTDIR law (T5 §1) | byte-identical md5 | VALID |
| `hg3_trial_test.cpp` naive grep = **64** (truth 63) | grep this turn | live-verified; C4/C3 apply at seat (see §5) |
| T5 §3 gap table (zero `TTitleMenu`/`gx_title` host hits; `gx_title_dl.h`/`gx_title_driver.cpp` absent) | `git grep` zero, files absent | VALID — F-chain still MISSING wholesale |
| T4 §3 H-3 "T2/T3 presheets not on disk" | `docs/p3-t2-presheet-1.md`, `docs/p3-t3-presheet-1.md` NOW tracked | DRIFTED-as-fact only; HOLD stands (presheets landed ≠ T2/T3 SEATS landed) |
| T4 era cites @`6b38b53837` | v5 landed; gitlink `8369a016f`; `text_803DD5E0.cpp` absent at tip (synth-title §verified) | STALE-PIN — intake re-anchor by §1.5/[post-v5] tables; SG-1 ranges re-type @tip (T5 §2 flags: tables :56-79/:102+, dispatch 262-271, run_task 274-302, ctor 321+) |
| T4b/T5 [old-pin] rows | already pin-marked `8369a016f` with [post-v5] deltas | VALID (authored at pin) |

**synth-epi check (task-mandated):** `GX_EPI_*` contract (synth-epi §5: 8 hooks + gate) shares ZERO names
with `GX_TITLE_*`; `epi_f256_ad_eng_synth.gvm` (N3 cursor) is a distinct artifact from `title_synth.gvm`
despite the f256_ad name family — basename-precedence law (swapin §3.1) keys on era names only. No epi
subjects in preview.sh today. Verdict: synth-epi landing drifts NOTHING in T4/T4b/T5; it extends the
namespace ladder swapin §3 already cites.

**preview.sh collision rows (task 1, 4-line dispatch family):** `:6` usage, `:54` case, `:55` usage-repeat,
`:59-60` OUTDIR-exit — plus the `:117` elif dump-hook chain and `:321` iter dispatch, one shared hunk zone.
Claimants: brand-knob §3 (BRAND validation after :54-55 + :19-30 usage append + :153-155 SETTLED-adjacent
log), T4/T5 (title-synth/title-genuine subjects in SAME case line + usage lines; separate block per census
open-Q 5), T4b explicitly ZERO preview/mk delta (B6 — dispatch family is T4's). R-c/R-c' do NOT edit
preview.sh (swapin §4 file list = `gx_menu_driver.cpp` only) — the R-c∩T4/T5 "collision" is textual: R-c-era
docs cite the case/usage lines as-unmodified while T4's hunk rewrites them. Sequence rows: first-lander law —
brand-knob vs T4 both queued, neither landed; whoever lands first, the later lane re-anchors by needle quotes
(brand-knob §8-1 grammar), never by line number. mk zone: T6a MAY move `gx_dl.mk` link rows (ledger §5) —
T4's new `title:` target rides the same file, same law.

## 2. T4 STRUCTURAL-SUBSET CARD — what lands on synth `f256_ad` WITHOUT real bytes

swapin §5 law: T4 is the ONLY lane that STOPs on bytes (T2 lands fully on synth; census stop-1 survives
for T4 alone); synth retires-to-fixture, never owner artifact. On `title_synth.gvm` (texid 0 `f256_ad` only,
count-override nbTexture 21→1, byte-identical entry-0 name, all other texids unbound → any non-0xA draw
fails loud, supply §4 / synth-title §6):

**LANDABLE on synth (no bytes):** SG-1 (compile-time table byte-identity — supply-INDEPENDENT by design,
supply §4 gate-compatibility), SG-2 (PRESS START quad builder == concrete LIST-B, word-level memcmp),
SG-3 (alpha-wave color0 byte stream over 121 frames — wire-level, texel-independent), SG-5 (synth
silhouette shape gate by definition), driver+tables+builders+mk `title:` target+preview subjects (E1),
T4b builder-memcheck legs SG-R1/R2/R3/R5 (emitted-LIST-B words vs §1.5 worked lists — pure f32/word law,
T4b §1.4 split), HOLD-a3 rows as loud-SKIP CHECKs (denominators identical, brand-knob §2 H5 grammar).

**STILL GATED (state exactly):**
1. **Era-pixel acceptance — STOPped on synth (census stop-1 / T5 stop-1):** every ±0 era-pixel cell gate,
   all texids≠0 (banner 1/2, blend 3-10, tiles 13-20, rings 11/12, pulse 12) — fail-loud on synth, no
   placeholder may stand in an owner-judgment frame.
2. **Full title walk / SG-4 whole-vector:** pulse+blend+rings+overlay cannot emit on synth (unbound binds)
   → 22/23-GXBegin walk stats gate only under `title-genuine`; synth-side SG-4 covers the PRESS START leg
   emission stats only. T4b SG-R4 (tex-bind seq 11,12,12,12,12) likewise genuine-only (B5: ring slices bind
   only under `title-genuine`).
3. **H-1/H-2 pixel VALUES + per-slice dims/formats** — bytes-time (GVRT fmt discovery, stop-2 armed on
   arrival; RGB5A3/TLUT routing conditional, a3 lane owns law verdict).
4. **H-4 state-2 look, H-5 post-PRESS-START look** — bytes + footage (§5 map).
5. **T5 owner-eyeball gate** — needs `title-genuine` bytes AND owner judgment; synth capture is SG-5-shape
   duty only, never counts as owner artifact (T5 §1 capture-model rule).
6. **T4 stop-1 (seat order):** T2/T3 SEATS unlanded today ⇒ structural subset is paper-legal, seat start
   still held (H-3 grammar; v7 verdict NOT seat-ready, v7b live).

## 3. k4 — TITLE-SUITE METER, machine-derived from sheets (closes ledger §6 item 2 as a proposal)

| landing | adds | legs | k4 after |
|---|---|---|---|
| **T4** | +5 | SG-1, SG-2, SG-3, SG-4 (partial: synth-side stats), SG-5 — T4 §4 five named gates; canaries are planted trips, not denominators (T4 SG-3 canary, rb-integration law) | **5** |
| **T4b** | +8 | SG-R1..R5 (5) + HOLD-a3 (i)(ii)(iii) loud-SKIP CHECKs (3, denominators identical) — T4b §3 table | **13** |
| **T5** | +1-2 | blink ±0 CHECK + planted wrong-texid canary (landplan :228, ledger row 10, T5 card) | **14 or 15** — terminal figure pinned at T5 landing receipt (ledger §6-2 duty stands) |

All three cards: every other suite meter Δ0 (hg3/menu/frames/driver per ledger §5 rows 8-10, with C3/C4
intake re-anchors: menu 14, hg3 intake-grep not stale 63). Landplan "est 10-20" for k4 is superseded by
this machine count (5 at T4 landing — below band because SG legs are word/structure gates, one CHECK each;
13-15 terminal sits inside band).

## 4. T5 CAPTURE PROTOCOL CARD (typed; run at seat only — zero launches this lane)

```
# 1) SYNTH blink leg (legal without bytes; PNG marked SYNTHETIC; NEVER owner artifact)
#    subject exports GX_TITLE_SYNTHETIC=1 + title_synth.gvm (supply §5; synth-title §5 env block:
#    GX_TITLE_SLICES intentionally UNSET)
GX_TITLE_EXIT=121 sh host/gx/preview/preview.sh title-synth 1
#    OUTDIR default /tmp/preview-title-synth-<stamp> (:59); in-repo OUTDIR refused (:60)

# 2) GENUINE multi-frame capture (owner-acceptance artifact; exit-3 loud-UNAVAILABLE until Title_eng lands)
OUTDIR=/tmp/preview-title-genuine-<stamp> GX_TITLE_EXIT=171 \
  GX_TITLE_GVM=<local_assets path-class>/Title_eng.gvm \
  GX_TITLE_SLICES=<local_assets path-class>/title_eng.slices.json \
  sh host/gx/preview/preview.sh title-genuine 1

# 3) T4b ring-motion addendum (genuine only, rings period 900): GX_TITLE_EXIT=901 variant of (2)
```

**Frame counts (era-law minimums):** N≥121 = full `frame%120` sine period + wrap frame (wave anchors
f=0→127, 30→255, 60→127, 90→0, 119→120; T4 §1.4/SG-3) — T5 §1 states N≥121 as the acceptance minimum;
N≥171 adds the pulse flash window `frame%300∈[150,170]` (T5 §5: wave+pulse = tonight's motion set);
N=901 one full ring revolution (θ(900)≡0) — T4b genuine pass. Static single-frame capture is NOT the
era's title (T5 §1: title ≠ logo plate; present re-emits per frame).

**Honesty table (per element, first landing — T5 §1 rule, re-verified against synth-title §6):**

| Element | Geometry/motion | Pixel values | Capture path |
|---|---|---|---|
| PRESS START (rec 0xA) | era-law typed (t4 §1.4 LIST-B; wave SG-3) | synthetic silhouette (checkerboard, NOT art) until bytes | (1) synth; (2) genuine after bytes |
| banner/tiles/rings/pulse | era-law typed (t4 §1.2/§1.5; t4b §1.3) | era pixels ONLY via `title-genuine`; unbound on synth → fail loud | (2)/(3) only |
| menu rows 0xB..0xE | era-law typed | pixels + text-baked question (census OQ2) HOLD | (2) + bytes-time |
| wave alpha byte | wire-true (color0 stream) | n/a — word-level, synth-legal | (1) |

No synthetic-color placeholder may stand in an owner-judgment frame; driver receipt prints
`SYNTHETIC title supply — NOT era art` when opted-in (banner disappearance = flip proof, swapin §3.2).

## 5. STOPS + FOOTAGE-GATE MAP

**Sheet stops — all still valid at HEAD (no drift adjudicated any dead):** T4 §6 1-7, T4b §6 1-7, T5 §6
1-5, each re-armed by intake greps per C3/C4: T4/T4b/T5 written drift-checks cite hg3 63/63+menu 13/13 —
intake must run them against live grep (expected 66/label 67 + menu 14 post-T3/R-c per ledger rows 8-10;
absolute shifts again if 285/286 flip seats land before T4 — 285flip errata +6 ⇒ intake-greps-govern,
receipt states grep figure). T4 stop-1 fires today (T2/T3 seats unlanded). T5 stop-2 (286 flip) does NOT
gate T4/T5 (no input on the present rung; driver-side pump = stop-5, stands).

**Footage-gate map (task 5).** Bytes gate and footage gate are SEPARATE rows (swapin §5). Owner title
footage: still ZERO (T4 §4 absence assertion re-verified — no new image anchors in any landed doc band;
supply-ask §1b ask stands, joinable to `Title_eng.prs` as ONE staging ask).

| Gate | today (no bytes, no footage) | bytes only | footage only | both |
|---|---|---|---|---|
| SG-1/2/3/5 + T4b builder-memcheck | OPEN (synth) | open | open | open |
| Full walk SG-4 / SG-R1..5 on plate | BLOCKED (synth fail-loud) | OPEN | blocked | open |
| ±0 era-pixel cells (all texids) | BLOCKED | partial — cells exist, no OWNER expectation values | blocked (nothing renders) | OPEN |
| H-4 state-2 look, H-5 post-PRESS-START | BLOCKED | BLOCKED (bytes give pixels, not "what it should look like") | blocked (no genuine render) | OPEN |
| T5 owner milestone ("title screen", T5 §5) | BLOCKED on bytes first | owner eyeball on capture possible (8b9f29e nearest-regime precedent) WITHOUT footage; footage supplies anchor numbers | BLOCKED | OPEN + anchored |
| motion-set confirm (T5 OQ1), view_scale 0.85 (T4 OQ5/T5 OQ5) | BLOCKED | owner-eyeball-able | BLOCKED | OPEN |
| T9 next-screen rung | + NEW supply asks + owner footage OF THAT SCREEN | — | — | — |

Net: WITHOUT footage but WITH bytes, T4/T4b/T5 structural+genuine rendering still lands; the FOOTAGE-blocked
set = H-4, H-5, all footage-derived ±0 anchor values, T5 §5 owner acceptance as *anchored* (vs *eyeballed*),
and both eyeball settlements (OQ1/OQ5). WITHOUT bytes everything pixel-side stays blocked regardless of footage.

## 6. OPEN QUESTIONS

1. **k4 terminal 14 vs 15** — wrong-texid canary as permanent CHECK vs trip-only line; pin at T5 landing receipt (§3).
2. **T4b synth-night scope**: builder-memcheck-only (SG-R1/2/3/5 plate-free memcmp) or does T4b wait for T4-genuine
   entirely? Sheet B5 implies the former is legal; ledger row 9 assumes T4b-after-T4 [bytes]. Integrator call.
3. **preview.sh first-lander**: brand-knob vs T4 title subjects (both queued, same :54-55 zone) — sequence or accept
   needle-re-anchor churn; §1 rows.
4. **SG-1 tip-range exactness**: T5 §2 flags give TTitleScene.cpp tip shifts; the full :57-215 old-range → tip-range
   mapping must be machine-typed at T4 intake (tables :56-79/:102+ region cited there — confirm contiguity).
5. **title-genuine capture leg**: window-id screencapture + dump-hook double gate (R-d/T5-row precedent) — required
   for owner artifact, or dump-hook-only acceptable headless? brand-knob §3 frames-genuine MARKED-SKIP grammar precedent.
6. Ledger T4/T4b/T5 cards still say "k4 TBC" — this doc proposes §3; ledger addendum is integrator's touch (own-path law).

Discipline: zero builds, zero launches; era object-level reads none this lane (all facts via landed docs +
`git show HEAD:<path>` host reads); disc paths never printed, local_assets path-class names only; submodule
gitlink @`8369a016f` untouched; 13 dirty v6 files untouched; no kanban; own-path add exactly one doc;
no -A, no amend, no push; Scott Lowry identity.
*Claims==stat: docs/p3-t45-intake-1.md*
