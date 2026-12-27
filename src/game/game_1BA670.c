#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1BA670.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

typedef struct Game1BA670Node {
    EffectLink link;
    u8 padC[0xC];
    Actor *owner;
    u8 group;
} Game1BA670Node;

typedef struct Game1BA670Spawn {
    Actor *owner;
    u8 group;
    s16 duration;
    u8 enabled;
    s8 direction;
    u8 mode;
} Game1BA670Spawn;

void *joint_emitter_create(Game1BA670Spawn *arg0, u8 arg1);

void *joint_emitter_create_preset(Actor *owner, s16 arg1, s16 duration, u8 arg3, u8 arg4, s32 arg5, const void *arg6) {
    Game1BA670Spawn spawn;
    s32 row;

    if (owner == NULL) {
        return NULL;
    }
    if (arg3) {
        for (row = 0; row < 2; row++) {
            Game1BA670Node *node = (Game1BA670Node *)gEffectLists[row][0x21];
            gEffectWalkDepth++;
            while (node != NULL) {
                gEffectWalkNext[gEffectWalkDepth] = node->link.next;
                if (node->owner == owner || node->group == owner->unique_id) {
                    effect_destroy(node);
                }
                node = (Game1BA670Node *)gEffectWalkNext[gEffectWalkDepth];
            }
            gEffectWalkDepth--;
        }
    }
    spawn.owner = owner;
    spawn.group = owner->unique_id;
    switch (arg1) {
    case 10:
        spawn.duration = 0x4B;
        spawn.enabled = owner->health ? 1 : 0;
        spawn.direction = 1;
        spawn.mode = 7;
        return joint_emitter_create(&spawn, arg4);
    case 11:
        spawn.duration = 0x4B;
        spawn.enabled = owner->health ? 1 : 0;
        spawn.direction = 0;
        spawn.mode = 1;
        return joint_emitter_create(&spawn, arg4);
    case 12:
        spawn.duration = 0x4B;
        spawn.enabled = owner->health ? 1 : 0;
        spawn.direction = 1;
        spawn.mode = 7;
        return joint_emitter_create(&spawn, arg4);
    case 1:
        spawn.duration = 0x1F4;
        spawn.enabled = 1;
        spawn.direction = 0;
        spawn.mode = 1;
        return joint_emitter_create(&spawn, arg4);
    case 2:
        spawn.duration = 0xBB8;
        spawn.enabled = 1;
        spawn.direction = 1;
        spawn.mode = 7;
        return joint_emitter_create(&spawn, arg4);
    case 3:
        spawn.duration = 0xC8;
        spawn.enabled = 1;
        spawn.direction = -1;
        spawn.mode = 8;
        return joint_emitter_create(&spawn, arg4);
    case 4:
        spawn.duration = 0xC8;
        spawn.enabled = 1;
        spawn.direction = -1;
        spawn.mode = 9;
        return joint_emitter_create(&spawn, arg4);
    case 5:
        spawn.duration = 0xBB8;
        spawn.enabled = 0;
        spawn.direction = -1;
        spawn.mode = 2;
        return joint_emitter_create(&spawn, arg4);
    case 6:
        spawn.duration = 0xBB8;
        spawn.enabled = 0;
        spawn.direction = -1;
        spawn.mode = 3;
        return joint_emitter_create(&spawn, arg4);
    case 7:
        spawn.duration = 0xBB8;
        spawn.enabled = 0;
        spawn.direction = -1;
        spawn.mode = 4;
        return joint_emitter_create(&spawn, arg4);
    case 8:
        spawn.duration = 0xBB8;
        spawn.enabled = 0;
        spawn.direction = -1;
        spawn.mode = 5;
        return joint_emitter_create(&spawn, arg4);
    case 9:
        spawn.duration = 0xBB8;
        spawn.enabled = 0;
        spawn.direction = -1;
        spawn.mode = 6;
        return joint_emitter_create(&spawn, arg4);
    case 13:
        spawn.duration = duration;
        spawn.enabled = (duration == 999) ? 0 : 1;
        spawn.direction = -1;
        spawn.mode = 10;
        return joint_emitter_create(&spawn, arg4);
    case 14:
        spawn.duration = duration;
        spawn.enabled = 1;
        spawn.direction = -1;
        spawn.mode = 11;
        return joint_emitter_create(&spawn, arg4);
    case 15:
        spawn.duration = duration;
        spawn.enabled = (duration == 999) ? 0 : 1;
        spawn.direction = -1;
        spawn.mode = 12;
        return joint_emitter_create(&spawn, arg4);
    case 16:
        spawn.duration = duration;
        spawn.enabled = (duration == 999) ? 0 : 1;
        spawn.direction = -1;
        spawn.mode = 13;
        return joint_emitter_create(&spawn, arg4);
    case 17:
        spawn.duration = 0x12C;
        spawn.enabled = 1;
        spawn.direction = -1;
        spawn.mode = 14;
        return joint_emitter_create(&spawn, arg4);
    case 18:
        spawn.duration = duration;
        spawn.enabled = 1;
        spawn.direction = -1;
        spawn.mode = 15;
        return joint_emitter_create(&spawn, arg4);
    }
    return NULL;
}

