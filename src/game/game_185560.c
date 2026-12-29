#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_185560.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_attachment_cores.md
 */

typedef struct Game185560RenderActor {
    u8 pad0[0x10];
    u8 flags;
    u8 pad11;
    s8 updateCallback;
    s8 drawCallback;
    s16 timer;
    u8 listIndex, pad17;
    s32 state, geometry0, geometry1, presetIndex;
    u8 pad28[3];
    u8 combine;
    s32 flags2C, flags30;
    s8 colorMode0, colorMode1;
    u8 pad36[2];
    u8 color0[4], color1[4];
    void *owner;
    u8 generation, attachmentMode;
    u8 pad46[2];
    f32 position[3];
    u8 pad54[4];
    u8 matrices[0x80];
    EffectLights attachments;
} Game185560RenderActor;

void display_list_effect_release_lights(struct Game185560RenderActor *);
void *display_list_effect_create_with_lights(void *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4, u8 arg5, s32 arg6);

void *memcpy(void *, const void *, u32);
void *light_alloc_array(s32);

void *display_list_effect_create_with_lights(void *arg0, s32 maxLights, s32 mask, u8 arg3,
                    s32 arg4, u8 arg5, s32 group) {
    s32 var_a0;
    s32 var_s1;
    Game185560RenderActor *temp_v0;

    if (arg3) {
        var_a0 = 0x55;
    } else {
        var_a0 = 0x37;
    }
    temp_v0 = effect_create(var_a0, group, (s32)((u32)arg4 + 0xF8U), 1, arg5, 1);
    if (temp_v0 == 0) {
        return 0;
    }
    memcpy(&temp_v0->flags, arg0, 0x44);
    temp_v0->attachments.maxLights = maxLights;
    temp_v0->attachments.mask = mask;
    temp_v0->attachments.count = 0;
    for (var_s1 = 0; var_s1 < 4; var_s1++) {
        temp_v0->attachments.lights[var_s1] = NULL;
    }
    temp_v0->attachments.ambient = 0;
    if (maxLights != 0) {
        for (var_s1 = 0; var_s1 <= gViewLastIndex; var_s1++) {
            temp_v0->attachments.lights[var_s1] = light_alloc_array(maxLights);
        }
        temp_v0->attachments.ambient = light_alloc_ambient();
    }
    return temp_v0;
}
void display_list_effect_create(void *arg0, u8 arg1, s32 arg2, u8 arg3, s32 group) {
    display_list_effect_create_with_lights(arg0, 0, 0, arg1, arg2, arg3, group);
}
typedef s32 (*Game185560Callback)(void *);

void display_list_effect_update(Game185560RenderActor *arg0) {
    Game185560RenderActor *p = arg0;
    u8 pending = 0;

    if (p->flags & 1) {
        p->timer = p->timer - gFrameTicks;
        if (p->timer < 0) {
            pending = 1;
        }
    }
    if (pending == 0) {
        s8 cb = p->updateCallback;
        if (cb != -1) {
            if (gDisplayListEffectUpdateCallbacks[cb](arg0) == 0) {
                pending = 1;
            }
        }
    }
    if (pending) {
        effect_destroy(arg0);
    }
}
typedef struct Game185560RenderColor {
    s16 alpha, blue, green, red;
} Game185560RenderColor;

typedef struct Game185560Command {
    u32 opcode, data;
} Game185560Command;

typedef s32 (*Game185560DrawCallback)(void *, Game185560RenderActor *);
s32 *render_set_geometry_mode(s32 *, s32, s32);
void *render_set_env_color(void *, s32, s32, s32, s32, u8 *);
void *render_set_prim_color(void *, s32, s32, s32, s32, s32, s32, u8 *);
void *render_set_combine_mode(void *, u8, u8 *);
void *render_set_other_mode(void *, s32, s32, u8 *);
void effect_get_prim_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effect_get_env_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 effect_draw_lights(s32, void *, u8, s32, u8, s16, void *, u8, s32);

