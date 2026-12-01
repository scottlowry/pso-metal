# P3-A3-FIX-1 — RGB5A3 correction branch PRE-TYPED: corrected-law diffs + all 34 rc-retype anchors recomputed vs witness consensus (zero-build, 2026-11-30)

**⚠ APPLY ONLY ON OWNER CONVICTION OF LANDED RGB5A3 POLARITY.** This doc is the
decision-conditional pre-type for the correction branch declared by
`docs/p3-rgb5a3-witness-1.md` §5: if Scott's footage convicts the landed
`gxh_rgb5a3_rgba8` sign-bit polarity, ONE seat event types everything here with zero
discovery; if footage vindicates landed, this doc is shelved with no cost. Until the
owner rules, the gate law stays LANDED (witness §6) and rc-retype §2/§3 remains the
R-c blueprint. HEAD `74af6c0` verified same-turn; submodule `external/pso-decomp`
READ-ONLY @`6b38b53837` untouched. Landed fn re-read `git show HEAD:host/gx/dl/gx_logo_clut.h`
same-turn: `gxh_rgb5a3_rgba8` still @:51-64 (byte-identical to witness §2 quote — no
post-v5 line drift on this fn at HEAD; all cites below re-anchored at `74af6c0`).
`docs/p3-a3-impact-1.md` ABSENT — callsite census derived by grep this turn (§4).

**Mirror cross-check (this turn, stdlib python on untouched local_assets bytes,
path-class + hashes only):** the correction mirror reproduces ALL THREE witness bank
proofs EXACTLY — landed `5430FC251C0E5F40` 93/163/245 (method validation), ext-order+
floor `C9EA0308B3E522F4` 187/69/244, ext-consensus **`40A37C89BD9DC619` 187/69/245**.
**Pinned scaling variant = V-BITREP (ext-consensus, witness §2 H: `Convert4To8=(v<<4)|v`,
`Convert5To8=(v<<3)|(v>>2)`, `Convert3To8=(v<<5)|(v<<2)|(v>>1)`)** — that is what the
unanimous witness set demands (witness §2/§3: both repo-side floor laws are ±1 vs
consensus on 5-bit and 3-bit-α rows). V-FLOOR is retained below as the fallback minimal-
diff variant; where its anchors differ from V-BITREP they are listed in the same row.

**[post-v5] same-file addendum (re-verify at commit step, HEAD `d72747a`):** wave moved
mid-lane — `38e8b9e` v5 step-1 re-anchored `gx_logo_driver.cpp` only in the
`:1059→:1133`/`:1069→:1143` region (below every cite used here) and `9153ebc` detached
the gitlink to `8369a016f`. `git diff 74af6c0..HEAD` on `gx_logo_clut.h`,
`gx_menu_driver.cpp`, `gx_menu_dl.h` = EMPTY, so every §1/§4 line cite (:51-64, :249-250,
:813/:828/:927, :215/:221/:222/:233-235/:436/:131) re-verified byte-identical at HEAD
this step. No NEW era reads were made; @`6b38b53837` pin cites are inherited verbatim
from rc-retype/witness and their values are era-independent (host-side decode mirrors).

## 1. Correction diff — `host/gx/dl/gx_logo_clut.h:51-64` (branch swap + scaling)

Three edits, all inside this header; every consumer (tlut fmt==2, CI4 menu expand,
signboard CI8 path) flows automatically. The CMPR le5a3 canary MUST keep the OLD body
(§1c) or today's accepted U2/U3 wrongness numerics silently re-base.

**1a. Snapshot the current body (new fn, inserted above, VERBATIM from :52-63 today):**

```c
/* OLD-POLARITY SNAPSHOT (p3-a3-fix-1): the landed pre-correction unpacker, kept
 * verbatim so the planted CMPR le5a3 canary reproduces its owner-footage-convicted
 * numerics (R-dom 2857 / R:B 8.29, seq9 §7) byte-identically across the flip. */
static inline void gxh_rgb5a3_rgba8_oldpol(unsigned short v, unsigned char rgba[4]) {
    /* body = current :52-63, unchanged */
}
```

