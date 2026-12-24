#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1D5FD0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_extended_code_selected_groups.md
 */

void *func_10022EC0(void *, const void *, u32);
f32 func_15144598(struct178 *);
void func_1510F800(s32);
void *func_1510FD20(s32, s32);

void *func_151A8B20(void *arg0, s16 arg1, s32 arg2, u8 arg3, s32 arg4) {
    ScatterEffect *result;
    ScatterState packet;

    func_10022EC0(&packet, arg0, 0x28);
    packet.state44 = 0;
    packet.state48 = 0;
    packet.state49 = 0;
    packet.state4C = 0;
    packet.time = 0.0f;
    packet.limit = 99999.9f;
    result = func_15149130(arg1 == -1 ? 0x12C : arg1, -1, 0x25, -1,
                           arg1 == -1 ? 0 : 1, 0x22,
                           arg2 + 0x58, arg3, arg4);
    if (result != 0) {
        ScatterState *payload;

        payload = &result->scatter;
        func_10022EC0(payload, &packet, 0x58);
        if (payload->flags & 4) {
            f32 z;
            f32 x;

            if ((payload->flags & 2) && (payload->owner != 0)) {
                x = payload->owner->x;
                z = payload->owner->z;
            } else {
                x = payload->x;
                z = payload->z;
            }
            func_1510F800(0);
            payload->node = func_1510FD20((s32)x, (s32)z);
        } else {
            payload->node = 0;
        }
        if ((payload->flags & 2) && (payload->owner != 0)) {
            payload->squaredRadius = func_15144598(payload->owner);
        } else {
            payload->squaredRadius = payload->radius * payload->radius * 3.1415927f;
        }
    }
    return result;
}
f32 func_150ADA68(void);
s32 func_15046C80(f32 *, u16, f32, void *);
void func_151A8F1C(ScatterEffect *, f32 *, f32 *, f32 *);
void func_151A8F6C(ScatterEffect *, f32 *, f32 *, f32 *);
extern void (*D_8008F970[])(ScatterEffect *, f32 *, f32, u8);

void func_151A8CEC(ScatterEffect *arg0) {
    ScatterState *payload = &arg0->scatter;
    void (*generate)(ScatterEffect *, f32 *, f32 *, f32 *);
    f32 position[3];
    f32 lower;
    f32 upper;
    u8 unavailable;

    if (payload->testCallback != -1 && D_8008F980[payload->testCallback](arg0) == 0) {
        arg0->timed.timer = -1;
        return;
    }
    if ((payload->flags & 4) && payload->node != 0 && func_151464B8(payload->node) != 0) {
        return;
    }
    if (!(payload->flags & 1)) {
        return;
    }
    payload->time += (payload->rate + func_150ADA68() * payload->randomRate) *
                     D_800BE9A4 * payload->squaredRadius;
    if (payload->time > 1.0f) {
        generate = ((payload->flags & 2) && payload->owner != 0) ?
                   func_151A8F1C : func_151A8F6C;
        do {
            generate(arg0, position, &upper, &lower);
            if (payload->flags & 8) {
                unavailable = 1;
                position[1] = lower;
            } else if (func_15046C80(position, 0, lower, &payload->limit) != 0) {
                position[1] = payload->limit;
            } else {
                position[1] = lower;
                unavailable = 1;
            }
            if (payload->emitCallback != -1) {
                D_8008F970[payload->emitCallback](arg0, position, upper, unavailable);
            }
            payload->time -= 1.0f;
        } while (payload->time > 1.0f);
    }
}
void func_151432BC(s32, f32 *, f32 *, f32 *, f32 *);

void func_151A8F1C(ScatterEffect *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    func_151432BC((s32)arg0->scatter.owner, arg1, arg1 + 2, arg2, arg3);
    arg1[1] = *arg2;
}
f32 func_150ADA68(void);

void func_151A8F6C(ScatterEffect *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    ScatterState *state;

    state = &arg0->scatter;
    func_15143874((s16)(func_150ADA20() & 0xFF), state->radius * func_150ADA68(),
                  arg1, arg1 + 2);
    arg1[0] += state->x;
    arg1[2] += state->z;
    arg1[1] = state->y;
    *arg2 = state->y;
    *arg3 = state->value1C;
}

void func_151A931C(void *, u8 *, u8);

void func_151A9024(ScatterEffect *arg0, s32 arg1, u8 arg2) {
    if (arg0->scatter.pad24 != 1) {
        return;
    }
    func_151A931C(arg0, (u8 *)arg1, arg2);
}

/*
 * This unit's .data from 0x8008F970 to 0x8008F980 (maintainer ruling 2026-12-12,
 * one end fixed): the emit callback table indexed by the payload's emit byte.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*D_8008F970[])(ScatterEffect *, f32 *, f32, u8) = {
    (void (*)(ScatterEffect *, f32 *, f32, u8))func_151A91AC,
    (void (*)(ScatterEffect *, f32 *, f32, u8))func_151A9634,
    (void (*)(ScatterEffect *, f32 *, f32, u8))func_1515AA84,
    (void (*)(ScatterEffect *, f32 *, f32, u8))func_150B1EE0,
};
