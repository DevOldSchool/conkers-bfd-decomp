#ifndef CONKER_GAME_PATH_H
#define CONKER_GAME_PATH_H

#include "types.h"

/* 8-byte spatial records: an origin/bounds prefix and indexed points.
 * The final halfword is metadata, not padding: func_150611E8 reads it with
 * lhu as a path node's speed (0 selects a default). */
typedef struct GameSpatialPoint {
    s16 x, y, z;
    u16 unk_6;
} GameSpatialPoint;

extern GameSpatialPoint **D_800D2104;

#endif
