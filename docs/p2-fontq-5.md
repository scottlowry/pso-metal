# P2-FONTQ-5 — leg F7 landed-vs-held receipt (FONT-D build seat, cap-stop 2026-11-28)

Cap: 45-min wall passed at the integrator steer with build events at/near the
3-event budget. Per the lane law this receipt closes the lane: what LANDED is
verified by real execution output quoted below; what HELD carries the exact
failure datum. No F8. Never pushed; board untouched.

## Intake (all verified, no contradiction)
- Base: pso-metal HEAD == `9f02b09` exactly (the verified base; not behind).
- Tracked tree outside `build/` clean at intake; only untracked build residue.
- Submodule `external/pso-decomp` detached clean @
  `6b38b538372ce6d9bba71d318709940398ae89d3` (reads only; re-verified at close).
- Waiver header `build/waivers/pso_assert_waivers.h` sha256
  `d4382fcd0659357f283e675726c1076338e909550c067513459280025e9f0eee` at intake
  AND before close — byte-unchanged. gen_waivers / make parse / gx clean
  targets: NEVER run.
- HG3.284a/b heap-supply legs PRESENT at intake: retained run log of the base
  commit's chain (`run_hg3284_b.log`, mtime 09:56, commit 09:58) shows
  `PASS HG3.284a/S4+S3 heap supply boot` (:625), `PASS HG3.284b/S1+S2
  xmalloc->OSAlloc CHAIN leg` (:626), hg3_trial 53/53, 15x EXIT=0,
  `BRINGUP GREEN`. Precondition satisfied.
- F7 asset fnvs re-verified at intake against fleet/f7supply-20261128.md —
  ALL SIX MATCH (f256_alphabet FD64FE8173D72E60 / symbolsetumei_eng
  5849AF58ED09690C / keyeng BC9F63CC364D1D96 / wordmojitex_eng 7A502F0A7A9AA3A4
  / menutext01_e BD4DD1C8E5D4569E / TextureEnglish.gvm 108,832 B
  6A29CC5D67ED5493). Read/hash only; bytes NEVER git-added; disc path NEVER
  printed (mount is env: FONT_F7_DIR / PSO_F7_DIR, run.sh local_assets pattern).
- SPEC-MICROS artifacts ABSENT at intake (`docs/p2-font-f7-open.md` does not
  exist; docs/p2-hg3-284prep-1.md tail is the 284 body, no dated addendum).
  Proceeded per card fallback from docs/p2-font-f7-1.md and RE-DERIVED only
  what this leg needs: GVMH count=5 / flags=0x000F (parsed from the supplied
  TextureEnglish.gvm bytes through the era read_file_header law
  psoLoadTexture.cpp:174-184), first directory name `b256_alphabet`, atlas bit
  depth LEFT OPEN (O4 — only F8 consumers need it; the 16-entry C16 CLUT +
  CI4 inference stands unre-confirmed). Never waited on the sibling lane;
  only committed state read.

## LANDED (verified by execution at THIS tree state)
- **font_test visit-D GREEN, EXIT=0** (dev event; full chain F0->F1..F6->F7 in
  ONE run): `FONT F1-F7 GREEN: ... F7 language-set era chain (GVPL 48B parse,
  per-bank TLUT byte-exact 0x48/0x49/2/3/0x4B/0x4C, 6-fence
  drain-before-clobber law + CLOBBER CANARY TRIPS + restore, LoadPvmFileTls
  atlas leg count=5/flags=0xF/0x1B000-rides-tmp_buf, set_language idempotence
  + free-pair zero-live ledger, O5 slot-busy hazard LOUD)`.
  Same-run COMMIT INVARIANTS green: F2 anchors 8F6955BF94EC2325 /
  C10F97AE3D42003C / 19D5A4A0031FBC07 + composite DC3190C86E3F115E, F5 journal
  B1D4C7B6D683B64F, F6 stream 53C48C3D1EF2A2F7 (all pinned values printed
  MATCHING in-run).
