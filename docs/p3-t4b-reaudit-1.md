# P3-T4B-REAUDIT-1 — T4b presheet re-audit at post-engine HEAD (2026-12-02)

**HEAD at write:** `2a3b530` (`git rev-parse` same-turn). Zero-build — no make/ninja/run.sh/preview/binary, no `build/` writes; committed reads `git show HEAD:` / `git grep HEAD` / `git ls-tree HEAD` / `git log` / `git status --porcelain` / submodule object-level reads only. Trio LANDED mid-lane via `b21b669` (P3-RC-RESEAT-2, 19/19) — **no dirty trio**; this lane never staged/edited trio content. In-flight sibling docs (p3-car3-adjudicate-1.md, p3-t2-fixprep-1.md, p3-t3-sliceprediff-1.md, p3-t5arm-reaudit-1.md, p3-payload-verify-1.md) all committed/landed by sibling lanes; NEVER read/staged/touched. Submodule gitlink `8369a016f` held (ls-tree same-turn, checkout untouched). No -A/amend/push/kanban. Disc paths never printed. Scott Lowry identity.

**Scope (task-mandated):** every T4b cite + expected value vs current HEAD. Verdicts per row: OK / SHIFT / BROKEN / STALE-PENDING-RESEAT-2 (re-anchor rows pending the R-c reseat landing — now LANDED, so those rows re-verify at `2a3b530`). BYTES-side rows cite-deferred to postland-anchor bf7151f shift table + t4bytes-reaudit 29d4c16 (referenced, not re-derived).

**Presheet source:** `docs/p3-t4b-presheet-1.md` @ `c317ce5` (`3630d87`, 2026-11-30).

---

## 1. Trigger predicate — STILL FALSE (double-false)

T4b rides T4-synth (§6 E1: rings land in ONE event AFTER T4; B5/B6 hunks stack-after-T4).

| Gate | Check @ `2a3b530` | Verdict |
|---|---|---|
| T2 (`^P3-T2-SEAT-1` anchored) | 0 hits (`git log --grep`) | UNMET |
| T3 (`^P3-T3-SEAT-1` anchored) | 0 hits | UNMET |
| BK (`^P3-BRANDKNOB-LAND-1` anchored) | 0 hits | UNMET |
| T6a (`^P3-T6A-SEAT-1` anchored) | 0 hits | UNMET |
| T4-synth (`^P3-T4-SYNTH-1` anchored) | 0 hits; receipt absent; `ls-tree HEAD` title surface = 0; `gx_dl.mk` `title:` = 0; preview.sh `title` = 0; GX_TITLE_SYNTHETIC = 0 lines in host/; `gx_title_dl.h`/`gx_title_driver.cpp` absent | UNMET |
| R-c reseat (`^P3-RC-RESEAT-2` anchored) | **LANDED** `b21b669` (19/19, trio committed, dirt 0 M, RB_CANARY_MAX 12 @:57, driver 616L, A88C5A36 >=1) | MET (mid-lane) |

**Verdict: trigger predicate FALSE.** T4b stays PARKED behind T2→T3→BK→T6a→T4-synth. R-c reseat landing (`b21b669`) removes the trio-dirty premise but does NOT unblock T4b — the T2/T3/BK/T6a/T4-synth gates are all still open. STOP row 1 (T4 unlanded ⇒ T4b does not start) binding.

## 2. Era cites @`8369a016f` (object-level, this turn) — ALL OK