**1b. Replace `gxh_rgb5a3_rgba8` body — PINNED V-BITREP (consensus):**

```c
static inline void gxh_rgb5a3_rgba8(unsigned short v, unsigned char rgba[4]) {
    if (v & 0x8000) {                                          /* 1RRRRRGGGGGBBBBB: RGB555 opaque */
        rgba[0] = (unsigned char)((((v >> 10) & 0x1F) << 3) | (((v >> 10) & 0x1F) >> 2));
        rgba[1] = (unsigned char)((((v >> 5) & 0x1F) << 3) | (((v >> 5) & 0x1F) >> 2));
        rgba[2] = (unsigned char)(((v & 0x1F) << 3) | ((v & 0x1F) >> 2));
        rgba[3] = 255;
    } else {                                                   /* 0AAARRRRGGGGBBBB: RGBA444 */
        unsigned a = (v >> 12) & 7;
        rgba[0] = (unsigned char)((((v >> 8) & 0xF) << 4) | ((v >> 8) & 0xF));
        rgba[1] = (unsigned char)((((v >> 4) & 0xF) << 4) | ((v >> 4) & 0xF));
        rgba[2] = (unsigned char)(((v & 0xF) << 4) | (v & 0xF));
        rgba[3] = (unsigned char)((a << 5) | (a << 2) | (a >> 1));
    }
}
```

**Fallback V-FLOOR (ext-order + floor — exact retype-revert of rc-slice §1a):**

```c
static inline void gxh_rgb5a3_rgba8(unsigned short v, unsigned char rgba[4]) {
    if (v & 0x8000) {
        rgba[0] = (unsigned char)(((v >> 10) & 0x1F) * 255 / 31);
        rgba[1] = (unsigned char)(((v >> 5) & 0x1F) * 255 / 31);
        rgba[2] = (unsigned char)((v & 0x1F) * 255 / 31);
        rgba[3] = 255;
    } else {
        unsigned a = (v >> 12) & 7;
        rgba[0] = (unsigned char)(((v >> 8) & 0xF) * 17);
        rgba[1] = (unsigned char)(((v >> 4) & 0xF) * 17);
        rgba[2] = (unsigned char)((v & 0xF) * 17);
        rgba[3] = (unsigned char)(a == 0 ? 0 : a * 255 / 7);
    }
}
```

**1c. Canary pin (2 lines):** `gx_logo_clut.h:249-250` (`gxh_cmpr_block_rgba8_le5a3_canary`
endpoint calls) retarget `gxh_rgb5a3_rgba8_oldpol` — the planted old-law must stay the
LAW THAT WAS ACTUALLY LANDED, per the CMPRBE precedent. Also refresh `:44-50` and
`:113-115` doc-comments (order now: bit15=1 RGB555). `gxh_rgb565_rgba8` untouched
(CMPR untouched by design — the sign bit never branches there, `:66-69`).

## 2. Full recomputed anchor tables (all 34 rc-retype slots + propagation; machine-counted)

Method (validated this turn by reproducing every landed value): GVPL bank entries =
`hyouji_a.gvp` payload @0x10 BE-u16 ×256; page = `sinbd.gvr` payload @0x10 through
`gxh_pal8_clut_expand_ti8x4` (w=h=256, tw=32, clut.h:134-143) row-major RGBA8 fnv1a64;
box = top-left 96×96 crop of that page decode.

### 2a. rc-retype §2 anchors (8 slots): landed-law (today) → **V-BITREP (pinned)** (V-floor)

