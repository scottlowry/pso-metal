# P3-RD4-PRESHEET-1 — R-d4 gate-rewrite sheet, pre-authored zero-build (seat types verbatim)

Authored at pso-metal HEAD `8b9f29e443d4208a9efb581cbbaa741176b309bf`, submodule
detached `6b38b538372ce6d9bba71d318709940398ae89d3` (untouched; era reads object-level).
Scope: drawgap §4 step **R-d4** (gate rewrite of the L9-S2 region toward §3 band-character
targets) under the §7 owner verdict (acceptance regime = NEAREST; deflicker rejected as
look). ZERO-BUILD: this doc commits; the typed code lands in the seat's build event(s).

RE-ANCHOR RULE: every old-side below was byte-verified exactly-once at this HEAD
same-turn. The live re-pin lane (v4, docs/p3-repin-426-1.md) edits driver-adjacent
generated lines concurrently, so at typing time run the uniqueness check
(`grep -c` == 1 on each old-side first line) BEFORE patching; if the re-pin hunks landed
first and shifted text, re-anchor from the docs at the new tip (stop condition S-5),
never edit gates blind.

## 0 — What R-d4 changes and why (one paragraph of doctrine)

drawgap §3 retires every gate reading that treats the 13-px gloss as rejectable:
old leg A (osc ≤ 2 pale rows/cycle) pinned the era content as a bug; old leg B
(inline ≥ 0.40) is superseded by §3 G1 presence+pitch. Old leg C (solidity, judged by
REFERENCE) never conflicted with the new premise and its machinery carries verbatim.
§8 (post-decode-fix measurements) is the numeric authority; §3 owner-ref scan is the
threshold authority; nothing here invents a number from our own decode.

**G3 regime decision (owner of this sheet decides, per §7 delegation):** G3 ramp
softness ≥ 0.90 STAYS a LINEAR-regime **capability leg**, measured under
`GX_DL_FILTER=linear` on the settled pair render, **decoupled from acceptance** — NOT a
driver CHECK. Rationale: §3's own row states nearest-1:1 emits ~0 by construction, and
§7 fixed acceptance = nearest; a CHECK on the accepted plate would either fail the
owner's look (inverted gate) or measure §8's disclosed "blend-count trivially 1.000"
artifact (decoration). Capability receipt: §8 G3 = **1.000** on the fixed LINEAR render
(strongest-cluster ±2 window), expected ≥ 0.90 (ref 0.9305, §0). The corrected
canary form (±0.5-texel window per §8 G3) stays OPEN with Q2 (fractional-offset
calibration) — report-only, no threshold touched, no CHECK.
Execution grammar (no new code): pair-run per drawgap §2.6 — same binary,
`GX_FRAMES_SETTLED=1` settled present, once with `GX_DL_FILTER=nearest` once `linear`;
measure G2-full/G3 on the linear plate with the §0 stdlib census (report table in the
R-d4 landing receipt).

**G2 disposition (same split logic):** driver-side acceptance legs = core-white witness
(wmax ≥ 0.50, measured 0.55 datum §6/§7 UNMOVED) + solidity C (≥ 0.90, measured 1.00);
full G2 (flank-pale ≥ core−0.35, shoulder white ≤ 0.50×core) = LINEAR capability
report-only. §8 measured cores 4/4 (1.00/0.68/0.56/0.60 vs med 0.203+0.30=0.503),
cap 0.00/0.29/0.33 pass, cluster@264 0.95 MISS, flank miss on the two single-texel-row
bands (0.24 vs ≥0.33) — decode-invariant placeholder-offset artifacts (§8 reserved them
to R-d4; §8 touched NO threshold — this sheet keeps them untouched, on the capability
side, exactly as §8 measured).

## 1 — Change ledger (exact file + needle list; host-side only)

All in `host/gx/dl/gx_logo_driver.cpp`. Four hunks; three required, one optional-comment.

