# P3-L7P4-REFIX-1 — RC-L7P4-1 pre-typed: flat-canary band re-derivation from owner anchors — INSTRUMENT HOLDS, 0.4821 IS A PROXY ARTIFACT (zero-build, 2026-11-30)

Rung `RC-L7P4-1` (`docs/p3-rc-retype-1.md` §8.4): "L7-P4 flat-decode canary LOSES teeth
under V-bitrep (0.4821 < 0.500 floor)". This doc discharges the rung: full anatomy,
options with numbers, typed diff (chosen + pre-typed fallback), canary proof.
**Headline: the witness number 0.4821 is NOT the instrument. The gate metric normalizes
by a row-shuffled baseline; a3-impact §2's proxy dropped the denominator. Re-measured
with the real C metric on the real fixture bytes, the V-bitrep canary lands 0.6851 —
teeth intact (+37.0% floor margin). Band re-derived from the owner-verified tile pair:
0.500 stays.**

## 0. Intake

- HEAD `af7e609` verified same-turn at write; wave moved mid-lane `04264d6 → c7a16ba →
  a168ad4 → 63c9ca6 → af7e609` (v8-band, morning-pack ×2, v7) — disclosed per t9a
  grammar. `git diff 04264d6..HEAD` on `host/gx/dl/gx_logo_driver.cpp` = EMPTY (md5
  `c91647d2a435c2e7e5f7f9d2dcfefd07` both ends) ⇒ every line cite below holds at both.
  v7 consumed as landed authority; touches `host/bringup/**` only — zero overlap with
  the L7-P4 region. R-d4/v7 did NOT touch :915-983; nothing here confuses L7-P4 with
  the L9 census.
- `docs/p3-footage-reverify-1.md` ABSENT at intake ⇒ [post-reverify] re-anchor duty on
  §6 stop-6 (intake-fill per morning-pack §0).
- Submodule gitlink `external/pso-decomp` @`8369a016f` (`git ls-tree HEAD` same-turn);
  checkout untouched. Reads via `git show @HEAD` only; 13-file dirty v6 baseline
  untouched. Fixtures: `local_assets/sinbd.gvr` + `hyouji_a.gvp` payload @0x10
  (path-class only, bytes never committed, disc paths never printed).
- Read in full: rc-retype §8.4, a3-impact (L7-P4 rows §2/§3/§4), rgb5a3-witness §2/§3/§4,
  a3-fix §1/§2/§4/§7, bb-anchor §1-§4, p2-oracle §3/§5/§6/errata.
- Grounding of this doc's sim (all EXACT, this turn, stdlib python): bank fnv trio
  `5430FC251C0E5F40`/`40A37C89BD9DC619`/`C9EA0308B3E522F4` with 93/163, 187/69, 187/69
  opaque/alpha and distinct 245/245/244 (witness §4); L-space gate values TI 0.2763 /
  FLAT 0.7164 = p2-oracle §5 printed receipts to 4 dp (C↔python agreement precedent,
  p2-oracle §6).

## 1. Instrument anatomy (how L7-P4 computes coherence; cited @af7e609)

`host/gx/dl/gx_logo_driver.cpp`, era regime only (`#ifndef GX_LOGO_AV1`):

- **Comment/band block** :915-923 — "correct TI 8x4 decode of real art lands ~0.3,
  the planted WRONG-decode CANARY … must land >=0.5" (:918-919).
- **Canary build** :924-935 — `gxh_pal8_clut_expand_lut(g_host_tlut_banks[0].lut, fmt,
  g_logo_hdr->pixels, …)` at :927: the SAME fixture pixels + SAME loaded TLUT bank,
  expanded FLAT row-major (pre-fix behavior) — palette law enters the canary through
  `gxh_tlut_rgba8` fmt==2 → `gxh_rgb5a3_rgba8` (`gx_logo_clut.h:116/:125-130`).
- **Metric `coh()`** :936-973 — numerator `d_adj` = mean over H-adjacent (:940-944) +
  V-adjacent (:945-949) pairs of `|ΔR|+|ΔG|+|ΔB|` (α EXCLUDED, `rgb()` :936);
  denominator = same MAD over a per-row deterministic xorshift64 shuffle
  (seed `0x9E3779B97F4A7C15`, Fisher-Yates :955-962); returns `d_adj/(sadj/sn)` (:973).
- **Legs** :974-975 — `c_ti = coh(got)` (GPU READBACK), `c_flat = coh(canary_flat)`
  (CPU flat). **Print** :976 ("threshold 0.500; noise ~1.0"). **CHECK** :978
  `c_ti < 0.5 && c_flat >= 0.5`; fixture regime prints SKIPPED, keeps count (:982).
  Twin: `p2frmb_coherence` :334-361 (identical shape, file-scope, L8 legs).

