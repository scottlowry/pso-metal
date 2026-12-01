/* pso-metal port-side D4 facade (v7 S2): era libs/dolphin/include/dolphin/
 * mtx.h include edge for executing TUs (era SoundRequests.h:5 @8369a016f).
 * Declares NOTHING beyond the math types: census (docs/p3-repin-426-4.md
 * section 1) = zero PSMTX/PSVEC/MTXDegToRad/MTX_PS references in any
 * executing slice body or closure header; the three era Mtx34/GC_Mtx/
 * PSMTXIdentity sites (SystemBootInit.cpp:288, gjSystem.c:256,
 * ChunkMaterialState.cpp:149/154) are OUTSIDE every compiled slice range.
 * Sibling: dolphin/mtx/GeoTypes.h (S1). Era guard name occupied (2x). */
#ifndef MTX_H
#define MTX_H

#include "types.h"
#include <dolphin/mtx/GeoTypes.h>

#endif
