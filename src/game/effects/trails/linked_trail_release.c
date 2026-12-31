#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/linked_trail_release.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

void linked_trail_release_sprite(void *trail) {
    s32 *payload;
    s32 sprite;

    payload = ((TrailEffect *)trail)->data;
    sprite = *payload;
    if (sprite != 0) {
        effect_destroy((void *)sprite);
    }
}
void linked_trail_free_later(void *trail) {
    linked_trail_release_sprite(trail);
    trail_effect_free_later(trail);
}
void linked_trail_free(void *trail) {
    linked_trail_release_sprite(trail);
    trail_effect_free(trail);
}
