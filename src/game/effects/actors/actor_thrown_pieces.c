#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/actor_thrown_pieces.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

/* The debris model id and its size factor for each of the two particle bursts of
 * actor_emit_thrown_pieces. One pair is for model 0xA6 and one for the other models.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 gThrowA6DebrisModels[1] = { 226 };
const f32 gThrowA6DebrisScales[1] = { 1.0f };
const s32 gThrowDefaultDebrisModels[1] = { 57 };
const f32 gThrowDefaultDebrisScales[1] = { 1.0f };

typedef struct ThrowDebrisActor {
    u8 unk_0[4];
    u8 modelIndex;
    u8 unk_5[0xF];
    Vec3f position;
} ThrowDebrisActor;
typedef struct ThrowDebrisGround {
    f32 height;
    s16 vertices[3][3];
    u8 unk_16[2];
    s32 object;
    u8 flags, active;
    u8 unk_1E[2];
    void *unk_20;
} ThrowDebrisGround;
s16 actor_get_aim_heading(Actor *);
void model_effect_emit(RandomModelBurst *, const void *, const void *, u32, f32, u8, u8, s32);
void collision_get_actor_ground(void *, void *);
void liquid_trail_emit(LiquidTrailAngles *, LiquidTrailEmission *, void *, u8, s32);
void spark_burst_create(void *, u8, s32);

void actor_emit_thrown_pieces(ThrowDebrisActor *target, Actor *attacker, u8 eventKey, s32 group) {
    Vec3f position;
    s8 burstYaw;
    ThrowDebrisGround hit;
    Vec3f raised;
    RandomModelBurst modelA6Burst;
    RandomModelBurst defaultBurst;

    position.x = target->position.x;
    position.y = target->position.y;
    position.z = target->position.z;
    burstYaw = actor_get_aim_heading(attacker) + 0x40;
    collision_get_actor_ground(&hit, target);
    if (target->modelIndex == 0xA6) {
        raised.x = position.x;
        raised.y = position.y + 50.0f;
        raised.z = position.z;
        spark_burst_create(&raised, eventKey, group);
        modelA6Burst.countBase = 10;
        modelA6Burst.countRange = 10;
        modelA6Burst.position = position;
        modelA6Burst.speedBase = 7.0f;
        modelA6Burst.speedRange = 17.0f;
        modelA6Burst.yawBase = burstYaw - 0x28;
        modelA6Burst.yawRange = 0x50;
        modelA6Burst.pitchBase = -0x2D;
        modelA6Burst.pitchRange = 0x1A;
        modelA6Burst.lifeBase = 0x19;
        modelA6Burst.lifeRange = 0x19;
        modelA6Burst.gravityBase = -0.8f;
        modelA6Burst.gravityRange = 0.344f;
        modelA6Burst.sizeBase = 0.707f;
        modelA6Burst.sizeRange = 0.507f;
        modelA6Burst.spinRange = 26.411001f;
        model_effect_emit(&modelA6Burst, gThrowA6DebrisModels, gThrowA6DebrisScales, 1, 0.0f, 0, eventKey, group);
        return;
    }
    defaultBurst.countBase = 10;
    defaultBurst.countRange = 10;
    defaultBurst.position = position;
    defaultBurst.speedBase = 7.0f;
    defaultBurst.speedRange = 17.0f;
    defaultBurst.yawBase = burstYaw - 0x28;
    defaultBurst.yawRange = 0x50;
    defaultBurst.pitchBase = -0x15;
    defaultBurst.pitchRange = 0xD;
    defaultBurst.lifeBase = 0x19;
    defaultBurst.lifeRange = 0x19;
    defaultBurst.gravityBase = -0.8f;
    defaultBurst.gravityRange = 0.344f;
    defaultBurst.sizeBase = 0.049000002f;
    defaultBurst.sizeRange = 0.102000006f;
    defaultBurst.spinRange = 26.411001f;
    model_effect_emit(&defaultBurst, gThrowDefaultDebrisModels, gThrowDefaultDebrisScales, 1, 0.0f, 0, eventKey,
                      group);
    {
        LiquidTrailEmission particles;
        LiquidTrailAngles angles;

        particles.position = position;
        particles.widthBase = 3.05f;
        particles.countBase = 7;
        particles.countRange = 3;
        angles.yawBase = burstYaw - 0x3C;
        angles.yawRange = 0x78;
        angles.pitchBase = -0x1E;
        angles.pitchRange = 0x10;
        particles.capacityBase = 3;
        particles.capacityRange = 2;
        particles.lifeBase = 0x14;
        particles.lifeRange = 0x14;
        particles.alphaBase = 0x9B;
        particles.alphaRange = 0x64;
        particles.fadeOutStart = 0x10;
        particles.fadeOutRate = 0xF;
        particles.groundMaterial = 0;
        particles.kind = 0;
        particles.widthRange = 5.0099998f;
        particles.gravityBase = 0.70000005f;
        particles.gravityRange = 0.50100005f;
        particles.speedBase = 15.1f;
        particles.speedRange = 20.800001f;
        particles.chance = 0.5f;
        liquid_trail_emit(&angles, &particles, &hit, eventKey, group);
        particles.kind = 1;
        liquid_trail_emit(&angles, &particles, &hit, eventKey, group);
    }
}
