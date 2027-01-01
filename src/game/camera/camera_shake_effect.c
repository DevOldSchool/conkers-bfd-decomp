#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/camera/camera_shake_effect.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

void *memcpy(void *, const void *, u32);

typedef struct ShakeEffectParams {
    u8 flags;                // bits 0, 1 and 2 enable the timer, stop and scale callback
    s8 updateCallback;       // row of gCameraShakeEffectUpdateCallbacks, -1 for none
    s8 scaleCallback;        // row of gCameraShakeEffectScaleCallbacks, -1 for none
    u8 unk_3;
    s16 duration;
    u8 view, unk_7;          // camera index
    Vec3f vectors[4];        // reach and speed of the swings, for the two vectors of gViewShakeOffsets
} ShakeEffectParams;

typedef struct {
    Vec3f firstVelocity[4], secondVelocity[4], points[4];
    f32 firstDuration, holdDuration, secondDuration, elapsed;
} ShakeEnvelope;

typedef struct { u8 v[3]; } ShakeHalfCycles;

typedef struct CameraShakeEffect {
    u8 unk_0[0x10];
    ShakeEffectParams header;
    Vec3f phases[2];
    ShakeHalfCycles rising[2];  // 1 while the phase is below pi
    u8 unk_66[2];
    ShakeEnvelope payload;
    Vec3f origin;
    f32 innerRadius;
    f32 falloffRange;
    f32 slope;
} CameraShakeEffect;

