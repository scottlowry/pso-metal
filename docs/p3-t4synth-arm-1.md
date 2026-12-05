# P3-T4SYNTH-ARM-1 — pre-inked T4-synth arm card: dispatch the moment T6a lands (wake-pack §9 order, row 8; ZERO-BUILD; trigger only — brief is authority)

**Write-step HEAD:** `73e3e83` (re-resolved same-turn at write; commit-step re-resolved same-turn). ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; committed reads `git show HEAD:` / `git ls-tree HEAD` / `git grep HEAD` only; working tree never read as source; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, checkout untouched, era reads object-level only; sibling docs cited read-only, never staged or touched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity.

**Provenance / precedents:** pre-inked arm-card family (p3-t4-arm-1, p3-t5-arm-1, p3-wake-cards-45-1). HARD CAP 40 min for this card; zero builds.

**Authority stack:** `docs/p3-t4-synth-presheet-2.md` (`718b545` + §6 E4 fold `c797bc0`) = sole byte-hunk + adjudication authority (§1 era-cite adjudication CLEARED @`8369a016f`; §2 H-A..H-E string-anchored hunks; §3 meter rows; §4 stops 1-12; §5 blockers B1-B4; §6 receipt-contents addendum). `docs/p3-t4-seat-brief-1.md` (`2d1398b`) = dispatch brief; `docs/p3-t4-arm-1.md` = T2+T3-landing trigger card (superseded in part by this card for the post-T6a wake); `docs/p3-t45-intake-1.md` = synth-walkable subset + k4 §3 proposal; `docs/p3-t5-presheet-1.md` §1 flag table = T4-synth landing checklist; `docs/p3-t5-arm-1.md` = downstream T5 trigger. `docs/p3-morning-pack-1.md` §8 row 8 = row order.

---

## 1. Role line

**Build seat holder** (one build seat repo-wide; this seat runs make/test binaries — this card launched nothing). Events **3 typ / 4 cap** (§8 row 8). Outcomes: ONE disclosed commit (code + landing receipt `docs/p3-t4-synth-1.md`) **or** a stop-datum commit — no third outcome. Intake greps govern: every absolute below is paper until seat greps at seat HEAD.

## 2. T4/T5 legs — synth-only vs owner-bytes-gated (owning rows cited)

### 2a. Synth-only legs (land on `title_synth.gvm`, texid 0 `f256_ad` only; no bytes)

| Leg | Owning row | What it proves |
|---|---|---|
| SG-1 table byte-identity (compile-time, supply-independent) | t45-intake §2 LANDABLE; ps2 §1/§3 (SG-1); t4 §4 | `title_texture_entries`/`title_sprite_frames`/`lobby_record_table`/`title_background_tiles` == tip ranges (`8369a016f`) |
| SG-2 PRESS START quad builder == concrete LIST-B (memcmp) | t45-intake §2; ps2 §2 H-A; t4 §4 SG-2 | word-level LIST-B law; 0xAARRGGBB alpha per wave |
| SG-3 alpha-wave color0 byte stream f=0..120 (anchors 127/255/127/0/120) | t45-intake §2; ps2 §3/§6 E4; t4 §4 SG-3; t5-presheet §2 L1 | wire-level, texel-independent |
| SG-4 synth-side emission stats (PRESS START leg only; 22/23-GXBegin vector) | t45-intake §2; t5-presheet §2 L3 | synth-side only; full 22/23-GXBegin walk = genuine-only |
| SG-5 synthetic silhouette (16-px CI8 checkerboard band, PNG-marked SYNTHETIC) | t45-intake §2; t4 §4 SG-5; t5-presheet §2 L6 | shape only, never owner artifact |
| T4b builder-memcheck legs SG-R1/R2/R3/R5 (emitted-LIST-B words vs worked lists) | t45-intake §2 (T4b R1/2/3/5); ps2 §2 H-E | pure f32/word law, plate-free |
| HOLD-a3 rows (i)(ii)(iii) as loud-SKIP CHECKs (denominators identical, brand-knob §2 H5 grammar) | ps2 §2 H-E; t45-intake §2 | SKIP-by-design, not pass |
| Driver + tables + builders + mk `title:` target + preview subjects (E1) | ps2 §2 H-A..H-D; t4 §2 | one build event, ≤3 events total |
| T5 LEG 1 blink capture (N=121; GX_TITLE_EXIT=121; SYNTHETIC-marked) | t5-presheet §1 LEG 1; t45-intake §4 protocol #1; t5 §2 L1/L2/L3/L6 | synth-only tonight-legal capture; driver receipt prints `SYNTHETIC title supply — NOT era art` |

