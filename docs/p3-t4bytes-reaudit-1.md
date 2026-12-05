# P3-T4BYTES-REAUDIT-1 — T4-bytes arm card re-audit @ post-engine HEAD (ZERO-BUILD, 2026-12-02)

Zero-build paper lane. Repo tip at write: `c3ed698` (git rev-parse same-turn). Committed reads only
(`git show HEAD:` / `git grep HEAD` / `git ls-tree` / `git log --format=%s`); working tree never read
as source except the read-only `host/bringup/local_assets/` listing (path-class names + fnv/dims
only; bytes never committed). Submodule `external/pso-decomp` gitlink `8369a016f5f2ca900945c77e2c43a31989e13975`
ls-tree same-turn, checkout untouched. Disc paths never printed. The 3 dirty trio files
(`host/gx/dl/gx_menu_dl.h` / `host/gx/dl/gx_menu_driver.cpp` / `host/gx/preview/preview.sh` — live
R-c seat-lane payload) NEVER read/staged/touched (committed reads via `git show HEAD:` only).
Sibling untracked docs (`docs/p3-mergeday-precode-1.md`) and the in-flight sibling docs
(`docs/p3-rc2-retype-1.md`) untouched. No -A/amend/push/kanban/builds. Identity Scott Lowry
<Scott@ScottLowry.net>. Claims==stat: docs/p3-t4bytes-reaudit-1.md (1 file).

Scope: bytes-gated rows of the T4-full card `docs/p3-t4-arm-1.md` @ `b8ff685` (subject confirmed:
"P3-T4-ARM-1 … pre-inked T4 arm card, fires when T2+T3 land"). T4-synth precheck rows are OUT OF
SCOPE (walk-side lane, `docs/p3-t4synth-precheck-1.md`).

## 1. Card verdict

**NEEDS-STAMP** — not CURRENT. The §2 prior-state block carries two stale values (RB_CANARY_MAX
7→8; 0-dirt→3 M live) and the §3 EXPLICIT pointer verdict is honestly NOT READY-AT-LANDING. All
§1 landing-verify rows remain UNMET (T2/T3 unlanded; abort row 1 FIRES). The bytes/precondition
rows hold. No dispatch may occur at this HEAD.

## 2. Per-row audit (mark = OK / SHIFT / BROKEN / SATISFIED-SINCE)

### §1 landing-verify rows (expected at landing HEAD <L>; HEAD `c3ed698`)

| # | Row (card cite) | Expected at landing | Live @ `c3ed698` | Mark |
|---|---|---|---|---|
| 1 | `P3-T2-SEAT-1` subject grep | ≥1 | **0 hits** | UNMET (still) |
| 2 | `P3-T3-SEAT-1` subject grep | ≥1 | **0 hits** | UNMET (still) |
| 3 | `:28` `g9_log[512]` (T3 flip) | 512 | **256** @`:28` (`const char *g9_log[256]`) | UNMET (still) |
| 4 | hg3 truth 67 (label 68) | truth 67 | **63** truth / **64** label | UNMET (still) |
| 5 | `ls-tree HEAD host/gx/dl/ \| grep -c title` | 0 | **0** (gx_title_driver.cpp/gx_title_dl.h ABSENT) | OK |
| 6 | `gx_dl.mk \| grep -c 'title:'` | 0 | **0** (no `title:` target; `all`/`logo`/`menu` only) | OK |
| 7 | `preview.sh \| grep -c title` | 0 | **0** (alternation `window|dl|menu|logo|logo-genuine|frames-genuine`, 6 subjects, no title-*) | OK |
| 8 | `git grep -c 'GX_TITLE_SYNTHETIC' HEAD -- host/` | 0 hits | **0 hits** (git grep `GX_TITLE_` → 0) | OK |

### §2 prior-state rows (card wrote at 4cdf20b)

