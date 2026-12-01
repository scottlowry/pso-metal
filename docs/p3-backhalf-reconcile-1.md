# P3-BACKHALF-RECONCILE-1 — cross-sheet semantics reconciliation, fleet law: T4/T5/T6b/T7/T8/T9a/T9b gating vs §8 merged into one truth table; numbered errata folded back into owning cards (append-only) or left RECOMMENDED for integrator (2026-12-01)

Reconcile lane (ZERO-BUILD). Repo HEAD `31c7042` verified same-turn (`git rev-parse HEAD`; HEAD
re-checked at each commit step — drift disclosed there). Submodule gitlink `8369a016f` same-turn
(`git ls-tree HEAD external/pso-decomp`; checkout never read). All card reads = `git show HEAD:`
blobs; working tree read only via `ls host/bringup/local_assets` path-class listing (bytes never
touched); `docs/` clean per `git status --porcelain` this turn ⇒ no sibling held an uncommitted
edit on any folded file. `docs/p3-t6b-intake-1.md` NOT at HEAD (sibling lane owns it, unread).
Cards consumed IN FULL this turn: `docs/p3-t45b-intake-1.md` (01508f3), `docs/p3-t5-presheet-1.md`
(9e752df), `docs/p3-t4-synth-presheet-2.md` (718b545), `docs/p3-t9a-intake-1.md` (f693125+457a1a7),
`docs/p3-t9b-intake-1.md` (85f0124), `docs/p3-t78-intake-1.md` (5f75f60); sections: p3-t6-presheet-1
§7, p3-t6a-intake-1 §1–§3, p3-morning-pack-1 §8, p3-supply-ask-1 §SUPPLY-CURRENT A-1/A-2/A-4 + C-8,
p3-t4cleared-errata-1 (prior stamp — pointers honored, none restated).

**Live re-verification @`31c7042` THIS turn** (every folded needle `git show HEAD:<path> |
grep -cF` = **count==1**, listed per erratum): hg3 truth 63 / label 64; g9_log cap still 256 +
`p9_counted_scene_mint(5)` absent (T3/T8c unlanded); `pso_input_pump_live = 0` def @
`input_state.cpp:41`, ZERO `= 1` flip-assign sites repo-wide; `host/gx/dl` zero title files;
no `Title_eng` in local_assets listing (supply A-2 census 0/12 stands); morning-pack §8 contains
ZERO cites of `p3-t4-synth-presheet-2` (row-8 authority pointer stale, = R1).

## 1. MERGED TRUTH TABLE — one row per back-half rung

| rung | verdict (reconciled) | real blocker(s) | authority |
|---|---|---|---|
| **T4-synth-subset** (row 8) | **SEAT-READY YES on paper** — era re-anchor HOLD CLEARED @`8369a016f`; queue HOLD only | B1 v8/v9+linked-probe · B2 T2/T3 seats (live: hg3 63, cap 256) · B3 brand-knob/T6a first-lander needle state · B4 k4 11-vs-12 + SG-3 golden → pinned at landing receipt (E4) | presheet-2 §1/§5 (`718b545`) supersedes link-surface-audit T4 HOLD; t45b card-1 (E1) |
| **T5-capture** (row 9) | **PREREQ — NOT SEAT-READY**; fully pre-typed once T4 lands | T4 landing receipt (k4 figure **11/12 — promise verified, no number conflict**, §4 diff below; SG-3 wire-stream golden — one-sided assumption, closed by E4) + v8; row order 8→9 | t5-presheet §6 (`9e752df`) × presheet-2 §3 (E3) |
| **owner eyeball** (row 10) | schedulable **after §8 rows 1–9 only** — "post-queue" means rows, not the banked chain (E2) | none for shape/wave/motion + view_scale settlement; era-pixel acceptance stays **STOPPED pending `Title_eng` bytes** (A-2; re-verified absent this turn) | morning-pack §8 row 10; supply-ask A-2/C-8; t45b §3 exit row |
| **T6b** | **NO CARD AT HEAD** — sibling `docs/p3-t6b-intake-1.md` in flight; no §8 row | 286-flip **CODE** seat (pump_live=0, zero flip-assign re-verified) + t6 §7.2 corrected G-3 `{97}` payload + post-w32 press window (7.3 law) | t6-presheet §7.2/§7.4; t78 §3 (T6b = hard prereq of T7) |
| **T7** (nav/confirm) | HOLD — card landed, banked **after §8 row 10**, no §8 row | chain `285→286(code)→T6b→T7`; T6a NOT a prereq (t78 §3); deltas authoritative **+10**; absolutes stale-by-queue (E5) | t78 §2/§3 (`5f75f60`) |
| **T8a/b/c** | HOLD — banked after T7 | T7-landed state; deltas **+3/+3/+2**; frame-32 reachability resolves to **T3's fade-IN ctor mint, not T8's fade-OUT twin** (twin-trap guard) | t78 §2/§3 |
| **T9a** | **GO = paper/typing verdict ONLY** (card complete, intake greps done); execution HOLD, banked after row 10 | gate chain T6b/T7/T8 + 285/286-code **carries no §8 row** (ERRATA-4 §D); chain-landed markers REQUIRED at seat: cap 512 + `p9_counted_scene_mint(5)` count==1 (live 256/0); landing 108/109 illustrative (E6) | t9a §1/§2/§7 (`f693125`+`457a1a7`) |
| **T9b** | **PAPER-UNGATED / CODE-STILL-GATED**; `seat_ready: HOLD` | 286 pump-flip CODE seat (re-verified this turn) + the T8→T9a line under it; meter baseline closed-form n286=8 | t9b §2 (`85f0124`) (E7) |
| **pin bump** (row B) | HELD at `8369a016f` | upstream #432 land-or-die | morning-pack row B; t45b §4 |

