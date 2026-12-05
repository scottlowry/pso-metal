# P3-EYEBALL-PACK-2 — genuine title owner-eyeball handoff (docs only, ZERO-BUILD, 2026-12-05)

Supersedes p3-eyeball-pack-1.md for the title chain: that pack pre-inked the SYNTHETIC era
(GX_TITLE_SYNTHETIC, caption law, expected exit-3s). Genuine art is now LIVE and landed
(4544973 -> 376038b -> ee74869 -> f58cbf2, public main). One-command-deep re-render:

```
cd ~/Hermes/pso-metal && ./host/gx/preview/preview.sh title-genuine 1
```
(+ evidence pulse frames: `GX_TITLE_EXIT=171 GX_TITLE_EYEBALL=1` direct driver run —
anchors f=0/30/60/90/119/120 + pulse {160,165}, PNGs to /tmp/title_genuine_f*.png, never repo.)

## Current state (facts, all verified this session)
- Checks: genuine 13/13 @f=121; synth 12/12; 301-frame soak clean (3.3 s).
- Two-source: python mirror3 byte-identical at f=120 (0x58FF5D425C2C8131) AND at pulse
  frame f=159 (0/1,228,800 mismatch both); GPU==canvas ±0.
- Wire golden unchanged through all compositor rewrites: 0x8FC69B98A8E487A7.
- Era-law inputs verbatim-cited in commits: layer order + blend modes (TTitleBackground.cpp
  :121-131), rings (:69-119), pulse (:26-51), logo quads (TitleTextures.cpp :22-45),
  record10 (TTitleMenu), tile table + s_offset_*==0 (TitleBackground.cpp), decode laws
  (TI8X8 CMPR + RGB5A3; 0x80E index-3 keyed — MEASURED 74.9%).
- Owner references on file (scratch, never repo): hardware title screenshot + GC footage
  title frames (~171-175s) + post-start menu frames (172-176s banked for next screen).

## OQ rows — owner calls, with current best evidence
| row | question | seat position | pending lanes |
|---|---|---|---|
| OQ-A | Static frame ACCEPTS title (no 1st_title intro anim; ring angle frozen per-frame)? | yes-acceptable: every element era-typed; motion = replay legs | — |
| OQ-B | Bottom band (y384-480) + faint code columns: era tile table provably leaves band EMPTY; real screen fills it — particle controllers 483/484/485. Accept band-empty as interim, or wait P1? | wait-P1 (law in hand soon) | P1-b |
| OQ-C | Glow layer: seat renders tiles3 src-alpha NORMAL (era set_default_alpha_blend cite). Owner footage code-rain reads brighter/additive-ish. N1 died holding this decode; P2 verdict pending | src-alpha landed; flip only if P2 proves otherwise | P2-b |
| OQ-D | Stray bottom-right empty-box row + thin dark strip near y415 in our render: PROVENANCE SETTLED — boxes + the © credit line are genuine art baked into s256_1st_title08 (the bottom-right corner tile, sheet vision-verified: single row of ~3 empty thin-outline boxes + bold "GA, 2000, 2003" fragment). Hardware shows the same boxes, softened by era filtering/capture; our NEAREST sampling sharpens them. Dark strip y415-420 = the tile-table proven gap band (OQ-B family) | cosmetic: accept, or bilinear pass when P2 lands (one iteration) | P2-b |
| OQ-E | Text tint: real maroon/orange accents PROVEN present in sheet texels (RGB5A3 (66,16,16)/(82,33,16) measured); our render reads brighter-cyan — underglow from rings bleeding through translucent rows (era does the same but weaker). Accept, or seat dims ring additive by decoded factor when P2 lands | accept-with-P2 | P2-b |

## Honesty rows (standing)
- CPU compositor affine sampler is OUR model (double), not GPU-replicated; era-f32 only at
  table/rotate inputs. Disclosed in ee74869/376038b.
- Nearest sampling (era hardware: filter state UNDECODERD by any lane; if footage shows
  soft edges -> bilinear pass is one seat iteration).
- Byte-never-committed: gvm/prs stay gitignored local_assets; disc paths never printed.

## Exit row
Title chain closes when owner answers OQ-B..E (B/C/D have lane verdicts incoming this hour;
A/E are pure owner calls). Menu screen next: P3-b census in flight; char-select after that
(W-10 ask pack already drafted, fleet/cards-20261205/D-M14-b-w10-ask-pack.md).
