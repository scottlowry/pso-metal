# P3-E1-POLARITY-ERRATA-1 — post-E1 polarity-law errata sweep (zero-build, 2026-12-01)

**Scope:** every doc at HEAD that states the OLD polarity as LIVE law is now a trap for future
seats. This sweep classifies the `rgb5a3`-mentioning docs at HEAD (`git grep -l -i -E
'rgb5a3' HEAD -- docs/`) and emits the STAMP-WORK list for a follow-up stamp lane. It stamps
NOTHING and edits NO other file (one doc, own-path add).

**Steer note (post-cap, 2026-12-01):** the R-c seat is dispatching now; the trio-exoneration
question in §3 feeds the pair-render lane (`docs/p3-pair-render-1.md`, 4360bb16). The trio
verdict is marked **OPEN-CITED-BY** there (reasoned from landed code paths; the pair-render
lane owns final confirmation) — this doc does NOT grind it further.

**Provenance:** write-step HEAD `3ca51a3` re-resolved same-turn at write; commit-step HEAD
`6dc785e` re-resolved same-turn at commit (two sibling docs landed mid-sweep:
`p3-rc-hunkretype-1.md` 4a4efc3 + `p3-pair-render-1.md` f3fef5e — both HISTORY-LABELED/current,
named in §2 addendum). Submodule `external/pso-decomp` gitlink `8369a016f`
(`git ls-tree HEAD` same-turn) — read-only, never checked out, never staged. Committed reads
only (`git show HEAD:`); the one unstaged `host/gx/dl/gx_logo_driver.cpp` from the task brief is
NOT present at write (E2 landed as `aad13b8`; `git status --porcelain -- host/gx/dl/` is empty;
tree carries only untracked `build/`, `scratch/`, sibling untracked docs — not read, not staged).
Zero builds/launches; stdlib python only; no new decoders; disc paths never printed;
local_assets path-class only; Scott Lowry identity.

## 0. Live law at HEAD (E1 `3f453c7` + E2 `aad13b8` both landed)

| fact | value at HEAD (`3ca51a3`) |
|---|---|
| `gxh_rgb5a3_rgba8` (clut.h:73-89) | **V-BITREP** — bit15=1 → RGB555 opaque `(v<<3)\|(v>>2)`; bit15=0 → RGBA444 `(v<<4)\|v`, α=`(a<<5)\|(a<<2)\|(a>>1)`. Byte-identical to a3-fix §1b typed block (e1-witness hunk 3). |
| `gxh_rgb5a3_rgba8_oldpol` (clut.h:59-72) | pre-E1 landed body, **byte-identical to `684405a:51-64`** (verified by diff this turn). Pinned for the planted le5a3 canary (clut.h:272-273). |
| `gxh_rgb565_rgba8` (clut.h:99-115) | untouched; CMPR truth path calls it only (clut.h:216-217) — **zero `gxh_rgb5a3_rgba8` callsites in the CMPR truth path** (grep-enumerated: le5a3 canary = oldpol, not truth). |
| `gxh_cmpr_block_rgba8_le5a3_canary` (clut.h:267-297) | endpoint calls → `gxh_rgb5a3_rgba8_oldpol` (clut.h:272-273). |
| `gxh_cmpr_block_rgba8_swapfield_canary` (clut.h:300-332) | `gxh_rgb565_rgba8` (clut.h:305-306) — untouched. |
| fmt==2 callsite | clut.h:139 (`gxh_rgb5a3_rgba8(v, rgba)`); ti8x4 def clut.h:157; clut.h total 367 L (344 → +23 E1, +0 E2). |
| menu driver | `RB_CANARY_MAX 8` (:57); 6 PACK lines retyped (:215/:221/:222/:233→`0xBBBBBBFF`, :234→`0x00000000`, :235→`0x000000B6`); case 8 = CA-A3-2 (oldpol tooth, no CHECK inside); `spawn_canary(8, 9, "CA-A3-2 REJECTED")` :415; CHECK :454 wording "8 T cells (3 gray stems + 5 white)". Menu wc 453→471 (+18). |
| driver | 1780 → 1787 L (+7 E2 comment insert :919); naive `CHECK(` 42 (E1/E2 unchanged); TI 0.2625 / CANARY 0.6851 (E2 receipt, deviation 0.000); 0.4964 1 hit post-E2. |
| menu run.sh meter | **13/13** pre-R-c (not runnable zero-build — §0 law proxy = file-grep 8 + canary row, per canary-ladder §2 / ERRATA-6). Post-E2: menu preview 14/14 (E2 receipt). |

