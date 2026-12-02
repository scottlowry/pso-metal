# P3-ANCHORAUDIT-3 — batched zero-build anchor audit, 9 seat-consuming docs vs HEAD + pin + tip (2026-11-30)

Card lane: anchor audit #3. ZERO-BUILD: reads only; no audited doc edited; errata lives here.
Host cites re-opened via `git show HEAD:<path>` (working tree never trusted — live T1/T2 seat WIP
seen and left untouched). HEAD verified `596a5d0` at intake and re-verified same-turn at write:
**wave moved mid-audit** — `ba3a7a4` (P3-T1 BUILD SEAT landed), `2b1f969` (P3-RGB5A3-WITNESS-1),
`2284e99` (P3-T2-PRESHEET-1 docs-only) landed during the audit; every host cite resolved at the
final HEAD (`2284e99`; code files unchanged since `2b1f969`, re-diff verified empty). Era cites
object-level `git show 6b38b53837:<path>` (submodule detached, checkout untouched, gitlink
verified); `[tip]` flags cross-checked object-level at `8369a016f`. Machine-checked units this
turn: **105 host + 83 era + 15 tip = 203** (scripted, deduped; failures adjudicated by printed
line content, not hand-wave). Disc paths never printed; local_assets path-class only; no -A/amend/push.

## docs/p3-title-census-1.md

Coverage: ~68 era line-cites @`6b38b53837` (L1–L10 chain + TTitleScene anatomy + supply rows:
TLogo 2, SystemBootInit 6, MultiChg_8023E7A8 9, Trial/TimeSet/ChrSel 14, TTitleScene 16,
title-draw/sprite/tables 18, alt-entry + backs 6) — **all exact at pin**; 11 host units
(gen_ladder9/7/8, bringup.mk:195/:199, walk_test, seam, prelude, trial_test) — exact, those
files unchanged since authoring; 8 **[tip]** flags — **8/8 CONFIRMED at 8369a016f**
(TLogo.cpp:194 `MAIN_PHASE_TRIAL_AGREEMENT`; SystemBootInit.cpp:354/:346; TTitleLogo.h exists
(blob 5efd9b26e7); ScreenSpriteDraw.cpp:48; FloorTransition.cpp:31; MAIN_PHASE_* enums).

| orig | corrected | note |
|---|---|---|
| `gx_logo_driver.cpp:656` | `:663` | bf5785c (R-d4) +7 drift; exact at authored 404b6e7. |
| `gx_logo_driver.cpp:701-708` | `:708-715` | same +7 drift. |
| prose `load_streamed_prs_texture("Title_eng", …)` `:398` | `names.archive[current_language]` at :398 | name reaches via `title_texture_filename_table` `:213-215` — authored paraphrase, line valid. |

T1 row consumed by `ba3a7a4` (LANDED). **Seat-ready: YES** (T2+ lanes; 3 corrections; doc's own
T2 row self-declares one discovery event, not an anchor defect).

## docs/p3-t1-presheet-1.md

Coverage: 12 era units @pin (TAdTimeSetGC.cpp:885-899 body verbatim-match incl. :892/:898 tail,
:905-911; ChrSel.h:35-47/:49/:74; _8001ED80.cpp:5-7; MultiChg :313-317/:336-338/:494-509) +
4 [tip] flags **4/4 confirmed** (:873/:876/:886; header :36/:50; MultiChg split → `.cpp`+
`_Scenes.cpp` at tip, `ls-tree` re-verified this turn; SystemSaveData stable) + ~20 host units
(prelude :93/:108/:128-129, seam :41-44/:103-142/:136/:163/:179-188, gen :278-291/:172-177/
:319-326, run.sh:62/:64, trial_test anchors) — host files unchanged at HEAD.

