#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/joint_pieces_and_blood_spray.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

typedef struct JointTenPieceBurst {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, damping, gravityBase, gravityRange;
    s16 lifeBase, lifeRange;
    s32 modelId, animationSet, animationId;
    f32 animationSpeedBase, animationSpeedRange, scaleBase, scaleRange;
    Vec3f spinBase, spinRange;
    u8 firstColor[4];
    u8 secondColor[4];
    u8 flags, motionFlags;
    s16 fadeTime, fadeRate;
} JointTenPieceBurst;

void animated_model_effect_emit(void *, u8, s32);

void actor_create_joint_10_pieces(Actor *actor, u8 eventKey, s32 group) {
    JointTenPieceBurst packet;

    if (actor != NULL && actor->interaction_state != 0 && actor->jointMatrices != NULL) {
        matrix_get_position((void *)(s32)actor->jointMatrices, 0xA, &packet.position.x);
        packet.countBase = 8;
        packet.countRange = 7;
        packet.yawBase = 0;
        packet.yawRange = 0xFF;
        packet.pitchBase = -0x21;
        packet.pitchRange = 0x18;
        packet.lifeBase = 0x28;
        packet.lifeRange = 0x23;
        packet.modelId = 0xA0;
        packet.animationSet = 0x13;
        packet.animationId = 0;
        packet.animationSpeedBase = 0.0f;
        packet.scaleRange = 0.0f;
        packet.spinBase.z = -12.86f;
        packet.spinBase.x = -12.86f;
        // RULE-EXCEPTION: mixed zero spelling. At 0x151936E4 mtc1 $zero,$fv0 feeds animationSpeedBase and scaleRange.
        // At 0x151936E8 mtc1 $zero,$fa0 feeds Y spin at 0x151937D4/D8. Using 0.0f here scores 354, regrouping
        // the pairs scores 46 and swapping which pair uses integer zero also scores 0.
        packet.spinBase.y = 0;
        packet.spinRange.y = 0;
        packet.spinRange.z = 25.38f;
        packet.spinRange.x = 25.38f;
        packet.speedBase = 12.403001f;
        packet.speedRange = 5.039f;
        packet.damping = 0.908871f;
        packet.gravityBase = -0.707f;
        packet.gravityRange = 0.261f;
        packet.animationSpeedRange = 1.96f;
        packet.scaleBase = 0.307f;
        packet.flags = 0x21;
        packet.firstColor[0] = 0xFF;
        packet.firstColor[1] = 0xFF;
        packet.firstColor[2] = 0xFF;
        packet.firstColor[3] = 0xFF;
        packet.secondColor[0] = 0xFF;
        packet.secondColor[1] = 0xFF;
        packet.secondColor[2] = 0xFF;
        packet.secondColor[3] = 0xFF;
        packet.motionFlags = 0xF;
        packet.fadeTime = 0x19;
        packet.fadeRate = 0xA;
        animated_model_effect_emit(&packet, eventKey, group);
    }
}
typedef struct {
    u8 actorKey;
    u8 unk_1[3];
    void *actor;
    s8 joint;
    u8 unk_9[3];
    f32 offsets[6];
    s8 flags;
    u8 unk_25;
    s16 onTime;
    s16 offTime;
    s16 timer;
    u8 unk_2C[2];
    s8 cycleCallback;
    s8 shapeCallback;
    s8 scaleCallback;
    u8 unk_31[3];
    f32 rate;
    s8 callbackSet;
    s8 updateCallback;
} JointZeroSprayParams;

void *blood_spray_create(void *, s32);

void actor_create_joint_0_blood_spray(Actor *actor, s32 arg1, s32 arg2) {
    JointZeroSprayParams packet;

    if ((actor != 0) && (actor->interaction_state != 0)) {
        packet.actorKey = actor->unique_id;
        packet.offsets[0] = -28.0f;
        packet.actor = actor;
        packet.joint = 0;
        packet.flags = 2;
        packet.onTime = 0x1E;
        packet.offTime = 0x19;
        packet.timer = 0x2EE;
        packet.cycleCallback = 3;
        packet.shapeCallback = 3;
        packet.scaleCallback = -1;
        packet.callbackSet = 4;
        packet.updateCallback = -1;
        packet.offsets[1] = 6.0f;
        packet.offsets[2] = 1.0f;
        packet.offsets[3] = -58.0f;
        packet.offsets[4] = -3.0f;
        packet.offsets[5] = -31.0f;
        packet.rate = 0.31157f;
        blood_spray_create(&packet.actorKey, 0);
    }
}

s32 blood_spray_update_constant_power(BloodSprayEffect *spray) {
    spray->power = 0.402f;
    return 1;
}

