#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/fire/flame_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

typedef struct FlameParams {
    Vec3f position;
    f32 maxWidth;
    f32 maxHeight;
    f32 minWidth;
    f32 minHeight;
    f32 peakHeight;
    s16 maxFrameSpeed;
    s16 minFrameSpeed;
    s16 timer;
    u8 color[4];
    u16 flags;
    u8 alpha;
    u8 intensity;
    u8 updateCallback;
    u8 expiredCallback;
    s32 extraSize;
    u8 finalUpdate;
    u8 unk_35[3];
    f32 accelerationY;
    f32 ceilingY;
    f32 shrinkRate;
    f32 growthRate;
} FlameParams;

typedef struct FlameMotion {
    f32 maxWidth, minWidth, targetWidth;
    s16 widthTimer;
    s16 widthTimerRange;
    f32 widthRate;
    f32 maxHeight, minHeight, peakHeight, targetHeight;
    s16 heightTimer;
    s16 heightTimerRange;
    f32 heightRate;
    s32 maxFrameSpeed, minFrameSpeed, targetFrameSpeed;
    s16 frameSpeedTimer;
    s16 frameSpeedTimerRange;
    f32 frameSpeedRate;
    f32 shrinkRate;
    f32 growthRate;
    u8 finalUpdate;
    u8 unk_49[3];
    f32 ceilingY;
} FlameMotion;

void *memcpy(void *, const void *, u32);
void collision_select_layer(s32);
s32 spatial_tree_find_leaf(s32, s32);
void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);

void *flame_create(FlameParams *params, u8 vertexCallback, u8 useVisibility, u8 textureChoice, u8 eventKey,
                   s32 group) {
    BeamEffect *result;
    BeamEffectParams packet;
    FlameMotion motion;
    s32 flip;

    packet.flags = params->flags | 0x40000000;
    packet.position = params->position;
    if (useVisibility) {
        packet.flags |= 0x01000000;
        collision_select_layer(0);
        packet.visibility = (s16 *)spatial_tree_find_leaf(packet.position.x, packet.position.z);
    } else {
        packet.flags &= ~0x01000000;
        packet.visibility = 0;
    }
    switch (textureChoice) {
    case 1:
        packet.texture = 0x13;
        break;
    case 2:
        packet.texture = 0x71;
        break;
    case 0:
    default:
        if (random_u32() & 1) {
            packet.texture = 0x13;
        } else {
            packet.texture = 0x14;
        }
        break;
    }
    packet.modes = 0x301;
    packet.timer = params->timer;
    packet.red = params->color[0];
    packet.green = params->color[1];
    packet.blue = params->color[2];
    packet.colorAlpha = params->color[3];
    packet.alpha = params->alpha;
    packet.intensity = params->intensity;
    packet.unk_28.x = 0.0f;
    packet.unk_28.y = 0.0f;
    packet.unk_28.z = 0.0f;
    packet.unk_34.x = params->accelerationY;
    packet.unk_34.y = 0.0f;
    packet.unk_34.z = 1.0f;
    motion.maxWidth = params->maxWidth;
    motion.minWidth = params->minWidth;
    motion.targetWidth = (motion.maxWidth + motion.minWidth) * 0.5f;
    motion.widthTimer = 0;
    motion.widthTimerRange = 6;
    motion.widthRate = 0.186f;
    motion.maxHeight = params->maxHeight;
    motion.minHeight = params->minHeight;
    motion.peakHeight = params->peakHeight;
    motion.targetHeight = (motion.maxHeight + motion.minHeight) * 0.5f;
    motion.heightTimer = 0;
    motion.heightTimerRange = 0x11;
    motion.heightRate = 0.359f;
    motion.maxFrameSpeed = params->maxFrameSpeed;
    motion.minFrameSpeed = params->minFrameSpeed;
    motion.targetFrameSpeed = 0;
    motion.frameSpeedTimer = 0;
    motion.frameSpeedTimerRange = 0xF;
    motion.frameSpeedRate = 0.231f;
    motion.shrinkRate = params->shrinkRate;
    motion.growthRate = params->growthRate;
    packet.frame = 0;
    packet.frameSpeed = (motion.maxFrameSpeed + motion.minFrameSpeed) >> 1;
    packet.width = 0.0f;
    packet.height = 0.0f;
    motion.finalUpdate = params->finalUpdate;
    motion.ceilingY = params->ceilingY;
    if (random_u32() & 1) {
        flip = 1;
    } else {
        flip = 0;
    }
    result = beam_effect_create(&packet, params->updateCallback, 0xE, params->expiredCallback, vertexCallback,
                                flip | 2,
                           params->extraSize + 0x50, eventKey, group);
    if (result != NULL) {
        memcpy((u8 *)(result + 1), &motion, 0x50);
    }
    return result;
}
f32 random_fraction(void);