**Meter grammar (canary-ladder-1 §2, reaffirmed):** file-grep count ≠ run.sh meter. Naive grep
includes the `#define CHECK(` decl line ⇒ label = call-site + 1. Never substitute file-grep for the
meter; never let a file-grep count move without a meter consequence.

## 1. Scope + method

- Population: 47 docs at HEAD (`git grep -l -i -E 'rgb5a3' HEAD -- docs/`).
- Method: full-file read of the witness/a3-fix/rc-retype/canary-ladder/chrome-colors/rb-text/
  bytework/census/l7p4-refix/seat-datum/rc-slice/rc-intake/a3fix-*/anchor-audit/landplan/
  era-color/seat-datum/l7p4-refix docs; grep-with-context reads of the remainder; clut.h + menu
  driver bodies re-read via `git show HEAD:` (and `git show 3f453c7:` for the E1 snapshot).
- No host file edited; no builds; no new decoders; python stdlib verbatim port of the landed C
  branches (this turn) to re-derive the witness rows — port reproduces witness §4 exactly
  (`0x7BBB` oldpol (246,238,222,255) / vbitrep (187,187,187,255); `0x5000` (164,0,0,255) /
  (0,0,0,182); `0x8000` (0,0,0,0) / (0,0,0,255); `0x0078` (0,24,197,255) / (0,119,136,0);
  `0x6011` (197,0,139,255) / (0,17,17,219); `0xCEF7` (238,255,119,145) / (156,189,189,255);
  `0x0000` (0,0,0,255) / (0,0,0,0)).

## 2. Per-file classification

Class key: **ASSERTS-OLD-LIVE** (stale — states old polarity / old values as live law) ·
**HISTORY-LABELED** (self-marked pre-E1/pre-conviction/superseded; OK as history) ·
**LAW-NEUTRAL** (mechanics without polarity) · **EXEMPT** (accepted-artifact receipts whose
bytes were captured under old law — analyzed §3).

