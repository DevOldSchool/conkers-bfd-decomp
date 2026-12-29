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
 * Reviewed source unit: src/game/game_15D730.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_text_view_descriptor_groups.md
 *
 * All source-unit functions are implemented.
 */

typedef struct {
    s32 field_0;
    s32 field_4;
    s32 field_8;
} Game15D730Args;

/* The three effect kinds (0x2B, 0x47, 0x52) that sprite_effect_send_event notifies through effect_send_event.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Game15D730Args gSpriteEffectTypes = { 43, 71, 82 };

typedef struct Game15D730ColorState {
    u8 unk_0[0x10];
    s32 geometry0;
    s32 geometry1;
    u16 modes;
    u8 unk_1A[2];
    s32 texture1C;
    u8 unk_20[4];
    u8 field24;
    u8 field25;
    u8 field26;
    u8 field27;
    u8 field28;
    u8 field29;
    u8 field2A;
    u8 field2B;
    u8 field2C;
    u8 textureIndex;
    u8 unk_2E[0xA];
    f32 width;
    f32 height;
    Vec3f position;
    Vec3f offset;
    u8 unk_58[0x10];
    s32 flags;
    s16 *visibility;
    u8 mode70;
    u8 mode71;
    u8 unk_72[2];
    s8 callback74;
    u8 unk_75;
    u8 viewMask;
    u8 unk_77;
    s16 minSize;
    u8 unk_7A[2];
    f32 maxSize;
} Game15D730ColorState;

void func_1513137C(s16 *, s16 *, s16 *, s16 *, Game15D730ColorState *);
void func_15131514(s16 *, s16 *, s16 *, s16 *, Game15D730ColorState *);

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
void func_1513164C(s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, Game15D730ColorState *);
void light_tint_color_at(s32, s32, s32, s32, s32, u8 *, u32, s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *sprite_effect_draw(Gfx *gdl, Game15D730ColorState *arg1, s16 arg2) {
    if ((arg1->flags & 0x40000) && !(arg1->viewMask & (1 << arg2))) {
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
        preset = arg1->modes & 0xFF;
        combine = (arg1->modes & 0xFF00) >> 8;
        if (arg1->flags & 0x8000) {
            if (arg1->callback74 != -1 &&
                 gSpriteEffectDrawCallbacks[arg1->callback74]((SpriteUpdateState *)arg1, arg2) == 0) {
                return gdl;
            }
        }
        if (arg1->flags & 0x20000) {
            if (arg1->visibility != NULL && !(arg1->visibility[1] & (1 << arg2))) {
                return gdl;
            }
        }
        if (arg1->flags & 0x1000) {
            position.x = arg1->position.x + arg1->offset.x;
            position.y = arg1->position.y + arg1->offset.y;
            position.z = arg1->position.z + arg1->offset.z;
        } else {
            position = arg1->position;
        }
        if (view_project_point(&position.x, screen, &depth, &w, &scale, arg2) != 0) {
            f32 sizeX;
            f32 sizeY;
            f32 xl;
            f32 yl;
            f32 xh;
            f32 yh;

            view = &gViews[arg2];
            sizeX = arg1->width * scale * view->zoomedSpriteScaleX * 16.949001f;
            sizeY = arg1->height * scale * view->zoomedSpriteScaleY * 16.949001f;
            if (arg1->flags & 0x200000) {
                if (arg1->maxSize < sizeX) {
                    sizeX = arg1->maxSize;
                }
                if (arg1->maxSize < sizeY) {
                    sizeY = arg1->maxSize;
                }
            }
            if (arg1->flags & 0x400000) {
                if (sizeX < arg1->minSize) {
                    sizeX = arg1->minSize;
                }
                if (sizeY < arg1->minSize) {
                    sizeY = arg1->minSize;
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
                gDPSetPrimDepth(gdl++, (s32)((depth * scale * gViews[arg2].viewports[gFrameBufferIndex].vp.vscale[2] +
                                             gViews[arg2].viewports[gFrameBufferIndex].vp.vtrans[2]) * 32.0f), 0);
                info = &gTextureSources[arg1->textureIndex];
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
                if (arg1->flags & 0x40) {
                    s = (info->width - 1) << 5;
                    dsdx = -dsdx & 0xFFFF;
                }
                if (arg1->flags & 0x80) {
                    t = (info->height - 1) << 5;
                    dtdy = -dtdy & 0xFFFF;
                }
                if (arg1->flags & 0x10000) {
                    u8 color[4];

                    func_1513137C(&red, &green, &blue, &alpha, arg1);
                    light_tint_color_at(arg2, position.x, position.y, position.z, 0xFF, color, 0, 0);
                    envRed = color[0];
                    envGreen = color[1];
                    envBlue = color[2];
                    envAlpha = arg1->field2B;
                } else {
                    func_1513164C(&red, &green, &blue, &alpha,
                                  &envRed, &envGreen, &envBlue, &envAlpha, arg1);
                }
                gdl = render_set_combine_mode(gdl, combine, &flag);
                gdl = render_set_geometry_mode(gdl, arg1->geometry0, arg1->geometry1 | 0x10000 | 0x100000);
                gdl = render_set_prim_color(gdl, 0, 0, red, green, blue, alpha, &flag);
                gdl = render_set_env_color(gdl, envRed, envGreen, envBlue, envAlpha, &flag);
                gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[arg1->textureIndex], arg1->texture1C, 2, 0, 0,
                                           arg1->textureIndex, 0, 0, &flag, (arg1->flags & 0x800000) ? 0x3E : 3);
                gdl = render_set_other_mode(gdl, ((arg1->flags & 0x100) ? 0x100000 : 0) | gTextureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20,
                                    gRenderModes[preset][0] | gRenderModes[preset][1] | 4, &flag);
                gSPScisTextureRectangle(gdl++, (s32)xl, (s32)yl, (s32)xh, (s32)yh, 0, s, t, dsdx, dtdy);
            }
        }
    }
    return gdl;
}
void func_1513137C(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3, Game15D730ColorState *arg4) {
    s16 temp_v0;
    s16 temp_v0_2;
    s16 temp_v0_3;

    switch (arg4->mode70) {
    case 1:
        *arg2 = 0;
        temp_v0 = *arg2;
        *arg1 = temp_v0;
        *arg0 = temp_v0;
        *arg3 = (s16) ((s32) (arg4->field27 * arg4->field2B) >> 8);
        return;
    case 2:
        *arg0 = (s16) arg4->field24;
        *arg1 = (s16) arg4->field25;
        *arg2 = (s16) arg4->field26;
        *arg3 = (s16) ((s32) (arg4->field27 * arg4->field2B) >> 8);
        return;
    case 3:
        *arg0 = (s16) arg4->field28;
        *arg1 = (s16) arg4->field29;
        *arg2 = (s16) arg4->field2A;
        *arg3 = (s16) ((s32) (arg4->field27 * arg4->field2B) >> 8);
        return;
    case 4:
    case 6:
        *arg3 = 0;
        temp_v0_2 = *arg3;
        *arg2 = temp_v0_2;
        *arg1 = temp_v0_2;
        *arg0 = temp_v0_2;
        return;
    case 5:
        *arg2 = 0;
        temp_v0_3 = *arg2;
        *arg1 = temp_v0_3;
        *arg0 = temp_v0_3;
        *arg3 = (s16) arg4->field2B;
        return;
    case 7:
        *arg0 = (s16) arg4->field24;
        *arg1 = (s16) arg4->field25;
        *arg2 = (s16) arg4->field26;
        *arg3 = (s16) arg4->field2B;
        return;
    case 8:
        *arg0 = (s16) arg4->field24;
        *arg1 = (s16) arg4->field25;
        *arg2 = (s16) arg4->field26;
        *arg3 = 0;
        return;
    default:
        *arg0 = (s16) ((s32) (arg4->field24 * arg4->field2C) >> 8);
        *arg1 = (s16) ((s32) (arg4->field25 * arg4->field2C) >> 8);
        *arg2 = (s16) ((s32) (arg4->field26 * arg4->field2C) >> 8);
        *arg3 = 0;
        return;
    }
}
void func_15131514(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3, Game15D730ColorState *arg4) {
    s16 temp_v0;
    s16 temp_v0_3;
    u8 temp_v0_2;
    u8 temp_v0_4;
    u8 temp_v0_5;

    switch (arg4->mode71) {
    case 1:
    case 5:
        *arg2 = 0;
        temp_v0 = *arg2;
        *arg1 = temp_v0;
        *arg0 = temp_v0;
        *arg3 = 0;
        return;
    case 2:
        temp_v0_2 = arg4->field2C;
        *arg2 = (s16) temp_v0_2;
        *arg1 = (s16) temp_v0_2;
        *arg0 = (s16) temp_v0_2;
        *arg3 = 0;
        return;
    case 8:
        *arg2 = 0;
        temp_v0_3 = *arg2;
        *arg1 = temp_v0_3;
        *arg0 = temp_v0_3;
        *arg3 = (s16) arg4->field2B;
        return;
    case 3:
        *arg0 = (s16) arg4->field24;
        *arg1 = (s16) arg4->field25;
        *arg2 = (s16) arg4->field26;
        *arg3 = 0;
        return;
    case 4:
    case 6:
        *arg0 = (s16) arg4->field28;
        *arg1 = (s16) arg4->field29;
        *arg2 = (s16) arg4->field2A;
        *arg3 = (s16) arg4->field2B;
        return;
    case 7:
        temp_v0_4 = arg4->field2C;
        *arg2 = (s16) temp_v0_4;
        *arg1 = (s16) temp_v0_4;
        *arg0 = (s16) temp_v0_4;
        *arg3 = (s16) arg4->field2B;
        return;
    case 9:
        *arg0 = (s16) arg4->field24;
        *arg1 = (s16) arg4->field25;
        *arg2 = (s16) arg4->field26;
        *arg3 = (s16) arg4->field2B;
        return;
    default:
        temp_v0_5 = arg4->field2C;
        *arg2 = (s16) temp_v0_5;
        *arg1 = (s16) temp_v0_5;
        *arg0 = (s16) temp_v0_5;
        *arg3 = (s16) ((s32) (arg4->field27 * arg4->field2B) >> 8);
        return;
    }
}
void func_1513164C(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3,
                   s16 *arg4, s16 *arg5, s16 *arg6, s16 *arg7,
                   Game15D730ColorState *arg8) {
    func_15131514(arg4, arg5, arg6, arg7, arg8);
    func_1513137C(arg0, arg1, arg2, arg3, arg8);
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
void sprite_effect_free_later(void *arg0) {
    effect_free_later(arg0);
}
void sprite_effect_free(void *arg0) {
    effect_free(arg0);
}

void sprite_effect_call_free_later(SpriteEffect *arg0) {
    u8 var_v0;

    if (arg0->flags & 0x4000) {
        var_v0 = arg0->callbackSet;
    } else {
        var_v0 = 0;
    }
    gSpriteEffectFreeLaterCallbacks[var_v0]();
}

void sprite_effect_call_free(SpriteEffect *arg0) {
    u8 var_v0;

    if (arg0->flags & 0x4000) {
        var_v0 = arg0->callbackSet;
    } else {
        var_v0 = 0;
    }
    gSpriteEffectFreeCallbacks[var_v0]();
}
s32 func_15131814(s32 arg0, s32 arg1) {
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
typedef void (*Game15D730Callback)(void *, s32, u8);

void sprite_effect_call_event(SpriteEffect *arg0, s32 arg1, u8 arg2) {
    Game15D730Callback temp_v0;

    if (arg0->flags & 0x4000) {
        temp_v0 = gSpriteEffectEventCallbacks[arg0->callbackSet];
        if (temp_v0 != 0) {
            temp_v0(arg0, arg1, arg2);
        }
    }
}
/* Call context: effect_cos_byte: unique active project prototype */

