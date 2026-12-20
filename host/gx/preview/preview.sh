#!/bin/sh
# P2-PREVIEW — owner preview tooling. One command to SEE any render, on
# demand, repeatedly (docs/p2-preview-1.md). ZERO edits to driver lanes:
# this script only INVOKES prebuilt binaries and captures their output.
#
# usage: preview.sh <window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine> [iterations=3]
#   window        build/gxwindow/bin/gx_window — no dump hook exists, so proof
#                 frames come from CGWindowList window-id screencapture
#                 (Screen-Recording/TCC-gated -> PREFLIGHTED, see below)
#   dl            build/gxdl/bin/gx_dl         — GX_DL_DEBUG -> /tmp/dl_dump.ppm
#   menu          build/gxdl/bin/gx_menu       — P3-R-a window chrome (docs/
#                 p3-rachrome-1.md): GX_DL_DEBUG -> /tmp/menu_dump.ppm; the
#                 window-id capture leg rides when TCC preflight passes
#                 (same marked-skip grammar as frames-genuine)
#   logo          build/gxdl/bin/gx_logo       — GX_DL_DEBUG -> /tmp/logo_dump.ppm
#   logo-genuine  gx_logo + GX_LOGO_GVR/GVP from host/bringup/local_assets
#                 (fails CLOSED when local_assets is absent — by design,
#                 genuine disc art is gitignored and machine-local)
#   frames-genuine logo-genuine supply + GX_FRAMES_GVM/SLICES (logo_e.gvm +
#                 logo_e.slices.json, docs/p2-frames-1.md §3/§5) — L8 needs
#                 the sinbd supply too, so this is the FULL genuine combo;
#                 each iteration ends on the presented sega_logo_e01 frame.
#                 Same fail-CLOSEd grammar when assets are absent. The
#                 per-iteration window-id capture leg rides ONLY when the
#                 TCC preflight passes (PREF_OK=1); headless/TCC-blind it is
#                 MARKED SKIPPED (never exit 4 — the permission-free dump-hook
#                 leg keeps the subject correct). Caller's GX_FRAMES_EXIT
#                 rides to the driver by inheritance (L9 scene legs); so does
#                 GX_FRAMES_SETTLED (R-d: final present = native settled
#                 plate, docs/p3-seq9-drawgap-1.md §2.6); GX_LOGO_BRAND=sega|st|adx (P3 brand knob — default sega byte-identical, st/adx draw st_logo01..08/gc_adx01..08 with the 7 SEGA-calibrated L9 legs loud-SKIPPED).
#
# env:  PREVIEW_HOLD=secs   re-open the driver back-to-back until the deadline
#                         (human-watch mode: the display sees each render again
#                         and again); overrides the iterations cap
#       OUTDIR=dir          PNG destination; default /tmp/preview-<subject>-<stamp>;
#                         MUST be outside the repo (proof frames never land in git)
#       PREVIEW_FORCE_NO_TCC=1   simulate the TCC-denied context to exercise
#                         the known-mode preflight branch (self-test branch B)
#
# exit: 0 green | 2 usage | 3 subject unavailable (genuine subjects' local_assets) | 4 preflight TCC known-mode
#       5 driver binary missing | 1 iteration(s) produced no artifact
set -e
B=$(cd "$(dirname "$0")" && pwd)
R=$(cd "$B/../../.." && pwd)

SUBJECT=${1:-}
ITERS=${2:-3}
HOLD=${PREVIEW_HOLD:-0}
WINLIST="$R/build/gxpreview/bin/winlist"
PPM2PNG="$B/tools/ppm2png.py"
FAKE_DISC="$R/host/bringup/fake_disc"
LOGO_ASSETS="$R/host/bringup/local_assets"
case "$ITERS" in (''|*[!0-9]*) echo "preview: iterations must be a number" >&2; exit 2;; esac
case "$SUBJECT" in window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine) ;; *)
  echo "usage: preview.sh <window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine> [iterations=3]" >&2; exit 2;; esac
