#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/dinosaur_ground_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

void matrix_transform_offset(const f32 *, f32 *, s32);
s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);

/* The two attachment points of dinosaur_get_ground_effect_point, for event 2 and 1.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
static const f32 sDinosaurJoint25GroundOffset[3] = { -19.0f, 0.0f, 25.0f };
static const f32 sDinosaurJoint32GroundOffset[3] = { 19.0f, 0.0f, 25.0f };

s32 dinosaur_get_ground_effect_point(f32 *out, Actor *actor, s32 ground, u8 eventParam) {
    f32 position[3];
    const f32 *offset;
    s32 matrix;

    if ((eventParam != 1) && (eventParam != 2)) {
        return 0;
    }
    if (eventParam == 1) {
        offset = sDinosaurJoint32GroundOffset;
    } else {
        offset = sDinosaurJoint25GroundOffset;
    }
    if (eventParam == 1) {
        matrix = (s32)&actor->jointMatrices[0x20];
    } else {
        matrix = (s32)&actor->jointMatrices[0x19];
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
s32 dinosaur_select_ground_effect(s32 effectKind, s32 actor) {
    return 0xC;
}
/* The local that dinosaur_ground_effect copies a BeamSprayTail from; its frame has 4 bytes more. */
typedef struct DinosaurGroundMarkGrowth {
    s16 duration;
    f32 scale;
    u8 unk_8[4];
} DinosaurGroundMarkGrowth;

void dust_get_color_at_z(f32, f32 *, f32 *, f32 *);
void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
void arc_run_point_callback(f32, f32, s32, f32, s16, s16, s16, u8, s32, f32, s32, u8);

void dinosaur_ground_effect(Actor *actor, s32 eventParam, s32 timer) {
    f32 position[3];
    u8 buffer[0x20];
    f32 ground;
    f32 red;
    f32 green;
    f32 blue;
    DinosaurGroundMarkGrowth tail;
    BeamEffectParams packet;
    BeamSprayEffect *result;
    s16 colors[4][5];
    s16 count;
    u8 r;
    u8 g;
    u8 b;

    if (actor == NULL) {
        return;
    }
    if (actor->jointMatrices == 0) {
        return;
    }
    if (dinosaur_get_ground_effect_point(position, actor, (s32)&ground, (u8)eventParam) == 0) {
        return;
    }
    if (gLevel == LEVEL_W1_DINO_ARENA) {
        dust_get_color_at_z(position[2], &red, &green, &blue);
        r = red;
        g = green;
        b = blue;
    } else {
        b = 0xFF;
        g = 0xFF;
        r = 0xFF;
    }
    colors[0][0] = r;
    colors[0][1] = g;
    colors[0][2] = b;
    colors[0][3] = 0xB4;
    colors[0][4] = 0;
    colors[1][0] = r;
    colors[1][1] = g;
    colors[1][2] = b;
    colors[1][3] = 0xB4;
    colors[1][4] = 0;
    colors[2][0] = r;
    colors[2][1] = g;
    colors[2][2] = b;
    colors[2][3] = 0xB4;
    colors[2][4] = 0;
    colors[3][0] = r;
    colors[3][1] = g;
    colors[3][2] = b;
    colors[3][3] = 0xB4;
    colors[3][4] = 0;
    packet.texture = 0x50;
    packet.modes = 0x2502;
    packet.timer = (random_u32() % 61U) + 0x58;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0xFF;
    packet.green = 0xFF;
    packet.blue = 0xFF;
    packet.colorAlpha = 0xFF;
    packet.width = packet.height = ((random_fraction() * 21.0f) + 91.0f) * 0.001f;
    packet.flags = 0x401C0001;
    packet.unk_34.x = 1.0f;
    packet.unk_34.y = 1.0f;
    packet.unk_34.z = 1.0f;
    packet.position.x = position[0];
    packet.unk_28.x = 0.0f;
    packet.unk_28.y = 0.0f;
    packet.unk_28.z = 0.0f;
    packet.position.y = ground;
    packet.position.z = position[2];
    packet.alpha = (random_u32() % 41U) + 0x50;
    packet.intensity = 0xFF;
    tail.duration = packet.timer - (random_u32() % 6U) - 8;
    tail.scale = ((random_fraction() * 40.0f) + 51.0f) * packet.width * 0.001f;
    packet.unk_46 = 0;
    packet.unk_47 = 6;
    {
        result = beam_effect_create_on_ground(
            &packet, (s32)colors, 0, 0x16, 0, 0,
            (actor->facingAngle >> 8) - ((eventParam == 1) ? -10 : 10), 500.0f, 500.0f, 0,
            (s32)buffer, 1, 8, 0xFF, 0);
        if (result != NULL) {
            memcpy(&result->tail, &tail, 8);
        }
    }
    count = (random_u32() % 11U) + 5;
    arc_run_point_callback(position[0], position[1], *(s32 *)&position[2],
                  (random_fraction() * 17.0f) + 29.0f, 0, 0xFF, count, 0x10, 0, 0.0f, 0, 0xFF);
}
s32 quad_effect_fade_32_slot_11(QuadEffect *quad) {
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

s32 dinosaur_ground_mark_update(BeamSprayEffect *mark) {
    f32 growth;
    BeamSprayTail *tail;
    s32 alpha;

    if (mark->beam.flags & 1) {
        tail = &mark->tail;
        if (mark->beam.timer < 0x20) {
            alpha = mark->beam.timer * 8;
            if (alpha < (s32) mark->beam.alpha) {
                mark->beam.alpha = (u8) alpha;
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

s32 arc_point_dinosaur_ground_dust(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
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
    packet.timer = (random_u32() & 0xF) + 0x19;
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
    packet.halfHeight = (random_fraction() * 202.0f) + 101.0f;
    packet.position.x = positionX;
    packet.position.y = positionY;
    packet.position.z = positionZ;
    size = packet.halfHeight;
    packet.halfWidth = size;
    pitchRandom = random_u32();
    fraction = random_fraction();
    math_spherical_to_vector(((s16 *)&yaw)[1], (s16) ((pitchRandom % 21U) - 0x14),
                             ((fraction * 301.0f) + 500.0f) * 0.01f, &packet.velocity);
    packet.flags = 0xE05;
    packet.gravity = 0.0f;
    if (random_u32() & 1) {
        packet.flags |= 0x40;
    }
    if (random_u32() & 1) {
        packet.flags |= 0x80;
    }
    packet.updateCallback = 6;
    packet.expiredCallback = -1;
    packet.fadeTime = 0xF;
    packet.fadeRate = 0x11;
    packet.resizeTime = 0x19;
    packet.resizeRate = 1.04f;
    damping = 0.94900006f;
    sprite = sprite_effect_create(&packet, 1U, 4, ((u8 *)&eventKey)[3], 1);
    if (sprite != 0) {
        memcpy(sprite + 1, &damping, 4U);
    }
    return 1;
}

s32 dinosaur_ground_dust_update(SpriteEffect *sprite, s32 arg1) {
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
