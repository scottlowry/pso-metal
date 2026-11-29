# P3-MUSYX-INV-1 — audio bring-up inventory (card t_musyxinv, 2026-11-28)

ZERO-BUILD census lane (seat held by SEQ8). Era reads = `git show 6b38b53837:<path>` object-level
only; submodule untouched READ-ONLY @`6b38b53837`. Every number/line below measured THIS turn
(wc/grep/sed on pin blobs + `grep -REn` on host/). Purpose: a future audio seat lane TYPES from
this sheet, no discovery. Read alongside: docs/audio-survey.md (Option-B decision),
docs/p3-aurora-fit-1.md §3, docs/boot-spine.md §1-S10, docs/p2-first-link.md (backings),
docs/p2-bringup7-input-1.md (link/gate grammar).

## 1. Era runtime census — `src/musyx/runtime/**` @ pin (30 files, 14,505 lines)

28 .c = 13,409 LOC (exact agreement with audio-survey §1) + 2 headers (musyx_internal.h 749,
hw_dspctrl.h 347). Era `include/musyx/` holds exactly ONE header at pin: musyx.h (172 lines) —
AxioDL's split (sal/synth/seq/stream/txwin/…) has no era counterpart. ART*: zero defs, zero refs
in all 30 blobs (grep `ART[A-Z]` = 0 hits; the prior-art row-2 "art" module header is AxioDL-only).

LOC | file — public entries (def lines this turn) — HW pulls
---|---|---
117 | StdReverb/reverb.c — ReverbHICreate:27, HandleReverb:90, ReverbHICallback:96 — **asm-body residue** (orig_asm .inc includes)
25 | StdReverb/reverb_fx.c — sndAuxCallbackReverbHI:7, sndAuxCallbackPrepareReverbHI:19 — none
244 | Chorus/chorus_fx.c — sndAuxCallbackChorus:123, …Prepare…:205, do_src1/2 — **asm-body residue**
425 | dsp_import.c — data only: `dspSlave[0x19E0]` + dspSlaveLength (audio-survey §1) — include: types.h
448 | hardware.c — hwInit:71, sndSetHooks:430, hwInitStream:357, hwFlushStream:344, 40+ hw* dispatch — OSCache.h (DCStoreRange :352), ARAMTransferCallback type only
280 | hw_aramdma.c — aramInit:86, aramUploadData:37, aramAllocateStreamBuffer:161, aramStoreData:119 — **AR/ARQ/interrupts**: ARQPostRequest, ARGetSize×2, ARGetBaseAddress×2, DCFlushRange×3, OSDisable/RestoreInterrupts
171 | hw_dolphin.c — salInitAi:57, salStartAi:77, salInitDsp:92, salCtrlDsp:117, salCallback:30, hwInitIrq:135, hwEnable/DisableIrq:140/146, hwIRQ{Enter,Leave}Critical:152/156 — **the wall**: AIInitDMA/AIStartDMA/AIRegisterDMACallback, DSPInit/DSPAddTask/DSPSendMailToDSP×2/DSPCheckMailToDSP×2, PPCSync, OSCachedToPhysical×3, DCFlushRange, OSDisableInterrupts×4; salInitDsp has `while (!salDspInitIsDone);` spin (:113)
1344 | hw_dspctrl.c — salInitDspCtrl:30, salBuildCommandList:332, salActivate/DeactivateStudio:124/150, salHandleAuxProcessing:1312, salSynthSendMessage:1244 — CPU-side command packer; OSCache only (DCFlushRange×2, DCInvalidateRange×1)
347 | hw_dspctrl.h — DSPvoice/DSPstudioinfo layouts (types.h+musyx.h)
749 | musyx_internal.h — hub: includes types.h, musyx/musyx.h, hw_dspctrl.h; `extern SND_HOOKS salHooks` :466; **MUSYX_CACHED_TO_UNCACHED :392** = `addr + (0xC0000000-0x80000000)` PPC GAP math
13 | hw_memory.c — salMalloc:5, salFree:9 — pure `salHooks.malloc/free` indirection → our heap seam
171 | hw_volconv.c — volFmodf:70 + tables — none
340 | s_data.c — dataInitStack:41, sndPushGroup:212, sndPopGroup:256, seqPlaySong:289, sndSeqPlayEx:334 — none
1702 | seq.c — seqInit:1667, seqHandle:1567, seqPause/Stop/Speed/Mute/Volume/CrossFade:671-940 — none
34 | seq_api.c — sndSeqSpeed:6, sndSeqContinue:12, sndSeqMute:18, sndSeqVolume:24 — none
752 | snd3d.c — s3dInit:740, s3dHandle:643, CalcEmitter:249 — none
49 | snd_init.c — **sndInit:24** (sig `s32(u8,u8,u8,u8,u32,u32)`; body read this turn: hwInit then DoInit→dataInitStack/dataInit/seqInit/synthInit/streamInit/vsInit/s3dInit) — none
38 | snd_math.c — salApplyMatrix:5, salNormalizeVector:29 — none
738 | snd_midictrl.c — inpInit:617, inpSetMidiCtrl:125, 28 defs — none
129 | snd_service.c — sndRand:74, sndSin:79, sndBSearch:94, sndConvert{Ms,Ticks,2Ms}:117-125 — none (time-base via OSGetTime — see B7)
165 | snd_synthapi.c — sndFXCtrl:6, sndFXCtrl14:14, sndFXKeyOff:22, sndFXStartParaInfo:30, sndFXCheck:55, sndVolume:60, sndOutputMode:66, sndSetAuxProcessingCallbacks:95, synth{Add,Remove}StudioInput:157/161 — none
693 | stream.c — streamInit:49, streamHandle:74, sndStreamARAMUpdate:285, sndStreamAllocEx:397, sndStreamFrq:574, sndStreamFree:611, sndStreamActivate:630, sndStreamDeactivate:677, sndStreamMixParameter(Ex):499/535 — DCInvalidateRange only (in streamHandle:101); **state machine is pure table-walk** (see §3)
1247 | synth.c — synthInit:1157, synthHandle:846, synthFXStart:909, synthVolume:1030 — none
68 | synth_ac.c — sndPitchUpOne:43, sndGetPitch:47 — none
224 | synth_adsr.c — adsrSetup:106, adsrHandle:157 — none
114 | synth_dbtab.c — dspAttenuationTab:5, dspScale2IndexTab:27, dspDLSVolTab:96 (data) — none
250 | synth_vsamples.c — vsInit:45, vsSampleUpdates:193 — none
788 | synthdata.c — dataInit:772 + 24 table CRUD fns — none
2031 | synthmacros.c — macInit:2012, macHandle:1705, mcmd* interpreter — none (f32 table math; see B8)
809 | synthvoice.c — vidInit:59, voiceAllocate:328, voiceBlock:560, voiceUnblock:587, voiceKill:606 — none

