# P3-A3FIX-SEAT-BRIEF-1 — SEAT 2 (a3-fix) paste-ready dispatch brief: preconditions-as-commands + hunk pointers + E2 deviation legs + pin law (zero-build, 2026-12-01)

Dispatches VERBATIM when the v7-v10 batch seat lands. Pre-checked this turn at HEAD `6c4dbda`:
band `2897ed4..6c4dbda` non-docs diff = EMPTY (all needles re-verified ==1 same-turn, driver md5
unchanged); batch NOT landed at write (latest REPIN log entry = `807c1c5` STOP DATUM 1). At
dispatch, re-run every §1 command at live HEAD — wave moves under this doc.

## 0. Role / caps

- **SEAT 2 — a3-fix build seat.** 1 event target / cap 3 (E1 typed commit + E2 battery/receipt
  commit; cap 3 = one fix retry per a3-fix §7). **HARD CAP 45 min — at cap commit PARTIAL with
  stop datum.**
- Owner conviction FIRED (2026-11-30 ruling off the 3-law pair sheet): witness law bit15=1
  opaque RGB555 / bit15=0 RGBA444; V-bitrep = gate truth; a3-fix FLIPS `gxh_rgb5a3_rgba8`
  polarity. Morning-pack §8 row 2 precondition set: fired / free / free / **after v7**.
- Order law (rc-retype §8.5): a3-fix lands BEFORE R-c. E1 takes `RB_CANARY_MAX` 7→8
  (id 8 = CA-A3-2, ledger ERRATA-4 §C); R-c lands final 12.

## 1. Preconditions — exact commands at seat HEAD (all committed reads via `git show`; disc never read)

```bash
cd ~/Hermes/pso-metal
git rev-parse --short HEAD                                        # record in receipt
git ls-tree HEAD external/pso-decomp                              # expect 8369a016f5f2ca900945c77e2c43a31989e13975
# (1) v7-v10 batch landed?
git log --oneline | grep -i REPIN | head -3                       # expect LATEST = batch LANDING receipt.
#   If latest is a "STOP DATUM" row (write-time state: 807c1c5) => batch UNLANDED => seat HOLD, do NOT dispatch.
git status --porcelain -- host/gx/dl/                             # expect EMPTY (a3-fix surface clean)
#   LAND = batch landing sha; check disjointness (card §3 proved intersection empty):
git diff --name-only "${LAND}~1..${LAND}" | grep -E 'gx_logo_clut\.h|gx_menu_driver\.cpp|gx_logo_driver\.cpp' || echo DISJOINT   # expect DISJOINT
# (2) driver meter + surface
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('    # expect 42 (intake §2 / CA-A3-1; !=42 => stop-5)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | wc -l               # expect 1780 pre-E1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | md5                 # expect c91647d2a435c2e7e5f7f9d2dcfefd07 pre-E1
# (3) menu state — 13/13 or 14/14
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'        # expect `#define RB_CANARY_MAX 7 ...` => menu 13/13 pre-E1
#   8 => E1 already landed (mis-dispatch) => STOP; 11/12 => R-c landed FIRST => a3-fix §7-5 order break => STOP
git show HEAD:host/gx/dl/gx_menu_driver.cpp | wc -l               # expect 453
# (4) E1-inventory anchors (intake §1; menu :57/:215/:221/:222/:233/:234/:235/:436 + clut)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF 'PACK(246,238,222,255)'   # expect 4 (:215/:221/:222/:233)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF 'PACK(0,0,0,255)'         # expect 2 — :234 edit is LINE-CITE-driven, string NOT unique
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF 'PACK(164,0,0,255)'       # expect 1 (:235)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '215p;221p;222p;233p;234p;235p;436p'   # eyeball vs rb-integration §1 table
git show HEAD:host/gx/dl/gx_logo_clut.h | sed -n '51,64p'         # rgb5a3 body (:73 def; V-bitrep post-E1, landed 3f453c7)
git show HEAD:host/gx/dl/gx_logo_clut.h | sed -n '116p'           # expect gxh_rgb5a3_rgba8(v, rgba);  (fmt-2 callsite)
git show HEAD:host/gx/dl/gx_logo_clut.h | sed -n '134,143p'       # ti8x4 law block
git show HEAD:host/gx/dl/gx_logo_clut.h | sed -n '193,194p'       # expect gxh_rgb565_rgba8 pair (CMPR rgb565-only)
git show HEAD:host/gx/dl/gx_logo_clut.h | sed -n '249,250p'       # expect `gxh_rgb5a3_rgba8_oldpol(c0/c1, pal[..])` le5a3 callsites; oldpol-pinned exemption (L9-U3 le5a3 canary receipt EXONERATED byte-for-byte)
# (5) oldpol 0-hits (E1 unlanded)
git grep -c rgb5a3_rgba8_oldpol HEAD -- host/ || echo 0           # expect ≥3 (E1 landed; oldpol-pinned exemption: L9-U3 le5a3 canary receipt EXONERATED byte-for-byte)
# (6) typed needles in driver — every count must be 1
for n in 'must land >=0.5.' '* Gate can fail both ways' 'static unsigned canary_flat' \
         'double c_ti = coh(got' 'double c_flat = coh(canary_flat' 'threshold 0.500; noise ~1.0' \
         'CHECK(c_ti < 0.5 && c_flat >= 0.5,' 'L7-P4 coherence gate SKIPPED'; do
  printf '%-42s %s\n' "$n" "$(git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cF -- "$n")"
