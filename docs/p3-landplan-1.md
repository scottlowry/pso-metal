# P3-LANDPLAN-1 — tonight's seat-queue integration plan: hunk map, serialization, T2↔supply merge, a3 map, env ledger, gate meter (zero-build)

Authored at pso-metal HEAD `f3fc36a` (git rev-parse same-turn; wave moved mid-lane:
`e9c9133` T3-presheet + anchor-audit-3, `f3fc36a` a3-impact — all three consumed below; code
files unchanged since `2b1f969`, docs-only diff verified). Submodule `external/pso-decomp` READ-ONLY detached `8369a016f` at commit step (v5 step-2
detach `240d895` landed mid-lane; era-authoritative reads in consumed sheets are @`6b38b53837`
pin numbers; this lane wrote zero submodule bytes). Docs consumed in full THIS turn:
p3-title-census-1, p3-t1-presheet-1 (LANDED ba3a7a4), p3-rd4-presheet-1 (LANDED bf5785c),
p3-rc-retype-1, p3-rc-seat-datum-1 §4, p3-rc-prep-1, p3-t2-presheet-1, p3-t3-presheet-1,
p3-title-supply-1, p3-repin-426-2, p3-anchor-audit-3 (errata inherited, rows cited in §0.2),
p3-a3-impact-1, p3-rgb5a3-witness-1 (receipt-level). ABSENT at authoring: docs/p3-t4-presheet-1.md,
docs/p3-t5 sheet (sibling lanes writing NOW) — their zones planned from census T4/T5 rows +
supply §4/§5, marked **[pending-sheet]**. ZERO-BUILD: no make/test/preview, no seat, no
`build/**` write, submodule/code untouched. Disc paths never printed; local_assets path-class
names only; no kanban; own-path add exactly this doc; no -A, no amend, no push.

## 0. Queue state + inherited errata

0.1 Remaining queue: **v5 residue (live seat), R-c reseat, T2, T3, T4, T5.** T1 + R-d4 are
LANDED (ba3a7a4, bf5785c) — they contribute *post-land shapes* only, no hunks left. One seat →
strict serialization; sibling paper lanes (t4/t5 sheets) run concurrently at zero seat cost.

0.2 Anchor-audit-3 errata inherited (apply at lane intake, do not re-verify):
census `gx_logo_driver.cpp:656→:663`, `:701-708→:708-715`; t1 `strcmp :152→:151` + meter label
`61/64→60/63` (grep counts `#define CHECK(` at :28 — **meter = grep − 1**; baseline meter 63);
rd4 landed deltas (strip forced 10→11, pitch 3→4 gap-27, SEQ8FIX :483-496); datum peek
`:661-664→:668-671`; rc-prep preview.sh +5 family (menu block **:177-211**, export **:193**,
select :212-219, dispatch :321, names comment :180-181); repin `gen_input_pump.py` →
`host/input/gen_input_pump.py`. RGB5A3 owner-convicted 2026-11-30; V-bitrep landed 3f453c7
(E1) + aad13b8 (E2); rc-retype §8 ACCEPTED — R-c reseat blueprint in rc-retype §8.2.

## 1. Per-file hunk map across the remaining queue

Legend: ● typed hunk this lane owns · R regen-affected (v5 rewrites generated region) ·
P preview.sh subject-line touch · [p-s] pending-sheet prediction.

