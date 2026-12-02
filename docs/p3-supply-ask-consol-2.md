# P3-SUPPLY-ASK-CONSOL-2 — consolidated owner supply-ask sheet, refresh (ZERO-BUILD, own-path)

Purpose: re-verify every open ask from docs/p3-supply-ask-consol-1.md against the live tree and re-issue the ONE one-screen sheet. Scott is the supplier — disc-derived art reaches the port only as gitignored `host/bringup/local_assets/` drops or dtk extractions he runs. ZERO-BUILD: no make/ninja/run.sh/preview/binary, no build/ writes; stdlib python reads only; `git ls-tree`/`git show HEAD:<path>` committed reads only. Disc paths never printed — path-class names (`host/bringup/local_assets/<filename>`) only. Submodule `external/pso-decomp` gitlink `8369a016f…975` held (`git ls-tree HEAD external/pso-decomp` same-turn, checkout untouched). Repo fnv1a64 prime `0x100000001B3` (NOT std FNV-1a). Staging folder = gitignored `host/bringup/local_assets/` (path-class only; bytes never committed). Own-path add exactly this one file; no -A, no amend, no push, no kanban, no builds, no writes outside this doc. Scott Lowry identity. Claims==stat: docs/p3-supply-ask-consol-2.md (1 file).

