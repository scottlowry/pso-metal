# P3-FULLSHIFT-CENSUS-1 — post-a3fix full-tree line-cite shift census (ZERO-BUILD, 2026-12-01)

**Intake HEAD (re-resolved same-turn, write AND commit step):** `41a13c1665b469762dbe1e0496d1d4b89969cffa`
**Submodule gitlink (ls-tree HEAD, same-turn):** `8369a016f5f2ca900945c77e2c43a31989e13975` (detached, read-only, checkout untouched)
**Method:** script-harness, committed reads only — `git grep -nE` at HEAD for the cite surface, `git show <ancestor>:path` for old-era files (pre-a3fix), `git show HEAD:path` for new files. Working tree never read as source; no make/ninja/run.sh/preview/binary; python stdlib only. The harness lives at `/tmp/census.py` (one-off, not committed); its committed-read discipline is the point — the convicting broken sweep tool (scratch/sweep.py) read the working tree and is NOT reused.
**Authorities verified same-turn against git show (not trusted):** docs/p3-canary-ladder-1.md `611403f` (ancestor YES), docs/p3-e1-witness-1.md `3ca51a3` (ancestor YES), commits `3f453c7` (P3-A3FIX-E1, ancestor YES) + `aad13b8` (P3-A3FIX-E2, ancestor YES). The e1-shift doc (`7600a02`) is also cited read-only (ancestor YES).
**Scope:** every line under `docs/` at HEAD matching `gx_(logo|menu)_driver\.cpp.*:[0-9]+` or `gx_logo_clut\.h.*:[0-9]+` (`git grep -nE` at HEAD), parsed into (doc, line, file, cited-line), shifted by the zone rules, verified by needle-match at the computed new line (re-grepped via `git show HEAD:path | sed -n 'Np'`, NOT by arithmetic alone).

## 0. Headline counts (same-turn, HEAD `41a13c1665b469762dbe1e0496d1d4b89969cffa`)

| Class | Count | Meaning |
|---|---|---|
| Cites scanned (distinct doc+file+cite) | **426** | distinct cite tokens across docs (deduplicated; raw occurrences in §3) |
| Verified (needle at computed new line) | **285** | content match — includes out-of-zone unchanged cites (see note) |
| Blank-line cites (content trivial) | **9** | blank cited lines — position shifted, content trivial |
| EXCEPTIONS | **119** | needle NOT at computed new line (drift-plus-drift, flagged for retype) |
| Out-of-range (spurious/mis-attributed) | **2** | invalid cite — see §2d |
| Already post-shift (era mismatch) | **11** | cite valid in NEW file — doc is already post-a3fix era (§2e) |

**Docs scanned:** 112 docs / 274 raw grep lines under `docs/` at HEAD.

| Verified-shifted (post != pre) | **127** | cite moved and content matched at new line |
| Verified-unchanged (out-of-zone, post == pre) | **158** | cite position unchanged; content matched |


## 1. Zone-rule verification — measured against `git show`, NOT trusted

| Zone | Task rule | Verified? | Evidence |
|---|---|---|---|
| driver `gx_logo_driver.cpp` | +7 at every cite >= 920 (1780 → 1787) | **YES** | `git show aad13b8~1:` = 1780 lines; `git show HEAD:` = 1787; `git diff aad13b8~1..HEAD -- host/gx/dl/gx_logo_driver.cpp` = exactly one insert of 7 lines at new `:920-926` (between old `:919` and old `:920`); old `:920` → new `:927` (content match); old `:919` unchanged. |
| menu `gx_menu_driver.cpp` | lines 350-397 → +17; lines >= 398 → +18 (453 → 471) | **YES** | `git show 3f453c7^:` = 453 lines; `git show HEAD:` = 471; diff = 17-line case-8 block (new `:350-366`) inserted before old `:350` default (→ new `:367`) + 1 spawn line (`spawn_canary(8, 9, "CA-A3-2 REJECTED");`, new `:415`) inserted after old `:397` (→ new `:414`); old `:436` CHECK → new `:454` (+18); old `:443-446` stats → new `:461-464` (+18). |
| clut.h `gx_logo_clut.h` | +23 for cites >= 52 (344 → 367) | **NO — task rule is WRONG for the 51-114 region** | `git show 3f453c7^:` = 344 lines; `git show HEAD:` = 367; diff shows: comment refresh (old `:50` → new `:50-54`), oldpol snapshot inserted above `:51` (old `:51-64` body → new `:59-72`, **+8**), fmt==2 comment +1 line (old `:114` → new `:136-137`), le5a3 retarget (old `:249-250` → new `:272-273`). Net +23, but per-line shift is NOT uniform: lines 1-50 **+0**, 51-62 **+8**, 63-113 **+22**, 114 **replaced** (+22, content changed), 115+ **+23**. |

**Corrected clut.h map (authoritative, from the landed `3f453c7` diff):**

| Old cite line | New position | Shift | Content |
|---|---|---|---|
| 1-50 | 1-50 | +0 | unchanged (old `:50` content edited in place — comment refresh) |
| 51-62 | 59-70 | +8 | oldpol snapshot (byte-identical body, def line modulo name) |
| 63-113 | 85-135 | +22 | unchanged content |
| 114 | 136-137 | +22 | **content replaced** (fmt==2 comment, 3→4 lines) |
| 115+ | 138+ | +23 | unchanged content |
| 249-250 | 272-273 | +23 | **content replaced** (le5a3 oldpol retarget) |

**Bottom line:** driver and menu rules are correct as stated. The clut.h +23 rule is correct ONLY for cites >= 115. For cites in the 51-114 region, the correct shift is +8 (51-62) or +22 (63-113) — see §2a.

## 2. Exception classes (all 115 exceptions)

### 2a. clut.h arithmetic-rule mismatch — **48 cites** (lines 51-114 region)

Task rule (+23 for >=52) is WRONG here. Needle check fails because the computed new line is unrelated to the content. Correct dispositions:
- cites 51-62 (the old def+body region) → **+8** → new `:59-70` (oldpol snapshot; byte-identical content — needle WILL match at the correct position)
- cites 63-113 → **+22** → new `:85-135` (unchanged content — needle WILL match at the correct position)
- cite `:114` → **replaced** (fmt==2 comment, 3→4 lines at new `:136-137`)

### 2b. menu content-changed at fixed position — **64 cites** (lines <350, unchanged position)

E1 content edits (PACK paste + wording) changed the content at fixed positions; the cite is still valid in the NEW file but the needle is gone:

| Cite | What changed |
|---|---|
| `:57` (×~10 docs) | `RB_CANARY_MAX` 7→8 (in-place, same line) |
| `:215`, `:221`, `:222`, `:233` | PACK(246,238,222,255) → PACK(187,187,187,255) |
| `:234`, `:235` | PACK(0,0,0,255) → PACK(0,0,0,0) / PACK(164,0,0,255) → PACK(0,0,0,182) |
| `:436` | R-b ±0 CHECK wording → "8 T cells (3 gray stems + 5 white)" |

