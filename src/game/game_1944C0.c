#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1944C0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 */


struct SpriteEffectDrawState;

Gfx *sprite_effect_draw(Gfx *, struct SpriteEffectDrawState *, s16);
Gfx *text_box_draw(Gfx *, TextBoxEffect *, s16);

typedef void (*EffectNodeCallback)(EffectLink *);
typedef s32 (*EffectDrawCallback)(s32, EffectLink *, s16);
typedef s32 (*EffectPreDrawCallback)(s32, s32, s32, s16);
typedef void (*EffectInitCallback)(void);
typedef void (*EffectEventCallback)(void *, void *, u8);
typedef s32 (*EffectPostDrawCallback)(s32, s32, s16);
typedef void (*EffectDestroyCallback)(u8 *);

/* One object type: the class table gEffectTypes has one record per type. */
typedef struct EffectClass {
    EffectNodeCallback callback0;   /* 0x00 */
    EffectNodeCallback callback1;   /* 0x04 */
    EffectDrawCallback draw;        /* 0x08 */
    EffectNodeCallback update;      /* 0x0C */
    Gfx *startList;                     /* 0x10 */
    EffectPreDrawCallback pre;          /* 0x14 */
    EffectInitCallback init;        /* 0x18 */
    EffectEventCallback event;      /* 0x1C */
    EffectPostDrawCallback post;        /* 0x20 */
    Gfx *endList;                       /* 0x24 */
    EffectDestroyCallback destroy;  /* 0x28 */
    EffectDestroyCallback release;  /* 0x2C */
    s8 mode;                            /* 0x30 */
} EffectClass;

extern EffectClass gEffectTypes[];

void effect_call_init_callbacks(void) {
    EffectClass *effectClass;
    EffectClass *end;
    void (*func)(void);
    s32 pad;

    effectClass = gEffectTypes;
    end = (EffectClass *)((u32)effectClass + 101 * sizeof(EffectClass));
    pad = 0;
loop:
    func = effectClass->init;
    if (func != 0) {
        func();
    }
    effectClass++;
    pad ^= 0;
    if ((u32)effectClass < (u32)end) {
        goto loop;
    }
}

void effect_call_frame_callbacks(void) {
    void (**entry)(void);
    void (**end)(void);
    void (*callback)(void);

    end = (entry = gEffectFrameCallbacks, &gEffectFrameCallbacks[3]);
    do {
        callback = *entry;
        if (callback != 0) {
            callback();
        }
        entry++;
    } while (entry != end);
}

void effect_call_first_callbacks(void) {
    EffectLink *node;
    s32 column;
    s32 row;

    for (row = 0; row < 2; row++) {
        for (column = 0; column < 0x65; column++) {
            if (gEffectTypes[column].callback0 != 0) {
                node = gEffectLists[row][column];
                gEffectWalkDepth++;
                while (node != 0) {
                    gEffectWalkNext[gEffectWalkDepth] = node->next;
                    gEffectTypes[column].callback0(node);
                    node = gEffectWalkNext[gEffectWalkDepth];
                }
                gEffectWalkDepth--;
            }
        }
    }
}
void effect_call_second_callbacks(void) {
    EffectLink *node;
    s32 column;
    s32 row;

    for (row = 0; row < 2; row++) {
        for (column = 0; column < 0x65; column++) {
            if (gEffectTypes[column].callback1 != 0) {
                node = gEffectLists[row][column];
                gEffectWalkDepth++;
                while (node != 0) {
                    gEffectWalkNext[gEffectWalkDepth] = node->next;
                    gEffectTypes[column].callback1(node);
                    node = gEffectWalkNext[gEffectWalkDepth];
                }
                gEffectWalkDepth--;
            }
        }
    }
}
f32 sinf(f32);
f32 cosf(f32);

void effect_update_all(void) {
    EffectLink *node;
    s32 column;
    s32 row;

    {
        s32 i;
        f32 angle;

        for (i = 0; i < gViewLastIndex + 1; i++) {
            angle = gCameras[i].viewYawRadians;
            gViewYawSin[i] = sinf(angle);
            gViewYawCos[i] = cosf(angle);
        }
        angle = gCameras->viewYawRadians;
        gFirstViewYawSinCos[0] = sinf(angle);
        gFirstViewYawSinCos[1] = cosf(angle);
    }
    for (column = 0; column < 0x68; column++) {
        for (row = 0; row < 2; row++) {
            if (gEffectLists[row][column] != 0 && gEffectTypes[column].update != 0) {
                node = gEffectLists[row][column];
                gEffectWalkDepth++;
                while (node != 0) {
                    gEffectWalkNext[gEffectWalkDepth] = node->next;
                    gEffectTypes[column].update(node);
                    node = gEffectWalkNext[gEffectWalkDepth];
                }
                gEffectWalkDepth--;
            }
        }
    }
}
typedef struct Game74F8Command {
    u32 w0, w1;
} Game74F8Command;
void effect_get_layer_types(s32, s32 *, s32 *);

s32 effect_draw_layer(s32 arg0, s32 layer, s16 view, s32 group) {
    s32 column;
    s32 start;
    s32 end;
    EffectLink **head;
    EffectLink *node;
    Game74F8Command *command;
    s32 mark0;
    s32 prev;
    s32 mark1;
    s32 overflowed;
    s32 overflow;

    { Game74F8Command *command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xDA380003; command->w1 = (u32)&gMatrixIdentity; }
    effect_get_layer_types(layer, &start, &end);
    for (column = start; column < end; column++) {
        if (gEffectTypes[column].draw != NULL) {
            head = &gEffectLists[group][column];
            if (*head != NULL) {
                gLastActivity = (column & 0xFFFFFF) | 0x07000000;
                overflowed = 0;
                if (gEffectTypes[column].mode == 0) {
                    mark0 = arg0;
                }
                if (gEffectTypes[column].mode == 1) {
                    mark1 = arg0;
                }
                gSpriteSkipPrimColor = 0;
                gEffectSetupTextureSource = NULL;
                gEffectSetupTextureFrame = 0;
                gEffectSetupTextureWrapMode = 2;
                gRenderLastTexture = -1;
                gEffectLastImage = -1;
                gEffectLastFrame = -1;
                gEffectBlendMode = 0;
                gEffectCombineMode = 0;
                gRenderPrimRed = gRenderPrimGreen = gRenderPrimBlue = gRenderPrimAlpha = -1;
                gRenderEnvRed = gRenderEnvGreen = gRenderEnvBlue = gRenderEnvAlpha = -1;
                gEffectListRenderResetHalfword = 0;
                gRenderGeometryModeSet = 0;
                gRenderGeometryModeCleared = 0;
                gRenderPrimMinLevel = -1;
                gRenderPrimLodFraction = -1;
                gRenderTextureWrapMode = -1;
                gRenderTextureOffsetS = -1;
                gRenderTextureOffsetT = -1;
                gRenderTextureOwnerKey = 0;
                gRenderOtherModeHigh = 0;
                gRenderOtherModeLow = 0;
                if (gEffectTypes[column].startList != 0) {
                    { Game74F8Command *command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xDE000000; command->w1 = (u32)gEffectTypes[column].startList; }
                }
                if (gEffectTypes[column].pre != NULL) {
                    arg0 = gEffectTypes[column].pre(arg0, column, group, view);
                }
                { Game74F8Command *command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xD9FDFFFF; command->w1 = 0; }
                node = *head;
                if (gEffectTypes[column].mode == 1) {
                    gEffectWalkDepth++;
                    while (node != NULL) {
                        gEffectWalkNext[gEffectWalkDepth] = node->next;
                        prev = arg0;
                        arg0 = gEffectTypes[column].draw(arg0, node, view);
                        overflow = (gDisplayListLimit < (Gfx *)arg0 - gDisplayLists[gFrameBufferIndex]) ? 1 : 0;
                        if (overflow != 0) {
                            overflowed = 1;
                            arg0 = prev;
                        }
                        node = gEffectWalkNext[gEffectWalkDepth];
                    }
                    gEffectWalkDepth--;
                } else {
                    gEffectWalkDepth++;
                    while (node != NULL) {
                        gEffectWalkNext[gEffectWalkDepth] = node->next;
                        arg0 = gEffectTypes[column].draw(arg0, node, view);
                        node = gEffectWalkNext[gEffectWalkDepth];
                    }
                    gEffectWalkDepth--;
                }
                if (gEffectTypes[column].endList != 0) {
                    { Game74F8Command *command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xDE000000; command->w1 = (u32)gEffectTypes[column].endList; }
                }
                if (gEffectTypes[column].post != NULL) {
                    arg0 = gEffectTypes[column].post(arg0, column, view);
                }
                if (overflowed != 0) {
                    overflow = (gDisplayListLimit < (Gfx *)arg0 - gDisplayLists[gFrameBufferIndex]) ? 1 : 0;
                    if (overflow != 0) {
                        command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xD9FFFFFF; command->w1 = 1;
                        return mark1;
                    }
                }
                if (gEffectTypes[column].mode == 0) {
                    overflow = (gDisplayListLimit < (Gfx *)arg0 - gDisplayLists[gFrameBufferIndex]) ? 1 : 0;
                    if (overflow != 0) {
                        command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xD9FFFFFF; command->w1 = 1;
                        return mark0;
                    }
                }
                gLastActivity = 0;
            }
        }
    }
    { Game74F8Command *command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xD9FFFFFF; command->w1 = 1; }
    return arg0;
}
typedef struct EffectAllocation {
    EffectLink link;
    u8 eventKey;
} EffectAllocation;

EffectAllocation *memory_alloc_block(s32, s32, s32, s32, u8);
void effect_link(void *, s32);

void *effect_create(s32 effectType, s32 group, s32 bytes, s32 alignmentIndex, u8 eventKey, u8 failureMode) {
    EffectAllocation *effect;
    EffectAllocation *savedEffect;
    EffectAllocation *result;

    effect = memory_alloc_block(bytes, 1, alignmentIndex, 0, failureMode);
    result = effect;
    if (effect != 0) {
        effect->link.group = group;
        savedEffect = effect;
        effect_link(result, effectType);
        result = savedEffect;
        result->eventKey = eventKey;
    }
    return result;
}