s32 flame_flicker(BeamEffect *flame) {
    FlameMotion *motion;
    u32 random;
    s32 minFrameSpeed;

    motion = (FlameMotion *)(flame + 1);
    motion->widthTimer -= gFrameTicks;
    if (motion->widthTimer < 0) {
        motion->widthTimer = random_u32() % (u32)motion->widthTimerRange;
        motion->targetWidth = random_fraction() * (motion->maxWidth - motion->minWidth) + motion->minWidth;
    }
    flame->width += (motion->targetWidth - flame->width) * motion->widthRate;
    motion->heightTimer -= gFrameTicks;
    if (motion->heightTimer < 0) {
        motion->heightTimer = random_u32() % (u32)motion->heightTimerRange;
        if (random_u32() & 3) {
            motion->targetHeight = random_fraction() * (motion->maxHeight - motion->minHeight) + motion->minHeight;
        } else {
            motion->targetHeight = random_fraction() * (motion->peakHeight - motion->maxHeight) + motion->maxHeight;
        }
    }
    flame->height += (motion->targetHeight - flame->height) * motion->heightRate;
    motion->frameSpeedTimer -= gFrameTicks;
    if (motion->frameSpeedTimer < 0) {
        motion->frameSpeedTimer = random_u32() % (u32)motion->frameSpeedTimerRange;
        random = random_u32();
        minFrameSpeed = motion->minFrameSpeed;
        motion->targetFrameSpeed = random % (u32)(motion->maxFrameSpeed - minFrameSpeed + 1) + minFrameSpeed;
    }
    flame->frameSpeed += (s32)(((f32)motion->targetFrameSpeed - (f32)flame->frameSpeed) * motion->frameSpeedRate);
    if (flame->timer < 5) {
        beam_effect_set_callbacks(flame, flame->updateCallback, motion->finalUpdate, flame->expiredCallback,
                                  flame->vertexCallback);
        flame->timer = 0x12C;
        flame->flags &= ~1;
    }
    return 1;
}

s32 flame_grow(BeamEffect *flame) {
    FlameMotion *motion = (FlameMotion *)(flame + 1);
    s32 flags = flame->unk_74;
    s32 ready = TRUE;

    if (!(flags & 2)) {
        flame->width += (motion->targetWidth - flame->width) * motion->growthRate;
        if (motion->targetWidth * 0.95f < flame->width) {
            flags = flame->unk_74 |= 2;
        } else {
            ready = FALSE;
            flags = flame->unk_74;
        }
    }
    if (!(flags & 8)) {
        flame->height += (motion->targetHeight - flame->height) * motion->growthRate;
        if (motion->targetHeight * 0.95f < flame->height) {
            flame->unk_74 |= 8;
        } else {
            ready = FALSE;
        }
    }
    if (ready) {
        beam_effect_set_callbacks(flame, flame->updateCallback, 0xD, flame->expiredCallback, flame->vertexCallback);
    }
    if (flame->timer < 5) {
        beam_effect_set_callbacks(flame, flame->updateCallback, motion->finalUpdate, flame->expiredCallback,
                                  flame->vertexCallback);
        flame->timer = 100;
        flame->flags &= ~1;
    }
    return 1;
}
s32 flame_shrink(BeamEffect *flame) {
    flame->width -= flame->width * ((FlameMotion *)(flame + 1))->shrinkRate;
    flame->height -= flame->height * ((FlameMotion *)(flame + 1))->shrinkRate;
    if ((flame->width < 2.0f) || (flame->height < 2.0f)) {
        return 0;
    }
    return 1;
}

