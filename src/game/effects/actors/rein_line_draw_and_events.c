#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_view.h"
#include "game_vec.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/rein_line_draw_and_events.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

void reins_clear_rope_slot(u8 *rope) {
    TimedEffect *owner;

    owner = ((ReinRopeLink *)&((HoltenRopeEffect *)rope)->link)->owner;
    if (owner != 0) {
        ((ReinsController *)(owner + 1))->effects[((ReinRopeLink *)&((HoltenRopeEffect *)rope)->link)->slot] = 0;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct ReinLineLink {
    Actor *target;
    u8 actorKey;
    u8 jointIndex;
    u8 unk_6[2];
    Vec3f start;
    Vec3f end;
    f32 width;
} ReinLineLink;

typedef struct ReinLineEffect {
    u8 unk_0[0xE];
    s16 timer;
    u8 unk_10[4];
    u8 buffers[0x14];
    ReinLineLink link;
} ReinLineEffect;

void double_buffer_get(void *, s16, s32, void **, u8 *);
void matrix_transform_offset(const f32 *, f32 *, s32);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *rein_line_draw(Gfx *gdl, ReinLineEffect *line, s16 view) {
    ReinLineLink *link;
    u8 done;
    u8 flag;
    Vtx_t *vtx;
    Vec3f *camera;
    Vec3f delta;
    Vec3f toCamera;
    f32 lengthSquared;
    Vec3f start;
    Vec3f end;
    Vec3f normal;
    s32 matrix;
    f32 scale;

    done = 0;
    link = &line->link;
    if (link->target->interaction_state == 0 || link->target->unique_id != link->actorKey) {
        done = 1;
    }
    if (!done && link->target->jointMatrices != NULL) {
        double_buffer_get(line->buffers, view, 4 * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx == NULL) {
            return gdl;
        }
        matrix = (s32)&link->target->jointMatrices[link->jointIndex];
        matrix_transform_offset((f32 *)&link->start, (f32 *)&start, matrix);
        matrix_transform_offset((f32 *)&link->end, (f32 *)&end, matrix);
        flag = 1;
        camera = &gCameras[view].position;
        gdl = render_set_geometry_mode(gdl, 0x200005, 0x60600);
        gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[54], 0, 0, 0, 0, 0x36, 0, 0, &flag, 3);
        gdl = render_set_env_color(gdl, 0xFF, 0xFF, 0xFF, 0xFF, &flag);
        gdl = render_set_prim_color(gdl, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, &flag);
        gdl = render_set_combine_mode(gdl, 0x2B, &flag);
        gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[5][0] | gRenderModes[5][1], &flag);
        delta.x = end.x - start.x;
        toCamera.x = delta.x * 0.5f + start.x - camera->x;
        delta.y = end.y - start.y;
        toCamera.y = delta.y * 0.5f + start.y - camera->y;
        delta.z = end.z - start.z;
        toCamera.z = delta.z * 0.5f + start.z - camera->z;
        normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
        normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
        normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
        lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
        if (lengthSquared == 0.0f) {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        } else {
            scale = link->width / sqrtf(lengthSquared);
            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        }
        vtx->ob[0] = end.x + normal.x;
        vtx->ob[1] = end.y + normal.y;
        vtx->ob[2] = end.z + normal.z;
        vtx->tc[0] = 0;
        vtx->tc[1] = 0;
        vtx++;
        vtx->ob[0] = end.x - normal.x;
        vtx->ob[1] = end.y - normal.y;
        vtx->ob[2] = end.z - normal.z;
        vtx->tc[0] = 0x3C0;
        vtx->tc[1] = 0;
        vtx++;
        vtx->ob[0] = start.x - normal.x;
        vtx->ob[1] = start.y - normal.y;
        vtx->ob[2] = start.z - normal.z;
        vtx->tc[0] = 0x3C0;
        vtx->tc[1] = 0x3C0;
        vtx++;
        vtx->ob[0] = start.x + normal.x;
        vtx->ob[1] = start.y + normal.y;
        vtx->ob[2] = start.z + normal.z;
        vtx->tc[0] = 0;
        vtx->tc[1] = 0x3C0;
        vtx++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 0, 2, 3, 0);
    }
    if (done) {
        line->timer = -1;
    }
    return gdl;
}
void rein_line_event(s32 line, s32 event, u8 code) {
    effect_follow_owner_event(event, code, line + 0x28, line + 0x2C, line);
}
void reins_event(TimedEffect *controller, EffectEvent *event, u8 code) {
    s32 actor;
    s32 subject;
    s32 replacement;
    EffectOwner *owners;

    owners = (EffectOwner *)(controller + 1);
    if (code == 0x2D) {
        subject = event->subject.address;
        actor = (s32)owners[0].actor;
        if (subject == actor) {
            owners[0].actor = (Actor *)event->unk_04.address;
            owners[0].actorKey = event->unk_09;
        } else if ((replacement = event->unk_04.address) == actor) {
            owners[0].actor = (Actor *)subject;
            owners[0].actorKey = event->unk_08;
        }
        replacement = event->unk_04.address;
        subject = event->subject.address;
        actor = (s32)owners[1].actor;
        if (subject == actor) {
            owners[1].actor = (Actor *)replacement;
            owners[1].actorKey = event->unk_09;
            return;
        }
        if (replacement == actor) {
            owners[1].actor = (Actor *)subject;
            owners[1].actorKey = event->unk_08;
        }
    }
}
s32 holten_rope_resolve_joint_end(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

void reins_resolve_rope_end(s32 rope, s32 position, u8 primary) {
    holten_rope_resolve_joint_end(rope, rope + 0x150, position, primary);
}
