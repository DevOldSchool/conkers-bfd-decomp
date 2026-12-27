#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1DC720.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_buffer_stream_families.md
 */

typedef struct Game1DC720EffectPacket {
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
} Game1DC720EffectPacket;

typedef struct Game1DC720Actor {
    u8 pad0[0x3B];
    u8 uniqueId;
} Game1DC720Actor;


void *func_151AF270(Game1DC720Actor *arg0, u8 arg1, s32 group) {
    void *result;
    Game1DC720EffectPacket packet;

    if (arg0 == 0) {
        return 0;
    }
    effect_send_actor_event_to_type(0x28, (Actor *)arg0, 0x16);
    packet.field0 = 0;
    packet.field4 = 0;
    packet.field8 = arg0->uniqueId;
    packet.field10 = 1;
    packet.field14 = 0.0f;
    packet.field18 = 0.0f;
    packet.field2A = 6;
    packet.field1C = 0.0f;
    packet.field20 = 9.8f;
    packet.field24 = 0.143f;
    packet.field28 = 0x140;
    packet.field2B = 0xA;
    packet.field2C = -1;
    packet.field2D = 9;
    packet.fieldC = arg0;
    result = blood_drip_create(&packet, 0, arg1, group);
    return result;
}
typedef struct {
    u8 pad_0[0xC];
    u8 field_C;
} Game1DC720State;

void func_151AF388(f32 *, f32, f32, f32, s32);

void func_151AF338(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5,
                   Game1DC720State *arg6) {
    f32 sp24[3];

    sp24[0] = arg0;
    sp24[1] = arg1;
    sp24[2] = arg2;
    func_151AF388(sp24, arg3, arg4, arg5, arg6->field_C);
}
f32 random_fraction(void);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8,
                   f32, f32, u8, s32, u8, u8, s32, s32);

void func_151AF388(f32 *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    f32 factor = 0.13000001f;
    f32 vector[3];
    u8 flag;

    vector[0] = -arg1 * factor;
    vector[1] = -arg2 * factor;
    vector[2] = -arg3 * factor;
    if (random_u32() & 1) {
        flag = 1;
    } else {
        flag = 0;
    }
    liquid_drop_create(arg0, vector, 0,
                   (random_fraction() * 0.126f) + -0.702f,
                   (random_u32() & 0xF) + 0xA,
                   (random_u32() % 45U) + 0x89,
                   (random_fraction() * 202.0f) + 142.0f,
                   flag, 1.7f, 1.7f, 0, 0, 1, 0,
                   (u8)arg4, 1);
}
