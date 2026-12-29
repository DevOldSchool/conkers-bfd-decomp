#include "types.h"
#include "game_functions.h"
#include <PR/gbi.h>
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_64120.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 */

/* One row of look-at limits, in degrees. actor_look_clamp_default and actor_look_clamp_angles read all six words as floats. */
typedef struct ActorLookLimits {
    f32 maxYaw;
    f32 minYaw;
    f32 maxPitch;
    f32 minPitch;
    f32 yawMargin;   /* Beyond this margin both previous angles are kept. */
    f32 pitchMargin; /* Beyond this margin only the previous pitch is kept. */
} ActorLookLimits;

typedef struct ActorLookTurnRate {
    f32 yawBlend;
    f32 pitchBlend;
    f32 yawStep;
    f32 pitchStep;
} ActorLookTurnRate;

/* The look-at (head turning) tables. actor_look_check_suppression takes a model type's group from gActorLookGroupsByType (group
 * number + 1, 0 for none) and looks for the model's animation in that group's list: gActorLookAnimationLists points
 * to the 24 lists and gActorLookAnimationCounts gives their lengths. gActorLookLimits holds the yaw and pitch limits that
 * actor_joint_look_at_actor and actor_look_get_limits select by row.
 * gActorLookTurnRates gives the turn rates of actor_look_update_joint.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u16 gActorLookAnimationsGroup11[117] = {
    22, 235, 13, 415, 14, 8, 240, 48, 114, 239, 88, 241,
    242, 89, 245, 20, 19, 7, 62, 61, 65, 37, 44, 169,
    36, 173, 46, 45, 105, 47, 369, 371, 372, 378, 370, 246,
    17, 38, 41, 124, 85, 86, 87, 73, 71, 53, 58, 63,
    93, 94, 95, 96, 97, 99, 130, 135, 136, 137, 138, 103,
    115, 134, 154, 155, 175, 148, 118, 119, 120, 189, 196, 197,
    198, 199, 190, 191, 192, 193, 180, 181, 182, 217, 250, 283,
    284, 285, 300, 301, 322, 302, 266, 62, 58, 394, 395, 441,
    442, 443, 444, 459, 460, 526, 527, 602, 603, 598, 607, 461,
    462, 463, 464, 623, 624, 625, 626, 627, 628,
};
const u8 gActorLookGroupsByType[187] = {
    12, 12, 12, 12, 12, 0, 0, 0, 0, 0, 0, 2,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 6, 18, 2, 0,
    0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 0, 0,
    0, 21, 0, 0, 14, 0, 4, 0, 0, 0, 7, 12,
    0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0,
    0, 0, 0, 9, 0, 0, 0, 0, 10, 0, 0, 5,
    11, 0, 0, 0, 23, 0, 16, 17, 0, 0, 22, 16,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    15, 0, 0, 0, 0, 0, 0, 0, 16, 12, 0, 0,
    0, 19, 16, 0, 0, 0, 0, 0, 12, 0, 0, 0,
    0, 0, 0, 0, 12, 0, 0, 20, 6, 16, 0, 0,
    12, 0, 0, 6, 0, 0, 12, 24, 0, 0, 10, 10,
    12, 12, 0, 12, 12, 0, 0, 0, 0, 5, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 12, 12, 12, 2, 12,
    0, 0, 0, 0, 0, 0, 0,
};
const u16 gActorLookAnimationsGroup17[7] = { 4, 5, 6, 7, 9, 10, 11 };
const u16 gActorLookAnimationsGroup18[5] = { 1, 3, 4, 5, 6 };
const u16 gActorLookAnimationsGroup19[1] = { 1 };
const u16 gActorLookAnimationsGroup20[6] = { 0, 1, 2, 3, 4, 5 };
const u16 gActorLookAnimationsGroup14[7] = { 0, 1, 2, 3, 4, 5, 6 };
const u16 gActorLookAnimationsGroup13[11] = { 1, 5, 6, 7, 8, 9, 10, 11, 12, 13, 2 };
const u16 gActorLookAnimationsGroup0[6] = { 1, 2, 5, 6, 8, 9 };
const u16 gActorLookAnimationsGroup1[3] = { 2, 3, 5 };
const u16 gActorLookAnimationsGroup2[4] = { 0, 2, 5, 34 };
const u16 gActorLookAnimationsGroup3[6] = { 2, 3, 6, 7, 8, 9 };
const u16 gActorLookAnimationsGroup4[24] = { 2, 3, 6, 7, 8, 9, 12, 14, 17, 18, 19, 25, 11, 13, 16, 21, 29, 28, 34,
    31, 4, 5, 13, 16 };
const u16 gActorLookAnimationsGroup5[4] = { 0, 3, 4, 5 };
const u16 gActorLookAnimationsGroup6[1] = { 21 };
const u16 gActorLookAnimationsGroup7[6] = { 0, 6, 9, 10, 11, 24 };
const u16 gActorLookAnimationsGroup8[1] = { 15 };
const u16 gActorLookAnimationsGroup9[6] = { 13, 14, 16, 22, 18, 30 };
const u16 gActorLookAnimationsGroup10[1] = { 15 };
const u16 gActorLookAnimationsGroup12[18] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 18, 19 };
const u16 gActorLookAnimationsGroup15[1] = { 37 };
const u16 gActorLookAnimationsGroup16[2] = { 8, 9 };
const u16 gActorLookAnimationsGroup22[2] = { 59, 60 };
const u16 gActorLookAnimationsGroup21[4] = { 11, 19, 21, 20 };
const u16 gActorLookAnimationsGroup23[4] = { 26, 0, 0, 0 };
const u8 gActorLookAnimationCounts[24] = { 6, 3, 4, 6, 24, 4, 1, 6, 1, 6, 1, 117, 18, 10, 7, 1, 2, 7, 5, 1, 6, 4,
    2, 4 };
const ActorLookLimits gActorLookLimits[13] = {
    { 70.0f, -70.0f, 47.0f, -47.0f, 30.0f, 43.0f },
    { 68.0f, -80.0f, 47.0f, -47.0f, 30.0f, 43.0f },
    { 70.0f, -70.0f, 30.0f, -10.0f, 20.0f, 60.0f },
    { 400.0f, -400.0f, 400.0f, -400.0f, 0.0f, 0.0f },
    { 120.0f, -120.0f, 90.0f, -40.0f, 50.0f, 30.0f },
    { 70.0f, -70.0f, 150.0f, -40.0f, 50.0f, 30.0f },
    { 90.0f, -90.0f, 80.0f, -80.0f, 30.0f, 30.0f },
    { 60.0f, -60.0f, 90.0f, -40.0f, 80.0f, 30.0f },
    { 70.0f, -70.0f, 40.0f, -40.0f, 20.0f, 30.0f },
    { 70.0f, -70.0f, 90.0f, -90.0f, 0.0f, 0.0f },
    { 90.0f, -90.0f, 90.0f, -90.0f, 0.0f, 0.0f },
    { 180.0f, -180.0f, 90.0f, -90.0f, 0.0f, 0.0f },
    { 35.0f, -35.0f, 90.0f, -90.0f, 45.0f, 45.0f },
};
const ActorLookTurnRate gActorLookTurnRates[11] = {
    { 0.1f, 0.1f, 0.6f, 0.6f },
    { 0.4f, 0.4f, 1.5f, 1.5f },
    { 0.35f, 0.35f, 0.5f, 0.5f },
    { 0.35f, 0.35f, 0.5f, 0.5f },
    { 0.8f, 0.8f, 0.3f, 0.3f },
    { 0.7f, 0.7f, 2.0f, 2.0f },
    { 0.008f, 0.008f, 0.6f, 0.6f },
    { 0.08f, 0.08f, 0.6f, 0.6f },
    { 1.0f, 1.0f, 360.0f, 360.0f },
    { 0.08f, 0.08f, 0.6f, 0.6f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
};

typedef struct ActorLookState {
    f32 yaw[3];
    f32 pitch[3];
    f32 yawSpeed[3];
    f32 pitchSpeed[3];
    u8 field30[3];
    u8 field33[3];
    u8 field36[3];
    u8 pad39;
    s16 field3A[3];
    s16 field40[3];
    u8 pad46[2];
} ActorLookState;

typedef struct ActorLookOwner {
    u8 pad0[0x324];
    ActorLookState *block;
} ActorLookOwner;

void *memory_alloc(s32, s32, s32, s32);
void bzero(void *, s32);

typedef struct Game64120Link {
    u8 unk_00[0x2C];
    s32 unk_2C;
    u8 unk_30[0x18];
    u8 *views;
    u8 unk_4C[0x6F0];
    s16 unk_73C;
    u8 unk_73E[2];
    Vec3f unk_740;
} Game64120Link;

void actor_init_look_state(ActorLookOwner *actor) {
    s32 i;
    ActorLookState *block;

    block = memory_alloc(sizeof(*block), 1, 0, 0);
    actor->block = block;
    bzero(block, sizeof(*block));
    for (i = 0; i < 3; i++) {
        actor->block->yaw[i] = -99999.0f;
        actor->block->pitch[i] = -99999.0f;
    }
}
void actor_look_select_target(f32 *, s32, s32, s32, f32, s32, s32);
void actor_look_update_joint(s32, s32, f32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
f32 gActorLookTarget[3];

void actor_joint_look_at_target(void) {
    Actor *record;
    s32 limitRow;
    ActorLookState *lookState;
    f32 value;
    s32 kind;
    s32 alpha;
    f32 yawRange;
    s32 last;
    u32 id;
    u8 originJoint;

    alpha = 0xFF;
    yawRange = 90.0f;
    id = gDebugActorIndex;
    record = &gActors[id];
    lookState = record->lookJoints;
    if (lookState != 0) {
        kind = record->id;
        switch (kind) {
        case 0x3B:
        case 0x75:
        case 0x80:
        case 0x88:
        case 0x90:
        case 0x96:
        case 0x98:
        case 0x9C:
        case 0x9D:
        case 0x9F:
        case 0xA0:
        case 0xB0:
        case 0xB1:
        case 0xB2:
        case 0xB4:
            if (gActorLookSlot == 0) {
                gActorLookSlot = 1;
                return;
            }
            break;
        }
        if (gCutsceneState[0] == 1 && gActorLookSlot == 0) {
            gActorLookSlot = 1;
            return;
        }
        limitRow = 0;
        last = 1;
        if (gActorLookSlot == 0) {
            originJoint = 7;
            last = 0;
            limitRow = 1;
            if (gActorCurrent->lookAndAnimationFlags & 0x100) {
                lookState->field3A[0] = 0x2D;
                lookState->field40[0] = 0x40;
            } else {
                value = -99999.0f;
                if (value == lookState->yaw[0]) {
                    gActorLookSlot = 1;
                    return;
                }
            }
        } else {
            originJoint = 0xC;
            // RULE-EXCEPTION: compiler-deleted, dead store; value is not read on this path, but the constant fill for the stores below then follows the mode load (0x15036E38 addiu $v1,$zero,0xC between lui $at and 0x15036E3C lwc1 $fv0); without it the fill precedes it (score 200)
            value = -99999.0f;
        }
        if (gActorLookSlot == 0 && !(gActorCurrent->lookAndAnimationFlags & 0x100)) {
            gActorLookTarget[0] = -99999.0f;
            gActorLookTarget[1] = -99999.0f;
            gActorLookTarget[2] = -99999.0f;
        } else {
            actor_look_select_target(gActorLookTarget, originJoint, 0, gDebugActorIndex, yawRange, alpha, 0);
        }
        actor_look_update_joint(originJoint, 0, gActorLookTarget, gDebugActorIndex, limitRow, 0,
                                gActorLookSlot, 3, 0, 0, 0, last, 0);
        gActorLookSlot++;
    }
}
void actor_look_select_actor_target(f32 *output, s32 originJoint, s32 basisJoint, s32 ownerIndex, f32 yawRange,
                                    s32 preferredType, f32 *bestDistance, s32 bypass, s32 playersOnly,
                                    s32 extendRange, s32 axisMode);

void actor_joint_look_at_actor(void) {
    const ActorLookLimits *limits;
    s32 originJoint;
    s32 rateRow;
    s32 limitRow;
    s32 style;
    s32 basisJoint;
    f32 range;
    f32 yOffset;
    s32 smooth;
    s32 alpha;
    s32 lock;
    s32 snap;
    s32 track;
    s32 force;
    s32 reset;
    s32 hold;
    s32 blend;

    alpha = 0x100;
    hold = 1;
    rateRow = 1;
    limitRow = 2;
    style = 3;
    force = 0;
    smooth = 0;
    lock = 0;
    snap = 0;
    track = 0;
    blend = 0;
    yOffset = 0.0f;
    reset = 0;
    range = 1600000000.0f;
    switch (gActors[gDebugActorIndex].id) {
    case 0x82:
        originJoint = 0xC;
        basisJoint = 1;
        break;
    case 0xA2:
        originJoint = 4;
        basisJoint = 3;
        break;
    case 0xA4:
        originJoint = 4;
        basisJoint = 3;
        break;
    case 0x5E:
        originJoint = 4;
        basisJoint = 3;
        break;
    case 0x97:
        originJoint = 4;
        basisJoint = 3;
        break;
    case 0x31:
        originJoint = 5;
        basisJoint = 4;
        break;
    case 0x8B:
        originJoint = 0x21;
        basisJoint = 0x20;
        break;
    case 0x87:
    case 0xB5:
        originJoint = 4;
        basisJoint = 3;
        break;
    case 0x86:
        if (gActorLookSlot == 0) {
            originJoint = 4;
            basisJoint = 3;
            rateRow = 10;
        } else {
            originJoint = 5;
            basisJoint = 4;
        }
        break;
    case 0x99:
        if (gActorLookSlot == 0) {
            originJoint = 4;
            basisJoint = 3;
            rateRow = 10;
        } else {
            originJoint = 5;
            basisJoint = 4;
        }
        break;
    case 0x11:
        if (gActorLookSlot == 0) {
            originJoint = 4;
            basisJoint = 3;
            rateRow = 10;
        } else {
            originJoint = 5;
            basisJoint = 4;
        }
        break;
    case 0x14:
        if (gActorLookSlot == 0) {
            originJoint = 4;
            basisJoint = 3;
            rateRow = 10;
        } else {
            originJoint = 5;
            basisJoint = 4;
        }
        break;
    case 0x79:
        originJoint = 0x1B;
        basisJoint = 0x1A;
        break;
    case 0x21:
        originJoint = 0x19;
        basisJoint = 0x18;
        break;
    case 0x7B:
        if (gActorLookSlot == 0) {
            originJoint = 3;
            basisJoint = 2;
        } else {
            yOffset = -165.0f;
            limitRow = 10;
            rateRow = 7;
            switch (gActors[gDebugActorIndex].animationId.uh) {
            case 7:
            case 9:
                lock = 1;
                break;
            case 0x14:
                alpha = 0x7E;
                yOffset = 0.0f;
                rateRow = 9;
                limitRow = 11;
                break;
            default:
                reset = 1;
            }
            if (gActorLookSlot == 1) {
                originJoint = 0x16;
                basisJoint = 0x16;
                blend = 2;
                force = 1;
            } else {
                originJoint = 0x1A;
                basisJoint = 0x1A;
                blend = 1;
            }
        }
        track = 1;
        break;
    case 0x7C:
        originJoint = 1;
        basisJoint = 0;
        lock = 1;
        blend = 3;
        break;
    case 0x6C:
        originJoint = 0x11;
        basisJoint = 0x10;
        break;
    case 0x34:
        originJoint = 4;
        basisJoint = 3;
        break;
    case 0x76:
        originJoint = 4;
        basisJoint = 3;
        break;
    case 0x69:
        originJoint = 4;
        basisJoint = 3;
        break;
    case 0x8A:
        if (gMultiplayer != 0) {
            return;
        }
        originJoint = 4;
        basisJoint = 0;
        if (gActors[gDebugActorIndex].unk2E8 == 1) {
            return;
        }
        yOffset = -100.0f;
        style = 2;
        limitRow = 0xC;
        break;
    case 0x5A:
    case 0x5F:
    case 0x74:
    case 0x7A:
    case 0x8D:
        originJoint = 3;
        basisJoint = 2;
        break;
    case 0x58:
        originJoint = 4;
        basisJoint = 3;
        break;
    case 0x5B:
        originJoint = 4;
        basisJoint = 3;
        break;
    case 0x54:
        originJoint = 0x1D;
        basisJoint = 0x1C;
        lock = 1;
        break;
    case 0x29:
        originJoint = 2;
        basisJoint = 1;
        break;
    case 0x4B:
        if (gActorLookSlot == 0) {
            originJoint = 0x2B;
            basisJoint = 4;
            rateRow = 6;
            hold = 0;
        } else {
            originJoint = 0x2C;
            basisJoint = 4;
        }
        lock = 1;
        track = 1;
        break;
    case 0x50:
    case 0x9A:
    case 0x9B:
        originJoint = 0xD;
        basisJoint = 2;
        break;
    case 0x4A:
        originJoint = 1;
        basisJoint = 0;
        style = 1;
        smooth = 1;
        break;
    case 0x47:
        originJoint = 1;
        basisJoint = 0;
        style = 1;
        smooth = 1;
        break;
    case 0x44:
        originJoint = 3;
        basisJoint = 3;
        break;
    case 0x28:
        if (gActorLookSlot == 0) {
            originJoint = 2;
            basisJoint = 0;
            style = 1;
            smooth = 1;
            rateRow = 4;
            snap = 1;
        } else {
            originJoint = 3;
            basisJoint = 2;
            style = 2;
            smooth = 1;
            rateRow = 4;
            snap = 1;
        }
        break;
    case 0x2B:
        originJoint = 1;
        basisJoint = 0;
        limitRow = 3;
        rateRow = 3;
        style = 1;
        smooth = 1;
        lock = 1;
        break;
    case 0x3A:
    case 0x3D:
        originJoint = 5;
        basisJoint = 4;
        limitRow = 5;
        break;
    case 0x53:
    case 0xA5:
        originJoint = 5;
        basisJoint = 0;
        limitRow = 7;
        break;
    case 0x36:
        originJoint = 4;
        basisJoint = 3;
        limitRow = 4;
        break;
    case 0x2D:
        originJoint = 5;
        basisJoint = 4;
        lock = 1;
        break;
    case 0x0C:
    case 0x16:
    case 0x22:
    case 0xB3:
        originJoint = 4;
        basisJoint = 3;
        break;
    case 0x7D:
        originJoint = 4;
        basisJoint = 3;
        break;
    case 0x20:
    case 0x8C:
    case 0x93:
        originJoint = 2;
        basisJoint = 1;
        break;
    case 0x05:
    case 0xAD:
    case 0xAE:
    case 0xAF:
        if (gActorLookSlot == 0) {
            originJoint = 1;
            basisJoint = 0;
            rateRow = 2;
            hold = 0;
        } else {
            originJoint = 0x10;
            basisJoint = 1;
        }
        break;
    case 0x12:
        style = 2;
        limitRow = 8;
        track = 1;
        if (gActorLookSlot == 0) {
            originJoint = 1;
            basisJoint = 0;
        } else if (gActorLookSlot == 1) {
            originJoint = 3;
            basisJoint = 0;
        } else {
            originJoint = 5;
            basisJoint = 0;
        }
        lock = 1;
        break;
    default:
        return;
    }
    if (reset) {
        gActorLookTarget[0] = -99999.0f;
        gActorLookTarget[1] = -99999.0f;
        gActorLookTarget[2] = -99999.0f;
    } else if (gActorLookSlot == 0 || force) {
        limits = &gActorLookLimits[limitRow - 1];
        actor_look_select_actor_target(gActorLookTarget, originJoint, basisJoint, gDebugActorIndex,
                                       limits->yawMargin + limits->maxYaw, alpha, &range, smooth, lock, track, blend);
        gActorLookTarget[1] += yOffset;
    }
    actor_look_update_joint(originJoint, basisJoint, gActorLookTarget, gDebugActorIndex, limitRow, rateRow,
                            gActorLookSlot, style, smooth, snap, 0, hold, blend);
    gActorLookSlot++;
}
void actor_look_direction_angles(f32 *, f32 *, f32, f32, f32, s32);

s32 actor_look_accept_target(s32 actorIndex, s32 originJoint, s32 basisJoint, f32 pointX, f32 pointY,
                             f32 pointZ, f32 *output, f32 yawRange, s32 bypass, s32 axisMode) {
    f32 (*first)[4];
    f32 (*second)[4];
    f32 delta[3];
    f32 basis[3];
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    f32 elevation;
    Actor *record;

    if (bypass != 0) {
        output[0] = pointX;
        output[1] = pointY;
        output[2] = pointZ;
        return 1;
    }
    record = &gActors[actorIndex];
    if (record->jointMatrices == NULL) {
        return 0;
    }
    first = record->jointMatrices[originJoint];
    second = record->jointMatrices[basisJoint];
    first[0][3] = second[0][3] = second[1][3] = second[2][3] = 0.0f;
    first[1][3] = first[2][3] = 0.0f;
    first[3][3] = second[3][3] = 1.0f;
    basis[0] = first[1][0];
    basis[1] = first[1][1];
    basis[2] = first[1][2];
    delta[0] = pointX - first[3][0];
    delta[1] = pointY - first[3][1];
    delta[2] = pointZ - first[3][2];
    x = delta[0] * second[0][0] + delta[1] * second[0][1] + delta[2] * second[0][2];
    y = delta[0] * second[1][0] + delta[1] * second[1][1] + delta[2] * second[1][2];
    z = delta[0] * second[2][0] + delta[1] * second[2][1] + delta[2] * second[2][2];
    actor_look_direction_angles(&angle, &elevation, x, y, z, axisMode);
    if (angle < yawRange && -yawRange < angle) {
        output[0] = pointX;
        output[1] = pointY;
        output[2] = pointZ;
        return 1;
    }
    return 0;
}

s32 actor_look_apply_override(s32 actorIndex, f32 *output) {
    Actor *actor;
    f32 dx;
    f32 dz;
    s32 mode;

    actor = &gActors[actorIndex];
    mode = actor->lookAndAnimationFlags & 7;
    if (mode == 1) {
        output[0] = gCameras->position.x;
        output[1] = gCameras->position.y;
        output[2] = gCameras->position.z;
        return 1;
    }
    if (mode == 2) {
        if (actor->drawType == 4) {
            dx = actor->x_position - (f32)gActorLookScriptPoint[0];
            dz = actor->z_position - (f32)gActorLookScriptPoint[2];
            if (62500.0f < ((dx * dx) + (dz * dz))) {
                return 1;
            }
        }
        output[0] = (f32)gActorLookScriptPoint[0];
        output[1] = (f32)gActorLookScriptPoint[1];
        output[2] = (f32)gActorLookScriptPoint[2];
        return 1;
    }
    if (mode == 3) {
        return 1;
    }
    return 0;
}
/* Lists 10 and 19 through 23 use the creature draw callbacks in game_1A20A0.c.
 * Their CreatureFlockMember has x, y and z at 0x98, 0x9C and 0xA0. */
