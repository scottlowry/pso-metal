# PARTIAL HEADER — wave 20261202-18, lane M8 (CAP-FORCE 50-min)

**Status: PARTIAL — recheck content COMPLETE, commit pending.** Done: all rows
1-50 re-verified against HEAD blobs (table §1), T3-status correction (§0),
285-landed-facts verdict (§2), DISPATCH-READY (§3). Undone at this header: the
commit itself (runs immediately after this edit) and the final report (parent lane).
Nothing below the table was fabricated — every line traces to a `git show HEAD:`/
`git grep HEAD` re-run in this session.

---

# P3-HG3-285-RECHECK-1 — 285-landed facts re-verified for the 286-289 maps @ HEAD

Lane M8 (medium), wave 20261202-18. ZERO-BUILD: no make/ninja/run.sh/preview/binaries.
Repo pso-metal. Intake HEAD **8ab7cfd** (write-step: re-resolved at commit step); submodule
`external/pso-decomp` @ `8369a016f5f2ca900945c77e2c43a31989e13975` (ls-tree re-read).
Working tree NEVER read as authority: the six quarantined host/ files
(`gen_ladder9_trial.py`, `hg3_trial_seam.cpp`, `hg3_trial_test.cpp`, `ladder7_run_prelude.h`,
`ladder9_trial_prelude.h`, `ladder7_seam.cpp`) read via `git show HEAD:` only; hg3_heap_supply.cpp
also read via `git show HEAD:` per lane law (never working-tree). Never pushed, never staged
anything but this file, no -A/amend, no disc path printed.

## 0. T3 status — the brief's "T3 is not yet committed" is STALE

The brief (M8 card, fleet snapshot) says T3 is IMMINENT. Live HEAD shows T3 landed:
`eb8affe` (P3-T3-SEAT-1, 6 files: gen_ladder9_trial.py / hg3_trial_seam.cpp / hg3_trial_test.cpp /
ladder7_run_prelude.h / ladder9_trial_prelude.h / ladder7_seam.cpp — exactly the quarantine set;
meter 64/63 -> 68/67, g9_log 256->512, TTitleScene family added). Since eb8affe the tip moved
through docs-only ticks (152d4df, 8ab7cfd, 8767f66 — all docs-only, host/ untouched). Every row
whose expectation flips on the T3 landing is therefore **verifiable NOW at HEAD** — verified
below, never guessed. The brief's EXPECTED-AT-T3 category is stale and is NOT used below; rows
are marked HOLDS / STALE (with the specific class) / EXPECTED-AT-285 (not landed).

## 1. Row-by-row re-run (map anchor -> HEAD blob re-grep)

