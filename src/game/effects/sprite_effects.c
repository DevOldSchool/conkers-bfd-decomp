#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_render_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/sprite_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_text_view_descriptor_groups.md
 *
 * All source-unit functions are implemented.
 */

typedef struct {
    s32 field_0;
    s32 field_4;
    s32 field_8;
} SpriteEffectTypeList;

/* The three effect kinds (0x2B, 0x47, 0x52) that sprite_effect_send_event notifies through effect_send_event.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const SpriteEffectTypeList gSpriteEffectTypes = { 43, 71, 82 };

typedef struct SpriteEffectDrawState {
    u8 unk_0[0x10];
    s32 geometrySet;
    s32 geometryClear;
    u16 modes;
    u8 unk_1A[2];
    s32 frame;
    u8 unk_20[4];
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 red2;
    u8 green2;
    u8 blue2;
    u8 alpha;
    u8 intensity;
    u8 texture;
    u8 unk_2E[0xA];
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    u8 unk_58[0x10];
    s32 flags;
    s16 *visibility;
    u8 primMode;
    u8 envMode;
    u8 unk_72[2];
    s8 drawCallback;
    u8 unk_75;
    u8 viewMask;
    u8 unk_77;
    s16 minSize;
    u8 unk_7A[2];
    f32 maxSize;
} SpriteEffectDrawState;

void sprite_effect_get_prim_color(s16 *, s16 *, s16 *, s16 *, SpriteEffectDrawState *);
void sprite_effect_get_env_color(s16 *, s16 *, s16 *, s16 *, SpriteEffectDrawState *);

typedef struct SpriteGroundCopy {
    s32 words[9];
} SpriteGroundCopy;

void *memcpy(void *, const void *, u32);

void *sprite_effect_create_with_ground(SpriteEffectParams *params, u8 selector, SpriteGroundCopy *ground,
                   s32 payloadSize, u8 eventKey, s32 group) {
    void *effect;
    s32 type;

    switch (selector) {
    case 0:
        type = 0x2B;
        break;
    case 1:
        type = 0x52;
        break;
    case 2:
        type = 0x47;
        break;
    default:
        type = 0x2B;
        break;
    }
    effect = effect_create(type, group, payloadSize + 0xA8, 1, eventKey, 1);
    if (effect == 0) {
        return 0;
    }
    memcpy(&((SpriteEffect *)effect)->geometrySet, params, 0x70);
    if (ground != 0) {
        *(SpriteGroundCopy *)(&((SpriteEffect *)effect)->ground) = *ground;
    } else {
        ((SpriteEffect *)effect)->ground.flags = 0;
    }
    return effect;
}

void *sprite_effect_create(SpriteEffectParams *params, u8 selector, s32 payloadSize, u8 eventKey, s32 group) {
    return sprite_effect_create_with_ground(params, selector, 0, payloadSize, eventKey, group);
}

void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);

void *sprite_effect_create_default(SpriteEffectParams *params, u8 selector, s32 payloadSize) {
    return sprite_effect_create(params, selector, payloadSize, 0xFF, 0);
}
typedef struct SpriteUpdateState {
    u8 unk_0[0x1A];
    s16 timer;
    s32 frame;
    s32 frameSpeed;
    u8 unk_24[0x7];
    u8 alpha;
    u8 unk_2C;
    u8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 resizeTime;
    f32 resizeRate;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    u8 unk_4C[0xC];
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 gravity;
    s32 flags;
    u8 unk_6C[6];
    s8 updateCallback;
    s8 expiredCallback;
} SpriteUpdateState;


void sprite_effect_update(SpriteUpdateState *state) {
    s32 unused;
    Vec3f previousPosition;
    u8 dead;
    s32 i;
    s32 lastFrame;
    s32 frameSpeed;
    s32 frames;

    dead = 0;
    if (state->flags & 1) {
        state->timer -= gFrameTicks;
        if (state->timer < 0) {
            dead = 1;
        }
    }
    if (state->flags & 2) {
        state->velocityY += state->gravity * gFrameTimeStep;
    }
    previousPosition = state->position;
    if (state->flags & 4) {
        state->position.x += state->velocityX * gFrameTimeStep;
        state->position.y += state->velocityY * gFrameTimeStep;
        state->position.z += state->velocityZ * gFrameTimeStep;
    }
    if (state->flags & 0x200) {
        if (state->timer < state->fadeTime) {
            i = state->timer * state->fadeRate;
            i = (s16)i;
            if (i < state->alpha) {
                state->alpha = i;
            }
        }
    }
    if ((state->flags & 0x400) && (state->timer < state->resizeTime)) {
        if (state->flags & 0x800) {
            i = gFrameTicks;
            if (state->flags & 0x80000) {
                for (; i != 0; i--) {
                    state->halfWidth *= state->resizeRate;
                }
            } else if (state->flags & 0x100000) {
                for (; i != 0; i--) {
                    state->halfHeight *= state->resizeRate;
                }
            } else {
                for (; i != 0; i--) {
                    state->halfWidth *= state->resizeRate;
                    state->halfHeight *= state->resizeRate;
                }
            }
        } else {
            if (!(state->flags & 0x80000)) {
                state->halfHeight += state->resizeRate * gFrameTicks;
            }
            if (!(state->flags & 0x100000)) {
                state->halfWidth += state->resizeRate * gFrameTicks;
            }
        }
    }
    if (!dead) {
        frameSpeed = state->frameSpeed;
        if (frameSpeed != 0) {
            frames = gTextureSources[state->texture].frames;
            lastFrame = (frames << 16) - 1;
            state->frame += frameSpeed * gFrameTicks;
            if (lastFrame < state->frame) {
                if (state->flags & 0x10) {
                    dead = 1;
                } else if (state->flags & 8) {
                    state->frame = lastFrame - state->frame % lastFrame;
                    state->frameSpeed = -frameSpeed;
                } else {
                    do {
                        state->frame -= lastFrame;
                    } while (lastFrame < state->frame);
                }
            } else if (state->frame < 0) {
                if (state->flags & 0x20) {
                    dead = 1;
                } else if (state->flags & 8) {
                    state->frame = -state->frame % lastFrame;
                    state->frameSpeed = -frameSpeed;
                } else {
                    do {
                        state->frame += lastFrame;
                    } while (state->frame < 0);
                }
            }
        }
    }
    if (state->updateCallback != -1 && !dead) {
        if (gSpriteEffectUpdateCallbacks[state->updateCallback](state, &previousPosition) == 0) {
            dead = 1;
        }
    }
    if (dead) {
        if (state->expiredCallback != -1) {
            gSpriteEffectExpiredCallbacks[state->expiredCallback](state);
        }
        effect_destroy(state);
    }
}
s32 view_project_point(f32 *, f32 *, f32 *, f32 *, f32 *, u8);
void sprite_effect_get_colors(s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, SpriteEffectDrawState *);
void light_tint_color_at(s32, s32, s32, s32, s32, u8 *, u32, s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *sprite_effect_draw(Gfx *gdl, SpriteEffectDrawState *sprite, s16 viewIndex) {
    if ((sprite->flags & 0x40000) && !(sprite->viewMask & (1 << viewIndex))) {
        return gdl;
    } else {
        GameRenderView *view;
        Vec3f position;
        u8 flag;
        u8 preset;
        u8 combine;
        s16 red;
        s16 green;
        s16 blue;
        s16 alpha;
        s16 envRed;
        s16 envGreen;
        s16 envBlue;
        s16 envAlpha;
        f32 screen[2];
        f32 depth;
        f32 w;
        f32 scale;

        flag = 1;
        preset = sprite->modes & 0xFF;
        combine = (sprite->modes & 0xFF00) >> 8;
        if (sprite->flags & 0x8000) {
            if (sprite->drawCallback != -1 &&
                 gSpriteEffectDrawCallbacks[sprite->drawCallback]((SpriteUpdateState *)sprite, viewIndex) == 0) {
                return gdl;
            }
        }
        if (sprite->flags & 0x20000) {
            if (sprite->visibility != NULL && !(sprite->visibility[1] & (1 << viewIndex))) {
                return gdl;
            }
        }
        if (sprite->flags & 0x1000) {
            position.x = sprite->position.x + sprite->offset.x;
            position.y = sprite->position.y + sprite->offset.y;
            position.z = sprite->position.z + sprite->offset.z;
        } else {
            position = sprite->position;
        }
        if (view_project_point(&position.x, screen, &depth, &w, &scale, viewIndex) != 0) {
            f32 sizeX;
            f32 sizeY;
            f32 xl;
            f32 yl;
            f32 xh;
            f32 yh;

            view = &gViews[viewIndex];
            sizeX = sprite->halfWidth * scale * view->zoomedSpriteScaleX * 16.949001f;
            sizeY = sprite->halfHeight * scale * view->zoomedSpriteScaleY * 16.949001f;
            if (sprite->flags & 0x200000) {
                if (sprite->maxSize < sizeX) {
                    sizeX = sprite->maxSize;
                }
                if (sprite->maxSize < sizeY) {
                    sizeY = sprite->maxSize;
                }
            }
            if (sprite->flags & 0x400000) {
                if (sizeX < sprite->minSize) {
                    sizeX = sprite->minSize;
                }
                if (sizeY < sprite->minSize) {
                    sizeY = sprite->minSize;
                }
            }
            xl = screen[0] - sizeX;
            yl = screen[1] - sizeY;
            xh = screen[0] + sizeX;
            yh = screen[1] + sizeY;
            if (view->left <= xh && xl <= view->right && view->top <= yh && yl <= view->bottom) {
                TextureSource *info;
                f32 textureWidth;
                f32 textureHeight;
                f32 width;
                f32 height;
                s32 s;
                s32 t;
                s32 dsdx;
                s32 dtdy;

                xl *= 4.0f;
                yl *= 4.0f;
                xh *= 4.0f;
                yh *= 4.0f;
                if (flag) {
                    gDPPipeSync(gdl++);
                    flag = 0;
                }
                gDPSetPrimDepth(gdl++,
                                (s32)((depth * scale * gViews[viewIndex].viewports[gFrameBufferIndex].vp.vscale[2] +
                                             gViews[viewIndex].viewports[gFrameBufferIndex].vp.vtrans[2]) * 32.0f), 0);
                info = &gTextureSources[sprite->texture];
                textureWidth = info->width;
                textureHeight = info->height;
                width = xh - xl;
                height = yh - yl;
                if (xl < xh) {
                    dsdx = 4096.0f * textureWidth / width;
                } else {
                    dsdx = 0;
                }
                if (height > 0.0f) {
                    dtdy = 4096.0f * textureHeight / height;
                } else {
                    dtdy = 0;
                }
                s = 0;
                t = 0;
                if (sprite->flags & 0x40) {
                    s = (info->width - 1) << 5;
                    dsdx = -dsdx & 0xFFFF;
                }
                if (sprite->flags & 0x80) {
                    t = (info->height - 1) << 5;
                    dtdy = -dtdy & 0xFFFF;
                }
                if (sprite->flags & 0x10000) {
                    u8 color[4];

                    sprite_effect_get_prim_color(&red, &green, &blue, &alpha, sprite);
                    light_tint_color_at(viewIndex, position.x, position.y, position.z, 0xFF, color, 0, 0);
                    envRed = color[0];
                    envGreen = color[1];
                    envBlue = color[2];
                    envAlpha = sprite->alpha;
                } else {
                    sprite_effect_get_colors(&red, &green, &blue, &alpha,
                                  &envRed, &envGreen, &envBlue, &envAlpha, sprite);
                }
                gdl = render_set_combine_mode(gdl, combine, &flag);
                gdl = render_set_geometry_mode(gdl, sprite->geometrySet, sprite->geometryClear | 0x10000 | 0x100000);
                gdl = render_set_prim_color(gdl, 0, 0, red, green, blue, alpha, &flag);
                gdl = render_set_env_color(gdl, envRed, envGreen, envBlue, envAlpha, &flag);
                gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[sprite->texture], sprite->frame, 2,
                                           0, 0, sprite->texture, 0, 0, &flag,
                                           (sprite->flags & 0x800000) ? 0x3E : 3);
                gdl = render_set_other_mode(gdl,
                                            ((sprite->flags & 0x100) ? 0x100000 : 0) | gTextureLutMode |
                                            0x2000 | 0xC00 | 0x80 | 0x20,
                                            gRenderModes[preset][0] | gRenderModes[preset][1] | 4, &flag);
                gSPScisTextureRectangle(gdl++, (s32)xl, (s32)yl, (s32)xh, (s32)yh, 0, s, t, dsdx, dtdy);
            }
        }
    }
    return gdl;
}
void sprite_effect_get_prim_color(s16 *red, s16 *green, s16 *blue, s16 *alpha, SpriteEffectDrawState *sprite) {
    s16 black;
    s16 transparent;
    s16 blackWithAlpha;

    switch (sprite->primMode) {
    case 1:
        *blue = 0;
        black = *blue;
        *green = black;
        *red = black;
        *alpha = (s16) ((s32) (sprite->colorAlpha * sprite->alpha) >> 8);
        return;
    case 2:
        *red = (s16) sprite->red;
        *green = (s16) sprite->green;
        *blue = (s16) sprite->blue;
        *alpha = (s16) ((s32) (sprite->colorAlpha * sprite->alpha) >> 8);
        return;
    case 3:
        *red = (s16) sprite->red2;
        *green = (s16) sprite->green2;
        *blue = (s16) sprite->blue2;
        *alpha = (s16) ((s32) (sprite->colorAlpha * sprite->alpha) >> 8);
        return;
    case 4:
    case 6:
        *alpha = 0;
        transparent = *alpha;
        *blue = transparent;
        *green = transparent;
        *red = transparent;
        return;
    case 5:
        *blue = 0;
        blackWithAlpha = *blue;
        *green = blackWithAlpha;
        *red = blackWithAlpha;
        *alpha = (s16) sprite->alpha;
        return;
    case 7:
        *red = (s16) sprite->red;
        *green = (s16) sprite->green;
        *blue = (s16) sprite->blue;
        *alpha = (s16) sprite->alpha;
        return;
    case 8:
        *red = (s16) sprite->red;
        *green = (s16) sprite->green;
        *blue = (s16) sprite->blue;
        *alpha = 0;
        return;
    default:
        *red = (s16) ((s32) (sprite->red * sprite->intensity) >> 8);
        *green = (s16) ((s32) (sprite->green * sprite->intensity) >> 8);
        *blue = (s16) ((s32) (sprite->blue * sprite->intensity) >> 8);
        *alpha = 0;
        return;
    }
}
void sprite_effect_get_env_color(s16 *red, s16 *green, s16 *blue, s16 *alpha, SpriteEffectDrawState *sprite) {
    s16 black;
    s16 blackWithAlpha;
    u8 intensity;
    u8 gray;
    u8 defaultGray;

    switch (sprite->envMode) {
    case 1:
    case 5:
        *blue = 0;
        black = *blue;
        *green = black;
        *red = black;
        *alpha = 0;
        return;
    case 2:
        intensity = sprite->intensity;
        *blue = (s16) intensity;
        *green = (s16) intensity;
        *red = (s16) intensity;
        *alpha = 0;
        return;
    case 8:
        *blue = 0;
        blackWithAlpha = *blue;
        *green = blackWithAlpha;
        *red = blackWithAlpha;
        *alpha = (s16) sprite->alpha;
        return;
    case 3:
        *red = (s16) sprite->red;
        *green = (s16) sprite->green;
        *blue = (s16) sprite->blue;
        *alpha = 0;
        return;
    case 4:
    case 6:
        *red = (s16) sprite->red2;
        *green = (s16) sprite->green2;
        *blue = (s16) sprite->blue2;
        *alpha = (s16) sprite->alpha;
        return;
    case 7:
        gray = sprite->intensity;
        *blue = (s16) gray;
        *green = (s16) gray;
        *red = (s16) gray;
        *alpha = (s16) sprite->alpha;
        return;
    case 9:
        *red = (s16) sprite->red;
        *green = (s16) sprite->green;
        *blue = (s16) sprite->blue;
        *alpha = (s16) sprite->alpha;
        return;
    default:
        defaultGray = sprite->intensity;
        *blue = (s16) defaultGray;
        *green = (s16) defaultGray;
        *red = (s16) defaultGray;
        *alpha = (s16) ((s32) (sprite->colorAlpha * sprite->alpha) >> 8);
        return;
    }
}
void sprite_effect_get_colors(s16 *red, s16 *green, s16 *blue, s16 *alpha,
                              s16 *envRed, s16 *envGreen, s16 *envBlue, s16 *envAlpha,
                              SpriteEffectDrawState *sprite) {
    sprite_effect_get_env_color(envRed, envGreen, envBlue, envAlpha, sprite);
    sprite_effect_get_prim_color(red, green, blue, alpha, sprite);
}
void vector_damp_vertical(Vec3f *, f32);

s32 sprite_effect_damp_vertical(SpriteEffect *sprite, s32 previousPosition) {
    vector_damp_vertical(&sprite->velocity, *(f32 *)(sprite + 1));
    return 1;
}
void vector_damp_horizontal(Vec3f *, f32);

s32 sprite_effect_damp_horizontal(SpriteEffect *sprite, s32 previousPosition) {
    vector_damp_horizontal(&sprite->velocity, *(f32 *)(sprite + 1));
    return 1;
}
void vector_damp(Vec3f *, f32);

s32 sprite_effect_damp(SpriteEffect *sprite, s32 previousPosition) {
    vector_damp(&sprite->velocity, *(f32 *)(sprite + 1));
    return 1;
}
void sprite_effect_free_later(void *effect) {
    effect_free_later(effect);
}
void sprite_effect_free(void *effect) {
    effect_free(effect);
}

void sprite_effect_call_free_later(SpriteEffect *effect) {
    u8 callbackIndex;

    if (effect->flags & 0x4000) {
        callbackIndex = effect->callbackSet;
    } else {
        callbackIndex = 0;
    }
    gSpriteEffectFreeLaterCallbacks[callbackIndex]();
}

void sprite_effect_call_free(SpriteEffect *effect) {
    u8 callbackIndex;

    if (effect->flags & 0x4000) {
        callbackIndex = effect->callbackSet;
    } else {
        callbackIndex = 0;
    }
    gSpriteEffectFreeCallbacks[callbackIndex]();
}
s32 sprite_effect_skip_draw(s32 sprite, s32 viewIndex) {
    return 0;
}
/* Call context: effect_cos_byte: unique active project prototype */

