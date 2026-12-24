#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1890A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 */

typedef struct Game1890A0State {
    u8 pad0[0x2F4];
    s32 field2F4;
} Game1890A0State;

typedef struct Game1890A0Node {
    u8 pad0[0x10];
    u8 *field10;
} Game1890A0Node;

s32 func_1514ECE0();

s32 *func_15142B7C(s32 *, s32, s32);
void *func_15142C10(void *, s32, s32, s32, s32, u8 *);
void *func_15142CF0(void *, s32, s32, s32, s32, s32, s32, u8 *);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
s32 *func_1513F4E4(s32 *, u8, u8 *);
void *func_15142FBC(void *, s32, s32, u8 *);
void func_151441A4(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void func_151442FC(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);

void *func_1515BBF0(s32 *arg0, FlatQuadEffect *arg1, s32 arg2) {
    Gfx *gdl;
    u8 state;
    s16 a, b, c, d;
    s16 e, f, g, h;
    s32 flags;

    state = 1;
    func_151441A4(&a, &b, &c, &d, arg1->unk_20[0], arg1->unk_20[1], arg1->unk_20[2], arg1->unk_20[3],
        arg1->unk_24[0], arg1->unk_24[1], arg1->unk_24[2], arg1->unk_24[3], arg1->unk_28, arg1->primMode);
    func_151442FC(&e, &f, &g, &h, arg1->unk_20[0], arg1->unk_20[1], arg1->unk_20[2], arg1->unk_20[3],
        arg1->unk_24[0], arg1->unk_24[1], arg1->unk_24[2], arg1->unk_24[3], arg1->unk_28, arg1->envMode);
    gdl = func_15142C10(func_15142B7C(arg0, arg1->geometrySet, arg1->geometryClear),
        e, f, g, h, &state);
    gdl = func_15142CF0(gdl, 0, 0, a, b, c, d, &state);
    gdl = (Gfx *)func_15142E24((s32)gdl, (s32)&D_80090B60[arg1->texture],
        arg1->frame, 0, 0, 0, arg1->texture, 0, 0, &state, 3);
    gdl = (Gfx *)func_1513F4E4((s32 *)gdl, arg1->unk_2C, &state);
    if (arg1->flags & 2) {
        flags = 0x100000;
    } else {
        flags = 0;
    }
    gdl = func_15142FBC(gdl, flags | 0x80000 | D_800D2C9C | 0x2000 | 0xC00 | 0x80 | 0x20,
        D_800A4AC8[arg1->renderMode][0] | D_800A4AC8[arg1->renderMode][1], &state);
    gSPVertex(gdl++, arg1->vertices, 4, 0);
    gSP1Triangle(gdl++, 0, 1, 2, 0);
    gSP1Triangle(gdl++, 0, 2, 3, 0);
    return gdl;
}
void func_1515BE48(void) {

}
void *func_10022EC0(void *, const void *, u32);

typedef struct Game1890A0Effect {
    EffectLink link;
    u8 padC[4];
    s32 field10;
    s32 field14;
    struct127 *actor;
    u8 actorKey;            // the actor's unique_id
    u8 flags;               // bit 0: count the timer down
    s16 timer;
    Vec3f position;         // the actor's
    Vec3f previous;         // position before the last update
    Vec3f backwards;        // (previous - position) per second
    s32 field44;
    s32 field48;
} Game1890A0Effect;

void *func_1515BE50(void **arg0, s32 arg1, u8 arg2, s32 arg3) {
    Game1890A0Effect *result;
    void *allocation;

    if (*arg0 == 0) {
        return 0;
    }
    allocation = func_15167A68(0x32, arg3, arg1 + 0x50, 1, arg2, 1);
    result = allocation;
    if (result == 0) {
        return 0;
    }
    func_10022EC0(&result->actor, arg0, 8);
    result->position.x = *(f32 *)((u8 *)*arg0 + 0x14);
    result->position.y = *(f32 *)((u8 *)*arg0 + 0x18);
    result->position.z = *(f32 *)((u8 *)*arg0 + 0x1C);
    result->previous.x = *(f32 *)((u8 *)*arg0 + 0x14);
    result->previous.y = *(f32 *)((u8 *)*arg0 + 0x18);
    result->previous.z = *(f32 *)((u8 *)*arg0 + 0x1C);
    result->field44 = 0;
    result->field48 = -1;
    result->field10 = 1;
    result->field14 = 0;
    result->backwards.x = 0.0f;
    result->backwards.y = 0.0f;
    result->backwards.z = 0.0f;
    return result;
}
/* Call context: func_1514EDF0: unique active project prototype */
/* Call context: func_15169804: unique active project prototype */

void func_1515BF50(Game1890A0Effect *arg0) {
    func_1514EDF0(arg0, arg0->actor);
    func_15169804(arg0);
}
void func_1515BF7C(Game1890A0Effect *arg0) {
    func_1514EDF0(arg0, arg0->actor);
    func_15169824(arg0);
}

void func_1515BFA8(Game1890A0Effect *arg0) {
    s32 var_a1;
    struct127 *temp_v0;

    var_a1 = 0;
    if (arg0->flags & 1) {
        arg0->timer -= D_800BE9E4;
        if (arg0->timer < 0) {
            var_a1 = 1;
        }
    }
    temp_v0 = arg0->actor;
    if ((temp_v0->interaction_state == 0) || (temp_v0->unique_id != arg0->actorKey)) {
        var_a1 = 1;
    }
    if (var_a1 == 0) {
        arg0->previous = arg0->position;
        temp_v0 = arg0->actor;
        arg0->position.x = temp_v0->x_position;
        arg0->position.y = temp_v0->y_position;
        arg0->position.z = temp_v0->z_position;
        arg0->backwards.x = (arg0->previous.x - arg0->position.x) * D_800BE9A8;
        arg0->backwards.y = (arg0->previous.y - arg0->position.y) * D_800BE9A8;
        arg0->backwards.z = (arg0->previous.z - arg0->position.z) * D_800BE9A8;
    }
    if (var_a1 != 0) {
        func_1516972C(arg0);
    }
}
void func_15169850(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_1515C0B8(s32 arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, (s32) arg2, arg0 + 0x18, arg0 + 0x1C, arg0);
}
s32 func_1515C0F8(Game1890A0State *arg0, u8 **arg1) {
    Game1890A0Node *sp1C;
    u8 *data;

    if (arg0 == 0) {
        return 0;
    }
    if (func_1514ECE0(arg0->field2F4, 0x16, (void **) &sp1C, arg0) != 0) {
        data = sp1C->field10;
        *arg1 = data + 0x38;
        return 1;
    }
    return 0;
}

void func_1515C158(void) {
    EffectLink *node;
    s32 i;

    for (i = 0; i < 2; i++) {
        for (node = D_800DCE50[i][50]; node != 0; node = node->next) {
            ((Game1890A0Effect *)node)->field44 = 0;
            ((Game1890A0Effect *)node)->field48 = -1;
        }
    }
}
void func_1515C1A0(void *arg0, void *arg1, f32 *arg2, f32 *arg3) {
    u8 temp_v0;
    f32 fallback;

    temp_v0 = *(u8 *)((u8 *)arg0 + 4);
    if (((s32) temp_v0 < 0xBB) && (temp_v0 != 0xFF)) {
        *arg2 = (f32) *(s16 *)((u8 *)arg0 + 0xD2);
        *arg3 = (f32) *(s16 *)((u8 *)arg0 + 0xD4);
        *(f32 *)((u8 *)arg1 + 0) = (f32) *(f32 *)((u8 *)arg0 + 0x14);
        *(f32 *)((u8 *)arg1 + 4) = (f32) ((f32) *(s16 *)((u8 *)arg0 + 0xD6) + *(f32 *)((u8 *)arg0 + 0x18));
        *(f32 *)((u8 *)arg1 + 8) = (f32) *(f32 *)((u8 *)arg0 + 0x1C);
        return;
    }
    fallback = 1.0f;
    *arg2 = fallback;
    *arg3 = fallback;
    *(f32 *)((u8 *)arg1 + 0) = (f32) *(f32 *)((u8 *)arg0 + 0x14);
    *(f32 *)((u8 *)arg1 + 4) = (f32) *(f32 *)((u8 *)arg0 + 0x18);
    *(f32 *)((u8 *)arg1 + 8) = (f32) *(f32 *)((u8 *)arg0 + 0x1C);
}
void func_1515C244(void *arg0, void *arg1, f32 *arg2, f32 *arg3) {
    u8 temp_v0;
    f32 fallback;

    temp_v0 = *(u8 *)((u8 *)arg0 + 4);
    if (((s32) temp_v0 < 0xBB) && (temp_v0 != 0xFF)) {
        *arg2 = (f32) *(s16 *)((u8 *)arg0 + 0xE4);
        *arg3 = (f32) *(s16 *)((u8 *)arg0 + 0xE6);
        *(f32 *)((u8 *)arg1 + 0) = (f32) *(f32 *)((u8 *)arg0 + 0x14);
        *(f32 *)((u8 *)arg1 + 4) = (f32) ((f32) *(s16 *)((u8 *)arg0 + 0xE8) + *(f32 *)((u8 *)arg0 + 0x18));
        *(f32 *)((u8 *)arg1 + 8) = (f32) *(f32 *)((u8 *)arg0 + 0x1C);
        return;
    }
    fallback = 1.0f;
    *arg2 = fallback;
    *arg3 = fallback;
    *(f32 *)((u8 *)arg1 + 0) = (f32) *(f32 *)((u8 *)arg0 + 0x14);
    *(f32 *)((u8 *)arg1 + 4) = (f32) *(f32 *)((u8 *)arg0 + 0x18);
    *(f32 *)((u8 *)arg1 + 8) = (f32) *(f32 *)((u8 *)arg0 + 0x1C);
}