| # | Row | Card value | Live @ `c3ed698` | Mark |
|---|---|---|---|---|
| 9 | f82e564 ancestor YES | YES | YES (`git merge-base --is-ancestor f82e564 HEAD`) | OK |
| 10 | T2/T3 unlanded (no subjects) | 0 | 0 (no `^P3-T2-SEAT-1`/`^P3-T3-SEAT-1`) | OK |
| 11 | `g9_log[256]` @`:28` | 256 | **256** @`:28` | OK |
| 12 | hg3 truth 63 / label 64 | 63/64 | **63** / **64** | OK |
| 13 | waiver `93f0e5fa` | 93f0e5fa | **93f0e5fa** (post-v8 `f82e564`, unchanged) | OK |
| 14 | driver 42 (logo driver `CHECK(`) | 42 | **42** (gx_logo_driver.cpp) | OK |
| 15 | RB_CANARY_MAX @`:57` | **7** ("a3-fix/R-c UNLANDED") | **8** @`:57` (`#define RB_CANARY_MAX 8`, roster 1..8, a3-fix `3f453c7` landed) | **SHIFT** |
| 16 | dirt baseline `git status --porcelain \| grep -c '^ M' == 0` (acaa1ca dirt-errata) | 0 M | **3 M** (`gx_menu_dl.h`/`gx_menu_driver.cpp`/`preview.sh` — R-c trio payload, live); untracked: 5 `build/` dirs + `scratch/` + sibling untracked `docs/p3-mergeday-precode-1.md` | **BROKEN** (0-M claim stale; dirt-errata `acaa1ca` superseded by live 3 M — do NOT re-apply 0-M law at wake) |
| 17 | gitlink `8369a016f…` | 8369a016f… | **8369a016f…** (`ls-tree` = 160000 commit 8369a016f…) | OK |

### §3 dispatch rows (authorities + re-resolve-at-wake)

| # | Row | Card value | Live @ `c3ed698` | Mark |
|---|---|---|---|---|
| 18 | brief `docs/p3-t4-seat-brief-1.md` | 2d1398b (dirt-errata tip 765c2b6) | unchanged (last commit 765c2b6); file present | OK |
| 19 | checklist `docs/p3-t45-consolidate-1.md` | 3818bf5 (T4 section, branch A) | unchanged (last commit 3818bf5); file present | OK |
| 20 | EXPLICIT pointer `docs/p3-t45-post-land-recheck-1.md` | verdict must be READY-AT-LANDING before dispatch | file present + self-named (ABSENT abort extinguished) but verdict = **POINTER-ACTIVE — T4/T5 SEAT-READY: NO** (T4-G1/G2/G3/G4 NOT MET) | **BROKEN** (dispatch gate NOT met — do NOT dispatch; wait/route to m3u lane) |

### §4 abort rows

| # | Row | Expect | Live @ `c3ed698` | Mark |
|---|---|---|---|---|
| 21 | Row 1 — T2/T3 unlanded ⇒ park | T2/T3 landed | **FIRES** (T2/T3 unlanded; abort row 1 applies) | UNMET (still) |
| 22 | Row 2 — synth-title inputs (P11): `ls local_assets \| grep -c title_synth` = 2 + fnv pre-gate 0xFC1F1EB79CB71A66, 65606 B | 2 + fnv | **2** (`title_synth.gvm` 65606 B fnv `0xFC1F1EB79CB71A66` ✓ + `title_synth.slices.json` 607 B fnv `0xEB23B61F7CBA5376` ✓) | OK |
| 23 | Row 3 — SG-1 era re-extract (ps2 §1.1 tip ranges) | byte-for-byte, all ranges | 5/5 ranges CONFIRMED at pin `8369a016f` (object-level); one line-cite SHIFT `[10]` tip `:112`→`:113` (+1) | OK (needle-not-line) |

### BYTES blocker rows (path-class + fnv only, vs local_assets listing @ `c3ed698`)

| # | Row | Card/census expectation | Live | Mark |
|---|---|---|---|---|
| 24 | A1 `Title_eng.prs` (preferred raw) / `Title_eng.gvm` (accepted alt) — ≤ 0x100000, GVMH@0 | **0** (ABSENT, OPEN) | **0** (0 hits; 0/12 supply census unchanged) | OK (OPEN stands — still absent) |
| 25 | A1 receipt grammar (`Title_eng.prs  <dec-size>  fnv1a64 0x<16-hex>` + `.gvm` form extra `GVMH hdr.size/flags/count` line) | n/a (no golden) | no golden; 0/12 | OK (unchanged — no owner drop) |
| 26 | Synth pair `title_synth.gvm` + `.slices.json` (T2/T4/T5 silhouette, never era art) | present, fnv `0xFC1F1EB79CB71A66` (65606 B) / `0xEB23B61F7CBA5376` (607 B) | **present, fnv+dims match** | OK (unchanged — LANDED c317ce5) |
| 27 | A2/A3 footage (owner image, not a file) | OPEN | OPEN (uncaptured) | OK (unchanged — owner action) |

## 3. Engine-landing impact (2082ffb + 0d27f31 + 33f5fd5)

- `2082ffb` (P3-RD-MULTIBIND-1, engine): `gx_dl.c`/`gx_dl.h`/`gx_dl_metal.m` only (+103/−14;
  `gxh_dl_draw` gains nsegs; `gxh_dl_set_texture` gains gen; 138 lines now). **No card cite into
  these lines** — broke NO card cite.
