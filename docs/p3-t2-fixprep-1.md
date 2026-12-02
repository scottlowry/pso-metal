# P3-T2-FIXPREP-1 — T2 FIX rows 3/5/7/8/9 pre-typed (ZERO-BUILD)

**Write-step HEAD:** `0ebe301` (re-resolved same-turn at write; commit-step re-resolved same-turn at commit). Branch `main`. ZERO-BUILD — no make/ninja/run.sh/preview/binary, no build/ writes; committed reads `git show HEAD:` / `git ls-tree` / `git status --porcelain` / `git show` on the detached submodule (object-level, READ-ONLY — checkout never flipped, never written); the 3 sibling-owned trio files (`host/gx/dl/gx_menu_dl.h` / `host/gx/dl/gx_menu_driver.cpp` / `host/gx/preview/preview.sh`) are NEVER read, never staged, never touched — no FIX row targets them; in-flight sibling docs (`docs/p3-reseatv2-brief-1.md` — landed via `a61d5a9`, `docs/p3-car3-adjudicate-1.md` — landed via `51b8e58`, `docs/p3-t3-sliceprediff-1.md` — landed via `0ebe301`, `docs/p3-postland-anchor-1.md` — untracked) NEVER staged/touched; submodule gitlink `8369a016f…` ls-tree same-turn; no -A/amend/push/kanban/builds; disc paths never printed; local_assets path-class only; Scott Lowry identity.