void *camera_shake_effect_allocate(ShakeEffectParams *params, s32 extraSize, u8 eventKey, s32 group) {
    CameraShakeEffect *shake;
    Camera *camera;
    Actor *actor;
    ActorExtension *extension;

    camera = &gCameras[params->view];
    actor = camera->actor;
    if (actor != NULL) {
        extension = actor->extension;
        if ((extension != NULL) && (extension->aimState != 0)) {
            return 0;
        }
    }
    shake = effect_create(0x39, group, extraSize + 0x68, 1, eventKey, 1);
    if (shake == 0) {
        return 0;
    }
    memcpy(&shake->header, params, 0x38);
    shake->rising[0].v[0] = 1;
    shake->rising[0].v[1] = 1;
    shake->rising[0].v[2] = 1;
    shake->rising[1].v[0] = 1;
    shake->rising[1].v[1] = 1;
    shake->rising[1].v[2] = 1;
    shake->phases[0].x = 0.0f;
    shake->phases[0].y = 0.0f;
    shake->phases[0].z = 0.0f;
    shake->phases[1].x = 0.0f;
    shake->phases[1].y = 0.0f;
    shake->phases[1].z = 0.0f;
    return shake;
}
void camera_shake_effect_request_stop(u8 *shake) {
    shake[0x10] |= 2;
}
f32 sinf(f32);
f32 math_wrap_two_pi(f32);
void camera_shake_effect_request_stop(u8 *);
void camera_shake_effect_update(CameraShakeEffect *shake) {
    s32 pad;
    u8 done;
    u8 requestStop;
    f32 scale;
    ShakeHalfCycles previousTranslation;
    ShakeHalfCycles previousRotation;

    done = 0;
    requestStop = 0;
    if (shake->header.flags & 1) {
        shake->header.duration -= gFrameTicks;
        if (shake->header.duration < 0) {
            requestStop = 1;
        }
    }
    if (!requestStop && shake->header.updateCallback != -1 &&
         !gCameraShakeEffectUpdateCallbacks[shake->header.updateCallback]((u8 *)shake)) {
        requestStop = 1;
    }
    if (requestStop != 0) {
        camera_shake_effect_request_stop((u8 *)shake);
    }
    previousTranslation = shake->rising[0];
    previousRotation = shake->rising[1];
    scale = 1.0f;
    if (shake->header.flags & 4) {
        if (shake->header.scaleCallback != -1) {
            scale = gCameraShakeEffectScaleCallbacks[shake->header.scaleCallback]((u8 *)shake);
        }
    }
    if (shake->header.vectors[2].x != 0.0f) {
        shake->phases[0].x = math_wrap_two_pi(shake->header.vectors[2].x * gFrameTimeStep + shake->phases[0].x);
        shake->rising[0].v[0] = shake->phases[0].x < 3.1415927f;
        if ((shake->header.flags & 2) && (previousTranslation.v[0] != shake->rising[0].v[0])) {
            shake->header.vectors[2].x = 0.0f;
            shake->phases[0].x = 0.0f;
        }
        gViewShakeOffsets[shake->header.view][0].x += sinf(shake->phases[0].x) * shake->header.vectors[0].x * scale;
    }
    if (shake->header.vectors[2].y != 0.0f) {
        shake->phases[0].y = math_wrap_two_pi(shake->header.vectors[2].y * gFrameTimeStep + shake->phases[0].y);
        shake->rising[0].v[1] = shake->phases[0].y < 3.1415927f;
        if ((shake->header.flags & 2) && (previousTranslation.v[1] != shake->rising[0].v[1])) {
            shake->header.vectors[2].y = 0.0f;
            shake->phases[0].y = 0.0f;
        }
        gViewShakeOffsets[shake->header.view][0].y += sinf(shake->phases[0].y) * shake->header.vectors[0].y * scale;
    }
    if (shake->header.vectors[2].z != 0.0f) {
        shake->phases[0].z = math_wrap_two_pi(shake->header.vectors[2].z * gFrameTimeStep + shake->phases[0].z);
        shake->rising[0].v[2] = shake->phases[0].z < 3.1415927f;
        if ((shake->header.flags & 2) && (previousTranslation.v[2] != shake->rising[0].v[2])) {
            shake->header.vectors[2].z = 0.0f;
            shake->phases[0].z = 0.0f;
        }
        gViewShakeOffsets[shake->header.view][0].z += sinf(shake->phases[0].z) * shake->header.vectors[0].z * scale;
    }
    if (shake->header.vectors[3].x != 0.0f) {
        shake->phases[1].x = math_wrap_two_pi(shake->header.vectors[3].x * gFrameTimeStep + shake->phases[1].x);
        shake->rising[1].v[0] = shake->phases[1].x < 3.1415927f;
        if ((shake->header.flags & 2) && (previousRotation.v[0] != shake->rising[1].v[0])) {
            shake->header.vectors[3].x = 0.0f;
            shake->phases[1].x = 0.0f;
        }
        gViewShakeOffsets[shake->header.view][1].x += sinf(shake->phases[1].x) * shake->header.vectors[1].x * scale;
    }
    if (shake->header.vectors[3].y != 0.0f) {
        shake->phases[1].y = math_wrap_two_pi(shake->header.vectors[3].y * gFrameTimeStep + shake->phases[1].y);
        shake->rising[1].v[1] = shake->phases[1].y < 3.1415927f;
        if ((shake->header.flags & 2) && (previousRotation.v[1] != shake->rising[1].v[1])) {
            shake->header.vectors[3].y = 0.0f;
            shake->phases[1].y = 0.0f;
        }
        gViewShakeOffsets[shake->header.view][1].y += sinf(shake->phases[1].y) * shake->header.vectors[1].y * scale;
    }
    if (shake->header.vectors[3].z != 0.0f) {
        shake->phases[1].z = math_wrap_two_pi(shake->header.vectors[3].z * gFrameTimeStep + shake->phases[1].z);
        shake->rising[1].v[2] = shake->phases[1].z < 3.1415927f;
        if ((shake->header.flags & 2) && (previousRotation.v[2] != shake->rising[1].v[2])) {
            shake->header.vectors[3].z = 0.0f;
            shake->phases[1].z = 0.0f;
        }
        gViewShakeOffsets[shake->header.view][1].z += sinf(shake->phases[1].z) * shake->header.vectors[1].z * scale;
    }
    if (shake->header.vectors[2].x == 0.0f && shake->header.vectors[2].y == 0.0f &&
         shake->header.vectors[2].z == 0.0f &&
        shake->header.vectors[3].x == 0.0f && shake->header.vectors[3].y == 0.0f &&
            shake->header.vectors[3].z == 0.0f) {
        done = 1;
    }
    if (done != 0) {
        effect_destroy(shake);
    }
}
void bzero(void *arg0, s32 arg1);

void camera_shake_effect_clear_offsets(void) {
    bzero(gViewShakeOffsets, sizeof(gViewShakeOffsets));
}

typedef struct ShakeEnvelopeParams {
    Vec3f points[4];
    f32 firstDuration, holdDuration, secondDuration;
} ShakeEnvelopeParams;

void *camera_shake_effect_create_from(struct ShakeEnvelopeParams *, u8, s8, s32, s32, s32);

