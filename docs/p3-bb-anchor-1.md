# P3-BB-ANCHOR-1 — owner BB screenshot pixel scan: anchor harvest + V-bitrep cross-check (zero-build, 2026-11-30)

External era-pixel evidence pass on **owner BB screenshot 2026-11-30** (PSO Blue Burst
PC in-game item menu; Item List panel + HUD). HEAD `093289a` verified same-turn at scan start; re-verified at commit step: `b633499`
(wave moved mid-lane; `git diff 093289a..HEAD` on both cited docs = EMPTY, every §2/§4
cite holds). Worktree DIRTY files (host/bringup, link.mk) NOT read — all repo cites via
`git show` of tracked content. Zero builds/launches; stdlib-only python (zlib+struct PNG decode,
no PIL). Method note: the shared scratch PNG reader had a broken Paeth predictor
(`2*prev[x]-c` instead of `a+b-c`) — this lane fixed it and re-derived everything from
the corrected decode; earlier same-turn garbage dumps (confetti histograms) are void.
Provenance facts measured from the file: 800×647, 8-bit RGB, non-interlaced, sRGB+eXIf
chunks present; row-mean luma shows ±15–25% 3–4-row modulation (scanline/interlace
shader or photo degradation) and glyph cores peg at 255 → this is a POST-2000s PC
renderer capture, scaled + re-encoded. **Use = corroborating anchor set, never
disc-truth; exact-palette matching is impossible here, only class windows.**

**Measurement-space law: all boxes/colors below are SCREENSHOT PIXELS (0..799 × 0..646,
OS title bar y0–22 excluded), NOT texels.** Game viewport ≈ 800×625; text cap-height
measures ~10–11 px vs repo font-glyph texel grids (16/32-class) ⇒ scale factor
uncertain (≈0.6–0.7× or unknown user window size); NO texel↔pixel mapping is asserted
and none may be inferred from this doc.

## 1. Region boxes + measured colors (exact RGB + px counts)

| # | region (screenshot px) | measured dominant exact colors (count) |
|---|---|---|
| R1 | item-list panel body x24–448 y388–615; 7 text row-bands y437–447, 467–476, 492–502, 519–532, 547–557, 574–584, 601–612 | interior teal `(0,56,55)`×2372, `(0,55,53)`×1569, `(0,58,60)`×1324, `(0,55,55)`×1211, `(0,56,59)`×1115; class-window (r≤8,g46–66,b44–68) = **41396 of 96900 px (42.7%)** |
| R2 | R1 text glyphs (luma≥170, n=4137; cores luma≥235) | per-row core medians `(238,255,255)` `(238,255,255)` `(238,255,255)` `(242,255,255)` `(238,255,255)` `(239,255,255)`; top cores `(243,255,255)`×44, `(240,255,255)`×39, `(245,255,255)`×38 — **white class, cyan-tinted cast (r 15–19 below pegged g=b=255)** |
| R3 | desc panel x448–760 y388–569; text rows y398–406, 426–433 | glyph n=780, cores `(240,255,255)`-neutral/cool — **white class**; warm px = 0 |
| R4 | Meseta line x300–460 y598–616 | warm 702/786, core median `(255,247,224)`, top `(255,255,231)`×6 — **gold/cream-shape TEXT (r−b≈31), the only warm text in frame** |
| R5 | Item List header tab x24–248 y358–392 + top border line | orange fills `(228,71,0)`×136, `(242,126,1)`×88, `(226,70,0)`×83, `(231,73,0)`×83, `(229,94,0)`×78; tab glyph median `(255,164,20)` (256 px, all warm) |
| R6 | 13/30 capacity tab x248–376 y358–392 | glyphs white `(247,255,255)`×8, `(243,255,255)`×6 — **white class** |
| R7 | panel border ring (left x22–28; top y386–392) | dark rim `(0,8,14)`×25, `(0,9,15)`×20, `(0,6,10)`×18 + light edge `(120,136,136)`×22, `(122,137,139)`×20 + `41,52,53`×19 — **two-tone chrome: near-black outer, gray-teal inner edge** |
| R8 | HUD bars zone x136–352 y52–168 | HP fill green `(9,215,25)`×35, `(13,244,29)`×33, `(9,240,26)`×27, dark `(0,70,7)`×38 (1399 green px, x148–331 y86–158); TP fill azure `(5,119,212)`×74 (in 5916 blue-px incl. gray-blue chrome `(74,77,117)`×110); HUD label glyphs n=1996, neutral median `(214,224,223)` |
| R9 | unit gauge x24–170 y60–150 | red `(255,0,68)`×5, `(255,1,69)`×4, `(198,4,49)`×3 (344 px) — crimson-pink |
| R10 | timer x490–650 y60–120 | cool 1068/1093, median `(32,250,204)` + white cores `(243,255,255)` — spring-green numerals |
| R11 | Item Pack button x48–208 y188–304 | interior `(0,72,72)`×90, `(0,68,72)`×88 — same teal chrome family |
| R12 | blue-dominant scan of R1 zone (b>90,b>r+40,b>g+25) | **1278 px total (1.3%), max 22 px/row**, scattered icon-class `(177,227,255)`×5, `(188,223,255)`×4 — **NO solid selection bar in this frame** |
| R13 | whole-frame class windows | cream `(246,238,222)`-window (235–255,228–248,212–232, r−b≥18): **793 px (0.15%), zero solid text blobs** (R4 gold AA family); neutral-gray window 187±9 (spread≤10): **563 px; solid 3×3 cluster only 22 px** |

