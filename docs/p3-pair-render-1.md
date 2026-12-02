# P3-PAIR-RENDER-1 — post-E1/E2 pair-render owner-check plan: V-bitrep flip, whole-element before/after (docs only, ZERO-BUILD, 2026-12-01)

Pre-carded for the post-E2 wake (ONE seat event). Sibling lanes land doc commits mid-lane; every cited sha was `merge-base --is-ancestor` YES same-turn at the live HEAD recorded below. Read IN FULL this turn (committed reads only, `git show HEAD:<path>` / `git show 3f453c7:<path>` / `git show 2772a0e:<path>`; working tree never read as source):
- `docs/p3-rgb5a3-witness-1.md` — witness rows + which elements their pixels differ on (§2 branch table, §3 scaling deltas, §4 reproduction proofs, §6 stop-level datum)
- `docs/p3-a3-rb-integration-1.md` §1/§2/§3/§5/§6 — changed menu wants (pasted, never re-derived), RB-CA-6/7 teeth, menu-suite 13/13 post-flip expects, E2 rows
- `docs/p3-eyeball-pack-1.md` — frame set / caption grammar / vision-QA rules (neutral prompts, defect-word ban, two-independent-images rule, paste-ready read-in sentence)
- `docs/p3-td-presheet-1.md` — read; no golden pixels named (T-d is host-side test-file text; its golden bytes are `SystemSaveData` struct state, not render pixels) — nothing to carry into this plan
- `host/gx/preview/preview.sh` @ HEAD — subject alternation `window|dl|menu|logo|logo-genuine|frames-genuine`; OUTDIR refusal `case "$OUTDIR" in "$R"/*) ... exit 2`; exit-3 supply-absent channel (`menu` + `logo-genuine`); `GX_DL_DEBUG=1` exported by the script; `GX_MENU_FON`/`GX_MENU_GVP` and `GX_LOGO_GVR`/`GX_LOGO_GVP` exported by the script; `PREVIEW_HOLD`/`PREVIEW_FORCE_NO_TCC` caller-env
- `host/gx/dl/gx_logo_clut.h` @ `3f453c7` and @ HEAD — `gxh_rgb5a3_rgba8` (V-bitrep body, landed E1) + `gxh_rgb5a3_rgba8_oldpol` (verbatim pre-flip snapshot, pinned for the CMPR le5a3 canary); diff `3f453c7..HEAD` = **comment-only** on `host/gx/dl/gx_logo_driver.cpp` (C5, E2 @ `aad13b8`); clut.h byte-identical 3f453c7..HEAD
- `host/gx/dl/gx_menu_driver.cpp` @ HEAD — `g_want` 11 named cells + CA-7 trio + case-8 CA-A3-2 (oldpol canary) + `RB_CANARY_MAX 8`
- `host/gx/dl/gx_logo_driver.cpp` @ HEAD — sinbd board path (era CLUT bank, fmt-2, `gxh_pal8_clut_expand_ti8x4`) + sega_logo_e01 CMPR slice path (`gxh_cmpr_expand_ti8x8`, CMPRBE law) + fixture AV-1 path (`gxh_pal8_rgba8`, decode-independent)

HEAD at write: `58816c2` (re-resolved at commit step). Submodule gitlink `8369a016f…` untouched, era reads never performed. Disc paths never printed; local_assets path-class only (bytes never committed). ZERO-BUILD: no make/ninja/run.sh/preview/binary/build/ writes performed by this lane; python stdlib only on untouched local_assets bytes.

## 1. The flip, one paragraph

