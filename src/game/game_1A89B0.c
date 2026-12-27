#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_1A89B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_sorted_record_object_groups.md
 */

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 pad7;
    u16 radius;
    u16 height;
    f32 angle;
} Game1A89B0Record;

extern Game1A89B0Record D_800DDD28[];

void memory_free(s32);
s32 func_10006240(const void *, void *, void *);
s32 guRandom();
s32 func_1517D074(Gfx *, s16, s16, s16, f32, s32, s32, u8, u8, s32);
void func_1517D578(s16, s16, s16, f32, s32, s32, u8);

s32 func_1517B500(GroundSprite *arg0, Vtx *arg1, s32 *arg2, u8 *arg3) {
    s32 diff;
    s32 limit;
    s32 rand1;

    *arg2 = (*arg2 * 3) / 2;
    limit = D_80095CE0[arg0->texture].frames << 8;
    if (*arg2 >= limit) {
        *arg2 -= limit;
    }
    arg1->v.ob[0] = arg0->x;
    arg1->v.ob[1] = arg0->y;
    arg1->v.ob[2] = arg0->z;
    diff = 0x29 - arg0->height;
    if (diff == 0) {
        arg0->height = (arg0->height - (guRandom() % 8)) + 4;
    } else if (diff < 0) {
        rand1 = guRandom();
        arg0->height = ((arg0->height - ((guRandom() % -diff) >> 1)) - (rand1 % 8)) + 4;
    } else {
        rand1 = guRandom();
        arg0->height += ((guRandom() % diff) >> 1) + (rand1 % 8) - 4;
    }
    arg1->v.ob[0] = arg0->x;
    arg1->v.ob[1] = arg0->y;
    arg1->v.ob[2] = arg0->z;
    return 0;
}
s32 func_1517B6E8(GroundSprite *arg0, Vtx *arg1, s32 *arg2, u8 *arg3) {
    s32 temp_t1;

    if ((*arg2) >= 0x600) {
        arg1->v.ob[1] = (s16)((arg0->y + ((*arg2) >> 6)) - 0x18);
        arg1->v.ob[0] = (s16)((arg0->x + ((s32) *arg2 >> 8)) - 6);
        temp_t1 = (s32) ((s32) (*arg3 << 7) / (s32) (((s32) *arg2 >> 6) - 0x17)) >> 4;
        if (temp_t1 < (s32) *arg3) {
            *arg3 = (u8) temp_t1;
        }
        *arg2 = 0x600;
    } else {
        arg1->v.ob[0] = arg0->x;
        arg1->v.ob[1] = arg0->y;
    }
    arg1->v.ob[2] = arg0->z;
    return 0;
}
s32 func_1517B7A8(GroundSprite *arg0, Vtx *arg1, s32 *arg2, u8 *arg3) {
    s32 temp_v0;

    temp_v0 = *arg2;
    if (temp_v0 >= 0x300) {
        if (temp_v0 >= 0x501) {
            *arg2 = temp_v0 - 0x200;
        } else {
            *arg2 = 0x300;
        }
    }
    arg1->v.ob[0] = arg0->x;
    arg1->v.ob[1] = arg0->y;
    arg1->v.ob[2] = arg0->z;
    return 0;
}
s32 func_1517B7F8(GroundSprite *arg0, Vtx *arg1, s32 *arg2, u8 *arg3) {
    s32 temp_v1;
    s32 temp_v0;

    temp_v0 = *arg2;
    if (temp_v0 >= 0xD00) {
        return 1;
    }
    temp_v1 = temp_v0 - 0x600;
    if (temp_v0 >= 0x100) {
        temp_v1 = 0x190000 - (temp_v1 * temp_v1);
        arg1->v.ob[1] = (s16)(arg0->y + (temp_v1 / 7680));
        temp_v0 = *arg2;
        if (temp_v0 >= 0x200) {
            if (temp_v0 >= 0xA01) {
                *arg2 = temp_v0 - 0x800;
            } else {
                *arg2 = 0x200;
            }
        }
    } else {
        arg1->v.ob[1] = arg0->y;
    }
    arg1->v.ob[0] = arg0->x;
    arg1->v.ob[2] = arg0->z;
    return 0;
}

