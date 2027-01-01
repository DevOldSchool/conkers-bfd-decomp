#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_overview.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct {
    u8 pad_0[0x2BC];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad_2C8[0x30];
    f32 eye_x;
    f32 eye_y;
    f32 eye_z;
} Game14EE80Bounds;

void camera_update_overview(Game14EE80Bounds *camera) {
    s32 i;
    f32 x;
    f32 z;
    f32 center_z;
    f32 min_z;
    f32 z_extent;
    f32 max_z;
    f32 max_x;
    f32 sum_y;
    f32 x_extent;
    f32 min_x;
    f32 extent;

    min_z = 10000.0f;
    max_z = -10000.0f;
    min_x = 10000.0f;
    max_x = -10000.0f;
    sum_y = 0.0f;
    for (i = 0; i < gPlayerCountWithBots; i++) {
        x = gActors[i].x_position;
        if (x < min_x) {
            min_x = x;
        }
        if (max_x < x) {
            max_x = x;
        }
        z = gActors[i].z_position;
        sum_y += gActors[i].y_position;
        if (z < min_z) {
            min_z = z;
        }
        if (max_z < z) {
            max_z = z;
        }
    }
    center_z = (min_z + max_z) * 0.5f;
    sum_y /= (f32)gPlayerCountWithBots;
    camera->target_x = max_x;
    camera->target_y = sum_y + 150.0f;
    camera->target_z = center_z;
    extent = 0.0f;
    for (i = 0; i < gPlayerCountWithBots; i++) {
        x_extent = (gActors[i].x_position - max_x) * 0.5f;
        if (x_extent < 0.0f) {
            x_extent = 0.0f;
        }
        z_extent = gActors[i].z_position - center_z;
        if (z_extent < 0.0f) {
            z_extent = -z_extent;
        }
        if (z_extent < x_extent) {
            z_extent = x_extent;
        }
        if (extent < z_extent) {
            extent = z_extent;
        }
    }
    if (extent < 300.0f) {
        extent = 300.0;
    }
    extent += 100.0f;
    camera->eye_x = camera->target_x + (2.0f * extent);
    camera->eye_y = camera->target_y + (extent * 0.5f);
    camera->eye_z = camera->target_z;
}
typedef struct {
    u8 pad_0[0x37C];
    f32 field_37C;
    u8 pad_380[0x1C];
    f32 field_39C;
    u8 pad_3A0[0x414];
    f32 field_7B4;
    u8 pad_7B8[0x108];
    u8 field_8C0;
} Game14EE80State;

void math_spring_angle_to_target(void *, f32, void *, f32, f32, f32);

void camera_turn_to_yaw(Game14EE80State *camera, f32 targetYaw, s32 arg2, f32 distanceGain, f32 velocityGain) {
    math_spring_angle_to_target(&camera->field_37C, targetYaw, &camera->field_8C0, distanceGain,
                  velocityGain, camera->field_7B4);
    camera->field_39C = camera->field_37C * 0.017453292f;
}
void camera_noop(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
}
