# P3-T4CLEARED-ERRATA-1 — consolidated errata stamp: stale T4-HOLD rows across landed docs after `718b545` (T4-synth presheet-2 CLEARED), plus T9a/T9b card-coverage pointers and current T4/T5/T9a/T9b truth table (2026-12-01)

Docs-only, zero-build, own-path (this file alone; stale docs NOT edited — their zones/lanes
may conflict; this stamp is the pointer). Repo HEAD `ca63288` verified same-turn
(`git log --oneline`); all four authority commits re-verified as ancestors this turn:
`718b545` (p3-t4-synth-presheet-2, T4 HOLD CLEARED), `f693125`+`457a1a7` (p3-t9a-intake-1,
GO card + drift disclosure), `85f0124` (p3-t9b-intake-1, banked HOLD-ungated), `9e752df`
(p3-t5-presheet-1, PREREQ-only). Submodule gitlink `8369a016f` untouched; line cites below
read `git show HEAD:<path>` / working tree (docs clean per `git status --short` — none of
the five cited docs modified). Discipline: no -A, no amend, no push, no kanban; disc paths
never printed; local_assets path-class only; Scott Lowry identity.

## 1. Authority verdict (quoted, `docs/p3-t4-synth-presheet-2.md` @HEAD)

- `:19-20`: "SUPERSEDES only: T4 §1 STALE-PIN status (resolved here) and the link-surface-audit T4 HOLD row (CLEARED)."
- `:96-97` (§1 verdict, exact): "**VERDICT: T4 HOLD (link-audit "conditional re-anchor + pixel gates") — era re-anchor condition CLEARED at `8369a016f`.**"
- `:198` (§5): "**SEAT-READY: YES — at current pin `8369a016f`.**"
- Scope note: the CLEARED verdict covers the era re-anchor half of the HOLD; the era-pixel/footage
  (owner-supply) half was "never a T4-paper blocker (bytes-gated, t45 §2)" (`:98-99`) and STAYS
  gated on supply (0/12 arrivals, `78eacf8` §SUPPLY-CURRENT).

## 2. Stale rows, per doc (quote + line cite + correction + SUPERSEDED-BY)

### (a) docs/p3-link-surface-audit-1.md
1. **L46** (p3-t4-presheet-1 row), verdict cell verbatim: `HOLD (conditional re-anchor + pixel gates)`
   — **Corrected:** era re-anchor condition CLEARED at `8369a016f` (all SG-1 tip ranges
   byte/verbatim re-anchored, zero unmapped needles); pixel half never paper-blocking. Row's
   "ALL re-anchored object-level @tip in-sheet" prose already anticipated; the HOLD verdict cell
   is the stale token. — **SUPERSEDED-BY:** `718b545` docs/p3-t4-synth-presheet-2.md §1 verdict `:96-97`.
2. **L75-76** ("Stale-path HOLD list"), item verbatim: `T4 conditional needle re-anchor directive;`
   — **Corrected:** discharged — directive executed and adjudicated machine-first at tip.
   (brand-knob and t9a items in same list stand.) — **SUPERSEDED-BY:** `718b545` §1.

### (b) docs/p3-t45b-intake-1.md
3. **L8** verbatim: `p3-link-surface-audit-1 (T4 = HOLD row: conditional re-anchor + pixel gates)`
   — **Corrected:** that HOLD row is CLEARED at tip (era half); cite is now historical. — **SUPERSEDED-BY:** `718b545` `:19-20`.
4. **L10-11** verbatim: `**Link-surface HOLD honored: this card types the synth-walkable subset only; every era-pixel/footage/genuine leg stays owner-supply gated.**`
   — **Corrected:** second half stands (supply gating unchanged); "Link-surface HOLD honored"
   framing is stale — the correct reason to type synth-only is the supply gate, not an era
   re-anchor HOLD. — **SUPERSEDED-BY:** `718b545` §1 (`:96-99`).
5. **L57** (stop-4) verbatim core: `old-pin `6b38b53837` cites are STALE-PIN (link-surface T4 HOLD row); drifted range without mapped twin ⇒ STOP that slice only, pin-flag receipt.`
   — **Corrected:** STALE-PIN fact still true (old-pin cites remain old-pin), but "drifted range
   without mapped twin ⇒ STOP" cannot fire on paper: every mapped twin now exists, typed — tip
   tables `:56-78`/`:102-149`/`:152-199`, tiles `:36-45`, filename `:203-205`, wave
   `TTitleMenu :54-55` VERBATIM; seat MUST re-extract at seat HEAD per its own stop-3 law.
   — **SUPERSEDED-BY:** `718b545` §1.1 (`:47`+) + §5 stop-4 carry (`:180`: "SG-1 era re-anchor — DISCHARGED by §1, seat still re-extracts").

