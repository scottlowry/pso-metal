#!/usr/bin/env bash
# P3-REPIN-426-7 v9 linked probe (replaces 426-6 §5): compile+link ALL lane binaries, run NONE.
# Erratum fixes: (1) bash-3.2 safe array expansion; (2) export asserts re-derived per link set.
set -euo pipefail
cd "${PROBE_REPO:-$(git -C "$(dirname "$0")" rev-parse --show-toplevel)}"
REPO=$PWD; M=(); [ "${DRYRUN:-0}" = 1 ] && M=(-n --always-make)
run(){ local t="$1"; shift; echo "PROBE: $t"; make ${M[@]+"${M[@]}"} "$@"; }
bash docs/p3-repin-426-8-closure.sh || { echo "LEG0 RED: uncensused dolphin edge -> STOP #37"; exit 1; }
# leg 0b (p3-probe3-audit-1 addendum; after leg 0, before legs 1-6; parse-only, ZERO-BUILD):
G="host/bringup/include/dolphin/mtx/GeoTypes.h"; M2="host/bringup/include/dolphin/mtx.h"
for f in "$G" "$M2"; do
  [ -f "$f" ] || { echo "LEG0b RED: landing file absent: $f"; exit 1; }
done
TWIN=$(find host -name GeoTypes.h -path '*dolphin/mtx/*' | { grep -v -x "$G" || true; } | wc -l | tr -d ' ')
[ "$TWIN" = 0 ] || { echo "LEG0b RED: twin GeoTypes shim present (v10b 8(3) DECLINE violated)"; exit 1; }
[ "$(grep -cw DOLPHIN_MTX_GEOTYPES_H "$G")" = 2 ] || { echo "LEG0b RED: S1 guard count != 2 (stop-31)"; exit 1; }
[ "$(grep -cw MTX_H "$M2")" = 2 ] || { echo "LEG0b RED: S2 guard count != 2 (stop-31)"; exit 1; }
if ! python3 -c 'import subprocess,sys; era="".join(subprocess.run(["git","-C","external/pso-decomp","show","8369a016f:libs/dolphin/include/dolphin/mtx/GeoTypes.h"],capture_output=True,text=True,check=True).stdout.splitlines(True)[10:23]); sys.exit(0 if era in open(sys.argv[1]).read() else 1)' "$G"; then
  echo "LEG0b RED: S1 decl block != era GeoTypes.h:11-23 byte-verbatim (closure.sh TYPEDEF_ regex is blind to multi-name typedef aliases VecPtr/Point3d/Point3dPtr/MtxP; byte-parity is the alias-set interlock)"
  exit 1
fi
echo "LEG0b GREEN: S1/S2 landed; single provider; guards 2/2; era byte-parity"
run bringup  -C host/bringup -f bringup.mk all
run input    -C host/input   -f input.mk all
run linkgate -C host/link    -f link.mk all "D=$REPO/external/pso-decomp"
run gxwindow -C host/gx      -f gx_window.mk all
run vivs     -C host/gx      -f vi_branch.mk all
run gxdl4    -f host/gx/dl/gx_dl.mk all "$REPO/build/gxdl/bin/gx_logo" \
             "$REPO/build/gxdl/bin/gx_logo_av1" "$REPO/build/gxdl/bin/gx_menu"
# leg 4c (P3-REPIN-426-9 v11): compile ALL gx_dl gen-emitted glue TUs by OBJECT target —
# token-visibility screen at seat. Only these two gen TUs were never compiled before
# stop datum 1; legs 1/2/3/5 GREEN already prove every other lane's gen TUs (v11 §1).
run gxdl-glue  -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/gen/ladder6_logo_glue.o" \
             "$REPO/build/gxdl/gen/ladder6_gx_glue.o"
# leg 6 (per stop-1 §3: per-mk-line legs for every gx_dl TU, real -I order):
run gxdl-logo   -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_logo"
run gxdl-logoav -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_logo_av1"
run gxdl-menu   -f host/gx/dl/gx_dl.mk "$REPO/build/gxdl/bin/gx_menu"
run gxdl-drv    -f host/gx/dl/gx_dl.mk all
[ "${DRYRUN:-0}" = 1 ] && { echo "PROBE DRYRUN rc=0 (targets planned, none built)"; exit 0; }
B=$REPO/build; LEAK=0
for x in "$B"/bringup/bin/* "$B"/input/bin/* "$B"/gxdl/bin/* "$B"/gxwindow/bin/* \
         "$B"/vi_branch/bin/* "$REPO"/host/link/out/pso_first_link; do
  [ -f "$x" ] || continue
  nm -u "$x" | grep -E 'pso_era_|mem_alloc|mem_free|is_palette_texture_format|ControllerInputContext|xmalloc|xfree|sys_alloc' \
    && { echo "LEAK: $x"; LEAK=1; } || true
done
[ "$LEAK" = 0 ] || { echo "PROBE RED: undefined game symbols at link"; exit 1; }
for x in "$B"/bringup/bin/hg3_walk_test "$B"/bringup/bin/hg3_trial_test; do
  nm "$x" | grep -q ' T _mem_alloc$'; nm "$x" | grep -q ' T _mem_free$'; done
nm "$B/input/bin/input_test" | grep -q ' T __Z35pso_era_test_pressed_buttons_packedP22ControllerInputContexti'
# R0 export: ONLY binaries whose link set carries gen/ladder6_tex_consumer.o
# (bringup.mk:383 ladder6_test; gx_dl.mk:79 BRINGOBJS -> gx_logo + gx_logo_av1).
# ladder7_test link set (bringup.mk:426-431) does NOT carry it — assert dropped (erratum #2).
for x in "$B/bringup/bin/ladder6_test" "$B/gxdl/bin/gx_logo" "$B/gxdl/bin/gx_logo_av1"; do
  nm "$x" | grep -q ' T __Z25is_palette_texture_formati'; done
# VH class exports (both vi binaries): driver forwarder def + glue era def (INPUT_OBJS link).
for x in "$B/vi_branch/bin/vi_branch" "$B/vi_branch/bin/vi_branch_flagdtv"; do
  nm "$x" | grep -q ' T __Z28test_previous_buttons_packedP22ControllerInputContexti'
  nm "$x" | grep -q ' T __Z36pso_era_test_previous_buttons_packedP22ControllerInputContexti'; done
echo "PROBE GREEN: lane binaries linked; H1/H2/H3 C-name exports, H4+VH mangled defs, R0 s32 def all present; zero leaks"
