#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1765E0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct Game1765E0EffectHeader {
    u8 pad_0[0xD];
    u8 flags;
    s16 timer;
    s8 callback_expired;
    s8 callback_tick;
    s8 drawCallbackIndex;
    u8 callbackSetIndex;
    u8 data[0x10];
} Game1765E0EffectHeader;

void bzero(void *, s32);

/*
 * Descriptive role: timer_callback_object_create.
 * Allocates 0x28 base bytes plus extraBytes, selects kind 0x23/0x5F from
 * flag bit 1, initializes the signed timer and callback selectors, and
 * clears only bytes +0x14..+0x23. Both kinds share the timer/draw dispatch.
 * arg7 and arg8 retain their unresolved forwarding roles.
 */
void *timer_callback_object_create(s16 initialTimer, s8 expiryCallbackIndex, s8 tickCallbackIndex, s8 drawCallbackIndex,
                     u8 flags, u8 callbackSetIndex, s32 extraBytes, u8 arg7, s32 group) {
    Game1765E0EffectHeader *object;
    u8 objectKind;
    s32 size;

    size = extraBytes + 0x28;
    objectKind = (flags & 2) ? 0x5F : 0x23;
    object = effect_create(objectKind, group, size, 1, arg7, 1);
    if (object == 0) {
        return 0;
    }
    object->timer = initialTimer;
    object->callback_expired = expiryCallbackIndex;
    object->callback_tick = tickCallbackIndex;
    object->drawCallbackIndex = drawCallbackIndex;
    object->flags = flags;
    object->callbackSetIndex = callbackSetIndex;
    bzero(object->data, 0x10);
    return object;
}

/*
 * Descriptive role: timer_callback_object_create_without_draw_callback.
 * Uses draw-callback selector -1 and returns the constructed object, which
 * callers keep. arg6 and arg7 remain unresolved forwarding arguments.
 */
void *timer_callback_object_create_without_draw_callback(s16 initialTimer, s8 expiryCallbackIndex, s8 tickCallbackIndex, u8 flags, u8 callbackSetIndex,
                    s32 extraBytes, u8 arg6, s32 group) {
    return timer_callback_object_create(initialTimer, expiryCallbackIndex, tickCallbackIndex, -1, flags, callbackSetIndex, extraBytes, arg6, group);
}
typedef struct Game1765E0Effect {
    u8 pad_0[0xD];
    u8 flags;
    s16 timer;
    s8 callback_expired;
    s8 callback_tick;
} Game1765E0Effect;


/*
 * Descriptive role: timer_callback_object_update.
 * Optionally decrements the signed timer by gFrameTicks, then invokes the
 * selected tick callback. If negative, the timer permits the expiry callback.
 * Removal requires a negative timer even after any expiry callback and reload.
 */
void timer_callback_object_update(Game1765E0Effect *object) {
    s16 timerValue;
    s8 tickCallbackIndex;
    s8 expiryCallbackIndex;

    if (object->flags & 1) {
        object->timer = object->timer - gFrameTicks;
    }
    tickCallbackIndex = object->callback_tick;
    if (tickCallbackIndex != -1) {
        gTimedEffectTickCallbacks[tickCallbackIndex](object);
    }
    timerValue = object->timer;
    if (timerValue < 0) {
        expiryCallbackIndex = object->callback_expired;
        if (expiryCallbackIndex != -1) {
            gTimedEffectExpiredCallbacks[expiryCallbackIndex](object);
            timerValue = object->timer;
        }
    }
    if (timerValue < 0) {
        effect_destroy(object);
    }
}
void timed_effect_release_slots(u8 *arg0) {
    effect_release_slots(arg0 + 0x14, arg0);
}

void timed_effect_free_later(void *arg0) {
    timed_effect_release_slots(arg0);
    effect_free_later(arg0);
}
void timed_effect_free(void *arg0) {
    timed_effect_release_slots(arg0);
    effect_free(arg0);
}
typedef struct Game1765E0State {
    u8 pad_0[0x13];
    u8 callbackSetIndex;
} Game1765E0State;

void timed_effect_call_free_later(Game1765E0State *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->callbackSetIndex;
    if (temp_v0 < 0) {
        temp_v0 = 0;
    } else if (temp_v0 >= 0x4A) {
        temp_v0 = 0;
    }
    gTimedEffectFreeLaterCallbacks[temp_v0]();
}

