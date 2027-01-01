#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/animation/model_joint_offsets.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_compact_display_resource_pairs.md
 */

/*
 * Actor fields used by actor_append_model_joint_angles; the full actor is 0x32C bytes
 * (see Actor in include/types.h).
 */
typedef struct JointAngleActor {
    u8 unk_0[4];
    u8 model;
    u8 unk_5[0x1F9];
    u8 firstAmount;
    u8 firstMode;
    u8 firstTicks;
    u8 firstRange;
    s8 firstSpread;
    s8 firstStep;
    s16 secondAmount;
    u8 secondMode;
    u8 secondTicks;
    s8 secondRange;
    s8 secondStep;
} JointAngleActor;

f32 fabsf(f32);
#pragma intrinsic(fabsf)

GameCommand *actor_append_model_joint_angles(GameCommand *cmd, JointAngleActor *actor, s32 firstJoint,
                                             s32 secondJoint) {
    s32 skip;
    s32 value;
    f32 scale;
    s32 mode;
    s32 low;
    s32 high;
    s32 offsetA;
    s32 offsetB;
    s32 spread;
    s32 dir;
    s32 reroll;
    s32 flip;
    s16 limit;

    // RULE-EXCEPTION: R17, constant-only local; literal 0xFF bounds swap t2/v0 at 0x15034D4C (bne t2,v0)
    limit = 0xFF;
    skip = (actor->model == 0x70) ? 1 : 0;
    if (actor->model == 0x7C) {
        offsetA = 4;
        offsetB = 0;
    } else {
        offsetA = 0;
        offsetB = 2;
    }
    switch (actor->model) {
    case 0x69:
    case 0x7C:
    case 0x87:
        spread = 0;
        break;
    default:
        spread = 10;
        break;
    }
    if (firstJoint != 0xFF) {
        if (actor->firstRange == 0) {
            scale = 8191.875f;
        } else {
            scale = actor->firstRange * 182.04445f;
        }
        value = (s16)(actor->firstAmount * scale * (1.0f / 255.0f));
        if (!skip) {
            cmd->opcode = firstJoint * 6 + offsetA;
            cmd->value = value;
            cmd++;
        }
        gModelFirstJointAngle = value;
        value = (s16)((f32)((actor->firstSpread * actor->firstAmount) / 255) * 65535.0f * (1.0f / 255.0f));
        if (!skip) {
            cmd->opcode = firstJoint * 6 + offsetB;
            cmd->value = value;
            cmd++;
        }
        if (actor->model == 0x42) {
            low = 80;
            high = 120;
        } else {
            low = 40;
            high = 60;
        }
        mode = actor->firstMode;
        if (mode == 0) {
            actor->firstStep = -high;
        } else if (mode == 2) {
            actor->firstStep = high;
            actor->firstSpread = 0;
        } else if (actor->firstStep == 0 || actor->firstAmount == 0 || actor->firstAmount == limit) {
            actor->firstStep = random_u32() % (high - low) + low;
            if (actor->firstAmount == limit) {
                actor->firstStep = -actor->firstStep;
            } else if (actor->firstAmount == 0 && spread != 0) {
                actor->firstSpread = random_u32() % (spread * 2) - spread;
            }
        }
        mode = actor->firstMode;
        // RULE-EXCEPTION: R17, value-neutral (u16) cast; without it the temps from 0x150348DC shift and addu v0,v1,t5 at 0x15034B8C moves
        value = (s16)(actor->firstAmount + (u16)actor->firstStep);
        value = (value < 0) ? 0 : (s16)((value > limit) ? limit : value);
        actor->firstAmount = value;
        if (mode == 3) {
            if (actor->firstTicks >= gFrameTicks) {
                actor->firstTicks -= gFrameTicks;
            } else {
                actor->firstTicks = 0;
                actor->firstMode = 0;
            }
        }
    }
    if (secondJoint != 0xFF) {
        if (actor->secondRange == 0) {
            scale = 8191.875f;
        } else {
            scale = actor->secondRange * 182.04445f;
        }
        if (scale < 0.0f) {
            dir = -1;
        } else {
            dir = 1;
        }
        scale = fabsf(scale);
        // RULE-EXCEPTION: R17, reroll reused before its flag role; any other local moves lbu v0,0x206(a1) at 0x15034CB4 to v1
        reroll = (s16)(actor->secondAmount * scale * (1.0f / 255.0f));
        cmd->opcode = secondJoint * 6 + offsetA;
        cmd->value = -reroll;
        cmd++;
        reroll = 0;
        flip = 0;
        if (actor->secondMode == 0) {
            if (dir > 0) {
                actor->secondStep = -60;
            } else {
                actor->secondStep = 60;
            }
        } else if (actor->secondMode == 2) {
            if (dir > 0) {
                actor->secondStep = 60;
            } else {
                actor->secondStep = -60;
            }
        } else if (actor->secondStep == 0) {
            reroll = 1;
        } else {
            value = actor->secondAmount;
            if (dir > 0) {
                if (value < 0 && actor->secondStep < 0) {
                    flip = 1;
                } else if (value == 0 && actor->secondStep < 0) {
                    reroll = 1;
                } else if (value == limit) {
                    flip = 1;
                    reroll = 1;
                }
            } else {
                if (value > 0 && actor->secondStep > 0) {
                    flip = 1;
                } else if (value == 0 && actor->secondStep > 0) {
                    reroll = 1;
                } else if (value == -limit) {
                    flip = 1;
                    reroll = 1;
                }
            }
        }
        if (reroll) {
            actor->secondStep = random_u32() % 20 + 40;
            actor->secondStep *= dir;
        }
        if (flip) {
            actor->secondStep = -actor->secondStep;
        }
        actor->secondAmount += actor->secondStep;
        if (dir > 0) {
            if (actor->secondAmount < 0 && actor->secondStep < 0) {
                actor->secondAmount = 0;
            } else if (actor->secondAmount > limit) {
                actor->secondAmount = limit;
            }
        } else {
            if (actor->secondAmount > 0 && actor->secondStep > 0) {
                actor->secondAmount = 0;
            } else if (actor->secondAmount < -limit) {
                actor->secondAmount = -limit;
            }
        }
        if (actor->secondMode == 3) {
            if (actor->secondTicks >= gFrameTicks) {
                actor->secondTicks -= gFrameTicks;
            } else {
                actor->secondMode = actor->secondTicks = 0;
            }
        }
    }
    return cmd;
}

void actor_offset_joint_heights(void *actor, s32 firstJoint, s32 secondJoint) {
    f32 heightOffset;
    f32 (*jointMatrices)[4][4];
    f32 (*firstMatrix)[4][4];
    void *owner;
    f32 *scale;
    s16 *angle;
    f32 (*secondMatrix)[4][4];

    if (gModelFirstJointAngle != 0) {
        owner = actor;
        jointMatrices = ((Actor *)actor)->jointMatrices;
        scale = &((Actor *)owner)->xz_scale;
        firstMatrix = &jointMatrices[firstJoint];
        secondMatrix = &jointMatrices[secondJoint];
        angle = &gModelFirstJointAngle;
        heightOffset = *scale * ((f32) *angle * 0.00076296274f);
        (*firstMatrix)[3][1] = (f32) ((*firstMatrix)[3][1] - heightOffset);
        if (secondJoint != -1) {
            (*secondMatrix)[3][1] = (f32) ((*secondMatrix)[3][1] - heightOffset);
        }
    }
}
