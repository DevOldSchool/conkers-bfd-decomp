#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1E2180.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_secondary_stream_families.md
 */

typedef struct Game1E2180EffectPacket {
    s32 field0;
    s32 field4;
    u8 field8;
    u8 pad9[3];
    void *fieldC;
    s8 field10;
    u8 pad11[3];
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    s16 field28;
    s8 field2A;
    s8 field2B;
    s8 field2C;
    s8 field2D;
    u8 pad2E[2];
} Game1E2180EffectPacket;

typedef struct Game1E2180Actor {
    u8 pad0[0x3B];
    u8 uniqueId;
} Game1E2180Actor;

s32 actor_get_fragment_effect_profile_index(void *);
void *memcpy(void *, const void *, u32);

void *func_151B4CD0(Game1E2180Actor *arg0, u8 arg1, s32 group) {
    BloodDripEffect *result;
    Game1E2180EffectPacket packet;
    s8 flag[1];
    s32 classification;

    if (arg0 == 0) {
        return 0;
    }
    classification = actor_get_fragment_effect_profile_index(arg0);
    if (classification == 0x63) {
        return 0;
    }
    if (D_800A3FD8[classification].variant == 2) {
        return 0;
    }
    effect_send_actor_event_to_type(0x28, (Actor *)arg0, 0x16);
    packet.field0 = 0;
    packet.field4 = 0;
    packet.field8 = arg0->uniqueId;
    packet.field14 = 0.0f;
    packet.field18 = -27.0f;
    packet.field1C = 16.0f;
    packet.field20 = 15.0f;
    packet.field24 = 0.448f;
    packet.field10 = 2;
    packet.field2A = 6;
    packet.fieldC = arg0;
    packet.field28 = (random_u32() % 21U) + 0x28;
    packet.field2B = 8;
    packet.field2C = -1;
    packet.field2D = 7;
    if (D_800A3FD8[classification].variant == 1) {
        flag[0] = 1;
    } else {
        flag[0] = 0;
    }
    result = blood_drip_create(&packet, 1, arg1, group);
    if (result != 0) {
        memcpy(result + 1, flag, 1);
    }
    return result;
}
void func_151B4EA4(f32 *, f32, f32, f32, s32, s32);

void func_151B4E4C(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, BloodDripEffect *arg6) {
    f32 sp24[3];

    sp24[0] = arg0;
    sp24[1] = arg1;
    sp24[2] = arg2;
    func_151B4EA4(sp24, arg3, arg4, arg5, *(u8 *)(arg6 + 1), arg6->unk_0C);
}
f32 random_fraction(void);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8,
                   f32, f32, u8, s32, u8, u8, s32, s32);
void func_151B4EA4(f32 *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4,
                   s32 arg5) {
    f32 factor = 0.20500001f;
    f32 vector[3];

    vector[0] = -arg1 * factor;
    vector[1] = -arg2 * factor;
    vector[2] = -arg3 * factor;
    liquid_drop_create(arg0, vector, (u8)arg4,
                   (random_fraction() * 0.497f) + -1.0f,
                   (random_u32() % 31U) + 0x14,
                   (random_u32() % 101U) + 0x9B,
                   (random_fraction() * 152.0f) + 109.0f,
                   random_u32() & 1, 1.7f, 1.7f,
                   0, 0, 1, 0, (u8)arg5, 1);
}