| # | old-side needle (first line, exact) | replace span | hunk |
|---|---|---|---|
| H1 | `#define L9S2_OSC_MAX 2` | that line through `#define L9S2_WCORE 0.50` comment close `144/264 = 0.545, doc/p2-seq8fix-1.md) */` (note: `doc/` singular in that one line at HEAD) | macro re-pin |
| H2 | `/* ONE pass over the frame -> all three owner-anchored legs + canary inputs.` | that comment + whole `l9_smooth_stats` body through its closing `}` before `/* Rebuild the L9-C1 entry mosaic` | helper replacement |
| H3 | `            /* L9-S2 OWNER-REFERENCE-ANCHORED SMOOTHNESS GATE + planted-stripe` | whole block through `                    wmax, L9S2_WCORE); }` (the CHECK-args line closing the white witness) | gate + canaries |
| H4 (optional) | `             *      x=256 at 45 rows with zero terminations AT the boundary` | that + next line | comment re-anchor |

NOT touched (explicit): L9-S1 block (seam gate + dupr canvas-dup canary — §3 G5/canary
row says the canvas-dup leg keeps this grammar verbatim), L9-S3 capture model (G4 rides
it), L9-U1/U2/U3 (G6 caps unchanged per §3 row "unchanged"), `compose_settled_plate`
(R-d2), `gx_dl_metal.m`, preview.sh, any PNG dump path, any present call. CHECK count in
the L9-S2 region stays exactly 2 (suite meters must not move — §6).

## 2 — H1: macros (full replacement)

Old side (delete `L9S2_OSC_MAX`, `L9S2_INLINE_MIN`; add census macros; keep the rest):

```c
#define L9S2_FLAG 0.50    /* P3-RD4 §3 G1: owner census flag (drawgap §0, >=0.5 pale) */
#define L9S2_CLUS_MIN 3   /* §3 G1: >=3 flagged clusters inside ink band rows 177-275 */
#define L9S2_PITCH_MIN 3  /* §3 G1: >=3 cluster-start gaps within +-1 of a 13-texel
                           * multiple (ref spacing itself shows multi-band skips:
                           * drawgap §0 gaps 35/35/106/34 px = 13.2/13.2/40/12.8
                           * texels at 2.62-2.69 px/texel — not a new threshold) */
#define L9S2_YMIN 177     /* §3 G1 / era-draw §4 ink-band lower bound */
#define L9S2_SOLID_MIN 0.90
#define L9S2_WCORE 0.50   /* white-core row = pure-white frac >= 0.50 (native-res
                           * re-derivation of doc 0.55@2.77x: era-true max is
                           * 144/264 = 0.545, docs/p2-seq8fix-1.md; post-fix
                           * witness 0.55 UNMOVED, docs/p2-seq9-datum-1.md §6/§7) */
```

Keep verbatim (unchanged): `L9S2_X0 188`, `L9S2_X1 451`, `L9S2_Y0 199`, `L9S2_Y1 275`,
`l9_comb_row`, `l9_white_px`, `l9_min200_px`, `l9_blue_px`, `l9_row_frac`.
The SEQ8FIX instrument comment (:483-492 block above the macros) gets ONE appended
sentence inside H1's context — replace its last line
` * pale_px()/comb-row census helpers of SEQ7 deleted with the pin. */`
with
` * pale_px()/comb-row census helpers of SEQ7 deleted with the pin.
 * P3-RD4: legs re-derived to drawgap §3 G1/G2 acceptance form; osc/inline retired —
 * era gloss is content (docs/p3-seq9-drawgap-1.md §3 retirement, §7 owner verdict). */`

## 3 — H2: helper replacement (full code)

Old side: lines from `/* ONE pass over the frame -> all three owner-anchored legs`
through `l9_smooth_stats`'s closing `}` (body as at HEAD). New side:

