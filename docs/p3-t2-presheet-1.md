# P3-T2-PRESHEET-1 — rung T2 title supply leg at phase-10 INIT: `initialize_lobby_title_scene` real + fail-closed GVM supply, GVM-grammar clone, pre-authored zero-build

Authored at pso-metal HEAD `0fb3f45` (git rev-parse same-turn), submodule
`external/pso-decomp` READ-ONLY detached `6b38b538372ce6d9bba71d318709940398ae89d3`
(git submodule status same-turn; every era cite object-level `git show 6b38b53837:<path>`
THIS turn; tip `8369a016f` [tip] cross-checks object-level `git grep` THIS turn).
Companions read in full THIS turn: AGENTS.md, p3-title-census-1 (T2 row §4, supply §3,
stops §5), p2-frames-1 (§1 GVMH/GVRT walk + §3 hooks/sidecar grammar — cloned here),
p3-t1-presheet-1 (seat coordination). **DEPENDENCY FLAG: `docs/p3-title-supply-1.md`
ABSENT at sheet start** (sibling lane writing it now) — formats here derive from census
T2 row + p2-frames grammar; if the supply sheet lands with a different env-name/sidecar
schema/fallback contract, diff against §4/§5 and re-anchor before E1 (stop-condition 1).
T1 COORDINATION: HEAD 0fb3f45 already carries T1 (hg3_trial_test.cpp CHECK count 64 =
61+3 same-turn) → all needles below declared and counted POST-T1-SHAPE; T1's seat file
stays untouched by T2 (§2 H4). ZERO-BUILD: no make/test/preview, no build write; file
set = this doc only. Disc paths never printed; local_assets path-class names only.

## 0 — Scope (census §4 T2 row)

Promote `initialize_lobby_title_scene` (`TTitleScene.cpp:393-402` @pin) from the counted
`ld:` stub (seam :136, pair-23 load half) to the REAL slice + texlist data tables; feed
GVM bytes fail-closed via env on the `GX_LOGO_GVR` precedent grammar; parse the GVRT
directory (count/names/fmt). Events 2 (cap 3). Files: `gen_ladder9_trial.py`,
`hg3_trial_seam.cpp`, `ladder9_trial_prelude.h` — disjoint from T1's seat
(`hg3_trial_test.cpp`) and from all `host/gx/dl/**`.

## 1 — ERA AUTHORITY (all reads object-level @`6b38b53837` THIS turn; note-vector form)

**Loader table rows** (`TAdMultiChgGameModeGC_8023E7A8.cpp`):
- `game_mode_select_scene_callbacks[23]` `:105-129` — title art NOT in it (logo_e row
  `register_texture_logo_e` at `:118` of file = row 13; host pair index 12).
- `lobby_scene_release_callback_table[7]` `:132-140`, header comment `:131`: "run after
  the table above and released before it". **Row `:133` = `{initialize_lobby_title_scene,
  TLobby::destroy_global_object}`** — title art loads HERE, before any title scene exists
  (census L5).
- `init_trial_agreement_phase` `:541` = `init_game_mode_select_scene` (body `:448-492`) +
  `open_trial_agreement_scene` + `render_tick`; body runs the 23-row load forward, then
  the 7-row lobby table forward → host pair indices 23..29 (seam `:135` comment, read).

**Phase-10 INIT call order, note-vector form** (era lines; the meter of §4-G1):

```
init_trial_agreement_phase :541
 └ init_game_mode_select_scene :448-492
    ├ run_load_callback_table(game_mode_select_scene_callbacks[23]) forward   [host pairs 0..22]
    └ run_load_callback_table(lobby_scene_release_callback_table[7]) forward  [host pairs 23..29]
       └ pair-23 :133 → initialize_lobby_title_scene  (TTitleScene.cpp:393-402):
          n23-1  title_scene_instance = NULL;                                  :394
          n23-2  TLobby::update_menu_cursor();                                 :395
          n23-3  TitleTextureFilenameTable names = title_texture_filename_table; :396
          n23-4  lobby_title_texture_list = &title_texture_list;               :397
          n23-5  load_streamed_prs_texture(names.archive[current_language],   :398
                                            &title_texture_list);
          n23-6  run_load_callback_table(lobby_load_callback_table,           :399
                                         sizeof(lobby_load_callback_table));   [4 rows]
          n23-7  TLobby::reset_counter();                                      :400
          n23-8  set_current_floor_area(0);                                    :401