typedef struct Game1944C0Effect28 {
    u8 pad0[0x10];
    u8 payload[0x18];
} Game1944C0Effect28;

void bcopy(void *, void *, s32);

void animated_effect_create(void *payload, u8 eventKey, s32 group) {
    Game1944C0Effect28 *effect;

    effect = effect_create(3, group, sizeof(*effect), 0, eventKey, 1);
    if (effect != 0) {
        bcopy(payload, effect->payload, sizeof(effect->payload));
        effect->payload[0x13] = 0xFF;
    }
}
typedef void (*EffectCallback)(void);

void animated_effect_update(void *arg0) {
    Game1944C0AnimatedEffect *effect = arg0;

    if (effect->callback != 0) {
        ((void (*)(void *))gAnimatedEffectUpdateCallbacks[effect->callback])(effect);
    }
    if (effect->fade > 0) {
        if (effect->fade < effect->alpha) {
            effect->alpha -= effect->fade;
        } else {
            effect->frame = effect->data[4] << 8;
        }
    } else if (effect->fade < 0) {
        if ((effect->frame / 256) >= (effect->data[4] - 1)) {
            if (-effect->fade < effect->alpha) {
                effect->alpha -= -effect->fade;
                effect->frame -= effect->step;
            }
        }
    }
    effect->frame += effect->step;
    if ((effect->frame / 256) >= effect->data[4]) {
        effect_destroy(effect);
    }
}
typedef struct Game1944C0RenderInput {
    u8 pad0[0x10];
    TextureSource *source;
    s16 frame;
    u8 pad16[2];
    s16 values[5];
    s8 field22;
    u8 field23;
} Game1944C0RenderInput;

typedef struct Game1944C0DrawParams {
    s16 pos[3];
    s16 scaleX, scaleY;
    u8 alpha;
    u8 step;
    u8 frame;
    u8 flags;
    ResolvedTexture *texture;  /* 0x10, stored by texture_source_resolve and read by sprite_compute_screen_rect */
} Game1944C0DrawParams;

/* The definition in game_16EE20.c takes the texture record as s32. A pointer here matches the 0x10 field that moving_effect_draw
 * passes; with an s32 parameter and a cast at the call that function scores 2164. */
s32 render_load_texture(s32, TextureSource *, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);
struct SpriteDrawCommand;
struct SpriteDrawCommand *sprite_draw_projected(struct SpriteDrawCommand *, s16 *);

void animated_effect_draw(s32 arg0, Game1944C0RenderInput *arg1, s32 arg2) {
    Game1944C0DrawParams vals;
    TextureSource *source;
    s16 frame;
    s32 value;
    void *object;
    s32 mode;
    u32 texture;

    // RULE-EXCEPTION: dead image lookup (ruling of 2026-12-26): nothing reads texture, so the compiler deletes the
    // lookup. moving_effect_draw runs the same lookup before the same call. Without it every temporary from 0x15167C6C
    // addiu $t7,$zero,1 on is numbered one lower (score 270).
    texture = arg1->source->image.id;
    if (texture >= 0x10000000U) {
        texture = ((u32 *)texture)[arg1->frame >> 8];
    }
    value = 1;
    frame = arg1->frame;
    source = arg1->source;
    object = (void *) render_load_texture(arg0, source, frame * 0x100, 2, 0x100, 0x100,
                          source->image.table[frame >> 8], 5, (s32) &vals,
                          (u8 *) &value, 3);
    vals.pos[0] = arg1->values[0];
    vals.pos[1] = arg1->values[1];
    vals.pos[2] = arg1->values[2];
    vals.scaleX = arg1->values[3];
    vals.scaleY = arg1->values[4];
    vals.alpha = arg1->field23;
    vals.flags = 0;
    if (arg1->field22 != 0xFF) {
        mode = 3;
    } else if (arg1->field22 == 0xFF) {
        mode = 9;
    }
    object = render_set_other_mode(object, 0x2C00, gRenderModes[mode][0] | gRenderModes[mode][1] | 4, (u8 *) &value);
    sprite_draw_projected(object, vals.pos);
}
/* Call context: bcopy: unique active project prototype */

void *moving_effect_create(void *source, s32 secondLayer, s32 extraBytes, s8 endCallback, u8 eventKey, s32 group) {
    MovingEffect *v0 = effect_create(secondLayer == 0 ? 5 : 0x42, group,
                                     extraBytes + sizeof(MovingEffect), 0, eventKey, 1);

    if (v0 == 0) {
        return v0;
    }
    bcopy(source, &v0->source, 0x38);
    v0->endCallback = endCallback;
    return v0;
}

void moving_effect_update(MovingEffect *arg0) {
    s32 y;
    u8 expired;
    s32 x;
    s32 z;
    s32 maximum;
    s32 speed;
    s32 flags;
    EffectCallback callback;
    s32 delta;

    expired = 0;
    if (arg0->lifetime != 0x7FFF) {
        arg0->lifetime -= gFrameTicks;
        if (arg0->lifetime < 0) {
            arg0->lifetime = 0;
            expired = 1;
        }
    }
    if (arg0->fade > 0) {
        if (arg0->fade < arg0->alpha) {
            arg0->alpha -= arg0->fade;
        } else {
            arg0->lifetime = 0;
            expired = 1;
        }
    }
    if (arg0->callback != -1) {
        callback = gMovingEffectUpdateCallbacks[arg0->callback];
        if (callback != 0) callback();
    }
    if (arg0->lifetime != 0) {
        arg0->vy += arg0->gravity;
        y = arg0->y;
        y <<= 8;
        y |= arg0->fy;
        delta = arg0->vy * gFrameTicks;
        y += delta;
        arg0->y = y >> 8;
        // RULE-EXCEPTION: in-place truncation (all three axes), as in the matched particle_sprite_update/particle_sprite_advance_xz; storing the sums directly scores 810 (the y sum accumulates into $v0, addu $v0,$v0,$a1, instead of the temp of 0x15167F14 addu $t2,$v0,$a1)
        y = (u8)y;
        arg0->fy = y;
        x = arg0->x;
        x <<= 8;
        x |= arg0->fx;
        delta = arg0->vx * gFrameTicks;
        x += delta;
        arg0->x = x >> 8;
        x = (u8)x;
        arg0->fx = x;
        z = arg0->z;
        z <<= 8;
        z |= arg0->fz;
        delta = arg0->vz * gFrameTicks;
        z += delta;
        arg0->z = z >> 8;
        z = (u8)z;
        arg0->fz = z;
        speed = arg0->step;
        if (speed != 0) {
            maximum = (arg0->source->frames << 8) - 1;
            arg0->frame += speed * gFrameTicks;
            if (maximum < arg0->frame) {
                flags = arg0->flags;
                if (flags & 0x20) {
                    arg0->lifetime = 0;
                    expired = 1;
                } else {
                    arg0->flags = flags | 0x80;
                    if (arg0->flags & 2) {
                        arg0->frame = maximum - arg0->frame % maximum;
                        arg0->step = -arg0->step;
                    } else {
                        do {
                            arg0->frame -= maximum;
                        } while (maximum < arg0->frame);
                    }
                }
            } else if (arg0->frame < 0) {
                flags = arg0->flags;
                if (flags & 0x40) {
                    arg0->lifetime = 0;
                    expired = 1;
                } else if (flags & 2) {
                    arg0->frame = -arg0->frame % maximum;
                    arg0->step = -speed;
                } else {
                    do {
                        arg0->frame += maximum;
                    } while (arg0->frame < 0);
                }
            }
        }
    } else {
        expired = 1;
    }
    if (expired != 0) {
        if (arg0->endCallback != -1) gAnimatedEffectUpdateCallbacks[arg0->endCallback]();
        effect_destroy(arg0);
    }
}
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void *moving_effect_draw(void *gdl, MovingEffect *arg1, s16 arg2) {
    Game1944C0DrawParams params;
    s32 scale;
    f32 angle;
    u8 changed;
    s32 red;
    s32 green;
    s32 blue;
    s32 alpha;
    s32 envRed;
    s32 envGreen;
    s32 envBlue;
    s32 base;
    f32 pitch;
    u32 image;

    params.flags = 0;
    if (arg1->flags & 4) {
        params.flags = 1;
    }
    if (arg1->flags & 8) {
        params.flags |= 2;
    }
    // RULE-EXCEPTION: dead image lookup (maintainer ruling 2026-12-26, MATCH-PENDING). The next selection
    // overwrites this one. The index follows the signed frame shift at 0x151681AC, as in animated_effect_draw.
    // Without this lookup the comparison constant moves from $v1 at 0x1516813C to $at at 0x1516817C
    // (score 1410). The ROM cannot show whether the source selected an image twice.
    image = arg1->source->image.id;
    if (image >= 0x10000000U) {
        image = arg1->source->image.table[arg1->frame >> 8];
    }
    {
        u32 texture;

        changed = 1;
        image = arg1->source->image.id;
        if (image < 0x10000000U) {
            texture = image;
        } else {
            texture = ((u32 *)image)[arg1->frame >> 8];
        }
        gdl = (void *)render_load_texture((s32)gdl, arg1->source, arg1->frame * 0x100, 2, 0x100, 0x100, texture, 5, (s32)&params, &changed, 3);
    }
    params.pos[0] = arg1->x;
    params.pos[1] = arg1->y;
    params.pos[2] = arg1->z;
    scale = arg1->scaleX;
    if (scale < 0) {
        angle = fabsf(gCameras[arg2].viewYaw + (arg1->unk_18 & 0xFF) * 1.40625f);
        while (angle >= 360.0f) {
            angle -= 360.0f;
        }
        if (angle >= 180.0f) {
            angle -= 180.0f;
        }
        if (angle >= 90.0f) {
            angle = 180.0f - angle;
        }
        scale = scale * angle * -0.011111111f;
        if (scale < 0x400) {
            scale = 0x400;
        }
    }
    params.scaleX = scale;
    scale = arg1->scaleY;
    if (scale < 0) {
        // RULE-EXCEPTION: compiler-deleted initialiser; it numbers `clamped` before `base`, so clamped takes $v0 and base $a0
        // (0x15168328 bgez $a0; 0x15168338 or $v0,$a0,$zero) and arg2 takes $a2 (0x151681E4); without it the score is 75
        s32 clamped = 0;

        base = arg1->scaleX;
        clamped = (base < 0) ? 0 : base;
        pitch = fabsf(gCameras[arg2].pitch) * (clamped + scale);
        scale = pitch * 0.011111111f - scale;
    }
    params.scaleY = scale;
    if (arg1->flags & 0x100) {
        u8 mode;
        u8 kind;
        s32 cycle;

        // Low half of unk_14, paired with the high half below. The store to a u8 makes the mask redundant and the compiler
        // deletes it, but it takes a temporary: without it 0x151683A4 and $t1,$v0,$at takes $t9 (score 385)
        mode = arg1->unk_14 & 0xFFFF;
        kind = (arg1->unk_14 & 0xFFFF0000) >> 16;
        gdl = render_set_geometry_mode(gdl, G_ZBUFFER | G_SHADE, 0);
        gdl = render_set_combine_mode(gdl, kind, &changed);
        cycle = (arg1->flags & 0x200) ? G_CYC_2CYCLE : 0;
        gdl = render_set_other_mode(gdl, cycle | gTextureLutMode | G_TF_BILERP | G_TC_FILT | G_CD_NOISE | G_AD_NOISE, gRenderModes[mode][0] | gRenderModes[mode][1] | 4, &changed);
    } else {
        s32 type;

        type = arg1->source->format;
        if (type != 5) {
            gdl = render_set_combine_mode(gdl, 13, &changed);
            gdl = render_set_other_mode(gdl, gTextureLutMode | G_TF_BILERP | G_TC_FILT | G_CD_NOISE | G_AD_NOISE,
                                gRenderModes[3][0] | gRenderModes[3][1] | 4, &changed);
        } else if (type == 3) {
            gdl = render_set_combine_mode(gdl, 14, &changed);
            gdl = render_set_other_mode(gdl, gTextureLutMode | G_TF_BILERP | G_TC_FILT | G_CD_NOISE | G_AD_NOISE,
                                gRenderModes[3][0] | gRenderModes[3][1] | 4, &changed);
        } else if (arg1->flags & 0x10) {
            gdl = render_set_combine_mode(gdl, 13, &changed);
            gdl = render_set_other_mode(gdl, gTextureLutMode | G_TF_BILERP | G_TC_FILT | G_CD_NOISE | G_AD_NOISE,
                                gRenderModes[18][0] | gRenderModes[18][1] | 4, &changed);
        } else {
            gdl = render_set_combine_mode(gdl, 15, &changed);
            gdl = render_set_other_mode(gdl, G_CYC_2CYCLE | gTextureLutMode | G_TF_BILERP | G_TC_FILT | G_CD_NOISE | G_AD_NOISE,
                                gRenderModes[17][0] | gRenderModes[17][1] | 4, &changed);
        }
    }
    green = arg1->green;
    blue = arg1->blue;
    alpha = arg1->alpha;
    red = arg1->red;
    gdl = render_set_prim_color(gdl, 1, 0, red, green, blue, alpha, &changed);
    if (arg1->flags & 1) {
        envRed = arg1->env0;
        envGreen = arg1->env1;
        envBlue = arg1->env2;
    } else if (arg1->source == &gBlueEnvMovingTexture) {
        envRed = 0x80;
        envGreen = 0x80;
        envBlue = 0xFF;
    } else if (arg1->source == &gPuffTexture) {
        envRed = 0xFF;
        envGreen = 0xFF;
        envBlue = 0xFF;
    } else {
        envRed = 0;
        envGreen = 0;
        envBlue = 0;
    }
    gdl = render_set_env_color(gdl, envRed, envGreen, envBlue, 0, &changed);
    return sprite_draw_projected(gdl, params.pos);
}