void func_15131C84(u8 *phase, s8 *phaseStep, f32 base, f32 *amplitude, f32 *halfWidth, f32 *halfHeight) {
    phase[0] += phaseStep[0] * gFrameTicks;
    phase[1] += phaseStep[1] * gFrameTicks;
    *halfWidth = base + amplitude[0] * effect_cos_byte(phase[0] - 0x40);
    *halfHeight = base + amplitude[1] * effect_cos_byte(phase[1] - 0x40);
}
void effect_send_event(Game15D730Args *, s32, void *, u8);

void sprite_effect_send_event(void *arg0, u8 arg1) {
    Game15D730Args sp1C;

    sp1C = gSpriteEffectTypes;
    effect_send_event(&sp1C, 3, arg0, arg1);
}
/* The payload of sprites whose half sizes func_15131C84 makes swing. */
typedef struct Game15D730Pulse {
    u8 phase[2];
    s8 phaseStep[2];
    f32 base;
    f32 amplitude[2];
} Game15D730Pulse;

void func_15131C84(u8 *, s8 *, f32, f32 *, f32 *, f32 *);

s32 func_15131D9C(SpriteEffect *arg0, s32 arg1) {
    Game15D730Pulse *pulse = (Game15D730Pulse *)(arg0 + 1);

    func_15131C84(pulse->phase, pulse->phaseStep, pulse->base, pulse->amplitude, &arg0->halfWidth, &arg0->halfHeight);
    return 1;
}

