# P3-T2-ARM-1 — pre-inked T2 arm card: run verbatim the moment R-c lands (window ~15:15; ZERO-BUILD; trigger only — brief is authority)

GOAL (paste-ready): `Execute docs/p3-t2-seat-brief-1.md (49c7d30) VERBATIM at landing HEAD — brief = authority, this card = trigger only. SEAT 4 T2 FULL, E1+E2 typ2/cap4, HARD CAP 50 min, PARTIAL-at-cap with NOT-seat-ready rows; post-landing consolidation per docs/p3-t2-consolidate-1.md (acaa1ca).`

## 1. R-c landing verify (tip = landing; all rows must match)

```bash
cd ~/Hermes/pso-metal && git rev-parse --short HEAD                       # landing HEAD <L> — record in wake receipt
git log -1 --format=%s | grep -c 'RC-RESEAT'                              # expect 1 (P3-RC-RESEAT-1 grammar, 6c4dbda §7 message skeleton); 0 => t2-brief P5 pattern `git log --oneline -30 | grep -m1 -iE 'P3-RC-SEAT|R-C.*SEAT'`; both 0 => §4 row 1
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF '#define RB_CANARY_MAX 12'  # P6 content gate == 1 (authoritative if subject drifts); 7 => a3-fix unlanded; 8 => a3-fix-only, R-c unlanded => §4 row 1
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -c 'CHECK('            # expect 9 (8 = 13/13 legs pre-R-c; R-c adds the +1 two-source chrome-page fnv CHECK = 14/14 legs; TRUE menu 14/14 = run.sh printf only — ledger §0: file grep ≠ menu meter)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | grep -cF 'A88C5A36'         # P7 paste proxy >= 1; == 0 => R-c §8.1 page-anchor not landed => §4 row 1
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('            # expect 42 naive — driver UNMOVED by R-c (rc brief §5 Δ0 / MUST-NOT)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -cE '^\s*CHECK\('      # expect 41 call-site-anchored (CA-A3-1); ≠42/41 => STOP, never type around
git show HEAD:docs/p2-seq9-datum-1.md | sed -n '161,163p'                 # trio byte-exact doc rows: composite c5dbc75d…/18011 B · capture d5ede9bb…/29799 B · canvas 0da56e92…/12082 B
git log -1 --format=%B | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'            # declared-pin-move exception: rc brief declares ZERO legitimate trio moves (§6 stop-8 MUST-NOT pins; V-bitrep decode change must not touch trio) — a moved sha is accepted ONLY if explicitly named in this landing msg; any other move => §4 row 3
git show HEAD:host/bringup/waiver-header.sha256 | cut -c1-8               # expect 93f0e5fa STABLE (full 93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0); d4382fcd => v8-batch unlanded; any other => waiver law §6 => STOP
```

## 2. Prior state (verified same-turn at write-HEAD `b14dbad`)

- `git merge-base --is-ancestor f82e564 HEAD` YES — REPIN-V11-SEAT landed.
- a3-fix landing grep: `git log --oneline | grep -m1 -E 'P3-A3FIX-E[12]'` (fe104dc §7 grammar; rc-arm-1 §1 row-2 'A3FIX' subject grep suffices). At `b14dbad`: `:57` reads `RB_CANARY_MAX 7`, `A88C5A36` grep == 0 ⇒ a3-fix + R-c UNLANDED — card armed and waiting. R-c lands only atop a3-fix (rc-retype §8.5 hard order); R-c landed with zero A3FIX rows in history ⇒ double-dispatch anomaly ⇒ STOP-escalate.
- 0-dirt baseline (post-`f82e564` world): `git status --porcelain | grep -c '^ M'` == 0 (authoritative command per `acaa1ca` dirt-errata — the 'expect 13 M' rows are stale); `??` = 5 `build/` dirs + live sibling docs in flight.
- `git ls-tree HEAD external/pso-decomp` == `160000 commit 8369a016f5f2ca900945c77e2c43a31989e13975` — gitlink unchanged, checkout untouched.

## 3. Dispatch (all §1 pass => paste GOAL verbatim; brief = authority)

- Authorities with write-time shas (`git log --oneline -1 -- <path>` @`b14dbad`): goal = `docs/p3-t2-seat-brief-1.md` **49c7d30**; landing checklist = `docs/p3-t2-consolidate-1.md` **acaa1ca** (= c4024e3 + dirt-errata stamp, latest row for that path). RE-RESOLVE-AT-WAKE: re-run `git log --oneline -1 -- docs/p3-t2-seat-brief-1.md` and `git log --oneline -1 -- docs/p3-t2-consolidate-1.md`; if either sha moved, use wake value (sheets may gain errata between ink and wake).
- R-c landing satisfies t2-brief P5–P7 (RB_CANARY_MAX 12, menu 14/14 printf, A88C5A36 proxy); T2 itself consumes ZERO canary ids (§5 pin law).

## 4. Abort rows (any mismatch => do NOT dispatch)

1. R-c stopped/unlanded (§1 row-2 AND row-3 both fail) ⇒ T2 stays PARKED, chain halts at R-c; dispose R-c stop-datum per `docs/p3-rc-consolidate-1.md` (acaa1ca-wave latest 7280ea3); re-arm this card at R-c landing.
2. a3-fix E2 receipt deviation >0.005 (actuals vs TI 0.2625 / CANARY 0.6851) ⇒ ESCALATE FIRST — no dispatch of R-c, hence none of T2; never seat atop a deviated baseline (`5913b8b` §1 branch B routing).
3. Moved undeclared pin — any trio sha/size, gitlink, or waiver differs from §1 row values without being explicitly named in the R-c landing msg ⇒ STOP-census per `dd560ff` §2 zero-pin-move promise / §4 stop-12: escalate to Scott, never retype/absorb.

Cites ancestor-of-write-HEAD `b14dbad` verified same-turn: `f82e564` `49c7d30` `c4024e3` `acaa1ca` `6c4dbda` `935b38a` `7280ea3` `dd560ff` `fe104dc` `9f67daf` `10ee3ac` YES; `93f0e5fa` = waiver-LAW value, never ancestor-claimed. Discipline: no -A, no amend, no push, no kanban, no builds; Scott Lowry identity; committed reads via `git show HEAD:` only; working tree never read as source; submodule gitlink `8369a016f` verified same-turn, checkout untouched; disc paths never printed; local_assets path-class only; live sibling docs (p3-rc-arm-1 wrapping, p3-dirt-stamp lane files) stayed out. Claims==stat: docs/p3-t2-arm-1.md (1 file)
Drift disclosure (own-path, no amend): write-step HEAD `10ee3ac` moved mid-lane to `b14dbad` = DIRT-ERRATA stamp wave (20 docs-only commits, zero code delta); all §1/§2 absolutes re-verified identical at `b14dbad` (42/41, `:57`=7, CHECK 8, A88C5A36==0, trio rows :161-163, waiver 93f0e5fa, gitlink 8369a016f, 0 M).
