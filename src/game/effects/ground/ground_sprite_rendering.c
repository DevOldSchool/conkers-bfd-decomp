#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/effects/ground/ground_sprite_rendering.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_sorted_record_object_groups.md
 */

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 frame;
    u8 unk_07;
    u16 radius;
    u16 height;
    f32 angle;
} GroundSpriteBillboard;

extern GroundSpriteBillboard gGroundSpriteBillboards[];

void memory_free(s32);
s32 func_10006240(const void *, void *, void *);
s32 guRandom();
s32 ground_sprite_draw_billboard(Gfx *, s16, s16, s16, f32, s32, s32, u8, u8, s32);
void ground_sprite_queue_billboard(s16, s16, s16, f32, s32, s32, u8);

s32 ground_sprite_update_height(GroundSprite *sprite, Vtx *vertices, s32 *phase, u8 *alpha) {
    s32 diff;
    s32 limit;
    s32 rand1;

    *phase = (*phase * 3) / 2;
    limit = gGroundSpriteTextureInfo[sprite->texture].frames << 8;
    if (*phase >= limit) {
        *phase -= limit;
    }
    vertices->v.ob[0] = sprite->x;
    vertices->v.ob[1] = sprite->y;
    vertices->v.ob[2] = sprite->z;
    diff = 0x29 - sprite->height;
    if (diff == 0) {
        sprite->height = (sprite->height - (guRandom() % 8)) + 4;
    } else if (diff < 0) {
        rand1 = guRandom();
        sprite->height = ((sprite->height - ((guRandom() % -diff) >> 1)) - (rand1 % 8)) + 4;
    } else {
        rand1 = guRandom();
        sprite->height += ((guRandom() % diff) >> 1) + (rand1 % 8) - 4;
    }
    vertices->v.ob[0] = sprite->x;
    vertices->v.ob[1] = sprite->y;
    vertices->v.ob[2] = sprite->z;
    return 0;
}
s32 ground_sprite_update_rising(GroundSprite *sprite, Vtx *vertices, s32 *phase, u8 *alpha) {
    s32 reducedAlpha;

    if ((*phase) >= 0x600) {
        vertices->v.ob[1] = (s16)((sprite->y + ((*phase) >> 6)) - 0x18);
        vertices->v.ob[0] = (s16)((sprite->x + ((s32) *phase >> 8)) - 6);
        reducedAlpha = (s32) ((s32) (*alpha << 7) / (s32) (((s32) *phase >> 6) - 0x17)) >> 4;
        if (reducedAlpha < (s32) *alpha) {
            *alpha = (u8) reducedAlpha;
        }
        *phase = 0x600;
    } else {
        vertices->v.ob[0] = sprite->x;
        vertices->v.ob[1] = sprite->y;
    }
    vertices->v.ob[2] = sprite->z;
    return 0;
}
s32 ground_sprite_update_held_frame(GroundSprite *sprite, Vtx *vertices, s32 *phase, u8 *alpha) {
    s32 currentPhase;

    currentPhase = *phase;
    if (currentPhase >= 0x300) {
        if (currentPhase >= 0x501) {
            *phase = currentPhase - 0x200;
        } else {
            *phase = 0x300;
        }
    }
    vertices->v.ob[0] = sprite->x;
    vertices->v.ob[1] = sprite->y;
    vertices->v.ob[2] = sprite->z;
    return 0;
}
s32 ground_sprite_update_arcing(GroundSprite *sprite, Vtx *vertices, s32 *phase, u8 *alpha) {
    s32 offset;
    s32 currentPhase;

    currentPhase = *phase;
    if (currentPhase >= 0xD00) {
        return 1;
    }
    offset = currentPhase - 0x600;
    if (currentPhase >= 0x100) {
        offset = 0x190000 - (offset * offset);
        vertices->v.ob[1] = (s16)(sprite->y + (offset / 7680));
        currentPhase = *phase;
        if (currentPhase >= 0x200) {
            if (currentPhase >= 0xA01) {
                *phase = currentPhase - 0x800;
            } else {
                *phase = 0x200;
            }
        }
    } else {
        vertices->v.ob[1] = sprite->y;
    }
    vertices->v.ob[0] = sprite->x;
    vertices->v.ob[2] = sprite->z;
    return 0;
}

