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
 * Reviewed source unit: src/game/effects/trails/tether_lines.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_path_owner_lifecycles.md
 */

/* Type 0x46, 0xC8 bytes; tether_line_follow_joint and others read an owner in the payload. */
typedef struct TetherLine {
    u8 unk_0[0x10];
    s32 flags;              // bit 0: update
    s32 unk_14;
    f32 anchor[3];
    f32 endpoint[3];
    s8 updateCallback;      // row of gTetherLineUpdateCallbacks, -1 for none
    u8 unk_31[3];
    f32 textureScale;
    u8 callbackSet;        // row of gTetherLineFreeLaterCallbacks, gTetherLineFreeCallbacks and gTetherLineEventCallbacks
    u8 unk_39[7];
    Vtx_t vtx[2][4];
    f32 length;
    u8 unk_C4[4];
} TetherLine;

void *memcpy(void *, const void *, u32);

void *tether_line_create(void *params, s32 payloadSize) {
    TetherLine *line;

    line = effect_create(0x46, 0, payloadSize + 0xC8, 1, 0xFF, 1);
    if (line == 0) {
        return 0;
    }
    memcpy(line->anchor, params, 0x24);
    {
        f32 delta[3];

        delta[0] = line->anchor[0] - line->endpoint[0];
        delta[1] = line->anchor[1] - line->endpoint[1];
        delta[2] = line->anchor[2] - line->endpoint[2];
        line->length = vector_length(delta);
    }
    line->flags = 1;
    line->unk_14 = 0;
    return line;
}

void tether_line_free_later(void *line) {
    effect_free_later(line);
}
void tether_line_free(void *line) {
    effect_free(line);
}

void tether_line_call_free_later(TetherLine *line) {
    s32 callbackSet;

    callbackSet = line->callbackSet;
    if ((s32)callbackSet < 0) {
        callbackSet = 0;
    } else if ((s32)callbackSet >= 2) {
        callbackSet = 0;
    }
    gTetherLineFreeLaterCallbacks[callbackSet](line);
}

void tether_line_call_free(TetherLine *line) {
    s32 callbackSet;

    callbackSet = line->callbackSet;
    if ((s32)callbackSet < 0) {
        callbackSet = 0;
    } else if ((s32)callbackSet >= 2) {
        callbackSet = 0;
    }
    gTetherLineFreeCallbacks[callbackSet](line);
}
/* Call context: tether_line_free_later: unique active project prototype */
/* Call context: actor_detach_effect: unique active project prototype */

void tether_line_detach_and_free_later(TetherLine *line) {
    actor_detach_effect(line, ((EffectOwner *)(line + 1))->actor);
    tether_line_free_later(line);
}
/* Call context: tether_line_free: unique active project prototype */
/* Call context: actor_detach_effect: unique active project prototype */

void tether_line_detach_and_free(TetherLine *line) {
    actor_detach_effect(line, ((EffectOwner *)(line + 1))->actor);
    tether_line_free(line);
}

