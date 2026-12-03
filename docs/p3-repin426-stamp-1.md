# P3-REPIN426-STAMP-1 — :207 present-tense old-sha correction stamp (docs only, ZERO-BUILD)

**Status: ADDITIVE CORRECTION STAMP ONLY.** This lane does **not** edit `docs/p3-repin-426-1.md`
(the landed doc is never rewritten — append-only correction, class-a classing). The block below
records the verbatim flagged row, its era-of-cite, and a dated correction line anchored to a
byte-verified governing waiver sha. Paste-ready; the landed doc itself is NEVER touched.

**Authored @write-step HEAD `48af3e6`** (re-resolved same-turn at write; commit-step HEAD
re-resolved same-turn and printed below), ZERO-BUILD, own-path add via explicit pathspec; submodule
gitlink `8369a016f` HELD (`git ls-tree HEAD -- external/pso-decomp` → `160000 commit
8369a016f5f2ca900945c77e2c43a31989e13975`, same-turn); committed reads via `git show HEAD:` only,
working tree never read as source; sibling in-flight docs/host/ stayed out — cited read-only, never
staged or touched; all cited shas ancestor-verified same-turn; no -A/amend/push/kanban/builds; disc
paths never printed; Scott Lowry identity. **Claims==stat: docs/p3-repin426-stamp-1.md (1 file).**

---

## 1. Flagged row (verbatim, resolved at HEAD)

Lane: F2 (repin-426-1:207 present-tense stamp). Audit band: `5383f82` (P3-METER-TICK-3, drift band).
Classing: **class-a** — a present-tense old-sha row (the row states a stale sha as *current* truth).

Source: `git show HEAD:docs/p3-repin-426-1.md`, line **207** (resolved live, pasted from command
output — NAME LAW):

```
Note: current committed header (d4382fcd… = sha of build/waivers/pso_assert_waivers.h @HEAD,
```

Full note block (lines 207-211) for context:

```
Note: current committed header (d4382fcd… = sha of build/waivers/pso_assert_waivers.h @HEAD,
STATE 2946/1549) does NOT reproduce from HEAD gen_waivers+TSV even AT THE PIN (100/31) — B4 seat
step regenerates from tip worktree per v3 §3.4; the pin-vs-regen mismatch predates this band
(integrator eyes only, D8 verify-only regime unaffected).
```

The offending token is `d4382fcd…`, presented in the present tense as the *current* committed
header sha of `build/waivers/pso_assert_waivers.h @HEAD`.

## 2. Era-of-cite context

`d4382fcd…` = `d4382fcd0659357f283e675726c1076338e909550c067513459280025e9f0eee` was the value of
the committed `host/bringup/waiver-header.sha256` during the **v8-batch UNLANDED** era:

- `git show f82e564~1:host/bringup/waiver-header.sha256` → `d4382fcd0659357f283e675726c1076338e909550c067513459280025e9f0eee`  (v8 unlanded)
- `git show f82e564:host/bringup/waiver-header.sha256`  → `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`  (v8 landed)

`d4382fcd` was superseded by `93f0e5fa…` in commit **`f82e564`** (`REPIN-V11-SEAT: land merged
v7–v11 batch … @pin 8369a016f`), the commit that first introduced `93f0e5fa` into
`host/bringup/waiver-header.sha256` (`git log -S 93f0e5fa -- host/bringup/waiver-header.sha256`).
The :207 prose was written in the v8-unlanded era and is now **historical**: it asserts
`d4382fcd…` as the current committed header, but that value has been committed-truth-obsolete since
`f82e564`.

## 3. Dated correction line (governing waiver, byte-verified)

> **as of 2026-12-02 the governing waiver sha is `93f0e5fa` (in-tree pin file byte-verified);
> :207 prose is historical unless prefixed `[HISTORICAL]`.**

`93f0e5fa…` = `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0` — the in-tree pin
header is byte-verified against this exact value:

- `sha256 build/waivers/pso_assert_waivers.h` → `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`
- `git show HEAD:host/bringup/waiver-header.sha256` → `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`
- `build/waivers/waiver-status.txt` → `ACTIVE waived=2924 types=1549`

Both the working-tree pin header and the committed `waiver-header.sha256` hash to `93f0e5fa…`; the
short `93f0e5fa` is therefore the governing waiver sha, and `d4382fcd…` is its pre-landing predecessor.

## 4. Correction block (paste-ready, integrator authority)

<!-- ==== CORRECTION STAMP — append to docs/p3-repin-426-1.md at integrator authority; the landed doc is never rewritten ==== -->

### [REPIN426-STAMP-1] :207 present-tense old-sha correction (2026-12-02; docs-only, ZERO-BUILD; submodule gitlink `8369a016f` held — `git ls-tree HEAD -- external/pso-decomp` → `160000 commit 8369a016f…975` same-turn; committed reads via `git show HEAD:`; working tree never read as source; live sibling docs/host/ stayed out — cited read-only; all cited shas ancestor-verified same-turn; no -A/amend/push/kanban/builds; disc paths never printed; Scott Lowry identity)

- **Flagged row `docs/p3-repin-426-1.md:207`** (class-a, present-tense old-sha):
  `Note: current committed header (d4382fcd… = sha of build/waivers/pso_assert_waivers.h @HEAD,`
- **Era:** `d4382fcd…` (`d4382fcd0659357f283e675726c1076338e909550c067513459280025e9f0eee`) was the
  committed `host/bringup/waiver-header.sha256` value in the v8-batch **unlanded** era
  (`f82e564~1`). It was superseded by `93f0e5fa…` in **`f82e564`** (REPIN-V11-SEAT, v8 batch landed
  @pin `8369a016f`).
- **Governing waiver (byte-verified @HEAD):** `93f0e5fa`
  (`93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`):
  `sha256 build/waivers/pso_assert_waivers.h` == `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`;
  `git show HEAD:host/bringup/waiver-header.sha256` == `93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0`;
  `waiver-status.txt` = `ACTIVE waived=2924 types=1549`.
- **Correction:** as of 2026-12-02 the governing waiver sha is `93f0e5fa` (in-tree pin file
  byte-verified); `docs/p3-repin-426-1.md:207` prose is **historical** — re-prefix the `d4382fcd…`
  row `[HISTORICAL]` (v8-unlanded era, superseded @`f82e564`) or it misstates the current committed
  header. No other `:207` claim is revised by this stamp.

**Verdict:** MATCH. The class-a flag is correct; the correction is anchored to the byte-verified
governing waiver `93f0e5fa` and the `f82e564` landing that moved `d4382fcd`→`93f0e5fa`. The landed
doc `docs/p3-repin-426-1.md` is NOT edited by this lane.

**Claims==stat: docs/p3-repin426-stamp-1.md (1 file).**
