#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/heavy_footstep.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

u8 camera_shake_unless_in_zone(s32, s32);
void arc_run_point_callback(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
f32 random_fraction(void);
s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);
s32 effect_queue_push(void *, void *, u8);
/* This unit's complete .data section, one pointer at 0x80088750 plus alignment
 * to 0x80088760. projection_footsteps_and_sparks stores it.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void *gHeavyFootstepQueue = NULL;

void actor_create_heavy_footstep(Actor *arg0, u8 arg1, u8 arg2) {
    f32 position[3];
    s32 type;
    s32 angle;
    CollisionSurfaceHit hit;
    f32 probe[3];
    QuadEffectParams packet;
    QuadEffect *created;
    f32 scale;

    angle = (s32)(gCameras[gViewCurrent].viewYaw * 0.7111111f);
    if (arg0 == NULL) {
        return;
    }
    if (arg0->interaction_state == 0 || arg0->interaction_state == 8) {
        return;
    }
    if (arg0->jointMatrices == NULL) {
        return;
    }
    switch (arg1) {
    case 0:
        type = 0x11;
        break;
    case 1:
        type = 0x1A;
        break;
    }
    // RULE-EXCEPTION: cast, the reference tests the field in $v1 and copies it to $a0 (0x150BAC70 or $a0,$v1,$zero); without the (s32) it is loaded into $a0
    matrix_get_position((void *)(s32)arg0->jointMatrices, type, position);
    position[1] = arg0->groundY;
    camera_shake_unless_in_zone(5, 0x4022);
    expanding_quad_create(-1, (s32)position[0], (s32)(position[1] + 6.0f),
                 (s32)position[2], 0x19, 0x12, 0, arg2, 1);
    arc_run_point_callback(position[0], position[1], position[2], random_fraction() * 50.0f + 40.0f,
                 (s16)(angle + 0x3C), (s16)(angle - 0x3C), (random_u32() % 11U) + 0x1E, 5, 0, 0.0f, 0, arg2);
    collision_get_actor_ground(&hit, arg0);
    probe[0] = position[0];
    probe[1] = position[1] + 100.0f;
    probe[2] = position[2];
    if (collision_find_ground(probe, 0, position[1] - 100.0f, &hit) != 0) {
        scale = random_fraction() * 200.0f + 200.0f;
        packet.texture = 0x2A;
        packet.callbackSet = 0;
        packet.flags = 0x7340;
        packet.timer = 0x12C;
        packet.frame = 0;
        packet.frameSpeed = (random_u32() % 2001U) + 0x7D0;
        packet.alpha = 0xFF;
        packet.intensity = 0xFF;
        packet.red = 0;
        packet.green = 0;
        packet.blue = 0;
        packet.colorAlpha = 0xFF;
        packet.unk_16 = 0;
        packet.unk_17 = 0xD;
        packet.viewMask = 0xFF;
        packet.unk_1C = 0;
        packet.unk_18 = 0x170002;
        created = quad_effect_create_on_triangle(&packet, 0, 0, (s32)&hit.points[0],
                                position[0], hit.height, position[2], scale, scale,
                                random_u32() & 0xFF, (random_u32() & 1) * 2 + (random_u32() & 1),
                                4, arg2, 0);
        if (created != NULL) {
            if (effect_queue_push(gHeavyFootstepQueue, created, 1) == 0) {
                effect_destroy(created);
            }
        }
    }
    arc_run_point_callback(position[0], position[1], position[2], random_fraction() * 40.0f + 60.0f,
                 (s16)(angle + 0x3C), (s16)(angle - 0x3C), (random_u32() % 7U) + 6, 6, 0, 0.0f, 0, arg2);
}
typedef struct HeavyFootstepDustParams {
    u32 geometrySet;
    u32 geometryClear;
    s16 modes;
    s16 timer;
    u32 frame;
    u32 frameSpeed;
    u8 color0[4];
    u8 color1[4];
    u8 intensity;
    u8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 unk_22;
    f32 unk_24;
    f32 scale[2];
    f32 position[3];
    u8 unk_3C[0xC];
    f32 velocity[3];
    f32 gravity;
    u32 flags;
    u8 unk_5C[4];
    s8 dimensions[4];
} HeavyFootstepDustParams;
typedef union GameBAFECAngle { s16 value; u8 byte[2]; } GameBAFECAngle;
void *memcpy(void *, const void *, u32);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
f32 random_fraction(void);

s32 arc_point_heavy_footstep_dust(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                                  s32 originXBits, s32 originYBits, s32 originZBits,
                                  s32 yaw, s32 baseAngle, s32 radiusBits,
                                  s32 userParam, s32 userValueBits, s32 userData, s32 eventKey) {
    f32 scale;
    f32 horizontal;
    SpriteEffect *created;
    HeavyFootstepDustParams packet;
    f32 speed;
    f32 damping;
    s16 angle;
    f32 cosine;
    f32 sine;
    f32 angle_cosine;
    f32 angle_sine;

    cosine = effect_cos_byte(yaw - 0x40);
    sine = effect_cos_byte(yaw);
    packet.texture = 0x29;
    packet.modes = 0xE03;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.timer = (random_u32() % 36U) + 0x46;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.color1[0] = 0xB0;
    packet.color1[1] = 0xA0;
    packet.color1[2] = 0x2A;
    packet.color0[0] = 0x40;
    packet.color0[1] = 0xB;
    packet.color0[2] = 0x6A;
    packet.color0[3] = 0xFF;
    packet.color1[3] = (random_u32() % 52U) + 0x5A;
    packet.intensity = 0xFF;
    packet.dimensions[0] = 3;
    packet.dimensions[1] = 3;
    scale = random_fraction() * 165.0f + 800.0f;
    packet.scale[0] = scale;
    packet.scale[1] = scale;
    packet.position[0] = positionX;
    packet.position[1] = positionY;
    packet.position[2] = positionZ;
    angle = (random_u32() % 11U) - 0xC;
    angle_cosine = effect_cos_byte(angle - 0x40);
    angle_sine = effect_cos_byte(angle);
    speed = random_fraction() * 11.0f + 15.0f;
    packet.flags = 0xE05;
    horizontal = speed * angle_sine;
    packet.velocity[0] = horizontal * cosine;
    packet.velocity[1] = -speed * angle_cosine;
    packet.velocity[2] = horizontal * sine;
    packet.gravity = 0.0f;
    if (random_u32() & 1) {
        packet.flags |= 0x40;
    }
    if (random_u32() & 1) {
        packet.flags |= 0x80;
    }
    packet.dimensions[2] = 2;
    packet.dimensions[3] = -1;
    packet.fadeTime = 0x16;
    packet.fadeRate = 0xB;
    packet.unk_22 = 1;
    packet.unk_24 = 1.02f;
    damping = 0.95f;
    created = sprite_effect_create((SpriteEffectParams *)&packet, 0, 4, eventKey, 1);
    if (created != NULL) {
        memcpy(created + 1, &damping, 4);
    }
    return 1;
}
