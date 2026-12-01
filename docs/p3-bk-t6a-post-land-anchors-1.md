# P3-BK-T6A-POST-LAND-ANCHORS-1 — post-landing anchor re-verify for the brand-knob (BK) and T6a mid-ladder seat briefs (ZERO-BUILD)

Card: post-land anchor re-verify, same class as the t45/t6a intake cards. Snapshot HEAD =
`4cdf20b2b24588d930849d1235115f68a97b9447` (taken once at run start; submodule gitlink
`8369a016f5f2ca900945c77e2c43a31989e13975`, checkout untouched). **Drift disclosure:** at commit
step HEAD has moved to `3150a1e` (P3-A3FIX-ABSOLUTES-1, docs-only, own-path add of
`docs/p3-a3fix-absolutes-1.md`, code delta 0, no cited file touched) — every row below was
verified against the 4cdf20b snapshot; the sibling docs-only commit changes none of the
cited files, so verdicts stand unchanged. Every command below run via
`git show HEAD:<path>` / `git grep HEAD` / `git ls-tree HEAD` — working tree never read
(0 `M` lines at snapshot; untracked build/ + scratch/ dirs only, seat-lane owned). Scope:
the two mid-ladder seat briefs (`docs/p3-bk-seat-brief-1.md` 731c463 + `docs/p3-t6a-seat-brief-1.md`
9d68c8e/fe104dc) and their intake cards (`docs/p3-brandknob-intake-1.md` 2897ed4,
`docs/p3-t6a-intake-1.md` 69aa327). Per-row verdict: **PASSES-AS-IS** (command + expected text
unchanged) / **SHIFTS** (text anchored, line numbers moved) / **NEEDS-REWRITE** (expected text
stale or precondition fires STOP branch). No edits to the two briefs — corrected inline only.

## Critical specifics first

**1. BK brief :919-relative driver cites — f82e564 did NOT shift `gx_logo_driver.cpp`.**
`git show --stat f82e564` touches `host/bringup/bringup.mk` (+19) and 33 other files —
NOT `gx_logo_driver.cpp`. Band check `git diff --name-only 2897ed4..HEAD` =
**only `host/bringup/bringup.mk`**. `git diff --stat 9d68c8e..HEAD -- gx_logo_driver.cpp` = empty.
Intake needle lines (:1187/:1220/:1422, :1201, :1210, :1312-1313, :1319, :1696-1697, :1703,
:1711, :1736, :1762, :1764) all verified present at HEAD at IDENTICAL line numbers. The a3-fix
E2 comment-only diff at :919 has NOT landed (0.4964 count = 0; no 0.4964 string anywhere), so
the stop-8 cite-shift duty is moot — no shift occurred. :919 region at HEAD is the un-touched
`P2-ORCL L7-P4` comment block (lines 915-923). **PASSES-AS-IS** (with the caveat that the
a3-fix landed-state precondition P5/P6 fires STOP, see rows).

**2. BK brief preview.sh :54-55 first-lander zone — PASSES-AS-IS, exact text.**
`git show HEAD:host/gx/preview/preview.sh | sed -n '54,55p'` →
```
case "$SUBJECT" in window|dl|menu|logo|logo-genuine|frames-genuine) ;; *)
  echo "usage: preview.sh <window|dl|menu|logo|logo-genuine|frames-genuine> [iterations=3]" >&2; exit 2;; esac
```
Exactly the first-lander alternation (no `title-*`), line-for-line at :54-55. The
SETTLED-inheritance log line sits at :153-154 (brief cited :153-155 — one-line slack, same
zone, not line-anchored by the brief). `GX_LOGO_BRAND` count = 0 (unlanded — see P8 row).

**3. T6a brief mirror trio @bringup.mk — SHIFTS (string-anchored, lines moved +1, INPUT_OBJS single-line).**
POST-repin `bringup.mk` at HEAD (S5 rows landed in f82e564):
- trio: **:30-32** (not :29-31) — `INPUT       := $(REPO)/host/input` /
  `INPUT_OUT   := $(BUILD_DIR)/input` / `INPUT_OBJS  := $(INPUT_OUT)/input_state.o $(INPUT_OUT)/gen/input_pump_glue.o`
  (INPUT_OBJS is ONE line now — intake had it split across two lines).
- sub-make rule: **:417-418** (not :414-415) — `$(INPUT_OBJS):` +
  `@$(MAKE) --no-print-directory -C $(INPUT) -f input.mk $@` (tab confirmed, `^I`).
- Strings verbatim; grep the TEXT, never trust :29-31/:414-415 (the brief's own law already
  says this — the corrected line numbers are what seat greps should print).

**4. A1–A6 needles on landed text — PASSES-AS-IS (all count==1 at intake-verified lines).**

