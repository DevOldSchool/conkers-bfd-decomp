#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_12F400.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

void *memcpy(void *, const void *, u32);
s32 triangle_get_normal(void *, void *, void *, void *);
void double_buffer_get(void *, s16, s32, void **, u8 *);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);

void *func_15101F50(BeamEffect *arg0, s16 arg1) {
    Game12E540LinkState *state;
    Vtx_t *vertices;
    void *result;
    Vec3f first;
    Vec3f second;
    u8 fresh;

    double_buffer_get(arg0->vertexBuffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(arg0->vertexBuffers[arg1], arg0->templateVertices, 0x40U);
            memcpy((Vtx_t *)arg0->vertexBuffers[arg1] + 4, arg0->templateVertices, 0x40U);
        }
    } else {
        return NULL;
    }
    {
        state = (Game12E540LinkState *)(arg0 + 1);
        if (!(state->flags & 1)) {
            return NULL;
        }
        if (triangle_get_normal(state->hit.data, &first, &second, NULL) == 0) {
            return NULL;
        }
        vector_normalize(&first.x, &first.x, NULL, NULL);
        vector_normalize(&second.x, &second.x, NULL, NULL);
        first.x *= arg0->width;
        first.y *= arg0->width;
        first.z *= arg0->width;
        second.x *= arg0->height;
        second.y *= arg0->height;
        second.z *= arg0->height;
        vertices[0].ob[0] = (s32)(second.x + (arg0->position.x - first.x));
        vertices[0].ob[1] = (s32)(second.y + (arg0->position.y - first.y));
        vertices[0].ob[2] = (s32)(second.z + (arg0->position.z - first.z));
        vertices[0].flag = 0;
        vertices[1].ob[0] = (s32)(second.x + (first.x + arg0->position.x));
        vertices[1].ob[1] = (s32)(second.y + (first.y + arg0->position.y));
        vertices[1].ob[2] = (s32)(second.z + (first.z + arg0->position.z));
        vertices[1].flag = 0;
        vertices[2].ob[0] = (s32)((arg0->position.x + first.x) - second.x);
        vertices[2].ob[1] = (s32)((arg0->position.y + first.y) - second.y);
        vertices[2].ob[2] = (s32)((arg0->position.z + first.z) - second.z);
        vertices[2].flag = 0;
        vertices[3].ob[0] = (s32)((arg0->position.x - first.x) - second.x);
        vertices[3].ob[1] = (s32)((arg0->position.y - first.y) - second.y);
        vertices[3].ob[2] = (s32)((arg0->position.z - first.z) - second.z);
        vertices[3].flag = 0;
        return result;
    }
}
typedef struct Game12F400Animation {
    u8 pad0[0x24];
    SpriteEffect *linked24;
    BeamEffect *linked28;
    u8 *linked2C;
    u8 pad30[4];
    SpriteEffect *linked34;
    f32 field38, field3C, field40;
    u8 pad44[0xC];
    f32 angle, rate, rotation, velocity, targetVelocity, velocityRange;
    f32 timer, timerRange, velocityBlend;
    f32 alpha, targetAlpha, alphaBase, alphaRange, alphaTimer, alphaTimerRange, alphaBlend;
} Game12F400Animation;

f32 math_wrap_two_pi(f32);
f32 random_fraction(void);

s32 func_151022AC(u8 *arg0) {
    Game12F400Animation *state;
    BeamEffect *scaleLink;
    LightEffect *particleLink;
    SpriteEffect *child;

    state = (Game12F400Animation *)((BeamEffect *)arg0 + 1);
    state->angle += state->rate * gFrameTimeStep;
    state->angle = math_wrap_two_pi(state->angle);
    state->rotation += state->velocity * gFrameTimeStep;
    while (state->rotation > 32767.0f) {
        state->rotation -= 65536.0f;
    }
    while (state->rotation < -32768.0f) {
        state->rotation += 65536.0f;
    }
    state->timer -= gFrameTimeStep;
    if (state->timer < 0.0f) {
        state->timer = random_fraction() * state->timerRange;
        state->targetVelocity = random_fraction() * (2.0f * state->velocityRange) - state->velocityRange;
    }
    state->velocity += (state->targetVelocity - state->velocity) * state->velocityBlend;
    state->field38 += (state->field3C - state->field38) * state->field40;
    if (state->linked28 != NULL) {
        scaleLink = state->linked28;
        scaleLink->width = scaleLink->height =
            (random_fraction() * 0.2f + 0.4f) * state->field38;
    }
    state->alphaTimer -= gFrameTimeStep;
    if (state->alphaTimer < 0.0f) {
        state->alphaTimer = random_fraction() * state->alphaTimerRange;
        state->targetAlpha = random_fraction() * state->alphaRange + state->alphaBase;
    }
    state->alpha += (state->targetAlpha - state->alpha) * state->alphaBlend;
    arg0[0x5C] = state->alpha;
    if (state->linked28 != NULL) {
        state->linked28->alpha = arg0[0x5C];
    }
    if (state->linked24 != NULL) {
        state->linked24->alpha = arg0[0x5C];
    }
    if (state->linked2C != NULL) {
        particleLink = (LightEffect *)state->linked2C;
        particleLink->light->range = (random_u32() & 3) + 2;
    }
    if (state->linked34 != NULL) {
        child = state->linked34;
        child->halfWidth = child->halfHeight = random_fraction() * 10.0f + 120.0f;
    }
    return 1;
}

