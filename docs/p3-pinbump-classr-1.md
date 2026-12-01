# P3-PINBUMP-CLASSR-1 — pump Class-R re-basing pairs (pinbump-1 §4 STOP-1 successor batch; ZERO-BUILD, object-level + scratch dry-runs only)

**Zero-pin-move promise: this sheet edits NO tracked file except itself. Submodule gitlink + checkout untouched @`8369a016f`; dirty v6/v8 files and sibling-lane files untouched; no build, no run.sh, no test binary.** Method = `git show`/`git grep <sha>` object reads + `git archive` scratch trees + generator invocations writing ONLY to scratch. argv-only writers re-verified from source this turn: `gen_input_pump.py` opens for write exactly twice — `OUT` (argv[2], :214) and `MANIFEST` (argv[3], :220). Disc paths never printed; local_assets path-class only.

## 0. Target facts + tip-agnostic recipe

- `TARGET` = then-current tip at seat (authoring: remote HEAD == `4792e06d5a`, PR #432 OPEN/unmerged). Pairs below typed at `8369a016f → 4792e06d5a`; they PROVE the emit diff, the generator emits from era source — at seat the recipe re-extracts at `TARGET` and compares against this table.
- **#432 stability (object-level, this turn):** PR head `908a104e5` (blob present locally): 65 files, **zero overlap** with the pump input set — none of `ControllerInput.cpp`, `ChunkMaterialState.cpp`, `KeyboardKeyState.cpp`, `TObjChara.cpp`, `include/pso/system/ArrayCount.h`, `include/pso/math/AngleUnits.h`, `ControllerInputState.h`, `KeyboardKeyState.h`, `ControllerInput.h`, `ChunkMaterialState.h` appear in `git diff --name-only 4792e06d5a..908a104e5`. Pump pairs are byte-stable if #432 lands first; re-extraction at post-#432 TARGET is a no-op for this batch. **Erratum vs pinbump-1 §5:** its "Pump Class-R row grows to real name `update_controller_input`" is already true at `4792e06d5a` — no pump row re-anchors on #432 land.
- Re-extraction recipe (paste-ready, any TARGET; `$PD` = upstream checkout, object reads only): for each §1 row,
  `git -C $PD show $TARGET:src/pso/system/<file> | awk '/^<SIG-RE-GEX>$/{f=1} f{print} f&&/^\}$/{exit}'`
  with old side `git -C <submodule> show 8369a016f:<same path>`; slice grammar = generator's own `slice_fn` (exact sig line → `^}$`). A 27th changed slice, or any line beyond the §1 hunk set, = STOP (§4-1).

## 1. Typed re-basing pairs — 26 slices (25 body-drift + 1 renamed sig); 34/60 byte-identical, incl. data slices VKM + PBMT (verified identical pin→tip this turn)

All bodies line-count-identical (no structural moves). `L#` = 1-based line within slice body (L1 = sig). Word-diff notation `[-old-]{+new+}`. `sha9` = sha256[:9] of the raw (pre-rename) body — manifest `SLICE` pin anchor.

| gen | slice (sig old) | old sha9 | new sha9 | drift class |
|---|---|---|---|---|
| P93 | `void clamp_pad_axes(PADStatus *pad) {` | — | — | L (×8, §1-typed guard) |
| P95 | `void init_pad_slots_and_read(s32, s32, s32) {` | — | — | L + silent L |
| P96 | `void read_pads() {` | — | — | R ARRAY_COUNT |
| P103 | `s32 any_pad_input_active() {` | — | — | R ARRAY_COUNT |
| P105/P106 | map_{c,main}_stick_to_buttons | — | — | silent L (×4 each) |
| P109–P111 | *_direction_mask / pack_button_mask | — | — | silent L |
| P118/P119 | check_packed_flag_match / input_press_or_repeat | — | — | R ARRAY_COUNT |
| P124 | `void update_pad_recalibration(void) {` | — | — | R ×4 + silent L |
| P126 | `void bind_controller_devices(void) {` | — | — | R ARRAY_COUNT ×4 |
| P127 | `void controller_stuff(void) {` → `void update_controller_input(void) {` | — | — | **R: RENAME + ARRAY_COUNT ×2 + RADIANS_TO_ANGLE ×6 + de-paren ×4** |
| P132–P135,P136,P138–P140,P147–P152 | (see hunks) | — | — | R / silent L |

Full hunks (old→new body, exact words; new-sig at P127):
```
P93  void clamp_pad_axes(PADStatus *pad) {
  L2  [-0x59-]{+89+}     L3  [-0x59-]{+89+}     L4  [-0x59-]{+89+}     L5  [-0x59-]{+89+}
  L7  [-0x59-]{+89+}     L8  [-0x59-]{+89+}     L9  [-0x59-]{+89+}     L10 [-0x59-]{+89+}
P95  void init_pad_slots_and_read(s32, s32, s32) {
  L3  [-0x1E-]{+30+}     L4  [-0x3C-]{+60+}     L5  [-0x5A-]{+90+}
P96  void read_pads() {
  L13 [-4;-]{+ARRAY_COUNT(pad_status);+}
P103 s32 any_pad_input_active() {
  L3  [-4;-]{+ARRAY_COUNT(controller_input_state.sources);+}
P105 void map_c_stick_to_buttons(...) {        P106 void map_main_stick_to_buttons(...) {
  L2/L4/L7/L11  [-0x30-]{+48+}                 (identical line map both slices)
P109 s32 all_direction_mask(...) {
  L2  [-0x10-]{+16+}     L3  [-0x16-]{+22+}
P110 s32 cstick_direction_mask(...) {  L2 [-0x16-]{+22+}
P111 s32 pack_button_mask(...) {       L2 [-0x16-]{+22+}
P118 s32 check_packed_flag_match(...) {
  L9  [-14;-]{+ARRAY_COUNT(input_button_mask_table);+}
P119 s32 input_press_or_repeat(...) {
  L5  [-14;-]{+ARRAY_COUNT(input_button_mask_table);+}
P124 void update_pad_recalibration(void) {
  L5  [-4;-]{+ARRAY_COUNT(controller_input_state.controllers);+}
  L10 [-4;-]{+ARRAY_COUNT(channels);+}          L14 [-0x10-]{+16+}
  L20 [-4;-]{+ARRAY_COUNT(controller_input_state.controllers);+}
  L33 [-4;-]{+ARRAY_COUNT(channels);+}
P126 void bind_controller_devices(void) {
  L15 [-4;-]{+ARRAY_COUNT(controller_physical_port_bank.source_status);+}
  L27 [-4;-]{+ARRAY_COUNT(controller_device_id_table);+}
  L39 [-4;-]{+ARRAY_COUNT(controller_device_id_table);+}
  L48 [-4;-]{+ARRAY_COUNT(controller_input_state.sources);+}
P127 void controller_stuff(void) {  →  void update_controller_input(void) {
  L1  [-controller_stuff-]{+update_controller_input+}
  L29 [-4;-]{+ARRAY_COUNT(state->source_status);+}
  L47 [-((--]{+(-+}  [-)-]{++}                   L51 [-((--]{+(-+}  [-)-]{++}
  L55 [-((--]{+(-+}  [-)-]{++}                   L59 [-((--]{+(-+}  [-)-]{++}
  L112/L113/L115/L116/L119/L120  [-10430.38043493439-]{+RADIANS_TO_ANGLE+}
  L138 [-14;-]{+ARRAY_COUNT(pad->hold_frames);+}
P132 void reset_controller_input_state(void) {
  L7  [-4;-]{+ARRAY_COUNT(controller_input_state.controllers);+}
  L20 [-14;-]{+ARRAY_COUNT(pad->hold_frames);+}
P133 void init_pad_state() {
  L3  [-4;-]{+ARRAY_COUNT(pad_recalibration_counters);+}
  L13 [-4;-]{+ARRAY_COUNT(pad_recalibration_hold_frames);+}
P134 void accumulate_key_bits(s32 key, u32 *buttons) {
  L3  [-6;-]{+ARRAY_COUNT(keyboard_poll_key_codes);+}
P135 s32 ControllerInputContext::poll_key_state() {
  L7  [-6;-]{+ARRAY_COUNT(keyboard_poll_key_codes);+}
P136 f32 newton_sqrtf(f32 x) {  L3 [-(-]{++}  [-))-]{+)+}
P138 void KeyboardKeyState::process_key_reports() {
  L15 [-4;-]{+ARRAY_COUNT(bits);+}              L23 [-4;-]{+ARRAY_COUNT(pressed);+}
P140 s32 KeyboardKeyState::has_any_key_pressed() {  L3 [-4;-]{+ARRAY_COUNT(pressed);+}
P147 void KeyboardKeyState::push_key_to_buffer(u8 key) {  L7 [-8)-]{+ARRAY_COUNT(pending))+}
P148 void KeyboardKeyState::reset_inactive_keys() {
  L9  [-0x23-]{+35+}      L13 [-8);-]{+ARRAY_COUNT(repeat));+}
P149 void KeyboardKeyState::tick_key_repeat_timer(u8 key) {
  L6  [-8;-]{+ARRAY_COUNT(repeat);+}            L17 [-8;-]{+ARRAY_COUNT(repeat);+}
  L20 [-0x23-]{+35+}
P151 void KeyboardKeyState::reset_keys() {  L5 [-128;-]{+ARRAY_COUNT(raw);+}
P152 void KeyboardKeyState::clear_key_state() {
  L4  [-8;-]{+ARRAY_COUNT(pending);+}           L7  [-8;-]{+ARRAY_COUNT(repeat);+}
  L9  [-0x23-]{+35+}      L11 [-4;-]{+ARRAY_COUNT(pressed);+}
```
Manifest sha9 columns are seat-filled (generator writes them wholesale; never by hand) — the hunks above are the authoritative pair diff; per-slice old/new body shas recompute identically at any TARGET that preserves §1. Guard ruling: **P127's six traced guards (:128–130) all survive byte-identical at tip** — no guard-list edit for that slice beyond the sig; every other broken guard is Class-L and already typed in pinbump-1 §1 (:93/:95/:148/:152).

**Generator hunks (paste-ready; old-sides count==1 vs HEAD copies this turn):**
```
:28  -    "update_keyboard_input_frame", "controller_stuff", "bind_controller_devices",
:28  +    "update_keyboard_input_frame", "update_controller_input", "bind_controller_devices",
:127 -add(CIS, cis, "void controller_stuff(void) {",
:127 +add(CIS, cis, "void update_controller_input(void) {",
:190a+ #include "pso/system/ArrayCount.h"      (after `#include <math.h>` in emitted hdr block)
:190a+ #include "pso/math/AngleUnits.h"
```
(Plus pinbump-1 §1's four Class-L guard rewrites + the :221 `tip 8369a016f`→`tip <TARGET-short>` header string — cross-referenced, not restated.) Include-emission precedent: tip `ControllerInput.cpp` itself includes both headers (its lines 15–16); era headers are guard+define only, zero deps — R-D law (no paraphrase) favors include over #define duplication.

**Host cite hunks (blast radius == 2 lines; era-name → port emit name, L8-1 law keeps pso_era_<era-name>):**
```
host/input/include/pso_input.h:63  -void  pso_era_controller_stuff(void);
                                   +void  pso_era_update_controller_input(void);
host/input/input_state.cpp:142     -    pso_era_controller_stuff();
                                   +    pso_era_update_controller_input();
```
Ruling on pinbump-1 STOP-1's other six cited surfaces: `ladder7_run_prelude.h:368/:379`, `ladder7_seam.cpp:50/:127/:135`, `gx_logo_driver.cpp:62`, `ladder6_logo_prelude.h:77` cite **bare `controller_stuff`** = host substitution-stub names (l7_seam.cpp:135 defines the stub; zero link coupling to pump emits) → **NOT in Class-R blast radius**; re-typing them to era's new name is an optional owner-naming call, out of bump scope. Doc-cite refix row (anchor-audit class, not this commit): `docs/p3-input-live-1.md:54` names `pso_era_controller_stuff`.

## 2. Macro definition drift — both ends, ruling, teeth

| macro | @8369a016f | @4792e06d5a | ruling |
|---|---|---|---|
| `ARRAY_COUNT` | **no central def** — two TU-local copies: `src/pso/boss/barbaray/Boss7CommonResource.cpp:10`, `src/pso/boss/derolle/Boss2CommonResource.cpp:9`, both `(sizeof(arr) / sizeof((arr)[0]))`; neither reachable from pump bodies (all 22 sites literal at pin) | `include/pso/system/ArrayCount.h:5` (NEW file): `((int)(sizeof(arr) / sizeof((arr)[0])))` — adds `(int)` cast | **expansion-equivalent**: every substituted literal == tip array length (16/16 operands verified this turn): pad_status[4] CMS:198/:23-extern, sources[4] + source_status[4] ControllerInputState.h:42/:43, controllers[4] :44, hold_frames[14] :32, input_button_mask_table[14] CIS:18, keyboard_poll_key_codes[6] CIS:36, controller_device_id_table[4] CIS:37, pad_recalibration_counters[4] CIS:42, pad_recalibration_hold_frames[4] CIS:27, channels[4] CIS:223-local, bits[4] KBS:230-local, pressed[4] KeyboardKeyState.h:24, pending[8] :22, repeat[8] :25, raw[128] :21. `(int)` cast preserves int-vs-int comparison class (loop counters s32). Glue-TU operand completeness holds: `pso_input.h:35 extern PADStatus pad_status[4];`, `:30/:31` extern `ControllerInputState` (full struct via :16 include) |
| `RADIANS_TO_ANGLE` | `include/pso/math/AngleUnits.h:5`: `10430.38043493439` | `include/pso/math/AngleUnits.h:8`: `(32768.0 / 3.141592f)` | **expansion-equivalent, bit-identical**: `3.141592f` = 3.14159202575683593750; `32768.0/that` == `10430.38043493439` exactly in IEEE double (Δ=0.0); f32 roundings equal (both 10430.380859375); `(s32)` truncation sweep over [-π,π] at 628321 points: **0 mismatches** |

Teeth (law: prove old-gen output differs from new): scratch dry-run this turn — pin emit glue `sha256[:16] 6d5221608bf11b5d` vs tip emit `c9262d1f188f2edb`; manifest: 25/60 `SLICE` sha lines MOVE + 1 rename (`controller_stuff` line → `update_controller_input`), 34/60 identical; `ERA` lines at tip reproduce pinbump-1 §1 prefixes exactly (ControllerInput.cpp `8960cbf531464ef8…`, ChunkMaterialState.cpp `76236fb1ef86aa3e…`, KeyboardKeyState.cpp `339a971777bf41a2…`, TObjChara.cpp `4ccedf10e157173f…`). Class-R drift is symbol-identity (rename) + name-substitution (value-preserving) — **zero numeric drift by proof**, so any angle/leg meter move at seat convicts the include regime, not the math (§4-3).

## 3. Landing order vs pinbump-1 §3 rows — **SAME SEAT, atomic; cannot precede, cannot follow**

- Cannot PRECEDE: §1 hunks fail loud at pin (teeth run §5 row 3: rc=1) → would break pinbump-1 §5's "Pin-control 6/6" sanity gate and any pre-bump regen at `8369a016f`.
- Cannot FOLLOW: pinbump-1 §3(d) "pump manifest regen via generator" + §3(e) full run.sh at TARGET both require pump GREEN at TARGET; bump-without-Class-R = red-at-make (STOP-1 reproduced this turn, §5 row 4).
- Ruling: extend pinbump-1 §1's pump block with this sheet's hunks in the **one merged batch** (no intermediate commits, no extra seat events); §5 dry-run duty gate upgrades from "5/6 green + pump at stop-1" to **6/6 green with §1+Class-R combined patch**; §3's order law (bump rides seat-clear post-v8) unchanged; stop-#2 counts==1 re-assert applies to every hunk here.

## 4. Event estimate + stop conditions

**+0 build events** — rides pinbump-1's 1 event / cap 2 (glue fnv + manifest moves already in its Δ0-exception set).
1. TARGET re-extraction drifts beyond §1 table (27th changed slice, extra changed line in any of the 60 bodies, new sig-miss) = **STOP with datum**; next batch = pairs, never blind generator edits (merge-event SOP law).
2. Any §1/`:28`/`:127`/host old-side fails count==1 at seat → halt batch, do not paraphrase (pinbump-1 stop-#3 grammar).
3. Any run.sh leg meter moves (esp. angle/C-class math) despite §2 bit-identical proof = **STOP** — glue resolved a non-era macro definition; fix include regime, not bodies.
4. A rename beyond `controller_stuff` in any pump input file at TARGET = **STOP** (batch scope is bounded to this one).
5. `pso_era_update_controller_input` collides with an existing host symbol (seat grep) = STOP.

## 5. DRY-RUN duty — executed this lane pre-touch (scratch mirror + git archive; tracked files untouched), per merge-event SOP law

Trees: `git archive <sha> | tar -x -C $SCRATCH/tree_{pin,tip}`; generator = scratch copy patched ONLY with §1 hunks; interpreter absolute (`…/tools/python-3.14.9+20261021-darwin-arm64/bin/python3` — Xcode-shim law); out-paths under `$SCRATCH/out/` only (argv-only writers verified §0).

| run | rc | result |
|---|---|---|
| old gen vs pin tree (control) | 0 | 60 slices → pin.cpp |
| **PATCHED vs tip tree** | **0** | 60 slices → tip.cpp; manifest tip ERA lines = §2 prefixes |
| PATCHED vs pin tree (TEETH) | 1 | `GUARD: … missing traced line '89'` — fail-loud ✓ |
| old gen vs tip tree (STOP-1 repro) | 1 | `GUARD: … missing traced line '0x59'` ✓ |

Seat duty before ANY tracked edit: re-run rows 1–4 against the TARGET tree (row 2 must rc=0 at TARGET; rows 3–4 must rc≠0), then land per §3.

Stamp: authored at HEAD 2a1b37d, submodule detached @8369a016f untouched, all era reads object-level (`git show`/`git grep <sha>`) or scratch; ZERO-BUILD; no -A, no amend, no push; Scott Lowry identity. Claims==stat: docs/p3-pinbump-classr-1.md, 1 file.
