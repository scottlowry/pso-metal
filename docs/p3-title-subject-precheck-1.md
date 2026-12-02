# P3-TITLE-SUBJ-PRECHECK-1 — preview.sh `title:` subject readiness check (ZERO-BUILD)

**Write-step HEAD:** `4e655b6` (`git rev-parse HEAD` same-turn; docs-only sibling commits since `305c9e4`: `e242ee6` P3-RACE-ERRATA-5, `4e655b6` P3-SUPPLY-STATUS-3). Branch `main`. ZERO-BUILD — no make/ninja/run.sh/preview/binary, no `build/` writes; committed reads only (`git show HEAD:` / `git ls-tree` / `git grep HEAD` / `git log` / `git status --porcelain`, read-only, never staged); working tree NEVER read as source; the host/bringup working tree (T2 seat live — `M host/bringup/gen_ladder9_trial.py` in the index) is NEVER read/staged/touched; in-flight sibling docs (untracked `docs/p3-openset-3.md`, T2/openset/pack3/supply/stall lanes running) untouched; submodule gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` ls-tree same-turn, untouched; waiver `93f0e5fa` untouched; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity (Scott Lowry <Scott@ScottLowry.net>). Claims==stat: `docs/p3-title-subject-precheck-1.md` (1 file).

**Scope:** back-half rungs (T6a P10/P12 duties, T4-synth k4 pin, T5-synth LEG rows) all assume a future `title:` preview subject. This doc is the one zero-build verification that the committed 342-line `host/gx/preview/preview.sh` can take that subject — and which splice points, which delta-zero laws it must NOT touch (the R-c chrome-supply hunk and the six existing legs' grammar), and which rows need the 6→7/8 flip stamp. NO title subject is created, typed, or spliced by this doc.

---

## §1 — Per-row cite table: every splice point (committed-only, `git show HEAD:`)

| # | Site | Line (HEAD) | Needle text (verbatim) | Count at HEAD |
|---|---|---|---|---|
| S1 | Usage comment | `:6` | `# usage: preview.sh <window|dl|menu|logo|logo-genuine|frames-genuine> [iterations=3]` | 1 |
| S2 | `SUBJECT=${1:-}` | `:46` | `SUBJECT=${1:-}` | 1 |
| S3 | Iters guard | `:53` | `case "$ITERS" in (''|*[!0-9]*) echo "preview: iterations must be a number" >&2; exit 2;; esac` | 1 |
| S4 | **Subject whitelist** | `:54` | `case "$SUBJECT" in window|dl|menu|logo|logo-genuine|frames-genuine) ;; *)` | **1** (6-subject alternation law; 3 hits across file: :6/:54/:55) |
| S5 | Usage echo + exit-2 | `:55` | `  echo "usage: preview.sh <window|dl|menu|logo|logo-genuine|frames-genuine> [iterations=3]" >&2; exit 2;; esac` | 1 |
| S6 | OUTDIR refusal (LAW — do NOT edit) | `:59-60` | `OUTDIR=${OUTDIR:-/tmp/preview-$SUBJECT-$(date +%Y%m%d-%H%M%S)}` / `case "$OUTDIR" in "$R"/*) echo "preview: OUTDIR must live OUTSIDE the repo ($R): proof frames are never committable" >&2; exit 2;; esac` | 1 / 1 |
| S7 | elif subject-setup branch (all non-window subjects) | `:117` | `elif [ "$SUBJECT" = dl ] || [ "$SUBJECT" = menu ] || [ "$SUBJECT" = logo ] || [ "$SUBJECT" = logo-genuine ] || [ "$SUBJECT" = frames-genuine ]; then` | 1 |
| S8 | logo-genuine/frames-genuine shared GVR branch | `:118-129` | `GVR="$LOGO_ASSETS/sinbd.gvr"` / `GVP="$LOGO_ASSETS/hyouji_a.gvp"` / `if [ ! -f "$GVR" ] … exit 3` (:126) / `export GX_LOGO_GVR="$GVR"; export GX_LOGO_GVP="$GVP"` (:129) | — |
| S9 | frames-genuine block | `:131-160` | `FVM="$LOGO_ASSETS/logo_e.gvm"` / `SLC="$LOGO_ASSETS/logo_e.slices.json"` / exit 3 (:147) / `export GX_FRAMES_GVM="$FVM"; export GX_FRAMES_SLICES="$SLC"` (:149) / GX_FRAMES_EXIT/SETTLED inheritance logs (:150-154) | — |
| S10 | **R-c chrome-supply hunk (COMMITTED — MUST NOT MOVE)** | `:184-209` | menu block `if [ "$SUBJECT" = menu ]; then` (:184) → R-b font supply exit 3 (:191) → R-c chrome-supply block `RB_GVR="$LOGO_ASSETS/sinbd.gvr"` / `RB_CLUT="$LOGO_ASSETS/hyouji_a.gvp"` / `if [ ! -f … ] … exit 3` (:196-200) → `export GX_MENU_GVR="$RB_GVR"; export GX_MENU_CLUT="$RB_CLUT"` (:202) → preflight (:203-209) | — |
| S11 | Driver/DUMP/WINNAME dispatch | `:221-227` | `if [ "$SUBJECT" = dl ]; then DRIVER="$R/build/gxdl/bin/gx_dl"; DUMP=/tmp/dl_dump.ppm` (:222) / `elif [ "$SUBJECT" = menu ]; then … gx_menu … DUMP=/tmp/menu_dump.ppm; WINNAME=gx_menu` (:223-224) / `else … gx_logo … DUMP=/tmp/logo_dump.ppm` (:225) + `[ "$SUBJECT" = frames-genuine ] && WINNAME=gx_logo` (:227) | — |
| S12 | driver/fake_disc checks + exports | `:228-232` | `[ -x "$DRIVER" ] || { … exit 5; }` / `[ -d "$FAKE_DISC" ] || { … exit 5; }` / `export PSO_FAKE_DISC="$FAKE_DISC"` / `export GX_DL_DEBUG=1` / `DUMPBASE=$(basename "$DUMP" .ppm)` | — |
| S13 | Loop-mode dispatch | `:328-331` | `case "$SUBJECT" in` / `window) iter_window $i ;;` (:329) / `frames-genuine|menu) iter_frames $i ;;` (:330) / `*) iter_dump $i ;;` (:331) | — |
| S14 | Iter body: iter_frames (shared by frames-genuine + menu) | `:275-320` | `iter_frames() { … }` — ONE driver launch, TWO legs (window leg gated on PREF_OK, dump leg) | — |
| S15 | Iter body: iter_dump | `:261-273` | `iter_dump() { … }` — dump-hook subjects: ppm → stdlib PNG | — |
| S16 | Iter body: iter_window | `:237-259` | `iter_window() { … }` — window-id screencapture leg | — |

