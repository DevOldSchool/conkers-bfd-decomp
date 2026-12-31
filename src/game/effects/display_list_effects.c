#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/display_list_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_attachment_cores.md
 */

typedef struct DisplayListEffect {
    u8 unk_0[0x10];
    u8 flags;
    u8 unk_11;
    s8 updateCallback;
    s8 matrixCallback;
    s16 timer;
    u8 listIndex, unk_17;
    s32 state, geometrySet, geometryClear, presetIndex;
    u8 unk_28[3];
    u8 combine;
    s32 modeBits1, modeBits2;
    s8 primColorMode, envColorMode;
    u8 unk_36[2];
    u8 color0[4], color1[4];
    void *owner;
    u8 generation, attachmentMode;
    u8 unk_46[2];
    f32 position[3];
    u8 unk_54[4];
    u8 matrices[0x80];
    EffectLights attachments;
} DisplayListEffect;

void display_list_effect_release_lights(struct DisplayListEffect *);
void *display_list_effect_create_with_lights(void *params, s32 maxLights, s32 mask, u8 useType55,
                                              s32 payloadSize, u8 eventKey, s32 group);

void *memcpy(void *, const void *, u32);
void *light_alloc_array(s32);

void *display_list_effect_create_with_lights(void *params, s32 maxLights, s32 mask, u8 useType55,
                                              s32 payloadSize, u8 eventKey, s32 group) {
    s32 type;
    s32 view;
    DisplayListEffect *effect;

    if (useType55) {
        type = 0x55;
    } else {
        type = 0x37;
    }
    effect = effect_create(type, group, (s32)((u32)payloadSize + 0xF8U), 1, eventKey, 1);
    if (effect == 0) {
        return 0;
    }
    memcpy(&effect->flags, params, 0x44);
    effect->attachments.maxLights = maxLights;
    effect->attachments.mask = mask;
    effect->attachments.count = 0;
    for (view = 0; view < 4; view++) {
        effect->attachments.lights[view] = NULL;
    }
    effect->attachments.ambient = 0;
    if (maxLights != 0) {
        for (view = 0; view <= gViewLastIndex; view++) {
            effect->attachments.lights[view] = light_alloc_array(maxLights);
        }
        effect->attachments.ambient = light_alloc_ambient();
    }
    return effect;
}
void display_list_effect_create(void *params, u8 useType55, s32 payloadSize, u8 eventKey, s32 group) {
    display_list_effect_create_with_lights(params, 0, 0, useType55, payloadSize, eventKey, group);
}
typedef s32 (*DisplayListUpdateCallback)(void *);

void display_list_effect_update(DisplayListEffect *effect) {
    DisplayListEffect *p = effect;
    u8 destroy = 0;

    if (p->flags & 1) {
        p->timer = p->timer - gFrameTicks;
        if (p->timer < 0) {
            destroy = 1;
        }
    }
    if (destroy == 0) {
        s8 cb = p->updateCallback;
        if (cb != -1) {
            if (gDisplayListEffectUpdateCallbacks[cb](effect) == 0) {
                destroy = 1;
            }
        }
    }
    if (destroy) {
        effect_destroy(effect);
    }
}
typedef struct DisplayListEffectColor {
    s16 alpha, blue, green, red;
} DisplayListEffectColor;

typedef struct DisplayListEffectCommand {
    u32 opcode, data;
} DisplayListEffectCommand;

typedef s32 (*DisplayListMatrixCallback)(void *, DisplayListEffect *);
s32 *render_set_geometry_mode(s32 *, s32, s32);
void *render_set_env_color(void *, s32, s32, s32, s32, u8 *);
void *render_set_prim_color(void *, s32, s32, s32, s32, s32, s32, u8 *);
void *render_set_combine_mode(void *, u8, u8 *);
void *render_set_other_mode(void *, s32, s32, u8 *);
void effect_get_prim_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effect_get_env_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 effect_draw_lights(s32, void *, u8, s32, u8, s16, void *, u8, s32);