void sprite_apply_horizontal_sway(void *sprite, void *amplitude, u8 *phase, u8 *phaseStep) {
    ((SpriteEffect *)sprite)->offset.x = ((f32 *)amplitude)[0] * effect_cos_byte(phase[0] - 0x40);
    ((SpriteEffect *)sprite)->offset.z = ((f32 *)amplitude)[1] * effect_cos_byte(phase[1] - 0x40);
    phase[0] += phaseStep[0] * gFrameTicks;
    phase[1] += phaseStep[1] * gFrameTicks;
}

void vector_damp_vertical(Vec3f *velocity, f32 damping) {
    s32 ticksLeft;

    ticksLeft = gFrameTicks;
    if (ticksLeft > 0) {
        do {
            ticksLeft -= 1;
            velocity->y = (velocity->y * damping);
        } while (ticksLeft > 0);
    }
}
void vector_damp_horizontal(Vec3f *velocity, f32 damping) {
    s32 ticksLeft;

    ticksLeft = gFrameTicks;
    if (ticksLeft > 0) {
        do {
            ticksLeft -= 1;
            velocity->x = (velocity->x * damping);
            velocity->z = (velocity->z * damping);
        } while (ticksLeft > 0);
    }
}
void vector_damp(Vec3f *velocity, f32 damping) {
    s32 ticksLeft;

    ticksLeft = gFrameTicks;
    if (ticksLeft > 0) {
        do {
            ticksLeft -= 1;
            velocity->x = (velocity->x * damping);
            velocity->y = (velocity->y * damping);
            velocity->z = (velocity->z * damping);
        } while (ticksLeft > 0);
    }
}
s32 sprite_effect_check_ground(SpriteEffect *arg0, s32 arg1, void *arg2);

