# P2-SEQ9-DATUM-1 — SEGA comb root-cause probe (integrator, 2026-11-29)

Status: owner **REJECTED** the HEAD render (frames-genuine e01 frame): "just the S, and
still has the glitchy lines." Gates were green at the same HEAD (`04fc1a1`: exit regime
37/37, logo 24/24, run.sh 575, run_window rc=0 — integrator re-run same day). Per the
render-QA law, owner reject + gate pass = suspect the gate, its metric, and its evidence
chain. This doc persists the integrator's zero-build forensic probe. Consumer: card
**t_seq9fix** (SEQ9, BUILD SEAT).

## 1. Measurements (stdlib-only, no PIL, no repo decoders)

Census metric (used identically on every image below): per-row fraction of
`min(r,g,b) >= 200` across the blue-letter bbox (`b > r+40`, `70 < b < 250`, `g < b`);
flag rows at `>= 0.5`.

| image | size | letters bbox | flagged pale rows | structure |
|---|---|---|---|---|
| OWNER REFERENCE (machine-local PNG, sha256 `b7e84aa5d777237eae3bcdbd5ff86be9207d32eefedeebce3093953b70bc2c98`, working copy `/tmp/cla_audit_owner_ref.png`) | 1054×570 | 626×208 | {190-193, 224-227, 259-262, 365-367} | clusters spaced 34/35/106 px; **no 13-periodic structure** |
| OUR HEAD RENDER (`/tmp/cla_audit_ours_head.png` = preview frames-genuine dump 2026-11-29 08:01) | 640×480 | 66×54 @ (380,312) | {322,323, 335,336, 362} | 2-row pairs at **exactly 13 px period** — the compiled comb law |

Neutral vision zoom of the reference letterforms: thin **contour-following pinstripes**
(curved through S/G, horizontal through the E bars, diagonal down the A), smooth edges —
designed organic features, not repeating horizontal bands.

## 2. Raw-texel probe (fresh from-spec DXT1-law decoder, no repo code)

Input: `local_assets/logo_e.gvm`, record `sega_logo_e01` @ offset 164912, 256×256,
CMPR, 32,768 texel bytes after the 16-byte GVRT header (`47565254 0880…`). 18-variant
grid: endpoint endian {BE,LE} × index bit order {u32le, u32be, bytemsb} × 8×8-tile
sub-block order {linear, TL,BL,TR,BR, TL,TR,BL,BR}.

- **REPO LAW REPRODUCED**: `ep=BE, idx=u32le, blk=TL,TR,BL,BR` → letters bbox
  x[188,254] y[200,254]; pale rows {210:0.69, 211:0.73, 223:0.61, 224:0.63, 236:0.34,
  237:0.43, 247:0.33, 248:0.34, 249:0.42, 250:0.61}. Matches the pinned artifact
  coordinates (comb zone x0=188, rows 210/211/223/224) **exactly**. This is
  `gxh_cmpr_expand_ti8x8`'s law (host/gx/dl/gx_logo_clut.h:178-224).
- **SPEC ORDER** (YAGCD CMPR / dolphin TextureDecoder: tile sub-blocks TL,BL,TR,BR):
  bbox x[184,254]; pale rows collapse to singles {211, 224} — the pair-doubling goes
  away; but moderate-white rows spread wider (mottled profile) and 13-spaced singles
  persist.
- All other variants: strictly worse (linear block orders destroy the glyph; LE
  endpoints shift the bbox and widen pale bands).
- `sega_logo_e04` @263264 decodes to a top strip only under both key laws — the settled
  wordmark is assembled from multiple slices; assembly layout is an era-read open item.

Machine-local probe renders (never committed): `/tmp/cla_audit_e01_repo_S_x4.png`
(sha256 `bb59c61c…3ac36e`-family, see shasum log), `/tmp/cla_audit_e01_spec_S_x4.png`.

## 3. Refuted chain (documented for the errata pass)

- SEQ7 "comb is era-truth" (`97f4a70` intake, `b7d0cec` build) rested on three
  documented trap classes at once: (1) a primed footage-scan vision read, (2) a lossy
  montage derivative (`comb_side_by_side.png` — SEQ8 itself discredited its witness
  values as montage mosquito noise), (3) the L9-S2 comb-pin's circularity (same decoder
  on both sides — cannot fail on a decode-law bug).
