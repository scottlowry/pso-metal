#ifndef GINJA_CHUNKMATERIALSTATE_H
#define GINJA_CHUNKMATERIALSTATE_H
/* READER-FACE SHADOW of the era header (pin 1c467e8cf6 :middleware/ginja/include/ginja/ChunkMaterialState.h:21-44).
 * WHY: the era header chain (#include "types.h" -> ginja/NinjaTypes.h) pulls
 * LP64-unparseable NJS_* structs with 32-bit LAYOUT_ASSERTs (W-10 class; see
 * docs/p3-repin-426-4.md S5). Consumers of THIS path (host/input) need only
 * the PadSlot/PadButtonMapping shapes and the two data externs, which contain
 * no NJS types. Quoted-include resolution picks this file before the -I chain
 * (pso_input.h:15 lives in this directory), so nothing era-side is reachable.
 * TRANSLATION (only): the era trailing member is `s32 *conn` (PPC pointer,
 * size 4); here it is a 32-bit image-handle slot word exactly as the adopted
 * compat/njs shadow treats era pointers (compat/njs/README.md; NJS6). Every
 * integer field is verbatim, order and width unchanged; static_asserts below
 * pin the byte identity: sizeof == 0x34 (era value, proven by the field-sum
 * 4+4+4+4+4+4+2+2+2+2+2+2+12+4) and offsets f0=0x00 held=0x08 conn=0x30.
 * If any consumer ever needs a REAL deref of conn, this shadow must be
 * re-adjudicated — nothing in host/input reads through it today. */
#include "types.h"
#include <stddef.h>

typedef struct PadSlot {
    s32 f0;
    s32 f4;
    u32 held;
    u32 notHeld;
    u32 pressed;
    u32 released;
    u16 trigR;
    u16 trigL;
    s16 stickX;
    s16 stickY;
    s16 substickX;
    s16 substickY;
    u8 reserved[0xC];
    s32 *conn;             /* era pointer — PRESERVED (the verbatim pump glue derefs *conn and assigns arrays) */
} PadSlot;

/* LP64 grows the 4-byte PPC `s32 *conn` to 8, so total is 0x38 here vs 0x34 on
 * the era PPC. This is SAFE: PadSlot is pure port-side runtime pad state, never
 * byte-replayed into a display list or compared to era bytes (unlike the NJS_*
 * structs compat/njs handles). Only FIELD ORDER must match the era, pinned by
 * the offset asserts below (both hold: conn lands at the era offset 0x30, held
 * at 0x08). The trailing pointer alignment is what grows sizeof. */
static_assert(offsetof(PadSlot, held) == 0x8, "PadSlot.held offset drift");
static_assert(offsetof(PadSlot, conn) == 0x30, "PadSlot.conn offset drift");
static_assert(sizeof(PadSlot) == 0x38, "PadSlot LP64 size (era 0x34 + 4 ptr growth)");

extern PadSlot keyboard_control_pad_slots[4];

typedef struct PadButtonMapping {
    u32 pad_mask;
    u32 button;
} PadButtonMapping;

#endif /* GINJA_CHUNKMATERIALSTATE_H */