void sprite_effect_test_landing(SpriteEffect *sprite, s32 previousPosition) {
    sprite_effect_check_ground(sprite, previousPosition, (u8 *)(sprite + 1));
}
s32 vector_is_in_world(f32 *);
s32 collision_find_ground(f32 *, u16, f32, void *);

s32 sprite_effect_check_ground(SpriteEffect *sprite, s32 previousPosition, void *landing) {
    u8 result;
    s8 index;

    result = 1;
    if ((*(u8 *)landing & 1) &&
        ((index = ((SpriteLandingParams *)landing)->callback) != -1) &&
        (gSpriteEffectLandingCallbacks[index] != 0) &&
        (sprite->position.y < *(f32 *)(previousPosition + 4))) {
        f32 probe[3];
        probe[0] = sprite->position.x;
        probe[1] = *(f32 *)(previousPosition + 4);
        probe[2] = sprite->position.z;
        if (vector_is_in_world(probe) == 0) {
            return 0;
        }
        if (collision_find_ground(probe, 0,
                          sprite->position.y -
                              (sprite->halfHeight * 0.060000002f),
                          &sprite->ground) != 0) {
            f32 contact[3];
            contact[0] = probe[0];
            contact[1] = sprite->ground.height;
            contact[2] = probe[2];
            result = gSpriteEffectLandingCallbacks[((SpriteLandingParams *)landing)->callback](
                sprite, previousPosition, contact, landing);
        }
    }
    return result;
}
/* Call context: vector_damp: unique active project prototype */
/* Call context: sprite_effect_check_ground: unique active project prototype */