```

**PRS route** (`load_streamed_prs_texture`, `TObjPlayer_8023E480.cpp:37-52`):
`:40` `sprintf(texture_prs_stream_filename_buffer, "%s.prs", name)` → `:41`
`load_disc_file` → `:42-44` **NULL → safe_free + `return 0`** (the era file-absent
branch — CI-default mapping, §2 H3) → `:46` `TQuestVmDownLoadServer::alloc(0x100000)` →
`:47` `prs_decompress_buffer` → `:48` `load_gvm_texture_archive(buf, texlist)` →
`:49-50` frees → `:51` `return 1`.

**Data tables (verbatim-copy targets)** — `TTitleScene.cpp`: `title_texture_entries[21]`
`:57-79` (names `f256_ad`, `f256_psotitle`, `f256_psotitle02`, `f256_titlealpha01..08`,
`f512_mahoujin`, `f512_mahoujin_b`, `s256_1st_title01..08` — 21, read this turn);
`title_texture_list = {title_texture_entries, 21}` `:81`; `lobby_load_callback_table[4]`
`:90-95` rows `:91-94` = `{load_title_menu_resources, free_title_menu_resources}`,
`{clear_lobby_global_flags, free_lobby_global_flags}`, `{load_title_texture_resources,
free_title_texture_resources}`, `{load_title_background_resources,
free_title_background_resources}`; `title_texture_filename_table` `:213-215` =
`{"Title","Title_eng","Title_eng","Title_eng","Title_eng"}`; `lobby_title_texture_list`
def `:221`. Inner-table twins `load/free_title_texture_resources` are era-EMPTY
(`TitleTextures.cpp:55-56`, read this turn — census Q3 witness). `current_language`
decl `include/pso/ui/Language.h:12` (`extern language current_language;`).

**GVMH/GVRT law** (clone source, read this turn): era dir-field law
`psoLoadTexture.cpp` `LoadPvmFileTls` `:148-165` (0x1C-byte names, flags-gated strides;
`GvmFileHeader` comment `:104`); host driver-equivalent walk
`gx_logo_driver.cpp::frames_walk_gvm` `:257-272`: magic `GVMH`, hdr LE@4 (0x3a8),
flags BE@8 (0x000F), count BE@10, dir at 0xC stride 0x26 (attr BE@0x00, fmt BE@0x1E,
dims nibble-code @0x20 `2^(n+2)`, GBIX BE@0x22), chunk walk `off = hdr+8`,
`off += LE(off) + 8`, end==file-end invariant (p2-frames §1). Fail-closed env grammar
`gx_logo_driver.cpp:713-717`: set-but-unreadable → stderr + `return 2`; oversize/short →
`return 2`; **unset → hook silent, CI default byte-identical** (p2-frames §3).

**[tip] flags** (object-level @`8369a016f` THIS turn — every T2 era symbol SURVIVES tip;
no stop-5 trip): `TAdMultiChgGameModeGC_8023E7A8.cpp` SPLIT → pair-23 row at
`TAdMultiChgGameModeGC_Scenes.cpp:131` (release twin free `destroy_global_object`);
`load_streamed_prs_texture` → `src/pso/player/PrsTextureLoad.cpp:37` + decl
`include/pso/player/PrsTextureLoad.h:8`; `title_texture_entries` `:57→:56`,
`title_texture_filename_table` `:213→:203` (both `TTitleScene.cpp`). All T2 needles are
host-side → immune to v4 code churn; era cites in receipts stay pin-cited.

## 2 — TYPED HUNKS (only parts derivable WITHOUT the real `Title_eng.prs` bytes)

Needle counts via `git show HEAD:<path> | grep -c '<needle>'` THIS turn at `0fb3f45`
(post-T1 shape); every old-side needle == 1.

| # | file | old-side needle | count | action |
|---|---|---|---|---|
| H1a | `host/bringup/gen_ladder9_trial.py` | `    "chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_8001ED80.cpp"),` | 1 | append SRC dict entry `    "tts":   F("src/pso/ui/frontend/TTitleScene.cpp"),` |
| H1b | `host/bringup/gen_ladder9_trial.py` | `# ---------------- HG3-275 S8: run_load_callback_table (forward walker) -------` | 1 | INSERT the T2 slice+data block (§2.1) BEFORE it |
| H2 | `host/bringup/include/ladder9_trial_prelude.h` | `extern char pso_system_card_filename[0x20];` | 1 | INSERT carrier block (§2.2) AFTER its line |
| H3a | `host/bringup/hg3_trial_seam.cpp` | `int g9_tail_calls[6];` | 1 | INSERT silent counters (§3.1) AFTER its line |
| H3b | `host/bringup/hg3_trial_seam.cpp` | `P9_LD(23, "ld:lobby.init_title_scene")   P9_RL(23, "rl:lobby.destroy_global")` (`:136`) | 1 | REPLACE with hand-written wrapper + loader body (§3.2); `P9_RL(23, ...)` kept verbatim |
| H4 | `host/bringup/hg3_trial_test.cpp` | — | — | **ZERO EDITS** (T1 BUILD SEAT; both `ld:lobby.init_title_scene` vectors `:118`/`:395` stay byte-identical because note firing is unchanged — exactly one `g9_note` per pair-23 load, same tag, same counter) |

