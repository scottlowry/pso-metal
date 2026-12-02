# P3-OLDPOL-SWITCH-1 — pre-type: the OLD-law render switch (EPHEMERAL seat-event card)

**Status: PARTIAL — docs-only, ZERO-BUILD.** Intake HEAD `41a13c1` (re-resolved same-turn at write AND commit step; R-c seat in flight with uncommitted sibling edits to `host/gx/dl/gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh` — never read, never staged). Submodule gitlink `8369a016f` ls-tree same-turn, checkout untouched. Committed reads only (`git show HEAD:`); working tree NEVER read as source. Disc paths never printed; local_assets path-class only. Scott Lowry identity. No -A/amend/push/kanban/builds.

**Unread / not-verified (named, per cap-wrap):** the full body of `gx_logo_driver.cpp` is NOT read (only the fmt-2 region, the named gates, main() entry, dump hook, final return — 42 naive CHECKs not individually enumerated); the full body of `gx_menu_driver.cpp` is read to :470 but the two-source memcmp CHECKs (:423-446) are not line-by-line re-quoted; §4 (T6a) of `docs/p3-wake-cards-45-1.md` is only partially read. Everything else is read in full this turn.

*Claims==stat: docs/p3-oldpol-switch-1.md*

---

## 0. Why this card exists (the one-paragraph trigger)

`docs/p3-pair-render-1.md` (f3fef5e + §9 errata 6dc785e, both ancestor-YES same-turn) discharged its stop-condition 1 — the flip provably moves pixels (menu bank idx0 invariant; 15/16 differ; T1/T7/T8 stems 246,238,222,255 → 187,187,187,255; CA-7 trio dA=-255; sinbd 255/256) — but the **OLD-law LEFT pane is NOT-RENDERABLE-AT-HEAD**: preview.sh has no old-law switch; the pre-flip law (`gxh_rgb5a3_rgba8_oldpol`, gx_logo_clut.h:59-71) is consumed only by the planted canaries (`gxh_cmpr_block_rgba8_le5a3_canary` + menu case 8); a pre-flip whole-element PNG would need a build of the pre-flip tree. 6dc785e §9 marks the OLD-law whole-element PNG leg as a **build-gated SEAT-TIME-DUE leg** — this card pre-types the minimal seat-event that closes it, giving Scott a true side-by-side (left = OLD-law PNG, right = NEW-law PNG, same invocation grammar).

**Non-duplication:** the pair-render doc owns the discriminator table (§5), the NEW-law invocations (§3), the layout spec (§4) and the stop conditions (§6) — this card does NOT re-type or re-derive those; it only types the OLD-law switch, its guard, its seat-event budget and its verification rows (cross-cited, not re-derived).

## 1. The flip, one paragraph (cross-cited from f3fef5e §1/§2 — do NOT re-derive)

E1 @ `3f453c7` flipped `gxh_rgb5a3_rgba8` (gx_logo_clut.h:73-87) from pre-flip polarity (bit15=1 → RGBA444 / bit15=0 → opaque RGB555, floor division ×17/×255/31/×255/7) to V-bitrep (bit15=1 → opaque RGB555 bit-replication `(v<<3)|(v>>2)` / bit15=0 → RGBA444 bit-replication `(v<<4)|v`, alpha `(a<<5)|(a<<2)|(a>>1)`). The pre-flip body is preserved verbatim as `gxh_rgb5a3_rgba8_oldpol` (gx_logo_clut.h:59-71) — pinned for the planted CMPR le5a3 canary and nothing else. E2 @ `aad13b8` landed comment-only (+7 driver lines, :919 insert); driver CHECK count stays 42 naive / 41 call-site (docs/p3-e1-shift-1.md §2). CMPR (sega_logo_e01 slice) and the fixture AV-1 path are UNCHANGED (negative controls).

## 2. Design — the switch (harness-only)

### 2.1 Env name