```c
/* P3-RD4 band census over the native settled-plate raster (the L9-C2 CPU
 * composite == the nearest settled plate content by construction: R-d2 draws
 * the SAME gxh_cmpr_expand_ti8x8 expansions at 1:1, L9-C2 ±0 leg proves the
 * raster equals them — drawgap §0 "the port's nearest 1:1 draw emits the same
 * 13-texel pitch"). ONE pass: G1 presence+pitch clusters, SEQ8FIX solidity
 * (REFERENCE-judged, unchanged math), white-core witness. Canary inputs ride
 * the same function. */
static int l9s2_flagged(const unsigned *art, long y) {
    return l9_row_frac(art, y, l9_min200_px) >= L9S2_FLAG;
}
static void l9_band_stats(const unsigned *art, const unsigned *ref,
                          long *nclus, long *npitch, double *solid_min,
                          double *white_max) {
    long starts[480], n = 0;
    *nclus = 0; *npitch = 0; *solid_min = 1.0; *white_max = 0.0;
    for (long y = L9S2_YMIN; y <= L9S2_Y1; y++)
        if (l9s2_flagged(art, y) && (y == L9S2_YMIN || !l9s2_flagged(art, y - 1)))
            starts[n++] = y;
    *nclus = n;
    for (long i = 1; i < n; i++) {
        long g = starts[i] - starts[i - 1], m = (g + 6) / 13;   /* nearest k >= 1 */
        if (m >= 1 && g >= 13 * m - 1 && g <= 13 * m + 1) (*npitch)++;
    }
    for (long y = L9S2_Y0; y <= L9S2_Y1; y++) {
        double wf = l9_row_frac(art, y, l9_white_px);
        if (wf > *white_max) *white_max = wf;
        long nb = 0, sb = 0;
        for (long x = L9S2_X0; x <= L9S2_X1; x++)
            if (l9_blue_px(ref[y * 640 + x])) { nb++;
                if (l9_blue_px(art[y * 640 + x])) sb++; }
        if (nb && (double)sb / (double)nb < *solid_min) *solid_min = (double)sb / (double)nb;
    }
}
```

## 4 — H3: gate block + re-pinned canaries (full replacement)

Old side: `/* L9-S2 OWNER-REFERENCE-ANCHORED SMOOTHNESS GATE + planted-stripe` block
through `wmax, L9S2_WCORE); }`. The ref_s2/art_s2 build loops carry UNCHANGED inside.
New side:

