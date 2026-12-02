# P3-RC-RESEAT-DATUM-2 — Seat 3 (integrator-typed) STOP: host single-bind replay cannot carry the R-c drive law

Date 2026-12-01 19:10 (-0800). Seat: integrator (three Inkling seat attempts failed:
two read-loop stalls, one provider black-hole; taken per one-seat law with typed
authority rc-seat-brief-1 935b38a + rc-hunkretype-1 4a4efc3 + rc-intake-1 §2).
Tree state: the R-c typed trio is ALIVE UNCOMMITTED in the working tree at HEAD
`006053b` — `M host/gx/dl/gx_menu_dl.h` (+149), `M host/gx/dl/gx_menu_driver.cpp`
(471→615, +178/−17), `M host/gx/preview/preview.sh` (+9). Sibling lanes: NEVER
touch/stage/commit those three paths (own-path commit law; a sibling bare-commit
sweeping seat edits is incident-class per docs/p3-race-errata-2.md).

## 1. Evidence (all same-run, this seat)

- `make -f host/gx/dl/gx_dl.mk menu` rc=0 — event 1 clean compile+link.
- `sh host/bringup/run.sh` rc=0, 15 `EXIT=0` greps — full suite unaffected (the
  suite does NOT build/run gx_menu; that leg lives in the preview subject).