void timed_effect_call_free(Game1765E0State *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->callbackSetIndex;
    if (temp_v0 < 0) {
        temp_v0 = 0;
    } else if (temp_v0 >= 0x4A) {
        temp_v0 = 0;
    }
    gTimedEffectFreeCallbacks[temp_v0]();
}

void timed_effect_call_event(TimedEffect *arg0, void *arg1, u8 arg2) {
    s32 var_v0;

    var_v0 = arg0->callbackSet;
    if ((var_v0 < 0) || (var_v0 >= 0x4A)) {
        var_v0 = 0;
    }
    if (gTimedEffectEventCallbacks[var_v0] != 0) {
        gTimedEffectEventCallbacks[var_v0](arg0, arg1, arg2);
    }
}
typedef struct Game1765E0DispatchState {
    u8 pad_0[0x12];
    s8 drawCallbackIndex;
} Game1765E0DispatchState;


s32 timed_effect_call_draw(s32 arg0, Game1765E0DispatchState *arg1, s16 arg2) {
    s8 drawCallbackIndex;

    drawCallbackIndex = arg1->drawCallbackIndex;
    if (drawCallbackIndex != -1) {
        arg0 = gTimedEffectDrawCallbacks[drawCallbackIndex](arg0, arg1, arg2);
    }
    return arg0;
}
void effect_send_event(void *, s32, void *, u8);

void timed_effect_send_event(void *arg0, u8 arg1) {
    effect_send_event(&gTimedEffectTypes, 2, arg0, arg1);
}
void effect_follow_owner_event(s32, u8, s32, s32, s32);

void func_15149514(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4) {
    effect_follow_owner_event(arg0, arg1, arg2, arg3, arg4);
}

typedef void (*Game1765E0Hook2)(Game1765E0Effect *);
typedef s32 (*Game1765E0Dispatch)(s32, Game1765E0DispatchState *, s16);
typedef void (*Game1765E0Hook)(void);
typedef void (*Game1765E0Event)(void *, void *, u8);

