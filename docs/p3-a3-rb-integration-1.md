# P3-A3-RB-INTEGRATION-1 — a3-fix seat R-b integration checklist: menu wants old→new (pasted), CA-6/CA-7 teeth under V-bitrep, menu-suite 13/13 post-flip intake (zero-build, 2026-12-01)

Pre-type for the a3-fix seat's R-b lane (§2c wants + §5 canaries + E2 suite intake), per
rc-retype §8.2/§8.5 ordering (decoder + menu wants land in a3-fix E1; R-c reseats after).
HEAD `712618b` verified same-turn at write and commit steps. `host/gx/dl/gx_menu_driver.cpp`
**not in the 13-file v6 dirty set** — `git status --porcelain` on the path = empty at HEAD,
all cites read via `git show HEAD:` (453 lines). Submodule gitlink untouched; zero builds;
disc paths never printed; local_assets path-class only; paste-not-recompute law: every
old→new value below is a verbatim paste from `docs/p3-a3-fix-1.md` §2c (mirrored in
`docs/p3-rc-retype-1.md` §8.2), never re-derived from the law.

## 1. Changed menu wants — old→new, per driver line (PASTED from a3-fix §2c)

| driver line | cell (x,y) | role | old (landed, dies) | new (V-BITREP) |
|---|---|---|---|---|
| `:215` | T1 (71,335) | P stem idx3 | `PACK(246,238,222,255)` = `0xF6EEDEFF` | `PACK(187,187,187,255)` = **`0xBBBBBBFF`** |
| `:221` | T7 (115,334) | E stem idx3 | `PACK(246,238,222,255)` = `0xF6EEDEFF` | `PACK(187,187,187,255)` = **`0xBBBBBBFF`** |
| `:222` | T8 (126,335) | P2 stem idx3 | `PACK(246,238,222,255)` = `0xF6EEDEFF` | `PACK(187,187,187,255)` = **`0xBBBBBBFF`** |
| `:233` | CA-7 (84,332) | S tx3 ty2 idx3 | `PACK(246,238,222,255)` = `0xF6EEDEFF` | `PACK(187,187,187,255)` = **`0xBBBBBBFF`** |
| `:234` | CA-7 (89,332) | S tx8 ty2 idx1 | `PACK(0,0,0,255)` = `0x000000FF` | `PACK(0,0,0,0)` = **`0x00000000`** |
| `:235` | CA-7 (95,332) | O tx3 ty2 idx2 | `PACK(164,0,0,255)` = `0xA40000FF` | `PACK(0,0,0,182)` = **`0x000000B6`** |

UNCHANGED wants (a3-fix §2c, verified against HEAD table): `g_want` T2–T6 idx0 white
`0xFFFFFFFF` (5 cells); R-a carried C1 cap `0xFFFFFFFF`, C2 interior `0x000000FF`,
C3 clear `0x03070BFF` (R-a carries UNMOVED — CHECK `:436` scopes only the 8 T cells on
RGB5A3 decode; clear is glClear, decode-independent). CHECK `:436` wording → "8 T cells
(3 gray stems + 5 white)".

**Mirror spot-check (this turn, stdlib python, untouched local_assets GVP bytes,
path-class only):** file fnv `BD4DD1C8E5D4569E` @48 B == f7/RB_GVP_FNV pin (right file);
bank payload @0x10 entries `0xFFFF/0x0000/0x5000/0x7BBB` decode under V-bitrep to
`0xFFFFFFFF / 0x00000000 / 0x000000B6 / 0xBBBBBBFF` — **2 spot-checks + bonus**: idx3
`0xBBBBBBFF` ✓ = §2c paste, idx2 `0x000000B6` ✓ = §2c paste (also idx1 ✓). Full 16-entry
V-bitrep list: `FFFFFFFF 00000000 000000B6 BBBBBBFF 0000006D 777777DB 00000024 00000049
00000000 444444DB DEDEDEFF 111111DB 999999FF 777777B6 3333336D 000000FF` — entry15
`0x8000`→(0,0,0,255) bitrep==floor, matching §2c's "except entry15" note; entries 0+15
collapse to one image (15 distinct of 16) — consistent with §2a "distinct 245" being the
256-entry bank count, not this 16-entry subset; no gate leg uses the 16-entry distinct count.

