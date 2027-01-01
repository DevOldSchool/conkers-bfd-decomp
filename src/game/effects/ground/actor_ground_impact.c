#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/actor_ground_impact.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_particle_composite.md
 */

typedef struct GroundImpactType {
    u8 texture;
    u8 joint;
    f32 localOffset[3];
    u8 alphaBase;
    u8 alphaRange;
    s16 growTicksBase;
    s16 growTicksRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 growthBase;
    f32 growthRange;
    s16 headingOffset;
} GroundImpactType;

/* The three kinds of ground impact of actor_create_ground_impact: texture, joint and joint-space point, then the base
 * and random part of the mark's alpha, of the ticks it grows for, of its size and of its growth rate, and a turn of the
 * heading. actor_animation_events calls it with rows 0, 1 and 2.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const GroundImpactType gGroundImpactTypes[3] = {
    { 78, 27, { -68.0f, 0.0f, -3.0f }, 190, 65, 12, 6, 0.18f, 0.040000003f, 0.1f, 0.060000002f, -114 },
    { 78, 27, { -68.0f, 0.0f, -3.0f }, 190, 65, 17, 6, 0.18f, 0.040000003f, 0.09f, 0.05f, -114 },
    { 77, 27, { 0.0f, 0.0f, 40.0f }, 150, 50, 15, 8, 0.2f, 0.1f, 0.080000006f, 0.040000003f, 0 },
};

typedef struct GroundImpactRingParams {
    Vec3f position;
    u8 flags;
    s8 checkCallback;
    u8 unk_0E[2];
    f32 speed;
    s32 segments;
    s16 remaining, growUntil;
    f32 growRate;
    s16 shrinkFrom;
    u8 unk_22[2];
    f32 shrinkRate, emissionRate;
    s8 emitCallback, updateCallback;
    u8 unk_2E[2];
} GroundImpactRingParams;

void matrix_transform_offset(const f32 *, f32 *, s32);
s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);
void dust_get_color_at_z(f32, f32 *, f32 *, f32 *);
f32 random_fraction(void);
void *memcpy(void *, const void *, u32);
void arc_run_point_callback(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
void *impact_ring_create(GroundImpactRingParams *, s32, u8, s32);

void actor_create_ground_impact(Actor *actor, u8 kind, s32 group, u8 eventKey) {
    Vec3f position;
    const GroundImpactType *entry;
    f32 red;
    f32 green;
    f32 blue;
    u8 r;
    u8 g;
    u8 b;
    u8 buffer[0x20];
    f32 ground;

    if (actor == NULL) {
        return;
    }
    if (actor->jointMatrices == NULL) {
        return;
    }
    collision_get_actor_ground(&ground, actor);
    entry = &gGroundImpactTypes[kind];
    matrix_transform_offset(entry->localOffset, &position.x, (s32)&actor->jointMatrices[entry->joint]);
    {
        f32 probe[3];

        probe[0] = position.x;
        probe[1] = position.y + 200.0f;
        probe[2] = position.z;
        if (collision_find_ground(probe, 0, position.y - 2000.0f, &ground) != 0) {
            position.y = ground;
        } else {
            return;
        }
    }
    dust_get_color_at_z(position.z, &red, &green, &blue);
    r = red;
    g = green;
    b = blue;
    {
        BeamSprayTail tail;
        BeamEffectParams packet;
        BeamSprayEffect *result;
        s16 colors[4][5];

        colors[0][0] = r;
        colors[0][1] = g;
        colors[0][2] = b;
        colors[0][3] = 0xFF;
        colors[0][4] = 0;
        colors[1][0] = r;
        colors[1][1] = g;
        colors[1][2] = b;
        colors[1][3] = 0xFF;
        colors[1][4] = 0;
        colors[2][0] = r;
        colors[2][1] = g;
        colors[2][2] = b;
        colors[2][3] = 0xFF;
        colors[2][4] = 0;
        colors[3][0] = r;
        colors[3][1] = g;
        colors[3][2] = b;
        colors[3][3] = 0xFF;
        colors[3][4] = 0;
        packet.texture = entry->texture;
        packet.modes = 0x2601;
        packet.timer = (random_u32() % 51U) + 0x84;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.red = 0xFF;
        packet.green = 0xFF;
        packet.blue = 0xFF;
        packet.colorAlpha = 0xFF;
        packet.width = packet.height = (random_fraction() * entry->sizeRange) + entry->sizeBase;
        packet.position.x = position.x;
        packet.position.y = position.y + 10.0f;
        packet.flags = 0x1C0001;
        packet.unk_34.x = 1.0f;
        packet.unk_34.y = 1.0f;
        packet.unk_34.z = 1.0f;
        packet.unk_28.x = 0.0f;
        packet.unk_28.y = 0.0f;
        packet.unk_28.z = 0.0f;
        packet.position.z = position.z;
        packet.alpha = (random_u32() % (entry->alphaRange + 1)) + entry->alphaBase;
        packet.intensity = 0xFF;
        packet.unk_46 = 0;
        packet.unk_47 = 6;
        tail.duration = packet.timer - (random_u32() % (entry->growTicksRange + 1)) - entry->growTicksBase;
        tail.scale = ((random_fraction() * entry->growthRange) + entry->growthBase) * packet.width;
        result = beam_effect_create_on_ground(&packet, (s32)colors, 0, 0x18, 0, 0,
                               (actor->facingAngle >> 8) + entry->headingOffset, 500.0f, 500.0f, 0,
                               (s32)buffer, 1, 8, eventKey, group);
        if (result != NULL) {
            memcpy(&result->tail, &tail, 8);
        }
    }
    {
        s16 dustCount;

        dustCount = (random_u32() % 1U) + 0x29;
        arc_run_point_callback(position.x, position.y, position.z, (random_fraction() * 50.0f) + 80.0f,
                      0, 0xFF, dustCount, 0x11, 0, 0.0f, 0, eventKey);
    }
    {
        GroundImpactRingParams ring;
        // RULE-EXCEPTION: frame, the reference reserves a home at 0x6C that no instruction touches; without this local rgb sits at 0x68 not 0x64 (sb $t1,0x64(sp) at 0x150CC584; score 17)
        s32 frames;

        ring.position = position;
        ring.flags = 1;
        ring.checkCallback = -1;
        ring.speed = 70.6f;
        ring.segments = 0xC;
        ring.remaining = 0x28;
        ring.growUntil = 0x1E;
        frames = ring.remaining - ring.growUntil;
        ring.growRate = 13.900001f / frames;
        ring.shrinkFrom = 0x19;
        ring.shrinkRate = 13.900001f / ring.shrinkFrom;
        ring.emissionRate = 0.0f;
        ring.emitCallback = -1;
        ring.updateCallback = -1;
        impact_ring_create(&ring, 0, 0xFF, 1);
    }
    {
        s16 debrisCount;
        u8 rgb[3];

        debrisCount = (random_u32() % 14U) + 0xF;
        rgb[0] = r;
        rgb[1] = g;
        rgb[2] = b;
        arc_run_point_callback(position.x, position.y, position.z, (random_fraction() * 70.0f) + 70.0f,
                      0, 0xFF, debrisCount, 0x12, 0, 0.0f, (s32)rgb, eventKey);
    }
    explosion_rumble_create(&position, 500.0f, 5000.0f, 0.0002f, 0xC, 0xF, 0xFF, 0);
}

s32 ground_impact_mark_update(BeamSprayEffect *mark) {
    f32 growth;
    BeamSprayTail *tail;
    s32 alphaLimit;

    if (mark->beam.flags & 1) {
        tail = &mark->tail;
        if (mark->beam.timer < 0x20) {
            alphaLimit = mark->beam.timer * 8;
            if (alphaLimit < (s32) mark->beam.alpha) {
                mark->beam.alpha = (u8) alphaLimit;
            }
        }
        if (tail->duration < mark->beam.timer) {
            growth = tail->scale * gFrameTimeStep;
            mark->beam.width = (f32) (mark->beam.width + growth);
            mark->beam.height = (f32) (mark->beam.height + growth);
        }
    }
    return 1;
}
void *memcpy(void *, const void *, u32);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
f32 random_fraction(void);

s32 arc_point_ground_impact_dust(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                   s32 originXBits, s32 originYBits, s32 originZBits, s32 yaw, s32 baseAngle,
                   s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, s32 eventKey) {
    SpriteEffect *sprite;
    SpriteEffectParams packet;
    f32 size;
    f32 damping;
    f32 magnitude;
    u32 pitchRoll;

    packet.texture = 0x29;
    packet.modes = 0xE03;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.timer = (random_u32() & 0xF) + 0x14;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red2 = 0xB0;
    packet.green2 = 0xA0;
    packet.blue2 = 0x2A;
    packet.red = 0x40;
    packet.green = 0xB;
    packet.blue = 0x6A;
    packet.colorAlpha = 0xFF;
    packet.alpha = (random_u32() % 156U) + 0x64;
    packet.intensity = 0xFF;
    packet.primMode = 3;
    packet.envMode = 3;
    size = (random_fraction() * 401.0f) + 300.0f;
    packet.halfWidth = size;
    packet.halfHeight = size;
    packet.position.x = positionX;
    packet.position.y = positionY;
    packet.position.z = positionZ;
    pitchRoll = random_u32();
    magnitude = ((random_fraction() * 200.0f) + 350.0f) * 0.1f;
    math_spherical_to_vector(((s16 *)&yaw)[1], (s16) ((pitchRoll % 21U) - 0x19), magnitude, &packet.velocity);
    packet.flags = 0xE05;
    packet.gravity = 0.0f;
    if (random_u32() & 1) {
        packet.flags |= 0x40;
    }
    if (random_u32() & 1) {
        packet.flags |= 0x80;
    }
    packet.updateCallback = 8;
    packet.expiredCallback = -1;
    packet.fadeTime = 0xA;
    packet.fadeRate = 0x19;
    packet.resizeTime = 0x1B;
    packet.resizeRate = 1.04f;
    damping = 0.901f;
    sprite = sprite_effect_create(&packet, 1U, 4, ((u8 *)&eventKey)[3], 1);
    if (sprite != 0) {
        memcpy(sprite + 1, &damping, 4U);
    }
    return 1;
}

s32 ground_impact_dust_update(SpriteEffect *sprite, s32 arg1) {
    f32 *factor;
    s32 remaining;

    factor = (f32 *)(sprite + 1);
    remaining = gFrameTicks;
    while (remaining != 0) {
        sprite->velocity.x *= *factor;
        sprite->velocity.z *= *factor;
        remaining--;
    }
    return 1;
}
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

s32 arc_point_ground_impact_fragment(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                  s32 originXBits, s32 originYBits, s32 originZBits, s32 yaw, s32 baseAngle,
                  s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, s32 eventKey) {
    f32 size;
    ModelEffectParams packet;
    f32 magnitude;
    u32 random;

    packet.position.x = positionX;
    packet.position.y = positionY;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.flags = 0x29E8;
    packet.rotation.x = 0.0f;
    packet.rotation.y = 0.0f;
    packet.rotation.z = 0.0f;
    packet.rotationSpeed.y = 0.0f;
    packet.groundOffset = 1.0f;
    packet.modelIndex = 0x20;
    packet.position.z = positionZ;
    packet.bounce = 0.2f;
    random = random_u32();
    magnitude = random_fraction();
    math_spherical_to_vector(((s16 *)&yaw)[1], (s16)((random % 44U) - 0x3F),
                 ((magnitude * 200.0f) + 300.0f) * 0.1f,
                 &packet.velocity.x);
    packet.rotationSpeed.x = ((random_fraction() * 260.0f) + -130.0f) * 0.1f;
    packet.rotationSpeed.z = ((random_fraction() * 260.0f) + -130.0f) * 0.1f;
    packet.timer = (random_u32() % 51U) + 0x32;
    packet.gravity = ((random_fraction() * 1500.0f) + -3500.0f) * 0.001f;
    size = (random_fraction() * 500.0f) + 100.0f;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.xzScale = packet.yScale = size * 0.001f;
    packet.alpha = (random_u32() % 101U) + 0x9B;
    packet.updateCallback = 3;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.secondListCallback = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.impactCallback = 0;
    packet.matrixCallback = 0;
    packet.lightMode = 2;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 0x20;
    packet.fadeRate = 7;
    model_effect_create(&packet, 3, 0xFF, 0, ((u8 *)&eventKey)[3], 0);
    return 1;
}

s32 ground_impact_fragment_update(ModelEffect *fragment) {
    f32 *rate = &gFrameTimeStep;

    fragment->position.x += fragment->velocity.x * *rate;
    fragment->position.y += (fragment->velocity.y * *rate) + (fragment->gravity * *rate * *rate * 0.5f);
    fragment->position.z += fragment->velocity.z * *rate;
    fragment->velocity.y += fragment->gravity * *rate;
    fragment->rotation.x += fragment->rotationSpeed.x * *rate;
    fragment->rotation.y += fragment->rotationSpeed.y * *rate;
    fragment->rotation.z += fragment->rotationSpeed.z * *rate;
    return 1;
}
