# P3-PRIOR-ART — GC/PPC→Apple-silicon porting survey (2026-11-28)

Web research lane; all URLs actually read (repo trees/READMEs/docs), not snippets.
Relevance 1–5 for the remaining path (GX→Metal, musyx, LP64/PPC-semantics, decomp-driven rebuild).

## Evidence table

| # | Project | What it is | Transferable techniques / caveats | Rel. |
|---|---|---|---|---|
| 1 | encounter/aurora — github.com/encounter/aurora | Source-level GameCube/Wii compatibility layer for decomp projects (Metaforce-born; powers Dusklight + Paper Cut). Not an emulator. | (a) GX as a **linkable library** — decompiled game code calling GX* works unchanged = our host-seam+compat-layer model, validated. (b) GX→WebGPU(Dawn)→Metal: decode once into API-neutral IR, lower per-backend. (c) Transferable **pipeline cache** (zstd, keyed by packed GX-state, shipped separate from device caches) = first-run stutter killer. (d) Dolphin-compatible texture-pack + PAD/DVD/CARD layers. | 5 |
| 2 | AxioDL/musyx — github.com/AxioDL/musyx | C reimpl of GameCube MusyX; headers mirror real SDK (sal/synth/seq/stream/dspvoice/aramdma/s3d/adsr/midictrl/txwin + StdReverb/CheapReverb; hw_pc_* backends). | (a) Drop-in module map for our musyx port: SAL API (SNDInit/studios/voices, salFrame/salAuxFrame) + DSP synth + ARAM DMA + streaming + reverb + txwin transient low-pass. (b) Same author lineage as Aurora → consistent ABI/style. Caveat: DSP-software-synth (Gekko-ARAM model), maps onto our byteswap/format-keep law, not CoreAudio. | 5 |
| 3 | dolphin-emu/dolphin — Source/Core/VideoBackends/Metal/ + VideoCommon/ | Metal native backend (2022-07) over VideoCommon. | (a) Two-layer split: VideoCommon decodes GX; Metal backend only encodes state (MTLGfx/MTLShader/MTLPipeline/MTLStateTracker/MTLTexture/MTLVertexFormat/MTLObjectCache). (b) **VertexLoaderARM64.cpp** — hand NEON GX display-list vertex decode specialized per active VCD — direct template for our format-keep generator. (c) TextureConverterShaderGen + BoundingBox as named decode stages. | 5 |
| 4 | zeroz41/pso-decomp (our pinned tree) | GPOE8P USA v1.02 PsoV3.dol. | (a) Compiler split: CodeWarrior GC/2.6 game code, OLDER CW for SDK/MusyX/MetroTRK → byte-verbatim MusyX/SDK slices honor older-CW semantics. (b) Bundles real Dolphin SDK headers (libs/dolphin/include/dolphin/{gx,ai,ar,card,base/PPCArch}) — build against these directly. (c) Render engine = Ginja (include/pso/render/Ginja* + Gvm/Gvpl archives) — the layer above GX. (d) wibo runs CW on macOS — same gate discipline as fnv goldens. | 5 |
| 5 | fuzziqersoftware/newserv | PSO server/proxy; documents protocol, file formats, mechanics in code. | (a) Authoritative reverse of PSO file formats + item system (ItemCreator RE of E1&2 gen). (b) Per-version memory-patch/client-function tables incl. GC + BB — GC↔BB behavioral delta map for networking. | 4 |
| 6 | chrissotraidis/kartpad docs/PRD.md | Design doc: native ARM64 static-recomp port of Mario Kart Wii (WiiCompiled + Aurora + Dawn/Metal) on Apple silicon. Near-sibling of ours. | (a) PPC-FP exactness as central gate: FFMA contraction OFF, no fast-math on translated shards, explicit single-precision rounding points, denormals/FTZ, FPSCR, paired-single/GQR, REC/RSQRTE → identical waiver policy. (b) mach_vm flat guest-memory reservation, BE round-trip, guard pages; checked path kept as diagnostic oracle beside optimized. (c) Dawn/Metal correctness ladder: EFB/XFB readback, depth range/precision, TEV combiner, viewport conventions, scissor, RT transitions. (d) Audio: preserve DSP coefficient-ROM checksums; NEVER couple audio depth to render interpolation. | 5 |
| 7 | BlackLineInteractive/NWiiRecomp | Static recomp GC/Wii DOL/ELF → native C++ w/ HLE. | (a) Validates camp-B (fully custom rasterizer from scratch) vs feeding Dolphin VideoCommon. (b) Milestones that bite: projection-matrix folding, viewport transforms, Z-buffer depth testing. (c) nWiiAnalyzer DOL parser — cross-check pso-decomp unit boundaries. | 3 |
| 8 | ptitSeb/box64 | Userspace x86-64 DynaRec on ARM64. | DynaCache: serialize generated code to disk (compressed) — analogous to shipping precompiled Metal pipelines. | 2 |
| 9 | FEX-Emu FEXCore/docs/MemoryModelEmulation.md | x86-TSO → ARM weak-model. | Unaligned-access emulation caveat: PPC tolerates unaligned scalar loads ARM64 doesn't — format-keep/byteswap must cover unaligned texel/vertex reads. Mostly JIT-specific. | 2 |
| 10 | zeldaret/{tp,tww,oot}, LLCOOLT/paper-cut, TwilitRealm/dusklight | Decomp + native-recomp GC games on Apple silicon. | Proof the "decompiled game code + Aurora platform layer → native Apple-silicon binary" recipe ships in production; adopt their CMake host/platform split + BYO-disc layout. | 4 |

## Honest gaps
- "paradise" Wii U JIT port framework: no primary repo surfaced via multiple methods — unresolved. Its model (JIT original PPC + replacement OS) is the OPPOSITE of our decomp-driven native rebuild; low transfer value regardless.
- humarpso: no public repo found (defunct/never-public). PSO prior art = newserv + pso-decomp + archon.

## Top-5 actionable short-cuts
1. Build GX→Metal as Aurora + Dolphin's exact module taxonomy — VideoCommon-style split (FIFO/display-list → VertexLoader per-VCD dispatch → TextureConverter → TEV/blend → framebuffer/EFB → transform), Metal backend encodes state only. Aurora's GX*.h are MIT and already match the SDK headers bundled in pso-decomp libs/dolphin/. [1][3][4]
2. Ship precompiled Metal pipelines via transferable-cache pattern (zstd, keyed by packed GX-state, separate from device caches) — kills first-run shader stutter at boot-spine/logo windows. [1][6]
3. Adopt kartpad's PPC-FP waiver list as LP64 waiver policy: FFMA off, no fast-math on era slices, explicit rounding points, FTZ/denormals control, FPSCR, GQR/paired-single, REC/RSQRTE; compile against bundled base/PPCArch.h. [6][4]
4. Use Dolphin VertexLoaderARM64 + NEON texel decode as format-keep hot-path template; cover unaligned PPC loads (FEX caveat) — likeliest silent breakage in display-list decode. [3][9]
5. Audio = two engines: MusyX via AxioDL/musyx module map (interactive music) PLUS CRI ADX (pso-decomp carries 54 Adx* headers) for streamed SFX/voice; port SAL frame cadence + DSP coefficient-ROM checksums first. [2][4][6]

Survey lane read-only; this doc committed by integrator from the lane's verified result payload.
