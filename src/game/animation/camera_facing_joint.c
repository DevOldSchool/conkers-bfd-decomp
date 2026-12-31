#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/animation/camera_facing_joint.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void matrix_look_at_transform(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);

void actor_face_joint_to_camera(s32 arg0, s32 actorIndex, s32 joint, s32 rotate) {
    f32 (*matrix)[4];
    f32 up[3];
    f32 position[3];
    f32 direction[3];
    f32 side[3];
    Actor *actor;
    f32 swap;

    actor = &gActors[actorIndex];
    if (actor->jointMatrices != 0) {
        matrix = actor->jointMatrices[joint];
        position[0] = matrix[3][0];
        position[1] = matrix[3][1];
        position[2] = matrix[3][2];
        direction[0] = gCameras->position.x - position[0];
        direction[1] = gCameras->position.y - position[1];
        direction[2] = gCameras->position.z - position[2];
        if (rotate != 0) {
            swap = direction[0];
            direction[0] = direction[2];
            direction[2] = -swap;
        }
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        side[0] = direction[1] * up[2] - direction[2] * up[1];
        side[1] = direction[2] * up[0] - direction[0] * up[2];
        side[2] = direction[0] * up[1] - direction[1] * up[0];
        up[0] = direction[1] * side[2] - direction[2] * side[1];
        up[1] = direction[2] * side[0] - direction[0] * side[2];
        up[2] = direction[0] * side[1] - direction[1] * side[0];
        matrix_look_at_transform(matrix, position[0], position[1], position[2],
                       position[0] - direction[0], position[1] - direction[1],
                       position[2] - direction[2], up[0], up[1], up[2]);
        if (actor->xz_scale != 1.0f) {
            matrix[0][0] *= actor->xz_scale;
            matrix[1][0] *= actor->xz_scale;
            matrix[2][0] *= actor->xz_scale;
            matrix[0][2] *= actor->xz_scale;
            matrix[1][2] *= actor->xz_scale;
            matrix[2][2] *= actor->xz_scale;
        }
        if (actor->y_scale != 1.0f) {
            matrix[0][1] *= actor->y_scale;
            matrix[1][1] *= actor->y_scale;
            matrix[2][1] *= actor->y_scale;
        }
    }
}
