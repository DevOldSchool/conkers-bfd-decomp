#include "types.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1DBB60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void sound_start_at_actor(s32, s32, s32, s32, s32, void *);
s32 collision_find_second_list_ground(f32 *, u16, f32, void *);
void surface_splash_create(f32 *, void *, s32, s32, s32);

void func_151AE6B0(ActorStateEffect *arg0) {
    Actor *object;

    object = arg0->actor;
    {
        f32 position[3];
        f32 height;

        position[0] = object->x_position;
        height = object->waterY;
        if (-9500.0f < height) {
            position[1] = height + 100.0f;
        } else {
            position[1] = object->y_position + 150.0f;
        }
        position[2] = object->z_position;
        if (collision_find_second_list_ground(position, 0, position[1] - 300.0f, &arg0->ground) != 0) {
            position[1] = arg0->ground.height;
            surface_splash_create(position, &arg0->ground, 5, arg0->unk_0C,
                          arg0->link.group);
            sound_start_at_actor(0, 0x11, 0x5208, 0, 0, object);
        }
    }
}
