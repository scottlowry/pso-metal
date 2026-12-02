# pso-metal

> ## ⚠️ Everything in this repository is AI-generated.
> Every line of code, every document, every commit — written by AI agents (a fleet of
> Hermes subagents coordinated by an integrator agent) under the direction and review of
> **Scott Lowry**. Humans have review authority; no human has typed a line of this code.
> PRs from agents: please follow [`AGENTS.md`](AGENTS.md). PRs from humans:
> [`CONTRIBUTORS.md`](CONTRIBUTORS.md).

Native recompiler port of **Phantasy Star Online Episode I & II Plus** (GameCube,
`GPOE8P`) for **Apple Silicon**, rendering through **Metal**. Built *on* — not forked
from — [`zeroz41/pso-decomp`](https://github.com/zeroz41/pso-decomp), consumed as a
pinned read-only input.

Status: **Phase 3 — SEGA-logo CLOSED: CMPR decode fixed twice (BE-u16 RGB565 endpoints, card t_41325af7; MSB-first index bits, `f2e470d`) and the owner accepted the NEAREST settled-plate regime (`docs/p3-seq9-drawgap-1.md` §7); R-d4 band-character gates with STRIP/SMEAR canaries landed (`bf5785c`); LINEAR filter + era deflicker ship as env-gated capability (defaults nearest/off). Title chain: census landed, T1 payload-arm landed (`ba3a7a4`) — the walk now mints `TTitleScene`; T2–T5 sheets typed. Input: trial-live (`6e40264`); title START-press mapped per T5 census. Era pin `8369a016f` (#426–#429 band); current HEAD **green** — seat-5 landed `f82e564` (merged v7–v11 batch; integrator-verified `run.sh` rc=0, receipt `c639659`; the v6 typed D3+body-sweep fix-forward rode inside it); a3-fix E1+E2 landed since (`3f453c7`/`aad13b8`; `run.sh` rc=0 same-run, TI 0.2625 / CANARY 0.6851, menu preview 14/14 incl. id-8 CA-A3-2 canary — leg-count held 13/13) — upstream #424 (v6 §2 correction) moved the sole `0x80001800` window literal `prs.cpp`→`prs.h`; boot-chain ladders green through the 2026-11-30 rung-band receipts (`bf5785c`/`ba3a7a4`); title screen = next milestone (STATUS §10, `docs/p3-repin-426-2-seat-stop-1.md`).**

**[2026-12-02 update — multi-bind / reseat / upstream / supply.]** Engine multi-bind LANDED `2082ffb` (per-display-list-call segment table + generation-keyed texture store; integrator-verified `run.sh` rc=0 / BRINGUP GREEN; gx_dl + preview logo / logo-genuine / frames-genuine delta-zero); rc2-retype `aef5e5e` adjudicated the 7-cell sheet dispute WANT-side (LIST-D geometry proven era-true, STAYS; only the 7 want rows retype to interior texels); reseat attempt `579217b` STOPPED PARTIAL — menu 18/19, 0 MISMATCH, 24/24 exact readback, stats green, `run.sh` rc=0 — sole FAIL leg CA-R3/CA-11 (canary-design gap under the call-time-generation law; adjudication in flight — **not resolved**); trio left dirty, uncommitted. Upstream pin still HELD @`8369a016f` — #432 ANCHOR-THREAT (`9f662b1`: both anchor homes restructured, 26/26 overlap touched, `-sym` rebuilds every TU); bump gated on land-or-die. Supply: 24 owner asks OPEN (`33f5fd5`), Title_eng bytes (A1) top blocker.

Era texture-supply code (`init_and_load_tlut` → GVRT/GVPL chain → CLUT expand) executes
natively end-to-end in real era call order into a Metal drawable. The genuine
disc signboard plate renders correctly: the two-era defect (flat-vs-**TI 8×4**
texel addressing + RGB5A3 bit-widths, root-caused via the era `GXGetTexBufferSize`
disassembly) is fixed, the fix byte-matches the candidate the owner identified on
the decode board, and a new coherence gate ships with a wrong-decode canary that
fails by design (`docs/p2-oracle-1.md` §5; issue #8 closed). **[2026-12-01: that
plate's COLOR pass ran through the owner-convicted RGB5A3 polarity — structure
stands; the a3-fix seat landed the correction (E1 `3f453c7`: menu RB_CANARY_MAX 7→8, case-8 CA-A3-2 rc=9, :454 wording; E2 `aad13b8`: driver :919 comment-only insert, TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005).]**
The first linked LP64 Mach-O boots the era logic with 8/8 receipts.

## What this is / isn't

- **Not an emulator.** PSO's decompiled C/C++ is compiled natively for arm64; the PPC
  GX/DSP/OS service calls are re-implemented against Metal, AVAudioEngine, and POSIX.
  "The game, rebuilt" — not "the console, simulated."
- **Not a decompilation.** Byte-matching the era binary is
  [`zeroz41/pso-decomp`](https://github.com/zeroz41/pso-decomp)'s job (100% matched).
  This repo takes that decomp as a **pinned input** — now vendored as the git
  submodule `external/pso-decomp`, pinned `8369a016f` — and makes it
  *run* on a machine that was never a GameCube.
- **Bring your own content.** No game assets, ROMs, or ISOs here, ever — not in any
  commit, past or future. Everything under `host/bringup/fake_disc/` is synthetic —
  hand-constructed micro-fixtures or generator-reproducible files (regeneration is
  byte-identical; see that directory's README for each file's provenance). Real game
  data stays on the owner's disk and is referenced by hash only.

## The approach (as measured)

1. **Two ABIs, honestly separated.** `arm64_32` (ILP32) reproduces the era data model as
   a *parse-probe target only* — it cannot link on macOS. The runtime is LP64, where
   every layout assert must be *earned*: a fail-closed per-type waiver machine
   (`build/gen_waivers.py`, 8-source verdict corpus, deny-root list that can never be
   overridden by a mislabeled row) neutralizes only RAM-only layouts. FORMAT-KEEP types
   (wire/save/disc byte images) stay compile-honest forever.
2. **Parse ≠ correct.** Passing `-fsyntax-only` under the rebind regime means
   *compilable*, not runtime-correct. Pointer-in-u32 sites (the Ninja handle regime)
   carry their own obligations: guest↔host address translation at stamped boundaries
   (`compat/njs/`, per-TU C++-only allow-list), loader stamping, and a handle program —
   tracked, not hand-waved.
3. **Executing code arrives as verbatim slices.** Era functions are extracted
   byte-verbatim from the pinned decomp tree at build time by guarded generators
   (anchor checks fail loud on drift); host code supplies prelude seams, never
   re-authored game logic. Goldens are hand-traced from the era PPC disassembly so
   tests cannot share bugs with the ported code.
4. **Big-endian bounded.** 629 hazard files indexed (`tools/be_scan.py`); wire/save
   bytes stay byte-true through a proven swap layer (`compat/pso_byteswap.h`, 38/38
   incl. UBSan); live dangerous sites: few and named.

## Where the numbers actually are (2026-12-02; parse meters at the pre-v5 pin, suite meters = last green receipts at pre-v5 HEADs `bf5785c`/`ba3a7a4` — current HEAD green post-landing (seat-5 `f82e564`, receipt `c639659`; a3-fix E1+E2 `3f453c7`/`aad13b8`, run.sh rc=0 same-run, TI 0.2625 / CANARY 0.6851), see STATUS §10; all integrator-run)

| meter | value |
|---|---|
| arm64_32 parse gate (legacy anchor) | **1,605 / 1,680** — `tools/parse_gate.py` floor 1605 |
| true-LP64 parse, official adopted shape | **1,167 / 1,680 (69.5%)** — `make -C build parse-lp64`; collateral-vs-control now the **empty set** |
| true-LP64 parse, full-stack battery stance | **1,258 / 1,680** (measured `docs/p2-stitch-apply4.md`; adoption gated on the handle/adapter programs) |
| logo | era CLUT supply chain **executing and human-verified** for the CI8 signboard plate (TI 8×4 expand + RGB5A3/BE-carrier fixes per era disassembly witness — that RGB5A3 law is TLUT-only; its polarity was OWNER-CONVICTED 2026-11-30 (witness pair-renders + BB menu screenshot; 'ones on the right' = bit15=1 opaque RGB555 / bit15=0 RGBA444 + bit-replication scaling) — correction LANDED (E1 `3f453c7`: menu RB_CANARY_MAX 7→8 + case-8 CA-A3-2 rc=9 + :454 wording; E2 `aad13b8`: driver :919 comment-only insert, TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005); R-c chrome seat armed (arm card `10ee3ac`) (`docs/p3-a3-fix-1.md`, `docs/p3-rgb5a3-witness-1.md`)); L7-P4 coherence gate with planted wrong-decode canary; **logo-exit scene structure landed**: 8-tile family-base mosaic + 32/61/32-tick fade ledger @30 Hz via the evidenced `GX_FRAMES_EXIT` regime. **CMPR DEFECT CLOSED (card `t_41325af7`, owner footage as external witness — numeric stats only, image never committed)**: disc CMPR endpoints decode as BIG-ENDIAN u16 plain RGB565, index-3 at `c0<=c1` OPAQUE BLACK (RGB565 carries no alpha — escape census 2/61→0/0); the old LE/RGB5A3-shared decode kept the white field but rendered the mark magenta (R-dominant 2895 / B 351) where the owner frame tallies **101037 B-dominant / 0 R-dominant**; post-fix the gate presents R 0 / B 3177 on a 94.43% white field. L9-U1 hue band INVERTED to footage-anchored (R-dominant ≤ 16 both sides, B ≥ 150), planted canaries x2 GPU-proven REJECTED (old law: R 2895 trips the cap; exchanged-halfword black-field model: 0.31% white trips the floor), exit suite 32/32→**33/33**; every decoded-CMPR receipt re-anchored was→now (`docs/p2-seq-1.md` §5, `docs/p2-frames-1.md` §6, `docs/p2-oracle-1.md` §6); **index-bit MSB-first fix `f2e470d`** (row-byte texel columns, GameCube hardware law; blue-bbox mean|dBlue| 16.107→8.820 @1:1) and **owner acceptance of the NEAREST settled-plate regime** (`docs/p3-seq9-drawgap-1.md` §7) — **logo CLOSED**; R-d4 band-character gates + STRIP/SMEAR canaries `bf5785c`; LINEAR (`GX_DL_FILTER`) + deflicker (`GX_DL_DEFLICKER`) kept as env-gated capability, defaults nearest/off |
| boot | first linked Mach-O, **8/8 receipts**, era PRS/heap/DVD chain end-to-end |
| suites | bring-up run.sh **GREEN 0 FAIL** (last full receipts @`bf5785c`/`ba3a7a4`; **post-landing HEAD green** — seat-5 `f82e564` landed, receipt `c639659`; a3-fix E1+E2 `3f453c7`/`aad13b8` landed (run.sh rc=0 same-run, TI 0.2625 / CANARY 0.6851)) · **rung-6 walk hg3_walk 26/26** (real dispatcher 1→0xA, exit-table fire-exactly-once, 19-root tree delete) · **rung-6 arrival hg3_trial 63/63** (T1 payload-arm `ba3a7a4`: the walk mints `TTitleScene`; trial scene minted through the real chain — one-behind sync law live, honest-quit + audio-dark + un-armed canaries trip as designed; P2-FONT-F7 language-set chain LIVE: era TLUT banks byte-exact, tmp_buf 0x40000 boot-supply law, F7f un-supplied canary trips in-run) · HG-1 29/29 · HG-2 270/270 · ladder7 62/62 · display-list 210/210 · window era FIXTURE 13/13 + GENUINE 13/13 + FRAMES 24/24 + frames+exit **37/37** + menu 13/13 (R-b 'PSO EP' font `a6ebb43`; roster 1..8 post-E1 — case-8 CA-A3-2 rc=9; preview 14/14 post-E2 — leg-count held 13/13) + settled pair nearest 25/25 / linear 25/25 (`bf5785c`) (CMPRBE: +L9-U3 old-law canary leg; SEQ6: +L9-S1 seam gate — run_window.sh covers the FIXTURE + AV-1 legs only; genuine/frames legs run via local_assets env exports, `host/gx/preview/preview.sh logo-genuine`, `docs/p2-seq-1.md` §4/§6) · AV-1 10/10 · VI both branches · link 8/8 — receipts `docs/p2-hg3-1.md`, `docs/p2-hg3-2.md`, `docs/p2-seq-1.md`, `docs/p2-frames-1.md` |
| waiver machine | 2,946 / 3,333 asserts over 1,549 types, sha-pinned (D8) across three verify guards; at-pin `8369a016f` regen 2,924/3,468/1,549 ruled CORRECT-BY-LAW (v6 §5) — landed inside seat-5 `f82e564`; pinned `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` (`host/bringup/waiver-header.sha256`, verified same-turn at HEAD) |
| residual classes (measured, owned) | apply-8 LP64 FAIL=513, first-error partition: NJS wall 485 · FloorPop 9 · musyx 2 named · named tail 17 (`docs/p2-stitch-apply8.md` §Battery, `docs/p2-tail-2.md` §1); inert supply authored: adapter-queue 169 rows/673 sites batch-1 top-30 (`docs/p2-adapter-queue-1.md` §0-1), runtime-gated handle rows 258 (`docs/p2-apply7-recensus.md` §3) · packets/PppFrame/MWCC-asm/musyx-main all landed |
| R-c / multibind (2026-12-02) | engine multi-bind **LANDED** `2082ffb` (segment table + generation ring; run.sh rc=0 / BRINGUP GREEN; gx_dl + preview logo / logo-genuine / frames-genuine delta-zero — menu 17/19 at landing: 7 MISMATCH rows ±0 chrome-region, sheet-dispute, NOT a regression) · rc2-retype `aef5e5e` WANT-side adjudication (LIST-D geometry era-true, stays; 7 want rows retyped to interior texels) · reseat `579217b` STOP PARTIAL — 18/19, 0 MISMATCH, 24/24 exact readback, stats green (vtxdesc_cmds=3 dl_calls=3 verts=100 tris=50 verify_failures=0), run.sh rc=0 — sole FAIL CA-R3/CA-11 (call-time-generation canary-design gap; adjudication in flight, NOT resolved); trio dirty uncommitted |

The `docs/p2-*.md` series is the working ledger — every claim above has a receipt file
and a re-run command. "Almost matches" does not count here; gates print numbers or the
change doesn't land.

## Layout

| dir | contents |
|---|---|
| `host/bringup/` | executing bring-up ladders 1–7 (crt0/arena → PRS → GSL/GVRT → texture supply → consumer chain → logo driver → frame-loop legs) + generators + fake_disc fixtures |
| `host/gx/` | GX→Metal re-host: display-list replay, window/VI regimes, logo driver + readback gates |
| `host/link/` | first-link boot slice (Mach-O receipts) |
| `compat/` | parse-world machinery: collision pin (`collision/`), era-type rebinds (`repin/`), NJS handle shadows (`njs/`), era-model shadows (`net/`, `packets/`, `musyx/`, `dialect/`, `chorus/`), byteswap layer |
| `build/` | parse batteries (both ABIs), fail-closed waiver generator + per-TU NJS allow-list, gates |
| `data/` | verdict corpus TSVs (the waiver machine's authority), hazard indices, link-deps |
| `docs/` | the ledger: `p1-*` (formats/abi/build-system/init-ledger), `p2-*` (per-lane receipts, stitch apply series, contracts) |
| `probes/ spike/ tools/ tests/` | measurement runners, proofs-of-feasibility, gates (`parse_gate.py`, `link_hygiene.sh`, `be_scan.py`), byteswap tests |

## Building

Prereqs: Apple Silicon, Xcode clang, python3.9+. This repo **does not contain the game
code** — the era decomp is vendored as the git submodule
[`external/pso-decomp`](https://github.com/zeroz41/pso-decomp) (pinned `8369a016f`;
`git submodule update --init`). Every build and parse lane (bringup, gx/dl, gx_window,
the parse batteries) defaults `DECOMP_ROOT` to that repo-relative path — an
explicit/exported `DECOMP_ROOT` still overrides for a different world (the decomp itself
requires your own legally-obtained disc to produce):

```sh
make -C build parse DECOMP_ROOT=external/pso-decomp       # arm64_32 legacy gate
make -C build parse-lp64 DECOMP_ROOT=external/pso-decomp  # true LP64 battery
python3 tools/parse_gate.py                            # regression floor
bash host/bringup/run.sh                               # executing-logic suites (ladders 1-7)
bash host/gx/run_window.sh                             # logo-visible gates: FIXTURE + AV-1 regimes
make -f host/link/link.mk run                          # first-link boot slice receipts
```

The genuine disc-art logo gate is NOT in run_window.sh: it runs via env exports against
machine-local `host/bringup/local_assets` (assets gitignored, never committed) —
`GX_LOGO_GVR`/`GX_LOGO_GVP` via `host/gx/preview/preview.sh logo-genuine`, plus
`GX_FRAMES_GVM`/`GX_FRAMES_SLICES`/`GX_FRAMES_EXIT` for the frames/exit legs
(`docs/p2-seq-1.md` §4).

The suites pin the decomp input by sha (AB manifests) and **fail loud on drift** — that
is a feature; see `docs/p1-buildsystem.md` and `docs/p2-stitch-apply*.md`.

## Roadmap (honest)

1. **Now**: era pin `8369a016f` (#426–#429 band). Current HEAD is **green** — seat-5 landed
   `f82e564` (merged v7–v11 batch; integrator-verified `run.sh` rc=0, receipt `c639659`; the v6
   typed D3+body-sweep fix-forward rode inside it; a3-fix E1+E2 landed since (`3f453c7`/`aad13b8`,
   run.sh rc=0 same-run)) (`docs/p3-repin-426-2-seat-stop-1.md`, STATUS §10).
   Title screen = next milestone. Seat queue (`docs/p3-morning-pack-1.md` §8): **a3-fix LANDED**
   (decoder-law flip; E1 `3f453c7` + E2 `aad13b8`, `docs/p3-a3-fix-1.md`) ahead of **R-c chrome seat** —
   armed (arm card `10ee3ac`); the typed trio sits uncommitted at this HEAD (R-c dispatching);
   RGB5A3 polarity owner-convicted 2026-11-30, corrected 2026-12-01; **title ladder T2–T5** — presheets + T5 census typed
   (`docs/p3-t2-presheet-1.md`..`docs/p3-t4-presheet-1.md`, `docs/p3-t5-census-1.md`), T1 landed
   (`ba3a7a4`: the walk mints `TTitleScene`); synthetic title supply lane live
   (`docs/p3-title-supply-1.md`). **Supply**: 13-file owner staging ask with priority-3 top set
   (`docs/p3-supply-ask-1.md`). Logo owner-accepted in the NEAREST settled-plate regime
   (`docs/p3-seq9-drawgap-1.md` §7); input trial-live (`6e40264`, hg3_input 17/17), title
   START-press mapped per T5 census. Long-tail class census continues. Upstream **#432/#433 both OPEN**
   (heads moved since the census: #432 `600df0d1`, #433 `7821aaa2` retitled — both MERGEABLE/CI-pass,
   26-file overlap, 5 conflict files file-level still present); pin **HELD @`8369a016f`** — census verdict
   HOLD-STILL-STRONGER (`docs/p3-433-census-1.md`, superseded-prescreen per
   `docs/p3-openset-prescreen-2.md`); bump gated on land-or-die.
2. **Next**: uaddr-handle program (parse-clean → runtime-correct), link scale-up from the
   boot slice toward real game frame states, MusyX host-shim audio.
3. **Later**: title → char-select → first area. Playable single-player is the milestone;
   online is a separate program. No dates promised.

## License

MIT (matching upstream pso-decomp). Game content is never included.

---
**P3-ERRATA-STAMP-2 (2026-12-02) — README stop-datum omission.** Roadmap line 131 ("the typed trio sits uncommitted at this HEAD (R-c dispatching)") is true but omits the landed stop-datum.
Corrected: trigger `2082ffb` P3-RD-MULTIBIND-1 LANDED; stop-datum `0d27f31` P3-MULTIBIND-STOP-1 (menu 17/19, 7 MISMATCH rows ±0 chrome-region, sheet-dispute NOT a regression, R-c' NOT seated, no want-retype, no 19/19 PASS row) — do not quote 19/19 PASS as current truth.
Re-check: `git log -1 --grep '^P3-MULTIBIND-STOP-1' HEAD` → `0d27f31`; `git status --porcelain` → 3 M trio only.

---
**P3-ERRATA-STAMP-6 (2026-12-02) — README ownership flag (NOT a content fix).** README.md (and docs/STATUS.md) were sibling-owned R-c seat-lane payload at `c84a08b` intake; committed by the public-status lane (`8b19ede`), later re-dirtied by the R-c lane, now clean — integrator must confirm the R-c lane's disposition of the README/STATUS dirt (revert/discard); this stamp is a flag only.
Corrected fact: file is clean at HEAD (`git status --porcelain` shows no M for README.md); ownership ambiguity unresolved — no content claim here is authoritative on disposition.
Re-check: `git log --oneline -1 -- README.md` → `8b19ede`; `git status --porcelain -- README.md` → empty.

---
**P3-PUBLIC-STATUS-3 (2026-12-02) — public-repo freshness stamp (append-only).** README status paragraph + numbers table rows + STATUS §10 refreshed with the landed multi-bind / reseat / upstream / supply facts: engine multi-bind `2082ffb` (segment table + generation ring; run.sh rc=0 / BRINGUP GREEN; gx_dl + preview logo / logo-genuine / frames-genuine delta-zero; menu 17/19 at landing — 7 MISMATCH rows ±0 chrome-region, sheet-dispute, NOT a regression); rc2-retype `aef5e5e` WANT-side adjudication (LIST-D geometry proven era-true, STAYS); reseat `579217b` STOP PARTIAL — menu 18/19, 0 MISMATCH, 24/24 exact readback, stats green, run.sh rc=0 — sole FAIL CA-R3/CA-11 (call-time-generation canary-design gap; adjudication in flight — **not resolved**); trio left dirty uncommitted. Upstream pin HELD @`8369a016f` — #432 ANCHOR-THREAT `9f662b1` (both anchor homes restructured, 26/26 overlap touched, `-sym` rebuilds every TU); #433 OPEN. Supply: 24 owner asks OPEN (`33f5fd5`), Title_eng bytes (A1) top blocker.
Corrected stale claim: roadmap line 131 ("the typed trio sits uncommitted at this HEAD (R-c dispatching)") is stale — R-c' did NOT seat; the reseat STOPPED PARTIAL (`579217b`); menu 18/19, not "dispatching", not 19/19 PASS. Do NOT quote 19/19 PASS as current truth.
Re-check: `git log -1 --grep '^P3-RD-MULTIBIND-1' HEAD` → `2082ffb`; `git log -1 --grep '^P3-RC-RESEAT-1' HEAD` → `579217b`; `git log -1 --grep '^P3-RC2-RETYPE-1' HEAD` → `aef5e5e`; `git log -1 --grep '^P3-432-SYM-IMPACT-1' HEAD` → `9f662b1`; `git log -1 --grep '^P3-SUPPLY-ASK-2' HEAD` → `33f5fd5`; `git status --porcelain` → 3 M trio only (plus this lane's own README.md / docs/STATUS.md).
