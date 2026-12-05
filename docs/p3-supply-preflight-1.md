# P3-SUPPLY-PREFLIGHT-1 — title-chain supply preflight (ZERO-BUILD, own-path)

Authored at pso-metal HEAD `2e7eae8` (`git rev-parse` same-turn; `git ls-tree HEAD external/pso-decomp` = `8369a016f5f2ca900945c77e2c43a31989e13975`, submodule READ-ONLY detached, never checked out). Companion doc, not a rung: pre-flights the ENTIRE remaining title chain (a3-fix seat in flight → R-c → T2 → T3 → BK → T6a → T4-synth → T5-capture) for supply dependencies so no seat dies late on a missing asset. The a3-fix seat already learned the hard way that menu-meter and genuine suite legs run ONLY through `host/gx/preview/preview.sh` subjects because they export the local_assets env (gitignored `host/bringup/local_assets/`; subjects fail CLOSED when a supply is absent — by design). This doc inventories every named supply, checks PRESENT/ABSENT by filename listing + re-hash only (no disc paths, no home paths, bytes never committed), and assigns PASS / FAIL-CLOSED-RISK / SEAT-UNBLOCKED verdicts per chain rung.

Reads (committed `git show HEAD:<path>` at this tip unless noted): `host/gx/preview/preview.sh` (working-tree read — one shell script, port code not era source), `docs/p3-t2-seat-brief-1.md` (49c7d30), `docs/p3-rc-seat-brief-1.md` + `docs/p3-rc-prep-1.md` (935b38a), `docs/p3-bk-seat-brief-1.md` (6e2c02d), `docs/p3-t4-seat-brief-1.md` (765c2b6), `docs/p3-t5-seat-brief-1.md` (73a430e), `docs/p2-fontq-1.md`, `docs/p2-fontq-2.md` (F0/F7 supply gates), `docs/p3-t9-census-1.md` (t9 census supply rows, via `git ls-tree HEAD docs | grep t9`), plus supporting goldens from `docs/p3-supply-gap-1.md`, `docs/p3-supply-ask-1.md`, `docs/p3-synth-title-1.md`, `docs/p3-synth-epi-1.md`, `docs/p3-t45-intake-1.md`. FNV1a64 repo prime `0x100000001B3` / offset `0xCBF29CE484222325` (NOT std FNV-1a). All shas cited via `git merge-base --is-ancestor <sha> HEAD` == YES same-turn (49c7d30, 935b38a, 6e2c02d, 765c2b6, 73a430e, 718b545, 9e752df, 461ac48, 9e25636). No -A, no amend, no push, no kanban, no builds, no launches; submodule untouched; Scott Lowry identity; disc paths never printed (local_assets path-class only).

## 0. Preview.sh supply grammar (the fail-closed law)

`host/gx/preview/preview.sh` exports env per subject and exits 3 (not 4) when the local_assets supply is absent — by design (genuine disc art is gitignored and machine-local):

| subject | env exports | fail-closed supply gate (exit 3) |
|---|---|---|
| `window` | `PSO_FAKE_DISC` only | none (fixture) |
| `dl` | `GX_DL_DEBUG` | none |
| `menu` | `GX_MENU_FON` = `S18all04.fon`, `GX_MENU_GVP` = `b256_menutext01_e.GVP` | both files absent → exit 3 |
| `logo` | fixture regime | none |
| `logo-genuine` | `GX_LOGO_GVR` = `sinbd.gvr`, `GX_LOGO_GVP` = `hyouji_a.gvp` | `sinbd.gvr` absent → exit 3; `hyouji_a.gvp` absent → WARN (fixture CLUT rides, hash readback differs) |
| `frames-genuine` | logo-genuine set + `GX_FRAMES_GVM` = `logo_e.gvm`, `GX_FRAMES_SLICES` = `logo_e.slices.json` | either absent → exit 3 |

`menu` post-R-c (hunk :185-193) extends the same block with `GX_MENU_GVR`/`GX_MENU_CLUT` (chrome page + bank). T2/T4/T5 are NOT preview.sh subjects yet (T4 adds `title-synth|title-genuine` to the live alternation — T6a/T4 own that line); their supply law is the T2 P11 / T4 P11 / T5 Q5 gate: `ls host/bringup/local_assets | grep -c title_synth` == 2 with fnv `0xFC1F1EB79CB71A66` (65606 B), never fabricate.

