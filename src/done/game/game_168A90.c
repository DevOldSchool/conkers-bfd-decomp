#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_168A90.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 */

typedef struct Game168A90SpawnParams {
    u8 flags;           // 1: the object ends when timer runs out, 2: only the views in viewMask draw it
    s8 updateCallback;  // into D_80089C18, -1 for none
    s8 renderCallback;  // into D_80089C28, -1 for none
    u8 pad03;
    s16 timer;
    u8 pad06[2];
    s32 field_08;
    s32 field_0C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s8 field_24;
    s8 field_25;
    u8 pad26[10];
    s32 field_30;
    s32 field_34;
    u8 kind;            // into D_80089C44 and D_80089C54
    u8 viewMask;
    u8 pad3A[2];
} Game168A90SpawnParams;

typedef struct Game168A90Resource {
    s32 unk_00;
    u8 unk_04[0x24];
    u8 unk_28[1];
} Game168A90Resource;

typedef struct Game168A90Allocated {
    u8 unk_00[0x10];
    Game168A90SpawnParams params;
    Game168A90Resource *source;
    s32 size;
    s32 displayList;
    void *first[4];
    void *second[4];
    u8 unk_78[0x80];
} Game168A90Allocated;

Game168A90Resource *func_1502B6BC(u32 *, s32, s32 *, s32, ...);
void func_1510CE60(s32, s32, s32, s32, void *);
void *func_10022EC0(void *, const void *, u32);

void *func_1513B5E0(Game168A90SpawnParams *arg0, u8 arg1, s32 arg2, u8 arg3, s32 arg4) {
    Game168A90Allocated *result;
    Game168A90Resource *header;
    s32 total;
    s32 itemSize;
    s32 i;
    u32 sp60;
    s32 sp5C;

    header = func_1502B6BC(&sp60, 0, &sp5C, 2, arg0->field_30, arg0->field_34);
    // RULE-EXCEPTION: block scope, the reference loads D_80082FA0's address (0x1513B644) before storing the call result (sw v0,0x70); without this block (kind at function scope) the store comes first (score 330). Declaring itemSize here instead also scores 0
    {
        // RULE-EXCEPTION: named local, the reference sets a0 to 0x38 (0x1513B658) ahead of the size multiply; the closest form without it (itemSize declared in the block, conditional in the call) scores 290
        s32 kind;

        itemSize = header->unk_00 - (s32)header->unk_28;
        total = itemSize * 2 * (D_80082FA0 + 1);
        kind = arg1 ? 0x54 : 0x38;
        result = func_15167A68(kind, arg4, arg2 + total + sizeof(Game168A90Allocated), 2, arg3, 1);
        if (result == NULL) {
            return NULL;
        }
        func_10022EC0(&result->params, arg0, sizeof(Game168A90SpawnParams));
        result->source = header;
        {
            // RULE-EXCEPTION: integer cursor, the reference keeps itemSize * 2 apart from the cursor (v1 spilled at 0x50 across the calls); a u8 * cursor scores 1264 (frame 0x70)
            u32 buffer;

            for (i = 0, buffer = (u32)(result + 1); i < D_80082FA0 + 1; i++) {
                result->first[i] = (void *)buffer;
                result->second[i] = (u8 *)buffer + itemSize;
                func_10022EC0((void *)buffer, header->unk_28, itemSize);
                func_10022EC0(result->second[i], header->unk_28, itemSize);
                buffer += itemSize * 2;
            }
        }
        result->displayList = header->unk_00;
        result->size = total;
        func_1510CE60(result->displayList, 0, 1, 0x3E, 0);
        return result;
    }
}
typedef s32 (*Game168A90Callback)(void);

void func_1513B798(void *arg0) {
    Game168A90Allocated *object = arg0;
    u8 ret = 0;

    if ((object->params.flags & 1) != 0) {
        object->params.timer -= D_800BE9E4;
        if (object->params.timer < 0) {
            ret = 1;
        }
    }
    if ((ret == 0) && (object->params.updateCallback != -1) && (D_80089C18[object->params.updateCallback]() == 0)) {
        ret = 1;
    }
    if (ret) {
        func_1516972C(arg0);
    }
}
typedef s32 (*Game168A90RenderCallback)(void *, s16);

