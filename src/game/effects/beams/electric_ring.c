#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/beams/electric_ring.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct GameE35C0Owner {
    s16 x, y, z, radius, height;
    u8 pad0A[0xA];
    u8 state;
} GameE35C0Owner;

typedef struct GameE35C0Payload {
    GameE35C0Owner *owner;
    f32 accumulator;
    u8 state;
} GameE35C0Payload;

typedef struct GameE35C0Object {
    u8 pad00;
    u8 flags01;
    u8 pad02[0xA];
    u8 flags0C;
    u8 pad0D[0x1B];
    GameE35C0Payload effect;
} GameE35C0Object;

typedef struct GameE35C0Descriptor {
    f32 field00, field04, field08, field0C, field10;
    s16 field14, field16, field18, field1A, field1C;
    u8 pad1E[2];
    s32 field20, field24;
    u8 field28, field29, field2A, field2B, field2C;
    u8 pad2D[3];
} GameE35C0Descriptor;

f32 random_fraction(void);
void math_polar_to_xz(f32, f32, f32 *, f32 *);
s32 electric_arc_chain_create(void *, void *, s32, void *, f32, u8, u8, s32);

void electric_ring_update(GameE35C0Object *arg0) {
    GameE35C0Owner *owner;
    GameE35C0Payload *effect;
    u8 oldState;

    owner = arg0->effect.owner;
    oldState = arg0->effect.state;
    arg0->effect.state = owner->state;
    if (owner->state == 1) {
        if (arg0->effect.state != oldState) {
            timed_effect_send_event(0, 0x4A);
        }
    } else {
        effect = &arg0->effect;
        effect->accumulator += (0.15f + random_fraction() * 0.155f) * gFrameTimeStep;
        if (effect->accumulator > 1.0f) {
            GameE35C0Descriptor descriptor;
            Vec3f first;
            Vec3f second;
            u32 random;
            u8 angle;

            descriptor.field14 = 40;
            descriptor.field00 = 35.0f;
            descriptor.field04 = 35.0f;
            descriptor.field16 = 0;
            descriptor.field18 = 4;
            descriptor.field1A = 3;
            descriptor.field1C = 7;
            descriptor.field20 = 4;
            descriptor.field24 = 3;
            descriptor.field28 = 0x7E;
            descriptor.field29 = 0xF9;
            descriptor.field2A = 0xFF;
            descriptor.field2B = 0x7F;
            descriptor.field2C = 0x80;
            descriptor.field08 = 76.0f;
            descriptor.field0C = 103.0f;
            descriptor.field10 = 281.0f;
            first.y = (f32)(owner->y + owner->height);
            second.y = (f32)(owner->y + owner->height);
            do {
                random = random_u32();
                angle = random;
                math_polar_to_xz((f32)(random & 0xFF), (f32)owner->radius, &first.x, &first.z);
                first.x += (f32)owner->x;
                first.z += (f32)owner->z;
                angle += random_u32() % 129U + 0x40;
                math_polar_to_xz((f32)(u32)angle, (f32)owner->radius, &second.x, &second.z);
                second.x += (f32)owner->x;
                second.z += (f32)owner->z;
                electric_arc_chain_create(&first, &second, 4, &descriptor, 0.43500003f, 1, arg0->flags0C, arg0->flags01);
                effect->accumulator -= 1.0f;
            } while (effect->accumulator > 1.0f);
        }
    }
}
