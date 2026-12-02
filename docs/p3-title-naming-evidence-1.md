# P3-TITLE-NAMING-EVIDENCE-1 — title-family naming evidence for the GBAJoyBoot F-chain (zero-build mining, 2026-12-02)

Mining-only. Era checkout `/Users/scott/Hermes/pso-decomp/pso-decomp` pinned @`8369a016f` (HEAD of that era checkout is `4c1fbbdf21`; the pin is held); every cite is an object-level read THIS turn — `git show 8369a016f:<path>` / `git grep -nw 8369a016f -e <tok>` / `git show 8369a016f:config/GPOE8P/psov3/symbols.txt` / `splits.txt`. The era checkout is never flipped (sibling lanes use it); pso-decomp gets ZERO writes/commits/staged content. Work list = the placeholder-seat table in `docs/p3-title-debt-census-1.md` (landed via `4ac2e7f` / P3-INTAKE-PACK-1), top-5 seats ranked by size — not a re-census.

Scope: the 5 top-5 placeholder seats of `gba/GBAJoyBoot.c`. The F-chain is boot-time GBA link code (not title render) — the census's own bottom line. Every seat is a static chain-callback seat; no title-screen unit has placeholders (rows 1–12 are 100% named at the pin).

## 0. Method and discipline

- Zero builds; no asm/disasm files exist at the pin (`git ls-tree 8369a016f` confirms `libs/dolphin/src/gba/` = 7 .c/.h files, no .s/.asm/.o/.elf anywhere in the tree); "asm/symbol context" = symbols.txt rows + splits.txt ranges + source, all read from pin objects.
- Evidence classes per task: (i) caller call-site name in landed code · (ii) vtable slot in a `__vt__` .4byte block · (iii) string literal in the body · (iv) landed-header slot correspondence. One concrete grep-level cite each, per seat.
- Candidate name recorded ONLY if a token is groundable in that evidence; otherwise PLACEHOLDER-HOLDS with the missing witness. Every candidate token is collision-checked against `git grep -nw` at the pin (zero collisions required) — zero candidates are recorded, so the check is vacuous (stated explicitly).
- The 3 dirty trio files (`gx_menu_dl.h` / `gx_menu_driver.cpp` / `preview.sh`) and the untracked sibling doc (`docs/p3-mergeday-precode-1.md`) are never read/staged/touched.
- Identity: Scott Lowry <Scott@ScottLowry.net>. Commit = `P3-TITLE-NAMING-EVIDENCE-1`, claims==stat one file.

## 1. Work list (top-5 of the census placeholder-seat table, ranked by size)

| # | Seat | .text @pin | size | scope |
|---|---|---|---|---|
| 1 | F31 | `0x80432FAC` | `0x498` | local |
| 2 | `__GBAX01` | `0x80432DD0` | `0x1DC` | global |
| 3 | F33 | `0x80433444` | `0x174` | local |
| 4 | F35 | `0x804335B8` | `0x15C` | local |
| 5 | F37 | `0x80433714` | `0xFC` | local |

Unit context @pin (splits.txt): `gba/GBAJoyBoot.c` `.text 0x804329CC–0x80433890` (3780B), `.data 0x804FDC48–0x804FDC78` (the `D54[]` magic table). Symbols.txt rows read directly (see §2). No `__vt__` symbol exists in the unit's `.text` range (grep-level cite below).

## 2. Per-seat evidence

