# P3-SUPPLY-ASK-CONSOL-1 — one-screen consolidated owner supply sheet (ZERO-BUILD, own-path)

Purpose: Scott is the supplier — disc-derived art reaches the port only as gitignored `host/bringup/local_assets/` drops or dtk extractions he runs. This sheet consolidates every outstanding supply ask (preflight, fontq-1/2, supply-ask-1, supply-gap-1, title-supply-1, t9 census, eyeball-pack) into ONE table, sorted by chain position, so the top of the sheet is what he must do NOW for title. ZERO-BUILD: no make/ninja/run.sh/preview/binary, no build/ writes; stdlib python reads only; `git ls-tree`/`git show HEAD:<path>` committed reads only. Disc paths never printed — path-class names (`host/bringup/local_assets/<filename>`) only. Submodule `external/pso-decomp` gitlink `8369a016f…975` held (`git ls-tree` same-turn, checkout untouched). Repo fnv1a64 prime `0x100000001B3` (NOT std FNV-1a). Staging folder = gitignored `host/bringup/local_assets/` (path-class only; bytes never committed).

Intake HEAD (write step): `281f4a51b9ec8ea727a620e451d89904e41e6974` (`git rev-parse HEAD` same-turn). Staging-folder listing re-read same-turn (28 files + README.md; every ABSENT verdict below is a filename-listing check against this listing, not a hash re-run). Cited shas re-verified `merge-base --is-ancestor` YES same-turn: a280bcd, 54b974f, e3dbc2f, 461ac48, 34a0c8c, c317ce5, 9e752df, 73a430e, 0febdd9, ef9e6d8. Working tree never read as source except `host/bringup/local_assets/` (read-only listing). No -A, no amend, no push, no kanban, no builds, no writes outside this doc. Scott Lowry identity.

Chain position: a3-fix (in flight) → R-c → T2 → T3 → BK → T6a → T4-synth → T5-capture → owner-eyeball. T9c/R-d/G4-row-6 are post-chain / non-pixel legs; they are NOT on the title chain.

**Verdict key:** ABSENT = filename-listing check only, this turn. PASS = already in local_assets (listing check, this turn).

## A. TITLE CHAIN — do NOW (top of sheet)

| # | Ask (path-class) | One-line action | Expected fnv1a64 / size | Blocks (rung) | Verdict |
|---|---|---|---|---|---|
| A1 | `host/bringup/local_assets/Title_eng.prs` (preferred: raw PRS; accepted alt `Title_eng.gvm`, decompress-only, ≤ 0x100000, GVMH magic @0) | `dtk vfs cp --no-decompress <pinned game.iso>:Title_eng.prs <dest>` (raw) OR PRS-decompress to `Title_eng.gvm` (byte-exact, no hand-patching) | NO golden; decompressed ≤ 0x100000 (supply-ask §2/§4; title-supply §1 budget law) | T4-synth title-genuine legs (P12/stop-9; tonight = exit-3 expected, synth NEVER substitutes); T5-capture LEG 2 (only legal genuine run tonight); owner-eyeball era-art acceptance (supply ask row 13) | ABSENT — **OWNER-ACTION** |
| A2 | `Title_eng` footage — **owner image, not a file** | capture ONE post-PRESS-START frame from your own PSO EP1 US play footage (t4-presheet H-5) | n/a (image) | T4/T5 ±0 pixel anchor + owner-eyeball era-art acceptance (H-5/§284); no anchor exists today | **OWNER-ACTION** (not a file) |
| A3 | Signboard / main-menu footage — **owner image, not a file** | capture ONE logo/title-phase signboard wall frame + any EP main-menu frame with title string | n/a (image) | a3-fix discriminator: signboard px (274,114) magenta-vs-near-black + menu stem (71,335) cream-vs-gray decide rc-retype slots 32/34 (p3-a3-impact-1 §"cheapest discriminators"); blocks a3-fix in-flight | **OWNER-ACTION** (not a file) |
| A4 | `host/bringup/local_assets/f256_hyouji.prs` (alt `.gvm`) | `dtk vfs cp --no-decompress <pinned game.iso>:f256_hyouji.prs <dest>` (raw) OR PRS-decompress to `.gvm` (≤ 0x200000 disc-route alloc law) | NO golden; size unknown | R-c swap-in: LIST-C slot-1 page × `f256_hyouji_b.gvp` (bank 0x41) + first-menu interior (LIST-D slot-11 × `b256_mainmenu`) | ABSENT — **OWNER-ACTION** |
| A5 | `host/bringup/local_assets/f256_hyouji_b.gvp` | `dtk vfs cp --no-decompress <pinned game.iso>:f256_hyouji_b.gvp <dest>` (loose GVPL, raw bytes, lowercase era name) | NO golden; 0x210 (528 B) expected | R-c: chrome frame TLUT bank 0x41 (rc-slice §1a) | ABSENT — **OWNER-ACTION** |
| A6 | `host/bringup/local_assets/b256_mainmenu.gvp` | `dtk vfs cp --no-decompress <pinned game.iso>:b256_mainmenu.gvp <dest>` (loose GVPL, raw bytes, lowercase era name) | NO golden; 0x210 (528 B) expected | R-c: first-menu interior slot-11 TLUT bank 0x44 (rc-slice §1a) | ABSENT — **OWNER-ACTION** |

