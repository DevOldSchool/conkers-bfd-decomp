#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_191C30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

void *memcpy(void *, const void *, u32);

typedef struct Game191C30Header {
    u8 kind;                // flags; bit 0: count the duration down, 1: stop after half a period, 2: use the scale callback
    s8 flags;               // row of D_8008B390, -1 for none
    s8 mode;                // row of D_8008B394, -1 for none
    u8 pad03;
    s16 duration;
    u8 owner, pad07;        // owner: the view
    Vec3f vectors[4];       // reach and speed of the swings, for the two vectors of D_800DCDE0
} Game191C30Header;

typedef struct {
    Vec3f firstVelocity[4], secondVelocity[4], points[4];
    f32 firstDuration, holdDuration, secondDuration, elapsed;
} Game191C30Payload;

typedef struct { u8 v[3]; } Bytes3_1516489C;

typedef struct Game191C30Object {
    u8 pad00[0x10];
    Game191C30Header header;
    Vec3f phases[2];
    Bytes3_1516489C rising[2];  // 1 while the phase is below pi
    u8 pad66[2];
    Game191C30Payload payload;
    Vec3f unk_108;
    f32 unk_114;
    f32 unk_118;
    f32 unk_11C;
} Game191C30Object;

void *func_15164780(Game191C30Header *arg0, s32 arg1, u8 arg2, s32 group) {
    Game191C30Object *sp24;
    Camera *camera;
    Actor *actor;
    ActorExtension *extension;

    camera = &gCameras[arg0->owner];
    actor = camera->actor;
    if (actor != NULL) {
        extension = actor->extension;
        if ((extension != NULL) && (extension->aimState != 0)) {
            return 0;
        }
    }
    sp24 = effect_create(0x39, group, arg1 + 0x68, 1, arg2, 1);
    if (sp24 == 0) {
        return 0;
    }
    memcpy(&sp24->header, arg0, 0x38);
    sp24->rising[0].v[0] = 1;
    sp24->rising[0].v[1] = 1;
    sp24->rising[0].v[2] = 1;
    sp24->rising[1].v[0] = 1;
    sp24->rising[1].v[1] = 1;
    sp24->rising[1].v[2] = 1;
    sp24->phases[0].x = 0.0f;
    sp24->phases[0].y = 0.0f;
    sp24->phases[0].z = 0.0f;
    sp24->phases[1].x = 0.0f;
    sp24->phases[1].y = 0.0f;
    sp24->phases[1].z = 0.0f;
    return sp24;
}
void func_15164888(u8 *arg0) {
    arg0[0x10] |= 2;
}
f32 sinf(f32);
f32 math_wrap_two_pi(f32);
void func_15164888(u8 *);
void func_1516489C(Game191C30Object *arg0) {
    s32 pad;
    u8 done;
    u8 kill;
    f32 scale;
    Bytes3_1516489C prevA;
    Bytes3_1516489C prevB;

    done = 0;
    kill = 0;
    if (arg0->header.kind & 1) {
        arg0->header.duration -= gFrameTicks;
        if (arg0->header.duration < 0) {
            kill = 1;
        }
    }
    if (!kill && arg0->header.flags != -1 && !D_8008B390[arg0->header.flags]((u8 *)arg0)) {
        kill = 1;
    }
    if (kill != 0) {
        func_15164888((u8 *)arg0);
    }
    prevA = arg0->rising[0];
    prevB = arg0->rising[1];
    scale = 1.0f;
    if (arg0->header.kind & 4) {
        if (arg0->header.mode != -1) {
            scale = D_8008B394[arg0->header.mode]((u8 *)arg0);
        }
    }
    if (arg0->header.vectors[2].x != 0.0f) {
        arg0->phases[0].x = math_wrap_two_pi(arg0->header.vectors[2].x * gFrameTimeStep + arg0->phases[0].x);
        arg0->rising[0].v[0] = arg0->phases[0].x < 3.1415927f;
        if ((arg0->header.kind & 2) && (prevA.v[0] != arg0->rising[0].v[0])) {
            arg0->header.vectors[2].x = 0.0f;
            arg0->phases[0].x = 0.0f;
        }
        D_800DCDE0[arg0->header.owner][0].x += sinf(arg0->phases[0].x) * arg0->header.vectors[0].x * scale;
    }
    if (arg0->header.vectors[2].y != 0.0f) {
        arg0->phases[0].y = math_wrap_two_pi(arg0->header.vectors[2].y * gFrameTimeStep + arg0->phases[0].y);
        arg0->rising[0].v[1] = arg0->phases[0].y < 3.1415927f;
        if ((arg0->header.kind & 2) && (prevA.v[1] != arg0->rising[0].v[1])) {
            arg0->header.vectors[2].y = 0.0f;
            arg0->phases[0].y = 0.0f;
        }
        D_800DCDE0[arg0->header.owner][0].y += sinf(arg0->phases[0].y) * arg0->header.vectors[0].y * scale;
    }
    if (arg0->header.vectors[2].z != 0.0f) {
        arg0->phases[0].z = math_wrap_two_pi(arg0->header.vectors[2].z * gFrameTimeStep + arg0->phases[0].z);
        arg0->rising[0].v[2] = arg0->phases[0].z < 3.1415927f;
        if ((arg0->header.kind & 2) && (prevA.v[2] != arg0->rising[0].v[2])) {
            arg0->header.vectors[2].z = 0.0f;
            arg0->phases[0].z = 0.0f;
        }
        D_800DCDE0[arg0->header.owner][0].z += sinf(arg0->phases[0].z) * arg0->header.vectors[0].z * scale;
    }
    if (arg0->header.vectors[3].x != 0.0f) {
        arg0->phases[1].x = math_wrap_two_pi(arg0->header.vectors[3].x * gFrameTimeStep + arg0->phases[1].x);
        arg0->rising[1].v[0] = arg0->phases[1].x < 3.1415927f;
        if ((arg0->header.kind & 2) && (prevB.v[0] != arg0->rising[1].v[0])) {
            arg0->header.vectors[3].x = 0.0f;
            arg0->phases[1].x = 0.0f;
        }
        D_800DCDE0[arg0->header.owner][1].x += sinf(arg0->phases[1].x) * arg0->header.vectors[1].x * scale;
    }
    if (arg0->header.vectors[3].y != 0.0f) {
        arg0->phases[1].y = math_wrap_two_pi(arg0->header.vectors[3].y * gFrameTimeStep + arg0->phases[1].y);
        arg0->rising[1].v[1] = arg0->phases[1].y < 3.1415927f;
        if ((arg0->header.kind & 2) && (prevB.v[1] != arg0->rising[1].v[1])) {
            arg0->header.vectors[3].y = 0.0f;
            arg0->phases[1].y = 0.0f;
        }
        D_800DCDE0[arg0->header.owner][1].y += sinf(arg0->phases[1].y) * arg0->header.vectors[1].y * scale;
    }
    if (arg0->header.vectors[3].z != 0.0f) {
        arg0->phases[1].z = math_wrap_two_pi(arg0->header.vectors[3].z * gFrameTimeStep + arg0->phases[1].z);
        arg0->rising[1].v[2] = arg0->phases[1].z < 3.1415927f;
        if ((arg0->header.kind & 2) && (prevB.v[2] != arg0->rising[1].v[2])) {
            arg0->header.vectors[3].z = 0.0f;
            arg0->phases[1].z = 0.0f;
        }
        D_800DCDE0[arg0->header.owner][1].z += sinf(arg0->phases[1].z) * arg0->header.vectors[1].z * scale;
    }
    if (arg0->header.vectors[2].x == 0.0f && arg0->header.vectors[2].y == 0.0f && arg0->header.vectors[2].z == 0.0f &&
        arg0->header.vectors[3].x == 0.0f && arg0->header.vectors[3].y == 0.0f && arg0->header.vectors[3].z == 0.0f) {
        done = 1;
    }
    if (done != 0) {
        effect_destroy(arg0);
    }
}
void bzero(void *arg0, s32 arg1);

