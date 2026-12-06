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

Status: **Phase 3 — title chain advancing; repo green.** SEGA logo CLOSED (CMPR decode fixed twice — BE-u16 RGB565 endpoints + MSB-first index bits `f2e470d` — owner accepted the NEAREST settled-plate regime). R-c chrome seat LANDED `b21b669` (menu preview **19/19** on the run.sh meter, `verify_failures=0`; the reseat-1 CA-R3/CA-11 canary-design gap is resolved). **F8 font-pair seats G2–G5 LANDED (`d6be905`…`7ec89f7`, certified 2026-12-03 — signboard/small-font twin, meter receipts in the commit bodies).** Title ladder: T1 payload-arm `ba3a7a4` → T2 seat `305c9e4` (era-verbatim `initialize_lobby_title_scene` supply + GVM/PRS loader; independent claims-audit `92546f0`) → **T3 seat `eb8affe`** — HG3-282 REAL-ctor golden + canaries in tree, hg3 meter **68/67**, `g9_log` 512, full `run.sh` battery re-run green at landing (15/15 legs, 0 FAIL, integrator-same-turn). Current chain leg — **title compositor PASS-1/PASS-2 LANDED 2026-12-05** (`cd6dc20`, `8ccebae`): era menu state machine (START-open, wrap cursor with delay-6/period-1 repeat, edge-only A confirm, state-2 terminal with the pin-decoded GREEN confirmed bar — open bar amber, confirmed green, distinct sheet cells u0..48/u49..96), atomic rows 11-14, additive texture cursor bar, TScreenFade black overlay model (entry fade-in suspends input until tick 32; confirm spawns the fade-out mirror), record10 state-gated — driver battery **19/19** (the 18 plus SG-P, the particle-fan acceptance leg added at `3b51539`), three byte-locked two-source goldens REV2 — re-pinned with the **CARD-2 particle fan** (wordmark under-bar: era emitters 483/484 streak needles off the E54 walk-proven `effect_nt.gvm` slot-5 decode + 485 fog veil, anchor (320,200), LCG seed-1, GT band fit within tolerance): attract `0x07C57A8C4EDE6F88`, menu `0x41B6E6D43A624954`, scripted-timeline `0xB87CB58095DF5292`; python mirrors v4/v5/v6 REV2 fan-synced, 0-mismatch/1,228,800 B each. **W-10 RETIRED (`69527b8`)**: the half-applied era rename controller_stuff→update_controller_input, the LP64-fatal ginja header chain (reader-face shadow), six stale trace guards (#441-band decimal-literal class) and the missing PPC-FMA compat shims (`__builtin_fma` = hardware-exact single rounding) — **full `run.sh` now rc=0, 15/15 legs: first complete green at pin `1c467e8cf6`** (input_test 17/17, ladder7 62/62, title meters included; all re-run same-turn at `8ccebae`). Prior leg: **T4-synth LANDED P3-T4SYNTH-SEAT-1 `b63f51a` 2026-12-05** (T6a LANDED `baa7656`, P3-T6A-LAND-1 — plumbing-only, 15/15 legs, driver/hg3 meters Δ0, flag-0 proof banked for the T4 row; era-pin bump LANDED as PARTIAL substrate `1040c23` — gitlink+checkout `1c467e8cf6`, waiver re-stamped-with-proof `53e555d8`→`b98aea33` at tip `db9171c` (stale-checkout provenance disclosed); re-anchor SEAT-A/B LANDED (PARTIAL-2 `0bb7df8`: leg-1 regen ×5 GREEN + wiring; PARTIAL-3 `db9171c`: dl+parse rc=0, allowlist 811→685, canon Δ0 MET hg3 68/67 logo 47/41 menu 9/8); SEAT-C LANDED `29c5588` (P3-ERA-REANCHOR-4, 2026-12-03): bringup ladder5/6 CLOSED + split 10/10; window double-include CLOSED (shadow guard absorption + 7 ginja re-anchors); link CLOSED (repin machinery + boot_slice extern-C ×7); input deny-root was KEEP-certified at SEAT-C (label-move class, W-10) — **RETIRED SAME-DAY at `69527b8`**: root-caused to the half-applied era rename controller_stuff→update_controller_input + LP64-fatal ginja chain + stale trace guards + missing FMA shims; ladder7/hg3/gx_logo links UNBLOCKED, full suite rc=0 (see current chain leg); 7-suite certified lane+integrator (waiver pair `b98aea33` unmoved, units 1609, parse FAIL=507 adjudicated expected, dl/link rc=0, canon Δ0) → **T5-capture LANDED `4544973`** (genuine title face; PASS-3 bilinear `ceecf44`) → menu-interaction chain LANDED same day (`cd6dc20`/`8ccebae`/`45feccd`/`3b51539`) → owner eyeball PENDING** (`docs/p3-wake-cards-45-1.md` is the dispatch table). Real title pixels LIVE: genuine title face byte-locked since `ceecf44` (attract golden now REV2 `0x07C57A8C4EDE6F88` incl. the particle-fan under-bar, two-source python mirror, 0/1,228,800 B) with owner eyeball packs shipped; synth fail-closed legs retained alongside; full-look supply SATISFIED — `Title_eng.prs` STAGED locally 2026-12-05 (raw 294,586 B fnv1a64 0xF2BAFD5ABFA9500A; dec 984,192 B GVMH-ok; bytes gitignored, never committed) — the era loader consumes PRS/GVM as-is (A1 file-drop gate met, zero host code); genuine-pixel acceptance stays owner-eyeball gated (A2 footage pending). Era pin **HELD at `1c467e8cf6`** (gitlink==checkout); upstream **#432–#441 ALL MERGED** (current tip **`68728b91ca`**; merge CI green each; **#441 enum-naming wave, 708 files, MERGED 2026-12-05T22:13Z**) — era-pin sync HELD to the next seat-clear bump, **LOW-risk** per the band census (zero numeric-value deltas, table values 46/46 identical, all line-number cites stale/content-safe — fleet N1-BAND-CENSUS-441.md; one-bump-at-seat-clear rule, `docs/p3-pinbump-433-census-1.md`, honored); bump substrate PARTIAL-2/3 landed (`0bb7df8`, `db9171c`): regen/dl/parse GREEN; SEAT-C named residuals RESOLVED-or-KEEP-CERTIFIED at `29c5588` (input deny-root W-10 RETIRED at `69527b8` — see current chain leg) — `docs/p3-eb-land-1.md` + `29c5588` body are the row inventory.**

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
  submodule `external/pso-decomp`, pinned `1c467e8cf6` — and makes it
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

## Where the numbers actually are (legacy-anchor parse row re-stamped at SEAT-C certify per W-6 adjudication 2026-12-03; true-LP64 rows still HELD pending LP64-denominator re-baseline — W-3 partial; suite meters re-stamped at `8ccebae` 2026-12-05 — run.sh rc=0 15/15 legs same-turn (first full green including the input lane), see STATUS §10 + refresh stamps; upstream matching tree re-verified **27,572/27,572 @100.0** at `1c467e8cf6` by the 2026-12-02 recert build, DOL `0d85744b`; all integrator-run)

| meter | value |
|---|---|
| arm64_32 parse gate (legacy anchor) | **1,102 / 1,609** — `make -C build parse` @1c467e8cf6 (units = tree find; 1,680 denominator dead since pre-v5 pin, 1,601 at tip 89176df688); FAIL=507 genuine clang fails; `tools/parse_gate.py` floor 1605 = **503 above current PASS — floor re-stamp route PSO_PARSE_BASELINE=1102 (adjudication: docs/p3-w6-parse-semantics-1.md)** |
| true-LP64 parse, official adopted shape | **1,167 / 1,680 (69.5%)** — `make -C build parse-lp64`; collateral-vs-control now the **empty set** |
| true-LP64 parse, full-stack battery stance | **1,258 / 1,680** (measured `docs/p2-stitch-apply4.md`; adoption gated on the handle/adapter programs) |
| logo | era CLUT supply chain **executing and human-verified** for the CI8 signboard plate (TI 8×4 expand + RGB5A3/BE-carrier fixes per era disassembly witness — that RGB5A3 law is TLUT-only; its polarity was OWNER-CONVICTED 2026-11-30 (witness pair-renders + BB menu screenshot; 'ones on the right' = bit15=1 opaque RGB555 / bit15=0 RGBA444 + bit-replication scaling) — correction LANDED (E1 `3f453c7`: menu RB_CANARY_MAX 7→8 + case-8 CA-A3-2 rc=9 + :454 wording; E2 `aad13b8`: driver :919 comment-only insert, TI 0.2625 / CANARY 0.6851, deviation 0.000 < 0.005); R-c chrome seat LANDED (`b21b669`, 19/19, `verify_failures=0`) (`docs/p3-a3-fix-1.md`, `docs/p3-rgb5a3-witness-1.md`)); L7-P4 coherence gate with planted wrong-decode canary; **logo-exit scene structure landed**: 8-tile family-base mosaic + 32/61/32-tick fade ledger @30 Hz via the evidenced `GX_FRAMES_EXIT` regime. **CMPR DEFECT CLOSED (card `t_41325af7`, owner footage as external witness — numeric stats only, image never committed)**: disc CMPR endpoints decode as BIG-ENDIAN u16 plain RGB565, index-3 at `c0<=c1` OPAQUE BLACK (RGB565 carries no alpha — escape census 2/61→0/0); the old LE/RGB5A3-shared decode kept the white field but rendered the mark magenta (R-dominant 2895 / B 351) where the owner frame tallies **101037 B-dominant / 0 R-dominant**; post-fix the gate presents R 0 / B 3177 on a 94.43% white field. L9-U1 hue band INVERTED to footage-anchored (R-dominant ≤ 16 both sides, B ≥ 150), planted canaries x2 GPU-proven REJECTED (old law: R 2895 trips the cap; exchanged-halfword black-field model: 0.31% white trips the floor), exit suite 32/32→**33/33**; every decoded-CMPR receipt re-anchored was→now (`docs/p2-seq-1.md` §5, `docs/p2-frames-1.md` §6, `docs/p2-oracle-1.md` §6); **index-bit MSB-first fix `f2e470d`** (row-byte texel columns, GameCube hardware law; blue-bbox mean|dBlue| 16.107→8.820 @1:1) and **owner acceptance of the NEAREST settled-plate regime** (`docs/p3-seq9-drawgap-1.md` §7) — **logo CLOSED**; R-d4 band-character gates + STRIP/SMEAR canaries `bf5785c`; LINEAR (`GX_DL_FILTER`) + deflicker (`GX_DL_DEFLICKER`) kept as env-gated capability, defaults nearest/off |
| boot | first linked Mach-O, **8/8 receipts**, era PRS/heap/DVD chain end-to-end |
| suites | bring-up run.sh **GREEN 0 FAIL — 15/15 legs** (authoritative re-stamp at `8ccebae` 2026-12-05 — first full green INCLUDING the input lane post-W-10; earlier 15/15 receipts at T3 `eb8affe` predate the INPUT_OBJS cascade being reachable; seat-5 `f82e564`/receipt `c639659` and a3-fix `3f453c7`/`aad13b8` stand inside) · **rung-6 walk hg3_walk 26/26** (real dispatcher 1→0xA, exit-table fire-exactly-once, 19-root tree delete) · **rung-6 arrival hg3_trial 68/67 label/truth** (T1 payload-arm `ba3a7a4` → T2 supply `305c9e4` → T3 HG3-282 REAL-ctor golden `eb8affe`: the walk mints `TTitleScene` whose ctor executes the era VERBATIM slice with 9-note witness + wrong-parent/NULL-parent canaries that trip by design; P2-FONT-F7 language-set chain LIVE: era TLUT banks byte-exact, tmp_buf 0x40000 boot-supply law, F7f un-supplied canary trips in-run) · HG-1 29/29 · HG-2 270/270 · ladder7 62/62 · display-list 210/210 · window era FIXTURE 13/13 + GENUINE 13/13 + FRAMES 24/24 + frames+exit **37/37** + menu preview **19/19** (R-b font `a6ebb43`; a3-fix roster 1..8 + case-8 CA-A3-2; R-c chrome seat `b21b669` — run.sh printf is the true meter) + settled pair nearest 25/25 / linear 25/25 (`bf5785c`) (CMPRBE: +L9-U3 old-law canary leg; SEQ6: +L9-S1 seam gate — run_window.sh covers the FIXTURE + AV-1 legs only; genuine/frames legs run via local_assets env exports, `host/gx/preview/preview.sh logo-genuine`, `docs/p2-seq-1.md` §4/§6) · AV-1 10/10 · VI both branches · link 8/8 — receipts `docs/p2-hg3-1.md`, `docs/p2-hg3-2.md`, `docs/p2-seq-1.md`, `docs/p2-frames-1.md` |
| waiver machine | CURRENT (disk-meter, re-measured at HEAD `db9171c` 2026-12-02): **2,558 waived / 1,553 types** (`build/waivers/waiver-status.txt` ACTIVE row) — RE-STAMPED-WITH-PROOF `53e555d8`→`b98aea33` by seat-B: old pin was scanned on the stale 8369a016f checkout (8 revs behind; TSVs unchanged), regen at tip==checkout 1c467e8cf6 is era truth; 19 ginja-middleware types RUNTIME-WAIVE POW-WIDTH (`data/verdict-resolutions-9.tsv`); file==pin MET. Historical prints 2,513/1,536, 2,924/1,549 (pre-bump) and pre-v5 2,946/3,333 superseded, never the live meter; pinned `b98aea33cbadc65de2d00546e4849321a88398816c3e08d8bf6b5d6946725a91` (`host/bringup/waiver-header.sha256`) |
| residual classes (measured, owned) | apply-8 LP64 FAIL=513, first-error partition: NJS wall 485 · FloorPop 9 · musyx 2 named · named tail 17 (`docs/p2-stitch-apply8.md` §Battery, `docs/p2-tail-2.md` §1); inert supply authored: adapter-queue 169 rows/673 sites batch-1 top-30 (`docs/p2-adapter-queue-1.md` §0-1), runtime-gated handle rows 258 (`docs/p2-apply7-recensus.md` §3) · packets/PppFrame/MWCC-asm/musyx-main all landed |
| R-c / multibind — CLOSED (2026-12-02) | engine multi-bind **LANDED** `2082ffb` (segment table + generation ring) · rc2-retype `aef5e5e` (LIST-D geometry era-true; 7 want rows to interior texels) · reseat-1 `579217b` STOPPED on the CA-R3/CA-11 canary-design gap → **RESOLVED by reseat-2 `b21b669`**: menu 19/19, 0 MISMATCH, stats green `verify_failures=0`, driver 616L, trio committed, `run.sh` rc=0 — R-c' retired, chain woke forward · upstream #432/#433 **MERGED** (bump census `docs/p3-pinbump-433-census-1.md` gates the single seat-clear bump)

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
[`external/pso-decomp`](https://github.com/zeroz41/pso-decomp) (pinned `1c467e8cf6`;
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

1. **Now**: era pin **`1c467e8cf6`** — bump substrate LANDED `1040c23`; **re-anchor SEAT-A/B LANDED** (`0bb7df8` regen+wiring, `db9171c` waiver restamp `b98aea33` + dl/parse rc=0 + allowlist 685, canon Δ0 MET) — **SEAT-C LANDED `29c5588` (P3-ERA-REANCHOR-4)**: named residuals resolved or KEEP-certified, 7-suite certified (integrator re-run same-day: waiver pair unmoved, units 1609, parse FAIL=507 adjudicated expected per `docs/p3-w6-parse-semantics-1.md`, split 10/10, dl/link rc=0, canon Δ0; input deny-root + its INPUT_OBJS cascade = upstream label move, W-10 ask posture, zero host churn) — `docs/p3-eb-land-1.md` + `29c5588` body are authority. Upstream **#432–#440 ALL MERGED** (matching tree re-verified 27,572/27,572 @100.0 at new pin, 2026-12-02 recert, DOL `0d85744b`; current tip **`68728b91ca`** — **#441 enum-naming wave MERGED 2026-12-05T22:13Z**); era-pin sync decision: **HELD to next seat-clear bump, now LOW-risk + cheap** (band census: 7 commits/2,567 files, ZERO numeric-value deltas, table values 46/46 identical, all line-number cites stale/content-safe — fleet N1-BAND-CENSUS-441.md) (options A/B priced in `fleet/cards-20261203/H3-bump-dossier.md`; superseded by wave-B re-measurement `fleet/cards-20261204/D-H10-b-bump-recipe.md`). Chain position: BK landed `203f05b`; **T6a landed `baa7656` → T4-synth LANDED P3-T4SYNTH-SEAT-1 `b63f51a` (title surface LIVE, 8-subject alternation) → T5-capture LANDED `4544973` (PASS-3 bilinear `ceecf44`) → MENU PASS-1/PASS-2 + cadence FIX1 + particle fan LANDED (`cd6dc20`..`3b51539`, battery 19/19) → owner eyeball PENDING; next build legs: pad-to-window wiring + flag-4 confirm-teardown** per the wake-cards table (`docs/p3-wake-cards-45-1.md`); title full-look = `Title_eng.prs` STAGED 2026-12-05 (A1 file-drop gate met, loader ready; receipt 0xF2BAFD5ABFA9500A); supply asks sheet `docs/p3-supply-ask-1.md` (row-count token retired: the sheet carries no live OPEN-class markers as of the 20261203 E12 sweep — treat its own section statuses as authority) + B-1 quality-gate thread pending owner send.
2. **Next**: title interactivity — pad-to-window wiring feeding the landed menu state machine (era pump chain input_test 17/17 already green); then the era-true confirm chain (E59/E60 seat maps, pin-verified): **title confirm dispatches GAME-MODE scenes, not char-select** (`state_handler_pmf_table[4]` = chg_game_mode/game_mode_change/request_change/keyboard, TTitleScene.cpp:93-98) — char-create is queued by the **opening movie** (OpeningMovie.cpp:145) or reached via slot-select (TAdSinglePlyChrSelectGC.cpp:107), so the honest chain is confirm -> offline-seq + flag-4 teardown -> opening-movie/stub -> CharCreateScene (TChCrCharSelect, ccconsole_e.GVM staged, title-eng grammar per E56); uaddr-handle program (parse-clean → runtime-correct), link scale-up from the
   boot slice toward real game frame states, MusyX host-shim audio.
3. **Later**: char-select → first area (title moved up to row 2). Playable single-player is the milestone;
   online is a separate program. No dates promised.

## History

Dated public stamps (multi-bind, reseat, upstream, supply) live in `docs/STATUS.md` §10 and the `P3-PUBLIC-STATUS-*` / `P3-ERRATA-STAMP-*` commit trail on this file — the README body above is always reconciled in place, never append-stamped.

## License

MIT (matching upstream pso-decomp). Game content is never included.

