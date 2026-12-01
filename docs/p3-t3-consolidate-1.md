# P3-T3-CONSOLIDATE-1 — integrator wake checklist for the T3 landing (docs only, ZERO-BUILD, authored 2026-12-01)

Run verbatim the moment the T3 seat (§8 row 5) reports. All commands are committed-tree reads
(`git show` / `git ls-tree` / `git cat-file` / `git grep <sha>`) — the working tree is never read
as source and never written (except step 7's push). Governing: `docs/p3-t3-seat-brief-1.md`
(`abb0be2` + `9e69f49`) over `docs/p3-t3-presheet-1.md` §7 E1–E8 / §8 SHIFT rows; meter law
`docs/p3-meter-ledger-1.md` ERRATA-3 (`b591551`) + ERRATA-5 (`1420448`); race law `9b7a105`;
wake grammar `docs/p3-wake-pack-1.md` (`2230ba3`) header + Seat 5 row; BK arm `docs/p3-bk-seat-brief-1.md`
(`731c463`). All cited shas `merge-base --is-ancestor` = YES at authoring HEAD same-turn.
`93f0e5fa` is the waiver-LAW header value, NOT a repo object — never ancestor-claim it.

## 1. Outcome branches (read the seat receipt at live HEAD, route exactly one)

| # | Wake condition | Action |
|---|---|---|
| A | LANDING receipt green: hg3 **68 label / 67 truth**, g9_log cap **512**, regen rc=0, all Δ0 rows hold | §7 push + ls-remote → §6 BK wake |
| B | STOP-DATUM commit (P1–P8 precondition fail, cited grep verbatim) | NO PUSH; T3 UNLANDED; re-dispatch per wake-pack header grammar; check which upstream row is actually missing (rows 1–4 hard-order law) |
| C | PARTIAL at 50-min cap, or T-d-severable PARTIAL (brief §6: "commit PARTIAL + stop-datum naming the shape") | NO PUSH; re-dispatch seat to finish legs or land datum; cap-2 event budget governs |
| D | Any §4 pin moved WITHOUT sheet declaration in receipt | **STOP-census, NOT push** (census grammar per seat4-consolidate precedent) |
| E | Order break: g9_log already 512 BEFORE this landing (P4 FAIL ⇒ T3 already landed by rogue lane), or `title_scene_instance` double-def (EV-4 ignored ⇒ link error, stop-(c) grammar), or hg3 ≠68 on typed-verbatim (= collision detector, not meter growth) | NO PUSH; escalate to Scott — generation/slot conflict, never paper over |
| F | Δ0 breakage outside hg3/g9_log legs: driver ≠42, menu `:57` edited by T3 (never a T3 edit), run.sh ≠14, trio/L9/supply/gitlink/waiver move, edits outside seat-5 own-path fence | NO PUSH; STOP-with-datum to ledger; ERRATA-6 (§8) before anything rides forward |

## 2. Claims==stat audit (every T3 commit since wake HEAD), incl. race-check

```bash
for L in $(git log --format='%h' <wake-HEAD>..HEAD); do
  echo "== $L: files=$(git show --name-only --format= $L | grep -c .)";
  git log -1 --format=%B $L | grep -oE 'Claims==stat:.*';
done
```

Race-check precedent (`fe104dc`, `docs/p3-race-errata-1.md` `9b7a105`): claims own-path, stat shows
2 = sibling pre-staged index swept by bare commit; content intact ⇒ stamp ERRATA line, no amend.

## 3. Meter spot-verify (post-T3 truth/label per ERRATA-3 + ERRATA-5)

```bash
# 3a. hg3 — 64/63 intake ⇒ 68 label / 67 truth (+4 = T-d block 282a–d, t23 §2; ERRATA-3 b591551;
#     ERRATA-5 1420448 §D: g9_log 256→512 stays T3's; morning-pack §8 row 5 cell)
git show HEAD:host/bringup/hg3_trial_test.cpp | grep -c 'CHECK('                     # expect 68 label
git show HEAD:host/bringup/hg3_trial_test.cpp | grep 'CHECK(' | grep -vc '^[[:space:]]*#'  # expect 67 truth
# 3b. g9_log marker flip (H6 — flip BELONGS to T3): intake `:28` cap 256 ⇒ landing 512
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -n 'g9_log\[' | head -1         # expect cap 512
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log\[256\]'              # expect 0 post-land
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_log\[512\]'              # expect 1 post-land
# 3c. driver 42 UNMOVED (P7 MUST-NOT; T3 opens no gx file)
git show HEAD:host/gx/dl/gx_logo_driver.cpp | grep -c 'CHECK('                       # expect 42
# 3d. menu Δ0 — RB_CANARY_MAX per row 2–3 landed state (7 pre-a3 / 8 E1 / 12 post-R-c — at T3 wake
#     rows 1–4 landed ⇒ expect 12; NEVER a T3 edit)
git show HEAD:host/gx/dl/gx_menu_driver.cpp | sed -n '57p'
git show HEAD:host/bringup/run.sh | grep -c 'EXIT=0'                                 # expect 14
# 3e. upstream preconditions confirmed landed at wake (T3 P2/P3 flipped):
git show HEAD:host/input/include/pso_input.h | grep -c 'ControllerInputContext \*pad'  # 3 (v8 batch)
git show HEAD:host/bringup/gen_ladder9_trial.py | grep -c '"tts"'                     # 1 (T2 landed)
git show HEAD:host/bringup/hg3_trial_seam.cpp | grep -c 'g9_t2_'                      # >=1 (T2 landed)
```

EV-4 dedup check: T2 first-lander owns `title_scene_instance` def ⇒ T3's own def row DROPPED
(`t23` §3); regen `:208` emit_data dropped (presheet §7 E6 table).

## 4. Slice_fn regen needles — §7 errata E2/E3/E4 replacement forms are SOLE authority

Pre-errata `:152`/`:158`/`:160` (`TUnk_804EE470` sig, `new TUnk_804EE470(tl_clipout);`,
`TLobby::`-qualified `TScreenFadeIn`) are STRUCK, dead @`8369a016f`. Verify replacement forms
count==1 at pin + no `TUnk_` text anywhere in the landing diff:

```bash
git grep -c 'TUnk_804EE470' 8369a016f                                                # expect 0 hits tree-wide
git show 8369a016f:src/pso/ui/TitleTextures.cpp | sed -n '51,53p'                    # E2: TTitleLogo::TTitleLogo(TObject *parent) : TObject(parent) { + owner = parent;
git show 8369a016f:src/pso/ui/frontend/TTitleScene.cpp | sed -n '340p'               # E3: overlay_layer = new TTitleLogo(tl_clipout);
git show 8369a016f:src/pso/ui/frontend/TTitleScene.cpp | sed -n '365p'               # E4: new TScreenFadeIn(tl_fade, destroy_download_server);  (FREE fn — TLobby:: form dead)
git show <L> --name-only --format= ; git diff <wake-HEAD> <L> -- host/bringup/ | grep -c 'TUnk_'  # expect 0
```

E5 witness/carrier forms (seat retypes vs pin-era forms): member slot `TObject *owner`
(NOT `void *unk_1C`); 282a/282c witnesses `ts->overlay_layer->owner == tl_clipout`; §3.2 stub
= free-fn `void destroy_download_server(TObject *fade) { (void)fade; }`. Regen GUARD-miss
(`GUARD: ... signature count 0`) = STOP, never retype blind (brief §7 NEW stop: regen-before-link
class). E7: EV-3 retype-to-successor ADOPTED — no `TUnk_` text may appear in typed hunks.

## 5. Pins zero-move (any undeclared move ⇒ branch D)

```bash
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE 'c5dbc75d|d5ede9bb|0da56e92'   # trio: 4 (compare sizes 18011/29799/12082 B vs :161-163)
git show HEAD:docs/p2-seq9-datum-1.md | grep -cE '40CAE59E|FC6DDD85|0D55D692|652A191B|1228EAD3'  # L9 fnvs: 4
git ls-tree HEAD external/pso-decomp        # expect 8369a016f5f2ca900945c77e2c43a31989e13975 (MUST-NOT; pin bump held @8369a016f until #432 land-or-die)
git submodule status                        # leading space (no drift), detached
git show HEAD:host/bringup/waiver-header.sha256 | head -c 16   # expect 93f0e5fa — STABLE across T3 (only-value law; other sha = Scott explicit OK)
git cat-file blob HEAD:build/waivers/pso_assert_waivers.h | shasum -a 256  # expect 93f0e5faa9713ca0757104cc04f4a35c40b7e010161bc3f05a7b4527b131c2c0 post-v8
```

Supply goldens (sinbd `580CC3F5…` / hyouji_a `7818A36A…` / font `BD4DD1C8…`) UNMOVED;
`local_assets` path-class only, bytes never committed/printed.

## 6. T-d disposition re-state (brief §6) — post-T3, one line

**T-d: HOLD at brief-authoring state (v7b-green gate UNSATISFIED @`c620ec4`); gate discharged by
the v8+v9+v10 batch landing that arms this seat ⇒ at wake: landing grep==68 ⇒ T-d GO-and-landed
(block = the entire +4); hg3 still 64 with T3 PARTIAL ⇒ HOLD STANDS, stop-datum must name the
landed `ladder9_trial_prelude.h` `SystemSaveData` carrier shape (re-grep
`git grep -n 'SystemSaveData' HEAD -- host/bringup/include/ladder9_trial_prelude.h`, retype-by-name,
never gate-edit; T-d severable).**

## 7. Push + readback (branch A only)

```bash
git push origin main
git ls-remote origin refs/heads/main    # expect == local git rev-parse HEAD (public==local)
```

## 8. Next wake — brand-knob (`docs/p3-bk-seat-brief-1.md` `731c463`), cited rows verbatim

> | P8 | T3 landed (row 5 before row 6) | `git show HEAD:host/bringup/hg3_trial_seam.cpp \| grep -n 'g9_log\[' \| head -1` | cap **512** + `git show HEAD:host/bringup/hg3_trial_test.cpp \| grep -c 'CHECK('` → 68 label (67 truth) | 256/64 ⇒ T3 unlanded ⇒ out-of-order ⇒ STOP-with-datum; other ⇒ record drift, intake greps govern (brand-knob opens no bringup file — witness only) |

> **CONDITIONAL summary (P4–P6, P12):** GO-branch = rows 1–5 landed (v8+v9+v10 batch linked,
> a3-fix E1+E2, R-c, T2, T3) ⇒ brand-knob types H1–H7 + preview hunks as authored, cites
> re-printed per P13. STOP-branch = any P1–P7/P9–P11 fail ⇒ no typing, one stop-datum commit
> citing the failing grep verbatim.

## 9. Ledger ERRATA-6 — stamp ONLY on deviation

Δ0 baseline = ERRATA-5 (`1420448`) + ERRATA-3 (`b591551`): land **68 label / 67 truth**, g9_log
512, driver 42, menu Δ0. Zero deviation ⇒ NO ERRATA-6 row (expectations, not receipts). On
deviation ⇒ append ONE `## ERRATA-6` section to `docs/p3-meter-ledger-1.md`: own-path append-only
commit, cited shas ancestor-verified same-turn, Claims==stat, ERRATA-5 format.

## 10. Failure branch — baseline intact check (branch B/C/E/F)

```bash
git status --porcelain | grep -c '^ M'   # expect the tracked-dirty seat lane as found; never written by this checklist
git status --porcelain | grep '^??'      # untracked build/** as found; never add
```

No builds ever (zero-build lane); seat-4 owns code/build; this wake reads `git show HEAD:` only.

## §6-note (2026-12-01, ZERO-BUILD append-only): T-d one-line re-state now stale — PRE-TYPED
`docs/p3-td-presheet-1.md` (`b6bc58c` + `c1cfd28`) §5 verdict = **PRE-TYPED**: T-d = the single HG3.282 golden+canary insertion block (4 CHECK call-sites = T3's entire +4 delta, hg3 64/63→68/67), final 65-line byte-exact block in presheet §3 (sheet §2.5 lines 248–312 verbatim + E5(b)'s two unk_1C→owner swaps), anchor after 281f close `:441`, needle count==1 @`:443`, re-grep-at-seat duty stated. §6's T-d HOLD re-state (`429503c`) and `ca63288` "T-d stays v7b-green-gated" row are retained-but-stale; 68⇒GO-landed branch now has a pre-typed block, 64+PARTIAL⇒HOLD naming-carrier-shape branch retired (carrier shape RESOLVED zero-build in presheet §2b). ONE verify command for the T3 seat: `git show HEAD:docs/p3-td-presheet-1.md | grep -c 'PRE-TYPED'` (==1). All cited shas ancestor-verified same-turn.
