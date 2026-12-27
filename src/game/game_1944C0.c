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


struct Game15D730ColorState;

Gfx *func_15130A9C(Gfx *, struct Game15D730ColorState *, s16);
Gfx *text_box_draw(Gfx *, TextBoxEffect *, s16);

typedef void (*Game1944C0NodeCallback)(EffectLink *);
typedef s32 (*Game1944C0DrawCallback)(s32, EffectLink *, s16);
typedef s32 (*Game1944C0PreCallback)(s32, s32, s32, s16);
typedef void (*Game1944C0InitCallback)(void);
typedef void (*Game1944C0EventCallback)(void *, void *, u8);
typedef s32 (*Game1944C0PostCallback)(s32, s32, s16);
typedef void (*Game1944C0DestroyCallback)(u8 *);

/* One object type: the class table gEffectTypes has one record per type. */
typedef struct Game1944C0Class {
    Game1944C0NodeCallback callback0;   /* 0x00 */
    Game1944C0NodeCallback callback1;   /* 0x04 */
    Game1944C0DrawCallback draw;        /* 0x08 */
    Game1944C0NodeCallback update;      /* 0x0C */
    Gfx *startList;                     /* 0x10 */
    Game1944C0PreCallback pre;          /* 0x14 */
    Game1944C0InitCallback init;        /* 0x18 */
    Game1944C0EventCallback event;      /* 0x1C */
    Game1944C0PostCallback post;        /* 0x20 */
    Gfx *endList;                       /* 0x24 */
    Game1944C0DestroyCallback destroy;  /* 0x28 */
    Game1944C0DestroyCallback release;  /* 0x2C */
    s8 mode;                            /* 0x30 */
} Game1944C0Class;

extern Game1944C0Class gEffectTypes[];

void effect_call_init_callbacks(void) {
    Game1944C0Class *var_s0;
    Game1944C0Class *end;
    void (*func)(void);
    s32 pad;

    var_s0 = gEffectTypes;
    end = (Game1944C0Class *)((u32)var_s0 + 101 * sizeof(Game1944C0Class));
    pad = 0;
loop:
    func = var_s0->init;
    if (func != 0) {
        func();
    }
    var_s0++;
    pad ^= 0;
    if ((u32)var_s0 < (u32)end) {
        goto loop;
    }
}