void sprite_effect_damp_and_test_landing(SpriteEffect *sprite, s32 previousPosition) {
    vector_damp(&sprite->velocity, ((SpriteFallPayload *)(sprite + 1))->damping);
    sprite_effect_check_ground(sprite, previousPosition, &((SpriteFallPayload *)(sprite + 1))->landing);
}
/* Call context: vector_damp_horizontal: unique active project prototype */
/* Call context: sprite_effect_check_ground: unique active project prototype */

void sprite_effect_damp_horizontal_and_test_landing(SpriteEffect *sprite, s32 previousPosition) {
    vector_damp_horizontal(&sprite->velocity, ((SpriteFallPayload *)(sprite + 1))->damping);
    sprite_effect_check_ground(sprite, previousPosition, &((SpriteFallPayload *)(sprite + 1))->landing);
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 sprite_effect_bounce(SpriteEffect *sprite, s32 previousPosition, Vec3f *contact, void *landing) {
    f32 verticalSpeed;

    sprite->position.y = (contact->y + (sprite->halfHeight * 0.060000002f));
    sprite->velocity.x *= ((SpriteLandingParams *)landing)->speed;
    sprite->velocity.y *= -((SpriteLandingParams *)landing)->speed;
    verticalSpeed = fabsf(sprite->velocity.y);
    sprite->velocity.z *= ((SpriteLandingParams *)landing)->speed;
    if (verticalSpeed < 1.9970001f) {
        sprite->velocity.x = 0.0f;
        sprite->velocity.y = 0.0f;
        sprite->velocity.z = 0.0f;
        sprite->gravity = 0.0f;
        ((SpriteLandingParams *)landing)->flags = (u8) (((SpriteLandingParams *)landing)->flags & 0xFFFE);
        sprite->flags = (sprite->flags & ~6);
    }
    return 1;
}
typedef void (*SpriteEffectEventCallback)(void *, s32, u8);

void sprite_effect_call_event(SpriteEffect *effect, s32 payload, u8 eventId) {
    SpriteEffectEventCallback callback;

    if (effect->flags & 0x4000) {
        callback = gSpriteEffectEventCallbacks[effect->callbackSet];
        if (callback != 0) {
            callback(effect, payload, eventId);
        }
    }
}
/* Call context: effect_cos_byte: unique active project prototype */

void sprite_advance_size_pulse(u8 *phase, s8 *phaseStep, f32 base, f32 *amplitude, f32 *halfWidth, f32 *halfHeight) {
    phase[0] += phaseStep[0] * gFrameTicks;
    phase[1] += phaseStep[1] * gFrameTicks;
    *halfWidth = base + amplitude[0] * effect_cos_byte(phase[0] - 0x40);
    *halfHeight = base + amplitude[1] * effect_cos_byte(phase[1] - 0x40);
}
void effect_send_event(SpriteEffectTypeList *, s32, void *, u8);

void sprite_effect_send_event(void *payload, u8 eventId) {
    SpriteEffectTypeList types;

    types = gSpriteEffectTypes;
    effect_send_event(&types, 3, payload, eventId);
}
/* The payload of sprites whose half sizes sprite_advance_size_pulse makes swing. */
typedef struct SpriteSizePulse {
    u8 phase[2];
    s8 phaseStep[2];
    f32 base;
    f32 amplitude[2];
} SpriteSizePulse;

void sprite_advance_size_pulse(u8 *, s8 *, f32, f32 *, f32 *, f32 *);

s32 sprite_effect_pulse_size(SpriteEffect *sprite, s32 previousPosition) {
    SpriteSizePulse *pulse = (SpriteSizePulse *)(sprite + 1);

    sprite_advance_size_pulse(pulse->phase, pulse->phaseStep, pulse->base, pulse->amplitude, &sprite->halfWidth,
                              &sprite->halfHeight);
    return 1;
}

typedef struct CutsceneSpriteFade {
    f32 elapsed;
    f32 duration;
    f32 scale;
    f32 brightness;
    f32 decay;
} CutsceneSpriteFade;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 sprite_effect_update_cutscene_flash(SpriteEffect *sprite, s32 previousPosition) {
    CutsceneSpriteFade *fade = (CutsceneSpriteFade *)(sprite + 1);
    f32 halfSize;
    f32 elapsed;

    elapsed = fade->elapsed;
    halfSize = fade->scale * sqrtf(elapsed);
    sprite->halfHeight = halfSize;
    sprite->halfWidth = halfSize;
    sprite->alpha = (u32)(fade->brightness - (fade->decay * elapsed * elapsed));
    fade->elapsed = elapsed + gFrameTimeStep;
    if (fade->duration < fade->elapsed) {
        return 0;
    }
    return 1;
}
f32 random_fraction(void);

void *sprite_effect_create_cutscene_flash(void *position, f32 scale, u8 eventKey, s32 group) {
    SpriteEffectParams spawn;
    CutsceneSpriteFade fade;
    SpriteEffect *result;
    s32 flipY;
    s32 flipX;

    fade.elapsed = 0.0f;
    fade.scale = 594.49f * scale;
    fade.duration = 2.0f * random_fraction() + 5.0f;
    fade.brightness = random_fraction() * 15.0f + 240.0f;
    fade.decay = fade.brightness / (fade.duration * fade.duration);
    spawn.alpha = (u8)(u32)fade.brightness;
    spawn.texture = 0x69;
    spawn.modes = 0x4417;
    spawn.geometrySet = 0x200004;
    spawn.geometryClear = 1;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.red2 = 0xFF;
    spawn.green2 = 0xFF;
    spawn.blue2 = 0xFF;
    spawn.colorAlpha = 0xFF;
    spawn.red = 0xFF;
    spawn.green = 0xFF;
    spawn.blue = 0xFF;
    spawn.intensity = 0xFF;
    spawn.position = *(Vec3f *)position;
    spawn.offset = gVectorZero;
    spawn.fadeTime = 1;
    spawn.fadeRate = 0xFF;
    spawn.resizeTime = 1;
    spawn.resizeRate = 1.0f;
    flipX = (random_u32() & 1) ? 0x40 : 0;
    if (random_u32() & 1) {
        flipY = 0x80;
    } else {
        flipY = 0;
    }
    spawn.flags = flipY | 0x4C000 | flipX;
    spawn.primMode = 6;
    spawn.envMode = 6;
    spawn.updateCallback = 0x27;
    spawn.expiredCallback = -1;
    spawn.drawCallback = -1;
    spawn.callbackSet = 0;
    spawn.visibility = 0;
    spawn.viewMask = 0xFF;
    spawn.velocity = gVectorZero;
    spawn.timer = 300;
    spawn.halfWidth = 0.0f;
    spawn.halfHeight = 0.0f;
    spawn.gravity = 0.0f;
    result = sprite_effect_create_with_ground(&spawn, 1, 0, sizeof(fade), eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &fade, sizeof(fade));
    }
    return result;
}