void func_15164EE4(void) {
    bzero(D_800DCDE0, sizeof(D_800DCDE0));
}

typedef struct Game191C30Motion {
    Vec3f points[4];
    f32 firstDuration, holdDuration, secondDuration;
} Game191C30Motion;

void *camera_shake_effect_create_from(struct Game191C30Motion *, u8, s8, s32, s32, s32);

void *camera_shake_effect_create(u8 arg0, u8 arg1, void *arg2, u8 arg3, s32 group) {
    switch (arg0) {
    case 7: {
        Game191C30Motion motion;

        motion.points[0].x = 8.0f;
        motion.points[0].y = 12.0f;
        motion.points[0].z = 9.0f;
        motion.points[1].x = 0.5f;
        motion.points[1].y = 0.19999999f;
        motion.points[1].z = 0.29999998f;
        motion.points[2].x = 1.156f;
        motion.points[2].y = 0.96400005f;
        motion.points[2].z = 0.45800003f;
        motion.points[3].x = 2.2786f;
        motion.points[3].y = 1.9194f;
        motion.points[3].z = 1.525f;
        motion.firstDuration = 4.0f;
        motion.holdDuration = 10.0f;
        motion.secondDuration = 16.0f;
        return camera_shake_effect_create_from(&motion, arg1, -1, 0, arg3, group);
    }
    case 0: {
        Game191C30Motion motion;

        motion.points[0].x = 10.0f;
        motion.points[0].y = 4.0f;
        motion.points[0].z = 7.0f;
        motion.points[1].x = 0.78059995f;
        motion.points[1].y = 0.28689998f;
        motion.points[1].z = 0.88879997f;
        motion.points[2].x = 0.666f;
        motion.points[2].y = 1.194f;
        motion.points[2].z = 1.01f;
        motion.points[3].x = 0.4353f;
        motion.points[3].y = 0.58669996f;
        motion.points[3].z = 0.7097f;
        motion.firstDuration = 6.0f;
        motion.holdDuration = 17.0f;
        motion.secondDuration = 48.0f;
        return camera_shake_effect_create_from(&motion, arg1, -1, 0, arg3, group);
    }
    case 1: {
        Game191C30Motion motion;

        motion.points[0].x = 20.0f;
        motion.points[0].y = 19.0f;
        motion.points[0].z = 53.0f;
        motion.points[1].x = 0.0f;
        motion.points[1].y = 0.0f;
        motion.points[1].z = 1.4778f;
        motion.points[2].x = 0.60200006f;
        motion.points[2].y = 1.021f;
        motion.points[2].z = 1.1910001f;
        motion.points[3].x = 0.0f;
        motion.points[3].y = 0.0f;
        motion.points[3].z = 2.905f;
        motion.firstDuration = 3.0f;
        motion.holdDuration = 5.0f;
        motion.secondDuration = 30.0f;
        return camera_shake_effect_create_from(&motion, arg1, -1, 0, arg3, group);
    }
    case 2: {
        Game191C30Motion motion;

        motion.points[0].x = 10.0f;
        motion.points[0].y = 7.0f;
        motion.points[0].z = 6.0f;
        motion.points[1].x = 1.0029f;
        motion.points[1].y = 0.49769998f;
        motion.points[1].z = 1.4305999f;
        motion.points[2].x = 0.65400004f;
        motion.points[2].y = 1.062f;
        motion.points[2].z = 0.321f;
        motion.points[3].x = 0.5169f;
        motion.points[3].y = 0.77279997f;
        motion.points[3].z = 0.17559999f;
        motion.firstDuration = 2.0f;
        motion.holdDuration = 27.0f;
        motion.secondDuration = 15.0f;
        return camera_shake_effect_create_from(&motion, arg1, -1, 0, arg3, group);
    }
    case 3: {
        Game191C30Motion motion;

        motion.points[0].x = 7.0f;
        motion.points[0].y = 11.0f;
        motion.points[0].z = 5.0f;
        motion.points[1].x = 0.4321f;
        motion.points[1].y = 0.6329f;
        motion.points[1].z = 0.8082f;
        motion.points[2].x = 0.27600002f;
        motion.points[2].y = 0.53900003f;
        motion.points[2].z = 0.439f;
        motion.points[3].x = 1.6726999f;
        motion.points[3].y = 0.49469998f;
        motion.points[3].z = 0.98939997f;
        motion.firstDuration = 5.0f;
        motion.holdDuration = 15.0f;
        motion.secondDuration = 12.0f;
        return camera_shake_effect_create_from(&motion, arg1, -1, 0, arg3, group);
    }
    case 4: {
        Game191C30Motion motion;

        motion.points[0].x = 8.0f;
        motion.points[0].y = 17.0f;
        motion.points[0].z = 4.0f;
        motion.points[1].x = 0.7614f;
        motion.points[1].y = 1.5706999f;
        motion.points[1].z = 1.2667999f;
        motion.points[2].x = 0.587f;
        motion.points[2].y = 0.906f;
        motion.points[2].z = 0.40300003f;
        motion.points[3].x = 1.1592f;
        motion.points[3].y = 0.69729996f;
        motion.points[3].z = 1.3464f;
        motion.firstDuration = 5.0f;
        motion.holdDuration = 3.0f;
        motion.secondDuration = 45.0f;
        return camera_shake_effect_create_from(&motion, arg1, 0, 0, arg3, group);
    }
    case 5: {
        Game191C30Motion motion;
        Game191C30Object *result;

        motion.points[0].x = 15.0f;
        motion.points[0].y = 10.0f;
        motion.points[0].z = 19.0f;
        motion.points[1].x = 0.5397f;
        motion.points[1].y = 0.7679f;
        motion.points[1].z = 0.9881f;
        motion.points[2].x = 1.0450001f;
        motion.points[2].y = 0.63600004f;
        motion.points[2].z = 1.404f;
        motion.points[3].x = 0.4526f;
        motion.points[3].y = 0.48499998f;
        motion.points[3].z = 0.6843f;
        motion.firstDuration = 5.0f;
        motion.holdDuration = 5.0f;
        motion.secondDuration = 25.0f;
        result = camera_shake_effect_create_from(&motion, arg1, 1, 0x18, arg3, group);

        if (result != NULL) {
            memcpy(&result->unk_108, arg2, 0x18);
        }
        return result;
    }
    case 6: {
        Game191C30Motion motion;
        Game191C30Object *result;

        motion.points[0].x = 15.0f;
        motion.points[0].y = 10.0f;
        motion.points[0].z = 19.0f;
        motion.points[1].x = 0.5397f;
        motion.points[1].y = 0.7679f;
        motion.points[1].z = 0.9881f;
        motion.points[2].x = 1.0450001f;
        motion.points[2].y = 0.63600004f;
        motion.points[2].z = 1.404f;
        motion.points[3].x = 0.4526f;
        motion.points[3].y = 0.48499998f;
        motion.points[3].z = 0.6843f;
        motion.firstDuration = 5.0f;
        motion.holdDuration = 5.0f;
        motion.secondDuration = 25.0f;
        result = camera_shake_effect_create_from(&motion, arg1, 1, 0x18, arg3, group);

        if (result != NULL) {
            memcpy(&result->unk_108, arg2, 0x18);
        }
        return result;
    }
    }
    // RULE-EXCEPTION: falling off the end, arg0 >= 8 branches from 0x15164F40 (beqz $at) straight to the epilogue with $v0 unset; default: return NULL adds move $v0,$zero and scores 410
}