## 1. Supply inventory — PRESENT re-hash (all same-turn, repo fnv prime)

| # | file (local_assets, path-class) | expected size | expected fnv1a64 | re-hash size | re-hash fnv | verdict | consumed by |
|---|---|---|---|---|---|---|---|
| 1 | `S18all04.fon` | 650880 B (0x9ee80) | `0x9FC7883109C94D02` (fontq-2 F0 re-verify) | 650880 B | `0x9FC7883109C94D02` | **PRESENT — PASS** | a3-fix menu subject; R-c menu subject + chrome block; T3/T2/BK pins (font `0xBD4DD1C8…` is the GVP sidecar below) |
| 2 | `b256_menutext01_e.GVP` | 48 B (0x30) | `0xBD4DD1C8E5D4569E` (supply-gap row 14) | 48 B | `0xBD4DD1C8E5D4569E` | **PRESENT — PASS** (name-case drift: staged `.GVP`, era lowercase `.gvp` — noted, fnv matches) | a3-fix/R-c menu subject; R-c/T3/BK MUST-NOT pins |
| 3 | `sinbd.gvr` | 65552 B (0x10010) | `0x580CC3F5451A3EDC` (rc-prep §3 / supply-gap row 10) | 65552 B | `0x580CC3F5451A3EDC` | **PRESENT — PASS** | a3-fix logo-genuine; R-c chrome stand-in (GX_MENU_GVR); BK genuine legs; T2/T3/BK pins |
| 4 | `hyouji_a.gvp` | 528 B (0x210) | `0x7818A36ACF96C1EB` (rc-prep §3 / supply-gap row 4) | 528 B | `0x7818A36ACF96C1EB` | **PRESENT — PASS** | a3-fix/R-c/BK genuine legs; T2/T3/BK pins |
| 5 | `logo_e.gvm` | 492848 B (0x78530) | `0x1C29B433471C69A8` (supply-gap row 16) | 492848 B | `0x1C29B433471C69A8` | **PRESENT — PASS** | frames-genuine (a3-fix/R-c/BK); logo_e PRS golden 0x542c/`38F68B92898B8F60` — staged decompressed form, fnv match |
| 6 | `logo_e.slices.json` | 3848 B (0xf08) | NO golden (lane-FRMB runtime-reference sidecar; re-derivable from gvm) | 3848 B | `0xC0818FC91D23976E` | **PRESENT — PASS** (no golden by law; re-hashed for the record) | frames-genuine (a3-fix/R-c/BK) |
| 7 | `title_synth.gvm` | 65606 B (0x10046) | `0xFC1F1EB79CB71A66` (synth-title §1) | 65606 B | `0xFC1F1EB79CB71A66` | **PRESENT — PASS** | T2 E2 (P11); T4 P11; T5 Q5 |
| 8 | `title_synth.slices.json` | 607 B (0x25f) | `0xEB23B61F7CBA5376` (synth-title §1/§6; slice rec 0 fnv `0x6BF718ECA9BD93F4`, 1/1 MATCH) | 607 B | `0xEB23B61F7CBA5376` | **PRESENT — PASS** | T2/T4/T5 sidecar (intentionally UNSET as GX_TITLE_SLICES for synth — reference only) |
| 9 | `TextureEnglish.gvm` | 108832 B (0x1a920) | `0x6A29CC5D67ED5493` (supply-gap row 11) | 108832 B | `0x6A29CC5D67ED5493` | **PRESENT — PASS** (GVMH flags 0x000F count 5, 5×GVRT fmt 0xa08 — era-verified F7 shape) | F7 language set / R-d completeness (not a title rung) |
| 10 | `f256_alphabet.gvp` | 48 B (0x30) | `0xFD64FE8173D72E60` (supply-gap row 15) | 48 B | `0xFD64FE8173D72E60` | **PRESENT — PASS** | F7 (bank 0x48) |
| 11 | `f256_symbolsetumei_eng.GVP` | 48 B | `0x5849AF58ED09690C` (row 15) | 48 B | `0x5849AF58ED09690C` | **PRESENT — PASS** (case drift on 3/4; fnv matches) | F7 (bank 0x49) |
| 12 | `f128_keyeng.GVP` | 48 B | `0xBC9F63CC364D1D96` (row 15) | 48 B | `0xBC9F63CC364D1D96` | **PRESENT — PASS** | F7 (bank 2) |
| 13 | `f064_wordmojitex_eng.GVP` | 48 B | `0x7A502F0A7A9AA3A4` (row 15) | 48 B | `0x7A502F0A7A9AA3A4` | **PRESENT — PASS** | F7 (bank 3) |
| 14 | `epi_f256_ad_pic_2_synth.gvm` | 328128 B (0x501c0) | `0x1EFCC40D66D2E5D7` (synth-epi §1) | 328128 B | `0x1EFCC40D66D2E5D7` | **PRESENT — PASS** (SYNTH — T9c synth legs only, never genuine) | T9c synth-only (beyond chain) |
| 15 | `epi_f256_backtext_synth.gvm` | 327966 B (0x5011e) | `0xD5FDC1E5828C2A06` | 327966 B | `0xD5FDC1E5828C2A06` | **PRESENT — PASS** (SYNTH) | T9c synth-only |
| 16 | `epi_f128_ray_synth.gvm` | 657536 B (0xa0880) | `0x107850F0AC5AABF3` | 657536 B | `0x107850F0AC5AABF3` | **PRESENT — PASS** (SYNTH) | T9c synth-only |
| 17 | `epi_f512_midashi_eng_synth.gvm` | 524412 B (0x8007c) | `0x44716CFADD317C0B` | 524412 B | `0x44716CFADD317C0B` | **PRESENT — PASS** (SYNTH) | T9c synth-only |
| 18 | `epi_f256_player_tex_eng_synth.gvm` | 65606 B (0x10046) | `0xB877663EADEB0F47` | 65606 B | `0xB877663EADEB0F47` | **PRESENT — PASS** (SYNTH) | T9c synth-only (N1) |
| 19 | `epi_f256_selectgamen_a_eng_synth.gvm` | 131196 B (0x2007c) | `0x45C10A926D0D4103` | 131196 B | `0x45C10A926D0D4103` | **PRESENT — PASS** (SYNTH) | T9c synth-only (N2) |
| 20 | `epi_f256_ad_eng_synth.gvm` | 65606 B (0x10046) | `0x4836171765964E5B` | 65606 B | `0x4836171765964E5B` | **PRESENT — PASS** (SYNTH) | T9c synth-only (N3) |
| 21 | `epi_addrawlinetask_synth.prs` | 363 B (0x16b) | `0xBF714CAF3E3DABC3` | 363 B | `0xBF714CAF3E3DABC3` | **PRESENT — PASS** (SYNTH; no container magic, size+fnv only) | T9c synth-only (N4) |
| 22 | `epi_*.slices.json` × 7 (one per synth gvm) | — | — | — | — | **PRESENT** (sidecars generated from the gvm; expected fnvs never compiled into host code, synth-epi regime) | T9c synth-only |

