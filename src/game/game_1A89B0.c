#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1A89B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_sorted_record_object_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1517BBAC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern s16 D_800DD470[];
extern void *D_800DBFF0;
extern u8 D_8008CEB0;
extern u8 D_80095CE1[];
extern u8 D_800DDD1C;
extern s32 D_8003809C;
extern s32 D_800DD478[];
extern s32 D_800DDA90;
extern s32 D_800DDD58;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 pad7;
    u16 unk8;
    u16 unkA;
    f32 unkC;
} Game1A89B0Record;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    s8 unkC;
    s8 unkD;
} Game1A89B0Position;

extern Game1A89B0Record D_800DDD28[];

void func_10004074(s32);
void func_10006240(s32, s32, s32);
s32 func_151EF610();
s32 func_1517D074(Gfx *, s16, s16, s16, f32, s32, s32, u8, u8, s32);
void func_1517D578(s16, s16, s16, f32, s32, s32, u8);

s32 func_1517B500(Game1A89B0Position *arg0, Game1A89B0Position *arg1, s32 *arg2, s16 arg3) {
    s32 diff;
    s32 limit;
    s32 rand1;

    *arg2 = (*arg2 * 3) / 2;
    limit = D_80095CE1[arg0->unk8 * 10] << 8;
    if (*arg2 >= limit) {
        *arg2 -= limit;
    }
    arg1->unk0 = arg0->unk0;
    arg1->unk2 = arg0->unk2;
    arg1->unk4 = arg0->unk4;
    diff = 0x29 - arg0->unkD;
    if (diff == 0) {
        arg0->unkD = (arg0->unkD - (func_151EF610() % 8)) + 4;
    } else if (diff < 0) {
        rand1 = func_151EF610();
        arg0->unkD = ((arg0->unkD - ((func_151EF610() % -diff) >> 1)) - (rand1 % 8)) + 4;
    } else {
        rand1 = func_151EF610();
        arg0->unkD += ((func_151EF610() % diff) >> 1) + (rand1 % 8) - 4;
    }
    arg1->unk0 = arg0->unk0;
    arg1->unk2 = arg0->unk2;
    arg1->unk4 = arg0->unk4;
    return 0;
}
s32 func_1517B6E8(void *arg0, void *arg1, s32 *arg2, u8 *arg3) {
    s32 temp_t1;

    if ((*arg2) >= 0x600) {
        *(s16 *)((u8 *)arg1 + 2) = (s16) ((*(s16 *)((u8 *)arg0 + 2) + ((*arg2) >> 6)) - 0x18);
        *(s16 *)((u8 *)arg1 + 0) = (s16) ((*(s16 *)((u8 *)arg0 + 0) + ((s32) *arg2 >> 8)) - 6);
        temp_t1 = (s32) ((s32) (*arg3 << 7) / (s32) (((s32) *arg2 >> 6) - 0x17)) >> 4;
        if (temp_t1 < (s32) *arg3) {
            *arg3 = (u8) temp_t1;
        }
        *arg2 = 0x600;
    } else {
        *(s16 *)((u8 *)arg1 + 0) = (s16) *(s16 *)((u8 *)arg0 + 0);
        *(s16 *)((u8 *)arg1 + 2) = (s16) *(s16 *)((u8 *)arg0 + 2);
    }
    *(s16 *)((u8 *)arg1 + 4) = (s16) *(s16 *)((u8 *)arg0 + 4);
    return 0;
}
s32 func_1517B7A8(void *arg0, void *arg1, s32 *arg2, s32 arg3) {
    s32 temp_v0;

    temp_v0 = *arg2;
    if (temp_v0 >= 0x300) {
        if (temp_v0 >= 0x501) {
            *arg2 = temp_v0 - 0x200;
        } else {
            *arg2 = 0x300;
        }
    }
    *(s16 *)((u8 *)arg1 + 0) = (s16) *(s16 *)((u8 *)arg0 + 0);
    *(s16 *)((u8 *)arg1 + 2) = (s16) *(s16 *)((u8 *)arg0 + 2);
    *(s16 *)((u8 *)arg1 + 4) = (s16) *(s16 *)((u8 *)arg0 + 4);
    return 0;
}
s32 func_1517B7F8(void *arg0, void *arg1, s32 *arg2, s32 arg3) {
    s32 temp_v1;
    s32 temp_v0;

    temp_v0 = *arg2;
    if (temp_v0 >= 0xD00) {
        return 1;
    }
    temp_v1 = temp_v0 - 0x600;
    if (temp_v0 >= 0x100) {
        temp_v1 = 0x190000 - (temp_v1 * temp_v1);
        *(s16 *)((u8 *)arg1 + 2) = (s16) (*(s16 *)((u8 *)arg0 + 2) + (temp_v1 / 7680));
        temp_v0 = *arg2;
        if (temp_v0 >= 0x200) {
            if (temp_v0 >= 0xA01) {
                *arg2 = temp_v0 - 0x800;
            } else {
                *arg2 = 0x200;
            }
        }
    } else {
        *(s16 *)((u8 *)arg1 + 2) = (s16) *(s16 *)((u8 *)arg0 + 2);
    }
    *(s16 *)((u8 *)arg1 + 0) = (s16) *(s16 *)((u8 *)arg0 + 0);
    *(s16 *)((u8 *)arg1 + 4) = (s16) *(s16 *)((u8 *)arg0 + 4);
    return 0;
}
extern s32 D_8008CEB4;
extern Game1A89B0Position *D_800DDD18;

