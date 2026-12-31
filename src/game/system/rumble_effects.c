#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/system/rumble_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_view_controller_groups.md
 */

/* Type 0x3F, 0x18 bytes. */
typedef struct RumbleEffect {
    EffectLink link;
    u8 unk_0C[2];
    u8 flags;               // bit 0: count the timer down
    u8 unk_0F;
    s16 timer;
    u8 strength;            // what rumble_start_level gets for each view of viewMask
    u8 viewMask;            // one bit per view
    s8 updateCallback;      // row of gRumbleEffectUpdateCallbacks, -1 for none
    u8 unk_15;
    u8 previousStrength;    // strength as of the last call
    u8 unk_17;
} RumbleEffect;

/* One effect kind: rumble_effect_send_event passes the list and its length, 1, to effect_send_event.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 gRumbleEffectTypes[1] = { 63 };

s32 rumble_views_connected(u8 viewMask) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (viewMask & (1 << i)) {
            u8 pad = gPlayerPads[i];
            if (pad >= 4) {
                return 0;
            }
            if (gRumbleConnected[pad] != 0) {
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

void *rumble_effect_create(RumbleEffectParams *params, s32 payloadSize, u8 eventKey, s32 group) {
    u8 i;
    u8 *result;

    if (gMenuScreen != 0) {
        return 0;
    }
    if (rumble_views_connected(params->viewMask) == 0) {
        return 0;
    }
    if (gPaused != 0 || gPauseRequested != 0 || gPauseEndFrames != 0 || gPauseStarted != 0) {
        return 0;
    }
    {
        u8 slot;

        for (slot = 0; slot <= gViewLastIndex; slot++) {
            if (params->viewMask & (1 << slot)) {
                if (wipe_is_open(slot) == 0 || fade_get_opacity(slot) != 0) {
                    return 0;
                }
            }
        }
    }
    result = effect_create(0x3F, group, payloadSize + 0x18, 1, eventKey, 1);
    if (result == 0) {
        return 0;
    }
    memcpy(result + 0xE, params, 8);
    for (i = 0; i < 4; i++) {
        if (result[0x13] & (1 << i)) {
            rumble_start_level(i, params->strength);
        }
    }
    result[0x16] = params->strength;
    return result;
}
void rumble_stop(u8);

void rumble_effect_update(RumbleEffect *effect) {
    s32 sp24;
    u8 expired;
    u8 i;
    s8 updateCallback;

    expired = 0;
    if (effect->flags & 1) {
        effect->timer = effect->timer - gFrameTicks;
        if (effect->timer < 0) {
            expired = 1;
        }
    }
    updateCallback = effect->updateCallback;
    if (updateCallback != -1) {
        gRumbleEffectUpdateCallbacks[updateCallback](effect);
    }
    if (effect->previousStrength != effect->strength) {
        for (i = 0; i < 4; i++) {
            if (effect->viewMask & (1 << i)) {
                rumble_stop(i);
                rumble_start_level(i, effect->strength);
            }
        }
        effect->previousStrength = effect->strength;
    }
    if (expired != 0) {
        effect_destroy(effect);
    }
}
/* Call context: rumble_stop: unique active project prototype */
void rumble_stop(u8);
void rumble_effect_stop(struct RumbleEffect *);

void rumble_effect_stop(RumbleEffect *effect) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (effect->viewMask & (1 << i)) {
            rumble_stop(i);
        }
    }
}
void rumble_effect_stop(RumbleEffect *arg0);

void rumble_effect_free_later(void *effect) {
    rumble_effect_stop(effect);
    effect_free_later(effect);
}
void rumble_effect_free(void *effect) {
    rumble_effect_stop(effect);
    effect_free(effect);
}
void rumble_effect_update_distance(RumbleEffect *, RumbleDistance *);
void rumble_effect_update_from_position(RumbleEffect *effect) {
    rumble_effect_update_distance(effect, (RumbleDistance *)(effect + 1));
}
Vec3f *camera_get_position(s32);

void rumble_effect_update_distance(RumbleEffect *effect, RumbleDistance *data) {
    f32 delta;
    Vec3f difference;
    f32 distance;
    f32 alpha;
    Vec3f *origin;

    origin = camera_get_position(data->view);
    difference.x = data->position.x - origin->x;
    difference.y = data->position.y - origin->y;
    difference.z = data->position.z - origin->z;
    distance = vector_length(&difference.x);
    if (distance < data->fullDistance) {
        alpha = 1.0f;
    } else if ((data->fullDistance + data->falloffDistance) < distance) {
        alpha = 0.0f;
    } else {
        alpha = 1.0f - ((distance - data->fullDistance) * data->falloffPerUnit);
    }
    effect->strength = (u32)(alpha * 8.0f);
}
void rumble_effect_event(void *effect, s32 payload, u8 eventId) {
    if (eventId == 0x58) {
        effect_destroy(effect);
        return;
    }
    if (eventId == 0x47) {
        effect_destroy(effect);
    }
}
void effect_send_event(void *arg0, s32 arg1, s32 arg2, u8 arg3);

void rumble_effect_send_event(s32 event, u8 eventId) {
    effect_send_event(gRumbleEffectTypes, 1, event, eventId);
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
void (*gRumbleEffectUpdateCallbacks[])(void *) = { (void (*)(void *))rumble_effect_update_from_position };
