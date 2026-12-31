#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/lighting/rotating_lights.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_child_chain_render_lists.md
 */

typedef struct {
    f32 position[3];
    f32 rotation[3];
    Vec3f angularVelocity;
    void *children[6];
    f32 rangeScale;
    void *zone;
    u8 flags;               // 1: on
} RotatingLightState;

void matrix_rotate(void *, f32, f32, f32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

void rotating_lights_update(u8 *timer) {
    RotatingLightState *state;
    LightEffect *child;
    f32 matrix[4][4];
    s32 index;

    state = (RotatingLightState *)((TimedEffect *)timer + 1);
    if (timer[0x6C] & 1) {
        state->rotation[0] += state->angularVelocity.x * gFrameTimeStep;
        state->rotation[1] += state->angularVelocity.y * gFrameTimeStep;
        state->rotation[2] += state->angularVelocity.z * gFrameTimeStep;
        matrix_rotate(matrix, state->rotation[0], state->rotation[1], state->rotation[2]);
        for (index = 0; index != 6; index++) {
            child = state->children[index];
            if (child != NULL) {
                f32 directionZ, directionY, directionX;
                f32 pointZ, pointY, pointX;
                f32 fraction;

                matrix_transform_point(matrix, gRotatingLightDirections[index][0], gRotatingLightDirections[index][1],
                              gRotatingLightDirections[index][2], &directionX, &directionY, &directionZ);
                if (collision_cast_ray(state->position[0], state->position[1], state->position[2],
                                  directionX, directionY, directionZ, NULL, NULL,
                                  &pointX, &pointY, &pointZ, &fraction, NULL, NULL, 0.0f)) {
                    child->light->disabled = 0;
                    child->light->position[0] = (s32)pointX;
                    child->light->position[1] = (s32)pointY;
                    child->light->position[2] = (s32)pointZ;
                    child->light->range = (u32)(state->rangeScale * fraction);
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

void rotating_lights_event(TimedEffect *timer, u8 *event, u8 code) {
    RotatingLightState *state = (RotatingLightState *)(timer + 1);

    if (code == 0x32) {
        RotatingLightPreset *preset = (RotatingLightPreset *)event;

        state->angularVelocity = preset->angularVelocity;
        state->rangeScale = preset->rangeScale;
    } else if ((code == 0x30) || (code == 0x31)) {
        if (event == state->zone) {
            if (code == 0x30) {
                state->flags |= 1;
            } else {
                u8 *flags = &state->flags;

                *flags &= 0xFFFE;
            }
        }
    } else if (code == 0x4E) {
        ((RotatingLightState *)(timer + 1))->angularVelocity = gVectorZero;
    } else if (code == 0x4F) {
        effect_destroy(timer);
    }
}
void rotating_lights_destroy_children(TimedEffect *timer);

void rotating_lights_destroy_children(TimedEffect *timer) {
    u8 index;
    void *child;
    RotatingLightState *state;

    index = 0;
    state = (RotatingLightState *)(timer + 1);
    do {
        child = state->children[index];
        if (child != 0) {
            effect_destroy(child);
        }
        index++;
    } while (index < 6);
}

void rotating_lights_free_later(void *timer) {
    rotating_lights_destroy_children(timer);
    timed_effect_free(timer);
}

void rotating_lights_free(void *timer) {
    rotating_lights_destroy_children(timer);
    timed_effect_free_later(timer);
}