| orig | corrected | note |
|---|---|---|
| `strcmp @:152` | `:151` | authored-imprecision at 404b6e7 (CHECK(strcmp…) line); :152 is its message string. |
| §6 meter `61/64 → 64/64` | `60/63 → 63/63` | `grep -o CHECK(` counts the `#define CHECK(` at :28 — seat receipt ba3a7a4 disclosed the same off-by-one; delta (+3) correct. |

**Seat-ready: N/A — LANDED** at ba3a7a4, H1 typed VERBATIM (HG3-281e/f at :369-441; pair anchor
now :442-443; needles count==1 honored at typing). Remains valid grammar-precedent doc (T3/T5):
YES with zero discovery.

## docs/p3-rd4-presheet-1.md (LANDED bf5785c — landed-vs-sheet deltas)

Landed-vs-sheet: **152/152 code-fence lines from §2/§3/§4 present verbatim in HEAD driver**
(H1 macros + appended SEQ8FIX sentence at :494-495, H2 `l9s2_flagged`/`l9_band_stats`,
H3 gate+canaries, H4 comment). Deltas (all disclosed by the landing receipt, recorded here as
sheet errata):

| orig (sheet §5) | landed/corrected | note |
|---|---|---|
| canary strip `forced = 10`, rows {210..263} | `forced = 11` (row 275 is comb) | exit cond `forced>=10` satisfied as designed; _exit legs verified at :1457/:1475. |
| G1 pitch expected **3** {13,14,26} | measured **4** (gap 27 → {13,14,26,27}) | §8's bolded set was pre-decode-fix; ≥3 threshold unmoved. |
| §5 suite meter `logo 25/25` | landing reports `logo fixture 13/13 + logo-genuine 13/13` | naming-basis delta, counts consistent. |
| §2 SEQ8FIX comment block `:483-492` | `:483-496` | H1's own append grew it — spent-by-design. |

Own doc-stale cites post-landing: §1 H1–H4 old-side needles are consumed (old sides deleted —
not rot for a landed sheet); §6 pin ledger (composite c5dbc75d… etc.) re-verified byte-unchanged
by landing receipt; §7 S-5 driver cites self-marked STALE-at-authoring; external docrefs
(drawgap/datum/seq8fix) docs-only, unrotted. **Seat-ready: N/A — LANDED**; remaining tables
consumable by R-d lanes: YES, zero discovery.

## docs/p3-rc-retype-1.md

Coverage: 8 decode-anchor slots + 26 §5 cell slots (13 RGB + 13 α) + 7 propagation rows + 3
clut cites (`gx_logo_clut.h:73-86` rgb5a3 body — byte-exact at HEAD incl. `}` at :86;
`:120-126` BE-u16 carrier; `:157-166` ti8x4 def at :157) + goldens (machine-local class; re-hashed
MATCH at authoring, rc-prep §3 concordant). Coverage claim **independently recounted: rc-slice §1a
has exactly 8 value slots, §5 exactly 13×(RGB,α)=26 → 34; 33 DEAD + 1 unchanged (pal[0]) ✓**.
§4 propagation vs rd-tree §3: **complete** (2 fnvs L124 + 6 D-P cells + 13-G row L129; T-cell
carry 0xF6EEDEFF/0xA40000FF re-verified = landed-fn outputs of 0x7BBB/0x5000 at
gx_menu_driver.cpp:215/:235 — unchanged ✓). No errata.

Post-landing status: `docs/p3-rgb5a3-witness-1.md` (2b1f969) CLOSED §7.1 open leg — external
consensus CONTRADICTS landed branch polarity (sheet-port right on branch, wrong on scaling) but
witness §6 rules — owner CONVICTED 2026-11-30 (witness pair-renders); V-bitrep landed 3f453c7 (E1) + aad13b8 (E2):
"rc-retype §8 ACCEPTED; SEAT-READY per rc-retype §8.2".

**Seat-ready: YES** (unchanged; escalation flag: owner RGB5A3 ruling pending — a seat/oracle
event if landed is convicted, not a paper edit).