| anchor | landed (rc-retype, dies) | V-BITREP pinned | V-floor |
|---|---|---|---|
| bank RGBA8 fnv | `5430FC251C0E5F40` | **`40A37C89BD9DC619`** | `C9EA0308B3E522F4` |
| 96×96 box fnv | `75E6E1F3C5B61E26` | **`8A580ADF570EF35B`** | `34A90D91CE9B171B` |
| 256² page fnv | `3FEBC95CA3096AB4` | **`A88C5A36FCE92E31`** | `924D6BE10A84FFE4` |
| pal[0] `0xFFFF` | (255,255,255,255) | UNCHANGED | UNCHANGED |
| pal[255] `0x8000` | (0,0,0,0) | **(0,0,0,255)** | (0,0,0,255) |
| opaque entries | 93 | **187** | 187 |
| alpha<255 entries | 163 | **69** | 69 |
| distinct RGBA | 245 | **245 UNCHANGED** | 244 |

V-BITREP: 32 of 34 slots move (6 in §2a: pal[0]+distinct hold; 26 in §2b: all 13 RGB +
all 13 α). V-floor: 33/1 (only pal[0] holds) — floor is the exact rc-slice §1a/§5 revert.
Raw-bytes census rows and tile-index fnvs (TL…BR + box `07D11B37ABDE67B6`) stay
decode-independent: CARRIED (rc-retype §2). Datum §3 carry cell C1 (52,312)→texel(2,2)
idx1 `0x0078`: PACK `0x0018C5FF` → **`0x00778800`** (0,119,136,0), both variants.
Chrome-page two-source CHECK: `3FEBC95CA3096AB4` → **`A88C5A36FCE92E31`** (V-floor:
`924D6BE10A84FFE4` — resurrects the seq9 §7 recorded row verbatim).

### 2b. rc-retype §3 — 13 G-cell wants (all 13 RGB + 13 α move)

| cell | bank val | landed (dies) | **V-BITREP RGB / α** | V-floor α |
|---|---|---|---|---|
| G-C1 (16,16) | `0x6011` | (197,0,139)/255 | **(0,17,17)/219** | 218 |
| G-C2 (80,16) | `0x60EF` | (197,57,123)/255 | **(0,238,255)/219** | 218 |
| G-C3 (16,80) | `0xCEF7` | (238,255,119)/145 | **(156,189,189)/255** | 255 |
| G-C4 (80,80) | `0x0078` | (0,24,197)/255 | **(0,119,136)/0** | 0 |
| G-C5 (48,16) | `0x5033` | (164,8,156)/255 | **(0,51,51)/182** | 182 |
| G-C6 (48,80) | `0x6011` | (197,0,139)/255 | **(0,17,17)/219** | 218 |
| G-C7 (16,48) | `0xCEF7` | (238,255,119)/145 | **(156,189,189)/255** | 255 |
| G-C8 (80,48) | `0x0078` | (0,24,197)/255 | **(0,119,136)/0** | 0 |
| G-C9 (48,48) | `0x0078` | (0,24,197)/255 | **(0,119,136)/0** | 0 |
| G-C10 (40,16) | `0x5033` | (164,8,156)/255 | **(0,51,51)/182** | 182 |
| G-D11/D12/D13 | `0x0078` | (0,24,197)/255 | **(0,119,136)/0** | 0 |

Canary teeth re-verified on the new table: CA-R1 G-C1 (0,17,17)≠G-C2 (0,238,255) ✓;
CA-R2 G-C5 (0,51,51)≠G-C7 (156,189,189) ✓. (V-BITREP RGB column ≡ rc-slice §1a DEAD
sheet values; only the six a3∈{6} α cells move 218→219 vs that dead table.)

### 2c. Font bank (menu side, `b256_menutext01_e.GVP` 16 entries fmt-2, same fn) + landed T-cells

| idx | val | landed | **V-BITREP** | V-floor α |
|---|---|---|---|---|
| 0 | `0xFFFF` | (255,255,255,255) | UNCHANGED | = |
| 1 | `0x0000` | (0,0,0,255) | **(0,0,0,0)** | = |
| 2 | `0x5000` | (164,0,0,255) | **(0,0,0,182)** | = |
| 3 | `0x7BBB` | (246,238,222,255) | **(187,187,187,255)** | = |
| 4-15 | (rest) | see note | all move except `0x8000`-entry15 (0,0,0,255)=floor | — |

