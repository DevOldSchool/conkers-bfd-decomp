#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/canyon_rocket_and_objects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

/* The Canyon timer chooses between two texture sources. The light and flare tables give
 * matching selectors for event 0x22. Only the low byte of each selector is passed.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const CanyonBeamTextures gCanyonBeamTextures = { { 190, 191 } };
const s32 gCanyonLightSelectors[8] = { 23, 24, 26, 25, 27, 28, 30, 29 };
const s32 gCanyonFlareSelectors[8] = { 2, 3, 5, 4, 6, 7, 9, 8 };

void level_update_11_noop(s32 arg0) {

}
typedef struct {
    u8 bytes[8];
} CanyonRocketIds;

void zone_set_disabled(u32, s32);
s32 zone_contains_point(Zone *, s32, s32, s32);
extern CanyonRocketIds gCanyonRocketZones;
extern CanyonRocketIds gCanyonRocketObjectIds;

void canyon_handle_rocket_impact(s32 x, s32 y, s32 z) {
    PlacedObject *object;
    s32 i;
    CanyonRocketIds zones;
    CanyonRocketIds objectIds;

    zones = gCanyonRocketZones;
    objectIds = gCanyonRocketObjectIds;
    for (i = 0; i < 8; i++) {
        if (zone_contains_point(&gZones[zones.bytes[i]], x, y, z) != 0) {
            if (objectIds.bytes[i] != 0) {
                object = placed_object_find_by_id(objectIds.bytes[i]);
                object->state = (object->state & ~3) | 3;
            } else {
                zone_set_disabled(zones.bytes[i], 1);
            }
        }
    }
}
typedef struct GameDE458State {
    f32 rotation[3];
    u8 pad0C[4];
    s16 position[3];
    u8 pad16[0x26];
    s32 gravity;
    u8 pad40[0x14];
    u16 flags;
    u8 pad56[4];
    s16 velocity[3];
    f32 spin[3];
    u8 pad6C[2];
    u8 dead;
    u8 pad6F[4];
    u8 state;
    u8 pad74[8];
    s32 kind;
    u8 pad80[10];
    u8 timer;
} GameDE458State;

s32 flat_asset_load(s32, s32 *, s32, s32);
void placed_object_add_texture_binding(s32, s32, s32, s32, s32);

void placed_object_bind_rotating_texture_pairs(void *object) {
    GameDE458State *state = object;
    f32 step;
    f32 angle;
    s32 timer;
    s32 size;
    s32 result;
    s32 i;
    s32 (*cursor)[2];

    if ((state->state & 3) == 3) {
        step = gFrameTicks;
        state->rotation[0] += state->spin[0] * step;
        angle = state->rotation[0];
        if (angle < 0.0f) {
            state->rotation[0] = angle + 360.0f;
        } else if (angle >= 360.0f) {
            state->rotation[0] = angle - 360.0f;
        }
        state->rotation[1] += state->spin[1] * step;
        angle = state->rotation[1];
        if (angle < 0.0f) {
            state->rotation[1] = angle + 360.0f;
        } else if (angle >= 360.0f) {
            state->rotation[1] = angle - 360.0f;
        }
        state->rotation[2] += state->spin[2] * step;
        angle = state->rotation[2];
        if (angle < 0.0f) {
            state->rotation[2] = angle + 360.0f;
        } else if (angle >= 360.0f) {
            state->rotation[2] = angle - 360.0f;
        }
        timer = state->timer;
        state->velocity[1] -= state->gravity * gFrameTicks;
        state->position[0] += state->velocity[0] * gFrameTicks;
        state->position[1] += state->velocity[1] * gFrameTicks;
        state->position[2] += state->velocity[2] * gFrameTicks;
        timer -= gFrameTicks;
        if (timer > 0) {
            state->timer = timer;
        } else {
            state->dead = 1;
        }
    }
    if ((state->flags & 0xFFFF7FFF) == 12) {
        cursor = gPlacedObjectTexturePairs + state->kind;
        for (i = 0; i < 2; i++) {
            result = flat_asset_load((*cursor)[i], &size, 3, 0);
            placed_object_add_texture_binding((s32)state, result, size + result - 0x200, i * 2 + 4, i * 2 + 5);
        }
    }
}

void placed_object_update_canyon_bob(PlacedObject *object) {
    object->y = (s16)(s32)((math_sin_byte(object->unk_7C.w >> 3) * 10.2f) + 1130.0f);
    object->angleX = (math_sin_byte(object->unk_80.w >> 3) * 1.1f);
    object->angleZ = (math_sin_byte(object->unk_84.w >> 3) * 1.1f);
    object->unk_7C.w = (object->unk_7C.w + (gFrameTicks * 0xC));
    object->unk_80.w = (object->unk_80.w + (gFrameTicks * 0x10));
    object->unk_84.w = (object->unk_84.w + (gFrameTicks * 0x18));
}

/*
 * This unit's complete .data section, 0x80088950-0x80088960.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
CanyonRocketIds gCanyonRocketZones = { { 0x18, 0x19, 0x1A, 0x1B, 0x0D, 0x30, 0x31, 0x32 } };
CanyonRocketIds gCanyonRocketObjectIds = { { 0xF6, 0xF3, 0xF0, 0xED } };