### 2b. Hard-require owner bytes (Title_eng.prs/.gvm) — NOT tonight

| Leg | Owning row | What it needs |
|---|---|---|
| Era-pixel acceptance (every ±0 cell on any texid≠0: banner 1/2, blend 3-10, tiles 13-20, rings 11/12, pulse 12) | t45-intake §2 STILL GATED #1; t4 §3 H-1/H-2; ps2 §4 stop-9 | GVRT fmt + bytes; census 0/12/13 stands |
| Full title walk / SG-4 whole-vector (pulse+blend+rings+overlay, 22/23 GXBegin) | t45-intake §2 STILL GATED #2; t5-presheet §2 L4/L5 | genuine binds |
| H-1/H-2 pixel VALUES + per-slice dims/formats | t4 §3 H-1/H-2 | GVRT desc bytes (`text_803DA798.h` / `text_803DD5E0.cpp` — both DELETED at tip; successors per ps2 §1) |
| H-4 state-2 look; H-5 post-PRESS-START look | t4 §3 H-4/H-5; t45-intake §2 #4 | bytes + footage |
| SG-R4/B4/B5 emission (tex-bind seq 11,12,12,12,12) | ps2 §2 H-E; t5-presheet §2 L5 | genuine-only, OUT of T4 |
| `title-genuine` subject (exit-3 loud-UNAVAILABLE today) | ps2 §2 H-B; t5-presheet §1 LEG 2; t4 §6 event budget | real bytes; exit-3 is its ONLY legal tonight behavior |
| T5 LEG 2/3 genuine captures (GX_TITLE_EXIT=171/901; N=171/901) | t5-presheet §1 LEG 3; t45-intake §4 protocol #2/#3 | bytes |
| Owner-eyeball genuine artifacts (whole-element 640×480) | t5-presheet §3; t45-intake §5 | bytes + owner judgment; never synth-substituted |
| T5 owner-eyeball acceptance ("title screen") | t5-presheet §3; t45-intake §5 footage-gate map | bytes first, footage later |

**Net law (t45-intake §2):** WITHOUT bytes everything pixel-side stays blocked regardless of footage. Synth retires-to-fixture, never owner artifact (census stop-1 honored).

## 3. Queue position vs post-R-c wake chain

Chain (wake-cards-45 §1-§4): **R-c (3) → T2 (4) → T3 (5) → BK (6) → T6a (7) → T4-synth (8) → T5 (9)**. T4-synth slots **after T6a, before T5** — never parallel with BK/T6a, never before them.

- **preview.sh shared dispatch lines (EV-6):** BK (brand-knob, row 6) is the first-lander in the `:6` usage / `:54` case / `:55` usage-repeat / `:59-60` OUTDIR zone. T4 must **not** assume original-line shape; at seat it re-anchors by needle quote (`grep -cF` == 1 per site) and splices `title-synth|title-genuine` into whatever alternation is live — first-lander law, later lane re-anchors (ps2 §2 H-D collision law; t45-intake §1 preview.sh collision rows; t5-presheet §1 flag table). `:59-60` OUTDIR law UNEDITED. R-c itself does NOT edit preview.sh (swapin §4 = `gx_menu_driver.cpp` only).
- **gx_dl.mk link rows (T6a, row 7):** T6a moves `gx_dl.mk` link rows + driver :90 stub — same file as T4's H-C, different zone. At seat: re-grep H-C needles (`menu: $(BIN)/gx_menu` + link row) post-T6a; splice `title:` row cloning the live menu-row grammar (ps2 §2(c)).
- **gx_menu_dl.h endif tail anchor (EV-7):** T4 must NOT extend `gx_menu_dl.h`. Preferred path (census Q5 + landplan EV-7): **new header + new binary** — `gx_title_dl.h` / `gx_title_driver.cpp` / separate `gx_title` target; zero edits to `gx_menu_dl.h`, zero tail-anchor dependency. The three dirty code files (`gx_menu_dl.h`, `gx_menu_driver.cpp`, `preview.sh`) are the **R-c seat lane payload** — never touch, never stage, never read the working tree as source.
- **Submodule gitlink `8369a016f`:** HELD (MUST-NOT); pin-bump = row-B only, held for #432.