```c
            /* L9-S2 P3-RD4 OWNER-REFERENCE-ANCHORED BAND-CHARACTER GATE +
             * re-pinned canaries (drawgap §3 G1/G2 acceptance legs, §7 verdict;
             * sheet docs/p3-rd4-presheet-1.md). Legs, thresholds from the owner
             * image scan (drawgap §0) + datum §8 post-fix re-measure, NEVER
             * from our decode:
             *   G1 presence+pitch: >=3 flagged clusters (pale-frac >= 0.50)
             *     inside ink-band rows 177-275, >=3 start gaps within +-1 of a
             *     13-texel multiple (expected 6 clusters / 3 gaps {13,14,26},
             *     datum §8 G1 row, nearest 1:1);
             *   C inter-band solidity (SEQ8FIX machinery, unchanged math):
             *     >= 0.90 of reference-blue columns render blue-class, judged
             *     by REFERENCE (expected 1.00, datum §6/§7 UNMOVED);
             *   G2 witness: best pure-white-core frac >= 0.50 (expected 0.55).
             * G2-full (flank pale, shoulder/core white cap 0.50) and G3 ramp
             * (>=0.90) are LINEAR-regime CAPABILITY legs on the §2.6 pair-run
             * — report-only, decoupled from acceptance (fails by construction
             * on the owner-accepted nearest plate; §7). They measure the SAME
             * settled content: nearest 1:1 has no AA shoulders by construction
             * (drawgap §0), so a CHECK here would be an inverted gate.
             * Canary re-pin (§3 retirement: "plant gloss" is NO LONGER the
             * corruption model — forced-pale on clean rows simulated the very
             * era content now accepted). Two forked children (F7f grammar),
             * two trip codes:
             *   STRIP (exit 9): gloss rows of the comb law forced to the
             *     reference blue class (8,28,123) = draw-side band-DROP
             *     (absence) — must trip G1 (pitch clause: survivors {177-181}
             *     {183-198} {264} leave gaps 6/81, 0 pitch-consistent) and
             *     must NOT misbite C (blue-on-blue; discrimination proof);
             *   SMEAR (exit 8): cycle-k=1 inter-band rows (217-222, 225-229,
             *     11 rows) forced (246,255,255) = off-pitch bleed, the legacy
             *     smear class — must trip C (expected trip_g1 collateral too:
             *     merged run 217-229 breaks the gap set). Neither model
             *     plants gloss ONTO clean inter-band rows as a failure — the
             *     strip model REMOVES era content, the smear model bleeds
             *     OFF-pitch (both corrupt away from the accepted era truth). */
            { static unsigned ref_s2[640 * 480], art_s2[640 * 480];
              memset(ref_s2, 0, sizeof ref_s2);
              int s2_dim = frgb != 0;
              for (int i = 0; s2_dim && i < 8; i++) {
                  int k = 8 + seq_tiles[i][4];
                  gxh_cmpr_expand_ti8x8(l8_px[k], frgb, (unsigned)seq_tiles[i][2], (unsigned)seq_tiles[i][3]);
                  for (int ty = 0; ty < seq_tiles[i][3]; ty++) {
                      int sy = seq_tiles[i][1] + ty; if (sy >= 480) continue;
                      for (int tx = 0; tx < seq_tiles[i][2]; tx++) {
                          int sx = seq_tiles[i][0] + tx; if (sx >= 640) continue;
                          const unsigned char *p = frgb + ((size_t)ty * seq_tiles[i][2] + tx) * 4;
                          ref_s2[sy * 640 + sx] = ((unsigned)p[0] << 24) | ((unsigned)p[1] << 16)
                                                | ((unsigned)p[2] << 8) | p[3];
                      }
                  }
              }
              for (long kk = 0; kk < 640L * 480L; kk++)
                  art_s2[kk] = ((unsigned)s1_rgb[kk * 3] << 24) | ((unsigned)s1_rgb[kk * 3 + 1] << 16)
                             | ((unsigned)s1_rgb[kk * 3 + 2] << 8) | 0xFFu;
              long nc = 0, np = 0; double smin = 0.0, wmax = 0.0;
              l9_band_stats(art_s2, ref_s2, &nc, &np, &smin, &wmax);
              /* GATE-CAN-FAIL (F7f fork grammar, hg3_trial_test.cpp:462-470). */
              fflush(stdout);
              pid_t kid1 = fork();
              if (kid1 == 0) {
                  static unsigned sup[640 * 480];
                  memcpy(sup, art_s2, sizeof sup);
                  long forced = 0;
                  for (long y = L9S2_Y0; y <= L9S2_Y1; y++)
                      if (l9_comb_row(y)) {
                          for (long x = L9S2_X0; x <= L9S2_X1; x++) sup[y * 640 + x] = 0x081C7Bffu;
                          forced++;
                      }
                  long cn = 0, cp = 0; double csm = 0.0, cwm = 0.0;
                  l9_band_stats(sup, ref_s2, &cn, &cp, &csm, &cwm);
                  int trip_g1 = cn < L9S2_CLUS_MIN || cp < L9S2_PITCH_MIN;
                  printf("  L9-S2 planted-strip canary (fork, %ld comb rows blued): clusters=%ld pitch=%ld (G1 %s) solidity=%.2f (C %s)\n",
                         forced, cn, cp, trip_g1 ? "TRIPS" : "holds", csm,
                         csm < L9S2_SOLID_MIN ? "TRIPS" : "holds");
                  _exit((trip_g1 && csm >= L9S2_SOLID_MIN && forced >= 10) ? 9 : 0);
              }
              pid_t kid2 = fork();
              if (kid2 == 0) {
                  static unsigned sup[640 * 480];
                  memcpy(sup, art_s2, sizeof sup);
                  long forced = 0;
                  for (long y = 217; y <= 229; y++)
                      if (!l9_comb_row(y)) {
                          for (long x = L9S2_X0; x <= L9S2_X1; x++) sup[y * 640 + x] = 0xF6FFFFffu;
                          forced++;
                      }
                  long cn = 0, cp = 0; double csm = 0.0, cwm = 0.0;
                  l9_band_stats(sup, ref_s2, &cn, &cp, &csm, &cwm);
                  int trip_c = csm < L9S2_SOLID_MIN;
                  printf("  L9-S2 planted-smear canary (fork, %ld inter-band rows (246,255,255)): solidity=%.2f (C %s) clusters=%ld pitch=%ld (G1 %s)\n",
                         forced, csm, trip_c ? "TRIPS" : "holds", cn, cp,
                         (cn < L9S2_CLUS_MIN || cp < L9S2_PITCH_MIN) ? "collateral TRIPS" : "holds");
                  _exit((trip_c && forced >= 10) ? 8 : 0);
              }
              int st1 = 0, st2 = 0;
              if (kid1 > 0) waitpid(kid1, &st1, 0);
              if (kid2 > 0) waitpid(kid2, &st2, 0);
              printf("  L9-S2 owner-anchored band character: clusters=%ld/%ld pitch_gaps=%ld/%ld | solidity_min=%.2f/%.2f | pure-white-core_max=%.2f\n",
                     nc, L9S2_CLUS_MIN, np, L9S2_PITCH_MIN, smin, L9S2_SOLID_MIN, wmax);
              CHECK(s2_dim && nc >= L9S2_CLUS_MIN && np >= L9S2_PITCH_MIN &&
                    smin >= L9S2_SOLID_MIN && WIFEXITED(st1) && WEXITSTATUS(st1) == 9 &&
                    WIFEXITED(st2) && WEXITSTATUS(st2) == 8,
                    "L9-S2 owner-reference-anchored band-character gate (P3-RD4 re-derivation, docs/p3-seq9-drawgap-1.md §3 + §7): era-true 13-texel gloss PRESENT — %ld clusters >= %ld flagged (pale>=0.50 census, drawgap §0) inside ink band 177-275 AND %ld pitch-13±1 (multiple-tolerant, §0 ref spacing) start gaps >= %ld AND inter-band solidity %.2f >= %.2f of reference-blue columns; planted-strip canary (content REMOVAL, exit 9) TRIPS G1 without misbiting C, planted-smear canary (off-pitch bleed, exit 8) TRIPS C — gloss-planting retired as corruption model per §3; G2-full/G3 ride the LINEAR pair-run capability report (docs/p3-rd4-presheet-1.md §0)",
                    nc, L9S2_CLUS_MIN, np, L9S2_PITCH_MIN, smin, L9S2_SOLID_MIN);
              CHECK(wmax >= L9S2_WCORE,
                    "L9-S2 white-core witness (G2 core, nearest form): best pure-white-core row frac %.2f >= %.2f (doc §3 LEG B 0.55 measures the ref at 2.77x scale — era-true NATIVE max is 144/264 = 0.545 on baked bar rows 210/211, lower bands are (222,222,255)/(246,255,255) blend artwork per docs/p2-seq8-1.md §1 census; re-derivation docs/p2-seq8fix-1.md; post-fix 0.55 UNMOVED docs/p2-seq9-datum-1.md §6)",
                    wmax, L9S2_WCORE); }
```

