#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/spin_wave_and_dog_fish_quads.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

void placed_object_update_x_spin_wave(PlacedObject *object) {
    f32 velocity;
    f32 angle;
    f32 wave;
    s32 timer;

    angle = object->angleX;
    velocity = object->spinX;
    if (angle > 180.0f) {
        angle -= 360.0f;
    }
    timer = object->unk_7C.w;
    timer += gFrameTicks;
    velocity -= angle * 0.009f;
    if (timer >= 256.0f) {
        timer -= 256.0f;
        sound_play(0xF, 0x55F0U, 0, 0, 0, object->x, object->y, object->z, 0x1F4, 0x3E8);
    }
    object->unk_7C.w = timer;
    wave = math_sin_byte(timer);
    velocity += wave * 0.1f;
    if ((object->flags & 4) == 4) {
        velocity += 0.1f;
    }
    velocity *= 0.8f;
    object->spinX = velocity;
    object->angleX = object->angleX + velocity;
    angle = object->angleX;
    if (angle < 0.0f) {
        object->angleX = angle + 360.0f;
        return;
    }
    if (angle >= 360.0f) {
        object->angleX = angle - 360.0f;
    }
}
typedef struct GameF21D0ScrollState {
    s32 enabled;
    s16 initialPhase;
    u8 pad6[2];
    f32 speed;
    f32 remainder;
} GameF21D0ScrollState;

void *memory_alloc(s32, s32, s32, s32);
s32 placed_object_find_texture_commands(s8 *, s32 *);
s32 flat_asset_load(s32, s32 *, s32, s32);
void placed_object_add_texture_binding(s32, s32, s32, s32, s32);

void placed_object_scroll_bound_texture(PlacedObject *object) {
    u8 *resource;
    s32 limit;
    GameF21D0ScrollState *initialState;
    s32 adjustment;
    GameF21D0ScrollState *state;
    s32 mode;
    s32 index;
    s32 result;

    mode = object->state & 3;
    initialState = object->unk_7C.p;
    if (initialState == NULL) {
        state = memory_alloc(0x10, 1, 0, 0);
        object->unk_7C.p = state;
        placed_object_find_texture_commands((s8 *)object->commands, (s32 *)state);
        state->initialPhase = object->sourceVertices->v.tc[1];
        state->speed = 0;
        state->remainder = 0;
    } else {
        state = initialState;
    }
    if (mode == 0 || mode == 2) {
        resource = gScrollWrongTextureId;
    } else {
        resource = gScrollRightTextureId;
    }
    if (mode == 0 || mode == 3) {
        state->speed = 0;
        state->remainder = 0;
    } else if (mode == 2) {
        if (state->speed < 300.0f) {
            state->speed = state->speed + 25.0f * (f32)gFrameTicks;
        } else {
            state->speed = 300.0f;
        }
    } else if (mode == 1) {
        s32 phase;
        s32 initialPhase;

        if (state->speed > 100.0f) {
            state->speed = state->speed - 25.0f * (f32)gFrameTicks;
        } else {
            state->speed = 100.0f;
            phase = object->vertices[gFrameBufferIndex]->v.tc[1] % 1024;
            while (phase < 0) {
                phase += 1024;
            }
            initialPhase = state->initialPhase % 1024;
            while (initialPhase < 0) {
                initialPhase += 1024;
            }
            if (phase >= initialPhase && (f32)phase - state->speed <= (f32)initialPhase) {
                state->speed = (f32)(phase - initialPhase);
                object->state &= 0xFFFC;
                object->state |= 3;
            }
        }
    }
    if (state->speed != 0.0f) {
        for (index = 0; index < object->vertexCount; index++) {
            object->vertices[gFrameBufferIndex][index].v.tc[1] =
                (f32)object->vertices[gFrameBufferIndex][index].v.tc[1] - state->speed;
        }
    }
    if (object->vertices[gFrameBufferIndex]->v.tc[1] < -0x2800) {
        for (index = 0; index < object->vertexCount; index++) {
            object->vertices[gFrameBufferIndex][index].v.tc[1] += 0x2800;
        }
    }
    adjustment = 0;
    result = flat_asset_load((s32)resource, &limit, 3, 0);
    if (state->enabled != 0) {
        adjustment = limit + result - 0x200;
    }
    placed_object_add_texture_binding((s32)object, result, adjustment, 4, 5);
}

void dog_fish_destroy_animated_quads(void) {
    void **entry;
    void **end;
    void *quad;

    end = (entry = gDogFishAnimatedQuads, &gBugaGroundMarkQueue);
    do {
        quad = *entry;
        if (quad != 0) {
            effect_destroy(quad);
        }
        entry++;
        entry[-1] = 0;
    } while (entry != end);
}
