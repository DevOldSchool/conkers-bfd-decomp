#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/ground_sprite_emitter.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_chain_resource_emitters.md
 */

void ground_sprite_emitter_destroy_sprites(u8 *arg0);

void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void ground_sprite_emitter_event(s32 emitter, s32 event, u8 eventType) {
    effect_follow_owner_event(event, (s32) eventType, emitter + 0x20, emitter + 0x24, emitter);
}
void ground_sprite_emitter_free_later(void *emitter) {
    ground_sprite_emitter_destroy_sprites(emitter);
    effect_free_later(emitter);
}
void ground_sprite_emitter_free(void *emitter) {
    ground_sprite_emitter_destroy_sprites(emitter);
    effect_free(emitter);
}
typedef struct {
    void *sprite;
    s16 next;
    u8 unk_6[2];
} GroundSpriteSlot;

typedef struct {
    u8 unk_0[0x40];
    GroundSpriteSlot *entries;
    s16 activeHead;
    s16 freeHead;
} GroundSpriteLists;

void ground_sprite_emitter_destroy_sprites(u8 *emitter) {
    GroundSpriteLists *list;
    GroundSpriteSlot *entries;
    s32 index;
    s32 offset;

    list = (GroundSpriteLists *)emitter;
    index = list->activeHead;
    if (index != -1) {
        entries = list->entries;
        do {
            offset = index * sizeof(GroundSpriteSlot);
            effect_destroy(((GroundSpriteSlot *)((u8 *)entries + offset))->sprite);
            entries = list->entries;
            index = ((GroundSpriteSlot *)((u8 *)entries + offset))->next;
        } while (index != -1);
    }
}
/* SDK memcpy alias and the matched allocator declaration. */
void *memcpy(void *, const void *, u32);

typedef struct GroundSpriteEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[3];
    s32 unk_10;
    s32 unk_14;
    Vec3f *source;
    u8 unk_1C[4];
    Actor *target;
    u8 targetId;
    u8 unk_25[3];
    f32 rate;
    s16 capacity;              // entries
    s16 timer;
    u8 flags;
    u8 unk_31[3];
    f32 lastX;
    f32 lastZ;
    f32 accumulator;
    GroundSpriteSlot *entries;
    s16 activeHead;
    s16 freeHead;
} GroundSpriteEmitter;         // size 0x48, the entries follow

void *ground_sprite_emitter_create(GroundSpriteEmitterParams *params, u8 eventKey, s32 group) {
    GroundSpriteEmitter *allocated;
    s32 size;
    s16 index;

    size = (params->capacity * 8) + 0x48;
    if (!(params->flags & 2)) {
        if (params->actor == 0) {
            return 0;
        }
        if (params->actor->interaction_state == 0) {
            return 0;
        }
    }
    allocated = effect_create(0x25, group, size, 1, eventKey, 1);
    if (allocated == 0) {
        return 0;
    }
    memcpy(&allocated->source, params, 0x1C);
    allocated->entries = (GroundSpriteSlot *)(allocated + 1);
    if (params->flags & 2) {
        allocated->lastX = allocated->source->x;
        allocated->lastZ = allocated->source->z;
    } else {
        allocated->lastX = allocated->target->x_position;
        allocated->lastZ = allocated->target->z_position;
    }
    allocated->accumulator = 0.0f;
    allocated->activeHead = -1;
    allocated->freeHead = 0;
    for (index = 0; index < params->capacity - 1; index++) {
        allocated->entries[index].next = index + 1;
    }
    allocated->entries[params->capacity - 1].next = -1;
    allocated->unk_10 = 1;
    allocated->unk_14 = 0;
    return allocated;
}
f32 random_fraction(void);

