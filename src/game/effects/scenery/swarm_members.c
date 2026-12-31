#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/scenery/swarm_members.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct {
    u8 unk_00[0x10];
    s32 sourceWord0;
    s32 sourceWord1;
    s32 x;
    s32 y;
    s32 z;
    u8 unk_24[0xA];
    s16 handle;
    s16 offsetY;
    s16 memberSpeed;
    u8 id;
    u8 memberCount;
    u8 mask;
    u8 active;
} SwarmTarget;


typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SwarmVector;

/* Spawn record copied to child + 0x10; the field names follow SwarmMember. */
typedef struct {
    /* 0x00 */ TextureSource *resource;
    /* 0x04 */ SwarmTarget *target;
    /* 0x08 */ s32 turnState;
    /* 0x0C */ s16 frame;
    /* 0x0E */ s16 frameStep;
    /* 0x10 */ s16 x;
    /* 0x12 */ s16 y;
    /* 0x14 */ s16 z;
    /* 0x16 */ s16 vx;
    /* 0x18 */ s16 vz;
    /* 0x1A */ s16 heading;
    /* 0x1C */ u8 positionFractions[3];
    /* 0x1F */ u8 callback;
    /* 0x20 */ s16 vy;
    /* 0x22 */ s16 gravity;
    /* 0x24 */ s16 scaleX;
    /* 0x26 */ s16 scaleY;
    /* 0x28 */ s16 lifetime;
    /* 0x2A */ u8 fade;
    /* 0x2B */ u8 turnRate;
    /* 0x2C */ u8 red;
    /* 0x2D */ u8 green;
    /* 0x2E */ u8 blue;
    /* 0x2F */ u8 alpha;
    /* 0x30 */ u8 environment[4];
    /* 0x34 */ s16 flags;
    /* 0x36 */ u8 unk_36[2];
} SwarmMemberData;

/* Spark child: the spawn record lives at + 0x10. */
typedef struct SwarmMember {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ SwarmMemberData data;
    /* 0x48 */ s8 endCallback;
} SwarmMember;

void bcopy(void *, void *, s32);

