#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1B4A90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_clipping_resource_families.md
 */

typedef struct Game1B4A90Child {
    u32 fixed[2][16];
    f32 rotationX, rotationY, rotationZ, speed;
    f32 translation;
    s16 elapsed, duration;
    u8 mode;
    u8 pad99[7];
} Game1B4A90Child;
typedef struct Game1B4A90Owner {
    u8 pad0[0x10];
    u32 fixed[2][16];
    f32 x, y, z;
    f32 scaleYZ, scaleX;
    Game1B4A90Child *children;
    s16 timer, duration;
} Game1B4A90Owner;

void *func_10003C40(s32, s32, s32, s32);

void func_151875E0(f32 arg0, f32 arg1, f32 arg2, s32 arg3,
                   s32 arg4, s32 arg5, f32 arg6, f32 arg7) {
    Game1B4A90Owner *owner;
    s32 i;

    owner = func_15167A68(6, 0, 0xB0, 1, 0xFF, 1);
    if (owner != NULL) {
        owner->children = func_10003C40(0x780, 1, 2, 1);
        if (owner->children == NULL) {
            func_1516972C(owner);
            return;
        }
        owner->x = arg0;
        owner->y = arg1;
        owner->z = arg2;
        owner->timer = 0;
        owner->duration = arg4;
        owner->scaleYZ = arg6;
        owner->scaleX = arg7;
        for (i = 0; i < 12; i++) {
            if (i < 4) {
                owner->children[i].rotationX = 7U - (func_150ADA20() & 15U);
                owner->children[i].rotationY = 0.0f;
                owner->children[i].rotationZ = (func_150ADA20() & 63U) + (i * 90 - 30);
                owner->children[i].mode = 0;
            } else if (i < 8) {
                owner->children[i].rotationX = 0.0f;
                owner->children[i].rotationY = (func_150ADA20() & 63U) + (i * 90 - 570);
                owner->children[i].rotationZ = 7U - (func_150ADA20() & 15U);
                owner->children[i].mode = 0;
            } else {
                owner->children[i].rotationX = (func_150ADA20() & 63U) + (i * 90 - 30);
                owner->children[i].rotationY = 97U - (func_150ADA20() & 15U);
                owner->children[i].rotationZ = 0.0f;
                owner->children[i].mode = 1;
            }
            if (arg3 >= 4) {
                owner->children[i].speed = func_150ADA20() % (u32)(arg3 >> 2) + arg3;
            } else {
                owner->children[i].speed = (f32)arg3;
            }
            owner->children[i].translation = func_150ADA20() & 15U;
            owner->children[i].elapsed = 0;
            owner->children[i].duration = arg4 - (func_150ADA20() & arg5);
        }
    }
}

void func_10004074(s32);
extern s32 D_800BE9E4;

void func_15187978(Game1B4A90Owner *owner) {
    s32 i;

    if (owner->timer < 0) {
        func_10004074((s32)owner->children);
        func_1516972C(owner);
        return;
    }
    owner->timer += D_800BE9E4;
    if (owner->duration < owner->timer) {
        owner->timer = -10;
        return;
    }
    if (owner->timer >= 0) {
        for (i = 0; i < 12; i++) {
            if (owner->children[i].elapsed < owner->children[i].duration) {
                owner->children[i].elapsed += D_800BE9E4;
                if (owner->children[i].duration < owner->children[i].elapsed) {
                    owner->children[i].elapsed = owner->children[i].duration;
                }
                owner->children[i].translation += owner->children[i].speed -
                    owner->children[i].speed / 3.0f * owner->children[i].elapsed / owner->children[i].duration;
            }
        }
    }
}
typedef struct Game1B4A90Command { u32 opcode, value; } Game1B4A90Command;

/* This unit's complete .data section, 0x8008D4F0-0x8008D57C plus end-of-object
 * padding to 0x8008D580. Evidence: docs/evidence/data-layout/game_unit_data.md
 */
extern Mtx D_80089470;

Gfx D_8008D4F0[] = {
    gsSPTexture(0, 0, 0, 0, G_OFF),
    gsDPPipeSync(),
    gsDPSetCombineLERP(PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0,
                       PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0),
    gsSPClearGeometryMode(G_CULL_BOTH | G_LIGHTING),
    gsDPSetOtherMode(G_AD_NOISE | G_CD_NOISE | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PIXEL | G_RM_ZB_XLU_SURF | G_RM_ZB_XLU_SURF2),
    gsSPEndDisplayList(),
};

