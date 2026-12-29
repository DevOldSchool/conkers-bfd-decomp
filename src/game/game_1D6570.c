#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1D6570.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

typedef struct {
    s8 field_0;
    u8 pad_1[3];
    s32 field_4;
    f32 field_8;
    f32 field_C;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    f32 field_20;
    s8 field_24;
    s8 field_25;
    s8 field_26;
} Game1D6570Descriptor;

void *memcpy(void *, const void *, u32);
s32 scatter_effect_create(Game1D6570Descriptor *, s16, s32, u8, s32);

void func_151A90C0(s32 arg0, s32 arg1) {
    Game1D6570Descriptor descriptor;
    f32 parity;
    s8 payload[1];
    s32 result;

    descriptor.field_0 = 2;
    descriptor.field_4 = arg0;
    parity = (f32)(arg1 & 1);
    if (parity) {
        descriptor.field_8 = 0.0000014f;
    } else {
        descriptor.field_8 = 0.0000004f;
    }
    if (parity) {
        descriptor.field_C = 0.0000008f;
    } else {
        descriptor.field_C = 0.0000006f;
    }
    descriptor.field_10 = 0.0f;
    descriptor.field_14 = 0.0f;
    descriptor.field_18 = 0.0f;
    descriptor.field_1C = 0.0f;
    descriptor.field_20 = 0.0f;
    descriptor.field_24 = 1;
    descriptor.field_25 = -1;
    descriptor.field_26 = 0;
    payload[0] = arg1;
    result = scatter_effect_create(&descriptor, -1, 1, 0xFF, 0);
    if (result != 0) {
        memcpy((ScatterEffect *)result + 1, payload, 1);
    }
}
typedef struct Game1D6570ParticleOwner {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x4B];
    u8 field58;
} Game1D6570ParticleOwner;

f32 random_fraction(void);
void *quad_effect_create_on_triangle_with_lights(QuadEffectParams *, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);

void func_151A91AC(Game1D6570ParticleOwner *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    void *result;
    QuadEffectParams particle;
    f32 size;
    Game1D6570Choices choices;
    struct {
        u32 first;
        u32 second;
        u32 third;
    } random;

    choices = D_8008F9A4;
    size = random_fraction() * 50.0f + 50.0f;
    particle.texture = choices.values[random_u32() % 3U];
    particle.callbackSet = 0;
    particle.unk_16 = 0;
    particle.unk_17 = 7;
    particle.frame = 0;
    particle.frameSpeed = 0;
    particle.flags = 0x1701;
    particle.timer = 0x3C;
    particle.alpha = 0xA0;
    particle.intensity = 0xFF;
    particle.red = 0;
    particle.green = 0;
    particle.blue = 0;
    particle.colorAlpha = 0xFF;
    particle.unk_18 = 0x3B0002;
    random.first = random_u32();
    random.second = random_u32();
    random.third = random_u32();
    result = quad_effect_create_on_triangle_with_lights(&particle, 1, 0, (s32)&arg0->field58,
                  arg1[0], arg1[1], arg1[2], size, size,
                  random.first & 0xFF, (random.third & 1) + (random.second & 1),
                  3, 0xFF, 0, arg0->fieldC, arg0->group);
}
void func_151A931C(void *arg0, u8 *arg1, u8 arg2) {
    if (arg2 == 0x17) {
        ScatterState *state = &((ScatterEffect *)arg0)->scatter;

        if (*(u8 *)((ScatterEffect *)arg0 + 1) == ((EffectEvent *)arg1)->subject.key) {
            state->flags |= 1;
        }
    } else if (arg2 == 0x18) {
        ScatterState *state = &((ScatterEffect *)arg0)->scatter;

        if (*(u8 *)((ScatterEffect *)arg0 + 1) == ((EffectEvent *)arg1)->subject.key) {
            state->flags &= ~1;
        }
    }
}
typedef struct Game1D6570Actor {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x73];
    Game1D6570Emitter emitter;
} Game1D6570Actor;