Landed-code moves (all re-derived this turn): `gx_menu_driver.cpp:215/:221/:222` T1/T7/T8
cream `PACK(246,238,222,255)` → `PACK(187,187,187,255)` (0xF6EEDEFF→**0xBBBBBBFF**);
`g_want` T2-T6 idx0 `PACK(255,255,255,255)` UNCHANGED; CA-7 trio `:233-235`:
cream→`PACK(187,187,187,255)`, black idx1 `PACK(0,0,0,255)`→`PACK(0,0,0,0)`, red idx2
`PACK(164,0,0,255)`→`PACK(0,0,0,182)` (0xA40000FF→**0x000000B6**). CHECK :436 wording
moves 8→"8 T cells (3 gray stems + 5 white)". rd-tree §3 8-T-cell carry: 3×cream→
0xBBBBBBFF, red→0x000000B6, 4×white unchanged (machine-count: 4 of 8 carry rows move).
R-a carries (cap white, interior black, clear 3,7,11): UNMOVED — CHECK :436 itself scopes
only the 8 T cells on RGB5A3 decode; clear is glClear (decode-independent).

### 2d. t2/supply palette legs — ZERO a3-dependent values (verified by read + grep)

T2 presheet §3.2 records GVRT fmt words WITHOUT decode ("fmt RECORDED, no decode", §5
bytes-discovery); T2-S1/S2 receipts are archive-level (fnv over raw bytes, walk end).
Supply sheet §2 format law enumerates codes (CI8/CI4/CMPR), never decodes. Both sheets:
no numeric leg moves. Their only coupling is downstream: real `Title_eng` entries bound
under a fmt-2 TLUT would route through the corrected fn at draw — a ROUTING consumer
consequence, already gated by census stop-2, not a value in these docs.

## 3. Per-callsite census (grep-derived this turn; `p3-a3-impact-1.md` absent)

`gxh_rgb5a3_rgba8` direct: clut.h:116 (fmt==2 in `gxh_tlut_rgba8`) + clut.h:249-250
(le5a3 canary — pinned oldpol §1c). `gxh_tlut_rgba8`: clut.h:125 (`expand_lut`) →
`gx_logo_driver.cpp:813` (L7-T1/C1E palette probe), :927 (L7-P4 flat canary); clut.h:141
(`expand_ti8x4`) → `gx_logo_driver.cpp:828` (signboard expand); `gx_menu_dl.h:237`
(CI4 TI8x8 expand) → `gx_menu_driver.cpp:131` (fmt-2 font page). Consumer gates: logo L7
legs, menu R-b readback, rc-retype/rc-prep/rb-tree anchor tables (docs), T2/supply (none, §2d).

### 4. Gate deltas — MOVES (old→new, machine-counted: 32 anchor slots §2a+§2b, 6 menu PACK lines §2c, 4 rb-tree carry rows, 1 rc-prep §4 cite, 2 seq9 §7 rows, 3 printed-fnv rows)

| item | old | new (V-BITREP) | note |
|---|---|---|---|
| rc-retype §2/§3 all anchors | §2a/§2b landed column | this doc | rc-retype SEAT-READY flag transfers HERE |
| menu `g_want`/`g_ca7_want` | §2c column | §2c | suite values-only edit, leg count 13/13 UNCHANGED |
| rb-tree §3 T-cell carry | §2c | §2c | 4 rows move |
| rc-prep §4 two-source page cite | `3FEBC95CA3096AB4` | `A88C5A36FCE92E31` | |
| seq9 §7 "chrome decoded fnv" | `924D6BE10A84FFE4` | `A88C5A36FCE92E31` | V-floor: row self-vindicates |
| seq9 §7 forward recipe-sha rows | — | re-pin at fix commit | |
| logo L7-P1..P3 printed runtime-self fnvs | era-chain palette fnv, readback region fnv | move | verdicts GREEN — runtime-computed reference, zero compiled-in expected (checked :822-826, :904-908) |
| L7-P4 coherence metrics | 0.0804/0.1599-class | re-measure | verdict expected stable; STOP-3 |