### 2c. clut.h le5a3 retarget — **7 cites** (lines 249-250)

`gxh_rgb5a3_rgba8` → `gxh_rgb5a3_rgba8_oldpol` (le5a3 canary pin); content genuinely changed at new `:272-273`.

### 2d. Out-of-range (spurious/mis-attributed) — **2 cites**

| Doc:line | Cite | Why |
|---|---|---|
| docs/p3-a3fix-absolutes-1.md:13 | `gx_logo_clut.h` `:0` | spurious token ("repo-wide: 0" — line :0 does not exist) |
| docs/p3-rc-t2-arm-refresh-1.md:3 | `gx_menu_driver.cpp` `:919` | mis-attributed driver cite ("E2 (driver +7 comment insert at :919…") — driver cite, not menu |

### 2e. Already post-shift (era mismatch) — **10 cites**

Cites valid in the NEW file (`:454`, `:461-464` menu; seat-lane docs written post-E1) — the zone rule mis-computes them; the doc is already at the new position:

| Doc:line | Cite | New-file position |
|---|---|---|
| docs/p3-canary-ladder-1.md:44 | `gx_menu_driver.cpp` `:454`, `:461` | :454 CHECK / :461 stats (post-E1) |
| docs/p3-e1-shift-1.md:29 | `gx_menu_driver.cpp` `:454`, `:461-464` | :454 CHECK / :461-464 stats (post-E1) |
| docs/p3-e1-witness-1.md:97 | `gx_menu_driver.cpp` `:454`, `:461-464` | :454 CHECK / :461-464 stats (post-E1) |
| docs/p3-rc-t2-arm-refresh-1.md:3 | `gx_menu_driver.cpp` `:454` | :454 CHECK (post-E1) |
| docs/p3-sync-draft-1.md:41 | `gx_menu_driver.cpp` `:454` | :454 CHECK (post-E1) |
| docs/p3-t2-hunkretype-1.md:14 | `gx_menu_driver.cpp` `:454` | :454 CHECK (post-E1) |
| docs/p3-t9c-staleness-1.md:33 | `gx_menu_driver.cpp` `:454` | :454 CHECK (post-E1) |

**Also flagged (seat-lane, era mismatch):** docs/p3-e1-witness-1.md:57/:99 cite clut.h `:59-72`, `:73-86`, `:44-50`, `:51`, `:73` — these are NEW-file positions (oldpol snapshot / new body / comment refresh); their exceptions are era mismatch, not drift (§2a arithmetic class). Seat-lane docs are excluded from downstream retype per the e1-shift §7 precedent.

## 3. Per-doc SHIFT tables (sorted rc/t2/t3/bk/t6a first)

Status legend: **VERIFIED** = needle at computed new line (includes out-of-zone unchanged); **BLANK** = blank-line cite (trivial); **EXCEPTION** = needle NOT at computed new line; **ALREADY-POST-SHIFT** = cite already at new position; **OUT-OF-RANGE** = invalid cite.

### `docs/p3-rc-consolidate-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 41 | gx_menu_driver.cpp | :195 | :195 | VERIFIED |  |
| 41 | gx_menu_driver.cpp | :196 | :196 | VERIFIED |  |

### `docs/p3-rc-intake-1.md` (4 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 40 | gx_logo_clut.h | :134 | :157 | VERIFIED |  |
| 57 | gx_logo_driver.cpp | :668-671 | :668-671 | VERIFIED |  |
| 118 | gx_logo_clut.h | :51-64 | :51-87 | EXCEPTION | failing lines: 51,52,53,54,55,56,57,58,59,60,61,62,64 |
| 118 | gx_logo_clut.h | :249-250 | :272-273 | EXCEPTION | failing lines: 249,250 |

### `docs/p3-rc-prep-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 47 | gx_logo_clut.h | :134 | :157 | VERIFIED |  |
| 56 | gx_logo_clut.h | :104-106 | :127-129 | EXCEPTION | failing lines: 104,105,106 |

### `docs/p3-rc-retype-1.md` (6 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 16 | gx_logo_clut.h | :51-64 | :51-87 | EXCEPTION | failing lines: 51,52,53,54,55,56,57,58,59,60,61,62,64 |
| 16 | gx_logo_clut.h | :103-104 | :126-127 | EXCEPTION | failing lines: 103,104 |
| 191 | gx_menu_driver.cpp | :215 | :215 | EXCEPTION | failing lines: 215 |
| 191 | gx_menu_driver.cpp | :221 | :221 | EXCEPTION | failing lines: 221 |
| 191 | gx_menu_driver.cpp | :222 | :222 | EXCEPTION | failing lines: 222 |
| 219 | gx_logo_driver.cpp | :927 | :934 | VERIFIED |  |

### `docs/p3-rc-seat-brief-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 29 | gx_logo_driver.cpp | :668-671 | :668-671 | VERIFIED |  |
| 30 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |

### `docs/p3-rc-seat-datum-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 5 | gx_logo_clut.h | :107-118 | :130-141 | EXCEPTION | failing lines: 107,108,109,110,111,112,113,114 |

### `docs/p3-rc-slice-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 191 | gx_logo_clut.h | :127 | :150 | BLANK | blank line(s) — content trivial |

### `docs/p3-rc-t2-arm-refresh-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 3 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 3 | gx_menu_driver.cpp | :454 | :472 | ALREADY-POST-SHIFT | already post-a3fix era |
| 3 | gx_menu_driver.cpp | :919 | :937 | OUT-OF-RANGE | spurious/mis-attributed |

### `docs/p3-rc-t2-post-land-anchors-1.md` (23 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 24 | gx_menu_driver.cpp | :233 | :233 | EXCEPTION | failing lines: 233 |
| 31 | gx_logo_clut.h | :134 | :157 | VERIFIED |  |
| 31 | gx_logo_clut.h | :272-273 | :295-296 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :11-12 | :11-12 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 31 | gx_menu_driver.cpp | :70 | :70 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :77 | :77 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :125 | :125 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :134 | :134 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :179 | :179 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :195 | :195 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :196 | :196 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :215 | :215 | EXCEPTION | failing lines: 215 |
| 31 | gx_menu_driver.cpp | :221 | :221 | EXCEPTION | failing lines: 221 |
| 31 | gx_menu_driver.cpp | :222 | :222 | EXCEPTION | failing lines: 222 |
| 31 | gx_menu_driver.cpp | :233-235 | :233-235 | EXCEPTION | failing lines: 233,234,235 |
| 31 | gx_menu_driver.cpp | :350-352 | :367-369 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :357 | :374 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :381 | :398 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :387-397 | :404-414 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :417-446 | :435-464 | EXCEPTION | failing lines: 436 |
| 31 | gx_menu_driver.cpp | :215-222 | :215-222 | EXCEPTION | failing lines: 215,221,222 |
| 39 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |

### `docs/p3-t2-consolidate-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 71 | gx_logo_driver.cpp | :393 | :393 | VERIFIED |  |

### `docs/p3-t2-hunkretype-1.md` (16 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 13 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |
| 13 | gx_logo_driver.cpp | :920 | :927 | VERIFIED |  |
| 13 | gx_logo_driver.cpp | :130 | :130 | VERIFIED |  |
| 13 | gx_logo_driver.cpp | :927 | :934 | VERIFIED |  |
| 13 | gx_logo_driver.cpp | :985 | :992 | BLANK | blank line(s) — content trivial |
| 13 | gx_logo_driver.cpp | :989 | :996 | VERIFIED |  |
| 13 | gx_logo_driver.cpp | :1429 | :1436 | VERIFIED |  |
| 13 | gx_logo_driver.cpp | :1769 | :1776 | VERIFIED |  |
| 14 | gx_menu_driver.cpp | :350 | :367 | VERIFIED |  |
| 14 | gx_menu_driver.cpp | :397 | :414 | VERIFIED |  |
| 14 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 14 | gx_menu_driver.cpp | :436 | :454 | EXCEPTION | failing lines: 436 |
| 14 | gx_menu_driver.cpp | :454 | :472 | ALREADY-POST-SHIFT | already post-a3fix era |
| 14 | gx_menu_driver.cpp | :367 | :384 | VERIFIED |  |
| 14 | gx_menu_driver.cpp | :414 | :432 | VERIFIED |  |
| 15 | gx_logo_clut.h | :51 | :51 | EXCEPTION | failing lines: 51 |

### `docs/p3-t2-presheet-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 83 | gx_logo_driver.cpp | :257-272 | :257-272 | VERIFIED |  |
| 87 | gx_logo_driver.cpp | :713-717 | :713-717 | VERIFIED |  |
| 259 | gx_logo_driver.cpp | :715-717 | :715-717 | VERIFIED |  |

### `docs/p3-bk-arm-1.md` (4 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 18 | gx_logo_driver.cpp | :1187 | :1194 | VERIFIED |  |
| 18 | gx_logo_driver.cpp | :1220 | :1227 | VERIFIED |  |
| 18 | gx_logo_driver.cpp | :1422 | :1429 | VERIFIED |  |
| 36 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |

### `docs/p3-bk-seat-brief-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 29 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |

### `docs/p3-bk-t6a-post-land-anchors-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 60 | gx_logo_driver.cpp | :90 | :90 | VERIFIED |  |
| 60 | gx_logo_driver.cpp | :91 | :91 | VERIFIED |  |

### `docs/p3-t6a-arm-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 28 | gx_logo_driver.cpp | :90 | :90 | VERIFIED |  |
| 28 | gx_logo_driver.cpp | :91 | :91 | VERIFIED |  |

### `docs/p3-t6a-consolidate-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 61 | gx_logo_driver.cpp | :91 | :91 | VERIFIED |  |
| 86 | gx_logo_driver.cpp | :495-507 | :495-507 | VERIFIED |  |

### `docs/p3-t6a-intake-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 27 | gx_logo_driver.cpp | :90 | :90 | VERIFIED |  |
| 38 | gx_logo_driver.cpp | :495-507 | :495-507 | VERIFIED |  |
| 64 | gx_logo_driver.cpp | :91 | :91 | VERIFIED |  |

### `docs/p3-t6a-seat-brief-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 53 | gx_logo_driver.cpp | :663 | :663 | VERIFIED |  |
| 73 | gx_logo_driver.cpp | :90 | :90 | VERIFIED |  |

### `docs/p2-bringup5-roster-1.md` (6 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 48 | gx_logo_driver.cpp | :236 | :236 | VERIFIED |  |
| 48 | gx_logo_driver.cpp | :875 | :875 | VERIFIED |  |
| 49 | gx_logo_driver.cpp | :234 | :234 | VERIFIED |  |
| 49 | gx_logo_driver.cpp | :231 | :231 | VERIFIED |  |
| 87 | gx_logo_driver.cpp | :235 | :235 | VERIFIED |  |
| 115 | gx_logo_driver.cpp | :141-142 | :141-142 | VERIFIED |  |

### `docs/p2-bringup7-input-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 59 | gx_logo_driver.cpp | :88-89 | :88-89 | VERIFIED |  |

### `docs/p2-font-f7-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 60 | gx_logo_driver.cpp | :147-189 | :147-189 | VERIFIED |  |
| 63 | gx_logo_driver.cpp | :163-178 | :163-178 | VERIFIED |  |
| 124 | gx_logo_driver.cpp | :144 | :144 | VERIFIED |  |

### `docs/p2-fontq-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 53 | gx_logo_driver.cpp | :144 | :144 | VERIFIED |  |

### `docs/p2-frames-spec-1.md` (6 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 242 | gx_logo_clut.h | :36 | :36 | VERIFIED |  |
| 301 | gx_logo_driver.cpp | :264-291 | :264-291 | VERIFIED |  |
| 311 | gx_logo_driver.cpp | :463-466 | :463-466 | VERIFIED |  |
| 340 | gx_logo_driver.cpp | :260-261 | :260-261 | VERIFIED |  |
| 384 | gx_logo_clut.h | :62-66 | :85-89 | EXCEPTION | failing lines: 62,64,66 |
| 384 | gx_logo_clut.h | :4 | :4 | VERIFIED |  |

### `docs/p2-hg3-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 21 | gx_logo_driver.cpp | :233-238 | :233-238 | VERIFIED |  |
| 21 | gx_logo_driver.cpp | :867-877 | :867-877 | VERIFIED |  |

### `docs/p2-hg3-2.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 95 | gx_logo_driver.cpp | :231-238 | :231-238 | VERIFIED |  |
| 95 | gx_logo_driver.cpp | :865-877 | :865-877 | VERIFIED |  |

### `docs/p2-ladder7-play23.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 277 | gx_logo_driver.cpp | :190 | :190 | VERIFIED |  |

### `docs/p2-oracle-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 116 | gx_logo_driver.cpp | :337 | :337 | VERIFIED |  |
| 117 | gx_logo_clut.h | :36-42 | :36-42 | VERIFIED |  |
| 121 | gx_logo_clut.h | :67-79 | :90-102 | EXCEPTION | failing lines: 67,68,69,70,71,72,73,74,75,76,77,78,79 |

### `docs/p2-rd-input-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 166 | gx_logo_driver.cpp | :88-89 | :88-89 | VERIFIED |  |
| 430 | gx_logo_driver.cpp | :88 | :88 | VERIFIED |  |

### `docs/p2-rung5-seams-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 28 | gx_logo_driver.cpp | :84-101 | :84-101 | VERIFIED |  |
| 55 | gx_logo_driver.cpp | :182-198 | :182-198 | VERIFIED |  |

### `docs/p2-seq5-disposition-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 100 | gx_logo_driver.cpp | :432-467 | :432-467 | VERIFIED |  |