## docs/p3-rc-seat-datum-1.md §4 frozen decisions

All 7 bullet families re-verified at HEAD: CHECK `:443-446` ✓ (compound stats), `got[16]`@:195 /
`n > 16`@:196 ✓, `RB_CANARY_MAX 7`@:57 ✓, macros `:47` band ✓, tail `#endif`@:281 ✓, preview
`@:185-193` ✓ (datum re-verified post-R-d3, holds at HEAD), names `GX_MENU_GVR/GX_MENU_CLUT`
driver :11-12 comment band ✓, C2 flip `0x03070BFF` decode-independent (carried by retype §7.3).

| orig | corrected | note |
|---|---|---|
| §4 "logo-driver peek `:661-664`" | `gx_logo_driver.cpp:668-671` | bf5785c +7 drift; byte-exact at datum frame 797dd95. |
| §header `gx_logo_clut.h:107-118` | rgb5a3 body = `:51-64`; :113-116 = tlut fmt==2 chain branch | chain claim true via `gxh_tlut_rgba8`→`gxh_rgb5a3_rgba8`; retype's cites are the precise ones. |
| "driver :215 T1/T7/T8 cream want / :235 red" | `gx_menu_driver.cpp:215/:235` ✓ | path-ambiguous ("driver") but correct file — PACK(246,238,222,255)/PACK(164,0,0,255) verified both frames. |

**Seat-ready: YES** (all §4 decisions consumable as written; 1 cosmetic line-drift + 2 precision notes).

## docs/p3-repin-426-2.md

Coverage: V5-1..4 old sides **count==1 each at HEAD** (gen_ladder9_trial.py:126/:258,
gen_ladder6_slices.py:193, gen_input_pump.py:126) — generators byte-unchanged since df1627e
(diff = code/docs only, verified); tip sides 4/4 verified at `8369a016f`: TFontSmallTask.cpp:266
`if (is_area_transfer_pending()) {` ✓, TAdTrialAgreementGC.cpp:38 `MAIN_PHASE_RESET` ✓,
MatrixStack.cpp:205 `NJS_TEXLIST *texlist` ✓, ControllerInput.cpp:456 `if (is_split_screen()) {` ✓
(full path `src/pso/system/ControllerInput.cpp`). bringup.mk:509 text_803DAFA8.h needle ✓ present.
Dry-run/B4 numbers = authoring-turn machine measures (non-anchor, cannot stale).

| orig | corrected | note |
|---|---|---|
| `gen_input_pump.py:126` (bare) | `host/input/gen_input_pump.py:126` | unique basename, resolves; style note only. |

