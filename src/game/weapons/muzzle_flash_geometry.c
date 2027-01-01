#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/muzzle_flash_geometry.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

void matrix_transform_offsets(const f32 **, f32 **, s32, s32);
struct ActorAttachment *actor_find_attachment(Actor *, s32, s32);
s32 attachment_transform_points(Actor *, struct ActorAttachment *, s32, const f32 **, f32 **, s32);

s32 muzzle_flash_update_endpoints(void *effect) {
    Actor *owner;
    MuzzleFlashLink *link;
    const f32 *sources[2];
    f32 *targets[2];
    s16 part;
    BeamEffect *beam = effect;

    link = (MuzzleFlashLink *)(beam + 1);
    owner = link->owner.actor;
    link->flags &= 0xFFFE;
    if ((owner->unique_id != link->owner.actorKey) || (owner->interaction_state == 0)) {
        return 0;
    }
    if ((owner->jointMatrices == NULL) || ((owner->hiddenViews & 0xF) == 0xF)) {
        return 1;
    }
    sources[0] = &beam->position.x;
    sources[1] = &beam->unk_40.x;
    targets[0] = &link->points[0].x;
    targets[1] = &link->points[1].x;
    part = link->part;
    if (part != -1) {
        struct ActorAttachment *node = actor_find_attachment(owner, part, 0);

        if (node == NULL) {
            return 0;
        }
        if (attachment_transform_points(owner, node, link->joint, sources, targets, 2) == 0) {
            return 0;
        }
    } else {
        // matrixOffset is in bytes, 0x40 for each joint.
        matrix_transform_offsets(sources, targets, (s32)owner->jointMatrices + link->matrixOffset, 2);
    }
    link->flags |= 1;
    return 1;
}

typedef struct MuzzleFlashVertex {
    s16 x, y, z, flags;
    u8 attributes[8];
} MuzzleFlashVertex;

typedef struct MuzzleFlashEndpoints {
    u8 unk_0[0x14];
    u8 flags;
    u8 unk_15[3];
    Vec3f start, end;
} MuzzleFlashEndpoints;

typedef struct MuzzleFlashBeam {
    u8 unk_0[0x2C];
    f32 halfWidth;
    f32 fraction;
    u8 unk_34[0xC0 - 0x34];
    MuzzleFlashVertex vertexTemplate[4];
    MuzzleFlashVertex *vertices[4];
    MuzzleFlashEndpoints ribbon;
} MuzzleFlashBeam;

void *memcpy(void *, const void *, u32);
Vec3f *camera_get_position(s32);
void segment_closest_point(void *, void *, void *, void *, f32 *);
void double_buffer_get(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void *muzzle_flash_build_vertices(MuzzleFlashBeam *beam, s16 viewport) {
    Vec3f *camera;
    Vec3f endpoint;
    Vec3f delta;
    f32 scale;
    Vec3f point;
    f32 nx, ny, nz;
    f32 dx, dy, dz;
    MuzzleFlashVertex *vertices;
    void *result;
    f32 parameter;
    f32 lengthSquared;
    u8 fresh;
    MuzzleFlashEndpoints *ribbon;

    camera = camera_get_position(viewport);
    if (!(beam->ribbon.flags & 1)) {
        return NULL;
    }
    double_buffer_get(beam->vertices, viewport, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(beam->vertices[viewport], beam->vertexTemplate, 0x40);
            memcpy(beam->vertices[viewport] + 4, beam->vertexTemplate, 0x40);
        }
        ribbon = &beam->ribbon;
    } else {
        return NULL;
    }
    endpoint.x = ribbon->start.x + (ribbon->end.x - ribbon->start.x) * beam->fraction;
    endpoint.y = ribbon->start.y + (ribbon->end.y - ribbon->start.y) * beam->fraction;
    endpoint.z = ribbon->start.z + (ribbon->end.z - ribbon->start.z) * beam->fraction;
    delta.x = endpoint.x - ribbon->start.x;
    delta.y = endpoint.y - ribbon->start.y;
    delta.z = endpoint.z - ribbon->start.z;
    segment_closest_point(&ribbon->start, &delta, camera, &point, &parameter);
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
        scale = beam->halfWidth / sqrtf(lengthSquared);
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

void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
/* This unit's complete .data section, a four-entry kind table at
 * 0x80088BD0-0x80088BE0 indexed by random_u32() & 3.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 gMuzzleFlashSpriteTextures[] = { 0x60, 0x61, 0x62, 0x63 };

// arg5 is a u8: its home byte is read with lbu 0xB7($sp) at 0x1510340C; callers pass u8 values (rocket_create reloads lbu 0x31B at 0x151C108C).
void muzzle_flash_sprite_create(s32 lifetime, s32 alpha, f32 halfSize, Vec3f *position,
                   s32 viewMask, u8 eventKey, s32 group) {
    s32 index;
    SpriteEffectParams descriptor;
    s32 second;
    s32 first;

    index = random_u32() & 3;
    descriptor.texture = gMuzzleFlashSpriteTextures[index];
    descriptor.modes = 0x2203;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0x20000;
    descriptor.timer = (s16)lifetime + 1;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.red = 0xFF;
    descriptor.green = 0xFF;
    descriptor.blue = 0xFF;
    descriptor.colorAlpha = 0xFF;
    descriptor.red2 = 0xFF;
    descriptor.green2 = 0xFF;
    descriptor.blue2 = 0xFF;
    descriptor.alpha = ((u8 *)&alpha)[3];
    descriptor.intensity = 0xFF;
    descriptor.halfHeight = halfSize;
    descriptor.halfWidth = halfSize;
    descriptor.position = *position;
    descriptor.fadeTime = 3;
    descriptor.fadeRate = 0x55;
    descriptor.resizeTime = 1;
    descriptor.offset.x = 0.0f;
    descriptor.offset.y = 0.0f;
    descriptor.offset.z = 0.0f;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    descriptor.gravity = 0.0f;
    descriptor.resizeRate = 1.0f;
    first = (random_u32() & 1) ? 0x40 : 0;
    if (random_u32() & 1) {
        second = 0x80;
    } else {
        second = 0;
    }
    descriptor.flags = second | 1 | first | 0x8000 | 0x4000 | 0x200 | 0x40000 | 0x800000;
    descriptor.primMode = 6;
    descriptor.envMode = 8;
    descriptor.updateCallback = -1;
    descriptor.expiredCallback = -1;
    descriptor.drawCallback = -1;
    descriptor.callbackSet = 0;
    descriptor.viewMask = ((u8 *)&viewMask)[3];
    sprite_effect_create(&descriptor, 1, 0, eventKey, group);
}
