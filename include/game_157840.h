#ifndef CONKER_GAME_157840_H
#define CONKER_GAME_157840_H

#include "types.h"

/*
 * Globals that src/done/game/game_157840.c uses. That unit cannot include
 * globals.h (see its hoist-externs note), so they are declared here and
 * globals.h includes this header. Every declaration this header gains or loses
 * changes the unit's symbol count, as every prototype in game_functions.h
 * does: 76 to 80 more, or 176 to 180 fewer, move its storage.
 */
extern u8 D_80089120[];
extern f32 D_800895B0;
extern DepthEncoding D_80089630[8];
extern f32 D_800A367C;
extern f32 D_800A3680;
extern f32 D_800A3684;
extern f32 D_800A3688;
extern f32 D_800A368C;
extern f32 D_800A3690;
extern f32 D_800A3694;
extern f32 D_800A3698;
extern u8 D_800C3671;
extern u8 D_800CBDD2;
extern u8 D_800CBDD3;
extern u8 D_800CBDD4;
extern u8 D_800DC204[];
extern u8 D_800DC206[];

#endif