void func_1517B89C(s32 first, s32 last) {
    s32 left;
    s32 right;
    s32 pivot;

    left = first;
    if (first < last) {
        right = last;
        while (1) {
            if (D_8008CEB4 == 0) {
                pivot = gGroundSprites[last].x;
                while (gGroundSprites[left].x < pivot && left < last) left++;
                while (pivot < gGroundSprites[right].x && first < right) right--;
            } else {
                pivot = gGroundSprites[last].z;
                while (gGroundSprites[left].z < pivot && left < last) left++;
                while (pivot < gGroundSprites[right].z && first < right) right--;
            }
            if (left < right) {
                {
                    GroundSprite swap = gGroundSprites[left];
                    gGroundSprites[left] = gGroundSprites[right];
                    gGroundSprites[right] = swap;
                }
                left++;
                right--;
            } else {
                break;
            }
        }
        {
            GroundSprite pivotSwap = gGroundSprites[left];
            gGroundSprites[left] = gGroundSprites[last];
            gGroundSprites[last] = pivotSwap;
            func_1517B89C(first, left - 1);
            func_1517B89C(left + 1, last);
        }
    }
}
void *memory_alloc(s32, s32, s32, s32);
s32 memory_alloc_block(s32, s32, s32, s32, s32);
void memory_set_tag(void *, s32);
void rom_read(s32, s32, s32, s32);
s32 math_approximate_length(s32, s32, s32);
void func_15170500(s32, s32, s32, s32, s32, u8, s32);
f32 cosf(f32);
f32 sinf(f32);

#define IN_VIEW(i) \
    ((axis == 0 && ((dir == 1 && (i) < gGroundSpriteCount && gGroundSprites[i].x < maxX) || \
                    (dir == -1 && (i) >= 0 && minX < gGroundSprites[i].x))) || \
     (axis != 0 && ((dir == 1 && (i) < gGroundSpriteCount && gGroundSprites[i].z < maxZ) || \
                    (dir == -1 && (i) >= 0 && minZ < gGroundSprites[i].z))))
