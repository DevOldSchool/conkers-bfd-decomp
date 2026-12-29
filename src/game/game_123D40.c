#include "types.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_123D40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_glyph_emitter_groups.md
 */

typedef struct {
    u8 field0;
    u8 pad1[3];
    void *field4;
    s8 field8;
    u8 pad9[3];
    f32 fieldC;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    s8 field24;
    u8 pad25;
    s16 field26;
    s16 field28;
    s16 field2A;
    s16 field2C;
    s8 field2E;
    s8 field2F;
    s8 field30;
    u8 pad31[3];
    f32 field34;
    s8 field38;
    s8 field39;
} Game123D40Packet;

void *blood_spray_create(void *, s32);

void func_150F6890(Actor *arg0, s16 arg1, s32 arg2, s32 arg3) {
    Game123D40Packet packet;

    packet.field0 = arg0->unique_id;
    packet.field1C = 4.7000003f;
    packet.field20 = 8.5f;
    packet.field34 = 1.0f;
    packet.field4 = arg0;
    packet.field8 = 3;
    packet.fieldC = 0.0f;
    packet.field10 = 0.0f;
    packet.field14 = 0.0f;
    packet.field18 = 0.0f;
    packet.field24 = 2;
    packet.field26 = 0x28;
    packet.field28 = 0x10;
    packet.field2A = arg1;
    packet.field2E = 5;
    packet.field2F = 8;
    packet.field30 = -1;
    packet.field38 = 0;
    packet.field39 = -1;
    packet.field2C = 0;
    blood_spray_create(&packet.field0, 0);
}
void blood_spray_get_drop(void *, void *, void *, void *, f32, void *, void *, void *,
                   void *, f32 *, s16 *, s8 *, f32 *);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, s32, f32, u8, f32, f32,
                   u8, s32, u8, u8, u8, s32);
void collision_get_actor_ground(f32 *, s32);
f32 random_fraction(void);

void blood_spray_emit_drop_random_size(void *arg0, void *arg1, void *arg2, void *arg3,
                    f32 arg4, BloodSprayEffect *arg5) {
    struct {
        f32 value;
        u8 pad60[0x14];
        s32 field74;
        s8 field78;
        s8 field79;
        u8 pad7A[2];
        s32 field7C;
        f32 scale;
        u8 pad84;
        s8 field85;
        s16 field86;
        f32 field88;
        f32 vector8C[3];
        u8 field98[0xC];
        f32 vectorA4[3];
    } local;
    u8 selected;
    s32 variant;
    f32 random;

    blood_spray_get_drop(arg0, arg1, arg2, arg3, arg4, arg5,
                   local.vectorA4, local.field98, local.vector8C,
                   &local.field88, &local.field86, &local.field85,
                   &local.scale);
    random = random_fraction();
    local.scale *= 1.0f + (random + random);
    selected = random_fraction() < 0.6f;
    if (selected != 0) {
        collision_get_actor_ground(&local.value, (s32)arg5->actor);
    } else {
        local.field74 = 0;
        local.field78 = 0;
        local.field79 = 0;
        local.field7C = 0;
        local.value = -10000.0f;
    }
    if (selected) {
        variant = random_fraction() < 0.5f;
    } else {
        variant = 0;
    }
    liquid_drop_create(local.vectorA4, local.vector8C, 1, local.field88,
                   local.field86, (u8)local.field85, local.scale, selected,
                   1.8f, 1.8f, 1, (s32)&local.value, 1,
                   variant, arg5->eventKey, arg5->link.group);
}