## 4. Dispatch GOAL paragraph (paste-ready)

`Execute docs/p3-t4-seat-brief-1.md (2d1398b) VERBATIM at landing HEAD — brief = authority; SEAT 8 T4-synth-subset, 3 typ / 4 cap, HARD CAP 45 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t45-consolidate-1.md; owning sheets: docs/p3-t4-synth-presheet-2.md (718b545 + E4 fold c797bc0 — sole hunk authority), docs/p3-t4-presheet-1.md, docs/p3-t4b-presheet-1.md, docs/p3-t45-intake-1.md §2 (synth-walkable subset), docs/p3-t5-presheet-1.md §1 (landing checklist), docs/p3-t5-presheet-1.md §2 (N=121 leg expectations), docs/p3-t5-arm-1.md (downstream T5 trigger). FAIL-CLOSED clause (verbatim): genuine/menu suite legs run ONLY through host/gx/preview/preview.sh subjects, which export the gitignored local_assets env (GX_MENU_FON etc.); direct binary launches fail CLOSED by design — a missing-asset failure is NOT a code regression, rerun via the subject, never stop the seat on it.`

Dispatch only when ALL of: P1–P4 flip GO (v8/v9 probe GREEN; waiver `93f0e5fa`; T2+T3 landed — hg3 67/68 truth/label, g9_log cap 512; R-c landed — RB_CANARY_MAX 12); BK/T6a landed (preview.sh first-lander state + gx_dl.mk link rows moved); B4 k4 pinned at THIS landing receipt (11 or 12); era-art gate still 0 (Title_eng absent → synth-only; nonzero → STOP, full-T4 = separate re-typed lane).

