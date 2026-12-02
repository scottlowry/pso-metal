# P3-OWNER-PACK-1 — owner-action pack: one page for Scott (ZERO-BUILD, own-path, 2026-12-02)

Purpose: the one page the human owner reads before any title-chain seat moves. Audience: the era-witness/asset-supplier (Scott). Dense evidence, no process replay. ZERO-BUILD: no make/ninja/run.sh/preview/binary; committed reads only (`git show HEAD:` / `git ls-tree` / `git grep`); working tree never read as source except the read-only `host/bringup/local_assets/` listing (path-class names only, bytes never committed). Submodule `external/pso-decomp` gitlink `8369a016f5f2ca900945c77e2c43a31989e13975` held (ls-tree same-turn; checkout untouched). Dirty trio (`gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh` — R-c seat payload) NEVER touched/staged/read; untracked sibling docs (`p3-rc2-retype-1.md`, `p3-mergeday-precode-1.md`) never touched. Disc paths never printed. No -A/amend/push/kanban/builds. Scott Lowry identity. Claims==stat: docs/p3-owner-pack-1.md (1 file).

Headline: HEAD `d8d730f` (P3-OLDPOL-REAUDIT-1). Pin `8369a016f` HELD. Title chain parked at R-c' (engine landed `2082ffb`, stop-datum `0d27f31`: menu 17/19, 7 MISMATCH rows, sheet-dispute, R-c' NOT seated) — T2/T3/BK/T6a/T4-synth/T5 all WAKE-CHAIN-gated behind it. Your asks below are the ONLY owner-action items; everything else is internal.

## 1. A1 — Title_eng bytes (the one new staging item)

**Exact filenames wanted** (path-class only; gitignored drop dir): `host/bringup/local_assets/Title_eng.prs` — preferred: raw PRS stream bytes verbatim (raw token stream, NO container header/magic; PRS-decompress only to the `.gvm` alternative, never hand-decompress the `.prs`); accepted alt: `Title_eng.gvm` — byte-exact decompress-only, GVMH magic @offset 0, size ≤ 0x100000 (era budget law, `TObjPlayer_8023E480.cpp:46`; title-supply §1). **No golden exists**; decompressed form must be ≤ 0x100000, else flagged, not absorbed (title-supply §3; supply-ask-consol-2 §0).

**How to supply (you run it; no commit of bytes):** `dtk vfs cp --no-decompress <pinned game.iso>:Title_eng.prs <dest>` (raw) OR PRS-decompress to `Title_eng.gvm` (no hand-patching; GVMH-magic check @0). Never stage `title_eng.slices.json` — that sidecar is derived BY US from the landed `.gvm`, never owner-staged (supply-ask-consol-2 §D).

**Receipt (you run, paste into the card note; title-supply §3 grammar):**
```
wc -c host/bringup/local_assets/Title_eng.prs   # or .gvm
python3 -c "h=0xCBF29CE484222325;[exec('h^=b;h=(h*0x100000001B3)%(2**64)') for b in open('host/bringup/local_assets/Title_eng.prs','rb').read()];print(hex(h))"
```
Expected line: `Title_eng.prs  <dec-size>  fnv1a64 0x<16-hex>`; for the `.gvm` form one extra line `GVMH hdr.size=0x<hex> flags=0x<hex> count=<n>` (supply-ask-consol-2 §0).

**What unblocks:** T4 full-look (bytes gate in landplan §1.1 — `v5 → T2 → T3 → [a3 gate] R-c → [bytes gate] T4 → T5`); T5-capture LEG 2 (the only legal genuine run tonight — T5 gated on T4 + Title_eng supply, per p3-t45-post-land-recheck-1.md `593bc64`); owner-eyeball era-art acceptance (supply-ask-consol-2 row 13). Synth pair (`title_synth.gvm`, `c317ce5`) is LANDED and is record-0xA silhouette ONLY — never era art, never a substitute for A1 (synth-title §6; 69857c5 §2b).

## 2. A2 / A3 — footage asks (owner images, NOT files; never staged, never committed)