| # | needle | file | line @HEAD | count | verdict |
|---|---|---|---|---|---|
| A1 | `BRINGUP   := $(REPO)/host/bringup` | gx_dl.mk | :9 | 1 | PASSES-AS-IS |
| A2 | `$(OUT)/gen: \| $(OUT)` | gx_dl.mk | :52 | 1 | PASSES-AS-IS |
| A3 | `\tclang -target $(LINK_TARGET) -o $@ $(LOGOBJS) $(BRINGOBJS) $(FRAMEWORKS)` | gx_dl.mk | :84 | 1 | PASSES-AS-IS |
| A4 | `\tclang -target $(LINK_TARGET) -o $@ $(OUT)/gx_logo_driver_av1.o` | gx_dl.mk | :89 (continuation :90 carries `$(BRINGOBJS) $(FRAMEWORKS)`) | 1 | PASSES-AS-IS |
| A5 | `L6CXXFLAGS := -std=c++17 -g $(COMMON) -I$(BRINGUP) -I$(BRINGUP)/include -I$(GXDIR) -I$(DLDIR) \` | gx_dl.mk | :42 | 1 | PASSES-AS-IS |
| A6 | `void controller_stuff(void) { l6_note(LC_CTRL_STUFF); }` | gx_logo_driver.cpp | :90 (kbd twin :91 unchanged) | 1 | PASSES-AS-IS |

`gx_dl.mk` INPUT refs = 0, `title:` target absent (0), driver `pso_input` refs = 0 — all pre-state holds.

## BK brief (docs/p3-bk-seat-brief-1.md, 731c463; intake 2897ed4)

| # | check | command | expected | observed @HEAD | verdict |
|---|---|---|---|---|---|
| P1 | v8 H4 | `git show HEAD:host/input/include/pso_input.h \| sed -n '69,70p'` | both lines carry `ControllerInputContext *pad` | both lines carry it | PASSES-AS-IS |
| P2 | v9 pin (VP1) | `git show HEAD:host/gx/vi_branch.mk \| grep -n 'DECOMP_SHA :='` | `25:\tDECOMP_SHA := 8369a016f` | `25:DECOMP_SHA  := 8369a016f` (2-space, no tab prefix; value correct) | PASSES-AS-IS (format drift, value exact) |
| P3 | waiver header | `git show HEAD:host/bringup/waiver-header.sha256` | `93f0e5fa…` | `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` | PASSES-AS-IS |
| P4 | v10 successor | `git show HEAD:host/bringup/include/dolphin/mtx/GeoTypes.h \| grep -c 'GC_Mtx'` | ≥1 | 2 | PASSES-AS-IS (probe/battery leg NOT runnable in ZERO-BUILD lane — unverifiable, record only) |
| P5 | a3-fix E1 | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| sed -n '57p'` | `#define RB_CANARY_MAX 8` or higher (R-c landed ⇒ 12) | `#define RB_CANARY_MAX 7` | **NEEDS-REWRITE — STOP branch: row 2 unlanded** |
| P6 | a3-fix E2 | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c '0.4964'` | ≥1 | 0 | **NEEDS-REWRITE — STOP branch: row 2 unlanded** |
| P7 | R-c landed | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'A88C5A36FCE92E31'` | 1 | 0 | **NEEDS-REWRITE — STOP branch: rows 3–5 unlanded** |
| P8 | T3 landed | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` + `grep -c 'CHECK('` hg3_trial_test.cpp | cap 512 + 68 label (67 truth) | cap 256 + 64 | **NEEDS-REWRITE — STOP branch: row 5 unlanded (T3 not landed)** |
| P9 | driver CHECK | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | 42 | 42 | PASSES-AS-IS |
| P10 | RB_CANARY home | `git grep -l 'RB_CANARY' HEAD -- 'host/gx'` | sole hit `host/gx/dl/gx_menu_driver.cpp` | sole hit | PASSES-AS-IS |
| P11 | submodule pin | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | exact | PASSES-AS-IS |
| P12 | preview.sh :54-55 first-lander | `git show HEAD:host/gx/preview/preview.sh \| sed -n '54,55p'` | alternation, no `title-*` | exact first-lander text | PASSES-AS-IS |
| P13 | stop-8 :919 cite re-grep | needle strings verbatim below :919 | every count==1 at re-printed line | all intake §1 needles present at identical lines (:1187/:1220/:1422, :1201, :1210, :1312-1313, :1319, :1696-1697, :1703, :1711, :1736, :1762, :1764) + support :982/:989-990/:1176/:1604-1605/:1756 | PASSES-AS-IS (duty moot — a3-fix unlanded) |

**BK per-brief verdict: NOT SEAT-READY — STOP.** P5–P8 fire the STOP branch (a3-fix, R-c,
T3 all unlanded at snapshot HEAD; only v8+v9+v10 batch landed via f82e564). Corrected inline
commands: P5 → re-run `git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'` at seat
HEAD (expect `RB_CANARY_MAX ≥ 8`, GO-branch); P6 → expect ≥1 hit of `0.4964`; P7 → expect
count 1 of `A88C5A36FCE92E31`; P8 → expect `g9_log[512]` + 68 label. P12 first-lander branch
remains authored-and-exact. No typing, no hunk paste; seat emits stop-datum only.