void func_1517B89C(s32 first, s32 last) {
    s32 left;
    s32 right;
    s32 pivot;

    left = first;
    if (first < last) {
        right = last;
        while (1) {
            if (D_8008CEB4 == 0) {
                pivot = D_800DDD18[last].unk0;
                while (D_800DDD18[left].unk0 < pivot && left < last) left++;
                while (pivot < D_800DDD18[right].unk0 && first < right) right--;
            } else {
                pivot = D_800DDD18[last].unk4;
                while (D_800DDD18[left].unk4 < pivot && left < last) left++;
                while (pivot < D_800DDD18[right].unk4 && first < right) right--;
            }
            if (left < right) {
                {
                    Game1A89B0Position swap = D_800DDD18[left];
                    D_800DDD18[left] = D_800DDD18[right];
                    D_800DDD18[right] = swap;
                }
                left++;
                right--;
            } else {
                break;
            }
        }
        {
            Game1A89B0Position pivotSwap = D_800DDD18[left];
            D_800DDD18[left] = D_800DDD18[last];
            D_800DDD18[last] = pivotSwap;
            func_1517B89C(first, left - 1);
            func_1517B89C(left + 1, last);
        }
    }
}
typedef struct Game1A89B0ActiveRecord {
    s32 data0, data4, data8;
    u8 active;
    u8 padD[3];
} Game1A89B0ActiveRecord;
typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u8 pad4[6];
} Game1A89B0TextureInfo;
typedef struct {
    s16 unk0;
    s16 unk2;
} Game1A89B0TexCoord;
typedef struct {
    s32 (*update)(Game1A89B0Position *, Vtx *, s32 *, u8 *);
    s32 unk4;
    s32 unk8;
} Game1A89B0Behavior;
typedef struct Game1A89B0CreationChoice {
    s16 creator;
    s16 count;
} Game1A89B0CreationChoice;

