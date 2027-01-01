#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/strike_beam_vertices_and_release.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

void *beam_effect_build_billboard_shifted(void *, s16);
void actor_strike_beam_cleanup(BeamEffect *);

typedef struct ActorStrikeBeamResources {
    u8 unk_0[0x14];
    f32 opaqueS;
    f32 transparentS;
    u8 unk_1C[8];
    void *light;
    void *glow;
    u8 unk_2C[0x28];
    u16 soundHandle;
    u16 secondSound;
} ActorStrikeBeamResources;

void *actor_strike_beam_build_vertices(BeamEffect *beam, s16 view) {
    Vtx *vertices;

    vertices = beam_effect_build_billboard_shifted(beam, view);
    if (vertices != 0) {
        vertices->v.tc[0] = (s16)(s32)((ActorStrikeBeamResources *)(beam + 1))->opaqueS;
        vertices[1].v.tc[0] = (s16)(s32)((ActorStrikeBeamResources *)(beam + 1))->transparentS;
        vertices[2].v.tc[0] = (s16)(s32)((ActorStrikeBeamResources *)(beam + 1))->transparentS;
        vertices[3].v.tc[0] = (s16)(s32)((ActorStrikeBeamResources *)(beam + 1))->opaqueS;
    }
    return vertices;
}
void sound_stop(u16);

void actor_strike_beam_cleanup(BeamEffect *beam) {
    ActorStrikeBeamResources *state = (ActorStrikeBeamResources *)(beam + 1);

    if (state->light != NULL) {
        effect_destroy(state->light);
    }
    if (state->glow != NULL) {
        effect_destroy(state->glow);
    }
    if (state->soundHandle != 0) {
        sound_stop(state->soundHandle);
    }
    if (state->secondSound != 0) {
        sound_stop(state->secondSound);
    }
}

void actor_strike_beam_free_later(void *beam) {
    actor_strike_beam_cleanup(beam);
    beam_effect_free_later(beam);
}
void actor_strike_beam_free(void *beam) {
    actor_strike_beam_cleanup(beam);
    beam_effect_free(beam);
}