STAYS (with reason): **composite c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb/18011 B, capture d5ede9bb…/29799 B, canvas 0da56e92…/12082 B — UNMOVED**: truth CMPR path calls only `gxh_rgb565_rgba8` (clut.h:193-194, zero `gxh_rgb5a3_rgba8` callsites — grep-enumerated above); le5a3/swapfield canaries keep pinned old-polarity bodies (§1a/1c) so L9-U2 (0.29% white / R-dom 2857) and L9-U3 (R:B 8.29) reproduce verbatim; L9-C2/G1/S1/F1 + L8-P3/4 CMPR/frames-path unchanged; frames 24/24 + exit 37/37, logo suite leg counts, prs 16/16 (PRS untouched), geometry/walk/structure (rc-slice §1b/1c/3/4/6, tile-index fnvs incl. `07D11B37ABDE67B6`), supply goldens `sinbd 580CC3F5451A3EDC`/`hyouji_a 7818A36ACF96C1EB`/`font BD4DD1C8E5D4569E` (input bytes), raw-bytes census rows, waiver pin `d4382fcd0659357f`, submodule gitlink, hg3 64/64 + ladder 62/62 + walk 26/26 + input 17/17, AV-1 10/10 + fixture 13/13 (synthetic = fmt-3 carrier, never rgb5a3), T2/T3/T4/T5 sheets (§2d), L7-T1/C1E/C2E verdicts (guarded `clut_genuine ||`).

## 5. Canaries (GC-CMPR-endpoint-law precedent — planted old law must FAIL)

CA-A3-1 (new, logo suite): decode the 256-entry `hyouji_a` bank through
`gxh_rgb5a3_rgba8_oldpol` → bank fnv MUST print `5430FC251C0E5F40` and the leg asserts
`≠ 40A37C89BD9DC619` (old decoder convicted; teeth: landed signature stats 93/163/245
vs corrected 187/69/245). CA-A3-2 (menu rb canary child, `RB_CANARY_MAX` 11→12 if fix
precedes R-c else reuse slot): T1 cell via oldpol reproduces `0xF6EEDEFF` — leg asserts
≠ new want `0xBBBBBBFF` (REJECTED verdict printed, U3 grammar). CA-A3-3 (implicit,
free): the retained le5a3 CMPR canary now doubles as old-polarity witness on endpoints;
its rejection numbers are the pin that §1c held them — any drift = canary-pin failure.

## 6. Preview/eyeball pair plan (pre-commit, zero-build, deterministic, OUTDIR outside repo)

`OUTDIR=/tmp/a3_pair` (machine-local, never committed). Stdlib-only python (zlib+struct
PNG writer, filter-0 scanlines, no timestamps): same-element renders under BOTH laws —
(1) signboard 256² page (V5-validated mirror above), (2) 96×96 box @4× nearest,
(3) bank swatch strip: 16 font entries × {landed, V-BITREP} columns, (4) side-by-side
composite of (1) with the 5 discriminator cells boxed (G-C1 magenta-vs-teal, G-C3
olive-vs-pale-blue, G-C4 red-vs-transparent, T1 cream-vs-gray, pal[255] hole-vs-black).
Input = untouched local_assets bytes; byte-deterministic (sha256 stable across runs).
Scott judges cell chroma against console footage BEFORE the seat event; ambiguous ⇒
no seat (stop-2). No repo build, no launch.

## 7. Events + stop-conditions

