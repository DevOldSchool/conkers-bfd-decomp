#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_vec.h"
#include "game_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_F2820.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_path_owner_lifecycles.md
 */

/* Type 0x46, 0xC8 bytes; tether_line_follow_joint and others read an owner in the payload. */
typedef struct GameF2820State {
    u8 pad00[0x10];
    s32 field10;            // bit 0: update
    s32 field14;
    f32 pos[3];
    f32 prev[3];
    s8 updateCallback;      // row of gTetherLineUpdateCallbacks, -1 for none
    u8 unk_31[3];
    f32 field34;
    u8 field_38;            // row of gTetherLineFreeLaterCallbacks, gTetherLineFreeCallbacks and gTetherLineEventCallbacks
    u8 unk_39[7];
    Vtx_t vtx[2][4];
    f32 fieldC0;
    u8 unk_C4[4];
} GameF2820State;

void *memcpy(void *, const void *, u32);

void *tether_line_create(void *arg0, s32 arg1) {
    GameF2820State *object;

    object = effect_create(0x46, 0, arg1 + 0xC8, 1, 0xFF, 1);
    if (object == 0) {
        return 0;
    }
    memcpy(object->pos, arg0, 0x24);
    {
        f32 delta[3];

        delta[0] = object->pos[0] - object->prev[0];
        delta[1] = object->pos[1] - object->prev[1];
        delta[2] = object->pos[2] - object->prev[2];
        object->fieldC0 = vector_length(delta);
    }
    object->field10 = 1;
    object->field14 = 0;
    return object;
}

void tether_line_free_later(void *arg0) {
    effect_free_later(arg0);
}
void tether_line_free(void *arg0) {
    effect_free(arg0);
}

void tether_line_call_free_later(GameF2820State *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->field_38;
    if ((s32)temp_v0 < 0) {
        temp_v0 = 0;
    } else if ((s32)temp_v0 >= 2) {
        temp_v0 = 0;
    }
    gTetherLineFreeLaterCallbacks[temp_v0](arg0);
}

void tether_line_call_free(GameF2820State *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->field_38;
    if ((s32)temp_v0 < 0) {
        temp_v0 = 0;
    } else if ((s32)temp_v0 >= 2) {
        temp_v0 = 0;
    }
    gTetherLineFreeCallbacks[temp_v0](arg0);
}
/* Call context: tether_line_free_later: unique active project prototype */
/* Call context: actor_detach_effect: unique active project prototype */

void tether_line_detach_and_free_later(GameF2820State *arg0) {
    actor_detach_effect(arg0, ((EffectOwner *)(arg0 + 1))->actor);
    tether_line_free_later(arg0);
}
/* Call context: tether_line_free: unique active project prototype */
/* Call context: actor_detach_effect: unique active project prototype */

void tether_line_detach_and_free(GameF2820State *arg0) {
    actor_detach_effect(arg0, ((EffectOwner *)(arg0 + 1))->actor);
    tether_line_free(arg0);
}

