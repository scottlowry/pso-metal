# P3-SEQ6-ERRATUM-1 — genuine-frames leg vs run_window.sh (erratum, additive)

Lane M6 (medium), fleet wave 20261202-18, 2026-12-02. Zero-build, committed-text
reading only. Landed text never rewritten; this is an ADDITIVE erratum doc.
Re-verifies the integrator-banked 2026-11-28 premise: `docs/p2-seq-1.md` claimed
the genuine-frames leg runs inside `host/gx/run_window.sh` — it does not; it runs
through the local_assets env path (`host/gx/preview/preview.sh`).

## 1 — Original claim (FALSE) — cite

`docs/p2-seq-1.md` @ `3b501d75148af05c1b67a44e9697881c28d745f7` (P2-SEQ6, 2026-11-28),
line 283 (§6 GATES):

> `GATES: run_window.sh rc=0 (fixture 13/13, genuine 13/13, AV-1 10/10) ·`

i.e. the original SEQ6 gate sentence attributed a "genuine 13/13" result to
`run_window.sh`. That is the false reproduction. The landed doc at HEAD
(`40584e19dab4177e8627cbb6912cdf77d5704b4f`) carries the correction inline
(§6 GATES line 283–284 + PM-DOCFIX note lines 289–300):

> `GATES: run_window.sh rc=0 (era FIXTURE 13/13 + AV-1 10/10) · genuine/Frames
> legs via the §4 env-export invocation against machine-local local_assets:`

> `[PM-DOCFIX CORRECTION, 2026-11-28: this line originally claimed run_window.sh
> ran "genuine 13/13" — FALSE reproduction. run_window.sh builds and runs gx_window,
> then gx_logo in the DEFAULT era CLUT-supply FIXTURE regime, then gx_logo_av1
> (AV-1 stand-in behind -DGX_LOGO_AV1) — it has NO genuine leg and never exports
> GX_LOGO_GVR/GVP. The genuine gate runs via env export against local_assets:
> host/gx/preview/preview.sh logo-genuine exports GX_LOGO_GVR=sinbd.gvr +
> GX_LOGO_GVP=hyouji_a.gvp …]`

Note: `docs/p2-seq-1.md` line 254 (`make events 1: driver build inside
run_window.sh`) is ACCURATE and is NOT errata — run_window.sh does build the
driver (`host/gx/run_window.sh:15` gx_window.mk, `:29` gx_dl.mk logo, `:39`
logo-av1). Only the genuine leg is misattributed.

## 2 — Corrected fact (TRUE) — cite

run_window.sh (`host/gx/run_window.sh`, HEAD `40584e1`): builds gx_window
(`:15`), runs it (`:20`), builds gx_logo (`:29`), runs it in the DEFAULT era CLUT
supply FIXTURE regime (`:31` — no GX_LOGO_GVR/GVP export), builds gx_logo_av1
(`:39`), runs it (`:41`). It NEVER exports `GX_LOGO_GVR`/`GX_LOGO_GVP`/
`GX_FRAMES_GVM`/`GX_FRAMES_SLICES`/`GX_FRAMES_EXIT` and NEVER invokes
`preview.sh`. Genuine/frames legs do not exist in that script.

The genuine leg lives in the preview chain (`host/gx/preview/preview.sh`, HEAD
`40584e1`):
- `logo-genuine` (`:118–129`): `GVR="$LOGO_ASSETS/sinbd.gvr"`,
  `GVP="$LOGO_ASSETS/hyouji_a.gvp"`, fail-closed exit 3 when assets absent
  (`:121–126`), then `export GX_LOGO_GVR`/`GX_LOGO_GVP` (`:129`).
- `frames-genuine` (`:131–149`): adds `FVM="$LOGO_ASSETS/logo_e.gvm"`,
  `SLC="$LOGO_ASSETS/logo_e.slices.json"`, fail-closed exit 3 when absent
  (`:139–147`), then `export GX_FRAMES_GVM`/`GX_FRAMES_SLICES` (`:149`). Caller's
  `GX_FRAMES_EXIT` rides to the driver by env inheritance (`:150–151`).