void ground_sprites_sort_by_axis(s32 first, s32 last) {
    s32 left;
    s32 right;
    s32 pivot;

    left = first;
    if (first < last) {
        right = last;
        while (1) {
            if (gGroundSpriteSortAxis == 0) {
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
            ground_sprites_sort_by_axis(first, left - 1);
            ground_sprites_sort_by_axis(left + 1, last);
        }
    }
}
void *memory_alloc(s32, s32, s32, s32);
s32 memory_alloc_block(s32, s32, s32, s32, s32);
void memory_set_tag(void *, s32);
void rom_read(s32, s32, s32, s32);
s32 math_approximate_length(s32, s32, s32);
void particle_sprite_create_ground_scatter(s32, s32, s32, s32, s32, u8, s32);
f32 cosf(f32);
f32 sinf(f32);

#define IN_VIEW(i) \
    ((axis == 0 && ((dir == 1 && (i) < gGroundSpriteCount && gGroundSprites[i].x < maxX) || \
                    (dir == -1 && (i) >= 0 && minX < gGroundSprites[i].x))) || \
     (axis != 0 && ((dir == 1 && (i) < gGroundSpriteCount && gGroundSprites[i].z < maxZ) || \
                    (dir == -1 && (i) >= 0 && minZ < gGroundSprites[i].z))))
#define VTX(buffer) ((Vtx *)gGroundSpriteVertexBuffers[buffer])
void ground_sprites_build_visible(s32 x, s32 y, s32 z, s32 radius, f32 angle, s32 camX, s32 camY, s32 camZ) {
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

    gGroundSpriteDrawCount = 0;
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
    if (axis != gGroundSpriteSortAxis) {
        gGroundSpriteSortAxis = axis;
        ground_sprites_sort_by_axis(0, gGroundSpriteCount - 1);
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
        gGroundSpriteNearestDistances[i] = 0x7FFF;
    }
    i = mid;
    if (IN_VIEW(mid)) {
        if (gGroundSpriteCount < gGroundSpriteDrawCapacity) {
            count = gGroundSpriteCount;
        } else {
            count = gGroundSpriteDrawCapacity;
        }
        gGroundSpriteVertexBuffers[gFrameBufferIndex] = (s32)memory_alloc(count << 6, 4, 2, 0);
        if (gGroundSpriteVertexBuffers[gFrameBufferIndex] == 0) {
            return;
        }
    } else {
        gGroundSpriteVertexBuffers[gFrameBufferIndex] = 0;
        return;
    }
    for (count = 0; count < gGroundSpriteDrawCapacity && IN_VIEW(i); i += dir) {
        dist = math_approximate_length(gGroundSprites[i].x - x, gGroundSprites[i].y - y, gGroundSprites[i].z - z);
        if (dist < radius) {
            slot = gGroundSprites[i].type & 0xF;
            if (dist < gGroundSpriteNearestDistances[slot]) {
                gGroundSpriteNearestDistances[slot] = dist;
            }
            camDist = math_approximate_length(gGroundSprites[i].x - camX, gGroundSprites[i].y - camY, gGroundSprites[i].z - camZ);
            if (camDist > 140) {
                if (camDist < 240) {
                    dist = radius - (radius - dist) * (camDist - 140) / 100;
                }
                if (gGroundSpriteFrameAddresses[slot * 26] == 0) {
                    if (gGroundSpriteTextures[slot].source != NULL) {
                        s32 frame;

                        size = gGroundSpriteTextureInfo[gGroundSpriteTextureIds[slot]].frameSize *
                            gGroundSpriteTextureInfo[gGroundSpriteTextureIds[slot]].frames;
                        gGroundSpriteTextures[slot].buffer = memory_alloc_block(gGroundSpriteTextures[slot].size, 1, 2, 1, 0);
                        if (gGroundSpriteTextures[slot].buffer != 0) {
                            gGroundSpriteFrameAddresses[slot * 26] = memory_alloc_block(size, 4, 1, 0, 0);
                            if (gGroundSpriteFrameAddresses[slot * 26] != 0) {
                                rom_read((s32)gGroundSpriteTextures[slot].source, gGroundSpriteTextures[slot].buffer, gGroundSpriteTextures[slot].size, 1);
                                gGroundSpriteTextures[slot].active = 1;
                                size = gGroundSpriteTextureInfo[gGroundSpriteTextureIds[slot]].frameSize;
                                for (frame = 1; frame < 26; frame++) {
                                    gGroundSpriteFrameAddresses[slot * 26 + frame] =
                                        gGroundSpriteFrameAddresses[slot * 26 + frame - 1] + size;
                                }
                            } else {
                                memory_free(gGroundSpriteTextures[slot].buffer);
                            }
                        }
                    }
                } else if (gGroundSpriteTextures[slot].active == 0) {
                    gGroundSpriteTextures[slot].active = 1;
                    memory_set_tag((void *)gGroundSpriteFrameAddresses[slot * 26], 4);
                }
                v = &VTX(gFrameBufferIndex)[count << 2];
                level = gGroundSpritePhases[gGroundSprites[i].phase];
                if (level < 0) {
                    level = 0;
                }
                if (gGroundSpriteTouchPoint[0] != 0) {
                    if (math_approximate_length(gGroundSprites[i].x - gGroundSpriteTouchPoint[0],
                        gGroundSprites[i].y - gGroundSpriteTouchPoint[1],
                                      gGroundSprites[i].z - gGroundSpriteTouchPoint[2]) < 80 &&
                                          gGroundSpriteTextureIds[slot] == 0) {
                        if (gGroundSprites[i].touched != 0x21) {
                            gGroundSprites[i].touched = 0x21;
                            particle_sprite_create_ground_scatter(gGroundSprites[i].x, gGroundSprites[i].y + 0x44,
                                gGroundSprites[i].z, 0, 0, 0xFF, 0);
                        }
                    }
                }
                if (gGroundSprites[i].touched > 0x20) {
                    if (gGroundSprites[i].touched > 0x21) {
                        gGroundSprites[i].touched--;
                    }
                    v[3].v.flag = gGroundSprites[i].height;
                } else {
                    if (dist < 48 && gGroundSpriteTextureIds[slot] == 0) {
                        gGroundSprites[i].touched = 0x22;
                        particle_sprite_create_ground_scatter(gGroundSprites[i].x, gGroundSprites[i].y + 0x44,
                            gGroundSprites[i].z, 0, 0, 0xFF, 0);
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
                if (gGroundSpriteMethods[
                        gGroundSpriteVariantChoices[gGroundSpriteChoiceRows[slot]][gGroundSprites[i].variant].creator]
                        .update != NULL) {
                    if (gGroundSpriteMethods[
                            gGroundSpriteVariantChoices[gGroundSpriteChoiceRows[slot]][gGroundSprites[i].variant].creator]
                            .update(&gGroundSprites[i], v, &level, &v[0].v.cn[3]) != 0) {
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
                    v[0].v.flag = gGroundSpriteTouchedFrames[slot] + slot * 26;
                } else {
                    v[0].v.flag = slot * 26 + (level >> 8);
                }
                v++;
                v->v.flag = gGroundSpriteDrawPasses[slot];
                VTX(gFrameBufferIndex)[(count << 2) + 1].v.tc[0] = VTX(gFrameBufferIndex)[(count << 2) +
                    2].v.tc[0] = gGroundSpriteTexCoordLimits[slot][0];
                VTX(gFrameBufferIndex)[(count << 2) + 2].v.tc[1] = VTX(gFrameBufferIndex)[(count << 2) +
                    3].v.tc[1] = gGroundSpriteTexCoordLimits[slot][1];
                count++;
            }
        }
    }
    gGroundSpriteDrawCount = count;
    if (gPaused == 0) {
        for (i = 0; i < 15; i++) {
            limit = (gGroundSpriteAnimationLengths[i] << 8) - 1;
            if (limit > 256) {
                if ((1 << i) & gGroundSpriteBounceMask) {
                    if ((1 << i) & gGroundSpriteRandomDirectionMask) {
                        // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): speed holds the
                        // random roll, then the step; the ROM keeps both in $a3 (0x1517CA44, 0x1517CAFC); a separate local
                        // grows the 0xD8 frame to 0xE0 and scores 2624.
                        speed = guRandom() % 10;
                        if (speed == 0) {
                            gGroundSpriteReverseBits[i] |= guRandom() % 16;
                        } else if (speed == 1) {
                            gGroundSpriteReverseBits[i] &= guRandom() % 16;
                        } else {
                            speed = gFrameTicks << 5;
                        }
                    } else {
                        speed = gFrameTicks << 6;
                    }
                    for (count = 0, index = i << 2; count < 4; count++, index++) {
                        if (gGroundSpriteReverseBits[i] & (1 << count)) {
                            gGroundSpritePhases[index] -= speed;
                            if (gGroundSpritePhases[index] <= 0) {
                                gGroundSpritePhases[index] = -gGroundSpritePhases[index];
                                gGroundSpriteReverseBits[i] ^= 1 << count;
                            }
                        } else {
                            gGroundSpritePhases[index] += speed;
                            if (gGroundSpritePhases[index] >= limit) {
                                gGroundSpritePhases[index] = limit * 2 - gGroundSpritePhases[index];
                                gGroundSpriteReverseBits[i] ^= 1 << count;
                            }
                        }
                    }
                } else {
                    for (count = 0, index = i << 2; count < 4; count++, index++) {
                        gGroundSpritePhases[index] += gFrameTicks * 48;
                        if (gGroundSpritePhases[index] >= limit) {
                            gGroundSpritePhases[index] -= limit;
                        }
                    }
                }
            }
        }
    }
    i = guRandom() % gGroundSpriteDrawCapacity;
    if (i < gGroundSpriteDrawCount) {
        i <<= 2;
        // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): count holds the loop counter, then
        // the vertex frame number; the ROM loads it into count's register, lhu $s2,6($v0) at 0x1517CCB0; a separate
        // local grows the 0xD8 frame to 0xE0, every other variable tried scores at least 15 more.
        count = VTX(gFrameBufferIndex)[i].v.flag;
        if (count % 26 == 0 && gGroundSpriteTextureIds[count / 26] == 0) {
            particle_sprite_create_ground_scatter(VTX(gFrameBufferIndex)[i].v.ob[0],
                VTX(gFrameBufferIndex)[i].v.ob[1] + 0x44, VTX(gFrameBufferIndex)[i].v.ob[2], 0, 1, 0xFF, 0);
        }
    }
    angle *= 0.01745329238f;
    cosv = cosf(angle) * 128.0f;
    sinv = sinf(angle);
    for (i = 0; i < gGroundSpriteDrawCount; i++) {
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
    gGroundSpriteTouchPoint[0] = 0;
}
void ground_sprites_unpack_textures(void) {
    s32 i;

    for (i = 0; i < 15; i++) {
        if ((void *)gGroundSpriteTextures[i].buffer != NULL) {
            if ((void *)gGroundSpriteFrameAddresses[i * 0x1A] != NULL) {
                func_10006240((void *)gGroundSpriteTextures[i].buffer,
                              (void *)gGroundSpriteFrameAddresses[i * 0x1A], (void *)D_8003809C);
                memory_free(gGroundSpriteTextures[i].buffer);
            }
            gGroundSpriteTextures[i].buffer = 0;
        }
    }
}
s32 ground_sprite_draw_billboard(Gfx *gdl, s16 x, s16 y, s16 z, f32 angle, s32 radius, s32 height, u8 width,
                                 u8 texHeight, s32 texture) {
    s32 count = gGroundSpriteDrawCount;
    s16 dx;
    s16 dz;
    Vtx *v = &((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[count * 4];

    if (gGroundSpriteDrawCount >= gGroundSpriteDrawCapacity) {
        return (s32)gdl;
    }
    gSPDisplayList(gdl++, gGroundSpriteSetupDL);
    gDPSetCombineLERP(gdl++, 0, 0, 0, TEXEL0, 0, 0, 0, TEXEL1, 0, 0, 0, COMBINED, 0, 0, 0, COMBINED);
    gSPClearGeometryMode(gdl++, G_CULL_BACK);
    gDPSetOtherMode(gdl++, 0x182C3F, 0x0C184B50);
    angle *= 0.01745329238f;
    dx = cosf(angle) * radius;
    dz = sinf(angle) * radius;
    v[0].v.ob[0] = v[3].v.ob[0] = x + dx;
    v[1].v.ob[1] = y;
    v[0].v.ob[1] = v[1].v.ob[1];
    v[0].v.ob[2] = v[3].v.ob[2] = z - dz;
    v[1].v.ob[0] = v[2].v.ob[0] = x - dx;
    v[2].v.ob[1] = v[3].v.ob[1] = y + height + height;
    v[1].v.ob[2] = v[2].v.ob[2] = z + dz;
    v[1].v.tc[0] = v[2].v.tc[0] = (width << 5) - 1;
    v[2].v.tc[1] = v[3].v.tc[1] = (texHeight << 5) - 1;
    gSPVertex(gdl++, &((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[count * 4], 4, 0);
    gDPLoadTextureBlock(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, width, (texHeight * 5 + 3) >> 2, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetTile(gdl++, G_IM_FMT_I, G_IM_SIZ_4b, ((width >> 1) + 7) >> 3, (width * texHeight) >> 2, 1, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
    gDPSetTileSize(gdl++, 1, 0, 0, (width - 1) << G_TEXTURE_IMAGE_FRAC, (texHeight - 1) << G_TEXTURE_IMAGE_FRAC);
    ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[count * 4 + 3].v.flag = 0;
    ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[count * 4 + 0].v.flag =
        ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[count * 4 + 1].v.flag =
        ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[count * 4 + 2].v.flag =
        ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[count * 4 + 3].v.flag;
    gSP1Triangle(gdl++, 0, 2, 1, 0);
    gSP1Triangle(gdl++, 0, 3, 2, 0);
    gSPSetGeometryMode(gdl++, G_SHADING_SMOOTH);
    gGroundSpriteDrawCount++;
    return (s32)gdl;
}
void ground_sprite_queue_billboard(s16 x, s16 y, s16 z, f32 yaw, s32 radius, s32 height, u8 frame) {
    s32 index;

    index = gGroundSpriteBillboardCount;
    if (index < 3) {
        (&gGroundSpriteBillboards[index])->x = x;
        (&gGroundSpriteBillboards[index])->y = y;
        (&gGroundSpriteBillboards[index])->z = z;
        (&gGroundSpriteBillboards[index])->angle = yaw;
        (&gGroundSpriteBillboards[index])->radius = radius;
        (&gGroundSpriteBillboards[index])->height = height;
        (&gGroundSpriteBillboards[index])->frame = frame;
        gGroundSpriteBillboardCount = index + 1;
    }
}
void ground_sprite_queue_for_view(s16 x, s16 y, s16 z, s32 view, s32 radius, s32 height) {
    ground_sprite_queue_billboard(
        x,
        y,
        z,
        gCameras[view].viewYaw,
        radius,
        height,
        gGroundSpriteBillboardPhase >> 3);
}
s32 ground_sprites_flush(s32 gdl, s32 textureBase) {
    s32 saved;
    s32 v;

    saved = gGroundSpriteDrawCount;
    gGroundSpriteBillboardPhase += 5;
    v = gGroundSpriteBillboardPhase;
    if (v >= 200) {
        gGroundSpriteBillboardPhase = v - 200;
    }
    while (gGroundSpriteBillboardCount != 0) {
        gGroundSpriteBillboardCount--;
        if (textureBase != 0) {
            gdl = ground_sprite_draw_billboard((Gfx *)gdl, gGroundSpriteBillboards[gGroundSpriteBillboardCount].x,
                                            gGroundSpriteBillboards[gGroundSpriteBillboardCount].y,
                                 gGroundSpriteBillboards[gGroundSpriteBillboardCount].z,
                                     gGroundSpriteBillboards[gGroundSpriteBillboardCount].angle,
                                 (u16)gGroundSpriteBillboards[gGroundSpriteBillboardCount].radius,
                                     (u16)gGroundSpriteBillboards[gGroundSpriteBillboardCount].height, 0x10,
                                 0x20, ((gGroundSpriteBillboards[gGroundSpriteBillboardCount].frame *
                                     0x280) << 1) + textureBase);
        }
    }
    gGroundSpriteDrawCount = saved;
    return gdl;
}
Gfx *render_set_tint_colors(Gfx *, s32, s32, s32);

void ground_sprites_draw(Gfx **gdl, s32 pass) {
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
    if (gGroundSpriteVertexBuffers[gFrameBufferIndex] == 0) {
        return;
    }
    *gdl = (Gfx *)ground_sprites_flush((s32)*gdl, gGroundSpriteBillboardTextureBase);
    if (gGroundSpriteCount == 0 || gGroundSpriteDrawCount == 0) {
        return;
    }
    k = 0;
    gSPDisplayList((*gdl)++, gGroundSpriteSetupDL);
    *gdl = render_set_tint_colors(*gdl, 0xFF, 0xFF, 0);
    i = 0;
    while (i < gGroundSpriteDrawCount) {
        done = 0;
        rem = gGroundSpriteDrawCount - i;
        n = (rem > 4) ? 16 : rem * 4;
        for (j = 0; j < n; j += 4) {
            if (pass != ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[i * 4 + j + 1].v.flag) {
                done |= 1 << j;
            }
        }
        if (done != 0x1111) {
            gSPVertex((*gdl)++, &((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[i * 4], n, 0);
            for (j = 0; j < n; j += 4) {
                while (k < n && (tex != ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[i * 4 + k].v.flag ||
                       ((1 << k) & done))) {
                    k += 4;
                }
                if (k >= n && done != 0x1111) {
                    k = 0;
                    while ((1 << k) & done) {
                        k += 4;
                    }
                    if (tex != ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[i * 4 + k].v.flag && k < n) {
                        tex = ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[i * 4 + k].v.flag;
                        w = (((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[i * 4 + k + 2].v.tc[0] + 1) >> 5;
                        h = (((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[i * 4 + k + 2].v.tc[1] + 1) >> 5;
                        gDPLoadTextureBlock((*gdl)++, gGroundSpriteFrameAddresses[tex], G_IM_FMT_RGBA,
                                            G_IM_SIZ_16b, w, (h * 5 + 3) >> 2, 0,
                                            G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                            G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                        gDPSetTile((*gdl)++, G_IM_FMT_I, G_IM_SIZ_4b, ((w >> 1) + 7) >> 3, (w * h) >> 2, 1, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
                        gDPSetTileSize((*gdl)++, 1, 0, 0, (w - 1) << G_TEXTURE_IMAGE_FRAC, (h - 1) << G_TEXTURE_IMAGE_FRAC);
                    }
                }
                if (k < n && !((1 << k) & done)) {
                    ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[i * 4 + k + 3].v.flag = 0;
                    ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[i * 4 +
                        k].v.flag = ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[i * 4 + k + 1].v.flag =
                        ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[i * 4 + k + 2].v.flag =
                            ((Vtx *)gGroundSpriteVertexBuffers[gFrameBufferIndex])[i * 4 + k + 3].v.flag;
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

void ground_sprites_build_visible(s32, s32, s32, s32, f32, s32, s32, s32);

void ground_sprites_update_visible(void) {
    s32 i;

    if (gGroundSpriteCount != 0) {
        for (i = 0; i < 15; i++) {
            gGroundSpriteTextures[i].active = 0;
        }
        ground_sprites_build_visible((s32)gActors[0].x_position,
            (s32)gActors[0].y_position,
            (s32)gActors[0].z_position, 1500,
            gCameras->viewYaw,
            (s32)gCameras->position.x,
            (s32)gCameras->position.y,
            (s32)gCameras->position.z);
        for (i = 0; i < 15; i++) {
            if (gGroundSpriteFrameAddresses[i * 26] != 0 && gGroundSpriteTextures[i].active == 0) {
                gGroundSpriteFrameAddresses[i * 26] = 0;
                gGroundSpriteTextures[i].buffer = 0;
            }
        }
    }
}
void ground_sprites_set_touch_point(s32 x, s32 y, s32 z) {
    gGroundSpriteTouchPoint[0] = x;
    gGroundSpriteTouchPoint[1] = y;
    gGroundSpriteTouchPoint[2] = z;
}

/*
 * This unit's complete .data section, 0x8008CEB0-0x8008CFE8 plus end-of-object padding to 0x8008CFF0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * game_36680 reads the counters, the creator table and the choice table and keeps its extern.
 */

u8 gGroundSpriteBillboardCount = 0;
s32 gGroundSpriteSortAxis = 0;
GroundSpriteCreator gGroundSpriteMethods[6] = {
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))ground_sprites_scatter_on_triangle, NULL, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))ground_sprite_place_with_sound, ground_sprite_update_height, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))ground_sprites_place_rising, ground_sprite_update_rising, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))ground_sprites_place_held_frame, ground_sprite_update_held_frame, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))ground_sprites_place_pattern, NULL, 0 },
    { (s32 (*)(s32, s32, s32, s32, s32, s16 **))ground_sprites_place_arcing, ground_sprite_update_arcing, 0 },
};
GroundSpriteChoice gGroundSpriteVariantChoices[5][8] = {
    { { 0, 1 }, { 0, 2 }, { 4, 0 }, { 0, 4 }, { 4, 1 }, { 0, 6 }, { 4, 2 }, { 0, 8 } },
    { { 1, 500 }, { 1, 250 }, { 1, 125 }, { 1, 62 }, { 1, 46 }, { 1, 31 }, { 1, 15 }, { 0, 1 } },
    { { 2, 1 }, { 2, 2 }, { 2, 3 }, { 2, 4 }, { 2, 5 }, { 2, 6 }, { 2, 7 }, { 0, 1 } },
    { { 3, 1 }, { 3, 2 }, { 3, 3 }, { 3, 4 }, { 3, 5 }, { 3, 6 }, { 3, 7 }, { 0, 1 } },
    { { 5, 1 }, { 5, 2 }, { 5, 3 }, { 5, 4 }, { 5, 5 }, { 5, 6 }, { 0, 1 }, { 0, 3 } },
};

Gfx gGroundSpriteSetupDL[] = {
    gsSPMatrix(&gMatrixIdentityPhysical, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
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
