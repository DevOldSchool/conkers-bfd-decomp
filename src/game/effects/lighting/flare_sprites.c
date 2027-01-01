#include "types.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/effects/lighting/flare_sprites.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_indexed_controller_view_worklist.md
 */

/* One sprite size row per lens flare kind. flare_draw_sprites reads seven sizes in
 * row 0 and three in row 1. gFlareSpriteCounts leaves four sizes in row 1 unused.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gFlareSpriteSizes[2][7] = { { 128, 64, 128, 255, 128, 64, 128 }, { 32, 64, 32, 32, 32, 32, 32 } };

void *memory_alloc(s32, s32, s32, s32);

FlareNode *flare_create(s32 kind, s32 intensity) {
    FlareNode *node;
    FlareNode **link;
    FlareNode *result;

    node = gFlares;
    if (node != 0) {
        while (node->next != 0) {
            node = node->next;
        }
        link = &node->next;
    } else {
        link = &gFlares;
    }
    result = memory_alloc(sizeof(FlareNode), 1, 0, 1);
    if (result == 0) {
        return 0;
    }
    *link = result;
    result->next = 0;
    result->level = 0;
    result->flags = 0;
    result->screenY = 0.0f;
    result->screenX = 0.0f;
    result->kind = kind;
    result->intensity = intensity;
    return result;
}
/* Call context: memory_free: unique active project prototype */
void memory_free(s32);

void flare_free(FlareNode *node) {
    FlareNode *prev;

    if (node == gFlares) {
        gFlares = node->next;
    } else {
        prev = gFlares;
        while (prev != 0 && prev->next != node) {
            prev = prev->next;
        }
        if (prev == 0) {
            return;
        }
        prev->next = node->next;
    }
    memory_free((s32)node);
}

void flare_sample_depth(void) {
    f32 screenX;
    f32 screenY;
    FlareNode *node;

    node = gFlares;
    if (node != 0) {
        do {
            screenX = node->screenX;
            if ((screenX >= 0.0f) && (screenX < (f32)gScreenWidth)) {
                screenY = node->screenY;
                if ((screenY >= 0.0f) && (screenY < (f32)gScreenHeight)) {
                    node->encodedDepth = gDepthBuffer[
                        (s32)screenX + ((s32)screenY * gScreenWidth)];
                }
            }
            node = node->next;
        } while (node != 0);
    }
}
s32 flare_draw_sprites(s32, FlareNode *, s32, s32, s32, s32, u8 *);
s32 flare_project_point(f32, f32, f32, f32 *, f32 *);
s32 flare_project_and_decode_depth(FlareNode *, s32 *);

s32 flares_draw(s32 displayList, s32 level) {
    s32 visibility;
    s32 skip;
    s32 sampledDepth;
    u8 *overlayAlpha;
    f32 *position;
    EffectBytePair rows;
    EffectBytePair counts;
    EffectBytePair factors;
    FlareNode *node;

    rows = gFlareSizeRows;
    counts = gFlareSpriteCounts;
    factors = gFlareDistanceFactors;
    gFlareTextureLoaded = 0;
    for (node = gFlares; node != 0; node = node->next) {
        if (node->intensity != 0) {
            skip = 0;
            if (node->flags & 1) {
                if (gLevelFlareEnabled == 0) {
                    skip = 1;
                } else {
                    position = gLevelFlarePositions[gSceneHeader->flarePosition];
                    if (flare_project_point(position[0], position[1], position[2], &node->screenX, &node->screenY) != 1) {
                        skip = 1;
                    }
                    if (node->encodedDepth != 0xFFFC) {
                        visibility = -1;
                    } else {
                        visibility = 0xFF;
                    }
                }
            } else {
                if (flare_project_and_decode_depth(node, &sampledDepth) != 1) {
                    skip = 1;
                }
                if ((node->depth - sampledDepth) < 0x1E) {
                    visibility = 0x100;
                } else {
                    visibility = -1;
                }
            }
            if (node->flags & 2) {
                overlayAlpha = &gWhiteOverlayAlpha;
            } else {
                overlayAlpha = 0;
            }
            if (skip == 0) {
                displayList = flare_draw_sprites(displayList, node, rows.bytes[node->kind], counts.bytes[node->kind],
                                     factors.bytes[node->kind], visibility, overlayAlpha);
            } else if (overlayAlpha != 0) {
                *overlayAlpha = 0;
            }
        }
    }
    return displayList;
}

