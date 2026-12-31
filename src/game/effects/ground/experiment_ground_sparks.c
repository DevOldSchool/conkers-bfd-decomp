#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/ground/experiment_ground_sparks.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

typedef struct {
    s32 fields[3];
} GroundSparkPoint;

s32 experiment_get_ground_effect_point(GroundSparkPoint *, Actor *, u8);
void spark_burst_create(GroundSparkPoint *, u8, s32);

void matrix_transform_offset(const f32 *, f32 *, s32);

const f32 gExperimentGroundSparkOffset[3] = { 0.0f, -45.0f, 0.0f };

s32 experiment_get_ground_effect_point(GroundSparkPoint *out, Actor *actor, u8 eventParam) {
    s32 joint;

    switch (eventParam) {
    case 3:
        joint = 0x29;
        break;
    case 4:
        joint = 0x2D;
        break;
    case 5:
        joint = 0x31;
        break;
    case 6:
        joint = 0x35;
        break;
    case 7:
        joint = 0x39;
        break;
    case 8:
        joint = 0x3D;
        break;
    default:
        return 0;
    }
    matrix_transform_offset(gExperimentGroundSparkOffset, (f32 *)out,
                  (s32)&actor->jointMatrices[joint]);
    return 1;
}

s32 experiment_select_ground_effect(s32 effectKind, s32 actor) {
    return 0xE;
}

void experiment_ground_sparks(Actor *actor, s32 eventParam, void *timer) {
    GroundSparkPoint point;
    Actor *owner;

    owner = actor;
    if (owner->jointMatrices != NULL) {
        experiment_get_ground_effect_point(&point, owner, eventParam);
        spark_burst_create(&point, 0xFF, 0);
    }
}
