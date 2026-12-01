# P3-ANCHORAUDIT-1 — zero-build host-anchor audit, 8 spec/recipe docs vs HEAD (2026-11-28)

Card `t_anchoraudit`. ZERO-BUILD: reads only — every host cite re-opened via `git show HEAD:<path>`
at HEAD `765c4669794c48f0ec4b7fe1ac250218a7a74606`; submodule READ-ONLY @`6b38b53837`
(object-level `ls-tree`/`show` only, e8000a1d9 also read fetch-only from the submodule store;
checkout never touched, verified detached clean). Own-path add, no `-A`/amend/push, board
untouched, disc paths never printed. The 8 audited docs are receipt docs — NONE edited; errata
lives here only.

Method: scripted extraction of every `file:line` / `:line`-continuation host cite (path resolved
against `git ls-tree -r HEAD`, basename-unique), then per-cite window read of HEAD content vs the
doc's claimed fact; continuation cites whose prose points at era files (e.g. "era `:149`")
classified era-pin, not host. Era cites at pinned shas (`6b38b53837`, `e8000a1d9`) are immutable
by design — out of drift scope, spot-consistency-checked only where a doc claims a host fact.

Anchor-drift context honored: `font_test.cpp` +203 at `79c8f27` lands BELOW line 1131 (all F3/F6/
F7 cites ≤1131 verified unmoved); `32074bc` L9-S2/S3 touched no cited ladder9 anchor line;
gx_menu file adds (`0bf36bd`/`4d0ed23`) did not touch `gx_logo_clut.h` (cites 91/134 still exact);
SEQ8 will move `gx_logo_driver.cpp`/`gx_logo_clut.h` cites again — currently NO audited doc carries
a line cite into `gx_logo_driver.cpp` (path-only at worst), so SEQ8 cannot stale this set.

## docs/p2-f8-g2-spec-1.md

47 unique host line-cites (bringup.mk, link.mk, hg3_heap_supply.cpp, hg3_trial_test.cpp,
hg3_trial_seam.cpp, ladder9_trial_prelude.h, font_test.cpp) + 2 path-only. ALL EXACT at HEAD
(checked incl. 133/142/910–913/1078/1127–1131 font_test, seam 175–177, test 245/246–248/143/462–470,
prelude 75–77/79–81/118, heap_supply 133–136/184–186/198/205/208/215/233–237/243/245–247).

| stale cite | status | note |
|---|---|---|
| — | — | no drifted or dead host cite found |

**Seat-ready: YES** (47/47 exact-at-HEAD, 0 corrections).

## docs/p2-f8-g3-spec-1.md

43 unique host line-cites (font_test.cpp 133/143/1086/1128/1131/1429/1438/1464/1490/1517/1534/
1537–1609/1610–1615/1658/1676/911, bringup.mk 541/544/598/604–606/611–612, seam 154/172/175–177,
test 229/245/259/279/296–305/321, prelude 75–77/79–81/118, heap_supply 133,
gen_ladder9_trial.py 279–290) + 3 path-only. `host/` diff since authored `79c8f27` touches only
gx/preview files — all bringup cites structurally pinned; each content-verified anyway.

| stale cite | status | note |
|---|---|---|
| — | — | no drifted or dead host cite found |

**Seat-ready: YES** (43/43 exact-at-HEAD, 0 corrections).

## docs/p2-f8-g4-spec-1.md

27 unique host line-cites (font_test.cpp 133/143/888/1014/1041/1065/1066/1072/1078/1086/1128/1131/
1358/1415/1429/1438/1464/1490/1609/1610–1624, f7_language.cpp 361/532/547, f7_seat.h 49,
bringup.mk 598/604–606/611–612) + 3 path-only (incl. `host/bringup/include/f7_seat.h`, exists).

| stale cite | status | note |
|---|---|---|
| — | — | no drifted or dead host cite found |

**Seat-ready: YES** (27/27 exact-at-HEAD, 0 corrections; grep-zero-absence claims re-run clean).

## docs/p2-f8-g5-spec-1.md

57 unique host line-cites (font_test.cpp 911/1033/1035/1041/1066/1072/1078/1086–1126/1128/1131/
1429/1438/1464/1490/1534/1537–1609/1563–1582/1610–1615/1658/1676, gen_ladder7_runframe.py 165–166,
ladder7_run_prelude.h 330, ladder7_seam.cpp 57, ladder7_test.cpp 285–287, bringup.mk 598/604–606/
611–612) + 2 path-only. `git diff --name-only 6ba40f4 HEAD -- host/` = gx-only → every cite here
unchanged-since-authored; content-verified.

| stale cite | status | note |
|---|---|---|
| — | — | no drifted or dead host cite found |

**Seat-ready: YES** (57/57 exact-at-HEAD, 0 corrections).

## docs/p3-rachrome-1.md

25 unique host line-cites (gx_dl.c ×16 ranges 19–20/21–22/42–48/80–85/100–103/111–118/122–131/
150–153/166–188/189–211/223–241/228–232/250–252/261–269/296–303, gx_dl.h 28–35, gx_dl_metal.m 78,
GXVert.h 151, font_test.cpp 24) + 8 path-only (gx_dl.c/h, gx_dl.mk, run_dl.sh, preview.sh ×2,
ppm2png.py, gx_menu_dl.h, gx_menu_driver.cpp, gx_logo_clut.h, font_test.cpp — ALL exist at HEAD;
gx_menu* files landed since authoring, as the doc §6 predicted).