void ground_sprite_emitter_update(GroundSpriteEmitter *emitter) {
    GroundSpriteEmitter *self;
    u8 kill;
    Vec3f position;
    s32 i;
    SpriteEffectParams packet;
    void *owner;
    f32 sinv;
    f32 cosv;
    f32 radius;

    self = emitter;
    kill = 0;
    if (!(emitter->flags & 2)) {
        if (emitter->target->interaction_state == 0) kill = 1;
        if (emitter->target->unique_id != emitter->targetId) kill = 1;
        position.x = emitter->target->x_position;
        position.y = emitter->target->groundY;
        position.z = emitter->target->z_position;
    } else {
        memcpy(&position, emitter->source, 0xC);
        position.y -= 65.0f;
    }
    if (kill == 0) {
        u8 enabled;
        u8 random;
        u8 flip;
        i = emitter->activeHead;
        enabled = 1;
        if (i != -1) {
            do {
                *(Vec3f *)&((SpriteEffect *)emitter->entries[i].sprite)->position = position;
                i = emitter->entries[i].next;
            } while (i != -1);
        }
        if (emitter->flags & 4) {
            if (emitter->target->animationId.uh != 0x1D && emitter->target->animationId.uh != 0x1E) enabled = 0;
        }
        if (emitter->target->xz_velocity < 3.0f) enabled = 0;
        if ((position.x != emitter->lastX || position.z != emitter->lastZ) && enabled) {
            emitter->accumulator += emitter->rate * gFrameTimeStep;
            if (emitter->accumulator > 1.0f) {
                s32 index;
                packet.texture = 0x6C;
                packet.modes = 0x5103;
                packet.geometrySet = 0x200005;
                packet.geometryClear = 0x1F0600;
                packet.frame = 0;
                packet.frameSpeed = 0;
                packet.colorAlpha = 0xFF;
                packet.intensity = 0xFF;
                packet.velocity.x = 0.0f;
                packet.velocity.y = 0.0f;
                packet.velocity.z = 0.0f;
                packet.gravity = 0.0f;
                packet.fadeTime = 0x1E;
                packet.fadeRate = 8;
                packet.flags = 0x80DE01;
                packet.primMode = 8;
                packet.envMode = 6;
                packet.updateCallback = -1;
                packet.expiredCallback = 0;
                packet.drawCallback = -1;
                packet.callbackSet = 0;
                owner = emitter;
                while (emitter->accumulator > 1.0f && self->freeHead != -1) {
                    index = emitter->freeHead;
                    random = random_u32() & 0xFF;
                    sinv = effect_cos_byte(random - 0x40);
                    cosv = effect_cos_byte(random);
                    radius = random_fraction() * 33.0f + 40.0f;
                    packet.red2 = 0x52;
                    packet.green2 = 0x6B;
                    packet.blue2 = 0x97;
                    packet.red = 0x87;
                    packet.green = 0x6B;
                    packet.blue = 0x97;
                    packet.alpha = random_u32() % 121U + 0x50;
                    packet.halfWidth = packet.halfHeight = random_fraction() * 17.0f + 67.0f;
                    packet.position = position;
                    packet.offset.x = radius * sinv;
                    packet.offset.y = 0.0f;
                    packet.offset.z = radius * cosv;
                    packet.flags &= ~0xC0;
                    flip = random_u32() & 1 ? 0x80 : 0;
                    packet.flags |= (random_u32() & 1 ? 0x40 : 0) | flip;
                    packet.timer = packet.resizeTime = random_u32() % 22U + 0x46;
                    packet.resizeRate = 1.035227f;
                    emitter->entries[index].sprite = sprite_effect_create_with_ground(&packet, 1, NULL, 4,
                        emitter->eventKey, emitter->group);
                    if (emitter->entries[index].sprite != NULL) {
                        memcpy((SpriteEffect *)emitter->entries[index].sprite + 1, &owner, 4);
                        emitter->freeHead = emitter->entries[index].next;
                        emitter->entries[index].next = emitter->activeHead;
                        emitter->activeHead = index;
                    }
                    emitter->accumulator -= 1.0f;
                }
                while (emitter->accumulator > 1.0f) emitter->accumulator -= 1.0f;
            }
        }
        emitter->lastX = position.x;
        emitter->lastZ = position.z;
    }
    if (emitter->flags & 1) {
        emitter->timer -= gFrameTicks;
        if (emitter->timer < 0) kill = 1;
    }
    if (kill) effect_destroy(emitter);
}
void ground_sprite_emitter_recycle_slot(SpriteEffect *sprite) {
    GroundSpriteLists *list;
    s16 index;
    s16 previous;
    s32 found;

    list = *(GroundSpriteLists **)(sprite + 1);
    found = 0;
    previous = -1;
    index = list->activeHead;
    if (index != -1) {
        do {
            if (sprite == list->entries[index].sprite) {
                found = 1;
            } else {
                previous = index;
                index = list->entries[index].next;
            }
        } while ((index != -1) && (found == 0));
    }
    if (found != 0) {
        if (index == list->activeHead) {
            list->activeHead = list->entries[index].next;
        } else {
            list->entries[previous].next = list->entries[index].next;
        }
        list->entries[index].next = list->freeHead;
        list->freeHead = index;
    }
}