/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 func_151025F4(SpriteEffect *arg0, s32 arg1) {
    f32 second;
    f32 *state;
    f32 first;

    state = (f32 *)(arg0 + 1);
    first = sinf(state[6]);
    second = sinf(state[7]);
    state[0] = state[4] * first + state[2];
    state[1] = state[5] * second + state[3];
    state[6] += state[8] * gFrameTimeStep;
    state[7] += state[9] * gFrameTimeStep;
    state[6] = math_wrap_two_pi(state[6]);
    state[7] = math_wrap_two_pi(state[7]);
    return 1;
}
typedef struct {
    u8 pad0[0x78];
    u8 field78;
} Game12F400Inner;

typedef struct Game12F400Object {
    u8 pad0[4];
    u8 type;
    u8 pad5[0x317];
    Game12F400Inner *inner;
} Game12F400Object;

s32 beam_effect_create_for_actor(void *, void *, void *, u8, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);

s32 beam_effect_create_preset(Game12F400Object *owner, s16 lifetime, u8 preset, u8 aimed, u8 arg4, s32 group) {
    s32 offset;
    s32 green;
    s32 red;

    if (owner == 0) {
        return 0;
    }
    switch (owner->type) {
    case 0x58:
    case 0x5B:
    case 0x80:
        red = 0x32;
        green = 0xFF;
        break;
    case 0x5A:
    case 0x5F:
    case 0x74:
    case 0x75:
    case 0x7A:
        red = 0xFF;
        green = 0;
        break;
    default:
        if (owner->inner->field78 == 0x3B) {
            red = 0xFF;
            green = 0;
        } else {
            red = 0x32;
            green = 0xFF;
        }
        break;
    }
    offset = preset * 0xC;
    return beam_effect_create_for_actor(owner, (u8 *)gBeamPresetStarts + offset, (u8 *)gBeamPresetEnds + offset,
                                        gBeamPresetStyles[preset], lifetime, red, green, 0, 20.0f, (f32) 20,
                                        4.0f, 0.08f, aimed, arg4, group);
}
void beam_effect_send_event();

void beam_effect_send_owner_event(Actor *owner) {
    struct {
        void *sp18;
        u8 sp1C;
    } sp;

    sp.sp18 = owner;
    sp.sp1C = owner->unique_id;
    beam_effect_send_event(&sp.sp18, 0x1A, owner);
}
typedef struct Game12F400DeepState {
    u8 pad0[0x197];
    u8 active;
} Game12F400DeepState;

typedef struct Game12F400LinkedState {
    u8 pad0[0x31C];
    Game12F400DeepState *deep;
} Game12F400LinkedState;

typedef struct Game12F400ControlPayload {
    Game12F400LinkedState *linked;
    u8 unk_04[0x1E];
    u8 selector;
} Game12F400ControlPayload;

/* The beam that a flare or a sprite belongs to. */
typedef struct Game12F400ControlState {
    BeamEffect beam;
    Game12F400ControlPayload payload;
} Game12F400ControlState;

typedef struct Game12F400State {
    u8 pad0[0xD0];
    Game12F400ControlState *control;
    u8 flags;
} Game12F400State;

s32 func_1510281C(Game12F400State *arg0, s16 arg1) {
    Game12F400ControlPayload *temp_v0;
    Game12F400LinkedState *linked;

    temp_v0 = &arg0->control->payload;
    if (arg1 == temp_v0->selector) {
        linked = temp_v0->linked;
        if ((linked == 0) || (linked->deep->active != 0)) {
            return 0;
        }
    }
    if (!(arg0->flags & 1)) {
        return 0;
    }
    return 1;
}
/* The payload of the puffs that game_12DAB0.c makes. */
typedef struct Game12F400PuffPayload {
    BeamEffect *parent;
    u8 flags;               // bit 0: draw
} Game12F400PuffPayload;

s32 func_15102884(SpriteEffect *arg0, s32 arg1) {
    if (!(((Game12F400PuffPayload *)(arg0 + 1))->flags & 1)) {
        return 0;
    }
    return 1;
}

typedef struct Game12F400WideState {
    u8 pad0[0x170];
    Game12F400ControlState *control;
    u8 flags;
} Game12F400WideState;

s32 func_151028AC(Game12F400WideState *arg0, s16 arg1) {
    Game12F400ControlPayload *temp_v0;
    Game12F400LinkedState *linked;

    temp_v0 = &arg0->control->payload;
    if (arg1 == temp_v0->selector) {
        linked = temp_v0->linked;
        if ((linked == 0) || (linked->deep->active != 0)) {
            return 0;
        }
    }
    if (!(arg0->flags & 1)) {
        return 0;
    }
    return 1;
}
