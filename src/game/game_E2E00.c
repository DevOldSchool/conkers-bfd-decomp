#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_E2E00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_particle_cores.md
 */

typedef struct GameE2E00Owner5950 {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 field_C;
    u8 padD;
    s16 result;
    u8 pad10[0x18];
    Actor *target;
    u8 field_2C;
} GameE2E00Owner5950;

f32 random_fraction(void);
void spark_trail_burst_create(void *, u8, s32);
void actor_get_joint_5_point(Actor *, f32 *);

/* Five values for each spawn kind of func_150B648C of game_E3900: three factors and two integers. The reader does
 * not bound the kind; three rows each are what fits up to the next table. No function of this unit reads them;
 * they are defined here because D_8009FC6C and every object after it, up to this unit's literals, stands off a
 * 16-byte address. Evidence: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 D_8009FC60[3] = { -3.71f, -1.302f, -1.302f };
const f32 D_8009FC6C[3] = { 1.84f, 1.5430001f, 1.5430001f };
const f32 D_8009FC78[3] = { 47.0f, 130.0f, 130.0f };
const s16 D_8009FC84[3] = { 30, 70, 70 };
/* The reader passes the low half of the word. */
const s32 D_8009FC8C[3] = { 20, 50, 50 };

void actor_spark_bursts_update(GameE2E00Owner5950 *arg0) {
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x34 that no instruction touches; without this local the frame is 0x30 not 0x38 (score 61); an unused or once-used roll also scores 0
    f32 roll;
    f32 position[3];
    Actor *target;

    target = arg0->target;
    if ((target->interaction_state == 0) || (target->unique_id != arg0->field_2C)) {
        arg0->result = -1;
        return;
    }
    if (target->jointMatrices != NULL) {
        roll = random_fraction();
        if (roll < 0.10824f) {
            position[0] = target->x_position;
            position[1] = target->y_position;
            position[2] = target->z_position;
            spark_trail_burst_create(position, arg0->field_C, arg0->group);
        }
        roll = random_fraction();
        if (roll < 0.10824f) {
            actor_get_joint_5_point(target, position);
            spark_trail_burst_create(position, arg0->field_C, arg0->group);
        }
    }
}

void func_150B5E34(void *, u8, s32);
void func_150B6000(Vec3f *, u8, s32);
void colored_trail_emit(ColoredTrailEmission *, u8, s32);

void spark_trail_burst_create(void *arg0, u8 arg1, s32 group) {
    ColoredTrailEmission descriptor;

    descriptor.countBase = 5;
    descriptor.countRange = 5;
    descriptor.position = *(Vec3f *)arg0;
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
    colored_trail_emit(&descriptor, arg1, group);
    func_150B5E34(arg0, arg1, group);
    func_150B6000(arg0, arg1, group);
}

void spark_trail_burst_create_large(void *arg0, u8 arg1, s32 group) {
    ColoredTrailEmission descriptor;

    descriptor.countBase = 0xD;
    descriptor.countRange = 8;
    descriptor.position = *(Vec3f *)arg0;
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
    colored_trail_emit(&descriptor, arg1, group);
    func_150B5E34(arg0, arg1, group);
    func_150B6000(arg0, arg1, group);
}

void func_150B5E34(void *arg0, u8 arg1, s32 group) {
    SpriteEffectParams spawn;
    s32 var_v0;
    s32 var_v1;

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
    spawn.position = *(Vec3f *)arg0;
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
        var_v1 = 0x40;
    } else {
        var_v1 = 0;
    }
    if (random_u32() & 1) {
        var_v0 = 0x80;
    } else {
        var_v0 = 0;
    }
    spawn.flags = var_v0 | 1 | var_v1 | 0x8000 | 0x4000 | 0x200;
    spawn.primMode = 6;
    spawn.envMode = 6;
    spawn.updateCallback = -1;
    spawn.expiredCallback = -1;
    spawn.drawCallback = -1;
    spawn.callbackSet = 4;
    sprite_effect_create_with_ground(&spawn, 1, 0, 0, arg1, group);
}

void func_150B6000(Vec3f *arg0, u8 arg1, s32 group) {
    LightSettings descriptor;
    s32 position[3];

    descriptor.flags = 3;
    descriptor.updateCallback = -1;
    descriptor.timer = (random_u32() % 9U) + 3;
    descriptor.callbackSet = 0;
    position[0] = (s32)arg0->x;
    position[1] = (s32)arg0->y;
    position[2] = (s32)arg0->z;
    light_effect_create(&descriptor, position, (random_u32(arg0) % 201U) + 0x37,
                  0xFF, 0xFF, 0xFF, 0xFF, 0, 0, (s32)arg1, group);
}
/* Call context: matrix_transform_offset: unique active project prototype */
void matrix_transform_offset(const f32 *, f32 *, s32);

void actor_get_joint_5_point(Actor *arg0, f32 *arg1) {
    matrix_transform_offset(&D_8009FC30.x, arg1, (s32)&arg0->jointMatrices[5]);
}
