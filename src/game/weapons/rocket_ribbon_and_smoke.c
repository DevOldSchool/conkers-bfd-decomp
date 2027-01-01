#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/rocket_ribbon_and_smoke.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

/* quad_set_vertex_colors (quad_and_beam_effects) stores the four colour fields as bytes of a vertex. */
typedef struct RocketRibbonColor {
    s16 red;
    s16 green;
    s16 blue;
    s16 alpha;
    u16 flag; // vertex flag
} RocketRibbonColor;

typedef struct RocketSpriteChoices {
    s32 values[4];
} RocketSpriteChoices;

/* The white ribbon fades to transparent at its far end. The sprite picks one of four texture sources.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const RocketRibbonColor gRocketRibbonColors[4] = {
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 0, 0 },
    { 255, 255, 255, 0, 0 },
};
const RocketSpriteChoices gRocketSpriteTextureChoices = { { 96, 97, 98, 99 } };

void *memcpy(void *, const void *, u32);
void *beam_effect_create_with_colors(BeamEffectParams *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void *rocket_create_ribbon(void *model) {
    u8 *rocket = model;
    void *savedRocket;
    BeamEffectParams params;
    Vec3f position;
    BeamEffect *result;

    savedRocket = model;

    params.texture = 0xFF;
    params.callbackSet = 0;
    params.modes = 0x5901;
    params.timer = 0x32;
    params.frame = 0;
    params.frameSpeed = 0;
    params.red = 0xFF;
    params.green = 0xE6;
    params.blue = 0xB6;
    params.colorAlpha = 0xFF;
    params.width = 9.0f;
    params.height = 1.0f;

    position = ((ModelEffect *)rocket)->position;
    params.unk_28 = position;
    params.position = position;
    params.unk_34.x = ((ModelEffect *)rocket)->velocity.x * 0.25f;
    params.unk_34.y = ((ModelEffect *)rocket)->velocity.y * 0.25f;
    params.unk_34.z = ((ModelEffect *)rocket)->velocity.z * 0.25f;
    params.flags = 0x0CCC0000;
    params.alpha = 0xC8;
    params.intensity = 0xFF;
    params.unk_46 = 0;
    params.unk_47 = 6;
    params.visibility = 0;
    params.viewMask = 0xFF;
    params.groundMaterial = 0;
    params.fadeTime = 0x32;
    params.fadeRate = 5;

    result = beam_effect_create_with_colors(&params, (s32)&gRocketRibbonColors, 0x1B, 0, 0, 0x19,
                           0, 0, 0, 4, ((ModelEffect *)rocket)->eventKey, ((ModelEffect *)rocket)->link.group);
    if (result != 0) {
        memcpy(result + 1, &savedRocket, 4);
    }
    return result;
}

s32 rocket_ribbon_update(void *ribbon) {
    ModelEffect *rocket;

    rocket = *(ModelEffect **)((BeamEffect *)ribbon + 1);
    if (rocket != 0) {
        ((BeamEffect *)ribbon)->position = rocket->position;
        ((BeamEffect *)ribbon)->unk_40.x += ((BeamEffect *)ribbon)->unk_4C.x * gFrameTimeStep;
        ((BeamEffect *)ribbon)->unk_40.y += ((BeamEffect *)ribbon)->unk_4C.y * gFrameTimeStep;
        ((BeamEffect *)ribbon)->unk_40.z += ((BeamEffect *)ribbon)->unk_4C.z * gFrameTimeStep;
    } else {
        ((BeamEffect *)ribbon)->flags |= 1;
    }
    return 1;
}

void rocket_ribbon_build_vertices(void *beam, s16 view) {
    beam_effect_build_ribbon_start_pair(beam, view);
}

// Returns blood_trail_create's result: v0 is left as that call sets it (jal at 0x151B86DC), and rocket_create stores it (sw v0,0x8C at 0x151C0E64).
void *rocket_create_smoke_trail(s32 rocket, u8 eventKey, s32 group) {
    struct {
        s32 x;
        s32 y;
        s32 z;
        f32 radius;
        f32 rate;
        s16 lifetime;
        s8 flags;
        s8 emitterIndex;
        s8 callbackSet;
        u32 unk_1C;
    } packet;

    packet.radius = 10.0f;
    packet.x = rocket + 0x38;
    packet.y = rocket + 0x3C;
    packet.z = rocket + 0x40;
    packet.rate = 0.2075f * gEffectViewScale;
    packet.lifetime = 0x12C;
    packet.flags = 0;
    packet.emitterIndex = 3;
    packet.callbackSet = 0;
    return blood_trail_create(&packet, 0, eventKey, group);
}
void math_spherical_to_vector(s16, s16, f32, void *);
s32 particle_stream_create_sprite(f32 *, f32 *, f32 *, f32, f32, f32, s32, s32, s32,
                    s32, s32, s32, s32, s32, s32, s32, s32);
f32 random_fraction(void);

void blood_trail_emit_black_sprite(f32 x, f32 y, f32 z, f32 deltaX, f32 deltaY,
                   f32 deltaZ, BloodTrailEffect *trail) {
    f32 position[3];
    f32 velocity[3];
    f32 zero[3];
    f32 velocityScale;
    f32 randomScale1;
    u32 random1;
    u32 random0;
    f32 randomScale0;

    position[0] = x;
    position[1] = y;
    position[2] = z;
    random0 = random_u32();
    random1 = random_u32();
    randomScale0 = random_fraction();
    math_spherical_to_vector((s16)(random0 & 0xFF), (s16)((random1 % 65U) - 0x20),
                   randomScale0 * 945.0f * 0.01f, velocity);
    velocityScale = ((random_fraction() * 157.0f) + 604.0f) * 0.001f;
    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    velocity[0] += -deltaX * gFrameTimeStepInverse * velocityScale;
    velocity[1] += -deltaY * gFrameTimeStepInverse * velocityScale;
    velocity[2] += -deltaZ * gFrameTimeStepInverse * velocityScale;
    randomScale0 = random_fraction();
    randomScale1 = random_fraction();
    random0 = random_u32();
    random1 = random_u32();
    particle_stream_create_sprite(position, zero, velocity, 1.0f,
                   ((randomScale0 * 157.0f) + -151.0f) * 0.001f,
                   (randomScale1 * 55.0f) + 75.0f,
                   (random0 % 26U) + 0x19, (random1 % 101U) + 0x64,
                   0xA, 0x19, 0, -1, 0, 0, 0,
                   trail->eventKey, trail->link.group);
}
struct SpriteGroundCopy;

void *rocket_create_sprite(ModelEffect *rocket) {
    s32 flags;
    SpriteEffectParams descriptor;
    RocketSpriteChoices choices;

    choices = gRocketSpriteTextureChoices;
    descriptor.texture = choices.values[random_u32() & 3];
    descriptor.modes = 0x1303;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0;
    descriptor.timer = 0x12C;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.red = 0xFF;
    descriptor.green = 0xFF;
    descriptor.blue = 0xFF;
    descriptor.colorAlpha = 0xFF;
    descriptor.red2 = 0xFF;
    descriptor.green2 = 0xFF;
    descriptor.blue2 = 0xFF;
    descriptor.alpha = 0xFF;
    descriptor.intensity = 0xFF;
    descriptor.halfWidth = descriptor.halfHeight = (random_fraction() * 500.0f) + 900.0f;
    descriptor.position = rocket->position;
    descriptor.offset = gVectorZero;
    descriptor.velocity = gVectorZero;
    descriptor.fadeTime = 1;
    descriptor.fadeRate = 0xFF;
    descriptor.resizeTime = 1;
    descriptor.gravity = 0.0f;
    descriptor.resizeRate = 1.0f;
    flags = ((random_u32() & 1) ? 0x40 : 0) | ((random_u32() & 1) ? 0x80 : 0);
    descriptor.flags = flags | 0x8000 | 0x4000 | 0x40000 | 0x800000;
    descriptor.primMode = 6;
    descriptor.envMode = 5;
    descriptor.updateCallback = -1;
    descriptor.expiredCallback = -1;
    descriptor.drawCallback = -1;
    descriptor.callbackSet = 0;
    descriptor.visibility = 0;
    descriptor.viewMask = 0xFF;
    return sprite_effect_create_with_ground(&descriptor, 1, 0, 0,
                          rocket->eventKey, rocket->link.group);
}