void *camera_shake_effect_create(u8 preset, u8 view, void *falloff, u8 eventKey, s32 group) {
    switch (preset) {
    case 7: {
        ShakeEnvelopeParams motion;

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
        return camera_shake_effect_create_from(&motion, view, -1, 0, eventKey, group);
    }
    case 0: {
        ShakeEnvelopeParams motion;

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
        return camera_shake_effect_create_from(&motion, view, -1, 0, eventKey, group);
    }
    case 1: {
        ShakeEnvelopeParams motion;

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
        return camera_shake_effect_create_from(&motion, view, -1, 0, eventKey, group);
    }
    case 2: {
        ShakeEnvelopeParams motion;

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
        return camera_shake_effect_create_from(&motion, view, -1, 0, eventKey, group);
    }
    case 3: {
        ShakeEnvelopeParams motion;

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
        return camera_shake_effect_create_from(&motion, view, -1, 0, eventKey, group);
    }
    case 4: {
        ShakeEnvelopeParams motion;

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
        return camera_shake_effect_create_from(&motion, view, 0, 0, eventKey, group);
    }
    case 5: {
        ShakeEnvelopeParams motion;
        CameraShakeEffect *result;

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
        result = camera_shake_effect_create_from(&motion, view, 1, 0x18, eventKey, group);

        if (result != NULL) {
            memcpy(&result->origin, falloff, 0x18);
        }
        return result;
    }
    case 6: {
        ShakeEnvelopeParams motion;
        CameraShakeEffect *result;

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
        result = camera_shake_effect_create_from(&motion, view, 1, 0x18, eventKey, group);

        if (result != NULL) {
            memcpy(&result->origin, falloff, 0x18);
        }
        return result;
    }
    }
    // RULE-EXCEPTION: falling off the end, preset >= 8 branches from 0x15164F40 (beqz $at) straight to the epilogue with $v0 unset; default: return NULL adds move $v0,$zero and scores 410
}

void *camera_shake_effect_allocate(ShakeEffectParams *, s32, u8, s32);

void *camera_shake_effect_create_from(ShakeEnvelopeParams *motion, u8 view, s8 scaleCallback, s32 extraSize,
                                      s32 eventKey, s32 group) {
    ShakeEffectParams header;
    ShakeEnvelope payload;
    f32 firstInverse;
    f32 secondInverse;
    void *result;

    if (!motion->firstDuration || !motion->secondDuration) {
        return 0;
    }
    firstInverse = 1.0f / motion->firstDuration;
    secondInverse = 1.0f / motion->secondDuration;
    header.flags = 4;
    header.updateCallback = 0;
    header.duration = 300;
    header.view = view;
    header.scaleCallback = scaleCallback;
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
    payload.firstVelocity[0].x = motion->points[0].x * firstInverse;
    payload.firstVelocity[0].y = motion->points[0].y * firstInverse;
    payload.firstVelocity[0].z = motion->points[0].z * firstInverse;
    payload.firstVelocity[1].x = motion->points[1].x * firstInverse;
    payload.firstVelocity[1].y = motion->points[1].y * firstInverse;
    payload.firstVelocity[1].z = motion->points[1].z * firstInverse;
    payload.firstVelocity[2].x = motion->points[2].x * firstInverse;
    payload.firstVelocity[2].y = motion->points[2].y * firstInverse;
    payload.firstVelocity[2].z = motion->points[2].z * firstInverse;
    payload.firstVelocity[3].x = motion->points[3].x * firstInverse;
    payload.firstVelocity[3].y = motion->points[3].y * firstInverse;
    payload.firstVelocity[3].z = motion->points[3].z * firstInverse;
    payload.secondVelocity[1].x = motion->points[0].x * secondInverse;
    payload.secondVelocity[1].y = motion->points[0].y * secondInverse;
    payload.secondVelocity[1].z = motion->points[0].z * secondInverse;
    payload.secondVelocity[0].x = motion->points[1].x * secondInverse;
    payload.secondVelocity[0].y = motion->points[1].y * secondInverse;
    payload.secondVelocity[0].z = motion->points[1].z * secondInverse;
    payload.secondVelocity[3].x = motion->points[2].x * secondInverse;
    payload.secondVelocity[3].y = motion->points[2].y * secondInverse;
    payload.secondVelocity[3].z = motion->points[2].z * secondInverse;
    payload.secondVelocity[2].x = motion->points[3].x * secondInverse;
    payload.secondVelocity[2].y = motion->points[3].y * secondInverse;
    payload.secondVelocity[2].z = motion->points[3].z * secondInverse;
    payload.points[0] = motion->points[0];
    payload.points[1] = motion->points[1];
    payload.points[2] = motion->points[2];
    payload.points[3] = motion->points[3];
    payload.firstDuration = motion->firstDuration;
    payload.holdDuration = motion->holdDuration;
    payload.secondDuration = motion->secondDuration;
    payload.elapsed = 0.0f;
    result = camera_shake_effect_allocate(&header, extraSize + 0xA0, (u8)eventKey, group);
    if (result != 0) {
        memcpy(&((CameraShakeEffect *)result)->payload, &payload, 0xA0);
    }
    return result;
}