E1 @ `3f453c7` (P3-A3FIX-E1, owner conviction 2026-11-30) flipped `gxh_rgb5a3_rgba8` from the pre-flip landed law (polarity: `bit15=1` → RGBA444 / `bit15=0` → opaque RGB555, floor division `×17`/`×255/31`/`×255/7`) to the V-bitrep law (`bit15=1` → opaque RGB555 bit-replication `(v<<3)|(v>>2)` / `bit15=0` → RGBA444 bit-replication `(v<<4)|v`, alpha `(a<<5)|(a<<2)|(a>>1)`). The pre-flip body is preserved verbatim in-tree as `gxh_rgb5a3_rgba8_oldpol` — pinned for the planted CMPR le5a3 canary (`gxh_cmpr_block_rgba8_le5a3_canary`) and nothing else. CMPR (the `sega_logo_e01` slice + the whole CMPRBE law) is UNCHANGED: endpoints stay plain RGB565 BE halfwords (`gxh_rgb565_rgba8`), and the only RGB5A3-in-CMPR surface is the planted canary, which stays oldpol-pinned by design. The fixture AV-1 palette (`gxh_pal8_rgba8`) is UNCHANGED (no decode law touches it).

E2 @ `aad13b8` landed comment-only (`:919` band law re-derivation; TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005 STOP-3 no-fire; menu preview 14/14 PASS incl. id-8 CA-A3-2; logo preview 13/13 PASS). E2 did NOT re-pin or re-decode anything.

## 2. Which elements provably differ (computed this turn, stdlib python, verbatim port of both C bodies)

### E-A — menu text block (subject `menu`)
The 16-entry fmt-2 bank `b256_menutext01_e.GVP` payload @+0x10 (32 B, fnv `0xBD4DD1C8E5D4569E` == RB_GVP_FNV pin). **15 of 16 entries differ** (invariant: idx0 `0xFFFF` → `(255,255,255,255)` both laws).

Named rendered cells (driver `:216-233`, post-E2 wants at HEAD):

| cell | coords | idx | old (pre-flip) | new (V-bitrep) | delta |
|---|---|---|---|---|---|
| T1 | (71,335) | idx3 `0x7BBB` | (246,238,222,255) | (187,187,187,255) | dR=-59 dG=-51 dB=-35 |
| T7 | (115,334) | idx3 `0x7BBB` | (246,238,222,255) | (187,187,187,255) | dR=-59 dG=-51 dB=-35 |
| T8 | (126,335) | idx3 `0x7BBB` | (246,238,222,255) | (187,187,187,255) | dR=-59 dG=-51 dB=-35 |
| CA-7 | (84,332) | idx3 `0x7BBB` | (246,238,222,255) | (187,187,187,255) | dR=-59 dG=-51 dB=-35 |
| CA-7 | (89,332) | idx1 `0x0000` | (0,0,0,255) | (0,0,0,0) | dA=-255 (opaque black → transparent) |
| CA-7 | (95,332) | idx2 `0x5000` | (164,0,0,255) | (0,0,0,182) | dR=-164 dA=-73 (red → black-@182) |

All other rendered glyph pixels using idx1–idx15 move identically (full 16-entry delta list in §5).

### E-B — sinbd board (subject `logo-genuine`, fmt-9 C8 container + era CLUT bank fmt-2)
The 256-entry fmt-2 bank `hyouji_a.gvp` payload @+0x10 (512 B, 528 B total). **255 of 256 entries differ** (invariant: idx0 `0xFFFF` → `(255,255,255,255)` both laws). Named row (eyeball-pack §3, corrected value): idx1 `0x0078` → old (0,24,197,255) → new (0,119,136,0) (dG=+95 dB=-61 dA=-255). Note: eyeball-pack §3 marks hyouji_a[1] **SUPPLY-GATED (A-1) → OUT of chrome expectation** — do not print it as a chrome-frame expectation; it is the era CLUT decode of the board, not a chrome swatch.

### E-C — sega_logo_e01 CMPR slice (subject `logo-genuine`, the L9/L8-P4 slice) — CONTROL, NOT DIFFERING
CMPRBE law (`gxh_rgb565_rgba8` endpoints, MSB-first texel columns) + the planted le5a3 canary pinned oldpol — **zero rendered-pixel delta**. Do not present it as a flip-affected element; it is the negative control proving the flip is scoped to fmt-2 TLUT decode.

### E-D — fixture regime (subject `logo`, AV-1 stand-in path) — CONTROL, NOT DIFFERING
`gxh_pal8_rgba8` (fixture palette, decode-independent) — **zero rendered-pixel delta**. Do not present it as a flip-affected element.

