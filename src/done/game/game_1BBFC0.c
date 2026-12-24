#include "types.h"
#include "game_vec.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1BBFC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef struct Game1BBFC0Vertex {
    s16 x, y, z, flag;
    u8 other[8];
} Game1BBFC0Vertex;

typedef struct Game1BBFC0Motion {
    u8 unknown0[0x30];
    Vec3f velocity;
    f32 gravity;
    f32 drag;
    f32 unk_44;
    s16 unk_48;
    s16 unk_4A;
    f32 blend;
} Game1BBFC0Motion;

typedef struct Game1BBFC0Beam {
    u8 unknown0[0x2C];
    f32 width;
    f32 progress;
    Vec3f start;
    Vec3f end;
    u8 unknown4C[0x74];
    u8 vertexTemplate[0x40];
    u8 *buffers[1];
    u8 unknown104[0xC];
    Game1BBFC0Motion motion;
} Game1BBFC0Beam;

void *func_10022EC0(void *, const void *, u32);
void func_151D5D60(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void *func_1518EB10(Game1BBFC0Beam *arg0, s16 arg1) {
    Game1BBFC0Vertex *vertices;
    void *result;
    f32 progress;
    Vec3f tip;
    f32 dx, dy, dz;
    f32 vx, vy, vz;
    f32 nx, ny, nz;
    f32 lengthSquared;
    u8 fresh;
    Vec3f *eye;
    f32 scale;

    func_151D5D60(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(arg0->buffers[arg1], arg0->vertexTemplate, 0x40);
            func_10022EC0(arg0->buffers[arg1] + 0x40, arg0->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    progress = arg0->progress;
    dx = arg0->end.x - arg0->start.x;
    dy = arg0->end.y - arg0->start.y;
    dz = arg0->end.z - arg0->start.z;
    tip.x = arg0->start.x + dx * progress;
    tip.y = arg0->start.y + dy * progress;
    tip.z = arg0->start.z + dz * progress;
    eye = &D_800DBFF0[arg1].position;
    dx = tip.x - arg0->start.x;
    dy = tip.y - arg0->start.y;
    dz = tip.z - arg0->start.z;
    vx = arg0->start.x - eye->x;
    vy = arg0->start.y - eye->y;
    vz = arg0->start.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = arg0->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = arg0->start.x + nx;
    vertices->y = arg0->start.y + ny;
    vertices->z = arg0->start.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = arg0->start.x - nx;
    vertices->y = arg0->start.y - ny;
    vertices->z = arg0->start.z - nz;
    vertices->flag = 0;
    vertices++;
    dx = -dx;
    dy = -dy;
    dz = -dz;
    vx = tip.x - eye->x;
    vy = tip.y - eye->y;
    vz = tip.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = arg0->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = tip.x + nx;
    vertices->y = tip.y + ny;
    vertices->z = tip.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = tip.x - nx;
    vertices->y = tip.y - ny;
    vertices->z = tip.z - nz;
    vertices->flag = 0;
    return result;
}

s32 func_1518EF54(Game1BBFC0Beam *arg0) {
    Game1BBFC0Motion *motion = &arg0->motion;
    f32 dx;
    f32 dy;
    f32 dz;

    motion->velocity.x *= motion->drag;
    motion->velocity.y += motion->gravity * D_800BE9A4;
    motion->velocity.z *= motion->drag;
    dx = motion->velocity.x * D_800BE9A4;
    dy = motion->velocity.y * D_800BE9A4;
    dz = motion->velocity.z * D_800BE9A4;
    arg0->start.x += dx;
    arg0->start.y += dy;
    arg0->start.z += dz;
    arg0->end.x += dx;
    arg0->end.y += dy;
    arg0->end.z += dz;
    arg0->end.x = arg0->start.x + (arg0->end.x - arg0->start.x) * motion->blend;
    arg0->end.y = arg0->start.y + (arg0->end.y - arg0->start.y) * motion->blend;
    arg0->end.z = arg0->start.z + (arg0->end.z - arg0->start.z) * motion->blend;
    return 1;
}

s32 func_1518F058(BeamEffect *arg0) {
    // RULE-EXCEPTION: copy, the ROM keeps &D_800BE9A4 in $v1 and loads the return value early (li $v0,1); with arg0 it is $v0
    BeamEffect *base = arg0;
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_ft4;
    f32 temp_fv0;

    temp_fv0 = ((Game1BBFC0Motion *)(base + 1))->drag;
    ((Game1BBFC0Motion *)(base + 1))->velocity.x = (((Game1BBFC0Motion *)(base + 1))->velocity.x * temp_fv0);
    ((Game1BBFC0Motion *)(base + 1))->velocity.y = (((Game1BBFC0Motion *)(base + 1))->velocity.y + (((Game1BBFC0Motion *)(base + 1))->gravity * D_800BE9A4));
    ((Game1BBFC0Motion *)(base + 1))->velocity.z = (((Game1BBFC0Motion *)(base + 1))->velocity.z * temp_fv0);
    temp_fa0 = ((Game1BBFC0Motion *)(base + 1))->velocity.x * D_800BE9A4;
    temp_fa1 = ((Game1BBFC0Motion *)(base + 1))->velocity.y * D_800BE9A4;
    temp_ft4 = ((Game1BBFC0Motion *)(base + 1))->velocity.z * D_800BE9A4;
    base->position.x = base->position.x + temp_fa0;
    base->position.y = base->position.y + temp_fa1;
    base->position.z = base->position.z + temp_ft4;
    base->unk_40.x = base->unk_40.x + temp_fa0;
    base->unk_40.y = base->unk_40.y + temp_fa1;
    base->unk_40.z = base->unk_40.z + temp_ft4;
    return 1;
}
s32 func_1518F108(BeamEffect *arg0) {
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fv0 = arg0->height;
    temp_fv1 = ((Game1BBFC0Motion *)(arg0 + 1))->unk_44;
    temp_fa0 = arg0->width;
    arg0->height = (f32) (temp_fv0 - (temp_fv0 * temp_fv1));
    arg0->width = (f32) (temp_fa0 - (temp_fa0 * temp_fv1));
    if (arg0->timer < ((Game1BBFC0Motion *)(arg0 + 1))->unk_48) {
        arg0->alpha = (s8)(arg0->timer * ((Game1BBFC0Motion *)(arg0 + 1))->unk_4A);
    }
    return 1;
}
s32 func_1518F15C(BeamEffect *arg0) {
    f32 temp_fv0;

    temp_fv0 = arg0->height;
    arg0->height = (temp_fv0 - arg0->height * ((Game1BBFC0Motion *)(arg0 + 1))->unk_44);
    if (arg0->timer < ((Game1BBFC0Motion *)(arg0 + 1))->unk_48) {
        arg0->alpha = (s8)(arg0->timer * ((Game1BBFC0Motion *)(arg0 + 1))->unk_4A);
    }
    return 1;
}
