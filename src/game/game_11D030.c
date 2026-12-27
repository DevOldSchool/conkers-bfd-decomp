#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_11D030.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game11D030Motion {
    f32 speed;
    Vec3f direction;
    f32 size;
    u8 kind, mode, flags, red, green, blue, alpha, field1B;
    u8 field1C, field1D, field1E, field1F, field20, field21;
    u8 pad22[2];
    s32 field24, field28;
    s16 field2C, field2E, field30;
    u8 field32, pad33;
    f32 field34;
    s8 field38, field39;
    u8 pad3A[2];
} Game11D030Motion;
typedef struct Game11D030EmitterState {
    BeamEffect *parent;
    f32 accumulator;
} Game11D030EmitterState;

f32 random_fraction(void);
void math_spherical_to_vector(s16, s16, f32, void *);
void *colored_trail_create(TrailEffectParams *, void *, s32, s32, u8, s32);

void lightning_beam_sparks_update(TimedEffect *arg0) {
    Game11D030EmitterState *state;
    BeamEffect *parent;
    Game11D030Motion *m;
    TrailEffectParams spawn;
    Game11D030Motion motion;
    state = (Game11D030EmitterState *)(arg0 + 1);
    state->accumulator += (364.0f + random_fraction() * 300.0f) * 0.001f;
    if (state->accumulator > 1.0f) {
        parent = state->parent;
        if (((Game11C2B0Link *)(parent + 1))->flags & 1) {
            spawn.position = parent->unk_40;
            spawn.flags = 5;
            spawn.callbackSet = 10;
            motion.kind = 4;
            motion.mode = 2;
            motion.flags = 3;
            motion.red = 0x9D;
            motion.green = 0x72;
            motion.blue = 0x2E;
            motion.field1B = 0;
            motion.field1C = 0;
            motion.field1D = 0;
            motion.field1E = 0;
            motion.field1F = 0xFF;
            motion.field20 = 3;
            motion.field21 = 0x24;
            motion.field24 = 0x200005;
            motion.field28 = 0x60600;
            motion.field2C = 12;
            motion.field2E = 21;
            motion.field30 = 1;
            motion.field32 = 0;
            motion.field34 = 1.0f;
            motion.field38 = -1;
            motion.field39 = 0;
            m = &motion;
            do {
                spawn.capacity = random_u32() % 3U + 3;
                spawn.timer = (random_u32() & 0xF) + 0x28;
                motion.speed = random_fraction() * 10.0f + 22.0f;
                math_spherical_to_vector(random_u32() & 0xFF, random_u32() % 31U - 0x37,
                              random_fraction() * 15.0f + 25.0f, &motion.direction);
                motion.size = (random_fraction() * 740.0f + -1761.0f) * 0.001f;
                motion.alpha = random_u32() % 101U + 0x9B;
                colored_trail_create(&spawn, NULL, (s32)m, 0, arg0->unk_0C, arg0->link.group);
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
            return;
        }
        do {
            state->accumulator -= 1.0f;
        } while (state->accumulator > 1.0f);
    }
}

typedef struct Game11D030SpawnParameters {
    f32 values[9];
    s32 handles[4];
    s32 links[4];
    s32 count;
    f32 multiplier;
    s16 angles[4];
    u8 colors[4];
    u8 state;
    s8 mode;
} Game11D030SpawnParameters;

typedef struct Game11D030SpawnOwner {
    u8 *actor;
    u8 kind, mode;
    u8 pad6[2];
    BeamEffect *data;
} Game11D030SpawnOwner;

void *memcpy(void *, const void *, u32);
s32 flare_beam_effect_create();

s32 func_150EFEC8(u8 *actor, u8 arg1, u8 arg2, u8 arg3, u8 arg4,
                   s32 arg5, u8 arg6, s32 group) {
    s32 value;
    Game11D030SpawnParameters parameters;
    BeamEffectParams descriptor;
    Game11D030SpawnOwner owner;

    owner.actor = actor;
    owner.kind = actor[0x3B];
    owner.mode = arg1;
    owner.data = (BeamEffect *)arg5;
    descriptor.texture = D_8008FD00(actor, arg1);
    descriptor.callbackSet = 3;
    descriptor.modes = 0x2203;
    descriptor.timer = 0x12C;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.red = arg2;
    descriptor.green = arg3;
    descriptor.blue = arg4;
    descriptor.colorAlpha = 0xFF;
    descriptor.height = 100.0f;
    descriptor.width = 100.0f;
    descriptor.position.x = 0.0f;
    descriptor.position.y = 0.0f;
    descriptor.position.z = 0.0f;
    descriptor.unk_28.x = 0.0f;
    descriptor.unk_28.y = 0.0f;
    descriptor.unk_28.z = 0.0f;
    descriptor.unk_34.x = 1.0f;
    descriptor.unk_34.y = 1.0f;
    descriptor.unk_34.z = 1.0f;
    descriptor.flags = 0xCD2002;
    descriptor.alpha = 0xFF;
    descriptor.intensity = 0xFF;
    descriptor.unk_46 = 0;
    descriptor.unk_47 = 6;
    descriptor.visibility = 0;
    parameters.values[1] = 160.0f;
    parameters.values[0] = 160.0f;
    parameters.values[3] = 80.0f;
    parameters.values[2] = 80.0f;
    parameters.values[4] = 0.5f;
    parameters.values[5] = 0.5f;
    parameters.values[6] = 1.0f;
    parameters.values[7] = 0.7f;
    parameters.values[8] = 0.000001f;
    parameters.handles[0] = -1;
    parameters.links[0] = -1;
    parameters.handles[1] = -1;
    parameters.links[1] = -1;
    parameters.handles[2] = -1;
    parameters.links[2] = -1;
    parameters.handles[3] = -1;
    parameters.links[3] = -1;
    parameters.count = 0;
    parameters.multiplier = 1.0f;
    parameters.angles[0] = 0;
    parameters.angles[1] = 0;
    parameters.angles[2] = 0;
    parameters.angles[3] = 0;
    parameters.colors[0] = 0xFF;
    parameters.colors[1] = 0xFF;
    parameters.colors[2] = 0xFF;
    parameters.colors[3] = 0xFF;
    parameters.state = 0xA;
    parameters.mode = -1;
    value = flare_beam_effect_create(&parameters, 0x6C, &descriptor, 0x1E, 0, 0, 0, -1, arg6, group);
    if (value != 0) {
        memcpy((FlareBeamEffect *)value + 1, &owner, 0xC);
    }
    return value;
}

s32 func_150F00EC(FlareBeamEffect *arg0) {
    BeamEffect *object;
    Game11C2B0Link *motion;

    object = ((Game11D030SpawnOwner *)(arg0 + 1))->data;
    motion = (Game11C2B0Link *)(object + 1);
    if (motion->flags & 1) {
        arg0->beam.position = object->position;
        arg0->beam.unk_40.x = object->position.x + (motion->direction.x * 500.0f);
        arg0->beam.unk_40.y = object->position.y + (motion->direction.y * 500.0f);
        arg0->beam.unk_40.z = object->position.z + (motion->direction.z * 500.0f);
        arg0->beam.flags |= 6;
    } else {
        arg0->beam.flags &= ~4;
        arg0->beam.flags &= ~2;
    }
    return 1;
}
void *memcpy(void *, const void *, u32);

LightEffect *func_150F0198(u8 range, u8 arg1, u8 arg2, u8 arg3, s32 arg4, u8 arg5, s32 group) {
    LightEffect *value;
    struct {
        s32 payload;
        s32 position[3];
        LightSettings settings;
    } locals;

    locals.payload = arg4;
    locals.settings.flags = 2;
    locals.settings.updateCallback = -1;
    locals.settings.timer = 0x12C;
    locals.settings.callbackSet = 0x21;
    locals.position[0] = 0;
    locals.position[1] = 0;
    locals.position[2] = 0;
    value = light_effect_create(&locals.settings, &locals.position[0], range, arg1, arg2,
                          arg3, 0xFF, 0, 4, arg5, group);
    if (value != 0) {
        memcpy(value + 1, &locals.payload, 4);
    }
    return value;
}