| # | file | class | stale line(s) |
|---|---|---|---|
| 1 | `docs/STATUS.md` | ASSERTS-STALE (state, not polarity-law) | :210 "RB_CANARY_MAX still 7 (pre-a3-fix snapshot)" · :32 "audit-4 adds: rb-text §4 + chrome-colors-1.md (0xFFF→24) need stamp on next touch" |
| 2 | `docs/p2-frames-1.md` | HISTORY-LABELED | :33/:87/:149 — CMPRBE SUPERSEDED labels |
| 3 | `docs/p2-oracle-1.md` | HISTORY-LABELED | :58/:89/:110/:189 — CMPRBE SUPERSEDED labels; :121/:137/:183 — historical fix narrative |
| 4 | `docs/p2-seq-1.md` | HISTORY-LABELED | :91/:98/:119/:196/:239 — CMPRBE/planted-canary labels |
| 5 | `docs/p2-v-wave2.md` | LAW-NEUTRAL | :28 — format list |
| 6 | `docs/p3-a3-fix-1.md` | HISTORY-LABELED | pre-type; ERRATA appended; §4 STAYS row cites old-law receipts (§3 below) |
| 7 | `docs/p3-a3-impact-1.md` | HISTORY-LABELED | census; ERRATA appended (L7P4-refix); §2/§3 label landed as "status quo" (stale fn-name binding, self-labeled) |
| 8 | `docs/p3-a3-pair-1.md` | HISTORY-LABELED | pair render receipts; LEFT=landed (pre-E1), self-labeled |
| 9 | `docs/p3-a3-rb-integration-1.md` | HISTORY-LABELED | pre-E1 integration checklist; §1 "old (landed, dies)" column — flip landed |
| 10 | `docs/p3-a3-scenes-1.md` | HISTORY-LABELED | pair render receipts; self-labeled |
| 11 | `docs/p3-a3fix-absolutes-1.md` | HISTORY-LABELED | explicitly PRE-PARED ("a3-fix NOT LANDING YET") |
| 12 | `docs/p3-a3fix-consolidate-1.md` | HISTORY-LABELED | pre-seat baseline; self-labeled pre-E1 |
| 13 | `docs/p3-a3fix-intake-1.md` | **ASSERTS-OLD-LIVE** | :41-44 "rgb5a3 body :51-64 ✓ … le5a3 oldpol callsites :249-250 ✓. rgb5a3_rgba8_oldpol repo-wide = 0 hits ⇒ E1 unlanded" |
| 14 | `docs/p3-a3fix-seat-brief-1.md` | **ASSERTS-OLD-LIVE** | :44 "rgb5a3 body (:51 def; OLD polarity while pre-E1)" · :48 "expect gxh_rgb5a3_rgba8(c0/c1, pal[..]) le5a3 callsites" · :50 "expect 0 (docs-only until E1)" |
| 15 | `docs/p3-anchor-audit-3.md` | **ASSERTS-OLD-LIVE** | :74 "clut cites (`gx_logo_clut.h:51-64` rgb5a3 body — byte-exact at HEAD incl. `}` at :64)" · :84-85 "gate law STAYS landed until owner adjudicates" · :165 "gate law = landed" |
| 16 | `docs/p3-anchor-audit-4.md` | HISTORY-LABELED | self-flagging audit; §2 lists the two stamps (which landed); :115-123 stale rows marked by the audit itself |
| 17 | `docs/p3-aurora-fit-1.md` | LAW-NEUTRAL | :78 — format list |
| 18 | `docs/p3-bb-anchor-1.md` | LAW-NEUTRAL | :54 — "NEITHER confirms nor challenges" |
| 19 | `docs/p3-brand-knob-1.md` | LAW-NEUTRAL | :103 — escalation condition |
| 20 | `docs/p3-brandknob-intake-1.md` | LAW-NEUTRAL | :25 — CMPR-only claim, post-fix, current |
| 21 | `docs/p3-canary-ladder-1.md` | HISTORY-LABELED | pre-a3fix column explicitly STALE-labeled; post-E1 column LIVE (PROVEN @3f453c7) |
| 22 | `docs/p3-chrome-colors-1.md` | HISTORY-LABELED | ERRATA stamp landed (:175-180) |
| 23 | `docs/p3-e1-shift-1.md` | HISTORY-LABELED | E1/E2 shift receipt; current |
| 24 | `docs/p3-e1-witness-1.md` | HISTORY-LABELED | E1 hunk-witness audit; current |
| 25 | `docs/p3-era-color-bytework-1.md` | HISTORY-LABELED (stale fn-name binding) | :25-26 "LANDED polarity (`gxh_rgb5a3_rgba8`, floor): bit15=1 → RGBA444 … PRE-a3-fix build emits this column" |
| 26 | `docs/p3-era-color-census-1.md` | HISTORY-LABELED (stale phrasing) | :14-17 "a3-fix flips decoder code to it" — flip LANDED (E1); witness-law claims themselves correct |
| 27 | `docs/p3-first-window-1.md` | LAW-NEUTRAL | :56 — "RGB5A3/555 TLUT, BE reads — p2-oracle-1 §5 fix landed, 13/13 PASS" (historical) |
| 28 | `docs/p3-l7p4-refix-1.md` | HISTORY-LABELED (stale line cite) | :44 "gx_logo_clut.h:116/:125-130" — fmt==2 callsite now :139 (line cite stale) |
| 29 | `docs/p3-landplan-1.md` | **ASSERTS-OLD-LIVE** | :29-30 "RGB5A3 witness parked: gate law STAYS landed, rc-retype SEAT-READY unmodified" |
| 30 | `docs/p3-link-surface-audit-1.md` | LAW-NEUTRAL | :41 — CLEAN |
| 31 | `docs/p3-morning-pack-1.md` | HISTORY-LABELED | :78-82 — pre-E1 seat-2 plan, self-labeled |
| 32 | `docs/p3-post-v8-anchor-precheck-1.md` | LAW-NEUTRAL | :36 — UNAFFECTED |
| 33 | `docs/p3-rb-text-1.md` | HISTORY-LABELED | ERRATA stamp landed (:210-215) |
| 34 | `docs/p3-rc-consolidate-1.md` | LAW-NEUTRAL | :73-79 — post-E1 checks (oldpol ≥3) |
| 35 | `docs/p3-rc-intake-1.md` | **ASSERTS-OLD-LIVE** | :41-42 ":51-64 rgb5a3 body still landed polarity, :249-250 still plain call — oldpol snapshot absent repo-wide ⇒ a3-fix E1 NOT landed" |
| 36 | `docs/p3-rc-retype-1.md` | HISTORY-LABELED | §8 ACCEPTED (093289a) supersession; self-marked |
| 37 | `docs/p3-rc-seat-datum-1.md` | **ASSERTS-OLD-LIVE** | :20 "LANDED CODE IS GATE-TRUTH AT HEAD" · :17-19 + :45-63 §3 candidate L0 table under the LANDED expand (landed-era record) |
| 38 | `docs/p3-rc-slice-1.md` | **ASSERTS-OLD-LIVE** | :36-40 sheet-port law + anchors (`C9EA0308B3E522F4` / `34A90D91CE9B171B` / `924D6BE10A84FFE4`, pal[255] (0,0,0,255), 187 opaque / 69 alpha<255 / **244** distinct) presented as live "Decode anchors THIS turn" · :205-217 G-cell wants |
| 39 | `docs/p3-rc-t2-post-land-anchors-1.md` | **ASSERTS-OLD-LIVE** | :31 ":249-250 gxh_rgb5a3_rgba8(c0/c1, pal[0]/pal[1]) ✓ (oldpol 0 — E1 pending)" |
| 40 | `docs/p3-rgb5a3-witness-1.md` | HISTORY-LABELED | witness doc; self-labeled |
| 41 | `docs/p3-seat4-consolidate-1.md` | HISTORY-LABELED | :99 — pre-E1 plan quote |
| 42 | `docs/p3-supply-ask-1.md` | LAW-NEUTRAL | :48 — discriminator; :62 — GVPL law |
| 43 | `docs/p3-swapin-1.md` | LAW-NEUTRAL | :26-28 — GVPL fmt=2 law; :195 — open-leg note |
| 44 | `docs/p3-t4-presheet-1.md` | LAW-NEUTRAL | :210/:273/:297 — honest conditional touchpoint + stop conditions |
| 45 | `docs/p3-t45-intake-1.md` | LAW-NEUTRAL | :78 — routing-conditional note |
| 46 | `docs/p3-t4b-presheet-1.md` | LAW-NEUTRAL | :76/:92/:97/:164 — HOLD-a3 conditions (self-labeled) |
| 47 | `docs/p3-wake-pack-1.md` | **ASSERTS-OLD-LIVE** | :107 "rgb5a3 body (:51 def; OLD polarity while pre-E1)" · :111 "expect gxh_rgb5a3_rgba8(c0/c1, pal[..]) le5a3 callsites" · :113 "expect 0 (docs-only until E1)" |