typedef struct Game168A90Command {
    u32 word0;
    u32 word1;
} Game168A90Command;

Game168A90Command *func_1513B83C(Game168A90Command *arg0, Game168A90Allocated *arg1, s16 arg2) {
    if ((arg1->params.flags & 2) && !(arg1->params.viewMask & (1 << arg2))) {
        return arg0;
    }
    if (arg1->params.renderCallback != -1 && D_80089C28[arg1->params.renderCallback](arg1, arg2) == 0) {
        return arg0;
    }
    { Game168A90Command *command = arg0++; command->word0 = 0xDA380003; command->word1 = (u32)((u8 *)arg1 + (D_800BE9C0 << 6) + 0x78); }
    { Game168A90Command *command = arg0++; command->word0 = 0xDB060004; command->word1 = *(s32 *)((u8 *)arg1 + (D_800BE9C0 << 4) + (arg2 * 4) + 0x58); }
    { Game168A90Command *command = arg0++; command->word0 = 0xDE000000; command->word1 = arg1->displayList; }
    return arg0;
}
void func_150A7B80(void *);

s32 func_1513B968(s32 arg0, s16 arg1) {
    func_150A7B80(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0x78);
    return 1;
}
void func_100043B4(void *arg0, s32 arg1);

void func_1513B9A8(void *arg0) {
    func_100043B4(((Game168A90Allocated *)arg0)->source, 4);
    func_15169804(arg0);
}
void func_1513B9DC(void *arg0) {
    func_100043B4(((Game168A90Allocated *)arg0)->source, 4);
    func_15169824(arg0);
}
typedef void (*Func_1513BA10)(void *);

void func_1513BA10(void *arg0) {
    D_80089C44[((Game168A90Allocated *)arg0)->params.kind](arg0);
}

void func_1513BA44(void *arg0) {
    D_80089C54[((Game168A90Allocated *)arg0)->params.kind](arg0);
}
void func_15109064(void *, void *, u8);
void func_151BA468(void *, void *, u8);

void func_1513BA78(void *arg0, void *arg1, u8 arg2) {
    switch (((Game168A90Allocated *)arg0)->params.kind) {
    case 1:
        func_15109064(arg0, arg1, arg2);
        return;
    case 2:
        func_151BA468(arg0, arg1, arg2);
        return;
    }
}
s32 func_1513BAD4(s32 arg0, s32 arg1) {
    return 0;
}
void *func_10022EC0(void *, const void *, u32);
void *func_1513B5E0(Game168A90SpawnParams *, u8, s32, u8, s32);

typedef struct Game168A90Vector5 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0C;
    f32 field_10;
} Game168A90Vector5;

