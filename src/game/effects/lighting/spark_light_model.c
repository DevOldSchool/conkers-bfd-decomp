#include "types.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/lighting/spark_light_model.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void *memcpy(void *, const void *, u32);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

/* Read only here: the point whose x and z are looked up below; its y is not read. */
const f32 gSparkModelLeafPoint[3] = { -21.0f, 1631.0f, -1535.0f };

/* The raw caller forwards ignored integer arguments to this legacy entry. */
void collision_select_layer();
void *spatial_tree_find_leaf(s32, s32);

void spark_light_create_model(LightEffect *sparks) {
    ModelEffect *model;
    ModelEffectParams packet;
    LightEffect *owner;
    s32 matrix;

    packet.groundOffset = 1.0f;
    packet.bounce = 1.0f;
    packet.xzScale = 1.0f;
    packet.yScale = 1.0f;
    packet.rotation.x = 0.0f;
    packet.rotation.y = 0.0f;
    packet.rotation.z = 0.0f;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.position.x = 0.0f;
    packet.position.y = 0.0f;
    packet.position.z = 0.0f;
    packet.velocity.x = 0.0f;
    packet.velocity.y = 0.0f;
    packet.velocity.z = 0.0f;
    packet.rotationSpeed.x = 0.0f;
    packet.rotationSpeed.y = 0.0f;
    packet.rotationSpeed.z = 0.0f;
    packet.gravity = 0.0f;
    packet.flags = 0xC0500;
    packet.timer = 0x12C;
    packet.modelIndex = 0x21;
    owner = sparks;
    packet.callbackSet = 0;
    collision_select_layer(0, sparks);
    packet.visibility = (s16 *)spatial_tree_find_leaf((s32) gSparkModelLeafPoint[0], (s32) gSparkModelLeafPoint[2]);
    packet.alpha = 0xFF;
    packet.updateCallback = 0;
    packet.updateCallback2 = 6;
    packet.groundCallback = 0;
    packet.secondListCallback = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.impactCallback = 0;
    packet.matrixCallback = 3;
    packet.lightMode = 0;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    model = model_effect_create(&packet, 0, 0, 4, 0xFFU, 1);
    if (model != 0) {
        memcpy((u8 *)(model + 1), &owner, 4U);
        for (matrix = 0; matrix < 2; matrix++, matrix = (u8)matrix) {
            memcpy(model->matrices[matrix], &gMatrixIdentity, sizeof(Mtx));
        }
    }
}