| Cite | Fact | Verdict |
|---|---|---|
| `TTitleBackground.cpp:73-123` `draw_title_rings` | `:73` sig, `:123` close; pass 4 of `render()` `:126-137`; call site `:133` | OK |
| `:80-87` angle law | `if (lobby_global_flags & 2) angle = (s32)((frame<<16)/450.0f); else (u32)(frame<<16)/900; if (&1) angle = -angle` — exact | OK |
| `:20-21` constants | `ring_offsets[3][2] = {{-137,-79},{137,-79},{0,156}}`, `ring_center = {320,220}` | OK |
| `:55-68` `rotate_title_background_quad` | verbatim §1.2 (sin/cos_r, x/y/bx/by/cx/cy) | OK |
| `:89-90` `q.ux=q.vx=0` | `:89-90` set once, all 5 quads | OK |
| `:91-93` set_additive_blend / begin_screen_draw(1) / bind_title_texture_list | `:91`/`:92`/`:93` | OK |
| `:94-101` ring1 tex 11 | `set_draw_texture_and_color(11, color)` + uv (0,0)+0.83984375² + z=-1/depth + rotate(-θ,430) | OK |
| `:102-109` ring2 tex 12 | `set_draw_texture_and_color(12, color)` + uv (0,0)+0.34765625² + z=-1/(1+depth) + rotate(+θ,178) | OK |
| `:110-120` orbitals | uv (0.349609375,0)+0.203125²; loop `i<3`; `q.z = -1/(2+depth)`; rotate(-2θ,104); orbit law `pos[0]=320-ox*cos+oy*sin; pos[1]=220+ox*sin+oy*cos` (`:115-116`) | OK |
| `:121-122` end_screen_draw / set_default_alpha_blend | exact | OK |
| `:152` `clear_lobby_global_flags` | `:152` sets `lobby_global_flags = 0` | OK |
| `:146-149` heap-residue comment | `:146` comment + ctor `:147-149` | OK |
| `gjSystem.c:234-250` (formula `:245`) | `angle = (3.14159203f*(f32)j)/65536.0f`, `j = 2i`, `i < 0x10000`, table 65536 pairs | OK |
| `AngleLookup.h:6-7` comment + `:18-19` decls | `sin_table_lookup`/`cos_table_lookup` decls `:18-19`; comment `:6-7` (full pair table, wrap `&0xFFFF`) | OK |
| `SinCosTable.cpp:16-22` | asm bodies `:16-22` (inc files not in tree) | OK |
| `ScreenQuadDraw.cpp:62-109` `draw_rotated_quad` | `GXBegin(0x80, 4, 4)` + 4×(POS3F32/CLR1U32/TEX2F32); walk §1.2 (z=-1/q[2]; v0=q8/q9; v1=v0+(q3,q4) uv(+q10,+q11); v2=v1+(q5,q6) uv(+q12,+q13); v3=v0+(q5,q6) uv(q8+q12,q9+q13)) | OK |
| `ScreenQuadDraw.cpp:37-57` `draw_textured_quad_at_depth` | `:37-57` (same wire shape — stop-3 NONE stands) | OK |
| `ScreenQuadDraw.cpp:116-119` `set_draw_texture_and_color` | `load_list_texture(idx,0,0,0)` + ARGB→RGBA numeric rotate (`(color&0xFFFFFF)<<8)|(color>>24)`) | OK |
| `render_util.cpp:185-201` `calc_pulse_flash_color` | trapezoid §1.4 exact (`phase=f%300`; `[150,180]` window; rise/fall `t`; u8 truncation store) | OK |
| `TTitleBackground.h:36-42` `TitleQuad` struct | f32 slots [0..3]=x,y,z,[4]=bx,[5]=by,[6]=cx,[7]=cy,pad_1C[4],[8]=u,[9]=v,[10]=uw,[11]=ux,[12]=vx,[13]=vh,pad_38[8] | OK |

**Era §1.1 table, §1.2 math, §1.3 geometry, §1.4 color/alpha law, §1.5 worked words — ALL VERIFIED this turn** (worked ring1 words re-derived: corners (105,5)/(535,5)/(535,435)/(105,435), uv 0.83984375², z-words 0xC2F00000/-120.0f, CLR 0x005873FF base; color table rows 149/155/160/164/165/170/175/180 re-computed by hand — all 8 rows exact; orbital corners (405,89)/(131,89)/(268,324) match offsets+center math; period θ(900)=65536≡0; Δθ≈72.8/frame).

## 3. Host cites @`2a3b530` — verified