## 5. VERIFY-NOW intake block (all rows; verdict labels per row; live @`73e3e83`)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                          # 73e3e83 — record in wake receipt
git ls-tree HEAD external/pso-decomp                                         # 160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975 — MUST-NOT move
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8                  # 93f0e5fa (v8 landed; d4382fcd => STOP)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1   # 28:const char *g9_log[256]; → T3-UNLANDED marker
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'   # 63 truth (label 64) — T3-UNLANDED marker
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('                 # 42 naive UNMOVED (CA-A3-1, MUST-NOT)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -n 'define RB_CANARY_MAX'  # 57:#define RB_CANARY_MAX 8 — R-c-UNLANDED marker (expect 12 post-R-c)
git show HEAD:host/gx/preview/preview.sh | grep -c 'GX_LOGO_BRAND'             # 0 — BK-UNLANDED marker (row 6)
git show HEAD:host/gx/preview/preview.sh | sed -n '54p'                        # case "$SUBJECT" in window|dl|menu|logo|logo-genuine|frames-genuine) — no title-*, needle-quote governs
git ls-tree HEAD host/gx/dl/ | grep -c title                                  # 0 (T4 absent)
git show HEAD:host/gx/dl/gx_dl.mk | grep -c 'title:'                          # 0 (T4 absent)
git show HEAD:host/gx/preview/preview.sh | grep -c title                      # 0 (T4 absent)
git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/                                # 0 lines (title surface absent)
git show HEAD:host/gx/preview/preview.sh | grep -cF 'case "$SUBJECT" in window|dl|menu|logo|logo-genuine|frames-genuine) ;; *)'   # 1 (H-D needle)
git show HEAD:host/gx/preview/preview.sh | grep -cF '# usage: preview.sh <window|dl|menu|logo|logo-genuine|frames-genuine> [iterations=3]'   # 1 (H-D needle, :6 comment)
git show HEAD:host/gx/preview/preview.sh | grep -cF 'usage: preview.sh <window|dl|menu|logo|logo-genuine|frames-genuine> [iterations=3]'   # 2 (:6 + :55 echo — both sites, rewritten identically)
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF 'menu: $(BIN)/gx_menu'            # 1 (H-C needle, :33)
git show HEAD:host/gx/dl/gx_dl.mk | grep -cF '$(BIN)/gx_menu: $(OUT)/gx_menu_driver.o'   # 1 (H-C needle, link row :104)
ls host/bringup/local_assets | grep -ci Title_eng                             # 0 — synth-only gate; nonzero => STOP (full-T4 separate lane)
ls host/bringup/local_assets | grep -c title_synth                            # 2 (title_synth.gvm + title_synth.slices.json)
wc -c host/bringup/local_assets/title_synth.gvm                               # 65606
python3 -c "h=0xCBF29CE484222325;[exec('h^=b;h=(h*0x100000001B3)%(2**64)') for b in open('host/bringup/local_assets/title_synth.gvm','rb').read()];print(hex(h))"   # 0xfc1f1eb79cb71a66 (repo-prime fnv, offset 0xCBF29CE484222325)
git status --porcelain | grep -c '^ M'                                        # 3 (gx_menu_dl.h, gx_menu_driver.cpp, preview.sh — R-c lane payload; never stage, never read)
git status --porcelain | grep '^??'                                           # shape: 5 build/ dirs + scratch/ + live sibling docs — do not chase ghost dirt
```

**Expected live state at write-turn:** every queue blocker (P1–P5: v8/v9 probe, R-c, T2, T3, BK, T6a) is CONFIRMED-UNSATISFIED — this card dispatches only at a seat HEAD where P1–P7 flip GO. B4 (k4 11-vs-12) is pinned by THIS seat's receipt, not this card.

## 6. Abort rows (any mismatch ⇒ do NOT dispatch / STOP, never paper over)

1. T2/T3 unlanded (hg3 truth ≠67, g9_log cap ≠512) ⇒ T4-synth stays PARKED, chain halts at T3.
2. v8/v9 unlanded or probe not green (waiver ≠93f0e5fa) ⇒ does not start.
3. BK/T6a unlanded (preview.sh alternation still original six subjects OR gx_dl.mk link rows unmoved) ⇒ T4-synth stays PARKED behind T6a; do not type around the first-lander law.
4. `Title_eng` bytes present (local_assets grep >0) ⇒ STOP — full-T4 = separate re-typed lane; this card covers synth subset only.
5. `title_synth.gvm` absent or fnv mismatch (not `0xFC1F1EB79CB71A66`) ⇒ STOP-not-fabricate, route to supply §5 ask.
6. SG-1 era re-extraction drift vs ps2 §1.1 tip ranges ⇒ STOP that slice, pin-flag receipt.
7. preview.sh first-lander needle count ≠1 at seat HEAD (brand-knob already landed and T4 typed against stale alternation) ⇒ STOP, re-anchor by needle quote.
8. gx_menu_dl.h tail-anchor drift (any T4 hunk touching gx_menu_dl.h) ⇒ STOP — new header/binary only (EV-7).
9. Any §5 pin move (gitlink ≠8369a016f, waiver ≠93f0e5fa, trio c5dbc75d/18011B · d5ede9bb/29799B · 0da56e92/12082B, L9 fnvs, supply goldens, L9S2_*, run.sh 14×EXIT=0) ⇒ STOP-census.
10. Ring/pulse/banner emission out of scope (SG-R4/B4/B5, tex-bind seq) ⇒ STOP; genuine-only, OUT.
11. `GX_TITLE_SYNTHETIC` receipt law violation (missing banner `SYNTHETIC title supply — NOT era art`, GX_TITLE_SLICES set, synth counts genuine) ⇒ STOP.
12. hg3/menu/driver/frames suite drift at seat ⇒ stop-6, revert, report.
13. T4 already landed (any of: ls-tree title ≠0, mk `title:` ≠0, preview.sh title ≠0, GX_TITLE_SYNTHETIC present) ⇒ STOP-escalate, never double-dispatch.

## 7. Minute-gates

- **Card authoring:** 40 min hard cap (this lane, zero-build).
- **Seat dispatch (this card's trigger):** 45 min seat wall-clock → PARTIAL with explicit NOT-seat-ready rows (grep command + expected vs observed); never push, never exceed 4 events.
- **k4 landing-receipt duty:** pin k4 11 (SG-1/2/3/5 + SG-R1/2/3/5 + HOLD-a3×3) or 12 (+SG-4-partial) at THIS landing receipt; print beside it the SG-3 wire-stream golden (fnv1a64 of concatenated color0 byte stream f=0..120 + per-anchor emission-list fnvs f=0/30/60/90/119/120) — sole baseline T5 §2 greps. Terminal 12–14 pinned at T5 receipt.

## 8. Prior state (verified same-turn at write-HEAD `73e3e83`)

- HEAD `73e3e83` (P3-WAVE-ADOPT-3); REPIN-V11-SEAT landed (`f82e564` ancestor); T2/T3/R-c/BK/T6a all UNLANDED; driver 42 naive UNMOVED; menu RB_CANARY_MAX 8 (a3-fix-only); frames 24/24·37/37·25/25 (Δ0 at intake); hg3 63/64; waiver 93f0e5fa; gitlink 8369a016f; title surface absent; local_assets 0 Title_eng / 2 title_synth; 3 dirty code files = R-c seat lane payload (never touched); `??` = 5 build/ dirs + scratch/ + sibling docs.
- **T5 is downstream (row 9):** this card's dispatch arms T5 only after T4 lands — T5 trigger per `docs/p3-t5-arm-1.md` (k4 receipt + SG-3 golden + title surface present).

Cites ancestor-of-write-HEAD `73e3e83` verified same-turn: `718b545` `c797bc0` `2d1398b` `765c2b6` `3818bf5` `4cdf20b` `1cc22a8` `2897ed4` `69aa327` YES; `93f0e5fa` = waiver-LAW value, never ancestor-claimed. Discipline: no -A, no amend, no push, no kanban, no builds; Scott Lowry identity; committed reads via `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` verified same-turn, checkout untouched; disc paths never printed; local_assets path-class only; sibling docs (p3-t45-post-land-recheck-1.md, p3-t2-arm-1, p3-rc-arm-1, p3-bk-arm-1, p3-t6a-arm-1) stayed out, cited read-only. Claims==stat: docs/p3-t4synth-arm-1.md (1 file)

---
**P3-ERRATA-STAMP-7 (2026-12-02) — t4synth-arm §4 P-gates note.** §4 line 60's "R-c landed — RB_CANARY_MAX 12" P1–P4 gate is unsatisfied (live RB 8).
Corrected: trigger `2082ffb` P3-RD-MULTIBIND-1 LANDED but the reseat did NOT land — stop-datum `0d27f31` P3-MULTIBIND-STOP-1 (menu 17/19, 7 MISMATCH rows ±0 chrome-region, sheet-dispute NOT a regression, R-c' NOT seated, no want-retype, no 19/19 PASS row); card honestly parks — do NOT dispatch on this card until P1–P4 flip GO.
Re-check: `git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -n "RB_CANARY_MAX"` → 8 @:57; `git log -1 --grep '^P3-MULTIBIND-STOP-1' HEAD` → `0d27f31`.

---
**P3-T4SYNTH-STAMP-1 (2026-12-02) — t4synth-arm stamp block (append-only, zero-build, own-path explicit pathspec; committed reads only; 3 dirty trio files NEVER read/staged/touched; in-flight sibling docs (docs/p3-bkt6a-reaudit-1.md etc.) untouched; submodule gitlink 8369a016f untouched; no -A/amend/push/kanban/builds; Scott Lowry identity).** Re-verified at HEAD `29d4c16`. Rows 1–4 below; no landed text rewritten.

1. **H-B anchor SHIFT — FIRED.** `gxh_dl_draw_plate` at HEAD `gx_dl.h:107-110` (`int gxh_dl_draw_plate(unsigned ndraws, const float *vc, const unsigned *nv, …)`, `:107` line-1). Card's pre-engine cite `:96-102` is stale post-engine-landing `2082ffb` (P3-RD-MULTIBIND-1). Symbol + signature STANDS; line cite re-typed to `gx_dl.h:107-110`. Presheet-2 §2 H-B cite (`gx_dl.h:96-102`) likewise stale.
2. **§5 fnv literal-command py3 bug — FIRED (noted, not re-typed).** Card §5 one-liner (`[exec('h^=b;h=(h*0x100000001B3)%(2**64)') for b in …]`) prints the INITIAL hash `0xcbf29ce484222325` under Python 3 (exec inside a list comprehension does not bind `h` in the outer scope). Golden `0xfc1f1eb79cb71a66` verified CORRECT via plain loop (`h=0xCBF29CE484222325`; per byte `h^=b; h=(h*0x100000001B3)%(2**64)`). Card's expected value STANDS; seat should re-type the fnv command or use the plain-loop form.
3. **§8 `??`-shape stale — FIRED (note).** Card §8 says `?? = 5 build/ dirs + scratch/ + sibling docs` — stale. At HEAD `29d4c16` the live `??` shape is: 5 build/ dirs (`build/bringup/`, `build/gxdl/`, `build/gxwindow/`, `build/input/`, `build/vi_branch/`) + `scratch/` + 1 in-flight sibling doc (`docs/p3-bkt6a-reaudit-1.md`, untracked, NEVER touched/staged). No sibling docs staged; the precheck-era claim "5 build dirs + scratch/ only" is stale in the other direction (sibling doc appeared since `f261291`); card §8's "+ sibling docs" tail is stale. `git status --porcelain | grep '^??'` re-checked same-turn.
4. **Verdict — FIRED.** Card 69857c5 needs only a STAMP, never a retype: the paper side remains SEAT-READY (paper) — era side CLEARED (gitlink frozen @`8369a016f`, §1 rows STANDS, §2 needles count==1/0 as typed, §2 H-B anchor re-typed above) — but the dispatch gate (P2 T2+T3 / P3 R-c / P4 BK/T6a / B4 k4) is NOT met; P1 v8/v9 probe is **SATISFIED-SINCE** (`f82e564` REPIN-V11-SEAT landed Dec 1, ancestor YES, probe v4 GREEN — CLOSURE 78 rows missing=0, LEG0b GREEN, all lane legs rc=0, hg3_trial 63/63, menu 13/13, logo 13/13, driver CHECKs 42, supply goldens MATCH — committed record only, not re-run as a runtime). No retype of the dispatch GOAL paragraph, §4 gate, or §5/§6 rows. T4-synth stays PARKED behind T6a; do NOT dispatch against HEAD `29d4c16`.

Claims==stat: docs/p3-t4synth-arm-1.md (1 file).

---

**P3-SQ-FIRE-2 (2026-12-02) — §8 landed-text refresh (zero-build, append-only).** Re-verified at fire time (HEAD `51b8e58`, sibling lanes live mid-lane). The §8 landed text (line 88 VERIFY-NOW block "+ live sibling docs" tail and line 117 prior-state "?? = 5 build/ dirs + scratch/ + sibling docs") is stale on the sibling-docs tail. Live `??` = 6 lines (5 build/ dirs `build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/` + `scratch/`), no sibling docs untracked at fire time — `git status --porcelain` re-checked same-turn. Sibling lanes in-flight mid-lane (`docs/p3-t2-fixprep-1.md` staged — sibling, NEVER staged/touched by this lane). 3 M trio unchanged (R-c' payload, never read/staged/touched). Landed text never rewritten; successor stamp only. Dispatch gate unchanged (P2/P3/P4/B4 UNSATISFIED); T4-synth stays PARKED.

---
**P3-L2-STAMP-4 (2026-12-02) — row 4 collapse pointer (§7 AMEND-FOLD).** Stamp already fired pre-landing as P3-ERRATA-STAMP-7 `064b0e7` + P3-T4SYNTH-STAMP-1 `b692adf` — collapse to one-line pointer, no re-append. Trio now COMMITTED (b21b669, 0 M); landing facts: 19/19 + run.sh rc=0; RB_CANARY_MAX 12 @:57; CHECK 9; spawn 13/12; A88C5A36 >=1 (2); driver 616L; preview.sh 342L. Re-check: `git status --porcelain -- host/ | grep -c '^ M'` -> 0.

---

**P3-T4B-STAMP-1 (2026-12-02) — reaudit-1 queued rows 3/5 (+ row 1 pointer; append-only, zero-build, own-path explicit pathspec; committed reads only; trio committed b21b669 — trio files 0 M live (`git status --porcelain -- host/gx/dl/gx_menu_dl.h host/gx/dl/gx_menu_driver.cpp host/gx/preview/preview.sh` → EMPTY); the single `host/` M at fire time is `host/bringup/gen_ladder9_trial.py`, NOT trio, never read/touched; submodule gitlink 8369a016f untouched; in-flight sibling docs untouched; no -A/amend/push/kanban/builds; Scott Lowry identity).** Re-verified at HEAD `51c812f`. No landed text rewritten.

1. **k4=13 caveat — FIRED (row 3).** Reaudit §5: machine count (t45-intake §3 :90 / ledger §9 :327) gives T4b → **13** by counting SG-R1..R5 = 5 legs (incl. SG-R4). But synth-scope = SG-R1/R2/R3/R5 (4 legs — SG-R4 tex-bind seq 11,12,12,12,12 is genuine-only, §2a/§2b + intake §2 STILL GATED #2) + HOLD-a3 (i)(ii)(iii) loud-SKIP CHECKs (3, denominators identical) = **7 legs → k4 5→12**. k4=13 is the post-genuine-landing total (incl. SG-R4), NOT the synth-only landing figure. Integrator picks 11 vs 12 at T4b receipt (OQ-1 grammar — same as T4's 11-vs-12; §7 k4 duty). Do NOT pin k4=13 as the synth-subset landing figure. Cite: reaudit §5; intake §3 :87-91.
2. **R-c reseat LANDED — SUPERSEDED-by-b21b669 (row 5).** This doc's §3/§8 "three dirty code files" / "3 dirty code files = R-c seat lane payload" premise is STALE — already stamped by P3-L2-STAMP-4 (collapse pointer, above) + P3-SQ-FIRE-2 + P3-T4SYNTH-STAMP-1. Trio committed (b21b669, 0 M); landing facts 19/19 + run.sh rc=0; RB_CANARY_MAX 12 @:57; CHECK 9; spawn 13/12; A88C5A36 >=1 (2); driver 616L; preview.sh 342L. No re-append of the fact — collapse pointer stands. Re-check same-turn: `git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'` → RB_CANARY_MAX 12; `git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l` → 616; `git show HEAD:host/gx/preview/preview.sh | wc -l` → 342.
3. **Trigger predicate — stands (row 1 pointer).** Re-verified @HEAD `51c812f`: `^P3-T2-SEAT-1` / `^P3-T3-SEAT-1` / `^P3-BRANDKNOB-LAND-1` / `^P3-T6A-SEAT-1` / `^P3-T4-SYNTH-1` all 0 hits; title surface 0 (`ls-tree HEAD host/gx/dl/ | grep -c title` → 0; `gx_dl.mk` `title:` → 0; `preview.sh` `title` → 0; `GX_TITLE_SYNTHETIC` → 0 lines). T4-synth stays PARKED behind T6a (already stamped P3-ERRATA-STAMP-7 / P3-T4SYNTH-STAMP-1 row 4 / P3-SQ-FIRE-2; not re-stamped).

Claims==stat: docs/p3-t4synth-arm-1.md (1 file).
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t4synth-arm-1.md:97 needle "preview.sh alternation still original six subjects" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
