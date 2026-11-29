# P3-AURORA-FIT-1 — encounter/aurora + AxioDL/musyx feasibility probe (2026-11-28)

Zero-build lane. Both repos shallow-cloned to scratch OUTSIDE the checkout
(`~/.hermes/profiles/pso-decomp/cache/scratch/aurora-fit/{aurora,musyx}`); repo pin
`external/pso-decomp` untouched, READ-ONLY detached @6b38b53837. Verifies/refutes
`docs/p3-prior-art-1.md` rows 1–2 against actual code. Every number below measured
this turn by diff/grep execution.

## 0. License correction (task premise was wrong)

- **aurora: MIT confirmed** — `aurora/LICENSE` line 2: "The MIT License / Copyright (c) 2022 Luke Street".
- **musyx: NOT MIT — CC0 1.0 Universal** — `musyx/LICENSE` lines 1–3 "Creative Commons Legal Code / CC0 1.0 Universal", zero "MIT" occurrences in file. CC0 is a public-domain dedication: strictly more permissive than MIT, no attribution obligation, so adoption risk is nil — but the survey doc and any future provenance ledger must cite CC0, not MIT.

## 1. aurora GX layer vs our pinned SDK headers

Header inventory (`aurora/include/dolphin/gx/` vs pin `libs/dolphin/include/dolphin/gx/`):
20 files in common — **all 20 differ textually**; aurora-only: `GXAurora.h`, `GXCpu2Efb.h`;
pinned-only: `GXMisc.h`, `GXRegs.h`, `GXVerify.h`. `diff -rq` over the whole `dolphin/` tree:
every common file differs (aurora adds `gd/`, `gf/`, `arq.h`, `dtk.h`; pin keeps `card/`, `dsp/` dirs).

Lineage check (python member-value extraction on `GXEnum.h`): 249 explicitly-valued members
pinned / 283 aurora, 248 common, **1 textual "conflict" (`GX_VC_ALL` `0xf` vs `15` — same value)**.
Aurora's added members are internal helpers (`GX_CMD_LOAD_*`, `GX_CLAMP_*`). So the enum layer is
same-SDK-lineage, cosmetically reflowed — but aurora's headers are its own dialect, not our pin.

### Five representative types, signature level

| # | Type | pin (path:line) | aurora | verdict |
|---|---|---|---|---|
| 1 | `GXColor` | `GXStruct.h:28-32` `struct _GXColor{u8 r,g,b,a}` | `GXStruct.h:57-61` untagged, same 4×u8 | layout-identical; tag-name-only diff |
| 2 | `GXTexObj` | `GXStruct.h:35-41` `#ifdef TARGET_PC u32 dummy[22] #else dummy[8]` | `GXStruct.h:64-70` **`TARGET_PC dummy[16]`**, else `dummy[8]` | **divergent under TARGET_PC (our host define): 88B vs 64B** — era-slice↔impl boundary broken if mixed |
| 3 | `GXVtxFmt` + `GXVtxDescList` | `GXEnum.h:90-98` `GX_VTXFMT0..7, GX_MAX_VTXFMT`; `GXStruct.h:75-78` tagged | `GXEnum.h:82-92` same 9 members same values; `GXStruct.h:87` untagged | enum identical; desc struct layout-identical |
| 4 | dl entries (`GXDispCmds`) | **type exists in neither tree** (VideoCommon-emu term; grep of both `include/dolphin` trees = 0 hits). `GXDispList.h:11-13`: `GXCallDisplayList(void* list, u32 nbytes)` | `GXDispList.h:11-13`: **`const void*`** qualifier diff; decode entry lives in `lib/gx/command_processor.cpp` `process()` + `lib/gx/dl.cpp` (no `GFifoDecoder` in either SDK header) | API-shape diff; aurora's real decoder has no SDK-header counterpart at all |
| 5 | `GXFog` | **no `GXFog` struct in either tree**; `GXFogType` enum values identical (conflict scan), `GXFogAdjTable{u16 r[10]}` identical (`GXStruct.h:71-73` vs aurora `:111-114`), `GXSetFog(GXFogType,f32,f32,f32,f32,GXColor)` **byte-identical decl** (`GXPixel.h:10` both) | — | verbatim-compatible |

### Verdict per layer

- **Public headers (`include/dolphin/gx/*.h`): reference-only.** Same lineage (row 3/5 proof),
  but aurora's `TARGET_PC` dialect (GXTexObj 16 vs 22 words) means consuming aurora headers in
  place of the pin is a layout lie against our waiver corpus. Our authority stays the pinned
  `libs/dolphin/` tree (AGENTS §3: pso-decomp read-only, cite-at-pin).