## 2. ERRATA — FOLDED into owning cards this lane (append-only, own-path, each needle count==1 @`31c7042`)

1. **E1 / t45b §2 stop-4 + header HOLD rows are STALE** superseded by presheet-2 CLEARED verdict.
   Stop-4 premise "old-pin `6b38b53837` cites are STALE-PIN (link-surface T4 HOLD row); drifted
   range without mapped twin ⇒ STOP" cannot fire on paper — presheet-2 §1 machine-cleared zero
   unmapped needles; §4 stop-4 self-states "DISCHARGED by §1". Header "Link-surface HOLD honored"
   now binds ONLY the owner-supply half (pixel/footage legs), never era-re-anchor. Seat same-turn
   re-extract duty (B4/E4) carried. Folded into `docs/p3-t45b-intake-1.md` §7.
2. **E2 / t45b §3 exit row "post-queue, 0 events"** ambiguous vs banked chain: row 10 = post-§8-rows
   1–9; T6b/T7/T8/T9a/T9b land AFTER the eyeball with no §8 rows. Folded same card §7.
3. **E3 / t5-presheet §6 PREREQ-T4** — k4 intake figure: **no conflict** (t5 "**11 or 12**" ≡
   presheet-2 "land k4 = 11 … or 12" ≡ t45b card-1; terminal 12–14 ≡ ps2 "terminal 12-14"). Real
   gap: t5 assumes T4's receipt supplies "SG-3 wire-stream golden" — presheet-2 never promised it
   ⇒ pointer to E4 fold + §2 gate wording corrected. Folded into `docs/p3-t5-presheet-1.md` §7.
4. **E4 / t4-synth-presheet-2 landing-receipt contents** — one-sided promise: receipt MUST print
   SG-3 wire-stream color0-stream fnv (f=0..120) + per-anchor emission-list fnvs (the exact
   baseline t5 §2 greps against), alongside the k4 11/12 grep figure. Zero meter change. Folded
   into `docs/p3-t4-synth-presheet-2.md` §6.
5. **E5 / t78 §2 absolutes** ("ledger card `70 + n286`", terminal "`88 + n286`") embed pre-ERRATA-3
   (66-baseline) grammar; t9a §1 recomputed post-ERRATA-3 serial (T7 landing 95, T8 terminal
   **103/104**, T9a landing **108/109** — matching t9b independently) supersedes as current
   illustrative. Deltas identical across cards (+10/+3/+3/+2; t9a "T8 +8" ≡ t78 sum) ⇒ no delta
   conflict; series-divergence 96-vs-103 at same junction flagged + pointer folded into
   `docs/p3-t78-intake-1.md` §8.
6. **E6 / t9a "GO"** — GO is a typing/paper verdict (per f693125 §7), never a start-now signal:
   execution sits on the same banked HOLD chain as T7/T8/T9b; first gap in that chain is the
   **unlanded T6b card** (sibling owns it; not fabricating). Folded into `docs/p3-t9a-intake-1.md` §9.
7. **E7 / t9b §2** — same-turn re-verification stamp at `31c7042`: pump_live def 0 + zero flip-assign
   sites ⇒ CODE-STILL-GATED verdict unchanged; §7.2 row-11 citation stays cite-not-re-arbitrated.
   Folded into `docs/p3-t9b-intake-1.md` §6.

## 3. RECOMMENDED-ERRATA — NOT folded (ownerless-to-me or authority files; integrator applies)

