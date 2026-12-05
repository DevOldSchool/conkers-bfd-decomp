#include "types.h"

/*
 * Reviewed source unit: src/game/game_44C40.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

void func_100226F0(void *, s32);
void func_1509BA04(s32);
void func_1509C120(void);
void func_150A00F0(void);
extern f32 D_800968C0;
extern f32 D_800D2DB0;
extern s8 D_800D2E41;
extern s8 D_800D2E42;
extern s8 D_800D2E44;
extern void *D_800D2E4C;
extern u8 D_800D2E50[];
extern u8 D_800D2E60[];
extern u8 D_800D2E70[];
extern u8 D_800D2F48[];
extern s32 D_800D3858;

void func_15017790(void) {
    func_1509C120();
    func_100226F0(D_800D2E4C, 0x1B);
    func_100226F0(D_800D2E50, 0x10);
    func_100226F0(D_800D2E60, 9);
    func_100226F0(D_800D2E70, 0xCC);
    D_800D2E44 = 0;
}
void func_150177F8(void) {
    func_1509BA04(1);
    func_100226F0(D_800D2F48, 0xC);
    func_150A00F0();
    D_800D2DB0 = D_800968C0;
    D_800D2E41 = 0xA;
    D_800D2E42 = 6;
    D_800D3858 = 0;
    D_800D2E44 = 0;
}
typedef struct Game44C40Node {
    u16 flags;
    s16 value;
} Game44C40Node;

void func_1509B4A0(s16, s32);
Game44C40Node *func_1509B704(s16);
extern s32 D_800BE9F0;
extern u8 D_800D2F3C;
extern s16 *D_800D2F40;

void func_15017868(void) {
    s32 index;
    s32 offset;
    Game44C40Node *node;

    index = 0;
    offset = 0;
    if ((s32) D_800D2F3C > 0) {
        do {
            node = func_1509B704(*(s16 *) ((u8 *) D_800D2F40 + offset));
            if ((node != 0) && (node->flags & 0x1000)) {
                node->value = (s16) D_800BE9F0;
            }
            index += 1;
            offset += 2;
        } while (index < (s32) D_800D2F3C);
    }
    func_1509BA04(0);
    func_1509B4A0(*(s16 *) ((u8 *) &D_800BE9F0 + 2), 1);
}
typedef struct Game44C40Entry {
    u8 pad0[0x15];
    u8 type;
    u8 pad16;
    u8 mode;
    u8 pad18[8];
    s32 state;
    u8 pad24[0x10];
} Game44C40Entry;

void *func_10003C40(s32, s32, s32, s32);
void func_15017B20(s32, s32);
s32 func_1502B7F0(s32 *, s32, ...);
extern u32 D_800D3094;
extern s32 D_800D3098;
extern u8 D_800D30D0[];
extern u8 D_800D30F0[];
extern s32 *D_800D3270;
extern s32 D_800D3274;

void func_15017930(s32 arg0) {
    s32 offset;
    u32 index;
    s32 type;
    Game44C40Entry *entry;
    u32 count;

    D_800D3094 = func_1502B7F0(&D_800D3098, 3, 12, arg0, 5);
    count = D_800D3094 / sizeof(Game44C40Entry);
    D_800D3094 = count;
    func_15017B20(D_800D3098, count);
    D_800D3274 = 0;
    D_800D3270 = 0;
    index = 0;
    if (D_800D3094 != 0) {
        offset = 0;
        do {
            index++;
            entry = (Game44C40Entry *)((u8 *)D_800D3098 + offset);
            if ((entry->type >> 2) == 1 && (entry->mode == 2 || entry->mode == 0 || entry->mode == 6)) {
                D_800D3274++;
            }
            // RULE-EXCEPTION: direct read beside its copy, the reference loads entry->type again after the D_800D3274 store (0x15017A08 lbu $a0,0x15($v1)); assigning type before the first test scores 650 and testing without the local scores 20
            type = entry->type >> 2;
            if (type == 2 || type == 7) {
                entry->state = 0;
            }
            offset += sizeof(Game44C40Entry);
        } while (index < D_800D3094);
    }
    if (D_800D3274 != 0) {
        D_800D3270 = func_10003C40(D_800D3274 * 4, 1, 0, 0);
        if (D_800D3270 != NULL) {
            s32 *out = D_800D3270;

            index = 0;
            if (D_800D3094 != 0) {
                offset = 0;
                do {
                    index++;
                    entry = (Game44C40Entry *)((u8 *)D_800D3098 + offset);
                    if ((entry->type >> 2) == 1 && (entry->mode == 2 || entry->mode == 0 || entry->mode == 6)) {
                        *out = offset + D_800D3098;
                        out++;
                    }
                    offset += sizeof(Game44C40Entry);
                } while (index < D_800D3094);
            }
        }
    }
    func_100226F0(D_800D30F0, 0x180);
    func_100226F0(D_800D30D0, 0x20);
}

typedef struct {
    s16 x, y, z;
    s16 sizeX, sizeY, sizeZ;
    f32 angleX, angleY;
    u8 pad14;
    u8 flags;
    u8 flags16;
    u8 unk_17[0x1D];
} Game15017FA4Shape;

typedef struct {
    u64 mask[3];
    u8 count;
    u8 unk_19;
    s16 minX, maxX, minY, maxY, minZ, maxZ;
} Game15017FA4Bounds;

void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A7A48(void *, void *, void *);
void func_150A7CB0(void *, f32, f32, f32);
void func_150A7DA0(void *, f32, f32, f32);
void func_150A8050(void *, f32, f32, f32);

void func_150A0D14(void *);
void func_15017FA4(Game15017FA4Shape *arg0, Game15017FA4Bounds *arg1);
extern Game15017FA4Bounds *D_800D309C;
extern u64 D_800D30A0[];
extern u64 D_800D30B8[];
void func_15017B20(s32 arg0, s32 arg1) {
    s32 i;
    s32 j;
    Game15017FA4Shape *entry;
    u64 *outerBits;
    u64 *innerBits;
    u64 *dest;
    u64 outerMask;
    u64 innerMask;

    D_800D309C = func_10003C40(arg1 * sizeof(Game15017FA4Bounds), 1, 1, 0);
    for (i = 0; i < arg1; i++) {
        func_150A0D14((Game15017FA4Shape *) arg0 + i);
        func_15017FA4((Game15017FA4Shape *) arg0 + i, &D_800D309C[i]);
    }
    func_100226F0(D_800D30A0, 0x18);
    for (i = 0; i < arg1; i++) {
        entry = (Game15017FA4Shape *) arg0 + i;
        if (((entry->flags & 3) == 3 || (entry->flags16 & 8)) && !(entry->flags16 & 4)) {
            D_800D30A0[i >> 6] |= (u64)1 << (i & 0x3F);
        }
    }
    func_100226F0(D_800D30B8, 0x18);
    for (i = 0; i < arg1; i++) {
        entry = (Game15017FA4Shape *) arg0 + i;
        if ((entry->flags & 3) != 3 && !(entry->flags16 & 8) && !(entry->flags16 & 4)) {
            D_800D30B8[i >> 6] |= (u64)1 << (i & 0x3F);
        }
    }
    outerBits = D_800D30B8;
    outerMask = 1;
    for (i = 0; i < arg1; i++) {
        innerBits = D_800D30B8;
        D_800D309C[i].count = 0;
        if (*outerBits & outerMask) {
            innerMask = 1;
            dest = &D_800D309C[i].mask[0];
            func_100226F0(D_800D309C[i].mask, 0x18);
            for (j = 0; j < arg1; j++) {
                if (*innerBits & innerMask) {
                    if (((D_800D309C[j].minX >= D_800D309C[i].minX && D_800D309C[j].minX < D_800D309C[i].maxX) || (D_800D309C[j].minX < D_800D309C[i].minX && D_800D309C[i].minX < D_800D309C[j].maxX) ||
                         (D_800D309C[i].minX < D_800D309C[j].maxX && D_800D309C[j].maxX < D_800D309C[i].maxX)) &&
                        ((D_800D309C[j].minY >= D_800D309C[i].minY && D_800D309C[j].minY < D_800D309C[i].maxY) || (D_800D309C[j].minY < D_800D309C[i].minY && D_800D309C[i].minY < D_800D309C[j].maxY) ||
                         (D_800D309C[i].minY < D_800D309C[j].maxY && D_800D309C[j].maxY < D_800D309C[i].maxY)) &&
                        ((D_800D309C[j].minZ >= D_800D309C[i].minZ && D_800D309C[j].minZ < D_800D309C[i].maxZ) || (D_800D309C[j].minZ < D_800D309C[i].minZ && D_800D309C[i].minZ < D_800D309C[j].maxZ) ||
                         (D_800D309C[i].minZ < D_800D309C[j].maxZ && D_800D309C[j].maxZ < D_800D309C[i].maxZ))) {
                        *dest |= innerMask;
                        D_800D309C[i].count++;
                    }
                }
                innerMask <<= 1;
                if (innerMask == 0) {
                    innerBits++;
                    dest++;
                    innerMask = 1;
                }
            }
        }
        outerMask <<= 1;
        if (outerMask == 0) {
            outerBits++;
            outerMask = 1;
        }
    }
}

void func_15017FA4(Game15017FA4Shape *arg0, Game15017FA4Bounds *arg1) {
    s32 i;
    s32 shape;
    s32 invalid;
    s32 minX, maxX, minY, maxY, minZ, maxZ;
    f32 transform[4][4];
    f32 rotation[4][4];
    f32 signX, signY, signZ;
    f32 x, y, z;

    invalid = 0;
    shape = arg0->flags & 3;
    switch (shape) {
    default:
        invalid = 1;
        break;
    case 0:
        func_150A7DA0(rotation, 0.0f, 1.0f, 0.0f);
        func_150A7CB0(transform, arg0->sizeX, arg0->sizeY * 0.5f, arg0->sizeX);
        func_150A7A48(rotation, transform, transform);
        func_150A8050(rotation, arg0->angleX, arg0->angleY, 0.0f);
        func_150A7A48(transform, rotation, transform);
        break;
    case 1:
        func_150A7CB0(transform, arg0->sizeX, arg0->sizeX, arg0->sizeX);
        break;
    case 2:
        func_150A7DA0(rotation, 0.0f, 1.0f, 0.0f);
        func_150A7CB0(transform, arg0->sizeX, arg0->sizeY * 0.5f, arg0->sizeZ);
        func_150A7A48(rotation, transform, transform);
        func_150A8050(rotation, arg0->angleX, arg0->angleY, 0.0f);
        func_150A7A48(transform, rotation, transform);
        break;
    }
    minZ = 0;
    minY = 0;
    minX = 0;
    maxZ = 0;
    maxY = 0;
    maxX = 0;
    if (!invalid) {
        for (i = 0; i < 8; i++) {
            if (i & 1) {
                signX = 1.0f;
            } else {
                signX = -1.0f;
            }
            if (i & 2) {
                signY = 1.0f;
            } else {
                signY = -1.0f;
            }
            if (i & 4) {
                signZ = 1.0f;
            } else {
                signZ = -1.0f;
            }
            func_150A7960(transform, signX, signY, signZ, &x, &y, &z);
            if (x < minX) {
                minX = x;
            } else if (maxX < x) {
                maxX = x;
            }
            if (y < minY) {
                minY = y;
            } else if (maxY < y) {
                maxY = y;
            }
            if (z < minZ) {
                minZ = z;
            } else if (maxZ < z) {
                maxZ = z;
            }
        }
    }
    arg1->minX = arg0->x + minX;
    arg1->maxX = arg0->x + maxX;
    arg1->minY = arg0->y + minY;
    arg1->maxY = arg0->y + maxY;
    arg1->minZ = arg0->z + minZ;
    arg1->maxZ = arg0->z + maxZ;
}