H4 (optional, comment-only): old side line pair
```
             *      x=256 at 45 rows with zero terminations AT the boundary
             *      (all |dL|>8 rows carry ink on both sides or pure field).
```
new side:
```
             *      x=256 at 45 rows (PRE-FIX; post-t_decodfix 66 crossing-ink
             *      rows on the non->=240 class and |dL|>8 rows 73->12 —
             *      disclosed re-anchor, docs/p2-seq9-datum-1.md §8 G5) with
             *      zero terminations AT the boundary (terminations = 0 post-
             *      fix, §8).
```

## 5 — Per-cell expected values (thresholds traceable §3 / §8; build-time expectations)

| cell | threshold (source) | expected at build (post-fix measurement, source) |
|---|---|---|
| G1 clusters | ≥ 3 (drawgap §3 G1; flag ≥ 0.50 §0) | **6** — {177-181,183-198,210-211,223-224,237,263-264} (datum §8 G1, nearest 1:1; §3 G1 PASS) |
| G1 pitch gaps | ≥ 3 start gaps in 13k±1 (drawgap §3 G1; multiples reading §0 ref gaps 13.2/13.2/40/12.8 texels) | **3** — {13,14,26} (datum §8) |
| C solidity | ≥ 0.90 ref-blue (SEQ8FIX, unchanged) | **1.00** (datum §6 UNMOVED; §7) |
| G2 witness wmax | ≥ 0.50 | **0.545** native doc / **0.55** measured (p2-seq8fix / datum §6-§7) |
| G4 (L9-S3, untouched) | delta ≤ 140 AND zero-frac == 0.000 exactly | **100.4 / 0.000 EXACTLY** (datum §8 G4 = §7) |
| G5 (L9-S1/L9-C1, untouched) | zf ≤ 0.10; gf ∈ [0.24,0.54]; terminations 0; ink@x512 = 0; 480-clip | **0.046 / 0.398** (datum §7 pin receipts); terminations **0**, |dL|>8 rows **12**, ink@x512 **0**, edge sum **21** (datum §8 G5); canvas-dup canary REJECTED **0.599/0.794**-class (SEQ6 pre-build port; trip condition `(czf>0.30||cgf>0.60)` unchanged) |
| G6 (L9-U1, untouched) | white ≥ 0.90 both sides, Δ ≤ 3 pts; R-dom ≤ 16; B-dom ≥ 150 | ref **94.33% / 0 / 15003**, canvas-pair **0.9433 / 0 / 14747** (datum §8 G6; §7 U1 UNMOVED) |
| G3 (capability, pair-run) | ≥ 0.90, LINEAR only | **1.000** fixed LINEAR render (datum §8 G3); nearest NOT CHECKED (report N/A-acceptance) |
| G2-full (capability, pair-run) | core ≥ med+0.30; flank ≥ core−0.35; cap ≤ 0.50 | cores **4/4** (1.00/0.68/0.56/0.60 vs med 0.203); flank misses ×2 (0.24 vs 0.33); cap **0.00/0.29/0.33 pass, 0.95 miss @264** — LINEAR @2.62× (datum §8 G2; report, disclosed, no threshold touched) |
| canary strip | exit **9** (G1 trips, C holds, forced = 10) | 10 comb rows in 199-275: {210,211,223,224,236,237,249,250,262,263} |
| canary smear | exit **8** (C trips, forced = 11) | rows 217-222,225-229 (11) |
| suite meters | unchanged | logo 25/25, frames 24/24, frames+exit 37/37 (HEAD receipts, commits f2e470d/8b9f29e — CHECK count stays 2 in this region) |