No other file touched: `bringup.mk` (seam/test rules `:558/:561/:585` unchanged — no new
TU), run.sh, waiver header, `host/gx/dl/**`, preview.sh.

### 2.1 H1b — gen T2 block (VERBATIM slices via existing `slice_fn`/`emit_data`/`keep` guards; all count 1 this turn)

```python
# ---------------- T2: title supply leg (docs/p3-t2-presheet-1.md §1) -------------
keep("initialize_lobby_title_scene  [T2]",
     *slice_fn("tts", "void initialize_lobby_title_scene(void) {",
               ["    title_scene_instance = NULL;",
                "    TLobby::update_menu_cursor();",
                "    TitleTextureFilenameTable names = title_texture_filename_table;",
                "    lobby_title_texture_list = &title_texture_list;",
                "    load_streamed_prs_texture(names.archive[current_language], &title_texture_list);",
                "    run_load_callback_table(lobby_load_callback_table, sizeof(lobby_load_callback_table));",
                "    TLobby::reset_counter();",
                "    set_current_floor_area(0);"]))
# title_texture_entries[21] :57-79 — 21 name guards, fail-loud BEFORE any write (emit_data law)
DATA_T2_TEX = emit_data("tts", DATA_TTS_TEXLIST_NAMES)   # "f256_ad" .. "s256_1st_title08", verbatim lines
DATA_T2_NAMES = emit_data("tts", DATA_TTS_FILE_TABLE)    # :213-215 {"Title","Title_eng",x4}
DATA_T2_LOBBY = emit_data("tts", DATA_TTS_LOBBY_TABLE)   # :90-95 lobby_load_callback_table[4]
```

`DATA_TTS_*` constants hold the pin lines pasted above; the `emit_data` mechanism
(`GUARD: ... data line count` this turn at gen `:113-115`) byte-guards each. The 21-name
texlist is the §4-G2 two-source gate (era `git show` vs emitted glue).

### 2.2 H2 — prelude carrier block

