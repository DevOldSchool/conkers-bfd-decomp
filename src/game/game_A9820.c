#include "types.h"

/*
 * Reviewed source unit: src/game/game_A9820.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1507C3E0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameA9820Nested {
    u8 pad0[4];
    s32 field_4;
    u8 pad8[0xF];
    u8 field_17;
    u8 pad18[0x36];
    u8 field_4E;
    u8 field_4F;
    u8 pad50[0xC4];
    s16 field_114;
    s16 field_116;
    s16 field_118;
    u8 pad11A[0x7D];
    u8 field_197;
    u8 pad198[0xE];
    u16 field_1A6;
    u8 pad1A8[0xB];
    u8 field_1B3;
} GameA9820Nested;

typedef struct GameA9820Owner {
    u8 pad0[0x73C];
    s16 field_73C;
    u8 pad73E[0x21E];
    f32 field_95C;
    f32 field_960;
} GameA9820Owner;

typedef struct GameA9820Actor {
    s32 field_0;
    u8 field_4;
    u8 field_5;
    u8 pad6[0x36];
    f32 field_3C;
    u8 pad40[0x6D];
    u8 field_AD;
    u8 padAE[0x16];
    u8 field_C4;
    u8 padC5[0x1F];
    s16 field_E4;
    s16 field_E6;
    u8 padE8[0x54];
    u8 field_13C;
    u8 pad13D[0xF];
    f32 field_14C;
    f32 field_150;
    u8 pad154[0x1C4];
    GameA9820Owner *owner;
    GameA9820Nested *nested;
    u8 pad320[0xC];
} GameA9820Actor;

extern s8 D_8008FD8C;
extern GameA9820Actor D_800CC2D0[];

void func_1507C3E0(GameA9820Actor *, s16 *, s16 *, s16 *);

void func_1507C370(void) {
    GameA9820Actor *actor;
    GameA9820Nested *nested;
    s32 index;

    actor = D_800CC2D0;
    index = 0;
    if (D_8008FD8C > 0) {
        do {
            nested = actor->nested;
            if (nested != 0) {
                func_1507C3E0(actor, &nested->field_114, &nested->field_116,
                              &nested->field_118);
            }
            index++;
            actor++;
        } while (index < D_8008FD8C);
    }
}
extern u8 D_800BE616;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1507C3E0 CURRENT (10244) */
void func_1507C3E0(GameA9820Actor *actor, s16 *heightOut, s16 *widthOut, s16 *depthOut) {
    f32 height;
    f32 width;
    f32 depth;
    s32 scale;
    f32 unused;
    GameA9820Nested *nested;

    scale = TRUE;
    unused = 0.0f;
    if (actor->field_0 == 0) {
        width = depth = 60.0f;
        height = 180.0f;
    } else if (actor->field_0 == 0x2D) {
        height = actor->owner->field_960;
        width = depth = actor->owner->field_95C;
    } else if (actor->field_0 == 4) {
        height = actor->field_E6 * 6.0f;
        width = depth = actor->field_E4 * 3.0f;
    } else if (actor->field_0 == 0x2C) {
        width = depth = 80.0f;
        height = 160.0f;
    } else if (actor->field_5 == 5) {
        height = actor->field_E6 * 2.0f;
        width = depth = actor->field_E4;
    } else {
        switch (actor->field_4) {
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x3B:
        case 0x75:
        case 0x80:
        case 0x82:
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
            nested = actor->nested;
            if (nested != NULL && nested->field_4 != 0) {
                width = depth = 60.0f;
                height = 80.0f;
            } else if (nested != NULL && nested->field_17 != 0) {
                width = depth = 70.0f;
                height = 300.0f;
            } else if (actor->field_AD != 0) {
                height = 180.0f;
                width = 90.0f;
                depth = 90.0f;
            } else {
                width = depth = 60.0f;
                height = 180.0f;
                if (nested != NULL) {
                    if ((actor->owner != NULL && actor->owner->field_73C != 0) || nested->field_197 != 0 ||
                        nested->field_1B3 != 0) {
                        width *= 2.0f;
                        depth *= 2.0f;
                    }
                    height += (u32)nested->field_1A6;
                }
            }
            if (nested != NULL && (nested->field_4E & 0xF) == 1 && nested->field_4F == 0 &&
                actor->field_3C < 40.0f) {
                width = depth = 110.0f;
                height = 500.0f;
            }
            break;
        case 0x25:
        case 0x2E:
            height = 70.0f;
            width = 90.0f;
            depth = 90.0f;
            break;
        case 0x36:
            height = 257.0f;
            width = 90.0f;
            depth = 90.0f;
            break;
        case 0x9A:
            height = 60.0f;
            width = depth = 45.0f;
            scale = FALSE;
            break;
        case 0xAC:
            width = depth = 30.0f;
            height = 90.0f;
            scale = FALSE;
            break;
        case 0x89:
        case 0xBA:
            height = 60.0f;
            width = depth = 30.0f;
            scale = FALSE;
            break;
        case 0x53:
            if (D_800BE616 != 0) {
                width = depth = 150.0f;
                height = 300.0f;
            } else {
                height = 250.0f;
                width = 90.0f;
                depth = 90.0f;
            }
            break;
        default:
            scale = FALSE;
            height = actor->field_E6 * 2.0f;
            width = depth = actor->field_E4;
            break;
        }
        if (actor->field_13C > 100 && D_800CC2D0[actor->field_13C - 100].field_C4 == 0x13) {
            depth += 120.0f * actor->field_14C;
            height += 100.0f * actor->field_150;
        }
        if (scale) {
            height *= actor->field_150;
            width *= actor->field_14C;
            depth *= actor->field_14C;
        }
    }
    if (heightOut != NULL) {
        *heightOut = height;
    }
    if (widthOut != NULL) {
        *widthOut = width;
    }
    if (depthOut != NULL) {
        *depthOut = depth;
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1507C3E0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_A9820/func_1507C3E0.s")