typedef s32 (*SpriteEffectUpdateCallback)(SpriteUpdateState *, Vec3f *);
typedef void (*SpriteEffectExpiredCallback)(SpriteUpdateState *);
typedef s32 (*SpriteEffectDrawTest)(SpriteUpdateState *, s16);
typedef void (*SpriteEffectFreeCallback)(void);
typedef s32 (*SpriteLandingCallback)();

s32 sprite_spark_begin_fade(u8 *, s32);
s32 sprite_spark_continue_fade(u8 *, s32);
s32 heavy_footstep_dust_update(f32 *, s32);
u8 bubble_update_and_surface(u8 *, s32);
u8 bubble_update(u8 *, s32);
s32 liquid_mist_update(void *, s32);
s32 dinosaur_ground_dust_update(SpriteEffect *, s32);
s32 buga_ground_dust_update(SpriteEffect *, s32);
s32 ground_impact_dust_update(SpriteEffect *, s32);
s32 stomp_dust_update(SpriteEffect *, s32);
s32 actor_beam_start_sprite_pulse(SpriteEffect *, s32);
s32 bubble_column_particle_update(SpriteEffect *, s32);
s32 sprite_effect_pulse_size_base_first(s32, s32);
s32 actor_stream_drop_check_ground(s32, s32);
s32 actor_stream_drop_update(s32, s32);
void particle_stream_update_sprite(SpriteEffect *, s32);
s32 sprite_effect_update_keep_alive(s32, s32);
void blood_spray_smoke_follow_actor(SpriteEffect *, s32);
s32 bubble_update_wobble(u8 *, s32);
u8 bubble_update_wobble_and_surface(u8 *, s32);
s32 sprite_effect_sway_and_damp(s32, s32);
void sprite_effect_bob_and_wobble(void *, void *);
s32 red_arc_sprite_update(SpriteEffect *, s32);
s32 smoke_column_sprite_sway(s32, s32);
s32 volcano_race_smoke_update(SpriteEffect *, s32);
s32 volcano_race_flash_update(u8 *, s32);
s32 gun_smoke_sprite_update(SpriteEffect *, Vec3f *);
s32 liquid_drop_update(s32, s32);
s32 liquid_drop_land(SpriteEffect *, Vec3f *);
s32 aimed_stream_mist_update(s32, s32);
s32 actor_glow_update(SpriteEffect *, s32);
void ground_sprite_emitter_recycle_slot(SpriteEffect *);
s32 actor_beam_start_sprite_visible(void *, s16);
s32 actor_beam_end_sprite_visible(void *, s32);
s32 sprite_effect_allow_draw(s32, s32);
void actor_beam_start_sprite_free_later(u8 *);
void actor_beam_end_sprite_free_later(u8 *);
void joint_spray_sprite_free_later(void *);
void actor_beam_start_sprite_free(u8 *);
void actor_beam_end_sprite_free(u8 *);
void joint_spray_sprite_free(void *);
void blood_spray_smoke_event(void *, void *, u8);
void volcano_race_smoke_event(void *, void *, u8);
void volcano_race_flash_event(void *, void *, u8);
void actor_glow_event(void *, void *, u8);