### `docs/p2-seq7-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 53 | gx_logo_driver.cpp | :1217 | :1224 | VERIFIED |  |

### `docs/p2-seq8-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 55 | gx_logo_driver.cpp | :1109-1130 | :1116-1137 | VERIFIED |  |
| 74 | gx_logo_driver.cpp | :505-517 | :505-517 | VERIFIED |  |
| 78 | gx_logo_clut.h | :198 | :221 | VERIFIED |  |

### `docs/p2-seq8fix-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 34 | gx_logo_driver.cpp | :1124-1160 | :1131-1167 | VERIFIED |  |

### `docs/p2-seq9-datum-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 36 | gx_logo_clut.h | :178-224 | :201-247 | VERIFIED |  |

### `docs/p3-a3-discriminators-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 10 | gx_logo_clut.h | :51-64 | :51-87 | EXCEPTION | failing lines: 51,52,53,54,55,56,57,58,59,60,61,62,64 |
| 12 | gx_menu_driver.cpp | :98-135 | :98-135 | VERIFIED |  |

### `docs/p3-a3-fix-1.md` (9 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 34 | gx_logo_clut.h | :51-64 | :51-87 | EXCEPTION | failing lines: 51,52,53,54,55,56,57,58,59,60,61,62,64 |
| 89 | gx_logo_clut.h | :249-250 | :272-273 | EXCEPTION | failing lines: 249,250 |
| 153 | gx_menu_driver.cpp | :215 | :215 | EXCEPTION | failing lines: 215 |
| 153 | gx_menu_driver.cpp | :221 | :221 | EXCEPTION | failing lines: 221 |
| 153 | gx_menu_driver.cpp | :222 | :222 | EXCEPTION | failing lines: 222 |
| 176 | gx_logo_driver.cpp | :813 | :813 | VERIFIED |  |
| 176 | gx_logo_driver.cpp | :927 | :934 | VERIFIED |  |
| 177 | gx_logo_driver.cpp | :828 | :828 | VERIFIED |  |
| 178 | gx_menu_driver.cpp | :131 | :131 | VERIFIED |  |

### `docs/p3-a3-impact-1.md` (12 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 21 | gx_logo_clut.h | :116 | :139 | VERIFIED |  |
| 22 | gx_logo_clut.h | :249 | :272 | EXCEPTION | failing lines: 249 |
| 23 | gx_logo_clut.h | :250 | :273 | EXCEPTION | failing lines: 250 |
| 29 | gx_logo_clut.h | :125 | :148 | VERIFIED |  |
| 29 | gx_logo_driver.cpp | :813 | :813 | VERIFIED |  |
| 29 | gx_logo_driver.cpp | :927 | :934 | VERIFIED |  |
| 30 | gx_logo_clut.h | :141 | :164 | VERIFIED |  |
| 30 | gx_logo_driver.cpp | :828 | :828 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :131 | :131 | VERIFIED |  |
| 36 | gx_logo_clut.h | :67 | :90 | EXCEPTION | failing lines: 67 |
| 39 | gx_menu_driver.cpp | :209 | :209 | VERIFIED |  |
| 105 | gx_logo_clut.h | :51-64 | :51-87 | EXCEPTION | failing lines: 51,52,53,54,55,56,57,58,59,60,61,62,64 |

### `docs/p3-a3-rb-integration-1.md` (7 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 122 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 122 | gx_menu_driver.cpp | :215 | :215 | EXCEPTION | failing lines: 215 |
| 122 | gx_menu_driver.cpp | :221 | :221 | EXCEPTION | failing lines: 221 |
| 122 | gx_menu_driver.cpp | :222 | :222 | EXCEPTION | failing lines: 222 |
| 125 | gx_logo_clut.h | :51-64 | :51-87 | EXCEPTION | failing lines: 51,52,53,54,55,56,57,58,59,60,61,62,64 |
| 125 | gx_logo_clut.h | :249-250 | :272-273 | EXCEPTION | failing lines: 249,250 |
| 139 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |

### `docs/p3-a3-scenes-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 6 | gx_logo_clut.h | :51-64 | :51-87 | EXCEPTION | failing lines: 51,52,53,54,55,56,57,58,59,60,61,62,64 |
| 7 | gx_menu_driver.cpp | :98-135 | :98-135 | VERIFIED |  |
| 7 | gx_menu_driver.cpp | :213-232 | :213-232 | EXCEPTION | failing lines: 215,221,222,229 |

### `docs/p3-a3fix-absolutes-1.md` (14 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 11 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 13 | gx_logo_clut.h | :249-250 | :272-273 | EXCEPTION | failing lines: 249,250 |
| 13 | gx_logo_clut.h | :51 | :51 | EXCEPTION | failing lines: 51 |
| 13 | gx_logo_clut.h | :52-63 | :75-86 | EXCEPTION | failing lines: 52,53,54,55,56,57,58,59,60,61,62 |
| 13 | gx_logo_clut.h | :0 | :0 | OUT-OF-RANGE | spurious/mis-attributed |
| 14 | gx_logo_clut.h | :51-64 | :51-87 | EXCEPTION | failing lines: 51,52,53,54,55,56,57,58,59,60,61,62,64 |
| 15 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |
| 15 | gx_logo_driver.cpp | :920 | :927 | VERIFIED |  |
| 65 | gx_logo_driver.cpp | :1176-1177 | :1183-1184 | VERIFIED |  |
| 65 | gx_logo_driver.cpp | :1183-1184 | :1190-1191 | VERIFIED |  |
| 66 | gx_menu_driver.cpp | :350 | :367 | VERIFIED |  |
| 69 | gx_menu_driver.cpp | :397 | :414 | VERIFIED |  |
| 69 | gx_menu_driver.cpp | :436 | :454 | EXCEPTION | failing lines: 436 |
| 69 | gx_menu_driver.cpp | :443-446 | :461-464 | VERIFIED |  |

### `docs/p3-a3fix-arm-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 22 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |
| 22 | gx_logo_driver.cpp | :920 | :927 | VERIFIED |  |

### `docs/p3-a3fix-consolidate-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 30 | gx_menu_driver.cpp | :397 | :414 | VERIFIED |  |
| 63 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |

### `docs/p3-a3fix-intake-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 38 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 71 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |

### `docs/p3-a3fix-seat-brief-1.md` (16 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 40 | gx_menu_driver.cpp | :215 | :215 | EXCEPTION | failing lines: 215 |
| 40 | gx_menu_driver.cpp | :221 | :221 | EXCEPTION | failing lines: 221 |
| 40 | gx_menu_driver.cpp | :222 | :222 | EXCEPTION | failing lines: 222 |
| 40 | gx_menu_driver.cpp | :233 | :233 | EXCEPTION | failing lines: 233 |
| 41 | gx_menu_driver.cpp | :234 | :234 | EXCEPTION | failing lines: 234 |
| 42 | gx_menu_driver.cpp | :235 | :235 | EXCEPTION | failing lines: 235 |
| 44 | gx_logo_clut.h | :73 | :96 | EXCEPTION | failing lines: 73 |
| 57 | gx_logo_driver.cpp | :978 | :985 | VERIFIED |  |
| 57 | gx_logo_driver.cpp | :982 | :989 | VERIFIED |  |
| 95 | gx_logo_clut.h | :51-64 | :51-87 | EXCEPTION | failing lines: 51,52,53,54,55,56,57,58,59,60,61,62,64 |
| 97 | gx_logo_clut.h | :51 | :51 | EXCEPTION | failing lines: 51 |
| 97 | gx_logo_clut.h | :52-63 | :75-86 | EXCEPTION | failing lines: 52,53,54,55,56,57,58,59,60,61,62 |
| 98 | gx_logo_clut.h | :249-250 | :272-273 | EXCEPTION | failing lines: 249,250 |
| 104 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 113 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |
| 113 | gx_logo_driver.cpp | :920 | :927 | VERIFIED |  |

### `docs/p3-anchor-audit-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 101 | gx_logo_clut.h | :91 | :114 | EXCEPTION | failing lines: 91 |
| 101 | gx_logo_clut.h | :134 | :157 | VERIFIED |  |

### `docs/p3-anchor-audit-2.md` (9 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 37 | gx_logo_driver.cpp | :386 | :386 | VERIFIED |  |
| 37 | gx_logo_driver.cpp | :388 | :388 | VERIFIED |  |
| 38 | gx_logo_driver.cpp | :1441-1443 | :1448-1450 | VERIFIED |  |
| 38 | gx_logo_driver.cpp | :1635-1637 | :1642-1644 | VERIFIED |  |
| 38 | gx_logo_driver.cpp | :1635 | :1642 | VERIFIED |  |
| 123 | gx_logo_driver.cpp | :375-380 | :375-380 | VERIFIED |  |
| 181 | gx_logo_driver.cpp | :1124-1160 | :1131-1167 | VERIFIED |  |
| 181 | gx_logo_driver.cpp | :1271-1277 | :1278-1284 | VERIFIED |  |
| 181 | gx_logo_driver.cpp | :1287 | :1294 | VERIFIED |  |

### `docs/p3-anchor-audit-3.md` (21 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 26 | gx_logo_driver.cpp | :656 | :656 | BLANK | blank line(s) — content trivial |
| 26 | gx_logo_driver.cpp | :663 | :663 | VERIFIED |  |
| 27 | gx_logo_driver.cpp | :701-708 | :701-708 | VERIFIED |  |
| 27 | gx_logo_driver.cpp | :708-715 | :708-715 | VERIFIED |  |
| 74 | gx_logo_clut.h | :73-86 | :96-109 | EXCEPTION | failing lines: 73,74,75,76,77,78,79,80,81,82,84,85,86 |
| 74 | gx_logo_clut.h | :86 | :109 | EXCEPTION | failing lines: 86 |
| 80 | gx_menu_driver.cpp | :215 | :215 | EXCEPTION | failing lines: 215 |
| 80 | gx_menu_driver.cpp | :235 | :235 | EXCEPTION | failing lines: 235 |
| 99 | gx_logo_driver.cpp | :668-671 | :668-671 | VERIFIED |  |
| 100 | gx_logo_clut.h | :107-118 | :130-141 | EXCEPTION | failing lines: 107,108,109,110,111,112,113,114 |
| 100 | gx_logo_clut.h | :51-64 | :51-87 | EXCEPTION | failing lines: 51,52,53,54,55,56,57,58,59,60,61,62,64 |
| 100 | gx_logo_clut.h | :113-116 | :136-139 | EXCEPTION | failing lines: 113,114 |
| 124 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 124 | gx_menu_driver.cpp | :195 | :195 | VERIFIED |  |
| 124 | gx_menu_driver.cpp | :196 | :196 | VERIFIED |  |
| 124 | gx_menu_driver.cpp | :428 | :446 | VERIFIED |  |
| 124 | gx_menu_driver.cpp | :443-446 | :461-464 | VERIFIED |  |
| 124 | gx_menu_driver.cpp | :350-352 | :367-369 | VERIFIED |  |
| 142 | gx_logo_clut.h | :127 | :150 | BLANK | blank line(s) — content trivial |
| 142 | gx_logo_clut.h | :134-143 | :157-166 | VERIFIED |  |
| 153 | gx_logo_driver.cpp | :375-380 | :375-380 | VERIFIED |  |

### `docs/p3-armcards-reconcile-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 97 | gx_logo_driver.cpp | :1176-1177 | :1183-1184 | VERIFIED |  |
| 97 | gx_logo_driver.cpp | :1183-1184 | :1190-1191 | VERIFIED |  |

### `docs/p3-brandknob-intake-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 21 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |

### `docs/p3-canary-ladder-1.md` (11 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 44 | gx_menu_driver.cpp | :392 | :409 | VERIFIED |  |
| 44 | gx_menu_driver.cpp | :435 | :453 | VERIFIED |  |
| 44 | gx_menu_driver.cpp | :437 | :455 | VERIFIED |  |
| 44 | gx_menu_driver.cpp | :444 | :462 | VERIFIED |  |
| 44 | gx_menu_driver.cpp | :446 | :464 | VERIFIED |  |
| 44 | gx_menu_driver.cpp | :454 | :472 | ALREADY-POST-SHIFT | already post-a3fix era |
| 44 | gx_menu_driver.cpp | :461 | :479 | ALREADY-POST-SHIFT | already post-a3fix era |
| 47 | gx_menu_driver.cpp | :404 | :422 | VERIFIED |  |
| 47 | gx_menu_driver.cpp | :415 | :433 | VERIFIED |  |
| 50 | gx_menu_driver.cpp | :350 | :367 | VERIFIED |  |
| 50 | gx_menu_driver.cpp | :368 | :385 | VERIFIED |  |

### `docs/p3-closure-verify-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 89 | gx_logo_driver.cpp | :608 | :608 | VERIFIED |  |

### `docs/p3-e1-polarity-errata-1.md` (13 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 79 | gx_logo_clut.h | :51-64 | :51-87 | EXCEPTION | failing lines: 51,52,53,54,55,56,57,58,59,60,61,62,64 |
| 79 | gx_logo_clut.h | :64 | :87 | EXCEPTION | failing lines: 64 |
| 79 | gx_logo_clut.h | :84-85 | :107-108 | EXCEPTION | failing lines: 84,85 |
| 79 | gx_logo_clut.h | :165 | :188 | VERIFIED |  |
| 92 | gx_logo_clut.h | :116 | :139 | VERIFIED |  |
| 92 | gx_logo_clut.h | :125-130 | :148-153 | VERIFIED |  |
| 92 | gx_logo_clut.h | :139 | :162 | VERIFIED |  |
| 135 | gx_logo_driver.cpp | :828 | :828 | VERIFIED |  |
| 158 | gx_logo_clut.h | :73-89 | :96-112 | EXCEPTION | failing lines: 73,74,75,76,77,78,79,80,81,82,84,85,86,87,88,89 |
| 158 | gx_logo_clut.h | :89 | :112 | EXCEPTION | failing lines: 89 |
| 158 | gx_logo_clut.h | :117-118 | :140-141 | VERIFIED |  |
| 158 | gx_logo_clut.h | :157-168 | :180-191 | VERIFIED |  |
| 158 | gx_logo_clut.h | :157 | :180 | VERIFIED |  |