typedef struct Game1BA670Motion {
    f32 maxA;
    f32 minA;
    f32 targetA;
    f32 maxB;
    f32 minB;
    f32 alternateB;
    f32 targetB;
    s16 timerA;
    s16 timerB;
    f32 maxC;
    f32 minC;
    u8 unk_28[4];
    s16 timerC;
    u8 unk_2E[2];
    Vec3f velocity;
    Vec3f unk_3C;
    s16 unk_48;
    s16 unk_4A;
    f32 unk_4C;
    f32 unk_50;
    Game1BA670Def *def;
} Game1BA670Motion;

typedef struct Game1BA670Effect {
    u8 unk_0[0x1C];
    s16 unk_1C;
    u8 unk_1E[0x16];
    Vec3f position;
    Vec3f previous;
    u8 unk_4C[0xC];
    s32 flags;
    u8 unk_5C[0xB4];
    Game1BA670Motion motion;
} Game1BA670Effect;

typedef struct Game1BA670Packet {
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
} Game1BA670Packet;


typedef struct Game1BA670Slot {
    Game1BA670Effect *effect;
    s32 timer;
    Vec3f offset;
    struct Game1BA670Slot *next;
} Game1BA670Slot;

typedef struct Game1BA670Link {
    u8 unk_0[0x18];
    f32 *unk_18;
} Game1BA670Link;

