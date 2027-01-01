#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/levels/level_init_lab.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

void *memcpy(void *, const void *, u32);
u32 osGetCount(void);
void distant_blast_timer_create(void);
void collision_select_layer(s32);
void *spatial_tree_find_leaf(s32, s32);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void *mesh_effect_create(MeshEffectParams *, u8, s32, u8, s32);

typedef struct { u8 unk_000[0x170]; f32 swing[6]; } LabSwingModel;

void level_w2_lab_init(void) {
    static const Vec3f positions[6] = {
        { 3432.0f, 593.0f, -255.0f },
        { 3627.0f, 593.0f, 291.0f },
        { 3065.0f, 593.0f, 290.0f },
        { 2984.0f, 593.0f, -274.0f },
        { 2489.0f, 593.0f, 298.0f },
        { 2519.0f, 593.0f, -261.0f },
    };
    static const u8 enabled[6] = { 1, 0, 1, 0, 0, 1 };
    ModelEffectParams particle;
    s32 i;
    MeshEffectParams model;
    MeshSwing motion;
    f32 values[6];
    void *effect;
    void *owner;
    LightSettings light;
    s32 position[3];
    void *parent;
    u32 ticks;
    Vec3f point;

    distant_blast_timer_create();
    model.updateCallback = 3;
    model.renderCallback = 6;
    model.timer = 300;
    model.unk_30 = 9;
    model.flags = 0;
    model.unk_34 = 0x1AF;
    model.kind = 0;
    particle.flags = 0xD00;
    particle.timer = 300;
    particle.modelIndex = 0x56;
    particle.callbackSet = 0;
    particle.alpha = 255;
    particle.updateCallback = 16;
    particle.updateCallback2 = 0;
    particle.groundCallback = 0;
    particle.secondListCallback = 0;
    particle.wallCallback = 0;
    particle.expiredCallback = 0;
    particle.impactCallback = 0;
    particle.matrixCallback = 2;
    particle.lightMode = 2;
    particle.actor = 0;
    particle.actorKey = 0;
    particle.fadeTime = 1;
    particle.fadeRate = 255;
    particle.rotation.x = 0.0f;
    particle.rotation.y = 0.0f;
    particle.rotation.z = 0.0f;
    particle.velocity.x = 0.0f;
    particle.velocity.y = 0.0f;
    particle.velocity.z = 0.0f;
    particle.rotationSpeed.x = 0.0f;
    particle.rotationSpeed.y = 0.0f;
    particle.rotationSpeed.z = 0.0f;
    particle.gravity = 0.0f;
    motion.angleX = 0.0f;
    motion.angleZ = 0.0f;
    particle.groundOffset = 1.0f;
    particle.bounce = 1.0f;
    particle.yScale = 1.0f;
    particle.xzScale = 1.0f;
    particle.scale.x = 1.0f;
    particle.scale.y = 1.0f;
    particle.scale.z = 1.0f;
    for (i = 0; i < 6; i++) {
        point = positions[i];
        particle.position = point;
        motion.position = point;
        collision_select_layer(0);
        particle.visibility = spatial_tree_find_leaf((s32) particle.position.x, (s32) particle.position.z);
        ticks = osGetCount();
        values[0] = 2.0f * ((f32) ((random_u32() * ticks) & 0xFFFF) * 0.000015259022f) * 3.1415927f;
        motion.phaseX = values[0];
        ticks = osGetCount();
        values[1] = 2.0f * ((f32) ((random_u32() * ticks) & 0xFFFF) * 0.000015259022f) * 3.1415927f;
        motion.phaseZ = values[1];
        ticks = osGetCount();
        values[4] = (f32) ((random_u32() * ticks) & 0xFFFF) * 0.000015259022f * 3.8000002f + 2.0f;
        motion.amplitudeX = values[4];
        ticks = osGetCount();
        values[5] = (f32) ((random_u32() * ticks) & 0xFFFF) * 0.000015259022f * 3.8000002f + 2.0f;
        motion.amplitudeZ = values[5];
        ticks = osGetCount();
        values[2] = (f32) ((random_u32() * ticks) & 0xFFFF) * 0.000015259022f * 0.11000001f + 0.05f;
        motion.speedX = values[2];
        ticks = osGetCount();
        values[3] = (f32) ((random_u32() * ticks) & 0xFFFF) * 0.000015259022f * 0.11000001f + 0.05f;
        motion.speedZ = values[3];
        owner = model_effect_create(&particle, 3, 255, 0x18, 255, 1);
        if (owner != 0) {
            memcpy(((LabSwingModel *) owner)->swing, values, 0x18);
        }
        if (enabled[i] != 0) {
            effect = mesh_effect_create(&model, 0, 0x2C, 255, 1);
            if (effect != 0) {
                memcpy((u8 *)((MeshEffect *)effect + 1) + ((MeshEffect *)effect)->verticesSize, &motion, sizeof(motion));
            }
            position[0] = (s32) positions[i].x;
            position[1] = (s32) positions[i].y;
            position[2] = (s32) positions[i].z;
            // RULE-EXCEPTION: copy, the reference stores owner to a separate home (0x15010EF0 sw s0,176(sp)); &owner makes owner memory-resident (score 410)
            parent = owner;
            light.flags = 2;
            light.updateCallback = 0x16;
            light.timer = 300;
            light.callbackSet = 0;
            // RULE-EXCEPTION: interchangeable, effect is reused for the light result; the reference frame 0x1D0 holds one pointer home fewer than separate model and light results (a separate lightEffect local scores 596, frame 0x1D8); reusing owner or ticks also scores 0
            effect = (void *) light_effect_create(&light, position, 12, 255, 255, 255, 255, 0, 4, 255, 1);
            if (effect != 0) {
                memcpy((LightEffect *)effect + 1, &parent, 4);
            }
        }
    }
}
