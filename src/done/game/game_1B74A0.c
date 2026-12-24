#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1B74A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

void *func_10022EC0(void *, const void *, u32);
s32 func_151407D0(void *, u32, void *, u8, u8, u8, u8, s8, u8, s32);

s32 func_15189FF0(void *arg0, void *arg1, void *arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6) {
    s32 result;

    ((Game16DC80Inner *)arg1)->callbackSet = 0xB;
    result = func_151407D0(arg1, 0x80, arg0, arg3, arg4, arg5, arg6, -1, 0xFF, 1);
    if (result != 0) {
        FlareBeamEffect *inner = (FlareBeamEffect *)result + 1;

        func_10022EC0(inner, arg2, 0x20);
    } else {
        return 0;
    }
    return result;
}
typedef s32 (*Game18A094Callback)(void *, u8 *);
void *func_15083E90(u8);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);

typedef struct Game18A094Inner {
    /* 0x00 */ f32 posA[3];
    /* 0x0C */ f32 posB[3];
    /* 0x18 */ struct127 *target;
    /* 0x1C */ u8 frameIndex;
    /* 0x1D */ u8 id;
    /* 0x1E */ s8 callback;
    /* 0x1F */ u8 unk_1F;
} Game18A094Inner;

typedef struct Game18A094Actor {
    /* 0x000 */ u8 unk_000[0x34];
    /* 0x034 */ f32 posA[3];
    /* 0x040 */ f32 posB[3];
    /* 0x04C */ u8 unk_04C[0xC];
    /* 0x058 */ s32 flags;
    /* 0x05C */ u8 unk_05C[0x114];
    /* 0x170 */ Game18A094Inner inner;
} Game18A094Actor;

s32 func_1518A094(Game18A094Actor *arg0) {
    Game18A094Inner *inner = &arg0->inner;

    if (inner->target == NULL) {
        if ((inner->target = func_15083E90(inner->id)) == NULL) {
            return 0;
        }
    }
    if (inner->target->interaction_state != 0 && inner->target->unique_id == inner->id) {
        if (inner->callback != -1) {
            u8 value;

            if (D_8008D5A0[inner->callback](arg0, &value) != 0) {
                if (value == 0) {
                    return 1;
                }
            } else {
                return 0;
            }
        }
        if (inner->target->jointMatrices != NULL) {
            u8 *frame = (u8 *)((f32 (*)[4][4])inner->target->jointMatrices)[inner->frameIndex];

            func_150A7960(frame, inner->posA[0], inner->posA[1], inner->posA[2],
                          &arg0->posA[0], &arg0->posA[1], &arg0->posA[2]);
            func_150A7960(frame, inner->posB[0], inner->posB[1], inner->posB[2],
                          &arg0->posB[0], &arg0->posB[1], &arg0->posB[2]);
            arg0->flags |= 2;
            arg0->flags &= ~4;
        } else {
            arg0->flags &= ~2;
        }
    } else {
        return 0;
    }
    return 1;
}

s32 func_1518A214(FlareBeamEffect *arg0, s8 *arg1) {
    s32 mode;
    Game16DC80Inner *scale = &arg0->flare;
    f32 value;

    mode = ((Game18A094Inner *)(arg0 + 1))->target->textureIndex[0] - 0xF;
    switch (mode) {
    default:
        value = 0.6f;
        scale->tint_near = value;
        scale->tint_far = value;
        arg0->beam.blue = 0;
        arg0->beam.green = 0;
        arg0->beam.red = 0xFF;
        *(u8 *)arg1 = 1;
        break;
    case 0:
        arg0->beam.flags &= ~2;
        *(u8 *)arg1 = 0;
        break;
    case 1:
        value = 0.3f;
        scale->tint_near = value;
        scale->tint_far = value;
        arg0->beam.red = 0x80;
        arg0->beam.green = 0;
        arg0->beam.blue = 0;
        *(u8 *)arg1 = 1;
        break;
    case 2:
        value = 0.6f;
        scale->tint_near = value;
        scale->tint_far = value;
        arg0->beam.red = 0xFF;
        arg0->beam.green = 0;
        arg0->beam.blue = 0;
        *(u8 *)arg1 = 1;
        break;
    }
    return 1;
}
s32 func_1518A2E8(Game18A094Actor *arg0, s8 *arg1) {
    s32 var_v0;
    u8 temp_t0;

    temp_t0 = 1;
    var_v0 = 1;
    if (((struct127 *)arg0->inner.target)->blinkControl[0] != 0) {
        arg0->flags = arg0->flags & ~2;
        *arg1 = 0;
    } else {
        *arg1 = temp_t0;
    }
    return var_v0;
}
s32 func_1518A324(Game18A094Actor *arg0, s8 *arg1) {
    s32 var_v0;
    s32 temp_t0;

    var_v0 = 1;
    temp_t0 = 1;
    if (((struct127 *)arg0->inner.target)->expression == 0) {
        arg0->flags = arg0->flags & ~2;
        *arg1 = 0;
    } else {
        *arg1 = temp_t0;
    }
    return var_v0;
}
void func_1518A360(FlareBeamEffect *arg0, EffectEvent *arg1, u8 arg2) {
    struct127 *temp_v1;
    Game18A094Inner *temp_v0;

    temp_v0 = (Game18A094Inner *)(arg0 + 1);
    if (arg2 == 0x2D) {
        temp_v1 = arg1->subject.actor;
        if (temp_v1 == temp_v0->target) {
            temp_v0->target = arg1->unk_04.actor;
            temp_v0->id = arg1->unk_09;
            return;
        }
        if (temp_v0->target == arg1->unk_04.actor) {
            temp_v0->target = temp_v1;
            temp_v0->id = arg1->unk_08;
        }
    }
}

/*
 * This unit's complete .data section, 0x8008D5A0-0x8008D5B0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*D_8008D5A0[])(void *, u8 *) = {
    (Game18A094Callback)func_1518A214,
    (Game18A094Callback)func_1518A2E8,
    (Game18A094Callback)func_1518A324,
    (Game18A094Callback)func_151C9B64,
};