### `docs/p3-e1-shift-1.md` (14 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 10 | gx_logo_driver.cpp | :920-926 | :927-933 | VERIFIED |  |
| 10 | gx_logo_driver.cpp | :927 | :934 | VERIFIED |  |
| 10 | gx_logo_driver.cpp | :920 | :927 | VERIFIED |  |
| 16 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |
| 17 | gx_menu_driver.cpp | :350 | :367 | VERIFIED |  |
| 17 | gx_menu_driver.cpp | :397 | :414 | VERIFIED |  |
| 28 | gx_logo_driver.cpp | :920-926 | :927-933 | VERIFIED |  |
| 29 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 29 | gx_menu_driver.cpp | :367 | :384 | VERIFIED |  |
| 29 | gx_menu_driver.cpp | :414 | :432 | VERIFIED |  |
| 29 | gx_menu_driver.cpp | :436 | :454 | EXCEPTION | failing lines: 436 |
| 29 | gx_menu_driver.cpp | :454 | :472 | ALREADY-POST-SHIFT | already post-a3fix era |
| 29 | gx_menu_driver.cpp | :443-446 | :461-464 | VERIFIED |  |
| 29 | gx_menu_driver.cpp | :461-464 | :479-482 | ALREADY-POST-SHIFT | already post-a3fix era |

### `docs/p3-e1-witness-1.md` (15 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 57 | gx_logo_clut.h | :59-72 | :82-95 | EXCEPTION | failing lines: 59,60,61,62,64,66,67,68,69,70,71,72 |
| 57 | gx_logo_clut.h | :73-86 | :96-109 | EXCEPTION | failing lines: 73,74,75,76,77,78,79,80,81,82,84,85,86 |
| 97 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 97 | gx_menu_driver.cpp | :350 | :367 | VERIFIED |  |
| 97 | gx_menu_driver.cpp | :367 | :384 | VERIFIED |  |
| 97 | gx_menu_driver.cpp | :397 | :414 | VERIFIED |  |
| 97 | gx_menu_driver.cpp | :414 | :432 | VERIFIED |  |
| 97 | gx_menu_driver.cpp | :436 | :454 | EXCEPTION | failing lines: 436 |
| 97 | gx_menu_driver.cpp | :454 | :472 | ALREADY-POST-SHIFT | already post-a3fix era |
| 97 | gx_menu_driver.cpp | :443-446 | :461-464 | VERIFIED |  |
| 97 | gx_menu_driver.cpp | :461-464 | :479-482 | ALREADY-POST-SHIFT | already post-a3fix era |
| 99 | gx_logo_clut.h | :44-50 | :44-50 | EXCEPTION | failing lines: 50 |
| 99 | gx_logo_clut.h | :51-64 | :51-87 | EXCEPTION | failing lines: 51,52,53,54,55,56,57,58,59,60,61,62,64 |
| 99 | gx_logo_clut.h | :51 | :51 | EXCEPTION | failing lines: 51 |
| 99 | gx_logo_clut.h | :73 | :96 | EXCEPTION | failing lines: 73 |

### `docs/p3-eyeball-verify-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 118 | gx_logo_clut.h | :356 | :379 | ALREADY-POST-SHIFT | already post-a3fix era |

### `docs/p3-filemap-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 219 | gx_logo_driver.cpp | :16-21 | :16-21 | VERIFIED |  |
| 219 | gx_logo_driver.cpp | :90 | :90 | VERIFIED |  |
| 219 | gx_logo_driver.cpp | :663 | :663 | VERIFIED |  |

### `docs/p3-filemap-tail-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 13 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 14 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |
| 174 | gx_logo_driver.cpp | :90 | :90 | VERIFIED |  |

### `docs/p3-first-window-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 15 | gx_logo_driver.cpp | :388 | :388 | VERIFIED |  |
| 22 | gx_logo_driver.cpp | :1635-1637 | :1642-1644 | VERIFIED |  |

### `docs/p3-footage-reverify-1.md` (5 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 11 | gx_logo_driver.cpp | :413-424 | :413-424 | VERIFIED |  |
| 106 | gx_logo_clut.h | :73-76 | :96-99 | EXCEPTION | failing lines: 73,74,75,76 |
| 106 | gx_logo_clut.h | :173-175 | :196-198 | VERIFIED |  |
| 106 | gx_logo_clut.h | :56 | :79 | EXCEPTION | failing lines: 56 |
| 106 | gx_logo_clut.h | :127 | :150 | BLANK | blank line(s) — content trivial |

### `docs/p3-instrument-audit-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 41 | gx_logo_clut.h | :76 | :99 | EXCEPTION | failing lines: 76 |
| 41 | gx_logo_clut.h | :175 | :198 | VERIFIED |  |
| 41 | gx_logo_driver.cpp | :1546 | :1553 | VERIFIED |  |

### `docs/p3-instrument-audit-2.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 28 | gx_menu_driver.cpp | :70-73 | :70-73 | VERIFIED |  |
| 92 | gx_menu_driver.cpp | :73 | :73 | VERIFIED |  |

### `docs/p3-l7p4-refix-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 44 | gx_logo_clut.h | :116 | :139 | VERIFIED |  |
| 44 | gx_logo_clut.h | :125-130 | :148-153 | VERIFIED |  |
| 147 | gx_logo_clut.h | :134-143 | :157-166 | VERIFIED |  |

### `docs/p3-landplan-1.md` (12 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 24 | gx_logo_driver.cpp | :656 | :656 | BLANK | blank line(s) — content trivial |
| 24 | gx_logo_driver.cpp | :663 | :663 | VERIFIED |  |
| 24 | gx_logo_driver.cpp | :701-708 | :701-708 | VERIFIED |  |
| 24 | gx_logo_driver.cpp | :708-715 | :708-715 | VERIFIED |  |
| 24 | gx_logo_driver.cpp | :152 | :152 | VERIFIED |  |
| 24 | gx_logo_driver.cpp | :151 | :151 | VERIFIED |  |
| 50 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 50 | gx_menu_driver.cpp | :132 | :132 | VERIFIED |  |
| 50 | gx_menu_driver.cpp | :179-190 | :179-190 | VERIFIED |  |
| 50 | gx_menu_driver.cpp | :195 | :195 | VERIFIED |  |
| 50 | gx_menu_driver.cpp | :350 | :367 | VERIFIED |  |
| 50 | gx_menu_driver.cpp | :443-446 | :461-464 | VERIFIED |  |