**Purpose:** pre-type T2's FIX rows 3/5/7/8/9 (required in T2's presheet BEFORE its E1 seat event, per t2-verifystamp `5f11d3a` §3 verdict T2-ARM-NEEDS-RETYPE and the meter-ledger ERRATA-7 T2 row) so the T2 seat never burns build iterations discovering them. Authority chain (cited, not re-derived): verifystamp `5f11d3a` §3 corrected GOAL + abort rows; wakeprep `1bade09` (§2 paste-ready dispatch GOAL — **do NOT paste before the R-c' dispatch gate is met**; the corrected GOAL's dispatch-gate is NOT re-derived here); meter-ledger `docs/p3-meter-ledger-1.md` T2 row (FIX rows 3/5/7/8/9 before E1, landplan §2); `docs/p3-t2-presheet-1.md` §9 (the merged-law fold — §9 GOVERNS §1-§7 on conflict, sole T2 authority) + §10 (needle-not-line); `docs/p3-rc2-retype-1.md` (context only — the trio retype + CA-R3/CA-11 re-anchor, NOT this lane's scope).

**Dispatch state (do NOT read this doc as a dispatch):** T2 is PARKED behind R-c'. The reseat already stopped once — `579217b` STOP-PARTIAL (menu 18/19, CA-R3 FAIL rc=4 want 9, 0 MISMATCH, 24/24 readback, run.sh rc=0; trio left dirty, NOT committed). The CA-R3/CA-11 adjudication card has since LANDED (`51b8e58`, `docs/p3-car3-adjudicate-1.md`: KEEP CA-R3, re-anchor the plant — bind the wrong/glyph texture after LIST-C, chrome-visible G-C2 cell, rc 9), so RC-RESEAT-2 (trio + CA-11 fix) is unblocked; T2's dispatch gate remains the wakeprep §2 GOAL (R-c' landing carrying the rcprime §1 gate rows: 19/19 PASS + verify_failures=0 + run.sh rc=0 same-run). This doc is the pre-typed authority for what T2's E1 does the moment that landing happens. **This doc is NOT a go/no-go.** The wake-card `1bade09` §4 row B governs: reseat STOPPED AGAIN → T2 PARKED, chain halts at R-c, wake the reseat re-dispatch. T2's E1/E2 events consume this doc + the presheet §9 verbatim.

---

## §1 — FIX row 3/5/7/8/9: exact corrected new-side text

Every needle below is machine-grepped `git show HEAD:docs/p3-t2-presheet-1.md | grep -cF '<needle>'` at `0ebe301` (sheet §3.2 as-typed hunk + §9.1 corrected block). Needle proofs are against the **as-typed §3.2 hunk block** (the sheet's own anchor context for the loader body) unless stated; `hunk` = count in the as-typed hunk, `sheet` = count in the whole file. Every corrected text is the §9.1 text **verbatim** (no re-typing). Trio files are NOT read/staged/touched by this lane; no FIX row targets them.

### Row 3 — oversize cap: `n > 0x200000` → `n > 0x100000`

- Old-side needle: `if (n < 0x3C || n > 0x200000) {` — `hunk`=1, `sheet`=1 (the §9.1 corrected block uses `0x100000`, so it is the only occurrence). The minimal form `n > 0x200000` also `hunk`=1 / `sheet`=1.
- Era budget cite: supply §1 ("Decompressed size budget: 0x100000 (TObjPlayer_8023E480.cpp:46 … a staged Title_eng.gvm bigger than 1 MiB contradicts era law and must be flagged, not absorbed") — re-verified this turn. Pin body read object-level this turn: `8369a016f:src/pso/player/PrsTextureLoad.cpp:46` = `    buf = alloc(0x100000);` (tip). The §9.1 comment's pin-cite text `buf = TQuestVmDownLoadServer::alloc(0x100000);` is the `6b38b53837:src/pso/player/TObjPlayer_8023E480.cpp:46` era cite (same line number, same budget — read object-level this turn). Both are accurate as cited (era-of-6b38b53837 cite + tip successor).
- Corrected new-side text (§9.1 verbatim):

```cpp
    if (n < 0x3C || n > 0x100000) {                           /* §9-F3 row 3 FIX: cap 0x200000→0x100000
        * (era budget — supply §1: "Decompressed size budget: 0x100000 (TObjPlayer_8023E480.cpp:46 …
        * a staged Title_eng.gvm bigger than 1 MiB contradicts era law and must be flagged, not
        * absorbed"; pin :46 read this turn `buf = TQuestVmDownLoadServer::alloc(0x100000);`, tip
        * successor src/pso/player/PrsTextureLoad.cpp:46 `buf = alloc(0x100000);`). n<0x3C floor KEPT
        * (landplan row 3: "keep T2's n < 0x3C floor = header+1 record"). */
        fprintf(stderr, "trial: GX_TITLE_GVM bad size\n"); fclose(f); exit(2); }
```

- Verdict: **READY**. (Floor `n < 0x3C` kept per landplan row 3.)

### Row 5 — magic ≠ GVMH: add the PRS decompress branch

- Old-side needle: `if (memcmp(b, "GVMH", 4)) { fprintf(stderr, "trial: not a GVMH archive\n"); free(b); exit(2); }` — `hunk`=1, `sheet`=1. Minimal form `not a GVMH archive` — `hunk`=1, `sheet`=1.
- Wrapper anchor (added line): `extern "C" s32 pso_bringup_run_prs(u8 *out, u8 *in, s32 cap);` — `hunk`=0 (absent as-typed, added); its anchor line `void p9_slot_ld_23(void) {` — `hunk`=1. Host needle `s32 pso_bringup_run_prs` @`host/bringup/prs_support.cpp` @HEAD — count==1 (verified this turn); the `(void)cap` trust-regime comment lines 8-9 @HEAD — exact as §9.1 cites. Era rc law (`prs.cpp` `:83` `return -1;` / `:91` `return size;` @`8369a016f`, read object-level this turn) — §9.1 wrapper comment accurate.
- Corrected new-side text (§9.1 verbatim, both the wrapper line and the branch):

```cpp
extern "C" s32 pso_bringup_run_prs(u8 *out, u8 *in, s32 cap); /* landed host prs decoder —
    host/bringup/prs_support.cpp:7 (needle `s32 pso_bringup_run_prs`, count 1 @HEAD); rc = output
    byte count, -1 = era error (prs.cpp tail `return size;` / `return -1;` @pin) */
```

```cpp
    if (memcmp(b, "GVMH", 4)) {                               /* §9-F5 row 5 FIX: PRS magic-sniff branch —
        * supply §5: "magic sniff: GVMH at 0 → parse directly; else PRS stream → decompress via
        * landed host prs decoder first (era-wrapper equivalence §1)"; landplan: "rc=2 only if PRS
        * decode also fails" */
        u8 *d = (u8 *)malloc(0x100000);                       /* era budget; wrapper `(void)cap` = era
            * trust regime (prs_support.cpp:8-9) — host flags, never absorbs */
        s32 dn = d ? pso_bringup_run_prs(d, b, 0x100000) : -1;
        free(b);
        if (dn <= 0 || (unsigned long)dn > 0x100000 || memcmp(d, "GVMH", 4)) {
            fprintf(stderr, "trial: GX_TITLE_GVM neither GVMH nor PRS-decodable to GVMH\n"); free(d); exit(2); }
        b = d; n = (unsigned long)dn;
    }
```

- Verdict: **READY**. (Also note the §9.6 mk link-rule prereq pair `$(GEN)/prs_glue.o $(OUT)/prs_support.o` is the one compile-visible leg the corrected hunk adds — not a FIX row per se, but required by this branch; it is §9.6-tracked.)

### Row 7 — bind count: `expected = min(21, count)` (real→21, synth→1)

- Old-side anchor: the as-typed hunk contains **no** bound gate (`bound != 21` — `hunk`=0); the as-typed G4 assertion lives in §4 prose: `bound-by-name == 21` — `sheet`=1 (§4 line 256). The corrected gate is an insertion before `uint64_t hf = t2_fnv1a64(b, n);` — `hunk`=1 (sheet=2, §9.1 also has it).
- Corrected new-side text (§9.1 verbatim):

```cpp
    const unsigned expected = count < 21u ? count : 21u;      /* §9-F7 row 7 FIX — see §9.4 restatement */
    if (bound != expected || (!synth && bound != 21u)) {      /* real→21 else stop-6 loud; synth→1 + banner */
        fprintf(stderr, "trial: G4 fail — bound %u expected %u\n", bound, expected); free(b); exit(2); }
```

- §9.4 restatement (G4 now reads: `bound == min(21, archive count)` AND (synth ⇒ 1 + banner, real ⇒ exactly 21)) — re-verified this turn. Merged law (landplan §2 row 7): "FIX: expected = min(21, matches): real→21 (mismatch = stop-6 fail-loud), synth→1 with banner". Era count-override law: supply §2 — `list->nbTexture = header->texture_count` — the archive count overrides 21 (`:417` — tip-exact; `text_803DD5E0.cpp:417` era-of-6b38b53837 sits at `:419`, both read this turn; the `:417` number rides tip, code fact unchanged).
- Verdict: **READY**. (G2 21-name `emit_data` GUARD stays UNTOUCHED — supply-independent, compile-time vs era source. Loader does NOT mutate `texlist->nbTexture`.)

### Row 8 — synthetic archive, `GX_TITLE_SYNTHETIC` absent: REFUSE (no silent fallback)

- Old-side anchor: as-typed hunk contains no `synth`/`GX_TITLE_SYNTHETIC`/`bn` (`hunk`=0); as-typed §5 runs the fixture unconditionally with no opt-in gate. Insertion anchor: `unsigned long hdr = b[4] | (b[5] << 8) | (b[6] << 16) | ((unsigned long)b[7] << 24);` — `hunk`=1 (`sheet`=2).
- Corrected new-side text (§9.1 verbatim):

```cpp
    const char *bn = strrchr(env, '/'); bn = bn ? bn + 1 : env;   /* path never printed */
    const int synth = (strncmp(bn, "Title_eng.", 10) != 0);       /* §9-F8 row 8 FIX: era-named basename =
        * genuine; else explicit opt-in REQUIRED — supply §5: "absent ⇒ synthetic path refuses (no
        * silent fallback); present ⇒ prints the NOT era art receipt line (§4b)" */
    if (synth && !getenv("GX_TITLE_SYNTHETIC")) {
        fprintf(stderr, "trial: non-era-named supply and GX_TITLE_SYNTHETIC unset — refuse\n"); free(b); exit(2); }
```

- Cites re-verified this turn (supply §4/§5): synth = `title_synth.gvm` (never written under the era name `Title_eng.gvm`); `GX_TITLE_SYNTHETIC=1` REQUIRED to accept a non-era-named archive; absent ⇒ refuse (no silent fallback); present ⇒ prints the `NOT era art` receipt line (§4b).
- Verdict: **READY**.

### Row 9 — receipt wording: banner + `[SYNTHETIC]` prefixes on T2-S1/S2

- Old-side anchor: as-typed hunk T2-S1/T2-S2 print lines — `T2-S1 supply receipt: archive %lu bytes` `hunk`=1, `T2-S2 walk receipt: hdr 0x%lX flags 0x%04X count %u, bound-by-name %u/%u, walk end 0x%lX%s` `hunk`=1 (sheet=1 each). Old §5 phrasing `NON-ERA (synthetic fixture)` — `sheet`=2 (§5 line 277 + §9.5 line 493 restatement; the §5 phrasing is the old-side anchor).
- Corrected new-side text (§9.1 verbatim):

```cpp
    if (synth) printf("  SYNTHETIC title supply — NOT era art\n");   /* §9-F9 row 9: supply §4 VERBATIM string */
    printf("  T2-S1 supply receipt:%s archive %lu bytes fnv1a64 = 0x%016llX (path withheld; bytes never committed)\n",
           synth ? " [SYNTHETIC]" : "", n, (unsigned long long)hf);
    printf("  T2-S2 walk receipt:%s hdr 0x%lX flags 0x%04X count %u, bound-by-name %u/%u (expected %u), walk end 0x%lX%s\n",
           synth ? " [SYNTHETIC]" : "", hdr, flags, count, bound, (unsigned)texlist->nbTexture, expected, off,
           off == n ? " == file end" : " != FILE END");
```

- Supply §4 VERBATIM string (re-verified this turn): `SYNTHETIC title supply — NOT era art` — printed on the supply receipt line; `[SYNTHETIC]` prefixes on T2-S1/S2; synthetic supply NEVER counts as genuine (fourfold law); PNG subjects marked SYNTHETIC.
- Verdict: **READY**.

**Row verdicts:** row 3 READY · row 5 READY · row 7 READY · row 8 READY · row 9 READY. No row is BLOCKED; no FIX row targets a trio file; all needles verified against committed state at `0ebe301`.

---

## §2 — EV-2 diff table: every T2 keep()/slice line vs pin-body text @`8369a016f`

Era/tip body read object-level this turn (`git show 8369a016f:src/pso/ui/frontend/TTitleScene.cpp`). Body lines `:377-385` = the pin body; `title_scene_instance` def at `:208`. The as-typed §2.1 keep() carries the 8-line slice as typed at `596a5d0`; §9.2 (corrected, GOVERNS) re-types one line. Every line below is a literal slice line; the keep() label and the slice_fn anchor are metadata, not body lines.

| # | keep()/slice line (as-typed §2.1) | pin body line @`8369a016f` (`:378-385`) | count in pin body | verdict |
|---|---|---|---|---|
| 0 | keep label `"initialize_lobby_title_scene  [T2]"` (cosmetic) | — (not a body line) | — | SURVIVES (cosmetic) |
| 1 | slice anchor `"void initialize_lobby_title_scene(void) {"` | `:377` `void initialize_lobby_title_scene(void) {` | 1 | SURVIVES (anchor) |
| 2 | `"    title_scene_instance = NULL;"` | `:378` `    title_scene_instance = NULL;` | 2 in file (also `:312` destructor); 1 in slice body | SURVIVES (slice-body scope) |
| 3 | `"    TLobby::update_menu_cursor();"` (as-typed §2.1) | `:379` `    update_menu_cursor();` | 0 (the `TLobby::`-prefixed text is DEAD at pin) | **RETYPES** → `"    update_menu_cursor();"` (§9.2 corrected, verbatim) |
| 4 | `"    TitleTextureFilenameTable names = title_texture_filename_table;"` | `:380` same text | 1 | SURVIVES |
| 5 | `"    lobby_title_texture_list = &title_texture_list;"` | `:381` same text | 1 | SURVIVES |
| 6 | `"    load_streamed_prs_texture(names.archive[current_language], &title_texture_list);"` | `:382` same text | 1 | SURVIVES |
| 7 | `"    run_load_callback_table(lobby_load_callback_table, sizeof(lobby_load_callback_table));"` | `:383` same text | 1 | SURVIVES |
| 8 | `"    TLobby::reset_counter();"` | `:384` same text | 1 | SURVIVES |
| 9 | `"    set_current_floor_area(0);"` | `:385` same text | 1 | SURVIVES |
| 10 | EV-4 def line `"TTitleScene *title_scene_instance;"` (added by T2 — landplan §1.2) | `:208` `TTitleScene *title_scene_instance;` | 1 | SURVIVES (T2 ADDS the def; T3's §-row dropped at T3 intake — first-lander wins, T2 lands before T3) |

**Retype line (verbatim, §9.2):** the only RETYPE is line 3 — `"    update_menu_cursor();"` (as-typed `"    TLobby::update_menu_cursor();"` → pin-exact `"    update_menu_cursor();"`; the §9.2 comment notes the pin/era :395 vs tip :379 line-offset — the code fact is the line text, which is what the slice consumes). 7 of 8 body lines byte-identical pin↔tip; 1 retypes.

**Data-guard lines (emit_data, not keep/slice — noted for completeness):** `title_texture_entries[21]` pin `:56-78`↔tip `:56-78` — 21 names byte-identical (verified this turn: f256_ad, f256_psotitle, f256_psotitle02, f256_titlealpha01..08, f512_mahoujin, f512_mahoujin_b, s256_1st_title01..08); filename table pin `:203-205`↔tip `:203-205` byte-identical (`{"Title","Title_eng","Title_eng","Title_eng","Title_eng"}`); lobby table pin `:83-88`↔tip `:83-88` byte-identical (4 rows, :84-87); defs pin `:208/:210`↔tip `:208/:210` byte-identical (`TTitleScene *title_scene_instance;` / `NJS_TEXLIST *lobby_title_texture_list;`). All verified object-level this turn (pin=tip=`8369a016f`; §9.2's 6b38b53837-era line-offsets disclosed in §9.2 remain valid as era-citation pins).

**EV-4 machine-proof (gap was real):** `git grep title_scene_instance HEAD -- host/**` = 0 refs (verified this turn at `0ebe301`) → the §2.1 as-typed E1 link gap (glue references `title_scene_instance` with no def) — T2 ADDS the def row; T3 then DROPS its own def row (dedup).

---

## §3 — Needle-verification state (which state each needle was verified against)

| Needle class | State | Verification |
|---|---|---|
| Sheet §3.2 as-typed hunk needles (row 3 `n > 0x200000`, row 5 `not a GVMH archive`, row 9 T2-S1/S2 print lines, row 8 anchor `unsigned long hdr = ...`, row 7 insertion anchor `uint64_t hf = ...`) | `git show HEAD:docs/p3-t2-presheet-1.md` @`0ebe301` (identical to `d0b7fd5` — `git diff d0b7fd5..0ebe301 -- <presheet/host files>` = 0) | `grep -cF` per needle, hunk-scope + whole-file |
| Sheet §9.1/§9.2 corrected texts | `git show HEAD:docs/p3-t2-presheet-1.md` @`0ebe301` | quoted verbatim, not re-typed |
| Era needles (pin body :377-385, def :208, data tables :56-78/:83-88/:203-205, `PrsTextureLoad.cpp:46`, `prs.cpp:83/:91`) | `git show 8369a016f:<path>` object-level, era checkout `/Users/scott/Hermes/pso-decomp/pso-decomp` (READ-ONLY, never flipped, never written) | object-level reads this turn |
| Era-era needles (`TObjPlayer_8023E480.cpp:46`, `TTitleScene.cpp:393-402/:213-215/:219/:221`) | `git show 6b38b53837:<path>` object-level, read this turn for the §9.1 pin-cite nuance only | object-level reads this turn |
| Host needles (`prs_support.cpp:7` count==1, `hg3_trial_seam.cpp` `P9_LD(23, "ld:lobby.init_title_scene")` count==1, `int g9_tail_calls[6];` count==1, `ladder9_trial_prelude.h` `pso_system_card_filename` count==1, gen `"tts"` absent count==0, `gen "chs2"` line-61 needle count==1) | `git show HEAD:<path>` @`0ebe301` | `grep -cF` this turn |
| Trio files (`gx_menu_dl.h`/`gx_menu_driver.cpp`/`preview.sh`) | NEVER read as source; never staged/touched | — (no FIX row targets them) |
| Trio dirty state (3 M: post-579217b retype payload, NOT committed) | read-only status + committed docs (579217b stop-datum, wakeprep §8) — never the working-tree content | — |

---

## §4 — Dispatch-state context (cited, not re-derived)

- **Verifystamp** `5f11d3a` §3 verdict **T2-ARM-NEEDS-RETYPE**: the §1b GOAL line is NOT dispatchable at HEAD; do NOT paste the §1b GOAL; re-issue only at a clean R-c' landing carrying rcprime §1 gate rows (19/19 PASS + verify_failures=0 + run.sh rc=0 same-run). FIX rows 3/5/7/8/9 required in T2's presheet BEFORE its E1 seat event.
- **Wakeprep** `1bade09` (cited, not re-derived): the corrected paste-ready GOAL + VERIFY-NOW block + conditional rows; **T2 PARKED** behind the reseat — do NOT dispatch at HEAD. Post-reseat meter flips (RB_CANARY_MAX 12 @`:57` / CHECK 9 / spawn 13/12 / A88C5A36FCE92E31 ≥1 / 615 lines / menu 19/19 / driver 42/41 / hg3 64/63 / stats verify_failures=0 / waiver `93f0e5fa` / gitlink `8369a016f…`).
- **RC-RESEAT-2** (`docs/p3-reseatv2-brief-1.md` via `a61d5a9`, landed; `docs/p3-car3-adjudicate-1.md` via `51b8e58`, landed at `0ebe301`): trio + CA-11 fix per the car3 adjudication. The adjudication card is LANDED — verdict KEEP CA-R3, re-anchor the plant (bind the WRONG/glyph texture after LIST-C, sampling the chrome-visible G-C2 cell 146,326, rc 9, want unchanged); the reseatv2 brief's FILL-BY-LANDING slot is now fillable; the reseat-v2 seat applies the CA-11 hunk to the dirty trio, expects 19/19 + verify_failures=0 + run.sh rc=0, lands over exactly the trio. **This doc is NOT a substitute for that adjudication or for the reseat-v2 seat.** When RC-RESEAT-2 lands (clean, gate rows met), T2 fires per the wakeprep §2 GOAL; the FIX rows in §1 above are the pre-typed authority for T2's E1 (the seat re-verifies needles at seat-time HEAD; any drift → retype, T2 stop-5 law).
- **Trio dirty state at `0ebe301`:** 3 M files (post-579217b retype payload — 7 g_want PACK substitutions + CA-R3 re-anchor applied to the dirty trio driver, NOT committed), 0 staged, 6 untracked (5 build/ dirs + `scratch/` + in-flight sibling docs). Trio NEVER read/staged/touched by this lane.

*Claims==stat: docs/p3-t2-fixprep-1.md (1 file)*