- **Clobber canary shown TRIPPING BEFORE GREEN, in-run:**
  `CANARY drain-fence held (row-2 fence moved past row-4 move_data): bank 0x48
  clobbered=1, bank 0x49 coherent=1 -> TRIPS=1` — the fence-hold (one GXDrawDone
  dropped) makes the earlier bank capture the NEXT file's CLUT through the
  shared tmp_buf window; the restore leg re-proves coherence and the
  reload-overwrite law (banks never freed: loaded==6 after free pair asserted).
- **Gate line:** `F7 chain: 5 load_fonts, 30 fences, 30 GXLoadTlut,
  30 DCStoreRange (30 pinned (window,0x40000)), 1 louds, archive 5,
  GVMH-magic 5, era texlist law 0xE4, names: b256_alphabet` — 6 fences + 6
  GXLoadTlut + 6 DCStoreRange@(window,0x40000) per English load_fonts (f7-1 §2
  GXDrawDone count law), the 0x40000-ANSWER flush pin holds every time, O5
  slot-busy hazard fired exactly 1 loud + longjmp'd with zero bank writes.
- Chain homes landed era-verbatim in host/bringup/f7_language.cpp (shared seat
  TU, #included by font_test, linked into both hg3 binaries by this lane's
  bringup.mk edit): load_gvpl_palette (GinjaTextureHeader.cpp:35-54),
  load_gvpl_palette_file (text_801A5778.cpp:9-14), load_palette_tlut +
  decode_font_data incl. invert law ^0x7FFF / ^0xFFF|0x7000
  (TLanguageFontPalette.cpp:12-37), LoadPvmFileTls incl. sector law
  110592<=0x40000 rides tmp_buf + header/walk legs (psoLoadTexture.cpp:108-203),
  TLanguage load/free/set_language (TLanguage.cpp:41-194), TLobby keyboard pair
  + update_menu_cursor (TLobby_80132ED0.cpp:9-34), tmp_buf grammar
  (BmlResource.cpp:78-105/:370-376 shape), safe_free joined the S2 family
  (TQuestListVM_8007EAF8.cpp:40-43, grep-verified zero host def before this
  lane), free_nodes_with_id (TLobby_800F8AA8.cpp:1166-1176), text-pair legs
  :1231-1345 shapes. Deviations disclosed IN-FILE D-F7-1..8: GX/TLUT fence-drain
  model, LP64 carriers, O3 fabricated text-pair supply behind the REAL
  era-true missing-file guard (probes on `TextEnglish.pr2/.pr3` fire REAL,
  2/run; era boot-shape GVMH magic gate verified 0x484D5647), non-English
  branches loud-not-silent, BE host-read adapters (D-F7-7: era PPC native
  loads re-expressed as byte-composed BE reads — values era-exact, payload
  bytes move verbatim so banks stay byte-golden vs disc), and D-F7-8: the era
  memory.h:12 inline `operator new[] -> mem_alloc` hijacks the whole font_test
  TU once in scope (root cause of the intermediate RED below), so the font
  seat's era wrappers keep a private ledger.
- **Row flips at source level (4 of the named 5; `git diff`-verifiable):**
  hg3_walk_seam.cpp pair-2 release half (REAL free pair, g8 REL_ORDER tag
  byte-identical); hg3_trial_seam.cpp:79 pair-2 BOTH halves (era chain under
  counters/tags identical to the P9 macros — INIT_LD order vector strict —
  zero extra notes) and seam:151 TLanguage::set_language -> real chain
  (tail counter + tag kept); ladder9_trial_prelude.h:118 stub row -> REAL
  (O1 boot stance unchanged); gen_ladder8_walk.py:250-251 markers (generated
  glue lands in build/, two-source law unaffected). hg3_trial_test.cpp: the
  281c canary arms `probe_block.language = 1` so the REAL set_language runs
  its era-true same-language EARLY RETURN (branch discipline asserts
  unchanged), and a new HG3.F7a-f section (walk-driven chain witnesses,
  bank distinctness, atlas pins, idempotence, load/free/reload ledger,
  FORKED un-supplied-branch LOUD canary) is appended.
  Prelude :74/:75 TAdScrollWinGC row NOT touched (F6-owned, excluded).