**Grammar counts at HEAD (committed):**

| Needle | Count | Lines |
|---|---|---|
| `exit 3` (exit-3 chrome-supply grammar + all fail-closed supply branches) | **9** | :125/:126/:146/:147/:181/:190/:191/:199/:200 (4 real `exit 3` statements: :126 logo-genuine, :147 frames-genuine, :191 menu-R-b, :200 menu-R-c; 5 log/comment lines) |
| `exit 2` | **3** | :53/:55/:60 (iters guard / usage / OUTDIR refusal) |
| `window|dl|menu|logo|logo-genuine|frames-genuine` | **3** (per-line count==1 each) | :6 / :54 / :55 |
| `title` (any subject/env/target) | **0** | — |
| `GX_TITLE_GVM` / `GX_TITLE_SYNTHETIC` / `GX_TITLE_SLICES` / `GX_TITLE_EXIT` | **0** | — |
| `gx_title` / `title:` / `title-synth` / `title-genuine` | **0** | — (no `title:` target in `gx_dl.mk`, no `gx_title` binary, no title files in `ls-tree host/gx/dl/`) |

**gx_dl.mk anchors at HEAD (for cross-reference — NOT touched by this doc):** `:33` `menu: $(BIN)/gx_menu` (count==1); `:104` `$(BIN)/gx_menu: $(OUT)/gx_menu_driver.o $(OUT)/gx_dl.o $(OUT)/gx_dl_metal.o …` (count==1); `:42` `L6CXXFLAGS :=`; `:9` `BRINGUP   := $(REPO)/host/bringup`; `title:` == 0 (T6a NEVER creates it; T4-synth is the only seat allowed to).

