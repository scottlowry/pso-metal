# P3-BRAND-KNOB-1 — typed seat-ready spec: `GX_LOGO_BRAND=sega|st|adx` (card t_brandknob, ZERO-BUILD)

HEAD verified same-turn at `ccb1fda` (every host cite below re-opened via `git show HEAD:<path>` this turn; needle-anchored — re-count `count==1` at typing time). Era pin `6b38b53837` READ-ONLY object-level; `TAdSoniclogo.cpp:29-31` (`render_logo_with_default(sonic_logo_object, 16, -1, -150.0f)`) re-read this turn. Unblocks the 17ef3e4 blocked note: "ST/ADX base-arg NOT re-rendered — plate helper is tex_base-arg'd but preview carries no brand env, not trivial." `compose_settled_plate(tex_base,…)` (driver :627) already takes the base; this spec adds only the env plumbing, fail-closed validation, and loud-skip disposition for SEGA-calibrated legs. Driver total CHECK count stays 42 (`grep -c 'CHECK('` this turn).

## 1 — Knob law

`GX_LOGO_BRAND` ∈ {`sega`,`st`,`adx`}, default **sega when unset/empty = byte-identical today's behavior, zero pin moves**. Family bases per era selector law (era-draw §1 table; gbix macros frames-spec F2 :216-222):

| brand | tex_base | slices (l8 indices) | era cite @6b38b53837 [post-v5: re-verify at tip] |
|---|---|---|---|
| sega | 8 | sega_logo_e01..e08 | TAdSEGAlogo.cpp:66-68 |
| st | 16 | st_logo01..08 | TAdSoniclogo.cpp:29-31 (re-read this turn) |
| adx | 0 | gc_adx01..08 | TAdADXlogo.cpp:32-34 |

Supply needs ZERO new assets: the 24-slice roster in `host/bringup/local_assets/logo_e.gvm` + `logo_e.slices.json` (path class; names+hashes here only) already carries all three families — L8-S2 walk pins count 24, L8-W1 attr==index x24, L8-D1 dedupe 16 unique. Invalid value fails CLOSED before any render.

## 2 — Driver hunks (`host/gx/dl/gx_logo_driver.cpp`; needles in bold-quotes)

**H1 — env read + fail-closed validation** (insert after needle `"const char *gvr_env0 = getenv(\"GX_LOGO_GVR\");"` :663, so any regime with a typo fails, fixture included; rc=2 matches :999/:1002 supply-error grammar):

```c
/* P3-BRAND knob: GX_LOGO_BRAND=sega|st|adx (default sega — byte-identical). */
const char *brand_env = getenv("GX_LOGO_BRAND");
const char *brand = (brand_env && *brand_env) ? brand_env : "sega";
int logo_brand_base, logo_brand_canary; const char *brand_slices;
if (!strcmp(brand, "sega"))      { logo_brand_base = 8;  logo_brand_canary = 0; brand_slices = "sega_logo_e01..e08"; }
else if (!strcmp(brand, "st"))   { logo_brand_base = 16; logo_brand_canary = 0; brand_slices = "st_logo01..08"; }
else if (!strcmp(brand, "adx"))  { logo_brand_base = 0;  logo_brand_canary = 8; brand_slices = "gc_adx01..08"; }
else { fprintf(stderr, "GX_LOGO_BRAND='%s' invalid (sega|st|adx) — fail closed\n", brand); return 2; }
const int brand_sega = logo_brand_base == 8;
char brand_tag[16]; snprintf(brand_tag, sizeof brand_tag, "seq_%s", brand);  /* /tmp/cla instrument stem */
```

**H2 — L9-C1 (table census, KEEP, base-parameterized)**: needle `"int k = 8 + seq_tiles[i][4];"` :1187 → `"int k = logo_brand_base + seq_tiles[i][4];"`; needle `"if ((k >= 8 && k < 16) ? seen[k] != 1 : seen[k] != 0) c1_ok = 0;"` :1201 → `"if ((k >= logo_brand_base && k < logo_brand_base + 8) ? …"`. CHECK :1210 text `"tex_base 8 selects the WHOLE sega family — 8 disjoint tiles map indices 8..15 exactly once"` → `"tex_base %d selects the WHOLE %s family — 8 disjoint tiles map indices %d..%d exactly once"`, args `logo_brand_base, brand, logo_brand_base, logo_brand_base+7` (sega prints byte-identically). C1 verifies the TILE TABLE only — brand-invariant law, never a skip candidate.

