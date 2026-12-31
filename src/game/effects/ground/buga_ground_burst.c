#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/buga_ground_burst.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_queue_render_groups.md
 */

void arc_run_point_callback(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
s32 collision_find_ground(f32 *, u16, f32, f32 *);
void collision_get_actor_ground(f32 *, void *);

void buga_emit_ground_burst(Actor *actor, u8 eventKey, s32 arg2) {
    f32 position[3];

    if (actor == 0) {
        return;
    }
    {
        CollisionSurfaceHit hit;

        collision_get_actor_ground(&hit.height, actor);
        position[0] = actor->x_position;
        position[1] = actor->y_position + 1000.0f;
        position[2] = actor->z_position;
        if (collision_find_ground(position, 0, actor->y_position - 3000.0f, &hit.height) == 0) {
            return;
        }
        position[1] = hit.height;
    }
    arc_run_point_callback(position[0], position[1], position[2], 251.0f, 0, 0xFF,
                   (random_u32() & 0xF) + 0x23, 0x17, 0, 0.0f, 0, eventKey);
    arc_run_point_callback(position[0], position[1], position[2], 290.0f, 0, 0xFF,
                   (random_u32() % 21U) + 0x1E, 0x18, 0, 0.0f, 0, eventKey);
}
void *memcpy(void *, const void *, u32);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
f32 random_fraction(void);

s32 arc_point_buga_burst_dust(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                   s32 originXBits, s32 originYBits, s32 originZBits, s32 yaw, s32 baseAngle,
                   s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, s32 eventKey) {
    SpriteEffect *sprite;
    SpriteEffectParams packet;
    f32 size;
    f32 damping;
    f32 fraction;
    u32 pitchRoll;

    packet.texture = 0x29;
    packet.modes = 0xE03;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.timer = (random_u32() % 41U) + 0x32;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red2 = 0xB0;
    packet.green2 = 0xA0;
    packet.blue2 = 0x2A;
    packet.red = 0x40;
    packet.green = 0xB;
    packet.blue = 0x6A;
    packet.colorAlpha = 0xFF;
    packet.alpha = (random_u32() % 101U) + 0x64;
    packet.intensity = 0xFF;
    packet.primMode = 3;
    packet.envMode = 3;
    size = (random_fraction() * 401.0f) + 404.0f;
    packet.halfWidth = size;
    packet.halfHeight = size;
    packet.position.x = positionX;
    packet.position.y = positionY;
    packet.position.z = positionZ;
    pitchRoll = random_u32();
    fraction = random_fraction();
    math_spherical_to_vector(((s16 *)&yaw)[1], (s16) ((pitchRoll % 20U) - 0x13),
                             ((fraction * 150.0f) + 150.0f) * 0.1f, &packet.velocity);
    packet.flags = 0xE05;
    packet.gravity = 0.0f;
    if (random_u32() & 1) {
        packet.flags |= 0x40;
    }
    if (random_u32() & 1) {
        packet.flags |= 0x80;
    }
    packet.updateCallback = 0xA;
    packet.expiredCallback = -1;
    packet.fadeTime = 0x1E;
    packet.fadeRate = 8;
    packet.resizeTime = 0x46;
    packet.resizeRate = 1.0196f;
    damping = 0.95091f;
    sprite = sprite_effect_create(&packet, 1U, 4, ((u8 *)&eventKey)[3], 1);
    if (sprite != 0) {
        memcpy(sprite + 1, &damping, 4U);
    }
    return 1;
}
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

s32 arc_point_buga_burst_fragment(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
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
    math_spherical_to_vector(((s16 *)&yaw)[1], (s16)((random % 41U) - 0x3D),
                 ((magnitude * 101.0f) + 150.0f) * 0.1f,
                 &packet.velocity.x);
    packet.rotationSpeed.x = ((random_fraction() * 260.0f) + -130.0f) * 0.1f;
    packet.rotationSpeed.z = ((random_fraction() * 260.0f) + -130.0f) * 0.1f;
    packet.timer = (random_u32() % 21U) + 0x32;
    packet.gravity = ((random_fraction() * 311.0f) + -1217.0f) * 0.001f;
    size = (random_fraction() * 302.0f) + 52.0f;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.xzScale = packet.yScale = size * 0.001f;
    packet.alpha = (random_u32() % 76U) + 0xB4;
    packet.updateCallback = 8;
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