extern s32 D_800DDD10[];
extern u8 D_800BE9C0;
extern u32 D_800DDD0C;
extern s32 D_800DDD20;
extern Game1A89B0Behavior D_8008CEBC[];
extern Game1A89B0CreationChoice D_8008CF00[][8];
extern Game1A89B0TextureInfo D_80095CE0[];
extern s32 D_800BE9E4;
extern u8 D_800BEAC0;
extern Game1A89B0TexCoord D_800DDB80[];
extern u8 D_800DDBC0[];
extern u8 D_800DDBD0[];
extern u8 D_800DDBE0[];
extern u8 D_800DDBF0[];
extern s32 D_800DDC04;
extern s32 D_800DDC08;
extern u8 D_800DDC10[];
extern u32 D_800DDC40[];
extern u8 D_800DDC80[];
extern s16 D_800DDC90[];
void *func_10003C40(s32, s32, s32, s32);
s32 func_10003C6C(s32, s32, s32, s32, s32);
void func_100043B4(s32, s32);
void func_10004514(s32, s32, s32, s32);
s32 func_150AD9A0(s32, s32, s32);
void func_15170500(s32, s32, s32, s32, s32, s32, s32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1517BBAC CURRENT (20623) */
void func_1517BBAC(s32 x, s32 y, s32 z, s32 radius, f32 angle, s32 fadeX, s32 fadeY, s32 fadeZ) {
    s32 i;
    s32 low;
    s32 high;
    s32 count;
    s32 slot;
    s32 dist;
    s32 level;
    s32 dir;
    s32 axis;
    s32 fade;
    s16 maxX;
    s16 minX;
    s16 maxZ;
    s16 minZ;
    s32 size;
    s32 k;
    s32 limit;
    s32 height;
    s32 tex;
    s32 speed;
    s32 (*update)(Game1A89B0Position *, Vtx *, s32 *, u8 *);
    Game1A89B0ActiveRecord *record;
    Vtx *v;
    u32 j;
    f32 cosAngle;
    s16 sinScale;
    s16 scale;
    s16 dx;
    s16 dz;
    s16 left;

    D_800DDD58 = 0;
    dir = 1;
    axis = 1;
    maxX = x + radius;
    minX = x - radius;
    maxZ = z + radius;
    minZ = z - radius;
    high = D_800DDD20 - 1;
    low = 0;
    slot = 0;
    if ((angle > 45.0f && angle < 135.0f) || (angle > 225.0f && angle < 315.0f)) {
        axis = 0;
        if (angle > 180.0f) {
            dir = -1;
        }
    } else if (angle > 90.0f && angle < 270.0f) {
        dir = -1;
    }
    if (axis != D_8008CEB4) {
        D_8008CEB4 = axis;
        func_1517B89C(0, D_800DDD20 - 1);
    }
    while (low <= high) {
        slot = (low + high) / 2;
        if (axis == 0) {
            if (dir == 1) {
                if (minX < D_800DDD18[slot].unk0) {
                    high = slot - 1;
                } else if (D_800DDD18[slot].unk0 < minX) {
                    low = slot + 1;
                } else if (minX == D_800DDD18[slot].unk0) {
                    break;
                }
            } else {
                if (maxX < D_800DDD18[slot].unk0) {
                    high = slot - 1;
                } else if (D_800DDD18[slot].unk0 < maxX) {
                    low = slot + 1;
                } else if (maxX == D_800DDD18[slot].unk0) {
                    break;
                }
            }
        } else {
            if (dir == 1) {
                if (minZ < D_800DDD18[slot].unk4) {
                    high = slot - 1;
                } else if (D_800DDD18[slot].unk4 < minZ) {
                    low = slot + 1;
                } else if (minZ == D_800DDD18[slot].unk4) {
                    break;
                }
            } else {
                if (maxZ < D_800DDD18[slot].unk4) {
                    high = slot - 1;
                } else if (D_800DDD18[slot].unk4 < maxZ) {
                    low = slot + 1;
                } else if (maxZ == D_800DDD18[slot].unk4) {
                    break;
                }
            }
        }
    }
    for (i = 0; i < 15; i++) {
        D_800DDC40[i] = 0x7FFF;
    }
    i = slot;
    if ((axis == 0 && ((dir == 1 && i < D_800DDD20 && D_800DDD18[i].unk0 < maxX) ||
                       (dir == -1 && i >= 0 && minX < D_800DDD18[i].unk0))) ||
        (axis != 0 && ((dir == 1 && i < D_800DDD20 && D_800DDD18[i].unk4 < maxZ) ||
                       (dir == -1 && i >= 0 && minZ < D_800DDD18[i].unk4)))) {
        count = (D_800DDD20 < D_800DDD0C) ? D_800DDD20 : D_800DDD0C;
        if ((D_800DDD10[D_800BE9C0] = (s32)func_10003C40(count * 64, 4, 2, 0)) == 0) {
            return;
        }
    } else {
        D_800DDD10[D_800BE9C0] = 0;
        return;
    }
    for (count = 0; count < D_800DDD0C &&
         ((axis == 0 && ((dir == 1 && i < D_800DDD20 && D_800DDD18[i].unk0 < maxX) ||
                         (dir == -1 && i >= 0 && minX < D_800DDD18[i].unk0))) ||
          (axis != 0 && ((dir == 1 && i < D_800DDD20 && D_800DDD18[i].unk4 < maxZ) ||
                         (dir == -1 && i >= 0 && minZ < D_800DDD18[i].unk4))));
         i += dir) {
        dist = func_150AD9A0(D_800DDD18[i].unk0 - x, D_800DDD18[i].unk2 - y, D_800DDD18[i].unk4 - z);
        if (dist < radius) {
            slot = D_800DDD18[i].unk6 & 0xF;
            if (dist < D_800DDC40[slot]) {
                D_800DDC40[slot] = dist;
            }
            fade = func_150AD9A0(D_800DDD18[i].unk0 - fadeX, D_800DDD18[i].unk2 - fadeY, D_800DDD18[i].unk4 - fadeZ);
            if (fade > 140) {
                tex = count * 4;
                if (fade < 240) {
                    dist = radius - ((radius - dist) * (fade - 140)) / 100;
                }
                if (D_800DD478[slot * 26] == 0) {
                    record = &((Game1A89B0ActiveRecord *)&D_800DDA90)[slot];
                    if (record->data0 != 0) {
                        size = D_80095CE0[D_800DDBC0[slot]].unk1 * D_80095CE0[D_800DDBC0[slot]].unk2;
                        if ((record->data8 = func_10003C6C(record->data4, 1, 2, 1, 0)) != 0) {
                            if ((D_800DD478[slot * 26] = func_10003C6C(size, 4, 1, 0, 0)) != 0) {
                                func_10004514(record->data0, record->data8, record->data4, 1);
                                record->active = 1;
                                size = D_80095CE0[D_800DDBC0[slot]].unk2;
                                for (k = 1; k < 26; k++) {
                                    D_800DD478[slot * 26 + k] = D_800DD478[slot * 26 + k - 1] + size;
                                }
                            } else {
                                func_10004074(record->data8);
                            }
                        }
                    }
                } else if (((Game1A89B0ActiveRecord *)&D_800DDA90)[slot].active == 0) {
                    ((Game1A89B0ActiveRecord *)&D_800DDA90)[slot].active = 1;
                    func_100043B4(D_800DD478[slot * 26], 4);
                }
                v = &((Vtx *)D_800DDD10[D_800BE9C0])[tex];
                level = D_800DDC90[D_800DDD18[i].unk7];
                if (level < 0) {
                    level = 0;
                }
                if (D_800DD470[0] != 0) {
                    if (func_150AD9A0(D_800DDD18[i].unk0 - D_800DD470[0], D_800DDD18[i].unk2 - D_800DD470[1],
                                      D_800DDD18[i].unk4 - D_800DD470[2]) < 80 &&
                        D_800DDBC0[slot] == 0 && D_800DDD18[i].unkB != 0x21) {
                        D_800DDD18[i].unkB = 0x21;
                        func_15170500(D_800DDD18[i].unk0, D_800DDD18[i].unk2 + 0x44, D_800DDD18[i].unk4, 0, 0, 0xFF, 0);
                    }
                }
                if (D_800DDD18[i].unkB >= 0x21) {
                    if (D_800DDD18[i].unkB >= 0x22) {
                        D_800DDD18[i].unkB--;
                    }
                    v[3].v.flag = D_800DDD18[i].unkD;
                } else {
                    if (dist < 48 && D_800DDBC0[slot] == 0) {
                        D_800DDD18[i].unkB = 0x22;
                        func_15170500(D_800DDD18[i].unk0, D_800DDD18[i].unk2 + 0x44, D_800DDD18[i].unk4, 0, 0, 0xFF, 0);
                    }
                    v[3].v.flag = D_800DDD18[i].unkD;
                }
                v[2].v.flag = D_800DDD18[i].unkC;
                dist = (u32)(radius - dist) >> 1;
                if (dist > 255) {
                    dist = 255;
                }
                v[0].v.cn[3] = dist;
                update = D_8008CEBC[D_8008CF00[D_800DDC80[slot]][D_800DDD18[i].unkA].creator].update;
                if (update != NULL) {
                    if (update(&D_800DDD18[i], v, &level, &v[0].v.cn[3]) != 0) {
                        continue;
                    }
                } else {
                    v[0].v.ob[0] = D_800DDD18[i].unk0;
                    v[0].v.ob[1] = D_800DDD18[i].unk2;
                    v[0].v.ob[2] = D_800DDD18[i].unk4;
                }
                v[3].v.cn[0] = v[3].v.cn[1] = v[3].v.cn[2] = v[2].v.cn[0] = v[2].v.cn[1] = v[2].v.cn[2] =
                    v[1].v.cn[0] = v[1].v.cn[1] = v[1].v.cn[2] = v[0].v.cn[0] = v[0].v.cn[1] = v[0].v.cn[2] =
                        D_800DDD18[i].unk6 | 0x9F;
                v[1].v.cn[3] = v[2].v.cn[3] = v[3].v.cn[3] = v[0].v.cn[3];
                if (D_800DDD18[i].unkB >= 0x21) {
                    v[0].v.flag = D_800DDBE0[slot] + slot * 26;
                } else {
                    v[0].v.flag = slot * 26 + (level >> 8);
                }
                v[1].v.flag = D_800DDBF0[slot];
                ((Vtx *)D_800DDD10[D_800BE9C0])[tex + 1].v.tc[0] = ((Vtx *)D_800DDD10[D_800BE9C0])[tex + 2].v.tc[0] = D_800DDB80[slot].unk0;
                ((Vtx *)D_800DDD10[D_800BE9C0])[tex + 2].v.tc[1] = ((Vtx *)D_800DDD10[D_800BE9C0])[tex + 3].v.tc[1] = D_800DDB80[slot].unk2;
                count++;
            }
        }
    }
    D_800DDD58 = count;
    if (D_800BEAC0 == 0) {
        for (i = 0; i < 15; i++) {
            limit = (D_800DDBD0[i] << 8) - 1;
            if (limit > 256) {
                if ((1 << i) & D_800DDC04) {
                    if ((1 << i) & D_800DDC08) {
                        speed = func_151EF610() % 10;
                        if (speed == 0) {
                            D_800DDC10[i] |= func_151EF610() % 16;
                        } else if (speed == 1) {
                            D_800DDC10[i] &= func_151EF610() % 16;
                        } else {
                            speed = D_800BE9E4 << 5;
                        }
                    } else {
                        speed = D_800BE9E4 << 6;
                    }
                    for (tex = 0; tex < 4; tex++) {
                        if (D_800DDC10[i] & (1 << tex)) {
                            D_800DDC90[i * 4 + tex] -= speed;
                            if (D_800DDC90[i * 4 + tex] <= 0) {
                                D_800DDC90[i * 4 + tex] = -D_800DDC90[i * 4 + tex];
                                D_800DDC10[i] ^= (1 << tex);
                            }
                        } else {
                            D_800DDC90[i * 4 + tex] += speed;
                            if (D_800DDC90[i * 4 + tex] >= limit) {
                                D_800DDC90[i * 4 + tex] = limit * 2 - D_800DDC90[i * 4 + tex];
                                D_800DDC10[i] ^= (1 << tex);
                            }
                        }
                    }
                } else {
                    speed = D_800BE9E4 * 48;
                    tex = i * 4;
                    D_800DDC90[tex] += speed;
                    if (D_800DDC90[tex] >= limit) {
                        D_800DDC90[tex] -= limit;
                    }
                    tex++;
                    D_800DDC90[tex] += speed;
                    if (D_800DDC90[tex] >= limit) {
                        D_800DDC90[tex] -= limit;
                    }
                    tex++;
                    D_800DDC90[tex] += speed;
                    if (D_800DDC90[tex] >= limit) {
                        D_800DDC90[tex] -= limit;
                    }
                    tex++;
                    D_800DDC90[tex] += speed;
                    if (D_800DDC90[tex] >= limit) {
                        D_800DDC90[tex] -= limit;
                    }
                }
            }
        }
    }
    j = func_151EF610() % D_800DDD0C;
    if (j < D_800DDD58) {
        j *= 4;
        tex = ((Vtx *)D_800DDD10[D_800BE9C0])[j].v.flag;
        if (tex % 26 == 0 && D_800DDBC0[tex / 26] == 0) {
            func_15170500(((Vtx *)D_800DDD10[D_800BE9C0])[j].v.ob[0], ((Vtx *)D_800DDD10[D_800BE9C0])[j].v.ob[1] + 0x44,
                          ((Vtx *)D_800DDD10[D_800BE9C0])[j].v.ob[2], 0, 1, 0xFF, 0);
        }
    }
    angle *= 0.01745329238f;
    sinScale = func_15047C00(angle) * 128.0f;
    cosAngle = func_15047D60(angle);
    for (j = 0; j < D_800DDD58; j++) {
        scale = ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 2].v.flag;
        left = ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4].v.ob[0];
        height = ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 3].v.flag * 4;
        y = ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4].v.ob[1];
        z = ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4].v.ob[2];
        dx = (scale * sinScale) >> 5;
        dz = (scale * (s16)(cosAngle * 128.0f)) >> 5;
        ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4].v.ob[0] = ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 3].v.ob[0] = left + dx;
        ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4].v.ob[1] = ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 1].v.ob[1] = y;
        ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4].v.ob[2] = ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 3].v.ob[2] = z - dz;
        ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 1].v.ob[0] = ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 2].v.ob[0] = left - dx;
        ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 2].v.ob[1] = ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 3].v.ob[1] = height + y;
        ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 1].v.ob[2] = ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 2].v.ob[2] = dz + z;
        ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4].v.tc[1] = 0;
        ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4].v.tc[0] = ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4].v.tc[1];
        ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 3].v.tc[0] = 0;
        ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 1].v.tc[1] = ((Vtx *)D_800DDD10[D_800BE9C0])[j * 4 + 3].v.tc[0];
    }
    D_800DD470[0] = 0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1517BBAC */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1A89B0/func_1517BBAC.s")
