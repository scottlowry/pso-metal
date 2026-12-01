# P2-FONT visit-C receipt — legs F5 + F6 LANDED with both §5 canaries shown TRIPPING (FONT-C, build seat)

Intake verified same-turn: pso-metal main @0a3a683 (FONT-B 560c661 + receipt 8ca1f36 + integrator
DECOMP_ROOT fix; matches card). Submodule world `external/pso-decomp` detached
@6b38b538372ce6d9bba71d318709940398ae89d3 (symbolic-ref probe: detached), status clean, READ-ONLY
all visit (zero writes/checkouts inside; verified intake + final). Waiver artifact sha256
**d4382fcd0659357f283e675726c1076338e909550c067513459280025e9f0eee** PRE (intake) == POST (final
gates, re-hashed after run.sh) — artifact never moved. `gen_waivers` never run; `make parse` never
run; build chain stayed on host/bringup/bringup.mk (no gx_window.mk/gx_dl.mk clean targets invoked).
Budget: **2 build events of 3** (one standalone gate GREEN first-actual-try + one full-suite chain),
~35 min; pre-pinning capture used scratch compiles outside the tree build chain (no build/ writes —
the pins below were then re-verified by the real chain twice). Kanban board untouched. Never pushed.
Sibling lanes: staged only FONT-C paths (font_test.cpp, gen_font_statics.py, run.sh, this file);
no index-lock collisions; TFST_SRC→TFontSmallTask.cpp dep edge untouched (generator still reads
TNECFontEORFunction.cpp ONLY, era sha 7cfd9bfc4beadd4a unchanged); local_assets read + hashed only,
bytes never committed; disc path never printed.

**F2 COMMIT INVARIANT — green at every commit (checkpoint cfea1b2 + this final commit run in the
same chain):** anchors `8F6955BF94EC2325` / `C10F97AE3D42003C` / `19D5A4A0031FBC07` / fold-edge
`8F6955BF94EC2325` + composite `DC3190C86E3F115E` re-computed from the SAME gitignored asset every
gate run; visit-A/B canaries interleave + stride0x64 still TRIP (2/3 + 3/3 anchors + composite).

## Landed — F5 cache/eviction state machine (font_test.cpp `leg_f5`; checkpoint cfea1b2)

Pure-state replay of the §1.3 era walk, constants from the generator golden (two-source: era C
lines present-asserted + `font_statics_golden.h`; +20 law patterns, 43 total — hash `code & 0x7F`,
`g[0x80]` way1, pool `[0x100..0x11E]` `i<0x1F`, full-table scan `j<0x100`, fallback `[0x11F]`,
`slot_epoch != (u8)(epoch-1)`, `if (free_slot == NULL)`, bind stamp `entry->epoch = epoch`).
- find_cached_glyph :353 / upload_glyph_if_needed :334 / bind stamp :401 / run_task clock :54-66
  replayed verbatim; uploads decode through the F2-gated CI4 path into real 0x8000 pages.
- B1..B10 curated scenario: way0 re-upload + **decode tie** (page0 fnv == F2 0x41 rect at (100,100));
  hit; collision → way1 slot `0xC1 = (0x141&0x7F)+0x80`; upload→flags bit1→run_task→epoch 0→1
  round trip; **hit DOMINATES epoch** (code match on epoch-0 slot at cur 1); pending recorded at
  0xC1 but sentinel pool 0x100 re-upload wins (:334 else-branch); **evict-next = FIRST pending**
  (pool 0x105 beats table slot 7 in walk order — pool precedes table scan); permanent fallback:
  all-fresh → [0x11F] twice, ZERO uploads ever (walk ranges exclude it); u8 wrap both directions
  (cur=0xFF: epoch 0xFE pending→evict; tick→cur=0: epoch 0xFF == (u8)(0−1) pending→evict);
  era quirk witness: sentinel epoch 0xF0 at clock 240 reads all-fresh → fallback draw, zero
  uploads. Uploads total 6. **Journal fnv pinned `B1D4C7B6D683B64F`** (code, slot, action, epoch,
  flags per step).

## Landed — F6 render quad-stream gate (font_test.cpp `leg_f6`; checkpoint cfea1b2)

draw_menu_font_string :419-484 verbatim walk on the F5 machine + parse_text_control_codes :71-92 +
bind :401 + set_glyph_quad_extents :99-103 + wrappers :486-497/:506.
- Parse units: `\tC5` → `text_control_color_palette[5]=FFFF00FF`; `\tCG` → get_pulse_color era-true
  instance==NULL value **-0x1600** (TWindowCtrl_80145A28.cpp:5-8); **draw-path law**: era :438
  passes color==NULL ⇒ `\tC` is CONSUMED without touching color (gated both sides); `\tJ`/`\tE`
  mb flips; `\tX` fall-through consumed once.
- Quad-stream fnv (8 f32 + depth + bound page + color per draw + begin/list/color/end bracket tags)
  over pinned strings: `"Menu\tC1 OK\nGo"` @(16,24) s0.5 → `53C48C3D1EF2A2F7`; + `"\tJHi"` s1.0 →
  `AF46DCE91F2FD43F`; + SJIS `0x82A0 0x82A8 0x8341` (mb join, map ≥0xE000 → fold, page-1 slots) →
  `D3BC1D3EC042B82C`; + `"A\nB"` flags=1 inline-\n (+9) → `29B6A89E4F9B85B1` — **15 draws / 15
  uploads**. Per-quad law asserts on every emission: `v1−v0` bits == `0x3D900000` (0.0703125 =
  18/256), `y1−y0 == 18.0f`, `x1−x0 == adv`, `u1−u0 == adv/256`. Three-frame law: uploads → tick →
  redraw hits with ZERO re-uploads (hit-dominates-epoch; cached slots live until evicted).
  Wrapper stream-equality: draw_menu_text == direct (scale 0.5, flags 0); white == color −1.
- Deviations (disclosed): begin/end_screen_draw, set_texture_list, set_default_alpha_blend,
  draw_textured_quad_at_depth are recorder stubs (zero GPU; stream law gates);
  `current_language` is a host flag twin.

## Canaries (§5 visit-C mandate) — SHOWN TRIPPING BEFORE EITHER LEG GREEN, same run.sh output

- **(a) WRONG-HASH-WAY** (way1 planted at +0x40): 0x141 placed at slot **0x81** not era 0xC1,
  journal flips `2B9A26309DA0B94E` → `EB1F983562E6C98E` — trips slot assert + fnv loud; the gate
  CHECKs the trip itself (inert canary = gate FAIL). Era-law pass restored after, then green pins.
- **(b) WRONG-V-SPAN** (18/128 = 0.140625): ascii-leg stream `53C48C3D1EF2A2F7` → `17C66537A0F0A772`
  — flips the quad-stream fnv loud; inert = gate FAIL.

## Suite

`host/bringup/run.sh` **rc=0 GREEN** in the same chain as checkpoint cfea1b2 (boot spine + ladders
3–7 + HG1/HG2/HG3 walk/trial + hg3_input 17/17 + font_test, 15 binaries, 15× EXIT=0). Final commit
closes F5+F6; per card NO F7 (language set stays held; §3 host rows (d) untouched — link.mk and
ladder9 prelude rows stay as-is).

## Held (NOT this visit)

F7 language set + F8 consumers (out of FONT-C scope); §5 era-wrong-bank/flipped-ramp (F4, landed),
interleave/stride (F2, landed) unchanged. No §3 host-row flips touched.
