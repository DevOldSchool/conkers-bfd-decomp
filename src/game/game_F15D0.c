#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_F15D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_chain_resource_emitters.md
 */

typedef struct { s32 values[4]; } GameF15D0Choices;

/* Four ids, probably textures, one of which actor_fuse_effect_create picks at random, then the points and joints along which the emitter of actor_fuse_effect_update moves: three points with their joint numbers, then four points with the joint argument each passes to attachment_transform_points.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const GameF15D0Choices D_800A0340 = { { 96, 97, 98, 99 } };
const Vec3f D_800A0350[3] = { { 0.0f, 16.0f, 0.0f }, { 0.0f, 16.0f, 0.0f }, { 0.0f, 13.0f, 0.0f } };
const u8 D_800A0374[3] = { 1, 2, 3 };
const Vec3f D_800A0378[4] = {
    { 0.0f, 37.447796f, 32.766823f },
    { 0.0f, 31.686598f, 29.166073f },
    { 0.0f, 34.567196f, 30.966448f },
    { 0.0f, 29.109827f, 25.313755f },
};
const u8 D_800A03A8[4] = { 1, 2, 3, 4 };

void actor_fuse_effect_destroy_glow(struct TimedEffect *);

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);

typedef struct {
    Actor *owner;
    u8 ownerId, pad05[3];
    f32 field08;
    SpriteEffect *child;
    f32 field10;
    s16 kind;
    u8 flags, pad17;
    s32 field18;
} GameF15D0State;

typedef struct {
    u8 phaseX, phaseY;
    s8 rateX, rateY;
    f32 size, field08, field0C;
} GameF15D0Extra;

void actor_fuse_effect_create(Actor *owner, s16 arg1, u8 arg2, s32 group) {
    GameF15D0State state;
    TimedEffect *result;
    GameF15D0State *parentData;
    SpriteEffectParams packet;
    GameF15D0Extra extra;
    GameF15D0Choices choices;

    state.owner = owner;
    state.ownerId = owner->unique_id;
    state.field08 = 0.0f;
    state.child = 0;
    state.field10 = 0.0f;
    state.kind = -1;
    state.flags = 0;
    state.field18 = 0;
    if (owner->id == 0x34) {
        state.kind = 0x54;
        state.flags = 1;
    }
    result = timer_callback_object_create(arg1 == -1 ? 0x12C : arg1, -1, 0x53, -1,
        arg1 == -1 ? 0 : 1, 0x40, 0x1C, arg2, group);
    if (result != NULL) {
        parentData = (GameF15D0State *)(result + 1);
        memcpy(parentData, &state, 0x1C);
        choices = D_800A0340;
        extra.phaseX = random_u32() & 0xFF;
        extra.phaseY = random_u32() & 0xFF;
        packet.halfHeight = 700.0f;
        packet.halfWidth = 700.0f;
        extra.size = 700.0f;
        extra.rateX = (random_u32() % 6U) + 5;
        extra.rateY = (random_u32() % 6U) + 5;
        extra.field08 = ((random_fraction() * 0.25f) + 0.2f) * extra.size;
        extra.field0C = ((random_fraction() * 0.25f) + 0.2f) * extra.size;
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
        parentData->child = sprite_effect_create_with_ground(&packet, 1U, NULL, 0x10, arg2, group);
        if (parentData->child != NULL) {
            memcpy(parentData->child + 1, &extra, 0x10U);
        }
    }
}
s32 zone_test_actor_by_index(u32, u32);
void matrix_transform_offset(const f32 *, f32 *, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
s32 attachment_transform_points(void *, void *, s32, void **, void **, s32);
s32 sound_play_at_actor_channel2(s32, void *, s32, s32, s32);
void *actor_find_attachment(void *, s32, s32);
void collision_get_actor_ground(void *, void *);
void spark_burst_small_create(Vec3f *, u8, s32);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32, f32, u8, void *, u8, u8, u8, s32);

void actor_fuse_effect_update(TimedEffect *arg0) {
    GameF15D0State *state;
    Actor *owner;
    Vec3f pos;
    Vec3f offset;
    f32 ratio;
    s32 index;
    f32 scale;
    u32 surface[9];
    void *offsetPtr;
    void *posPtr;
    void *bone;
    s32 enabled;
    const Vec3f *wind;
    Vec3f vel;

    state = (GameF15D0State *)(arg0 + 1);
    owner = state->owner;
    if (*(s32 *)owner == 0 || owner->unique_id != state->ownerId) {
        arg0->timer = -1;
        return;
    }
    if (owner->jointMatrices == 0 || (state->flags & 2)) {
        if (state->child != NULL) {
            state->child->drawCallback = 3;
        }
        return;
    }
    collision_get_actor_ground(surface, owner);
    if (state->field18 == 0) {
        state->field18 = sound_play_at_actor_channel2(0x96, owner, 0x36B0, 0x190, 0x4268);
    }
    if (state->flags & 1) {
        bone = actor_find_attachment(owner, state->kind, 0);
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
        offset.x = D_800A0378[index].x * scale;
        offset.y = D_800A0378[index].y * scale;
        offset.z = D_800A0378[index].z * scale;
        offsetPtr = &offset;
        posPtr = &pos;
        if (attachment_transform_points(owner, bone, D_800A03A8[index], &offsetPtr, &posPtr, 1) == 0) {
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
        offset.x = D_800A0350[index].x * scale;
        offset.y = D_800A0350[index].y * scale;
        offset.z = D_800A0350[index].z * scale;
        matrix_transform_offset(&offset.x, &pos.x, (s32)&owner->jointMatrices[D_800A0374[index]]);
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
        state->field08 += (0.12900001f + random_fraction() * 0.117000006f) * gFrameTimeStep;
        while (state->field08 > 1.0f) {
            spark_burst_small_create(&pos, arg0->unk_0C, arg0->link.group);
            state->field08 -= 1.0f;
        }
    }
    state->field10 += (0.13000001f + random_fraction() * 0.2f) * gFrameTimeStep;
    if (state->field10 > 1.0f) {
        if (actor_get_reverse_velocity((struct ActorVelocityOwner *)owner, (u8 **)&wind) == 0) {
            wind = &gVectorZero;
        }
        do {
            math_spherical_to_vector(random_u32() & 0xFF, (random_u32() % 25U) - 0x40, random_fraction() * 2.5970001f + 4.8700004f, &vel);
            vel.x -= wind->x * 0.6f;
            vel.z -= wind->z * 0.6f;
            liquid_drop_create(&pos.x, &vel.x, 0xC, random_fraction() * 0.25800002f + (-0.60800004f), (random_u32() % 41U) + 0x3C, (random_u32() % 56U) + 0xC8,
                          random_fraction() * 160.0f + 121.0f, random_fraction() < 0.70000005f, 1.0f, 1.0f, 0, surface, 1, 1, arg0->unk_0C, arg0->link.group);
            state->field10 -= 1.0f;
        } while (state->field10 > 1.0f);
    }
}
void actor_fuse_effect_destroy_glow(TimedEffect *arg0) {
    SpriteEffect **field_34 = &((GameF15D0State *)(arg0 + 1))->child;

    if (*field_34 != 0) {
        effect_destroy(*field_34);
    }
}
void actor_fuse_effect_free_later(void *arg0) {
    actor_fuse_effect_destroy_glow(arg0);
    timed_effect_free_later(arg0);
}
void actor_fuse_effect_free(void *arg0) {
    actor_fuse_effect_destroy_glow(arg0);
    timed_effect_free(arg0);
}
/* Call context: effect_forward_owner_event: unique active project prototype */
void effect_forward_owner_event(s32, u8, s32, s32, s32);

void actor_fuse_effect_event(u8 *arg0, s32 arg1, u8 arg2) {
    u8 *state = arg0 + 0x28;

    if (arg2 == 0x55) {
        state[0x16] &= 0xFFFD;
        return;
    }
    if (arg2 == 0x56) {
        state[0x16] |= 2;
        return;
    }
    effect_forward_owner_event(arg1, arg2, (s32)state, (s32)(state + 4), (s32)arg0);
}
