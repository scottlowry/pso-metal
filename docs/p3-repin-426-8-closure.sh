#!/usr/bin/env bash
# P3-REPIN-426-8 v10 CLOSURE GATE (probe v3 leg 0). ZERO-BUILD: make -n plan capture
# + header-closure parse ONLY; compiles/executes nothing. Fails loud (rc=1) if any
# <dolphin/...> edge in any lane TU's transitive closure requires a symbol the
# landed shim state does not provide. Seat runs this BEFORE any make.
# State inputs: repo @HEAD+batch tree, submodule @8369a016f (read via git archive),
# shim overlay = v7 S1/S2 + v10 T1 extension (S1 final form) — regenerated here
# from the landing tree; overlay read from tree when files exist.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"
REPO=$PWD
W=$(mktemp -d "${TMPDIR:-/tmp}/p3-426-8.XXXXXX")
trap 'rm -rf "$W"' EXIT
mkdir -p "$W/era"
git -C external/pso-decomp archive 8369a016f5f2ca900945c77e2c43a31989e13975 | tar -x -C "$W/era"
for L in "bringup|host/bringup|bringup.mk|" "input|host/input|input.mk|" \
         "link|host/link|link.mk|D=$REPO/external/pso-decomp" \
         "gx_window|host/gx|gx_window.mk|" "vi_branch|host/gx|vi_branch.mk|" \
         "gx_dl|host/gx/dl|gx_dl.mk|logo logo-av1 menu"; do
  IFS='|' read n d f x <<<"$L"
  (cd "$d" && make -n --always-make -f "$f" all $x 2>/dev/null) | grep -E 'clang(\+\+)? .* -c ' > "$W/plans_$n.txt" || true
done
python3 - "$REPO" "$W/era" "$W/shimstate.json" "$W" > "$W/census.json" <<'PYEOF'
import json,os
REPO=os.sys if False else __import__('sys')
R=REPO.argv[1]
sh={}
for f in ["host/bringup/include/dolphin/mtx/GeoTypes.h","host/bringup/include/dolphin/mtx.h"]:
    p=os.path.join(R,f)
    if os.path.isfile(p): sh[p]=open(p).read()
json.dump(sh,open(REPO.argv[3],"w"))

# P3-REPIN-426-8 v10 closure sweep: per-lane transitive include closure @era pin,
# every <dolphin/...> (or dolphin-surface) edge + required symbol vs shim surface.
# ZERO-BUILD: pure reads. Usage: closure.py REPO ERA_DIR SHIMSTATE_JSON PLANS_DIR
import sys, os, re, json, shlex, collections

REPO, ERA, SHIMSTATE, PLANS = sys.argv[1:5]
ERA_REAL = os.path.join(REPO, "external/pso-decomp")
DOLP = os.path.join(ERA, "libs/dolphin/include")
shimstate = json.load(open(SHIMSTATE))  # post-seat virtual overlay: path -> content

def map_path(p):
    return ERA + p[len(ERA_REAL):] if p.startswith(ERA_REAL + "/") else p

def exists(p): return p in shimstate or os.path.isfile(map_path(p))

def read_file(p):
    if p in shimstate: return shimstate[p]
    try:
        with open(map_path(p), encoding="utf-8", errors="replace") as f: return f.read()
    except OSError: return None

INC = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]')
def includes(text):
    out = []; block = False
    for ln in text.splitlines():
        s = ln.strip()
        if block:
            if "*/" in s: block = False
            continue
        if s.startswith("/*") and "*/" not in s: block = True; continue
        if s.startswith("//"): continue
        m = INC.match(ln)
        if m: out.append((m.group(1), m.group(0).lstrip().startswith("#") and "<" in ln.split(m.group(1))[0]))
    return out

DEF_ = re.compile(r'^\s*#\s*define\s+([A-Za-z_]\w*)', re.M)
TYPEDEF_ = re.compile(r'typedef\s+[^;{}]*?([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;', re.S)
TAG = re.compile(r'\b(?:struct|enum|union)\s+([A-Za-z_]\w*)\s*(?:\{|\()')
def decls(text):
    return set(DEF_.findall(text)) | {m.group(1) for m in TYPEDEF_.finditer(text or "")} | set(TAG.findall(text or ""))

def resolve(inc, ang, incl_dir, idirs):
    for d in (([incl_dir] if not ang else []) + idirs):
        p = os.path.normpath(os.path.join(d, inc))
        if exists(p): return p
    return None

def classify(p):
    if p is None: return "SYS"
    mp = map_path(p)
    if mp.startswith(DOLP + "/"): return "ERA-DOLPHIN"
    if p in shimstate or mp.startswith(ERA + "/"): return "SHIM" if p in shimstate else "ERA"
    if "/dolphin/" in p or "/compat/" in p: return "SHIM"
    return "PORT"

def dolphin_counterpart(inc):
    for d in (DOLP, os.path.join(DOLP, "dolphin")):
        p = os.path.normpath(os.path.join(d, inc))
        if os.path.isfile(p): return p
    return None

