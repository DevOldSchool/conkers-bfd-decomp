#include "types.h"

// Synthetic fixture for the R4 converter; not project or ROM material.

typedef struct FixtureActor {
    /* 0x00 */ s32 state;
    /* 0x04 */ f32 speed;
    /* 0x08 */ s16 counts[4];
    /* 0x10 */ u8 pad10[0x10];
    /* 0x20 */ u8 flags;
} FixtureActor;

extern u8 *D_80001000;
extern u8 *D_80002000;
void fixture_use(void *, f32 *);

/* Reads through a byte-pointer parameter. */
s32 fixture_param(u8 *arg0) {
    s32 total;

    total = *(s32 *)(arg0 + 0x2C) + *(s16 *)(arg0 + 0x30);
    *(f32 *)(arg0 + 0x38) = 1.0f;
    if (arg0[0x3D] != 0 && ((u8 *)arg0)[0x3E] == 2) {
        fixture_use((u8 *)arg0 + 0x40, (f32 *)(arg0 + 0x38));
    }
    return total + *(u8 *)(arg0 + 0x2C);
}

void fixture_typed(FixtureActor *actor, void *other) {
    *(f32 *)((u8 *)actor + 4) = 2.0f;
    *(s16 *)((u8 *)actor + 0xC) = 1;
    ((u8 *)actor)[0x20] = *(u8 *)((u8 *)actor + 0x14);
    *(s32 *)((u8 *)other + 8) = *(s32 *)((u8 *)actor + 0);
}

s32 fixture_nested(u8 *arg0) {
    (*(u8 **)(arg0 + 0x10))[4] = 0;
    return *(s32 *)(*(u8 **)(arg0 + 0x10) + 0x9C) + ((FixtureActor *)(arg0 + 0x20))->state;
}

void fixture_global_a(void) {
    *(s32 *)(D_80001000 + 4) = 1;
    *(s16 *)((u8 *)D_80002000 + 2) = 1;
}

void fixture_global_b(void) {
    *(s32 *)(D_80001000 + 8) = *(s32 *)((u8 *)D_80001000 + 4);
}

s32 fixture_left(u8 *arg0, s32 word) {
    s32 value = *(s32 *)(arg0 - 4) + *(volatile s32 *)(arg0 + 8);

    value += *(s32 *)(arg0 + 0x10) + *(s16 *)(arg0 + 0x12);
    value += *(u8 *)arg0 + 5;
    return value + ((u8 *)&word)[3];
}

#if 0 /* CONKER_DEFERRED_CANDIDATE fixture_parked CURRENT (40) */
s32 fixture_parked(u8 *arg0) {
    return *(s32 *)(arg0 + 4);
}
#endif
