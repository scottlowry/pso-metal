# P3-T2-STALL-DATUM-1 — T2 seat-stall datum (post-hoc, zero-build)

Date 2026-12-02. HEAD at write: `0eeaa9d` (re-resolved same-turn at write AND commit-step). Zero-build — no make/ninja/run.sh/preview/binary, no build/ writes. Read-only evidence: the two dead-T2 delegation transcripts (`~/.hermes/profiles/pso-decomp/cache/delegation/live/deleg_3ba61463/task-0.log` + manifest, `deleg_3d4dfc5a/task-0.log` + manifest) and the integrator takeover commit `305c9e4` (`git show` committed-read). T2 seat is the T2 title-scene rung under host/bringup — this doc touches ONLY `docs/`; host/ working tree (T3 seat live, 3 dirty host/bringup files at write: gen_ladder9_trial.py / ladder7_run_prelude.h / ladder7_seam.cpp) NEVER read as source, staged or touched. No -A, no amend, no push, no kanban, no builds. identity user.name 'Scott Lowry' user.email 'Scott@ScottLowry.net'. Disc paths never printed.

## 1 — The two dead T2 seat attempts (comparison)

| | Attempt 1 | Attempt 2 (retry) |
|---|---|---|
| delegation id | `deleg_3ba61463` | `deleg_3d4dfc5a` |
| model / provider | Inkling-2-Mini-oQ4e-mtp / custom:m3u | Inkling-2-Mini-oQ4e-mtp / custom:m3u |
| dispatched | 2026-12-02 12:00:31 | 2026-12-02 12:33:48 |
| killed (status=interrupted) | 12:33:20 | 13:01:15 |
| total runtime (per transcript `duration=`) | 1968.75s (~32.8 min) | 1647.35s (~27.5 min) |
| minutes-since-dispatch at kill | 32.8 | 27.5 (both < 40-min cap) |
| tool-call lines (api_calls, tool-call lines == result lines) | 31 (31 results, 1 think, 1 assistant) | 16 (16 results, 0 think, 0 assistant) |
| phase at kill | mid sheet-reads — reading `docs/p3-t2-presheet-1.md` §9/§10 (`sed -n '322,530p'` + §2 `sed -n '98,162p'` + §3 `sed -n '161,242p'` + read t2_presheet_9.txt) and `host/bringup/gen_ladder9_trial.py` (`sed -n '1,80p'`, `sed -n '80,140p'`) | mid sheet-reads — reading `host/bringup/gen_ladder9_trial.py` (12:36:16), `host/bringup/hg3_trial_seam.cpp` (12:47:40/12:47:47), `host/bringup/include/ladder9_trial_prelude.h` (12:47:33), `host/bringup/prs_support.cpp` (12:51:08), `host/bringup/bringup.mk` (12:40:11) |
| longest silence gap (no tool result, no think line) | 489s (~8.2 min): 12:14:08→12:22:17 — recovered, work continued; second gap 370s (~6.2 min): 12:24:15→12:30:25 (think line) | 607s (~10.1 min): 12:51:08→13:01:15 — final gap, never recovered |
| final error line | `Operation interrupted: waiting for model response (16.1s elapsed)` | `Operation interrupted: waiting for model response (606.8s elapsed)` |
| steer attempt | none visible in transcript | one — did NOT land: `[steer did not land — the subagent finished before it could be delivered: FINAL ORDER — minute 24/40, host/ still clean, second read-trap. Next 4 minutes: type every hunk you already know (generator chs2/S8, prelude H2, seam H3a/H3b, FIX rows 3/5/7/8/9, EV-2 retype line, title_scene_instance def).]` |
| hunks typed | 0 — no file writes; all 31 calls were git/read/search | 0 — no file writes; all 16 calls were git/read/search |
| host/ at kill | clean of this attempt (no writes; host/ dirty set belongs to the live T3 seat) | clean of this attempt (no writes; host/ dirty set belongs to the live T3 seat) |
| manifest status | `interrupted` | `interrupted` |

Notes on the pre-asserted shape (both: mid sheet-reads, provider black-hole after 10+ min silence, zero hunks typed, host/ clean at kill): attempt 2 matches exactly (607s final silence, 10.1 min, zero hunks). Attempt 1's longest measured gap is ~8.2 min (not 10+) — the 10+ min figure is NOT uniformly supported by the transcripts; attempt 1 died on a 16.1s model-response wait at the very end after surviving the 8.2-min hole. Both attempts: zero hunks typed, no think lines for attempt 2 (attempt 1: a single think line after its 6.2-min hole), and host/ clean of the dead attempts (the 3 dirty host/bringup files in the live tree are the T3 seat's, never touched here).

## 2 — STALL SIGNATURE (class signature for future seat briefs)

```
STALL (T2 seat-stall class):
 silence > 5 min after the last tool result, with no think lines,
 no hunks typed, host/ clean,
 and minutes-since-dispatch < cap (i.e. NOT a cap-stop).
Death shape: "Operation interrupted: waiting for model response (Ns elapsed)"
 with Ns >= 5 min, or the death-adjacent black-hole gap (~8-10 min) with
 zero subsequent tool results.
```

