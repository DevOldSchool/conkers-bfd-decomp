#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/joint_emitter_presets.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

typedef struct JointEmitterNode {
    EffectLink link;
    u8 unk_C[0xC];
    Actor *owner;
    u8 actorKey;
} JointEmitterNode;

typedef struct JointEmitterParams {
    Actor *owner;
    u8 actorKey;
    s16 duration;
    u8 timerFlags;
    s8 callback;
    u8 table;
} JointEmitterParams;

void *joint_emitter_create(JointEmitterParams *arg0, u8 arg1);

void *joint_emitter_create_preset(Actor *owner, s16 preset, s16 duration, u8 removeExisting, u8 eventKey, s32 group,
                                  const void *label) {
    JointEmitterParams spawn;
    s32 row;

    if (owner == NULL) {
        return NULL;
    }
    if (removeExisting) {
        for (row = 0; row < 2; row++) {
            JointEmitterNode *node = (JointEmitterNode *)gEffectLists[row][0x21];
            gEffectWalkDepth++;
            while (node != NULL) {
                gEffectWalkNext[gEffectWalkDepth] = node->link.next;
                if (node->owner == owner || node->actorKey == owner->unique_id) {
                    effect_destroy(node);
                }
                node = (JointEmitterNode *)gEffectWalkNext[gEffectWalkDepth];
            }
            gEffectWalkDepth--;
        }
    }
    spawn.owner = owner;
    spawn.actorKey = owner->unique_id;
    switch (preset) {
    case 10:
        spawn.duration = 0x4B;
        spawn.timerFlags = owner->health ? 1 : 0;
        spawn.callback = 1;
        spawn.table = 7;
        return joint_emitter_create(&spawn, eventKey);
    case 11:
        spawn.duration = 0x4B;
        spawn.timerFlags = owner->health ? 1 : 0;
        spawn.callback = 0;
        spawn.table = 1;
        return joint_emitter_create(&spawn, eventKey);
    case 12:
        spawn.duration = 0x4B;
        spawn.timerFlags = owner->health ? 1 : 0;
        spawn.callback = 1;
        spawn.table = 7;
        return joint_emitter_create(&spawn, eventKey);
    case 1:
        spawn.duration = 0x1F4;
        spawn.timerFlags = 1;
        spawn.callback = 0;
        spawn.table = 1;
        return joint_emitter_create(&spawn, eventKey);
    case 2:
        spawn.duration = 0xBB8;
        spawn.timerFlags = 1;
        spawn.callback = 1;
        spawn.table = 7;
        return joint_emitter_create(&spawn, eventKey);
    case 3:
        spawn.duration = 0xC8;
        spawn.timerFlags = 1;
        spawn.callback = -1;
        spawn.table = 8;
        return joint_emitter_create(&spawn, eventKey);
    case 4:
        spawn.duration = 0xC8;
        spawn.timerFlags = 1;
        spawn.callback = -1;
        spawn.table = 9;
        return joint_emitter_create(&spawn, eventKey);
    case 5:
        spawn.duration = 0xBB8;
        spawn.timerFlags = 0;
        spawn.callback = -1;
        spawn.table = 2;
        return joint_emitter_create(&spawn, eventKey);
    case 6:
        spawn.duration = 0xBB8;
        spawn.timerFlags = 0;
        spawn.callback = -1;
        spawn.table = 3;
        return joint_emitter_create(&spawn, eventKey);
    case 7:
        spawn.duration = 0xBB8;
        spawn.timerFlags = 0;
        spawn.callback = -1;
        spawn.table = 4;
        return joint_emitter_create(&spawn, eventKey);
    case 8:
        spawn.duration = 0xBB8;
        spawn.timerFlags = 0;
        spawn.callback = -1;
        spawn.table = 5;
        return joint_emitter_create(&spawn, eventKey);
    case 9:
        spawn.duration = 0xBB8;
        spawn.timerFlags = 0;
        spawn.callback = -1;
        spawn.table = 6;
        return joint_emitter_create(&spawn, eventKey);
    case 13:
        spawn.duration = duration;
        spawn.timerFlags = (duration == 999) ? 0 : 1;
        spawn.callback = -1;
        spawn.table = 10;
        return joint_emitter_create(&spawn, eventKey);
    case 14:
        spawn.duration = duration;
        spawn.timerFlags = 1;
        spawn.callback = -1;
        spawn.table = 11;
        return joint_emitter_create(&spawn, eventKey);
    case 15:
        spawn.duration = duration;
        spawn.timerFlags = (duration == 999) ? 0 : 1;
        spawn.callback = -1;
        spawn.table = 12;
        return joint_emitter_create(&spawn, eventKey);
    case 16:
        spawn.duration = duration;
        spawn.timerFlags = (duration == 999) ? 0 : 1;
        spawn.callback = -1;
        spawn.table = 13;
        return joint_emitter_create(&spawn, eventKey);
    case 17:
        spawn.duration = 0x12C;
        spawn.timerFlags = 1;
        spawn.callback = -1;
        spawn.table = 14;
        return joint_emitter_create(&spawn, eventKey);
    case 18:
        spawn.duration = duration;
        spawn.timerFlags = 1;
        spawn.callback = -1;
        spawn.table = 15;
        return joint_emitter_create(&spawn, eventKey);
    }
    return NULL;
}

