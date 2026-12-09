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
pinned, read-only input.

## Where things stand

The title screen works. Real era code — the same logic the GameCube disc ran — executes
natively on Apple Silicon in the original call order and paints a byte-locked image: the
SEGA logo video, the genuine title artwork, the menu, and (since 2026-12-06) a keyboard
or GameCube pad navigating that menu with the era's own repeat cadence. It is Phase 3:
the title chain is advancing and the repo is green — but this is still a bring-up
project, not a playable game.

In order of what got us here:

- **Logo video** — the real disc-format decode, fixed twice (big-endian RGB565
  endpoints, then MSB-first index bits at `f2e470d`) and accepted by the owner's own
  footage as the external witness (`docs/p2-seq-1.md` §5, `docs/p2-oracle-1.md` §6).
- **Menu chrome and fonts** — the era's signboard/small-font pair, seats G2–G5 landed
  and certified (`b21b669`, `d6be905`…`7ec89f7`); the RGB5A3 polarity fix that came out
  of an owner conviction rides at `3f453c7`/`aad13b8` (`docs/p3-a3-fix-1.md`).
- **Title scene** — the era's real scene constructor runs verbatim, guarded by golden
  witnesses and canaries that fail by design (ladder T1 `ba3a7a4` → T2 `305c9e4`,
  claims-audit `92546f0` → T3 `eb8affe`).
- **Title pixels and compositor** — genuine face byte-locked since the capture/T5
  landing (`4544973`/`ceecf44`), then the era menu state machine: START opens, cursor
  wraps with the original delay-6/period-1 repeat, A confirms edge-only, fades in/out,
  wordmark particle fan (`cd6dc20`, `8ccebae`, cadence fix `45feccd`, `3b51539`). Plumbing seats BK `203f05b`, T6a
  `baa7656`, and T4-synth `b63f51a` (title surface live, 8-subject alternation; synth
  fail-closed legs retained alongside the genuine ones).
- **Real input, today** — controller bits are pumped into the game's own input ring and
  the menu responds (`a1797c6`, suite green same-turn).
- **Owner acceptance pending** — a human is still supposed to look at this thing; the
  eyeball packs are shipped, the verdict is outstanding, and screen-footage acceptance
  (A2) rides on it (`docs/p3-wake-cards-45-1.md` is the dispatch table).

The numbers behind that story, all run by the integrator on the committed tree:

