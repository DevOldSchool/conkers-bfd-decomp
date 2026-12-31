#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/tracer_beam_create.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct TracerBeamImpact {
    u8 flags;
    u8 unk_1[3];
    Vec3f point;
    u8 trianglePointer[4];
    s16 firstVertexX;
    u8 unk_16[0x12];
    f32 initialSign;
    s8 callback;
    u8 unk_2D[3];
} TracerBeamImpact;

void *memcpy(void *, const void *, u32);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);
f32 vec3f_dot(Vec3f *, Vec3f *);
s32 placed_object_allows_surface_mark(s32);

void *tracer_beam_create(Vec3f *position, Vec3f *direction, f32 speedScale, f32 width, f32 length, u8 eventKey,
                         s32 group, u8 testSurface, u8 alpha,
                         s16 life, s8 impactCallback) {
    BeamEffect *result;
    BeamEffectParams packet;
    TracerBeamImpact impact;
    s32 hitObject;
    Vec3f offset;
    s32 flipX;
    s32 flipY;

    packet.texture = 0x41;
    packet.modes = 0x2301;
    packet.timer = life;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0;
    packet.green = 0;
    packet.blue = 0;
    packet.colorAlpha = 0xFF;
    packet.alpha = alpha;
    packet.intensity = 0xFF;
    packet.width = width;
    packet.height = length;
    packet.position = *position;
    packet.unk_28 = *direction;
    packet.unk_34.x = 0.0f;
    packet.unk_34.y = speedScale;
    packet.unk_34.z = 0.0f;
    packet.flags = 1;
    impact.flags = 0;
    impact.callback = impactCallback;
    if ((testSurface != 0) &&
        (collision_cast_ray(position->x, position->y, position->z, direction->x, direction->y, direction->z,
                            impact.trianglePointer, &impact.firstVertexX,
                            &impact.point.x, &impact.point.y, &impact.point.z, NULL, &hitObject, NULL, 0.0f) != 0) &&
        (placed_object_allows_surface_mark(hitObject) != 0)) {
        impact.flags |= 1;
        offset.x = impact.point.x - packet.position.x;
        offset.y = impact.point.y - packet.position.y;
        offset.z = impact.point.z - packet.position.z;
        if (vec3f_dot(&offset, &impact.point) < 0.0f) {
            impact.initialSign = -1.0f;
        } else {
            impact.initialSign = 1.0f;
        }
    }
    if (random_u32() & 1) {
        flipY = 2;
    } else {
        flipY = 0;
    }
    if (random_u32() & 1) {
        flipX = 1;
    } else {
        flipX = 0;
    }
    result = beam_effect_create(&packet, 0xF, 0x15, 0, 0xF, flipX | flipY, 0x30, eventKey, group);
    if (result != NULL) {
        memcpy((u8 *)(result + 1), &impact, 0x30);
    }
    return result;
}
