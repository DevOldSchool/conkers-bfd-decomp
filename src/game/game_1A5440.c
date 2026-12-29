#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1A5440.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct {
    u8 unk_00[0x10];
    s32 unk_10;
    s32 unk_14;
    s32 x;
    s32 y;
    s32 z;
    u8 unk_24[0xA];
    s16 unk_2E;
    s16 field30;
    s16 field32;
    u8 unk_34;
    u8 unk_35;
    u8 unk_36;
    u8 unk_37;
} Game1A5440Target;


typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Game1A5440Vec;

/* Spawn record copied to child + 0x10; the field names follow Game1A5440Actor. */
typedef struct {
    /* 0x00 */ TextureSource *resource;
    /* 0x04 */ Game1A5440Target *target;
    /* 0x08 */ s32 field18;
    /* 0x0C */ s16 field1C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 field20;
    /* 0x12 */ s16 field22;
    /* 0x14 */ s16 field24;
    /* 0x16 */ s16 field26;
    /* 0x18 */ s16 field28;
    /* 0x1A */ s16 field2A;
    /* 0x1C */ u8 unk_1C[3];
    /* 0x1F */ u8 unk_1F;
    /* 0x20 */ s16 field30;
    /* 0x22 */ s16 field32;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ u8 unk_2A;
    /* 0x2B */ u8 field3B;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 unk_2F;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s16 field44;
    /* 0x36 */ u8 unk_36[2];
} Game1A5440ActorData;

/* Spark child: the spawn record lives at + 0x10. */
typedef struct Game1A5440Actor {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ Game1A5440ActorData data;
    /* 0x48 */ s8 unk_48;
} Game1A5440Actor;

void bcopy(void *, void *, s32);

