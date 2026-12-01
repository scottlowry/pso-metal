# P2-HG3-RUNGPREP-2 — rungprep-1 landing maps re-anchored at tip `cffc6f0`

Lane `t_rungprep2`, 2026-11-28. ZERO-BUILD sheet: no `make`, no test binary,
no `host/**` writes, no waiver pin, submodule READ-ONLY (`git show` at pin,
no checkout), board untouched, never pushed. **Append-only: `docs/p2-hg3-rungprep-1.md`
is untouched by this sheet and stays as landed at `d9012a9`.** This doc carries
ONE thing rungprep-1 lacks: host `file:line` numbers as of tip `cffc6f0`.

Intake (same-turn): pso-metal HEAD `a270e8c027bdfd2265b1903b660832b47f73d2b8`
(PM-METERS docs-only on top of `cffc6f024ed175bfc93d88752337d2e18989d1bd` —
`git diff --name-only cffc6f0 HEAD` = `README.md` + `docs/STATUS.md` ONLY, so
every host row below verified at `cffc6f0` is simultaneously exact at HEAD).
Submodule `external/pso-decomp` @ `6b38b538372ce6d9bba71d318709940398ae89d3`,
`git status --porcelain` empty (final same-turn, detached clean).
Files cffc6f0 moved (`git diff --name-only 190533e cffc6f0`): 4 docs,
`bringup.mk` (+9/−1), `f7_language.cpp`, `font_test.cpp`, `gen_ladder8_walk.py`,
`hg3_trial_seam.cpp` (+37/−2), `hg3_trial_test.cpp`, `hg3_walk_seam.cpp` (+23/−2),
`include/f7_seat.h`, `include/ladder9_trial_prelude.h` (+1/−1), `run.sh`.

Method: every rungprep-1 host row re-opened via `git show cffc6f0:<path>`,
needle-located by grep, then byte-pair-checked against the `190533e` blob
(old line vs new line content equality). **[=]** = hit exactly at cited line ·
**[→]** = content byte-identical, line shifted · files NOT in the changed list
above are byte-identical between tips by construction.

## 1. Errata table — rungprep-1 host cites at `190533e` → `cffc6f0`