DisplayListEffectCommand *display_list_effect_draw(DisplayListEffectCommand *gdl, DisplayListEffect *effect,
    s32 view) {
    s32 callback;
    DisplayListEffectColor prim;
    DisplayListEffectColor env;
    u8 sync;
    s32 flags;
    s32 attached;

    sync = 1;
    callback = effect->matrixCallback;
    if (callback != -1 &&
         gDisplayListEffectMatrixCallbacks[callback]((u8 *) effect + (gFrameBufferIndex << 6) + 0x58, effect) == 0) {
        return gdl;
    }
    gdl = (DisplayListEffectCommand *) render_set_geometry_mode((s32 *) gdl, effect->geometrySet,
           effect->geometryClear);
    effect_get_prim_color(&prim.red, &prim.green, &prim.blue, &prim.alpha,
        effect->color1[0], effect->color1[1], effect->color1[2], effect->color1[3],
        effect->color0[0], effect->color0[1], effect->color0[2], effect->color0[3],
        255, (u8) effect->primColorMode);
    effect_get_env_color(&env.red, &env.green, &env.blue, &env.alpha,
        effect->color1[0], effect->color1[1], effect->color1[2], effect->color1[3],
        effect->color0[0], effect->color0[1], effect->color0[2], effect->color0[3],
        255, (u8) effect->envColorMode);
    gdl = render_set_env_color(gdl, env.red, env.green, env.blue, env.alpha, &sync);
    gdl = render_set_prim_color(gdl, 0, 0, prim.red, prim.green, prim.blue, prim.alpha, &sync);
    gdl = render_set_combine_mode(gdl, effect->combine, &sync);
    gdl = render_set_other_mode(gdl, effect->state | 0x80000 | 0x2000 | 0xC00 | effect->modeBits1 | effect->modeBits2,
                        gRenderModes[effect->presetIndex][0] | gRenderModes[effect->presetIndex][1], &sync);
    flags = effect->flags;
    if (flags & 2) {
        if (flags & 4) {
            attached = 1;
        } else {
            attached = 0;
        }
        gdl = (DisplayListEffectCommand *) effect_draw_lights((s32) gdl, &effect->attachments, effect->attachmentMode,
            (s32) effect->owner, effect->generation, *((s16 *) &view + 1), effect->position, attached, 0);
    }
    { DisplayListEffectCommand *command = gdl++; command->opcode = 0xDA380003; command->data = (u32)((u8 *)effect + (gFrameBufferIndex << 6) + 0x58); }
    { DisplayListEffectCommand *command = gdl++; command->opcode = 0xDE000000; command->data = (u32)gDisplayListEffectGeometry[effect->listIndex]; }
    return gdl;
}

typedef struct DisplayListTransform {
    u8 unk_0[0x48];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_54[0xA4];
    f32 angleXOrScale;
    f32 angleY;
    f32 angleZ;
    f32 scale;
} DisplayListTransform;

void matrix_to_fixed(void *, s32);
void matrix_rotate(void *, f32, f32, f32);

s32 display_list_effect_build_matrix(s32 dest, DisplayListTransform *effect) {
    f32 *rotation;
    f32 matrix[4][4];

    rotation = &effect->angleXOrScale;
    matrix_rotate(matrix, rotation[0], rotation[1], rotation[2]);
    matrix[3][0] = effect->x;
    matrix[3][1] = effect->y;
    matrix[3][2] = effect->z;
    matrix[0][0] *= rotation[3];
    matrix[0][1] *= rotation[3];
    matrix[0][2] *= rotation[3];
    matrix[1][0] *= rotation[3];
    matrix[1][1] *= rotation[3];
    matrix[1][2] *= rotation[3];
    matrix[2][0] *= rotation[3];
    matrix[2][1] *= rotation[3];
    matrix[2][2] *= rotation[3];
    matrix_to_fixed(matrix, dest);
    return 1;
}