void upright_sprite_init_vertices(UprightSpritePacket *packet, u8 red, u8 green, u8 blue, u8 alpha) {
    TextureSource **table;
    s32 index;
    s32 vertex;
    s16 value0;
    s16 value1;
    s16 value2;
    s16 value3;
    s16 temp;

    table = gEffectTextureSources;
    value0 = 0x2000;
    value2 = (s16)((table[packet->texture]->height + 0x100) << 5);
    value1 = 0x2000;
    value3 = (s16)((table[packet->texture]->width + 0x100) << 5);
    for (index = 0; index < 2; index++) {
        for (vertex = 0; vertex < 4; vertex++) {
            packet->vertices[index][vertex].v.flag = 0;
            packet->vertices[index][vertex].v.cn[0] = red;
            packet->vertices[index][vertex].v.cn[1] = green;
            packet->vertices[index][vertex].v.cn[2] = blue;
            packet->vertices[index][vertex].v.cn[3] = alpha;
        }
    }
    if (packet->flags & 0x80) {
        value2 = 0x2000;
        value0 = (s16)((table[packet->texture]->height + 0x100) << 5);
    }
    if (packet->flags & 0x100) {
        value3 = 0x2000;
        value1 = (s16)((table[packet->texture]->width + 0x100) << 5);
    }
    packet->vertices[1][2].v.tc[0] = value1;
    packet->vertices[1][3].v.tc[1] = value0;
    packet->vertices[1][3].v.tc[0] = value3;
    temp = packet->vertices[1][2].v.tc[0];
    packet->vertices[0][2].v.tc[0] = temp;
    packet->vertices[1][1].v.tc[0] = temp;
    packet->vertices[0][1].v.tc[0] = temp;
    packet->vertices[1][1].v.tc[1] = value2;
    packet->frame = 0;
    temp = packet->vertices[1][3].v.tc[1];
    packet->vertices[0][3].v.tc[1] = temp;
    packet->vertices[1][2].v.tc[1] = temp;
    packet->vertices[0][2].v.tc[1] = temp;
    packet->unk_9C = 0;
    packet->unk_9E = 0;
    temp = packet->vertices[1][3].v.tc[0];
    packet->vertices[0][3].v.tc[0] = temp;
    packet->vertices[1][0].v.tc[0] = temp;
    packet->vertices[0][0].v.tc[0] = temp;
    temp = packet->vertices[1][1].v.tc[1];
    packet->vertices[0][1].v.tc[1] = temp;
    packet->vertices[1][0].v.tc[1] = temp;
    packet->vertices[0][0].v.tc[1] = temp;
}
typedef struct UprightSpriteEffect {
    u8 pad0[0x10];
    u8 payload[0xA8];
} UprightSpriteEffect;

UprightSpriteEffect *upright_sprite_create(void *packet, u8 eventKey, s32 group) {
    UprightSpriteEffect *effect;
    UprightSpriteEffect *sp24;

    effect = effect_create(0xE, group, sizeof(*effect), 1, eventKey, 1);
    if (effect == 0) {
        return 0;
    }
    sp24 = effect;
    bcopy(packet, effect->payload, sizeof(effect->payload));
    return sp24;
}
typedef struct UprightSpriteUpdateState {
    u8 pad00[0x98];
    s16 progress;
    s16 speed;
    u8 pad9C[0xC];
    u16 flags;
    u8 padAA[6];
    u8 descriptor;
    u8 padB1;
    s8 callback;
} UprightSpriteUpdateState;

void upright_sprite_update(UprightSpriteUpdateState *sprite) {
    s32 speed;
    s32 maximum;
    s32 flags;
    void (*callback)(void);

    speed = sprite->speed;
    if (speed != 0) {
        flags = gEffectTextureSources[sprite->descriptor]->frames;
        maximum = (flags << 8) - 1;
        sprite->progress = sprite->progress + speed * gFrameTicks;
        if (maximum < sprite->progress) {
            if (sprite->flags & 0x40) {
                sprite->progress = maximum - (sprite->progress % maximum);
                sprite->speed = -speed;
            } else if (sprite->flags & 4) {
                sprite->progress = -1;
            } else {
                do {
                    sprite->progress = sprite->progress - maximum;
                } while (maximum < sprite->progress);
            }
        } else if (sprite->progress < 0) {
            if (sprite->flags & 0x40) {
                sprite->progress = -sprite->progress % maximum;
                sprite->speed = -speed;
            } else if (sprite->flags & 4) {
                sprite->progress = -1;
            } else {
                do {
                    sprite->progress = sprite->progress + maximum;
                } while (sprite->progress < 0);
            }
        }
    }
    if (sprite->callback != -1) {
        callback = gMovingEffectUpdateCallbacks[sprite->callback];
        if (callback != 0) {
            callback();
        }
    }
    if (sprite->progress == -1) {
        effect_destroy((u8 *)sprite);
    }
}
void effect_move_to_first_list(void *effect) {
    effect_move_to_list(effect, 0);
}
void effect_unlink(void *arg0);

void effect_link(void *effect, s32 effectType) {
    EffectLink **head;
    EffectLink *node;
    s32 group;

    node = effect;
    group = node->group;
    head = &gEffectLists[group][effectType];
    node->next = *head;
    if (node->next != 0) {
        node->next->prev = node;
    }
    node->type = effectType;
    node->prev = 0;
    *head = node;
}
void effect_unlink(void *effect) {
    u8 row;
    u8 column;
    EffectLink **head;
    EffectLink *next;
    EffectLink *node;

    node = effect;
    row = node->group;
    column = node->type;
    head = &gEffectLists[row][column];
    if (node == *head) {
        *head = node->next;
    }
    next = node->next;
    if (next != 0) {
        next->prev = node->prev;
    }
    next = node->prev;
    if (next != 0) {
        next->next = node->next;
    }
}
void effect_move_to_list(void *effect, s32 effectType) {
    effect_unlink(effect);
    effect_link(effect, effectType);
}
/* Update callback that counts down the low half of unk_14, then subtracts the high half from alpha on every call. */
void moving_effect_fade_after_delay(MovingEffect *effect) {
    u16 calls;

    calls = effect->unk_14 & 0xFFFF;
    if (calls != 0) {
        calls--;
        effect->lifetime = 30;
        effect->unk_14 &= 0xFFFF0000;
        effect->unk_14 |= calls;
    } else {
        u16 step = effect->unk_14 >> 16;

        if (step < effect->alpha) {
            effect->alpha -= step;
            effect->lifetime = 30;
        } else {
            effect->lifetime = 0;
        }
    }
}