### `docs/p3-menustrings-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 64 | gx_menu_driver.cpp | :263 | :263 | VERIFIED |  |

### `docs/p3-meter-ledger-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 186 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |

### `docs/p3-mkfix-card-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 98 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |

### `docs/p3-pinbump-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 106 | gx_logo_driver.cpp | :62 | :62 | VERIFIED |  |

### `docs/p3-pinbump-classr-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 114 | gx_logo_driver.cpp | :62 | :62 | VERIFIED |  |

### `docs/p3-post-v8-anchor-precheck-1.md` (12 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 30 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 31 | gx_menu_driver.cpp | :195 | :195 | VERIFIED |  |
| 31 | gx_menu_driver.cpp | :196 | :196 | VERIFIED |  |
| 32 | gx_menu_driver.cpp | :215 | :215 | EXCEPTION | failing lines: 215 |
| 33 | gx_menu_driver.cpp | :12 | :12 | VERIFIED |  |
| 36 | gx_logo_clut.h | :134 | :157 | VERIFIED |  |
| 94 | gx_logo_driver.cpp | :663 | :663 | VERIFIED |  |
| 95 | gx_logo_driver.cpp | :1187 | :1194 | VERIFIED |  |
| 95 | gx_logo_driver.cpp | :1422 | :1429 | VERIFIED |  |
| 96 | gx_logo_driver.cpp | :1201 | :1208 | VERIFIED |  |
| 97 | gx_logo_driver.cpp | :1711 | :1718 | VERIFIED |  |
| 98 | gx_logo_driver.cpp | :1762 | :1769 | VERIFIED |  |

### `docs/p3-rb-text-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 33 | gx_logo_clut.h | :91 | :114 | EXCEPTION | failing lines: 91 |
| 33 | gx_logo_clut.h | :51 | :51 | EXCEPTION | failing lines: 51 |
| 34 | gx_logo_clut.h | :134 | :157 | VERIFIED |  |

### `docs/p3-rbcd-plan-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 27 | gx_menu_driver.cpp | :41-70 | :41-70 | EXCEPTION | failing lines: 57 |
| 46 | gx_logo_clut.h | :100 | :123 | EXCEPTION | failing lines: 100 |
| 46 | gx_logo_clut.h | :104-106 | :127-129 | EXCEPTION | failing lines: 104,105,106 |

### `docs/p3-rd-seq-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 118 | gx_logo_driver.cpp | :495-507 | :495-507 | VERIFIED |  |

### `docs/p3-rd-tree-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 94 | gx_logo_driver.cpp | :375-380 | :375-380 | VERIFIED |  |

### `docs/p3-repin-425-2.md` (5 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 174 | gx_logo_driver.cpp | :49 | :49 | VERIFIED |  |
| 174 | gx_logo_driver.cpp | :54 | :54 | VERIFIED |  |
| 174 | gx_logo_driver.cpp | :55 | :55 | VERIFIED |  |
| 174 | gx_logo_driver.cpp | :98 | :98 | VERIFIED |  |
| 236 | gx_logo_driver.cpp | :49-98 | :49-98 | VERIFIED |  |

### `docs/p3-repin-426-6.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 162 | gx_logo_driver.cpp | :291 | :291 | VERIFIED |  |

### `docs/p3-repin-426-7-seat-stop-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 38 | gx_logo_driver.cpp | :19 | :19 | VERIFIED |  |

### `docs/p3-repin-426-8-seat-stop-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 65 | gx_logo_driver.cpp | :19 | :19 | VERIFIED |  |

### `docs/p3-repin-426-8.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 4 | gx_logo_driver.cpp | :19 | :19 | VERIFIED |  |

### `docs/p3-repin-426-9.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 61 | gx_logo_driver.cpp | :21 | :21 | VERIFIED |  |

### `docs/p3-repin-stop2-datum.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 12 | gx_logo_driver.cpp | :54 | :54 | VERIFIED |  |
| 12 | gx_logo_driver.cpp | :98 | :98 | VERIFIED |  |

### `docs/p3-rgb5a3-witness-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 21 | gx_logo_clut.h | :51-64 | :51-87 | EXCEPTION | failing lines: 51,52,53,54,55,56,57,58,59,60,61,62,64 |

### `docs/p3-seat4-consolidate-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 60 | gx_logo_driver.cpp | :393 | :393 | VERIFIED |  |

### `docs/p3-seq9-drawgap-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 47 | gx_logo_clut.h | :206 | :229 | VERIFIED |  |
| 47 | gx_logo_clut.h | :182-190 | :205-213 | VERIFIED |  |

### `docs/p3-seq9-era-draw-1.md` (10 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 77 | gx_logo_driver.cpp | :1255-1263 | :1262-1270 | VERIFIED |  |
| 85 | gx_logo_driver.cpp | :1120-1140 | :1127-1147 | VERIFIED |  |
| 115 | gx_logo_driver.cpp | :995-1010 | :1002-1017 | VERIFIED |  |
| 134 | gx_logo_driver.cpp | :1266-1271 | :1273-1278 | VERIFIED |  |
| 141 | gx_logo_driver.cpp | :1269 | :1276 | VERIFIED |  |
| 145 | gx_logo_driver.cpp | :1439-1444 | :1446-1451 | VERIFIED |  |
| 156 | gx_logo_driver.cpp | :991 | :998 | VERIFIED |  |
| 158 | gx_logo_driver.cpp | :1586-1597 | :1593-1604 | VERIFIED |  |
| 193 | gx_logo_driver.cpp | :1131-1178 | :1138-1185 | VERIFIED |  |
| 203 | gx_logo_driver.cpp | :1544 | :1551 | VERIFIED |  |

### `docs/p3-supply-gap-1.md` (6 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 56 | gx_logo_driver.cpp | :199 | :199 | VERIFIED |  |
| 56 | gx_logo_driver.cpp | :311 | :311 | VERIFIED |  |
| 56 | gx_logo_driver.cpp | :26 | :26 | VERIFIED |  |
| 84 | gx_menu_driver.cpp | :53-70 | :53-70 | EXCEPTION | failing lines: 57 |
| 86 | gx_menu_driver.cpp | :87 | :87 | VERIFIED |  |
| 86 | gx_menu_driver.cpp | :90 | :90 | VERIFIED |  |

### `docs/p3-swapin-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 93 | gx_menu_driver.cpp | :11-12 | :11-12 | VERIFIED |  |

### `docs/p3-sync-draft-1.md` (6 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 40 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |
| 41 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 41 | gx_menu_driver.cpp | :350 | :367 | VERIFIED |  |
| 41 | gx_menu_driver.cpp | :454 | :472 | ALREADY-POST-SHIFT | already post-a3fix era |
| 41 | gx_menu_driver.cpp | :367 | :384 | VERIFIED |  |
| 41 | gx_menu_driver.cpp | :369 | :386 | VERIFIED |  |