**H3 — L9-C2 (native mosaic ±0, KEEP, base-parameterized)**: second occurrence of needle `"int k = 8 + seq_tiles[i][4];"` :1220 → brand base. The :1243 texel-fnv printf already prints `l8_texname_str[k]` → auto-labels brand slices. CHECK :1248 text brand-free — untouched.

**H4 — kept-leg instrument paths** (G1 :1312-1313 dump+reopen `"/tmp/cla/seq_sega_composite_canvas.png"`, F1 :1696-1697 `"/tmp/cla/seq_sega_faded.png"`): build `char p1[64]; snprintf(p1, sizeof p1, "/tmp/cla/%s_composite_canvas.png", brand_tag);` (and `"%s_faded.png"`) at the sites; CHECK texts :1319/:1703 take `%s` for the path (sega prints identically). H1 has no path. S1/S3 paths stay hardcoded — those legs never run in non-sega modes (§4).

**H5 — loud SKIP wrappers** for the 7 SEGA-calibrated CHECKs (each skipped leg prints its own `CHECK(1, "…SKIPPED…")` line — L7-P4 :982 grammar, keeps every meter denominator identical across brands; never silent-pass):

```c
else CHECK(1, "L9-<leg> SKIPPED (SEGA-calibrated leg — brand=%s tex_base %d; owner-eyeball capture, no era-truth census for this family)", brand, logo_brand_base);
```

Wrap verbatim: L9-S1 (:1323-1381 block, 1 CHECK), L9-S2 band-character (:1418-1489 block incl. STRIP/SMEAR forks, 2 CHECKs), L9-S3 (:1492-1537, 1), L9-U1 (:1539-1580, 1), L9-U2 (:1582-1605, 1), L9-U3 (:1607-1628, 1). Inside non-sega else-branches of U1–U3, ONE state guard before H1: `gx_dl_set_texture(256, 256, seq_texb); render_tick(); gxh_dl_flush();` (restore triplet verbatim from :1604-1605; lives ONLY in the non-sega branch — zero extra presents in sega mode). Seat must confirm L9-H1/F1 green under st/adx; if canvas state diverges anyway, that disclosed guard is the fix, nothing else.

**H6 — L9-K1 canary (KEEP, base-parameterized)**: needle `"int k = seq_tiles[p][4];                    /* base 0         */"` :1711 → `"int k = logo_brand_canary + seq_tiles[p][4];"`; CHECK :1736 text `"the wrong family base (0 == ADX, TAdADXlogo.cpp:33)"` → `"the wrong family base (%d == %s, …)"` args `logo_brand_canary, (logo_brand_canary ? "sega" : "ADX")` — sega mode prints byte-identically (canary 0). Canary must stay a DIFFERENT family than the brand: `{sega:0, st:0, adx:8}`.

**H7 — settled regime** :1762: needle `"int prc = compose_settled_plate(8, offx, offy);   /* SEGA brand block */"` → `"int prc = compose_settled_plate(logo_brand_base, offx, offy);   /* P3-BRAND: knob-selected block */"`; printf :1764-1766 `"  R-d2 plate: tex_base 8 (sega_logo_e01..e08 @ seq_tiles rects)"` → `"  R-d2 plate: tex_base %d (%s @ seq_tiles rects)"` args `logo_brand_base, brand_slices` (sega prints identically). CHECK :1769 text untouched. `GX_FRAMES_SETTLED` remains the plate trigger; brand only selects the block. No new CHECKs: driver total stays 42, all printed numerics in sega mode identical.

## 3 — preview.sh hunks (`host/gx/preview/preview.sh`)

- After subject case (:54-55): `BRAND=${GX_LOGO_BRAND:-sega}` + `case "$BRAND" in sega|st|adx) ;; *) echo "preview: GX_LOGO_BRAND must be sega|st|adx (got $BRAND)" >&2; exit 2;; esac` (fail-fast, exit-2 usage grammar :40).
- Beside the SETTLED inheritance log (:153-155): one new line, ONLY when the var is set: `log "GX_LOGO_BRAND=$GX_LOGO_BRAND in caller env — rides to driver by inheritance: settled plate + L9 composite draw that family (tex_base sega 8/st 16/adx 0); SEGA-calibrated legs print loud SKIP (R-d2 helper already tex_base-arg'd)"`. Unset env → zero new stdout lines.
- Usage comment :19-30: append `GX_LOGO_BRAND` to the frames-genuine/SETTLED description.
- OUTDIR (per-brand dump paths): driver dump-hook `/tmp/logo_dump.ppm` (:217/1774) STAYS fixed (preview couples to it); brand separation = OUTDIR by recipe: `OUTDIR=/tmp/preview-settled-st-<stamp>` / `-adx-` / default sega. Artifact name per run: `logo_dump-iter<i>-<stamp>.png`.