void func_1516706C(void) {
    void (**var_s0)(void);
    void (**var_s1)(void);
    void (*temp_v0)(void);

    var_s1 = (var_s0 = D_8008CB64, &D_8008CB64[3]);
    do {
        temp_v0 = *var_s0;
        if (temp_v0 != 0) {
            temp_v0();
        }
        var_s0++;
    } while (var_s0 != var_s1);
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
void func_151671E8(void) {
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
        D_800DD1D0[0] = sinf(angle);
        D_800DD1D0[1] = cosf(angle);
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
void func_15168F84(s32, s32 *, s32 *);

s32 effect_draw_layer(s32 arg0, s32 arg1, s16 arg2, s32 arg3) {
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
    func_15168F84(arg1, &start, &end);
    for (column = start; column < end; column++) {
        if (gEffectTypes[column].draw != NULL) {
            head = &gEffectLists[arg3][column];
            if (*head != NULL) {
                gLastActivity = (column & 0xFFFFFF) | 0x07000000;
                overflowed = 0;
                if (gEffectTypes[column].mode == 0) {
                    mark0 = arg0;
                }
                if (gEffectTypes[column].mode == 1) {
                    mark1 = arg0;
                }
                D_800D2DAB = 0;
                D_800DD228 = NULL;
                D_800DD220 = 0;
                D_800DD224 = 2;
                D_800DD1B0 = -1;
                D_800DD1B4 = -1;
                D_800DD1B8 = -1;
                D_800DD1BC = 0;
                D_800DD1BE = 0;
                D_800DD1C0 = D_800DD1C2 = D_800DD1C4 = D_800DD1C6 = -1;
                D_800DD1C8 = D_800DD1CA = D_800DD1CC = D_800DD1CE = -1;
                D_800DD1F8 = 0;
                gRenderGeometryModeSet = 0;
                gRenderGeometryModeCleared = 0;
                D_800DD204 = -1;
                D_800DD206 = -1;
                D_800DD208 = -1;
                D_800DD20C = -1;
                D_800DD210 = -1;
                D_800DD214 = 0;
                gRenderOtherModeHigh = 0;
                gRenderOtherModeLow = 0;
                if (gEffectTypes[column].startList != 0) {
                    { Game74F8Command *command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xDE000000; command->w1 = (u32)gEffectTypes[column].startList; }
                }
                if (gEffectTypes[column].pre != NULL) {
                    arg0 = gEffectTypes[column].pre(arg0, column, arg3, arg2);
                }
                { Game74F8Command *command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xD9FDFFFF; command->w1 = 0; }
                node = *head;
                if (gEffectTypes[column].mode == 1) {
                    gEffectWalkDepth++;
                    while (node != NULL) {
                        gEffectWalkNext[gEffectWalkDepth] = node->next;
                        prev = arg0;
                        arg0 = gEffectTypes[column].draw(arg0, node, arg2);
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
                        arg0 = gEffectTypes[column].draw(arg0, node, arg2);
                        node = gEffectWalkNext[gEffectWalkDepth];
                    }
                    gEffectWalkDepth--;
                }
                if (gEffectTypes[column].endList != 0) {
                    { Game74F8Command *command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xDE000000; command->w1 = (u32)gEffectTypes[column].endList; }
                }
                if (gEffectTypes[column].post != NULL) {
                    arg0 = gEffectTypes[column].post(arg0, column, arg2);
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
typedef struct Game1944C0AllocatedEffect {
    EffectLink link;
    u8 field_C;
} Game1944C0AllocatedEffect;

Game1944C0AllocatedEffect *memory_alloc_block(s32, s32, s32, s32, u8);
void effect_link(void *, s32);

void *effect_create(s32 arg0, s32 group, s32 arg2, s32 arg3, u8 arg4, u8 arg5) {
    Game1944C0AllocatedEffect *effect;
    Game1944C0AllocatedEffect *sp24;
    Game1944C0AllocatedEffect *result;

    effect = memory_alloc_block(arg2, 1, arg3, 0, arg5);
    result = effect;
    if (effect != 0) {
        effect->link.group = group;
        sp24 = effect;
        effect_link(result, arg0);
        result = sp24;
        result->field_C = arg4;
    }
    return result;
}

typedef struct Game1944C0Effect28 {
    u8 pad0[0x10];
    u8 payload[0x18];
} Game1944C0Effect28;

void bcopy(void *, void *, s32);

void func_15167AD8(void *arg0, u8 arg1, s32 group) {
    Game1944C0Effect28 *effect;

    effect = effect_create(3, group, sizeof(*effect), 0, arg1, 1);
    if (effect != 0) {
        bcopy(arg0, effect->payload, sizeof(effect->payload));
        effect->payload[0x13] = 0xFF;
    }
}
typedef void (*Game1944C0EffectCallback)(void);

void func_15167B44(void *arg0) {
    Game1944C0AnimatedEffect *effect = arg0;

    if (effect->callback != 0) {
        ((void (*)(void *))D_8008CA20[effect->callback])(effect);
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

/* The definition in game_16EE20.c takes the texture record as s32. A pointer here matches the 0x10 field that func_15168118
 * passes; with an s32 parameter and a cast at the call that function scores 2164. */
s32 render_load_texture(s32, TextureSource *, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);
struct GameC2350Command;
struct GameC2350Command *func_15095760(struct GameC2350Command *, s16 *);

void func_15167C58(s32 arg0, Game1944C0RenderInput *arg1, s32 arg2) {
    Game1944C0DrawParams vals;
    TextureSource *source;
    s16 frame;
    s32 value;
    void *object;
    s32 mode;
    u32 texture;

    // RULE-EXCEPTION: dead image lookup (ruling of 2026-12-26): nothing reads texture, so the compiler deletes the
    // lookup. func_15168118 runs the same lookup before the same call. Without it every temporary from 0x15167C6C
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
    func_15095760(object, vals.pos);
}
/* Call context: bcopy: unique active project prototype */

void *func_15167D84(void *arg0, s32 arg1, s32 arg2, s8 endCallback, u8 arg4, s32 group) {
    Game1944C0MovingEffect *v0 = effect_create(arg1 == 0 ? 5 : 0x42, group, arg2 + sizeof(Game1944C0MovingEffect), 0, arg4, 1);

    if (v0 == 0) {
        return v0;
    }
    bcopy(arg0, &v0->source, 0x38);
    v0->endCallback = endCallback;
    return v0;
}

void func_15167E0C(Game1944C0MovingEffect *arg0) {
    s32 y;
    u8 expired;
    s32 x;
    s32 z;
    s32 maximum;
    s32 speed;
    s32 flags;
    Game1944C0EffectCallback callback;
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
        callback = D_8008C9C8[arg0->callback];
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
        // RULE-EXCEPTION: in-place truncation (all three axes), as in the matched func_1516D678/func_1516F864; storing the sums directly scores 810 (the y sum accumulates into $v0, addu $v0,$v0,$a1, instead of the temp of 0x15167F14 addu $t2,$v0,$a1)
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
        if (arg0->endCallback != -1) D_8008CA20[arg0->endCallback]();
        effect_destroy(arg0);
    }
}
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void *func_15168118(void *gdl, Game1944C0MovingEffect *arg1, s16 arg2) {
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
    // overwrites this one. The index follows the signed frame shift at 0x151681AC, as in func_15167C58.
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
    } else if (arg1->source == &D_800907FC) {
        envRed = 0x80;
        envGreen = 0x80;
        envBlue = 0xFF;
    } else if (arg1->source == &D_8009053C) {
        envRed = 0xFF;
        envGreen = 0xFF;
        envBlue = 0xFF;
    } else {
        envRed = 0;
        envGreen = 0;
        envBlue = 0;
    }
    gdl = render_set_env_color(gdl, envRed, envGreen, envBlue, 0, &changed);
    return func_15095760(gdl, params.pos);
}

void func_1516865C(Game1944C0SpritePacket *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    TextureSource **table;
    s32 index;
    s32 vertex;
    s16 value0;
    s16 value1;
    s16 value2;
    s16 value3;
    s16 temp;

    table = D_8008CA4C;
    value0 = 0x2000;
    value2 = (s16)((table[arg0->texture]->height + 0x100) << 5);
    value1 = 0x2000;
    value3 = (s16)((table[arg0->texture]->width + 0x100) << 5);
    for (index = 0; index < 2; index++) {
        for (vertex = 0; vertex < 4; vertex++) {
            arg0->vertices[index][vertex].v.flag = 0;
            arg0->vertices[index][vertex].v.cn[0] = arg1;
            arg0->vertices[index][vertex].v.cn[1] = arg2;
            arg0->vertices[index][vertex].v.cn[2] = arg3;
            arg0->vertices[index][vertex].v.cn[3] = arg4;
        }
    }
    if (arg0->flags & 0x80) {
        value2 = 0x2000;
        value0 = (s16)((table[arg0->texture]->height + 0x100) << 5);
    }
    if (arg0->flags & 0x100) {
        value3 = 0x2000;
        value1 = (s16)((table[arg0->texture]->width + 0x100) << 5);
    }
    arg0->vertices[1][2].v.tc[0] = value1;
    arg0->vertices[1][3].v.tc[1] = value0;
    arg0->vertices[1][3].v.tc[0] = value3;
    temp = arg0->vertices[1][2].v.tc[0];
    arg0->vertices[0][2].v.tc[0] = temp;
    arg0->vertices[1][1].v.tc[0] = temp;
    arg0->vertices[0][1].v.tc[0] = temp;
    arg0->vertices[1][1].v.tc[1] = value2;
    arg0->frame = 0;
    temp = arg0->vertices[1][3].v.tc[1];
    arg0->vertices[0][3].v.tc[1] = temp;
    arg0->vertices[1][2].v.tc[1] = temp;
    arg0->vertices[0][2].v.tc[1] = temp;
    arg0->unk_9C = 0;
    arg0->unk_9E = 0;
    temp = arg0->vertices[1][3].v.tc[0];
    arg0->vertices[0][3].v.tc[0] = temp;
    arg0->vertices[1][0].v.tc[0] = temp;
    arg0->vertices[0][0].v.tc[0] = temp;
    temp = arg0->vertices[1][1].v.tc[1];
    arg0->vertices[0][1].v.tc[1] = temp;
    arg0->vertices[1][0].v.tc[1] = temp;
    arg0->vertices[0][0].v.tc[1] = temp;
}
typedef struct Game1944C0EffectB8 {
    u8 pad0[0x10];
    u8 payload[0xA8];
} Game1944C0EffectB8;

Game1944C0EffectB8 *func_15168800(void *arg0, u8 arg1, s32 group) {
    Game1944C0EffectB8 *effect;
    Game1944C0EffectB8 *sp24;

    effect = effect_create(0xE, group, sizeof(*effect), 1, arg1, 1);
    if (effect == 0) {
        return 0;
    }
    sp24 = effect;
    bcopy(arg0, effect->payload, sizeof(effect->payload));
    return sp24;
}
typedef struct Game168870State {
    u8 pad00[0x98];
    s16 progress;
    s16 speed;
    u8 pad9C[0xC];
    u16 flags;
    u8 padAA[6];
    u8 descriptor;
    u8 padB1;
    s8 callback;
} Game168870State;

void func_15168870(Game168870State *arg0) {
    s32 speed;
    s32 maximum;
    s32 flags;
    void (*callback)(void);

    speed = arg0->speed;
    if (speed != 0) {
        flags = D_8008CA4C[arg0->descriptor]->frames;
        maximum = (flags << 8) - 1;
        arg0->progress = arg0->progress + speed * gFrameTicks;
        if (maximum < arg0->progress) {
            if (arg0->flags & 0x40) {
                arg0->progress = maximum - (arg0->progress % maximum);
                arg0->speed = -speed;
            } else if (arg0->flags & 4) {
                arg0->progress = -1;
            } else {
                do {
                    arg0->progress = arg0->progress - maximum;
                } while (maximum < arg0->progress);
            }
        } else if (arg0->progress < 0) {
            if (arg0->flags & 0x40) {
                arg0->progress = -arg0->progress % maximum;
                arg0->speed = -speed;
            } else if (arg0->flags & 4) {
                arg0->progress = -1;
            } else {
                do {
                    arg0->progress = arg0->progress + maximum;
                } while (arg0->progress < 0);
            }
        }
    }
    if (arg0->callback != -1) {
        callback = D_8008C9C8[arg0->callback];
        if (callback != 0) {
            callback();
        }
    }
    if (arg0->progress == -1) {
        effect_destroy((u8 *)arg0);
    }
}
void func_15168A2C(void *arg0) {
    effect_move_to_list(arg0, 0);
}
void effect_unlink(void *arg0);

void effect_link(void *arg0, s32 arg1) {
    EffectLink **temp_v1;
    EffectLink *node;
    s32 group;

    node = arg0;
    group = node->group;
    temp_v1 = &gEffectLists[group][arg1];
    node->next = *temp_v1;
    if (node->next != 0) {
        node->next->prev = node;
    }
    node->type = arg1;
    node->prev = 0;
    *temp_v1 = node;
}
void effect_unlink(void *arg0) {
    u8 row;
    u8 column;
    EffectLink **head;
    EffectLink *next;
    EffectLink *node;

    node = arg0;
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
void effect_move_to_list(void *arg0, s32 arg1) {
    effect_unlink(arg0);
    effect_link(arg0, arg1);
}
/* Update callback that counts down the low half of unk_14, then subtracts the high half from alpha on every call. */
void func_15168B44(Game1944C0MovingEffect *arg0) {
    u16 calls;

    calls = arg0->unk_14 & 0xFFFF;
    if (calls != 0) {
        calls--;
        arg0->lifetime = 30;
        arg0->unk_14 &= 0xFFFF0000;
        arg0->unk_14 |= calls;
    } else {
        u16 step = arg0->unk_14 >> 16;

        if (step < arg0->alpha) {
            arg0->alpha -= step;
            arg0->lifetime = 30;
        } else {
            arg0->lifetime = 0;
        }
    }
}

typedef struct Game1944C0RenderState {
    u8 pad00[0x10];
    u8 matrices[2][0x40];
    f32 values90[3];
    f32 field9C, fieldA0, fieldA4;
    u8 padA8[0x18];
    f32 valuesC0[3];
    u8 padCC[4];
    s32 displayList;
    u8 padD4[0x10];
    u8 callback;            // row of D_8008CA20, 0 for none
    u8 alpha, tile;
    u8 padE7[5];
    u8 kind, mode;
} Game1944C0RenderState;

void func_15168BAC(Game1944C0RenderState *arg0) {
    u8 callback;

    callback = arg0->callback;
    if (callback != 0) {
        D_8008CA20[callback]();
    }
}
typedef struct Game1944C0State {
    u8 pad0[0x40];
    void *active_effect;
} Game1944C0State;

typedef struct Game1944C0Effect {
    u8 pad0[0x90];
    u8 payload[0x60];
} Game1944C0Effect;

void bcopy(void *, void *, s32);

void func_15168BE4(Game1944C0State *arg0, u8 arg1, s32 group) {
    Game1944C0Effect *effect;

    if (arg0->active_effect != 0) {
        effect = effect_create(0x10, group, 0xF0, 1, arg1, 1);
        if (effect != 0) {
            bcopy(arg0, effect->payload, sizeof(effect->payload));
        }
    }
}
typedef struct Game1944C0Command {
    u32 w0, w1;
} Game1944C0Command;
void func_15043D90(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);

void *func_15168C4C(Game1944C0Command *gdl, Game1944C0RenderState *arg1, s32 arg2) {
    Game1944C0Command *result;
    s32 texture;
    u8 loaded;

    func_15043D90((s32)arg1->matrices[gFrameBufferIndex], arg1->field9C, arg1->fieldA0, arg1->fieldA4,
                   arg1->valuesC0[0], arg1->valuesC0[1], arg1->valuesC0[2],
                   arg1->values90[0], arg1->values90[1], arg1->values90[2]);
    { Game1944C0Command *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game1944C0Command *command = gdl++; command->w0 = 0xFA000000; command->w1 = _SHIFTL(0, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(arg1->alpha, 0, 8); }
    D_800DD1C6 = arg1->alpha;
    D_800DD1C4 = 0;
    D_800DD1C2 = D_800DD1C4;
    D_800DD1C0 = D_800DD1C2;
    { Game1944C0Command *command = gdl++; command->w0 = 0xFB000000; command->w1 = 0; }
    { Game1944C0Command *command = gdl++; command->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(2, 12, 12) | _SHIFTL(arg1->tile, 0, 12); command->w1 = 0x7E0FE; }
    switch (arg1->kind) {
    case 1: texture = 0x552230; break;
    case 2: texture = 0x504A50; break;
    }
    loaded = 0;
    result = (Game1944C0Command *)render_set_other_mode((Gfx *)gdl, 0x8ACA0, texture, &loaded);
    gdl = result;
    if (arg1->mode == 1) {
        { Game1944C0Command *command = gdl++; command->w0 = 0xFC123824; command->w1 = 0xFF73FFFF; }
    }
    { Game1944C0Command *command = gdl++; command->w0 = 0xDA380003; command->w1 = (u32)arg1->matrices[gFrameBufferIndex]; }
    { Game1944C0Command *command = gdl++; command->w0 = 0xDE000000; command->w1 = arg1->displayList; }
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
void func_15168F08(s8 *arg0, s32 arg1) {
    s32 i;
    s8 *p;

    for (i = 0; arg0[i << 3] != -0x21; i++) {
        p = arg0 + (i << 3);
        if ((*p == 1) || ((*p == -0x24) && ((u8)p[3] == 0xE))) {
            *(s32 *)&((Gfx *)p)->words.w1 &= 0xFFFFFF;
            *(s32 *)&((Gfx *)p)->words.w1 += arg1;
        }
    }
}
void func_15168F84(s32 arg0, s32 *arg1, s32 *arg2) {
    if (arg0 == 0) {
        *arg1 = 1;
        *arg2 = 0x41;
        return;
    }
    if (arg0 == 1) {
        *arg1 = 0x42;
        *arg2 = 0x4F;
        return;
    }
    if (arg0 == 2) {
        *arg1 = 0x50;
        *arg2 = 0x58;
        return;
    }
    if (arg0 == 3) {
        *arg1 = 0x59;
        *arg2 = 0x5C;
        return;
    }
    if (arg0 == 5) {
        *arg1 = 0x61;
        *arg2 = 0x63;
        return;
    }
    if (arg0 == 6) {
        *arg1 = 0x64;
        *arg2 = 0x65;
        return;
    }
    *arg1 = 0x5D;
    *arg2 = 0x60;
}
void func_15169070(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

void func_15169040(s32 arg0, u8 arg1) {
    func_15169070(0, 0x68, arg0, arg1);
}
void func_1516968C(void *, u8 *, u8);
void func_15143D18(s32 *, s32 *, s32, s32);

void func_15169070(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    s32 row;
    s32 column;

    func_15143D18(&arg0, &arg1, 2, 104);
    for (column = arg0; column < arg1; column++) {
        EffectLink *node;

        for (row = 0; row < 2; row++) {
            if (gEffectTypes[column].event != 0) {
                node = gEffectLists[row][column];
                gEffectWalkDepth++;
                while (node != 0) {
                    gEffectWalkNext[gEffectWalkDepth] = node->next;
                    func_1516968C(node, (u8 *)arg2, arg3);
                    gEffectTypes[column].event(node, (s8 *)arg2, arg3);
                    node = gEffectWalkNext[gEffectWalkDepth];
                }
                gEffectWalkDepth--;
            } else {
                node = gEffectLists[row][column];
                gEffectWalkDepth++;
                while (node != 0) {
                    gEffectWalkNext[gEffectWalkDepth] = node->next;
                    func_1516968C(node, (u8 *)arg2, arg3);
                    node = gEffectWalkNext[gEffectWalkDepth];
                }
                gEffectWalkDepth--;
            }
        }
    }
}

void func_1516968C(void *, u8 *, u8);


void effect_send_event(s32 *arg0, s32 arg1, u8 *arg2, u8 arg3) {
    s32 row;
    s32 i;
    EffectLink *node;

    for (i = 0; i < arg1; i++) {
        for (row = 0; row < 2; row++) {
            if (gEffectTypes[arg0[i]].event != 0) {
                node = gEffectLists[row][arg0[i]];
                gEffectWalkDepth++;
                while (node != 0) {
                    gEffectWalkNext[gEffectWalkDepth] = node->next;
                    func_1516968C(node, arg2, arg3);
                    gEffectTypes[arg0[i]].event(node, (s8 *)arg2, arg3);
                    node = gEffectWalkNext[gEffectWalkDepth];
                }
                gEffectWalkDepth--;
            } else {
                node = gEffectLists[row][arg0[i]];
                gEffectWalkDepth++;
                while (node != 0) {
                    gEffectWalkNext[gEffectWalkDepth] = node->next;
                    func_1516968C(node, arg2, arg3);
                    node = gEffectWalkNext[gEffectWalkDepth];
                }
                gEffectWalkDepth--;
            }
        }
    }
}

void effect_send_event_to_type(s32 arg0, s8 *arg1, u8 arg2) {
    EffectLink *node;
    s32 row;

    if (arg0 >= 0x68) {
        arg0 = 0x67;
    }
    for (row = 0; row < 2; row++) {
        if (gEffectTypes[arg0].event != 0) {
            node = gEffectLists[row][arg0];
            gEffectWalkDepth++;
            while (node != 0) {
                gEffectWalkNext[gEffectWalkDepth] = node->next;
                func_1516968C(node, (u8 *)arg1, arg2);
                gEffectTypes[arg0].event(node, arg1, arg2);
                node = gEffectWalkNext[gEffectWalkDepth];
            }
            gEffectWalkDepth--;
        } else {
            node = gEffectLists[row][arg0];
            gEffectWalkDepth++;
            while (node != 0) {
                gEffectWalkNext[gEffectWalkDepth] = node->next;
                func_1516968C(node, (u8 *)arg1, arg2);
                node = gEffectWalkNext[gEffectWalkDepth];
            }
            gEffectWalkDepth--;
        }
    }
}
void func_151695F0(Actor *arg0, u8 arg1) {
    struct { void *object; u8 kind; } descriptor;

    descriptor.object = arg0;
    descriptor.kind = arg0->unique_id;
    func_15169040((s32) &descriptor, arg1);
}
/* Call context: effect_send_event_to_type: unique active project prototype */
void effect_send_event_to_type(s32, s8 *, u8);

void func_1516962C(s32 arg0, Actor *arg1, u8 arg2) {
    struct { void *object; u8 kind; } descriptor;

    descriptor.object = arg1;
    descriptor.kind = arg1->unique_id;
    effect_send_event_to_type(arg0, (s8 *) &descriptor, arg2);
}

s32 func_15169668(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_800D2DAB = 1;
    return arg0;
}
void func_1516968C(void *arg0, u8 *arg1, u8 arg2) {
    if (((arg2 == 0xF) || (arg2 == 0x10)) &&
        (((TimedEffect *)arg0)->unk_0C == ((EffectEvent *)arg1)->subject.key)) {
        effect_destroy(arg0);
    }
}
void effect_leave_walks(EffectLink *arg0) {
    s32 i;

    for (i = 0; i < gEffectWalkDepth; i = (s8)(i + 1)) {
        if (arg0 == gEffectWalkNext[i]) {
            gEffectWalkNext[i] = arg0->next;
        }
    }
}
typedef struct Game1944C0DestroyRecord {
    Game1944C0DestroyCallback callback;
    u8 pad4[0x30];
} Game1944C0DestroyRecord;

extern Game1944C0DestroyRecord D_8008B4D0[];
extern Game1944C0DestroyRecord D_8008B4D4[];
void effect_leave_walks(EffectLink *);

void effect_destroy(void *arg0) {
    Game1944C0DestroyCallback callback;
    u8 type;

    effect_leave_walks(arg0);
    type = *(u8 *)arg0;
    if (type >= 2) {
        callback = D_8008B4D0[type].callback;
        if (callback != 0) {
            callback(arg0);
            return;
        }
        effect_free_later(arg0);
    }
}

void effect_free_now(void *arg0) {
    Game1944C0DestroyCallback callback;

    effect_leave_walks(arg0);
    callback = D_8008B4D4[*(u8 *)arg0].callback;
    if (callback != 0) {
        callback(arg0);
        return;
    }
    effect_free(arg0);
}
void effect_free_later(void *arg0) {
    effect_move_to_list(arg0, 1);
}
void effect_unlink(void *arg0);
void memory_free(void *arg0);

void effect_free(void *arg0) {
    effect_unlink(arg0);
    memory_free(arg0);
}
/* Call context: effect_destroy: unique active declaration in the allowed source */

void effect_follow_owner_event(EffectEvent *arg0, u8 arg1, s32 *arg2, u8 *arg3, u8 *arg4) {
    if (arg1 == 0) {
        if ((arg0->subject.address == *arg2) || (arg0->unk_04.key == *arg3)) {
            effect_destroy(arg4);
        }
    } else if (arg1 == 0x2D) {
        s32 temp_v1 = arg0->subject.address;

        if (temp_v1 == *arg2) {
            *arg2 = arg0->unk_04.address;
            *arg3 = arg0->unk_09;
        } else if (arg0->unk_04.address == *arg2) {
            *arg2 = temp_v1;
            *arg3 = arg0->unk_08;
        }
    }
}

/*
 * This unit's complete .data section, 0x8008B480-0x8008CB70.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * The class table holds one 0x34-byte record per object type, with the callbacks and
 * display lists of many units. Other units read D_8008CA20, D_8008CA4C and words
 * inside D_8008CA4C and keep their extern.
 */
void func_15167C58(s32, Game1944C0RenderInput *, s32);
struct ScreenEffect;
void *func_15168118(void *, struct Game1944C0MovingEffect *, s16);
/* Draw callbacks of other units: game_functions.h has no Gfx type. */
Gfx *func_150C56A4(Gfx *, void *, s16);
Gfx *func_150C8DB8(Gfx *, void *, s16);
Gfx *func_150E28DC(Gfx *, struct Game10EF60Effect *, s16);
Gfx *func_151067B8(Gfx *, u8 *, s16);
Gfx *func_1513CBF0(Gfx *, struct Game169510DrawOwner *, s16);
Gfx *func_1513DB00(Gfx *, struct Game169510Effect *, s16);
Gfx *screen_effect_draw(Gfx *, struct ScreenEffect *, s16);
Gfx *func_15155CFC(Gfx *, struct Game182C30Effect *, s16);
Gfx *func_15157420(Gfx *, struct Game1844C0RenderActor *, s16);
Gfx *func_15166268(Gfx *, u8 *, s32);
Gfx *func_15169A48(Gfx *, struct Game196DB0RenderEffect *, s32);
Gfx *func_151720C4(Gfx *, struct Game19F150Object *, s32);
Gfx *func_151A7D6C(Gfx *, struct Game1D4E00Bolt *, s16);
Gfx *func_151AD92C(Gfx *, struct Game1D9F10Line *, s32);
Gfx *func_151B32C8(Gfx *, struct HoltenRopeEffect *, s16);
extern Gfx D_80088768[];
extern Gfx D_80088790[];
extern Gfx D_80088828[];
extern Gfx D_80088848[];
extern Gfx D_800889E0[];
extern Gfx D_80088BE0[];
extern Gfx D_80088C00[];
extern Gfx D_800890C0[];
extern Gfx D_80089700[];
extern Gfx D_80089730[];
extern Gfx D_80089BC0[];
extern Gfx D_80089C08[];
extern Gfx D_80089EB8[];
extern Gfx D_80089ED8[];
extern Gfx D_8008A1D0[];
extern Gfx D_8008A1F0[];
extern Gfx D_8008A470[];
extern Gfx D_8008A498[];
extern Gfx D_8008AC70[];
extern Gfx D_8008AC98[];
extern Gfx D_8008AD30[];
extern Gfx D_8008AD40[];
extern Gfx D_8008AD60[];
extern Gfx D_8008AD80[];
extern Gfx D_8008ADD0[];
extern Gfx D_8008ADF0[];
extern Gfx D_8008B050[];
extern Gfx D_8008B068[];
extern Gfx D_8008B3A0[];
extern Gfx D_8008B440[];
extern Gfx D_8008CB70[];
extern Gfx D_8008CB90[];
extern Gfx D_8008CC30[];
extern Gfx D_8008CC58[];
extern Gfx D_8008CE20[];
extern Gfx D_8008CE40[];
extern Gfx D_8008D4F0[];
extern Gfx D_8008D520[];
extern Gfx D_8008F910[];
extern Gfx D_8008F930[];
extern Gfx D_8008FB18[];
extern Gfx D_8008FB40[];

Gfx D_8008B480[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPClearGeometryMode(G_CULL_BOTH | G_FOG | G_LIGHTING | G_LOD),
    gsSPEndDisplayList(),
};

Gfx D_8008B498[] = {
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPEndDisplayList(),
};

Game1944C0Class gEffectTypes[104] = {
    /* 0 */ {
        (Game1944C0NodeCallback)effect_free, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 1 */ {
        (Game1944C0NodeCallback)func_15168A2C, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 2 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 3 */ {
        (Game1944C0NodeCallback)func_15167B44, NULL, (Game1944C0DrawCallback)func_15167C58, NULL,
        D_800873D0, NULL, NULL, NULL, NULL, D_80087408, NULL, NULL, 1,
    },
    /* 4 */ {
        (Game1944C0NodeCallback)func_15166204, NULL, (Game1944C0DrawCallback)func_15166268, NULL,
        D_8008B3A0, (Game1944C0PreCallback)func_151668B8, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 5 */ {
        (Game1944C0NodeCallback)func_15167E0C, NULL, (Game1944C0DrawCallback)func_15168118, NULL,
        D_800873D0, (Game1944C0PreCallback)func_15169668, NULL, NULL, NULL, D_80087408, NULL, NULL,
        1,
    },
    /* 6 */ {
        (Game1944C0NodeCallback)func_15187978, NULL, (Game1944C0DrawCallback)func_15187A98, NULL,
        D_8008D4F0, NULL, NULL, NULL, NULL, D_8008D520, NULL, NULL, 1,
    },
    /* 7 */ {
        (Game1944C0NodeCallback)func_151B9CB0, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, 0,
    },
    /* 8 */ {
        (Game1944C0NodeCallback)func_1517A1EC, NULL, (Game1944C0DrawCallback)func_1517A3A0, NULL,
        D_8008CE20, (Game1944C0PreCallback)func_1517A958, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 9 */ {
        (Game1944C0NodeCallback)func_1517A84C, NULL, (Game1944C0DrawCallback)func_1517A3A0, NULL,
        D_8008CE20, (Game1944C0PreCallback)func_1517A958, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 10 */ {
        (Game1944C0NodeCallback)func_15175958, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 11 */ {
        (Game1944C0NodeCallback)func_150E1D14, NULL, (Game1944C0DrawCallback)func_150E28DC, NULL,
        D_800889E0, NULL, NULL, (Game1944C0EventCallback)func_150E2FC0, (Game1944C0PostCallback)func_150E2F90, NULL, NULL,
        NULL, 1,
    },
    /* 12 */ {
        (Game1944C0NodeCallback)func_1517A1EC, NULL, (Game1944C0DrawCallback)func_1517A3A0, NULL,
        D_8008CE40, (Game1944C0PreCallback)func_1517A958, NULL, NULL,
        (Game1944C0PostCallback)func_1517AB7C, D_80087408, NULL, NULL, 1,
    },
    /* 13 */ {
        (Game1944C0NodeCallback)func_15166B50, NULL, (Game1944C0DrawCallback)func_15166D68, NULL,
        D_8008B440, (Game1944C0PreCallback)func_15166F6C, NULL, NULL,
        (Game1944C0PostCallback)func_15166FD8, NULL, NULL, NULL, 1,
    },
    /* 14 */ {
        (Game1944C0NodeCallback)func_15168870, NULL, (Game1944C0DrawCallback)func_150A6860, NULL,
        D_8008B480, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 15 */ {
        (Game1944C0NodeCallback)func_15171FC0, NULL, (Game1944C0DrawCallback)func_151720C4, NULL,
        D_8008CC30, NULL, NULL, NULL, NULL, D_8008CC58, NULL, NULL, 0,
    },
    /* 16 */ {
        (Game1944C0NodeCallback)func_15168BAC, NULL, (Game1944C0DrawCallback)func_15168C4C, NULL,
        NULL, NULL, NULL, NULL, NULL, D_8008B498, NULL, NULL, 0,
    },
    /* 17 */ {
        (Game1944C0NodeCallback)func_1516DB90, NULL, NULL, NULL, NULL, NULL, func_1516D400, NULL,
        NULL, NULL, NULL, NULL, 0,
    },
    /* 18 */ {
        (Game1944C0NodeCallback)func_1516D678, NULL, (Game1944C0DrawCallback)func_1516D738, NULL,
        D_8008CB70, NULL, NULL, NULL, NULL, D_8008CB90, NULL, NULL, 1,
    },
    /* 19 */ {
        (Game1944C0NodeCallback)func_1517685C, NULL, (Game1944C0DrawCallback)func_151770C8, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 20 */ {
        (Game1944C0NodeCallback)func_15175958, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 21 */ {
        (Game1944C0NodeCallback)creature_update_fade, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 22 */ {
        (Game1944C0NodeCallback)creature_update_fade, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 23 */ {
        (Game1944C0NodeCallback)creature_update_fade, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 0,
    },
    /* 24 */ {
        (Game1944C0NodeCallback)creature_update_fade, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 25 */ {
        (Game1944C0NodeCallback)func_151321D0, NULL, (Game1944C0DrawCallback)func_15132B80,
        (Game1944C0NodeCallback)func_15132A88, NULL, NULL, NULL, (Game1944C0EventCallback)func_15133588, NULL, NULL,
        (Game1944C0DestroyCallback)func_151323AC, (Game1944C0DestroyCallback)func_151323F8, 1,
    },
    /* 26 */ {
        (Game1944C0NodeCallback)func_15189A00, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 27 */ {
        (Game1944C0NodeCallback)func_1513C060, NULL, (Game1944C0DrawCallback)func_1513CBF0, NULL,
        D_80089EB8, NULL, NULL, (Game1944C0EventCallback)func_1513CF9C, NULL, D_80089ED8,
        (Game1944C0DestroyCallback)func_1513C9B0, (Game1944C0DestroyCallback)func_1513C9FC, 1,
    },
    /* 28 */ {
        (Game1944C0NodeCallback)func_1513CFE4, NULL, (Game1944C0DrawCallback)func_1513DB00, NULL,
        D_80089EB8, func_151406AC, NULL, (Game1944C0EventCallback)func_1513DF9C, NULL, D_80089ED8,
        (Game1944C0DestroyCallback)func_1513CB58, (Game1944C0DestroyCallback)func_1513CBA4, 1,
    },
    /* 29 */ {
        (Game1944C0NodeCallback)func_1518AA10, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 30 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 31 */ {
        (Game1944C0NodeCallback)func_1518BD60, NULL, NULL, NULL, NULL, NULL, NULL, (Game1944C0EventCallback)func_1518C850,
        NULL, NULL, NULL, NULL, -1,
    },
    /* 32 */ {
        (Game1944C0NodeCallback)func_15190898, NULL, NULL, NULL, NULL, NULL, NULL, func_15191980,
        NULL, NULL, (Game1944C0DestroyCallback)func_15190840,
        (Game1944C0DestroyCallback)func_1519086C, -1,
    },
    /* 33 */ {
        (Game1944C0NodeCallback)func_1518D6E0, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_1518F49C, NULL, NULL,
        (Game1944C0DestroyCallback)func_1518E4CC, (Game1944C0DestroyCallback)func_1518E4F8, 0,
    },
    /* 34 */ {
        (Game1944C0NodeCallback)func_15147740, NULL, (Game1944C0DrawCallback)func_15147C4C, NULL,
        D_8008A1D0, NULL, NULL, (Game1944C0EventCallback)func_15147D1C, NULL, D_8008A1F0,
        (Game1944C0DestroyCallback)func_151479E0, (Game1944C0DestroyCallback)func_15147A30, 1,
    },
    /* 35 */ {
        (Game1944C0NodeCallback)timer_callback_object_update, NULL, (Game1944C0DrawCallback)timed_effect_call_draw, NULL,
        D_8008A470, NULL, NULL, (Game1944C0EventCallback)timed_effect_call_event, NULL, D_8008A498,
        (Game1944C0DestroyCallback)timed_effect_call_free_later, (Game1944C0DestroyCallback)timed_effect_call_free, 1,
    },
    /* 36 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 37 */ {
        (Game1944C0NodeCallback)func_150C0C38, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_150C09B0, NULL, NULL,
        (Game1944C0DestroyCallback)func_150C09F0, (Game1944C0DestroyCallback)func_150C0A1C, -1,
    },
    /* 38 */ {
        (Game1944C0NodeCallback)func_1519EA04, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 39 */ {
        (Game1944C0NodeCallback)func_150E3738, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 40 */ {
        (Game1944C0NodeCallback)func_151342BC, NULL, (Game1944C0DrawCallback)func_151346D0, NULL,
        NULL, NULL, NULL, (Game1944C0EventCallback)func_151347CC, NULL, NULL,
        (Game1944C0DestroyCallback)func_1513472C, (Game1944C0DestroyCallback)func_1513477C, 0,
    },
    /* 41 */ {
        (Game1944C0NodeCallback)func_15134E48, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_15135480, NULL, NULL,
        (Game1944C0DestroyCallback)func_1513532C, (Game1944C0DestroyCallback)func_151353A8, -1,
    },
    /* 42 */ {
        (Game1944C0NodeCallback)func_151349D0, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_15134C98, NULL, NULL, NULL, NULL, -1,
    },
    /* 43 */ {
        (Game1944C0NodeCallback)func_151303EC, NULL, (Game1944C0DrawCallback)func_15130A9C, NULL,
        D_80089700, NULL, NULL, (Game1944C0EventCallback)func_15131C2C, NULL, D_80089730,
        (Game1944C0DestroyCallback)func_1513177C, (Game1944C0DestroyCallback)func_151317C8, 1,
    },
    /* 44 */ {
        (Game1944C0NodeCallback)func_151563B8, NULL, (Game1944C0DrawCallback)func_151564F8, NULL,
        D_8008AD40, NULL, NULL, NULL, NULL, NULL, (Game1944C0DestroyCallback)func_15156FB8,
        (Game1944C0DestroyCallback)func_15156FE4, 1,
    },
    /* 45 */ {
        (Game1944C0NodeCallback)func_151A7A90, NULL, (Game1944C0DrawCallback)func_151A7D6C, NULL,
        D_8008F910, NULL, NULL, (Game1944C0EventCallback)func_151A8A20, NULL, D_8008F930,
        (Game1944C0DestroyCallback)func_151A8584, (Game1944C0DestroyCallback)func_151A85D4, 1,
    },
    /* 46 */ {
        (Game1944C0NodeCallback)func_15158D2C, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_15158FA4, NULL, NULL,
        (Game1944C0DestroyCallback)func_15158CD4, (Game1944C0DestroyCallback)func_15158D00, -1,
    },
    /* 47 */ {
        NULL, (Game1944C0NodeCallback)func_151AD174, (Game1944C0DrawCallback)func_151AD92C, NULL,
        NULL, NULL, NULL, func_151AE640, NULL, NULL, NULL, NULL, 1,
    },
    /* 48 */ {
        NULL, (Game1944C0NodeCallback)func_151ACB60, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_151ACB94, NULL, NULL, NULL, NULL, -1,
    },
    /* 49 */ {
        (Game1944C0NodeCallback)func_150C8A68, NULL, (Game1944C0DrawCallback)func_150C8DB8, NULL,
        D_80088828, NULL, NULL, NULL, NULL, D_80088848, NULL, NULL, 1,
    },
    /* 50 */ {
        (Game1944C0NodeCallback)func_1515BFA8, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_1515C0B8, NULL, NULL,
        (Game1944C0DestroyCallback)func_1515BF50, (Game1944C0DestroyCallback)func_1515BF7C, -1,
    },
    /* 51 */ {
        (Game1944C0NodeCallback)func_151B3184, NULL, (Game1944C0DrawCallback)func_151B32C8, NULL,
        D_8008FB18, NULL, NULL, (Game1944C0EventCallback)func_151B3A34, NULL, D_8008FB40,
        (Game1944C0DestroyCallback)func_151B4C6C, (Game1944C0DestroyCallback)func_151B4C98, 1,
    },
    /* 52 */ {
        (Game1944C0NodeCallback)func_1515FFEC, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_15160090, NULL, NULL, NULL, NULL, -1,
    },
    /* 53 */ {
        (Game1944C0NodeCallback)func_151603FC, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_151604A0, NULL, NULL,
        (Game1944C0DestroyCallback)func_15161804, (Game1944C0DestroyCallback)func_15161860, -1,
    },
    /* 54 */ {
        (Game1944C0NodeCallback)func_151572D0, NULL, (Game1944C0DrawCallback)func_15157420, NULL,
        D_8008AD60, NULL, NULL, (Game1944C0EventCallback)func_15157D88, NULL, D_8008AD80,
        (Game1944C0DestroyCallback)func_15157248, (Game1944C0DestroyCallback)func_1515728C, 1,
    },
    /* 55 */ {
        (Game1944C0NodeCallback)func_15158224, NULL, (Game1944C0DrawCallback)func_151582C8, NULL,
        D_8008ADD0, NULL, NULL, (Game1944C0EventCallback)func_15158B3C, NULL, D_8008ADF0,
        (Game1944C0DestroyCallback)func_15158AA4, (Game1944C0DestroyCallback)func_15158AD0, 1,
    },
    /* 56 */ {
        (Game1944C0NodeCallback)func_1513B798, NULL, (Game1944C0DrawCallback)func_1513B83C, NULL,
        D_80089BC0, NULL, NULL, func_1513BA78, NULL, D_80089C08,
        (Game1944C0DestroyCallback)func_1513BA10, (Game1944C0DestroyCallback)func_1513BA44, 1,
    },
    /* 57 */ {
        (Game1944C0NodeCallback)func_1516489C, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 58 */ {
        (Game1944C0NodeCallback)swarm_update, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0DestroyCallback)swarm_destroy, (Game1944C0DestroyCallback)swarm_destroy, 0,
    },
    /* 59 */ {
        (Game1944C0NodeCallback)func_15167E0C, NULL, (Game1944C0DrawCallback)func_15178750, NULL,
        D_800873D0, (Game1944C0PreCallback)func_15169668, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 60 */ {
        (Game1944C0NodeCallback)func_151D275C, NULL, (Game1944C0DrawCallback)func_151D2830, NULL,
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 0,
    },
    /* 61 */ {
        (Game1944C0NodeCallback)func_151D2C40, NULL, NULL, NULL, NULL, NULL, NULL, func_151D2E5C,
        NULL, NULL, (Game1944C0DestroyCallback)func_151D2DCC,
        (Game1944C0DestroyCallback)func_151D2E14, -1,
    },
    /* 62 */ {
        (Game1944C0NodeCallback)func_151D2F90, NULL, NULL, NULL, NULL, NULL, NULL, func_151D324C,
        NULL, NULL, (Game1944C0DestroyCallback)func_151D31F4,
        (Game1944C0DestroyCallback)func_151D3220, -1,
    },
    /* 63 */ {
        (Game1944C0NodeCallback)func_151D8A24, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_151D8D5C, NULL, NULL,
        (Game1944C0DestroyCallback)func_151D8B88, (Game1944C0DestroyCallback)func_151D8BB4, -1,
    },
    /* 64 */ {
        (Game1944C0NodeCallback)func_1510608C, NULL, (Game1944C0DrawCallback)func_151067B8, NULL,
        D_80088BE0, NULL, NULL, (Game1944C0EventCallback)func_15106F50, NULL, D_80088C00,
        (Game1944C0DestroyCallback)func_15106EF8, (Game1944C0DestroyCallback)func_15106F24, 1,
    },
    /* 65 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 66 */ {
        (Game1944C0NodeCallback)func_15167E0C, NULL, (Game1944C0DrawCallback)func_15168118, NULL,
        D_800873D0, (Game1944C0PreCallback)func_15169668, NULL, NULL, NULL, D_80087408, NULL, NULL,
        1,
    },
    /* 67 */ {
        (Game1944C0NodeCallback)func_15171FC0, NULL, (Game1944C0DrawCallback)func_151720C4, NULL,
        D_8008CC30, NULL, NULL, NULL, NULL, D_8008CC58, NULL, NULL, 0,
    },
    /* 68 */ {
        (Game1944C0NodeCallback)func_15175958, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 69 */ {
        (Game1944C0NodeCallback)func_15175958, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 70 */ {
        (Game1944C0NodeCallback)func_150C5568, NULL, (Game1944C0DrawCallback)func_150C56A4, NULL,
        D_80088768, NULL, NULL, (Game1944C0EventCallback)func_150C5CC4, NULL, D_80088790,
        (Game1944C0DestroyCallback)func_150C5470, (Game1944C0DestroyCallback)func_150C54C0, 1,
    },
    /* 71 */ {
        (Game1944C0NodeCallback)func_151303EC, NULL, (Game1944C0DrawCallback)func_15130A9C, NULL,
        D_80089700, NULL, NULL, (Game1944C0EventCallback)func_15131C2C, NULL, D_80089730,
        (Game1944C0DestroyCallback)func_1513177C, (Game1944C0DestroyCallback)func_151317C8, 1,
    },
    /* 72 */ {
        (Game1944C0NodeCallback)func_151321D0, NULL, (Game1944C0DrawCallback)func_15132B80,
        (Game1944C0NodeCallback)func_15132A88, NULL, NULL, NULL, (Game1944C0EventCallback)func_15133588, NULL, NULL,
        (Game1944C0DestroyCallback)func_151323AC, (Game1944C0DestroyCallback)func_151323F8, 1,
    },
    /* 73 */ {
        (Game1944C0NodeCallback)func_1513CFE4, NULL, (Game1944C0DrawCallback)func_1513DB00, NULL,
        D_80089EB8, NULL, NULL, (Game1944C0EventCallback)func_1513DF9C, NULL, D_80089ED8,
        (Game1944C0DestroyCallback)func_1513CB58, (Game1944C0DestroyCallback)func_1513CBA4, 1,
    },
    /* 74 */ {
        (Game1944C0NodeCallback)func_1513C060, NULL, (Game1944C0DrawCallback)func_1513CBF0, NULL,
        D_80089EB8, NULL, NULL, (Game1944C0EventCallback)func_1513CF9C, NULL, D_80089ED8,
        (Game1944C0DestroyCallback)func_1513C9B0, (Game1944C0DestroyCallback)func_1513C9FC, 1,
    },
    /* 75 */ {
        (Game1944C0NodeCallback)func_1510DA84, NULL, (Game1944C0DrawCallback)func_1510E120, NULL,
        D_800890C0, NULL, NULL, NULL, (Game1944C0PostCallback)func_1510E634, NULL, NULL, NULL, 1,
    },
    /* 76 */ {
        (Game1944C0NodeCallback)func_151572D0, NULL, (Game1944C0DrawCallback)func_15157420, NULL,
        D_8008AD60, NULL, NULL, (Game1944C0EventCallback)func_15157D88, NULL, D_8008AD80,
        (Game1944C0DestroyCallback)func_15157248, (Game1944C0DestroyCallback)func_1515728C, 1,
    },
    /* 77 */ {
        (Game1944C0NodeCallback)func_15147740, NULL, (Game1944C0DrawCallback)func_15147C4C, NULL,
        D_8008A1D0, NULL, NULL, (Game1944C0EventCallback)func_15147D1C, NULL, D_8008A1F0,
        (Game1944C0DestroyCallback)func_151479E0, (Game1944C0DestroyCallback)func_15147A30, 1,
    },
    /* 78 */ {
        NULL, (Game1944C0NodeCallback)func_151AD174, (Game1944C0DrawCallback)func_151AD92C, NULL,
        NULL, NULL, NULL, func_151AE640, NULL, NULL, NULL, NULL, 1,
    },
    /* 79 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 80 */ {
        (Game1944C0NodeCallback)func_1515589C, NULL, (Game1944C0DrawCallback)func_15155CFC, NULL,
        NULL, NULL, NULL, (Game1944C0EventCallback)func_15156028, NULL, D_8008AD30,
        (Game1944C0DestroyCallback)func_15155EF8, (Game1944C0DestroyCallback)func_15155EF8, 0,
    },
    /* 81 */ {
        (Game1944C0NodeCallback)func_1516AA70, NULL, (Game1944C0DrawCallback)text_box_draw, NULL,
        D_800873D0, NULL, NULL, NULL, NULL, D_80087408, NULL, NULL, -1,
    },
    /* 82 */ {
        (Game1944C0NodeCallback)func_151303EC, NULL, (Game1944C0DrawCallback)func_15130A9C, NULL,
        D_80089700, NULL, NULL, (Game1944C0EventCallback)func_15131C2C, NULL, D_80089730,
        (Game1944C0DestroyCallback)func_1513177C, (Game1944C0DestroyCallback)func_151317C8, 1,
    },
    /* 83 */ {
        (Game1944C0NodeCallback)func_151563B8, NULL, (Game1944C0DrawCallback)func_151564F8, NULL,
        D_8008AD40, NULL, NULL, NULL, NULL, NULL, (Game1944C0DestroyCallback)func_15156FB8,
        (Game1944C0DestroyCallback)func_15156FE4, 1,
    },
    /* 84 */ {
        (Game1944C0NodeCallback)func_1513B798, NULL, (Game1944C0DrawCallback)func_1513B83C, NULL,
        D_80089BC0, NULL, NULL, func_1513BA78, NULL, D_80089C08,
        (Game1944C0DestroyCallback)func_1513BA10, (Game1944C0DestroyCallback)func_1513BA44, 1,
    },
    /* 85 */ {
        (Game1944C0NodeCallback)func_15158224, NULL, (Game1944C0DrawCallback)func_151582C8, NULL,
        D_8008ADD0, NULL, NULL, (Game1944C0EventCallback)func_15158B3C, NULL, D_8008ADF0,
        (Game1944C0DestroyCallback)func_15158AA4, (Game1944C0DestroyCallback)func_15158AD0, 1,
    },
    /* 86 */ {
        (Game1944C0NodeCallback)func_1513CFE4, NULL, (Game1944C0DrawCallback)func_1513DB00, NULL,
        D_80089EB8, func_151406AC, NULL, (Game1944C0EventCallback)func_1513DF9C, NULL, D_80089ED8,
        (Game1944C0DestroyCallback)func_1513CB58, (Game1944C0DestroyCallback)func_1513CBA4, 1,
    },
    /* 87 */ {
        (Game1944C0NodeCallback)func_15154C90, NULL, (Game1944C0DrawCallback)screen_effect_draw, NULL,
        D_8008AC70, NULL, NULL, (Game1944C0EventCallback)func_15155564, NULL, D_8008AC98, NULL,
        NULL, 1,
    },
    /* 88 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 89 */ {
        (Game1944C0NodeCallback)func_1517A1EC, NULL, (Game1944C0DrawCallback)func_1517A3A0, NULL,
        D_8008CE40, (Game1944C0PreCallback)func_1517A958, NULL, NULL,
        (Game1944C0PostCallback)func_1517AB7C, NULL, NULL, NULL, 1,
    },
    /* 90 */ {
        (Game1944C0NodeCallback)func_151A5070, NULL, (Game1944C0DrawCallback)func_151A5130, NULL,
        D_800873D0, NULL, NULL, (Game1944C0EventCallback)func_151A55D4, NULL, D_80087408, NULL,
        NULL, 1,
    },
    /* 91 */ {
        (Game1944C0NodeCallback)func_151572D0, NULL, (Game1944C0DrawCallback)func_15157420, NULL,
        D_8008AD60, NULL, NULL, (Game1944C0EventCallback)func_15157D88, NULL, D_8008AD80,
        (Game1944C0DestroyCallback)func_15157248, (Game1944C0DestroyCallback)func_1515728C, 1,
    },
    /* 92 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 93 */ {
        (Game1944C0NodeCallback)func_15154C90, NULL, (Game1944C0DrawCallback)screen_effect_draw, NULL,
        D_8008AC70, NULL, NULL, (Game1944C0EventCallback)func_15155564, NULL, D_8008AC98, NULL,
        NULL, 1,
    },
    /* 94 */ {
        (Game1944C0NodeCallback)func_15169988, NULL, (Game1944C0DrawCallback)func_15169A48, NULL,
        D_800873D0, (Game1944C0PreCallback)func_15169668, NULL, NULL, NULL, D_80087408, NULL, NULL,
        1,
    },
    /* 95 */ {
        (Game1944C0NodeCallback)timer_callback_object_update, NULL, (Game1944C0DrawCallback)timed_effect_call_draw, NULL,
        D_8008A470, NULL, NULL, (Game1944C0EventCallback)timed_effect_call_event, NULL, D_8008A498,
        (Game1944C0DestroyCallback)timed_effect_call_free_later, (Game1944C0DestroyCallback)timed_effect_call_free, 1,
    },
    /* 96 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 97 */ {
        (Game1944C0NodeCallback)func_1515BAE0, NULL, (Game1944C0DrawCallback)func_1515BBF0, NULL,
        D_8008B050, NULL, NULL, NULL, NULL, D_8008B068, NULL, NULL, 1,
    },
    /* 98 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 99 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 100 */ {
        NULL, (Game1944C0NodeCallback)func_151041E4, (Game1944C0DrawCallback)func_1510448C, NULL,
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 101 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 102 */ {
        (Game1944C0NodeCallback)func_1516DB90, NULL, NULL, NULL, NULL, NULL, func_1516D400, NULL,
        NULL, NULL, NULL, NULL, 0,
    },
    /* 103 */ {
        (Game1944C0NodeCallback)func_1516D678, NULL, (Game1944C0DrawCallback)func_1516D738, NULL,
        D_8008CB70, NULL, NULL, NULL, NULL, D_8008CB90, NULL, NULL, 1,
    },
};
void (*D_8008C9C8[22])(void) = {
    (Game1944C0EffectCallback)func_151B9964,
    (Game1944C0EffectCallback)func_151797B0,
    (Game1944C0EffectCallback)func_15168B44,
    NULL, NULL,
    (Game1944C0EffectCallback)func_15174920,
    (Game1944C0EffectCallback)func_15178268,
    (Game1944C0EffectCallback)func_1516A3F4,
    NULL,
    (Game1944C0EffectCallback)func_1518CCA8,
    (Game1944C0EffectCallback)func_150AECCC,
    (Game1944C0EffectCallback)func_150AED4C,
    (Game1944C0EffectCallback)func_150DE2C4,
    (Game1944C0EffectCallback)func_150E4CBC,
    (Game1944C0EffectCallback)func_15179CB0,
    (Game1944C0EffectCallback)func_151934B4,
    (Game1944C0EffectCallback)func_151A175C,
    (Game1944C0EffectCallback)func_151A1E34,
    (Game1944C0EffectCallback)func_151A24A8,
    (Game1944C0EffectCallback)func_151A25E0,
    (Game1944C0EffectCallback)func_151A77C0,
    (Game1944C0EffectCallback)func_151A787C,
};
void (*D_8008CA20[])(void) = {
    NULL, NULL,
    (Game1944C0EffectCallback)func_15169C70,
    (Game1944C0EffectCallback)func_1516A538,
    (Game1944C0EffectCallback)func_150B6DFC,
    (Game1944C0EffectCallback)func_150B6E3C,
    (Game1944C0EffectCallback)func_150B71A8,
    (Game1944C0EffectCallback)func_150B73F0,
    (Game1944C0EffectCallback)func_150B709C,
    (Game1944C0EffectCallback)func_150F5590,
    (Game1944C0EffectCallback)func_150F55C8,
};

TextureSource *D_8008CA4C[] = {
    &D_8009053C, &D_80090388, &D_800904FC, &D_8009052C,
    &D_800903C8, &D_800903D4, &D_8009066C, &D_80090660,
    &D_80090678, &D_80090684, &D_8009053C, &D_80090600,
    &D_80090634, &D_8009053C, NULL, &D_8009080C,
    &D_800907FC, &D_80090690, &D_800906C4, &D_800906F8,
    &D_800905C0, &D_800905A8, &D_800905B4, &D_800905CC,
    &D_800905D8, &D_800905E4, &D_800905F0, &D_80090420,
    NULL, NULL, NULL, NULL,
    &D_8009042C, &D_80090438, &D_80090444, &D_80090450,
    &D_80090494, &D_800904C0, &D_800904B4, &D_800904CC,
    &D_80090730, &D_8009075C, &D_800904D8, &D_800904E4,
    &D_800904F0, &D_80090508, &D_8009077C, &D_80090514,
    &D_8009078C, &D_80090798, &D_80090704, &D_80090710,
    &D_80090520, &D_800907EC, &D_80091834, &D_80091864,
    &D_80091870, &D_8009187C, &D_80091888, &D_80091894,
    &D_800918A0, &D_800918AC, &D_800918B8, &D_800918C4,
    &D_800918D0, &D_8009184C, &D_80091858, &D_8009045C,
    &D_80090468, &D_80090474,
};
void (*D_8008CB64[])(void) = {
    func_15164EE4,
    func_1515C158,
    func_151787A4,
};