void func_1517CFC4(void) {
    s32 i;

    for (i = 0; i < 15; i++) {
        if ((&D_800DDA90)[i * 4 + 2] != 0) {
            if (D_800DD478[i * 0x1A] != 0) {
                func_10006240((&D_800DDA90)[i * 4 + 2], D_800DD478[i * 0x1A], D_8003809C);
                func_10004074((&D_800DDA90)[i * 4 + 2]);
            }
            (&D_800DDA90)[i * 4 + 2] = 0;
        }
    }
}
extern Gfx D_8008CFA0[];
extern f32 D_800A7248;
s32 func_1517D074(Gfx *gdl, s16 arg1, s16 arg2, s16 arg3, f32 angle, s32 radius, s32 height, u8 width, u8 texHeight, s32 texture) {
    s32 count = D_800DDD58;
    s16 dx;
    s16 dz;
    Vtx *v = &((Vtx *)D_800DDD10[D_800BE9C0])[count * 4];

    if (D_800DDD58 >= D_800DDD0C) {
        return (s32)gdl;
    }
    gSPDisplayList(gdl++, D_8008CFA0);
    gDPSetCombineLERP(gdl++, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL1, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
    gSPClearGeometryMode(gdl++, G_CULL_BACK);
    gDPSetOtherMode(gdl++, 0x182C3F, 0x0C184B50);
    angle *= D_800A7248;
    dx = func_15047C00(angle) * radius;
    dz = func_15047D60(angle) * radius;
    v[0].v.ob[0] = v[3].v.ob[0] = arg1 + dx;
    v[1].v.ob[1] = arg2;
    v[0].v.ob[1] = v[1].v.ob[1];
    v[0].v.ob[2] = v[3].v.ob[2] = arg3 - dz;
    v[1].v.ob[0] = v[2].v.ob[0] = arg1 - dx;
    v[2].v.ob[1] = v[3].v.ob[1] = arg2 + height + height;
    v[1].v.ob[2] = v[2].v.ob[2] = arg3 + dz;
    v[1].v.tc[0] = v[2].v.tc[0] = (width << 5) - 1;
    v[2].v.tc[1] = v[3].v.tc[1] = (texHeight << 5) - 1;
    gSPVertex(gdl++, &((Vtx *)D_800DDD10[D_800BE9C0])[count * 4], 4, 0);
    gDPLoadTextureBlock(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, width, (texHeight * 5 + 3) >> 2, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_4b, ((width >> 1) + 7) >> 3, (width * texHeight) >> 2, 1, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
    gDPSetTileSize(gdl++, 1, 0, 0, (width - 1) << G_TEXTURE_IMAGE_FRAC, (texHeight - 1) << G_TEXTURE_IMAGE_FRAC);
    ((Vtx *)D_800DDD10[D_800BE9C0])[count * 4 + 3].v.flag = 0;
    ((Vtx *)D_800DDD10[D_800BE9C0])[count * 4 + 0].v.flag = ((Vtx *)D_800DDD10[D_800BE9C0])[count * 4 + 1].v.flag = ((Vtx *)D_800DDD10[D_800BE9C0])[count * 4 + 2].v.flag = ((Vtx *)D_800DDD10[D_800BE9C0])[count * 4 + 3].v.flag;
    gSP1Triangle(gdl++, 0, 2, 1, 0);
    gSP1Triangle(gdl++, 0, 3, 2, 0);
    gSPSetGeometryMode(gdl++, G_SHADING_SMOOTH);
    D_800DDD58++;
    return (s32)gdl;
}
void func_1517D578(s16 arg0, s16 arg1, s16 arg2, f32 arg3, s32 arg4, s32 arg5, u8 arg6) {
    s32 temp_v0;

    temp_v0 = D_8008CEB0;
    if (temp_v0 < 3) {
        (&D_800DDD28[temp_v0])->unk0 = arg0;
        (&D_800DDD28[temp_v0])->unk2 = arg1;
        (&D_800DDD28[temp_v0])->unk4 = arg2;
        (&D_800DDD28[temp_v0])->unkC = arg3;
        (&D_800DDD28[temp_v0])->unk8 = arg4;
        (&D_800DDD28[temp_v0])->unkA = arg5;
        (&D_800DDD28[temp_v0])->unk6 = arg6;
        D_8008CEB0 = temp_v0 + 1;
    }
}
void func_1517D5FC(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_1517D578(
        arg0,
        arg1,
        arg2,
        *(f32 *)((u8 *)D_800DBFF0 + (arg3 * 0x9A0) + 0x380),
        arg4,
        arg5,
        D_800DDD1C >> 3);
}
s32 func_1517D690(s32 arg0, s32 arg1) {
    s32 saved;
    s32 v;

    saved = D_800DDD58;
    D_800DDD1C += 5;
    v = D_800DDD1C;
    if (v >= 200) {
        D_800DDD1C = v - 200;
    }
    while (D_8008CEB0 != 0) {
        D_8008CEB0--;
        if (arg1 != 0) {
            arg0 = func_1517D074((Gfx *)arg0, D_800DDD28[D_8008CEB0].unk0, D_800DDD28[D_8008CEB0].unk2,
                                 D_800DDD28[D_8008CEB0].unk4, D_800DDD28[D_8008CEB0].unkC,
                                 (u16)D_800DDD28[D_8008CEB0].unk8, (u16)D_800DDD28[D_8008CEB0].unkA, 0x10,
                                 0x20, ((D_800DDD28[D_8008CEB0].unk6 * 0x280) << 1) + arg1);
        }
    }
    D_800DDD58 = saved;
    return arg0;
}
extern s32 D_800DDD24;
Gfx *func_1510CDB8(Gfx *, s32, s32, s32);

void func_1517D7B0(Gfx **gdl, s32 arg1) {
    s32 done;
    u32 i;
    u32 k;
    u32 j;
    u32 n;
    u32 rem;
    s32 tex;
    s16 w;
    s16 h;

    tex = 0xFFFF;
    if (D_800DDD10[D_800BE9C0] == 0) {
        return;
    }
    *gdl = (Gfx *)func_1517D690((s32)*gdl, D_800DDD24);
    if (D_800DDD20 == 0 || D_800DDD58 == 0) {
        return;
    }
    k = 0;
    gSPDisplayList((*gdl)++, D_8008CFA0);
    *gdl = func_1510CDB8(*gdl, 0xFF, 0xFF, 0);
    i = 0;
    while (i < D_800DDD58) {
        done = 0;
        rem = D_800DDD58 - i;
        n = (rem > 4) ? 16 : rem * 4;
        for (j = 0; j < n; j += 4) {
            if (arg1 != ((Vtx *)D_800DDD10[D_800BE9C0])[i * 4 + j + 1].v.flag) {
                done |= 1 << j;
            }
        }
        if (done != 0x1111) {
            gSPVertex((*gdl)++, &((Vtx *)D_800DDD10[D_800BE9C0])[i * 4], n, 0);
            for (j = 0; j < n; j += 4) {
                while (k < n && (tex != ((Vtx *)D_800DDD10[D_800BE9C0])[i * 4 + k].v.flag || ((1 << k) & done))) {
                    k += 4;
                }
                if (k >= n && done != 0x1111) {
                    k = 0;
                    while ((1 << k) & done) {
                        k += 4;
                    }
                    if (tex != ((Vtx *)D_800DDD10[D_800BE9C0])[i * 4 + k].v.flag && k < n) {
                        tex = ((Vtx *)D_800DDD10[D_800BE9C0])[i * 4 + k].v.flag;
                        w = (((Vtx *)D_800DDD10[D_800BE9C0])[i * 4 + k + 2].v.tc[0] + 1) >> 5;
                        h = (((Vtx *)D_800DDD10[D_800BE9C0])[i * 4 + k + 2].v.tc[1] + 1) >> 5;
                        gDPLoadTextureBlock((*gdl)++, D_800DD478[tex], G_IM_FMT_RGBA, G_IM_SIZ_16b, w, (h * 5 + 3) >> 2, 0,
                                            G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                            G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                        gDPSetTile((*gdl)++, G_IM_FMT_I, G_IM_SIZ_4b, ((w >> 1) + 7) >> 3, (w * h) >> 2, 1, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
                        gDPSetTileSize((*gdl)++, 1, 0, 0, (w - 1) << G_TEXTURE_IMAGE_FRAC, (h - 1) << G_TEXTURE_IMAGE_FRAC);
                    }
                }
                if (k < n && !((1 << k) & done)) {
                    ((Vtx *)D_800DDD10[D_800BE9C0])[i * 4 + k + 3].v.flag = 0;
                    ((Vtx *)D_800DDD10[D_800BE9C0])[i * 4 + k].v.flag = ((Vtx *)D_800DDD10[D_800BE9C0])[i * 4 + k + 1].v.flag =
                        ((Vtx *)D_800DDD10[D_800BE9C0])[i * 4 + k + 2].v.flag = ((Vtx *)D_800DDD10[D_800BE9C0])[i * 4 + k + 3].v.flag;
                    gSP1Triangle((*gdl)++, k, k + 2, k + 1, 0);
                    gSP1Triangle((*gdl)++, k, k + 3, k + 2, 0);
                    done |= 1 << k;
                }
            }
        }
        i += 4;
    }
    gSPSetGeometryMode((*gdl)++, G_SHADING_SMOOTH);
    gDPPipeSync((*gdl)++);
}

typedef struct Game1A89B0StateSlot {
    s32 active;
    u8 pad4[0x64];
} Game1A89B0StateSlot;
void func_1517BBAC(s32, s32, s32, s32, f32, s32, s32, s32);
extern u8 D_800CC2D0[];

void func_1517DE5C(void) {
    s32 i;

    if (D_800DDD20 != 0) {
        for (i = 0; i < 15; i++) {
            ((Game1A89B0ActiveRecord *)&D_800DDA90)[i].active = 0;
        }
        func_1517BBAC((s32)*(f32 *)(D_800CC2D0 + 0x14),
            (s32)*(f32 *)(D_800CC2D0 + 0x18),
            (s32)*(f32 *)(D_800CC2D0 + 0x1C), 1500,
            *(f32 *)((u8 *)D_800DBFF0 + 0x380),
            (s32)*(f32 *)((u8 *)D_800DBFF0 + 0x2F8),
            (s32)*(f32 *)((u8 *)D_800DBFF0 + 0x2FC),
            (s32)*(f32 *)((u8 *)D_800DBFF0 + 0x300));
        for (i = 0; i < 15; i++) {
            if (((Game1A89B0StateSlot *)D_800DD478)[i].active != 0 && ((Game1A89B0ActiveRecord *)&D_800DDA90)[i].active == 0) {
                ((Game1A89B0StateSlot *)D_800DD478)[i].active = 0;
                ((Game1A89B0ActiveRecord *)&D_800DDA90)[i].data8 = 0;
            }
        }
    }
}
void func_1517E05C(s32 arg0, s32 arg1, s32 arg2) {
    D_800DD470[0] = arg0;
    D_800DD470[1] = arg1;
    D_800DD470[2] = arg2;
}

/*
 * This unit's complete .data section, 0x8008CEB0-0x8008CFE8 plus end-of-object padding to 0x8008CFF0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * game_36680 reads the counters, the creator table and the choice table and keeps its extern.
 */
typedef struct Game1A89B0Creator {
    s32 (*create)(s32, s32, s32, s32, s32, s16 **);
    s32 (*check)(void *, void *, s32 *, s32);
    s32 unk_8;
} Game1A89B0Creator;

u8 D_8008CEB0 = 0;
s32 D_8008CEB4 = 0;
Game1A89B0Creator D_8008CEB8[] = {
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))func_1500B1F4, NULL, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))func_1500B714, (s32 (*)(void *, void *, s32 *, s32))func_1517B500, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))func_1500B8F4, (s32 (*)(void *, void *, s32 *, s32))func_1517B6E8, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))func_1500BAB8, func_1517B7A8, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))func_1500B3B0, NULL, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))func_1500BC7C, func_1517B7F8, 0 },
};
Game1A89B0CreationChoice D_8008CF00[][8] = {
    { { 0, 1 }, { 0, 2 }, { 4, 0 }, { 0, 4 }, { 4, 1 }, { 0, 6 }, { 4, 2 }, { 0, 8 } },
    { { 1, 500 }, { 1, 250 }, { 1, 125 }, { 1, 62 }, { 1, 46 }, { 1, 31 }, { 1, 15 }, { 0, 1 } },
    { { 2, 1 }, { 2, 2 }, { 2, 3 }, { 2, 4 }, { 2, 5 }, { 2, 6 }, { 2, 7 }, { 0, 1 } },
    { { 3, 1 }, { 3, 2 }, { 3, 3 }, { 3, 4 }, { 3, 5 }, { 3, 6 }, { 3, 7 }, { 0, 1 } },
    { { 5, 1 }, { 5, 2 }, { 5, 3 }, { 5, 4 }, { 5, 5 }, { 5, 6 }, { 0, 1 }, { 0, 3 } },
};

Gfx D_8008CFA0[] = {
    /* The ROM holds the physical address of the matrix D_80089470 here. */
    gsSPMatrix(0x00089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsDPPipeSync(),
    gsSPClearGeometryMode(0xFFFF),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_LOD),
    gsDPSetOtherMode(G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_2CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PIXEL | G_RM_PASS | G_RM_ZB_CLD_SURF2),
    gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL1,
                       COMBINED, ENVIRONMENT, SHADE, PRIMITIVE, COMBINED, 0, SHADE, 0),
    gsSPTexture(0xFFFF, 0xFFFF, 0, 1, G_ON),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};
