#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_init_war.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void event_sound_reset_actor_cooldowns(void);

void level_wmp_main_war_init(void) {
    event_sound_reset_actor_cooldowns();
}

typedef struct DamageStageSpawn {
    void *zone;
    u8 selector;
    s8 mirrorAngles;
    s16 stageTimer;
    s8 stage;
    u8 unk_9[3];
    s32 objects[8];
    f32 pendingMist;
    f32 pendingSmokeBursts;
    f32 pendingDebrisBursts;
    f32 pendingSparks;
    s16 soundTimer;
    u8 unk_3E[2];
    f32 originX;
    f32 originZ;
    f32 radius;
} DamageStageSpawn;

typedef struct DamageStageZonePattern {
    u8 unk_0[0x15];
    s8 kind;
    u8 unk_16;
    s8 subType;
    s32 index;
    u8 unk_1C[0x24];
} DamageStageZonePattern;

void bzero(void *arg0, s32 arg1);
void *memcpy(void *, const void *, u32);
Zone *zone_find_last_matching(s32 start, s32 end, u16 matchMask, Zone *pattern);

s32 zone_create_damage_stages(void *owner) {
    DamageStageSpawn state;
    DamageStageZonePattern pattern;
    u8 *timer;
    u8 i;
    s8 mirrorAngles;

    bzero(&state, sizeof(state));
    state.stage = 0;
    state.stageTimer = (random_u32() % 121U) + 0x12C;
    state.zone = owner;
    state.selector = ((s32 *)owner)[7];
    if (state.selector >= 4) {
        mirrorAngles = 1;
    } else {
        mirrorAngles = 0;
    }
    state.mirrorAngles = mirrorAngles;

    for (i = 0; i < 8; i++) {
        state.objects[i] = (s32)placed_object_find_by_id(gDamageStageObjectIds[i][state.selector]);
    }

    state.soundTimer = 0;
    state.pendingMist = 0.0f;
    state.pendingSmokeBursts = 0.0f;
    state.pendingDebrisBursts = 0.0f;
    state.pendingSparks = 0.0f;
    {
        Zone *position;

        pattern.kind = 3;
        pattern.subType = 0x15;
        pattern.index = state.selector;
        position = zone_find_last_matching(0, gZoneCount, 0x11A0, (Zone *)&pattern);
        if (position != 0) {
            state.originX = position->x;
            state.originZ = position->z;
            state.radius = position->halfWidth;
        } else {
            state.radius = 10.0f;
        }
    }

    timer = timer_callback_object_create(0x12C, -1, -1, -1, 0, 0x38, 0x4C, 0xFF, 1);
    if (timer != 0) {
        memcpy(timer + 0x28, &state, sizeof(state));
    }

    return 1;
}
