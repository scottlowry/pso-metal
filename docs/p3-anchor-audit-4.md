# P3-ANCHOR-AUDIT-4 — second-wave batched anchor audit (supply/a3-fix/supply-ask/synth/T4/T4b/T5/T6/T7/T8[landed-mid-audit]/brand-knob/a3-pair/a3-scenes/landplan) + a3-adoption stale-polarity scan (2026-11-30)

Card audit4 (ZERO-BUILD). Repo HEAD `9cd2b69` verified same-turn at write step — wave moved
mid-audit: intake was `461ac48` (task brief), and during this pass `378d524` T9-census,
`7e72fc8` T7-presheet, `093289a` rc-retype §8 ACCEPTED, `9cd2b69` T8-presheet landed; T7/T8
audited as landed, T9 noted post-scope. Submodule `external/pso-decomp` reports pin
`8369a016f` same-turn (`git submodule status`; matches every second-wave doc's declared pin),
checkout + gitlink untouched, era/tip reads object-level only. Method: stdlib python mirrors on
untouched `host/bringup/local_assets/` bytes (path-class + hashes only), doc-extracted scripts
(supply-ask §3 verifier, synth-title generator), `git show HEAD:/pin:` cite re-opens reusing
audit-3 harness grammar. Zero builds/launches; no repo write except this doc; no -A/amend/push;
no kanban; Scott Lowry identity; disc paths never printed.

Units machine-checked this pass: ~260 — host line-needles 61, era lines @`6b38b53837` ~40 /
@`8369a016f` ~45, byte/hash units ~115 (a3-fix §2 mirror 12 fnv + 9 stats + 30 cell decodes +
21 bank/font asserts; supply-ask 10×(size+fnv) + synth pair ~20; 3 /tmp artifact hashes).
FAILS: 0 cite misses after window re-check; 11 errata rows below (4 orig->corrected cite
slips, 2 T6 law slips, 3 inherited-count rows, 2 wording/claim gaps) + 2 stamp-needed rows +
2 mid-audit drift notes.

## 1. Per-doc verdicts (coverage / errata orig->corrected / SEAT-READY)

**p3-title-supply-1** — S1-S6 + §2 tables + §4/§5 grammar: ~40 era@O + host cites OK
(`nbTexture` override, `calc_gvm_entry_stride`=0x26, 0x100000 budget, record-0xA geometry
:119/:171 all re-opened). Errata: `§1 S5 prs.cpp:44` -> `:49` @6b38b53837 (`:44` is
`src = src_begin = in;`; `window = (u8 *)0x80001800;` is `:49`). Drift: `§6 Present (12
entries)` -> 14 now (title_synth pair landed after authoring; ask list itself unaffected).
Authority doc, no seat. Coverage: PASS.

**p3-a3-fix-1** — GO-adopted; §2 tables re-derived from bytes this turn: §2a bank/page/box fnv
× 3 laws ALL NINE reproduce (`5430FC25…`/`40A37C89…`/`C9EA0308…`; `75E6E1F3…`/`8A580ADF…`/
`34A90D91…`; `3FEBC95C…`/`A88C5A36…`/`924D6BE1…`) with stats 93/163/245, 187/69/245,
187/69/244 exact; §2b all 13 G-cells (5 unique vals × 3 laws) match; §2c font GVPL fmt2/16
entries + idx0/1/2/3/15 asserts + PACK flips `0xF6EEDEFF→0xBBBBBBFF`, `0xA40000FF→0x000000B6`
match; C1 carry `0x00778800` matches bitrep (0,119,136,0). ONE wording erratum: §2c `all move
except 0x8000-entry15` -> machine count: 15/16 move, sole holdout idx0 `0xFFFF`; entry15 DOES
move landed->bitrep `(0,0,0,0)->(0,0,0,255)`; the claim true-as-intended is bitrep(entry15) ==
floor(entry15). File list vs concurrent a3 seat needs: edits {`gx_logo_clut.h`,
`gx_menu_driver.cpp` (+`gx_menu_dl.h` read-only)}; overlaps R-c zone only at `:436` wording —
§8 hoist + stop-5 handle it; disjoint from v6 seat files (prs/bringup/link/waivers) and T7/T8
(both declare zero cites into a3 files). SEAT-READY: **YES** (rc-retype §8 §8.1 pastes these
tables verbatim — paste-not-retype confirmed at 093289a).

**p3-supply-ask-1** — §3 script extracted verbatim and RUN against the 10 landed goldens +
title_synth pair: 10/10 **ALL MATCH** (incl. GVMH walks logo_e 24/24 GVRT, TextureEnglish
5× fmt 0xa08); title_synth pair prints doc-receipt lines byte-exact; `13 unique, 0 overlap`
ask set stands (0/13 present). Erratum (shared with synth-title): `gen_gvr_fixture.py:44`
prime cite -> prime `0x100000001B3` is at **:47** (`:44` = `def fnv1a64` line) — script's own
constant is correct, so goldens unaffected. Owner-action sheet, no seat. Coverage: PASS.

**p3-synth-title-1** — on-disk pair verified byte-exact vs doc receipts: 65606/`0xFC1F1EB79CB71A66`,
607/`0xEB23B61F7CBA5376`; GVMH `hdr.size=0x2e` LE, flags 0x000F BE, count 1; dirent len 0x26,
name `f256_ad`, fmt `0x0009`, dims-slot `0x0066`, 4-zero gap `0x32..0x35`, GVRT size `0x10008`;
slice rec off 54 size 65552 chunk-fnv `6BF718ECA9BD93F4` re-hashed 1/1; band alphabet
{0x00,0xFF}, payload ≥8192 all zero; doc-embedded generator re-run -> **byte-identical** to
landed pair (gvm + sidecar). Erratum: prime-line carry `:44`->`:47` (inherited). SEAT-READY:
YES as T2 input (contract §5 matches supply §5; `GX_TITLE_SLICES` intentionally unset).

**p3-t4-presheet-1** — era@O anatomy ~35 cites OK (render order :130-133, record-0xA table
rows, sprite-walk law, gjSystem@O range); §1.4 LIST-B concrete: all 14 f32 words bit-exact;
§1.1 wave vector machine-re-derived via f32 mirror: `{(0,127),(16384,255),(32768,127),
(49152,0),(64989,120)}` exact. ONE erratum (inherited twice): `§1.6 GXBegin count/frame =
23 (pulse) / 22 (idle)` -> their own §1.6 vector + era bodies sum **25/24** (overlay
`TUnk_804EE470::render` = 2 `draw_textured_quad` calls @TitleTextures.cpp:22-45 verified,
excluded from the total). SEAT-READY: NO (H-2 bytes, H-3 T2/T3 unlanded — holds intact).

**p3-t4b-presheet-1** — 16 pin cites OK (`draw_title_rings :73-123`, `ScreenQuadDraw.cpp:62`,
`render_util.cpp:185`, `TTitleBackground.h:36` struct, `clear_lobby_global_flags :152`);
§1.4 ramp anchors recomputed (155:0x558FA1, 160:0xAAC7D0, 164:0xEEF3F5, symmetry) ✓; §1.5
worked words f32 bit-exact; θ=0 orbit centers (457,141)/(183,141)/(320,376) ✓; 160 FIFO
words = 5×32 ✓. Errata: `§1.1 gjSystem formula :245` -> **:244** at pin (`:245` is
`p->sin = sin(angle);`); `§3 total restores 22/23 (T4 lands 17/18)` -> **24/25 (T4 lands
19/20)** — inherits T4 §1.6 slip. HOLD-a3 rows: unhold-conditions now half-satisfied (law
adopted; bytes pending) — correct state remains HOLD. SEAT-READY: NO (stop-1: T4 unlanded).

**p3-t5-census-1** — ~30 pin cites OK: F1-F10 table re-verified (`_Scenes.cpp` pump :509-510,
walk :512, render_tick :527; cases :342/:391/:417 mints; `TTitleScene.cpp:267` pmf USE, table
def **:93** ✓ inside cited :93-98; fade :55/:72-81 `8.0f`; `FloorTransition.cpp:31`,
`ScreenSpriteDraw.cpp:48`); gap-table greps re-run (TTitleMenu zero host hits ✓). Inherits
22/23 slip (§1 "22-23 GXBegins" -> 24-25). Planning doc: SEAT-READY N/A; pricing rows current.

**p3-t6-presheet-1** — host needles re-counted at HEAD: A1-A6 count==1 all hold (gx_dl.mk :9/
:42/:52/:84/:89, driver :90 body verbatim), bringup.mk mirror trio :29-31/:414-415/links
:427/:522/:582 ✓, `hg3_trial_test.cpp` grep 64 -> **63/63** meter ✓, pump_live zero flip
sites ✓, preview.sh zero title hits ✓. TWO errata (both already self-corrected by T7 §1
CORRECTION DUTY — re-verified against era tables this turn, T7 is right): (1) `§1 kbd mask 4
= raw key code 95` -> mask 4 pairs key **97** (pairing per ControllerInput.cpp:33-34:
94↔16, 93↔32, 92↔64, 95↔128, 97↔4, 76↔2); G-3 payload -> `{97}`. (2) `§1 mask 8 -> bits
0x8|0x20000000` -> `pack_button_mask(8)` = **0x8** only: `(8<<22)=0x20000000` is bit-25,
`0x3C000000` masks bits 26-29 -> AND = 0. SEAT-READY: **T6a YES** (ungated, post-v6 window;
stop-3 v6-file-list duty intact — v6 names no `gx_dl.mk`/`gx_logo_driver.cpp` per p3-repin-426-3
file list); **T6b NO** (285/286 flip gate, verified unlanded).

**p3-t7-presheet-1** [landed mid-audit 7e72fc8] — anchors verified @pin: `handle_cursor_input`
:58/:61/:67/:74/:78 (confirm `test_pressed_buttons_packed(input, 4)` @:76 ✓), repeat
unfold :695/:729 ✓, injection rows `{0x8,0x10} {0x4,0x20} {0x100,0x4}` all present in
ChunkMaterialState.cpp:202-206, ctor suspend law :342-344 ✓, pmf :93 ✓. Its two T6
corrections confirmed TRUE by re-derivation (above). Meter claim 63->70->80 forward-looking,
consistent with T6 §3. SEAT-READY: NO (stacked after T6b).

**p3-brand-knob-1** — driver CHECK grep = **42** ✓; all H-needles re-opened at HEAD:
:663/:1187/:1201/:1220 (2nd occurrence) /:1312/:1696/:1711/:1762 ✓; preview.sh :54-55 ✓;
L9S2 block :495+ ✓. §5 ST/ADX mirror numerics + §6 pin family: receipts-only per brief
(landed SEGA raster fnv `0x40CAE59E…` un-recomputed this pass — heavy CMPR mirror, prior
lane's job). SEAT-READY: **YES** (1 build event target, cap 2).

**p3-a3-pair-1 / p3-a3-scenes-1** (receipts only) — all three machine-local artifacts still
byte-exact: `a3_discriminators.png` 3890 B `3C21B337887691F2` ✓, `signboard_pair.png` 52488 B
`62D708439EF7AA12` ✓, `menutext_pair.png` 1366 B `361D510632B195A8` ✓; all legend table values
match this audit's §2 decode re-derivation; goldens ✓. Ruling these served has fired
(65d4431/461ac48) — docs remain accurate as history; scenes' disclosed rb-text §4 row-5 stale
quote echoed in rc-retype §8 ✓.

**p3-landplan-1** — §5 baseline meter re-verified (hg3_trial grep 64 -> 63/63 ✓, driver 42 ✓).
STALE rows to mark (audit-4 drift): `§0.2` tail line "RGB5A3 witness parked: gate law STAYS
landed, rc-retype SEAT-READY unmodified" -> CONVICTED + superseded by rc-retype §8 (093289a);
`§0.1` "v5 residue (live seat)" -> v5 landed, **v6 seat live**; `§3` heading + line 1
"discriminator pending" -> resolved, V-bitrep adopted; `§5` T2 row "apply §2 FIX rows …
before E1" -> FIX rows folded by T2 §9 ERRATA (f410efa), T2 now SEAT-READY post-v5; `§6` rows:
v5 -> v6 fix-forward; T2 -> HOLD conditions consumed; R-c -> "flips to seat-ready on owner
'landed stands'" is now FALSE — flips on **a3-fix seat landing** (rc-retype §8 ordering:
decoder code before anchor tables); T4 row sheet-dep parts satisfied (T4/T4b/T5 sheets +
synth pair all landed). `§7` (its own addendum) largely current; queue line 20-21 superseded.

**Post-scope arrivals (unaudited, noted):** p3-t8-presheet-1 (9cd2b69), p3-t9-census-1
(378d524) — both claim HEAD 461ac48 same-turn authoring, pin 8369a016f, HOLD-after-T7 chains;
rc-retype §8 (093289a) audited only for its a3-fix §2 paste-consistency (exact).

## 2. a3-adoption cross-check (stale-polarity scan)

- **Stamped/current:** README.md (conviction + signboard disclosure, 461ac48/65d4431),
  rc-retype-1 §8 ACCEPTED (093289a), a3-fix/a3-impact/witness/pair/scenes (post-ruling by
  construction), synth/supply docs (polarity-free).
- **Clean (zero polarity claims):** p3-rbcd-plan-1, p3-menustrings-1, p3-rc-prep-1 (no landed
  page-fnv string present — a3-fix §4 row "rc-prep §4 two-source page cite" resolves via
  rc-retype §2, no rc-prep edit needed).
- **Superseded-by-authority (no stamp needed):** p3-rc-slice-1 — its §1a "landed law" text was
  true-of-then and now lives as a3-fix V-FLOOR fallback column (dead sheet otherwise;
  rc-retype §8 owns R-c).
- **NEED STAMPS (2):** (a) **docs/STATUS.md** — at HEAD carries NO RGB5A3/polarity/a3 line at
  all (grep 0 across all revs since 3ca7858) despite 65d4431 claiming the ruling carried into
  STATUS: fold one line. (b) **docs/p3-rb-text-1.md** — §4 want table asserts landed-law values
  as truth (`0xF6EEDEFF` cream trio, `0xA40000FF` red, :42 decode `(246,238,222)`) — superseded
  for seats by rc-retype §8/a3-fix §2c but the doc itself is unmarked; one-line convicted-law
  stamp. Also chrome-colors-1 erratum while there: `:143 0xFFF->rgb(25,255,255)` recomputes to
  **24** under every law (3×255/31 = 24.67, u8-trunc; bitrep 24|0=24) — orig 25 -> corrected 24;
  its :149 "actual blue/…" chrome-color prose rides landed decode -> covered by same stamp
  class (low priority, descriptive doc).

## 3. Updated lands-queue meter (serial, post-adoption)

`v6 seat (LIVE) → a3-fix (1ev typ/3 cap, SEAT-READY YES) → R-c reseat (uses rc-retype §8.1;
3ev; decoder-then-anchors order hard) → T2 (SEAT-READY post-v5, 2ev) → T3 (1ev) → brand-knob
(1ev, idle window) → T6a (1ev, idle window, post-v6) → T4 (3ev, GATED: Title_eng bytes +
owner footage) → T4b (1ev after T4) → T5 (1-2ev after T4) → [285 carrier + 286 flip bringup
seats] → T6b (1ev) → T7 (1ev) → T8 (3ev, split T8a/b/c) → T9 (6ev post-queue per census).`
Tonight's papers all audit-green: 8 second-wave docs + T7 = seat-type-ready or correctly gated;
9 errata rows above are paper-level (cite lines/wording/stamps), zero seat blockers added.
Seat-ready-now count: 4 (a3-fix, T2, brand-knob, T6a) + R-c/T3 on predecessor seats; bytes-gated:
T4 chain; flip-gated: T6b→T7→T8.

Discipline: zero builds/launches; local_assets path-class + hashes only, bytes never committed;
era reads object-level @pin, submodule untouched; disc paths never printed; own-path add exactly
docs/p3-anchor-audit-4.md; no -A, no amend, no push; no kanban; Scott Lowry identity.
Claims==stat: docs/p3-anchor-audit-4.md