| rungprep-1 row | §/cite | at `190533e` | at `cffc6f0` | status |
|---|---|---|---|---|
| `host/bringup/ladder7_seam.cpp` ctrl/kbd seams | §1 | :135-137 | :135-137 | [=] verbatim (`controller_stuff` :135, pump call :136, `update_keyboard_input_frame` :137) |
| `host/bringup/ladder7_seam.cpp` seat comment | §1 | :126 | :126 | [=] "only HG3-286+ probes flip it" |
| `host/bringup/include/ladder9_trial_prelude.h` reset decl | §2 | :54 | :54 | [=] |
| prelude `TAdScrollWinGC` carrier | §0/§1 | :75-77 | :75-77 | [=] `m_window` :77 |
| prelude `TAdAgreementBaseGC` carrier | §0/§2/§3 | :79-81 | :79-81 | [=] |
| prelude `TWindowCtrlMain` carrier | §0 | :102-104 | :102-104 | [=] |
| prelude `extern int g9_queued_destroy_calls…` | §0/§4 | :161 | :161 | [=] |
| `host/bringup/hg3_trial_seam.cpp` reset def | §2 | :119 | **→ :154** | [→] byte-identical |
| seam `TWindowCtrlMain::TWindowCtrlMain` stamp | §0 | :137 | **→ :172** | [→] byte-identical |
| seam `TObject::queue_destruction` (289's row) | §0/§4 | :140 | **→ :175** | [→] byte-identical |
| seam `TAdAgreementBaseGC` ctor (287's flip) | §2 | :141 | **→ :176** | [→] byte-identical |
| seam `TAdScrollWinGC` ctor + twins-stay-counted comment | §0/§1 | :142 | **→ :177** | [→] byte-identical |
| `host/bringup/hg3_heap_supply.cpp` stamp locals | §1 | :201 | :201 | [=] verbatim |
| heap_supply zero-block (285 batch target) | §1/§5 | :208 | :208 | [=] `memset(h,0,0x98)` |
| heap_supply 285-law twin row | §1 | :246 | :246 | [=] `g9_stamp_trio[1]++` |
| heap_supply gate disclosure + def | §4 | :254-262 / :263 | :254-262 / :263 | [=] file unchanged |
| heap_supply planted-`:F430` characterization | §4 | :257-260 | :257-260 | [=] (`F430` text :258; impl-1 CODE :266-267 — rungprep cited the comment span, valid) |
| `host/bringup/hg3_trial_test.cpp` HG3.279c expectation | §0 | :221 | **→ :229** | [→] "the ctor now STAMPS…" present |
| test HG3.284d census grammar | §2 | :237 | **→ :245** | [→] |
| test HG3.284i winctrl-root row | §3 | :251 | **→ :259** | [→] |
| test HG3.284l shipped-canary tail | §4 | :271 | **→ :279** | [→] verbatim tail matches |
| test HG3.280a/b store fires | §0/§2 | :288-297 | **→ :296-305** | [→] opener :289→:297, `on_agree()` :290→:298, `on_decline()` :295→:303 |
| test HG3.278a expectation | §0/§4 | :313 | **→ :321** | [→] verbatim |
| `host/bringup/ladder3_test.cpp` other queue_destruction counter | §4 | :157 | :157 | [=] |
| `host/bringup/crt0.c` W-POOL shape anchor | §1 | :42-43 | :42-43 | [=] |
| `host/input/include/pso_input.h` pump_live / era-reset / pad_press / pad_axes / key_report | §1/§2/§3 | :52 / :66 / :80 / :81 / :83 | same | [=] all exact (host/input/** unchanged) |
| `host/input/input_state.cpp` raw-store-defers injector | §1 | :121-122 | :121-122 | [=] |

Uniform shifts: seam **+35**, test **+8** (below the F7 insertion at new :138-143).
§0's "seam" rows are `hg3_trial_seam.cpp` (confirmed by §4's full-path cite).

**rungprep-1 cites ZERO rows** in `hg3_walk_seam.cpp`, `hg3_walk_test.cpp`,
`bringup.mk`, `link.mk` (grep of the sheet: no `walk_seam|walk_test|bringup.mk|link.mk`
hits), so cffc6f0's +23 in walk_seam and +9 in bringup.mk re-anchor nothing.
(`link.mk` lives at `host/link/link.mk`, unchanged; its `:15` HELD row belongs to
`docs/p2-font-f8-1.md`, not this sheet.)

## 2. New-gate audit for `cffc6f0` (does the F7 supply-window boot change anything for 285-289?)

1. **285 carrier: NO new gate.** `f7_supply_window()` (call `hg3_trial_test.cpp:143`,
   immediately after the S4 heap boot leg :135; def `f7_language.cpp:137-140`) mints
   the 0x40000 tmp_buf window through `f7t_alloc = mem_alloc` (`hg3_trial_seam.cpp:53-55`)
   — the era **sys-heap** chain (`memory.cpp:26-54` → `OSAllocFromHeap`, 284b law at
   test :135). `obj_heap` is untouched, so the §9 census 287's canary asserts
   (`g9_stamp_objheap_mints == 9`, `g9_stamp_sys_mints == 33` — stamp-scoped counters,
   test :243-245) is unpolluted; 284d-284l all PASS at cffc6f0 per the GREEN run.
   The 285 batch target `hg3_heap_supply.cpp:208` zero-block is byte-identical.
2. **286 deadzone legs: NO impact.** `host/input/**` byte-identical between tips;
   `pso_input_pump_live` has ZERO new hits in seam/test/walk_seam at cffc6f0 — 286
   stays the sole flipper (ladder7_seam.cpp:126 comment intact at :126).
3. **Positive for pump-driven legs:** the boot window survives golden-walk re-runs —
   each `load_fonts` chain acquires/releases tmp_buf via the verbatim
   `f7_tmp_buf_use_req/release` pair (`f7_language.cpp:143-159`), so 286/287 legs that
   re-run GMS pair-2 under the pump find the window supplied without a re-boot leg.
4. **287 keyboard-read note:** prelude `:118` `TLanguage::set_language` flipped
   stub→REAL at cffc6f0 (the prelude's ONLY changed line, outside every rungprep-1
   cite row). 287's B-law second half reads `controller_input_state.keyboard`
   (era :76), not TLanguage — no gating edge added.
5. **Stale embedded cross-refs (informational, in-source, NOT edited):**
   `hg3_trial_test.cpp:279`'s 284l string still says "seam :140 (HG3-289's row)"
   and `hg3_heap_supply.cpp:261` still says `hg3_trial_seam.cpp:140` — the seam row
   is **:175** at tip. The 289 seat visit must take line numbers from THIS table,
   never from those comments.
6. Reusable grammar: the F7f forked-Loud canary (test :462-470, `fork` + exit-9,
   LB-3) is now a shipped precedent for 288's planted-`default:` trip.

**Gating ledger, §5 batching table, and 1-build-event estimates: UNCHANGED** — no new
edge, no estimate re-price (285+286=2 / 287+288=3 / 289=1, floor 4, est 5-6).

## 3. Era-side re-verification at pin (drift-free proof, all same-turn)

14 anchors re-opened via `git show 6b38b538372ce6d9bba71d318709940398ae89d3:<path>`,
needle-hit at the EXACT rungprep-1 line every time:
`src/pso/ui/frontend/TAdScrollWinGC.cpp:93` (bank `cstick_y` read) · `:105`
(`close_window` def verbatim) · `src/pso/ui/frontend/TAdAgreementBaseGC.cpp:76`
(B-law packed-bank test) · `:129` (`set_selection_index(1)` default-decline) ·
`src/pso/ui/frontend/TAdSelectCurGC.cpp:43` (`switch (confirmation_result())`,
no-default posture anchor) · `:158` (confirm reads BANK, mask 4) ·
`src/pso/system/ControllerInput.cpp:322` (`cstick_y = -slot->substickY` ERA sign
flip) · `:336` (`(-31.0f) < cstick_y && cstick_y <= 31.0f` asymmetric deadzone) ·
`include/pso/system/task/TObject.h:124` (`m_flags |= QUEUE_DESTRUCTION`) ·
`src/pso/system/task/TObject.cpp:122` (sweep consumes the FLAG) ·
`src/pso/ui/frontend/TAdTrialAgreementGC.cpp:76` (wrapper `run_task`) ·
`config/GPOE8P/psov3/symbols.txt:22585` (`run_task__14TAdScrollWinGCFv`) ·
`:733` (`queue_destruction__7TObjectFv`) ·
`include/pso/ui/frontend/TAdScrollWinGC.h:36` (LAYOUT_ASSERT `0x54`).
Conclusion: all era cites in rungprep-1 §1-§4 remain valid line-for-line; only the
HOST column of the maps needed re-anchoring (table §1).

## 4. Method / honesty

Era reads: `git show <pin>:<path>` only; submodule never checked out/written;
intake + final same-turn `git status --porcelain` empty, `rev-parse` = pin. Host
reads: `git show cffc6f0:<path>` (and `190533e:<path>` for the byte-pair check) —
working tree never read as authority; untracked `build/**` dirt excluded.
Zero builds, zero test launches, zero `make`/`run.sh`/`gen_waivers`/gx; no waiver
header touch; no disc path printed (font assets by path-class only); no other file
edited; board untouched; nothing pushed. Claims==stat: exactly this docs file.