**§2 addendum — files that landed mid-sweep (commit-step HEAD `6dc785e`), not in the write-step population:**

| # | file | class |
|---|---|---|
| 48 | `docs/p3-rc-hunkretype-1.md` (4a4efc3) | HISTORY-LABELED / current — R-c brief hunk old-side RE-DERIVATION post-E1/E2; its §1 stale-cite rows (e.g. C16 `:249-250` → `:272-273`) are the R-c reseat lane's to consume, not this sweep's |
| 49 | `docs/p3-pair-render-1.md` (f3fef5e) | HISTORY-LABELED / current — post-E1/E2 pair-render owner-check plan; self-labeled; the trio question is OPEN-CITED-BY here (see §3) |

**UNCLASSIFIED (untracked at write, sibling-owned — never read, never staged, named honestly):**
`docs/p3-anchor-audit-5b.md`, `docs/p3-armcards-reconcile-1.md`, `docs/p3-t2-hunkretype-1.md`,
`docs/p3-wakepack-97-stamp-1.md`, `docs/p3-t5-dblrun-card-1.md`, `docs/p3-t9c-staleness-1.md`,
`docs/p3-t9b-arm-1.md`, `docs/p3-mkfix-card-1.md`. None in the HEAD population; none staged;
none read as source.

## 3. EXEMPT artifacts — the dangerous middle (accepted-artifact receipts captured under old law)

