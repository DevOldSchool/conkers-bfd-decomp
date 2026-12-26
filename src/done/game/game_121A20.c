#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_121A20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_secondary_stream_families.md
 */

/* The particle kinds and their scales of the two rows of D_80088B20 (3 and 16 choices), from which
 * func_150F4DEC here and func_150FAAEC in game_127060 pick one at random.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u16 D_800A19F0[3] = { 9, 10, 11 };
const f32 D_800A19F8[3] = { 1.0f, 1.0f, 1.0f };
const u16 D_800A1A04[16] = {
    6, 7, 8, 0x23, 0x24, 0x25, 0x2D, 0x2E, 0x52, 0xA8, 0xA9, 0xAA, 0xAB, 0xBE, 0xBF, 0x95,
};
const f32 D_800A1A24[16] = {
    0.2f, 0.1f, 0.1f, 0.025f, 0.025f, 0.08f, 0.2f, 0.2f,
    0.1f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.35f, 0.2f,
};

void *memcpy(void *, const void *, u32);

typedef struct {
    f32 field00, field04, field08, field0C;
    Vec3f angles, scale, position, velocity;
    f32 field40, field44, field48, field4C;
    s32 flags;
    s16 lifetime, kind;
    u8 field58;
    u8 unknown59[3];
    s32 field5C;
    u8 field60, field61, field62, field63, field64, field65;
    u8 field66, field67, field68;
    s8 field69;
    u8 field6A, unknown6B;
    s32 field6C;
    u8 field70, unknown71;
    s16 field72, field74;
    u8 unknown76[2];
    s32 field78;
} Game121A20Descriptor;

typedef struct {
    f32 duration;
    Vec3f position;
    f32 angle, rate, cosine, sine, radius;
    u8 flags;
} Game121A20Motion;

typedef struct Game121A20Actor {
    u8 unk_00[0x20];
    Vec3f rot;
    u8 unk_2C[0xC];
    Vec3f pos;
    Vec3f vel;
    Vec3f rotVel;
    u8 unk_5C[0x14];
    u8 opacity;
    u8 field71;
    u8 unk_72[0x16];
    u32 sound;
    u8 unk_8C[0xE4];
    Game121A20Motion motion;
} Game121A20Actor;

f32 func_150ADA68(void);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
void *func_1513264C(void *, s32, s32, s32, s32, u8, s32);

void func_150F4570(Vec3f *arg0, Vec3f *arg1, u8 arg2,
                   f32 arg3, f32 arg4, f32 arg5, u8 arg6, s32 arg7, u8 arg8, s32 group) {
    Game121A20Descriptor descriptor;
    Vec3f direction;
    Vec3f delta;
    f32 length;
    f32 inverse;
    Game121A20Motion motion;
    u8 *result;

    delta.x = arg1->x - arg0->x;
    delta.y = arg1->y - arg0->y;
    delta.z = arg1->z - arg0->z;
    if (vector_normalize(&delta.x, &direction.x, &length, &inverse) != 0) {
        motion.flags = (arg6 != 0 ? 1 : 0) | (arg7 != 0 ? 2 : 0);
        motion.duration = length * arg4;
        motion.position = *arg0;
        motion.angle = func_150ADA68() * 6.2831855f;
        motion.rate = func_150ADA68() * 0.2f + 0.080000006f;
        if (func_150ADA20() & 1) {
            motion.rate = -motion.rate;
        }
        motion.radius = func_150ADA68() * 21.0f + 13.0f;
        {
            f32 angle = func_150ADA68() * 6.2831855f;
            motion.cosine = func_15047C00(angle);
            motion.sine = func_15047D60(angle);
        }
        descriptor.field00 = 1.0f;
        descriptor.field04 = 1.0f;
        descriptor.field0C = arg5;
        descriptor.field08 = arg5;
        descriptor.angles.x = func_150ADA68() * 360.0f;
        descriptor.angles.y = func_150ADA68() * 360.0f;
        descriptor.angles.z = func_150ADA68() * 360.0f;
        descriptor.scale.x = 1.0f;
        descriptor.scale.y = 1.0f;
        descriptor.scale.z = 1.0f;
        descriptor.position = *arg0;
        descriptor.velocity.x = direction.x * arg3;
        descriptor.velocity.y = direction.y * arg3;
        descriptor.velocity.z = direction.z * arg3;
        descriptor.field40 = func_150ADA68() * 21.903002f + -10.951501f;
        descriptor.field44 = 0.0f;
        descriptor.field48 = func_150ADA68() * 21.903002f + -10.951501f;
        descriptor.flags = 0x14900;
        descriptor.lifetime = 0x12C;
        descriptor.kind = arg2;
        descriptor.field58 = 8;
        descriptor.field60 = 0xFF;
        descriptor.field61 = 0x16;
        descriptor.field5C = 0;
        descriptor.field62 = 7;
        descriptor.field63 = 0;
        descriptor.field64 = 0;
        descriptor.field65 = 0;
        descriptor.field66 = 0;
        descriptor.field67 = 0;
        descriptor.field68 = 2;
        descriptor.field69 = -1;
        descriptor.field6A = 2;
        descriptor.field6C = 0;
        descriptor.field70 = 0;
        descriptor.field72 = 1;
        descriptor.field74 = 0xFF;
        descriptor.field4C = 0.0f;
        descriptor.field78 = arg7;
        result = func_1513264C(&descriptor, 3, 0xFF, 0, 0x28, arg8, group);
        if (result != NULL) {
            memcpy(result + 0x170, &motion, 0x28U);
        }
    }
}
/* Call context: func_1514373C: unique active project prototype */
void func_1514373C(f32, f32, f32 *, f32 *);