```cpp
/* ---- T2 title supply carriers (docs/p3-t2-presheet-1.md). Era defs VERBATIM via gen
 * glue from TTitleScene.cpp @6b38b53837: title_texture_entries[21] :57-79,
 * title_texture_list :81, lobby_load_callback_table[4] :90-95,
 * title_texture_filename_table :213-215, lobby_title_texture_list :221. [tip] :56/:203
 * + TAdMultiChgGameModeGC_Scenes.cpp:131 + PrsTextureLoad.cpp:37 @8369a016f. ---- */
struct TitleTextureFilenameTable { const char *archive[5]; }; /* era TitleSceneTables.h — seat re-anchors exact def */
extern NJS_TEXNAME title_texture_entries[21];
extern NJS_TEXLIST title_texture_list;
extern const TitleTextureFilenameTable title_texture_filename_table;
extern NJS_TEXLIST *lobby_title_texture_list;
struct LobbyLoadCallback { void (*load)(void); void (*release)(void); };  /* era decl :86-89 (struct read this turn) */
extern LobbyLoadCallback lobby_load_callback_table[4];
void initialize_lobby_title_scene(void);        /* REAL slice [T2] — era :393-402 */
s32 load_streamed_prs_texture(const char *name, NJS_TEXLIST *texlist);  /* host def seam; era route TObjPlayer_8023E480.cpp:37-52 */
/* language index carrier: era current_language (include/pso/ui/Language.h:12); host maps
 * to f7_current_language (f7_language.cpp:360, .bss era-zero JAPANESE; ENGLISH armed by
 * F7 golden leg :556) — §6 Q1. */
```

## 3 — SILENT COUNTERS + LOADER BODY (typed; no new `g9_note` tags — vector-quiet law)

### 3.1 H3a — after `int g9_tail_calls[6];`

```cpp
/* T2 pair-23 inner era legs — SILENT counters (receipt-metered, §4-G1; the strict
 * g9_note vectors hg3_trial_test.cpp:118/:395 stay byte-identical: exactly ONE note
 * per pair-23 load firing, same tag). */
int g9_t2_inner[8];            /* n23-1..8, §1 vector order, monotonic per firing */
int g9_t2_prs_rc = -1;         /* last load_streamed_prs_texture return (era s32) */
int g9_t2_row_fire[4];         /* lobby_load_callback_table rows :91-94, forward */
unsigned g9_title_bound = 0;   /* GVRT names bound into title_texture_entries */
unsigned g9_title_fmt[21];     /* dir fmt words BE, recorded NOT decoded (bytes-discovery, §5) */
```

### 3.2 H3b — wrapper + host loader (replaces the `P9_LD(23, ...)` instantiation)