- SEQ8 (`8e76e3e`) deleted the circular comb-pin but kept "bars baked" (block@27520)
  and authorized ~2 pale rows/cycle (LEG A/B tolerances, L9-S1 bands kept). The owner
  reference + live rejection show that tolerance pins the bug.
- Conclusion: the comb is **decode-side** (present in the raw slice decode; no draw or
  assembly step needed to explain it). The exact law delta is NOT yet proven — the
  sub-order swap is the leading suspect, not the verdict.

## 4. SEQ9 scope (card t_seq9fix, BUILD SEAT, cap 3 build events)

1. Era draw-law read at the pin (TLogo render legs: slice roles, draw scale, GX filter
   mode, settled-plate assembly) — may arrive via the parallel zero-build sheet
   `docs/p3-seq9-era-draw-1.md` (card t_seq9eradr).
2. Decode-law bisection to a law whose assembled output matches the owner reference
   structure (contour stripes yes, 13-period bands no). Fix `gxh_cmpr_expand_ti8x8`
   and every python mirror twin (cross-checked same-turn — R-b mirror-bug precedent).
3. Gates re-derived FROM the reference image (never from our pixels); comb-pin stays
   dead; L9-S1 disposition per findings.
4. Artifacts regenerate; disclosed hash moves (03993efc family expected).
5. Full gates: run.sh rc=0; exit regime (count may move — disclosed); run_window.sh.
6. Settled assembled frame rendered for owner eyeball (preview gap: today only e01 is
   presented by any subject).

Stop-condition: no law variant reproduces the reference structure → STOP + datum; never
force a gate onto a bug. Final fidelity verdict belongs to the owner's eyeball, not the
gates.

## 5. CORRECTION (2026-11-29, post-SEQ9) — decode-side premise REFUTED

Card t_seq9fix returned STOP (commit nothing; 1 build event, cap 3 honored). Outcome:

- **The comb is NOT decode-side.** 40+ decode-law variants (endpoint BE/LE × index-bit
  × sub-order rm/cm/morton/rev × tile-walks × oracle-coherence exact port) produce the
  bands under every law that keeps glyph + coherence (lane bisection; integrator
  spot-verified the load-bearing witness below, not the full sweep).
- **Integrator-verified witness**: raw e01 bytes at block@27520 =
  `ff ff 09 50 55 55 00 00` (ep0=white, idx word `55550000` = two literal white texel
  rows then two blue rows in one sub-block); field tiles encode white as
  ep0=black/ep1=white/all-idx1. The bands are authored era content — gloss/combed
  wordmark stripes baked in the GVM texel data. No decode law can remove them.
- **§1 scale-space correction**: the census measured ref band spacing in screenshot
  pixels (clusters 189-193/224-227/259-262/365-367, spacings 34.5/35/105.5/33 px —
  reproduced by integrator). At the ref's own texel scale (~2.6-2.8 px/texel per SEQ8
  §1's ratio) those spacings ≈ 13-texel rows = our comb pitch; the bbox-derived scale
  (2.15) reads them as ~16. The ref scale is UNRESOLVED here — immaterial to the
  decode question, because the bands are in the bytes regardless.
- **The two owner complaints decompose**: "just the S" = presentation gap (preview
  ends on e01 alone; the settled 4-slice plate is the real artifact, regenerated
  byte-identical this run — 03993efc family unmoved); "glitchy lines" = draw-side
  (port nearest 1:1 renders the baked bands as hard pure-white double rows with zero
  AA; era GX MAG/MIN LINEAR @ CLAMP + ~2px fractional offset renders them soft with
  AA shoulders — per docs/p3-seq9-era-draw-1.md §3).
- **Dispositions**: L9-S1 bands kept (era-true); L9-S2 comb-pin stays dead; L9-S3
  capture model (`/tmp/cla/seq_sega_composite_capture.png`) is the review-grade
  eyeball artifact. Errata re-disposition landed as 5676016 (74 rows re-disposed:
  DELETE 2 / INVERT 0 / RE-ANCHOR 25 / SURVIVES 47).
- **Open follow-ups**: draw-side spec (card t_drawgap, docs/p3-seq9-drawgap-1.md) and
  the owner's eyeball verdict — accept era-true bands as presented (capture model /
  settled plate), or green-light LINEAR-sampling work (R-d). Fidelity verdict is the
  owner's, not the gates'.