s32 func_150F48D0(Game121A20Actor *arg0) {
    Game121A20Motion *motion = &arg0->motion;

    motion->duration -= gFrameTimeStep;
    if (motion->duration <= 0.0f) {
        return 0;
    }
    // RULE-EXCEPTION: block, its end keeps lwc1 $f6,0x50($a0) and lwc1 $f18,0x20($a0) after the pos.z store at 0x150F49DC; function-scope locals score 285
    {
        f32 vertical;
        f32 horizontal;

        func_1514373C(motion->angle, motion->radius, &horizontal, &vertical);
        motion->angle += motion->rate * gFrameTimeStep;
        motion->position.x += arg0->vel.x * gFrameTimeStep;
        motion->position.y += arg0->vel.y * gFrameTimeStep;
        motion->position.z += arg0->vel.z * gFrameTimeStep;
        arg0->pos.x = motion->position.x + horizontal * motion->cosine;
        arg0->pos.y = motion->position.y + vertical;
        arg0->pos.z = motion->position.z - horizontal * motion->sine;
    }
    arg0->rot.x += arg0->rotVel.x * gFrameTimeStep;
    arg0->rot.y += arg0->rotVel.y * gFrameTimeStep;
    arg0->rot.z += arg0->rotVel.z * gFrameTimeStep;
    // RULE-EXCEPTION: falls off the end, the reference sets no return value on the update path ($v0 still holds motion, reloaded at 0x150F4930); return 1 inserts li v0,1 at 0x150F49F4 (scores 200)
}