Notes A1–A6: `title_eng.slices.json` / `f256_hyouji.slices.json` sidecars are DERIVED BY US from the landed `.gvm` — never staged by owner (see section D). R-c lands on stand-ins today (`sinbd.gvr` × `hyouji_a.gvp` real-era-wrong-bank pair + synthetic CI8 bank) — A4–A6 are authenticity-only, non-blocking for tonight's chain, but are the R-c re-pin set. `sinbd.gvr`/`hyouji_a.gvp` are ALREADY PRESENT (see section E) and are the current chrome stand-ins.

## B. DECISION / R-d — non-pixel, non-title-chain

| # | Ask (path-class) | One-line action | Expected fnv1a64 / size | Blocks | Verdict |
|---|---|---|---|---|---|
| B1 | `host/bringup/local_assets/TextEnglish.pr2` | `dtk vfs cp --no-decompress <pinned game.iso>:TextEnglish.pr2 <dest>` (RAW encrypted bytes — do NOT decrypt; era XOR/PRS decode chain is not the host seat) | 45408 B; sha1 `90159606e25c4a486f84d189f854ea163b40756e` (data.json @pin, the ONLY checklist assets with real rows) | G4 row-6 decision (p2-f8-g4-spec-1: TWindowKeyBoardSoft BLOB-GATED); T9c guide/banner strings (blocks 0x13/0x15/0x28) — entry-ids only until pair + decode seat exist | ABSENT — **OWNER-ACTION** |
| B2 | `host/bringup/local_assets/TextEnglish.pr3` | `dtk vfs cp --no-decompress <pinned game.iso>:TextEnglish.pr3 <dest>` (same raw encrypted regime) | 109 B; sha1 `f26ede40afdd5fa2ee4a78be6c52db4797d78723` | same pair with B1 | ABSENT — **OWNER-ACTION** |
| B3–B9 (7 rows) | `host/bringup/local_assets/f256_hyouji_c.gvp`, `f256_actionpallet_a.gvp`, `f256_actionpallet_b.gvp`, `f256_actionpallet_c.gvp`, `r256_symparts.gvp`, `f256_duelcount.gvp`, `f256_carsol.gvp` | `dtk vfs cp --no-decompress <pinned game.iso>:<name> <dest>` (loose GVPL, raw bytes, lowercase era name) | NO golden; 0x210 (528 B) expected each | full R-d window tree: banks 0x42/0x45/0x46/0x47/1/0x4A/0x43 (TWindowBase.cpp:874-882,:906-914) — NOT on the title chain | ABSENT — **OWNER-ACTION** |