Reasoned from the landed code paths only (clut.h + menu driver at HEAD; no new decoders):

| artifact | bytes captured under | landed code path post-E1/E2 | verdict |
|---|---|---|---|
| **CMPR trio** — composite `c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb` / 18011 B · capture `d5ede9bbaf5342d19979c9f83d805bff24317dd7e2f70dc959bc3e9916a043f4` / 29799 B · canvas `0da56e92f701cb3352a3d6736b43651512af0632f31ead06a8d1e766a6f3ff1d` / 12082 B (sega_e01, seq9 §7 / p2-seq9-datum-1.md) | CMPRBE law (RGB565 endpoints) — never an RGB5A3 law | `gxh_cmpr_block_rgba8` (clut.h:211-238) calls **`gxh_rgb565_rgba8` only** (clut.h:216-217); zero `gxh_rgb5a3_rgba8` callsites in the truth path; trio is decode-independent of the flip | **EXONERATED** — not an old-law product; bytes byte-identical by construction (a3-fix §4 STAYS row). **OPEN-CITED-BY the pair-render lane (4360bb16 / docs/p3-pair-render-1.md)** for final confirmation — not re-derived here |
| **L9-U3 le5a3 canary receipt** (R-dom 2857 / R:B 8.29, seq9 §7 / l7p4-refix §8) | pre-E1 landed law (= oldpol body, byte-identical to `684405a:51-64`) | le5a3 canary calls `gxh_rgb5a3_rgba8_oldpol` (clut.h:272-273) — pinned, byte-identical | **EXONERATED byte-for-byte** — oldpol-pinning is the exoneration; L9-U3's planted-canary numbers reproduce verbatim |
| **L9-U2 swapfield canary receipt** (0.29% white / R-dom 2857, seq9 §7) | CMPRBE law (RGB565) | swapfield calls `gxh_rgb565_rgba8` (clut.h:305-306) — untouched | **EXONERATED** — not an old-law product |
| **Signboard board render** (owner-accepted pre-E1; p2-oracle §3 / STATUS row 6; `sinbd.gvr` × `hyouji_a.gvp` fmt-2) | pre-E1 landed law (old polarity) | display path (`gx_logo_driver.cpp:828` → `gxh_pal8_clut_expand_ti8x4` → `gxh_tlut_rgba8` fmt==2 → `gxh_rgb5a3_rgba8`, clut.h:139) now decodes **V-bitrep** — 177/256 bank entries bit15=1 → whole color family swaps | **RE-EYEBALL NEEDED** — not byte-reproducible under the committed decoder; not exonerated by any pin (display path does not call oldpol). Pair render already executed pre-E1 (`/tmp/a3_pair/a3_discriminators.png`, `/tmp/a3_scenes/signboard_pair.png`); owner judged → conviction fired 2026-11-30 |
| **R-b "PSO EP" menu text capture** (owner-accepted pre-E1; b256_menutext01_e.GVP bank) | pre-E1 landed law | menu path now decodes **V-bitrep**; wants retyped in E1 (`0xBBBBBBFF`/`0x000000B6`/`0x00000000`); menu suite re-runs green (E2 receipt: 14/14 incl. id-8 canary) | **RE-EYEBALL NEEDED** — not byte-reproducible under committed decoder; retyped in E1, suite re-run, pair render judged pre-E1 |
| **Menu leg-12 values** (cream/red/black, pre-E1) | pre-E1 landed law | retyped in E1 (6 PACK lines, §2c); E2 receipt: only ±0 leg values moved | **RE-EYEBALL NEEDED** (satisfied by E1 retype + E2 re-run — not a pin exoneration) |
| **L7-P4 canary prints** (0.2763 TI / 0.7164 flat, pre-E1) | pre-E1 landed law | re-measured in E2: TI 0.2625 / CANARY 0.6851 (deviation 0.000) | **RE-EYEBALL NEEDED** (satisfied by E2 re-measure — not a pin exoneration) |
| **L7-P1..P3 printed runtime-self fnvs** | runtime-computed, no compiled-in expected | verdicts GREEN; runtime-computed reference (a3-fix §4: zero compiled-in expected) | **not a pin exoneration** — no compiled-in expected to break; moves under V-bitrep by design |
| **Raw-bytes census rows / supply goldens** (`sinbd 580CC3F5451A3EDC` / `hyouji_a 7818A36ACF96C1EB` / `font BD4DD1C8E5D4569E`) | raw asset bytes (decode-independent) | no decode | **EXONERATED** — decode-independent |
| **AV-1 / fixture (fmt-3 RGBA8 carrier)** | fmt-3 carrier — never RGB5A3 | no decode | **EXONERATED** — never touches the flip |