void *func_15164780(Game191C30Header *, s32, u8, s32);

void *camera_shake_effect_create_from(Game191C30Motion *arg0, u8 arg1, s8 arg2, s32 arg3, s32 arg4, s32 group) {
    Game191C30Header header;
    Game191C30Payload payload;
    f32 firstInverse;
    f32 secondInverse;
    void *result;

    if (!arg0->firstDuration || !arg0->secondDuration) {
        return 0;
    }
    firstInverse = 1.0f / arg0->firstDuration;
    secondInverse = 1.0f / arg0->secondDuration;
    header.kind = 4;
    header.flags = 0;
    header.duration = 300;
    header.owner = arg1;
    header.mode = arg2;
    header.vectors[0].x = 0.0f;
    header.vectors[0].y = 0.0f;
    header.vectors[0].z = 0.0f;
    header.vectors[1].x = 0.0f;
    header.vectors[1].y = 0.0f;
    header.vectors[1].z = 0.0f;
    header.vectors[2].x = 0.0f;
    header.vectors[2].y = 0.0f;
    header.vectors[2].z = 0.0f;
    header.vectors[3].x = 0.0f;
    header.vectors[3].y = 0.0f;
    header.vectors[3].z = 0.0f;
    payload.firstVelocity[0].x = arg0->points[0].x * firstInverse;
    payload.firstVelocity[0].y = arg0->points[0].y * firstInverse;
    payload.firstVelocity[0].z = arg0->points[0].z * firstInverse;
    payload.firstVelocity[1].x = arg0->points[1].x * firstInverse;
    payload.firstVelocity[1].y = arg0->points[1].y * firstInverse;
    payload.firstVelocity[1].z = arg0->points[1].z * firstInverse;
    payload.firstVelocity[2].x = arg0->points[2].x * firstInverse;
    payload.firstVelocity[2].y = arg0->points[2].y * firstInverse;
    payload.firstVelocity[2].z = arg0->points[2].z * firstInverse;
    payload.firstVelocity[3].x = arg0->points[3].x * firstInverse;
    payload.firstVelocity[3].y = arg0->points[3].y * firstInverse;
    payload.firstVelocity[3].z = arg0->points[3].z * firstInverse;
    payload.secondVelocity[1].x = arg0->points[0].x * secondInverse;
    payload.secondVelocity[1].y = arg0->points[0].y * secondInverse;
    payload.secondVelocity[1].z = arg0->points[0].z * secondInverse;
    payload.secondVelocity[0].x = arg0->points[1].x * secondInverse;
    payload.secondVelocity[0].y = arg0->points[1].y * secondInverse;
    payload.secondVelocity[0].z = arg0->points[1].z * secondInverse;
    payload.secondVelocity[3].x = arg0->points[2].x * secondInverse;
    payload.secondVelocity[3].y = arg0->points[2].y * secondInverse;
    payload.secondVelocity[3].z = arg0->points[2].z * secondInverse;
    payload.secondVelocity[2].x = arg0->points[3].x * secondInverse;
    payload.secondVelocity[2].y = arg0->points[3].y * secondInverse;
    payload.secondVelocity[2].z = arg0->points[3].z * secondInverse;
    payload.points[0] = arg0->points[0];
    payload.points[1] = arg0->points[1];
    payload.points[2] = arg0->points[2];
    payload.points[3] = arg0->points[3];
    payload.firstDuration = arg0->firstDuration;
    payload.holdDuration = arg0->holdDuration;
    payload.secondDuration = arg0->secondDuration;
    payload.elapsed = 0.0f;
    result = func_15164780(&header, arg3 + 0xA0, (u8)arg4, group);
    if (result != 0) {
        memcpy(&((Game191C30Object *)result)->payload, &payload, 0xA0);
    }
    return result;
}

