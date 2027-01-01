#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/fire/character_fire.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

f32 random_fraction();                                /* extern */

typedef struct JointParticleTargets {
    f32 widthEnd, widthStart, targetWidth;
    f32 heightPivot, heightStart, heightEnd, targetHeight;
    s16 widthTimer, heightTimer;
    f32 maxFrameSpeed, minFrameSpeed, targetFrameSpeed;
    s16 frameSpeedTimer;
} JointParticleTargets;

typedef struct VaryingJointParticle {
    u8 unk_0[0x24];
    s32 frameSpeed;
    u8 unk_28[4];
    f32 width, height;
    u8 unk_34[0xDC];
    JointParticleTargets state;
} VaryingJointParticle;

s32 joint_particle_vary_size_and_frame_speed(VaryingJointParticle *beam) {
    JointParticleTargets *state = &beam->state;

    state->heightTimer -= gFrameTicks;
    if (state->heightTimer < 0) {
        state->heightTimer = random_u32() % 6U;
        if (random_u32() & 3) {
            state->targetHeight = random_fraction() * (state->heightPivot - state->heightStart) + state->heightStart;
        } else {
            state->targetHeight = random_fraction() * (state->heightEnd - state->heightPivot) + state->heightPivot;
        }
    }
    beam->height += (state->targetHeight - beam->height) * 0.359f;
    state->widthTimer -= gFrameTicks;
    if (state->widthTimer < 0) {
        state->widthTimer = random_u32() % 17U;
        state->targetWidth = random_fraction() * (state->widthEnd - state->widthStart) + state->widthStart;
    }
    beam->width += (state->targetWidth - beam->width) * 0.186f;
    state->frameSpeedTimer -= gFrameTicks;
    if (state->frameSpeedTimer < 0) {
        state->frameSpeedTimer = random_u32() % 15U;
        state->targetFrameSpeed =
            random_fraction() * (state->maxFrameSpeed - state->minFrameSpeed) + state->minFrameSpeed;
    }
    beam->frameSpeed += (s32)((state->targetFrameSpeed - beam->frameSpeed) * 0.231f);
    return 1;
}

s32 joint_particle_approach_fixed_size(u8 *beam) {
    struct FixedSizeTargets {
        f32 widthEnd;
        f32 widthStart;
        f32 targetWidth;
        f32 heightEnd;
        f32 heightStart;
        f32 unused14;
        f32 targetHeight;
        s16 widthReady;
        s16 heightReady;
    } *state = (struct FixedSizeTargets *)((BeamEffect *)beam + 1);

    if (((struct FixedSizeTargets *)((BeamEffect *)beam + 1))->widthReady == 0) {
        state->targetWidth = random_fraction() * (state->widthEnd - state->widthStart) + state->widthStart;
        state->widthReady = 1;
    }
    if (state->heightReady == 0) {
        state->targetHeight = random_fraction() * (state->heightEnd - state->heightStart) + state->heightStart;
        state->heightReady = 1;
    }
    ((BeamEffect *)beam)->height += (state->targetHeight - ((BeamEffect *)beam)->height) * 0.359f;
    ((BeamEffect *)beam)->width += (state->targetWidth - ((BeamEffect *)beam)->width) * 0.186f;
    return 1;
}
extern void effect_send_event(s32 *arg0, s32 arg1, s32 arg2, u8 arg3);

void joint_emitter_send_event(s32 event, u8 code) {
    JointEmitterEventKind kind = gJointEmitterEventKind;

    effect_send_event(&kind.value, 1, event, code);
}
void effect_follow_owner_event(void *, u8, void *, void *, void *);

void joint_emitter_event(JointEmitterEffect *emitter, EffectEvent *event, u8 code) {
    s32 ownerAddress;
    s32 eventAddress;
    u8 ownerKey;
    u8 subjectKey;

    effect_follow_owner_event(event, code, &emitter->actor, &emitter->actorKey, emitter);
    if (code == 0x49) {
        ownerAddress = (s32)emitter->actor;
        eventAddress = event->subject.address;
        ownerKey = emitter->actorKey;
        subjectKey = event->unk_04.key;
        if ((ownerAddress == eventAddress) || (ownerKey == subjectKey)) {
            effect_destroy(emitter);
        }
    }
}
s32 character_fire_select_row(Actor *, s8 *, u8);
s32 character_fire_create_from_settings(Actor *, s32, s16, s8, s8, s8, u8, s32, u8, s32);

