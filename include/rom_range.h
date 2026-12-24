#ifndef CONKER_ROM_RANGE_H
#define CONKER_ROM_RANGE_H

#include "types.h"

/* A range of the ROM: the offsets of its first byte and of the byte after its last. */
typedef struct RomRange {
    s32 start;
    s32 end;
} RomRange;

/* The ROM range GAME loads a bank from, by bank number. Defined in
 * src/done/main/init_1050.c; GAME func_15116EA4 reads it. */
extern RomRange D_8002AAD0[2];

#endif