#define VTX(buffer) ((Vtx *)D_800DDD10[buffer])
void func_1517BBAC(s32 x, s32 y, s32 z, s32 radius, f32 angle, s32 camX, s32 camY, s32 camZ) {
    s32 i;
    s32 low;
    s32 high;
    s32 mid;
    s32 count;
    s32 dist;
    s32 level;
    s32 dir;
    s32 axis;
    s32 camDist;
    s16 maxX;
    s16 minX;
    s16 maxZ;
    s16 minZ;
    s32 slot;
    Vtx *v;
    s32 index;
    s32 size;
    f32 sinv;
    s32 speed;
    s32 limit;
    s16 cosv;
    s16 dx;
    s16 dz;
    s16 width;
    s16 height;

    D_800DDD58 = 0;
    dir = 1;
    axis = 1;
    // RULE-EXCEPTION: layout, the ROM stores minX before maxX and minZ before maxZ (0x1517BC38..0x1517BC44); one statement
    // per line scores 28 more
    maxX = x + radius; minX = x - radius;
    maxZ = z + radius; minZ = z - radius;
    high = gGroundSpriteCount - 1;
    low = 0;
    mid = 0;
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
        func_1517B89C(0, gGroundSpriteCount - 1);
    }
    while (low <= high) {
        mid = (low + high) / 2;
        if (axis == 0) {
            if (dir == 1) {
                if (minX < gGroundSprites[mid].x) {
                    high = mid - 1;
                } else if (gGroundSprites[mid].x < minX) {
                    low = mid + 1;
                } else if (minX == gGroundSprites[mid].x) {
                    break;
                }
            } else {
                if (maxX < gGroundSprites[mid].x) {
                    high = mid - 1;
                } else if (gGroundSprites[mid].x < maxX) {
                    low = mid + 1;
                } else if (maxX == gGroundSprites[mid].x) {
                    break;
                }
            }
        } else {
            if (dir == 1) {
                if (minZ < gGroundSprites[mid].z) {
                    high = mid - 1;
                } else if (gGroundSprites[mid].z < minZ) {
                    low = mid + 1;
                } else if (minZ == gGroundSprites[mid].z) {
                    break;
                }
            } else {
                if (maxZ < gGroundSprites[mid].z) {
                    high = mid - 1;
                } else if (gGroundSprites[mid].z < maxZ) {
                    low = mid + 1;
                } else if (maxZ == gGroundSprites[mid].z) {
                    break;
                }
            }
        }
    }
    for (i = 0; i < 15; i++) {
        D_800DDC40[i] = 0x7FFF;
    }
    i = mid;
    if (IN_VIEW(mid)) {
        if (gGroundSpriteCount < D_800DDD0C) {
            count = gGroundSpriteCount;
        } else {
            count = D_800DDD0C;
        }
        D_800DDD10[gFrameBufferIndex] = (s32)memory_alloc(count << 6, 4, 2, 0);
        if (D_800DDD10[gFrameBufferIndex] == 0) {
            return;
        }
    } else {
        D_800DDD10[gFrameBufferIndex] = 0;
        return;
    }
    for (count = 0; count < D_800DDD0C && IN_VIEW(i); i += dir) {
        dist = math_approximate_length(gGroundSprites[i].x - x, gGroundSprites[i].y - y, gGroundSprites[i].z - z);
        if (dist < radius) {
            slot = gGroundSprites[i].type & 0xF;
            if (dist < D_800DDC40[slot]) {
                D_800DDC40[slot] = dist;
            }
            camDist = math_approximate_length(gGroundSprites[i].x - camX, gGroundSprites[i].y - camY, gGroundSprites[i].z - camZ);
            if (camDist > 140) {
                if (camDist < 240) {
                    dist = radius - (radius - dist) * (camDist - 140) / 100;
                }
                if (D_800DD478[slot * 26] == 0) {
                    if (gGroundSpriteTextures[slot].source != NULL) {
                        s32 frame;

                        size = D_80095CE0[D_800DDBC0[slot]].frameSize * D_80095CE0[D_800DDBC0[slot]].frames;
                        gGroundSpriteTextures[slot].buffer = memory_alloc_block(gGroundSpriteTextures[slot].size, 1, 2, 1, 0);
                        if (gGroundSpriteTextures[slot].buffer != 0) {
                            D_800DD478[slot * 26] = memory_alloc_block(size, 4, 1, 0, 0);
                            if (D_800DD478[slot * 26] != 0) {
                                rom_read((s32)gGroundSpriteTextures[slot].source, gGroundSpriteTextures[slot].buffer, gGroundSpriteTextures[slot].size, 1);
                                gGroundSpriteTextures[slot].active = 1;
                                size = D_80095CE0[D_800DDBC0[slot]].frameSize;
                                for (frame = 1; frame < 26; frame++) {
                                    D_800DD478[slot * 26 + frame] = D_800DD478[slot * 26 + frame - 1] + size;
                                }
                            } else {
                                memory_free(gGroundSpriteTextures[slot].buffer);
                            }
                        }
                    }
                } else if (gGroundSpriteTextures[slot].active == 0) {
                    gGroundSpriteTextures[slot].active = 1;
                    memory_set_tag((void *)D_800DD478[slot * 26], 4);
                }
                v = &VTX(gFrameBufferIndex)[count << 2];
                level = D_800DDC90[gGroundSprites[i].phase];
                if (level < 0) {
                    level = 0;
                }
                if (D_800DD470[0] != 0) {
                    if (math_approximate_length(gGroundSprites[i].x - D_800DD470[0], gGroundSprites[i].y - D_800DD470[1],
                                      gGroundSprites[i].z - D_800DD470[2]) < 80 && D_800DDBC0[slot] == 0) {
                        if (gGroundSprites[i].touched != 0x21) {
                            gGroundSprites[i].touched = 0x21;
                            func_15170500(gGroundSprites[i].x, gGroundSprites[i].y + 0x44, gGroundSprites[i].z, 0, 0, 0xFF, 0);
                        }
                    }
                }
                if (gGroundSprites[i].touched > 0x20) {
                    if (gGroundSprites[i].touched > 0x21) {
                        gGroundSprites[i].touched--;
                    }
                    v[3].v.flag = gGroundSprites[i].height;
                } else {
                    if (dist < 48 && D_800DDBC0[slot] == 0) {
                        gGroundSprites[i].touched = 0x22;
                        func_15170500(gGroundSprites[i].x, gGroundSprites[i].y + 0x44, gGroundSprites[i].z, 0, 0, 0xFF, 0);
                    }
                    v[3].v.flag = gGroundSprites[i].height;
                }
                v[2].v.flag = gGroundSprites[i].width;
                // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): dist holds the distance, then
                // the alpha fade; the ROM computes it in place, subu $s6,$t9,$s6 at 0x1517C67C; a separate local grows the
                // 0xD8 frame to 0xE0 and scores 12722.
                dist = (u32)(radius - dist) >> 1;
                if (dist > 0xFF) {
                    dist = 0xFF;
                }
                v[0].v.cn[3] = dist;
                if (gGroundSpriteMethods[D_8008CF00[D_800DDC80[slot]][gGroundSprites[i].variant].creator].update != NULL) {
                    if (gGroundSpriteMethods[D_8008CF00[D_800DDC80[slot]][gGroundSprites[i].variant].creator].update(&gGroundSprites[i], v, &level, &v[0].v.cn[3]) != 0) {
                        continue;
                    }
                } else {
                    v[0].v.ob[0] = gGroundSprites[i].x;
                    v[0].v.ob[1] = gGroundSprites[i].y;
                    v[0].v.ob[2] = gGroundSprites[i].z;
                }
                v[0].v.cn[0] = v[0].v.cn[1] = v[0].v.cn[2] = gGroundSprites[i].type | 0x9F;
                v[1].v.cn[0] = v[1].v.cn[1] = v[1].v.cn[2] = v[0].v.cn[0];
                v[2].v.cn[0] = v[2].v.cn[1] = v[2].v.cn[2] = v[0].v.cn[0];
                v[3].v.cn[0] = v[3].v.cn[1] = v[3].v.cn[2] = v[0].v.cn[0];
                v[1].v.cn[3] = v[2].v.cn[3] = v[3].v.cn[3] = v[0].v.cn[3];
                if (gGroundSprites[i].touched > 0x20) {
                    v[0].v.flag = D_800DDBE0[slot] + slot * 26;
                } else {
                    v[0].v.flag = slot * 26 + (level >> 8);
                }
                v++;
                v->v.flag = D_800DDBF0[slot];
                VTX(gFrameBufferIndex)[(count << 2) + 1].v.tc[0] = VTX(gFrameBufferIndex)[(count << 2) + 2].v.tc[0] = D_800DDB80[slot][0];
                VTX(gFrameBufferIndex)[(count << 2) + 2].v.tc[1] = VTX(gFrameBufferIndex)[(count << 2) + 3].v.tc[1] = D_800DDB80[slot][1];
                count++;
            }
        }
    }
    D_800DDD58 = count;
    if (gPaused == 0) {
        for (i = 0; i < 15; i++) {
            limit = (D_800DDBD0[i] << 8) - 1;
            if (limit > 256) {
                if ((1 << i) & D_800DDC04) {
                    if ((1 << i) & D_800DDC08) {
                        // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): speed holds the
                        // random roll, then the step; the ROM keeps both in $a3 (0x1517CA44, 0x1517CAFC); a separate local
                        // grows the 0xD8 frame to 0xE0 and scores 2624.
                        speed = guRandom() % 10;
                        if (speed == 0) {
                            D_800DDC10[i] |= guRandom() % 16;
                        } else if (speed == 1) {
                            D_800DDC10[i] &= guRandom() % 16;
                        } else {
                            speed = gFrameTicks << 5;
                        }
                    } else {
                        speed = gFrameTicks << 6;
                    }
                    for (count = 0, index = i << 2; count < 4; count++, index++) {
                        if (D_800DDC10[i] & (1 << count)) {
                            D_800DDC90[index] -= speed;
                            if (D_800DDC90[index] <= 0) {
                                D_800DDC90[index] = -D_800DDC90[index];
                                D_800DDC10[i] ^= 1 << count;
                            }
                        } else {
                            D_800DDC90[index] += speed;
                            if (D_800DDC90[index] >= limit) {
                                D_800DDC90[index] = limit * 2 - D_800DDC90[index];
                                D_800DDC10[i] ^= 1 << count;
                            }
                        }
                    }
                } else {
                    for (count = 0, index = i << 2; count < 4; count++, index++) {
                        D_800DDC90[index] += gFrameTicks * 48;
                        if (D_800DDC90[index] >= limit) {
                            D_800DDC90[index] -= limit;
                        }
                    }
                }
            }
        }
    }
    i = guRandom() % D_800DDD0C;
    if (i < D_800DDD58) {
        i <<= 2;
        // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): count holds the loop counter, then
        // the vertex frame number; the ROM loads it into count's register, lhu $s2,6($v0) at 0x1517CCB0; a separate
        // local grows the 0xD8 frame to 0xE0, every other variable tried scores at least 15 more.
        count = VTX(gFrameBufferIndex)[i].v.flag;
        if (count % 26 == 0 && D_800DDBC0[count / 26] == 0) {
            func_15170500(VTX(gFrameBufferIndex)[i].v.ob[0], VTX(gFrameBufferIndex)[i].v.ob[1] + 0x44, VTX(gFrameBufferIndex)[i].v.ob[2], 0, 1, 0xFF, 0);
        }
    }
    angle *= 0.01745329238f;
    cosv = cosf(angle) * 128.0f;
    sinv = sinf(angle);
    for (i = 0; i < D_800DDD58; i++) {
        width = VTX(gFrameBufferIndex)[(i << 2) + 2].v.flag;
        x = VTX(gFrameBufferIndex)[i << 2].v.ob[0];
        height = VTX(gFrameBufferIndex)[(i << 2) + 3].v.flag * 4;
        y = VTX(gFrameBufferIndex)[i << 2].v.ob[1];
        z = VTX(gFrameBufferIndex)[i << 2].v.ob[2];
        dx = (width * cosv) >> 5;
        dz = (width * (s16)(sinv * 128.0f)) >> 5;
        VTX(gFrameBufferIndex)[i << 2].v.ob[0] = VTX(gFrameBufferIndex)[(i << 2) + 3].v.ob[0] = x + dx;
        VTX(gFrameBufferIndex)[i << 2].v.ob[1] = VTX(gFrameBufferIndex)[(i << 2) + 1].v.ob[1] = y;
        VTX(gFrameBufferIndex)[i << 2].v.ob[2] = VTX(gFrameBufferIndex)[(i << 2) + 3].v.ob[2] = z - dz;
        VTX(gFrameBufferIndex)[(i << 2) + 1].v.ob[0] = VTX(gFrameBufferIndex)[(i << 2) + 2].v.ob[0] = x - dx;
        VTX(gFrameBufferIndex)[(i << 2) + 2].v.ob[1] = VTX(gFrameBufferIndex)[(i << 2) + 3].v.ob[1] = y + height;
        VTX(gFrameBufferIndex)[(i << 2) + 1].v.ob[2] = VTX(gFrameBufferIndex)[(i << 2) + 2].v.ob[2] = z + dz;
        VTX(gFrameBufferIndex)[i << 2].v.tc[0] = VTX(gFrameBufferIndex)[i << 2].v.tc[1] = 0;
        VTX(gFrameBufferIndex)[(i << 2) + 1].v.tc[1] = VTX(gFrameBufferIndex)[(i << 2) + 3].v.tc[0] = 0;
    }
    D_800DD470[0] = 0;
}
void func_1517CFC4(void) {
    s32 i;

    for (i = 0; i < 15; i++) {
        if ((void *)gGroundSpriteTextures[i].buffer != NULL) {
            if ((void *)D_800DD478[i * 0x1A] != NULL) {
                func_10006240((void *)gGroundSpriteTextures[i].buffer, (void *)D_800DD478[i * 0x1A], (void *)D_8003809C);
                memory_free(gGroundSpriteTextures[i].buffer);
            }
            gGroundSpriteTextures[i].buffer = 0;
        }
    }
}
s32 func_1517D074(Gfx *gdl, s16 arg1, s16 arg2, s16 arg3, f32 angle, s32 radius, s32 height, u8 width, u8 texHeight, s32 texture) {
    s32 count = D_800DDD58;
    s16 dx;
    s16 dz;
    Vtx *v = &((Vtx *)D_800DDD10[gFrameBufferIndex])[count * 4];

    if (D_800DDD58 >= D_800DDD0C) {
        return (s32)gdl;
    }
    gSPDisplayList(gdl++, D_8008CFA0);
    gDPSetCombineLERP(gdl++, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL1, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
    gSPClearGeometryMode(gdl++, G_CULL_BACK);
    gDPSetOtherMode(gdl++, 0x182C3F, 0x0C184B50);
    angle *= 0.01745329238f;
    dx = cosf(angle) * radius;
    dz = sinf(angle) * radius;
    v[0].v.ob[0] = v[3].v.ob[0] = arg1 + dx;
    v[1].v.ob[1] = arg2;
    v[0].v.ob[1] = v[1].v.ob[1];
    v[0].v.ob[2] = v[3].v.ob[2] = arg3 - dz;
    v[1].v.ob[0] = v[2].v.ob[0] = arg1 - dx;
    v[2].v.ob[1] = v[3].v.ob[1] = arg2 + height + height;
    v[1].v.ob[2] = v[2].v.ob[2] = arg3 + dz;
    v[1].v.tc[0] = v[2].v.tc[0] = (width << 5) - 1;
    v[2].v.tc[1] = v[3].v.tc[1] = (texHeight << 5) - 1;
    gSPVertex(gdl++, &((Vtx *)D_800DDD10[gFrameBufferIndex])[count * 4], 4, 0);
    gDPLoadTextureBlock(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, width, (texHeight * 5 + 3) >> 2, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_4b, ((width >> 1) + 7) >> 3, (width * texHeight) >> 2, 1, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
    gDPSetTileSize(gdl++, 1, 0, 0, (width - 1) << G_TEXTURE_IMAGE_FRAC, (texHeight - 1) << G_TEXTURE_IMAGE_FRAC);
    ((Vtx *)D_800DDD10[gFrameBufferIndex])[count * 4 + 3].v.flag = 0;
    ((Vtx *)D_800DDD10[gFrameBufferIndex])[count * 4 + 0].v.flag = ((Vtx *)D_800DDD10[gFrameBufferIndex])[count * 4 + 1].v.flag = ((Vtx *)D_800DDD10[gFrameBufferIndex])[count * 4 + 2].v.flag = ((Vtx *)D_800DDD10[gFrameBufferIndex])[count * 4 + 3].v.flag;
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
        (&D_800DDD28[temp_v0])->angle = arg3;
        (&D_800DDD28[temp_v0])->radius = arg4;
        (&D_800DDD28[temp_v0])->height = arg5;
        (&D_800DDD28[temp_v0])->unk6 = arg6;
        D_8008CEB0 = temp_v0 + 1;
    }
}
void func_1517D5FC(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_1517D578(
        arg0,
        arg1,
        arg2,
        gCameras[arg3].viewYaw,
        arg4,
        arg5,
        D_800DDD1C >> 3);
}
s32 ground_sprites_flush(s32 gdl, s32 arg1) {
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
            gdl = func_1517D074((Gfx *)gdl, D_800DDD28[D_8008CEB0].unk0, D_800DDD28[D_8008CEB0].unk2,
                                 D_800DDD28[D_8008CEB0].unk4, D_800DDD28[D_8008CEB0].angle,
                                 (u16)D_800DDD28[D_8008CEB0].radius, (u16)D_800DDD28[D_8008CEB0].height, 0x10,
                                 0x20, ((D_800DDD28[D_8008CEB0].unk6 * 0x280) << 1) + arg1);
        }
    }
    D_800DDD58 = saved;
    return gdl;
}
Gfx *render_set_tint_colors(Gfx *, s32, s32, s32);