- **`lib/dolphin/gx/*.cpp` GX* API shims (GXFifo.cpp, GXTev.cpp, …, writing via `__gx.h` into
  `lib/gx/regs.cpp` state): reference-only.** MIT and semantically SDK-faithful, but they are
  welded to aurora's own include tree + its `GXAurora` write-gather extensions + Dawn gfx;
  linking them means importing the whole stack below.
- **`lib/gx/` + `lib/gfx/` + `lib/webgpu/` (command_processor, pipeline, shader, texture_convert,
  pipeline_cache, resource_cache): reference-only, and directly adopting is HARMFUL.** Not a Metal
  path at all: shaders are **WGSL codegen for Dawn/WebGPU** (`lib/gx/shader.cpp` emits
  `textureSampleBias`, `vec3f`; README:16,38 — D3D12/Vulkan/Metal only via Chromium Dawn,
  `extern/` pulls Dawn). Adopting wholesale violates FORMAT-KEEP-adjacent substrate law (AGENTS §3
  "FORMAT-KEEP is absolute" protects the era↔host byte boundary that GXTexObj row 2 breaks) and
  §2 hard-boundary lean-checkout discipline (Chromium dep). Its value to us is **spec-only**:
  BP/CP/XF dispatch taxonomy, packed-config pipeline-cache keying (`lib/gfx/pipeline_cache.hpp`),
  TEV→shader semantics as oracle.

## 2. TEV/combiner decode: aurora stage list vs our 210/210 replay

Our replay = `host/gx/dl/gx_dl.c` (323 lines; run_dl 210/210, verify_failures=0,
`docs/p2-stitch-apply7.md:56`, STATUS.md:19). Explicit DEVIATIONS at gx_dl.c:15-22: no XF;
CP-0x40 payload host-pointerized; "GXSetTevOrder/MODULATE reduced to a fixed tex×color0
multiply" (ScreenPrimitiveDraw.cpp:124 recipe).

| Decode stage | aurora (`lib/gx/`) | our gx_dl replay | gap |
|---|---|---|---|
| CP opcodes | NOP, LOAD_BP_REG, LOAD_CP_REG, LOAD_XF_REG, LOAD_INDX_A–D, CALL_DL, INVAL_VTX, GX_AURORA ext (command_processor.cpp:225-306) | CALL (0x40) only | 8/10 |
| GP draw | QUADS, TRIANGLES, STRIP, FAN, LINES, LINE_STRIP, POINTS | QUADS, TRIANGLES, TRI_STRIP, TRI_FAN (gx_dl.c:190-205) | LINES/LINE_STRIP/POINTS |
| Vertex attrs | full attr set via attr_fmt.cpp per-VCD | POS/CLR0/TEX0 only; NRM "recorded-ignored" (gx_dl.c:55) | NRM, TEX1-7, all compaction beyond s16/u8 set |
| BP regs | full decode (regs.cpp:1221 lines, `handle_bp`) | none | whole BP space |
| TEV stages | 8 (`MaxTevStages = GX_MAX_TEVSTAGE`, gx.hpp:54,365) | 1 hardcoded recipe | 7 stages |
| Combiner color ops | ADD/SUB/COMP8/COMP16 + bias + scale + clamp → WGSL (shader.cpp:366-424) | none | all |
| Alpha ops | AND/OR/XOR + color-op set (gx.hpp:221) | none | all |
| RGBA source select | GX_TC_* per-stage (TevStage, gx.hpp:117-141) | fixed {tex, color0} | all |
| Swap modes | channel + table (GXSetTevSwapMode/Table) | none | all |
| TexGen | MTX2x4/3x4, emboss/bump BUMP0-7 (shader.cpp:777,994) | none (screen-space path) | all |
| Indirect tex | GXSetTevIndWarp, ITF_8/4, gx.tex matrices (shader.cpp:1360-1472) | none | all |
| Konst/color channel | TevKonstColor + ColorChannelConfig (gx.hpp:153) | none | all |
| Fog | BP fog regs via handle_bp | none | all |
| Tex formats | C4/C8/C14X2/I4/IA4/IA8/RGB565/RGB5A3/CMPR + PC block + palette conv (texture.cpp:308-564, lib/gfx/tex_palette_conv) | upload-side subset via rung-4/5 GVR walk (STATUS §2) | CI tables, CMPR, LOD/bias sampling |

Replay's 210/210 certifies the **narrow logo/title wire subset**, not TEV semantics; aurora's
list confirms every gap above has a MIT-licensed, WC-ref-proven decode implementation to copy
semantics from — none of it links here (row above).

## 3. musyx ↔ `data/musyx-linknames.tsv` cross-check