| File | v5 | R-c | T2 | T3 | T4 [p-s] | T5 [p-s] |
|---|---|---|---|---|---|---|
| submodule gitlink | ● (6b38b53837→8369a016f) | — | — | — | — | — |
| `host/bringup/gen_ladder9_trial.py` | ● V5-1 :126, V5-2 :258 | — | ● H1a (`chs2` line), H1b (S8 comment) | ● H1/H2 **same two needles** | — | — |
| `host/bringup/gen_ladder6_slices.py` | ● V5-3 :193 | — | — | — | maybe (draw SRC) | — |
| `host/input/gen_input_pump.py` | ● V5-4 :126 | — | — | — | — | — |
| bringup.mk / link.mk / waivers TSV / other 6 gens / hg2 static tree | ● (v4 §2a-2h, §2d 26-needle sweep = seat-only) | — | — | — | mk: no | no |
| `ladder9_trial_glue.cpp` (regen) | R | — | R (H1b regen) | R (H1/H2 regen) | — | — |
| `include/ladder9_trial_prelude.h` | — | — | ● H2 (after `pso_system_card_filename`) | ● H4/H5 (title shell block :99-100, externs :163) | — | — |
| `include/ladder7_run_prelude.h` + `ladder7_seam.cpp` | — | — | — | ● H3 (TObject carrier) + silent def | — | — |
| `host/bringup/hg3_trial_seam.cpp` | R (census-62 region) | — | ● H3a (after `g9_tail_calls[6]`), H3b (P9_LD(23) :136) | ● H6-H10 (log cap, counters, :182 delete, bgm arg) | — | — |
| `host/bringup/hg3_trial_test.cpp` | — | — | ZERO-edit promise (H4) | ● T-a/b/c retargets + T-d insert (281f block close ↔ `restart_main_phase` pair) | — | — |
| `host/gx/dl/gx_menu_dl.h` | — | ● :47 band macros + ONE tail block before `#endif` :281 | — | — | ●? "dl.h tables E" (census T4 row) **[p-s]** — anchor clash with R-c tail if T4 picks this header | — |
| `host/gx/dl/gx_menu_driver.cpp` | — | ● 6 zones (:57 RB_CANARY_MAX 7→11; new block after :132; load_assets ext; drive rewrite :179-190; got[32] :195/196; cases 8-11 before :350; stats CHECK :443-446 EDIT) | — | — | — | — |
| `host/gx/dl/gx_logo_driver.cpp` | — (v5 §2i cites live in GENERATORS, not driver) | — (READ-ONLY precedent) | — (READ-ONLY grammar clone) | — | ●? no — title = new binary (census Q5 rec) | — |
| NEW `host/gx/dl/gx_title_driver.cpp` (+ tables header) | — | — | — | — | ● [p-s] | ● [p-s] blink leg |
| `host/gx/dl/gx_dl.mk` | — | ZERO hunks (verified rc-prep §1) | — | — | ● new `title` target [p-s] | — |
| `host/gx/preview/preview.sh` | — | ● ONE hunk :185-193 (+GVR/CLUT presence+export, exit-3 grammar) | — | — | P usage :6 / whitelist :52-53 / select :212-219 / dispatch :321 (+title-synth/title-genuine block after menu) [p-s] | P same lines if T4 didn't add [p-s] |
| `host/bringup/run.sh` | R (14 EXIT=0 count gate) | — | — | — | maybe title rung line [p-s] | — |
| `local_assets/` (path-class) | — | stand-ins present (0/12 real, NOT blocked) | ● arrival gate: `Title_eng.prs`/`.gvm` (owner ask, 1 item) | — | REQUIRES real bytes for full look | synth fallback ok (blink leg) |

Overlap cells (same file, ≥2 live lanes): **gen_ladder9_trial.py** (v5 ∩ T2 ∩ T3),
**hg3_trial_seam.cpp** (v5-R ∩ T2 ∩ T3), **ladder9_trial_prelude.h** (T2 ∩ T3),
**hg3_trial_test.cpp** (T2-promise ∩ T3), **preview.sh** (R-c ∩ T4/T5 — different regions but
4 shared subject-dispatch lines), **gx_menu_dl.h #endif** (R-c ∩ T4 **[p-s]** — resolve when T4
sheet lands; census Q5 recommends separate title binary, keep it).

### 1.1 SAFE LANDING ORDER (one seat = true serialization; concurrency is paper-only)

`v5 (live) → T2 → T3 → [a3 gate] R-c → [bytes gate] T4 → T5`

