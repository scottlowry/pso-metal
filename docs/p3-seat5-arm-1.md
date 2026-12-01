# P3-SEAT5-ARM-1 — pre-inked seat-5 dispatch card: run verbatim the moment v11 lands (ZERO-BUILD; trigger only — brief is authority; format per `9f67daf` + `4917411` §4)

GOAL (paste-ready): `Execute seat-5 = merged v7→v11 batch as ONE commit, per docs/p3-wake-pack-1.md seat-5 row (fill sha via git log --oneline -1 -- docs/p3-wake-pack-1.md at wake; full brief text lives there — this card = trigger only). Gate = probe v3 as printed (a54e79c §4, v3+leg0b) + 426-9 leg-4c/all-gxdl-glue extension; battery = docs/p3-repin-426-5.md §5 VERBATIM; waiver 93f0e5fa (law value); HARD CAP 60 min, PARTIAL-at-cap with stop-datum; claims schema per wake-pack header.`

## 1. v11-landing verify (tip = landing; all four must match)
git log -1 --format=%s | grep -cE 'REPIN-426-9|REPIN-V11-SEAT'   # expect 1; 0 => unlanded => branch F, do NOT dispatch
git log --oneline -1 -- docs/p3-repin-426-9.md                   # TBD-verify: empty => sheet absent => do NOT dispatch; else record sheet sha
git show HEAD:docs/p3-repin-426-9.md | grep -n 'SEAT-READY YES'  # expect ≥1; absent => not seat-ready => do NOT dispatch
git show HEAD:docs/p3-repin-426-9.md | grep -c 'residual_unresolved==0'  # expect 1 (its verdict section); !=1 => PARTIAL/NO => re-author
# ARM-ERRATA-1 (integrator, 13:02): row-4 pattern was a schema-echo, sheet wording differs. AUTHORITATIVE check: git show HEAD:docs/p3-repin-426-9.md | grep -cE 'Zero UNRESOLVED|residual_unresolved==0' == 1 (passes at 6ede866:114 "Zero UNRESOLVED remain across all 14 gen-emitted TUs"). Row-3 SEAT-READY YES also passes. 2-file commit 6ede866 claims==stat verified (sheet + probe.sh, both briefed paths).

## 2. Prior state (re-verify same-turn at wake)
git merge-base --is-ancestor 62ac249 HEAD && echo OK             # stop-datum must be ancestor; NO => double-land => STOP-escalate
git status --porcelain | grep -c '^ M'                           # expect 13 (v6 seat dirt); ?? = 5 build dirs + transient sibling docs — expected, not corruption
git submodule status | grep -c '^ 8369a016f5f2ca900945c77e2c43a31989e13975'  # expect 1 (detached gitlink-synced); +/-/U => STOP
## 3. Abort rows
- v11 verdict PARTIAL/NO (§1 row-4 mismatch or no SEAT-READY YES) => do NOT dispatch; re-author v12 sheet instead.
- v11 sheet missing leg-4c probe => integrate probe from 426-9 §probe only, then dispatch; sheet silent on 4c => STOP.
- Any 4th consecutive stop => HALT seat chain, report to Scott; no v13 auto-dispatch.

Cites ancestor-of-HEAD `4917411` verified same-turn: 9f67daf 62ac249 a54e79c e460b59 54b974f 2230ba3 3305902 YES; 93f0e5fa = waiver-LAW value (C6), never ancestor-claimed. §2 absolutes re-verified @4917411: datum ancestor, 13 dirt, gitlink detached-sync, 426-9 ABSENT. Sibling docs p3-repin-426-9/p3-wake-pack-1 stayed out, cited read-only; no code files read; no -A/amend/push/kanban/builds; Scott Lowry identity; committed reads via git show HEAD: only. Claims==stat: docs/p3-seat5-arm-1.md (1 file)