| Cite | Fact | Verdict |
|---|---|---|
| `gx_menu_dl.h:6-8` wire law (fan 0xA4 + quad 0x84 only, never 0x98) | `:6-8` byte-identical at HEAD | OK |
| `gx_menu_dl.h:31-39` W()/raw-color law | `:31-39` byte-identical (W() define `:39`) | OK |
| `gx_menu_dl.h:93-109` `gx_menu_build_list_b` | `:98` sig (comment `:94-97`, body `:98-114`) — cite range holds; **R-c tail-anchor :281→:430 (inert — new-header path B1-B6)**; no edit to live-zone file | OK (needle-not-line) |
| `gx_dl.mk` targets | `menu: $(BIN)/gx_menu` `:33`; link row `:104`; zero `title:` target | OK |
| `preview.sh:54-55` subject case | byte-identical at HEAD; `window|dl|menu|logo|logo-genuine|frames-genuine` alternation intact; `title` == 0 | OK (trio LANDED — working-tree == HEAD) |
| `gx_logo_driver.cpp:495-507` L9S2_* macro block | `:495-507` at HEAD; 33 sites; driver NOT opened by T4b | OK |
| Trio-capture pins `c5dbc75d`/18011B · `d5ede9bb`/29799B · `0da56e92`/12082B | trio doc rows :161-163 present, byte-exact | OK |
| `L9-C2` raster fnv `0x40CAE59E0D47FF9C` · G1/H1/F1 family | present in docs (p2-seq9-datum-1 §7) | OK (unwalked) |
| waiver `93f0e5fa…` · gitlink `8369a016f` | both verified at HEAD | OK |

## 4. Meter/k4 rows — STALE-BY-QUEUE (C3/C4), SHIFT not broken

