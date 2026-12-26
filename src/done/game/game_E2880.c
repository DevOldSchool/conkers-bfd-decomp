#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_E2880.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_audio_owner_emitters.md
 */

void *memcpy(void *, const void *, u32);
void func_151D2AB0(s32);

void *func_150B53D0(struct127 *arg0, s16 arg1, u8 arg2, s32 group) {
    struct {
        void *owner;
        u8 selector;
        u8 pad[3];
        f32 x;
        f32 y;
        TimedEffect *result;
    } locals;
    s32 duration;
    s32 var_v0;

    var_v0 = -1;
    if (arg0 == 0) {
        return 0;
    }
    locals.owner = arg0;
    locals.selector = arg0->unique_id;
    locals.x = 0.0f;
    locals.y = 0.0f;
    if (arg1 == var_v0) {
        duration = 0x12C;
    } else {
        duration = arg1;
    }
    if (arg1 == var_v0) {
        var_v0 = 0;
    } else {
        var_v0 = 1;
    }
    locals.result = timer_callback_object_create((s16)duration, -1, 0x24, -1, var_v0,
                                  0x23, 0x10, arg2, group);
    if (locals.result != 0) {
        memcpy(locals.result + 1, &locals.owner, 0x10);
        func_151D2AB0(6);
    }
    return locals.result;
}
typedef struct {
    struct127 *owner;
    u8 selector;
    u8 pad[3];
    f32 first;
    f32 second;
} GameE2880Emitter;

f32 func_150ADA68(void);
void *func_15107700(void *, s16, s16, s16, s32, f32, f32, s16, s16, u8 *, u8, s32);
void func_15107B78(void *, s16, s16, u8, s32);

void func_150B54A8(TimedEffect *arg0) {
    u32 first;
    u32 second;
    u8 color[4];
    GameE2880Emitter *state;
    struct127 *owner;

    state = (GameE2880Emitter *)(arg0 + 1);
    owner = state->owner;
    if (owner->interaction_state == 0 || owner->unique_id != state->selector || owner->id == 0xFF) {
        arg0->timer = -1;
        return;
    }
    func_1502EA98(owner, 0xFF, 0xFF, 0xFF, 0x1E, 0, 0xA);
    state->first += (0.256f + func_150ADA68() * 0.296f) * gFrameTimeStep;
    while (state->first > 1.0f) {
        color[0] = 0xBA;
        color[1] = 0xD2;
        color[2] = 0xFF;
        color[3] = func_150ADA20() % 126U + 0x82;
        first = func_150ADA20();
        second = func_150ADA20();
        func_15107700(owner, (s16)(first & 0xFF), (s16)(second % 101U - 0x3F),
                      (s16)((func_150ADA20() & 0xF) + 0xF), 4, 129.0f,
                      func_150ADA68() * 75.0f + 35.0f, 0, 1, color, arg0->unk_0C, arg0->link.group);
        state->first -= 1.0f;
    }
    state->second += (0.209f + func_150ADA68() * 0.18400002f) * gFrameTimeStep;
    while (state->second > 1.0f) {
        second = func_150ADA20();
        func_15107B78(owner, (s16)(second & 0xFF), (s16)(func_150ADA20() % 101U - 0x3F), arg0->unk_0C, arg0->link.group);
        state->second -= 1.0f;
    }
}
void func_150B57C4(u8 *arg0) {
    func_151D2B4C(6);
}

void func_150B57E8(void *arg0) {
    func_150B57C4(arg0);
    func_1514933C(arg0);
}
void func_150B5814(void *arg0) {
    func_150B57C4(arg0);
    func_15149368(arg0);
}
/* Call context: effect_destroy: unique active declaration in the allowed source */

void func_150B5840(u8 *arg0, u8 *arg1, u8 arg2) {
    s32 temp_t6;
    EffectOwner *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (EffectOwner *)((TimedEffect *)arg0 + 1);
    if (temp_t6 == 0) {
        s32 temp_v1 = ((EffectEvent *)arg1)->subject.address;

        if ((temp_v1 == (s32)temp_v0->actor) || (((EffectEvent *)arg1)->unk_04.key == temp_v0->actorKey)) {
            effect_destroy(arg0);
        }
    } else if (temp_t6 == 0x2D) {
        if ((s32)temp_v0->actor == ((EffectEvent *)arg1)->subject.address) {
            temp_v0->actor = (struct127 *)((EffectEvent *)arg1)->unk_04.address;
            temp_v0->actorKey = ((EffectEvent *)arg1)->unk_09;
        } else if ((s32)temp_v0->actor == ((EffectEvent *)arg1)->unk_04.address) {
            temp_v0->actor = (struct127 *)((EffectEvent *)arg1)->subject.address;
            temp_v0->actorKey = ((EffectEvent *)arg1)->unk_08;
        }
    }
}