`logo_e.slices.json` fnv `0xC0818FC91D23976E` and the 7 epi sidecars have NO landed goldens — runtime-reference sidecars by law; re-hashed for the record only.

## 2. Supply inventory — ABSENT (by listing + doc evidence; never printed, path-class only)

| # | file (era name) | expected size | expected fnv1a64 / sha1 | consumed by | gate class |
|---|---|---|---|---|---|
| A | `Title_eng.prs` / `Title_eng.gvm` (+ `title_eng.slices.json`) | unknown (≤ 0x100000 for GVM form) | NO golden staged (supply-ask §2: owner stages raw bytes; sidecar DERIVED by us — never owner) | T4-synth title-genuine legs (P12/stop-9); T5 LEG 2 (expected exit-3) | **FAIL-CLOSED-RISK — tonight's only legal behavior is exit-3** |
| B | `TextEnglish.pr2` + `TextEnglish.pr3` | 45408 B + 109 B (data.json @pin; the ONLY checklist assets with real rows) | sha1 `90159606…` / `f26ede40…` (data.json rows) | G4 row-6 decision; T9c guide/banner strings (blocks 0x13/0x15/0x28); T2/T4/T5 strings — NO pixel leg | **ABSENT — SEAT-UNBLOCKED for this chain's pixel legs; gates T9c guide strings** |
| C | `f256_hyouji.prs` (+ `f256_hyouji.slices.json`) | unknown | NO golden (rc-prep §3: stand-in pair in use) | R-c swap-in (LIST-C slot-1 page); first-menu authenticity | **ABSENT — SEAT-UNBLOCKED** (R-c lands on stand-ins; re-pin belongs to R-c's gate, not this seat) |
| D | `f256_hyouji_b.gvp` | unknown (0x210-class) | golden `0x7818A36A…` is `f256_hyouji_a.gvp` (row 4), NOT b | R-c swap-in (frame TLUT bank 0x41) | **ABSENT — SEAT-UNBLOCKED** (same as C) |
| E | `b256_mainmenu.gvp` | unknown | NO golden | R-c LIST-D interior slot-11 TLUT (bank 0x44) | **ABSENT — SEAT-UNBLOCKED** (same) |
| F | `f256_hyouji_c.gvp`, `f256_actionpallet_a/b/c.gvp`, `r256_symparts.gvp`, `f256_duelcount.gvp`, `f256_carsol.gvp` | unknown | NO goldens (supply-gap rows 5-9) | full R-d window tree (banks 0x42/0x45/0x46/0x47/1/0x4A/0x43) | **ABSENT — SEAT-UNBLOCKED** (R-d tree not on this chain) |
| G | `f256_player_tex_eng.prs` (N1), `f256_selectgamen_a_eng.prs` (N2), `f256_ad_eng.prs` (N3), `AdDrawLineTask.prs` (N4), `f512_midashi_eng.prs` (promo 1), `f256_ad_pic_2.prs` (promo 2), `f256_backtext.prs` (promo 3), `f128_ray.prs` (promo 4) | unknown | NO goldens | T9c genuine pixels (M1-M10); N4 = data-class RelocatedFile blob | **ABSENT — SEAT-UNBLOCKED for this chain** (epi_*_synth.gvm stand-ins present, synth-legal only — never genuine pixels) |

**Title chain verdict:** every supply on the a3-fix → R-c → T2 → T3 → BK → T6a → T4-synth → T5-capture path is PRESENT and hash-verified, EXCEPT the two expected absences: `Title_eng.*` (title-genuine — expected exit-3 tonight, the seat's ONLY legal genuine run) and the R-c swap-in set + R-d tree (authenticity only — stand-ins in use). Nothing on the chain is blocked by an absent asset.

## 3. Per-rung consumption map

| rung | seat | supply consumed | expected fnv | state @ HEAD |
|---|---|---|---|---|
| a3-fix (SEAT 2, IN FLIGHT) | a3-fix | menu subject: `S18all04.fon` + `b256_menutext01_e.GVP`; genuine logo legs: `sinbd.gvr` + `hyouji_a.gvp`; frames legs: `logo_e.gvm` + `logo_e.slices.json` | font `0xBD4DD1C8…` / sinbd `0x580CC3F5…` / hyouji_a `0x7818A36A…` / logo_e `0x1C29B433471C69A8` | **PASS — all present** |
| R-c (SEAT 3) | R-c | menu subject (same font pair); chrome block (R-c hunk :185-193): `sinbd.gvr` (GX_MENU_GVR) + `hyouji_a.gvp` (GX_MENU_CLUT); R-c swap-in set ABSENT — lands on stand-ins | same | **PASS — stand-ins in use; swap-in absent (authenticity, non-blocking)** |
| T2 (SEAT 4) | T2 | `title_synth.gvm` + `title_synth.slices.json` (P11; E2 synth receipts; fnv two-source vs sidecar golden `0xFC1F1EB79CB71A66`) | `0xFC1F1EB79CB71A66` / `0xEB23B61F7CBA5376` | **PASS — both present** |
| T3 (SEAT 5) | T3 | no new supply (MUST-NOT pins: sinbd/hyouji_a/font goldens; hg3 Δ0) | — | **PASS — no supply owed** |
| BK / brand-knob (SEAT 6) | BK | genuine logo legs: `sinbd.gvr` + `hyouji_a.gvp`; frames: `logo_e.gvm` + `logo_e.slices.json` | same | **PASS — all present** |
| T6a (SEAT 7) | T6a | none (link/plumbing only — INPUT_OBJS trio, A6 wrapper) | — | **PASS — no supply owed** |
| T4-synth (SEAT 8) | T4 | `title_synth.gvm` + `title_synth.slices.json` (P11; SG-3 wire-stream golden); `Title_eng.*` ABSENT → title-genuine = exit-3 (stop-9; synth never substitutes) | `0xFC1F1EB79CB71A66` | **PASS — synth pair present; genuine = exit-3** |
| T5-capture (SEAT 9) | T5 | same pair (Q5 pre-launch gate, fnv `0xFC1F1EB79CB71A66`); LEG 2 title-genuine = expected exit-3 | same | **PASS — synth pair present; genuine = exit-3** |

## 4. SCOTT-ASK list — ABSENT supplies that gate title frames

Everything below is ABSENT in local_assets and gates a title-frame leg. Nothing here is on the a3-fix → T5 chain's pixel path; the chain itself is clean.

1. **`Title_eng.prs` + `title_eng.slices.json`** (or decompressed `Title_eng.gvm` + sidecar, ≤ 0x100000) — gates T4/T5 title-genuine legs (T4 P12/stop-9; T5 LEG 2 = the only legal genuine run tonight, currently exit-3). Expected behavior tonight: exit-3 loud-UNAVAILABLE; synth NEVER substitutes its pixels. Owner stages raw bytes (or the decompressed GVM per supply-ask §2); sidecar is derived by us after staging.
2. **Title footage / ±0 pixel anchor** (owner image) — title frame + PRESS-START look (supply-ask §1b row 1; p3-t4-presheet-1 H-5) — blocks era-pixel acceptance for T4/T5; not a file.
3. **`TextEnglish.pr2` + `TextEnglish.pr3`** — 45408 B + 109 B (data.json sha1s `90159606…` / `f26ede40…`) — gates guide/banner strings (blocks 0x13/0x15/0x28) and the G4 row-6 decision; no pixel leg. T9c's 5 `draw_menu_text` legs count entry-ids only until the pair + decode seat exist.
4. **N1–N4 + 4 promo genuine bytes** — `f256_player_tex_eng.prs`, `f256_selectgamen_a_eng.prs`, `f256_ad_eng.prs`, `AdDrawLineTask.prs` (N1–N4) + `f512_midashi_eng.prs`, `f256_ad_pic_2.prs`, `f256_backtext.prs`, `f128_ray.prs` (promos) — gate T9c genuine pixels (M1–M10). Synth stand-ins present and hash-verified (7 epi gvm + 7 sidecars + 1 prs, 15/15) but synth-legal for T9c synth silhouettes ONLY — never genuine pixels.
5. **R-c swap-in set** — `f256_hyouji.prs` + `f256_hyouji_b.gvp` + `b256_mainmenu.gvp` — gates chrome authenticity (LIST-C slot-1 page × bank 0x41; LIST-D interior slot-11 × bank 0x44). Stand-ins in use today; re-pin belongs to R-c's gate, not tonight's chain.
6. **Full R-d window-tree rows** — `f256_hyouji_c.gvp`, `f256_actionpallet_a/b/c.gvp`, `r256_symparts.gvp`, `f256_duelcount.gvp`, `f256_carsol.gvp` — gate the full R-d tree (banks 0x42/0x45/0x46/0x47/1/0x4A/0x43); NOT on this chain.

## 5. Method / discipline

ZERO-BUILD — no make/ninja/run.sh/preview.sh launches; stdlib python hashing only (`host/bringup/local_assets` read-only, filename listing + re-hash). No disc reads; disc paths never printed; local_assets = path-class names only. Submodule READ-ONLY detached @`8369a016f` — never checked out; committed reads `git show HEAD:<path>` only (working tree read of `host/gx/preview/preview.sh` allowed — one shell script, port code not era source). All shas verified `git merge-base --is-ancestor <sha> HEAD` == YES same-turn. No -A, no amend, no push, no kanban, no builds, no writes outside this doc. Scott Lowry identity. `Claims==stat: docs/p3-supply-preflight-1.md` (1 file).
**STAMP-FLIP6-SUBJ-1 (2026-12-05, post-T4-landing, wave 2026-12-05-A): docs/p3-supply-preflight-1.md:20 needle "T4 adds `title-synth|title-genuine` to the live alternation — T6a/T4 own that line" SUPERSEDED — alternation now 8 subjects `window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine`; case-line per-line count==1; new-needle count==3 across file; landing `b63f51a` P3-T4SYNTH-SEAT-1. Re-check: git show HEAD:host/gx/preview/preview.sh | grep -cF 'window|dl|menu|logo|logo-genuine|frames-genuine|title-synth|title-genuine' → 3.**
