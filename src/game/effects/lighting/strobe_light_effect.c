#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/lighting/strobe_light_effect.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_periodic_actor_resource_groups.md
 */

typedef struct GameFF5C0Packet {
    s8 field0;
    u8 pad1[3];
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 field10;
    u8 field14;
    u8 field15;
    u8 pad16[2];
} GameFF5C0Packet;

void *memcpy(void *, const void *, u32);

void strobe_light_create(s16 initialTimer, f32 arg1, f32 arg2, u8 arg3, u8 arg4,
                   u8 arg5, s32 group) {
    GameFF5C0Packet packet;
    TimedEffect *temp_v0;

    gStrobeLightCount++;
    packet.field8 = arg1;
    packet.fieldC = arg2;
    packet.field10 = arg1 + arg2;
    packet.field0 = 0;
    packet.field4 = 0.0f;
    packet.field14 = arg3;
    packet.field15 = arg4;
    temp_v0 = timer_callback_object_create(initialTimer, -1, 0x2F, 2, 1, 0x26, 0x18, arg5, group);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &packet, sizeof(packet));
    }
}
void light_set_ambient(s32, s32, s32, u8);

void strobe_light_update(TimedEffect *arg0) {
    GameFF5C0Packet *packet;

    packet = (GameFF5C0Packet *)(arg0 + 1);
    packet->field4 += gFrameTimeStep;
    while (packet->field4 > packet->field10) {
        packet->field4 -= packet->field10;
    }
    if (packet->field4 <= packet->field8) {
        packet->field0 = 1;
        light_set_ambient(0xFF, 0xFF, 0xFF, 0xFF);
    } else {
        packet->field0 = 0;
    }
}
void strobe_light_uncount(u8 *arg0);

void strobe_light_free_later(void *effect) {
    strobe_light_uncount(effect);
    timed_effect_free_later(effect);
}
void strobe_light_free(void *effect) {
    strobe_light_uncount(effect);
    timed_effect_free(effect);
}
void strobe_light_uncount(u8 *arg0) {
    gStrobeLightCount--;
}
typedef struct GameFF5C0Params {
    u8 pad0[0x28];
    u8 field_28;
    u8 pad29[0x13];
    u8 field_3C;
    u8 field_3D;
} GameFF5C0Params;

s32 fade_draw_rect(s32, s32, s32, s32, s32, s32);

s32 strobe_light_draw(s32 arg0, GameFF5C0Params *arg1, s16 arg2) {
    if (arg1->field_28 == 1) {
        arg0 = fade_draw_rect(arg0, arg1->field_3C, 0xFF, 0xFF, 0xFF, arg2);
    } else {
        arg0 = fade_draw_rect(arg0, arg1->field_3D, 0, 0, 0, arg2);
    }
    return arg0;
}
typedef struct GameFF5C0SpawnParams {
    s32 base_delay;
    s32 random_delay;
    s32 next_delay;
    s16 base_id;
    s16 random_id;
    f32 value0;
    f32 value1;
    u8 field18;
    u8 field19;
} GameFF5C0SpawnParams;

typedef struct GameFF5C0Controller {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x1B];
    GameFF5C0SpawnParams params;
} GameFF5C0Controller;

void strobe_light_emitter_update(GameFF5C0Controller *arg0) {
    s16 temp_a0;
    GameFF5C0SpawnParams *temp_v1;

    arg0->params.next_delay -= gFrameTicks;
    if (arg0->params.next_delay < 0) {
        temp_v1 = &arg0->params;
        temp_a0 = (random_u32() % (u32)(temp_v1->random_id + 1))
                + temp_v1->base_id;
        strobe_light_create(temp_a0, temp_v1->value0, temp_v1->value1,
                       temp_v1->field18, temp_v1->field19, arg0->fieldC,
                       arg0->group);
        temp_v1->next_delay =
            (random_u32() % (u32)(temp_v1->random_delay + 1))
            + temp_v1->base_delay;
    }
}
