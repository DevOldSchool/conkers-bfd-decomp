#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1B7EC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_queue_render_groups.md
 */

typedef struct Game1B7EC0Node {
    u8 pad0[0x10];
    s32 field10;
    struct Game1B7EC0Node *field14;
    struct Game1B7EC0Node *field18;
    u8 field1C;
} Game1B7EC0Node;

typedef struct Game1B7EC0RadialEffect {
    u8 pad0[0x10];
    Game1B7EC0Node *field_10;
    Game1B7EC0Node *field_14;
    s32 field_18;
    s32 field_1C;
    s16 field_20;
    s16 field_22;
    u8 field_24;            // bit 0: count field_22 down
    u8 pad25[3];
} Game1B7EC0RadialEffect;

void func_1518AA10(Game1B7EC0RadialEffect *arg0) {
    Game1B7EC0Node *next;
    Game1B7EC0Node *node;
    s16 timer;

    if (arg0->field_1C == 0) {
        return;
    }
    timer = arg0->field_22;
    if (timer < 0) {
        node = arg0->field_14;
        next = node->field18;
        if (next == 0) {
            arg0->field_10 = 0;
            arg0->field_14 = 0;
        } else {
            next->field14 = 0;
            arg0->field_14 = node->field18;
        }
        if (node->field1C != 0) {
            D_8008D5C0[node->field1C](node->field10);
        }
        effect_destroy(node);
        arg0->field_1C -= 1;
        return;
    }
    if (arg0->field_24 & 1) {
        arg0->field_22 = timer - gFrameTicks;
    }
}
typedef struct Game1B7EC0Effect {
    u8 pad0[0x10];
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u8 field_1C;
    u8 pad1D[3];
} Game1B7EC0Effect;

void *func_1518AADC(s32 arg0, s16 arg1, u8 arg2) {
    s32 temp_t8;
    Game1B7EC0RadialEffect *temp_v0;

    temp_v0 = effect_create(0x1D, 0, 0x28, 1, 0xFF, 1);
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->field_1C = 0;
    temp_t8 = arg0;
    temp_v0->field_18 = temp_t8;
    temp_v0->field_22 = arg1;
    temp_v0->field_20 = arg1;
    temp_v0->field_10 = 0;
    temp_v0->field_14 = 0;
    temp_v0->field_24 = arg2;
    return temp_v0;
}

void *func_1518AB60(s32 arg0, u8 arg1) {
    Game1B7EC0Effect *effect;

    effect = effect_create(0x1E, 0, sizeof(Game1B7EC0Effect), 1, 0xFF, 1);
    if (effect == 0) {
        return 0;
    }
    effect->field_10 = arg0;
    effect->field_1C = arg1;
    effect->field_14 = 0;
    effect->field_18 = 0;
    return effect;
}
void *func_1518AB60(s32, u8);

s32 func_1518ABD0(Game1B7EC0RadialEffect *arg0, s32 arg1, u8 arg2) {
    Game1B7EC0Node *oldTail;
    Game1B7EC0Node *node;

    if (arg0 == 0) {
        if (arg2 != 0) {
            D_8008D5C0[arg2](arg1);
        }
        return 0;
    }
    node = func_1518AB60(arg1, arg2);
    if (node == 0) {
        if (arg2 != 0) {
            D_8008D5C0[arg2](arg1);
        }
        return 0;
    }
    node->field14 = arg0->field_10;
    if (node->field14 != 0) {
        node->field14->field18 = node;
    } else {
        arg0->field_14 = node;
    }
    arg0->field_10 = node;
    node->field18 = 0;
    arg0->field_22 = arg0->field_20;
    arg0->field_1C += 1;
    if (arg0->field_18 < arg0->field_1C) {
        oldTail = arg0->field_14;
        arg0->field_1C -= 1;
        if (oldTail->field18 == 0) {
            arg0->field_10 = 0;
            arg0->field_14 = 0;
        } else {
            oldTail->field18->field14 = 0;
            arg0->field_14 = oldTail->field18;
        }
        if (oldTail->field1C != 0) {
            D_8008D5C0[oldTail->field1C](oldTail->field10);
        }
        effect_destroy(oldTail);
    }
    return 1;
}

/*
 * This unit's complete .data section, 0x8008D5C0-0x8008D5CC plus end-of-object padding to 0x8008D5D0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void func_150BB408(void *);
void func_150CBF5C(void *);

void (*D_8008D5C0[])(s32) = {
    NULL,
    (void (*)(s32))func_150BB408,
    (void (*)(s32))func_150CBF5C,
};