typedef struct DisplayListMotion {
    Vec3f angle;
    f32 scale;
    Vec3f velocity;
    Vec3f angularVelocity;
    f32 acceleration;
    f32 damping;
} DisplayListMotion;

typedef struct MovingDisplayListEffect {
    u8 unk_0[0x48];
    Vec3f position;
    u8 unk_54[0xA4];
    DisplayListMotion motion;
} MovingDisplayListEffect;

s32 display_list_effect_move(MovingDisplayListEffect *effect) {
    DisplayListMotion *motion;
    Vec3f initialVelocity;
    u32 remaining;

    motion = &effect->motion;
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
        effect->position.x = effect->position.x +
            (initialVelocity.x + (0.5f * accelerationX) * gFrameTimeStep) * gFrameTimeStep;
        effect->position.y = effect->position.y +
            (initialVelocity.y + (0.5f * accelerationY) * gFrameTimeStep) * gFrameTimeStep;
        effect->position.z = effect->position.z +
            (initialVelocity.z + (0.5f * accelerationZ) * gFrameTimeStep) * gFrameTimeStep;
    }
    motion->angle.x = motion->angle.x + motion->angularVelocity.x * gFrameTimeStep;
    motion->angle.y = motion->angle.y + motion->angularVelocity.y * gFrameTimeStep;
    motion->angle.z = motion->angle.z + motion->angularVelocity.z * gFrameTimeStep;
    return 1;
}
typedef struct {
    f32 values[16];
} DisplayListEffectMatrix;

extern DisplayListEffectMatrix gDisplayListEffectIdentityMatrix;

s32 display_list_effect_build_scaled_matrix(s32 dest, DisplayListTransform *effect) {
    s32 node;
    f32 scale;
    DisplayListEffectMatrix matrix;

    node = dest;
    matrix = gDisplayListEffectIdentityMatrix;
    scale = effect->angleXOrScale * 0.003921569f;
    matrix.values[12] = effect->x;
    matrix.values[13] = effect->y;
    matrix.values[14] = effect->z;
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

void display_list_effect_release_lights(DisplayListEffect *effect) {
    s32 i;

    for (i = 0; i <= gViewLastIndex; i++) {
        if ((s32)effect->attachments.lights[i] != 0) {
            memory_set_tag((void *)(s32)effect->attachments.lights[i], 4);
        }
    }
    if ((s32)effect->attachments.ambient != 0) {
        memory_set_tag((void *)(s32)effect->attachments.ambient, 4);
    }
}
void display_list_effect_free_later(void *effect) {
    display_list_effect_release_lights(effect);
    effect_free_later(effect);
}
void display_list_effect_free(void *effect) {
    display_list_effect_release_lights(effect);
    effect_free(effect);
}
/* The payload that display_list_effect_fade_alpha fades an effect out with. */
typedef struct DisplayListFade {
    s16 time;               // once the timer is below this, alpha is at most timer * rate
    s32 rate;
} DisplayListFade;

s32 display_list_effect_fade_alpha(DisplayListEffect *effect) {
    s16 timer;
    s32 alpha;

    timer = effect->timer;
    if (timer < ((DisplayListFade *)(effect + 1))->time) {
        alpha = timer;
        alpha *= ((DisplayListFade *)(effect + 1))->rate;
        if (alpha < (s32)effect->color0[3]) {
            effect->color0[3] = (u8) alpha;
        }
    }
    return 1;
}
void display_list_effect_event(DisplayListEffect *effect, EffectEvent *event, u8 code) {
    if (code == 0x2D) {
        if (effect->owner == event->subject.object) {
            effect->owner = event->unk_04.object;
            effect->generation = event->unk_09;
        } else if (effect->owner == event->unk_04.object) {
            // RULE-EXCEPTION: copy, after sb $t0,68($a0) the ROM leaves by a branch of its own, with a nop in its delay slot; with
            // effect the store moves into that slot
            DisplayListEffect *dst = effect;

            dst->owner = event->subject.object;
            dst->generation = event->unk_08;
        }
    } else if (code == 0) {
        void *id = event->subject.object;

        if ((id == effect->owner) || (event->unk_04.key == effect->generation)) {
            effect->owner = NULL;
            effect->generation = 0;
        }
    }
}

/* This unit's complete .data section, 0x8008ADD0-0x8008AFCC plus end-of-object
 * padding to 0x8008AFD0. Evidence: docs/evidence/data-layout/game_185560_data.md
 */
s32 display_list_debris_update(void *);
s32 display_list_debris_build_matrix(void *, DisplayListEffect *);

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
    (DisplayListUpdateCallback)display_list_effect_move,
    (DisplayListUpdateCallback)display_list_debris_update,
    (s32 ( *)(void*))display_list_effect_fade_alpha,
};