1. **R1 / p3-morning-pack-1 §8** — row 8 "sheets" cell cites `t4 presheet + bfa03cd §2` but omits
   `docs/p3-t4-synth-presheet-2.md` (`718b545`), now the T4 seat's byte-hunk + SEAT-READY authority
   (zero `p3-t4-synth-presheet-2` cites in §8 — verified this turn; t4cleared-errata already stamped
   the pointer stale). Additionally: §8 has **no rows for T6b/T7/T8/T9a/T9b/286-code** despite six
   landed cards queueing on them — recommend an appended §8-banked sub-table (rows 11+), wording fix
   row 10 "post-queue"→"post-rows 1–9". Morning-pack has no live owner named to me; §8 is the fleet's
   governing queue — append-only fold deferred to integrator.
2. **R2 / p3-t6a-intake-1 §1** — "285/286 flip seats land AFTER T5 per morning-pack §7.2 rows
   10.5/10.6" cites non-governing §7 text (§8 preamble supersedes; ERRATA-4 §D). Conclusion
   unchanged (flip post-T5 either way) — stale pointer only. t6a not in this lane's fold set.
3. **R3 / p3-supply-ask-1 §SUPPLY-CURRENT** — no edit needed: rows A-1/A-2/A-4 + C-8 verified
   CURRENT post-CLEARED (paper re-anchor clear flips no pixel gate; C-8 walk stays synthetic).
   Listed as checked-clean so the truth table's supply column isn't read as a pending correction.

## 4. Diffed numbers (task check-1) — no k4 conflict

t5 §4/§6 "11 or 12" ≡ presheet-2 §3 "land k4 = 11 (SG-1/2/3/5 + SG-R1/2/3/5 + HOLD-a3×3) or 12
(+SG-4-partial)" ≡ t45b card-1 (OQ-1) ≡ morning-pack row 8 "k4 TBC — pin at landing receipt".
Terminal: t5 "+1–2 ⇒ terminal pinned at THIS receipt" ≡ ps2 "terminal 12-14". Deltas chain across
T7/T8/T9a/T9b agrees (E5). **conflicts found = 5** (E1 stale-HOLD ×1, E3/E4 one-sided golden
promise ×1, E5 absolutes-series divergence ×1, E2 post-queue ambiguity ×1, R2 stale-pointer ×1);
R1 = queue-completeness gap (recorded, folded nowhere).

Discipline: zero builds, zero launches, zero gens, zero era reads, zero disc reads; disc paths
never printed; local_assets path-class only; submodule checkout + gitlink @`8369a016f` untouched;
13 dirty v6 files never read/touched; sibling-owned files untouched (t6b-intake never opened;
t2/t3 presheets not edited — their SHIFT-fold appends, if any land, sit under this lane's cites,
which were taken from HEAD blobs at `31c7042`); folded cards edited append-only via their own
paths, one commit per file; no -A, no amend, no push, no kanban; Scott Lowry identity.
*Claims==stat: docs/p3-backhalf-reconcile-1.md*


## 5. COMMIT-STEP DRIFT DISCLOSURE + TRUTH-TABLE DELTA (fleet law; first commit `8b3753c` authored
at `31c7042` — its message header carries an unresolved %s placeholder from a tool quoting glitch;
file content unaffected. HEAD moved mid-lane via two sibling doc-only commits, re-verified same-turn)

- **T6b card LANDED mid-lane** `7329b6c` (sibling; read from HEAD blob this turn): §7 verdict **HOLD**
  — paper-complete, era-correct; blockers = v8+v9 code unlanded (probe-red baseline §E), T3 code
  unlanded (cap 256), 285/286 flip code unlanded (zero flip-assign sites, hg3 63). Intake **81/82**,
  land **+4 ⇒ 85/86** — EXACTLY matches t9a §1 serial used in E5/E6 ⇒ truth-table T6b row supersedes
  to: rung T6b | HOLD (card landed `7329b6c`) | blockers v8/v9+T3+286-code, all queue-line | authority
  t6b §2/§6/§7 × t6 §7.4. All "T6b card unlanded" phrases in §1/E5/E6/E7 were true at cited
  `31c7042`; this line governs at `807c1c5`+.
- **v9 seat STOP datum `807c1c5`**: linked probe leg 6 gxdl4 RED (GC_Mtx class, #34/#35) ⇒ every
  "v8/v9+probe GREEN" precondition row in this table (T4 B1, T5 stop-2/4, T6b/T7/T8/T9a/T9b chain
  heads) is now CONFIRMED-UNSATISFIED, not merely pending — verdicts unchanged (all already HOLD /
  queue-blocked); v7-v9 typed set STANDS per that datum.
- Untracked `docs/p3-era-color-census-1.md` appeared mid-lane (sibling in flight) — never opened.
Claims==stat (this drift append): docs/p3-backhalf-reconcile-1.md (1 file, append-only)
