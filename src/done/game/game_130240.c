#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_130240.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

void func_15145EA4(s32 *, s32 *, s32, s32);
void *actor_find_attachment(void *, s32, s32);
s32 func_1514654C(void *, s32, s32, void **, void **, s32);

s32 func_15102D90(void *arg0) {
    struct127 *owner;
    Game130240Link *link;
    void *sources[2];
    void *targets[2];
    s16 index;

    link = (Game130240Link *)((BeamEffect *)arg0 + 1);
    owner = link->owner.actor;
    link->flags &= 0xFFFE;
    if ((owner->unique_id != link->owner.actorKey) || (owner->interaction_state == 0)) {
        return 0;
    }
    if ((owner->jointMatrices == NULL) || ((owner->hiddenViews & 0xF) == 0xF)) {
        return 1;
    }
    sources[0] = &((BeamEffect *)arg0)->position;
    sources[1] = &((BeamEffect *)arg0)->unk_40;
    targets[0] = &link->points[0];
    targets[1] = &link->points[1];
    index = link->part;
    if (index != -1) {
        void *node = actor_find_attachment(owner, index, 0);

        if (node == 0) {
            return 0;
        }
        if (func_1514654C(owner, (s32)node, link->unk_10,
                          sources, targets, 2) == 0) {
            return 0;
        }
    } else {
        // matrixOffset is in bytes, 0x40 for each joint.
        func_15145EA4((s32 *)sources, (s32 *)targets,
                      (s32)owner->jointMatrices + link->matrixOffset, 2);
    }
    link->flags |= 1;
    return 1;
}

typedef struct Game130240Vertex {
    s16 x, y, z, flags;
    u8 attributes[8];
} Game130240Vertex;

typedef struct Game130240Ribbon {
    u8 unk_0[0x14];
    u8 flags;
    u8 unk_15[3];
    Vec3f start, end;
} Game130240Ribbon;

typedef struct Game130240Trail {
    u8 unk_0[0x2C];
    f32 halfWidth;
    f32 fraction;
    u8 unk_34[0xC0 - 0x34];
    Game130240Vertex vertexTemplate[4];
    Game130240Vertex *vertices[4];
    Game130240Ribbon ribbon;
} Game130240Trail;

void *memcpy(void *, const void *, u32);
Vec3f *camera_get_position(s32);
void func_15145548(void *, void *, void *, void *, f32 *);
void func_151D5D60(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void *func_15102EB8(Game130240Trail *trail, s16 arg1) {
    Vec3f *camera;
    Vec3f endpoint;
    Vec3f delta;
    f32 scale;
    Vec3f point;
    f32 nx, ny, nz;
    f32 dx, dy, dz;
    Game130240Vertex *vertices;
    void *result;
    f32 parameter;
    f32 lengthSquared;
    u8 fresh;
    Game130240Ribbon *ribbon;

    camera = camera_get_position(arg1);
    if (!(trail->ribbon.flags & 1)) {
        return NULL;
    }
    func_151D5D60(trail->vertices, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(trail->vertices[arg1], trail->vertexTemplate, 0x40);
            memcpy(trail->vertices[arg1] + 4, trail->vertexTemplate, 0x40);
        }
        ribbon = &trail->ribbon;
    } else {
        return NULL;
    }
    endpoint.x = ribbon->start.x + (ribbon->end.x - ribbon->start.x) * trail->fraction;
    endpoint.y = ribbon->start.y + (ribbon->end.y - ribbon->start.y) * trail->fraction;
    endpoint.z = ribbon->start.z + (ribbon->end.z - ribbon->start.z) * trail->fraction;
    delta.x = endpoint.x - ribbon->start.x;
    delta.y = endpoint.y - ribbon->start.y;
    delta.z = endpoint.z - ribbon->start.z;
    func_15145548(&ribbon->start, &delta, camera, &point, &parameter);
    dx = point.x - camera->x;
    dy = point.y - camera->y;
    dz = point.z - camera->z;
    nx = delta.y * dz - dy * delta.z;
    ny = delta.z * dx - dz * delta.x;
    nz = delta.x * dy - dx * delta.y;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nz = ny = nx = 0.0f;
    } else {
        scale = trail->halfWidth / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = (s32)(ribbon->start.x + nx);
    vertices->y = (s32)(ribbon->start.y + ny);
    vertices->z = (s32)(ribbon->start.z + nz);
    vertices->flags = 0;
    vertices++;
    vertices->x = (s32)(endpoint.x + nx);
    vertices->y = (s32)(endpoint.y + ny);
    vertices->z = (s32)(endpoint.z + nz);
    vertices->flags = 0;
    vertices++;
    vertices->x = (s32)(endpoint.x - nx);
    vertices->y = (s32)(endpoint.y - ny);
    vertices->z = (s32)(endpoint.z - nz);
    vertices->flags = 0;
    vertices++;
    vertices->x = (s32)(ribbon->start.x - nx);
    vertices->y = (s32)(ribbon->start.y - ny);
    vertices->z = (s32)(ribbon->start.z - nz);
    vertices->flags = 0;
    return result;
}


