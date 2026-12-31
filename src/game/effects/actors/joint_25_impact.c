#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/effects/actors/joint_25_impact.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_selected_particle_resource_groups.md
 */

typedef struct JointImpactPoint {
    f32 x;
    f32 y;
    f32 z;
    u8 unk_C[2];
    s16 heading;
} JointImpactPoint;

void camera_shake(Camera *, s32, s32);
void matrix_transform_offset(const f32 *, f32 *, s32);
void arc_run_vertical_callback(f32, f32, f32, f32, s16, s16, s16, s16, u8, s32, f32, s32, u8);
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

/* The point actor_create_joint_25_impact passes to matrix_transform_offset, which reads three floats.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
static const f32 sJoint25ImpactOffset[3] = { 58.0f, -30.0f, 0.0f };

void actor_create_joint_25_impact(Actor *actor, u8 eventKey) {
    JointImpactPoint position;
    RumbleEffectParams packet;

    if (actor != 0 && actor->jointMatrices != NULL) {
        camera_shake(&gCameras[gPlayerViewLastIndex], 6, 1);
        position.heading = (actor->facingAngle >> 8) + 0x40;
        matrix_transform_offset(sJoint25ImpactOffset, &position.x, (s32)&actor->jointMatrices[25]);
        arc_run_vertical_callback(position.x, position.y, position.z, 10.0f,
                       position.heading, 0, 0xFF,
                       (random_u32() % 31U) + 0x28, 8, 0, 0.0f, 0,
                       eventKey);
        packet.flags = 1;
        packet.timer = (random_u32() & 0xF) + 0xC;
        packet.strength = (random_u32() & 3) + 5;
        packet.updateCallback = -1;
        packet.viewMask = 1;
        rumble_effect_create(&packet, 0, eventKey, 0);
        explosion_light_create(&position.x, eventKey, 0);
    }
}
typedef struct JointImpactLine {
    f32 position[3];
    f32 direction[3];
    f32 startSpeed;
    f32 endSpeed;
    u8 startColor[4];
    u8 endColor[4];
    u8 flags;
    s16 lifetime;
    s16 modes;
    f32 width;
    u8 alpha;
    s16 fadeStart;
    s16 fadeRate;
} JointImpactLine;

void color_palette_random(u8, u8 *, u8 *, u8 *);
void *line_effect_create(void *, u8, s32, u8, s32);
void line_effect_create_default();
f32 random_fraction(void);

s32 arc_point_joint_25_spark(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                  s32 originXBits, s32 originYBits, s32 originZBits, s32 pitch, s32 heading,
                  s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, u8 eventKey) {
    f32 headingSine;
    f32 headingCosine;
    f32 pitchSine;
    f32 factor;
    JointImpactLine particle;

    headingSine = effect_cos_byte((u8)(heading - 0x40));
    headingCosine = effect_cos_byte((u8)heading);
    pitchSine = effect_cos_byte((u8)(pitch - 0x40));
    factor = effect_cos_byte((u8)pitch);
    factor = 10.0f * factor;
    particle.position[0] = positionX;
    particle.position[1] = positionY;
    particle.position[2] = positionZ;
    particle.direction[0] = factor * headingSine;
    particle.direction[1] = -10.0f * pitchSine;
    particle.direction[2] = factor * headingCosine;
    particle.startSpeed = (random_fraction() * 1.9530001f) + 3.736f;
    particle.endSpeed = (random_fraction() * 0.94000006f) + 2.223f;
    color_palette_random(8, &particle.startColor[0], &particle.startColor[1], &particle.startColor[2]);
    color_palette_random(8, &particle.endColor[0], &particle.endColor[1], &particle.endColor[2]);
    particle.startColor[3] = 0xFF;
    particle.endColor[3] = 0xFF;
    particle.flags = 9;
    particle.lifetime = (random_u32() & 0xF) + 0xF;
    factor = random_fraction();
    particle.modes = 0x1601;
    particle.alpha = 0xFF;
    particle.fadeStart = 0xA;
    particle.fadeRate = 0x19;
    particle.width = factor * 2.6599998f + 1.8499999f;
    line_effect_create(&particle, 1, 0, eventKey, 1);
    line_effect_create_default(&particle, 1, 0);
    return 1;
}