s32 character_fire_create(void *owner, u8 variant, s16 duration, s8 updateCallback,
                          s8 expiredCallback, s8 lightPreset, u8 eventCallback, s32 extraBytes,
                          u8 eventKey, s32 group) {
    s32 settings;
    s8 row;

    if (owner == 0) {
        return 0;
    }
    if (character_fire_select_row(owner, &row, variant) == 0) {
        return 0;
    }
    settings = *(s32 *)((u8 *)&gCharacterFireRows + ((u8)row * 4)) + (variant * 0x50);
    return character_fire_create_from_settings(
        owner, settings,
        duration, updateCallback, (s32)expiredCallback, (s32)lightPreset, (s32)eventCallback, extraBytes,
        (s32)eventKey, group);
}
typedef struct CharacterFireListParams {
    void *owner;
    u8 actorKey;
    u8 unk_5;
    s16 duration;
    s8 flags;
    s8 updateCallback;
    s8 shownCallback;
    s8 hiddenCallback;
    s8 expiredCallback;
    s8 callbackSet;
} CharacterFireListParams;

void *memcpy(void *, const void *, u32);
LightEffect *character_fire_create_light(s32, Actor *, u8, s16, u8, s32);
void emission_points_acquire(s32);
void *particle_list_create(void *, s32, u8, s32);

s32 character_fire_create_from_settings(Actor *owner, s32 settings, s16 duration, s8 updateCallback,
                                        s8 expiredCallback, s8 lightPreset, u8 eventCallback,
                                        s32 extraBytes, u8 eventKey, s32 group) {
    CharacterFireListParams spawn;
    s8 enabled;
    CharacterFirePacket packet;
    CharacterFirePacket *data;
    void *result;

    packet.accumulator = 0.0f;
    packet.record = *(CharacterFireSettings *)settings;
    packet.updateCallback = updateCallback;
    spawn.owner = owner;
    packet.expiredCallback = expiredCallback;
    packet.eventCallback = eventCallback;
    spawn.actorKey = owner->unique_id;
    if (duration == -1) {
        spawn.duration = 0x12C;
    } else {
        spawn.duration = duration;
    }
    if (duration == -1) {
        enabled = 0;
    } else {
        enabled = 1;
    }
    spawn.flags = enabled;
    spawn.updateCallback = 0;
    spawn.shownCallback = 0;
    spawn.hiddenCallback = 0;
    spawn.expiredCallback = 0;
    spawn.callbackSet = 1;
    result = particle_list_create(&spawn, extraBytes + 0x60, eventKey, group);
    if (result != 0) {
        data = &((CharacterFireEffect *)result)->packet;
        memcpy(data, &packet, 0x5CU);
        if (lightPreset != -1) {
            data->light = character_fire_create_light((s32)result, owner,
                lightPreset, duration, eventKey, group);
        } else {
            data->light = NULL;
        }
        emission_points_acquire(data->record.pointSet);
        sound_start_dynamic(0x4D, (s16)(s32)owner->x_position,
            (s16)(s32)owner->y_position,
            (s16)(s32)owner->z_position, 0x3A98, 0x7D0, 0x320,
            character_fire_update_sound, result, (s32)owner, 0, 0);
    }
    return (s32)result;
}
extern void character_fire_emit(void *arg0);

s32 character_fire_update(ParticleListEffect *parent) {
    CharacterFirePacket *packet = (CharacterFirePacket *)(parent + 1);

    packet->accumulator += (packet->record.rate + (random_fraction() * packet->record.rateRange)) * gFrameTimeStep;
    character_fire_emit(parent);
    if (packet->updateCallback != -1) {
        return gCharacterFireUpdateCallbacks[packet->updateCallback](parent);
    }
    return 1;
}

void character_fire_expire(ParticleListEffect *list) {
    s8 *expiredCallback;

    expiredCallback = &((CharacterFirePacket *)(list + 1))->expiredCallback;
    if (*expiredCallback != -1) {
        gCharacterFireExpiredCallbacks[*expiredCallback]();
    }
}
void character_fire_burst(ParticleListEffect *parent) {
    f32 *payload;

    payload = (f32 *)(parent + 1);
    *payload = payload[3] + (payload[4] * random_fraction());
    character_fire_emit(parent);
}
void matrix_transform_offset(const f32 *, f32 *, s32);
void *rising_beam_create(Vec3f *, f32 *, s16, u8, Vec3f *, f32, f32, f32,
                    u8, u8, u8, s32, u8, s16, s16, s32, u8, s32);