| Claim (presheet §5) | Truth @`2a3b530` | Verdict |
|---|---|---|
| `hg3 63/63` | 63 truth / 64 label (T3 unlanded — g9_log 256 @:28; post-T3 68/67) | SHIFT (C4) |
| `menu 13/13` | **19/19** (R-c' LANDED b21b669; +1 chrome-page fnv; stats dl_calls=3 verts=100 tris=50 verify_failures=0; RB_CANARY_MAX 12 @:57; CHECK file-grep 9; spawn 13/12) | SHIFT (C3) |
| `frames 24/24` | 24/24 (Δ0, UNMOVED) | OK |
| `settled pair 25/25` | 25/25 (Δ0) | OK |
| `run.sh` / `logo-genuine 13/13` | 14 legs / 13/13 (Δ0, UNMOVED) | OK |
| `title suite k4` | 0 @HEAD (title files absent, preview.sh title 0, gx_dl.mk title: 0) | OK |
| k4 T4b → **13** (SG-R1..R5 5 + HOLD-a3 i/ii/iii 3 = +8) | machine-derived (t45-intake §3 :90, ledger §9 :327) | SHIFT-CAVEAT (see §5) |

## 5. Synth-scope rows vs BYTES-gated rows — collision check

**Synth-scope (T4b legs that land on `title_synth.gvm`):** SG-R1/R2/R3/R5 (emitted-LIST-B words vs §1.5 worked lists — pure f32/word law, plate-free) + HOLD-a3 loud-SKIP CHECKs i/ii/iii (denominators identical, brand-knob §2 H5 grammar) = **4+3 = 7 CHECKs → k4 5→12** (T4 lands +5, T4b lands +7).

**Bytes-gated (NOT tonight):** SG-R4/B4/B5 emission (tex-bind seq 11,12,12,12,12 — ring slices bind only under `title-genuine`), SG-4 whole-vector, ±0 era-pixel cells, H-1/H-2 pixel VALUES, H-4/H-5 looks, title-genuine subject — all genuine-only per t4synth-arm-1 §2b / t45-intake §2 STILL GATED #1-#6.

**Collision: NONE between the two sets** (no shared legs, no shared needles — SG-R1/R2/R3/R5 are word-level memcmp; HOLD-a3 loud-SKIPs are denominator-identical SKIP-by-design). BYTES-side rows are cite-deferred to postland-anchor bf7151f + t4bytes-reaudit 29d4c16 (referenced, not re-derived).

**CAVEAT — k4=13 overcounts synth-scope:** the machine count (intake §3 :90 / ledger §9 :327 / ledger §10 item 5) gives T4b → **13** by counting SG-R1..R5 = **5** legs, i.e. including SG-R4. But the synth-only leg map (t4synth-arm-1 §2a) and intake §2 STILL GATED #2 exclude SG-R4 (tex-bind seq 11,12,12,12,12 genuine-only; synth fail-loud). Synth-scope = 4 SG-R legs + 3 HOLD-a3 = **7 → k4 5→12**. The k4=13 figure is the post-genuine-landing total, not the synth-only landing figure. Integrator to pick at T4b receipt (same OQ-1 grammar as T4's 11-vs-12). Do NOT claim k4=13 as the synth-subset landing figure.

**Presheet §3 SG-R4 row scope conflation:** §3 lists SG-R4 ("+5 GXBegin/20 verts; clrpos_flushes==0; tex-bind seq 11,12,12,12,12") as a law-free structural gate. The stats law is law-free; the **tex-bind seq is genuine-only** (emission). The presheet's SG-R4 row should be read as "SG-R4 = walk stats law (synth-side-partial) + tex-bind seq (genuine-only, OUT of synth-scope)". Flagged for the seat, not retyped.

## 6. §5 zero-pin promise — VERIFIED

Composite/capture/canvas trio pins + L9-C2 fnv + G1/H1/F1 family: present in committed docs, zero-move promised, unmoved at HEAD. gx_logo_driver.cpp NOT opened by this lane (never edited). L9S2_* 33 sites unchanged. Meters: hg3 63/64, menu 19/19 (post-R-c'), frames 24/24, settled 25/25, driver 42/41, logo-genuine 13/13 — T4b is Δ0 on all of these. No pin move expected.

## 7. UNWALKED / cite-deferred (marked, not re-derived)

- Trio-capture pin VALUES (fnv/size re-computation) — cite-defer to t4bytes-reaudit 29d4c16 + postland-anchor bf7151f §2a/§2b.
- `gx_menu_dl.h` shift rows beyond needle-not-line (tail :281→:430 inert for new-header path) — postland-anchor bf7151f §2c/EV-7 note.
- T4b §2 [after-T4] quote-anchors (B1-B6 needles) — T4 UNLANDED; absent-at-HEAD; re-anchor from quotes at seat HEAD (brand-knob §8-1 grammar). **STALE-PENDING-RESEAT-2**: re-verified post-b21b669, still absent (title surface 0s) — unchanged.
- SG-R1/R2/R3/R5 worked-word re-derivation beyond §1.5 (f=0 ring1 words + §1.4 color table) — unwalked this turn (f=225/f=450 f32-ulp rows + full 30-phase ramp = seat-side machine work).
- `gx_title_dl.h`/`gx_title_driver.cpp` hunk shapes — ABSENT at HEAD (T4 unlanded); zero mk/preview delta confirmed (B6).
- p3-t45-intake-1 §2/§3/§5 rows (synth-walkable subset, k4 machine count, footage-gate map) — read read-only, not re-derived.

## 8. Verdict + queued stamp lines (fire nothing)

**NEEDS-STAMP.** Cites OK; stale rows stamped (C3/C4 SHIFT); trigger FALSE (T2/T3/BK/T6a/T4-synth unlanded; R-c reseat LANDED mid-lane); synth-scope/bytes-gated sets disjoint (no collision); k4=13 caveat flagged (synth-scope = 12); SG-R4 scope conflation flagged.

**Queued stamp lines (append-only, not fired):**
1. Trigger predicate re-verified false @`2a3b530` — T4b stays PARKED; re-arm at T4-synth landing (not earlier).
2. §5 meter cites SHIFT: menu 13/13 → 19/19 (C3); hg3 63/63 → intake-grep (C4) — stop-6 drift check must run against intake grep, not written 63.
3. k4=13 figure (SG-R1..R5 5 + HOLD-a3 3) — synth-scope = 7 legs → k4 5→12; k4=13 is post-genuine-landing total; integrator picks at T4b receipt (OQ-1 grammar).
4. SG-R4 row scope conflation in presheet §3 — seat reads as stats-law (synth-partial) + tex-bind seq (genuine-only); do NOT claim SG-R4 as synth-scope.
5. R-c reseat LANDED mid-lane (`b21b669`) — presheet's "3 dirty trio files" premise STALE; trio committed, dirt 0 M, RB_CANARY_MAX 12 @:57, driver 616L, tail-anchor inert.

No stamps fired; no dispatch; no build; no preview; no trio edit.

*Claims==stat: docs/p3-t4b-reaudit-1.md*
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t4b-reaudit-1.md:61 needle "alternation intact; `title` == 0" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
