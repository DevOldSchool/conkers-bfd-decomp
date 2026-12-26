#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_F15D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_chain_resource_emitters.md
 */

typedef struct { s32 values[4]; } GameF15D0Choices;

/* Four ids, probably textures, one of which func_150C4120 picks at random, then the points and joints along which the emitter of func_150C44A4 moves: three points with their joint numbers, then four points with the joint argument each passes to func_1514654C.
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

void func_150C4AD8(struct TimedEffect *);

void *memcpy(void *, const void *, u32);
f32 func_150ADA68(void);

typedef struct {
    struct127 *owner;
    u8 ownerId, pad05[3];
    f32 field08;
    SpriteEffect *child;
    f32 field10;
    s16 kind;
    u8 flags, pad17;
    s32 field18;
} GameF15D0State;

typedef struct {
    s32 flags, field04;
    s16 kind, life;
    s32 field0C, field10;
    u8 colors[10];
    s16 field1E, field20, field22;
    f32 size, width, height;
    Vec3f position, direction, velocity;
    f32 field54;
    s32 flags58, field5C;
    u8 mode60, mode61, mode62;
    s8 mode63, mode64;
    u8 mode65, mode66, pad67;
    s16 field68;
    u8 pad6A[2];
    f32 field6C;
} GameF15D0Packet;

typedef struct {
    u8 phaseX, phaseY;
    s8 rateX, rateY;
    f32 size, field08, field0C;
} GameF15D0Extra;

void func_150C4120(struct127 *owner, s16 arg1, u8 arg2, s32 group) {
    GameF15D0State state;
    TimedEffect *result;
    GameF15D0State *parentData;
    GameF15D0Packet packet;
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
        extra.phaseX = func_150ADA20() & 0xFF;
        extra.phaseY = func_150ADA20() & 0xFF;
        packet.height = 700.0f;
        packet.width = 700.0f;
        extra.size = 700.0f;
        extra.rateX = (func_150ADA20() % 6U) + 5;
        extra.rateY = (func_150ADA20() % 6U) + 5;
        extra.field08 = ((func_150ADA68() * 0.25f) + 0.2f) * extra.size;
        extra.field0C = ((func_150ADA68() * 0.25f) + 0.2f) * extra.size;
        packet.colors[9] = *(choices.values + (func_150ADA20() & 3));
        packet.kind = 0x2203;
        packet.flags = 0x200005;
        packet.field04 = 0;
        packet.field0C = 0;
        packet.field10 = 0;
        packet.colors[0] = 0;
        packet.colors[1] = 0;
        packet.colors[2] = 0;
        packet.colors[3] = 0xFF;
        packet.colors[4] = 0;
        packet.colors[5] = 0;
        packet.colors[6] = 0;
        packet.colors[7] = 0xFF;
        packet.colors[8] = 0xFF;
        packet.position = gVectorZero;
        packet.direction = gVectorZero;
        packet.velocity = gVectorZero;
        packet.field22 = 1;
        packet.field54 = 0.0f;
        packet.size = 1.0f;
        packet.flags58 = ((func_150ADA20() & 1) ? 0x40 : 0) |
            ((func_150ADA20() & 1) ? 0x80 : 0) | 0x4000 | 0x8000;
        packet.life = 0x12C;
        packet.field1E = 1;
        packet.field20 = 0xFF;
        packet.mode60 = 6;
        packet.mode61 = 8;
        packet.mode64 = -1;
        packet.mode62 = 0x26;
        packet.mode63 = -1;
        packet.mode65 = 0;
        packet.field5C = 0;
        packet.mode66 = 0xFF;
        packet.field68 = 0;
        packet.field6C = 10000.0f;
        parentData->child = func_15130280(&packet, 1U, NULL, 0x10, arg2, group);
        if (parentData->child != NULL) {
            memcpy(parentData->child + 1, &extra, 0x10U);
        }
    }
}
s32 func_150A29C8(u32, u32);
void func_15143134(const f32 *, f32 *, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
s32 func_1514654C(void *, void *, s32, void **, void **, s32);
s32 func_10010154(s32, void *, s32, s32, s32);
void *actor_find_attachment(void *, s32, s32);
void func_1504715C(void *, void *);
void func_151C36D8(Vec3f *, u8, s32);
void *func_151D9014(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32, f32, u8, void *, u8, u8, u8, s32);

void func_150C44A4(TimedEffect *arg0) {
    GameF15D0State *state;
    struct127 *owner;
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
    func_1504715C(surface, owner);
    if (state->field18 == 0) {
        state->field18 = func_10010154(0x96, owner, 0x36B0, 0x190, 0x4268);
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
        if (func_1514654C(owner, bone, D_800A03A8[index], &offsetPtr, &posPtr, 1) == 0) {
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
        func_15143134(&offset.x, &pos.x, (s32)&owner->jointMatrices[D_800A0374[index]]);
    }
    if (state->child != NULL) {
        state->child->drawCallback = -1;
        state->child->position = pos;
    }
    enabled = 1;
    if (gLevel == LEVEL_W1_BRONTO_CAVERN && func_150A29C8(owner - gActors, 0x4065) == 0) {
        enabled = 0;
    }
    if (enabled) {
        state->field08 += (0.12900001f + func_150ADA68() * 0.117000006f) * gFrameTimeStep;
        while (state->field08 > 1.0f) {
            func_151C36D8(&pos, arg0->unk_0C, arg0->link.group);
            state->field08 -= 1.0f;
        }
    }
    state->field10 += (0.13000001f + func_150ADA68() * 0.2f) * gFrameTimeStep;
    if (state->field10 > 1.0f) {
        if (func_1515C0F8((struct Game1890A0State *)owner, (u8 **)&wind) == 0) {
            wind = &gVectorZero;
        }
        do {
            math_spherical_to_vector(func_150ADA20() & 0xFF, (func_150ADA20() % 25U) - 0x40, func_150ADA68() * 2.5970001f + 4.8700004f, &vel);
            vel.x -= wind->x * 0.6f;
            vel.z -= wind->z * 0.6f;
            func_151D9014(&pos.x, &vel.x, 0xC, func_150ADA68() * 0.25800002f + (-0.60800004f), (func_150ADA20() % 41U) + 0x3C, (func_150ADA20() % 56U) + 0xC8,
                          func_150ADA68() * 160.0f + 121.0f, func_150ADA68() < 0.70000005f, 1.0f, 1.0f, 0, surface, 1, 1, arg0->unk_0C, arg0->link.group);
            state->field10 -= 1.0f;
        } while (state->field10 > 1.0f);
    }
}
void func_150C4AD8(TimedEffect *arg0) {
    SpriteEffect **field_34 = &((GameF15D0State *)(arg0 + 1))->child;

    if (*field_34 != 0) {
        effect_destroy(*field_34);
    }
}
void func_150C4B08(void *arg0) {
    func_150C4AD8(arg0);
    func_1514933C(arg0);
}
void func_150C4B34(void *arg0) {
    func_150C4AD8(arg0);
    func_15149368(arg0);
}
/* Call context: func_15149514: unique active project prototype */
void func_15149514(s32, u8, s32, s32, s32);

void func_150C4B60(u8 *arg0, s32 arg1, u8 arg2) {
    u8 *state = arg0 + 0x28;

    if (arg2 == 0x55) {
        state[0x16] &= 0xFFFD;
        return;
    }
    if (arg2 == 0x56) {
        state[0x16] |= 2;
        return;
    }
    func_15149514(arg1, arg2, (s32)state, (s32)(state + 4), (s32)arg0);
}