`GX_OLDPOLCALC=1` — greppable, distinct namespace (NOT `GX_MENU_CANARY`, NOT `GX_DL_DEBUG`), distinct from the chrome supply namespaces (`GX_MENU_FON/GVP`, `GX_LOGO_GVR/GVP`, `GX_LOGO_BRAND`). Never read by ship code paths — the ONLY readers are the two drivers' green paths (§2.3).

### 2.2 Routing — the minimal insertion point (1 file, 2 lines, clut.h)

**File:** `host/gx/dl/gx_logo_clut.h` (367L at HEAD). **Old-side (quoted verbatim, :135-140):**

```c
    } else if (fmt == 2) {    /* RGB5A3 (GXTL_RGB5A3, GXEnum.h:785) — shared
                               * decoder leg (p3-a3-fix-1 §1b V-bitrep:
                               * bit15=1 RGB555 / bit15=0 RGBA444; witnesses
                               * in gxh_rgb5a3_rgba8). */
        gxh_rgb5a3_rgba8(v, rgba);
    }
```

**New-side (2 lines):** add a harness-scoped static pointer (before `gxh_tlut_rgba8`, ~:112) and call it in the fmt==2 branch:

```c
/* harness-scoped fmt-2 decode switch (docs/p3-oldpol-switch-1.md): default =
 * the V-bitrep law. The harness (preview driver green path only) repoints
 * this to the oldpol snapshot when GX_OLDPOLCALC is set. Unset = identical
 * law, identical output, zero meter movement. The planted canaries NEVER
 * read this pointer — they call gxh_rgb5a3_rgba8_oldpol directly (:272-273). */
static unsigned char (*gxh_fmt2_decode)(unsigned short, unsigned char[4]) = gxh_rgb5a3_rgba8;
```
```c
        gxh_fmt2_decode(v, rgba);
```

**Byte-identity claim, stated honestly:** when unset, the pointer equals the same function — behavior and output are byte-identical (zero meter movement; the planted-canary path is untouched). The compiled codegen differs by one indirect call (not literally byte-identical binary). The strictly byte-identical alternative — harness-local expand copies in each driver (zero clut.h changes) — is MORE code (two ~15-line copies) and is explicitly NOT recommended; clut.h is a zero-edit file in docs/p3-filemap-1.md (row 4), so this switch DOES add a new rung to a file the map calls zero-edit — see §2.5.

**Why one point:** every fmt-2 decode funnels through `gxh_tlut_rgba8` (the ti8x4 logo leg :157-165 and the CI4 menu leg via `gxh_ci4_expand_ti8x8` in gx_menu_dl.h:227-238 → `gxh_tlut_rgba8`). One pointer = both subjects, one edit.

### 2.3 Env-read sites (2 files, green path only)

**File:** `host/gx/dl/gx_menu_driver.cpp` (471L at HEAD). **Old-side (quoted verbatim, main entry :398-401):**

```c
int main(void) {
    const char *can = getenv("GX_MENU_CANARY");
    if (can) return canary_main(atoi(can));
```

**Insert AFTER the canary block (:415), BEFORE the boot/supply block (:417)** — so canary children (forked from main) inherit the DEFAULT law (the canary block is a NEW-law gate suite; it must not see the switch):

```c
    /* HARNESS-ONLY OLD-LAW switch (docs/p3-oldpol-switch-1.md): harness
     * green path only; canary children above keep the default law. */
    if (getenv("GX_OLDPOLCALC") && *getenv("GX_OLDPOLCALC")) {
        gxh_fmt2_decode = gxh_rgb5a3_rgba8_oldpol;
        printf("== HARNESS OLD-LAW MODE: GX_OLDPOLCALC set — fmt-2 decode routed to oldpol; NEW-law ±0/stats gates report-only (expected MISMATCH); artifact still produced ==\n");
    }
```

**File:** `host/gx/dl/gx_logo_driver.cpp` (1787L at HEAD). **Old-side (main entry :657):** `int main(void) {` + the peeked-dims block — insert the SAME env-read site right after the dims peek / before the render path (needle-not-line: the first render-path use of `g_host_tlut_banks[0].fmt` — the L7-C1E era-CLUT leg :806 — re-grep at seat; DO NOT cite a line number as law).

