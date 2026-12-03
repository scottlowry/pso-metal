# P3-F7SUPPLY-TICK — F7 (language-set load) chain spec + supply tick (F7SUPPLY-TICK, 2026-12-02)

Lane E20, wave 20261202, refill-5. Zero-build, zero-launch, asset names PATH-CLASS only (no sizes, no disc paths, no content). pso-metal read committed at HEAD throughout; FONT-C host/bringup dirt excluded from every sweep. Every file:line cited pasted from a live command in this session.

HEAD observed (write-step): `ec2f307dff7876e2b755950445fcbf02d900cda3`

## 0. Doc resolution (git ls-tree HEAD docs/ | grep -i 'f7\|font')

| claim | cite | command | OBSERVED | verdict |
|---|---|---|---|---|
| F7 chain spec doc exists | brief names docs/p2-font-f7-1.md | `git ls-tree HEAD docs/ | grep -i f7` | `docs/p2-font-f7-1.md` present (blob d2f9043…) | MATCH |
| F7 supply sub-doc exists | brief names docs/p3-f7supply-1.md | `git cat-file -e HEAD:docs/p3-f7supply-1.md` | `fatal: path 'docs/p3-f7supply-1.md' does not exist in 'HEAD'` | ABSENT (recorded, path not invented) |

The ABSENT supply sub-doc's facts live inside the spec itself: `docs/p2-font-f7-1.md` §1–§4 (GVPL anatomy, per-row spec, host row-flips, supply dependency map). No separate `p3-f7supply-1.md` was ever landed.

## 1. GVPL / GVMH header facts (DOC claims — fnv needles via git grep, driver rows)

| claim | cite | command | OBSERVED | verdict |
|---|---|---|---|---|
| TextureEnglish.gvm fnv1a64 `6A29CC5D67ED5493` (GVMH pixel leg) in committed doc text | docs/p2-font-f7-1.md:56 | `git grep -lc 6A29CC5D67ED5493 HEAD -- '*.md'` | present in 9 committed docs incl. p2-font-f7-1.md, p3-supply-gap-1.md, p3-instrument-audit-2.md | MATCH |
| hyouji_a.gvp fnv `7818A36ACF96C1EB` (GVPL positive-control) in committed doc text | docs/p2-font-f7-1.md:42 | `git grep -lc 7818A36ACF96C1EB HEAD -- '*.md'` | present across 10+ docs (p2-logo-e-supply-1.md, p3-supply-gap-1.md) | MATCH |
| GVPL 48-byte anatomy (magic 'GVPL', size 0x28, 16-entry CLUT, 32 B payload) | era parser text_801A5778.cpp / GinjaTextureHeader.cpp (DECOMP pin, read-only) | `git show 6b38b53…:…` — DECOMP READ-ONLY | era-side struct/offset table; host twin reuses it (see driver row) | UNVERIFIABLE-ZERO-BUILD (era code, decomp read-only; not host-text in pso-metal) |
| GVPL parse golden driver (branch-agnostic walk) landed at tip | docs/p2-font-f7-1.md:59 `find_gvpl_chunk`/`build_synthetic_gvpl`/`supply_clut_era` | `git grep -n 'find_gvpl_chunk\|build_synthetic_gvpl\|supply_clut_era' HEAD -- 'host/gx/dl/gx_logo_driver.cpp'` | `find_gvpl_chunk` :149 · `build_synthetic_gvpl` :169 · `supply_clut_era` :182; CHECK at :806 | MATCH (line drift: doc cited 147–189; actual 149–185 — content holds) |

## 2. F7 asset PATH-CLASS availability (local_assets class dir — names only)

`host/bringup/local_assets/` (gitignored; `.gitignore:6` ignores the dir). Era loader strings stay lowercase verbatim (TLanguage.cpp:144–163); FS case-agnostic, so `.GVP`/`.gvp` are the same class.

| claim | cite | command | OBSERVED | verdict |
|---|---|---|---|---|
| F7 alphabet .gvp present | spec §2 row 2 `f256_alphabet.gvp` | `ls -1 host/bringup/local_assets/` | `f256_alphabet.gvp` | MATCH |
| F7 symbolsetumei .gvp present | §2 row 4 `f256_symbolsetumei_eng.gvp` | `ls -1 host/bringup/local_assets/` | `f256_symbolsetumei_eng.GVP` | MATCH |
| F7 keyeng .gvp present | §2 row 5 `f128_keyeng.gvp` | `ls -1 host/bringup/local_assets/` | `f128_keyeng.GVP` | MATCH |
| F7 wordmojitex .gvp present | §2 row 6 `f064_wordmojitex_eng.gvp` | `ls -1 host/bringup/local_assets/` | `f064_wordmojitex_eng.GVP` | MATCH |
| F7 menutext01 .gvp present | §2 row 7 `b256_menutext01_e.gvp` | `ls -1 host/bringup/local_assets/` | `b256_menutext01_e.GVP` | MATCH |
| F7 localized-alphabet .gvm present | §2 row 8 `TextureEnglish.gvm` | `ls -1 host/bringup/local_assets/` | `TextureEnglish.gvm` | MATCH |