Gfx D_8008D520[] = {
    gsSPMatrix(&D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

Vtx D_8008D538[] = {
    { { { -625, 0, 0 }, 0, { 0, 0 }, { 255, 255, 255, 16 } } },
    { { { 625, 31, 0 }, 0, { 0, 0 }, { 255, 255, 255, 255 } } },
    { { { 625, -31, 31 }, 0, { 0, 0 }, { 255, 255, 255, 255 } } },
    { { { 625, -31, -31 }, 0, { 0, 0 }, { 255, 255, 255, 255 } } },
};

void func_150A7790(void *, s32);
void func_150A7A48(void *, void *, void *);
void func_150A7DA0(void *, f32, f32, f32);
void func_150A8050(void *, f32, f32, f32);
void func_15187D6C(f32 matrix[4][4], f32 x, f32 y, f32 z);
void func_151EFD00(f32 *, void *);
extern u8 D_800BE9C0;

Game1B4A90Command *func_15187A98(Game1B4A90Command *cursor, Game1B4A90Owner *arg1, s32 arg2) {
    s32 index, offset;
    f32 matrix[4][4];
    f32 rotation[4][4];

    if (arg1->timer >= 0) {
        func_150A7DA0(matrix, arg1->x, arg1->y, arg1->z);
        func_151EFD00(&matrix[0][0], arg1->fixed[D_800BE9C0]);
        for (index = 0, offset = 0; index != 12; index++, offset += 0xA0) {
            Game1B4A90Child *child;
            // RULE-EXCEPTION: compiler-deleted, dead initialiser gives primColor its first appearance before duration so uopt colours it v1 at 0x15187C24 (move v1,s0) as the reference does; without it 55 (other initial values such as cursor also score 0)
            Game1B4A90Command *primColor = NULL;
            // RULE-EXCEPTION: compiler-deleted, dead initialiser orders loadMatrix before duration so duration gets a1 at 0x15187C30 (lh a1,150(v0)); without it 40 (other initial values such as cursor also score 0)
            Game1B4A90Command *loadMatrix = NULL;
            { Game1B4A90Command *command = cursor++; command->opcode = 0xDA380003; command->value = (u32)arg1->fixed[D_800BE9C0]; }
            func_150A7DA0(matrix,
                ((Game1B4A90Child *)((u8 *)arg1->children + offset))->translation, 0.0f, 0.0f);
            matrix[0][0] *= arg1->scaleX;
            matrix[1][1] *= arg1->scaleYZ;
            matrix[2][2] *= arg1->scaleYZ;
            {
                child = (Game1B4A90Child *)((u8 *)arg1->children + offset);
                if (child->mode == 0) {
                    func_150A8050(rotation, child->rotationX, child->rotationY, child->rotationZ);
                } else {
                    func_15187D6C(rotation, child->rotationX, child->rotationY, child->rotationZ);
                }
            }
            func_150A7A48(matrix, rotation, matrix);
            func_150A7790(matrix, (s32)arg1->children[index].fixed[D_800BE9C0]);
            {
                s32 alpha;
                {
                    s32 duration;
                    child = (Game1B4A90Child *)((u8 *)arg1->children + offset);
                    duration = child->duration;
                    alpha = (duration - child->elapsed) * 255 / duration;
                }
                primColor = cursor++; primColor->opcode = _SHIFTL(0xFA, 24, 8) | _SHIFTL(1, 8, 8) | _SHIFTL(0, 0, 8); primColor->value = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8);
            }
            loadMatrix = cursor++; loadMatrix->opcode = 0xDA380001; loadMatrix->value = (u32)arg1->children[index].fixed[D_800BE9C0];
            { Game1B4A90Command *command = cursor++; command->opcode = 0x01004008; command->value = (u32)D_8008D538; }
            { Game1B4A90Command *command = cursor++; command->opcode = 0x05000204; command->value = 0; }
            { Game1B4A90Command *command = cursor++; command->opcode = 0x05000206; command->value = 0; }
            { Game1B4A90Command *command = cursor++; command->opcode = 0x05000406; command->value = 0; }
        }
    }
    return cursor;
}

f32 func_15047D60(f32);
f32 func_15047C00(f32);
void func_151EFE00(void *);

void func_15187D6C(f32 matrix[4][4], f32 x, f32 y, f32 z) {
    static f32 D_8008D578 = 0.017453292f;
    f32 sx, cx, sz, sy, cy, cz;

    x *= D_8008D578;
    y *= D_8008D578;
    z *= D_8008D578;
    sx = func_15047D60(x);
    cx = func_15047C00(x);
    sy = func_15047D60(y);
    cy = func_15047C00(y);
    sz = func_15047D60(z);
    cz = func_15047C00(z);
    func_151EFE00(matrix);
    matrix[1][2] = sx;
    matrix[0][0] = cy * cz - sx * sy * sz;
    matrix[0][1] = cy * sz + sx * sy * cz;
    matrix[0][2] = -sy * cx;
    matrix[1][0] = -cx * sz;
    matrix[1][1] = cx * cz;
    matrix[2][0] = sy * cz + sx * cy * sz;
    matrix[2][1] = sy * sz - sx * cy * cz;
    matrix[2][2] = cx * cy;
}