## 4 — Leg disposition (frames+exit, non-sega modes)

| leg | disposition | why |
|---|---|---|
| L9-C1, C2 | KEEP (base-param) | table + decode/compose ±0 machinery — brand-invariant laws |
| L9-G1 | KEEP | GPU-canvas readback ±0 vs own CPU reference — instrument, no SEGA numerics |
| L9-H1, F1 | KEEP | tick ledger 32+61+32 + fade math — era chain law, brand-agnostic (fade is black overlay) |
| L9-K1 | KEEP (canary-param) | cross-family discriminator; base moves with brand (§2 H6) |
| L9-S1, S2(×2), S3 | **loud SKIP** | footage/ref-anchored numerics: seam 0.390±0.15 grid band, ink-band rows 177-275 + pitch-13 gloss census, comb delta ≤140 — all SEGA-wordmark-calibrated |
| L9-U1, U2, U3 | **loud SKIP** | owner-SEGA-boot-footage tallies (white ≥90%, R-dom ≤16, B-dom ≥150) + canaries asserting rejection of those same caps |

Meter effect: default sega — every meter UNMOVED (fixture 13/13, logo-genuine 13/13, frames 24/24, frames+exit 37/37, settled pair 25/25, run.sh). Non-sega frames+exit: 37/37 with 7 SKIPPED lines; settled-only: 25/25 (EXIT legs absent anyway).

## 5 — ST/ADX expected ink-region values (mirror-derived; SEGA leg cross-verified byte-exact this turn)

Computed from RAW supply bytes (path class only) by a stdlib python mirror of the landed law (`gxh_cmpr_expand_ti8x8`/`gxh_cmpr_block_rgba8` clut.h:188-234 + `gxh_rgb565_rgba8`, BE endpoints, MSB-first row bits t_decodfix, row-major TL,TR,BL,BR) composed at `seq_tiles` rects — no repo binary run, no build. Non-circularity per render-QA law: mirror cross-checked against landed receipts on SEGA before its ST/ADX outputs count — raster fnv **0x40CAE59E0D47FF9C** byte-exact = pinned L9-C2 receipt (R-d4 zero-pin family), band census 6 clusters/4 pitch/wmax 0.545 + starts {177,183,210,223,237,263} = R-d4 receipt prints, white 94.33%/rdom 0 = L9-U1 reference class. Supply re-hashed same-turn: archive fnv+size, all 24 chunk fnvs vs sidecar — MATCH.

| metric (640×480 plate raster) | sega (landed receipts) | **st (expected)** | **adx (expected)** |
|---|---|---|---|
| L9-C2 raster fnv1a64 | 0x40CAE59E0D47FF9C ✓ reproduced | 0xD3018C25BA766BD6 | 0x00AA24B290CB3926 |
| white field (visible 307200) | 94.33% | 96.26% | 84.79% |
| strict-black px | 62 | 30 | 29928 |
| R-dominant / B-dominant | 0 / 15003 | 0 / 10580 | 0 / 0 |
| band census 177-275 × [188,451] (clusters/pitch/wmax) | 6 / 4 / 0.545 | 4 / 0 / 1.000 | 1 / 0 / 1.000 |
| ink bbox (rows; cols) | 177-275; 188-448 | 182-275; 193-456 | 47-423; 88-552 |
| x=255/256 ink-state changes | 7 | 0 | 73 |
| ink px at x≥512 | 0 | 0 | 1571 |

These are **seat-capture confirmation expectations + first-owner-eyeball reference numbers, NOT gate values** — no ST/ADX era-footage witness exists; ST pitch-0/ADX bdom-0/pad-ink show the SEGA-anchored legs would fail by construction on these families (independent proof the loud-SKIP disposition is correct, not convenient). ADX carries its own art into the right column (gc_adx05/06 are content, not blank pads — L8-D1 dedupe: only gc_adx07/08 join the shared-blank groups); era-draw §4's "x=512 zero-ink" is SEGA/ST-only. First seat capture per brand: L9-C2 printf fnv must equal the table value — mismatch = law collision STOP (never retype from decode).