## 4. STAMP-WORK list (file:line + proposed 1-for-1 retype wording)

For a follow-up stamp lane. **You stamp NOTHING here** — one doc only. Proposed wording is
1-for-1 (no expansion, no re-derivation); each row names the owning future doc.

| # | file:line | proposed retype | owning future doc |
|---|---|---|---|
| S1 | `docs/p3-rc-slice-1.md:36-38` | "RGB5A3 law per `gx_logo_clut.h` (`gxh_rgb5a3_rgba8`: bit15=1 → RGB555 opaque `(v<<3)\|(v>>2)`; bit15=0 → RGBA444 `(v<<4)\|v`, α=`(a<<5)\|(a<<2)\|(a>>1)`; BE-u16 carrier) — V-bitrep, landed 3f453c7; anchors recomputed in rc-retype §8.1 (bank `40A37C89BD9DC619` / box `8A580ADF570EF35B` / page `A88C5A36FCE92E31`)" | rc-slice §1a (R-c reseat lane) |
| S2 | `docs/p3-rc-slice-1.md:38-40` | bank fnv `C9EA0308B3E522F4` → **`40A37C89BD9DC619`**; box `34A90D91CE9B171B` → **`8A580ADF570EF35B`**; page `924D6BE10A84FFE4` → **`A88C5A36FCE92E31`**; "244 distinct" → **245** | rc-slice §1a (R-c reseat lane) |
| S3 | `docs/p3-rc-slice-1.md:205-217` | G-cell wants → rc-retype §8.1 §2b table (0,17,17)/219, (0,238,255)/219, (156,189,189)/255, (0,119,136)/0, (0,51,51)/182 | rc-slice §5 (R-c reseat lane) |
| S4 | `docs/p3-rc-intake-1.md:41-42` | ":59-89 rgb5a3 body is V-bitrep (landed 3f453c7); :272-273 le5a3 calls → `gxh_rgb5a3_rgba8_oldpol`; oldpol snapshot PRESENT (4 hits: fn def + 2 callsites + 1 comment) ⇒ a3-fix E1 LANDED (3f453c7)" | rc-intake §1 (R-c reseat lane) |
| S5 | `docs/p3-rc-t2-post-land-anchors-1.md:31` | ":272-273 `gxh_rgb5a3_rgba8_oldpol(c0/c1, pal[0]/pal[1])` ✓ (oldpol 4 hits — E1 LANDED 3f453c7; driver 1787 L post-E2, :919/:920 ==2, 0.4964 ≥1)" | rc-t2-post-land §4 (T2 lane) |
| S6 | `docs/p3-a3fix-intake-1.md:41-44` | "rgb5a3 body :73-89 ✓ (V-bitrep), fmt-2 callsite :139 ✓, ti8x4 law :157-168 ✓, CMPR-rgb565-only :216-217 ✓, le5a3 oldpol callsites :272-273 ✓. `rgb5a3_rgba8_oldpol` repo-wide = 4 hits ⇒ E1 LANDED (3f453c7)" | a3fix-intake §1 (a3-fix lane) |
| S7 | `docs/p3-a3fix-seat-brief-1.md:44,48,50` | :44 → "rgb5a3 body (:73 def; V-bitrep post-E1)" · :48 → "expect `gxh_rgb5a3_rgba8_oldpol(c0/c1, pal[..])` le5a3 callsites" · :50 → "expect ≥3 (E1 landed)" | a3fix-seat-brief §3 (a3-fix lane) |
| S8 | `docs/p3-wake-pack-1.md:107,111,113` | :107 → "rgb5a3 body (:73 def; V-bitrep post-E1)" · :111 → "expect `gxh_rgb5a3_rgba8_oldpol(c0/c1, pal[..])` le5a3 callsites" · :113 → "expect ≥3 (E1 landed)" | wake-pack §9.2 row 2 (a3-fix lane) |
| S9 | `docs/p3-anchor-audit-3.md:74` | "clut cites (`gx_logo_clut.h:73-89` rgb5a3 body — byte-exact at HEAD incl. `}` at :89; :117-118 BE-u16 carrier; :157-168 ti8x4 def at :157)" | anchor-audit-3 §4 (audit lane) |
| S10 | `docs/p3-anchor-audit-3.md:84-85,165` | :84-85 → "owner CONVICTED 2026-11-30 (witness pair-renders); V-bitrep landed 3f453c7 (E1) + aad13b8 (E2)" · :165 → "gate law = V-bitrep (landed); rc-retype §8 ACCEPTED" | anchor-audit-3 §4/§6 (audit lane) |
| S11 | `docs/p3-landplan-1.md:29-30` | "RGB5A3 owner-convicted 2026-11-30; V-bitrep landed 3f453c7 (E1) + aad13b8 (E2); rc-retype §8 ACCEPTED; R-c reseat blueprint in rc-retype §8.2" | landplan §0.2 (landplan lane) |
| S12 | `docs/p3-rc-seat-datum-1.md:20,45-63` | :20 → "LANDED CODE IS GATE-TRUTH AT HEAD (pre-E1; superseded by rc-retype §8 ACCEPTED, V-bitrep, 3f453c7)" · §3 table → annotate "landed-era record; superseded by rc-retype §8.1" | rc-seat-datum §3 (R-c lane) |
| S13 | `docs/p3-era-color-bytework-1.md:25-26` | "LANDED polarity (`gxh_rgb5a3_rgba8_oldpol` — pre-E1 landed body, byte-identical to 3f453c7:59-72): bit15=1 → RGBA444 (nibbles ×17, α=`a*255//7`); bit15=0 → RGB555 opaque (`c*255//31`, a=255). PRE-E1 build emits this column. POST-E1 the fn reads V-bitrep (bit15=1 RGB555 / bit15=0 RGBA444)" | era-color-bytework §0 (bytework lane) |
| S14 | `docs/p3-era-color-census-1.md:14-17` | "Witness law (LANDED law post-Scott-ruling — a3-fix flip LANDED 3f453c7; docs/p3-rgb5a3-witness-1.md §2 table, right column)" | era-color-census §0 (census lane) |
| S15 | `docs/p3-l7p4-refix-1.md:44` | "gx_logo_clut.h:139/:125-130" (fmt==2 callsite now :139; ti8x4 :157-168) | l7p4-refix §1 (l7p4 lane) |
| S16 | `docs/STATUS.md:210` | "RB_CANARY_MAX 8 (E1 landed 3f453c7; R-c final 12); driver 42/41, 1787 L; menu 13/13 (14/14 post-E2); hg3 64/63; g9_log 256; A88C5A36 1 hit; 0.4964 1 hit" | STATUS (integrator lane) |
| S17 | `docs/STATUS.md:32` | "audit-4 stamps landed 2026-11-30 (rb-text-1 §4 + chrome-colors-1 :108-109/:143-144/:149 ERRATA); both stamped" | STATUS (integrator lane) |