Span caveat: §8's G1 cluster list came from a scan over blue-bbox x[188,445]; this gate
measures x[188,451] (L9S2_X0..X1, unchanged from SEQ8FIX whose solidity/white values
§6 lists ARE at this span). If the build trips G1 on cluster count while §8's scan says
pass, the span delta is the FIRST suspect — re-scan CPU-side (python census widened to
x=451, no build) before burning the fix event (stop S-3).

## 6 — Pins / receipts: what moves, what stays

Expected: **ZERO pin moves.** H1-H3 change measurement code only; no raster, no present
sequence, no PNG dump path touched. Therefore unchanged (re-verify same-turn at seat):
- composite sha256 `c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb` / 18011 B
  (datum §7 MOVED-family current pin) — also the re-pin lane's step-5 gate
  (p3-repin-426-1 §6 step 5 asserts byte-equal c5dbc75d, STOP otherwise): R-d4 MUST keep
  it byte-equal or the two lanes collide on a gate — that's stop S-2, not a re-pin.
- capture `d5ede9bbaf5342d19979c9f83d805bff24317dd7e2f70dc959bc3e9916a043f4` / 29799 B;
  canvas `0da56e92f701cb3352a3d6736b43651512af0632f31ead06a8d1e766a6f3ff1d` / 12082 B.