/*
 * This unit's complete .data section, 0x80089700-0x800898A4 plus end-of-object
 * padding to 0x800898B0: two display lists that native code does not reference
 * (the records at 0x8008BD60, 0x8008C310 and 0x8008C54C, which carry this
 * unit's callbacks, point at them) and the particle callback tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gSpriteEffectSetupDL[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetBlendColor(0, 0, 0, 32),
    gsSPEndDisplayList(),
};

Gfx gSpriteEffectEndDL[] = {
    gsDPPipeSync(),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPClearGeometryMode(G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH),
    gsSPEndDisplayList(),
};

SpriteEffectUpdateCallback gSpriteEffectUpdateCallbacks[] = {
    (SpriteEffectUpdateCallback)sprite_spark_begin_fade,
    (SpriteEffectUpdateCallback)sprite_spark_continue_fade,
    (SpriteEffectUpdateCallback)heavy_footstep_dust_update,
    (SpriteEffectUpdateCallback)bubble_update_and_surface,
    (SpriteEffectUpdateCallback)bubble_update,
    (SpriteEffectUpdateCallback)liquid_mist_update,
    (SpriteEffectUpdateCallback)dinosaur_ground_dust_update,
    (SpriteEffectUpdateCallback)buga_ground_dust_update,
    (SpriteEffectUpdateCallback)ground_impact_dust_update,
    (SpriteEffectUpdateCallback)stomp_dust_update,
    (SpriteEffectUpdateCallback)sprite_effect_damp_horizontal,
    (SpriteEffectUpdateCallback)actor_beam_start_sprite_pulse,
    (SpriteEffectUpdateCallback)bubble_column_particle_update,
    (SpriteEffectUpdateCallback)sprite_effect_pulse_size_base_first,
    (SpriteEffectUpdateCallback)actor_stream_drop_check_ground,
    (SpriteEffectUpdateCallback)actor_stream_drop_update,
    (SpriteEffectUpdateCallback)sprite_effect_damp,
    (SpriteEffectUpdateCallback)particle_stream_update_sprite,
    (SpriteEffectUpdateCallback)sprite_effect_update_keep_alive,
    (SpriteEffectUpdateCallback)blood_spray_smoke_follow_actor,
    (SpriteEffectUpdateCallback)bubble_update_wobble,
    (SpriteEffectUpdateCallback)bubble_update_wobble_and_surface,
    (SpriteEffectUpdateCallback)sprite_effect_sway_and_damp,
    (SpriteEffectUpdateCallback)sprite_effect_bob_and_wobble,
    (SpriteEffectUpdateCallback)red_arc_sprite_update,
    (SpriteEffectUpdateCallback)smoke_column_sprite_sway,
    (SpriteEffectUpdateCallback)sprite_effect_damp_vertical,
    (SpriteEffectUpdateCallback)sprite_effect_test_landing,
    (SpriteEffectUpdateCallback)sprite_effect_damp_and_test_landing,
    (SpriteEffectUpdateCallback)sprite_effect_damp_horizontal_and_test_landing,
    (SpriteEffectUpdateCallback)volcano_race_smoke_update,
    (SpriteEffectUpdateCallback)volcano_race_flash_update,
    (SpriteEffectUpdateCallback)gun_smoke_sprite_update,
    (SpriteEffectUpdateCallback)liquid_drop_update,
    (SpriteEffectUpdateCallback)liquid_drop_update_wobble,
    (SpriteEffectUpdateCallback)liquid_drop_land,
    (SpriteEffectUpdateCallback)aimed_stream_mist_update,
    (SpriteEffectUpdateCallback)actor_glow_update,
    (SpriteEffectUpdateCallback)sprite_effect_pulse_size,
    (SpriteEffectUpdateCallback)sprite_effect_update_cutscene_flash,
};
SpriteEffectExpiredCallback gSpriteEffectExpiredCallbacks[] = {
    (SpriteEffectExpiredCallback)ground_sprite_emitter_recycle_slot,
};
SpriteEffectDrawTest gSpriteEffectDrawCallbacks[] = {
    (SpriteEffectDrawTest)actor_beam_start_sprite_visible,
    (SpriteEffectDrawTest)actor_beam_end_sprite_visible,
    (SpriteEffectDrawTest)sprite_effect_allow_draw,
    (SpriteEffectDrawTest)sprite_effect_skip_draw,
};
void (*gSpriteEffectFreeLaterCallbacks[])(void) = {
    (SpriteEffectFreeCallback)sprite_effect_free_later,
    (SpriteEffectFreeCallback)actor_beam_start_sprite_free_later,
    (SpriteEffectFreeCallback)sprite_effect_free_later,
    (SpriteEffectFreeCallback)sprite_effect_free_later,
    (SpriteEffectFreeCallback)sprite_effect_free_later,
    (SpriteEffectFreeCallback)actor_beam_end_sprite_free_later,
    (SpriteEffectFreeCallback)sprite_effect_free_later,
    (SpriteEffectFreeCallback)sprite_effect_free_later,
    (SpriteEffectFreeCallback)sprite_effect_free_later,
    (SpriteEffectFreeCallback)sprite_effect_free_later,
    (SpriteEffectFreeCallback)sprite_effect_free_later,
    (SpriteEffectFreeCallback)joint_spray_sprite_free_later,
};
void (*gSpriteEffectFreeCallbacks[])(void) = {
    (SpriteEffectFreeCallback)sprite_effect_free,
    (SpriteEffectFreeCallback)actor_beam_start_sprite_free,
    (SpriteEffectFreeCallback)sprite_effect_free,
    (SpriteEffectFreeCallback)sprite_effect_free,
    (SpriteEffectFreeCallback)sprite_effect_free,
    (SpriteEffectFreeCallback)actor_beam_end_sprite_free,
    (SpriteEffectFreeCallback)sprite_effect_free,
    (SpriteEffectFreeCallback)sprite_effect_free,
    (SpriteEffectFreeCallback)sprite_effect_free,
    (SpriteEffectFreeCallback)sprite_effect_free,
    (SpriteEffectFreeCallback)sprite_effect_free,
    (SpriteEffectFreeCallback)joint_spray_sprite_free,
};
s32 (*gSpriteEffectLandingCallbacks[])() = {
    (SpriteLandingCallback)sprite_effect_bounce,
};
void (*gSpriteEffectEventCallbacks[])(void *, s32, u8) = {
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    (SpriteEffectEventCallback)blood_spray_smoke_event,
    (SpriteEffectEventCallback)volcano_race_smoke_event,
    (SpriteEffectEventCallback)volcano_race_flash_event,
    (SpriteEffectEventCallback)actor_glow_event,
};