void tether_line_update(GameF2820State *arg0) {
    s32 result;
    u8 removed;
    f32 prevZ;
    f32 prevY;
    f32 prevX;
    Vec3f delta;
    s8 handler;

    if (arg0->field10 & 1) {
        removed = 0;
        handler = arg0->updateCallback;
        prevX = arg0->pos[0] - arg0->prev[0];
        prevY = arg0->pos[1] - arg0->prev[1];
        prevZ = arg0->pos[2] - arg0->prev[2];
        if (handler != -1) {
            result = gTetherLineUpdateCallbacks[handler]((u8 *)arg0);
            if (result == 0) {
                removed = 1;
            }
        }
        if (removed == 0) {
            delta.x = arg0->pos[0] - arg0->prev[0];
            delta.y = arg0->pos[1] - arg0->prev[1];
            delta.z = arg0->pos[2] - arg0->prev[2];
            if (delta.x != prevX || delta.y != prevY || delta.z != prevZ) {
                arg0->fieldC0 = vector_length(&delta);
            }
        }
        if (removed) {
            effect_destroy(arg0);
        }
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *tether_line_draw(Gfx *gdl, void *arg1, s16 arg2) {
    GameF2820State *obj = arg1;
    u8 flag;
    Vtx_t *vtx;
    Vec3f *camera;
    Vec3f delta;
    Vec3f toCamera;
    Vec3f normal;
    f32 lengthSquared;
    f32 scale;
    s32 t;

    if (obj->field10 & 1) {
        flag = 1;
        vtx = obj->vtx[gFrameBufferIndex];
        camera = &gCameras[arg2].position;
        gdl = render_set_geometry_mode(gdl, 1, 0x600);
        gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[54], 0, 0, 0, 0, 0x36, 0, 0, &flag, 3);
        if (gCameras[arg2].specialFlags & 1) {
            gdl = render_set_env_color(gdl, gViewEnvironmentColors[arg2][0], gViewEnvironmentColors[arg2][1],
                                       gViewEnvironmentColors[arg2][2], 0xFF, &flag);
            gdl = render_set_prim_color(gdl, 0xF2, 0, gViewPrimitiveColors[arg2][0], gViewPrimitiveColors[arg2][1],
                                        gViewPrimitiveColors[arg2][2], 0xFF, &flag);
            gdl = render_set_combine_mode(gdl, 0x1E, &flag);
        } else {
            gdl = render_set_env_color(gdl, 0, 0, 0, 0, &flag);
            gdl = render_set_prim_color(gdl, 0, 0, 0, 0, 0, 0, &flag);
            gdl = render_set_combine_mode(gdl, 0x13, &flag);
        }
        gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[1][0] | gRenderModes[1][1], &flag);
        delta.x = obj->prev[0] - obj->pos[0];
        delta.y = obj->prev[1] - obj->pos[1];
        delta.z = obj->prev[2] - obj->pos[2];
        toCamera.x = obj->prev[0] - camera->x;
        toCamera.y = obj->prev[1] - camera->y;
        toCamera.z = obj->prev[2] - camera->z;
        normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
        normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
        normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
        lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
        if (lengthSquared == 0.0f) {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        } else {
            scale = 8.4f / sqrtf(lengthSquared);
            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        }
        t = obj->fieldC0 * obj->field34 * 64.0f;
        vtx->ob[0] = obj->prev[0] + normal.x;
        vtx->ob[1] = obj->prev[1] + normal.y;
        vtx->ob[2] = obj->prev[2] + normal.z;
        vtx->tc[0] = 0;
        vtx->tc[1] = 0;
        vtx++;
        vtx->ob[0] = obj->prev[0] - normal.x;
        vtx->ob[1] = obj->prev[1] - normal.y;
        vtx->ob[2] = obj->prev[2] - normal.z;
        vtx->tc[0] = 0x3C0;
        vtx->tc[1] = 0;
        vtx++;
        vtx->ob[0] = obj->pos[0] - normal.x;
        vtx->ob[1] = obj->pos[1] - normal.y;
        vtx->ob[2] = obj->pos[2] - normal.z;
        vtx->tc[0] = 0x3C0;
        vtx->tc[1] = t;
        vtx++;
        vtx->ob[0] = obj->pos[0] + normal.x;
        vtx->ob[1] = obj->pos[1] + normal.y;
        vtx->ob[2] = obj->pos[2] + normal.z;
        vtx->tc[0] = 0;
        vtx->tc[1] = t;
        vtx++;
        gSPVertex(gdl++, (Vtx *)(vtx - 4), 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 0, 2, 3, 0);
    }
    return gdl;
}
s32 tether_line_follow_actor(GameF2820State *arg0) {
    void **temp_v1;

    temp_v1 = (void **)(arg0 + 1);
    if (((EffectOwner *)(arg0 + 1))->actor->interaction_state == 0) {
        return 0;
    }
    arg0->prev[0] = *(f32 *)((u8 *)*temp_v1 + 0x14);
    arg0->prev[1] = *(f32 *)((u8 *)*temp_v1 + 0x18);
    arg0->prev[2] = *(f32 *)((u8 *)*temp_v1 + 0x1C);
    return 1;
}
void matrix_transform_offset(const f32 *, f32 *, s32);