typedef struct JointParticleMotion {
    f32 widthEnd;
    f32 widthStart;
    f32 targetWidth;
    f32 heightPivot;
    f32 heightStart;
    f32 heightEnd;
    f32 targetHeight;
    s16 widthTimer;
    s16 heightTimer;
    f32 maxFrameSpeed;
    f32 minFrameSpeed;
    u8 unk_28[4];
    s16 frameSpeedTimer;
    u8 unk_2E[2];
    Vec3f velocity;
    Vec3f gravityDragShrink;
    s16 fadeThreshold;
    s16 alphaPerTick;
    f32 endpointBlend;
    f32 swing;
    JointParticleDefinition *def;
} JointParticleMotion;

typedef struct JointParticleBeam {
    u8 unk_0[0x1C];
    s16 timer;
    u8 unk_1E[0x16];
    Vec3f position;
    Vec3f previous;
    u8 unk_4C[0xC];
    s32 flags;
    u8 unk_5C[0xB4];
    JointParticleMotion motion;
} JointParticleBeam;

typedef struct JointParticleBeamParams {
    s8 texture;
    u8 callbackSet;
    s16 modes;
    s16 timer;
    u8 unk_6[2];
    s32 frame;
    s32 frameSpeed;
    u8 color[4];
    f32 range[2];
    Vec3f position;
    Vec3f unk_28;
    Vec3f unk_34;
    s32 flags;
    u8 alpha;
    u8 intensity;
    u8 unk_46[2];
    s32 visibility;
    u8 unk_4C[0xC];
} JointParticleBeamParams;


typedef struct JointEmitterSlot {
    JointParticleBeam *effect;
    s32 timer;
    Vec3f offset;
    struct JointEmitterSlot *next;
} JointEmitterSlot;

typedef struct JointEmitterScaleLink {
    u8 unk_0[0x18];
    f32 *percent;
} JointEmitterScaleLink;