Game185560Command *display_list_effect_draw(Game185560Command *gdl, Game185560RenderActor *arg1, s32 arg2) {
    s32 callback;
    Game185560RenderColor first;
    Game185560RenderColor second;
    u8 sync;
    s32 flags;
    s32 attached;

    sync = 1;
    callback = arg1->drawCallback;
    if (callback != -1 && gDisplayListEffectMatrixCallbacks[callback]((u8 *) arg1 + (gFrameBufferIndex << 6) + 0x58, arg1) == 0) {
        return gdl;
    }
    gdl = (Game185560Command *) render_set_geometry_mode((s32 *) gdl, arg1->geometry0, arg1->geometry1);
    effect_get_prim_color(&first.red, &first.green, &first.blue, &first.alpha,
        arg1->color1[0], arg1->color1[1], arg1->color1[2], arg1->color1[3],
        arg1->color0[0], arg1->color0[1], arg1->color0[2], arg1->color0[3],
        255, (u8) arg1->colorMode0);
    effect_get_env_color(&second.red, &second.green, &second.blue, &second.alpha,
        arg1->color1[0], arg1->color1[1], arg1->color1[2], arg1->color1[3],
        arg1->color0[0], arg1->color0[1], arg1->color0[2], arg1->color0[3],
        255, (u8) arg1->colorMode1);
    gdl = render_set_env_color(gdl, second.red, second.green, second.blue, second.alpha, &sync);
    gdl = render_set_prim_color(gdl, 0, 0, first.red, first.green, first.blue, first.alpha, &sync);
    gdl = render_set_combine_mode(gdl, arg1->combine, &sync);
    gdl = render_set_other_mode(gdl, arg1->state | 0x80000 | 0x2000 | 0xC00 | arg1->flags2C | arg1->flags30,
                        gRenderModes[arg1->presetIndex][0] | gRenderModes[arg1->presetIndex][1], &sync);
    flags = arg1->flags;
    if (flags & 2) {
        if (flags & 4) {
            attached = 1;
        } else {
            attached = 0;
        }
        gdl = (Game185560Command *) effect_draw_lights((s32) gdl, &arg1->attachments, arg1->attachmentMode,
            (s32) arg1->owner, arg1->generation, *((s16 *) &arg2 + 1), arg1->position, attached, 0);
    }
    { Game185560Command *command = gdl++; command->opcode = 0xDA380003; command->data = (u32)((u8 *)arg1 + (gFrameBufferIndex << 6) + 0x58); }
    { Game185560Command *command = gdl++; command->opcode = 0xDE000000; command->data = (u32)D_8008AFB8[arg1->listIndex]; }
    return gdl;
}

typedef struct Game185560TransformArgs {
    u8 pad0[0x48];
    f32 field48;
    f32 field4C;
    f32 field50;
    u8 pad54[0xA4];
    f32 fieldF8;
    f32 fieldFC;
    f32 field100;
    f32 field104;
} Game185560TransformArgs;

void matrix_to_fixed(void *, s32);
void matrix_rotate(void *, f32, f32, f32);

s32 func_1515858C(s32 arg0, Game185560TransformArgs *arg1) {
    f32 *rotation;
    f32 matrix[4][4];

    rotation = &arg1->fieldF8;
    matrix_rotate(matrix, rotation[0], rotation[1], rotation[2]);
    matrix[3][0] = arg1->field48;
    matrix[3][1] = arg1->field4C;
    matrix[3][2] = arg1->field50;
    matrix[0][0] *= rotation[3];
    matrix[0][1] *= rotation[3];
    matrix[0][2] *= rotation[3];
    matrix[1][0] *= rotation[3];
    matrix[1][1] *= rotation[3];
    matrix[1][2] *= rotation[3];
    matrix[2][0] *= rotation[3];
    matrix[2][1] *= rotation[3];
    matrix[2][2] *= rotation[3];
    matrix_to_fixed(matrix, arg0);
    return 1;
}

typedef struct Game185560Motion {
    Vec3f angle;
    f32 scale;
    Vec3f velocity;
    Vec3f angularVelocity;
    f32 acceleration;
    f32 damping;
} Game185560Motion;

typedef struct Game185560MovingActor {
    u8 unknown0[0x48];
    Vec3f position;
    u8 unknown54[0xA4];
    Game185560Motion motion;
} Game185560MovingActor;