## 2. Cross-check vs V-bitrep predictions (rc-retype §8.1 / a3-fix §2 tables)

| class | BB measured | V-bitrep want | landed (dies) want | agreement |
|---|---|---|---|---|
| menu body text (R2/R3/R6) | white cores (238–242,255,255), pegged | idx0 `0xFFFF` → (255,255,255,255) | same (UNCHANGED, a3-fix §2c) | **YES — both laws (polarity-NEUTRAL)** |
| 0xBBBBBB gray stems (T1/T7/T8 trio) | no solid gray anywhere: 563 px window, 22 px solid-cluster (all AA ramps) | (187,187,187,255) | (246,238,222,255) | **UNTESTED — no matching element visible in this frame; neither confirms nor refutes** |
| cream class (landed T1/T7/T8) | 793 scattered px, no text run; every solid warm text = R4 gold (255,247,224)-shape | absent | (246,238,222) | **NO for landed as era pixels — corrodes (see §4)** |
| panel chrome teal (R1) | (0,56,55): r=0, g≈b | topology matches r=0/g=b family (e.g. G-C1 (0,17,17)) | topology mismatch (G-C1 (197,0,139) r-dominant) | **YES-topological (WEAK — provenance of this fill to `hyouji_a` bank unestablished)** |
| TP bar blue (R8) | (5,119,212): r≈0, b>g | topology matches G-C2 (0,238,255) | (197,57,123) magenta-shape | **YES-topological (WEAK, same caveat)** |
| selection-bar blue vs palette | ABSENT (R12) | — | — | **NOT MEASURABLE this frame** |
| opaque-black (pal[255]/idx1 legs) | black rim (0,8,14) present, no scene bleed-through | 0x8000→(0,0,0,255); 0x0000→(0,0,0,0) | reversed | **NON-DISCRIMINATING (entry provenance unknown)** |

**'Ones on the right' verdict, with numbers: NEITHER confirms nor challenges.** Zero
elements in this frame map to a polarity-discriminating RGB5A3 word at PC-capture
confidence (all polarity-relevant classes above are neutral, absent, or topology-only).
Directionally the shot is CONSISTENT with the convicted V-bitrep law (white-dominant
text = idx0-unchanged; chrome/HUD topologies r=0 g≈b / r≈0 b>g match the bitrep entry
family; zero cream; zero solid gray) and inconsistent with landed-era cream text — but
that corrodes the landed ARTIFACT (§4), it does not re-litigate the owner's conviction,
which stands as gate-truth per rc-retype §8.

## 3. Harvested OWNER-IMAGE anchors (all BB-derived, PC caveat per row)

- **BB-A1 — menu body/desc/title-tab text = WHITE class, cores (238–242,255,255)** —
  confidence MEDIUM. Use: T4/T5 title-text class and R-c white-cell wants ("PRESS START"
  class): **white, NOT gray, NOT cream** — and exposure logic forbids source-187 reading
  as pegged-255 (uniform gain would peg r too). Caveat: post-2000s PC renderer, cyan
  cast (r−≈17), highlight clipping; title screen itself NOT in this frame — this
  anchors the FONT-BANK white entry as era-visible, applied to PRESS START by shared
  font, which is an inference, not a direct observation.
