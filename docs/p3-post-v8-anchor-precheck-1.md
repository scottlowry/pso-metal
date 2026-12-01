# P3-POST-V8-ANCHOR-PRECHECK-1 — queued-sheet needle pre-check vs the expected post-v8+v9 tree (zero-build scratch mirror, HEAD `9e752df`)

Lane-start HEAD `9e752df` verified same-turn; submodule READ-ONLY detached `8369a016f` (gitlink
untouched; era reads `git show 8369a016f:<path>` object-level only). Purpose: the v8 combined
batch (426-4 S/G + 426-5 W + 426-6 H/R0) + forthcoming v9 V-hunks will change new-side content
on port files; queued seats typing needles on those files could intake on dead old sides.
**Method (mirror, outside repo):** base = current working-tree bytes for the 17 needle-bearing
files (clean files = HEAD; `git diff --name-only 68f3fe9..HEAD` outside `host/bringup`-dirty =
README/corpus tsv/input_state.cpp/host_backings.c — none is a queued-needle file, verified);
applied the typed new-sides of exactly the 8 hunks whose files intersect queued needles — S3, W1
(426-4 §1 / 426-5 §1 paste blocks), W2, W4 (426-5 §1 inserts), W3, W7 (426-5 §1), H3 (426-6 §1),
W5 (426-5 §1) — each with **count==1 asserted at apply (8/8)**. Net file deltas:
`ladder7_run_prelude.h +3`, `ladder9_trial_prelude.h +5`, `hg3_trial_seam.cpp ±0`, `ladder7_seam.cpp ±0`.
Every other mirrored file **byte-IDENTICAL** base-vs-mirror (machine diff). v9: `docs/p3-repin-426-7.md`
does NOT exist at lane time — its two named files (`vi_era_harness.h`, `vi_branch_driver.c`) are
byte-identical in the mirror; stop-1 §3 mandate retypes one param each (net-zero lines) and **no
queued sheet types a needle on either file or on `pso_input.h`/`input.mk`/`vi_branch.mk`** (grep
across all six queued docs = 0 hits), so v9 landing cannot shift/break any needle below.
`gx_logo_driver.cpp`, `gx_menu_driver.cpp`, `gx_menu_dl.h`, `gx_dl.mk`, `gx_logo_clut.h`,
`preview.sh`, `font_test.cpp`, `hg3_trial_test.cpp`, `gen_ladder9_trial.py`, `bringup.mk` appear
in NO typed hunk of 426-4/5/6 (mentions are cite-only: v8 §1 "audited non-sites — no hunk", §5
probe command lines, `make -n` plan rows).

## 1 — Per-needle table (53 rows; base count + line → mirror count + line; status under post-v8+v9)

### docs/p3-rc-retype-1.md + docs/p3-rc-intake-1.md (R-c reseat, seat 3) — 16 rows
| file | needle (excerpt) | base | mirror | status |
|---|---|---|---|---|
| `gx_menu_dl.h` | `GX_MENU_W` / `GxMenuGlyph` / `#endif /* GX_MENU_DL_H */` | 186/:39 · 2/:192 · 1/:281 | same | UNAFFECTED ×3 |
| `gx_menu_driver.cpp` | `RB_CANARY_MAX 7` | 1/:57 | 1/:57 | UNAFFECTED |
| `gx_menu_driver.cpp` | `unsigned got[16]` · `n > 16` | 1/:195 · 1/:196 | same | UNAFFECTED ×2 |
| `gx_menu_driver.cpp` | `PACK(246,238,222,255)` (cream trio+CA-7) | 4/:215,221,222,233 | 4/same | UNAFFECTED |
| `gx_menu_driver.cpp` | `vtxdesc` · `GX_MENU_GVR` | 5 · 1/:12 | same | UNAFFECTED ×2 |
| `preview.sh` | `gx_menu` (menu block/dispatch) | 3/:11,215 | same | UNAFFECTED |
| `gx_dl.mk` | `gx_menu` (:33/:99/:104 zones) | 7 | 7 | UNAFFECTED |
| `gx_logo_clut.h` | `gxh_pal8_clut_expand_ti8x4` · `gxh_rgb5a3_rgba8` | 1/:134 · 5 | same | UNAFFECTED ×2 |
| `font_test.cpp` | `FON_EXPECT_LEN 650880ull` · GVP pin `BD4DD1C8E5D4569E` | 1/:220 · 1/:1271 | same | UNAFFECTED ×2 |