| # | rungprep row (map cite) | at HEAD | mark |
|---|---|---|---|
| 1 | prelude TAdScrollWinGC carrier :75-77, m_window :77, comment `method twins (285-289) stay counted` (§1/§0) | :75 struct / :77 m_window / :75 comment, count==1 | **HOLDS** |
| 2 | prelude TAdAgreementBaseGC carrier :79-81 (§0/§2/§3) | :79-81 verbatim (struct :79, ctor :80, `};` :81) | **HOLDS** |
| 3 | prelude TWindowCtrlMain carrier :102-104 (§0) | :150-152 (shifted +48 by T3's TTitleScene family) | **STALE (line drift)** — content verbatim |
| 4 | prelude `extern int g9_queued_destroy_calls, g9_runsls_calls, g9_noop_calls;` :161 (§0/§4) | :246 (shifted +85) | **STALE (line drift)** — content verbatim |
| 5 | seam TWindowCtrlMain stamp :137 (§0) | :266 (shifted; `p9_winctrl_stamp()` + note `i:winmain`) | **STALE (line drift)** — content verbatim |
| 6 | seam TObject::queue_destruction :140 (§4) | :269 (shifted; counter++ + `x:queue-destroy`) | **STALE (line drift)** — content verbatim |
| 7 | seam TAdScrollWinGC ctor :142 (§0/§1) | :271 (shifted; stamp form, `x:scroll-shell` + `x:scroll-mint` notes, "method twins 285-289 stay counted" comment) | **STALE (line drift)** — content verbatim |
| 8 | test HG3.279c scroll-shell expectation :221 (§0) | :228-229 ("the ctor now STAMPS the live window surface" present) | **HOLDS** |
| 9 | test HG3.280a/b store fires :288-297 (§0/§2) | :297-305 (opener :297, on_agree :298, CHECK :299-301, on_decline :303, CHECK :304-305) | **HOLDS** |
| 10 | test HG3.278a queue-destruction expectation :313 (§4) | :319-321 ("HG3.278a/S12 change-state 1 … queue_destruction counted deferral") | **HOLDS** |
| 11 | ladder7_seam ctrl/kbd seams :135-137 (§1) | :135-137 verbatim (`controller_stuff` :135, pump call :136, `update_keyboard_input_frame` :137) | **HOLDS** |
| 12 | ladder7_seam seat comment :126 (§1/§2.2) | :126 "only HG3-286+ probes flip it" | **HOLDS** |
| 13 | prelude :54 reset decl (§2) | :54 verbatim | **HOLDS** |
| 14 | seam :119 reset def (§2) | :248 (shifted; `g9_init_leg_calls[2]++; g9_note("i:reset-ctrl")`) | **STALE (line drift)** — content verbatim |
| 15 | test :237 284d census grammar (§2/§5) | :243-245 (CHECK :243, body :245; 33 sys / 9 obj / 30 entries; "8 winctrl roots + 1 handle") | **HOLDS** |
| 16 | test :251 284i winctrl-root row (§3) | :256-259 (CHECK :256, body :259; "Screen/Sub/ClipOut (:440-446) stay (c) COUNTED — the row twins 285-289 are stubs") | **HOLDS** |
| 17 | heap_supply :201 stamp-locals block (§1) | :213 (shifted +12; `m_alpha/m_state/m_close_timer` locals verbatim) | **STALE (line drift)** — content verbatim |
| 18 | heap_supply :208 memset zero-block (§1/§5) | :220 (shifted +12; `memset(h, 0, 0x98)` + "285 float state era-zero … ride the block" comment) | **STALE (line drift)** — content verbatim |
| 19 | heap_supply :246 trio[1] (§1) | :258 (shifted; `update_scroll_position — 285-law twin COUNTED, not faked`) | **STALE (line drift)** — content verbatim |
| 20 | heap_supply :247 trio[2] (§1/285-landing) | :259 (shifted; `reset_scroll — 285-law twin COUNTED`) | **STALE (line drift)** — content verbatim |
| 21 | heap_supply :254-263 gate def + :263 (§4) | :267-276 (shifted +13; `p9_teardown_flag_store_law` present, gate comment present) | **STALE (line drift)** — content verbatim |
| 22 | crt0.c :42-43 W-POOL shape anchor (§1) | :42-43 verbatim | **HOLDS** |
| 23 | pso_input.h :52/:66/:80/:81/:83 (§1/§2/§3) | :52 / :66 / :80 / :81 / :83 verbatim (pump_live, era-reset, pad_press, pad_axes, key_report) | **HOLDS** |
| 24 | input_state.cpp :121-122 raw-store-defers injector (§1) | :121-122 verbatim (`substickX`/`substickY` stores) | **HOLDS** |
| 25 | ladder3_test.cpp :157 other queue_destruction counter (§4) | :157 verbatim (`g_queue_destruction_calls++`) | **HOLDS** |
| 26 | prelude TLanguage :118 stub→REAL (§2.4, rungprep-2) | :168 (shifted +50; `TLanguage { static s32 set_language(s8); }` + REAL-chain comment) | **STALE (line drift)** — content verbatim |
| 27 | seam TLanguage set_language (rungprep-2 §2.4) | :293 (shifted; `return f7_tl_set_language(lang)`) | **STALE (line drift)** — content verbatim |
| 28 | prelude TAdScrollWinGC comment cite tail "NULL at :35, stamped once at :41" (§1, 286-flip retarget) | :77 (still carries the OLD-pin cite; 286-flip H2 retargets → "NULL at :33, stamped once at :39") | **STALE (embedded old-pin cite)** — known-class, 286-flip H2 owns the retarget |
| 29 | 284l tail string "seam :140 (HG3-289's row) untouched" (test :271→:279) | :279 (embedded cite STALE — seam row now :269; was :140 pre-T3, :175 at cffc6f0) | **STALE (embedded cite)** — flagged, never fixed by this lane |
| 30 | heap_supply embedded cite "The counted seam def (hg3_trial_seam.cpp:140) is HG3-289's" (:261→:273) | :273 (embedded cite STALE — seam row now :269) | **STALE (embedded cite)** — flagged, never fixed by this lane |
| 31 | 288 §3: prelude grep `cursor|TAdSelectCur|run_task` returns ZERO (§3) | cursor :124/:210, run_task :123/:128/:133 (TTitle* carriers — T3 added), TAdSelectCur ZERO, update_state ZERO | **STALE (blanket-zero sense)** — T3 added cursor/run_task in TTitle* carriers; the TAdSelectCur/update_state intent HOLDS |
| 32 | 288 §3: `git grep play_sound_effect HEAD -- host/` returns ZERO | zero hits at HEAD | **HOLDS** |
| 33 | ladder7_run_prelude.h TObject carrier :194 (§1, host TObject carrier) | :196-211 (struct TObject :196; m_flags :197; queue_destruction :206; SUSPEND_UPDATE :198) | **STALE (line drift)** — content verbatim |
| 34 | 286flip §3 meter baseline "grep -c CHECK( == 64 at 68f3fe9 (= 63/63 truth)" | **grep -c = 68** at HEAD (T3: 64→68, meter 64/63→68/67; audit-3 `grep − 1` law → 67 truth) | **STALE (pre-T3 datum)** — superseded by HEAD measurement |
| 35 | 286flip §3 "with T3 +3 landed: intake 66 + n285 ⇒ 80 truth / 81 label" | HEAD 68 → 68 + 6 (n285) = 74 truth / 75 label; + 8 (n286) = **82 truth / 83 label** | **STALE (pre-T3 datum)** — superseded; corrected figure above |
| 36 | 285flip §3 "baseline == 64 at HEAD 04264d6; +6 CHECKs ⇒ grep 70, meter 69/69" | HEAD grep = 68 → 68 + 6 = **74** (meter 73/73) | **STALE (pre-T3 datum)** — superseded; corrected figure above |
| 37 | 285flip H7 "F7f/284j forked-Loud canary precedent at hg3_trial_test.cpp:462-470" | fork sites now :263/:268 (284j/k), :288, :527, :559, :604 (T3 grew the file); precedent SHAPE intact | **STALE (line cite)** — grammar present |
| 38 | 285flip H2 needle "last line of file" | needle text `p9_handle_f32` exists (count==1) but is no longer the tail (p9_entry_count_live :last) | **STALE (framing)** — needle text count==1, re-anchor at seat |
| 39 | 286flip H1 needle `int  p9_log_scroll_reset_law(int impl);` (post-285) | ABSENT at HEAD (285 not landed) | **EXPECTED-AT-285** |
| 40 | 286flip H6/H7 test-hunk needles (`p9_log_reset_scroll();` + post-H6 restore line, post-285) | ABSENT at HEAD (285 not landed) | **EXPECTED-AT-285** |
| 41 | 285flip H6 needle "no counted twin wrote input/scroll state\");" (284g tail) | :253 (count==1) | **HOLDS** |
| 42 | 285flip H5 needle fragments "method twins (285-289) stay counted" (prelude + seam) | prelude :75 (count==1), seam :271 (count==1) | **HOLDS** |
| 43 | 285flip H3 needle `    g9_stamp_trio[2]++;` | :259 (count==1) | **HOLDS** |
| 44 | 285flip H4 needle "285 float state era-zero (TWindowAddition.h:24 0x68 / derived 0x84/0x94 ride the block)" | :220 (count==1) | **HOLDS** |
| 45 | 285flip H1 needle `struct TWindowMessageLog;` (prelude :76 pre-T3) | :74 (count==1) | **HOLDS** |
| 46 | 286flip H2 needles (`struct TAdScrollWinGC {` :75, `TWindowMessageLog *m_window;` :77) | :75 / :77 (each count==1) | **HOLDS** |
| 47 | 286flip H3 needle (heap_supply stamp-locals :213) | :213 (count==1) | **HOLDS** |
| 48 | 286flip H4/H5 needles (seam ctor :271, TAdTimeSetGC ctor :272) | :271 / :272 (each count==1) | **HOLDS** |
| 49 | 286flip H2 prelude comment retarget "NULL at :35, stamped once at :41" (H2 owns) | :77 (old-pin cite present, retarget pending) | **STALE (embedded old-pin cite)** — 286-flip H2 owns |
| 50 | 286flip §6 H1 reader-face `static_assert` offsets — prelude :74 fwd-decl | present, no carrier growth needed | **HOLDS** (post-285 H1 needle absent — see row 39) |

## 2. 285-landed facts the 286-289 maps depend on — verdict

- The 285 carrier is **NOT landed at HEAD**: zero `p9_log_*` symbols in host/bringup;
  zero `p9_log_reset_scroll` in hg3_trial_test.cpp; the trio[2]/memset/stamp-locals rows
  (rows 17-20, 41-45) are all pre-285 counted/zero-state postures.
- The 284-landed facts the maps depend on (rows 1-2, 8-13, 15-16, 22-25, 41-48) all HOLD
  at HEAD, with the 13 line-drift rows re-anchored by this table (never by the stale
  map cites).
- The pre-T3 meter figures in both typed sheets (64 / 64-truth / "intake 66") are STALE;
  HEAD truth is **grep 68 / meter 68-67** (T3: 64/63→68/67). Corrected landing arithmetic:
  285 = +6 (285a-e + 285d merged) ⇒ **74 grep / 73 truth**; 286 = +8 (286a-h) ⇒ **82 grep /
  81 truth** at both landed; T6b's intake re-anchors to 74 (285 landing) and to 82
  (286 landing); T6b/T9b stay armed (gate on 286's FLIP, not on 285's carrier).
- 285 is the **sole gating edge** for 286 (rungprep-1 §1 GATE / §5 ledger: "legs gating on
  285's carrier: 286 ONLY"). 287/288 are independent of 285; 289 needs 286 AND 287.

## 3. DISPATCH-READY

- **285 (carrier flip): SEAT-READY after T3.** Every §2 needle count==1 at HEAD (rows 41-48);
  two re-anchors at seat: (a) H2 needle no longer tail (p9_entry_count_live follows) — re-anchor
  insertion point; (b) H7 fork precedent line-cite shifted (fork sites now :263/:268/:288/:527/:559/:604).
  2 line-shifts to fold in, no STOP-worthy drift.
- **286 (flip): NOT seat-ready before 285 lands.** HEAD-stable seam/prelude/heap_supply needles
  (H1-H5) hold (rows 46-48), but its test needles (H6/H7) and the H1 forward-decl needle are
  post-285 (rows 39-40). 286 rides 285 (285+286 = 2 events, rungprep-1 §5). Never type 286
  test rows blind against pre-285 needles (STOP-re-anchor law).
- **287/288 (carrier+slice): seat-ready in principle, independent of 285.** Their anchors hold
  at HEAD (rows 1-2, 14, 15-16, 26-27) with line-drift re-anchors only; the shared
  prelude :79-81 carrier flip + cursor member must land with 287 (288 rides it).
- **289: NOT seat-ready.** Needs 286 (timer carrier) AND 287 (state2 latch) green; its seam row
  :140→:269 and the embedded-cite rows 29-30 are re-anchored by this table.
- **T6b/T9b: stay armed** (gate on 286's flip, not on 285's carrier); their intake re-anchors
  from this receipt's grep figure (74 after 285, 82 after 286).
- Nothing here is guessed about an uncommitted T3 — T3 landed (eb8affe) and all flipped rows
  were verified against HEAD blobs.

*Claims==stat: docs/p3-hg3-285-recheck-1.md (1 file).*