void func_151A9390(u8 arg0, u8 arg1, void *arg2, f32 *arg3,
                   f32 arg4, f32 arg5, s16 arg6, u8 arg7, s32 group) {
    Game1D6570Descriptor descriptor;
    s32 result;
    s32 flag0;
    LightSettings light;
    s32 position[3];
    s32 flag1;
    Game1D6570Emitter *emitter;

    if (arg1 < 9) {
        flag0 = (arg0 & 1) ? 4 : 0;
        flag1 = arg2 != 0 ? 2 : 0;
        descriptor.field_0 = ((arg0 & 2) ? 8 : 0) | 1 | flag1 | flag0;
        descriptor.field_4 = (s32)arg2;
        descriptor.field_8 = D_8008F9AC[arg1].first;
        descriptor.field_C = D_8008F9AC[arg1].second;
        if (arg3 != 0) {
            *(Vec3f *)&descriptor.field_10 = *(Vec3f *)arg3;
        } else {
            descriptor.field_10 = 0.0f;
            descriptor.field_14 = 0.0f;
            descriptor.field_18 = 0.0f;
        }
        descriptor.field_24 = 2;
        descriptor.field_25 = -1;
        descriptor.field_26 = 1;
        descriptor.field_1C = arg4;
        descriptor.field_20 = arg5;
        result = scatter_effect_create(&descriptor, arg6, 0x2C, arg7, group);
        if (result != 0) {
            emitter = &((Game1D6570Actor *)result)->emitter;
            memcpy(emitter, D_8008F9AC[arg1].data, 0x2C);
            if (arg0 & 8) {
                emitter->flags28 |= 1;
            }
            if (arg0 & 0x10) {
                emitter->flags28 |= 2;
            }
        }
        if (arg0 & 4) {
            light.flags = (arg6 == -1 ? 0 : 1) | 2;
            light.updateCallback = 2;
            light.timer = arg6 == -1 ? 300 : arg6;
            light.callbackSet = D_8008F9AC[arg1].callbackSet;
            if (arg3 != 0) {
                position[0] = arg3[0];
                position[1] = arg3[1];
                position[2] = arg3[2];
            } else {
                position[0] = ((s16 *)arg2)[0];
                position[1] = ((s16 *)arg2)[1];
                position[2] = ((s16 *)arg2)[2];
            }
            light_effect_create_flicker_at(&light, position, D_8008F9AC[arg1].field8, D_8008F9AC[arg1].field9,
                D_8008F9AC[arg1].fieldA, 255, 0, 0, D_8008F9AC[arg1].fieldC, 255, 1);
        }
    }
}
typedef struct Game1D6570Payload {
    f32 field0;
    s16 field4;
} Game1D6570Payload;

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
s32 rising_beam_create(s32, f32 *, s16, s32, s32, f32, f32, f32,
    u8, u8, u8, s32, u8, s16, s16, s32, u8, s32);

/* What rising_beam_create makes: a beam with 0x50 bytes of its own before the payload of the caller. */
typedef struct Game1D6570RisingBeam {
    BeamEffect beam;
    u8 unk_110[0x50];
} Game1D6570RisingBeam;

void func_151A9634(Game1D6570Actor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 position[2];
    s32 choice;
    Game1D6570Payload payload;
    s32 kind;
    s32 flags;
    s32 result;
    Game1D6570Emitter *emitter;
    u32 random2;
    u32 random1;

    emitter = &arg0->emitter;
    position[0] = random_fraction() * emitter->field8 + emitter->field0;
    position[1] = random_fraction() * emitter->fieldC + emitter->field4;
    payload.field0 = random_fraction() * emitter->field24 + emitter->field20;
    payload.field4 = random_u32() % (u32)(emitter->field16 + 1) + emitter->field14;
    random1 = random_u32();
    random2 = random_u32();
    if (emitter->flags28 & 1) {
        kind = 0x71;
    } else {
        if (random_u32() & 1) {
            choice = 0x13;
        } else {
            choice = 0x14;
        }
        kind = choice;
    }
    flags = (emitter->flags28 & 2) ? 0 : 2;
    result = rising_beam_create(arg1, position,
        (s16)(random1 % (u32)(emitter->field12 + 1) + emitter->field10),
        (random2 % (u32)(emitter->field1A + 1) + emitter->field18) & 0xFF,
        0, 0.0f, 1.0f, 1.0f, 0x21, 0x23, 2, kind, flags,
        emitter->field1C, emitter->field1E, 8, arg0->fieldC, arg0->group);
    if (result != 0) {
        memcpy((Game1D6570RisingBeam *)result + 1, &payload, 8);
    }
}
f32 random_fraction(void);
void math_polar_to_xz(f32, f32, f32 *, f32 *);
s32 collision_find_ground(f32 *, u16, f32, void *);

void ground_points_run_callback(f32 *arg0, f32 arg1, f32 arg2, f32 *arg3,
                    s32 arg4, u8 arg5, s32 arg6, u8 arg7, s32 arg8) {
    struct { f32 f0; u8 pad4[0x14]; s32 f18; u8 f1C; u8 f1D; u8 pad1E[2]; s32 f20; } fallback;
    f32 position[3];
    f32 callbackPosition[3];
    f32 random;
    f32 angleScale;

    if (arg3 == 0) {
        arg3 = &fallback.f0;
        arg3[0] = 99999.9f;
        fallback.f18 = 0;
        fallback.f1C = 7;
        fallback.f1D = 0;
        fallback.f20 = 0;
    }
    position[1] = arg0[1];
    if (arg4 > 0) {
        angleScale = 3.1415927f;
        do {
            random = random_fraction();
            math_polar_to_xz((random + random) * angleScale,
                           random_fraction() * arg2,
                           &position[0], &position[2]);
            position[0] += arg0[0];
            position[2] += arg0[2];
            if (collision_find_ground(position, 0, arg1, arg3) != 0) {
                callbackPosition[0] = position[0];
                callbackPosition[1] = arg3[0];
                callbackPosition[2] = position[2];
                gGroundPointCallbacks[(u8)arg5](callbackPosition, (s32)arg3,
                                       arg6, (u8)arg7, arg8);
            }
            arg4--;
        } while (arg4 > 0);
    }
}