```cpp
P9_RL(23, "rl:lobby.destroy_global")   /* release half STAYS counted (census T2 = load leg) */
void p9_slot_ld_23(void) { g9_ld[23]++; g9_slot_calls[23]++; g9_note("ld:lobby.init_title_scene");
                           initialize_lobby_title_scene(); }
/* era :91-94 inner-table carriers (silent): */
static void t2_row0(void){ g9_t2_row_fire[0]++; } static void t2_rel0(void){}
static void t2_row1(void){ g9_t2_row_fire[1]++; } static void t2_rel1(void){}
/* rows 2 = era EMPTY load/free_title_texture_resources (TitleTextures.cpp:55-56) — VERBATIM no-ops via glue; */
static void t2_row3(void){ g9_t2_row_fire[3]++; } static void t2_rel3(void){}

/* Host PRS-route def (era shape TObjPlayer_8023E480.cpp:37-52 [tip] PrsTextureLoad.cpp:37).
 * Host stage = DECOMPRESSED local_assets file (census §3: Title_eng staged as .gvm like
 * logo_e.gvm) — era :47 prs_decompress_buffer folded into staging. Grammar clone of
 * GX_LOGO_GVR (gx_logo_driver.cpp:713-717) + frames_walk_gvm (:257-272):
 *   env UNSET  -> era file-absent branch :42-44, return 0 — CI default byte-green;
 *   env SET+bad (unreadable/short/oversize/no-magic) -> stderr + exit(2) fail-loud;
 *   env SET+ok -> GVMH walk, bind-by-name into texlist entries, fmt RECORDED (no decode),
 *                 receipts printed, zero genuine hashes compiled in (F6.1). */
s32 load_streamed_prs_texture(const char *name, NJS_TEXLIST *texlist) {
    g9_t2_inner[4]++;
    const char *env = getenv("GX_TITLE_GVM");                 /* §6 Q5: name re-anchor vs supply sheet */
    if (!env) { g9_t2_prs_rc = 0; return 0; }                 /* era :42-44 */
    FILE *f = fopen(env, "rb");
    if (!f) { fprintf(stderr, "trial: GX_TITLE_GVM set but unreadable\n"); exit(2); }
    fseek(f, 0, SEEK_END); unsigned long n = (unsigned long)ftell(f); fseek(f, 0, SEEK_SET);
    if (n < 0x3C || n > 0x200000) { fprintf(stderr, "trial: GX_TITLE_GVM bad size\n"); fclose(f); exit(2); }
    u8 *b = (u8 *)malloc(n);                                  /* supply-side malloc, never the era cache heap (I4 §S4.4) */
    if (!b || fread(b, 1, n, f) != n) { fprintf(stderr, "trial: GX_TITLE_GVM short read\n"); free(b); fclose(f); exit(2); }
    fclose(f);
    if (memcmp(b, "GVMH", 4)) { fprintf(stderr, "trial: not a GVMH archive\n"); free(b); exit(2); }
    unsigned long hdr = b[4] | (b[5] << 8) | (b[6] << 16) | ((unsigned long)b[7] << 24);
    unsigned flags = (b[8] << 8) | b[9], count = (b[10] << 8) | b[11];
    unsigned long off = hdr + 8; unsigned bound = 0;
    for (unsigned k = 0; k < count; k++) {                    /* dir walk: stride 0x26 (flags 0x000F law) */
        const u8 *de = b + 0xC + (size_t)0x26 * k;
        char nm[0x1D]; memcpy(nm, de + 2, 0x1C); nm[0x1C] = 0;
        unsigned fmt = (de[0x1E] << 8) | de[0x1F];
        for (unsigned t = 0; t < texlist->nbTexture; t++)
            if (!strcmp(texlist->textures[t].filename, nm)) { g9_title_fmt[t] = fmt; bound++; }
        off += (unsigned long)(b[off] | (b[off+1] << 8) | (b[off+2] << 16) | ((unsigned long)b[off+3] << 24)) + 8;
    }
    uint64_t hf = t2_fnv1a64(b, n);                           /* local fnv loop (clone of p2an grammar; no cross-TU dep) */
    printf("  T2-S1 supply receipt: archive %lu bytes fnv1a64 = 0x%016llX (path withheld; bytes never committed)\n", n, (unsigned long long)hf);
    printf("  T2-S2 walk receipt: hdr 0x%lX flags 0x%04X count %u, bound-by-name %u/%u, walk end 0x%lX%s\n",
           hdr, flags, count, bound, (unsigned)texlist->nbTexture, off, off == n ? " == file end" : " != FILE END");
    g9_title_bound = bound; g9_t2_prs_rc = 1; free(b); return 1;
}
```

Era-line silent riders inside the glue `initialize_lobby_title_scene` (typed via H1b
guards): `title_scene_instance` host carrier NULL store (n23-1), `TLobby::update_menu_cursor`
/`reset_counter`/`set_current_floor_area` seam stubs bumping `g9_t2_inner[1]/[6]/[7]`
(no new notes), `run_load_callback_table` REAL walker (gen S8) over the 4-row table with
`t2_row*` carriers (n23-6 order metered by `g9_t2_row_fire[0..3]`).