All 27 census symbols (24 func + 3 data, lines 2-28) grepped against AxioDL/musyx
`include/`+`src/` (per-symbol `grep -rn -l`, this turn): **27/27 have a direct counterpart,
0 missing** — each at the same runtime file the census cites (`snd_synthapi.c`, `stream.c`,
`s_data.c`, `snd_init.c`, `hardware.c`, `Chorus/chorus_fx.c`, `StdReverb/reverb_fx.c`,
`synth_dbtab.c`) plus a decl in `include/musyx/musyx.h` / `synth_dbtab.h`. Top-10:

| symbol | AxioDL counterpart |
|---|---|
| sndInit | include/musyx/{sal.h,pc.h,musyx.h} + runtime/snd_init.c |
| sndVolume | runtime/snd_synthapi.c:445 `void sndVolume(u8 volume, u16 time, u8 volgroup)` |
| sndFXCtrl | runtime/snd_synthapi.c:46 `bool sndFXCtrl(SND_VOICEID, u8, u8)` |
| sndFXKeyOff / sndFXCheck / sndFXCtrl14 / sndFXStartParaInfo | runtime/snd_synthapi.c |
| sndStreamAllocEx / Activate / Deactivate / Free / Frq / MixParameter(Ex) / ARAMUpdate | runtime/stream.c |
| sndPushGroup / sndPopGroup | runtime/s_data.c (:537/:622 `bool sndPopGroup(void)`) |
| sndSetHooks | runtime/hardware.c |
| sndSetAuxProcessingCallbacks | runtime/snd_synthapi.c |
| sndAuxCallback{,Prepare}Chorus | runtime/Chorus/chorus_fx.c |
| sndAuxCallback{,Prepare}ReverbHI | runtime/StdReverb/reverb_fx.c |
| dspAttenuationTab / dspScale2IndexTab / dspDLSVolTab | include/musyx/synth_dbtab.h + runtime/synth_dbtab.c |

But the census's `musyx_def_file` column already resolves **all 27 to era source inside our own
pin** (`src/musyx/runtime/**`, 30 files, `git ls-tree` this turn) — these names are not unresolved
for-need-somewhere-else; they are landed-era defs awaiting our extern-C/facade flips (STATUS §3:
2 named TU residues). Module map: AxioDL 46 runtime files ⊃ era 30 (era-only: `hw_dspctrl.h`,
`musyx_internal.h` — both in our pin; AxioDL-only: `CheapReverb/`, `Delay/`, `profile.c`, 13
`hw_pc_*` PC backends). **`txwin` exists ONLY in AxioDL** (`include/musyx/txwin.h`,
`src/musyx/txwin/txwin.c`); tree-wide `git grep -il txwin` at pin = 0 hits — if PSO's DSP-side
window needs ever arrive, AxioDL is our only specimen. SIGDRIFT arbitration proof: AxioDL's
`sndVolume(u8,u16,u8)` def matches the era def sig exactly and disagrees with the pso ref decl
census-flagged at SoundControlState.cpp:1073 → confirms drift lives on the **referrer** side for
that class of rows; its `bool` vs era `u32` on sndFXCtrl/sndPopGroup shows AxioDL is a C++
re-implementation, so it arbitrates semantics but cannot certify era ABI.

## 4. Bottom line (decision-ready)

Neither repo shortens our next two lanes by adoption; both shorten them by specification.
**GX→Metal:** aurora is not a Metal backend — its decode lowers to WGSL/Dawn, so taking its code
means importing Chromium and a header dialect that lies about GXTexObj under our TARGET_PC define
(22 vs 16 words); era-verbatim slices + our own MTLRenderPipelineState lowering stay mandatory,
while `lib/gx/`'s BP/CP/XF dispatch taxonomy, 8-stage TevStage model, and packed-config pipeline
cache are MIT-clean design specs to transcribe (gap table §2 is the lane backlog). **MusyX
bring-up:** all 27 census link names already resolve to era source inside our read-only pin —
AxioDL/musyx duplicates work we've already banked, and linking a CC0 re-implementation of MusyX
over the era slice would violate AGENTS §2/§3 (era-verbatim via fail-loud generators, pin
untouchable, no vendoring pin contents around); its real, narrower uses are CC0-clean semantic
oracle for the 2 TU residues + SIGDRIFT arbitration (proven on sndVolume), the CheapReverb/Delay/
txwin modules absent from our 30-file era runtime, and a file-level map sanity check (46⊃30).
License/provenance honest: aurora MIT, musyx **CC0-1.0 (not MIT** — correct prior-art row 2/§3
on next touch). Verdicts: aurora headers+shims reference-only; aurora gfx/webgpu stack
reference-only as code, harmful if adopted; musyx reference-only, harmful to link.

*Probe was read-only on the repo; scratch clones live outside the checkout. Claims==stat: this
file only.*