void swarm_create(u8 count, s32 targetPosition, u8 swarmId, s32 x, s32 y, s32 z, s32 arg6, s32 lifetime, s32 key,
                   s32 enableSound, s32 size) {
    SwarmMemberData data;
    SwarmTarget *emitter;
    SwarmMember *object;
    s32 i;
    // RULE-EXCEPTION: constant-only local, its four loads end the uopt block before the loop so swarmId
    // (0x15177FB0 andi $s3,$a2,0xff) and i (0x151780EC move $s3,$zero) share $s3; literal 0xFF scores 393
    // (frame 0xe8), an unused u8 local 114; a zero local for vx..heading also scores 0
    u8 alpha = 0xFF;
    s32 angle;
    f32 cosine;
    f32 sine;
    f32 radius;
    s32 sx;
    s32 sy;
    s32 sz;

    emitter = effect_create(0x3A, 0, 0x38, 0, key, 1);
    if (emitter == NULL) {
        return;
    }
    // RULE-EXCEPTION: reuse, size holds the size (0x15178014 lw $v1,0x118($sp) then li $v1,0x118/0x8C);
    // a separate s16 size local scores 215; a ternary assignment also scores 0 (interchangeable)
    if (size == 0) {
        size = 0x118;
    } else {
        size = 0x8C;
    }
    if (targetPosition != 0) {
        emitter->sourceWord0 = targetPosition;
        emitter->sourceWord1 = 0x80000000;
    } else {
        emitter->sourceWord0 = (x << 16) | (y & 0xFFFF);
        emitter->sourceWord1 = z << 16;
    }
    emitter->x = x;
    emitter->y = y;
    emitter->z = z;
    emitter->offsetY = 0;
    emitter->memberSpeed = 0x320;
    emitter->memberCount = count;
    emitter->id = swarmId;
    emitter->active = enableSound;
    emitter->handle = 0;
    data.resource = gEffectTextureSource6;
    data.target = emitter;
    data.vx = 0;
    data.vz = 0;
    data.heading = 0;
    data.callback = 6;
    data.vy = 0;
    data.gravity = 0;
    data.scaleX = size;
    data.scaleY = size;
    data.lifetime = lifetime;
    data.fade = 0;
    data.red = alpha;
    data.green = alpha;
    data.blue = alpha;
    data.alpha = alpha;
    data.flags = 0;
    for (i = 0; i < count; i++) {
        angle = random_u32() & 0xFF;
        cosine = math_sin_byte(angle);
        sine = math_cos_byte(angle);
        radius = (u16)random_u32() * 50.0f * (1.0f / 65536.0f);
        sx = x + radius * cosine;
        sz = z + radius * sine;
        sy = (u8)random_u32() + y - 78;
        data.turnRate = (random_u32() & 7) + 7;
        data.frame = 0;
        data.frameStep = 0;
        data.x = sx;
        data.y = sy;
        data.z = sz;
        object = effect_create(0x3B, 0, 0x4C, 0, key, 1);
        if (object == NULL) {
            break;
        }
        // RULE-EXCEPTION: uninitialised read, data.turnState (sp+0xC0) is never stored; the copy at
        // 0x1517820C passes it to the child, whose swarm_update_member reads it as state at 0x15178390
        bcopy(&data, &object->data, sizeof(data));
        object->endCallback = -1;
    }
}
void swarm_update_member(SwarmMember *member) {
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
    SwarmVector delta;
    s32 side;
    Camera *view;
    f32 cosine2;
    f32 sine2;
    f32 scale;
    u8 heading;
    f32 dx;
    SwarmTarget *target;
    s32 boost;

    target = member->data.target;
    angle = member->data.heading;
    x = target->x;
    y = target->y;
    z = target->z;
    if (target->memberSpeed > 800) {
        boost = 1;
    } else {
        boost = 0;
    }
    y += target->offsetY;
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
    delta.x = x - member->data.x;
    delta.z = z - member->data.z;
    count = member->data.turnState & 0xF;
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
        goal = (member->data.turnState >> 4) & 0xFF;
    }
    member->data.turnState = ((goal & 0xFF) << 4) | count;
    rate = member->data.turnRate;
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
    scale = target->memberSpeed;
    sine = math_sin_byte(angle) * scale;
    sine2 = math_cos_byte(angle);
    member->data.vx = sine;
    member->data.vz = -sine2 * scale;
    member->data.heading = angle;
    speed = (random_u32() & 0x7F) + 100;
    if ((random_u32() & 0x3F) + (y + 50.0f) < member->data.y) {
        member->data.gravity = -speed;
    } else {
        member->data.gravity = speed;
    }
    if (member->data.vy > 0x400) {
        member->data.vy = 0x400;
    } else if (member->data.vy < -0x400) {
        member->data.vy = -0x400;
    }
    view = gCameras;
    heading = view->viewYaw * 0.7111111f;
    cosine2 = math_sin_byte(heading);
    // RULE-EXCEPTION: reuse, sine2 now holds the heading sine; the reference frame is 0x90 and a
    // separate local makes it 0x98 (score 323); reusing scale, dx or dz instead also scores 0
    sine2 = math_cos_byte(heading);
    frame = member->data.vx * sine2 - member->data.vz * cosine2;
    if (frame >= 0) {
        member->data.flags = 0;
    } else {
        member->data.flags = 4;
        frame = -frame;
    }
    if (frame > 0x200) {
        index = 6;
    } else if (frame > 0x100) {
        index = 7;
    } else {
        side = member->data.vx * cosine2 + member->data.vz * sine2;
        if (side >= 0) {
            index = 8;
        } else {
            index = 9;
        }
    }
    member->data.resource = gEffectTextureSources[index];
    member->data.frame ^= 0x100;
}