void func_150AE790(void *);
void func_15193390(TimedEffect *);
void func_150DDF88(void *);
void func_151A18DC(TimedEffect *);
void func_151A1EE8(TimedEffect *);
void func_150C29F0(void *);
void func_1519E65C(s32);
void func_1519C9C4(void *);
void func_150DF334(TimedEffect *);
void func_150DEBE0(s32);
void func_150DBC60(TimedEffect *);
void func_151A0AF8(void *);
void func_151A11E4(void *);
void func_151A1998(void *);
void func_151A1FB4(void *);
void func_151A4A38(u8 *);
void func_151A5660(TimedEffect *);
void func_15156B54(u8 *);
void func_1519E464(TimedEffect *);
void func_1519E754(TimedEffect *);
void func_151A4ECC(void *);
void func_151A084C(TimedEffect *);
void func_1515B21C(TimedEffect *);
void func_151918BC(TimedEffect *);
void func_151AB9C8(TimedEffect *);
void func_150E6B84(void *);
void func_150E7C9C(void *);
void func_1515D130(void *);
void func_150C2C00(void *);
void func_151B0B88(u8 *);
void func_151929A4(TimedEffect *);
void func_151B1B34(void *);
void func_151B2100(void *);
void func_150CD7F8(u8 *);
void func_15192DF0(TimedEffect *);
void func_15159C08(TimedEffect *);
void func_151094FC(void *);
void func_15109FB8(void *);
void func_1510A40C(TimedEffect *);
void func_15191D54(u8 *);
void ambient_light_update_pulse(TimedEffect *);
void func_150E114C(TimedEffect *);
void func_150AF328(TimedEffect *);
void func_151CE6D0(void *);
void func_150EFB80(TimedEffect *);
void func_1519CD64(void *);
void func_150B54A8(TimedEffect *);
void scatter_effect_update(void *);
void func_151082D0(void *);
void func_150FC614(u8 *);
void smoke_column_update(TimedEffect *);
void func_150E9E34(TimedEffect *);
void func_151C4644(void *);
void func_151C4820(void *);
void func_150EAB10(void *);
void func_150D2450(void *);
void func_150D1C30(u8 *);
void func_150D21CC(TimedEffect *);
void func_150D2374(void *);
void func_150D26F0(u8 *);
void func_150D2924(u8 *);
void func_150E8B1C(TimedEffect *);
void func_150E8D5C(TimedEffect *);
void func_150E88C0(void *);
void func_150E9178(TimedEffect *);
void func_150E93DC(void *);
void func_150D54C8(void *);
void func_15182748(void *);
void func_150CF140(u8 *);
void func_150CF530(s32);
void func_15104C44(void *);
void func_151050B0(TimedEffect *);
void func_151072BC(u8 *);
void func_1515AB88(TimedEffect *);
void func_151BDD8C(void *);
void gun_smoke_update(void *);
void func_151D7264(void *);
void func_150F706C(void *);
void func_15105BC8(void *);
void func_150B5950(void *);
void func_150B6110(void *);
void func_150D1B40(void *);
void func_150D149C(void *);
void func_150B1F90(void *);
void liquid_splat_update_drip(u8 *);
void func_150AF7C4(void *);
void func_150F1170(u8 *);
void func_150FA1B8(void *);
void func_151002BC(TimedEffect *);
void func_150BDF0C(u8 *);
void func_150DFEFC(void *);
void func_150F5C98(TimedEffect *);
void func_150BA55C(TimedEffect *);
void func_150C44A4(TimedEffect *);
void func_150F6178(TimedEffect *);
void func_150F64DC(void *);
void func_150F4DEC(TimedEffect *);
void func_150FAAEC(void *);
void func_150B0D20(u8 *);
void func_150EC520(u8 *);
void func_150EC6B0(TimedEffect *);
void func_151DC97C(TimedEffect *);
void func_150F2D14(void *);
void func_150ECB8C(void *);
void func_150DE7C0(void *);
void func_151D1138(void *);
void func_151BF81C(TimedEffect *);
void func_151D0128(u8 *);
Gfx * func_151B2974(Gfx *, void *, s16);
Gfx * func_151B5328(Gfx *, u8 *, s16);
s32 func_150D22F4(s32, void *, s16);
s32 func_15182768(s32, u8 *, s16);
s32 func_150D0034(s32, void *, s32);
void func_1519E8CC(void *);
void func_1519E924(void *);
void func_151A5CAC(void *);
void func_151B1A58(void *);
void func_151B229C(void *);
void func_151B2FE8(void *);
void func_150F02C0(void *);
void func_150B57E8(void *);
void func_150FC9A4(void *);
void func_150D227C(void *);
void func_150D5A2C(void *);
void func_150D20B0(void *);
void func_1510764C(void *);
void func_15141990(void **);
void func_151BE1B8(void *);
void func_150F6368(void *);
void func_151D7424(void *);
void func_150F740C(void *);
void func_150F9794(void *);
void func_150C4B08(void *);
void func_151D1388(void *);
void func_151BFBA4(void *);
void func_1519E8F8(void *);
void func_1519E948(void *);
void func_151A5CEC(void *);
void func_151B1A84(void *);
void func_151B22C8(void *);
void func_151B3014(void *);
void func_150F02EC(void *);
void func_150B5814(void *);
void func_150FC9D0(void *);
void func_150D22A8(void *);
void func_150D5A4C(void *);
void func_150D20DC(void *);
void func_15107678(void *);
void func_151419B0(void **);
void func_151BE1E4(void *);
void func_150F6394(void *);
void func_151D7450(void *);
void func_150F7438(void *);
void func_150F97C0(void *);
void func_150C4B34(void *);
void func_151D13B4(void *);
void func_151BFBD0(void *);
void func_151A4D88(TimedEffect *, EffectEvent *, u8);
void func_1519E570(TimedEffect *, EffectEvent *, u8);
void func_1519E61C(void *, s32, u8);
void func_1519E818(void *, void *, u8);
void func_151A4F7C(void *, void *, u8);
void func_151A09B4(void *, void *, u8);
void func_15191A84(void *, void *, u8);
void func_151ABD54(void *, u8 *, u8);
void func_151B19A4(void *, void *, u8);
void func_15193234(void *, void *, u8);
void func_151B1FAC(void *, void *, u8);
void func_151B2F04(TimedEffect *, EffectEvent *, u8);
void func_151B2EC4(s32, s32, u8);
void func_151B5A9C(u8 *, void *, u8);
void func_151932E0(void *, void *, u8);
void func_1510A870(TimedEffect *, EffectEvent *, u8);
void func_1510A8CC(TimedEffect *, EffectEvent *, u8);
void func_1519277C(s32, s32, u8);
void func_151CD3CC(void *, s32 *, u8);
void scatter_effect_event(void *, s32, u8);
void func_150B5840(u8 *, u8 *, u8);
void func_151087FC(u8 *, u8, u8);
void func_150FC818(TimedEffect *, EffectEvent *, u8);
void func_150AEDF8(void *, void *, u8);
void func_150D596C(void *, void *, u8);
void func_150D1F6C(u8 *, u8 *, u8);
void func_150D32FC(TimedEffect *, EffectEvent *, u8);
void func_150CF484(void *, u8 *, u8);
void func_151A5F70(u8 *, void *, u8);
void func_15104FF8(void *, s32, u8);
void func_15105548(void *, s32 *, u8);
void func_15105848(TimedEffect *, s32, u8);
void func_151076A4(void *, s32, u8);
void func_151D08F0(void *, u8 *, u8);
void timed_effect_actor_event(void *, u8 *, u8);
void func_151BE0AC(void *, void *, u8);
void func_150F63C0(s32, s32, u8);
void func_151D4C38(u8 *, void *, u8);
void func_151D73A8(void *, s32, u8);
void func_150F7310(void *, void *, u8);
void func_150F887C(void *, void *, u8);
void func_150F15F8(void *, void *, u8);
void func_15100230(void *, void *, u8);
void func_150BE150(void *, void *, u8);
void func_150E02C0(s32, s32, u8);
void func_150F6138(s32, s32, u8);
void func_150BA8F0(s32, s32, u8);
void func_150C4B60(u8 *, s32, u8);
void func_150FA468(TimedEffect *, s32, u8);
void func_150F6850(s32, s32, u8);
void func_150B0CE0(s32, s32, u8);
void func_150F3194(s32, s32, u8);
void func_150ECB4C(s32, s32, u8);
void func_150FACE4(void *, s32, u8);
void func_150D00C0(void *, u8 *, u8);
void func_151D1328(s32, s32, u8);
void func_151BFBFC(void *, s32, u8);
s32 func_151D014C(s32, Game1765E0DispatchState *, s16);