- L9-C2 screen fnv `0x40CAE59E0D47FF9C`; L9-G1 pair `0xFC6DDD859FC8C462`; L9-H1
  `0x0D55D6924D0E3F74`; L9-F1 `0x652A191B8E00D2A7` / `0x1228EAD37DDA2325`; L8-P3 pair
  `0x9361A12592C3EAFF` / `0x519212BF0EC01446`; supply goldens sinbd
  `580CC3F5451A3EDC`, hyouji_a `7818A36ACF96C1EB`.
- Counts: suite meters, `EXIT=0` echo count 14 (repin §6 step 5), run.sh rc=0.
Moves (intentional, unhashed): printed metric lines in the L9-S2 region (osc/inline
strings replaced by clusters/pitch strings — no hash, no must_contain, no run.sh grep
on them; seat must `grep -rn "osc_max" host/gx` before commit to confirm no harness
parses the retired strings — verified clean at authoring HEAD, re-check at typing).

## 7 — Build events + stop conditions

Estimate: **1 event** (all expectations measured on this exact raster basis by
t_decodfix; no new present, no dump change), cap 2 per drawgap §4 (the second event
reserved for a fix iteration; re-pin lane's gates are its own events — do not co-mingle).

- S-1: any old-side needle absent or count≠1 → HOLD, re-anchor from docs at new tip;
  never edit gates blind (repin v4 stop #17 grammar).
- S-2: first-window composite sha ≠ c5dbc75d… after typing → STOP: means the legs
  changed raster/present state (impossible per §6 design) or collide with the re-pin
  lane's step-5 gate — resolve lane ordering with integrator, do NOT re-pin the sha.
- S-3: G1 trips on a clean fixed-decode plate → CPU-side span/pitch delta suspect FIRST
  (§5 caveat); no threshold may be moved from our decode — owner-image/§8-derived ONLY
  (drawgap §3 header).
- S-4: canary children return 0 (not 9/8) → gate is decoration → STOP, redatum, do not
  relax legs.
- S-5: re-pin lane landed driver hunks invalidating a needle → re-anchor from docs at
  new tip (p3-repin-426-1 §2i/§9.2: their driver touches are generated-comment line
  cites at register_texture_logo_e :240,1059 / free_held_object :1069 /
  load_sonic_logo_texture :238 / free_sonic_logo_texture :235 — disjoint from H1-H4;
  verify disjointness at typing, not from this doc's line numbers).
- S-6: any suite count moves → CHECK-count violation (§6), revert and re-type.

## 8 — Era-pin dependency (new tip vs either pin)

- Gate legs H1-H4: **host-side, work at EITHER pin** (6b38b53837 or e8a9f67dd /
  758a381f0). They read no era-generated line the re-pin batch touches; ref_s2 is a
  runtime CPU re-expansion (decode-side, era-file-independent).
- Era cites INSIDE the doc (TitleBackground.cpp:43-52 tiles, TLogo.cpp:69 clear,
  ink-band rows 177-275, `l9_comb_row` phase 210) ride recipe docs' moves: re-pin v4
  §3/§8 annex confirms TLogo roster :40 / run_frame :94 / exit :117 and
  TitleBackground tile law UNCHANGED through 758a381f0 → cites valid at both pins.
- Re-pin lane's driver-line-number cites (§2i: :240/:238/:235/:1059/:1069 at HEAD
  7f192f7) are STALE at this HEAD (8b9f29e) — its own doc says re-anchor at seat time;
  this sheet does not retype them (not its file-region).
- must_contain / generator rows: none added here; any that exist ride the recipe.

## Deviations introduced

None — zero builds, zero launches, one doc (own-path add). Submodule untouched
@6b38b53837; disc paths never printed; local_assets path-class names only; no
threshold invented (every number pasted from drawgap §0/§3 or datum §6/§7/§8); G2-full
and G3 moved to capability-report status per §7's delegated decision, no stored
threshold touched; all old-side needles byte-verified same-turn at HEAD 8b9f29e.