**Counted-stub promotion candidates (explicit ledger):**
- PROMOTE now (pair-23 load half): `initialize_lobby_title_scene` REAL + inner silent legs.
- STAY counted (this rung): pair-23 **release** half `rl:lobby.destroy_global`;
  pair-24 `ld:tex.midashi` (f512_midashi NOT staged — census §3 "do NOT stage tonight");
  pairs 25-28 `ld:tex.player_tex/select_gamen/select_cursor/chr_sel_slot` (chr-select art,
  not title pixels); pairs 3/5/8 `ld:tex.f256_ad_pic_2/f128_ray/f512_multiplay` (census §3
  "not required"); pairs 12/13 `ld:tex.logo_e`/`ld:tex.sonic_logo` (supplied via GX_LOGO_GVR
  regime elsewhere); pairs 0/1/2/4/6/7/9/10/11/14-22/29 all stay counted.

## 4 — GATE SKETCH (era-order + two-source supply grammar)

- **G1 era-order vector:** per pair-23 firing, `g9_t2_inner[0..7]` each +1 in §1 order and
  `g9_t2_row_fire[0..3]` forward — two-source vs era file lines :394-401/:91-94
  (meter = counters, never pixel/decode numbers). Strictness law: g9_note vectors
  :118/:395 must stay byte-identical (test file unedited; suite re-run is the proof).
- **G2 texlist byte-identical:** 21 names in emitted glue vs `git show
  6b38b53837:src/pso/ui/frontend/TTitleScene.cpp` `:57-79` via `emit_data` GUARD
  (fail-loud before write) — era-law two-source, no hand-copy.
- **G3 supply fnv two-source (F6.1 precedent, p2-frames §1):** runtime-self anchor —
  loader prints archive fnv1a64; seat compares it against `title_eng.slices.json` sidecar
  (gitignored, loaded at runtime) in python same-turn; **never a compiled-in genuine
  hash**. Per-slice fnv rows ride the §5 bytes-discovery event.
- **G4 walk invariant:** `walk end == file end` (frames F0 grammar, T2-S2 print) +
  `bound-by-name == 21` (era texlist arity; >21 archive entries allowed, bound counts only matches).
- **G5 fail-closed:** env unset → return 0, zero output, CI default byte-green (era
  :42-44 file-absent branch — honest era shape, not a skip hack); env set-but-bad → rc=2
  loud (gx_logo_driver.cpp:715-717 grammar clone).
- **ZERO-PIN-MOVE PROMISE (c5dbc75d family, d5ede9bb, 0da56e92, L9 census macros):** T2
  touches no `host/gx/dl/**` file; the composite/capture/canvas goldens
  (`c5dbc75d…`/18011 B, `d5ede9bb…`/29799 B, `0da56e92…`/12082 B — p2-frames-1 ERRATA) and
  every `L9S2_*` census macro (p3-rd4-presheet-1 §2) are UNMOVED; logo/frames/menu suite
  meters byte-stable; waiver pin `d4382fcd0659357f` untouched. Frames GVMH walk is a
  READ-ONLY grammar clone.

## 5 — BYTES-DISCOVERY REMAINDER (explicit seat work; T2 lands either way)

Not derivable without the real `Title_eng.gvm` bytes — typed ONLY as measurement, never
guessed: (a) GVRT fmt codes for the 21 slices (CI8+TLUT vs CMPR vs C16 — decode laws all
landed, ROUTING needs bytes; census Q2/Q3); (b) per-slice fnv/dims table →
`title_eng.slices.json` sidecar (schema clone of `logo_e.slices.json`, p2-frames §1);
(c) dedupe groups (frames D1 grammar); (d) in-archive CLUT vs separate `.gvp`; (e) menu
records 0xB-0xE text-baked check (census Q2). **STOP-CONDITION (bytes absent): E2 runs on
the synthetic fallback** — `gen_gvr_fixture.py` grammar (fake_disc, generator-reproducible
per AGENTS §2) minting 21 GVRT chunks named byte-exact per the era texlist; every receipt
line marked `NON-ERA (synthetic fixture)`; supply sheet §4 governs the handoff — if §4
differs on landing, re-anchor before E2. T2 lands parse-only honestly either way; census
§5.1 keeps T4 STOPPED on synthetic pixels (owner eyeball of fake art is not a milestone).