typedef struct Game131EE4Fade {
    f32 elapsed;
    f32 duration;
    f32 scale;
    f32 brightness;
    f32 decay;
} Game131EE4Fade;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 func_15131DEC(SpriteEffect *arg0, s32 arg1) {
    Game131EE4Fade *fade = (Game131EE4Fade *)(arg0 + 1);
    f32 temp_fa0;
    f32 elapsed;

    elapsed = fade->elapsed;
    temp_fa0 = fade->scale * sqrtf(elapsed);
    arg0->halfHeight = temp_fa0;
    arg0->halfWidth = temp_fa0;
    arg0->alpha = (u32)(fade->brightness - (fade->decay * elapsed * elapsed));
    fade->elapsed = elapsed + gFrameTimeStep;
    if (fade->duration < fade->elapsed) {
        return 0;
    }
    return 1;
}
f32 random_fraction(void);

void *func_15131EE4(void *arg0, f32 arg1, u8 arg2, s32 group) {
    SpriteEffectParams spawn;
    Game131EE4Fade fade;
    SpriteEffect *result;
    s32 secondFlag;
    s32 firstFlag;

    fade.elapsed = 0.0f;
    fade.scale = 594.49f * arg1;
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
    spawn.position = *(Vec3f *)arg0;
    spawn.offset = gVectorZero;
    spawn.fadeTime = 1;
    spawn.fadeRate = 0xFF;
    spawn.unk_22 = 1;
    spawn.unk_24 = 1.0f;
    firstFlag = (random_u32() & 1) ? 0x40 : 0;
    if (random_u32() & 1) {
        secondFlag = 0x80;
    } else {
        secondFlag = 0;
    }
    spawn.flags = secondFlag | 0x4C000 | firstFlag;
    spawn.unk_60 = 6;
    spawn.unk_61 = 6;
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
    result = sprite_effect_create_with_ground(&spawn, 1, 0, sizeof(fade), arg2, group);
    if (result != 0) {
        memcpy(result + 1, &fade, sizeof(fade));
    }
    return result;
}

