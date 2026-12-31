#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/buga_ground_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

void matrix_transform_offset(const f32 *, f32 *, s32);
s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);

/* The point of joint 47 and the point of joint 40 that buga_get_ground_effect_point hands to matrix_transform_offset. */
const f32 gBugaJoint47GroundOffset[3] = { 7.0f, 0.0f, 0.0f };
const f32 gBugaJoint40GroundOffset[3] = { -7.0f, 0.0f, 0.0f };

s32 buga_get_ground_effect_point(f32 *out, Actor *actor, s32 ground, u8 eventParam) {
    f32 position[3];
    const f32 *offset;
    s32 matrix;

    if ((eventParam != 1) && (eventParam != 2)) {
        return 0;
    }
    if (eventParam == 1) {
        offset = gBugaJoint40GroundOffset;
    } else {
        offset = gBugaJoint47GroundOffset;
    }
    if (eventParam == 1) {
        matrix = (s32)&actor->jointMatrices[40];
    } else {
        matrix = (s32)&actor->jointMatrices[47];
    }
    matrix_transform_offset(offset, out, matrix);
    if (ground == 0) {
        return 1;
    }
    position[0] = out[0];
    position[1] = out[1] + 100.0f;
    position[2] = out[2];
    collision_get_actor_ground((void *)ground, actor);
    return collision_find_ground(position, 0, out[1] - 500.0f, (void *)ground);
}
s32 buga_select_ground_effect(s32 effectKind, s32 actor) {
    return 0xB;
}
typedef struct BugaGroundMarkGrowth {
    s16 duration;
    f32 scale;
    u8 unk_8[4];
} BugaGroundMarkGrowth;

typedef struct BugaGroundMark {
    BeamEffect beam;
    u8 unk_110[0x18];
    BugaGroundMarkGrowth tail;
} BugaGroundMark;

void camera_shake(Camera *, s32, s32);
f32 random_fraction(void);
void *memcpy(void *, const void *, u32);
s32 effect_queue_push(void *, void *, u8);
void arc_run_point_callback(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, u8 *, u8);