typedef struct FlareSprite {
    u8 unk_0[6];
    s16 width;
    s16 height;
    u8 alpha;
    u8 red;
    u8 green;
    u8 blue;
    u8 unk_E[2];
    void *texture;
} FlareSprite;

union FlareDisplayCommand *flare_append_draw_setup(union FlareDisplayCommand *);
s32 texture_load_resolved(s32, void *, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sprite_draw(s32, void *, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 flare_draw_sprites(s32 displayList, FlareNode *node, s32 row, s32 count, s32 distanceFactor, s32 visibility,
                       u8 *overlayAlpha) {
    // RULE-EXCEPTION: once-used copy, the reference has sprite at 0x7C($sp) (0x1517E96C); without the copy it moves to 0x80($sp)
    FlareNode *glow = node;
    s32 i;
    f32 dx;
    f32 dy;
    s32 distanceSquared;
    s32 target;
    s32 step;
    s32 value;
    f32 fx;
    f32 fy;
    FlareSprite sprite;
    dx = glow->screenX - (f32)gScreenWidth * 0.5f;
    dy = glow->screenY - (f32)gScreenHeight * 0.5f;
    if (overlayAlpha != NULL) {
        if (visibility == -1) {
            target = 0;
        } else {
            distanceSquared = (((s32)dx * (s32)dx) + ((s32)dy * (s32)dy)) * distanceFactor / 10;
            if (distanceSquared < 120) {
                target = (120 - distanceSquared) * 176 / 120;
            } else {
                target = 0;
            }
        }
        value = (u8)*overlayAlpha;
        step = gFrameTicks * 5;
        if (((target - value) < 0 ? -(target - value) : (target - value)) < step) {
            value = target;
        } else if (value < target) {
            value += step;
        } else {
            value -= step;
        }
        *overlayAlpha = value;
    }
    distanceSquared = (((s32)dx * (s32)dx) + ((s32)dy * (s32)dy)) * distanceFactor / 10;
    if (glow->screenX < 2.0f || (f32)(gScreenWidth - 2) <= glow->screenX || glow->screenY < 0.0f || (f32)gScreenHeight <= glow->screenY) {
        value = 0;
    } else if (visibility == -1) {
        value = 0;
    } else {
        value = (0x1ADB00 / (distanceSquared + 10000)) * visibility / 256;
    }
    step = gFrameTicks * 10;
    if (((value - glow->level) < 0 ? -(value - glow->level) : (value - glow->level)) < step) {
        glow->level = value;
    } else if (value < glow->level) {
        glow->level = glow->level - step;
    } else {
        glow->level = glow->level + step;
    }
    if (distanceSquared < 200000 && glow->level > 0 && fabsf(glow->screenX) < 2000.0f &&
         fabsf(glow->screenY) < 2000.0f) {
        gSpritePrimRed = 0xFF;
        gSpritePrimGreen = 0xFF;
        gSpritePrimBlue = 0xFF;
        sprite.texture = &gLensFlareTexture;
        sprite.red = 0;
        sprite.green = 0;
        sprite.blue = 0;
        if (gFlareTextureLoaded == 0) {
            displayList = texture_load_resolved(
                (s32)flare_append_draw_setup((union FlareDisplayCommand *)displayList),
                &gLensFlareTexture, 0, 0, 0, 0, 2, 0x100, 0x100, 3);
            gFlareTextureLoaded = 1;
        }
        value = glow->intensity;
        value = (glow->level * value) >> 8;
        for (i = 0; i < count; i++) {
            fx = glow->screenX - (dx * (i * 2 + 2)) / 5.0f;
            target = gFlareSpriteSizes[row][i];
            fy = glow->screenY - (dy * (i * 2 + 2)) / 5.0f;
            fy += (f32)target * 0.015625f;
            sprite.alpha = value;
            sprite.width = ((f32)(target << 12) * gScreenScaleX) / 255.0f;
            sprite.height = ((f32)(target << 12) * gScreenScaleY) / 255.0f;
            gSpriteSkipPrimColor = 0;
            displayList = sprite_draw(displayList, &sprite, fx, fy);
            {
                u32 *cmd = (u32 *)displayList;
                cmd[0] = 0xE7000000;
                displayList += 8;
                cmd[1] = 0;
            }
        }
    }
    return displayList;
}
typedef union FlareDisplayCommand {
    struct {
        u32 word0;
        u32 word1;
    } words;
    u64 alignment;
} FlareDisplayCommand;

#define FLARE_COMMAND(pkt, first, second)                  \
{                                                              \
    FlareDisplayCommand *command = (pkt);                  \
    command->words.word0 = (u32)(first);                        \
    command->words.word1 = (u32)(second);                       \
}

FlareDisplayCommand *flare_append_draw_setup(FlareDisplayCommand *displayList) {
    FLARE_COMMAND(displayList++, 0xE7000000, 0);
    FLARE_COMMAND(displayList++, 0xFCFFB3FF, 0xFF65FEFF);
    FLARE_COMMAND(displayList++, 0xEF002C0F, 0x00504344);
    return displayList;
}

#undef FLARE_COMMAND

void sky_build_view_matrix(s32, void *, f32, f32, f32);
void matrix_transform_point_w(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);

s32 flare_project_point(f32 arg0, f32 arg1, f32 arg2, f32 *arg3, f32 *arg4) {
    f32 scale;
    f32 pitch;
    f32 yaw;
    f32 roll;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u8 transform[0x40];
    f32 cameraX;
    f32 cameraY;

    pitch = -gCameras[gViewCurrent].pitch;
    yaw = -gCameras[gViewCurrent].viewYaw;
    roll = gCameras[gViewCurrent].roll;
    sky_build_view_matrix(gViewCurrent, transform, pitch, yaw, roll);
    cameraX = gViews[gViewCurrent].halfWidth;
    cameraY = gViews[gViewCurrent].halfHeight;
    matrix_transform_point_w(transform, arg0, arg1, arg2, &x, &y, &z, &w);
    if (w > 10.0f) {
        scale = 1.0f / w;
        x = x * cameraX * scale;
        y = y * cameraY * scale;
        *arg3 = cameraX + x;
        *arg4 = cameraY - y;
        return 1;
    }
    *arg3 = 0.0f;
    *arg4 = 0.0f;
    return 0;
}
s32 sprite_project_point(f32, f32, f32, f32 *, f32 *, f32 *, f32 *, f32);
f32 sqrtf(f32);
__pragma(1, sqrtf);

s32 flare_project_and_decode_depth(FlareNode *node, s32 *sampledDepth) {
    f32 dx;
    f32 dy;
    f32 dz;
    u16 encoded;
    DepthEncoding *encoding;
    f32 ratio;
    f32 projected;
    f32 distance;
    if (sprite_project_point(node->position[0], node->position[1], node->position[2],
                      &node->screenX, &node->screenY, &projected, &distance, 4000.0f) == 1) {
        if (node->flags & 4) {
            dx = node->position[0] - gCameras->position.x;
            dy = node->position[1] - gCameras->position.y;
            dz = node->position[2] - gCameras->position.z;
            dx = ((dx * node->direction[0] + dy * node->direction[1] + dz * node->direction[2]) /
                 sqrtf(dx * dx + dy * dy + dz * dz));
            if (dx < node->threshold) {
                return 1;
            }
        }
        encoded = node->encodedDepth;
        encoding = &gDepthEncodings[(s32)encoded >> 13];
        *sampledDepth = (u32)(encoding->base + ((((s32)encoded >> 2) & 0x7FF) << encoding->shift)) >> 3;
        ratio = projected / distance;
        node->depth = (u32)((ratio * gViews->viewports[gFrameBufferIndex].vp.vscale[2] +
                            gViews->viewports[gFrameBufferIndex].vp.vtrans[2]) * 32.0f);
        return 1;
    }
    return 0;
}

/*
 * This unit's complete .data section, 0x8008CFF0-0x8008D00E plus end-of-object padding to 0x8008D010.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * flare_init reads gLevelFlarePositions.
 */
f32 gLevelFlarePosition1[] = { -73.0f, 80.0f, -95.0f };
f32 *gLevelFlarePositions[] = { NULL, gLevelFlarePosition1 };
EffectBytePair gFlareSizeRows = { 0x0001 };
EffectBytePair gFlareSpriteCounts = { 0x0703 };
EffectBytePair gFlareDistanceFactors = { 0x011E };