/*
 * This unit's complete .data section, 0x8008A470-0x8008AA00: two display lists
 * that native code does not reference (the records at 0x8008BBC0 and
 * 0x8008C7F0, which carry this unit's callbacks, point at them) and the effect
 * callback tables. The event table has 74 entries, like the two hook tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_8008A470[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsDPSetConvert(0, 0, 0, 0, 0, 255),
    gsSPEndDisplayList(),
};

Gfx D_8008A498[] = {
    gsDPPipeSync(),
    gsSPTexture(0, 0, 0, 0, 0),
    gsDPPipeSync(),
    gsDPSetConvert(175, -33, 7, 222, 114, 42),
    gsSPEndDisplayList(),
};

Game1765E0Hook2 gTimedEffectExpiredCallbacks[] = {
    (Game1765E0Hook2)func_150AE790,
    (Game1765E0Hook2)func_15193390,
    (Game1765E0Hook2)func_150DDF88,
    (Game1765E0Hook2)func_151A18DC,
    (Game1765E0Hook2)func_151A1EE8,
    (Game1765E0Hook2)func_150C29F0,
    (Game1765E0Hook2)func_1519E65C,
    (Game1765E0Hook2)func_1519C9C4,
    (Game1765E0Hook2)func_150DF334,
    (Game1765E0Hook2)func_150DEBE0,
};
Game1765E0Hook2 gTimedEffectTickCallbacks[] = {
    (Game1765E0Hook2)func_150DBC60,
    (Game1765E0Hook2)func_151A0AF8,
    (Game1765E0Hook2)func_151A11E4,
    (Game1765E0Hook2)func_151A1998,
    (Game1765E0Hook2)func_151A1FB4,
    (Game1765E0Hook2)func_151A4A38,
    (Game1765E0Hook2)func_151A5660,
    (Game1765E0Hook2)func_15156B54,
    (Game1765E0Hook2)func_1519E464,
    (Game1765E0Hook2)func_1519E754,
    (Game1765E0Hook2)func_151A4ECC,
    (Game1765E0Hook2)func_151A084C,
    (Game1765E0Hook2)func_1515B21C,
    (Game1765E0Hook2)func_151918BC,
    (Game1765E0Hook2)func_151AB9C8,
    (Game1765E0Hook2)func_150E6B84,
    (Game1765E0Hook2)func_150E7C9C,
    (Game1765E0Hook2)func_1515D130,
    (Game1765E0Hook2)func_150C2C00,
    (Game1765E0Hook2)func_151B0B88,
    (Game1765E0Hook2)func_151929A4,
    (Game1765E0Hook2)func_151B1B34,
    (Game1765E0Hook2)func_151B2100,
    (Game1765E0Hook2)func_150CD7F8,
    (Game1765E0Hook2)func_15192DF0,
    (Game1765E0Hook2)func_15159C08,
    (Game1765E0Hook2)func_151094FC,
    (Game1765E0Hook2)func_15109FB8,
    (Game1765E0Hook2)func_1510A40C,
    (Game1765E0Hook2)func_15191D54,
    (Game1765E0Hook2)ambient_light_update_pulse,
    (Game1765E0Hook2)func_150E114C,
    (Game1765E0Hook2)func_150AF328,
    (Game1765E0Hook2)func_151CE6D0,
    (Game1765E0Hook2)func_150EFB80,
    (Game1765E0Hook2)func_1519CD64,
    (Game1765E0Hook2)func_150B54A8,
    (Game1765E0Hook2)scatter_effect_update,
    (Game1765E0Hook2)func_151082D0,
    (Game1765E0Hook2)func_150FC614,
    (Game1765E0Hook2)smoke_column_update,
    (Game1765E0Hook2)func_150E9E34,
    (Game1765E0Hook2)func_151C4644,
    (Game1765E0Hook2)func_151C4820,
    (Game1765E0Hook2)func_150EAB10,
    (Game1765E0Hook2)func_150D2450,
    (Game1765E0Hook2)func_150D1C30,
    (Game1765E0Hook2)func_150D21CC,
    (Game1765E0Hook2)func_150D2374,
    (Game1765E0Hook2)func_150D26F0,
    (Game1765E0Hook2)func_150D2924,
    (Game1765E0Hook2)func_150E8B1C,
    (Game1765E0Hook2)func_150E8D5C,
    (Game1765E0Hook2)func_150E88C0,
    (Game1765E0Hook2)func_150E9178,
    (Game1765E0Hook2)func_150E93DC,
    (Game1765E0Hook2)func_150D54C8,
    (Game1765E0Hook2)func_15182748,
    (Game1765E0Hook2)func_150CF140,
    (Game1765E0Hook2)func_150CF530,
    (Game1765E0Hook2)func_15104C44,
    (Game1765E0Hook2)func_151050B0,
    (Game1765E0Hook2)func_151072BC,
    (Game1765E0Hook2)func_1515AB88,
    (Game1765E0Hook2)func_151BDD8C,
    (Game1765E0Hook2)gun_smoke_update,
    (Game1765E0Hook2)func_151D7264,
    (Game1765E0Hook2)func_150F706C,
    (Game1765E0Hook2)func_15105BC8,
    (Game1765E0Hook2)func_150B5950,
    (Game1765E0Hook2)func_150B6110,
    (Game1765E0Hook2)func_150D1B40,
    (Game1765E0Hook2)func_150D149C,
    (Game1765E0Hook2)func_150B1F90,
    (Game1765E0Hook2)liquid_splat_update_drip,
    (Game1765E0Hook2)func_150AF7C4,
    (Game1765E0Hook2)func_150F1170,
    (Game1765E0Hook2)func_150FA1B8,
    (Game1765E0Hook2)func_151002BC,
    (Game1765E0Hook2)func_150BDF0C,
    (Game1765E0Hook2)func_150DFEFC,
    (Game1765E0Hook2)func_150F5C98,
    (Game1765E0Hook2)func_150BA55C,
    (Game1765E0Hook2)func_150C44A4,
    (Game1765E0Hook2)func_150F6178,
    (Game1765E0Hook2)func_150F64DC,
    (Game1765E0Hook2)func_150F4DEC,
    (Game1765E0Hook2)func_150FAAEC,
    (Game1765E0Hook2)func_150B0D20,
    (Game1765E0Hook2)func_150EC520,
    (Game1765E0Hook2)func_150EC6B0,
    (Game1765E0Hook2)func_151DC97C,
    (Game1765E0Hook2)func_150F2D14,
    (Game1765E0Hook2)func_150ECB8C,
    (Game1765E0Hook2)func_150DE7C0,
    (Game1765E0Hook2)func_151D1138,
    (Game1765E0Hook2)func_151BF81C,
    (Game1765E0Hook2)func_151D0128,
};
Game1765E0Dispatch gTimedEffectDrawCallbacks[] = {
    (Game1765E0Dispatch)func_151B2974,
    (Game1765E0Dispatch)func_151B5328,
    (Game1765E0Dispatch)func_150D22F4,
    (Game1765E0Dispatch)func_15182768,
    (Game1765E0Dispatch)func_151D014C,
    (Game1765E0Dispatch)func_150D0034,
};
void (*gTimedEffectFreeLaterCallbacks[])(void) = {
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_1519E8CC,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_1519E924,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_151A5CAC,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_151B1A58,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_151B229C,
    (Game1765E0Hook)func_151B2FE8,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_150F02C0,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_150B57E8,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_150FC9A4,
    (Game1765E0Hook)func_150D227C,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_150D5A2C,
    (Game1765E0Hook)func_150D20B0,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_1510764C,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_15141990,
    (Game1765E0Hook)func_151BE1B8,
    (Game1765E0Hook)func_150F6368,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_151D7424,
    (Game1765E0Hook)func_150F740C,
    (Game1765E0Hook)func_150F9794,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_150C4B08,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)func_151D1388,
    (Game1765E0Hook)func_151BFBA4,
};
void (*gTimedEffectFreeCallbacks[])(void) = {
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_1519E8F8,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_1519E948,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_151A5CEC,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_151B1A84,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_151B22C8,
    (Game1765E0Hook)func_151B3014,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_150F02EC,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_150B5814,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_150FC9D0,
    (Game1765E0Hook)func_150D22A8,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_150D5A4C,
    (Game1765E0Hook)func_150D20DC,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_15107678,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_151419B0,
    (Game1765E0Hook)func_151BE1E4,
    (Game1765E0Hook)func_150F6394,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_151D7450,
    (Game1765E0Hook)func_150F7438,
    (Game1765E0Hook)func_150F97C0,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_150C4B34,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)func_151D13B4,
    (Game1765E0Hook)func_151BFBD0,
};
void (*gTimedEffectEventCallbacks[])(void *, void *, u8) = {
    NULL,
    (Game1765E0Event)func_151A4D88,
    (Game1765E0Event)func_1519E570,
    (Game1765E0Event)func_1519E61C,
    func_1519E818,
    func_151A4F7C,
    func_151A09B4,
    NULL,
    func_15191A84,
    (Game1765E0Event)func_151ABD54,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    func_151B19A4,
    func_15193234,
    func_151B1FAC,
    (Game1765E0Event)func_151B2F04,
    (Game1765E0Event)func_151B2EC4,
    NULL,
    (Game1765E0Event)func_151B5A9C,
    func_151932E0,
    NULL,
    NULL,
    NULL,
    (Game1765E0Event)func_1510A870,
    NULL,
    (Game1765E0Event)func_1510A8CC,
    (Game1765E0Event)func_1519277C,
    (Game1765E0Event)func_151CD3CC,
    NULL,
    NULL,
    NULL,
    (Game1765E0Event)scatter_effect_event,
    (Game1765E0Event)func_150B5840,
    (Game1765E0Event)func_151087FC,
    (Game1765E0Event)func_150FC818,
    NULL,
    func_150AEDF8,
    func_150D596C,
    (Game1765E0Event)func_150D1F6C,
    (Game1765E0Event)func_150D32FC,
    (Game1765E0Event)func_150CF484,
    (Game1765E0Event)func_151A5F70,
    (Game1765E0Event)func_15104FF8,
    (Game1765E0Event)func_15105548,
    (Game1765E0Event)func_15105848,
    (Game1765E0Event)func_151076A4,
    (Game1765E0Event)func_151D08F0,
    (Game1765E0Event)timed_effect_actor_event,
    func_151BE0AC,
    (Game1765E0Event)func_150F63C0,
    (Game1765E0Event)func_151D4C38,
    (Game1765E0Event)func_151D73A8,
    func_150F7310,
    func_150F887C,
    NULL,
    func_150F15F8,
    func_15100230,
    func_150BE150,
    (Game1765E0Event)func_150E02C0,
    (Game1765E0Event)func_150F6138,
    (Game1765E0Event)func_150BA8F0,
    (Game1765E0Event)func_150C4B60,
    (Game1765E0Event)func_150FA468,
    (Game1765E0Event)func_150F6850,
    (Game1765E0Event)func_150B0CE0,
    (Game1765E0Event)func_150F3194,
    (Game1765E0Event)func_150ECB4C,
    (Game1765E0Event)func_150FACE4,
    (Game1765E0Event)func_150D00C0,
    (Game1765E0Event)func_151D1328,
    (Game1765E0Event)func_151BFBFC,
};