### `docs/p3-synth-epi-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 121 | gx_logo_clut.h | :133 | :156 | VERIFIED |  |

### `docs/p3-synth-title-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 43 | gx_logo_clut.h | :133 | :156 | VERIFIED |  |

### `docs/p3-t23-intake-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 60 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |

### `docs/p3-t4-presheet-1.md` (4 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 171 | gx_logo_driver.cpp | :627-654 | :627-654 | VERIFIED |  |
| 176 | gx_logo_driver.cpp | :656 | :656 | BLANK | blank line(s) — content trivial |
| 197 | gx_logo_driver.cpp | :1170-1172 | :1177-1179 | VERIFIED |  |
| 249 | gx_logo_driver.cpp | :1168-1173 | :1175-1180 | VERIFIED |  |

### `docs/p3-t45-errata-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 21 | gx_logo_clut.h | :57 | :80 | EXCEPTION | failing lines: 57 |
| 54 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |

### `docs/p3-t45-intake-1.md` (4 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 29 | gx_logo_driver.cpp | :627 | :627 | VERIFIED |  |
| 29 | gx_logo_driver.cpp | :663 | :663 | VERIFIED |  |
| 29 | gx_logo_driver.cpp | :495 | :495 | VERIFIED |  |
| 29 | gx_logo_driver.cpp | :90 | :90 | VERIFIED |  |

### `docs/p3-t45-post-land-recheck-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 50 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |

### `docs/p3-t45-postland-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 67 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |

### `docs/p3-t4b-presheet-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 185 | gx_logo_driver.cpp | :495-507 | :495-507 | VERIFIED |  |

### `docs/p3-t5-census-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 114 | gx_logo_driver.cpp | :90 | :90 | VERIFIED |  |

### `docs/p3-t5-presheet-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 63 | gx_logo_driver.cpp | :1176-1177 | :1183-1184 | VERIFIED |  |
| 99 | gx_menu_driver.cpp | :73 | :73 | VERIFIED |  |

### `docs/p3-t6-presheet-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 17 | gx_logo_driver.cpp | :85-95 | :85-95 | VERIFIED |  |
| 107 | gx_logo_driver.cpp | :90 | :90 | VERIFIED |  |

### `docs/p3-t78-intake-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 58 | gx_logo_driver.cpp | :495-507 | :495-507 | VERIFIED |  |

### `docs/p3-t78-postland-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 152 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |

### `docs/p3-t78-readjudicate-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 151 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |

### `docs/p3-t8-presheet-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 181 | gx_logo_driver.cpp | :495-507 | :495-507 | VERIFIED |  |

### `docs/p3-t9b-arm-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 64 | gx_logo_driver.cpp | :161-163 | :161-163 | VERIFIED |  |
| 64 | gx_logo_driver.cpp | :28 | :28 | VERIFIED |  |

### `docs/p3-t9b-reanchor-1.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 156 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |

### `docs/p3-t9c-staleness-1.md` (4 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 33 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |
| 33 | gx_menu_driver.cpp | :350 | :367 | VERIFIED |  |
| 33 | gx_menu_driver.cpp | :454 | :472 | ALREADY-POST-SHIFT | already post-a3fix era |
| 33 | gx_menu_driver.cpp | :436 | :454 | EXCEPTION | failing lines: 436 |

### `docs/p3-title-census-1.md` (2 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 91 | gx_logo_driver.cpp | :656 | :656 | BLANK | blank line(s) — content trivial |
| 91 | gx_logo_driver.cpp | :701-708 | :701-708 | VERIFIED |  |

### `docs/p3-title-supply-1.md` (3 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 137 | gx_logo_driver.cpp | :656 | :656 | BLANK | blank line(s) — content trivial |
| 137 | gx_logo_driver.cpp | :708-717 | :708-717 | VERIFIED |  |
| 137 | gx_logo_driver.cpp | :741-743 | :741-743 | VERIFIED |  |

### `docs/p3-wake-cards-45-1.md` (4 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 109 | gx_logo_driver.cpp | :1194 | :1201 | VERIFIED |  |
| 109 | gx_logo_driver.cpp | :1227 | :1234 | VERIFIED |  |
| 109 | gx_logo_driver.cpp | :1429 | :1436 | VERIFIED |  |
| 151 | gx_logo_driver.cpp | :90 | :90 | VERIFIED |  |

### `docs/p3-wake-cards-8-13.md` (1 cite)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 143 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |

### `docs/p3-wake-pack-1.md` (12 cites)

| Doc line | File | Cited-line pre | Expected post | Status | Note |
|---|---|---|---|---|---|
| 103 | gx_menu_driver.cpp | :215 | :215 | EXCEPTION | failing lines: 215 |
| 103 | gx_menu_driver.cpp | :221 | :221 | EXCEPTION | failing lines: 221 |
| 103 | gx_menu_driver.cpp | :222 | :222 | EXCEPTION | failing lines: 222 |
| 103 | gx_menu_driver.cpp | :233 | :233 | EXCEPTION | failing lines: 233 |
| 104 | gx_menu_driver.cpp | :234 | :234 | EXCEPTION | failing lines: 234 |
| 105 | gx_menu_driver.cpp | :235 | :235 | EXCEPTION | failing lines: 235 |
| 107 | gx_logo_clut.h | :73 | :96 | EXCEPTION | failing lines: 73 |
| 120 | gx_logo_driver.cpp | :978 | :985 | VERIFIED |  |
| 120 | gx_logo_driver.cpp | :982 | :989 | VERIFIED |  |
| 263 | gx_logo_driver.cpp | :919 | :919 | VERIFIED |  |
| 295 | gx_logo_driver.cpp | :663 | :663 | VERIFIED |  |
| 435 | gx_menu_driver.cpp | :57 | :57 | EXCEPTION | failing lines: 57 |

## 4. Disposition

- **Downstream retype rows (EXCEPTIONS to fix in the named docs):** the clut.h 51-114 cites in §3 must be re-anchored using the corrected map (§1), NOT the task's +23 rule. The menu content-changed cites (:57, :215, :221, :222, :233, :234, :235, :436) need needle-string re-anchors (the cite position is right; the needle is stale).
- **NOT-YET (not done here, flagged for the seat):** no doc was edited by this lane — this census is read-only measurement. Retype is the downstream lane's job (rc/t2/t3/bk/t6a chains first).
- **Seat-lane docs** (a3fix-*, a3-*, e1-shift-1, e1-witness-1, e1-polarity-errata-1, canary-ladder-1, anchor-audit-*) are zone-describing docs, not downstream retype rows — their exceptions are era mismatch or seat-lane zone-describing cites, not stale downstream needles.
- **Corrected clut.h map** (§1) is the authoritative reference for the seat; do NOT retype the clut.h 51-114 cites with the +23 rule.

*Claims==stat: docs/p3-fullshift-census-1.md (1 file)*