V-bitrep tables (retype §8.1/§8.2) are value wants typed INTO `gx_menu_driver.cpp`/`gx_menu_dl.h`/
`preview.sh` — all three files byte-identical in mirror ⇒ wants describe unchanged old sides.
**Verdict R-c: UNAFFECTED (16/16).** No errata needed. (Pre-existing, not v8: rc-intake §2
precondition a3-fix E1 still unmet at `9e752df` — `RB_CANARY_MAX 7` @:57, E1 lands 7→8 ≈ +10
shift below :57: that's a3-fix's own drift, already rule-d.)

### docs/p3-t2-presheet-1.md §9 + docs/p3-t23-intake-1.md (T2, seat 4) — 8 rows
| file | needle | base | mirror | status |
|---|---|---|---|---|
| `gen_ladder9_trial.py` | `"chs2"` post-v5 line | 1/:61 | 1/:61 | UNAFFECTED |
| `gen_ladder9_trial.py` | S8-comment | 1/:122 | 1/:122 | UNAFFECTED |
| `gen_ladder9_trial.py` | `"tts"` absent (append-safe) | 0 | 0 | UNAFFECTED |
| `ladder9_trial_prelude.h` | `pso_system_card_filename` (H2) | 1/:130 | 1/:135 | **SHIFT(+5)** (W2 +3, W4 +2) |
| `hg3_trial_seam.cpp` | `int g9_tail_calls[6];` (H3a) | 1/:44 | 1/:44 | UNAFFECTED |
| `hg3_trial_seam.cpp` | `P9_LD(23, "ld:lobby.init_title_scene")` (H3b) + seam cite | 1/:136 · 1/:136 | 1/:136 | UNAFFECTED (W7/H3 above are net-0) |
| `bringup.mk` | `$(GEN)/ladder9_trial_glue.o …` (§9.6) | 1/:588(dirty) | 1/:588 | UNAFFECTED in mirror; **+3 vs sheet's :585 clean-HEAD cite** — dirty baseline lands untouched; t23 §1 already rules needle-not-line here |

**Verdict T2: no BROKEN; 1 text-safe SHIFT(+5) on H2.** Recommended errata line (T2 §9.3 row H2):
"`pso_system_card_filename` cite `:130` → `:135` post-v7b (W2/W4 inserts, text count==1 unchanged);
apply needle-not-line."

### docs/p3-t3-presheet-1.md §7 errata rows (E2/E3/E4) + §1 typed set (T3) — 24 rows
Era-side (pin `8369a016f` — v8/v9 move NO gitlink; counts re-verified object-level this turn):
| row | era needle | count | status |
|---|---|---|---|
| E2 | `TTitleLogo::TTitleLogo(TObject *parent) : TObject(parent) {` @`TitleTextures.cpp` | 1 | UNAFFECTED |
| E2 | `owner = parent;` same file | 1 | UNAFFECTED |
| E3 | `new TTitleLogo(tl_clipout);` @`frontend/TTitleScene.cpp` | 1 | UNAFFECTED |
| E4 | `new TScreenFadeIn(tl_fade, destroy_download_server);` same file | 1 | UNAFFECTED |
| E1-check | `TUnk_804EE470` same file | 0 | dead-confirmed (already superseded by E1 row) |

T3 consumes era-side? **Partly — E2/E3/E4 are pin-text needles, immune to v8/v9 (pin unmoved).**
Host-side §1 needles:
| file | needle | base | mirror | status |
|---|---|---|---|---|
| `gen_ladder9_trial.py` | H1 as-written `…_8001ED80.cpp` chs2 | 0 | 0 | **BROKEN — PRE-EXISTING** (v5 rename, ruled by t23 §6 NOT-typable-blind; adopt §9.3 form — no v8-induced change) |
| `ladder9_trial_prelude.h` | H4 `struct TTitleScene : TObject {` + ctor line | 1/:99 · 1/:100 | same | UNAFFECTED (W2@105 lands below) |
| `ladder9_trial_prelude.h` | H5 extern line | 1/:162 | 1/:167 | **SHIFT(+5)** |
| `ladder7_run_prelude.h` | H3 `u32 m_flags; TObject *m_prev, *m_down, *m_next;` | 1/:195 | 1/:196 | **SHIFT(+1)** (S3) |
| `ladder7_run_prelude.h` | E5(b) extern block `*tl_clipout, *tl_fade, *tl_fadeafter;` | 1/:265 | 1/:266 | **SHIFT(+1)** |
| `hg3_trial_seam.cpp` | H6 `g9_log[256]` · H7 counters · H8 ctor shell · H9 set_language · H10 apply_bgm | 1/:28 · 1/:41 · 1/:182 · 1/:186 · 1/:185 | all same | UNAFFECTED ×5 (W7@65/H3@53/W3@169 net-0) |
| `ladder7_seam.cpp` | §2.2 anchor `TObject::run_tasks` (:148) | 2/:142,148 | same | UNAFFECTED (W5@184 net-0) |
| `hg3_trial_test.cpp` | T-a/T-b/T-c/T-d | 1/:220 · 1/:416 · 1/:437 · 1/:443 | same | UNAFFECTED ×4 (file in no typed hunk) |
| `hg3_trial_test.cpp` | meter `CHECK(` = 64 | 64 | 64 | UNAFFECTED |
| `hg3_walk_seam.cpp` | E5(b) def :51 (read-only cite) | 1 | 1 | UNAFFECTED (H2 rewrites :62 only, net-0) |