| stale cite | status | note |
|---|---|---|
| `GXVert.h:151` (compat/repin/dolphin/gx) | MOVED→`:172` | `static inline void GXEnd(void) {}` now at :172; :151 is a blank line. Also referenced from a code comment (`gx_dl.c:118`) — code out of audit scope, flag for a future seat lane. |
| `font_test.cpp:24` (18-px v-span precedent) | MOVED→`:26` | F6-render header block intact at :24–:26; the v-span (18/128) precedent text is specifically :26. No functional impact (comment block, not a law line). |

**Seat-ready: YES after corrections** (23/25 exact-at-HEAD, 2 MOVED listed above; no DEAD).

## docs/p3-rb-text-1.md

20 unique host line-cites (font_test.cpp 133/143/178/187/196/220–221/833/1066/1078/1086/1105/1122/
1248–1254/1271/1464/1626–1635, f7_language.cpp 224, gx_logo_clut.h 91/134, gx_dl.h 69) + 10
path-only (gx_menu_dl.h ×3, gx_menu_driver.cpp ×3, gx_dl.c/h/mk, preview.sh ×3, ppm2png.py,
run.sh — all exist; the doc authored AT `4d0ed23` which added the gx_menu files it cites).

| stale cite | status | note |
|---|---|---|
| — | — | no drifted or dead host cite found |

**Seat-ready: YES** (20/20 exact-at-HEAD, 0 corrections). SEQ8 watch: `gx_logo_clut.h:91/:134`
still byte-exact at HEAD; a SEQ8 re-land must re-run only these two lines.

## docs/p3-repin-batch-1.md

37 unique host line-cites (bringup.mk 12/16/19/52/68–71/74–87/120/134/246/250/252/354–356/360–361/
391/402/541/545–547/82–83, link.mk 47–54/57–60/67/59–60, input_slices.sha256 1–5, input.mk 32–35/
46–47, gen_ladder6_slices.py 23–29/188–192/213, gen_ladder7_runframe.py 34/37/100–103/147–156,
gen_ladder9_trial.py 55/59–61/277, preludes/tests/fallback sites: ladder6_tex_prelude.h 47–49,
ladder4_test.cpp 40, ladder5_test.cpp 22, ladder5_tex_prelude.h 76, ladder9_trial_prelude.h 108,
ladder7_run_prelude.h 12/98/119–120/147/303, f7_language.cpp 20–21/425, f7_seat.h 5,
ladder7_seam.cpp 41–42/101/139, ladder7_test.cpp 77/122/299/319, crt0.c 18/107, pso_bringup.h 27,
prs_golden_test.cpp 67, boot_slice.cpp 46, ladder6_logo_prelude.h 17, gx_era.h 62,
gx_window_driver.c 8/89, pso_dialect_compat.h 26–27, waiver-header.sha256 content) + 17 path-only,
all host files present. `git diff --name-only 861ac55 HEAD -- host/bringup/bringup.mk` = empty;
all OLD-verbatim blocks re-read byte-exact.

| stale cite | status | note |
|---|---|---|
| — | — | no drifted or dead host cite found |
| (`bringup.mk:12,:16` "same-name comments") | EXACT-line, content caveat | lines :12/:16 are DECOMP_ROOT/P2-Y-target lines, not M9 name comments — unchanged since authoring, so NOT anchor drift; doc-internal imprecision, listed for the seat's §6 errata pass only. |

**Seat-ready: YES** (37/37 host line-cites exact-at-HEAD; caveat row is authored-content, not
drift. Tip-side facts in this doc target `107f6233c` — superseded as a landing tip by
docs/p3-repin-425-1, but that is recipe scope, not anchor scope).

## docs/p3-repin-425-1.md

4 unique host line-cites (`f7_language.cpp:70`, `bringup.mk:509`, link.mk prose cites without
line numbers) + 10 path-only (gen_ladder6/7/8/9, gen_font_statics, gen_ladder6_logo,
gen_input_pump, gen_hg2_static_tree, f7_language.cpp, bringup.mk, link.mk — ALL exist at HEAD).
Era/tip cites (`e8000a1d9` object reads: MatrixStack:191, MallocLoadFilePrc:963/:1345,
GinjaTextureHeader.h:18, TNEC 2-liners, symbols rows) are pinned-immutable, out of host scope.

| stale cite | status | note |
|---|---|---|
| — | — | no drifted or dead host cite found |

**Seat-ready: YES** (4/4 exact-at-HEAD, 0 corrections).

## Summary

- Total host line-cites audited: 260 unique claims across the 8 docs (262 raw scan records,
  deduped, continuation cites re-parsed manually; incl. `gx_dl_metal.m:78` beyond the regex set);
  path-only host cites: all resolve to existing HEAD files.
- Drift found: **2** — both in `p3-rachrome-1.md` (`GXVert.h:151`→`:172`, `font_test.cpp:24`→`:26`).
  Zero DEAD cites in any doc.
- The feared movers did NOT stale this corpus: font_test +203 landed below every cited line;
  gx_menu adds created (not shifted) files; L9-S2/S3 didn't touch cited generator anchors;
  `gx_logo_clut.h` cites (91/134) still byte-exact pre-SEQ8.
- Seat-ready: 8/8 (7 as-authored exact, rachrome exact after the 2 corrections above).

Discipline: zero builds, zero launches, submodule never checked out, no audited doc touched,
own-path add only, never pushed, board untouched. Claims==stat: exactly this file.