- **v5 first, unavoidable**: everything below re-anchors against post-regen HEAD; the batch
  itself is mid-seat (finish typed scope per merge-event SOP; stop #24 if origin moved past
  8369a016f). v5 gate: full run.sh + composite sha `c5dbc75d` byte-equal (ties into R-d4's
  landed pins — v5 MUST keep them, per v4 §6 step 5).
- **T2 before T3**: shared needles `chs2` line + S8 comment insert (T3 §4 explicit: "T2 first,
  intake re-anchor both"); data-def dedup rule "first-lander wins" (§1.2 EV-4).
- **T3 before R-c/T4/T5**: T4 needs T3's child carriers; run_task/render defs land with T4
  (T3 §6.1 link-error-by-design).
- **R-c is zone-disjoint from all bringup rungs** — it may slot into ANY idle seat window after
  v5 without re-anchoring anything (audit-3: blueprint GO, zero v5 exposure). Order places it
  after T3 only because its HOLD-a3 (below) makes it the last law-anchored gate concentration;
  if owner clears a3 early, R-c can take the slot immediately after v5 instead.
- **T4 after bytes; T5 after T4** (synth blink leg still needs T4's driver binary).

### 1.2 Predicted collision events (the seat will see these; each has a typed response)

- **EV-1 v5-regen vs T2/T3 needles**: V5-1/V5-2 land at :126/:258, not on T2/T3 anchor lines →
  needles textually survive; intake duty = `grep -c`==1 re-count at post-v5 HEAD. [post-v5]
- **EV-2 #429 body rewrites vs verbatim slices**: tip "spells out types" — T2 §2.1's 8-body-line
  keep() + 21-name/5-name/4-row emit_data lines, T3's ctor-body must_contain lines, were typed
  against `6b38b53837` text (T2/T3 sheets cite [tip] line moves :57→:56, :213→:203). v5 dry-run
  validated ONLY the pre-existing 23 slices — new lanes' lines untested at tip. Seat types
  AFTER diffing each keep()/slice line vs `git show 8369a016f:src/pso/ui/frontend/TTitleScene.cpp`
  et al; fail-loud guards catch misses — retype that line, never edit guards (T2 stop-5). [post-v5]
- **EV-3 TUnk_804EE470 renamed at tip** (successor TTitleLogo family): T3's `ttex` slice needle
  dead at post-v5 tree → T3 stop-(d): pin-flag that child slice or retype to successor; all
  other T3 needles line-independent. [post-v5]
- **EV-4 `title_scene_instance` single-def law**: T3 §2.3/§0 :338 row assigns the def to
  "first-lander", but **T2 sheet §2.1 currently emits NO def line while its slice body stores
  the symbol → T2 E1 link gap**. T2 intake adds `keep(*emit_data("tts", ["TTitleScene *title_scene_instance;"]))`
  row; T3 intake then DROPS its own def row (dedup). Disclosed here so neither lane double-defines.
- **EV-5 seam counter-insert anchor shared**: T2 H3a and T3 §3.1 both insert "after
  `int g9_tail_calls[6];`" → T3's block lands after T2's `g9_t2_*` counters (needle text still
  count==1; only insert position shifts — T3 intake stacks below).
- **EV-6 preview.sh R-c hunk (+4-6 lines) shifts T4/T5 anchors** at usage :6 / whitelist
  :52-53 / select :212-219 / dispatch :321 — T4/T5 re-anchor those 4 lines post-R-c (trivial).
- **EV-7 gx_menu_dl.h tail anchor**: if T4 sheet chooses to extend the menu header (census row
  ambiguity), `#endif` moved +~500 lines post-R-c; T4 intake anchors against post-R-c shape or
  (preferred) new header/binary per census Q5. [p-s]
- **EV-8 a3 conviction**: R-c wants columns swap wholesale (§3) — scope unchanged
  (a3-impact §4), cost = 1 seat/oracle event + paper retype; T1/T2/T3 untouched either way.

## 2. T2 ↔ supply-sheet reconciliation — merged truth table the seat types

Both lanes derived `GX_TITLE_*` independently (T2 §6 Q5 defers: "supply sheet §4 is authority
when it lands" — it landed as 1f9856f §5). Names identical (`GX_TITLE_GVM`/`GX_TITLE_SLICES`);
semantics diverge in 4 rows (bolded **FIX** = T2 §3.2 code must change before E1, its own
stop-1 re-anchor). Record rows = era-cited facts BOTH sheets derive; no conflict, seat copies:

| # | Condition on `GX_TITLE_GVM` | supply §5 law | T2 §3.2 as-typed | **MERGED LAW (seat types)** |
|---|---|---|---|---|
| 1 | unset | zero output, fixture regime byte-identical | return 0 silently (era :42-44 absent branch) | AGREE — keep |
| 2 | set, unreadable | rc=2 fail-loud | rc=2 | AGREE |
| 3 | oversize | cap **0x100000** (era budget `TObjPlayer_8023E480.cpp:46`; >1MiB "must be flagged, not absorbed") | rejects only `n > 0x200000` | **FIX: `n > 0x100000` → rc=2** (keep T2's `n < 0x3C` floor = header+1 record) |
| 4 | short read | (implied loud) | rc=2 | AGREE |
| 5 | magic ≠ GVMH | sniff: else **PRS stream → decompress via landed host prs decoder** (prs 16/16, §S4/§1) then re-sniff | rc=2 "not a GVMH archive" | **FIX: add PRS branch** (supply accepts either staging form, §3; rc=2 only if PRS decode also fails) |
| 6 | GVMH ok | walk: hdr LE@4, flags BE@8, count BE@10, dir 0xC stride 0x26 (flags 0x000F), end==EOF | same clone (`frames_walk_gvm`) | AGREE (landed grammar; supply's "BE size" = era on-disc view — generator re-derives real logo_e bytes into landed-walk regime; no seat conflict) |
| 7 | bind count | era law: archive count **overrides** 21 (`text_803DD5E0.cpp:417`); synth = 1 record | G4 asserts `bound == 21` | **FIX: expected = min(21, matches)**: real→21 (mismatch = stop-6 fail-loud), synth→1 with banner |
| 8 | synthetic archive, `GX_TITLE_SYNTHETIC` absent | REFUSE (no silent fallback) | no gate — T2 §5 runs fixture unconditionally | **FIX: refuse rc=2** unless `GX_TITLE_SYNTHETIC=1` (supply §5 opt-in law) |
| 9 | synthetic + SYNTHETIC=1 | receipt line `SYNTHETIC title supply — NOT era art`; PNG marked; never counts genuine (fourfold law) | prints `NON-ERA (synthetic fixture)` | merged wording = supply's exact string; T2-S1/S2 receipt lines carry the prefix |
| 10 | `GX_TITLE_SLICES` | driver-side runtime sidecar (`title_eng.slices.json`), expectations NEVER compiled (F6.1) | seat-side python same-turn compare (G3); loader doesn't read it | ROLE SPLIT, no conflict: T2 E2 keeps python two-source compare; in-binary consumption starts with T4 driver; sidecar derived by us post-arrival (not a disc ask) |
| 11 | `GX_TITLE_EXIT` | T5 blink frame count, rides inheritance, no forced preview export | unused | AGREE; T5's only |

**Record 0xA law rows (merged, both-derived)**: supply §2 resolved fully —
`lobby_record_table[10]` pos `(193, 338)` scale `(1,1)` ang 0; `title_sprite_frames[10]` =
256×32, uv `0..255 × 0..31`, **texid 0 = `f256_ad`** v-band rows 0-31; `tanim` = table BASE
(frame = draw-time arg, `TTitleMenu.cpp:94`); flags `0x22` = tint(2)+additive(0x20 →
`begin_screen_draw(1)`); depth `-10` → `z = -1.0f/depth`; blink `wave = 1+sin(182.04445*(frame%120*3))`
on `color.a` via `set_constant_material` (`TTitleMenu.cpp:46-55,:92`). T2 sheet contributes ZERO
0xA content (load/parse-only rung) → no conflict; T4/T5 [p-s] must copy supply's rows verbatim,
era cites at pin; **[post-v5]** `draw_screen_sprite`→`src/pso/map/FloorTransition.cpp:31`,
`draw_with_camera`→`src/pso/render/ScreenSpriteDraw.cpp:48` (audit-3: 15/15 tip flags
confirmed) — T4 SRC map retypes at tip, `TTitleMenu.cpp` itself unmoved at tip (verify intake).

**Stop-1 re-anchor (census §5.1 vs supply synthetic)**: synthetic carries ONE name, not 21 →
literal stop-1 ("synthetic cannot carry 21-name texlist → T2 lands parse-only") would halve T2.
Merged reading (supply §4 gate-compatibility is explicit): T2's compile-time G2 texlist gate
(21 names vs era source) is supply-INDEPENDENT, so **T2 lands fully on synth (E1 + E2-synth,
labeled, per rows 7-9)**; T4's owner-eyeball full look still requires real `Title_eng` —
stop-1 survives for T4 unchanged. T2 open-Q1 (CI default = era-zero-JAPANESE `"Title"` → absent
branch): keep era shape at E1; E2 arms ENGLISH transiently via T1's payload-arm grammar.

## 3. a3-law dependency map (discriminator pending; per rc-retype anchors + a3-impact counts)

Owner ruling asked (a3-impact §3, cheapest pixels): signboard `(274,114)` magenta(landed) vs
near-black(ext), `(221,119)` yellow-green vs pale-teal; menu stem `(71,335)` cream vs gray;
O-AA `(95,332)` **red-in-text = landed-only**. XC-vs-XF scaling sub-1 deltas stay invisible in
footage (a3-impact §5-Q1 — polarity cheap, ±1 expensive).

**HUNKS THAT FLIP if Scott convicts landed** (ext polarity; a3-impact §2/§4 machine counts):
- R-c reseat: 32/34 rc-retype §2/§3 slots (XF revives rc-slice DEAD anchors `C9EA0308`/
  `34A90D91`/`924D6BE1`; XC new `40A37C89`/`8A580ADF`/`A88C5A36`), all 13 G-cell wants,
  C1 carry `0x0018C5FF`→`0x00778800`, pinned chrome-page CHECK value `3FEBC95C…` → swap,
  CA-R1/R2 want pairs (teeth survive either law). **Scope unchanged, anchor column swapped.**
- Landed-menu hard wants (post-land retype, 8 C literals): `gx_menu_driver.cpp` T1/T7/T8
  `0xF6EEDEFF`→`0xBBBBBFFF` + 3 CA-7 wants — plus L7-P4 flat-canary leg FAILS under XC alone
  (0.4821 < 0.500 floor → owner-image band re-derivation, extra paper rung).
- T4/T5 color ±0 wants + dump-hook byte-diff goldens on any CI8+fmt2-TLUT title pixels
  (palette path = same `gxh_tlut_rgba8`→rgb5a3 chain; a3-impact T1-T3 callsite census).
- rd-tree §3: 9 propagation rows follow. ~10 receipt numerics annotate. CMPR trio + page/tile
  fnvs = verify-only, expect UNMOVED.

**LAW-FREE (seat while discriminator pending)**:
- ALL of v5 (generator guards/paths only), ALL of T2 (raw-byte fnvs, dir walk, fmt RECORDED
  never decoded, era-absent branch), ALL of T3 (note vectors, stores, counted stubs), T1/R-d4
  landed bodies (walk / CMPR-luma).
- R-c non-color half: LIST-C/D word tables (385/385+97/97 python mirror byte-exact —
  index space), tile-index fnvs + idx column, `vtxdesc==3`/`dl_calls==3`/`tris==50`/
  `verts==100` stats law, `got[32]`/`RB_CANARY_MAX 11` bump grammar, case roster names,
  supply parse offsets (GVPL fmt==2 / GVRT fmt-low==9 header census), C2 flip want
  `0x03070BFF` (decode-independent, retype §7.3), canary rc codes — i.e. R-c's EVERY hunk
  types law-free; only its want-table numbers ride a3. That's why the HOLD is a *sequencing*
  call (3 events of gates whose columns may swap), not a blueprint blocker.
- PRS leg, staging receipts (size+fnv raw), synthetic fixture structure, preview.sh grammar.

No queued hunk is *partially* law-free in a way that blocks T2/T3/v5 seating — they run now.

## 4. Env-var namespace ledger (machine-listed `git show HEAD:` same-turn; macros vs envs separated)

Landed `getenv` (23): `GX_DL_{DEBUG,DEFLICKER,FILTER,FSHOP,SOLID,TEX16,TEXH,TEXN,TEXP,TEXW}`
(owner: gx_dl diag knobs, p2-frames §2.6/p3-seq9-drawgap pair-run grammar for FILTER/DEFLICKER) ·
`GX_FRAMES_{GVM,SLICES,SETTLED,EXIT}` (p2-frames §1/§3/§5) · `GX_LOGO_{GVR,GVP,OFF_X,OFF_Y}`
(p2-logo-e-supply §S3, settled-trio recipe, seq9) · `GX_MENU_{FON,GVP,CANARY}` (rbcd-plan/R-b,
rc-prep §1 Z1). Non-GX bringup: `FONT_FON`, `FONT_F7_DIR`, `PSO_F7_DIR`, `PSO_FAKE_DISC`
(dvd_shim/font_test/hg3_trial_seam) — disjoint namespace, no collision.

| Proposed var | Owner doc | Status | Collision check |
|---|---|---|---|
| `GX_MENU_GVR` | rc-prep H8 (names PINNED driver :11-12 comments), datum §4 | R-c exports @:185-193 | unique; parallels `GX_LOGO_GVR` prefix-disjoint |
| `GX_MENU_CLUT` | same | R-c | unique |
| `GX_TITLE_GVM` | title-supply §5 (authority) + T2 clone | T2 E1/E2 | unique; semantics merged §2 rows 1-9 |
| `GX_TITLE_SLICES` | title-supply §5; T2 §6 (role split) | T2 seat-compare → T4 driver | unique |
| `GX_TITLE_SYNTHETIC` | title-supply §5 ONLY (T2 forgot it) | T2 FIX row 8 | unique |
| `GX_TITLE_EXIT` | title-supply §5 ONLY; T5 rides | [p-s] | unique; no preview.sh forced export |

Macro-vs-env hazards (NOT env vars; do not `getenv` them): `GX_MENU_W/LISTA/LISTB/LISTBS`
(+R-c adds `GX_MENU_LISTC_WORDS 392u`/`GX_MENU_LISTD_WORDS 104u` at :47 band)`, GX_MENU_RB_*`,
`GX_MENU_A_*/C_*`, `GX_LOGO_AV1` (-D compile flag, gx_dl.mk:74), `GX_VI_{PROG,DTV}_OUTCOME`
(test keys), `GX_DL_QUADS/VA_*/TEX0` wire names. Prefix namespaces stay disjoint:
MENU≠TITLE≠LOGO≠FRAMES≠DL at env level; no var defined twice across queue; T4/T5 sheets may
add `GX_TITLE_*` knobs only — any new var outside the five prefixes = ledger violation, STOP.

## 5. Combined gate meter (serial) + event budget

Baseline NOW (code at ba3a7a4+bf5785c; meter = run.sh printf, grep-label +1 in parens):
hg3_trial **63/63** (64) · ladder7 62/62 · hg3_walk 26/26 · hg3_input 17/17 · HG1 29/29 ·
HG2 270/270 · prs 16/16 · link 8/8 · menu **13/13** · logo fixture 13/13 · logo-genuine 13/13 ·
frames 24/24 · frames+exit 37/37 · settled pair nearest 25/25 + linear 25/25 · AV-1 10/10 ·
driver CHECK total 42 · run.sh 14×EXIT=0 · composite `c5dbc75d`/18011 B + capture `d5ede9bb`
+ canvas `0da56e92` pinned.

| After lane | hg3_trial | menu | logo/frames/settled | title suite | Events (typ/cap) | Gate truth |
|---|---|---|---|---|---|---|
| v5 residue | 63 (0Δ) | 13 | UNMOVED (c5dbc75d byte-equal = batch gate) | 0 | 1 / 2 | full run.sh rc=0, 14 EXIT=0 |
| T2 | **63** (adds zero CHECKs; vectors :118/:395 byte-identical) | 13 | UNMOVED (zero-pin-move promise) | 0 | 2 / 3 | E1 CI-default green + E2 receipts+fnv two-source |
| T3 | **66** (label 67; 3 new CHECKs; witnesses retargeted, none added) | 13 | UNMOVED | 0 | 1 / 2 | 9-note ctor vector |
| R-c (on a3 clear) | 66 | **14** (+1 two-source chrome-page fnv CHECK; stats CHECK :443-446 edited in place; cases 8-11 = rc-code legs, spawn +4 lines) | 13/13,24/24,37/37 UNMOVED (menu zone disjoint) | 0 | 3 / 3 | ±0 cells 21-24 @ got[32] |
| T4 [p-s] | 66 | 14 | UNMOVED | **new `title` subject gate** (owner-image ±0 + builder==concrete; count sheet-declared, est 10-20) | 3 / 3 | real bytes; synth ⇒ STOP |
| T5 [p-s] | 66 | 14 | UNMOVED | title +1-2 (blink ±0 + planted-wrong-texid canary) | 1-2 / 2 | owner eyeball nearest |

**Total tonight: ~11 typical / 14 ceiling build events** (T1+R-d4 already spent 2). At the
observed cadence (one event = rebuild + run.sh or preview pair, minutes), serial seat time
≈ 45-90 min — **fits the evening; the binding constraints are the a3 word and `Title_eng`
staging arrival, not seat time.** If bytes arrive mid-queue, T4 fires immediately after T3
(zone-disjoint from R-c except preview.sh 4-line re-anchor EV-6).

## 6. Per-lane verdicts

| Lane | Verdict | Reason |
|---|---|---|
| v5 residue | **SEAT — LIVE, finish typed scope** | merge-event SOP; stop #24 if tip moved; gates per v5 §4 |
| T2 | **HOLD v5** (EV-1/2 re-anchor, EV-4 def-add) + **apply §2 FIX rows 3/5/7/8/9 before E1** → then SEAT-READY FIRST | a3-free, bytes-free (E2-synth legit); its own stop-1 re-anchor obligation is LIVE now that supply landed |
| T3 | **HOLD v5 + HOLD T2** → SEAT-READY (EV-3 TUnk decision at intake; EV-5 stack below T2 counters) | a3-free, zero pixels (census §5 supply does NOT gate T3) |
| R-c | **HOLD a3** — sequencing verdict; blueprint itself **GO/SEAT-READY** (rc-retype §6 + audit-3 "gate law = landed") | all 3 events' want columns swap on conviction (a3-impact §4: scope unchanged, anchors swapped); zone v5-free, bytes-free (stand-ins), preview-slot free — flips to seat-ready on owner "landed stands", takes any idle window post-v5 |
| T4 | **HOLD sheet + HOLD bytes + HOLD v5 + HOLD a3(wants)** | census stop-1 survives: real `Title_eng` required for owner-eyeball look; tip file-moves (§2 record-0xA [post-v5]) + color wants a3-anchored |
| T5 | **HOLD T4 + HOLD sheet** (synth blink leg pre-authorized by supply §4, still needs T4's driver) | exit-gate `GX_TITLE_EXIT` only |
| Paper lanes | t4/t5 presheets in flight; a3-impact + audit-3 already landed — **no further audit pass needed**; new sheets carry audit-3 errata rows (§0.2) as intake | — |

Integrator fold: run.sh:62 rung-6 prose stale since T1 (disclosed twice) — fold one line into
the next bringup receipt, not a lane edit.

## 7. Landing-wave addendum (committed-lane facts, same-turn re-verify at c694b46)

Wave moved again at write/commit step: `2ffdbbd` **T4-presheet LANDED**, `581c3ea` v5 step 1
(typed set 154 rules/171 replacements on tracked files, S1-S24 seams, §2i cites re-anchored
:1059→:1133/:1069→:1143) + `240d895` v5 step 2 (**gitlink detached @8369a016f**) landed.
Consequences, deltas to §0-§6 only:
- **v5 residue** = regen/B4/build-gate steps remain in-seat (detach done); EV-1/EV-2 re-anchor
  duty is now LIVE — T2/T3 intake types needles at HEAD ≥ `240d895`, tip sides already
  byte-verified by the seat's own step-1 re-anchor.
- **EV-7 RESOLVED by T4 sheet**: `gx_menu_dl.h` UNEDITED by T4 (new `gx_title_dl.h` +
  `gx_title_driver.cpp` + mk target + preview subjects) → no #endif clash; only preview.sh
  4-line dispatch family (EV-6) remains.
- **§2 record 0xA correction (T4 sheet authority)**: `color.a = wave/2.0f`
  (`TTitleMenu.cpp:54` — census dropped the /2); note bytes 127/255/127/0 @ f=0/30/60/90;
  period exactly 120 frames (182.04445 ≈ 65536/360). PRESS START LIST-B concrete
  (193,338)-(449,370), z=`0xC1200000`; menu rows 0xB-0xE all texid 0.
- **T4 verdict updated**: sheet present → HOLD bytes (H-2) + **a3 CONDITIONAL only** (H-1:
  title source carries NO format field; contested-polarity route fires ONLY if real GVRT
  fmt==2-CLUT — a3-census owns verdict) + HOLD T2/T3 land (H-3, now satisfied on paper).
  Gates: no owner-image anchors exist yet — structural SG-1..5 + synth blink leg; footage ask
  joins supply-ask. 3 ev cap 4.
- §1.2 EV-3 unchanged (TUnk tip decision still T3's); §5 event budget unchanged (T4 typ 3 = cap 4 → ceiling 15).
- `docs/p3-supply-ask-1.md` seen untracked in tree (sibling lane, NOT mine — untouched).

Discipline: zero builds, zero launches, zero disc reads; submodule checkout/gitlink untouched
by this lane (@8369a016f post-v5-step-2);
era/tip reads object-level via the consumed sheets (no new era reads needed — audit-3 203-unit
pass covers them); host cites machine-counted same-turn (`git show HEAD:` CHECK grep = 64);
disc paths never printed, local_assets path-class names only; own-path add exactly this doc;
no -A, no amend, no push; no kanban.
Claims==stat: docs/p3-landplan-1.md

---
**P3-L2-STAMP-6 (2026-12-02) — landplan-1 landing-errata stamp (append-only, zero-build, own-path explicit pathspec; trio committed b21b669, 0 M; submodule 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Stale lines :212-217 (baseline menu 13/13, pre-R-c era) / :224 (R-c row menu 14 — ERRATA) / :225 (T4 row menu 14 — ERRATA) / :222 (T2 row menu 13 — ERRATA at intake).
Corrected: RC-RESEAT-2 `b21b669` LANDED (CA-11 hunk; 19/19 + run.sh rc=0) — trio COMMITTED (0 M); menu 19/19 LANDED-TRUTH; RB_CANARY_MAX 12 @:57; CHECK 9; spawn 13 lines/12 calls; A88C5A36FCE92E31 >=1 (2); driver 616L; preview.sh 342L. Menu rows 13/13/14/14 are all ERRATA — post-R-c truth 19/19 (13 builders/fnv + 4 spawns + 1 CHECK). hg3 64 label / 63 truth unchanged (T3 unlanded, cap 256); EV-7 (:258-260) still stands.
Re-check: `git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'` -> RB_CANARY_MAX 12; `git status --porcelain -- host/ | grep -c '^ M'` -> 0.
