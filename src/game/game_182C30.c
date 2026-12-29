#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_182C30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_indexed_controller_view_worklist.md
 */

typedef struct Game182C30Effect {
    EffectLink link;
    u8 padC[2];
    s16 fieldE;
    u8 field10;
    u8 field11;
    u8 field12;
    u8 pad13;
    PointLight *field14;
    Mtx matrices[2];
    f32 field98;
} Game182C30Effect;

s32 shared_model_load(s32); /* extern */

Game182C30Effect *action_marker_create(s32 arg0, s32 arg1) {
    Game182C30Effect *effect;

    effect = effect_create(0x50, 0, 0xA0, 1, arg1, 1);
    if (effect == 0) {
        return effect;
    }
    effect->field10 = arg0;
    effect->field11 = 0;
    effect->field14 = 0;
    effect->field98 = 0.0f;
    shared_model_load(0xA6);
    return effect;
}
void *action_marker_find(s32);

void action_marker_show(s32 arg0, s32 arg1, f32 arg2) {
    Game182C30Effect *effect;

    effect = action_marker_find(arg0);
    if (effect == 0) {
        effect = action_marker_create(arg0, 0xFF);
    }
    if (effect != 0) {
        effect->field98 = arg2;
        if ((&D_800CC37D)[arg0 * 0x32C] != 0) {
            effect->fieldE = 0;
            effect->field11 = 0;
            return;
        }
        effect->field11 = 3;
        effect->fieldE = (s16)arg1;
    }
}
void sound_play_with_pan(s32, s32, s32, s32, s32);
PointLight *point_light_create(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

void action_marker_update(Game182C30Effect *arg0) {
    u32 index;
    Actor *actor;
    u8 *owner;
    s32 kind;
    s32 timer;

    actor = (Actor *)((u8 *)gActors + (u8)arg0->field10 * 0x32C);
    index = (u8)arg0->field10;
    switch (arg0->field11) {
    case 0:
        owner = (u8 *)gActors[index].extension;
        if (owner != NULL) {
            kind = owner[0x75];
        } else {
            kind = 0;
        }
        if (!(kind & 0x80) && kind != 0x2A && kind != 0x2B && (kind != 0x42 || !(gKnownActionsLastByte & 4)) &&
            kind != 0x2C && owner[0x197] == 0 && kind != 0 && kind != 0x1F && actor->in_water == 0) {
            arg0->field11 = 1;
            arg0->fieldE = 0x78;
            sound_play_with_pan(0x1EB, 0x7FFF, 0x40, 0, 0);
        } else if (arg0->field14 != NULL) {
            point_light_free(arg0->field14);
            arg0->field14 = NULL;
        }
        break;
    case 1:
        timer = arg0->fieldE;
        timer -= gFrameTicks;
        if (timer <= 0 || gActors[index].extension->availableAction == 0) {
            arg0->field11 = 2;
            timer = 0;
        }
        arg0->fieldE = timer;
        arg0->field12 += gFrameTicks * 2;
        if (arg0->field14 != NULL) {
            f32 height;

            if (gActors[index].extension->availableAction == 5) {
                height = 85.0f;
            } else {
                height = 0.0f;
            }
            arg0->field14->position[0] = actor->x_position;
            arg0->field14->position[1] =
                (actor->y_position + 160.0f + arg0->field98 + height) + math_sin_byte(arg0->field12) * 15.0f;
            arg0->field14->position[2] = actor->z_position;
        } else {
            arg0->field14 = point_light_create(0, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0);
        }
        break;
    case 2:
        if (gActors[index].extension->availableAction == 0) {
            arg0->field11 = 0;
        }
        if (arg0->field14 != NULL) {
            point_light_free(arg0->field14);
            arg0->field14 = NULL;
        }
        break;
    case 3:
        timer = arg0->fieldE;
        timer -= gFrameTicks;
        if (timer <= 0) {
            arg0->field11 = 2;
            arg0->fieldE = 0;
            break;
        }
        arg0->fieldE = timer;
        arg0->field12 += gFrameTicks * 2;
        if (arg0->field14 != NULL) {
            arg0->field14->position[0] = actor->x_position;
            arg0->field14->position[1] =
                (actor->y_position + 160.0f) + math_sin_byte(arg0->field12) * 15.0f;
            arg0->field14->position[2] = actor->z_position;
        } else {
            arg0->field14 = point_light_create(0, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0);
        }
        break;
    }
}
void *sprite_draw_end(void *);
void matrix_scale_rotate_translate_fixed(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);

Gfx *action_marker_draw(Gfx *gdl, Game182C30Effect *arg1, s16 arg2) {
    u8 state;
    Actor *actor;
    f32 angle;
    u8 index;
    f32 height;

    state = arg1->field11;
    index = arg1->field10;
    if (state == 1 || state == 3) {
        actor = &gActors[index];
        if (actor->extension->availableAction == 5) {
            height = 85.0f;
        } else {
            height = 0.0f;
        }
        angle = gCameras[arg2].viewYaw;
        gdl = sprite_draw_end(gdl);
        matrix_scale_rotate_translate_fixed((s32)&arg1->matrices[gFrameBufferIndex],
            0.0f, angle, 0.0f, 2.25f, 2.25f, 2.25f,
            actor->x_position,
            (actor->y_position + 160.0f + height + arg1->field98) + math_sin_byte(arg1->field12) * 15.0f,
            actor->z_position);
        gSPMatrix(gdl++, &arg1->matrices[gFrameBufferIndex], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPClearGeometryMode(gdl++, G_ZBUFFER);
        gSPDisplayList(gdl++, *D_800E03E0);
        gSPSetGeometryMode(gdl++, G_ZBUFFER);
    }
    return gdl;
}

extern void shared_model_release(s32 arg0);

void action_marker_free(Game182C30Effect *arg0) {
    Game182C30Effect *temp_a1;

    temp_a1 = arg0;
    if (temp_a1->field14 != 0) {
        point_light_free(temp_a1->field14);
    }
    effect_free_later(temp_a1);
    shared_model_release(0xA6);
}
/* Call context: action_marker_find: unique active project prototype */
void * action_marker_find(s32);

void func_15155F3C(void) {
    Game182C30Effect *effect;

    effect = action_marker_find(gDebugActorIndex);
    if (effect != 0) {
        if (effect->field11 == 2) {
            effect->field11 = 0;
            return;
        }
        if (effect->field11 == 3) {
            effect->field11 = 2;
        }
    }
}
void *action_marker_find(s32);                           /* extern */

void func_15155F90(void) {
    Game182C30Effect *temp_v0;

    temp_v0 = action_marker_find(gDebugActorIndex);
    if ((temp_v0 != 0) && (temp_v0->field11 == 3)) {
        temp_v0->field11 = 1U;
    }
}

void *action_marker_find(s32 arg0) {
    EffectLink *node;
    s32 i;

    for (i = 0; i < 2; i++) {
        for (node = gEffectLists[i][80]; node != 0; node = node->next) {
            if (arg0 == ((Game182C30Effect *)node)->field10) {
                return node;
            }
        }
    }
    return 0;
}

void action_marker_event(u8 *arg0, u8 **arg1, u8 arg2) {
    if (arg2 == 0) {
        s32 index = (Actor *)arg1[0] - gActors;

        if (index >= 0 && index < 25 && index == arg0[0x10]) {
            effect_destroy(arg0);
        }
    } else if (arg2 == 0x2D) {
        s32 first = (Actor *)arg1[0] - gActors;
        s32 second = (Actor *)arg1[1] - gActors;

        if (first >= 0 && first < 25 && second >= 0 && second < 25) {
            if (first == arg0[0x10]) {
                arg0[0x10] = second;
            } else if (second == arg0[0x10]) {
                arg0[0x10] = first;
            }
        }
    }
}

/*
 * This unit's complete .data section, one display list at
 * 0x8008AD30-0x8008AD40. Native code does not reference it; the word at
 * 0x8008C50C points at it, in a record that carries this unit's callbacks
 * action_marker_update and action_marker_draw.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gActionMarkerEndDL[] = {
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPEndDisplayList(),
};