## 3. Invocations (NEW-law renders — executable at HEAD, no edits, no build)

Both subjects are dump-hook subjects: `GX_DL_DEBUG=1` is exported by preview.sh itself; `OUTDIR` must live outside the repo (in-repo → exit 2, "proof frames are never committable"); iterations=1 (`1`); `PREVIEW_HOLD` unset (non-interactive); `PREVIEW_FORCE_NO_TCC` unset (dump-hook legs need no permission); `GX_MENU_CANARY` unset (normal render, not a canary child).

**Invocation A — menu text block (E-A):**
```
OUTDIR=/tmp/a3_pair_menu sh host/gx/preview/preview.sh menu 1
```
- Subject `menu` — R-b font supply required: `GX_MENU_FON`/`GX_MENU_GVP` exported by preview.sh from `local_assets` (path-class only; both present at HEAD — `S18all04.fon` + `b256_menutext01_e.GVP`); supply absent → **exit 3** (loud, not a render failure).
- Expected exit 0; driver receipt: 13/13 suite legs + id-8 CA-A3-2 canary (post-E2: **14/14 PASS**, menu suite); artifact: `/tmp/a3_pair_menu/menu_dump-iter1-*.png` (full whole-element render of the composed menu frame: chrome fan/bands + `"PSO EP"` text line, z=-2.0f).
- The PNG is NOT committed; `git ls-files | grep -cE '\.png$'` stays 0.

**Invocation B — sinbd board + sega_logo_e01 slice (E-B + E-C):**
```
OUTDIR=/tmp/a3_pair_logo sh host/gx/preview/preview.sh logo-genuine 1
```
- Subject `logo-genuine` — sinbd supply required: `GX_LOGO_GVR`/`GX_LOGO_GVP` exported by preview.sh from `local_assets` (`sinbd.gvr` + `hyouji_a.gvp`, both present at HEAD); supply absent → **exit 3**.
- Expected exit 0; driver receipt: 13/13 legs + TI 0.2625 / CANARY 0.6851 (post-E2); artifact: `/tmp/a3_pair_logo/logo_dump-iter1-*.png` (full whole-element render: sinbd board via era CLUT fmt-2 decode + sega_logo_e01 CMPR slice on the 1:1 quad, 640x480 presented field).
- **Read the receipt, not just the artifact** — the PNG's sinbd pixels are the only flip-affected surface in this frame; the CMPR slice is the negative control.

**OLD-law side — NOT executable at HEAD (honest, loud):**
`preview.sh` has NO old-law switch. The pre-flip law (`3f453c7~1` = `2772a0e`) is not wired into any renderer at HEAD — `gxh_rgb5a3_rgba8_oldpol` exists in the header but is consumed only by the planted canaries (`gxh_cmpr_block_rgba8_le5a3_canary` + menu case 8). A pre-flip whole-element PNG would require a build of the pre-flip tree (throwaway worktree + build) — **a build-gated SEAT-TIME-DUE leg, NOT executable by a zero-build lane, and NOT pre-carded as an invocation** (it would also dirty a seat-owned file or require re-pinning — the wrong rung). The owner-eyeball plan therefore uses: **left pane = owner's pre-flip TV memory (not a file), right pane = NEW-law PNG** — exactly the "match to your TV memory" grammar. The discriminator table (§5) carries the exact old-vs-new values so the owner can adjudicate from the numbers even without a file.

## 4. Side-by-side layout spec (per pair)

