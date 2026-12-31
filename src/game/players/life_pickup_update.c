#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/players/life_pickup_update.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

/* Call context: matrix_rotate: unique active project prototype */
void matrix_rotate(void *, f32, f32, f32);

s32 life_pickup_build_matrix(AnimatedModelEffect *effect) {
    f32 scale;

    matrix_rotate(effect->matrices[gFrameBufferIndex], 0.0f, *(f32 *)(effect + 1), 0.0f);
    scale = 0.92300004f;
    effect->matrices[gFrameBufferIndex][12] = effect->position.x;
    effect->matrices[gFrameBufferIndex][13] = effect->position.y;
    effect->matrices[gFrameBufferIndex][14] = effect->position.z;
    effect->matrices[gFrameBufferIndex][0] *= scale;
    effect->matrices[gFrameBufferIndex][1] *= scale;
    effect->matrices[gFrameBufferIndex][2] *= scale;
    effect->matrices[gFrameBufferIndex][4] *= scale;
    effect->matrices[gFrameBufferIndex][5] *= scale;
    effect->matrices[gFrameBufferIndex][6] *= scale;
    effect->matrices[gFrameBufferIndex][8] *= scale;
    effect->matrices[gFrameBufferIndex][9] *= scale;
    effect->matrices[gFrameBufferIndex][10] *= scale;
    return 1;
}
s32 animated_model_allow_draw(s32 gdl, s32 arg1, s32 arg2, s32 arg3, s8 *proceed) {
    *proceed = 1;
    return gdl;
}
typedef struct LifePickupContact {
    f32 yaw;
    f32 position[3];
    u8 lives;
} LifePickupContact;

typedef struct LifePickupEffect {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[3];
    u8 flags;
    u8 unk_11[0x37];
    u8 mode;
    u8 unk_49[0xB];
    f32 position[3];
    s32 visibility;
    u8 unk_64[0x98];
    s32 maxLights;
    u8 unk_100[0x1B];
    u8 lightMask;
    u8 unk_11C[4];
    LifePickupContact contact;
} LifePickupEffect;

void actor_get_hit_cylinder(void *, void *, f32 *, f32 *);
s32 life_pickup_accepts_actor(Actor *);
void player_set_stat(s16, s16, s32);
void sound_play_with_pan(s32, s32, s32, s32, s32);
void lives_display_create(u8, s32);
void life_pickup_emit_burst(f32 *);
void *life_pickup_create_model(f32, f32 *, s32, u8, u8, u8, s32, u8, s32);

s32 life_pickup_update(LifePickupEffect *effect) {
    s32 keep;

    keep = 1;
    {
        Actor *actor;
        LifePickupContact *contact;
        f32 distance;
        f32 radius;
        f32 height;
        f32 position[3];
        f32 delta[3];
        f32 *pickupPoint;
        s32 variant;
        f32 length;

        actor = gActors;
        do {
            if (life_pickup_accepts_actor(actor) != 0) {
                contact = &effect->contact;
                actor_get_hit_cylinder(actor, position, &radius, &height);
                pickupPoint = contact->position;
                delta[0] = position[0] - pickupPoint[0];
                delta[1] = position[1] - pickupPoint[1];
                delta[2] = position[2] - pickupPoint[2];
                length = vector_length(delta);
                distance = length - radius;
                if (distance < 43.0f) {
                    player_set_stat(actor->playerIndex, 3, contact->lives);
                    sound_play_with_pan(0x511, 0x7D00, 0x40, 0, 0);
                    keep = 0;
                    lives_display_create(effect->eventKey, effect->group);
                    life_pickup_emit_burst(pickupPoint);
                    switch (effect->mode) {
                    case 1:
                        variant = 1;
                        break;
                    case 2:
                        variant = 2;
                        break;
                    case 0:
                    case 3:
                    default:
                        variant = 0;
                        break;
                    }
                    life_pickup_create_model(contact->yaw, effect->position, effect->maxLights,
                                  effect->lightMask, variant, effect->flags & 0x10,
                                  effect->visibility, effect->eventKey, effect->group);
                }
            }
            actor++;
        } while (actor != (Actor *)&gActorUpdateCount);
    }
    return keep;
}
s32 life_pickup_accepts_actor(Actor *actor) {
    if (actor->playerIndex == 0xFF) {
        return 0;
    }
    if (actor->interaction_state == 0) {
        return 0;
    }
    if (actor->id == 0xFF) {
        return 0;
    }
    return 1;
}
