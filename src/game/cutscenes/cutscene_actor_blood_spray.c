#include "types.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_actor_blood_spray.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_glyph_emitter_groups.md
 */

typedef struct {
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
} CutsceneBloodSprayParams;

void *blood_spray_create(void *, s32);

void cutscene_create_actor_blood_spray(Actor *actor, s16 timer, s32 sceneIndex, s32 unused) {
    CutsceneBloodSprayParams packet;

    packet.actorKey = actor->unique_id;
    packet.endY = 4.7000003f;
    packet.endZ = 8.5f;
    packet.rate = 1.0f;
    packet.actor = actor;
    packet.joint = 3;
    packet.startX = 0.0f;
    packet.startY = 0.0f;
    packet.startZ = 0.0f;
    packet.endX = 0.0f;
    packet.cycleFlags = 2;
    packet.onTime = 0x28;
    packet.offTime = 0x10;
    packet.timer = timer;
    packet.cycleCallback = 5;
    packet.shapeCallback = 8;
    packet.scaleCallback = -1;
    packet.callbackSet = 0;
    packet.updateCallback = -1;
    packet.sound = 0;
    blood_spray_create(&packet.actorKey, 0);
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
