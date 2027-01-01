#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/spark_trail_bursts.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_particle_cores.md
 */

typedef struct SparkBurstTimer {
    u8 type;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D;
    s16 timer;
    u8 unk_10[0x18];
    Actor *target;
    u8 actorKey;
} SparkBurstTimer;

f32 random_fraction(void);
void spark_trail_burst_create(void *, u8, s32);
void actor_get_joint_5_point(Actor *, f32 *);

/* cutscene_create_pipe_stream in arc_stream_light_and_shot_effects reads these five tables by kind.
 * It leaves the index unchecked. Each table has room for three entries.
 * These definitions live here because gPipeStreamWidthRates and the objects
 * following it up to this unit's literals all start off a 16-byte boundary.
 * See docs/evidence/data-layout/game_rodata_tables.md.
 */
const f32 gPipeStreamGravity[3] = { -3.71f, -1.302f, -1.302f };
const f32 gPipeStreamWidthRates[3] = { 1.84f, 1.5430001f, 1.5430001f };
const f32 gPipeStreamHalfWidths[3] = { 47.0f, 130.0f, 130.0f };
const s16 gPipeStreamPointLifetimes[3] = { 30, 70, 70 };
/* The reader passes the low half of the word. */
const s32 gPipeStreamCapacities[3] = { 20, 50, 50 };

void actor_spark_bursts_update(SparkBurstTimer *effect) {
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x34 that no instruction touches; without this local the frame is 0x30 not 0x38 (score 61); an unused or once-used roll also scores 0
    f32 roll;
    f32 position[3];
    Actor *target;

    target = effect->target;
    if ((target->interaction_state == 0) || (target->unique_id != effect->actorKey)) {
        effect->timer = -1;
        return;
    }
    if (target->jointMatrices != NULL) {
        roll = random_fraction();
        if (roll < 0.10824f) {
            position[0] = target->x_position;
            position[1] = target->y_position;
            position[2] = target->z_position;
            spark_trail_burst_create(position, effect->eventKey, effect->group);
        }
        roll = random_fraction();
        if (roll < 0.10824f) {
            actor_get_joint_5_point(target, position);
            spark_trail_burst_create(position, effect->eventKey, effect->group);
        }
    }
}

void spark_burst_create_flash(void *, u8, s32);
void spark_burst_create_light(Vec3f *, u8, s32);
void colored_trail_emit(ColoredTrailEmission *, u8, s32);

void spark_trail_burst_create(void *position, u8 eventKey, s32 group) {
    ColoredTrailEmission descriptor;

    descriptor.countBase = 5;
    descriptor.countRange = 5;
    descriptor.position = *(Vec3f *)position;
    descriptor.widthBase = 20.0f;
    descriptor.widthRange = 10.08f;
    descriptor.gravityBase = -1.353f;
    descriptor.gravityRange = 0.731f;
    descriptor.speedBase = 39.0f;
    descriptor.speedRange = 35.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x1F;
    descriptor.pitchRange = 0x50;
    descriptor.capacityBase = 3;
    descriptor.capacityRange = 2;
    descriptor.lifeBase = 0x14;
    descriptor.lifeRange = 0x1E;
    descriptor.trailFlags = 1;
    descriptor.motionFlags = 4;
    descriptor.primMode = 2;
    descriptor.envMode = 3;
    descriptor.secondColorBase[0] = 0xFF;
    descriptor.secondColorBase[1] = 0xFF;
    descriptor.secondColorBase[2] = 0xFF;
    descriptor.secondColorBase[3] = 0xFF;
    descriptor.secondColorRange[0] = 0;
    descriptor.secondColorRange[1] = 0;
    descriptor.secondColorRange[2] = 0;
    descriptor.secondColorRange[3] = 0;
    descriptor.colorBase[0] = 0xFF;
    descriptor.colorBase[1] = 0xFF;
    descriptor.colorBase[2] = 0xFF;
    descriptor.colorBase[3] = 0xFF;
    descriptor.colorRange[0] = 0;
    descriptor.colorRange[1] = 0;
    descriptor.colorRange[2] = 0;
    descriptor.colorRange[3] = 0;
    descriptor.intensityBase = 0xFF;
    descriptor.intensityRange = 0;
    descriptor.renderMode = 3;
    descriptor.combineMode = 0x24;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0x60600;
    descriptor.fadeOutStart = 8;
    descriptor.fadeOutRate = 0x1F;
    descriptor.widthDecayStart = 1;
    descriptor.widthDecayPaused = 0;
    descriptor.widthDecayFactor = 1.0f;
    descriptor.pointCallback = -1;
    descriptor.lengthCallback = 0;
    descriptor.unk_72 = -1;
    descriptor.unk_73 = -1;
    colored_trail_emit(&descriptor, eventKey, group);
    spark_burst_create_flash(position, eventKey, group);
    spark_burst_create_light(position, eventKey, group);
}

