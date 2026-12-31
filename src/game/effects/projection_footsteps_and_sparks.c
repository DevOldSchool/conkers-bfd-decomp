#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/projection_footsteps_and_sparks.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

void guOrtho(void *, f32, f32, f32, f32, f32, f32, f32);

void effects_init_projection(void) {
    s32 viewport;
    f32 farPlane;

    viewport = 0;
    if (gViewLastIndex >= 0) {
        farPlane = 20000.0f;
        do {
            guOrtho(&gEffectOrthoMatrices[viewport],
                    -(gViews[viewport].width * 0.5f),
                    (gViews[viewport].width * 0.5f),
                    -(gViews[viewport].height * 0.5f),
                    gViews[viewport].height * 0.5f,
                    1.0f, farPlane, 1.0f);
            viewport = (viewport + 1) & 0xFF;
        } while (gViewLastIndex >= viewport);
    }
}
void heavy_footstep_queue_init(void) {
    gHeavyFootstepQueue = effect_queue_create(4, 0x12C, 0);
}
void *memcpy(void *, const void *, u32);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

void barn_arena_create_sparking_walls(void) {
    s32 row;
    s16 yaw;
    s16 pitch;
    f32 yawCos;
    f32 yawSin;
    TimedEffect *result;
    Vec3f hit;
    f32 pitchCos;
    f32 radius;
    f32 dirX;
    f32 dirY;
    f32 dirZ;
    s16 timer[3];

    for (row = 0; row < 3; row++) {
        s32 i;

        for (i = 0; i < 10; i++) {
            yaw = gPipeOrigins[row].angle + random_u32() % 13U - 0x86;
            pitch = (random_u32() & 0xF) - 10;
            yawCos = effect_cos_byte(yaw - 0x40);
            yawSin = effect_cos_byte(yaw);
            pitchCos = effect_cos_byte(pitch - 0x40);
            radius = effect_cos_byte(pitch);
            radius = 10.0f * radius;
            dirX = radius * yawCos;
            dirY = -10.0f * pitchCos;
            dirZ = radius * yawSin;
            if (collision_cast_ray(0.0f, 300.0f, 0.0f, dirX, dirY, dirZ, NULL, NULL,
                              &hit.x, &hit.y, &hit.z, NULL, NULL, NULL, 0.0f) == 0) {
                gSparkingWallPoints[row][i].x = 0.0f;
                gSparkingWallPoints[row][i].y = 0.0f;
                gSparkingWallPoints[row][i].z = 0.0f;
            } else {
                gSparkingWallPoints[row][i].x = hit.x * 0.97f;
                gSparkingWallPoints[row][i].y = (hit.y - 300.0f) * 0.97f + 300.0f;
                gSparkingWallPoints[row][i].z = hit.z * 0.97f;
            }
        }
    }
    timer[0] = 0x14;
    timer[1] = 0x32;
    timer[2] = 0;
    result = timer_callback_object_create_without_draw_callback(0x12C, -1, 7, 0, 0, 6, 0xFF, 0);
    if (result != NULL) {
        memcpy(result + 1, timer, 6);
    }
}