typedef struct SprayPieceParams {
    u8 flags, updateCallback, updateCallback2;
    s8 preCallback, postCallback;
    u8 unk_5;
    s16 timer;
    s32 modelId, animationSet, state, geometrySet, geometryClear;
    s32 presetIndex, combineWord, modeBits1, modeBits2;
    u8 primColorMode, envColorMode;
    u8 unk_2E[2];
    u8 colors[8];
    u8 unk_38;
    u8 unk_39[3];
    Actor *actor;
    u8 actorKey, attachmentMode;
    u8 unk_42[2];
    Vec3f position;
    u8 unk_50[4];
    s16 fadeTime, fadeRate;
} SprayPieceParams;

typedef struct SprayPieceMotionPrefix {
    f32 rotationX, rotationY, rotationZ;
    f32 scale;
    Vec3f velocity;
    f32 spinX, spinY, spinZ, gravity, damping;
    u8 flags;
    u8 unk_31[3];
} SprayPieceMotionPrefix;

s32 animated_model_effect_create_with_motion(void *, void *, s32, f32, s32, s32, s32, u8, s32);
f32 random_fraction(void);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void blood_spray_emit_pieces_when_moving(Vec3f *start, Vec3f *end, s32 startVelocity, s32 endVelocity, f32 age,
                                         BloodSprayEffect *spray) {
    SprayPieceParams descriptor;
    SprayPieceMotionPrefix motion;
    Vec3f *reverseVelocity;
    Vec3f delta;
    f32 random;

    if (actor_get_reverse_velocity((struct ActorVelocityOwner *)spray->actor, (u8 **)&reverseVelocity) != 0) {
        if (spray->actor->in_water == 0) {
            delta.x = reverseVelocity->x;
            delta.y = reverseVelocity->y;
            delta.z = reverseVelocity->z;
            if (!(sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) < 8.1f)) {
                descriptor.unk_38 = 0;
                descriptor.flags = 0x27;
                descriptor.updateCallback = 0;
                descriptor.updateCallback2 = 1;
                descriptor.preCallback = -1;
                descriptor.postCallback = -1;
                descriptor.timer = random_u32() % 41U + 0x5A;
                descriptor.modelId = 0xA0;
                descriptor.animationSet = 0x13;
                descriptor.geometrySet = 0x220405;
                descriptor.geometryClear = 0x40200;
                descriptor.envColorMode = 8;
                descriptor.presetIndex = 1;
                descriptor.combineWord = 0x38;
                descriptor.state = 0;
                descriptor.primColorMode = 0;
                descriptor.modeBits1 = 0x80;
                descriptor.modeBits2 = 0x20;
                descriptor.colors[0] = 0xFF;
                descriptor.colors[1] = 0xFF;
                descriptor.colors[2] = 0xFF;
                descriptor.colors[3] = 0xFF;
                descriptor.colors[4] = 0xFF;
                descriptor.colors[5] = 0xFF;
                descriptor.colors[6] = 0xFF;
                descriptor.colors[7] = 0xFF;
                descriptor.actor = spray->actor;
                descriptor.actorKey = spray->actor->unique_id;
                descriptor.attachmentMode = 1;
                descriptor.position = *start;
                motion.velocity.x = (end->x - start->x) * spray->power;
                motion.velocity.y = (end->y - start->y) * spray->power;
                motion.velocity.z = (end->z - start->z) * spray->power;
                descriptor.position.x += motion.velocity.x * age;
                descriptor.position.y += motion.velocity.y * age;
                descriptor.position.z += motion.velocity.z * age;
                motion.rotationX = random_fraction() * 360.0f;
                motion.rotationY = random_fraction() * 360.0f;
                motion.rotationZ = random_fraction() * 360.0f;
                // The reference calls random_fraction and drops its result (0x15193B64), then multiplies 340.0f by the 0.001f word at run time (0x15193B7C). Written as a random value with a range of zero, in the form of the statements below; a local that holds the scale after a bare call gives the same code.
                motion.scale = (random_fraction() * 0.0f + 340.0f) * 0.001f;
                random = random_fraction() * 1000.0f;
                motion.spinX = (random + -500.0f) * 0.01f;
                motion.spinY = 0.0f;
                motion.spinZ = (random_fraction() * 1000.0f + -500.0f) * 0.01f;
                random = random_fraction() * 121.0f + -135.0f;
                descriptor.fadeTime = 0x19;
                descriptor.fadeRate = 0xA;
                motion.flags = 0xF;
                motion.gravity = random * 0.001f;
                motion.damping = 0.982883f;
                animated_model_effect_create_with_motion(&descriptor, &motion, 0, random_fraction() * 1814.0f * 0.001f,
                    0, 0, 0, spray->eventKey, spray->link.group);
            }
        }
    }
}