void swarm_create(u8 count, s32 resource, u8 arg2, s32 x, s32 y, s32 z, s32 arg6, s32 arg7, s32 arg8,
                   s32 arg9, s32 arg10) {
    Game1A5440ActorData data;
    Game1A5440Target *emitter;
    Game1A5440Actor *object;
    s32 i;
    // RULE-EXCEPTION: constant-only local, its four loads end the uopt block before the loop so arg2
    // (0x15177FB0 andi $s3,$a2,0xff) and i (0x151780EC move $s3,$zero) share $s3; literal 0xFF scores 393
    // (frame 0xe8), an unused u8 local 114; a zero local for field26..field2A also scores 0
    u8 alpha = 0xFF;
    s32 angle;
    f32 cosine;
    f32 sine;
    f32 radius;
    s32 sx;
    s32 sy;
    s32 sz;

    emitter = effect_create(0x3A, 0, 0x38, 0, arg8, 1);
    if (emitter == NULL) {
        return;
    }
    // RULE-EXCEPTION: reuse, arg10 holds the size (0x15178014 lw $v1,0x118($sp) then li $v1,0x118/0x8C);
    // a separate s16 size local scores 215; a ternary assignment also scores 0 (interchangeable)
    if (arg10 == 0) {
        arg10 = 0x118;
    } else {
        arg10 = 0x8C;
    }
    if (resource != 0) {
        emitter->unk_10 = resource;
        emitter->unk_14 = 0x80000000;
    } else {
        emitter->unk_10 = (x << 16) | (y & 0xFFFF);
        emitter->unk_14 = z << 16;
    }
    emitter->x = x;
    emitter->y = y;
    emitter->z = z;
    emitter->field30 = 0;
    emitter->field32 = 0x320;
    emitter->unk_35 = count;
    emitter->unk_34 = arg2;
    emitter->unk_37 = arg9;
    emitter->unk_2E = 0;
    data.resource = gEffectTextureSource6;
    data.target = emitter;
    data.field26 = 0;
    data.field28 = 0;
    data.field2A = 0;
    data.unk_1F = 6;
    data.field30 = 0;
    data.field32 = 0;
    data.unk_24 = arg10;
    data.unk_26 = arg10;
    data.unk_28 = arg7;
    data.unk_2A = 0;
    data.unk_2C = alpha;
    data.unk_2D = alpha;
    data.unk_2E = alpha;
    data.unk_2F = alpha;
    data.field44 = 0;
    for (i = 0; i < count; i++) {
        angle = random_u32() & 0xFF;
        cosine = math_sin_byte(angle);
        sine = math_cos_byte(angle);
        radius = (u16)random_u32() * 50.0f * (1.0f / 65536.0f);
        sx = x + radius * cosine;
        sz = z + radius * sine;
        sy = (u8)random_u32() + y - 78;
        data.field3B = (random_u32() & 7) + 7;
        data.field1C = 0;
        data.unk_0E = 0;
        data.field20 = sx;
        data.field22 = sy;
        data.field24 = sz;
        object = effect_create(0x3B, 0, 0x4C, 0, arg8, 1);
        if (object == NULL) {
            break;
        }
        // RULE-EXCEPTION: uninitialised read, data.field18 (sp+0xC0) is never stored; the copy at
        // 0x1517820C passes it to the child, whose swarm_update_member reads it as state at 0x15178390
        bcopy(&data, &object->data, sizeof(data));
        object->unk_48 = -1;
    }
}
void swarm_update_member(Game1A5440Actor *member) {
    f32 dz;
    s32 count;
    s32 step;
    s32 sine;
    s32 frame;
    s32 angle;
    s32 goal;
    s32 rate;
    s32 distance;
    s32 index;
    f32 x;
    f32 y;
    f32 z;
    s32 speed;
    Game1A5440Vec delta;
    s32 side;
    Camera *view;
    f32 cosine2;
    f32 sine2;
    f32 scale;
    u8 heading;
    f32 dx;
    Game1A5440Target *target;
    s32 boost;

    target = member->data.target;
    angle = member->data.field2A;
    x = target->x;
    y = target->y;
    z = target->z;
    if (target->field32 > 800) {
        boost = 1;
    } else {
        boost = 0;
    }
    y += target->field30;
    {
        f32 dist;

        dx = x - target->x;
        dz = z - target->z;
        dist = sqrtf(dx * dx + dz * dz);
        if (dist > 100.0f) {
            // RULE-EXCEPTION: reuse, dist holds the clamp ratio; the reference frame is 0x90
            // and a separate ratio local makes it 0x98 (score 454)
            dist = 100.0f / dist;
            x = dx * dist + target->x;
            z = dz * dist + target->z;
        }
    }
    delta.x = x - member->data.field20;
    delta.z = z - member->data.field24;
    count = member->data.field18 & 0xF;
    if (count == 0) {
        goal = vector_get_yaw_byte(&delta);
        goal += (random_u32() & 0x1F) - 15;
        if (!boost) {
            count = 10;
        } else {
            count = 2;
        }
    } else {
        count--;
        goal = (member->data.field18 >> 4) & 0xFF;
    }
    member->data.field18 = ((goal & 0xFF) << 4) | count;
    rate = member->data.field3B;
    if (boost) {
        rate *= 2;
    }
    if (angle < goal) {
        step = rate;
    } else {
        step = -rate;
    }
    distance = (goal - angle < 0) ? -(goal - angle) : goal - angle;
    if (distance >= 0x80) {
        step = -step;
    }
    angle += step;
    if (angle < 0) {
        angle += 0x100;
    } else if (angle >= 0x100) {
        angle -= 0x100;
    }
    scale = target->field32;
    sine = math_sin_byte(angle) * scale;
    sine2 = math_cos_byte(angle);
    member->data.field26 = sine;
    member->data.field28 = -sine2 * scale;
    member->data.field2A = angle;
    speed = (random_u32() & 0x7F) + 100;
    if ((random_u32() & 0x3F) + (y + 50.0f) < member->data.field22) {
        member->data.field32 = -speed;
    } else {
        member->data.field32 = speed;
    }
    if (member->data.field30 > 0x400) {
        member->data.field30 = 0x400;
    } else if (member->data.field30 < -0x400) {
        member->data.field30 = -0x400;
    }
    view = gCameras;
    heading = view->viewYaw * 0.7111111f;
    cosine2 = math_sin_byte(heading);
    // RULE-EXCEPTION: reuse, sine2 now holds the heading sine; the reference frame is 0x90 and a
    // separate local makes it 0x98 (score 323); reusing scale, dx or dz instead also scores 0
    sine2 = math_cos_byte(heading);
    frame = member->data.field26 * sine2 - member->data.field28 * cosine2;
    if (frame >= 0) {
        member->data.field44 = 0;
    } else {
        member->data.field44 = 4;
        frame = -frame;
    }
    if (frame > 0x200) {
        index = 6;
    } else if (frame > 0x100) {
        index = 7;
    } else {
        side = member->data.field26 * cosine2 + member->data.field28 * sine2;
        if (side >= 0) {
            index = 8;
        } else {
            index = 9;
        }
    }
    member->data.resource = gEffectTextureSources[index];
    member->data.field1C ^= 0x100;
}