**Harness-mode gate handling (mandatory for the logo side):** the logo driver's dump hook is gated on `failures == 0` (:1780):

```c
    if (failures == 0 && getenv("GX_DL_DEBUG")) {
        gxh_dl_dump("/tmp/logo_dump.ppm");
```

Under the switch, the pixel-law-sensitive gates fail by design (L7-C1E golden fidelity :806-822 — `h_era == h_av1` compares the era path (now oldpol) against the new-law AV-1 stand-in; L7-P4 coherence :985-989 — `c_ti < 0.5` is palette-law-sensitive). The harness-mode edit is: (a) downgrade those two gates to report-only (print got vs want, do NOT increment `failures`), (b) change :1780 to `if ((failures == 0 || harness) && getenv("GX_DL_DEBUG"))`, (c) change the final return :1786 to `return (failures == 0 || harness) ? 0 : 1;`. The menu driver needs the equivalent handling of its ±0 readback gate (:454) and the stats CHECK (:461-464, `verify_failures == 0` trips when the ±0 gate reports) — downgrade both to report-only and return 0 in harness mode. **Law-independent gates are NOT touched** (two-source word-table memcmps, page fnv :447-452, L7-P1/P2/P3 — both derived from the same oldpol surface, L7-C2E in genuine regime is `clut_genuine ||`-guarded, CMPR/fixture legs unchanged).

### 2.4 Zero-meter-movement / byte-identical claim (default path)

Unset: `gxh_fmt2_decode` == `gxh_rgb5a3_rgba8` (direct assignment, same function); the env-read site runs once and prints nothing; no gate is skipped; no canary is skipped; both drivers return 0 exactly as today; preview.sh is untouched and passes env by inheritance (`GX_OLDPOLCALC` rides; preview.sh does not strip env). **The planted-canary path is untouched** (canaries call `gxh_rgb5a3_rgba8_oldpol` directly at :272-273 and in menu case 8 at :350-362 — they never read the pointer).

### 2.5 Collision / file-map impact (honest flag)

