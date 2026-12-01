# P3-T2-PRESHEET-1 — rung T2 title supply leg at phase-10 INIT: `initialize_lobby_title_scene` real + fail-closed GVM supply, GVM-grammar clone, pre-authored zero-build

Authored at pso-metal HEAD `596a5d0` (git rev-parse same-turn), submodule
`external/pso-decomp` READ-ONLY detached `6b38b538372ce6d9bba71d318709940398ae89d3`
(git submodule status same-turn; every era cite object-level `git show 6b38b53837:<path>`
THIS turn; tip `8369a016f` [tip] cross-checks object-level `git grep` THIS turn).
Companions read in full THIS turn: AGENTS.md, p3-title-census-1 (T2 row §4, supply §3,
stops §5), p2-frames-1 (§1 GVMH/GVRT walk + §3 hooks/sidecar grammar — cloned here),
p3-t1-presheet-1 (seat coordination). **DEPENDENCY FLAG: `docs/p3-title-supply-1.md`
ABSENT at sheet start** (sibling lane writing it now) — formats here derive from census
T2 row + p2-frames grammar; if the supply sheet lands with a different env-name/sidecar
schema/fallback contract, diff against §4/§5 and re-anchor before E1 (stop-condition 1).
T1 COORDINATION: HEAD 596a5d0 already carries T1 (hg3_trial_test.cpp CHECK count 64 =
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

Needle counts via `git show HEAD:<path> | grep -c '<needle>'` THIS turn at `596a5d0`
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
  meters byte-stable; waiver pin `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` untouched. Frames GVMH walk is a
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
STAYS: hg3_trial_test.cpp CHECK count **64/64** (counted this turn at 596a5d0; T2 adds
zero); both note vectors :118/:395 byte-identical; every other suite meter (ladder7
62/62, hg3_walk 26/26, hg3_input 17/17, logo, frames 24/24, menu 13/13); waiver-header
pin + local_assets goldens (rc-prep §3); all §4 zero-pin-move items; submodule gitlink
@6b38b53837 untouched.

## 9 — ERRATA ADDENDUM (P3-LANDPLAN-1 fold; this section GOVERNS §1-§7 on conflict — sole T2 authority)

Authored at pso-metal HEAD `4666f92` (`git rev-parse` same-turn; task floor `b59a841+` verified
descendant via merge-base — wave moved `b59a841` landplan-addendum → `4666f92` a3-fix sheet, both
docs-only since v5 step-2 `240d895`). Submodule READ-ONLY detached `8369a016f` (gitlink
post-v5-step-2; §1/§7 pin-cites to `6b38b53837` remain valid as era-citation pins). Authority:
`docs/p3-landplan-1.md` §2 merged truth table FIX rows 3/5/7/8/9, §1.2 EV-2/EV-4, §2 "Stop-1
re-anchor" refinement; supply law `docs/p3-title-supply-1.md` §4/§5. This lane wrote ZERO code,
ZERO builds, ZERO seat; file set unchanged (this doc only). [post-v5] flags = recipe renames
landed at HEAD; every count below machine-grepped `git show HEAD:<path> | grep -cF` THIS turn.

### 9.1 §3.2 H3b — CORRECTED full hunk body (replaces §3.2 as-typed verbatim; FIX rows 3/5/7/8/9)

```cpp
P9_RL(23, "rl:lobby.destroy_global")   /* release half STAYS counted (census T2 = load leg) */
void p9_slot_ld_23(void) { g9_ld[23]++; g9_slot_calls[23]++; g9_note("ld:lobby.init_title_scene");
                           initialize_lobby_title_scene(); }
extern "C" s32 pso_bringup_run_prs(u8 *out, u8 *in, s32 cap); /* landed host prs decoder —
    host/bringup/prs_support.cpp:7 (needle `s32 pso_bringup_run_prs`, count 1 @HEAD); rc = output
    byte count, -1 = era error (prs.cpp tail `return size;` / `return -1;` @pin) */
/* era :91-94 inner-table carriers (silent) — unchanged from §3.2 as-typed */
static void t2_row0(void){ g9_t2_row_fire[0]++; } static void t2_rel0(void){}
static void t2_row1(void){ g9_t2_row_fire[1]++; } static void t2_rel1(void){}
static void t2_row3(void){ g9_t2_row_fire[3]++; } static void t2_rel3(void){}

s32 load_streamed_prs_texture(const char *name, NJS_TEXLIST *texlist) {
    g9_t2_inner[4]++;
    const char *env = getenv("GX_TITLE_GVM");
    if (!env) { g9_t2_prs_rc = 0; return 0; }                 /* row 1 AGREE — era :42-44 absent */
    FILE *f = fopen(env, "rb");
    if (!f) { fprintf(stderr, "trial: GX_TITLE_GVM set but unreadable\n"); exit(2); }  /* row 2 */
    fseek(f, 0, SEEK_END); unsigned long n = (unsigned long)ftell(f); fseek(f, 0, SEEK_SET);
    if (n < 0x3C || n > 0x100000) {                           /* §9-F3 row 3 FIX: cap 0x200000→0x100000
        * (era budget — supply §1: "Decompressed size budget: 0x100000 (TObjPlayer_8023E480.cpp:46 …
        * a staged Title_eng.gvm bigger than 1 MiB contradicts era law and must be flagged, not
        * absorbed"; pin :46 read this turn `buf = TQuestVmDownLoadServer::alloc(0x100000);`, tip
        * successor src/pso/player/PrsTextureLoad.cpp:46 `buf = alloc(0x100000);`). n<0x3C floor KEPT
        * (landplan row 3: "keep T2's n < 0x3C floor = header+1 record"). */
        fprintf(stderr, "trial: GX_TITLE_GVM bad size\n"); fclose(f); exit(2); }
    u8 *b = (u8 *)malloc(n);
    if (!b || fread(b, 1, n, f) != n) { fprintf(stderr, "trial: GX_TITLE_GVM short read\n"); free(b); fclose(f); exit(2); }  /* row 4 */
    fclose(f);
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
    const char *bn = strrchr(env, '/'); bn = bn ? bn + 1 : env;   /* path never printed */
    const int synth = (strncmp(bn, "Title_eng.", 10) != 0);       /* §9-F8 row 8 FIX: era-named basename =
        * genuine; else explicit opt-in REQUIRED — supply §5: "absent ⇒ synthetic path refuses (no
        * silent fallback); present ⇒ prints the NOT era art receipt line (§4b)" */
    if (synth && !getenv("GX_TITLE_SYNTHETIC")) {
        fprintf(stderr, "trial: non-era-named supply and GX_TITLE_SYNTHETIC unset — refuse\n"); free(b); exit(2); }
    unsigned long hdr = b[4] | (b[5] << 8) | (b[6] << 16) | ((unsigned long)b[7] << 24);
    unsigned flags = (b[8] << 8) | b[9], count = (b[10] << 8) | b[11];
    unsigned long off = hdr + 8; unsigned bound = 0;
    for (unsigned k = 0; k < count; k++) {                    /* row 6 AGREE — landed walk clone (frames_walk_gvm :257) */
        const u8 *de = b + 0xC + (size_t)0x26 * k;
        char nm[0x1D]; memcpy(nm, de + 2, 0x1C); nm[0x1C] = 0;
        unsigned fmt = (de[0x1E] << 8) | de[0x1F];
        for (unsigned t = 0; t < texlist->nbTexture; t++)
            if (!strcmp(texlist->textures[t].filename, nm)) { g9_title_fmt[t] = fmt; bound++; }
        off += (unsigned long)(b[off] | (b[off+1] << 8) | (b[off+2] << 16) | ((unsigned long)b[off+3] << 24)) + 8;
    }
    const unsigned expected = count < 21u ? count : 21u;      /* §9-F7 row 7 FIX — see §9.4 restatement */
    if (bound != expected || (!synth && bound != 21u)) {      /* real→21 else stop-6 loud; synth→1 + banner */
        fprintf(stderr, "trial: G4 fail — bound %u expected %u\n", bound, expected); free(b); exit(2); }
    uint64_t hf = t2_fnv1a64(b, n);
    if (synth) printf("  SYNTHETIC title supply — NOT era art\n");   /* §9-F9 row 9: supply §4 VERBATIM string */
    printf("  T2-S1 supply receipt:%s archive %lu bytes fnv1a64 = 0x%016llX (path withheld; bytes never committed)\n",
           synth ? " [SYNTHETIC]" : "", n, (unsigned long long)hf);
    printf("  T2-S2 walk receipt:%s hdr 0x%lX flags 0x%04X count %u, bound-by-name %u/%u (expected %u), walk end 0x%lX%s\n",
           synth ? " [SYNTHETIC]" : "", hdr, flags, count, bound, (unsigned)texlist->nbTexture, expected, off,
           off == n ? " == file end" : " != FILE END");
    g9_title_bound = bound; g9_t2_prs_rc = 1; free(b); return 1;
}
```

§3.2's pre-amble comment block is amended: fail-loud outcomes are `exit(2)` per seat TU grammar
(landplan rows phrase "rc=2" = process rc; the seam TU has no return-to-caller path — same as
§3.2 as-typed). Silent riders, G1/row-10 role split, counted-stub ledger: UNCHANGED.

### 9.2 §2.1 H1b — CORRECTED rows (EV-4 def ownership + EV-2 retype; other §2.1 rows stand)

```python
keep("initialize_lobby_title_scene  [T2]",
     *slice_fn("tts", "void initialize_lobby_title_scene(void) {",
               ["    title_scene_instance = NULL;",
                "    update_menu_cursor();",   # [post-v5] EV-2 RETYPE: tip TTitleScene.cpp:379 (pin :395
                                               #  "TLobby::update_menu_cursor();" DEAD at tip — diff this
                                               #  turn; body at tip :377-385, 7/8 lines byte-identical)
                "    TitleTextureFilenameTable names = title_texture_filename_table;",
                "    lobby_title_texture_list = &title_texture_list;",
                "    load_streamed_prs_texture(names.archive[current_language], &title_texture_list);",
                "    run_load_callback_table(lobby_load_callback_table, sizeof(lobby_load_callback_table));",
                "    TLobby::reset_counter();",
                "    set_current_floor_area(0);"]))
keep(*emit_data("tts", ["TTitleScene *title_scene_instance;"]))  # EV-4 FIX — T2 ADDS the def (landplan
    # §1.2 verbatim: "T2 intake adds keep(*emit_data(\"tts\", [\"TTitleScene *title_scene_instance;\"]))
    # row; T3 intake then DROPS its own def row (dedup)". Era def @pin TTitleScene.cpp:219 [tip :208],
    # byte-identical pin↔tip (diff this turn). Machine-proof the gap was real: `git grep
    # title_scene_instance HEAD -- host/**` = 0 refs → §2.1 as-typed E1 link gap. Dedup law =
    # first-lander wins; T2 lands before T3 (landplan §1.1) → T2 owns, T3's §-row dropped at ITS intake.
```

`DATA_T2_TEX/NAMES/LOBBY` guards [post-v5]: slice bodies byte-identical pin↔tip — machine-diffed
this turn: texlist pin `:57-79`↔tip `:56-78`, lobby table pin `:90-95`↔tip `:83-88`, filename
table pin `:213-215`↔tip `:203-205`, defs pin `:219/:221`↔tip `:208/:210` — all zero-diff.

### 9.3 §2 needle table — H1a CORRECTED [post-v5] + full intake re-count @`4666f92`

v5 step-1 recipe rename LANDED: `TAdSinglePlyChrSelectGC_8001ED80.cpp` → `…_GlobalState.cpp`
(gen `:61` this turn). Corrected H1a row:

| # | file | old-side needle | count | action |
|---|---|---|---|---|
| H1a **[post-v5]** | `host/bringup/gen_ladder9_trial.py` | `    "chs2":  F("src/pso/ui/frontend/TAdSinglePlyChrSelectGC_GlobalState.cpp"),` | **1** (old text 0) | append SRC entry `    "tts":   F("src/pso/ui/frontend/TTitleScene.cpp"),` (tip path exists — verified) |

Re-count (all `grep -cF` at HEAD this turn): H1b S8-comment **1** ✓ · H2 `pso_system_card_filename`
**1** ✓ · H3a `int g9_tail_calls[6];` **1** ✓ · H3b `P9_LD(23, "ld:lobby.init_title_scene")   P9_RL(23, …)`
**1** ✓ · seam `ld:lobby.init_title_scene` **1** ✓ (`"tts"` key absent — append safe) ·
mk needle `$(GEN)/ladder9_trial_glue.o $(OUT)/hg3_trial_seam.o $(OUT)/hg3_trial_test.o` **1** ✓ (§9.6) ·
hg3_trial_test.cpp `grep -c 'CHECK('` = **64** → meter **63** (audit-3 grep−1 law; landplan baseline;
test file untouched by v5 — vectors `:118`/`:395` byte-present, count of `ld:lobby.init_title_scene`
= 2 vectors as promised). Host grammar cites re-anchored (audit-3): `frames_walk_gvm` **:257** ✓
unchanged; fail-closed block is **:708-717** (needle `logo: GX_LOGO_GVR set but unreadable` :715) —
§1's ":713-717" cite reads to the :708-717 block. Era override cite line-offset disclosed:
supply/landplan cite `text_803DD5E0.cpp:417`; @pin the statement sits at **:419** (`    list->nbTexture
= header->texture_count;`), and **:417** is exact at tip successor `src/pso/render/TextureLoad.cpp`
(both read this turn — same line text; the `:417` number rides tip, code fact unchanged).

### 9.4 §4 G4 — restated leg (row 7 FIX; synthetic 1-record supply PASSES)

Landplan row 7 merged law, verbatim: "**FIX: expected = min(21, matches)**: real→21 (mismatch =
stop-6 fail-loud), synth→1 with banner" — typed in §9.1 as `expected = min(21, count)` (dir record
count; `bound` already counts only matches, so >21 archives keep the original tolerance). G4 now
reads: **`bound == min(21, archive count)` AND (synth ⇒ 1 + banner, real ⇒ exactly 21)**. Both
required cites:
- Era count-override law — supply §2: "`list->nbTexture = header->texture_count` — **the archive
  count overrides 21** (`:417`)" (line-offset note §9.3).
- Supply §4 gate-compatibility, verbatim: "era law overwrites `nbTexture→1` and binds entry 0 with
  the byte-identical era name, so the T2 compile-time 21-name texlist gate (byte-identity vs
  `git show 6b38b53837:src/pso/ui/frontend/TTitleScene.cpp:57-79`) stays independent of which
  supply is loaded."

Consequently G2 (21-name `emit_data` GUARD) is UNTOUCHED and supply-INDEPENDENT: compile-time vs
era source, decoupled from runtime record count — a 1-record synth archive passes G4 and never
touches G2. Loader records only; it does NOT mutate `texlist->nbTexture` (era override is the era
loader's job; host regime = fmt-recorded-never-decoded).

### 9.5 §5/§6 — superseded stops + synth-fixture correction

- **Stop-1 (old) DISCHARGED by this section**: supply landed (1f9856f §5); §9 IS the re-anchor —
  env names `GX_TITLE_GVM`/`GX_TITLE_SLICES` confirmed, `GX_TITLE_SYNTHETIC`/`GX_TITLE_EXIT` added
  to the namespace contract (§6 Q5 closed; landplan §4 ledger: unique, no collision).
- **Stop-2 (old) SUPERSEDED** (landplan §2 refined stop-1, verbatim): "T2's compile-time G2
  texlist gate (21 names vs era source) is supply-INDEPENDENT, so **T2 lands fully on synth
  (E1 + E2-synth, labeled, per rows 7-9)**; T4's owner-eyeball full look still requires real
  `Title_eng` — stop-1 survives for T4 unchanged." → **only T4 STOPs on bytes**; T2 never lands
  parse-only. §5's fixture spec also corrected [post-v5→supply §4]: synth = `title_synth.gvm`,
  **ONE record** (`f256_ad`, fmt 0x0009, 256×256, record-0xA silhouette), NEVER 21 GVRT chunks,
  NEVER the era name; §5's "21 GVRT chunks named byte-exact" phrasing VOID — supply §4 governs.
- Stops 3-7 UNCHANGED (stop-6 now consumes §9.4's expected-bound gate). Receipt wording row 9
  merged: supply's exact string `SYNTHETIC title supply — NOT era art` banner + `[SYNTHETIC]`
  prefixes on T2-S1/S2 (typed §9.1); §5's `NON-ERA (synthetic fixture)` phrasing VOID.

### 9.6 §2 "No other file touched" — AMENDED: one compile-visible leg (machine-count = 1)

`bringup.mk` hg3_trial_test link rule (`:585`, needle §9.3) gains ONE prereq pair:
`$(GEN)/prs_glue.o $(OUT)/prs_support.o \` — required by §9.1's `pso_bringup_run_prs` call
(neither object is on the current rule — verified `sed -n '577,588p'` this turn). No new source
TU authored; no other mk rule moves. All other §2 "no other file" items (run.sh, waivers,
`host/gx/dl/**`, preview.sh, hg3_trial_test.cpp ZERO-edit) STAND.

### 9.7 EVENTS (corrected) + SEAT-READY flag

Machine count of §9-added compile-visible legs = **1** (§9.6 mk link line; §9.1/§9.2 code rides
existing E1 regen/compile). Corrected estimate: **2 typical / cap 4** (was 2/3 — +1 fix-retry
headroom for the PRS-link leg). Gate truth unchanged: E1 CI-default green (meter stays 63/63,
zero CHECKs added) + E2 receipts + fnv two-source. **T2: SEAT-READY** at `4666f92` with §9 folded —
a3-free (landplan §3: "ALL of T2 … law-free"), bytes-free (E2-synth legit, §9.5), seats immediately
after v5's in-seat steps per landplan §1.1 order; intake duty = re-grep §9.3 needles at seat-time
HEAD (any drift → retype, T2 stop-5 law).

§9 discipline: zero builds/launches/disc reads; all counts machine-grepped same-turn at `4666f92`
(era/tip reads object-level via `git show` on the detached submodule, untouched); host cites
needle-anchored; disc paths never printed, local_assets path-class names only; own-path add
exactly this doc; no -A, no amend, no push; no kanban.
Discipline: zero builds, zero launches; era reads object-level @`6b38b53837`, tip reads
object-level only for [tip] deltas; host reads `git show HEAD:<path>` at `596a5d0`
same-turn; disc paths never printed, local_assets path-class names only; own-path add
exactly this doc; no -A, no amend, no push; no kanban.
*Claims==stat: docs/p3-t2-presheet-1.md*

## 10 — SHIFT-ERRATA (fold-in from `docs/p3-post-v8-anchor-precheck-1.md` §1 T2 table + §2 seat-4 verdict; append-only; needle-not-line duty governs)

| stale cite/needle | corrected value | basis |
|---|---|---|
| §9.3/§2 row H2 `pso_system_card_filename` base cite `:130` | `:135` post-v7b (needle text UNCHANGED, count==1) | precheck-1 §1 T2 row 4: W2 +3 (insert before `struct TAdSinglePlyChrSelectGC` @:105) + W4 +2 (after `extern s32 card_load_sequence_state;` @:129), 426-5 §1 typed hunks; verified THIS turn @`ca63288`: `git show HEAD:host/bringup/include/ladder9_trial_prelude.h` grep -cF `extern char pso_system_card_filename[0x20];` = **1 @:130**; W2/W4 insert simulation → **1 @:135** |
| §9.6 mk cite `:585` (clean HEAD) vs `:588` (dirty, mirror) | NO change to needle; cite drift ruled out-of-scope | precheck-1 §1 T2 last row: +3 dirty-mk cite drift — t23 §1 needle-not-line ruling already governs here; noted, not restated |

H2 types full needle text, not a line number: count==1 governs pre- and post-v7b. ZERO-BUILD; docs-only own-path append; no hunk retyped.