typedef s32 (*Game15D730Update)(SpriteUpdateState *, Vec3f *);
typedef void (*Game15D730Kill)(SpriteUpdateState *);
typedef s32 (*Game15D730Spawn)(SpriteUpdateState *, s16);
typedef void (*Game15D730Hook)(void);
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
s32 func_151025F4(SpriteEffect *, s32);
s32 bubble_column_particle_update(SpriteEffect *, s32);
s32 func_15192308(s32, s32);
s32 func_15192358(s32, s32);
s32 func_1519257C(s32, s32);
void particle_stream_update_sprite(SpriteEffect *, s32);
s32 func_151045F4(s32, s32);
void func_151BD79C(SpriteEffect *, s32);
s32 bubble_update_wobble(u8 *, s32);
u8 bubble_update_wobble_and_surface(u8 *, s32);
s32 sprite_effect_sway_and_damp(s32, s32);
void sprite_effect_bob_and_wobble(void *, void *);
s32 func_15108658(SpriteEffect *, s32);
s32 func_150E8824(s32, s32);
s32 func_150D6CC4(SpriteEffect *, s32);
s32 func_150D6F0C(u8 *, s32);
s32 gun_smoke_sprite_update(s32, s32);
s32 liquid_drop_update(s32, s32);
s32 liquid_drop_land(SpriteEffect *, Vec3f *);
s32 func_150DA628(s32, s32);
s32 actor_glow_update(SpriteEffect *, s32);
void func_150C1198(SpriteEffect *);
s32 func_1510281C(void *, s16);
s32 func_15102884(void *, s32);
s32 func_15104620(s32, s32);
void func_15101288(u8 *);
void func_15101328(u8 *);
void func_151D0F08(void *);
void func_151012B0(u8 *);
void func_15101350(u8 *);
void func_151D0F34(void *);
void func_151BE558(void *, void *, u8);
void func_150D6E60(void *, void *, u8);
void func_150D7068(void *, void *, u8);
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

