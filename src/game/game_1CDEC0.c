#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1CDEC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

void *memcpy(void *, const void *, u32);
s32 material_get_kind(s32);

typedef struct {
    f32 field_0;
    f32 groundY;
    f32 field_8;
    u8 field_C;
    u8 pad_D[3];
    f32 field_10;
} Game1CDEC0Packet;

void ground_bits_ring_create(Actor *arg0, s16 initialTimer, u8 arg2, s32 group) {
    TimedEffect *temp_v0_2;
    Game1CDEC0Packet packet;
    s32 temp_v0;

    if (arg0 != 0) {
        packet.field_0 = arg0->x_position;
        packet.field_8 = arg0->z_position;
        if (gCutsceneState[0] != 1) {
            packet.groundY = arg0->groundY;
            packet.field_10 = 0.0f;
            temp_v0 = material_get_kind(arg0->groundMaterial);
            switch (temp_v0) {
                default:
                    packet.field_C = 0;
                    break;
                case 10:
                    packet.field_C = 0;
                    break;
                case 15:
                case 17:
                    packet.field_C = 1;
                    break;
            }
            temp_v0_2 = timer_callback_object_create_without_draw_callback(initialTimer, -1, 1, 1, 0, 0x14, arg2, group);
            if (temp_v0_2 != 0) {
                memcpy(temp_v0_2 + 1, &packet, 0x14);
            }
        }
    }
}
typedef struct Game1CDEC0Emitter {
    u8 pad0[0xC];
    u8 field_C;
    u8 padD[0x1B];
    Game1CDEC0Packet packet;
} Game1CDEC0Emitter;

void arc_run_point_callback(f32, f32, s32, f32, s16, s16, s16, u8, s32, f32,
                   s32, u8);
f32 random_fraction(void);

void ground_bits_ring_update(Game1CDEC0Emitter *arg0) {
    Game1CDEC0Packet *packet;

    arg0->packet.field_10 += 0.17500001f * gFrameTimeStep;
    if (arg0->packet.field_10 > 1.0f) {
        packet = &arg0->packet;
        do {
            arc_run_point_callback(packet->field_0, packet->groundY,
                          *(s32 *)&packet->field_8,
                          (random_fraction() * 25.0f) + 15.0f, 0, 0xFF, 5, 4,
                          *(u8 *)&packet->field_C, 0.0f, 0, arg0->field_C);
            packet->field_10 -= 1.0f;
        } while (packet->field_10 > 1.0f);
    }
}
s32 arc_point_throw_ground_bit(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                  s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                  s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    MovingEffectParams particle;
    s16 angle;
    f32 sinAngle;
    f32 cosAngle;
    f32 sinHeading;
    f32 cosHeading;
    f32 horizontalSpeed;
    f32 speed;

    angle = (random_u32() % 15U) - 0x3F;
    sinAngle = effect_cos_byte((u8)angle);
    cosAngle = effect_cos_byte((u8)(angle - 0x40));
    sinHeading = effect_cos_byte(arg8);
    cosHeading = effect_cos_byte((u8)(arg8 - 0x40));
    speed = (random_fraction() * 503.0f) + 801.0f;
    horizontalSpeed = speed * sinAngle;
    particle.vx = (s32)(horizontalSpeed * cosHeading);
    particle.vy = (s32)(-speed * cosAngle);
    particle.vz = (s32)(horizontalSpeed * sinHeading);
    particle.gravity = (random_u32() % 41U) - 0x82;
    particle.fade = (random_u32() % 3U) + 6;
    particle.scaleX = particle.scaleY = (random_u32() % 451U) + 0xFA;
    particle.x = (s32)arg2;
    particle.y = (s32)arg3;
    particle.z = (s32)arg4;
    particle.fz = particle.fx = particle.fy = (s32)(arg2 * 256.0f);
    particle.green = particle.red = particle.blue = D_8008F8D0[arg11];
    particle.env0 = 0;
    particle.env1 = 0;
    particle.env2 = 0;
    particle.alpha = 0xFF;
    particle.callback = -1;
    particle.flags = 0;
    particle.frame = 0;
    particle.step = 0;
    switch (arg11) {
        case 0:
            particle.source = &gShotImpactSharedTexture;
            break;
        case 1:
            particle.source = &gShotImpactKind17Texture;
            break;
    }
    particle.lifetime = 0xC8;
    moving_effect_create(&particle, 0, 0, -1, arg14, 1);
    return 1;
}

/*
 * This unit's complete .data section, 0x8008F8D0-0x8008F8D2 plus end-of-object padding to 0x8008F8E0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_8008F8D0[] = { 0x80, 0x80 };