- Intermediate failure datum (integrator asked for it verbatim): the first
  F7-enabled run was RED with the era-new[] hijack polluting F4's ledger —
  `FAIL: T4 every span alloc freed (live=19 freed-bad=0)` + `F7 FATAL: GVPL
  magic gate rejected (era returns -1 unguarded at caller)` + exit 9; root
  causes were the D-F7-8 new[] binding and the D-F7-7 BE-read composition,
  both fixed as above before the GREEN run (EXIT=0).

## HELD (exact failure datum, no claims)
- **run.sh rc=0 at THIS tree state: NOT ACHIEVED (cap).** The last
  verified-BRINGUP-GREEN state is the intake base 9f02b09; the lane's own
  font_test binary (the only modified test that the suite reaches with this
  lane's code ACTIVE) is EXIT=0 GREEN as quoted. The hg3 binaries at my tree
  state were NOT proven: the first targeted compile of hg3_walk_seam.o failed
  (build event at cap — post-steer, the decl-order fix below was applied as a
  SOURCE EDIT ONLY and is deliberately NOT claimed compiled):
  ```
  host/bringup/hg3_walk_seam.cpp:67:40: error: use of undeclared identifier 'mem_alloc'
  host/bringup/hg3_walk_seam.cpp:68:34: error: use of undeclared identifier 'f7_safe_free'
  ```
  Fix: the two extern decls moved above the seat-install block (one edit, in
  this commit, UNVERIFIED). Everything downstream of it in the hg3 link set is
  therefore candidate, not gate-proven: f7_language.o standalone compile,
  walk/trial link lines (memory.o/theap_era.o/hg3_heap_supply.o added to the
  WALK set so the flipped free pair resolves the era chain), the trial seat
  static-init install, the pair-2 flip vectors under HG3.276a strict order,
  and the new HG3.F7a-f leg (its pin values are reasoned, not yet observed —
  e.g. F7a asserts fences==6*fonts_fires cumulative INCLUDING forked children
  only if counters stay parent-side; the next lane must run and correct).
- **host/link/link.mk:15 flip: HELD (not attempted).** Row 5 of the five names
  F4/F7-joint projection OUT->IN for system/TLanguageFontPalette; landing it
  honestly requires the era TU whole-file compile + backings for
  init_and_load_tlut + load_gvpl_palette_file whose own homes cascade
  (load_disc_file -> TGStream/ADXF) past the link seat's closure gate — not
  fundable inside this budget. The row stands unflipped.
- **O5-era-order nuance:** the era's set_language free-pair-before-load order
  runs REAL on the font seat (free side effects asserted before the
  non-English loud), disclosed there.
- **284 legs HG3.284c..l at my tree state:** unchanged source (only link-line
  additions + the two seam-file flips); base-chain evidence cited at intake;
  not re-observed this lane (cap).

## Next-lane commands (single build event should suffice)
`make -C host/bringup -f bringup.mk` (all) -> fix fallout (predicted: walk-seam
link needs the three added objects present — they are in the link line;
trial-seat `l9_fatal` fwd decl compiles? unverified) -> `host/bringup/run.sh`
full GREEN -> then the link.mk row flip as its own careful leg.

## Method / honesty
Budget stopped at steer; no build started post-steer. local_assets NEVER
added, disc path NEVER printed (env mount names only). Waiver untouched,
PRE==POST re-hashed before this commit. Submodule read-only both ends.
Author flags on the commit; own paths only; claims==stat (this file names
every path staged); F8 untouched; never pushed; board untouched. The intake
SPEC-MICROS fallback is disclosed above and marked in-run in the F7b gate
strings.