s32 func_151658DC(Game191C30Object *arg0) {
    s32 result = 1;
    Game191C30Payload *p = &arg0->payload;

    p->elapsed += gFrameTimeStep;
    if (p->elapsed < p->firstDuration) {
        arg0->header.vectors[0].x = p->firstVelocity[0].x * p->elapsed;
        arg0->header.vectors[0].y = p->firstVelocity[0].y * p->elapsed;
        arg0->header.vectors[0].z = p->firstVelocity[0].z * p->elapsed;
        arg0->header.vectors[1].x = p->firstVelocity[1].x * p->elapsed;
        arg0->header.vectors[1].y = p->firstVelocity[1].y * p->elapsed;
        arg0->header.vectors[1].z = p->firstVelocity[1].z * p->elapsed;
        arg0->header.vectors[2].x = p->firstVelocity[2].x * p->elapsed;
        arg0->header.vectors[2].y = p->firstVelocity[2].y * p->elapsed;
        arg0->header.vectors[2].z = p->firstVelocity[2].z * p->elapsed;
        arg0->header.vectors[3].x = p->firstVelocity[3].x * p->elapsed;
        arg0->header.vectors[3].y = p->firstVelocity[3].y * p->elapsed;
        arg0->header.vectors[3].z = p->firstVelocity[3].z * p->elapsed;
    } else if (p->elapsed < p->firstDuration + p->holdDuration) {
        arg0->header.vectors[0] = p->points[0];
        arg0->header.vectors[1] = p->points[1];
        arg0->header.vectors[2] = p->points[2];
        arg0->header.vectors[3] = p->points[3];
    } else if (p->elapsed < p->firstDuration + p->holdDuration + p->secondDuration) {
        f32 t = p->elapsed - (p->firstDuration + p->holdDuration);
        arg0->header.vectors[0].x = p->points[0].x - p->secondVelocity[1].x * t;
        arg0->header.vectors[0].y = p->points[0].y - p->secondVelocity[1].y * t;
        arg0->header.vectors[0].z = p->points[0].z - p->secondVelocity[1].z * t;
        arg0->header.vectors[1].x = p->points[1].x - p->secondVelocity[0].x * t;
        arg0->header.vectors[1].y = p->points[1].y - p->secondVelocity[0].y * t;
        arg0->header.vectors[1].z = p->points[1].z - p->secondVelocity[0].z * t;
        arg0->header.vectors[2].x = p->points[2].x - p->secondVelocity[3].x * t;
        arg0->header.vectors[2].y = p->points[2].y - p->secondVelocity[3].y * t;
        arg0->header.vectors[2].z = p->points[2].z - p->secondVelocity[3].z * t;
        arg0->header.vectors[3].x = p->points[3].x - p->secondVelocity[2].x * t;
        arg0->header.vectors[3].y = p->points[3].y - p->secondVelocity[2].y * t;
        arg0->header.vectors[3].z = p->points[3].z - p->secondVelocity[2].z * t;
    } else {
        result = 0;
    }
    return result;
}
f32 func_15165BB0(struct Game191C30Object *, Vec3f *, f32, f32, f32);