- **clut.h** is a ZERO-EDIT file in docs/p3-filemap-1.md (row 4, 282a817). This switch adds a NEW rung (~3 lines) to that file — the seat must update the filemap row (or record the ephemeral nature in the receipt) and the NEVER-in-ship guard (§3) must assert the clut.h delta is exactly the switch hunk.
- **gx_menu_driver.cpp** is R-c's SOLE queued rung (filemap row 1: :195-196 got[16]→got[32], case 9-12 before :367, spawn +4 after :415, CHECKs :428-class, stats rewrite :461-464). The switch's env-read site (:416-420) is ADJACENT to R-c's spawn zone (:415) and its gate-handling overlaps R-c's stats-rewrite zone (:461-464). **Land the switch AFTER R-c** (row 3 < row 4), re-grep needles at seat HEAD, never line-number cites.
- **gx_logo_driver.cpp** is BK/T6a's shared file (filemap row 3, far zones: T6a :16-21/:90 vs BK :663+). The switch's env-read site (~:670-680, right after the dims peek) is INSIDE BK's H1 zone (:663-ish, "env-read + fail-closed block after gvr_env0 :663"). **Land the switch AFTER BK/T6a** OR absorb into T2's battery AFTER R-c/BK — same seat-event discipline, needle-not-line re-grep governs. Honest collision class: **adjacent to BK's H1 env-read block** — the seat must re-grep the exact old-side at seat HEAD.
- **preview.sh** is R-c/BK/T4's shared file (filemap row 6) — **UNTOUCHED** by this switch (the env rides by inheritance; no preview.sh hunk is proposed).
- **NEVER ship-code impact:** clut.h + the two drivers are host/gx/dl/** (the harness lane — the repo has no "ship" code beyond host/bringup/** ladders); the switch is harness-scoped by construction (§2.4) and by guard (§3).

## 3. NEVER-in-ship guarantee — the grep-guard

The switch must be unreachable without the env. The guard is a 3-command snippet (seat verify block; NOT a committed script — the card carries it; a run.sh/preview leg can adopt it verbatim):

```bash
# (a) the env var is referenced ONLY in the two drivers + this card — never in ship paths
grep -rn 'GX_OLDPOLCALC' -- host/ docs/p3-oldpol-switch-1.md run.sh Makefile 2>/dev/null \
  | grep -v '^host/gx/dl/gx_menu_driver.cpp:' | grep -v '^host/gx/dl/gx_logo_driver.cpp:' \
  | grep -v '^docs/p3-oldpol-switch-1.md:' | wc -l
# expect 0 — any hit outside the two drivers + this card => SHIP-PATH LEAK, STOP

# (b) the pointer is WRITTEN only by the harness env-read sites + the header default — never by ship code
grep -rn 'gxh_fmt2_decode' -- host/ | grep -vE '^host/gx/dl/gx_logo_clut.h:[0-9]+:(static unsigned char \(\*gxh_fmt2_decode\)|        gxh_fmt2_decode\()' \
  | grep -vE '^host/gx/dl/(gx_menu_driver|gx_logo_driver)\.cpp:[0-9]+:(.*getenv\("GX_OLDPOLCALC"\)|.*gxh_fmt2_decode = gxh_rgb5a3_rgba8_oldpol)' \
  | wc -l
# expect 0 — any hit outside the header default + the two drivers' env-read sites => SHIP-PATH LEAK, STOP

# (c) the oldpol decode is consumed only by the planted canaries + the harness switch — never by the default path
grep -rn 'gxh_rgb5a3_rgba8_oldpol' -- host/ | grep -v 'gx_logo_clut.h:' | wc -l
# expect 3 at HEAD (le5a3 canary :272-273 + menu case 8) + the harness pointer assignment = 4 with the switch applied
```

**CI/run.sh leg (proposed, seat-owned):** adopt (a)+(b) as a grep-guard leg in the seat verify block (or a preview.sh-adjacent leg if a CI file is in scope); the guard runs BEFORE the render (never after); a non-zero count is a STOP with the offending file:line, never a paper-over.

## 4. One-seat-event budget — absorption into T2's battery (EPHEMERAL switch)

**Cite (same-turn, ancestor-verified YES at intake HEAD `41a13c1`):** `docs/p3-filemap-1.md` (282a817) — 19 files, clut.h zero-edit (row 4), menu driver R-c sole rung (row 1), logo driver BK/T6a far zones (row 3), preview.sh R-c/BK/T4 (row 6); `docs/p3-wake-cards-45-1.md` (b4f8aed) — T2 battery GOAL (§1b: brief 49c7d30 + consolidate acaa1ca + hunkretype 8ced82e SUPERSEDES arm 25ed29d + mkfix 58816c2 absorbed INTO T2). Both docs ARE LANDED and present at HEAD (no IN-FLIGHT marking required at commit step — re-verify at commit step).

**Recommendation: absorb into T2's battery** (SEAT 4, the next post-R-c wake). The pair-render doc (f3fef5e) already scoped ONE seat event for the post-E2 wake; this card is the missing OLD-law leg of that same event. T2's battery is the right host because:

- T2's files (`host/bringup/**` — gen/seam/prelude/test/glue) are **file-disjoint** from the switch's files (`host/gx/dl/**`) — zero file-level collision; the shared duty is ONE seat event (one build, one verify block, one receipt) instead of two.
- T2's battery already includes a rebuild of the binaries in its wake (T2 is the post-R-c seat and the R-c seat itself rebuilds the menu/driver targets); the OLD-law render needs exactly the same rebuild discipline.
- The switch is EPHEMERAL (§4.1), so it must NOT become a permanent filemap row (clut.h would move from zero-edit to touched — a standing maintenance cost).

**EPHEMERAL plan (exact, apply+verify+revert-when-photographed):**

1. **Apply** — the seat applies the switch hunk to clut.h + the two drivers (the quoted old-sides at seat HEAD, needle-not-line). The hunk is a NEW rung (clut.h zero-edit → touched; menu driver R-c-zone-adjacent; logo driver BK-zone-adjacent) — the seat must re-grep needles and re-anchor the two-source memcmp/stats-zone CHECKs per the filemap's needle-not-line law.
2. **Build** — `make -C host/gx/dl -f gx_dl.mk menu` + `make -C host/gx/dl -f gx_dl.mk logo` (or the seat's own build command for those targets; the seat owns the build, this lane never builds).
3. **Render** — two invocations (NEW-law first, OLD-law second):
   - `OUTDIR=/tmp/a3_pair_menu sh host/gx/preview/preview.sh menu 1` — NEW-law right pane (default path, green, 14/14).
   - `GX_OLDPOLCALC=1 OUTDIR=/tmp/a3_oldpol_menu sh host/gx/preview/preview.sh menu 1` — OLD-law left pane.
   - `OUTDIR=/tmp/a3_pair_logo sh host/gx/preview/preview.sh logo-genuine 1` — NEW-law right pane (13/13, TI 0.2625 / CANARY 0.6851).
   - `GX_OLDPOLCALC=1 OUTDIR=/tmp/a3_oldpol_logo sh host/gx/preview/preview.sh logo-genuine 1` — OLD-law left pane (harness mode; dump fires via the :1780 relaxed guard; receipt prints HARNESS OLD-LAW MODE + report-only gates).
   - Artifacts land in OUTDIR (outside the repo; PNGs never committed — `git ls-files | grep -cE '\.png$'` stays 0).
4. **Verify** — the owner-eyeball comparison (pair-render §4 layout spec, unchanged): left = OLD-law PNG, right = NEW-law PNG, caption law + A-3 caveat verbatim; the discriminator table (§5 of pair-render) is the numeric cross-check; the six named cells + sinbd row (§5 of this card) are the exact expected rows under both switch states.
5. **Revert** — the hunk REVERTS as a comment-clean follow commit (the tree ends green; the switch is gone; the renders live in OUTDIR path-class). This is a follow commit, NOT an amend.

**The permanent-harness-leg alternative — argued NOT cheaper today:** a permanent switch would be cheaper for REPEATED renders (one command vs apply→build→render→revert each time). But the pair-render doc treats the owner-eyeball as ONE seat event for the post-E2 wake; a permanent switch would add a standing filemap row (clut.h zero-edit → touched), a standing grep-guard, a standing harness-mode branch in every future driver edit, and a standing maintenance cost across every future flip — for a one-shot render. **EPHEMERAL wins today.** Revisit if a second flip lands (then the permanent leg is one line in the receipt: `GX_OLDPOLCALC=1 ... preview.sh ...` — the card carries the hunk so re-run is cheap).

**Not absorbed into T3** — T3's battery (hg3 gen/prelude/seam/test + glue regen) is bringup-only, file-disjoint from the switch, and has no render leg; T2 is the correct host.

## 5. Verification — expected rows at both switch states (cross-cited, NOT re-derived)

**Method:** verbatim python port of both landed functions (`gxh_rgb5a3_rgba8` + `gxh_rgb5a3_rgba8_oldpol`, gx_logo_clut.h:59-87) vs the committed TLUT bytes — the pair-render lane already printed the numbers; cross-cite f3fef5e §2 (rows verified ancestor YES same-turn) and note the sanity check re-run this turn (4 values + sinbd row). Do NOT re-derive the full 16-entry menu bank / 256-entry sinbd bank (f3fef5e §5 carries the full delta list).

**Menu text block (E-A; `menu` subject):**

| # | cell | idx | value | OLD-law (switch SET) | NEW-law (switch UNSET) | delta |
|---|---|---|---|---|---|---|
| 1 | T1 (71,335) | idx3 | `0x7BBB` | (246,238,222,255) | (187,187,187,255) | dR=-59 dG=-51 dB=-35 |
| 2 | T7 (115,334) | idx3 | `0x7BBB` | (246,238,222,255) | (187,187,187,255) | dR=-59 dG=-51 dB=-35 |
| 3 | T8 (126,335) | idx3 | `0x7BBB` | (246,238,222,255) | (187,187,187,255) | dR=-59 dG=-51 dB=-35 |
| 4 | CA-7 (84,332) | idx3 | `0x7BBB` | (246,238,222,255) | (187,187,187,255) | dR=-59 dG=-51 dB=-35 |
| 5 | CA-7 (89,332) | idx1 | `0x0000` | (0,0,0,255) opaque black | (0,0,0,0) transparent | dA=-255 |
| 6 | CA-7 (95,332) | idx2 | `0x5000` | (164,0,0,255) red | (0,0,0,182) black-@182 | dR=-164 dA=-73 |

**sinbd board (E-B; `logo-genuine` subject, fmt-9 C8 container + era CLUT bank fmt-2):**

| # | cell | idx | value | OLD-law (switch SET) | NEW-law (switch UNSET) | delta |
|---|---|---|---|---|---|---|
| 7 | hyouji_a idx1 | idx1 | `0x0078` | (0,24,197,255) | (0,119,136,0) | dG=+95 dB=-61 dA=-255 (SUPPLY-GATED A-1 — not a chrome expectation) |

Invariant idx0 (`0xFFFF` → (255,255,255,255)) under BOTH states — 15/16 menu entries differ (1 invariant), 255/256 sinbd entries differ (1 invariant).

**Switch-state meter expectations (post-switch, expected movement; pre-switch, MUST NOT move):**

| meter | UNSET (must not move) | SET (expected movement) |
|---|---|---|
| driver CHECK 42 (logo, naive) | 42 naive / 41 call-site, 1787L, TI 0.2625 / CANARY 0.6851 (E2 landed, aad13b8) | 42 naive / 41 call-site UNCHANGED (gates downgraded to report-only, not deleted — count of CHECK( stays 42; the two downgraded gates print PASS-with-report instead of FAIL) |
| menu legs | 14/14 PASS (post-E2, incl. id-8 CA-A3-2) | menu green gates report-only (±0: T1/T7/T8/CA-7 mismatch lines vs NEW-law wants; stats: verify_failures != 0 reported) — **14/14 MUST NOT MOVE under UNSET** |
| canaries | 8 forked children, all pass | 8 forked children, all pass (canary block runs BEFORE the env-read site; canary children keep default law) |
| preview.sh exit grammar | 0 (menu/logo-genuine, dump-hook legs) | 0 (artifact produced; preview.sh ignores driver rc — it only checks artifact existence) |
| driver rc | 0 | 0 in harness mode (menu: report-only + return 0; logo: dump-hook relaxed + return 0) |
| page fnv / two-source memcmps | PASS | PASS (law-independent) |

**Driver CHECK 42 / menu legs under UNSET — MUST NOT move (the law):** the switch is inert when unset; the seat must re-verify both before the OLD-law render is launched (a stale driver would launder the comparison).

## 6. Stop conditions (any ⇒ STOP, receipt, never paper over)

1. **The OLD-law render is NOT producible** (dump hook does not fire — e.g. a future logo-driver edit moves :1780 out of the harness-mode guard) ⇒ STOP, disclose; do NOT hand the owner a partial frame.
2. **Preview.sh exit 3** (supply absent) ⇒ STOP, disclose — do not substitute fixture regimes (decode-independent, would launder the flip-affected surface).
3. **Preview.sh exit 2** (in-repo OUTDIR) ⇒ STOP.
4. **Preview.sh exit 5** (driver binary missing) ⇒ STOP — build owner-side (`gx_menu`/`gx_logo` are owner/seat-side outputs; this lane never builds).
5. **Any meter movement under UNSET** (driver CHECK ≠ 42, menu ≠ 14/14, canaries ≠ 8 pass, hg3 ≠ 64/63) ⇒ STOP — the switch must be inert; a move means the env-read site leaked into the default path or the canary block.
6. **A gate that was report-only in harness mode is expected to MOVE under SET** (±0 T1/T7/T8/CA-7 mismatch lines, L7-C1E/L7-P4 report lines) — any OTHER gate mismatching under SET ⇒ STOP, harness defect.
7. **Any pin move** (CMPR trio, L9 fnvs, driver 42, hg3/menu/logo/frames meters, waiver `93f0e5fa`-only law, gitlink, preview.sh subjects) ⇒ collision STOP, disclose, revert, never re-pin blind.
8. **The hunk is not reverted before the tree ends green** ⇒ the ephemeral law is violated — the seat must re-run the revert before close-out (never leave a half-applied switch in the tree).
9. **A sibling seat's in-flight hunk is touched** (R-c's uncommitted menu/preview.sh edits) ⇒ STOP, disclose — never read, never stage, never build over sibling work.
10. **The switch is applied outside the seat event** (a zero-build lane or a docs lane applies the hunk) ⇒ STOP — the switch is build-gated; zero-build lanes never apply it.

## 7. Verdict

**CARD-READY-FOR** — the OLD-law render is a build-gated seat-event leg; this card is ready to be consumed by the seat (ONE seat event, absorbed into T2's battery, EPHEMERAL — apply → build → render (NEW-law + OLD-law, menu + logo-genuine) → verify (§5) → revert). NOT-NEEDED-FOR-LAW is not the verdict (pair-render stop-condition 1 is discharged — pairs DO differ at recognizable scale; owner-eyeball is REQUIRED).

**NOT-READY named (PARTIAL honesty):** the exact hunk old-sides must be re-grepped at seat HEAD (R-c in flight); the 42 driver CHECKs are not individually enumerated; §4 (T6a) of the wake-cards doc is partially read. The seat must machine-count at seat HEAD — never trust this card's line cites as law.

## 8. Counts (exact)

- Files touched by the switch: **3** (gx_logo_clut.h ~3 lines; gx_menu_driver.cpp ~6 lines; gx_logo_driver.cpp ~12 lines) — +preview.sh UNTOUCHED.
- Env var: **1** (`GX_OLDPOLCALC=1`).
- Env-read sites: **2** (menu green path, logo green path).
- Gates downgraded in harness mode: **menu 2** (±0 readback + stats) · **logo 3** (L7-C1E + L7-P4 + the dump-hook guard + final return) — law-independent gates untouched.
- Invocations: **4** (NEW-law + OLD-law × menu + logo-genuine).
- Named cells: **6** menu cells (T1/T7/T8 idx3 + CA-7 trio idx3/idx1/idx2) + **1** sinbd row (hyouji_a idx1) = **7** expected rows.
- Stop conditions: **10**.
- Cite docs: **4** (pair-render f3fef5e + 6dc785e; filemap 282a817; wake-cards b4f8aed; e1-shift 7600a02).
- Build-gated seat-events: **1** (absorbed into T2's battery).

Discipline: ZERO-BUILD (no make/ninja/run.sh/preview/binary/build/ writes by this lane; python stdlib only on the committed TLUT bytes — the six-cell cross-check was a sanity confirm of the pair-render numbers, not a re-derivation); repo reads `git show HEAD:<path>`; submodule gitlink `8369a016f` untouched; committed reads only; disc paths never printed; local_assets path-class only, bytes never committed; no -A/amend/push/kanban/builds; Scott Lowry identity; own-path add exactly this file.

*Claims==stat: docs/p3-oldpol-switch-1.md*

---

## ERRATA — P3-OLDPOL-STAMP-1 (dated 2026-12-02, append-only, ZERO-BUILD)

Post-2082ffb stamp fire (authority: docs/p3-oldpol-reaudit-1.md @ c3ed698; intake f261291). Every underlying fact re-verified at current HEAD c3ed698 via `git show HEAD:` committed reads only — working tree never read as source; 3 dirty trio files (gx_menu_dl.h / gx_menu_driver.cpp / preview.sh) NEVER read/staged/touched; docs/p3-mergeday-precode-1.md NEVER staged; submodule gitlink `8369a016f` ls-tree same-turn; no -A/amend/push/kanban/builds; Scott Lowry identity; own-path add exactly this file. Landed text never rewritten — this block is the only change. All 8 queued stamp lines FIRED.

1. **§5 meter table, menu legs row:** `14/14 PASS (post-E2, incl. id-8 CA-A3-2)` → `17/19 PASS (post-2082ffb P3-RD-MULTIBIND-1: 13 builders/fnv + 4 canary spawns + 1 ±0 readback + 1 stats law; 7 MISMATCH rows; verify_failures=1)` — NOT re-pinned to 19/19 (sibling sheet-dispute @ 0d27f31; R-c NOT seated).
2. **§5 meter table, canaries row:** `8 forked children, all pass` → `8 forked children (committed ids 1..8, RB_CANARY_MAX 8 @:57 count==1, roster 1..8); 2082ffb receipt counts 4 canary spawns; NOT all pass` — do NOT claim "all pass".
3. **§5 meter table, menu UNSET row:** `14/14 MUST NOT MOVE under UNSET` → re-pin against post-engine committed law (`vtxdesc_cmds==3 && dl_calls==2 && clrpos_flushes==0 && tris_emitted==20 && verts_decoded==40 && frames_presented==1 && verify_failures==0` — committed :461-464, count==1 at HEAD), NOT the engine commit's report line (dl_calls==3 / verts==100 / tris==50) — the two disagree (sheet-dispute @ 0d27f31).
4. **§2.2 static-pointer site:** `~:112` → `:113` (`gxh_tlut_rgba8` anchor, count==1 at HEAD; static `gxh_fmt2_decode` pointer inserted just before it; fmt==2 branch :135-140 byte-identical; oldpol :59-71; new-law :73-87; canary direct oldpol calls :272-273 count==2).
5. **§2.3 menu env-read site:** memcmps cite `:423-446` → `:427-445` (R-a :435-437 = built_a/built_b memcmp CHECKs; R-b :444-445 = built_bs memcmp CHECK — grep-verified at HEAD; region boundaries :426-447); page fnv cite `:447-452` → `:446-447` (rb_fnv CHECK :446-447, count==1). ±0 readback :454 OK; stats CHECK :461-464 OK.
6. **§2.3 logo env-read site:** first render-path use of `g_host_tlut_banks[0].fmt` → `:813` (card said :806 — :806 is the L7-T1 era-CLUT block start; :813 is the first actual .fmt use, count==3 at HEAD: :813/:828/:934); L7-C1E golden-fidelity cite `:806-822` → `:821-822` (CHECK at :821-822; region :806-822 retained as the leg span). L7-C2E :831-833 OK; L7-P1/P2/P3 :875/:900/:913 OK; L7-P4 :985-989 OK (CHECK :985-987); dump-hook :1780 OK; final return :1786 OK; T6a :90 + include block :16-21 OK; 42 naive CHECK( OK.
7. **§2.5 R-c zone note:** engine landing 2082ffb (P3-RD-MULTIBIND-1) did NOT touch gx_menu_driver.cpp — 2082ffb touched only gx_dl.c/gx_dl.h/gx_dl_metal.m (gx_dl.h now 138L); menu driver last committed at aad13b8/3f453c7 (post-E2); R-c remains unlanded (filemap row 1, 3 dirty trio files uncommitted) — do NOT dispatch R-c against 2082ffb.
8. **§4 cite list:** add 2082ffb (P3-RD-MULTIBIND-1) + 0d27f31 (stop-datum) as post-intake engine landings (intake f261291 → current c3ed698); menu receipt 17/19 (not 19/19); R-c NOT seated; existing cites (pair-render f3fef5e + 6dc785e; filemap 282a817; wake-cards b4f8aed; e1-shift 7600a02) all present at HEAD.

*Claims==stat: docs/p3-oldpol-switch-1.md (1 file, append-only errata block)*
