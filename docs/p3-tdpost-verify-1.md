# P3-TDPOST-VERIFY-1 — post-T3 gate-row verification of P3-T3-SEAT-1 (eb8affe), docs only, ZERO-BUILD, 2026-12-02

Lane E16 (easy). Re-runs EACH gate claim the integrator T3 landing commit makes in its message as a raw
anchored command against committed HEAD. The T3 seat resolves via `git log -1 --grep='^P3-T3-SEAT-1'`
= `eb8affe6d4f2f5db0f2394ad9ef60cb45bf10ea8` (subject + full message re-read same-turn).

Repo HEAD `3af3d97e5d89de763e729e86452f72586fcad376` at WRITE (`git rev-parse HEAD`); commit-step HEAD
re-resolved same-turn at commit = `21e71d9a5221fb2d3ac95f2f0eea6b5b8da3431f` (a sibling docs lane landed
concurrently — HEAD drift under sibling lanes, NOT a code-anchor line-delta; no era cite touched). Submodule
`external/pso-decomp` gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` same-turn
(`git ls-tree HEAD external/pso-decomp`) — the submodule working tree is checked out AT that exact pin, so
era frontend cites were read read-only (`grep -nF` under `external/pso-decomp/src/...`), checkout never
changed. Zero builds, zero launches, zero disc reads; working tree host/ never read/staged/touched as
source (only `git show HEAD:` / `git grep HEAD` of committed content); own-path add exactly this one file;
no -A, no amend, no push, no kanban; disc paths never printed; local_assets path-class only; Scott Lowry
identity.

## 1. T3 landing gate-claims — re-run at committed HEAD

Commit `eb8affe` message gate claims, each re-executed as an anchored command (EXPECTED = claim value,
OBSERVED = live count/line @HEAD `3af3d97`).

| # | claim (from eb8affe msg) | command | EXPECTED | OBSERVED @HEAD | verdict |
|---|--------------------------|---------|----------|----------------|---------|
| 1 | hg3 label grep 68 | `git grep -c 'CHECK(' HEAD -- host/bringup/hg3_trial_test.cpp` | 68 | 68 | MET |
| 2 | truth grep 67 | label − macro-def `#define CHECK` @:28 | 67 | 67 (68 − 1) | MET |
| 3 | g9_log seam 512 | `git grep -n 'g9_log' HEAD -- host/bringup/hg3_trial_seam.cpp` | 512 | `g9_log[512]` @:28, guard @:29, prelude extern @:255 | MET |
| 4 | g9_log 256 residual 0 | residual `g9_log[256` / `[256]` grep across host/bringup | 0 | 0 (no residual 256 array ref) | MET |
| 5 | waiver sha head-8 | `git show HEAD:host/bringup/waiver-header.sha256 \| cut -c1-8` | 93f0e5fa | 93f0e5fa (also 93f0e5fa @ HEAD~8 = 8767f66) | MET |
| 6 | gitlink ls-tree | `git ls-tree HEAD external/pso-decomp` | 8369a016f | 8369a016f5f2ca900945c77e2c43a31989e13975 | MET |
| 7 | T-d block presence | `git grep -cF 'HG3-282/S16 T3 golden' HEAD -- host/bringup/*` | 1 | 1 (@hg3_trial_test.cpp) | MET |
| 8 | owner-swap needles | `git grep -cF 'owner == tl_clipout' HEAD -- host/bringup/*` | 2 | 2 (@:475, @:495) | MET |
| 9 | unk_1C residual 0 | `git grep -c 'unk_1C' HEAD -- host/bringup/*` | 0 | 0 (no unk_1C token at HEAD) | MET |
| 10 | E5(b) citations in td-presheet | `git grep -n 'E5(b)' HEAD -- docs/p3-td-presheet-1.md` | present | 3 hits (:24, :38, :120) | MET |

Row 2 (truth) is derived from row 1 by the documented meter method (T2 audit `92546f0`: label = `grep -c
CHECK(` incl. the single `#define CHECK` macro def @:28, truth = real invocations = label − 1). The macro
def is exactly one line, so truth = 68 − 1 = 67.

## 2. Sibling needle-notes — re-verify from docs/p3-t9c-staleness-2.md

Two citation shorthands carried by the sibling staleness-2 doc; confirmed/refuted at the pinned era tree
(`external/pso-decomp` @ `8369a016f`, read-only).

| # | needle-note (from staleness-2) | command | EXPECTED | OBSERVED | verdict |
|---|--------------------------------|---------|----------|----------|---------|
| 11 | TitleGC `layer > 0xB` line cite | `grep -nF 'layer > 0xB' external/pso-decomp/src/pso/ui/frontend/TAdTitleGC.cpp` | present | `set_draw_texture_and_color(layer > 0xB, color)` @:137 (staleness-2 cited :136) | MET — needle present; line-cite shorthand (cite :136 vs actual :137) |
| 12 | DrawLine `RelocatedFile` param shorthand | `grep -nF 'RelocatedFile' external/pso-decomp/src/pso/ui/frontend/TAdDrawLineCtrl.cpp` | present | `new RelocatedFile(draw_line_task_resource_path, 0x4800)` @:145 (staleness-2 cited range :144–150) | MET — needle present; param-name shorthand |

Both needle-notes are whitespace/param-name/line-cite shorthands that resolve to the cited line+function;
neither is a code-anchor line-delta.

## 3. README-DRIFT (Universal Lane Law §14)

E16 verifies seat-landing + meter-flip claims (hg3 68/67, g9_log 512, T3 `eb8affe`, waiver, gitlink, chain)
that are also README status-face claims. README re-checked at HEAD `21e71d9`:

- README status face reconciled IN PLACE at `a4ae926` (P3-PUBLIC-STATUS-4), not append-stamped.
- Every E16-verified fact matches the README face: T3 seat `eb8affe`, hg3 meter **68/67**, `g9_log` 512,
  waiver `93f0e5fa`, era pin `8369a016f` HELD, chain `BK (armed) → T6a → T4-synth → T5-capture → owner eyeball`.
- **README-DRIFT: NONE** — no false claim for any verified fact. Integrator owns any README fix; lane
  never edits README (brief does not name it).

## 4. Totals

- Gate-claims: MATCH 10 / DEVIATION 0.
- Needle-notes: MATCH 2 / DEVIATION 0.
- **Grand total: MATCH 12 / DEVIATION 0 / GAP 0.**

## 5. Verdict

**P3-TDPOST-VERIFY-1 — all 10 T3 landing gate-rows MET and both sibling needle-notes confirmed at HEAD
(`21e71d9`); gitlink `8369a016f` held, waiver `93f0e5fa` stable across the head-8 window, README no-drift.
0 GAP. Doc-only recheck; no fixes.**

*Claims==stat: docs/p3-tdpost-verify-1.md*