typedef struct JointEmitterState {
    u8 unk_0[0x10];
    s32 flags;
    u8 unk_14[4];
    Actor *owner;
    u8 actorKey;
    u8 unk_1D;
    s16 timer;
    u8 timerFlags;
    s8 callback;
    u8 table;
    u8 unk_23;
    f32 spawnAccumulator;
    s32 activeCount;
    u8 mode;
    u8 emitterMode;
    u8 unk_2E[2];
    JointEmitterScaleLink *scaleLink;
    f32 scale;
    Vec3f position;
    u8 unk_44[4];
    JointEmitterSlot slots[100];
} JointEmitterState;

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);
void matrix_transform_offset(const f32 *, f32 *, s32);
f32 random_fraction(void);
void *memcpy(void *, const void *, u32);
typedef void (*JointParticleSetupCallback)(s8 *, u8 *, s8 *, s8 *, s8 *, u8 *, s16 *);
typedef s32 (*JointEmitterExpiryCallback)(struct JointEmitterEffect *);
void joint_emitter_update(void *effect) {
    JointEmitterState *state = effect;
    s8 kill;

    kill = 0;
    if (!(state->flags & 1)) {
        if (state->activeCount != 0) {
            joint_emitter_clear(state);
            state->mode = 1;
        }
        return;
    }
    if (state->owner != NULL && state->owner->interaction_state != 0 && state->owner->unique_id == state->actorKey) {
        u8 mode;
        s32 groupCount;
        JointEmitterProfile *profile;
        JointEmitterConfig **row;
        JointEmitterConfig *emitter;
        s32 found;
        u8 modeChanged;
        s16 i;
        JointEmitterSlot *slot;
        JointEmitterSlot *cursor;
        JointEmitterSlot *previous;
        s32 index;
        s32 freeCount;
        u8 isFree;

        if (state->scaleLink != NULL) {
            state->scale = *state->scaleLink->percent * 0.01f;
        }
        if (state->timerFlags & 1) {
            state->timer -= gFrameTicks;
            if (state->timer < 0) {
                if (state->callback != -1) {
                    kill = gJointEmitterExpiryCallbacks[state->callback]((struct JointEmitterEffect *)state);
                } else {
                    kill = 1;
                }
            }
        }
        cursor = NULL;
        if (state->owner->hiddenViews & (1 << gViewCurrent)) {
            if (!(state->mode & 1)) {
                joint_emitter_clear(state);
                state->mode |= 1;
            }
        } else {
            modeChanged = 0;
            freeCount = 0;
            previous = NULL;
            profile = gJointEmitterProfiles[state->table];
            if (state->owner->jointMatrices != NULL && (state->owner->hiddenViews & 0xF) != 0xF) {
                mode = 4;
                groupCount = profile->groupCount;
                row = profile->rows + state->owner->representationIndex * (groupCount + 2);
                emitter = row[groupCount];
                i = 0;
                found = 0;
                while (!found && i < profile->groupCount) {
                    s16 j;

                    for (j = 0; !found && j < profile->animationGroups[i].count; j++) {
                        if (state->owner->animationId.uh == profile->animationGroups[i].animationIds[j]) {
                            found = 1;
                            emitter = row[i];
                        }
                    }
                    i++;
                }
            } else {
                emitter = (profile->rows + state->owner->representationIndex * (profile->groupCount + 2))
                    [profile->groupCount + 1];
                mode = 2;
            }
            if (!(state->mode & 8) && (state->mode != mode || emitter->mode != state->emitterMode)) {
                joint_emitter_clear(state);
                modeChanged = 1;
                state->spawnAccumulator = emitter->activeLimit;
            }
            if (mode == 2) {
                state->position.x = state->owner->x_position;
                state->position.y = state->owner->y_position + emitter->offsetY;
                state->position.z = state->owner->z_position;
            } else if (emitter->mode == 2) {
                matrix_transform_point(&state->owner->jointMatrices[emitter->bone], emitter->local.x, emitter->local.y,
                              emitter->local.z, &state->position.x, &state->position.y, &state->position.z);
            }
            slot = state->slots;
            for (index = 0; index < emitter->slotCount; index++, slot++) {
                isFree = 1;
                if (slot->effect) {
                    slot->effect->previous = slot->effect->position;
                    if (emitter->mode == 2 || mode == 2) {
                        slot->effect->position.x = state->position.x + slot->offset.x;
                        slot->effect->position.y = state->position.y + slot->offset.y;
                        slot->effect->position.z = state->position.z + slot->offset.z;
                    } else {
                        matrix_transform_offset(&emitter->points[index].offset.x,
                                      &slot->effect->position.x,
                                      (s32)&state->owner->jointMatrices[emitter->points[index].bone]);
                    }
                    slot->timer -= gFrameTicks;
                    if (slot->timer < 0) {
                        JointParticleMotion *active = &slot->effect->motion;

                        active->velocity.x = (slot->effect->position.x -
                                              slot->effect->previous.x) * gFrameTimeStepInverse;
                        if (active->velocity.x > 10.0f) {
                            active->velocity.x = 10.0f;
                        } else if (active->velocity.x < -10.0f) {
                            active->velocity.x = -10.0f;
                        }
                        active->velocity.z = (slot->effect->position.z -
                                              slot->effect->previous.z) * gFrameTimeStepInverse;
                        if (active->velocity.z > 10.0f) {
                            active->velocity.z = 10.0f;
                        } else if (active->velocity.z < -10.0f) {
                            active->velocity.z = -10.0f;
                        }
                        active->velocity.y = 0.0f;
                        beam_effect_set_callbacks(slot->effect, active->def->releaseCallbacks[0],
                            active->def->releaseCallbacks[1],
                            active->def->releaseCallbacks[2], active->def->releaseCallbacks[3]);
                        slot->effect->timer =
                            random_u32() % (active->def->releaseLifeRange + 1) + active->def->releaseLifeMin;
                        slot->effect->flags |= 1;
                        slot->effect = NULL;
                        state->activeCount--;
                    } else {
                        isFree = 0;
                    }
                }
                if (isFree) {
                    freeCount++;
                    if (previous == NULL) {
                        previous = slot;
                    }
                    slot->next = cursor;
                    cursor = slot;
                }
            }
            if (freeCount != 0) {
                state->spawnAccumulator += emitter->rate;
                if (state->spawnAccumulator > 1.0f) {
                    JointParticleBeamParams packet;
                    JointParticleMotion motion;
                    JointParticleDefinition *def;
                    u8 canCreate;
                    u8 flips;

                    def = emitter->def;
                    canCreate = 1;
                    previous->next = cursor;
                    packet.frame = 0;
                    motion.maxFrameSpeed = def->maxFrameSpeed;
                    motion.minFrameSpeed = def->minFrameSpeed;
                    motion.frameSpeedTimer = 0;
                    packet.frameSpeed = (def->maxFrameSpeed + def->minFrameSpeed) * 0.5f;
                    motion.gravityDragShrink.x = def->gravityDragShrink.x;
                    motion.gravityDragShrink.y = def->gravityDragShrink.y;
                    motion.gravityDragShrink.z = def->gravityDragShrink.z;
                    motion.endpointBlend = def->endpointBlend;
                    motion.swing = def->swing;
                    motion.fadeThreshold = def->fadeThreshold;
                    motion.alphaPerTick = def->alphaPerTick;
                    motion.widthEnd = def->widthEnd * state->scale;
                    motion.widthStart = def->widthStart * state->scale;
                    motion.widthTimer = 0;
                    motion.targetWidth = packet.range[0] =
                        modeChanged ? (motion.widthEnd + motion.widthStart) * 0.5f : 0.0f;
                    motion.heightPivot = def->heightPivot * state->scale;
                    motion.heightStart = def->heightStart * state->scale;
                    motion.heightEnd = def->heightEnd * state->scale;
                    motion.heightTimer = 0;
                    motion.targetHeight = packet.range[1] =
                        modeChanged ? (motion.heightPivot + motion.heightStart) * 0.5f : 0.0f;
                    motion.def = def;
                    packet.unk_34.x = 1.0f;
                    packet.unk_34.y = 0.0f;
                    packet.unk_34.z = 1.0f;
                    packet.flags = 0x40000000;
                    packet.alpha = 0xFF;
                    packet.intensity = 0xFF;
                    while (canCreate && freeCount != 0 && !(state->spawnAccumulator < 1.0f) &&
                            state->activeCount < emitter->activeLimit) {
                        u32 skip = random_u32() % (freeCount + 1);

                        while (skip--) {
                            previous = cursor;
                            cursor = cursor->next;
                        }
                        gJointParticleSetupCallbacks[def->setupCallback](&packet.texture, &flips,
                            (s8 *)&packet.color[0], (s8 *)&packet.color[1],
                            (s8 *)&packet.color[2], &packet.color[3], &packet.modes);
                        cursor->effect = beam_effect_create((BeamEffectParams *)&packet, def->updateCallback,
                            def->updateCallback2, 0, def->vertexCallback, flips,
                            0x58, 0xFF, 0);
                        if (cursor->effect != NULL) {
                            memcpy(&cursor->effect->motion, &motion, 0x58);
                            cursor->effect->flags |= 0x40000000;
                            if (emitter->mode == 2 || mode == 2) {
                                switch (emitter->shape) {
                                case 1: {
                                    u8 yaw;
                                    u8 pitch;
                                    f32 radius;
                                    f32 sinPitch;
                                    f32 cosPitch;
                                    f32 sinYaw;
                                    f32 cosYaw;

                                    yaw = random_u32() & 0xFF;
                                    pitch = random_u32() & 0xFF;
                                    radius = random_fraction() * emitter->radius;
                                    sinPitch = effect_cos_byte(pitch - 0x40);
                                    cosPitch = effect_cos_byte(pitch);
                                    sinYaw = effect_cos_byte(yaw - 0x40);
                                    cosYaw = effect_cos_byte(yaw);
                                    cursor->offset.x = radius * cosPitch * sinYaw;
                                    cursor->offset.y = -radius * sinPitch;
                                    cursor->offset.z = radius * cosPitch * cosYaw;
                                } break;
                                case 2: {
                                    u8 angle;
                                    f32 radius;

                                    angle = random_u32() & 0xFF;
                                    radius = random_fraction() * emitter->radius;
                                    cursor->offset.x = effect_cos_byte(angle) * radius;
                                    cursor->offset.y = random_fraction() * emitter->height;
                                    cursor->offset.z = -effect_cos_byte(angle - 0x40) * radius;
                                } break;
                                }
                                cursor->effect->position.x = state->position.x + cursor->offset.x;
                                cursor->effect->position.y = state->position.y + cursor->offset.y;
                                cursor->effect->position.z = state->position.z + cursor->offset.z;
                            } else {
                                matrix_transform_offset(&emitter->points[cursor - state->slots].offset.x,
                                    &cursor->effect->position.x,
                                    (s32)&state->owner->jointMatrices[emitter->points[cursor - state->slots].bone]);
                            }
                            cursor->effect->previous = cursor->effect->position;
                            cursor->timer = random_u32() % (emitter->holdRange + 1) + emitter->holdMin;
                            cursor = cursor->next;
                            previous->next = cursor;
                            state->activeCount++;
                        } else {
                            canCreate = 0;
                        }
                        freeCount--;
                        state->spawnAccumulator -= 1.0f;
                    }
                    while (state->spawnAccumulator > 1.0f) {
                        state->spawnAccumulator -= 1.0f;
                    }
                }
            }
            state->mode = mode;
            state->emitterMode = emitter->mode;
        }
    } else {
        kill = 1;
    }
    if (kill) {
        effect_destroy(state);
    }
}
s32 character_fire_update_sound(void *sound, s32 arg1, s32 arg2, s32 arg3) {
    Actor *actor;

    actor = (Actor *)((SoundSource *)sound)->key;
    if ((actor != 0) && (actor->interaction_state != 0)) {
        ((SoundSource *)sound)->x = (s16)(s32)actor->x_position;
        ((SoundSource *)sound)->y = (s16)(s32)actor->y_position;
        ((SoundSource *)sound)->z = (s16)(s32)actor->z_position;
        return 0;
    }
    return 1;
}

