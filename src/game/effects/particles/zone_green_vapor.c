#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/zone_green_vapor.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

/* Timer 0x59 passes these four words to green_vapor_emitter_update.
 * The raw copy spans four consecutive words at sp+0x38..sp+0x47. */
typedef struct GreenVaporEmitterInit {
    Zone *object;
    f32 area;
    s32 leaf;
    f32 accumulator;
} GreenVaporEmitterInit;

void *memcpy(void *, const void *, u32);
void collision_select_layer(s32);
s32 spatial_tree_find_leaf(s32, s32);
f32 zone_get_area(Zone *);

s32 zone_create_green_vapor_emitter(Zone *zone) {
    GreenVaporEmitterInit payload;
    s32 leaf;
    TimedEffect *effect;

    payload.object = zone;
    payload.area = zone_get_area(zone);
    payload.accumulator = 0.0f;
    collision_select_layer(0);
    leaf = spatial_tree_find_leaf(zone->x, zone->z);
    payload.leaf = leaf;
    if (leaf == 0) {
        return 1;
    }
    effect = timer_callback_object_create(0x12C, -1, 0x59, -1, 0, 0, 0x10, 0xFF, 0);
    if (effect != 0) {
        memcpy(effect + 1, &payload, sizeof(payload));
    }
    return 1;
}