typedef struct Game130240Descriptor {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 timer;
    s32 frame;
    s32 frameSpeed;
    u8 color14[4];
    u8 color18[4];
    u8 intensity;
    u8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 field22;
    f32 field24;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 gravity;
    s32 flags;
    s32 visibility;
    u8 field60;
    u8 field61;
    s8 updateCallback;
    s8 expiredCallback;
    s8 drawCallback;
    s8 callbackSet;
    u8 viewMask;
    u8 pad67[9];
} Game130240Descriptor;

void *func_15130374(s32, u8, s32, u8, s32);
/* This unit's complete .data section, a four-entry kind table at
 * 0x80088BD0-0x80088BE0 indexed by func_150ADA20() & 3.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 D_80088BD0[] = { 0x60, 0x61, 0x62, 0x63 };

// arg5 is a u8: its home byte is read with lbu 0xB7($sp) at 0x1510340C; callers pass u8 values (func_151C0698 reloads lbu 0x31B at 0x151C108C).
void func_15103254(s32 arg0, s32 arg1, f32 arg2, Vec3f *arg3,
                   s32 arg4, u8 arg5, s32 group) {
    s32 index;
    Game130240Descriptor descriptor;
    s32 second;
    s32 first;

    index = func_150ADA20() & 3;
    descriptor.texture = D_80088BD0[index];
    descriptor.modes = 0x2203;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0x20000;
    descriptor.timer = (s16)arg0 + 1;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.color14[0] = 0xFF;
    descriptor.color14[1] = 0xFF;
    descriptor.color14[2] = 0xFF;
    descriptor.color14[3] = 0xFF;
    descriptor.color18[0] = 0xFF;
    descriptor.color18[1] = 0xFF;
    descriptor.color18[2] = 0xFF;
    descriptor.color18[3] = ((u8 *)&arg1)[3];
    descriptor.intensity = 0xFF;
    descriptor.halfHeight = arg2;
    descriptor.halfWidth = arg2;
    descriptor.position = *arg3;
    descriptor.fadeTime = 3;
    descriptor.fadeRate = 0x55;
    descriptor.field22 = 1;
    descriptor.offset.x = 0.0f;
    descriptor.offset.y = 0.0f;
    descriptor.offset.z = 0.0f;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    descriptor.gravity = 0.0f;
    descriptor.field24 = 1.0f;
    first = (func_150ADA20() & 1) ? 0x40 : 0;
    if (func_150ADA20() & 1) {
        second = 0x80;
    } else {
        second = 0;
    }
    descriptor.flags = second | 1 | first | 0x8000 | 0x4000 | 0x200 | 0x40000 | 0x800000;
    descriptor.field60 = 6;
    descriptor.field61 = 8;
    descriptor.updateCallback = -1;
    descriptor.expiredCallback = -1;
    descriptor.drawCallback = -1;
    descriptor.callbackSet = 0;
    descriptor.viewMask = ((u8 *)&arg4)[3];
    func_15130374((s32)&descriptor, 1, 0, arg5, group);
}