void bzero(void *, s32);

void joint_emitter_clear(JointEmitterState *state) {
    JointEmitterSlot *slot;
    s32 i;

    slot = state->slots;
    state->activeCount = 0;
    state->spawnAccumulator = 0.0f;
    for (i = 0; i < 100; i++, slot++) {
        if (slot->effect != 0) {
            effect_destroy(slot->effect);
        }
    }
    bzero(state->slots, sizeof(state->slots));
}

void joint_emitter_set_table(JointEmitterState *state, u8 table) {
    if (state->table != table) {
        joint_emitter_clear(state);
        state->table = table;
    }
}

void *joint_emitter_create(JointEmitterParams *params, u8 eventKey) {
    JointEmitterEffect *result;

    if (params->owner->id == 0x96) {
        return 0;
    }
    result = effect_create(0x21, 1, 0x9EC, 1, eventKey, 1);
    if (result == 0) {
        return 0;
    }
    memcpy(&result->actor, params, 0xC);
    result->activeCount = 0;
    result->mode = 8;
    result->emitterMode = 4;
    result->scaleLink = 0;
    result->flags = 1;
    result->unk_14 = 0;
    result->spawnAccumulator = 0.0f;
    result->position.x = 0.0f;
    result->position.y = 0.0f;
    result->position.z = 0.0f;
    result->scale = 1.0f;
    bzero(result->slots, sizeof(result->slots));
    return result;
}




/*
 * This unit's complete .data section, 0x8008D5E0-0x8008D630.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
JointEmitterProfile *gJointEmitterProfiles[] = {
    &gJointEmitterProfile0, &gJointEmitterProfile1, &gJointEmitterProfile2, &gJointEmitterProfile3,
    &gJointEmitterProfile4, &gJointEmitterProfile5, &gJointEmitterProfile6, &gJointEmitterProfile7,
    &gJointEmitterProfile8, &gJointEmitterProfile9, &gJointEmitterProfile10, &gJointEmitterProfile11,
    &gJointEmitterProfile12, &gJointEmitterProfile13, &gJointEmitterProfile14, &gJointEmitterProfile15,
};
void (*gJointParticleSetupCallbacks[])(s8 *, u8 *, s8 *, s8 *, s8 *, u8 *, s16 *) = {
    joint_particle_setup_flame,
    (JointParticleSetupCallback)joint_particle_setup_smoke,
};
JointEmitterExpiryCallback gJointEmitterExpiryCallbacks[] = { effect_character_body_fire_to_smoke,
    effect_character_tail_fire_to_smoke };