DisplayListMatrixCallback gDisplayListEffectMatrixCallbacks[] = {
    (DisplayListMatrixCallback)display_list_effect_build_matrix,
    display_list_debris_build_matrix,
    (DisplayListMatrixCallback)display_list_effect_build_scaled_matrix,
};

DisplayListEffectMatrix gDisplayListEffectIdentityMatrix = { {
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f,
} };

/* Aligns the debris geometry lists in this combined unit. */
s32 gDebrisDisplayListAlignment[] = { 0, 0 };

Gfx gDebrisBipyramidDL[] = {
    gsDPPipeSync(),
    gsSPVertex(gDebrisBipyramidVertices, 5, 0),
    gsSP1Triangle(0, 1, 2, 0),
    gsSP1Triangle(0, 2, 3, 0),
    gsSP1Triangle(0, 3, 1, 0),
    gsSP1Triangle(1, 4, 2, 0),
    gsSP1Triangle(2, 4, 3, 0),
    gsSP1Triangle(3, 4, 1, 0),
    gsSPEndDisplayList(),
};

Gfx gDebrisTetrahedronDL[] = {
    gsDPPipeSync(),
    gsSPVertex(gDebrisTetrahedronVertices, 4, 0),
    gsSP1Triangle(0, 1, 2, 0),
    gsSP1Triangle(0, 3, 1, 0),
    gsSP1Triangle(1, 3, 2, 0),
    gsSP1Triangle(2, 3, 0, 0),
    gsSPEndDisplayList(),
};

Gfx gDisplayListEffectOctahedronDL[] = {
    gsDPPipeSync(),
    gsSPVertex(gDisplayListEffectOctahedronVertices, 6, 0),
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

Gfx gDebrisAltBipyramidDL[] = {
    gsDPPipeSync(),
    gsSPVertex(gDebrisAltBipyramidVertices, 5, 0),
    gsSP1Triangle(0, 1, 2, 0),
    gsSP1Triangle(0, 2, 3, 0),
    gsSP1Triangle(0, 3, 1, 0),
    gsSP1Triangle(1, 4, 2, 0),
    gsSP1Triangle(2, 4, 3, 0),
    gsSP1Triangle(3, 4, 1, 0),
    gsSPEndDisplayList(),
};

Gfx gDebrisAltTetrahedronDL[] = {
    gsDPPipeSync(),
    gsSPVertex(gDebrisAltTetrahedronVertices, 4, 0),
    gsSP1Triangle(0, 1, 2, 0),
    gsSP1Triangle(0, 3, 1, 0),
    gsSP1Triangle(1, 3, 2, 0),
    gsSP1Triangle(2, 3, 0, 0),
    gsSPEndDisplayList(),
};

Gfx *gDisplayListEffectGeometry[] = {
    gDebrisBipyramidDL,
    gDebrisTetrahedronDL,
    gDebrisAltBipyramidDL,
    gDebrisAltTetrahedronDL,
    gDisplayListEffectOctahedronDL,
};