void ground_sprites_draw(Gfx **gdl, s32 arg1) {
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
    if (D_800DDD10[gFrameBufferIndex] == 0) {
        return;
    }
    *gdl = (Gfx *)ground_sprites_flush((s32)*gdl, D_800DDD24);
    if (gGroundSpriteCount == 0 || D_800DDD58 == 0) {
        return;
    }
    k = 0;
    gSPDisplayList((*gdl)++, D_8008CFA0);
    *gdl = render_set_tint_colors(*gdl, 0xFF, 0xFF, 0);
    i = 0;
    while (i < D_800DDD58) {
        done = 0;
        rem = D_800DDD58 - i;
        n = (rem > 4) ? 16 : rem * 4;
        for (j = 0; j < n; j += 4) {
            if (arg1 != ((Vtx *)D_800DDD10[gFrameBufferIndex])[i * 4 + j + 1].v.flag) {
                done |= 1 << j;
            }
        }
        if (done != 0x1111) {
            gSPVertex((*gdl)++, &((Vtx *)D_800DDD10[gFrameBufferIndex])[i * 4], n, 0);
            for (j = 0; j < n; j += 4) {
                while (k < n && (tex != ((Vtx *)D_800DDD10[gFrameBufferIndex])[i * 4 + k].v.flag || ((1 << k) & done))) {
                    k += 4;
                }
                if (k >= n && done != 0x1111) {
                    k = 0;
                    while ((1 << k) & done) {
                        k += 4;
                    }
                    if (tex != ((Vtx *)D_800DDD10[gFrameBufferIndex])[i * 4 + k].v.flag && k < n) {
                        tex = ((Vtx *)D_800DDD10[gFrameBufferIndex])[i * 4 + k].v.flag;
                        w = (((Vtx *)D_800DDD10[gFrameBufferIndex])[i * 4 + k + 2].v.tc[0] + 1) >> 5;
                        h = (((Vtx *)D_800DDD10[gFrameBufferIndex])[i * 4 + k + 2].v.tc[1] + 1) >> 5;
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
                    ((Vtx *)D_800DDD10[gFrameBufferIndex])[i * 4 + k + 3].v.flag = 0;
                    ((Vtx *)D_800DDD10[gFrameBufferIndex])[i * 4 + k].v.flag = ((Vtx *)D_800DDD10[gFrameBufferIndex])[i * 4 + k + 1].v.flag =
                        ((Vtx *)D_800DDD10[gFrameBufferIndex])[i * 4 + k + 2].v.flag = ((Vtx *)D_800DDD10[gFrameBufferIndex])[i * 4 + k + 3].v.flag;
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

void func_1517BBAC(s32, s32, s32, s32, f32, s32, s32, s32);

void func_1517DE5C(void) {
    s32 i;

    if (gGroundSpriteCount != 0) {
        for (i = 0; i < 15; i++) {
            gGroundSpriteTextures[i].active = 0;
        }
        func_1517BBAC((s32)gActors[0].x_position,
            (s32)gActors[0].y_position,
            (s32)gActors[0].z_position, 1500,
            gCameras->viewYaw,
            (s32)gCameras->position.x,
            (s32)gCameras->position.y,
            (s32)gCameras->position.z);
        for (i = 0; i < 15; i++) {
            if (D_800DD478[i * 26] != 0 && gGroundSpriteTextures[i].active == 0) {
                D_800DD478[i * 26] = 0;
                gGroundSpriteTextures[i].buffer = 0;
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

u8 D_8008CEB0 = 0;
s32 D_8008CEB4 = 0;
GroundSpriteCreator gGroundSpriteMethods[6] = {
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))ground_sprites_scatter_on_triangle, NULL, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))ground_sprite_place_with_sound, func_1517B500, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))func_1500B8F4, func_1517B6E8, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))func_1500BAB8, func_1517B7A8, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))ground_sprites_place_pattern, NULL, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))func_1500BC7C, func_1517B7F8, 0 },
};
GroundSpriteChoice D_8008CF00[5][8] = {
    { { 0, 1 }, { 0, 2 }, { 4, 0 }, { 0, 4 }, { 4, 1 }, { 0, 6 }, { 4, 2 }, { 0, 8 } },
    { { 1, 500 }, { 1, 250 }, { 1, 125 }, { 1, 62 }, { 1, 46 }, { 1, 31 }, { 1, 15 }, { 0, 1 } },
    { { 2, 1 }, { 2, 2 }, { 2, 3 }, { 2, 4 }, { 2, 5 }, { 2, 6 }, { 2, 7 }, { 0, 1 } },
    { { 3, 1 }, { 3, 2 }, { 3, 3 }, { 3, 4 }, { 3, 5 }, { 3, 6 }, { 3, 7 }, { 0, 1 } },
    { { 5, 1 }, { 5, 2 }, { 5, 3 }, { 5, 4 }, { 5, 5 }, { 5, 6 }, { 0, 1 }, { 0, 3 } },
};

Gfx D_8008CFA0[] = {
    gsSPMatrix(&D_89470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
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