/* What lies behind the state with update callback 1; actor_start_effect_tether_line makes it. It begins like an EffectOwner. */
typedef struct GameF2820Joint {
    Actor *actor;
    u8 actorKey;            // the actor's unique_id
    u8 joint;
    u8 unk_06[2];
    Vec3f offset;           // from the joint
} GameF2820Joint;           // size 0x14

s32 tether_line_follow_joint(GameF2820State *arg0) {
    f32 (*jointMatrices)[4][4];
    GameF2820Joint *temp_v0;
    Actor *actor;

    temp_v0 = (GameF2820Joint *)(arg0 + 1);
    if (temp_v0->actor->interaction_state == 0) {
        return 0;
    }
    actor = temp_v0->actor;
    if (actor->unique_id != temp_v0->actorKey) {
        return 0;
    }
    jointMatrices = actor->jointMatrices;
    if (jointMatrices == 0) {
        arg0->prev[0] = actor->x_position;
        arg0->prev[1] = temp_v0->actor->y_position;
        arg0->prev[2] = temp_v0->actor->z_position;
    } else {
        matrix_transform_offset(&temp_v0->offset.x, arg0->prev,
                      (s32)jointMatrices[temp_v0->joint]);
    }
    return 1;
}
s32 actor_control_attached_effects(void *arg0, s16 arg1, s32 arg2, s32 arg3);

void func_150C5C74(void *arg0) {
    actor_control_attached_effects(arg0, 0x15, 1, 0);
}
void func_150C5C9C(void *arg0) {
    actor_control_attached_effects(arg0, 0x15, 2, 0);
}

void tether_line_call_event(GameF2820State *arg0, void *arg1, u8 arg2) {
    void (*temp_v0)(void *, void *, u8);

    temp_v0 = gTetherLineEventCallbacks[arg0->field_38];
    if (temp_v0 != 0) {
        temp_v0(arg0, arg1, arg2);
    }
}

void tether_line_follow_owner_event(GameF2820State *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_v0;
    EffectOwner *temp_a3 = (EffectOwner *)(arg0 + 1);

    temp_v0 = arg2;
    if (temp_v0 == 0) {
        if (arg1->subject.address == (s32)temp_a3->actor ||
            (arg1->unk_04.key == temp_a3->actorKey)) {
            effect_destroy((u8 *)arg0);
        }
    } else if (temp_v0 == 0x2D) {
        if ((s32)temp_a3->actor == arg1->subject.address) {
            temp_a3->actor = (Actor *)arg1->unk_04.address;
            temp_a3->actorKey = arg1->unk_09;
        } else if ((s32)temp_a3->actor == arg1->unk_04.address) {
            temp_a3->actor = (Actor *)arg1->subject.address;
            temp_a3->actorKey = arg1->unk_08;
        }
    }
}

/*
 * This unit's complete .data section, 0x80088760-0x800887D0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

s32 (*gTetherLineUpdateCallbacks[])(u8 *) = {
    (s32 (*)(u8 *))tether_line_follow_actor,
    (s32 (*)(u8 *))tether_line_follow_joint,
};

Gfx gTetherLineSetupDL[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsDPSetConvert(0, 0, 0, 0, 0, 255),
    gsSPEndDisplayList(),
};

Gfx gTetherLineEndDL[] = {
    gsDPPipeSync(),
    gsSPTexture(0, 0, 0, 0, 0),
    gsDPPipeSync(),
    gsDPSetConvert(175, -33, 7, 222, 114, 42),
    gsSPEndDisplayList(),
};

void (*gTetherLineFreeLaterCallbacks[])(void *) = { tether_line_free_later, (void ( *)(void*))tether_line_detach_and_free_later };
void (*gTetherLineFreeCallbacks[])(void *) = { tether_line_free, (void ( *)(void*))tether_line_detach_and_free };
void (*gTetherLineEventCallbacks[])(void *, void *, u8) = { NULL, (void (*)(void *, void *, u8))tether_line_follow_owner_event };