s32 flame_rise_and_shrink(BeamEffect *flame) {
    f32 height;
    f32 width;
    f32 shrinkRate;

    width = flame->width;
    shrinkRate = ((FlameMotion *)(flame + 1))->shrinkRate;
    height = flame->height;
    flame->width = (f32) (width - (width * shrinkRate));
    flame->height = (f32) (height - (height * shrinkRate));
    flame->unk_4C.y += flame->unk_4C.x * gFrameTimeStep;
    flame->position.y += flame->unk_4C.y * gFrameTimeStep;
    if (((FlameMotion *)(flame + 1))->ceilingY < flame->position.y) {
        return 0;
    }
    if ((flame->width < 4.0f) || (flame->height < 4.0f)) {
        return 0;
    }
    return 1;
}
void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

typedef struct FlameVertex {
    s16 x, y, z, flag;
    u8 other[8];
} FlameVertex;

typedef struct FlameQuad {
    u8 unk_0[0x2C];
    f32 width;
    f32 height;
    f32 x, y, z;
    u8 unk_40[0x80];
    u8 templateData[0x40];
    u8 *buffers[1];
} FlameQuad;

void *flame_build_vertices(FlameQuad *flame, s16 view) {
    FlameVertex *vertices;
    void *result;
    f32 offsetZ;
    f32 offsetX;
    u8 fresh;

    double_buffer_get(flame->buffers, view, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            memcpy(flame->buffers[view], flame->templateData, 0x40);
            memcpy(flame->buffers[view] + 0x40, flame->templateData, 0x40);
        }
    } else {
        return 0;
    }
    offsetZ = gViewYawSin[view] * flame->width;
    offsetX = gViewYawCos[view] * flame->width;
    vertices[0].x = vertices[3].x = (s32)(flame->x + offsetX);
    vertices[0].y = vertices[1].y = (s32)flame->y;
    vertices[0].z = vertices[3].z = (s32)(flame->z - offsetZ);
    vertices[1].x = vertices[2].x = (s32)(flame->x - offsetX);
    vertices[2].y = vertices[3].y = (s32)(flame->y + flame->height);
    vertices[1].z = vertices[2].z = (s32)(flame->z + offsetZ);
    return result;
}
typedef struct {
    s32 values[3];
} FlamePuffPosition;

typedef struct {
    FlamePuffPosition position;
    u8 unk_C[0xA];
    s16 scaleX;
    s16 scaleY;
    s16 scaleStepX;
    s16 scaleStepY;
    s16 vx;
    s16 vz;
    s16 vy;
    s16 gravity;
    s16 lifetime;
    u8 red;
    u8 green;
    u8 blue;
    u8 envRed;
    u8 envGreen;
    u8 envBlue;
    u8 brightness;
    s8 alpha;
    s8 fade;
    s8 endFlags;
} FlamePuffParams;

void color_palette_random(u8, u8 *, u8 *, u8 *);
void moving_effect_create_puff();

s32 flame_emit_puff_on_expiry(void *flame) {
    u8 puffStorage[sizeof(FlamePuffParams)];
    FlamePuffParams *puff = (FlamePuffParams *)puffStorage;

    puff->position = *(FlamePuffPosition *)&((BeamEffect *)flame)->position;
    puff->scaleX = 0;
    puff->scaleY = 0;
    puff->scaleStepY = (random_u32() % 6U) + 8;
    puff->scaleStepX = puff->scaleStepY;
    puff->vx = 0;
    puff->vz = 0;
    puff->vy = (random_u32() % 201U) + 0x64;
    puff->gravity = (random_u32() % 5U) + 3;
    puff->lifetime = 0x258;
    color_palette_random(3, &puff->red, &puff->green, &puff->blue);
    color_palette_random(4, &puff->envRed, &puff->envGreen, &puff->envBlue);
    puff->brightness = 0xFF;
    puff->alpha = (random_u32() % 65U) + 0x5C;
    puff->fade = (random_u32() % 3U) + 1;
    puff->endFlags = 0;
    moving_effect_create_puff(puff, 1);
    return 0;
}
