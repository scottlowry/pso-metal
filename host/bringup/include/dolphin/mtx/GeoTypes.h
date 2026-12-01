/* pso-metal port-side D4 facade (v7 S1 + v10 T1): era
 * libs/dolphin/include/dolphin/mtx/GeoTypes.h math types, executing-TU class.
 * Surface = era file decls IN FULL (census docs/p3-repin-426-8.md §1: gap G1 =
 * GC_Mtx on gx_dl logo lines). Pattern: pin_dolphin_types guard occupancy;
 * field-order-verbatim law. Layout 3xf32 / [3][4] = era. */
#ifndef DOLPHIN_MTX_GEOTYPES_H
#define DOLPHIN_MTX_GEOTYPES_H
#include "types.h"  /* PORT types.h (f32 rebind), never the era SDK types */
#ifdef __cplusplus
extern "C" {
#endif
/* era-verbatim @8369a016f libs/dolphin/include/dolphin/mtx/GeoTypes.h:11-23 */
typedef struct Vec {
	f32 x, y, z;
} Vec, *VecPtr, Point3d, *Point3dPtr;

typedef f32 Mtx34[3][4];
typedef f32 Mtx23[2][3];
typedef f32 Mtx33[3][3];
typedef f32 Mtx44[4][4];
typedef f32 (*MtxP)[4];
typedef f32 PSQuaternion[4];
typedef Mtx34 GC_Mtx;

typedef struct Quaternion {
    f32 x, y, z, w;
} Quaternion;
#ifdef __cplusplus
}
#endif
#endif