| meter | current value |
|---|---|
| full bring-up suite `host/bringup/run.sh` | **rc=0, 15/15 legs** (first full green at `8ccebae`, still true at today's tip; 14 `EXIT=` lines in the file face, 15 in a green log — both faces are correct) |
| title-screen check battery | **19/19**, zero new-check drift since pad wiring landed |
| byte-locked screens, two-source python mirrors, 0 mismatch / 1,228,800 B each | attract `0x07C57A8C4EDE6F88` · menu `0x41B6E6D43A624954` · scripted timeline `0xB87CB58095DF5292` |
| canonical meter trio | `hg3` **68/67** (label/truth) · logo **47/41** · menu **9/8** |
| input pump lane `input_test` | **17/17** |
| era scene construction `hg3_trial` | REAL-ctor golden + wrong-parent/NULL-parent canaries; `g9_log` sized 512 per era law (`docs/p2-hg3-1.md`, `docs/p2-hg3-2.md`) |
| ladders + suites | `hg3_walk` 26/26 · HG-1 29/29 · HG-2 270/270 · `ladder7` 62/62 · display-list 210/210 · window fixture+genuine 13/13+13/13 · frames 24/24 · frames+exit 37/37 · logo exit suite 33/33 · menu preview 19/19 · settled pair 25/25 · AV-1 10/10 · link 8/8 (`docs/p2-seq-1.md`, `docs/p2-frames-1.md`) |
| upstream matching tree | **27,572 / 27,572 (100.0%)** decomp functions matched — re-verified at the pin (2026-12-02 recert, DOL `0d85744b`) |
| compile-parses | legacy anchor `arm64_32`: **1,102 / 1,609** (507 genuine clang fails; floor re-stamp route in `docs/p3-w6-parse-semantics-1.md`) · true-LP64 official: **1,167 / 1,680 (69.5%)** · full-stack stance: **1,258 / 1,680** (gated on the handle/adapter programs) |
| layout-waiver machine | **2,558 waived / 1,553 types**, fail-closed, header pinned at `b98aea33`; live disk-meter `build/waivers/waiver-status.txt` |
| render capabilities, env-gated | bilinear filter (`GX_DL_FILTER`) and deflicker (`GX_DL_DEFLICKER`) default nearest/off; band-character gates + STRIP/SMEAR canaries at `bf5785c` |

Every row has a receipt file under `docs/` and a re-run command; "almost matches" does
not count here — gates print numbers or the change doesn't land. The dated running log,
including holds and decisions in flight, is [`docs/STATUS.md`](docs/STATUS.md) §10; this
README is always reconciled in place, never append-stamped.

## What this is / isn't

- **Not an emulator.** PSO's decompiled C/C++ is compiled natively for arm64; the PPC
  GX/DSP/OS service calls are re-implemented against Metal, AVAudioEngine, and POSIX.
  "The game, rebuilt" — not "the console, simulated."
- **Not a decompilation.** Byte-matching the era binary is
  [`zeroz41/pso-decomp`](https://github.com/zeroz41/pso-decomp)'s job (100% matched).
  This repo takes that decomp as a **pinned input** — vendored as the git submodule
  `external/pso-decomp` — and makes it *run* on a machine that was never a GameCube.
- **Bring your own content.** No game assets, ROMs, or ISOs here, ever — not in any
  commit, past or future. Everything under `host/bringup/fake_disc/` is synthetic
  (hand-built micro-fixtures or generator-reproducible files; regeneration is
  byte-identical — see that directory's README for each file's provenance). Real game
  data stays on the owner's disk and is referenced by hash only.

## The approach

Two ABIs stay honestly separated. `arm64_32` reproduces the era data model but is a
parse-probe only — it cannot link on macOS. The runtime is LP64, where every
memory-layout assumption must be *earned* or waived by a fail-closed machine whose only
job is neutralizing RAM-only layouts; anything that crosses the wire, a save file, or a
disc image stays byte-honest forever.

Passing the parser never means "correct." Pointer-in-u32 handle sites carry their own
guest↔host translation obligations (stamped boundaries, per-TU allow-lists, a handle
program) — tracked, not hand-waved.

Game logic arrives only as byte-verbatim slices extracted from the pinned decomp tree at
build time; guarded generators fail loud on drift, host code supplies prelude seams and
never re-authors game logic, and golden values are hand-traced from the era PPC
disassembly so a test can't share a bug with the code it tests. Big-endian trouble is
bounded and measured: 629 hazard files indexed (`tools/be_scan.py`), byte-true swap
layer at 38/38 under UBSan.

Known leftovers, named and owned: the LP64 parse failures partition into the NJS handle
wall (485), FloorPop (9), musyx (2), and a 17-TU tail; the inert-supply side holds
adapter-queue work (169 rows / 673 sites) and runtime-gated handle rows (258). Packets,
PppFrame, MWCC-asm, and musyx-main are already landed.

## The era pin

Upstream development continues, so the pin is a decision, not an accident. This repo
stands at era commit **`1c467e8cf6`** (gitlink == checkout, verified same-turn at every
landing). Upstream is at **`1b821f61b8`**: the `#432`–`#447` band is merged,
including the 708-file enum-naming wave, the 2026-12-06 vfunc-clean pass (maintainer-
reported: debt 2,627→1,930, units 1,774→1,770, `PsoV3.dol` unchanged, 100% matched),
the 1,264-file state/mode/step naming pass, and a second vfunc-clean (all merged by
2026-12-08). The pinned gap is now thirteen commits; census value-safety is proven for
`#435`–`#441` (2,567 files, zero numeric deltas, table values 46/46 identical; only raw
line-number cites went stale — fleet census N1-BAND-CENSUS-441.md), so the `#442`–`#447`
delta needs the same census pass before the bump fires — the standing rule stays **one bump
at the next seat-clear** (the `#446` rename wave — 661 files — merged 2026-12-07 as squash
`06d8263207`, and its successor `#449` — 896 files — now sits open on exactly this tip: one
bump-at-seat-clear keeps us off an unsettled tip either way). The groundwork for exactly
that move has already landed: bump substrate `1040c23`, re-anchor seats A/B
(`0bb7df8`, `db9171c` — waiver restamp `b98aea33`, allowlist 811→685, canon Δ0 met) and
seat C `29c5588` (residuals resolved or KEEP-certified, 7-suite certified; authority
`docs/p3-eb-land-1.md` + the `29c5588` body; earlier cost-model options in
`fleet/cards-20261203/H3-bump-dossier.md`, superseded by
`fleet/cards-20261204/D-H10-b-bump-recipe.md`). One retirement worth mentioning by
name: the input-lane deny-root (W-10) that blocked the suite for days was root-caused
to four honest defects and fixed at `69527b8`.

## Layout

| dir | contents |
|---|---|
| `host/bringup/` | executing bring-up ladders 1–7 (crt0/arena → PRS → GSL/GVRT → texture supply → consumer chain → logo driver → frame-loop legs) + generators + fake_disc fixtures |
| `host/gx/` | GX→Metal re-host: display-list replay, window/VI regimes, logo driver + readback gates |
| `host/link/` | first-link boot slice (Mach-O receipts) |
| `compat/` | parse-world machinery: collision pin (`collision/`), era-type rebinds (`repin/`), NJS handle shadows (`njs/`), era-model shadows (`net/`, `packets/`, `musyx/`, `dialect/`, `chorus/`), byteswap layer |
| `build/` | parse batteries (both ABIs), fail-closed waiver generator + per-TU NJS allow-list, gates |
| `data/` | verdict corpus TSVs (the waiver machine's authority), hazard indices, link-deps |
| `docs/` | the ledger: `p1-*` (formats/abi/build-system/init-ledger), `p2-*` (per-lane receipts, stitch apply series, contracts), `p3-*` (seat cards; `docs/STATUS.md` the dated log) |
| `probes/ spike/ tools/ tests/` | measurement runners, proofs-of-feasibility, gates (`parse_gate.py`, `link_hygiene.sh`, `be_scan.py`), byteswap tests |

## Building

Prereqs: Apple Silicon, Xcode clang, python3.9+. This repo **does not contain the game
code** — the era decomp is vendored as the git submodule
[`external/pso-decomp`](https://github.com/zeroz41/pso-decomp) (`git submodule
update --init`). Every build and parse lane (bringup, gx/dl, gx_window, the parse
batteries) defaults `DECOMP_ROOT` to that repo-relative path; an explicit/exported
`DECOMP_ROOT` still overrides for a different world (producing the decomp itself
requires your own legally-obtained disc):

```sh
make -C build parse DECOMP_ROOT=external/pso-decomp       # arm64_32 legacy gate
make -C build parse-lp64 DECOMP_ROOT=external/pso-decomp  # true LP64 battery
python3 tools/parse_gate.py                            # regression floor
bash host/bringup/run.sh                               # executing-logic suites (ladders 1-7) — expect rc=0, 15/15 legs
bash host/gx/run_window.sh                             # logo-visible gates: FIXTURE + AV-1 regimes
make -f host/link/link.mk run                          # first-link boot slice receipts
```

The genuine disc-art gates are intentionally *not* in the public runner scripts: they
read machine-local `host/bringup/local_assets` (assets gitignored, never committed) via
env exports — `GX_LOGO_GVR`/`GX_LOGO_GVP` through `host/gx/preview/preview.sh
logo-genuine`, `GX_FRAMES_GVM`/`GX_FRAMES_SLICES`/`GX_FRAMES_EXIT` for the frames/exit
legs (`docs/p2-seq-1.md` §4), and `GX_TITLE_GVM`/`PSO_F7_DIR` for the title-supply
legs. The suites pin the decomp input by sha (AB manifests) and **fail loud on drift** —
that is a feature; see `docs/p1-buildsystem.md` and `docs/p2-stitch-apply*.md`.

## Roadmap, honestly

1. **Now** — the title chain is live through real input. Next build leg: the era-true
   confirm teardown (flag-4), so pressing START can actually leave the title screen;
   the owner's eyeball verdict on the live title rides alongside it. Title full-look
   supply is staged and gated: the genuine `Title_eng.prs` (294,586 B, fnv1a64
   `0xF2BAFD5ABFA9500A`; 984,192 B decoded, GVMH-ok; bytes gitignored) landed on local
   disk 2026-12-05 and the era loader consumes PRS/GVM as-is (A1 file-drop gate met,
   zero host code). Open threads by name: the supply-asks sheet
   `docs/p3-supply-ask-1.md` (its own section statuses are the authority — treat no
   row-count token as live) and the B-1 quality-gate thread awaiting the owner's send.
2. **Next** — the era's own confirm chain, measured from the pinned source rather than
   assumed: title confirm dispatches *game-mode scenes*, not character-select directly
   (`state_handler_pmf_table[4]` = chg_game_mode / game_mode_change / request_change /
   keyboard, `TTitleScene.cpp:93-98` @pin); character-create is queued by the opening
   movie (`OpeningMovie.cpp:145` @pin) or reached via slot-select
   (`TAdSinglePlyChrSelectGC.cpp:107` @pin). The honest path is therefore confirm →
   offline-seq + flag-4 teardown → opening movie → character-select stub
   (`TChCrCharSelect`, `ccconsole_e.GVM` staged, title-eng grammar per E56). Alongside
   it: the uaddr-handle program (parse-clean → runtime-correct), link scale-up from the
   boot slice toward real frame states, and MusyX host-shim audio.
3. **Later** — character-select → first area (title moved up to row 2). Playable
   single-player is the milestone; online is a separate program. No dates promised.

## History

Dated public stamps (multi-bind, reseat, upstream, supply) live in `docs/STATUS.md` §10
and the `P3-PUBLIC-STATUS-*` / `P3-ERRATA-STAMP-*` commit trail on this file — the
README body is always reconciled in place, never append-stamped. The 2026-12-06
revision humanized the prose and moved detail into receipt rows without changing any
meter value; the prior face is preserved in the git trail at `279995a`. Three tags under
`archive/` are published here so the older commits this project's documents cite stay
reachable from the public repo itself, independent of any one machine's local history.

## License

MIT (matching upstream pso-decomp). Game content is never included.