## T6a brief (docs/p3-t6a-seat-brief-1.md, 9d68c8e/fe104dc; intake 69aa327)

| # | check | command | expected | observed @HEAD | verdict |
|---|---|---|---|---|---|
| P1 | v8 H4 | `git show HEAD:host/input/include/pso_input.h \| sed -n '69,70p'` | both lines carry `ControllerInputContext *pad` | both lines carry it | PASSES-AS-IS |
| P2 | waiver header | `git show HEAD:host/bringup/waiver-header.sha256` | `93f0e5fa…` | `93f0e5fa…` | PASSES-AS-IS |
| P3 | v10 successor | `git show HEAD:host/bringup/include/dolphin/mtx/GeoTypes.h \| grep -c 'GC_Mtx'` | ≥1 | 2 | PASSES-AS-IS (probe/battery leg NOT runnable in ZERO-BUILD lane) |
| P4 | a3-fix + R-c | `git show HEAD:host/gx/dl/gx_menu_driver.cpp \| grep -c 'A88C5A36FCE92E31'` | 1 | 0 | **NEEDS-REWRITE — STOP branch: rows 3–5 unlanded** |
| P5 | T3 landed | `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` | 68 label (67 truth) | 64 | **NEEDS-REWRITE — STOP branch (64 ⇒ T3 absent)** |
| P6 | seam witness | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` | cap 512 | cap 256 | **NEEDS-REWRITE — STOP-with-datum (contradicts P5)** |
| P7 | driver CHECK | `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'CHECK('` | 42 | 42 | PASSES-AS-IS |
| P8 | brand-knob landed | `git show HEAD:host/gx/preview/preview.sh \| grep -c 'GX_LOGO_BRAND'` | ≥1 | 0 | **NEEDS-REWRITE — STOP branch: row 6 unlanded (serialization law binds)** |
| P9 | A1–A6 needles | per §4 table, `grep -cF` | all count==1 (line numbers re-printed) | all count==1 at :9/:52/:84/:89/:42/:90 (see critical-specific #4) | PASSES-AS-IS |
| P10 | landed-diff stop-3 duty | `git log --name-only 2897ed4..HEAD -- host/gx/dl/gx_dl.mk host/gx/dl/gx_logo_driver.cpp` | diff names NEITHER file | only `host/bringup/bringup.mk` in band (f82e564); zero edits to the two files | PASSES-AS-IS |
| P11 | mirror trio | `grep -n 'INPUT       :='` ; `grep -n 'INPUT_OUT   :='` ; `grep -n 'INPUT_OBJS'` ; `grep -n 'no-print-directory'` | trio present VERBATIM | present VERBATIM at **:30-32** + sub-make rule **:417-418** (tabs preserved) | **SHIFTS — lines moved +1; strings verbatim; corrected line numbers: :30/:31/:32 and :417-418** |
| P12 | zero pump-flip sites | `git grep -n 'pso_input_pump_live' HEAD -- host/gx` | count 0 | 0 | PASSES-AS-IS |
| P13 | link-scope pre-state | `git show HEAD:host/gx/dl/gx_dl.mk \| grep -c 'INPUT'` / `grep -c 'title:'` / `git show HEAD:host/gx/dl/gx_logo_driver.cpp \| grep -c 'pso_input'` | 0 / 0 / 0 | 0 / 0 / 0 | PASSES-AS-IS |
| P14 | submodule pin | `git ls-tree HEAD external/pso-decomp` | `8369a016f5f2ca900945c77e2c43a31989e13975` | exact | PASSES-AS-IS |

**T6a per-brief verdict: NOT SEAT-READY — STOP.** P4/P5/P6/P8 fire the STOP branch (R-c, T3,
brand-knob all unlanded at snapshot HEAD). P11 SHIFTS (corrected lines :30-32/:417-418,
string-anchored law already authored in the brief — the corrected numbers are for seat-grep
print-out). P9 A1–A6 and P10 diff-check are the two rows that fully PASS and survive the
stop-datum commit.

## Bottom line

Both mid-ladder briefs are **NOT seat-ready at 4cdf20b**: the combined v8+v9+v10 batch
(f82e564, waiver 93f0e5fa, GeoTypes GC_Mtx=2, hg3-era seam untouched, driver 42/menu-14-not-landed)
landed, but every predecessor row between the batch and T6a/BK (a3-fix, R-c, T2, T3, brand-knob)
is absent. Corrected inline commands per row above; no typing, no hunk paste, no pin edits.
The v8 linked-probe GREEN + battery legs of P4 (BK) and P3 (T6a) are unverifiable in this
ZERO-BUILD lane and are recorded as such — they require a build event.

*Claims==stat: docs/p3-bk-t6a-post-land-anchors-1.md*