s32 display_list_effect_move(Game185560MovingActor *arg0) {
    Game185560Motion *motion;
    Vec3f initialVelocity;
    u32 remaining;

    motion = &arg0->motion;
    initialVelocity = motion->velocity;
    remaining = (u32)gFrameTicks;
    if (remaining != 0U) {
        do {
            motion->velocity.x = motion->velocity.x * motion->damping;
            motion->velocity.z = motion->velocity.z * motion->damping;
            remaining -= 1U;
        } while (remaining != 0U);
    }
    {
        f32 accelerationX;
        f32 accelerationY;
        f32 accelerationZ;

        motion->velocity.y = motion->velocity.y + motion->acceleration * gFrameTimeStep;
        accelerationX = (motion->velocity.x - initialVelocity.x) * gFrameTimeStepInverse;
        accelerationY = motion->acceleration;
        accelerationZ = (motion->velocity.z - initialVelocity.z) * gFrameTimeStepInverse;
        arg0->position.x = arg0->position.x + (initialVelocity.x + (0.5f * accelerationX) * gFrameTimeStep) * gFrameTimeStep;
        arg0->position.y = arg0->position.y + (initialVelocity.y + (0.5f * accelerationY) * gFrameTimeStep) * gFrameTimeStep;
        arg0->position.z = arg0->position.z + (initialVelocity.z + (0.5f * accelerationZ) * gFrameTimeStep) * gFrameTimeStep;
    }
    motion->angle.x = motion->angle.x + motion->angularVelocity.x * gFrameTimeStep;
    motion->angle.y = motion->angle.y + motion->angularVelocity.y * gFrameTimeStep;
    motion->angle.z = motion->angle.z + motion->angularVelocity.z * gFrameTimeStep;
    return 1;
}
typedef struct {
    f32 values[16];
} Game185560Matrix;

extern Game185560Matrix D_8008AE18;

s32 func_15158920(s32 arg0, Game185560TransformArgs *arg1) {
    s32 node;
    f32 scale;
    Game185560Matrix matrix;

    node = arg0;
    matrix = D_8008AE18;
    scale = arg1->fieldF8 * 0.003921569f;
    matrix.values[12] = arg1->field48;
    matrix.values[13] = arg1->field4C;
    matrix.values[14] = arg1->field50;
    matrix.values[0] *= scale;
    matrix.values[1] *= scale;
    matrix.values[2] *= scale;
    matrix.values[4] *= scale;
    matrix.values[5] *= scale;
    matrix.values[6] *= scale;
    matrix.values[8] *= scale;
    matrix.values[9] *= scale;
    matrix.values[10] *= scale;
    matrix_to_fixed(&matrix, node);
    return 1;
}
void memory_set_tag(void *, s32);

void display_list_effect_release_lights(Game185560RenderActor *arg0) {
    s32 i;

    for (i = 0; i <= gViewLastIndex; i++) {
        if ((s32)arg0->attachments.lights[i] != 0) {
            memory_set_tag((void *)(s32)arg0->attachments.lights[i], 4);
        }
    }
    if ((s32)arg0->attachments.ambient != 0) {
        memory_set_tag((void *)(s32)arg0->attachments.ambient, 4);
    }
}
void display_list_effect_free_later(void *arg0) {
    display_list_effect_release_lights(arg0);
    effect_free_later(arg0);
}
void display_list_effect_free(void *arg0) {
    display_list_effect_release_lights(arg0);
    effect_free(arg0);
}
/* The payload that func_15158AFC fades an effect out with. */
typedef struct Game185560Fade {
    s16 time;               // once the timer is below this, alpha is at most timer * rate
    s32 rate;
} Game185560Fade;

s32 func_15158AFC(Game185560RenderActor *arg0) {
    s16 timer;
    s32 temp_lo;

    timer = arg0->timer;
    if (timer < ((Game185560Fade *)(arg0 + 1))->time) {
        temp_lo = timer;
        temp_lo *= ((Game185560Fade *)(arg0 + 1))->rate;
        if (temp_lo < (s32)arg0->color0[3]) {
            arg0->color0[3] = (u8) temp_lo;
        }
    }
    return 1;
}
void display_list_effect_event(Game185560RenderActor *arg0, EffectEvent *arg1, u8 arg2) {
    if (arg2 == 0x2D) {
        if (arg0->owner == arg1->subject.object) {
            arg0->owner = arg1->unk_04.object;
            arg0->generation = arg1->unk_09;
        } else if (arg0->owner == arg1->unk_04.object) {
            // RULE-EXCEPTION: copy, after sb $t0,68($a0) the ROM leaves by a branch of its own, with a nop in its delay slot; with
            // arg0 the store moves into that slot
            Game185560RenderActor *dst = arg0;

            dst->owner = arg1->subject.object;
            dst->generation = arg1->unk_08;
        }
    } else if (arg2 == 0) {
        void *id = arg1->subject.object;

        if ((id == arg0->owner) || (arg1->unk_04.key == arg0->generation)) {
            arg0->owner = NULL;
            arg0->generation = 0;
        }
    }
}