## 2. Canary teeth under V-bitrep — CA-6/CA-7 re-verified; NO replacement cells needed

Bank restriction: the menu fonts use only idx0–idx3, whose V-bitrep images are **pairwise
distinct** (`FFFFFFFF ≠ 00000000 ≠ 000000B6 ≠ BBBBBBFF`). Page texel indices are geometry/
asset bytes — decode-independent. Therefore ANY old-law ±0 trip (got≠want) survives the
flip: different index ⇒ different packed value under both laws. No white-on-white or
gray-on-gray collapse is possible among these images.

**RB-CA-7** (trip cells `:230-235` (84,89,95)@332, plant = S/O slot-source swap; per
HEAD comments the plant reads: `:233`→red class, `:234`→cream class, `:235`→cream class):

| cell | want (new) | got under plant (new) | bytes differing | trip |
|---|---|---|---|---|
| (84,332) | `0xBBBBBBFF` | `0x000000B6` | R,G,B,A all 4 | ✓ |
| (89,332) | `0x00000000` | `0xBBBBBBFF` | R,G,B,A all 4 | ✓ |
| (95,332) | `0x000000B6` | `0xBBBBBBFF` | R,G,B,A all 4 | ✓ |

3/3 law intact (`:343 trip < 3` → rc=4; green run asserts rc=9 at `:397`).

**RB-CA-6** (trip = ≥3 of T5..T8, `:313-321`; real bytes trip T6/T7/T8 per a6ebb43
disclosure-2): T5 (92,334) stays SILENT under both laws (plant bg = idx0 = want white —
law needs only ≥3); T6 (96,334) want white vs plant non-white idx (R: 255 vs 0, ≥1 byte)
✓; T7/T8 want `0xBBBBBBFF` vs plant white `0xFFFFFFFF` (R,G,B differ) ✓. trip = 3 ✓,
rc=4-if-inert assert at `:318` keeps teeth.

**CH-1** (`:276` got[0]==want[0] → inert): plant got `0x00000000`-class vs new want
`0xBBBBBBFF` → trip preserved (≥1 byte). **CA-A3-2 (new, E1, a3-fix §5):** oldpol T1 print
`0xF6EEDEFF` ≠ new want `0xBBBBBBFF` — the inequality is exactly the tooth; both sides
pinned by §1 paste.

**Residual hazard (non-blocking, first-in-suite):** post-flip wants `:234/:235` carry
α<255 — first α-sensitive ±0 expects in this driver. rb-text §4 modulate law = C_INK
0xFFFFFFFF with **alpha passthrough**, so raw readback should match; if the sampler path
instead composites/fills α (got `…FF` vs want `0x000000B6`), that is a structural
readback-model break → STOP (see §6), NOT a retype.

**Cosmetic:** `:229/:233-235/:215/:221/:222` comments say "cream/red/black" and `:347`
stderr says "cream/red cells" — non-asserted prose (spawn_canary `:375` strstrs only
"RB-CA-7 TRIPPED"), E1 may reword; zero teeth depend on it.

## 3. Menu suite post-flip intake — 13/13 cell list with expects

Roster = R-a's 9 + R-b's 4 (a6ebb43 gate law). Post-flip expectation per leg:

| # | leg | driver site | post-flip expect |
|---|---|---|---|
| 1 | CA-1 stream-past-end rc=3 | `:387` | UNCHANGED (decoder grammar, decode-free) |
| 2 | CA-2 unhandled cmd 0xac rc=3 | `:388` | UNCHANGED |
| 3 | CA-3 DL alignment rc=3 | `:393` | UNCHANGED |
| 4 | CH-1 reorder rc=9 | `:394` | UNCHANGED (teeth §2) |
| 5 | CH-2 0x98 swallow rc=9 | `:395` | UNCHANGED (stats-only leg) |
| 6 | RB-CA-6 advance-swap rc=9 | `:396` | UNCHANGED (teeth §2) |
| 7 | RB-CA-7 slot-source rc=9 | `:397` | UNCHANGED (teeth §2) |
| 8 | LIST-A builder==concrete (352 B) | `:417` | UNCHANGED (word table) |
| 9 | LIST-B builder==concrete (128 B) | `:419` | UNCHANGED |
| 10 | LIST-B-STR builder==concrete (512 B) | `:426` | UNCHANGED |
| 11 | CI4 page fnv == `0x718A773131A3473D` | `:428` | UNCHANGED — fnv over RAW index bytes (`g_ci4_page`), expand to `g_font_rgba` happens after; decode-independent |
| 12 | ±0 readback 11/11 | `:435-436` | PASS only after §1's 6 retypes; per-cell expects: T1/T7/T8 `0xBBBBBBFF`, T2–T6 + C1 `0xFFFFFFFF`, C2 `0x000000FF`, C3 `0x03070BFF` (CA-7 trio per §1 via their own legs, not this sample set) |
| 13 | stats law | `:443-446` | UNCHANGED: vtxdesc==3, dl_calls==2, clrpos==0, tris==20, verts==40, presented==1, verify==0 |

