#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1EBFD0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

/* Call context: matrix_rotate: unique active project prototype */
void matrix_rotate(void *, f32, f32, f32);

s32 func_151BEB20(AnimatedModelEffect *arg0) {
    f32 scale;

    matrix_rotate(arg0->matrices[gFrameBufferIndex], 0.0f, *(f32 *)(arg0 + 1), 0.0f);
    scale = 0.92300004f;
    arg0->matrices[gFrameBufferIndex][12] = arg0->position.x;
    arg0->matrices[gFrameBufferIndex][13] = arg0->position.y;
    arg0->matrices[gFrameBufferIndex][14] = arg0->position.z;
    arg0->matrices[gFrameBufferIndex][0] *= scale;
    arg0->matrices[gFrameBufferIndex][1] *= scale;
    arg0->matrices[gFrameBufferIndex][2] *= scale;
    arg0->matrices[gFrameBufferIndex][4] *= scale;
    arg0->matrices[gFrameBufferIndex][5] *= scale;
    arg0->matrices[gFrameBufferIndex][6] *= scale;
    arg0->matrices[gFrameBufferIndex][8] *= scale;
    arg0->matrices[gFrameBufferIndex][9] *= scale;
    arg0->matrices[gFrameBufferIndex][10] *= scale;
    return 1;
}
s32 func_151BEC94(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s8 *arg4) {
    *arg4 = 1;
    return arg0;
}
typedef struct Game1EBFD0Event {
    f32 scale;
    f32 position[3];
    u8 value;
} Game1EBFD0Event;

typedef struct Game1EBFD0Owner {
    u8 pad0;
    u8 category;
    u8 pad2[0xA];
    u8 group;
    u8 padD[3];
    u8 flags;
    u8 pad11[0x37];
    u8 mode;
    u8 pad49[0xB];
    f32 position[3];
    s32 visibility;
    u8 pad64[0x98];
    s32 fieldFC;
    u8 pad100[0x1B];
    u8 field11B;
    u8 pad11C[4];
    Game1EBFD0Event event;
} Game1EBFD0Owner;

void actor_get_hit_cylinder(void *, void *, f32 *, f32 *);
s32 func_151BEE94(Actor *);
void player_set_stat(s16, s16, s32);
void sound_play_with_pan(s32, s32, s32, s32, s32);
void lives_display_create(u8, s32);
void func_151BF0C8(f32 *);
void *func_151BEEE0(f32, f32 *, s32, u8, u8, u8, s32, u8, s32);

s32 func_151BECB8(Game1EBFD0Owner *arg0) {
    s32 ready;

    ready = 1;
    {
        Actor *actor;
        Game1EBFD0Event *event;
        f32 distance;
        f32 radius;
        f32 height;
        f32 position[3];
        f32 delta[3];
        f32 *target;
        s32 mode;
        f32 length;

        actor = gActors;
        do {
            if (func_151BEE94(actor) != 0) {
                event = &arg0->event;
                actor_get_hit_cylinder(actor, position, &radius, &height);
                target = event->position;
                delta[0] = position[0] - target[0];
                delta[1] = position[1] - target[1];
                delta[2] = position[2] - target[2];
                length = vector_length(delta);
                distance = length - radius;
                if (distance < 43.0f) {
                    player_set_stat(actor->playerIndex, 3, event->value);
                    sound_play_with_pan(0x511, 0x7D00, 0x40, 0, 0);
                    ready = 0;
                    lives_display_create(arg0->group, arg0->category);
                    func_151BF0C8(target);
                    switch (arg0->mode) {
                    case 1:
                        mode = 1;
                        break;
                    case 2:
                        mode = 2;
                        break;
                    case 0:
                    case 3:
                    default:
                        mode = 0;
                        break;
                    }
                    func_151BEEE0(event->scale, arg0->position, arg0->fieldFC,
                                  arg0->field11B, mode, arg0->flags & 0x10,
                                  arg0->visibility, arg0->group, arg0->category);
                }
            }
            actor++;
        } while (actor != (Actor *)&gActorUpdateCount);
    }
    return ready;
}
s32 func_151BEE94(Actor *arg0) {
    if (arg0->playerIndex == 0xFF) {
        return 0;
    }
    if (arg0->interaction_state == 0) {
        return 0;
    }
    if (arg0->id == 0xFF) {
        return 0;
    }
    return 1;
}