**Why a3-impact recorded 0.4821.** Its §2 parenthetical defines the proxy: "mean adj
RGB-dist/255" — the shuffle denominator is ABSENT. Reproduced this turn: proxy =
numerator/255 exactly — L FLAT `157.7768/255 = 0.6187` and XC FLAT `122.9456/255 =
0.4821` (both = a3-impact, 4 dp); L TI `61.6095/255 = 0.2416`, XC TI `47.5888/255 =
0.1866` (both = a3-impact). Identity: **proxy = ratio × (own shuffled baseline)/255**
— check: `0.6851 × 179.4686/255 = 0.4821` ✓. V-bitrep swaps the 187 bit15=1 entries
from the RGBA444×17 family to RGB555-bitrep (near-black/gray-teal cluster, witness §4:
`0x6011` (197,0,139)→(0,17,17) etc.), compressing global color spread: baseline
220.24→179.47 (−18.5%), adjacent MAD 157.78→122.95 (−22.1%). The proxy — an absolute
scale — falls through 0.5; the RATIO — what the gate computes — moves 0.7164→0.6851
(−4.4%) because numerator and denominator shrink together. The floor 0.500 was NEVER
meant to bound an unnormalized MAD.

## 2. Options, with numbers

Gate metric (this turn's sim, CPU decode of real fixture bytes; TI leg = readback-
faithful per §0 grounding):

