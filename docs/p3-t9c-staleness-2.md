# P3-T9C-STALENESS-2 — T9c pre-sheet code-anchor re-verify, episode/mode-select draw rung (docs only, ZERO-BUILD, 2026-12-02)

Repo HEAD `152d4dfd999ba50c3fdd9e044ec01db16f0801aa` at write (`git rev-parse HEAD`); commit-step HEAD
re-resolved same-turn at commit (HEAD moves under sibling lanes — see commit message). Submodule
`external/pso-decomp` gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` same-turn
(`git ls-tree HEAD external/pso-decomp`) — checkout untouched, era reads object-level only
(`git show 8369a016f:<path>` via the submodule's own object store). Zero builds, zero launches,
zero disc reads; working tree never read as source (`git status --short` shows the six quarantined
`host/bringup/*_trial*`/`*seam*`/`*prelude*` payload files + `build/**`/`scratch/` siblings, all left
untouched; their committed content was NOT read — only `git show HEAD:` of the two source docs and
pin-level era frontend cites); all cited shas merge-base --is-ancestor YES same-turn; own-path add
exactly this one file; no -A, no amend, no push, no kanban; disc paths never printed; local_assets
path-class only; Scott Lowry identity.

**Subject:** `docs/p3-t9c-staleness-1.md` (bba9fee-era recheck of `docs/p3-t9c-presheet-1.md`, 4cdf20b) —
re-verify every quoted **code anchor (file:line + needle string)** against live HEAD. Era source cites
resolve inside the submodule, whose gitlink is UNCHANGED @ `8369a016f` since staleness-1, so the era
frontend tree is pin-stable; every anchor below was re-grep'd at the pin via `git show 8369a016f:<path>`
plus `grep -cF`. METAL-side cites (meter-ledger) grep'd at `git show HEAD:docs/p3-meter-ledger-1.md`.
This is a doc-only recheck; neither source doc was modified (sibling-owned).

## 1. Code-anchor re-verify table (file:line + needle → live HEAD)

| anchor (file:line) | needle | OBSERVED @HEAD | expected | verdict |
|---|---|---|---|---|
| `TAdBackTxtGC.cpp:45-59` | `frame >= 0xE` (15-f cycle wrap) | 1 (@:54) | ≥1 | HOLDS |
| `TAdRayGC.cpp:82-85` | `frames > 0x1F` → `queue_destruction` | 1 (@:82) | ≥1 | HOLDS |
| `TAdTitleGC.cpp:136` | `set_draw_texture_and_color(layer > 0xB, color)` (banner ⇒ tex 0) | 1 (@:137) | ≥1 | HOLDS (needle-note: @:137) |
| `TAdSelectCurGC.cpp:222-232` | `load_select_cursor_texture` | 2 (comment @:113 + def @:222) | ≥1 def | HOLDS |
| `TAdSelectCurGC.cpp:41-75,:125-192` | `confirmation` flag / idle/confirmed states | 9 | present | HOLDS |
| `TAdDrawLineCtrl.cpp:144-150` | `RelocatedFile(draw_line_task_resource_path, 0x4800)` (N4 data blob) | 1 (@:145) | ≥1 | HOLDS (needle-note: param-name) |
| `TAdDrawLineCtrl.cpp:160-165` | `create_draw_line_ctrl` NULL-law (`draw_line_task_data != NULL` guard) | 1 | ≥1 | HOLDS |
| `TAdMultiChgGameModeGC_Scenes.cpp:103` | `game_mode_select_scene_callbacks[23]` (roster) | 1 (@:103) | ≥1 | HOLDS |
| `TAdMultiChgGameModeGC_Scenes.cpp:126` | `load_draw_line_task_resource` | 1 | ≥1 | HOLDS |
| `TitleBackground.cpp:21-32` | `draw_title_background_layer` (M1 ctor) | 1 | ≥1 | HOLDS |
| `docs/p3-meter-ledger-1.md` (METAL HEAD) | `grep -ciE 't9c|modesel'` | 0 | 0 | HOLDS |

All 11 re-verified code anchors HOLDS. Era frontend is pin-stable (gitlink unchanged @ `8369a016f`);
the two needle-notes are whitespace/param-name shorthands that resolve to the cited line+function, not
line-deltas.

## 2. Deviations vs staleness-1 (not code-anchor line-deltas; noted for the record)

| item | staleness-1 (bba9fee-era) | live HEAD (`152d4dfd`) | note |
|---|---|---|---|
| Repo HEAD sha | `bba9fee` | `152d4dfd999ba50c3fdd9e044ec01db16f0801aa` | HEAD drift from sibling-lane commits; NOT a code-anchor line-delta; no era cite touched |
| submodule gitlink | `8369a016f` | `8369a016f` | HOLDS (unchanged) |
| a3-fix condition clause (staleness-1 rows 9, 20) | a3-fix LANDED (E1 3f453c7 + E2 aad13b8) | a3-fix still landed | unchanged since staleness-1; genuine-color legs gated by 8 supply arrivals + footage, not by the a3-fix condition |
| T9c gate (consolidate §6) | a3-fix ✓; 8 supply arrivals ✗ (0/8); footage ✗; G-1 pre-authorized but T9c's | unchanged | SEAT-TIME-DUE — T9c NOT dispatchable; HEAD does not contradict |
| naming wall (census §0/§5) | `TAdStorySelectGC` (mode 4) vs `TAdSelectGameModeGC` (mode 5) undecided | undecided | SEAT-TIME-DUE — footage §5 still open; HEAD does not contradict |

No code-anchor row flipped HOLDS→STALE. The only staleness-1 STALE rows (1 = HEAD-sha drift, 6 = file-name
needle, 9 + 20 = a3-fix-landed clause) are either HEAD-sha drift or already-resolved file-name/condition
notes; none is a new code-anchor line-delta at this HEAD.

## 3. DEFINITION-PENDING / SEAT-TIME-DUE (stayed PENDING — HEAD does not contradict)

- **0/8 genuine mode-select supply staged** — local_assets read as path-class only (contents never read per
  law); stays PENDING, HEAD does not contradict.
- **Footage §5 naming wall** — stays SEAT-TIME-DUE.
- **T9a/T9b chain not landed** (P3/P4/P5 queue-line preconditions) — stays SEAT-TIME-DUE.

## 4. Verdict

**T9C-STALENESS-2 — 0 NEW STALE code-anchor rows; 11/11 re-verified era + METAL anchors HOLDS at HEAD
(`152d4dfd`); submodule gitlink pin-stable @ `8369a016f`; 2 needle-notes (TitleGC `layer > 0xB` @:137 vs
cited :136; DrawLine `RelocatedFile(...,0x4800)` param-name shorthand); meter-ledger t9c/modesel = 0 HOLDS.
No fixes; doc-only recheck.** The presheet structural skeleton (§1 supply-gate table, §2 zero-supply/HARD-GATED
split, §3 meter grammar, §4 stop set, §5 verdict) survives intact at live HEAD — every anchor resolves to its
cited line+function.

*Claims==stat: docs/p3-t9c-staleness-2.md*