typedef struct Game64120Node {
    EffectLink link;
    u8 unk_0C[0x8C];
    Vec3f unk_98;
} Game64120Node;

ActorAttachment *attachment_find_by_id(s32, Actor *);
s32 actor_look_find_candidate(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);
void actor_look_target_index_noop(Actor *, s32);
void *actor_find_by_id(u8);

/*
 * This unit's .data section, 0x80084380-0x80084409 plus end-of-object padding to 0x80084410:
 * the 24 animation-id lists actor_look_check_suppression selects by group (u16 arrays in this unit's
 * .rodata, gActorLookAnimationCounts holds their lengths), the eight-word initializer actor_look_select_target copies
 * into its frame, the ring index actor_look_select_target keeps, and the motion offsets actor_joint_scale_model_22
 * selects by gActorLookSlot.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
const u16 *gActorLookAnimationLists[] = {
    gActorLookAnimationsGroup0, gActorLookAnimationsGroup1, gActorLookAnimationsGroup2, gActorLookAnimationsGroup3,
        gActorLookAnimationsGroup4, gActorLookAnimationsGroup5, gActorLookAnimationsGroup6, gActorLookAnimationsGroup7,
    gActorLookAnimationsGroup8, gActorLookAnimationsGroup9, gActorLookAnimationsGroup10,
        gActorLookAnimationsGroup11, gActorLookAnimationsGroup12, gActorLookAnimationsGroup13,
        gActorLookAnimationsGroup14, gActorLookAnimationsGroup15,
    gActorLookAnimationsGroup16, gActorLookAnimationsGroup17, gActorLookAnimationsGroup18,
        gActorLookAnimationsGroup19, gActorLookAnimationsGroup20, gActorLookAnimationsGroup21,
        gActorLookAnimationsGroup22, gActorLookAnimationsGroup23,
};

void actor_look_select_target(f32 *output, s32 originJoint, s32 basisJoint, s32 ownerIndex, f32 yawRange,
                              s32 preferredType, s32 axisMode) {
    static u32 sIndex = 0;
    Actor *record;
    s32 result;
    s16 height;
    s32 state;
    u32 i;
    f32 radius;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 x;
    u32 bestIndex;
    f32 best;
    f32 y;
    f32 z;

    output[0] = -99999.0f;
    output[1] = -99999.0f;
    output[2] = -99999.0f;
    gActorLookForwardPoint[0] = -99999.0f;
    gActorLookForwardPoint[1] = -99999.0f;
    gActorLookForwardPoint[2] = -99999.0f;
    if (gCutsceneState[0] == 1 || gCutsceneState[1] == 1) {
        return;
    }
    record = &gActors[ownerIndex];
    if (gActors[ownerIndex].camera != NULL && gActors[ownerIndex].camera->movementMode == 0x100 &&
        gActors[ownerIndex].camera->aiming != 0) {
        Vec3f lockPos;

        lockPos = ((struct Game64120Link *)gActors[ownerIndex].camera)->unk_740;
        output[0] = lockPos.x;
        output[1] = lockPos.y;
        output[2] = lockPos.z;
        return;
    }
    if (actor_look_apply_override(ownerIndex, output) != 0) {
        return;
    }
    if (ownerIndex == 0 && gActors[ownerIndex].animationId.uh == 0x81) {
        ActorAttachment *actor;
        AttachedModel *inner;
        struct Game71240TransformSource *source;
        Vec3f target;
        Actor *model;

        if ((actor = attachment_find_by_id(0x1F, record)) != NULL && (inner = actor->model) != NULL &&
            inner->matricesReady != 0 && (source = (struct Game71240TransformSource *)inner->matrices[gFrameBufferIndex]) != NULL &&
            (model = actor_find_by_id(actor->actorId)) != NULL) {
            if (model->drawType == 5) {
                target.x = model->x_position;
                target.y = model->y_position;
                target.z = model->z_position;
            } else {
                matrix_fixed_get_translation(&target, source);
            }
            if (actor_look_accept_target(ownerIndex, originJoint, basisJoint, target.x, target.y, target.z,
                                         output, yawRange, 0, axisMode) != 0) {
                return;
            }
        }
    }
    height = gActors[ownerIndex].x_position;
    state = 0;
    best = 1600000000.0f;
    result = actor_look_find_candidate(output, originJoint, basisJoint, ownerIndex, yawRange, preferredType,
                                       &best, 0, 0, 0, axisMode);
    if (result != 0 && best != 1600000000.0f) {
        state = 1;
    }
    if (sIndex >= gTargetPointCount) {
        sIndex = 0;
    }
    if (gTargetPointCount != 0) {
        i = sIndex;
        bestIndex = -1;
        do {
            if (height < gTargetPoints[i].maxX && gTargetPoints[i].minX < height && gTargetPoints[i].flags == 0) {
                radius = gTargetPoints[i].radiusSquared;
                x = gTargetPoints[i].x;
                y = gTargetPoints[i].y;
                z = gTargetPoints[i].z;
                // RULE-EXCEPTION: in-place update, the ROM squares dz and dy in their own registers (0x15037D74 mul.s
                // $fv0,$fv0,$fv0; 0x15037F48 likewise in the node loop); dx * dx + dz * dz + dy * dy scores 5139.
                dz = gActors[ownerIndex].z_position - z;
                dz *= dz;
                dy = gActors[ownerIndex].y_position - y;
                dy *= dy;
                dx = height - x;
                dist = dx * dx + dz + dy;
                if (dist < radius && dist < best &&
                    actor_look_accept_target(ownerIndex, originJoint, basisJoint, x, y + 50.0f, z, output,
                                             yawRange, 0, axisMode) != 0) {
                    bestIndex = i;
                    best = dist;
                }
            }
            i++;
            if (i == gTargetPointCount) {
                i = 0;
            }
        } while (i != sIndex);
        if (bestIndex != -1) {
            sIndex = bestIndex;
            state = 2;
        }
    }
    {
        f32 point[3];
        f32 range;
        s32 types[8] = { 10, 21, 22, 23, 19, 20, 25, 72 };
        s32 group;
        s32 slot;
        EffectLink *node;
        s32 found;
        s32 type;

        for (group = 0; group < 2; group++) {
            for (slot = 0; slot < 8; slot++) {
                type = types[slot];
                for (node = gEffectLists[group][type]; node != NULL; node = node->next) {
                    if (type == 25 || type == 72) {
                        // RULE-EXCEPTION: frame, the ROM has a declaring block with a one-word local here (move $v0,$zero
                        // stays above the bnez at 0x15037ED0, and 0x15037EFC is b with a nop in its delay slot). Casting
                        // node instead gives frame 0x148 (score 795); other one-word locals give the same bytes.
                        ModelEffect *effect = (ModelEffect *)node;

                        if (effect->modelIndex == 0) {
                            range = 250000.0f;
                            found = 1;
                            point[0] = effect->position.x;
                            point[1] = effect->position.y;
                            point[2] = effect->position.z;
                        } else {
                            found = 0;
                        }
                    } else {
                        range = 250000.0f;
                        found = 1;
                        point[0] = ((Game64120Node *)node)->unk_98.x;
                        point[1] = ((Game64120Node *)node)->unk_98.y;
                        point[2] = ((Game64120Node *)node)->unk_98.z;
                    }
                    if (found != 0) {
                        z = point[2];
                        y = point[1];
                        x = point[0];
                        dz = gActors[ownerIndex].z_position - z;
                        dz *= dz;
                        dy = gActors[ownerIndex].y_position - y;
                        dy *= dy;
                        dx = height - x;
                        dist = dx * dx + dz + dy;
                        if (dist < range && dist < best &&
                            actor_look_accept_target(ownerIndex, originJoint, basisJoint, x, y, z, output,
                                                     yawRange, 0, axisMode) != 0) {
                            state = 3;
                            best = dist;
                        }
                    }
                }
            }
        }
    }
    if (state == 1) {
        actor_look_target_index_noop(record, result - 1);
    } else if (state == 2) {
        if (gTargetPoints[bestIndex].unk_12 != 0) {
            actor_look_target_index_noop(record, gTargetPoints[bestIndex].unk_12 - 1);
        }
    } else if (state == 3) {
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
        // here, so its wording and position are a guess; any other test the compiler deletes after the state 2 arm
        // gives the same bytes. Without it 0x15038074, a branch to the next instruction, disappears (score 430).
        // The ROM sets state to 3 (0x15037FD8 addiu $s7,$zero,3) and never tests for it, so a state 3 arm did exist.
    }
}
s32 actor_look_accept_target(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);

s32 actor_look_find_candidate(f32 *output, s32 originJoint, s32 basisJoint, s32 ownerIndex, f32 yawRange,
                              s32 preferredType, f32 *bestDistance, s32 bypass, s32 playersOnly,
                              s32 extendRange, s32 axisMode) {
    s32 index;
    f32 distance;
    f32 dx;
    f32 dz;
    f32 dy;
    s32 found;
    f32 radius;
    s32 type;
    s32 ownerLink;
    s32 includeSameType;
    s32 excludedType;

    found = -1;
    includeSameType = 1;
    excludedType = -1;
    if (gCutsceneState[0] == 1 || gCutsceneState[1] == 1) {
        output[0] = -99999.0f;
        output[1] = -99999.0f;
        output[2] = -99999.0f;
        return 0;
    }
    // RULE-EXCEPTION: once-used hoisted value, the reference computes ownerIndex + 1 before the loop and keeps it in its own home (0x1503815C addiu $t8,$s1,0x1; 0x15038168 sw $t8,0x5C($sp); 0x15038214 lw $t7,0x5C($sp)); comparing with ownerIndex + 1 in the loop scores 2113 with frame 0x78, an unused declaration in its place 1900
    ownerLink = ownerIndex + 1;
    type = gActors[ownerIndex].id;
    if (type == 5 || type == 0xAD || type == 0xAE || type == 0xAF) {
        includeSameType = 0;
    }
    if (type == 0x2D) {
        excludedType = 0x2C;
    }
    if (extendRange == 0) {
        radius = gActors[ownerIndex].sightRange * 8;
        // RULE-EXCEPTION: in-place update, the reference squares the converted radius in its own register (0x150381B8 mul.s $ft4,$ft4,$ft4); (f32)(r * 8) * (f32)(r * 8) scores 25
        radius *= radius;
    } else {
        radius = 1600000000.0f;
    }
    for (index = 0; index != 25; index++) {
        if (gActors[index].interaction_state == 0) {
            continue;
        }
        if (gActors[index].id == 0xFF) {
            continue;
        }
        if (index == ownerIndex) {
            continue;
        }
        if (ownerLink == gActors[index].parentIndexPlusOne) {
            continue;
        }
        if (gActors[ownerIndex].parentIndexPlusOne == index + 1) {
            continue;
        }
        if (includeSameType == 0 && type == gActors[index].id) {
            continue;
        }
        if (excludedType == gActors[index].id) {
            continue;
        }
        if ((playersOnly != 0 ||
             (gActors[ownerIndex].lookAndAnimationFlags & 7) == 4) && gActors[index].playerIndex == 0xFF) {
            continue;
        }
        if ((gActors[ownerIndex].lookAndAnimationFlags & 7) == 5 && gActors[index].playerIndex != 0xFF) {
            continue;
        }
        dx = gActors[ownerIndex].x_position - gActors[index].x_position;
        dz = gActors[ownerIndex].z_position - gActors[index].z_position;
        dy = gActors[ownerIndex].y_position - gActors[index].y_position;
        // RULE-EXCEPTION: in-place update, the reference squares dx, dz and dy in their own registers (0x150382C8 mul.s $fv0,$fv0,$fv0); dx * dx + dz * dz + dy * dy scores 130
        dx *= dx;
        dz *= dz;
        dy *= dy;
        distance = dx + dz + dy;
        if (index == gActors[ownerIndex].scriptTarget && (gActors[ownerIndex].moveMode == 1 ||
             gActors[ownerIndex].moveMode == 0xC)) {
            distance = 0.0f;
        }
        if ((distance < radius && distance < *bestDistance) || preferredType == gActors[index].id) {
            if (actor_look_accept_target(ownerIndex, originJoint, basisJoint, gActors[index].boxFrontX,
                                         gActors[index].boxTopY, gActors[index].boxFrontZ, output, yawRange,
                                         bypass, axisMode) != 0) {
                *bestDistance = distance;
                found = index;
                if (preferredType == gActors[index].id) {
                    break;
                }
            }
        }
    }
    if (found != -1) {
        return gActors[found].unk_13B + 1;
    }
    output[0] = -99999.0f;
    output[1] = -99999.0f;
    output[2] = -99999.0f;
    return 0;
}
/* Call context: math_atan2: unique active project prototype */
f32 math_atan2(f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void actor_look_direction_angles(f32 *yaw, f32 *pitch, f32 x, f32 y, f32 z, s32 axisMode) {
    f32 var_fv0;
    f32 factor;

    switch (axisMode) {                                 /* irregular */
    case 0:
        *yaw = math_atan2(x, z);
        var_fv0 = math_atan2(y, sqrtf((x * x) + (z * z)));
        *pitch = var_fv0;
        break;
    case 1:
        *yaw = math_atan2(-z, x);
        var_fv0 = math_atan2(y, sqrtf((x * x) + (z * z)));
        *pitch = var_fv0;
        break;
    case 2:
        *yaw = math_atan2(z, -x);
        var_fv0 = math_atan2(y, sqrtf((x * x) + (z * z)));
        *pitch = var_fv0;
        break;
    case 3:
        *yaw = math_atan2(z, -y);
        var_fv0 = math_atan2(-x, sqrtf((y * y) + (z * z)));
        *pitch = var_fv0;
        break;
    }
    factor = 57.295776f;
    *yaw *= factor;
    *pitch *= factor;
    var_fv0 = *yaw;
    if (var_fv0 > 180.0f) {
        *yaw = var_fv0 - 360.0f;
    }
    var_fv0 = *pitch;
    if (var_fv0 > 180.0f) {
        *pitch = var_fv0 - 360.0f;
    }
}


void bcopy(void *, void *, s32);
s32 cutscene_get_actor_look(f32 *, f32 *, f32 *, f32 *, s32, s32);
void actor_look_clamp_angles(s32, f32 *, f32 *, f32 *, f32 *, f32, f32, s32, s32);
void quaternion_align_sign(void *, void *);
void quaternion_from_matrix(f32 matrix[4][4], f32 *result);
void quaternion_slerp(f32 *q0, f32 *q1, f32 t, f32 *out);
void quaternion_to_matrix(f32 *q, f32 m[4][4]);
void matrix_multiply(void *, void *, void *);
void matrix_rotate(void *, f32, f32, f32);

f32 fabsf(f32);
#pragma intrinsic(fabsf)

void actor_look_update_joint(s32 originJoint, s32 basisJoint, f32 *targetPoint, s32 actorIndex, s32 limitRow,
                             s32 rateRow, s32 slot, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                             s32 axisMode) {
    f32 (*m0)[4];
    f32 (*m1)[4];
    f32 result[4][4];
    f32 scale[3];
    f32 dir[3];
    f32 x;
    f32 y;
    f32 z;
    f32 yaw;
    f32 pitch;
    f32 roll;
    f32 rotB[4][4];
    f32 rotA[4][4];
    f32 rotC[4][4];
    f32 up[3];
    f32 origYaw;
    f32 origPitch;
    f32 clampYaw;
    f32 clampPitch;
    s32 step;
    Camera *target;
    s32 found;
    Actor *record;
    s32 fade;
    s32 blendMode;
    f32 factor;
    f32 rateX;
    f32 rateY;
    f32 limitX;
    f32 limitY;
    s32 unset;
    s32 flag;
    f32 foundAngles[2];
    f32 totalYaw;
    f32 totalPitch;
    // RULE-EXCEPTION: frame-only pointer local (ruling of 2026-12-25): the ROM frame of 0x268 holds one more
    // local word that no instruction touches, so its name and type are a guess and another used one-word local also fits;
    // without it the frame is 0x260 (score 2301).
    const ActorLookTurnRate *rate;
    ActorLookState *block;
    f32 quatB[4];
    f32 quatA[4];
    f32 quatC[4];

    record = &gActors[actorIndex];
    block = record->lookJoints;
    if (block == NULL) {
        return;
    }
    yaw = 0.0f;
    pitch = 0.0f;
    roll = 0.0f;
    if (gActorLookSlot == 0) {
        record->lookYaw = 0;
    }
    found = cutscene_get_actor_look(&yaw, &pitch, &roll, targetPoint, actorIndex, 0);
    if (found) {
        foundAngles[0] = yaw;
        foundAngles[1] = pitch;
    }
    blendMode = 0;
    gActorLookAnglesReady = 0;
    // RULE-EXCEPTION: integer zeros for floats (ruling of 2026-12-25): the ROM makes a separate zero for each of
    // these (0x150386E0 and 0x150386E4 mtc1 $zero) although $f18 already holds 0.0f; with 0.0f the score is 3825.
    clampPitch = 0;
    clampYaw = 0;
    if (targetPoint[0] == -99999.0f && targetPoint[1] == -99999.0f && targetPoint[2] == -99999.0f) {
        unset = 1;
    } else {
        unset = 0;
    }
    if (unset && !found && block->field30[slot] == 0) {
        block->yawSpeed[slot] = 0.0f;
        block->pitchSpeed[slot] = 0.0f;
        block->field33[slot] = 10;
        block->yaw[slot] = -99999.0f;
        block->pitch[slot] = -99999.0f;
        block->field3A[slot] = 0;
        block->field40[slot] = 0;
        return;
    }
    flag = record->poseFlags & 4;
    if (!found && flag) {
        if (block->field36[slot] == 0) {
            block->field33[slot] = 10;
        }
        if (block->field33[slot] == 0) {
            block->yawSpeed[slot] = 0.0f;
            block->pitchSpeed[slot] = 0.0f;
            block->yaw[slot] = -99999.0f;
            block->pitch[slot] = -99999.0f;
            block->field3A[slot] = 0;
            block->field40[slot] = 0;
            return;
        }
    }
    fade = 0;
    block->field36[slot] = flag;
    if (block->field33[slot] < 2) {
        if (block->field30[slot] > 0) {
            if (gPaused == 0 && gFrameTimeDivisor == 0) {
                block->field30[slot]--;
            }
            if (block->field30[slot] == 0) {
                fade = 1;
            }
        }
    }
    if (!unset && block->field30[slot] && block->field30[slot] < 10) {
        block->field33[slot] = (10 - block->field30[slot]) * 10 / 10.0f;
        block->field30[slot] = 0;
    }
    up[1] = 0.0f;
    switch (axisMode) {
    case 0:
        up[0] = 0.0f;
        up[2] = 1.0f;
        break;
    case 1:
        up[2] = 0.0f;
        up[0] = 1.0f;
        break;
    case 2:
        up[2] = 0.0f;
        up[0] = -1.0f;
        break;
    case 3:
        up[0] = 0.0f;
        up[2] = 0.0f;
        up[1] = -1.0f;
        break;
    }
    m0 = record->jointMatrices[originJoint];
    m1 = record->jointMatrices[basisJoint];
    m1[0][3] = m1[1][3] = m1[2][3] = 0.0f;
    m0[0][3] = m0[1][3] = m0[2][3] = 0.0f;
    m1[3][3] = 1.0f;
    m0[3][3] = 1.0f;
    if (!found) {
        dir[0] = up[0] * m0[0][0] + up[1] * m0[1][0] + up[2] * m0[2][0];
        dir[1] = up[0] * m0[0][1] + up[1] * m0[1][1] + up[2] * m0[2][1];
        dir[2] = up[0] * m0[0][2] + up[1] * m0[1][2] + up[2] * m0[2][2];
        x = dir[0] * m1[0][0] + dir[1] * m1[0][1] + dir[2] * m1[0][2];
        y = dir[0] * m1[1][0] + dir[1] * m1[1][1] + dir[2] * m1[1][2];
        z = dir[0] * m1[2][0] + dir[1] * m1[2][1] + dir[2] * m1[2][2];
        actor_look_direction_angles(&yaw, &pitch, x, y, z, axisMode);
    }
    if (yaw > 180.0f) {
        yaw -= 360.0f;
    }
    if (pitch > 180.0f) {
        pitch -= 360.0f;
    }
    if (block->yaw[slot] == -99999.0f) {
        block->yaw[slot] = yaw;
        block->pitch[slot] = pitch;
        block->yawSpeed[slot] = 0.0f;
        block->pitchSpeed[slot] = 0.0f;
    }
    if (gActorLookSlot == 0) {
        record->lookYaw = (s32)(yaw * 0.7111111f);
    }
    origYaw = yaw;
    origPitch = pitch;
    if ((fade && !found) || gLevelStartKind != 0) {
        actor_look_clamp_angles(limitRow, &yaw, &pitch, &clampYaw, &clampPitch, origYaw, origPitch, actorIndex, slot);
        block->yawSpeed[slot] = 0.0f;
        block->pitchSpeed[slot] = 0.0f;
        // RULE-EXCEPTION: compiler-deleted dead store (ruling of 2026-12-25): second[slot] = pitch is overwritten
        // below and leaves nothing in the ROM; the ROM does keep the equally dead first[slot] = yaw at 0x15038CF8, which
        // 0x15038D04 overwrites. Without the second[] store the first[] store disappears too (score 9317).
        block->yaw[slot] = yaw;
        block->pitch[slot] = pitch;
        block->field33[slot] = 10;
        block->yaw[slot] = -99999.0f;
        block->pitch[slot] = -99999.0f;
        return;
    }
    dir[0] = targetPoint[0] - m0[3][0];
    dir[1] = targetPoint[1] - m0[3][1];
    dir[2] = targetPoint[2] - m0[3][2];
    if (!unset || found) {
        if (!found) {
            x = dir[0] * m1[0][0] + dir[1] * m1[0][1] + dir[2] * m1[0][2];
            y = dir[0] * m1[1][0] + dir[1] * m1[1][1] + dir[2] * m1[1][2];
            z = dir[0] * m1[2][0] + dir[1] * m1[2][1] + dir[2] * m1[2][2];
            actor_look_direction_angles(&yaw, &pitch, x, y, z, axisMode);
            if (yaw > 0.0f) {
                yaw -= arg10;
            } else if (yaw < 0.0f) {
                yaw += arg10;
            }
        } else {
            gActorLookAnglesReady = 1;
            gActorLookYaw = yaw;
            gActorLookPitch = pitch;
        }
        target = gActors[gDebugActorIndex].camera;
        if (target != NULL && target->movementMode == 0x100 && (yaw > 100.0f || yaw < -100.0f)) {
            dir[0] = -dir[0];
            dir[1] = 20.0f - dir[1];
            dir[2] = -dir[2];
            x = dir[0] * m1[0][0] + dir[1] * m1[0][1] + dir[2] * m1[0][2];
            y = dir[0] * m1[1][0] + dir[1] * m1[1][1] + dir[2] * m1[1][2];
            z = dir[0] * m1[2][0] + dir[1] * m1[2][1] + dir[2] * m1[2][2];
            actor_look_direction_angles(&yaw, &pitch, x, y, z, axisMode);
        }
        gActorLookForwardPoint[0] = m0[3][0] + dir[0] * 100.0f;
        gActorLookForwardPoint[1] = m0[3][1] + dir[1] * 100.0f;
        gActorLookForwardPoint[2] = m0[3][2] + dir[2] * 100.0f;
        if (arg8 == 0) {
            actor_look_clamp_angles(limitRow, &yaw, &pitch, &clampYaw, &clampPitch, origYaw, origPitch,
                                    actorIndex, slot);
        }
    } else {
        yaw = origYaw;
        pitch = origPitch;
    }
    if (gPaused == 0 && gFrameTimeDivisor == 0) {
        f32 deltaYaw;
        f32 deltaPitch;

        rate = &gActorLookTurnRates[rateRow];
        rateX = rate->yawBlend;
        rateY = rate->pitchBlend;
        limitX = rate->yawStep;
        limitY = rate->pitchStep;
        if (gCutsceneState[0] == 1) {
            rateY = rateX = 1.0f;
            limitY = limitX = 5.0f;
        }
        if (block->field33[slot] > 0) {
            blendMode = 2;
            factor = 10 - block->field33[slot];
            factor /= 10.0f;
            if (!flag) {
                factor = 1.0f - factor;
            }
        } else if (block->field30[slot] && block->field30[slot] < 10) {
            blendMode = 1;
            factor = 10 - block->field30[slot];
            factor /= 10.0f;
        } else {
            // RULE-EXCEPTION: compiler-deleted same-value store (ruling of 2026-12-25): blendMode is already 0 here
            // and the ROM shows no store; without this arm the score is 5347.
            blendMode = 0;
        }
        if (blendMode == 1) {
            rateX += (1.0f - rateX) * factor;
            rateY += (1.0f - rateY) * factor;
        }
        if (arg8 != 0) {
            if (yaw > 90.0f && block->yaw[slot] < -90.0f) {
                block->yaw[slot] += 360.0f;
            } else if (yaw < -90.0f && block->yaw[slot] > 90.0f) {
                block->yaw[slot] -= 360.0f;
            }
        }
        deltaYaw = (yaw - block->yaw[slot]) * rateX;
        deltaPitch = (pitch - block->pitch[slot]) * rateY;
        if (blendMode) {
            yaw = block->yaw[slot] + deltaYaw;
            pitch = block->pitch[slot] + deltaPitch;
        } else {
            if (fabsf(deltaYaw) < fabsf(block->yawSpeed[slot]) + limitX) {
                block->yawSpeed[slot] = deltaYaw;
            } else {
                block->yawSpeed[slot] += limitX * (deltaYaw < 0 ? -1 : 1);
            }
            if (fabsf(deltaPitch) < fabsf(block->pitchSpeed[slot]) + limitY) {
                block->pitchSpeed[slot] = deltaPitch;
            } else {
                block->pitchSpeed[slot] += limitY * (deltaPitch < 0 ? -1 : 1);
            }
            yaw = block->yaw[slot] + block->yawSpeed[slot];
            pitch = block->pitch[slot] + block->pitchSpeed[slot];
        }
        if (arg8 == 0) {
            actor_look_clamp_angles(limitRow, &yaw, &pitch, NULL, NULL, origYaw, origPitch, actorIndex, slot);
        }
    } else {
        yaw = block->yaw[slot];
        pitch = block->pitch[slot];
    }
    if (!(arg7 & 1)) {
        yaw = origYaw;
    }
    if (!(arg7 & 2)) {
        pitch = origPitch;
    }
    if (found) {
        blendMode = 0;
        yaw = foundAngles[0];
        pitch = foundAngles[1];
    }
    if (gActorLookSlot == 0) {
        record->lookYaw = (s32)(yaw * 0.7111111f);
    }
    totalYaw = block->field3A[slot] + yaw;
    totalPitch = block->field40[slot] + pitch;
    switch (axisMode) {
    case 0:
        matrix_rotate(rotA, 0.0f, 0.0f, roll);
        matrix_rotate(rotC, -totalPitch, totalYaw, 0.0f);
        break;
    case 2:
        matrix_rotate(rotA, 0.0f, 0.0f, -totalPitch);
        matrix_rotate(rotC, roll, totalYaw, 0.0f);
        break;
    case 1:
        matrix_rotate(rotA, 0.0f, 0.0f, totalPitch);
        matrix_rotate(rotC, roll, totalYaw, 0.0f);
        break;
    case 3:
        matrix_rotate(rotA, 0.0f, 0.0f, -totalPitch);
        matrix_rotate(rotC, -totalYaw, roll, 0.0f);
        break;
    }
    matrix_multiply(rotA, rotC, rotB);
    matrix_multiply(rotB, m1, result);
    result[3][0] = m0[3][0];
    result[3][1] = m0[3][1];
    result[3][2] = m0[3][2];
    if (blendMode) {
        s32 i;
        s32 j;
        f32 inv;

        bcopy(m0, rotA, 0x40);
        bcopy(result, rotC, 0x40);
        for (i = 0; i < 3; i++) {
            scale[i] = sqrtf(m0[i][0] * m0[i][0] + m0[i][1] * m0[i][1] + m0[i][2] * m0[i][2]);
            inv = 1.0f / scale[i];
            for (j = 0; j < 3; j++) {
                rotA[j][i] = m0[j][i] * inv;
            }
            inv = 1.0f / sqrtf(result[i][0] * result[i][0] + result[i][1] * result[i][1] +
                               result[i][2] * result[i][2]);
            for (j = 0; j < 3; j++) {
                rotC[j][i] = result[j][i] * inv;
            }
        }
        quaternion_from_matrix(rotC, quatB);
        quaternion_from_matrix(rotA, quatA);
        quaternion_align_sign(quatB, quatA);
        quaternion_slerp(quatB, quatA, factor, quatC);
        quaternion_to_matrix(quatC, result);
    } else {
        scale[0] = 1.0f;
        scale[1] = 1.0f;
        scale[2] = 1.0f;
    }
    if (arg9 != 0) {
        matrix_multiply(rotB, m0, rotA);
        bcopy(rotA, m0, 0x40);
    } else {
        bcopy(result, m0, 0x40);
        if (blendMode) {
            if (scale[0] != 1.0f) {
                m0[0][0] *= scale[0];
                m0[1][0] *= scale[0];
                m0[2][0] *= scale[0];
            }
            if (scale[1] != 1.0f) {
                m0[0][1] *= scale[1];
                m0[1][1] *= scale[1];
                m0[2][1] *= scale[1];
            }
            if (scale[2] != 1.0f) {
                m0[0][2] *= scale[2];
                m0[1][2] *= scale[2];
                m0[2][2] *= scale[2];
            }
        }
    }
    block->yaw[slot] = yaw;
    block->pitch[slot] = pitch;
    if (gPaused == 0 && gFrameTimeDivisor == 0 && block->field33[slot] > 0) {
        block->field33[slot]--;
    }
    if (!unset) {
        block->field30[slot] = 40;
    }
    step = gFrameTicks * 10;
    if (step < (block->field3A[slot] < 0 ? -block->field3A[slot] : block->field3A[slot])) {
        block->field3A[slot] -= step * (block->field3A[slot] < 0 ? -1 : 1);
    } else {
        block->field3A[slot] = 0;
    }
    if (step < (block->field40[slot] < 0 ? -block->field40[slot] : block->field40[slot])) {
        block->field40[slot] -= step * (block->field40[slot] < 0 ? -1 : 1);
    } else {
        block->field40[slot] = 0;
    }
}

const ActorLookLimits *actor_look_get_limits(s32 actorIndex, s32 row) {
    return &gActorLookLimits[row];
}

void actor_look_clamp_default(f32 *yaw, f32 *pitch, f32 *rawYaw, f32 *rawPitch, f32 previousYaw,
                              f32 previousPitch, s32 actorIndex) {
    const ActorLookLimits *limits;
    Camera *camera;

    camera = *(Camera **)((u8 *)&gActorCameraField + actorIndex * 0x32C);
    limits = actor_look_get_limits(actorIndex, 0);
    if ((camera != NULL) && (camera->movementMode != 0x100)) {
        if (((limits->maxYaw + limits->yawMargin) < *yaw) || (*yaw < (limits->minYaw - limits->yawMargin))) {
            *yaw = previousYaw;
            *pitch = previousPitch;
            if (rawYaw != NULL) {
                *rawYaw = *yaw;
                *rawPitch = *pitch;
            }
        } else {
            if (rawYaw != NULL) {
                *rawYaw = *yaw;
                *rawPitch = *pitch;
            }
            *yaw = (*yaw < limits->minYaw) ? limits->minYaw : ((limits->maxYaw < *yaw) ? limits->maxYaw : *yaw);
            if (((limits->maxPitch + limits->pitchMargin) < *pitch) ||
                (*pitch < (limits->minPitch - limits->pitchMargin))) {
                *pitch = previousPitch;
            } else {
                *pitch = (*pitch < limits->minPitch) ? limits->minPitch : ((limits->maxPitch <
                    *pitch) ? limits->maxPitch : *pitch);
            }
        }
    } else {
        *yaw = (*yaw < limits->minYaw) ? limits->minYaw : ((limits->maxYaw < *yaw) ? limits->maxYaw : *yaw);
        *pitch = (*pitch < limits->minPitch) ? limits->minPitch : ((limits->maxPitch <
            *pitch) ? limits->maxPitch : *pitch);
    }
}
typedef struct ActorLookControlView {
    s32 kind;
    u8 type;
    u8 pad05[0x37];
    f32 xzVelocity;
    u8 pad40[0x44];
    u16 animation;
    u8 pad86[0x27];
    u8 inWater;
    u8 padAE[0x11C];
    u8 health;
    u8 pad1CB[0x130];
    u8 flags2FB;
    u8 pad2FC[0x20];
    u8 *extra31C;
    u8 pad320[4];
    ActorLookState *block324;
} ActorLookControlView;

void actor_look_check_suppression(ActorLookControlView *object) {
    ActorLookState *block;
    s32 type;
    s32 group;
    s32 count;
    s32 index;
    const u16 *animations;

    block = object->block324;
    if (block != 0) {
        type = object->type;
        if (((type == 0x53) && (object->animation == 0x15)) ||
            (gLevelStartKind != 0)) {
            for (index = 0; index < 3; index++) {
                block->field30[index] = 0x28;
                block->field33[index] = 0;
                block->field36[index] = 4;
            }
        }
        group = gActorLookGroupsByType[type];
        if (group != 0) {
            group--;
            animations = gActorLookAnimationLists[group];
            count = gActorLookAnimationCounts[group];
            for (index = 0; index < count; index++) {
                if (object->animation == animations[index]) {
                    object->flags2FB |= 4;
                    return;
                }
            }
            if (object->kind == 1) {
                if ((object->health == 0) ||
                    ((object->inWater != 0) && (object->xzVelocity < 5.0f)) ||
                    (object->extra31C[0x197] != 0) ||
                    (object->xzVelocity > 20.0f)) {
                    object->flags2FB |= 4;
                }
            } else if (object->health == 0) {
                object->flags2FB |= 4;
            }
        }
    }
}
void actor_look_clamp_default(f32 *, f32 *, f32 *, f32 *, f32, f32, s32);

void actor_look_clamp_angles(s32 row, f32 *yaw, f32 *pitch, f32 *rawYaw, f32 *rawPitch, f32 previousYaw,
                             f32 previousPitch, s32 actorIndex, s32 slot) {
    const ActorLookLimits *limits;

    if (row == 0) {
        actor_look_clamp_default(yaw, pitch, rawYaw, rawPitch, previousYaw, previousPitch, actorIndex);
        return;
    }
    limits = actor_look_get_limits(actorIndex, row);
    if (((limits->maxYaw + limits->yawMargin) < *yaw) || (*yaw < (limits->minYaw - limits->yawMargin))) {
        *yaw = previousYaw;
        *pitch = previousPitch;
        if (rawYaw != NULL) {
            *rawYaw = *yaw;
            *rawPitch = *pitch;
        }
    } else {
        if (rawYaw != NULL) {
            *rawYaw = *yaw;
            *rawPitch = *pitch;
        }
        *yaw = (*yaw < limits->minYaw) ? limits->minYaw : ((limits->maxYaw < *yaw) ? limits->maxYaw : *yaw);
        if (((limits->maxPitch + limits->pitchMargin) < *pitch) ||
            (*pitch < (limits->minPitch - limits->pitchMargin))) {
            *pitch = previousPitch;
        } else {
            *pitch = (*pitch < limits->minPitch) ? limits->minPitch : ((limits->maxPitch <
                *pitch) ? limits->maxPitch : *pitch);
        }
    }
}
s32 model_load_bank11_defaults(s32 arg0, void *arg1);
void actor_get_size(void *, s16 *, s16 *, s16 *);

void actor_update_model_box_points(Actor *actor) {
    f32 inv;
    f32 (*v)[4][4];
    f32 x;
    f32 y;
    f32 z;
    f32 m;
    f32 ax;
    f32 ay;
    f32 az;
    f32 len;
    f32 bx;
    f32 by;
    f32 bz;
    f32 k;
    s16 h;
    s16 u1;
    s16 u2;
    s32 height;

    if (actor->id == 0xFF) {
        return;
    }
    if (actor->jointMatrices != NULL && gModelDescriptors[actor->id] != NULL) {
        if (model_load_bank11_defaults(actor->id, NULL) != 0) {
            return;
        }
        // RULE-EXCEPTION: in-place update, v takes jointMatrices and then steps by block; one expression scores 365 (register-only from 0x1503A0CC sll $t6,$v0,2; 0x1503A0F8 lw $v0,0x1D4($s0) loads jointMatrices into $t4)
        v = actor->jointMatrices;
        v += gModelDescriptors[actor->id]->boxMatrix;
        len = gModelDescriptors[actor->id]->boxHalfWidth * actor->y_scale;
        if (len) {
            x = (*v)[0][0];
            y = (*v)[0][1];
            z = (*v)[0][2];
            // RULE-EXCEPTION: in-place update, m holds the squared length and the reference tests it before the square root (0x1503A17C c.eq.s $ft2,$ft5; 0x1503A18C sqrt.s $fv1,$ft5); sqrtf of the sum directly scores 2635
            m = x * x + y * y + z * z;
            if (m) {
                m = sqrtf(m);
            }
            // RULE-EXCEPTION: reuse, m turns from the length into the scale factor in its own register here and in the blocks below (0x1503A180 mov.s $fv1,$ft5; 0x1503A1A0 div.s $fv1,$ft1,$fv1); a separate factor local scores 2106 with frame 0x78, holding the factor in k scores 1055
            if (m) {
                m = len / m;
            }
            ax = x * m;
            ay = y * m;
            az = z * m;
        } else {
            ax = ay = az = 0.0f;
        }
        k = gModelDescriptors[actor->id]->boxHeight * actor->y_scale;
        if (k) {
            // RULE-EXCEPTION: reuse, x/y/z hold each axis vector in turn; separate components for this vector grow the frame to 0x80 (addiu sp,sp,-0x70 at 0x1503A08C) and score 1235
            x = (*v)[1][0];
            y = (*v)[1][1];
            z = (*v)[1][2];
            m = sqrtf(x * x + y * y + z * z);
            if (m) {
                m = k / m;
            }
            bx = x * m;
            by = y * m;
            bz = z * m;
        } else {
            bx = by = bz = 0.0f;
        }
        // RULE-EXCEPTION: reuse and in-place update, x/y/z hold the third vector and then the scaled offset added below; separate components score 1578 and separate offset locals 9059, both with frame 0x80
        x = (*v)[2][0];
        y = (*v)[2][1];
        z = (*v)[2][2];
        // RULE-EXCEPTION: reuse, k holds the radius length after the height length; a separate local grows the frame to 0x78 (addiu sp,sp,-0x70 at 0x1503A08C) and scores 261, holding it in len scores 1350 and in inv 1500
        k = gModelDescriptors[actor->id]->boxFront * actor->y_scale;
        if (k) {
            m = sqrtf(x * x + y * y + z * z);
            if (m) {
                m = k / m;
            }
            x *= m;
            y *= m;
            z *= m;
            inv = 127.0f / k;
            actor->boxForward[0] = x * inv;
            actor->boxForward[1] = y * inv;
            actor->boxForward[2] = z * inv;
        } else {
            m = sqrtf(x * x + y * y + z * z);
            if (m) {
                m = 127.0f / m;
            }
            actor->boxForward[0] = x * m;
            actor->boxForward[1] = y * m;
            actor->boxForward[2] = z * m;
            x = y = z = 0.0f;
        }
        actor->boxFrontX = (*v)[3][0] + x;
        actor->boxFrontY = (*v)[3][1] + y;
        actor->boxFrontZ = (*v)[3][2] + z;
        actor->boxTopY = (*v)[3][1] + by;
        actor->boxPointAX = actor->boxFrontX + ax + bx;
        actor->boxPointAY = actor->boxFrontY + ay + by;
        actor->boxPointAZ = actor->boxFrontZ + az + bz;
        actor->boxPointBX = actor->boxFrontX - ax + bx;
        actor->boxPointBY = actor->boxFrontY - ay + by;
        actor->boxPointBZ = actor->boxFrontZ - az + bz;
    } else {
        height = (gModelDescriptors[actor->id] != NULL) ? gModelDescriptors[actor->id]->boxHeight : 0;
        actor_get_size(actor, &h, &u1, &u2);
        actor->boxFrontX = actor->x_position;
        actor->boxFrontY = actor->y_position + (h * 7) / 8;
        actor->boxFrontZ = actor->z_position;
        actor->boxTopY = actor->boxFrontY + height * actor->y_scale;
        actor->boxPointAX = actor->boxFrontX;
        actor->boxPointAY = actor->boxTopY;
        actor->boxPointAZ = actor->boxFrontZ;
        actor->boxPointBX = actor->boxFrontX;
        actor->boxPointBY = actor->boxTopY;
        actor->boxPointBZ = actor->boxFrontZ;
        actor->lookYaw = 0;
    }
}

void actor_joint_set_matrix_1_translation(void) {
    f32 (*matrix)[4];
    Actor *actor;

    matrix = gActors[gDebugActorIndex].jointMatrices[1];
    actor = &gActors[gDebugActorIndex];
    matrix[3][0] = actor->unk_174;
    matrix[3][1] = gActors[gDebugActorIndex].y_position;
    matrix[3][2] = gActors[gDebugActorIndex].unk_178;
}

void matrix_identity(void *);
void matrix_scale(void *, f32, f32, f32);
void matrix_multiply(void *, void *, void *);
void bcopy(void *, void *, s32);

void actor_joint_scale_model_22(void) {
    f32 xzScale;
    f32 inverseScale;
    f32 scale[3];
    Actor *record;
    f32 (*jointMatrix)[4][4];
    u8 transform[0x40];
    u8 transformed[0x40];
    f32 translation[3];

    // RULE-EXCEPTION: once-used record pointer for the type test; indexing gActors[gDebugActorIndex] there instead shrinks the frame from 0xD8 to 0xD0 (addiu sp,sp,-0xD8 at 0x1503A678) and swaps v1/v0 from 0x1503A6B8 (scores 176)
    record = &gActors[gDebugActorIndex];
    if (record->id != 0x22) {
        return;
    }
    xzScale = gActors[gDebugActorIndex].unk_20A;
    xzScale *= 0.015625f;
    xzScale += 1.0f;
    if (gActorLookSlot == 0) {
        scale[0] = xzScale;
        scale[1] = 1.0f;
        scale[2] = xzScale;
    } else {
        inverseScale = 1.0f / xzScale;
        scale[0] = inverseScale;
        scale[1] = 1.0f;
        scale[2] = inverseScale;
    }
    jointMatrix = gActors[gDebugActorIndex].jointMatrices + gActorLookMotionJoints[gActorLookSlot];
    (*jointMatrix)[3][3] = 1.0f;
    (*jointMatrix)[0][3] = 0.0f;
    (*jointMatrix)[1][3] = 0.0f;
    (*jointMatrix)[2][3] = 0.0f;
    translation[0] = (*jointMatrix)[3][0];
    translation[1] = (*jointMatrix)[3][1];
    translation[2] = (*jointMatrix)[3][2];
    matrix_identity(transform);
    matrix_scale(transform, scale[0], scale[1], scale[2]);
    matrix_multiply(jointMatrix, transform, transformed);
    bcopy(transformed, jointMatrix, 0x40);
    (*jointMatrix)[3][0] = translation[0];
    (*jointMatrix)[3][1] = translation[1];
    (*jointMatrix)[3][2] = translation[2];
    gActorLookSlot++;
}

void actor_joint_look_then_scale(void) {
    s32 savedSlot;

    savedSlot = gActorLookSlot;
    gActorLookSlot = 0;
    actor_joint_look_at_actor();
    gActorLookSlot = savedSlot;
    actor_joint_scale_model_22();
}


s32 cutscene_get_actor_tile_angles(f32 *, f32 *, s32, s32);

ActorAttachment *actor_find_attachment(Actor *, s32, s32);

#define APPROACH(cur, target, step)                         \
    {                                                       \
        delta = (target) - (cur);                           \
        if (((delta < 0) ? -delta : delta) < (step)) {      \
            (cur) = (target);                               \
        } else {                                            \
            (cur) += (step) * ((delta < 0) ? -1 : 1);       \
        }                                                   \
    }

void actor_update_look_tile_offsets(Actor *record) {
    s32 type;
    s32 joint;
    s32 mode;
    s32 findTarget;
    f32 (*motion)[4][4];
    f32 diff[3];
    f32 yaw[2];
    f32 pitch[2];
    f32 yawA;
    f32 yawB;
    f32 pitchA;
    f32 pitchB;
    ModelDescriptor *limits;
    s32 targetPitchB;
    f32 localX;
    f32 localY;
    f32 localZ;
    s32 step;
    s32 speed;
    s32 delta;
    s32 mirror;
    s32 clamp;
    s32 hold;
    s32 targetPitchA;
    s32 aim;
    s32 track;
    s32 targetYawB;
    s32 targetYawA;

    if (record->jointMatrices == NULL) {
        return;
    }
    gActorLookTarget[0] = gActorLookForwardPoint[0];
    gActorLookTarget[1] = gActorLookForwardPoint[1];
    gActorLookTarget[2] = gActorLookForwardPoint[2];
    type = record->id;
    step = 8;
    mode = 0x100;
    findTarget = TRUE;
    mirror = TRUE;
    clamp = TRUE;
    hold = FALSE;
    aim = TRUE;
    track = TRUE;
    switch (type) {
    case 0x9A:
        joint = 13;
        break;
    case 0x92:
        joint = 3;
        break;
    case 0x52:
        joint = 0;
        break;
    case 0x15:
        joint = 3;
        break;
    case 0x54:
        joint = 29;
        break;
    case 0x45:
        joint = 3;
        break;
    case 0x18:
    case 0x1E:
        joint = 2;
        if (type == 0x1E) {
            mode = 0x22;
        }
        break;
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x82:
    case 0x96:
        joint = 12;
        findTarget = FALSE;
        break;
    default:
        return;
    }
    if (findTarget) {
        actor_look_select_target(gActorLookTarget, joint, joint, record - gActors, 90.0f, mode, 0);
    }
    motion = gActors[record - gActors].jointMatrices + joint;
    (*motion)[3][3] = 1.0f;
    (*motion)[2][3] = 0.0f;
    (*motion)[1][3] = 0.0f;
    (*motion)[0][3] = 0.0f;
    yaw[0] = pitch[0] = 0.0f;
    if (!record->unk282) {
        record->unk278 = 0;
        record->unk284 = 0;
        record->unk285 = 0;
        record->unk286 = 0;
        record->unk287 = 0;
    }
    if (record->unk282) {
        aim = FALSE;
        if (record->tileMotion == 0) {
            s32 hi;
            f32 sine;
            f32 cosine;
            s32 lo;
            f32 scale;
            f32 amount;

            record->tileOffsets[0] -= record->unk284;
            record->tileOffsets[2] -= record->unk285;
            record->tileOffsets[1] -= record->unk286;
            record->tileOffsets[3] -= record->unk287;
            lo = record->unk278 & 0xFF;
            hi = record->unk278 >> 8;
            lo += gFrameTicks * 3;
            hi -= gFrameTicks * 4;
            record->unk278 = (hi << 8) | lo;
            if (record->unk282 < 30) {
                scale = record->unk282 / 30.0f;
            } else {
                scale = 1.0f;
            }
            sine = math_sin_byte(lo);
            cosine = math_cos_byte(lo);
            amount = 11.0f * scale;
            record->unk284 = sine * amount;
            record->unk285 = cosine * amount;
            sine = math_sin_byte(hi);
            cosine = math_cos_byte(hi);
            record->unk286 = sine * amount;
            record->unk287 = cosine * amount;
        } else if (record->tileMotion == 1) {
            if (record->unk278 == 0) {
                record->unk278 = 1;
                record->unk287 += random_u32() % 20;
            }
            if (record->unk282 < 174) {
                speed = record->unk282 / 6 + 1;
            } else {
                speed = 30;
            }
            record->unk284 = 0;
            record->unk285 += speed;
            record->unk287 += speed;
            record->unk286 = record->unk284;
            hold = TRUE;
            yaw[0] = record->unk284;
            pitch[0] = record->unk285;
            yaw[1] = record->unk286;
            pitch[1] = record->unk287;
        } else if (record->tileMotion == 2) {
            ActorAttachment *linked;

            aim = TRUE;
            linked = actor_find_attachment(record, 0x2B, 0);
            if (linked != NULL && linked->model != NULL) {
                Mtx *matrix = (Mtx *)linked->model->matrices[gFrameBufferIndex];

                if (matrix != NULL) {
                    matrix += 2;
                    matrix_fixed_get_translation((Vec3f *)gActorLookTarget, (struct Game71240TransformSource *)matrix);
                    track = FALSE;
                }
            }
        } else if (record->tileMotion == 3) {
            // Always true for the u16 unk278; the ROM still compares it with -1 (0x1503AD80, beql at 0x1503AD84).
            if (record->unk278 != -1) {
                f32 (*target)[4][4] = record->jointMatrices;

                if (target != NULL) {
                    target += record->unk278;
                    gActorLookTarget[0] = (*target)[3][0];
                    gActorLookTarget[1] = (*target)[3][1];
                    gActorLookTarget[2] = (*target)[3][2];
                }
            }
        } else if (record->tileMotion == 4) {
            if (record->animationId.uh == 0x26) {
                if (record->unk278 == 0) {
                    record->unk284 -= gFrameTicks;
                    if (record->unk284 < -20) {
                        record->unk284 = -20;
                        record->unk278 = 1;
                    }
                } else {
                    record->unk284 += gFrameTicks * 3;
                    if (record->unk284 > 20) {
                        record->unk284 = 20;
                        record->unk278 = 0;
                    }
                }
                record->unk287 = 0;
                record->unk286 = record->unk284;
                record->unk285 = record->unk287;
                hold = TRUE;
            } else {
                record->unk282 = 0;
                aim = TRUE;
            }
        } else if (record->tileMotion == 5) {
            f32 yawScale = 45.0f / 127.0f;
            f32 pitchScale = 30.0f / 127.0f;

            yaw[0] = record->unk284 * yawScale;
            yaw[1] = record->unk286 * yawScale;
            pitch[0] = record->unk285 * pitchScale;
            pitch[1] = record->unk287 * pitchScale;
            clamp = FALSE;
            mirror = FALSE;
        } else if (record->tileMotion == 6) {
            if (record->extension->currentAction == 0x2A) {
                pitch[0] = 30.0f;
                yaw[0] = -6.0f;
                yaw[1] = 6.0f;
            } else {
                // RULE-EXCEPTION: interchangeable, integer 0 for the float stores. The ROM keeps one zero in $f0 for these
                // three stores (0x1503AF60) and separate temporaries for the earlier 0.0f stores (0x1503AA2C-0x1503AA3C);
                // with 0.0f here the function scores 8047.
                yaw[0] = 0;
                yaw[1] = 0;
                pitch[0] = 0;
                if (record->tileOffsets[2] == 0) {
                    record->tileMotion = 0;
                }
            }
            mirror = FALSE;
            pitch[1] = pitch[0];
        }
        if (record->unk282 != 0xFFFF) {
            if (record->unk282 >= gFrameTicks) {
                record->unk282 -= gFrameTicks;
            } else {
                record->unk282 = 0;
            }
        }
    }
    if (aim) {
        if (!(record->poseFlags & 4) || !track) {
            if (gActorLookTarget[0] != -99999.0f || gActorLookTarget[1] != -99999.0f ||
                gActorLookTarget[2] != -99999.0f) {
                if (gActorLookAnglesReady != 0) {
                    gActorLookAnglesReady = 0;
                    yaw[0] = gActorLookYaw;
                    pitch[0] = gActorLookPitch;
                } else {
                    diff[0] = gActorLookTarget[0] - (*motion)[3][0];
                    diff[1] = gActorLookTarget[1] - (*motion)[3][1];
                    diff[2] = gActorLookTarget[2] - (*motion)[3][2];
                    localX = diff[0] * (*motion)[0][0] + diff[1] * (*motion)[0][1] + diff[2] * (*motion)[0][2];
                    localY = diff[0] * (*motion)[1][0] + diff[1] * (*motion)[1][1] + diff[2] * (*motion)[1][2];
                    localZ = diff[0] * (*motion)[2][0] + diff[1] * (*motion)[2][1] + diff[2] * (*motion)[2][2];
                    yaw[0] = math_atan2(localX, localZ);
                    pitch[0] = math_atan2(localY, sqrtf(localX * localX + localZ * localZ));
                    yaw[0] *= 57.295776f;
                    pitch[0] *= 57.295776f;
                    if (yaw[0] > 180.0f) {
                        yaw[0] -= 360.0f;
                    }
                    if (pitch[0] > 180.0f) {
                        pitch[0] -= 360.0f;
                    }
                }
            } else {
                step = 4;
            }
        } else {
            yaw[0] = pitch[0] = 0.0f;
        }
    }
    if (record->unk282 == 0 && cutscene_get_actor_tile_angles(yaw, pitch, record - gActors, 0) != 0) {
        clamp = TRUE;
        mirror = FALSE;
        hold = FALSE;
        step = 8;
    }
    if (clamp) {
        yaw[0] = (yaw[0] < -45.0f) ? -45.0f : ((yaw[0] > 45.0f) ? 45.0f : yaw[0]);
        pitch[0] = (pitch[0] < -15.0f) ? -15.0f : ((pitch[0] > 30.0f) ? 30.0f : pitch[0]);
        yaw[1] = (yaw[1] < -45.0f) ? -45.0f : ((yaw[1] > 45.0f) ? 45.0f : yaw[1]);
        pitch[1] = (pitch[1] < -15.0f) ? -15.0f : ((pitch[1] > 30.0f) ? 30.0f : pitch[1]);
    }
    if (mirror) {
        pitch[1] = pitch[0];
        yaw[1] = yaw[0];
    }
    limits = gModelDescriptors[type];
    if (limits == NULL) {
        return;
    }
    if (yaw[0] >= 0.0f) {
        yawA = limits->yawMax * yaw[0] / 45.0f;
    } else {
        yawA = limits->yawMin * yaw[0] / -45.0f;
    }
    if (yaw[1] >= 0.0f) {
        yawB = limits->yawMin * yaw[1] / 45.0f;
    } else {
        yawB = limits->yawMax * yaw[1] / -45.0f;
    }
    yawB = -yawB;
    if (pitch[0] >= 0.0f) {
        pitchA = limits->pitchMax * pitch[0] / 30.0f;
    } else {
        pitchA = limits->pitchMin * pitch[0] / -15.0f;
    }
    if (pitch[1] >= 0.0f) {
        pitchB = limits->pitchMax * pitch[1] / 30.0f;
    } else {
        pitchB = limits->pitchMin * pitch[1] / -15.0f;
    }
    targetYawB = yawB;
    targetYawA = yawA;
    targetPitchB = pitchB;
    targetPitchA = pitchA;
    APPROACH(record->tileOffsets[0], targetYawB, step);
    APPROACH(record->tileOffsets[1], targetYawA, step);
    APPROACH(record->tileOffsets[2], targetPitchB, step);
    APPROACH(record->tileOffsets[3], targetPitchA, step);
    if (hold) {
        record->tileOffsets[0] = record->unk284;
        record->tileOffsets[2] = record->unk285;
        record->tileOffsets[1] = record->unk286;
        record->tileOffsets[3] = record->unk287;
    }
    if (record->unk282 != 0 && record->tileMotion == 0) {
        record->tileOffsets[0] += record->unk284;
        record->tileOffsets[2] += record->unk285;
        record->tileOffsets[1] += record->unk286;
        record->tileOffsets[3] += record->unk287;
    }
}
s32 actor_look_apply_override(s32, f32 *);
s32 actor_look_find_candidate(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);

void actor_look_select_actor_target(f32 *output, s32 originJoint, s32 basisJoint, s32 ownerIndex, f32 yawRange,
                                    s32 preferredType, f32 *bestDistance, s32 bypass, s32 playersOnly,
                                    s32 extendRange, s32 axisMode) {
    f32 *scratch;
    f32 value;

    scratch = gActorLookForwardPoint;
    value = -99999.0f;
    output[0] = value;
    output[1] = value;
    output[2] = value;
    scratch[0] = value;
    scratch[1] = value;
    scratch[2] = value;
    if (actor_look_apply_override(ownerIndex, output) == 0) {
        actor_look_find_candidate(output, originJoint, basisJoint, ownerIndex, yawRange, preferredType,
                                  bestDistance, bypass, playersOnly, extendRange, axisMode);
    }
}

u8 gActorLookMotionJoints[5] = { 1, 4, 14, 18, 22 };