- `docs/p2-seq-1.md` §4 (lines 178–185): `export GX_FRAMES_GVM=…/logo_e.gvm`,
  `export GX_FRAMES_SLICES=…/logo_e.slices.json`, `export GX_FRAMES_EXIT=1`,
  `PREVIEW_HOLD=20 OUTDIR=… host/gx/preview/preview.sh logo-genuine` — the true
  §6 reproduction (34/34 + L9-S1 numbers).

Driver getenvs that make the genuine regime real
(`host/gx/dl/gx_logo_driver.cpp`, HEAD `40584e1`): `GX_LOGO_GVR`
(`:663`, `:708` P2-BB V5-S2 genuine supply hook, `:803`, `:890`), `GX_LOGO_GVP`
(`:737`), `GX_FRAMES_GVM` + `GX_FRAMES_SLICES` (`:996–997`), `GX_FRAMES_EXIT`
(`:1183–1184`). No getenv appears anywhere in `run_window.sh`.

Menu lesson (same banked date): the `menu` subject also runs only via
`preview.sh` and is local_assets-conditional — `:185–193` export
`GX_MENU_FON`/`GX_MENU_GVP` and fail closed exit 3 when `S18all04.fon`/
`b256_menutext01_e.GVP` are absent; `:197–201` fail closed when
`sinbd.gvr`/`hyouji_a.gvp` (R-c chrome supply) are absent. Direct `gx_logo`/menu
runs never see these envs and fail closed — do not bypass with direct
invocations.

## 3 — Dependent consumers of docs/p2-seq-1.md (git grep, read-only)

| file | status |
|---|---|
| README.md (:75, :77, :114, :118–122) | ALIGNED — states run_window.sh covers FIXTURE + AV-1 only; genuine/frames via local_assets env exports + `preview.sh logo-genuine` (:77, :118) |
| docs/p2-frames-1.md (:50) | UNAFFECTED — cites §5 L9-U2/U3 canary numerics, not the gate-leg claim |
| docs/p2-oracle-1.md (:198, :202) | UNAFFECTED — cites §5 gate-enforcement; :202 says integrator reruns run_window (FIXTURE/AV-1), consistent |
| docs/p2-seq8-1.md (:159) | UNAFFECTED — cites §5/§6 canary numerics (:59/:106/:118–121/:211) |
| docs/p2-seq9-datum-1.md (:5, :74, :184) | UNAFFECTED — cites §6 append-only errata + run_window rc=0 as FIXTURE-regime receipt lineage |
| docs/p3-anchor-audit-2.md (:183) | UNAFFECTED — cites p2-seq-1.md:303 sha-row content-verification |
| docs/p3-e1-polarity-errata-1.md (:68) | UNAFFECTED — cites §2/§3 planted-canary labels (:91/:98/:119/:196/:239) |
| docs/p3-footage-reverify-1.md (:17, :63, :105–107) | UNAFFECTED — cites §5 footage numerics + :279/:281 seam stats |
| docs/p3-instrument-audit-1.md (:96, :99) | UNAFFECTED — cites §5/§6 receipt lines (:54–55/:107–108/:199/:279–281) |
| docs/p3-instrument-audit-2.md (:142, :155) | UNAFFECTED — cites §5/§6 readers, not the gate-leg claim |
| docs/p3-seq9-errata-map-1.md (:41, :53, :196, :245) | ALIGNED — §2 of p2-seq-1 mapped; :53 records PM-DOCFIX correction :289–300 SURVIVES |
| docs/p3-waiver-audit-1.md (:41) | UNAFFECTED — per-file census mention of p2-seq-1.md (5 hits) |

No other doc in the tree attributes a genuine/frames leg to run_window.sh
(`git grep -i "run_window"` + `-i "genuine|frames"` confirms only README::77/:118
and p2-seq-1.md::283/:290).

## 4 — Verdict

**PREMISE VERIFIED (as banked); landed correction CONFIRMED at HEAD.** The
false claim (`3b501d7`:283) is historical only; at HEAD the landed doc carries
the correction inline and no doc attributes the genuine-frames leg to
run_window.sh. Nothing further to rewrite — additive erratum only.

Write-step HEAD: `40584e19dab4177e8627cbb6912cdf77d5704b4f` (2026-12-02).
