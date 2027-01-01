#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/beams/lightning_sparks_and_flare_release.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

typedef struct LightningSparksParent {
    u8 unk_0[0x134];
    s32 sparks;
} LightningSparksParent;

typedef struct LightningSparksObject {
    u8 unk_0[0x28];
    LightningSparksParent *parent;
} LightningSparksObject;

LightningSparksParent *lightning_beam_sparks_unlink(LightningSparksObject *arg0);

void lightning_beam_sparks_free_later(LightningSparksObject *emitter) {
    lightning_beam_sparks_unlink(emitter);
    timed_effect_free_later(emitter);
}
void lightning_beam_sparks_free(LightningSparksObject *emitter) {
    lightning_beam_sparks_unlink(emitter);
    timed_effect_free(emitter);
}
LightningSparksParent *lightning_beam_sparks_unlink(LightningSparksObject *emitter) {
    LightningSparksParent *parent = emitter->parent;

    parent->sparks = 0;
    return parent;
}
void lightning_beam_flare_free_later(void *flare) {
    lightning_beam_flare_unlink(flare);
    flare_beam_free_later(flare);
}
void lightning_beam_flare_free(void *flare) {
    lightning_beam_flare_unlink(flare);
    flare_beam_free(flare);
}