void buga_ground_effect(Actor *actor, s32 eventParam, s32 yawOffset) {
    f32 position[3];
    u8 buffer[0x20];
    f32 ground;
    f32 red;
    f32 green;
    f32 blue;
    u8 r;
    u8 g;
    u8 b;
    BugaGroundMarkGrowth tail;
    BeamEffectParams packet;
    BugaGroundMark *result;
    s16 colors[4][5];
    s16 count;
    s16 sparks;
    u8 sparkColor[4];

    if (actor->jointMatrices == NULL) {
        return;
    }
    if (buga_get_ground_effect_point(position, actor, (s32)&ground, (u8)eventParam) == 0) {
        return;
    }
    camera_shake(&gCameras[gPlayerViewLastIndex], 7, 1);
    explosion_rumble_create(position, 1502.0f, 3000.0f, 0.00033333333f, 0xC, 0xF, 0xFF, 0);
    {
        void dust_get_color_at_z(f32, f32 *, f32 *, f32 *);

        dust_get_color_at_z(position[2], &red, &green, &blue);
        r = red;
        g = green;
        b = blue;
    }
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
    if (eventParam == 1) {
        packet.texture = 0x4C;
    } else {
        packet.texture = 0x4B;
    }
    packet.modes = 0x2603;
    packet.timer = 2;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0xFF;
    packet.green = 0xFF;
    packet.blue = 0xFF;
    packet.colorAlpha = 0xFF;
    packet.width = packet.height = ((random_fraction() * 50.0f) + 325.0f) * 0.001f;
    packet.flags = 0x401C0000;
    packet.unk_34.x = 1.0f;
    packet.unk_34.y = 1.0f;
    packet.unk_34.z = 1.0f;
    packet.position.x = position[0];
    packet.unk_28.x = 0.0f;
    packet.unk_28.y = 0.0f;
    packet.unk_28.z = 0.0f;
    packet.position.y = ground + 10.0f;
    packet.position.z = position[2];
    packet.alpha = (random_u32() % 51U) + 0xA0;
    packet.intensity = 0xFF;
    tail.duration = (random_u32() & 3) + 7;
    tail.scale = ((random_fraction() * 30.0f) + 30.0f) * packet.width * 0.001f;
    packet.unk_46 = 0;
    packet.unk_47 = 6;
    // RULE-EXCEPTION: R17, unused yawOffset reused as the offset; a new local grows the frame from 0x130 (addiu sp,sp,-0x130 at 0x150CB1F4) to 0x138
    yawOffset = (eventParam == 1) ? -8 : 8;
    result = beam_effect_create_on_ground(
        &packet, (s32)colors, 0, 0x17, 0, 0,
        (actor->facingAngle >> 8) - yawOffset, 500.0f, 500.0f, 0,
        (s32)buffer, 1, 8, 0xFF, 0);
    if (result != NULL) {
        memcpy(&result->tail, &tail, 8);
        if (effect_queue_push(gBugaGroundMarkQueue, result, 2) == 0) {
            effect_destroy(result);
        }
    }
    count = (random_u32() & 0xF) + 0xA;
    arc_run_point_callback(position[0], position[1], position[2], (random_fraction() * 59.0f) + 80.0f,
                  0, 0xFF, count, 0xE, 0, 0.0f, NULL, 0xFF);
    sparks = (random_u32() & 0xF) + 5;
    sparkColor[0] = r;
    sparkColor[1] = g;
    sparkColor[2] = b;
    arc_run_point_callback(position[0], position[1], position[2], (random_fraction() * 59.0f) + 70.0f,
                  0, 0xFF, sparks, 0xF, 0, 0.0f, sparkColor, 0xFF);
}
s32 quad_effect_fade_32_slot_10(QuadEffect *quad) {
    s16 timer;
    s32 alpha;

    timer = quad->timer;
    if (timer < 0x20) {
        alpha = timer * 8;
        if (alpha < (s32)quad->alpha) {
            quad->alpha = (u8) alpha;
        }
    }
    return 1;
}
void math_spherical_to_vector(s16, s16, f32, void *);
f32 random_fraction(void);

typedef struct BugaGroundModelParams {
    ModelEffectParams params;
    u8 unk_7C[4];
} BugaGroundModelParams;

void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

s32 arc_point_buga_ground_fragment(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                   s32 originXBits, s32 originYBits, s32 originZBits, s32 yaw, s32 baseAngle,
                   s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, s32 eventKey) {
    BugaGroundModelParams packet;
    f32 fraction;
    u32 random;

    packet.params.position.x = positionX;
    packet.params.position.y = positionY;
    packet.params.position.z = positionZ;
    packet.params.scale.z = packet.params.scale.y = packet.params.scale.x = 1.0f;
    packet.params.flags = 0x29E8;
    packet.params.rotation.z = packet.params.rotation.y = packet.params.rotation.x = 0.0f;
    packet.params.rotationSpeed.y = 0.0f;
    packet.params.groundOffset = 1.0f;
    packet.params.modelIndex = 0x20;
    packet.params.bounce = 0.2f;
    random = random_u32();
    fraction = random_fraction();
    math_spherical_to_vector(((s16 *)&yaw)[1], (s16)((random % 36U) - 0x37),
                 ((fraction * 200.0f) + 200.0f) * 0.1f, &packet.params.velocity.x);
    packet.params.rotationSpeed.x = ((random_fraction() * 300.0f) + -149.0f) * 0.1f;
    packet.params.rotationSpeed.z = ((random_fraction() * 300.0f) + -149.0f) * 0.1f;
    packet.params.timer = (random_u32() % 33U) + 0x20;
    packet.params.gravity = ((random_fraction() * 603.0f) + -2402.0f) * 0.001f;
    packet.params.xzScale = packet.params.yScale = ((random_fraction() * 300.0f) + 101.0f) * 0.001f;
    packet.params.callbackSet = 0;
    packet.params.visibility = 0;
    packet.params.alpha = (random_u32() % 101U) + 0x9B;
    packet.params.updateCallback = 2;
    packet.params.updateCallback2 = 0;
    packet.params.groundCallback = 0;
    packet.params.secondListCallback = 0;
    packet.params.wallCallback = 0;
    packet.params.expiredCallback = 0;
    packet.params.impactCallback = 0;
    packet.params.matrixCallback = 0;
    packet.params.lightMode = 2;
    packet.params.actor = 0;
    packet.params.actorKey = 0;
    packet.params.fadeTime = 0x20;
    packet.params.fadeRate = 7;
    model_effect_create(&packet.params, 3, 0xFF, 0, ((u8 *)&eventKey)[3], 0);
    return 1;
}