**Verdict T3: no NEW breakage; 4 SHIFT rows, all text-safe.** Recommended errata lines (T3 §7
addendum, one row): "post-v7b mirror cites — prelude H5 :162→:167; run_prelude H3 :195→:196,
E5(b) extern :265→:266; T-d `static SystemSaveData` follows W2 fwd-decl shape (carrier def now
:132+); all text needles count==1; apply needle-not-line." T-d member-grammar risk (t23 §5-1)
stays HOLD-gated on v7b-green, unchanged by this precheck.

### docs/p3-brand-knob-1.md (t_brandknob) — 7 rows
| file | needle | base | mirror | status |
|---|---|---|---|---|
| `gx_logo_driver.cpp` | `getenv("GX_LOGO_GVR")` H1 | 1/:663 | 1/:663 | UNAFFECTED |
| `gx_logo_driver.cpp` | `int k = 8 + seq_tiles[i][4];` | 3/:1187,1220,1422 | same | UNAFFECTED (sheet cites occurrences 1–2; :1422 sits inside the H5-wrapped S2 block — occurrence-count law holds) |
| `gx_logo_driver.cpp` | `if ((k >= 8 && k < 16) ? …` H2b | 1/:1201 | 1/:1201 | UNAFFECTED |
| `gx_logo_driver.cpp` | `int k = seq_tiles[p][4];  /* base 0 */` H6 | 1/:1711 | 1/:1711 | UNAFFECTED |
| `gx_logo_driver.cpp` | `compose_settled_plate(8, offx, offy)` H7 | 1/:1762 | 1/:1762 | UNAFFECTED |
| `gx_logo_driver.cpp` | meter `CHECK(` = 42 | 42 | 42 | UNAFFECTED |
| `preview.sh` | `GX_LOGO_GVR` (+ :54-55/:153-155 cites) | 3 | 3 | UNAFFECTED |

**Verdict brand-knob: cite-shift rule CONFIRMED ZERO** — `gx_logo_driver.cpp` and `preview.sh`
byte-identical in mirror (no v7/v7b/v8/v9 hunk names them). No errata needed.

## 2 — Per-seat verdict rows
| seat | sheet | rows | v8/v9-induced BROKEN | SHIFT | verdict |
|---|---|---|---|---|---|
| 3 | R-c reseat (rc-retype-1 + rc-intake-1) | 16 | 0 | 0 | **CLEAR — type as authored** |
| 4 | T2 (t2-presheet §9 + t23-intake) | 8 | 0 | 1 text-safe (+5 prelude H2) | **CLEAR with 1 errata line** |
| 4–5 | T3 (§7 E2/E3/E4 + §1 set) | 24 | 0 (pre-existing H1-BROKEN already ruled, adopt §9.3 form) | 4 text-safe | **CLEAR with 1 errata row; T-d stays v7b-green-gated** |
| 5 | brand-knob | 7 | 0 | 0 | **CLEAR — shift rule holds at 0** |

Mirror caveat honored: v9 checked only via stop-1 §3 mandate (two named files, net-zero param
retypes, zero queued needles there); if `docs/p3-repin-426-7.md` lands different hunks in those
files, this precheck's v9 leg must be re-run (its files cannot touch any needle-bearing file above).

Discipline: ZERO-BUILD (no make/run.sh/ninja/binaries); scratch mirror outside repo
(`…/cache/scratch/post-v8-mirror/`); repo working tree read-only; submodule object-level reads only
@`8369a016f`, checkout+gitlink untouched; 13 dirty v6 files never edited (2 read read-only:
`bringup.mk`/`ladder5_test.cpp`-adjacent needles on `bringup.mk` only); sibling-owned docs
(426-7/status surface/t4-synth-presheet) untouched; disc paths never printed; local_assets
path-class only; no sheets edited; own-path add exactly `docs/p3-post-v8-anchor-precheck-1.md`;
no -A, no amend, no push, no kanban; Scott Lowry identity.
*Claims==stat: docs/p3-post-v8-anchor-precheck-1.md*
