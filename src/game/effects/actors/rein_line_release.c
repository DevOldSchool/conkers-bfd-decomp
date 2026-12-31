#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/actors/rein_line_release.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

typedef struct Game1E0480Inner {
    u8 pad0[0x44];
    s32 field_44;
} Game1E0480Inner;

typedef struct Game1E0480Object {
    u8 pad0[0x4C];
    Game1E0480Inner *inner;
} Game1E0480Object;

void rein_line_unlink(Game1E0480Object *arg0) {
    Game1E0480Inner *inner = arg0->inner;

    if (inner != 0) {
        inner->field_44 = 0;
    }
}
void rein_line_free_later(Game1E0480Object *effect) {
    rein_line_unlink(effect);
    timed_effect_free_later(effect);
}

void rein_line_free(Game1E0480Object *effect) {
    rein_line_unlink(effect);
    timed_effect_free(effect);
}