**Include web (measured):** hub = musyx_internal.h → {types.h, musyx/musyx.h, hw_dspctrl.h}.
Everything includes the hub; dolphin hardware headers appear in EXACTLY 5 files: hardware.c,
hw_aramdma.c, hw_dolphin.c, hw_dspctrl.c, stream.c (plus dsp_import.c/synth_dbtab.c/hw_dspctrl.h
take bare types.h). 23 of 28 .c files have ZERO hardware-header pulls. The asm-`.inc` pulls are
confined to the 2 residue files (chorus_fx.c, reverb.c — re-confirmed as STATUS §3 "MusyX audio
TU residues 2", docs/p2-tail-2.md:33).

**Stub vs emulate verdict (§1):** stub-only = hw_dolphin.c, hw_aramdma.c, dsp_import.c (never
executed slice-1), AI*/AR*/ARQ*/DSP* dolphin drivers, musyx_internal.h:392 macro. Emulate-not-
needed slice 1 = hw_dspctrl.c command packer (runs verbatim, output counted but not delivered).
Everything else = era-verbatim.

## 2. `data/musyx-linknames.tsv` × pin × host status

**Def cites: 27/27 re-verified this turn** — for every row, line `l` of `git show pin:<file>`
contains the symbol (scripted sed check; zero bad cites). TSV column remains accurate at pin.

**Host resolution: 0/27.** `grep -REn -f <27 patterns> --include='*.{c,h,m,cpp}' host/` = **0 hits**
(this turn). No def, no stub, no declaration of any census name anywhere in host/. Nearest host
surface: `host/psosh_audio.h` declares/tags only the dolphin boundary (ARInit/ARAlloc/AIInit real
prototypes; `PSOSH_TAG` for AIInitDMA/ARGet*/ARQInit/ARQPostRequest/ARQRemoveRequest/DSP{Init,AddTask,
SendMailToDSP,CheckMailToDSP}/AIRegisterDMACallback/AIStartDMA) — per p2-first-link §2 note,
`PSOSH_TAG` expands to `int fn(void)`: an inventory, not a prototype surface. The 24 func rows are
all `bare` extern-C names the game refs via era `extern "C"` decls (TSV cols 5-8 already map every
pso referrer site); the 3 data rows (dspAttenuationTab/dspScale2IndexTab/dspDLSVolTab,
synth_dbtab.c:5/27/96) are musyx-internal and link automatically once the TU is in.
**Flip status summary: 27/27 = "era def landed in pin source, host build has zero consumers yet"**
— nothing to retire, everything to grant (first audio ladder links them for real).

## 3. Minimal executable first slice — "AIInit + one stream play advances the state machine"

**The seam that LOUD-blocks this today:** `host/bringup/hg3_trial_seam.cpp:90-95` —
`load_floor_sound_bank` under `!g9_audio_arm` fires `g9_audio_loud_fires++` then
`l9_fatal("… no musyx/ARAM host analog — boot-spine §4")`; canary proof HG3.276i
(`hg3_trial_test.cpp:415-426`: un-armed walk dies exit=9 with audio_loud +1 — "audio-dark is
honestly blocked, not silently skipped"). BGM counted-stub `play_area_music` :158.

**Play-call anatomy (read this turn):** `sndStreamAllocEx` (stream.c:397) = pure `streamInfo[64]`
table fill → `state=3` → `hwInitStream` (hardware.c:357→aramAllocateStreamBuffer) →
`sndStreamActivate` (:630) `state 3→1` via `voiceBlock` (synthvoice.c:560, pure). `streamHandle`
(stream.c:74, the per-frame pump) walks `state` switch, reads `*(u8*)si->buffer` for loop PS,
calls hwInitSamplePlayback/hwSetPitch (hardware.c:105/:209 — dspVoice[] table writes only).
`sndStreamARAMUpdate` (:285) = byte/14→8 block math + hwFlushStream (aramUploadData) +
`MUSYX_CACHED_TO_UNCACHED`. **Nothing on this path requires the ucode to execute** — the ucode only
consumes the command list later. So the slice-1 gate "stream state machine advances" is reachable
with every hardware leaf replaced by a counted shim.

**Slice-1 TU set (era-verbatim, 22 .c):** snd_init, snd_service, s_data, seq, seq_api, snd3d,
snd_math, snd_midictrl, snd_synthapi, stream, synth, synth_ac, synth_adsr, synth_dbtab,
synth_vsamples, synthdata, synthmacros, synthvoice, hw_memory, hw_volconv, hardware, hw_dspctrl.
**Excluded 6:** chorus_fx.c, reverb.c (asm residues — aux FX NOT linked; callbacks register via
data so no link refs), reverb_fx.c (25 lines, cheap — MAY include; keep OUT slice 1 for symmetry),
hw_dolphin.c (facade), hw_aramdma.c (slab), dsp_import.c (no consumer once salInitDsp is shimmed).
Era LOC: **12,147 .c + 1,268 headers (incl. musyx.h 172) = 13,415 era lines verbatim**
(= 14,505 − 244 − 117 − 25 − 171 − 280 − 425).

**Host facade file (~150-200 LOC, new, own-path):** replaces hw_dolphin.c wholesale —
`salInitAi` (salMalloc the 0x280×4 AI buffers + return 1, no DMA), `salInitDsp` (set done-flag,
NO spin), `salCtrlDsp` (counter `g_sal_ctrl_calls++`, NO mailbox), `salStartAi/salAiGetDest`,
`hwInitIrq/hwEnableIrq/hwDisableIrq/hwIRQ{Enter,Leave}Critical` → forward to the LANDED
`OSDisableInterrupts/OSRestoreInterrupts` backings (host/link/host_backings.c, p2-first-link §2
r4-5 — single-thread mask is era-faithful enough for a counted pump); aram leaf slab:
`aramAllocateStreamBuffer/GetStreamBufferAddress/FreeStreamBuffer` over one `salMalloc` arena,
`aramUploadData` = memcpy + `g_aram_uploads++`; `aramInit/Store/Remove/SyncTransferQueue` stubs.
Plus counted `AIInit(u8*)`/`ARInit`/`ARQInit`/`ARAlloc` (era ai.c:196-228 is pure MMIO +
`__OSSetInterruptHandler` — CANNOT go verbatim; declare-from-prototype host defs at
host/psosh_audio.h sigs). `MUSYX_CACHED_TO_UNCACHED` override = identity macro in the compat
prefix (never edit musyx_internal.h; precedent: `-include` list order law, AGENTS §3 +
docs/p2-collision-debt.md §5).

**Heap chain:** already landed — salMalloc→salHooks.malloc→`musyx_malloc_hook`=xmalloc
(MusicControl.cpp:622; snd_hooks table :293; `sndSetHooks` hardware.c:430) → `OSCreateHeap/
OSAllocFromHeap` era port `host/bringup/osalloc_era.c` (p2-first-link §2 r1-3, RECEIPT 2/6 green).
**Zero new allocator work.** DCStoreRange landed (`dmb ish`); DCFlushRange/DCInvalidateRange need
the same 2-line twin in the facade.

**Slice grammar (generators, cite-verified this turn):** `slice_fn(src, sig, must_contain)`
fail-loud anchor machinery — `gen_ladder9_trial.py:68`, `gen_ladder7_runframe.py:48` (both call it
by exact C signature line, e.g. `slice_fn("snd", "void update_sound_request_slots(void) {", …)`
gen_ladder7_runframe.py:97); era-DATA-lines-verbatim rule gen_ladder9_trial.py:92; two-source
gate precedent (generated == concrete table) per p2-bringup7 + p3-rb receipts. New
`host/bringup/gen_musyx_ladder.py` copies that machinery verbatim; every anchor re-opened from
the pin at generation time.

**Boot-order position (S10):** `init_adx_audio_system` is at **src/pso/audio/MusicControl.cpp:570**
at pin (boot-spine §1-S10 cites `TLobby_80226C3C.cpp:574` — that path DOES NOT EXIST at pin;
flag for boot-spine re-cite). Order read this turn (:570-600): 4× `xmalloc` (bgm_stream_buffers,
rna work — lands on our heap chain), `gcrna_bridge_init_buffers`, `adxt_init`,
`setup_adx_file_systems`, `init_runtime_threads`, `SND_HOOKS hooks = snd_hooks` (:581),
`ARInit(lbl_804CB838,6)`, `ARQInit()`, **`AIInit(NULL)`**, VI retrace callbacks,
`ARAlloc(0xC00000)`, `sndSetHooks(&hooks)`, `sndInit(48,48,48,4,1,0xC00000)`, then
2× `adx_create_stream_player` + 1 mono.

## 4. Two-engine split — who owns slice 1

Prior-art row 5/§5-2: MusyX = interactive (SND/seq/synth), CRI ADX = streamed SFX/voice
(pin tree: 53 files matching 'adx' case-insensitive; 27 `Adx*.h` under include/ — survey's "54"
counts one extra not re-finding; cite our numbers). audio-survey §2 settles ownership: **no CPU→DAC
path exists; even CRI-decoded PCM is consumed as a MusyX stream voice** (GcrnaStreamControl →
sndStreamAllocEx + sndStreamARAMUpdate). Boot order opens CRI first (adxt_init precedes sndInit)
but the FIRST EXECUTABLE SLICE is **MusyX-owned**: the state machine that advances at all is
stream.c's `streamInfo[]`, entered via direct `sndStreamAllocEx→Activate→streamHandle×N` calls
(the census's own Gcrna-boundary names). CRI adxt threads (`init_runtime_threads` = OSThread,
AdxManager.cpp:39 cvFs) stay OUT of slice 1 — the pure-C decoders (AdxDecode4/AdxExpand) are a
slice-2 leg that feeds the now-advancing stream. AxioDL role: CC0 semantic oracle for the 2
residues only (p3-aurora-fit §3/§4; link = forbidden).

## 5. Ranked blockers (NOT era-verbatim on arm64; each needs a disclosed shim)

1. **hw_dolphin.c (all 171 lines)** — PPC mailbox spin, DSPAddTask, AI DMA, PPCSync,
   OSCachedToPhysical. Facade wholesale (counted, never executes ucode). Shim, ~60 LOC.
2. **hw_aramdma.c (all 280)** — ARQ queue/ARAM saddr domain. Host slab + memcpy upload + counters.
3. **musyx_internal.h:392 `MUSYX_CACHED_TO_UNCACHED`** — +0x40000000 GAP physical math; LP64
   pointers break. Identity override via compat-prefix define (never edit era header).
4. **AIInit/ARInit/ARQInit/ARAlloc/AIStartDMA/DSP* (dolphin drivers)** — MMIO +
   `__OSSetInterruptHandler`/unmask (ai.c:219-225); era C is header-declared in host/psosh_audio.h
   but undefined host-side — counted defs.
5. **chorus_fx.c / reverb.c asm bodies** (the 2 STATUS §3 residues) — EXCLUDED slice 1; aux-FX
   gate needs facade supply, not waivers (p2-tail-2.md:33 §4.4 MX queue).
6. **IRQ-critical sections** — already solved: OSDisable/RestoreInterrupts backings landed;
   hw*Irq forwards in facade.
7. **Timebase** — sndConvertMs/OSGetTime + `run_sound_retrace` VI cadence → bringup counted pump
   (pso_input_pump_frame precedent, p2-bringup7 step 3), no wall-clock.
8. **f32 semantics on synthmacros/synth/volconv tables** — compile era slices FFMA-OFF /
   no-fast-math (kartpad waiver list, prior-art row 6); gate expectations are fnv over state, so
   FP drift shows as gate-red not silence.
9. **OSThread (init_runtime_threads) + cvFs devices** — CRI slice-2 blocker only.

## 6. Lane-ready build recipe sketch (hg4_audio ladder)

Files (all own-path NEW): `host/bringup/gen_musyx_ladder.py` (slice_fn machinery, ~120 LOC),
generated `musyx_era_slice.cpp` (verbatim TUs incl. via generator manifest — never hand-edited),
`hg4_audio_facade.c` (~200), `hg4_audio_test.cpp` (gate driver, ~250), `run.sh` INSERT-ONLY
section before GREEN + README row = **1 EDIT + 4 NEW**.
Gate sequence (hg3 grammar — CHECK(name) × N/N + fnv canaries, no CoreAudio):
sndSetHooks→sndInit(48,48,48,4,1,0xC00000) returns 0 (RECEIPT: streamInfo all-zero fnv → after
AllocEx(PCM16, 0x2D1E4-buffer) state==3 && stid!=−1 → Activate state==1 → pump streamHandle×N:
`streamCallCnt`/`state` transition + dspVoice write fnv pinned ±0 → ARAMUpdate block-math outputs
exact (14→8 law) → Free/Deactivate state 1→3→0). Canaries: (a) un-armed salCtrlDsp call must NOT
fire (g_sal_ctrl_calls==0 across whole gate — proves no ucode path entered); (b) planted wrong
block-math trips ±0; (c) HG3.276i-style flip: arm real hg3_trial seam to count g9_audio_loud_fires
==0 once load_floor_sound_bank's callees exist.
**Estimated build events: 3** — E1 generator+facade+parse meter (all 22 TUs `-fsyntax-only`),
E2 link + full gate green, E3 canary red-probe + re-green (teeth proof). Budget ceiling 4,
spare 1, per BRINGUP-7 precedent (3 of 4 spent, event 4 spared).

Zero builds this lane; submodule read-only @6b38b53837 (object reads only); disc paths never
printed; own-path add only, no -A/amend/push; board untouched. Claims==stat: exactly this file.
