# P3-SWAPIN-1 — swap-in contract pre-typed: arrival checklists, anchor classification, env-flip semantics, R-c'/T4 seat cards (2026-11-30)

Card p3-swapin (ZERO-BUILD). Repo HEAD `b9a0e00` verified same-turn; submodule
`external/pso-decomp` detached @`8369a016f`, checkout + gitlink untouched; era reads
object-level `git show 6b38b53837:<path>` (the wave's citation pin) THIS turn. Sources read
in full this turn: p3-supply-ask-1 (13 asks, receipt grammar §4, verifier §3 — repo fnv prime
`0x100000001B3` per `gen_gvr_fixture.py:44`, NOT std FNV-1a), p3-rc-slice-1 §1a/§1c-swap-para
(the contract this doc completes), p3-rc-retype-1 §8 (V-bitrep = sole R-c authority; what real
bytes CHANGE), p3-title-supply-1 (GX_TITLE_*), p3-synth-title-1 + p3-synth-epi-1 (synth
artifacts + labels), p3-t2-presheet-1 §9 (SYNTHETIC opt-in semantics — governs §1-§7),
p3-meter-ledger-1 (seat intake cards; intake-greps-govern). Salvage: prior partials for this
path searched same-turn (working tree, `git log --all`, `git stash list`, scratch dir) —
ZERO found; lane starts complete-from-zero, no restart risk. `local_assets/` machine-listed:
29 entries, none of the 13 asks present (0/12→0/13 census stands). Disc paths never printed;
path-class names + hashes only; asset bytes never committed.

## 1. ARRIVAL CHECKLIST — per real file (13 rows; paste-ready receipt lines BLANK-FILLED by §3 verifier at staging)

Receipt line grammar = supply-ask §4 (size + fnv1a64 blank; `.gvm` form adds the GVMH line).
Walk expectations are era-table facts @`6b38b53837` — check against REAL bytes at arrival;
any mismatch = fail-loud in the note, never absorb.

| # | file | receipt line (blank-hash) | walk/header expectation (era cite) | fail-loud |
|---|---|---|---|---|
| 1 | `f256_hyouji.prs` or `f256_hyouji.gvm` | `f256_hyouji.prs  <size>  fnv1a64 0x________________` (.gvm alt adds `GVMH hdr.size=0x<hex> flags=0x<hex> count=<n>`) | raw PRS stream (no magic) OR GVMH@0; decompressed ≤ 0x200000 (disc-route alloc, supply-ask row 1); walk: first chunk @ `8+hdr.size` (LE u32 @4), dirent stride 0x26, flags BE @8; header count = law (`nbTexture := texture_count`); names byte-identical vs `f256_hyouji_texname[13]` roster (`WindowHeading.cpp:19-33`; entry 1 `f256_hyouji_b` `:21`, entry 11 `b256_mainmenu` `:31`; list len 13 `:35`) — R-c REQUIRES entries 1 + 11 present; every GVRT fmt ∈ {0x09 CI8, 0xa08 CI4, 0x0E CMPR}; entry-1 dims 256×256 (9-slice law rc-slice §1b) | fmt outside landed set → census stop-2 (STOP-census-ask); entry 1 or 11 absent → R-c cannot consume (STOP, rows 2-3 receipt still valid); dims≠256² → reject; walk end ≠ file end → REJECT |
| 2 | `f256_hyouji_b.gvp` | `f256_hyouji_b.gvp  <size>  fnv1a64 0x________________` | GVPL magic@0, fmt BE-u16 @8 = **2** (RGB5A3), entry_count BE-u32 @C = 0x100, payload @0x10; size 0x210 expected (hyouji_a precedent `TWindowBase.cpp:906` name → bank 0x41 `:874`,`:888`) | fmt≠2 or count≠0x100 → reject (seat parse fails loud too, rc-slice §4) |
| 3 | `b256_mainmenu.gvp` | `b256_mainmenu.gvp  <size>  fnv1a64 0x________________` | same GVPL law; bank 0x44 (`:876`,`:893`); slot-11 interior (`TWindowMenuMainMenu.cpp:352`) | same |
| 4 | `f256_hyouji_c.gvp` | `f256_hyouji_c.gvp  <size>  fnv1a64 0x________________` | GVPL fmt=2 count=0x100; bank 0x42 (`:875`) — gates FULL R-d tree only | same |
| 5 | `f256_actionpallet_a.gvp` | `f256_actionpallet_a.gvp  <size>  fnv1a64 0x________________` | GVPL law; bank 0x45 (`:877`) | same |
| 6 | `f256_actionpallet_b.gvp` | `f256_actionpallet_b.gvp  <size>  fnv1a64 0x________________` | GVPL law; bank 0x46 (`:878`) | same |
| 7 | `f256_actionpallet_c.gvp` | `f256_actionpallet_c.gvp  <size>  fnv1a64 0x________________` | GVPL law; bank 0x47 (`:879`) | same |
| 8 | `r256_symparts.gvp` | `r256_symparts.gvp  <size>  fnv1a64 0x________________` | GVPL law; bank 1 (`:880`) | same |
| 9 | `f256_duelcount.gvp` | `f256_duelcount.gvp  <size>  fnv1a64 0x________________` | GVPL law; bank 0x4A (`:881`) | same |
| 10 | `f256_carsol.gvp` | `f256_carsol.gvp  <size>  fnv1a64 0x________________` | GVPL law; bank 0x43 (`:882`) | same |
| 11 | `TextEnglish.pr2` | `TextEnglish.pr2  45408  fnv1a64 0x________________  sha1 90159606e25c4a486f84d189f854ea163b40756e` | raw encrypted disc bytes, do NOT decrypt (D-F7-3); golden size+sha1 diff via §3 script | size/sha1 MISMATCH → REJECT |
| 12 | `TextEnglish.pr3` | `TextEnglish.pr3  109  fnv1a64 0x________________  sha1 f26ede40afdd5fa2ee4a78be6c52db4797d78723` | pair of row 11 | same |
| 13 | `Title_eng.prs` or `Title_eng.gvm` | `Title_eng.prs  <size>  fnv1a64 0x________________` (.gvm alt adds GVMH line) | raw PRS stream OR GVMH@0; decompressed ≤ **0x100000** (era 1 MiB alloc, `TObjPlayer_8023E480.cpp:46`; bigger contradicts era — flag, don't absorb); names byte-identical vs `title_texture_entries[21]` (`TTitleScene.cpp:57-79`, `NJS_TEXLIST {…,21}` `:81`); header count = law — count≠21 legal, NOTE the real number; GVRT fmt ∈ landed set | >0x100000 → reject; fmt outside set → stop-2; PRS form must decode (landed `pso_bringup_run_prs`) to GVMH-magic bytes or reject |

Sidecars: `f256_hyouji.slices.json` / `title_eng.slices.json` are DERIVED BY US post-arrival
(GX_FRAMES_SLICES grammar, p2-frames F6.1) — never asked, never owner-staged. Arrivals'
fnvs BECOME the new supply goldens (rc-prep §3 0/12 census flips on these lines).

## 2. ANCHOR CLASSIFICATION — era-invariant vs bytes-dependent (machine-list)

V-bitrep law (rc-retype §8) is the decode in force; values pasted, not recomputed (paste-not-
retype law). "Bytes-dependent" = moves ONLY on real-byte arrival; law-change (retype) already
happened once and is history.

**ERA-INVARIANT (word tables, laws, counters, frozen pins — 20 rows):**

| anchor | value | why invariant |
|---|---|---|
| LIST-C word table (385 w→392 pad) | rc-slice §1c verbatim | slot-agnostic 256² uv law — BYTE-IDENTICAL on swap (rc-slice §1c contract) |
| LIST-D word table (97 w→104) | rc-slice §1c verbatim | same |
| tint / C_CAP / C_FILL / C_INK | `0xFFFFFFFF` | era ARGB α<<24\|0xFFFFFF, instant-open path (rc-slice §2) |
| ZB | `0xC1200000` | geometry-side constant, decode-independent |
| 9-slice geometry + stretch + degenerate-row law | rc-slice §1b | era draw law @pin `TWindowBase.cpp:645-748` |
| bind-order law | rc-slice §3 | rachrome §3d last-bind |
| stats law | dl_calls==3, tris==50, verts==100, clrpos_flushes==0 | pure geometry/counter law (datum §4 frozen; vtxdesc see open-Q 1) |
| CA-R1..4 STRUCTURE (teeth VALUES are bytes-dependent, §3 table below) | swap TL↔TR / tile↔edge / bind-order / fmt≠9 | canary definitions are law |
| RB_CANARY_MAX | 12 | fixed by GO-4 + rb-integration §4 (CA-A3-2=8, CA-R1..4=9-12) |
| menu meter promise | 14/14 post-R-c; swap-in leg Δ0 (values-only, a3-fix precedent) | ledger §5 line 127 + intake-greps-govern |
| driver CHECKs / hg3 | 42 / 63 Δ0 | ledger R-c card |
| GVMH/GVPL parse expectations | hdr LE@4, flags BE@8, count BE@0xA, stride 0x26; GVPL fmt=2 cnt 0x100 @0x10 | byte LAW (supply-ask §3); applied to new bytes, law itself fixed |
| fnv prime | `0x100000001B3` | repo convention, `gen_gvr_fixture.py:44` |
| c5dbc75d CMPR preview family | composite `c5dbc75d…bbdf2fb`/18011 B + capture `d5ede9bb…`/29799 B + canvas `0da56e92…`/12082 B | FROZEN — R-c' MUST NOT move (ledger line 127) |
| existing supply goldens | sinbd `580CC3F5451A3EDC`, hyouji_a `7818A36ACF96C1EB`, logo_e `1C29B433471C69A8`, font bank `BD4DD1C8E5D4569E`, + GOLD table | files unchanged; role changes (hyouji_a/sinbd drop from chrome supply, stay goldens) |
| synth artifact fnvs | `title_synth.gvm` `FC1F1EB79CB71A66`, 7 epi GVMs + blob (synth-epi §2) | artifacts frozen on disk; RETIRED from supply role on real arrival, never deleted |
| L7-P4 band | 0.6851 flat / 0.4964 TI / keep-0.500 | re-derived in E2 (rc-retype §8.4); swap-in doesn't move |
| rb-text §4 row-5 quote errata | stale, carries | §8.6 |

**BYTES-DEPENDENT (move the moment real chrome bytes are consumed — 8 rows + 2 cell tables; the "chrome fnvs move" set):**

| anchor | current (V-bitrep, stand-in sinbd×hyouji_a) | moves on arrival because |
|---|---|---|
| bank RGBA8 fnv | `40A37C89BD9DC619` | new bank = `f256_hyouji_b.gvp` decoded (0x41), not hyouji_a |
| 96×96 box fnv | `8A580ADF570EF35B` | new page × new bank texels |
| 256² page decoded rgba fnv / two-source CHECK | `A88C5A36FCE92E31` | page = `f256_hyouji_b` texels, real |
| 13 G-cell RGB + α wants | rc-retype §8.1 §2b table | function evaluations on REAL payload (idx + bank val columns both move) |
| tile-index fnvs TL..BR + box | `A16ED63C86178DDE`…`51A829F3EC70C9BF`, `07D11B37ABDE67B6` | index-space of STAND-IN page — decode-invariant but byte-dependent: re-pin at swap (rc-slice §5 parenthetical) |
| datum carry C1 PACK | `0x00778800` (texel (2,2) idx 1) | real page/bank value at (2,2) |
| opaque/alpha<255/distinct census | 187 / 69 / 245 (hyouji_a facts) | recomputed on `f256_hyouji_b.gvp` entries |
| title ±0 pixel anchors | NONE exist (T4 presheet H-2/H-5) | born only on real `Title_eng` bytes (+ footage for ±0, §5) |

Machine count: 20 era-invariant rows, 8 bytes-dependent rows (+2 per-cell tables riding the
bank/page rows). Every bytes-dependent row RECOMPUTES at swap; a swap seat that leaves any of
them unchanged failed to consume supply (stop S5).

## 3. ENV-FLIP SEMANTICS (real precedence; SYNTHETIC removal; fail-closed both directions)

Namespace precedent ladder: `GX_LOGO_GVR/GVP` → `GX_FRAMES_GVM/SLICES` → `GX_TITLE_*`
(title-supply §5, t2 §9.1 typed body) → `GX_EPI_*` (synth-epi §5) → chrome:
`GX_MENU_GVR`/`GX_MENU_CLUT` reserved for R-c (committed `gx_menu_driver.cpp:11-12` rbcd-plan
H8; `getenv` sites :78 today = FON/GVP font pair only).

1. **Real precedence by basename** (t2 §9-F8 law): basename `Title_eng.*` (era name) =
   genuine; any other name = synthetic and requires explicit `GX_*_SYNTHETIC=1` opt-in.
   R-c chrome has no synthetic file today (sinbd×hyouji_a are REAL-era-wrong-bank bytes);
   the flip there = repoint `GX_MENU_GVR`/`GX_MENU_CLUT` from stand-in pair to row-1 page +
   row-2 bank (plus row-3 pair for LIST-D).
2. **SYNTHETIC removal is DELETE, not ignore**: on real arrival, unset `GX_TITLE_SYNTHETIC`
   / `GX_EPI_SYNTHETIC` and repoint the GVM hooks to era-named basenames. The banner
   `SYNTHETIC title supply — NOT era art` disappearing from the receipt IS the observable
   flip proof; a real-named file with the flag still set prints no banner (basename governs)
   — no harm, but the flag's presence in a genuine-run env is a disclosure defect in the
   seat receipt (state it).
3. **Fail-closed BOTH directions** (no silent fallback either way):
   - Synthetic without opt-in: `trial: non-era-named supply and GX_TITLE_SYNTHETIC unset —
     refuse` → exit(2) (t2 §9.1). Unset hook entirely ⇒ zero supply output, fixture regime
     (never fabricated bytes).
   - Real with any leg failing: basename genuine ⇒ `bound` must be exactly 21 (title) else
     G4/stop-6 exit(2); chrome pair failing GVPL/GVRT parse ⇒ rc=2 fail-loud, never a silent
     flat raster (CA-R4 grammar); preview subjects fail-closed exit-3 loud-UNAVAILABLE.
   - Hook set-but-unreadable/oversize ⇒ rc=2 both classes (logo grammar `:708-717`).
4. **Genuine-only legs**: `GX_TITLE_SLICES`/`*_slices.json` expectations require genuine
   supply; synthetic never feeds them (F6.1). Post-arrival derivation of
   `title_eng.slices.json` / `f256_hyouji.slices.json` is OURS, same-sitting as the seat.
5. Non-disc asks flip independently: owner footage (supply-ask §1b) lands as card-note
   images, no env; ±0 anchors from footage are gate-paper, not supply bytes.

## 4. R-c' SEAT CARD — swap-in reseat (1ev)

Precondition: R-c reseat (stand-in V-bitrep) LANDED first (ledger row 3: menu 14/14,
RB_CANARY_MAX 12). R-c' = the real-bytes swap only.

- **Files**: `host/gx/dl/gx_menu_driver.cpp` (supply block: real-file load + header parse +
  two-pair bind per §1a/§3 rows 1-3; `gx_menu_dl.h` NOT touched — word tables byte-identical
  by contract); `docs/p3-swapin-1.md` §2 bytes-dependent rows re-pinned in a follow-up docs
  stamp (paper, zero build); nothing else.
- **Gates** (intake-greps-govern per ledger §3 C3/C4 — re-grep at seat HEAD, not paper):
  menu 14/14 Δ0 (values-only edit, a3-fix precedent); hg3 63 Δ0; driver 42; stats
  dl_calls==3/tris==50/verts==100 UNMOVED (vtxdesc see open-Q 1); **chrome fnvs MOVE —
  mandatory** (all §2 bytes-dependent rows); **c5dbc75d CMPR family FROZEN** (composite
  18011 B, capture d5ede9bb 29799 B, canvas 0da56e92 12082 B — any move = collision STOP);
  logo/frames suites UNMOVED; ±0 13 cells at V-bitrep law on REAL decode; CA-R1..4 re-armed
  on new values (pair-inequality must be machine-verified on the new table before green).
- **Events**: 1ev target (one rebuild + full gate pass), cap 2 (one gate-fix retry).
- **Stops**:
  - S1 **walk fail ⇒ STOP-with-datum, NEVER swap partial**: any check in §1 row 1-3 fails
    (magic, hdr.size vs walk end, dirent name ∉ roster, fmt outside set, dims≠256², GVPL
    fmt/count) ⇒ halt, print the arrival datum (name, size, fnv, hdr.size, flags, count,
    walk-end) in the card note, and swap NOTHING — LIST-C and LIST-D pairs land in one seat
    event or neither; half-real chrome (real page × stand-in bank or vice-versa) is a
    two-source gate violation, not a milestone.
  - S2 arrival rows 2/3 present but row 1 absent (or vice-versa): R-c' does not run; trio
    (rows 1-3) is the minimum viable set (supply-ask §5).
  - S3 after swap, any bytes-dependent fnv unchanged from §2 current column ⇒ supply not
    consumed (silent stand-in trap) ⇒ STOP.
  - S4 CA-R1/CA-R2 pair-inequality collapses on real values (e.g. G-C1 == G-C2) ⇒
    STOP-with-datum, escalate to anchor-doc retype; never relax ±0 or drop the canary.
  - S5 meter moves beyond Δ0 at the swap seat ⇒ stop (values-only leg promised).
  - S6 alpha<255 wants ride: first-in-suite ±0 expects with α≠255 exist under V-bitrep
    (rb-integration §2 stop-4 hazard) — seat uses the recorded-α/not-composited posture
    (rc-slice §2), blend stays opaque; any BP-decode temptation = out of scope, STOP.

## 5. TITLE_ENG ROWS — T4 bytes-gate discharge

- T4 is the ONLY lane that STOPs on bytes (landplan folded: T2 lands fully on synth, t2 §9.5;
  census stop-1 survives for T4 alone). Real `Title_eng.prs`/`.gvm` arrival discharges the
  supply gate; it does NOT discharge the owner-eyeball gate: **±0 pixel anchors require the
  §1b footage ask** (t4-presheet H-5/§284) — bytes gate and footage gate are separate rows.
- At T4 intake: era-named file via `GX_TITLE_GVM`, `GX_TITLE_SYNTHETIC` unset; PRS alternative
  auto-decodes via landed `pso_bringup_run_prs` (magic-sniff, t2 §9-F5). G4 real ⇒
  `bound == 21` exactly else stop-6 exit(2); header count≠21 ⇒ era count-override is law,
  note real number, roster match still governs binding.
- Ledger T4 card (line 132) at swap era: intake hg3 66 (label 67 — NOT stale 63, C4), menu
  14, driver 42, frames 24/24 — all Δ0; title suite k4 TBC pinned at landing receipt (ledger
  §6 open item 2); preview.sh gains `title-genuine` subject (title-supply §5).
- `title_synth.gvm` retires to fixture duty (T2/T5 blink legs keep running synth-labeled);
  its fnvs stay in §2's frozen-rows table — retirement = role change, not deletion.
- fmt discovery event fires at this arrival if outside {0x09, 0xa08, 0x0E}: stop-2, T4 does
  not seat, census+ask.

## 6. OPEN QUESTIONS

1. **vtxdesc_cmds at two-bind drive** — real LIST-D needs its own bind (page×bank 0x44 ≠
   LIST-C pair); whether `gx_dl_set_vtx_desc` re-issues per batch (3→4) or once (frozen
   datum-§4 value 3) is a seat-typed decision carried from rc-retype §7.3; swap-in FORCES the
   question (single shared bind is inexpressible with two real palettes). Pre-typed stance:
   receipt must STATE the chosen count; stats law row updated at seat, not silently.
2. Entry-1 fmt of real `f256_hyouji_b` unobserved: rc-slice §4 parse currently rejects
   fmt-low≠9; if era art is CI4 (0xa08 — precedent: TextureEnglish font pages), swap-in needs
   the landed CI4 expand path (frames lane) — small typed edit, currently UNpriced; arrival
   §1 walk prints fmt before seat runs, so this resolves at staging, not at the build event.
3. Does `f256_hyouji.prs` carry all 13 roster names (count 13) or a subset? Header count is
   law; subset ⇒ rows 4-10 tree pages may live in a SECOND archive not on tonight's ask —
   arrival walk answers; if entry-1/11 missing but banks fine, R-d asks need re-census.
4. Title archive count<21 ⇒ unbound texids fail loud on non-0xA draws (synth-title §6 law);
   whether era archive splits into `Title.prs` (Japanese row, `TTitleScene.cpp:213-215` index
   0) — English row is `Title_eng`, ask stands.
5. `f256_hyouji_a.gvp` (bank 0x40, slot-0) NOT on the 13-ask list while `hyouji_a.gvp`
   (landed, same fnv as `f256_hyouji_a.gvp` golden row) IS — supply-gap dedup treated them as
   one file under two names; if slot-0 art ever enters a leg, confirm same-disc-bytes before
   staging a second name.
6. Owner external RGB5A3 oracle leg (rc-retype §7.1) stays open; real-bytes arrival neither
   closes nor exercises it (ORACLE question, not seat).
7. Footage asks (signboard frame, EP1 title frame) resolve a3 polarity discriminators on 32/34
   slots WITHOUT a build (supply-ask §1b) — already convicted by owner, so tonight they only
   gate T4/T5 ±0 anchors; if footage contradicts V-bitrep on signboard px, that re-opens §8
   as ORACLE evidence, not as swap-in work.

Discipline: zero builds/launches/disc reads; era reads object-level @`6b38b53837` (checkout
untouched @`8369a016f`); values pasted from landed docs, none recomputed; local_assets
path-class names + hashes only, bytes never committed; disc paths never printed; no kanban;
own-path add exactly this one file; no -A, no amend, no push; Scott Lowry identity.
*Claims==stat: docs/p3-swapin-1.md*

## 7. COMMIT-STEP ERRATUM (append-only; write-step HEAD claim was b9a0e00 — commit-step rev-parse was 3120b79)

Honest correction per dd0cf23/cb2e3de precedent (amend forbidden): the landing commit message
claimed HEAD b9a0e00 at "write+commit"; actual commit-step parent was 3120b79. Drift band
b9a0e00..3120b79 machine-verified docs-only (`git diff --name-only`: p3-dayclose-integrity-2.md
alone; zero driver/ledger/era-cite impact — every §1-§6 fact holds). Corroboration free of
charge: that dayclose audit independently re-verified this lane's salvage claim — swapin path
"clean-absent: untracked, worktree absent, log --all empty" as of b9a0e00, so
complete-from-zero stands.
*Claims==stat: docs/p3-swapin-1.md*