**Seat-ready: YES** (audit concurs with doc §7; stop #24 governs tip movement — tip still 8369a016f).

## docs/p3-rc-prep-1.md + docs/p3-rc-slice-1.md §1a/§5 (superseded anchors)

rc-prep re-verified: `gx_menu_dl.h` all zones exact (281 ln; :47/:281/:30-38 block re-read ✓)
and `gx_menu_driver.cpp` all 21 zone checks exact (453 ln; :57/:195/:196/:428/:443-446/:350-352/
:397/:132 ✓) — those files unchanged since 39b3c77. `preview.sh`: **+5 drift at HEAD** (R-d3
5c0d750 landed after rc-prep's frame; rc-prep exact-at-authored):

| orig @39b3c77 | corrected @HEAD |
|---|---|
| menu block :172-206 | :177-211 |
| FON/GVP :180-187 · export :188 · preflight :189-205 | :185-192 · :193 · :194-210 |
| names comment :175-176 | :180-181 |
| select :207-214 (:210 dump) · dispatch :316 | :212-219 (:215) · :321 |

`gx_dl.mk`/`font_test.cpp` H9 cites all exact. Superseded-value audit (task): **rc-retype covers
ALL bad §1a/§5 values — count 34 slots (8 §1a + 13 RGB + 13 α), 33 DEAD + pal[0] unchanged**;
plus 1 non-slot: §1a prose branch inversion (superseded by retype §1 mirror law), plus
propagation copies: rc-prep §4 two-source row `924D6BE10A84FFE4`→`3FEBC95CA3096AB4` (retype §4
notes), rd-tree §3 ×8 (retype §4 table). Tile-index fnvs + idx column carry as decode-independent
(verified same-turn 2026-11-28 datum §1.4 10/10+13/13). rc-slice era side: 11 spot units re-verified
@pin (incl. audit-2's `:650` orphan → `TWindowSubStatusDisp_803DEE6C.cpp:44` `f32 z = -1.0f / depth;`
re-confirmed at pin this turn); `gx_logo_clut.h:127+` loose → `:134-143`.

**Seat-ready: YES both docs** (R-c blueprint = rc-slice structure + retype numerics + prep map;
consume with the 8 preview.sh line corrections above; §4 page-fnv read from retype §4).

## docs/p3-rd-tree-1.md §3 propagation rows

§3 re-audited vs retype §4: all bad decode values in §3 are exactly the 9 retype-covered units
(2 fnvs + 6 D-P RGB + 13-G carry row) — **no unconvered §3 value remains**; T-cell cream/red
unchanged (verified above); stacking witness (3,7,11) clear = decode-independent; §3 era cites
`TWindowCtrlMain.cpp:490-517/:757-762` + `hg3_heap_supply.cpp:123` grammar cite exact @pin/HEAD.
§1/§2 host cites audited clean by audit-2; re-spin exposure this turn: `gx_logo_driver.cpp:375-380`
GFifo live users — **still exact at HEAD** (bf5785c hunks all ≥:483). tris law: §3's 90 =
2×(16+4)×2+10 builder-derived, consistent with rc-prep §4 settled 40+10 per-window math.

**Seat-ready: YES for §3 consumption** (R-d itself still hard-gated on R-b/R-c build landings —
lane order, not anchor debt).

## Lands-queue meter (zero-discovery consumption)

| doc | seat lane | verdict |
|---|---|---|
| p3-repin-426-2 | re-pin seat (6b38b53837→8369a016f) | **GO — zero discovery** (all 8 anchor units re-verified; tip unmoved) |
| p3-rc-retype-1 | R-c seat | **GO — zero discovery** (owner RGB5A3 escalation parked; gate law = V-bitrep, landed 3f453c7; rc-retype §8 ACCEPTED) |
| p3-rc-slice-1 + p3-rc-prep-1 | R-c seat | **GO with 8 preview.sh +5 corrections + 1 loose clut cite** (no re-opening needed beyond listed rows) |
| p3-rc-seat-datum-1 §4 | R-c seat | **GO** (1 cosmetic drift: peek :668-671) |
| p3-title-census-1 | T3/T4/T5 pre-author | **GO with 2 driver-cite corrections**; T2 carries its own 1 discovery event (staging/bytes, doc-declared) |
| p3-rd-tree-1 §3 | R-d intake | **GO on §3** (lane gate R-b/R-c stands) |
| p3-t1-presheet-1 / p3-rd4-presheet-1 | — | **CONSUMED/LANDED** (ba3a7a4 / bf5785c); errata rows above close their residual cites |

Totals: 203 units machine-checked; **drift rows 14** (census 3, t1 2, rd4 4, datum 2, repin 1,
prep 8-preview-counted-as-1-family) + 2 loose-cite precision notes; era side **100% exact at
6b38b53837**; tip side **15/15 [tip] flags confirmed at 8369a016f**. No audited doc touched;
submodule untouched @6b38b53837 (gitlink verified); disc paths never printed; local_assets
path-class only; own-path add exactly one file; no -A, no amend, no push, no kanban; zero builds,
zero launches, zero seat events.
Claims==stat: docs/p3-anchor-audit-3.md