**F31 — 0x80432FAC, 0x498, local (seat 1)**
- (i) caller call-site: self-registered write-completion callback — `git grep -nw 8369a016f -e F31` → `GBAJoyBoot.c:267` `ret = GBAWriteAsync(chan, bootInfo->writebuf, bootInfo->status, F31);` (inside F31's own loop) and `:180` `ret = GBAWriteAsync(chan, bootInfo->writebuf, bootInfo->status, F31);` (inside `__GBAX01`). Both callers: F31 itself + `__GBAX01` — neither is a landed semantic name.
- (ii) vtable: none — `git show 8369a016f:config/GPOE8P/psov3/symbols.txt | grep '__vt__'` yields 1399 rows, zero in `0x80432x–0x80433x` (no vtable slot for the unit).
- (iii) string literal in body: none — `git show 8369a016f:libs/dolphin/src/gba/GBAJoyBoot.c | grep -n '"'` → only line 1 (`#include "gba/__gba.h"`); the seat body is all numeric (D54/magic/CRC/dummyWord), zero string literals.
- (iv) landed-header slot: none — the F-chain has no header declaration; `__gba.h` declares only `__GBAX01`/`__GBAX02` (placeholder externs); pso-side `include/pso/network/GbaJoybootState.h` and `include/pso/system/GbaDownloadRuntime.h` name only the external callback `gba_joyboot_transfer_callback` (landed pso-side name, not a seat).
- **Verdict: PLACEHOLDER-HOLDS.** Missing witness: a semantic token for the write-completion/CRC-re-register callback — the only groundable evidence is the caller-shape wiring, not a token (no caller, vtable, string, or header correspondence names it).

**`__GBAX01` — 0x80432DD0, 0x1DC, global (seat 2)**
- (i) caller call-site: external TU — `git grep -nw 8369a016f -e __GBAX01` → `libs/dolphin/src/gba/GBAKey.c:97` `    __GBAX01(chan, 0);` inside static `F25` (DSP task `done_cb`, `GBAKey.c:115`). The caller `F25` is itself placeholder-named (static, undocumented).
- (ii) vtable: none (as above — zero `__vt__` in the range).
- (iii) string literal in body: none (as above).
- (iv) landed-header slot: `git show 8369a016f:libs/dolphin/src/gba/__gba.h | grep __GBAX01` → `__gba.h:71` `void __GBAX01(s32 chan, s32 ret);` — the extern declaration carries the placeholder name itself, not a semantic token. The landed pso-side headers declare the external callback `gba_joyboot_transfer_callback`, not this seat.
- **Verdict: PLACEHOLDER-HOLDS.** Missing witness: a semantic name for the boot-info keyA/keyB handshake + writebuf-pack entry — its only caller (`F25`) is placeholder-shaped and its only header slot is the placeholder extern itself. (The census kept `__GBAX01` in the "named" column as an extern-visible entry; on evidence class it is still placeholder-named.)

**F33 — 0x80433444, 0x174, local (seat 3)**
- (i) caller call-site: registered by F31 — `git grep -nw 8369a016f -e F33` → `GBAJoyBoot.c:271` `ret = GBAReadAsync(chan, bootInfo->readbuf, bootInfo->status, F33);` (inside F31). The caller F31 is placeholder-named.
- (ii) vtable: none. (iii) string literal: none. (iv) landed-header slot: none.
- **Verdict: PLACEHOLDER-HOLDS.** Missing witness: a semantic token for the read-completion/dummyWord-check callback — caller (F31) is placeholder-shaped, no vtable/string/header correspondence.

**F35 — 0x804335B8, 0x15C, local (seat 4)**
- (i) caller call-site: registered by F33 — `git grep -nw 8369a016f -e F35` → `GBAJoyBoot.c:303` `ret = GBAGetStatusAsync(chan, bootInfo->status, F35);` (inside F33) and `:325` `ret = GBAGetStatusAsync(chan, bootInfo->status, F35);` (F35 self-re-registration). Both caller sites are placeholder-shaped (F33) or self.
- (ii) vtable: none. (iii) string literal: none. (iv) landed-header slot: none.
- **Verdict: PLACEHOLDER-HOLDS.** Missing witness: a semantic token for the status-check/10s-timeout callback — no landed caller, vtable slot, string literal, or header correspondence names it.

**F37 — 0x80433714, 0xFC, local (seat 5)**
- (i) caller call-site: registered by F35 — `git grep -nw 8369a016f -e F37` → `GBAJoyBoot.c:329` `ret = GBAReadAsync(chan, bootInfo->readbuf, bootInfo->status, F37);` (inside F35). The caller F35 is placeholder-named.
- (ii) vtable: none. (iii) string literal: none. (iv) landed-header slot: none.
- **Verdict: PLACEHOLDER-HOLDS.** Missing witness: a semantic token for the read-completion/initialCode-check callback — no landed caller, vtable slot, string literal, or header correspondence names it.

## 3. Evidence-class census (grep-level, pin-object reads)

| Class | Cite | Applies to |
|---|---|---|
| (i) caller call-site in landed code | `GBAJoyBoot.c:91` (F23 ← `GBAJoyBootAsync`, landed semantic name); `:180`/`:267` (F31 ← `__GBAX01`/self); `:271` (F33 ← F31); `:303`/`:325` (F35 ← F33/self); `:329` (F37 ← F35); `GBAKey.c:97` (`__GBAX01` ← static F25) | all 5 seats — caller-shaped wiring only |
| (ii) vtable slot in a `__vt__` .4byte block | `git show 8369a016f:config/GPOE8P/psov3/symbols.txt \| grep '__vt__'` → 1399 rows, zero in the unit's `.text` range (`0x804329CC–0x80433890`) | none |
| (iii) string literal in the body | `git show 8369a016f:libs/dolphin/src/gba/GBAJoyBoot.c \| grep -n '"'` → only line 1 (include) | none |
| (iv) landed-header slot correspondence | `git show 8369a016f:libs/dolphin/src/gba/__gba.h` → only `__GBAX01`/`__GBAX02` externs (placeholder-named); `include/pso/network/GbaJoybootState.h` + `include/pso/system/GbaDownloadRuntime.h` declare only the external callback `gba_joyboot_transfer_callback` | none for the 5 seats (`__GBAX01` has an extern slot but it carries the placeholder name) |

Note the one landed caller in the chain: `GBAJoyBootAsync` (landed semantic name) is the caller of F23 (not a top-5 seat) — no top-5 seat has a landed semantic caller; every caller is itself placeholder-shaped.

## 4. Candidate-token collision check

Zero candidate tokens are recorded (every seat is PLACEHOLDER-HOLDS). The collision check is therefore vacuous by construction; the placeholder names themselves are already zero-collision at the pin (`git grep -nw 8369a016f -e F31 -e F33 -e F35 -e F37 -e __GBAX01` → only symbols.txt/source/header hits, no other-seat collisions).

## 5. Bottom line

**0 landable names** for a future micro naming-PR. All 5 top-5 placeholder seats (F31, `__GBAX01`, F33, F35, F37) are PLACEHOLDER-HOLDS: the only groundable evidence class is (i) caller call-site wiring, and every caller is either self-registered or placeholder-named; (ii)/(iii)/(iv) are absent at the pin (no `__vt__` in the range, no string literals, no header slot correspondence for the F-chain). The missing witness per seat is a semantic token grounded in one of the four evidence classes — nothing in the era objects provides it. The census's own bottom line stands: do NOT dispatch a title-screen naming wave; the F-chain is boot-time GBA link code, not title render, and even a boot-adjacent naming wave needs an external witness (e.g., a landed semantic name for the boot-info state machine, or a caller with a landed semantic name) before any seat can be named.

This is a supply record for a future micro naming-PR only; any upstream action (rename/commit in pso-decomp) is pending Scott GO. Zero builds, zero pso-decomp writes, zero pushes.
