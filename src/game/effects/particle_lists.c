#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particle_lists.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct {
    s32 value;
} ParticleListEventKind;

/* The resource id of the point set of each of 20 character models, which emission_points_acquire loads from bank 9 by
 * the model number (the count is the highest number that reaches it, 19, and the space up to the next object:
 * character_fire passes the model member of a fire record, 0 to 5 and 7 to 19 in the 19 records, and actor_electric_shock 6),
 * and one effect kind, which particle_list_send_event copies to a local and passes as a list of length 1.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u16 gEmissionPointAssetIds[20] = {
    432, 434, 435, 436, 437, 438, 439, 440, 441, 442, 443, 444,
    446, 445, 448, 449, 450, 451, 452, 433,
};
const ParticleListEventKind gParticleListEventKind = { 62 };

void *asset_load(u32 *, s32, ...);

void emission_points_acquire(s32 setIndex) {
    u32 byteCount;

    if (++gEmissionPointUsers[setIndex] < 2) {
        gEmissionPointSets[setIndex] = (s32)asset_load(&byteCount, 2, 9,
            *(u16 *)((u8 *)gEmissionPointAssetIds + setIndex * 2));
        *(s16 *)((u8 *)gEmissionPointCounts + setIndex * 2) = (s16)(byteCount >> 4);
    }
}
void memory_set_tag(void *, s32);

void emission_points_release(s32 setIndex) {
    u8 *refcount;

    refcount = &gEmissionPointUsers[setIndex];
    if (*refcount != 0) {
        if (--*refcount == 0) {
            memory_set_tag((void *)gEmissionPointSets[setIndex], 4);
        }
    }
}
void *memcpy(void *, const void *, u32);
void particle_list_add(ListedParticleEffect *);

void *listed_particle_create(s32 params, void *position, s32 extraBytes, u8 eventKey, s32 group) {
    ListedParticleEffect *particle;
    ListedParticleEffect *result;

    particle = effect_create(0x3D, group, extraBytes + 0x48, 1, eventKey, 1);
    if (particle == 0) {
        return 0;
    }
    result = particle;
    memcpy(&particle->actor, (void *)params, 0x24);
    *(Vec3i *)&result->position = *(Vec3i *)position;
    particle_list_add(result);
    return result;
}
typedef struct ListedParticleState {
    u8 unk_0[0x10];
    Actor *actor;
    u8 actorKey;
    u8 unk_15[3];
    f32 offset[3];
    u8 joint;
    u8 unk_25;
    s16 timer;
    u8 flags;
    s8 updateCallback;
    s8 endCallback;
    u8 unk_2B;
    s32 beam;
    u8 unk_30[4];
    Vec3i lastPosition;
} ListedParticleState;

void matrix_transform_offset(const f32 *, f32 *, s32);

void listed_particle_update(ListedParticleState *particle) {
    s32 matrix;
    Vec3i position;
    Actor *source;

    source = particle->actor;
    if ((source->interaction_state == 0) || (source->id == 0xFF) || (source->unique_id != particle->actorKey) ||
        (source->jointMatrices == NULL) || ((source->hiddenViews & 0xF) == 0xF)) {
        effect_destroy(particle);
        return;
    }
    matrix = (s32)&source->jointMatrices[particle->joint];
    matrix_transform_offset(particle->offset, (f32 *)&position, matrix);
    if (particle->flags & 1) {
        particle->timer = (s16)(particle->timer - gFrameTicks);
        if (particle->timer < 0) {
            if (particle->endCallback != -1) {
                gListedParticleEndCallbacks[particle->endCallback](particle, &position);
            }
            particle->beam = 0;
            effect_destroy(particle);
            return;
        }
    }
    if ((particle->updateCallback != -1) &&
         (gListedParticleUpdateCallbacks[particle->updateCallback](particle, &position) == 0)) {
        effect_destroy(particle);
        return;
    }
    particle->lastPosition = position;
}
void particle_list_remove();

void listed_particle_unlink(void *particle) {
    particle_list_remove(particle);
}

void listed_particle_free_later(ListedParticleEffect *particle) {
    ListedParticleEffect *obj = particle;

    listed_particle_unlink(obj);
    if ((s32)obj->effect != 0) {
        effect_destroy((void *)(s32)obj->effect);
    }
    effect_free_later(obj);
}

void listed_particle_free(ListedParticleEffect *particle) {
    ListedParticleEffect *obj = particle;

    listed_particle_unlink(obj);
    if ((s32)obj->effect != 0) {
        effect_free_now((void *)(s32)obj->effect);
    }
    effect_free(obj);
}
void listed_particle_event(void *particle, void *event, u8 code) {
    s32 actorAddress;
    s32 eventAddress;
    s32 actorKey;
    s32 eventKey;

    if (code == 0) {
        actorAddress = (s32)((ListedParticleEffect *)particle)->actor;
        eventAddress = ((EffectEvent *)event)->subject.address;
        actorKey = ((ListedParticleEffect *)particle)->actorKey;
        eventKey = ((EffectEvent *)event)->unk_04.key;
        if ((actorAddress == eventAddress) || (eventKey == actorKey)) {
            effect_destroy(particle);
        }
    } else if (code == 0x2D) {
        actorAddress = ((EffectEvent *)event)->subject.address;
        if (actorAddress == (s32)((ListedParticleEffect *)particle)->actor) {
            ((ListedParticleEffect *)particle)->actor = ((EffectEvent *)event)->unk_04.actor;
            ((ListedParticleEffect *)particle)->actorKey = ((EffectEvent *)event)->unk_09;
            return;
        }
        if ((s32)((ListedParticleEffect *)particle)->actor == ((EffectEvent *)event)->unk_04.address) {
            ((ListedParticleEffect *)particle)->actor = (Actor *)actorAddress;
            ((ListedParticleEffect *)particle)->actorKey = ((EffectEvent *)event)->unk_08;
        }
    }
}
void *particle_list_create(void *params, s32 payloadSize, u8 eventKey, s32 group) {
    ParticleListEffect *list;
    ParticleListEffect *result;

    list = effect_create(0x3E, group, payloadSize + 0x30, 1, eventKey, 1);
    if (list == 0) {
        return 0;
    }
    result = list;
    memcpy(&list->actor, params, 0x10);
    result->count = 0;
    result->head = 0;
    result->tail = 0;
    result->flags = (u8)(result->flags & 0xFFFD);
    return (void *)result;
}

void particle_list_update(ParticleListEffect *effect) {
    Actor *actor;
    s32 flags;
    u8 previousMode;
    u8 currentMode;
    s8 callback;

    actor = effect->actor;
    flags = effect->flags;
    previousMode = flags & 2;
    if (actor->interaction_state == 0 || actor->id == 0xFF || actor->unique_id != effect->actorKey) {
        effect_destroy(effect);
        return;
    }
    if (actor->jointMatrices != 0 && (actor->hiddenViews & 0xF) != 0xF) {
        flags |= 2;
        effect->flags = flags;
    } else {
        flags &= ~2;
        effect->flags = flags;
    }
    if (effect->flags & 1) {
        effect->timer -= gFrameTicks;
        if (effect->timer < 0) {
            callback = effect->expiredCallback;
            if (callback != -1) {
                gParticleListExpiredCallbacks[callback](effect);
            }
            effect_destroy(effect);
            return;
        }
    }
    currentMode = effect->flags & 2;
    if (previousMode != currentMode) {
        if (currentMode != 0) {
            gParticleListShownCallbacks[effect->shownCallback](effect);
        } else {
            gParticleListHiddenCallbacks[effect->hiddenCallback](effect);
        }
    }
    callback = effect->updateCallback;
    if (callback != -1 && gParticleListUpdateCallbacks[callback](effect) == 0) {
        effect_destroy(effect);
    }
}

void particle_list_release(ParticleListEffect *arg0) {
    ListedParticleEffect *node;
    void (*fn)(s32);

    fn = gParticleListFreeCallbacks[arg0->callbackSet];
    if (fn != 0) {
        fn((s32)arg0);
    }
    node = arg0->head;
    while (node != 0) {
        ListedParticleEffect *next = node->next;
        if (node->endCallback != -1) {
            gListedParticleEndCallbacks[node->endCallback](node, &node->position);
        }
        node->effect = 0;
        effect_destroy(node);
        node = next;
    }
    actor_detach_effect(arg0, arg0->actor);
}
void particle_list_release(ParticleListEffect *arg0);

void particle_list_free_later(void *effect) {
    particle_list_release(effect);
    effect_free_later(effect);
}
void particle_list_free(void *effect) {
    particle_list_release(effect);
    effect_free(effect);
}
void particle_list_destroy_for_owner(struct ParticleListEffect *, struct EffectEvent *);

void particle_list_event(void *effect, void *payload, u8 eventId) {
    void (*callback)(void *, void *, u8);

    if (eventId == 0) {
        void *self = effect;

        particle_list_destroy_for_owner(self, payload);
    } else if (eventId == 0x2D) {
        if (((ParticleListEffect *)effect)->actor == ((EffectEvent *)payload)->subject.actor) {
            ((ParticleListEffect *)effect)->actor = ((EffectEvent *)payload)->unk_04.actor;
            ((ParticleListEffect *)effect)->actorKey = ((EffectEvent *)payload)->unk_09;
        } else if (((ParticleListEffect *)effect)->actor == ((EffectEvent *)payload)->unk_04.actor) {
            ((ParticleListEffect *)effect)->actor = ((EffectEvent *)payload)->subject.actor;
            ((ParticleListEffect *)effect)->actorKey = ((EffectEvent *)payload)->unk_08;
        }
    }
    callback = gParticleListEventCallbacks[((ParticleListEffect *)effect)->callbackSet];
    if (callback != 0) {
        callback(effect, payload, eventId);
    }
}
void particle_list_add(ListedParticleEffect *particle) {
    ParticleListEffect *list;
    ListedParticleEffect *oldHead;

    list = particle->list;
    if (list != 0) {
        particle->next = list->head;
        oldHead = list->head;
        if (oldHead != 0) {
            oldHead->prev = particle;
        } else {
            list->tail = particle;
        }
        particle->prev = 0;
        list->head = particle;
        list->count = list->count + 1;
        particle->list = list;
    }
}
typedef struct ParticleListNode ParticleListNode;

typedef struct {
    u8 unk_0[0x20];
    s16 count;
    u8 unk_22[2];
    ParticleListNode *head;
    ParticleListNode *tail;
} ParticleListLinks;

struct ParticleListNode {
    u8 unk_0[0x30];
    ParticleListLinks *list;
    u8 unk_34[0xC];
    ParticleListNode *next;
    ParticleListNode *prev;
};

void particle_list_remove(ParticleListNode *particle) {
    ParticleListLinks *list;

    if (particle->list != NULL) {
        list = particle->list;
        if (particle->prev != NULL) {
            particle->prev->next = particle->next;
        } else {
            list->head = particle->next;
        }
        if (particle->next != NULL) {
            particle->next->prev = particle->prev;
        } else {
            list->tail = particle->prev;
        }
        list->count--;
    }
}

void particle_list_destroy_particles(ParticleListEffect *list) {
    if (list->count > 0) {
        do {
            effect_destroy(list->head);
        } while (list->count > 0);
    }
}

void particle_list_destroy_for_owner(ParticleListEffect *list, EffectEvent *event) {
    s32 actor;
    s32 eventAddress;
    u8 actorKey;
    u8 subjectKey;

    actor = (s32)list->actor;
    eventAddress = event->subject.address;
    actorKey = list->actorKey;
    subjectKey = event->unk_04.key;
    if ((actor == eventAddress) || (actorKey == subjectKey)) {
        effect_destroy(list);
    }
}
extern void effect_send_event(s32 *arg0, s32 arg1, s32 arg2, u8 arg3);

void particle_list_send_event(s32 event, u8 code) {
    ParticleListEventKind kind;

    kind = gParticleListEventKind;
    effect_send_event(&kind.value, 1, event, code);
}

/*
 * This unit's complete .data section, 0x8008FC40-0x8008FC6C plus end-of-object padding to 0x8008FC70.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 character_fire_follow_joint(void *, void *);
s32 character_fire_follow_joint_upright(void *, void *);
void character_fire_release_beam(u8 *, f32 *);
s32 character_fire_update(void *);
void character_fire_burst(void *);
void particle_list_destroy_particles(ParticleListEffect *);
void character_fire_expire(void *);
void character_fire_release(void *);
void character_fire_event(void *, void *, u8);

s32 (*gListedParticleUpdateCallbacks[])(void *, void *) = { character_fire_follow_joint,
     character_fire_follow_joint_upright };
void (*gListedParticleEndCallbacks[])(void *, void *) = { (void (*)(void *, void *))character_fire_release_beam };
s32 (*gParticleListUpdateCallbacks[])(void *) = { character_fire_update };
void (*gParticleListShownCallbacks[])(void *) = { character_fire_burst };
void (*gParticleListHiddenCallbacks[])(void *) = { (void ( *)(void*))particle_list_destroy_particles };
void (*gParticleListExpiredCallbacks[])(void *) = { character_fire_expire };
void (*gParticleListFreeCallbacks[])(s32) = { NULL, (void (*)(s32))character_fire_release };
void (*gParticleListEventCallbacks[])(void *, void *, u8) = { NULL, character_fire_event };
