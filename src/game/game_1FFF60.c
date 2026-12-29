#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1FFF60.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct {
    s32 value;
} ParticleListEventKind;

/* The resource id of the point set of each of 20 character models, which emission_points_acquire loads from bank 9 by
 * the model number (the count is the highest number that reaches it, 19, and the space up to the next object:
 * game_1BC650 passes the model member of a fire record, 0 to 5 and 7 to 19 in the 19 records, and game_E2880 6),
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

void *listed_particle_create(s32 arg0, void *arg1, s32 arg2, u8 arg3, s32 group) {
    ListedParticleEffect *temp_v0;
    ListedParticleEffect *sp24;

    temp_v0 = effect_create(0x3D, group, arg2 + 0x48, 1, arg3, 1);
    if (temp_v0 == 0) {
        return 0;
    }
    sp24 = temp_v0;
    memcpy(&temp_v0->actor, (void *)arg0, 0x24);
    *(Vec3i *)&sp24->position = *(Vec3i *)arg1;
    particle_list_add(sp24);
    return sp24;
}
typedef struct Game1FFF60Motion {
    u8 pad0[0x10];
    Actor *source;
    u8 owner;
    u8 pad15[3];
    f32 position[3];
    u8 frame;
    u8 pad25;
    s16 timer;
    u8 flags;
    s8 update_callback;
    s8 end_callback;
    u8 pad2B;
    s32 state;
    u8 pad30[4];
    Vec3i result;
} Game1FFF60Motion;

void matrix_transform_offset(const f32 *, f32 *, s32);

void listed_particle_update(Game1FFF60Motion *arg0) {
    s32 frame;
    Vec3i position;
    Actor *source;

    source = arg0->source;
    if ((source->interaction_state == 0) || (source->id == 0xFF) || (source->unique_id != arg0->owner) ||
        (source->jointMatrices == NULL) || ((source->hiddenViews & 0xF) == 0xF)) {
        effect_destroy(arg0);
        return;
    }
    frame = (s32)&source->jointMatrices[arg0->frame];
    matrix_transform_offset(arg0->position, (f32 *)&position, frame);
    if (arg0->flags & 1) {
        arg0->timer = (s16)(arg0->timer - gFrameTicks);
        if (arg0->timer < 0) {
            if (arg0->end_callback != -1) {
                gListedParticleEndCallbacks[arg0->end_callback](arg0, &position);
            }
            arg0->state = 0;
            effect_destroy(arg0);
            return;
        }
    }
    if ((arg0->update_callback != -1) && (gListedParticleUpdateCallbacks[arg0->update_callback](arg0, &position) == 0)) {
        effect_destroy(arg0);
        return;
    }
    arg0->result = position;
}
void particle_list_remove();

void func_151D2DAC(void *arg0) {
    particle_list_remove(arg0);
}

void listed_particle_free_later(ListedParticleEffect *arg0) {
    ListedParticleEffect *obj = arg0;

    func_151D2DAC(obj);
    if ((s32)obj->effect != 0) {
        effect_destroy((void *)(s32)obj->effect);
    }
    effect_free_later(obj);
}

void listed_particle_free(ListedParticleEffect *arg0) {
    ListedParticleEffect *obj = arg0;

    func_151D2DAC(obj);
    if ((s32)obj->effect != 0) {
        effect_free_now((void *)(s32)obj->effect);
    }
    effect_free(obj);
}
void listed_particle_event(void *arg0, void *arg1, u8 arg2) {
    s32 temp_v0;
    s32 temp_v1;
    s32 owner_id;
    s32 message_id;

    if (arg2 == 0) {
        temp_v0 = (s32)((ListedParticleEffect *)arg0)->actor;
        temp_v1 = ((EffectEvent *)arg1)->subject.address;
        owner_id = ((ListedParticleEffect *)arg0)->actorKey;
        message_id = ((EffectEvent *)arg1)->unk_04.key;
        if ((temp_v0 == temp_v1) || (message_id == owner_id)) {
            effect_destroy(arg0);
        }
    } else if (arg2 == 0x2D) {
        temp_v0 = ((EffectEvent *)arg1)->subject.address;
        if (temp_v0 == (s32)((ListedParticleEffect *)arg0)->actor) {
            ((ListedParticleEffect *)arg0)->actor = ((EffectEvent *)arg1)->unk_04.actor;
            ((ListedParticleEffect *)arg0)->actorKey = ((EffectEvent *)arg1)->unk_09;
            return;
        }
        if ((s32)((ListedParticleEffect *)arg0)->actor == ((EffectEvent *)arg1)->unk_04.address) {
            ((ListedParticleEffect *)arg0)->actor = (Actor *)temp_v0;
            ((ListedParticleEffect *)arg0)->actorKey = ((EffectEvent *)arg1)->unk_08;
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

void particle_list_update(ParticleListEffect *arg0) {
    Actor *actor;
    s32 flags;
    u8 previousMode;
    u8 currentMode;
    s8 callback;

    actor = arg0->actor;
    flags = arg0->flags;
    previousMode = flags & 2;
    if (actor->interaction_state == 0 || actor->id == 0xFF || actor->unique_id != arg0->actorKey) {
        effect_destroy(arg0);
        return;
    }
    if (actor->jointMatrices != 0 && (actor->hiddenViews & 0xF) != 0xF) {
        flags |= 2;
        arg0->flags = flags;
    } else {
        flags &= ~2;
        arg0->flags = flags;
    }
    if (arg0->flags & 1) {
        arg0->timer -= gFrameTicks;
        if (arg0->timer < 0) {
            callback = arg0->expiredCallback;
            if (callback != -1) {
                gParticleListExpiredCallbacks[callback](arg0);
            }
            effect_destroy(arg0);
            return;
        }
    }
    currentMode = arg0->flags & 2;
    if (previousMode != currentMode) {
        if (currentMode != 0) {
            gParticleListShownCallbacks[arg0->shownCallback](arg0);
        } else {
            gParticleListHiddenCallbacks[arg0->hiddenCallback](arg0);
        }
    }
    callback = arg0->updateCallback;
    if (callback != -1 && gParticleListUpdateCallbacks[callback](arg0) == 0) {
        effect_destroy(arg0);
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

void particle_list_free_later(void *arg0) {
    particle_list_release(arg0);
    effect_free_later(arg0);
}
void particle_list_free(void *arg0) {
    particle_list_release(arg0);
    effect_free(arg0);
}
void particle_list_destroy_for_owner(struct ParticleListEffect *, struct EffectEvent *);

void particle_list_event(void *arg0, void *arg1, u8 arg2) {
    void (*callback)(void *, void *, u8);

    if (arg2 == 0) {
        void *self = arg0;

        particle_list_destroy_for_owner(self, arg1);
    } else if (arg2 == 0x2D) {
        if (((ParticleListEffect *)arg0)->actor == ((EffectEvent *)arg1)->subject.actor) {
            ((ParticleListEffect *)arg0)->actor = ((EffectEvent *)arg1)->unk_04.actor;
            ((ParticleListEffect *)arg0)->actorKey = ((EffectEvent *)arg1)->unk_09;
        } else if (((ParticleListEffect *)arg0)->actor == ((EffectEvent *)arg1)->unk_04.actor) {
            ((ParticleListEffect *)arg0)->actor = ((EffectEvent *)arg1)->subject.actor;
            ((ParticleListEffect *)arg0)->actorKey = ((EffectEvent *)arg1)->unk_08;
        }
    }
    callback = gParticleListEventCallbacks[((ParticleListEffect *)arg0)->callbackSet];
    if (callback != 0) {
        callback(arg0, arg1, arg2);
    }
}
void particle_list_add(ListedParticleEffect *particle) {
    ParticleListEffect *temp_v0;
    ListedParticleEffect *temp_v1;

    temp_v0 = particle->list;
    if (temp_v0 != 0) {
        particle->next = temp_v0->head;
        temp_v1 = temp_v0->head;
        if (temp_v1 != 0) {
            temp_v1->prev = particle;
        } else {
            temp_v0->tail = particle;
        }
        particle->prev = 0;
        temp_v0->head = particle;
        temp_v0->count = temp_v0->count + 1;
        particle->list = temp_v0;
    }
}
typedef struct Game1FFF60Node Game1FFF60Node;

typedef struct {
    u8 pad_0[0x20];
    s16 count;
    u8 pad_22[2];
    Game1FFF60Node *head;
    Game1FFF60Node *tail;
} Game1FFF60List;

struct Game1FFF60Node {
    u8 pad_0[0x30];
    Game1FFF60List *list;
    u8 pad_34[0xC];
    Game1FFF60Node *next;
    Game1FFF60Node *prev;
};

void particle_list_remove(Game1FFF60Node *arg0) {
    Game1FFF60List *list;

    if (arg0->list != NULL) {
        list = arg0->list;
        if (arg0->prev != NULL) {
            arg0->prev->next = arg0->next;
        } else {
            list->head = arg0->next;
        }
        if (arg0->next != NULL) {
            arg0->next->prev = arg0->prev;
        } else {
            list->tail = arg0->prev;
        }
        list->count--;
    }
}

void particle_list_destroy_particles(ParticleListEffect *arg0) {
    if (arg0->count > 0) {
        do {
            effect_destroy(arg0->head);
        } while (arg0->count > 0);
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
s32 func_1518FC04(void *, void *);
s32 func_1518FC44(void *, void *);
void func_1518FC84(u8 *, f32 *);
s32 character_fire_update(void *);
void character_fire_burst(void *);
void particle_list_destroy_particles(ParticleListEffect *);
void character_fire_expire(void *);
void character_fire_release(void *);
void character_fire_event(void *, void *, u8);

s32 (*gListedParticleUpdateCallbacks[])(void *, void *) = { func_1518FC04, func_1518FC44 };
void (*gListedParticleEndCallbacks[])(void *, void *) = { (void (*)(void *, void *))func_1518FC84 };
s32 (*gParticleListUpdateCallbacks[])(void *) = { character_fire_update };
void (*gParticleListShownCallbacks[])(void *) = { character_fire_burst };
void (*gParticleListHiddenCallbacks[])(void *) = { (void ( *)(void*))particle_list_destroy_particles };
void (*gParticleListExpiredCallbacks[])(void *) = { character_fire_expire };
void (*gParticleListFreeCallbacks[])(s32) = { NULL, (void (*)(s32))character_fire_release };
void (*gParticleListEventCallbacks[])(void *, void *, u8) = { NULL, character_fire_event };
