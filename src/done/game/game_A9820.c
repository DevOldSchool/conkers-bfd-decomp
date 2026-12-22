#include "types.h"

/*
 * Reviewed source unit: src/game/game_A9820.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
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
    u8 padAE[0x36];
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

void func_15048758(f32 *);
void func_150492CC(f32, f32, f32);

/*
 * Writes an actor's height, width and depth, chosen by actor kind, to the outputs that are not NULL.
 *
 * MATCH-PENDING, not a natural match: the block marked "Deleted section" below is a placeholder. The rule checker does not
 * flag that block, so this function has to be listed as MATCH-PENDING by hand. The rest of the code follows the ROM.
 */
void func_1507C3E0(GameA9820Actor *actor, s16 *heightOut, s16 *widthOut, s16 *depthOut) {
    f32 height;
    f32 width;
    f32 depth;
    s32 scale;
    // RULE-EXCEPTION: placeholder locals (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM frame is 0xA0 bytes and the only
    // words of 0x20-0x97($sp) it touches are the one at 0x64($sp), so more locals existed; their names, types and order are a guess.
    // z, w and v are never used (without them 632), and corner is used only by the deleted section (without its 12 words 1892).
    s32 debug;
    s32 n;
    s32 m;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 v;
    f32 s;
    f32 t;
    f32 unused;
    s32 i;
    f32 corner[4][3];
    GameA9820Nested *nested;

    scale = TRUE;
    debug = 0;
    // RULE-EXCEPTION: write-only local (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM stores 0.0f to 0x64($sp) at 0x1507C404
    // and never reads it; what the local was for is not known; without it 830.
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
                depth = width = 60.0f;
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
        if (actor->field_13C > 100 && D_800CC2D0[actor->field_13C - 100].field_4 == 0x13) {
            depth += 120.0f * actor->field_14C;
            height += 100.0f * actor->field_150;
        }
        if (scale) {
            height *= actor->field_150;
            width *= actor->field_14C;
            depth *= actor->field_14C;
        }
    }
    // Deleted section.
    // RULE-EXCEPTION: compiler-deleted section (maintainer ruling 2026-12-22, MATCH-PENDING): debug is always 0, so the compiler
    // removes everything from here to the heightOut test, and the ROM has no instruction from it. Its contents are placeholders
    // that the ROM does not determine: the tests, the loop, the arithmetic and the two callees are guesses, and other contents
    // give the same bytes. It also reads m, n, s, t, x and y before they are set, which never runs.
    // What the ROM does show is that some deleted code containing a call was here: $ra is saved (0x1507C3E4), $f20 is saved
    // (0x1507C3E8) and $a1-$a3 are stored to their home slots (0x1507C3EC-0x1507C3F4) although the function calls nothing, and
    // 0x1507C85C branches to the instruction right after its delay slot. Without the section 10244; without either of the first
    // two tests 535.
    if (debug == 1) {
        m = 0;
    } else if (debug == 2) {
        m++;
    }
    if (debug == 1) {
        n = m;
    } else if (debug == 2) {
        n = 0;
    }
    if (debug) {
        if (n) {
            func_15048758(&unused);
            corner[0][0] = s;
            func_150492CC(s, t, y);
        }
        i = 0;
        do {
            y = unused + 1.0f;
            if (x > y) {
                func_150492CC(unused + x, y * 90.0f + x, 0.0f);
            }
            i++;
        } while (i < 4);
    }
    // End of the deleted section.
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