**R-c hunk (b21b669, committed):** the R-c chrome-supply block is the ONLY committed preview.sh hunk that adds a fail-closed supply branch — `:194-202` (`RB_GVR`/`RB_CLUT` + `if [ ! -f … ] … exit 3` + exports), +9 lines net (333→342), menu leg green-path. It adds NO subjects and NO alternation entries. This is the delta-zero anchor for the title splice.

**6-subject alternation law (the needle law):** `:54` case alternation count==1 (per-line); `:6`/`:55` usage lines count==2 across the file; 3 hits across file (:6/:54/:55); needle text unique per line. Every wake-prep/arm row below cites this exact law.

---

## §2 — Verdict

**READY-SPLICE-AT-:54-55/:117/:221-227/:328-331 — with the delta-zero constraints in §3.**

The committed 342-line script CAN take a title subject without touching the R-c chrome-supply hunk, provided the seat follows the splice law below. The script is deliberately subject-parameterized: every splice point is a single `case`/`elif`/`if` branch — no monolithic switch. Splice map:

1. **:6 usage comment + :55 usage echo + :54 whitelist** — append `title-synth|title-genuine` to whatever alternation is LIVE (T4-first branch: BK/T6a may already have moved the line — re-anchor by needle quote, never line number; t45 §1 / t45b stop-5). Usage strings rewrite in lockstep. The 6 existing subjects stay in the alternation unchanged (count==6 of N).
2. **:117 elif** — add `[ "$SUBJECT" = title-synth ] || [ "$SUBJECT" = title-genuine ]` to the branch condition (or a new `elif` — seat's call).
3. **New supply/export block inside the elif branch** — cloned from the logo-genuine grammar (:118-129): path-class `GX_TITLE_GVM` resolution for the synth pair (`title_synth.gvm` — path-class, never printed) and exit-3 loud-UNAVAILABLE grammar for the genuine path (Title_eng absent ⇒ exit 3, same grammar as :126).
4. **:221-227 driver/DUMP dispatch** — `title-synth`/`title-genuine` branch: `DRIVER="$R/build/gxdl/bin/gx_title"` (new binary, gx_dl.mk `title:` target — T4-synth's H-D, not this doc's), `DUMP=/tmp/title_dump.ppm` (or seat's DUMP name), `WINNAME=gx_title` if the window leg rides.
5. **:328-331 loop case** — decide per-subject: `title-synth`/`title-genuine` ride `iter_dump` (dump-hook, no window-id leg — permission-free, same as dl/logo) or `iter_frames` (if the window-id leg rides). Seat's call; the precheck verifies the grammar accepts either, not which.
6. **`:59-60` OUTDIR law** — UNEDITED (law; the `preview-<subject>` stamp already generalizes: `/tmp/preview-title-synth-<stamp>`).
7. **iter_frames/iter_dump bodies** — UNEDITED. They are subject-parameterized through `$DUMPBASE`, `$DRIVER`, `$WINNAME`, `$DUMP`.

**NOT verified by this precheck (honest limits):** (a) the title subject's window-id leg (winlist + WINNAME) — grammar accepts it, no run is made; (b) the exact `iter_*` choice — seat-time; (c) the gx_dl.mk `title:` target and `gx_title_driver.cpp` — NOT this doc's scope (T4-synth H-D/H-B); (d) GX_TITLE_EXIT / GX_TITLE_SLICES export law — §5 below; (e) whether the elif branch (:117) or a new branch is cleaner post-BK — seat's call.

---

## §3 — Delta-zero risk list (the R-c law)

**R-c delta-zero law (committed, b21b669 + dispatch-pack-2 §7 + rc-reseat-stop-1):** non-menu regression legs are delta-zero — `dl rc=0` / `logo 13/13` / `logo-genuine 13/13` / `frames-genuine 24/24` / `run_window.sh rc=0` / `run.sh rc=0` (15 EXIT=0 lines, 14 distinct legs). The title splice MUST NOT change any of these. Concretely:

| Risk | Mitigation |
|---|---|
| **Alternation count for existing legs** | Adding a title subject changes the alternation from 6-subject to 7 (one subject) or 8 (title-synth + title-genuine). The 6 EXISTING subjects must remain in the alternation unchanged — count==6 of the new N. The R-c menu leg and all non-menu legs must keep their grammar (no drop/reorder). |
| **Exit-3 grammar count** | `grep -cF 'exit 3'` == 9 at HEAD. The title splice adds new exit-3 blocks (title-synth: synth-pair absent ⇒ exit 3; title-genuine: Title_eng absent ⇒ exit 3) — the count WILL change (9→10/11). This is NOT a delta-zero violation (the R-c law is about the menu/chrome hunk and non-menu legs, not the exit-3 total) but the seat MUST disclose the new count in its landing receipt, never silently re-pin the old 9. |
| **R-c chrome-supply hunk (:184-209)** | MUST remain byte-identical. No edits to `:184-209` (R-b font supply + R-c chrome supply + preflight). Needle-verify: `sed -n '184,209p'` byte-diff at seat. |
| **Usage strings (:6/:55)** | Rewrite in lockstep with the whitelist (:54). Needle law: `grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine'` becomes 3 with the new needle (:6/:54/:55) — the old 6-subject needle must NOT linger. |
| **6-subject assertion rows (sheet rows that assert 6-subject)** | These become STALE-BY-LANDING the moment any title subject lands. List in §3.1 — all need the flip stamp. |
| **Exit-2 usage grammar (:53/:55/:60)** | :53 (iters guard) and :60 (OUTDIR refusal) MUST NOT move (laws). :55 usage echo moves with the whitelist. |
| **Non-menu legs** | dl/logo/logo-genuine/frames-genuine dispatch, iter bodies, OUTDIR law — UNEDITED. The `else` branch (:225-227) in the driver dispatch currently defaults to `gx_logo` — adding title subjects to the elif (:117) means the `else` branch (:225) must be tightened to exclude title subjects, or title subjects get their own `elif` branch. The default `else` branch MUST NOT swallow title subjects into the gx_logo path. |
| **Loop-mode dispatch (:328-331)** | `*) iter_dump $i` would catch title subjects by accident. Either add an explicit `title-synth|title-genuine) iter_dump $i ;;` (or iter_frames) row, or the title subject silently inherits iter_dump — seat's call, but it MUST be explicit, not accidental. |

### §3.1 — 6-subject assertion rows needing the flip stamp (cite rows, not file paths)

These rows assert the alternation is the original 6 subjects. On any title-subject landing, each needs an append-only flip stamp (dated, needle-anchored, never rewrite). The seat MUST NOT silently leave these stale.

| Doc | Line | Needle / assertion |
|---|---|---|
| `docs/p3-t4synth-wakeprep-1.md` | :23 | P4 row — "alternation still original 6 subjects (`:54` case, `:6`/`:55` usage lines count 2; `:54` needle count==1)" |
| `docs/p3-t4synth-wakeprep-1.md` | :38 | "Alternation remains the original 6 subjects … no new title subjects" |
| `docs/p3-t4synth-wakeprep-1.md` | :87 | VERIFY-NOW `sed -n '54p'` — "expect original 6 subjects, count==1" |
| `docs/p3-t4synth-wakeprep-1.md` | :145 | prior-state bullet — "alternation 6-subject with committed R-c chrome-supply hunk" |
| `docs/p3-t4synth-precheck-1.md` | :28 | P4 row — "alternation still original 6 subjects (`:54`, needles count==1/1/2)" |
| `docs/p3-t4synth-precheck-1.md` | :132 | prior-state — "alternation 6-subject; mk link rows :33/:104" |
| `docs/p3-t4synth-arm-1.md` | :97 | row 3 — "preview.sh alternation still original six subjects" |
| `docs/p3-bkt6a-wakeprep-1.md` | :44 | §1a row 16 — "preview.sh `:54-55` first-lander alternation (no title-*)" |
| `docs/p3-bkt6a-wakeprep-1.md` | :86 | VERIFY-NOW `sed -n '54,55p'` — "expect first-lander alternation window|dl|menu|logo|logo-genuine|frames-genuine (no title-*)" |
| `docs/p3-bkt6a-wakeprep-1.md` | :142 | prior-state — "preview.sh `:54-55` first-lander alternation (no title-*)" |
| `docs/p3-bkt6a-wakeprep-1.md` | :289 | T6a §2g — "preview.sh `:54-55` first-lander alternation (no title-*)" |
| `docs/p3-t5-wakeprep-1.md` | :18 | R4 row — "0 (six-subject case `:54`)" |
| `docs/p3-t5dblrun-reaudit-1.md` | :25 | "0 (six-subject case `:54`, no title)" |
| `docs/p3-dispatch-pack-3.md` | :13 | §A/§D — "alternation 6-subject (`:54` count==1, `:6`/`:55` usage lines count==2)" |
| `docs/p3-dispatch-pack-3.md` | :85 | §D — "alternation 6-subject (`:54` count==1, `:6`/`:55` usage lines count==2)" |
| `docs/p3-t4-seat-brief-1.md` | :52 | P6 ⚠COND — "LIVE: original six subjects ⇒ brand-knob NOT first-lander yet" |
| `docs/p3-wake-pack-1.md` | :332 | P6 ⚠COND — same assertion |
| `docs/p3-filemap-1.md` | :78 | flag — "pre-BK the alternation is the original six subjects" |
| `docs/p3-filemap-tail-1.md` | :50 | H-D — "append `title-synth|title-genuine` to live `:54` alternation" (needle-count==1 law) |
| `docs/p3-filemap-tail-1.md` | :122 | T4 row — ":54/:6/:55 count==1 each (3 hits across file)" |
| `docs/p3-t45-postland-1.md` | :57 | N3 — "alternation text count==3 across file (:6 comment / :54 case / :55 usage echo), per-line count==1 each" |
| `docs/p3-t45-sweep2-1.md` | :82 | P6 — ":54 case alternation (per-line count 1; 3 hits across file: :6 comment / :54 case / :55 echo)" |
| `docs/p3-t45-errata-1.md` | :126 | P6 — ":54 case alternation … (no title-* — brand-knob NOT first-lander yet)" |
| `docs/p3-t4bytes-reaudit-1.md` | :37 | row 7 — "0 (alternation … 6 subjects, no title-*)" |
| `docs/p3-t4b-reaudit-1.md` | :61 | "alternation intact; `title` == 0" |
| `docs/p3-supply-preflight-1.md` | :20 | "T4 adds `title-synth|title-genuine` to the live alternation — T6a/T4 own that line" |
| `docs/p3-postland-anchor-1.md` | :88 | BK §1a — "`:54-55` first-lander alternation → :54/:55 intact" |
| `docs/p3-intake-pack-1.md` | :36 | BK row — "alternation still original 6 subjects" |
| `docs/p3-title-queue-census-1.md` | :53 | BK row — "alternation still original 6 subjects" |
| `docs/p3-title-queue-census-1.md` | :84 | prior-state — "alternation 6-subject" |
| `docs/p3-eyeball-pack-1.md` | :16 | PAPER-PROVEN — "subject alternation `window|dl|menu|logo|logo-genuine|frames-genuine`" |
| `docs/p3-eyeball-pack-1.md` | :133 | PAPER-PROVEN — same assertion |
| `docs/p3-eyeball-verify-1.md` | :110 | I3/I7 — "subject alternation `:54-55`" |
| `docs/p3-preview-exitcode-1.md` | :83 | "all 6 subjects affected" (window, dl, logo, logo-genuine, frames-genuine, menu) |
| `docs/p3-preview-exitcode-1.md` | :187 | "all 6 subjects affected" (same) |
| `docs/p3-wave5-audit-1.md` | :5 | historical snapshot (HEAD `d0b7fd5`) — 6-subject needle count==1 |
| `docs/p3-wave5-audit-1.md` | :49 | historical snapshot — same |

**Flip-stamp rule:** on any title-subject landing, every row above that asserts a LIVE 6-subject state (not the dated historical snapshots, not the P6 ⚠COND conditional-state rows that already say "whatever is live") gets an append-only dated flip stamp recording the new count (7 or 8), the new needle text, and the new per-line count. Historical snapshots (p3-wave5-audit-1.md) and P6-conditional rows (p3-t4-seat-brief-1.md :52, p3-wake-pack-1.md :332) need NO flip — they are either dated or already needle-agnostic.

**Flag — 6→7 vs 6→8:** adding ONE title subject (title-synth only) makes the alternation 7-subject; adding BOTH (title-synth + title-genuine) — the full T4-synth H-D law — makes it 8-subject. The task's "6→7" framing is correct only for the single-subject case; the full T4-synth splice is 6→8. The t4synth/t6a/t5 wake-prep rows above assert 6-subject; ALL of them need the flip stamp either way.

---

## §4 — Typed intake row for the future T4-synth seat

> **preview.sh title: subject splice per precheck-1 §2 — alternation flips 6→7 ONLY if whitelist moves; verify X before typing.**
>
> **X (verify before typing):**
> 1. Re-anchor by needle quote at typing HEAD (t45 §1 / t45b stop-5): `git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine'` — expect 3 (:6/:54/:55); if `title-*` already present → T4 already landed → STOP-escalate; if the alternation reads `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth` (7) → BK/T6a/T4 partial state → re-anchor, never re-type blind.
> 2. `sed -n '184,209p'` (R-c chrome-supply hunk) byte-identical to the committed blob — no edits; the menu leg must remain green-path.
> 3. Non-menu delta-zero rows (dl/logo/logo-genuine/frames-genuine) unchanged — dispatch (:221-227) and iter bodies (:261-331) untouched for those subjects; the `else` branch (:225) must not swallow title subjects; the loop case (:328-331) must route title subjects explicitly.
> 4. Exit-3 grammar: disclose the new `grep -cF 'exit 3'` count in the landing receipt (9→10 or 9→11), never silently re-pin 9.
> 5. 6-subject assertion rows (§3.1) get the flip stamp — at minimum the t4synth-wakeprep P4 row (:23), the bkt6a-wakeprep §1a row 16 (:44) + VERIFY-NOW (:86), the t5-wakeprep R4 row (:18), and dispatch-pack-3 §D (:13/:85).
> 6. GX_TITLE_GVM/GX_TITLE_SYNTHETIC passthrough (§5) — the subject must NOT export either by default; the caller env rides by inheritance.

---

## §5 — Env-contract table (loader landed `305c9e4` — seam reads getenv directly)

The T2 loader (`305c9e4` P3-T2-SEAT-1) landed the title-supply leg in `host/bringup/hg3_trial_seam.cpp`. The seam reads `GX_TITLE_GVM` and `GX_TITLE_SYNTHETIC` via `getenv()` directly — no preview.sh-side export is required or legal by default. The preview subject must export NEITHER by default; the caller env rides by inheritance (same pattern as frames-genuine riding `GX_FRAMES_EXIT`/`GX_FRAMES_SETTLED` by inheritance at :150-154).

| Env | Loader seam (committed `305c9e4`) | Grammar | Preview subject law |
|---|---|---|---|
| `GX_TITLE_GVM` | `hg3_trial_seam.cpp:171` — `const char *env = getenv("GX_TITLE_GVM");` — unset ⇒ `g9_t2_prs_rc = 0; return 0;` (row 1, era :42-44 absent) | set ⇒ `fopen` (row 2 — unreadable ⇒ exit 2) → size check 0x3C..0x100000 (row 3 — oversize ⇒ exit 2) → short read (row 4 — ⇒ exit 2) → PRS magic-sniff (row 5 — GVMH at 0 ⇒ parse; else PRS decompress via `pso_bringup_run_prs`, ⇒ exit 2 if neither) → era-named basename ⇒ genuine; else synth path | **MUST NOT export by default** — caller sets it (T5 LEG 1: `GX_TITLE_GVM=<path-class>` + subject invoked without export). Subject must NOT force `GX_TITLE_GVM` or override the caller's value. |
| `GX_TITLE_SYNTHETIC` | `hg3_trial_seam.cpp:199-200` — `const int synth = (strncmp(bn, "Title_eng.", 10) != 0);` then `if (synth && !getenv("GX_TITLE_SYNTHETIC")) { fprintf(stderr, "trial: non-era-named supply and GX_TITLE_SYNTHETIC unset — refuse\n"); exit(2); }` (row 8) | era-named basename (`Title_eng.*`) ⇒ genuine (no opt-in needed); non-era-named (synth pair) ⇒ `GX_TITLE_SYNTHETIC` REQUIRED — absent ⇒ refuse exit 2, NO silent fallback | **MUST NOT export by default** — synth opt-in is the CALLER's law (T5 LEG 1: `GX_TITLE_SYNTHETIC=1` rides in the caller env). Subject must NOT force `GX_TITLE_SYNTHETIC=1`. |
| `GX_TITLE_SLICES` | **Not read by the loader** — synth-title §5 (`docs/p3-synth-title-1.md` §5): "GX_TITLE_SLICES intentionally UNSET" | unset by design; the slices sidecar is NOT fed to the loader | **MUST NOT export by default** — the synth pair's `.slices.json` is NOT fed to the loader (the loader reads GVMH records only, not slices). |
| `GX_TITLE_EXIT` | **Not read by the loader** — L9 scene-legs env (T5 LEG 1: `GX_TITLE_EXIT=121 sh preview.sh title-synth 1` — caller-set, rides by inheritance) | caller-set; L9 sega-logo scene legs | **MUST NOT export by default** — caller-set (T5 LEG 1); rides by inheritance (same pattern as GX_FRAMES_EXIT at :150-151). |
| `GX_FRAMES_EXIT` / `GX_FRAMES_SETTLED` | **Not read by the loader** — preview.sh inheritance (:150-154); the loader does NOT read these | caller-set; rides by inheritance | Sibling precedent — the frames-genuine subject does NOT export these either; they ride by inheritance and are logged when present. The title subject follows the same law. |

**Fail-CLOSED posture (preserved):** the loader refuses (exit 2) when `GX_TITLE_GVM` is set but unreadable/oversize/undecodable/non-GVMH; when `GX_TITLE_GVM` is unset the row-1 era-absent branch returns 0 (silent zero — not an error); when the synth pair is present but `GX_TITLE_SYNTHETIC` is unset the seam refuses (exit 2). The preview subject must not weaken any of these — it must not force-export `GX_TITLE_SYNTHETIC=1` (which would silently convert a non-era-named supply into an accepted synth path) or force-export `GX_TITLE_GVM` to a fixture path (which would bypass the genuine/synth distinction). The subject's legal role is at most: (a) log the env when present (like the frames-genuine inheritance logs at :150-154), (b) verify presence and fail CLOSED with an exit-3 supply-absent grammar (like the logo-genuine :126 and menu :191/:200 exit-3 blocks) when the supply is absent. It must NOT bypass the loader's fail-closed paths.

**Env-contract summary (the law):**
- `GX_TITLE_GVM` — caller-set, passthrough. Subject exports NOTHING by default.
- `GX_TITLE_SYNTHETIC` — caller-set, passthrough. Subject exports NOTHING by default.
- `GX_TITLE_SLICES` — intentionally UNSET by design. Subject exports NOTHING.
- `GX_TITLE_EXIT` — caller-set, passthrough (L9 legs). Subject exports NOTHING.
- Subject's legal exports: NONE (or path-class verification + log lines, like the frames-genuine inheritance logs).
- Subject's legal exit-3 blocks: supply-absent (title-synth pair absent; Title_eng absent for genuine) — the fail-CLOSED grammar cloned from logo-genuine (:126) and menu (:191/:200).

---

## §6 — Verdict (restated, one line)

**READY-SPLICE-AT-:54-55/:117/:221-227/:328-331 — R-c delta-zero law preserved; 6-subject assertion rows flagged for flip stamps (§3.1); env-contract table (§5) recorded; NO title subject created, no hunk typed, no build, no run.**
