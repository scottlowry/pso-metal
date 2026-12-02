# STATUS — pso-metal (2026-12-02)

Public snapshot of the title-screen bring-up. Every number cites its landed
ledger commit; values marked **RECEIPT** come from a landed commit message —
not re-derivable from a file grep. Zero builds: this sheet is a paper record,
not a build log.

## What renders today

- **Logo** — genuine plate owner-verified; logo preview 13/13 PASS and
  logo-genuine 13/13 PASS (RECEIPT, `b21b669`); driver 42 naive / 41
  call-site CHECK lines, 1787 lines.
- **Frames** — frames-genuine 24/24 PASS (RECEIPT, `b21b669`).
- **Menu chrome + font text** — **19/19 PASS** (RECEIPT, `b21b669`):
  R-a+R-b+R-c chrome (9-slice LIST-C/D) + interior overdraw (geometry proven
  era-true) + two-source chrome-page fingerprint matches the pin
  (`A88C5A36…`) + font-text legs; verify_failures=0, CA-R1..4 canary legs
  firing; RB_CANARY_MAX 12 @:57, 9 CHECK lines, 13 spawn lines / 12 canary
  calls, driver 616 lines.
- **Input** — hg3_input 17/17 with live teeth (wrong state cannot pass);
  `run.sh` rc=0, 14 distinct legs (RECEIPT, `b21b669`).

## In flight

- **T2 seat** — `initialize_lobby_title_scene` real-supply leg, in flight
  (not yet landed; no anchored `P3-T2-SEAT` landing). Synth legs legal; no
  era-pixel supply needed for this rung.
- **Chain parked behind T2, wake-prepped** — T3 (TTitleScene ctor) → BK
  (brand-knob) → T6a (mk link-row move) → T4-synth (synth-subset) →
  T5-synth (blink/present). All five carry wake-prep/arm cards
  (`1bade09`, `8bbe068`, `ca78ba8`, `e17e498`, `6865867`); none dispatched.
- **Synth title pair** landed (`c317ce5`): a synthetic title GVM + slices
  JSON (gitignored local assets — silhouette/structural legs only, never
  era art).

## Era-asset gate

Title_eng.prs / Title_eng.gvm (full-look title; T4/T5 genuine capture) and
the R-c chrome trio (f256_hyouji.prs / f256_hyouji_b.gvp /
b256_mainmenu.gvp — authenticity-only, non-blocking) are **owner-supplied
bytes** required for era-true pixels. Title_eng is the top blocker. Synth
legs stay legal; genuine-pixel acceptance stays gated on this supply.

## Upstream posture

- Decomp pin **held at `8369a016f`** (gitlink, verified). Upstream **#432
  merged** (`cd35f36fff`, 73 files); **#433 open, conflicting** vs new tip.
  Single bump at seat-clear, straight to then-current tip — never at the
  seat; never concurrent with the seat lane.
- Waiver **`93f0e5fa`** held — any other hash requires explicit owner OK.

## Method

Era code is decompiled byte-exact and re-linked against the pinned decomp
tree; host code supplies seams only. Every rung ships **±0 fingerprint
gates** and planted canaries (fail-loud, no laundering); the suite stays
green (`run.sh` rc=0) or the lane stops — no partial landings. The fleet is
AI-assisted; every gate row cites its ledger commit.

## Not yet

T3/BK/T6a/T4-synth/T5-synth (chain-gated, wake-prepped); full-look title and
genuine capture (Title_eng-gated); owner eyeball (post-queue review);
pin bump (#432/#433 land-or-die); T9c mode-select (post-chain,
definition-pending, owner-supply gated).

---
## STATUS-REFRESH-2 (2026-12-02, easy-tier mechanical stamp; verified at HEAD e6ee12a)
- P3-T2-SEAT-1 LANDED 305c9e4: title supply leg in tree (era-verbatim initialize_lobby_title_scene slice + GVM/PRS loader, synthetic receipts two-source green). Independent audit: T2-CLAIMS-VERIFIED (92546f0).
- T3 (title ladder wiring) typed-in-payload, mid-verification — not yet landed; rows above saying 'T2 in flight' are stale-by-landing.
- Era-asset gate narrowed: Title_eng.prs/.gvm now CONSUMABLE as-is (loader decodes PRS streams) — file drop only, zero host code pending.