## 5. Verdict

- **N docs ASSERTS-OLD-LIVE: 9** (rc-slice-1, rc-intake-1, rc-t2-post-land-anchors-1,
  a3fix-intake-1, a3fix-seat-brief-1, wake-pack-1, anchor-audit-3, landplan-1, rc-seat-datum-1)
  + **1 doc state-stale** (STATUS.md — state lines, not polarity-law) + **3 borderline stale-cite
  docs** (era-color-bytework-1, era-color-census-1, l7p4-refix-1 — HISTORY-LABELED with stale fn-name/
  line-cite; stamp-worthy per S13/S14/S15). **Partial:** 2 files landed mid-sweep (rc-hunkretype-1,
  pair-render-1 — both HISTORY-LABELED/current, §2 addendum) and 8 untracked sibling docs remain
  UNCLASSIFIED (named, not read).
- **CMPR trio (`c5dbc75d`/`d5ede9bb`/`0da56e92`): EXONERATED** — not an old-law product (CMPR truth
  path calls `gxh_rgb565_rgba8` only; zero `gxh_rgb5a3_rgba8` callsites); bytes byte-identical by
  construction. **OPEN-CITED-BY the pair-render lane (4360bb16 / docs/p3-pair-render-1.md)** for
  final confirmation — not re-derived here (post-cap steer).