void *listed_particle_create(void *, void *, s32, u8, s32);

typedef struct {
    void *actor;
    u8 actorKey;
    u8 unk_5[3];
    Vec3f offset;
    u8 joint;
    u8 unk_15;
    s16 duration;
    u8 flags, updateCallback, endCallback, unk_1B;
    s32 effect;
    void *list;
} ListedParticleParams;

/* One row of the point set that gEmissionPointSets holds for a character model. */
typedef struct ModelEmissionPoint {
    u8 joint;
    u8 unk_01[3];
    Vec3f offset;         // from the joint
} ModelEmissionPoint;

void character_fire_emit(void *parent) {
    Actor *source;
    CharacterFirePacket *state;
    f32 sizes[2];
    Vec3f position;
    s32 setIndex;
    ModelEmissionPoint *entry;
    void *effect;
    ListedParticleParams motion;

    source = ((CharacterFireEffect *)parent)->list.actor;
    if (((CharacterFireEffect *)parent)->packet.accumulator > 1.0f) {
        state = &((CharacterFireEffect *)parent)->packet;
        if ((source->jointMatrices != NULL) && ((source->hiddenViews & 15) != 15)) {
            do {
                if (((CharacterFireEffect *)parent)->list.count < state->record.limit) {
                    setIndex = state->record.pointSet;
                    entry = (ModelEmissionPoint *)gEmissionPointSets[setIndex] +
                            random_u32() % (u16)gEmissionPointCounts[setIndex];
                    sizes[0] = state->record.width + state->record.widthRange * random_fraction();
                    sizes[1] = state->record.height + state->record.heightRange * random_fraction();
                    matrix_transform_offset(&entry->offset.x, (f32 *)&position,
                                            (s32)&source->jointMatrices[entry->joint]);
                    effect = rising_beam_create(&position, sizes, -1,
                        state->record.alpha + random_u32() % (u32)(state->record.alphaRange + 1),
                        &gVectorZero, 0.0f, 1.0f, state->record.tipBlend,
                        0, 0x23, 0, (random_u32() & 1) ? 0x13 : 0x14, 1, 1, 255, 0,
                        ((CharacterFireEffect *)parent)->list.eventKey,
                        ((CharacterFireEffect *)parent)->list.link.group);
                    if (effect != NULL) {
                        motion.actor = source;
                        motion.actorKey = source->unique_id;
                        motion.offset = entry->offset;
                        motion.joint = entry->joint;
                        motion.duration = state->record.duration + random_u32() % (u32)(state->record.durationRange + 1);
                        motion.flags = 1;
                        if (state->record.flags & 1) motion.updateCallback = 1;
                        else motion.updateCallback = 0;
                        motion.endCallback = 0;
                        motion.list = parent;
                        motion.effect = (s32)effect;
                        listed_particle_create(&motion, &position, 0,
                            ((CharacterFireEffect *)parent)->list.eventKey,
                            ((CharacterFireEffect *)parent)->list.link.group);
                    }
                }
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
        } else {
            do {
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
        }
    }
}

extern void rising_beam_blend_tip(s32 arg0);

s32 character_fire_follow_joint(ListedParticleEffect *particle, void *position) {
    BeamEffect *effect;

    effect = particle->effect;
    effect->position = *(Vec3f *)position;
    rising_beam_blend_tip((s32) effect);
    return 1;
}

s32 character_fire_follow_joint_upright(ListedParticleEffect *particle, void *position) {
    BeamEffect *effect;

    effect = particle->effect;
    effect->position = *(Vec3f *)position;
    rising_beam_set_upright_tip(effect);
    return 1;
}
typedef struct CharacterFireReleaseSettings {
    u8 unk_0[0x30];
    f32 velocityScale;
    f32 acceleration;
    f32 accelerationRange;
    f32 retention;
    s16 fadeTime;
    s16 fadeRate;
    s16 minLife;
    s16 lifeRange;
    u8 unk_48[4];
    u8 flags;
} CharacterFireReleaseSettings;

typedef struct CharacterFireReleaseList {
    u8 unk_0[0x30];
    CharacterFireReleaseSettings params;
} CharacterFireReleaseList;

typedef struct RisingBeamReleaseMotion {
    u8 unk_0[0x38];
    f32 velocity[3];
    f32 acceleration;
    f32 retention;
} RisingBeamReleaseMotion;

typedef struct ReleasedFireBeam {
    u8 unk_0[0x1C];
    s16 timer;
    u8 unk_1E[0x3A];
    s32 flags;
    u8 unk_5C[0x10];
    s16 fadeTime;
    s16 fadeRate;
    u8 updateCallback;
    u8 updateCallback2;
    u8 unk_72[0x9E];
    RisingBeamReleaseMotion transform;
} ReleasedFireBeam;

typedef struct ReleasingFireParticle {
    u8 unk_0[0x2C];
    ReleasedFireBeam *beam;
    CharacterFireReleaseList *list;
    f32 previous[3];
} ReleasingFireParticle;

void character_fire_release_beam(ReleasingFireParticle *particle, f32 *position) {
    ReleasedFireBeam *beam;
    CharacterFireReleaseSettings *params;
    RisingBeamReleaseMotion *transform;
    CharacterFireReleaseList *list;

    beam = particle->beam;
    if (particle->list == NULL) {
        effect_destroy(beam);
        return;
    }
    list = particle->list;
    beam->transform.velocity[0] = list->params.velocityScale * (position[0] - particle->previous[0]);
    beam->transform.velocity[1] = list->params.velocityScale * (position[1] - particle->previous[1]);
    beam->transform.velocity[2] = list->params.velocityScale * (position[2] - particle->previous[2]);
    transform = &beam->transform;
    params = &list->params;
    transform->acceleration = params->acceleration + params->accelerationRange * random_fraction();
    transform->retention = params->retention;
    beam->fadeTime = params->fadeTime;
    beam->fadeRate = params->fadeRate;
    beam->timer = params->minLife + random_u32() % (u32)(params->lifeRange + 1);
    if (params->flags & 1) {
        beam->updateCallback = 0x21;
    } else {
        beam->updateCallback = 0x20;
    }
    beam->updateCallback2 = 0x24;
    beam->flags |= 0x8000001;
}
s32 character_fire_select_row(Actor *actor, s8 *row, u8 variant) {

    switch ((s32)actor->id) {
    case 0x87:
    case 0xB0:
        *row = 0xD;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0xB1:
        *row = 0xE;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0xB4:
        *row = 0xF;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x70:
    case 0xB2:
        *row = 0x10;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x53:
        *row = 0x11;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x96:
        *row = 0x12;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
        *row = 0;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x49:
        *row = 1;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x58:
        *row = 2;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x50:
        *row = 3;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x5A:
    case 0x5F:
    case 0x74:
    case 0x75:
    case 0x7A:
        *row = 4;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x80:
        *row = 5;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x11:
    case 0x14:
    case 0x3B:
    case 0x98:
    case 0x99:
        *row = 6;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x16:
        *row = 7;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x88:
    case 0x90:
        *row = 8;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x9C:
        *row = 9;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x9D:
        *row = 0xA;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0x9F:
        *row = 0xB;
        if (variant > 0) {
            return 0;
        }
        return 1;
    case 0xA0:
        *row = 0xC;
        if (variant > 0) {
            return 0;
        }
        return 1;
    default:
        return 0;
    }
}

const u8 *character_fire_get_variants(u8 *actor, s32 *count) {
    const u8 *variants;

    switch (actor[4]) {
    case 0x87:
    case 0xB0:
        variants = gCharacterFireVariantsForRow13;
        *count = 1;
        break;
    case 0xB1:
        variants = gCharacterFireVariantsForRow14;
        *count = 1;
        break;
    case 0xB4:
        variants = gCharacterFireVariantsForRow15;
        *count = 1;
        break;
    case 0x70:
    case 0xB2:
        variants = gCharacterFireVariantsForRow16;
        *count = 1;
        break;
    case 0x53:
        variants = gCharacterFireVariantsForRow17;
        *count = 1;
        break;
    case 0x96:
        variants = gCharacterFireVariantsForRow18;
        *count = 1;
        break;
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
        variants = gCharacterFireVariantsForRow0;
        *count = 1;
        break;
    case 0x49:
        variants = gCharacterFireVariantsForRow1;
        *count = 1;
        break;
    case 0x58:
        variants = gCharacterFireVariantsForRow2;
        *count = 1;
        break;
    case 0x50:
        variants = gCharacterFireVariantsForRow3;
        *count = 1;
        break;
    case 0x75:
        variants = gCharacterFireVariantsForRow4;
        *count = 1;
        break;
    case 0x80:
        variants = gCharacterFireVariantsForRow5;
        *count = 1;
        break;
    case 0x11:
    case 0x14:
    case 0x3B:
    case 0x98:
    case 0x99:
        variants = gCharacterFireVariantsForRow6;
        *count = 1;
        break;
    case 0x16:
        variants = gCharacterFireVariantsForRow7;
        *count = 1;
        break;
    case 0x88:
    case 0x90:
        variants = gCharacterFireVariantsForRow8;
        *count = 1;
        break;
    case 0x9C:
        variants = gCharacterFireVariantsForRow9;
        *count = 1;
        break;
    case 0x9D:
        variants = gCharacterFireVariantsForRow10;
        *count = 1;
        break;
    case 0x9F:
        variants = gCharacterFireVariantsForRow11;
        *count = 1;
        break;
    case 0xA0:
        variants = gCharacterFireVariantsForRow12;
        *count = 1;
        break;
    default:
        variants = 0;
        *count = 0;
        break;
    }
    return variants;
}
/* The payload of the light that character_fire_create_light makes. */
typedef struct CharacterFireLightPayload {
    EffectOwner owner;
    f32 values[8];
    s32 parent;
} CharacterFireLightPayload;

typedef struct CharacterFireLightSetup {
    s32 position[3];
    s32 parent;
    f32 values[8];
    void *actor;
    u8 actorKey;
    u8 unk_35[3];
    LightSettings descriptor;
    u8 unk_3E[6];
} CharacterFireLightSetup;

void *memcpy(void *, const void *, u32);

LightEffect *character_fire_create_light(s32 parent, Actor *actor, u8 preset, s16 lifetime, u8 eventKey,
                   s32 group) {
    CharacterFireLightSetup locals;
    LightEffect *result;

    if (preset >= 0x18) {
        return 0;
    }
    locals.parent = parent;
    locals.values[0] = gLightFlickerPivots[preset];
    locals.values[1] = gLightFlickerLows[preset];
    locals.values[2] = gLightFlickerHighs[preset];
    locals.values[3] = 1.0f;
    locals.values[5] = 5.0f;
    locals.values[4] = 0.0f;
    locals.values[7] = 0.0f;
    locals.values[6] = 0.2489f;
    locals.descriptor.flags = (lifetime == -1 ? 0 : 1) | 2;
    locals.descriptor.updateCallback = 0x12;
    locals.descriptor.timer = lifetime == -1 ? 0x12C : lifetime;
    locals.descriptor.callbackSet = 0x25;
    locals.actor = actor;
    locals.actorKey = actor->unique_id;
    locals.position[0] = (s32)actor->x_position;
    locals.position[1] = (s32)actor->y_position;
    locals.position[2] = (s32)actor->z_position;
    result = light_effect_create(&locals.descriptor, locals.position,
                           0, 0xFF, 0xD1, 0, 0xFF, 0, 0x30, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &locals.actor, 8);
        memcpy(((CharacterFireLightPayload *)(result + 1))->values, locals.values, 0x20);
        memcpy(&((CharacterFireLightPayload *)(result + 1))->parent, &locals.parent, 4);
    }
    return result;
}

/*
 * This unit's .data from 0x8008D630 to 0x8008D680 (maintainer ruling 2026-12-12,
 * one end fixed): pointers to the 19 consecutive 0x50-byte records gCharacterFireSettings,
 * which stand in the .rodata of the original object this unit is a part of
 * (src/game/data/game_data_800A7460.c), and the callback table indexed by
 * the byte at 0x88.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
const CharacterFireSettings *gCharacterFireRows[] = {
    &gCharacterFireSettings[0], &gCharacterFireSettings[1], &gCharacterFireSettings[2], &gCharacterFireSettings[3],
    &gCharacterFireSettings[4], &gCharacterFireSettings[5], &gCharacterFireSettings[6], &gCharacterFireSettings[7],
    &gCharacterFireSettings[8], &gCharacterFireSettings[9], &gCharacterFireSettings[10], &gCharacterFireSettings[11],
    &gCharacterFireSettings[12], &gCharacterFireSettings[13], &gCharacterFireSettings[14], &gCharacterFireSettings[15],
    &gCharacterFireSettings[16], &gCharacterFireSettings[17], &gCharacterFireSettings[18],
};
s32 (*gCharacterFireUpdateCallbacks[])(void *) = { (s32 (*)(void *))character_fire_apply_damage };
