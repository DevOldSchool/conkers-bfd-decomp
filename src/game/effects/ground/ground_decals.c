#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/ground/ground_decals.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_animated_emission_controllers.md
 */

/* Texture coordinates of the four corners of a decal quad, one table per texture size (64, 32 and 16 texels). decal_set_vertices_on_triangle picks one, rotates it and writes it to the vertices.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s16 gDecalTexcoords64[4][2] = { { 2048, 0 }, { 0, 0 }, { 0, 2048 }, { 2048, 2048 } };
const s16 gDecalTexcoords32[4][2] = { { 1024, 0 }, { 0, 0 }, { 0, 1024 }, { 1024, 1024 } };
const s16 gDecalTexcoords16[4][2] = { { 512, 0 }, { 0, 0 }, { 0, 512 }, { 512, 512 } };

typedef struct DecalEffect {
    u8 unk_0[0x10];
    Vtx vertices[4];
    s16 timer;
    s16 framePosition;
    s16 frameStep;
    u16 color;
    u8 textureIndex;
    u8 flags;
} DecalEffect;

DecalEffect *decal_allocate(s16 lifetime, u16 color, u8 textureIndex, s32 flags, s32 frameStep, s32 alternateClass,
                            u8 key, s32 group) {
    DecalEffect *decal;

    decal = effect_create(alternateClass == 0 ? 0xF : 0x43, group, 0x60, 1, key, 1);
    if (decal == 0) {
        return 0;
    }
    decal->timer = lifetime;
    decal->framePosition = 0;
    decal->frameStep = frameStep;
    decal->color = color;
    decal->textureIndex = textureIndex;
    decal->flags = flags;
    decal->vertices[0].v.flag = 0;
    decal->vertices[1].v.flag = 0;
    decal->vertices[2].v.flag = 0;
    decal->vertices[3].v.flag = 0;
    return decal;
}
DecalEffect *decal_allocate(s16, u16, u8, s32, s32, s32, u8, s32);
s32 decal_set_vertices_on_ground(s32, f32, f32, f32, f32, s32, s32, u8);

void decal_create(f32 positionX, f32 positionY, f32 positionZ, s16 lifetime,
                    u16 color, u8 textureIndex, f32 yaw, s32 offset,
                    s32 size, s32 flags, s32 frameStep, s32 alternateClass,
                    u8 key, s32 group) {
    DecalEffect *object;

    object = decal_allocate(lifetime, color, textureIndex, flags, frameStep, alternateClass, key, group);
    if (object != 0) {
        if (!(flags & 2)) {
            if (decal_set_vertices_on_ground((s32)object->vertices, positionX, positionY, positionZ, yaw, offset, size,
                              gEffectTextureSources[object->textureIndex]->width) == 0) {
                effect_destroy(object);
            }
        } else {
            object->vertices[0].v.ob[0] = object->vertices[3].v.ob[0] = positionX - (f32)size;
            object->vertices[1].v.ob[0] = object->vertices[2].v.ob[0] = (f32)size + positionX;
            object->vertices[0].v.ob[1] = object->vertices[1].v.ob[1] = object->vertices[2].v.ob[1] = object->vertices[3].v.ob[1] = positionY;
            object->vertices[0].v.ob[2] = object->vertices[1].v.ob[2] = positionZ - (f32)size;
            object->vertices[2].v.ob[2] = object->vertices[3].v.ob[2] = (f32)size + positionZ;
            object->vertices[0].v.tc[0] = object->vertices[3].v.tc[0] = 0x2000;
            object->vertices[1].v.tc[0] = object->vertices[2].v.tc[0] = (gEffectTextureSources[textureIndex]->width + 0x100) << 5;
            object->vertices[0].v.tc[1] = object->vertices[1].v.tc[1] = 0x2000;
            object->vertices[2].v.tc[1] = object->vertices[3].v.tc[1] = (gEffectTextureSources[textureIndex]->height + 0x100) << 5;
        }
    }
}
DecalEffect *decal_allocate(s16, u16, u8, s32, s32, s32, u8, s32);
s32 decal_set_vertices_on_triangle(Vtx_t *, s32, f32, f32, f32, f32, s32, u8);
f32 cosf(f32);
f32 sinf(f32);
void collision_query_ground_default(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32);

void decal_create_on_triangle(f32 positionX, f32 positionY, f32 positionZ, s32 surface,
                   s16 lifetime, u16 color, u8 textureIndex, s32 size, s32 flags,
                   s32 frameStep, s32 alternateClass, u8 key, s32 group) {
    DecalEffect *object;

    object = decal_allocate(lifetime, color, textureIndex, flags, frameStep, alternateClass,
                           (u8)key, group);
    if (object != 0) {
        if (decal_set_vertices_on_triangle(&object->vertices[0].v, surface, positionX, positionY,
                          positionZ, 0.0f, size,
                          gEffectTextureSources[object->textureIndex]->width) == 0) {
            effect_destroy(object);
        }
    }
}

void decal_update(DecalEffect *decal) {
    s16 timer;
    s32 frames;

    timer = decal->timer;
    if (timer < -1) {
        decal->timer = timer + 1;
        if (decal->timer == -1) {
            effect_destroy(decal);
        }
    } else {
        if (timer == 0) {
            decal->timer = -3;
            return;
        }
        if (timer != -1) {
            if (!(decal->flags & 4)) {
                if (gFrameTicks < timer) {
                    decal->timer = timer - gFrameTicks;
                } else {
                    decal->timer = 0;
                }
            }
            decal->framePosition += decal->frameStep;
            frames = gEffectTextureSources[decal->textureIndex]->frames;
            if (((s16) decal->framePosition / 256) >= (s32) frames) {
                if (decal->flags & 4) {
                    decal->timer = -3;
                    return;
                }
                decal->framePosition = (frames << 8) - 0x100;
            }
        }
    }
}
typedef struct Game1720C4Owner {
    u8 unk_0[0x10];
    void *vertices;
} Game1720C4Owner;

s32 texture_source_load(s32, TextureSource *, s32, void *, s32, s32, s32, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *decal_draw(Gfx *gdl, DecalEffect *decal, s32 view) {
    s32 red;
    s32 green;
    s32 blue;
    s32 alpha;
    s32 wantCycle;
    s32 cycle;
    s32 combine;
    s32 wantCombine;
    u32 word;
    Game1720C4Owner owner;
    u32 data;
    s32 frame;
    s32 changed;
    TextureSource *descriptor;
    s32 modeH;
    s32 modeL;

    changed = 1;
    if (decal->timer >= 2) {
        descriptor = gEffectTextureSources[decal->textureIndex];
        frame = decal->framePosition >> 8;
        word = descriptor->image.id;
        data = word;
        if (word >= 0x10000000U) {
            data = ((u32 *)word)[frame];
            frame = 0;
        }
        if (data != gEffectLastImage || frame != gEffectLastFrame) {
            gdl = (Gfx *)texture_source_load((s32)gdl, descriptor, decal->framePosition, &owner, 0, 0, 0, 2, 3);
            gEffectLastImage = data;
            gEffectLastFrame = frame;
        }
        cycle = gEffectBlendMode & 0xF;
        combine = gEffectBlendMode & 0xF0;
        if (!(decal->flags & 1)) {
            wantCycle = 1;
        } else {
            wantCycle = 2;
        }
        if (descriptor->format == 5) {
            wantCycle += 2;
        }
        if (cycle != wantCycle) {
            cycle = wantCycle;
            if (changed) {
                gDPPipeSync(gdl++);
            }
            changed = 0;
            switch (wantCycle) {
            case 1:
                modeH = G_CYC_1CYCLE;
                modeL = 0x504DD8;
                break;
            case 2:
                modeH = G_CYC_1CYCLE;
                modeL = 0x504B50;
                break;
            case 3:
                modeH = G_CYC_2CYCLE;
                modeL = 0x0C184DD8;
                break;
            case 4:
                modeH = G_CYC_2CYCLE;
                modeL = 0x0C184B50;
                break;
            }
            gDPSetAlphaCompare(gdl++, G_AC_NONE);
            gSPClearGeometryMode(gdl++, G_FOG | G_LOD);
        }
        // RULE-EXCEPTION: uninitialised read, when cycle == wantCycle the reference loads modeH and modeL from homes it never stored on that path (0x151721E8 beq $t0,$v1 to 0x151722BC lw $t5,0x84($sp); 0x151722DC lw $a2,0x80($sp)); initialising both to 0 scores 3738
        // RULE-EXCEPTION: cast, changed is a word (0x151720E4 sw $t6,0x8C($sp); 0x151721EC lw $t3,0x8C($sp)) passed as the callee's u8 * (0x151721D8 addiu $a3,$sp,0x8C); a u8 changed scores 1005
        gdl = render_set_other_mode(gdl, modeH | G_TP_PERSP | gTextureLutMode | G_TF_BILERP | G_TC_FILT | G_CD_NOISE | G_AD_DISABLE, modeL, (u8 *)&changed);
        if (!(decal->flags & 8)) {
            if (descriptor->format == 0) {
                if (decal->color != 0) {
                    wantCombine = 0x10;
                } else {
                    wantCombine = 0x20;
                }
            } else if (descriptor->format == 5) {
                if (decal->color != 0) {
                    wantCombine = 0x60;
                } else {
                    wantCombine = 0x50;
                }
            } else {
                wantCombine = 0x30;
            }
        } else {
            wantCombine = 0x40;
        }
        if (combine != wantCombine) {
            combine = wantCombine;
            if (changed) {
                gDPPipeSync(gdl++);
            }
            switch (wantCombine) {
            case 0x10:
                gDPSetCombine(gdl++, 0x30B261, 0xFF67FFFF);
                break;
            case 0x20:
                gDPSetCombine(gdl++, 0xFFB3FF, 0xFF64FE7F);
                break;
            case 0x30:
                gDPSetCombine(gdl++, 0xFF97FF, 0xFF2DFEFF);
                break;
            case 0x40:
                gDPSetCombine(gdl++, 0xFFFFFF, 0xFFFCF279);
                break;
            case 0x50:
                gDPSetCombine(gdl++, 0xFFB5FF, 0xFFFCFE38);
                break;
            case 0x60:
                gDPSetCombine(gdl++, 0x30B5FF, 0xFFFFFE38);
                break;
            }
        }
        gEffectBlendMode = cycle | combine;
        red = (decal->color >> 8) & 0xF8;
        green = (decal->color >> 3) & 0xF8;
        blue = (decal->color << 2) & 0xF8;
        if (decal->timer >= 0x1A) {
            alpha = 0xFF;
        } else {
            alpha = decal->timer * 10;
        }
        if (red != gRenderPrimRed || green != gRenderPrimGreen || blue != gRenderPrimBlue ||
             alpha != gRenderPrimAlpha) {
            gRenderPrimRed = red;
            gRenderPrimGreen = green;
            gRenderPrimBlue = blue;
            gRenderPrimAlpha = alpha;
            if (changed) {
                gDPPipeSync(gdl++);
            }
            gDPSetPrimColor(gdl++, 1, 0, red, green, blue, alpha);
        }
        gSPVertex(gdl++, decal->vertices, 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 0, 2, 3, 0);
    }
    return gdl;
}
s32 collision_triangle_slopes(s16 **, s16 (*)[3], f32 *, f32 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 decal_set_vertices_on_triangle(Vtx_t *vtx, s32 surface, f32 posX, f32 posY, f32 posZ, f32 yaw, s32 size,
                                   u8 textureWidth) {
    // RULE-EXCEPTION: frame, found, yawDelta and maxLenSq have homes that no instruction touches; without any one of them the frame is 0xA0, not 0xA8
    s32 found;
    f32 yawDelta;
    f32 maxLenSq;
    const s16 (*uvTable)[2];
    f32 lenA;
    f32 lenB;
    f32 minSq;
    f32 axes[2][3];
    f32 denom;
    f32 yawAngle;
    f32 slopeZ;
    f32 slopeX;
    f32 centerU;
    f32 centerV;
    f32 rotCos;
    f32 rotSin;
    s32 negHalf;
    f32 lenSqB;
    s32 half;
    s32 i;

    half = size / 16;
    if (half == 0) {
        half = 1;
    }
    found = collision_triangle_slopes((s16 **)surface, NULL, &slopeX, &slopeZ);
    if (found == 0) {
        return 0;
    }
    axes[0][0] = 0.0f;
    negHalf = -half;
    axes[0][2] = negHalf;
    axes[0][1] = slopeX * axes[0][0] + slopeZ * axes[0][2];
    denom = (slopeZ + slopeZ) * (-axes[0][1] - axes[0][1]) + ((-axes[0][2] - axes[0][2]) + (-axes[0][2] - axes[0][2]));
    if (denom == 0.0f) {
        denom = 0.001f;
    }
    axes[1][0] = negHalf;
    axes[1][1] = ((slopeX * axes[1][0] + slopeX * axes[1][0]) * (-axes[0][2] - axes[0][2])) / denom;
    if (slopeZ == 0.0f) {
        axes[1][2] = 0.0f;
    } else {
        axes[1][2] = (axes[1][1] - slopeX * axes[1][0]) / slopeZ;
    }
    lenA = axes[0][0] * axes[0][0] + axes[0][1] * axes[0][1] + axes[0][2] * axes[0][2];
    maxLenSq = 100000000.0f;
    if (maxLenSq < lenA) {
        lenA = maxLenSq;
    }
    minSq = half * half;
    if (lenA < minSq) {
        lenA = minSq;
    }
    lenA = sqrtf(lenA);
    lenSqB = axes[1][0] * axes[1][0] + axes[1][1] * axes[1][1] + axes[1][2] * axes[1][2];
    if (lenSqB > 100000000.0f) {
        lenSqB = 100000000.0f;
    }
    if (lenSqB < minSq) {
        lenSqB = minSq;
    }
    lenB = sqrtf(lenSqB);
    for (i = 0; i < 3; i++) {
        axes[0][i] = (axes[0][i] * size) / lenA;
        axes[1][i] = (axes[1][i] * size) / lenB;
        vtx[0].ob[i] = axes[0][i];
        vtx[1].ob[i] = axes[1][i];
        vtx[2].ob[i] = -axes[0][i];
        vtx[3].ob[i] = -axes[1][i];
    }
    yawDelta = yaw - 225.0f;
    yawAngle = yawDelta * 0.017453292f;
    rotCos = cosf(yawAngle);
    rotSin = sinf(yawAngle);
    if (textureWidth == 0x10) {
        centerV = centerU = 256.0f;
        uvTable = gDecalTexcoords16;
    } else if (textureWidth == 0x20) {
        centerV = centerU = 512.0f;
        uvTable = gDecalTexcoords32;
    } else {
        centerV = centerU = 1024.0f;
        uvTable = gDecalTexcoords64;
    }
    for (i = 0; i < 4; i++) {
        vtx[i].tc[0] = ((uvTable[i][0] - centerU) * rotCos - (uvTable[i][1] - centerV) * rotSin) + centerU + 8192.0f;
        vtx[i].tc[1] = ((uvTable[i][0] - centerU) * rotSin + (uvTable[i][1] - centerV) * rotCos) + centerV + 8192.0f;
    }
    for (i = 0; i < 4; i++) {
        vtx[i].ob[0] = vtx[i].ob[0] + posX;
        vtx[i].ob[1] = vtx[i].ob[1] + posY;
        vtx[i].ob[2] = vtx[i].ob[2] + posZ;
    }
    return 1;
}
s32 decal_set_vertices_on_ground(s32 vtx, f32 positionX, f32 positionY, f32 positionZ, f32 yaw,
                   s32 offset, s32 size, u8 textureWidth) {
    f32 scale;
    f32 directionZ;
    f32 directionX;
    s32 sp48;
    f32 groundY;
    s32 surface;

    directionZ = cosf((yaw - 90.0f) * 0.017453292f);
    directionX = sinf((yaw - 90.0f) * 0.017453292f);
    scale = (f32)offset;
    positionX += scale * directionX;
    positionZ += scale * directionZ;
    collision_query_ground_default((s32)&surface, 0, (s32)&groundY, 0, (s32)&sp48, 0,
                  positionX, positionY, positionZ, positionY, 0, 0);
    if (surface == 0) {
        return 0;
    }
    if (groundY == -10000.0f) {
        return 0;
    }
    return decal_set_vertices_on_triangle((Vtx_t *)vtx, surface, positionX, groundY, positionZ, yaw, size,
                                          textureWidth);
}

/*
 * This unit's complete .data section, 0x8008CC30-0x8008CC70: the start and end display lists of
 * its entries in effect_dispatch_and_lifetime's table.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

Gfx gDecalSetupDL[] = {
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPClearGeometryMode(G_CULL_BOTH | G_FOG | G_LOD),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

Gfx gDecalEndDL[] = {
    gsSPSetGeometryMode(G_CULL_BACK),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};