done
git show HEAD:host/gx/dl/gx_logo_driver.cpp | sed -n '915,983p' | grep -c 'CHECK('   # expect 2 (:978 + :982)
# (7) CMPR trio landed pins + v10-batch pin-change watch (NEW stop-12)
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'   # expect >=3 (§7 landed rows)
git show HEAD:docs/p3-repin-426-8.md | grep -iE 'composite|capture|canvas|c5dbc75d|d5ede9bb|0da56e92' \
  || echo "(receipt absent — use actual v10 landing doc name)"
#   If the batch landing receipt RECORDS MOVED trio values => STOP-12: escalate to Scott, do NOT retype, do NOT absorb.
# (8) waiver pin state (frozen this seat; C6 law)
git show HEAD:host/bringup/waiver-header.sha256                   # write-time landed blob = d4382fcd0659357f... (v9 93f0e5fa
                                                                  #  move NOT landed, trio stays dirty-in-tree). Governing law =
                                                                  #  93f0e5fa-era. Seat greps, touches NEITHER direction.
```

Any precondition mismatch above ⇒ the matching §6 stop fires before any edit.

## 2. Read-list (paths + governing sections)

1. `docs/p3-a3-fix-1.md` — SEAT AUTHORITY: §1a/§1b/§1c typed bodies; §2a/§2b/§2c anchor tables;
   §3 callsite census; §4 MOVES/STAYS; §5 canaries CA-A3-1/2/3; §6 preview plan; §7 events+stops;
   §8 serialization; ERRATA row :192 (L7-P4 **STABLE / STOP-3 NO-FIRE** restatement).
2. `docs/p3-l7p4-refix-1.md` — §3 chosen comment-only diff (:919 insert), §4 pre-typed fallback
   (armed ONLY by deviation), §6 E2 predicted prints + zero-pin promise, §7 stops 1-2.
3. `docs/p3-a3fix-intake-1.md` — §1 needle table, §2 meter Δ + MUST/MAY pin lists, §3 disjointness
   vs batch, §4 stops 1-11 (this brief §6).
4. `docs/p3-a3-rb-integration-1.md` — §1 menu wants old→new (PASTE), §2 canary teeth under
   V-bitrep, §3 13/13 roster, §4 RB_CANARY_MAX 7→8 note, §5 E1 needle inventory + E2 rows, §6 stops.
5. `docs/p3-a3-pair-1.md` — §2 legend / §3 discriminator (history only: owner ALREADY ruled off it;
   sheet decided nothing by itself, do not re-litigate).
6. `docs/p3-meter-ledger-1.md` — ERRATA-4 §C canary rows (value @HEAD 7; a3-fix E1 lands 7→8,
   id 8 = CA-A3-2; R-c final 12) + §4 table row 2.
7. `docs/p3-morning-pack-1.md` — §8 row 2 (SEAT 2 line: 1ev/cap3, E1/E2 scope, after v7).
8. `docs/p3-rgb5a3-witness-1.md` §5/§6 — witness-law basis for the flip.
STAY OUT: `docs/p3-repin-426-8.md`(+closure.sh) [v10 sheet lane], `docs/p3-backhalf-reconcile-1.md`
[reconcile lane], `docs/p3-rc-seat-brief-1.md` [R-c brief lane], dirty appends in t45b / t5-presheet /
t9a / t9b / t78 / t4-synth-presheet-2; the 13-file v6 dirty set (never read, never touched).

## 3. Hunk pointers (all pre-typed — type verbatim, zero discovery)

**E1 (clut.h + menu + anchor retypes):**
- `host/gx/dl/gx_logo_clut.h:51-64` — replace `gxh_rgb5a3_rgba8` body with a3-fix **§1b V-BITREP
  block verbatim** (pinned; V-floor fallback only on a fresh owner ruling).
- `gx_logo_clut.h` above :51 — insert **§1a** oldpol snapshot fn (body = current :52-63 verbatim).
- `gx_logo_clut.h:249-250` — **le5a3 canary pin**: retarget both CMPR endpoint calls to
  `gxh_rgb5a3_rgba8_oldpol` (keeps L9-U2 R-dom 2857 / L9-U3 R:B 8.29 byte-identical); refresh
  `:44-50` + `:113-115` comments (order now bit15=1 RGB555). `gxh_rgb565_rgba8` untouched.
- `host/gx/dl/gx_menu_driver.cpp` 6 PACK lines (rb-integration §1 paste): `:215/:221/:222/:233` →
  `PACK(187,187,187,255)`; `:234` → `PACK(0,0,0,0)`; `:235` → `PACK(0,0,0,182)`. `:234` string
  count==2 → edit by LINE-CITE, not string-unique.
- `gx_menu_driver.cpp:57` `RB_CANARY_MAX` 7→8; new canary **case 8** (CA-A3-2, prints REJECTED
  per U3 grammar) before `:350` default; ONE spawn line after `:397`; `:436` CHECK wording →
  "8 T cells (3 gray stems + 5 white)".
- Doc retype rows: `docs/p3-rd-tree-1.md` §3 (machine-count vs driver at seat — intake flag),
  `docs/p3-rc-prep-1.md` §4 page cite → `A88C5A36FCE92E31`, `docs/p2-seq9-datum-1.md` §7 rows.
  Anchor trio: bank `40A37C89BD9DC619` / box `8A580ADF570EF35B` / page `A88C5A36FCE92E31`,
  32/34 rc-retype slots (a3-fix §2a/§2b tables — PASTE, never recompute).

**E2 (battery + logo driver):**
- `host/gx/dl/gx_logo_driver.cpp` — insert l7p4-refix **§3 chosen block** after :919 before :920
  (7 comment lines, comment-only). §4 fallback index-plane diff armed ONLY by deviation leg.

**Brand-knob cite-shift rule:** the +7 comment insert shifts every doc cite below
`gx_logo_driver.cpp:919` (brand-knob sheet et al.) by +7 — comment-only diff, needle strings stay
unique; cite-updates are NOT pin moves (intake §2 MAY row).

## 4. Battery (E2) + deviation legs

- run.sh full green EXIT=0 ×14. Counts NEVER move (CA-A3-1 declares §4 STAYS "logo suite leg
  counts"): hg3 63 truth / 64 label · driver naive CHECK 42 → **42** · menu **13/13 leg-count**
  (only leg-12 values move; 12 legs byte-identical class) · standalone canary roster 1..8 →
  rc 3,3,3,9,9,9,9 + **9 at id 8**, bogus 9 → rc=2 · fixture 13/13 · genuine 13/13 · era regime
  13/13 · frames 24/24 · exit 37/37 · settled 25/25 · AV-1 10/10 · prs 16/16 · ladder 62/62 ·
  walk 26/26 · input 17/17 — ALL Δ0 (intake §2).
- **E2 L7-P4 print legs (4dp):** expect **TI 0.2625 / CANARY 0.6851** under committed V-bitrep.
  - |deviation| > **0.005** on EITHER leg ⇒ l7p4-refix stop-1 armed: apply §4 pre-typed fallback
    (same E2 event, ONE follow-on commit); unexplained after fallback ⇒ escalate.
  - `c_flat < 0.500` OR `c_ti ≥ 0.500` ⇒ STOP-3 FIRES: escalate; **never silently re-tune the
    floor** (0.500 = owner tile-pair midpoint 0.4964, kept). Otherwise STOP-3 STABLE/NO-FIRE.
- Preview pair regen `/tmp/a3_pair` per a3-fix §6 — machine-local, never committed.

## 5. Pins MUST-NOT-MOVE (any move ⇒ stop; any OTHER move needs Scott OK first)

- CMPR trio: composite `c5dbc75d45563d882e6beb493bf34c75a138e083f665b0964251cc198bbdf2fb`/18011 B ·
  capture `d5ede9bb…`/29799 B · canvas `0da56e92…`/12082 B (`docs/p2-seq9-datum-1.md` §7).
- L9 fnvs: C2 `0x40CAE59E…`, G1 pair `0xFC6DDD85…`, H1 `0x0D55D692…`, F1 `0x652A191B…`/`0x1228EAD3…`
  + L8-P3/4.
- Supply goldens: sinbd `0x580CC3F5451A3EDC` · hyouji_a `0x7818A36ACF96C1EB` · font `0xBD4DD1C8E5D4569E`.
- Submodule gitlink `8369a016f` (read-only, never staged).
- Waiver pin frozen this seat: governing law `93f0e5fa`-era (C6/ledger); landed blob at write HEAD
  still `d4382fcd0659357f…` — grep landed sha, move neither direction.
- Driver total 42 + every §4 leg count above.
- MAY move (not violations): decode anchors + 32/34 retypes, PACK flips, le5a3 canary bodies
  (oldpol-pinned), RB_CANARY_MAX 7→8, brand-knob cite line-shifts, doc retype rows.

## 6. Stops

1-11 = intake card §4 verbatim: (1) E2 print deviates >0.005 on either leg from TI 0.2625 /
CANARY 0.6851 ⇒ fallback armed, unexplained ⇒ escalate; (2) `c_flat<0.500` or `c_ti>=0.500` ⇒
STOP-3, escalate, never re-tune; (3) any §4-STAYS hash moves ⇒ canary-pin failure ⇒ revert;
(4) any §1 needle count ≠1 at seat step ⇒ re-anchor at commit step, unresolvable ⇒ stop;
(5) driver naive CHECK grep ≠42 at intake ⇒ CA-A3-1 witness-stack break ⇒ STOP-with-datum to
ledger, never type around it; (6) mirror fails bank `40A37C89BD9DC619` at seat ⇒ derivation
break; (7) owner footage / pair renders ambiguous ⇒ no conviction, sheet shelved; (8) batch lands
ANY a3-fix-surface path ⇒ collision stop; (9) edit needed outside {clut §1 lines, menu E1 needle
list, logo :919 comment insert, doc retype rows} ⇒ STOP-6 grammar, re-plan; (10) R-c already typed
with landed wants ⇒ anchor swap rides ONE commit; (11) ±0 got α=255 vs want α<255 at `:234/:235` ⇒
sampler composites alpha ⇒ structural readback-model break — STOP, NOT a retype.
**12. NEW:** the v10 batch changed composite/capture/canvas trio values at landing (check §1(7)) ⇒
the card's zero-pin-move promise (intake §2 explicit; a3-fix §8 "no zero-pin-move promise breaks")
is BROKEN upstream ⇒ **STOP-and-escalate to Scott — do NOT retype pins, do NOT absorb new values.**

## 7. Commit spec

- **E1 own-path list:** `host/gx/dl/gx_logo_clut.h`, `host/gx/dl/gx_menu_driver.cpp`,
  `docs/p3-rd-tree-1.md`, `docs/p3-rc-prep-1.md`, `docs/p2-seq9-datum-1.md`.
  **E2 own-path list:** `host/gx/dl/gx_logo_driver.cpp` (+ receipt doc rows per card §4 printed-fnv
  rows). Add by path ONLY — no `git add -A`, never stage the 13 dirty v6 files, never stage
  `external/pso-decomp` or `build/`.
- Message skeleton (per commit):
  `P3-A3FIX-E1 (SEAT 2, a3-fix, 1ev/cap3, HEAD <sha> same-turn): V-bitrep gxh_rgb5a3_rgba8 per p3-a3-fix-1 §1b (owner conviction 2026-11-30: bit15=1 opaque RGB555 / bit15=0 RGBA444); §1a oldpol snapshot + §1c le5a3 canary pin oldpol; 6 menu PACK §2c paste (rb-integration §1); RB_CANARY_MAX 7->8 id8=CA-A3-2; anchor retypes bank/box/page + 32/34 slots; Claims==stat: <exact own-path list>`
  (E2 commit: same grammar, `P3-A3FIX-E2`, content = :919 comment insert + battery receipts +
  L7-P4 print TI/CANARY actuals vs 0.2625/0.6851.)
- Claims==stat MUST equal `git show --stat` file list exactly, 1 commit per event.
- No push, no amend (drift = append-only disclosure in next touch), no kanban. Scott Lowry
  identity. Zero builds except battery runs at E2; submodule read-only @`8369a016f`; disc paths
  never printed; `/tmp/a3_pair` never committed.

**TODO-verify (landing-dependent, NOT runnable at write):** §1(1) `LAND`-sha disjointness grep and
§1(7) v10 landing-receipt trio grep (`docs/p3-repin-426-8.md` absent at write — batch unlanded).
All other §1 commands were executed this turn at `6c4dbda` and passed (band `2897ed4..6c4dbda`
non-docs = EMPTY; all needles ==1; oldpol 0; trio rows present; driver 42/1780/md5-match).

**DRIFT DISCLOSURE (commit step, honest correction per 63c9ca6/87a7973 grammar; amend forbidden):** receipt commit `fe104dc` stat = 2 files — my own-path add staged ONLY this doc, but a sibling lane's pre-staged `docs/p3-t6a-seat-brief-1.md` sat in the shared index and rode the commit. Claims==stat for this doc stands (190 lines here); t6a file content untouched by this lane, flagged for its owner/integrator.

Discipline (this brief lane): zero builds; pre-check greps via `git show HEAD:` only; working tree
never read; own-path add exactly 1 file; no -A/amend/push; no kanban; Scott Lowry identity;
submodule untouched @`8369a016f`; disc paths never printed.
*Claims==stat: docs/p3-a3fix-seat-brief-1.md*

DIRT-STATE ERRATA (2026-12-01, from f82e564): rows citing expect 13 M now read expect 0 M + untracked build/; 13 baseline files landed in REPIN-V11-SEAT; failure-branch checks recompute accordingly. Authoritative command: git status --porcelain | grep -c '^ M' == 0.
Stale rows in this file: L90, L171. Intake HEAD 2c22284 re-resolved same-turn; own-path append-only, zero-build, Scott Lowry identity.
