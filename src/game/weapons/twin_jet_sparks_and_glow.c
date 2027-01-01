#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/twin_jet_sparks_and_glow.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

f32 random_fraction();                                /* extern */

s32 jet_spark_update(BeamEffect *beam) {
    JetSparkState *spark = (JetSparkState *)(beam + 1);
    f32 scale;

    spark->widthTimer -= gFrameTimeStep;
    if (spark->widthTimer < 0.0f) {
        spark->widthTimer = random_fraction() * 4.0f;
        spark->targetWidth = random_fraction() * spark->widthRange + spark->widthBase;
    }
    beam->width += (spark->targetWidth - beam->width) * 0.35f;
    spark->heightTimer -= gFrameTimeStep;
    if (spark->heightTimer < 0.0f) {
        spark->heightTimer = random_fraction() * 9.0f;
        if (random_u32() & 1) {
            spark->targetHeight = random_fraction() * spark->shortHeightRange + spark->heightBase;
        } else {
            spark->targetHeight = random_fraction() * spark->longHeightRange + spark->heightBase;
        }
    }
    beam->height += (spark->targetHeight - beam->height) * 0.4f;
    spark->alphaTimer -= gFrameTimeStep;
    if (spark->alphaTimer < 0.0f) {
        spark->alphaTimer = random_fraction() * 10.0f;
        spark->targetAlpha = random_fraction() * spark->alphaRange + spark->alphaBase;
    }
    scale = 0.65000004f;
    spark->alpha += (spark->targetAlpha - spark->alpha) * 0.4f;
    beam->alpha = spark->alpha;
    spark->widthScale += (spark->targetWidthScale - spark->widthScale) * scale;
    spark->lengthScale += (spark->targetLengthScale - spark->lengthScale) * scale;
    return 1;
}

typedef struct BeamRibbonScale {
    f32 width, length;
} BeamRibbonScale;

void *beam_effect_build_ribbon_vertices(void *arg0, u8 arg1, BeamRibbonScale *arg2, s16 arg3);

void *jet_spark_build_vertices(BeamEffect *owner, s16 view) {
    JetSparkState *state;
    Actor *linked;
    BeamRibbonScale scale;

    linked = ((JetSparkState *)(owner + 1))->owner;
    if ((linked->unique_id != ((JetSparkState *)(owner + 1))->id) ||
        (state = (JetSparkState *)(owner + 1), linked->interaction_state == 0)) {
        effect_destroy(owner);
        return 0;
    }
    if (!(state->flags & 1)) {
        return 0;
    }
    scale.width = state->widthScale * state->ownerScale;
    scale.length = state->lengthScale * state->ownerScale;
    return beam_effect_build_ribbon_vertices(owner, 0, &scale, view);
}
/* What follows the sprites that blood_spray_emit_smoke makes. */
typedef struct SpraySmokeEventState {
    f32 drag;
    u8 unk_04[4];
    EffectOwner owner;
} SpraySmokeEventState;

void blood_spray_smoke_event(void *sprite, void *event, u8 code) {
    s32 kind;
    EffectOwner *owner;

    kind = code;
    owner = &((SpraySmokeEventState *)((SpriteEffect *)sprite + 1))->owner;
    if (kind == 0x2D) {
        if ((s32)owner->actor == ((EffectEvent *)event)->subject.address) {
            owner->actor = (Actor *)((EffectEvent *)event)->unk_04.address;
            owner->actorKey = ((EffectEvent *)event)->unk_09;
        } else if ((s32)owner->actor == ((EffectEvent *)event)->unk_04.address) {
            EffectOwner *dst = owner;

            dst->actor = (Actor *)((EffectEvent *)event)->subject.address;
            dst->actorKey = ((EffectEvent *)event)->unk_08;
        }
    } else if (kind == 0) {
        s32 subject = ((EffectEvent *)event)->subject.address;

        if ((subject == (s32)owner->actor) ||
            (((EffectEvent *)event)->unk_04.key == owner->actorKey)) {
            effect_destroy((u8 *)sprite);
        }
    }
}

void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void jet_spark_event(s32 beam, s32 event, u8 code) {
    effect_follow_owner_event(event, (s32) code, beam + 0x110, beam + 0x114, beam);
}
void twin_jet_unlink_spark(void *beam) {
    JetSparkState *spark;
    TimedEffect *parent;

    spark = (JetSparkState *)((BeamEffect *)beam + 1);
    if (((JetSparkState *)((BeamEffect *)beam + 1))->object != 0) {
        parent = spark->object;
        parent++;
        ((TwinJetState *)parent)->sparks[spark->index] = 0;
    }
}
void twin_jet_unlink_spark(void *arg0);

void twin_jet_spark_free_later(void *beam) {
    twin_jet_unlink_spark(beam);
    beam_effect_free_later(beam);
}
void twin_jet_spark_free(void *beam) {
    twin_jet_unlink_spark(beam);
    beam_effect_free(beam);
}

s32 twin_jet_glow_update(void *flare) {
    f32 current;
    EffectTextureChoices choices;
    FlareBeamState *state;

    choices = gTwinJetGlowTextures;
    state = &((FlareBeamEffect *)flare)->flare;
    ((TwinJetGlowState *)((FlareBeamEffect *)flare + 1))->textureTimer -= gFrameTicks;
    if (((TwinJetGlowState *)((FlareBeamEffect *)flare + 1))->textureTimer < 0) {
        ((FlareBeamEffect *)flare)->beam.texture = (s8)choices.values[random_u32() & 3];
        ((TwinJetGlowState *)((FlareBeamEffect *)flare + 1))->textureTimer = (s16)((random_u32() & 7) + 3);
    }
    current = state->size;
    state->size += (((TwinJetGlowState *)((FlareBeamEffect *)flare + 1))->targetSize - current) * 0.65000004f;
    return 1;
}
void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void jet_glow_event(s32 flare, s32 event, u8 code) {
    effect_follow_owner_event(event, (s32) code, flare + 0x180, flare + 0x184, flare);
}
void twin_jet_unlink_glow(void *flare) {
    TwinJetGlowState *glow;
    TimedEffect *parent;

    glow = (TwinJetGlowState *)((FlareBeamEffect *)flare + 1);
    if (((TwinJetGlowState *)((FlareBeamEffect *)flare + 1))->object != 0) {
        parent = glow->object;
        parent++;
        ((TwinJetState *)parent)->glows[glow->index] = 0;
    }
}
void twin_jet_unlink_glow(void *arg0);

void twin_jet_glow_free_later(void *flare) {
    twin_jet_unlink_glow(flare);
    flare_beam_free_later(flare);
}
void twin_jet_glow_free(void *flare) {
    twin_jet_unlink_glow(flare);
    flare_beam_free(flare);
}