## C. MODE-SELECT (T9c) — post-chain, genuine pixels only

| # | Ask (path-class) | One-line action | Expected fnv1a64 / size | Blocks | Verdict |
|---|---|---|---|---|---|
| C1 | Mode-select footage — **owner image, not a file** | capture ONE mode-5 screen at rest (both buttons + banner + guide lines) + one mid-entry frame (ray sweep) | n/a (image) | T9c ±0 anchor + milestone-name settlement (mode-5 `TAdSelectGameModeGC` vs mode-4 `TAdStorySelectGC`); rides the same sitting | **OWNER-ACTION** (not a file) |
| C2–C9 (8 rows) | `host/bringup/local_assets/f256_player_tex_eng.prs` (N1), `f256_selectgamen_a_eng.prs` (N2), `f256_ad_eng.prs` (N3), `AdDrawLineTask.prs` (N4 — **RelocatedFile data blob, 0x4800, NOT GVM/GVRT — size+fnv only, never through the archive walker**), `f512_midashi_eng.prs` (promo 1), `f256_ad_pic_2.prs` (promo 2), `f256_backtext.prs` (promo 3), `f128_ray.prs` (promo 4) | `dtk vfs cp --no-decompress <pinned game.iso>:<name> <dest>` (raw `.prs` stream bytes verbatim; same streamed-PRS grammar as title-supply §1 S1–S3) | NO golden; size unknown (each arrival = a fmt-discovery event; fmt outside {0x09 CI8, 0xa08 CI4, 0x0E CMPR} ⇒ census stop-2) | T9c genuine pixels: M5 (N1), M6/M7 (N2), M8 (N3), M10 (N4, data-class), M4 (promo 1), M1 (promo 2), M2 (promo 3), M3 (promo 4) | ABSENT — **OWNER-ACTION** |

Note: the 7 `epi_*_synth.gvm` + 7 `epi_*_synth.slices.json` + `epi_addrawlinetask_synth.prs` stand-ins are PRESENT and synth-legal for T9c synth silhouettes ONLY — never genuine pixels. Synth never substitutes for owner art (synth-never-owner-art law).

## D. NO-ACTION — sidecars derived by US (never staged)

| Ask (path-class) | Why | Verdict |
|---|---|---|
| `title_eng.slices.json` (sidecar, ~3848 B-class) | derived from landed `Title_eng.gvm` per-slice (GX_FRAMES_SLICES grammar, p2-frames §1/F6.1) | **NO-ACTION** — derived post-staging |
| `f256_hyouji.slices.json` (sidecar) | same — derived from landed `f256_hyouji.gvm` | **NO-ACTION** — derived post-staging |

## E. PASS — already in local_assets (filename-listing check, this turn)