Events target **2**: **E1** seat types §1 (clut.h) + §2c (menu driver) + §5 canaries +
anchor retype commit; **E2** run.sh suite green + L7-P4 re-measure + preview pair regen.
Cap 3 (one fix retry). STOP: (1) mirror fails to reproduce `40A37C89BD9DC619` at seat ⇒
sheet-vs-seat derivation break; (2) owner footage/pair-render ambiguous ⇒ no conviction,
doc stays shelved, landed law keeps gate; (3) L7-P4 canary margin flips ⇒ structural
consequence beyond polarity, escalate; (4) ANY of the §4 STAYS row hashes move ⇒ §1c
canary pin failed, revert; (5) R-c already typed with landed wants ⇒ anchor swap rides
ONE commit, no second event; (6) new shared line outside §1/§2c files needed ⇒ stop,
re-plan (rc-prep §7.14 grammar).

## 8. Tonight's landplan serialization if this fires mid-queue

Queue order (anchor-audit-3 GO list): fix ⇒ **R-c ⇒ T2 ⇒ T3/T4/T5**, rb-tree §3 propagation
inline. R-c: MUST consume THIS doc's §2 tables in place of rc-retype §2/§3 (rc-retype's
SEAT-READY flag is superseded on conviction; rb-tree §3 "13 G-cells carried" row + 4
T-cell rows retype here; rc-prep §4 page-fnv cite per §4 table). Ordering hazard: fix
BEFORE R-c = 2 events total; fix AFTER R-c lands = +1 seat event to retype the 26 G-cell
wants + CHECK teeth already compiled — prefer hoisting fix directly in front of R-c.
T2/T3/T4/T5: decode-independent (§2d), order-free, no re-anchor. seq9 §7 living-doc rows:
append-only errata (two rows, §4). Composite family + CMPR pins: unaffected regardless
of slot. No zero-pin-move promise breaks (c5dbc75d family untouched, §4).

Discipline: zero builds/launches; stdlib python on untouched local_assets bytes,
path-class + hashes only, bytes never committed; disc paths never printed; submodule
object-level @`6b38b53837`, checkout untouched; no host file edited; HEAD `74af6c0`
same-turn; no -A/amend/push, no kanban; own-path add exactly this file.
*Claims==stat: docs/p3-a3-fix-1.md*

## ERRATA (2026-11-30, L7P4-refix authority)

Authority: `docs/p3-l7p4-refix-1.md` §6 (intake-row fold, exact §7:221–222) + §8 (cite-line
flag). Append-only — originals stand verbatim. **This sheet remains the a3-fix seat
authority; NO other change.**

1. **RESTATED — §4 STOP-3 row (original :192, "L7-P4 coherence metrics | 0.0804/0.1599-class
   | re-measure | verdict expected stable; STOP-3").** L7-P4 re-measure resolved:
   **STABLE — STOP-3 NO-FIRE** (l7p4-refix §6: "verdict STABLE under the instrument metric;
   STOP-3 does not fire — a proxy-space margin flip has no gate consequence"). **E2 predicted
   L7-P4 print under committed V-bitrep: TI 0.2625 / CANARY 0.6851** (l7p4-refix §6; 4-dp
   agreement expected, deviation >0.005 on either leg ⇒ l7p4-refix stop-1 arms its §4
   fallback; c_flat <0.500 or c_ti ≥0.500 under committed decoder ⇒ STOP-3 grammar fires).
2. **CITE-LINE CORRECTION (same row :192, old column).** "0.0804/0.1599-class" are **L8-P4**
   values cited for the L7-P4 row (l7p4-refix §8); the row's re-measure call is still
   discharged by item 1 — no re-derivation owed here.

Machine-listed touched rows (originals untouched, annotate-only): :192 restated + cite-line
note = **1 row**. Append-only; zero builds; HEAD `dd0cf23` same-turn; no -A/amend/push; no
kanban; Scott Lowry identity.
*Claims==stat: docs/p3-a3-fix-1.md (ERRATA append)*