typedef struct AnimatedModelDrawState {
    u8 pad00[0x10];
    u8 matrices[2][0x40];
    f32 values90[3];
    f32 field9C, fieldA0, fieldA4;
    u8 padA8[0x18];
    f32 valuesC0[3];
    u8 padCC[4];
    s32 displayList;
    u8 padD4[0x10];
    u8 callback;            // row of gAnimatedEffectUpdateCallbacks, 0 for none
    u8 alpha, tile;
    u8 padE7[5];
    u8 kind, mode;
} AnimatedModelDrawState;

void animated_effect_dispatch_update(AnimatedModelDrawState *effect) {
    u8 callback;

    callback = effect->callback;
    if (callback != 0) {
        gAnimatedEffectUpdateCallbacks[callback]();
    }
}
typedef struct AnimatedModelCreateState {
    u8 pad0[0x40];
    void *active_effect;
} AnimatedModelCreateState;

typedef struct AnimatedModelStorage {
    u8 pad0[0x90];
    u8 payload[0x60];
} AnimatedModelStorage;

void bcopy(void *, void *, s32);

void animated_effect_create_from_state(AnimatedModelCreateState *state, u8 eventKey, s32 group) {
    AnimatedModelStorage *effect;

    if (state->active_effect != 0) {
        effect = effect_create(0x10, group, 0xF0, 1, eventKey, 1);
        if (effect != 0) {
            bcopy(state, effect->payload, sizeof(effect->payload));
        }
    }
}
typedef struct Game1944C0Command {
    u32 w0, w1;
} Game1944C0Command;
void matrix_scale_rotate_translate_fixed(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);