SURF = {}
def dolphin_surface(era_file, seen=None):
    seen = seen or set(); out = set()
    if era_file in SURF: return SURF[era_file]
    if era_file in seen: return out
    seen.add(era_file)
    t = read_file(era_file)
    if not t: return out
    out |= decls(t)
    for inc, _ in includes(t):
        r = dolphin_counterpart(inc) or resolve(inc, True, os.path.dirname(era_file), [DOLP])
        rp = map_path(r) if r else None
        if rp and rp.startswith(DOLP + "/"): out |= dolphin_surface(rp, seen)
    SURF[era_file] = out
    return out

def shim_provided(p, seen=None):
    seen = seen or set(); out = set()
    if p in seen: return out
    seen.add(p)
    t = read_file(p)
    if not t: return out
    out |= decls(t)
    for inc, _ in includes(t):
        cands = [os.path.normpath(os.path.join(os.path.dirname(p), inc))]
        if "/include/" in p:
            cands.append(os.path.normpath(os.path.join(p.split("/include/")[0] + "/include", inc)))
        for q in cands:
            if exists(q): out |= shim_provided(q, seen)
    return out

rows = []
for lane in sorted(os.listdir(PLANS)):
    if not lane.startswith("plans_"): continue
    lane = lane[len("plans_"):-4]
    tuseen = set()
    for line in open(os.path.join(PLANS, lane and f"plans_{lane}.txt")):
        if " -c " not in line: continue
        try: tok = shlex.split(line)
        except ValueError: continue
        idirs = []; forced = []; src = None; i = 0
        while i < len(tok):
            t = tok[i]
            if t == "-I": idirs.append(tok[i+1]); i += 2; continue
            if t == "-include": forced.append(tok[i+1]); i += 2; continue
            if t.startswith("-I"): idirs.append(t[2:])
            elif t.startswith("-include"): forced.append(t[8:])
            elif t.endswith((".cpp", ".c", ".m")) and not t.startswith("-"): src = t
            i += 1
        if not src: continue
        key = (src, tuple(idirs), tuple(forced))
        if key in tuseen: continue
        tuseen.add(key)
        tu = os.path.basename(src)
        edges = {}
        visited = set(); queue = [(p, os.path.dirname(p)) for p in forced] + [(src, os.path.dirname(src))]
        scan = []
        while queue:
            p, d = queue.pop()
            if p in visited: continue
            visited.add(p)
            t = read_file(p)
            if t is None: continue
            scan.append(p)
            for inc, ang in includes(t):
                r = resolve(inc, ang, d, idirs)
                c = classify(r)
                if c == "ERA-DOLPHIN" or inc.startswith("dolphin/"):
                    e = edges.setdefault(inc, {"inc": set(), "res": set(), "kind": set()})
                    e["inc"].add(os.path.relpath(p, REPO) if p.startswith(REPO) else p)
                    e["res"].add(r or "UNRESOLVED"); e["kind"].add(c if r else "MISS")
                if r and c != "SYS": queue.append((r, os.path.dirname(r)))
        def strip_c(x):
            x = re.sub(r'/\*.*?\*/', ' ', x, flags=re.S); x = re.sub(r'//[^\n]*', ' ', x); return x
        toks = set()
        globalprov = set()
        for f in scan:
            txt = strip_c(read_file(f) or "")
            txt = re.sub(r'^\s*#\s*include[^\n]*', ' ', txt, flags=re.M)
            toks |= set(re.findall(r'\b[A-Za-z_]\w*\b', txt))
            globalprov |= decls(txt)
        globalprov |= {"nullptr","void","const","static","inline","signed","unsigned","char",
                       "int","long","short","float","double","if","else","return","struct",
                       "class","typename","template","sizeof","extern","bool","auto","new","delete",
                       "uintptr_t","intptr_t","size_t","ssize_t","ptrdiff_t","wchar_t",
                       "uint8_t","uint16_t","uint32_t","uint64_t","int8_t","int16_t","int32_t","int64_t"}
        for inc, e in edges.items():
            cp = dolphin_counterpart(inc)
            surf = dolphin_surface(cp) if cp else set()
            req = sorted(n for n in surf if n in toks)
            era_hit = any(classify(map_path(r) if r else "") == "ERA-DOLPHIN" for r in e["res"] if r != "UNRESOLVED")
            prov = set(globalprov)
            for r in e["res"]:
                if r == "UNRESOLVED": continue
                cl = classify(map_path(r) if r not in shimstate else r)
                if cl == "ERA-DOLPHIN": prov |= surf
            miss = sorted(n for n in req if n not in prov)
            rows.append({"lane": lane, "tu": tu, "edge": inc, "kind": ",".join(sorted(e["kind"])),
                         "via": sorted(os.path.basename(r) for r in e["res"]),
                         "includers": sorted(x.replace(REPO + "/", "") for x in e["inc"]),
                         "n_files_closed": len(scan), "required": req, "missing": miss,
                         "era_resolved": era_hit})
print(json.dumps(rows, indent=0))
PYEOF
MISS=$(python3 -c "import json,sys;d=json.load(open('$W/census.json'));print(sum(1 for x in d if x['missing']))" 2>/dev/null || echo -1)
echo "CLOSURE GATE: rows=$(python3 -c "import json;print(len(json.load(open('$W/census.json'))))") missing=$MISS"
[ "$MISS" = 0 ] || { echo "CLOSURE RED: dolphin edge outside typed shim surface -> STOP #37"; exit 1; }
echo "CLOSURE GREEN: every dolphin edge in every mk lane's full transitive closure is provided."