Measured: attempt 1 = 489s max gap + 16.1s final error (~32.8 min dispatched, 31 api calls); attempt 2 = 607s final gap + 606.8s final error (~27.5 min dispatched, 16 api calls). In both: the seat was mid sheet-reads (owning-sheet section reads, not verification), zero hunks typed, zero think-line activity across the black-hole, and the manifest recorded `interrupted`.

## 3 — TAKEOVER economics (same turn, integrator-typed)

- Integrator typed the T2 leg directly under the one-seat law: `305c9e4` (P3-T2-SEAT-1), committed 2026-12-02 13:14:00 (-0800).
- Economics: ~13 min from attempt 2's kill (13:01:15) to the commit; ~40 min from attempt 2's dispatch (12:33:48); ~40.7 min from attempt 1's kill (12:33:20); the two dead attempts together consumed ~60 min of the turn (12:00:31→13:01:15) for zero typed hunks.
- Landed content (5 files, claims==stat): host/bringup/gen_ladder9_trial.py, host/bringup/include/ladder9_trial_prelude.h, host/bringup/include/ladder7_run_prelude.h, host/bringup/hg3_trial_seam.cpp, host/bringup/bringup.mk — H1a tts SRC entry + H1b keep-slice (EV-2 retype bare `update_menu_cursor` as typed; §10 H2 shift :130→:135) + §2.2 prelude carriers + H3a silent counters + H3b §9.1 loader (FIX rows 3/5/7/8/9) + §9.6 mk prereq pair + mkfix 58816c2 + TLobby::reset_counter + EV-4 title_scene_instance def.
- Verified at commit: run.sh rc=0 BRINGUP GREEN 15 EXIT=0/14 legs; hg3_trial 63/63 (label 64 UNMOVED); E2-synth receipts (SYNTHETIC banner, T2-S1 fnv1a64 0xFC1F1EB79CB71A66 two-source match, T2-S2 count 1 bound 1/21, walk end == file end); preview subjects menu 1/logo/logo-genuine/frames-genuine 0 failures (19/19 + 13/13); ld:lobby.init_title_scene seam count 1; test vectors :118/:395 byte-ident. Zero pin/waiver/gitlink moves.
- Contrast: two Inkling mini-class seat attempts (31 + 16 api calls, ~60 min wall, 0 hunks) vs one integrator pass (~13 min from kill, 5 files, battery GREEN). The mini-class seat is the bottleneck, not the rung.

## 4 — TAKEOVER RULE (for future seat briefs)

**Second black-hole on the same rung = the integrator types directly.** Do not dispatch a third mini-class seat to re-read the same sheets; the black-hole is a model/provider property, not a brief defect, and re-dispatching re-pays the same ~30 min. The successor seat (the one that actually lands the leg) gets a STALL LAW clause in its brief (see §5).

## 5 — Guidance for seat briefs to mini-class (bound read set / gates / takeover)

1. **Bound read set.** Name every file the seat may read, up front, in the brief. Attempt 2's retry goal said "do NOT read any doc other than the two named below" and it still read 6+ more files (seat-brief, presheet sections, gen_ladder9_trial.py, hg3_trial_seam.cpp, ladder9_trial_prelude.h, prs_support.cpp, bringup.mk, wakeprep §2/§3). The brief is the only enforcement: enumerate the read set, and treat any read outside it as a STOP.
2. **First-hunk minute gate.** Set an explicit first-hunk deadline — e.g. first hunk typed by minute 10 of dispatch; first-hunk-or-abort by minute 20. Attempt 2's steer ("minute 24/40 … type every hunk you already know") arrived only as an undeliverable steer and did not land; a self-imposed gate the seat can see beats an out-of-band steer that races the death.
3. **Takeover deadline stated up-front.** State in the brief: the cap (e.g. 40 min), the black-hole detection rule (5+ min silence after a tool result, no think lines), and that a second black-hole on the same rung is the integrator's to type — the seat must self-abort with a partial receipt, not re-read. State the takeover window so the integrator knows the rung is dead-and-owned, not merely stalled.
4. **Retry-brief pattern.** For retries: bake integrator-verified facts into the goal (head/meter values) so the seat does not re-verify, and name the exact two docs as the read set. Attempt 2 did exactly this for the first two docs — it worked as far as the two reads — but the seat still blew past the read set; the read-set bound must be in the enforcement clause, not just the goal prose.
5. **Stall-law clause for the successor seat.** Any seat that inherits a black-holed rung gets: STALL LAW — self-abort with a partial receipt on 5+ min silence, no re-reads beyond the bound set, never loop on the same sheet, and if the rung has been black-holed twice the seat must NOT re-dispatch — it hands the rung to the integrator.

## 6 — Claims==stat

`docs/p3-t2-seat-stall-datum-1.md` (1 file). Transcript paths quoted as `~/.hermes/profiles/pso-decomp/cache/...` form only; host/ untouched; no builds; no -A/amend/push/kanban.
