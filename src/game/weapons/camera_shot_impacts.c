#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/weapons/camera_shot_impacts.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_resource_helpers.md
 */

f32 sinf(f32);
f32 cosf(f32);

void shot_impacts_update_camera_center(void) {
    s32 x;
    s32 y;
    s32 z;
    f32 zero = 0.0f;
    f32 horizontal;
    f32 depth;
    f32 trig;
    f32 cosine;
    f32 angle;

    x = (s32)gCameras->position.x;
    y = (s32)gCameras->position.y;
    z = (s32)gCameras->position.z;
    angle = gCameras->pitchRadians;
    trig = sinf(angle);
    cosine = cosf(angle);
    horizontal = 500.0f * trig;
    depth = -500.0f * cosine;
    angle = gCameras->viewYawRadians;
    trig = sinf(angle);
    cosine = cosf(angle);
    x = (s32)((f32)x + (zero + (depth * trig)));
    z = (s32)((f32)z + ((depth * cosine) - zero));
    y = (s32)((f32)y + horizontal);
    gCameraShotImpactCenter[0] = x;
    gCameraShotImpactCenter[2] = z;
    gCameraShotImpactCenter[1] = y;
}
/* Call context: material_get_kind: matched US definition in src/game/collision/ground_queries_and_spatial_tree.c */
s32 material_get_kind(s32);

void shot_impact_create(f32, f32, f32, s32, s32, s32, s32); /* extern */
s32 collision_get_level_height(s32, s32, s32, s32 *);        /* extern */

void shot_impacts_sample_ground(s32 attempts) {
    s32 x;
    s32 y;
    s32 z;
    s32 baseX;
    s32 result;
    s32 baseZ;
    s32 index;
    s32 i;
    f32 limit;
    s16 *(*surface)[3];

    surface = NULL;
    limit = -10000.0f;
    baseX = (s32) gCameraShotImpactCenter[0];
    baseZ = (s32) gCameraShotImpactCenter[2];
    for (i = 0; i < attempts; i++) {
        y = 10000;
        x = ((s32)random_u32() % 500) + baseX;
        z = ((s32)random_u32() % 500) + baseZ;
        y = collision_get_level_height(x, y, z, (s32 *)&surface);
        if ((limit != (f32) y) && (surface != NULL)) {
            index = surface - gCollisionTriangles;
            if ((index >= 0) && (index < gCollisionTriangleCount)) {
                result = material_get_kind(gCollisionSurfaceFlags[index]);
                if (result != 0) {
                    shot_impact_create((f32) x, (f32) y, (f32) z, 0, result, (s32)surface, 0xFF);
                }
            }
        }
    }
}
void shot_impacts_scatter_near_camera(s32 intensity) {
    shot_impacts_update_camera_center();
    shot_impacts_sample_ground(intensity / 30);
}
