#ifndef CONKER_ROM_RANGE_H
#define CONKER_ROM_RANGE_H

#include "types.h"

/* The boot ROM base has the pointer type declared by <PR/os_system.h>. */
extern void *D_80000308;

/* A range of the ROM: the offsets of its first byte and of the byte after its last. */
typedef struct RomRange {
    s32 start;
    s32 end;
} RomRange;

/* The ROM range GAME loads a bank from, by bank number. Defined in
 * src/main/init_1050.c; GAME placed_object_interpolate_morph_frames reads it. */
extern RomRange gGameArchiveRanges[2];

#endif