## 6 — Zero-pin-move promise + build event

Sega default touches NOTHING observable: all needles are substitutions whose sega-side output strings are identical; no CHECK added/removed anywhere in sega paths (42 stays 42). Expected pinned artifacts byte-exact after typing (run.sh + meters +): composite family sha `c5dbc75d…bbdf2fb`/18011 B, capture `d5ede9bb…`/29799 B, canvas `0da56e92…`/12082 B, fnvs L9-C2 0x40CAE59E…, G1 pair 0xFC6DDD85…, H1 0x0D55D692…, F1 0x652A191B…/0x1228EAD3…, L8-P3 0x9361A125…/0x519212BF…, supply sinbd 0x580CC3F5…/hyouji_a 0x7818A36A…. Any move = collision STOP, never re-pin blind. **1 build event target** (driver recompile + full meter pass; preview.sh is shell — same event for atomicity, itself zero-build), cap 2.

## 7 — Owner recipe (zero-build once landed; seat lane must NOT run these — owner/eyeball loop)

`OUTDIR=/tmp/preview-settled-<brand>-<stamp> GX_FRAMES_SETTLED=1 GX_LOGO_BRAND=<st|adx> sh host/gx/preview/preview.sh frames-genuine 1` (nearest control = settled-trio recipe, fleet law; LINEAR/deflicker legs ride `GX_DL_FILTER=linear`/`GX_DL_DEFLICKER=1`, acceptance regime stays nearest per 3c086e8 owner verdict). Show owner the dump PNGs side-by-side; owner's word decides, no gate is added from these captures without owner-derived numbers.

## 8 — Stop conditions

1. Any needle count != 1 at typing time → re-anchor from this doc's quotes at current HEAD; anchor gone/ambiguous = STOP, never edit blind.
2. Any sega-mode meter or §6 pin moves → collision STOP (zero-pin-move promise); disclose, revert, no re-pin.
3. v5 re-pin lands before typing → era cites in §1 table are [post-v5] rows: re-open `TLogo/TAd*logo/TitleBackground` cites object-level at the new tip; host cites unaffected by v5 (no hunks touch `gx_logo_driver.cpp`/`preview.sh` in p3-repin-426-2 §3 typed set).
4. Seat capture raster fnv ≠ §5 expected (st/adx) → STOP, sheet retype or oracle ruling; NEVER retype from our decode.
5. First ST/ADX capture shows R-dominant ink → decode-law escalation (RGB5A3/CMPR witness class), hold knob landing, owner ask.
6. Preview fail-closed grammar regression (exit 2/3/5 paths) → STOP before eyeball loop.

## Deviations introduced

None — zero builds, zero launches, one doc (own-path add). Mirror in scratch (machine-local, not committed); supply read raw-bytes only; disc paths never printed; local_assets path class + hashes only. Claims==stat: docs/p3-brand-knob-1.md

## ADDENDUM (same file, same-turn re-verify at commit HEAD 8ae4ad3 — v5 landed mid-lane)

Wave moved mid-task: `38e8b9e`/`9153ebc` (v5 steps 1+2) landed BEFORE this doc's commit, so the footer's `@6b38b53837` reflects the READ-time pin (cites re-read there), while the gitlink is now **detached @8369a016f** — untouched by this lane (this lane made zero submodule writes). Stop-3 discharged pre-seat: all §1 [post-v5] era cites re-opened object-level at 8369a016f this turn — brand selectors UNMOVED `TAdSEGAlogo.cpp:67` (…, 8, …) / `TAdSoniclogo.cpp:30` (…, 16, …) / `TAdADXlogo.cpp:33` (…, 0, …), `TitleBackground.cpp` tile table present (7 sites) — spec types with NO era re-anchor work. All host cites re-verified byte-exact at 8ae4ad3 (v5's driver hunks landed at :46/:95 only, net-zero line count): :663/:989-990/:1176/:1187/:1220/:1312/:1422/:1696/:1711/:1756/:1762 all hold, CHECK total 42 holds, preview.sh :54-55/:153-155 hold.