Vec3f *camera_get_position(s32);
void func_1000F9D4(s32, s32, s32, s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

s32 func_150F4A38(Game121A20Actor *arg0) {
    Game121A20Motion *nested = &arg0->motion;
    f32 distance;
    u32 handle;

    if ((nested->flags & 1) || (nested->flags & 2)) {
        Vec3f delta;
        Vec3f *camera;

        camera = camera_get_position(0);
        delta.x = arg0->pos.x - camera->x;
        delta.y = arg0->pos.y - camera->y;
        delta.z = arg0->pos.z - camera->z;
        distance = vector_length(&delta);
    }
    if (nested->flags & 1) {
        if (distance < 500.0f) {
            arg0->opacity = 0;
        } else if (distance < 1200.0f) {
            arg0->opacity = (u32) ((f64) (distance - 500.0f) * 0.0014285714285714286 * 255.0);
        } else {
            arg0->opacity = 255;
        }
    }
    if ((nested->flags & 2) && !(nested->flags & 4)) {
        handle = arg0->sound >> 16;
        if (handle != 0) {
            func_1000F9D4(handle & 0xFFFF, (s16) (s32) arg0->pos.x,
                         (s16) (s32) arg0->pos.y, (s16) (s32) arg0->pos.z);
        } else if (distance < 200.0f) {
            handle = sound_play(arg0->sound & 0xFFFF,
                (u16) ((func_150ADA20() & 0x3FFF) + 0x4000), 0, 0, -1,
                (s32) arg0->pos.x, (s32) arg0->pos.y, (s32) arg0->pos.z,
                10000, 20000);
            arg0->sound |= handle << 16;
        }
    }
    return 1;
}


void func_150F4CFC(Game121A20Actor *arg0, u8 arg1, u8 arg2) {
    Game121A20Motion *nested = &arg0->motion;

    if (arg2 == 0x4E) {
        arg0->field71 = 0;
        nested->flags |= 5;
    } else if (arg2 == 0x4F) {
        effect_destroy((u8 *)arg0);
    }
}

void func_150F4D5C(struct108 *arg0, s8 arg1, u8 arg2, u8 arg3, s32 group) {
    struct {
        struct108 *field_0;
        f32 field_4;
        s8 field_8;
        u8 field_9;
        u8 padA[2];
    } packet;
    u8 *temp_v0;

    packet.field_0 = arg0;
    packet.field_4 = 0.0f;
    packet.field_8 = arg1;
    packet.field_9 = arg2;
    temp_v0 = timer_callback_object_create(0x12C, -1, 0x56, -1, 0, 0, 0xC, (s32) arg3, group);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 0x28, &packet, 0xC);
    }
}
typedef struct GameF4DECState {
    struct108 *owner;
    f32 pending;
    s8 callback;
    u8 group;
    u8 padA[2];
} GameF4DECState;

void func_150F4570(Vec3f *, Vec3f *, u8, f32, f32, f32, u8, s32, u8, s32);

/* This unit's .data section, 0x80088B20-0x80088B3C plus end-of-object padding
 * to 0x80088B40 (partial: the start is the nearest boundary). game_127060 also
 * reads the second D_80088B20 entry.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
ParticleChoices D_80088B20[] = {
    { 3, { 0 }, D_800A19F0, D_800A19F8 },
    { 16, { 0 }, D_800A1A04, D_800A1A24 },
};
s32 (*D_80088B38[])(void) = { func_150F51BC };

void func_150F4DEC(TimedEffect *arg0) {
    ParticleChoices *choices;
    GameF4DECState *state;
    Vec3f *camera;
    Vec3f first;
    Vec3f second;
    f32 duration;
    s32 index;
    s32 base;
    Vec3f swap;

    state = (GameF4DECState *)(arg0 + 1);
    if (state->callback != -1 && D_80088B38[state->callback]() == 0) return;
    state->pending += (0.051000003f + func_150ADA68() * 0.15300001f) * gFrameTimeStep;
    if (state->pending > 1.0f) {
        camera = camera_get_position(state->owner->viewIndex);
        base = (state->owner->viewYaw + 180.0f) * 0.7111111f;
        do {
            math_polar_to_xy(base + 0x15, func_150ADA68() * 381 + 254.0f, &first.x, &first.z);
            first.y = func_150ADA68() * 212.0f + -133.0f;
            first.x += camera->x;
            first.y += camera->y;
            first.z += camera->z;
            math_polar_to_xy(base - 0x15, func_150ADA68() * 381 + 254.0f, &second.x, &second.z);
            second.y = func_150ADA68() * 212.0f + -133.0f;
            second.x += camera->x;
            second.y += camera->y;
            second.z += camera->z;
            if (func_150ADA20() & 1) {
                swap = first;
                first = second;
                second = swap;
            }
            choices = &D_80088B20[state->group];
            index = ((u32)func_150ADA20() % choices->count) & 0xFF;
            duration = func_150ADA68() * 10.0f + 5.0f;
            func_150F4570(&first, &second, choices->kinds[index], duration, 1.0f / duration,
                         choices->scales[index] * (func_150ADA68() * 0.075f + 0.075f),
                         0, 0, arg0->unk_0C, arg0->link.group);
            state->pending -= 1.0f;
        } while (state->pending > 1.0f);
    }
}