s32 camera_shake_effect_update_envelope(CameraShakeEffect *shake) {
    s32 result = 1;
    ShakeEnvelope *envelope = &shake->payload;

    envelope->elapsed += gFrameTimeStep;
    if (envelope->elapsed < envelope->firstDuration) {
        shake->header.vectors[0].x = envelope->firstVelocity[0].x * envelope->elapsed;
        shake->header.vectors[0].y = envelope->firstVelocity[0].y * envelope->elapsed;
        shake->header.vectors[0].z = envelope->firstVelocity[0].z * envelope->elapsed;
        shake->header.vectors[1].x = envelope->firstVelocity[1].x * envelope->elapsed;
        shake->header.vectors[1].y = envelope->firstVelocity[1].y * envelope->elapsed;
        shake->header.vectors[1].z = envelope->firstVelocity[1].z * envelope->elapsed;
        shake->header.vectors[2].x = envelope->firstVelocity[2].x * envelope->elapsed;
        shake->header.vectors[2].y = envelope->firstVelocity[2].y * envelope->elapsed;
        shake->header.vectors[2].z = envelope->firstVelocity[2].z * envelope->elapsed;
        shake->header.vectors[3].x = envelope->firstVelocity[3].x * envelope->elapsed;
        shake->header.vectors[3].y = envelope->firstVelocity[3].y * envelope->elapsed;
        shake->header.vectors[3].z = envelope->firstVelocity[3].z * envelope->elapsed;
    } else if (envelope->elapsed < envelope->firstDuration + envelope->holdDuration) {
        shake->header.vectors[0] = envelope->points[0];
        shake->header.vectors[1] = envelope->points[1];
        shake->header.vectors[2] = envelope->points[2];
        shake->header.vectors[3] = envelope->points[3];
    } else if (envelope->elapsed < envelope->firstDuration + envelope->holdDuration + envelope->secondDuration) {
        f32 t = envelope->elapsed - (envelope->firstDuration + envelope->holdDuration);
        shake->header.vectors[0].x = envelope->points[0].x - envelope->secondVelocity[1].x * t;
        shake->header.vectors[0].y = envelope->points[0].y - envelope->secondVelocity[1].y * t;
        shake->header.vectors[0].z = envelope->points[0].z - envelope->secondVelocity[1].z * t;
        shake->header.vectors[1].x = envelope->points[1].x - envelope->secondVelocity[0].x * t;
        shake->header.vectors[1].y = envelope->points[1].y - envelope->secondVelocity[0].y * t;
        shake->header.vectors[1].z = envelope->points[1].z - envelope->secondVelocity[0].z * t;
        shake->header.vectors[2].x = envelope->points[2].x - envelope->secondVelocity[3].x * t;
        shake->header.vectors[2].y = envelope->points[2].y - envelope->secondVelocity[3].y * t;
        shake->header.vectors[2].z = envelope->points[2].z - envelope->secondVelocity[3].z * t;
        shake->header.vectors[3].x = envelope->points[3].x - envelope->secondVelocity[2].x * t;
        shake->header.vectors[3].y = envelope->points[3].y - envelope->secondVelocity[2].y * t;
        shake->header.vectors[3].z = envelope->points[3].z - envelope->secondVelocity[2].z * t;
    } else {
        result = 0;
    }
    return result;
}
f32 camera_shake_distance_scale(struct CameraShakeEffect *, Vec3f *, f32, f32, f32);

void camera_shake_scale_from_payload(CameraShakeEffect *shake) {
    camera_shake_distance_scale(shake, (Vec3f *)((u8 *)&shake->origin), shake->innerRadius, shake->falloffRange,
                                shake->slope);
}
Vec3f *camera_get_position(s32);                    /* extern */

f32 camera_shake_distance_scale(CameraShakeEffect *shake, Vec3f *origin, f32 innerRadius, f32 falloffRange,
                                f32 slope) {
    struct { f32 x; f32 y; f32 z; f32 length; } position;
    f32 scale;
    Vec3f *camera;

    camera = camera_get_position(shake->header.view);
    position.x = origin->x - camera->x;
    position.y = origin->y - camera->y;
    position.z = origin->z - camera->z;
    position.length = vector_length(&position);
    if (position.length < innerRadius) {
        scale = 1.0f;
    } else if ((innerRadius + falloffRange) < position.length) {
        scale = 0.0f;
    } else {
        scale = 1.0f - ((position.length - innerRadius) * slope);
    }
    return scale;
}

/*
 * This unit's complete .data section, 0x8008B390-0x8008B39C plus end-of-object padding to 0x8008B3A0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gCameraShakeEffectUpdateCallbacks[])(u8 *) = {
    (s32 (*)(u8 *))camera_shake_effect_update_envelope,
};
f32 (*gCameraShakeEffectScaleCallbacks[])(u8 *) = {
    (f32 (*)(u8 *))camera_shake_scale_from_zone,
    (f32 (*)(u8 *))camera_shake_scale_from_payload,
};
