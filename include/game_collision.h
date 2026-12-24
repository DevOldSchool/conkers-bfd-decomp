#ifndef CONKER_GAME_COLLISION_H
#define CONKER_GAME_COLLISION_H

#include "types.h"

/* Collision hit record shared by the game overlay (size 0x24).
 * Promoted from six identical source-local copies (game_71820.c,
 * game_105A40.c, game_117FC0.c and game_1FC830.c as Game71820Hit,
 * game_A28B0.c as GameA28B0Transform, game_E7DE0.c as GameE7DE0Hit) under
 * docs/decompilation-workflow.md, Shared type definitions. Matched bodies
 * keep using the same field names.
 */
typedef struct Game71820Hit {
    f32 height;
    s16 points[9];
    s32 object;
    u8 flags;
    u8 active;
    u8 pad1E[2];
    PlacedObject *field20;
} Game71820Hit;

/* What func_15081690 finds along a line. */
typedef struct Game1F1F60Hit {
    void *actor;
    f32 dist;
    Vec3f hit;
    Vec3f normal;
    Vec3f point;
    Vec3f start;
    Vec3f end;              // not a point: the direction from start
    s16 surface[9];
    s16 field_56;
    u8 field_58;
    u8 type;
    s8 field_5A;
    u8 pad5B;
    PlacedObject *field_5C;
    s32 field_60;
} Game1F1F60Hit;

#endif