/* This unit's complete .data section, 0x8008ADD0-0x8008AFCC plus end-of-object
 * padding to 0x8008AFD0. Evidence: docs/evidence/data-layout/game_185560_data.md
 */
s32 func_1518A5F4(void *);
s32 func_1518A914(void *, Game185560RenderActor *);

Gfx gDisplayListEffectSetupDL[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx gDisplayListEffectEndDL[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

s32 (*gDisplayListEffectUpdateCallbacks[])(void *) = {
    (Game185560Callback)display_list_effect_move,
    (Game185560Callback)func_1518A5F4,
    (s32 ( *)(void*))func_15158AFC,
};

Game185560DrawCallback gDisplayListEffectMatrixCallbacks[] = {
    (Game185560DrawCallback)func_1515858C,
    func_1518A914,
    (Game185560DrawCallback)func_15158920,
};

Game185560Matrix D_8008AE18 = { {
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f,
} };

/* Unreferenced by native code; eight zero bytes before the geometry lists. */
s32 D_8008AE58[] = { 0, 0 };

Gfx D_8008AE60[] = {
    gsDPPipeSync(),
    gsSPVertex(D_800A6080, 5, 0),
    gsSP1Triangle(0, 1, 2, 0),
    gsSP1Triangle(0, 2, 3, 0),
    gsSP1Triangle(0, 3, 1, 0),
    gsSP1Triangle(1, 4, 2, 0),
    gsSP1Triangle(2, 4, 3, 0),
    gsSP1Triangle(3, 4, 1, 0),
    gsSPEndDisplayList(),
};

Gfx D_8008AEA8[] = {
    gsDPPipeSync(),
    gsSPVertex(D_800A60D0, 4, 0),
    gsSP1Triangle(0, 1, 2, 0),
    gsSP1Triangle(0, 3, 1, 0),
    gsSP1Triangle(1, 3, 2, 0),
    gsSP1Triangle(2, 3, 0, 0),
    gsSPEndDisplayList(),
};

Gfx D_8008AEE0[] = {
    gsDPPipeSync(),
    gsSPVertex(D_800A6110, 6, 0),
    gsSP1Triangle(0, 1, 5, 0),
    gsSP1Triangle(0, 5, 3, 0),
    gsSP1Triangle(0, 3, 4, 0),
    gsSP1Triangle(0, 4, 1, 0),
    gsSP1Triangle(5, 1, 2, 0),
    gsSP1Triangle(3, 5, 2, 0),
    gsSP1Triangle(4, 3, 2, 0),
    gsSP1Triangle(1, 4, 2, 0),
    gsSPEndDisplayList(),
};

Gfx D_8008AF38[] = {
    gsDPPipeSync(),
    gsSPVertex(D_800A6170, 5, 0),
    gsSP1Triangle(0, 1, 2, 0),
    gsSP1Triangle(0, 2, 3, 0),
    gsSP1Triangle(0, 3, 1, 0),
    gsSP1Triangle(1, 4, 2, 0),
    gsSP1Triangle(2, 4, 3, 0),
    gsSP1Triangle(3, 4, 1, 0),
    gsSPEndDisplayList(),
};

Gfx D_8008AF80[] = {
    gsDPPipeSync(),
    gsSPVertex(D_800A61C0, 4, 0),
    gsSP1Triangle(0, 1, 2, 0),
    gsSP1Triangle(0, 3, 1, 0),
    gsSP1Triangle(1, 3, 2, 0),
    gsSP1Triangle(2, 3, 0, 0),
    gsSPEndDisplayList(),
};

Gfx *D_8008AFB8[] = {
    D_8008AE60,
    D_8008AEA8,
    D_8008AF38,
    D_8008AF80,
    D_8008AEE0,
};