void tether_line_update(TetherLine *line) {
    s32 result;
    u8 removed;
    f32 prevZ;
    f32 prevY;
    f32 prevX;
    Vec3f delta;
    s8 handler;

    if (line->flags & 1) {
        removed = 0;
        handler = line->updateCallback;
        prevX = line->anchor[0] - line->endpoint[0];
        prevY = line->anchor[1] - line->endpoint[1];
        prevZ = line->anchor[2] - line->endpoint[2];
        if (handler != -1) {
            result = gTetherLineUpdateCallbacks[handler]((u8 *)line);
            if (result == 0) {
                removed = 1;
            }
        }
        if (removed == 0) {
            delta.x = line->anchor[0] - line->endpoint[0];
            delta.y = line->anchor[1] - line->endpoint[1];
            delta.z = line->anchor[2] - line->endpoint[2];
            if (delta.x != prevX || delta.y != prevY || delta.z != prevZ) {
                line->length = vector_length(&delta);
            }
        }
        if (removed) {
            effect_destroy(line);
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

Gfx *tether_line_draw(Gfx *gdl, void *object, s16 view) {
    TetherLine *line = object;
    u8 flag;
    Vtx_t *vtx;
    Vec3f *camera;
    Vec3f delta;
    Vec3f toCamera;
    Vec3f normal;
    f32 lengthSquared;
    f32 scale;
    s32 t;

    if (line->flags & 1) {
        flag = 1;
        vtx = line->vtx[gFrameBufferIndex];
        camera = &gCameras[view].position;
        gdl = render_set_geometry_mode(gdl, 1, 0x600);
        gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[54], 0, 0, 0, 0, 0x36, 0, 0, &flag, 3);
        if (gCameras[view].specialFlags & 1) {
            gdl = render_set_env_color(gdl, gViewEnvironmentColors[view][0], gViewEnvironmentColors[view][1],
                                       gViewEnvironmentColors[view][2], 0xFF, &flag);
            gdl = render_set_prim_color(gdl, 0xF2, 0, gViewPrimitiveColors[view][0], gViewPrimitiveColors[view][1],
                                        gViewPrimitiveColors[view][2], 0xFF, &flag);
            gdl = render_set_combine_mode(gdl, 0x1E, &flag);
        } else {
            gdl = render_set_env_color(gdl, 0, 0, 0, 0, &flag);
            gdl = render_set_prim_color(gdl, 0, 0, 0, 0, 0, 0, &flag);
            gdl = render_set_combine_mode(gdl, 0x13, &flag);
        }
        gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[1][0] | gRenderModes[1][1], &flag);
        delta.x = line->endpoint[0] - line->anchor[0];
        delta.y = line->endpoint[1] - line->anchor[1];
        delta.z = line->endpoint[2] - line->anchor[2];
        toCamera.x = line->endpoint[0] - camera->x;
        toCamera.y = line->endpoint[1] - camera->y;
        toCamera.z = line->endpoint[2] - camera->z;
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
        t = line->length * line->textureScale * 64.0f;
        vtx->ob[0] = line->endpoint[0] + normal.x;
        vtx->ob[1] = line->endpoint[1] + normal.y;
        vtx->ob[2] = line->endpoint[2] + normal.z;
        vtx->tc[0] = 0;
        vtx->tc[1] = 0;
        vtx++;
        vtx->ob[0] = line->endpoint[0] - normal.x;
        vtx->ob[1] = line->endpoint[1] - normal.y;
        vtx->ob[2] = line->endpoint[2] - normal.z;
        vtx->tc[0] = 0x3C0;
        vtx->tc[1] = 0;
        vtx++;
        vtx->ob[0] = line->anchor[0] - normal.x;
        vtx->ob[1] = line->anchor[1] - normal.y;
        vtx->ob[2] = line->anchor[2] - normal.z;
        vtx->tc[0] = 0x3C0;
        vtx->tc[1] = t;
        vtx++;
        vtx->ob[0] = line->anchor[0] + normal.x;
        vtx->ob[1] = line->anchor[1] + normal.y;
        vtx->ob[2] = line->anchor[2] + normal.z;
        vtx->tc[0] = 0;
        vtx->tc[1] = t;
        vtx++;
        gSPVertex(gdl++, (Vtx *)(vtx - 4), 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 0, 2, 3, 0);
    }
    return gdl;
}
s32 tether_line_follow_actor(TetherLine *line) {
    void **owner;

    owner = (void **)(line + 1);
    if (((EffectOwner *)(line + 1))->actor->interaction_state == 0) {
        return 0;
    }
    line->endpoint[0] = *(f32 *)((u8 *)*owner + 0x14);
    line->endpoint[1] = *(f32 *)((u8 *)*owner + 0x18);
    line->endpoint[2] = *(f32 *)((u8 *)*owner + 0x1C);
    return 1;
}
void matrix_transform_offset(const f32 *, f32 *, s32);

/* What lies behind the state with update callback 1; actor_start_effect_tether_line makes it. It begins like an EffectOwner. */
typedef struct TetherLineJoint {
    Actor *actor;
    u8 actorKey;            // the actor's unique_id
    u8 joint;
    u8 unk_06[2];
    Vec3f offset;           // from the joint
} TetherLineJoint;           // size 0x14

s32 tether_line_follow_joint(TetherLine *line) {
    f32 (*jointMatrices)[4][4];
    TetherLineJoint *attachment;
    Actor *actor;

    attachment = (TetherLineJoint *)(line + 1);
    if (attachment->actor->interaction_state == 0) {
        return 0;
    }
    actor = attachment->actor;
    if (actor->unique_id != attachment->actorKey) {
        return 0;
    }
    jointMatrices = actor->jointMatrices;
    if (jointMatrices == 0) {
        line->endpoint[0] = actor->x_position;
        line->endpoint[1] = attachment->actor->y_position;
        line->endpoint[2] = attachment->actor->z_position;
    } else {
        matrix_transform_offset(&attachment->offset.x, line->endpoint,
                                (s32)jointMatrices[attachment->joint]);
    }
    return 1;
}
s32 actor_control_attached_effects(void *arg0, s16 arg1, s32 arg2, s32 arg3);

void actor_enable_tether_lines(void *actor) {
    actor_control_attached_effects(actor, 0x15, 1, 0);
}
void actor_disable_tether_lines(void *actor) {
    actor_control_attached_effects(actor, 0x15, 2, 0);
}

void tether_line_call_event(TetherLine *line, void *event, u8 code) {
    void (*callback)(void *, void *, u8);

    callback = gTetherLineEventCallbacks[line->callbackSet];
    if (callback != 0) {
        callback(line, event, code);
    }
}

void tether_line_follow_owner_event(TetherLine *line, EffectEvent *event, u8 code) {
    s32 eventCode;
    EffectOwner *owner = (EffectOwner *)(line + 1);

    eventCode = code;
    if (eventCode == 0) {
        if (event->subject.address == (s32)owner->actor ||
            (event->unk_04.key == owner->actorKey)) {
            effect_destroy((u8 *)line);
        }
    } else if (eventCode == 0x2D) {
        if ((s32)owner->actor == event->subject.address) {
            owner->actor = (Actor *)event->unk_04.address;
            owner->actorKey = event->unk_09;
        } else if ((s32)owner->actor == event->unk_04.address) {
            owner->actor = (Actor *)event->subject.address;
            owner->actorKey = event->unk_08;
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