- **Whole-element renders only** — no crops, no alpha strips, no index swatches, no 1x1 palette samples (fleet law: owner adjudicates real signboard plate / actual menu text block; sub-1/255 deltas never go to the eye).
- **Two panes, one pair:** left pane = pre-flip law (owner's TV memory / historical render — NOT a file at HEAD, disclosed); right pane = the NEW-law whole-element PNG from preview.sh (the artifact above).
- **Pair 1 — menu text block:** left = pre-flip `"PSO EP"` line (cream/red/black cells per pre-flip values); right = post-flip render (gray stems `0xBBBBBBFF`, idx1 cell transparent `0x00000000`, idx2 cell black-@182 `0x000000B6`).
- **Pair 2 — sinbd board (logo-genuine):** left = pre-flip sinbd board (owner's TV memory); right = post-flip board (fmt-2 era CLUT decode, 255/256 entries moved).
- **Caption law (verbatim, per pair):**
  > geometry/motion era-law typed; renders are era-asset (NOT synth) whole-element captures under the V-bitrep color law (owner conviction 2026-11-30); menu/logo renders are NOT owner-accepted era art (the sega_logo_e01 CMPR slice is the negative control — unchanged by the flip); PRESS START/synth is N/A here (no synthetic frames); no synthetic-color placeholder in an owner-judgment frame; the render never substitutes owner pixels.
- **Vision-QA rules (eyeball-pack §5, binding):** two-independent-images rule (determinism double-run FIRST — any nondeterminism = harness defect, STOP before the eyeball set); neutral prompts only — describe position/geometry/motion, never verdicts; defect words forbidden in prompts (`glitchy`, `broken`, `wrong`, `bad`, `ugly`, `defect`, `not era`, `not like`, `should look like`, `doesn't look like`).
- **Paste-ready owner read-in sentence (per pair, verbatim):**
  > Rival view A (this handoff): the NEW-law (V-bitrep) whole-element render — [menu: the composed menu frame with the "PSO EP" text line; logo: the 640x480 sinbd board + sega_logo_e01 slice] — captured under the owner-conviction color law. Rival view B (the pre-flip law): no file exists at HEAD — the pre-flip image is your TV memory; the discriminator table in this plan carries the exact old-vs-new values per cell. Match the right pane against your TV memory; your word settles the flip-vs-memory question only. The CMPR slice (sega_logo_e01) is unchanged by the flip — do not read it as a flip-affected element.
- **A-3 honesty caveat (verbatim, mandatory on the first owner-facing artifact):**
  > §2 confirmations rest on raw bytes + external witness consensus + Scott-ruling (witness law = repo law), NOT on hardware pixel anchors.

## 5. Discriminator table (element / pixel row / old value / new value / what footage settles it vs what needs other evidence)

| # | element / pixel row | old value | new value | what footage settles it | what needs other evidence |
|---|---|---|---|---|---|
| 1 | menu T1 (71,335) idx3 `0x7BBB` | (246,238,222,255) | (187,187,187,255) | gray stem tone: cream→gray — the whole-element text block vs TV memory | menu suite ±0 legs (T1/T7/T8 `0xBBBBBBFF`); RB-CA-7/CA-A3-2 teeth |
| 2 | menu CA-7 (89,332) idx1 `0x0000` | (0,0,0,255) opaque black | (0,0,0,0) transparent | the S glyph's idx1 cell: black→transparent (shows bg) — the whole-element text block vs TV memory | menu suite ±0 legs (`0x00000000`); alpha-passthrough confirmation (rb-integration §2 hazard: got α=255 where want α<255 ⇒ sampler composites alpha ⇒ structural break, STOP) |
| 3 | menu CA-7 (95,332) idx2 `0x5000` | (164,0,0,255) red | (0,0,0,182) black-@182 | the O glyph's idx2 cell: red→black-@182 — the whole-element text block vs TV memory | menu suite ±0 legs (`0x000000B6`); same alpha-passthrough hazard |
| 4 | menu T7/T8 idx3 | (246,238,222,255) | (187,187,187,255) | same as row 1 — the E/P2 stems | same as row 1 |
| 5 | sinbd board, hyouji_a idx1 `0x0078` | (0,24,197,255) | (0,119,136,0) | board tone/hue vs TV memory | L7-T1/C1E/C2E era-chain legs; L7-P4 band re-derivation (TI 0.2625 / CANARY 0.6851); **NOT a chrome-frame expectation** (A-1 supply gate) |
| 6 | sinbd board, 255/256 bank entries (idx0 invariant) | old per-entry | new per-entry (full list below) | whole-board tone vs TV memory | L7-C2E + L8-P1/P2 readback legs; L7-P4 metric |
| 7 | sega_logo_e01 CMPR slice | — | — | **NO delta — negative control** | L8-P4 coherence + L9-C2 native mosaic (unchanged; CMPRBE law) |

Full menu-bank delta (15 differing entries; invariant idx0): idx1 `0x0000` (0,0,0,255)→(0,0,0,0) · idx2 `0x5000` (164,0,0,255)→(0,0,0,182) · idx3 `0x7BBB` (246,238,222,255)→(187,187,187,255) · idx4 `0x3000` (98,0,0,255)→(0,0,0,109) · idx5 `0x6777` (205,222,189,255)→(119,119,119,219) · idx6 `0x1000` (32,0,0,255)→(0,0,0,36) · idx7 `0x2000` (65,0,0,255)→(0,0,0,73) · idx8 `0x0000` (0,0,0,255)→(0,0,0,0) · idx9 `0x6444` (205,16,32,255)→(68,68,68,219) · idx10 `0xEF7B` (255,119,187,218)→(222,222,222,255) · idx11 `0x6111` (197,65,139,255)→(17,17,17,219) · idx12 `0x7999` (246,98,205,255)→(153,153,153,255) · idx13 `0x5777` (172,222,189,255)→(119,119,119,182) · idx14 `0x3333` (98,205,156,255)→(51,51,51,109) · idx15 `0x8000` (0,0,0,0)→(0,0,0,255).

Full hyouji_a-bank delta: 255 of 256 entries differ (invariant idx0 `0xFFFF`); the per-entry table is machine-regenerable (stdlib python, both C bodies verbatim — see §2); the named row (idx1 `0x0078`) is the only one eyeball-pack §3 binds.

**What footage settles vs what needs other evidence (one line):** the whole-element renders (E-A, E-B) settle the *tone/hue/alpha* of the flip-affected surfaces vs the owner's TV memory; nothing else in the frame is affected. Footage does NOT settle the polarity law itself — that is already owner-ruled (witness doc §6: external consensus + Scott-ruling = repo law; a contradiction would be a new decode-law rung + full re-anchor cascade, NOT a zero-build lane event). Other evidence (battery): the menu suite 13/13 legs (leg 12 per-cell expects, teeth in §2), the logo driver 13/13 legs + TI/CANARY band, the CA-A3-2 oldpol canary (id 8), and the fixture AV-1 path (unchanged).

## 6. Stop conditions (binding; any ⇒ STOP, receipt, never paper over)

1. **NO pair differs at recognizable scale** — if the menu/sinbd deltas above were all sub-1/255 in every channel AND no rendered cell moved (it is NOT the case — see §2: dA=-255, dR=-59, dA=-255 on the named cells), then the flip is battery-verified only and **owner-eyeball is NOT-NEEDED-FOR-LAW** — say so loudly and disclose. **This does NOT fire today** (15/16 menu + 255/256 sinbd entries move; dA=-255 and dR=-59 on the named cells) — owner-eyeball is REQUIRED.
2. `preview.sh` exit 3 (menu or logo-genuine supply absent) ⇒ STOP, disclose — do not substitute fixture regimes; fixture renders are decode-independent and would launder the flip-affected surface.
3. `preview.sh` exit 2 (in-repo OUTDIR or usage) ⇒ STOP.
4. `preview.sh` exit 5 (driver binary missing) ⇒ STOP — build owner-side (`gx_menu`/`gx_logo` are owner/seat-side outputs; this lane never builds).
5. `preview.sh` exit 1 (artifact missing / ppm2png fail) ⇒ STOP — harness defect, do not hand the owner a partial frame.
6. Menu suite ±0 MISMATCH with got α=255 where want α<255 (rb-integration §2 hazard) ⇒ sampler composites alpha ⇒ structural readback-model break beyond polarity ⇒ STOP (E1 hazard class), do not proceed to anchor retype.
7. Owner convicts the OLD law (new render does not match TV memory) ⇒ new decode-law rung + full re-anchor cascade (bank/box/page fnvs, 13 G-cells, rd-tree propagation) — NOT executable by a zero-build lane; escalate to owner decision (witness doc §6).
8. Any pin move (CMPR trio, L9 fnvs, driver 42, hg3/menu/logo/frames meters, waiver `93f0e5fa`-only law) ⇒ collision STOP, disclose, revert, never re-pin blind.
9. Double-run nondeterminism (the eyeball-pack §5 two-independent-images rule) ⇒ STOP before launching the eyeball set.
10. `frames-genuine` subjects are NOT in this plan (L8/L9 frames are the T4/T5 owner-eyeball chain, not the flip); do not substitute.

## 7. Verdict

**PLAN-READY-FOR-WAKE.** Two NEW-law invocations (menu + logo-genuine), both executable at HEAD with no edits and no build; the OLD-law side is honestly marked NOT-RENDERABLE-AT-HEAD (TV-memory + discriminator table); the CMPR slice is the negative control; stop-condition 1 is discharged (pairs DO differ at recognizable scale) so owner-eyeball is REQUIRED, not NOT-NEEDED-FOR-LAW.

## 8. Counts (exact)

- Elements: **4** (2 flip-affected: menu text block E-A, sinbd board E-B; 2 negative controls: sega_logo_e01 CMPR slice E-C, fixture AV-1 path E-D).
- Menu bank: 16 entries, 15 differ, 1 invariant (idx0 `0xFFFF`).
- hyouji_a bank: 256 entries, 255 differ, 1 invariant (idx0 `0xFFFF`).
- Named cells with deltas: **6** (T1/T7/T8 idx3 + CA-7 trio idx3/idx1/idx2).
- Invocations: **2** (menu + logo-genuine); NEW-law only; OLD-law: NOT-RENDERABLE-AT-HEAD.
- Discriminator rows: **7** (§5).
- Stop conditions: **10** (§6).

Discipline: ZERO-BUILD; repo reads `git show HEAD:<path>` + `git show 3f453c7:<path>` + `git show 2772a0e:<path>`; submodule gitlink `8369a016f` untouched (ls-tree same-turn); committed reads only; disc paths never printed; local_assets path-class only, bytes never committed; no -A/amend/push/kanban/builds; Scott Lowry identity; own-path add exactly this file.
*Claims==stat: docs/p3-pair-render-1.md*

## 9. Errata (append-only, own-path; steer-corrected, ZERO-BUILD)

- **E2 LANDED (post-landing actuals-cited):** E2 @ `aad13b8` is landed at this commit (verified same-turn: ancestor YES; E2 receipts TI 0.2625 / CANARY 0.6851, menu preview 14/14 incl. id-8 CA-A3-2, logo preview 13/13 PASS). §1/§3/§5 rows that cite E2 receipts are post-landing actuals-cited, NOT conditional — no "if E2 lands" rows remain.
- **Non-duplication vs the fresher discriminator lane:** the discriminator half of this task also exists in a fresher lane (`deleg_fff388d5`, `docs/p3-a3-discriminators-1.md` — not yet present at HEAD as of this errata; untracked/uncommitted at write time). This doc's §5 carries the **eyeball-facing subset** (cell-level old-vs-new values for the owner's whole-element pair, with the footage/battery split per row); the fresher lane's table is the **law-vs-law witness/discriminator view** (witness rows, polarity, scaling-constant deltas). Do NOT re-type or re-derive the law-vs-law rows here; if the fresher lane lands with an overlapping table, trim §5 to the eyeball-facing subset and point at its rows — never re-derive. Where this doc's §5 overlaps, the fresher lane is authoritative for law/discriminator rows; this doc's §5 remains the owner-eyeball input.
- **Not-finished (named, per cap-wrap steer):** the OLD-law whole-element PNG leg is NOT executable at HEAD (no old-law switch in preview.sh; pre-flip law unwired; oldpol snapshot only for planted canaries) — it is a build-gated SEAT-TIME-DUE leg, not a zero-build lane event. §3/§4 therefore carry TV-memory + discriminator-table as the honest left pane. Everything else in §1-§8 is landed/committed and verifiable at HEAD.
*Claims==stat: docs/p3-pair-render-1.md*