void spark_trail_burst_create_large(void *position, u8 eventKey, s32 group) {
    ColoredTrailEmission descriptor;

    descriptor.countBase = 0xD;
    descriptor.countRange = 8;
    descriptor.position = *(Vec3f *)position;
    descriptor.widthBase = 15.88f;
    descriptor.widthRange = 36.1f;
    descriptor.gravityBase = -3.6030002f;
    descriptor.gravityRange = 2.1660001f;
    descriptor.speedBase = 152.0f;
    descriptor.speedRange = 100.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x14;
    descriptor.pitchRange = 0x32;
    descriptor.capacityBase = 3;
    descriptor.capacityRange = 2;
    descriptor.lifeBase = 0x14;
    descriptor.lifeRange = 0xF;
    descriptor.trailFlags = 1;
    descriptor.motionFlags = 4;
    descriptor.primMode = 2;
    descriptor.envMode = 3;
    descriptor.secondColorBase[0] = 0xFF;
    descriptor.secondColorBase[1] = 0xFF;
    descriptor.secondColorBase[2] = 0xB4;
    descriptor.secondColorBase[3] = 0xFF;
    descriptor.secondColorRange[0] = 0;
    descriptor.secondColorRange[1] = 0;
    descriptor.secondColorRange[2] = 0;
    descriptor.secondColorRange[3] = 0;
    descriptor.colorBase[0] = 0xFF;
    descriptor.colorBase[1] = 0xFF;
    descriptor.colorBase[2] = 0xB4;
    descriptor.colorBase[3] = 0xFF;
    descriptor.colorRange[0] = 0;
    descriptor.colorRange[1] = 0;
    descriptor.colorRange[2] = 0;
    descriptor.colorRange[3] = 0;
    descriptor.intensityBase = 0xFF;
    descriptor.intensityRange = 0;
    descriptor.renderMode = 3;
    descriptor.combineMode = 0x24;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0x60600;
    descriptor.fadeOutStart = 8;
    descriptor.fadeOutRate = 0x1F;
    descriptor.widthDecayStart = 1;
    descriptor.widthDecayPaused = 0;
    descriptor.widthDecayFactor = 1.0f;
    descriptor.pointCallback = -1;
    descriptor.lengthCallback = 0;
    descriptor.unk_72 = -1;
    descriptor.unk_73 = -1;
    colored_trail_emit(&descriptor, eventKey, group);
    spark_burst_create_flash(position, eventKey, group);
    spark_burst_create_light(position, eventKey, group);
}

void spark_burst_create_flash(void *position, u8 eventKey, s32 group) {
    SpriteEffectParams spawn;
    s32 flipT;
    s32 flipS;

    spawn.texture = 0x2B;
    spawn.modes = 0x4403;
    spawn.geometrySet = 0x200005;
    spawn.geometryClear = 0x20000;
    spawn.timer = (random_u32() % 7U) + 4;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.red = 0xFF;
    spawn.green = 0xFF;
    spawn.blue = 0xFF;
    spawn.colorAlpha = 0xFF;
    spawn.red2 = 0xFF;
    spawn.green2 = 0xFF;
    spawn.blue2 = 0xFF;
    spawn.alpha = 0xFF;
    spawn.intensity = 0xFF;
    spawn.halfWidth = spawn.halfHeight = random_fraction() * 500.0f + 500.0f;
    spawn.position = *(Vec3f *)position;
    spawn.fadeTime = 3;
    spawn.fadeRate = 0x55;
    spawn.resizeTime = 1;
    spawn.offset.x = 0.0f;
    spawn.offset.y = 0.0f;
    spawn.offset.z = 0.0f;
    spawn.velocity.x = 0.0f;
    spawn.velocity.y = 0.0f;
    spawn.velocity.z = 0.0f;
    spawn.gravity = 0.0f;
    spawn.resizeRate = 1.0f;
    if (random_u32() & 1) {
        flipS = 0x40;
    } else {
        flipS = 0;
    }
    if (random_u32() & 1) {
        flipT = 0x80;
    } else {
        flipT = 0;
    }
    spawn.flags = flipT | 1 | flipS | 0x8000 | 0x4000 | 0x200;
    spawn.primMode = 6;
    spawn.envMode = 6;
    spawn.updateCallback = -1;
    spawn.expiredCallback = -1;
    spawn.drawCallback = -1;
    spawn.callbackSet = 4;
    sprite_effect_create_with_ground(&spawn, 1, 0, 0, eventKey, group);
}

void spark_burst_create_light(Vec3f *origin, u8 eventKey, s32 group) {
    LightSettings descriptor;
    s32 position[3];

    descriptor.flags = 3;
    descriptor.updateCallback = -1;
    descriptor.timer = (random_u32() % 9U) + 3;
    descriptor.callbackSet = 0;
    position[0] = (s32)origin->x;
    position[1] = (s32)origin->y;
    position[2] = (s32)origin->z;
    light_effect_create(&descriptor, position, (random_u32(origin) % 201U) + 0x37,
                  0xFF, 0xFF, 0xFF, 0xFF, 0, 0, (s32)eventKey, group);
}
/* Call context: matrix_transform_offset: unique active project prototype */
void matrix_transform_offset(const f32 *, f32 *, s32);

void actor_get_joint_5_point(Actor *actor, f32 *point) {
    matrix_transform_offset(&gSparkJoint5Offset.x, point, (s32)&actor->jointMatrices[5]);
}