- `sh host/gx/preview/preview.sh menu 1` — first run executed the STALE E2-era
  binary (old stats law `dl_calls==2 tris==20 verts==40`, no CA-R1..4 rows —
  disclosure: preview.sh does not rebuild; run make first — R-c' wake must).
- Rebuilt preview run, `driver-iter1.out` truth:
  - `== gx_menu R-a+R-b+R-c: 17/19 PASS ==` (driver rc=4; preview.sh logs rc but
    counts 0 failures when the artifact exists — pre-existing design, T2+ wakes
    must grep `driver rc=` lines, not preview exit).
  - PASS `CA-9 forked child: rc=9` CA-R1 TRIPPED; CA-10 rc=9 TRIPPED;
    CA-11 rc=9 TRIPPED; CA-12 rc=2 `CA-R4 REJECTED`.
  - PASS `R-c two-source chrome-page fnv == ... A88C5A36FCE92E31` — the contested
    retype §8.1 V-bitrep page pin REPRODUCES on the host expand exactly.
    `3FEBC95CA3096AB4` (retype §3-era) confirmed dead. Supersession chain in
    rc-intake §2 row 1 verified on the ground.
  - stats print: `vtxdesc_cmds=3 dl_calls=3 clrpos_flushes=0 verts=100 tris=50
    presented=1 verify_failures=1` — geometry law HOLDS EXACTLY (datum §4 frozen
    counts proven); FAIL only via verify_failures (pixel root cause below).
  - exactly 14 `±0 MISMATCH` rows = 13 G-cells + C1 carry, EVERY one reads
    `FFFFFFFF`; all 10 non-chrome cells (8 T + C2 clear + C3 clear) PASS.

## 2. Root cause — host replay is single-bind-per-frame by construction

- `host/gx/dl/gx_dl.c:275` — `gx_dl_flush()` = `run_words(...)` decode only into
  ONE merged vertex stream `g_vc` ("present() draws").
- `host/gx/dl/gx_dl.c:315` — `gx_dl_present()` = ONE `gxh_dl_draw(g_vc, g_vcn, ...)`
  for the whole frame.
- `host/gx/dl/gx_dl_metal.m:27` — `static id<MTLTexture> g_tex;` single global;
  `gxh_dl_set_texture` (~:227) replaces it per call and nothing consumes it
  per-batch at draw time.
⇒ last-bound texture wins for EVERY batch. R-c is the first multi-bind subject:
chrome reads the font page background (white); CA-R1/R2/R3 tripped but only in
the degenerate all-white regime (their teeth are NOT yet genuine witnesses).
`rc-slice-1 §3`'s claim ("gxh_dl_draw consumes ONE bind per batch: the LAST
set_texture before a call_display_list applies to that whole batch") is
REFUTED for the landed host — true era-BP behavior the replay never implemented;
single-bind subjects (R-a/R-b/logo/frames) never exposed it.

## 3. Stop class + routing

STOP-3 (sheet-vs-landed HOST-CAPABILITY conflict). NOT retypeable at the seat,
NOT a values dispute (values are PROVEN green), NOT waiver/pin/order-law class —
no owner escalation needed beyond visibility. Routing (10-iteration bail law
honored; 2 build events used):

1. **RD-MULTIBIND lane** (host engine, own seat): `gx_dl.c` + `gx_dl_metal.m`
   gain per-batch bind capture — acceptance rows in §4 below. This is a
   SHARED-REPLAY change (all subjects' blast radius) ⇒ its own card, golden +
   canary + full battery, never folded silently into R-c.
2. **R-c' reseating** (same seat, after fix): re-run make + preview expecting
   `19/19` + `driver rc=0`; landing subject `P3-RC-RESEAT-1`; NO retypes (the
   trio in-tree is the typed authority; brief §4.1 P7 substitution honored).
3. **T2 wake** proceeds unchanged via docs/p3-wake-cards-45-1.md [WAKE-Rc-LANDED]
   with errata: "menu 14/14" there = pre-R-c E2-world preview count; post-R-c
   truth = `== gx_menu R-a+R-b+R-c: 19/19 PASS ==` (13+4 spawns+1 CHECK).
   File-grep gates stand as typed: RB_CANARY_MAX 12 @:57, CHECK-file-grep 9,
   spawn 13 lines/12 calls, A88C5A36 ≥1 in driver.

## 4. RD-MULTIBIND acceptance law (pre-typed here so the lane ships once)

- Vertex capture stays merged (stats law must not move: `dl_calls==3`,
  `verts==100`, `tris==50`, `frames_presented==1` per present); ADDITIONALLY a
  segment table per display-list call: {vstart, nverts, texgen} where texgen =
  bind generation at call time.
- `gx_dl_metal.m`: texture store becomes an array keyed by generation (or
  per-segment replaceRegion); `gxh_dl_draw` loops segments in order; FIRST
  segment keeps `MTLoadActionClear`, later segments MUST use `LoadActionLoad`
  (else pass N wipes pass N−1 — the classic trap).
- Single-bind subjects degenerate to exactly one segment ⇒ byte-identical
  behavior today (15 EXIT=0 + all preview subjects green = regression gate).
- True-teeth witness: after fix, GREEN run must read 19/19 (chrome cells get
  real texels) AND CA-R3 must trip because of the moved bind, not global white.
- Zero new C in the two SUBJECT drivers; engine edits confined to gx_dl.c /
  gx_dl_metal.m (+gx_dl.h if signatures move). Claims==stat per pathspec.

## 5. Disposition

Typed trio: KEEP UNCOMMITTED (it is the R-c' payload; re-derivable from
rc-slice §1c/§1d + prep §1 + datum-1 §4 frozen decisions via this session's
splice method if any sibling sweeps it — the 392/104 word tables regenerate
byte-exactly by parsing rc-slice fences, GX_MENU_W on x/y/z/u/v, color+cmd raw,
term+pad zeros).
Waiver: 93f0e5fa-only, untouched. Submodule: 8369a016f READ-ONLY detached,
untouched. No push. No builds left running.

*Claims==stat: docs/p3-rc-reseat-datum-2.md (1 file). Evidence greps above
verbatim from /tmp/rc_preview_menu2.log + driver-iter1.out 18:59:37 run.*

---
**P3-L2-STAMP-8 (2026-12-02) — rc-reseat-datum-2 landing-errata stamp (append-only, zero-build, own-path explicit pathspec; trio committed b21b669, 0 M; submodule 8369a016f untouched; no -A/amend/push/kanban; Scott Lowry identity).** Stale lines :6-8 ("ALIVE UNCOMMITTED" trio @006053b) / :65-66 ("19/19 + driver rc=0; landing subject P3-RC-RESEAT-1" — subject actually P3-RC-RESEAT-2).
Corrected: trio COMMITTED via P3-RC-RESEAT-2 `b21b669` (CA-11 hunk — plant binds glyph texture after LIST-C; 19/19 + run.sh rc=0); landing subject is `P3-RC-RESEAT-2`, not P3-RC-RESEAT-1; 0 M; RB_CANARY_MAX 12 @:57; CHECK 9; spawn 13/12; A88C5A36 >=1 (2); driver 616L; preview.sh 342L.
Re-check: `git log -1 --format=%s b21b669` -> P3-RC-RESEAT-2; `git status --porcelain -- host/` -> empty.
