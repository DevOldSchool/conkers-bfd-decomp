#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_E7970.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_narrow_effect_record_cores.md
 */

void *memcpy(void *, const void *, u32);

typedef struct GameE7970Packet {
    void *field_0;
    u8 field_4;
    u8 pad5[3];
    f32 field_8;
} GameE7970Packet;

void actor_debris_burst_create(Actor *arg0, u8 arg1, s32 group) {
    GameE7970Packet packet;
    TimedEffect *temp_v0;

    packet.field_0 = arg0;
    packet.field_4 = arg0->unique_id;
    packet.field_8 = 0.0f;
    temp_v0 = timer_callback_object_create((s16) ((random_u32() % 9U) + 0xF), -1, 0x52, -1, 1, 0x3F, 0xC, (s32) arg1, group);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &packet, 0xC);
    }
}
f32 random_fraction(void);
void math_spherical_to_vector(s16, s16, f32, void *);
void *func_1518A3C0(void *, f32 *, f32, f32 *, f32 *, f32, f32, u8, s16, u8, s32, u8, s32);

void actor_debris_burst_update(TimedEffect *arg0) {
    GameE7970Packet *packet;
    u32 randomYaw;
    s32 heading;
    f32 position[3];
    f32 radius;
    f32 unusedOutput;
    f32 growth[3];
    f32 size;
    f32 spawnPosition[3];
    f32 angles[3];
    f32 velocity[3];
    Actor *owner;
    f32 randomSize;
    f32 speed;

    packet = (GameE7970Packet *)(arg0 + 1);
    owner = packet->field_0;
    if (owner->interaction_state == 0 || owner->unique_id != packet->field_4) {
        arg0->timer = -1;
        return;
    }
    if (owner->jointMatrices != NULL) {
        packet->field_8 += (0.3143f + random_fraction() * 0.58100003f) * gFrameTimeStep;
        if (packet->field_8 > 1.0f) {
            size = (owner->xz_scale + owner->y_scale) * 0.5f;
            heading = (owner->moveAngle >> 8) - 0x40;
            actor_get_collision_cylinder(owner, position, &radius, &unusedOutput);
            growth[1] = 0.0f;
            do {
                randomYaw = random_u32();
                math_spherical_to_vector((s16)((randomYaw % 127U) + heading - 0x3F),
                              (s16)(random_u32() % 31U - 0x32), radius, spawnPosition);
                spawnPosition[1] *= owner->collisionHeightOverRadius;
                spawnPosition[0] += position[0];
                spawnPosition[1] += position[1];
                spawnPosition[2] += position[2];
                angles[0] = random_fraction() * 360.0f;
                angles[1] = random_fraction() * 360.0f;
                angles[2] = random_fraction() * 360.0f;
                speed = random_fraction() * 0.094000004f + 0.051000003f;
                velocity[0] = (spawnPosition[0] - position[0]) * speed;
                velocity[1] = (spawnPosition[1] - position[1]) * speed;
                velocity[2] = (spawnPosition[2] - position[2]) * speed;
                growth[0] = random_fraction() * 18.645f + -9.3225f;
                growth[2] = random_fraction() * 18.645f + -9.3225f;
                randomSize = random_fraction();
                func_1518A3C0(spawnPosition, angles,
                              (randomSize * 0.080000006f + 0.1f) * size,
                              velocity, growth, random_fraction() * 0.324f + -0.563f,
                              0.944854f, 7, random_u32() % 41U + 0x3C,
                              0, 0, arg0->unk_0C, arg0->link.group);
                packet->field_8 -= 1.0f;
            } while (packet->field_8 > 1.0f);
        }
    }
}

void actor_debris_burst_event(s32 arg0, s32 arg1, u8 arg2) {
    effect_forward_owner_event(arg1, arg2, arg0 + 0x28, arg0 + 0x2C, arg0);
}