## 6 — EVENTS / STOP-CONDITIONS / OPEN QUESTIONS

Events: **E1** flip + CI-default run (no env): hg3_trial green, vectors byte-identical,
`gen:` print re-counts slices/data. **E2** supply run: ENGLISH posture armed (§1 carrier),
`GX_TITLE_GVM`/`GX_TITLE_SLICES` at local_assets path-class → receipts grep + G3 python
two-source compare. **Cap E3** = one fix retry. This sheet: 0 events, 0 launches, 0 disc reads.

STOP (any ⇒ stop, receipt, never paper over): (1) supply sheet lands with different
env/sidecar/fallback contract → re-anchor §2.2/§3.2/§5 before E1; (2) bytes absent AND
synthetic cannot carry 21-name texlist → T2 parse-only, T4 stays STOP (census §5.1);
(3) fmt outside landed decode set → STOP/census/ask at the ROUTING consumer (census §5.2 —
T2 itself records only); (4) any byte-green suite drifts (census §5.4) → revert;
(5) re-pin v4 mid-seat: regen `SRC["tts"]` path must re-anchor at tip map ([tip] §1) —
STOP that slice only (census §5.5); (6) walk end != file end or bound != 21 on real bytes
→ fail-loud, no bind, report; (7) T1 receipt shows edits beyond hg3_trial_test.cpp
touching §2 files → re-anchor all needles before typing.

Open questions: (Q1) CI default picks `"Title"` (era-zero JAPANESE per f7_language.cpp:360
→ era :42-44 absent branch) — accepted, or should the supply run only ever arm ENGLISH
transient (T1 payload-arm grammar)? (Q2) `TitleTextureFilenameTable`/`NJS_TEXNAME` exact
host carrier decls — seat re-anchors vs era `TitleSceneTables.h` before typing H2.
(Q3) archive dir count == 21 exactly? bound gate tolerates >21; census the real number at
E2. (Q4) `load_title_menu_resources`/`load_title_background_resources` bodies at pin
(stayed counted here as silent carriers) — promote only if body touches title pixels;
seat reads pin bodies before E1 typing. (Q5) env names `GX_TITLE_GVM`/`GX_TITLE_SLICES`
are this sheet's derivation from the census "GX_TITLE_*" pattern — supply sheet §4 is
authority when it lands.

## 7 — RECEIPTS: move / stay (machine-counted)

MOVES: gen glue bytes (drift guard re-certifies E1; `gen:` print count increases —
seat pastes before/after line same-turn); seam TU hash (`P9_LD(23…)` instantiation →
hand-written wrapper; `ld:lobby.init_title_scene` grep count in seam STAYS 1 — verified
1 this turn); new internal counters `g9_t2_*`/`g9_title_*` (leg-local, no external
consumer asserts absolutes across them).
STAYS: hg3_trial_test.cpp CHECK count **64/64** (counted this turn at 0fb3f45; T2 adds
zero); both note vectors :118/:395 byte-identical; every other suite meter (ladder7
62/62, hg3_walk 26/26, hg3_input 17/17, logo, frames 24/24, menu 13/13); waiver-header
pin + local_assets goldens (rc-prep §3); all §4 zero-pin-move items; submodule gitlink
@6b38b53837 untouched.

Discipline: zero builds, zero launches; era reads object-level @`6b38b53837`, tip reads
object-level only for [tip] deltas; host reads `git show HEAD:<path>` at `0fb3f45`
same-turn; disc paths never printed, local_assets path-class names only; own-path add
exactly this doc; no -A, no amend, no push; no kanban.
*Claims==stat: docs/p3-t2-presheet-1.md*
