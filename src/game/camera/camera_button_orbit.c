#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_button_orbit.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void vector_rotate_about_point(f32 *, f32 *, f32, f32 *);

typedef struct Game15A840State {
    u8 pad0[0x14];
    s32 direction;
    u8 pad18[0xC];
    s32 counter;
    f32 rate;
} Game15A840State;

typedef struct Game15A840Owner {
    u8 pad0[0x2C];
    u32 flags2C;
    u8 pad30[0x54];
    u32 flags84;
    u8 pad88[0x21C];
    f32 target[3];
    u8 pad2B0[0x48];
    f32 vector[3];
    u8 pad304[0x68];
    u16 *input;
    u8 pad370[0x328];
    s32 lock;
    Game15A840State state;
} Game15A840Owner;

void camera_orbit_from_buttons(Game15A840Owner *camera) {
    Game15A840State *state;
    u16 input;
    f32 value;
    f32 clamped;

    input = *camera->input;
    state = &camera->state;
    if ((input & 3) && !(camera->flags84 & 0x200000)) {
        if (camera->lock == 0) {
            if (input & 1) {
                camera->state.direction = 1;
            } else {
                camera->state.direction = -1;
            }
            state->counter++;
            state->rate += (f32)camera->state.direction * 0.5f * gFrameTimeStep;
            value = state->rate;
            if (value < -10.0f) {
                state->rate = -10.0f;
            } else {
                if (value > 10.0f) {
                    clamped = 10.0f;
                } else {
                    clamped = value;
                }
                state->rate = clamped;
            }
            if (camera->flags2C & 0x400) {
                state->counter = 0x14;
                return;
            }
            vector_rotate_about_point(camera->vector, camera->target,
                         (state->rate * gFrameTimeStep) / 2.5f, camera->vector);
        }
    } else {
        if (state->rate != 0.0f) {
            state->rate -= state->rate * 0.2f * gFrameTimeStep;
            vector_rotate_about_point(camera->vector, camera->target,
                         (state->rate * gFrameTimeStep) / 2.5f, camera->vector);
        }
    }
}