- **A2 — title scene: ONE post-PRESS-START frame** from your own PSO EP1-US play footage. Scene: title present, state 0 — PRESS START quad (record 0xA) only, 640×480 4:3, no crops/re-encode (p3-a2-titlecheck-1.md §1/§4; kit landed `8a3795d`, A2-KIT-READY, frame PENDING). The frame settles the ±0 era anchor that pixels-from-our-decode cannot: the ±0 cell rows are EXPECTATION-ONLY until A1 lands, and no self-decoder can anchor itself — the anchor is the owner's external capture, not the pipeline's own readback (eyeball-pack/a2-titlecheck law; seq9/seq8 lossy-derivative trap; bb-anchor-1 precedent). Post-A1 the same checker gains ±0 era-pixel rows; today it prints EXPECTATION-ONLY only.
- **A3 — signboard wall + EP main-menu: ONE logo/title-phase signboard wall frame + any EP main-menu frame with the title string** (p3-a3-impact-1 §3; supply-ask-consol-2 row A3). Scene: signboard wall (256² plate at (192,112)) + main menu title string. The frame settles the RGB5A3 polarity/discriminator that pixels-from-our-decode cannot: signboard px (274,114) magenta-vs-near-black + menu stem (71,335) cream-vs-gray (and AA px (95,332) red-vs-black; chrome glyph palette cyan-ramp-vs-translucent-white) — the landed polarity is owner-convicted (`docs/p3-rgb5a3-witness-1.md`), but the R-c discriminator is still UNSETTLED at HEAD (a3-fix E1 `3f453c7` + E2 `aad13b8` landed; R-c' not seated). Footage is the external witness, not a re-read of our decode.

## 3. Approvals pending your word

- **Fork-branch delete list: NONE pending.** `43b4e86` (P3-FORK-HYGIENE-1): 7 fork-side PRs all CLOSED (never merged), head branches already deleted from the fork (only `refs/pull/N/head` remain), all DIVERGED vs origin/master — step-6 gate NOT met; pending-approval delete list EMPTY. Do NOT prune `master` or any of the 7 closed heads.
- **Upstream commits/PRs: ZERO in flight awaiting your word.** #432 (`-sym` static initializers, Elias843, head `600df0d1`, 23 commits, 73 files, +2,107/−2,433, MERGEABLE, CI match-gate PASS) and #433 (middleware re-org, Elias843, head `7821aaa2`, 39 commits, 1,129 files, retitled, MERGEABLE, CI PASS) are both OPEN and both HELD — no PR is awaiting your merge/review. Pin `8369a016f` stays **HELD**: #432 is **ANCHOR-THREAT** (`9f662b1`): anchor homes `TObject.cpp` + `render_util.cpp` restructured, 26/26 anchor-surface files touched, `-sym` on rebuilds all 53 linked-input units, 12/12 consumed `symbols.txt` rows clean; anchor slices l7/l8/tobj + l7 ru stale at the new head. Bump is gated on v7/v8 seat batch green at the pin + #432/#433 land-or-die + full run.sh at the post-merge tip (band-delta-2 HOLD; repin-status-1 HOLD; `4826366` prescreen).

## 4. What is NOT blocked on you right now

- **Retype card (R-c' rc2 retype sheet)** — internal (`p3-rc2-retype-1.md`, untracked sibling doc; R-c' blocked on it, NOT seat-dispatchable).
- **Errata stamps** — 7 stamps QUEUED for the integrator (`f261291` §3): README stop-datum, STATUS §9/§10 trigger-landed, t3-arm 5M→3M, supply-ask 6M→3M, ledger 13/13→14/14 + scope-conflation, ownership flag, t4synth §4 P1–P4 gate. NOT fired; you need not act.
- **T2 / T3 / BK / T6a chain** — internal WAKE-CHAIN-gated (R-c unlanded; card §4 row 1): T2 unlanded (`tts`==0, `title_scene_instance`==0), T3 unlanded (hg3 64/63, g9_log cap 256), BK unlanded (`GX_LOGO_BRAND`==0), T6a unlanded (`title:`==0) — all per `0e6de6f` census §1/§2. T4-synth paper pre-check is paper-only (SG-1 CLEARED @`8369a016f`; dispatch gate unmet).
- **A4–A6 trio assets + B1–B9 + C2–C9** — authenticity-only/non-blocking (A4–A6: f256_hyouji.prs, f256_hyouji_b.gvp, b256_mainmenu.gvp — the R-c re-pin set; B1–B9 TextEnglish + R-d banks; C2–C9 mode-select — all OPEN/ABSENT, none on the title chain tonight). Sidecars `title_eng.slices.json`/`f256_hyouji.slices.json` are derived by us — do NOT stage.

## 5. Bottom line

You owe: ONE `Title_eng.prs`/`.gvm` byte drop + ONE A2 post-PRESS-START frame + ONE A3 signboard/menu frame. Everything else is internal. Until A1 lands, T4-full stays gated, T5 LEG 2 stays out, and owner-eyeball stays EXPECTATION-ONLY. Synth is the only legal title-side render tonight (record-0xA silhouette; `GX_TITLE_SYNTHETIC=1` + banner receipt; `GX_TITLE_SLICES` UNSET).

*Claims==stat: docs/p3-owner-pack-1.md (1 file). Discipline: zero builds, no launches, no disc reads, no kanban; explicit-pathspec add; no -A/amend/push; disc paths never printed; local_assets path-class only; sibling docs cited read-only, never staged/touched; submodule gitlink `8369a016f` held; identity Scott Lowry <Scott@ScottLowry.net>.*