BRAND=${GX_LOGO_BRAND:-sega}
case "$BRAND" in sega|st|adx) ;; *) echo "preview: GX_LOGO_BRAND must be sega|st|adx (got $BRAND)" >&2; exit 2;; esac

# OUTDIR: refuse any path inside the checkout (PNGs gitignored == PNGs kept
# out of the repo entirely).
OUTDIR=${OUTDIR:-/tmp/preview-$SUBJECT-$(date +%Y%m%d-%H%M%S)}
case "$OUTDIR" in "$R"/*) echo "preview: OUTDIR must live OUTSIDE the repo ($R): proof frames are never committable" >&2; exit 2;; esac
mkdir -p "$OUTDIR"
LOGF="$OUTDIR/preview.log"

log() { echo "preview[$SUBJECT] $*" | tee -a "$LOGF"; }

loud_no_tcc() {  # known-mode: the wave-5.5b daemon-context blindness, as a NAME, not a zero
  cat >&2 <<'EOF'
X==========================================================================X
X  PREVIEW PREFLIGHT FAILED — SCREEN RECORDING (TCC) NOT GRANTED           X
X                                                                          X
X  Window-id capture needs CGWindowList + screencapture -l<id> permission  X
X  for the PROCESS CONTEXT that launches preview.sh.                       X
X                                                                          X
X  FIX (owner GUI session):                                                X
X   1. System Settings -> Privacy & Security -> Screen and System Audio    X
X      Recording (older macOS: "Screen Recording")                         X
X   2. ENABLE the app hosting your shell (Terminal / iTerm / Warp / ...)   X
X   3. Fully QUIT and RELAUNCH that app (TCC caches per-process), rerun    X
X                                                                          X
X  KNOWN MODE: launchd/SSH/CI daemon contexts cannot hold this grant —     X
X  that is exactly the TCC-blindness seen fleet-side today. It now reads   X
X  as THIS message, never a silent zero. Capture-free subjects still work  X
X  there: dump-hook subjects (dl, logo, menu, logo-genuine, frames-genuine)X
X  all need NO permission.                                                 X
X==========================================================================X
EOF
  log "PREFLIGHT FAIL (known mode): Screen Recording not granted to launching context (exit 4)"
  exit 4
}

# ---- subject setup: build helper if missing (own mk only), verify drivers ----
if [ "$SUBJECT" = window ]; then
  if [ ! -x "$WINLIST" ]; then
    log "winlist helper absent -> make -C host/gx/preview (this lane's only build)"
    make -C "$B" >/dev/null || { echo "preview: winlist build failed — run 'make -C host/gx/preview' to see the error" >&2; exit 5; }
  fi
  DRIVER="$R/build/gxwindow/bin/gx_window"
  [ -x "$DRIVER" ] || { log "driver binary missing: $DRIVER (gx_window is L7P3/Q's lane output — build it owner-side, e.g. host/gx/run_window.sh; this lane never builds drivers)"; exit 5; }
  [ -d "$FAKE_DISC" ] || { log "PSO_FAKE_DISC tree missing: $FAKE_DISC"; exit 5; }
  export PSO_FAKE_DISC="$FAKE_DISC"
  # ---- PREFLIGHT: real probe (or simulated denial) BEFORE any driver launch ----
  if [ "${PREVIEW_FORCE_NO_TCC:-0}" = 1 ]; then loud_no_tcc; fi
  # Try up to 5 on-screen windows: a writable per-window PNG is the real
  # proof that window-id capture works in this context (screencapture
  # refuses hidden dot-paths, so use a normal name and rm after).
  PREF_OK=0
  for PROBE_ID in $("$WINLIST" --all 2>/dev/null | head -5 | cut -d'|' -f1); do
    if screencapture -o -x -l"$PROBE_ID" "$OUTDIR/preflight-probe.png" 2>>"$LOGF" \
       && [ -s "$OUTDIR/preflight-probe.png" ]; then PREF_OK=1; PROBE_WON=$PROBE_ID; break; fi
  done
  rm -f "$OUTDIR/preflight-probe.png"
  if [ "$PREF_OK" != 1 ]; then
    log "preflight: NO on-screen window was capturable via screencapture -l (window-id capture dead in this context)"
    loud_no_tcc
  fi
  log "preflight PASS: window-id capture works in this context (probe window $PROBE_WON)"
elif [ "$SUBJECT" = dl ] || [ "$SUBJECT" = menu ] || [ "$SUBJECT" = logo ] || [ "$SUBJECT" = logo-genuine ] || [ "$SUBJECT" = frames-genuine ] || [ "$SUBJECT" = title-synth ] || [ "$SUBJECT" = title-genuine ]; then
  if [ "$SUBJECT" = logo-genuine ] || [ "$SUBJECT" = frames-genuine ]; then
    GVR="$LOGO_ASSETS/sinbd.gvr"
    GVP="$LOGO_ASSETS/hyouji_a.gvp"
    if [ ! -f "$GVR" ]; then
      log "$SUBJECT UNAVAILABLE: $GVR not present (subject is conditional on local_assets by design)"
      echo "  Genuine disc-derived art is gitignored (fnv+dims receipts only — host/bringup/local_assets/)." >&2
      echo "  Land the sinbd GVR (and the f256_hyouji_a.gvp palette sidecar) there machine-side, or use the" >&2
      echo "  fixture regime: preview.sh logo   (exit 3; not a render failure)" >&2
      exit 3
    fi
    [ -f "$GVP" ] || log "WARN: palette sidecar $GVP absent — running genuine GVR with fixture CLUT; expect the logo hash readback to differ"
    export GX_LOGO_GVR="$GVR"; export GX_LOGO_GVP="$GVP"
  fi
  if [ "$SUBJECT" = title-synth ] || [ "$SUBJECT" = title-genuine ]; then
    # P3-T4-synth / P3-T5-CAPTURE: era path consumes the decoded pair (prs
    # staged + era-decoder walk -> Title_eng.gvm + slices sidecar, gitignored).
    # Absent supply stays exit-3 loud (logo-genuine grammar clone).
    if [ "$SUBJECT" = title-genuine ]; then
      TG="$LOGO_ASSETS/Title_eng.gvm"; TS="$LOGO_ASSETS/title_eng.slices.json"
      if [ ! -f "$TG" ] || [ ! -f "$TS" ]; then
        echo "  title-genuine UNAVAILABLE: decoded Title_eng pair not staged (era .prs staged -> era-decoder walk per D-M6 receipt; exit-3 by design until pair present)" >&2
        echo "  (exit 3; not a render failure)" >&2
        exit 3
      fi
      # P3-BATTERY-FACE-1 (2026-12-20, closes the disclosed I-20 gap): the CARD-2
      # particle fan is part of the genuine attract face (the REV2 goldens pin it),
      # so the effect supply rides here too. Absent = fail-CLOSEd, same grammar as
      # the Title_eng pair above — a fan-less genuine render is NOT a preview face.
      TE="$LOGO_ASSETS/effect_nt.gvm"
      if [ ! -f "$TE" ]; then
        echo "  title-genuine UNAVAILABLE: effect_nt.gvm not staged (CARD-2 fan supply; the genuine battery/goldens pin the with-fan face; exit-3 by design)" >&2
        echo "  (exit 3; not a render failure)" >&2
        exit 3
      fi
      export GX_TITLE_GVM="$TG"
      export GX_TITLE_SLICES="$TS"
      export GX_TITLE_EFFECT="$TE"
      export GX_TITLE_EYEBALL=1
    fi
    if [ "$SUBJECT" = title-synth ]; then
      TGVM="$LOGO_ASSETS/title_synth.gvm"
      if [ ! -f "$TGVM" ]; then
        echo "  title-synth UNAVAILABLE: $TGVM not present (synthetic pair, gen docs/p3-synth-title-1.md)" >&2
        echo "  (exit 3; not a render failure)" >&2
        exit 3
      fi
      export GX_TITLE_GVM="$TGVM"
      export GX_TITLE_SYNTHETIC=1
    fi
  fi
  if [ "$SUBJECT" = frames-genuine ]; then
    # L8 frames supply (docs/p2-frames-1.md §3/§5): decompressed logo_e GVM
    # archive + its runtime-reference slices sidecar, both gitignored. L8
    # REQUIRES the sinbd genuine supply above (frames-only combo prints a
    # loud SKIP note and counts nothing), so this subject is the full combo:
    # GX_LOGO_GVR/GVP + GX_FRAMES_GVM/SLICES.
    FVM="$LOGO_ASSETS/logo_e.gvm"
    SLC="$LOGO_ASSETS/logo_e.slices.json"
    if [ ! -f "$FVM" ] || [ ! -f "$SLC" ]; then
      for A in "$FVM" "$SLC"; do
        [ -f "$A" ] || log "frames-genuine UNAVAILABLE: $A not present (subject is conditional on local_assets by design)"
      done
      echo "  Land the logo_e GVM + logo_e.slices.json sidecar in host/bringup/local_assets (gitignored —" >&2
      echo "  fnv+dims receipts only), or run without the frames regime:" >&2
      echo "  preview.sh logo-genuine (sinbd supply) / preview.sh logo (fixture regime)" >&2
      echo "  (exit 3; not a render failure)" >&2
      exit 3
    fi
    export GX_FRAMES_GVM="$FVM"; export GX_FRAMES_SLICES="$SLC"
    if [ -n "${GX_FRAMES_EXIT:-}" ]; then
      log "GX_FRAMES_EXIT=$GX_FRAMES_EXIT in caller env — rides to the driver by inheritance: L9 sega-logo scene legs active (final present is the faded-out scene, not sega_logo_e01)"
    fi
    if [ -n "${GX_FRAMES_SETTLED:-}" ]; then
      log "GX_FRAMES_SETTLED=$GX_FRAMES_SETTLED in caller env — rides to the driver by inheritance: run's LAST present is the native settled 8-quad plate (R-d2); regime envs ride too: GX_DL_FILTER=${GX_DL_FILTER:-nearest} GX_DL_DEFLICKER=${GX_DL_DEFLICKER:-off} GX_LOGO_OFF_X/Y=${GX_LOGO_OFF_X:-2.0}/${GX_LOGO_OFF_Y:-0.0}"
    fi
    if [ -n "${GX_LOGO_BRAND:-}" ]; then
      log "GX_LOGO_BRAND=$GX_LOGO_BRAND in caller env — rides to driver by inheritance: settled plate + L9 composite draw that family (tex_base sega 8/st 16/adx 0); SEGA-calibrated legs print loud SKIP (R-d2 helper already tex_base-arg'd)"
    fi
    # ---- window-id capture leg: SAME real preflight probe as the window
    # subject, but a denial here MARKS the leg instead of exiting 4 — the
    # dump-hook leg is permission-free, so the subject stays correct headless.
    PREF_OK=0
    if [ "${PREVIEW_FORCE_NO_TCC:-0}" != 1 ] && [ -x "$WINLIST" ]; then
      for PROBE_ID in $("$WINLIST" --all 2>/dev/null | head -5 | cut -d'|' -f1); do
        if screencapture -o -x -l"$PROBE_ID" "$OUTDIR/preflight-probe.png" 2>>"$LOGF" \
           && [ -s "$OUTDIR/preflight-probe.png" ]; then PREF_OK=1; PROBE_WON=$PROBE_ID; break; fi
      done
      rm -f "$OUTDIR/preflight-probe.png"
    fi
    if [ "$PREF_OK" = 1 ]; then
      log "preflight PASS: window-id capture works in this context (probe window $PROBE_WON) — per-iteration window leg ENABLED"
    elif [ "${PREVIEW_FORCE_NO_TCC:-0}" = 1 ]; then
      log "preflight SIMULATED-DENIED (PREVIEW_FORCE_NO_TCC=1): window-id capture leg MARKED SKIPPED (no exit 4 — dump-hook leg needs no permission)"
    elif [ ! -x "$WINLIST" ]; then
      log "winlist helper absent ($WINLIST): window-id capture leg MARKED SKIPPED — build it with 'make -C host/gx/preview' to enable; dump-hook leg unaffected"
    else
      log "preflight: NO on-screen window was capturable via screencapture -l (TCC-blind context): window-id capture leg MARKED SKIPPED (no exit 4 — known mode, and the dump-hook leg needs no permission)"
    fi
  fi
  # ---- menu subject (P3-R-a, docs/p3-rachrome-1.md §6; P3-R-b, docs/
  # p3-rb-text-1.md §3 + rbcd-plan H2): the R-b fail-closed loader makes this
  # subject local_assets-conditional — export the font supply (GX_MENU_FON/
  # GX_MENU_GVP; rbcd-plan H8 namespace: chrome R-c reserves GX_MENU_GVR/
  # GX_MENU_CLUT), fail-closed exit 3 with the logo-genuine grammar.
  # Window-id capture leg rides with the SAME marked-skip grammar as
  # frames-genuine (dump-hook leg needs no permission).
  if [ "$SUBJECT" = menu ]; then
    RB_FON="$LOGO_ASSETS/S18all04.fon"
    RB_GVP="$LOGO_ASSETS/b256_menutext01_e.GVP"
    if [ ! -f "$RB_FON" ] || [ ! -f "$RB_GVP" ]; then
      log "menu UNAVAILABLE: R-b font supply not present (subject is conditional on local_assets by design since P3-R-b)"
      echo "  Land S18all04.fon + b256_menutext01_e.GVP in host/bringup/local_assets (gitignored — fnv+dims receipts only)." >&2
      echo "  (exit 3; not a render failure)" >&2
      exit 3
    fi
    export GX_MENU_FON="$RB_FON"; export GX_MENU_GVP="$RB_GVP"
    RB_GVR="$LOGO_ASSETS/sinbd.gvr"
    RB_CLUT="$LOGO_ASSETS/hyouji_a.gvp"
    if [ ! -f "$RB_GVR" ] || [ ! -f "$RB_CLUT" ]; then
      log "menu UNAVAILABLE: R-c chrome supply not present (subject is conditional on local_assets by design since P3-R-c)"
      echo "  Land sinbd.gvr + hyouji_a.gvp in host/bringup/local_assets (gitignored — fnv+dims receipts only)." >&2
      echo "  (exit 3; not a render failure)" >&2
      exit 3
    fi
    export GX_MENU_GVR="$RB_GVR"; export GX_MENU_CLUT="$RB_CLUT"
    PREF_OK=0
    if [ "${PREVIEW_FORCE_NO_TCC:-0}" != 1 ] && [ -x "$WINLIST" ]; then
      for PROBE_ID in $("$WINLIST" --all 2>/dev/null | head -5 | cut -d'|' -f1); do
        if screencapture -o -x -l"$PROBE_ID" "$OUTDIR/preflight-probe.png" 2>>"$LOGF" \
           && [ -s "$OUTDIR/preflight-probe.png" ]; then PREF_OK=1; PROBE_WON=$PROBE_ID; break; fi
      done
      rm -f "$OUTDIR/preflight-probe.png"
    fi
    if [ "$PREF_OK" = 1 ]; then
      log "preflight PASS: window-id capture works in this context (probe window $PROBE_WON) — per-iteration window leg ENABLED"
    elif [ "${PREVIEW_FORCE_NO_TCC:-0}" = 1 ]; then
      log "preflight SIMULATED-DENIED (PREVIEW_FORCE_NO_TCC=1): window-id capture leg MARKED SKIPPED (no exit 4 — dump-hook leg needs no permission)"
    elif [ ! -x "$WINLIST" ]; then
      log "winlist helper absent ($WINLIST): window-id capture leg MARKED SKIPPED — build it with 'make -C host/gx/preview' to enable; dump-hook leg unaffected"
    else
      log "preflight: NO on-screen window was capturable via screencapture -l (TCC-blind context): window-id capture leg MARKED SKIPPED (no exit 4 — known mode, and the dump-hook leg needs no permission)"
    fi
  fi
  if [ "$SUBJECT" = dl ]; then
    DRIVER="$R/build/gxdl/bin/gx_dl"; DUMP=/tmp/dl_dump.ppm
  elif [ "$SUBJECT" = menu ]; then
    DRIVER="$R/build/gxdl/bin/gx_menu"; DUMP=/tmp/menu_dump.ppm; WINNAME=gx_menu
  elif [ "$SUBJECT" = title-synth ] || [ "$SUBJECT" = title-genuine ]; then
    DRIVER="$R/build/gxdl/bin/gx_title"; DUMP=/tmp/title_dump.ppm; WINNAME=gx_title
  else
    DRIVER="$R/build/gxdl/bin/gx_logo"; DUMP=/tmp/logo_dump.ppm
    [ "$SUBJECT" = frames-genuine ] && WINNAME=gx_logo
  fi
  [ -x "$DRIVER" ] || { log "driver binary missing: $DRIVER (ORCL's lane output — run_dl.sh / gx_dl.mk owner-side; this lane never builds drivers)"; exit 5; }
  [ -d "$FAKE_DISC" ] || { log "PSO_FAKE_DISC tree missing: $FAKE_DISC"; exit 5; }
  export PSO_FAKE_DISC="$FAKE_DISC"
  export GX_DL_DEBUG=1
  DUMPBASE=$(basename "$DUMP" .ppm)
fi

# ---- per-iteration capture bodies ----
iter_window() {  # $1 = iteration index
  i=$1; png="$OUTDIR/window-iter$i-$(date +%H%M%S).png"
  "$DRIVER" >/dev/null 2>&1 & pid=$!
  w=""
  n=0; while [ $n -lt 200 ]; do
    w=$("$WINLIST" gx_window 2>/dev/null || echo none)
    [ "$w" != none ] && break
    kill -0 $pid 2>/dev/null || break
    sleep 0.05; n=$((n+1))
  done
  rc=0
  if [ -n "$w" ] && [ "$w" != none ]; then
    ID=$(echo "$w" | cut -d';' -f1); GEO=$(echo "$w" | cut -d';' -f2)
    screencapture -o -x -l"$ID" "$png" 2>>"$LOGF" || rc=1
    [ -s "$png" ] || rc=1
    log "iter $i: window $ID @$GEO -> $png (screencapture rc=$rc)"
  else
    rc=1; log "iter $i: NO WINDOW before driver exited — no artifact (loud zero, rc=$rc)"
  fi
  set +e; wait $pid; drc=$?; set -e
  log "iter $i: gx_window exit $drc"
  ARTIFACTS="$ARTIFACTS $png"; FAILS=$((FAILS+rc))
}

iter_dump() {  # $1 = iteration index — dump-hook subjects: ppm -> stdlib PNG
  i=$1; png="$OUTDIR/$DUMPBASE-iter$i-$(date +%H%M%S).png"
  rm -f "$DUMP"
  set +e; "$DRIVER" >>"$OUTDIR/driver-iter$i.out" 2>&1; drc=$?; set -e
  if [ -s "$DUMP" ]; then
    python3 "$PPM2PNG" "$DUMP" "$png" >>"$LOGF" 2>&1 || { log "iter $i: ppm2png FAILED"; FAILS=$((FAILS+1)); return; }
    log "iter $i: driver rc=$drc, dump hook fired -> $png"
    ARTIFACTS="$ARTIFACTS $png"
  else
    log "iter $i: driver rc=$drc, DUMP HOOK DID NOT FIRE ($DUMP absent) — no artifact (loud zero)"
    FAILS=$((FAILS+1))
  fi
}

iter_frames() {  # $1 = iteration index — frames-genuine: ONE driver launch, TWO legs:
  #   window leg — per-iteration window-id screencapture (the presented frame
  #     on the display), ONLY when the preflight passed (PREF_OK=1). gx_logo
  #     has no hold loop — the window is transient, so poll while the process
  #     lives (same pattern as iter_window). PREF_OK=0: leg is MARKED SKIPPED,
  #     not a failure (docs/p2-frames-1.md §5 — capture-free proof is valid).
  #   dump leg — GX_DL_DEBUG final backbuffer -> stdlib PNG (last render_tick
  #     = sega_logo_e01, or the faded scene end when GX_FRAMES_EXIT rides);
  #     missing dump stays a loud zero (exit 1 grammar, like iter_dump).
  i=$1; png="$OUTDIR/$DUMPBASE-iter$i-$(date +%H%M%S).png"
  rm -f "$DUMP"
  wrc=0
  if [ "${PREF_OK:-0}" = 1 ]; then
    "$DRIVER" >>"$OUTDIR/driver-iter$i.out" 2>&1 & pid=$!
    w=""
    n=0; while [ $n -lt 200 ]; do
      w=$("$WINLIST" "${WINNAME:-gx_logo}" 2>/dev/null || echo none)
      [ "$w" != none ] && break
      kill -0 $pid 2>/dev/null || break
      sleep 0.05; n=$((n+1))
    done
    if [ -n "$w" ] && [ "$w" != none ]; then
      ID=$(echo "$w" | cut -d';' -f1); GEO=$(echo "$w" | cut -d';' -f2)
      wpng="$OUTDIR/frames-iter$i-window-$(date +%H%M%S).png"
      screencapture -o -x -l"$ID" "$wpng" 2>>"$LOGF" || wrc=1
      [ -s "$wpng" ] || wrc=1
      log "iter $i: window leg: ${WINNAME:-gx_logo} window $ID @$GEO -> $wpng (screencapture rc=$wrc)"
      ARTIFACTS="$ARTIFACTS $wpng"
    else
      wrc=1; log "iter $i: window leg: NO WINDOW before driver exited — no window artifact (loud zero, rc=$wrc); dump leg still collected"
    fi
    set +e; wait $pid; drc=$?; set -e
  else
    log "iter $i: window leg MARKED SKIPPED (preflight unavailable — see setup; dump-hook leg unaffected)"
    set +e; "$DRIVER" >>"$OUTDIR/driver-iter$i.out" 2>&1; drc=$?; set -e
  fi
  if [ -s "$DUMP" ]; then
    python3 "$PPM2PNG" "$DUMP" "$png" >>"$LOGF" 2>&1 || { log "iter $i: ppm2png FAILED"; FAILS=$((FAILS+1)); return; }
    log "iter $i: driver rc=$drc, dump hook fired -> $png"
    ARTIFACTS="$ARTIFACTS $png"
  else
    log "iter $i: driver rc=$drc, DUMP HOOK DID NOT FIRE ($DUMP absent) — no artifact (loud zero)"
    FAILS=$((FAILS+1))
  fi
  FAILS=$((FAILS+wrc))
}

# ---- loop mode: N iterations, or PREVIEW_HOLD=secs back-to-back ----
log "start: subject=$SUBJECT iters=$ITERS hold=${HOLD}s outdir=$OUTDIR"
ARTIFACTS=""; FAILS=0; i=0
DEADLINE=$(( $(date +%s) + ${HOLD%.*} ))
while : ; do
  i=$((i+1))
  case "$SUBJECT" in
    window)              iter_window $i ;;
    frames-genuine|menu) iter_frames $i ;;
    title-synth|title-genuine) iter_dump $i ;;
    *)                   iter_dump $i ;;
  esac
  if [ "${HOLD%.*}" -gt 0 ] 2>/dev/null; then
    [ "$(date +%s)" -lt "$DEADLINE" ] || break
  else
    [ $i -lt $((ITERS + 0)) ] || break
  fi
done

log "done: $i iteration(s), $FAILS failure(s); artifacts:$ARTIFACTS"
[ "$FAILS" -eq 0 ] || exit 1
exit 0