void func_15165B80(Game191C30Object *arg0) {
    func_15165BB0(arg0, (Vec3f *)((u8 *)&arg0->unk_108), arg0->unk_114, arg0->unk_118, arg0->unk_11C);
}
Vec3f *camera_get_position(s32);                    /* extern */

f32 func_15165BB0(Game191C30Object *arg0, Vec3f *arg1, f32 arg2, f32 arg3, f32 arg4) {
    struct { f32 x; f32 y; f32 z; f32 length; } position;
    f32 var_fv1;
    Vec3f *temp_v0;

    temp_v0 = camera_get_position(arg0->header.owner);
    position.x = arg1->x - temp_v0->x;
    position.y = arg1->y - temp_v0->y;
    position.z = arg1->z - temp_v0->z;
    position.length = vector_length(&position);
    if (position.length < arg2) {
        var_fv1 = 1.0f;
    } else if ((arg2 + arg3) < position.length) {
        var_fv1 = 0.0f;
    } else {
        var_fv1 = 1.0f - ((position.length - arg2) * arg4);
    }
    return var_fv1;
}

/*
 * This unit's complete .data section, 0x8008B390-0x8008B39C plus end-of-object padding to 0x8008B3A0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*D_8008B390[])(u8 *) = {
    (s32 (*)(u8 *))func_151658DC,
};
f32 (*D_8008B394[])(u8 *) = {
    (f32 (*)(u8 *))func_150FCF1C,
    (f32 (*)(u8 *))func_15165B80,
};
