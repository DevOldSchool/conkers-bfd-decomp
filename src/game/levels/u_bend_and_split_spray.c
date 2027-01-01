#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/levels/u_bend_and_split_spray.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

void actor_burst_into_parts();
void actor_hide_body(u8 *);
void sound_play_at_actor_channel2(s32, void *, s32, s32, s32);
void player_die(void *, s32);
void player_split_in_two(u8 *);

void level_w1_u_bend_update(s32 arg0) {
    s32 i;
    s32 objectIndex;

    gLevelTile0ScrollS += gFrameTicks * 0x28;
    gLevelTile0ScrollT += gFrameTicks * -0x42;
    gLevelTile1ScrollS += gFrameTicks * -8;
    gLevelTile1ScrollT += gFrameTicks * 0x5C;
    i = 0;
    if (gActors[0].extension->deathStage == 0) {
        do {
            objectIndex = (PlacedObject *)placed_object_find_by_id(0xFA - i) - gPlacedObjects;
            if (gPlacedObjectContactMasks[objectIndex] & 1) {
                player_split_in_two((u8 *)gActors);
                sound_play_at_actor_channel2(0x627, gActors, 0x7FFF, 0xC8, 0x2BC);
            }
            i++;
        } while (i != 3);
        objectIndex = (PlacedObject *)placed_object_find_by_id(0xFB) - gPlacedObjects;
        if (gPlacedObjectContactMasks[objectIndex] & 1) {
            sound_play_at_actor_channel2(0x627, gActors, 0x7FFF, 0xC8, 0x2BC);
            actor_burst_into_parts(gActors, 1, 1, 1, 1, 0, 0xFF, 1);
            actor_hide_body((u8 *)gActors);
            player_die(gActors, 6);
        }
    }
}
typedef struct SplitBodySprayParams {
    u8 actorKey;
    u8 unk_1[3];
    void *actor;
    s8 joint;
    u8 unk_9[3];
    f32 startX;
    f32 startY;
    f32 startZ;
    f32 endX;
    f32 endY;
    f32 endZ;
    s8 cycleFlags;
    u8 unk_25;
    s16 onTime;
    s16 offTime;
    s16 timer;
    s16 sound;
    s8 cycleCallback;
    s8 shapeCallback;
    s8 scaleCallback;
    u8 unk_31[3];
    f32 rate;
    s8 callbackSet;
    s8 updateCallback;
    u8 unk_3A[2];
} SplitBodySprayParams;

void *blood_spray_create(void *, s32);

// Takes two arguments: the reference never reads $a2/$a3 (0x150D10E4-0x150D11B0), and its
// callee blood_spray_create (blood.c) is defined with two; callers at 0x15195500/0x1519550C set only $a0/$a1.
void blood_spray_create_for_split_half(u8 *actor, u8 upperHalf) {
    SplitBodySprayParams packet;

    packet.actorKey = actor[0x3B];
    packet.actor = actor;
    packet.joint = 0;
    packet.startX = 0.0f;
    packet.startY = 0.0f;
    packet.startZ = 0.0f;
    packet.endX = 0.0f;
    if (upperHalf != 0) {
        packet.endY = -30.0f;
    } else {
        packet.endY = 30.0f;
    }
    packet.endZ = 0.0f;
    packet.cycleFlags = 2;
    packet.onTime = 0x32;
    packet.offTime = 0x16;
    packet.timer = 0x7D0;
    packet.sound = 0;
    packet.cycleCallback = 6;
    packet.shapeCallback = 7;
    packet.scaleCallback = -1;
    packet.callbackSet = 0;
    packet.updateCallback = -1;
    packet.rate = 0.35085f;
    blood_spray_create(&packet.actorKey, 0);
}
f32 random_fraction();                                /* extern */

s32 blood_spray_update_random_low_power(BloodSprayEffect *spray) {
    spray->power = (f32) (((random_fraction() * 150.0f) + 350.0f) * 0.001f);
    return 1;
}

void *liquid_mist_create(u8, void *, void *, f32, f32, f32, f32, s16, u8, s16, s16, u8, u8, s32);

typedef struct BloodMistSource {
    u8 type;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x67];
    f32 power;
} BloodMistSource;

void blood_spray_emit_mist(Vec3f *startPoint, Vec3f *endPoint,
                           Vec3f *startVelocity, Vec3f *endVelocity,
                           f32 sampleAge, BloodMistSource *spray) {
    Vec3f start;
    f32 endX;
    f32 endY;
    f32 endZ;
    f32 delta[3];

    start.x = startPoint->x + startVelocity->x * sampleAge;
    start.y = startPoint->y + startVelocity->y * sampleAge;
    start.z = startPoint->z + startVelocity->z * sampleAge;
    endX = endPoint->x + endVelocity->x * sampleAge;
    endY = endPoint->y + endVelocity->y * sampleAge;
    endZ = endPoint->z + endVelocity->z * sampleAge;
    delta[0] = (endX - start.x) * spray->power;
    delta[1] = (endY - start.y) * spray->power;
    delta[2] = (endZ - start.z) * spray->power;
    liquid_mist_create(0, &start, delta,
                  random_fraction() * 61.0f + 60.0f, 1.035714f, 0.970408f,
                  random_fraction() * 0.157f + -0.080000006f,
                  (random_u32() & 0xF) + 0x23, (random_u32() % 156U) + 0x64,
                  0x1E, 8, 0, spray->eventKey, spray->group);
}