| law | TI | FLAT canary | teeth at 0.500? |
|---|---|---|---|
| L (landed, today's receipts) | 0.2763 | 0.7164 | yes: −44.7% / +43.3% |
| **XC = V-bitrep (pinned, a3-fix §1b)** | **0.2625** | **0.6851** | **yes: −47.5% / +37.0%** |
| XF = V-floor (fallback, unadopted) | 0.2625 | 0.6850 | yes: identical (4-bit path exact, witness §3) |

| option | content | numbers | verdict |
|---|---|---|---|
| **(a) keep 0.500, RE-DERIVE band as owner-pair midpoint** | owner-verified tile stats (p2-oracle §3/§5, board `grid.png`, owner-confirmed both tiles): TI 0.2763, FLAT 0.7164 ⇒ midpoint **0.4964**, geomean 0.4446; 0.500 sits at midpoint +0.7% | XC margins above; proxy-space margins at geomean floor: 0.1866 −58.0% / 0.4821 +8.4% (thin — proxy irrelevant to gate, listed for completeness) | **CHOSEN** |
| (b) swap discriminator to palette-law-INVARIANT index-plane metric | same `coh()` shape on raw index plane (TI-ordered vs flat-ordered `g_logo_hdr->pixels`; idx packed 4× into word channels, ratio cancels): TI **0.3613** / FLAT **0.7017**; owner-label-derived floor = geomean **0.504**; margins −28.3% / +39.2%; equal-run candidate TI 0.7270 vs FLAT 0.4856 (rejected: single-sided margin thin, inverted sense) | law-invariant BY CONSTRUCTION — numerator/denominator never touch the bank | PRE-TYPED FALLBACK §4, armed by stop-1 only. Rejected as primary: TI leg leaves readback `got[]` — the gate stops validating the actual GPU pixels (p2-oracle §5 design intent); L7-P3 binds readback==reference but a planted flat-DISPLAY regression in alpha/blend space would slip |
| (c) retire leg to capability-report | — | loses the ONLY owner-verified layout witness; a3-impact teeth-loss refuted ⇒ no cause | REJECTED |

Rejected sub-candidates for (b): 4-channel MAD/255 (α included): L 0.3245/0.8034,
XC 0.2343/0.7648 — law-sensitive AND unnormalized (same disease); absolute MAD/255 =
the a3-impact proxy itself; L9-U1-style hue/chroma witness: law-sensitive BY DESIGN —
wrong tool for a layout discriminator.

**BB white-class anchors (corroboration, class windows only — texel mapping forbidden
per bb-anchor's own measurement-space law):** BB-A1: menu text cores (238–242,255,255)
on panel teal (0,56,55) 42.7% of body ⇒ genuine era pixels are long-uniform-run ⇒
real art sits in the LOW-coherence (TI) class; R13: landed cream (246,238,222)-window
= 793 px whole-frame, ZERO solid text blobs ⇒ the flat-decode artifact class has no
owner-solid counterpart ⇒ high-coherence side anchors on wrong-decode only. Both
directions support a floor between the owner-pair values; neither asks for a move.

**Recommendation: (a)** — annotation-only diff §3; (b) stays pre-typed for E2 contingency.

## 3. Typed diff — CHOSEN option (a): band-law annotation, zero behavior change

File `host/gx/dl/gx_logo_driver.cpp`. Needle (count==1 @af7e609, `grep -cF`):
`the pre-fix behavior, the owner's "random lines") must land >=0.5.` (:919).
Insert after :919, before :920 (`* Gate can fail both ways…`):

```c
     * Band law (RC-L7P4-1 re-derivation, docs/p3-l7p4-refix-1.md §2): the 0.500
     * floor is the owner-verified board tile-pair midpoint (TI 0.2763 / FLAT
     * 0.7164, docs/p2-oracle-1.md §5) under THIS normalized ratio metric and is
     * palette-LAW-STABLE: V-bitrep moves TI->0.2625 / canary->0.6851 (margins
     * -47.5% / +37.0%). The 0.4821 "teeth loss" (docs/p3-a3-impact-1.md §2) was
     * the UNNORMALIZED proxy (adjacent MAD/255, no shuffle denominator) — not
     * this instrument; floor holds, do NOT re-tune on proxy numbers.
```

No needle touches `printf` (:976), `CHECK` (:978), or any computed value: meter
denominator identical (era regime 13/13; SKIPPED leg :982 unchanged); every printed
receipt byte-identical. Rides the a3-fix E2 seat commit (§6).

## 4. Pre-typed fallback — option (b), armed ONLY by stop-1 (E2 print contradicts §2)

Needles (each count==1 @af7e609): (1) `static unsigned canary_flat` (:924) — replace
block :924-935 with index-plane build; (2) `double c_ti = coh(got` + `double c_flat =
coh(canary_flat` (:974-975) — replace both lines; (3) `threshold 0.500; noise ~1.0`
(:976) — reword; (4) `CHECK(c_ti < 0.5 && c_flat >= 0.5,` (:978) — floor 0.504.

```c
        static unsigned ti_plane[1024 * 1024], fl_plane[1024 * 1024];   /* idx x4 */
        for (int y = 0; y < (int)g_tex_h; y++)
            for (int x = 0; x < (int)g_tex_w; x++) {
                unsigned p = (unsigned char)g_logo_hdr->pixels[
                    32 * ((x >> 3) + ((int)g_tex_w >> 3) * (y >> 2)) + 8 * (y & 3) + (x & 7)];
                unsigned q = (unsigned char)g_logo_hdr->pixels[y * (int)g_tex_w + x];
                ti_plane[y * (int)g_tex_w + x] = (p << 24) | (p << 16) | (p << 8) | p;
                fl_plane[y * (int)g_tex_w + x] = (q << 24) | (q << 16) | (q << 8) | q;
            }
```

```c
        double c_ti = coh(ti_plane, (int)g_tex_w, (int)g_tex_h);
        double c_flat = coh(fl_plane, (int)g_tex_w, (int)g_tex_h);
```

printf: `"(threshold 0.504; index-plane, law-invariant; noise ~1.0)\n"`; CHECK:
`CHECK(c_ti < 0.504 && c_flat >= 0.504,`. Floor 0.504 = geomean(0.3613, 0.7017) —
tile LABELS owner-verified (p2-oracle §5), values computed on raw container bytes,
never on palette decode (doctrine: owner-image-derived anchors, never our decode).
TI-addressing law = `gx_logo_clut.h:134-143` cite (a3-fix §2 method). The flat-expand
callsite :927 stays used by :813 (L7-T1/C1E probe) — removal here breaks nothing else.
Fallback moves L7-P4 print values ⇒ p2-oracle §5 row annotated; leg count unchanged.

## 5. Canary design + proof (planted flat decode MUST trip — proven numerically this turn)

Sim on real fixture bytes (stdlib python, §0 grounding set):

| planted condition | metric | value | floor | outcome |
|---|---|---|---|---|
| flat canary under V-bitrep (gate as-is) | RGBA ratio | 0.6851 | ≥0.500 | prints "FAILS-as-wrong-decode OK" → CHECK holds — **teeth present** |
| flat decode planted in DISPLAY path | RGBA ratio | 0.6851 | <0.500 req | `c_ti` leg FAILS → gate trips (p3-first-window-1:90 grammar satisfied) |
| flat under L (today) | 0.7164 | ≥0.500 | holds |
| flat under XF (V-floor fallback law) | 0.6850 | ≥0.500 | holds |
| flat, index-plane fallback law §4 | 0.7017 | ≥0.504 | +39.2% — trips; TI 0.3613 < 0.504 (−28.3%) passes |

No palette law moves any row: RGBA rows differ across laws by ≤4.4%; index rows are
law-constant by construction.

## 6. Meter / zero-pin / events / exact intake row

- **Events: 0 new.** Folds into a3-fix **E2** — exact intake row:
  `docs/p3-a3-fix-1.md` §7 lines 221-222: "**E2** run.sh suite green + L7-P4
  re-measure + preview pair regen." (rc-retype §8.4 dispatches the band there;
  a3-fix §4 row "L7-P4 coherence metrics … re-measure; verdict expected stable;
  STOP-3" — this doc resolves it: **verdict STABLE under the instrument metric;
  STOP-3 does not fire** — a proxy-space margin flip has no gate consequence.)
- **Meter:** §3 diff is comment-only ⇒ CHECK denominators identical; era 13/13,
  fixture SKIPPED leg, AV-1 10/10 untouched.
- **Zero-pin promise:** no decoder edit here ⇒ NO fnv/hash pin moves. CMPR trio
  `c5dbc75d…`/`d5ede9bb…`/`0da56e92…` UNMOVED (a3-fix §4 STAYS carried verbatim);
  XC bank/box/page fnvs (`40A37C89`/`8A580ADF`/`A88C5A36`) owned by a3-fix §2a, not
  here. E2 predicted L7-P4 print under V-bitrep: **TI 0.2625 / CANARY 0.6851**
  (4-dp agreement expected per p2-oracle §6 precedent; deviation >0.005 ⇒ stop-1).
  Receipt docs: p2-oracle §3/§5 landed rows STAY (owner receipts, landed law).

## 7. Stop-conditions

1. E2 actual gate print deviates from §6 prediction by >0.005 on either leg ⇒
   readback-vs-CPU discrepancy real ⇒ arm §4 fallback (same E2 event, one follow-on
   commit); deviation unexplained even by fallback ⇒ escalate.
2. E2 print `c_flat < 0.500` OR `c_ti ≥ 0.500` under COMMITTED V-bitrep decoder ⇒
   genuine teeth loss, my sim refuted by the instrument ⇒ STOP, escalate (STOP-3
   grammar); never silently re-tune the floor.
3. Any a3-fix §4 STAYS hash moves at E2 ⇒ canary-pin failure ⇒ revert (stop-4 echo).
4. Any §3/§4 needle count ≠1 at seat step (v8-band/285flip/R-d4 drift into :915-983)
   ⇒ re-anchor at commit step; unresolvable ⇒ stop.
5. Owner rules for a numeric floor move anyway ⇒ pre-type doctrine violated ⇒ stop,
   re-seat.
6. `docs/p3-footage-reverify-1.md` (or 285flip) lands mid-lane with a coherence datum
   contradicting §2 ⇒ consume as landed authority, re-derive §2 before typing.

## 8. Errata flags (flagged, NOT edited — owners' lanes)

- a3-impact §2 XC row formula = unnormalized proxy (this doc §1) — the §8.4 rung was
  dispatched on a witness artifact; recommend a3-impact's next-touch append a one-line
  erratum (append-only).
- a3-impact §2 XF row `0.2477/0.6990` NOT reproducible from fixture bytes under any
  tested form (proxy 0.1865/0.4819; ratio 0.2625/0.6850; 4-ch 0.2342/0.7644).
- a3-impact §3 "177/256 bank entries bit15=1" vs 187/69 (witness §4 + this sim).
- a3-fix §4 row cites "0.0804/0.1599-class" for L7-P4 — those are L8-P4 values
  (p2-oracle errata §); row re-measure call still discharged here.

## 9. ADDENDUM (commit-step drift, honest correction — append-only touch, precedent 63c9ca6)

- Receipt said "HEAD af7e609 same-turn both ends"; commit step found HEAD `9c6d1e0`
  (P3-ERRATA-RBTEXT-CHROME-1, docs-only on `rb-text`/`chrome-colors` — cited files
  UNTOUCHED: `gx_logo_driver.cpp` md5 `c91647d2…` identical, all five §3/§4 needles
  re-counted ==1 at `9c6d1e0`, gitlink still `8369a016f`). Drift disclosed, every
  cite holds.
- `docs/p3-footage-reverify-1.md` LANDED mid-lane (`4fbb370`) — consumed as landed
  authority. Machine-grepped for coherence/L7-P4/proxy rows: zero data contradicting
  §2 ⇒ **stop-6 does not fire**, no re-derivation owed.
- Receipt-message transcription slips (amend forbidden): "a4f591" = `af7e609`;
  "836916f..." = `8369a016f`.

Discipline: zero builds/launches; stdlib python on untouched `local_assets` bytes,
path-class + hashes only, bytes never committed; owner image bytes NOT read this lane
(BB anchors consumed from docs/p3-bb-anchor-1.md recorded stats); disc paths never
printed; no tracked file edited except this doc; submodule gitlink untouched
@`8369a016f`; HEAD `af7e609` same-turn; no -A/amend/push; no kanban; Scott Lowry
identity; own-path add exactly this file.
*Claims==stat: docs/p3-l7p4-refix-1.md*