- **BB-A2 — two-tone chrome: near-black rim (0,8,14)-class + gray-teal edge
  (120,136,136)-class + teal interior (0,56,55)-class** — confidence MEDIUM-LOW.
  Use: R-c chrome interior/border wants sanity band (interior dark teal-class, rim
  near-black-class, edge ~120-luma gray-teal). Caveat: no established provenance from
  this fill to `hyouji_a` bank entries; topology-only agreement (2 topological hits,
  0 discriminating).
- **BB-A3 — HUD fill anchors: HP green (13,244,29)/(9,240,26), TP azure (5,119,212),
  gauge crimson (255,0,68), timer spring-green (32,250,204), Meseta-line gold
  (255,247,224)** — confidence LOW-MEDIUM (HUD textures are not in any gated bank yet).
  Use: future HUD-leg gate design + a shape check that era gold ≠ landed cream
  (r−b≈31 saturated vs 24). Caveat: same PC-pipeline note.
- **BB-A4 — NEGATIVE anchor: no per-row blue selection bar in this frame (1278 blue px
  = 1.3%, max 22/row)** — confidence MEDIUM. Any future gate wanting a "BB selection
  bar blue" must source another frame; do NOT derive one from this shot. Caveat:
  cursor simply not rendered/visible here, not proof BB lacks one.

## 4. Effect on prior accepted-artifact claims

- **R-b cream capture (landed-law artifact): CORRODED.** Landed T1/T7/T8 want
  (246,238,222) cream appears NOWHERE as solid text in the owner's external BB pixels
  (793 px whole-frame window, all AA/tan-family). The cream stems were produced by the
  landed decoder and "validated" by readback of the same decoder's output —
  decoder-output validated by decoder-output: **third trap instance** (after the
  sheet-port and runtime-self-fnv families). Per rc-retype §8 the cream wants are
  already dead under V-bitrep; this shot independently supports that burial from
  external pixels.
- **a3-fix §2c / rc-retype §8.2 idx0-WHITE carry ("T2–T6 idx0 UNCHANGED"):
  CORROBORATED** — BB menu text reads white-class (R2/R3/R6), consistent under both
  laws, and the white wants are era-visible.
- **rb-text §4 row-5 quote / PRESS-START gray-class assumption: CHALLENGED (weakly)** —
  if title text shares this font, era color is white (BB-A1/BB-A3 logic), not gray;
  no direct PRESS-START pixels exist here, so this stays an open question (§5), not a
  seat input.
- **V-bitrep polarity law: UNCHANGED by this doc** — zero discriminating measurements;
  owner conviction (rc-retype §8) remains the sole polarity authority; directional
  consistency noted in §2 only.

## 5. Open questions

1. No 0xBBBBBB-class solid gray found: where in era footage does the gray stem class
   ACTUALLY appear (which BB screen/element)? Without it, T1/T7/T8 gray wants have zero
   external pixel evidence for or against.
2. Blue selection bar absent this frame — need a BB frame with the cursor row to test
   bar-blue vs palette topology.
3. Panel teal (0,56,55) provenance to a gated bank entry is unestablished (topology
   only); needs a known-texture frame (signboard/hyouji visible) to tie chrome fills
   to words.
4. Capture pipeline identity: shader (scanline period 3–4 px) vs phone-photo — affects
   whether the ±17 cyan cast and luma pegging are modelable; if a clean BB grab exists
   (windowed, no shader), a re-sample at texel scale would upgrade all anchors.
5. Meseta gold (255,247,224): which font-bank entry (if any) renders era gold text —
   candidate discriminator for future polarity passes (none of the 16 font entries
   under either law predicts this shape from data seen so far).

Discipline: zero builds/launches; stdlib python on owner image bytes (path never
printed, image never committed); repo reads via `git show` HEAD only (dirty worktree
untouched); disc paths never printed; no kanban; no -A/amend/push; own-path add
exactly this file.
*Claims==stat: docs/p3-bb-anchor-1.md*