void *animated_effect_draw_state(Game1944C0Command *gdl, AnimatedModelDrawState *effect, s32 arg2) {
    Game1944C0Command *result;
    s32 texture;
    u8 loaded;

    matrix_scale_rotate_translate_fixed((s32)effect->matrices[gFrameBufferIndex], effect->field9C, effect->fieldA0,
                                        effect->fieldA4,
                   effect->valuesC0[0], effect->valuesC0[1], effect->valuesC0[2],
                   effect->values90[0], effect->values90[1], effect->values90[2]);
    { Game1944C0Command *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game1944C0Command *command = gdl++; command->w0 = 0xFA000000; command->w1 = _SHIFTL(0, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(effect->alpha, 0, 8); }
    gRenderPrimAlpha = effect->alpha;
    gRenderPrimBlue = 0;
    gRenderPrimGreen = gRenderPrimBlue;
    gRenderPrimRed = gRenderPrimGreen;
    { Game1944C0Command *command = gdl++; command->w0 = 0xFB000000; command->w1 = 0; }
    { Game1944C0Command *command = gdl++; command->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(2, 12, 12) | _SHIFTL(effect->tile, 0, 12); command->w1 = 0x7E0FE; }
    switch (effect->kind) {
    case 1: texture = 0x552230; break;
    case 2: texture = 0x504A50; break;
    }
    loaded = 0;
    result = (Game1944C0Command *)render_set_other_mode((Gfx *)gdl, 0x8ACA0, texture, &loaded);
    gdl = result;
    if (effect->mode == 1) {
        { Game1944C0Command *command = gdl++; command->w0 = 0xFC123824; command->w1 = 0xFF73FFFF; }
    }
    { Game1944C0Command *command = gdl++; command->w0 = 0xDA380003; command->w1 = (u32)effect->matrices[gFrameBufferIndex]; }
    { Game1944C0Command *command = gdl++; command->w0 = 0xDE000000; command->w1 = effect->displayList; }
    return gdl;
}
void display_list_relocate_pointer(s32 *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = *arg0;
    if (!(temp_v0 & 0x0F000000)) {
        *arg0 = temp_v0 + arg1;
    }
}
void display_list_relocate(s8 *arg0, s32 arg1) {
    s32 i;
    s8 *p;

    for (i = 0; arg0[i << 3] != -0x21; i++) {
        p = arg0 + (i << 3);
        if ((*p == 1) || ((*p == -0x24) && ((u8)p[3] == 0xE))) {
            display_list_relocate_pointer((s32 *)&((Gfx *)p)->words.w1, arg1);
        }
    }
}
void display_list_rebase_vertex_and_matrix_addresses(s8 *commands, s32 base) {
    s32 i;
    s8 *p;

    for (i = 0; commands[i << 3] != -0x21; i++) {
        p = commands + (i << 3);
        if ((*p == 1) || ((*p == -0x24) && ((u8)p[3] == 0xE))) {
            *(s32 *)&((Gfx *)p)->words.w1 &= 0xFFFFFF;
            *(s32 *)&((Gfx *)p)->words.w1 += base;
        }
    }
}
void effect_get_layer_types(s32 layer, s32 *firstType, s32 *endType) {
    if (layer == 0) {
        *firstType = 1;
        *endType = 0x41;
        return;
    }
    if (layer == 1) {
        *firstType = 0x42;
        *endType = 0x4F;
        return;
    }
    if (layer == 2) {
        *firstType = 0x50;
        *endType = 0x58;
        return;
    }
    if (layer == 3) {
        *firstType = 0x59;
        *endType = 0x5C;
        return;
    }
    if (layer == 5) {
        *firstType = 0x61;
        *endType = 0x63;
        return;
    }
    if (layer == 6) {
        *firstType = 0x64;
        *endType = 0x65;
        return;
    }
    *firstType = 0x5D;
    *endType = 0x60;
}
void effect_send_event_to_types(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

void effect_send_event_to_all(s32 payload, u8 eventId) {
    effect_send_event_to_types(0, 0x68, payload, eventId);
}
void effect_destroy_by_key(void *, u8 *, u8);
void range_clamp(s32 *, s32 *, s32, s32);

void effect_send_event_to_types(s32 firstType, s32 endType, s32 payload, u8 eventId) {
    s32 row;
    s32 column;

    range_clamp(&firstType, &endType, 2, 104);
    for (column = firstType; column < endType; column++) {
        EffectLink *node;

        for (row = 0; row < 2; row++) {
            if (gEffectTypes[column].event != 0) {
                node = gEffectLists[row][column];
                gEffectWalkDepth++;
                while (node != 0) {
                    gEffectWalkNext[gEffectWalkDepth] = node->next;
                    effect_destroy_by_key(node, (u8 *)payload, eventId);
                    gEffectTypes[column].event(node, (s8 *)payload, eventId);
                    node = gEffectWalkNext[gEffectWalkDepth];
                }
                gEffectWalkDepth--;
            } else {
                node = gEffectLists[row][column];
                gEffectWalkDepth++;
                while (node != 0) {
                    gEffectWalkNext[gEffectWalkDepth] = node->next;
                    effect_destroy_by_key(node, (u8 *)payload, eventId);
                    node = gEffectWalkNext[gEffectWalkDepth];
                }
                gEffectWalkDepth--;
            }
        }
    }
}

void effect_destroy_by_key(void *, u8 *, u8);


void effect_send_event(s32 *types, s32 count, u8 *payload, u8 eventId) {
    s32 row;
    s32 i;
    EffectLink *node;

    for (i = 0; i < count; i++) {
        for (row = 0; row < 2; row++) {
            if (gEffectTypes[types[i]].event != 0) {
                node = gEffectLists[row][types[i]];
                gEffectWalkDepth++;
                while (node != 0) {
                    gEffectWalkNext[gEffectWalkDepth] = node->next;
                    effect_destroy_by_key(node, payload, eventId);
                    gEffectTypes[types[i]].event(node, (s8 *)payload, eventId);
                    node = gEffectWalkNext[gEffectWalkDepth];
                }
                gEffectWalkDepth--;
            } else {
                node = gEffectLists[row][types[i]];
                gEffectWalkDepth++;
                while (node != 0) {
                    gEffectWalkNext[gEffectWalkDepth] = node->next;
                    effect_destroy_by_key(node, payload, eventId);
                    node = gEffectWalkNext[gEffectWalkDepth];
                }
                gEffectWalkDepth--;
            }
        }
    }
}

void effect_send_event_to_type(s32 effectType, s8 *payload, u8 eventId) {
    EffectLink *node;
    s32 row;

    if (effectType >= 0x68) {
        effectType = 0x67;
    }
    for (row = 0; row < 2; row++) {
        if (gEffectTypes[effectType].event != 0) {
            node = gEffectLists[row][effectType];
            gEffectWalkDepth++;
            while (node != 0) {
                gEffectWalkNext[gEffectWalkDepth] = node->next;
                effect_destroy_by_key(node, (u8 *)payload, eventId);
                gEffectTypes[effectType].event(node, payload, eventId);
                node = gEffectWalkNext[gEffectWalkDepth];
            }
            gEffectWalkDepth--;
        } else {
            node = gEffectLists[row][effectType];
            gEffectWalkDepth++;
            while (node != 0) {
                gEffectWalkNext[gEffectWalkDepth] = node->next;
                effect_destroy_by_key(node, (u8 *)payload, eventId);
                node = gEffectWalkNext[gEffectWalkDepth];
            }
            gEffectWalkDepth--;
        }
    }
}
void effect_send_actor_event_to_all(Actor *actor, u8 eventId) {
    struct { void *object; u8 kind; } descriptor;

    descriptor.object = actor;
    descriptor.kind = actor->unique_id;
    effect_send_event_to_all((s32) &descriptor, eventId);
}
/* Call context: effect_send_event_to_type: unique active project prototype */
void effect_send_event_to_type(s32, s8 *, u8);

void effect_send_actor_event_to_type(s32 effectType, Actor *actor, u8 eventId) {
    struct { void *object; u8 kind; } descriptor;

    descriptor.object = actor;
    descriptor.kind = actor->unique_id;
    effect_send_event_to_type(effectType, (s8 *) &descriptor, eventId);
}

s32 moving_effect_draw_setup(s32 gdl, s32 arg1, s32 arg2, s32 arg3) {
    gSpriteSkipPrimColor = 1;
    return gdl;
}
void effect_destroy_by_key(void *effect, u8 *payload, u8 eventId) {
    if (((eventId == 0xF) || (eventId == 0x10)) &&
        (((TimedEffect *)effect)->eventKey == ((EffectEvent *)payload)->subject.key)) {
        effect_destroy(effect);
    }
}
void effect_leave_walks(EffectLink *effect) {
    s32 i;

    for (i = 0; i < gEffectWalkDepth; i = (s8)(i + 1)) {
        if (effect == gEffectWalkNext[i]) {
            gEffectWalkNext[i] = effect->next;
        }
    }
}
typedef struct Game1944C0DestroyRecord {
    EffectDestroyCallback callback;
    u8 pad4[0x30];
} Game1944C0DestroyRecord;

extern Game1944C0DestroyRecord gEffectDestroyCallbacks[];
extern Game1944C0DestroyRecord gEffectReleaseCallbacks[];
void effect_leave_walks(EffectLink *);

void effect_destroy(void *effect) {
    EffectDestroyCallback callback;
    u8 type;

    effect_leave_walks(effect);
    type = *(u8 *)effect;
    if (type >= 2) {
        callback = gEffectDestroyCallbacks[type].callback;
        if (callback != 0) {
            callback(effect);
            return;
        }
        effect_free_later(effect);
    }
}

void effect_free_now(void *effect) {
    EffectDestroyCallback callback;

    effect_leave_walks(effect);
    callback = gEffectReleaseCallbacks[*(u8 *)effect].callback;
    if (callback != 0) {
        callback(effect);
        return;
    }
    effect_free(effect);
}
void effect_free_later(void *effect) {
    effect_move_to_list(effect, 1);
}
void effect_unlink(void *arg0);
void memory_free(void *arg0);

void effect_free(void *effect) {
    effect_unlink(effect);
    memory_free(effect);
}
/* Call context: effect_destroy: unique active declaration in the allowed source */

void effect_follow_owner_event(EffectEvent *event, u8 eventId, s32 *ownerAddress, u8 *ownerKey, u8 *effect) {
    if (eventId == 0) {
        if ((event->subject.address == *ownerAddress) || (event->unk_04.key == *ownerKey)) {
            effect_destroy(effect);
        }
    } else if (eventId == 0x2D) {
        s32 subjectAddress = event->subject.address;

        if (subjectAddress == *ownerAddress) {
            *ownerAddress = event->unk_04.address;
            *ownerKey = event->unk_09;
        } else if (event->unk_04.address == *ownerAddress) {
            *ownerAddress = subjectAddress;
            *ownerKey = event->unk_08;
        }
    }
}

/*
 * This unit's complete .data section, 0x8008B480-0x8008CB70.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * The class table holds one 0x34-byte record per object type, with the callbacks and
 * display lists of many units. Other units read gAnimatedEffectUpdateCallbacks, gEffectTextureSources and words
 * inside gEffectTextureSources and keep their extern.
 */
void animated_effect_draw(s32, Game1944C0RenderInput *, s32);
struct ScreenEffect;
void *moving_effect_draw(void *, struct MovingEffect *, s16);
/* Draw callbacks of other units: game_functions.h has no Gfx type. */
Gfx *tether_line_draw(Gfx *, void *, s16);
Gfx *impact_ring_draw(Gfx *, void *, s16);
Gfx *shot_tracer_draw(Gfx *, struct ShotTracer *, s16);
Gfx *electric_arc_draw(Gfx *, u8 *, s16);
Gfx *quad_effect_draw(Gfx *, struct QuadDrawState *, s16);
Gfx *beam_effect_draw(Gfx *, struct BeamDrawState *, s16);
Gfx *screen_effect_draw(Gfx *, struct ScreenEffect *, s16);
Gfx *action_marker_draw(Gfx *, struct ActionMarker *, s16);
Gfx *animated_model_effect_draw(Gfx *, struct AnimatedModelEffectDrawState *, s16);
Gfx *expanding_quad_draw(Gfx *, u8 *, s32);
Gfx *tiled_image_effect_draw(Gfx *, struct TiledImageEffect *, s32);
Gfx *decal_draw(Gfx *, struct DecalEffect *, s32);
Gfx *lightning_bolt_draw(Gfx *, struct LightningBoltDrawState *, s16);
Gfx *climb_rope_draw(Gfx *, struct ClimbRope *, s32);
Gfx *holten_rope_draw(Gfx *, struct HoltenRopeEffect *, s16);
extern Gfx gTetherLineSetupDL[];
extern Gfx gTetherLineEndDL[];
extern Gfx gImpactRingSetupDL[];
extern Gfx gImpactRingEndDL[];
extern Gfx gShotTracerSetupDL[];
extern Gfx gElectricArcSetupDL[];
extern Gfx gElectricArcEndDL[];
extern Gfx gGroundShadowSetupDisplayList[];
extern Gfx gSpriteEffectSetupDL[];
extern Gfx gSpriteEffectEndDL[];
extern Gfx gMeshEffectSetupDL[];
extern Gfx gMeshEffectEndDL[];
extern Gfx gQuadEffectStartList[];
extern Gfx gQuadEffectEndList[];
extern Gfx gTrailEffectSetupDL[];
extern Gfx gTrailEffectEndDL[];
extern Gfx gTimedEffectSetupDL[];
extern Gfx gTimedEffectEndDL[];
extern Gfx gScreenEffectSetupDL[];
extern Gfx gScreenEffectEndDL[];
extern Gfx gActionMarkerEndDL[];
extern Gfx gLineEffectSetupDL[];
extern Gfx gAnimatedModelSetupDL[];
extern Gfx gAnimatedModelEndDL[];
extern Gfx gDisplayListEffectSetupDL[];
extern Gfx gDisplayListEffectEndDL[];
extern Gfx gFlatQuadSetupDL[];
extern Gfx gFlatQuadEndDL[];
extern Gfx gExpandingQuadSetupDL[];
extern Gfx gTripleStripSetupDL[];
extern Gfx gParticleSpriteSetupDL[];
extern Gfx gParticleSpriteEndDL[];
extern Gfx gDecalSetupDL[];
extern Gfx gDecalEndDL[];
extern Gfx gTumblingStripDepthSetupDL[];
extern Gfx gTumblingStripOverlaySetupDL[];
extern Gfx gRadialSpikesSetupDL[];
extern Gfx gRadialSpikesEndDL[];
extern Gfx gLightningBoltSetupDL[];
extern Gfx gLightningBoltEndDL[];
extern Gfx gHoltenRopeSetupDL[];
extern Gfx gHoltenRopeEndDL[];

Gfx gUprightSpriteSetupDL[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPClearGeometryMode(G_CULL_BOTH | G_FOG | G_LIGHTING | G_LOD),
    gsSPEndDisplayList(),
};

Gfx gAnimatedStateEndDL[] = {
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPEndDisplayList(),
};

EffectClass gEffectTypes[104] = {
    /* 0 */ {
        (EffectNodeCallback)effect_free, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 1 */ {
        (EffectNodeCallback)effect_move_to_first_list, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 2 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 3 */ {
        (EffectNodeCallback)animated_effect_update, NULL, (EffectDrawCallback)animated_effect_draw, NULL,
        gSpriteDrawSetupDL, NULL, NULL, NULL, NULL, gSpriteDrawEndDL, NULL, NULL, 1,
    },
    /* 4 */ {
        (EffectNodeCallback)expanding_quad_update, NULL, (EffectDrawCallback)expanding_quad_draw, NULL,
        gExpandingQuadSetupDL, (EffectPreDrawCallback)expanding_quad_draw_setup, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 5 */ {
        (EffectNodeCallback)moving_effect_update, NULL, (EffectDrawCallback)moving_effect_draw, NULL,
        gSpriteDrawSetupDL, (EffectPreDrawCallback)moving_effect_draw_setup, NULL, NULL, NULL, gSpriteDrawEndDL,
                             NULL, NULL,
        1,
    },
    /* 6 */ {
        (EffectNodeCallback)radial_spikes_update, NULL, (EffectDrawCallback)radial_spikes_draw, NULL,
        gRadialSpikesSetupDL, NULL, NULL, NULL, NULL, gRadialSpikesEndDL, NULL, NULL, 1,
    },
    /* 7 */ {
        (EffectNodeCallback)radial_sprite_emitter_update, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, 0,
    },
    /* 8 */ {
        (EffectNodeCallback)tumbling_strip_update, NULL, (EffectDrawCallback)tumbling_strip_draw, NULL,
        gTumblingStripDepthSetupDL, (EffectPreDrawCallback)tumbling_strip_draw_setup, NULL, NULL, NULL, NULL, NULL,
                                     NULL, 1,
    },
    /* 9 */ {
        (EffectNodeCallback)tumbling_strip_update_landing, NULL, (EffectDrawCallback)tumbling_strip_draw, NULL,
        gTumblingStripDepthSetupDL, (EffectPreDrawCallback)tumbling_strip_draw_setup, NULL, NULL, NULL, NULL, NULL,
                                     NULL, 1,
    },
    /* 10 */ {
        (EffectNodeCallback)creature_flock_update_member, NULL, (EffectDrawCallback)creature_flock_draw_member, NULL,
        NULL, (EffectPreDrawCallback)creature_flock_draw_setup, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 11 */ {
        (EffectNodeCallback)shot_tracer_update, NULL, (EffectDrawCallback)shot_tracer_draw, NULL,
        gShotTracerSetupDL, NULL, NULL, (EffectEventCallback)shot_tracer_event,
                                         (EffectPostDrawCallback)shot_tracer_post_draw, NULL, NULL,
        NULL, 1,
    },
    /* 12 */ {
        (EffectNodeCallback)tumbling_strip_update, NULL, (EffectDrawCallback)tumbling_strip_draw, NULL,
        gTumblingStripOverlaySetupDL, (EffectPreDrawCallback)tumbling_strip_draw_setup, NULL, NULL,
        (EffectPostDrawCallback)tumbling_strip_restore_view, gSpriteDrawEndDL, NULL, NULL, 1,
    },
    /* 13 */ {
        (EffectNodeCallback)triple_strip_update, NULL, (EffectDrawCallback)triple_strip_draw, NULL,
        gTripleStripSetupDL, (EffectPreDrawCallback)triple_strip_draw_setup, NULL, NULL,
        (EffectPostDrawCallback)triple_strip_restore_identity, NULL, NULL, NULL, 1,
    },
    /* 14 */ {
        (EffectNodeCallback)upright_sprite_update, NULL, (EffectDrawCallback)upright_sprite_draw, NULL,
        gUprightSpriteSetupDL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 15 */ {
        (EffectNodeCallback)decal_update, NULL, (EffectDrawCallback)decal_draw, NULL,
        gDecalSetupDL, NULL, NULL, NULL, NULL, gDecalEndDL, NULL, NULL, 0,
    },
    /* 16 */ {
        (EffectNodeCallback)animated_effect_dispatch_update, NULL, (EffectDrawCallback)animated_effect_draw_state,
         NULL,
        NULL, NULL, NULL, NULL, NULL, gAnimatedStateEndDL, NULL, NULL, 0,
    },
    /* 17 */ {
        (EffectNodeCallback)particle_emitter_update, NULL, NULL, NULL, NULL, NULL,
         particle_emitter_advance_cooldowns, NULL,
        NULL, NULL, NULL, NULL, 0,
    },
    /* 18 */ {
        (EffectNodeCallback)particle_sprite_update, NULL, (EffectDrawCallback)particle_sprite_draw, NULL,
        gParticleSpriteSetupDL, NULL, NULL, NULL, NULL, gParticleSpriteEndDL, NULL, NULL, 1,
    },
    /* 19 */ {
        (EffectNodeCallback)creature_flock_update_takeoff, NULL, (EffectDrawCallback)creature_flock_draw_takeoff, NULL,
        NULL, (EffectPreDrawCallback)creature_flock_draw_setup, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 20 */ {
        (EffectNodeCallback)creature_flock_update_member, NULL, (EffectDrawCallback)creature_flock_draw_member, NULL,
        NULL, (EffectPreDrawCallback)creature_flock_draw_setup, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 21 */ {
        (EffectNodeCallback)creature_update_fade, NULL, (EffectDrawCallback)creature_flock_draw_member, NULL,
        NULL, (EffectPreDrawCallback)creature_flock_draw_setup, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 22 */ {
        (EffectNodeCallback)creature_update_fade, NULL, (EffectDrawCallback)creature_flock_draw_member, NULL,
        NULL, (EffectPreDrawCallback)creature_flock_draw_setup, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 23 */ {
        (EffectNodeCallback)creature_update_fade, NULL, (EffectDrawCallback)creature_flock_draw_member, NULL,
        NULL, (EffectPreDrawCallback)creature_flock_draw_setup, NULL, NULL, NULL, NULL, NULL, NULL, 0,
    },
    /* 24 */ {
        (EffectNodeCallback)creature_update_fade, NULL, (EffectDrawCallback)creature_flock_draw_member, NULL,
        NULL, (EffectPreDrawCallback)creature_flock_draw_setup, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 25 */ {
        (EffectNodeCallback)model_effect_update, NULL, (EffectDrawCallback)model_effect_draw,
        (EffectNodeCallback)model_effect_update_matrix, NULL, NULL, NULL,
         (EffectEventCallback)model_effect_call_event, NULL, NULL,
        (EffectDestroyCallback)model_effect_call_free_later, (EffectDestroyCallback)model_effect_call_free, 1,
    },
    /* 26 */ {
        (EffectNodeCallback)spray_emitter_update, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 27 */ {
        (EffectNodeCallback)quad_effect_update, NULL, (EffectDrawCallback)quad_effect_draw, NULL,
        gQuadEffectStartList, NULL, NULL, (EffectEventCallback)quad_effect_call_event, NULL, gQuadEffectEndList,
        (EffectDestroyCallback)quad_effect_call_free_later, (EffectDestroyCallback)quad_effect_call_free, 1,
    },
    /* 28 */ {
        (EffectNodeCallback)beam_effect_update, NULL, (EffectDrawCallback)beam_effect_draw, NULL,
        gQuadEffectStartList, effect_list_sort_by_texture, NULL, (EffectEventCallback)beam_effect_call_event, NULL,
            gQuadEffectEndList,
        (EffectDestroyCallback)beam_effect_call_free_later, (EffectDestroyCallback)beam_effect_call_free, 1,
    },
    /* 29 */ {
        (EffectNodeCallback)effect_queue_update, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 30 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 31 */ {
        (EffectNodeCallback)actor_trail_emitter_update, NULL, NULL, NULL, NULL, NULL, NULL,
         (EffectEventCallback)actor_trail_emitter_event,
        NULL, NULL, NULL, NULL, -1,
    },
    /* 32 */ {
        (EffectNodeCallback)body_drip_update, NULL, NULL, NULL, NULL, NULL, NULL, body_drip_event,
        NULL, NULL, (EffectDestroyCallback)body_drip_free_later,
        (EffectDestroyCallback)body_drip_free, -1,
    },
    /* 33 */ {
        (EffectNodeCallback)joint_emitter_update, NULL, NULL, NULL, NULL, NULL, NULL,
        (EffectEventCallback)joint_emitter_event, NULL, NULL,
        (EffectDestroyCallback)joint_emitter_free_later, (EffectDestroyCallback)joint_emitter_free, 0,
    },
    /* 34 */ {
        (EffectNodeCallback)trail_effect_update, NULL, (EffectDrawCallback)trail_effect_draw, NULL,
        gTrailEffectSetupDL, NULL, NULL, (EffectEventCallback)trail_effect_call_event, NULL, gTrailEffectEndDL,
        (EffectDestroyCallback)trail_effect_call_free_later, (EffectDestroyCallback)trail_effect_call_free, 1,
    },
    /* 35 */ {
        (EffectNodeCallback)timer_callback_object_update, NULL, (EffectDrawCallback)timed_effect_call_draw, NULL,
        gTimedEffectSetupDL, NULL, NULL, (EffectEventCallback)timed_effect_call_event, NULL, gTimedEffectEndDL,
        (EffectDestroyCallback)timed_effect_call_free_later, (EffectDestroyCallback)timed_effect_call_free, 1,
    },
    /* 36 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 37 */ {
        (EffectNodeCallback)ground_sprite_emitter_update, NULL, NULL, NULL, NULL, NULL, NULL,
        (EffectEventCallback)ground_sprite_emitter_event, NULL, NULL,
        (EffectDestroyCallback)ground_sprite_emitter_free_later, (EffectDestroyCallback)ground_sprite_emitter_free, -1,
    },
    /* 38 */ {
        (EffectNodeCallback)cutscene_attachment_timer_update, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 39 */ {
        (EffectNodeCallback)ground_fire_sweep_update, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 40 */ {
        (EffectNodeCallback)blood_drip_update, NULL, (EffectDrawCallback)blood_drip_draw, NULL,
        NULL, NULL, NULL, (EffectEventCallback)blood_drip_event, NULL, NULL,
        (EffectDestroyCallback)blood_drip_call_free_later, (EffectDestroyCallback)blood_drip_call_free, 0,
    },
    /* 41 */ {
        (EffectNodeCallback)blood_spray_update, NULL, NULL, NULL, NULL, NULL, NULL,
        (EffectEventCallback)blood_spray_event, NULL, NULL,
        (EffectDestroyCallback)blood_spray_call_free_later, (EffectDestroyCallback)blood_spray_call_free, -1,
    },
    /* 42 */ {
        (EffectNodeCallback)blood_trail_update, NULL, NULL, NULL, NULL, NULL, NULL,
        (EffectEventCallback)blood_trail_event, NULL, NULL, NULL, NULL, -1,
    },
    /* 43 */ {
        (EffectNodeCallback)sprite_effect_update, NULL, (EffectDrawCallback)sprite_effect_draw, NULL,
        gSpriteEffectSetupDL, NULL, NULL, (EffectEventCallback)sprite_effect_call_event, NULL, gSpriteEffectEndDL,
        (EffectDestroyCallback)sprite_effect_call_free_later, (EffectDestroyCallback)sprite_effect_call_free, 1,
    },
    /* 44 */ {
        (EffectNodeCallback)line_effect_update, NULL, (EffectDrawCallback)line_effect_draw, NULL,
        gLineEffectSetupDL, NULL, NULL, NULL, NULL, NULL, (EffectDestroyCallback)line_effect_free_later,
        (EffectDestroyCallback)line_effect_free, 1,
    },
    /* 45 */ {
        (EffectNodeCallback)lightning_bolt_update, NULL, (EffectDrawCallback)lightning_bolt_draw, NULL,
        gLightningBoltSetupDL, NULL, NULL, (EffectEventCallback)lightning_bolt_call_event, NULL, gLightningBoltEndDL,
        (EffectDestroyCallback)lightning_bolt_free_later, (EffectDestroyCallback)lightning_bolt_free, 1,
    },
    /* 46 */ {
        (EffectNodeCallback)actor_state_effect_update, NULL, NULL, NULL, NULL, NULL, NULL,
        (EffectEventCallback)actor_state_effect_event, NULL, NULL,
        (EffectDestroyCallback)actor_state_effect_free_later, (EffectDestroyCallback)actor_state_effect_free, -1,
    },
    /* 47 */ {
        NULL, (EffectNodeCallback)climb_rope_update, (EffectDrawCallback)climb_rope_draw, NULL,
        NULL, NULL, NULL, climb_rope_event, NULL, NULL, NULL, NULL, 1,
    },
    /* 48 */ {
        NULL, (EffectNodeCallback)rope_rider_update, NULL, NULL, NULL, NULL, NULL,
        (EffectEventCallback)rope_rider_event, NULL, NULL, NULL, NULL, -1,
    },
    /* 49 */ {
        (EffectNodeCallback)impact_ring_update, NULL, (EffectDrawCallback)impact_ring_draw, NULL,
        gImpactRingSetupDL, NULL, NULL, NULL, NULL, gImpactRingEndDL, NULL, NULL, 1,
    },
    /* 50 */ {
        (EffectNodeCallback)actor_velocity_effect_update, NULL, NULL, NULL, NULL, NULL, NULL,
        (EffectEventCallback)actor_velocity_effect_event, NULL, NULL,
        (EffectDestroyCallback)actor_velocity_effect_free_later, (EffectDestroyCallback)actor_velocity_effect_free, -1,
    },
    /* 51 */ {
        (EffectNodeCallback)holten_rope_update, NULL, (EffectDrawCallback)holten_rope_draw, NULL,
        gHoltenRopeSetupDL, NULL, NULL, (EffectEventCallback)holten_rope_call_event, NULL, gHoltenRopeEndDL,
        (EffectDestroyCallback)holten_rope_free_later, (EffectDestroyCallback)holten_rope_free, 1,
    },
    /* 52 */ {
        (EffectNodeCallback)colour_framebuffer_update, NULL, NULL, NULL, NULL, NULL, NULL,
        (EffectEventCallback)colour_framebuffer_event, NULL, NULL, NULL, NULL, -1,
    },
    /* 53 */ {
        (EffectNodeCallback)light_effect_update, NULL, NULL, NULL, NULL, NULL, NULL,
        (EffectEventCallback)light_effect_call_event, NULL, NULL,
        (EffectDestroyCallback)light_effect_call_free_later, (EffectDestroyCallback)light_effect_call_free, -1,
    },
    /* 54 */ {
        (EffectNodeCallback)animated_model_effect_update, NULL, (EffectDrawCallback)animated_model_effect_draw, NULL,
        gAnimatedModelSetupDL, NULL, NULL, (EffectEventCallback)animated_model_effect_event, NULL, gAnimatedModelEndDL,
        (EffectDestroyCallback)animated_model_effect_free_later, (EffectDestroyCallback)animated_model_effect_free, 1,
    },
    /* 55 */ {
        (EffectNodeCallback)display_list_effect_update, NULL, (EffectDrawCallback)display_list_effect_draw, NULL,
        gDisplayListEffectSetupDL, NULL, NULL, (EffectEventCallback)display_list_effect_event, NULL,
            gDisplayListEffectEndDL,
        (EffectDestroyCallback)display_list_effect_free_later, (EffectDestroyCallback)display_list_effect_free, 1,
    },
    /* 56 */ {
        (EffectNodeCallback)mesh_effect_update, NULL, (EffectDrawCallback)mesh_effect_draw, NULL,
        gMeshEffectSetupDL, NULL, NULL, mesh_effect_event, NULL, gMeshEffectEndDL,
        (EffectDestroyCallback)mesh_effect_call_free_later, (EffectDestroyCallback)mesh_effect_call_free, 1,
    },
    /* 57 */ {
        (EffectNodeCallback)camera_shake_effect_update, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 58 */ {
        (EffectNodeCallback)swarm_update, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        (EffectDestroyCallback)swarm_destroy, (EffectDestroyCallback)swarm_destroy, 0,
    },
    /* 59 */ {
        (EffectNodeCallback)moving_effect_update, NULL, (EffectDrawCallback)swarm_draw_member, NULL,
        gSpriteDrawSetupDL, (EffectPreDrawCallback)moving_effect_draw_setup, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 60 */ {
        (EffectNodeCallback)scrolling_overlay_update, NULL, (EffectDrawCallback)scrolling_overlay_draw, NULL,
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 0,
    },
    /* 61 */ {
        (EffectNodeCallback)listed_particle_update, NULL, NULL, NULL, NULL, NULL, NULL, listed_particle_event,
        NULL, NULL, (EffectDestroyCallback)listed_particle_free_later,
        (EffectDestroyCallback)listed_particle_free, -1,
    },
    /* 62 */ {
        (EffectNodeCallback)particle_list_update, NULL, NULL, NULL, NULL, NULL, NULL, particle_list_event,
        NULL, NULL, (EffectDestroyCallback)particle_list_free_later,
        (EffectDestroyCallback)particle_list_free, -1,
    },
    /* 63 */ {
        (EffectNodeCallback)rumble_effect_update, NULL, NULL, NULL, NULL, NULL, NULL,
        (EffectEventCallback)rumble_effect_event, NULL, NULL,
        (EffectDestroyCallback)rumble_effect_free_later, (EffectDestroyCallback)rumble_effect_free, -1,
    },
    /* 64 */ {
        (EffectNodeCallback)electric_arc_update, NULL, (EffectDrawCallback)electric_arc_draw, NULL,
        gElectricArcSetupDL, NULL, NULL, (EffectEventCallback)electric_arc_call_event, NULL, gElectricArcEndDL,
        (EffectDestroyCallback)electric_arc_free_later, (EffectDestroyCallback)electric_arc_free, 1,
    },
    /* 65 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 66 */ {
        (EffectNodeCallback)moving_effect_update, NULL, (EffectDrawCallback)moving_effect_draw, NULL,
        gSpriteDrawSetupDL, (EffectPreDrawCallback)moving_effect_draw_setup, NULL, NULL, NULL, gSpriteDrawEndDL,
                             NULL, NULL,
        1,
    },
    /* 67 */ {
        (EffectNodeCallback)decal_update, NULL, (EffectDrawCallback)decal_draw, NULL,
        gDecalSetupDL, NULL, NULL, NULL, NULL, gDecalEndDL, NULL, NULL, 0,
    },
    /* 68 */ {
        (EffectNodeCallback)creature_flock_update_member, NULL, (EffectDrawCallback)creature_flock_draw_member, NULL,
        NULL, (EffectPreDrawCallback)creature_flock_draw_setup, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 69 */ {
        (EffectNodeCallback)creature_flock_update_member, NULL, (EffectDrawCallback)creature_flock_draw_member, NULL,
        NULL, (EffectPreDrawCallback)creature_flock_draw_setup, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 70 */ {
        (EffectNodeCallback)tether_line_update, NULL, (EffectDrawCallback)tether_line_draw, NULL,
        gTetherLineSetupDL, NULL, NULL, (EffectEventCallback)tether_line_call_event, NULL, gTetherLineEndDL,
        (EffectDestroyCallback)tether_line_call_free_later, (EffectDestroyCallback)tether_line_call_free, 1,
    },
    /* 71 */ {
        (EffectNodeCallback)sprite_effect_update, NULL, (EffectDrawCallback)sprite_effect_draw, NULL,
        gSpriteEffectSetupDL, NULL, NULL, (EffectEventCallback)sprite_effect_call_event, NULL, gSpriteEffectEndDL,
        (EffectDestroyCallback)sprite_effect_call_free_later, (EffectDestroyCallback)sprite_effect_call_free, 1,
    },
    /* 72 */ {
        (EffectNodeCallback)model_effect_update, NULL, (EffectDrawCallback)model_effect_draw,
        (EffectNodeCallback)model_effect_update_matrix, NULL, NULL, NULL,
         (EffectEventCallback)model_effect_call_event, NULL, NULL,
        (EffectDestroyCallback)model_effect_call_free_later, (EffectDestroyCallback)model_effect_call_free, 1,
    },
    /* 73 */ {
        (EffectNodeCallback)beam_effect_update, NULL, (EffectDrawCallback)beam_effect_draw, NULL,
        gQuadEffectStartList, NULL, NULL, (EffectEventCallback)beam_effect_call_event, NULL, gQuadEffectEndList,
        (EffectDestroyCallback)beam_effect_call_free_later, (EffectDestroyCallback)beam_effect_call_free, 1,
    },
    /* 74 */ {
        (EffectNodeCallback)quad_effect_update, NULL, (EffectDrawCallback)quad_effect_draw, NULL,
        gQuadEffectStartList, NULL, NULL, (EffectEventCallback)quad_effect_call_event, NULL, gQuadEffectEndList,
        (EffectDestroyCallback)quad_effect_call_free_later, (EffectDestroyCallback)quad_effect_call_free, 1,
    },
    /* 75 */ {
        (EffectNodeCallback)ground_shadow_update, NULL, (EffectDrawCallback)ground_shadow_draw, NULL,
        gGroundShadowSetupDisplayList, NULL, NULL, NULL, (EffectPostDrawCallback)ground_shadow_restore_matrix,
            NULL, NULL, NULL, 1,
    },
    /* 76 */ {
        (EffectNodeCallback)animated_model_effect_update, NULL, (EffectDrawCallback)animated_model_effect_draw, NULL,
        gAnimatedModelSetupDL, NULL, NULL, (EffectEventCallback)animated_model_effect_event, NULL, gAnimatedModelEndDL,
        (EffectDestroyCallback)animated_model_effect_free_later, (EffectDestroyCallback)animated_model_effect_free, 1,
    },
    /* 77 */ {
        (EffectNodeCallback)trail_effect_update, NULL, (EffectDrawCallback)trail_effect_draw, NULL,
        gTrailEffectSetupDL, NULL, NULL, (EffectEventCallback)trail_effect_call_event, NULL, gTrailEffectEndDL,
        (EffectDestroyCallback)trail_effect_call_free_later, (EffectDestroyCallback)trail_effect_call_free, 1,
    },
    /* 78 */ {
        NULL, (EffectNodeCallback)climb_rope_update, (EffectDrawCallback)climb_rope_draw, NULL,
        NULL, NULL, NULL, climb_rope_event, NULL, NULL, NULL, NULL, 1,
    },
    /* 79 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 80 */ {
        (EffectNodeCallback)action_marker_update, NULL, (EffectDrawCallback)action_marker_draw, NULL,
        NULL, NULL, NULL, (EffectEventCallback)action_marker_event, NULL, gActionMarkerEndDL,
        (EffectDestroyCallback)action_marker_free, (EffectDestroyCallback)action_marker_free, 0,
    },
    /* 81 */ {
        (EffectNodeCallback)text_box_update, NULL, (EffectDrawCallback)text_box_draw, NULL,
        gSpriteDrawSetupDL, NULL, NULL, NULL, NULL, gSpriteDrawEndDL, NULL, NULL, -1,
    },
    /* 82 */ {
        (EffectNodeCallback)sprite_effect_update, NULL, (EffectDrawCallback)sprite_effect_draw, NULL,
        gSpriteEffectSetupDL, NULL, NULL, (EffectEventCallback)sprite_effect_call_event, NULL, gSpriteEffectEndDL,
        (EffectDestroyCallback)sprite_effect_call_free_later, (EffectDestroyCallback)sprite_effect_call_free, 1,
    },
    /* 83 */ {
        (EffectNodeCallback)line_effect_update, NULL, (EffectDrawCallback)line_effect_draw, NULL,
        gLineEffectSetupDL, NULL, NULL, NULL, NULL, NULL, (EffectDestroyCallback)line_effect_free_later,
        (EffectDestroyCallback)line_effect_free, 1,
    },
    /* 84 */ {
        (EffectNodeCallback)mesh_effect_update, NULL, (EffectDrawCallback)mesh_effect_draw, NULL,
        gMeshEffectSetupDL, NULL, NULL, mesh_effect_event, NULL, gMeshEffectEndDL,
        (EffectDestroyCallback)mesh_effect_call_free_later, (EffectDestroyCallback)mesh_effect_call_free, 1,
    },
    /* 85 */ {
        (EffectNodeCallback)display_list_effect_update, NULL, (EffectDrawCallback)display_list_effect_draw, NULL,
        gDisplayListEffectSetupDL, NULL, NULL, (EffectEventCallback)display_list_effect_event, NULL,
            gDisplayListEffectEndDL,
        (EffectDestroyCallback)display_list_effect_free_later, (EffectDestroyCallback)display_list_effect_free, 1,
    },
    /* 86 */ {
        (EffectNodeCallback)beam_effect_update, NULL, (EffectDrawCallback)beam_effect_draw, NULL,
        gQuadEffectStartList, effect_list_sort_by_texture, NULL, (EffectEventCallback)beam_effect_call_event, NULL,
            gQuadEffectEndList,
        (EffectDestroyCallback)beam_effect_call_free_later, (EffectDestroyCallback)beam_effect_call_free, 1,
    },
    /* 87 */ {
        (EffectNodeCallback)screen_effect_update, NULL, (EffectDrawCallback)screen_effect_draw, NULL,
        gScreenEffectSetupDL, NULL, NULL, (EffectEventCallback)screen_effect_call_event, NULL, gScreenEffectEndDL,
                                           NULL,
        NULL, 1,
    },
    /* 88 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 89 */ {
        (EffectNodeCallback)tumbling_strip_update, NULL, (EffectDrawCallback)tumbling_strip_draw, NULL,
        gTumblingStripOverlaySetupDL, (EffectPreDrawCallback)tumbling_strip_draw_setup, NULL, NULL,
        (EffectPostDrawCallback)tumbling_strip_restore_view, NULL, NULL, NULL, 1,
    },
    /* 90 */ {
        (EffectNodeCallback)framebuffer_pulse_update, NULL, (EffectDrawCallback)framebuffer_pulse_draw, NULL,
        gSpriteDrawSetupDL, NULL, NULL, (EffectEventCallback)framebuffer_pulse_event, NULL, gSpriteDrawEndDL, NULL,
        NULL, 1,
    },
    /* 91 */ {
        (EffectNodeCallback)animated_model_effect_update, NULL, (EffectDrawCallback)animated_model_effect_draw, NULL,
        gAnimatedModelSetupDL, NULL, NULL, (EffectEventCallback)animated_model_effect_event, NULL, gAnimatedModelEndDL,
        (EffectDestroyCallback)animated_model_effect_free_later, (EffectDestroyCallback)animated_model_effect_free, 1,
    },
    /* 92 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 93 */ {
        (EffectNodeCallback)screen_effect_update, NULL, (EffectDrawCallback)screen_effect_draw, NULL,
        gScreenEffectSetupDL, NULL, NULL, (EffectEventCallback)screen_effect_call_event, NULL, gScreenEffectEndDL,
                                           NULL,
        NULL, 1,
    },
    /* 94 */ {
        (EffectNodeCallback)tiled_image_effect_update, NULL, (EffectDrawCallback)tiled_image_effect_draw, NULL,
        gSpriteDrawSetupDL, (EffectPreDrawCallback)moving_effect_draw_setup, NULL, NULL, NULL, gSpriteDrawEndDL,
                             NULL, NULL,
        1,
    },
    /* 95 */ {
        (EffectNodeCallback)timer_callback_object_update, NULL, (EffectDrawCallback)timed_effect_call_draw, NULL,
        gTimedEffectSetupDL, NULL, NULL, (EffectEventCallback)timed_effect_call_event, NULL, gTimedEffectEndDL,
        (EffectDestroyCallback)timed_effect_call_free_later, (EffectDestroyCallback)timed_effect_call_free, 1,
    },
    /* 96 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 97 */ {
        (EffectNodeCallback)flat_quad_effect_update, NULL, (EffectDrawCallback)flat_quad_effect_draw, NULL,
        gFlatQuadSetupDL, NULL, NULL, NULL, NULL, gFlatQuadEndDL, NULL, NULL, 1,
    },
    /* 98 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 99 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 100 */ {
        NULL, (EffectNodeCallback)impact_camera_effect_update, (EffectDrawCallback)impact_camera_effect_draw, NULL,
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 101 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 102 */ {
        (EffectNodeCallback)particle_emitter_update, NULL, NULL, NULL, NULL, NULL,
         particle_emitter_advance_cooldowns, NULL,
        NULL, NULL, NULL, NULL, 0,
    },
    /* 103 */ {
        (EffectNodeCallback)particle_sprite_update, NULL, (EffectDrawCallback)particle_sprite_draw, NULL,
        gParticleSpriteSetupDL, NULL, NULL, NULL, NULL, gParticleSpriteEndDL, NULL, NULL, 1,
    },
};
void (*gMovingEffectUpdateCallbacks[22])(void) = {
    (EffectCallback)radial_sprite_update,
    (EffectCallback)rain_update_drop,
    (EffectCallback)moving_effect_fade_after_delay,
    NULL, NULL,
    (EffectCallback)ground_puff_update,
    (EffectCallback)swarm_update_member,
    (EffectCallback)moving_effect_check_ground_splash,
    NULL,
    (EffectCallback)puff_update,
    (EffectCallback)upright_sprite_fall_and_stretch,
    (EffectCallback)death_drip_burst_grow,
    (EffectCallback)boiler_stream_drop_shrink,
    (EffectCallback)shot_impact_sprite_update,
    (EffectCallback)rain_update_splash_alpha,
    (EffectCallback)drip_sprite_update,
    (EffectCallback)spark_update_outward,
    (EffectCallback)spark_update_scattered,
    (EffectCallback)spark_begin_fall,
    (EffectCallback)spark_update_fall,
    (EffectCallback)moving_spark_begin_fade,
    (EffectCallback)moving_spark_continue_fade,
};
void (*gAnimatedEffectUpdateCallbacks[])(void) = {
    NULL, NULL,
    (EffectCallback)model_fragment_update,
    (EffectCallback)ground_splash_emit_decal,
    (EffectCallback)barn_overlay_scroll_s,
    (EffectCallback)barn_overlay_update_row,
    (EffectCallback)tiled_image_grow_axes,
    (EffectCallback)tiled_image_slide,
    (EffectCallback)barn_overlay_move_banner,
    (EffectCallback)tiled_image_scale_and_fade,
    (EffectCallback)tiled_image_fade,
};

TextureSource *gEffectTextureSources[] = {
    &gPuffTexture, &gEffectBrownFragmentBurstTexture,
    &gEffectWhiteGlintTexture, &gEffectBrownChipTexture,
    &gPullStreamDropTexture, &gAirBubbleTexture,
    &gSwarmLargeProjectionTexture, &gSwarmMediumProjectionTexture,
    &gSwarmNonnegativeSideTexture, &gSwarmNegativeSideTexture,
    &gPuffTexture, &gEffectChestnutSpriteTexture,
    &gEffectSpinningStarSpriteTexture, &gPuffTexture,
    NULL, &gEffectBlueArcSpriteTexture,
    &gBlueEnvMovingTexture, &gRainDropTexture,
    &gSplashSpriteTexture, &gRadialSpriteDecalTexture,
    &gEffectDarkBlueDropTexture, &gEffectAmberOrbTexture,
    &gEffectLightBlueOrbTexture, &gEffectBrownOrbTexture,
    &gEffectAmberRingTexture, &gEffectYellowOrbTexture,
    &gEffectBlackSpriteMaskTexture, &gEffectWhiteSparkleTexture,
    NULL, NULL,
    NULL, NULL,
    &gEffectGoldDropsTexture, &gEffectGoldDropPairTexture,
    &gEffectGoldDropStreaksTexture, &gEffectOrangeBeamTexture,
    &gEffectGoldSplashTexture, &gEffectGoldVerticalDropTexture,
    &gEffectPaleSplash38Texture, &gEffectOrangeHorizontalDropTexture,
    &gEffectSilverRedSplashTexture, &gEffectRedVerticalDropTexture,
    &gEffectImpactSparksTexture, &gEffectGreenSpeckleTexture,
    &gEffectBrownSpeckleTexture, &gEffectMulticolorPuffTexture,
    &gEffectPaleSplash46Texture, &gFlameJetParticleTexture,
    &gEffectSilverDrops48Texture, &gEffectSilverDrops49Texture,
    &gDeathDripBurstTexture, &gEffectYellowVerticalDropTexture,
    &gShotImpactKind8Texture, &gEffectGreenVerticalDropTexture,
    &gEffectRedCrosshairTexture, &gEffectGoldPointedMarkTexture,
    &gEffectGoldRoundMarkTexture, &gShotImpactKind17Texture,
    &gEffectBrownPointedMarkTexture, &gEffectBrownRoundMarkTexture,
    &gShotImpactSharedTexture, &gShotImpactDefaultTexture,
    &gEffectBluePointedMarkTexture, &gEffectBrownStarMarkTexture,
    &gEffectSoftDiscTexture, &gEffectWideSilhouetteTexture,
    &gEffectTallSilhouetteTexture, &gEffectRedBeamTexture,
    &gEffectBlueBeamTexture, &gDripSpriteTexture,
};
void (*gEffectFrameCallbacks[])(void) = {
    camera_shake_effect_clear_offsets,
    actor_velocity_effect_reset_frame,
    effect_frame_noop,
};