Game15D730Update gSpriteEffectUpdateCallbacks[] = {
    (Game15D730Update)sprite_spark_begin_fade,
    (Game15D730Update)sprite_spark_continue_fade,
    (Game15D730Update)heavy_footstep_dust_update,
    (Game15D730Update)bubble_update_and_surface,
    (Game15D730Update)bubble_update,
    (Game15D730Update)liquid_mist_update,
    (Game15D730Update)dinosaur_ground_dust_update,
    (Game15D730Update)buga_ground_dust_update,
    (Game15D730Update)ground_impact_dust_update,
    (Game15D730Update)stomp_dust_update,
    (Game15D730Update)sprite_effect_damp_horizontal,
    (Game15D730Update)func_151025F4,
    (Game15D730Update)bubble_column_particle_update,
    (Game15D730Update)func_15192308,
    (Game15D730Update)func_15192358,
    (Game15D730Update)func_1519257C,
    (Game15D730Update)sprite_effect_damp,
    (Game15D730Update)particle_stream_update_sprite,
    (Game15D730Update)func_151045F4,
    (Game15D730Update)func_151BD79C,
    (Game15D730Update)bubble_update_wobble,
    (Game15D730Update)bubble_update_wobble_and_surface,
    (Game15D730Update)sprite_effect_sway_and_damp,
    (Game15D730Update)sprite_effect_bob_and_wobble,
    (Game15D730Update)func_15108658,
    (Game15D730Update)func_150E8824,
    (Game15D730Update)sprite_effect_damp_vertical,
    (Game15D730Update)sprite_effect_test_landing,
    (Game15D730Update)sprite_effect_damp_and_test_landing,
    (Game15D730Update)sprite_effect_damp_horizontal_and_test_landing,
    (Game15D730Update)func_150D6CC4,
    (Game15D730Update)func_150D6F0C,
    (Game15D730Update)gun_smoke_sprite_update,
    (Game15D730Update)liquid_drop_update,
    (Game15D730Update)liquid_drop_update_wobble,
    (Game15D730Update)liquid_drop_land,
    (Game15D730Update)func_150DA628,
    (Game15D730Update)actor_glow_update,
    (Game15D730Update)func_15131D9C,
    (Game15D730Update)func_15131DEC,
};
Game15D730Kill gSpriteEffectExpiredCallbacks[] = {
    (Game15D730Kill)func_150C1198,
};
Game15D730Spawn gSpriteEffectDrawCallbacks[] = {
    (Game15D730Spawn)func_1510281C,
    (Game15D730Spawn)func_15102884,
    (Game15D730Spawn)func_15104620,
    (Game15D730Spawn)func_15131814,
};
void (*gSpriteEffectFreeLaterCallbacks[])(void) = {
    (Game15D730Hook)sprite_effect_free_later,
    (Game15D730Hook)func_15101288,
    (Game15D730Hook)sprite_effect_free_later,
    (Game15D730Hook)sprite_effect_free_later,
    (Game15D730Hook)sprite_effect_free_later,
    (Game15D730Hook)func_15101328,
    (Game15D730Hook)sprite_effect_free_later,
    (Game15D730Hook)sprite_effect_free_later,
    (Game15D730Hook)sprite_effect_free_later,
    (Game15D730Hook)sprite_effect_free_later,
    (Game15D730Hook)sprite_effect_free_later,
    (Game15D730Hook)func_151D0F08,
};
void (*gSpriteEffectFreeCallbacks[])(void) = {
    (Game15D730Hook)sprite_effect_free,
    (Game15D730Hook)func_151012B0,
    (Game15D730Hook)sprite_effect_free,
    (Game15D730Hook)sprite_effect_free,
    (Game15D730Hook)sprite_effect_free,
    (Game15D730Hook)func_15101350,
    (Game15D730Hook)sprite_effect_free,
    (Game15D730Hook)sprite_effect_free,
    (Game15D730Hook)sprite_effect_free,
    (Game15D730Hook)sprite_effect_free,
    (Game15D730Hook)sprite_effect_free,
    (Game15D730Hook)func_151D0F34,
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
    (Game15D730Callback)func_151BE558,
    (Game15D730Callback)func_150D6E60,
    (Game15D730Callback)func_150D7068,
    (Game15D730Callback)actor_glow_event,
};