s32 buga_ground_mark_update(BugaGroundMark *mark) {
    f32 growth;
    s16 timer;
    s32 alpha;

    mark->tail.duration = (s16) (mark->tail.duration - gFrameTicks);
    if (mark->tail.duration > 0) {
        growth = mark->tail.scale * gFrameTimeStep;
        mark->beam.width = mark->beam.width + growth;
        mark->beam.height = mark->beam.height + growth;
    }
    if (mark->beam.flags & 1) {
        timer = mark->beam.timer;
        if (timer < 0x20) {
            alpha = timer * 8;
            if (alpha < (s32) mark->beam.alpha) {
                mark->beam.alpha = (u8) alpha;
            }
        }
    }
    return 1;
}
void *memcpy(void *, const void *, u32);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);

s32 arc_point_buga_ground_dust(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                   s32 originXBits, s32 originYBits, s32 originZBits, s32 yaw, s32 baseAngle,
                   s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, s32 eventKey) {
    SpriteEffect *sprite;
    SpriteEffectParams packet;
    f32 size;
    f32 damping;
    f32 fraction;
    u32 pitchRandom;

    packet.texture = 0x29;
    packet.modes = 0xE03;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.timer = (random_u32() % 41U) + 0x28;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red2 = 0xB0;
    packet.green2 = 0xA0;
    packet.blue2 = 0x2A;
    packet.red = 0x40;
    packet.green = 0xB;
    packet.blue = 0x6A;
    packet.colorAlpha = 0xFF;
    packet.alpha = (random_u32() % 157U) + 0x64;
    packet.intensity = 0xFF;
    packet.primMode = 3;
    packet.envMode = 3;
    size = (random_fraction() * 401.0f) + 300.0f;
    packet.halfWidth = size;
    packet.halfHeight = size;
    packet.position.x = positionX;
    packet.position.y = positionY;
    packet.position.z = positionZ;
    pitchRandom = random_u32();
    fraction = random_fraction();
    math_spherical_to_vector(((s16 *)&yaw)[1], (s16) ((pitchRandom % 26U) - 0x19),
                             ((fraction * 500.0f) + 1000.0f) * 0.01f, &packet.velocity);
    packet.flags = 0xE05;
    packet.gravity = 0.0f;
    if (random_u32() & 1) {
        packet.flags |= 0x40;
    }
    if (random_u32() & 1) {
        packet.flags |= 0x80;
    }
    packet.updateCallback = 7;
    packet.expiredCallback = -1;
    packet.fadeTime = 0x19;
    packet.fadeRate = 0xA;
    packet.resizeTime = 0x3C;
    packet.resizeRate = 1.02f;
    damping = 0.9620001f;
    sprite = sprite_effect_create(&packet, 1U, 4, ((u8 *)&eventKey)[3], 1);
    if (sprite != 0) {
        memcpy(sprite + 1, &damping, 4U);
    }
    return 1;
}
s32 buga_ground_dust_update(SpriteEffect *sprite, s32 arg1) {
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
s32 model_effect_move_with_gravity_and_spin(ModelEffect *fragment) {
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
void buga_ground_mark_start_fade(BeamEffect *beam) {
    beam->flags |= 1;
    beam->timer = 0x20;
}
