#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_FF0E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_child_chain_render_lists.md
 */

typedef struct {
    f32 position[3];
    f32 rotation[3];
    Vec3f velocity;
    void *children[6];
    f32 intensity;
    void *key;
    u8 flags;               // 1: on
} GameFF0E0Motion;

void matrix_rotate(void *, f32, f32, f32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

void rotating_lights_update(u8 *arg0) {
    GameFF0E0Motion *state;
    LightEffect *child;
    f32 matrix[4][4];
    s32 index;

    state = (GameFF0E0Motion *)((TimedEffect *)arg0 + 1);
    if (arg0[0x6C] & 1) {
        state->rotation[0] += state->velocity.x * gFrameTimeStep;
        state->rotation[1] += state->velocity.y * gFrameTimeStep;
        state->rotation[2] += state->velocity.z * gFrameTimeStep;
        matrix_rotate(matrix, state->rotation[0], state->rotation[1], state->rotation[2]);
        for (index = 0; index != 6; index++) {
            child = state->children[index];
            if (child != NULL) {
                f32 targetZ, targetY, targetX;
                f32 pointZ, pointY, pointX;
                f32 fraction;

                matrix_transform_point(matrix, D_800A08F0[index][0], D_800A08F0[index][1],
                              D_800A08F0[index][2], &targetX, &targetY, &targetZ);
                if (collision_cast_ray(state->position[0], state->position[1], state->position[2],
                                  targetX, targetY, targetZ, NULL, NULL,
                                  &pointX, &pointY, &pointZ, &fraction, NULL, NULL, 0.0f)) {
                    child->light->disabled = 0;
                    child->light->position[0] = (s32)pointX;
                    child->light->position[1] = (s32)pointY;
                    child->light->position[2] = (s32)pointZ;
                    child->light->range = (u32)(state->intensity * fraction);
                } else {
                    child->light->disabled = 1;
                }
            }
        }
    } else {
        for (index = 0; index < 6; index++) {
            LightEffect *disabledChild = state->children[index];
            if (disabledChild != NULL) {
                disabledChild->light->disabled = 1;
            }
        }
    }
}

void rotating_lights_event(TimedEffect *arg0, u8 *arg1, u8 arg2) {
    GameFF0E0Motion *state = (GameFF0E0Motion *)(arg0 + 1);

    if (arg2 == 0x32) {
        GameFF0E0Placement *placement = (GameFF0E0Placement *)arg1;

        state->velocity = placement->position;
        state->intensity = placement->scale;
    } else if ((arg2 == 0x30) || (arg2 == 0x31)) {
        if (arg1 == state->key) {
            if (arg2 == 0x30) {
                state->flags |= 1;
            } else {
                u8 *flags = &state->flags;

                *flags &= 0xFFFE;
            }
        }
    } else if (arg2 == 0x4E) {
        ((GameFF0E0Motion *)(arg0 + 1))->velocity = gVectorZero;
    } else if (arg2 == 0x4F) {
        effect_destroy(arg0);
    }
}
void rotating_lights_destroy_children(TimedEffect *arg0);

void rotating_lights_destroy_children(TimedEffect *arg0) {
    u8 var_s0;
    void *temp_a0;
    GameFF0E0Motion *var_s1;

    var_s0 = 0;
    var_s1 = (GameFF0E0Motion *)(arg0 + 1);
    do {
        temp_a0 = var_s1->children[var_s0];
        if (temp_a0 != 0) {
            effect_destroy(temp_a0);
        }
        var_s0++;
    } while (var_s0 < 6);
}

void rotating_lights_free_later(void *arg0) {
    rotating_lights_destroy_children(arg0);
    timed_effect_free(arg0);
}

void rotating_lights_free(void *arg0) {
    rotating_lights_destroy_children(arg0);
    timed_effect_free_later(arg0);
}
