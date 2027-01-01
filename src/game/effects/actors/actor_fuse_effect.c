#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/actor_fuse_effect.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_chain_resource_emitters.md
 */

typedef struct { s32 values[4]; } FuseTextureChoices;

/* Four glow textures, three actor joint offsets and four attachment joint offsets, each path with joint indices.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const FuseTextureChoices gFuseGlowTextures = { { 96, 97, 98, 99 } };
const Vec3f gFuseJointOffsets[3] = { { 0.0f, 16.0f, 0.0f }, { 0.0f, 16.0f, 0.0f }, { 0.0f, 13.0f, 0.0f } };
const u8 gFuseJoints[3] = { 1, 2, 3 };
const Vec3f gFuseAttachmentOffsets[4] = {
    { 0.0f, 37.447796f, 32.766823f },
    { 0.0f, 31.686598f, 29.166073f },
    { 0.0f, 34.567196f, 30.966448f },
    { 0.0f, 29.109827f, 25.313755f },
};
const u8 gFuseAttachmentJoints[4] = { 1, 2, 3, 4 };

void actor_fuse_effect_destroy_glow(struct TimedEffect *);

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);

typedef struct {
    Actor *owner;
    u8 ownerId, unk_5[3];
    f32 sparkAccumulator;
    SpriteEffect *child;
    f32 dropAccumulator;
    s16 attachmentId;
    u8 flags, unk_17;
    s32 soundHandle;
} ActorFuseState;

typedef struct {
    u8 phaseX, phaseY;
    s8 rateX, rateY;
    f32 size, widthAmplitude, heightAmplitude;
} FuseGlowPulse;

void actor_fuse_effect_create(Actor *owner, s16 lifetime, u8 eventKey, s32 group) {
    ActorFuseState state;
    TimedEffect *result;
    ActorFuseState *parentData;
    SpriteEffectParams packet;
    FuseGlowPulse extra;
    FuseTextureChoices choices;

    state.owner = owner;
    state.ownerId = owner->unique_id;
    state.sparkAccumulator = 0.0f;
    state.child = 0;
    state.dropAccumulator = 0.0f;
    state.attachmentId = -1;
    state.flags = 0;
    state.soundHandle = 0;
    if (owner->id == 0x34) {
        state.attachmentId = 0x54;
        state.flags = 1;
    }
    result = timer_callback_object_create(lifetime == -1 ? 0x12C : lifetime, -1, 0x53, -1,
        lifetime == -1 ? 0 : 1, 0x40, 0x1C, eventKey, group);
    if (result != NULL) {
        parentData = (ActorFuseState *)(result + 1);
        memcpy(parentData, &state, 0x1C);
        choices = gFuseGlowTextures;
        extra.phaseX = random_u32() & 0xFF;
        extra.phaseY = random_u32() & 0xFF;
        packet.halfHeight = 700.0f;
        packet.halfWidth = 700.0f;
        extra.size = 700.0f;
        extra.rateX = (random_u32() % 6U) + 5;
        extra.rateY = (random_u32() % 6U) + 5;
        extra.widthAmplitude = ((random_fraction() * 0.25f) + 0.2f) * extra.size;
        extra.heightAmplitude = ((random_fraction() * 0.25f) + 0.2f) * extra.size;
        packet.texture = *(choices.values + (random_u32() & 3));
        packet.modes = 0x2203;
        packet.geometrySet = 0x200005;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.red = 0;
        packet.green = 0;
        packet.blue = 0;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0;
        packet.green2 = 0;
        packet.blue2 = 0;
        packet.alpha = 0xFF;
        packet.intensity = 0xFF;
        packet.position = gVectorZero;
        packet.offset = gVectorZero;
        packet.velocity = gVectorZero;
        packet.resizeTime = 1;
        packet.gravity = 0.0f;
        packet.resizeRate = 1.0f;
        packet.flags = ((random_u32() & 1) ? 0x40 : 0) |
            ((random_u32() & 1) ? 0x80 : 0) | 0x4000 | 0x8000;
        packet.timer = 0x12C;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.primMode = 6;
        packet.envMode = 8;
        packet.drawCallback = -1;
        packet.updateCallback = 0x26;
        packet.expiredCallback = -1;
        packet.callbackSet = 0;
        packet.visibility = 0;
        packet.viewMask = 0xFF;
        packet.minSize = 0;
        packet.maxSize = 10000.0f;
        parentData->child = sprite_effect_create_with_ground(&packet, 1U, NULL, 0x10, eventKey, group);
        if (parentData->child != NULL) {
            memcpy(parentData->child + 1, &extra, 0x10U);
        }
    }
}
s32 zone_test_actor_by_index(u32, u32);
void matrix_transform_offset(const f32 *, f32 *, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
s32 attachment_transform_points(Actor *, struct ActorAttachment *, s32, const f32 **, f32 **, s32);
s32 sound_play_at_actor_channel2(s32, void *, s32, s32, s32);
struct ActorAttachment *actor_find_attachment(Actor *, s32, s32);
void collision_get_actor_ground(void *, void *);
void spark_burst_small_create(Vec3f *, u8, s32);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32, f32, u8, void *, u8, u8, u8, s32);

void actor_fuse_effect_update(TimedEffect *effect) {
    ActorFuseState *state;
    Actor *owner;
    Vec3f pos;
    Vec3f offset;
    f32 ratio;
    s32 index;
    f32 scale;
    u32 surface[9];
    const f32 *offsetPtr;
    f32 *posPtr;
    struct ActorAttachment *bone;
    s32 enabled;
    const Vec3f *wind;
    Vec3f vel;

    state = (ActorFuseState *)(effect + 1);
    owner = state->owner;
    if (*(s32 *)owner == 0 || owner->unique_id != state->ownerId) {
        effect->timer = -1;
        return;
    }
    if (owner->jointMatrices == 0 || (state->flags & 2)) {
        if (state->child != NULL) {
            state->child->drawCallback = 3;
        }
        return;
    }
    collision_get_actor_ground(surface, owner);
    if (state->soundHandle == 0) {
        state->soundHandle = sound_play_at_actor_channel2(0x96, owner, 0x36B0, 0x190, 0x4268);
    }
    if (state->flags & 1) {
        bone = actor_find_attachment(owner, state->attachmentId, 0);
        if (bone == NULL) {
            return;
        }
        if (owner->unk2EC != 0) {
            ratio = owner->unk_2D8[0] * owner->unk_2D8[1];
        } else {
            ratio = 0.0f;
        }
        index = ratio * 4.0f;
        if (index >= 4) {
            index = 3;
        }
        scale = (ratio - index * 0.25f) * 4.0f;
        offset.x = gFuseAttachmentOffsets[index].x * scale;
        offset.y = gFuseAttachmentOffsets[index].y * scale;
        offset.z = gFuseAttachmentOffsets[index].z * scale;
        offsetPtr = &offset.x;
        posPtr = &pos.x;
        if (attachment_transform_points(owner, bone, gFuseAttachmentJoints[index], &offsetPtr, &posPtr, 1) == 0) {
            pos.x = owner->x_position;
            pos.y = owner->y_position + 800.0f;
            pos.z = owner->z_position;
        }
    } else {
        if (owner->unk2E8 != 0) {
            ratio = (f32)owner->unk2E4.w / (f32)owner->unk2E8;
        } else {
            ratio = 1.0f;
        }
        index = ratio * 3.0f;
        if (index >= 3) {
            index = 2;
        }
        scale = (ratio - index * 0.33333334f) * 3.0f;
        offset.x = gFuseJointOffsets[index].x * scale;
        offset.y = gFuseJointOffsets[index].y * scale;
        offset.z = gFuseJointOffsets[index].z * scale;
        matrix_transform_offset(&offset.x, &pos.x, (s32)&owner->jointMatrices[gFuseJoints[index]]);
    }
    if (state->child != NULL) {
        state->child->drawCallback = -1;
        state->child->position = pos;
    }
    enabled = 1;
    if (gLevel == LEVEL_W1_BRONTO_CAVERN && zone_test_actor_by_index(owner - gActors, 0x4065) == 0) {
        enabled = 0;
    }
    if (enabled) {
        state->sparkAccumulator += (0.12900001f + random_fraction() * 0.117000006f) * gFrameTimeStep;
        while (state->sparkAccumulator > 1.0f) {
            spark_burst_small_create(&pos, effect->eventKey, effect->link.group);
            state->sparkAccumulator -= 1.0f;
        }
    }
    state->dropAccumulator += (0.13000001f + random_fraction() * 0.2f) * gFrameTimeStep;
    if (state->dropAccumulator > 1.0f) {
        if (actor_get_reverse_velocity((struct ActorVelocityOwner *)owner, (u8 **)&wind) == 0) {
            wind = &gVectorZero;
        }
        do {
            math_spherical_to_vector(random_u32() & 0xFF, (random_u32() % 25U) - 0x40, random_fraction() * 2.5970001f + 4.8700004f, &vel);
            vel.x -= wind->x * 0.6f;
            vel.z -= wind->z * 0.6f;
            liquid_drop_create(&pos.x, &vel.x, 0xC, random_fraction() * 0.25800002f + (-0.60800004f), (random_u32() % 41U) + 0x3C, (random_u32() % 56U) + 0xC8,
                          random_fraction() * 160.0f + 121.0f, random_fraction() < 0.70000005f, 1.0f, 1.0f, 0,
                                          surface, 1, 1, effect->eventKey, effect->link.group);
            state->dropAccumulator -= 1.0f;
        } while (state->dropAccumulator > 1.0f);
    }
}
void actor_fuse_effect_destroy_glow(TimedEffect *effect) {
    SpriteEffect **glow = &((ActorFuseState *)(effect + 1))->child;

    if (*glow != 0) {
        effect_destroy(*glow);
    }
}
void actor_fuse_effect_free_later(void *effect) {
    actor_fuse_effect_destroy_glow(effect);
    timed_effect_free_later(effect);
}
void actor_fuse_effect_free(void *effect) {
    actor_fuse_effect_destroy_glow(effect);
    timed_effect_free(effect);
}
/* Call context: effect_forward_owner_event: unique active project prototype */
void effect_forward_owner_event(s32, u8, s32, s32, s32);

void actor_fuse_effect_event(u8 *effect, s32 event, u8 eventId) {
    u8 *state = effect + 0x28;

    if (eventId == 0x55) {
        state[0x16] &= 0xFFFD;
        return;
    }
    if (eventId == 0x56) {
        state[0x16] |= 2;
        return;
    }
    effect_forward_owner_event(event, eventId, (s32)state, (s32)(state + 4), (s32)effect);
}