All six F7 assets PATH-CLASS-present under local_assets (5 `.gvp` + 1 `.gvm`).

## 3. F7 row-flips (spec promised 5 F7 flips / prelude:74 excluded)

| claim | cite | command | OBSERVED | verdict |
|---|---|---|---|---|
| R1 (d) release-half REAL free pair | docs §3 `hg3_walk_seam.cpp:102` `p8_lobby_free_keyboard_soft` | `git grep -n p8_lobby_free_keyboard_soft HEAD -- 'host/bringup/hg3_walk_seam.cpp'` | `host/bringup/hg3_walk_seam.cpp:123` → calls `f7_lobby_free_keyboard_soft_resources()` | MATCH (path-prefix + line drift: doc `host/hg3_walk_seam.cpp:102` → actual `host/bringup/…:123`) |
| R2 pair-2 both halves | §3 `hg3_trial_seam.cpp:79` `ld:kbd.update_menu` / `rl:kbd.free_soft` | `git grep -n 'ld:kbd.update_menu\|rl:kbd.free_soft' HEAD -- 'host/bringup/hg3_trial_seam.cpp'` | `:124` ld + `:125` rl, both call `f7_*` | MATCH (line drift :79 → :124–125) |
| R3 generator wiring marker | §3 `gen_ladder8_walk.py:251` | `git grep -n lobby_free_keyboard_soft HEAD -- 'host/bringup/gen_ladder8_walk.py'` | `:251` R + "lobby_free_keyboard_soft", `# P2-FONT-F7 flip` | MATCH |
| R4 stub → REAL set_language | §3 `ladder9_trial_prelude.h:116` | `git grep -n 'set_language(s8 language)' HEAD -- 'host/bringup/include/ladder9_trial_prelude.h'` | `:168` `struct TLanguage { static s32 set_language(s8 language); }` | MATCH (line drift :116 → :168; path prefix + include/ added) |
| R5 (joint F4/F7) TLanguageFontPalette projected OUT | §3 `host/link/link.mk:15` | `git grep -n TLanguageFontPalette HEAD -- 'host/link/link.mk'` | `:15` `OUT: … system/TLanguageFontPalette (+init_and_load_tlut, load_gvpl_palette_file)` | MATCH |
| R6 excluded (F6, not F7) TAdScrollWinGC | §3 `ladder9_trial_prelude.h:74` | `git grep -n TAdScrollWinGC HEAD -- 'host/bringup/include/ladder9_trial_prelude.h'` | `:75` `TAdScrollWinGC { … HG3-284 window-build STORE proof … }` — counted shell, NOT an F7 mint | MATCH — correctly EXCLUDED as F6 (§3 row: NO) |

Row-flip tally: **5 F7 flips (4 exclusive R1,R2,R3,R4 + 1 joint R5), 1 excluded F6 (R6)**. Spec's "5 rows / prelude:74 excluded" HOLDS.

## Totals

| metric | count |
|---|---|
| MATCH | 15 |
| DEVIATION | 0 |
| ABSENT (recorded, not invented) | 1 — `docs/p3-f7supply-1.md` |
| UNVERIFIABLE-ZERO-BUILD | 1 — GVPL 48-byte anatomy (era-side, decomp read-only) |

## DRIFT rows (informational — content holds, not deviations)

- DOC-CITE-LINE-DRIFT: docs/p2-font-f7-1.md §3 was authored against tip `3f4bea5`; current HEAD is `ec2f307`. Host line numbers in §3 (e.g. `hg3_walk_seam.cpp:102`, `ladder9_trial_prelude.h:116/74`) have shifted forward in the landed host twins (verified at `:123`, `:168`, `:75`). All cited *content* matches; only citations drifted.
- README-DRIFT: README.md:75 claims "P2-FONT-F7 language-set chain LIVE: era TLUT banks byte-exact, tmp_buf 0x40000 boot-supply law, F7f un-supplied canary trips in-run." Consistent with this tick (all 5 F7 flips + 6 assets + driver golden present at `ec2f307`). README NOT drifted on the F7 claim.

## Method
Zero builds, zero make, zero driver/preview launches, zero asset bytes, zero disc-path prints. pso-metal read committed at `ec2f307dff7876e2b755950445fcbf02d900cda3` throughout; FONT-C `host/bringup/{font_test,gen_font_statics,run.sh}` never read, never touched. Every file:line pasted from a live `git show`/`git grep`/`ls` this session; no number carried from card memory.

Claims==F7SUPPLY-TICK N=1: 1 doc MATCH, 1 doc ABSENT, 2 header MATCH, 1 header UNVERIFIABLE-ZERO-BUILD, 6 asset MATCH, 5 row-flip MATCH, 1 excluded MATCH, 0 DEVIATION — deliverable docs/p3-f7supply-tick-1.md (1 file).