- `0d27f31` (P3-MULTIBIND-STOP-1): menu 17/19, 7 MISMATCH rows (chrome-region ±0 cells) —
  sheet-dispute, NOT a regression. R-c' NOT seated. Card does not cite these lines.
- `33f5fd5` (P3-SUPPLY-ASK-2): restated the A1 Title_eng bytes ask (preferred raw PRS / accepted
  alt `.gvm`, ≤ 0x100000, GVMH@0) — unchanged at HEAD (A1 still OPEN/ABSENT).
- R-c trio (`gx_menu_dl.h`/`gx_menu_driver.cpp`/`preview.sh`) UNCOMMITTED in working tree —
  never read/staged/touched; committed HEAD reads show no title surface.

## 4. Queued append-only stamp lines (NOT fired — integrator stamps the card; do NOT edit the card)

```
- §2 dirt baseline (acaa1ca 0-M law) — STALE at HEAD c3ed698: 3 M live (gx_menu_dl.h/gx_menu_driver.cpp/preview.sh, R-c trio payload). Wake must expect 3 M + untracked build/+scratch/ (+ sibling untracked doc), never re-apply 0-M.
- §2 RB_CANARY_MAX @:57 — 7 → 8 (a3-fix 3f453c7 landed; roster 1..8; sweep2 correction). R-c expects 12 at wake.
- §3 EXPLICIT pointer — doc present + self-named (ABSENT abort extinguished); verdict POINTER-ACTIVE / SEAT-READY: NO (T4-G1/G2/G3/G4 NOT MET). Do NOT dispatch; wait/route to m3u lane.
- §1/§2 — T2/T3 still UNLANDED at HEAD: 0 `^P3-T2-SEAT-1`/`^P3-T3-SEAT-1` subjects; g9_log 256 @:28; hg3 truth 63/label 64. Abort row 1 FIRES; card stays PARKED.
```

## 5. Counts

- Rows audited: 27 (9 §1 landing-verify, 9 §2 prior-state, 3 §3 dispatch, 3 §4 abort, 4 BYTES blocker rows — overlaps noted).
- OK: 19 (4 §1 precondition + 7 §2 + 2 §3 authorities + 2 §4 + 4 BYTES) · SHIFT: 1 (RB_CANARY_MAX 7→8 @:57; SG-1 row marked OK with an internal line-cite SHIFT `:112`→`:113` noted) · BROKEN: 2 (§2 dirt 0-M claim; §3 pointer dispatch gate) · UNMET/FIRES: 5 (§1 T2 subject, T3 subject, g9_log cap, hg3 truth; §4 abort row 1) · SATISFIED-SINCE: 0 (no row has landed since card authoring — T2/T3/R-c remain unlanded).
- BYTES rows: A1 OPEN stands (0 hits, 0/12); synth pair PASS (fnv match); footage rows OPEN (owner action) — no row flipped since card authoring.
- Card verdict: **NEEDS-STAMP** (stale §2 values + dirt row + pointer-gate). Dispatch NOT authorized.

*Claims==stat: docs/p3-t4bytes-reaudit-1.md (1 file). Discipline: zero builds, no launches, no
captures, no disc reads, no kanban; explicit-pathspec add; no -A/amend/push; disc paths never
printed; local_assets path-class + fnv/dims only; sibling docs cited read-only, never staged or
touched; submodule gitlink `8369a016f` held; identity Scott Lowry <Scott@ScottLowry.net>.*

---

**P3-SQ-FIRE-1 (2026-12-02) — §4 queued stamp line 1 refresh (zero-build, append-only).** Re-verified at fire time (HEAD `51b8e58`, sibling lanes live mid-lane). The queued stamp line 1 ("Wake must expect 3 M + untracked build/+scratch/ (+ sibling untracked doc)") is stale on its "+ sibling untracked doc" clause. Live shape at fire time: 3 M trio (`host/gx/dl/gx_menu_dl.h`, `host/gx/dl/gx_menu_driver.cpp`, `host/gx/preview/preview.sh` — R-c' payload, NEVER read/staged/touched) + 6 untracked lines (5 build/ dirs `build/bringup/` `build/gxdl/` `build/gxwindow/` `build/input/` `build/vi_branch/` + `scratch/`) — `git status --porcelain` re-checked same-turn. No sibling docs untracked at fire time (sibling lanes in-flight mid-lane: `docs/p3-t2-fixprep-1.md` staged — sibling, NEVER staged/touched by this lane). Wake must expect exactly this shape, never the pre-landing 7-line composition. Landed text never rewritten; successor stamp only.
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-t4bytes-reaudit-1.md:37 needle "6 subjects, no" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