typedef struct Game1BA670State {
    u8 unk_0[0x10];
    s32 flags;
    u8 unk_14[4];
    Actor *owner;
    u8 group;
    u8 unk_1D;
    s16 timer;
    u8 timerFlags;
    s8 callback;
    u8 table;
    u8 unk_23;
    f32 field_24;
    s32 field_28;
    u8 mode;
    u8 emitterMode;
    u8 unk_2E[2];
    Game1BA670Link *link;
    f32 scale;
    Vec3f position;
    u8 unk_44[4];
    Game1BA670Slot slots[100];
} Game1BA670State;

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);
void matrix_transform_offset(const f32 *, f32 *, s32);
f32 random_fraction(void);
void *memcpy(void *, const void *, u32);
typedef void (*Game1BA670Callback)(s8 *, u8 *, s8 *, s8 *, s8 *, u8 *, s16 *);
typedef s32 (*Game1BA670StateCallback)(struct JointEmitterEffect *);
void joint_emitter_update(void *arg0) {
    Game1BA670State *state = arg0;
    s8 kill;

    kill = 0;
    if (!(state->flags & 1)) {
        if (state->field_28 != 0) {
            joint_emitter_clear(state);
            state->mode = 1;
        }
        return;
    }
    if (state->owner != NULL && state->owner->interaction_state != 0 && state->owner->unique_id == state->group) {
        u8 mode;
        s32 count;
        Game1BA670Record *table;
        Game1BA670Emitter **row;
        Game1BA670Emitter *emitter;
        s32 found;
        u8 reset;
        s16 i;
        Game1BA670Slot *slot;
        Game1BA670Slot *prev;
        Game1BA670Slot *first;
        s32 index;
        s32 free;
        u8 isFree;

        if (state->link != NULL) {
            state->scale = *state->link->unk_18 * 0.01f;
        }
        if (state->timerFlags & 1) {
            state->timer -= gFrameTicks;
            if (state->timer < 0) {
                if (state->callback != -1) {
                    kill = D_8008D628[state->callback]((struct JointEmitterEffect *)state);
                } else {
                    kill = 1;
                }
            }
        }
        prev = NULL;
        if (state->owner->hiddenViews & (1 << gViewCurrent)) {
            if (!(state->mode & 1)) {
                joint_emitter_clear(state);
                state->mode |= 1;
            }
        } else {
            reset = 0;
            free = 0;
            first = NULL;
            table = D_8008D5E0[state->table];
            if (state->owner->jointMatrices != NULL && (state->owner->hiddenViews & 0xF) != 0xF) {
                mode = 4;
                count = table->unk_4;
                row = table->unk_0 + state->owner->representationIndex * (count + 2);
                emitter = row[count];
                i = 0;
                found = 0;
                while (!found && i < table->unk_4) {
                    s16 j;

                    for (j = 0; !found && j < table->unk_8[i].count; j++) {
                        if (state->owner->animationId.uh == table->unk_8[i].ids[j]) {
                            found = 1;
                            emitter = row[i];
                        }
                    }
                    i++;
                }
            } else {
                emitter = (table->unk_0 + state->owner->representationIndex * (table->unk_4 + 2))[table->unk_4 + 1];
                mode = 2;
            }
            if (!(state->mode & 8) && (state->mode != mode || emitter->mode != state->emitterMode)) {
                joint_emitter_clear(state);
                reset = 1;
                state->field_24 = emitter->max;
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
            for (index = 0; index < emitter->count; index++, slot++) {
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
                        Game1BA670Motion *active = &slot->effect->motion;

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
                        beam_effect_set_callbacks(slot->effect, active->def->color[0], active->def->color[1],
                                      active->def->color[2], active->def->color[3]);
                        slot->effect->unk_1C =
                            random_u32() % (active->def->lifeRange + 1) + active->def->lifeMin;
                        slot->effect->flags |= 1;
                        slot->effect = NULL;
                        state->field_28--;
                    } else {
                        isFree = 0;
                    }
                }
                if (isFree) {
                    free++;
                    if (first == NULL) {
                        first = slot;
                    }
                    slot->next = prev;
                    prev = slot;
                }
            }
            if (free != 0) {
                state->field_24 += emitter->rate;
                if (state->field_24 > 1.0f) {
                    Game1BA670Packet packet;
                    Game1BA670Motion motion;
                    Game1BA670Def *def;
                    u8 ok;
                    u8 layer;

                    def = emitter->def;
                    ok = 1;
                    first->next = prev;
                    packet.frame = 0;
                    motion.maxC = def->maxC;
                    motion.minC = def->minC;
                    motion.timerC = 0;
                    packet.frameSpeed = (def->maxC + def->minC) * 0.5f;
                    motion.unk_3C.x = def->unk_1C.x;
                    motion.unk_3C.y = def->unk_1C.y;
                    motion.unk_3C.z = def->unk_1C.z;
                    motion.unk_4C = def->unk_2C;
                    motion.unk_50 = def->unk_30;
                    motion.unk_48 = def->unk_28;
                    motion.unk_4A = def->unk_2A;
                    motion.maxA = def->maxA * state->scale;
                    motion.minA = def->minA * state->scale;
                    motion.timerA = 0;
                    motion.targetA = packet.range[0] = reset ? (motion.maxA + motion.minA) * 0.5f : 0.0f;
                    motion.maxB = def->maxB * state->scale;
                    motion.minB = def->minB * state->scale;
                    motion.alternateB = def->alternateB * state->scale;
                    motion.timerB = 0;
                    motion.targetB = packet.range[1] = reset ? (motion.maxB + motion.minB) * 0.5f : 0.0f;
                    motion.def = def;
                    packet.unk_34.x = 1.0f;
                    packet.unk_34.y = 0.0f;
                    packet.unk_34.z = 1.0f;
                    packet.flags = 0x40000000;
                    packet.alpha = 0xFF;
                    packet.intensity = 0xFF;
                    while (ok && free != 0 && !(state->field_24 < 1.0f) && state->field_28 < emitter->max) {
                        u32 skip = random_u32() % (free + 1);

                        while (skip--) {
                            first = prev;
                            prev = prev->next;
                        }
                        D_8008D620[def->spawner](&packet.texture, &layer, (s8 *)&packet.color[0], (s8 *)&packet.color[1],
                                                 (s8 *)&packet.color[2], &packet.color[3], &packet.modes);
                        prev->effect = beam_effect_create((BeamEffectParams *)&packet, def->kind, def->subKind, 0, def->layer, layer,
                                                     0x58, 0xFF, 0);
                        if (prev->effect != NULL) {
                            memcpy(&prev->effect->motion, &motion, 0x58);
                            prev->effect->flags |= 0x40000000;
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
                                    prev->offset.x = radius * cosPitch * sinYaw;
                                    prev->offset.y = -radius * sinPitch;
                                    prev->offset.z = radius * cosPitch * cosYaw;
                                } break;
                                case 2: {
                                    u8 angle;
                                    f32 radius;

                                    angle = random_u32() & 0xFF;
                                    radius = random_fraction() * emitter->radius;
                                    prev->offset.x = effect_cos_byte(angle) * radius;
                                    prev->offset.y = random_fraction() * emitter->height;
                                    prev->offset.z = -effect_cos_byte(angle - 0x40) * radius;
                                } break;
                                }
                                prev->effect->position.x = state->position.x + prev->offset.x;
                                prev->effect->position.y = state->position.y + prev->offset.y;
                                prev->effect->position.z = state->position.z + prev->offset.z;
                            } else {
                                matrix_transform_offset(&emitter->points[prev - state->slots].offset.x, &prev->effect->position.x,
                                              (s32)&state->owner->jointMatrices[emitter->points[prev - state->slots].bone]);
                            }
                            prev->effect->previous = prev->effect->position;
                            prev->timer = random_u32() % (emitter->lifeRange + 1) + emitter->lifeMin;
                            prev = prev->next;
                            first->next = prev;
                            state->field_28++;
                        } else {
                            ok = 0;
                        }
                        free--;
                        state->field_24 -= 1.0f;
                    }
                    while (state->field_24 > 1.0f) {
                        state->field_24 -= 1.0f;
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
s32 func_1518E298(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Actor *key;

    key = (Actor *)((SoundSource *)arg0)->key;
    if ((key != 0) && (key->interaction_state != 0)) {
        ((SoundSource *)arg0)->x = (s16)(s32)key->x_position;
        ((SoundSource *)arg0)->y = (s16)(s32)key->y_position;
        ((SoundSource *)arg0)->z = (s16)(s32)key->z_position;
        return 0;
    }
    return 1;
}

void bzero(void *, s32);

void joint_emitter_clear(Game1BA670State *arg0) {
    Game1BA670Slot *slot;
    s32 i;

    slot = arg0->slots;
    arg0->field_28 = 0;
    arg0->field_24 = 0.0f;
    for (i = 0; i < 100; i++, slot++) {
        if (slot->effect != 0) {
            effect_destroy(slot->effect);
        }
    }
    bzero(arg0->slots, sizeof(arg0->slots));
}

void joint_emitter_set_table(Game1BA670State *arg0, u8 table) {
    if (arg0->table != table) {
        joint_emitter_clear(arg0);
        arg0->table = table;
    }
}

void *joint_emitter_create(Game1BA670Spawn *arg0, u8 arg1) {
    JointEmitterEffect *result;

    if (arg0->owner->id == 0x96) {
        return 0;
    }
    result = effect_create(0x21, 1, 0x9EC, 1, arg1, 1);
    if (result == 0) {
        return 0;
    }
    memcpy(&result->actor, arg0, 0xC);
    result->unk_28 = 0;
    result->unk_2C = 8;
    result->unk_2D = 4;
    result->unk_30 = 0;
    result->flags = 1;
    result->unk_14 = 0;
    result->unk_24 = 0.0f;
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
Game1BA670Record *D_8008D5E0[] = {
    &D_8008F780, &D_8008F78C, &D_8008F7A4, &D_8008F7B0,
    &D_8008F7D4, &D_8008F7BC, &D_8008F7C8, &D_8008F798,
    &D_8008F7E0, &D_8008F7EC, &D_8008F7F8, &D_8008F804,
    &D_8008F810, &D_8008F81C, &D_8008F828, &D_8008F834,
};
void (*D_8008D620[])(s8 *, u8 *, s8 *, s8 *, s8 *, u8 *, s16 *) = {
    func_1518E524,
    (Game1BA670Callback)func_1518E5D8,
};
Game1BA670StateCallback D_8008D628[] = { effect_character_body_fire_to_smoke, effect_character_tail_fire_to_smoke };