| File | Expected (owning doc) | Consumed by |
|---|---|---|
| `S18all04.fon` | 650880 B, fnv `0x9FC7883109C94D02` (fontq-2 F0) | a3-fix/R-c/T2/T3/BK font leg |
| `b256_menutext01_e.GVP` | 48 B, fnv `0xBD4DD1C8E5D4569E` (supply-gap row 14) | a3-fix/R-c/T3/BK MUST-NOT pins (name-case drift; fnv match) |
| `sinbd.gvr` | 65552 B, fnv `0x580CC3F5451A3EDC` (rc-prep §3) | a3-fix/R-c/BK genuine legs; R-c chrome stand-in |
| `hyouji_a.gvp` | 528 B, fnv `0x7818A36ACF96C1EB` (rc-prep §3) | a3-fix/R-c/BK genuine legs |
| `logo_e.gvm` | 492848 B, fnv `0x1C29B433471C69A8` (supply-gap row 16) | frames-genuine (a3-fix/R-c/BK) |
| `logo_e.slices.json` | 3848 B, NO golden (runtime-reference sidecar) | frames-genuine |
| `title_synth.gvm` | 65606 B, fnv `0xFC1F1EB79CB71A66` (synth-title §1) | T2/T4/T5 synth (P11/Q5) |
| `title_synth.slices.json` | 607 B, fnv `0xEB23B61F7CBA5376` (synth-title §1) | T2/T4/T5 synth (reference only) |
| `TextureEnglish.gvm` | 108832 B, fnv `0x6A29CC5D67ED5493` (supply-gap row 11) | F7 language set (R-d completeness) |
| `f256_alphabet.gvp` | 48 B, fnv `0xFD64FE8173D72E60` | F7 bank 0x48 |
| `f256_symbolsetumei_eng.GVP` | 48 B, fnv `0x5849AF58ED09690C` (case drift; fnv match) | F7 bank 0x49 |
| `f128_keyeng.GVP` | 48 B, fnv `0xBC9F63CC364D1D96` | F7 bank 2 |
| `f064_wordmojitex_eng.GVP` | 48 B, fnv `0x7A502F0A7A9AA3A4` | F7 bank 3 |
| `epi_*_synth.gvm` ×7 (ad_pic_2, backtext, ray, midashi_eng, player_tex_eng, selectgamen_a_eng, ad_eng) | per synth-epi §1, all PRESENT | T9c synth-only |
| `epi_*_synth.slices.json` ×7 | sidecars, PRESENT | T9c synth-only |
| `epi_addrawlinetask_synth.prs` | 363 B, fnv `0xBF714CAF3E3DABC3` (synth-epi §1) | T9c synth-only (N4 synth) |

**PASS count: 13 era/synth core rows + 15 epi synth rows = 28 files** (listing-verified this turn).

## F. Counts (exact, this turn)

- **OWNER-ACTION rows: 24** — A1 Title_eng bytes (1) + footage A2/A3/C1 (3) + R-c trio A4–A6 (3) + TextEnglish pair B1–B2 (2) + R-d banks B3–B9 (7) + mode-select files C2–C9 (8).
- **NO-ACTION rows: 2** — title_eng.slices.json, f256_hyouji.slices.json (derived by us).
- **PASS rows: 28** — 13 core + 15 epi synth (section E).
- **SEAT-SIDE / not-ask rows:** `S18all04.fon` F0 re-verify, `title_synth` pair (T2/T4/T5), F7 language set, logo_e pair, sinbd/hyouji_a pair — all PRESENT, no owner action.
- **Owner decisions (NOT supply asks):** AA smoothing option (keep/retire — accepted look = sharp, default-off); full 12-asset staging pass (optional — minimum-viable trio = A4–A6); waiver law (`93f0e5fa…`-only, any move needs Scott's explicit OK).

## G. Discipline / cites

ZERO-BUILD — no make/ninja/run.sh/preview.sh launches; stdlib python reads only; local_assets read-only (filename listing only, never hashed for verdicts in this sheet — goldens cited from owning docs, re-hash belongs to the extracting lane). Submodule `external/pso-decomp` detached @`8369a016f…975`, never checked out, era reads never performed. Disc paths never printed; local_assets path-class names only. Own-path add exactly this one file; no -A, no amend, no push, no kanban, no builds, no writes outside this doc. Scott Lowry identity. Claims==stat: docs/p3-supply-ask-consol-1.md (1 file).

Sources read IN FULL (committed, `git show HEAD:<path>`, this turn): docs/p3-supply-preflight-1.md (a280bcd), docs/p2-fontq-1.md, docs/p2-fontq-2.md, docs/p3-t9-census-1.md (461ac48), docs/p3-eyeball-pack-1.md, docs/p3-supply-ask-1.md (54b974f), docs/p3-supply-gap-1.md (e3dbc2f), docs/p3-title-supply-1.md, docs/p3-t9c-presheet-1.md, docs/p3-t4-presheet-1.md (H-5), docs/p3-a3-impact-1.md, docs/p2-font-f7-open.md.
