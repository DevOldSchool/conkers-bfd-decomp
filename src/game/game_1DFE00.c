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
 * Reviewed source unit: src/game/game_1DFE00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

void func_151B2950(u8 *arg0) {
    TimedEffect *owner;

    owner = ((Game1DF510Pair *)&((HoltenRopeEffect *)arg0)->link)->owner;
    if (owner != 0) {
        ((Game1DF510Grip *)(owner + 1))->effects[((Game1DF510Pair *)&((HoltenRopeEffect *)arg0)->link)->active] = 0;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct Game1DFE00Link {
    Actor *target;
    u8 id;
    u8 bone;
    u8 pad6[2];
    Vec3f start;
    Vec3f end;
    f32 width;
} Game1DFE00Link;

typedef struct Game1DFE00Beam {
    u8 pad0[0xE];
    s16 state;
    u8 pad10[4];
    u8 buffers[0x14];
    Game1DFE00Link link;
} Game1DFE00Beam;

void double_buffer_get(void *, s16, s32, void **, u8 *);
void matrix_transform_offset(const f32 *, f32 *, s32);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *rein_line_draw(Gfx *gdl, Game1DFE00Beam *arg1, s16 arg2) {
    Game1DFE00Link *link;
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
    link = &arg1->link;
    if (link->target->interaction_state == 0 || link->target->unique_id != link->id) {
        done = 1;
    }
    if (!done && link->target->jointMatrices != NULL) {
        double_buffer_get(arg1->buffers, arg2, 4 * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx == NULL) {
            return gdl;
        }
        matrix = (s32)&link->target->jointMatrices[link->bone];
        matrix_transform_offset((f32 *)&link->start, (f32 *)&start, matrix);
        matrix_transform_offset((f32 *)&link->end, (f32 *)&end, matrix);
        flag = 1;
        camera = &gCameras[arg2].position;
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
        arg1->state = -1;
    }
    return gdl;
}
void rein_line_event(s32 arg0, s32 arg1, u8 arg2) {
    effect_follow_owner_event(arg1, arg2, arg0 + 0x28, arg0 + 0x2C, arg0);
}
void reins_event(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 actor;
    s32 temp_v1;
    s32 replacement;
    EffectOwner *temp_v0;

    temp_v0 = (EffectOwner *)(arg0 + 1);
    if (arg2 == 0x2D) {
        temp_v1 = arg1->subject.address;
        actor = (s32)temp_v0[0].actor;
        if (temp_v1 == actor) {
            temp_v0[0].actor = (Actor *)arg1->unk_04.address;
            temp_v0[0].actorKey = arg1->unk_09;
        } else if ((replacement = arg1->unk_04.address) == actor) {
            temp_v0[0].actor = (Actor *)temp_v1;
            temp_v0[0].actorKey = arg1->unk_08;
        }
        replacement = arg1->unk_04.address;
        temp_v1 = arg1->subject.address;
        actor = (s32)temp_v0[1].actor;
        if (temp_v1 == actor) {
            temp_v0[1].actor = (Actor *)replacement;
            temp_v0[1].actorKey = arg1->unk_09;
            return;
        }
        if (replacement == actor) {
            temp_v0[1].actor = (Actor *)temp_v1;
            temp_v0[1].actorKey = arg1->unk_08;
        }
    }
}
s32 func_151B47D8(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

void func_151B2FA0(s32 arg0, s32 arg1, u8 arg2) {
    func_151B47D8(arg0, arg0 + 0x150, arg1, arg2);
}
