#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_FE340.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

void actor_burst_into_parts();
void actor_hide_body(u8 *);
void sound_play_at_actor_channel2(s32, void *, s32, s32, s32);
void player_die(void *, s32);
void func_151951E0(u8 *);

void level_w1_u_bend_update(s32 arg0) {
    s32 i;
    s32 index;

    D_80088890 += gFrameTicks * 0x28;
    D_80088894 += gFrameTicks * -0x42;
    D_80088898 += gFrameTicks * -8;
    D_8008889C += gFrameTicks * 0x5C;
    i = 0;
    if (gActors[0].extension->deathStage == 0) {
        do {
            index = (PlacedObject *)placed_object_find_by_id(0xFA - i) - gPlacedObjects;
            if (gPlacedObjectContactMasks[index] & 1) {
                func_151951E0((u8 *)gActors);
                sound_play_at_actor_channel2(0x627, gActors, 0x7FFF, 0xC8, 0x2BC);
            }
            i++;
        } while (i != 3);
        index = (PlacedObject *)placed_object_find_by_id(0xFB) - gPlacedObjects;
        if (gPlacedObjectContactMasks[index] & 1) {
            sound_play_at_actor_channel2(0x627, gActors, 0x7FFF, 0xC8, 0x2BC);
            actor_burst_into_parts(gActors, 1, 1, 1, 1, 0, 0xFF, 1);
            actor_hide_body((u8 *)gActors);
            player_die(gActors, 6);
        }
    }
}
typedef struct GameFE340Packet {
    u8 id;
    u8 pad1[3];
    void *object;
    s8 value8;
    u8 pad9[3];
    f32 valueC;
    f32 value10;
    f32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    s8 value24;
    u8 pad25;
    s16 value26;
    s16 value28;
    s16 value2A;
    s16 value2C;
    s8 value2E;
    s8 value2F;
    s8 value30;
    u8 pad31[3];
    f32 value34;
    s8 value38;
    s8 value39;
    u8 pad3A[2];
} GameFE340Packet;

void *blood_spray_create(void *, s32);

// Takes two arguments: the reference never reads $a2/$a3 (0x150D10E4-0x150D11B0), and its
// callee blood_spray_create (blood.c) is defined with two; callers at 0x15195500/0x1519550C set only $a0/$a1.
void func_150D10E4(u8 *arg0, u8 arg1) {
    GameFE340Packet packet;

    packet.id = arg0[0x3B];
    packet.object = arg0;
    packet.value8 = 0;
    packet.valueC = 0.0f;
    packet.value10 = 0.0f;
    packet.value14 = 0.0f;
    packet.value18 = 0.0f;
    if (arg1 != 0) {
        packet.value1C = -30.0f;
    } else {
        packet.value1C = 30.0f;
    }
    packet.value20 = 0.0f;
    packet.value24 = 2;
    packet.value26 = 0x32;
    packet.value28 = 0x16;
    packet.value2A = 0x7D0;
    packet.value2C = 0;
    packet.value2E = 6;
    packet.value2F = 7;
    packet.value30 = -1;
    packet.value38 = 0;
    packet.value39 = -1;
    packet.value34 = 0.35085f;
    blood_spray_create(&packet.id, 0);
}
f32 random_fraction();                                /* extern */

s32 blood_spray_update_random_low_power(BloodSprayEffect *arg0) {
    arg0->unk_74 = (f32) (((random_fraction() * 150.0f) + 350.0f) * 0.001f);
    return 1;
}

void *liquid_mist_create(u8, void *, void *, f32, f32, f32, f32, s16, u8, s16, s16, u8, u8, s32);

typedef struct Fx150D1204 { u8 unk0; u8 group; u8 pad2[0xA]; u8 unkC; u8 padD[0x67]; f32 unk74; } Fx150D1204;

void blood_spray_emit_mist(Vec3f *arg0, Vec3f *arg1,
                    Vec3f *arg2, Vec3f *arg3,
                    f32 arg4, Fx150D1204 *arg5) {
    Vec3f start;
    f32 endX;
    f32 endY;
    f32 endZ;
    f32 delta[3];

    start.x = arg0->x + arg2->x * arg4;
    start.y = arg0->y + arg2->y * arg4;
    start.z = arg0->z + arg2->z * arg4;
    endX = arg1->x + arg3->x * arg4;
    endY = arg1->y + arg3->y * arg4;
    endZ = arg1->z + arg3->z * arg4;
    delta[0] = (endX - start.x) * arg5->unk74;
    delta[1] = (endY - start.y) * arg5->unk74;
    delta[2] = (endZ - start.z) * arg5->unk74;
    liquid_mist_create(0, &start, delta,
                  random_fraction() * 61.0f + 60.0f, 1.035714f, 0.970408f,
                  random_fraction() * 0.157f + -0.080000006f,
                  (random_u32() & 0xF) + 0x23, (random_u32() % 156U) + 0x64,
                  0x1E, 8, 0, arg5->unkC, arg5->group);
}