- **L9-U3 le5a3 canary receipt (R-dom 2857 / R:B 8.29): EXONERATED byte-for-byte** — oldpol-pinning
  (§1a/§1c held; oldpol body byte-identical to `684405a:51-64`).
- **L9-U2 swapfield canary receipt: EXONERATED** — not an old-law product (`gxh_rgb565_rgba8`).
- **Owner-accepted signboard + R-b "PSO EP" renders: RE-EYEBALL NEEDED** — old-law products;
  not exonerated by any pin (display/menu paths decode V-bitrep); pair renders already executed
  pre-E1 (`/tmp/a3_pair`, `/tmp/a3_scenes`); conviction fired 2026-11-30. Not a re-capture ask —
  the re-eyeball is the pair render.
- **Menu leg-12 values + L7-P4 prints: RE-EYEBALL NEEDED** — satisfied by E1 retype + E2 re-measure
  (0.2625/0.6851, deviation 0.000), not by any pin.
- HARD CAP: no rows blocked; zero-build; no edits; nothing staged.

## 6. Discipline

Zero builds/launches; committed reads only (`git show HEAD:`); submodule gitlink `8369a016f`
held, checkout untouched; working tree never read as source; sibling docs (incl. untracked
arm cards) stayed out; disc paths never printed; local_assets path-class only; no -A/amend/push/
kanban/builds; own-path add exactly this file; Scott Lowry identity.

*Claims==stat: docs/p3-e1-polarity-errata-1.md*