**Stats law-free: VERIFIED by read** — every count derives from stream geometry only
(vtxdesc_cmds = 3 descriptor sets; tris 20 = fan 2 + bands 8 + 5 quads×2; verts 40 = 6 w/v
× 20 quad-verts… fixed vertex counts in the concrete lists), no color/decode input touches
any stat. a3-fix §4 STAYS row "geometry/walk/structure" agrees.

Standalone band (a6ebb43 grammar): canaries 1..7 → rc 3,3,3,9,9,9,9; post-E1 add id 8 → 9.
Bogus id above band → rc=2 (`:350-352`, data-driven on `RB_CANARY_MAX`): with max=8 after
E1, bogus 9 still rc=2 ✓.

## 4. RB_CANARY_MAX → 12 note (rc-retype §8.2 / GO-4)

Current: `#define RB_CANARY_MAX 7` @ driver `:57` (rc-prep:141 flagged it as "new shared
line the plan never mapped"). a3-fix §5 CA-A3-2 clause: "11→12 **if fix precedes R-c** else
reuse slot"; rc-retype §8.3 GO-4 elects **11→12** because §8.5 orders fix (E1+E2) BEFORE
R-c. Consequence: at E1 the roster is still 1..7, so CA-A3-2 takes **id 8** (`:57` 7→8);
R-c's planned CA-R1..4 (ids 8–11 per rc-prep §1 H6 map) **shift to ids 9–12**, and R-c
lands the final `RB_CANARY_MAX` **12** — the "11→12" delta expressed against R-c's planned
end-state. Ids shifting: CA-R1 8→9, CA-R2 9→10, CA-R3 10→11, CA-R4 11→12. The "else reuse
slot" branch (max stays 11) is dead per §8.5.

## 5. Handoff rows — a3-fix seat E2 (and E1 needle inventory for disjointness)

**E1 (a3-fix types; R-b surface):** `gx_menu_driver.cpp` `:57` (7→8), `:215` `:221` `:222`
`:233` `:234` `:235` (6 PACK lines = a3-fix §4 "6 menu PACK lines" count, re-verified
line-by-line against HEAD), new canary case 8 before `:350` default, one spawn line after
`:397`, `:436` CHECK wording. `gx_logo_clut.h` §1 (body `:51-64`, `:249-250` oldpol
retarget, `:44-50`/`:113-115` comments). Doc retypes per a3-fix §4: rd-tree §3 T-cell carry
rows, rc-prep §4 page-fnv cite, seq9 §7 rows. **Flag (doc-level, non-blocking):** a3-fix
§2c's rd-tree sub-count "3×cream + red + 4×white, 4 of 8 move" does not reconcile with
HEAD driver tables (T cells = 3 cream + 5 white; trio = cream+black+red) — E1's rd-tree §3
retype should machine-count against the driver at seat.

**E2 rows (this checklist's intake):**
1. Menu suite run: 13/13 green per §3 table (only legs 12's values move; 12 legs
   byte-identical to pre-flip).
2. Standalone canary roster 1..8 → rc 3,3,3,9,9,9,9 + 9 at id 8 (CA-A3-2 must print
   REJECTED-class per a3-fix §5 U3 grammar); bogus 9 → rc=2.
3. Alpha-passthrough confirmation on §12's `0x00000000`/`0x000000B6` reads (§2 hazard).
4. L7-P4 band re-derivation lands E2 (RC-L7P4-1 chose keep-0.500 re-derived as
   owner-board-tile-pair midpoint 0.4964, comment-only diff `gx_logo_driver.cpp:919`);
   E2 predicted prints TI 0.2625 / CANARY 0.6851 (4dp); margin flip ⇒ a3-fix STOP-3.
5. Preview pair regen `/tmp/a3_pair` per a3-fix §6 (machine-local, never committed).
6. run.sh full green + frames exit regime 37/37 (logo driver unregressed).

**Disjointness:** this file adds exactly 1 path (`docs/p3-a3-rb-integration-1.md`); no
overlap with a3-fix's §files (clut.h / menu driver / logo driver / rd-tree / rc-prep / seq9
/ rb-text lane-owned rows). 13-file v6 dirty set never read, never touched.

## 6. Stops

1. Any §1 new value ≠ a3-fix §2c/§8.2 paste at seat ⇒ sheet-vs-seat derivation break (no
   recompute, stop).
2. Any §3 leg other than #12 changes verdict byte-class (builder/fnv/stats legs must be
   byte-identical) ⇒ §4-STAYS violated, a3-fix STOP-4 class, revert.
