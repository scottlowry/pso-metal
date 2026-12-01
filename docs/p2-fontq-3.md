# P2-FONT visit-B receipt — leg F4 LANDED with the §5 wrong-bank canary shown tripping (FONT-B, build seat)

Intake verified same-turn: pso-metal main @a5e3dcd (matches card); submodule world
`external/pso-decomp` detached @6b38b538372ce6d9bba71d318709940398ae89d3, clean, READ-ONLY
all visit (zero writes/checkouts inside). Waiver artifact sha256
**d4382fcd0659357f283e675726c1076338e909550c067513459280025e9f0eee** PRE (intake) == POST
(final gates) — content pin d4382fcd, certifying the integrator-staged ILP32 waiver header
for the era world pinned at 6b38b53837; the artifact never moved under this visit, so no
clean-rebuild re-certification was required. `gen_waivers` never run; `make parse` never
run. Budget: **3 build events of 3** (one failed-compile attempt + fix, one standalone
gate GREEN first-actual-try, one full-suite chain), ~35 min. Kanban board untouched. Never
pushed. Sibling PM lanes: staged only FONT-B paths, never `git add -A`; TFST_SRC→
TFontSmallTask.cpp dep edge untouched (verified by the unchanged full-suite chain).

## Landed — F4 load/bind (font_test.cpp `leg_f4`; checkpoint commit 560c661)

- **Load span** — host twin of `load_menu_font` TNECFontEORFunction.cpp:528–585 in order:
  `TLobby::load_font_texture` (:540, embedded-PRS GVM, no disc) → `load_disc_file
  ("S18all04.fon")` (:541) → `release_menu_font` (:542) → 2× `set_render_rect(NULL,0x208,
  0x100,0x100)` + `set_texture_name` codes `0xDCF28+i` flags `0x08800000` →
  `load_texture_list` once → page pixels read back through the
  `textures[m].texture->surface->header.pixels` chain, each cleared 0x2000 words all-zero →
  palette alloc 0x100/clear 0x40/ramp 0xFFF,3FFF,5FFF,7FFF → `set_texture_list` →
  `set_context_texture_palette_bank(i,0)` ×2 → table alloc 0xB40 + **full 288-entry
  sentinel law** (code 0x2EF/width 9/epoch 0xF0/page + x/y grid step 20) → epoch=0 flags=3 →
  EOR spawn. All constants ride the build-time era-parsed GOLDEN_* header (no F1 drift;
  generator untouched). GVM law twin keeps the :962–964 `r==-1` branch: release is a no-op
  when the archive load failed — gated. R2: the GVM load→release leg stays a **recorder-order
  leg** (no pixel use in the span, per fontq §6 R2) — disclosed choice.
- **TLUT bank-0 twin** — era `init_and_load_tlut(0,2,0x80,menu_font_palette)`
  (:55–57, GinjaTextureHeader.cpp:56–60 shape: GXInitTlutObj stages → GXLoadTlut lands
  `banks[name]`) rides **run_task**, not the span: span-exit gate MUST read bank0 unloaded
  (mask==1, non-vacuity proof), first era-law tick loads it. Gate asserts bank0
  lut==palette, fmt==2 (CI4), entries==0x80, first 4 == era ramp, tail zero, neighbor banks
  1..7 untouched, both page binds == bank 0. `DCFlushRange(palette,0x80)` arity pinned.
  Clock law: first tick clears bits 2|1, epoch 0→1; idle tick touches nothing.
- **CANARIES (§5 mandate) — SHOWN TRIPPING BEFORE F4 GREEN COUNTS**:
  wrong-bank (ramp→bank `GOLDEN_TLUT_BANK+1`) trips gate mask **65** = bank0-unloaded(bit1)
  + neighbor-touched(bit64); flipped-ramp (palette entries written reversed) trips mask
  **16** = content-mismatch. An inert canary fails the gate itself (teeth law). F4 green is
  only reached after both trip and the restored era-law tick passes clean.
- **Teardown ORDER** — `free_menu_font` :509–515 twin asserted as an exact 8-event sequence:
  `delete menu_font_object` → `eor_dtor` (EOR root drains to empty) →
  `release_texture_list` (both page surfaces die inside this leg) → `mem_free_table` →
  `mem_free_palette` → `safe_free_glyph_data`; alloc ledger returns to zero live,
  zero freed-bad; globals cleared (host hygiene twin).
- **Disc resolver leg** — TGStream.cpp:348–369 + load_file :120–135 branch law against the
  fake_disc fixture with the era **VERBATIM** `find_gsl_entry` linked
  (`ladder3_gsl_glue.o`, ladder4/5 reuse pattern — stride-0x30 walk + handle gate are era
  code end to end): R1 era boot truth (no GSL open at SystemBootInit.cpp:310 ⇒ handle gate
  returns 0); R2 new fixture `font_gsl_tab.dat` (2×0x30, host-authored, committed);
  R3 **GSL-first over a COLLIDING loose name**: archive row `title.cfg` (size 0x2A0,
  offset 0x1000) wins and the 54-byte loose fake_disc file is NEVER probed;
  R4 archive row `menu_font.prs` @0x800/0x200 — **fixture FICTION, disclosed: the era never
  loads this name (fontq §3); exercised for RESOLVER SEMANTICS only**;
  R5 archive-miss ⇒ loose branch consulted, absent on fake_disc ⇒ era zeroing :366–367,
  loud, no fallback. Span supply: boot-true loose branch resolves `S18all04.fon` to the
  gitignored local_assets file (single-source; F0 pins re-verified same run), sector-rounded
  alloc pinned 318×0x800=651264 ≥ content 650880 (R3-of-fontq rounding visible).
- **Deviation roster (F4 additions)**: `mem_alloc/mem_free/safe_free` and the GX/TLUT walls
  are recorder/allocator stubs inside the gate TU (argument + ORDER law is what is gated);
  the archive branch proves selection/size/offset semantics, not slice reads; the loose
  `S18all04.fon` mount maps to FONT_FON (disc-path-free). Consistent with visit-A
  fail-closed posture.

Suite: `host/bringup/run.sh` **rc=0 GREEN** in the same chain as commit 560c661 (boot spine +
ladders 3–7 + HG1/HG2/HG3 walk/trial + hg3_input 17/17 + font_test, 15 binaries).
Assets: read + hashed only, never `git add`ed; disc path never printed.

## Held (NOT this visit)

- **F5 cache/eviction** — budget cap reached (3/3 build events consumed by F4 + mandatory
  full-suite chain). Next-visit spec is banked in fontq §1.3 (:334/:353 walk + the
  pending-slot law) and the epoch clock's run_task half is already gated here (G2/G3);
  what remains is the hash 128×2-way + 31-entry pool + permanent fallback [0x11F] walk,
  epoch hit/pending-evict/re-upload trinary, and upload⇒flags→reload+epoch++ round trip —
  zero-build unit asserts against the era read at the same pin.
- F6 render, F7 language set, F8 consumers — out of FONT-B scope. No §3 host-row flips
  touched; `host/link/link.mk` TLanguageFontPalette projection untouched (its F4 flip is
  the GVM-side real-symbol leg, not the host-twin gate).
