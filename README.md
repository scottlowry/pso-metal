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

The title screen works — and it is worth being exact about what that means. The machinery
underneath it is real era code running natively on Apple Silicon: the scene constructor, the
texture loaders and decoders, the controller-input chain, and the SEGA logo movie drawn
through the disc's own display-list code. What you *see* on the title frame — the background
layers, the PRESS START blink, the menu, the fade, the particle fan — is our own C model of
that logic, written from the era's tables and call order and byte-locked against reference
captures of the real screen. A keyboard or GameCube pad drives that menu with the era's own
repeat cadence, and START now runs the era's confirm teardown. It is Phase 3:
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
| full bring-up suite `host/bringup/run.sh` | **rc=0, 15/15 legs** (first full green at `69527b8`, still true at today's tip; 14 `EXIT=` lines in the file face, 15 in a green log — both faces are correct) |
| title-screen check battery | **21/21 genuine** (with-fan face) · **13/13 synthetic** — re-measured 2026-12-20; the genuine face refuses `rc=2` unless the CARD-2 fan supply (`GX_TITLE_EFFECT`) is staged, because the goldens pin it (`docs/p3-repro-1.md` §1) |
| byte-locked screens | attract `0x07C57A8C4EDE6F88` — **two-source, mirror in-repo** (`tools/canvas_mirrors/`, 0 mismatch / 1,228,800 B, measured 2026-12-20) · menu `0x41B6E6D43A624954` · scripted timeline `0xB87CB58095DF5292` — those last two are currently **equality-to-a-literal** gates: their fan-era python mirrors were lost with the lane scratch and need re-derivation (`docs/p3-repro-1.md` §2) |
| canonical meter trio | `hg3` **68/67** (label/truth) · logo **47/41** · menu **9/8** |
| input pump lane `input_test` | **17/17** |
| era scene construction `hg3_trial` | REAL-ctor golden + wrong-parent/NULL-parent canaries; `g9_log` sized 512 per era law (`docs/p3-filemap-1.md:123`, `docs/p3-td-presheet-1.md:13`, `docs/STATUS.md:101`, `host/bringup/hg3_trial_seam.cpp:28`) |
| ladders + suites | `hg3_walk` 26/26 · HG-1 29/29 · HG-2 270/270 · `ladder7` 62/62 · window fixture+genuine 13/13+13/13 · frames 24/24 · frames+exit 37/37 (`bf5785c`, `docs/p3-bk-arm-1.md:23`) · menu preview 19/19 (`docs/p3-bkt6a-arm-1.md`) · settled pair 25/25 · AV-1 10/10 · link 8/8 (`docs/p2-stitch-apply6.md`) · display-list 210/210 (`docs/p3-aurora-fit-1.md`) |
| upstream matching tree | **27,572 / 27,572 (100.0%)** decomp functions matched — re-verified at the pin (2026-12-02 recert, DOL `0d85744b`) |
| compile-parses | legacy anchor `arm64_32`: **1,363 / 1,609** (FAIL=246; `tools/parse_gate.py` floor re-stamped 1,605 → 1,363 against today's measured face, teeth re-proven) · true-LP64 battery at this pin: **280 / 1,609** — the old `1,167 / 1,680` headline is a pre-pin number and does not reproduce here; the LP64 leg is dominated by the NJS-shadow adjudication wave (`Angle3` 538 files, `NJS_OBJECT_size` negative-array 662 files) that was never run (`docs/p3-repro-1.md` §4) |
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
bounded and measured: 629 hazard files indexed on a 2026-11-26 scan basis (`tools/be_scan.py`; the index predates the pin, regeneration pending), byte-true swap
layer at 38/38 under UBSan.

Known leftovers, named and owned: the live LP64 parse failures at this pin are dominated
by the NJS-shadow adjudication wave — `Angle3` 538 files and `NJS_OBJECT_size`
negative-array 662 files (FAIL=1,329 of 1,609; `docs/p3-repro-1.md` §4); the older
485/9/2/17 = 513 partition is the apply-8 LP64 battery face
(`docs/p2-stitch-apply8.md:24`; arm64_32 anchor untouched), not this pin's face. The inert-supply side holds adapter-queue
work (169 rows / 673 sites) and runtime-gated handle rows (258). Packets, PppFrame,
MWCC-asm, and musyx-main are already landed.

## The era pin

Upstream development continues, so the pin is a decision, not an accident. This repo
stands at era commit **`1c467e8cf6`** (gitlink == checkout, verified same-turn at every
landing; re-verified 2026-12-23, porcelain clean). Upstream master is at **`52d1eb4b9c`**
— **19 commits ahead of the pin**, measured today with `git ls-remote` + `gh api
compare 1c467e8cf6...master` (ahead 19, behind 0) — which adds `#449` (`2f33337e71`,
896 files), `b6f6b933f5` (77 classes + city resources), `#451` (`f6105a0e16`, TU-fold
compiler debt), `#453` (`dc5a778372`, naming after the Trial/Xbox/DC/PC versions) and
`5a79d15c4b` (placement parameters + member conversion) and `52d1eb4b9c` (`#456`,
helper-fragment fold, merged 2026-12-23) on top of the `#432`–`#447` band.
**Two upstream PRs are open** (measured today): `#457` (ready, MERGEABLE, exactly on
the tip) and `#455` (draft) — so the old land-or-die hold is back in force.
Census value-safety is proven for `#435`–`#441` (2,567 files, zero numeric deltas, table
values 46/46 identical; only raw line-number cites went stale — fleet census
N1-BAND-CENSUS-441.md); the **`#442`–`#447` and `#448`–`52d1eb4b9c` bands have no
value-safety census** (the latter has a structural census only, fleet
`R2-band-census.md`), and that census is the gate on the bump. The standing rule is unchanged — **one bump at the next
seat-clear, never onto a tip an open mergeable PR sits on exactly** — and that condition
now fires (`#457` open, MERGEABLE, sitting exactly on the current tip), so the bump is
**not armed**: census the band, wait for `#457` to land or die, then bump straight to
the then-current tip, then the full battery. Groundwork already in tree: bump substrate
`1040c23`, re-anchor seats A/B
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
python3 tools/parse_gate.py                            # regression floor (1,363 @pin today)
bash host/bringup/run.sh                               # executing-logic suites (ladders 1-7) — expect rc=0, 15/15 legs
bash host/gx/run_window.sh                             # logo-visible gates: FIXTURE + AV-1 regimes
bash host/gx/dl/run_dl.sh                              # display-list gate (CLEANS build/gxdl, builds gx_dl only)
bash host/input/run_input.sh                           # input pump lane — expect 17/17
make -f host/link/link.mk run                          # first-link boot slice receipts (works from clean)
```

The title and menu drivers are separate targets and are **not** in any runner script —
`run_dl.sh` cleans `build/gxdl` and builds only `gx_dl`, so build them explicitly before
`preview.sh` touches them (a missing binary is `preview.sh` exit 5, not a render failure):

```sh
make -C host/gx/dl -f gx_dl.mk title menu
# synth face (no disc assets needed) — expect rc=0, 13/13 (SG-P leg loud-SKIPPED):
GX_TITLE_GVM=host/bringup/local_assets/title_synth.gvm GX_TITLE_SYNTHETIC=1 \
  PSO_F7_DIR=host/bringup/local_assets build/gxdl/bin/gx_title
# genuine face — TWO supplies required, the archive AND the fan art (expect rc=0, 21/21):
GX_TITLE_GVM=host/bringup/local_assets/Title_eng.gvm \
  GX_TITLE_EFFECT=host/bringup/local_assets/effect_nt.gvm \
  PSO_F7_DIR=host/bringup/local_assets build/gxdl/bin/gx_title
```

Omitting `GX_TITLE_EFFECT` on the genuine face is a **refusal (`rc=2`)**, not a red run: the
attract/menu/scripted goldens pin the with-fan frame, so a fan-less genuine canvas cannot
pass. `preview.sh title-genuine` exports it and fails closed (exit 3) if `effect_nt.gvm` is
not staged. `host/gx/preview/preview.sh <subject>` is the owner-facing render path.

The genuine disc-art gates are intentionally *not* in the public runner scripts: they
read machine-local `host/bringup/local_assets` (assets gitignored, never committed) via
env exports — `GX_LOGO_GVR`/`GX_LOGO_GVP` through `host/gx/preview/preview.sh
logo-genuine`, `GX_FRAMES_GVM`/`GX_FRAMES_SLICES`/`GX_FRAMES_EXIT` for the frames/exit
legs (`docs/p2-seq-1.md` §4), and `GX_TITLE_GVM`/`PSO_F7_DIR` for the title-supply
legs. The suites pin the decomp input by sha (AB manifests) and **fail loud on drift** —
that is a feature; see `docs/p1-buildsystem.md` and `docs/p2-stitch-apply*.md`.

## Roadmap, honestly

1. **Now** — the title chain is live through real input, and the era-true confirm
   teardown (flag-4) has **landed** (`76367cf`, 2026-12-08: render stop in era order
   bg→menu→logo, the one-frame fan exception preserved). All four confirm-dispatch
   targets are unported, so a confirmed START now reaches a **stub-loud terminus
   (`rc=7`)** naming its era target — pressing START does *not* yet leave the title
   screen; the first real scene behind it is the next build leg, alongside the owner's
   eyeball verdict on the live title. The era-pin bump is **not armed** (two open
   upstream PRs today, `#457` on exactly the tip; value-safety census proven for
   `#435`–`#441` only — `#442`–`#447` and `#448`–`52d1eb4b9c` have no value-safety
   census): census the `#442`–`#447` and `#448`–`52d1eb4b9c` bands, then
   bump once, then the full battery. Title full-look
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