void *func_1513BAE8(void) {
    Game168A90Allocated *ret;
    Game168A90SpawnParams sp38;
    Game168A90Vector5 sp24;

    sp38.updateCallback = 2;
    sp38.renderCallback = 5;
    sp38.timer = 0x12C;
    sp38.field_30 = 9;
    sp24.field_00 = 0.0f;
    sp24.field_04 = 0.0f;
    sp24.field_0C = 0.0f;
    sp24.field_10 = 0.0f;
    sp24.field_08 = 0.0f;
    sp38.flags = 0;
    sp38.field_34 = 0x1AE;
    sp38.field_08 = 1;
    sp38.field_0C = 0x220205;
    sp38.field_10 = 0x40600;
    sp38.field_24 = 0;
    sp38.field_25 = 0;
    sp38.field_14 = 1;
    sp38.field_18 = 0x36;
    sp38.field_1C = 0x80;
    sp38.field_20 = 0x20;
    sp38.kind = 3;
    ret = func_1513B5E0(&sp38, 1, 0x14, 0xFF, 1);
    if (ret != NULL) {
        if (ret->size != 0x1180) {
            func_1516972C(ret);
        } else {
            func_10022EC0((u8 *)ret + ret->size + 0xF8, &sp24, 0x14);
        }
    }
    return ret;
}
typedef struct { s32 first, count; } Game168A90Range;
typedef struct { s16 x, y, z, flag, u, v; u8 color[4]; } Game168A90Vertex;
/* Centre and vertex range of each of the nine patches.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A49C0[9] = {
    { -2098.139f, 1487.8055f, -2924.709f },
    { -4264.652f, 1487.8055f, -1274.1654f },
    { -3964.0457f, 1487.8055f, 1661.5109f },
    { -1169.4988f, 1487.8055f, 3118.5642f },
    { 1248.1896f, 1487.8055f, 3113.1545f },
    { 3550.895f, 1487.8055f, 2111.7466f },
    { 3954.7395f, 1487.8055f, -1754.5244f },
    { 2220.1824f, 1487.8055f, -2979.1628f },
    { -26.41471f, 1261.8988f, -402.8878f },
};
static const Game168A90Range D_800A4A2C[9] = {
    { 0, 12 },
    { 12, 16 },
    { 28, 16 },
    { 44, 16 },
    { 60, 16 },
    { 76, 16 },
    { 92, 16 },
    { 108, 16 },
    { 124, 16 },
};
f32 func_15047D60(f32);
Vec3f *func_15144B34(s32);
f32 sqrtf(f32);
__pragma(1, sqrtf);

s32 func_1513BBFC(Game168A90Allocated *owner, s16 arg1) {
    Game168A90Vector5 *state;
    Vec3f *position;
    f32 width, height, wrapX, wrapY;
    s32 i, j;

    func_1513B968((s32)owner, arg1);
    state = (Game168A90Vector5 *)((u8 *)owner + owner->size + 0xF8);
    width = func_15047D60(state->field_0C) * 1.21f + 2.854f;
    height = func_15047D60(state->field_10) * 1.9940001f + 8.328f;
    position = func_15144B34(arg1);
    wrapX = state->field_00 - (f32)(s32)(state->field_00 * 0.0009765625f) * 1024.0f;
    wrapY = state->field_04 - (f32)(s32)(state->field_04 * 0.0009765625f) * 1024.0f;
    for (i = 0; i < 9; i++) {
        f32 dx, dz, basisX, basisZ;

        dx = D_800A49C0[i].x - position->x;
        dz = D_800A49C0[i].z - position->z;
        if (dx != 0.0f || dz != 0.0f) {
            f32 inverse = 1.0f / sqrtf(dx * dx + dz * dz);
            basisX = dz * inverse;
            basisZ = -dx * inverse;
        } else {
            basisX = 1.0f;
            basisZ = 0.0f;
        }
        for (j = D_800A4A2C[i].first; j < D_800A4A2C[i].first + D_800A4A2C[i].count; j++) {
            Game168A90Vertex *vertex;
            f32 vx, vy, vz, deltaX, deltaY, deltaZ;

            vertex = *(Game168A90Vertex **)((u8 *)owner + D_800BE9C0 * 16 + arg1 * 4 + 0x58) + j;
            vx = vertex->x;
            vy = vertex->y;
            vz = vertex->z;
            deltaX = vx - D_800A49C0[i].x;
            deltaY = vy - D_800A49C0[i].y;
            deltaZ = vz - D_800A49C0[i].z;
            vertex->u = (deltaX * basisX + deltaZ * basisZ) * width - wrapX;
            vertex->v = deltaY * height - wrapY;
        }
    }
    return 1;
}

/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 func_15144B68(f32);                             /* extern */