### (c) docs/p3-morning-pack-1.md
6. **L303** (§8 FINAL QUEUE row 8) verbatim: `| 8 | **T4-synth-subset** | t4 presheet + `docs/p3-t45-intake-1.md` `bfa03cd` §2 | 3 / 4 | landable = SG-1/2/3/5 + T4b R1/2/3/5 + HOLD-a3 loud-SKIP + E1 build; era-pixel/footage legs stay owner-supply gated | intake hg3 re-grep governs (C4); k4 TBC — pin at landing receipt |`
   — **Corrected:** the bfa03cd §2 landable SET stands unchanged (presheet-2 re-states same
   11-or-12 enumeration, `:166`); stale part = authority pointer: T4-synth paper now includes
   `718b545` presheet-2 (SEAT-READY YES @`8369a016f`, hunks H-A..H-E string-anchored). "HOLD-a3"
   = a3 pixel loud-SKIP — unrelated to the cleared T4 HOLD, stays. Legacy §1 table L41 row 8
   (`bytes HOLD`) is non-governing per §8's own FINAL-QUEUE status; no edit needed there either.
   — **SUPERSEDED-BY (authority add):** `718b545` §5.

### (d) docs/p3-supply-ask-1.md
7. **L264** (§SUPPLY-CURRENT §C row 8) verbatim: `| 8 | Title structural walk, full pass (synthetic title bytes) | morning-pack §7.4 `34a0c8c` |`
   — **Verified wording before touching:** row claims only "no owner supply needed" — still TRUE
   and unchanged by `718b545` (cleared verdict was era-paper, not supply). Optional strengthening
   (do NOT apply in this lane — pointer only): paper for the walk is now pre-typed
   (presheet-2, SEAT-READY YES), so the walk awaits queue preconditions (v8/v9 land, T2/T3 seats,
   brand-knob first-lander), not more typing. — **SUPERSEDED-BY:** none needed (row current);
   strengthen pointer `718b545` §5.

### Verified-NOT-stale T9x rows (checked this turn, stamped to close the sweep)
- docs/p3-link-surface-audit-1.md **L58** `HOLD (self-guarded; owner ask open)` (t9a-presheet) —
  stands: T9a intake card (`f693125`) carries stop-7 + MUST-NOT `TAdStorySelectGC`/`_802C4748`
  verbatim; owner ask = supply row 4 (0/8 arrivals). Card = `457a1a7`/`f693125`, no errata.
- docs/p3-286flip-1.md **L319-321** "T9b unarms ... discharged" + L321 "286=T9b-only" —
  consistent with `85f0124` §2 PAPER-UNGATED verdict; stands.

## 3. Current truth table — T4 / T5 / T9a / T9b (as of HEAD `ca63288`, all verified same-turn)

| Rung | Verdict | Authority | Blocker |
|---|---|---|---|
| **T4-synth-subset** | SEAT-READY **YES** @pin `8369a016f` — era re-anchor CLEARED, zero unmapped needles; seat TYPEs, not discovers | `718b545` docs/p3-t4-synth-presheet-2.md §1 `:96-97` + §5 `:198` | Queue preconditions only (B1 v8/v9 land + linked-probe GREEN — v8 STOPPED at `9c2bf21` datum; B2 T2/T3 seats landed; B3 brand-knob first-lander needle states; k4 receipt pin) + era-pixel/footage legs remain owner-supply gated (0/12, `78eacf8`) — none era-side |
| **T5-capture** | **PREREQ-only** card — 100% dependent on T4: every runner file (gx_title binary, gx_dl.mk `title:` target, preview title subjects) ABSENT @HEAD; zero hunks typed in T4-owned zone | `9e752df` docs/p3-t5-presheet-1.md §1/§6 | T4-synth seat landed (driver binary) + era-art gate STOP (Title_eng real bytes pending — synth never substitutes) + v8/linked-probe gate |
| **T9a** | Intake card **GO / landed** — typeable, zero discovery; synth-walkable, NO owner supply (§7.4); land = intake +5 | `f693125` + `457a1a7` (drift disclosure) docs/p3-t9a-intake-1.md | Queue line: NOT in §8 rows 1-9 — banked after row 9/10 behind v7/v8+v9 land, T3, 285/286, T6b→T7→T8 (gate chain carries no §8 row; ERRATA-4 §D absolutes-shift grammar); post-v8/post-chain re-grep = disclosed seat duty |
| **T9b** | Card **banked** — **PAPER-UNGATED / CODE-STILL-GATED**, `seat_ready: HOLD` | `85f0124` docs/p3-t9b-intake-1.md §2 `:75-79` | 285flip `229ec69` + 286flip `056129a` are ancestors (paper CLOSED, n286=8) but 286 flip CODE seat outstanding — pump_live==0 @HEAD (`input_state.cpp:41` def) + T8→T9a line; all blockers queue-line, none era-side |

Discipline: zero builds/launches/gens/era reads; submodule untouched @`8369a016f`; 13 dirty v6
files + untracked build/ dirs untouched; stale docs NOT edited (stamp-only lane).
*Claims==stat: docs/p3-t4cleared-errata-1.md (1 file)*
