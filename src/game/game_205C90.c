#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_205C90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_view_controller_groups.md
 */

/* Type 0x3F, 0x18 bytes. */
typedef struct Game205C90Effect {
    EffectLink link;
    u8 unk_0C[2];
    u8 flags;               // bit 0: count the timer down
    u8 unk_0F;
    s16 timer;
    u8 unk_12;              // what rumble_start_level gets for each view of viewMask
    u8 viewMask;            // one bit per view
    s8 updateCallback;      // row of gRumbleEffectUpdateCallbacks, -1 for none
    u8 unk_15;
    u8 unk_16;              // unk_12 as of the last call
    u8 unk_17;
} Game205C90Effect;

/* One effect kind: rumble_effect_send_event passes the list and its length, 1, to effect_send_event.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_800AB300[1] = { 63 };

s32 rumble_views_connected(u8 arg0) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (arg0 & (1 << i)) {
            u8 temp_a0 = gPlayerPads[i];
            if (temp_a0 >= 4) {
                return 0;
            }
            if (gRumbleConnected[temp_a0] != 0) {
                return 1;
            }
        }
    }
    return 0;
}
s32 rumble_views_connected(u8);
s32 wipe_is_open(s32);
s32 fade_get_opacity(s32);
void *memcpy(void *, const void *, u32);
void rumble_start_level(u8, u8);

void *rumble_effect_create(Game205C90EffectParams *arg0, s32 arg1, u8 arg2, s32 group) {
    u8 i;
    u8 *result;

    if (gMenuScreen != 0) {
        return 0;
    }
    if (rumble_views_connected(arg0->viewMask) == 0) {
        return 0;
    }
    if (gPaused != 0 || gPauseRequested != 0 || gPauseEndFrames != 0 || gPauseStarted != 0) {
        return 0;
    }
    {
        u8 slot;

        for (slot = 0; slot <= gViewLastIndex; slot++) {
            if (arg0->viewMask & (1 << slot)) {
                if (wipe_is_open(slot) == 0 || fade_get_opacity(slot) != 0) {
                    return 0;
                }
            }
        }
    }
    result = effect_create(0x3F, group, arg1 + 0x18, 1, arg2, 1);
    if (result == 0) {
        return 0;
    }
    memcpy(result + 0xE, arg0, 8);
    for (i = 0; i < 4; i++) {
        if (result[0x13] & (1 << i)) {
            rumble_start_level(i, arg0->strength);
        }
    }
    result[0x16] = arg0->strength;
    return result;
}
void rumble_stop(u8);

void rumble_effect_update(Game205C90Effect *arg0) {
    s32 sp24;
    u8 sp23;
    u8 i;
    s8 updateCallback;

    sp23 = 0;
    if (arg0->flags & 1) {
        arg0->timer = arg0->timer - gFrameTicks;
        if (arg0->timer < 0) {
            sp23 = 1;
        }
    }
    updateCallback = arg0->updateCallback;
    if (updateCallback != -1) {
        gRumbleEffectUpdateCallbacks[updateCallback](arg0);
    }
    if (arg0->unk_16 != arg0->unk_12) {
        for (i = 0; i < 4; i++) {
            if (arg0->viewMask & (1 << i)) {
                rumble_stop(i);
                rumble_start_level(i, arg0->unk_12);
            }
        }
        arg0->unk_16 = arg0->unk_12;
    }
    if (sp23 != 0) {
        effect_destroy(arg0);
    }
}
/* Call context: rumble_stop: unique active project prototype */
void rumble_stop(u8);
void rumble_effect_stop(struct Game205C90Effect *);

void rumble_effect_stop(Game205C90Effect *arg0) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (arg0->viewMask & (1 << i)) {
            rumble_stop(i);
        }
    }
}
void rumble_effect_stop(Game205C90Effect *arg0);

void rumble_effect_free_later(void *arg0) {
    rumble_effect_stop(arg0);
    effect_free_later(arg0);
}
void rumble_effect_free(void *arg0) {
    rumble_effect_stop(arg0);
    effect_free(arg0);
}
void rumble_effect_update_distance(Game205C90Effect *, Game200930EventPayload *);
void func_151D8BE0(Game205C90Effect *arg0) {
    rumble_effect_update_distance(arg0, (Game200930EventPayload *)(arg0 + 1));
}
Vec3f *camera_get_position(s32);

void rumble_effect_update_distance(Game205C90Effect *arg0, Game200930EventPayload *arg1) {
    f32 delta;
    Vec3f difference;
    f32 distance;
    f32 alpha;
    Vec3f *origin;

    origin = camera_get_position(arg1->index);
    difference.x = arg1->position.x - origin->x;
    difference.y = arg1->position.y - origin->y;
    difference.z = arg1->position.z - origin->z;
    distance = vector_length(&difference.x);
    if (distance < arg1->value1) {
        alpha = 1.0f;
    } else if ((arg1->value1 + arg1->value2) < distance) {
        alpha = 0.0f;
    } else {
        alpha = 1.0f - ((distance - arg1->value1) * arg1->value3);
    }
    arg0->unk_12 = (u32)(alpha * 8.0f);
}
void rumble_effect_event(void *arg0, s32 arg1, u8 arg2) {
    if (arg2 == 0x58) {
        effect_destroy(arg0);
        return;
    }
    if (arg2 == 0x47) {
        effect_destroy(arg0);
    }
}
void effect_send_event(void *arg0, s32 arg1, s32 arg2, u8 arg3);

void rumble_effect_send_event(s32 arg0, u8 arg1) {
    effect_send_event(D_800AB300, 1, arg0, arg1);
}
void rumble_effect_send_event(s32 arg0, u8 arg1);

void rumble_effect_destroy_all(void) {
    gRumbleStopRequested = 1;
    rumble_effect_send_event(0, 0x58);
}

/*
 * This unit's complete .data section, 0x8008FCC0-0x8008FCC4 plus end-of-object
 * padding to 0x8008FCD0: a one-entry callback table.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*gRumbleEffectUpdateCallbacks[])(void *) = { (void (*)(void *))func_151D8BE0 };