Intake HEAD (write/commit step): `f5384331c5162aba288b396d608cff0730c6f1ea` (`git rev-parse HEAD` same-turn; HEAD moved 73e3e83→f538433 mid-lane by two docs-only sibling commits P3-T4SYNTH-ARM-1 (69857c5) + P3-OPENSEET-PRESCREEN-2 (4826366) + P3-BAND-DELTA-2 (f538433) — host/ code delta EMPTY in that band; write-step HEAD 73e3e83 re-resolved at commit step). `git status --porcelain` same-turn — 6 sibling-owned M files (gx_dl.c / gx_dl.h / gx_dl_metal.m / gx_menu_dl.h / gx_menu_driver.cpp / preview.sh — the live build seat's R-c payload; never read/staged/touched), untracked build/ + scratch/ siblings left alone, nothing staged at lane end. consol-1 landed `f3fcfe6`; its 10 cited shas re-verified `merge-base --is-ancestor` YES same-turn (a280bcd, 54b974f, e3dbc2f, 461ac48, 34a0c8c, c317ce5, 9e752df, 73a430e, 0febdd9, ef9e6d8). consol-1's own PASS listing re-read same-turn (28 files + README.md; every ABSENT verdict below is a same-turn filename-listing check against this listing). Same-turn re-hash of every present file (fnv1a64 + size + dims) — all goldens match consol-1 §E / a280bcd preflight (see section E). Working tree never read as source except the read-only `host/bringup/local_assets/` listing/hashing (fnv/dims only). No -A, no amend, no push, no kanban.

Verdict key: **OPEN** = asset/footage ask still outstanding (filename-listing or owner-image check, this turn). **LANDED** = ask satisfied by landed work (sha cited). **DEAD** = ask superseded by landed work (sha cited). **NO-ACTION** = derived by us, never staged by owner. **PASS** = already in local_assets (listing + fnv/dims, this turn).

Chain position (unchanged): a3-fix (E1 3f453c7 + E2 aad13b8 LANDED) → R-c (IN FLIGHT — trio uncommitted) → T2 → T3 → BK → T6a → T4-synth → T5-capture → owner-eyeball. T9c/R-d/G4-row-6 remain post-chain / non-pixel legs.

## 0. TITLE-SCREEN BYTE ASK — top of sheet (the ONE new item)

| # | Ask (path-class) | One-line action | Expected fnv1a64 / size | Gates | Verdict |
|---|---|---|---|---|---|
| A1 | `host/bringup/local_assets/Title_eng.prs` (preferred: raw PRS stream bytes verbatim; accepted alt `Title_eng.gvm`, byte-exact decompress-only, GVMH magic @0, ≤ 0x100000 — era budget law `TObjPlayer_8023E480.cpp:46`, title-supply §1) | `dtk vfs cp --no-decompress <pinned game.iso>:Title_eng.prs <dest>` (raw) OR PRS-decompress to `Title_eng.gvm` (no hand-patching; GVMH-magic check @0; no `.prs` hand-decompress) | NO golden; decompressed ≤ 0x100000 | **T4 full-look** — genuine-supply legs only: T4-synth-subset covers record-0xA silhouette ONLY (stop-9: no Title_eng bytes ⇒ synth legs ONLY, synthetic silhouette NEVER substitutes owner pixels; non-0xA texids unbound → fail loud). **Byte gate in docs/p3-landplan-1.md §1.1** (`v5 → T2 → T3 → [a3 gate] R-c → [bytes gate] T4 → T5`; "T4 after bytes; T5 after T4") — T4 full-look is gated on this byte drop. **T5-capture LEG 2** (the only legal genuine run tonight; T5 gated on T4 landing + Title_eng supply per docs/p3-t45-post-land-recheck-1.md 593bc64). **Owner-eyeball era-art acceptance** (supply-ask row 13; title-supply §3 receipt grammar) | **OPEN — OWNER-ACTION** (ABSENT, listing check this turn; 0/12 supply census unchanged) |

A1 detail: `title_eng.slices.json` sidecar is DERIVED BY US from the landed `.gvm` — never staged by owner (section D). Receipt grammar (title-supply §3): `Title_eng.prs  <dec-size>  fnv1a64 0x<16-hex>` + for the `.gvm` form one extra line `GVMH hdr.size=0x<hex> flags=0x<hex> count=<n>`. Disc paths never printed; asset bytes never committed. Synth never substitutes (synth-title §6: "T4 FULL title leg STILL STOP (real Title_eng.prs ask row 13 stands)").

**Synth fallback status** (docs/p3-t4-synth-presheet-2.md, landed 9e752df-era, cited here): SG-1 era-cite adjudication **CLEARED** machine-first @8369a016f (all T4 cites stable or MOVED-with-mapped twin, zero unmapped needles); **SEAT-READY: YES** at current pin `8369a016f`; named blockers (all queue preconditions, not paper gaps): (B1) v8/v9 batch landing incl. linked-probe GREEN — v8+v9 LANDED (f82e564, waiver 93f0e5fa); (B2) T2/T3 seats landed — UNLANDED at HEAD (g9_log cap still 256 @:28, hg3 truth 63/label 64, TTitleMenu 0, title surface 0s); (B3) brand-knob first-lander / T6a needle state at seat HEAD; (B4) k4 11-vs-12 pinned only by the landing receipt (OQ-1). `title-genuine` subject = exit-3 loud-UNAVAILABLE while supply census 0/12/13; synth legs only; `GX_TITLE_SYNTHETIC=1` REQUIRED + banner receipt `SYNTHETIC title supply — NOT era art`; `GX_TITLE_SLICES` intentionally UNSET; synth artifact never counts genuine in any gate receipt. The synthetic pair itself is LANDED and verified same-turn (below) — it is the record-0xA silhouette ONLY, never era art, and never substitutes for A1.

## A. TITLE CHAIN — do NOW

| # | Ask (path-class) | One-line action | Expected fnv1a64 / size | Blocks (rung) | Verdict |
|---|---|---|---|---|---|
| A1 | `host/bringup/local_assets/Title_eng.prs` / `Title_eng.gvm` | (see section 0) | NO golden; ≤ 0x100000 | T4 full-look (bytes gate, landplan §1.1); T5-capture LEG 2; owner-eyeball era-art acceptance | **OPEN** — ABSENT (listing, this turn); 0/12 census |
| A2 | `Title_eng` footage — **owner image, not a file** | capture ONE post-PRESS-START frame from your own PSO EP1 US play footage (t4-presheet H-5) | n/a (image) | T4/T5 ±0 pixel anchor + owner-eyeball era-art acceptance; A2 kit landed 8a3795d (A2-KIT-READY, frame PENDING; ±0 rows PENDING A1 supply) | **OPEN** — OWNER-ACTION (not a file) |
| A3 | Signboard / main-menu footage — **owner image, not a file** | capture ONE logo/title-phase signboard wall frame + any EP main-menu frame with title string | n/a (image) | a3-fix/rc-retype discriminator: signboard px (274,114) magenta-vs-near-black + menu stem (71,335) cream-vs-gray (p3-a3-impact-1 §3, discriminator still live at HEAD — a3-fix E1/E2 landed, R-c discriminator unsettled) | **OPEN** — OWNER-ACTION (not a file) |
| A4 | `host/bringup/local_assets/f256_hyouji.prs` (alt `.gvm`) | `dtk vfs cp --no-decompress <pinned game.iso>:f256_hyouji.prs <dest>` (raw) OR PRS-decompress to `.gvm` (≤ 0x200000 disc-route alloc law) | NO golden; size unknown | R-c swap-in: LIST-C slot-1 page × `f256_hyouji_b.gvp` (bank 0x41) + first-menu interior (LIST-D slot-11 × `b256_mainmenu`) | **OPEN** — ABSENT (listing, this turn) |
| A5 | `host/bringup/local_assets/f256_hyouji_b.gvp` | `dtk vfs cp --no-decompress <pinned game.iso>:f256_hyouji_b.gvp <dest>` (loose GVPL, raw bytes, lowercase era name) | NO golden; 0x210 (528 B) expected | R-c: chrome frame TLUT bank 0x41 (rc-slice §1a) | **OPEN** — ABSENT (listing, this turn) |
| A6 | `host/bringup/local_assets/b256_mainmenu.gvp` | `dtk vfs cp --no-decompress <pinned game.iso>:b256_mainmenu.gvp <dest>` (loose GVPL, raw bytes, lowercase era name) | NO golden; 0x210 (528 B) expected | R-c: first-menu interior slot-11 TLUT bank 0x44 (rc-slice §1a) | **OPEN** — ABSENT (listing, this turn) |

Notes A1–A6: `title_eng.slices.json` / `f256_hyouji.slices.json` sidecars are DERIVED BY US from the landed `.gvm` — never staged by owner (section D). R-c lands on stand-ins today (`sinbd.gvr` × `hyouji_a.gvp` real-era-wrong-bank pair + synthetic CI8 bank — both PRESENT, section E) — A4–A6 are authenticity-only, non-blocking for tonight's chain, but are the R-c re-pin set. `sinbd.gvr`/`hyouji_a.gvp` are ALREADY PRESENT and are the current chrome stand-ins.

## B. DECISION / R-d — non-pixel, non-title-chain

| # | Ask (path-class) | One-line action | Expected fnv1a64 / size | Blocks | Verdict |
|---|---|---|---|---|---|
| B1 | `host/bringup/local_assets/TextEnglish.pr2` | `dtk vfs cp --no-decompress <pinned game.iso>:TextEnglish.pr2 <dest>` (RAW encrypted bytes — do NOT decrypt; era XOR/PRS decode chain is not the host seat) | 45408 B; sha1 `90159606e25c4a486f84d189f854ea163b40756e` (data.json @pin, the ONLY checklist assets with real rows) | G4 row-6 decision (p2-f8-g4-spec-1: TWindowKeyBoardSoft BLOB-GATED); T9c guide/banner strings (blocks 0x13/0x15/0x28) — entry-ids only until pair + decode seat exist | **OPEN** — ABSENT (listing, this turn) |
| B2 | `host/bringup/local_assets/TextEnglish.pr3` | same raw encrypted regime | 109 B; sha1 `f26ede40afdd5fa2ee4a78be6c52db4797d78723` | same pair with B1 | **OPEN** — ABSENT (listing, this turn) |
| B3 | `host/bringup/local_assets/f256_hyouji_c.gvp` | `dtk vfs cp --no-decompress <pinned game.iso>:f256_hyouji_c.gvp <dest>` (loose GVPL, raw bytes, lowercase era name) | NO golden; 0x210 (528 B) expected | full R-d window tree: banks 0x42/0x45/0x46/0x47/1/0x4A/0x43 (TWindowBase.cpp:874-882,:906-914) — NOT on the title chain | **OPEN** — ABSENT (listing, this turn) |
| B4 | `host/bringup/local_assets/f256_actionpallet_a.gvp` | same | NO golden; 0x210 (528 B) expected | same | **OPEN** — ABSENT (listing, this turn) |
| B5 | `host/bringup/local_assets/f256_actionpallet_b.gvp` | same | NO golden; 0x210 (528 B) expected | same | **OPEN** — ABSENT (listing, this turn) |
| B6 | `host/bringup/local_assets/f256_actionpallet_c.gvp` | same | NO golden; 0x210 (528 B) expected | same | **OPEN** — ABSENT (listing, this turn) |
| B7 | `host/bringup/local_assets/r256_symparts.gvp` | same | NO golden; 0x210 (528 B) expected | same | **OPEN** — ABSENT (listing, this turn) |
| B8 | `host/bringup/local_assets/f256_duelcount.gvp` | same | NO golden; 0x210 (528 B) expected | same | **OPEN** — ABSENT (listing, this turn) |
| B9 | `host/bringup/local_assets/f256_carsol.gvp` | same | NO golden; 0x210 (528 B) expected | same | **OPEN** — ABSENT (listing, this turn) |

## C. MODE-SELECT (T9c) — post-chain, genuine pixels only

| # | Ask (path-class) | One-line action | Expected fnv1a64 / size | Blocks | Verdict |
|---|---|---|---|---|---|
| C1 | Mode-select footage — **owner image, not a file** | capture ONE mode-5 screen at rest (both buttons + banner + guide lines) + one mid-entry frame (ray sweep) | n/a (image) | T9c ±0 anchor + milestone-name settlement (mode-5 `TAdSelectGameModeGC` vs mode-4 `TAdStorySelectGC`); rides the same sitting | **OPEN** — OWNER-ACTION (not a file) |
| C2 | `host/bringup/local_assets/f256_player_tex_eng.prs` (N1) | `dtk vfs cp --no-decompress <pinned game.iso>:f256_player_tex_eng.prs <dest>` (raw `.prs` stream bytes verbatim) | NO golden; size unknown | T9c genuine pixels: M5 | **OPEN** — ABSENT (listing, this turn) |
| C3 | `host/bringup/local_assets/f256_selectgamen_a_eng.prs` (N2) | same | NO golden; size unknown | T9c genuine pixels: M6/M7 | **OPEN** — ABSENT (listing, this turn) |
| C4 | `host/bringup/local_assets/f256_ad_eng.prs` (N3) | same | NO golden; size unknown | T9c genuine pixels: M8 | **OPEN** — ABSENT (listing, this turn) |
| C5 | `host/bringup/local_assets/AdDrawLineTask.prs` (N4 — **RelocatedFile data blob, 0x4800, NOT GVM/GVRT — size+fnv only, never through the archive walker**) | same | NO golden; 0x4800 expected (data-class) | T9c genuine pixels: M10 (data-class) | **OPEN** — ABSENT (listing, this turn) |
| C6 | `host/bringup/local_assets/f512_midashi_eng.prs` (promo 1) | same | NO golden; size unknown | T9c genuine pixels: M4 | **OPEN** — ABSENT (listing, this turn) |
| C7 | `host/bringup/local_assets/f256_ad_pic_2.prs` (promo 2) | same | NO golden; size unknown | T9c genuine pixels: M1 | **OPEN** — ABSENT (listing, this turn) |
| C8 | `host/bringup/local_assets/f256_backtext.prs` (promo 3) | same | NO golden; size unknown | T9c genuine pixels: M2 | **OPEN** — ABSENT (listing, this turn) |
| C9 | `host/bringup/local_assets/f128_ray.prs` (promo 4) | same | NO golden; size unknown | T9c genuine pixels: M3 | **OPEN** — ABSENT (listing, this turn) |

Note: the 7 `epi_*_synth.gvm` + 7 `epi_*_synth.slices.json` + `epi_addrawlinetask_synth.prs` stand-ins are PRESENT and synth-legal for T9c synth silhouettes ONLY — never genuine pixels (section E). Synth never substitutes for owner art (synth-never-owner-art law).

## D. NO-ACTION — sidecars derived by US (never staged)

| Ask (path-class) | Why | Verdict |
|---|---|---|
| `title_eng.slices.json` (sidecar, ~3848 B-class) | derived from landed `Title_eng.gvm` per-slice (GX_FRAMES_SLICES grammar, p2-frames §1/F6.1) — NOT a disc asset | **NO-ACTION** — derived post-staging |
| `f256_hyouji.slices.json` (sidecar) | same — derived from landed `f256_hyouji.gvm` | **NO-ACTION** — derived post-staging |

## E. PASS — already in local_assets (filename-listing + fnv/dims, this turn)

| File | Expected (owning doc) | Same-turn verified | Consumed by |
|---|---|---|---|
| `S18all04.fon` | 650880 B, fnv `0x9FC7883109C94D02` (fontq-2 F0) | 650880B, 0x9fc7883109c94d02 ✓ | a3-fix/R-c/T2/T3/BK font leg |
| `b256_menutext01_e.GVP` | 48 B, fnv `0xBD4DD1C8E5D4569E` (supply-gap row 14) | 48B, 0xbd4dd1c8e5d4569e ✓ | a3-fix/R-c/T3/BK MUST-NOT pins |
| `sinbd.gvr` | 65552 B, fnv `0x580CC3F5451A3EDC` (rc-prep §3) | 65552B, 0x580cc3f5451a3edc ✓ | a3-fix/R-c/BK genuine legs; R-c chrome stand-in |
| `hyouji_a.gvp` | 528 B, fnv `0x7818A36ACF96C1EB` (rc-prep §3) | 528B, 0x7818a36acf96c1eb ✓ | a3-fix/R-c/BK genuine legs |
| `logo_e.gvm` | 492848 B, fnv `0x1C29B433471C69A8` (supply-gap row 16) | 492848B, 0x1c29b433471c69a8 ✓ (GVMH magic, flags 0x000F, count 24, GVRT fmt 0x0E CMPR 256x256) | frames-genuine (a3-fix/R-c/BK) |
| `logo_e.slices.json` | 3848 B, NO golden (runtime-reference sidecar) | 3848B, 0xc0818fc91d23976e ✓ (no golden) | frames-genuine |
| `title_synth.gvm` | 65606 B, fnv `0xFC1F1EB79CB71A66` (synth-title §1) | 65606B, 0xfc1f1eb79cb71a66 ✓ (GVMH flags 0x000F, count 1, GVRT fmt 0x09 CI8 256x256 — LANDED via c317ce5) | T2/T4/T5 synth (P11/Q5) |
| `title_synth.slices.json` | 607 B, fnv `0xEB23B61F7CBA5376` (synth-title §1) | 607B, 0xeb23b61f7cba5376 ✓ (LANDED via c317ce5) | T2/T4/T5 synth (reference only) |
| `TextureEnglish.gvm` | 108832 B, fnv `0x6A29CC5D67ED5493` (supply-gap row 11) | 108832B, 0x6a29cc5d67ed5493 ✓ (GVMH, count 5, GVRT fmt 0x0a08 CI4 256x256) | F7 language set (R-d completeness) |
| `f256_alphabet.gvp` | 48 B, fnv `0xFD64FE8173D72E60` | 48B, 0xfd64fe8173d72e60 ✓ | F7 bank 0x48 |
| `f256_symbolsetumei_eng.GVP` | 48 B, fnv `0x5849AF58ED09690C` (case drift; fnv match) | 48B, 0x5849af58ed09690c ✓ | F7 bank 0x49 |
| `f128_keyeng.GVP` | 48 B, fnv `0xBC9F63CC364D1D96` | 48B, 0xbc9f63cc364d1d96 ✓ | F7 bank 2 |
| `f064_wordmojitex_eng.GVP` | 48 B, fnv `0x7A502F0A7A9AA3A4` | 48B, 0x7a502f0a7a9aa3a4 ✓ | F7 bank 3 |
| `epi_f128_ray_synth.gvm` ×1 | per synth-epi §1, PRESENT | 657536B, 0x107850f0ac5aabf3 ✓ (synth-only) | T9c synth-only |
| `epi_f128_ray_synth.slices.json` ×1 | PRESENT | 6662B, 0xf77f686c50f939e6 ✓ | T9c synth-only |
| `epi_f256_ad_eng_synth.gvm` ×1 | per synth-epi §1, PRESENT | 65606B, 0x4836171765964e5b ✓ | T9c synth-only |
| `epi_f256_ad_eng_synth.slices.json` ×1 | PRESENT | 568B, 0xdc08024857e639be ✓ | T9c synth-only |
| `epi_f256_ad_pic_2_synth.gvm` ×1 | PRESENT | 328128B, 0x1efcc40d66d2e5d7 ✓ | T9c synth-only |
| `epi_f256_ad_pic_2_synth.slices.json` ×1 | PRESENT | 1636B, 0xa34a72ab2c31f482 ✓ | T9c synth-only |
| `epi_f256_backtext_synth.gvm` ×1 | PRESENT | 327966B, 0xd5fdc1e5828c2a06 ✓ | T9c synth-only |
| `epi_f256_backtext_synth.slices.json` ×1 | PRESENT | 1195B, 0xc2fc85d3eb046e81 ✓ | T9c synth-only |
| `epi_f256_player_tex_eng_synth.gvm` ×1 | PRESENT | 65606B, 0xb877663eadeb0f47 ✓ | T9c synth-only |
| `epi_f256_player_tex_eng_synth.slices.json` ×1 | PRESENT | 584B, 0xf244136661b3e02c ✓ | T9c synth-only |
| `epi_f256_selectgamen_a_eng_synth.gvm` ×1 | PRESENT | 131196B, 0x45c10a926d0d4103 ✓ | T9c synth-only |
| `epi_f256_selectgamen_a_eng_synth.slices.json` ×1 | PRESENT | 752B, 0x56383aedb66c032c ✓ | T9c synth-only |
| `epi_f512_midashi_eng_synth.gvm` ×1 | PRESENT | 524412B, 0x44716cfadd317c0b ✓ | T9c synth-only |
| `epi_f512_midashi_eng_synth.slices.json` ×1 | PRESENT | 739B, 0x15d9efaa50f35ca9 ✓ | T9c synth-only |
| `epi_addrawlinetask_synth.prs` ×1 | 363 B, fnv `0xBF714CAF3E3DABC3` (synth-epi §1) | 363B, 0xbf714caf3e3dabc3 ✓ (synth-only) | T9c synth-only (N4 synth) |

**PASS count: 13 core + 15 epi synth = 28 files** (listing + fnv verified this turn). The synthetic title pair (`title_synth.gvm` / `title_synth.slices.json`) is the one LANDED artifact in the set — landed via `c317ce5` (P3-SYNTH-TITLE-1) and verified byte-for-byte same-turn; it is the T2/T4/T5 synth silhouette only, never era art, never a substitute for A1.

## F. Counts (exact, this turn)

- **OWNER-ACTION ask rows: 24** — A1 Title_eng bytes (1) + footage A2/A3/C1 (3) + R-c trio A4–A6 (3) + TextEnglish pair B1–B2 (2) + R-d banks B3–B9 (7) + mode-select files C2–C9 (8). **All 24 OPEN.** No ask was made dead by landed work since consol-1 (`f3fcfe6`): no asset dropped, no footage captured; every asset row remains ABSENT on the live listing, every footage row remains un-captured (owner image), and no consol-1 ask was superseded — consol-1's own counts are unchanged. The one LANDED artifact since consol-1 is the synth pair (c317ce5, PRESENT, PASS) and the A2 kit (8a3795d) — neither substitutes for A1.
- **NO-ACTION rows: 2** — title_eng.slices.json, f256_hyouji.slices.json (derived by us).
- **PASS rows: 28** — 13 core + 15 epi synth (section E).
- **DEAD rows: 0.**
- **LANDED ask rows: 0** (of the 24 owner asks) — the synth fallback LANDED (c317ce5) but it is the synthetic silhouette, never the era bytes; the title-screen byte ask (A1) stands OPEN.
- **SEAT-SIDE / not-ask rows:** `S18all04.fon` F0 re-verify, `title_synth` pair (T2/T4/T5), F7 language set, logo_e pair, sinbd/hyouji_a pair — all PRESENT, no owner action.
- **Owner decisions (NOT supply asks):** AA smoothing option (keep/retire — accepted look = sharp, default-off); full 12-asset staging pass (optional — minimum-viable trio = A4–A6); waiver law (`93f0e5fa…`-only, any move needs Scott's explicit OK).

## G. Discipline / cites

ZERO-BUILD — no make/ninja/run.sh/preview.sh launches; stdlib python reads only; local_assets read-only (filename listing + fnv/dims only, never hashed for verdicts beyond section E, bytes never committed). Submodule `external/pso-decomp` detached @`8369a016f` (ls-tree same-turn, checkout untouched). Disc paths never printed; local_assets path-class names only. Own-path add exactly this one file; no -A, no amend, no push, no kanban, no builds, no writes outside this doc. Scott Lowry identity. Claims==stat: docs/p3-supply-ask-consol-2.md (1 file).

Sources read IN FULL (committed, `git show HEAD:<path>`, this turn): docs/p3-supply-ask-consol-1.md (f3fcfe6), docs/p3-title-supply-1.md (1f9856f), docs/p3-landplan-1.md §1.1 (bytes gate), docs/p3-t4-synth-presheet-2.md (SG-1/SEAT-READY/blockers).

---
**P3-ERRATA-STAMP-4 (2026-12-02) — supply-ask 6-M-to-3-M.** Line 5 claims "6 sibling-owned M files (gx_dl.c / gx_dl.h / gx_dl_metal.m / gx_menu_dl.h / gx_menu_driver.cpp / preview.sh — the live build seat's R-c payload)" — stale.
Corrected: live = 3 M trio only (host/gx/dl/gx_menu_dl.h / host/gx/dl/gx_menu_driver.cpp / host/gx/preview/preview.sh); engine files gx_dl.c / gx_dl.h / gx_dl_metal.m committed by `2082ffb` P3-RD-MULTIBIND-1; README/STATUS committed by `8b19ede`.
Re-check: `git status --porcelain | grep -c '^ M'` → 3; `git log -1 --grep '^P3-RD-MULTIBIND-1' HEAD` → `2082ffb`.

---
**P3-L2-STAMP-14 (2026-12-02) — row 14 collapse pointer (§7 AMEND-FOLD).** Stamp already fired pre-landing as P3-ERRATA-STAMP-4 `87ff5d5` (6-M-to-3-M) — collapse to one-line pointer, no re-append. Trio now COMMITTED (b21b669, 0 M); landing facts: 19/19 + run.sh rc=0; RB_CANARY_MAX 12 @:57; CHECK 9; spawn 13/12; A88C5A36 >=1 (2); driver 616L; preview.sh 342L. Re-check: `git status --porcelain -- host/ | grep -c '^ M'` -> 0.
