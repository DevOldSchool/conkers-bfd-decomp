#ifndef CONKER_GAME_157840_H
#define CONKER_GAME_157840_H

#include "types.h"

/*
 * Globals that src/game/camera/camera_obstacle_scan.c uses. That unit cannot include
 * globals.h (see its hoist-externs note), so they are declared here and
 * globals.h includes this header. Every declaration this header gains or loses
 * changes the unit's symbol count, as every prototype in game_functions.h
 * does: 84 to 88 more, or 168 to 172 fewer, move its storage.
 */
extern u8 gCollisionLayerEnabled[];
extern f32 gCameraKeepOutDistance;
extern DepthEncoding gDepthEncodings[8];
extern u8 gCutsceneIsGeneric;
extern u8 gCollisionBlockAllSlopes;
extern u8 gCollisionExtraPushTest;
extern u8 gCollisionSkipMoveLimit;

#endif
