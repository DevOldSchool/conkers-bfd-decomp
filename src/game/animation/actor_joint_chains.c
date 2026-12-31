#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/animation/actor_joint_chains.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_actor_classification_emitter.md
 */

/* Two sets of segment lengths, two damping sets, bend limits, three curves of
 * five values and the two id lists that animationId is compared with.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 gJointChainLengths[4] = { 52.26f, 55.3f, 50.0f, 26.0f };
const f32 gJointChainAltLengths[4] = { 40.32f, 66.96f, 53.7f, 59.4f };
const f32 gJointChainXZResponse[4] = { 0.3f, 0.2f, 0.1f, 0.05f };
const f32 gJointChainYResponse[4] = { 0.225f, 0.15f, 0.75f, 0.8f };
const f32 gJointChainBendThresholds[4] = { 45.0f, 45.0f, 45.0f, 45.0f };
const f32 gJointChainGroundLift[5] = { 0.4f, 5.6f, -0.6f, -0.64f, 1.0f };
const f32 gJointChainWalkLift[5] = { -0.4f, 0.0f, 0.0f, 0.0f, 0.0f };
const f32 gJointChainAltGroundLift[5] = { 0.16f, 0.66f, -0.62f, -0.42f, 0.98f };
const u16 gChainBlendAnimations[90] = {
    206, 233, 11, 48, 240, 241, 242, 88, 89, 19, 7, 40,
    36, 44, 45, 246, 97, 112, 162, 140, 163, 82, 174, 185,
    208, 212, 194, 260, 263, 303, 394, 296, 414, 445, 438, 437,
    436, 435, 446, 447, 448, 449, 450, 451, 452, 453, 454, 455,
    456, 457, 458, 441, 442, 443, 444, 459, 460, 520, 510, 511,
    529, 530, 536, 541, 543, 498, 489, 486, 513, 514, 485, 487,
    512, 517, 461, 462, 463, 464, 801, 802, 796, 797, 361, 765,
    767, 766, 764, 768, 245, 39,
};
const u16 gChainImmediateAnimations[3] = { 233, 72, 75 };

typedef struct ActorJointChain {
    f32 points[5][3];
    f32 runPhase;
    f32 swayPhase;
    f32 swayStep;
    f32 swayAmount;
    s16 swayDelay;
    u8 blendTicks;
} ActorJointChain;

typedef struct JointChainExtension {
    u8 unk_0[0x78];
    u8 currentAction;
    u8 unk_79[0xA3];
    ActorJointChain *chain;
} JointChainExtension;

typedef struct JointChainCamera {
    u8 unk_0[0x2C];
    s32 movementMode;
    u8 unk_30[0x2C8];
    f32 positionX;
    u8 unk_2FC[4];
    f32 positionZ;
    u8 unk_304[0x84];
    f32 pitch;
    u8 unk_38C[0x3C0];
    f32 offsetX;
    u8 unk_750[4];
    f32 offsetZ;
} JointChainCamera;

void *memory_alloc(s32, s32, s32, s32);
void bzero(void *, s32);

void actor_alloc_joint_chain(Actor *actor) {
    ((JointChainExtension *)actor->extension)->chain = memory_alloc(0x50, 1, 0, 0);
    bzero(((JointChainExtension *)actor->extension)->chain, 0x50);
    ((JointChainExtension *)actor->extension)->chain->swayStep = 30.0f;
    ((JointChainExtension *)actor->extension)->chain->swayDelay = (s16)(random_u32() % 30U);
}

typedef struct JointChainPose {
    s32 interactionState;
    u8 unk_4[0x80];
    u16 animationId;
    u8 unk_86[0x275];
    u8 poseFlags;
} JointChainPose;

void actor_check_chain_suppression(JointChainPose *actor) {
    s32 i;

    if (actor->interactionState == 1) {
        for (i = 0; i < 3; i++) {
            if (actor->animationId == gChainImmediateAnimations[i]) {
                actor->poseFlags |= 2;
                return;
            }
        }
        for (i = 0; i < 90; i++) {
            if (actor->animationId == gChainBlendAnimations[i]) {
                actor->poseFlags |= 1;
                return;
            }
        }
    }
}

s32 actor_chain_is_enabled(s32 actorIndex, ActorJointChain *chain) {
    s32 poseFlags;

    poseFlags = *(u8 *)((u8 *)&gFirstActorPoseFlags + (actorIndex * 0x32C));
    if (poseFlags & 2) {
        chain->blendTicks = 0;
        return 0;
    }
    if (poseFlags & 1) {
        return 0;
    }
    return 1;
}
s32 actor_chain_is_enabled(s32, struct ActorJointChain *);
f32 cosf(f32);
f32 sinf(f32);
f32 math_acos_clamped(f32);
f32 math_atan2(f32, f32);
f32 math_angle_difference(f32, f32);
void actor_apply_joint_chain(s32 arg0, s32 arg1, f32 arg2, ActorJointChain *arg3);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

// Moves a character's five-point chain (joints 24 to 27): bob, steering, sway, then one constrained update per point.
void actor_update_joint_chain(s32 actorIndex) {
    Actor *actor;
    s32 i;
    s32 j;
    f32 dir[3];
    f32 offsets[5][3];
    ActorJointChain *chain;
    f32 goal[3];
    f32 cosH;
    f32 sinH;
    f32 x;
    f32 y;
    f32 z;
    f32 inv;
    f32 bob;
    f32 lift;
    f32 angle;
    f32 wrapped;
    f32 amount;
    f32 diff;
    f32 error;
    f32 turn;
    s32 steered;
    f32 delta;
    f32 bend;
    f32 blend;
    s32 state;
    s32 reset;
    f32 factor;
    JointChainCamera *camera;
    f32 *lengths;
    f32 *table;
    f32 (*mtx)[4][4];
    f32 heading;
    s32 k;
    s32 first;
    s32 snapped;
    s32 anim;
    s32 mask;
    s32 offset;

    actor = &gActors[actorIndex];
    steered = 0;
    first = 24;
    if (actor->extension != NULL) {
        if (((JointChainExtension *)actor->extension)->chain == NULL) {
            actor_alloc_joint_chain(actor);
        }
        chain = ((JointChainExtension *)actor->extension)->chain;
        state = actor_chain_is_enabled(actorIndex, chain);
        mask = 1 << actorIndex;
        if (actor->jointMatrices == NULL) {
            gJointChainResetMask |= mask;
            return;
        }
        if (gJointChainResetMask & mask) {
            gJointChainResetMask &= ~mask;
            reset = 1;
        } else {
            reset = 0;
        }
        if (*(s32 *)gCameraSnapFrames != 0 || actor->snapUpdates != 0) {
            reset = 1;
        }
        if (reset) {
            chain->swayStep = 30.0f;
            chain->runPhase = 0.0f;
            chain->swayPhase = 0.0f;
            chain->swayAmount = 100.0f;
            chain->swayDelay = random_u32() % 30U;
        }
        if (state == 0) {
            if (chain->blendTicks > gFrameTicks) {
                if (gPaused == 0) {
                    chain->blendTicks -= gFrameTicks;
                }
                state = 2;
            } else {
                chain->blendTicks = 0;
            }
        }
        mtx = actor->jointMatrices;
        gJointChainAnchor[0] = (*mtx)[3][0];
        gJointChainAnchor[1] = (*mtx)[3][1];
        gJointChainAnchor[2] = (*mtx)[3][2];
        if (state == 0) {
            for (k = first; k < 28; k++) {
                // RULE-EXCEPTION: byte offset, &actor->jointMatrices[k] renames the temporaries from the start of the function (0x1503B9DC lw $t8,0x150($sp) becomes $t7)
                offset = k * sizeof(f32 [4][4]);
                mtx = (f32 (*)[4][4])((u8 *)actor->jointMatrices + offset);
                chain->points[k - first][0] = (*mtx)[3][0];
                chain->points[k - first][1] = (*mtx)[3][1];
                chain->points[k - first][2] = (*mtx)[3][2];
            }
            return;
        }
        mtx = &actor->jointMatrices[24];
        chain->points[0][0] = (*mtx)[3][0];
        chain->points[0][1] = (*mtx)[3][1];
        chain->points[0][2] = (*mtx)[3][2];
        if (actor->id == 0x80 || actor->id == 0xB0) {
            lengths = (f32 *)gJointChainAltLengths;
        } else {
            lengths = (f32 *)gJointChainLengths;
        }
        for (j = 0; j < 5; j++) {
            offsets[j][0] = 0.0f;
            offsets[j][1] = 0.0f;
            offsets[j][2] = 0.0f;
        }
        x = actor->xz_velocity;
        x = (x < 0.0f) ? 0.0f : ((x > 60.0f) ? 60.0f : x);
        if (actor->heightAboveGround > 3.0f) {
            x *= 0.5f;
        }
        bob = sinf(chain->runPhase * 0.017453292f) * x;
        if (gPaused == 0 && gFrameTimeDivisor == 0) {
            chain->runPhase += x;
            if (chain->runPhase >= 360.0f) {
                chain->runPhase -= 360.0f;
            }
        }
        // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): z holds this second bob, then the
        // segment z. It is only in temporaries here (0x1503BF14); the one trace is that the loop's z gets
        // $f18 and its y $f20 (0x1503C76C, 0x1503C760), which needs z to appear first. The ROM does not show which local
        // was shared: amount, lift or heading in its place scores 120, a separate local 1158 (frame 0x158, not 0x150).
        z = sinf((chain->runPhase + 180.0f) * 0.017453292f) * x;
        offsets[0][1] += bob;
        offsets[4][1] += z;
        camera = (JointChainCamera *)actor->camera;
        if (camera != NULL && camera->movementMode == 0x100 && camera->pitch > -17.0f) {
            snapped = 0;
            angle = math_atan2((camera->positionX + camera->offsetX) - actor->x_position,
                                  (camera->positionZ + camera->offsetZ) - actor->z_position) * 57.295776f + 90.0f;
            wrapped = angle;
            if (angle >= 360.0f) {
                wrapped = angle - 360.0f;
            }
            diff = math_angle_difference(actor->moveAngle * 0.005493164f, wrapped);
            error = fabsf(diff);
            if (error < 90.0f) {
                if (error < 0.5f) {
                    diff = 0.0f;
                }
                diff = (diff < -15.0f) ? -15.0f : ((diff > 15.0f) ? 15.0f : diff);
                if (diff > 0.0f) {
                    if (diff < 23.0f) {
                        diff = 23.0f;
                        snapped = 1;
                    }
                } else if (diff > -23.0f) {
                    diff = -23.0f;
                    snapped = 1;
                }
                if (snapped) {
                    turn = diff - chain->swayPhase;
                    diff = chain->swayPhase + turn * 0.6f;
                }
                chain->swayPhase = diff;
                chain->swayDelay = 60;
                chain->swayAmount = 200.0f;
                steered = 1;
            }
        }
        heading = actor->yaw * 0.017453292f;
        if (actor->animationId.uh == 0x122 || actor->animationId.uh == 0x128 || actor->animationId.uh == 0x129 || actor->animationId.uh == 0x12A) {
            heading -= 0.7853982f;
        }
        sinH = sinf(heading);
        cosH = cosf(heading);
        anim = gActors[actorIndex].animationId.uh;
        if (anim == 0x24 || anim == 0x22 || anim == 0xD1) {
            gJointChainAnchor[1] = chain->points[0][1];
            if (actor->pitch > 0.0f) {
                gJointChainAnchor[0] = chain->points[0][0] + sinH;
                gJointChainAnchor[2] = chain->points[0][2] + cosH;
            }
            offsets[0][1] -= bob;
            offsets[1][1] += bob;
        } else if (actor->heightAboveGround < 0.5f) {
            x = actor->xz_velocity;
            x = (x < 0.0f) ? 0.0f : ((x > 30.0f) ? 30.0f : x);
            amount = 60.0f - 2.0f * x;
            if (gCutsceneState[0] == 1 && gCutsceneChainLiftPercent < 100) {
                amount *= gCutsceneChainLiftPercent;
                amount *= 0.01f;
            }
            if (actor->id == 0x80 || actor->id == 0xB0) {
                table = (f32 *)gJointChainAltGroundLift;
            } else if (anim == 0x1B || anim == 0x18B) {
                table = (f32 *)gJointChainWalkLift;
                for (j = 0; j < 5; j++) {
                    offsets[j][1] = 0.0f;
                }
                amount = 60.0f;
            } else {
                table = (f32 *)gJointChainGroundLift;
            }
            if (actor->extension->currentAction == 0x3B && camera != NULL && camera->movementMode == 0x100 &&
                 camera->pitch > -17.0f) {
                amount = 0;
            }
            offsets[0][1] += amount * table[0];
            offsets[1][1] += amount * table[1];
            offsets[2][1] += amount * table[2];
            offsets[3][1] += amount * table[3];
            offsets[4][1] += amount * table[4];
            if (x == 0.0f) {
                if (chain->swayDelay != 0 && !steered) {
                    chain->swayDelay -= gFrameTicks;
                    if (chain->swayDelay <= 0) {
                        chain->swayPhase = 0.0f;
                        chain->swayAmount = random_u32() % 100U;
                        // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): amount holds the lift
                        // scale (0x1503C2A8), then this drift rate (0x1503C4B4), both in $f24. A separate local
                        // grows the 0x150 frame to 0x158 (score 1148). The ROM does not show which local was
                        // shared: bob in its place scores 85.
                        amount = random_u32() % 10U + 10;
                        if (random_u32() & 1) {
                            chain->swayStep = amount;
                        } else {
                            chain->swayStep = -amount;
                        }
                        chain->swayDelay = 0;
                    }
                } else {
                    bob = sinf(chain->swayPhase * 0.017453292f) * chain->swayAmount;
                    lift = sinf((chain->swayPhase + 30.0f) * 0.017453292f) * chain->swayAmount * 5.0f;
                    offsets[4][0] += cosH * lift;
                    offsets[0][0] += cosH * bob;
                    offsets[4][2] += -sinH * lift;
                    offsets[0][2] += -sinH * bob;
                    if (gPaused == 0 && gFrameTimeDivisor == 0 && !steered) {
                        chain->swayPhase += chain->swayStep;
                        if (chain->swayPhase > 360.0f || chain->swayPhase < -360.0f) {
                            if (fabsf(chain->swayStep) > 15.0f) {
                                chain->swayStep *= 0.5f;
                                chain->swayAmount *= 0.5f;
                                if (chain->swayPhase > 360.0f) {
                                    chain->swayPhase -= 360.0f;
                                } else {
                                    chain->swayPhase += 360.0f;
                                }
                            } else {
                                chain->swayDelay = random_u32() % 200U;
                            }
                        }
                    }
                }
            } else if (gPaused == 0 && gFrameTimeDivisor == 0) {
                chain->swayDelay = 200;
            }
        }
        if (state == 2) {
            blend = (30 - chain->blendTicks) / 30.0f;
        }
        for (j = 1; j < 5; j++) {
            i = j - 1;
            // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): x holds the clamped walk speed
            // (0x1503BDF8, 0x1503C244), then this segment x (0x1503C74C), all in $f22. A separate local grows
            // the 0x150 frame to 0x158 (score 5084). The ROM does not show which local was shared: the speed in
            // heading instead scores 420.
            x = chain->points[i][0] + offsets[i][0] * actor->xz_scale;
            y = chain->points[i][1] + offsets[i][1] * actor->y_scale;
            z = chain->points[i][2] + offsets[i][2] * actor->xz_scale;
            if (i == 0) {
                x -= gJointChainAnchor[0];
                y -= gJointChainAnchor[1];
                z -= gJointChainAnchor[2];
            } else {
                x -= chain->points[i - 1][0];
                y -= chain->points[i - 1][1];
                z -= chain->points[i - 1][2];
            }
            inv = 1.0f / sqrtf(x * x + y * y + z * z);
            x *= inv;
            y *= inv;
            z *= inv;
            goal[0] = chain->points[i][0] + lengths[i] * x * actor->xz_scale;
            goal[1] = chain->points[i][1] + lengths[i] * y * actor->y_scale;
            goal[2] = chain->points[i][2] + lengths[i] * z * actor->xz_scale;
            if (gPaused == 0 && gFrameTimeDivisor == 0) {
                delta = goal[0] - chain->points[j][0];
                if (!reset) {
                    delta *= gJointChainXZResponse[i];
                }
                chain->points[j][0] += delta;
                delta = goal[1] - chain->points[j][1];
                if (!reset) {
                    delta *= gJointChainYResponse[i];
                }
                chain->points[j][1] += delta;
                delta = goal[2] - chain->points[j][2];
                if (!reset) {
                    delta *= gJointChainXZResponse[i];
                }
                chain->points[j][2] += delta;
            }
            dir[0] = chain->points[j][0] - chain->points[i][0];
            dir[1] = chain->points[j][1] - chain->points[i][1];
            dir[2] = chain->points[j][2] - chain->points[i][2];
            inv = 1.0f / sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
            dir[0] *= inv;
            dir[1] *= inv;
            dir[2] *= inv;
            bend = math_acos_clamped(x * dir[0] + y * dir[1] + z * dir[2]);
            bend = fabsf(bend * 57.295776f);
            if (gPaused == 0 && gFrameTimeDivisor == 0 && gJointChainBendThresholds[i] < bend) {
                factor = gJointChainBendThresholds[i] / bend;
                factor = 1.0f - factor;
                if (reset) {
                    factor = 1.0f;
                }
                delta = goal[0] - chain->points[j][0];
                chain->points[j][0] += delta * factor;
                delta = goal[1] - chain->points[j][1];
                chain->points[j][1] += delta * factor;
                delta = goal[2] - chain->points[j][2];
                chain->points[j][2] += delta * factor;
            }
            dir[0] = chain->points[j][0] - chain->points[i][0];
            dir[1] = chain->points[j][1] - chain->points[i][1];
            dir[2] = chain->points[j][2] - chain->points[i][2];
            inv = 1.0f / sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
            dir[0] *= inv;
            dir[1] *= inv;
            dir[2] *= inv;
            chain->points[j][0] = chain->points[i][0] + dir[0] * lengths[i] * actor->xz_scale;
            chain->points[j][1] = chain->points[i][1] + dir[1] * lengths[i] * actor->y_scale;
            chain->points[j][2] = chain->points[i][2] + dir[2] * lengths[i] * actor->xz_scale;
        }
        actor_apply_joint_chain(actorIndex, state, blend, chain);
    }
}
void matrix_scale_translate(void *, f32, f32, f32, f32, f32, f32);
void matrix_look_at_transform(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void matrix_set_scaled_rotation(f32 *, f32, f32, f32, f32, f32, f32);

void actor_apply_joint_chain(s32 actorIndex, s32 mode, f32 blend, ActorJointChain *chain) {
    f32 length;
    f32 normal[3];
    f32 x, y, z, nextX, nextY, nextZ;
    Actor *body;
    f32 inverse;
    f32 scale;
    f32 (*bones)[4][4];
    f32 matrix[4][4];
    f32 positions[5][3];
    f32 (*bone)[4][4];
    f32 (*prev)[4][4];
    s32 i;
    // RULE-EXCEPTION: second counter, joint always equals i. The evidence is the score: one counter for both scores 1922.
    // The separate steps at 0x1503CEB4 ($s2 += 1) and 0x1503CEBC ($s4 += 12) fit two counters but do not prove them.
    s32 joint;
    s32 k;
    s32 offset;

    body = &gActors[actorIndex];
    matrix_set_scaled_rotation(matrix[0], body->pitch, body->yaw, body->roll, 1.0f, 1.0f, 1.0f);
    // RULE-EXCEPTION: byte offset, the reference steps it in its own register (0x1503CC50 li $s1,0x600); indexing by joint + 24 drops it
    offset = 24 * sizeof(f32 [4][4]);
    joint = 0;
    i = 0;
    do {
        bone = (f32 (*)[4][4])((u8 *)body->jointMatrices + offset);
        bones = body->jointMatrices;
        if (joint == 0) {
            prev = &matrix;
        } else {
            prev = (f32 (*)[4][4])((u8 *)bones + offset) - 1;
        }
        normal[0] = (*prev)[1][0];
        normal[1] = (*prev)[1][1];
        normal[2] = (*prev)[1][2];
        length = sqrtf(normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2]);
        if (length != 0.0f) {
            inverse = 1.0f / length;
            normal[0] *= inverse;
            normal[1] *= inverse;
            normal[2] *= inverse;
        }
        x = chain->points[i][0];
        y = chain->points[i][1];
        z = chain->points[i][2];
        nextX = chain->points[i + 1][0];
        nextY = chain->points[i + 1][1];
        nextZ = chain->points[i + 1][2];
        if (mode == 2) {
            // RULE-EXCEPTION: compiler-deleted copy, interchangeable. The reference reads the first fill row through this
            // variable's register (0x1503CD20 addiu $v0,$v1,0x600; 0x1503CD24 lwc1 0x30($v0)); one `src = &bones[24]` at
            // the fill scores 285. The copy's position is a guess: before the chain->points loads it also scores 0, as do
            // k running from 24 and stepping src with `bones + 24 + k`.
            f32 (*src)[4][4] = bones;

            if (joint == 0) {
                src += 24;
                for (k = 0; k < 4; k++, src = &bones[k + 24]) {
                    positions[k][0] = (*src)[3][0];
                    positions[k][1] = (*src)[3][1];
                    positions[k][2] = (*src)[3][2];
                }
                positions[4][0] = (positions[3][0] - positions[2][0]) + positions[3][0];
                positions[4][1] = (positions[3][1] - positions[2][1]) + positions[3][1];
                positions[4][2] = (positions[3][2] - positions[2][2]) + positions[3][2];
            }
            x += (positions[i][0] - x) * blend;
            y += (positions[i][1] - y) * blend;
            z += (positions[i][2] - z) * blend;
            nextX += (positions[i + 1][0] - nextX) * blend;
            nextY += (positions[i + 1][1] - nextY) * blend;
            nextZ += (positions[i + 1][2] - nextZ) * blend;
        }
        if ((x == nextX) && (z == nextZ)) {
            x += 1.0f;
        }
        matrix_look_at_transform(bone, x, y, z, nextX, nextY, nextZ, normal[0], normal[1], normal[2]);
        scale = body->xz_scale;
        matrix_scale_translate(bone, scale, body->y_scale, scale, x, y, z);
        offset += sizeof(f32 [4][4]);
        joint++;
        i++;
    } while (&chain->points[i] < &chain->points[4]);
    if (mode != 2) {
        chain->blendTicks = 30;
    }
}