3. RB-CA-6 trip < 3 or RB-CA-7 trip < 3 under V-bitrep ⇒ injectivity proof in §2 wrong ⇒
   re-select trip cells from the §1 bank table (candidates: any idx0-vs-idx3 pair, 3 bytes
   differ) — escalate, never relax the 3/3 or ≥3 laws.
4. ±0 MISMATCH with got α=255 where want α<255 ⇒ sampler composites alpha ⇒ structural
   readback-model break beyond polarity, stop (E1 does not proceed to anchor retype).
5. Any edit required outside E1's needle list (`:57`, 6 PACK lines, case-8 insertion,
   spawn line, `:436` wording) ⇒ a3-fix STOP-6 grammar, re-plan.
6. Driver found dirty in worktree (lane collision with v6 set or another seat) ⇒ stop.

Discipline: zero builds/launches; stdlib python on untouched local_assets bytes,
path-class + hashes only; disc paths never printed; committed reads via `git show`;
submodule gitlink untouched; no -A/amend/push; no kanban; Scott Lowry identity; own-path
add exactly 1 file.
*Claims==stat: docs/p3-a3-rb-integration-1.md*

## 7. Drift disclosure (P3-A3-RB-INTEGRATION-1 ADDENDUM, own-path append-only, ZERO-BUILD)

Honest correction per 712618b/63c9ca6/87a7973 precedent (amend forbidden): the commit-step
receipt (3ba229c) claimed "HEAD 712618b verified same-turn write+commit steps" but the
commit-step rev-parse was `87a7973` — wave moved mid-turn. Band 712618b..87a7973 =
meter-ledger-1 (31e274d), seq8-restamp (991c27f), 285flip (229ec69), a3-l7p4-errata
(9da9c24), morning-pack §7 intake-fill/addendum (7ba6bf5, 87a7973): `git diff --name-only`
on the band = **zero non-docs files**; driver, gx_logo_clut.h, rc-retype, rb-text, rd-tree
UNTOUCHED — every §1-§6 cite holds. `docs/p3-a3-fix-1.md` received append-only ERRATA
(9da9c24) at §4 :192 only — 0 deletions verified this step; my paste sources §2c/§8.2 are
above/outside that row and byte-unchanged. Cross-check: §5 row E2-4 was already typed to
the corrected L7-P4 state (keep-0.500 midpoint 0.4964, TI 0.2625 / CANARY 0.6851,
STOP-3 NO-FIRE prediction) — coherent with 9da9c24, no §2/§3/§5 restatement owed. Second
slip: §6 stop-1's "STOP-3" reference in §5-E2-4 reads as fire-condition only; authority is
now a3-fix §4 :192 restated row (STABLE / NO-FIRE unless >0.005 deviation arms stop-1).
Meter cross-note: meter-ledger-1 §1 counts "R-c menu 13->14" — my §3 roster is the R-b
current 13/13 (leg 14/CA ids 8-12 arrive at R-c, §4), no conflict.
*Claims==stat: docs/p3-a3-rb-integration-1.md*