s32 func_1513BEB0(u8 *arg0) {
    f32 temp_fv0;
    u8 *temp_s0;

    temp_s0 = arg0;
    temp_s0 += *(s32 *)((u8 *)arg0 + 0x50);
    temp_s0 += 0xF8;
    *(f32 *)((u8 *)temp_s0 + 8) = (f32) (*(f32 *)(temp_s0 + 8) + (0.037f * D_800BE9A4));
    temp_fv0 = func_15144B68(*(f32 *)((u8 *)temp_s0 + 8));
    *(f32 *)((u8 *)temp_s0 + 8) = temp_fv0;
    *(f32 *)((u8 *)temp_s0 + 0) = (f32) (*(f32 *)((u8 *)temp_s0 + 0) + (1.9f * D_800BE9A4));
    *(f32 *)((u8 *)temp_s0 + 4) = (f32) (func_15047D60(temp_fv0) * 77.3f);
    *(f32 *)((u8 *)temp_s0 + 0xC) = (f32) (*(f32 *)((u8 *)temp_s0 + 0xC) + (0.019000001f * D_800BE9A4));
    *(f32 *)((u8 *)temp_s0 + 0x10) = (f32) (*(f32 *)((u8 *)temp_s0 + 0x10) + (0.010000001f * D_800BE9A4));
    *(f32 *)((u8 *)temp_s0 + 0xC) = func_15144B68(*(f32 *)((u8 *)temp_s0 + 0xC));
    *(f32 *)((u8 *)temp_s0 + 0x10) = func_15144B68(*(f32 *)((u8 *)temp_s0 + 0x10));
    if (*(f32 *)((u8 *)temp_s0 + 0) > 4096.0f) {
        do {
            *(f32 *)((u8 *)temp_s0 + 0) = (f32) (*(f32 *)((u8 *)temp_s0 + 0) - 4096.0f);
        } while (*(f32 *)((u8 *)temp_s0 + 0) > 4096.0f);
    }
    if (*(f32 *)((u8 *)temp_s0 + 0) < 0.0f) {
        do {
            *(f32 *)((u8 *)temp_s0 + 0) = (f32) (*(f32 *)((u8 *)temp_s0 + 0) + 4096.0f);
        } while (*(f32 *)((u8 *)temp_s0 + 0) < 0.0f);
    }
    if (*(f32 *)((u8 *)temp_s0 + 4) > 4096.0f) {
        do {
            *(f32 *)((u8 *)temp_s0 + 4) = (f32) (*(f32 *)((u8 *)temp_s0 + 4) - 4096.0f);
        } while (*(f32 *)((u8 *)temp_s0 + 4) > 4096.0f);
    }
    if (*(f32 *)((u8 *)temp_s0 + 4) < 0.0f) {
        do {
            *(f32 *)((u8 *)temp_s0 + 4) = (f32) (*(f32 *)((u8 *)temp_s0 + 4) + 4096.0f);
        } while (*(f32 *)((u8 *)temp_s0 + 4) < 0.0f);
    }
    return 1;
}

s32 func_15108AB4(u8 *);
s32 func_15108C38(u8 *);
s32 func_150F2480(u8 *);
s32 func_15108D24(u8 *, s32);
s32 func_151BA084(void *, s16);
s32 func_15109120(u8 *, s16);
s32 func_150F2518(u8 *, s32);

/*
 * This unit's complete .data section, 0x80089BC0-0x80089C64 plus end-of-object
 * padding to 0x80089C70: two display lists that native code does not reference
 * (the records at 0x8008C004 and 0x8008C5B4, which carry this unit's
 * callbacks, point at them) and four callback tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_80089BC0[] = {
    gsDPPipeSync(),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetColorDither(G_CD_NOISE),
    gsDPSetAlphaDither(G_AD_NOISE),
    gsSPMatrix(&D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx D_80089C08[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

s32 (*D_80089C18[])(void) = {
    (Game168A90Callback)func_15108AB4,
    (Game168A90Callback)func_15108C38,
    (Game168A90Callback)func_1513BEB0,
    (Game168A90Callback)func_150F2480,
};
s32 (*D_80089C28[])(void *, s16) = {
    (Game168A90RenderCallback)func_1513B968,
    (Game168A90RenderCallback)func_15108D24,
    (Game168A90RenderCallback)func_1513BAD4,
    (Game168A90RenderCallback)func_151BA084,
    (Game168A90RenderCallback)func_15109120,
    (Game168A90RenderCallback)func_1513BBFC,
    (Game168A90RenderCallback)func_150F2518,
};
void (*D_80089C44[])(void *) = {
    (Func_1513BA10)func_1513B9A8,
    (Func_1513BA10)func_1513B9A8,
    (Func_1513BA10)func_1513B9A8,
    (Func_1513BA10)func_1513B9A8,
};
void (*D_80089C54[])(void *) = {
    (Func_1513BA10)func_1513B9DC,
    (Func_1513BA10)func_1513B9DC,
    (Func_1513BA10)func_1513B9DC,
    (Func_1513BA10)func_1513B9DC,
};
